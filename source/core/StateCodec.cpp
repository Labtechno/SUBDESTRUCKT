#include "StateCodec.h"
#include <type_traits>
#include "WtAssets.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>

namespace sbd {

namespace {

std::uint32_t floatBits(float f) {
  std::uint32_t u;
  std::memcpy(&u, &f, sizeof u);
  return u;
}
float bitsFloat(std::uint32_t u) {
  float f;
  std::memcpy(&f, &u, sizeof f);
  return f;
}

std::vector<std::string> splitWords(const std::string& line) {
  std::vector<std::string> w;
  size_t i = 0;
  while (i < line.size()) {
    while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) ++i;
    size_t j = i;
    while (j < line.size() && line[j] != ' ' && line[j] != '\t' && line[j] != '\r') ++j;
    if (j > i) w.push_back(line.substr(i, j - i));
    i = j;
  }
  return w;
}

// Entier non signé décimal strict (aucun signe, aucun caractère parasite).
bool parseUnsigned(const std::string& s, std::uint32_t& out) {
  if (s.empty() || s.size() > 10) return false;
  unsigned long long v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return false;
    v = v * 10 + static_cast<unsigned>(c - '0');
  }
  if (v > 0xffffffffULL) return false;
  out = static_cast<std::uint32_t>(v);
  return true;
}

bool hexDigit(char c, int& d) {
  if (c >= '0' && c <= '9')
    d = c - '0';
  else if (c >= 'a' && c <= 'f')
    d = 10 + (c - 'a');
  else
    return false;
  return true;
}

bool parseHex32(const std::string& s, std::uint32_t& out) {
  if (s.size() != 10 || s[0] != '0' || s[1] != 'x') return false;
  std::uint32_t v = 0;
  for (size_t i = 2; i < s.size(); ++i) {
    int d;
    if (!hexDigit(s[i], d)) return false;
    v = (v << 4) | static_cast<std::uint32_t>(d);
  }
  out = v;
  return true;
}

bool parseHex64(const std::string& s, std::uint64_t& out) {
  if (s.size() != 16) return false;
  std::uint64_t v = 0;
  for (char c : s) {
    int d;
    if (!hexDigit(c, d)) return false;
    v = (v << 4) | static_cast<std::uint64_t>(d);
  }
  out = v;
  return true;
}

bool parseFloatHex(const std::string& s, float& out) {
  std::uint32_t b;
  if (!parseHex32(s, b)) return false;
  out = bitsFloat(b);
  return std::isfinite(out);
}

std::string hex32(float f) {
  char b[16];
  std::snprintf(b, sizeof b, "0x%08x", static_cast<unsigned>(floatBits(f)));
  return b;
}
std::string hex64(std::uint64_t v) {
  char b[24];
  std::snprintf(b, sizeof b, "%016llx", static_cast<unsigned long long>(v));
  return b;
}

std::string bytesHex(const std::string& s) {
  static const char* d = "0123456789abcdef";
  std::string o;
  for (unsigned char c : s) {
    o += d[c >> 4];
    o += d[c & 15];
  }
  return o.empty() ? std::string("-") : o;
}
bool hexBytes(const std::string& h, std::string& out) {
  if (h == "-") {
    out.clear();
    return true;
  }
  if (h.size() % 2 || h.size() > 128) return false;
  std::string o;
  for (size_t i = 0; i < h.size(); i += 2) {
    int a, b;
    if (!hexDigit(h[i], a) || !hexDigit(h[i + 1], b)) return false;
    o += static_cast<char>((a << 4) | b);
  }
  out = o;
  return true;
}

bool validAssetId(const std::string& s) {
  if (s.empty() || s.size() > 96) return false;
  for (char c : s)
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == ':' || c == '_' || c == '-' || c == '.')) return false;
  return true;
}

bool curveValid(const CurvePoints& c) {
  if (c.n < 2 || c.n > kMaxCurvePoints) return false;
  for (int k = 0; k < c.n; ++k) {
    const float x = c.x[static_cast<size_t>(k)], y = c.y[static_cast<size_t>(k)];
    if (!std::isfinite(x) || !std::isfinite(y) || x < 0.0f || x > 1.0f || y < -1.0f || y > 1.0f) return false;
    if (k > 0 && !(x > c.x[static_cast<size_t>(k - 1)])) return false;
  }
  return true;
}

const char* kB64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
std::string base64(const std::uint8_t* d, std::size_t n) {
  std::string o;
  o.reserve((n + 2) / 3 * 4);
  for (std::size_t i = 0; i < n; i += 3) {
    const std::uint32_t v = (std::uint32_t(d[i]) << 16) | (i + 1 < n ? std::uint32_t(d[i + 1]) << 8 : 0) | (i + 2 < n ? d[i + 2] : 0);
    o += kB64[(v >> 18) & 63];
    o += kB64[(v >> 12) & 63];
    o += i + 1 < n ? kB64[(v >> 6) & 63] : '=';
    o += i + 2 < n ? kB64[v & 63] : '=';
  }
  return o;
}
bool unbase64(const std::string& s, std::vector<std::uint8_t>& out) {
  if (s.size() % 4) return false;
  out.clear();
  out.reserve(s.size() / 4 * 3);
  auto val = [](char c) -> int {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
  };
  for (std::size_t i = 0; i < s.size(); i += 4) {
    int v[4];
    for (int k = 0; k < 4; ++k) v[k] = s[i + k] == '=' ? 0 : val(s[i + k]);
    if (v[0] < 0 || v[1] < 0 || v[2] < 0 || v[3] < 0) return false;
    const std::uint32_t x = (std::uint32_t(v[0]) << 18) | (std::uint32_t(v[1]) << 12) | (std::uint32_t(v[2]) << 6) | std::uint32_t(v[3]);
    out.push_back(static_cast<std::uint8_t>(x >> 16));
    if (s[i + 2] != '=') out.push_back(static_cast<std::uint8_t>(x >> 8));
    if (s[i + 3] != '=') out.push_back(static_cast<std::uint8_t>(x));
  }
  return true;
}

// Ordre documentaire commun à l'écriture et à la lecture. Les versions, le
// compteur et la configuration sont des chaînes de taille fixe, zéros compris.
template <typename State, typename Field>
bool tensorFields(State& t, Field field) {
  return field("mutation_distribution", t.mutationDistribution) &&
         field("edit_memory", t.editMemory) && field("edit_follow", t.editFollow) &&
         field("random_generation_version", t.randomGenerationVersion) &&
         field("alter_generation_version", t.alterGenerationVersion) &&
         field("composition_state", t.compositionState) && field("random_v3_config", t.randomV3Config) &&
         field("random_scope", t.randomScope) && field("alter_scope", t.alterScope) &&
         field("alter_amount", t.alterAmount) && field("alter_mode", t.alterMode) &&
         field("curve_character", t.curveCharacter);
}

constexpr std::size_t tensorSectionLimit = 32 * 1024;
const std::string& fieldText(const std::string& s) { return s; }
std::string fieldText(int value) { return std::to_string(value); }

bool appendTensorSection(std::string& text, const PluginState& state) {
  std::string error;
  if (!validateTensorState(state.tensor, error)) return false;
  const auto start = text.size();
  text += "tensor_begin 2\n";
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto& spec = paramSpec(i);
    const auto v = state.params[static_cast<ParamId>(i)];
    if (!std::isfinite(v) || v < spec.minValue || v > spec.maxValue || v != std::round(v)) return false;
    text += std::string("tensor_param ") + spec.stableId + " " + std::to_string(static_cast<int>(v)) + "\n";
  }
  tensorFields(state.tensor, [&](const char* key, const auto& value) {
    text += std::string("tensor_field ") + key + " " + fieldText(value) + "\n";
    return true;
  });
  for (std::size_t i = 0; i < state.tensor.memories.size(); ++i) {
    const auto& memory = state.tensor.memories[i];
    text += "tensor_memory " + std::to_string(i) + " " + (memory.pattern.empty() ? "-" : memory.pattern) +
            " " + (memory.curvesCD.empty() ? "-" : memory.curvesCD) + "\n";
  }
  text += "tensor_end\n";
  return text.size() - start <= tensorSectionLimit;
}

// Le lecteur historique accepte plusieurs séparateurs. La grammaire de la
// section v9 ou v10 impose exactement une espace, des LF et des entiers canoniques.
struct TensorInput {
  std::string_view rest;

  bool take(std::string_view prefix) {
    if (rest.substr(0, prefix.size()) != prefix) return false;
    rest.remove_prefix(prefix.size());
    return true;
  }
  bool read(int& value) {
    if (rest.empty() || rest.front() < '0' || rest.front() > '9') return false;
    const auto* begin = rest.data();
    const auto result = std::from_chars(begin, begin + rest.size(), value);
    if (result.ec != std::errc{} || (begin[0] == '0' && result.ptr != begin + 1)) return false;
    rest.remove_prefix(static_cast<std::size_t>(result.ptr - begin));
    return take("\n");
  }
  bool read(bool& value) {
    int number = 0;
    if (!read(number) || number > 1) return false;
    value = number == 1;
    return true;
  }
  bool read(std::string& value, char delimiter = '\n') {
    const auto n = rest.find(delimiter);
    if (n == 0 || n == std::string_view::npos) return false;
    value.assign(rest.data(), n);
    rest.remove_prefix(n + 1);
    return true;
  }
};

bool readTensorSection(std::string_view tail, int version, PluginState& state, std::string& error) {
  // La section termine nécessairement le projet. Borner la vue avant
  // de copier le moindre champ ou de découper les lignes du séquenceur.
  constexpr std::string_view end = "end\n";
  if (tail.size() > tensorSectionLimit + end.size()) {
    error = "valeur invalide pour TENSOR (> 32 KiB)";
    return false;
  }
  TensorInput input{tail};
  error = "en-tete d'etat invalide (TENSOR)";
  if (!input.take(version == 9 ? "tensor_begin 1\n" : "tensor_begin 2\n")) return false;
  const int count = version == 9 ? idx(ParamId::TensorEnabled) : kTensorEnd;
  for (int i = kNumSoundParams; i < count; ++i) {
    const auto& spec = paramSpec(i);
    int value = 0;
    if (!input.take("tensor_param ") || !input.take(spec.stableId) || !input.take(" ") || !input.read(value) ||
        value < static_cast<int>(spec.minValue) || value > static_cast<int>(spec.maxValue)) {
      error = std::string("valeur invalide pour ") + spec.stableId;
      return false;
    }
    state.params[static_cast<ParamId>(i)] = static_cast<float>(value);
  }
  if (!tensorFields(state.tensor, [&](const char* key, auto& value) {
        if (input.take("tensor_field ") && input.take(key) && input.take(" ") && input.read(value)) return true;
        error = std::string("valeur invalide pour TENSOR ") + key;
        return false;
      })) return false;
  for (std::size_t i = 0; i < state.tensor.memories.size(); ++i) {
    auto& m = state.tensor.memories[i];
    if (!input.take("tensor_memory ") || !input.take(std::to_string(i)) || !input.take(" ") ||
        !input.read(m.pattern, ' ') || !input.read(m.curvesCD)) {
      error = "valeur invalide pour TENSOR #" + std::to_string(i);
      return false;
    }
    if (m.pattern == "-") m.pattern.clear();
    if (m.curvesCD == "-") m.curvesCD.clear();
  }
  if (!input.take("tensor_end\n") || input.rest != end) {
    error = "valeur invalide pour tensor_end / end";
    return false;
  }
  // validateState vérifiera aussi les deux chaînes de chaque mémoire et les champs hors registre.
  state.tensorSection = true;
  error.clear();
  return true;
}

}  // namespace

bool PluginState::hasTensorData() const {
  for (int i = kNumSoundParams; i < kTensorEnd; ++i)
    if (params[static_cast<ParamId>(i)] != paramSpec(i).defaultValue) return true;
  return tensor != TensorState{};
}

const char* qualityName(Quality q) noexcept {
  switch (q) {
    case Quality::Eco: return "Eco";
    case Quality::Normal: return "Normal";
    case Quality::High: return "High";
  }
  return "?";
}

bool CurvePoints::operator==(const CurvePoints& o) const noexcept {
  if (n != o.n) return false;
  for (int k = 0; k < n; ++k)
    if (x[static_cast<size_t>(k)] != o.x[static_cast<size_t>(k)] || y[static_cast<size_t>(k)] != o.y[static_cast<size_t>(k)])
      return false;
  return true;
}

PluginState defaultState() {
  PluginState s;
  s.params = ParamValues::defaults();
  RouteTable t;
  const auto res = t.apply({RouteTable::Op::add(kNodeOP2, kNodeOP1), RouteTable::Op::add(kNodeWT, kNodeOP1),
                            RouteTable::Op::add(kNodeOP1, kNodeWT)});
  (void)res;  // toujours valide (vérifié par les tests)
  s.routes = t.routes();
  s.nextRouteId = t.nextRouteId();
  return s;
}

static const ParamId kArms[9] = {ParamId::FltWtArm, ParamId::FltFmArm, ParamId::FltGlArm, ParamId::DstWt1Arm, ParamId::DstWt2Arm,
                                 ParamId::DstFm1Arm, ParamId::DstFm2Arm, ParamId::DstGl1Arm, ParamId::DstGl2Arm};
std::string base64Encode(const std::uint8_t* data, std::size_t size) { return base64(data, size); }
bool base64Decode(const std::string& text, std::vector<std::uint8_t>& out) { return unbase64(text, out); }

void disarmAutonomous(PluginState& s) noexcept {
  for (ParamId a : kArms) s.params[a] = 0.0f;
}
bool isAutonomyArm(ParamId id) noexcept {
  for (ParamId a : kArms)
    if (a == id) return true;
  return false;
}
bool anyArmed(const PluginState& s) noexcept {
  for (ParamId a : kArms)
    if (s.params.flag(a)) return true;
  return false;
}

static std::string captureSha(const CaptureAsset& c) {
  return sha256Hex(c.data.data(), c.data.size() * sizeof(float)).substr(0, 16);
}

namespace {
constexpr std::string_view pathsHeader = "SUBDESTRUCKT_PATHS 1\n";
static_assert(kPathsVersion == 1 && pathsHeader.size() == 21);
void writePaths(std::string& out, const ScenePaths& paths) {
  out += pathsHeader;
  auto write = [&](std::uint32_t value, int digits) {
    while (digits) out += "0123456789abcdef"[(value >> (4 * --digits)) & 15];
  };
  write(paths.mask, 2);
  write(paths.flags, 2);
  write(paths.division, 2);
  write(paths.reserved, 2);
  write(paths.micros, 8);
  for (const auto& loop : paths.loops)
    for (auto p : loop) { write(p.pan, 4); write(p.level, 4); }
  out += '\n';
}
bool readPaths(std::string_view& rest, ScenePaths& paths) {
  if (rest.substr(0, pathsHeader.size()) != pathsHeader) return false;
  rest.remove_prefix(pathsHeader.size());
  if (rest.size() <= 8209 || rest[8208] != '\n') return false;
  bool valid = true;
  auto read = [&](auto& value) {
    std::uint32_t word = 0;
    for (size_t i = 0; i < 2 * sizeof(value); ++i) {
      char c = rest.front();
      rest.remove_prefix(1);
      word <<= 4;
      if (c >= '0' && c <= '9') word |= unsigned(c - '0');
      else if (c >= 'a' && c <= 'f') word |= unsigned(c - 'a') + 10;
      else valid = false;
    }
    value = static_cast<std::remove_reference_t<decltype(value)>>(word);
  };
  read(paths.mask);
  read(paths.flags);
  read(paths.division);
  read(paths.reserved);
  read(paths.micros);
  for (auto& loop : paths.loops)
    for (auto& p : loop) { read(p.pan); read(p.level); }
  rest.remove_prefix(1);
  return valid && paths != ScenePaths{} && paths.valid() &&
         rest.substr(0, 19) == "SUBDESTRUCKT_STATE " && rest.size() >= 4 &&
         rest.substr(rest.size() - 4) == "end\n";
}
}  // namespace

bool validateState(const PluginState& s, std::string& error) {
  if (!s.paths.valid()) { error = "Invalid FM paths"; return false; }
  for (int i = 0; i < kNumParams; ++i) {
    const auto& spec = paramSpec(i);
    const float v = s.params.v[static_cast<size_t>(i)];
    if (!std::isfinite(v) || v < spec.minValue || v > spec.maxValue) {
      error = std::string("valeur hors plage ou non finie pour ") + spec.stableId;
      return false;
    }
    if (spec.type != ParamType::Float && v != std::round(v)) {
      error = std::string("valeur non entiere pour ") + spec.stableId;
      return false;
    }
  }
  if (!validateTensorState(s.tensor, error)) return false;
  if (!RouteTable::validate(s.routes, s.nextRouteId, error)) return false;
  if (!validAssetId(s.bank)) {
    error = "identifiant de banque invalide";
    return false;
  }
  if (!s.bankRaw.empty()) {
    if (s.bankNx < 1 || s.bankNx > 64 || s.bankNy < 1 || s.bankNy > 16 ||
        s.bankRaw.size() != static_cast<size_t>(s.bankNx) * s.bankNy * 2048 || s.bankName.size() > 64) {
      error = "banque integree : dimensions invalides";
      return false;
    }
    for (float v : s.bankRaw)
      if (!std::isfinite(v) || std::fabs(v) > 1e6f) {
        error = "banque integree : echantillon invalide";
        return false;
      }
    if (userBankId(s.bankNx, s.bankNy, s.bankRaw) != s.bank) {
      error = "banque integree : integrite (SHA-256) non verifiee";
      return false;
    }
  }
  if (!validateModMatrix(s.mod, error)) return false;
  for (size_t i = 0; i < s.captures.size(); ++i) {
    const auto& c = s.captures[i];
    const bool sizeOk = c.kind == 0 ? (c.frames >= 1 && c.frames <= 2 * 400000 && c.data.size() == static_cast<size_t>(c.frames) * 2)
                                    : (c.frames >= 257 && c.frames <= 2049 && c.data.size() == static_cast<size_t>(c.frames) * 2);
    if (c.slot < 0 || c.slot > 5 || (c.kind != 0 && c.kind != 1) || !sizeOk || !(c.sampleRate >= 8000.0 && c.sampleRate <= 768000.0)) {
      error = "capture invalide";
      return false;
    }
    for (size_t j = 0; j < i; ++j)
      if (s.captures[j].slot == c.slot) {
        error = "capture dupliquee pour un emplacement";
        return false;
      }
    for (float v : c.data)
      if (!std::isfinite(v) || std::fabs(v) > 1e4f || (c.kind == 1 && v < 0.0f)) {
        error = "capture : valeur invalide";
        return false;
      }
  }
  for (const auto& c : s.lfoCurves)
    if (!curveValid(c)) {
      error = "courbe LFO invalide";
      return false;
    }
  for (const auto& n : s.macroNames)
    if (n.size() > 64) {
      error = "nom de macro trop long";
      return false;
    }
  return true;
}

std::string encodeState(const PluginState& state, const std::string& writer, StateScope scope) {
  std::string o;
  if (state.paths != ScenePaths{}) {
    if (!state.paths.valid()) return {};
    writePaths(o, state.paths);
  }
  const bool tensorLink = std::any_of(state.mod.routes.begin(), state.mod.routes.end(), isTensorRoute);
  const bool topologyOff = std::any_of(state.routes.begin(), state.routes.end(), [](const Route& r) { return !r.enabled; });
  // Avec une liaison, un lecteur v8 restitue implicitement ON. Comparer
  // le bit exact pour que toute valeur invalide passe aussi par la validation.
  const bool extended = [&] {
    for (auto id : {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType})
      if (state.params[id] > 4) return true;
    for (int i = kTensorEnd; i < kNumParams; ++i)
      if (floatBits(state.params.v[static_cast<size_t>(i)]) != floatBits(paramSpec(i).defaultValue)) return true;
    return std::any_of(state.mod.routes.begin(), state.mod.routes.end(),
                       [](const ModRoute& r) { return isFormantParam(r.dest); });
  }();
  const bool writeTensor = scope == StateScope::Daw && [&] {
    if (extended) return true;
    if (state.params[ParamId::TensorEnabled] != (tensorLink ? 1.f : 0.f)) return true;
    for (int i = kNumSoundParams; i < idx(ParamId::TensorEnabled); ++i)
      if (state.params[static_cast<ParamId>(i)] != paramSpec(i).defaultValue) return true;
    return state.tensor != TensorState{};
  }();
  const int writtenVersion = extended ? 11 : writeTensor ? 10 : tensorLink ? 8 : topologyOff ? 7 : 6;
  o += "SUBDESTRUCKT_STATE " + std::to_string(writtenVersion) + "\n";
  o += "writer " + (writer.empty() ? std::string("-") : writer) + "\n";
  o += std::string("scope ") + (scope == StateScope::Daw ? "daw" : "preset") + "\n";
  char buf[200];
  for (int i = 0; i < (extended ? kNumParams : kNumSoundParams); ++i) {
    if (!soundIndex(i)) continue;
    const float v = state.params.v[static_cast<size_t>(i)];
    // la valeur lisible est informative uniquement (la lecture utilise les bits)
    std::snprintf(buf, sizeof buf, "param %s 0x%08x %.9g\n", paramSpec(i).stableId, static_cast<unsigned>(floatBits(v)),
                  static_cast<double>(v));
    o += buf;
  }
  o += "topology next=" + std::to_string(state.nextRouteId) + "\n";
  std::vector<Route> r = state.routes;
  std::sort(r.begin(), r.end(), [](const Route& a, const Route& b) { return a.id < b.id; });
  for (const auto& x : r)
    o += "route " + std::to_string(x.id) + " " + nodeName(x.src) + " " + portName(x.dst) + " " +
         std::string(1, classLetter(x.cls)) + (x.enabled ? "\n" : " enabled=0\n");
  o += "bank " + state.bank + "\n";
  if (!state.bankRaw.empty())
    o += "bankdata " + std::to_string(state.bankNx) + " " + std::to_string(state.bankNy) + " " + bytesHex(state.bankName) + " " +
         base64(reinterpret_cast<const std::uint8_t*>(state.bankRaw.data()), state.bankRaw.size() * sizeof(float)) + "\n";
  o += "modnext " + std::to_string(state.mod.nextId) + "\n";
  for (const auto& m : state.mod.routes) {
    o += "mod " + std::to_string(m.id) + " " + modSourceName(m.source) + " " +
         (m.dest == ParamId::Count ? std::string("-") : std::string(paramSpec(m.dest).stableId)) + " " + hex32(m.depth) +
         " " + std::to_string(static_cast<int>(m.curve)) + " " + (m.polarity == ModPolarity::Centered ? "C" : "F") + " " +
         (m.invert ? "1" : "0") + " " + hex32(m.offset) + " " + modSourceName(m.via) + " " + hex32(m.viaAmount) + " " +
         hex32(m.smoothMs) + " " + (m.rate == ModRate::Audio ? "A" : "C") + " " + (m.enabled ? "1" : "0") + " " +
         (m.locked ? "1" : "0") + " " + std::to_string(m.numPoints);
    for (int k = 0; k < m.numPoints; ++k) o += " " + hex32(m.px[static_cast<size_t>(k)]) + " " + hex32(m.py[static_cast<size_t>(k)]);
    o += "\n";
  }
  for (int k = 0; k < 4; ++k) o += "macroname " + std::to_string(k + 1) + " " + bytesHex(state.macroNames[static_cast<size_t>(k)]) + "\n";
  for (int k = 0; k < 4; ++k) {
    const auto& c = state.lfoCurves[static_cast<size_t>(k)];
    o += "lfocurve " + std::to_string(k + 1) + " " + std::to_string(c.n);
    for (int j = 0; j < c.n; ++j) o += " " + hex32(c.x[static_cast<size_t>(j)]) + " " + hex32(c.y[static_cast<size_t>(j)]);
    o += "\n";
  }
  for (const auto& c : state.captures) {
    std::uint64_t fsb;
    std::memcpy(&fsb, &c.sampleRate, 8);
    o += "capture " + std::to_string(c.slot) + " " + (c.kind == 0 ? "D2" : "S2") + " " + hex64(fsb) + " " + std::to_string(c.frames) + " " +
         captureSha(c) + " " + base64(reinterpret_cast<const std::uint8_t*>(c.data.data()), c.data.size() * sizeof(float)) + "\n";
  }
  o += "seed " + hex64(state.seed) + " " + hex64(state.streamCounters[0]) + " " + hex64(state.streamCounters[1]) + " " +
       hex64(state.streamCounters[2]) + "\n";
  if (scope == StateScope::Daw)
    o += std::string("instance quality=") + qualityName(state.instance.quality) +
         " drone=" + (state.instance.drone ? "1" : "0") + " drone_restore=" + (state.instance.droneRestore ? "1" : "0") +
         "\n";
  if (writeTensor && !appendTensorSection(o, state)) return {};
  o += "end\n";
  return o;
}

bool decodeState(const std::string& text, PluginState& out, std::string& error) {
  PluginState s;  // défauts : migration implicite des sections absentes du format v1
  s.mod = ModMatrixState{};
  std::array<bool, kNumParams> seen{};
  bool haveTopology = false, haveEnd = false, haveScope = false, haveInstance = false, haveModNext = false;
  int version = 0;
  std::string_view rest = text;
  if (rest.substr(0, 19) == "SUBDESTRUCKT_PATHS " && !readPaths(rest, s.paths)) {
    error = "Unknown or invalid PATHS envelope";
    return false;
  }
  std::string line;
  auto nextNonEmpty = [&]() -> const std::string* {
    while (!rest.empty()) {
      const auto n = rest.find('\n');
      line.assign(rest.substr(0, n));
      rest.remove_prefix(n == std::string_view::npos ? rest.size() : n + 1);
      if (line.find_first_not_of(" \t\r") != std::string::npos) return &line;
    }
    return nullptr;
  };
  const std::string* first = nextNonEmpty();
  if (!first) {
    error = "etat vide";
    return false;
  }
  {
    const auto w = splitWords(*first);
    std::uint32_t ver = 0;
    if (w.size() != 2 || w[0] != "SUBDESTRUCKT_STATE" || !parseUnsigned(w[1], ver) || ver == 0) {
      error = "en-tete d'etat invalide";
      return false;
    }
    if (ver > static_cast<std::uint32_t>(kStateVersion)) {
      error = "etat ecrit par une version plus recente (format " + w[1] + ") : refuse, aucune lecture des formats futurs";
      return false;
    }
    version = static_cast<int>(ver);
  }
  const bool v1 = version == 1;
  auto fail = [&](const std::string& why) {
    error = why;
    return false;
  };
  while (const std::string* l = nextNonEmpty()) {
    const auto w = splitWords(*l);
    if (haveEnd) return fail("contenu apres 'end'");
    const std::string& k = w[0];
    if (k == "writer") continue;
    if (k == "param") {
      if (haveTopology || w.size() != 4) return fail("ligne param invalide");
      ParamId id;
      if (!findParam(w[1], id)) return fail("parametre inconnu : " + w[1]);
      if (isTensorParam(id)) return fail("ligne param invalide (TENSOR) " + w[1]);
      const auto& spec = paramSpec(id);
      if (spec.version > version) return fail("parametre " + w[1] + " absent du format " + std::to_string(version));
      std::uint32_t bits;
      if (!parseHex32(w[2], bits)) return fail("valeur invalide pour " + w[1]);
      const float v = bitsFloat(bits);
      if (!std::isfinite(v) || v < spec.minValue || v > spec.maxValue) return fail("valeur hors plage ou non finie pour " + w[1]);
      if (version < 11 && filterTypeId(id) && v > 4) return fail("Unsupported filter type for this state version");
      if (seen[static_cast<size_t>(id)]) return fail("parametre duplique : " + w[1]);
      seen[static_cast<size_t>(id)] = true;
      s.params[id] = v;
    } else if (k == "scope" && !v1) {
      if (haveScope || haveTopology || w.size() != 2 || (w[1] != "daw" && w[1] != "preset")) return fail("ligne scope invalide");
      haveScope = true;
      s.hasInstance = w[1] == "daw";
      if ((version == 9 || version == 10) && !s.hasInstance) return fail("ligne scope invalide (TENSOR v" + std::to_string(version) + ", preset)");
    } else if (k == "topology") {
      std::uint32_t nx = 0;
      if (haveTopology || w.size() != 2 || w[1].rfind("next=", 0) != 0 || !parseUnsigned(w[1].substr(5), nx) || nx == 0)
        return fail("ligne topology invalide");
      haveTopology = true;
      s.nextRouteId = nx;
    } else if (k == "route") {
      if (!haveTopology || (w.size() != 5 && !(version >= 7 && w.size() == 6))) return fail("ligne route invalide");
      Route r;
      if (!parseUnsigned(w[1], r.id)) return fail("identifiant de route invalide");
      r.src = nodeFromName(w[2]);
      r.dst = portFromName(w[3]);
      if (v1 && (r.src > kNodeOP2 || r.dst > kNodeOP2)) return fail("noeud inconnu du format 1");
      if (w[4] == "I")
        r.cls = CausalClass::Immediate;
      else if (w[4] == "D")
        r.cls = CausalClass::Delayed;
      else
        return fail("classe causale invalide");
      if (w.size() == 6) {
        if (w[5] != "enabled=0" && w[5] != "enabled=1") return fail("activation de route invalide");
        r.enabled = w[5] == "enabled=1";
      }
      s.routes.push_back(r);
    } else if (k == "bank" && !v1) {
      if (w.size() != 2 || !validAssetId(w[1])) return fail("ligne bank invalide");
      s.bank = w[1];
    } else if (k == "bankdata" && !v1) {
      std::uint32_t nx = 0, ny = 0;
      std::vector<std::uint8_t> bytes;
      if (w.size() != 5 || !parseUnsigned(w[1], nx) || !parseUnsigned(w[2], ny) || !hexBytes(w[3], s.bankName) || !unbase64(w[4], bytes) ||
          bytes.size() % 4 || nx < 1 || nx > 64 || ny < 1 || ny > 16 || bytes.size() / 4 != static_cast<size_t>(nx) * ny * 2048)
        return fail("ligne bankdata invalide");
      s.bankNx = static_cast<int>(nx);
      s.bankNy = static_cast<int>(ny);
      s.bankRaw.resize(bytes.size() / 4);
      std::memcpy(s.bankRaw.data(), bytes.data(), bytes.size());
    } else if (k == "capture" && !v1) {
      CaptureAsset c;
      std::uint32_t slot = 0, frames = 0;
      std::uint64_t fsb = 0;
      std::vector<std::uint8_t> bytes;
      if (w.size() != 7 || !parseUnsigned(w[1], slot) || (w[2] != "D2" && w[2] != "S2") || !parseHex64(w[3], fsb) ||
          !parseUnsigned(w[4], frames) || !unbase64(w[6], bytes) || bytes.size() % 4)
        return fail("ligne capture invalide");
      c.slot = static_cast<int>(slot);
      c.kind = w[2] == "D2" ? 0 : 1;
      std::memcpy(&c.sampleRate, &fsb, 8);
      c.frames = static_cast<int>(frames);
      c.data.resize(bytes.size() / 4);
      std::memcpy(c.data.data(), bytes.data(), bytes.size());
      if (captureSha(c) != w[5]) return fail("capture : integrite (SHA-256) non verifiee");
      s.captures.push_back(std::move(c));
    } else if (k == "modnext" && !v1) {
      std::uint32_t n = 0;
      if (haveModNext || w.size() != 2 || !parseUnsigned(w[1], n) || n == 0) return fail("ligne modnext invalide");
      haveModNext = true;
      s.mod.nextId = n;
    } else if (k == "mod" && !v1) {
      if (!haveModNext || w.size() < 16) return fail("ligne mod invalide");
      ModRoute m;
      std::uint32_t u = 0;
      if (!parseUnsigned(w[1], m.id)) return fail("identifiant de modulation invalide");
      if (!modSourceFromName(w[2], m.source) || !modSourceFromName(w[9], m.via)) return fail("source de modulation inconnue");
      if (version < 8 && isTensorRoute(m)) return fail("source ou Via TENSOR absente du format " + std::to_string(version));
      ParamId dest;
      if (w[3] == "-")
        m.dest = ParamId::Count;
      else if (findParam(w[3], dest))
        m.dest = dest;
      else
        return fail("destination de modulation inconnue : " + w[3]);
      if (version < 11 && isFormantParam(m.dest)) return fail("Unsupported modulation target for this state version");
      if (!parseFloatHex(w[4], m.depth) || !parseUnsigned(w[5], u) || u >= static_cast<std::uint32_t>(ModCurve::Count))
        return fail("ligne mod invalide (profondeur/courbe)");
      m.curve = static_cast<ModCurve>(u);
      if (w[6] != "C" && w[6] != "F") return fail("polarite invalide");
      m.polarity = w[6] == "C" ? ModPolarity::Centered : ModPolarity::Free;
      if (w[7] != "0" && w[7] != "1") return fail("inversion invalide");
      m.invert = w[7] == "1";
      if (!parseFloatHex(w[8], m.offset) || !parseFloatHex(w[10], m.viaAmount) || !parseFloatHex(w[11], m.smoothMs))
        return fail("ligne mod invalide (valeurs)");
      if (w[12] != "C" && w[12] != "A") return fail("rate invalide");
      m.rate = w[12] == "A" ? ModRate::Audio : ModRate::Control;
      if ((w[13] != "0" && w[13] != "1") || (w[14] != "0" && w[14] != "1")) return fail("drapeaux invalides");
      m.enabled = w[13] == "1";
      m.locked = w[14] == "1";
      if (!parseUnsigned(w[15], u) || u < 2 || u > static_cast<std::uint32_t>(kMaxCurvePoints) || w.size() != 16 + 2 * u)
        return fail("points de courbe invalides");
      m.numPoints = static_cast<std::uint8_t>(u);
      for (std::uint32_t p = 0; p < u; ++p)
        if (!parseFloatHex(w[16 + 2 * p], m.px[p]) || !parseFloatHex(w[17 + 2 * p], m.py[p])) return fail("point invalide");
      s.mod.routes.push_back(m);
    } else if (k == "macroname" && !v1) {
      std::uint32_t n = 0;
      std::string name;
      if (w.size() != 3 || !parseUnsigned(w[1], n) || n < 1 || n > 4 || !hexBytes(w[2], name)) return fail("ligne macroname invalide");
      s.macroNames[n - 1] = name;
    } else if (k == "lfocurve" && !v1) {
      std::uint32_t n = 0, c = 0;
      if (w.size() < 3 || !parseUnsigned(w[1], n) || n < 1 || n > 4 || !parseUnsigned(w[2], c) || c < 2 ||
          c > static_cast<std::uint32_t>(kMaxCurvePoints) || w.size() != 3 + 2 * c)
        return fail("ligne lfocurve invalide");
      CurvePoints cp;
      cp.n = static_cast<std::uint8_t>(c);
      for (std::uint32_t p = 0; p < c; ++p)
        if (!parseFloatHex(w[3 + 2 * p], cp.x[p]) || !parseFloatHex(w[4 + 2 * p], cp.y[p])) return fail("point invalide");
      s.lfoCurves[n - 1] = cp;
    } else if (k == "seed" && !v1) {
      if (w.size() != 5 || !parseHex64(w[1], s.seed) || !parseHex64(w[2], s.streamCounters[0]) ||
          !parseHex64(w[3], s.streamCounters[1]) || !parseHex64(w[4], s.streamCounters[2]))
        return fail("ligne seed invalide");
    } else if (k == "instance" && !v1) {
      if (haveInstance || w.size() != 4) return fail("ligne instance invalide");
      haveInstance = true;
      if (w[1] == "quality=Eco")
        s.instance.quality = Quality::Eco;
      else if (w[1] == "quality=Normal")
        s.instance.quality = Quality::Normal;
      else if (w[1] == "quality=High")
        s.instance.quality = Quality::High;
      else
        return fail("qualite invalide");
      if (w[2] != "drone=0" && w[2] != "drone=1") return fail("drone invalide");
      if (w[3] != "drone_restore=0" && w[3] != "drone_restore=1") return fail("drone_restore invalide");
      s.instance.drone = w[2] == "drone=1";
      s.instance.droneRestore = w[3] == "drone_restore=1";
      if (version >= 9) {
        if (!readTensorSection(rest, version, s, error)) return false;
        haveEnd = true;
        rest = {};
      }
    } else if (k == "end") {
      haveEnd = true;
    } else {
      return fail("ligne inconnue : " + k);
    }
  }
  if (!haveEnd || !haveTopology) return fail("etat incomplet");
  if (!v1 && (!haveScope || !haveModNext)) return fail("etat incomplet (scope/modnext)");
  if (!v1 && s.hasInstance != haveInstance) return fail("section instance incoherente avec le scope");
  if (version >= 9 && s.hasInstance != s.tensorSection) return fail("etat incomplet (TENSOR v" + std::to_string(version) + ")");
  for (int i = 0; i < kNumParams; ++i)
    if (soundIndex(i) && !seen[static_cast<size_t>(i)] && paramSpec(i).version <= version)
      return fail(std::string("parametre manquant : ") + paramSpec(i).stableId);
  if (v1) s.hasInstance = false;  // 0.1.0-b5 : aucune préférence d'instance enregistrée
  // migration explicite vers le format 4 (ARCH-G4.3, RF-04) : tout état ou preset antérieur conserve le rendu historique
  // du Feedback D2 (Legacy) ; les nouvelles instances et les états de format 4 portent leur mode explicitement
  if (version < 4)
    for (ParamId id : {ParamId::DstWt1D2FbMode, ParamId::DstWt2D2FbMode, ParamId::DstFm1D2FbMode, ParamId::DstFm2D2FbMode,
                       ParamId::DstGl1D2FbMode, ParamId::DstGl2D2FbMode})
      s.params[id] = 0.0f;
  if (!validateState(s, error)) return false;
  std::sort(s.routes.begin(), s.routes.end(), [](const Route& a, const Route& b) { return a.id < b.id; });
  if (s.hasInstance && (version == 8 || version == 9)) {
    const bool memory = std::any_of(s.tensor.memories.begin(), s.tensor.memories.end(),
                                    [](const auto& m) { return !m.pattern.empty() || !m.curvesCD.empty(); });
    const bool linked = std::any_of(s.mod.routes.begin(), s.mod.routes.end(), isTensorRoute);
    s.params[ParamId::TensorEnabled] = (memory || linked) ? 1.f : 0.f;
  }
  s.sourceVersion = version;
  out = std::move(s);
  return true;
}

}  // namespace sbd

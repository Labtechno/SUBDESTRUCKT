// T3. Vérifier la projection de projet indépendamment de la portée de son.
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/StateCodec.h"
#include "core/TensorComposition.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <random>
#include <set>
#include <sstream>
#include <string>

namespace {
namespace project {
using namespace sbd;
constexpr auto writer = "T3-STATE-01";
static_assert(kNumSoundParams == 735 && kTensorEnd == 782 && kNumParams == 788 && kStateVersion == 11);
static_assert(idx(ParamId::TensorEnabled) == 781);

std::string header(int v) { return "SUBDESTRUCKT_STATE " + std::to_string(v) + "\n"; }

PluginState sound(int version) {
  auto s = defaultState();
  s.params[ParamId::WtX] = 0.125f;
  s.instance = {Quality::High, true, true};
  s.streamCounters = {99, 17, 10000000000ULL};
  if (version >= 7) s.routes.front().enabled = false;
  s.params[ParamId::TensorEnabled] = version == 8 ? 1 : 0;
  ModRoute route;
  route.source = ModSource::Lfo1;
  route.dest = ParamId::WtY;
  route.depth = -0.75f;
  route.via = version == 8 ? ModSource::TensorD : ModSource::Velocity;
  route.enabled = false;
  route.viaAmount = 0;
  TK_CHECK(modAdd(s.mod, route).ok);
  return s;
}

TensorMemory memory(unsigned n, int length) {
  tensor::Pattern p;
  p.length = static_cast<std::uint8_t>(length);
  for (int step = 0; step < 64; ++step) {
    const bool high = step % 2 == 0;
    p.steps[step] = high ? 255 : 0;
    p.articulation[step] = {std::uint8_t(high ? 127 : 1), std::uint8_t(high ? 99 : 1),
                            high, std::uint8_t(high ? 100 : 0)};
    for (int c = 0; c < 4; ++c) {
      auto& curve = p.curves[c];
      curve.linear = (n & (1u << c)) != 0;
      curve.original[step] = high ? 65535 : 0;
    }
  }
  p.steps[63] = static_cast<std::uint8_t>(128 + n % 128);
  p.curves[3].original[63] = static_cast<std::uint16_t>(n);
  char b[1031], c[517];
  tensor::encodePattern(p, b);
  tensor::encodeExtraCurves(p, c);
  return {b, c};
}

void changeField(TensorState& t, int i) {
  // mutation_distribution n'admet que near. Son refus est exercé dans BAD.
  switch (i) {
    case 0: t.editMemory = 15; break;
    case 1: t.editFollow = false; break;
    case 2: t.randomGenerationVersion = "01"; break;
    case 3: t.alterGenerationVersion = "02"; break;
    case 4: t.compositionState = "01FFFFFFFFFFFFFFFF"; break;
    case 5: t.randomV3Config = "007F0E0B6464"; break;
    case 6: t.randomScope = 5; break;
    case 7: t.alterScope = 6; break;
    case 8: t.alterAmount = 100; break;
    case 9: t.alterMode = 1; break;
    case 10: t.curveCharacter = 1; break;
  }
}

void changeParam(PluginState& s, int i) {
  const auto& spec = paramSpec(i);
  s.params[static_cast<ParamId>(i)] = spec.defaultValue == spec.maxValue ? spec.minValue : spec.maxValue;
}

PluginState complete(int version) {
  auto s = sound(version);
  for (int i = 735; i < 782; ++i) changeParam(s, i);
  for (int i = 0; i < 11; ++i) changeField(s.tensor, i);
  for (unsigned i = 0; i < 16; ++i) s.tensor.memories[i] = memory(i, 64);
  return s;
}

void clearProject(PluginState& s, bool implicit = false) {
  s.tensor = {};
  for (int i = 735; i < 782; ++i) s.params[static_cast<ParamId>(i)] = paramSpec(i).defaultValue;
  if (implicit) s.params[ParamId::TensorEnabled] = 1;
}

// Construire le texte attendu à partir des entrées, sans le sérialiseur v9/v10.
std::string section(const PluginState& s, int version) {
  std::ostringstream o;
  o << (version == 9 ? "tensor_begin 1\n" : "tensor_begin 2\n");
  for (int i = 735; i < 781; ++i)
    o << "tensor_param " << paramSpec(i).stableId << ' ' << static_cast<int>(s.params[static_cast<ParamId>(i)]) << '\n';
  if (version == 10) o << "tensor_param tensor.enabled " << int(s.params[ParamId::TensorEnabled]) << '\n';
  const auto& t = s.tensor;
  o << "tensor_field mutation_distribution near\n"
    << "tensor_field edit_memory " << t.editMemory << '\n'
    << "tensor_field edit_follow " << int(t.editFollow) << '\n'
    << "tensor_field random_generation_version " << t.randomGenerationVersion << '\n'
    << "tensor_field alter_generation_version " << t.alterGenerationVersion << '\n'
    << "tensor_field composition_state " << t.compositionState << '\n'
    << "tensor_field random_v3_config " << t.randomV3Config << '\n'
    << "tensor_field random_scope " << t.randomScope << '\n'
    << "tensor_field alter_scope " << t.alterScope << '\n'
    << "tensor_field alter_amount " << t.alterAmount << '\n'
    << "tensor_field alter_mode " << t.alterMode << '\n'
    << "tensor_field curve_character " << t.curveCharacter << '\n';
  for (std::size_t i = 0; i < 16; ++i) {
    const auto& m = t.memories[i];
    o << "tensor_memory " << i << ' ' << (m.pattern.empty() ? "-" : m.pattern)
      << ' ' << (m.curvesCD.empty() ? "-" : m.curvesCD) << '\n';
  }
  o << "tensor_end\n";
  return o.str();
}

void presetLines(const PluginState& s, int version) {
  auto expected = s;
  clearProject(expected);
  expected.instance = {};
  const auto preset = encodeState(s, writer, StateScope::Preset);
  std::istringstream input(preset);
  std::string line, error;
  TK_CHECK(preset.rfind(header(version), 0) == 0 && preset == encodeState(expected, writer, StateScope::Preset));
  int param = 0;
  while (std::getline(input, line)) {
    TK_CHECK(line.rfind("tensor_", 0) != 0 && line.rfind("instance ", 0) != 0);
    if (line.rfind("param ", 0) != 0) continue;
    TK_CHECK(param < 735 && line.rfind(std::string("param ") + paramSpec(param).stableId + " ", 0) == 0);
    ++param;
  }
  PluginState loaded = s;
  TK_CHECK(param == 735 && decodeState(preset, loaded, error) && !loaded.hasInstance && !loaded.tensorSection &&
           loaded == expected && encodeState(loaded, writer, StateScope::Preset) == preset);
}

// Le corps sonore est celui de la version minimale, y compris le ON implicite de v8.
// Les deux sections sont construites par le banc, sans écrivain v9 dans le produit.
std::string projectText(const PluginState& s, int minimal, int version) {
  auto base = s;
  clearProject(base, minimal == 8);
  const auto original = encodeState(base, writer);
  const auto payload = section(s, version);
  if (!TK_CHECK(original.rfind(header(minimal), 0) == 0 && original.size() > 4 &&
                original.substr(original.size() - 4) == "end\n" && payload.size() <= 32768)) return {};
  const auto prefix = header(minimal).size();
  return header(version) + original.substr(prefix, original.size() - prefix - 4) + payload + "end\n";
}

bool roundTrip(const PluginState& s, int minimal, PluginState& loaded, bool historical = true) {
  std::string error;
  auto base = s;
  clearProject(base, minimal == 8);
  const auto original = encodeState(base, writer);
  if (historical) {
    auto expected = s;
    bool enabled = minimal == 8;
    for (const auto& m : s.tensor.memories) enabled |= !m.pattern.empty() || !m.curvesCD.empty();
    expected.params[ParamId::TensorEnabled] = enabled ? 1 : 0;
    const auto old = projectText(s, minimal, 9);
    auto migrated = s;
    migrated.params[ParamId::TensorEnabled] = enabled ? 0 : 1;
    if (!TK_CHECK(decodeState(old, migrated, error) && migrated.tensorSection && migrated.hasInstance &&
                  migrated.sourceVersion == 9 && migrated == expected && projectText(migrated, minimal, 9) == old))
      return false;
    const auto saved = encodeState(migrated, writer);
    TK_CHECK(saved == projectText(expected, minimal, 10));
    TK_CHECK(decodeState(saved, loaded, error) && loaded.sourceVersion == 10 && loaded.tensorSection &&
             loaded.hasInstance && loaded == expected && encodeState(loaded, writer) == saved);
  }
  const auto text = encodeState(s, writer);
  TK_CHECK(text == projectText(s, minimal, 10));
  const bool offAlone = minimal == 8 && !s.params.flag(ParamId::TensorEnabled) && !historical && s.tensor == TensorState{};
  if (!TK_CHECK(s.hasTensorData() == !offAlone && decodeState(text, loaded, error))) {
    tk::info("T3-STATE-01 : %s", error.c_str());
    return false;
  }
  TK_CHECK(loaded.tensorSection && loaded.hasInstance && loaded.sourceVersion == 10 && loaded == s);
  TK_CHECK(encodeState(loaded, writer) == text);
  auto reset = loaded;
  clearProject(reset, minimal == 8);
  TK_CHECK(reset.hasTensorData() == (minimal == 8) && reset.tensorSection && encodeState(reset, writer) == original);
  TK_CHECK(decodeState(original, reset, error) && !reset.tensorSection && reset.sourceVersion == minimal && reset == base);
  presetLines(s, minimal);
  return true;
}

void historicalStrings() {
  const auto full = memory(9, 1);
  constexpr int sizes[]{0, 132, 646, 902, 1030};
  for (int i = 0; i < 5; ++i)
    for (bool cd : {false, true}) {
      auto s = sound(6);
      auto& m = s.tensor.memories[0];
      m.pattern = full.pattern.substr(0, static_cast<std::size_t>(sizes[i]));
      if (i) m.pattern[1] = "01235"[i];
      if (cd) m.curvesCD = full.curvesCD;
      s.tensor.editMemory = 4;
      PluginState loaded;
      if (roundTrip(s, 6, loaded)) {
        TK_CHECK(m == loaded.tensor.memories[0]);
        tensor::Pattern decoded;
        TK_CHECK(loaded.tensor.memories[0].decode(decoded));
        if (i) TK_CHECK(decoded.length == 1 && decoded.steps[63] == 137);
        if (cd) TK_CHECK(decoded.curves[3].original[63] == 9 && decoded.curves[3].linear);
      }
    }
  auto s = sound(6);
  char b[1031], c[517];
  tensor::encodePattern({}, b);
  tensor::encodeExtraCurves({}, c);
  PluginState loaded;
  s.tensor.memories[0].pattern = b;
  roundTrip(s, 6, loaded);
  s.tensor.memories[0] = {"", c};
  roundTrip(s, 6, loaded);
  // Une section physique reste repérable même si tous ses champs sont au défaut.
  auto base = sound(6);
  const auto old = encodeState(base, writer);
  std::string error;
  for (int version : {9, 10}) {
    const auto bytes = projectText(base, 6, version);
    TK_CHECK(decodeState(bytes, loaded, error) && loaded.tensorSection && !loaded.hasTensorData() &&
             loaded.sourceVersion == version && loaded == base && encodeState(loaded, writer) == old);
  }
}

void stateTests() {
  const int start = tk::state().failures;
  int isolated = 0, switches = 0, draws[2]{};
  for (int v : {6, 7, 8}) {
    const auto base = sound(v);
    PluginState loaded;
    for (int i = 735; i < 781; ++i) {
      auto s = base;
      changeParam(s, i);
      if (roundTrip(s, v, loaded)) ++isolated;
    }
    for (int i = 0; i < 11; ++i) {
      auto s = base;
      changeField(s.tensor, i);
      if (roundTrip(s, v, loaded)) ++isolated;
    }
    for (unsigned i = 0; i < 16; ++i)
      for (bool cd : {false, true}) {
        auto s = base;
        auto& m = s.tensor.memories[i];
        const auto full = memory(i, 64);
        if (cd) m.curvesCD = full.curvesCD;
        else m.pattern = full.pattern;
        if (roundTrip(s, v, loaded)) ++isolated;
      }
    roundTrip(complete(v), v, loaded);
    auto toggled = base;
    toggled.params[ParamId::TensorEnabled] = v == 8 ? 0 : 1;
    if (roundTrip(toggled, v, loaded, false)) ++switches;
  }
  historicalStrings();
  std::mt19937 rng(0x714CEu), switchesRng(0x714CFu);
  for (int i = 0; i < 300; ++i) {
    const int v = 6 + i % 3;
    auto s = sound(v);
    for (int p = 735; p < 781; ++p) {
      const auto top = static_cast<unsigned>(paramSpec(p).maxValue);
      s.params[static_cast<ParamId>(p)] = static_cast<float>(rng() % (top + 1));
    }
    auto& t = s.tensor;
    t.editMemory = static_cast<int>(rng() % 16);
    t.editFollow = (rng() & 1u) != 0;
    t.alterScope = 0;
    t.alterAmount = 1 + static_cast<int>(rng() % 100);
    t.alterMode = static_cast<int>(rng() % 2);
    t.curveCharacter = static_cast<int>(rng() % 2);
    char count[19];
    const auto high = static_cast<unsigned>(rng() & 0x7fffffffu);
    std::snprintf(count, sizeof count, "01%08X%08X", high, static_cast<unsigned>(rng()));
    t.compositionState = count;
    for (unsigned m = 0; m < 16; ++m) {
      const auto n = static_cast<unsigned>(rng() & 0xfff0u) + m;
      t.memories[m] = memory(n, 1 + static_cast<int>(rng() % 64));
    }
    // Deux passages sans décaler un seul tirage historique. Toutes les mémoires
    // de la série v9 sont remplies, la migration doit activer la lecture.
    const auto initial = s;
    for (int campaign : {0, 1}) {
      s = initial;
      s.params[ParamId::TensorEnabled] = campaign == 0 ? 1.0f : static_cast<float>(switchesRng() & 1u);
      PluginState loaded;
      if (!roundTrip(s, v, loaded, campaign == 0)) continue;
      if (campaign == 0) {
        std::string error;
        if (!TK_CHECK(decodeState(projectText(s, v, 9), loaded, error) && loaded.sourceVersion == 9 && loaded == s))
          continue;
      }
      const auto action = i % 2 ? TensorAction::Random : TensorAction::Alter;
      const auto master = [](const PluginState& p) {
        return (static_cast<std::uint32_t>(p.params[ParamId::TensorMasterSeedHi]) << 16) |
               static_cast<std::uint32_t>(p.params[ParamId::TensorMasterSeedLo]);
      };
      const auto expected = composeTensor(s.tensor, s.tensor.editMemory, master(s), action);
      const auto replay = composeTensor(loaded.tensor, loaded.tensor.editMemory, master(loaded), action);
      if (TK_CHECK(expected.changed() && replay.changed() && expected.derived == replay.derived && s == loaded &&
                   encodeState(s, writer) == encodeState(loaded, writer))) ++draws[campaign];
    }
  }
  TK_CHECK(isolated == 3 * (46 + 11 + 32) && switches == 3 && draws[0] == 300 && draws[1] == 300);
  tk::result("T3-STATE-01", tk::state().failures == start,
             "%d + %d differences isolees, 16 memoires B1/B2/B3/B5/C1, v9/v10 vers v6/v7/v8, presets et %d + %d tirages exacts",
             isolated, switches, draws[0], draws[1]);
}

// Les anciens en-têtes doivent rester lisibles sans la section de projet.
std::string previous(int version) {
  std::istringstream input(encodeState(sound(std::max(version, 6)), writer));
  std::string result = header(version), line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.rfind("param ", 0) == 0) {
      ParamId id;
      if (!TK_CHECK(findParam(line.substr(6, line.find(' ', 6) - 6), id))) return {};
      if (paramSpec(id).version > version) continue;
    } else if (version == 1 && line.rfind("writer ", 0) != 0 && line.rfind("topology ", 0) != 0 &&
               line.rfind("route ", 0) != 0 && line != "end") continue;
    result += line + "\n";
  }
  return result;
}

void badSeries(int format, int& refused, int& cuts) {
  const auto full = complete(6);
  const auto text = projectText(full, 6, format);
  const auto payload = section(full, format);
  const auto sectionAt = text.find(payload);
  auto sentinel = complete(8);
  sentinel.sourceVersion = 4;
  sentinel.tensorSection = true;
  sentinel.hasInstance = false;
  sentinel.tensor.memories[3] = memory(35, 7);
  const auto before = encodeState(sentinel, writer);
  std::string error;
  PluginState control;
  if (!TK_CHECK(sectionAt != std::string::npos && decodeState(text, control, error) && control == full)) {
    tk::info("T3-BAD-01 : temoin v%d invalide", format);
    return;
  }
  const auto reject = [&](const std::string& bytes) {
    auto out = sentinel;
    error.clear();
    const bool accepted = decodeState(bytes, out, error);
    if (TK_CHECK(!accepted && !error.empty() && out == sentinel && out.sourceVersion == sentinel.sourceVersion &&
                 out.tensorSection == sentinel.tensorSection && out.hasInstance == sentinel.hasInstance &&
                 encodeState(out, writer) == before)) ++refused;
    else tk::info("T3-BAD-01 : cas %d, taille %zu, diagnostic %s", refused + 1, bytes.size(), error.c_str());
  };
  const auto replace = [&](const std::string& from, const std::string& to) {
    const auto at = text.find(from);
    if (TK_CHECK(at != std::string::npos)) reject(std::string(text).replace(at, from.size(), to));
  };
  const auto set = [&](const std::string& prefix, const std::string& value) {
    const auto at = text.find("\n" + prefix);
    if (!TK_CHECK(at != std::string::npos)) return;
    const auto pos = at + 1 + prefix.size();
    reject(std::string(text).replace(pos, text.find('\n', pos) - pos, value));
  };

  // Chaque limite de ligne du projet complet, des deux côtés du LF, y compris end.
  for (std::size_t n = 0; n < text.size(); ++n) {
    if (text[n] != '\n') continue;
    reject(text.substr(0, n));
    ++cuts;
    if (n + 1 < text.size()) {
      reject(text.substr(0, n + 1));
      ++cuts;
    }
  }
  TK_CHECK(cuts == 2 * std::count(text.begin(), text.end(), '\n') - 1);
  for (int version = 1; version <= 8; ++version) {
    auto old = previous(version);
    auto loaded = sentinel;
    TK_CHECK(decodeState(old, loaded, error) && loaded.sourceVersion == version && !loaded.tensorSection &&
             loaded.hasTensorData() == (version == 8) && loaded.params.flag(ParamId::TensorEnabled) == (version == 8) &&
             loaded.tensor == TensorState{});
    if (old.size() >= 4) reject(old.insert(old.size() - 4, payload));
  }
  replace(header(format), header(format + 1));
  replace("scope daw", "scope preset");
  replace("scope daw", "scope other");
  replace(payload, "");
  replace(payload, payload + payload);
  const std::string begin = format == 9 ? "tensor_begin 1" : "tensor_begin 2";
  replace(begin, format == 9 ? "tensor_begin 2" : "tensor_begin 1");
  replace(begin, format == 9 ? "tensor_begin 01" : "tensor_begin 02");
  replace(begin, format == 9 ? "tensor_begin  1" : "tensor_begin  2");
  replace(begin, begin + "\r");
  replace(begin, begin + "\n" + std::string(32768, 'X'));
  replace(begin, begin + "\ntensor_field unknown 0");
  replace(begin, "writer extra\n" + begin);
  replace("tensor_end\n", "");
  replace("tensor_end\n", "tensor_end\nwriter extra\n");
  reject(text + "extra\n");
  reject(text + "\n");
  replace("param wt.x ", "param tensor.timing_swing 0x00000000 0\nparam wt.x ");
  replace("param wt.x ", "param tensor.timing_swing ");
  replace("tensor_memory 0 ", "tensor_memory 00 ");
  replace("tensor_memory 0 ", "tensor_memory 16 ");
  replace("tensor_memory 1 ", "tensor_memory 0 ");
  replace("tensor_field edit_memory ", "tensor_field unknown ");
  replace("tensor_param tensor.pattern ", "tensor_param tensor.foreign ");
  replace("tensor_field edit_memory 15\ntensor_field edit_follow 0", "tensor_field edit_follow 0\ntensor_field edit_memory 15");
  // Retrait et duplication de chaque ligne, y compris les seize paires de chaînes.
  for (std::size_t pos = sectionAt; pos < sectionAt + payload.size();) {
    const auto n = text.find('\n', pos) + 1;
    const auto line = text.substr(pos, n - pos);
    reject(std::string(text).erase(pos, n - pos));
    reject(std::string(text).insert(pos, line));
    pos = n;
  }
  for (int i = 735; i < (format == 9 ? 781 : 782); ++i) {
    const auto& spec = paramSpec(i);
    const auto key = std::string("tensor_param ") + spec.stableId + " ";
    set(key, std::to_string(1 + static_cast<int>(spec.maxValue)));
    set(key, "-1");
    replace(" lfo1 wt.y ", std::string(" lfo1 ") + spec.stableId + " ");
  }
  for (auto number : {"", " 1", "1 ", "\t1", "1\r", "+1", "-0", "01", "0.5", "1.0", "1e0", "NaN", "inf",
                      "-Inf", "4294967296", "18446744073709551616"})
    set("tensor_param tensor.timing_swing ", number);
  for (auto bad : {"1", "00", "07", "006", "06a"}) set("tensor_field random_generation_version ", bad);
  for (auto bad : {"", "00", "04", "003"}) set("tensor_field alter_generation_version ", bad);
  for (auto bad : {"02FFFFFFFFFFFFFFFF", "01ffffffffffffffff", "01000000000000000", "0100000000000000000"})
    set("tensor_field composition_state ", bad);
  for (auto bad : {"007F0e0B6464", "008000000000", "483000003C14", "007F0F000000", "007F000C0000",
                   "007F00006500", "007F00000065", "0000", "304800003C1400"})
    set("tensor_field random_v3_config ", bad);
  set("tensor_field mutation_distribution ", "far");
  set("tensor_field edit_memory ", "16");
  set("tensor_field edit_follow ", "2");
  set("tensor_field random_scope ", "7");
  set("tensor_field alter_scope ", "-1");
  set("tensor_field alter_amount ", "101");
  set("tensor_field alter_mode ", "2");
  set("tensor_field curve_character ", "2");
  const auto& b = full.tensor.memories[0].pattern;
  const auto& c = full.tensor.memories[0].curvesCD;
  for (const auto& pair : {"", "- ", " -", "- - -", "B1 -", "- C1", "-- -", "- --"}) set("tensor_memory 0 ", pair);
  for (int size : {132, 646, 902, 1030}) {
    auto raw = b.substr(0, static_cast<std::size_t>(size));
    raw[1] = size == 132 ? '1' : size == 646 ? '2' : size == 902 ? '3' : '5';
    set("tensor_memory 0 ", raw.substr(0, raw.size() - 1) + " -");
    set("tensor_memory 0 ", raw + "A -");
    set("tensor_memory 0 ", "B4" + raw.substr(2) + " -");
    set("tensor_memory 0 ", raw.substr(0, raw.size() - 1) + "f -");
  }
  for (const auto& change : std::initializer_list<std::pair<std::size_t, std::string>>{
           {2, "00"}, {2, "41"}, {132, "04"}, {646, "00"}, {646, "80"}, {648, "00"}, {648, "64"}, {902, "65"}})
    set("tensor_memory 0 ", std::string(b).replace(change.first, 2, change.second) + " " + c);
  set("tensor_memory 0 ", "- " + c.substr(1));
  set("tensor_memory 0 ", "- " + c + "F");
  for (auto prefix : {"C200", "C104", "c100", "C1FF"}) set("tensor_memory 0 ", "- " + std::string(prefix) + c.substr(4));
  set("tensor_memory 0 ", "- " + c.substr(0, 515) + "a");
  for (const float v : {-1.0f, 0.5f, 101.0f, std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
    auto bad = full;
    bad.params[ParamId::TensorTimingSwing] = v;
    error.clear();
    TK_CHECK(!validateState(bad, error) && !error.empty() && encodeState(bad, writer).empty());
  }
  TK_CHECK(refused > cuts && cuts > 0);
}

void badTests() {
  const int start = tk::state().failures;
  int old = 0, cuts9 = 0, current = 0, cuts10 = 0;
  badSeries(9, old, cuts9);
  badSeries(10, current, cuts10);
  auto state11 = complete(6);
  state11.params[ParamId::FltWtVowel]=.25f;
  for (auto scope : {StateScope::Daw, StateScope::Preset}) {
    const auto bytes=encodeState(state11,writer,scope);
    int params=0, tensorParams=0;
    std::istringstream input(bytes);
    std::string line,error;
    while(std::getline(input,line)) {
      if(line.rfind("param ",0)==0) {
        TK_CHECK(params<741 && line.rfind(std::string("param ")+paramSpec(params<735?params:params+47).stableId+" ",0)==0);
        ++params;
      }
      if(line.rfind("tensor_param ",0)==0) ++tensorParams;
    }
    PluginState back;
    TK_CHECK(params==741 && tensorParams==(scope==StateScope::Daw?47:0) && decodeState(bytes,back,error) &&
             back.sourceVersion==11 && back.tensorSection==(scope==StateScope::Daw) && encodeState(back,writer,scope)==bytes);
  }
  // Une ligne de plus, deux troncatures, retrait/doublon et trois cas de domaine et destination.
  TK_CHECK(old == 2070 && cuts9 == 1663 && current == old + 7 && cuts10 == cuts9 + 2);
  tk::result("T3-BAD-01", tk::state().failures == start,
             "%d refus v9 et %d v10 atomiques avec diagnostic, dont %d et %d troncatures", old, current, cuts9, cuts10);
}
}  // namespace project
}  // namespace

namespace test_tensor_registry {
using namespace sbd;

// Contrat indépendant de gen_params.py. T3-PLAN § 2 (a793d8e), noms préfixés par décision du 14 décembre.
// Les trois empreintes Git et les deux générations identiques sont contrôlées avant compilation par ARCH-G4.
struct Expected {
  const char* stable;
  const char* name;
  ParamType type;
  int maximum, initial;
  bool automatic;
  const char* unit;
  const char* labels;
  std::uint32_t vst3;
};
constexpr Expected table[] = {
  {"tensor.timing_division", "TENSOR Rate", ParamType::Choice, 10, 3, true, "", "1/2|1/4|1/8|1/16|1/32|1/64|1/4T|1/8T|1/16T|1/32T|1/64T", 1998544237u},
  {"tensor.timing_swing", "TENSOR Swing", ParamType::Int, 100, 0, true, "%", "", 409422398u},
  {"tensor.curve_a_output", "TENSOR CV A Output", ParamType::Bool, 1, 1, true, "", "", 1750037028u},
  {"tensor.curve_b_output", "TENSOR CV B Output", ParamType::Bool, 1, 1, true, "", "", 1345363715u},
  {"tensor.curve_c_output", "TENSOR CV C Output", ParamType::Bool, 1, 1, true, "", "", 940690402u},
  {"tensor.curve_d_output", "TENSOR CV D Output", ParamType::Bool, 1, 1, true, "", "", 536017089u},
  {"tensor.pattern", "TENSOR Pattern", ParamType::Choice, 15, 0, true, "", "A1|A2|A3|A4|A5|A6|A7|A8|B1|B2|B3|B4|B5|B6|B7|B8", 283295483u},
  {"tensor.musical_policy", "TENSOR Gate Policy: Legacy / Logical V1", ParamType::Choice, 1, 0, false, "", "Legacy|Logical V1", 1796036982u},
  {"tensor.mutation_enabled", "TENSOR Pitch Mutation Enabled", ParamType::Bool, 1, 0, false, "", "", 230219936u},
  {"tensor.mutation_probability", "TENSOR Pitch Mutation Probability", ParamType::Int, 100, 0, false, "%", "", 1464149524u},
  {"tensor.mutation_range", "TENSOR Pitch Mutation Range in Degrees", ParamType::Int, 12, 2, false, "", "", 1524718172u},
  {"tensor.mutation_root", "TENSOR Pitch Mutation Root", ParamType::Choice, 11, 0, false, "", "C|C#|D|D#|E|F|F#|G|G#|A|A#|B", 1226850275u},
  {"tensor.mutation_scale", "TENSOR Pitch Mutation Scale", ParamType::Choice, 14, 0, false, "", "Ionian|Dorian|Phrygian|Lydian|Mixolydian|Aeolian|Locrian|Major Pentatonic|Minor Pentatonic|Minor Blues|Harmonic Minor|Melodic Minor Ascending|Whole Tone|Diminished Half-Whole|Diminished Whole-Half", 1525688937u},
  {"tensor.master_seed_hi", "TENSOR Master Seed High Word", ParamType::Int, 65535, 0, false, "", "", 939138791u},
  {"tensor.master_seed_lo", "TENSOR Master Seed Low Word", ParamType::Int, 65535, 1, false, "", "", 939138921u},
  {"tensor.seed_mode", "TENSOR Locked or Evolving", ParamType::Choice, 1, 0, false, "", "Locked|Evolving", 174008156u},
  {"tensor.swing_pitch", "TENSOR Swing Pitch Gate", ParamType::Bool, 1, 1, false, "", "", 194565290u},
  {"tensor.swing_a", "TENSOR Swing Curve A", ParamType::Bool, 1, 1, false, "", "", 1417828043u},
  {"tensor.swing_b", "TENSOR Swing Curve B", ParamType::Bool, 1, 1, false, "", "", 1417828044u},
  {"tensor.swing_c", "TENSOR Swing Curve C", ParamType::Bool, 1, 1, false, "", "", 1417828045u},
  {"tensor.swing_d", "TENSOR Swing Curve D", ParamType::Bool, 1, 1, false, "", "", 1417828046u},
  {"tensor.resync_mode", "TENSOR Resync Beat or Bar", ParamType::Choice, 1, 0, false, "", "Beat|Bar", 51683807u},
  {"tensor.curve_a_enabled", "TENSOR Curve A Variation Enabled", ParamType::Bool, 1, 0, false, "", "", 60577406u},
  {"tensor.curve_a_probability", "TENSOR Curve A Excitation Probability", ParamType::Int, 100, 0, false, "%", "", 547257586u},
  {"tensor.curve_a_deviation", "TENSOR Curve A Drift Deviation", ParamType::Int, 100, 0, false, "%", "", 888300670u},
  {"tensor.curve_a_speed", "TENSOR Curve A Drift Half Life", ParamType::Choice, 8, 4, false, "", "0.5|1|2|4|8|16|32|64|128", 475625156u},
  {"tensor.curve_a_polarity", "TENSOR Curve A UNI or BI", ParamType::Choice, 1, 0, false, "", "UNI|BI", 775660819u},
  {"tensor.curve_a_level", "TENSOR Curve A Output Level", ParamType::Int, 100, 100, false, "%", "", 468849153u},
  {"tensor.curve_b_enabled", "TENSOR Curve B Variation Enabled", ParamType::Bool, 1, 0, false, "", "", 400606591u},
  {"tensor.curve_b_probability", "TENSOR Curve B Excitation Probability", ParamType::Int, 100, 0, false, "%", "", 253854579u},
  {"tensor.curve_b_deviation", "TENSOR Curve B Drift Deviation", ParamType::Int, 100, 0, false, "%", "", 1238832959u},
  {"tensor.curve_b_speed", "TENSOR Curve B Drift Half Life", ParamType::Choice, 8, 4, false, "", "0.5|1|2|4|8|16|32|64|128", 1363128837u},
  {"tensor.curve_b_polarity", "TENSOR Curve B UNI or BI", ParamType::Choice, 1, 0, false, "", "UNI|BI", 579147314u},
  {"tensor.curve_b_level", "TENSOR Curve B Output Level", ParamType::Int, 100, 100, false, "%", "", 1356352834u},
  {"tensor.curve_c_enabled", "TENSOR Curve C Variation Enabled", ParamType::Bool, 1, 0, false, "", "", 740635776u},
  {"tensor.curve_c_probability", "TENSOR Curve C Excitation Probability", ParamType::Int, 100, 0, false, "%", "", 2107935220u},
  {"tensor.curve_c_deviation", "TENSOR Curve C Drift Deviation", ParamType::Int, 100, 0, false, "%", "", 1589365248u},
  {"tensor.curve_c_speed", "TENSOR Curve C Drift Half Life", ParamType::Choice, 8, 4, false, "", "0.5|1|2|4|8|16|32|64|128", 103148870u},
  {"tensor.curve_c_polarity", "TENSOR Curve C UNI or BI", ParamType::Choice, 1, 0, false, "", "UNI|BI", 382633809u},
  {"tensor.curve_c_level", "TENSOR Curve C Output Level", ParamType::Int, 100, 100, false, "%", "", 96372867u},
  {"tensor.curve_d_enabled", "TENSOR Curve D Variation Enabled", ParamType::Bool, 1, 0, false, "", "", 1080664961u},
  {"tensor.curve_d_probability", "TENSOR Curve D Excitation Probability", ParamType::Int, 100, 0, false, "%", "", 1814532213u},
  {"tensor.curve_d_deviation", "TENSOR Curve D Drift Deviation", ParamType::Int, 100, 0, false, "%", "", 1939897537u},
  {"tensor.curve_d_speed", "TENSOR Curve D Drift Half Life", ParamType::Choice, 8, 4, false, "", "0.5|1|2|4|8|16|32|64|128", 990652551u},
  {"tensor.curve_d_polarity", "TENSOR Curve D UNI or BI", ParamType::Choice, 1, 0, false, "", "UNI|BI", 186120304u},
  {"tensor.curve_d_level", "TENSOR Curve D Output Level", ParamType::Int, 100, 100, false, "%", "", 983876548u},
  {"tensor.enabled", "TENSOR On/Off", ParamType::Bool, 1, 0, true, "", "", 1612275372u},
};
static_assert(sizeof(table) / sizeof(*table) == 47);

bool rejectsDestination(ParamId id) {
  ModMatrixState ok;
  ModRoute route;
  route.source = ModSource::Lfo1;
  route.dest = ParamId::WtLevel;
  route.depth = 0.4f;
  if (!modAdd(ok, route).ok || !paramModulatable(route.dest)) return false;
  auto forged = ok;
  forged.routes.front().dest = id;
  std::string error;
  if (validateModMatrix(forged, error) || error.empty() || paramModulatable(id)) return false;
  const auto original = ok;
  route.dest = id;
  return !modAdd(ok, route).ok && ok == original && !modUpdate(ok, forged.routes.front()).ok && ok == original;
}

bool registry() {
  if (kNumV1Params != 22 || kNumSoundParams != 735 || kNumParams != 788 || isTensorParam(ParamId::Count) ||
      isTensorParam(static_cast<ParamId>(-1))) return false;
  const auto defaults = ParamValues::defaults();
  std::set<std::string> names, stable;
  std::set<std::uint32_t> hashes;
  int automatic = 0;
  bool ok = true;
  for (int i = 0; i < kNumParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    const auto& spec = paramSpec(id);
    std::uint32_t hash = 0;
    for (const char* c = spec.stableId; *c; ++c) hash = hash * 31u + static_cast<unsigned char>(*c);
    hash &= 0x7fffffffu;
    ParamId found = ParamId::Count;
    bool row = names.insert(spec.name).second && stable.insert(spec.stableId).second && hashes.insert(hash).second &&
               findParam(spec.stableId, found) && id == found && isTensorParam(id) == (i >= 735 && i < 782) &&
               std::strcmp(spec.presetScope, i < 735 || i >= 782 ? "preset" : "project") == 0;
    if (i >= 782) {
      constexpr const char* keys[]{"flt.wt.vowel","flt.wt.shift","flt.fm.vowel","flt.fm.shift","flt.gl.vowel","flt.gl.shift"};
      constexpr const char* labels[]{"FLT WT Vowel","FLT WT Shift","FLT FM Vowel","FLT FM Shift","FLT GLOBAL Vowel","FLT GLOBAL Shift"};
      constexpr unsigned numbers[]{1309096244,1306103729,1976016798,1973024283,683839804,680847289};
      const int j=i-782;
      const bool shift=j%2!=0;
      row &= !std::strcmp(spec.stableId,keys[j]) && !std::strcmp(spec.name,labels[j]) && hash==numbers[j] &&
             spec.type==ParamType::Float && spec.category==ParamCategory::Continuous && spec.automatable &&
             spec.version==11 && spec.defaultValue==0 && defaults[id]==0 && spec.smoothingMs==20 &&
             spec.stage==(1<<(j/2)) && !std::strcmp(spec.group,j<2?"flt.wt":j<4?"flt.fm":"flt.gl") &&
             spec.minValue==(shift?-12:0) && spec.maxValue==(shift?12:1) && spec.minValue==spec.hardMin &&
             spec.maxValue==spec.hardMax && !std::strcmp(spec.unit,shift?"st":"lin") && !spec.randomizable &&
             spec.rates==(kRateControl|kRateAudio) && spec.domain==(shift?Domain::Semi:Domain::Lin) &&
             spec.modScale==(shift?24:1) && paramModulatable(id);
    } else if (i >= 735) {
      const auto& want = table[i - 735];
      const auto maximum = static_cast<float>(want.maximum);
      const auto initial = static_cast<float>(want.initial);
      automatic += static_cast<int>(spec.automatable);
      row &= std::strcmp(spec.stableId, want.stable) == 0 && std::strcmp(spec.name, want.name) == 0 &&
             std::strcmp(spec.unit, want.unit) == 0 && std::strcmp(spec.choices, want.labels) == 0 &&
             std::strcmp(spec.group, "tensor") == 0 && hash == want.vst3 && spec.type == want.type &&
             spec.version == (i == 781 ? 10 : 9) && spec.minValue == 0 && spec.maxValue == maximum &&
             spec.hardMin == 0 && spec.hardMax == maximum && spec.defaultValue == initial &&
             defaults[id] == initial && spec.smoothingMs == 0 && spec.domain == Domain::Disc &&
             spec.rates == kRateEvent && !spec.randomizable && spec.modScale == 0 && spec.stage == 0 &&
             spec.automatable == want.automatic && choiceCount(id) == (want.type == ParamType::Choice ? want.maximum + 1 : 0) &&
             spec.category == (want.automatic ? ParamCategory::Event : ParamCategory::Structural);
      for (int f = 0; f < static_cast<int>(RandomFamily::Count); ++f)
        row &= !paramInFamily(id, static_cast<RandomFamily>(f));
      row &= rejectsDestination(id);
      row &= sanitize(id, -1) == 0 && sanitize(id, static_cast<float>(want.maximum + 1)) == maximum;
      const char* label = want.labels;
      for (int k = 0; k <= want.maximum; ++k) {
        const float value = static_cast<float>(k);
        row &= sanitize(id, value) == value && sanitize(id, value + 0.25f) == value &&
               sanitize(id, value - 0.25f) == value;
        std::string text;
        if (want.type == ParamType::Choice) {
          const auto* end = std::strchr(label, '|');
          text = end ? std::string(label, end) : std::string(label);
          row &= choiceLabel(id, k) == text;
          if (end) label = end + 1;
        } else if (want.type == ParamType::Bool) text = k == 0 ? "Off" : "On";
        else text = std::to_string(k);
        row &= formatValue(id, value) == text;
      }
    }
    if (!row) tk::info("T3-REG-01 : indice %d (%s)", i, spec.stableId);
    ok &= row;
  }
  return ok && automatic == 8 && names.size() == 788 && stable.size() == 788 && hashes.size() == 788;
}

// Une grille exactement représentable (64 lots/noire) permet de comparer chaque lot au natif.
bool playback(std::uint32_t seed, bool locked) {
  constexpr int rate = 48000, frames = tensor::batchFrames;
  constexpr double tempo = 60.0 * rate / (64 * frames);
  tensor::Sequencer native(rate);
  auto& pattern = native.patterns[0];
  for (int k = 0; k < pattern.length; ++k) {
    pattern.steps[k] = static_cast<std::uint8_t>(128 + 54 + k);
    pattern.articulation[k].probability = k % 2 == 0 ? 100 : 65;
  }
  native.setGeneration(seed, locked);
  native.setMutation({true, 100, 7});
  native.setCurveGeneration(0, {true, 100, 65});
  PluginState state = defaultState();
  state.tensor.compositionState = "01000000000000002A";
  char bytes[tensor::encodedSize + 1];
  tensor::encodePattern(pattern, bytes);
  state.tensor.memories[0].pattern.assign(bytes, tensor::encodedSize);
  auto& params = state.params;
  params[ParamId::TensorEnabled] = 1;
  params[ParamId::TensorMasterSeedHi] = static_cast<float>(seed / 65536u);
  params[ParamId::TensorMasterSeedLo] = static_cast<float>(seed % 65536u);
  params[ParamId::TensorSeedMode] = locked ? 0.0f : 1.0f;
  params[ParamId::TensorMutationEnabled] = 1;
  params[ParamId::TensorMutationProbability] = 100;
  params[ParamId::TensorMutationRange] = 7;
  params[ParamId::TensorCurveAEnabled] = 1;
  params[ParamId::TensorCurveAProbability] = 100;
  params[ParamId::TensorCurveADeviation] = 65;
  if (tensorSeed(params) != seed) return false;
  const auto original = state;
  auto image = std::make_unique<TensorImage>();
  std::string error;
  if (!prepareTensorImage(state.tensor, 1, *image, error)) return false;
  Engine e(FactoryBanks::get(state.bank));
  e.setSeed(state.seed);
  e.setParameters(params);
  if (!e.prepare(rate, frames)) return false;
  e.publishTensor(std::move(image));
  float left[frames]{}, right[frames]{};
  const auto& bridge = TensorTestAccess::bridge(e);
  for (int lot = 0; lot < 512; ++lot) {
    const bool reset = lot == 256;
    tensor::Transport t;
    t.playing = t.hostPattern = true;
    t.position = lot * 240.0;
    t.barStart = (lot / 256) * 4 * tensor::quarter;
    t.tempo = tempo;
    const auto want = native.render(t, false, reset);
    TransportInfo host;
    host.valid = host.playing = host.hasBpm = host.hasPpq = true;
    host.ppq = lot / 64.0;
    host.bpm = tempo;
    e.setTransport(host);
    e.setParameters(params);
    if (reset) e.requestTensorReset();
    e.process(left, right, frames, nullptr, 0);
    const auto& random = bridge.sequencer().random();
    const auto& got = bridge.output();
    if (e.tensorGeneration() != 1 || bridge.batches() != static_cast<std::uint64_t>(lot + 1) ||
        random.seed() != seed || random.count(tensor::RandomDomain::Composition) != 0 ||
        std::memcmp(&got.pitch, &want.pitch, sizeof(double)) || std::memcmp(&got.gate, &want.gate, sizeof(double)) ||
        std::memcmp(got.curves, want.curves, sizeof(got.curves))) return false;
    for (int j = 0; j < tensor::randomDomainCount; ++j) {
      const auto d = static_cast<tensor::RandomDomain>(j);
      if (random.count(d) != native.random().count(d) || random.state(d) != native.random().state(d)) return false;
    }
    if (lot == 255 && (random.count(tensor::RandomDomain::Pitch) < 2 || random.count(tensor::RandomDomain::Gate) < 2 ||
                       random.count(tensor::RandomDomain::CurveA) < 2)) return false;
    if (reset && (random.count(tensor::RandomDomain::Pitch) == 0) != locked) return false;
  }
  return state == original;
}

void run() {
  const bool reg = registry();
  TK_CHECK(reg);
  tk::result("T3-REG-01", reg, "735 + 46 + 1 + 6, 788 noms et identifiants, automatisation T 8/39, N 6/6, options et pas, refus MATRIX et familles");
  auto p = ParamValues::defaults();
  const auto check = [&p](std::uint32_t hi, std::uint32_t lo) {
    p[ParamId::TensorMasterSeedHi] = sanitize(ParamId::TensorMasterSeedHi, static_cast<float>(hi));
    p[ParamId::TensorMasterSeedLo] = sanitize(ParamId::TensorMasterSeedLo, static_cast<float>(lo));
    return tensorSeed(p) == 65536u * hi + lo;
  };
  bool seed = tensorSeed(p) == 1;
  for (const auto fixed : {0u, 65535u})
    for (std::uint32_t word = 0; word <= 65535u; ++word) {
      seed &= check(word, fixed);
      seed &= check(fixed, word);
    }
  seed &= check(0, 65535) && check(1, 0);
  for (const auto value : {0u, 1u, 0x7FFFFFFFu, 0x80000000u, 0x89ABCDEFu, 0xFFFFFFFFu})
    for (bool locked : {true, false}) {
      const bool exact = playback(value, locked);
      if (!exact) tk::info("T3-SEED-01 : graine %08X, Locked %d", value, static_cast<int>(locked));
      seed &= exact;
    }
  TK_CHECK(seed);
  tk::result("T3-SEED-01", seed, "262144 paires de mots + retenue 65535/65536, 6 vecteurs x 2 modes x 512 lots, Reset et compteur");
}
}  // namespace test_tensor_registry

void runTensorProjectTests() {
  project::stateTests();
  project::badTests();
  test_tensor_registry::run();
}

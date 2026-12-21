// T2-REF-01 et T3-REF-01 — même pilote lié séparément aux références et au candidat.
#include "core/PresetOps.h"

#if defined(T3_CANDIDATE) || defined(T5B_REFERENCE)
#include "dsp/WtBank.h"
#include <algorithm>
#include <random>
#endif

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace {
using namespace sbd;
namespace fs = std::filesystem;
constexpr auto writer = "T2-REF-01";

PluginState fixture() {
  auto state = defaultState();
  state.instance.quality = Quality::High;
  state.bank = "factory:basic";
  state.streamCounters = {7, 11, 13};
  ModRoute link;
  link.source = ModSource::Lfo1;
  link.dest = ParamId::WtX;
  link.depth = 0.375f;
  link.via = ModSource::Velocity;
  link.viaAmount = 0.25f;
  link.smoothMs = 5.0f;
  const auto added = modAdd(state.mod, link);
  if (!added.ok) throw std::runtime_error(added.error);
  return state;
}

// Le pilote doit aussi se compiler avec les en-têtes antérieurs à T2.
void version8(const fs::path& directory, const std::string& action) {
  for (auto scope : {StateScope::Daw, StateScope::Preset})
    for (bool via : {false, true})
      for (char letter : {'a', 'b', 'c', 'd'}) {
        const auto name = std::string(scope == StateScope::Daw ? "daw-" : "preset-") +
                          (via ? "via-" : "source-") + letter + ".state";
        const auto path = directory / name;
        auto state = fixture();
        std::string error;
        if (action != "reject-v8") {
          auto& link = state.mod.routes.front();
          if (!modSourceFromName(std::string("tensor.") + letter, via ? link.via : link.source))
            throw std::runtime_error(name + " : source TENSOR absente du candidat");
#ifdef T3_CANDIDATE
          if (scope == StateScope::Daw) state.params[ParamId::TensorEnabled] = 1;
#endif
          const auto expected = encodeState(state, writer, scope);
          auto bytes = expected;
          if (action == "verify-v8") {
            std::ifstream in(path, std::ios::binary);
            bytes.assign(std::istreambuf_iterator<char>(in), {});
          }
          if (scope == StateScope::Preset) state.instance = {};
          PluginState read;
          if (bytes != expected || !decodeState(bytes, read, error) || read.sourceVersion != 8 ||
              read.hasInstance != (scope == StateScope::Daw) || read != state || !(read.mod == state.mod) ||
              encodeState(read, writer, scope) != bytes)
            throw std::runtime_error(name + " : v8 invalide ou non identique " + error);
#ifdef T3_CANDIDATE
          if (scope == StateScope::Daw) {
            read.params[ParamId::TensorEnabled] = 0;
            const auto off = encodeState(read, writer);
            PluginState back;
            if (!decodeState(off, back, error) || !back.tensorSection || !back.hasInstance ||
                back.sourceVersion != 10 || back != read || encodeState(back, writer) != off)
              throw std::runtime_error(name + " : OFF explicite perdu " + error);
          }
#endif
          if (action == "verify-v8") continue;
          std::ofstream out(path, std::ios::binary);
          out << bytes;
          out.close();
          if (!out) throw std::runtime_error(name + " : écriture impossible");
        } else {
          std::ifstream in(path, std::ios::binary);
          const std::string bytes{std::istreambuf_iterator<char>(in), {}};
          const auto before = state;
          if (bytes.rfind("SUBDESTRUCKT_STATE 8\n", 0) != 0 || decodeState(bytes, state, error) ||
              error.find("format 8") == std::string::npos || state != before ||
              state.hasInstance != before.hasInstance || state.sourceVersion != before.sourceVersion)
            throw std::runtime_error(name + " : refus v8 non atomique ou motif inattendu " + error);
        }
      }
}

#if defined(T5B_REFERENCE) || defined(T3_CANDIDATE)
#ifdef T5B_REFERENCE
static_assert(kNumParams == 781 && kStateVersion == 9);
#else
static_assert(kNumParams == 788 && kTensorEnd == 782 && kStateVersion == 11);
#endif

// Les deux pilotes reconstruisent les mêmes données. Seul c76bf80 écrit du v9.
// Le candidat lit ces octets, vérifie la migration puis relit sa propre sauvegarde.
void projectCase(const fs::path& directory, const std::string& name, PluginState state,
                 const char* author, bool withPreset) {
#ifdef T3_CANDIDATE
  constexpr int savedVersion=10, tensorEnd=782;
#else
  constexpr int savedVersion=kStateVersion, tensorEnd=kNumParams;
#endif
  const auto folder = [&](int version) {
    return directory / ((withPreset ? "draws-v" : "v") + std::to_string(version));
  };
  const auto save = [&](const std::string& filename, const std::string& bytes) {
    std::ofstream out(folder(savedVersion) / filename, std::ios::binary);
    out << bytes;
    out.close();
    if (!out || bytes.empty()) throw std::runtime_error(filename + " : écriture impossible");
  };
  std::string error;
  PluginState loaded;
#ifdef T3_CANDIDATE
  const auto old = [&](const std::string& filename) {
    std::ifstream in(folder(9) / filename, std::ios::binary);
    if (!in) throw std::runtime_error(filename + " : témoin v9 absent");
    return std::string(std::istreambuf_iterator<char>(in), {});
  };
  const auto curve = [](ModSource s) { return s >= ModSource::TensorA && s <= ModSource::TensorD; };
  bool on = false;
  for (const auto& m : state.tensor.memories) on |= !m.pattern.empty() || !m.curvesCD.empty();
  for (const auto& r : state.mod.routes) on |= curve(r.source) || curve(r.via);
  state.params[ParamId::TensorEnabled] = on ? 1 : 0;
  if (!decodeState(old(name + ".state"), loaded, error) || loaded.sourceVersion != 9 || !loaded.hasInstance ||
      !loaded.tensorSection || loaded != state)
    throw std::runtime_error(name + " : migration v9 incorrecte " + error);
#else
  loaded = state;
#endif
  const auto bytes = encodeState(loaded, author);
  PluginState read;
  if (!decodeState(bytes, read, error) || read.sourceVersion != savedVersion || !read.hasInstance ||
      !read.tensorSection || read != state || encodeState(read, author) != bytes)
    throw std::runtime_error(name + " : projet non identique à la relecture " + error);
  save(name + ".state", bytes);
  if (!withPreset) return;
  const auto preset = encodeState(loaded, author, StateScope::Preset);
  state.instance = {};
  state.tensor = {};
  for (int p = 735; p < tensorEnd; ++p) state.params.v[static_cast<std::size_t>(p)] = paramSpec(p).defaultValue;
#ifdef T3_CANDIDATE
  if (preset != old(name + ".sdpreset")) throw std::runtime_error(name + " : preset différent du témoin");
#endif
  if (!decodeState(preset, read, error) || read.hasInstance || read.tensorSection || read != state ||
      encodeState(read, author, StateScope::Preset) != preset || encodeState(state, author, StateScope::Preset) != preset)
    throw std::runtime_error(name + " : preset non identique " + error);
  save(name + ".sdpreset", preset);
}

// Tirages figés des trois bancs de c76bf80, avant toute extension à 782 paramètres.
// ST-01 (tests/core/test_g4_features.cpp).
PluginState randomState(std::mt19937_64& rng, int sourceCount) {
  PluginState s;
  for (int p = 0; p < 781; ++p) {
    const auto& sp = paramSpec(p);
#ifdef T3_CANDIDATE
    std::uniform_real_distribution<float> u(sp.minValue, filterTypeId(static_cast<ParamId>(p)) ? 4.f : sp.maxValue);
#else
    std::uniform_real_distribution<float> u(sp.minValue, sp.maxValue);
#endif
    s.params.v[static_cast<size_t>(p)] = sanitize(static_cast<ParamId>(p), u(rng));
  }
  RouteTable t;
  for (int k = 0; k < 10; ++k) {
    const int slot = static_cast<int>(rng() % kMaxRoutes);
    t.apply({RouteTable::Op::add(routeSlotInfo(slot).src, routeSlotInfo(slot).dst)});
  }
  s.routes = t.routes();
  s.nextRouteId = t.nextRouteId();
  const auto& banks = FactoryBanks::ids();
  s.bank = banks[rng() % banks.size()];
  const int nm = static_cast<int>(rng() % 12);
  std::uniform_real_distribution<float> b(-1.0f, 1.0f), u(0.0f, 1.0f);
  for (int k = 0; k < nm; ++k) {
    ModRoute r;
    r.source = static_cast<ModSource>(1 + rng() % sourceCount);
    if (r.source >= ModSource::Macro1 && r.source <= ModSource::Macro4) r.source = ModSource::Lfo1;
    int d;
    do d = static_cast<int>(rng() % 735);
    while (paramSpec(d).type != ParamType::Float);
    r.dest = static_cast<ParamId>(d);
    r.depth = b(rng);
    r.curve = static_cast<ModCurve>(rng() % static_cast<unsigned>(ModCurve::Count));
    r.polarity = rng() % 2 ? ModPolarity::Free : ModPolarity::Centered;
    r.invert = rng() % 2;
    r.offset = b(rng);
    r.via = rng() % 3 == 0 ? ModSource::Lfo2 : ModSource::None;
    r.viaAmount = u(rng);
    r.smoothMs = 100.0f * u(rng);
    r.rate = rng() % 2 ? ModRate::Audio : ModRate::Control;
    r.locked = rng() % 2;
    r.numPoints = static_cast<std::uint8_t>(2 + rng() % 7);
    for (int q = 0; q < r.numPoints; ++q) {
      r.px[static_cast<size_t>(q)] = static_cast<float>(q) / (r.numPoints - 1);
      r.py[static_cast<size_t>(q)] = b(rng);
    }
    if (!modAdd(s.mod, r).ok) throw std::runtime_error("ST-01 : liaison refusée");
  }
  s.macroNames[rng() % 4] = "Sub \xc3\xa9trange";
  s.lfoCurves[rng() % 4] = CurvePoints{3, {0.0f, 0.4f, 1.0f}, {-1.0f, 0.7f, 0.2f}};
  s.seed = rng();
  s.streamCounters = {rng() % 1000, rng() % 1000, rng() % 1000};
  s.instance.quality = static_cast<Quality>(rng() % 3);
  s.instance.drone = rng() % 2;
  s.instance.droneRestore = rng() % 2;
  return s;
}

// T3-STATE-01 (tests/core/test_tensor_project.cpp).
PluginState sound(int version) {
  auto s = defaultState();
  s.params[ParamId::WtX] = 0.125f;
  s.instance = {Quality::High, true, true};
  s.streamCounters = {99, 17, 10000000000ULL};
  if (version >= 7) s.routes.front().enabled = false;
  ModRoute route;
  route.source = ModSource::Lfo1;
  route.dest = ParamId::WtY;
  route.depth = -0.75f;
  route.via = version == 8 ? ModSource::TensorD : ModSource::Velocity;
  route.enabled = false;
  route.viaAmount = 0;
  if (!modAdd(s.mod, route).ok) throw std::runtime_error("T3-STATE-01 : liaison refusée");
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

void draws(const fs::path& directory) {
  // G-03a (tests/core/test_state.cpp).
  std::mt19937_64 rng(0x390077);
  for (int i = 0; i < 300; ++i) {
    PluginState s;
    for (int p = 0; p < 781; ++p) {
      const auto& sp = paramSpec(p);
#ifdef T3_CANDIDATE
      std::uniform_real_distribution<float> u(sp.minValue, filterTypeId(static_cast<ParamId>(p)) ? 4.f : sp.maxValue);
#else
      std::uniform_real_distribution<float> u(sp.minValue, sp.maxValue);
#endif
      s.params.v[static_cast<size_t>(p)] = sanitize(static_cast<ParamId>(p), u(rng));  // discrets : valeurs entières
    }
    RouteTable t;
    for (int k = 0; k < 6; ++k) {
      const int slot = static_cast<int>(rng() % kMaxRoutes);
      t.apply({RouteTable::Op::add(routeSlotInfo(slot).src, routeSlotInfo(slot).dst)});
      if (!t.routes().empty() && rng() % 4 == 0) t.apply({RouteTable::Op::remove(t.routes()[0].id)});
    }
    s.routes = t.routes();
    std::sort(s.routes.begin(), s.routes.end(), [](const Route& x, const Route& y) { return x.id < y.id; });
    s.nextRouteId = t.nextRouteId();
    projectCase(directory, "g03-" + std::to_string(i), s, "w", true);
  }
  for (int sources : {33, 37}) {
    std::mt19937_64 stream(0x57A7E9ULL);
    for (int i = 0; i < 300; ++i)
      projectCase(directory, "st" + std::to_string(sources) + "-" + std::to_string(i),
                  randomState(stream, sources), "w", true);
  }
  std::mt19937 sequence(0x714CEu);
  for (int i = 0; i < 300; ++i) {
    const int v = 6 + i % 3;
    auto s = sound(v);
    for (int p = 735; p < 781; ++p) {
      const auto top = static_cast<unsigned>(paramSpec(p).maxValue);
      s.params[static_cast<ParamId>(p)] = static_cast<float>(sequence() % (top + 1));
    }
    auto& t = s.tensor;
    t.editMemory = static_cast<int>(sequence() % 16);
    t.editFollow = (sequence() & 1u) != 0;
    t.alterScope = 0;
    t.alterAmount = 1 + static_cast<int>(sequence() % 100);
    t.alterMode = static_cast<int>(sequence() % 2);
    t.curveCharacter = static_cast<int>(sequence() % 2);
    char count[19];
    const auto high = static_cast<unsigned>(sequence() & 0x7fffffffu);
    std::snprintf(count, sizeof count, "01%08X%08X", high, static_cast<unsigned>(sequence()));
    t.compositionState = count;
    for (unsigned m = 0; m < 16; ++m) {
      const auto n = static_cast<unsigned>(sequence() & 0xfff0u) + m;
      t.memories[m] = memory(n, 1 + static_cast<int>(sequence() % 64));
    }
    projectCase(directory, "project-" + std::to_string(i), s, "T3-STATE-01", true);
  }
}
#endif

void version9(const fs::path& directory, const std::string& action) {
  for (const std::string family : {"timing", "output", "pattern", "policy", "mutation", "seed", "drift",
                                   "edit", "versions", "counter", "config", "scopes", "alter", "b5", "c1", "complete"}) {
    auto state = fixture();
    if (action == "reject-v9" || action == "reject-v10") {
      const std::string version = action == "reject-v9" ? "9" : "10";
      std::ifstream in(directory / ("v" + version) / (family + ".state"), std::ios::binary);
      const std::string bytes{std::istreambuf_iterator<char>(in), {}};
      const auto before = state;
      std::string error;
      if (bytes.rfind("SUBDESTRUCKT_STATE " + version + "\n", 0) != 0 || decodeState(bytes, state, error) ||
          error.find("format " + version) == std::string::npos || state != before ||
          state.hasInstance != before.hasInstance || state.sourceVersion != before.sourceVersion ||
#ifdef T5B_REFERENCE
          state.tensorSection != before.tensorSection ||
#endif
          encodeState(state, writer) != encodeState(before, writer))
        throw std::runtime_error(family + " : refus v" + version + " non atomique ou motif inattendu " + error);
      continue;
    }
#if defined(T5B_REFERENCE) || defined(T3_CANDIDATE)
    if ((kStateVersion == 9) != (action == "export-v9")) throw std::runtime_error("rôle de lecteur incorrect");
    const bool full = family == "complete";
    if (full) {
      for (int i = 735; i < 781; ++i) {
        const auto& spec = paramSpec(i);
        state.params[static_cast<ParamId>(i)] = spec.defaultValue == spec.maxValue ? spec.minValue : spec.maxValue;
      }
    } else if (family == "timing") state.params[ParamId::TensorTimingSwing] = 100;
    else if (family == "output") state.params[ParamId::TensorCurveAOutput] = 0;
    else if (family == "pattern") state.params[ParamId::TensorPattern] = 15;
    else if (family == "policy") state.params[ParamId::TensorMusicalPolicy] = 1;
    else if (family == "mutation") state.params[ParamId::TensorMutationEnabled] = 1;
    else if (family == "seed") state.params[ParamId::TensorMasterSeedHi] = 65535;
    else if (family == "drift") state.params[ParamId::TensorCurveAEnabled] = 1;
    auto& t = state.tensor;
    if (full || family == "edit") { t.editMemory = 14; t.editFollow = false; }
    if (full || family == "versions") { t.randomGenerationVersion = "05"; t.alterGenerationVersion = "02"; }
    if (full || family == "counter") t.compositionState = "010000000100000007";
    if (full || family == "config") t.randomV3Config = "007F0E0B6464";
    if (full || family == "scopes") { t.randomScope = 3; t.alterScope = 4; }
    if (full || family == "alter") { t.alterAmount = 100; t.alterMode = 1; t.curveCharacter = 1; }
    if (full || family == "b5" || family == "c1") {
      for (unsigned i = 0; i < (full ? 16u : 1u); ++i) {
        tensor::Pattern pattern;
        pattern.length = 64;
        pattern.steps[63] = static_cast<std::uint8_t>(128 + i);
        pattern.curves[2].original[63] = static_cast<std::uint16_t>(65535 - i);
        char b[1031], c[517];
        tensor::encodePattern(pattern, b);
        tensor::encodeExtraCurves(pattern, c);
        if (full || family == "b5") t.memories[i].pattern = b;
        if (full || family == "c1") t.memories[i].curvesCD = c;
      }
    }
    projectCase(directory, family, state, writer, false);
#else
    throw std::runtime_error("pilote sans accès aux projets TENSOR");
#endif
  }
#if defined(T5B_REFERENCE) || defined(T3_CANDIDATE)
  if (action == "export-v9" || action == "migrate-v9") draws(directory);
#endif
}

void run(const fs::path& directory, bool exporting) {
  if (exporting) fs::create_directories(directory);
  const auto check = [&](const std::string& name, const PluginState& state, int version, StateScope scope) {
    const auto path = directory / (name + ".state");
    const auto expected = encodeState(state, writer, scope);
    if (expected.find("SUBDESTRUCKT_STATE " + std::to_string(version) + "\n") != 0)
      throw std::runtime_error(name + " : version écrite incorrecte");
    if (exporting) {
      std::ofstream output(path, std::ios::binary);
      output << expected;
      output.close();
      if (!output) throw std::runtime_error("écriture impossible : " + path.string());
      return;
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("lecture impossible : " + path.string());
    const std::string bytes{std::istreambuf_iterator<char>(input), {}};
    PluginState loaded;
    std::string error;
    if (!decodeState(bytes, loaded, error)) throw std::runtime_error(name + " : " + error);
    if (loaded.sourceVersion != version || loaded.hasInstance != (scope == StateScope::Daw))
      throw std::runtime_error(name + " : version ou portée lue incorrecte");
    if (!(loaded.mod == state.mod) || loaded.streamCounters != state.streamCounters)
      throw std::runtime_error(name + " : divergence des liaisons ou compteurs");
    if (encodeState(loaded, writer, scope) != bytes)
      throw std::runtime_error(name + " : réécriture non identique");
    if (bytes != expected) throw std::runtime_error(name + " : divergence des octets entre les deux cœurs");
  };

  const auto initial = fixture();
  for (int version : {6, 7}) {
    auto state = initial;
    if (version == 7) state.routes.back().enabled = false;
    const auto name = "v" + std::to_string(version);
    check(name + "-daw", state, version, StateScope::Daw);
    check(name + "-preset", state, version, StateScope::Preset);
  }

  // Chaque étape conserve ses tirages FM, CROSS, MOD et les trois compteurs dans l'état Daw.
  RandomOptions opt;
  opt.includeLinks = true;
  opt.linkNetworks = {true, true, true};
  for (auto profile : {RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental,
                       RandomProfile::Custom})
    for (bool contextual : {false, true})
      for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate})
        for (auto seed : {0u, 1u, 42u, 65535u}) {
          auto state = initial;
          state.seed = seed;
          opt.profile = profile;
          opt.contextual = contextual;
          opt.linkMode = mode;
          const auto name = std::string(randomProfileName(profile)) + (contextual ? "-ctx-" : "-all-") +
                            std::to_string(static_cast<int>(mode)) + "-" + std::to_string(seed);
          auto counters = state.streamCounters;
          const auto step = [&](const std::string& label, int stream) {
            if (state.streamCounters[stream] <= counters[stream])
              throw std::runtime_error(name + label + " : compteur immobile");
            counters = state.streamCounters;
            check(name + label, state, 6, StateScope::Daw);
          };
          const auto randomized = randomizeState(state, opt);
          if (!randomized.ok) throw std::runtime_error(name + " Randomize : " + randomized.error);
          step("-randomize", 0);
          const auto mutated = mutateState(state, opt);
          if (!mutated.ok) throw std::runtime_error(name + " Mutate : " + mutated.error);
          step("-mutate", 1);
          for (auto evolution : {EvolveMode::Anchored, EvolveMode::Drift}) {
            Evolver evolver;
            evolver.start(state, opt, evolution, 1.0f);
            for (int i = 0; i < 8; ++i) evolver.step(0.01);
            if (!evolver.commit(state)) throw std::runtime_error(name + " : échec Evolve");
            step(evolution == EvolveMode::Anchored ? "-anchored" : "-drift", 2);
          }
        }
}
}  // namespace

int main(int argc, char** argv) try {
  if (argc != 3) throw std::runtime_error("usage : reference <export|verify|export-v8|verify-v8|reject-v8|export-v9|migrate-v9|reject-v9|reject-v10> <dossier>");
  const std::string action = argv[1];
  if (action == "export" || action == "verify") run(argv[2], action == "export");
  else if (action == "export-v8" || action == "verify-v8" || action == "reject-v8") version8(argv[2], action);
  else if (action == "export-v9" || action == "migrate-v9" || action == "reject-v9" || action == "reject-v10")
    version9(argv[2], action);
  else throw std::runtime_error("action inconnue " + action);
  return 0;
} catch (const std::exception& e) {
  std::fprintf(stderr, "TENSOR REF : %s\n", e.what());
  return 1;
}

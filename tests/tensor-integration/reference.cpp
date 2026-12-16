// T2-REF-01 et T3-REF-01 — même pilote lié séparément aux références et au candidat.
#include "core/PresetOps.h"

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

// Le témoin c76bf80 et le candidat T5 produisent séparément les mêmes 16 projets.
// Le lecteur de 1a049546 doit refuser le format avant toute mutation.
void version9(const fs::path& directory, bool exporting) {
  for (const std::string family : {"timing", "output", "pattern", "policy", "mutation", "seed", "drift",
                                   "edit", "versions", "counter", "config", "scopes", "alter", "b5", "c1", "complete"}) {
    const auto path = directory / (family + ".state");
    auto state = fixture();
    std::string error;
    if (!exporting) {
      std::ifstream in(path, std::ios::binary);
      const std::string bytes{std::istreambuf_iterator<char>(in), {}};
      const auto before = state;
      if (bytes.rfind("SUBDESTRUCKT_STATE 9\n", 0) != 0 || decodeState(bytes, state, error) ||
          error.find("format 9") == std::string::npos || state != before ||
          state.hasInstance != before.hasInstance || state.sourceVersion != before.sourceVersion ||
          encodeState(state, writer) != encodeState(before, writer))
        throw std::runtime_error(family + " : refus v9 non atomique ou motif inattendu " + error);
      continue;
    }
#if defined(T5B_REFERENCE) || defined(T3_CANDIDATE)
    static_assert(kNumParams == 781 && kStateVersion == 9);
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
    const auto bytes = encodeState(state, writer);
    PluginState read;
    if (!decodeState(bytes, read, error) || read.sourceVersion != 9 || !read.hasInstance || !read.tensorSection ||
        read != state || encodeState(read, writer) != bytes)
      throw std::runtime_error(family + " : v9 invalide " + error);
    std::ofstream out(path, std::ios::binary);
    out << bytes;
    out.close();
    if (!out) throw std::runtime_error(family + " : écriture impossible");
#else
    throw std::runtime_error("export v9 réservé aux deux écrivains à 781 paramètres");
#endif
  }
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
  if (argc != 3) throw std::runtime_error("usage : reference <export|verify|export-v8|verify-v8|reject-v8|export-v9|reject-v9> <dossier>");
  const std::string action = argv[1];
  if (action == "export" || action == "verify") run(argv[2], action == "export");
  else if (action == "export-v8" || action == "verify-v8" || action == "reject-v8") version8(argv[2], action);
  else if (action == "export-v9" || action == "reject-v9") version9(argv[2], action == "export-v9");
  else throw std::runtime_error("action inconnue " + action);
  return 0;
} catch (const std::exception& e) {
  std::fprintf(stderr, "TENSOR REF : %s\n", e.what());
  return 1;
}

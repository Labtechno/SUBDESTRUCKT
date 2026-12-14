// T2-REF-01 — même pilote lié séparément au cœur de référence et au candidat.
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
void version8(const fs::path& directory, bool exporting) {
  for (auto scope : {StateScope::Daw, StateScope::Preset})
    for (bool via : {false, true})
      for (char letter : {'a', 'b', 'c', 'd'}) {
        const auto name = std::string(scope == StateScope::Daw ? "daw-" : "preset-") +
                          (via ? "via-" : "source-") + letter + ".state";
        const auto path = directory / name;
        auto state = fixture();
        std::string error;
        if (exporting) {
          auto& link = state.mod.routes.front();
          if (!modSourceFromName(std::string("tensor.") + letter, via ? link.via : link.source))
            throw std::runtime_error(name + " : source TENSOR absente du candidat");
          const auto bytes = encodeState(state, writer, scope);
          PluginState read;
          if (!decodeState(bytes, read, error) || read.sourceVersion != 8 || !(read.mod == state.mod))
            throw std::runtime_error(name + " : v8 candidate invalide " + error);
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
  if (argc != 3) throw std::runtime_error("usage : reference <export|verify|export-v8|reject-v8> <dossier>");
  const std::string action = argv[1];
  if (action == "export" || action == "verify") run(argv[2], action == "export");
  else if (action == "export-v8" || action == "reject-v8") version8(argv[2], action == "export-v8");
  else throw std::runtime_error("action inconnue " + action);
  return 0;
} catch (const std::exception& e) {
  std::fprintf(stderr, "T2-REF-01 : %s\n", e.what());
  return 1;
}

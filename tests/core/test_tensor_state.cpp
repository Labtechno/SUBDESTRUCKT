// T2-STATE-01. Le même contrat de format s'applique aux presets et aux projets.
#include "TestKit.h"
#include "core/StateCodec.h"
#include "regression/b5/StateCodec.h"

#include <fstream>
#include <sstream>
#include <string>

namespace {
using namespace sbd;
constexpr auto writer = "T2-STATE-01";

std::string header(int version) { return "SUBDESTRUCKT_STATE " + std::to_string(version) + "\n"; }

std::string fixture(const std::string& path) {
  for (const auto* prefix : {"tests/core/", "../tests/core/"}) {
    std::ifstream in(prefix + path, std::ios::binary);
    if (in) {
      std::ostringstream bytes;
      bytes << in.rdbuf();
      return bytes.str();
    }
  }
  return {};
}

// Reconstruire les formats sans fichier témoin (v2, v5) à partir de la liste
// des paramètres de l'époque. Ce filtrage rend aussi les faux en-têtes
// discriminants : aucun paramètre plus récent ne peut masquer le rejet de mod.
std::string asVersion(const std::string& bytes, int version) {
  std::istringstream input(bytes);
  std::string line, result = header(version);
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.rfind("param ", 0) == 0) {
      ParamId id;
      if (!TK_CHECK(findParam(line.substr(6, line.find(' ', 6) - 6), id))) return {};
      if (paramSpec(id).version > version) continue;
    }
    result += line + "\n";
  }
  return result;
}

void readOld(const std::string& bytes, StateScope scope, int version) {
  PluginState state;
  std::string error;
  if (!TK_CHECK(bytes.rfind(header(version), 0) == 0 && decodeState(bytes, state, error))) {
    tk::info("v%d : %s", version, error.c_str());
    return;
  }
  TK_CHECK(state.sourceVersion == version && state.hasInstance == (scope == StateScope::Daw));
  if (version < 4) TK_CHECK(state.params[ParamId::DstWt1D2FbMode] == 0);
  const auto current = encodeState(state, writer, scope);
  TK_CHECK(current.rfind(header(version == 7 ? 7 : 6), 0) == 0);
  PluginState again;
  TK_CHECK(decodeState(current, again, error) && again == state && encodeState(again, writer, scope) == current);
}

void reject(const std::string& bytes) {
  auto target = defaultState();
  target.params[ParamId::WtX] = 0.125f;
  target.hasInstance = false;
  target.sourceVersion = 3;
  target.seed = 987654;
  const auto before = target;
  std::string error;
  TK_CHECK(!decodeState(bytes, target, error) && !error.empty());
  TK_CHECK(target == before && target.hasInstance == before.hasInstance && target.sourceVersion == before.sourceVersion &&
           encodeState(target, writer) == encodeState(before, writer));
}

std::string roundTrip(const PluginState& state, StateScope scope, int version) {
  const auto bytes = encodeState(state, writer, scope);
  TK_CHECK(bytes.rfind(header(version), 0) == 0);
  PluginState loaded;
  std::string error;
  if (!TK_CHECK(decodeState(bytes, loaded, error))) {
    tk::info("v%d : %s", version, error.c_str());
    return bytes;
  }
  auto expected = state;
  if (scope == StateScope::Preset) expected.instance = {};
  TK_CHECK(loaded.sourceVersion == version && loaded.hasInstance == (scope == StateScope::Daw));
  TK_CHECK(loaded == expected && loaded.mod == expected.mod);
  TK_CHECK(encodeState(loaded, writer, scope) == bytes);  // inclut ordre, identifiants, modnext et bits des flottants
  return bytes;
}

void formats(StateScope scope) {
  auto s = defaultState();
  s.instance = {Quality::High, true, true};
  s.mod.nextId = 29;
  ModRoute old;
  old.id = 17;
  old.enabled = false;  // une modulation désactivée ne suffit pas à écrire la v7
  old.source = ModSource::Lfo1;
  old.dest = ParamId::WtY;
  old.depth = -0.5f;
  s.mod.routes.push_back(old);
  const auto v6 = roundTrip(s, scope, 6);
  for (int version : {2, 5, 6}) readOld(asVersion(v6, version), scope, version);
  s.routes.front().enabled = false;
  const auto v7 = roundTrip(s, scope, 7);
  readOld(v7, scope, 7);

  ModRoute link;
  link.id = 3;  // ordre volontairement différent du tri des identifiants
  link.dest = ParamId::WtX;
  link.depth = -0.31415927f;
  link.invert = true;
  link.polarity = ModPolarity::Free;
  link.offset = -0.0f;
  link.smoothMs = 7.25f;
  link.curve = ModCurve::Custom;
  link.numPoints = 4;
  link.px = {0, 0.125f, 0.81357f, 1};
  link.py = {-1, -0.25f, 0.87654f, 1};
  s.mod.routes.push_back(link);
  auto& r = s.mod.routes.back();
  for (auto source : {ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD})
    for (int role : {0, 1, 2}) {
      r.source = role == 1 ? ModSource::Lfo2 : source;
      r.via = role == 0 ? ModSource::Velocity : source;
      for (bool off : {false, true})
        for (bool enabled : {false, true})
          for (bool locked : {false, true})
            for (float part : {0.0f, 0.25f, 1.0f}) {
              s.routes.front().enabled = !off;
              r.enabled = enabled;
              r.locked = locked;
              r.viaAmount = part;
              r.rate = enabled ? ModRate::Audio : ModRate::Control;
              if (scope == StateScope::Daw) {
                s.params[ParamId::TensorEnabled] = 0;
                roundTrip(s, scope, 10);
                s.params[ParamId::TensorEnabled] = 1;
              }
              roundTrip(s, scope, 8);
            }
      s.routes.front().enabled = true;
      const auto bytes = encodeState(s, writer, scope);
      for (int v = 2; v <= 7; ++v) reject(asVersion(bytes, v));
      reject(asVersion(bytes, 9));  // v8 sans section de projet
      reject(asVersion(bytes, 10)); // sans section 2
      reject(asVersion(bytes, 11)); // version future
      auto unknown = bytes;
      const auto name = unknown.find("tensor.");
      if (TK_CHECK(name != std::string::npos)) {
        unknown[name + 7] = 'z';
        reject(unknown);
      }
      auto duplicate = bytes;
      const auto pos = duplicate.find("\nmod 3 ");
      if (TK_CHECK(pos != std::string::npos)) {
        duplicate.replace(pos + 5, 1, "17");
        reject(duplicate);
      }
    }

  // Retirer la dernière référence d'un état effectivement relu, sans réinitialiser son historique.
  s.routes.front().enabled = false;
  PluginState loaded;
  std::string error;
  if (TK_CHECK(decodeState(encodeState(s, writer, scope), loaded, error) && loaded.mod.routes.size() == 2)) {
    loaded.mod.routes.pop_back();
    if (scope == StateScope::Daw) {
      roundTrip(loaded, scope, 10);  // ON explicite sans liaison
      loaded.params[ParamId::TensorEnabled] = 0;
    }
    TK_CHECK(roundTrip(loaded, scope, 7) == v7);
    loaded.routes.front().enabled = true;
    TK_CHECK(roundTrip(loaded, scope, 6) == v6);
  }
}
}  // namespace

void test_tensor_state() {
  const int before = tk::state().failures;
  const auto v1 = sbd_b5::encodeState(sbd_b5::defaultState(), writer);
  readOld(v1, StateScope::Preset, 1);
  const auto end = v1.find("\nend\n");
  if (TK_CHECK(end != std::string::npos)) {
    auto fake = v1;
    fake.insert(end, "\nmodnext 2\nmod 1 tensor.a wt.x 0x3f000000 0 C 0 0x00000000 none 0x3f800000 0x00000000 C 1 0 2 "
                     "0x00000000 0x00000000 0x3f800000 0x3f800000");
    reject(fake);
  }
  for (int n : {3, 12, 17}) readOld(fixture("golden_g43_v3_" + std::to_string(n) + ".txt"), StateScope::Daw, 3);
  for (auto scope : {StateScope::Daw, StateScope::Preset}) {
    readOld(fixture(scope == StateScope::Daw ? "fixtures/state-v4-0469c4d-daw.txt" : "fixtures/state-v4-0469c4d-preset.txt"),
            scope, 4);
    formats(scope);
  }
  tk::result("T2-STATE-01", tk::state().failures == before,
             "v1 à v7, projet et preset, A-D en Source/Via, 576 allers-retours v8, retour v7 puis v6, rejets atomiques");
}

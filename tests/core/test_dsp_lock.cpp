// SUBDESTRUCKT — remise en ordre, phase 4 : verrou du DSP (docs/V1-DSP-LOCK-AMENDEMENTS.md).
// Critères écrits avant mesure (consigne du propriétaire du 2026-12-13, phase 4) :
//  LOCK-ST-01  lecture des états v4 à v7 : états v4 écrits par l'encodeur du verrou (0469c4d, projet et preset, fichiers
//              tests/core/fixtures/state-v4-0469c4d-*.txt) relus au bit près pour les 703 paramètres du verrou, réglages
//              ajoutés depuis à leur valeur par défaut, liaisons et matrice conservées ; v5, v6 et v7 relus à l'identique.
//  LOCK-ST-02  état v6 relu à l'identique : un état sans liaison OFF est écrit en v6, relu égal et réécrit au caractère
//              près ; avec une liaison OFF, v7 ; un état v6 portant « enabled=0 » est refusé sans rien changer.
//  LOCK-OFF-01 liaison OFF muette dans le chemin audio : rendu identique au bit près à celui sans liaison, rendu ON
//              différent, qualités Normal et High, avec et sans modulation, aucune allocation, aucune valeur non finie.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

#include "RenderHelper.h"
#include "TestKit.h"
#include "core/ModMatrix.h"
#include "core/StateCodec.h"

using namespace sbd;

namespace {
using Op = RouteTable::Op;

std::string readFixture(const std::string& name) {
  for (const std::string prefix : {"tests/core/fixtures/", "../tests/core/fixtures/"}) {
    std::ifstream in(prefix + name, std::ios::binary);
    if (in) {
      std::ostringstream s;
      s << in.rdbuf();
      return s.str();
    }
  }
  return {};
}

std::uint32_t bitsOf(float v) {
  std::uint32_t b = 0;
  std::memcpy(&b, &v, sizeof b);
  return b;
}

// « param <StableID> 0x<bits> <valeur> » ; « route ... » : compte
struct FixtureFacts {
  std::map<std::string, std::uint32_t> params;
  int routes = 0, mods = 0;
};
FixtureFacts factsOf(const std::string& text) {
  FixtureFacts f;
  std::istringstream in(text);
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream ls(line);
    std::string kind, id, hex;
    ls >> kind;
    if (kind == "param" && (ls >> id >> hex)) f.params[id] = static_cast<std::uint32_t>(std::stoul(hex, nullptr, 16));
    if (kind == "route") ++f.routes;
    if (kind == "mod") ++f.mods;
  }
  return f;
}

bool headerIs(const std::string& text, int version) { return text.rfind("SUBDESTRUCKT_STATE " + std::to_string(version) + "\n", 0) == 0; }

th::Scenario routeScenario(bool hasRoute, bool on, bool modulated, Quality quality) {
  th::Scenario s;
  s.samples = 8192;
  s.block = 64;
  s.params[ParamId::PerfBalance] = 0.f;
  s.params[ParamId::WtLevel] = .7f;
  s.params[ParamId::Op1Level] = .6f;
  s.params[ParamId::AmpSustain] = 1.f;
  s.params[ParamId::DepthOp1Wt] = modulated ? 0.f : 3.f;
  if (hasRoute) s.topology = {Op::add(kNodeOP1, kNodeWT), Op::setEnabled(1, on)};
  s.events = {MidiEvent::noteOn(0, 60, 127)};
  s.beforeBlock = [modulated, quality](Engine& engine, ParamValues&, RouteTable&, long long pos) {
    if (pos != 0) return;
    TK_CHECK(engine.prepare(48000, 64, quality));
    if (modulated) {
      ModMatrixState matrix;
      ModRoute r;
      r.source = ModSource::EnvAmp;
      r.dest = ParamId::DepthOp1Wt;
      r.depth = .25f;
      r.smoothMs = 0;
      TK_CHECK(modAdd(matrix, r).ok);
      engine.setModMatrixImmediate(*compileModMatrix(matrix));
    }
  };
  return s;
}

void testLockStates() {
  // ---------------------------------------------------------------- LOCK-ST-01
  {
    int bad = 0, paramsChecked = 0, addedDefault = 0;
    std::string first;
    auto expect = [&](bool ok, const std::string& what) {
      if (!TK_CHECK(ok) && bad++ == 0) first = what;
    };
    PluginState fromDaw;
    for (const bool daw : {true, false}) {
      const std::string name = std::string("state-v4-0469c4d-") + (daw ? "daw" : "preset") + ".txt";
      const auto text = readFixture(name);
      expect(!text.empty() && headerIs(text, 4), name + " : fichier v4 absent");
      if (text.empty()) continue;
      const auto facts = factsOf(text);
      PluginState s;
      std::string error;
      expect(decodeState(text, s, error), name + " : refuse (" + error + ")");
      expect(s.sourceVersion == 4 && s.hasInstance == daw, name + " : version ou section instance");
      expect(facts.params.size() == 703, name + " : 703 parametres attendus dans le fichier du verrou");
      for (const auto& [stable, bits] : facts.params) {
        ParamId id{};
        const bool known = findParam(stable, id);
        expect(known, name + " : StableID inconnu " + stable);
        if (!known) continue;
        ++paramsChecked;
        if (bitsOf(s.params[id]) != bits) expect(false, name + " : valeur changee " + stable);
      }
      const auto defaults = ParamValues::defaults();
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (facts.params.count(paramSpec(id).stableId) != 0) continue;
        ++addedDefault;
        if (bitsOf(s.params[id]) != bitsOf(defaults[id])) expect(false, name + std::string(" : reglage ajoute hors defaut ") + paramSpec(id).stableId);
      }
      expect(static_cast<int>(s.routes.size()) == facts.routes && facts.routes > 0, name + " : liaisons");
      expect(std::all_of(s.routes.begin(), s.routes.end(), [](const Route& r) { return r.enabled; }), name + " : liaison OFF inattendue");
      expect(static_cast<int>(s.mod.routes.size()) == facts.mods && facts.mods == 2, name + " : matrice");
      expect(s.macroNames[0] == "Grain", name + " : nom de macro");
      // réécrit aujourd'hui : v6 (aucune liaison OFF), relu à l'identique
      const auto again = encodeState(s, "lock-test", daw ? StateScope::Daw : StateScope::Preset);
      PluginState s2;
      expect(headerIs(again, 6) && decodeState(again, s2, error) && s2 == s, name + " : reecriture v6");
      if (daw) fromDaw = s;
    }
    // v5 : la v6 du même état sans fm.volume (seul réglage ajouté par la v6, R2-T) ; v6 ; v7 (une liaison OFF)
    std::string error;
    const auto v6 = encodeState(fromDaw, "lock-test");
    auto v5 = v6;
    v5.replace(0, std::string("SUBDESTRUCKT_STATE 6").size(), "SUBDESTRUCKT_STATE 5");
    const auto at = v5.find("\nparam fm.volume ");
    expect(at != std::string::npos, "v5 : ligne fm.volume introuvable");
    if (at != std::string::npos) v5.erase(at, v5.find('\n', at + 1) - at);
    PluginState r5, r6, r7;
    expect(decodeState(v5, r5, error) && r5 == fromDaw && r5.sourceVersion == 5, "v5 relu");
    expect(headerIs(v6, 6) && decodeState(v6, r6, error) && r6 == fromDaw && r6.sourceVersion == 6, "v6 relu");
    auto off = fromDaw;
    if (!off.routes.empty()) off.routes.front().enabled = false;
    const auto v7 = encodeState(off, "lock-test");
    expect(!off.routes.empty() && headerIs(v7, 7) && decodeState(v7, r7, error) && r7 == off && r7.sourceVersion == 7, "v7 relu");
    tk::result("LOCK-ST-01", bad == 0,
               "etats v4 ecrits par l'encodeur du verrou (0469c4d, projet et preset) : %d parametres relus au bit pres, %d reglages ajoutes depuis a leur defaut, liaisons, matrice et "
               "macros conservees, reecriture en v6 identique ; v5, v6 et v7 relus a l'identique ; ecarts %d%s%s",
               paramsChecked, addedDefault, bad, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  // ---------------------------------------------------------------- LOCK-ST-02
  {
    int bad = 0;
    std::string first;
    auto expect = [&](bool ok, const std::string& what) {
      if (!TK_CHECK(ok) && bad++ == 0) first = what;
    };
    std::string error;
    PluginState base;
    const auto fixture = readFixture("state-v4-0469c4d-daw.txt");
    expect(decodeState(fixture, base, error), "etat de depart");
    for (const auto scope : {StateScope::Daw, StateScope::Preset}) {
      const auto text = encodeState(base, "lock-test", scope);
      PluginState back;
      expect(headerIs(text, 6), "etat sans liaison OFF ecrit en v6");
      expect(decodeState(text, back, error) && back == base, "v6 relu egal");
      expect(encodeState(back, "lock-test", scope) == text, "v6 reecrit au caractere pres");
    }
    auto off = base;
    if (!off.routes.empty()) off.routes.back().enabled = false;
    const auto v7 = encodeState(off, "lock-test");
    expect(!off.routes.empty() && headerIs(v7, 7), "etat avec liaison OFF ecrit en v7");
    auto forged = v7;
    forged.replace(0, std::string("SUBDESTRUCKT_STATE 7").size(), "SUBDESTRUCKT_STATE 6");
    PluginState untouched = base, probe = base;
    expect(!decodeState(forged, probe, error) && probe == untouched, "v6 portant enabled=0 refuse, etat inchange");
    tk::result("LOCK-ST-02", bad == 0,
               "etat sans liaison OFF (projet et preset) : ecrit en v6, relu egal, reecrit au caractere pres ; liaison OFF : v7 ; v6 portant enabled=0 refuse sans changement ; ecarts %d%s%s",
               bad, first.empty() ? "" : " ; premier : ", first.c_str());
  }
}

void testLockOffRoute() {
  // ---------------------------------------------------------------- LOCK-OFF-01
  int bad = 0, cases = 0;
  std::string first;
  auto expect = [&](bool ok, const std::string& what) {
    if (!TK_CHECK(ok) && bad++ == 0) first = what;
  };
  for (const auto quality : {Quality::Normal, Quality::High})
    for (const bool modulated : {false, true}) {
      ++cases;
      const std::string where = std::string(quality == Quality::High ? "High" : "Normal") + (modulated ? ", modulee" : "");
      const auto missing = th::render(routeScenario(false, false, modulated, quality));
      const auto off = th::render(routeScenario(true, false, modulated, quality));
      const auto on = th::render(routeScenario(true, true, modulated, quality));
      expect(th::sameFloats(missing.L, off.L) && th::sameFloats(missing.R, off.R), where + " : OFF differe de l'absence de liaison");
      expect(!th::sameFloats(on.L, off.L), where + " : ON identique a OFF (temoin)");
      expect(off.finalTable.routes().size() == 1 && !off.finalTable.routes()[0].enabled, where + " : liaison OFF non gardee");
      expect(off.allocations == 0 && on.allocations == 0 && off.nonFinite == 0 && on.nonFinite == 0, where + " : allocation ou valeur non finie");
    }
  tk::result("LOCK-OFF-01", bad == 0 && cases == 4,
             "liaison OP1 -> WT : rendu OFF identique au bit pres au rendu sans liaison, rendu ON different, %d cas (Normal et High, avec et sans modulation), sans allocation ni valeur non finie ; "
             "ecarts %d%s%s",
             cases, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}
}  // namespace

void runDspLockTests() {
  testLockStates();
  testLockOffRoute();
}

// SUBDESTRUCKT — tests ARCH-G4 Preset & State (ST-RND, UNDO, EVO, PRE). Seuils : docs/V1-ARCH-G4-TRACKER.md §3.
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

#include "G4Helper.h"
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/WtAssets.h"

using namespace sbd;

namespace {

double normDiff(ParamId id, float a, float b) {
  const auto& s = paramSpec(id);
  if ((s.domain == Domain::Oct || s.domain == Domain::Time) && s.minValue > 0.0f)
    return std::fabs(std::log(a / b) / std::log(s.maxValue / s.minValue));
  return std::fabs(a - b) / (s.maxValue - s.minValue);
}

void testRandomize() {
  PluginState base = defaultState();
  RandomOptions opt;
  opt.locks.insert(ParamId::WtX);
  opt.locks.insert(ParamId::Op2Ratio);
  opt.families[static_cast<size_t>(RandomFamily::Destruction)] = false;
  PluginState a = base, b = base, c = base;
  const auto ra = randomizeState(a, opt), rb = randomizeState(b, opt);
  c.streamCounters[0] = 12345;
  randomizeState(c, opt);
  bool ok = ra.ok && rb.ok && a == b && !(a.params == c.params) && ra.changed > 20;
  ok = ok && a.params[ParamId::WtX] == base.params[ParamId::WtX] && a.params[ParamId::Op2Ratio] == base.params[ParamId::Op2Ratio];
  bool famOk = true;
  for (int i = 0; i < kNumParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    if (paramInFamily(id, RandomFamily::Destruction) || paramSpec(i).group == std::string("out") || paramSpec(i).group == std::string("voice"))
      famOk = famOk && a.params.v[static_cast<size_t>(i)] == base.params.v[static_cast<size_t>(i)];
  }
  ok = ok && famOk && a.streamCounters[0] > base.streamCounters[0];
  std::string err;
  ok = ok && validateState(a, err);
  RandomOptions zero = opt;
  zero.intensity = 0.0f;
  PluginState z = base;
  randomizeState(z, zero);
  ok = ok && z == base;
  TK_CHECK(ok);
  tk::result("ST-RND-01", ok, "Randomize : deterministe (seed+compteur), compteur different -> different, %d parametres changes, verrous et familles respectes %d, intensite 0 neutre, etat valide", ra.changed, famOk);

  // Mutate : bornes
  bool mok = true;
  for (RandomProfile pr : {RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental}) {
    RandomOptions mo;
    mo.profile = pr;
    mo.intensity = 0.7f;
    PluginState m = a;
    const auto r = mutateState(m, mo);
    const double sc = pr == RandomProfile::Controlled ? 0.3 : (pr == RandomProfile::Industrial ? 0.6 : 1.0);
    for (int i = 0; i < kNumParams; ++i) {
      const auto& s = paramSpec(i);
      if (s.type != ParamType::Float) continue;
      mok = mok && normDiff(static_cast<ParamId>(i), m.params.v[static_cast<size_t>(i)], a.params.v[static_cast<size_t>(i)]) <= 0.7 * sc * 0.15 + 1e-6;
    }
    PluginState m2 = a;
    mutateState(m2, mo);
    mok = mok && r.ok && m == m2;
  }
  TK_CHECK(mok);
  tk::result("ST-RND-02", mok, "Mutate : ecart normalise <= intensite x echelle du profil x 0,15 (Controlled/Industrial/Experimental), deterministe");

  // refus transactionnel : état invalide en entrée -> refus, rien ne change
  PluginState bad = base;
  bad.bank = "../evil";
  const PluginState before = bad;
  const auto rr = randomizeState(bad, opt);
  const bool tok = !rr.ok && bad == before;
  TK_CHECK(tok);
  tk::result("ST-RND-03", tok, "transaction refusee (etat invalide) : etat et compteurs inchanges");
}

void testEnvelopeDelayProtection() {
  constexpr std::array<ParamId, 5> delays{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay,
                                         ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
  constexpr std::array<ParamId, 5> ampShape{ParamId::AmpAttack, ParamId::AmpHold, ParamId::AmpDecay,
                                           ParamId::AmpSustain, ParamId::AmpRelease};
  std::vector<ParamId> shapes(ampShape.begin(), ampShape.end());
  for (int env = 1; env < 5; ++env)
    for (int offset = 1; offset <= 5; ++offset) shapes.push_back(static_cast<ParamId>(idx(delays[env]) + offset));
  std::array<bool, 5> randomized{}, mutated{}, evolved{};
  std::vector<bool> shapesChanged(shapes.size(), false);
  bool ok = !RandomOptions{}.includeEnvelopeDelays;
  int cases = 0;
  const auto preserved = [&](const ParamValues& a, const ParamValues& b) {
    for (auto id : delays) if (a[id] != b[id]) return false;
    return true;
  };
  for (auto profile : {RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental, RandomProfile::Custom}) {
    RandomOptions opt;
    opt.contextual = false;  // Isolate delay/link policy; contextual dependencies have dedicated criteria.
    opt.profile = profile;
    opt.families.fill(false);
    opt.families[static_cast<size_t>(RandomFamily::Envelopes)] = true;
    for (int seed = 0; seed < 8; ++seed) {
      PluginState base = defaultState();
      base.seed = static_cast<std::uint64_t>(0xD31A000 + seed);
      // Alterner zéro et délais déjà réglés : la protection doit conserver la valeur, pas la remettre à zéro.
      for (size_t i = 0; i < delays.size(); ++i) base.params[delays[i]] = seed % 2 ? 0.25f + 0.5f * static_cast<float>(i) : 0.0f;
      for (auto id : shapes) base.params[id] = 0.25f;
      for (bool mutate : {false, true}) {
        const auto run = mutate ? mutateState : randomizeState;
        auto protectedState = base;
        const auto result = run(protectedState, opt);
        ok = ok && result.ok && result.changed > 0 && preserved(protectedState.params, base.params);
        for (size_t i = 0; i < shapes.size(); ++i)
          shapesChanged[i] = shapesChanged[i] || protectedState.params[shapes[i]] != base.params[shapes[i]];
        auto included = opt;
        included.includeEnvelopeDelays = true;
        auto changed = base, repeated = base;
        ok = run(changed, included).ok && run(repeated, included).ok && changed == repeated && ok;
        auto& coverage = mutate ? mutated : randomized;
        for (size_t i = 0; i < delays.size(); ++i) coverage[i] = coverage[i] || changed.params[delays[i]] != base.params[delays[i]];
        included.locks.insert(delays.begin(), delays.end());
        auto locked = base;
        ok = run(locked, included).ok && preserved(locked.params, base.params) && ok;
        included.locks.clear();
        included.families[static_cast<size_t>(RandomFamily::Envelopes)] = false;
        auto excluded = base;
        ok = run(excluded, included).ok && excluded.params == base.params && ok;
        ++cases;
      }
    }
    PluginState base = defaultState();
    for (size_t i = 0; i < delays.size(); ++i) base.params[delays[i]] = 0.25f + 0.5f * static_cast<float>(i);
    for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
      Evolver protectedEvolution, includedEvolution;
      auto included = opt;
      included.includeEnvelopeDelays = true;
      protectedEvolution.start(base, opt, mode, 0.5f);
      includedEvolution.start(base, included, mode, 0.5f);
      // Le choix est capturé au départ d'Evolve ; modifier ensuite les options de l'interface ne le remplace pas.
      included.includeEnvelopeDelays = false;
      for (int step = 0; step < 60; ++step) {
        protectedEvolution.step(1.0 / 30.0);
        includedEvolution.step(1.0 / 30.0);
        for (size_t i = 0; i < delays.size(); ++i) {
          ok = ok && protectedEvolution.apply(delays[i], base.params[delays[i]]) == base.params[delays[i]];
          evolved[i] = evolved[i] || includedEvolution.apply(delays[i], base.params[delays[i]]) != base.params[delays[i]];
        }
      }
      auto committed = base;
      ok = protectedEvolution.commit(committed) && preserved(committed.params, base.params) && ok;
      includedEvolution.stop();
      includedEvolution.start(base, opt, mode, 0.5f);  // reprise sans opt-in : les anciens décalages de DELAY ne doivent pas revenir
      includedEvolution.step(1.0 / 30.0);
      for (auto id : delays) ok = ok && includedEvolution.apply(id, base.params[id]) == base.params[id];
      ++cases;
    }
  }
  for (size_t i = 0; i < delays.size(); ++i) ok = ok && randomized[i] && mutated[i] && evolved[i];
  for (bool changed : shapesChanged) ok = ok && changed;
  TK_CHECK(ok);
  tk::result("ST-RND-04", ok,
             "%d cas, 4 profils : cinq DELAY (0 et non nuls) preserves par defaut ; opt-in Randomize/Mutate/Evolve effectif, "
             "verrous/familles respectes, 25 Attack/Hold/Decay/Sustain/Release toujours variables, Evolve Anchored/Drift et Commit proteges",
             cases);
}

void testRandomLinks() {
  const std::array<ParamId, 5> delays{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay,
                                    ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
  auto base = defaultState();
  RouteTable table;
  std::string error;
  bool ok = table.assign(base.routes, base.nextRouteId, error);
  ok = table.apply({RouteTable::Op::add(kNodeOP3, kNodeOP2), RouteTable::Op::add(kNodeOP4, kNodeOP3),
                    RouteTable::Op::add(kNodeOP1, kNodeOP1), RouteTable::Op::add(kNodeOP2, kPortWtX),
                    RouteTable::Op::add(kNodeWT, kNodeOP4)}).ok && ok;
  base.routes = table.routes();
  base.nextRouteId = table.nextRouteId();
  for (int slot = 0; slot < kMaxRoutes; ++slot) {
    const auto id = routeSlotInfo(slot).depthParam;
    base.params[id] = paramSpec(id).maxValue * (0.25f + 0.03f * static_cast<float>(slot % 7));
  }
  const auto add = [&](ModSource source, ParamId dest, bool locked = false) {
    ModRoute route;
    route.source = source; route.dest = dest; route.depth = 0.37f; route.locked = locked;
    route.curve = ModCurve::SCurve; route.via = ModSource::Macro2; route.smoothMs = 12.5f;
    route.offset = 0.1f; route.invert = true; route.polarity = ModPolarity::Free;
    ok = modAdd(base.mod, route).ok && ok;
  };
  add(ModSource::Lfo1, ParamId::WtX, true);
  add(ModSource::Lfo2, ParamId::WtY);
  for (auto id : delays) add(ModSource::Lfo3, id);
  add(ModSource::Lfo4, ParamId::Op1Ratio);
  add(ModSource::Velocity, ParamId::WtZ);
  const auto network = [](const Route& route) { return routeSlotInfo(routeSlot(route.src, route.dst)).kind == RouteKind::Internal ? 0 : 1; };
  const auto routesIn = [&](const PluginState& s, int which) {
    std::vector<Route> routes;
    for (const auto& route : s.routes) if (network(route) == which) routes.push_back(route);
    return routes;
  };
  const auto protectedDelay = [&](ParamId id) { return std::find(delays.begin(), delays.end(), id) != delays.end(); };
  const auto sameDepths = [](const PluginState& a, const PluginState& b, int which) {
    for (int slot = 0; slot < kMaxRoutes; ++slot) {
      const auto& info = routeSlotInfo(slot);
      if (which >= 0 && (info.kind == RouteKind::Internal ? 0 : 1) != which) continue;
      if (a.params[info.depthParam] != b.params[info.depthParam]) return false;
    }
    return true;
  };
  int cases = 0;
  for (bool mutate : {false, true}) {
    const auto run = mutate ? mutateState : randomizeState;
    RandomOptions off;
    off.families.fill(true);  // l'ancienne famille Topology ne peut pas contourner le nouvel interrupteur
    auto unchanged = base;
    ok = run(unchanged, off).ok && unchanged.routes == base.routes && unchanged.mod == base.mod && sameDepths(unchanged, base, -1) && ok;
    for (int seed = 0; seed < 4; ++seed)
      for (int which = 0; which < 3; ++which)
        for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
          RandomOptions opt;
          opt.contextual = false;  // Isolate delay/link policy; contextual dependencies have dedicated criteria.
          opt.families.fill(false);
          opt.includeLinks = true;
          opt.linkNetworks.fill(false);
          opt.linkNetworks[static_cast<size_t>(which)] = true;
          opt.linkMode = mode; opt.linkCount = 12;
          opt.profile = static_cast<RandomProfile>(seed);
          opt.locks = {ParamId::DepthOp2Op1, ParamId::DepthOp1Wt, ParamId::DepthOp4Op4, ParamId::WtY};
          auto before = base;
          before.seed += static_cast<std::uint64_t>(seed);
          auto result = before, duplicate = before;
          const auto status = run(result, opt);
          ok = status.ok && status.changed > 0 && run(duplicate, opt).ok && result == duplicate && validateState(result, error) && ok;
          // Réseaux non choisis intacts, y compris les quantités de routes absentes.
          for (int other = 0; other < 2; ++other) if (other != which)
            ok = routesIn(result, other) == routesIn(before, other) && sameDepths(result, before, other) && ok;
          if (which != 2) ok = result.mod == before.mod && ok;
          // Les routes verrouillées gardent leur identité, leur causalité et leur quantité.
          for (const auto& route : before.routes) {
            const auto id = routeSlotInfo(routeSlot(route.src, route.dst)).depthParam;
            if (opt.locks.count(id)) ok = std::find(result.routes.begin(), result.routes.end(), route) != result.routes.end() && result.params[id] == before.params[id] && ok;
          }
          ok = result.params[ParamId::DepthOp4Op4] == before.params[ParamId::DepthOp4Op4] && ok;
          for (const auto& original : before.mod.routes) {
            const auto it = std::find_if(result.mod.routes.begin(), result.mod.routes.end(), [&](const ModRoute& r) { return r.id == original.id; });
            if (original.locked || opt.locks.count(original.dest) || protectedDelay(original.dest))
              ok = it != result.mod.routes.end() && *it == original && ok;
            else if (which == 2 && mode != RandomLinkMode::Generate) {
              if (it == result.mod.routes.end()) ok = false;
              else {
                auto compare = *it;
                if (mode == RandomLinkMode::Depths) compare.depth = original.depth;
                else compare.source = original.source, compare.dest = original.dest;
                ok = compare == original && ok;
              }
            }
          }
          for (const auto& route : result.mod.routes) {
            const bool original = std::any_of(before.mod.routes.begin(), before.mod.routes.end(), [&](const ModRoute& r) { return r == route; });
            if (!original) ok = !protectedDelay(route.dest) && !opt.locks.count(route.dest) && ok;
          }
          const size_t count = which == 2 ? result.mod.routes.size() : routesIn(result, which).size();
          const size_t oldCount = which == 2 ? before.mod.routes.size() : routesIn(before, which).size();
          ok = count == (mode == RandomLinkMode::Generate ? 12 : oldCount) && ok;
          if (mode == RandomLinkMode::Depths) {
            ok = result.routes == before.routes && result.nextRouteId == before.nextRouteId && result.mod.nextId == before.mod.nextId && ok;
            for (int slot = 0; slot < kMaxRoutes; ++slot) {
              const auto& info = routeSlotInfo(slot);
              const bool present = std::any_of(before.routes.begin(), before.routes.end(), [&](const Route& r) { return r.src == info.src && r.dst == info.dst; });
              if (!present) ok = result.params[info.depthParam] == before.params[info.depthParam] && ok;
            }
          }
          for (auto value : modRouteStatus(result.mod)) ok = value == ModInactive::Active && ok;
          opt.intensity = 0;
          auto neutral = before;
          ok = run(neutral, opt).ok && neutral == before && ok;
          ++cases;
        }
  }
  // Les protections peuvent dépasser le nombre cible ; Generate doit les conserver au complet.
  RandomOptions opt;
  opt.contextual = false;  // Isolate delay/link policy; contextual dependencies have dedicated criteria.
  opt.families.fill(false); opt.includeLinks = true; opt.linkNetworks = {false, false, true};
  opt.linkMode = RandomLinkMode::Generate; opt.linkCount = 1; opt.locks.insert(ParamId::WtY);
  auto protectedOnly = base;
  ok = randomizeState(protectedOnly, opt).ok && protectedOnly.mod.routes.size() == 7 && ok;
  // Opt-in des délais autorise aussi leurs liaisons existantes ; verrou de route et verrou de destination priment.
  opt.includeEnvelopeDelays = true; opt.linkMode = RandomLinkMode::Depths;
  auto delayDepths = base;
  ok = randomizeState(delayDepths, opt).ok && ok;
  for (size_t i = 2; i < 7; ++i) ok = delayDepths.mod.routes[i].depth != base.mod.routes[i].depth && ok;
  for (size_t i = 0; i < 2; ++i) ok = delayDepths.mod.routes[i] == base.mod.routes[i] && ok;
  // Échec transactionnel : aucun état ni compteur partiel.
  auto invalid = base;
  invalid.mod.routes.front().dest = ParamId::Count;
  const auto invalidBefore = invalid;
  ok = !randomizeState(invalid, opt).ok && invalid == invalidBefore && ok;
  // Evolve : seules les quantités de routes présentes et sélectionnées ; jamais la structure.
  for (int selected = -1; selected < 2; ++selected) {
    RandomOptions evo;
    evo.contextual = false;  // Structural relevance is tested separately.
    evo.families.fill(false); evo.includeLinks = selected >= 0; evo.linkNetworks = {selected == 0, selected == 1, true};
    Evolver e;
    e.start(base, evo, EvolveMode::Drift, 0.5f);
    for (int step = 0; step < 60; ++step) e.step(1.0 / 30.0);
    auto committed = base;
    ok = e.commit(committed) && committed.routes == base.routes && committed.mod == base.mod && ok;
    bool changed = false;
    for (int slot = 0; slot < kMaxRoutes; ++slot) {
      const auto& info = routeSlotInfo(slot);
      const bool present = std::any_of(base.routes.begin(), base.routes.end(), [&](const Route& r) { return r.src == info.src && r.dst == info.dst; });
      const bool allowed = selected >= 0 && (info.kind == RouteKind::Internal ? 0 : 1) == selected && present;
      if (!allowed) ok = committed.params[info.depthParam] == base.params[info.depthParam] && ok;
      else changed = changed || committed.params[info.depthParam] != base.params[info.depthParam];
    }
    if (selected >= 0) ok = changed && ok;
  }
  TK_CHECK(ok);
  tk::result("ST-RND-05", ok,
             "%d cas, 3 reseaux x 3 modes x 2 actions x 4 profils : opt-in, comptages, verrous, DELAY, reseaux non choisis, "
             "identites, reglages preserves, validite/activite, determinisme, intensite 0, refus atomique ; Evolve limite aux profondeurs FM/CROSS presentes",
             cases);
}

void testUndo() {
  UndoStack u;
  PluginState s = defaultState();
  std::vector<PluginState> hist{s};
  RandomOptions opt;
  for (int k = 0; k < 140; ++k) {
    PluginState n = hist.back();
    randomizeState(n, opt);
    u.push(hist.back(), n, "randomize");
    hist.push_back(n);
  }
  bool ok = u.size() == UndoStack::kCapacity;
  // undo jusqu'au bout : on retrouve l'état d'il y a 128 transactions
  const PluginState* cur = nullptr;
  int n = 0;
  while (const PluginState* p = u.undo()) {
    cur = p;
    ++n;
  }
  ok = ok && n == 128 && cur && *cur == hist[hist.size() - 1 - 128];
  // redo exact, sans tirage (compteurs restaurés)
  const PluginState* r1 = u.redo();
  ok = ok && r1 && *r1 == hist[hist.size() - 128] && r1->streamCounters == hist[hist.size() - 128].streamCounters;
  // nouvelle transaction : redo effacé
  PluginState x = *r1;
  x.params[ParamId::WtX] = 0.77f;
  u.push(*r1, x, "edit");
  ok = ok && !u.canRedo() && u.undoCause() == "edit";
  const int before = u.size();
  u.push(x, x, "doublon");
  ok = ok && u.size() == before;
  TK_CHECK(ok);
  tk::result("UNDO-01", ok, "Undo/Redo : capacite 128 (140 poussees), restauration exacte avec compteurs RNG, redo sans tirage, redo efface par une nouvelle transaction, doublon ignore ; memoire estimee %zu octets", u.memoryEstimate());
}

void testEvolve() {
  PluginState s = defaultState();
  RandomOptions opt;
  opt.intensity = 0.8f;
  opt.profile = RandomProfile::Industrial;
  const double bound = 0.8 * 0.6 * 0.25;
  auto run = [&](EvolveMode m, double& ms) {
    Evolver e;
    e.start(s, opt, m, 0.5f);
    bool within = true;
    ms = 0.0;
    int cnt = 0;
    for (int t = 0; t < 60 * 30; ++t) {
      e.step(1.0 / 30.0);
      for (int i = 0; i < kNumParams; ++i) {
        const float o = e.offsets()[static_cast<size_t>(i)];
        within = within && std::fabs(o) <= bound + 1e-6;
        if (Evolver::whitelisted(static_cast<ParamId>(i)) && o != 0.0f) {
          ms += o * o;
          ++cnt;
        }
        if (!Evolver::whitelisted(static_cast<ParamId>(i))) within = within && o == 0.0f;
      }
    }
    ms = cnt ? ms / cnt : 0.0;
    return std::make_pair(within, e);
  };
  double msA, msD;
  auto a = run(EvolveMode::Anchored, msA);
  auto d = run(EvolveMode::Drift, msD);
  PluginState c = s;
  const bool committed = a.second.commit(c);
  bool commitOk = committed;
  for (int i = 0; i < kNumParams; ++i)
    commitOk = commitOk && c.params.v[static_cast<size_t>(i)] == sanitize(static_cast<ParamId>(i), a.second.apply(static_cast<ParamId>(i), s.params.v[static_cast<size_t>(i)]));
  a.second.reset();
  bool resetOk = true;
  for (float o : a.second.offsets()) resetOk = resetOk && o == 0.0f;
  std::string err;
  const bool ok = a.first && d.first && msA < msD && commitOk && resetOk && validateState(c, err);
  TK_CHECK(ok);
  tk::result("EVO-01", ok, "Evolve : decalages bornes (<= %.3f) Anchored/Drift %d/%d ; moyenne quadratique Anchored %.2e < Drift %.2e ; Commit = Base + decalage %d ; Reset nul %d ; hors liste blanche inchange",
             bound, a.first, d.first, msA, msD, commitOk, resetOk);
}

void testLibrary() {
  const std::string dir = (std::filesystem::temp_directory_path() / "sbd_presets_test").string();
  std::error_code ec;
  std::filesystem::remove_all(dir, ec);
  PresetLibrary lib(dir);
  bool ok = true;
  std::string err;
  int factory = 0;
  for (const auto& p : lib.list()) {
    PluginState s;
    ok = ok && lib.load(p, s, err) && validateState(s, err);
    ++factory;
  }
  PluginState s = defaultState();
  RandomOptions opt;
  randomizeState(s, opt);
  ok = ok && lib.save("Mon preset/1", s, {"test", "dark"}, err);
  const auto items = lib.list();
  PresetInfo mine;
  for (const auto& p : items)
    if (!p.factory) mine = p;
  PluginState back;
  ok = ok && !mine.path.empty() && lib.load(mine, back, err) && back.params == s.params && back.routes == s.routes && back.mod == s.mod &&
       mine.tags.size() == 2 && !back.hasInstance;
  ok = ok && lib.setFavorite(mine, true, err);
  for (const auto& p : lib.list())
    if (!p.factory) ok = ok && p.favorite;
  {
    std::ofstream bad(dir + "/corrompu.sdpreset");
    bad << "SUBDESTRUCKT_STATE 2\nscope preset\nparam wt.x 0xzz\n";
  }
  PresetInfo c;
  c.path = dir + "/corrompu.sdpreset";
  PluginState junk;
  ok = ok && !lib.load(c, junk, err);
  std::filesystem::remove_all(dir, ec);
  TK_CHECK(ok);
  tk::result("PRE-01", ok, "bibliotheque : %d presets usine valides et chargeables ; sauvegarde atomique/rechargement exact (scope preset, tags) ; favori persistant ; fichier corrompu refuse", factory);
}

void testAssets() {
  bool ok = sha256Hex("abc", 3) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" &&
            sha256Hex("", 0) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855";
  // WAV float32 : écriture puis lecture identiques
  const std::string dir = (std::filesystem::temp_directory_path() / "sbd_wta_test").string();
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  std::vector<float> sig(2048 * 6);
  for (size_t i = 0; i < sig.size(); ++i) {
    const double ph = static_cast<double>(i % 2048) / 2048.0;
    const int w = static_cast<int>(i / 2048);
    sig[i] = static_cast<float>(std::sin(2.0 * 3.14159265358979 * ph) * (1.0 - 0.1 * w) + 0.1 * w * std::sin(6.0 * 3.14159265358979 * ph));
  }
  std::string err;
  const std::string wav = dir + "/cycles.wav";
  std::vector<float> back;
  double sr = 0.0;
  ok = ok && writeWavFloat(wav, sig, 48000.0, err) && readWavMono(wav, back, sr, err) && back == sig && sr == 48000.0;
  // import de cycles 2048 : contenu brut exact ; identifiant déterministe
  auto b1 = bankFromCycles(sig, 2048, "test", err), b2 = bankFromCycles(sig, 2048, "test", err);
  ok = ok && b1 && b2 && b1->id() == b2->id() && b1->raw() == sig && b1->nx() == 6 && b1->ny() == 1 && b1->id().rfind("user:", 0) == 0;
  // cycle 1024 sinus -> sinus 2048
  std::vector<float> s1(1024 * 2);
  for (size_t i = 0; i < s1.size(); ++i) s1[i] = static_cast<float>(std::sin(2.0 * 3.14159265358979 * static_cast<double>(i % 1024) / 1024.0));
  auto b3 = bankFromCycles(s1, 1024, "sin", err);
  double worst = 0.0;
  if (b3)
    for (int i = 0; i < 2048; ++i) worst = std::max(worst, std::fabs(static_cast<double>(b3->raw()[static_cast<size_t>(i)]) - std::sin(2.0 * 3.14159265358979 * i / 2048.0)));
  ok = ok && b3 && worst < 1e-5;
  // état avec banque intégrée : aller-retour exact, altération refusée
  PluginState s = defaultState();
  s.bank = b1->id();
  s.bankRaw = b1->raw();
  s.bankNx = b1->nx();
  s.bankNy = b1->ny();
  s.bankName = "test";
  PluginState d;
  const std::string txt = encodeState(s, "w", StateScope::Preset);
  ok = ok && decodeState(txt, d, err) && d.bankRaw == s.bankRaw && d.bank == s.bank;
  std::string bad = txt;
  const size_t p = bad.find("bankdata ");
  const size_t q = bad.find(' ', bad.find(' ', bad.find(' ', bad.find(' ', p) + 1) + 1) + 1) + 10;
  bad[q] = bad[q] == 'A' ? 'B' : 'A';
  PluginState junk;
  ok = ok && !decodeState(bad, junk, err);
  std::filesystem::remove_all(dir, ec);
  TK_CHECK(ok);
  tk::result("WTA-01", ok, "SHA-256 (vecteurs FIPS) ; WAV float32 aller-retour exact ; import cycles 2048 exact, id deterministe %s ; cycle 1024 -> 2048 ecart %.2g (< 1e-5) ; banque integree a l'etat : aller-retour exact, alteration refusee",
             b1 ? b1->id().c_str() : "-", worst);
}

}  // namespace

void runStateTests2() {
  std::printf("[arch-g4 etat]\n");
  testRandomize();
  testEnvelopeDelayProtection();
  testRandomLinks();
  testUndo();
  testEvolve();
  testLibrary();
  testAssets();
}

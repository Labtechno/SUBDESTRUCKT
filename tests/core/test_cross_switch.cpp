// Explicit route switches: remembered connection, independent depth/modulation, RT-safe gate.
#include <algorithm>
#include <cmath>
#include <sstream>
#include <string>

#include "RenderHelper.h"
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/RandomContext.h"

using namespace sbd;
namespace {
using Op = RouteTable::Op;

void topologyAndState() {
  RouteTable table;
  TK_CHECK(table.apply({Op::add(kNodeWT, kNodeOP1), Op::add(kNodeOP1, kNodeWT)}).ok);
  const auto original = table.routes();
  const auto next = table.nextRouteId();
  const auto order = table.compile().order;
  const auto id = table.findPair(kNodeOP1, kNodeWT)->id;
  TK_CHECK(table.findId(id)->cls == CausalClass::Delayed);
  TK_CHECK(table.apply({Op::setEnabled(id, false)}).ok);
  TK_CHECK(!table.findId(id)->enabled && table.findId(id)->cls == CausalClass::Delayed);
  TK_CHECK(table.nextRouteId() == next && table.compile().order == order && table.compile().numEdges == 2);
  const auto compiled = table.compile();
  bool found = false;
  for (int i = 0; i < compiled.numEdges; ++i)
    if (compiled.edges[static_cast<size_t>(i)].routeId == id) found = !compiled.edges[static_cast<size_t>(i)].enabled;
  TK_CHECK(found);
  const auto off = table.routes();
  TK_CHECK(!table.apply({Op::setEnabled(id, true), Op::setEnabled(999999, false)}).ok);
  TK_CHECK(table.routes() == off && table.nextRouteId() == next);
  TK_CHECK(table.apply({Op::setEnabled(id, true)}).ok && table.routes() == original);

  auto state = defaultState();
  state.routes = original; state.nextRouteId = next;
  state.params[ParamId::DepthOp1Wt] = 2.75f;
  ModRoute mod; mod.source = ModSource::EnvWt; mod.dest = ParamId::DepthOp1Wt; mod.depth = .3f;
  TK_CHECK(modAdd(state.mod, mod).ok);
  const auto onState = state;
  state.routes = off;
  std::string error;
  PluginState loaded;
  const auto text = encodeState(state, "switch-test");
  TK_CHECK(text.rfind("SUBDESTRUCKT_STATE 7\n", 0) == 0);
  TK_CHECK(decodeState(text, loaded, error) && loaded == state);
  TK_CHECK(loaded.params[ParamId::DepthOp1Wt] == 2.75f && loaded.mod == onState.mod);
  for (const auto scope : {StateScope::Preset, StateScope::Daw}) {
    const auto encoded = encodeState(state, "switch-test", scope);
    TK_CHECK(decodeState(encoded, loaded, error) && loaded.routes == state.routes && loaded.mod == state.mod);
  }
  const auto legacy = encodeState(onState, "switch-test");
  TK_CHECK(legacy.rfind("SUBDESTRUCKT_STATE 6\n", 0) == 0);
  TK_CHECK(decodeState(legacy, loaded, error) && loaded == onState);
  TK_CHECK(std::all_of(loaded.routes.begin(), loaded.routes.end(), [](const Route& r) { return r.enabled; }));
  // An old version must not silently accept the new switch field.
  auto corrupt = text; corrupt.replace(0, std::string("SUBDESTRUCKT_STATE 7").size(), "SUBDESTRUCKT_STATE 6");
  const auto untouched = loaded;
  TK_CHECK(!decodeState(corrupt, loaded, error) && loaded == untouched);
  corrupt = text; corrupt.replace(corrupt.find("enabled=0"), 9, "enabled=2");
  TK_CHECK(!decodeState(corrupt, loaded, error) && loaded == untouched);
  UndoStack undo; undo.push(onState, state, "route switch");
  const auto* before = undo.undo(); TK_CHECK(before && *before == onState);
  const auto* after = undo.redo(); TK_CHECK(after && *after == state);
}

th::Scenario routeScenario(bool hasRoute, bool on, bool modulated, Quality quality = Quality::Normal) {
  th::Scenario s;
  s.samples = 8192; s.block = 64;
  s.params[ParamId::PerfBalance] = 0.f;
  s.params[ParamId::WtLevel] = .7f;
  s.params[ParamId::Op1Level] = .6f;
  s.params[ParamId::AmpSustain] = 1.f;
  s.params[ParamId::DepthOp1Wt] = modulated ? 0.f : 3.f;
  if (hasRoute) s.topology = {Op::add(kNodeOP1, kNodeWT), Op::setEnabled(1, on)};
  s.events = {MidiEvent::noteOn(0, 60, 127)};
  s.beforeBlock = [modulated, quality](Engine& engine, ParamValues&, RouteTable&, long long pos) {
    if (pos == 4096 && modulated) {
      // Positive control: the fixture must actually move a zero base before comparing ON and OFF.
      TK_CHECK(engine.testSource(ModSource::EnvAmp) > .5);
      TK_CHECK(engine.testEffectiveDepth(routeSlot(kNodeOP1, kNodeWT)) > .5);
    }
    if (pos != 0) return;
    // Re-prepare exercises OFF persistence on sample-rate/quality reconfiguration as well as startup.
    TK_CHECK(engine.prepare(48000, 64, quality));
    if (modulated) {
      ModMatrixState matrix; ModRoute r;
      r.source = ModSource::EnvAmp; r.dest = ParamId::DepthOp1Wt; r.depth = .25f; r.smoothMs = 0;
      TK_CHECK(modAdd(matrix, r).ok);
      engine.setModMatrixImmediate(*compileModMatrix(matrix));
    }
  };
  return s;
}

void audioAndTransitions() {
  for (const auto quality : {Quality::Normal, Quality::High}) {
    for (const bool modulated : {false, true}) {
      const auto missing = th::render(routeScenario(false, false, modulated, quality));
      const auto off = th::render(routeScenario(true, false, modulated, quality));
      const auto on = th::render(routeScenario(true, true, modulated, quality));
      TK_CHECK(th::sameFloats(missing.L, off.L) && th::sameFloats(missing.R, off.R));
      TK_CHECK(!th::sameFloats(on.L, off.L));
      TK_CHECK(off.finalTable.routes().size() == 1 && !off.finalTable.routes()[0].enabled);
      TK_CHECK(off.allocations == 0 && on.allocations == 0 && off.nonFinite == 0 && on.nonFinite == 0);
    }
  }
  auto s = routeScenario(true, true, true);
  s.samples = 12288;
  const auto initialize = s.beforeBlock;
  bool fadedOff = false, fadedOn = false, settledOff = false, settledOn = false;
  s.beforeBlock = [&](Engine& engine, ParamValues& params, RouteTable& routes, long long pos) {
    initialize(engine, params, routes, pos);
    const float gain = engine.telemetry().edgeGain[static_cast<size_t>(routeSlot(kNodeOP1, kNodeWT))].load();
    if (pos > 2048 && pos < 4096) fadedOff = fadedOff || (gain > 0 && gain < 1);
    if (pos == 4096) settledOff = gain == 0;
    if (pos > 8192) fadedOn = fadedOn || (gain > 0 && gain < 1);
    if (pos == 10240) settledOn = gain == 1;
    if (pos == 2048 || pos == 8192) {
      const auto id = routes.findPair(kNodeOP1, kNodeWT)->id;
      TK_CHECK(th::publish(engine, routes, {Op::setEnabled(id, pos == 8192)}));
      TK_CHECK(params[ParamId::DepthOp1Wt] == 0.f);
    }
  };
  const auto toggled = th::render(s);
  TK_CHECK(fadedOff && fadedOn && settledOff && settledOn);
  TK_CHECK(toggled.finalTable.routes().size() == 1 && toggled.finalTable.routes()[0].id == 1 && toggled.finalTable.routes()[0].enabled);
  TK_CHECK(toggled.finalTable.nextRouteId() == 2 && toggled.nonFinite == 0 && toggled.allocations == 0);
}

void randomRespectsSwitches() {
  auto s = defaultState();
  s.params[ParamId::DepthOp1Wt] = 2.75f;
  for (auto& r : s.routes) if (r.src == kNodeOP1 && r.dst == kNodeWT) r.enabled = false;
  const auto memory = *std::find_if(s.routes.begin(), s.routes.end(), [](const Route& r) { return !r.enabled; });
  ModRoute r; r.source = ModSource::Velocity; r.dest = ParamId::DepthOp1Wt; r.depth = .3f;
  TK_CHECK(modAdd(s.mod, r).ok);
  const auto c = computeRandomContext(s);
  TK_CHECK(!c.active(ParamId::DepthOp1Wt) && !c.modRoutes.back());
  for (const bool contextual : {false, true}) for (const auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
    auto candidate = s;
    RandomOptions opt; opt.families.fill(false); opt.includeLinks = true;
    opt.linkNetworks = {false, true, false}; opt.linkMode = mode; opt.contextual = contextual;
    TK_CHECK(randomizeState(candidate, opt).ok);
    const auto it = std::find_if(candidate.routes.begin(), candidate.routes.end(), [&](const Route& route) { return route.id == memory.id; });
    TK_CHECK(it != candidate.routes.end() && *it == memory && candidate.params[ParamId::DepthOp1Wt] == 2.75f && candidate.mod == s.mod);
    Evolver e; e.start(s, opt, EvolveMode::Drift, 2.f); e.step(.5);
    TK_CHECK(e.apply(ParamId::DepthOp1Wt, 2.75f) == 2.75f);
  }
}
} // namespace

void runCrossSwitchTests() {
  topologyAndState();
  audioAndTransitions();
  randomRespectsSwitches();
}

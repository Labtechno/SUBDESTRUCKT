// Contextual Random: dependency contracts and preservation of dormant controls.
#include <array>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/RandomContext.h"
#include "core/WtAssets.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"

using namespace sbd;
namespace {
ParamId flt(FltOff off) { return static_cast<ParamId>(idx(ParamId::FltWtType) + static_cast<int>(off)); }
ParamId dst(DstOff off) { return static_cast<ParamId>(idx(ParamId::DstWt1Type) + static_cast<int>(off)); }
PluginState isolated() {
  auto s = defaultState();
  s.routes.clear(); s.nextRouteId = 1;
  s.mod = {};
  return s;
}
bool link(PluginState& s, int src, int port, float depth) {
  RouteTable routes;
  std::string error;
  if (!routes.assign(s.routes, s.nextRouteId, error) || !routes.apply({RouteTable::Op::add(src, port)}).ok) return false;
  s.routes = routes.routes(); s.nextRouteId = routes.nextRouteId();
  s.params[routeSlotInfo(routeSlot(src, port)).depthParam] = depth;
  return true;
}
bool mod(PluginState& s, ModSource source, ParamId dest, float depth = .5f) {
  ModRoute r; r.source = source; r.dest = dest; r.depth = depth;
  return modAdd(s.mod, r).ok;
}
bool checkCase(bool condition, const char* label) {
  if (!condition) tk::info("Random context: %s", label);
  return TK_CHECK(condition);
}

bool dependencies() {
  bool ok = true;
  auto expect = [&](bool condition, const char* label) { ok = checkCase(condition, label) && ok; };
  auto s = isolated();
  auto c = computeRandomContext(s);
  expect(!c.active(ParamId::WtX) && !c.active(ParamId::WtY), "Saw: both scan axes dormant");
  s.bank = "factory:basic";
  c = computeRandomContext(s);
  expect(c.active(ParamId::WtX) && !c.active(ParamId::WtY), "Basic: X varies, single-row Y dormant");
  s.params[ParamId::WtXMorph] = 2;
  c = computeRandomContext(s);
  expect(!c.active(ParamId::WtInterp) && c.active(ParamId::WtRender), "Spectral reader bypasses INTERP, retains RENDER");

  // Dimensions alone cannot prove variation: all four embedded cycles are identical.
  s = isolated();
  const auto wave = WtGenerator::sine();
  for (int i = 0; i < 4; ++i) s.bankRaw.insert(s.bankRaw.end(), wave.begin(), wave.end());
  s.bankNx = s.bankNy = 2; s.bankName = "Context duplicate grid";
  s.bank = userBankId(2, 2, s.bankRaw);
  c = computeRandomContext(s);
  expect(!c.active(ParamId::WtX) && !c.active(ParamId::WtY), "Identical 2x2 cycles: neither axis changes content");

  s = isolated();
  c = computeRandomContext(s);
  expect(!c.active(flt(FltOff::Cutoff)), "OFF filter hides cutoff");
  s.params[ParamId::FltWtType] = 1; s.params[flt(FltOff::Mix)] = 0;
  c = computeRandomContext(s);
  expect(!c.active(flt(FltOff::Cutoff)) && c.active(flt(FltOff::Out)), "Dry filter: cutoff dormant, output gain still applies");
  s.params[flt(FltOff::Mix)] = 1;
  c = computeRandomContext(s);
  expect(c.active(flt(FltOff::Cutoff)) && !c.active(flt(FltOff::Drive)), "F1 exposes cutoff but ignores F3 drive");
  s.params[ParamId::FltWtType] = 2; s.params[flt(FltOff::CombFb)] = 0;
  c = computeRandomContext(s);
  expect(!c.active(flt(FltOff::Cutoff)) && c.active(flt(FltOff::CombFb)), "Comb without feedback is transparent; feedback can activate it");
  s.params[flt(FltOff::CombFb)] = .5f;
  expect(computeRandomContext(s).active(flt(FltOff::Cutoff)), "Comb cutoff becomes useful with feedback");
  s.params[ParamId::FltWtType] = 4; s.params[flt(FltOff::Exc)] = 1;
  s.params[ParamId::PerfBalance] = 1; s.params[ParamId::WtLevel] = 0;
  expect(computeRandomContext(s).active(flt(FltOff::Cutoff)), "Note excitation survives zero WT input and FM-only oscillator balance");

  s = isolated(); s.params[ParamId::DstWt1Type] = 4;
  s.params[dst(DstOff::S1Mode)] = 0;
  c = computeRandomContext(s);
  expect(c.active(dst(DstOff::S1Freq)) && !c.active(dst(DstOff::S1Shift)) && !c.active(dst(DstOff::N1Drive)), "S1 Ring selects its own controls");
  s.params[dst(DstOff::S1Mode)] = 1;
  c = computeRandomContext(s);
  expect(!c.active(dst(DstOff::S1Freq)) && !c.active(dst(DstOff::S1Carrier)) && c.active(dst(DstOff::S1Shift)), "S1 Shift ignores Ring carrier/frequency");
  s.params[ParamId::DstWt1Type] = 5; s.params[dst(DstOff::N2Fb)] = 0;
  c = computeRandomContext(s);
  expect(!c.active(dst(DstOff::N2Delay)) && c.active(dst(DstOff::N2Fb)) && !c.active(dst(DstOff::N2SelfOsc)), "N2 zero feedback and unarmed self oscillation");
  s.params[dst(DstOff::N2Fb)] = .5f;
  expect(computeRandomContext(s).active(dst(DstOff::N2Delay)), "N2 feedback activates delay");

  s = isolated();
  expect(link(s, kNodeOP2, kNodeOP1, 1), "Set up OP2 -> OP1");
  c = computeRandomContext(s);
  expect(c.active(ParamId::Op2Ratio) && c.active(ParamId::Op2Ac) && !c.active(ParamId::Op2Mode), "Zero-level OP2 modulates OP1; outgoing coupling applies without an incoming edge");
  s.params[ParamId::Op2Mute] = 1;
  expect(computeRandomContext(s).active(ParamId::Op2Ratio), "Audio mute keeps OP2 modulation alive");
  s.params[ParamId::Op2Enable] = 0;
  expect(!computeRandomContext(s).active(ParamId::Op2Ratio), "Disabled OP2 does not modulate");

  s = isolated(); c = computeRandomContext(s);
  expect(!c.active(ParamId::Lfo1Rate) && !c.active(ParamId::EnvAux1Attack), "Unconnected LFO and auxiliary envelope are dormant");
  expect(mod(s, ModSource::EnvAux1, ParamId::Lfo1Rate) && mod(s, ModSource::Lfo1, ParamId::WtCoarse), "Set up indirect AUX -> LFO -> pitch path");
  c = computeRandomContext(s);
  expect(c.active(ParamId::Lfo1Rate) && c.active(ParamId::EnvAux1Attack) && c.sources[static_cast<size_t>(ModSource::EnvAux1)], "Indirect upstream source remains useful");
  expect(c.modRoutes.size() == 2 && c.modRoutes[0] && c.modRoutes[1], "Both edges of indirect modulation are effective");
  s.mod.routes.back().enabled = false;
  c = computeRandomContext(s);
  expect(!c.active(ParamId::Lfo1Rate) && !c.active(ParamId::EnvAux1Attack), "Disabled terminal connection breaks the indirect path");
  expect(c.modRoutes.size() == 2 && !c.modRoutes[0] && !c.modRoutes[1], "Disabled terminal edge also makes upstream edge ineffective");
  s.mod.routes.back().enabled = true; s.mod.routes.back().depth = 0;
  expect(!computeRandomContext(s).active(ParamId::Lfo1Rate), "Zero-depth connection does not consume LFO");
  for (auto target : {ParamId::OutGain, ParamId::PerfBalance}) {
    s = isolated(); expect(mod(s, ModSource::Lfo1, target), "Set up global audio modulation");
    expect(computeRandomContext(s).active(ParamId::Lfo1Rate), "Output gain / balance routes consume LFO");
  }
  s = isolated(); expect(mod(s,ModSource::Y2Wt1,ParamId::OutGain), "Set up Y2 output modulation");
  expect(!computeRandomContext(s).modRoutes[0], "A non-Y2 module cannot supply Y2 modulation");
  s.params[ParamId::DstWt1Type] = 7; s.params[dst(DstOff::Mix)] = 0;
  c = computeRandomContext(s);
  expect(c.modRoutes[0] && c.active(dst(DstOff::Y2Attack)), "Y2 detector remains useful for modulation at dry mix");
  s = isolated(); expect(mod(s, ModSource::Lfo1, ParamId::WtCoarse), "Set up Via-gated modulation");
  s.mod.routes[0].via = ModSource::Macro1;
  c = computeRandomContext(s);
  expect(!c.active(ParamId::Lfo1Rate) && !c.modRoutes[0], "Zero macro at full Via amount blocks modulation");
  s.params[ParamId::Macro1] = .5f;
  c = computeRandomContext(s);
  expect(c.active(ParamId::Lfo1Rate) && c.active(ParamId::Macro1) && c.modRoutes[0], "Nonzero Via macro opens modulation");
  s = isolated(); expect(mod(s, ModSource::Macro1, ParamId::WtCoarse), "Set up zero macro modulation");
  c = computeRandomContext(s);
  expect(!c.modRoutes[0], "Plain zero macro contributes nothing");
  s.mod.routes[0].invert = true;
  c = computeRandomContext(s);
  expect(c.modRoutes[0] && c.active(ParamId::Macro1), "Inverted zero macro contributes a nonzero constant");
  s.mod.routes[0].invert = false; s.mod.routes[0].polarity = ModPolarity::Free; s.mod.routes[0].offset = .5f;
  c = computeRandomContext(s);
  expect(c.modRoutes[0] && c.active(ParamId::Macro1), "Free offset makes a zero macro route effective");

  s = isolated(); s.params[ParamId::WtZAType] = 7; s.params[ParamId::WtZ] = 0;
  expect(link(s, kNodeOP1, kPortWtZ, .5f) && link(s, kNodeOP1, kPortWtChar, .5f), "Set up incoming WT Z and CHAR topology");
  c = computeRandomContext(s);
  expect(c.active(ParamId::WtZADepth) && c.active(ParamId::WtZAShape) && c.active(ParamId::WtCharMode), "Incoming topology makes zero-base Z and character controls effective");
  s.params[ParamId::WtZAType] = 1;
  expect(!computeRandomContext(s).active(ParamId::WtZAShape), "Fold ignores Shape even with active depth");
  return ok;
}

bool operations() {
  bool ok = RandomOptions{}.contextual;
  auto expect = [&](bool condition, const char* label) { ok = checkCase(condition, label) && ok; };
  constexpr std::array<ParamId, 5> delays{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay,
                                         ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
  auto base = isolated(); base.params[ParamId::WtX] = .37f; base.params[ParamId::WtY] = .63f;
  for (size_t i = 0; i < delays.size(); ++i) base.params[delays[i]] = .1f + static_cast<float>(i) * .1f;
  RandomOptions wt;
  wt.families.fill(false); wt.families[static_cast<size_t>(RandomFamily::Wavetable)] = true;
  wt.locks.insert(ParamId::WtFine);
  for (bool mutate : {false, true}) {
    const auto run = mutate ? mutateState : randomizeState;
    auto a = base, b = base;
    const auto ra = run(a, wt), rb = run(b, wt);
    expect(ra.ok && rb.ok && a == b && ra.changed > 0 && ra.skippedInactive > 0, "Contextual operations are deterministic and report dormant controls");
    expect(a.params[ParamId::WtX] == (mutate ? base.params[ParamId::WtX] : paramSpec(ParamId::WtX).defaultValue) &&
           a.params[ParamId::WtY] == (mutate ? base.params[ParamId::WtY] : paramSpec(ParamId::WtY).defaultValue),
           "Randomize resets dormant Saw axes; Mutate preserves their stored values");
    expect(a.params[ParamId::WtFine] == base.params[ParamId::WtFine] && a.params[ParamId::Op1Ratio] == base.params[ParamId::Op1Ratio], "Locks and excluded families survive contextual filtering");
    UndoStack undo; undo.push(base, a, "Contextual test");
    const auto* previous = undo.undo();
    expect(previous && *previous == base, "Undo restores pre-operation values and RNG counters");
    const auto* restored = undo.redo();
    expect(restored && *restored == a, "Redo restores contextual result and RNG counters");
    for (auto delay : delays) expect(a.params[delay] == base.params[delay], "Envelope delay preservation");
    auto legacy = wt; legacy.contextual = false;
    a = base;
    const auto result = run(a, legacy);
    expect(result.ok && a.params[ParamId::WtX] != base.params[ParamId::WtX] && a.params[ParamId::WtY] != base.params[ParamId::WtY], "Opt-out restores unrestricted Saw axis randomization");

    // Lock the module structure: Randomize resets eligible dormant settings while Mutate preserves them.
    RandomOptions filters; filters.families.fill(false);
    filters.families[static_cast<size_t>(RandomFamily::Filters)] = true;
    filters.locks.insert(ParamId::FltWtType); filters.locks.insert(flt(FltOff::Mix));
    for (int type : {0, 1}) {
      auto dry = base; dry.params[ParamId::FltWtType] = static_cast<float>(type);
      dry.params[flt(FltOff::Mix)] = 0; dry.params[flt(FltOff::Cutoff)] = 1234;
      const auto r = run(dry, filters);
      expect(r.ok && dry.params[flt(FltOff::Cutoff)] == (mutate ? 1234 : paramSpec(flt(FltOff::Cutoff)).defaultValue),
             "OFF / locked-dry filter: Randomize resets cutoff, Mutate preserves it");
    }
  }

  RandomOptions all;
  for (bool mutate : {false, true}) {
    auto state = base;
    const auto result = mutate ? mutateState(state, all) : randomizeState(state, all);
    expect(result.ok, "Full contextual operation valid");
    for (auto delay : delays) expect(state.params[delay] == base.params[delay], "Default delay protection with all families enabled");
  }
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    Evolver e, repeated;
    e.start(base, all, mode, .5f); repeated.start(base, all, mode, .5f);
    for (int step = 0; step < 60; ++step) { e.step(1.0 / 30.0); repeated.step(1.0 / 30.0); }
    expect(e.offsets() == repeated.offsets() && e.counter() == repeated.counter(), "Evolve determinism");
    for (auto id : {ParamId::WtX, ParamId::WtY, ParamId::Lfo1Rate, ParamId::EnvAux1Attack})
      expect(e.apply(id, base.params[id]) == base.params[id], "Evolve preserves dormant Saw axes and unused sources");
    for (auto delay : delays) expect(e.apply(delay, base.params[delay]) == base.params[delay], "Evolve protects envelope delays");
    auto committed = base;
    expect(e.commit(committed), "Evolve commit succeeds");
    expect(committed.params[ParamId::WtX] == base.params[ParamId::WtX] && committed.params[ParamId::Lfo1Rate] == base.params[ParamId::Lfo1Rate], "Evolve commit preserves dormant values");
  }

  RandomOptions generated; generated.families.fill(false); generated.includeLinks = true;
  generated.linkNetworks = {false, false, true}; generated.linkMode = RandomLinkMode::Generate; generated.linkCount = 8;
  for (int seed = 0; seed < 8; ++seed) {
    auto state = base; state.seed += static_cast<std::uint64_t>(seed);
    expect(randomizeState(state, generated).ok, "Contextual modulation link generation succeeds");
    const auto context = computeRandomContext(state);
    bool useful = context.modRoutes.size() == state.mod.routes.size();
    for (bool route : context.modRoutes) useful = useful && route;
    expect(useful, "All generated modulation routes remain useful in the final patch");
    for (const auto& r : state.mod.routes) {
      if (r.source < ModSource::Macro1 || r.source > ModSource::Macro4) continue;
      const auto macro = static_cast<ParamId>(idx(ParamId::Macro1) + static_cast<int>(r.source) - static_cast<int>(ModSource::Macro1));
      bool driven = state.params[macro] != 0;
      for (const auto& input : state.mod.routes) if (input.dest == macro && input.enabled && input.depth != 0) driven = true;
      expect(driven && context.sources[static_cast<size_t>(r.source)], "Generated link cannot use an undriven zero macro");
    }
  }
  generated.linkNetworks = {true, false, false}; generated.linkCount = 4;
  for (int seed = 0; seed < 25; ++seed) {
    auto state = base; state.seed += static_cast<std::uint64_t>(seed);
    expect(randomizeState(state, generated).ok, "FM link generation succeeds");
    auto context = computeRandomContext(state);
    bool useful = !state.routes.empty();
    for (const auto& r : state.routes) useful = context.active(routeSlotInfo(routeSlot(r.src, r.dst)).depthParam) && useful;
    expect(useful, "Each generated FM link can affect the final patch");
    const auto count = state.routes.size();
    auto rewire = generated; rewire.linkMode = RandomLinkMode::Rewire;
    expect(randomizeState(state, rewire).ok && state.routes.size() == count, "FM Rewire preserves the connection count");
    context = computeRandomContext(state);
    useful = true;
    for (const auto& r : state.routes) useful = context.active(routeSlotInfo(routeSlot(r.src, r.dst)).depthParam) && useful;
    expect(useful, "Rewired FM links remain useful in the final patch");
  }
  return ok;
}
} // namespace

void test_random_context() {
  tk::result("ST-RND-06", dependencies(), "Dependances contextuelles : contenu WT, branches DSP, modulation directe/indirecte, operateurs FM et ports CROSS");
  tk::result("ST-RND-07", operations(), "Randomize : inactifs au defaut ; Mutate/Evolve : preserves ; opt-out, seed, verrous/familles/delais, liens utiles");
}

// Contextual Randomize resets eligible dormant values; gradual operations keep their memory.
#include <array>
#include <string>

#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/RandomContext.h"
#include "core/WtAssets.h"
#include "dsp/Filters.h"

using namespace sbd;
namespace {
constexpr std::array<ParamId, 5> delays{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay,
                                       ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
ParamId filterParam(FltOff off) { return static_cast<ParamId>(idx(ParamId::FltWtType) + static_cast<int>(off)); }
float def(ParamId id) { return paramSpec(id).defaultValue; }
bool expect(bool condition, const char* message) {
  if (!condition) tk::info("Random reset: %s", message);
  return TK_CHECK(condition);
}
PluginState fixture() {
  auto state = defaultState();
  state.routes.clear(); state.nextRouteId = 1; state.mod = {};
  state.seed = 0x7B05293ULL; state.streamCounters = {7, 11, 13};
  state.params[ParamId::WtX] = .37f; state.params[ParamId::WtY] = .63f;
  state.params[filterParam(FltOff::Cutoff)] = 800;
  state.params[ParamId::Lfo4Rate] = 8.25f;
  state.params[ParamId::EnvAux1Attack] = .72f;
  for (size_t i = 0; i < delays.size(); ++i) state.params[delays[i]] = .25f + .25f * static_cast<float>(i);
  return state;
}
RandomOptions family(RandomFamily f) {
  RandomOptions o; o.families.fill(false); o.families[static_cast<size_t>(f)] = true;
  return o;
}
bool delay(ParamId id) {
  for (auto p : delays) if (p == id) return true;
  return false;
}
bool ordinaryEligible(ParamId id, const RandomOptions& o) {
  if (!paramSpec(id).randomizable || o.locks.count(id) || (!o.includeEnvelopeDelays && delay(id))) return false;
  for (int slot = 0; slot < kMaxRoutes; ++slot) if (routeSlotInfo(slot).depthParam == id) return false;
  for (int f = 0; f < static_cast<int>(RandomFamily::Count); ++f)
    if (o.families[static_cast<size_t>(f)] && paramInFamily(id, static_cast<RandomFamily>(f))) return true;
  return false;
}

bool defaultsAndProtections() {
  bool ok = true;
  auto check = [&](bool condition, const char* label) { ok = expect(condition, label) && ok; };
  auto base = fixture();
  auto wt = family(RandomFamily::Wavetable);
  auto after = base;
  const auto reset = randomizeState(after, wt);
  check(reset.ok && after.params[ParamId::WtX] == def(ParamId::WtX) && after.params[ParamId::WtY] == def(ParamId::WtY),
        "Saw's dormant axes return to their registered defaults");
  check(reset.resetInactive >= 2 && reset.skippedInactive >= reset.resetInactive,
        "Reset report counts stored values actually changed, not random proposals");
  wt.locks.insert(ParamId::WtX);
  after = base;
  check(randomizeState(after, wt).ok && after.params[ParamId::WtX] == base.params[ParamId::WtX] &&
        after.params[ParamId::WtY] == def(ParamId::WtY), "An inactive locked parameter is preserved while its unlocked neighbour resets");
  check(after.params[ParamId::Lfo4Rate] == base.params[ParamId::Lfo4Rate] &&
        after.params[filterParam(FltOff::Cutoff)] == base.params[filterParam(FltOff::Cutoff)],
        "Excluded families keep their dormant non-default values");

  auto isolated = family(RandomFamily::Modulation);
  after = base;
  check(randomizeState(after, isolated).ok && after.params[ParamId::Lfo4Rate] == def(ParamId::Lfo4Rate),
        "An unconnected LFO resets its eligible settings");
  isolated = family(RandomFamily::Envelopes);
  after = base;
  check(randomizeState(after, isolated).ok && after.params[ParamId::EnvAux1Attack] == def(ParamId::EnvAux1Attack),
        "An unused auxiliary envelope resets its eligible shape");
  for (auto id : delays) check(after.params[id] == base.params[id], "Protected envelope delays are preserved even when their source is unused");
  isolated.includeEnvelopeDelays = true;
  isolated.locks.insert(ParamId::EnvAux1Delay);
  after = base;
  check(randomizeState(after, isolated).ok && after.params[ParamId::EnvAux2Delay] == def(ParamId::EnvAux2Delay) &&
        after.params[ParamId::EnvAux1Delay] == base.params[ParamId::EnvAux1Delay],
        "Delay opt-in permits inactive delay reset, but a delay lock remains authoritative");

  // Isolate exactly one eligible dormant parameter and check accounting against stored input.
  auto onlyCutoff = family(RandomFamily::Filters);
  for (int i = 0; i < kNumParams; ++i)
    if (static_cast<ParamId>(i) != filterParam(FltOff::Cutoff)) onlyCutoff.locks.insert(static_cast<ParamId>(i));
  after = base;
  const auto one = randomizeState(after, onlyCutoff);
  check(one.ok && one.changed == 1 && one.resetInactive == 1 && after.params[filterParam(FltOff::Cutoff)] == def(filterParam(FltOff::Cutoff)),
        "One stored inactive value reset produces exactly one change and one reset");
  const auto same = randomizeState(after, onlyCutoff);
  check(same.ok && same.changed == 0 && same.resetInactive == 0,
        "An already-default inactive value is not reported as reset again");

  // Two real successive clicks, without manually disabling the filter between them.
  auto filters = family(RandomFamily::Filters); filters.profile = RandomProfile::Custom;
  filters.locks.insert(ParamId::FltFmType); filters.locks.insert(ParamId::FltGlType);
  bool found = false;
  for (int seed = 0; seed < 256 && !found; ++seed) {
    auto initial = base; initial.seed += static_cast<std::uint64_t>(seed);
    initial.params[ParamId::FltWtType] = 1;
    auto first = initial;
    if (!randomizeState(first, filters).ok || first.params[ParamId::FltWtType] == 0 ||
        first.params[filterParam(FltOff::Cutoff)] == def(filterParam(FltOff::Cutoff))) continue;
    auto second = first;
    const auto secondResult = randomizeState(second, filters);
    if (!secondResult.ok || second.params[ParamId::FltWtType] != 0) continue;
    found = true;
    check(second.params[filterParam(FltOff::Cutoff)] == def(filterParam(FltOff::Cutoff)) && secondResult.resetInactive > 0,
          "Second Randomize disables the filter and resets its previously randomized cutoff");
    auto enabled = second; enabled.params[ParamId::FltWtType] = 1;
    check(computeRandomContext(enabled).active(filterParam(FltOff::Cutoff)) &&
          enabled.params[filterParam(FltOff::Cutoff)] == def(filterParam(FltOff::Cutoff)),
          "Manual reactivation finds the default cutoff, not the first draw's dormant value");
    UndoStack undo; undo.push(initial, first, "first"); undo.push(first, second, "second");
    const auto* previous = undo.undo();
    check(previous && *previous == first, "Undo restores the first click's complete patch and random counters");
    const auto* repeated = undo.redo();
    check(repeated && *repeated == second, "Redo restores exactly the second click and its defaults");
  }
  check(found, "Deterministic seed search exercised a real ON-to-OFF transition on consecutive clicks");
  return ok;
}

bool cleanupAudibilityExceptions() {
  bool ok = true;
  auto check = [&](bool condition, const char* label) { ok = expect(condition, label) && ok; };
  // These modes affect the engine even when the previous variation mask was conservative.
  // Compare with an unfiltered draw, locking every other parameter so cleanup is the only difference.
  const auto keepUsefulChoice = [&](const PluginState& base, ParamId id, RandomFamily group, float value, const char* label) {
    auto options = family(group); options.profile = RandomProfile::Custom;
    for (int i = 0; i < kNumParams; ++i) if (static_cast<ParamId>(i) != id) options.locks.insert(static_cast<ParamId>(i));
    bool found = false;
    for (int seed = 0; seed < 64 && !found; ++seed) {
      auto before = base; before.seed += static_cast<std::uint64_t>(seed);
      auto rawOptions = options; rawOptions.contextual = false;
      auto raw = before;
      if (!randomizeState(raw, rawOptions).ok || raw.params[id] != value) continue;
      found = true;
      auto cleaned = before;
      const auto result = randomizeState(cleaned, options);
      check(result.ok && cleaned.params == raw.params && result.resetInactive == 0 &&
            computeRandomContext(cleaned, RandomContextPurpose::ResetInactive).active(id), label);
    }
    check(found, "Seed search exercised the useful non-default mode");
  };
  auto cross = fixture();
  for (auto id : {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level}) cross.params[id] = 0;
  cross.params[ParamId::CrossAudioMode] = 1; cross.params[ParamId::CrossAudioAmount] = 1;
  const auto crossReset = computeRandomContext(cross, RandomContextPurpose::ResetInactive);
  check(crossReset.active(ParamId::CrossAudioMode) && crossReset.active(ParamId::CrossAudioAmount),
        "Crossfade mode and amount remain relevant when they mask the only signal-producing branch");
  keepUsefulChoice(cross, ParamId::CrossAudioMode, RandomFamily::Cross, 1,
                   "Cleanup does not change a deliberate silent crossfade into audible Mix");

  auto position = fixture(); position.params[ParamId::FltWtType] = 1;
  position.params[filterParam(FltOff::Mix)] = 0; position.params[filterParam(FltOff::Out)] = 6;
  position.params[ParamId::DstWt1Type] = 2;
  keepUsefulChoice(position, filterParam(FltOff::Pos), RandomFamily::Filters, 1,
                   "Dry filter output gain keeps its pre/post-distortion position during cleanup");

  auto morph = fixture(); morph.bank = "factory:basic";
  keepUsefulChoice(morph, ParamId::WtYMorph, RandomFamily::Wavetable, 2,
                   "Spectral Y morph remains effective on a single-row bank through the shared spectral reader");
  const auto basic = FactoryBanks::get("factory:basic");
  morph.bankRaw = basic->raw(); morph.bankNx = 1; morph.bankNy = 4; morph.bankName = "Vertical context test";
  morph.bank = userBankId(morph.bankNx, morph.bankNy, morph.bankRaw);
  keepUsefulChoice(morph, ParamId::WtXMorph, RandomFamily::Wavetable, 2,
                   "Spectral X morph remains effective on a single-column bank through the shared spectral reader");
  return ok;
}

bool stabilityAndNeutrality() {
  bool ok = true;
  auto check = [&](bool condition, const char* label) { ok = expect(condition, label) && ok; };
  auto base = fixture();
  RandomOptions o;
  o.locks.insert(ParamId::WtFine);
  for (int seed = 0; seed < 16; ++seed) {
    auto before = base; before.seed += static_cast<std::uint64_t>(seed);
    before.bank = seed % 2 ? "factory:saw" : "factory:metal";
    auto a = before, b = before;
    const auto ra = randomizeState(a, o), rb = randomizeState(b, o);
    check(ra.ok && rb.ok && a == b && ra.resetInactive == rb.resetInactive, "Cleanup is deterministic with a finite dependency pass");
    const auto context = computeRandomContext(a, RandomContextPurpose::ResetInactive);
    bool defaults = true, protectedValues = true;
    int expectedResets = 0;
    for (int i = 0; i < kNumParams; ++i) {
      const auto id = static_cast<ParamId>(i);
      if (!ordinaryEligible(id, o)) { protectedValues = protectedValues && a.params[id] == before.params[id]; continue; }
      if (context.active(id)) continue;
      defaults = defaults && a.params[id] == def(id);
      expectedResets += before.params[id] != a.params[id];
    }
    check(defaults && ra.resetInactive == expectedResets, "Final dormant eligible values equal their defaults and reset accounting matches stored changes");
    check(protectedValues, "Every ineligible parameter survives the cleanup exactly");
    check(a.routes == before.routes && a.nextRouteId == before.nextRouteId && a.mod == before.mod,
          "Cleanup does not authorize or modify connections");
    std::string error;
    check(validateState(a, error), "Cleaned patch remains valid");
  }

  auto zero = o; zero.intensity = 0;
  auto a = base;
  const auto neutral = randomizeState(a, zero);
  check(neutral.ok && neutral.changed == 0 && neutral.resetInactive == 0 && a == base,
        "Intensity zero performs neither cleanup nor RNG draws");
  auto invalid = base; invalid.bank = "../invalid";
  const auto invalidBefore = invalid;
  check(!randomizeState(invalid, o).ok && invalid == invalidBefore, "Invalid input is rejected without partial cleanup");
  auto legacy = family(RandomFamily::Wavetable); legacy.contextual = false;
  a = base;
  const auto unrestricted = randomizeState(a, legacy);
  check(unrestricted.ok && unrestricted.resetInactive == 0 && a.params[ParamId::WtX] != def(ParamId::WtX),
        "Context OFF retains unrestricted randomization without default cleanup");

  auto wt = family(RandomFamily::Wavetable);
  a = base;
  const auto mutation = mutateState(a, wt);
  check(mutation.ok && mutation.resetInactive == 0 && a.params[ParamId::WtX] == base.params[ParamId::WtX] &&
        a.params[ParamId::WtY] == base.params[ParamId::WtY], "Mutate keeps dormant memory and does not report resets");
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    Evolver e; e.start(base, o, mode, .5f);
    for (int i = 0; i < 16; ++i) e.step(1.0 / 30.0);
    a = base;
    check(e.commit(a) && a.params[ParamId::WtX] == base.params[ParamId::WtX] &&
          a.params[ParamId::WtY] == base.params[ParamId::WtY] && a.params[ParamId::Lfo4Rate] == base.params[ParamId::Lfo4Rate] &&
          a.params[ParamId::EnvAux1Attack] == base.params[ParamId::EnvAux1Attack], "Evolve Commit preserves every tested dormant setting");
  }
  return ok;
}
} // namespace

void test_random_reset() {
  tk::result("ST-RND-10", defaultsAndProtections(), "Randomize: inactive defaults, two successive clicks, reactivation, locks/families/delays and Undo/Redo");
  const bool stability = stabilityAndNeutrality();
  const bool audibility = cleanupAudibilityExceptions();
  tk::result("ST-RND-11", stability && audibility, "Randomize cleanup: final context, accounting, determinism and validity; zero/context-OFF/Mutate/Evolve neutral");
}

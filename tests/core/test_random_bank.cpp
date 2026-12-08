// Random factory-bank opt-in: deterministic selection, contextual scan axes and state transactions.
#include <algorithm>
#include <array>
#include <set>
#include <string>

#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/RandomContext.h"
#include "core/WtAssets.h"

using namespace sbd;
namespace {
constexpr std::array<ParamId, 5> delays{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay,
                                       ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
bool expect(bool condition, const char* message) {
  if (!condition) tk::info("Random bank: %s", message);
  return TK_CHECK(condition);
}
PluginState fixture() {
  auto state = defaultState();
  state.bank = "factory:metal";
  state.seed = 0x47A31B03ULL;
  state.streamCounters = {17, 29, 41};
  state.params[ParamId::WtX] = .37f;
  state.params[ParamId::WtY] = .63f;
  for (size_t i = 0; i < delays.size(); ++i) state.params[delays[i]] = .25f + .25f * static_cast<float>(i);
  ModRoute route; route.source = ModSource::Lfo1; route.dest = ParamId::WtX; route.depth = .25f;
  modAdd(state.mod, route);
  return state;
}
RandomOptions wtOptions() {
  RandomOptions opt;
  opt.families.fill(false);
  opt.families[static_cast<size_t>(RandomFamily::Wavetable)] = true;
  opt.locks.insert(ParamId::WtFine);
  return opt;
}
bool canonicalFactory(const PluginState& s) {
  return s.bankRaw.empty() && s.bankName.empty() && s.bankNx == 0 && s.bankNy == 0;
}
bool sameBank(const PluginState& a, const PluginState& b) {
  return a.bank == b.bank && a.bankRaw == b.bankRaw && a.bankName == b.bankName && a.bankNx == b.bankNx && a.bankNy == b.bankNy;
}

bool selectionAndScope() {
  bool ok = true;
  auto check = [&](bool condition, const char* message) { ok = expect(condition, message) && ok; };
  const auto base = fixture();
  auto off = wtOptions();
  check(!off.includeWavetable, "Factory-bank selection is opt-in");
  auto explicitOff = off; explicitOff.includeWavetable = false;
  auto a = base, b = base;
  const auto ra = randomizeState(a, off), rb = randomizeState(b, explicitOff);
  check(ra.ok && rb.ok && a == b && ra.changed == rb.changed && ra.skippedInactive == rb.skippedInactive && sameBank(a, base),
        "Default and explicit OFF preserve the exact state, RNG sequence and current bank");

  auto on = off; on.includeWavetable = true;
  const auto& ids = FactoryBanks::ids();
  check(ids.size() == 30, "Thirty factory choices are available");
  std::set<std::string> selected;
  bool selectedSaw = false, selectedOneRow = false, selectedGrid = false;
  int draws = 0;
  for (int seed = 0; seed < 512 && (selected.size() < ids.size() || !selectedSaw || !selectedOneRow || !selectedGrid); ++seed) {
    auto before = base;
    before.seed += static_cast<std::uint64_t>(seed);
    before.bank = seed % 2 ? "factory:saw" : "factory:basic";
    a = before; b = before;
    const auto first = randomizeState(a, on), second = randomizeState(b, on);
    check(first.ok && second.ok && a == b, "Opt-in selection and parameter randomization are deterministic");
    check(a.bank != before.bank && std::find(ids.begin(), ids.end(), a.bank) != ids.end(), "Choose another factory bank, never the current bank");
    check(canonicalFactory(a), "Factory states have no stale embedded-bank fields");
    check(a.routes == before.routes && a.nextRouteId == before.nextRouteId && a.mod == before.mod,
          "Bank selection does not authorize topology or modulation-link changes");
    check(a.params[ParamId::WtFine] == before.params[ParamId::WtFine], "A locked wavetable parameter remains exact");
    bool outsideFamily = true;
    for (int i = 0; i < kNumParams; ++i) {
      const auto id = static_cast<ParamId>(i);
      if (!paramInFamily(id, RandomFamily::Wavetable)) outsideFamily = outsideFamily && a.params[id] == before.params[id];
    }
    check(outsideFamily, "Unselected families, envelope delays and link depths remain exact");
    check(a.streamCounters[0] > before.streamCounters[0] && a.streamCounters[1] == before.streamCounters[1] &&
          a.streamCounters[2] == before.streamCounters[2], "Only the Randomize stream advances");
    int nx = 0, ny = 0;
    check(FactoryBanks::dimensions(a.bank, nx, ny), "Selected bank dimensions are known");
    if (nx == 1 && ny == 1) {
      selectedSaw = true;
      check(a.params[ParamId::WtX] == paramSpec(ParamId::WtX).defaultValue && a.params[ParamId::WtY] == paramSpec(ParamId::WtY).defaultValue,
            "Context uses the NEW single-wave bank and resets both dormant axes");
    } else if (ny == 1) {
      selectedOneRow = true;
      check(a.params[ParamId::WtX] != before.params[ParamId::WtX] && a.params[ParamId::WtY] == paramSpec(ParamId::WtY).defaultValue,
            "Context uses the NEW one-row bank: X varies, Y returns to default");
    } else {
      selectedGrid = true;
      check(a.params[ParamId::WtX] != before.params[ParamId::WtX] && a.params[ParamId::WtY] != before.params[ParamId::WtY],
            "Context uses the NEW two-dimensional bank, including transitions away from Saw");
    }
    selected.insert(a.bank);
    ++draws;
  }
  check(selected.size() == ids.size() && selectedSaw && selectedOneRow && selectedGrid, "Seed sweep reaches all thirty banks and all dimensional cases");
  tk::info("Random bank coverage: %zu factory banks in %d deterministic seed cases", selected.size(), draws);

  // Isolate the asset change from parameter changes, including its report count.
  auto bankOnly = on;
  for (int i = 0; i < kNumParams; ++i) bankOnly.locks.insert(static_cast<ParamId>(i));
  for (bool contextual : {false, true}) {
    bankOnly.contextual = contextual;
    a = base;
    const auto changed = randomizeState(a, bankOnly);
    check(changed.ok && changed.changed == 1 && a.bank != base.bank && a.params == base.params,
          "Changing only the bank reports exactly one change with context ON or OFF");
  }

  // A disabled WT family must not consume even one extra random draw.
  auto excludedOn = on, excludedOff = off;
  excludedOn.families[0] = excludedOff.families[0] = false;
  excludedOn.families[static_cast<size_t>(RandomFamily::Fm)] = excludedOff.families[static_cast<size_t>(RandomFamily::Fm)] = true;
  a = base; b = base;
  check(randomizeState(a, excludedOn).ok && randomizeState(b, excludedOff).ok && a == b && sameBank(a, base),
        "Excluded WT family makes the option neutral for state and RNG");
  return ok;
}

bool transactionsAndOtherOperations() {
  bool ok = true;
  auto check = [&](bool condition, const char* message) { ok = expect(condition, message) && ok; };
  auto base = fixture();
  // An embedded, unregistered asset exercises the self-contained preset path as well as Undo.
  base.bankNx = 2; base.bankNy = 1; base.bankName = "Random bank import fixture";
  const auto sine = WtGenerator::sine(), triangle = WtGenerator::triangle();
  base.bankRaw.insert(base.bankRaw.end(), sine.begin(), sine.end());
  base.bankRaw.insert(base.bankRaw.end(), triangle.begin(), triangle.end());
  base.bank = userBankId(base.bankNx, base.bankNy, base.bankRaw);
  std::string error;
  check(validateState(base, error), "Embedded input bank is valid");
  auto on = wtOptions(); on.includeWavetable = true;
  auto off = on; off.includeWavetable = false;
  auto changed = base;
  check(randomizeState(changed, on).ok && changed.bank != base.bank && canonicalFactory(changed),
        "Imported bank becomes a canonical factory state in the transaction");
  check(validateState(changed, error), "New factory state validates");
  PluginState decoded;
  check(decodeState(encodeState(changed, "ST-RND-09", StateScope::Preset), decoded, error) && decoded == changed && !decoded.hasInstance,
        "Preset codec round-trip retains the chosen bank and counters");
  check(decodeState(encodeState(base, "ST-RND-09", StateScope::Preset), decoded, error) && decoded == base,
        "The original embedded bank remains self-contained");
  UndoStack history; history.push(base, changed, "Randomize with factory bank");
  const auto* previous = history.undo();
  check(history.size() == 1 && previous && *previous == base, "Single Undo restores imported audio, metadata, parameters and RNG");
  const auto* next = history.redo();
  check(next && *next == changed, "Single Redo restores selected factory bank and RNG exactly");

  auto zero = on; zero.intensity = 0;
  auto a = base;
  const auto noChange = randomizeState(a, zero);
  check(noChange.ok && noChange.changed == 0 && a == base, "Zero intensity preserves the complete imported state and counters");
  auto invalid = base; invalid.bank = "../invalid-bank";
  const auto invalidBefore = invalid;
  const auto rejected = randomizeState(invalid, on);
  check(!rejected.ok && invalid == invalidBefore, "Bank opt-in cannot repair or partially mutate invalid input");

  // Mutate and Evolve ignore the bank option completely, including RNG consumption.
  a = base; auto b = base;
  const auto ma = mutateState(a, on), mb = mutateState(b, off);
  check(ma.ok && mb.ok && a == b && ma.changed == mb.changed && ma.skippedInactive == mb.skippedInactive && sameBank(a, base),
        "Mutate ON versus OFF produces exactly the same state and counters without changing the bank");
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    Evolver ea, eb;
    ea.start(base, on, mode, .5f); eb.start(base, off, mode, .5f);
    for (int step = 0; step < 12; ++step) { ea.step(1.0 / 30.0); eb.step(1.0 / 30.0); }
    check(ea.offsets() == eb.offsets() && ea.counter() == eb.counter(), "Evolve ON versus OFF has identical offsets and RNG counters");
    a = base; b = base;
    check(ea.commit(a) && eb.commit(b) && a == b && sameBank(a, base), "Evolve Commit preserves the imported bank and has no option-specific state change");
  }
  return ok;
}
} // namespace

void test_random_bank() {
  const bool selection = selectionAndScope();
  tk::result("ST-RND-08", selection, "Factory bank Randomize opt-in: 30 alternatives, deterministic RNG, fresh contextual X/Y, locks/families/links preserved, bank counted");
  const bool transactions = transactionsAndOtherOperations();
  tk::result("ST-RND-09", transactions, "Factory bank transaction: embedded assets, codec, Undo/Redo, zero/invalid atomicity, Mutate/Evolve exact neutrality");
}

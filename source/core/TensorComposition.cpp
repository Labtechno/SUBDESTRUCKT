#include "TensorComposition.h"

#include "../tensor/CompositionDispatch.h"

#include <cstring>
#include <utility>

namespace sbd {
namespace {
using tensor::CompositionScope;
using tensor::Pattern;

bool validArticulation(const tensor::GateArticulation& a) {
  return a.level >= 1 && a.level <= 127 && a.lengthPercent >= 1 && a.lengthPercent <= 99 && a.probability <= 100;
}

bool sameArticulation(const tensor::GateArticulation& a, const tensor::GateArticulation& b) {
  return a.level == b.level && a.lengthPercent == b.lengthPercent && a.tie == b.tie && a.probability == b.probability;
}

TensorMemory canonical(const Pattern& pattern) {
  char b[tensor::encodedSize + 1], c[tensor::extraCurvesSize + 1];
  tensor::encodePattern(pattern, b);
  tensor::encodeExtraCurves(pattern, c);
  return {b, c};
}

// Comparer les contenus décodés dans le même format, jamais le B5 produit à un B1 brut.
// Une édition limitée à C/D doit notamment préserver une chaîne B absente ou historique.
TensorStatus storePattern(TensorMemory& memory, const Pattern& before, const Pattern& after, bool rewriteB5) {
  if (after.length < 1 || after.length > tensor::stepCount) return TensorStatus::Invalid;
  for (const auto& gate : after.articulation)
    if (!validArticulation(gate)) return TensorStatus::Invalid;
  const auto original = canonical(before);
  auto candidate = canonical(after);
  const bool writeB = rewriteB5 || candidate.pattern != original.pattern;
  const bool writeCD = candidate.curvesCD != original.curvesCD;
  if (!writeB && !writeCD) return TensorStatus::NoChange;
  Pattern check;
  if (!candidate.decode(check)) return TensorStatus::Invalid;
  // Tous les contrôles et toutes les allocations précèdent le premier échange.
  if (writeB) memory.pattern.swap(candidate.pattern);
  if (writeCD) memory.curvesCD.swap(candidate.curvesCD);
  return TensorStatus::Changed;
}

constexpr std::size_t header = 6, trailer = 4;
static_assert(header + tensor::encodedSize + tensor::extraCurvesSize + trailer == 1556);

void put16(std::uint8_t* dest, std::size_t value) {
  dest[0] = static_cast<std::uint8_t>(value >> 8);
  dest[1] = static_cast<std::uint8_t>(value);
}

std::size_t read16(const std::uint8_t* data) {
  return (std::size_t{data[0]} << 8) | data[1];
}

std::uint32_t checksum(const std::uint8_t* data, std::size_t n) {
  std::uint32_t hash = 2166136261u;
  for (std::size_t i = 0; i < n; ++i) hash = (hash ^ data[i]) * 16777619u;
  return hash;
}
}  // namespace

bool tensorChangesWithinScope(const Pattern& before, const Pattern& after, int scope, bool historical) {
  if (before.length < 1 || before.length > tensor::stepCount || after.length != before.length) return false;
  const int count = historical ? static_cast<int>(tensor::RandomScope::Count) : static_cast<int>(CompositionScope::Count);
  if (scope < 0 || scope >= count) return false;
  const auto allows = [scope](int field) { return scope == 0 || scope == field; };
  for (int step = 0; step < tensor::stepCount; ++step) {
    const bool masked = step >= before.length;
    const int delta = before.steps[step] ^ after.steps[step];
    if ((masked || !allows(1)) && (delta & 127)) return false;
    if ((masked || !allows(2)) && ((delta & 128) || !sameArticulation(before.articulation[step], after.articulation[step])))
      return false;
  }
  for (int c = 0; c < tensor::curveCount; ++c) {
    const auto& a = before.curves[c];
    const auto& b = after.curves[c];
    if (a.linear != b.linear) return false;
    const bool selected = allows(3 + c) && (!historical || c < tensor::legacyCurveCount);
    for (int i = selected ? before.length : 0; i < tensor::stepCount; ++i)
      if (a.original[i] != b.original[i]) return false;
  }
  return true;
}

TensorCompositionOptions tensorCompositionOptions(const TensorState& state) {
  return {state.randomV3Config, state.randomScope, state.alterScope, state.alterMode, state.alterAmount,
          state.curveCharacter};
}

TensorResult editTensorComposition(TensorState& state, const TensorCompositionOptions& options) {
  auto next = state;
  next.randomV3Config = options.randomV3Config;
  next.randomScope = options.randomScope;
  next.alterScope = options.alterScope;
  next.alterMode = options.alterMode;
  next.alterAmount = options.alterAmount;
  next.curveCharacter = options.curveCharacter;
  if (state == next) return {TensorStatus::NoChange};
  std::string error;
  if (!validateTensorState(next, error)) return {};
  state = std::move(next);
  return {TensorStatus::Changed};
}

TensorResult editTensorMemory(TensorState& state, int index, const Pattern& pattern) {
  if (!validTensorMemory(index)) return {};
  auto& memory = state.memories[static_cast<std::size_t>(index)];
  Pattern before;
  if (!memory.decode(before)) return {};
  return {storePattern(memory, before, pattern, false)};
}

TensorResult composeTensor(TensorState& state, int index, std::uint32_t seed, TensorAction action) {
  if (!validTensorMemory(index) || (action != TensorAction::Random && action != TensorAction::Alter)) return {};
  const bool random = action == TensorAction::Random;
  const auto& rv = state.randomGenerationVersion;
  const auto& av = state.alterGenerationVersion;
  const auto generator = tensor::randomEngine(rv.data(), rv.size());
  const auto modifier = tensor::alterEngine(av.data(), av.size());
  const int count = random ? tensor::randomEngineScopes(generator) : tensor::alterEngineScopes(modifier);
  if (!count) return {TensorStatus::Unsupported};
  const int selected = random ? state.randomScope : state.alterScope;
  if (selected < 0 || selected >= count) return {TensorStatus::OutOfScope};
  const auto scope = static_cast<CompositionScope>(selected);
  const bool historical = count == static_cast<int>(tensor::RandomScope::Count);
  const bool needsCD = !historical && (tensor::scopeTouchesCurve(scope, 2) || tensor::scopeTouchesCurve(scope, 3));
  auto& memory = state.memories[static_cast<std::size_t>(index)];
  Pattern before, candidate;
  tensor::CompositionState current{}, next{};
  tensor::RandomV3Config config;
  if (!tensor::decodePattern(memory.pattern.data(), memory.pattern.size(), before) ||
      (needsCD && !tensor::decodeExtraCurves(memory.curvesCD.data(), memory.curvesCD.size(), before)) ||
      state.compositionState.size() != tensor::compositionStateSize ||
      !tensor::decodeComposition(state.compositionState.data(), tensor::compositionStateSize, current) ||
      current.version != tensor::compositionVersionV1 ||
      !tensor::decodeRandomV3Config(state.randomV3Config.data(), state.randomV3Config.size(), config) ||
      state.curveCharacter < 0 || state.curveCharacter > 1)
    return {};
  const auto character = static_cast<tensor::CurveCharacter>(state.curveCharacter);
  std::uint64_t derived = 0;
  if (random) {
    tensor::CompositionOperation op{};
    const auto ready = tensor::prepareComposition(seed, current, op);
    if (ready == tensor::CompositionResult::Exhausted) return {TensorStatus::Exhausted};
    if (ready != tensor::CompositionResult::Ready) return {};
    derived = op.derived;
    if (!tensor::composeRandom(generator, before, derived, config, scope, character, candidate))
      return {TensorStatus::NoNote, derived};
    next = op.next;
  } else {
    if (state.alterMode < 0 || state.alterMode > 1 || state.alterAmount < 0 || state.alterAmount > 100) return {};
    const auto result = tensor::composeAlter(modifier, before, memory.pattern.size(), seed, current, config, scope,
                                            static_cast<tensor::AlterMode>(state.alterMode), character,
                                            static_cast<unsigned>(state.alterAmount), candidate, next);
    if (result == tensor::AlterResult::NoChange) return {TensorStatus::NoChange};
    if (result == tensor::AlterResult::Exhausted) return {TensorStatus::Exhausted};
    if (result != tensor::AlterResult::Changed) return {};
  }
  if (!tensorChangesWithinScope(before, candidate, selected, historical)) return {TensorStatus::OutOfScope};
  char encoded[tensor::compositionStateSize + 1];
  tensor::encodeComposition(next, encoded);
  tensor::CompositionState check{};
  if (!tensor::decodeComposition(encoded, tensor::compositionStateSize, check) ||
      check.version != current.version || check.counter != next.counter || check.counter != current.counter + 1)
    return {};
  std::string counter(encoded);
  // V5 écrit toujours B5 et le compteur après génération, même pour un tirage identique.
  const auto status = storePattern(memory, before, candidate, historical);
  if (status == TensorStatus::Changed) state.compositionState.swap(counter);
  return {status, derived};
}

TensorResult copyTensorMemory(const TensorState& state, int index, TensorClipboard& clipboard) {
  if (!validTensorMemory(index)) return {};
  const auto& memory = state.memories[static_cast<std::size_t>(index)];
  Pattern check;
  if (!memory.decode(check)) return {};
  const auto b = memory.pattern.size(), c = memory.curvesCD.size();
  TensorClipboard snapshot;
  auto* p = snapshot.bytes.data();
  p[0] = 1;
  p[1] = static_cast<std::uint8_t>(index);
  put16(p + 2, b);
  put16(p + 4, c);
  std::memcpy(p + header, memory.pattern.data(), b);
  std::memcpy(p + header + b, memory.curvesCD.data(), c);
  const auto end = header + b + c;
  const auto hash = checksum(p, end);
  put16(p + end, hash >> 16);
  put16(p + end + 2, hash & 65535u);
  snapshot.size = end + trailer;
  clipboard = snapshot;
  return {TensorStatus::Copied};
}

TensorResult pasteTensorMemory(TensorState& state, int index, const TensorClipboard& clipboard) {
  if (!validTensorMemory(index)) return {};
  if (clipboard.size == 0) return {TensorStatus::Empty};
  if (clipboard.size < header + trailer || clipboard.size > clipboard.bytes.size()) return {};
  const auto* p = clipboard.bytes.data();
  const auto b = read16(p + 2), c = read16(p + 4);
  const auto end = header + b + c;
  if (p[0] != 1 || !validTensorMemory(p[1]) || b > tensor::encodedSize || c > tensor::extraCurvesSize ||
      end + trailer != clipboard.size)
    return {};
  const auto hash = (static_cast<std::uint32_t>(read16(p + end)) << 16) | read16(p + end + 2);
  if (checksum(p, end) != hash) return {};
  const auto* data = reinterpret_cast<const char*>(p + header);
  TensorMemory incoming{std::string(data, b), std::string(data + b, c)};
  auto& memory = state.memories[static_cast<std::size_t>(index)];
  Pattern check;
  if (!incoming.decode(check) || !memory.decode(check)) return {};
  if (p[1] == index) return {TensorStatus::SameSource};
  if (incoming == memory) return {TensorStatus::NoChange};
  if (incoming.pattern != memory.pattern) memory.pattern.swap(incoming.pattern);
  if (incoming.curvesCD != memory.curvesCD) memory.curvesCD.swap(incoming.curvesCD);
  return {TensorStatus::Changed};
}

}  // namespace sbd

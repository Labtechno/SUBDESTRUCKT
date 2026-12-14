#include "TensorState.h"

#include "../tensor/CompositionDispatch.h"

#include <tuple>
#include <type_traits>

namespace sbd {
static_assert(std::is_trivially_copyable_v<TensorImage>);

std::uint32_t tensorSeed(const ParamValues& p) noexcept {
  return tensorSeed(static_cast<std::uint16_t>(p.choice(ParamId::TensorMasterSeedHi)),
                    static_cast<std::uint16_t>(p.choice(ParamId::TensorMasterSeedLo)));
}

TensorSettings tensorSettings(const ParamValues& p) noexcept {
  using Id = ParamId;
  TensorSettings s;
  s.seed = tensorSeed(p);
  s.locked = !p.flag(Id::TensorSeedMode);
  s.policy = static_cast<tensor::MusicalPolicy>(p.choice(Id::TensorMusicalPolicy));
  s.pattern = p.choice(Id::TensorPattern);
  s.resyncBar = p.flag(Id::TensorResyncMode);
  s.timing.division = p.choice(Id::TensorTimingDivision);
  s.timing.swing = p.choice(Id::TensorTimingSwing);
  s.timing.swung[0] = p.flag(Id::TensorSwingPitch);
  s.mutation.enabled = p.flag(Id::TensorMutationEnabled);
  s.mutation.probability = p.choice(Id::TensorMutationProbability);
  s.mutation.range = p.choice(Id::TensorMutationRange);
  s.mutation.root = p.choice(Id::TensorMutationRoot);
  s.mutation.scale = static_cast<tensor::ScaleId>(p.choice(Id::TensorMutationScale));
  static_assert(idx(Id::TensorCurveDLevel) == idx(Id::TensorCurveAEnabled) + 6 * tensor::curveCount - 1);
  for (int c = 0; c < tensor::curveCount; ++c) {
    const auto at = [c](Id first) { return static_cast<Id>(idx(first) + 6 * c); };
    s.output[c] = p.flag(static_cast<Id>(idx(Id::TensorCurveAOutput) + c));
    s.timing.swung[1 + c] = p.flag(static_cast<Id>(idx(Id::TensorSwingA) + c));
    s.curves[c] = {p.flag(at(Id::TensorCurveAEnabled)), p.choice(at(Id::TensorCurveAProbability)),
                   p.choice(at(Id::TensorCurveADeviation)), p.choice(at(Id::TensorCurveASpeed)),
                   p.flag(at(Id::TensorCurveAPolarity)), p.choice(at(Id::TensorCurveALevel))};
  }
  return s;
}

bool TensorMemory::decode(tensor::Pattern& out) const {
  tensor::Pattern decoded;
  if (!tensor::decodePattern(pattern.data(), pattern.size(), decoded) ||
      !tensor::decodeExtraCurves(curvesCD.data(), curvesCD.size(), decoded))
    return false;
  out = decoded;
  return true;
}

bool TensorState::operator==(const TensorState& other) const {
  const auto fields = [](const TensorState& s) {
    return std::tie(s.memories, s.mutationDistribution, s.editMemory, s.editFollow, s.randomGenerationVersion,
                    s.alterGenerationVersion, s.compositionState, s.randomV3Config, s.randomScope, s.alterScope,
                    s.alterAmount, s.alterMode, s.curveCharacter);
  };
  return fields(*this) == fields(other);
}

int TensorState::editTarget(int playing) const noexcept {
  const int index = editFollow ? playing : editMemory;
  return validTensorMemory(index) ? index : -1;
}

bool TensorState::selectEditMemory(int index) noexcept {
  if (!validTensorMemory(index) || (!editFollow && editMemory == index)) return false;
  editMemory = index;
  editFollow = false;
  return true;
}

bool TensorState::setEditFollow(bool follow, int playing) noexcept {
  if (follow == editFollow || !validTensorMemory(playing)) return false;
  if (!follow) editMemory = playing;
  editFollow = follow;
  return true;
}

namespace {
// Le document peut garder un choix C/D lors du rappel d'une version historique.
// C'est la tentative de tirage dans cette portée qui sera refusée.
bool checkState(const TensorState& state, TensorImage* image, std::string& error) {
  const auto refuse = [&](const char* field) {
    error = std::string("TENSOR : champ invalide ") + field;
    return false;
  };
  if (state.mutationDistribution != "near") return refuse("mutation_distribution");
  if (!validTensorMemory(state.editMemory)) return refuse("edit_memory");
  const auto& rv = state.randomGenerationVersion;
  const auto& av = state.alterGenerationVersion;
  if (tensor::randomEngine(rv.data(), rv.size()) == tensor::RandomEngine::Unsupported)
    return refuse("random_generation_version");
  if (tensor::alterEngine(av.data(), av.size()) == tensor::AlterEngine::Unsupported)
    return refuse("alter_generation_version");
  tensor::CompositionState counter{};
  if (state.compositionState.size() != tensor::compositionStateSize ||
      !tensor::decodeComposition(state.compositionState.data(), tensor::compositionStateSize, counter) ||
      counter.version != tensor::compositionVersionV1)
    return refuse("composition_state");
  tensor::RandomV3Config config;
  if (!tensor::decodeRandomV3Config(state.randomV3Config.data(), state.randomV3Config.size(), config))
    return refuse("random_v3_config");
  constexpr int scopes = static_cast<int>(tensor::CompositionScope::Count);
  if (state.randomScope < 0 || state.randomScope >= scopes) return refuse("random_scope");
  if (state.alterScope < 0 || state.alterScope >= scopes) return refuse("alter_scope");
  if (state.alterAmount < 0 || state.alterAmount > 100) return refuse("alter_amount");
  if (state.alterMode < 0 || state.alterMode > 1) return refuse("alter_mode");
  if (state.curveCharacter < 0 || state.curveCharacter > 1) return refuse("curve_character");
  for (std::size_t i = 0; i < state.memories.size(); ++i) {
    tensor::Pattern pattern;
    if (!state.memories[i].decode(pattern)) {
      error = "TENSOR : memoire invalide " + std::to_string(i);
      return false;
    }
    if (image) {
      image->patterns[i] = pattern;
      for (int step = 0; step < pattern.length; ++step) image->notes |= (pattern.steps[step] & 128u) != 0;
    }
  }
  return true;
}
}  // namespace

bool validateTensorState(const TensorState& state, std::string& error) {
  return checkState(state, nullptr, error);
}

bool prepareTensorImage(const TensorState& state, std::uint64_t generation, TensorImage& out, std::string& error) {
  TensorImage candidate;
  if (!checkState(state, &candidate, error)) return false;
  candidate.generation = generation;
  out = candidate;
  return true;
}

}  // namespace sbd

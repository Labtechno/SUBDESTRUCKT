#pragma once
// Static, whole-note dependency analysis for creative operations, never on the audio thread.
// It identifies structural usefulness, not a psychoacoustic guarantee of a particular audible difference.
#include <array>
#include "StateCodec.h"
namespace sbd {
struct RandomContext {
  std::array<bool, kNumParams> parameters{};
  std::array<bool, kNumModSources> sources{};
  std::vector<bool> modRoutes; // effective nonzero routes reaching a useful destination, in state order
  bool active(ParamId id) const noexcept { return parameters[static_cast<size_t>(idx(id))]; }
};
enum class RandomContextPurpose { Variation, ResetInactive };
// ResetInactive also protects selectors that can mask/colour audio despite an
// otherwise inactive branch. Variation retains the existing Mutate/Evolve mask.
RandomContext computeRandomContext(const PluginState& state, RandomContextPurpose purpose = RandomContextPurpose::Variation);
// Hypothetical route: useful destination plus enabled source, including a currently silent modulator.
bool randomConnectionRelevant(const PluginState& state, int src, int dst);
} // namespace sbd

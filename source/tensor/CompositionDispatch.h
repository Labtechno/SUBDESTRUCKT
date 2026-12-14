#pragma once

#include "AlterPatternV3.h"

#include <cstddef>

namespace tensor {

// BETA-05 C-A: explicit generator dispatch, read from random_generation_version and
// alter_generation_version at every operation (defaults "05" and "02", unchanged).
//   RANDOM "05" -> V5 (five historical scopes), "06" -> V6 (seven scopes).
//   ALTER  "02" -> V2 (five historical scopes), "03" -> V3 (seven scopes).
// Historical values "01"-"04" (RANDOM) and "01" (ALTER) were the defaults of builds
// before BETA-01; since BETA-01 the code has run V5/V2 whatever the stored value, so these
// values keep that interpretation (V5/V2) and are never promoted to V6/V3.
// Any other text (empty, other number, other size, lower case...) is Unsupported: refused.
enum class RandomEngine { Unsupported, V5, V6 };
enum class AlterEngine { Unsupported, V2, V3 };

inline int generationVersionNumber(const char* text, std::size_t size)
{
    if (size != 2 || text[0] < '0' || text[0] > '9' || text[1] < '0' || text[1] > '9') return -1;
    return 10 * (text[0] - '0') + (text[1] - '0');
}

inline RandomEngine randomEngine(const char* text, std::size_t size)
{
    const int version = generationVersionNumber(text, size);
    if (version >= 1 && version <= 5) return RandomEngine::V5;
    return version == 6 ? RandomEngine::V6 : RandomEngine::Unsupported;
}

inline AlterEngine alterEngine(const char* text, std::size_t size)
{
    const int version = generationVersionNumber(text, size);
    if (version == 1 || version == 2) return AlterEngine::V2;
    return version == 3 ? AlterEngine::V3 : AlterEngine::Unsupported;
}

// Number of scopes an engine accepts: 5 for the historical engines, 7 for V6/V3.
inline int randomEngineScopes(RandomEngine engine)
{
    return engine == RandomEngine::V5 ? static_cast<int>(RandomScope::Count)
        : engine == RandomEngine::V6 ? static_cast<int>(CompositionScope::Count) : 0;
}
inline int alterEngineScopes(AlterEngine engine)
{
    return engine == AlterEngine::V2 ? static_cast<int>(RandomScope::Count)
        : engine == AlterEngine::V3 ? static_cast<int>(CompositionScope::Count) : 0;
}

// Native entry points used by the gestures and the tests. A scope the engine does not
// accept (CV C/D under V5/V2, or out of range) is refused, never mapped to another one.
inline bool composeRandom(RandomEngine engine, const Pattern& original, std::uint64_t compositionDerived,
                          const RandomV3Config& config, CompositionScope scope,
                          CurveCharacter character, Pattern& candidate)
{
    const int s = static_cast<int>(scope);
    if (s < 0 || s >= randomEngineScopes(engine)) return false;
    if (engine == RandomEngine::V5)
        return generateRandomPatternV5(original, compositionDerived, config, static_cast<RandomScope>(s),
                                       character, candidate);
    return generateRandomPatternV6(original, compositionDerived, config, scope, character, candidate);
}

inline AlterResult composeAlter(AlterEngine engine, const Pattern& source, std::size_t storedSize,
                                std::uint32_t seed, CompositionState state, const RandomV3Config& config,
                                CompositionScope scope, AlterMode mode, CurveCharacter character,
                                unsigned amount, Pattern& candidate, CompositionState& next)
{
    const int s = static_cast<int>(scope);
    if (s < 0 || s >= alterEngineScopes(engine)) return AlterResult::Invalid;
    if (engine == AlterEngine::V2)
        return alterPatternV2(source, storedSize, seed, state, config, static_cast<RandomScope>(s), mode,
                              character, amount, candidate, next);
    return alterPatternV3(source, storedSize, seed, state, config, scope, mode, character, amount,
                          candidate, next);
}

} // namespace tensor

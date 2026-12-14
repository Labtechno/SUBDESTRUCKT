#pragma once

#include "RandomPatternV1.h"

namespace tensor {

enum class RandomGenerationVersion { Unsupported, V1, V2, V3, V4, V5 };

inline void applyRandomTies(Pattern& candidate, std::uint64_t compositionDerived, unsigned tiePercent)
{
    // RND, generation version 2, field ID 5. One draw per in-Length position.
    Pcg32 tie;
    tie.seed(compositionDerived, UINT64_C(0x524E440205));
    for (int i = 0; i < candidate.length; ++i) {
        const bool selected = randomV1Bucket(tie.next(), 100) < tiePercent;
        const bool pair = i + 1 < candidate.length &&
            (candidate.steps[i] & 128) && (candidate.steps[i + 1] & 128);
        candidate.articulation[i].tie = pair && selected;
    }
}

inline bool generateRandomPattern(const Pattern& original, std::uint64_t compositionDerived,
                                  const RandomPatternConfig& config, RandomGenerationVersion version,
                                  Pattern& candidate)
{
    if (version != RandomGenerationVersion::V1 && version != RandomGenerationVersion::V2) return false;
    if (!generateRandomPatternV1(original, compositionDerived, config, candidate)) return false;
    if (version == RandomGenerationVersion::V2) applyRandomTies(candidate, compositionDerived, 20);
    return true;
}

} // namespace tensor

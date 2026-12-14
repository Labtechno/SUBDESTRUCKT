#pragma once

#include "RandomPatternV3.h"

namespace tensor {

enum class RandomScope { All = 0, Keys, Gate, CurveA, CurveB, Count };

inline bool generateRandomPatternV4(const Pattern& original, std::uint64_t compositionDerived,
                                    const RandomV3Config& config, RandomScope scope, Pattern& candidate)
{
    if (scope == RandomScope::All) return generateRandomPatternV3(original, compositionDerived, config, candidate);
    if (scope < RandomScope::Keys || scope >= RandomScope::Count || original.length < 1 ||
        original.length > stepCount || !validRandomV3Config(config)) return false;

    const auto& notes = config.notes;
    Pcg32 stream;
    if (scope == RandomScope::Keys) {
        std::uint8_t allowed[128];
        const unsigned count = randomAllowedNotes(notes, allowed);
        if (count == 0) return false;
        stream.seed(compositionDerived, randomV1SelectorBase + 1);
        candidate = original;
        for (int i = 0; i < original.length; ++i) {
            const auto note = allowed[randomV1Bucket(stream.next(), count)];
            candidate.steps[i] = static_cast<std::uint8_t>((original.steps[i] & 128u) | note);
        }
        return true;
    }

    candidate = original;
    if (scope == RandomScope::Gate) {
        stream.seed(compositionDerived, randomV1SelectorBase + 2);
        for (int i = 0; i < original.length; ++i) {
            const bool active = randomV1Bucket(stream.next(), 100) < notes.densityPercent;
            candidate.steps[i] = static_cast<std::uint8_t>((original.steps[i] & 127u) | (active ? 128u : 0u));
        }
        applyRandomTies(candidate, compositionDerived, config.tiePercent);
    } else {
        const int curve = scope == RandomScope::CurveA ? 0 : 1;
        stream.seed(compositionDerived, randomV1SelectorBase + 3 + curve);
        for (int i = 0; i < original.length; ++i)
            candidate.curves[curve].original[i] = static_cast<std::uint16_t>(stream.next() >> 16);
    }
    return true;
}

} // namespace tensor

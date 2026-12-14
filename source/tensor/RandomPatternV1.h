#pragma once

#include "Sequencer.h"

namespace tensor {

struct RandomPatternConfig {
    ScaleId scale;
    int root;
    int lowestNote;
    int highestNote;
    unsigned densityPercent;
};

// Experimental configuration used by the GEN probe. Not product defaults.
constexpr RandomPatternConfig randomProbeConfig{ScaleId::Ionian, 0, 48, 72, 60};

inline unsigned randomV1Bucket(std::uint32_t word, unsigned count)
{
    return static_cast<unsigned>((std::uint64_t{word} * count) >> 32);
}

constexpr std::uint64_t randomV1SelectorBase = UINT64_C(0x524E440100);

inline bool validRandomNotes(const RandomPatternConfig& config)
{
    const int scaleIndex = static_cast<int>(config.scale);
    return scaleIndex >= 0 && scaleIndex < scaleCount && config.root >= 0 && config.root <= 11 &&
        config.lowestNote >= 0 && config.highestNote <= 127 && config.lowestNote <= config.highestNote;
}

inline unsigned randomAllowedNotes(const RandomPatternConfig& config, std::uint8_t (&allowed)[128])
{
    if (!validRandomNotes(config)) return 0;
    unsigned noteCount = 0;
    const auto& scale = scales[static_cast<int>(config.scale)];
    for (int note = config.lowestNote; note <= config.highestNote; ++note) {
        const int pitchClass = (note + 12 - config.root) % 12;
        for (int degree = 0; degree < scale.count; ++degree) {
            if (pitchClass == scale.intervals[degree]) {
                allowed[noteCount++] = static_cast<std::uint8_t>(note);
                break;
            }
        }
    }
    return noteCount;
}

inline bool generateRandomPatternV1(const Pattern& original, std::uint64_t compositionDerived,
                                    const RandomPatternConfig& config, Pattern& candidate)
{
    if (original.length < 1 || original.length > stepCount || config.densityPercent > 100) return false;
    std::uint8_t allowed[128];
    const unsigned noteCount = randomAllowedNotes(config, allowed);
    if (noteCount == 0) return false;

    // RND, generation version 1, then the field ID. Four independent local PCG streams.
    Pcg32 pitch, activity, curveA, curveB;
    pitch.seed(compositionDerived, randomV1SelectorBase + 1);
    activity.seed(compositionDerived, randomV1SelectorBase + 2);
    curveA.seed(compositionDerived, randomV1SelectorBase + 3);
    curveB.seed(compositionDerived, randomV1SelectorBase + 4);
    candidate = original;
    for (int i = 0; i < original.length; ++i) {
        const unsigned note = allowed[randomV1Bucket(pitch.next(), noteCount)];
        const bool active = randomV1Bucket(activity.next(), 100) < config.densityPercent;
        candidate.steps[i] = static_cast<std::uint8_t>(note | (active ? 128u : 0u));
        candidate.curves[0].original[i] = static_cast<std::uint16_t>(curveA.next() >> 16);
        candidate.curves[1].original[i] = static_cast<std::uint16_t>(curveB.next() >> 16);
    }
    return true;
}

} // namespace tensor

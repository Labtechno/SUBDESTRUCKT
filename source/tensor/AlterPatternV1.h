#pragma once

#include "CompositionRandom.h"
#include "RandomPatternV1.h"

namespace tensor {

constexpr std::uint8_t alterVersionV1 = 1;
constexpr std::uint64_t alterDomain = UINT64_C(0x414C5445); // ALTE
constexpr std::uint64_t alterSelectorV1 = UINT64_C(0x414C54455201); // ALTER, V1

enum class AlterResult { Changed, NoChange, Invalid, Exhausted };

inline std::uint64_t deriveAlterV1(std::uint32_t seed, CompositionState state)
{
    const unsigned versions = (static_cast<unsigned>(state.version) << 8) | alterVersionV1;
    return mixCompositionV1(mixCompositionV1((alterDomain << 32) | seed) ^
                            mixCompositionV1(state.counter) ^ mixCompositionV1(versions));
}

inline unsigned alterNearbyNotes(int note, const RandomPatternConfig& config,
                                 const std::uint8_t* allowed, unsigned count, std::uint8_t* options)
{
    MutationSettings scale;
    scale.root = config.root;
    scale.scale = config.scale;
    const int degree = nearestDegree(note, scale);
    const bool inFilter = note >= config.lowestNote && note <= config.highestNote &&
        degreeNote(degree, scale) == note;
    const int low = inFilter ? degreeNote(degree - 2, scale) : note - 4;
    const int high = inFilter ? degreeNote(degree + 2, scale) : note + 4;
    unsigned size = 0;
    for (unsigned i = 0; i < count; ++i)
        if (allowed[i] >= low && allowed[i] <= high && allowed[i] != note)
            options[size++] = allowed[i];
    return size;
}

inline AlterResult alterKeysV1(const Pattern& source, std::uint32_t seed, CompositionState state,
                              const RandomPatternConfig& config, unsigned amount,
                              Pattern& candidate, CompositionState& next)
{
    if (state.version != compositionVersionV1 || source.length < 1 ||
        source.length > stepCount || amount > 100) return AlterResult::Invalid;
    if (state.counter == compositionCounterMax) return AlterResult::Exhausted;
    if (amount == 0) return AlterResult::NoChange;

    std::uint8_t allowed[128];
    const unsigned count = randomAllowedNotes(config, allowed);
    if (count == 0) return AlterResult::NoChange;
    struct Choice {
        int step;
        unsigned count;
        std::uint8_t notes[8]; // Two degrees or four semitones on either side.
    };
    Choice mutableNotes[stepCount];
    unsigned mutableCount = 0;
    for (int step = 0; step < source.length; ++step) {
        if (!(source.steps[step] & 128u)) continue;
        const int note = source.steps[step] & 127u;
        Choice options{step, 0, {}};
        options.count = alterNearbyNotes(note, config, allowed, count, options.notes);
        if (options.count != 0) mutableNotes[mutableCount++] = options;
    }
    if (mutableCount == 0) return AlterResult::NoChange;

    Pcg32 rng;
    rng.seed(deriveAlterV1(seed, state), alterSelectorV1);
    const unsigned changed = (mutableCount * amount + 99) / 100;
    candidate = source;
    for (unsigned i = 0; i < changed; ++i) {
        const unsigned pick = i + randomV1Bucket(rng.next(), mutableCount - i);
        const auto choice = mutableNotes[pick];
        mutableNotes[pick] = mutableNotes[i];
        const auto note = choice.notes[randomV1Bucket(rng.next(), choice.count)];
        candidate.steps[choice.step] = static_cast<std::uint8_t>(128u | note);
    }
    next = {state.counter + 1, state.version};
    return AlterResult::Changed;
}

} // namespace tensor

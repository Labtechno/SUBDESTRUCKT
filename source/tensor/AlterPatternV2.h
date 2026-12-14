#pragma once

#include "AlterPatternV1.h"
#include "RandomPatternV5.h"
#include <algorithm>

namespace tensor {

enum class AlterMode { Musical, Free };
constexpr unsigned alterVersionV2 = 2;
constexpr int alterCurveRadius = 4096;
constexpr int alterGateRadius = 10;

inline int alterLocalValue(int value, int minimum, int maximum, int radius, Pcg32& rng)
{
    const int low = std::max(minimum, value - radius);
    const int high = std::min(maximum, value + radius);
    const bool contains = low <= value && value <= high;
    const int count = high - low + 1 - contains;
    if (count <= 0) return value;
    int chosen = low + randomV1Bucket(rng.next(), count);
    if (contains && chosen >= value) ++chosen;
    return chosen;
}

inline Pcg32 alterStream(std::uint64_t derived, unsigned step, unsigned family)
{
    Pcg32 rng;
    rng.seed(mixCompositionV1(derived ^ step), UINT64_C(0x414C54455220) + family);
    return rng;
}

inline bool alterGateStep(Pattern& pattern, int step, const RandomV3Config& config,
                          AlterMode mode, Pcg32 rng)
{
    const int length = pattern.length;
    const int previous = (step + length - 1) % length;
    auto& note = pattern.steps[step];
    auto& gate = pattern.articulation[step];
    const bool active = (note & 128u) != 0;
    const bool incoming = length > 1 && (pattern.steps[previous] & 128u)
                          && pattern.articulation[previous].tie;
    const bool nextActive = step + 1 < length && (pattern.steps[step + 1] & 128u);
    const unsigned density = mode == AlterMode::Free ? 50 : config.notes.densityPercent;
    const unsigned ties = mode == AlterMode::Free ? 50 : config.tiePercent;
    const bool wantActive = randomV1Bucket(rng.next(), 100) < density;
    const bool wantTie = randomV1Bucket(rng.next(), 100) < ties;

    enum Action { Active, Level, Length, Tie };
    Action choices[4];
    unsigned count = 0;
    if (active != wantActive && (!active || !incoming)) choices[count++] = Active;
    if (active) {
        choices[count++] = Level;
        choices[count++] = Length;
        if (gate.tie != wantTie && (!wantTie || nextActive)) choices[count++] = Tie;
    }
    if (count == 0) return false;
    switch (choices[randomV1Bucket(rng.next(), count)]) {
    case Active:
        note ^= 128u;
        gate.tie = false;
        break;
    case Level:
        gate.level = static_cast<std::uint8_t>(alterLocalValue(gate.level, 1, 127, alterGateRadius, rng));
        break;
    case Length:
        gate.lengthPercent = static_cast<std::uint8_t>(
            alterLocalValue(gate.lengthPercent, 1, 99, alterGateRadius, rng));
        break;
    case Tie:
        gate.tie = wantTie;
        break;
    }
    return true;
}

inline bool alterCurveStep(Pattern& pattern, int curve, int step, CurveCharacter character, Pcg32 rng)
{
    auto& points = pattern.curves[curve].original;
    const int value = points[step];
    int low = 0;
    int high = curveMax;
    if (character == CurveCharacter::Smooth) {
        const int length = pattern.length;
        const int average = (points[(step + length - 1) % length] + points[(step + 1) % length] + 1) / 2;
        if (average < value) { low = average; high = value; }
        if (average > value) { low = value; high = average; }
    }
    const int changed = alterLocalValue(value, low, high, alterCurveRadius, rng);
    points[step] = static_cast<std::uint16_t>(changed);
    return changed != value;
}

inline AlterResult alterPatternV2(const Pattern& source, std::size_t storedSize, std::uint32_t seed,
                                  CompositionState state, const RandomV3Config& config,
                                  RandomScope scope, AlterMode mode, CurveCharacter character,
                                  unsigned amount, Pattern& candidate, CompositionState& next)
{
    if (state.version != compositionVersionV1 || source.length < 1 || source.length > stepCount ||
        amount > 100 || scope < RandomScope::All || scope >= RandomScope::Count ||
        (mode != AlterMode::Musical && mode != AlterMode::Free) ||
        (character != CurveCharacter::Random && character != CurveCharacter::Smooth) ||
        !validRandomV3Config(config)) return AlterResult::Invalid;
    if (state.counter == compositionCounterMax) return AlterResult::Exhausted;
    if (amount == 0 || storedSize == 0) return AlterResult::NoChange;
    if (scope == RandomScope::Keys && mode == AlterMode::Musical)
        return alterKeysV1(source, seed, state, config.notes, amount, candidate, next);

    const unsigned versions = (static_cast<unsigned>(state.version) << 8) | alterVersionV2;
    const auto derived = mixCompositionV1(mixCompositionV1((alterDomain << 32) | seed) ^
                                           mixCompositionV1(state.counter) ^ mixCompositionV1(versions));
    std::uint8_t allowed[128];
    const unsigned noteCount = randomAllowedNotes(config.notes, allowed);
    auto apply = [&](Pattern& target, int step) {
        bool changed = false;
        // Pitch eligibility and locality refer to the original active notes.
        if ((scope == RandomScope::All || scope == RandomScope::Keys) && (source.steps[step] & 128u)) {
            const int old = source.steps[step] & 127u;
            auto rng = alterStream(derived, step, 1);
            int pitch = old;
            if (mode == AlterMode::Free) {
                pitch = alterLocalValue(old, config.notes.lowestNote, config.notes.highestNote, 127, rng);
            } else {
                std::uint8_t options[8];
                const unsigned count = alterNearbyNotes(old, config.notes, allowed, noteCount, options);
                if (count) pitch = options[randomV1Bucket(rng.next(), count)];
            }
            if (pitch != old) {
                target.steps[step] = static_cast<std::uint8_t>((target.steps[step] & 128u) | pitch);
                changed = true;
            }
        }
        if (scope == RandomScope::All || scope == RandomScope::Gate)
            changed |= alterGateStep(target, step, config, mode, alterStream(derived, step, 2));
        if (storedSize >= b2Size) {
            if (scope == RandomScope::All || scope == RandomScope::CurveA)
                changed |= alterCurveStep(target, 0, step, character, alterStream(derived, step, 3));
            if (scope == RandomScope::All || scope == RandomScope::CurveB)
                changed |= alterCurveStep(target, 1, step, character, alterStream(derived, step, 4));
        }
        return changed;
    };

    int order[stepCount];
    unsigned eligible = 0;
    auto result = source;
    for (int step = 0; step < source.length; ++step) {
        auto probe = source;
        if (apply(probe, step)) ++eligible;
        order[step] = step;
    }
    const unsigned quota = (eligible * amount + 99) / 100;
    auto selection = alterStream(derived, 0, 0);
    for (unsigned i = 0; i + 1 < source.length; ++i)
        std::swap(order[i], order[i + randomV1Bucket(selection.next(), source.length - i)]);

    bool selected[stepCount]{};
    unsigned changed = 0;
    bool progress;
    do {
        progress = false;
        for (int i = 0; i < source.length && changed < quota; ++i) {
            const int step = order[i];
            if (selected[step] || !apply(result, step)) continue;
            selected[step] = true;
            ++changed;
            progress = true;
        }
    } while (progress && changed < quota);
    if (changed == 0) return AlterResult::NoChange;
    candidate = result;
    next = {state.counter + 1, state.version};
    return AlterResult::Changed;
}

} // namespace tensor

#pragma once

#include "AlterPatternV2.h"
#include "RandomPatternV6.h"

namespace tensor {

constexpr unsigned alterVersionV3 = 3;
// alterStream families: V2 uses 0 (step order), 1 (KEYS), 2 (GATE), 3 (CV A), 4 (CV B).
// V3 adds per new curve c (2 = C, 3 = D): mutation family 3 + c, order family 5 + c.
constexpr unsigned alterV3MutationFamily(int curve) { return 3u + static_cast<unsigned>(curve); }
constexpr unsigned alterV3OrderFamily(int curve) { return 5u + static_cast<unsigned>(curve); }

// ALTE seed, counter and composition version, with generator version 3 in the low byte.
// V1 and V2 use the same formula with 1 and 2, so the three derived words differ.
inline std::uint64_t deriveAlterV3(std::uint32_t seed, CompositionState state)
{
    const unsigned versions = (static_cast<unsigned>(state.version) << 8) | alterVersionV3;
    return mixCompositionV1(mixCompositionV1((alterDomain << 32) | seed) ^
                            mixCompositionV1(state.counter) ^ mixCompositionV1(versions));
}

// One new curve, in place. Every mutated value is computed from the source curve (the
// neighbours of SMOOTH are the source neighbours), so the result does not depend on the
// order of visit. Quota = ceil(eligible x amount / 100), as in V2 but counted on this curve
// alone; the first `quota` eligible steps of the curve's own shuffled order change.
// Returns the number of steps changed.
inline unsigned alterV3Curve(const Pattern& source, Pattern& target, int curve, std::uint64_t derived,
                             CurveCharacter character, unsigned amount)
{
    const int length = source.length;
    std::uint16_t mutated[stepCount];
    bool eligible[stepCount]{};
    unsigned eligibleCount = 0;
    for (int step = 0; step < length; ++step) {
        auto probe = source;
        eligible[step] = alterCurveStep(probe, curve, step, character,
                                        alterStream(derived, static_cast<unsigned>(step), alterV3MutationFamily(curve)));
        mutated[step] = probe.curves[curve].original[step];
        eligibleCount += eligible[step];
    }
    const unsigned quota = (eligibleCount * amount + 99) / 100;
    int order[stepCount];
    for (int step = 0; step < length; ++step) order[step] = step;
    auto selection = alterStream(derived, 0, alterV3OrderFamily(curve));
    for (int i = 0; i + 1 < length; ++i)
        std::swap(order[i], order[i + static_cast<int>(randomV1Bucket(selection.next(), static_cast<unsigned>(length - i)))]);
    unsigned changed = 0;
    for (int i = 0; i < length && changed < quota; ++i) {
        const int step = order[i];
        if (!eligible[step]) continue;
        target.curves[curve].original[step] = mutated[step];
        ++changed;
    }
    return changed;
}

// ALTER V3. KEYS, GATE, CV A and CV B: exactly ALTER V2 with the same arguments (its own
// eligibility, quota and selection, which never see C or D). CV C and CV D: alterV3Curve,
// one independent quota per curve. ALL = V2 ALL, then C, then D, merged field by field.
// storedSize: length of the stored B5 string (V2 semantics: 0 = never written, NoChange for
// the V2 part; < b2Size = no CV A/B). The C/D part starts from the decoded C1 curves, an
// empty C1 string being the C1 decoder's default (flat zero, STEPPED).
// Changed when any field changed; the counter then advances once. NoChange otherwise.
inline AlterResult alterPatternV3(const Pattern& source, std::size_t storedSize, std::uint32_t seed,
                                  CompositionState state, const RandomV3Config& config,
                                  CompositionScope scope, AlterMode mode, CurveCharacter character,
                                  unsigned amount, Pattern& candidate, CompositionState& next)
{
    if (state.version != compositionVersionV1 || source.length < 1 || source.length > stepCount ||
        amount > 100 || !validCompositionScope(scope) ||
        (mode != AlterMode::Musical && mode != AlterMode::Free) ||
        (character != CurveCharacter::Random && character != CurveCharacter::Smooth) ||
        !validRandomV3Config(config)) return AlterResult::Invalid;
    if (state.counter == compositionCounterMax) return AlterResult::Exhausted;
    if (amount == 0) return AlterResult::NoChange;

    Pattern result = source;
    bool changed = false;
    RandomScope legacy;
    if (legacyScope(scope, legacy)) {
        CompositionState ignored{};
        const auto historical = alterPatternV2(source, storedSize, seed, state, config, legacy, mode,
                                               character, amount, result, ignored);
        if (historical == AlterResult::Invalid || historical == AlterResult::Exhausted) return historical;
        if (historical == AlterResult::Changed) changed = true;
        else result = source;
    }
    const auto derived = deriveAlterV3(seed, state);
    for (int curve = legacyCurveCount; curve < curveCount; ++curve)
        if (scopeTouchesCurve(scope, curve) && alterV3Curve(source, result, curve, derived, character, amount))
            changed = true;
    if (!changed) return AlterResult::NoChange;
    candidate = result;
    next = {state.counter + 1, state.version};
    return AlterResult::Changed;
}

} // namespace tensor

#pragma once

#include "RandomPatternV5.h"

namespace tensor {

// BETA-05 C-A: seven-value scope of the four-curve generators (RANDOM V6, ALTER V3).
// Values 0-4 equal the historical RandomScope values; CV C and CV D are appended.
// RandomScope itself is untouched, so V4/V5 and ALTER V2 bounds are unchanged.
enum class CompositionScope { All = 0, Keys, Gate, CurveA, CurveB, CurveC, CurveD, Count };

inline bool validCompositionScope(CompositionScope scope)
{
    return scope >= CompositionScope::All && scope < CompositionScope::Count;
}
// The historical scope of a composition scope, when it has one (CV C/D have none).
inline bool legacyScope(CompositionScope scope, RandomScope& legacy)
{
    if (!validCompositionScope(scope) || scope >= CompositionScope::CurveC) return false;
    legacy = static_cast<RandomScope>(static_cast<int>(scope));
    return true;
}
// Notes, Gate or CV A/B (the B5 string) are within the scope.
inline bool scopeTouchesLegacy(CompositionScope scope)
{
    return validCompositionScope(scope) && scope < CompositionScope::CurveC;
}
// CV C or CV D (the C1 string) of curve index `curve` (2 or 3) is within the scope.
inline bool scopeTouchesCurve(CompositionScope scope, int curve)
{
    return scope == CompositionScope::All ||
        (curve == 2 && scope == CompositionScope::CurveC) || (curve == 3 && scope == CompositionScope::CurveD);
}

// RND, generation version 6, field ID 6 (CV C) and 7 (CV D). V1 used field IDs 1-4
// (0x524E440101-0x524E440104) and V2 field 5 (0x524E440205); these selectors are new.
constexpr std::uint64_t randomV6SelectorBase = UINT64_C(0x524E440600);
constexpr std::uint64_t randomV6CurveSelector(int curve) { return randomV6SelectorBase + 4 + curve; }

// Local stream of one new curve: its state is the composition word mixed with the selector,
// so the C and D streams share neither state nor increment with any V1-V5 stream.
inline Pcg32 randomV6CurveStream(std::uint64_t compositionDerived, int curve)
{
    Pcg32 stream;
    stream.seed(mixCompositionV1(compositionDerived ^ randomV6CurveSelector(curve)), randomV6CurveSelector(curve));
    return stream;
}

// One new curve, in place: one draw per in-Length step (same quantization as CV A/B in V1),
// then for SMOOTH the V5 circular 1-2-1 filter over the unfiltered ring. Steps beyond
// Length and the STEPPED/LINEAR mode are untouched.
inline void randomV6Curve(Pattern& candidate, std::uint64_t compositionDerived, int curve,
                          CurveCharacter character)
{
    auto stream = randomV6CurveStream(compositionDerived, curve);
    auto& points = candidate.curves[curve].original;
    const int length = candidate.length;
    for (int i = 0; i < length; ++i) points[i] = static_cast<std::uint16_t>(stream.next() >> 16);
    if (character != CurveCharacter::Smooth) return;
    std::uint16_t raw[stepCount];
    for (int i = 0; i < length; ++i) raw[i] = points[i];
    for (int step = 0; step < length; ++step) {
        const auto sum = raw[(step + length - 1) % length] + 2u * std::uint32_t{raw[step]} +
            raw[(step + 1) % length];
        points[step] = static_cast<std::uint16_t>((sum + 2u) / 4u);
    }
}

// RANDOM V6: KEYS, GATE, CV A and CV B are exactly RANDOM V5 (same call, same streams);
// CV C and CV D come from the two local streams above. ALL = V5 ALL, then C and D.
inline bool generateRandomPatternV6(const Pattern& original, std::uint64_t compositionDerived,
                                    const RandomV3Config& config, CompositionScope scope,
                                    CurveCharacter character, Pattern& candidate)
{
    if (!validCompositionScope(scope) || original.length < 1 || original.length > stepCount ||
        (character != CurveCharacter::Random && character != CurveCharacter::Smooth) ||
        !validRandomV3Config(config)) return false;
    Pattern result;
    RandomScope legacy;
    if (legacyScope(scope, legacy)) {
        if (!generateRandomPatternV5(original, compositionDerived, config, legacy, character, result))
            return false;
    } else {
        result = original;
    }
    for (int curve = legacyCurveCount; curve < curveCount; ++curve)
        if (scopeTouchesCurve(scope, curve)) randomV6Curve(result, compositionDerived, curve, character);
    candidate = result;
    return true;
}

} // namespace tensor

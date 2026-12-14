#pragma once

#include "RandomPatternV4.h"

namespace tensor {

enum class CurveCharacter : std::uint8_t { Random = 0, Smooth = 1 };

inline bool generateRandomPatternV5(const Pattern& original, std::uint64_t compositionDerived,
                                    const RandomV3Config& config, RandomScope scope,
                                    CurveCharacter character, Pattern& candidate)
{
    if (character != CurveCharacter::Random && character != CurveCharacter::Smooth) return false;
    if (!generateRandomPatternV4(original, compositionDerived, config, scope, candidate)) return false;
    if (character == CurveCharacter::Random) return true;

    for (int group = 0; group < legacyCurveCount; ++group) {
        const auto curveScope = group == 0 ? RandomScope::CurveA : RandomScope::CurveB;
        if (scope != RandomScope::All && scope != curveScope) continue;
        auto& curve = candidate.curves[group];
        const auto raw = curve;
        const int length = candidate.length;
        for (int step = 0; step < length; ++step) {
            const auto previous = raw.original[(step + length - 1) % length];
            const auto next = raw.original[(step + 1) % length];
            // All reads use the unfiltered ring. Round half up in documentary units.
            const auto sum = previous + 2u * std::uint32_t{raw.original[step]} + next;
            curve.original[step] = static_cast<std::uint16_t>((sum + 2u) / 4u);
        }
    }
    return true;
}

} // namespace tensor

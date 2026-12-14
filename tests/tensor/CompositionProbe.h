#pragma once
#include "Sequencer.h"

namespace tensor {
// B8-A fixed-data transaction probe only. No RANDOM/ALTER or RNG implementation.
enum class CompositionScope { All, Keys, Gate, CurveA, CurveB };
inline bool fixedCompositionProbe(const Pattern& original, CompositionScope scope, Pattern& candidate)
{
    if (original.length < 1 || original.length > stepCount) return false;
    if (scope < CompositionScope::All || scope > CompositionScope::CurveB) return false;
    Pattern result = original;
    for (int i = 0; i < original.length && i < 3; ++i) {
        if (scope == CompositionScope::All || scope == CompositionScope::Keys)
            result.steps[i] = static_cast<std::uint8_t>((original.steps[i] & 128) | ((original.steps[i] + 7 + i) & 127));
        if ((scope == CompositionScope::All || scope == CompositionScope::Gate) && i < 2) {
            result.steps[i] ^= 128;
            auto& gate = result.articulation[i];
            gate.level = static_cast<std::uint8_t>((gate.level + 16) % 127 + 1);
            gate.lengthPercent = static_cast<std::uint8_t>((gate.lengthPercent + 10) % 99 + 1);
            if (i == 0) gate.tie = !gate.tie;
        }
        if ((scope == CompositionScope::All || scope == CompositionScope::CurveA) && i < 2)
            result.curves[0].original[i] ^= 0x1234;
        if ((scope == CompositionScope::All || scope == CompositionScope::CurveB) && i == 0)
            result.curves[1].original[i] ^= 0x4321;
    }
    char encoded[encodedSize + 1];
    encodePattern(result, encoded);
    Pattern checked;
    if (!decodePattern(encoded, encodedSize, checked)) return false;
    candidate = checked;
    return true;
}
}

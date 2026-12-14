#pragma once

#include "RandomPatternV2.h"

namespace tensor {

struct RandomV3Config {
    RandomPatternConfig notes = randomProbeConfig;
    unsigned tiePercent = 20;
};

// Six bytes in uppercase hex: low, high, scale ID, root, density, Tie.
constexpr std::size_t randomConfigSize = 12;

inline bool validRandomV3Config(const RandomV3Config& config)
{
    return validRandomNotes(config.notes) && config.notes.densityPercent <= 100 && config.tiePercent <= 100;
}

inline void encodeRandomV3Config(const RandomV3Config& config, char (&text)[randomConfigSize + 1])
{
    constexpr char digits[] = "0123456789ABCDEF";
    const auto& n = config.notes;
    const unsigned values[]{static_cast<unsigned>(n.lowestNote), static_cast<unsigned>(n.highestNote),
        static_cast<unsigned>(n.scale), static_cast<unsigned>(n.root), n.densityPercent, config.tiePercent};
    for (std::size_t i = 0; i < randomConfigSize / 2; ++i) {
        text[2 * i] = digits[values[i] >> 4];
        text[2 * i + 1] = digits[values[i] & 15u];
    }
    text[randomConfigSize] = '\0';
}

inline bool decodeRandomV3Config(const char* text, std::size_t size, RandomV3Config& config)
{
    if (size != randomConfigSize) return false;
    int values[randomConfigSize / 2]{};
    for (std::size_t i = 0; i < size; ++i) {
        const char c = text[i];
        const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (digit < 0) return false;
        values[i / 2] = 16 * values[i / 2] + digit;
    }
    const RandomV3Config read{{static_cast<ScaleId>(values[2]), values[3], values[0], values[1],
        static_cast<unsigned>(values[4])}, static_cast<unsigned>(values[5])};
    if (!validRandomV3Config(read)) return false;
    config = read;
    return true;
}

inline bool generateRandomPatternV3(const Pattern& original, std::uint64_t compositionDerived,
                                    const RandomV3Config& config, Pattern& candidate)
{
    if (!validRandomV3Config(config) ||
        !generateRandomPatternV1(original, compositionDerived, config.notes, candidate)) return false;
    applyRandomTies(candidate, compositionDerived, config.tiePercent);
    return true;
}

} // namespace tensor

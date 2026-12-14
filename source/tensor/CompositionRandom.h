#pragma once

#include "Random.h"

namespace tensor {

constexpr std::uint8_t compositionVersionV1 = 1;
constexpr std::uint64_t compositionDomain = UINT64_C(0x434F4D50); // ASCII COMP
constexpr unsigned compositionStateSize = 18;
constexpr std::uint64_t compositionCounterMax = UINT64_C(0xFFFFFFFFFFFFFFFF);

struct CompositionState {
    std::uint64_t counter;
    std::uint8_t version;
};

inline void encodeComposition(CompositionState state, char (&out)[compositionStateSize + 1])
{
    const char digits[] = "0123456789ABCDEF";
    out[0] = digits[state.version >> 4];
    out[1] = digits[state.version & 15];
    for (unsigned i = 0; i < 16; ++i)
        out[2 + i] = digits[(state.counter >> (60 - 4*i)) & 15];
    out[compositionStateSize] = 0;
}

inline bool decodeComposition(const char* data, unsigned size, CompositionState& state)
{
    if (size != compositionStateSize) return false;
    unsigned version = 0;
    std::uint64_t counter = 0;
    for (unsigned i = 0; i < size; ++i) {
        const char c = data[i];
        const unsigned digit = c >= '0' && c <= '9' ? c - '0'
            : c >= 'A' && c <= 'F' ? c - 'A' + 10 : 16;
        if (digit >= 16) return false;
        if (i < 2) version = (version << 4) | digit;
        else counter = (counter << 4) | digit;
    }
    state = {counter, static_cast<std::uint8_t>(version)};
    return true;
}

inline std::uint64_t mixCompositionV1(std::uint64_t value)
{
    value = (value ^ (value >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
    value = (value ^ (value >> 27)) * UINT64_C(0x94D049BB133111EB);
    return value ^ (value >> 31);
}

inline bool deriveComposition(std::uint32_t seed, CompositionState state, std::uint64_t& result)
{
    if (state.version != compositionVersionV1) return false;
    result = mixCompositionV1(mixCompositionV1((compositionDomain << 32) | seed)
                              ^ mixCompositionV1(state.counter) ^ mixCompositionV1(state.version));
    return true;
}

struct CompositionOperation {
    CompositionState next;
    std::uint64_t derived;
    std::uint32_t word;
};

enum class CompositionResult { Ready, Unsupported, Exhausted };

inline CompositionResult prepareComposition(std::uint32_t seed, CompositionState state,
                                            CompositionOperation& operation)
{
    std::uint64_t derived = 0;
    if (!deriveComposition(seed, state, derived)) return CompositionResult::Unsupported;
    if (state.counter == compositionCounterMax) return CompositionResult::Exhausted;
    Pcg32 local;
    local.seed(derived, compositionDomain);
    operation = {{state.counter + 1, state.version}, derived, local.next()};
    return CompositionResult::Ready;
}

} // namespace tensor

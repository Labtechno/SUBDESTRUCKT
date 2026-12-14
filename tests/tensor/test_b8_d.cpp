#include "test_assertions.h"
#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV2.h"
#include <cstdio>
#include <cstring>

using namespace tensor;

namespace {
bool equal(const Pattern& a, const Pattern& b)
{
    char first[encodedSize + 1], second[encodedSize + 1];
    encodePattern(a, first);
    encodePattern(b, second);
    return std::memcmp(first, second, sizeof first) == 0;
}

std::uint64_t fingerprint(const Pattern& pattern)
{
    char data[encodedSize + 1];
    encodePattern(pattern, data);
    std::uint64_t hash = UINT64_C(14695981039346656037);
    for (std::size_t i = 0; i < encodedSize; ++i)
        hash = (hash ^ static_cast<unsigned char>(data[i])) * UINT64_C(1099511628211);
    return hash;
}
} // namespace

int main()
{
    const unsigned lengths[]{1, 16, 64};
    const std::uint64_t vectors[]{
        UINT64_C(0x300668502D82198E), UINT64_C(0x0FBA528A38534614), UINT64_C(0x7996160A5AD600F8),
    };
    const unsigned expectedTies[]{0, 1, 3};
    CompositionOperation operation{}, replay{};
    assert(prepareComposition(1, {0, 1}, operation) == CompositionResult::Ready);
    assert(prepareComposition(1, {0, 1}, replay) == CompositionResult::Ready);
    assert(operation.next.counter == 1 && replay.next.counter == 1);
    for (unsigned n = 0; n < 3; ++n) {
        Pattern original;
        original.length = static_cast<std::uint8_t>(lengths[n]);
        original.curves[1].linear = true;
        for (int i = 0; i < stepCount; ++i) {
            original.steps[i] = 60;
            original.articulation[i] = {42, 74, true, 37};
            original.curves[0].original[i] = 0x0123;
            original.curves[1].original[i] = 0xFEDC;
        }
        Pattern v1, previous, v2, repeated;
        assert(generateRandomPatternV1(original, operation.derived, randomProbeConfig, previous));
        assert(generateRandomPattern(original, operation.derived, randomProbeConfig, RandomGenerationVersion::V1, v1));
        assert(equal(v1, previous));
        assert(generateRandomPattern(original, operation.derived, randomProbeConfig, RandomGenerationVersion::V2, v2));
        assert(generateRandomPattern(original, replay.derived, randomProbeConfig, RandomGenerationVersion::V2, repeated));
        assert(equal(v2, repeated) && fingerprint(v2) == vectors[n]);
        assert(!v2.articulation[v2.length - 1].tie);
        unsigned ties = 0;
        for (int i = 0; i < v2.length; ++i) {
            if (!(v2.steps[i] & 128)) assert(!v2.articulation[i].tie);
            if (v2.articulation[i].tie) {
                assert(i + 1 < v2.length && (v2.steps[i] & 128) && (v2.steps[i + 1] & 128));
                ++ties;
            }
            repeated.articulation[i].tie = v1.articulation[i].tie;
        }
        assert(ties == expectedTies[n] && equal(repeated, v1));
        assert(!generateRandomPattern(original, operation.derived, randomProbeConfig,
                                      RandomGenerationVersion::Unsupported, repeated));
        assert(equal(repeated, v1));

        auto config = randomProbeConfig;
        config.densityPercent = 0;
        assert(generateRandomPattern(original, operation.derived, config, RandomGenerationVersion::V2, repeated));
        for (int i = 0; i < repeated.length; ++i) assert(!repeated.articulation[i].tie);
        config.densityPercent = 100;
        assert(generateRandomPattern(original, operation.derived, config, RandomGenerationVersion::V2, repeated));
        assert((repeated.steps[repeated.length - 1] & 128) && !repeated.articulation[repeated.length - 1].tie);
    }
    const auto before = operation;
    assert(prepareComposition(1, {compositionCounterMax, 1}, operation) == CompositionResult::Exhausted);
    assert(operation.next.counter == before.next.counter && operation.derived == before.derived);
    std::puts("B8-D PASS: three complete V2 vectors, Tie constraints, V1 identity, deterministic replay and refusal");
}

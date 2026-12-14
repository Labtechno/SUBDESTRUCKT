#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV4.h"
#include "test_assertions.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

namespace {
bool equal(const Pattern& a, const Pattern& b)
{
    char left[encodedSize + 1], right[encodedSize + 1];
    encodePattern(a, left);
    encodePattern(b, right);
    return std::strcmp(left, right) == 0;
}

Pattern fixture(int length)
{
    Pattern source;
    source.length = static_cast<std::uint8_t>(length);
    source.curves[1].linear = true;
    for (int i = 0; i < stepCount; ++i) {
        source.steps[i] = static_cast<std::uint8_t>((i * 7) % 128 | (i % 3 ? 128 : 0));
        // Preserve deliberately unusual Tie flags on Rest and masked steps.
        source.articulation[i] = {static_cast<std::uint8_t>(i + 1), 67, true, 37};
        source.curves[0].original[i] = static_cast<std::uint16_t>(1024 * i);
        source.curves[1].original[i] = static_cast<std::uint16_t>(65535 - 997 * i);
    }
    return source;
}

Pattern project(const Pattern& source, const Pattern& all, RandomScope scope)
{
    Pattern expected = source;
    for (int i = 0; i < source.length; ++i) {
        switch (scope) {
        case RandomScope::Keys:
            expected.steps[i] = (source.steps[i] & 128u) | (all.steps[i] & 127u);
            break;
        case RandomScope::Gate:
            expected.steps[i] = (source.steps[i] & 127u) | (all.steps[i] & 128u);
            expected.articulation[i].tie = all.articulation[i].tie;
            break;
        case RandomScope::CurveA: expected.curves[0].original[i] = all.curves[0].original[i]; break;
        case RandomScope::CurveB: expected.curves[1].original[i] = all.curves[1].original[i]; break;
        default: assert(false); break;
        }
    }
    return expected;
}

void checkScopes(std::uint64_t derived)
{
    constexpr RandomScope scopes[]{RandomScope::Keys, RandomScope::Gate, RandomScope::CurveA, RandomScope::CurveB};
    for (const int length : {1, 16, 64}) {
        const auto source = fixture(length);
        for (const unsigned density : {0u, 37u, 100u}) {
            for (const unsigned chance : {0u, 20u, 100u}) {
                const RandomV3Config config{{ScaleId::Dorian, 1, 48, 83, density}, chance};
                Pattern v3, all;
                assert(generateRandomPatternV3(source, derived, config, v3));
                assert(generateRandomPatternV4(source, derived, config, RandomScope::All, all));
                assert(equal(v3, all));
                for (const auto scope : scopes) {
                    Pattern generated, repeated;
                    assert(generateRandomPatternV4(source, derived, config, scope, generated));
                    assert(generateRandomPatternV4(source, derived, config, scope, repeated));
                    assert(equal(generated, project(source, all, scope)) && equal(generated, repeated));
                    if (scope != RandomScope::Gate) continue;
                    for (int i = 0; i < length; ++i) {
                        const bool active = (generated.steps[i] & 128) != 0;
                        const bool eligible = i < length - 1 && active && (generated.steps[i + 1] & 128);
                        assert(eligible || !generated.articulation[i].tie);
                        if (eligible && chance == 100) assert(generated.articulation[i].tie);
                        if (chance == 0) assert(!generated.articulation[i].tie);
                        if (density == 0) assert(!active);
                        if (density == 100) assert(active);
                    }
                }
            }
        }
    }
}
} // namespace

int main()
{
    for (const std::uint64_t count : {0u, 5u, 72u}) {
        CompositionOperation operation{};
        assert(prepareComposition(1, {count, 1}, operation) == CompositionResult::Ready);
        assert(operation.next.counter == count + 1);
        checkScopes(operation.derived);
    }
    const auto original = fixture(16);
    Pattern candidate = original;
    const RandomV3Config empty{{ScaleId::Dorian, 1, 72, 72, 100}, 100};
    for (auto scope : {RandomScope::All, RandomScope::Keys, RandomScope::Count}) {
        assert(!generateRandomPatternV4(original, 1, empty, scope, candidate));
        assert(equal(candidate, original));
    }
    for (auto scope : {RandomScope::Gate, RandomScope::CurveA, RandomScope::CurveB})
        assert(generateRandomPatternV4(original, 1, empty, scope, candidate));
    CompositionOperation operation{};
    assert(prepareComposition(1, {compositionCounterMax - 1, 1}, operation) == CompositionResult::Ready);
    const auto last = operation;
    assert(last.next.counter == compositionCounterMax);
    assert(prepareComposition(1, last.next, operation) == CompositionResult::Exhausted);
    assert(operation.derived == last.derived && operation.next.counter == last.next.counter);
    std::puts("B8-H PASS: ALL/V3, scoped fields and RNG projections, 1/16/64, determinism and overflow");
}

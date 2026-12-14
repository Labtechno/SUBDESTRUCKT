#include "../re/TENSOR/AlterPatternV1.h"
#include "test_assertions.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>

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
    constexpr std::uint8_t notes[]{188, 189, 255, 66, 176, 194, 201, 200};
    Pattern source;
    source.length = static_cast<std::uint8_t>(length);
    source.curves[1].linear = true;
    for (int i = 0; i < stepCount; ++i) {
        source.steps[i] = notes[i % 8];
        source.articulation[i] = {static_cast<std::uint8_t>(i + 1), 67, true, 37};
        source.curves[0].original[i] = static_cast<std::uint16_t>(1024 * i);
        source.curves[1].original[i] = static_cast<std::uint16_t>(65535 - 997 * i);
    }
    return source;
}

std::vector<int> replacements(int old)
{
    const std::vector<int> allowed{48, 50, 52, 53, 55, 57, 59, 60, 62, 64, 65, 67, 69, 71, 72};
    int origin = -1;
    for (int i = 0; i < static_cast<int>(allowed.size()); ++i) {
        if (allowed[i] == old) origin = i;
    }
    std::vector<int> notes;
    for (int i = 0; i < static_cast<int>(allowed.size()); ++i) {
        const int distance = origin >= 0 ? i - origin : allowed[i] - old;
        const int limit = origin >= 0 ? 2 : 4;
        if (allowed[i] != old && distance >= -limit && distance <= limit) notes.push_back(allowed[i]);
    }
    return notes;
}

void check(int length, unsigned amount, std::uint64_t count)
{
    const Pattern source = fixture(length);
    Pattern changed, replay;
    CompositionState next{}, reiterated{};
    assert(alterKeysV1(source, 1, {count, 1}, randomProbeConfig, amount, changed, next) == AlterResult::Changed);
    assert(alterKeysV1(source, 1, {count, 1}, randomProbeConfig, amount, replay, reiterated) == AlterResult::Changed);
    assert(next.counter == count + 1 && reiterated.counter == next.counter && next.version == 1);
    assert(equal(changed, replay));
    int actual = 0, eligible = 0;
    for (int i = 0; i < length; ++i) {
        const int old = source.steps[i];
        const auto allowed = old >= 128 ? replacements(old & 127) : std::vector<int>{};
        if (!allowed.empty()) ++eligible;
        if (changed.steps[i] == old) continue;
        ++actual;
        assert(changed.steps[i] >= 128);
        bool near = false;
        for (int note : allowed) near |= note == (changed.steps[i] & 127);
        assert(near);
        changed.steps[i] = source.steps[i];
    }
    assert(static_cast<unsigned>(actual) == (eligible * amount + 99) / 100);
    assert(equal(changed, source));
}
} // namespace

int main()
{
    assert(deriveAlterV1(1, {10, 1}) == UINT64_C(0x10D296BCC36F3283));
    assert(deriveAlterV1(UINT32_C(0xFFFFFFFF), {UINT64_C(0xFEDCBA9876543210), 1}) ==
           UINT64_C(0xF4882FD24FFD180F));
    std::uint64_t random{};
    assert(deriveComposition(1, {10, 1}, random) && random != deriveAlterV1(1, {10, 1}));
    for (const int length : {1, 16, 64}) {
        for (const unsigned amount : {1u, 25u, 50u, 100u}) {
            for (const std::uint64_t counter : {0u, 10u, 1234u})
                check(length, amount, counter);
        }
    }

    auto source = fixture(16);
    Pattern changed;
    CompositionState next{};
    constexpr std::uint8_t vector[]{188, 189, 255, 66, 180, 194, 201, 200, 188, 189, 255, 66, 180, 194, 197, 200};
    assert(alterKeysV1(source, 1, {10, 1}, randomProbeConfig, 25, changed, next) == AlterResult::Changed);
    assert(std::memcmp(changed.steps, vector, sizeof vector) == 0 && next.counter == 11);
    const auto untouched = changed;
    assert(alterKeysV1(source, 1, {10, 1}, randomProbeConfig, 0, changed, next) == AlterResult::NoChange);
    assert(alterKeysV1(source, 1, {compositionCounterMax, 1}, randomProbeConfig, 100, changed, next) ==
           AlterResult::Exhausted);
    for (auto& note : source.steps) note = 72;
    assert(alterKeysV1(source, 1, {10, 1}, randomProbeConfig, 100, changed, next) == AlterResult::NoChange);
    source.steps[0] = 128u | 72u;
    const RandomPatternConfig onlyC{ScaleId::Ionian, 0, 72, 72, 0};
    const RandomPatternConfig empty{ScaleId::Dorian, 1, 72, 72, 0};
    assert(alterKeysV1(source, 1, {10, 1}, onlyC, 100, changed, next) == AlterResult::NoChange);
    assert(alterKeysV1(source, 1, {10, 1}, empty, 100, changed, next) == AlterResult::NoChange);
    assert(equal(untouched, changed) && next.counter == 11);
    source.steps[0] = 128u | 69u;
    assert(alterKeysV1(source, 1, {10, 1}, onlyC, 100, changed, next) == AlterResult::Changed);
    assert(changed.steps[0] == (128u | 72u));
    assert(alterKeysV1(source, 1, {compositionCounterMax - 1, 1}, onlyC, 100, changed, next) == AlterResult::Changed);
    assert(next.counter == compositionCounterMax);
    std::puts("B8-I PASS: exact ALTER V1 vector, local pitches, distinct selection, 1/16/64, refusals and overflow");
}

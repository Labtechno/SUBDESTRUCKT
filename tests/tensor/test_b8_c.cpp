#include "test_assertions.h"
#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV1.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

namespace {

bool sameEncoding(const Pattern& a, const Pattern& b)
{
    char first[encodedSize + 1], second[encodedSize + 1];
    encodePattern(a, first);
    encodePattern(b, second);
    return std::memcmp(first, second, sizeof first) == 0;
}

Pattern fixture(unsigned length)
{
    Pattern p;
    p.length = static_cast<std::uint8_t>(length);
    p.curves[1].linear = true;
    for (int i = 0; i < stepCount; ++i) {
        p.steps[i] = static_cast<std::uint8_t>(i | (i % 2 ? 128 : 0));
        p.articulation[i] = {static_cast<std::uint8_t>(i + 1),
                             static_cast<std::uint8_t>(i + 20), i % 3 == 0,
                             static_cast<std::uint8_t>(100 - i)};
        p.curves[0].original[i] = static_cast<std::uint16_t>(1000 * i);
        p.curves[1].original[i] = static_cast<std::uint16_t>(65535 - 1000 * i);
    }
    return p;
}

void checkPreserved(const Pattern& original, Pattern candidate)
{
    for (int i = 0; i < original.length; ++i) {
        candidate.steps[i] = original.steps[i];
        candidate.curves[0].original[i] = original.curves[0].original[i];
        candidate.curves[1].original[i] = original.curves[1].original[i];
    }
    assert(sameEncoding(original, candidate));
}

} // namespace

int main()
{
    CompositionOperation op{}, replay{};
    assert(prepareComposition(1, {0, 1}, op) == CompositionResult::Ready);
    assert(prepareComposition(1, {0, 1}, replay) == CompositionResult::Ready);
    assert(op.next.counter == 1 && replay.next.counter == 1 && op.next.version == replay.next.version);
    assert(op.derived == replay.derived);

    const unsigned lengths[]{1, 16, 64};
    const std::uint64_t encodedHashes[]{
        UINT64_C(0x4D78BB0ACCFAFC13), UINT64_C(0xC3208EF904BC4FFE), UINT64_C(0xC63763C37DEBB191),
    };
    const struct { unsigned note; bool active; std::uint16_t a, b; } reference[]{
        {52, false, 0x7093, 0x3B45}, {72, true, 0xBE9A, 0xC5F7},
        {59, true, 0x73D6, 0xF388}, {67, false, 0x84B2, 0x5C01},
        {48, true, 0x2362, 0xF50D}, {62, true, 0xB5F9, 0x0955},
        {69, false, 0xCF1F, 0x9C57}, {59, true, 0x06FA, 0x9F53},
    };
    RandomDomains playback(1), control(1);
    for (int d = 0; d < randomDomainCount; ++d) {
        const auto id = static_cast<RandomDomain>(d);
        assert(playback.next(id) == control.next(id));
    }
    for (unsigned index = 0; index < 3; ++index) {
        const unsigned length = lengths[index];
        const Pattern original = fixture(length);
        Pattern candidate, repeated, decoded;
        assert(generateRandomPatternV1(original, op.derived, randomProbeConfig, candidate));
        assert(generateRandomPatternV1(original, replay.derived, randomProbeConfig, repeated));
        assert(sameEncoding(candidate, repeated));
        // Even a fixed point has an accepted operation and a counter increment.
        assert(generateRandomPatternV1(candidate, op.derived, randomProbeConfig, repeated));
        assert(sameEncoding(candidate, repeated) && op.next.counter == 1);
        checkPreserved(original, candidate);
        char encoded[encodedSize + 1];
        encodePattern(candidate, encoded);
        assert(decodePattern(encoded, encodedSize, decoded) && sameEncoding(candidate, decoded));
        std::uint64_t hash = UINT64_C(14695981039346656037);
        for (std::size_t i = 0; i < encodedSize; ++i)
            hash = (hash ^ static_cast<unsigned char>(encoded[i])) * UINT64_C(1099511628211);
        assert(hash == encodedHashes[index]);
        bool curvesDiffer = false;
        const unsigned majorMask = 0xAB5;
        for (unsigned i = 0; i < length; ++i) {
            const unsigned note = candidate.steps[i] & 127;
            assert(note >= 48 && note <= 72 && (majorMask & (1u << (note % 12))));
            curvesDiffer |= candidate.curves[0].original[i] != candidate.curves[1].original[i];
            if (i < 8) {
                assert(note == reference[i].note && (candidate.steps[i] >= 128) == reference[i].active);
                assert(candidate.curves[0].original[i] == reference[i].a);
                assert(candidate.curves[1].original[i] == reference[i].b);
            }
        }
        assert(curvesDiffer);
        for (unsigned density : {0u, 100u}) {
            auto config = randomProbeConfig;
            config.densityPercent = density;
            assert(generateRandomPatternV1(original, op.derived, config, repeated));
            for (unsigned i = 0; i < length; ++i) {
                assert((repeated.steps[i] >= 128) == (density == 100));
                assert((repeated.steps[i] & 127) == (candidate.steps[i] & 127));
                for (int c = 0; c < curveCount; ++c)
                    assert(repeated.curves[c].original[i] == candidate.curves[c].original[i]);
            }
        }
    }

    const auto original = fixture(16);
    Pattern last, candidate;
    std::uint64_t derivedStates[8]{};
    unsigned changed = 0;
    for (std::uint64_t i = 0; i < 8; ++i) {
        assert(prepareComposition(1, {i, 1}, op) == CompositionResult::Ready);
        assert(op.next.counter == i + 1);
        for (std::uint64_t j = 0; j < i; ++j) assert(op.derived != derivedStates[j]);
        derivedStates[i] = op.derived;
        assert(generateRandomPatternV1(original, op.derived, randomProbeConfig, candidate));
        if (i && !sameEncoding(last, candidate)) ++changed;
        last = candidate;
    }
    assert(changed >= 2);
    for (int d = 0; d < randomDomainCount; ++d) {
        const auto id = static_cast<RandomDomain>(d);
        assert(playback.state(id) == control.state(id) && playback.count(id) == control.count(id));
        assert(playback.next(id) == control.next(id));
    }

    const RandomPatternConfig invalid[]{
        {ScaleId::Ionian, 0, 49, 49, 60}, // Empty scale intersection.
        {ScaleId::Ionian, 0, -1, 72, 60}, {ScaleId::Ionian, 0, 48, 128, 60},
        {ScaleId::Ionian, 0, 72, 48, 60}, {ScaleId::Ionian, 0, 48, 72, 101},
        {ScaleId::Ionian, 12, 48, 72, 60}, {ScaleId::Count, 0, 48, 72, 60},
    };
    for (const auto& config : invalid) {
        assert(!generateRandomPatternV1(original, op.derived, config, candidate));
        assert(sameEncoding(last, candidate));
    }
    assert(!generateRandomPatternV1(fixture(0), op.derived, randomProbeConfig, candidate));
    assert(!generateRandomPatternV1(fixture(65), op.derived, randomProbeConfig, candidate));
    assert(sameEncoding(last, candidate));
    const auto beforeRefusal = op;
    assert(prepareComposition(1, {compositionCounterMax, 1}, op) == CompositionResult::Exhausted);
    assert(op.derived == beforeRefusal.derived && op.next.counter == beforeRefusal.next.counter);
    assert(randomV1Bucket(0, 100) == 0 && randomV1Bucket(0xFFFFFFFF, 100) == 99);
    std::puts("B8-C PASS: vectors, repeatability, eight counters, length 1/16/64, density extremes, isolation and refusal");
}

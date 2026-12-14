#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV5.h"
#include "test_assertions.h"
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <string>

using namespace tensor;

namespace {

constexpr int lengths[]{1, 2, 16, 64};
constexpr std::uint32_t seeds[]{0, 1, 2, 3, 42, 1234, 0x80000000u, 0xFFFFFFFFu};
constexpr RandomScope scopes[]{RandomScope::All, RandomScope::Keys, RandomScope::Gate,
                              RandomScope::CurveA, RandomScope::CurveB};
constexpr std::uint16_t reference[][2][16]{
    {{37167}, {16186}},
    {{23063, 23063}, {32697, 32697}},
    {{32376, 23803, 28449, 29409, 31138, 41567, 37843, 29184,
      42099, 40690, 21182, 21504, 36262, 39367, 29707, 33534},
     {26837, 40006, 39007, 26814, 24862, 31668, 38931, 39358,
      39723, 47521, 52975, 46646, 40576, 37446, 29648, 23099}},
};

bool equal(const Pattern& a, const Pattern& b)
{
    char left[encodedSize + 1], right[encodedSize + 1];
    encodePattern(a, left);
    encodePattern(b, right);
    return std::strcmp(left, right) == 0;
}

Pattern fixture(int length)
{
    Pattern pattern;
    pattern.length = static_cast<std::uint8_t>(length);
    pattern.curves[1].linear = true;
    for (int step = 0; step < stepCount; ++step) {
        pattern.steps[step] = static_cast<std::uint8_t>(24 + step + (step % 2 ? 128 : 0));
        pattern.articulation[step] = {static_cast<std::uint8_t>(step + 1), 67, step % 3 == 0, 37};
        pattern.curves[0].original[step] = static_cast<std::uint16_t>(step * 1024);
        pattern.curves[1].original[step] = static_cast<std::uint16_t>(65535 - step * 997);
    }
    return pattern;
}

struct Measures {
    int seam, total, span;
};

Measures measure(const Curve& curve, int length)
{
    auto points = curve.original;
    const auto extrema = std::minmax_element(points, points + length);
    const int seam = std::abs(points[length - 1] - points[0]);
    int total = seam;
    for (int i = 1; i < length; ++i) total += std::abs(points[i] - points[i - 1]);
    return {seam, total, *extrema.second - *extrema.first};
}

void checkScopes(const Pattern& input, const RandomV3Config& config, std::uint64_t derived)
{
    Pattern all;
    assert(generateRandomPatternV5(input, derived, config, RandomScope::All, CurveCharacter::Smooth, all));
    for (const auto scope : scopes) {
        Pattern v4, random, smooth, repeat;
        assert(generateRandomPatternV4(input, derived, config, scope, v4));
        assert(generateRandomPatternV5(input, derived, config, scope, CurveCharacter::Random, random));
        assert(equal(random, v4));
        assert(generateRandomPatternV5(input, derived, config, scope, CurveCharacter::Smooth, smooth));
        assert(generateRandomPatternV5(input, derived, config, scope, CurveCharacter::Smooth, repeat));
        assert(equal(smooth, repeat));

        Pattern expected = v4;
        for (int group = 0; group < legacyCurveCount; ++group) {
            const auto curveScope = group == 0 ? RandomScope::CurveA : RandomScope::CurveB;
            if (scope != RandomScope::All && scope != curveScope) continue;
            const auto& points = v4.curves[group].original;
            const auto limits = std::minmax_element(points, points + input.length);
            for (int step = 0; step < input.length; ++step) {
                const int left = step > 0 ? step - 1 : input.length - 1;
                const int right = step + 1 < input.length ? step + 1 : 0;
                // Independent expression for nearest integer (ties up).
                const int numerator = points[left] + 2 * points[step] + points[right];
                const int value = numerator / 4 + (numerator % 4 >= 2 ? 1 : 0);
                assert(smooth.curves[group].original[step] == value);
                assert(value >= *limits.first && value <= *limits.second && value <= curveMax);
                assert(smooth.curves[group].original[step] == all.curves[group].original[step]);
                expected.curves[group].original[step] = static_cast<std::uint16_t>(value);
            }
        }
        assert(equal(smooth, expected));
    }
}

void measureFixtures()
{
    for (int row = 0; row < 4; ++row) {
        const int length = lengths[row];
        const auto input = fixture(length);
        const RandomV3Config config{{ScaleId::Dorian, 1, 48, 83, 61}, 37};
        Measures rawSum{}, smoothSum{};
        int largerSeams = 0, nonzeroSmooth = 0;
        for (const auto seed : seeds) {
            const CompositionState inputState{10, compositionVersionV1};
            CompositionOperation operation{}, replay{};
            assert(prepareComposition(seed, inputState, operation) == CompositionResult::Ready);
            assert(prepareComposition(seed, inputState, replay) == CompositionResult::Ready);
            assert(operation.next.counter == 11 && replay.next.counter == 11);
            assert(operation.next.version == compositionVersionV1 && replay.derived == operation.derived);
            checkScopes(input, config, operation.derived);
            Pattern raw, smooth;
            assert(generateRandomPatternV5(input, operation.derived, config, RandomScope::All, CurveCharacter::Random, raw));
            assert(generateRandomPatternV5(input, replay.derived, config, RandomScope::All, CurveCharacter::Smooth, smooth));
            assert(!std::equal(smooth.curves[0].original, smooth.curves[0].original + length, smooth.curves[1].original));
            for (int group = 0; group < legacyCurveCount; ++group) {
                if (seed == 1 && length <= 16)
                    assert(std::equal(reference[row][group], reference[row][group] + length,
                                      smooth.curves[group].original));
                const auto before = measure(raw.curves[group], length);
                const auto after = measure(smooth.curves[group], length);
                assert(after.span <= before.span && after.total <= before.total);
                if (length <= 2) assert(after.total == 0 && after.seam == 0);
                if (after.span > 0) ++nonzeroSmooth;
                if (after.seam > before.seam) {
                    ++largerSeams;
                    std::printf("seam increase: L=%d seed=%lu curve=%c %d -> %d\n",
                                length, static_cast<unsigned long>(seed), 'A' + group, before.seam, after.seam);
                }
                rawSum.seam += before.seam;
                rawSum.total += before.total;
                rawSum.span += before.span;
                smoothSum.seam += after.seam;
                smoothSum.total += after.total;
                smoothSum.span += after.span;
            }
        }
        assert(nonzeroSmooth == (length <= 2 ? 0 : 16));
        std::printf("L=%d sums: seam %d -> %d, cyclic variation %d -> %d, span %d -> %d (%d/16 seams larger)\n",
                    length, rawSum.seam, smoothSum.seam, rawSum.total, smoothSum.total, rawSum.span, smoothSum.span,
                    largerSeams);
    }
}

void checkRefusals()
{
    const auto input = fixture(16);
    const auto witness = fixture(2);
    Pattern target = witness;
    const RandomV3Config config{};
    const RandomV3Config empty{{ScaleId::Ionian, 0, 1, 1, 60}, 20};
    for (const auto character : {CurveCharacter::Random, CurveCharacter::Smooth}) {
        assert(!generateRandomPatternV5(fixture(0), 1, config, RandomScope::All, character, target));
        assert(!generateRandomPatternV5(fixture(65), 1, config, RandomScope::CurveA, character, target));
        assert(!generateRandomPatternV5(input, 1, config, RandomScope::Count, character, target));
        assert(!generateRandomPatternV5(input, 1, empty, RandomScope::Keys, character, target));
        assert(equal(target, witness));
        assert(generateRandomPatternV5(input, 1, empty, RandomScope::CurveB, character, target));
        target = witness;
    }
    assert(!generateRandomPatternV5(input, 1, config, RandomScope::All, static_cast<CurveCharacter>(2), target));
    assert(equal(target, witness));

    CompositionOperation operation{{99, 1}, 1, 2};
    assert(prepareComposition(1, {compositionCounterMax - 1, 1}, operation) == CompositionResult::Ready);
    assert(operation.next.counter == compositionCounterMax);
    const auto last = operation;
    assert(prepareComposition(1, operation.next, operation) == CompositionResult::Exhausted);
    assert(operation.next.counter == last.next.counter && operation.derived == last.derived && operation.word == last.word);
}

void checkSavedPatterns(const char* path)
{
    std::ifstream saved(path);
    assert(saved.is_open());
    std::string text;
    unsigned count = 0;
    while (std::getline(saved, text)) {
        Pattern pattern, decoded;
        assert(decodePattern(text.c_str(), text.size(), pattern));
        char encoded[encodedSize + 1];
        encodePattern(pattern, encoded);
        assert(decodePattern(encoded, encodedSize, decoded) && equal(pattern, decoded));
        // Canonical B5 appends defaults to older payloads and keeps all fields already present.
        if (!text.empty()) assert(text.compare(2, text.size() - 2, encoded + 2, text.size() - 2) == 0);
        ++count;
    }
    assert(saved.eof() && count != 0 && count % memoryCount == 0);
    std::printf("fixture: %u stored pattern payloads validated (read only)\n", count);
}

} // namespace

int main(int argc, char** argv)
{
    measureFixtures();
    checkRefusals();
    for (int i = 1; i < argc; ++i) checkSavedPatterns(argv[i]);
    std::puts("B8-L PASS: V4 identity, V5 vectors, circular comparison, scopes, exact payloads and refusals");
}

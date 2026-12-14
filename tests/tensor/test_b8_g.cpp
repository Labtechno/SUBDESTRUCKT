#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV3.h"
#include "test_assertions.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

namespace {
bool samePattern(const Pattern& left, const Pattern& right)
{
    char a[encodedSize + 1], b[encodedSize + 1];
    encodePattern(left, a);
    encodePattern(right, b);
    return std::strcmp(a, b) == 0;
}

Pattern fixture(int length)
{
    Pattern p;
    p.length = static_cast<std::uint8_t>(length);
    p.curves[1].linear = true;
    for (int i = 0; i < stepCount; ++i) {
        p.steps[i] = 189;
        p.articulation[i] = {92, 67, true, 37};
        p.curves[0].original[i] = static_cast<std::uint16_t>(i * 600);
        p.curves[1].original[i] = static_cast<std::uint16_t>(65535 - i * 500);
    }
    return p;
}

void checkSpans(const Pattern& original, Pattern generated)
{
    assert(generated.length == original.length);
    assert(generated.curves[0].linear == original.curves[0].linear);
    assert(generated.curves[1].linear == original.curves[1].linear);
    for (int i = 0; i < original.length; ++i) {
        generated.steps[i] = original.steps[i];
        generated.curves[0].original[i] = original.curves[0].original[i];
        generated.curves[1].original[i] = original.curves[1].original[i];
        generated.articulation[i].tie = original.articulation[i].tie;
    }
    assert(samePattern(original, generated));
}

void generationChecks(std::uint64_t seed)
{
    for (const int length : {1, 16, 64}) {
        const Pattern original = fixture(length);
        Pattern defaultV3, legacy, generated;
        assert(generateRandomPatternV3(original, seed, {}, defaultV3));
        assert(generateRandomPattern(original, seed, randomProbeConfig, RandomGenerationVersion::V2, legacy));
        assert(samePattern(defaultV3, legacy));

        for (const auto config : {
            RandomV3Config{{ScaleId::Dorian, 1, 0, 127, 37}, 20},
            RandomV3Config{{ScaleId::MinorPentatonic, 0, 60, 63, 0}, 100},
            RandomV3Config{{ScaleId::WholeTone, 7, 67, 67, 100}, 100},
            RandomV3Config{{ScaleId::Ionian, 7, 127, 127, 100}, 0},
        }) {
            char text[randomConfigSize + 1];
            encodeRandomV3Config(config, text);
            RandomV3Config decoded;
            assert(decodeRandomV3Config(text, randomConfigSize, decoded));
            Pattern replay;
            assert(generateRandomPatternV3(original, seed, config, generated));
            assert(generateRandomPatternV3(original, seed, decoded, replay));
            assert(samePattern(generated, replay));
            checkSpans(original, generated);
            const auto& scale = scales[static_cast<int>(config.notes.scale)];
            int count = 0;
            for (int i = 0; i < length; ++i) {
                const int note = generated.steps[i] & 127;
                assert(note >= config.notes.lowestNote && note <= config.notes.highestNote);
                const int relative = (note + 12 - config.notes.root) % 12;
                bool admitted = false;
                for (int j = 0; j < scale.count; ++j) admitted |= scale.intervals[j] == relative;
                assert(admitted);
                const bool active = (generated.steps[i] & 128) != 0;
                const bool eligible = i + 1 < length && active && (generated.steps[i + 1] & 128);
                const bool tied = generated.articulation[i].tie;
                assert(eligible || !tied);
                if (config.tiePercent == 0) assert(!tied);
                if (config.tiePercent == 100) assert(tied == eligible);
                count += active;
                // Changes to pitch, activity and Tie leave both curve streams unchanged.
                for (int g = 0; g < curveCount; ++g)
                    assert(generated.curves[g].original[i] == legacy.curves[g].original[i]);
            }
            if (config.notes.densityPercent == 0) assert(count == 0);
            if (config.notes.densityPercent == 100) assert(count == length);
            if (length == 64 && config.notes.densityPercent == 37) assert(count > 0 && count < length);
        }
        const RandomV3Config empty{{ScaleId::Dorian, 1, 72, 72, 100}, 100};
        const Pattern before = generated;
        assert(!generateRandomPatternV3(original, seed, empty, generated));
        assert(samePattern(before, generated));
    }
}
} // namespace

int main()
{
    RandomV3Config config;
    char encoded[randomConfigSize + 1];
    encodeRandomV3Config(config, encoded);
    assert(std::strcmp(encoded, "304800003C14") == 0);
    for (const char* malformed : {"304800003C1Z", "483000003C14", "30480F003C14", "3048000C3C14", "304800006514"})
        assert(!decodeRandomV3Config(malformed, randomConfigSize, config));
    assert(!decodeRandomV3Config(encoded, randomConfigSize - 1, config));
    char after[randomConfigSize + 1];
    encodeRandomV3Config(config, after);
    assert(std::strcmp(encoded, after) == 0);

    CompositionOperation operation{};
    assert(prepareComposition(1, {0, 1}, operation) == CompositionResult::Ready);
    assert(operation.next.counter == 1);
    generationChecks(operation.derived);
    const auto initial = operation.derived;
    assert(prepareComposition(1, {compositionCounterMax, 1}, operation) == CompositionResult::Exhausted);
    assert(operation.derived == initial && operation.next.counter == 1);
    std::puts("B8-G PASS: V3 codec, MIDI/scale bounds, density/Tie extremes, V2 identity, masked fields, overflow");
}

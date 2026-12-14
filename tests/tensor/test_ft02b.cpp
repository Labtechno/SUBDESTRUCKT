#include "../re/TENSOR/AlterPatternV2.h"
#include "test_assertions.h"
#include <cstdio>
#include <cstring>

using namespace tensor;

static bool sameGate(const GateArticulation& a, const GateArticulation& b)
{
    return a.level == b.level && a.lengthPercent == b.lengthPercent &&
           a.tie == b.tie && a.probability == b.probability;
}

static bool equal(const Pattern& a, const Pattern& b)
{
    char left[encodedSize + 1], right[encodedSize + 1];
    encodePattern(a, left);
    encodePattern(b, right);
    return std::strcmp(left, right) == 0;
}

int main()
{
    for (const auto length : {1, 2, 16, 64}) {
        Pattern source;
        source.length = static_cast<std::uint8_t>(length);
        source.curves[1].linear = true;
        for (int step = 0; step < stepCount; ++step) {
            source.steps[step] = (step % 4 == 3 ? 0 : 128) | 60;
            source.articulation[step].tie = step + 1 < length && step % 4 == 0;
            source.articulation[step].probability = static_cast<std::uint8_t>(step + 17);
            source.curves[1].original[step] = static_cast<std::uint16_t>(curveMax - step * 917);
        }
        for (const auto mode : {AlterMode::Musical, AlterMode::Free}) {
            for (const auto scope : {RandomScope::All, RandomScope::Keys, RandomScope::Gate,
                                     RandomScope::CurveA, RandomScope::CurveB}) {
                for (const auto amount : {0u, 1u, 25u, 100u}) {
                    Pattern candidate = source, repeat = source, decoded;
                    CompositionState next{10, 1}, again{10, 1};
                    const RandomV3Config config{};
                    const auto result = alterPatternV2(source, encodedSize, 5, {10, 1}, config, scope,
                        mode, CurveCharacter::Smooth, amount, candidate, next);
                    assert(result == alterPatternV2(source, encodedSize, 5, {10, 1}, config, scope,
                        mode, CurveCharacter::Smooth, amount, repeat, again));
                    assert(equal(candidate, repeat) && next.counter == again.counter);
                    assert(candidate.length == length && !candidate.curves[0].linear && candidate.curves[1].linear);
                    char encoded[encodedSize + 1];
                    encodePattern(candidate, encoded);
                    assert(decodePattern(encoded, encodedSize, decoded) && equal(decoded, candidate));
                    unsigned changed = 0, active = 0;
                    for (int step = 0; step < stepCount; ++step) {
                        const int note = candidate.steps[step] & 127;
                        const bool pitch = note != (source.steps[step] & 127);
                        const bool gate = ((source.steps[step] ^ candidate.steps[step]) & 128) ||
                            !sameGate(source.articulation[step], candidate.articulation[step]);
                        const int a = int(candidate.curves[0].original[step]) - source.curves[0].original[step];
                        const int b = int(candidate.curves[1].original[step]) - source.curves[1].original[step];
                        assert(std::abs(a) <= alterCurveRadius && std::abs(b) <= alterCurveRadius);
                        assert(source.articulation[step].probability == candidate.articulation[step].probability);
                        if (step >= length) { assert(!(pitch || gate || a || b)); continue; }
                        if (candidate.articulation[step].tie)
                            assert(step + 1 < length && (candidate.steps[step] & 128) &&
                                   (candidate.steps[step + 1] & 128));
                        if (source.steps[step] & 128) ++active;
                        else assert(!pitch);
                        if (pitch) assert(note >= config.notes.lowestNote && note <= config.notes.highestNote);
                        if (scope != RandomScope::All) {
                            assert(!pitch || scope == RandomScope::Keys);
                            assert(!gate || scope == RandomScope::Gate);
                            assert(!a || scope == RandomScope::CurveA);
                            assert(!b || scope == RandomScope::CurveB);
                        }
                        if (pitch || gate || a || b) ++changed;
                    }
                    const unsigned population = scope == RandomScope::Keys ? active : length;
                    assert(changed <= (population * amount + 99) / 100);
                    if (scope != RandomScope::Gate) assert(changed == (population * amount + 99) / 100);
                    assert((result == AlterResult::Changed) == (changed != 0));
                    assert(next.counter == (changed ? 11u : 10u));
                }
            }
        }
    }

    Pattern source, candidate;
    source.length = 2;
    source.steps[0] = source.steps[1] = 128 | 60;
    source.articulation[0].tie = true;
    RandomV3Config config{};
    config.notes.densityPercent = config.tiePercent = 0;
    for (unsigned seed = 0; seed < 64; ++seed) {
        auto probe = source;
        assert(alterGateStep(probe, 1, config, AlterMode::Musical, alterStream(seed, 1, 2)));
        assert(probe.steps[1] & 128);
        assert(probe.articulation[0].tie);
        assert(!sameGate(probe.articulation[1], source.articulation[1]));
    }
    CompositionState next{10, 1};
    assert(alterPatternV2(source, 0, 5, next, config, RandomScope::All, AlterMode::Musical,
        CurveCharacter::Random, 100, candidate, next) == AlterResult::NoChange);
    assert(alterPatternV2(source, legacySize, 5, next, config, RandomScope::CurveA, AlterMode::Musical,
        CurveCharacter::Random, 100, candidate, next) == AlterResult::NoChange);
    config.notes.lowestNote = config.notes.highestNote = 61;
    assert(alterPatternV2(source, encodedSize, 5, next, config, RandomScope::Keys, AlterMode::Musical,
        CurveCharacter::Random, 100, candidate, next) == AlterResult::NoChange);
    assert(alterPatternV2(source, encodedSize, 5, next, config, RandomScope::Keys, AlterMode::Free,
        CurveCharacter::Random, 100, candidate, next) == AlterResult::Changed);
    assert(candidate.steps[0] == (128 | 61) && candidate.steps[1] == (128 | 61));
    assert(alterPatternV2(source, encodedSize, 5, {compositionCounterMax, 1}, config, RandomScope::All,
        AlterMode::Free, CurveCharacter::Random, 100, candidate, next) == AlterResult::Exhausted);
    std::puts("FT-02B PASS: 160 scope cases, deterministic quota, bounds, Tie, FREE and no-op");
}

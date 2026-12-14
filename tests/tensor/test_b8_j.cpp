#include "../re/TENSOR/AlterPatternV1.h"
#include "test_assertions.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

namespace {
constexpr RandomPatternConfig notes{ScaleId::Ionian, 0, 60, 64, 0};
constexpr int target = 2;

bool equal(const Pattern& a, const Pattern& b)
{
    char left[encodedSize + 1], right[encodedSize + 1];
    encodePattern(a, left);
    encodePattern(b, right);
    return std::strcmp(left, right) == 0;
}

void amounts()
{
    constexpr unsigned percentages[]{0, 1, 25, 50, 99, 100};
    constexpr unsigned populations[]{0, 1, 2, 3, 16};
    constexpr unsigned counts[][6]{{0,0,0,0,0,0}, {0,1,1,1,1,1}, {0,1,1,1,2,2},
                                  {0,1,1,2,3,3}, {0,1,4,8,16,16}};
    for (unsigned row = 0; row < 5; ++row) {
        Pattern source;
        source.length = 33;
        for (int step = 0; step < stepCount; ++step) {
            const bool mutableStep = step % 2 != 0 && step < 2 * static_cast<int>(populations[row]);
            // Others include active MIDI 90 (outside reach), Rest, and masked notes.
            source.steps[step] = static_cast<std::uint8_t>(mutableStep || step >= source.length ?
                128 + 62 : step % 4 == 0 ? 128 + 90 : 60);
            source.articulation[step] = {97, 44, step % 3 == 0, 37};
            source.curves[0].original[step] = static_cast<std::uint16_t>(step * 831);
            source.curves[1].original[step] = static_cast<std::uint16_t>(65535 - step * 500);
        }
        for (unsigned col = 0; col < 6; ++col) {
            for (const std::uint64_t counter : {0u, 11u, 1234u}) {
                Pattern candidate = source;
                candidate.steps[0] = 1;
                const auto untouched = candidate;
                CompositionState next{99, 1};
                const unsigned expected = counts[row][col];
                const auto result = alterKeysV1(source, 1, {counter, 1}, notes, percentages[col], candidate, next);
                if (!expected) {
                    assert(result == AlterResult::NoChange && equal(candidate, untouched) && next.counter == 99);
                    continue;
                }
                assert(result == AlterResult::Changed && next.counter == counter + 1 && next.version == 1);
                Pattern repeated;
                CompositionState repeatedState{};
                assert(alterKeysV1(source, 1, {counter, 1}, notes, percentages[col], repeated, repeatedState) == result);
                assert(equal(candidate, repeated) && repeatedState.counter == next.counter);
                unsigned changed = 0;
                for (int step = 0; step < stepCount; ++step) {
                    if (candidate.steps[step] == source.steps[step]) continue;
                    assert(step < source.length && source.steps[step] == 128 + 62);
                    assert(candidate.steps[step] == 128 + 60 || candidate.steps[step] == 128 + 64);
                    ++changed;
                    candidate.steps[step] = source.steps[step];
                }
                assert(changed == expected && equal(candidate, source));
            }
        }
    }
    std::puts("B8-J PASS: 90 Amount cases, quotas, distinct steps, refusals, exact preservation");
}

Pattern phrase()
{
    Pattern p;
    p.length = 3;
    p.steps[0] = 128 + 60;
    p.steps[1] = 128 + 64;
    p.steps[2] = 62;
    p.articulation[0] = {100, 31, true, 100};
    p.articulation[1] = {100, 31, false, 100};
    for (int c = 0; c < curveCount; ++c) {
        for (int step = 0; step < 3; ++step)
            p.curves[c].original[step] = static_cast<std::uint16_t>(4000 + c * 2000 + step * 10000);
    }
    return p;
}

void playback(MusicalPolicy policy, int editBatch)
{
    const auto original = phrase();
    Pattern edited;
    CompositionState next{};
    assert(alterKeysV1(original, 1, {11, 1}, notes, 100, edited, next) == AlterResult::Changed);
    assert(next.counter == 12);
    Sequencer running(48000), witness(48000);
    for (auto* seq : {&running, &witness}) {
        seq->setPolicy(policy);
        seq->setGeneration(1, true);
        seq->patterns[target] = original;
        seq->request(target);
    }
    Transport host;
    host.tempo = 112.5; // Exactly 100 batches per step at 1/16, 48 kHz.
    double pitch = 0;
    for (int n = 0; n < 640; ++n) {
        // Model only the pattern value delivered by Reason, never its Undo mechanism.
        if (n == editBatch) running.patterns[target] = edited;
        const auto cv = running.render(host, n == 0, false);
        const auto control = witness.render(host, n == 0, false);
        const int cycleStart = n / 300 * 300;
        const int phase = n % 300;
        const int step = phase / 100;
        const auto& captured = cycleStart >= editBatch ? edited : original;
        if (step < 2) pitch = (captured.steps[step] & 127) / 127.0;
        assert(cv.pitch == pitch && cv.gate == (phase < 132 ? 100 / 127.0 : 0));
        assert(cv.gate == control.gate && running.running && running.localRun);
        assert(running.step == step && running.playPattern == target && running.next == -1);
        for (int c = 0; c < curveCount; ++c)
            assert(std::isfinite(cv.curves[c]) && cv.curves[c] == control.curves[c]);
        for (int d = 0; d < static_cast<int>(RandomDomain::Count); ++d) {
            const auto domain = static_cast<RandomDomain>(d);
            assert(running.random().state(domain) == witness.random().state(domain));
            assert(running.random().count(domain) == witness.random().count(domain));
        }
    }
    for (int i = 0; i < memoryCount; ++i) {
        if (i != target) assert(equal(running.patterns[i], witness.patterns[i]));
    }
}

void offTargetRandomness(MusicalPolicy policy)
{
    Sequencer running(48000), witness(48000);
    auto playing = phrase();
    playing.articulation[0].probability = 37;
    for (auto* seq : {&running, &witness}) {
        seq->setPolicy(policy);
        seq->setGeneration(1, true);
        seq->setMutation({true, 100, 2, 0, ScaleId::Ionian, Distribution::Near});
        for (int c = 0; c < curveCount; ++c)
            seq->setCurveGeneration(c, {true, 100, 45, 4, false, 100});
        seq->patterns[0] = playing;
        seq->patterns[target] = phrase();
    }
    Transport host;
    host.tempo = 112.5;
    for (int n = 0; n < 3600; ++n) {
        if (n == 45) {
            Pattern candidate;
            CompositionState next{};
            assert(alterKeysV1(running.patterns[target], 1, {11, 1}, notes, 100, candidate, next) ==
                   AlterResult::Changed);
            running.patterns[target] = candidate;
        }
        const auto a = running.render(host, n == 0, false);
        const auto b = witness.render(host, n == 0, false);
        assert(running.running && running.playPattern == 0 && running.next == -1);
        assert(a.pitch == b.pitch && a.gate == b.gate);
        for (int c = 0; c < curveCount; ++c)
            assert(a.curves[c] == b.curves[c] && running.drift(c).drift() == witness.drift(c).drift());
        for (int d = 0; d < static_cast<int>(RandomDomain::Count); ++d) {
            const auto domain = static_cast<RandomDomain>(d);
            assert(running.random().state(domain) == witness.random().state(domain));
            assert(running.random().count(domain) == witness.random().count(domain));
        }
    }
    for (auto d : {RandomDomain::Gate, RandomDomain::Pitch, RandomDomain::CurveA, RandomDomain::CurveB})
        assert(running.random().count(d) > 0);
    assert(running.random().count(RandomDomain::Composition) == 0);
}
}

int main()
{
    amounts();
    for (const auto policy : {MusicalPolicy::Legacy, MusicalPolicy::LogicalV1}) {
        for (const int at : {45, 99, 100, 299, 300}) playback(policy, at);
        offTargetRandomness(policy);
        std::printf("%s PASS: live Tie retention, boundary, Rest, unchanged Gate/curves and RNG state\n",
                    policy == MusicalPolicy::Legacy ? "Legacy" : "Logical V1");
    }
}

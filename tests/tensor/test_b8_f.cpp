#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV2.h"
#include "test_assertions.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

namespace {
constexpr MusicalPolicy policies[]{MusicalPolicy::Legacy, MusicalPolicy::LogicalV1};
constexpr int target = 2;

struct Document {
    Pattern pattern;
    CompositionState state;
};

bool samePattern(const Pattern& a, const Pattern& b)
{
    char left[encodedSize + 1], right[encodedSize + 1];
    encodePattern(a, left);
    encodePattern(b, right);
    return std::memcmp(left, right, sizeof left) == 0;
}

Document randomEdit(const Document& original)
{
    CompositionOperation operation{};
    assert(prepareComposition(1, original.state, operation) == CompositionResult::Ready);
    Pattern candidate;
    assert(generateRandomPattern(original.pattern, operation.derived, randomProbeConfig,
                                 RandomGenerationVersion::V2, candidate));
    char pattern[encodedSize + 1], state[compositionStateSize + 1];
    encodePattern(candidate, pattern);
    encodeComposition(operation.next, state);
    Document decoded{};
    assert(decodePattern(pattern, encodedSize, decoded.pattern));
    assert(decodeComposition(state, compositionStateSize, decoded.state));
    assert(decoded.state.counter == original.state.counter + 1 && decoded.state.version == 1);
    assert(samePattern(candidate, decoded.pattern));
    return decoded;
}

Pattern fixture()
{
    Pattern pattern;
    pattern.length = 3;
    for (int i = 0; i < pattern.length; ++i) {
        pattern.steps[i] = static_cast<std::uint8_t>(128 | (60 + i));
        pattern.curves[0].original[i] = static_cast<std::uint16_t>(4000 + i * 10000);
        pattern.curves[1].original[i] = static_cast<std::uint16_t>(6000 + i * 10000);
        pattern.articulation[i] = {100, static_cast<std::uint8_t>(i == 2 ? 1 : 31), false, 100};
    }
    return pattern;
}

Transport grid()
{
    Transport transport;
    transport.tempo = 112.5; // 100 batches per 1/16 at 48 kHz.
    return transport;
}

void valid(Output o)
{
    assert(std::isfinite(o.pitch) && o.pitch >= 0 && o.pitch <= 1);
    assert(std::isfinite(o.gate) && o.gate >= 0 && o.gate <= 1);
    for (const double cv : o.curves) assert(std::isfinite(cv) && cv >= -1 && cv <= 1);
}

void replayAndCompare(MusicalPolicy policy)
{
    Sequencer tested(48000), control(48000);
    auto playing = fixture();
    for (int i = 0; i < playing.length; ++i) playing.articulation[i].probability = 37;
    for (auto* seq : {&tested, &control}) {
        seq->setPolicy(policy);
        seq->setGeneration(1, true);
        seq->setMutation({true, 100, 2, 0, ScaleId::Ionian, Distribution::Near});
        for (int group = 0; group < curveCount; ++group)
            seq->setCurveGeneration(group, {true, 100, 45, 4, false, 100});
        seq->patterns[0] = seq->patterns[7] = playing;
    }
    const Document before{tested.patterns[target], {2, 1}};
    const auto transport = grid();
    auto doc = before;
    Document committed{};
    for (int n = 0; n < 7200; ++n) {
        if (n == 1) {
            tested.request(7);
            control.request(7);
        }
        if (n == 40) {
            assert(tested.localRun && tested.next == 7 && tested.playPattern == 0);
            committed = doc = randomEdit(doc);
            assert(doc.state.counter == 3);
            tested.patterns[target] = doc.pattern;
        }
        if (n == 140) {
            // Feed the native engine the value that host Undo would deliver.
            doc = before;
            tested.patterns[target] = doc.pattern;
            assert(doc.state.counter == 2 && samePattern(before.pattern, doc.pattern));
        }
        if (n == 240) {
            doc = committed; // Replay the pair that host Redo would deliver.
            tested.patterns[target] = doc.pattern;
            assert(doc.state.counter == 3 && !samePattern(before.pattern, doc.pattern));
        }
        if (n == 340) {
            doc = before;
            tested.patterns[target] = doc.pattern;
        }
        if (n == 440) {
            doc = randomEdit(doc);
            assert(doc.state.counter == committed.state.counter &&
                   samePattern(doc.pattern, committed.pattern));
            tested.patterns[target] = doc.pattern;
        }
        const auto a = tested.render(transport, n == 0, false);
        const auto b = control.render(transport, n == 0, false);
        valid(a);
        assert(tested.localRun && tested.running && tested.step == control.step &&
               tested.playPattern == control.playPattern && tested.next == control.next);
        if (n == 40) assert(tested.next == 7);
        assert(a.pitch == b.pitch && a.gate == b.gate);
        for (int group = 0; group < curveCount; ++group)
            assert(a.curves[group] == b.curves[group] && tested.drift(group).drift() == control.drift(group).drift());
        for (int i = 0; i < static_cast<int>(RandomDomain::Count); ++i) {
            const auto domain = static_cast<RandomDomain>(i);
            assert(tested.random().state(domain) == control.random().state(domain) &&
                   tested.random().count(domain) == control.random().count(domain));
        }
    }
    for (int i = 0; i < memoryCount; ++i) {
        if (i != target) assert(samePattern(tested.patterns[i], control.patterns[i]));
    }
    for (auto domain : {RandomDomain::Gate, RandomDomain::Pitch, RandomDomain::CurveA, RandomDomain::CurveB})
        assert(tested.random().count(domain) > 0);
    assert(tested.random().count(RandomDomain::Composition) == 0);
    assert(tested.render(transport, true, false).gate == 0);
}

void activeEdit(MusicalPolicy policy, int editBatch)
{
    const auto before = randomEdit({fixture(), {1, 1}});
    const auto after = randomEdit(before);
    Sequencer tested(48000);
    tested.setPolicy(policy);
    tested.patterns[target] = before.pattern;
    tested.request(target);
    const int firstNewVisit = (editBatch + 99) / 100;
    double pitch = 0;
    for (int n = 0; n < 650; ++n) {
        if (n == editBatch) tested.patterns[target] = after.pattern;
        const int visit = n / 100;
        const int step = visit % 3;
        const auto& p = visit < firstNewVisit ? before.pattern : after.pattern;
        const auto note = p.steps[step];
        const bool active = note >= 128;
        const auto output = tested.render(grid(), n == 0, false);
        valid(output);
        assert(tested.playPattern == target && tested.next == -1 && tested.localRun && tested.step == step);
        if (n % 100 == 0 && active) pitch = (note & 127) / 127.0;
        const int width = p.articulation[step].lengthPercent + 1;
        assert(output.pitch == pitch && output.gate == ((active && n % 100 < width) ? 100 / 127.0 : 0));
        for (int g = 0; g < curveCount; ++g) assert(output.curves[g] == p.curves[g].value(step));
    }
}

void engagedTie(MusicalPolicy policy)
{
    const auto before = randomEdit({fixture(), {5, 1}});
    const auto after = randomEdit(before);
    assert(before.pattern.articulation[1].tie && before.pattern.steps[2] == (128 | 71));
    for (int i = 0; i < 3; ++i) assert(after.pattern.steps[i] < 128);
    Sequencer tested(48000);
    tested.setPolicy(policy);
    tested.patterns[target] = before.pattern;
    tested.request(target);
    for (int n = 0; n < 450; ++n) {
        if (n == 130) tested.patterns[target] = after.pattern;
        const auto o = tested.render(grid(), n == 0, false);
        valid(o);
        if (n >= 100 && n < 200) {
            assert(o.pitch == 69 / 127.0 && o.gate == 100 / 127.0);
            assert(o.curves[0] == before.pattern.curves[0].value(1));
        }
        if (n >= 200) {
            assert(o.pitch == 71 / 127.0);
            assert(o.gate == (n < 202 ? 100 / 127.0 : 0));
            for (int g = 0; g < curveCount; ++g)
                assert(o.curves[g] == after.pattern.curves[g].value(n / 100 % 3));
        }
    }
}
} // namespace

int main()
{
    for (const auto policy : policies) {
        replayAndCompare(policy);
        for (const auto batch : {45, 99, 100, 299, 300}) activeEdit(policy, batch);
        engagedTie(policy);
        std::printf("%s PASS: paired RNG, pending NEXT, step/wrap, engaged Tie, CV ranges\n",
                    policy == MusicalPolicy::Legacy ? "Legacy" : "Logical V1");
    }
}

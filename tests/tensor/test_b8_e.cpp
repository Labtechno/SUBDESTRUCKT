#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV2.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

using namespace tensor;

namespace {
constexpr int batchesPerStep = 100;
constexpr int attackBit = 128;
constexpr MusicalPolicy policies[]{MusicalPolicy::Legacy, MusicalPolicy::LogicalV1};

void check(bool valid, const char* scenario, const char* signal, int batch)
{
    if (valid) return;
    std::fprintf(stderr, "%s: %s at batch %d\n", scenario, signal, batch);
    std::exit(1);
}

void near(double actual, double expected, const char* scenario, const char* signal, int batch)
{
    if (std::abs(actual - expected) <= 1e-8) return;
    std::fprintf(stderr, "expected %.12f, actual %.12f\n", expected, actual);
    check(false, scenario, signal, batch);
}

Pattern fixture(std::initializer_list<int> notes, unsigned ties)
{
    Pattern pattern;
    pattern.length = static_cast<std::uint8_t>(notes.size());
    pattern.curves[1].linear = true;
    int i = 0;
    for (int note : notes) {
        pattern.steps[i] = static_cast<std::uint8_t>(note < 0 ? -note : attackBit | note);
        pattern.articulation[i] = {static_cast<std::uint8_t>(80 + i % 20), 50, (ties & (1u << i)) != 0, 100};
        pattern.curves[0].original[i] = static_cast<std::uint16_t>(12000 + 5000 * i);
        pattern.curves[1].original[i] = static_cast<std::uint16_t>(58000 - 9000 * i);
        ++i;
    }
    return pattern;
}

Pattern generate(const Pattern& source, std::uint64_t counter)
{
    CompositionOperation operation{};
    Pattern pattern;
    check(prepareComposition(1, {counter, 1}, operation) == CompositionResult::Ready,
          "F6", "composition", 0);
    check(generateRandomPattern(source, operation.derived, randomProbeConfig, RandomGenerationVersion::V2, pattern),
          "F6", "generation", 0);
    check(!pattern.articulation[pattern.length - 1].tie, "L1/L2", "no circular Tie", pattern.length);
    return pattern;
}

void observe(const char* id, const Pattern& pattern, MusicalPolicy policy)
{
    Sequencer seq(48000);
    seq.setPolicy(policy);
    seq.patterns[2] = pattern;
    seq.request(2);
    seq.setCurveGeneration(0, {false, 0, 0, 4, true, 80});
    seq.setCurveGeneration(1, {false, 0, 0, 4, false, 60});
    Transport transport;
    transport.tempo = 112.5;
    double pitch = 0;
    double onsetLevel = 0;
    bool continued = false;
    bool accepted = false;
    bool high = false;
    int attacks = 0;
    for (int n = 0; n < (2 * pattern.length + 1) * batchesPerStep; ++n) {
        const int step = n / batchesPerStep % pattern.length;
        const int elapsed = n % batchesPerStep;
        const int following = (step + 1) % pattern.length;
        const auto articulation = pattern.articulation[step];
        const bool active = (pattern.steps[step] & attackBit) != 0;
        if (elapsed == 0) {
            if (!continued) {
                accepted = active && articulation.probability == 100;
                onsetLevel = articulation.level / 127.0;
            }
            if (active && accepted) pitch = (pattern.steps[step] & 127) / 127.0;
            continued = active && articulation.tie;
        }
        const auto output = seq.render(transport, n == 0, false);
        check(seq.step == step && seq.playPattern == 2, id, "memory/step", n);
        near(output.pitch, pitch, id, "Pitch", n);
        const int width = articulation.lengthPercent * batchesPerStep / 100 + 1;
        const double gate = active && accepted && (continued || elapsed < width) ? onsetLevel : 0;
        near(output.gate, gate, id, "Gate", n);
        if (output.gate > 0 && !high) ++attacks;
        high = output.gate > 0;
        if (n >= 10) {
            const auto& a = pattern.curves[0];
            const auto& b = pattern.curves[1];
            const double blend = b.linear ? (b.value(following) - b.value(step)) * elapsed / batchesPerStep : 0;
            near(output.curves[0], (2 * a.value(step) - 1) * .8, id, "Curve A", n);
            near(output.curves[1], (b.value(step) + blend) * .6, id, "Curve B", n);
        }
    }
    near(seq.render(transport, true, false).gate, 0, id, "local STOP", -1);
    std::printf("%s %s PASS, Length=%u, fronts=%d\n", id,
                policy == MusicalPolicy::Legacy ? "Legacy" : "Logical", unsigned(pattern.length), attacks);
}

void highGate(MusicalPolicy policy, int percent, int expected)
{
    Sequencer seq(48000);
    seq.setPolicy(policy);
    auto& pattern = seq.patterns[0];
    pattern.length = 64;
    for (int i = 0; i < 64; ++i) {
        pattern.steps[i] = attackBit | 60;
        pattern.articulation[i].lengthPercent = static_cast<std::uint8_t>(percent);
    }
    Transport transport;
    bool high = false;
    int attacks = 0;
    int lastEdge = -2;
    for (int n = 0; n < 6000; ++n) {
        const bool next = seq.render(transport, n == 0, false).gate > 0;
        if (next != high) {
            check(n - lastEdge >= 2, "L3", "minimum ON/OFF time", n);
            lastEdge = n;
            if (next) ++attacks;
        }
        high = next;
    }
    near(attacks, expected, "L3", "high-length attacks", percent);
    std::printf("L3 %s PASS, %d%%: %d/64 fronts\n",
                policy == MusicalPolicy::Legacy ? "Legacy" : "Logical", percent, attacks);
}

void isolation(Pattern pattern, MusicalPolicy policy)
{
    Sequencer a(48000), b(48000);
    for (int step = 0; step < pattern.length; ++step) pattern.articulation[step].probability = 37;
    for (auto* seq : {&a, &b}) {
        seq->setPolicy(policy);
        seq->setGeneration(1, true);
        seq->setMutation({true, 100, 2, 0, ScaleId::Ionian, Distribution::Near});
        for (int group = 0; group < 2; ++group) seq->setCurveGeneration(group, {true, 100, 45, 4, false, 100});
        seq->patterns[0] = pattern;
    }
    Transport transport;
    for (int n = 0; n < 36000; ++n) {
        if (n == 500) {
            // Generate in a documentary candidate only, without writing a played memory.
            const auto candidate = generate(pattern, 3);
            check(candidate.length == pattern.length, "N9", "candidate", n);
        }
        const auto outA = a.render(transport, n == 0, false);
        const auto outB = b.render(transport, n == 0, false);
        check(outA.pitch == outB.pitch && outA.gate == outB.gate, "N9", "Pitch/Gate", n);
        for (int group = 0; group < 2; ++group)
            check(outA.curves[group] == outB.curves[group] && a.drift(group).drift() == b.drift(group).drift(),
                  "N9", "Curve/Drift", n);
        for (int i = 0; i < static_cast<int>(RandomDomain::Count); ++i) {
            const auto domain = static_cast<RandomDomain>(i);
            check(a.random().count(domain) == b.random().count(domain) &&
                  a.random().state(domain) == b.random().state(domain), "N9", "RNG state/count", n);
        }
    }
    for (auto domain : {RandomDomain::Gate, RandomDomain::Pitch, RandomDomain::CurveA, RandomDomain::CurveB})
        check(a.random().count(domain) > 0, "N9", "runtime stream exercised", 36000);
    check(a.random().count(RandomDomain::Composition) == 0, "N9", "runtime Composition unused", 36000);
    std::printf("N9 %s PASS, four runtime streams exercised, 36000 batches\n",
                policy == MusicalPolicy::Legacy ? "Legacy" : "Logical");
}
} // namespace

int main()
{
    const auto f6 = generate(fixture({60, 64, 67}, 0), 0);
    check(f6.steps[0] == 52 && f6.steps[1] == (attackBit | 72) && f6.steps[2] == (attackBit | 59) &&
          f6.articulation[1].tie, "F6", "reference Rest/Active/Tie", 0);
    auto rejectedPhrase = fixture({60, 64, 67}, 1);
    rejectedPhrase.articulation[0].probability = 0;
    auto longPattern = fixture({60, 64, 67}, 0);
    longPattern.length = 64;
    for (const auto policy : policies) {
        observe("F1", fixture({60, 64, 67}, 0), policy);
        observe("F2", fixture({60, 64}, 1), policy);
        observe("F3", fixture({60, 64, 67}, 3), policy);
        observe("F4", fixture({60, -64, 67, -69}, 0), policy);
        observe("F5", fixture({60, -64, 67}, 0), policy);
        observe("F6", f6, policy);
        observe("L1", generate(fixture({60}, 0), 1), policy);
        observe("L2", generate(longPattern, 1), policy);
        observe("L4 rejected phrase", rejectedPhrase, policy);
        highGate(policy, 98, policy == MusicalPolicy::Legacy ? 49 : 64);
        highGate(policy, 99, policy == MusicalPolicy::Legacy ? 32 : 64);
        isolation(f6, policy);
    }
}

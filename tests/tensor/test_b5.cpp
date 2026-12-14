#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <string>

using namespace tensor;

static void vectorsAndDomains()
{
    Pcg32 pcg;
    pcg.seed(42, 54);
    const std::uint32_t published[]{0xa15c02b7u, 0x7b47f409u, 0xba1d3330u,
                                  0x83d2f293u, 0xbfa4784bu, 0xcbed606eu};
    for (auto word : published) assert(pcg.next() == word);
    // Independent integer reference calculation, frozen as a B5 contract.
    const std::uint32_t gate[]{0x80941f58u, 0x5bb01e12u, 0x7237ac0du, 0xbe63b39eu,
        0xfa5696b1u, 0x791ba6c6u, 0x191fe5bau, 0x8abb754fu, 0x879e0645u,
        0xa565df5au, 0xfc3eee0fu, 0xb08c2479u, 0x8adaca1eu, 0xa4af3f21u,
        0x4fe1f98fu, 0x7b3abd25u};
    RandomDomains rng;
    for (auto word : gate) assert(rng.next(RandomDomain::Gate) == word);
    assert(rng.count(RandomDomain::Gate) == 16);
    for (int d = 1; d < randomDomainCount; ++d)
        assert(rng.count(static_cast<RandomDomain>(d)) == 0);
    const std::uint32_t first[]{0x478241fbu, 0x491940adu, 0x78dd7fa3u, 0x710e8fd5u, 0xc9d392a6u};
    rng.reset(UINT32_MAX);
    for (int d = 0; d < historicalRandomDomainCount; ++d) // Frozen B5 words; C/D: test_beta05.
        assert(rng.next(static_cast<RandomDomain>(d)) == first[d]);
    RandomDomains reference(17);
    rng.reset(17);
    for (int i = 0; i < 1000; ++i) {
        rng.next(RandomDomain::Composition);
        rng.next(RandomDomain::CurveA);
        assert(rng.next(RandomDomain::Gate) == reference.next(RandomDomain::Gate));
    }
    for (int i = 0; i < 1000; ++i) {
        assert(!rng.gate(0));
        assert(rng.gate(100));
    }
    assert(rng.count(RandomDomain::Gate) == 1000);
}

static void storage()
{
    static_assert(encodedSize == 1030 && b3Size == 902, "Versioned storage contract");
    for (int memory = 0; memory < memoryCount; ++memory) {
        Pattern original;
        original.length = static_cast<unsigned char>(memory + 1);
        for (int i = 0; i < stepCount; ++i) {
            original.steps[i] = static_cast<unsigned char>(i * 37 + memory);
            original.articulation[i] = {static_cast<unsigned char>(1 + i * 2),
                static_cast<unsigned char>(1 + i % 99), i % 3 == 0,
                static_cast<unsigned char>((i * 19 + memory) % 101)};
            for (int c = 0; c < 2; ++c) {
                original.curves[c].linear = ((memory + c) % 2) != 0;
                original.curves[c].original[i] = static_cast<unsigned short>(i * 947 + c * 3000);
            }
        }
        char encoded[encodedSize + 1], second[encodedSize + 1];
        encodePattern(original, encoded);
        Pattern decoded;
        assert(decodePattern(encoded, encodedSize, decoded));
        encodePattern(decoded, second);
        assert(std::memcmp(encoded, second, sizeof(encoded)) == 0);
        for (int v : {1, 2, 3}) {
            encoded[1] = static_cast<char>('0' + v);
            assert(decodePattern(encoded, v == 1 ? legacySize : v == 2 ? b2Size : b3Size, decoded));
            assert(decoded.length == original.length);
            assert(std::memcmp(decoded.steps, original.steps, sizeof(decoded.steps)) == 0);
            for (int i = 0; i < stepCount; ++i) {
                assert(decoded.articulation[i].probability == 100);
                if (v == 3) {
                    assert(decoded.articulation[i].tie == original.articulation[i].tie);
                    assert(decoded.articulation[i].level == original.articulation[i].level);
                    assert(decoded.articulation[i].lengthPercent == original.articulation[i].lengthPercent);
                }
                if (v > 1) for (int c = 0; c < 2; ++c) {
                    assert(decoded.curves[c].linear == original.curves[c].linear);
                    assert(decoded.curves[c].original[i] == original.curves[c].original[i]);
                }
            }
        }
        encoded[1] = '5';
        assert(decodePattern(encoded, encodedSize, decoded));
        encodePattern(decoded, second);
        encoded[b3Size] = 'F'; // Probability >100: reject without replacing the live data.
        assert(!decodePattern(encoded, encodedSize, decoded));
        char untouched[encodedSize + 1];
        encodePattern(decoded, untouched);
        assert(std::memcmp(second, untouched, sizeof(second)) == 0);
        for (int i = 0; i < 16; ++i) {
            encoded[b3Size] = "0123456789ABCDEF"[i];
            encoded[b3Size + 1] = 'Z';
            assert(!decodePattern(encoded, encodedSize, decoded));
        }
    }
}

static Output nextVisit(Sequencer& s, const Transport& t)
{
    const int step = s.step;
    double previous = s.stepFraction();
    for (int b = 0; b < 2000000; ++b) {
        const auto out = s.render(t, false, false);
        const double phase = s.stepFraction();
        if (s.step != step || phase < previous) return out;
        previous = phase;
    }
    assert(false && "No next musical visit");
    return {};
}

static void single(Sequencer& s, int percent)
{
    auto& p = s.patterns[0];
    p.length = 1;
    p.steps[0] = 188;
    p.articulation[0].probability = static_cast<unsigned char>(percent);
    p.articulation[0].lengthPercent = 1;
}

static std::string decisions(Sequencer& s, const Transport& t, int count)
{
    const auto before = s.random().count(RandomDomain::Gate);
    std::string result;
    for (int b = 0; result.size() < static_cast<std::size_t>(count); ++b) {
        assert(b < 2000000);
        const auto previous = s.random().count(RandomDomain::Gate);
        const auto out = s.render(t, false, false);
        const auto current = s.random().count(RandomDomain::Gate);
        assert(current == previous || current == previous + 1);
        if (current != previous) result += out.gate > 0 ? '1' : '0';
    }
    assert(s.random().count(RandomDomain::Gate) == before + count);
    for (int d = 1; d < randomDomainCount; ++d)
        assert(s.random().count(static_cast<RandomDomain>(d)) == 0);
    return result;
}

static void resetModesAndRates()
{
    const std::string golden = "0110011000000011110110111011010010111010001111010011001100110110";
    for (double rate : {44100, 48000, 96000}) for (double tempo : {20, 123, 721}) {
        Sequencer s(rate);
        single(s, 50);
        Transport t;
        t.tempo = tempo;
        // Start on a Rest so the first admissible attack is captured below.
        s.patterns[0].steps[0] = 60;
        s.render(t, true, false);
        s.patterns[0].steps[0] = 188;
        assert(decisions(s, t, 64) == golden);
        for (int b = 0; b < 10; ++b) s.render(t, false, false);
        s.render(t, false, true);
        assert(s.random().count(RandomDomain::Gate) == 0);
        assert(decisions(s, t, 64) == golden);
        // Reset with an idle Gate avoids making the first new visit ineligible.
        for (int b = 0; b < 10; ++b) s.render(t, false, false);
        s.setGeneration(1, false);
        const auto consumed = s.random().count(RandomDomain::Gate);
        RandomDomains oracle;
        for (std::uint64_t i = 0; i < consumed; ++i) oracle.gate(50);
        std::string continuation;
        for (int i = 0; i < 32; ++i) continuation += oracle.gate(50) ? '1' : '0';
        s.render(t, false, true);
        assert(s.random().count(RandomDomain::Gate) == consumed);
        assert(decisions(s, t, 32) == continuation);
        s.setGeneration(UINT32_MAX, false);
        assert(s.random().count(RandomDomain::Gate) == 0);
        const auto state = s.random().state(RandomDomain::Gate);
        s.setGeneration(UINT32_MAX, true); // Mode changes alone do not reseed.
        assert(s.random().state(RandomDomain::Gate) == state);
        s.render(t, true, false); // Stop, then arbitrary idle callback count.
        for (int b = 0; b < 10000; ++b) s.render(t, false, false);
        assert(s.random().state(RandomDomain::Gate) == state);
    }
}

static void endpointsRestAndTie()
{
    Transport t;
    for (int probability : {0, 100}) {
        Sequencer s(48000);
        single(s, probability);
        auto out = s.render(t, true, false);
        for (int i = 0; i < 32; ++i) {
            assert((out.gate > 0) == (probability == 100));
            assert(out.pitch == (probability ? 60.0 / 127 : 0));
            out = nextVisit(s, t);
        }
        assert(s.random().count(RandomDomain::Gate) == 0);
    }
    for (int probability : {0, 50, 100}) {
        Sequencer s(48000);
        auto& p = s.patterns[0];
        p.length = 3;
        for (int i = 0; i < 3; ++i) {
            p.steps[i] = static_cast<unsigned char>(188 + i);
            p.articulation[i] = {static_cast<unsigned char>(42 + i), 50, true,
                                static_cast<unsigned char>(probability)};
            p.curves[0].original[i] = static_cast<unsigned short>(i * 20000);
            p.curves[1].original[i] = static_cast<unsigned short>(60000 - i * 20000);
        }
        auto out = s.render(t, true, false);
        const bool accepted = probability == 100; // Seed 1 rejects its first 50% draw.
        const double pitch = out.pitch;
        for (int visit = 1; visit <= 18; ++visit) {
            if (visit == 4) {
                // Probability and Seed edits must not revive a committed rejected phrase.
                for (auto& a : p.articulation) a.probability = 100;
                s.setGeneration(9, false);
            }
            out = nextVisit(s, t);
            assert(out.gate == (accepted ? 42.0 / 127 : 0));
            if (!accepted) assert(out.pitch == pitch);
            assert(out.curves[0] == p.curves[0].value(s.step));
            assert(out.curves[1] == p.curves[1].value(s.step));
            assert(s.random().count(RandomDomain::Gate) == 0 || visit < 4);
        }
        // Refresh the cyclic snapshot with a Rest; no fresh random decision.
        p.steps[0] = 60;
        for (int i = 0; i < 3; ++i) out = nextVisit(s, t);
        assert(out.gate == 0);
    }
    Sequencer rest(48000);
    single(rest, 50);
    rest.patterns[0].steps[0] = 60;
    rest.render(t, true, false);
    for (int i = 0; i < 20; ++i) nextVisit(rest, t);
    assert(rest.random().count(RandomDomain::Gate) == 0);
}

static void rejectedFinitePhrase()
{
    Sequencer s(48000);
    Transport t;
    auto& p = s.patterns[0];
    p.length = 4;
    for (int i = 0; i < 4; ++i) p.steps[i] = static_cast<unsigned char>(188 + i);
    p.articulation[0].probability = 50;
    p.articulation[0].tie = p.articulation[1].tie = true;
    auto out = s.render(t, true, false);
    assert(out.gate == 0 && out.pitch == 0 && s.random().count(RandomDomain::Gate) == 1);
    p.articulation[1].tie = false;
    p.steps[2] = 127; // The rejected snapshot still contains its original active terminal.
    for (int i = 0; i < 2; ++i) {
        out = nextVisit(s, t);
        assert(out.gate == 0 && out.pitch == 0 && s.random().count(RandomDomain::Gate) == 1);
    }
    out = nextVisit(s, t);
    assert(out.gate > 0 && out.pitch == 63.0 / 127);
    assert(s.random().count(RandomDomain::Gate) == 1); // Step 4 probability=100.
}

static void timingAndNoSpeculation()
{
    for (double rate : {22050, 44100, 48000, 96000}) {
        Sequencer s(rate);
        single(s, 99);
        s.patterns[0].articulation[0].lengthPercent = 99;
        Transport t;
        t.tempo = 20;
        assert(s.render(t, true, false).gate > 0);
        assert(s.random().count(RandomDomain::Gate) == 1);
        t.tempo = 1000;
        Timing timing;
        timing.division = 10;
        timing.swing = 100;
        s.setTiming(timing);
        for (int b = 0; b < 100; ++b) {
            const auto out = s.render(t, false, false);
            assert(out.gate > 0 && s.random().count(RandomDomain::Gate) == 1);
            // GUI-like edits to unused data and repeated parameter reads draw nothing.
            s.patterns[15].articulation[b % 64].probability = static_cast<unsigned char>(b % 101);
            s.setTiming(timing);
            s.setGeneration(1, true);
        }
    }
    Sequencer s(48000);
    auto& p = s.patterns[0];
    p.length = 3;
    for (int i = 0; i < 3; ++i) {
        p.steps[i] = static_cast<unsigned char>(188 + i);
        p.articulation[i].tie = true;
        p.articulation[i].probability = 99;
    }
    Transport t;
    t.playing = t.loopEnabled = true;
    t.loopStart = 0;
    t.loopEnd = quarter;
    const double tick = t.tempo * quarter * batchFrames / (60 * 48000);
    for (int b = 0; b < 3000; ++b) {
        t.position = std::floor(std::fmod(b * tick, t.loopEnd));
        t.barStart = 0;
        if (b == 100) s.requestResync(false);
        s.render(t, false, false);
        assert(s.random().count(RandomDomain::Gate) == 1);
    }
    assert(s.resyncState == ResyncState::Applied);
    s.setGeneration(1, false);
    const auto state = s.random().state(RandomDomain::Gate);
    t.position = 10 * quarter;
    s.render(t, false, false); // Seek can terminate the phrase, but cannot reset the RNG.
    assert(s.random().count(RandomDomain::Gate) == 1 && s.random().state(RandomDomain::Gate) == state);
}

static void statistics()
{
    for (int probability : {1, 37, 50, 99}) {
        RandomDomains rng(123456789);
        int accepted = 0;
        for (int i = 0; i < 1000000; ++i) accepted += rng.gate(probability);
        assert(std::abs(accepted - probability * 10000) < 3000);
        assert(rng.count(RandomDomain::Gate) == 1000000);
        std::printf("Gate %d%%: %d/1000000 accepted\n", probability, accepted);
    }
}

static void memoryKeepsStream()
{
    for (bool locked : {false, true}) {
        Sequencer s(48000);
        s.setGeneration(1, locked);
        single(s, 99);
        s.patterns[0].articulation[0].tie = true;
        s.patterns[15].length = 1;
        Transport t;
        t.playing = true;
        const double tick = t.tempo * quarter * batchFrames / (60 * 48000);
        std::uint64_t state = 0;
        for (int b = 0; b < 1501; ++b) {
            t.position = std::floor(b * tick);
            t.barStart = std::floor(t.position / t.barLength()) * t.barLength();
            if (b == 100) s.request(15);
            s.render(t, false, false);
            assert(s.random().count(RandomDomain::Gate) == 1);
            if (b == 0) state = s.random().state(RandomDomain::Gate);
            assert(s.random().state(RandomDomain::Gate) == state);
        }
        assert(s.playPattern == 15 && s.next == -1);
        s.patterns[15].steps[0] = 188;
        s.patterns[15].articulation[0].probability = 50;
        Output out;
        for (int i = 0; i < 200 && s.random().count(RandomDomain::Gate) == 1; ++i) {
            t.position += tick;
            out = s.render(t, false, false);
        }
        assert(s.random().count(RandomDomain::Gate) == 2 && out.gate > 0);
    }
}

int main()
{
    vectorsAndDomains();
    storage();
    resetModesAndRates();
    endpointsRestAndTie();
    rejectedFinitePhrase();
    timingAndNoSpeculation();
    memoryKeepsStream();
    statistics();
    std::puts("P0-B5 deterministic generation tests passed");
}

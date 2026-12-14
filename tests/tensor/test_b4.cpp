#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>

using namespace tensor;

static void eventTimes(double rate, double tempo, int division, int swing, int mask)
{
    Sequencer s(rate);
    Timing timing;
    timing.division = division;
    timing.swing = swing;
    for (int g = 0; g < 3; ++g) timing.swung[g] = (mask & (1 << g)) != 0;
    s.setTiming(timing);
    auto& p = s.patterns[0];
    p.length = 3; // Alternation must outlive an odd pattern length.
    for (int i = 0; i < 3; ++i) {
        p.steps[i] = static_cast<unsigned char>(128 + 60 + i);
        p.articulation[i].tie = true;
        p.curves[0].original[i] = static_cast<unsigned short>(10000 * (i + 1));
        p.curves[1].original[i] = static_cast<unsigned short>(10000 * (i + 1));
    }
    Transport t;
    t.tempo = tempo;
    const double tick = tempo * quarter * batchFrames / (60 * rate);
    const double duration = divisionTicks[division];
    int counts[3]{};
    double previous[3]{};
    for (int batch = 0; counts[0] < 7 || counts[1] < 7 || counts[2] < 7; ++batch) {
        const auto out = s.render(t, batch == 0, false);
        const double values[]{out.pitch, out.curves[0], out.curves[1]};
        assert(out.gate == 100.0 / 127);
        for (int g = 0; g < 3; ++g) {
            if (values[g] == previous[g]) continue;
            const int event = counts[g]++;
            const double offset = timing.swung[g] && event % 2 ? swing / 300.0 : 0;
            const double expected = (event + offset) * duration;
            assert(std::fabs(batch * tick - expected) <= tick + 1e-6);
            previous[g] = values[g];
        }
        assert(batch < 2000000);
    }
}

static void liveDivision()
{
    Sequencer s(48000);
    Transport t;
    s.patterns[0].steps[0] = 188;
    s.patterns[0].articulation[0].lengthPercent = 99;
    s.render(t, true, false);
    for (int i = 1; i < 20; ++i) s.render(t, false, false);
    const double fraction = s.stepFraction();
    Timing timing;
    timing.division = 5;
    s.setTiming(timing);
    assert(std::fabs(s.stepFraction() - fraction) < 1e-10);
    auto o = s.render(t, false, false);
    assert(o.gate > 0 && o.pitch == 60.0 / 127);
    // The first note's original 99% deadline survives a shorter division.
    for (int i = 21; i < 93; ++i) s.render(t, false, false);
    assert(s.render(t, false, false).gate == 0);
}

static void quantization()
{
    for (bool bar : {false, true}) {
        Sequencer s(48000);
        Transport t;
        t.playing = true;
        t.tempo = 120;
        t.numerator = 5;
        t.denominator = 8;
        const double tick = quarter * 2 * batchFrames / 48000;
        for (int batch = 0; batch < 1000; ++batch) {
            t.position = std::floor(batch * tick);
            t.barStart = std::floor(t.position / t.barLength()) * t.barLength();
            if (batch == 50) s.requestResync(bar);
            s.render(t, false, false);
            if (batch > 50 && t.position < (bar ? t.barLength() : quarter))
                assert(s.resyncState == ResyncState::Pending);
            if (t.position >= (bar ? t.barLength() : quarter))
                assert(s.resyncState == ResyncState::Applied);
        }
        s.render(t, false, true);
        assert(s.step == -1 && s.resyncState == ResyncState::Idle);
    }
    Sequencer s(48000);
    Transport t;
    t.playing = t.loopEnabled = true;
    t.loopStart = 1000;
    t.loopEnd = 2000;
    t.position = 1100;
    s.requestResync(false);
    s.render(t, false, false);
    assert(s.resyncState == ResyncState::Unavailable);
    s.requestResync(true);
    s.render(t, false, false);
    assert(s.resyncState == ResyncState::Pending);
    t.playing = false;
    s.render(t, false, true);
    assert(s.resyncState == ResyncState::Idle);
}

static void shortGates()
{
    for (double rate : {22050, 44100, 48000, 96000}) {
        Sequencer s(rate);
        Timing timing;
        timing.division = 10;
        timing.swing = 100;
        s.setTiming(timing);
        Transport t;
        t.tempo = 1000;
        auto& p = s.patterns[0];
        p.length = 3;
        for (int i = 0; i < 3; ++i) {
            p.steps[i] = static_cast<unsigned char>(188 + i);
            p.articulation[i].lengthPercent = 1;
        }
        double previousGate = 0, previousPitch = 0;
        int high = 0, low = 2, attacks = 0;
        for (int b = 0; b < 10000; ++b) {
            const auto out = s.render(t, b == 0, false);
            if (out.gate) {
                if (!previousGate) { assert(low >= 2); ++attacks; }
                else assert(out.pitch == previousPitch);
                ++high;
                low = 0;
            } else {
                if (previousGate) assert(high >= 2);
                ++low;
                high = 0;
            }
            previousGate = out.gate;
            previousPitch = out.pitch;
        }
        assert(attacks > 0);
        assert(s.render(t, true, false).gate == 0);
    }
}

static void transportGrid()
{
    for (int numerator : {3, 4, 5, 7}) {
        Sequencer host(48000), local(48000);
        Timing timing;
        timing.division = 8;
        timing.swing = 100;
        host.setTiming(timing);
        local.setTiming(timing);
        host.patterns[0].length = local.patterns[0].length = 3;
        Transport t;
        t.playing = t.loopEnabled = true;
        t.numerator = numerator;
        t.denominator = numerator > 4 ? 8 : 4;
        t.loopStart = quarter / 2;
        t.loopEnd = 2 * quarter;
        const double tick = quarter * 2 * batchFrames / 48000;
        for (int batch = 0; batch < 3000; ++batch) {
            double position = batch * tick;
            if (position >= t.loopEnd)
                position = t.loopStart + std::fmod(position - t.loopStart, t.loopEnd - t.loopStart);
            t.position = std::floor(position);
            t.barStart = std::floor(t.position / t.barLength()) * t.barLength();
            Transport reference = t;
            reference.playing = false;
            host.render(t, false, false);
            local.render(reference, batch == 0, false);
            assert(host.step == local.step);
            assert(std::fabs(host.stepFraction() - local.stepFraction()) < 1e-9);
        }
        // A displacement away from a loop boundary is a manual Seek.
        t.position = 10 * quarter;
        t.barStart = std::floor(t.position / t.barLength()) * t.barLength();
        host.render(t, false, false);
        assert(host.step == 0);
    }
}

static void retimeLinear()
{
    for (double rate : {44100, 48000, 96000}) {
        for (int destination : {0, 3, 10}) {
            Sequencer s(rate);
            Timing timing;
            timing.division = 0;
            s.setTiming(timing);
            auto& p = s.patterns[0];
            p.length = 2;
            p.curves[0].linear = true;
            p.curves[0].original[1] = curveMax;
            Transport t;
            const double tick = 120 * quarter * batchFrames / (60 * rate);
            auto out = s.render(t, true, false);
            for (int b = 1; b < 20; ++b) out = s.render(t, false, false);
            const double nextValue = 20 * tick / divisionTicks[0];
            const double remaining = (1 - s.stepFraction()) * divisionTicks[destination];
            timing.division = destination;
            s.setTiming(timing);
            // The committed destination survives an independent live data edit.
            p.curves[0].original[1] = 10000;
            out = s.render(t, false, false);
            assert(std::fabs(out.curves[0] - nextValue) < 1e-9);
            for (int b = 1; b * tick < remaining - 1e-8; ++b) {
                out = s.render(t, false, false);
                const double expected = nextValue + (1 - nextValue) * b * tick / remaining;
                assert(std::fabs(out.curves[0] - expected) < 1e-8);
                assert(s.step == 0);
            }
        }
    }
}

static void liveSwingAndLength()
{
    Sequencer s(48000);
    Timing timing;
    Transport t;
    auto& p = s.patterns[0];
    p.length = 3;
    p.curves[0].linear = true;
    p.curves[0].original[1] = curveMax;
    for (int i = 0; i < 3; ++i) {
        p.steps[i] = static_cast<unsigned char>(188 + i);
        p.articulation[i].tie = true;
    }
    s.render(t, true, false);
    for (int i = 1; i < 20; ++i) s.render(t, false, false);
    timing.swing = 100;
    s.setTiming(timing);
    const double tick = 120 * quarter * batchFrames / (60 * 48000);
    const double current = 20 * tick / stepTicks;
    auto out = s.render(t, false, false);
    assert(std::fabs(out.curves[0] - current) < 1e-9);
    // A long interval now ends at 4D/3, with the same committed destination.
    const double remaining = stepTicks * 4 / 3 - 20 * tick;
    for (int b = 1; b * tick < remaining - 1e-8; ++b) {
        out = s.render(t, false, false);
        assert(std::fabs(out.curves[0] - (current + (1 - current) * b * tick / remaining)) < 1e-8);
        assert(out.gate == 100.0 / 127);
    }
    // Reduce Length after the second delayed visit has engaged its Tie.
    p.length = 1;
    const auto masked = p.steps[2];
    for (int b = 0; b < 200 && out.gate != 0; ++b) out = s.render(t, false, false);
    assert(out.gate == 0 && p.steps[2] == masked);
}

static void fastSampledClock()
{
    Sequencer s(22050);
    Timing timing;
    timing.division = 10;
    s.setTiming(timing);
    s.patterns[0].length = 32;
    Transport t;
    t.tempo = 1000;
    const double tick = t.tempo * quarter * batchFrames / (60 * 22050);
    for (int b = 0; b < 20000; ++b) {
        s.render(t, b == 0, false);
        const int expected = static_cast<int>(std::floor(b * tick / divisionTicks[10] + 1e-9)) % 32;
        assert(s.step == expected);
    }

    Sequencer tied(22050);
    timing.swing = 100;
    tied.setTiming(timing);
    auto& p = tied.patterns[0];
    p.length = 3;
    p.steps[0] = 188;
    p.articulation[0].tie = true;
    p.steps[1] = 61;
    p.steps[2] = 190;
    assert(tied.render(t, true, false).gate > 0);
    assert(tied.render(t, false, false).gate > 0);
    const auto rest = tied.render(t, false, false);
    assert(tied.step == 2 && rest.gate == 0 && rest.pitch == 60.0 / 127);
}

static void memorySwingBoundary()
{
    Sequencer s(48000);
    Timing timing;
    timing.division = 2;
    timing.swing = 100;
    timing.swung[1] = false;
    s.setTiming(timing);
    for (int memory : {0, 15}) {
        auto& p = s.patterns[memory];
        p.length = 3;
        for (int i = 0; i < 3; ++i) {
            p.steps[i] = static_cast<unsigned char>(188 + i);
            for (auto& curve : p.curves)
                curve.original[i] = static_cast<unsigned short>((memory ? 50000 : 10000) + 1000 * i);
        }
    }
    Transport t;
    t.playing = true;
    t.numerator = 5;
    t.denominator = 8;
    const double tick = t.tempo * quarter * batchFrames / (60 * 48000);
    int boundaryBatch = -1, delayedBatch = -1;
    for (int b = 0; b < 1200; ++b) {
        t.position = std::floor(b * tick);
        t.barStart = std::floor(t.position / t.barLength()) * t.barLength();
        if (b == 50) s.request(15);
        const auto out = s.render(t, false, false);
        if (t.position < t.barLength()) {
            assert(s.playPattern == 0);
            continue;
        }
        assert(s.playPattern == 15 && s.manual.selected == 15 && s.next == -1);
        if (boundaryBatch < 0) {
            boundaryBatch = b;
            assert(s.step == 0 && out.curves[0] == 50000.0 / curveMax);
            assert(out.curves[1] != out.curves[0] && out.gate == 0);
        }
        if (delayedBatch < 0 && out.curves[1] == 50000.0 / curveMax) delayedBatch = b;
    }
    // Five visits preceded the memory boundary: the new visit is delayed.
    const double elapsed = (delayedBatch - boundaryBatch) * tick;
    assert(delayedBatch > boundaryBatch && elapsed >= divisionTicks[2] / 3);
    assert(elapsed <= divisionTicks[2] / 3 + tick);
}

int main()
{
    for (double rate : {44100, 48000, 96000})
        for (double tempo : {20, 123, 1000})
            for (int division = 0; division < divisionCount; ++division)
                for (int swing : {0, 50, 100})
                    for (int mask = 0; mask < 8; ++mask) eventTimes(rate, tempo, division, swing, mask);
    liveDivision();
    quantization();
    shortGates();
    transportGrid();
    retimeLinear();
    liveSwingAndLength();
    fastSampledClock();
    memorySwingBoundary();
    std::puts("P0-B4 timing tests passed");
}

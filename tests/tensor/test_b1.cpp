#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

static void persistence()
{
    Pattern patterns[memoryCount];
    for (int m = 0; m < memoryCount; ++m) {
        patterns[m].length = m % 2 ? 1 : 64;
        for (int s = 0; s < stepCount; ++s)
            patterns[m].steps[s] = static_cast<std::uint8_t>(m * 19 + s * 43);
    }
    for (const auto& source : patterns) {
        char encoded[encodedSize + 1];
        encodePattern(source, encoded);
        Pattern copy;
        assert(decodePattern(encoded, encodedSize, copy));
        assert(source.length == copy.length);
        assert(std::memcmp(source.steps, copy.steps, stepCount) == 0);
        assert(!decodePattern(encoded, encodedSize - 1, copy));
        encoded[2] = 'G';
        assert(!decodePattern(encoded, encodedSize, copy));
        assert(source.length == copy.length);
        assert(std::memcmp(source.steps, copy.steps, stepCount) == 0);
    }
    Sequencer fresh(48000);
    assert(fresh.manual.selected == 0 && fresh.playPattern == 0 && fresh.next == -1 && !fresh.localRun);
}

static void hostClock(double rate)
{
    Sequencer s(rate);
    Transport t;
    s.patterns[0].length = 4;
    s.patterns[0].steps[0] = 128;
    s.patterns[0].steps[1] = 0;
    s.patterns[0].steps[2] = 255;
    s.patterns[0].steps[3] = 128 + 64;
    s.patterns[1].length = 1;
    s.patterns[1].steps[0] = 128 + 72;
    t.playing = true;
    const double tick = quarter * 2 * batchFrames / rate;
    int attacks = 0, lastStep = -1;
    bool high = false;
    for (int b = 0, n = static_cast<int>(t.barLength() / tick) + 2; b < n; ++b) {
        t.position = std::floor(b * tick + 0.001);
        t.barStart = t.position >= t.barLength() ? t.barLength() : 0;
        if (b == 5) {
            s.request(2);
            s.request(1);
        }
        const auto o = s.render(t, false, false);
        if (t.barStart == 0) assert(s.playPattern == 0);
        else assert(s.playPattern == 1 && s.manual.selected == 1 && s.next == -1);
        if (o.gate && !high) {
            ++attacks;
            if (s.playPattern == 0 && s.step == 0) assert(o.pitch == 0);
            if (s.playPattern == 0 && s.step == 2) assert(o.pitch == 1);
            if (s.playPattern == 1) assert(o.pitch == 72.0 / 127.0);
        }
        if (s.playPattern == 0 && s.step == 1) assert(o.gate == 0);
        if (high && o.gate) assert(s.step == lastStep);
        assert(o.pitch >= 0 && o.pitch <= 1 && o.gate >= 0 && o.gate <= 1);
        high = o.gate != 0;
        lastStep = s.step;
    }
    assert(attacks >= 12);
    t.playing = false;
    assert(s.render(t, false, false).gate == 0 && !s.running);
}

static void localClock()
{
    Sequencer s(48000);
    Transport t;
    t.numerator = 3;
    s.patterns[5].steps[0] = 128 + 50;
    s.request(5);
    assert(s.render(t, false, false).gate == 0 && s.next == 5 && s.playPattern == 0);
    assert(s.render(t, true, false).gate > 0 && s.localRun && s.playPattern == 5);
    s.request(8);
    for (int i = 0; i < 1124; ++i)
        assert((s.render(t, false, false), s.playPattern == 5));
    assert((s.render(t, false, false), s.playPattern == 8 && s.manual.selected == 8));
    assert(s.render(t, true, false).gate == 0 && !s.running);
}

static void gateSafety()
{
    Sequencer s(48000);
    Transport t;
    s.patterns[0].length = 1;
    s.patterns[0].steps[0] = 128 + 60;
    assert(s.render(t, true, false).gate > 0);
    t.tempo = 240;
    for (int b = 1; b < 47; ++b) assert(s.render(t, false, false).gate > 0);
    assert(s.render(t, false, false).gate == 0);
    assert(s.render(t, false, true).gate == 0);
    assert(s.render(t, false, false).gate > 0);
    assert(s.render(t, false, false, true).gate == 0);
    assert(s.render(t, true, false).gate == 0);
}

static void manualMemoryDuringSession()
{
    Sequencer s(48000);
    Transport t;
    s.patterns[9].steps[0] = 128 + 76;
    s.request(9);
    assert(s.render(t, true, false).pitch == 76.0 / 127.0);
    s.request(3);
    assert(s.render(t, true, false).gate == 0);
    assert(!s.localRun && s.manual.selected == 9 && s.playPattern == 9 && s.next == 3);
    s.setSampleRate(96000);
    assert(s.render(t, false, false).gate == 0);
    assert(s.manual.selected == 9 && s.playPattern == 9 && s.next == 3);
    assert(s.render(t, true, false).gate == 0);
    assert(s.manual.selected == 3 && s.playPattern == 3 && s.next == -1);
}

static void commandSerials()
{
    const int start = issueCommand(0, 0, runAction);
    const int stop = issueCommand(start, start / commandWidth, runAction);
    const int serial = stop / commandWidth;
    assert(newerCommand(serial, start / commandWidth));
    assert(!newerCommand(start / commandWidth, serial)); // Undo
    assert(!newerCommand(serial, serial));                // Redo
    const int fresh = issueCommand(start, serial, 15);     // Click after Undo
    assert(fresh % commandWidth == 15 && newerCommand(fresh / commandWidth, serial));
    const int last = commandSerialCount - 1;
    const int wrapped = issueCommand(last * commandWidth, last, resetAction);
    assert(wrapped == resetAction && newerCommand(0, last));
    assert(!newerCommand(last, 0));
}

int main()
{
    persistence();
    for (auto rate : {44100.0, 48000.0, 96000.0}) hostClock(rate);
    localClock();
    gateSafety();
    manualMemoryDuringSession();
    commandSerials();
    std::puts("P0-B1 deterministic tests passed");
}

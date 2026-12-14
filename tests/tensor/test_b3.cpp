#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

static void storage()
{
    for (int memory = 0; memory < memoryCount; ++memory) {
        Pattern p;
        p.length = static_cast<std::uint8_t>(memory + 1);
        for (int i = 0; i < stepCount; ++i) {
            p.steps[i] = static_cast<std::uint8_t>(i * 7 + memory);
            p.articulation[i] = {static_cast<std::uint8_t>(i * 2 + 1),
                                 static_cast<std::uint8_t>((i * 13) % 99 + 1), i % 2 == 0};
            p.curves[0].original[i] = static_cast<std::uint16_t>(i * 997);
            p.curves[1].original[i] = static_cast<std::uint16_t>(65535 - i * 997);
        }
        p.curves[0].linear = true;
        char encoded[encodedSize + 1];
        encodePattern(p, encoded);
        Pattern read;
        assert(decodePattern(encoded, encodedSize, read));
        char resaved[encodedSize + 1];
        encodePattern(read, resaved);
        assert(std::memcmp(encoded, resaved, sizeof(encoded)) == 0);
        assert(!decodePattern(encoded, encodedSize - 1, read));
        const char firstLevel = encoded[b2Size];
        encoded[b2Size] = 'F';
        assert(!decodePattern(encoded, encodedSize, read));
        encoded[b2Size] = firstLevel;
        encoded[b2Size + 2] = 'F';
        assert(!decodePattern(encoded, encodedSize, read));
        encodePattern(read, resaved);
        assert(resaved[b2Size] == firstLevel && resaved[b2Size + 2] == '8');
        for (int version : {2, 1}) {
            encoded[1] = static_cast<char>('0' + version);
            assert(decodePattern(encoded, version == 2 ? b2Size : legacySize, read));
            assert(read.length == p.length);
            assert(std::memcmp(read.steps, p.steps, sizeof(p.steps)) == 0);
            assert(read.curves[0].linear == (version == 2) && !read.curves[1].linear);
            for (int i = 0; i < stepCount; ++i) {
                for (int curve = 0; curve < curveCount; ++curve)
                    assert(read.curves[curve].original[i] == (version == 2 ? p.curves[curve].original[i] : 0));
                const auto& art = read.articulation[i];
                assert(art.level == 100 && art.lengthPercent == 50 && !art.tie);
            }
        }
    }
}

static Output nextVisit(Sequencer& s, const Transport& t, double requiredHigh = 0)
{
    const int current = s.step;
    for (int i = 0; i < 10000; ++i) {
        const auto out = s.render(t, false, false);
        if (s.step != current) return out;
        if (requiredHigh) assert(out.gate == requiredHigh);
    }
    assert(false && "Expected the shared clock to visit the next step");
    return {};
}

static void deadline(double rate, double tempo, int percent)
{
    Sequencer s(rate);
    Transport t;
    t.tempo = tempo;
    auto& p = s.patterns[0];
    p.steps[0] = 128 + 51;
    p.articulation[0] = {67, static_cast<std::uint8_t>(percent), false};
    const double level = 67.0 / 127;
    auto o = s.render(t, true, false);
    assert(o.gate == level && o.pitch == 51.0 / 127);
    const double stepDuration = 15.0 / tempo;
    int batches = static_cast<int>(stepDuration * percent / 100 * rate / batchFrames) + 1;
    if (batches < 2) batches = 2;
    // Keep the next visit outside the sounding note while changing its clock.
    t.tempo = tempo / 2;
    for (int i = 1; i < batches; ++i) assert(s.render(t, false, false).gate == level);
    assert(s.render(t, false, false).gate == 0);
}

static void snapshotAndRest()
{
    Sequencer s(48000);
    Transport t;
    auto& p = s.patterns[0];
    p.length = 4;
    p.steps[0] = p.steps[1] = 128 + 50;
    p.steps[2] = 128 + 62;
    p.steps[3] = 70;
    p.articulation[0] = {73, 1, true};
    p.articulation[1] = {112, 2, true};
    p.articulation[2] = {121, 25, false};
    p.articulation[3] = {103, 99, true};
    p.curves[0].original[3] = curveMax;
    const double sustained = 73.0 / 127;
    assert(s.render(t, true, false).gate == sustained);
    p.steps[1] = 69;
    p.steps[2] = 128 + 75;
    p.articulation[1] = {32, 60, false};
    p.articulation[2] = {127, 99, true};
    auto o = nextVisit(s, t, sustained);
    assert(o.pitch == 50.0 / 127 && o.gate == sustained);
    o = nextVisit(s, t, sustained);
    assert(o.pitch == 62.0 / 127 && o.gate == sustained);
    for (int i = 1; i < 24; ++i) assert(s.render(t, false, false).gate == sustained);
    assert(s.render(t, false, false).gate == 0);
    o = nextVisit(s, t);
    assert(o.gate == 0 && o.pitch == 62.0 / 127 && o.curves[0] == 1);
    assert((p.steps[3] & 127) == 70 && p.articulation[3].tie && p.articulation[3].level == 103);
    assert(nextVisit(s, t).gate == sustained);
    assert(nextVisit(s, t, sustained).gate == 0); // Edited Rest in the next phrase.
}

static void wrapAndInterrupt()
{
    Sequencer s(48000);
    Transport t;
    auto& p = s.patterns[0];
    p.length = 33;
    p.steps[0] = 128 + 45;
    p.steps[31] = 128 + 63;
    p.steps[32] = 128 + 72;
    p.articulation[31] = {89, 1, true};
    p.articulation[32] = {21, 1, true};
    const double gate = 89.0 / 127;
    s.render(t, true, false);
    for (int i = 1; i <= 31; ++i) nextVisit(s, t);
    auto o = nextVisit(s, t, gate);
    assert(s.step == 32 && o.pitch == 72.0 / 127 && o.gate == gate);
    o = nextVisit(s, t, gate);
    assert(s.step == 0 && o.pitch == 45.0 / 127 && o.gate == gate);

    for (int i = 1; i <= 31; ++i) nextVisit(s, t);
    p.length = 32;
    o = nextVisit(s, t, gate);
    assert(s.step == 0 && o.gate == 0 && o.pitch == 63.0 / 127);
}

static void cyclesAndSafety()
{
    Sequencer s(48000);
    Transport t;
    t.tempo = 150;
    auto& p = s.patterns[0];
    p.length = 1;
    p.steps[0] = 128 + 50;
    p.articulation[0] = {77, 1, true};
    const double sustained = 77.0 / 127;
    assert(s.render(t, true, false).gate == sustained);
    p.steps[0] = 128 + 60;
    p.articulation[0].level = 30;
    for (int i = 1; i < 75; ++i) {
        const auto o = s.render(t, false, false);
        assert(o.gate == sustained && o.pitch == 50.0 / 127);
    }
    auto o = s.render(t, false, false);
    if (o.pitch == 50.0 / 127) {
        assert(o.gate == sustained);
        o = s.render(t, false, false);
    }
    assert(o.gate == sustained && o.pitch == 60.0 / 127);
    assert(s.render(t, false, true).gate == 0);
    assert(s.render(t, false, false).gate == 0);
    for (int i = 1; i <= 76; ++i) o = s.render(t, false, false);
    assert(o.gate == 30.0 / 127);
    assert(s.render(t, true, false).gate == 0);

    // Memory change while a finally renewed tied cycle remains high.
    Sequencer change(48000);
    change.patterns[0] = p;
    change.patterns[1].steps[0] = 128 + 71;
    assert(change.render(t, true, false).gate > 0);
    change.request(1);
    for (int i = 1; i < 1200; ++i) assert(change.render(t, false, false).gate > 0);
    o = change.render(t, false, false);
    assert(change.playPattern == 1 && change.step == 0 && o.gate == 0 && o.pitch == 60.0 / 127);

    // The deadline can overlap a faster visit. Suppress, retaining old Pitch.
    Sequencer fast(48000);
    auto& q = fast.patterns[0];
    q.steps[0] = 128 + 52;
    q.steps[1] = 128 + 89;
    q.articulation[0].lengthPercent = 99;
    t.tempo = 30;
    assert(fast.render(t, true, false).gate > 0);
    t.tempo = 900;
    o = nextVisit(fast, t);
    assert(o.gate > 0 && o.pitch == 52.0 / 127);
}

static void renewMultiStepCycle()
{
    Sequencer s(48000);
    Transport t;
    auto& p = s.patterns[0];
    p.length = 2;
    p.steps[0] = 128 + 55;
    p.steps[1] = 128 + 67;
    p.articulation[0] = {64, 1, true};
    p.articulation[1] = {106, 20, true};
    const double level = 64.0 / 127;
    assert(s.render(t, true, false).gate == level);
    p.steps[0] = 128 + 60;
    p.steps[1] = 128 + 72;
    p.articulation[0].level = 115;
    p.articulation[1] = {90, 30, false};
    auto o = nextVisit(s, t, level);
    assert(o.gate == level && o.pitch == 67.0 / 127);
    o = nextVisit(s, t, level);
    assert(o.gate == level && o.pitch == 60.0 / 127);
    o = nextVisit(s, t, level);
    assert(o.gate == level && o.pitch == 72.0 / 127);

    // The renewed phrase ends after 29 batches at 48 kHz. Changing rate
    // doubles the remaining 24 batches without changing the latched level.
    for (int i = 0; i < 5; ++i) assert(s.render(t, false, false).gate == level);
    s.setSampleRate(96000);
    for (int i = 1; i < 48; ++i) assert(s.render(t, false, false).gate == level);
    assert(s.render(t, false, false).gate == 0);
}

int main()
{
    storage();
    for (double rate : {44100, 48000, 96000})
        for (double tempo : {27, 123, 721})
            for (int percent : {1, 50, 99}) deadline(rate, tempo, percent);
    snapshotAndRest();
    wrapAndInterrupt();
    cyclesAndSafety();
    renewMultiStepCycle();
    std::puts("P0-B3 deterministic tests passed");
}

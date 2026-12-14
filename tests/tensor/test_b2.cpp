#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

static void close(double actual, double expected)
{
    assert(std::abs(actual - expected) < 1e-8);
}

static void verifyStorage()
{
    for (int m = 0; m < memoryCount; ++m) {
        Pattern original;
        original.length = m % 2 ? 1 : 64;
        for (int c = 0; c < legacyCurveCount; ++c) {
            original.curves[c].linear = (m & (1 << c)) != 0;
            for (int step = 0; step < stepCount; ++step) {
                original.steps[step] = static_cast<std::uint8_t>(m * 19 + step * 43);
                original.curves[c].original[step] = static_cast<std::uint16_t>(m * 601 + step * 1207 + c * 719);
            }
        }
        char data[encodedSize + 1];
        encodePattern(original, data);
        Pattern copy;
        assert(decodePattern(data, encodedSize, copy));
        for (int c = 0; c < legacyCurveCount; ++c) {
            assert(copy.curves[c].linear == original.curves[c].linear);
            assert(std::memcmp(copy.curves[c].original, original.curves[c].original,
                               sizeof(copy.curves[c].original)) == 0);
        }
        assert(!decodePattern(data, encodedSize - 1, copy));
        data[legacySize] = '1';
        assert(!decodePattern(data, encodedSize, copy));
        data[legacySize] = '0';
        data[encodedSize - 1] = 'Z';
        assert(!decodePattern(data, encodedSize, copy));
        assert(copy.curves[1].original[63] == original.curves[1].original[63]);
        data[1] = '1';
        assert(decodePattern(data, legacySize, copy));
        assert(copy.length == original.length);
        assert(std::memcmp(copy.steps, original.steps, sizeof(copy.steps)) == 0);
        for (const auto& curve : copy.curves) {
            assert(!curve.linear);
            for (auto sample : curve.original) assert(sample == 0);
        }
    }
}

static void ramps(double rate, double tempo)
{
    Sequencer s(rate);
    Transport t;
    t.tempo = tempo;
    auto& pattern = s.patterns[0];
    pattern.length = 2;
    pattern.curves[0].linear = true;
    pattern.curves[0].original[1] = curveMax;
    pattern.curves[1].original[0] = 12345;
    pattern.curves[1].original[1] = 23456;
    const double tick = tempo * quarter * batchFrames / (60 * rate);
    const int stepBatches = static_cast<int>(std::ceil(stepTicks / tick));
    auto render = [&](bool toggle = false, bool reset = false) {
        auto result = s.render(t, toggle, reset);
        assert(result.gate == 0);
        return result;
    };
    close(render(true).curves[0], 0);
    for (int b = 1; b < stepBatches; ++b) {
        if (b == 3) {
            pattern.curves[0].original[1] = 40000;
            pattern.curves[1].original[0] = curveMax;
        }
        const auto out = render();
        assert(s.step == 0);
        close(out.curves[0], b * tick / stepTicks);
        close(out.curves[1], 12345.0 / curveMax);
    }
    auto next = render();
    // The inherited B1 countdown may cross an exact floating-point boundary
    // on the following batch.
    if (s.step == 0) next = render();
    assert(s.step == 1);
    close(next.curves[0], 40000.0 / curveMax);
    close(next.curves[1], 23456.0 / curveMax);
    const auto wrap = render();
    assert(wrap.curves[0] < next.curves[0] && wrap.curves[0] > 0);
    const auto hold = render(true);
    assert(hold.curves[0] == wrap.curves[0]);
    pattern.length = 1;
    pattern.curves[0].original[0] = curveMax;
    close(render(true).curves[0], 1);
    for (int b = 0; b <= stepBatches; ++b) close(render().curves[0], 1);
    pattern.curves[0].original[0] = 0;
    close(render(false, true).curves[0], 1);
    close(render().curves[0], 0);
}

static void boundaryAndLength64()
{
    Sequencer s(48000);
    Transport t;
    t.numerator = 16;
    auto& p = s.patterns[0];
    p.length = 64;
    p.curves[0].linear = true;
    p.curves[0].original[63] = curveMax;
    s.patterns[1].curves[0].original[0] = 32123;
    s.render(t, true, false);
    double previous = 0;
    for (int b = 0; b < 64 * 96 && s.step != 63; ++b)
        previous = s.render(t, false, false).curves[0];
    assert(s.step == 63 && previous == 1);
    const auto descending = s.render(t, false, false).curves[0];
    assert(descending > 0 && descending < 1);
    s.request(1);
    int batches = 0;
    while (s.playPattern == 0 && ++batches < 100) {
        const auto out = s.render(t, false, false);
        if (s.playPattern == 1) close(out.curves[0], 32123.0 / curveMax);
    }
    assert(s.playPattern == 1 && s.step == 0 && s.next == -1);
}

int main()
{
    verifyStorage();
    for (double rate : {44100, 48000, 96000})
        for (double tempo : {93, 120, 180}) ramps(rate, tempo);
    boundaryAndLength64();
    std::puts("P0-B2 deterministic tests passed");
}

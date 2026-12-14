#include "../re/TENSOR/PatternStroke.h"
#include "test_assertions.h"

#include <cstdint>
#include <cstdio>

int main()
{
    tensor::Pattern data;
    auto& steps = data.steps;
    for (unsigned i = 0; i < tensor::stepCount; ++i)
        steps[i] = (i % 2 ? 128 : 0) | 60;
    const auto original = data;

    tensor::PatternStroke stroke;
    stroke.beginPitch(3, 0, 60, .5f, .5f);
    stroke.add(6.5f, 6.5f);
    assert(std::equal(steps, steps+64, original.steps));
    auto preview = data;
    assert(stroke.apply(preview));
    for (int col = 0; col < 7; ++col)
        assert((preview.steps[col] & 127) == 71 - col);
    assert(stroke.apply(data));
    assert(std::equal(steps, steps+64, preview.steps));
    assert(!stroke.apply(data));

    stroke.add(2.5f, 2.5f);
    stroke.add(2.5f, 9.1f);
    assert(stroke.apply(data));
    assert((steps[2] & 127) == 62 && stroke.focus == 2 && stroke.memory == 3);
    for (int col = 7; col < 64; ++col)
        assert(steps[col] == original.steps[col]);

    const auto pageOne = data;
    stroke.beginPitch(3, 32, 72, .5f, 1.5f);
    stroke.add(36.f, 1.5f);
    assert(stroke.apply(data));
    for (int col = 0; col < 32; ++col) {
        assert(steps[col] == pageOne.steps[col]);
        assert((steps[col + 32] & 127) == 82);
    }
    for (unsigned i = 0; i < tensor::stepCount; ++i)
        assert((steps[i] & 128) == (original.steps[i] & 128));

    const auto beforeInvalid = data;
    stroke.beginPitch(3, 32, 120, 8.5f, .5f);
    assert(!stroke.apply(data));
    assert(std::equal(steps, steps+64, beforeInvalid.steps));
    stroke.add(8.5f, 11.5f);
    assert(stroke.apply(data));
    assert((steps[40] & 127) == 120);

    std::puts("BETA-01: pitch stroke interpolation, reversal, pages, bounds and flags PASS");
}

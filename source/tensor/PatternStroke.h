#pragma once

#include "Sequencer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace tensor {

enum class GateField { Level, Length, Probability };
enum class RhythmField { None, Rest, Tie };

inline bool tieAdjacent(const Pattern& pattern, int step)
{
    // The existing playback grid is circular, including a one-step cycle.
    return step < pattern.length && (pattern.steps[step]&128) &&
        (pattern.steps[(step+1)%pattern.length]&128);
}

inline std::uint8_t& gateValue(GateArticulation& step, GateField field)
{
    switch (field) {
    case GateField::Level: return step.level;
    case GateField::Length: return step.lengthPercent;
    case GateField::Probability: return step.probability;
    }
    return step.level;
}

constexpr int gateMinimum(GateField field) { return field==GateField::Probability ? 0 : 1; }
constexpr int gateMaximum(GateField field)
{
    return field==GateField::Level ? 127 : field==GateField::Length ? 99 : 100;
}

// Stored curve value (0..curveMax) at a vertical position of a curve lane.
// y is 0 at the top of the lane; inset/span locate the drawable band inside it.
// UNI and BI share this mapping: BI only reinterprets the same value around the
// centre (curveMax/2 -> 0 V), so polarity is never applied twice.
// The centre band snaps to curveMax/2 rounded (32768): BI 0 %, a stable zero.
// UNI keeps the historical band (1/256 of the lane). BETA-05 B1.1: BI widens it to
// +-3 logical pixels of the 215-unit drawable band so that the zero is easy to hit
// with the mouse; outside the band both mappings are identical.
constexpr float curveZeroSnap = 1.f / 256;
constexpr float curveLaneUnits = 215;      // Drawable band height (PanelUI curveSpan).
constexpr float curveBipolarSnapUnits = 3; // Half-width of the BI zero band.
constexpr float curveBipolarZeroSnap = curveBipolarSnapUnits / curveLaneUnits;
inline std::uint16_t curveValueAt(float y, float inset, float span, float snap = curveZeroSnap)
{
    float value = std::clamp((inset + span - y) / span, 0.f, 1.f); // Inverse of the drawn band.
    if (std::fabs(value - .5f) < snap) value = .5f;
    return static_cast<std::uint16_t>(value * curveMax + .5f);
}

// Percentage shown for a stored or observed unipolar curve value (0..1):
// UNI 0..100, BI -100..+100, matching the engine's level*(2u-1) before OUTPUT.
inline int curvePercent(double unipolar, bool bipolar)
{
    return static_cast<int>(std::lround(100 * (bipolar ? 2 * unipolar - 1 : unipolar)));
}

// Coordinates are relative to the grid, in columns and semitone rows for KEYS
// or columns and a normalized vertical position for Gate and curves.
// Keep the document untouched until the mouse is released.
struct PatternStroke {
    static constexpr int columns = 32;
    static constexpr int rows = 12;
    int memory = -1;
    int first = 0;
    int base = 0;
    int focus = 0;
    GateField gateField = GateField::Level;
    RhythmField rhythm = RhythmField::None;
    int curve = -1; // CV A-D index while drawing a curve, otherwise -1.

    void beginPitch(int editMemory, int firstStep, int baseNote, float x, float y)
    {
        base = baseNote;
        rhythm = RhythmField::None;
        curve = -1;
        begin(editMemory, firstStep, rows, x, y);
    }

    // inset/span: drawable band of the lane, as fractions of its height.
    // snap: zero band of the curve's polarity, fixed at the tap.
    void beginCurve(int editMemory, int firstStep, int curveIndex, float inset, float span, float x, float y,
                    float snap = curveZeroSnap)
    {
        rhythm = RhythmField::None;
        curve = curveIndex;
        curveInset = inset;
        curveSpan = span;
        curveSnap = snap;
        begin(editMemory, firstStep, 1, x, y);
    }

    void beginGate(int editMemory, int firstStep, GateField field, float x, float y)
    {
        gateField = field;
        rhythm = RhythmField::None;
        curve = -1;
        begin(editMemory, firstStep, 1, x, y);
    }

    void beginRhythm(int editMemory, int firstStep, RhythmField field,
                     const Pattern& pattern, float x, float y)
    {
        rhythm = field;
        curve = -1;
        const int step = firstStep + static_cast<int>(x);
        paintOn = field==RhythmField::Rest ? (pattern.steps[step]&128)!=0
                                          : !pattern.articulation[step].tie;
        begin(editMemory, firstStep, 1, x, y);
    }

    static bool contains(float x, float y, float height)
    {
        return x >= 0 && x < columns && y >= 0 && y < height;
    }

    void add(float x, float y)
    {
        if (!std::isfinite(x) || !std::isfinite(y)) return;
        const bool nextInside = contains(x, y, height);
        if (inside && !nextInside) {
            // Finish the segment at the first edge it crosses. A subsequent
            // re-entry starts a new segment without painting outside the grid.
            float limit = 1;
            if (x < 0) limit = std::min(limit, -previousX / (x - previousX));
            if (x >= columns) limit = std::min(limit, (columns - previousX) / (x - previousX));
            if (y < 0) limit = std::min(limit, -previousY / (y - previousY));
            if (y >= height) limit = std::min(limit, (height - previousY) / (y - previousY));
            segment(previousX + limit * (x - previousX), previousY + limit * (y - previousY));
        } else if (nextInside) {
            if (inside) segment(x, y);
            else set(static_cast<int>(x), y);
        }
        previousX = x;
        previousY = y;
        inside = nextInside;
    }

    bool apply(Pattern& pattern, bool* tieRefused = nullptr) const
    {
        bool changed = false;
        for (int col = 0; col < columns; ++col) {
            if (values[col] < 0) continue;
            const int index = first + col;
            if (curve >= 0) {
                // Only this curve of this memory; every other field is left as read.
                auto& stored = pattern.curves[curve].original[index];
                changed |= stored != values[col];
                stored = static_cast<std::uint16_t>(values[col]);
                continue;
            }
            if (rhythm==RhythmField::Tie) {
                if (paintOn && !tieAdjacent(pattern,index)) {
                    if (tieRefused) *tieRefused = true;
                    continue;
                }
                auto& tie=pattern.articulation[index].tie;
                changed |= tie!=paintOn;
                tie=paintOn;
                continue;
            }
            if (rhythm==RhythmField::Rest) {
                auto& step=pattern.steps[index];
                const auto edited=static_cast<std::uint8_t>((step&127)|(paintOn ? 0 : 128));
                changed |= step!=edited;
                step=edited;
                continue;
            }
            auto& step = height==rows ? pattern.steps[index] : gateValue(pattern.articulation[index], gateField);
            const auto edited = static_cast<std::uint8_t>(height==rows ? (step & 128) | values[col] : values[col]);
            changed |= step != edited;
            step = edited;
        }
        return changed;
    }

private:
    std::array<int, columns> values{};
    float height = rows;
    float previousX = 0;
    float previousY = 0;
    bool inside = false;
    bool paintOn = false;
    float curveInset = 0;
    float curveSpan = 1;
    float curveSnap = curveZeroSnap;

    void begin(int editMemory, int firstStep, float gridHeight, float x, float y)
    {
        memory = editMemory;
        first = firstStep;
        focus = firstStep;
        height = gridHeight;
        values.fill(-1);
        inside = false;
        add(x, y);
    }

    void set(int col, float y)
    {
        if (rhythm!=RhythmField::None) {
            values[col]=int(paintOn);
        } else if (curve >= 0) {
            values[col] = curveValueAt(y, curveInset, curveSpan, curveSnap);
        } else if (height==rows) {
            const int note = base + rows - 1 - std::clamp(static_cast<int>(y), 0, rows - 1);
            if (note>127) return;
            values[col] = note;
        } else {
            const int low = gateMinimum(gateField);
            const int high = gateMaximum(gateField);
            values[col] = low + int((1-std::clamp(y,0.f,1.f))*(high-low)+.5f);
        }
        focus = first + col;
    }

    void segment(float x, float y)
    {
        const int from = static_cast<int>(previousX);
        const int to = std::clamp(static_cast<int>(x), 0, columns - 1);
        const int direction = to > from ? 1 : -1;
        if (from != to) {
            for (int col = from + direction; col != to; col += direction) {
                const float fraction = (col + .5f - previousX) / (x - previousX);
                set(col, previousY + fraction * (y - previousY));
            }
        }
        set(to, y);
    }
};

} // namespace tensor

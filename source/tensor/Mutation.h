#pragma once

#include "Random.h"

namespace tensor {

// Stable B6 identifiers, independent of localized names.
enum class ScaleId { Ionian, Dorian, Phrygian, Lydian, Mixolydian, Aeolian, Locrian,
    MajorPentatonic, MinorPentatonic, MinorBlues, HarmonicMinor, MelodicMinorAscending,
    WholeTone, DiminishedHalfWhole, DiminishedWholeHalf, Count };
constexpr int scaleCount = static_cast<int>(ScaleId::Count);
struct Scale { const char* name; int count; int intervals[8]; };
constexpr Scale scales[scaleCount]{
    {"Ionian",7,{0,2,4,5,7,9,11}}, {"Dorian",7,{0,2,3,5,7,9,10}},
    {"Phrygian",7,{0,1,3,5,7,8,10}}, {"Lydian",7,{0,2,4,6,7,9,11}},
    {"Mixolydian",7,{0,2,4,5,7,9,10}}, {"Aeolian",7,{0,2,3,5,7,8,10}},
    {"Locrian",7,{0,1,3,5,6,8,10}}, {"Major Pentatonic",5,{0,2,4,7,9}},
    {"Minor Pentatonic",5,{0,3,5,7,10}}, {"Minor Blues",6,{0,3,5,6,7,10}},
    {"Harmonic Minor",7,{0,2,3,5,7,8,11}},
    {"Melodic Minor Ascending",7,{0,2,3,5,7,9,11}},
    {"Whole Tone",6,{0,2,4,6,8,10}},
    {"Diminished Half-Whole",8,{0,1,3,4,6,7,9,10}},
    {"Diminished Whole-Half",8,{0,2,3,5,6,8,9,11}},
};

enum class Distribution { Near };
struct MutationSettings {
    bool enabled = false;
    int probability = 0;
    int range = 2;
    int root = 0;
    ScaleId scale = ScaleId::Ionian;
    Distribution distribution = Distribution::Near;
    bool valid() const {
        return probability >= 0 && probability <= 100 && range >= 0 && range <= 12 &&
            root >= 0 && root < 12 && static_cast<int>(scale) >= 0 &&
            static_cast<int>(scale) < scaleCount && distribution == Distribution::Near;
    }
};

inline int floorDivide(int a, int b) { return a / b - (a % b < 0 ? 1 : 0); }
inline int degreeNote(int degree, const MutationSettings& settings)
{
    const auto& scale = scales[static_cast<int>(settings.scale)];
    const int octave = floorDivide(degree, scale.count);
    return settings.root + 12 * octave + scale.intervals[degree - octave * scale.count];
}
inline int nearestDegree(int note, const MutationSettings& settings)
{
    const auto& scale = scales[static_cast<int>(settings.scale)];
    const int octave = floorDivide(note - settings.root, 12);
    const int pitchClass = note - settings.root - octave * 12;
    int index = 0;
    while (index + 1 < scale.count && scale.intervals[index + 1] <= pitchClass) ++index;
    const int lower = octave * scale.count + index;
    return note - degreeNote(lower, settings) <= degreeNote(lower + 1, settings) - note ? lower : lower + 1;
}
inline int transposeDegree(int original, int displacement, const MutationSettings& settings)
{
    return degreeNote(nearestDegree(original, settings) + displacement, settings);
}

struct MutationCandidates {
    int offsets[24]{};
    unsigned weights[24]{};
    int count = 0;
    unsigned total = 0;
};
inline MutationCandidates mutationCandidates(const int* notes, int count, const MutationSettings& settings)
{
    MutationCandidates candidates;
    if (!settings.valid() || count <= 0) return candidates;
    // Stable ascending enumeration -R..-1,+1..+R; integer weights 2^(12-|d|).
    for (int d = -settings.range; d <= settings.range; ++d) {
        if (d == 0) continue;
        bool valid = true;
        for (int i = 0; i < count; ++i) {
            const int note = transposeDegree(notes[i], d, settings);
            if (note < 0 || note > 127) { valid = false; break; }
        }
        if (!valid) continue;
        const unsigned weight = 1u << (12 - (d < 0 ? -d : d));
        candidates.offsets[candidates.count] = d;
        candidates.weights[candidates.count++] = weight;
        candidates.total += weight;
    }
    return candidates;
}

enum class MutationReason { Disabled, ProbabilityZero, RangeZero, NoCandidates,
    ProbabilityRejected, Selected, GateRejected, TemporalSuppression, CycleFallback };
struct MutationChoice {
    int displacement = 0;
    bool selected = false;
    std::uint32_t word = 0;
    MutationReason reason = MutationReason::Disabled;
};
inline MutationChoice selectMutation(const int* notes, int count, const MutationSettings& settings, RandomDomains& rng)
{
    MutationChoice choice;
    if (!settings.enabled || !settings.valid()) return choice;
    if (settings.probability == 0) { choice.reason = MutationReason::ProbabilityZero; return choice; }
    if (settings.range == 0) { choice.reason = MutationReason::RangeZero; return choice; }
    const auto candidates = mutationCandidates(notes, count, settings);
    if (!candidates.count) { choice.reason = MutationReason::NoCandidates; return choice; }
    choice.word = rng.next(RandomDomain::Pitch);
    const std::uint64_t threshold = (static_cast<std::uint64_t>(settings.probability) << 32u) / 100u;
    if (choice.word >= threshold) { choice.reason = MutationReason::ProbabilityRejected; return choice; }
    unsigned bucket = static_cast<unsigned>(static_cast<std::uint64_t>(choice.word) * candidates.total / threshold);
    for (int i = 0; i < candidates.count; ++i) {
        if (bucket < candidates.weights[i]) {
            choice.displacement = candidates.offsets[i];
            choice.selected = true;
            choice.reason = MutationReason::Selected;
            break;
        }
        bucket -= candidates.weights[i];
    }
    return choice;
}

// Runtime evidence, never persisted into a pattern or consulted by the scheduler.
struct PitchObservation {
    int recorded = 0, snapshot = 0, computed = 0, emitted = 0;
    MutationChoice choice;
    bool applied = false;
};

} // namespace tensor

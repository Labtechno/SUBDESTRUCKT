#pragma once

#include <cstddef>
#include <cstdint>
#include "Random.h"
#include "Mutation.h"
#include "Drift.h"

namespace tensor {

constexpr int memoryCount = 16;
constexpr int stepCount = 64;
constexpr double quarter = 15360;
constexpr int batchFrames = 64;
constexpr double stepTicks = quarter / 4; // B1: fixed sixteenth notes.
constexpr int divisionCount = 11;
constexpr double divisionTicks[divisionCount]{30720, 15360, 7680, 3840, 1920, 960,
                                             10240, 5120, 2560, 1280, 640};
// CV A, B, C, D. Only A and B belong to the B1-B5 pattern string, RANDOM V1-V5
// and ALTER V1/V2; C and D are stored in their own per-memory string (BETA-05).
constexpr int curveCount = 4;
constexpr int legacyCurveCount = 2;
// Timing group 0 is Pitch/Gate, then one group per curve.
constexpr int timingGroupCount = 1 + curveCount;
struct Timing {
    int division = 3;
    int swing = 0;
    bool swung[timingGroupCount]{true, true, true, true, true};
};
enum class ResyncState { Idle, Pending, Applied, Unavailable };
// Stable song values. Missing properties and native instances remain Legacy.
enum class MusicalPolicy { Legacy = 0, LogicalV1 = 1 };
constexpr int curveMax = 65535;
constexpr std::size_t legacySize = 4 + 2 * stepCount;
constexpr std::size_t b2Size = legacySize + 2 + 4 * stepCount * legacyCurveCount;
constexpr std::size_t b3Size = b2Size + 4 * stepCount;
constexpr std::size_t encodedSize = b3Size + 2 * stepCount; // B5: one probability byte per step.
// BETA-05 "C1": 'C','1', modes byte (bit 0 = C, bit 1 = D linear), then C and D values.
constexpr int extraCurveCount = curveCount - legacyCurveCount;
constexpr std::size_t extraCurvesSize = 4 + 4 * stepCount * extraCurveCount;

constexpr int commandWidth = 32;
constexpr int commandSerialCount = 131072;
constexpr int runAction = 16;
constexpr int resetAction = 17;
constexpr int resyncAction = 18;
constexpr int commandCount = commandWidth * commandSerialCount;

bool newerCommand(int serial, int acknowledged);
int issueCommand(int previous, int acknowledged, int action);

struct Curve {
    std::uint16_t original[stepCount]{};
    bool linear = false;
    double value(int step) const { return original[step] / double(curveMax); }
};

struct GateArticulation {
    std::uint8_t level = 100;
    std::uint8_t lengthPercent = 50;
    bool tie = false;
    std::uint8_t probability = 100;
};

struct Pattern {
    std::uint8_t length = 16;
    // High bit is Gate; lower seven bits are MIDI pitch, even on a rest.
    std::uint8_t steps[stepCount]{};
    GateArticulation articulation[stepCount];
    Curve curves[curveCount];
    Pattern();
};

// B1-B5 string: notes, Gate, CV A/B. Leaves result's CV C/D untouched.
bool decodePattern(const char* data, std::size_t size, Pattern& result);
void encodePattern(const Pattern& pattern, char (&data)[encodedSize + 1]);
// C1 string: CV C/D only. Empty = flat zero, stepped. Leaves everything else untouched.
bool decodeExtraCurves(const char* data, std::size_t size, Pattern& result);
void encodeExtraCurves(const Pattern& pattern, char (&data)[extraCurvesSize + 1]);

inline RandomDomain curveDomain(int group)
{
    constexpr RandomDomain domains[curveCount]{RandomDomain::CurveA, RandomDomain::CurveB,
                                               RandomDomain::CurveC, RandomDomain::CurveD};
    return domains[group];
}

struct ManualMemory {
    int selected = 0;
    void apply(int memory) { selected = memory; }
};

struct Transport {
    bool playing = false;
    bool loopEnabled = false;
    double position = 0;
    double barStart = 0;
    double loopStart = 0;
    double loopEnd = 0;
    double tempo = 120;
    int numerator = 4;
    int denominator = 4;
    // BETA-05 B2A.2 (DP-1): Reason is the pattern authority. hostPattern = false (default)
    // keeps the historical request()/NEXT path used by the native engine tests and the
    // golden trace; the realtime Device always passes Reason's values.
    bool hostPattern = false;
    int patternIndex = 0;     // /transport/pattern_index: 0-15 (A1-B8) or kJBox_NoPatternIndex (-1)
    double patternStart = 0;  // /transport/pattern_start_pos (PPQ), phase anchor of the pattern
    // BETA-05 B3A.1: host Run/Stop requests received in this batch (Combinator "Run Pattern
    // Devices", Reason Stop). Events, derived by the Device from the change of the
    // /transport/request_run and request_stop counters, as in the SDK SimplePatternPlayer.
    bool requestRun = false;
    bool requestStop = false;
    double barLength() const;
};

struct Output {
    double pitch = 0;
    double gate = 0;
    double curves[curveCount]{};
};

// BETA-05 A8: CV OUTPUT ON/OFF. Applied to the emitted values only, after all
// musical processing: an OFF curve sends exactly 0 V while the engine (Drift,
// RNG, observations, NOTE/GATE and other curves) runs exactly as when ON.
inline Output applyOutputSwitches(Output emitted, const bool (&on)[curveCount])
{
    for (int i = 0; i < curveCount; ++i)
        if (!on[i]) emitted.curves[i] = 0;
    return emitted;
}

class Sequencer {
public:
    Pattern patterns[memoryCount];
    ManualMemory manual;
    int playPattern = 0;
    int next = -1;
    // B2A.2: Reason index -1. Nothing plays; playPattern keeps the last memory played.
    bool noPattern = false;
    int step = -1;
    bool localRun = false;
    bool running = false;
    ResyncState resyncState = ResyncState::Idle;

    explicit Sequencer(double sampleRate) : sampleRate_(sampleRate) {}
    void setPolicy(MusicalPolicy policy);
    MusicalPolicy policy() const { return policy_; }
#ifdef TENSOR_H1B_OBSERVER
    // Native evidence only; absent from the SDK binary and production benchmark.
    struct Decision { int memory, step; bool start, active, accepted, emitted; int pitch;
        double heldPitch, emittedPitch; bool allowed; };
    void (*decisionObserver)(const Decision&, const RandomDomains&, void*) = nullptr;
    void* observerContext = nullptr;
#endif
    void setSampleRate(double sampleRate);
    void request(int memory);
    // B2A.2: pattern requested by Reason (-1 = none), the one waiting for its boundary
    // (-1 = none) and whether a pattern is actually being played.
    int requested() const { return requested_; }
    int pendingMemory() const;
    bool sounding() const { return running && !noPattern; }
    void setTiming(const Timing& timing);
    void setGeneration(std::uint32_t seed, bool locked);
    const RandomDomains& random() const { return random_; }
    void setMutation(const MutationSettings& settings) { if (settings.valid()) mutation_ = settings; }
    const PitchObservation& pitchObservation() const { return pitchObservation_; }
    void setCurveGeneration(int group, const CurveGeneration& settings) {
        if (group >= 0 && group < curveCount) drift_[group].configure(settings);
    }
    const DriftProcessor& drift(int group) const { return drift_[group]; }
    const CurveObservation& curveObservation(int group) const { return curveObservation_[group]; }
    double stepFraction() const;
    // Effective step duration in PPQ (the RATE division accepted by setTiming).
    double stepDuration() const { return duration_; }
    void requestResync(bool bar);
    Output render(const Transport& transport, bool toggleRun, bool reset, bool silence = false);

private:
    struct PhraseStep {
        std::uint8_t noteAndActive = 0;
        GateArticulation articulation;
    };

    struct Phrase {
        PhraseStep steps[stepCount];
        int length = 0;
        bool continuous = false;
        bool engaged = false;
        bool accepted = true;
        MutationSettings mutation;
        MutationChoice choice;
        std::uint8_t pitches[stepCount]{};
        bool mutationApplied = false;
        void capture(const Pattern& pattern);
        void choose(int start, RandomDomains& rng);
        void compute(int start);
    };

    struct CurveSegment {
        double start = 0;
        double end = 0;
        double elapsed = 0;
        double duration = stepTicks;
        double origin = 0;
        double driftStart = 0;
        double driftEnd = 0;
        double sampled = 0;
        bool linear = false;
        bool bipolar = false;
    };

    void boundary();
    void switchPattern();
    void place(double now, double tick, bool soft);
    void restart();
    void releaseGate();
    void visitGate(int previousStep, double ticksPerBatch, double eventDuration, bool allowAttack = true);
    void visitLogicalGate(int previousStep, double tick, double interval, bool allowAttack, bool emissionOnly = false);
    void logicalGateOff(int percent, double tick, double interval);
    int nextAttackBatches(double tick) const;
    void scheduleGateOff(int percent, double ticksPerBatch, double eventDuration);
    void visitCurve(int group, double eventDuration, bool engaged = true);
    void updateCurve(int group);
    Output output_{};
    MusicalPolicy policy_ = MusicalPolicy::Legacy;
    Phrase logicalPhrase_;
    bool logicalAudible_ = false;
    bool logicalPendingAttack_ = false;
    int highBatches_ = 0; // Saturates at minimum ON; no unbounded uptime counter.
    CurveSegment curves_[curveCount];
    DriftProcessor drift_[curveCount];
    CurveObservation curveObservation_[curveCount];
    Phrase phrase_;
    RandomDomains random_;
    MutationSettings mutation_;
    PitchObservation pitchObservation_;
    bool locked_ = true;
    double sampleRate_;
    double toStep_ = 0;
    Timing timing_;
    double duration_ = stepTicks;
    bool odd_ = false;
    bool haveVisit_ = false;
    // Only the first Gate visit after an interruption may wait for minimum OFF.
    bool restartAttack_ = false;
    int restartWaitBatches_ = 0;
    bool fired_[timingGroupCount]{};
    int precedingStep_ = -1;
    bool resyncBar_ = false;
    double resyncAge_ = 0;
    double localPosition_ = 0;
    int gateOffInBatches_ = 0;
    // Initial hypothesis for B3's front protection at 64 frames per batch.
    static constexpr int minOnBatches = 2;
    static constexpr int minOffBatches = 2;
    int lowBatches_ = minOffBatches;
    double localBarPhase_ = 0;
    double localBarLength_ = quarter * 4;
    Transport previous_{};
    bool havePrevious_ = false;
    bool hostPaused_ = false;
    bool initialBoundary_ = true;
    // B2A.2 native pattern authority (only once a host Transport was received).
    bool hostMode_ = false;
    int requested_ = 0;
    double hostStart_ = 0;       // Latest /transport/pattern_start_pos.
    double activeAnchor_ = 0;    // Anchor of the pattern being played (latched at its switch).
    double lastStepTime_ = 0;    // Song position of the last anchored step start.
    bool placePending_ = false;
    // B3A.2: a RATE change rescaled the current step; under an anchor its end is moved to
    // the next step start of the new grid at the following render.
    bool retimePending_ = false;
};

} // namespace tensor

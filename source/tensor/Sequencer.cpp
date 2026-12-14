#include "Sequencer.h"
#include <cmath>

namespace tensor {

bool newerCommand(int serial, int acknowledged)
{
    // The document can replay old parameter values through Undo and Redo.
    const int distance = (serial + commandSerialCount - acknowledged) % commandSerialCount;
    return distance > 0 && distance < commandSerialCount / 2;
}

int issueCommand(int previous, int acknowledged, int action)
{
    const int pending = previous / commandWidth;
    const int latest = newerCommand(pending, acknowledged) ? pending : acknowledged;
    return ((latest + 1) % commandSerialCount) * commandWidth + action;
}

Pattern::Pattern()
{
    for (auto& step : steps) step = 60;
}

namespace {
int hex(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int byte(const char* data)
{
    const int hi = hex(data[0]);
    const int lo = hex(data[1]);
    return hi < 0 || lo < 0 ? -1 : 16 * hi + lo;
}

void writeByte(char* out, unsigned value)
{
    out[0] = "0123456789ABCDEF"[value >> 4];
    out[1] = "0123456789ABCDEF"[value & 15];
}
}

bool decodePattern(const char* data, std::size_t size, Pattern& result)
{
    if (size == 0) {
        Pattern empty;
        for (int i = legacyCurveCount; i < curveCount; ++i) empty.curves[i] = result.curves[i];
        result = empty;
        return true;
    }
    if (size != legacySize && size != b2Size && size != b3Size && size != encodedSize) return false;
    const char version = size == legacySize ? '1' : size == b2Size ? '2' : size == b3Size ? '3' : '5';
    if (data[0] != 'B' || data[1] != version) return false;
    const int length = byte(data + 2);
    if (length < 1 || length > stepCount) return false;
    Pattern decoded;
    decoded.length = static_cast<std::uint8_t>(length);
    for (int i = 0; i < stepCount; ++i) {
        const int value = byte(data + 4 + 2 * i);
        if (value < 0) return false;
        decoded.steps[i] = static_cast<std::uint8_t>(value);
    }
    if (size >= b2Size) {
        const int modes = byte(data + legacySize);
        if (modes < 0 || modes >= (1 << legacyCurveCount)) return false;
        const char* position = data + legacySize + 2;
        for (int i = 0; i < legacyCurveCount; ++i) {
            auto& curve = decoded.curves[i];
            curve.linear = (modes & (1 << i)) != 0;
            for (auto& original : curve.original) {
                const int hi = byte(position);
                const int lo = byte(position + 2);
                if (hi < 0 || lo < 0) return false;
                original = static_cast<std::uint16_t>(hi * 256 + lo);
                position += 4;
            }
        }
    }
    if (size >= b3Size) {
        const char* position = data + b2Size;
        for (auto& gate : decoded.articulation) {
            const int level = byte(position);
            const int flags = byte(position + 2);
            const int lengthPercent = flags & 127;
            if (level < 1 || level > 127 || flags < 0 || lengthPercent < 1 || lengthPercent > 99) return false;
            gate = {static_cast<std::uint8_t>(level), static_cast<std::uint8_t>(lengthPercent), (flags & 128) != 0};
            position += 4;
        }
    }
    if (size == encodedSize) {
        for (int i = 0; i < stepCount; ++i) {
            const int probability = byte(data + b3Size + 2 * i);
            if (probability < 0 || probability > 100) return false;
            decoded.articulation[i].probability = static_cast<std::uint8_t>(probability);
        }
    }
    for (int i = legacyCurveCount; i < curveCount; ++i) decoded.curves[i] = result.curves[i];
    result = decoded;
    return true;
}

void encodePattern(const Pattern& pattern, char (&data)[encodedSize + 1])
{
    data[0] = 'B';
    data[1] = '5';
    writeByte(data + 2, pattern.length);
    for (int i = 0; i < stepCount; ++i) writeByte(data + 4 + 2 * i, pattern.steps[i]);
    unsigned modes = 0;
    char* position = data + legacySize + 2;
    for (int i = 0; i < legacyCurveCount; ++i) {
        const auto& curve = pattern.curves[i];
        if (curve.linear) modes |= 1u << i;
        for (auto original : curve.original) {
            writeByte(position, original >> 8);
            writeByte(position + 2, original & 255);
            position += 4;
        }
    }
    writeByte(data + legacySize, modes);
    for (const auto& gate : pattern.articulation) {
        writeByte(position, gate.level);
        writeByte(position + 2, gate.lengthPercent | (gate.tie ? 128 : 0));
        position += 4;
    }
    for (const auto& gate : pattern.articulation) {
        writeByte(position, gate.probability);
        position += 2;
    }
    data[encodedSize] = '\0';
}

bool decodeExtraCurves(const char* data, std::size_t size, Pattern& result)
{
    Curve decoded[extraCurveCount];
    if (size != 0) {
        if (size != extraCurvesSize || data[0] != 'C' || data[1] != '1') return false;
        const int modes = byte(data + 2);
        if (modes < 0 || modes >= (1 << extraCurveCount)) return false;
        const char* position = data + 4;
        for (int i = 0; i < extraCurveCount; ++i) {
            decoded[i].linear = (modes & (1 << i)) != 0;
            for (auto& original : decoded[i].original) {
                const int hi = byte(position);
                const int lo = byte(position + 2);
                if (hi < 0 || lo < 0) return false;
                original = static_cast<std::uint16_t>(hi * 256 + lo);
                position += 4;
            }
        }
    }
    for (int i = 0; i < extraCurveCount; ++i) result.curves[legacyCurveCount + i] = decoded[i];
    return true;
}

void encodeExtraCurves(const Pattern& pattern, char (&data)[extraCurvesSize + 1])
{
    data[0] = 'C';
    data[1] = '1';
    unsigned modes = 0;
    char* position = data + 4;
    for (int i = 0; i < extraCurveCount; ++i) {
        const auto& curve = pattern.curves[legacyCurveCount + i];
        if (curve.linear) modes |= 1u << i;
        for (auto original : curve.original) {
            writeByte(position, original >> 8);
            writeByte(position + 2, original & 255);
            position += 4;
        }
    }
    writeByte(data + 2, modes);
    data[extraCurvesSize] = '\0';
}

double Transport::barLength() const
{
    return numerator > 0 && denominator > 0 ? 4 * quarter * numerator / denominator : 4 * quarter;
}

void Sequencer::request(int memory)
{
    if (memory >= 0 && memory < memoryCount) next = memory;
}

int Sequencer::pendingMemory() const
{
    if (!hostMode_) return next;
    return running && requested_ >= 0 && (noPattern || requested_ != playPattern) ? requested_ : -1;
}

void Sequencer::setPolicy(MusicalPolicy policy)
{
    if ((policy != MusicalPolicy::Legacy && policy != MusicalPolicy::LogicalV1) || policy == policy_) return;
    releaseGate();
    logicalPhrase_.engaged = false;
    logicalPendingAttack_ = false;
    policy_ = policy;
    // Explicit policy edits/Undo release the old voice. No reseed, clock reset,
    // replay of an already consumed visit, or implicit pattern migration.
}

void Sequencer::setTiming(const Timing& timing)
{
    if (timing.division < 0 || timing.division >= divisionCount ||
        timing.swing < 0 || timing.swing > 100) return;
    const double duration = divisionTicks[timing.division];
    // Rescale only the uncommitted step clock. Gate OFF owns its countdown.
    toStep_ *= duration / duration_;
    if (duration != duration_ && running && step >= 0) retimePending_ = true;
    for (int i = 0; i < curveCount; ++i) {
        if (!running || step < 0 || (timing.division == timing_.division &&
            timing.swing == timing_.swing && timing.swung[i + 1] == timing_.swung[i + 1])) continue;
        auto& segment = curves_[i];
        const double progress = segment.elapsed / segment.duration;
        segment.origin += (1 - segment.origin) * (progress < 1 ? progress : 1);
        const double amount = timing.swung[i + 1] ? timing.swing / 300.0 : 0;
        const double remaining = fired_[i + 1] ? toStep_ + (odd_ ? 0 : amount * duration) :
            toStep_ - duration + (odd_ ? amount * duration : 0);
        segment.duration = remaining > 0 ? remaining : 1;
        segment.elapsed = 0;
    }
    duration_ = duration;
    timing_ = timing;
}

void Sequencer::requestResync(bool bar)
{
    resyncBar_ = bar;
    resyncAge_ = 0;
    resyncState = ResyncState::Pending;
}

void Sequencer::setGeneration(std::uint32_t seed, bool locked)
{
    if (seed != random_.seed()) {
        random_.reset(seed);
        for (auto& processor : drift_) processor.resetOrigin();
    }
    locked_ = locked;
}
double Sequencer::stepFraction() const
{
    return step < 0 ? 0 : 1 - toStep_ / duration_;
}
void Sequencer::setSampleRate(double sampleRate)
{
    if (sampleRate <= 0 || sampleRate == sampleRate_) return;
    const double remaining = gateOffInBatches_ * sampleRate / sampleRate_;
    gateOffInBatches_ = static_cast<int>(remaining);
    if (gateOffInBatches_ < remaining) ++gateOffInBatches_;
    sampleRate_ = sampleRate;
}

void Sequencer::restart()
{
    logicalPhrase_.engaged = false;
    logicalPendingAttack_ = false;
    step = -1;
    toStep_ = 0;
    // A true restart/recognized Seek begins the first Swing phase.
    // Loop and memory boundaries deliberately do not call restart().
    odd_ = false;
    haveVisit_ = false;
    restartAttack_ = true;
    restartWaitBatches_ = 0;
    for (auto& fired : fired_) fired = true;
    releaseGate();
}

void Sequencer::releaseGate()
{
    logicalAudible_ = false;
    highBatches_ = 0;
    if (output_.gate != 0) lowBatches_ = 0;
    output_.gate = 0;
    gateOffInBatches_ = 0;
    phrase_.engaged = false;
}

// B2A.2: applies Reason's requested pattern (single authority; nothing else selects one).
// Index -1: no new step, the Gate closes (a Tie is interrupted), NOTE CV and CV A-D hold.
void Sequencer::switchPattern()
{
    if (requested_ < 0) {
        if (noPattern) return;
        noPattern = true;
        logicalPhrase_.engaged = false;
        logicalPendingAttack_ = false;
        releaseGate();
        step = -1;
        toStep_ = 0;
        for (auto& fired : fired_) fired = true;
        return;
    }
    if (!noPattern && requested_ == playPattern) return;
    noPattern = false;
    playPattern = requested_;
    activeAnchor_ = hostStart_;
    logicalPhrase_.engaged = false;
    logicalPendingAttack_ = false;
    releaseGate();
    restartAttack_ = true;
    restartWaitBatches_ = 0;
    step = -1;
    toStep_ = 0;
    for (auto& fired : fired_) fired = true;
    placePending_ = true;
}

// B2A.2: positions the engine at song position `now` in the pattern anchored at
// activeAnchor_ (Reason playing). Step k = floor((now - anchor) / step duration); the
// Swing parity is k's, so it alternates continuously from the anchor. An event of the
// current step is played only if it is less than one batch late, which is when it would
// have fired anyway; older events are skipped, never replayed (no extra draw). `soft`
// (loop wrap) keeps an engaged phrase when the new step directly follows the old one.
void Sequencer::place(double now, double tick, bool soft)
{
    const auto& pattern = patterns[playPattern];
    const double elapsed = now - activeAnchor_;
    const double k = std::floor(elapsed / duration_ + 1e-9);
    const double within = elapsed - k * duration_ > 0 ? elapsed - k * duration_ : 0;
    const int length = pattern.length;
    const double wrapped = std::fmod(k, double(length));
    const int target = static_cast<int>(wrapped < 0 ? wrapped + length : wrapped);
    const int previous = step;
    precedingStep_ = soft && previous >= 0 && (target == 0 ? previous == length - 1 : previous == target - 1)
        ? previous : -1;
    step = target;
    odd_ = std::fmod(std::fabs(k), 2.0) == 1.0;
    haveVisit_ = true;
    toStep_ = duration_ - within;
    lastStepTime_ = activeAnchor_ + k * duration_;
    for (int group = 0; group < timingGroupCount; ++group) {
        const double amount = timing_.swung[group] ? timing_.swing / 300.0 : 0;
        const double offset = odd_ ? amount * duration_ : 0;
        fired_[group] = within - offset >= tick - 1e-8;
    }
}

void Sequencer::boundary()
{
    if (hostMode_) {
        switchPattern();
        return;
    }
    if (next < 0) return;
    manual.apply(next);
    next = -1;
    if (playPattern == manual.selected) return;
    playPattern = manual.selected;
    logicalPhrase_.engaged = false;
    logicalPendingAttack_ = false;
    releaseGate();
    restartAttack_ = true;
    restartWaitBatches_ = 0;
    // The boundary replaces the next step. Its attack is evaluated once.
    step = -1;
    toStep_ = 0;
    for (auto& fired : fired_) fired = true;
}

void Sequencer::Phrase::capture(const Pattern& pattern)
{
    length = pattern.length;
    continuous = true;
    for (int i = 0; i < length; ++i) {
        steps[i] = {pattern.steps[i], pattern.articulation[i]};
        continuous &= (steps[i].noteAndActive & 128) && steps[i].articulation.tie;
    }
}

void Sequencer::Phrase::choose(int start, RandomDomains& rng)
{
    int notes[stepCount];
    int count = 0;
    for (int n = 0; n < length; ++n) {
        const auto& current = steps[(start + n) % length];
        if (!(current.noteAndActive & 128)) break;
        notes[count++] = current.noteAndActive & 127;
        if (!current.articulation.tie) break;
    }
    choice = selectMutation(notes, count, mutation, rng);
    compute(start);
}

void Sequencer::Phrase::compute(int start)
{
    for (int i = 0; i < length; ++i) pitches[i] = steps[i].noteAndActive & 127;
    mutationApplied = mutation.enabled && choice.selected;
    if (!mutationApplied) return;
    // Validate the entire reachable phrase before using even its first mutated note.
    for (int n = 0; n < length; ++n) {
        const int index = (start + n) % length;
        const auto& current = steps[index];
        if (!(current.noteAndActive & 128)) break;
        const int note = transposeDegree(current.noteAndActive & 127, choice.displacement, mutation);
        if (note < 0 || note > 127) { mutationApplied = false; break; }
        if (!current.articulation.tie) break;
    }
    if (!mutationApplied) return;
    for (int n = 0; n < length; ++n) {
        const int index = (start + n) % length;
        const auto& current = steps[index];
        if (!(current.noteAndActive & 128)) break;
        pitches[index] = static_cast<std::uint8_t>(transposeDegree(current.noteAndActive & 127, choice.displacement, mutation));
        if (!current.articulation.tie) break;
    }
}

void Sequencer::scheduleGateOff(int percent, double ticksPerBatch, double eventDuration)
{
    // The attack-time step duration determines the deadline. Floor plus one
    // retains B2's half-step rounding at the default 50 percent.
    const int duration = static_cast<int>(eventDuration * percent / 100 / ticksPerBatch) + 1;
    gateOffInBatches_ = duration < minOnBatches ? minOnBatches : duration;
}

void Sequencer::visitGate(int previousStep, double ticksPerBatch, double eventDuration, bool allowAttack)
{
    if (policy_ == MusicalPolicy::LogicalV1) {
        visitLogicalGate(previousStep, ticksPerBatch, eventDuration, allowAttack);
        return;
    }
    const auto& pattern = patterns[playPattern];
    if (phrase_.engaged) {
        const int expected = previousStep + 1 < phrase_.length ? previousStep + 1 : 0;
        if (step != expected) {
            releaseGate();
            return;
        }
        // The previous cycle already committed its outgoing Tie to step 1.
        if (step == 0 && phrase_.continuous) {
            phrase_.capture(pattern);
            phrase_.mutation = mutation_;
            phrase_.compute(0); // Retain the original decision/displacement; never resample.
        }
        const auto& current = phrase_.steps[step];
        if (!(current.noteAndActive & 128)) {
            releaseGate();
            return;
        }
        if (phrase_.accepted) {
            output_.pitch = phrase_.pitches[step] / 127.0;
            pitchObservation_ = {pattern.steps[step] & 127, current.noteAndActive & 127,
                phrase_.pitches[step], phrase_.pitches[step], phrase_.choice, phrase_.mutationApplied};
            if (phrase_.choice.selected && !phrase_.mutationApplied)
                pitchObservation_.choice.reason = MutationReason::CycleFallback;
        }
        if (!current.articulation.tie) {
            phrase_.engaged = false;
            if (phrase_.accepted) scheduleGateOff(current.articulation.lengthPercent, ticksPerBatch, eventDuration);
        }
        return;
    }

    const auto current = pattern.steps[step];
    if (!(current & 128)) {
        releaseGate();
        return;
    }
    if (!allowAttack || output_.gate != 0 || lowBatches_ < minOffBatches) {
        pitchObservation_ = {current & 127, current & 127, current & 127,
            static_cast<int>(output_.pitch * 127 + 0.5), MutationChoice{}, false};
        pitchObservation_.choice.reason = MutationReason::TemporalSuppression;
        return;
    }

    const auto& articulation = pattern.articulation[step];
    const bool accepted = random_.gate(articulation.probability);
    if (!accepted) {
        // Preserve B5's muted phrase, with no PITCH selection or consumption.
        if (articulation.tie) {
            phrase_.capture(pattern);
            phrase_.engaged = true;
            phrase_.accepted = false;
            phrase_.choice = MutationChoice{};
        }
        pitchObservation_ = {current & 127, current & 127, current & 127,
            static_cast<int>(output_.pitch * 127 + 0.5), MutationChoice{}, false};
        pitchObservation_.choice.reason = MutationReason::GateRejected;
        return;
    }
    Phrase committed;
    committed.capture(pattern);
    committed.mutation = mutation_;
    committed.choose(step, random_);
    if (articulation.tie) {
        phrase_ = committed;
        phrase_.engaged = true;
        phrase_.accepted = true;
    }
    output_.pitch = committed.pitches[step] / 127.0;
    pitchObservation_ = {current & 127, current & 127, committed.pitches[step],
        committed.pitches[step], committed.choice, committed.mutationApplied};
    output_.gate = articulation.level / 127.0;
    lowBatches_ = 0;
    if (!articulation.tie) {
        scheduleGateOff(articulation.lengthPercent, ticksPerBatch, eventDuration);
    }
}

int Sequencer::nextAttackBatches(double tick) const
{
    // Only the immediate next potential unlinked attack can constrain a <=99%
    // Gate. A Rest or probability zero is not an anticipated attack. No RNG peek.
    if (logicalPhrase_.engaged || step < 0) return 0x3fffffff;
    const auto& p = patterns[playPattern];
    const bool currentPending = !fired_[0];
    const int index = currentPending ? step : (step + 1 < p.length ? step + 1 : 0);
    if (!(p.steps[index] & 128) || p.articulation[index].probability == 0) return 0x3fffffff;
    const double amount = timing_.swung[0] ? timing_.swing / 300.0 : 0;
    const double distance = currentPending ? toStep_ - duration_ + (odd_ ? amount * duration_ : 0) :
        toStep_ + (odd_ ? 0 : amount * duration_);
    const int batches = static_cast<int>(std::ceil((distance - 1e-8) / tick));
    return batches > 0 ? batches : 0;
}

void Sequencer::logicalGateOff(int percent, double tick, double interval)
{
    scheduleGateOff(percent, tick, interval);
    // At a visit fired_[0] is not yet set. Temporarily expose the following
    // event to the common live planner; restore the scheduler's ownership.
    const bool fired = fired_[0];
    fired_[0] = true;
    const int budget = nextAttackBatches(tick) - minOffBatches;
    fired_[0] = fired;
    const int minimum = minOnBatches - highBatches_;
    const int limit = budget > minimum ? budget : minimum;
    if (gateOffInBatches_ > limit) gateOffInBatches_ = limit;
    if (gateOffInBatches_ <= 0) releaseGate();
}

void Sequencer::visitLogicalGate(int previousStep, double tick, double interval, bool allowAttack, bool emissionOnly)
{
#ifdef TENSOR_H1B_OBSERVER
    const double heldPitch = output_.pitch;
#endif
    const auto& pattern = patterns[playPattern];
    bool start = emissionOnly || !logicalPhrase_.engaged;
    if (!start) {
        const int expected = previousStep + 1 < logicalPhrase_.length ? previousStep + 1 : 0;
        if (step != expected) {
            logicalPhrase_.engaged = false;
            releaseGate();
            return;
        }
        if (step == 0 && logicalPhrase_.continuous) {
            logicalPhrase_.capture(pattern);
            logicalPhrase_.mutation = mutation_;
            logicalPhrase_.compute(0); // Same cyclic decision 40, including silent phrases.
        }
    } else if (!emissionOnly) {
        logicalPhrase_.capture(pattern);
        logicalPhrase_.accepted = false;
        logicalPhrase_.choice = MutationChoice{};
        logicalPhrase_.mutationApplied = false;
    }
    const auto& current = logicalPhrase_.steps[step];
    const bool active = (current.noteAndActive & 128) != 0;
    if (start && active && !emissionOnly) {
        logicalPhrase_.accepted = random_.gate(current.articulation.probability);
        if (logicalPhrase_.accepted) {
            logicalPhrase_.mutation = mutation_;
            logicalPhrase_.choose(step, random_);
        }
    }
    const bool accepted = active && logicalPhrase_.accepted;
    logicalPhrase_.engaged = active && current.articulation.tie;
    if (!active) {
        // H1-B owner arbitration: a live grid edit may advance this Rest.
        // Consume it now, hold Pitch, and delay only its physical falling edge
        // until minimum ON. This cannot authorize a later/new rising edge.
        logicalAudible_ = false;
        if (output_.gate != 0 && highBatches_ < minOnBatches)
            gateOffInBatches_ = minOnBatches - highBatches_;
        else releaseGate();
    } else if (start) {
        logicalAudible_ = false;
        // The event is decided even if expired or electrically inadmissible.
        // A new finite voice must fit minimum ON before its next visit (Rest
        // included). Ties need no internal edge, so their phrase can outlive it.
        const double amount = timing_.swung[0] ? timing_.swing / 300.0 : 0;
        const double remaining = toStep_ + (odd_ ? 0 : amount * duration_);
        bool fits = std::ceil((remaining - 1e-8) / tick) >= minOnBatches;
        if (current.articulation.tie) {
            fits = true;
            // An inaudible/expired tied onset cannot create a one-batch pulse
            // just before a known Rest. This bounded scan draws no randomness.
            for (int n = 1; n <= logicalPhrase_.length; ++n) {
                const auto& future = logicalPhrase_.steps[(step + n) % logicalPhrase_.length];
                if (future.noteAndActive & 128) continue;
                const bool futureOdd = odd_ != (n % 2 != 0);
                const double restDistance = toStep_ + (n - 1) * duration_ +
                    (futureOdd ? amount * duration_ : 0);
                fits = std::ceil((restDistance - 1e-8) / tick) >= minOnBatches;
                break;
            }
        }
        if (accepted && allowAttack && fits && output_.gate == 0 && lowBatches_ >= minOffBatches) {
            output_.gate = current.articulation.level / 127.0;
            highBatches_ = 0;
            lowBatches_ = 0;
            logicalAudible_ = true;
        }
    }
    if (active && accepted && logicalAudible_ && output_.gate != 0) {
        output_.pitch = logicalPhrase_.pitches[step] / 127.0;
        if (!current.articulation.tie) logicalGateOff(current.articulation.lengthPercent, tick, interval);
    }
    if (active) {
        const int original = current.noteAndActive & 127;
        const int selected = accepted ? logicalPhrase_.pitches[step] : original;
        pitchObservation_ = {pattern.steps[step] & 127, original, selected,
            static_cast<int>(output_.pitch * 127 + 0.5), logicalPhrase_.choice, logicalPhrase_.mutationApplied};
        if (!accepted) pitchObservation_.choice.reason = MutationReason::GateRejected;
        else if (!logicalAudible_) pitchObservation_.choice.reason = MutationReason::TemporalSuppression;
        else if (logicalPhrase_.choice.selected && !logicalPhrase_.mutationApplied)
            pitchObservation_.choice.reason = MutationReason::CycleFallback;
    }
#ifdef TENSOR_H1B_OBSERVER
    if (decisionObserver && !emissionOnly) {
        const Decision decision{playPattern, step, start, active, accepted,
            active && logicalAudible_ && output_.gate != 0,
            active && accepted ? logicalPhrase_.pitches[step] : current.noteAndActive & 127,
            heldPitch, output_.pitch, allowAttack};
        decisionObserver(decision, random_, observerContext);
    }
#endif
}

void Sequencer::visitCurve(int group, double eventDuration, bool engaged)
{
    const auto& pattern = patterns[playPattern];
    const int following = step + 1 < pattern.length ? step + 1 : 0;
    const auto& original = pattern.curves[group];
    const double start = original.value(step);
    const double previousDrift = curves_[group].driftEnd;
    if (engaged) drift_[group].commit(random_, curveDomain(group));
    auto& segment = curves_[group];
    segment = {start, original.linear ? original.value(following) : start, 0, eventDuration};
    segment.linear = original.linear;
    segment.bipolar = drift_[group].settings.bipolar;
    segment.driftStart = original.linear ? previousDrift : drift_[group].drift();
    segment.driftEnd = drift_[group].drift();
    segment.sampled = DriftProcessor::generate(start, drift_[group].gain() * segment.driftEnd);
    if (engaged) {
        auto& observed = curveObservation_[group];
        observed.step = step;
        observed.memory = playPattern;
        ++observed.event;
    } else {
        // No played-step claim for a skipped/expired scheduler visit.
        curveObservation_[group].step = -1;
        curveObservation_[group].memory = -1;
    }
    updateCurve(group);
}

void Sequencer::updateCurve(int group)
{
    const auto& segment = curves_[group];
    const double fraction = segment.elapsed / segment.duration;
    const double phase = segment.origin + (1 - segment.origin) * (fraction < 1 ? fraction : 1);
    auto& observed = curveObservation_[group];
    observed.original = segment.start + (segment.end - segment.start) * phase;
    const double contribution = segment.driftStart + (segment.driftEnd - segment.driftStart) * phase;
    observed.generated = segment.linear ? DriftProcessor::generate(observed.original,
        drift_[group].gain() * contribution) : segment.sampled;
    observed.emitted = drift_[group].output(observed.generated, segment.bipolar);
    output_.curves[group] = observed.emitted;
}
Output Sequencer::render(const Transport& t, bool toggleRun, bool reset, bool silence)
{
    if (output_.gate != 0 && highBatches_ < minOnBatches) ++highBatches_;
    if (output_.gate == 0 && lowBatches_ < minOffBatches) ++lowBatches_;
    const bool hostStarted = t.playing && !previous_.playing;
    if (hostStarted) hostPaused_ = false;
    if (toggleRun) {
        if (t.playing) hostPaused_ = !hostPaused_;
        else localRun = !localRun;
    }
    if (t.hostPattern) {
        // B3A.1 (checklist 113-114): a Stop request, or Reason's transport stopping, stops
        // TENSOR whatever started it (Local RUN included). A Run request starts it: a Local
        // RUN while Reason is stopped, the end of a pause while Reason plays. Both in one
        // batch: Stop wins (no order given by the SDK). Repeating a state is harmless, so
        // nothing ever starts twice. Loops, seeks and clip changes carry no request.
        const bool hostStopped = havePrevious_ && previous_.playing && !t.playing;
        if (t.requestStop || hostStopped) {
            localRun = false;
            if (t.playing) hostPaused_ = true;
        } else if (t.requestRun) {
            if (t.playing) hostPaused_ = false;
            else localRun = true;
        }
    }
    const bool wasRunning = running;
    running = t.playing ? !hostPaused_ : localRun;
    if (t.hostPattern) {
        hostMode_ = true;
        requested_ = t.patternIndex >= 0 && t.patternIndex < memoryCount ? t.patternIndex : -1;
        hostStart_ = t.patternStart;
    }
    const bool host = hostMode_ && t.hostPattern;
    const double tick = t.tempo * quarter * batchFrames / (60 * sampleRate_);
    const double displacement = t.position - previous_.position;
    const double delta = displacement < 0 ? -displacement : displacement;
    const double oldTick = previous_.tempo * quarter * batchFrames / (60 * sampleRate_);
    const double tolerance = 2 * (tick > oldTick ? tick : oldTick) + 2;
    const bool jumped = havePrevious_ && t.playing && previous_.playing &&
        (displacement < 0 || delta > tolerance);
    const bool wrapped = jumped && t.loopEnabled && t.loopEnd > t.loopStart &&
        previous_.position >= t.loopEnd - tolerance && previous_.position <= t.loopEnd &&
        t.position >= t.loopStart && t.position <= t.loopStart + tolerance;
    const bool hostBoundary = t.playing && running &&
        ((hostStarted && t.position == t.barStart) ||
         (previous_.playing && !jumped && t.barStart > previous_.barStart) ||
         (wrapped && t.loopStart == t.barStart));
    const bool enteringLocal = !t.playing && (!wasRunning || previous_.playing);
    bool barBoundary = hostBoundary;
    const bool beatBoundary = t.playing &&
        ((!jumped && previous_.playing && std::floor(t.position / quarter) >
            std::floor(previous_.position / quarter)) ||
         (wrapped && std::fmod(t.loopStart, quarter) == 0));
    bool quantizedBoundary = resyncBar_ ? barBoundary : beatBoundary;
    previous_ = t;
    havePrevious_ = true;

    if (reset) {
        if (locked_) {
            random_.reset(random_.seed());
            for (auto& processor : drift_) processor.resetOrigin();
            // New segments start at the deterministic Drift origin after Locked Reset.
            for (auto& segment : curves_) segment.driftEnd = 0;
        }
        odd_ = false;
        haveVisit_ = false;
        resyncState = ResyncState::Idle;
    }
    if (!running) {
        restart();
        if (!t.playing) {
            localBarPhase_ = 0;
            initialBoundary_ = true;
        }
        // B2A.2: nothing plays, so nothing waits for a boundary; start applies it anyway.
        if (host) switchPattern();
        placePending_ = false;
        return output_;
    }
    // Accumulate elapsed *running* musical time once, independently of replan/seek.
    // OFF resets its elapsed clock and freezes its memory, so reactivation has no catch-up.
    // B2A.2: Drift holds, like the CV outputs, while Reason's index is -1.
    if (wasRunning && !reset && !(host && noPattern))
        for (auto& processor : drift_) processor.advance(tick / quarter, batchFrames / sampleRate_);
    const bool wasHigh = output_.gate != 0;
    // B2A.2: Reason PLAY taking over a Local RUN restarts on Reason's anchor (one reading).
    const bool takeover = host && hostStarted && wasRunning;
    if (!wasRunning || reset || (jumped && !wrapped) || takeover) {
        restart();
        if (host) placePending_ = true;
    }
    if (host && t.playing && (!wasRunning || jumped || takeover)) {
        // Start, Seek and loop wrap: Reason's pattern applies at once, at the phase of
        // its anchor. A wrap keeps an engaged phrase only on a contiguous step.
        switchPattern();
        placePending_ = true;
    }
    const bool softPlace = host && wrapped && !reset;
    if (hostBoundary) boundary();
    // The pattern being played follows a new anchor (Pattern Offset, next clip of the
    // same pattern); a pending pattern latches its own anchor at its switch.
    if (host && !noPattern && requested_ == playPattern) activeAnchor_ = hostStart_;
    if (!t.playing) {
        const double length = t.barLength();
        if (enteringLocal) {
            // B2A.2: Reason STOP handing over to a Local RUN starts from the local start,
            // like any Local RUN start (the Reason anchor no longer applies).
            if (host && wasRunning) restart();
            localBarPhase_ = 0;
            localPosition_ = 0;
            initialBoundary_ = true;
        } else if (length != localBarLength_) {
            localBarPhase_ *= length / localBarLength_;
        }
        localBarLength_ = length;
        if (initialBoundary_ || localBarPhase_ + 1e-7 >= length) {
            if (!initialBoundary_) {
                localBarPhase_ = localBarPhase_ >= length ? localBarPhase_ - length : 0;
            }
            initialBoundary_ = false;
            boundary();
            barBoundary = true;
        }
        quantizedBoundary = resyncBar_ ? barBoundary :
            std::floor(localPosition_ / quarter) > std::floor((localPosition_ - tick) / quarter);
        localBarPhase_ += tick;
        localPosition_ += tick;
        // Local RUN: Reason's position is frozen; the local start and local bars keep the
        // historical A4 grid. The anchor is used only while Reason plays.
        placePending_ = false;
    }
    if (host && noPattern) return output_;
    // B2A.2: under Reason the phase is imposed by the anchor, so RESYNC has nothing to align.
    const bool anchored = host && t.playing;

    if (resyncState == ResyncState::Pending) {
        if (!resyncBar_ && t.playing && t.loopEnabled && t.loopEnd > t.loopStart &&
            t.position >= t.loopStart && t.position < t.loopEnd &&
            std::ceil(t.loopStart / quarter) * quarter >= t.loopEnd) {
            resyncState = ResyncState::Unavailable;
        }
        if (quantizedBoundary && resyncAge_ >= 2 * tick) {
            // Advance exactly once at the quantized frontier. Neither the
            // logical identity nor the alternation is restarted.
            if (!anchored) {
                toStep_ = 0;
                for (auto& fired : fired_) fired = true;
            }
            resyncState = ResyncState::Applied;
        }
        resyncAge_ += tick;
    }
    if (policy_ == MusicalPolicy::LogicalV1 && output_.gate != 0 && gateOffInBatches_ > 0) {
        // New policy only: an engaged simple/terminal Gate may be shortened,
        // never extended, when a live grid change brings a potential edge closer.
        const int budget = nextAttackBatches(tick) - minOffBatches;
        const int minimum = minOnBatches - highBatches_;
        const int limit = (budget > minimum ? budget : minimum) + 1;
        if (gateOffInBatches_ > limit) gateOffInBatches_ = limit;
    }
    if (gateOffInBatches_ > 0 && --gateOffInBatches_ == 0) releaseGate();
    if (silence) {
        logicalPhrase_.engaged = false;
        logicalPendingAttack_ = false;
        releaseGate();
        restartAttack_ = false;
        restartWaitBatches_ = 0;
    }
    // Reset retains the last CV until the first visit on the following batch.
    if (reset || ((jumped && !wrapped) && wasHigh)) return output_;
    if (anchored && placePending_) {
        place(t.position, tick, softPlace);
        placePending_ = false;
        retimePending_ = false;
    }
    if (anchored && retimePending_ && step >= 0) {
        // B3A.2: after a RATE change the current step ends on the next step start of the
        // anchored grid of the new division (not on the rescaled old fraction), so the next
        // step is the anchor's one: no late step, no skipped step. Curve segments shift by
        // the same amount. Outside an anchor (Local RUN, engine tests) nothing changes.
        double gridStart = activeAnchor_ + std::ceil((t.position - activeAnchor_) / duration_ - 1e-9) * duration_;
        while (gridStart <= lastStepTime_ + 1e-6) gridStart += duration_;
        const double shift = gridStart - t.position - toStep_;
        toStep_ += shift;
        for (auto& segment : curves_) {
            segment.duration += shift;
            if (segment.duration < 1) segment.duration = 1;
        }
    }
    retimePending_ = false;

    while (toStep_ <= 1e-8) {
        // A slot shorter than a batch can expire before its delayed events
        // become observable. Consume its identity, rests and tied endings,
        // while suppressing new attacks whose complete slot has elapsed.
        if (step >= 0) {
            logicalPendingAttack_ = false;
            // A pending first visit cannot cross into the following logical slot.
            restartAttack_ = false;
            restartWaitBatches_ = 0;
            for (int group = 0; group < timingGroupCount; ++group) {
                if (fired_[group]) continue;
                const double amount = timing_.swung[group] ? timing_.swing / 300.0 : 0;
                const double interval = duration_ * (odd_ ? 1 - amount : 1 + amount);
                if (group == 0) {
                    const bool continuation = policy_ == MusicalPolicy::Legacy ? phrase_.engaged : false;
                    visitGate(precedingStep_, tick, interval, false);
                    if (continuation && gateOffInBatches_ > 0) releaseGate();
                } else {
                    visitCurve(group - 1, interval, false); // Expired: no definitive draw or Drift update.
                    curves_[group - 1].elapsed = duration_ - toStep_ - (odd_ ? amount * duration_ : 0);
                }
            }
        }
        const auto& pattern = patterns[playPattern];
        precedingStep_ = step;
        if (anchored) {
            // B2A.2: the next step is the anchor's step at this boundary, so Length, RATE
            // or anchor changes re-align to Reason's grid without a restart. Never twice
            // the same step start (no replayed draw).
            const double boundaryTime = t.position + toStep_;
            double k = std::floor((boundaryTime - activeAnchor_) / duration_ + 0.5);
            while (activeAnchor_ + k * duration_ <= lastStepTime_ + 1e-6) k += 1;
            const double cycle = std::fmod(k, double(pattern.length));
            step = static_cast<int>(cycle < 0 ? cycle + pattern.length : cycle);
            odd_ = std::fmod(std::fabs(k), 2.0) == 1.0;
            haveVisit_ = true;
            for (auto& fired : fired_) fired = false;
            lastStepTime_ = activeAnchor_ + k * duration_;
            toStep_ = lastStepTime_ + duration_ - t.position;
            continue;
        }
        step = step + 1 < pattern.length ? step + 1 : 0;
        if (haveVisit_) odd_ = !odd_;
        haveVisit_ = true;
        for (auto& fired : fired_) fired = false;
        toStep_ += duration_;
    }
    const double phase = 1 - toStep_ / duration_;
    for (int group = 0; group < timingGroupCount; ++group) {
        const double amount = timing_.swung[group] ? timing_.swing / 300.0 : 0;
        const double offset = odd_ ? amount : 0;
        const bool pendingReady = group == 0 && logicalPendingAttack_ &&
            output_.gate == 0 && lowBatches_ >= minOffBatches;
        if (group == 0 && logicalPendingAttack_ && !pendingReady) ++restartWaitBatches_;
        if ((!fired_[group] && phase + 1e-10 >= offset) || pendingReady) {
            const double eventDuration = duration_ * (odd_ ? 1 - amount : 1 + amount);
            if (group == 0) {
                const bool active = (patterns[playPattern].steps[step] & 128) != 0;
                const int missingLow = minOffBatches - lowBatches_;
                if (!silence && restartAttack_ && active && output_.gate == 0 &&
                    missingLow > 0 && toStep_ + 1e-8 >= (missingLow + minOnBatches) * tick) {
                    // Keep this one event unfired. No Gate/Pitch decision until eligible.
                    if (policy_ == MusicalPolicy::LogicalV1) {
                        // The musical visit is consumed NOW, even while the first
                        // physical edge waits (H1-A restart recovery). Never redraw.
                        visitLogicalGate(precedingStep_, tick, eventDuration, false);
                        fired_[group] = true;
                        logicalPendingAttack_ = logicalPhrase_.accepted;
                        if (!logicalPendingAttack_) {
                            restartAttack_ = false;
                            restartWaitBatches_ = 0;
                            continue;
                        }
                    }
                    ++restartWaitBatches_;
                    continue;
                }
                const bool deferred = restartWaitBatches_ != 0;
                const bool fits = !deferred || toStep_ + 1e-8 >= minOnBatches * tick;
                if (!silence) {
                    if (pendingReady) visitLogicalGate(precedingStep_, tick, eventDuration, fits, true);
                    else visitGate(precedingStep_, tick, eventDuration, fits);
                }
                logicalPendingAttack_ = false;
                if (deferred && output_.gate != 0 && gateOffInBatches_ > 0) {
                    // Retain the musical OFF deadline, subject to the minimum ON.
                    gateOffInBatches_ -= restartWaitBatches_;
                    if (gateOffInBatches_ < minOnBatches) gateOffInBatches_ = minOnBatches;
                    const int remaining = static_cast<int>((toStep_ + 1e-8) / tick);
                    if (gateOffInBatches_ > remaining) gateOffInBatches_ = remaining;
                }
                restartAttack_ = false;
                restartWaitBatches_ = 0;
            } else {
                visitCurve(group - 1, eventDuration);
            }
            fired_[group] = true;
        } else if (group > 0) {
            updateCurve(group - 1);
        }
    }
    for (auto& segment : curves_) segment.elapsed += tick;
    toStep_ -= tick;    return output_;
}

} // namespace tensor

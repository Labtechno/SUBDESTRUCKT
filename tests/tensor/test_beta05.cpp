// BETA-05 lot A, part 1: four-curve engine (A1) and C/D serialization (A2).
#include "../re/TENSOR/Sequencer.h"
#include "../re/TENSOR/RandomPatternV5.h"
#include "test_assertions.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

using namespace tensor;

namespace {

struct Hash {
    std::uint64_t value = UINT64_C(14695981039346656037);
    void mix(const void* p, std::size_t n)
    {
        auto* b = static_cast<const unsigned char*>(p);
        for (std::size_t i = 0; i < n; ++i) value = (value ^ b[i]) * UINT64_C(1099511628211);
    }
};

void fillLegacy(Sequencer& s)
{
    for (int m = 0; m < memoryCount; ++m) {
        auto& p = s.patterns[m];
        p.length = static_cast<std::uint8_t>(5 + 7 * m % 60);
        for (int i = 0; i < stepCount; ++i) {
            p.steps[i] = static_cast<std::uint8_t>(((i * 7 + m) % 3 ? 128 : 0) | (40 + (i * 5 + m) % 40));
            p.articulation[i].probability = static_cast<std::uint8_t>((i * 13 + m) % 101);
            p.articulation[i].lengthPercent = static_cast<std::uint8_t>(1 + (i * 17) % 99);
            p.articulation[i].tie = (i + m) % 9 == 0;
            for (int c = 0; c < legacyCurveCount; ++c)
                p.curves[c].original[i] = static_cast<std::uint16_t>((i * 2654435761u + c * 977 + m) & 0xFFFF);
        }
        p.curves[0].linear = m % 2 == 0;
        p.curves[1].linear = m % 3 == 0;
    }
}

void fillExtra(Sequencer& s)
{
    for (int m = 0; m < memoryCount; ++m)
        for (int c = legacyCurveCount; c < curveCount; ++c) {
            auto& curve = s.patterns[m].curves[c];
            curve.linear = (m + c) % 2 == 0;
            for (int i = 0; i < stepCount; ++i)
                curve.original[i] = static_cast<std::uint16_t>((i * 40503u + c * 7919u + m * 31u) & 0xFFFF);
        }
}

CurveGeneration active(int probability, int deviation, int speed, bool bipolar, int level)
{
    CurveGeneration g;
    g.enabled = true;
    g.probability = probability;
    g.deviation = deviation;
    g.speed = speed;
    g.bipolar = bipolar;
    g.level = level;
    return g;
}

// Same scenario as the 4537d93 golden trace (BETA-04 engine, two curves).
// withExtra: CV C/D carry data, generation, swing and their own RNG domains.
std::uint64_t legacyTrace(bool withExtra)
{
    Hash h;
    for (int policy = 0; policy < 2; ++policy)
    for (int scenario = 0; scenario < 4; ++scenario) {
        Sequencer s(48000);
        s.setPolicy(policy ? MusicalPolicy::LogicalV1 : MusicalPolicy::Legacy);
        fillLegacy(s);
        if (withExtra) fillExtra(s);
        MutationSettings mutation;
        mutation.enabled = scenario & 1;
        mutation.probability = 60;
        mutation.range = 5;
        s.setMutation(mutation);
        for (int c = 0; c < legacyCurveCount; ++c)
            s.setCurveGeneration(c, active(c ? 100 : 55, 70, 2 + c, c == 1, c ? 80 : 100));
        if (withExtra) {
            s.setCurveGeneration(2, active(35, 90, 1, true, 60));
            s.setCurveGeneration(3, active(100, 40, 6, false, 100));
        }
        s.setGeneration(1234u + scenario, scenario < 2);
        Timing timing;
        timing.division = scenario == 3 ? 7 : 3;
        timing.swing = scenario * 30;
        timing.swung[1] = scenario != 2;
        if (withExtra) timing.swung[3] = scenario % 2 == 0;
        s.setTiming(timing);
        Transport t;
        t.playing = true;
        t.tempo = 123;
        for (int batch = 0; batch < 60000; ++batch) {
            t.position = batch * t.tempo * quarter * batchFrames / (60 * 48000.0);
            t.barStart = t.barLength() * static_cast<long long>(t.position / t.barLength());
            if (batch % 5000 == 2500) s.request((batch / 5000) % memoryCount);
            const auto out = s.render(t, false, batch == 31111);
            h.mix(&out.pitch, sizeof out.pitch);
            h.mix(&out.gate, sizeof out.gate);
            h.mix(&out.curves[0], sizeof out.curves[0]);
            h.mix(&out.curves[1], sizeof out.curves[1]);
        }
        for (int d = 0; d < historicalRandomDomainCount; ++d) {
            const auto state = s.random().state(static_cast<RandomDomain>(d));
            const auto count = s.random().count(static_cast<RandomDomain>(d));
            h.mix(&state, sizeof state);
            h.mix(&count, sizeof count);
        }
        for (int c = 0; c < legacyCurveCount; ++c) {
            const auto fixed = s.drift(c).fixedDrift();
            h.mix(&fixed, sizeof fixed);
        }
        if (withExtra) {
            assert(s.random().count(RandomDomain::CurveC) > 0 && s.random().count(RandomDomain::CurveD) > 0);
            assert(s.drift(2).fixedDrift() != 0 && s.drift(3).fixedDrift() != 0);
        } else {
            assert(s.random().count(RandomDomain::CurveC) == 0 && s.random().count(RandomDomain::CurveD) == 0);
        }
    }
    return h.value;
}

// Golden value printed by the same scenario compiled against 4537d93 (BETA-04 engine).
constexpr std::uint64_t goldenTrace = UINT64_C(0xa2c12039b3ac96e1);

void historicalStreams()
{
    assert(legacyTrace(false) == goldenTrace);
    assert(legacyTrace(true) == goldenTrace); // Active C/D never perturb A/B, NOTE/GATE or RNG 0-4.
    std::puts("A1 golden trace: A/B, NOTE/GATE, RNG domains 0-4 identical to 4537d93 (C/D idle and active)");
}

void domains()
{
    static_assert(randomDomainCount == 7 && historicalRandomDomainCount == 5, "Domain layout");
    static_assert(static_cast<int>(RandomDomain::Composition) == 4, "Frozen domain IDs");
    assert(curveDomain(0) == RandomDomain::CurveA && curveDomain(1) == RandomDomain::CurveB);
    assert(curveDomain(2) == RandomDomain::CurveC && curveDomain(3) == RandomDomain::CurveD);
    // Historical first words (test_b5) remain, C/D get new distinct streams.
    const std::uint32_t historical[]{0x478241fbu, 0x491940adu, 0x78dd7fa3u, 0x710e8fd5u, 0xc9d392a6u};
    RandomDomains rng(UINT32_MAX);
    std::uint32_t words[randomDomainCount];
    for (int d = 0; d < randomDomainCount; ++d) words[d] = rng.next(static_cast<RandomDomain>(d));
    for (int d = 0; d < historicalRandomDomainCount; ++d) assert(words[d] == historical[d]);
    // BETA-05 contract: first CurveC/CurveD words at seed UINT32_MAX.
    assert(words[5] == 0xa6af2a8bu && words[6] == 0x08712a11u);
    for (int a = 0; a < randomDomainCount; ++a)
        for (int b = a + 1; b < randomDomainCount; ++b) assert(words[a] != words[b]);
    // Consuming C/D never moves another domain.
    RandomDomains left(77), right(77);
    for (int i = 0; i < 1000; ++i) { left.next(RandomDomain::CurveC); left.next(RandomDomain::CurveD); }
    for (int d = 0; d < historicalRandomDomainCount; ++d) {
        const auto id = static_cast<RandomDomain>(d);
        assert(left.state(id) == right.state(id) && left.count(id) == 0);
    }
    assert(left.count(RandomDomain::CurveC) == 1000 && left.count(RandomDomain::CurveD) == 1000);
    std::printf("A1 domains: C first=%08x D first=%08x, independent of 0-4\n",
                static_cast<unsigned>(words[5]), static_cast<unsigned>(words[6]));
}

Transport running(int batch, double tempo = 120)
{
    Transport t;
    t.playing = true;
    t.tempo = tempo;
    t.position = batch * tempo * quarter * batchFrames / (60 * 48000.0);
    t.barStart = t.barLength() * static_cast<long long>(t.position / t.barLength());
    return t;
}

void perCurveOutput()
{
    // Each of the four curves emits its own data with STEPPED/LINEAR, UNI/BI and OUTPUT.
    for (int target = 0; target < curveCount; ++target)
    for (int mode = 0; mode < 4; ++mode) {
        const bool linear = mode & 1, bipolar = mode & 2;
        Sequencer s(48000);
        auto& p = s.patterns[0];
        p.length = 4;
        for (int c = 0; c < curveCount; ++c) {
            for (int i = 0; i < 4; ++i)
                p.curves[c].original[i] = static_cast<std::uint16_t>(c == target ? i * 21845 : 30000 + c);
            p.curves[c].linear = c == target && linear;
        }
        CurveGeneration g;
        g.bipolar = bipolar;
        g.level = 50;
        s.setCurveGeneration(target, g);
        int seenSteps = 0;
        double lastMid = -9;
        for (int batch = 0; batch < 2000; ++batch) {
            const auto out = s.render(running(batch), false, false);
            if (s.step < 0) continue;
            const auto& o = s.curveObservation(target);
            const double unipolar = linear ? o.original : p.curves[target].value(s.step);
            // Level ramps over 10 ms; after that OUTPUT 50 is exact.
            if (batch > 20) {
                const double expected = 0.5 * (bipolar ? 2 * unipolar - 1 : unipolar);
                assert(std::fabs(out.curves[target] - expected) < 1e-12);
                if (!linear) assert(o.original == p.curves[target].value(s.step));
            }
            for (int c = 0; c < curveCount; ++c)
                if (c != target) assert(out.curves[c] == (30000 + c) / double(curveMax));
            if (linear && s.stepFraction() > 0.4 && s.stepFraction() < 0.6) lastMid = o.original;
            if (o.step == 3) ++seenSteps;
        }
        assert(seenSteps > 0);
        if (linear) assert(lastMid > 0 && lastMid < 1); // Interpolated between steps.
    }
    std::puts("A1 per-curve output: A-D STEPPED/LINEAR x UNI/BI x OUTPUT, others untouched");
}

void independentGeneration()
{
    // Enabling generation on one curve only consumes that curve's domain.
    for (int target = 0; target < curveCount; ++target) {
        Sequencer s(48000);
        fillLegacy(s);
        fillExtra(s);
        s.setCurveGeneration(target, active(100, 80, 0, false, 100));
        s.setGeneration(99, true);
        for (int batch = 0; batch < 20000; ++batch) s.render(running(batch), false, false);
        for (int c = 0; c < curveCount; ++c) {
            const auto count = s.random().count(curveDomain(c));
            assert(c == target ? count > 0 : count == 0);
            assert(c == target ? s.drift(c).fixedDrift() != 0 : s.drift(c).fixedDrift() == 0);
            const auto& o = s.curveObservation(c);
            assert(c == target ? true : o.generated == o.original);
        }
        assert(s.random().count(RandomDomain::Composition) == 0);
    }
    // Identical settings on C and D still give distinct, reproducible streams.
    Sequencer a(48000), b(48000);
    Sequencer* pair[]{&a, &b};
    for (auto* s : pair) {
        fillExtra(*s);
        for (int c = 0; c < curveCount; ++c) s->setCurveGeneration(c, active(70, 100, 1, false, 100));
        s->setGeneration(5, true);
    }
    for (int batch = 0; batch < 20000; ++batch) {
        const auto x = a.render(running(batch), false, false);
        const auto y = b.render(running(batch), false, false);
        for (int c = 0; c < curveCount; ++c) assert(x.curves[c] == y.curves[c]);
    }
    assert(a.drift(2).fixedDrift() != a.drift(3).fixedDrift());
    assert(a.random().state(RandomDomain::CurveC) != a.random().state(RandomDomain::CurveD));
    // Locked Reset restores C/D origins and streams like A/B.
    a.render(running(20000), false, true);
    assert(a.random().count(RandomDomain::CurveC) == 0 && a.random().count(RandomDomain::CurveD) == 0);
    assert(a.drift(2).fixedDrift() == 0 && a.drift(3).fixedDrift() == 0);
    std::puts("A1 generation: one domain per curve, reproducible, Locked Reset on C/D");
}

void perCurveSwing()
{
    // Swing applies per group: C swung, D straight, same data.
    Sequencer s(48000);
    auto& p = s.patterns[0];
    p.length = 2;
    for (int c = 0; c < curveCount; ++c) {
        p.curves[c].original[0] = 0;
        p.curves[c].original[1] = curveMax;
    }
    Timing timing;
    timing.swing = 100;
    timing.swung[3] = true;
    timing.swung[4] = false;
    s.setTiming(timing);
    int firstC = -1, firstD = -1, firstB = -1;
    for (int batch = 0; batch < 400 && (firstC < 0 || firstD < 0); ++batch) {
        const auto out = s.render(running(batch), false, false);
        if (firstB < 0 && out.curves[1] == 1) firstB = batch;
        if (firstC < 0 && out.curves[2] == 1) firstC = batch;
        if (firstD < 0 && out.curves[3] == 1) firstD = batch;
    }
    assert(firstD > 0 && firstC > firstD && firstB == firstC); // B and C swung by default/explicitly.
    std::printf("A1 swing: D straight at batch %d, C swung at batch %d\n", firstD, firstC);
}

void legacyCodecKeepsExtra()
{
    Pattern p;
    p.length = 9;
    p.curves[0].original[3] = 1234;
    p.curves[2].original[5] = 4321;
    p.curves[3].linear = true;
    char data[encodedSize + 1];
    encodePattern(p, data);
    Pattern target;
    target.curves[2].original[0] = 77;
    target.curves[3].original[63] = 88;
    target.curves[3].linear = true;
    assert(decodePattern(data, encodedSize, target));
    assert(target.length == 9 && target.curves[0].original[3] == 1234);
    // B5 carries only A/B: the destination's C/D are preserved, never cleared.
    assert(target.curves[2].original[0] == 77 && target.curves[2].original[5] == 0);
    assert(target.curves[3].original[63] == 88 && target.curves[3].linear);
    assert(decodePattern("", 0, target) && target.length == 16 && target.curves[2].original[0] == 77);
    // RANDOM V5 Smooth never touches C/D.
    Pattern candidate;
    for (int i = 0; i < stepCount; ++i) target.curves[2].original[i] = static_cast<std::uint16_t>(i * 1000);
    assert(generateRandomPatternV5(target, 42, RandomV3Config{}, RandomScope::All, CurveCharacter::Smooth, candidate));
    for (int c = legacyCurveCount; c < curveCount; ++c)
        assert(std::memcmp(candidate.curves[c].original, target.curves[c].original, sizeof target.curves[c].original) == 0 &&
               candidate.curves[c].linear == target.curves[c].linear);
    std::puts("A1 codec: B5 string unchanged, C/D preserved by decode and RANDOM V5");
}

bool samePattern(const Pattern& a, const Pattern& b)
{
    if (a.length != b.length || std::memcmp(a.steps, b.steps, sizeof a.steps) != 0) return false;
    for (int i = 0; i < stepCount; ++i) {
        const auto &x = a.articulation[i], &y = b.articulation[i];
        if (x.level != y.level || x.lengthPercent != y.lengthPercent || x.tie != y.tie || x.probability != y.probability)
            return false;
    }
    for (int c = 0; c < curveCount; ++c)
        if (a.curves[c].linear != b.curves[c].linear ||
            std::memcmp(a.curves[c].original, b.curves[c].original, sizeof a.curves[c].original) != 0) return false;
    return true;
}

Pattern richPattern(int m)
{
    Pattern p;
    p.length = static_cast<std::uint8_t>(m % 3 == 0 ? 1 : m % 3 == 1 ? 64 : 5 + m);
    for (int i = 0; i < stepCount; ++i) {
        // Data beyond the active length is kept as well.
        p.steps[i] = static_cast<std::uint8_t>(((i + m) % 4 ? 128 : 0) | ((m * 11 + i * 7) & 127));
        p.articulation[i] = {static_cast<std::uint8_t>(1 + (i * 3 + m) % 127),
                             static_cast<std::uint8_t>(1 + (i * 5 + m) % 99), (i + m) % 6 == 0,
                             static_cast<std::uint8_t>((i * 7 + m) % 101)};
        for (int c = 0; c < curveCount; ++c)
            p.curves[c].original[i] = static_cast<std::uint16_t>(i == 63 ? curveMax : i == 0 ? 0 :
                (m * 4099u + i * 1021u + c * 15013u) & 0xFFFF);
    }
    for (int c = 0; c < curveCount; ++c) p.curves[c].linear = ((m >> c) & 1) != 0;
    return p;
}

void serialization()
{
    static_assert(encodedSize == 1030 && extraCurvesSize == 516, "B5 and C1 sizes");
    struct Song { char pattern[memoryCount][encodedSize + 1]; char extra[memoryCount][extraCurvesSize + 1]; };
    static Song song;
    Pattern source[memoryCount];
    for (int m = 0; m < memoryCount; ++m) {
        source[m] = richPattern(m);
        encodePattern(source[m], song.pattern[m]);
        encodeExtraCurves(source[m], song.extra[m]);
        assert(std::strlen(song.pattern[m]) == encodedSize && std::strlen(song.extra[m]) == extraCurvesSize);
        assert(song.pattern[m][0] == 'B' && song.pattern[m][1] == '5');
        assert(song.extra[m][0] == 'C' && song.extra[m][1] == '1');
    }
    // Reopen: the host may deliver either property of a memory first.
    for (int order = 0; order < 2; ++order) {
        Sequencer reopened(44100);
        for (int m = 0; m < memoryCount; ++m) {
            auto& target = reopened.patterns[m];
            if (order == 0) {
                assert(decodePattern(song.pattern[m], encodedSize, target));
                assert(decodeExtraCurves(song.extra[m], extraCurvesSize, target));
            } else {
                assert(decodeExtraCurves(song.extra[m], extraCurvesSize, target));
                assert(decodePattern(song.pattern[m], encodedSize, target));
            }
            assert(samePattern(target, source[m]));
            char again[encodedSize + 1], extraAgain[extraCurvesSize + 1];
            encodePattern(target, again);
            encodeExtraCurves(target, extraAgain);
            assert(std::strcmp(again, song.pattern[m]) == 0 && std::strcmp(extraAgain, song.extra[m]) == 0);
        }
    }
    // A C/D edit leaves the B5 string byte-identical (and so the RANDOM/ALTER hashes).
    Pattern edited = source[4];
    edited.curves[2].original[10] ^= 0x5555;
    edited.curves[3].linear = !edited.curves[3].linear;
    char text[encodedSize + 1], extra[extraCurvesSize + 1];
    encodePattern(edited, text);
    encodeExtraCurves(edited, extra);
    assert(std::strcmp(text, song.pattern[4]) == 0 && std::strcmp(extra, song.extra[4]) != 0);
    std::puts("A2 round trip: 16 memories x 4 curves, all 64 steps, modes, both load orders");
}

void compatibility()
{
    // BETA-04 song: B5 string present, curves_cd absent (empty default).
    const Pattern old = richPattern(7);
    char text[encodedSize + 1];
    encodePattern(old, text);
    Pattern loaded;
    assert(decodePattern(text, encodedSize, loaded));
    assert(decodeExtraCurves("", 0, loaded));
    for (int c = legacyCurveCount; c < curveCount; ++c) {
        assert(!loaded.curves[c].linear);
        for (auto v : loaded.curves[c].original) assert(v == 0);
    }
    for (int c = 0; c < legacyCurveCount; ++c)
        assert(std::memcmp(loaded.curves[c].original, old.curves[c].original, sizeof old.curves[c].original) == 0);
    // Older B1-B3 strings keep loading through the same path.
    const std::size_t sizes[]{legacySize, b2Size, b3Size};
    for (const std::size_t size : sizes) {
        char prefix[encodedSize + 1];
        std::memcpy(prefix, text, size);
        prefix[1] = size == legacySize ? '1' : size == b2Size ? '2' : '3';
        Pattern earlier;
        assert(decodePattern(prefix, size, earlier) && earlier.length == old.length);
    }
    std::puts("A2 compatibility: BETA-04 songs open with flat, stepped C/D");
}

void refusals()
{
    const Pattern source = richPattern(9);
    char valid[extraCurvesSize + 1];
    encodeExtraCurves(source, valid);
    const Pattern untouched = richPattern(2);
    auto refused = [&](const char* data, std::size_t size) {
        Pattern target = untouched;
        const bool ok = decodeExtraCurves(data, size, target);
        assert(samePattern(target, untouched)); // Rejection never writes a partial result.
        return !ok;
    };
    assert(refused(valid, extraCurvesSize - 1));
    assert(refused(valid, encodedSize));
    char bad[extraCurvesSize + 1];
    std::memcpy(bad, valid, sizeof bad);
    bad[0] = 'B';
    assert(refused(bad, extraCurvesSize));
    std::memcpy(bad, valid, sizeof bad);
    bad[1] = '2';
    assert(refused(bad, extraCurvesSize));
    std::memcpy(bad, valid, sizeof bad);
    bad[2] = '0'; bad[3] = '4'; // Mode bit beyond D.
    assert(refused(bad, extraCurvesSize));
    std::memcpy(bad, valid, sizeof bad);
    bad[extraCurvesSize - 1] = 'z';
    assert(refused(bad, extraCurvesSize));
    // A C1 string is never accepted as a pattern, nor a B5 string as curves.
    Pattern target = untouched;
    assert(!decodePattern(valid, extraCurvesSize, target) && samePattern(target, untouched));
    char text[encodedSize + 1];
    encodePattern(source, text);
    assert(refused(text, encodedSize));
    std::puts("A2 refusals: size, header, version, modes, hex; no partial write");
}

void bipolarExtremes()
{
    // A6: stored 0 / curveMax/2 rounded / curveMax, UNI and BI, OUTPUT 100 and 50, curves A-D.
    const std::uint16_t stored[]{0, 32768, curveMax};
    const int levels[]{100, 50};
    for (int target = 0; target < curveCount; ++target)
    for (int bipolar = 0; bipolar < 2; ++bipolar)
    for (int level : levels) {
        Sequencer s(48000);
        auto& p = s.patterns[0];
        p.length = 3;
        for (int i = 0; i < 3; ++i) p.curves[target].original[i] = stored[i];
        const Pattern before = p;
        CurveGeneration g;
        g.bipolar = bipolar;
        g.level = level;
        s.setCurveGeneration(target, g);
        double seen[3]{9, 9, 9};
        for (int batch = 0; batch < 600; ++batch) {
            const auto out = s.render(running(batch), false, false);
            if (batch > 20 && s.step >= 0) seen[s.step] = out.curves[target];
        }
        const double k = level / 100.0;
        if (bipolar) {
            assert(seen[0] == -k && seen[2] == k);
            assert(std::fabs(seen[1]) <= k / curveMax + 1e-15); // Centre: 0 V within one stored unit.
        } else {
            assert(seen[0] == 0 && seen[2] == k && std::fabs(seen[1] - k * 32768 / curveMax) < 1e-15);
        }
        // Polarity is a setting: the stored curve is never rewritten.
        g.bipolar = !bipolar;
        s.setCurveGeneration(target, g);
        for (int batch = 600; batch < 700; ++batch) s.render(running(batch), false, false);
        assert(std::memcmp(p.curves[target].original, before.curves[target].original, sizeof before.curves[target].original) == 0);
    }
    std::puts("A6 bipolar: UNI 0/50/100 %, BI -100/0/+100 %, OUTPUT 50 %, A-D, data untouched by UNI/BI");
}

} // namespace

int main()
{
    domains();
    historicalStreams();
    perCurveOutput();
    independentGeneration();
    perCurveSwing();
    legacyCodecKeepsExtra();
    std::puts("BETA-05 A1 PASS");
    serialization();
    compatibility();
    refusals();
    std::puts("BETA-05 A2 PASS");
    bipolarExtremes();
    std::puts("BETA-05 A6 PASS");
}

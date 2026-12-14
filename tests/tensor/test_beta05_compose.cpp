// BETA-05 lot C-A: four-curve generators RANDOM V6 (C-A1) and ALTER V3 (C-A2).
// Historical fields are compared byte for byte with the real V5/V2 output and with
// matrix fingerprints frozen at 32fc8c1 (before C-A, V5/V2 sources unchanged since).
// C/D goldens prove stability, not musical correctness: correctness is covered by the
// property checks (range, Length, masked steps, isolation, determinism, quota).
// Run with "print" to print the fingerprints instead of checking them.
#include "../re/TENSOR/Sequencer.h"
#include "../re/TENSOR/CompositionRandom.h"
#include "../re/TENSOR/RandomPatternV6.h"
#include "../re/TENSOR/AlterPatternV3.h"
#include "test_assertions.h"

#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>

using namespace tensor;

namespace {

bool printing = false;

struct Hash {
    std::uint64_t value = UINT64_C(14695981039346656037);
    void mix(const void* p, std::size_t n)
    {
        auto* b = static_cast<const unsigned char*>(p);
        for (std::size_t i = 0; i < n; ++i) value = (value ^ b[i]) * UINT64_C(1099511628211);
    }
    void mix(const std::string& s) { mix(s.data(), s.size()); }
};

std::string b5(const Pattern& p)
{
    char text[encodedSize + 1];
    encodePattern(p, text);
    return text;
}
std::string c1(const Pattern& p)
{
    char text[extraCurvesSize + 1];
    encodeExtraCurves(p, text);
    return text;
}
bool sameCurve(const Pattern& a, const Pattern& b, int curve)
{
    return a.curves[curve].linear == b.curves[curve].linear &&
        std::memcmp(a.curves[curve].original, b.curves[curve].original, sizeof a.curves[curve].original) == 0;
}

void check(const char* name, std::uint64_t actual, std::uint64_t expected)
{
    if (printing) { std::printf("%s 0x%016llx\n", name, static_cast<unsigned long long>(actual)); return; }
    if (actual != expected)
        std::printf("%s MISMATCH 0x%016llx != 0x%016llx\n", name, static_cast<unsigned long long>(actual),
                    static_cast<unsigned long long>(expected));
    assert(actual == expected);
}

// Every field differs from one step to the next, C/D included, beyond Length too.
Pattern fixture(int length, bool emptyExtra = false)
{
    Pattern p;
    p.length = static_cast<std::uint8_t>(length);
    for (int i = 0; i < stepCount; ++i) {
        p.steps[i] = static_cast<std::uint8_t>((i % 3 ? 128 : 0) | (40 + (i * 5) % 40));
        p.articulation[i] = {static_cast<std::uint8_t>(1 + i), static_cast<std::uint8_t>(1 + (i * 17) % 99),
                             i % 4 == 1, static_cast<std::uint8_t>((i * 13) % 101)};
        for (int c = 0; c < curveCount; ++c)
            p.curves[c].original[i] = emptyExtra && c >= legacyCurveCount ? 0
                : static_cast<std::uint16_t>((i * 2654435761u + c * 977u) & 0xFFFF);
    }
    p.curves[1].linear = true;
    p.curves[3].linear = !emptyExtra;
    return p;
}

constexpr std::uint32_t seeds[]{0u, 1u, 0x12345678u, 0xFFFFFFFFu};
constexpr std::uint64_t counters[]{0u, 1u, 41u, UINT64_C(0xFFFFFFFFFFFFFFFE)};
constexpr int lengths[]{1, 2, 7, 16, 64};
const RandomV3Config configs[]{
    RandomV3Config{},
    RandomV3Config{{ScaleId::MinorBlues, 9, 30, 90, 85}, 45},
    RandomV3Config{{ScaleId::WholeTone, 3, 60, 60, 0}, 100},
};
constexpr CurveCharacter characters[]{CurveCharacter::Random, CurveCharacter::Smooth};

std::uint64_t derivedFor(std::uint32_t seed, std::uint64_t counter)
{
    CompositionOperation operation{};
    assert(prepareComposition(seed, {counter, compositionVersionV1}, operation) == CompositionResult::Ready);
    return operation.derived;
}

// ---------------------------------------------------------------- C-A1: RANDOM V6

// Fingerprint of RANDOM V5 over the matrix, all five scopes. Frozen before C-A.
std::uint64_t randomV5Matrix()
{
    Hash h;
    for (auto seed : seeds) for (auto counter : counters) for (int length : lengths)
        for (const auto& config : configs) for (auto character : characters)
            for (int s = 0; s < static_cast<int>(RandomScope::Count); ++s) {
                Pattern out;
                const bool ok = generateRandomPatternV5(fixture(length), derivedFor(seed, counter), config,
                                                        static_cast<RandomScope>(s), character, out);
                h.mix(&ok, 1);
                if (ok) h.mix(b5(out));
            }
    return h.value;
}

// Independent statement of the documented SMOOTH rule (V5 A/B, V6 C/D): circular
// (prev + 2 x value + next + 2) / 4 over the unfiltered in-Length ring.
void smoothReference(const std::uint16_t* raw, int length, std::uint16_t* out)
{
    for (int i = 0; i < length; ++i) {
        const unsigned prev = raw[i == 0 ? length - 1 : i - 1], next = raw[i + 1 == length ? 0 : i + 1];
        out[i] = static_cast<std::uint16_t>((prev + 2u * raw[i] + next + 2u) / 4u);
    }
}

void randomV6Matrix()
{
    Hash h;
    unsigned cases = 0;
    for (auto seed : seeds) for (auto counter : counters) for (int length : lengths)
        for (const auto& config : configs) for (auto character : characters) for (int empty = 0; empty < 2; ++empty)
            for (int s = 0; s < static_cast<int>(CompositionScope::Count); ++s) {
                const auto scope = static_cast<CompositionScope>(s);
                const auto input = fixture(length, empty != 0);
                const auto derived = derivedFor(seed, counter);
                Pattern v6, v5, again;
                const bool ok = generateRandomPatternV6(input, derived, config, scope, character, v6);
                assert(ok == generateRandomPatternV6(input, derived, config, scope, character, again));
                h.mix(&ok, 1);
                if (!ok) {
                    // Only V5 refusals (no admissible note) on KEYS/ALL can refuse here.
                    assert(scope == CompositionScope::All || scope == CompositionScope::Keys);
                    continue;
                }
                ++cases;
                assert(b5(v6) == b5(again) && c1(v6) == c1(again)); // Deterministic.
                // Historical fields: byte-identical to V5 for the same scope, or untouched.
                RandomScope legacy;
                if (legacyScope(scope, legacy)) {
                    assert(generateRandomPatternV5(input, derived, config, legacy, character, v5));
                    assert(b5(v6) == b5(v5));
                } else {
                    assert(b5(v6) == b5(input));
                }
                for (int c = legacyCurveCount; c < curveCount; ++c) {
                    const auto& got = v6.curves[c];
                    assert(got.linear == input.curves[c].linear); // Mode preserved.
                    for (int i = length; i < stepCount; ++i) // Masked steps untouched.
                        assert(got.original[i] == input.curves[c].original[i]);
                    if (!scopeTouchesCurve(scope, c)) { assert(sameCurve(v6, input, c)); continue; }
                    // The curve does not depend on the other curve, the scope or the input values.
                    Pattern alone, other = input;
                    for (auto& v : other.curves[5 - c].original) v = static_cast<std::uint16_t>(v ^ 0x5A5A);
                    for (int i = 0; i < length; ++i) other.curves[c].original[i] = 12345;
                    assert(generateRandomPatternV6(other, derived, config,
                        c == 2 ? CompositionScope::CurveC : CompositionScope::CurveD, character, alone));
                    for (int i = 0; i < length; ++i) assert(alone.curves[c].original[i] == got.original[i]);
                    if (character == CurveCharacter::Smooth) {
                        Pattern raw;
                        assert(generateRandomPatternV6(input, derived, config, scope, CurveCharacter::Random, raw));
                        std::uint16_t expected[stepCount];
                        smoothReference(raw.curves[c].original, length, expected);
                        for (int i = 0; i < length; ++i) assert(got.original[i] == expected[i]);
                    }
                }
                h.mix(b5(v6));
                h.mix(c1(v6));
            }
    // RANDOM V6 golden (stability): every case of the matrix, B5 and C1 strings.
    check("RANDOM V6 matrix", h.value, UINT64_C(0x5905b42b8aa9264d));
    std::printf("C-A1 matrix: %u generated cases, V5 identity, isolation, Length, SMOOTH\n", cases);
}

// Explicit vectors: seed, counter, configuration, input and expected C/D words.
void randomV6Vectors()
{
    const auto input = fixture(16);
    const auto derived = derivedFor(0x12345678u, 41);
    Pattern random, smooth;
    assert(generateRandomPatternV6(input, derived, RandomV3Config{}, CompositionScope::All, CurveCharacter::Random, random));
    assert(generateRandomPatternV6(input, derived, RandomV3Config{}, CompositionScope::All, CurveCharacter::Smooth, smooth));
    if (printing) {
        std::printf("derived 0x%016llx\n", static_cast<unsigned long long>(derived));
        for (int c = 2; c < 4; ++c) {
            std::printf("RANDOM %c:", 'A' + c);
            for (int i = 0; i < 16; ++i) std::printf(" %u", random.curves[c].original[i]);
            std::printf("\nSMOOTH %c:", 'A' + c);
            for (int i = 0; i < 16; ++i) std::printf(" %u", smooth.curves[c].original[i]);
            std::puts("");
        }
        return;
    }
    // Seed 0x12345678, counter 41, version 01 (derived 0x1cca65d7809a6e0a), default
    // configuration, fixture(16), ALL. [curve C/D][RANDOM/SMOOTH][step].
    constexpr std::uint16_t expected[2][2][16]{
        {{65345, 61028, 55362, 11081, 63669, 34618, 19896, 16560, 35516, 14687, 29298, 5102, 29710, 6598, 8516, 65114},
         {64208, 60691, 45708, 35298, 43259, 38200, 22743, 22133, 25570, 23547, 19596, 17303, 17780, 12856, 22186, 51022}},
        {{5938, 18178, 51231, 25499, 27778, 15042, 60251, 37255, 13290, 11951, 15600, 41415, 42608, 61726, 54568, 7766},
         {9455, 23381, 36535, 32502, 24024, 29528, 43200, 37013, 18947, 13198, 21142, 35260, 47089, 55157, 44657, 19010}},
    };
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 16; ++i) {
            assert(random.curves[2 + c].original[i] == expected[c][0][i]);
            assert(smooth.curves[2 + c].original[i] == expected[c][1][i]);
        }
    std::puts("C-A1 vectors: seed 0x12345678 counter 41, CV C/D RANDOM and SMOOTH");
}

void randomV6Selectors()
{
    // RND V6 field 6/7 never equal any V1-V5 selector.
    const std::uint64_t historical[]{randomV1SelectorBase + 1, randomV1SelectorBase + 2, randomV1SelectorBase + 3,
                                     randomV1SelectorBase + 4, UINT64_C(0x524E440205), compositionDomain};
    for (int c = 2; c < 4; ++c)
        for (auto h : historical) assert(randomV6CurveSelector(c) != h);
    assert(randomV6CurveSelector(2) == UINT64_C(0x524E440606) && randomV6CurveSelector(3) == UINT64_C(0x524E440607));
    // The C and D streams are distinct from each other and from the CV A/B streams.
    const auto derived = derivedFor(7, 3);
    Pcg32 a, b;
    a.seed(derived, randomV1SelectorBase + 3);
    b.seed(derived, randomV1SelectorBase + 4);
    auto c = randomV6CurveStream(derived, 2), d = randomV6CurveStream(derived, 3);
    const std::uint32_t words[]{a.next(), b.next(), c.next(), d.next()};
    for (int i = 0; i < 4; ++i) for (int j = i + 1; j < 4; ++j) assert(words[i] != words[j]);
    std::puts("C-A1 selectors: RND 0x524E440606 / 0x524E440607 distinct from V1-V5");
}

void randomV6Refusals()
{
    const auto input = fixture(16);
    const auto sentinel = fixture(9);
    Pattern target = sentinel;
    const RandomV3Config config;
    auto untouched = [&] { return b5(target) == b5(sentinel) && c1(target) == c1(sentinel); };
    assert(!generateRandomPatternV6(fixture(0), 1, config, CompositionScope::CurveC, CurveCharacter::Random, target));
    assert(!generateRandomPatternV6(fixture(65), 1, config, CompositionScope::CurveD, CurveCharacter::Random, target));
    assert(!generateRandomPatternV6(input, 1, config, CompositionScope::Count, CurveCharacter::Random, target));
    assert(!generateRandomPatternV6(input, 1, config, static_cast<CompositionScope>(-1), CurveCharacter::Random, target));
    assert(!generateRandomPatternV6(input, 1, config, CompositionScope::CurveC, static_cast<CurveCharacter>(2), target));
    RandomV3Config bad;
    bad.tiePercent = 101;
    assert(!generateRandomPatternV6(input, 1, bad, CompositionScope::CurveD, CurveCharacter::Random, target));
    // No admissible note: KEYS/ALL refused as in V5, CV C/D still generated (as V5 CV A/B).
    const RandomV3Config none{{ScaleId::Ionian, 0, 61, 61, 50}, 20};
    assert(!generateRandomPatternV6(input, 1, none, CompositionScope::All, CurveCharacter::Random, target));
    assert(!generateRandomPatternV6(input, 1, none, CompositionScope::Keys, CurveCharacter::Random, target));
    assert(untouched());
    assert(generateRandomPatternV6(input, 1, none, CompositionScope::CurveC, CurveCharacter::Random, target));
    std::puts("C-A1 refusals: Length, scope, character, configuration, no admissible note; candidate untouched");
}


// ---------------------------------------------------------------- C-A2: ALTER V3

constexpr unsigned amounts[]{0, 1, 10, 25, 50, 100};
constexpr AlterMode modes[]{AlterMode::Musical, AlterMode::Free};
constexpr std::size_t storedSizes[]{encodedSize, legacySize, 0};

// Fingerprint of ALTER V2 over the matrix, all five scopes. Frozen before C-A.
std::uint64_t alterV2Matrix()
{
    Hash h;
    for (auto seed : seeds) for (auto counter : counters) for (int length : lengths)
        for (const auto& config : configs) for (auto mode : modes) for (auto character : characters)
            for (auto amount : amounts) for (auto size : storedSizes)
                for (int s = 0; s < static_cast<int>(RandomScope::Count); ++s) {
                    Pattern out;
                    CompositionState next{};
                    const auto result = alterPatternV2(fixture(length), size, seed, {counter, compositionVersionV1},
                        config, static_cast<RandomScope>(s), mode, character, amount, out, next);
                    const auto code = static_cast<unsigned char>(result);
                    h.mix(&code, 1);
                    if (result == AlterResult::Changed) { h.mix(b5(out)); h.mix(&next.counter, 8); }
                }
    return h.value;
}

// Independent statement of the V3 curve rules, checked on every generated case.
void checkAlteredCurve(const Pattern& input, const Pattern& out, int curve, CurveCharacter character,
                       unsigned amount, bool targeted)
{
    const auto& before = input.curves[curve].original;
    const auto& after = out.curves[curve].original;
    assert(out.curves[curve].linear == input.curves[curve].linear);
    for (int i = input.length; i < stepCount; ++i) assert(after[i] == before[i]);
    if (!targeted) { assert(sameCurve(input, out, curve)); return; }
    const int length = input.length;
    unsigned changed = 0;
    for (int i = 0; i < length; ++i) {
        if (after[i] == before[i]) continue;
        ++changed;
        assert(std::abs(after[i] - before[i]) <= alterCurveRadius);
        if (character == CurveCharacter::Smooth) {
            // Towards the average of the source neighbours, never beyond it.
            const int average = (before[(i + length - 1) % length] + before[(i + 1) % length] + 1) / 2;
            if (average != before[i]) {
                const int low = average < before[i] ? average : before[i];
                const int high = average < before[i] ? before[i] : average;
                assert(after[i] >= low && after[i] <= high);
            }
        }
    }
    // Every in-Length step of a curve is eligible: quota = ceil(Length x amount / 100).
    assert(changed == (static_cast<unsigned>(length) * amount + 99) / 100);
}

void alterV3Matrix()
{
    Hash h;
    unsigned changedCases = 0;
    for (auto seed : seeds) for (auto counter : counters) for (int length : lengths)
        for (const auto& config : configs) for (auto mode : modes) for (auto character : characters)
            for (auto amount : amounts) for (auto size : storedSizes) for (int empty = 0; empty < 2; ++empty)
                for (int s = 0; s < static_cast<int>(CompositionScope::Count); ++s) {
                    const auto scope = static_cast<CompositionScope>(s);
                    const auto input = fixture(length, empty != 0);
                    const CompositionState state{counter, compositionVersionV1};
                    Pattern v3, v2, again;
                    CompositionState n3{}, n2{}, n3b{};
                    const auto r3 = alterPatternV3(input, size, seed, state, config, scope, mode, character,
                                                   amount, v3, n3);
                    assert(r3 == alterPatternV3(input, size, seed, state, config, scope, mode, character,
                                                amount, again, n3b));
                    const auto code = static_cast<unsigned char>(r3);
                    h.mix(&code, 1);
                    if (amount == 0) assert(r3 == AlterResult::NoChange);
                    // Historical part: V2 with the same arguments.
                    RandomScope legacy;
                    auto v2Result = AlterResult::NoChange;
                    if (legacyScope(scope, legacy))
                        v2Result = alterPatternV2(input, size, seed, state, config, legacy, mode, character,
                                                  amount, v2, n2);
                    const bool extra = scope == CompositionScope::All || scope >= CompositionScope::CurveC;
                    if (r3 != AlterResult::Changed) {
                        assert(v2Result == r3 || (extra && v2Result == AlterResult::NoChange && amount == 0));
                        continue;
                    }
                    ++changedCases;
                    assert(b5(v3) == b5(again) && c1(v3) == c1(again) && n3.counter == n3b.counter);
                    assert(n3.counter == counter + 1 && n3.version == compositionVersionV1); // Once.
                    assert(b5(v3) == (v2Result == AlterResult::Changed ? b5(v2) : b5(input)));
                    for (int c = legacyCurveCount; c < curveCount; ++c) {
                        checkAlteredCurve(input, v3, c, character, amount, scopeTouchesCurve(scope, c));
                        if (!scopeTouchesCurve(scope, c) || scope != CompositionScope::All) continue;
                        // ALL = the single-curve result, whatever the other fields.
                        Pattern alone, other = input;
                        CompositionState ignored{};
                        for (auto& v : other.curves[5 - c].original) v = static_cast<std::uint16_t>(v ^ 0x3C3C);
                        for (auto& step : other.steps) step ^= 128u;
                        assert(alterPatternV3(other, size, seed, state, config,
                            c == 2 ? CompositionScope::CurveC : CompositionScope::CurveD, mode, character, amount,
                            alone, ignored) == AlterResult::Changed);
                        assert(sameCurve(alone, v3, c));
                    }
                    h.mix(b5(v3));
                    h.mix(c1(v3));
                }
    // ALTER V3 golden (stability): result codes, B5 and C1 of every changed case.
    check("ALTER V3 matrix", h.value, UINT64_C(0x7cc201c6d68e78c1));
    std::printf("C-A2 matrix: %u changed cases, V2 identity, quotas, SMOOTH bounds, isolation\n", changedCases);
}

void alterV3Vectors()
{
    const auto input = fixture(16);
    Pattern out;
    CompositionState next{};
    assert(alterPatternV3(input, encodedSize, 0x12345678u, {41, compositionVersionV1}, RandomV3Config{},
                          CompositionScope::All, AlterMode::Musical, CurveCharacter::Random, 25, out, next)
           == AlterResult::Changed);
    if (printing) {
        for (int c = 2; c < 4; ++c) {
            std::printf("ALTER %c:", 'A' + c);
            for (int i = 0; i < 16; ++i)
                if (out.curves[c].original[i] != input.curves[c].original[i])
                    std::printf(" %d:%u", i, out.curves[c].original[i]);
            std::puts("");
        }
        return;
    }
    // Seed 0x12345678, counter 41, default configuration, MUSICAL, RANDOM, 25 %, fixture(16),
    // ALL: four steps of C and four of D change; {step, value}.
    constexpr int expected[2][4][2]{
        {{7, 27372}, {8, 53138}, {13, 16088}, {15, 9532}},
        {{2, 62323}, {8, 52564}, {12, 47793}, {13, 11424}},
    };
    for (int c = 0; c < 2; ++c) {
        int k = 0;
        for (int i = 0; i < 16; ++i) {
            if (out.curves[2 + c].original[i] == input.curves[2 + c].original[i]) continue;
            assert(k < 4 && expected[c][k][0] == i && expected[c][k][1] == out.curves[2 + c].original[i]);
            ++k;
        }
        assert(k == 4);
    }
    assert(next.counter == 42);
    std::puts("C-A2 vectors: seed 0x12345678 counter 41, ALL 25 %, C/D steps and values");
}

void alterV3Cases()
{
    const RandomV3Config config;
    const CompositionState state{9, compositionVersionV1};
    // Flat curve: every step eligible, values within the radius.
    auto flat = fixture(32);
    for (auto& v : flat.curves[2].original) v = 30000;
    for (auto amount : {1u, 25u, 50u, 100u}) {
        Pattern out;
        CompositionState next{};
        assert(alterPatternV3(flat, encodedSize, 3, state, config, CompositionScope::CurveC, AlterMode::Free,
                              CurveCharacter::Smooth, amount, out, next) == AlterResult::Changed);
        checkAlteredCurve(flat, out, 2, CurveCharacter::Smooth, amount, true);
        assert(b5(out) == b5(flat) && sameCurve(out, flat, 3));
    }
    // Empty C1 (decoded as flat zero, STEPPED): mutations start from 0.
    Pattern empty = fixture(16);
    assert(decodeExtraCurves("", 0, empty));
    Pattern out;
    CompositionState next{};
    assert(alterPatternV3(empty, encodedSize, 3, state, config, CompositionScope::CurveD, AlterMode::Musical,
                          CurveCharacter::Random, 100, out, next) == AlterResult::Changed);
    for (int i = 0; i < 16; ++i) assert(out.curves[3].original[i] >= 1 && out.curves[3].original[i] <= alterCurveRadius);
    // No eligible step for KEYS (no active note): NoChange, counter unchanged.
    auto rests = fixture(16);
    for (auto& step : rests.steps) step &= 127u;
    const auto sentinel = fixture(5);
    out = sentinel;
    next = {77, 1};
    assert(alterPatternV3(rests, encodedSize, 3, state, config, CompositionScope::Keys, AlterMode::Musical,
                          CurveCharacter::Random, 100, out, next) == AlterResult::NoChange);
    assert(b5(out) == b5(sentinel) && next.counter == 77);
    // Never-written B5 string: the V2 part is NoChange, CV C/D of ALL still change.
    assert(alterPatternV3(fixture(16), 0, 3, state, config, CompositionScope::All, AlterMode::Musical,
                          CurveCharacter::Random, 50, out, next) == AlterResult::Changed);
    assert(b5(out) == b5(fixture(16)));
    // Refusals leave candidate and counter untouched.
    out = sentinel;
    next = {77, 1};
    auto refuse = [&](AlterResult expected, const Pattern& source, CompositionState s, const RandomV3Config& c,
                      CompositionScope scope, AlterMode mode, CurveCharacter character, unsigned amount) {
        assert(alterPatternV3(source, encodedSize, 3, s, c, scope, mode, character, amount, out, next) == expected);
        assert(b5(out) == b5(sentinel) && c1(out) == c1(sentinel) && next.counter == 77);
    };
    const auto input = fixture(16);
    RandomV3Config bad;
    bad.notes.densityPercent = 101;
    refuse(AlterResult::Invalid, fixture(0), state, config, CompositionScope::CurveC, AlterMode::Musical, CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, fixture(65), state, config, CompositionScope::CurveC, AlterMode::Musical, CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, input, {9, 2}, config, CompositionScope::CurveC, AlterMode::Musical, CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, input, state, bad, CompositionScope::CurveD, AlterMode::Musical, CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, input, state, config, CompositionScope::Count, AlterMode::Musical, CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, input, state, config, CompositionScope::CurveC, static_cast<AlterMode>(2), CurveCharacter::Random, 50);
    refuse(AlterResult::Invalid, input, state, config, CompositionScope::CurveC, AlterMode::Free, static_cast<CurveCharacter>(2), 50);
    refuse(AlterResult::Invalid, input, state, config, CompositionScope::CurveC, AlterMode::Free, CurveCharacter::Random, 101);
    refuse(AlterResult::Exhausted, input, {compositionCounterMax, 1}, config, CompositionScope::CurveD, AlterMode::Free, CurveCharacter::Random, 50);
    refuse(AlterResult::Exhausted, input, {compositionCounterMax, 1}, config, CompositionScope::All, AlterMode::Free, CurveCharacter::Random, 50);
    refuse(AlterResult::NoChange, input, state, config, CompositionScope::All, AlterMode::Free, CurveCharacter::Random, 0);
    // Largest counter that may still advance.
    assert(alterPatternV3(input, encodedSize, 3, {compositionCounterMax - 1, 1}, config, CompositionScope::CurveC,
                          AlterMode::Free, CurveCharacter::Random, 50, out, next) == AlterResult::Changed);
    assert(next.counter == compositionCounterMax);
    std::puts("C-A2 cases: flat, empty C1, no eligible step, unwritten B5, refusals, counter maximum");
}

void alterV3Identifiers()
{
    // Derived word: generator version 3 in the low byte, distinct from ALTER V1 and V2.
    const CompositionState state{41, compositionVersionV1};
    const auto v2 = mixCompositionV1(mixCompositionV1((alterDomain << 32) | 5u) ^ mixCompositionV1(41) ^
                                     mixCompositionV1((1u << 8) | 2u));
    assert(deriveAlterV3(5, state) != deriveAlterV1(5, state) && deriveAlterV3(5, state) != v2);
    // Families 5-8 are new: V2 uses 0-4.
    for (int c = 2; c < 4; ++c) {
        assert(alterV3MutationFamily(c) >= 5 && alterV3MutationFamily(c) <= 6);
        assert(alterV3OrderFamily(c) >= 7 && alterV3OrderFamily(c) <= 8);
    }
    std::puts("C-A2 identifiers: ALTE version 3, families 5-8 distinct from V1/V2");
}

} // namespace

int main(int argc, char** argv)
{
    printing = argc > 1 && std::strcmp(argv[1], "print") == 0;
    // Frozen at 32fc8c1, before C-A: RANDOM V5 over the matrix (5 scopes).
    check("RANDOM V5 matrix", randomV5Matrix(), UINT64_C(0xcb1a9d33ede50cdd));
    randomV6Matrix();
    randomV6Vectors();
    // Frozen at 32fc8c1, before C-A: ALTER V2 over the matrix (5 scopes, 3 stored sizes).
    check("ALTER V2 matrix", alterV2Matrix(), UINT64_C(0xcb14e0eca38ffc19));
    alterV3Matrix();
    alterV3Vectors();
    if (printing) return 0;
    randomV6Selectors();
    randomV6Refusals();
    std::puts("BETA-05 C-A1 RANDOM V6 PASS");
    alterV3Cases();
    alterV3Identifiers();
    std::puts("BETA-05 C-A2 ALTER V3 PASS");
    return 0;
}

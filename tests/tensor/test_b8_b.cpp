#include "test_assertions.h"
#include "../re/TENSOR/CompositionRandom.h"
#include <cstdio>
#include <cstring>

using namespace tensor;

int main()
{
    const struct {
        std::uint32_t seed;
        std::uint64_t counter, derived;
        std::uint32_t word;
    } vectors[] = {
        {1, 0, UINT64_C(0x8B08C48FC34DD9B1), 0x9A46B7DA},
        {1, 10, UINT64_C(0x79278003F8CEA15E), 0xEFA98A87},
        {1, 11, UINT64_C(0xD3DFBEAAA6E7AD5F), 0xB47A7D64},
        {1, 12, UINT64_C(0x10924E8DA70A15BB), 0x856D58D9},
        {2, 12, UINT64_C(0x08E28E80E6B92410), 0x5509F8F5},
        {2, compositionCounterMax - 1, UINT64_C(0x53C86DD1B1CDD4A0), 0xC457C31D},
        {0xFFFFFFFF, UINT64_C(0x8000000000000000), UINT64_C(0xB7FAAEA414B27CD1), 0xBD2A4A86},
    };
    RandomDomains playback(1);
    RandomDomains reference(1);
    for (unsigned i = 0; i < randomDomainCount; ++i) {
        const auto domain = static_cast<RandomDomain>(i);
        assert(playback.next(domain) == reference.next(domain));
    }
    for (const auto& vector : vectors) {
        const CompositionState input{vector.counter, compositionVersionV1};
        char text[compositionStateSize + 1];
        encodeComposition(input, text);
        CompositionState restored{};
        assert(decodeComposition(text, compositionStateSize, restored));
        assert(restored.counter == input.counter && restored.version == input.version);
        CompositionOperation result{};
        assert(prepareComposition(vector.seed, restored, result) == CompositionResult::Ready);
        assert(result.derived == vector.derived && result.word == vector.word);
        assert(result.next.counter == input.counter + 1 && result.next.version == input.version);
    }
    for (unsigned i = 0; i < randomDomainCount; ++i) {
        const auto domain = static_cast<RandomDomain>(i);
        assert(playback.state(domain) == reference.state(domain));
        assert(playback.count(domain) == reference.count(domain));
        assert(playback.next(domain) == reference.next(domain));
    }
    CompositionOperation unchanged{{99, 1}, 123, 456};
    assert(prepareComposition(1, {compositionCounterMax, 1}, unchanged) == CompositionResult::Exhausted);
    assert(prepareComposition(1, {10, 2}, unchanged) == CompositionResult::Unsupported);
    assert(unchanged.next.counter == 99 && unchanged.next.version == 1);
    assert(unchanged.derived == 123 && unchanged.word == 456);

    CompositionState state{};
    assert(decodeComposition("01FFFFFFFFFFFFFFFF", 18, state));
    char text[19];
    encodeComposition(state, text);
    assert(state.counter == compositionCounterMax && std::strcmp(text, "01FFFFFFFFFFFFFFFF") == 0);
    assert(!decodeComposition("01FFFFFFFFFFFFFFFX", 18, state));
    assert(!decodeComposition("01000000000000000a", 18, state));
    assert(!decodeComposition("", 0, state));
    assert(state.counter == compositionCounterMax && state.version == 1);
    std::puts("B8-B PASS: 7 reference vectors, exact codec, preserved playback domains, explicit overflow/version rejection");
}

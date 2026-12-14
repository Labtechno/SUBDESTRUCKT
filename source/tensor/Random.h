#pragma once

#include <cstdint>

namespace tensor {

// IDs 0-4 are frozen format contracts. BETA-05 appends CurveC/CurveD (5, 6):
// each stream is seeded from its own ID, so the historical streams are unchanged.
enum class RandomDomain { Gate, Pitch, CurveA, CurveB, Composition, CurveC, CurveD, Count };
constexpr int randomDomainCount = static_cast<int>(RandomDomain::Count);
constexpr int historicalRandomDomainCount = 5;

// PCG-XSH-RR 64/32. All arithmetic is unsigned, including wrap and rotation.
// Algorithm reference: https://www.pcg-random.org/using-pcg-c-basic.html
class Pcg32 {
public:
    void seed(std::uint64_t initial, std::uint64_t sequence)
    {
        state_ = 0;
        increment_ = (sequence << 1u) | 1u;
        next();
        state_ += initial;
        next();
    }
    std::uint32_t next()
    {
        const std::uint64_t old = state_;
        state_ = old * UINT64_C(6364136223846793005) + increment_;
        const auto value = static_cast<std::uint32_t>(((old >> 18u) ^ old) >> 27u);
        const auto rotation = static_cast<std::uint32_t>(old >> 59u);
        return (value >> rotation) | (value << ((0u - rotation) & 31u));
    }
    std::uint64_t state() const { return state_; }

private:
    std::uint64_t state_ = 0, increment_ = 1;
};

class RandomDomains {
public:
    explicit RandomDomains(std::uint32_t seed = 1) { reset(seed); }
    void reset(std::uint32_t seed)
    {
        seed_ = seed;
        for (int domain = 0; domain < randomDomainCount; ++domain) {
            // Fixed domain IDs and distinct PCG stream selectors are format contracts.
            const auto value = mix(static_cast<std::uint64_t>(seed) +
                                   UINT64_C(0x9e3779b97f4a7c15) * (domain + 1u));
            streams_[domain].seed(value, static_cast<unsigned>(domain));
            counts_[domain] = 0;
        }
    }
    std::uint32_t seed() const { return seed_; }
    std::uint32_t next(RandomDomain domain)
    {
        const int index = static_cast<int>(domain);
        ++counts_[index];
        return streams_[index].next();
    }
    bool gate(int percent)
    {
        // Endpoints consume no draw; every intermediate decision consumes one.
        if (percent <= 0) return false;
        if (percent >= 100) return true;
        const std::uint64_t threshold = (static_cast<std::uint64_t>(percent) << 32u) / 100u;
        return next(RandomDomain::Gate) < threshold;
    }
    std::uint64_t count(RandomDomain domain) const { return counts_[static_cast<int>(domain)]; }
    std::uint64_t state(RandomDomain domain) const { return streams_[static_cast<int>(domain)].state(); }

private:
    static std::uint64_t mix(std::uint64_t value)
    {
        value = (value ^ (value >> 30u)) * UINT64_C(0xbf58476d1ce4e5b9);
        value = (value ^ (value >> 27u)) * UINT64_C(0x94d049bb133111eb);
        return value ^ (value >> 31u);
    }
    std::uint32_t seed_ = 1;
    Pcg32 streams_[randomDomainCount];
    std::uint64_t counts_[randomDomainCount]{};
};

} // namespace tensor

#pragma once

#include "Random.h"
#include <cmath>
#include <cstdint>

namespace tensor {

constexpr double driftHalfLives[]{0.5, 1, 2, 4, 8, 16, 32, 64, 128};
constexpr std::int64_t driftUnit = INT64_C(1) << 30;

struct CurveGeneration {
    bool enabled = false;
    int probability = 0;
    int deviation = 0;
    int speed = 4;
    bool bipolar = false;
    int level = 100;
    bool valid() const {
        return probability >= 0 && probability <= 100 && deviation >= 0 && deviation <= 100 &&
            speed >= 0 && speed < 9 && level >= 0 && level <= 100;
    }
};

// Q30 exp2(-x), x quantized to nearest Q24. Tables are round(2^(-2^-i)*2^30).
// Every runtime arithmetic operation is specified integer arithmetic.
inline std::int64_t driftRho(double quarters, int speed)
{
    if (quarters <= 0) return driftUnit;
    const double x = quarters / driftHalfLives[speed];
    if (x >= 31) return 0;
    const auto fixed = static_cast<std::uint64_t>(x * (UINT64_C(1) << 24) + 0.5);
    constexpr std::int64_t factors[]{759250125,902905651,984625594,1028218693,
        1050733751,1062175491,1067942999,1070838486,1072289173,1073015252,
        1073378477,1073560135,1073650976,1073696399,1073719111,1073730468,
        1073736146,1073738985,1073740404,1073741114,1073741469,1073741647,
        1073741735,1073741780};
    std::int64_t value = driftUnit;
    for (int i = 0; i < 24; ++i)
        if (fixed & (UINT64_C(1) << (23-i))) value = value * factors[i] / driftUnit;
    return value >> (fixed >> 24);
}

inline std::uint64_t driftSqrt(std::uint64_t value)
{
    std::uint64_t root = 0;
    for (std::uint64_t bit = UINT64_C(1) << 30; bit; bit >>= 1) {
        const auto next = root | bit;
        if (next * next <= value) root = next;
    }
    return root;
}

struct CurveObservation {
    double original = 0;
    double generated = 0; // Unipolar result, before polarity and Output Level.
    double emitted = 0;
    int step = -1;
    int memory = -1;
    std::uint64_t event = 0;
};

class DriftProcessor {
public:
    CurveGeneration settings;
    void configure(const CurveGeneration& value) {
        if (!value.valid()) return;
        if (settings.enabled != value.enabled) elapsed_ = 0; // No OFF catch-up.
        if (settings.level != value.level) {
            levelStart_ = level_;
            levelElapsed_ = 0;
        }
        settings = value;
    }
    void advance(double quarters, double seconds) {
        if (settings.enabled) elapsed_ += quarters;
        gain_ += settings.enabled ? quarters : -quarters;
        if (gain_ < 0) gain_ = 0;
        if (gain_ > 1) gain_ = 1;
        if (levelElapsed_ < 0.01) {
            levelElapsed_ += seconds;
            const double fraction = levelElapsed_ < 0.01 ? levelElapsed_ / 0.01 : 1;
            level_ = levelStart_ + (settings.level / 100.0 - levelStart_) * fraction;
        }
    }
    void resetOrigin() { drift_ = 0; elapsed_ = 0; }
    void commit(RandomDomains& rng, RandomDomain domain) {
        if (!settings.enabled) return;
        const auto amplitude = settings.deviation * driftUnit / 100;
        if (drift_ > amplitude) drift_ = amplitude;
        if (drift_ < -amplitude) drift_ = -amplitude;
        const auto rho = driftRho(elapsed_, settings.speed);
        const bool positiveTime = elapsed_ > 0;
        elapsed_ = 0;
        drift_ = drift_ * rho / driftUnit; // Signed division truncates toward zero.
        if (!positiveTime || amplitude == 0 || settings.probability == 0) return;
        bool accepted = true;
        if (settings.probability < 100) {
            const auto threshold = (static_cast<std::uint64_t>(settings.probability) << 32) / 100;
            accepted = rng.next(domain) < threshold;
        }
        if (accepted) {
            const auto word = rng.next(domain);
            // Midpoints of 2^32 equal cells of (-1,1), exactly centered.
            const auto z = 2 * static_cast<std::int64_t>(word) + 1 - (INT64_C(1) << 32);
            const auto root = static_cast<std::int64_t>(driftSqrt(
                static_cast<std::uint64_t>(driftUnit * driftUnit - rho * rho)));
            const auto sigma = amplitude * root / (2 * driftUnit); // k = 0.5.
            drift_ += sigma * z / (INT64_C(1) << 32);
            if (drift_ > amplitude) drift_ = amplitude;
            if (drift_ < -amplitude) drift_ = -amplitude;
        }
    }
    double drift() const { return drift_ / double(driftUnit); }
    std::int64_t fixedDrift() const { return drift_; }
    double gain() const { return gain_; }
    double level() const { return level_; }
    double elapsed() const { return elapsed_; }
    static double generate(double original, double contribution) {
        const double value = original + contribution;
        return value < 0 ? 0 : value > 1 ? 1 : value;
    }
    double output(double unipolar, bool bipolar) const {
        return level_ * (bipolar ? 2 * unipolar - 1 : unipolar);
    }
private:
    std::int64_t drift_ = 0;
    double elapsed_ = 0;
    double gain_ = 0;
    double level_ = 1;
    double levelStart_ = 1;
    double levelElapsed_ = 0.01;
};

} // namespace tensor

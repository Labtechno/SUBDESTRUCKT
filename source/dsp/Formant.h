// Three independent TPT band-pass sections per channel. All rates are engine rates.
#pragma once
#include "DspConstants.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace sbd {
class Formant {
 public:
  using Triplet = std::array<double, 3>;
  // CALLIOPE, male column. See FORMANT-PLAN §1.1. A È É I U EU O OU.
  inline static constexpr std::array<Triplet, 8> vowels{{
      {684,1256,2503}, {530,1718,2558}, {365,1961,2644}, {308,2064,2976},
      {300,1750,2120}, {381,1417,2235}, {383,793,2283}, {315,764,2027}}};

  static Triplet segment(size_t i, double t) noexcept {
    const double w = t*t*(3.0 - 2.0*t);
    Triplet hz{};
    for (size_t j=0; j<3; ++j) {
      const auto a = vowels[i][j], b = vowels[i+1][j];
      hz[j] = a * std::exp2(w * std::log2(b/a));
    }
    return hz;
  }

  void configure(double fs) noexcept {
    radians_ = kPi / fs;
    step_ = 1.0 / (.005 * fs);
    reset();
  }
  void reset() noexcept {
    state_ = {};
    position_ = -1;
  }
  double position() const noexcept { return position_; }

  void tune(double target, double shift, double res, double key, double noteHz,
            bool dual, double spread) noexcept {
    target = std::clamp(target, 0.0, 1.0);
    const bool first = position_ < 0;
    const auto next = first ? target : std::clamp(target, position_-step_, position_+step_);
    const double width = dual ? 6.0*spread : 0.0;
    const double tracked = key == 0 ? 0.0 : std::max(1.0,noteHz);
    if (!first && next == position_ && shift == shift_ && res == res_ &&
        key == key_ && tracked == tracked_ && width == width_) return;
    if (first || next != position_) {
      position_ = next;
      const double u = next*7;
      const auto i = std::min(size_t(u), size_t(6));
      base_ = segment(i, u-double(i));
    }
    shift_ = shift;
    res_ = res;
    key_ = key;
    tracked_ = tracked;
    width_ = width;
    const double move = shift + (key == 0 ? 0 : 12.0*key*std::log2(tracked/261.6255653005986));
    damping_ = 1.0 / (5.0 + 19.0*res);
    for (size_t ch=0; ch<(width == 0 ? 1u : 2u); ++ch) {
      const auto semis = std::clamp(move + (ch ? -width : width), -24.0, 24.0);
      const auto ratio = std::exp2(semis / 12.0);
      for (size_t j=0; j<3; ++j) {
        const double g = std::tan(radians_ * (base_[j]*ratio));
        const double a = 1.0 / (1.0 + g*(g + damping_));
        coeff_[ch][j] = {a, g*a, g*(g*a)};
      }
    }
  }

  Triplet bands(size_t ch, double x) noexcept {
    const auto& c = coeff_[width_ == 0 ? 0 : ch];
    Triplet bp{};
    for (size_t j=0; j<3; ++j) {
      auto& s = state_[ch][j];
      const double v3 = x - s.low;
      const double v1 = c[j].a*s.band + c[j].b*v3;
      const double v2 = s.low + c[j].b*s.band + c[j].c*v3;
      s.band = 2*v1 - s.band;
      s.low = 2*v2 - s.low;
      bp[j] = damping_*v1;
    }
    return bp;
  }

  double process(size_t ch, double x) noexcept {
    const auto b = bands(ch,x);
    return .50*b[0] + .30*b[1] + .20*b[2];
  }

 private:
  struct Coeff { double a,b,c; };
  struct State { double band,low; };
  std::array<std::array<Coeff,3>,2> coeff_{};
  std::array<std::array<State,3>,2> state_{};
  Triplet base_{};
  double radians_=kPi/48000, step_=1./240, position_=-1;
  double damping_=0, shift_=0, res_=0, key_=0, tracked_=0, width_=0;
};
}  // namespace sbd

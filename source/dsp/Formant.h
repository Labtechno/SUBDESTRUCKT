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

 private:
  // Identical operands for the seven fixed intervals. No lazy local static
  // or first-use guard in the render loop.
  inline static const std::array<Triplet, 7> logRatios_ = [] {
    std::array<Triplet, 7> result{};
    for (size_t i=0; i<result.size(); ++i)
      for (size_t j=0; j<3; ++j)
        result[i][j] = std::log2(vowels[i+1][j]/vowels[i][j]);
    return result;
  }();

 public:
  static Triplet segment(size_t i, double t) noexcept {
    const double w = t*t*(3.0 - 2.0*t);
    Triplet hz{};
    for (size_t j=0; j<3; ++j) {
      hz[j] = vowels[i][j] * std::exp2(w * logRatios_[i][j]);
    }
    return hz;
  }

  void configure(double fs) noexcept {
    interval_ = int(std::ceil(.001 * fs));
    limitDb_ = 1000.0 * interval_ / fs;
    smoothing_ = -std::expm1(-interval_ / (.020 * fs));
    radians_ = kPi / fs;
    step_ = 1.0 / (.005 * fs);
    reset();
  }
  void reset() noexcept {
    state_ = {};
    position_ = -1;
    db_ = delta_ = 0;
    pending_ = 0;
    initialized_ = primed_ = false;
    gain_ = 1.0;
  }
  double position() const noexcept { return position_; }

  void tune(double target, double shift, double res, double key, double noteHz,
            bool dual, double spread) noexcept {
    target = std::clamp(target, 0.0, 1.0);
    const bool first = position_ < 0;
    const auto next = first ? target : std::clamp(target, position_-step_, position_+step_);
    const double width = dual ? 6.0*spread : 0.0;
    const double tracked = key == 0 ? 0.0 : std::max(1.0,noteHz);
    if (!first && shift == shift_ && res == res_ && key == key_ &&
        tracked == tracked_ && width == width_) {
      if (next == position_) return;
    } else {
      updateScale(first,shift,res,key,tracked,width);
    }
    if (first || next != position_) {
      position_ = next;
      const double u = next*7;
      const auto i = std::min(size_t(u), size_t(6));
      base_ = segment(i, u-double(i));
    }
    // Compute the tangents independently, then pair both channels of a band.
    Triplet left, right;
    for (size_t j=0; j<3; ++j) left[j] = std::tan(radians_ * (base_[j]*ratio_[0]));
    if (width == 0) right = left;
    else for (size_t j=0; j<3; ++j) right[j] = std::tan(radians_ * (base_[j]*ratio_[1]));
    for (size_t j=0; j<3; ++j) {
      const Pair g{left[j],right[j]};
      auto& c = coeff_[j];
      for (size_t ch=0; ch<2; ++ch) {
        const double a = 1.0 / (1.0 + g[ch]*(g[ch] + damping_));
        c.a[ch] = a;
        c.b[ch] = g[ch]*a;
        c.c[ch] = g[ch]*c.b[ch];
      }
    }
  }

  // One shared trim, independent of pitch, stereo width and signal level.
  // Refresh the target at control rate; move in equal dB steps per frame.
  double compensation(bool idle) noexcept {
    if (idle) return holdTrim();
    if (pending_ == 0) refreshTrim();
    --pending_;
    db_ += delta_;
    gain_ *= factor_;
    return gain_;
  }

  Triplet bands(size_t ch, double x) noexcept {
    Triplet bp{};
    for (size_t j=0; j<3; ++j) bp[j] = tick(j,ch,x);
    return bp;
  }

  std::array<double, 2> stereo(double l, double r) noexcept {
    const Pair x{l,r};
    Pair bp[3];
    for (size_t j=0; j<3; ++j)
      for (size_t ch=0; ch<2; ++ch) bp[j][ch] = tick(j,ch,x[ch]);
    Pair out;
    for (size_t ch=0; ch<2; ++ch)
      out[ch] = .50*bp[0][ch] + .30*bp[1][ch] + .20*bp[2][ch];
    return out;
  }

  double process(size_t ch, double x) noexcept {
    const auto b = bands(ch,x);
    return .50*b[0] + .30*b[1] + .20*b[2];
  }

 private:
  // Keep the modulation path independent of the less frequent scale changes.
  void updateScale(bool first, double shift, double res, double key, double tracked, double width) noexcept {
    if (first || res != res_) {
      res_ = res;
      damping_ = 1.0 / (5.0 + 19.0*res);
    }
    if (!first && shift == shift_ && key == key_ && tracked == tracked_ && width == width_) return;
    shift_ = shift;
    key_ = key;
    tracked_ = tracked;
    width_ = width;
    const auto move = shift + (key == 0 ? 0 : 12.0*key*std::log2(tracked/261.6255653005986));
    const size_t channels = width == 0 ? 1u : 2u;
    for (size_t ch=0; ch<channels; ++ch) {
      const auto semis = std::clamp(move + (ch ? -width : width), -24.0, 24.0);
      ratio_[ch] = std::exp2(semis / 12.0);
    }
  }

  double holdTrim() noexcept {
    // Hold the silent preview. Only the first active frame commits the
    // initial trim: modulation may still settle before that frame.
    if (!primed_) {
      gain_ = std::pow(10., .05 * trimDb());
      primed_ = true;
    }
    pending_ = 0;
    return gain_;
  }

  void refreshTrim() noexcept {
    const double target = trimDb();
    if (!initialized_) {
      db_ = target;
      gain_ = std::pow(10., .05 * db_);
      initialized_ = primed_ = true;
    }
    const double change = std::clamp((target - db_) * smoothing_, -limitDb_, limitDb_);
    delta_ = change / interval_;
    factor_ = change == 0. ? 1. : std::pow(10., .05 * delta_);
    pending_ = interval_;
  }

  // Hundredths of dB from the F2 peak and saw RMS limits (run.py calibration).
  // Columns alternate vowel and midpoint. At maximum RES keep the F2 response.
  inline static constexpr int trim_[5][15] = {
    {957, 957, 891, 903, 906, 1032, 949, 966, 981, 1051, 956, 856, 865, 1020, 944},
    {1183, 1015, 916, 928, 956, 1195, 1002, 1049, 1101, 1251, 1008, 907, 973, 1191, 998},
    {1505, 1186, 971, 967, 1047, 1483, 1095, 1170, 1271, 1564, 1162, 1070, 1153, 1448, 1091},
    {1660, 1291, 1013, 996, 1042, 1628, 1142, 1242, 1363, 1702, 1237, 1169, 1254, 1566, 1141},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  };
  double trimDb() const noexcept {
    constexpr double knots[] = {0., .20, .60, .85, 1.};
    const double r = std::clamp(res_, 0., 1.);
    const int k = (r >= .2) + (r >= .6) + (r >= .85);
    const double t = (r - knots[k]) / (knots[k+1] - knots[k]);
    const double v = position_ * 14.;
    const int j = std::min(int(v), 13);
    const auto row = [&](int i) {
      return trim_[i][j] + (v - j) * (trim_[i][j+1] - trim_[i][j]);
    };
    const double a = row(k);
    return .01 * (a + t * (row(k+1) - a));
  }
  int interval_=48, pending_=0;
  bool initialized_=false, primed_=false;
  double limitDb_=1, smoothing_=0, db_=0, delta_=0, gain_=1, factor_=1;

  using Pair = std::array<double, 2>;
  struct Coeff { Pair a,b,c; };
  struct State { Pair band,low; };
  std::array<Coeff,3> coeff_{};
  std::array<State,3> state_{};

  double tick(size_t j, size_t ch, double x) noexcept {
    const auto& c = coeff_[j];
    auto& band = state_[j].band[ch];
    auto& low = state_[j].low[ch];
    const double v3 = x - low;
    const double v1 = c.a[ch]*band + c.b[ch]*v3;
    const double v2 = low + c.b[ch]*band + c.c[ch]*v3;
    band = 2*v1 - band;
    low = 2*v2 - low;
    return damping_*v1;
  }
  Triplet base_{};
  std::array<double,2> ratio_{};
  double radians_=kPi/48000, step_=1./240, position_=-1;
  double damping_=0, shift_=0, res_=0, key_=0, tracked_=0, width_=0;
};
}  // namespace sbd

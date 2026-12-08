#pragma once
// Additional immutable factory banks. Generated only on first selection, outside the audio thread.
// Every grid has eight timbral positions and four independently audible spectral variants.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

#include "DspConstants.h"
#include "WtBank.h"

namespace sbd::factory_detail {
struct ExpandedDef { const char* id; const char* name; };
inline constexpr ExpandedDef expanded[] = {
    {"factory:analog_saw_xy", "Analog Saw XY"},
    {"factory:pulse_matrix", "Pulse Matrix"},
    {"factory:triangle_prism", "Triangle Prism"},
    {"factory:sub_octaves", "Sub Octaves"},
    {"factory:organ_registers", "Organ Registers"},
    {"factory:reed_column", "Reed Column"},
    {"factory:brass_cone", "Brass Cone"},
    {"factory:bowed_air", "Bowed Air"},
    {"factory:vowel_corridor", "Vowel Corridor"},
    {"factory:throat_cluster", "Throat Cluster"},
    {"factory:glass_halo", "Glass Halo"},
    {"factory:bell_partials", "Bell Partials"},
    {"factory:steel_comb", "Steel Comb"},
    {"factory:membrane_modes", "Membrane Modes"},
    {"factory:wood_cavity", "Wood Cavity"},
    {"factory:phase_mod_ribbon", "Phase Mod Ribbon"},
    {"factory:sync_teeth", "Sync Teeth"},
    {"factory:fold_lattice", "Fold Lattice"},
    {"factory:chebyshev_stack", "Chebyshev Stack"},
    {"factory:digital_staircase", "Digital Staircase"},
    {"factory:bit_planes", "Bit Planes"},
    {"factory:fractal_resonance", "Fractal Resonance"},
    {"factory:noise_constellation", "Noise Constellation"},
};

inline double gaussian(double h, double center, double width) {
  const double d = (h - center) / width;
  return std::exp(-.5 * d * d);
}
inline double fold(double v) {
  v = std::fmod(v + 1.0, 4.0);
  if (v < 0) v += 4.0;
  return v <= 2.0 ? v - 1.0 : 3.0 - v;
}
inline double hashUnit(unsigned h, unsigned salt) {
  std::uint32_t v = h * 0x9e3779b9u + salt * 0x85ebca6bu + 0x68bc21ebu;
  v ^= v >> 16; v *= 0x7feb352du; v ^= v >> 15; v *= 0x846ca68bu; v ^= v >> 16;
  return static_cast<double>(v) / 4294967295.0;
}
inline std::vector<float> finish(std::vector<float> wave) {
  double mean = 0;
  for (const auto v : wave) mean += v;
  mean /= static_cast<double>(wave.size());
  double peak = 0;
  for (const auto v : wave) peak = std::max(peak, std::abs(v - mean));
  if (peak > 1e-12)
    for (auto& v : wave) v = static_cast<float>((v - mean) / peak);
  return wave;
}

inline std::vector<float> expandedWave(int model, double x, double y) {
  // Four geometric banks deliberately use different nonlinear constructions.
  if (model == 15 || model == 16 || model == 17 || model == 19) {
    std::vector<float> wave(WtBank::kLength);
    for (int i = 0; i < WtBank::kLength; ++i) {
      const double t = static_cast<double>(i) / WtBank::kLength, p = kTwoPi * t;
      double v = 0;
      if (model == 15) {
        // PM carrier plus a second modulation harmonic; Y changes sideband structure.
        v = std::sin(p + (0.6 + 4.8 * x) * std::sin(2 * p) + (0.2 + 2.4 * y) * std::sin(5 * p));
        v += .16 * (1.0 - .5 * y) * std::sin(p);
      } else if (model == 16) {
        // Hard reset at the cycle boundary; Y changes slave duty/phase distortion.
        const double slave = std::fmod(t * (1.35 + 6.4 * x), 1.0);
        const double pivot = .2 + .6 * y;
        const double warped = slave < pivot ? .5 * slave / pivot : .5 + .5 * (slave - pivot) / (1 - pivot);
        v = .85 * std::sin(kTwoPi * warped) + .15 * std::sin(p);
      } else if (model == 17) {
        v = fold((1.6 + 5.4 * x) * (std::sin(p) + (.05 + .36 * y) * std::sin(2 * p)) + .65 * y);
        v += .18 * std::sin(p);
      } else {
        // Sample/amplitude staircase: X is quantizer resolution, Y varies source symmetry.
        const double saw = 2 * t - 1, tri = 1 - 4 * std::abs(t - .5);
        const double source = (1 - .8 * y) * saw + .8 * y * tri;
        const double levels = 3 + 29 * x;
        v = std::round(source * levels) / levels + .13 * std::sin(p);
      }
      wave[static_cast<size_t>(i)] = static_cast<float>(v);
    }
    return finish(std::move(wave));
  }

  constexpr int harmonics = 256;
  std::vector<double> a(harmonics), phase(harmonics);
  for (int n = 1; n <= harmonics; ++n) {
    const double h = n, odd = (n & 1) ? 1.0 : 0.0;
    double v = 0, ph = 0;
    switch (model) {
      case 0: // Saw brightness x even/odd balance.
        v = std::pow(h, -(1.9 - 1.2 * x)) * (odd ? 1.0 : .18 + .82 * y);
        ph = odd ? 0 : kPi;
        break;
      case 1: {
        const double width = .075 + .4 * x;
        const double pulse = std::sin(kPi * h * width);
        v = std::abs(pulse) / std::pow(h, .75 + .95 * y);
        v += .10 * y * gaussian(h, 2.0, .35);
        ph = (pulse >= 0 ? kPi / 2 : -kPi / 2) - kPi * h * width;
        break;
      }
      case 2:
        v = std::pow(h, -(2.4 - 1.45 * x)) * (odd ? 1.0 : .04 + .65 * y);
        ph = (n / 2) % 2 ? kPi : 0;
        break;
      case 3: {
        const double second = .1 + .85 * x, fourth = .04 + .5 * y;
        v = (n == 1 ? 1.0 : 0) + (n == 2 ? second : 0) + (n == 4 ? fourth : 0) +
            (n == 8 ? .015 + .22 * x * y : 0);
        if (n >= 3 && odd) v += (.035 + .38 * y) / std::pow(h, 1.3 + .8 * x);
        break;
      }
      case 4: {
        constexpr std::array<int, 9> drawbars{1,2,3,4,6,8,10,12,16};
        for (size_t j = 0; j < drawbars.size(); ++j) if (n == drawbars[j])
          v = (.12 + gaussian(static_cast<double>(j), .6 + 6.2 * x, 1.2 + y)) * std::pow(h, -.15 - .6 * y);
        break;
      }
      case 5:
        v = (odd ? 1.0 : .08 + .58 * y) * (.16 + 2.8 * gaussian(h, 3 + 12 * x, 1.0 + 2.4 * y)) / std::pow(h, 1.1);
        break;
      case 6:
        v = (.35 + 2.7 * gaussian(h, 4 + 19 * x, 2.0 + 4.0 * y)) / std::pow(h, 1.25 - .65 * y);
        ph = n % 2 ? 0 : kPi;
        break;
      case 7: {
        const double comb = .22 + .78 * std::pow(std::abs(std::sin(kPi * h / (3.4 + 4.3 * x))), 1.5);
        v = comb * (1 + 1.7 * gaussian(h, 8 + 14 * x, 3.0)) / std::pow(h, 1.75 - .9 * y);
        ph = .18 * std::sin(h * .7);
        break;
      }
      case 8: {
        // Vowel-like spectra at a reference fundamental; not a fixed-frequency vocal filter.
        constexpr std::array<double,5> f1{3.0,5.5,8.0,4.0,2.0}, f2{25,20,13,9,6};
        const double at = x * 4;
        const int lo = std::min(3, static_cast<int>(at));
        const double frac = at - lo;
        const double c1 = f1[lo] + frac * (f1[lo+1] - f1[lo]);
        const double c2 = f2[lo] + frac * (f2[lo+1] - f2[lo]);
        const double width = .65 + 2.3 * y;
        v = (.018 + gaussian(h,c1,width) + .72 * gaussian(h,c2,width*1.35) + .22 * gaussian(h,38,3 + 5*y)) / std::sqrt(h);
        break;
      }
      case 9:
        v = (.025 + gaussian(h,2.5+5*x,.5+1.6*y) + .9*gaussian(h,11+13*x,.7+2.6*y) +
             .65*gaussian(h,29+18*x,1+3*y)) * (n%3 == 0 ? .12+.6*y : 1.0) / std::pow(h,.35);
        ph = (n%3)*.65;
        break;
      case 10:
        v = .07 / (h*h) + gaussian(h,3.2+5.8*x,.45+.6*y) +
            (.35+.55*y)*gaussian(h,12.7+12*x,.7+.8*y) + .4*gaussian(h,32+19*x,1.0+2*y);
        ph = .6 * std::sin(h * 1.37);
        break;
      case 11: {
        constexpr std::array<double,7> modes{1,2.8,5.1,8.9,14.2,22.7,35.6};
        for (size_t j=0;j<modes.size();++j)
          v += gaussian(h,modes[j]*(1+.48*x),.42+.9*y) * std::pow(.7+.24*y,static_cast<double>(j));
        v += .06/h;
        ph = (n%4)*.43;
        break;
      }
      case 12:
        v = (.035 + std::pow(.5+.5*std::cos(kTwoPi*(h-1)/(2.3+6.6*x)), 4.5-2*y)) / std::pow(h,.55+.75*y);
        ph = .35 * n;
        break;
      case 13: {
        constexpr std::array<double,6> modes{1,2.13,3.42,5.31,7.23,9.81};
        for (size_t j=0;j<modes.size();++j)
          v += gaussian(h,modes[j]*(1+.5*x),.55+.6*y) * std::exp(-(.65-.4*y)*static_cast<double>(j));
        v += .025/(h*h);
        break;
      }
      case 14:
        v = .18*gaussian(h,1,.5) + gaussian(h,4+10*x,.55+1.5*y) +
            (.15+.65*y)*gaussian(h,8+17*x,.8+1.7*y);
        ph = .25 * std::sin(h*2.7);
        break;
      case 18: {
        // A Chebyshev polynomial of cos(phi) selects harmonic orders directly.
        const double center = 2.5 + 13.5*x;
        v = (.08 + gaussian(h,center,.8+3.5*y)) * (odd ? 1.0 : .15+.85*y) / std::pow(h,.35);
        if (n == 1) v += .25;
        ph = kPi / 2;
        break;
      }
      case 20: {
        const unsigned bits = static_cast<unsigned>(n) ^ (static_cast<unsigned>(n) >> 1);
        const double planeA = (bits & (1u << (1 + static_cast<unsigned>(x*3.0)))) ? 1.0 : .025;
        const double planeB = (bits & 1u) ? .08 : .8;
        v = ((1-y)*planeA+y*planeB) / std::pow(h,.45+.9*x);
        if (n==1) v += .45;
        ph = kPi * ((n>>1)&1);
        break;
      }
      case 21: {
        const double octave = std::log2(h);
        const double ripple = (.5+.5*std::cos(kTwoPi*(octave*(1.2+1.8*x)+.3))) *
                              (.45+.55*std::pow(std::abs(std::sin(h*.73)),.4+2*y));
        v = (.04 + ripple) / std::pow(h,.45+.95*y);
        if (n==1) v += .12;
        ph = .5*std::sin(h*1.618);
        break;
      }
      case 22: {
        const double r = hashUnit(static_cast<unsigned>(n), 47);
        const double density = .07 + .8*y;
        const double weight = r < density ? 1.0 : .035;
        const double center = 5+90*x, width = 4+31*y;
        v = weight * (.03 + gaussian(h,center,width)) / std::pow(h,.25+.6*y);
        if (n==1) v += .06;
        ph = kTwoPi * hashUnit(static_cast<unsigned>(n), 91);
        break;
      }
      default: break;
    }
    a[static_cast<size_t>(n-1)] = v;
    phase[static_cast<size_t>(n-1)] = ph;
  }
  return finish(WtGenerator::additive(a,phase));
}

inline bool expandedRaw(const std::string& id, int& nx, int& ny, std::vector<float>& raw) {
  int model = -1;
  for (size_t i = 0; i < std::size(expanded); ++i)
    if (id == expanded[i].id) { model = static_cast<int>(i); break; }
  if (model < 0) return false;
  nx = 8; ny = 4;
  raw.reserve(static_cast<size_t>(nx * ny * WtBank::kLength));
  for (int y=0;y<ny;++y) for (int x=0;x<nx;++x) {
    const auto wave = expandedWave(model, static_cast<double>(x)/(nx-1), static_cast<double>(y)/(ny-1));
    raw.insert(raw.end(), wave.begin(), wave.end());
  }
  return true;
}
} // namespace sbd::factory_detail

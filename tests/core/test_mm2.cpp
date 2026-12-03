// SUBDESTRUCKT — tests de MM-2, attaque à 0 ms (mission moteur ; critères enregistrés avant le code :
// docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm2/README.md).
//  MM2-01  attaque 0 sans clic : crête après passe-haut 8 kHz (Butterworth ordre 4) <= -60 dBFS
//  MM2-02  (a) enveloppe identique au bit près à l'ancienne pour une attaque >= 1 ms ; (b) modulation d'attaque
//          identique à l'ancienne borne pour une Base >= 1 ms
//  MM2-03  durée et forme du fondu ; relance sans saut
//  MM2-04  (partie moteur) plage à 0 ; modulation depuis une Base 0
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "dsp/ModSources.h"

using namespace sbd;

namespace {

constexpr double kPi = 3.14159265358979323846;

// Copie figée de l'enveloppe d'avant MM-2 (source/dsp/ModSources.h au commit 27974a80), pour MM2-02 (a).
namespace old {
class Envelope {
 public:
  enum class Stage { Idle = 0, Delay, Attack, Hold, Decay, Sustain, Release };
  void setSampleRate(double fs) noexcept { fs_ = fs; }
  void setParameters(double delayS, double attackS, double holdS, double decayS, double sustain, double releaseS,
                     bool exponential, bool loop) noexcept {
    delaySamples_ = static_cast<long long>(std::llround(std::fmax(delayS, 0.0) * fs_));
    holdSamples_ = static_cast<long long>(std::llround(std::fmax(holdS, 0.0) * fs_));
    attackStep_ = 1.0 / (std::fmax(attackS, 1e-6) * fs_);
    decayStep_ = 1.0 / (std::fmax(decayS, 1e-6) * fs_);
    sustain_ = std::fmin(std::fmax(sustain, 0.0), 1.0);
    releaseStep_ = 1.0 / (std::fmax(releaseS, 1e-6) * fs_);
    exp_ = exponential;
    loop_ = loop;
    if (exp_) {
      attackCoef_ = 1.0 - std::exp(-2.0 / (std::fmax(attackS, 1e-6) * fs_));
      decayCoef_ = 1.0 - std::exp(-6.9 / (std::fmax(decayS, 1e-6) * fs_));
      releaseCoef_ = 1.0 - std::exp(-6.9 / (std::fmax(releaseS, 1e-6) * fs_));
    }
  }
  void noteOn() noexcept {
    if (delaySamples_ > 0) {
      stage_ = Stage::Delay;
      counter_ = delaySamples_;
    } else {
      stage_ = Stage::Attack;
    }
  }
  void noteOff() noexcept {
    if (stage_ != Stage::Idle) stage_ = Stage::Release;
  }
  void reset() noexcept {
    stage_ = Stage::Idle;
    level_ = 0.0;
  }
  double next() noexcept {
    switch (stage_) {
      case Stage::Idle: level_ = 0.0; break;
      case Stage::Delay:
        if (--counter_ <= 0) stage_ = Stage::Attack;
        break;
      case Stage::Attack:
        if (exp_) {
          level_ += (1.2 - level_) * attackCoef_;
        } else {
          level_ += attackStep_;
        }
        if (level_ >= 1.0) {
          level_ = 1.0;
          if (holdSamples_ > 0) {
            stage_ = Stage::Hold;
            counter_ = holdSamples_;
          } else {
            stage_ = Stage::Decay;
          }
        }
        break;
      case Stage::Hold:
        if (--counter_ <= 0) stage_ = Stage::Decay;
        break;
      case Stage::Decay:
        if (level_ > sustain_) {
          if (exp_) {
            level_ += (sustain_ - level_) * decayCoef_;
            if (level_ - sustain_ <= 1e-5) {
              level_ = sustain_;
              stage_ = Stage::Sustain;
            }
          } else {
            level_ -= decayStep_;
            if (level_ <= sustain_) {
              level_ = sustain_;
              stage_ = Stage::Sustain;
            }
          }
        } else {
          stage_ = Stage::Sustain;
        }
        if (stage_ == Stage::Sustain && loop_) stage_ = Stage::Attack;
        break;
      case Stage::Sustain:
        if (loop_) {
          stage_ = Stage::Attack;
          break;
        }
        // suit un changement de sustain avec la pente de décroissance/attaque, sans saut
        if (level_ > sustain_) {
          level_ = std::fmax(sustain_, level_ - decayStep_);
        } else if (level_ < sustain_) {
          level_ = std::fmin(sustain_, level_ + attackStep_);
        }
        break;
      case Stage::Release:
        if (exp_) {
          level_ -= level_ * releaseCoef_;
          if (level_ <= 1e-5) {
            level_ = 0.0;
            stage_ = Stage::Idle;
          }
        } else {
          level_ -= releaseStep_;
          if (level_ <= 0.0) {
            level_ = 0.0;
            stage_ = Stage::Idle;
          }
        }
        break;
    }
    return level_;
  }
  double level() const noexcept { return level_; }
  Stage stage() const noexcept { return stage_; }
  bool active() const noexcept { return stage_ != Stage::Idle; }

 private:
  double fs_ = 48000.0;
  double attackStep_ = 1.0, decayStep_ = 1.0, sustain_ = 1.0, releaseStep_ = 1.0;
  double attackCoef_ = 1.0, decayCoef_ = 1.0, releaseCoef_ = 1.0;
  long long delaySamples_ = 0, holdSamples_ = 0, counter_ = 0;
  bool exp_ = false, loop_ = false;
  double level_ = 0.0;
  Stage stage_ = Stage::Idle;
};
}  // namespace old

// passe-haut Butterworth d'ordre 4 (deux biquads, transformation bilinéaire)
struct Biquad {
  double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
  double run(double x) {
    const double y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
  }
};
Biquad highpass(double fs, double fc, double q) {
  const double w = 2.0 * kPi * fc / fs, c = std::cos(w), al = std::sin(w) / (2.0 * q), a0 = 1.0 + al;
  Biquad b;
  b.b0 = (1.0 + c) / 2.0 / a0;
  b.b1 = -(1.0 + c) / a0;
  b.b2 = (1.0 + c) / 2.0 / a0;
  b.a1 = -2.0 * c / a0;
  b.a2 = (1.0 - al) / a0;
  return b;
}
// crête (dBFS) du sinus de 110 Hz multiplié par l'enveloppe, passé dans le passe-haut, sur les 20 premières ms
template <class Env>
double clickDb(Env& env, double fs, double phase) {
  Biquad h1 = highpass(fs, 8000.0, 0.54119610), h2 = highpass(fs, 8000.0, 1.30656296);
  env.noteOn();
  const int n = static_cast<int>(std::lround(0.020 * fs));
  double peak = 0.0;
  for (int i = 0; i < n; ++i) {
    const double x = env.next() * std::sin(2.0 * kPi * 110.0 * static_cast<double>(i) / fs + phase);
    peak = std::max(peak, std::fabs(h2.run(h1.run(x))));
  }
  return 20.0 * std::log10(std::max(peak, 1e-20));
}

void testMM2Click() {
  std::mt19937 rng(0x4D4D32u);
  std::uniform_real_distribution<double> ph(0.0, 2.0 * kPi);
  std::vector<double> phases{0.0, kPi / 2.0};
  for (int k = 0; k < 16; ++k) phases.push_back(ph(rng));
  double worst = -400.0, worstOld = -400.0;
  int cases = 0;
  std::string where;
  for (double fs : {44100.0, 48000.0, 96000.0})
    for (bool expo : {false, true})
      for (double p : phases) {
        Envelope e;
        e.setSampleRate(fs);
        e.setParameters(0.0, 0.0, 0.0, 1.0, 1.0, 0.5, expo, false);
        const double db = clickDb(e, fs, p);
        ++cases;
        if (db > worst) {
          worst = db;
          char b[96];
          std::snprintf(b, sizeof b, "%.1f kHz %s phase %.2f", fs / 1000.0, expo ? "Exponential" : "Linear", p);
          where = b;
        }
        old::Envelope o;  // information : rampe linéaire d'1 ms (ancien minimum)
        o.setSampleRate(fs);
        o.setParameters(0.0, 0.001, 0.0, 1.0, 1.0, 0.5, false, false);
        worstOld = std::max(worstOld, clickDb(o, fs, p));
      }
  const bool ok = cases == 108 && worst <= -60.0;
  TK_CHECK(ok);
  tk::result("MM2-01", ok,
             "attaque 0 sans clic : %d cas (44,1 / 48 / 96 kHz, Linear et Exponential, phases 0, pi/2 et 16 tirees), sinus 110 Hz "
             "0 dBFS, passe-haut Butterworth 4 a 8 kHz, 20 ms : pire crete %.1f dBFS (<= -60) [%s] ; information : rampe lineaire "
             "d'1 ms (ancien minimum) %.1f dBFS",
             cases, worst, where.c_str(), worstOld);
}

void testMM2Identity() {
  std::mt19937_64 rng(0x4D4D3202ull);
  std::uniform_real_distribution<double> u(0.0, 1.0);
  int configs = 0, diff = 0;
  long long samples = 0;
  std::string first;
  for (int c = 0; c < 10000; ++c) {
    const double fs = c % 3 == 0 ? 44100.0 : (c % 3 == 1 ? 48000.0 : 96000.0);
    const double attack = 0.001 * std::pow(5000.0, u(rng));  // 1 ms à 5 s, logarithmique
    const double delay = u(rng) < 0.5 ? 0.0 : 0.02 * u(rng), hold = u(rng) < 0.5 ? 0.0 : 0.02 * u(rng);
    const double decay = 0.001 * std::pow(5000.0, u(rng)), sustain = u(rng), release = 0.001 * std::pow(5000.0, u(rng));
    const bool expo = u(rng) < 0.5, loop = u(rng) < 0.2;
    const double sustain2 = u(rng);
    Envelope a;
    old::Envelope b;
    a.setSampleRate(fs);
    b.setSampleRate(fs);
    a.setParameters(delay, attack, hold, decay, sustain, release, expo, loop);
    b.setParameters(delay, attack, hold, decay, sustain, release, expo, loop);
    a.noteOn();
    b.noteOn();
    const int n = 4096;
    bool same = true;
    for (int i = 0; i < n; ++i) {
      if (i == 1500) {  // sustain modifié en cours
        a.setParameters(delay, attack, hold, decay, sustain2, release, expo, loop);
        b.setParameters(delay, attack, hold, decay, sustain2, release, expo, loop);
      }
      if (i == 2500) {
        a.noteOff();
        b.noteOff();
      }
      if (i == 3300) {  // relance depuis le niveau courant
        a.noteOn();
        b.noteOn();
      }
      const double x = a.next(), y = b.next();
      same = same && x == y && a.stage() == static_cast<Envelope::Stage>(static_cast<int>(b.stage()));
    }
    samples += n;
    ++configs;
    if (!same) {
      ++diff;
      if (first.empty()) {
        char buf[160];
        std::snprintf(buf, sizeof buf, "attaque %.6f s, %s%s", attack, expo ? "Exponential" : "Linear", loop ? ", Loop" : "");
        first = buf;
      }
    }
  }
  // (b) modulation : nouvelle règle (plancher min(Base ; 1 ms)) puis bornes [0 ; max], contre l'ancienne Base x 2^acc
  // bornée [1 ms ; max], pour une Base >= 1 ms (forme de Engine::finalize)
  int modN = 0, modDiff = 0;
  for (int i = 0; i < 100000; ++i) {
    const ParamId id = i % 2 ? ParamId::AmpAttack : ParamId::EnvWtAttack;
    const auto& sp = paramSpec(id);
    const double base = 0.001 * std::pow(static_cast<double>(sp.maxValue) / 0.001, u(rng));
    const double acc = (u(rng) * 2.0 - 1.0) * 20.0;
    const double nv = std::min(static_cast<double>(sp.hardMax), std::max(static_cast<double>(sp.hardMin),
                                std::min(static_cast<double>(sp.maxValue), std::max(static_cast<double>(sp.minValue), modulateZeroFloorTime(base, acc)))));
    const double ov = std::min(static_cast<double>(sp.maxValue), std::max(0.001, base * std::exp2(acc)));
    ++modN;
    modDiff += nv != ov;
  }
  const bool ok = configs == 10000 && diff == 0 && modN == 100000 && modDiff == 0;
  TK_CHECK(ok);
  tk::result("MM2-02", ok,
             "(a) attaque >= 1 ms : %d configurations tirees (delai, attaque 1 ms a 5 s, hold, decay, sustain, release, Linear / "
             "Exponential, Loop, sustain modifie, relache, relance), %lld echantillons : sorties ou etapes differentes de l'ancienne "
             "enveloppe %d%s%s ; (b) modulation d'attaque, Base >= 1 ms : %d tirages, ecarts a l'ancienne borne %d ; (c) : barriere",
             configs, samples, diff, first.empty() ? "" : " ; premier : ", first.c_str(), modN, modDiff);
}

void testMM2Shape() {
  int cases = 0, durBad = 0, monoBad = 0, overBad = 0, retrigBad = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  for (double fs : {44100.0, 48000.0, 96000.0})
    for (bool expo : {false, true})
      for (double att : {0.0, 0.0001, 0.0005, 0.0008, 0.0009, 0.00099}) {
        Envelope e;
        e.setSampleRate(fs);
        e.setParameters(0.0, att, 0.0, 1.0, 1.0, 0.5, expo, false);
        e.noteOn();
        ++cases;
        double prev = 0.0;
        int reach = -1;
        for (int i = 1; i <= static_cast<int>(fs * 0.01); ++i) {
          const double v = e.next();
          if (v + 1e-15 < prev) ++monoBad, fail("non monotone");
          if (v > 1.0) ++overBad;
          if (reach < 0 && v >= 1.0) reach = i;
          prev = v;
        }
        const long long want = std::llround(std::max(att, 0.0008) * fs);
        if (reach < 0 || std::llabs(reach - want) > 1 || reach > std::llround(0.001 * fs)) {
          ++durBad;
          fail("attaque " + std::to_string(att) + " a " + std::to_string(fs) + " Hz : 1 atteint en " + std::to_string(reach) + " (attendu " + std::to_string(want) + ")");
        }
        // relance depuis un niveau non nul : départ du niveau courant, pas de saut vers le bas, arrivée à 1
        Envelope r;
        r.setSampleRate(fs);
        r.setParameters(0.0, att, 0.0, 0.05, 0.5, 0.2, expo, false);
        r.noteOn();
        for (int i = 0; i < static_cast<int>(fs * 0.1); ++i) r.next();
        r.noteOff();
        for (int i = 0; i < static_cast<int>(fs * 0.02); ++i) r.next();
        const double from = r.level();
        r.noteOn();
        // montée seulement : jusqu'à l'arrivée à 1 (la décroissance qui suit est normale)
        double p = from, maxUp = 0.0;
        bool down = false;
        for (int i = 0; i < static_cast<int>(fs * 0.002) && p < 1.0; ++i) {
          const double v = r.next();
          down = down || v + 1e-15 < p;
          maxUp = std::max(maxUp, v - p);
          p = v;
        }
        // pas maximal d'un cosinus surélevé de N échantillons : (1 - from) x sin(pi / (2N)) x ... borné par (1 - from) x pi / (2N)
        const double n = static_cast<double>(std::llround(std::max(att, 0.0008) * fs));
        if (from <= 0.0 || down || p < 1.0 || maxUp > (1.0 - from) * kPi / (2.0 * n) + 1e-12) {
          ++retrigBad;
          fail("relance depuis " + std::to_string(from) + " : descente " + (down ? "oui" : "non") + ", arrivee " + std::to_string(p) + ", pas max " + std::to_string(maxUp));
        }
      }
  const bool ok = cases == 36 && durBad == 0 && monoBad == 0 && overBad == 0 && retrigBad == 0;
  TK_CHECK(ok);
  tk::result("MM2-03", ok,
             "fondu des attaques < 1 ms : %d cas (0 a 0,99 ms, 3 frequences, Linear et Exponential) : 1 non atteint en max(A ; 0,8 ms) "
             "+-1 echantillon ou au-dela d'1 ms %d, non monotone %d, depassement de 1 %d ; relance depuis un niveau non nul (saut, "
             "descente ou arrivee manquee) %d%s%s",
             cases, durBad, monoBad, overBad, retrigBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testMM2Range() {
  const ParamId ids[] = {ParamId::AmpAttack, ParamId::EnvWtAttack, ParamId::EnvFmAttack, ParamId::EnvAux1Attack, ParamId::EnvAux2Attack};
  int rangeBad = 0, modBad = 0;
  for (auto id : ids) {
    const auto& sp = paramSpec(id);
    if (sp.minValue != 0.0f || sp.hardMin != 0.0f) ++rangeBad;
    // depuis une Base 0 : une modulation positive allonge l'attaque, une négative la laisse à 0
    const double up = modulateZeroFloorTime(0.0, 0.25 * sp.modScale), down = modulateZeroFloorTime(0.0, -0.25 * sp.modScale);
    if (!(up > 0.0) || down != 0.0) ++modBad;
  }
  const bool ok = rangeBad == 0 && modBad == 0;
  TK_CHECK(ok);
  tk::result("MM2-04c", ok,
             "partie moteur : 5 attaques a minimum et borne dure 0 (ecarts %d) ; depuis une Base 0, modulation +25 %% allonge "
             "l'attaque et -25 %% la laisse a 0 (ecarts %d) ; partie interface : MM2-04 (wrapper)",
             rangeBad, modBad);
}

}  // namespace

void runMM2Tests() {
  std::printf("[MM-2 : attaque a 0 ms]\n");
  testMM2Click();
  testMM2Identity();
  testMM2Shape();
  testMM2Range();
}

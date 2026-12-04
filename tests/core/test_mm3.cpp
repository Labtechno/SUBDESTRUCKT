// SUBDESTRUCKT — MM-3 : courbure par segment d'enveloppe (critères écrits avant le code :
// docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm3/README.md)
//  MM3-01  courbure 0 : enveloppe identique au bit près à celle d'avant MM-3 (copie figée ci-dessous)
//  MM3-02  courbure non nulle : (a) monotonie ; (b) aucun pas > 9 x le plus grand pas du même segment à courbure 0,
//          jonctions comprises ; (c) durée = celle de la courbure 0 à +-1 échantillon ; (d) LIN : au milieu du segment,
//          au-dessus pour une courbure positive, au-dessous pour une négative
//  MM3-03  15 paramètres automatisables et modulables ; automation et modulation changent la sortie ; profondeur 0 : rien
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "RenderHelper.h"
#include "TestKit.h"
#include "core/ModMatrix.h"
#include "core/Parameters.h"
#include "dsp/ModSources.h"
#include "engine/ModRuntime.h"

using namespace sbd;

namespace {

// Copie figée de l'enveloppe d'avant MM-3 (source/dsp/ModSources.h au commit f987937), pour MM3-01.
namespace old3 {
class Envelope {
 public:
  enum class Stage { Idle = 0, Delay, Attack, Hold, Decay, Sustain, Release };
  void setSampleRate(double fs) noexcept { fs_ = fs; }
  void setParameters(double delayS, double attackS, double holdS, double decayS, double sustain, double releaseS,
                     bool exponential, bool loop) noexcept {
    delaySamples_ = static_cast<long long>(std::llround(std::fmax(delayS, 0.0) * fs_));
    holdSamples_ = static_cast<long long>(std::llround(std::fmax(holdS, 0.0) * fs_));
    attackStep_ = 1.0 / (std::fmax(attackS, 1e-6) * fs_);
    // MM-2 : attaque courte (< 1 ms) = fondu ; le suivi d'un sustain qui monte garde la pente d'une attaque d'1 ms
    shortAttack_ = attackS < kShortAttackS;
    if (shortAttack_) {
      fadeSamples_ = std::max<long long>(1, std::llround(std::fmax(attackS, kAntiClickS) * fs_));
      sustainUpStep_ = 1.0 / (kShortAttackS * fs_);
    } else {
      sustainUpStep_ = attackStep_;
    }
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
    fading_ = false;  // MM-2 : une relance repart du niveau courant
    if (delaySamples_ > 0) {
      stage_ = Stage::Delay;
      counter_ = delaySamples_;
    } else {
      stage_ = Stage::Attack;
    }
  }
  void noteOff() noexcept {
    fading_ = false;
    if (stage_ != Stage::Idle) stage_ = Stage::Release;
  }
  void reset() noexcept {
    stage_ = Stage::Idle;
    level_ = 0.0;
    fading_ = false;
  }
  double next() noexcept {
    switch (stage_) {
      case Stage::Idle: level_ = 0.0; break;
      case Stage::Delay:
        if (--counter_ <= 0) stage_ = Stage::Attack;
        break;
      case Stage::Attack:
        if (shortAttack_) {  // MM-2 : fondu en cosinus surélevé
          if (!fading_) {
            fading_ = true;
            fadeK_ = 0;
            fadeFrom_ = level_;
          }
          ++fadeK_;
          if (fadeK_ >= fadeSamples_) {
            level_ = 1.0;
          } else {
            const double x = static_cast<double>(fadeK_) / static_cast<double>(fadeSamples_);
            level_ = fadeFrom_ + (1.0 - fadeFrom_) * (0.5 - 0.5 * std::cos(kPi * x));
          }
        } else if (exp_) {
          level_ += (1.2 - level_) * attackCoef_;
        } else {
          level_ += attackStep_;
        }
        if (level_ >= 1.0) {
          level_ = 1.0;
          fading_ = false;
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
          level_ = std::fmin(sustain_, level_ + sustainUpStep_);  // MM-2 : identique à attackStep_ dès 1 ms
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
  // MM-2 : attaque courte en fondu
  static constexpr double kShortAttackS = 0.001, kAntiClickS = 0.0008, kPi = 3.14159265358979323846;
  bool shortAttack_ = false, fading_ = false;
  long long fadeSamples_ = 1, fadeK_ = 0;
  double fadeFrom_ = 0.0, sustainUpStep_ = 1.0;
  double level_ = 0.0;
  Stage stage_ = Stage::Idle;
};
}  // namespace old3

using St = Envelope::Stage;

void testMM3Identity() {
  std::mt19937_64 rng(0x4D4D3301ull);
  std::uniform_real_distribution<double> u(0.0, 1.0);
  int configs = 0, diff = 0;
  long long samples = 0;
  std::string first;
  for (int c = 0; c < 10000; ++c) {
    const double fs = c % 3 == 0 ? 44100.0 : (c % 3 == 1 ? 48000.0 : 96000.0);
    const double attack = u(rng) < 0.1 ? 0.001 * u(rng) : 0.001 * std::pow(5000.0, u(rng));  // fondus de MM-2 compris
    const double delay = u(rng) < 0.5 ? 0.0 : 0.02 * u(rng), hold = u(rng) < 0.5 ? 0.0 : 0.02 * u(rng);
    const double decay = 0.001 * std::pow(5000.0, u(rng)), sustain = u(rng), release = 0.001 * std::pow(5000.0, u(rng));
    const bool expo = u(rng) < 0.5, loop = u(rng) < 0.2;
    const double sustain2 = u(rng);
    Envelope a;
    old3::Envelope b;
    a.setSampleRate(fs);
    b.setSampleRate(fs);
    a.setParameters(delay, attack, hold, decay, sustain, release, expo, loop);
    if (c % 2 == 0) a.setCurves(0.0, 0.0, 0.0);  // explicite une fois sur deux (défaut sinon)
    b.setParameters(delay, attack, hold, decay, sustain, release, expo, loop);
    a.noteOn();
    b.noteOn();
    const int n = 4096;
    bool same = true;
    for (int i = 0; i < n; ++i) {
      if (i == 1500) {
        a.setParameters(delay, attack, hold, decay, sustain2, release, expo, loop);
        b.setParameters(delay, attack, hold, decay, sustain2, release, expo, loop);
      }
      if (i == 2500) {
        a.noteOff();
        b.noteOff();
      }
      if (i == 3300) {
        a.noteOn();
        b.noteOn();
      }
      const double x = a.next(), y = b.next();
      same = same && x == y && static_cast<int>(a.stage()) == static_cast<int>(b.stage());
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
  const bool ok = configs == 10000 && diff == 0;
  TK_CHECK(ok);
  tk::result("MM3-01", ok,
             "courbures 0 : %d configurations tirees (delai, attaque 0 a 5 s, hold, decay, sustain, release, Linear / Exponential, Loop, sustain "
             "modifie, relache, relance), %lld echantillons : sorties ou etapes differentes de l'enveloppe d'avant MM-3 %d%s%s ; suite du coeur : barriere",
             configs, samples, diff, first.empty() ? "" : " ; premier : ", first.c_str());
}

// un segment observé : niveaux de l'échantillon d'avant, du segment, et de l'échantillon d'après
struct Seg {
  std::vector<double> v;  // v[0] : avant le segment ; v.back() : premier échantillon après
  int len = 0;
};
// fait tourner l'enveloppe jusqu'à la fin du segment `st` qui commence au prochain appel (étape d'avant l'appel = st)
Seg runSegment(Envelope& e, St st, double before) {
  Seg s;
  s.v.push_back(before);
  for (int guard = 0; guard < 2000000; ++guard) {
    const St was = e.stage();
    const double x = e.next();
    s.v.push_back(x);
    if (was != st) break;
    ++s.len;
  }
  // le dernier poussé est le premier échantillon d'après (ou la fin du segment si le suivant commence au même appel)
  return s;
}

void testMM3Shape() {
  int cases = 0, monoBad = 0, stepBad = 0, durBad = 0, bulgeBad = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  const double curves[] = {-1.0, -0.5, -0.1, 0.1, 0.5, 1.0};
  const double rates[] = {44100.0, 48000.0, 96000.0};
  // scénarios : 0 attaque depuis 0 ; 1 décroissance depuis 1 ; 2 relâchement depuis le sustain ; 3 relâchement depuis le
  // milieu de l'attaque ; 4 attaque relancée depuis le milieu d'un relâchement
  static const char* kName[5] = {"attaque depuis 0", "decroissance", "relachement depuis le sustain", "relachement depuis l'attaque", "attaque relancee"};
  for (double fs : rates)
    for (int expo = 0; expo < 2; ++expo)
      for (int sc = 0; sc < 5; ++sc)
        for (double cv : curves) {
          Envelope t, r;
          for (Envelope* e : {&t, &r}) {
            e->setSampleRate(fs);
            e->setParameters(0.0, 0.05, 0.0, 0.08, 0.3, 0.12, expo == 1, false);
          }
          const int seg = sc == 0 || sc == 4 ? 0 : (sc == 1 ? 1 : 2);
          const auto setC = [&] { t.setCurves(seg == 0 ? cv : 0.0, seg == 1 ? cv : 0.0, seg == 2 ? cv : 0.0); };
          if (sc <= 2) setC();  // segment observé : courbure posée dès le début (identique à 0 avant lui)
          double lt = 0.0, lr = 0.0;
          t.noteOn();
          r.noteOn();
          St target = St::Attack;
          if (sc == 1) target = St::Decay;
          if (sc == 2 || sc == 3) target = St::Release;
          if (sc == 4) target = St::Attack;
          // avance jusqu'au début du segment observé
          if (sc == 1) {
            while (t.stage() != St::Decay) lt = t.next(), lr = r.next();
          } else if (sc == 2) {
            while (t.stage() != St::Sustain) lt = t.next(), lr = r.next();
            for (int i = 0; i < 100; ++i) lt = t.next(), lr = r.next();
            t.noteOff();
            r.noteOff();
          } else if (sc == 3) {
            for (int i = 0; i < static_cast<int>(0.03 * fs); ++i) lt = t.next(), lr = r.next();
            setC();
            t.noteOff();
            r.noteOff();
          } else if (sc == 4) {
            while (t.stage() != St::Sustain) lt = t.next(), lr = r.next();
            t.noteOff();
            r.noteOff();
            for (int i = 0; i < static_cast<int>(0.04 * fs); ++i) lt = t.next(), lr = r.next();
            setC();
            t.noteOn();
            r.noteOn();
          }
          ++cases;
          const Seg a = runSegment(t, target, lt), b = runSegment(r, target, lr);
          char where[160];
          std::snprintf(where, sizeof where, "%s, courbure %+.1f, %s, %.1f kHz", kName[sc], cv, expo ? "EXP" : "LIN", fs / 1000.0);
          const bool rising = target == St::Attack;
          bool mono = true;
          for (size_t i = 1; i + 1 < a.v.size(); ++i) mono = mono && (rising ? a.v[i] >= a.v[i - 1] : a.v[i] <= a.v[i - 1]);
          if (!mono) ++monoBad, fail(std::string("non monotone : ") + where);
          double maxA = 0.0, maxB = 0.0;
          for (size_t i = 1; i < a.v.size(); ++i) maxA = std::max(maxA, std::fabs(a.v[i] - a.v[i - 1]));
          for (size_t i = 1; i < b.v.size(); ++i) maxB = std::max(maxB, std::fabs(b.v[i] - b.v[i - 1]));
          if (maxA > 9.0 * maxB + 1e-12) {
            ++stepBad;
            char buf[220];
            std::snprintf(buf, sizeof buf, "pas %.3g > 9 x %.3g : %s", maxA, maxB, where);
            fail(buf);
          }
          if (std::abs(a.len - b.len) > 1) {
            ++durBad;
            fail("duree " + std::to_string(a.len) + " au lieu de " + std::to_string(b.len) + " : " + where);
          }
          if (expo == 0 && a.len > 4 && b.len > 4) {
            const size_t mid = static_cast<size_t>(std::min(a.len, b.len) / 2);
            const double d = a.v[mid] - b.v[mid];
            if (!(cv > 0.0 ? d > 0.0 : d < 0.0)) ++bulgeBad, fail(std::string("bombe du mauvais cote : ") + where);
          }
        }
  const bool ok = cases == 180 && monoBad == 0 && stepBad == 0 && durBad == 0 && bulgeBad == 0;
  TK_CHECK(ok);
  tk::result("MM3-02", ok,
             "%d cas (courbures -1, -0,5, -0,1, +0,1, +0,5, +1 ; LIN et EXP ; 44,1 / 48 / 96 kHz ; attaque depuis 0 et relancee, decroissance, "
             "relachement depuis le sustain et depuis l'attaque) : non monotones %d ; pas > 9 x le plus grand pas a courbure 0 (jonctions comprises) %d ; "
             "duree differente de plus d'un echantillon %d ; LIN, bombe du mauvais cote %d%s%s",
             cases, monoBad, stepBad, durBad, bulgeBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testMM3Params() {
  static const ParamId ids[15] = {ParamId::AmpAttackCurve,     ParamId::AmpDecayCurve,      ParamId::AmpReleaseCurve,    ParamId::EnvWtAttackCurve,
                                  ParamId::EnvWtDecayCurve,    ParamId::EnvWtReleaseCurve,  ParamId::EnvFmAttackCurve,   ParamId::EnvFmDecayCurve,
                                  ParamId::EnvFmReleaseCurve,  ParamId::EnvAux1AttackCurve, ParamId::EnvAux1DecayCurve,  ParamId::EnvAux1ReleaseCurve,
                                  ParamId::EnvAux2AttackCurve, ParamId::EnvAux2DecayCurve,  ParamId::EnvAux2ReleaseCurve};
  int specBad = 0;
  for (auto id : ids) {
    const auto& sp = paramSpec(id);
    if (!sp.automatable || !paramModulatable(id) || sp.minValue != -1.0f || sp.maxValue != 1.0f || sp.defaultValue != 0.0f || sp.randomizable ||
        idx(id) < 703)
      ++specBad;
  }
  // rendu : note longue, enveloppe d'ampli lente (attaque 0,3 s, décroissance 0,4 s, relâchement 0,3 s)
  const auto run = [](float baseCurve, float depth) {
    th::Scenario s;
    s.samples = 48000;
    s.params[ParamId::AmpAttack] = 0.3f;
    s.params[ParamId::AmpDecay] = 0.4f;
    s.params[ParamId::AmpSustain] = 0.4f;
    s.params[ParamId::AmpRelease] = 0.3f;
    s.params[ParamId::AmpAttackCurve] = baseCurve;
    s.params[ParamId::AmpDecayCurve] = baseCurve;
    s.events.push_back(MidiEvent::noteOn(0, 57, 100));
    s.events.push_back(MidiEvent::noteOff(36000, 57));
    if (depth >= 0.0f) {
      s.beforeBlock = [depth](Engine& e, ParamValues&, RouteTable&, long long pos) {
        if (pos != 0) return;
        ModMatrixState m;
        ModRoute r;
        r.id = 1;
        r.source = ModSource::Lfo1;
        r.dest = ParamId::AmpAttackCurve;
        r.depth = depth;
        m.routes.push_back(r);
        m.nextId = 2;
        auto cm = compileModMatrix(m);
        e.setModMatrixImmediate(*cm);
      };
    }
    return th::render(s);
  };
  const auto plain = run(0.0f, -1.0f), automated = run(0.8f, -1.0f), modulated = run(0.0f, 0.5f), zeroDepth = run(0.0f, 0.0f);
  const bool autoChanges = !th::sameFloats(plain.L, automated.L);
  const bool modChanges = !th::sameFloats(plain.L, modulated.L);
  const bool zeroSame = th::sameFloats(plain.L, zeroDepth.L);
  const bool ok = specBad == 0 && autoChanges && modChanges && zeroSame;
  TK_CHECK(ok);
  tk::result("MM3-03", ok,
             "15 courbures (indices 703 a 717) : automatisables, modulables, -1..+1, defaut 0, hors Randomize (ecarts %d) ; rendu d'une note (ampli lente) : "
             "courbure 0,8 (automation) change la sortie %s ; LFO1 -> courbure d'attaque, profondeur 0,5 : change la sortie %s ; profondeur 0 : identique %s",
             specBad, autoChanges ? "oui" : "non", modChanges ? "oui" : "non", zeroSame ? "oui" : "non");
}

}  // namespace

void runMM3Tests() {
  std::printf("[MM-3 : courbure par segment d'enveloppe]\n");
  testMM3Identity();
  testMM3Shape();
  testMM3Params();
}

// ================================================================ ENV-MOD-01 (Q-DEFAUTS-4-DEC, Q-7) : modulation des
// temps et du sustain de l'enveloppe AMP (critère écrit le 2026-12-04 à 09 h 31, avant ce code)
namespace {
void testEnvModulation() {
  using sbd::ParamId;
  static const ParamId amp[6] = {ParamId::AmpDelay, ParamId::AmpAttack, ParamId::AmpHold, ParamId::AmpDecay, ParamId::AmpSustain, ParamId::AmpRelease};
  const auto run = [](ParamId dest, float depth) {
    th::Scenario s;
    s.samples = 108000;
    s.params[ParamId::AmpDelay] = 0.05f;
    s.params[ParamId::AmpAttack] = 0.2f;
    s.params[ParamId::AmpHold] = 0.05f;
    s.params[ParamId::AmpDecay] = 0.3f;
    s.params[ParamId::AmpSustain] = 0.5f;
    s.params[ParamId::AmpRelease] = 0.4f;
    s.events.push_back(MidiEvent::noteOn(12000, 57, 100));  // 0,25 s : LFO1 (1 Hz, sinus) à son sommet
    s.events.push_back(MidiEvent::noteOff(84000, 57));
    if (depth >= 0.0f) {
      s.beforeBlock = [dest, depth](Engine& e, ParamValues&, RouteTable&, long long pos) {
        if (pos != 0) return;
        ModMatrixState m;
        ModRoute r;
        r.id = 1;
        r.source = ModSource::Lfo1;
        r.dest = dest;
        r.depth = depth;
        m.routes.push_back(r);
        m.nextId = 2;
        auto cm = compileModMatrix(m);
        e.setModMatrixImmediate(*cm);
      };
    }
    return th::render(s);
  };
  const auto plain = run(ParamId::AmpAttack, -1.0f);
  int same = 0, zeroDiff = 0;
  std::string first;
  for (auto id : amp) {
    const auto mod = run(id, 0.5f), zero = run(id, 0.0f);
    if (th::sameFloats(plain.L, mod.L)) ++same, first = first.empty() ? std::string(paramSpec(id).name) + " : sortie inchangee" : first;
    if (!th::sameFloats(plain.L, zero.L)) ++zeroDiff, first = first.empty() ? std::string(paramSpec(id).name) + " : profondeur 0 change la sortie" : first;
  }
  // (c) tremolo du sustain : valeurs efficaces sur 100 ms pendant la note tenue (0,95 à 1,7 s)
  const auto ratio = [](const std::vector<float>& x) {
    double lo = 1e30, hi = 0.0;
    for (long long w = 45600; w + 4800 <= 81600; w += 4800) {
      double acc = 0.0;
      for (long long i = w; i < w + 4800; ++i) acc += static_cast<double>(x[static_cast<size_t>(i)]) * x[static_cast<size_t>(i)];
      const double rms = std::sqrt(acc / 4800.0);
      lo = std::min(lo, rms);
      hi = std::max(hi, rms);
    }
    return lo > 0.0 ? hi / lo : 0.0;
  };
  const double rPlain = ratio(plain.L), rSus = ratio(run(ParamId::AmpSustain, 0.5f).L);
  const bool ok = same == 0 && zeroDiff == 0 && rSus > 1.2 && rPlain < 1.05 && rPlain > 0.0;
  TK_CHECK(ok);
  tk::result("ENV-MOD-01", ok,
             "enveloppe AMP, LFO1 1 Hz, note a 0,25 s : (a) 6 reglages lies (profondeur 0,5), sortie inchangee %d ; (b) profondeur 0, sortie changee %d ; (c) note tenue, "
             "valeur efficace max / min sur 100 ms : sustain module %.3f (> 1,2), sans liaison %.3f (< 1,05)%s%s",
             same, zeroDiff, rSus, rPlain, first.empty() ? "" : " ; premier : ", first.c_str());
}
// ENV-PLAY-01 (Q-9, critère écrit le 2026-12-04 à 14 h 06, avant le code) : étape et temps publiés des enveloppes AMP et WT
void testEnvPlayhead() {
  using sbd::ParamId;
  constexpr long long kFs = 48000;
  th::Scenario s;
  s.samples = 2 * kFs;
  // AMP : réglages nommés (ordre du registre différent) ; WT : délai, attaque, maintien, décroissance, sustain, relâchement
  const ParamId amp[6] = {ParamId::AmpDelay, ParamId::AmpAttack, ParamId::AmpHold, ParamId::AmpDecay, ParamId::AmpSustain, ParamId::AmpRelease};
  const float v[6] = {0.1f, 0.2f, 0.1f, 0.3f, 0.5f, 0.4f};
  for (int d = 0; d < 6; ++d) {
    s.params[amp[d]] = v[d];
    s.params[static_cast<ParamId>(idx(ParamId::EnvWtDelay) + d)] = v[d];
  }
  s.events.push_back(MidiEvent::noteOn(0, 57, 100));
  s.events.push_back(MidiEvent::noteOff(kFs, 57));
  struct Read {
    long long pos;
    int stage[2];
    float time[2];
  };
  auto reads = std::make_shared<std::vector<Read>>();
  s.beforeBlock = [reads](Engine& e, ParamValues&, RouteTable&, long long pos) {
    if (pos == 0) return;
    auto& t = e.telemetry();
    Read r{pos, {t.envStage[0].load(), t.envStage[1].load()}, {t.envStageTime[0].load(), t.envStageTime[1].load()}};
    reads->push_back(r);
  };
  th::render(s);
  // instants (Linear) : délai 0,1 ; attaque 0,2 -> 0,3 ; maintien 0,1 -> 0,4 ; décroissance (1 - S) x D = 0,15 -> 0,55 ;
  // sustain jusqu'à 1,0 ; relâchement S x R = 0,2 -> 1,2 ; repos ensuite
  const double edge[7] = {0.0, 0.1, 0.3, 0.4, 0.55, 1.0, 1.2};
  const auto expected = [&](double t) {
    for (int k = 5; k >= 0; --k)
      if (t >= edge[k]) return k + 1;  // 1 délai .. 6 relâchement
    return 0;
  };
  const double tol = 2.0 * 256.0 / kFs;
  int checked = 0, stageBad = 0, timeBad = 0, idleBad = 0;
  std::string first;
  for (const auto& r : *reads) {
    const double t = static_cast<double>(r.pos) / kFs;
    bool nearEdge = false;
    for (double ed : edge) nearEdge = nearEdge || std::fabs(t - ed) < tol;
    if (nearEdge) continue;
    const int want = t > edge[6] ? 0 : expected(t);
    for (int k = 0; k < 2; ++k) {
      ++checked;
      if (r.stage[k] != want) {
        (want == 0 ? idleBad : stageBad) += 1;
        if (first.empty()) first = "t " + std::to_string(t) + " s, enveloppe " + std::to_string(k) + " : etape " + std::to_string(r.stage[k]) + " au lieu de " + std::to_string(want);
        continue;
      }
      if (want >= 1 && std::fabs(static_cast<double>(r.time[k]) - (t - edge[want - 1])) > tol) {
        ++timeBad;
        if (first.empty()) first = "t " + std::to_string(t) + " s, enveloppe " + std::to_string(k) + " : temps " + std::to_string(r.time[k]);
      }
    }
  }
  const bool ok = checked > 600 && stageBad == 0 && timeBad == 0 && idleBad == 0;
  TK_CHECK(ok);
  tk::result("ENV-PLAY-01", ok,
             "AMP et WT (0,1 / 0,2 / 0,1 / 0,3 s, S 0,5, R 0,4 s, Linear), note de 0 a 1 s, blocs de 256 a 48 kHz : %d lectures hors frontieres ; (a) etape "
             "fausse %d ; (b) temps dans l'etape hors 2 blocs %d ; (c) repos apres 1,2 s faux %d ; (d) son : rendus figes de la suite inchanges (ST-02, "
             "oracles)%s%s",
             checked, stageBad, timeBad, idleBad, first.empty() ? "" : " ; premier : ", first.c_str());
}
}  // namespace

void runEnvModulationTests() {
  testEnvModulation();
  testEnvPlayhead();
}

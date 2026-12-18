// SUBDESTRUCKT — L3 — sources de modulation : enveloppes DAHDSR, LFO, aléatoires, chaos, suiveurs.
// Toutes déterministes, sans allocation, au rythme moteur.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>

#include "DspConstants.h"
#include "Rng.h"

namespace sbd {

// Enveloppe Delay-Attack-Hold-Decay-Sustain-Release.
//  - Linear : segments linéaires, temps = parcours pleine échelle (identique à l'ADSR de la tranche b5 si delay = hold = 0).
//  - Exponential : segments à une constante de temps (attaque vers 1,2 tronquée à 1 ; décroissances vers la cible,
//    seuil de fin à -100 dB) ; le temps réglé correspond à environ -60 dB du parcours.
//  - Loop : tant que le gate est tenu, le cycle Attack-Hold-Decay redémarre à l'arrivée au sustain.
// Note-on relance depuis le niveau courant (pas de saut à zéro) ; note-off passe en relâchement depuis le niveau courant.
// MM-2 (décision du propriétaire du 2026-12-03) : une attaque de moins d'1 ms est un fondu en cosinus surélevé de durée
// max(attaque ; 0,8 ms), depuis le niveau courant jusqu'à 1 (Linear et Exponential) : attaque perçue instantanée, sans
// clic. Une attaque d'1 ms ou plus est inchangée au bit près.
// MM-3 (2026-12-03) : courbure par segment (attaque, décroissance, relâchement), -1..+1. Courbure 0 : code d'avant, au bit
// près. Courbure non nulle : niveau = départ + (arrivée - départ) x base(w(p)), p = avancement du segment à la vitesse
// d'avant (durée inchangée), base = forme d'avant normalisée (droite ou exponentielle), w(p) = expm1(a p) / expm1(a),
// a = 8 x courbure, de signe tel qu'une courbure positive bombe le segment vers le haut (docs N-MISSION-MOTEUR/mm3).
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
  // MM-3 : courbures de l'attaque, de la décroissance et du relâchement (-1..+1 ; 0 = forme d'avant au bit près)
  void setCurves(double attackCurve, double decayCurve, double releaseCurve) noexcept {
    curve_[0] = std::fmin(std::fmax(attackCurve, -1.0), 1.0);
    curve_[1] = std::fmin(std::fmax(decayCurve, -1.0), 1.0);
    curve_[2] = std::fmin(std::fmax(releaseCurve, -1.0), 1.0);
  }
  void noteOn() noexcept {
    segStage_ = Stage::Idle;  // MM-3 : un segment courbé repart du niveau courant
    fading_ = false;  // MM-2 : une relance repart du niveau courant
    if (delaySamples_ > 0) {
      stage_ = Stage::Delay;
      counter_ = delaySamples_;
    } else {
      stage_ = Stage::Attack;
    }
    lastStage_ = stage_;  // Q-9 : une note relance le compte de l'étape, même si l'étape ne change pas
    stageSamples_ = 0;
  }
  void noteOff() noexcept {
    segStage_ = Stage::Idle;
    fading_ = false;
    if (stage_ != Stage::Idle) stage_ = Stage::Release;
    lastStage_ = stage_;
    stageSamples_ = 0;
  }
  void reset() noexcept {
    stage_ = Stage::Idle;
    level_ = 0.0;
    fading_ = false;
    segStage_ = Stage::Idle;
    lastStage_ = Stage::Idle;
    stageSamples_ = 0;
  }
  double next() noexcept {
    // Q-9 (tête de lecture des enveloppes, télémétrie seule : aucun effet sur le niveau) : échantillons déjà passés dans
    // l'étape courante
    if (stage_ == lastStage_) {
      ++stageSamples_;
    } else {
      lastStage_ = stage_;
      stageSamples_ = 0;
    }
    switch (stage_) {
      case Stage::Idle: level_ = 0.0; break;
      case Stage::Delay:
        if (--counter_ <= 0) stage_ = Stage::Attack;
        break;
      case Stage::Attack:
        if (shortAttack_ || curve_[0] == 0.0) segStage_ = Stage::Idle;  // MM-3 : chemin d'avant, aucun segment courbé en cours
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
        } else if (curve_[0] != 0.0) {  // MM-3 : attaque courbée
          curvedStep(Stage::Attack, 1.0);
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
        if (curve_[1] == 0.0) segStage_ = Stage::Idle;
        if (level_ > sustain_ && curve_[1] != 0.0) {  // MM-3 : décroissance courbée
          if (curvedStep(Stage::Decay, sustain_)) {
            level_ = sustain_;
            stage_ = Stage::Sustain;
          }
        } else if (level_ > sustain_) {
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
        if (curve_[2] == 0.0) segStage_ = Stage::Idle;
        if (curve_[2] != 0.0) {  // MM-3 : relâchement courbé
          if (curvedStep(Stage::Release, 0.0)) {
            level_ = 0.0;
            stage_ = Stage::Idle;
          }
        } else if (exp_) {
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
  long long stageSamples() const noexcept { return stageSamples_; }  // Q-9 : temps passé dans l'étape (échantillons)
  bool active() const noexcept { return stage_ != Stage::Idle; }
  // MM-3 : déformation de l'avancement (expm1(a p) / expm1(a), w(p) = p pour a nul)
  static double warp(double p, double a) noexcept { return std::fabs(a) < 1e-9 ? p : std::expm1(a * p) / std::expm1(a); }

 private:
  // MM-3 : un échantillon d'un segment courbé vers `target` (1 pour l'attaque, le sustain lu à chaque échantillon pour la
  // décroissance, 0 pour le relâchement) ; renvoie vrai à la fin du segment (le niveau est alors fixé par l'appelant,
  // sauf l'attaque qui le compare à 1 comme avant). Durées et formes de base identiques au code d'avant.
  bool curvedStep(Stage st, double target) noexcept {
    const int k = st == Stage::Attack ? 0 : (st == Stage::Decay ? 1 : 2);
    if (segStage_ != st) {  // début du segment (ou relance) : départ = niveau courant
      segStage_ = st;
      segFrom_ = level_;
      segP_ = 0.0;
      segK_ = 0.0;
      if (exp_) {
        if (st == Stage::Attack) segK_ = std::log((1.2 - std::fmin(segFrom_, 1.0)) / 0.2);
        else segK_ = std::log(std::fmax(std::fabs(segFrom_ - target), 1e-5) / 1e-5);
      }
    }
    const double range = st == Stage::Attack ? 1.0 - segFrom_ : segFrom_ - target;
    if (!(range > 0.0)) {
      level_ = target;
      segStage_ = Stage::Idle;
      return true;
    }
    // avancement par échantillon : même durée que le segment d'avant (pente en LIN ; constante de temps en EXP)
    double dp;
    if (exp_) {
      const double coef = st == Stage::Attack ? attackCoef_ : (st == Stage::Decay ? decayCoef_ : releaseCoef_);
      dp = segK_ > 0.0 ? -std::log1p(-coef) / segK_ : 1.0;
    } else {
      const double step = st == Stage::Attack ? attackStep_ : (st == Stage::Decay ? decayStep_ : releaseStep_);
      dp = step / range;
    }
    segP_ += dp;
    if (segP_ >= 1.0) {
      level_ = target;
      segStage_ = Stage::Idle;
      return true;
    }
    // bombé vers le haut pour une courbure positive : montée concave (a < 0), descente convexe (a > 0)
    const double a = (st == Stage::Attack ? -8.0 : 8.0) * curve_[static_cast<size_t>(k)];
    const double q = warp(segP_, a);
    double f;  // fraction parcourue de départ vers arrivée
    if (!exp_) {
      f = q;
    } else if (st == Stage::Attack) {
      f = (1.2 - segFrom_) * (-std::expm1(-segK_ * q)) / range;  // 1,2 - (1,2 - départ) e^(-K q), normalisé
    } else {
      f = 1.0 - (std::exp(-segK_ * q) - std::exp(-segK_)) / (-std::expm1(-segK_));  // reste normalisé à 0 en fin
    }
    level_ = st == Stage::Attack ? segFrom_ + range * f : target + range * (1.0 - f);
    return false;
  }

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
  // MM-3 : courbures et état du segment courbé en cours
  std::array<double, 3> curve_{0.0, 0.0, 0.0};
  Stage segStage_ = Stage::Idle;
  double segFrom_ = 0.0, segP_ = 0.0, segK_ = 0.0;
  double level_ = 0.0;
  Stage stage_ = Stage::Idle;
  Stage lastStage_ = Stage::Idle;  // Q-9 : étape du dernier échantillon compté
  long long stageSamples_ = 0;     // Q-9 : échantillons passés dans l'étape courante (télémétrie)
};

// MM-4 (2026-12-04) : options d'un LFO, appliquées après sa forme, dans cet ordre : une fois (un seul cycle après la
// note, puis dernière valeur tenue), délai (sortie 0) et montée (gain linéaire 0 -> 1), lissage (un pôle, sans
// dépassement). Toutes à 0 / Off : la sortie est l'entrée au bit près (aucun calcul ; docs N-MISSION-MOTEUR/mm4).
class LfoShaper {
 public:
  void setSampleRate(double fs) noexcept { fs_ = fs > 0.0 ? fs : 48000.0; }
  void setParameters(double delayS, double riseS, double smoothS, bool oneShot) noexcept {
    delaySamples_ = std::llround(std::fmax(delayS, 0.0) * fs_);
    riseSamples_ = std::llround(std::fmax(riseS, 0.0) * fs_);
    if (smoothS != smoothS_) {  // coefficient recalculé au seul changement
      smoothS_ = smoothS;
      smoothCoef_ = smoothS > 0.0 ? -std::expm1(-1.0 / (smoothS * fs_)) : 1.0;
    }
    oneShot_ = oneShot;
    const bool was = active_;
    active_ = oneShot_ || delaySamples_ > 0 || riseSamples_ > 0 || smoothS_ > 0.0;
    if (active_ && !was) primed_ = false;  // options allumées : le lissage part de la prochaine entrée
  }
  bool bypass() const noexcept { return !active_; }
  // note qui relance : délai, montée et cycle unique repartent (la phase du LFO est relancée par l'appelant)
  void trigger() noexcept {
    elapsed_ = 0;
    cycle_ = 0.0;
    done_ = false;
  }
  void reset() noexcept {
    elapsed_ = std::numeric_limits<long long>::max() / 2;  // aucune note depuis la remise à zéro : délai et montée passés
    cycle_ = 0.0;
    done_ = true;
    first_ = true;
    primed_ = false;
  }
  // y : sortie de la forme ; inc : avance de phase de cet échantillon (cycles)
  double process(double y, double inc, double* factor = nullptr, bool* held = nullptr) noexcept {
    if (!active_) return y;
    double v = y;
    if (oneShot_) {
      if (first_) {  // aucune note depuis la remise à zéro : valeur de départ tenue
        held_ = y;
        first_ = false;
      }
      if (!done_) {
        cycle_ += inc;
        if (cycle_ >= 1.0) done_ = true;  // le cycle est fini : on garde la dernière valeur du cycle
        else held_ = y;
      }
      v = held_;
    }
    if (held) *held = oneShot_ && done_;
    if (elapsed_ < delaySamples_) {
      if (factor) *factor = 0.;
      v = 0.0;
    } else if (riseSamples_ > 0 && elapsed_ - delaySamples_ < riseSamples_) {
      const double scale = static_cast<double>(elapsed_ - delaySamples_) / static_cast<double>(riseSamples_);
      v *= scale;
      if (factor) *factor = scale;
    } else if (factor) {
      *factor = 1.;
    }
    if (elapsed_ < std::numeric_limits<long long>::max() / 2) ++elapsed_;
    if (smoothS_ > 0.0) {
      if (!primed_) {
        z_ = v;
        primed_ = true;
      }
      z_ += (v - z_) * smoothCoef_;
      v = z_;
    }
    return v;
  }

 private:
  double fs_ = 48000.0, smoothS_ = 0.0, smoothCoef_ = 1.0, z_ = 0.0, held_ = 0.0, cycle_ = 0.0;
  long long delaySamples_ = 0, riseSamples_ = 0, elapsed_ = std::numeric_limits<long long>::max() / 2;
  bool oneShot_ = false, active_ = false, done_ = true, first_ = true, primed_ = false;
};

// Courbe personnalisée d'un LFO (2..8 points), y dans [-1,1].
struct LfoCurve {
  int n = 2;
  std::array<float, 8> x{0.0f, 1.0f}, y{-1.0f, 1.0f};
  double eval(double p) const noexcept {
    if (p <= x[0]) return y[0];
    for (int k = 1; k < n; ++k)
      if (p <= x[static_cast<size_t>(k)]) {
        const double t = (p - x[static_cast<size_t>(k - 1)]) / (x[static_cast<size_t>(k)] - x[static_cast<size_t>(k - 1)]);
        return y[static_cast<size_t>(k - 1)] + t * (y[static_cast<size_t>(k)] - y[static_cast<size_t>(k - 1)]);
      }
    return y[static_cast<size_t>(n - 1)];
  }
};

// LFO : sortie bipolaire [-1,1]. Formes : 0 Sine, 1 Triangle, 2 Saw Up, 3 Saw Down, 4 Square, 5 Random Hold,
// 6 Random Smooth, 7 Custom. Phase continue ; un nouveau tirage aléatoire à chaque cycle (flux dédié).
class Lfo {
 public:
  void init(std::uint64_t seed, StreamId id) noexcept {
    rng_.init(seed, id);
    a_ = rng_.bipolar();
    b_ = rng_.bipolar();
  }
  void resetPhase(double p) noexcept { phase_ = p - std::floor(p); }
  void setPhase(double p) noexcept { phase_ = p - std::floor(p); }
  double phase() const noexcept { return phase_; }
  // R2-M (RM-LFO-01) : phase de lecture du dernier échantillon calculé (phase + décalage, dans [0, 1)), publiée en
  // télémétrie pour l'aperçu de l'interface. Lecture seule : aucun effet sur la sortie.
  double readPhase() const noexcept { return read_; }
  double next(int shape, double inc, double offset, const LfoCurve* curve) noexcept {
    double p = phase_ + offset;
    p -= std::floor(p);
    read_ = p;
    double y = 0.0;
    switch (shape) {
      case 0: y = std::sin(kTwoPi * p); break;
      case 1: y = p < 0.25 ? 4.0 * p : (p < 0.75 ? 2.0 - 4.0 * p : 4.0 * p - 4.0); break;
      case 2: y = 2.0 * p - 1.0; break;
      case 3: y = 1.0 - 2.0 * p; break;
      case 4: y = p < 0.5 ? 1.0 : -1.0; break;
      case 5: y = a_; break;
      case 6: {
        const double t = 0.5 - 0.5 * std::cos(kPi * phase_);
        y = a_ + t * (b_ - a_);
        break;
      }
      case 7: y = curve ? curve->eval(p) : 0.0; break;
      default: break;
    }
    phase_ += inc;
    if (phase_ >= 1.0 || phase_ < 0.0) {
      phase_ -= std::floor(phase_);
      a_ = b_;
      b_ = rng_.bipolar();
    }
    return y;
  }

 private:
  double phase_ = 0.0, a_ = 0.0, b_ = 0.0, read_ = 0.0;
  RngStream rng_;
};

// Aléatoire global : Hold (palier par période) et Smooth (interpolation cosinus), bipolaires.
class RandomSource {
 public:
  void init(std::uint64_t seed, StreamId id) noexcept {
    rng_.init(seed, id);
    a_ = rng_.bipolar();
    b_ = rng_.bipolar();
    phase_ = 0.0;
  }
  std::array<double, 2> pair() const noexcept { return {a_, b_}; }
  double next(double inc, bool smooth, bool* renewed = nullptr) noexcept {
    const double y = smooth ? a_ + (0.5 - 0.5 * std::cos(kPi * phase_)) * (b_ - a_) : a_;
    phase_ += inc;
    if (renewed) *renewed = phase_ >= 1.0;
    if (phase_ >= 1.0) {
      phase_ -= std::floor(phase_);
      a_ = b_;
      b_ = rng_.bipolar();
    }
    return y;
  }

 private:
  RngStream rng_;
  double a_ = 0.0, b_ = 0.0, phase_ = 0.0;
};

// Chaos déterministe. Trois modèles candidats (décision CHAOS-01 dans le tracker) ; le moteur utilise kChaosModel.
// Sorties normalisées dans [-1,1] (bornes dures), intégration bornée par pas maximal.
enum class ChaosModel : std::uint8_t { Lorenz = 0, Rossler = 1, Logistic = 2 };
class Chaos {
 public:
  double x() const noexcept { return x_; }
  double z() const noexcept { return z_; }
  void reset(ChaosModel m, double seedJitter = 0.0) noexcept {
    model_ = m;
    x_ = 0.1 + seedJitter;
    y_ = 0.0;
    z_ = 0.0;
    if (m == ChaosModel::Rossler) {
      x_ = 1.0 + seedJitter;
      y_ = 1.0;
    }
    if (m == ChaosModel::Logistic) x_ = 0.4 + 0.1 * seedJitter;
    phase_ = 0.0;
    prev_ = cur_ = 0.0;
  }
  // rateHz : vitesse d'évolution ; fs : rythme d'appel.
  double next(double rateHz, double fs) noexcept {
    switch (model_) {
      case ChaosModel::Lorenz: {
        // pas d'intégration proportionnel à la vitesse, découpé pour rester stable (dt <= 0.01)
        double dt = rateHz / fs * 0.5;
        int steps = 1;
        while (dt / steps > 0.01 && steps < 64) ++steps;
        const double h = dt / steps;
        for (int i = 0; i < steps; ++i) {
          const double dx = 10.0 * (y_ - x_), dy = x_ * (28.0 - z_) - y_, dz = x_ * y_ - (8.0 / 3.0) * z_;
          // Heun (RK2)
          const double xe = x_ + h * dx, ye = y_ + h * dy, ze = z_ + h * dz;
          const double dx2 = 10.0 * (ye - xe), dy2 = xe * (28.0 - ze) - ye, dz2 = xe * ye - (8.0 / 3.0) * ze;
          x_ += 0.5 * h * (dx + dx2);
          y_ += 0.5 * h * (dy + dy2);
          z_ += 0.5 * h * (dz + dz2);
        }
        if (!std::isfinite(x_) || std::fabs(x_) > 100.0) reset(model_);
        return clamp1(x_ / 20.0);
      }
      case ChaosModel::Rossler: {
        double dt = rateHz / fs * 3.0;
        int steps = 1;
        while (dt / steps > 0.02 && steps < 64) ++steps;
        const double h = dt / steps;
        for (int i = 0; i < steps; ++i) {
          const double dx = -y_ - z_, dy = x_ + 0.2 * y_, dz = 0.2 + z_ * (x_ - 5.7);
          const double xe = x_ + h * dx, ye = y_ + h * dy, ze = z_ + h * dz;
          const double dx2 = -ye - ze, dy2 = xe + 0.2 * ye, dz2 = 0.2 + ze * (xe - 5.7);
          x_ += 0.5 * h * (dx + dx2);
          y_ += 0.5 * h * (dy + dy2);
          z_ += 0.5 * h * (dz + dz2);
        }
        if (!std::isfinite(x_) || std::fabs(x_) > 100.0) reset(model_);
        return clamp1(x_ / 12.0);
      }
      case ChaosModel::Logistic: {
        // une itération par période, interpolation linéaire entre itérés
        phase_ += rateHz / fs;
        if (phase_ >= 1.0) {
          phase_ -= std::floor(phase_);
          prev_ = cur_;
          x_ = 3.9 * x_ * (1.0 - x_);
          if (!(x_ > 0.0 && x_ < 1.0)) x_ = 0.4;
          cur_ = 2.0 * x_ - 1.0;
        }
        return prev_ + phase_ * (cur_ - prev_);
      }
    }
    return 0.0;
  }

 private:
  static double clamp1(double v) noexcept { return v > 1.0 ? 1.0 : (v < -1.0 ? -1.0 : v); }
  ChaosModel model_ = ChaosModel::Lorenz;
  double x_ = 0.1, y_ = 0.0, z_ = 0.0, phase_ = 0.0, prev_ = 0.0, cur_ = 0.0;
};
constexpr ChaosModel kChaosModel = ChaosModel::Lorenz;

// Suiveur d'enveloppe crête (attaque/relâchement à une constante de temps). Sortie [0, ~].
class Follower {
 public:
  void setup(double fs, double attackS, double releaseS) noexcept {
    a_ = 1.0 - std::exp(-1.0 / (std::fmax(attackS, 1e-5) * fs));
    r_ = 1.0 - std::exp(-1.0 / (std::fmax(releaseS, 1e-5) * fs));
  }
  void reset() noexcept { y_ = 0.0; }
  double process(double x) noexcept {
    const double v = std::fabs(x);
    y_ += (v > y_ ? a_ : r_) * (v - y_);
    if (y_ < 1e-12) y_ = 0.0;
    return y_;
  }
  double value() const noexcept { return y_; }

 private:
  double a_ = 1.0, r_ = 1.0, y_ = 0.0;
};

}  // namespace sbd

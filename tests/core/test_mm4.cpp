// SUBDESTRUCKT — MM-4 : options des LFO (critères écrits avant le code : docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm4/README.md)
//  MM4-01  (a) options à 0 / Off : sortie = entrée au bit près ; (b) suite du coeur : barrière
//  MM4-02  une fois : un cycle après la note (période +-1 échantillon), puis dernière valeur tenue ; relance à la note
//  MM4-03  lissage : aucun dépassement, transitions monotones, 63 % en une constante de temps (+-1 échantillon)
//  MM4-04  délai : sortie 0 (délai x fs +-1) ; montée : gain = temps / montée (<= 1e-9) ; relance à la note
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>  // std::llabs (libc++ ne l'apporte pas par <cmath>)
#include <random>
#include <string>

#include "TestKit.h"
#include "dsp/ModSources.h"

using namespace sbd;

namespace {

void testMM4Identity() {
  std::mt19937_64 rng(0x4D4D3401ull);
  std::uniform_real_distribution<double> u(-1.0, 1.0);
  int seqs = 0, diff = 0;
  long long samples = 0;
  for (int c = 0; c < 10000; ++c) {
    LfoShaper sh;
    sh.setSampleRate(c % 2 ? 48000.0 : 96000.0);
    sh.reset();
    if (c % 3 == 0) {  // options allumées puis éteintes : retour au bit près
      sh.setParameters(0.01, 0.02, 0.005, true);
      for (int i = 0; i < 50; ++i) sh.process(u(rng), 0.001);
    }
    sh.setParameters(0.0, 0.0, 0.0, false);
    bool same = sh.bypass();
    for (int i = 0; i < 512; ++i) {
      if (i % 97 == 0) sh.trigger();
      if (i % 211 == 0) sh.reset();
      const double y = u(rng);
      same = same && sh.process(y, 0.002) == y;
    }
    samples += 512;
    ++seqs;
    diff += same ? 0 : 1;
  }
  const bool ok = seqs == 10000 && diff == 0;
  TK_CHECK(ok);
  tk::result("MM4-01", ok,
             "(a) options a 0 / Off : %d suites tirees (relances, remises a zero, options allumees puis eteintes), %lld echantillons : sortie "
             "differente de l'entree ou traitement actif %d ; (b) suite du coeur : barriere",
             seqs, samples, diff);
}

void testMM4OneShot() {
  int cases = 0, followBad = 0, holdBad = 0, retrigBad = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  static const int shapes[6] = {0, 1, 2, 3, 4, 7};  // Sine, Triangle, Saw Up, Saw Down, Square, Custom
  LfoCurve curve;
  for (double fs : {44100.0, 48000.0, 96000.0})
    for (double hz : {0.5, 2.0, 20.0})
      for (int shape : shapes) {
        ++cases;
        Lfo lfo;
        lfo.init(7, StreamId::Lfo1);
        LfoShaper sh;
        sh.setSampleRate(fs);
        sh.reset();
        sh.setParameters(0.0, 0.0, 0.0, true);
        const double inc = hz / fs;
        const long long period = std::llround(fs / hz);
        char where[96];
        std::snprintf(where, sizeof where, "forme %d, %.1f Hz, %.1f kHz", shape, hz, fs / 1000.0);
        for (int round = 0; round < 2; ++round) {
          lfo.resetPhase(0.0);
          sh.trigger();
          long long follow = 0;
          double last = 0.0;
          bool following = true, constant = true;
          double held = 0.0;
          for (long long i = 0; i < 2 * period + 10; ++i) {
            const double y = lfo.next(shape, inc, 0.0, &curve);
            const double v = sh.process(y, inc);
            if (following && v == y) {
              ++follow;
              last = v;
              continue;
            }
            if (following) {
              following = false;
              held = v;
            }
            constant = constant && v == held;
          }
          if (std::llabs(follow - period) > 1) {
            ++(round == 0 ? followBad : retrigBad);
            fail(std::string(where) + " : cycle de " + std::to_string(follow) + " echantillons au lieu de " + std::to_string(period));
          }
          if (!constant || held != last) ++holdBad, fail(std::string(where) + " : valeur tenue non constante ou differente de la derniere du cycle");
        }
      }
  const bool ok = cases == 54 && followBad == 0 && holdBad == 0 && retrigBad == 0;
  TK_CHECK(ok);
  tk::result("MM4-02", ok,
             "%d cas (Sine, Triangle, Saw Up, Saw Down, Square, Custom ; 0,5 / 2 / 20 Hz ; 44,1 / 48 / 96 kHz) : cycle unique de duree fausse (+-1 "
             "echantillon) %d ; valeur tenue non constante ou differente de la derniere du cycle %d ; relance a la note fausse %d%s%s",
             cases, followBad, holdBad, retrigBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testMM4Smooth() {
  int cases = 0, overBad = 0, monoBad = 0, tauBad = 0;
  std::string first;
  const double fs = 48000.0;
  for (double tau : {0.001, 0.01, 0.1, 1.0}) {
    ++cases;
    LfoShaper sh;
    sh.setSampleRate(fs);
    sh.reset();
    sh.setParameters(0.0, 0.0, tau, false);
    // carré +-1 (demi-période 6 constantes de temps), puis un saut isolé pour la constante de temps
    const long long half = std::llround(6.0 * tau * fs);
    double prev = 0.0;
    bool started = false;
    for (int h = 0; h < 4; ++h)
      for (long long i = 0; i < half; ++i) {
        const double x = h % 2 == 0 ? -1.0 : 1.0;
        const double v = sh.process(x, 0.0);
        if (v > 1.0 || v < -1.0) ++overBad;
        if (started && i > 0 && (x > 0.0 ? v < prev : v > prev)) ++monoBad;
        prev = v;
        started = true;
      }
    LfoShaper st;
    st.setSampleRate(fs);
    st.reset();
    st.setParameters(0.0, 0.0, tau, false);
    st.process(-1.0, 0.0);  // départ à -1
    long long n = 0;
    double v = -1.0;
    while (v < -1.0 + 2.0 * (1.0 - std::exp(-1.0)) && n < 10 * static_cast<long long>(tau * fs) + 10) {
      v = st.process(1.0, 0.0);
      ++n;
    }
    if (std::llabs(n - std::llround(tau * fs)) > 1) {
      ++tauBad;
      if (first.empty()) first = "constante " + std::to_string(tau) + " s : 63 % en " + std::to_string(n) + " echantillons";
    }
  }
  const bool ok = cases == 4 && overBad == 0 && monoBad == 0 && tauBad == 0;
  TK_CHECK(ok);
  tk::result("MM4-03", ok,
             "%d lissages (1 ms, 10 ms, 100 ms, 1 s ; carre +-1, 48 kHz) : echantillons hors [-1 ; +1] %d ; transitions non monotones %d ; 63 %% du saut hors "
             "d'une constante de temps +-1 echantillon %d (lissage 0 : MM4-01)%s%s",
             cases, overBad, monoBad, tauBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testMM4DelayRise() {
  int cases = 0, delayBad = 0, riseBad = 0, afterBad = 0, retrigBad = 0;
  std::string first;
  const double fs = 48000.0;
  for (double d : {0.0, 0.01, 0.5})
    for (double r : {0.0, 0.02, 1.0}) {
      if (d == 0.0 && r == 0.0) continue;
      ++cases;
      LfoShaper sh;
      sh.setSampleRate(fs);
      sh.reset();
      sh.setParameters(d, r, 0.0, false);
      const long long D = std::llround(d * fs), R = std::llround(r * fs);
      for (int round = 0; round < 2; ++round) {
        sh.trigger();
        long long zeros = 0;
        bool gainOk = true, after = true;
        for (long long i = 0; i < D + R + 200; ++i) {
          const double y = 0.25 + 0.5 * std::sin(0.001 * static_cast<double>(i));
          const double v = sh.process(y, 0.0001);
          if (i < D) {
            zeros += v == 0.0 ? 1 : 0;
          } else if (i < D + R) {
            const double g = static_cast<double>(i - D) / static_cast<double>(R);
            gainOk = gainOk && std::fabs(v - y * g) <= 1e-9;
          } else {
            after = after && v == y;
          }
        }
        if (zeros != D) ++(round == 0 ? delayBad : retrigBad), first = first.empty() ? "delai " + std::to_string(d) : first;
        if (!gainOk) ++(round == 0 ? riseBad : retrigBad), first = first.empty() ? "montee " + std::to_string(r) : first;
        if (!after) ++afterBad, first = first.empty() ? "apres la montee" : first;
      }
    }
  const bool ok = cases == 8 && delayBad == 0 && riseBad == 0 && afterBad == 0 && retrigBad == 0;
  TK_CHECK(ok);
  tk::result("MM4-04", ok,
             "%d cas (delais 0 / 10 ms / 0,5 s x montees 0 / 20 ms / 1 s, 48 kHz) : delai faux (sortie 0 pendant delai x fs) %d ; montee hors gain "
             "temps / montee (1e-9) %d ; sortie differente de l'entree ensuite %d ; relance a la note fausse %d%s%s",
             cases, delayBad, riseBad, afterBad, retrigBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

}  // namespace

void runMM4Tests() {
  std::printf("[MM-4 : options des LFO]\n");
  testMM4Identity();
  testMM4OneShot();
  testMM4Smooth();
  testMM4DelayRise();
}

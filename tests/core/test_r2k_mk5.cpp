// SUBDESTRUCKT — tests de la mission moteur M-K5 du lot ARCH-UI-04-R2-K (critères enregistrés avant tout code :
// docs/ARCH-UI-04-R2/K-PERFORMANCE-2/README.md, « Mission moteur M-K5 »).
//  RK-ENG-01  sortie identique au bit près avec et sans captures demandées
//  RK-ENG-02  les captures sont les signaux FM et WT du réseau ; fréquence de la note publiée ; rien sans demande
//  RK-ENG-03  (partie locale) aucune allocation pendant process avec captures demandées ; surcoût mesuré (information)
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "G4Helper.h"
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/WtAssets.h"

using namespace sbd;
using namespace g4;

namespace {

constexpr double kPi = 3.14159265358979323846;

std::vector<float> ringTail(const ScopeRing& r, int n) {
  const std::uint32_t w = r.write.load(std::memory_order_acquire);
  const int count = static_cast<int>(std::min<std::uint32_t>(w, static_cast<std::uint32_t>(std::min(n, ScopeRing::kSize))));
  std::vector<float> v(static_cast<size_t>(count));
  for (int k = 0; k < count; ++k) v[static_cast<size_t>(k)] = r.data[(w - static_cast<std::uint32_t>(count) + static_cast<std::uint32_t>(k)) % ScopeRing::kSize].load(std::memory_order_relaxed);
  return v;
}

// fréquence par passages à zéro montants, interpolés (signal quasi sinusoïdal)
double zeroCrossHz(const std::vector<float>& x, double fs) {
  std::vector<double> z;
  for (size_t i = 1; i < x.size(); ++i)
    if (x[i - 1] < 0.0f && x[i] >= 0.0f) z.push_back(static_cast<double>(i - 1) + x[i - 1] / (x[i - 1] - x[i]));
  if (z.size() < 3) return 0.0;
  return fs * static_cast<double>(z.size() - 1) / (z.back() - z.front());
}

struct Patch {
  std::string name;
  PluginState state;
};

std::vector<Patch> patchesK5() {
  std::vector<Patch> v;
  for (auto& [info, st] : factoryPresets()) v.push_back({"usine : " + info.name, st});
  {  // morph spectral, distorsions sur les trois chaînes, filtres
    PluginState s = defaultState();
    s.bank = "factory:harmonic";
    s.params[ParamId::WtXMorph] = 2.0f;
    s.params[ParamId::WtX] = 0.37f;
    s.params[ParamId::DstWt1Type] = 1.0f;
    s.params[ParamId::DstFm1Type] = 4.0f;
    s.params[ParamId::DstGl1Type] = 2.0f;
    s.params[ParamId::FltWtType] = 1.0f;
    v.push_back({"morph spectral et distorsions", s});
  }
  {  // échanges CROSS au maximum
    PluginState s = defaultState();
    s.params[ParamId::CrossMaster] = 1.0f;
    s.params[ParamId::CrossFwd] = 1.0f;
    s.params[ParamId::CrossRev] = 1.0f;
    v.push_back({"CROSS au maximum", s});
  }
  return v;
}

G4Scenario scenarioK5(const PluginState& st, bool want, std::vector<float>* fmCap = nullptr, std::vector<float>* wtCap = nullptr, float* hz = nullptr,
                      double* engineRate = nullptr) {
  G4Scenario sc;
  sc.state = st;
  sc.samples = 48000 / 2;
  sc.events = {MidiEvent::noteOn(0, 69, 100)};
  sc.beforeBlock = [=](Engine& e, ParamValues&, long long pos) {
    e.telemetry().netScopeWanted.store(want, std::memory_order_relaxed);
    if (pos >= 48000 / 2 - 256) {  // dernier bloc : relevé (ce qui a été écrit jusque-là)
      if (fmCap) *fmCap = ringTail(e.telemetry().fmScope, 4096);
      if (wtCap) *wtCap = ringTail(e.telemetry().wtScope, 4096);
      if (hz) *hz = e.telemetry().noteHz.load();
      if (engineRate) *engineRate = e.setup().engineRate;
    }
  };
  return sc;
}

void testEng01() {
  int patches = 0, differ = 0, allocs = 0;
  std::string first;
  for (const auto& p : patchesK5()) {
    const auto a = renderG4(scenarioK5(p.state, false));
    const auto b = renderG4(scenarioK5(p.state, true));
    ++patches;
    allocs += static_cast<int>(b.allocations);
    const bool same = a.L.size() == b.L.size() && std::equal(a.L.begin(), a.L.end(), b.L.begin(), [](float x, float y) { return std::memcmp(&x, &y, sizeof x) == 0; }) &&
                      std::equal(a.R.begin(), a.R.end(), b.R.begin(), [](float x, float y) { return std::memcmp(&x, &y, sizeof x) == 0; });
    if (!same) {
      ++differ;
      if (first.empty()) first = p.name;
    }
  }
  const bool ok = patches >= 6 && differ == 0;
  TK_CHECK(ok);
  tk::result("RK-ENG-01", ok, "sortie audio avec et sans captures des moteurs demandees : %d patchs (usine, morph spectral et distorsions, CROSS au maximum), differents au bit pres %d%s%s",
             patches, differ, first.empty() ? "" : " ; premier : ", first.c_str());
  const bool ok3 = allocs == 0;
  TK_CHECK(ok3);
  tk::result("RK-ENG-03", ok3, "allocations pendant process avec captures demandees, %d patchs : %d (sanitizer temps reel : G-18rt, en CI)", patches, allocs);
}

void testEng02() {
  // une porteuse sinus seule, sans route : capture FM = sinusoïde à la fréquence de la note (rapport 1)
  PluginState s = defaultState();
  s.routes.clear();
  s.params[ParamId::CrossMaster] = 0.0f;
  s.params[ParamId::Op1Level] = 1.0f;
  s.params[ParamId::Op2Level] = 0.0f;
  s.params[ParamId::Op3Level] = 0.0f;
  s.params[ParamId::Op4Level] = 0.0f;
  s.params[ParamId::Op1Ratio] = 1.0f;
  s.params[ParamId::Op1Wave] = 0.0f;
  std::vector<float> fm, wt, fmOff, wtOff;
  float hz = 0.0f, hzOff = 0.0f;
  double fsE = 0.0;
  renderG4(scenarioK5(s, true, &fm, &wt, &hz, &fsE));
  renderG4(scenarioK5(s, false, &fmOff, &wtOff, &hzOff, nullptr));
  const double note = 440.0;
  const double fFm = zeroCrossHz(fm, fsE);
  double peakFm = 0.0;
  for (float x : fm) peakFm = std::max(peakFm, static_cast<double>(std::fabs(x)));
  // sinusoïde : écart à la meilleure sinusoïde de cette fréquence (moindres carrés sur cos et sin)
  double cc = 0.0, ss = 0.0, cs = 0.0, xc = 0.0, xs = 0.0;
  for (size_t i = 0; i < fm.size(); ++i) {
    const double t = 2.0 * kPi * fFm * static_cast<double>(i) / fsE, c = std::cos(t), sn = std::sin(t);
    cc += c * c, ss += sn * sn, cs += c * sn, xc += fm[i] * c, xs += fm[i] * sn;
  }
  const double det = cc * ss - cs * cs, A = (xc * ss - xs * cs) / det, B = (xs * cc - xc * cs) / det;
  double res = 0.0, en = 0.0;
  for (size_t i = 0; i < fm.size(); ++i) {
    const double t = 2.0 * kPi * fFm * static_cast<double>(i) / fsE;
    const double d = fm[i] - (A * std::cos(t) + B * std::sin(t));
    res += d * d, en += static_cast<double>(fm[i]) * fm[i];
  }
  const double sineErr = en > 0.0 ? std::sqrt(res / en) : 1.0;
  // WT : forme stockée de la banque par défaut, lue comme le moteur la lit (WtBank::read), à la fréquence de la note ;
  // phase de départ cherchée par balayage, gain par moindres carrés ; écart relatif efficace
  const double fWt = zeroCrossHz(wt, fsE);
  double wtErr = 1.0;
  {
    auto bank = resolveBank(s.bank);
    if (!bank) bank = FactoryBanks::get("factory:saw");
    const double inc = note / fsE;
    for (int k = 0; k < 4096; ++k) {
      const double ph0 = static_cast<double>(k) / 4096.0;
      double xy = 0.0, yy = 0.0, xx = 0.0;
      for (size_t i = 0; i < wt.size(); ++i) {
        double ph = ph0 + inc * static_cast<double>(i);
        ph -= std::floor(ph);
        const double y = bank->read(0, ph, inc, false, false);
        xy += wt[i] * y, yy += y * y, xx += static_cast<double>(wt[i]) * wt[i];
      }
      if (yy <= 0.0 || xx <= 0.0) continue;
      const double g = xy / yy;
      const double err = std::sqrt(std::max(0.0, xx - 2.0 * g * xy + g * g * yy) / xx);
      wtErr = std::min(wtErr, err);
    }
  }
  const bool fmOk = fm.size() == 4096 && std::abs(fFm / note - 1.0) < 0.005 && peakFm > 0.1 && sineErr < 0.01;
  const bool wtOk = wt.size() == 4096 && std::abs(fWt / note - 1.0) < 0.005 && wtErr < 0.02;
  const bool hzOk = std::abs(hz / note - 1.0) < 1e-4;
  const bool none = fmOff.empty() && wtOff.empty();
  const bool ok = fmOk && wtOk && hzOk && none;
  TK_CHECK(ok);
  tk::result("RK-ENG-02", ok,
             "porteuse sinus seule (OP1, rapport 1, sans route), note 69 : capture FM %d echantillons a %.0f Hz, frequence %.2f Hz pour %.2f (0,5 %% admis), crete %.3f, ecart a une "
             "sinusoide %.4f (0,01 admis) ; capture WT a %.2f Hz, ecart a la forme stockee lue par le moteur %.4f (0,02 admis) ; frequence publiee %.2f Hz ; sans demande : captures %d et %d echantillons (0 attendus)",
             static_cast<int>(fm.size()), fsE, fFm, note, peakFm, sineErr, fWt, wtErr, static_cast<double>(hz), static_cast<int>(fmOff.size()), static_cast<int>(wtOff.size()));
}

void infoCost() {
  // surcoût du moteur avec captures demandées (information) : médiane de 7 rendus de 1 s, patch d'usine le plus lourd connu
  const auto ps = patchesK5();
  const auto& st = ps.front().state;
  auto timed = [&](bool want) {
    std::vector<double> t;
    for (int r = 0; r < 7; ++r) {
      auto sc = scenarioK5(st, want);
      sc.samples = 48000;
      const auto t0 = std::chrono::steady_clock::now();
      renderG4(sc);
      t.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    std::sort(t.begin(), t.end());
    return t[3];
  };
  const double off = timed(false), on = timed(true);
  tk::info("RK-ENG-03 (information) : rendu de 1 s, mediane de 7 : sans captures %.2f ms, avec captures %.2f ms (rapport %.3f)", off, on, on / off);
}

}  // namespace

void runR2KMk5Tests() {
  std::printf("[ARCH-UI-04-R2-K : mission moteur M-K5]\n");
  testEng01();
  testEng02();
  infoCost();
}

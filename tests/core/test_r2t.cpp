// SUBDESTRUCKT — R2-T (T-1) : FM VOLUME, réglage nouveau du moteur (accord du propriétaire du 2026-12-05, 21 h 53).
// Critères écrits avant le code : docs/ARCH-UI-04-R2/T-PERFORMANCE-3/CAHIER-DES-CHARGES.md §5 et §8 (RT-FMVOL-01).
//  RT-FMVOL-01  registre et état : fm.volume en fin du préfixe sonore (version 6), état de format 6 en aller-retour exact,
//               état de format 5 sans fm.volume chargé à 0 dB, format 5 portant fm.volume refusé
//  RT-FMVOL-02  rendus : 0 dB explicite = défaut au bit près ; FM seul à -6,02 dB : RMS x 0,5 (+-1 %) ;
//               WT seul : FM VOLUME sans effet, au bit près ; la suite du coeur (rendus de référence) passe inchangée
#include <cmath>
#include <cstdio>
#include <sstream>
#include <string>

#include "RenderHelper.h"
#include "TestKit.h"
#include "core/Parameters.h"
#include "core/StateCodec.h"

using namespace sbd;

namespace {

void testFmVolumeRegistry() {
  const auto& s = paramSpec(ParamId::FmVolume);
  const bool reg = kNumSoundParams == 735 && kNumTensorParams == 47 && kNumParams == 788 &&
              [] {
                const char* keys[]{"flt.wt.vowel","flt.wt.shift","flt.fm.vowel","flt.fm.shift","flt.gl.vowel","flt.gl.shift"};
                for(int i=0;i<6;++i) if(std::string(paramSpec(782+i).stableId)!=keys[i]) return false;
                return true;
              }() &&
                   idx(ParamId::FmVolume) == 734 && std::string(s.stableId) == "fm.volume" && s.type == ParamType::Float &&
                   s.minValue == -48.0f && s.maxValue == 6.0f && s.defaultValue == 0.0f && s.version == 6 && s.automatable && !s.randomizable;
  // aller-retour au format courant
  PluginState st = defaultState();
  st.params[ParamId::FmVolume] = -12.5f;
  const std::string text = encodeState(st, "rt", StateScope::Daw);
  PluginState back;
  std::string err;
  const bool round = kStateVersion >= 6 && decodeState(text, back, err) && back.params[ParamId::FmVolume] == -12.5f && back.sourceVersion == 6;
  // état de format 5 (version précédente) : sans la ligne fm.volume, chargé à 0 dB
  std::string v5, v5with;
  {
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
      if (line.rfind("SUBDESTRUCKT_STATE", 0) == 0) line = "SUBDESTRUCKT_STATE 5";
      v5with += line + "\n";
      if (line.rfind("param fm.volume ", 0) == 0) continue;
      v5 += line + "\n";
    }
  }
  PluginState old;
  std::string err5, errW;
  const bool v5ok = decodeState(v5, old, err5) && old.params[ParamId::FmVolume] == 0.0f && old.sourceVersion == 5;
  PluginState bad;
  const bool v5refused = !decodeState(v5with, bad, errW) && errW.find("fm.volume") != std::string::npos;
  const bool ok = reg && round && v5ok && v5refused;
  TK_CHECK(ok);
  tk::result("RT-FMVOL-01", ok,
             "registre : fm.volume en fin du prefixe sonore (indice 734, %d parametres), dB -48 a +6, defaut 0, version 6, automatisable, hors RANDOMIZE %d ; "
             "etat de format %d en aller-retour exact %d ; format 5 sans fm.volume charge a 0 dB %d%s ; format 5 portant fm.volume refuse %d",
             kNumParams, reg ? 1 : 0, back.sourceVersion, round ? 1 : 0, v5ok ? 1 : 0, err5.empty() ? "" : (" (" + err5 + ")").c_str(), v5refused ? 1 : 0);
}

th::Scenario noteScenario(float balance, float fmVolumeDb, bool setVolume) {
  th::Scenario s;
  s.samples = 24000;
  s.params[ParamId::PerfBalance] = balance;
  if (setVolume) s.params[ParamId::FmVolume] = fmVolumeDb;
  s.events.push_back(MidiEvent::noteOn(64, 48, 100));
  return s;
}

double rms(const std::vector<double>& v, size_t from) {
  double a = 0.0;
  for (size_t i = from; i < v.size(); ++i) a += v[i] * v[i];
  return std::sqrt(a / static_cast<double>(std::max<size_t>(1, v.size() - from)));
}

int diffCount(const th::Render& a, const th::Render& b) {
  int d = 0;
  for (size_t i = 0; i < a.L.size() && i < b.L.size(); ++i) d += (a.L[i] != b.L[i] || a.R[i] != b.R[i]) ? 1 : 0;
  return d + (a.L.size() != b.L.size() ? 1 : 0);
}

void testFmVolumeRender() {
  // (a) défaut contre 0 dB explicite : au bit près
  const auto def = th::render(noteScenario(0.0f, 0.0f, false));
  const auto zero = th::render(noteScenario(0.0f, 0.0f, true));
  const int dA = diffCount(def, zero);
  // (b) FM seul (BALANCE +1) : -6,0206 dB divise l'amplitude par deux
  const auto fm0 = th::render(noteScenario(1.0f, 0.0f, true));
  const auto fm6 = th::render(noteScenario(1.0f, -6.0206f, true));
  const double r0 = rms(fm0.tap, 4800), r6 = rms(fm6.tap, 4800);
  const double ratio = r0 > 0.0 ? r6 / r0 : 0.0;
  // (c) WT seul (BALANCE -1) : FM VOLUME sans effet, au bit près
  const auto wt0 = th::render(noteScenario(-1.0f, 0.0f, true));
  const auto wt20 = th::render(noteScenario(-1.0f, -20.0f, true));
  const int dC = diffCount(wt0, wt20);
  const bool ok = dA == 0 && r0 > 1e-4 && std::abs(ratio - 0.5) <= 0.005 && dC == 0 && rms(wt0.tap, 4800) > 1e-4 && def.nonFinite == 0;
  TK_CHECK(ok);
  tk::result("RT-FMVOL-02", ok,
             "(a) defaut contre 0 dB explicite : %d echantillon(s) different(s) (0 attendu) ; (b) FM seul, -6,02 dB : RMS %.6f / %.6f = %.4f (0,5 +- 1 %%) ; "
             "(c) WT seul, 0 dB contre -20 dB : %d echantillon(s) different(s) (0 attendu) ; (d) la suite du coeur passe inchangee (barriere)",
             dA, r6, r0, ratio, dC);
}

}  // namespace

void runR2TTests() {
  testFmVolumeRegistry();
  testFmVolumeRender();
}

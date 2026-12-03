// SUBDESTRUCKT — R2-M, M-7, RM-LFO-01 clause (f) « son inchangé » : harnais de mesure du sous-lot (hors CI).
// Rend 12 configurations où les quatre LFO modulent le son (8 formes, libre et synchronisé au transport en lecture,
// RETRIG, PHASE, courbes Custom), blocs de tailles variées, et imprime une empreinte FNV-1a des sorties L et R par
// configuration. Compilé une fois contre le cœur d'avant la publication et une fois contre celui d'après : les
// empreintes doivent être identiques bit à bit.
#include <cstdio>
#include <cstring>
#include <string>

#include "core/G4Helper.h"

using namespace g4;
using namespace sbd;

namespace {
std::uint64_t fnv(const std::vector<float>& a, const std::vector<float>& b) {
  std::uint64_t h = 1469598103934665603ULL;
  for (const auto* v : {&a, &b})
    for (float x : *v) {
      std::uint32_t bits;
      std::memcpy(&bits, &x, 4);
      for (int i = 0; i < 4; ++i) {
        h ^= (bits >> (8 * i)) & 0xFF;
        h *= 1099511628211ULL;
      }
    }
  return h;
}
ParamId lfoParam(ParamId p1, int j) { return static_cast<ParamId>(idx(p1) + (idx(ParamId::Lfo2Shape) - idx(ParamId::Lfo1Shape)) * j); }
}  // namespace

int main(int argc, char** argv) {
  const std::string mode = argc > 1 ? argv[1] : "";  // "sans-routes", "phase+0.01" : contrôle de sensibilité du harnais
  const ParamId dests[4] = {ParamId::WtX, ParamId::WtY, ParamId::FltGlCutoff, ParamId::WtLevel};
  const float depths[4] = {0.8f, -0.6f, 0.7f, 0.5f};
  const double rates[4] = {0.7, 2.3, 5.1, 11.0};
  const int divs[4] = {5, 6, 9, 12};  // 1/4, 1/8, 1/4T, 1/4D
  int nonFinite = 0;
  double minPeak = 1e9;
  for (int k = 0; k < 12; ++k) {
    G4Scenario sc;
    sc.samples = 72000;  // 1,5 s à 48 kHz
    sc.blockSizes = {256, 200, 77, 512, 128};
    PluginState& st = sc.state;
    st.bank = "factory:harmonic";
    st.params[ParamId::FltGlType] = 1.0f;
    st.params[ParamId::FltGlCutoff] = 900.0f;
    for (int j = 0; j < 4; ++j) {
      st.params[lfoParam(ParamId::Lfo1Shape, j)] = static_cast<float>((k + 3 * j) % 8);
      st.params[lfoParam(ParamId::Lfo1Rate, j)] = static_cast<float>(rates[(k + j) % 4]);
      st.params[lfoParam(ParamId::Lfo1Phase, j)] = static_cast<float>(std::fmod(0.13 * k + 0.25 * j + (mode == "phase+0.01" && j == 0 ? 0.01 : 0.0), 1.0));
      const bool sync = k >= 6 && (j + k) % 2 == 0;
      st.params[lfoParam(ParamId::Lfo1Sync, j)] = sync ? 1.0f : 0.0f;
      st.params[lfoParam(ParamId::Lfo1Div, j)] = static_cast<float>(divs[(k + j) % 4]);
      st.params[lfoParam(ParamId::Lfo1Retrig, j)] = k % 2 == 1 ? 1.0f : 0.0f;
      CurvePoints c;
      c.n = 5;
      const float xs[5] = {0.0f, 0.2f, 0.45f, 0.8f, 1.0f};
      for (int i = 0; i < 5; ++i) c.x[static_cast<size_t>(i)] = xs[i], c.y[static_cast<size_t>(i)] = static_cast<float>(std::sin(1.7 * i + 0.9 * j + 0.3 * k));
      st.lfoCurves[static_cast<size_t>(j)] = c;
      ModRoute r;
      r.source = static_cast<ModSource>(static_cast<int>(ModSource::Lfo1) + j);
      r.dest = dests[j];
      r.depth = depths[j];
      if (mode != "sans-routes") modAdd(st.mod, r);
    }
    if (k >= 6) {
      sc.transport.valid = true;
      sc.transport.playing = true;
      sc.transport.bpm = k % 2 == 0 ? 120.0 : 97.0;
      sc.transport.ppq = 3.25;
    }
    sc.events = {MidiEvent::noteOn(0, 45, 100), MidiEvent::noteOn(21000, 50, 90), MidiEvent::noteOff(40000, 50), MidiEvent::noteOn(47000, 57, 110),
                 MidiEvent::noteOff(66000, 57)};
    const auto r = renderG4(sc);
    nonFinite += static_cast<int>(r.nonFinite);
    minPeak = std::min(minPeak, peak(r.L));
    std::printf("config %2d  %016llx\n", k, static_cast<unsigned long long>(fnv(r.L, r.R)));
  }
  std::printf("non finis %d ; crete minimale %.3f\n", nonFinite, minPeak);
  return 0;
}

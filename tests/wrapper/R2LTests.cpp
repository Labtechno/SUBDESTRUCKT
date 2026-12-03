// SUBDESTRUCKT — INC-22 (docs/ARCH-UI-04-R2/L-INC22-SAUVEGARDE) : le plugin signale à l'hôte que son état a changé.
//
// Critères enregistrés avant la correction (2026-12-02) :
//   L-04 un changement d'un paramètre non automatisable par un geste (type de filtre WT), un nom de macro et une courbe
//        Custom de LFO produisent chacun le signal « état modifié » (setDirty en VST3 : ChangeDetails
//        nonParameterStateChanged) ;
//   L-05 la restauration d'un état par l'hôte (setStateInformation) ne le produit pas.
// L-06 (dans Reason) est jugé à l'essai en main.
#include <juce_audio_processors/juce_audio_processors.h>

#include <memory>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"

using namespace sbd;

namespace {
struct DirtyCounter : juce::AudioProcessorListener {
  int n = 0;
  void audioProcessorParameterChanged(juce::AudioProcessor*, int, float) override {}
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails& d) override {
    if (d.nonParameterStateChanged) ++n;
  }
};
}  // namespace

void testR2LHostDirty() {
  std::fprintf(stderr, "[INC-22 : signal etat modifie vers l'hote]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  DirtyCounter c;
  p->addListener(&c);
  // L-05 d'abord : restauration par l'hôte d'un état enregistré
  juce::MemoryBlock saved;
  p->getStateInformation(saved);
  c.n = 0;
  p->setStateInformation(saved.getData(), static_cast<int>(saved.getSize()));
  const int onRestore = c.n;
  // L-04 : geste sur le type de filtre WT (non automatisable)
  int gesture = 0, macro = 0, curve = 0;
  auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(ParamId::FltWtType)]);
  const bool notAutomatable = hp != nullptr && !hp->isAutomatable();
  if (hp != nullptr) {
    c.n = 0;
    hp->beginChangeGesture();
    hp->setValueNotifyingHost(hp->convertTo0to1(1.0f));
    hp->endChangeGesture();
    gesture = c.n;
  }
  c.n = 0;
  p->setMacroName(0, "INC22");
  macro = c.n;
  c.n = 0;
  auto cv = p->lfoCurves()[0];
  cv.n = 3;
  cv.x[1] = 0.5f, cv.y[1] = 0.25f, cv.x[2] = 1.0f, cv.y[2] = 1.0f;
  p->setLfoCurve(0, cv);
  curve = c.n;
  p->removeListener(&c);
  const bool l04 = notAutomatable && gesture > 0 && macro > 0 && curve > 0, l05 = onRestore == 0;
  TK_CHECK(l04);
  TK_CHECK(l05);
  tk::result("L-04", l04, "signal etat modifie : geste sur flt.wt.type (non automatisable : %d) %d, nom de macro %d, courbe Custom LFO1 %d (chacun > 0)",
             notAutomatable ? 1 : 0, gesture, macro, curve);
  tk::result("L-05", l05, "restauration par l'hote (setStateInformation) : %d signal (0 attendu)", onRestore);
}

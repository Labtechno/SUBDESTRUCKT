// SUBDESTRUCKT — ARCH-UI-04-R2-M (docs/ARCH-UI-04-R2/M-SOUND-DESIGN) : nouveau SOUND DESIGN.
//
// Étape M-1 : ossature (quatre pages ENGINES, CROSS, PROCESS, MODULATION, sans sous-onglets). Ce fichier porte d'abord les
// captures du lot (rendu réel de la vue, branchée par MainEditor::useSoundDesignV2) ; les critères RM-* enregistrés au
// README du lot y seront mesurés aux étapes suivantes.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <memory>
#include <set>
#include <tuple>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/MainEditor.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

void captureR2M(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m != nullptr) {
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    // inventaire préliminaire (le critère RM-CTL-01 sera mesuré en M-5) : paramètres liés par l'ancien SOUND DESIGN,
    // contexte par contexte, puis par le nouveau ; réglages des modules de PROCESS exclus (mêmes fonctions de liste)
    std::set<int> before, after;
    m->setBounds(0, 0, 1440, 900);
    m->showSpace(1);
    for (int t = 0; t < m->numTabs(1); ++t)
      for (int sub = 0; sub < std::max(1, m->numSubContexts(1, t)); ++sub) {
        m->showSubContext(1, t, sub);
        m->refreshLayout();
        for (auto* b : m->visibleControls())
          if (m->currentView()->isParentOf(&b->asComponent())) before.insert(idx(b->boundId()));
      }
    m->useSoundDesignV2();
    for (auto* b : m->context().registry)
      if (m->currentView()->isParentOf(&b->asComponent())) after.insert(idx(b->boundId()));
    juce::StringArray lost, added;
    for (int id : before)
      if (id < idx(ParamId::Count) && after.count(id) == 0) lost.add(paramSpec(static_cast<ParamId>(id)).stableId);
    for (int id : after)
      if (id < idx(ParamId::Count) && before.count(id) == 0) added.add(paramSpec(static_cast<ParamId>(id)).stableId);
    out.getChildFile("r2m-inventaire.txt").replaceWithText("ancien " + juce::String(static_cast<int>(before.size())) + " / nouveau " + juce::String(static_cast<int>(after.size())) +
                                                            "\nabsents du nouveau : " + lost.joinIntoString(" ") + "\najoutes : " + added.joinIntoString(" ") + "\n");
    const auto set = [&](ParamId id, float v) {
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    };
    // état parlant : un filtre et des distorsions choisis dans chaque chaîne, une route FM et deux routes CROSS
    p->setBank("factory:harmonic");
    set(ParamId::FltWtType, 1.0f);
    set(ParamId::DstWt1Type, 7.0f);
    set(ParamId::FltFmType, 2.0f);
    set(ParamId::DstFm1Type, 1.0f);
    set(ParamId::FltGlType, 3.0f);
    set(ParamId::DstGl1Type, 4.0f);
    set(ParamId::CrossMaster, 0.6f);
    set(ParamId::DepthOp2Op1, 0.4f);
    set(ParamId::DepthOp1WtX, 0.3f);
    set(ParamId::Lfo2Shape, 7.0f);
    juce::AudioBuffer<float> buf(2, 256);
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1180, 760}}) {
      host.setBounds(0, 0, sz.x, sz.y);
      m->setBounds(0, 0, sz.x, sz.y);
      m->showSpace(1);
      for (int tab = 0; tab < 4; ++tab) {
        if (sz.x == 1180 && tab != 0) break;  // fenêtre réduite : une page suffit (défilement)
        m->showSubTab(1, tab);
        m->refreshLayout();
        for (int k = 0; k < 60; ++k) {
          buf.clear();
          juce::MidiBuffer midi;
          if (k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
          p->processBlock(buf, midi);
          if (k % 6 == 5) m->refreshNow();
        }
        static const char* names[4] = {"engines", "cross", "process", "modulation"};
        const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
        const auto f = out.getChildFile(juce::String("r2m-") + names[tab] + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png");
        f.deleteFile();
        juce::FileOutputStream os(f);
        if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
      }
    }
  }
  // PROCESS au pire cas de hauteur : F4 Modal (16 réglages, trois rangées) suivi de deux destructions de dix réglages
  if (m != nullptr) {
    const auto set = [&](ParamId id, float v) {
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    };
    for (const auto& [f, d1, d2] : {std::tuple<ParamId, ParamId, ParamId>{ParamId::FltWtType, ParamId::DstWt1Type, ParamId::DstWt2Type},
                                    {ParamId::FltFmType, ParamId::DstFm1Type, ParamId::DstFm2Type},
                                    {ParamId::FltGlType, ParamId::DstGl1Type, ParamId::DstGl2Type}}) {
      set(f, 4.0f);
      set(d1, 3.0f);
      set(d2, 6.0f);
    }
    host.setBounds(0, 0, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    m->showSpace(1);
    m->showSubTab(1, 2);
    m->refreshNow();
    m->refreshLayout();
    const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
    const auto f = out.getChildFile("r2m-process-pire-cas-1440x900.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  }
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

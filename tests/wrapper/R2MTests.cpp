// SUBDESTRUCKT — ARCH-UI-04-R2-M (docs/ARCH-UI-04-R2/M-SOUND-DESIGN) : nouveau SOUND DESIGN.
//
// Étape M-1 : ossature (quatre pages ENGINES, CROSS, PROCESS, MODULATION, sans sous-onglets). Ce fichier porte d'abord les
// captures du lot (rendu réel de la vue, branchée par MainEditor::useSoundDesignV2) ; les critères RM-* enregistrés au
// README du lot y seront mesurés aux étapes suivantes.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>
#include <set>
#include <tuple>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "dsp/ModSources.h"
#include "support/HeadlessPeer.h"
#include "ui/FlowPanel.h"
#include "ui/MainEditor.h"
#include "ui/MicroChoice.h"
#include "ui/Monitors.h"
#include "ui/ModEditors.h"
#include "ui/Views.h"
#include "ui/r2/R2Painters.h"
#include "SoundTabs.h"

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
    // libellés qui ne tiennent pas dans leur commande (sélecteurs compacts : options ; boutons : sérigraphie)
    {
      juce::StringArray bad;
      const auto scan = [&] {
        for (auto* b : m->context().registry) {
          if (!m->currentView()->isParentOf(&b->asComponent()) || b->textFits()) continue;
          juce::String line = juce::String(paramSpec(b->boundId()).stableId) + " [" + b->labelFamily() + "] " + b->labelShown() + " :";
          for (const auto& o : b->optionsShown()) line << " | " << o;
          bad.addIfNotAlreadyThere(line);
        }
      };
      scan();
      static const ParamId kTypes[9] = {ParamId::FltWtType, ParamId::DstWt1Type, ParamId::DstWt2Type, ParamId::FltFmType, ParamId::DstFm1Type,
                                        ParamId::DstFm2Type, ParamId::FltGlType, ParamId::DstGl1Type, ParamId::DstGl2Type};
      for (const auto t : kTypes) {
        for (int k = 1; k < choiceCount(t); ++k) {
          if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(t)])) hp->setValueNotifyingHost(hp->convertTo0to1(static_cast<float>(k)));
          m->refreshNow();
          scan();
        }
        if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(t)])) hp->setValueNotifyingHost(hp->convertTo0to1(0.0f));
        m->refreshNow();
      }
      // largeur des candidats de format pour dB/oct dans la fenêtre de valeur d'un NEXUS Micro
      for (auto* b : m->context().registry)
        if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent()); cc != nullptr && cc->getWidth() == 64) {
          const auto f = sbd::r2::valueFont(sbd::r2::nexusValuePx(sbd::r2::NexusSize::Micro));
          juce::String line = "fenetre de valeur Micro " + juce::String(cc->valueBox().getWidth(), 1) + " px :";
          for (const char* cand : {"-6.00 dB/oct", "\xe2\x88\x92" "6.0 dB/oct", "\xe2\x88\x92" "6.0 dB/o", "\xe2\x88\x92" "6 dB/oct", "+6.0 dB/oct", "\xe2\x88\x92" "6.0dB/oct"})
            line << " [" << juce::String::fromUTF8(cand) << " " << juce::String(sbd::r2::draw::textWidth(f, juce::String::fromUTF8(cand)), 1) << "]";
          bad.add(line);
          break;
        }
      out.getChildFile("r2m-hors-gabarit.txt").replaceWithText(bad.joinIntoString("\n") + "\n");
    }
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
        // fenêtre réduite : la page entière (pile, défilement en hauteur), telle que la vue la dispose
        auto* view = m->currentView();
        const auto img = sz.x == 1180 && view != nullptr ? view->createComponentSnapshot(view->getLocalBounds(), true, 1.0f) : m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
        const auto f = out.getChildFile(juce::String("r2m-") + names[tab] + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + (sz.x == 1180 ? "-page-entiere" : "") + ".png");
        f.deleteFile();
        juce::FileOutputStream os(f);
        if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
      }
    }
  }
  // MODULATION (M-2) : AMP en Exponential, WT synchronisée au tempo (graduations en valeurs de note), AUX1 en boucle,
  // LFO en triangle, carré et aléatoire
  if (m != nullptr) {
    const auto set = [&](ParamId id, float v) {
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    };
    set(ParamId::AmpCurve, 1.0f);
    set(ParamId::AmpAttack, 0.08f);
    set(ParamId::EnvWtSync, 1.0f);
    set(ParamId::EnvWtDecay, 1.0f);
    set(ParamId::EnvWtRelease, 2.0f);
    set(ParamId::EnvAux1Loop, 1.0f);
    set(ParamId::EnvAux1Attack, 0.06f);
    set(ParamId::EnvAux1Sustain, 0.3f);
    set(ParamId::EnvAux1Decay, 0.15f);
    set(ParamId::Lfo1Shape, 1.0f);
    set(ParamId::Lfo3Shape, 4.0f);
    set(ParamId::Lfo4Shape, 6.0f);
    host.setBounds(0, 0, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    m->showSpace(1);
    m->showSubTab(1, sbd::testsupport::soundTab(*m, "MODULATION"));  // adaptation declaree (2026-12-07)
    m->refreshNow();
    m->refreshLayout();
    const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
    const auto f = out.getChildFile("r2m-modulation-etats-1440x900.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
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
    m->showSubTab(1, sbd::testsupport::soundTab(*m, "PROCESS"));  // adaptation declaree (2026-12-07)
    m->refreshNow();
    m->refreshLayout();
    const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
    const auto f = out.getChildFile("r2m-process-pire-cas-1440x900.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  }
  // ENGINES avec les noms de type Z les plus longs (Spectral Mutation, Phase Scatter) et la courbe Logarithmic : pièce de
  // la décision Z-NAMES / DB2-13 et du texte LOG (M-6)
  {
    const auto set = [&](ParamId id, float v) {
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    };
    set(ParamId::WtZAType, 3.0f);
    set(ParamId::WtZBType, 8.0f);
    set(ParamId::WtZACurve, 2.0f);
    set(ParamId::WtZBCurve, 3.0f);
    host.setBounds(0, 0, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    m->showSpace(1);
    m->showSubTab(1, 0);
    for (int i = 0; i < 8; ++i) m->refreshNow();
    m->refreshLayout();
    const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
    const auto f = out.getChildFile("r2m-engines-types-z-1440x900.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  }
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ RM-ENV-01 : éditeur d'enveloppe en vrai temps (M-2)
// Critère enregistré le 2026-12-03 à 9 h 30 (README du lot) : « l'éditeur d'enveloppe montre le temps réel (graduations
// en ms / s exactes à ±1 px) et un point déplacé change le bon paramètre d'une valeur cohérente avec la position ».
// Mesure : (a) chaque graduation est à la position de son temps à ±1 px, et son libellé dit ce temps ; (b) les instants
// dessinés (crête d'attaque, fin de décroissance, fin du relâchement) sont ceux du moteur : classe Envelope du cœur à
// 48 kHz, Linear et Exponential ; (c) chaque point tiré change son paramètre (et lui seul ; sustain en plus pour le point
// de décroissance) et se redessine sous la souris à ±1 px, en un geste hôte ; (d) un segment tiré choisit Linear /
// Exponential.
namespace {

juce::MouseEvent mouseM(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool dragged) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier);
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, 1, dragged);
}

struct GestM : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override { starting ? ++begins : ++ends; }
};

struct RigM {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  RigM() {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorAndMakeActive());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    m->setBounds(0, 0, 1440, 900);
    m->useSoundDesignV2();
    m->showSpace(1);
    m->showSubTab(1, sbd::testsupport::soundTab(*m, "MODULATION"));  // adaptation declaree (2026-12-07)
    m->refreshLayout();
  }
  ~RigM() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  template <typename T>
  std::vector<T*> find() {
    std::vector<T*> v;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* t = dynamic_cast<T*>(&c)) v.push_back(t);
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    if (m != nullptr) walk(*m);
    return v;
  }
  void set(ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  }
  float get(ParamId id) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)]);
    return hp != nullptr ? hp->convertFrom0to1(hp->getValue()) : 0.0f;
  }
};

// instants du moteur à 48 kHz : crête de l'attaque, fin de décroissance (-60 dB du parcours en Exponential), fin du
// relâchement (-60 dB du niveau de départ en Exponential), note relâchée à noteOff secondes
struct EngineTimes {
  double peak = -1.0, decayEnd = -1.0, releaseEnd = -1.0;
};
EngineTimes engineTimes(const TimeEnvelopeEditor::Shape& s, double noteOff) {
  sbd::Envelope env;
  const double fs = 48000.0;
  env.setSampleRate(fs);
  env.setParameters(s.delay, s.attack, s.hold, s.decay, s.sustain, s.release, s.exp, false);
  env.reset();
  env.noteOn();
  EngineTimes t;
  const long long off = std::llround(noteOff * fs);
  double startRel = -1.0;
  for (long long i = 1; i < static_cast<long long>(fs * 60.0); ++i) {
    if (i - 1 == off) env.noteOff();
    const double v = env.next(), now = static_cast<double>(i) / fs;
    if (t.peak < 0.0 && v >= 1.0 - 1e-12) t.peak = now;
    if (t.peak >= 0.0 && t.decayEnd < 0.0 && i - 1 < off) {
      const double rest = (v - s.sustain) / std::max(1e-12, 1.0 - s.sustain);  // part du parcours qui reste
      if (s.exp ? rest <= 1e-3 : v <= s.sustain + 1e-12) t.decayEnd = now;
    }
    if (i - 1 >= off) {
      if (startRel < 0.0) startRel = std::max(1e-12, v);
      if (t.releaseEnd < 0.0 && (s.exp ? v <= startRel * 1e-3 : v <= 1e-12)) t.releaseEnd = now;
    }
    if (t.releaseEnd >= 0.0) break;
  }
  return t;
}

}  // namespace

void testR2MEnvelope() {
  std::fprintf(stderr, "[R2-M : editeur d'enveloppe en vrai temps (RM-ENV-01)]\n");
  RigM r;
  auto eds = r.find<TimeEnvelopeEditor>();
  TK_CHECK(eds.size() == 5);
  if (eds.size() != 5) {
    tk::result("RM-ENV-01", false, "editeurs d'enveloppe trouves %d (5 attendus)", static_cast<int>(eds.size()));
    return;
  }
  // (a) graduations : quatre fenêtres (cadrage automatique, deux zooms, synchronisée), cinq enveloppes
  int ticksChecked = 0, ticksBad = 0;
  double worstTickPx = 0.0;
  for (auto* e : eds) {
    r.m->showSubContext(1,4,e->envelope());r.m->refreshLayout();
    const auto sync = e->envelope() == 0 ? ParamId::AmpSync : static_cast<ParamId>(idx(ParamId::EnvWtSync) + 2 * (e->envelope() - 1));
    for (int mode = 0; mode < 4; ++mode) {
      r.set(sync, mode == 3 ? 1.0f : 0.0f);
      if (mode == 0) e->resetWindow();
      if (mode == 1) e->setWindow(0.37);
      if (mode == 2) e->setWindow(2.9);
      if (mode == 3) e->setWindow(6.0);  // six noires
      const auto tk = e->ticks();
      if (tk.size() < 2 || tk.size() > 9) ++ticksBad;
      for (const auto& t : tk) {
        ++ticksChecked;
        const double said = TimeEnvelopeEditor::parseTimeLabel(t.label);
        const double px = std::abs(static_cast<double>(e->timeToX(said) - t.x));
        worstTickPx = std::max(worstTickPx, px);
        if (px > 1.0 || std::abs(said - t.t) > 1e-6 * std::max(1.0, t.t)) {
          ++ticksBad;
          tk::info("RM-ENV-01 : graduation %s a x=%.1f (temps %.6f)", t.label.toRawUTF8(), static_cast<double>(t.x), t.t);
        }
      }
    }
    r.set(sync, 0.0f);
    e->resetWindow();
  }
  // (b) instants dessinés = instants du moteur (48 kHz), Linear et Exponential, enveloppe AMP
  r.m->showSubContext(1,4,0);r.m->refreshLayout();
  auto* amp = eds[0];
  double worstTimeErr = 0.0;
  int timeBad = 0;
  for (int curve = 0; curve < 2; ++curve) {
    r.set(ParamId::AmpCurve, static_cast<float>(curve));
    r.set(ParamId::AmpDelay, 0.05f);
    r.set(ParamId::AmpAttack, 0.12f);
    r.set(ParamId::AmpHold, 0.03f);
    r.set(ParamId::AmpDecay, 0.4f);
    r.set(ParamId::AmpSustain, 0.6f);
    r.set(ParamId::AmpRelease, 0.5f);
    amp->resetWindow();
    const auto s = amp->shape();
    const auto et = engineTimes(s, s.t[4]);
    const double tol = 2.0 / 48000.0 + 1e-6;
    const double e1 = std::abs(et.peak - s.t[1]), e3 = std::abs(et.decayEnd - s.t[3]), e5 = std::abs(et.releaseEnd - s.t[5]);
    // Exponential : le seuil de -60 dB du moteur tombe entre deux échantillons ; écart admis 0,5 % du segment
    const double tol1 = curve == 1 ? 0.005 * s.attack + tol : tol, tol3 = curve == 1 ? 0.005 * s.decay + tol : tol, tol5 = curve == 1 ? 0.005 * s.release + tol : tol;
    worstTimeErr = std::max({worstTimeErr, e1, e3, e5});
    if (e1 > tol1 || e3 > tol3 || e5 > tol5) {
      ++timeBad;
      tk::info("RM-ENV-01 : instants %s editeur %.5f %.5f %.5f / moteur %.5f %.5f %.5f", curve ? "EXP" : "LIN", s.t[1], s.t[3], s.t[5], et.peak, et.decayEnd, et.releaseEnd);
    }
  }
  r.set(ParamId::AmpCurve, 0.0f);
  // (c) points tirés : chaque point, Linear puis Exponential, sur les cinq enveloppes ; fenêtre fixe (zoom manuel)
  int drags = 0, dragBad = 0, wrongParam = 0, gestureBad = 0;
  double worstHandlePx = 0.0;
  for (auto* e : eds) {
    r.m->showSubContext(1,4,e->envelope());r.m->refreshLayout();
    const auto ids = EnvelopeEditor::paramsOf(e->envelope());
    const auto curveId = e->envelope() == 0 ? ParamId::AmpCurve : static_cast<ParamId>(idx(ParamId::EnvWtCurve) + 8 * (e->envelope() - 1));
    for (int curve = 0; curve < 2; ++curve) {
      r.set(curveId, static_cast<float>(curve));
      const float start[6] = {0.04f, 0.1f, 0.05f, 0.3f, 0.5f, 0.4f};
      for (size_t i = 0; i < 6; ++i) r.set(ids[i], start[i]);
      e->setWindow(1.6);
      for (int h : {0, 1, 2, 3, 5}) {
        for (size_t i = 0; i < 6; ++i) r.set(ids[i], start[i]);
        std::array<float, 6> before{};
        for (size_t i = 0; i < 6; ++i) before[i] = r.get(ids[i]);
        GestM g;
        for (const auto id : ids) r.p->getParameters()[idx(id)]->addListener(&g);
        const auto from = e->handlePosition(h);
        const auto to = from + juce::Point<float>(23.0f, h == 3 ? -11.0f : 0.0f);
        e->mouseDown(mouseM(*e, from, from, false));
        e->mouseDrag(mouseM(*e, from + juce::Point<float>(9.0f, 0.0f), from, true));
        e->mouseDrag(mouseM(*e, to, from, true));
        e->mouseUp(mouseM(*e, to, from, true));
        for (const auto id : ids) r.p->getParameters()[idx(id)]->removeListener(&g);
        ++drags;
        const auto at = e->handlePosition(h);
        const double px = static_cast<double>(at.getDistanceFrom(to));
        worstHandlePx = std::max(worstHandlePx, px);
        if (px > 1.0) {
          ++dragBad;
          tk::info("RM-ENV-01 : env %d %s point %d sous la souris a %.2f px", e->envelope(), curve ? "EXP" : "LIN", h, px);
        }
        for (size_t i = 0; i < 6; ++i) {
          const bool target = static_cast<int>(i) == h || (h == 3 && i == 4);
          const bool changed = std::abs(r.get(ids[i]) - before[i]) > 1e-6f;
          if (changed != target) {
            ++wrongParam;
            tk::info("RM-ENV-01 : env %d point %d : parametre %d %s", e->envelope(), h, static_cast<int>(i), changed ? "change a tort" : "inchange");
          }
        }
        const int expected = h == 3 ? 2 : 1;
        if (g.begins != expected || g.ends != expected) ++gestureBad;
      }
      e->resetWindow();
    }
    r.set(curveId, 0.0f);
  }
  // (d) segments tirés : attaque vers le haut = Exponential, décroissance vers le haut = Linear (enveloppe WT)
  int curveBad = 0;
  {
    r.m->showSubContext(1,4,1);r.m->refreshLayout();
    auto* e = eds[1];
    const auto ids = EnvelopeEditor::paramsOf(1);
    const float start[6] = {0.0f, 0.2f, 0.0f, 0.3f, 0.4f, 0.3f};
    for (size_t i = 0; i < 6; ++i) r.set(ids[i], start[i]);
    r.set(ParamId::EnvWtCurve, 0.0f);
    e->setWindow(1.6);
    const auto s = e->shape();
    const juce::Point<float> atk(e->timeToX(0.5 * (s.t[0] + s.t[1])), e->levelToY(0.4));
    e->mouseDown(mouseM(*e, atk, atk, false));
    e->mouseDrag(mouseM(*e, atk + juce::Point<float>(0.0f, -16.0f), atk, true));
    e->mouseUp(mouseM(*e, atk + juce::Point<float>(0.0f, -16.0f), atk, true));
    curveBad += r.get(ParamId::EnvWtCurve) < 0.5f ? 1 : 0;
    const auto s2 = e->shape();
    const juce::Point<float> dec(e->timeToX(s2.t[2] + 0.5 * (s2.t[3] - s2.t[2])), e->levelToY(0.7));
    e->mouseDown(mouseM(*e, dec, dec, false));
    e->mouseDrag(mouseM(*e, dec + juce::Point<float>(0.0f, -16.0f), dec, true));
    e->mouseUp(mouseM(*e, dec + juce::Point<float>(0.0f, -16.0f), dec, true));
    curveBad += r.get(ParamId::EnvWtCurve) > 0.5f ? 1 : 0;
    e->resetWindow();
  }
  const bool ok = ticksChecked > 0 && ticksBad == 0 && timeBad == 0 && drags == 50 && dragBad == 0 && wrongParam == 0 && gestureBad == 0 && curveBad == 0;
  TK_CHECK(ok);
  tk::result("RM-ENV-01", ok,
             "graduations %d controlees, hors tolerance %d (pire %.2f px <= 1) ; instants du moteur (48 kHz, LIN et EXP) hors tolerance %d "
             "(pire %.2e s) ; points tires %d / 50, sous la souris a plus de 1 px %d (pire %.2f px), mauvais parametre %d, gestes hote "
             "desequilibres %d ; courbe a la souris (attaque vers le haut = EXP, decroissance vers le haut = LIN) erreurs %d",
             ticksChecked, ticksBad, worstTickPx, timeBad, worstTimeErr, drags, dragBad, worstHandlePx, wrongParam, gestureBad, curveBad);
}

// ================================================================ RM-LFO-01 : aperçu des LFO (M-2, M-7)
// Critère enregistré le 2026-12-03 à 9 h 30 ; mesure enregistrée à 13 h 46 (README de R2-M, étape M-7), avant la
// publication de la phase par le moteur (verrou de source/ levé pour cela seul, décision du propriétaire, 13 h 19).
// (a) formes de l'aperçu = formules du moteur ; (b) éditeur Custom visible si et seulement si Custom ; (c) conversion par
// un glisser ; (d) phase publiée = phase de lecture du dernier échantillon du bloc : (d1) cohérence avec la valeur publiée,
// (d2) avance en libre, (d3) verrouillage sur le transport ; (e) repère de la vue en service à la phase publiée (±1 px),
// absent avant le premier bloc, gardé après 1 s sans bloc (état du moteur, règle B2-06).
namespace {
struct HeadM : juce::AudioPlayHead {
  bool playing = false;
  double bpm = 120.0, ppq = 0.0;
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo i;
    i.setIsPlaying(playing);
    i.setBpm(bpm);
    i.setPpqPosition(ppq);
    i.setTimeInSeconds(ppq * 60.0 / bpm);
    return i;
  }
};
double frac1(double x) { return x - std::floor(x); }
double cycDist(double a, double b) {  // écart sur le cercle des phases
  const double d = frac1(a - b);
  return std::min(d, 1.0 - d);
}
}  // namespace

void testR2MLfo() {
  std::fprintf(stderr, "[R2-M : apercu des LFO (RM-LFO-01)]\n");
  RigM r;
  auto screens = r.find<LfoScreen>();
  const auto selectLfo=[&](int k){
    r.m->showSubContext(1,4,5+k);r.m->refreshLayout();r.m->refreshNow();
    TK_CHECK(screens[size_t(k)]->isShowing());
  };
  TK_CHECK(screens.size() == 4);
  if (screens.size() != 4) return;
  // formes de l'aperçu = formules du moteur (formes déterministes 0 à 4)
  double worst = 0.0;
  for (int shape = 0; shape <= 4; ++shape)
    for (int k = 0; k < 1000; ++k) {
      const double ph = k / 1000.0;
      sbd::Lfo lfo;
      lfo.setPhase(ph);
      worst = std::max(worst, std::abs(lfo.next(shape, 0.0, 0.0, nullptr) - LfoScreen::shapeValue(shape, ph)));
    }
  // éditeur Custom visible exactement quand la forme est Custom, pour chaque LFO
  int visBad = 0;
  for (int k = 0; k < 4; ++k)
    for (int shape : {0, 7, 2, 7}) {
      r.set(static_cast<ParamId>(idx(ParamId::Lfo1Shape) + 6 * k), static_cast<float>(shape));
      r.m->refreshNow();
      selectLfo(k); auto* s = screens[static_cast<size_t>(k)];
      if (s->custom() != (shape == 7) || s->editor().isVisible() != (shape == 7)) ++visBad;
    }
  // conversion : LFO1 en sinus, la crête tirée de 20 px vers le bas devient un point Custom sous la souris
  int convBad = 0;
  double convPx = 0.0;
  {
    r.set(ParamId::Lfo1Shape, 0.0f);
    r.m->refreshNow();
    selectLfo(0); auto* s = screens[0];
    const auto a = s->editor().plotArea();
    const juce::Point<float> peak(a.getX() + 0.25f * a.getWidth(), a.getY());
    const auto to = peak + juce::Point<float>(2.0f, 20.0f);
    s->mouseDown(mouseM(*s, peak, peak, false));
    s->mouseDrag(mouseM(*s, peak + juce::Point<float>(0.0f, 6.0f), peak, true));
    s->mouseDrag(mouseM(*s, to, peak, true));
    s->mouseUp(mouseM(*s, to, peak, true));
    const auto c = r.p->lfoCurves()[0];
    convBad += s->custom() ? 0 : 1;
    convBad += c.n == 8 ? 0 : 1;
    float best = 1e9f;
    for (int i = 0; i < c.n; ++i) {
      const juce::Point<float> q(a.getX() + c.x[static_cast<size_t>(i)] * a.getWidth(), a.getBottom() - (c.y[static_cast<size_t>(i)] + 1.0f) * 0.5f * a.getHeight());
      best = std::min(best, q.getDistanceFrom(to));
    }
    convPx = best;
    convBad += best <= 1.0f ? 0 : 1;
  }
  // repère de phase : placé à la phase fournie, absent sans phase (puis source de la vue en service rétablie)
  int markBad = 0;
  {
    selectLfo(1); auto* s = screens[1];
    const auto keep = s->phaseSource;
    const auto a = s->editor().plotArea();
    s->phaseSource = [] { return 0.3; };
    s->tick();
    markBad += std::abs(s->phaseMarkerX() - (a.getX() + 0.3f * a.getWidth())) <= 1.0f ? 0 : 1;
    s->phaseSource = [] { return -1.0; };
    s->tick();
    markBad += s->phaseMarkerX() < 0.0f ? 0 : 1;
    s->phaseSource = keep;
    s->tick();
  }

  // (d) et (e) : phase publiée par le moteur, repère de la vue en service
  auto& tel = r.p->telemetry();
  HeadM head;
  r.p->setPlayHead(&head);
  juce::AudioBuffer<float> buf(2, 256);
  juce::MidiBuffer midi;
  int wiredBad = 0, beforeBad = 0;  // repère branché sur chaque écran ; aucun repère avant le premier bloc
  for (auto* s : screens) {
    wiredBad += s->phaseSource ? 0 : 1;
    beforeBad += s->phaseMarkerX() < 0.0f ? 0 : 1;
  }
  r.m->refreshNow();
  for (auto* s : screens) beforeBad += s->phaseMarkerX() < 0.0f ? 0 : 1;
  const auto block = [&] {
    buf.clear();
    r.p->processBlock(buf, midi);
    if (head.playing) head.ppq += 256.0 * head.bpm / 60.0 / 48000.0;
  };
  const auto L = [](ParamId p1, int j) { return static_cast<ParamId>(idx(p1) + (idx(ParamId::Lfo2Shape) - idx(ParamId::Lfo1Shape)) * j); };
  // courbes Custom du moteur : cinq points, différentes pour chaque LFO
  for (int j = 0; j < 4; ++j) {
    CurvePoints cp;
    cp.n = 5;
    const float xs[5] = {0.0f, 0.2f, 0.45f, 0.8f, 1.0f};
    for (int i = 0; i < 5; ++i) cp.x[static_cast<size_t>(i)] = xs[i], cp.y[static_cast<size_t>(i)] = static_cast<float>(std::sin(1.3 * i + 0.7 * j));
    r.p->setLfoCurve(j, cp);
  }
  const double kDivBeatsM[4] = {1.0, 0.5, 2.0 / 3.0, 1.5};  // divisions 1/4, 1/8, 1/4T, 1/4D (table kDivBeats du moteur)
  const int kDivIndex[4] = {5, 6, 9, 12};
  const float rates[4] = {0.37f, 1.3f, 4.5f, 13.0f}, phases[4] = {0.0f, 0.25f, 0.5f, 0.9f};
  int d1n = 0, d1Bad = 0, d2n = 0, d2Bad = 0, d3n = 0, d3Bad = 0, en = 0, eBad = 0;
  double d1Worst = 0.0, d2Worst = 0.0, d3Worst = 0.0, eWorst = 0.0;
  const auto curveOf = [&](int j) {
    sbd::LfoCurve lc;
    const auto c = r.p->lfoCurves()[static_cast<size_t>(j)];
    lc.n = c.n;
    for (int i = 0; i < c.n; ++i) lc.x[static_cast<size_t>(i)] = c.x[static_cast<size_t>(i)], lc.y[static_cast<size_t>(i)] = c.y[static_cast<size_t>(i)];
    return lc;
  };
  const auto measure = [&](int shape, bool sync) {
    double prev[4] = {-1.0, -1.0, -1.0, -1.0};
    sbd::LfoCurve curves[4];
    for (int j = 0; j < 4; ++j) curves[j] = curveOf(j);
    for (int b = 0; b < 20; ++b) {
      const double ppq0 = head.ppq;
      block();
      r.m->refreshNow();
      const int ne = 256 * tel.oversampling.load();
      const double fsE = tel.engineRate.load();
      const auto pv = r.p->parameters().values();
      for (int j = 0; j < 4; ++j) {
        const double p = tel.lfoPhase[static_cast<size_t>(j)].load();
        const double v = tel.sources[static_cast<size_t>(static_cast<int>(ModSource::Lfo1) + j)].load();
        // (d1) la forme du moteur à la phase publiée redonne la valeur publiée
        sbd::Lfo probe;
        probe.setPhase(p);
        const double y = probe.next(shape, 0.0, 0.0, &curves[j]);
        const double e1 = std::abs(y - v);
        d1Worst = std::max(d1Worst, e1);
        ++d1n;
        d1Bad += (p >= 0.0 && p < 1.0 && e1 <= 1e-6) ? 0 : 1;
        const double ph = pv.v[static_cast<size_t>(idx(L(ParamId::Lfo1Phase, j)))];
        if (!sync) {  // (d2) avance de n x f / Fs moteur d'un bloc au suivant
          if (prev[j] >= 0.0) {
            const double f = pv.v[static_cast<size_t>(idx(L(ParamId::Lfo1Rate, j)))];
            const double e2 = cycDist(p - prev[j], frac1(ne * f / fsE));
            d2Worst = std::max(d2Worst, e2);
            ++d2n;
            d2Bad += e2 <= 1e-9 ? 0 : 1;
          }
        } else {  // (d3) phase = position du transport au dernier échantillon moteur / division + PHASE
          const double ppqLast = ppq0 + (ne - 1) * head.bpm / 60.0 / fsE;
          const double e3 = cycDist(p, ppqLast / kDivBeatsM[j] + ph);
          d3Worst = std::max(d3Worst, e3);
          ++d3n;
          d3Bad += e3 <= 1e-9 ? 0 : 1;
        }
        prev[j] = p;
        // (e) repère de la vue en service à la phase publiée
        selectLfo(j); auto* s = screens[static_cast<size_t>(j)];
        const auto a = s->editor().plotArea();
        const double want = a.getX() + p * a.getWidth();
        const double ee = s->phaseMarkerX() < 0.0f ? 1e9 : std::abs(s->phaseMarkerX() - want);
        eWorst = std::max(eWorst, ee);
        ++en;
        eBad += ee <= 1.0 ? 0 : 1;
      }
    }
  };
  for (bool sync : {false, true})
    for (double bpm : sync ? std::vector<double>{120.0, 97.0} : std::vector<double>{120.0})
      for (int shape : {0, 1, 2, 3, 4, 7}) {
        head.playing = sync;
        head.bpm = bpm;
        for (int j = 0; j < 4; ++j) {
          r.set(L(ParamId::Lfo1Shape, j), static_cast<float>(shape));
          r.set(L(ParamId::Lfo1Rate, j), rates[j]);
          r.set(L(ParamId::Lfo1Phase, j), phases[j]);
          r.set(L(ParamId::Lfo1Sync, j), sync ? 1.0f : 0.0f);
          r.set(L(ParamId::Lfo1Div, j), static_cast<float>(kDivIndex[j]));
          r.set(L(ParamId::Lfo1Retrig, j), 0.0f);
        }
        for (int b = 0; b < 40; ++b) block();  // rampes des réglages terminées (20 ms), courbes reçues
        measure(shape, sync);
      }
  // (e) après 1 s sans bloc : le repère reste à la dernière phase publiée (état du moteur)
  int keepBad = 0;
  for (int k = 0; k < 31; ++k) r.m->refreshNow();
  for (int j = 0; j < 4; ++j) {
    selectLfo(j); auto* s = screens[static_cast<size_t>(j)];
    const auto a = s->editor().plotArea();
    const double want = a.getX() + tel.lfoPhase[static_cast<size_t>(j)].load() * a.getWidth();
    keepBad += (s->phaseMarkerX() >= 0.0f && std::abs(s->phaseMarkerX() - want) <= 1.0) ? 0 : 1;
  }
  // capture pour le propriétaire (M-7) : quatre formes en libre, repères à la phase publiée
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    head.playing = false;
    const int shapes[4] = {0, 1, 4, 7};
    for (int j = 0; j < 4; ++j) {
      r.set(L(ParamId::Lfo1Shape, j), static_cast<float>(shapes[j]));
      r.set(L(ParamId::Lfo1Sync, j), 0.0f);
    }
    for (int b = 0; b < 61; ++b) block();
    r.m->refreshNow();
    const auto img = r.m->createComponentSnapshot(r.m->getLocalBounds(), true, 1.0f);
    const auto f = juce::File(juce::String::fromUTF8(dir)).getChildFile("m7-lfo-reperes-1440x900.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  }
  r.p->setPlayHead(nullptr);

  const bool ok = worst <= 1e-9 && visBad == 0 && convBad == 0 && markBad == 0 && wiredBad == 0 && beforeBad == 0 && d1n == 1440 && d1Bad == 0 &&
                  d2n == 456 && d2Bad == 0 && d3n == 960 && d3Bad == 0 && en == 1440 && eBad == 0 && keepBad == 0;
  TK_CHECK(ok);
  tk::result("RM-LFO-01", ok,
             "(a) formes 0 a 4 = moteur, ecart max %.1e ; (b) editeur Custom visible si et seulement si Custom, erreurs %d / 16 ; (c) sinus tire -> Custom "
             "a 8 points, point sous la souris a %.2f px, erreurs %d ; repere a une phase fournie, erreurs %d ; (d1) forme a la phase publiee = valeur "
             "publiee : %d mesures, hors tolerance %d (pire %.1e <= 1e-6) ; (d2) avance libre n x f / Fs : %d, hors tolerance %d (pire %.1e <= 1e-9) ; "
             "(d3) transport en lecture (120 et 97 BPM, 1/4, 1/8, 1/4T, 1/4D) : %d, hors tolerance %d (pire %.1e <= 1e-9) ; (e) repere de la vue en "
             "service a la phase publiee : %d, hors tolerance %d (pire %.2f px <= 1), branche %d / 4, absent avant le premier bloc (erreurs %d), garde "
             "apres 1 s sans bloc (erreurs %d)",
             worst, visBad, static_cast<double>(convPx), convBad, markBad, d1n, d1Bad, d1Worst, d2n, d2Bad, d2Worst, d3n, d3Bad, d3Worst, en, eBad,
             eWorst, 4 - wiredBad, beforeBad, keepBad);
}

// ================================================================ RM-FLOW-01 : SIGNAL FLOW cliquable (M-3)
// Critère enregistré le 2026-12-03 à 9 h 30 : « un clic sur FLT, DST1 ou DST2 du SIGNAL FLOW ouvre la liste du type du
// module visé et le choix agit comme le sélecteur ». Mesure : neuf étages (trois chaînes), en placement Pre puis Post du
// filtre global ; chaque clic ouvre une liste, celle du sélecteur du module visé et d'aucun autre ; le choix (rappel de
// la liste) change le type du module en un geste hôte complet, comme le sélecteur ; les réglages affichés suivent.
void testR2MFlow() {
  std::fprintf(stderr, "[R2-M : SIGNAL FLOW cliquable (RM-FLOW-01)]\n");
  RigM r;
  if (r.m == nullptr) return;
  r.m->showSubContext(1,3,9);  // PROCESS follows the separate WAVETABLE, FM and CROSS pages.
  r.m->refreshNow();
  r.m->refreshLayout();
  auto flows = r.find<FlowPanel>();

  FlowPanel* flow = nullptr;
  for (auto* f : flows)
    if (f->isShowing()) flow = f;
  TK_CHECK(flow != nullptr);
  if (flow == nullptr) return;
  // sélecteurs de type des neuf modules : paramètre du type -> sélecteur
  static const ParamId kTypes[9] = {ParamId::FltWtType, ParamId::DstWt1Type, ParamId::DstWt2Type, ParamId::FltFmType, ParamId::DstFm1Type,
                                    ParamId::DstFm2Type, ParamId::FltGlType, ParamId::DstGl1Type, ParamId::DstGl2Type};
  std::array<SynapticTrack*, 9> sel{};
  for (int k=0;k<9;++k) {
    r.m->showSubContext(1,3,k);
    for(auto* t:r.find<SynapticTrack>())
      if(t->boundId()==kTypes[k] && t->isShowing())sel[k]=t;
  }
  r.m->showSubContext(1,3,9);
  int missing = 0;
  for (auto* t : sel) missing += t == nullptr ? 1 : 0;
  int clicks = 0, openBad = 0, chooseBad = 0, gestureBad = 0, shownBad = 0;
  for (int post = 0; post < 2 && missing == 0; ++post) {
    r.set(ParamId::FltGlPos, static_cast<float>(post));  // filtre global avant / après les destructions : places échangées
    r.m->refreshNow();
    flow->tick();
    for (int st = 0; st < 9; ++st) {
      const auto box = flow->stageBox(st);
      if (box.isEmpty()) {
        ++openBad;
        tk::info("RM-FLOW-01 : etage %d absent du dessin", st);
        continue;
      }
      std::array<int, 9> before{};
      for (size_t k = 0; k < 9; ++k) before[k] = sel[k]->listsOpened();
      const auto c = box.getCentre();
      flow->mouseDown(mouseM(*flow, c, c, false));
      ++clicks;
      const bool menu = juce::PopupMenu::dismissAllActiveMenus();
      for (size_t k = 0; k < 9; ++k) {
        const int opened = sel[k]->listsOpened() - before[k];
        if (opened != (static_cast<int>(k) == st ? 1 : 0)) ++openBad;
      }
      if (!menu) ++openBad;
      // choix dans la liste : type 2 (résultat de menu 3), puis retour au type d'origine
      const int orig = juce::roundToInt(r.get(kTypes[st]));
      GestM g;
      r.p->getParameters()[idx(kTypes[st])]->addListener(&g);
      sel[static_cast<size_t>(st)]->chooseFromList(3);
      r.p->getParameters()[idx(kTypes[st])]->removeListener(&g);
      if (juce::roundToInt(r.get(kTypes[st])) != 2) ++chooseBad;
      if (g.begins != 1 || g.ends != 1) ++gestureBad;
      r.m->refreshNow();
      r.m->showSubContext(1,3,st);
      // réglages affichés : ceux du type choisi (même liste que le SOUND DESIGN en service)
      const bool filter = st % 3 == 0;
      const auto ids = filter ? filterParamsFor(kTypes[st], 2) : destructionParamsFor(kTypes[st], 2);
      std::set<int> shown;
      for (auto* b : r.m->context().registry)
        if (b->asComponent().isShowing()) shown.insert(idx(b->boundId()));
      for (const auto id : ids)
        if (shown.count(idx(id)) == 0) ++shownBad;
      sel[static_cast<size_t>(st)]->chooseFromList(orig + 1);
      r.m->showSubContext(1,3,9);
      r.m->refreshNow();
    }
  }
  r.set(ParamId::FltGlPos, 0.0f);
  const bool ok = missing == 0 && clicks == 18 && openBad == 0 && chooseBad == 0 && gestureBad == 0 && shownBad == 0;
  TK_CHECK(ok);
  tk::result("RM-FLOW-01", ok,
             "clics sur les etages %d / 18 (9 etages, filtre global Pre puis Post), selecteurs introuvables %d, liste ouverte ailleurs ou absente %d ; "
             "choix dans la liste -> type du module %d erreurs, gestes hote desequilibres %d ; reglages du type choisi non affiches %d",
             clicks, missing, openBad, chooseBad, gestureBad, shownBad);
}

// ================================================================ M-5 : disposition, commandes, onglets, coût (RM-LAY, RM-CTL, RM-TAB, RM-COST)
// Critères enregistrés le 2026-12-03 à 9 h 30 (README du lot), mesurés sur la nouvelle vue (pas encore en service).
namespace {

struct Stat2 {
  double median = 0.0, p95 = 0.0;
};
Stat2 timeM(int reps, const std::function<void()>& f) {
  std::vector<double> v;
  for (int k = 0; k < 6; ++k) f();
  for (int k = 0; k < reps; ++k) {
    const double t0 = juce::Time::getMillisecondCounterHiRes();
    f();
    v.push_back(juce::Time::getMillisecondCounterHiRes() - t0);
  }
  std::sort(v.begin(), v.end());
  return {v[v.size() / 2], v[static_cast<size_t>(static_cast<double>(v.size()) * 0.95)]};
}

juce::Component* visiblePage(MainEditor& m) {
  auto* view = m.currentView();
  if (view == nullptr) return nullptr;
  for (auto* c : view->getChildren())
    if (c->isVisible() && dynamic_cast<TabStrip*>(c) == nullptr) return c;
  return nullptr;
}

// commandes : composants qu'on manipule (paramètres liés, boutons, listes, éditeurs, écrans cliquables)
bool interactive(juce::Component& c) {
  return dynamic_cast<BoundControl*>(&c) != nullptr || dynamic_cast<juce::Button*>(&c) != nullptr || dynamic_cast<juce::ComboBox*>(&c) != nullptr ||
         dynamic_cast<TimeEnvelopeEditor*>(&c) != nullptr || dynamic_cast<LfoScreen*>(&c) != nullptr || dynamic_cast<FlowPanel*>(&c) != nullptr ||
         dynamic_cast<NetworkView*>(&c) != nullptr;
}

struct LayCount {
  int controls = 0, overlaps = 0, cut = 0, platesOut = 0;
  std::string first;
};
LayCount layoutOf(juce::Component& page, juce::Component& clipTo) {
  LayCount r;
  std::vector<juce::Component*> ctl;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    for (auto* ch : c.getChildren()) {
      if (!ch->isVisible()) continue;
      if (interactive(*ch)) ctl.push_back(ch);
      if (dynamic_cast<Plate*>(ch) != nullptr && !page.getLocalBounds().contains(ch->getBounds())) ++r.platesOut;
      walk(*ch);
    }
  };
  walk(page);
  r.controls = static_cast<int>(ctl.size());
  std::vector<juce::Rectangle<int>> box;
  for (auto* c : ctl) box.push_back(clipTo.getLocalArea(c, c->getLocalBounds()));
  for (size_t i = 0; i < ctl.size(); ++i) {
    auto* parent = ctl[i]->getParentComponent();
    const bool inParent = parent == nullptr || parent->getLocalBounds().contains(ctl[i]->getBounds());
    if (!inParent || !clipTo.getLocalBounds().contains(box[i])) {
      ++r.cut;
      if (r.first.empty()) r.first = "coupee : " + ctl[i]->getTitle().toStdString() + " " + box[i].toString().toStdString();
    }
    for (size_t j = i + 1; j < ctl.size(); ++j) {
      if (ctl[i]->isParentOf(ctl[j]) || ctl[j]->isParentOf(ctl[i])) continue;
      const auto x = box[i].getIntersection(box[j]);
      if (x.getWidth() > 0 && x.getHeight() > 0) {
        ++r.overlaps;
        if (r.first.empty()) r.first = "chevauchement : " + ctl[i]->getTitle().toStdString() + " / " + ctl[j]->getTitle().toStdString();
      }
    }
  }
  return r;
}

void worstProcess(RigM& r, bool worst) {
  static const ParamId kF[3] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
  static const ParamId kD1[3] = {ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type};
  static const ParamId kD2[3] = {ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type};
  for (int k = 0; k < 3; ++k) {
    r.set(kF[k], worst ? 4.0f : 0.0f);
    r.set(kD1[k], worst ? 3.0f : 0.0f);
    r.set(kD2[k], worst ? 6.0f : 0.0f);
  }
  r.m->refreshNow();
}

}  // namespace

void testR2MLayout() {
  std::fprintf(stderr, "[R2-M : disposition, onglets (RM-LAY-01, RM-LAY-02, RM-TAB-01)]\n");
  RigM r;
  if (r.m == nullptr) return;
  static const char* kPages[] = {"WAVETABLE", "FM", "CROSS", "PROCESS", "MODULATION", "MATRIX"};
  constexpr int crossCounts[] = {16,44,7};
  constexpr int fmCounts[] = {7, 36, 37};  // NETWORK : deux réglages, trois listes et deux actions.
  constexpr int wtCounts[] = {9, 12, 9};  // TABLE & POSITION comprend la liste de banques.
  int wrongCounts = 0;
  // RM-LAY-01 : 1440 x 900 et 1920 x 1200, Inspector fermé, rang 2 dense de A1 conservé
  int cases1 = 0, scroll1 = 0, over1 = 0, cut1 = 0, plates1 = 0, minCtl = 1 << 30;
  std::string first1;
  for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}})
    for (int tab = 0; tab < 6; ++tab)
      for (int sub = 0; sub < (tab <= 2 ? 3 : tab==3?10:tab==4?15:2); ++sub)
      for (int worst = 0; worst < (tab >= 2 ? 2 : 1); ++worst) {
        worstProcess(r, worst == 1);
        r.host.setBounds(0, 0, sz.x, sz.y);
        r.m->setBounds(0, 0, sz.x, sz.y);
        r.m->showSpace(1);
        if (tab <= 2) r.m->showSubContext(1, tab, tab == 1 && sub > 0 ? 15 + sub : tab == 2 && sub == 2 ? 36 : sub); else r.m->showSubContext(1,tab,sub);
        r.m->refreshNow();
        r.m->refreshLayout();
        auto& vp = r.m->viewport();
        auto* view = r.m->currentView();
        auto* page = visiblePage(*r.m);
        ++cases1;
        if (view == nullptr || page == nullptr) {
          ++cut1;
          continue;
        }
        if (view->getWidth() > vp.getMaximumVisibleWidth() || view->getHeight() > vp.getMaximumVisibleHeight()) ++scroll1;
        const auto lc = layoutOf(*page, *page);
        if ((tab == 0 && lc.controls != wtCounts[sub]) || (tab == 1 && lc.controls != fmCounts[sub]) || (tab == 2 && lc.controls != crossCounts[sub]) || (tab==5 && lc.controls!=24)) ++wrongCounts;
        over1 += lc.overlaps, cut1 += lc.cut, plates1 += lc.platesOut, minCtl = std::min(minCtl, lc.controls);
        if (first1.empty() && !lc.first.empty()) first1 = std::string(kPages[tab]) + " " + std::to_string(sz.x) + " : " + lc.first;
      }
  worstProcess(r, false);
  const bool ok1 = cases1 == 132 && wrongCounts == 0 && scroll1 == 0 && over1 == 0 && cut1 == 0 && plates1 == 0 && minCtl > 0;
  TK_CHECK(ok1);
  tk::result("RM-LAY-01", ok1,
             "%d cas (WAVETABLE x3, FM x3, CROSS x3, PROCESS x10, MODULATION x15, MATRIX x2 a 1440 x 900 et 1920 x 1200, rang 2 aussi avec F4 + Y1 + D2) : page qui defile %d, chevauchements %d, commandes coupees %d, "
             "plaques hors de la vue %d (au moins %d commandes par page)%s%s",
             cases1, scroll1, over1, cut1, plates1, minCtl, first1.empty() ? "" : " ; premier : ", first1.c_str());
  // RM-LAY-02 : 1600 x 1000 et 1440 x 900 : tout atteignable par défilement, sans chevauchement
  wrongCounts = 0;
  int cases2 = 0, over2 = 0, out2 = 0, noScroll2 = 0, wide2 = 0;
  std::string first2;
  // A7 inclut les deux vues MATRIX aux tailles de production.
  for (const juce::Point<int> oldSize : {juce::Point<int>{1180, 760}, {960, 640}})
    for (int tab = 0; tab < 6; ++tab)
    for (int sub = 0; sub < (tab <= 2 ? 3 : tab==3?10:tab==4?15:2); ++sub) {
      const auto sz = oldSize.x == 1180 ? juce::Point<int>{1600, 1000} : juce::Point<int>{1440, 900};
      r.host.setBounds(0, 0, sz.x, sz.y);
      r.m->setBounds(0, 0, sz.x, sz.y);
      r.m->showSpace(1);
      if (tab <= 2) r.m->showSubContext(1, tab, tab == 1 && sub > 0 ? 15 + sub : tab == 2 && sub == 2 ? 36 : sub); else r.m->showSubContext(1,tab,sub);
      r.m->refreshLayout();
      auto& vp = r.m->viewport();
      auto* view = r.m->currentView();
      auto* page = visiblePage(*r.m);
      ++cases2;
      if (view == nullptr || page == nullptr) {
        ++out2;
        continue;
      }
      // toute commande est dans la vue ; une vue plus grande que sa fenêtre y défile (correction déclarée du banc, 2026-12-03 :
      // la première version exigeait un défilement même quand la page tient, ce que le critère ne demande pas)
      const bool bigger = view->getWidth() > vp.getMaximumVisibleWidth() || view->getHeight() > vp.getMaximumVisibleHeight();
      if (bigger && !(vp.canScrollHorizontally() || vp.canScrollVertically())) {
        ++noScroll2;
        tk::info("RM-LAY-02 : %s a %d x %d sans defilement : vue %d x %d, fenetre %d x %d", kPages[tab], sz.x, sz.y, view->getWidth(), view->getHeight(), vp.getWidth(),
                 vp.getHeight());
      }
      // décision R2-D du 2026-11-29 : tout tenir en largeur, défilement vertical seul admis
      if (view->getWidth() > vp.getMaximumVisibleWidth() || vp.canScrollHorizontally()) {
        ++wide2;
        tk::info("RM-LAY-02 : %s a %d x %d defile en largeur : vue %d, fenetre %d", kPages[tab], sz.x, sz.y, view->getWidth(), vp.getMaximumVisibleWidth());
      }
      const auto lc = layoutOf(*page, *view);
      if ((tab == 0 && lc.controls != wtCounts[sub]) || (tab == 1 && lc.controls != fmCounts[sub]) || (tab == 2 && lc.controls != crossCounts[sub]) || (tab==5 && lc.controls!=24)) ++wrongCounts;
      over2 += lc.overlaps, out2 += lc.cut;
      if (first2.empty() && !lc.first.empty()) first2 = std::string(kPages[tab]) + " " + std::to_string(sz.x) + " : " + lc.first;
    }
  // PROCESS, types des modules changés pendant l'affichage par le seul rafraîchissement de l'éditeur (choix dans
  // la liste ou automation, sans remise en page par l'hôte) : la disposition et la hauteur de la vue suivent (ajout du 2026-12-03)
  for (const juce::Point<int> sz : {juce::Point<int>{1180, 760}, {960, 640}}) {
    r.host.setBounds(0, 0, sz.x, sz.y);
    r.m->setBounds(0, 0, sz.x, sz.y);
    r.m->showSpace(1);
    r.m->showSubTab(1, sbd::testsupport::soundTab(*r.m, "PROCESS"));  // adaptation declaree (2026-12-07)
    worstProcess(r, false);
    r.m->refreshLayout();
    worstProcess(r, true);
    for (int i = 0; i < 8; ++i) r.m->refreshNow();
    auto& vp = r.m->viewport();
    auto* view = r.m->currentView();
    auto* page = visiblePage(*r.m);
    ++cases2;
    if (view == nullptr || page == nullptr) {
      ++out2;
      continue;
    }
    const bool bigger = view->getWidth() > vp.getMaximumVisibleWidth() || view->getHeight() > vp.getMaximumVisibleHeight();
    if (bigger && !(vp.canScrollHorizontally() || vp.canScrollVertically())) ++noScroll2;
    if (view->getWidth() > vp.getMaximumVisibleWidth() || vp.canScrollHorizontally()) ++wide2;
    const auto lc = layoutOf(*page, *view);
    over2 += lc.overlaps, out2 += lc.cut;
    if (first2.empty() && !lc.first.empty()) first2 = "PROCESS " + std::to_string(sz.x) + " apres changement de type : " + lc.first;
    worstProcess(r, false);
  }
  const bool ok2 = cases2 == 74 && wrongCounts == 0 && over2 == 0 && out2 == 0 && noScroll2 == 0 && wide2 == 0;
  TK_CHECK(ok2);
  tk::result("RM-LAY-02", ok2,
             "%d cas (WAVETABLE x3, FM x3 et CROSS x3 a 1600 x 1000 et 1440 x 900, MODULATION x15, MATRIX x2, PROCESS x10 aux deux tailles, PROCESS aussi apres changement de type a l'affichage) : vue plus grande que sa fenetre sans defilement %d, "
             "defilement en largeur %d (R2-D : vertical seul), "
             "chevauchements %d, commandes hors de la vue %d%s%s",
             cases2, noScroll2, wide2, over2, out2, first2.empty() ? "" : " ; premier : ", first2.c_str());
  // RM-TAB-01 : une seule rangée générale, deux rangées locales de trois choix sur WAVETABLE.
  r.host.setBounds(0, 0, 1440, 900);
  r.m->setBounds(0, 0, 1440, 900);
  r.m->refreshLayout();
  int crossPages=0, crossViews=0, processPages=0, processViews=0;
  int fmPages = 0, fmViews = 0;
  int subTabs = 0, strips = 0, pages = 0, views = 0, general = 0;
  int modPages=0,modViews=0;
  const int modTab = sbd::testsupport::soundTab(*r.m, "MODULATION");
  // Les seize liaisons partagent NETWORK. Deux autres vues sur la même rangée.
  const int fmTab = sbd::testsupport::soundTab(*r.m, "FM");
  for (int tab = 0; tab < r.m->numTabs(1); ++tab) subTabs += (r.m->numSubContexts(1, tab) > 1) ? 1 : 0;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    for (auto* ch : c.getChildren()) {
      if (auto* strip = dynamic_cast<TabStrip*>(ch)) {
        ++strips;
        if(strip->getComponentID()=="u1.mod.tabs" && strip->count()==3)++modPages;
        if(strip->getComponentID()=="u1.mod.views" && strip->count()==3)++modViews;
        if (strip->getComponentID() == "u1.wt.tabs" && strip->count() == 3) ++pages;
        if (strip->getComponentID() == "u1.wt.views" && strip->count() == 3) ++views;
        if (strip->getComponentID()=="u1.process.tabs" && strip->count()==4) ++processPages;
        if (strip->getComponentID()=="u1.process.views" && strip->count()==3) ++processViews;
        if (strip->getComponentID()=="u1.cross.tabs" && strip->count()==3) ++crossPages;
        if (strip->getComponentID()=="u1.cross.views" && strip->count()==3) ++crossViews;
        if (strip->getComponentID() == "u1.fm.tabs" && strip->count() == 3) ++fmPages;
        if (strip->getComponentID() == "u1.fm.views" && strip->count() == 2) ++fmViews;
        if (strip->count() == 6) {
          bool ordered = true;
          for (int i = 0; i < 6; ++i) ordered &= strip->name(i) == kPages[i];
          if (ordered) ++general;
        }
      }
      walk(*ch);
    }
  };
  if (auto* view = r.m->currentView()) walk(*view);
  // R2-O (O-2, déclaré) : page MATRIX en service (décision du propriétaire du 2026-12-04, 15 h 57) : cinq pages
  // Decision du 2026-12-07 (onglets WAVETABLE et FM separes) : six pages
  const bool ok3 = r.m->numTabs(1) == 6 && modTab==4 && subTabs == 6 && r.m->numSubContexts(1,5)==2 && r.m->numSubContexts(1,4)==15 && r.m->numSubContexts(1,3)==10 && r.m->numSubContexts(1,2)==37 && fmTab == 1 && r.m->numSubContexts(1, fmTab) == 18 && r.m->numSubContexts(1, 0) == 3 &&
                   strips == 11 && modPages==1 && modViews==1 && processPages==1 && processViews==1 && crossPages==1 && crossViews==1 && fmPages == 1 && fmViews == 1 && general == 1 && pages == 1 && views == 1 && ok1;
  TK_CHECK(ok3);
  tk::result("RM-TAB-01", ok3, "pages %d (6 attendues : WAVETABLE et FM separes, MATRIX en service), pages a sous-contextes %d, rangees d'onglets dans la vue %d (1 generale et 10 locales attendues) ; pages tenues sans defilement : %s",
             r.m->numTabs(1), subTabs, strips, ok1 ? "oui (RM-LAY-01)" : "NON");
}

void testR2MControls() {
  std::fprintf(stderr, "[R2-M : aucun reglage perdu (RM-CTL-01)]\n");
  RigM r;
  if (r.m == nullptr) return;
  // (a) ancien SOUND DESIGN : tous ses onglets et sous-contextes, état par défaut
  r.m->showSpace(1);
  std::set<int> before;
  {  // un second éditeur, qui monte l'ancien SOUND DESIGN (celui en service)
    auto p2 = std::make_unique<SubdestrucktProcessor>();
    p2->prepareToPlay(48000.0, 256);
    sbd::testsupport::TestHost host2;
    host2.setBounds(0, 0, 1440, 900);
    host2.setVisible(true);
    host2.addToDesktop(0);
    std::unique_ptr<juce::AudioProcessorEditor> ed2(p2->createEditorAndMakeActive());
    if (auto* m2 = dynamic_cast<MainEditor*>(ed2.get())) {
      host2.addAndMakeVisible(*m2);
      m2->setInspectorOpen(false);
      m2->setBounds(0, 0, 1440, 900);
      m2->useSoundDesignV1();  // l'ancien SOUND DESIGN, quelle que soit la vue en service
      m2->showSpace(1);
      for (int t = 0; t < m2->numTabs(1); ++t)
        for (int sub = 0; sub < std::max(1, m2->numSubContexts(1, t)); ++sub) {
          m2->showSubContext(1, t, sub);
          m2->refreshLayout();
          for (auto* b : m2->visibleControls())
            if (m2->currentView()->isParentOf(&b->asComponent())) before.insert(idx(b->boundId()));
        }
    }
    if (ed2) p2->editorBeingDeleted(ed2.get());
    ed2.reset();
    host2.removeFromDesktop();
  }
  // (b) nouveau : paramètres liés dans ses quatre pages (état par défaut)
  const auto boundNew = [&] {
    std::set<int> v;
    for (auto* b : r.m->context().registry)
      if (r.m->currentView()->isParentOf(&b->asComponent())) v.insert(idx(b->boundId()));
    return v;
  };
  const auto after = boundNew();
  int lost = 0;
  std::string first;
  for (int id : before)
    if (after.count(id) == 0) {
      ++lost;
      if (first.empty()) first = std::string("absent : ") + paramSpec(static_cast<ParamId>(id)).stableId;
    }
  // (c) tout réglage que l'ancien pouvait montrer selon le contexte : domaines du SOUND DESIGN montrés en entier, et
  // réglages de chaque type de chaque module après le choix de ce type
  int scopeMissing = 0, typeMissing = 0, typeStates = 0;
  for (int i = 0; i < kNumParams; ++i) {
    const std::string sc = paramSpec(static_cast<ParamId>(i)).presetScope;
    const bool sd = sc == "wt" || sc == "fm" || sc == "fm.matrix" || sc == "cross" || sc.rfind("op", 0) == 0 || sc.rfind("env.", 0) == 0 || sc.rfind("lfo", 0) == 0 ||
                    sc == "random" || sc == "follower";
    if (sd && after.count(i) == 0) {
      ++scopeMissing;
      if (first.empty()) first = std::string("domaine non montre : ") + paramSpec(static_cast<ParamId>(i)).stableId;
    }
  }
  if (after.count(idx(ParamId::OutLimiter)) == 0 || after.count(idx(ParamId::OutCeiling)) == 0) ++scopeMissing;
  static const ParamId kTypes[9] = {ParamId::FltWtType, ParamId::DstWt1Type, ParamId::DstWt2Type, ParamId::FltFmType, ParamId::DstFm1Type,
                                    ParamId::DstFm2Type, ParamId::FltGlType, ParamId::DstGl1Type, ParamId::DstGl2Type};
  for (int k = 0; k < 9; ++k) {
    const int n = choiceCount(kTypes[k]);
    for (int t = 0; t < n; ++t) {
      r.set(kTypes[k], static_cast<float>(t));
      r.m->refreshNow();
      ++typeStates;
      const auto now = boundNew();
      const auto ids = k % 3 == 0 ? filterParamsFor(kTypes[k], t) : destructionParamsFor(kTypes[k], t);
      for (const auto id : ids)
        if (now.count(idx(id)) == 0) {
          ++typeMissing;
          if (first.empty()) first = std::string("type ") + std::to_string(t) + " : " + paramSpec(id).stableId;
        }
    }
    r.set(kTypes[k], 0.0f);
    r.m->refreshNow();
  }
  // (d) chaque commande de la nouvelle vue (état par défaut) : un geste hôte, même valeur, un Undo qui rend la valeur ;
  // les sélecteurs de type en dernier (un type changé reconstruit les réglages de son module)
  std::vector<BoundControl*> ctl, types;
  for (auto* b : r.m->context().registry)
    if (r.m->currentView()->isParentOf(&b->asComponent())) {
      const bool isType = std::find(std::begin(kTypes), std::end(kTypes), b->boundId()) != std::end(kTypes);
      (isType ? types : ctl).push_back(b);
    }
  ctl.insert(ctl.end(), types.begin(), types.end());
  int tested = 0, gestures = 0, value = 0, undo = 0, locked = 0, lockedBad = 0;
  for (auto* b : ctl) {
    const auto id = b->boundId();
    const auto& sp = paramSpec(id);
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(r.p->getParameters()[idx(id)]);
    if (hp == nullptr) {
      ++value;
      continue;
    }
    ++tested;
    const float before = r.get(id);
    float target;
    if (sp.type == ParamType::Choice || sp.type == ParamType::Bool || sp.type == ParamType::Int) {
      target = before + 1.0f <= sp.maxValue ? before + 1.0f : before - 1.0f;
    } else {
      const float lo = sp.minValue + 0.3f * (sp.maxValue - sp.minValue), hi = sp.minValue + 0.7f * (sp.maxValue - sp.minValue);
      target = std::abs(before - lo) > std::abs(before - hi) ? lo : hi;
    }
    // Adaptation declaree (decision du proprietaire du 2026-12-08 : « Tous les potards off doivent etre dans cette position
    // avec impossibilite de tourner le potard ») : un potard OFF ne doit ni ouvrir de geste hote ni changer de valeur ;
    // il est verifie dans ce sens, sans Undo (aucune transaction a annuler).
    if (auto* cc = dynamic_cast<ContinuousControl*>(b); cc != nullptr && !cc->isValueEditable()) {
      ++locked;
      GestM g0;
      hp->addListener(&g0);
      b->userSet(target);
      hp->removeListener(&g0);
      if (g0.begins != 0 || g0.ends != 0 || std::abs(r.get(id) - before) > 1e-6f) {
        ++lockedBad;
        if (first.empty()) first = std::string("potard OFF modifie : ") + sp.stableId;
      }
      continue;
    }
    GestM g;
    hp->addListener(&g);
    b->userSet(target);
    hp->removeListener(&g);
    const float now = r.get(id), tol = std::max(1e-4f, 2e-3f * (sp.maxValue - sp.minValue));
    if (g.begins != 1 || g.ends != 1) {
      ++gestures;
      if (first.empty()) first = std::string("geste : ") + sp.stableId;
    }
    if (std::abs(now - target) > tol || std::abs(b->shownBase() - now) > tol) {
      ++value;
      if (first.empty()) first = std::string("valeur : ") + sp.stableId;
    }
    const bool isType = std::find(std::begin(kTypes), std::end(kTypes), id) != std::end(kTypes);
    const bool u = r.p->undo();
    if (!u || std::abs(r.get(id) - before) > tol) {
      ++undo;
      if (first.empty()) first = std::string("undo : ") + sp.stableId;
    }
    if (isType) r.m->refreshNow();  // les réglages du module suivent (les commandes testées avant ne servent plus)
  }
  const bool ok = !before.empty() && lost == 0 && scopeMissing == 0 && typeMissing == 0 && typeStates > 0 && tested == static_cast<int>(ctl.size()) && gestures == 0 &&
                  value == 0 && undo == 0 && lockedBad == 0;
  TK_CHECK(ok);
  tk::result("RM-CTL-01", ok,
             "ancien SOUND DESIGN (tous onglets et sous-contextes) %d parametres, nouveau %d : absents du nouveau %d ; domaines du SOUND DESIGN non montres en entier %d ; "
             "%d etats de type (9 modules) : reglage du type non montre %d ; %d commandes : geste hote autre qu'un debut et une fin %d, valeur differente %d, Undo qui ne rend "
             "pas la valeur %d ; dont potards OFF verrouilles %d, modifies %d%s%s",
             static_cast<int>(before.size()), static_cast<int>(after.size()), lost, scopeMissing, typeStates, typeMissing, tested, gestures, value, undo, locked, lockedBad,
             first.empty() ? "" : " ; premier : ", first.c_str());
}

void testR2MCost() {
  std::fprintf(stderr, "[R2-M : repeints au repos et cout de dessin (RM-COST-01)]\n");
  RigM r;
  if (r.m == nullptr) return;
  auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(r.host.getPeer());
  juce::AudioBuffer<float> buf(2, 256);
  const auto blocks = [&](int n) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      r.p->processBlock(buf, midi);
      r.m->refreshNow();
    }
  };
  static const char* kPages[18] = {"TABLE & POSITION", "TRANSFORM", "TUNE & LEVEL", "NETWORK", "TUNING & SOURCE", "PLAY & MIX", "WT→FM","FM→WT","AUDIO","WT CHAIN","FM CHAIN","GLOBAL CHAIN","FULL CHAIN","ENVELOPES","LFO","RANDOM & FOLLOWERS","OVER TIME","CURVE"};
  juce::StringArray rows{"page;taille;repetitions;mediane_ms;p95_ms;repeints_au_repos_sur_60"};
  int restBad = 0;
  std::array<int, 18> rest{}, animated{};
  std::array<Stat2, 18> cost{};
  for (int tab = 0; tab < 18; ++tab) {
    r.m->showSpace(1);
    if (tab < 3) r.m->showSubContext(1, 0, tab);
    else if (tab < 6) r.m->showSubContext(1, 1, tab == 3 ? 0 : tab + 12);
    else if(tab<9) r.m->showSubContext(1,2,tab==8?36:tab-6);
    else if(tab<13)r.m->showSubContext(1,3,(tab-9)*3);
    else if(tab>=16)r.m->showSubContext(1,5,tab-16);
    else r.m->showSubContext(1,4,tab==13?0:tab==14?5:11);
    r.m->refreshLayout();
    blocks(40);  // mise en route : dernière mise à jour de tout ce qui suit l'état
    auto* view = r.m->currentView();
    const auto area = r.host.getLocalArea(view, view->getLocalBounds());
    if (peer != nullptr) {
      peer->recordCalls = true;
      peer->calls.clear();
    }
    blocks(60);
    if (peer != nullptr) {
      // écrans animés (texte du critère : « hors écrans animés ») : depuis M-7, l'aperçu de chaque LFO suit la phase publiée
      // par le moteur (RM-LFO-01) ; un repeint confiné à la bande du repère d'un aperçu (5 px de large au plus) est compté
      // à part ; tout autre repeint de la vue, aperçus compris, reste un repeint au repos
      std::vector<juce::Rectangle<int>> lfoAreas;
      if (tab == 14)
        for (auto* l : r.find<LfoScreen>())
          if (l->isShowing()) lfoAreas.push_back(r.host.getLocalArea(l, l->getLocalBounds()));
      for (const auto& c : peer->calls) {
        if (!c.intersects(area)) continue;
        bool band = false;
        for (const auto& la : lfoAreas) band = band || (la.contains(c) && c.getWidth() <= 5);
        ++(band ? animated[static_cast<size_t>(tab)] : rest[static_cast<size_t>(tab)]);
      }
      peer->recordCalls = false;
    }
    restBad += rest[static_cast<size_t>(tab)] != 0 ? 1 : 0;
    auto* page = visiblePage(*r.m);
    if (page == nullptr) { ++restBad; continue; }
    juce::Image img(juce::Image::ARGB, page->getWidth(), page->getHeight(), true);
    cost[static_cast<size_t>(tab)] = timeM(30, [&] {
      juce::Graphics g(img);
      page->paintEntireComponent(g, true);
    });
    rows.add(juce::String(kPages[tab]) + ";" + juce::String(page->getWidth()) + "x" + juce::String(page->getHeight()) + ";30;" +
             juce::String(cost[static_cast<size_t>(tab)].median, 3) + ";" + juce::String(cost[static_cast<size_t>(tab)].p95, 3) + ";" + juce::String(rest[static_cast<size_t>(tab)]));
    tk::info("RM-COST-01 : %s : repeints au repos %d / 60 rafraichissements (bandes de repere des apercus de LFO, ecrans animes : %d) ; dessin de la page %d x %d : "
             "mediane %.2f ms, p95 %.2f ms",
             kPages[tab], rest[static_cast<size_t>(tab)], animated[static_cast<size_t>(tab)], page->getWidth(), page->getHeight(), cost[static_cast<size_t>(tab)].median,
             cost[static_cast<size_t>(tab)].p95);
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0)
    juce::File(juce::String::fromUTF8(dir)).getChildFile("m5-page-cost.csv").replaceWithText(rows.joinIntoString("\n") + "\n", false, false, "\n");
  const bool ok = peer != nullptr && restBad == 0;
  TK_CHECK(ok);
  tk::result("RM-COST-01", ok,
             "60 rafraichissements au repos : WAVETABLE %d/%d/%d, FM %d/%d/%d, CROSS %d/%d/%d, PROCESS %d/%d/%d/%d, MODULATION %d/%d/%d, MATRIX %d/%d (hors %d bandes LFO de 5 px au plus) ; "
             "medianes et p95 des 30 dessins par page a 1440 x 900 dans le journal et m5-page-cost.csv",
             rest[0], rest[1], rest[2], rest[3], rest[4], rest[5], rest[6], rest[7], rest[8], rest[9], rest[10], rest[11], rest[12], rest[13],rest[14],rest[15],rest[16],rest[17],animated[14]);
}

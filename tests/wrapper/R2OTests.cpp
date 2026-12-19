#include "ui/day/DayStyle.h"
// SUBDESTRUCKT — ARCH-UI-04-R2-O : modulation à la Serum (étape 4). Maquette des anneaux de profondeur et du
// glisser-déposer pour les choix d'O-1 (cahier des charges : docs/ARCH-UI-04-R2/O-MODULATION/) : captures
// (SBD_R2O_CAPTURES=<dossier>) ; la maquette dessine les anneaux par-dessus de vrais NEXUS Micro, les captures du produit
// les montrent dessinés par le peintre partagé (interrupteur du lot allumé). Critères du lot O-1 : MO-RING-01 (O-1a), MO-RING-02 (O-1b), MO-DND-01 (O-1c), MO-MENU-01 (O-1d), MO-LIM-01 (O-1e), MO-COST-01 (O-1f).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
#include "ui/MainEditor.h"
#include "ui/TensorView.h"
#include "ui/Views.h"
#include "ui/MatrixPage.h"
#include "ui/MicroChoice.h"
#include "ui/FocusVisible.h"
#include "ui/r2/R2Style.h"
#include "ui/r2/Labels.h"
#include "ui/NeuralViews.h"
#include "ui/ModEditors.h"
#include "ui/Monitors.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/R2Painters.h"
#include "TestKit.h"
#include "SoundTabs.h"
#include "support/HeadlessPeer.h"
#include "support/TensorTestAccess.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

constexpr float kA0 = -0.75f * juce::MathConstants<float>::pi, kA1 = 0.75f * juce::MathConstants<float>::pi;
float angle(float n) { return kA0 + (kA1 - kA0) * juce::jlimit(0.0f, 1.0f, n); }

struct ModRing {
  float depth;  // fraction de la course (-1..1)
  juce::Colour colour;
};

// anneau d'une route : de la valeur de base à la valeur atteinte, juste à l'extérieur de l'arc du bouton
void ring(juce::Graphics& g, juce::Point<float> c, float r, float from, float to, juce::Colour col) {
  juce::Path p;
  p.addCentredArc(c.x, c.y, r, r, 0.0f, angle(std::min(from, to)), angle(std::max(from, to)), true);
  g.setColour(col.withAlpha(0.95f));
  g.strokePath(p, juce::PathStrokeType(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  const float a = angle(to);
  g.fillEllipse(c.x + r * std::sin(a) - 2.2f, c.y - r * std::cos(a) - 2.2f, 4.4f, 4.4f);  // bout : valeur atteinte
}

void label(juce::Graphics& g, const juce::String& t, juce::Rectangle<int> r, bool bold = false, juce::Colour col = tok::textDim, float px = tok::fontLabel) {
  g.setColour(col);
  g.setFont(uiFont(px, bold));
  g.drawFittedText(t, r, juce::Justification::centredLeft, 2, 1.0f);
}

}  // namespace

void captureR2OProduct(const juce::File& out);
void captureR2O2Mock(const juce::File& out);  // O-2 : maquette de la page MATRIX (projet)
void captureR2O2Page(const juce::File& out);  // O-2a : page réelle, mêmes liaisons que la maquette
void captureR2O3(const char* dir);  // O-3 : réseaux actuels et maquette (projet, captures seules)

void captureR2O(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) return;
  const auto set = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  set(ParamId::WtX, 0.35f);
  set(ParamId::CrossMaster, 0.55f);
  set(ParamId::Op1Ratio, 2.0f);
  set(ParamId::WtY, 0.6f);

  const int W = 1000, H = 700;
  juce::Component sheet;
  sheet.setSize(W, H);
  struct Cell {
    ParamId id;
    const char* caption;
    std::vector<ModRing> routes;
    int x, y;
  };
  const auto lfo = tok::mod, env = juce::Colour(0xff9fd0ff), rnd = juce::Colour(0xff5b7fd0), mac = juce::Colour(0xffc6b4ff);
  // A : un anneau par source ; B : un seul anneau (étendue totale) ; mêmes quatre cas
  std::vector<Cell> cells;
  const ParamId ids[4] = {ParamId::WtX, ParamId::WtX, ParamId::CrossMaster, ParamId::WtY};
  const char* caps[4] = {"X", "X", "CROSS LVL", "Y"};
  const std::vector<ModRing> rs[4] = {{}, {{0.25f, lfo}}, {{0.25f, lfo}, {-0.40f, env}}, {{0.20f, lfo}, {-0.30f, env}, {0.15f, rnd}, {0.10f, mac}}};
  for (int row = 0; row < 2; ++row)
    for (int k = 0; k < 4; ++k) cells.push_back({ids[k], caps[k], rs[k], 40 + k * 140, 120 + row * 190});
  std::vector<std::unique_ptr<ContinuousControl>> knobs;
  for (const auto& c : cells) {
    auto k = std::make_unique<ContinuousControl>(m->context(), c.id, Form::Rotary, Density::Micro);
    k->setCaption(c.caption);
    k->setVividArc(true);
    sheet.addAndMakeVisible(*k);
    k->setBounds(c.x, c.y, tok::nexusMicro.w, tok::nexusMicro.h);
    knobs.push_back(std::move(k));
  }
  // C : glisser-déposer (cible : un bouton ; refus : un sélecteur compact)
  auto target = std::make_unique<ContinuousControl>(m->context(), ParamId::Op1Ratio, Form::Rotary, Density::Micro);
  target->setCaption("RATIO");
  target->setVividArc(true);
  sheet.addAndMakeVisible(*target);
  target->setBounds(760, 560, tok::nexusMicro.w, tok::nexusMicro.h);
  auto refuseOwner = std::make_unique<MicroChoice>(m->context(), ParamId::Lfo1Shape, "SHAPE", tok::mod);
  auto& refuse = *refuseOwner;
  sheet.addAndMakeVisible(refuse);
  refuse.setBounds(920, 560, tok::nexusMicro.w, tok::nexusMicro.h);
  for (int i = 0; i < 4; ++i) m->refreshNow();
  for (auto& k : knobs) k->tick();
  target->tick();

  constexpr float S = 2.0f;  // planche dessinée à l'échelle 2 (lisible sur un téléphone)
  const auto snapAt = [&](juce::Graphics& g, juce::Component& c) {
    g.drawImage(c.createComponentSnapshot(c.getLocalBounds(), true, S), c.getBounds().toFloat());
  };
  juce::Image img(juce::Image::RGB, static_cast<int>(W * S), static_cast<int>(H * S), true);
  {
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(S));
    g.fillAll(tok::chassis);
    label(g, juce::String::fromUTF8("Modulation \xc3\xa0 la Serum (O-1) \xe2\x80\x94 maquette des anneaux et du glisser-d\xc3\xa9poser"), {24, 14, W - 48, 24}, true, tok::text,
          15.0f);
    label(g, juce::String::fromUTF8("Vrais boutons NEXUS Micro du produit ; anneaux, poign\xc3\xa9" "e et surbrillance dessin\xc3\xa9s par-dessus (proposition)."), {24, 40, W - 48, 18});
    label(g, juce::String::fromUTF8("A. Un anneau par source, trois au plus puis \xc2\xab +n \xc2\xbb (recommand\xc3\xa9)"), {24, 84, 700, 20}, true, tok::text);
    label(g, juce::String::fromUTF8("B. Un seul anneau : \xc3\xa9tendue totale de toutes les sources"), {24, 274, 700, 20}, true, tok::text);
    const char* caseName[4] = {"sans modulation", "LFO1 +25 %", "LFO1 +25 %, AUX1 \xe2\x88\x92" "40 %", "4 sources"};
    for (int row = 0; row < 2; ++row)
      for (int k = 0; k < 4; ++k) label(g, juce::String::fromUTF8(caseName[k]), {40 + k * 140 - 20, 102 + row * 190 + 96, 130, 30});
    // boutons réels
    for (auto& k : knobs) snapAt(g, *k);
    // anneaux
    for (size_t i = 0; i < cells.size(); ++i) {
      auto& k = *knobs[i];
      const auto kb = k.knobBox().translated(static_cast<float>(k.getX()), static_cast<float>(k.getY()));
      const auto c = kb.getCentre();
      const float arcR = std::min(kb.getWidth(), kb.getHeight()) * 0.5f - 4.0f;
      const auto& spec = paramSpec(cells[i].id);
      const float base = (k.shownBase() - spec.minValue) / (spec.maxValue - spec.minValue);
      const bool perSource = i < 4;
      if (perSource) {
        int n = 0;
        for (const auto& r : cells[i].routes) {
          if (n == 3) break;
          ring(g, c, arcR + 2.0f + 2.6f * static_cast<float>(n), base, base + r.depth, r.colour);
          ++n;
        }
        if (cells[i].routes.size() > 3) label(g, "+" + juce::String(static_cast<int>(cells[i].routes.size()) - 3), {k.getRight() - 16, k.getY() + 4, 20, 12}, true, lfo, tok::fontMicro);
      } else if (!cells[i].routes.empty()) {
        float lo = 0.0f, hi = 0.0f;
        for (const auto& r : cells[i].routes) (r.depth < 0.0f ? lo : hi) += r.depth;
        juce::Path pth;
        pth.addCentredArc(c.x, c.y, arcR + 2.5f, arcR + 2.5f, 0.0f, angle(base + lo), angle(base + hi), true);
        g.setColour(lfo.withAlpha(0.9f));
        g.strokePath(pth, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
      }
    }
    // C : glisser-déposer
    label(g, juce::String::fromUTF8("C. Glisser une source sur un bouton"), {24, 464, 700, 20}, true, tok::text);
    {
      // en-tête de source (rangée LFO1 de MODULATION) avec sa poignée
      const juce::Rectangle<float> head(40.0f, 520.0f, 250.0f, 30.0f);
      g.setColour(tok::carbon.brighter(0.08f));
      g.fillRoundedRectangle(head, 4.0f);
      g.setColour(lfo);
      g.fillRect(head.getX() + 6.0f, head.getY() + 8.0f, 3.0f, 14.0f);
      label(g, "LFO1", head.toNearestInt().withTrimmedLeft(16), true, tok::text);
      const juce::Rectangle<float> grip(head.getRight() - 64.0f, head.getY() + 4.0f, 58.0f, 22.0f);
      g.setColour(lfo.withAlpha(0.22f));
      g.fillRoundedRectangle(grip, 4.0f);
      g.setColour(lfo);
      g.drawRoundedRectangle(grip, 4.0f, 1.2f);
      label(g, juce::String::fromUTF8("\xe2\x9c\xa5 drag"), grip.toNearestInt().withTrimmedLeft(8), true, lfo, tok::fontMicro + 0.5f);
      // trajet du glisser vers la cible
      const auto tb = target->getBounds().toFloat();
      juce::Path path;
      path.startNewSubPath(grip.getCentreX(), grip.getBottom());
      path.cubicTo(grip.getCentreX(), grip.getBottom() + 90.0f, tb.getX() - 150.0f, tb.getCentreY(), tb.getX() - 6.0f, tb.getCentreY());
      juce::Path dashed;
      const float dash[2] = {6.0f, 5.0f};
      juce::PathStrokeType(1.4f).createDashedStroke(dashed, path, dash, 2);
      g.setColour(lfo.withAlpha(0.8f));
      g.fillPath(dashed);
      // cible : surbrillance, puis bouton réel par-dessus et l'anneau qui apparaîtra (+25 %)
      g.setColour(lfo.withAlpha(0.18f));
      g.fillRoundedRectangle(tb.expanded(6.0f), 6.0f);
      g.setColour(lfo);
      g.drawRoundedRectangle(tb.expanded(6.0f), 6.0f, 1.4f);
      snapAt(g, *target);
      const auto kb = target->knobBox().translated(tb.getX(), tb.getY());
      const auto& spec = paramSpec(ParamId::Op1Ratio);
      const float base = (target->shownBase() - spec.minValue) / (spec.maxValue - spec.minValue);
      ring(g, kb.getCentre(), std::min(kb.getWidth(), kb.getHeight()) * 0.5f - 2.0f, base, base + 0.25f, lfo);
      label(g, juce::String::fromUTF8("d\xc3\xa9p\xc3\xb4t : liaison LFO1 \xe2\x86\x92 RATIO (+25 %), un Undo"), {560, 650, 300, 32});
      // refus : réglage non modulable
      const auto rb = refuse.getBounds().toFloat();
      snapAt(g, refuse);
      g.setColour(tok::textMute.withAlpha(0.55f));
      g.fillRoundedRectangle(rb.expanded(6.0f), 6.0f);
      label(g, "not modulatable", {refuse.getX() - 14, refuse.getBottom() + 8, 120, 16}, false, tok::textDim, tok::fontMicro + 0.5f);
      label(g, "Links 12 / 64", {40, 580, 200, 18}, true, tok::textDim, tok::fontMicro + 0.5f);
      label(g, juce::String::fromUTF8("compteur sur la page MODULATION ; \xc3\xa0 64, refus avec un message"), {40, 600, 420, 18});
    }
  }
  const auto f = out.getChildFile("r2o-maquette-anneaux.png");
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  knobs.clear();  // commandes liées au contexte de l'éditeur : détruites avant lui
  target.reset();
  refuseOwner.reset();
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  captureR2OProduct(out);
  captureR2O2Mock(out);
  captureR2O2Page(out);
}

// R2-O (O-1a) : anneaux du produit (interrupteur du lot allumé), éditeur réel, routes réelles de la matrice : SOUND DESIGN
// › ENGINES (NEXUS Micro) et PERFORMANCE, page entière et agrandissements x3 de quelques boutons
void captureR2OProduct(const juce::File& out) {
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) return;
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  const auto set = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  set(ParamId::WtX, 0.35f);
  set(ParamId::WtY, 0.6f);
  set(ParamId::CrossMaster, 0.55f);
  const auto route = [&](ModSource s, ParamId d, float depth) {
    ModRoute r;
    r.source = s;
    r.dest = d;
    r.depth = depth;
    p->modAdd(r);
  };
  route(ModSource::Lfo1, ParamId::WtX, 0.25f);
  route(ModSource::Lfo1, ParamId::CrossMaster, 0.25f);
  route(ModSource::EnvAux1, ParamId::CrossMaster, -0.40f);
  route(ModSource::Lfo2, ParamId::WtY, 0.20f);
  route(ModSource::EnvAux2, ParamId::WtY, -0.30f);
  route(ModSource::RandomHold, ParamId::WtY, 0.15f);
  route(ModSource::Macro1, ParamId::WtY, 0.10f);
  route(ModSource::Lfo3, ParamId::Op1Ratio, 0.25f);
  route(ModSource::Chaos, ParamId::Op2Level, 0.5f);
  route(ModSource::Follower1, ParamId::WtLevel, -0.3f);
  const auto save = [&](const juce::Image& img, const juce::String& name) {
    const auto f = out.getChildFile(name);
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  };
  const auto shoot = [&](int space, int tab, const juce::String& name) {
    m->showSpace(space);
    m->showSubTab(space, tab);
    m->refreshLayout();
    for (int i = 0; i < 6; ++i) m->refreshNow();
    save(m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f), name + "-1440x900.png");
    // agrandissements x3 des boutons modulés visibles
    int n = 0;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && c.isShowing() && n < 6)
        for (ParamId id : {ParamId::WtX, ParamId::WtY, ParamId::CrossMaster, ParamId::Op1Ratio, ParamId::Op2Level, ParamId::WtLevel})
          if (k->boundId() == id) {
            save(c.createComponentSnapshot(c.getLocalBounds(), true, 3.0f), name + "-x3-" + juce::String(paramSpec(id).stableId).replaceCharacter('.', '-') + ".png");
            ++n;
          }
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*m);
  };
  shoot(1, 0, "r2o-o1a-sound-engines");
  shoot(0, 0, "r2o-o1a-performance");
  // O-1c : poignées (MODULATION, PROCESS avec Y2, PERFORMANCE) et glisser en cours (surbrillance des boutons modulables)
  for (ParamId t : {ParamId::DstWt1Type, ParamId::DstFm2Type})
    set(t, 7.0f);  // Y2
  shoot(1, 3, "r2o-o1c-modulation");
  shoot(1, 2, "r2o-o1c-process-y2");
  {
    m->showSpace(1);
    m->showSubTab(1, 0);
    m->refreshLayout();
    for (int i = 0; i < 6; ++i) m->refreshNow();
    const auto desc = modDragDescription(ModSource::Lfo1);
    m->dragOperationStarted(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
    ContinuousControl* over = nullptr;
    std::function<void(juce::Component&)> find = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && over == nullptr && k->boundId() == ParamId::Op1Ratio && c.isShowing()) over = k;
      for (auto* ch : c.getChildren()) find(*ch);
    };
    find(*m);
    if (over != nullptr) m->itemDragMove(juce::DragAndDropTarget::SourceDetails(desc, nullptr, m->getLocalArea(over, over->getLocalBounds()).getCentre()));
    save(m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f), "r2o-o1c-glisser-lfo1-1440x900.png");
    m->dragOperationEnded(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
  }
  // O-1i : la liaison LFO1 -> WT X en Bipolar (mode naturel du LFO, anneau des deux côtés) puis en Unipolar
  {
    m->showSpace(1);
    m->showSubTab(1, 0);
    m->refreshLayout();
    for (int i = 0; i < 6; ++i) m->refreshNow();
    ContinuousControl* wx = nullptr;
    std::function<void(juce::Component&)> find = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && wx == nullptr && k->boundId() == ParamId::WtX && c.isShowing()) wx = k;
      for (auto* ch : c.getChildren()) find(*ch);
    };
    find(*m);
    if (wx != nullptr) {
      save(wx->createComponentSnapshot(wx->getLocalBounds(), true, 3.0f), "r2o-o1i-wt-x-lfo1-bipolar-x3.png");
      for (const auto& r : p->currentMod().routes)
        if (r.dest == ParamId::WtX) p->modUpdate(modWithSpan(r, false));
      for (int i = 0; i < 6; ++i) m->refreshNow();
      wx->tick();
      save(wx->createComponentSnapshot(wx->getLocalBounds(), true, 3.0f), "r2o-o1i-wt-x-lfo1-unipolar-x3.png");
    }
  }
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-RING-01 (O-1a) : anneaux de profondeur
// Mesure enregistrée le 2026-12-03 à 14 h 35 (O-MODULATION/README.md) : valeur atteinte calculée par le moteur (Macro 1
// réglée à 1, valeur Effective publiée), extrémité de l'anneau relevée sur l'image du bouton.
namespace {
// tolérance de 20 par composante et pixel couvert à plus de moitié : la première mesure (40, sans condition de couverture)
// prenait pour des anneaux le texte gris clair, les hachures INACTIVE, le halo des arcs violets (CROSS) et les bords
// presque transparents du point (l'image d'un composant seul est transparente autour du dessin) : faux positifs du banc,
// déclarés
bool nearCol(juce::Colour a, juce::Colour b, int tol = 20) {
  return a.getAlpha() >= 128 && std::abs(a.getRed() - b.getRed()) <= tol && std::abs(a.getGreen() - b.getGreen()) <= tol && std::abs(a.getBlue() - b.getBlue()) <= tol;
}
// pixels de la couleur col sur le cercle (centre, rayon) : nombre, et angle extrême du côté de dir (+1 : sens horaire)
int scanCircle(const juce::Image& img, juce::Point<float> c, float r, juce::Colour col, int dir, double& far) {
  int n = 0;
  far = std::nan("");
  for (double a = -2.75; a <= 2.75; a += 0.002) {
    // un point (x, y) est dans le pixel (floor x, floor y) : le pixel (i, j) couvre [i, i + 1[ x [j, j + 1[
    const int x = static_cast<int>(std::floor(c.x + r * static_cast<float>(std::sin(a)))), y = static_cast<int>(std::floor(c.y - r * static_cast<float>(std::cos(a))));
    if (x < 0 || y < 0 || x >= img.getWidth() || y >= img.getHeight()) continue;
    if (!nearCol(img.getPixelAt(x, y), col)) continue;
    ++n;
    if (std::isnan(far) || (dir > 0 ? a > far : a < far)) far = a;
  }
  return n;
}

// Les 17 Micro de TENSOR ne sont jamais des destinations. Comparer les
// images avec et sans anneaux, puis sonder les trois cercles séparément
// comme pour les commandes sonores sans liaison. Le seuil de 1,5 px du son
// reste mesuré dans les trois espaces qui acceptent des liaisons.
bool noTensorRings(MainEditor& editor) {
  const bool active = editor.context().modRings;
  const bool inspector = editor.inspectorOpen();
  editor.setInspectorOpen(false);
  std::set<int> seen;
  int visits = 0, differences = 0, hits = 0;
  for (int track = 0; track < 4; ++track) {
    editor.showSubContext(3, 0, track);
    editor.refreshLayout();
    for (auto* control : editor.visibleControls()) {
      auto* knob = dynamic_cast<ContinuousControl*>(&control->asComponent());
      if (!knob || !isTensorParam(knob->boundId())) continue;
      ++visits;
      if (!seen.insert(idx(knob->boundId())).second) continue;
      if (knob->density() != Density::Micro || knob->form() != Form::Rotary || paramModulatable(knob->boundId())) ++differences;
      const auto capture = [&](bool rings) {
        editor.context().modRings = rings;
        knob->tick();
        return knob->createComponentSnapshot(knob->getLocalBounds(), true, 1.f);
      };
      const auto without = capture(false), with = capture(true);
      if (with.isNull() || without.isNull()) ++differences;
      for (int y = 0; y < with.getHeight(); ++y)
        for (int x = 0; x < with.getWidth(); ++x)
          if (with.getPixelAt(x, y) != without.getPixelAt(x, y)) ++differences;
      for (int r = 0; r < 3; ++r) {
        const auto ring = sbd::r2::nexusRingGeo(knob->knobBox(), sbd::r2::NexusSize::Micro, r);
        double far = 0.;
        hits += scanCircle(with, ring.centre, ring.radius, day::modulation, 1, far);
      }
    }
  }
  editor.context().modRings = active;
  editor.setInspectorOpen(inspector);
  tk::info("TENSOR : %zu/17 Micro, %d visites, %d ecarts avec/sans anneaux, %d pixels de modulation",
           seen.size(), visits, differences, hits);
  return seen.size() == 17 && visits == 32 && differences == 0 && hits == 0;
}
}  // namespace

void testR2ORings() {
  std::fprintf(stderr, "[R2-O : anneaux de profondeur (MO-RING-01)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  // Adaptation declaree (decision du proprietaire du 2026-12-08, potards OFF verrouilles) : table dont les axes X et Y
  // sont disponibles (Harmonic), sinon WT X est OFF et ses anneaux sont masques. Criteres inchanges.
  TK_CHECK(p->setBank("factory:harmonic"));
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-RING-01", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  DisplayPrefs::setReactive(false);
  const auto set = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  const auto norm = [&](ParamId id, float v) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)]);
    return hp != nullptr ? hp->convertTo0to1(v) : 0.0f;
  };
  set(ParamId::WtX, 0.35f);
  set(ParamId::CrossMaster, 0.55f);
  set(ParamId::WtY, 0.6f);
  for (ParamId mac : {ParamId::Macro1, ParamId::Macro2, ParamId::Macro3, ParamId::Macro4}) set(mac, 1.0f);
  struct One {
    ParamId dest;
    float depth;
  };
  // domaines linéaire (WT X, CROSS Master : profondeur négative), octaves (OP1 Ratio), temps (Amp Attack), bipolaire (OP1 Pan)
  const One singles[] = {{ParamId::WtX, 0.25f}, {ParamId::CrossMaster, -0.40f}, {ParamId::Op1Ratio, 0.25f}, {ParamId::AmpAttack, 0.10f}, {ParamId::Op1Pan, 0.30f}};
  for (const auto& o : singles) {
    ModRoute r;
    r.source = ModSource::Macro1;
    r.dest = o.dest;
    r.depth = o.depth;
    p->modAdd(r);
  }
  const ModSource four[4] = {ModSource::Macro1, ModSource::Macro2, ModSource::Macro3, ModSource::Macro4};
  const float fourDepth[4] = {0.20f, -0.30f, 0.15f, 0.10f};
  for (int k = 0; k < 4; ++k) {
    ModRoute r;
    r.source = four[k];
    r.dest = ParamId::WtY;
    r.depth = fourDepth[k];
    p->modAdd(r);
  }
  juce::AudioBuffer<float> buf(2, 256);
  juce::MidiBuffer midi;
  for (int b = 0; b < 40; ++b) {  // rampes des macros (20 ms) et des routes terminées ; valeurs Effective publiées
    buf.clear();
    p->processBlock(buf, midi);
  }
  auto& tel = p->telemetry();
  int endN = 0, endBad = 0, fourN = 0, fourBad = 0, plainN = 0, plainBad = 0;
  double worst = 0.0;
  std::string first;
  std::set<int> sizesSeen;
  const auto measure = [&](ContinuousControl& k) {
    // Couleur de modulation du thème DAY ; couleur historique dans le laboratoire sombre.
    const auto macroCol = day::active(k) ? day::modulation : tok::modRing;
    const auto id = k.boundId();
    const auto img = k.createComponentSnapshot(k.getLocalBounds(), true, 1.0f);
    const auto ka = k.knobBox();
    const auto size = k.density() == Density::XL ? sbd::r2::NexusSize::XL : (k.density() == Density::Micro ? sbd::r2::NexusSize::Micro : sbd::r2::NexusSize::S);
    const float aBase = sbd::r2::nexusAngle(norm(id, k.shownBase()));
    bool single = false;
    float depth = 0.0f;
    for (const auto& o : singles)
      if (o.dest == id) single = true, depth = o.depth;
    if (single) {  // (a) extrémité de l'anneau à la valeur Effective publiée par le moteur
      sizesSeen.insert(static_cast<int>(k.density()));
      const float aExp = sbd::r2::nexusAngle(norm(id, tel.effective[static_cast<size_t>(idx(id))].load()));
      const auto rg = sbd::r2::nexusRingGeo(ka, size, 0);
      double far = 0.0;
      const int dir = aExp >= aBase ? 1 : -1;
      const int n = scanCircle(img, rg.centre, rg.radius, macroCol, dir, far);
      const double end = far - dir * static_cast<double>(rg.dot) / rg.radius;
      const double err = n > 0 ? rg.radius * std::abs(end - aExp) : 1e9;
      worst = std::max(worst, err);
      ++endN;
      if (!(err <= 1.0) || tel.modulated[static_cast<size_t>(idx(id))].load() == 0) {
        ++endBad;
        if (first.empty())
          first = std::string(paramSpec(id).stableId) + " (taille " + std::to_string(static_cast<int>(k.density())) + ", ecart " + std::to_string(err) + " px, profondeur " +
                  std::to_string(depth) + ")";
      }
    } else if (id == ParamId::WtY) {  // (b) quatre liaisons : trois anneaux, pas de quatrième, « +1 »
      ++fourN;
      int drawn = 0;
      for (int r = 0; r < 3; ++r) {
        const auto rg = sbd::r2::nexusRingGeo(ka, size, r);
        double far = 0.0;
        drawn += scanCircle(img, rg.centre, rg.radius, macroCol, 1, far) > 0 ? 1 : 0;
      }
      const auto r3 = sbd::r2::nexusRingGeo(ka, size, 2);
      // place d'un quatrième anneau : un pas d'anneau au-delà du troisième (Q-8 : pas de la variante B ; auparavant 3,4 px fixes)
      const float step = r3.radius - sbd::r2::nexusRingGeo(ka, size, 1).radius;
      // texte « +1 » (couleur de modulation) : en haut à droite ; boutons du produit (Micro, nom sous le bouton, Q-8,
      // adaptation déclarée) : au bout de la ligne du nom, le troisième anneau passant désormais dans le coin
      juce::Rectangle<int> plusBox(std::max(0, img.getWidth() - 22), 0, 22, std::min(18, img.getHeight()));
      // Adaptation declaree (direction CYBERNETIC DAY validee, DA-03 et DA-05) : le peintre DAY place « +n » au bout de
      // la ligne du nom pour toutes les tailles, comme le peintre R2 en Micro ; sur les pages de travail, dans la
      // ligne du nom de sa propre disposition.
      if (day::active(k) && day::workflow(k)) {
        plusBox = sbd::r2::nexusPlusArea(day::workflowNexusAreas(k.getLocalBounds(), size, 4).label).toNearestInt();
      } else if (size == sbd::r2::NexusSize::Micro || day::active(k)) {
        int lines = 1, split = -1;
        sbd::r2::nexusLabelLayout(k.getLocalBounds(), size, k.labelShown(), k.labelPxUsed(), lines, split);
        plusBox = sbd::r2::nexusPlusArea(sbd::r2::nexusLabelArea(k.getLocalBounds(), size, lines == 2, k.labelPxUsed(), true)).toNearestInt();
      }
      // même balayage que scanCircle, hors de la case du « +1 » (le texte n'est pas un quatrième anneau)
      int beyond = 0;
      for (double a = -2.75; a <= 2.75; a += 0.002) {
        const float rr = r3.radius + step;
        const int x = static_cast<int>(std::floor(r3.centre.x + rr * static_cast<float>(std::sin(a)))), y = static_cast<int>(std::floor(r3.centre.y - rr * static_cast<float>(std::cos(a))));
        if (x < 0 || y < 0 || x >= img.getWidth() || y >= img.getHeight() || plusBox.contains(x, y)) continue;
        beyond += nearCol(img.getPixelAt(x, y), macroCol) ? 1 : 0;
      }
      int plus = 0;
      for (int y = std::max(0, plusBox.getY()); y < std::min(img.getHeight(), plusBox.getBottom()); ++y)
        for (int x = std::max(0, plusBox.getX()); x < std::min(img.getWidth(), plusBox.getRight()); ++x) plus += nearCol(img.getPixelAt(x, y), macroCol, 60) ? 1 : 0;
      if (drawn != 3 || beyond != 0 || plus < 3) {
        ++fourBad;
        if (first.empty()) first = "WT Y : anneaux " + std::to_string(drawn) + ", au-dela " + std::to_string(beyond) + ", +n " + std::to_string(plus);
      }
    } else {  // (c) bouton non modulé : aucun pixel de couleur de source sur les cercles des anneaux
      ++plainN;
      int hits = 0;
      for (int r = 0; r < 3; ++r) {
        const auto rg = sbd::r2::nexusRingGeo(ka, size, r);
        double far = 0.0;
        hits += scanCircle(img, rg.centre, rg.radius, macroCol, 1, far);  // O-1k : couleur unique
      }
      if (hits != 0) {
        ++plainBad;
        if (first.empty()) first = std::string("anneau sur un bouton non module : ") + paramSpec(id).stableId;
      }
    }
  };
  std::set<const juce::Component*> seen;
  for (int sp = 0; sp < 3; ++sp)
    for (int t = 0; t < m->numTabs(sp); ++t)
      for (int sub = 0; sub < std::max(1, m->numSubContexts(sp, t)); ++sub) {
        m->showSubContext(sp, t, sub);
        m->refreshLayout();
        for (int i = 0; i < 4; ++i) m->refreshNow();
        std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
          if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && k->form() == Form::Rotary && c.isShowing() && m->isVisibleInEditor(&c) &&
                                                               seen.insert(&c).second)
            measure(*k);
          for (auto* ch : c.getChildren()) walk(*ch);
        };
        walk(*m);
      }
  // tailles absentes du produit : boutons autonomes de chaque taille, mêmes destinations
  std::vector<std::unique_ptr<ContinuousControl>> sheet;
  for (Density d : {Density::XL, Density::S, Density::Micro})
    for (const auto& o : singles) {
      auto k = std::make_unique<ContinuousControl>(m->context(), o.dest, Form::Rotary, d);
      host.addAndMakeVisible(*k);
      const auto cell = d == Density::XL ? tok::nexusXL : (d == Density::Micro ? tok::nexusMicro : tok::nexusS);
      k->setBounds(10, 10, cell.w, cell.h);
      k->toFront(false);
      k->tick();
      measure(*k);
      sheet.push_back(std::move(k));
    }
  for (Density d : {Density::XL, Density::S, Density::Micro}) {  // (b) aux trois tailles
    auto k = std::make_unique<ContinuousControl>(m->context(), ParamId::WtY, Form::Rotary, d);
    host.addAndMakeVisible(*k);
    const auto cell = d == Density::XL ? tok::nexusXL : (d == Density::Micro ? tok::nexusMicro : tok::nexusS);
    k->setBounds(10, 10, cell.w, cell.h);
    k->toFront(false);
    k->tick();
    measure(*k);
    sheet.push_back(std::move(k));
  }
  // (d) interrupteur éteint : le peintre ignore les anneaux (image identique à une vue sans anneaux, marques R1 comprises)
  int gateN = 0, gateBad = 0;
  for (auto size : {sbd::r2::NexusSize::XL, sbd::r2::NexusSize::S, sbd::r2::NexusSize::Micro})
    for (bool routed : {false, true}) {
      sbd::r2::NexusView v;
      v.size = size;
      v.label = "TEST";
      v.norm = 0.4f;
      v.valueText = "0.40";
      if (routed) v.routeDepths = {0.2f, -0.1f};
      const juce::Rectangle<int> lb(0, 0, size == sbd::r2::NexusSize::XL ? tok::nexusXL.w : (size == sbd::r2::NexusSize::S ? tok::nexusS.w : tok::nexusMicro.w),
                                    size == sbd::r2::NexusSize::XL ? tok::nexusXL.h : (size == sbd::r2::NexusSize::S ? tok::nexusS.h : tok::nexusMicro.h));
      juce::Image a(juce::Image::ARGB, lb.getWidth(), lb.getHeight(), true), b(juce::Image::ARGB, lb.getWidth(), lb.getHeight(), true);
      {
        juce::Graphics g(a);
        sbd::r2::paintNexus(g, lb, v);
      }
      v.rings = {{0.6f, modSourceColour(ModSource::Lfo1)}, {0.2f, modSourceColour(ModSource::Macro1)}};
      v.modRings = false;
      {
        juce::Graphics g(b);
        sbd::r2::paintNexus(g, lb, v);
      }
      ++gateN;
      bool same = true;
      for (int y = 0; y < a.getHeight() && same; ++y)
        for (int x = 0; x < a.getWidth() && same; ++x) same = a.getPixelAt(x, y) == b.getPixelAt(x, y);
      gateBad += same ? 0 : 1;
    }
  sheet.clear();
  DisplayPrefs::setReactive(true);
  const bool tensorOk = noTensorRings(*m);
  TK_CHECK(tensorOk);
  const bool ok = tensorOk && endN > 0 && endBad == 0 && fourN >= 3 && fourBad == 0 && plainN > 0 && plainBad == 0 && gateN == 6 && gateBad == 0 && sizesSeen.size() == 3;
  TK_CHECK(ok);
  tk::result("MO-RING-01", ok,
             "(a) extremite de l'anneau a la valeur Effective publiee par le moteur (Macro 1 a 1 ; lineaire, profondeur negative, octaves, temps, bipolaire) : %d "
             "boutons, hors tolerance %d (pire %.2f px <= 1), tailles mesurees %d / 3 ; (b) quatre liaisons : %d boutons, erreurs %d (3 anneaux, aucun quatrieme, "
             "+1) ; (c) boutons non modules sans anneau : %d, erreurs %d ; (d) interrupteur eteint, image identique sans anneaux : %d cas, erreurs %d%s%s",
             endN, endBad, worst, static_cast<int>(sizesSeen.size()), fourN, fourBad, plainN, plainBad, gateN, gateBad, first.empty() ? "" : " ; premier : ", first.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-RING-02 (O-1b) : tirer un anneau
// Mesure enregistrée le 2026-12-03 à 14 h 54 (O-MODULATION/README.md) ; clause (c) remplacée par décision du propriétaire
// (geste de la matrice, réponses lues à 16 h 02).
namespace {
juce::MouseEvent mouseO(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool dragged, bool shift) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, 1, dragged);
}
struct GestO : juce::AudioProcessorParameter::Listener {
  int n = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool) override { ++n; }
};
}  // namespace

void testR2ORingDrag() {
  std::fprintf(stderr, "[R2-O : tirer un anneau (MO-RING-02)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  // Adaptation declaree (decision du proprietaire du 2026-12-08, potards OFF verrouilles) : table dont les axes X et Y
  // sont disponibles (Harmonic), sinon WT X est OFF et ses anneaux sont masques. Criteres inchanges.
  TK_CHECK(p->setBank("factory:harmonic"));
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-RING-02", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(ParamId::WtX)]);
  hp->setValueNotifyingHost(hp->convertTo0to1(0.35f));
  ModRoute r0;
  r0.source = ModSource::Macro1;
  r0.dest = ParamId::WtX;
  r0.depth = 0.25f;
  p->modAdd(r0);
  m->showSpace(1);
  m->showSubTab(1, 0);
  m->refreshLayout();
  for (int i = 0; i < 4; ++i) m->refreshNow();
  ContinuousControl* prod = nullptr;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && prod == nullptr && k->boundId() == ParamId::WtX && c.isShowing()) prod = k;
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  walk(*m);
  std::vector<std::unique_ptr<ContinuousControl>> own;
  std::vector<ContinuousControl*> knobs;
  if (prod != nullptr) knobs.push_back(prod);
  for (Density d : {Density::XL, Density::S}) {
    auto k = std::make_unique<ContinuousControl>(m->context(), ParamId::WtX, Form::Rotary, d);
    host.addAndMakeVisible(*k);
    const auto cell = d == Density::XL ? tok::nexusXL : tok::nexusS;
    k->setBounds(10, 10, cell.w, cell.h);
    k->toFront(false);
    k->tick();
    knobs.push_back(k.get());
    own.push_back(std::move(k));
  }
  GestO gest;
  hp->addListener(&gest);
  const auto depthNow = [&] {
    for (const auto& r : p->currentMod().routes)
      if (r.dest == ParamId::WtX) return r.depth;
    return -9.0f;
  };
  int cases = 0, txBad = 0, undoBad = 0, gestBad = 0, previewBad = 0, baseBad = 0, plainBad = 0;
  double worst = 0.0;
  std::string first;
  for (auto* k : knobs)
    for (bool fine : {false, true}) {
      for (int i = 0; i < 4; ++i) m->refreshNow();
      k->tick();
      const auto before = p->currentMod();
      const float base = hp->convertFrom0to1(hp->getValue());
      const float d0 = depthNow();
      const auto size = k->density() == Density::XL ? sbd::r2::NexusSize::XL : (k->density() == Density::Micro ? sbd::r2::NexusSize::Micro : sbd::r2::NexusSize::S);
      const auto rg = sbd::r2::nexusRingGeo(k->knobBox(), size, 0);
      const float aT = sbd::r2::nexusAngle(hp->convertTo0to1(modReach(ParamId::WtX, base, d0)));
      const juce::Point<float> dot(rg.centre.x + rg.radius * std::sin(aT), rg.centre.y - rg.radius * std::cos(aT));
      ++cases;
      if (k->ringAt(dot) != 0) {
        ++txBad;
        if (first.empty()) first = "point de l'anneau non pris (taille " + std::to_string(static_cast<int>(k->density())) + ")";
        continue;
      }
      gest.n = 0;
      k->mouseDown(mouseO(*k, dot, dot, false, fine));
      // (c) remplacée par décision du propriétaire (2026-12-03, « Oui, lever le verrou pour ça seul ») : pendant le glisser,
      // la profondeur de la liaison dans la matrice du processeur suit la souris, sans transaction intermédiaire
      const double per = 1.0 / tok::dragPixelsFull * (fine ? tok::fineFactor : 1.0);
      k->mouseDrag(mouseO(*k, dot + juce::Point<float>(0.0f, -44.0f), dot, true, fine));
      if (std::abs(depthNow() - juce::jlimit(-1.0f, 1.0f, d0 + static_cast<float>(44.0 * per))) > 1e-3 || k->heldRing() != 0) ++previewBad;
      k->mouseDrag(mouseO(*k, dot + juce::Point<float>(0.0f, -88.0f), dot, true, fine));
      if (std::abs(depthNow() - juce::jlimit(-1.0f, 1.0f, d0 + static_cast<float>(88.0 * per))) > 1e-3 || k->heldRing() != 0) ++previewBad;
      k->mouseUp(mouseO(*k, dot + juce::Point<float>(0.0f, -88.0f), dot, true, fine));
      const float want = juce::jlimit(-1.0f, 1.0f, d0 + static_cast<float>(88.0 / tok::dragPixelsFull * (fine ? tok::fineFactor : 1.0)));
      const double err = std::abs(depthNow() - want);
      worst = std::max(worst, err);
      if (err > 1e-3) {
        ++txBad;
        if (first.empty()) first = "profondeur " + std::to_string(depthNow()) + " au lieu de " + std::to_string(want);
      }
      if (gest.n != 0) ++gestBad;
      if (std::abs(hp->convertFrom0to1(hp->getValue()) - base) > 1e-6f) ++baseBad;
      // (a) un seul Undo rend exactement la matrice d'avant le geste
      p->undo();
      if (!(p->currentMod() == before)) {
        ++undoBad;
        if (first.empty()) first = "un Undo ne rend pas la matrice d'avant le geste";
      }
      if (std::abs(hp->convertFrom0to1(hp->getValue()) - base) > 1e-6f) ++baseBad;
    }
  // (d) clic hors des anneaux : geste sur la valeur de base (un début et une fin)
  for (auto* k : knobs) {
    for (int i = 0; i < 4; ++i) m->refreshNow();
    k->tick();
    const auto c = k->knobBox().getCentre();
    gest.n = 0;
    k->mouseDown(mouseO(*k, c, c, false, false));
    k->mouseDrag(mouseO(*k, c + juce::Point<float>(0.0f, -20.0f), c, true, false));
    k->mouseUp(mouseO(*k, c + juce::Point<float>(0.0f, -20.0f), c, true, false));
    if (gest.n != 2) ++plainBad;
    p->undo();
  }
  hp->removeListener(&gest);
  own.clear();
  const bool ok = prod != nullptr && cases == 6 && txBad == 0 && undoBad == 0 && gestBad == 0 && previewBad == 0 && baseBad == 0 && plainBad == 0;
  TK_CHECK(ok);
  tk::result("MO-RING-02", ok,
             "bouton du produit (ENGINES, Micro) %d, boutons XL et S ; %d gestes (normal et fin) : (a) profondeur apres le geste hors tolerance %d (pire %.1e <= 1e-3), "
             "un Undo ne rendant pas la matrice d'avant %d ; (b) gestes hote sur WT X %d, valeur de base changee %d ; (c) profondeur de la matrice qui ne suit pas "
             "la souris pendant le glisser (geste de la matrice) %d ; (d) clic hors des anneaux sans geste de base %d%s%s",
             prod != nullptr ? 1 : 0, cases, txBad, worst, undoBad, gestBad, baseBad, previewBad, plainBad, first.empty() ? "" : " ; premier : ", first.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-DND-01 (O-1c) : poignées et dépôt
// Mesure enregistrée le 2026-12-03 à 15 h 02 (O-MODULATION/README.md). Le glisser réel du système ne peut pas être
// simulé sans écran : la poignée reçoit de vrais événements souris et doit demander à l'éditeur une opération de glisser
// de sa source ; le dépôt, le survol et les début et fin d'opération sont les appels du conteneur de glisser de JUCE à
// l'éditeur, cible de dépôt.
void testR2ODragDrop() {
  std::fprintf(stderr, "[R2-O : poignees et depot (MO-DND-01)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-DND-01", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  for (ParamId t : {ParamId::DstWt1Type, ParamId::DstWt2Type, ParamId::DstFm1Type, ParamId::DstFm2Type, ParamId::DstGl1Type, ParamId::DstGl2Type})
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(t)])) hp->setValueNotifyingHost(hp->convertTo0to1(7.0f));  // Y2
  const auto showCtx = [&](int sp, int t, int sub) {
    m->showSubContext(sp, t, sub);
    m->refreshLayout();
    for (int i = 0; i < 4; ++i) m->refreshNow();
    m->refreshLayout();
    for (int i = 0; i < 2; ++i) m->refreshNow();
  };
  const auto shown = [&](auto pred) {
    std::vector<juce::Component*> v;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (c.isShowing() && pred(c)) v.push_back(&c);
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*m);
    return v;
  };
  const auto modulatable = [](juce::Component& c) {
    auto* k = dynamic_cast<ContinuousControl*>(&c);
    return k != nullptr && paramModulatable(k->boundId());
  };
  // (a) poignées : toutes les sources attendues, un vrai glisser sur chacune demande l'opération de sa source
  std::set<int> expected;
  for (int k = 0; k < 5; ++k) expected.insert(static_cast<int>(ModSource::EnvAmp) + k);
  // R2-T (remontée n° 10 du propriétaire) : plus de poignées de macro (elles n'existaient que dans PERFORMANCE) ; les
  // macros restent des sources par le menu « Modulate by » de chaque bouton et par la matrice (T-REPRISES-DES-BANCS.csv)
  for (int k = 0; k < 4; ++k) expected.insert(static_cast<int>(ModSource::Lfo1) + k);
  for (ModSource x : {ModSource::RandomHold, ModSource::RandomSmooth, ModSource::Chaos, ModSource::Follower1, ModSource::Follower2, ModSource::Follower3})
    expected.insert(static_cast<int>(x));
  for (int k = 0; k < 6; ++k) expected.insert(static_cast<int>(ModSource::Y2Wt1) + k);
  // Adaptation declaree (decision du proprietaire du 2026-12-07 : « je trouve que tous les "DRAG" ne sont pas utile éant
  // donné qu'on peut assigner avec le menu du clic droit » puis « je valide ») : les poignees des enveloppes, LFO,
  // Random, Chaos et Followers sont retirees de MODULATION ; seules les poignees Y2 de PROCESS restent attendues. Les
  // depots (b) et les refus (c) gardent les 21 sources.
  std::set<int> expectedGrips;
  // U1 A5 : aucune poignée dans PROCESS, six Y2 toujours dans expected pour les dépôts.
  std::set<int> found;
  int gripBad = 0;
  std::string first;
  for (int sp = 0; sp < 3; ++sp)
    for (int t = 0; t < m->numTabs(sp); ++t)
      for (int sub = 0; sub < std::max(1, m->numSubContexts(sp, t)); ++sub) {
        showCtx(sp, t, sub);
        for (auto* c : shown([](juce::Component& x) { return dynamic_cast<ModGrip*>(&x) != nullptr; })) {
          auto* g = dynamic_cast<ModGrip*>(c);
          const auto at = g->getLocalBounds().getCentre().toFloat();
          g->mouseDown(mouseO(*g, at, at, false, false));
          g->mouseDrag(mouseO(*g, at + juce::Point<float>(12.0f, 6.0f), at, true, false));
          g->mouseUp(mouseO(*g, at + juce::Point<float>(12.0f, 6.0f), at, true, false));
          if (m->lastModDragRequest() != g->source()) {
            ++gripBad;
            if (first.empty()) first = std::string("poignee ") + modSourceLabel(g->source()) + " : demande " + modSourceLabel(m->lastModDragRequest());
          }
          found.insert(static_cast<int>(g->source()));
        }
      }
  int missing = 0;
  for (int x : expectedGrips)
    if (found.count(x) == 0) {
      ++missing;
      if (first.empty()) first = std::string("poignee absente : ") + modSourceLabel(static_cast<ModSource>(x));
    }
  // (b) dépôts : chaque source, sur un bouton modulable de chaque taille présente dans chaque espace
  int drops = 0, dropBad = 0, undoBad = 0, targets = 0;
  std::set<std::pair<int, int>> spaceSize;
  // (c) refus et (d) surbrillance
  int refusals = 0, refuseBad = 0, markCtx = 0, markBad = 0;
  for (int sp = 0; sp < 3; ++sp)
    for (int t = 0; t < m->numTabs(sp); ++t)
      for (int sub = 0; sub < std::max(1, m->numSubContexts(sp, t)); ++sub) {
        showCtx(sp, t, sub);
        std::vector<ContinuousControl*> pick;
        for (auto* c : shown(modulatable)) {
          auto* k = dynamic_cast<ContinuousControl*>(c);
          if (!m->isVisibleInEditor(c) || k->form() != Form::Rotary) continue;
          if (spaceSize.insert({sp, static_cast<int>(k->density())}).second) pick.push_back(k);
        }
        for (auto* k : pick) {
          ++targets;
          const auto pos = m->getLocalArea(k, k->getLocalBounds()).getCentre();
          for (int x : expected) {
            const auto src = static_cast<ModSource>(x);
            const auto before = p->currentMod();
            m->itemDropped(juce::DragAndDropTarget::SourceDetails(modDragDescription(src), nullptr, pos));
            const auto after = p->currentMod();
            ++drops;
            int added = 0, right = 0;
            for (const auto& r : after.routes) {
              bool old = false;
              for (const auto& o : before.routes) old = old || o.id == r.id;
              if (old) continue;
              ++added;
              right += (r.source == src && r.dest == k->boundId() && std::abs(r.depth - 0.25f) < 1e-6f) ? 1 : 0;
            }
            if (added != 1 || right != 1 || after.routes.size() != before.routes.size() + 1) {
              ++dropBad;
              if (first.empty()) first = std::string("depot ") + modSourceLabel(src) + " sur " + paramSpec(k->boundId()).stableId;
            }
            p->undo();
            if (!(p->currentMod() == before)) ++undoBad;
          }
          for (int i = 0; i < 3; ++i) m->refreshNow();
        }
        // (c) un réglage non modulable visible de ce contexte : survol marqué, dépôt refusé avec message
        // réglage d'un paramètre (commande du registre de l'éditeur ; les cellules d'action sans paramètre, comme DRONE, n'en
        // sont pas : la première mesure les prenait, erreur du banc déclarée)
        const auto& reg = m->context().registry;
        for (auto* c : shown([&](juce::Component& x) {
               auto* b = dynamic_cast<BoundControl*>(&x);
               return b != nullptr && b->boundId() != ParamId::Count && std::find(reg.begin(), reg.end(), b) != reg.end() && !modulatable(x) && m->isVisibleInEditor(&x);
             })) {
          const auto pos = m->getLocalArea(c, c->getLocalBounds()).getCentre();
          const auto desc = modDragDescription(ModSource::Lfo1);
          m->dragOperationStarted(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
          m->itemDragMove(juce::DragAndDropTarget::SourceDetails(desc, nullptr, pos));
          const bool marked = m->modDropRefused() != nullptr && &m->modDropRefused()->asComponent() == c;
          const auto before = p->currentMod();
          m->itemDropped(juce::DragAndDropTarget::SourceDetails(desc, nullptr, pos));
          m->dragOperationEnded(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
          ++refusals;
          if (!marked || !(p->currentMod() == before) || !m->statusLabel().getText().contains("not modulatable")) {
            ++refuseBad;
            if (first.empty()) first = std::string("refus sur ") + paramSpec(dynamic_cast<BoundControl*>(c)->boundId()).stableId;
          }
          break;  // un réglage par contexte
        }
        // (d) pendant le glisser : chaque bouton modulable visible marqué, et lui seul ; rien après la fin
        {
          const auto desc = modDragDescription(ModSource::Macro1);
          m->dragOperationStarted(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
          std::set<std::tuple<int, int, int, int>> want, got;
          for (auto* c : shown(modulatable))
            if (m->isVisibleInEditor(c)) {
              const auto r = m->getLocalArea(c, c->getLocalBounds());
              want.insert({r.getX(), r.getY(), r.getWidth(), r.getHeight()});
            }
          for (const auto& r : m->modDropMarks()) got.insert({r.getX(), r.getY(), r.getWidth(), r.getHeight()});
          m->dragOperationEnded(juce::DragAndDropTarget::SourceDetails(desc, nullptr, {}));
          ++markCtx;
          if (want != got || !m->modDropMarks().empty() || m->modDragActive() != ModSource::None) {
            ++markBad;
            if (first.empty()) first = "surbrillance : " + std::to_string(want.size()) + " attendus, " + std::to_string(got.size()) + " marques";
          }
        }
      }
  // (e) TENSOR : chacune des 21 sources doit être refusée sur chacun
  // des 47 paramètres, y compris les touches, listes et pistes B à D.
  std::set<int> tensorIds;
  int tensorDrops = 0, tensorBad = 0;
  const auto saved = p->encodeCurrentState();
  for (int track = 0; track < 4; ++track) {
    showCtx(3, 0, track);
    auto* tensor = dynamic_cast<TensorView*>(m->currentView());
    if (!tensor || tensor->tracks().selected() != track) ++tensorBad;
    for (auto* b : m->visibleControls()) {
      if (!isTensorParam(b->boundId()) || !tensorIds.insert(idx(b->boundId())).second) continue;
      auto& c = b->asComponent();
      if (paramModulatable(b->boundId()) || !c.isShowing()) ++tensorBad;
      const auto centre = m->getLocalArea(&c, c.getLocalBounds()).getCentre();
      for (int x : expected) {
        const juce::DragAndDropTarget::SourceDetails drag(modDragDescription(static_cast<ModSource>(x)), nullptr, centre);
        m->dragOperationStarted(drag);
        m->itemDragMove(drag);
        const bool refused = m->modDropRefused() == b && m->modDropMarks().empty();
        const auto before = p->currentMod();
        m->itemDropped(drag);
        m->dragOperationEnded(drag);
        ++tensorDrops;
        if (!refused || !(p->currentMod() == before) || !m->statusLabel().getText().contains("not modulatable") ||
            m->modDropRefused() || m->modDragActive() != ModSource::None || !m->modDropMarks().empty()) {
          ++tensorBad;
          if (first.empty()) first = std::string("refus TENSOR sur ") + paramSpec(b->boundId()).stableId;
        }
      }
    }
  }
  const bool tensorOk = tensorIds.size() == 47 && expected.size() == 21 && tensorDrops == 47 * 21 &&
                        tensorBad == 0 && p->encodeCurrentState() == saved;
  tk::info("MO-DND-01 TENSOR : %zu/47 destinations, %d refus attendus, %d ecarts", tensorIds.size(), tensorDrops, tensorBad);
  TK_CHECK(tensorOk);
  std::set<int> spacesCovered;
  for (const auto& ss : spaceSize) spacesCovered.insert(ss.first);
  const bool ok = tensorOk && missing == 0 && gripBad == 0 && expected.size()==21 && drops==105 && found.size() == expectedGrips.size() && spacesCovered.size() == 3 && dropBad == 0 && undoBad == 0 && refusals > 0 &&
                  refuseBad == 0 && markBad == 0;
  TK_CHECK(ok);
  tk::result("MO-DND-01", ok,
             "(a) poignees : %d sources trouvees sur %d attendues (PROCESS en Y2 ; poignees de MODULATION retirees le 2026-12-07 ; macros par le menu Modulate by depuis R2-T), demande de glisser d'une autre source %d ; (b) %d boutons "
             "cibles (espace x taille, %d espaces sur 3), %d depots : liaison absente, en trop ou fausse %d, Undo ne rendant pas la matrice d'avant %d ; (c) %d refus : "
             "survol non marque, liaison creee ou message absent %d ; (d) surbrillance dans %d contextes, ecarts %d%s%s",
             static_cast<int>(found.size()), static_cast<int>(expectedGrips.size()), gripBad, targets, static_cast<int>(spacesCovered.size()), drops, dropBad, undoBad, refusals,
             refuseBad, markCtx, markBad,
             first.empty() ? "" : " ; premier : ", first.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-MENU-01 (O-1d) : clic droit
// Mesure enregistrée le 2026-12-03 à 15 h 24 (O-MODULATION/README.md).
namespace {
// T2 : chaque complément reste observable indépendamment du verdict historique.
struct TensorMatrixChecks {
  bool table = false, edit = false, sync = false, layout = false, cost = false, network = false;
  bool menu = false, polarity = false, duplicate = false, duplicateEdit = false, message = false;
};
const TensorMatrixChecks& tensorMatrixChecks();
constexpr int legacySources = static_cast<int>(ModSource::Y2Gl2);
struct MenuItemO {
  int id;
  juce::String text, path;
  bool header;
};
void flattenMenu(const juce::PopupMenu& m, const juce::String& path, std::vector<MenuItemO>& out) {
  for (juce::PopupMenu::MenuItemIterator it(m); it.next();) {
    const auto& item = it.getItem();
    out.push_back({item.itemID, item.text, path, item.isSectionHeader});
    if (item.subMenu != nullptr) flattenMenu(*item.subMenu, path + "/" + item.text, out);
  }
}
}  // namespace

void testR2OMenu() {
  std::fprintf(stderr, "[R2-O : clic droit (MO-MENU-01)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-MENU-01", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  m->showSpace(1);
  m->showSubTab(1, 0);
  m->refreshLayout();
  for (int i = 0; i < 4; ++i) m->refreshNow();
  ContinuousControl* prod = nullptr;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && prod == nullptr && k->boundId() == ParamId::WtX && c.isShowing()) prod = k;
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  walk(*m);
  std::vector<std::unique_ptr<ContinuousControl>> own;
  std::vector<ContinuousControl*> knobs;
  if (prod != nullptr) knobs.push_back(prod);
  for (Density d : {Density::XL, Density::S}) {
    auto k = std::make_unique<ContinuousControl>(m->context(), ParamId::WtX, Form::Rotary, d);
    host.addAndMakeVisible(*k);
    const auto cell = d == Density::XL ? tok::nexusXL : tok::nexusS;
    k->setBounds(10, 10, cell.w, cell.h);
    knobs.push_back(k.get());
    own.push_back(std::move(k));
  }
  const auto refresh = [&](ContinuousControl* k) {
    for (int i = 0; i < 4; ++i) m->refreshNow();
    k->tick();
  };
  int srcBad = 0, internalBad = 0, txBad = 0, effBad = 0, kbBad = 0, tx = 0;
  std::string first;
  for (auto* k : knobs) {
    refresh(k);
    // (a) toutes les sources, libellés d'interface, aucun nom interne de source
    std::vector<MenuItemO> items;
    flattenMenu(k->buildMenu(), "", items);
    int sources = 0;
    for (int src = 1; src < kNumModSources; ++src) {
      bool ok = false;
      for (const auto& it : items) ok = ok || (it.path == "/Modulate by" && it.text == modSourceLabel(static_cast<ModSource>(src)));
      sources += ok ? 1 : 0;
    }
    std::set<juce::String> unique;
    int choices = 0;
    for (const auto& item : items)
      if (item.path == "/Modulate by" && item.id != 0) {
        ++choices;
        unique.insert(item.text);
      }
    if (sources != kNumModSources - 1 || sources != 37 || choices != 37 || unique.size() != 37) {
      ++srcBad;
      if (first.empty()) first = "sources du menu " + std::to_string(sources);
    }
    for (const auto& it : items) {
      if (it.header) continue;  // en-tête : identité du paramètre, pas une source
      for (int src = 1; src < kNumModSources; ++src)
        if (it.text.contains(modSourceName(static_cast<ModSource>(src)))) {
          ++internalBad;
          if (first.empty()) first = std::string("nom interne dans le menu : ") + it.text.toStdString();
        }
    }
    // (b) une transaction par choix : ajouter, profondeur, inversion, suppression
    const auto choose = [&](const juce::String& pathEnd, const juce::String& text) {
      std::vector<MenuItemO> its;
      flattenMenu(k->buildMenu(), "", its);
      for (const auto& it : its)
        if (it.text == text && it.path.endsWith(pathEnd) && it.id > 0) {
          k->menuChosen(it.id);
          return true;
        }
      return false;
    };
    const auto step = [&](const juce::String& pathEnd, const juce::String& text, std::function<bool(const ModMatrixState&)> effect) {
      const auto before = p->currentMod();
      ++tx;
      if (!choose(pathEnd, text)) {
        ++txBad;
        if (first.empty()) first = "article absent : " + text.toStdString();
        return;
      }
      const auto after = p->currentMod();
      if (!effect(after)) {
        ++effBad;
        if (first.empty()) first = "effet absent : " + text.toStdString();
      }
      p->undo();
      if (!(p->currentMod() == before)) {
        ++txBad;
        if (first.empty()) first = "un Undo ne rend pas la matrice d'avant : " + text.toStdString();
      }
      p->redo();  // l'état choisi reste pour l'étape suivante
      refresh(k);
    };
    const auto routeOf = [](const ModMatrixState& s, ModSource src) -> const ModRoute* {
      for (const auto& r : s.routes)
        if (r.dest == ParamId::WtX && r.source == src) return &r;
      return nullptr;
    };
    step("/Modulate by", "LFO2", [&](const ModMatrixState& s) { auto* r = routeOf(s, ModSource::Lfo2); return r != nullptr && std::abs(r->depth - 0.25f) < 1e-6f; });
    const juce::String sub = juce::String("/LFO2  +25 %");
    step(sub, "Depth +50 %", [&](const ModMatrixState& s) { auto* r = routeOf(s, ModSource::Lfo2); return r != nullptr && std::abs(r->depth - 0.5f) < 1e-6f; });
    step("/LFO2  +50 %", "Invert", [&](const ModMatrixState& s) { auto* r = routeOf(s, ModSource::Lfo2); return r != nullptr && r->invert; });
    step("/LFO2  +50 %  (inverted)", "Remove", [&](const ModMatrixState& s) { return routeOf(s, ModSource::Lfo2) == nullptr; });
    // (c) Maj + F10 ouvre le menu
    const int opens = k->menuOpens();
    k->keyPressed(juce::KeyPress(juce::KeyPress::F10Key, juce::ModifierKeys::shiftModifier, 0));
    if (k->menuOpens() != opens + 1) ++kbBad;
  }
  juce::PopupMenu::dismissAllActiveMenus();
  // (d) un bouton non modulable n'a pas « Modulate by »
  int plain = 0, plainBad = 0;
  for (int i = 0; i < kNumParams && plain < 3; ++i) {
    const auto id = static_cast<ParamId>(i);
    if (paramSpec(id).type != ParamType::Float || paramModulatable(id)) continue;
    auto k = std::make_unique<ContinuousControl>(m->context(), id, Form::Rotary, Density::Micro);
    std::vector<MenuItemO> items;
    flattenMenu(k->buildMenu(), "", items);
    ++plain;
    for (const auto& it : items) plainBad += it.text == "Modulate by" ? 1 : 0;
  }
  own.clear();
  const bool ok = tensorMatrixChecks().menu && prod != nullptr && knobs.size() == 3 && srcBad == 0 && internalBad == 0 && tx == 12 && txBad == 0 && effBad == 0 && kbBad == 0 && plainBad == 0;
  TK_CHECK(ok);
  tk::result("MO-MENU-01", ok,
             "boutons : produit (ENGINES, Micro) %d, XL et S ; (a) menus sans toutes les sources %d, noms internes de source %d ; (b) %d choix (ajouter, profondeur, "
             "inverser, supprimer) : transaction absente ou multiple %d, effet absent %d ; (c) Maj + F10 sans menu %d ; (d) boutons non modulables %d, avec "
             "« Modulate by » %d%s%s",
             prod != nullptr ? 1 : 0, srcBad, internalBad, tx, txBad, effBad, kbBad, plain, plainBad, first.empty() ? "" : " ; premier : ", first.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-LIM-01 (O-1e) : compteur et limite de 64
// Mesure enregistrée le 2026-12-03 à 15 h 34 (O-MODULATION/README.md).
void testR2OLimit() {
  std::fprintf(stderr, "[R2-O : compteur et limite (MO-LIM-01)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-LIM-01", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  m->context().modRings = true;
  const auto page = [&](int tab) {
    m->showSpace(1);
    m->showSubTab(1, tab);
    m->refreshLayout();
    for (int i = 0; i < 4; ++i) m->refreshNow();
  };
  page(sbd::testsupport::soundTab(*m, "MATRIX"));
  const auto counter = [&]() -> ModLinksCounter* {
    ModLinksCounter* c = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& x) {
      if (auto* k = dynamic_cast<ModLinksCounter*>(&x); k != nullptr && x.isShowing()) c = k;
      for (auto* ch : x.getChildren()) walk(*ch);
    };
    walk(*m);
    return c;
  };
  // destinations modulables distinctes, source LFO1
  std::vector<ParamId> dests;
  for (int i = 0; i < kNumParams && static_cast<int>(dests.size()) < 70; ++i)
    if (paramModulatable(static_cast<ParamId>(i)) && static_cast<ParamId>(i) != ParamId::WtX) dests.push_back(static_cast<ParamId>(i));
  int filled = 0;
  const auto fillTo = [&](int n) {
    while (static_cast<int>(p->currentMod().routes.size()) < n && filled < static_cast<int>(dests.size())) {
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = dests[static_cast<size_t>(filled++)];
      r.depth = 0.1f;
      p->modAdd(r);
    }
  };
  int cntN = 0, cntBad = 0;
  std::string first;
  for (int n : {0, 5, 63, 64}) {
    fillTo(n);
    page(sbd::testsupport::soundTab(*m, "MATRIX"));
    auto* c = counter();
    auto* filter=c?c->findParentComponentOfClass<MatrixPage>():nullptr;
    juce::TextEditor* search=nullptr;
    if(filter)for(auto* child:filter->getChildren())if(auto* e=dynamic_cast<juce::TextEditor*>(child);e && e->isShowing())search=e;
    if(!search || !search->onTextChange)++cntBad;
    else {
      search->setText("no match U1",false);search->onTextChange();
      if(c->text()!="Links "+juce::String(n)+" / 64")++cntBad;
      search->setText("",false);search->onTextChange();
    }
    const int real = static_cast<int>(p->currentMod().routes.size());
    ++cntN;
    if (c == nullptr || real != n || c->text() != "Links " + juce::String(n) + " / 64") {
      ++cntBad;
      if (first.empty()) first = "compteur a " + std::to_string(n) + " : " + (c != nullptr ? c->text().toStdString() : std::string("absent"));
    }
  }
  // (b) à 64 : dépôt et menu refusés, message qui nomme la limite ; à 63 : le dépôt ajoute la 64e
  page(0);
  ContinuousControl* knob = nullptr;
  std::function<void(juce::Component&)> walk = [&](juce::Component& x) {
    if (auto* k = dynamic_cast<ContinuousControl*>(&x); k != nullptr && knob == nullptr && k->boundId() == ParamId::WtX && x.isShowing()) knob = k;
    for (auto* ch : x.getChildren()) walk(*ch);
  };
  walk(*m);
  int limBad = 0;
  if (knob == nullptr) {
    ++limBad;
    first = "bouton WT X absent";
  } else {
    const auto pos = m->getLocalArea(knob, knob->getLocalBounds()).getCentre();
    const auto before = p->currentMod();
    m->itemDropped(juce::DragAndDropTarget::SourceDetails(modDragDescription(ModSource::Lfo2), nullptr, pos));
    for (int i = 0; i < 2; ++i) m->refreshNow();
    const bool dropRefused = p->currentMod() == before && m->statusLabel().getText().contains("64");
    knob->tick();
    int byId = 0;
    std::function<void(const juce::PopupMenu&)> find = [&](const juce::PopupMenu& mm) {
      for (juce::PopupMenu::MenuItemIterator it(mm); it.next();) {
        if (it.getItem().text == "LFO3") byId = it.getItem().itemID;
        if (it.getItem().subMenu != nullptr) find(*it.getItem().subMenu);
      }
    };
    find(knob->buildMenu());
    if (byId > 0) knob->menuChosen(byId);
    for (int i = 0; i < 2; ++i) m->refreshNow();
    const bool menuRefused = byId > 0 && p->currentMod() == before && m->statusLabel().getText().contains("64");
    // à 63 : retirer une liaison, puis un dépôt ajoute la 64e
    p->modRemove(p->currentMod().routes.back().id);
    for (int i = 0; i < 4; ++i) m->refreshNow();
    m->itemDropped(juce::DragAndDropTarget::SourceDetails(modDragDescription(ModSource::Lfo2), nullptr, pos));
    const bool at63 = p->currentMod().routes.size() == 64;
    if (!dropRefused || !menuRefused || !at63) {
      ++limBad;
      if (first.empty())
        first = std::string("limite : depot refuse ") + (dropRefused ? "oui" : "non") + ", menu refuse " + (menuRefused ? "oui" : "non") + ", a 63 " + (at63 ? "oui" : "non") +
                " ; barre : " + m->statusLabel().getText().toStdString();
    }
  }
  const bool ok = cntN == 4 && cntBad == 0 && limBad == 0;
  TK_CHECK(ok);
  tk::result("MO-LIM-01", ok,
             "(a) compteur de la page MATRIX a 0, 5, 63 et 64 liaisons : %d mesures, ecarts %d ; (b) a 64 : depot et menu refuses avec un message qui nomme la "
             "limite, a 63 le depot ajoute la 64e : erreurs %d%s%s",
             cntN, cntBad, limBad, first.empty() ? "" : " ; premier : ", first.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-COST-01 (O-1f) : repeints au repos et coût de dessin
// Mesure enregistrée le 2026-12-03 à 15 h 38 (O-MODULATION/README.md) ; la clause GC-01 (c) est mesurée à la mise en service.
void testR2OCost() {
  std::fprintf(stderr, "[R2-O : repeints au repos et cout de dessin (MO-COST-01)]\n");
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("MO-COST-01", false, "editeur indisponible");
    return;
  }
  host.addAndMakeVisible(*m);
  m->setInspectorOpen(false);
  m->setBounds(0, 0, 1440, 900);
  auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
  const auto set = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  set(ParamId::FltWtType, 1.0f);
  for (ParamId mac : {ParamId::Macro1, ParamId::Macro2, ParamId::Macro3, ParamId::Macro4}) set(mac, 0.5f);
  int k = 0;
  for (ParamId d : {ParamId::WtX, ParamId::WtY, ParamId::Op1Ratio, ParamId::CrossMaster, ParamId::FltWtCutoff, ParamId::AmpAttack, ParamId::Lfo1Rate, ParamId::OutGain}) {
    ModRoute r;
    r.source = static_cast<ModSource>(static_cast<int>(ModSource::Macro1) + (k++ % 4));
    r.dest = d;
    r.depth = 0.2f;
    p->modAdd(r);
  }
  juce::AudioBuffer<float> buf(2, 256);
  const auto blocks = [&](int n) {
    for (int b = 0; b < n; ++b) {
      buf.clear();
      juce::MidiBuffer midi;
      p->processBlock(buf, midi);
      m->refreshNow();
    }
  };
  struct PageM {
    int space, tab;
    const char* name;
  };
  const PageM pages[5] = {{1, 0, "ENGINES"}, {1, 1, "CROSS"}, {1, 2, "PROCESS"}, {1, 3, "MODULATION"}, {0, 0, "PERFORMANCE"}};
  int restBad = 0;
  std::string rest, cost;
  for (const auto& pg : pages) {
    m->context().modRings = true;
    m->showSpace(pg.space);
    m->showSubTab(pg.space, pg.tab);
    m->refreshLayout();
    blocks(40);
    auto* view = m->currentView();
    const auto area = host.getLocalArea(view, view->getLocalBounds());
    int n = 0, animated = 0;
    if (peer != nullptr) {
      // écrans animés (règle de RM-COST-01, « hors écrans animés ») : bandes de repère des aperçus de LFO, et l'oscilloscope
      // du MONITOR de la PERFORMANCE, qui trace le signal de sortie (silence compris) ; la première mesure ne l'excluait
      // pas (clause écrite trop étroite, déclarée)
      std::vector<juce::Rectangle<int>> lfoAreas, scopeAreas;
      std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
        if (dynamic_cast<LfoScreen*>(&c) != nullptr && c.isShowing()) lfoAreas.push_back(host.getLocalArea(&c, c.getLocalBounds()));
        if (dynamic_cast<ScopeView*>(&c) != nullptr && c.isShowing()) scopeAreas.push_back(host.getLocalArea(&c, c.getLocalBounds()));
        for (auto* ch : c.getChildren()) walk(*ch);
      };
      walk(*m);
      peer->recordCalls = true;
      peer->calls.clear();
      blocks(60);
      for (const auto& c : peer->calls) {
        if (!c.intersects(area)) continue;
        bool band = false;
        for (const auto& la : lfoAreas) band = band || (la.contains(c) && c.getWidth() <= 5);
        bool scope = false;
        for (const auto& sa : scopeAreas) scope = scope || sa.contains(c);
        animated += (band || scope) ? 1 : 0;
        n += (band || scope) ? 0 : 1;
      }
      peer->recordCalls = false;
    }
    restBad += n != 0 ? 1 : 0;
    // coût : page entière avec et sans anneaux, médianes de 30 dessins
    const auto timePaint = [&] {
      juce::Image img(juce::Image::ARGB, std::max(1, view->getWidth()), std::max(1, view->getHeight()), true);
      std::vector<double> t;
      for (int i = 0; i < 32; ++i) {
        const auto t0 = std::chrono::steady_clock::now();
        {
          juce::Graphics g(img);
          view->paintEntireComponent(g, true);
        }
        if (i >= 2) t.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
      }
      std::sort(t.begin(), t.end());
      return t[t.size() / 2];
    };
    const double with = timePaint();
    m->context().modRings = false;
    for (int i = 0; i < 4; ++i) m->refreshNow();
    const double without = timePaint();
    char line[160];
    std::snprintf(line, sizeof line, "%s%s %d (ecrans animes %d)", rest.empty() ? "" : ", ", pg.name, n, animated);
    rest += line;
    std::snprintf(line, sizeof line, "%s%s %.2f / %.2f ms", cost.empty() ? "" : ", ", pg.name, with, without);
    cost += line;
  }
  const bool ok = peer != nullptr && restBad == 0;
  TK_CHECK(ok);
  tk::result("MO-COST-01", ok,
             "(a) repeints au repos (interrupteur allume, liaisons depuis les macros, 60 rafraichissements, hors ecrans animes) : %s ; (b) cout de dessin "
             "publie, mediane avec / sans anneaux : %s ; (c) GC-01 (ENG-2, GS-05, GS-06) : a la mise en service",
             rest.c_str(), cost.c_str());
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ MO-ALT-01 et MO-POL-01 (O-1i) : gestes de Serum
// Mesures enregistrées le 2026-12-03 à 16 h 31 (O-MODULATION/README.md, O-1i), avant tout code et toute mesure, après
// les réponses du propriétaire (Alt + glisser sur un bouton modulé ; Maj + Alt + clic et clic droit Unipolar / Bipolar).
namespace {
juce::MouseEvent mouseMods(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool dragged, int mods) {
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | mods), 0.0f, 0.0f,
                          0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, 1, dragged);
}
constexpr int kAlt = juce::ModifierKeys::altModifier, kShift = juce::ModifierKeys::shiftModifier;

struct RigO {  // processeur, éditeur (interrupteur du lot allumé), page ENGINES ; boutons autonomes des trois tailles
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  std::vector<std::unique_ptr<ContinuousControl>> own;
  // The compact FM/CROSS NetworkView remains covered as an isolated legacy component.
  // The current SOUND DESIGN FM panel has its own integration tests (FmInteractionTests.h).
  std::unique_ptr<NetworkView> legacyNetwork;
  bool open() {
    p->prepareToPlay(48000.0, 256);
    // Adaptation declaree (decision du proprietaire du 2026-12-08, potards OFF verrouilles) : avec la table Saw par
    // defaut, WT X et WT Y sont OFF donc verrouilles ; les gestes de modulation se verifient sur une table dont les
    // axes X et Y sont disponibles (Harmonic). Criteres inchanges.
    TK_CHECK(p->setBank("factory:harmonic"));
    host.setBounds(0, 0, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorAndMakeActive());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return false;
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    m->setBounds(0, 0, 1440, 900);
    m->context().modRings = true;
    m->showSpace(1);
    m->showSubTab(1, 0);
    m->refreshLayout();
    for (int i = 0; i < 4; ++i) m->refreshNow();
    return true;
  }
  ~RigO() {
    legacyNetwork.reset();  // its UiContext belongs to the editor: destroy the fixture first
    own.clear();
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  void refreshNow() {
    m->refreshNow();
    if (legacyNetwork != nullptr) {
      if (m->space() != 1) legacyNetwork->setVisible(false);
      legacyNetwork->refresh();  // model changes, Undo and automation use the same production reader
    }
  }
  NetworkView* showLegacyNetwork() {
    if (legacyNetwork == nullptr) {
      legacyNetwork = std::make_unique<NetworkView>(m->context());
      legacyNetwork->setComponentID("test.legacy-network-view");
      legacyNetwork->setTitle("Legacy NetworkView fixture (FM / CROSS)");
      day::enable(*legacyNetwork);
      host.addChildComponent(*legacyNetwork);
    }
    // Independent, explicitly named component fixture; never reported as the new FM page.
    legacyNetwork->setBounds(16, 120, std::min(780, host.getWidth() - 32), 246);
    legacyNetwork->setVisible(true);
    legacyNetwork->toFront(false);
    legacyNetwork->refresh();
    return legacyNetwork.get();
  }
  juce::RangedAudioParameter* param(ParamId id) { return dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)]); }
  void set(ParamId id, float v) { param(id)->setValueNotifyingHost(param(id)->convertTo0to1(v)); }
  float value(ParamId id) { return param(id)->convertFrom0to1(param(id)->getValue()); }
  ContinuousControl* product(ParamId id) {
    ContinuousControl* f = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && f == nullptr && k->boundId() == id && k->form() == Form::Rotary && c.isShowing()) f = k;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*m);
    return f;
  }
  ContinuousControl* sheet(ParamId id, Density d) {
    auto k = std::make_unique<ContinuousControl>(m->context(), id, Form::Rotary, d);
    host.addAndMakeVisible(*k);
    const auto cell = d == Density::XL ? tok::nexusXL : (d == Density::Micro ? tok::nexusMicro : tok::nexusS);
    k->setBounds(10, 10, cell.w, cell.h);
    k->toFront(false);
    k->tick();
    own.push_back(std::move(k));
    return own.back().get();
  }
  void refresh(ContinuousControl* k) {
    for (int i = 0; i < 4; ++i) m->refreshNow();
    k->tick();
  }
  void blocks(int n, int bend = -1) {  // blocs audio sans note ; pitch bend brut (0 à 16383) au premier bloc si demandé
    juce::AudioBuffer<float> buf(2, 256);
    for (int b = 0; b < n; ++b) {
      juce::MidiBuffer midi;
      if (b == 0 && bend >= 0) midi.addEvent(juce::MidiMessage::pitchWheel(1, bend), 0);
      buf.clear();
      p->processBlock(buf, midi);
    }
  }
};
// copie de la première liaison vers dest (currentMod() rend un temporaire : un pointeur vers lui pendrait)
std::optional<ModRoute> routeTo(const ModMatrixState& s, ParamId dest) {
  for (const auto& r : s.routes)
    if (r.dest == dest) return r;
  return std::nullopt;
}
}  // namespace

void testR2OAlt() {
  std::fprintf(stderr, "[R2-O : Alt + glisser (MO-ALT-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-ALT-01", false, "editeur indisponible");
    return;
  }
  o.set(ParamId::WtX, 0.35f);
  ModRoute r0;
  r0.source = ModSource::Macro1;
  r0.dest = ParamId::WtX;
  r0.depth = 0.25f;
  o.p->modAdd(r0);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<ContinuousControl*> knobs;
  if (auto* k = o.product(ParamId::WtX)) knobs.push_back(k);
  const bool prod = !knobs.empty();
  knobs.push_back(o.sheet(ParamId::WtX, Density::XL));
  knobs.push_back(o.sheet(ParamId::WtX, Density::S));
  auto* hp = o.param(ParamId::WtX);
  GestO gest;
  hp->addListener(&gest);
  const auto depthNow = [&] {
    const auto r = routeTo(o.p->currentMod(), ParamId::WtX);
    return r ? r->depth : -9.0f;
  };
  int cases = 0, liveBad = 0, txBad = 0, undoBad = 0, gestBad = 0, baseBad = 0, clickBad = 0, plainBad = 0, plainN = 0;
  double worst = 0.0;
  std::string first;
  for (auto* k : knobs)
    for (bool fine : {false, true}) {
      o.refresh(k);
      const auto before = o.p->currentMod();
      const float base = o.value(ParamId::WtX);
      const float d0 = depthNow();
      const auto c = k->knobBox().getCentre();
      ++cases;
      if (k->ringAt(c) >= 0) {
        ++txBad;
        if (first.empty()) first = "centre du bouton pris pour un anneau";
        continue;
      }
      gest.n = 0;
      // (a) Alt + glisser hors anneau : profondeur de la première liaison, dans le geste de la matrice ; (c) Maj pris
      // pendant le glisser (Maj + Alt à l'appui bascule la polarité : MO-POL-01). Geste fin (banc précisé avec O-1j,
      // GEST-FINE-01) : 44 px au rythme normal, Maj pris à l'événement suivant (le déplacement jusqu'à lui compte au rythme
      // d'avant, aucun saut), puis 44 px au rythme fin
      k->mouseDown(mouseMods(*k, c, c, false, kAlt));
      const double px = 1.0 / tok::dragPixelsFull, fpx = px * tok::fineFactor;
      struct StepA {
        float y;
        int mods;
        double want;
      };
      const std::vector<StepA> steps = fine ? std::vector<StepA>{{-44.0f, kAlt, 44.0 * px}, {-66.0f, kAlt | kShift, 66.0 * px}, {-110.0f, kAlt | kShift, 66.0 * px + 44.0 * fpx}}
                                            : std::vector<StepA>{{-44.0f, kAlt, 44.0 * px}, {-88.0f, kAlt, 88.0 * px}};
      for (const auto& st : steps) {
        k->mouseDrag(mouseMods(*k, c + juce::Point<float>(0.0f, st.y), c, true, st.mods));
        if (std::abs(depthNow() - juce::jlimit(-1.0f, 1.0f, d0 + static_cast<float>(st.want))) > 1e-3 || k->heldRing() != 0) ++liveBad;
      }
      k->mouseUp(mouseMods(*k, c + juce::Point<float>(0.0f, steps.back().y), c, true, steps.back().mods));
      const float want = juce::jlimit(-1.0f, 1.0f, d0 + static_cast<float>(steps.back().want));
      const double err = std::abs(depthNow() - want);
      worst = std::max(worst, err);
      if (err > 1e-3) {
        ++txBad;
        if (first.empty()) first = "profondeur " + std::to_string(depthNow()) + " au lieu de " + std::to_string(want);
      }
      if (gest.n != 0) ++gestBad;  // (b)
      if (std::abs(o.value(ParamId::WtX) - base) > 1e-6f) ++baseBad;
      o.p->undo();  // un seul Undo rend la matrice d'avant le geste
      if (!(o.p->currentMod() == before)) {
        ++undoBad;
        if (first.empty()) first = "un Undo ne rend pas la matrice d'avant le geste";
      }
      if (std::abs(o.value(ParamId::WtX) - base) > 1e-6f) ++baseBad;
    }
  // (d) Alt + clic sans mouvement sur un bouton modulé : matrice et valeur inchangées, aucune transaction (une transaction
  // annulée juste avant laisse un Redo possible, qu'une nouvelle transaction effacerait)
  for (auto* k : knobs) {
    ModRoute extra;
    extra.source = ModSource::Macro2;
    extra.dest = ParamId::WtY;
    extra.depth = 0.1f;
    o.p->modAdd(extra);
    o.p->undo();
    o.refresh(k);
    const auto before = o.p->currentMod();
    const float base = o.value(ParamId::WtX);
    const auto c = k->knobBox().getCentre();
    gest.n = 0;
    k->mouseDown(mouseMods(*k, c, c, false, kAlt));
    k->mouseUp(mouseMods(*k, c, c, false, kAlt));
    if (!(o.p->currentMod() == before) || std::abs(o.value(ParamId::WtX) - base) > 1e-6f || !o.p->canRedo() || gest.n != 0) {
      ++clickBad;
      if (first.empty()) first = "Alt + clic sur un bouton module a change quelque chose";
    }
  }
  hp->removeListener(&gest);
  // (e) bouton sans modulation : Alt + clic remet la valeur par défaut (WT Y, défaut 0)
  for (Density d : {Density::XL, Density::S, Density::Micro}) {
    o.set(ParamId::WtY, 0.6f);
    auto* k = o.sheet(ParamId::WtY, d);
    o.refresh(k);
    const auto c = k->knobBox().getCentre();
    ++plainN;
    k->mouseDown(mouseMods(*k, c, c, false, kAlt));
    k->mouseUp(mouseMods(*k, c, c, false, kAlt));
    if (std::abs(o.value(ParamId::WtY) - paramSpec(ParamId::WtY).defaultValue) > 1e-5f) {
      ++plainBad;
      if (first.empty()) first = "Alt + clic sans modulation : WT Y " + std::to_string(o.value(ParamId::WtY));
    }
  }
  const bool ok = prod && cases == 6 && liveBad == 0 && txBad == 0 && undoBad == 0 && gestBad == 0 && baseBad == 0 && clickBad == 0 && plainN == 3 && plainBad == 0;
  TK_CHECK(ok);
  tk::result("MO-ALT-01", ok,
             "bouton du produit (ENGINES, Micro) %d, boutons XL et S ; %d gestes Alt + glisser (normal, et fin avec Maj pris en cours de glisser, sans saut) : (a) profondeur "
             "de la premiere liaison qui ne suit pas la souris %d, apres le geste hors tolerance %d (pire %.1e <= 1e-3), un Undo ne rendant pas la matrice "
             "d'avant %d ; (b) gestes hote sur WT X %d, valeur de base changee %d ; (d) Alt + clic sans mouvement qui change quelque chose %d / %d ; (e) "
             "bouton sans modulation : Alt + clic sans retour au defaut %d / %d%s%s",
             prod ? 1 : 0, cases, liveBad, txBad, worst, undoBad, gestBad, baseBad, clickBad, static_cast<int>(knobs.size()), plainBad, plainN,
             first.empty() ? "" : " ; premier : ", first.c_str());
}

namespace {
struct MenuItemP {
  int id;
  juce::String text, path;
  bool ticked;
};
void flattenTicked(const juce::PopupMenu& m, const juce::String& path, std::vector<MenuItemP>& out) {
  for (juce::PopupMenu::MenuItemIterator it(m); it.next();) {
    const auto& item = it.getItem();
    out.push_back({item.itemID, item.text, path, item.isTicked});
    if (item.subMenu != nullptr) flattenTicked(*item.subMenu, path + "/" + item.text, out);
  }
}
// pixels de la couleur col sur le cercle, limités au balayage du bouton (le libellé, sous le bouton, est hors balayage) ;
// angle extrême du côté de dir (+1 : sens horaire)
int scanSweep(const juce::Image& img, juce::Point<float> c, float r, juce::Colour col, int dir, double& far) {
  int n = 0;
  far = std::nan("");
  for (double a = kA0 - 0.12; a <= kA1 + 0.12; a += 0.002) {
    const int x = static_cast<int>(std::floor(c.x + r * static_cast<float>(std::sin(a)))), y = static_cast<int>(std::floor(c.y - r * static_cast<float>(std::cos(a))));
    if (x < 0 || y < 0 || x >= img.getWidth() || y >= img.getHeight()) continue;
    if (!nearCol(img.getPixelAt(x, y), col)) continue;
    ++n;
    if (std::isnan(far) || (dir > 0 ? a > far : a < far)) far = a;
  }
  return n;
}
}  // namespace

void testR2OPolarity() {
  std::fprintf(stderr, "[R2-O : unipolaire / bipolaire (MO-POL-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-POL-01", false, "editeur indisponible");
    return;
  }
  DisplayPrefs::setReactive(false);  // repère Effective éteint (comme MO-RING-01) : il masquerait un bout de l'anneau
  o.set(ParamId::WtX, 0.35f);
  o.set(ParamId::WtY, 0.5f);
  o.set(ParamId::Macro1, 0.0f);
  struct Case {
    ModSource src;
    ParamId dest;
    float depth;
  };
  const Case cases[2] = {{ModSource::Macro1, ParamId::WtX, 0.25f}, {ModSource::PitchBend, ParamId::WtY, 0.20f}};
  for (const auto& cs : cases) {
    ModRoute r;
    r.source = cs.src;
    r.dest = cs.dest;
    r.depth = cs.depth;
    o.p->modAdd(r);
  }
  o.blocks(4);
  // codage déclaré (README, O-1i) : mode naturel = Centered ; l'autre = Free, décalage +1 (source bipolaire) ou -0,5
  const auto coded = [](const ModRoute& r, bool bipolar) {
    const bool bipSrc = modSourceBipolar(r.source);
    if (bipolar == bipSrc) return r.polarity == ModPolarity::Centered;
    return r.polarity == ModPolarity::Free && std::abs(r.offset - (bipSrc ? 1.0f : -0.5f)) < 1e-6f;
  };
  const auto sameElse = [](const ModRoute& a, const ModRoute& b) {  // tout sauf polarité et décalage
    return a.id == b.id && a.source == b.source && a.dest == b.dest && a.depth == b.depth && a.curve == b.curve && a.invert == b.invert && a.via == b.via &&
           a.viaAmount == b.viaAmount && a.smoothMs == b.smoothMs && a.rate == b.rate && a.enabled == b.enabled;
  };
  int gestN = 0, gestBad = 0, menuN = 0, menuBad = 0, effN = 0, effBad = 0, ringN = 0, ringBad = 0, sideBad = 0;
  double effWorst = 0.0, ringWorst = 0.0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  // (a) Maj + Alt + clic, puis clic droit, sur un bouton de chaque liaison (produit si présent, sinon S autonome)
  for (const auto& cs : cases) {
    ContinuousControl* k = o.product(cs.dest);
    if (k == nullptr) k = o.sheet(cs.dest, Density::S);
    const bool natBip = modSourceBipolar(cs.src);
    const float base = o.value(cs.dest);
    for (int click = 0; click < 2; ++click) {  // aller (mode naturel -> l'autre) puis retour
      o.refresh(k);
      const auto before = o.p->currentMod();
      const ModRoute r0 = *routeTo(before, cs.dest);
      const bool wantBip = click == 0 ? !natBip : natBip;
      const auto c = k->knobBox().getCentre();
      ++gestN;
      k->mouseDown(mouseMods(*k, c, c, false, kAlt | kShift));
      k->mouseUp(mouseMods(*k, c, c, false, kAlt | kShift));
      const auto r1 = routeTo(o.p->currentMod(), cs.dest);
      bool ok1 = r1 && coded(*r1, wantBip) && sameElse(*r1, r0) && std::abs(o.value(cs.dest) - base) < 1e-6f;
      if (click == 0) {  // une transaction : un Undo rend la liaison d'avant ; Redo la remet
        o.p->undo();
        ok1 = ok1 && o.p->currentMod() == before;
        o.p->redo();
        const auto r2 = routeTo(o.p->currentMod(), cs.dest);
        ok1 = ok1 && r2 && coded(*r2, wantBip);
      } else {
        ok1 = ok1 && r1->polarity == ModPolarity::Centered && r1->offset == 0.0f;  // retour exact au mode naturel
      }
      if (!ok1) {
        ++gestBad;
        fail(std::string("Maj + Alt + clic, ") + modSourceLabel(cs.src) + " (clic " + std::to_string(click + 1) + ")");
      }
    }
    // clic droit : « Unipolar » et « Bipolar », le mode actuel coché ; l'autre choix = le même changement, une transaction ;
    // le choix déjà coché : aucune transaction
    for (int pass = 0; pass < 2; ++pass) {
      o.refresh(k);
      std::vector<MenuItemP> items;
      flattenTicked(k->buildMenu(), "", items);
      const MenuItemP *uni = nullptr, *bi = nullptr;
      for (const auto& it : items)
        if (it.path.startsWith(juce::String("/") + modSourceLabel(cs.src))) {
          if (it.text == "Unipolar") uni = &it;
          if (it.text == "Bipolar") bi = &it;
        }
      ++menuN;
      const auto before = o.p->currentMod();
      const ModRoute r0 = *routeTo(before, cs.dest);
      const bool isBip = coded(r0, true);
      if (uni == nullptr || bi == nullptr || uni->ticked == bi->ticked || bi->ticked != isBip) {
        ++menuBad;
        fail(std::string("menu sans Unipolar / Bipolar coche juste, ") + modSourceLabel(cs.src));
        continue;
      }
      // choix déjà coché : aucune transaction (un Redo préparé reste possible)
      ModRoute extra;
      extra.source = ModSource::Macro4;
      extra.dest = ParamId::CrossMaster;
      extra.depth = 0.1f;
      o.p->modAdd(extra);
      o.p->undo();
      k->menuChosen(isBip ? bi->id : uni->id);
      bool okm = o.p->currentMod() == before && o.p->canRedo();
      // l'autre choix : le changement codé, une transaction
      o.refresh(k);
      k->menuChosen(isBip ? uni->id : bi->id);
      const auto r1 = routeTo(o.p->currentMod(), cs.dest);
      okm = okm && r1 && coded(*r1, !isBip) && sameElse(*r1, r0);
      o.p->undo();
      okm = okm && o.p->currentMod() == before;
      if (pass == 0) o.p->redo();  // second passage depuis l'autre mode
      if (!okm) {
        ++menuBad;
        fail(std::string("choix du menu, ") + modSourceLabel(cs.src) + " (passage " + std::to_string(pass + 1) + ")");
      }
    }
  }
  // (b) effet dans le moteur et (c) anneaux : chaque liaison, chaque mode, la source aux deux extrêmes
  auto& tel = o.p->telemetry();
  for (const auto& cs : cases) {
    const bool bipSrc = modSourceBipolar(cs.src);
    const float base = o.value(cs.dest);
    auto* hp = o.param(cs.dest);
    for (bool bipolar : {false, true}) {
      ModRoute r = *routeTo(o.p->currentMod(), cs.dest);
      r.polarity = bipolar == bipSrc ? ModPolarity::Centered : ModPolarity::Free;
      r.offset = bipolar == bipSrc ? 0.0f : (bipSrc ? 1.0f : -0.5f);
      o.p->modUpdate(r);
      float eff[2] = {0.0f, 0.0f};
      for (int at = 0; at < 2; ++at) {  // 0 : source au minimum, 1 : au maximum
        if (cs.src == ModSource::Macro1) {
          o.set(ParamId::Macro1, at == 0 ? 0.0f : 1.0f);
          o.blocks(40);
        } else {
          o.blocks(40, at == 0 ? 0 : 16383);
        }
        const float s = tel.sources[static_cast<size_t>(cs.src)].load();
        eff[at] = tel.effective[static_cast<size_t>(idx(cs.dest))].load();
        // définition (README, O-1i), écrite sans le code du moteur : position u de la source dans sa plage, étendue 2
        // (source bipolaire) ou 1 (unipolaire) ; Unipolar : de la base ; Bipolar : centrée sur la base
        const double u = bipSrc ? 0.5 * (s + 1.0) : s;
        const double f = (bipSrc ? 2.0 : 1.0) * (u - (bipolar ? 0.5 : 0.0));
        const float want = modReach(cs.dest, base, static_cast<float>(f * cs.depth));
        const double e = std::abs(hp->convertTo0to1(eff[at]) - hp->convertTo0to1(want));
        effWorst = std::max(effWorst, e);
        ++effN;
        if (!(e <= 1e-3) || tel.modulated[static_cast<size_t>(idx(cs.dest))].load() == 0) {
          ++effBad;
          fail(std::string("Effective, ") + modSourceLabel(cs.src) + (bipolar ? " Bipolar" : " Unipolar") + (at ? " max" : " min") + " : " +
               std::to_string(eff[at]) + " au lieu de " + std::to_string(want));
        }
      }
      // (c) anneau : ses deux bouts aux valeurs atteintes aux deux extrêmes, point au bout de la source au maximum
      const float aBase = sbd::r2::nexusAngle(hp->convertTo0to1(base));
      const float aLo = sbd::r2::nexusAngle(hp->convertTo0to1(std::min(eff[0], eff[1]))), aHi = sbd::r2::nexusAngle(hp->convertTo0to1(std::max(eff[0], eff[1])));
      const bool dotHigh = eff[1] >= eff[0];
      std::vector<ContinuousControl*> knobs;
      if (auto* k = o.product(cs.dest)) knobs.push_back(k);
      for (Density d : {Density::XL, Density::S, Density::Micro}) knobs.push_back(o.sheet(cs.dest, d));
      for (auto* k : knobs) {
        o.refresh(k);
        const auto img = k->createComponentSnapshot(k->getLocalBounds(), true, 1.0f);
        const auto size = k->density() == Density::XL ? sbd::r2::NexusSize::XL : (k->density() == Density::Micro ? sbd::r2::NexusSize::Micro : sbd::r2::NexusSize::S);
        const auto rg = sbd::r2::nexusRingGeo(k->knobBox(), size, 0);
        const auto col = day::active(*k) ? day::modulation : tok::modRing;  // DA-05 / O-1k
        double cw = 0.0, ccw = 0.0;
        const int n = scanSweep(img, rg.centre, rg.radius, col, 1, cw) + scanSweep(img, rg.centre, rg.radius, col, -1, ccw);
        const double dotA = static_cast<double>(rg.dot) / rg.radius;
        const double hiEnd = dotHigh ? cw - dotA : cw, loEnd = dotHigh ? ccw : ccw + dotA;
        const double err = n > 0 ? rg.radius * std::max(std::abs(hiEnd - aHi), std::abs(loEnd - aLo)) : 1e9;
        ringWorst = std::max(ringWorst, err);
        ++ringN;
        if (!(err <= 1.0)) {
          ++ringBad;
          fail(std::string("anneau, ") + modSourceLabel(cs.src) + (bipolar ? " Bipolar" : " Unipolar") + " (taille " + std::to_string(static_cast<int>(k->density())) +
               ", ecart " + std::to_string(err) + " px)");
        }
        // en Bipolar : anneau des deux côtés de la base (au moins 1 px de chaque côté)
        if (bipolar && n > 0 && !(rg.radius * (aBase - loEnd) >= 1.0 && rg.radius * (hiEnd - aBase) >= 1.0)) {
          ++sideBad;
          fail(std::string("anneau Bipolar d'un seul cote, ") + modSourceLabel(cs.src));
        }
      }
    }
  }
  DisplayPrefs::setReactive(true);
  const bool ok = tensorMatrixChecks().polarity && gestN == 4 && gestBad == 0 && menuN == 4 && menuBad == 0 && effN == 8 && effBad == 0 && ringN >= 12 && ringBad == 0 && sideBad == 0;
  TK_CHECK(ok);
  tk::result("MO-POL-01", ok,
             "(a) Maj + Alt + clic, Macro 1 et Pitch Bend, aller et retour : %d clics, erreurs %d (codage, une transaction, reste de la liaison et base "
             "inchanges) ; clic droit Unipolar / Bipolar : %d menus, erreurs %d (mode coche, autre choix = une transaction, choix coche = aucune) ; (b) "
             "Effective aux deux extremes, deux modes : %d mesures, hors tolerance %d (pire %.1e <= 1e-3) ; (c) anneau aux deux bouts : %d images, hors "
             "tolerance %d (pire %.2f px <= 1), Bipolar d'un seul cote %d%s%s",
             gestN, gestBad, menuN, menuBad, effN, effBad, effWorst, ringN, ringBad, ringWorst, sideBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ GEST-FINE-01 (O-1j) : Maj pris en cours de geste
// Mesure enregistrée le 2026-12-03 à 16 h 59 (O-MODULATION/README.md, O-1j), avant tout code. Glisser vers le haut :
// 30 px au rythme normal, Maj pris à l'événement suivant (+10 px : comptés au rythme d'avant, aucun saut), 40 px au
// rythme fin, Maj lâché à l'événement suivant (+10 px : rythme fin d'avant), 30 px au rythme normal. Pas de chaque
// commande : bouton 1 / 220 par pixel, case de valeur 1 / 160, PLASMA 1 / hauteur du canal, anneau 1 / 220 (profondeur).
void testGestFine() {
  std::fprintf(stderr, "[O-1j : Maj pris en cours de geste (GEST-FINE-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("GEST-FINE-01", false, "editeur indisponible");
    return;
  }
  o.set(ParamId::WtX, 0.2f);
  o.set(ParamId::WtY, 0.35f);
  ModRoute r0;
  r0.source = ModSource::Macro1;
  r0.dest = ParamId::WtY;
  r0.depth = 0.2f;
  o.p->modAdd(r0);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* hx = o.param(ParamId::WtX);
  const double f = tok::fineFactor;
  struct Seg {
    float dy;   // déplacement de l'événement (px, vers le haut négatif)
    bool shift;  // Maj porté par l'événement
  };
  const Seg segs[5] = {{-30.0f, false}, {-10.0f, true}, {-40.0f, true}, {-10.0f, false}, {-30.0f, false}};
  // rythme appliqué au déplacement de chaque événement : celui d'avant l'événement (aucun saut au changement)
  const bool rateFine[5] = {false, false, true, true, false};
  int subjects = 0, bad = 0;
  double worst = 0.0;
  std::string first, names;
  const auto run = [&](const char* name, juce::Component& c, juce::Point<float> p0, int downMods, double perPx, double scale, const std::function<double()>& read) {
    ++subjects;
    names += (names.empty() ? "" : ", ") + std::string(name);
    auto* mc = &c;
    mc->mouseDown(mouseMods(c, p0, p0, false, downMods));
    double want = read();  // valeur après l'appui (PLASMA : position absolue du clic)
    juce::Point<float> p = p0;
    bool okc = true;
    for (int i = 0; i < 5; ++i) {
      p += juce::Point<float>(0.0f, static_cast<float>(segs[i].dy * scale));
      mc->mouseDrag(mouseMods(c, p, p0, true, (downMods & kAlt) | (segs[i].shift ? kShift : 0)));
      want += -segs[i].dy * scale * perPx * (rateFine[i] ? f : 1.0);
      const double got = read();
      const double e = std::abs(got - want);
      worst = std::max(worst, e);
      if (!(e <= 1e-4) || got <= 1e-3 || got >= 0.999) {
        okc = false;
        if (first.empty()) first = std::string(name) + " : evenement " + std::to_string(i + 1) + ", " + std::to_string(got) + " au lieu de " + std::to_string(want);
      }
    }
    mc->mouseUp(mouseMods(c, p, p0, true, downMods & kAlt));
    if (!okc) ++bad;
  };
  // bouton NEXUS du produit (ENGINES, Micro), WT X
  if (auto* k = o.product(ParamId::WtX)) {
    o.refresh(k);
    run("bouton (produit)", *k, k->knobBox().getCentre(), 0, 1.0 / tok::dragPixelsFull, 1.0, [&] { return static_cast<double>(hx->getValue()); });
    o.p->undo();
  }
  // curseur PLASMA vertical, WT X (taille de PERFORMANCE) : clic au bas du canal, pas réduit si le canal est court
  {
    auto pl = std::make_unique<ContinuousControl>(o.m->context(), ParamId::WtX, Form::LinearV, Density::S);
    o.host.addAndMakeVisible(*pl);
    pl->setBounds(340, 60, 96, 150);
    pl->toFront(false);
    pl->tick();
    const auto ch = pl->channelBox();
    const double h = std::max(20.0, static_cast<double>(ch.getHeight()));
    const double sc = std::min(1.0, 0.55 * h / 75.0);  // 75 px au rythme normal en tout : au plus 55 % du canal
    run("PLASMA", *pl, {ch.getCentreX(), ch.getBottom() - 0.2f * ch.getHeight()}, 0, 1.0 / h, sc, [&] { return static_cast<double>(hx->getValue()); });
    o.p->undo();
    o.own.push_back(std::move(pl));
  }
  // case de valeur, WT X
  {
    o.set(ParamId::WtX, 0.2f);
    auto vf = std::make_unique<ValueField>(o.m->context(), ParamId::WtX, "X", sbd::r2::Domain::Wt);
    o.host.addAndMakeVisible(*vf);
    vf->setBounds(10, 300, 176, 24);
    run("case de valeur", *vf, {100.0f, 12.0f}, 0, 1.0 / 160.0, 1.0, [&] { return static_cast<double>(hx->getValue()); });
    o.p->undo();
  }
  // anneau : Alt + glisser sur un bouton modulé (WT Y, Macro 1 à 20 %), profondeur de la liaison
  {
    auto* k = o.sheet(ParamId::WtY, Density::S);
    o.refresh(k);
    run("anneau (Alt + glisser)", *k, k->knobBox().getCentre(), kAlt, 1.0 / tok::dragPixelsFull, 1.0, [&] {
      const auto r = routeTo(o.p->currentMod(), ParamId::WtY);
      return r ? static_cast<double>(r->depth) : -9.0;
    });
    o.p->undo();
  }
  const bool ok = subjects == 4 && bad == 0;
  TK_CHECK(ok);
  tk::result("GEST-FINE-01", ok,
             "Maj pris puis lache en cours de glisser (%s) : %d commandes, en ecart %d (pire %.1e <= 1e-4 : aucun saut au changement, rythme fin "
             "x%.1f entre les deux)%s%s",
             names.c_str(), subjects, bad, worst, f, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ O-2 : maquette de la page MATRIX (projet, captures seules)
// Disposition recommandée du cahier des charges (§8) : cinquième onglet du SOUND DESIGN, tableau à gauche, réseau à
// droite. Vrais éléments du produit : barre et onglets (TabStrip), plaques (Plate), réseau NEURAL de la matrice (vue
// d'ENGINEERING, liaison choisie allumée), couleurs des sources, courbes du moteur. Le tableau est dessiné pour la
// maquette ; les textes de destination sont écrits à la main (page › module › commande).
void captureR2O2Mock(const juce::File& out) {
  RigO o;
  if (!o.open()) return;
  struct L {
    ModSource s;
    ParamId d;
    float depth;
    ModCurve c;
    bool other;  // mode autre que le mode naturel de la source
    ModSource via;
    float viaAmt;
    const char* dest;
  };
  const L ls[] = {
      {ModSource::Lfo1, ParamId::WtX, 0.25f, ModCurve::Linear, false, ModSource::None, 1.0f, "ENGINES \xe2\x80\xba WT \xe2\x80\xba X"},
      {ModSource::EnvAux1, ParamId::CrossMaster, -0.40f, ModCurve::Exponential, false, ModSource::None, 1.0f, "CROSS \xe2\x80\xba Master"},
      {ModSource::Lfo2, ParamId::WtY, 0.20f, ModCurve::SCurve, false, ModSource::ModWheel, 1.0f, "ENGINES \xe2\x80\xba WT \xe2\x80\xba Y"},
      {ModSource::Macro1, ParamId::Op1Ratio, 0.25f, ModCurve::Linear, false, ModSource::None, 1.0f, "ENGINES \xe2\x80\xba FM \xe2\x80\xba OP1 Ratio"},
      {ModSource::Velocity, ParamId::AmpAttack, -0.10f, ModCurve::Logarithmic, false, ModSource::None, 1.0f, "MODULATION \xe2\x80\xba ENV Amp \xe2\x80\xba Attack"},
      {ModSource::RandomHold, ParamId::Op2Level, 0.50f, ModCurve::Stepped, false, ModSource::None, 1.0f, "ENGINES \xe2\x80\xba FM \xe2\x80\xba OP2 Level"},
      {ModSource::Chaos, ParamId::WtLevel, -0.30f, ModCurve::Linear, true, ModSource::None, 1.0f, "ENGINES \xe2\x80\xba WT \xe2\x80\xba Level"},
      {ModSource::ModWheel, ParamId::Lfo1Rate, 0.35f, ModCurve::Linear, false, ModSource::None, 1.0f, "MODULATION \xe2\x80\xba LFO1 \xe2\x80\xba Rate"},
      {ModSource::Follower1, ParamId::FltWtCutoff, 0.30f, ModCurve::Linear, true, ModSource::Macro2, 0.5f, "PROCESS \xe2\x80\xba FLT \xe2\x80\xba Cutoff"},
      {ModSource::PitchBend, ParamId::Op1Pan, 0.30f, ModCurve::Linear, false, ModSource::None, 1.0f, "ENGINES \xe2\x80\xba FM \xe2\x80\xba OP1 Pan"},
  };
  for (const auto& l : ls) {
    ModRoute r;
    r.source = l.s;
    r.dest = l.d;
    r.depth = l.depth;
    r.curve = l.c;
    r.via = l.via;
    r.viaAmount = l.viaAmt;
    if (l.other) r = modWithSpan(r, !modSourceBipolar(l.s));
    o.p->modAdd(r);
  }
  o.blocks(8);
  const auto mod = o.p->currentMod();
  const int sel = 2;  // ligne choisie : LFO2 -> WT Y
  const auto findShowing = [&](auto* tag) {
    using T = std::remove_pointer_t<decltype(tag)>;
    T* f = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* x = dynamic_cast<T*>(&c); x != nullptr && f == nullptr && c.isShowing()) f = x;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*o.m);
    return f;
  };
  // 1. réseau réel de la matrice (ENGINEERING › MODULATION, vue NEURAL), liaison de la ligne choisie allumée
  juce::Image net;
  const juce::Point<int> netSize(780, 930);  // rendu de la vue à une largeur où tout le réseau tient, réduit ensuite dans la plaque de droite
  o.m->showSpace(2);
  o.m->showSubTab(2, 2);
  o.m->refreshLayout();
  for (int i = 0; i < 6; ++i) o.m->refreshNow();
  if (auto* nv = findShowing(static_cast<NeuralView*>(nullptr))) {
    auto sc = nv->scene();
    if (sel < static_cast<int>(mod.routes.size())) sc.focusLink = mod.routes[static_cast<size_t>(sel)].id;
    nv->setScene(sc);
    const auto keep = nv->getBounds();
    nv->setSize(netSize.x, netSize.y);
    net = nv->createComponentSnapshot(nv->getLocalBounds(), true, 1.0f);
    nv->setBounds(keep);
  }
  // 2. fond réel : SOUND DESIGN, barre et onglets
  o.m->showSpace(1);
  o.m->showSubTab(1, 3);
  o.m->refreshLayout();
  for (int i = 0; i < 6; ++i) o.m->refreshNow();
  auto* view = o.m->currentView();
  TabStrip* tabs = nullptr;  // onglets des pages du SOUND DESIGN (quatre), pas la barre des espaces
  if (view != nullptr) {
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* x = dynamic_cast<TabStrip*>(&c); x != nullptr && tabs == nullptr && c.isShowing() && x->count() == 4) tabs = x;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*view);
  }
  if (tabs == nullptr || view == nullptr) return;
  auto img = o.m->createComponentSnapshot(o.m->getLocalBounds(), true, 1.0f);
  const auto vb = o.m->getLocalArea(view, view->getLocalBounds());
  const auto tb = o.m->getLocalArea(tabs, tabs->getLocalBounds());
  const auto bg = img.getPixelAt(vb.getX() + 3, tb.getBottom() + 3);
  {
    juce::Graphics g(img);
    // onglets : cinq, MATRIX choisi (même composant, même couleur que la page)
    TabStrip t5(tok::cross);
    t5.setTabs({tabs->name(0), tabs->name(1), tabs->name(2), tabs->name(3), "MATRIX"});
    t5.setCurrent(4);
    t5.setBounds(juce::Rectangle<int>(0, 0, std::max(tb.getWidth(), t5.preferredWidth()), tb.getHeight()));
    g.setColour(bg);
    g.fillRect(tb.withWidth(t5.getWidth()));
    {
      juce::Graphics::ScopedSaveState ss(g);
      g.setOrigin(tb.getPosition());
      t5.paintEntireComponent(g, false);
    }
    // page : deux plaques
    const auto page = juce::Rectangle<int>(vb.getX(), tb.getBottom() + 4, vb.getWidth(), vb.getBottom() - tb.getBottom() - 4);
    g.setColour(bg);
    g.fillRect(page);
    auto area = page.reduced(10, 6);
    const auto left = area.removeFromLeft(juce::roundToInt(static_cast<float>(area.getWidth()) * 0.57f));
    area.removeFromLeft(10);
    const auto right = area;
    Plate pm("MATRIX", tok::mod), pn("NETWORK", tok::mod);
    pm.setBounds(left);
    pn.setBounds(right);
    for (auto* pl : {&pm, &pn}) {
      juce::Graphics::ScopedSaveState ss(g);
      g.setOrigin(pl->getPosition());
      pl->paintEntireComponent(g, false);
    }
    // réseau : image du produit dans la plaque de droite
    const auto nc = pn.content() + right.getPosition();
    if (net.isValid()) g.drawImage(net, nc.toFloat(), juce::RectanglePlacement(juce::RectanglePlacement::centred | juce::RectanglePlacement::onlyReduceInSize));
    // tableau
    auto tc = pm.content() + left.getPosition();
    const auto txt = [&](const juce::String& t, juce::Rectangle<int> r, juce::Colour col, float px = tok::fontLabel, bool bold = false,
                         juce::Justification j = juce::Justification::centredLeft) {
      g.setFont(uiFont(px, bold));
      g.setColour(col);
      g.drawText(t, r, j, true);
    };
    auto top = tc.removeFromTop(26);
    {  // filtre et compteur
      auto f = top.removeFromLeft(300).reduced(0, 2);
      g.setColour(tok::glass);
      g.fillRoundedRectangle(f.toFloat(), 3.0f);
      g.setColour(tok::glassEdge);
      g.drawRoundedRectangle(f.toFloat().reduced(0.5f), 3.0f, 1.0f);
      txt(juce::String::fromUTF8("Filter source / destination\xe2\x80\xa6"), f.reduced(8, 0), tok::textMute);
      txt("Links " + juce::String(static_cast<int>(mod.routes.size())) + " / 64", top, tok::textDim, tok::fontMicro + 0.5f, true, juce::Justification::centredRight);
    }
    tc.removeFromTop(6);
    // colonnes : ON, SOURCE, AMOUNT, DESTINATION, MODE, CURVE, VIA, ...
    const int cw[8] = {36, 122, 150, 0, 70, 56, 124, 22};
    int fixed = 0;
    for (int k = 0; k < 8; ++k) fixed += cw[k];
    const int destW = std::max(160, tc.getWidth() - fixed);
    const auto cols = [&](juce::Rectangle<int> row) {
      std::array<juce::Rectangle<int>, 8> c;
      for (int k = 0; k < 8; ++k) c[static_cast<size_t>(k)] = row.removeFromLeft(k == 3 ? destW : cw[k]);
      return c;
    };
    {
      const auto h = cols(tc.removeFromTop(20));
      const char* names[8] = {"ON", "SOURCE", "AMOUNT", "DESTINATION", "MODE", "CURVE", "VIA", ""};
      for (int k = 0; k < 8; ++k) txt(names[k], h[static_cast<size_t>(k)].reduced(4, 0), tok::textMute, tok::fontMicro + 0.5f, true);
      g.setColour(tok::panelEdge);
      g.drawHorizontalLine(tc.getY(), static_cast<float>(tc.getX()), static_cast<float>(tc.getRight()));
    }
    const int rowH = 36;
    for (size_t i = 0; i < mod.routes.size(); ++i) {
      const auto& r = mod.routes[i];
      auto row = tc.removeFromTop(rowH);
      if (static_cast<int>(i) == sel) {
        g.setColour(tok::mod.withAlpha(0.13f));
        g.fillRect(row);
        g.setColour(tok::mod);
        g.fillRect(row.withWidth(3));
      }
      const auto c = cols(row);
      const auto col = modSourceColour(r.source);
      {  // ON : interrupteur
        auto b = c[0].withSizeKeepingCentre(22, 12).toFloat();
        g.setColour(r.enabled ? tok::mod.withAlpha(0.35f) : tok::track);
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(r.enabled ? tok::text : tok::textMute);
        g.fillEllipse((r.enabled ? b.removeFromRight(12.0f) : b.removeFromLeft(12.0f)).reduced(2.0f));
      }
      {  // SOURCE
        auto b = c[1].reduced(4, 0);
        g.setColour(col);
        g.fillEllipse(b.removeFromLeft(9).withSizeKeepingCentre(9, 9).toFloat());
        b.removeFromLeft(7);
        txt(modSourceLabel(r.source), b.withTrimmedRight(14), tok::text);
        txt(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(12), tok::textMute);
      }
      {  // AMOUNT : barre centrée sur zéro
        auto b = c[2].reduced(4, 0);
        const auto val = b.removeFromRight(52);
        const auto bar = b.withSizeKeepingCentre(b.getWidth() - 6, 6).toFloat();
        g.setColour(tok::track);
        g.fillRoundedRectangle(bar, 3.0f);
        const float mid = bar.getCentreX(), w = bar.getWidth() * 0.5f * juce::jlimit(-1.0f, 1.0f, r.depth);
        g.setColour(col);
        g.fillRoundedRectangle(juce::Rectangle<float>(std::min(mid, mid + w), bar.getY(), std::abs(w), bar.getHeight()), 3.0f);
        g.setColour(tok::textMute);
        g.fillRect(juce::Rectangle<float>(mid - 0.5f, bar.getY() - 3.0f, 1.0f, bar.getHeight() + 6.0f));
        const int pct = juce::roundToInt(r.depth * 100.0f);
        txt((pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %", val, tok::text,
            tok::fontLabel, false, juce::Justification::centredRight);
      }
      {  // DESTINATION
        auto b = c[3].reduced(8, 0);
        std::string dest = "?";
        for (const auto& l : ls)
          if (l.d == r.dest && l.s == r.source) dest = l.dest;
        txt(juce::String::fromUTF8(dest.c_str()), b.withTrimmedRight(14), tok::text);
        txt(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(12), tok::textMute);
      }
      {  // MODE
        const auto sp = modSpan(r);
        txt(sp == ModSpan::Bipolar ? "Bipolar" : (sp == ModSpan::Unipolar ? "Unipolar" : "Custom"), c[4].reduced(4, 0), tok::textDim);
      }
      {  // CURVE : vignette de la courbe du moteur
        const auto b = c[5].withSizeKeepingCentre(44, 22);
        g.setColour(tok::glass);
        g.fillRoundedRectangle(b.toFloat(), 2.0f);
        g.setColour(tok::glassEdge);
        g.drawRoundedRectangle(b.toFloat().reduced(0.5f), 2.0f, 1.0f);
        const auto in = b.toFloat().reduced(4.0f, 3.0f);
        juce::Path p;
        for (int k = 0; k <= 32; ++k) {
          const float x = static_cast<float>(k) / 32.0f;
          const float y = modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), x);
          const juce::Point<float> pt(in.getX() + x * in.getWidth(), in.getBottom() - y * in.getHeight());
          if (k == 0) p.startNewSubPath(pt);
          else p.lineTo(pt);
        }
        g.setColour(col);
        g.strokePath(p, juce::PathStrokeType(1.3f));
      }
      {  // VIA
        if (r.via == ModSource::None) txt(juce::String::fromUTF8("\xe2\x80\x94"), c[6].reduced(4, 0), tok::textMute);
        else
          txt(juce::String(modSourceLabel(r.via)) + juce::String::fromUTF8(" \xc2\xb7 ") + juce::String(juce::roundToInt(r.viaAmount * 100.0f)) + " %", c[6].reduced(4, 0),
              tok::textDim);
      }
      txt(juce::String::fromUTF8("\xe2\x80\xa6"), c[7], tok::textMute, tok::fontTitle, true, juce::Justification::centred);  // « … » : lissage, rythme audio, verrou, retrait
      g.setColour(tok::panelEdge.withAlpha(0.6f));
      g.drawHorizontalLine(row.getBottom() - 1, static_cast<float>(row.getX()), static_cast<float>(row.getRight()));
    }
    tc.removeFromTop(6);
    txt("+  Add link", tc.removeFromTop(28).withTrimmedLeft(10), tok::mod, tok::fontLabel, true);
    txt(juce::String::fromUTF8("AMOUNT: drag like a ring (the sound follows, one Undo) \xc2\xb7 Shift: fine \xc2\xb7 double-click: type \xc2\xb7 click a destination: shows its knob"),
        tc.removeFromBottom(18).withTrimmedLeft(6), tok::textMute, tok::fontMicro + 0.5f);
  }
  const auto f = out.getChildFile("r2o-o2-maquette-matrix-1440x900.png");
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

// ================================================================ MX-TAB-01 (O-2a) : tableau de la page MATRIX
// Mesure enregistrée le 2026-12-03 à 17 h 46 (CAHIER-DES-CHARGES.md §8, à la validation), avant tout code : une rangée
// par liaison de la matrice du processeur, dans son ordre, à 0, 1, 32 et 64 liaisons ; source, quantité signée,
// destination, mode, courbe et via exacts ; aucun nom interne. Valeurs attendues écrites ici sans le code de la page.
namespace {
MatrixPage* matrixPageOf(MainEditor& m) {
  MatrixPage* f = nullptr;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* x = dynamic_cast<MatrixPage*>(&c); x != nullptr && f == nullptr) f = x;
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  walk(m);
  return f;
}
juce::String pctText(float v) {  // pourcentage signé, vrai signe moins
  const int pct = juce::roundToInt(v * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}
// destinations : paramètres continus modulables, hors macros (une macro modulée par une macro pourrait faire un cycle)
std::vector<ParamId> matrixDests() {
  std::vector<ParamId> d;
  for (int i = 0; i < kNumParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    const bool macro = id == ParamId::Macro1 || id == ParamId::Macro2 || id == ParamId::Macro3 || id == ParamId::Macro4;
    if (paramModulatable(id) && paramSpec(id).type == ParamType::Float && !macro) d.push_back(id);
  }
  return d;
}
}  // namespace

void testR2OMatrixTable() {
  std::fprintf(stderr, "[R2-O : page MATRIX, tableau (MX-TAB-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-TAB-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  const int tabs = o.m->numTabs(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr || !page->isShowing()) {
    tk::result("MX-TAB-01", false, "page MATRIX absente ou cachee (onglets du SOUND DESIGN %d)", tabs);
    return;
  }
  const auto dests = matrixDests();
  std::vector<ModSource> srcs;
  for (int s = 1; s <= legacySources; ++s) srcs.push_back(static_cast<ModSource>(s));
  int sets = 0, rowBad = 0, cellBad = 0, internalBad = 0, rejected = 0, fitBad = 0, layBad = 0, checked = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (int n : {0, 1, 32, 64}) {
    for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
    for (int k = 0; k < n && k < static_cast<int>(dests.size()); ++k) {
      ModRoute r;
      r.source = srcs[static_cast<size_t>(k) % srcs.size()];
      r.dest = dests[static_cast<size_t>(k)];
      r.depth = static_cast<float>((k % 9) - 4) * 0.2f;
      r.curve = static_cast<ModCurve>(k % 7);
      if (k % 4 == 3) {
        r.via = ModSource::Macro2;
        r.viaAmount = 0.5f;
      }
      r.enabled = k % 5 != 4;
      if (k % 3 == 2) {  // l'autre mode, codage déclaré (README, O-1i)
        r.polarity = ModPolarity::Free;
        r.offset = modSourceBipolar(r.source) ? 1.0f : -0.5f;
      }
      if (!o.p->modAdd(r).ok) ++rejected;
    }
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
    ++sets;
    const auto mod = o.p->currentMod();
    if (static_cast<int>(mod.routes.size()) != n) fail("matrice de " + std::to_string(mod.routes.size()) + " liaisons au lieu de " + std::to_string(n));
    if (page->rowCount() != static_cast<int>(mod.routes.size())) {
      ++rowBad;
      fail("rangees " + std::to_string(page->rowCount()) + " pour " + std::to_string(mod.routes.size()) + " liaisons");
      continue;
    }
    for (size_t k = 0; k < mod.routes.size(); ++k) {
      const auto& r = mod.routes[k];
      const int row = static_cast<int>(k);
      ++checked;
      if (page->rowId(row) != r.id) {
        ++rowBad;
        fail("ordre : rangee " + std::to_string(k));
      }
      const bool bipSrc = modSourceBipolar(r.source);
      const bool other = r.polarity == ModPolarity::Free && std::abs(r.offset - (bipSrc ? 1.0f : -0.5f)) < 1e-6f;
      const bool bip = r.polarity == ModPolarity::Centered ? bipSrc : (other ? !bipSrc : bipSrc);
      const juce::String want[7] = {r.enabled ? "on" : "off",
                                    modSourceLabel(r.source),
                                    pctText(r.depth),
                                    juce::String(),  // destination : vérifiée à part
                                    bip ? "Bipolar" : "Unipolar",
                                    modCurveName(r.curve),
                                    r.via == ModSource::None ? juce::String::fromUTF8("\xe2\x80\x94")
                                                             : juce::String(modSourceLabel(r.via)) + juce::String::fromUTF8(" \xc2\xb7 ") + juce::String(juce::roundToInt(r.viaAmount * 100.0f)) + " %"};
      for (int c = 0; c < 7; ++c) {
        if (c == 3) continue;
        if (page->cell(row, c) != want[c]) {
          ++cellBad;
          fail("rangee " + std::to_string(k) + ", colonne " + std::to_string(c) + " : '" + page->cell(row, c).toStdString() + "' au lieu de '" + want[c].toStdString() + "'");
        }
      }
      // destination : nom hôte, précédé de la page de sa commande si elle a une commande dans le SOUND DESIGN
      const auto dest = page->cell(row, 3);
      const juce::String name = paramSpec(r.dest).name;
      const bool okDest = dest == name || dest.endsWith(juce::String::fromUTF8(" \xe2\x80\xba ") + name);
      if (!okDest) {
        ++cellBad;
        fail("destination '" + dest.toStdString() + "' pour " + name.toStdString());
      }
      // aucun nom interne : ni StableID de la destination ni nom interne des sources
      for (int c = 0; c < 7; ++c) {
        const auto t = page->cell(row, c);
        if (t.contains(paramSpec(r.dest).stableId) || t.contains(modSourceName(r.source)) || (r.via != ModSource::None && t.contains(modSourceName(r.via)))) {
          ++internalBad;
          fail("nom interne dans la rangee " + std::to_string(k) + " : '" + t.toStdString() + "'");
        }
      }
      for (int c = 0; c < 7; ++c)
        if (!page->cellFits(row, c)) {
          ++fitBad;
          tk::info("MX-TAB-01 : texte coupe, rangee %d colonne %d : %s", row, c, page->cell(row, c).toRawUTF8());
        }
      // 1440 x 900 : rangée dans la plaque du tableau (en largeur)
      const auto rb = page->rowBounds(row), tb = page->tableBounds();
      if (rb.getX() < tb.getX() || rb.getRight() > tb.getRight()) ++layBad;
    }
  }
  const auto nb = page->networkBounds(), tb = page->tableBounds();
  if (nb.isEmpty() || nb.intersects(tb) || !page->getLocalBounds().contains(nb)) ++layBad;
  // Adaptation declaree (decision du proprietaire du 2026-12-07, onglets WAVETABLE et FM separes) : MATRIX, cinquieme
  // onglet a sa mise en service, est le sixieme et dernier onglet de SOUND DESIGN.
  const bool ok = tensorMatrixChecks().table && tabs == 6 && sbd::testsupport::soundTab(*o.m, "MATRIX") == 5 && sets == 4 && rejected == 0 && rowBad == 0 && cellBad == 0 && internalBad == 0;
  TK_CHECK(ok);
  tk::info("MX-TAB-01 : 1440 x 900, textes coupes %d, rangees hors plaque ou reseau mal place %d (constat ; MX-LAY-01 complet en O-2e)", fitBad, layBad);
  tk::result("MX-TAB-01", ok,
             "onglets du SOUND DESIGN avec l'interrupteur %d ; matrices de 0, 1, 32 et 64 liaisons (%d ensembles, ajouts refuses %d) : %d rangees verifiees, "
             "ordre ou nombre faux %d, cellules fausses %d (source, quantite signee, destination, mode, courbe, via, marche), noms internes %d%s%s",
             tabs, sets, rejected, checked, rowBad, cellBad, internalBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// O-2a : capture de la page réelle (mêmes dix liaisons que la maquette), pour comparaison
void captureR2O2Page(const juce::File& out) {
  RigO o;
  if (!o.open()) return;
  o.m->context().matrixPage = true;
  struct L {
    ModSource s;
    ParamId d;
    float depth;
    ModCurve c;
    bool other;
    ModSource via;
    float viaAmt;
  };
  const L ls[] = {{ModSource::Lfo1, ParamId::WtX, 0.25f, ModCurve::Linear, false, ModSource::None, 1.0f},
                  {ModSource::EnvAux1, ParamId::CrossMaster, -0.40f, ModCurve::Exponential, false, ModSource::None, 1.0f},
                  {ModSource::Lfo2, ParamId::WtY, 0.20f, ModCurve::SCurve, false, ModSource::ModWheel, 1.0f},
                  {ModSource::Macro1, ParamId::Op1Ratio, 0.25f, ModCurve::Linear, false, ModSource::None, 1.0f},
                  {ModSource::Velocity, ParamId::AmpAttack, -0.10f, ModCurve::Logarithmic, false, ModSource::None, 1.0f},
                  {ModSource::RandomHold, ParamId::Op2Level, 0.50f, ModCurve::Stepped, false, ModSource::None, 1.0f},
                  {ModSource::Chaos, ParamId::WtLevel, -0.30f, ModCurve::Linear, true, ModSource::None, 1.0f},
                  {ModSource::ModWheel, ParamId::Lfo1Rate, 0.35f, ModCurve::Linear, false, ModSource::None, 1.0f},
                  {ModSource::Follower1, ParamId::FltWtCutoff, 0.30f, ModCurve::Linear, true, ModSource::Macro2, 0.5f},
                  {ModSource::PitchBend, ParamId::Op1Pan, 0.30f, ModCurve::Linear, false, ModSource::None, 1.0f}};
  for (const auto& l : ls) {
    ModRoute r;
    r.source = l.s;
    r.dest = l.d;
    r.depth = l.depth;
    r.curve = l.c;
    r.via = l.via;
    r.viaAmount = l.viaAmt;
    if (l.other) r = modWithSpan(r, !modSourceBipolar(l.s));
    o.p->modAdd(r);
  }
  o.blocks(8);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 6; ++i) o.m->refreshNow();
  if (auto* page = matrixPageOf(*o.m); page != nullptr && page->rowCount() > 2) page->selectLink(page->rowId(2));
  const auto img = o.m->createComponentSnapshot(o.m->getLocalBounds(), true, 1.0f);
  const auto f = out.getChildFile("r2o-o2a-matrix-1440x900.png");
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

// ================================================================ MX-EDIT-01 (O-2b) : réglages dans les rangées
// Critère enregistré le 2026-12-03 à 17 h 46 ; précisions (souris, clavier, mesure) écrites à 18 h 13, avant tout code.
// Chaque réglage sur une liaison de chaque mode : effet relu dans la matrice du processeur, un Undo rend la matrice
// d'avant ; quantité tirée : la matrice suit pendant le geste, une seule transaction ; aucun geste hôte.
void testR2OMatrixEdit() {
  std::fprintf(stderr, "[R2-O : page MATRIX, reglages (MX-EDIT-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-EDIT-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  ModRoute a;  // source bipolaire, mode naturel (Bipolar)
  a.source = ModSource::Lfo1;
  a.dest = ParamId::WtX;
  a.depth = 0.25f;
  ModRoute b;  // source unipolaire dans l'autre mode (Bipolar : Free, décalage -0,5)
  b.source = ModSource::Macro1;
  b.dest = ParamId::CrossMaster;
  b.depth = -0.30f;
  b.polarity = ModPolarity::Free;
  b.offset = -0.5f;
  o.p->modAdd(a);
  o.p->modAdd(b);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr || page->rowCount() != 2) {
    tk::result("MX-EDIT-01", false, "page MATRIX absente ou rangees %d", page != nullptr ? page->rowCount() : -1);
    return;
  }
  GestO gx, gc;
  o.param(ParamId::WtX)->addListener(&gx);
  o.param(ParamId::CrossMaster)->addListener(&gc);
  int actions = 0, effectBad = 0, undoBad = 0, liveBad = 0, menuBad = 0, keyBad = 0, entryBad = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  const auto refresh = [&] {
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
  };
  const auto routeById = [&](std::uint32_t id) -> std::optional<ModRoute> {
    for (const auto& r : o.p->currentMod().routes)
      if (r.id == id) return r;
    return std::nullopt;
  };
  // id d'un élément du menu d'une cellule, par son texte (et son chemin de sous-menu si donné)
  const auto itemId = [&](int row, int col, const juce::String& text, const juce::String& under = {}) {
    std::vector<MenuItemP> items;
    flattenTicked(page->cellMenu(row, col), "", items);
    for (const auto& it : items)
      if (it.text == text && it.id != 0 && (under.isEmpty() || it.path.contains(under))) return it.id;
    return 0;
  };
  // une action : effet attendu, puis un Undo rend la matrice d'avant
  const auto check = [&](const std::string& what, const std::function<void()>& act, const std::function<bool(const ModMatrixState&)>& effect) {
    refresh();
    const auto before = o.p->currentMod();
    ++actions;
    act();
    refresh();
    if (!effect(o.p->currentMod())) {
      ++effectBad;
      fail("effet absent : " + what);
    }
    o.p->undo();
    refresh();
    if (!(o.p->currentMod() == before)) {
      ++undoBad;
      fail("un Undo ne rend pas la matrice d'avant : " + what);
    }
  };
  for (int row = 0; row < 2; ++row) {
    refresh();
    const auto id = page->rowId(row);
    const auto r0 = *routeById(id);
    const std::string tag = std::string(" (") + modSourceLabel(r0.source) + ")";
    // mode d'une liaison codée (README, O-1i) : Bipolar = Centered avec une source bipolaire, ou Free avec une unipolaire
    const auto isBip = [](const ModRoute& r) { return (r.polarity == ModPolarity::Centered) == modSourceBipolar(r.source); };
    const bool bip0 = isBip(r0);
    check("marche" + tag, [&] { page->toggleOn(page->rowCount() > row ? row : 0); },
          [&](const ModMatrixState&) { auto r = routeById(id); return r && r->enabled == !r0.enabled; });
    {  // source : menu, mode gardé
      const auto newSrc = r0.source == ModSource::Lfo2 ? ModSource::Lfo3 : ModSource::Lfo2;
      const int mid = itemId(row, 1, modSourceLabel(newSrc));
      if (mid == 0) ++menuBad, fail("source absente du menu");
      check("source" + tag, [&] { page->cellMenuChosen(row, 1, mid); },
            [&](const ModMatrixState&) {
              auto r = routeById(id);
              return r && r->source == newSrc && isBip(*r) == bip0;
            });
    }
    {  // quantité tirée : la matrice suit pendant le geste, une transaction
      refresh();
      auto& t = page->tableComponent();
      const auto cell = page->cellBounds(row, 2);
      const juce::Point<float> p0(static_cast<float>(cell.getX() + 30), static_cast<float>(cell.getCentreY()));
      const auto before = o.p->currentMod();
      gx.n = gc.n = 0;
      ++actions;
      t.mouseDown(mouseMods(t, p0, p0, false, 0));
      t.mouseDrag(mouseMods(t, p0 + juce::Point<float>(20.0f, 0.0f), p0, true, 0));
      const auto mid = routeById(id);
      t.mouseDrag(mouseMods(t, p0 + juce::Point<float>(40.0f, 0.0f), p0, true, 0));
      const auto late = routeById(id);
      t.mouseUp(mouseMods(t, p0 + juce::Point<float>(40.0f, 0.0f), p0, true, 0));
      refresh();
      const auto after = routeById(id);
      if (!mid || !late || !(mid->depth > r0.depth) || !(late->depth > mid->depth)) ++liveBad, fail("la quantite ne suit pas la souris" + tag);
      if (!after || std::abs(after->depth - late->depth) > 1e-6f) ++effectBad, fail("quantite apres le geste" + tag);
      if (gx.n != 0 || gc.n != 0) ++effectBad, fail("geste hote pendant le reglage de la quantite");
      o.p->undo();
      refresh();
      if (!(o.p->currentMod() == before)) ++undoBad, fail("quantite tiree : plus d'une transaction" + tag);
    }
    {  // C1 : double-clic à zéro, Entrée ouvre la saisie
      refresh();
      auto& t = page->tableComponent();
      const auto cell = page->cellBounds(row, 2);
      const juce::Point<float> pc(static_cast<float>(cell.getCentreX()), static_cast<float>(cell.getCentreY()));
      check("double-clic a zero"+tag,[&]{t.mouseDoubleClick(mouseMods(t,pc,pc,false,0));},
            [&](const ModMatrixState&){auto r=routeById(id);return r&&r->depth==0.f;});
      t.mouseDown(mouseMods(t,pc,pc,false,0));
      t.mouseUp(mouseMods(t,pc,pc,false,0));
      t.keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      bool editor = false;
      for (auto* ch : t.getChildren()) editor = editor || dynamic_cast<juce::TextEditor*>(ch) != nullptr;
      if (!editor) ++entryBad, fail("Entree sans champ de saisie" + tag);
      for (auto* ch : t.getChildren())
        if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) te->setText("", false);
      check("saisie" + tag, [&] { page->setAmountText(row, juce::String::fromUTF8("\xe2\x88\x92" "40")); },
            [&](const ModMatrixState&) { auto r = routeById(id); return r && std::abs(r->depth + 0.40f) < 1e-5f; });
    }
    {  // destination : menu par page
      const auto newDest = r0.dest == ParamId::WtY ? ParamId::WtLevel : ParamId::WtY;
      const int mid = itemId(row, 3, paramSpec(newDest).name);
      if (mid == 0) ++menuBad, fail("destination absente du menu");
      check("destination" + tag, [&] { page->cellMenuChosen(row, 3, mid); },
            [&](const ModMatrixState&) { auto r = routeById(id); return r && r->dest == newDest; });
    }
    check("mode" + tag, [&] { page->toggleMode(row); },
          [&](const ModMatrixState&) {
            auto r = routeById(id);
            return r && isBip(*r) == !bip0;
          });
    {  // courbe
      const int mid = itemId(row, 5, "S-Curve");
      if (mid == 0) ++menuBad, fail("courbe absente du menu");
      check("courbe" + tag, [&] { page->cellMenuChosen(row, 5, mid); }, [&](const ModMatrixState&) { auto r = routeById(id); return r && r->curve == ModCurve::SCurve; });
    }
    {  // via et sa part
      const int mid = itemId(row, 6, "Mod Wheel");
      if (mid == 0) ++menuBad, fail("via absent du menu");
      check("via" + tag, [&] { page->cellMenuChosen(row, 6, mid); }, [&](const ModMatrixState&) { auto r = routeById(id); return r && r->via == ModSource::ModWheel; });
      refresh();
      page->cellMenuChosen(row, 6, mid);  // via en place (une transaction), puis la part
      refresh();
      const int part = itemId(row, 6, "50 %");
      if (part == 0) ++menuBad, fail("part du via absente du menu");
      check("part du via" + tag, [&] { page->cellMenuChosen(row, 6, part); },
            [&](const ModMatrixState&) { auto r = routeById(id); return r && std::abs(r->viaAmount - 0.5f) < 1e-6f; });
      o.p->undo();  // retire le via mis en place
      refresh();
    }
    {  // « … » : lissage, rythme audio, verrou, retrait
      const int sm = itemId(row, 7, "20 ms", "Smooth");
      const int au = itemId(row, 7, "Audio rate");
      const int lk = itemId(row, 7, "Lock (Randomize)");
      const int rm = itemId(row, 7, "Remove");
      if (sm == 0 || au == 0 || lk == 0 || rm == 0) ++menuBad, fail("reglage absent du menu « … »");
      check("lissage" + tag, [&] { page->cellMenuChosen(row, 7, sm); }, [&](const ModMatrixState&) { auto r = routeById(id); return r && std::abs(r->smoothMs - 20.0f) < 1e-4f; });
      check("rythme audio" + tag, [&] { page->cellMenuChosen(row, 7, au); },
            [&](const ModMatrixState&) { auto r = routeById(id); return r && r->rate != r0.rate; });
      check("verrou" + tag, [&] { page->cellMenuChosen(row, 7, lk); }, [&](const ModMatrixState&) { auto r = routeById(id); return r && r->locked != r0.locked; });
      check("retrait" + tag, [&] { page->cellMenuChosen(row, 7, rm); }, [&](const ModMatrixState&) { return !routeById(id).has_value(); });
    }
    {  // choix déjà en place (courbe actuelle) : aucune transaction (un Redo préparé reste possible)
      refresh();
      ModRoute extra;
      extra.source = ModSource::Macro4;
      extra.dest = ParamId::WtLevel;
      extra.depth = 0.1f;
      o.p->modAdd(extra);
      o.p->undo();
      refresh();
      const auto before = o.p->currentMod();
      page->cellMenuChosen(row, 5, itemId(row, 5, modCurveName(r0.curve)));
      refresh();
      if (!(o.p->currentMod() == before) || !o.p->canRedo()) ++effectBad, fail("choix deja en place : transaction" + tag);
    }
  }
  {  // « + Add link » : source puis destination, ajout à 25 %
    refresh();
    const int n = page->rowCount();
    const int src = itemId(n, 1, "LFO3");
    check("ajout", [&] {
      page->cellMenuChosen(n, 1, src);
      page->cellMenuChosen(n, 3, itemId(n, 3, paramSpec(ParamId::Op1Ratio).name));
    },
          [&](const ModMatrixState& s) {
            for (const auto& r : s.routes)
              if (r.source == ModSource::Lfo3 && r.dest == ParamId::Op1Ratio && std::abs(r.depth - 0.25f) < 1e-6f) return static_cast<int>(s.routes.size()) == n + 1;
            return false;
          });
  }
  {  // clavier : rangée, quantité (pas et pas fin), marche, cellule suivante, Entrée sur le mode, retrait
    refresh();
    auto& t = page->tableComponent();
    t.keyPressed(juce::KeyPress(juce::KeyPress::upKey));
    t.keyPressed(juce::KeyPress(juce::KeyPress::upKey));
    if (page->focusRow() != 0 || page->selectedLink() != page->rowId(0)) ++keyBad, fail("fleches : rangee");
    const auto id = page->rowId(0);
    const float d0 = routeById(id)->depth;
    check("clavier droite", [&] { t.keyPressed(juce::KeyPress(juce::KeyPress::rightKey)); },
          [&](const ModMatrixState&) { auto r = routeById(id); return r && std::abs(r->depth - (d0 + 0.01f)) < 1e-5f; });
    check("clavier Maj + gauche", [&] { t.keyPressed(juce::KeyPress(juce::KeyPress::leftKey, juce::ModifierKeys::shiftModifier, 0)); },
          [&](const ModMatrixState&) { auto r = routeById(id); return r && std::abs(r->depth - (d0 - 0.001f)) < 1e-5f; });
    check("clavier Espace", [&] { t.keyPressed(juce::KeyPress(juce::KeyPress::spaceKey)); }, [&](const ModMatrixState&) { auto r = routeById(id); return r && !r->enabled; });
    const int c0 = page->focusColumn();
    t.keyPressed(juce::KeyPress(juce::KeyPress::tabKey));
    if (page->focusColumn() != (c0 + 1) % 8) ++keyBad, fail("Tab : cellule suivante");
    t.keyPressed(juce::KeyPress(juce::KeyPress::tabKey, juce::ModifierKeys::shiftModifier, 0));
    if (page->focusColumn() != c0) ++keyBad, fail("Maj + Tab : cellule precedente");
    while (page->focusColumn() != 4) t.keyPressed(juce::KeyPress(juce::KeyPress::tabKey));
    const auto r0 = *routeById(id);
    check("clavier Entree (mode)", [&] { t.keyPressed(juce::KeyPress(juce::KeyPress::returnKey)); },
          [&](const ModMatrixState&) { auto r = routeById(id); return r && !(r->polarity == r0.polarity && r->offset == r0.offset); });
    check("clavier Suppr", [&] { t.keyPressed(juce::KeyPress(juce::KeyPress::deleteKey)); }, [&](const ModMatrixState&) { return !routeById(id).has_value(); });
  }
  o.param(ParamId::WtX)->removeListener(&gx);
  o.param(ParamId::CrossMaster)->removeListener(&gc);
  const bool ok = tensorMatrixChecks().edit && actions >= 30 && effectBad == 0 && undoBad == 0 && liveBad == 0 && menuBad == 0 && keyBad == 0 && entryBad == 0;
  TK_CHECK(ok);
  tk::result("MX-EDIT-01", ok,
             "deux liaisons (une par mode) : %d reglages (marche, source, quantite tiree et saisie, destination, mode, courbe, via et sa part, lissage, "
             "rythme audio, verrou, retrait, ajout, clavier) : effet absent %d, Undo ne rendant pas la matrice d'avant %d, quantite qui ne suit pas la "
             "souris %d, menus incomplets %d, clavier %d, saisie %d%s%s",
             actions, effectBad, undoBad, liveBad, menuBad, keyBad, entryBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ MX-SYNC-01 (O-2c) : tableau et réseau synchronisés
// Critère enregistré le 2026-12-03 à 17 h 46 ; précisions écrites à 18 h 29, avant tout code.
void testR2OMatrixSync() {
  std::fprintf(stderr, "[R2-O : page MATRIX, synchronisation (MX-SYNC-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-SYNC-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  const auto refresh = [&] {
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
  };
  refresh();
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr) {
    tk::result("MX-SYNC-01", false, "page MATRIX absente");
    return;
  }
  const auto dests = matrixDests();
  const auto fill = [&](int n) {
    for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
    for (int k = 0; k < n; ++k) {
      ModRoute r;
      r.source = static_cast<ModSource>(1 + (k * 7) % legacySources);
      r.dest = dests[static_cast<size_t>(k)];
      r.depth = 0.2f + 0.01f * static_cast<float>(k % 10);
      o.p->modAdd(r);
    }
    refresh();
  };
  const auto linksWith = [&](std::uint32_t id) {
    int n = 0;
    for (const auto& l : page->network().scene().links) n += l.id == id ? 1 : 0;
    return n;
  };
  int aN = 0, aBad = 0, bN = 0, bBad = 0, bScrolled = 0, cN = 0, cBad = 0, dBad = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  // (a) rangée choisie -> sa liaison seule au focus (20 liaisons : aucun faisceau)
  fill(20);
  for (int k = 0; k < page->rowCount(); ++k) {
    ++aN;
    const auto id = page->rowId(k);
    page->selectLink(id);
    if (page->network().scene().focusLink != id || linksWith(id) != 1) {
      ++aBad;
      fail("rangee " + std::to_string(k) + " : liaison au focus " + std::to_string(page->network().scene().focusLink));
    }
  }
  // (b) liaison choisie dans le réseau -> sa rangée, visible (64 liaisons : défilement)
  fill(64);
  page->selectLink(page->rowId(0));
  std::vector<std::uint32_t> single;  // liaisons seules de la scène (un faisceau met sa source au focus, règle NN-13)
  for (const auto& l : page->network().scene().links)
    if (l.id != 0 && l.bundle <= 1) single.push_back(l.id);
  for (const auto id : single) {
    int i = -1;  // indice dans la scène courante (elle est reconstruite à chaque choix)
    const auto& now = page->network().scene().links;
    for (size_t j = 0; j < now.size(); ++j)
      if (now[j].id == id && now[j].bundle <= 1) i = static_cast<int>(j);
    if (i < 0) continue;
    ++bN;
    page->hostSelectLink(i, false);
    int row = -1;
    for (int k = 0; k < page->rowCount(); ++k)
      if (page->rowId(k) == id) row = k;
    if (page->selectedLink() != id || row < 0 || !page->rowVisible(row)) {
      ++bBad;
      fail("liaison " + std::to_string(id) + " choisie dans le reseau : rangee " + std::to_string(row) + (row >= 0 && !page->rowVisible(row) ? " cachee" : ""));
    }
    if (row >= 18) ++bScrolled;  // rangée hors de la première vue
  }
  // (c) source choisie dans le réseau -> rangées de cette source marquées, et elles seules
  for (int s : {static_cast<int>(ModSource::Lfo1), static_cast<int>(ModSource::Macro2), static_cast<int>(ModSource::Velocity)}) {
    page->hostFocusNode(s);
    for (int k = 0; k < page->rowCount(); ++k) {
      ++cN;
      ModSource src = ModSource::None;
      for (const auto& r : o.p->currentMod().routes)
        if (r.id == page->rowId(k)) src = r.source;
      if (page->rowMarked(k) != (static_cast<int>(src) == s)) {
        ++cBad;
        fail("source " + std::to_string(s) + " : rangee " + std::to_string(k) + " marquee a tort ou oubliee");
      }
    }
  }
  page->hostClearSelection();
  // (d) changements faits par le processeur : ajout, réglage, retrait, Undo
  fill(10);
  const auto matches = [&]() {
    const auto m = o.p->currentMod();
    if (page->rowCount() != static_cast<int>(m.routes.size())) return false;
    for (size_t k = 0; k < m.routes.size(); ++k)
      if (page->rowId(static_cast<int>(k)) != m.routes[k].id || linksWith(m.routes[k].id) != 1) return false;
    return true;
  };
  page->selectLink(page->rowId(3));
  const auto keep = page->selectedLink();
  ModRoute add;
  add.source = ModSource::Lfo4;
  add.dest = dests[40];
  add.depth = 0.3f;
  const auto tx = o.p->modAdd(add);
  refresh();
  if (!tx.ok || !matches() || page->selectedLink() != keep) ++dBad, fail("ajout fait ailleurs");
  auto r3 = *routeTo(o.p->currentMod(), o.p->currentMod().routes[3].dest);
  for (const auto& r : o.p->currentMod().routes)
    if (r.id == keep) r3 = r;
  r3.depth = -0.45f;
  o.p->modUpdate(r3);
  refresh();
  bool depthShown = false;
  for (int k = 0; k < page->rowCount(); ++k)
    if (page->rowId(k) == keep) depthShown = page->cell(k, 2) == juce::String::fromUTF8("\xe2\x88\x92" "45 %");
  if (!matches() || page->selectedLink() != keep || !depthShown) ++dBad, fail("reglage fait ailleurs");
  o.p->modRemove(keep);
  refresh();
  if (!matches() || page->selectedLink() != 0) ++dBad, fail("retrait fait ailleurs : choix garde");
  o.p->undo();
  refresh();
  if (!matches() || linksWith(keep) != 1) ++dBad, fail("Undo : liaison non revenue");
  const bool ok = tensorMatrixChecks().sync && aN == 20 && aBad == 0 && bN > 0 && bBad == 0 && bScrolled > 0 && cN > 0 && cBad == 0 && dBad == 0;
  TK_CHECK(ok);
  tk::result("MX-SYNC-01", ok,
             "(a) rangee choisie, sa liaison seule au focus : %d rangees, ecarts %d ; (b) liaison choisie dans le reseau, sa rangee choisie et visible : %d "
             "liaisons (dont %d hors de la premiere vue), ecarts %d ; (c) source choisie, rangees marquees : %d controles, ecarts %d ; (d) ajout, reglage, "
             "retrait et Undo faits ailleurs, rangees et reseau a jour, choix garde ou efface : ecarts %d%s%s",
             aN, aBad, bN, bScrolled, bBad, cN, cBad, dBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ MX-NAV-01 (O-2d) : clic sur une destination
// Critère enregistré le 2026-12-03 à 17 h 46 ; précisions écrites à 18 h 35, avant tout code.
namespace {
juce::Component* findById(juce::Component& root, const juce::String& id) {
  if (root.getComponentID() == id) return &root;
  for (auto* ch : root.getChildren())
    if (auto* f = findById(*ch, id)) return f;
  return nullptr;
}
}  // namespace

static bool tensorNavigation();
static bool matrixNavigation(bool tensor) {
  std::fprintf(stderr, "[R2-O : page MATRIX, clic sur une destination (MX-NAV-01)]\n");
  int cases = 0, tabBad = 0, visBad = 0, flashBad = 0, noneN = 0, noneBad = 0, pagesSeen = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (const auto sz : {juce::Point<int>(1440, 900), juce::Point<int>(1920, 1200)}) {
    RigO o;
    if (!o.open()) {
      if (!tensor) tk::result("MX-NAV-01", false, "editeur indisponible");
      return false;
    }
    o.host.setBounds(0, 0, sz.x, sz.y);
    o.m->setBounds(0, 0, sz.x, sz.y);
    o.m->context().matrixPage = true;
    const auto refresh = [&] {
      for (int i = 0; i < 4; ++i) o.m->refreshNow();
    };
    refresh();
    o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
    o.m->refreshLayout();
    refresh();
    auto* page = matrixPageOf(*o.m);
    if (page == nullptr) {
      if (!tensor) tk::result("MX-NAV-01", false, "page MATRIX absente");
      return false;
    }
    // une destination par page (ENGINES, MODULATION, PROCESS) et une sans commande visible, trouvées par la page
    const auto dests = matrixDests();
    std::map<juce::String, ParamId> byPage;
    ParamId none = ParamId::Count;
    for (size_t at = 0; at < dests.size() && (byPage.size() < 3 || none == ParamId::Count); at += 60) {
      for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
      for (size_t k = at; k < std::min(dests.size(), at + 60); ++k) {
        ModRoute r;
        r.source = ModSource::Lfo1;
        r.dest = dests[k];
        r.depth = 0.2f;
        o.p->modAdd(r);
      }
      refresh();
      const auto mod = o.p->currentMod();
      for (int k = 0; k < page->rowCount(); ++k) {
        const auto cell = page->cell(k, 3);
        const auto dest = mod.routes[static_cast<size_t>(k)].dest;
        // Adaptation declaree (decision du proprietaire du 2026-12-07) : ENGINES est devenu WAVETABLE et FM ; les
        // destinations des moteurs se verifient sur WAVETABLE, et chaque onglet attendu est retrouve par son nom.
        for (const char* pg : {"WAVETABLE", "MODULATION", "PROCESS"})
          if (cell.startsWith(juce::String(pg) + juce::String::fromUTF8(" \xe2\x80\xba ")) && byPage.find(pg) == byPage.end()) byPage[pg] = dest;
        if (none == ParamId::Count && cell == juce::String(paramSpec(dest).name)) none = dest;
      }
    }
    pagesSeen = std::max(pagesSeen, static_cast<int>(byPage.size()));
    for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
    std::vector<std::pair<ParamId, int>> want;  // destination, onglet attendu (-1 : aucune commande visible)
    for (const auto& [pg, id] : byPage) want.push_back({id, sbd::testsupport::soundTab(*o.m, pg)});
    if (none != ParamId::Count) want.push_back({none, -1});
    for (const auto& w : want) {
      ModRoute r;
      r.source = tensor ? ModSource::TensorB : ModSource::Lfo2;
      r.dest = w.first;
      r.depth = 0.3f;
      o.p->modAdd(r);
    }
    for (const auto& w : want) {
      o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
      o.m->refreshLayout();
      refresh();
      int row = -1;
      const auto mod = o.p->currentMod();
      for (int k = 0; k < page->rowCount(); ++k)
        if (mod.routes[static_cast<size_t>(k)].dest == w.first) row = k;
      if (row < 0) {
        ++tabBad;
        fail("rangee absente");
        continue;
      }
      auto& t = page->tableComponent();
      const auto cell = page->cellBounds(row, 3);
      const juce::Point<float> pc(static_cast<float>(cell.getX() + 24), static_cast<float>(cell.getCentreY()));
      t.mouseDown(mouseMods(t, pc, pc, false, 0));
      t.mouseUp(mouseMods(t, pc, pc, false, 0));
      refresh();
      auto* view = dynamic_cast<SpaceView*>(o.m->currentView());
      const int tab = view != nullptr ? view->currentTab() : -9;
      const std::string tag = std::string(paramSpec(w.first).name) + " (" + std::to_string(sz.x) + " x " + std::to_string(sz.y) + ")";
      if (w.second < 0) {  // aucune commande visible : onglet MATRIX gardé, la rangée le dit
        ++noneN;
        if (tab != sbd::testsupport::soundTab(*o.m, "MATRIX") || page->rowNote(row) != "not shown on a page") ++noneBad, fail("destination sans commande : " + tag);
        continue;
      }
      ++cases;
      if (tab != w.second) {
        ++tabBad;
        fail("onglet " + std::to_string(tab) + " au lieu de " + std::to_string(w.second) + " : " + tag);
        continue;
      }
      juce::Component* ctl = nullptr;
      std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
        if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && ctl == nullptr && b->boundId() == w.first && c.isShowing()) ctl = &c;
        for (auto* ch : c.getChildren()) walk(*ch);
      };
      walk(*o.m);
      if (ctl == nullptr || !o.m->isVisibleInEditor(ctl)) {
        ++visBad;
        fail("commande hors de la fenetre : " + tag);
      }
      auto* fl = view != nullptr ? findById(*view, "sd.locator") : nullptr;
      if (fl == nullptr || !fl->isVisible() || ctl == nullptr || !fl->getBounds().contains(view->getLocalArea(ctl, ctl->getLocalBounds()))) {
        ++flashBad;
        fail("cadre de reperage absent ou mal place : " + tag);
      }
    }
  }
  const bool ok = pagesSeen == 3 && cases == 6 && tabBad == 0 && visBad == 0 && flashBad == 0 && noneN == 2 && noneBad == 0;
  if (tensor) {
    tk::info("T2-UI-01 MX-NAV-01 : TENSOR B, %d destinations visibles, %d absentes, erreurs %d %s",
             cases, noneN, tabBad + visBad + flashBad + noneBad, first.c_str());
    return ok;
  }
  const bool all = ok && tensorNavigation();
  TK_CHECK(all);
  tk::result("MX-NAV-01", all,
             "1440 x 900 et 1920 x 1200 : destinations de WAVETABLE, MODULATION et PROCESS (%d pages trouvees) : %d clics, mauvais onglet %d, commande hors de "
             "la fenetre %d, cadre de reperage absent %d ; destination sans commande visible : %d clics, onglet change ou rangee muette %d%s%s",
             pagesSeen, cases, tabBad, visBad, flashBad, noneN, noneBad, first.empty() ? "" : " ; premier : ", first.c_str());
  return all;
}

static bool tensorNavigation() {
  static const bool ok = matrixNavigation(true);
  return ok;
}

void testR2OMatrixNav() { matrixNavigation(false); }

// ---------------------------------------------------------------------------------------------------------------- O-1k
// Essai en main du propriétaire du 2026-12-03 (20 h 59) et décisions de 21 h 04 ; critères écrits avant le code dans
// O-MODULATION/README.md (O-1k).
namespace {
// point du tracé de l'anneau k (dans sa course), à l'intérieur du bouton (rayon r) : loin de toute tolérance d'anneau
juce::Point<float> insidePointOf(ContinuousControl& k, int ring, float frac) {
  const auto ka = k.knobBox();
  const auto c = ka.getCentre();
  // angles de la course : on cherche dans les angles du bouton le point où ringAt rendrait k au rayon de l'anneau
  float best = 0.0f;
  int hits = 0;
  float sum = 0.0f;
  const float rOut = std::min(ka.getWidth(), ka.getHeight()) * 0.5f + 12.0f;
  for (int i = 0; i <= 720; ++i) {
    const float a = -2.4f + 4.8f * static_cast<float>(i) / 720.0f;
    for (float rr = rOut * 0.6f; rr <= rOut; rr += 0.25f) {
      const juce::Point<float> p(c.x + rr * std::sin(a), c.y - rr * std::cos(a));
      if (k.ringAt(p) == ring) {
        sum += a;
        ++hits;
        if (hits == 1) best = a;
        break;
      }
    }
  }
  const float a = hits > 0 ? (frac < 0.0f ? best : sum / static_cast<float>(hits)) : 0.0f;
  // juste à l'intérieur de l'anneau intérieur, hors de sa tolérance (là où l'on vise un anneau sans le toucher)
  const auto size = k.density() == Density::XL ? sbd::r2::NexusSize::XL : (k.density() == Density::Micro ? sbd::r2::NexusSize::Micro : sbd::r2::NexusSize::S);
  const auto g0 = sbd::r2::nexusRingGeo(ka, size, 0);
  const float r = g0.radius - std::max(2.5f, g0.thickness) - 2.0f;
  return {c.x + r * std::sin(a), c.y - r * std::cos(a)};
}
}  // namespace

void testR2OAltNearest() {
  std::fprintf(stderr, "[R2-O : Alt + glisser, anneau le plus proche (MO-ALT-02)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-ALT-02", false, "editeur indisponible");
    return;
  }
  // Adaptation declaree (decision du proprietaire du 2026-12-08 : « Tous les potards off doivent etre dans cette position
  // avec impossibilite de tourner le potard ») : avec la table Saw par defaut, l'axe X est OFF, donc verrouille ; le geste
  // se verifie sur une table dont l'axe X est disponible, comme le banc DAY-RINGS. Critere inchange.
  TK_CHECK(o.p->setBank("factory:basic"));
  o.set(ParamId::WtX, 0.5f);
  // trois liaisons aux courses disjointes (angles différents) : Macro1 vers le haut, Macro2 vers le bas (profondeur
  // négative), LFO1 bipolaire étroit autour de la Base ; l'ordre des anneaux est l'ordre de la matrice
  const struct {
    ModSource s;
    float d;
  } ls[] = {{ModSource::Macro1, 0.2f}, {ModSource::Macro2, -0.2f}, {ModSource::Lfo1, 0.45f}};  // LFO1 : course la plus large, seul au-delà de ±0,2
  for (const auto& l : ls) {
    ModRoute r;
    r.source = l.s;
    r.dest = ParamId::WtX;
    r.depth = l.d;
    o.p->modAdd(r);
  }
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<std::pair<ContinuousControl*, std::string>> knobs;
  if (auto* k = o.product(ParamId::WtX)) knobs.push_back({k, "produit"});
  const bool prod = !knobs.empty();
  knobs.push_back({o.sheet(ParamId::WtX, Density::XL), "XL"});
  knobs.push_back({o.sheet(ParamId::WtX, Density::S), "S"});
  auto* hp = o.param(ParamId::WtX);
  GestO gest;
  hp->addListener(&gest);
  const auto depths = [&] {
    std::vector<float> d;
    for (const auto& r : o.p->currentMod().routes)
      if (r.dest == ParamId::WtX) d.push_back(r.depth);
    return d;
  };
  int cases = 0, pickBad = 0, otherBad = 0, depthBad = 0, undoBad = 0, gestBad = 0, ringBad = 0, centreBad = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  for (auto& [k, tag] : knobs) {
    for (int ring = 0; ring < 3; ++ring) {
      o.refresh(k);
      // anneaux 0 et 1 : milieu de leur course (un seul côté de la Base) ; anneau 2 : bout de sa course, où il est seul
      const auto p = insidePointOf(*k, ring, ring == 2 ? -1.0f : 0.0f);
      ++cases;
      if (k->ringAt(p) >= 0) {
        ++ringBad, fail(tag + " : point de l'anneau " + std::to_string(ring) + " dans la tolerance d'un anneau");
        continue;
      }
      const auto before = o.p->currentMod();
      const auto d0 = depths();
      gest.n = 0;
      k->mouseDown(mouseMods(*k, p, p, false, kAlt));
      if (k->heldRing() != ring) ++pickBad, fail(tag + " : anneau " + std::to_string(ring) + " vise, " + std::to_string(k->heldRing()) + " pris");
      k->mouseDrag(mouseMods(*k, p + juce::Point<float>(0.0f, -30.0f), p, true, kAlt));
      k->mouseUp(mouseMods(*k, p + juce::Point<float>(0.0f, -30.0f), p, true, kAlt));
      const auto d1 = depths();
      if (d0.size() != 3 || d1.size() != 3) {  // jamais de lecture hors de la liste : un echec net, pas un arret de la suite
        ++otherBad, fail(tag + " : " + std::to_string(d0.size()) + " puis " + std::to_string(d1.size()) + " liaisons au lieu de 3");
        if (!(o.p->currentMod() == before)) o.p->undo();
        continue;
      }
      const float want = juce::jlimit(-1.0f, 1.0f, d0[static_cast<size_t>(ring)] + static_cast<float>(30.0 / tok::dragPixelsFull));
      if (std::abs(d1[static_cast<size_t>(ring)] - want) > 1e-3f) ++depthBad, fail(tag + " : profondeur de l'anneau " + std::to_string(ring) + " " + std::to_string(d1[static_cast<size_t>(ring)]));
      for (int j = 0; j < 3; ++j)
        if (j != ring && std::abs(d1[static_cast<size_t>(j)] - d0[static_cast<size_t>(j)]) > 1e-6f) ++otherBad, fail(tag + " : anneau " + std::to_string(j) + " change");
      if (gest.n != 0) ++gestBad;
      if (!(o.p->currentMod() == before)) o.p->undo();  // n'annuler que ce que le geste a change (sinon l'Undo defait la preparation)
      if (!(o.p->currentMod() == before)) ++undoBad, fail(tag + " : un Undo ne rend pas la matrice");
    }
    // centre du bouton : anneau intérieur
    o.refresh(k);
    const auto c = k->knobBox().getCentre();
    ++cases;
    const auto before = o.p->currentMod();
    k->mouseDown(mouseMods(*k, c, c, false, kAlt));
    if (k->heldRing() != 0) ++centreBad, fail(tag + " : centre, anneau " + std::to_string(k->heldRing()));
    k->mouseUp(mouseMods(*k, c, c, false, kAlt));
    if (!(o.p->currentMod() == before)) ++centreBad, fail(tag + " : Alt + clic au centre a change la matrice");
  }
  hp->removeListener(&gest);
  const bool ok = prod && cases == 12 && pickBad == 0 && otherBad == 0 && depthBad == 0 && undoBad == 0 && gestBad == 0 && ringBad == 0 && centreBad == 0;
  TK_CHECK(ok);
  tk::result("MO-ALT-02", ok,
             "WT X a trois liaisons (Macro1, Macro2, LFO1), bouton du produit %d, XL et S : %d cas ; Alt + clic dans le bouton face a la course de "
             "l'anneau k : point dans une tolerance d'anneau %d, mauvais anneau pris %d, profondeur de k fausse %d, autre liaison changee %d, un Undo "
             "insuffisant %d, gestes hote %d ; centre : anneau interieur manque ou matrice changee %d%s%s",
             prod ? 1 : 0, cases, ringBad, pickBad, depthBad, otherBad, undoBad, gestBad, centreBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testR2ONoDuplicate() {
  std::fprintf(stderr, "[R2-O : source deja reliee, l'existante est reprise (MO-DUP-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-DUP-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  o.m->setInspectorOpen(true);
  o.m->inspector().show(ParamId::WtX);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  ModRoute r0;
  r0.source = ModSource::Lfo1;
  r0.dest = ParamId::WtX;
  r0.depth = 0.25f;
  const std::uint32_t id0 = o.p->modAdd(r0).id;
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  int paths = 0, dupBad = 0, tickBad = 0, ctrlBad = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  // un Redo en attente : toute nouvelle transaction l'effacerait (aucune entrée d'Undo = Redo encore possible)
  const auto armRedo = [&] {
    ModRoute x;
    x.source = ModSource::Macro4;
    x.dest = ParamId::WtLevel;
    x.depth = 0.1f;
    o.p->modAdd(x);
    o.p->undo();
  };
  const auto attempt = [&](const std::string& name, const std::function<void()>& act) {
    ++paths;
    armRedo();
    const auto before = o.p->currentMod();
    act();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (!(o.p->currentMod() == before) || !o.p->canRedo()) ++dupBad, fail(name + " : liaison ajoutee ou transaction");
  };
  // (1) dépôt de la poignée LFO1 sur WT X (page ENGINES)
  auto* knob = o.product(ParamId::WtX);
  if (knob == nullptr) {
    tk::result("MO-DUP-01", false, "bouton WT X absent");
    return;
  }
  const auto pos = o.m->getLocalArea(knob, knob->getLocalBounds()).getCentre();
  attempt("depot", [&] { o.m->itemDropped(juce::DragAndDropTarget::SourceDetails(modDragDescription(ModSource::Lfo1), nullptr, pos)); });
  // (2) « Modulate by » : LFO1 coché, et le choisir n'ajoute rien
  knob->tick();
  int lfo1Id = 0, lfo2Id = 0;
  bool lfo1Ticked = false, lfo2Ticked = true;
  std::function<void(const juce::PopupMenu&, bool)> find = [&](const juce::PopupMenu& mm, bool inBy) {
    for (juce::PopupMenu::MenuItemIterator it(mm); it.next();) {
      const auto& item = it.getItem();
      if (inBy && item.text == "LFO1") lfo1Id = item.itemID, lfo1Ticked = item.isTicked;
      if (inBy && item.text == "LFO2") lfo2Id = item.itemID, lfo2Ticked = item.isTicked;
      if (item.subMenu != nullptr) find(*item.subMenu, item.text == "Modulate by");
    }
  };
  find(knob->buildMenu(), false);
  if (!lfo1Ticked || lfo2Ticked) ++tickBad, fail("Modulate by : LFO1 coche " + std::string(lfo1Ticked ? "oui" : "non") + ", LFO2 coche " + (lfo2Ticked ? "oui" : "non"));
  if (lfo1Id > 0) attempt("Modulate by", [&] { knob->menuChosen(lfo1Id); });
  else ++dupBad, fail("Modulate by : LFO1 absent");
  // (3) Inspector et (4) vue TABLE de l'ENGINEERING : boutons d'ajout dont la liste de sources est sur LFO1 et la
  // destination sur WT X (réglages par défaut des deux panneaux)
  o.m->showSpace(2);
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<ActionCell*> adds;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* b = dynamic_cast<ActionCell*>(&c); b != nullptr && c.getParentComponent() != nullptr) {
      bool lfo = false;
      for (auto* sib : c.getParentComponent()->getChildren())
        if (auto* cb = dynamic_cast<juce::ComboBox*>(sib); cb != nullptr && cb->getSelectedId() == static_cast<int>(ModSource::Lfo1) && cb->getText() == "LFO1") lfo = true;
      // boutons d'ajout seulement (les rangées de la TABLE ont aussi une liste de sources et des boutons REMOVE)
      const auto t = b->getButtonText();
      const bool isAdd = t == nomenclatureText("inspector.add", nomen::kOut, "+ Modulation") || t == nomenclatureText("eng.mod.add", nomen::kOut, "Ajouter");
      if (lfo && isAdd && b->onClick) adds.push_back(b);
    }
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  walk(*o.m);
  if (adds.size() != 2) ++dupBad, fail("boutons d'ajout de l'Inspector et de la TABLE : " + std::to_string(adds.size()) + " trouves");
  for (auto* b : adds) attempt("bouton " + b->getButtonText().toStdString(), [&] { b->onClick(); });
  // (5) page MATRIX, « + Add link » : LFO1 puis WT X ; l'existante est sélectionnée
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  const auto itemOf = [&](const juce::PopupMenu& mm, const juce::String& text) {
    int id = 0;
    std::function<void(const juce::PopupMenu&)> f = [&](const juce::PopupMenu& m2) {
      for (juce::PopupMenu::MenuItemIterator it(m2); it.next();) {
        if (id == 0 && it.getItem().text == text) id = it.getItem().itemID;
        if (it.getItem().subMenu != nullptr) f(*it.getItem().subMenu);
      }
    };
    f(mm);
    return id;
  };
  if (page == nullptr) {
    ++dupBad, fail("page MATRIX absente");
  } else {
    attempt("MATRIX + Add link", [&] {
      const int row = page->rowCount();
      if (const int s = itemOf(page->cellMenu(row, 1), "LFO1"); s > 0) page->cellMenuChosen(row, 1, s);
      if (const int d = itemOf(page->cellMenu(row, 3), paramSpec(ParamId::WtX).name); d > 0) page->cellMenuChosen(row, 3, d);
    });
    if (page->selectedLink() != id0) ++dupBad, fail("MATRIX : l'existante n'est pas selectionnee");
  }
  // contrôle : une source non reliée s'ajoute toujours (dépôt de LFO2)
  o.m->showSpace(1);
  o.m->showSubTab(1, 0);
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  if (auto* k2 = o.product(ParamId::WtX)) {
    const auto pos2 = o.m->getLocalArea(k2, k2->getLocalBounds()).getCentre();
    const auto n0 = o.p->currentMod().routes.size();
    o.m->itemDropped(juce::DragAndDropTarget::SourceDetails(modDragDescription(ModSource::Lfo2), nullptr, pos2));
    if (o.p->currentMod().routes.size() != n0 + 1) ++ctrlBad, fail("controle : LFO2 non ajoute");
  } else {
    ++ctrlBad, fail("controle : bouton WT X absent");
  }
  const bool ok = tensorMatrixChecks().duplicate && paths == 5 && dupBad == 0 && tickBad == 0 && ctrlBad == 0;
  TK_CHECK(ok);
  tk::result("MO-DUP-01", ok,
             "LFO1 deja relie a WT X : %d chemins d'ajout (depot, Modulate by, Inspector, TABLE, MATRIX + Add link), liaison ajoutee ou transaction %d ; "
             "Modulate by sans LFO1 coche ou avec LFO2 coche %d ; controle (LFO2 non relie s'ajoute) %d%s%s",
             paths, dupBad, tickBad, ctrlBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testR2OFocusKeyboardOnly() {
  std::fprintf(stderr, "[R2-O : cadre de selection au clavier seulement (UI-FOCUS-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("UI-FOCUS-01", false, "editeur indisponible");
    return;
  }
  auto& ctx = o.m->context();
  std::vector<std::pair<std::unique_ptr<juce::Component>, std::string>> cs;
  cs.push_back({std::make_unique<ContinuousControl>(ctx, ParamId::WtX, Form::Rotary, Density::S), "bouton rotatif"});
  cs.push_back({std::make_unique<ContinuousControl>(ctx, ParamId::WtLevel, Form::LinearV, Density::S), "glissiere"});
  cs.push_back({std::make_unique<ValueField>(ctx, ParamId::WtY, "Y", sbd::r2::Domain::Wt), "champ de valeur"});
  cs.push_back({std::make_unique<SynapticTrack>(ctx, ParamId::Lfo1Shape), "liste"});
  int n = 0, clickBad = 0, kbBad = 0, focusLost = 0, wired = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  const auto snap = [](juce::Component& c) { return c.createComponentSnapshot(c.getLocalBounds(), true, 1.0f); };
  const auto same = [](const juce::Image& a, const juce::Image& b) {
    if (a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight()) return false;
    for (int y = 0; y < a.getHeight(); ++y)
      for (int x = 0; x < a.getWidth(); ++x)
        if (a.getPixelAt(x, y) != b.getPixelAt(x, y)) return false;
    return true;
  };
  for (auto& [c, tag] : cs) {
    o.host.addAndMakeVisible(*c);
    c->setBounds(10, 10, tok::nexusS.w + 60, tok::nexusS.h);
    c->toFront(false);
    ++n;
    sbd::ui::focusNoteMouse();
    o.host.grabKeyboardFocus();
    const auto plain = snap(*c);
    // clic souris : JUCE donne le focus au clic puis appelle l'écoute globale (focusNoteMouse)
    c->grabKeyboardFocus();
    sbd::ui::focusNoteMouse();
    if (!c->hasKeyboardFocus(false)) ++focusLost, fail(tag + " : pas de focus clavier apres le clic");
    if (!same(plain, snap(*c))) ++clickBad, fail(tag + " : cadre peint apres un clic souris");
    // Tab
    sbd::ui::focusNoteKeyboard();
    if (same(plain, snap(*c))) ++kbBad, fail(tag + " : aucun cadre apres Tab");
    sbd::ui::focusNoteMouse();
    c->setVisible(false);
  }
  // branchement : l'objet posé sur l'éditeur cache le cadre à un clic et le montre à Tab, sans consommer la touche
  {
    sbd::ui::FocusVisibility fv(*o.m);
    sbd::ui::focusNoteMouse();
    const bool consumed = fv.keyPressed(juce::KeyPress(juce::KeyPress::tabKey), o.m);
    const bool shownAfterTab = sbd::ui::focusvis::shown();
    fv.mouseDown(mouseMods(*o.m, {5.0f, 5.0f}, {5.0f, 5.0f}, false, 0));
    const bool hiddenAfterClick = !sbd::ui::focusvis::shown();
    wired = !consumed && shownAfterTab && hiddenAfterClick ? 1 : 0;
    if (!wired) fail("branchement : Tab consommee " + std::string(consumed ? "oui" : "non") + ", montre " + (shownAfterTab ? "oui" : "non") + ", cache au clic " + (hiddenAfterClick ? "oui" : "non"));
  }
  const bool ok = n == 4 && clickBad == 0 && kbBad == 0 && focusLost == 0 && wired == 1;
  TK_CHECK(ok);
  tk::result("UI-FOCUS-01", ok,
             "%d commandes (bouton rotatif, glissiere, champ de valeur, liste) : cadre peint apres un clic souris %d, aucun cadre apres Tab %d, focus clavier "
             "perdu au clic %d ; branchement sur l'editeur (clic cache, Tab montre sans etre consommee) %d%s%s",
             n, clickBad, kbBad, focusLost, wired, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testR2ORingColour() {
  std::fprintf(stderr, "[R2-O : anneaux magenta (MO-COL-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-COL-01", false, "editeur indisponible");
    return;
  }
  // quatre liaisons de familles différentes sur WT X (trois anneaux et « +1 »)
  const ModSource srcs[] = {ModSource::EnvAmp, ModSource::Lfo1, ModSource::Macro1, ModSource::Velocity};
  for (auto s : srcs) {
    ModRoute r;
    r.source = s;
    r.dest = ParamId::WtX;
    r.depth = 0.3f;
    o.p->modAdd(r);
  }
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* k = o.sheet(ParamId::WtX, Density::XL);
  o.refresh(k);
  const auto img = k->createComponentSnapshot(k->getLocalBounds(), true, 1.0f);
  const auto ringCol = tok::modRing;
  // pixels des anneaux : sur le rayon de chaque anneau, dans la course
  int ringPx = 0, magentaPx = 0, otherSrcPx = 0;
  const auto ka = k->knobBox();
  for (int y = 0; y < img.getHeight(); ++y)
    for (int x = 0; x < img.getWidth(); ++x) {
      const juce::Point<float> p(static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f);
      if (k->ringAt(p) < 0 || ka.reduced(2.0f).contains(p) && p.getDistanceFrom(ka.getCentre()) < ka.getWidth() * 0.3f) continue;
      const auto px = img.getPixelAt(x, y);
      if (px.getSaturation() < 0.25f || px.getBrightness() < 0.25f) continue;  // fond et bords d'anticrénelage
      ++ringPx;
      if (std::abs(px.getHue() - ringCol.getHue()) < 0.03f || std::abs(px.getHue() - ringCol.getHue()) > 0.97f) ++magentaPx;
      for (auto s : srcs)
        if (std::abs(px.getHue() - modSourceColour(s).getHue()) < 0.02f && modSourceColour(s).getSaturation() > 0.2f) ++otherSrcPx;
    }
  // écarts de teinte avec les arcs de valeur des domaines chromatiques, contraste avec la plaque
  const auto hueDeg = [](juce::Colour c) { return c.getHue() * 360.0f; };
  const auto dist = [](float a, float b) {
    const float d = std::abs(a - b);
    return std::min(d, 360.0f - d);
  };
  float minHue = 360.0f;
  for (auto d : {sbd::r2::Domain::Wt, sbd::r2::Domain::Fm, sbd::r2::Domain::Cross, sbd::r2::Domain::Mod})
    minHue = std::min(minHue, dist(hueDeg(ringCol), hueDeg(sbd::r2::domainColour(d))));
  const auto lum = [](juce::Colour c) {
    const auto ch = [](float v) { return v <= 0.03928f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f); };
    return 0.2126f * ch(c.getFloatRed()) + 0.7152f * ch(c.getFloatGreen()) + 0.0722f * ch(c.getFloatBlue());
  };
  const float contrast = (lum(ringCol) + 0.05f) / (lum(tok::panel) + 0.05f);
  const float neutralSat = sbd::r2::domainColour(sbd::r2::Domain::Neutral).getSaturation();
  const bool pixOk = ringPx > 40 && magentaPx * 100 >= ringPx * 95;
  const bool ok = pixOk && minHue >= 60.0f && contrast >= 3.0f && ringCol.getSaturation() > neutralSat + 0.4f;
  TK_CHECK(ok);
  tk::result("MO-COL-01", ok,
             "bouton XL, quatre liaisons (enveloppe, LFO, macro, MIDI) : %d pixels francs d'anneau, dont magenta %d (seuil 95 %%) ; couleur %s : ecart de "
             "teinte minimal avec les arcs WT, FM, CROSS, MOD %.0f deg (seuil 60), contraste sur la plaque %.2f:1 (seuil 3), saturation %.2f contre %.2f "
             "pour le domaine neutre (achromatique)",
             ringPx, magentaPx, ringCol.toDisplayString(false).toRawUTF8(), static_cast<double>(minHue), static_cast<double>(contrast),
             static_cast<double>(ringCol.getSaturation()), static_cast<double>(neutralSat));
  (void)otherSrcPx;
}

// ---------------------------------------------------------------------------------------------------------------- MM-2
// MM2-04, partie interface (critères : docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm2/README.md, écrits avant le code)
void testMM2Ui() {
  std::fprintf(stderr, "[MM-2 : attaque a 0 ms, boutons et hote (MM2-04)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MM2-04", false, "editeur indisponible");
    return;
  }
  const ParamId ids[] = {ParamId::AmpAttack, ParamId::EnvWtAttack, ParamId::EnvFmAttack, ParamId::EnvAux1Attack, ParamId::EnvAux2Attack};
  int hostBad = 0, rtN = 0, rtBad = 0, dragBad = 0, textBad = 0, entryBad = 0, ringBad = 0;
  double rtWorst = 0.0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  for (auto id : ids) {
    const auto& sp = paramSpec(id);
    auto* hp = o.param(id);
    const std::string sid = sp.stableId;
    // plage hôte commençant à 0
    if (hp->getNormalisableRange().start != 0.0f || hp->convertFrom0to1(0.0f) != 0.0f) ++hostBad, fail(sid + " : plage hote");
    // aller-retour valeur -> position -> valeur sur toute la plage (relatif 1e-6 ; absolu pour 0)
    for (int k = 0; k <= 200; ++k) {
      const double v = k == 0 ? 0.0 : 1e-6 * std::pow(static_cast<double>(sp.maxValue) / 1e-6, static_cast<double>(k) / 200.0);
      const float n = hp->convertTo0to1(static_cast<float>(v));
      const double back = hp->convertFrom0to1(n);
      const double err = v == 0.0 ? std::abs(back) : std::abs(back - v) / v;
      rtWorst = std::max(rtWorst, err);
      ++rtN;
      if (err > 1e-6) ++rtBad, fail(sid + " : aller-retour a " + std::to_string(v) + " s (ecart " + std::to_string(err) + ")");
    }
    // bouton tiré tout en bas : 0, affiché « 0 ms »
    o.set(id, 0.3f * sp.maxValue);
    auto* k = o.sheet(id, Density::S);
    o.refresh(k);
    const auto c = k->knobBox().getCentre();
    k->mouseDown(mouseMods(*k, c, c, false, 0));
    k->mouseDrag(mouseMods(*k, c + juce::Point<float>(0.0f, 2000.0f), c, true, 0));
    k->mouseUp(mouseMods(*k, c + juce::Point<float>(0.0f, 2000.0f), c, true, 0));
    if (o.value(id) != 0.0f) ++dragBad, fail(sid + " : bouton en bas = " + std::to_string(o.value(id)));
    if (displayValue(id, 0.0f) != "0 ms") ++textBad, fail(sid + " : affichage de 0 = " + displayValue(id, 0.0f).toStdString());
    // saisie de 0
    o.set(id, 0.3f * sp.maxValue);
    o.refresh(k);
    k->beginNumericEntry();
    bool typed = false;
    for (auto* ch : k->getChildren())
      if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) {
        te->setText("0", false);
        if (te->onReturnKey) te->onReturnKey();
        typed = true;
      }
    if (!typed || o.value(id) != 0.0f) ++entryBad, fail(sid + " : saisie de 0 = " + std::to_string(o.value(id)));
  }
  // modulation depuis une Base 0 : valeur Effective du moteur = extrémité calculée pour l'anneau (modReach)
  o.set(ParamId::AmpAttack, 0.0f);
  o.set(ParamId::Macro1, 1.0f);
  ModRoute r;
  r.source = ModSource::Macro1;
  r.dest = ParamId::AmpAttack;
  r.depth = 0.25f;
  o.p->modAdd(r);
  o.blocks(40);
  const float eff = o.p->telemetry().effective[static_cast<size_t>(idx(ParamId::AmpAttack))].load();
  const float reach = modReach(ParamId::AmpAttack, 0.0f, 0.25f);
  const double ringErr = std::abs(static_cast<double>(eff) - reach) / std::max(1e-9, static_cast<double>(reach));
  if (!(eff > 0.0f) || ringErr > 1e-6) ++ringBad, fail("anneau depuis 0 : moteur " + std::to_string(eff) + " s, anneau " + std::to_string(reach) + " s");
  const bool ok = hostBad == 0 && rtN == 1005 && rtBad == 0 && dragBad == 0 && textBad == 0 && entryBad == 0 && ringBad == 0;
  TK_CHECK(ok);
  tk::result("MM2-04", ok,
             "5 attaques : plage hote non nulle en bas %d ; aller-retour valeur -> position -> valeur %d points, hors 1e-6 %d (pire %.1e) ; "
             "bouton tire en bas different de 0 %d ; affichage de 0 different de \"0 ms\" %d ; saisie de 0 refusee %d ; modulation +25 %% "
             "depuis 0 : moteur %.6f s, anneau %.6f s, ecart relatif %.1e (<= 1e-6)%s%s",
             hostBad, rtN, rtBad, rtWorst, dragBad, textBad, entryBad, static_cast<double>(eff), static_cast<double>(reach), ringErr,
             first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------------------------------------------------------- Q-1
// PRE-DIRTY-01 (critère écrit avant la correction : docs/ARCH-UI-04-R2/Q-DEFAUTS-3-DEC/README.md)
void testPresetNotDirtyAfterLoad() {
  std::fprintf(stderr, "[Q-1 : preset non marque modifie apres chargement (PRE-DIRTY-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("PRE-DIRTY-01", false, "editeur indisponible");
    return;
  }
  int n = 0, dirtyBad = 0, ctrlBad = 0;
  std::string first;
  for (const auto& info : o.p->presets()) {
    if (!info.factory) continue;
    ++n;
    if (!o.p->loadPreset(info)) {
      ++dirtyBad;
      if (first.empty()) first = info.name + " : chargement refuse";
      continue;
    }
    o.blocks(20);
    for (int i = 0; i < 10; ++i) o.m->refreshNow();
    if (o.p->dirty()) {
      ++dirtyBad;
      if (first.empty()) first = info.name + " : marque modifie sans reglage";
    }
  }
  // (b) l'hôte renvoie à l'identique la valeur de chaque paramètre ; (c) il renvoie une valeur différente
  int echoBad = 0, diffBad = 0;
  for (const auto& info : o.p->presets()) {
    if (!info.factory) continue;
    o.p->loadPreset(info);
    for (auto* prm : o.p->getParameters()) {
      const float v = prm->getValue();
      prm->setValue(v);
      prm->sendValueChangedMessageToListeners(v);  // comme le fait l'enveloppe VST3 de JUCE pour une valeur venue de l'hôte
    }
    if (o.p->dirty()) {
      ++echoBad;
      if (first.empty()) first = info.name + " : marque modifie par un renvoi a l'identique";
    }
    auto* prm = o.param(ParamId::WtX);
    const float v = prm->getValue() < 0.5f ? prm->getValue() + 0.1f : prm->getValue() - 0.1f;
    prm->setValue(v);
    prm->sendValueChangedMessageToListeners(v);
    if (!o.p->dirty()) {
      ++diffBad;
      if (first.empty()) first = info.name + " : valeur differente renvoyee par l'hote, non marque";
    }
  }
  // contrôle : un réglage de l'utilisateur marque le preset modifié
  o.p->loadPreset(o.p->presets().front());
  // Adaptation declaree (decision du proprietaire du 2026-12-08, potards OFF verrouilles) : selon la table du preset,
  // WT X peut etre OFF donc verrouille ; le controle tourne le premier bouton du produit qui reste manipulable.
  for (int i = 0; i < 4; ++i) o.refreshNow();  // etat OFF des commandes mis a jour pour la table du preset
  ContinuousControl* editable = nullptr;
  for (ParamId id : {ParamId::WtX, ParamId::WtLevel, ParamId::Op1Ratio}) {
    // A2 : voir le candidat avant de le chercher, sans déverrouiller un axe OFF.
    const auto tab = sbd::testsupport::soundTab(*o.m, id == ParamId::Op1Ratio ? "FM" : "WAVETABLE");
    o.m->showSubContext(1, tab, id == ParamId::WtLevel ? 2 : 0);
    o.refreshNow();
    if (auto* x = o.product(id); x != nullptr && x->isValueEditable()) {
      editable = x;
      break;
    }
  }
  if (auto* k = editable) {
    o.refresh(k);
    const auto c = k->knobBox().getCentre();
    k->mouseDown(mouseMods(*k, c, c, false, 0));
    k->mouseDrag(mouseMods(*k, c + juce::Point<float>(0.0f, -30.0f), c, true, 0));
    k->mouseUp(mouseMods(*k, c + juce::Point<float>(0.0f, -30.0f), c, true, 0));
    if (!o.p->dirty()) ++ctrlBad;
  } else {
    ++ctrlBad;
  }
  const bool ok = n > 0 && dirtyBad == 0 && echoBad == 0 && diffBad == 0 && ctrlBad == 0;
  TK_CHECK(ok);
  tk::result("PRE-DIRTY-01", ok,
             "%d presets d'usine charges, editeur ouvert, 20 blocs et 10 rafraichissements : marques modifies sans reglage %d ; "
             "(b) renvoi a l'identique de chaque parametre par l'hote : marques %d ; (c) valeur differente renvoyee : non marques %d ; "
             "controle (bouton tourne ensuite : marque modifie) %s%s%s",
             n, dirtyBad, echoBad, diffBad, ctrlBad == 0 ? "oui" : "NON", first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------------------------------------------------------- Q-2
// MO-DUP-02 (critère écrit avant le code : docs/ARCH-UI-04-R2/Q-DEFAUTS-3-DEC/README.md)
void testNoDuplicateByEdit() {
  std::fprintf(stderr, "[Q-2 : pas de doublon par changement de source ou de destination (MO-DUP-02)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-DUP-02", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  const auto add = [&](ModSource s, ParamId d) {
    ModRoute r;
    r.source = s;
    r.dest = d;
    r.depth = 0.2f;
    return o.p->modAdd(r).id;
  };
  add(ModSource::Lfo1, ParamId::WtX);
  const auto idB = add(ModSource::Lfo2, ParamId::WtX);
  add(ModSource::Lfo1, ParamId::WtY);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  int paths = 0, dupBad = 0, ctrlBad = 0;
  std::string first;
  const auto fail = [&](const std::string& s) {
    if (first.empty()) first = s;
  };
  const auto armRedo = [&] {
    ModRoute x;
    x.source = ModSource::Macro4;
    x.dest = ParamId::WtLevel;
    x.depth = 0.1f;
    o.p->modAdd(x);
    o.p->undo();
  };
  const auto refused = [&](const std::string& name, const std::function<void()>& act) {
    ++paths;
    armRedo();
    const auto before = o.p->currentMod();
    act();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (!(o.p->currentMod() == before) || !o.p->canRedo()) ++dupBad, fail(name + " : doublon cree ou transaction");
  };
  const auto accepted = [&](const std::string& name, const std::function<void()>& act, const std::function<bool()>& done) {
    const auto before = o.p->currentMod();
    act();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (!done()) ++ctrlBad, fail(name + " : changement libre refuse");
    if (!(o.p->currentMod() == before)) o.p->undo();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
  };
  const auto routeOf = [&](std::uint32_t id) {
    std::optional<ModRoute> r;
    for (const auto& x : o.p->currentMod().routes)
      if (x.id == id) r = x;
    return r;
  };
  // page MATRIX
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  const auto itemOf = [&](const juce::PopupMenu& mm, const juce::String& text) {
    int id = 0;
    std::function<void(const juce::PopupMenu&)> f = [&](const juce::PopupMenu& m2) {
      for (juce::PopupMenu::MenuItemIterator it(m2); it.next();) {
        if (id == 0 && it.getItem().text == text) id = it.getItem().itemID;
        if (it.getItem().subMenu != nullptr) f(*it.getItem().subMenu);
      }
    };
    f(mm);
    return id;
  };
  const auto rowOf = [&](std::uint32_t id) {
    for (int r = 0; r < page->rowCount(); ++r)
      if (page->rowId(r) == id) return r;
    return -1;
  };
  if (page == nullptr) {
    ++dupBad, fail("page MATRIX absente");
  } else {
    // Source : LFO2 -> WT X devient LFO1 -> WT X (déjà relié) ; contrôle : LFO3
    refused("MATRIX Source", [&] {
      const int row = rowOf(idB);
      page->cellMenuChosen(row, 1, itemOf(page->cellMenu(row, 1), "LFO1"));
    });
    accepted("MATRIX Source", [&] {
      const int row = rowOf(idB);
      page->cellMenuChosen(row, 1, itemOf(page->cellMenu(row, 1), "LFO3"));
    }, [&] { auto r = routeOf(idB); return r && r->source == ModSource::Lfo3; });
    // Destination : LFO2 -> WT X devient LFO2 -> ... : on part de LFO1 -> WT Y vers WT X (déjà relié) ; contrôle : WT Z
    std::uint32_t idC = 0;
    for (const auto& x : o.p->currentMod().routes)
      if (x.source == ModSource::Lfo1 && x.dest == ParamId::WtY) idC = x.id;
    refused("MATRIX Destination", [&] {
      const int row = rowOf(idC);
      page->cellMenuChosen(row, 3, itemOf(page->cellMenu(row, 3), paramSpec(ParamId::WtX).name));
    });
    accepted("MATRIX Destination", [&] {
      const int row = rowOf(idC);
      page->cellMenuChosen(row, 3, itemOf(page->cellMenu(row, 3), paramSpec(ParamId::WtZ).name));
    }, [&] { auto r = routeOf(idC); return r && r->dest == ParamId::WtZ; });
  }
  // ENGINEERING › MODULATION › TABLE : liste Source de la rangée LFO2 -> WT X
  o.m->showSpace(2);
  o.m->showSubTab(2, 1);
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::function<void(juce::Component&)> tabs = [&](juce::Component& c) {
    if (auto* t = dynamic_cast<TabStrip*>(&c); t != nullptr && c.getComponentID() == "eng.view" && t->onChange) t->onChange(1);
    for (auto* ch : c.getChildren()) tabs(*ch);
  };
  tabs(*o.m);
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  const auto sourceBox = [&]() -> juce::ComboBox* {
    juce::ComboBox* f = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* cb = dynamic_cast<juce::ComboBox*>(&c); cb != nullptr && f == nullptr && cb->getTitle() == "Source" && cb->getSelectedId() == static_cast<int>(ModSource::Lfo2))
        f = cb;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*o.m);
    return f;
  };
  if (auto* cb = sourceBox()) {
    refused("TABLE Source", [&] { cb->setSelectedId(static_cast<int>(ModSource::Lfo1), juce::sendNotificationSync); });
    if (auto* cb2 = sourceBox())
      accepted("TABLE Source", [&] { cb2->setSelectedId(static_cast<int>(ModSource::Lfo4), juce::sendNotificationSync); },
               [&] { auto r = routeOf(idB); return r && r->source == ModSource::Lfo4; });
    else
      ++ctrlBad, fail("TABLE : liste Source de LFO2 absente apres le refus (liste non remise)");
  } else {
    ++dupBad, fail("TABLE : liste Source de la rangee LFO2 introuvable");
  }
  const bool ok = tensorMatrixChecks().duplicateEdit && paths == 3 && dupBad == 0 && ctrlBad == 0;
  TK_CHECK(ok);
  tk::result("MO-DUP-02", ok,
             "%d chemins (MATRIX Source, MATRIX Destination, TABLE Source) vers un couple deja relie : doublon ou transaction %d ; "
             "controles vers un couple libre refuses %d%s%s",
             paths, dupBad, ctrlBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------------------------------------------------------- Q-3
// SPEC-AX-01 (critère écrit avant le code : docs/ARCH-UI-04-R2/Q-DEFAUTS-3-DEC/README.md)
void testSpectrumAxisFixed() {
  std::fprintf(stderr, "[Q-3 : axe du SPECTRUM independant de la frequence d'echantillonnage (SPEC-AX-01)]\n");
  SubdestrucktProcessor p;
  ScopeView sv(p);
  sv.setVisible(true);
  sv.setSize(640, 220);
  sv.setSpectrum(true);
  auto& ring = p.telemetry().scope;
  // capture décimée (une valeur sur deux) : sinus de fréquence f à fs/2, ou bruit, ou silence ; 40 rafraîchissements
  const auto feed = [&](double fsHost, int kind, double f) {
    const double fsDec = fsHost / 2.0;
    double ph = 0.0;
    juce::Random rnd(7);
    for (int it = 0; it < 48; ++it) {
      for (int i = 0; i < (it == 0 ? ScopeRing::kSize : 96); ++i) {
        float v = 0.0f;
        if (kind == 1) v = static_cast<float>(0.5 * std::sin(ph));
        if (kind == 2) v = 0.05f * (rnd.nextFloat() * 2.0f - 1.0f);
        ph += 2.0 * 3.14159265358979323846 * f / fsDec;
        ring.push(v);
      }
      sv.refresh();
    }
    return sv.createComponentSnapshot(sv.getLocalBounds(), true, 1.0f);
  };
  const auto same = [](juce::Colour a, juce::Colour b) {
    return std::abs(a.getRed() - b.getRed()) + std::abs(a.getGreen() - b.getGreen()) + std::abs(a.getBlue() - b.getBlue()) <= 6;
  };
  // colonnes de la grille forte (bords, 100, 1k, 10k) : couleur gridStrong sur >= 60 % des lignes de la bande médiane
  const auto gridCols = [&](const juce::Image& im) {
    std::vector<int> cols;
    const int y0 = im.getHeight() * 40 / 100, y1 = im.getHeight() * 70 / 100;
    for (int x = 0; x < im.getWidth(); ++x) {
      int n = 0;
      for (int y = y0; y < y1; ++y)
        if (same(im.getPixelAt(x, y), sbd::r2::tok2::gridStrong)) ++n;
      if (n * 10 >= (y1 - y0) * 6) cols.push_back(x);
    }
    return cols;
  };
  // sommet de la trace : plus haut pixel différent de l'image silencieuse (moyenne des colonnes à cette hauteur)
  const auto peakCol = [&](const juce::Image& a, const juce::Image& s) {
    for (int y = 0; y < a.getHeight(); ++y) {
      int sum = 0, n = 0;
      for (int x = 0; x < a.getWidth(); ++x)
        if (!same(a.getPixelAt(x, y), s.getPixelAt(x, y))) sum += x, ++n;
      if (n > 0) return static_cast<double>(sum) / n;
    }
    return -1.0;
  };
  const double rates[] = {44100.0, 48000.0, 88200.0, 96000.0};
  const double freqs[] = {1000.0, 5000.0, 10000.0};
  std::vector<std::vector<int>> grids;
  double worstA = 0.0, worstB = 0.0;
  int beyond = 0;
  std::string detail;
  std::vector<std::array<double, 3>> peaks;
  for (double fs : rates) {
    p.prepareToPlay(fs, 256);
    const auto silent = feed(fs, 0, 0.0);
    const auto g = gridCols(silent);
    grids.push_back(g);
    // traits majeurs : les colonnes de grille internes (hors bords), regroupées si un trait couvre 2 colonnes
    std::vector<double> major;
    for (size_t i = 0; i < g.size(); ++i) {
      if (!major.empty() && g[i] - static_cast<int>(major.back()) <= 1) continue;
      major.push_back(g[i]);
    }
    // attendu : bord gauche, 100, 1k, 10k, bord droit
    const bool gridOk = major.size() == 5;
    const double x1k = gridOk ? major[2] : 0.0, x10k = gridOk ? major[3] : 0.0;
    if (!gridOk && detail.empty()) detail = "grille non reconnue a " + std::to_string(static_cast<int>(fs)) + " Hz (" + std::to_string(major.size()) + " traits)";
    std::array<double, 3> pk{};
    for (int i = 0; i < 3; ++i) {
      const auto img = feed(fs, 1, freqs[i]);
      pk[static_cast<size_t>(i)] = peakCol(img, silent);
      if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0 && i == 0) {  // preuve visuelle : 1 kHz
        juce::PNGImageFormat png;
        juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("q3-spectre-1k-" + juce::String(static_cast<int>(fs)) + ".png"));
        if (os.openedOk()) {
          os.setPosition(0);
          os.truncate();
          png.writeImageToStream(img, os);
        }
      }
      if (gridOk) {
        const double expect = x1k + (x10k - x1k) * std::log10(freqs[i] / 1000.0);
        worstA = std::max(worstA, std::abs(pk[static_cast<size_t>(i)] - expect));
      }
    }
    peaks.push_back(pk);
    // (d) au-delà de fs/4 : aucun pixel de trace (bruit large bande contre silence)
    if (gridOk && fs / 4.0 < 20000.0) {
      const auto noise = feed(fs, 2, 0.0);
      if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0) {  // preuve visuelle (jugement du propriétaire)
        juce::PNGImageFormat png;
        juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("q3-spectre-bruit-" + juce::String(static_cast<int>(fs)) + ".png"));
        if (os.openedOk()) {
          os.setPosition(0);
          os.truncate();
          png.writeImageToStream(noise, os);
        }
      }
      const int xl = static_cast<int>(std::ceil(x1k + (x10k - x1k) * std::log10(fs / 4.0 / 1000.0))) + 2;
      for (int x = xl; x < static_cast<int>(major[4]); ++x)
        for (int y = 0; y < noise.getHeight(); ++y)
          if (!same(noise.getPixelAt(x, y), silent.getPixelAt(x, y))) ++beyond;
    }
  }
  for (int i = 0; i < 3; ++i) {
    double lo = 1e9, hi = -1e9;
    for (const auto& pk : peaks) lo = std::min(lo, pk[static_cast<size_t>(i)]), hi = std::max(hi, pk[static_cast<size_t>(i)]);
    worstB = std::max(worstB, hi - lo);
  }
  bool gridSame = true;
  for (const auto& g : grids) gridSame = gridSame && g == grids.front();
  const bool ok = detail.empty() && worstA <= 2.0 && worstB <= 2.0 && gridSame && beyond == 0;
  TK_CHECK(ok);
  char cols[160];
  std::snprintf(cols, sizeof cols, "1k %.1f/%.1f/%.1f/%.1f ; 10k %.1f/%.1f/%.1f/%.1f", peaks[0][0], peaks[1][0], peaks[2][0], peaks[3][0], peaks[0][2], peaks[1][2],
                peaks[2][2], peaks[3][2]);
  tk::result("SPEC-AX-01", ok,
             "ScopeView 640 x 220, sinus 1k / 5k / 10k a 44,1 / 48 / 88,2 / 96 kHz : (a) pire ecart a l'axe %.1f px (<= 2) ; (b) pire ecart entre "
             "frequences d'hote %.1f px (<= 2) [sommets : %s] ; (c) grille identique aux 4 frequences : %s ; (d) pixels de trace au-dela de fs/4 : %d%s%s",
             worstA, worstB, cols, gridSame ? "oui" : "non", beyond, detail.empty() ? "" : " ; ", detail.c_str());
}

// ================================================================ MX-LAY-01 (O-2e) : mise en page de la page MATRIX
// Critère enregistré le 2026-12-03 à 17 h 46 ; précisions écrites à 23 h 27, avant toute mesure et tout code
// (O-MODULATION/README.md, « O-2e »).
void testR2OMatrixLayout() {
  std::fprintf(stderr, "[R2-O : page MATRIX, mise en page a toutes les tailles et tous les zooms (MX-LAY-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-LAY-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr) {
    tk::result("MX-LAY-01", false, "page MATRIX absente");
    return;
  }
  const auto cellFont = uiFont(tok::fontLabel);
  const auto width = [&](const juce::String& t) { return juce::GlyphArrangement::getStringWidthInt(cellFont, t); };
  // sources aux noms les plus longs
  std::vector<ModSource> srcs;
  for (int s = 1; s <= legacySources; ++s) srcs.push_back(static_cast<ModSource>(s));
  std::stable_sort(srcs.begin(), srcs.end(), [&](ModSource a, ModSource b) { return width(modSourceLabel(a)) > width(modSourceLabel(b)); });
  // destinations aux textes les plus longs, relevés tels que la page les écrit (par paquets de 64)
  const auto all = matrixDests();
  std::vector<std::pair<int, ParamId>> dw;
  const auto clear = [&] {
    for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
  };
  for (size_t at = 0; at < all.size(); at += 64) {
    clear();
    for (size_t k = at; k < std::min(all.size(), at + 64); ++k) {
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = all[k];
      r.depth = 0.25f;
      o.p->modAdd(r);
    }
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    for (int row = 0; row < page->rowCount(); ++row)
      for (const auto& r : o.p->currentMod().routes)
        if (r.id == page->rowId(row)) dw.push_back({width(page->cell(row, 3)), r.dest});
  }
  std::stable_sort(dw.begin(), dw.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
  const auto fill = [&](int n) {
    clear();
    for (int k = 0; k < n && k < static_cast<int>(dw.size()); ++k) {
      ModRoute r;
      r.source = srcs[static_cast<size_t>(k) % 3];
      r.dest = dw[static_cast<size_t>(k)].second;
      r.depth = k % 2 == 0 ? -1.0f : 1.0f;  // « −100 % » / « +100 % »
      r.via = srcs[static_cast<size_t>(k + 1) % 3];
      r.viaAmount = 1.0f;  // « … · 100 % »
      o.p->modAdd(r);
    }
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
  };
  struct Sz {
    int w, h;
  };
  const Sz sizes[] = {{1920, 1200}, {1440, 900}, {1600, 1000}, {2560, 1600}};
  const int zooms[] = {75, 100, 150};
  int cases = 0, cutCells = 0, cutHead = 0, cutOther = 0, overlaps = 0, outOfPlate = 0, hScroll = 0, unreachable = 0, netSmall = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (int n : {64, 1}) {
    fill(n);
    for (const auto& sz : sizes)
      for (int z : zooms) {
        o.host.setBounds(0, 0, sz.w, sz.h);
        o.m->setBounds(0, 0, sz.w, sz.h);
        o.m->setZoomPercent(z);
        o.m->showSpace(1);
        o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
        o.m->refreshLayout();
        for (int i = 0; i < 3; ++i) o.m->refreshNow();
        ++cases;
        const std::string where = std::to_string(sz.w) + " x " + std::to_string(sz.h) + " a " + std::to_string(z) + " %, " + std::to_string(n) + " liaison(s)";
        if (!page->isShowing()) {
          ++unreachable;
          fail("page cachee, " + where);
          continue;
        }
        // (a) textes entiers
        int byCol[MatrixPage::kColumns] = {};
        for (int row = 0; row < page->rowCount(); ++row)
          for (int c = 0; c < MatrixPage::kColumns; ++c)
            if (!page->cellFits(row, c)) {
              ++cutCells;
              ++byCol[c];
              fail("cellule coupee (" + std::to_string(c) + ") '" + page->cell(row, c).toStdString() + "', " + where);
            }
        if (byCol[1] + byCol[2] + byCol[3] + byCol[4] + byCol[6] > 0)
          tk::info("MX-LAY-01 : %s, tableau %d px : coupees source %d, quantite %d, destination %d, mode %d, via %d", where.c_str(), page->tableBounds().getWidth(),
                   byCol[1], byCol[2], byCol[3], byCol[4], byCol[6]);
        for (int c = 0; c < 7; ++c)
          if (!page->headerFits(c)) ++cutHead, fail("en-tete " + std::to_string(c) + " coupe, " + where);
        if (!page->addLinkFits()) ++cutOther, fail("+ Add link coupe, " + where);
        ModLinksCounter* counter = nullptr;
        std::vector<juce::Component*> parts;
        std::vector<juce::Component*> plates;
        for (auto* ch : page->getChildren()) {
          if (!ch->isVisible()) continue;
          if (auto* k = dynamic_cast<ModLinksCounter*>(ch)) counter = k;
          if (dynamic_cast<Plate*>(ch) != nullptr) plates.push_back(ch);
          else parts.push_back(ch);
        }
        if (counter != nullptr &&
            juce::GlyphArrangement::getStringWidthInt(uiFont(tok::fontMicro + 0.5f, true), counter->text()) > counter->getWidth())
          ++cutOther, fail("compteur coupe, " + where);
        // (b) aucun chevauchement, chaque partie dans une plaque, plaques dans la page
        for (size_t i = 0; i < parts.size(); ++i) {
          bool inPlate = false;
          for (auto* pl : plates) inPlate = inPlate || pl->getBounds().contains(parts[i]->getBounds());
          if (!inPlate) ++outOfPlate, fail("hors plaque : " + parts[i]->getTitle().toStdString() + " " + parts[i]->getBounds().toString().toStdString() + ", " + where);
          for (size_t j = i + 1; j < parts.size(); ++j)
            if (parts[i]->getBounds().intersects(parts[j]->getBounds())) ++overlaps, fail("chevauchement, " + where);
        }
        for (auto* pl : plates)
          if (!page->getLocalBounds().contains(pl->getBounds())) ++outOfPlate, fail("plaque hors de la page, " + where);
        // (c) aucun défilement horizontal ; toute rangée et le réseau atteignables par défilement vertical
        auto& vp = o.m->viewport();
        auto* view = o.m->currentView();
        if (view != nullptr && (view->getWidth() > vp.getMaximumVisibleWidth() || vp.canScrollHorizontally())) ++hScroll, fail("defilement horizontal, " + where);
        for (int row = 0; row < page->rowCount(); ++row) {
          const auto rb = page->rowBounds(row), tb = page->tableBounds();
          if (rb.getX() < tb.getX() || rb.getRight() > tb.getRight()) {
            ++hScroll;
            fail("rangee plus large que le tableau, " + where);
            break;
          }
        }
        if (view != nullptr) {
          const bool fits = view->getHeight() <= vp.getMaximumVisibleHeight();
          if (!fits && !vp.canScrollVertically()) ++unreachable, fail("page plus haute que la fenetre sans defilement, " + where);
          if (!view->getLocalBounds().contains(view->getLocalArea(page, page->getLocalBounds()))) ++unreachable, fail("page hors de la vue, " + where);
        }
        if (page->rowCount() > 0) {
          for (int row : {page->rowCount() - 1, 0}) {
            page->selectLink(page->rowId(row));
            for (int i = 0; i < 2; ++i) o.m->refreshNow();
            if (!page->rowVisible(row)) ++unreachable, fail("rangee " + std::to_string(row) + " inatteignable, " + where);
          }
        }
        if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0 && n == 64 && ((sz.w == 1440 && z == 100) || (sz.w == 2560 && z == 150))) {
          page->selectLink(page->rowId(0));  // preuve visuelle (jugement du propriétaire) : haut du tableau
          for (int i = 0; i < 2; ++i) o.m->refreshNow();
          juce::PNGImageFormat png;
          juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("mx-lay-" + juce::String(sz.w) + "-" + juce::String(z) + ".png"));
          if (os.openedOk()) {
            os.setPosition(0);
            os.truncate();
            png.writeImageToStream(o.m->createComponentSnapshot(o.m->getLocalBounds()), os);
          }
        }
        const auto nb = page->networkBounds();
        if (nb.getWidth() < 240 || nb.getHeight() < 180 || !page->getLocalBounds().contains(nb)) {
          ++netSmall;
          fail("reseau " + nb.toString().toStdString() + ", " + where);
        }
      }
  }
  o.m->setZoomPercent(100);
  const bool ok = tensorMatrixChecks().layout && cases == 24 && cutCells == 0 && cutHead == 0 && cutOther == 0 && overlaps == 0 && outOfPlate == 0 && hScroll == 0 && unreachable == 0 && netSmall == 0;
  TK_CHECK(ok);
  tk::result("MX-LAY-01", ok,
             "%d cas (1920 x 1200, 1440 x 900, 1600 x 1000, 2560 x 1600 ; zooms 75, 100, 150 %% ; 64 liaisons aux textes les plus longs et 1) : cellules coupees %d, "
             "en-tetes coupes %d, compteur ou + Add link coupes %d, chevauchements %d, hors plaque %d, defilement horizontal %d, inatteignable %d, "
             "reseau sous 240 x 180 %d%s%s",
             cases, cutCells, cutHead, cutOther, overlaps, outOfPlate, hScroll, unreachable, netSmall, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ MX-COST-01 (O-2e) : coût de la page MATRIX
// Critère enregistré le 2026-12-03 à 17 h 46 ; précisions écrites à 23 h 35, avant le banc (O-MODULATION/README.md).
void testR2OMatrixCost() {
  std::fprintf(stderr, "[R2-O : page MATRIX, cout (MX-COST-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-COST-01", false, "editeur indisponible");
    return;
  }
  auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(o.host.getPeer());
  o.m->context().matrixPage = true;
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr || peer == nullptr) {
    tk::result("MX-COST-01", false, "page MATRIX ou pair de test absents");
    return;
  }
  const auto dests = matrixDests();
  const auto fill = [&](int n) {
    for (const auto& r : o.p->currentMod().routes) o.p->modRemove(r.id);
    for (int k = 0; k < n && k < static_cast<int>(dests.size()); ++k) {
      ModRoute r;
      r.source = static_cast<ModSource>(1 + k % legacySources);
      r.dest = dests[static_cast<size_t>(k)];
      r.depth = 0.2f;
      o.p->modAdd(r);
    }
    o.m->refreshLayout();
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
  };
  juce::AudioBuffer<float> buf(2, 256);
  const auto blocks = [&](int n) {
    for (int b = 0; b < n; ++b) {
      buf.clear();
      juce::MidiBuffer midi;
      o.p->processBlock(buf, midi);
      o.m->refreshNow();
    }
  };
  const auto median = [](juce::Component& c, float scale) {
    juce::Image img(juce::Image::ARGB, std::max(1, juce::roundToInt(static_cast<float>(c.getWidth()) * scale)), std::max(1, juce::roundToInt(static_cast<float>(c.getHeight()) * scale)), true);
    std::vector<double> t;
    for (int i = 0; i < 32; ++i) {
      const auto t0 = std::chrono::steady_clock::now();
      {
        juce::Graphics g(img);
        g.addTransform(juce::AffineTransform::scale(scale));
        c.paintEntireComponent(g, true);
      }
      if (i >= 2) t.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];
  };
  // (a) repos : 64 liaisons, blocs sans note
  fill(64);
  blocks(40);
  const auto area = o.host.getLocalArea(page, page->getLocalBounds());
  peer->recordCalls = true;
  peer->calls.clear();
  blocks(60);
  int rest = 0;
  for (const auto& c : peer->calls)
    if (c.intersects(area)) ++rest;
  peer->recordCalls = false;
  // (b) coût publié ; (c) réseau, échelle 2
  std::string cost;
  double net2 = 0.0;
  for (int n : {1, 64}) {
    fill(n);
    for (float sc : {1.0f, 2.0f}) {
      char line[96];
      std::snprintf(line, sizeof line, "%s%d liaison(s) x%.0f %.2f ms", cost.empty() ? "" : ", ", n, static_cast<double>(sc), median(*page, sc));
      cost += line;
    }
    if (n == 64) net2 = median(page->network(), 2.0f);
  }
  // (c) cible NN-25 (2 ms) : réserve acceptée par le propriétaire le 2026-11-30 — non tenue sur la machine virtuelle de la
  // CI, verdict à la recette physique (Mac du propriétaire) ; la mesure est publiée ici, sans verdict (correction déclarée
  // le 2026-12-04 : la précision du 2026-12-03 à 23 h 35 demandait par erreur le verdict sur la CI)
#if JUCE_MAC
  const char* platform = net2 <= 2.0 ? "tenu sur la VM de la CI ; verdict a la recette physique (reserve NN-25)"
                                     : "NON TENU sur la VM de la CI ; verdict a la recette physique (reserve NN-25)";
#else
  const char* platform = "Linux : information ; verdict a la recette physique (reserve NN-25)";
#endif
  const bool ok = tensorMatrixChecks().cost && rest == 0;
  TK_CHECK(ok);
  tk::result("MX-COST-01", ok,
             "(a) repos (1440 x 900, 64 liaisons, 60 rafraichissements, blocs sans note) : zones invalidees dans la page %d ; (b) cout de dessin publie, page "
             "entiere, mediane de 30 : %s ; (c) reseau, 64 liaisons, echelle 2 : %.2f ms (cible 2 ms ; %s) ; (d) ENG-2, GS-05, GS-06 : GC-01 a la mise en service",
             rest, cost.c_str(), net2, platform);
}

// ================================================================ MX-NET-01 (O-2e) : mots et place du libellé du réseau
// Critère écrit le 2026-12-03 à 23 h 38, avant le code (O-MODULATION/README.md).
void testR2OMatrixNetWords() {
  std::fprintf(stderr, "[R2-O : page MATRIX, libelle de liaison du reseau (MX-NET-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MX-NET-01", false, "editeur indisponible");
    return;
  }
  o.m->context().matrixPage = true;
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  auto* page = matrixPageOf(*o.m);
  if (page == nullptr) {
    tk::result("MX-NET-01", false, "page MATRIX absente");
    return;
  }
  const auto dests = matrixDests();
  for (int k = 0; k < 64 && k < static_cast<int>(dests.size()); ++k) {
    ModRoute r;
    r.source = static_cast<ModSource>(1 + k % legacySources);
    r.dest = dests[static_cast<size_t>(k)];
    r.depth = static_cast<float>((k % 9) - 4) * 0.25f;
    r.curve = static_cast<ModCurve>(k % 7);
    if (k % 6 == 5) r.rate = ModRate::Audio;
    o.p->modAdd(r);
  }
  const auto mod = o.p->currentMod();
  const auto status = modRouteStatus(mod);
  int checked = 0, wordsBad = 0, placeBad = 0, missing = 0, engBad = 0;
  bool shotNear = false, shotBand = false;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}}) {
    o.host.setBounds(0, 0, sz.x, sz.y);
    o.m->setBounds(0, 0, sz.x, sz.y);
    o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MATRIX"));
    o.m->refreshLayout();
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
    for (size_t ri = 0; ri < mod.routes.size(); ++ri) {
      const auto& r = mod.routes[ri];
      const auto st = ri < status.size() ? status[ri] : ModInactive::Active;
      page->selectLink(r.id);
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      const auto& sc = page->network().scene();
      const sbd::r2::net::Link* l = nullptr;
      for (const auto& x : sc.links)
        if (x.id == r.id && !x.ghost) l = &x;
      ++checked;
      if (l == nullptr) {
        ++missing;
        fail("liaison " + std::to_string(r.id) + " absente du reseau");
        continue;
      }
      const juce::String want = juce::String(modSourceLabel(r.source)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + paramSpec(r.dest).name +
                                juce::String::fromUTF8(" \xc2\xb7 ") + pctText(r.depth) + juce::String::fromUTF8(" \xc2\xb7 ") + modCurveName(r.curve) +
                                (st == ModInactive::Active ? juce::String() : juce::String::fromUTF8(" \xc2\xb7 ") + (st == ModInactive::Disabled ? "off" : "inactive"));
      if (l->text != want || l->text.contains("control") || l->text.contains("audio") || l->text.contains("#")) {
        ++wordsBad;
        fail("libelle '" + l->text.toStdString() + "' au lieu de '" + want.toStdString() + "'");
      }
      const auto chip=page->badgeBounds(r.id).toFloat();
      const auto field=[&](int k){return dynamic_cast<juce::Button*>(page->findChildWithID("mx."+juce::String(k)));};
      bool clear=page->badgeClear(r.id)&&chip==l->valueBox&&l->value==pctText(r.depth)&&l->inactive==(st!=ModInactive::Active)
        &&page->selectedLink()==r.id&&page->rowId(int(ri))==r.id&&page->rowVisible(int(ri))
        &&page->cell(int(ri),1)==modSourceLabel(r.source)&&page->cell(int(ri),2)==pctText(r.depth)
        &&page->cell(int(ri),3).contains(paramSpec(r.dest).name)&&page->cell(int(ri),5)==modCurveName(r.curve)
        &&field(0)&&field(0)->getDescription()==modSourceLabel(r.source)
        &&field(1)&&field(1)->getDescription()==paramSpec(r.dest).name
        &&field(2)&&field(2)->getToggleState()==r.enabled&&field(5)&&field(5)->getDescription()==pctText(r.depth)
        &&field(13+int(r.curve))&&field(13+int(r.curve))->getToggleState();
      if (!clear) {
        ++placeBad;
        fail("libelle sur un noeud ou hors de la vue (" + std::to_string(sz.x) + " px) : " + l->text.toStdString());
      }
      // preuves visuelles (1440 x 900) : un libellé près de son tracé, un libellé dans le bandeau du bas
      const bool inBand = chip.getY() > sc.area.getBottom() - 30.0f;
      if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0 && sz.x == 1440 && !(inBand ? shotBand : shotNear)) {
        (inBand ? shotBand : shotNear) = true;
        juce::PNGImageFormat png;
        juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile(inBand ? "mx-net-bandeau.png" : "mx-net-trace.png"));
        if (os.openedOk()) {
          os.setPosition(0);
          os.truncate();
          png.writeImageToStream(o.m->createComponentSnapshot(o.m->getLocalBounds()), os);
        }
      }
    }
  }
  // (c) ENGINEERING : même matrice, libellés d'origine (identifiant et rythme)
  {
    sbd::r2::net::MatrixData data;
    data.state = mod;
    data.status = modRouteStatus(mod);
    sbd::r2::net::MatrixLayout lay;
    lay.sync(mod);
    sbd::r2::net::ViewState v;
    const auto sc = sbd::r2::net::matrixScene({0.0f, 0.0f, 900.0f, 700.0f}, data, lay, v);
    for (const auto& l : sc.links) {
      if (l.ghost || l.id == 0) continue;
      const bool ok = l.text.contains(juce::String::fromUTF8(" \xc2\xb7 #") + juce::String(static_cast<int>(l.id))) && (l.text.contains("control") || l.text.contains("audio"));
      if (!ok) ++engBad, fail("ENGINEERING : libelle change '" + l.text.toStdString() + "'");
    }
  }
  const bool ok = tensorMatrixChecks().network && checked == 128 && missing == 0 && wordsBad == 0 && placeBad == 0 && engBad == 0;
  TK_CHECK(ok);
  tk::result("MX-NET-01", ok,
             "64 liaisons, 1440 x 900 et 1920 x 1200, chacune choisie : %d libelles ; absents du reseau %d ; (a) mots d'ENGINEERING ou format faux %d ; (b) sur un noeud, un "
             "en-tete ou hors de la vue %d ; (c) ENGINEERING, libelles changes %d%s%s",
             checked, missing, wordsBad, placeBad, engBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ MM3-04 (MM-3) : poignées de courbure de l'éditeur d'enveloppe
// Précisions écrites le 2026-12-04 à 07 h 00, avant le code (N-MISSION-MOTEUR/mm3/README.md).
void testMM3Handles() {
  std::fprintf(stderr, "[MM-3 : poignees de courbure de l'editeur d'enveloppe (MM3-04)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MM3-04", false, "editeur indisponible");
    return;
  }
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MODULATION"));  // MODULATION
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<TimeEnvelopeEditor*> eds;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* e = dynamic_cast<TimeEnvelopeEditor*>(&c); e != nullptr && e->isShowing()) eds.push_back(e);
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  for(int n=0;n<5;n++){o.m->showSubContext(1,4,n);o.m->refreshLayout();walk(*o.m);}
  const auto setP = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(o.p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
  };
  const auto base = [&](ParamId id) { return o.p->parameters().base(idx(id)); };
  int gestures = 0, upBad = 0, downBad = 0, undoBad = 0, dblBad = 0, onTrace = 0, traceBad = 0, engineBad = 0, missing = 0;
  double worstTrace = 0.0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  // geste vertical de dy px (vers le haut si négatif) sur la poignée, en coordonnées de l'éditeur
  const auto drag = [&](CurveHandle& h, float dy) {
    const auto c = h.getLocalBounds().toFloat().getCentre();
    const float parentY = c.y + static_cast<float>(h.getY());
    h.mouseDown(mouseMods(h, c, c, false, 0));
    for (int s = 1; s <= 4; ++s) {
      const float py = parentY + dy * static_cast<float>(s) / 4.0f;
      const juce::Point<float> p(c.x, py - static_cast<float>(h.getY()));
      h.mouseDrag(mouseMods(h, p, c, true, 0));
    }
    h.mouseUp(mouseMods(h, {c.x, parentY + dy - static_cast<float>(h.getY())}, c, true, 0));
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
  };
  if (eds.size() != 5) fail("editeurs d'enveloppe visibles : " + std::to_string(eds.size()) + " au lieu de 5");
  for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
    for (int k = 0; k < 3; ++k) {
      auto* h = ed->curveHandle(k);
      if (h == nullptr || !h->isShowing()) {
        ++missing;
        fail("poignee absente ou cachee");
        continue;
      }
      const ParamId id = h->boundId();
      const std::string nm = paramSpec(id).name;
      // (b) vers le haut, Undo ; vers le bas, Undo ; double-clic
      setP(id, 0.0f);
      ++gestures;
      drag(*h, -20.0f);
      if (!(base(id) > 0.0f)) ++upBad, fail(nm + " : vers le haut " + std::to_string(base(id)));
      o.p->undo();
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      if (base(id) != 0.0f) ++undoBad, fail(nm + " : Undo apres le geste vers le haut " + std::to_string(base(id)));
      drag(*h, 20.0f);
      if (!(base(id) < 0.0f)) ++downBad, fail(nm + " : vers le bas " + std::to_string(base(id)));
      o.p->undo();
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      if (base(id) != 0.0f) ++undoBad, fail(nm + " : Undo apres le geste vers le bas " + std::to_string(base(id)));
      setP(id, 0.5f);
      h->mouseDoubleClick(mouseMods(*h, h->getLocalBounds().toFloat().getCentre(), h->getLocalBounds().toFloat().getCentre(), false, 0));
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      const bool zero = base(id) == 0.0f;
      o.p->undo();
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      if (!zero || std::abs(base(id) - 0.5f) > 1e-6f) ++dblBad, fail(nm + " : double-clic (0 puis Undo -> 0,5)");
      setP(id, 0.0f);
    }
  }
  // (c) poignée sur le tracé et (d) dessin = moteur : courbures -1, 0, +1 (et +-0,5 pour d), LIN et EXP, premier éditeur de chaque enveloppe
  for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
    const int env = ed->envelope();
    const ParamId curveSel = env == 0 ? ParamId::AmpCurve : static_cast<ParamId>(idx(ParamId::EnvWtCurve) + (idx(ParamId::EnvFmDelay) - idx(ParamId::EnvWtDelay)) * (env - 1));
    for (int expo = 0; expo < 2; ++expo)
      for (float cv : {-1.0f, -0.5f, 0.0f, 0.5f, 1.0f}) {
        setP(curveSel, static_cast<float>(expo));
        for (int k = 0; k < 3; ++k) setP(ed->curveHandle(k)->boundId(), cv);
        // (d) niveaux dessinés = classe Envelope du moteur avec les mêmes réglages
        const double w = ed->window();
        const auto s = ed->shape();
        constexpr int kSteps = 2048;
        const double fs = kSteps / w;
        Envelope env2;
        env2.setSampleRate(fs);
        env2.setParameters(s.delay, s.attack, s.hold, s.decay, s.sustain, s.release, s.exp, s.loop);
        env2.setCurves(cv, cv, cv);
        env2.reset();
        env2.noteOn();
        const long long off = std::llround(s.t[4] * fs);
        std::vector<float> ref(kSteps + 1, 0.0f);
        for (int i = 1; i <= kSteps; ++i) {
          if (i - 1 == off) env2.noteOff();
          ref[static_cast<size_t>(i)] = static_cast<float>(env2.next());
        }
        const auto drawn = ed->traceLevels(kSteps);
        for (int i = 0; i <= kSteps; ++i)
          if (drawn[static_cast<size_t>(i)] != ref[static_cast<size_t>(i)]) {
            ++engineBad;
            fail("trace differente du moteur, courbure " + std::to_string(cv));
            break;
          }
        if (cv == -0.5f || cv == 0.5f) continue;
        // (c) centre de chaque poignée à +-2 px du tracé à son abscisse
        constexpr int n = 2048;
        const auto lv = ed->traceLevels(n);
        for (int k = 0; k < 3; ++k) {
          auto* h = ed->curveHandle(k);
          const auto c = h->getBounds().toFloat().getCentre();
          const double t = ed->xToTime(c.x);
          const int j = juce::jlimit(0, n, static_cast<int>(std::lround(t / w * n)));
          const double d = std::abs(c.y - ed->levelToY(lv[static_cast<size_t>(j)]));
          ++onTrace;
          worstTrace = std::max(worstTrace, d);
          if (d > 2.0) ++traceBad, fail(std::string(paramSpec(h->boundId()).name) + " : poignee a " + std::to_string(d) + " px du trace");
        }
      }
    setP(curveSel, 0.0f);
    for (int k = 0; k < 3; ++k) setP(ed->curveHandle(k)->boundId(), 0.0f);
  }
  // (e) rien d'autre ne change : chaque point de temps ou de niveau reste saisissable (l'éditeur reçoit le clic, pas une poignée)
  int pointsTried = 0, pointsTaken = 0;
  for (auto* ed : eds)
    for (int hpt : {0, 1, 2, 3, 5}) {
      o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
      const auto p = ed->handlePosition(hpt);
      if (!ed->getLocalBounds().toFloat().contains(p)) continue;
      ++pointsTried;
      if (ed->getComponentAt(p.roundToInt()) != ed) ++pointsTaken, fail("point " + std::to_string(hpt) + " couvert par une poignee de courbure");
    }
  // (f) ajouté le 2026-12-04 à 09 h 05 après l'essai délégué dans Reason (défaut : après un point déplacé à la souris, les
  // poignées restaient à leur ancienne place, hors du tracé) : point de décroissance / sustain tiré de (+14, -16) px,
  // courbures 0,6 ; chaque poignée à +-2 px du tracé pendant le geste et après
  int movedChecked = 0, movedBad = 0, notMoved = 0;
  double worstMoved = 0.0;
  const auto handlesOnTrace = [&](TimeEnvelopeEditor& ed, const char* when) {
    constexpr int n = 2048;
    const double w = ed.window();
    const auto lv = ed.traceLevels(n);
    for (int k = 0; k < 3; ++k) {
      auto* h = ed.curveHandle(k);
      const auto c = h->getBounds().toFloat().getCentre();
      const int j = juce::jlimit(0, n, static_cast<int>(std::lround(ed.xToTime(c.x) / w * n)));
      const double d = std::abs(c.y - ed.levelToY(lv[static_cast<size_t>(j)]));
      ++movedChecked;
      worstMoved = std::max(worstMoved, d);
      if (d > 2.0) ++movedBad, fail(std::string(paramSpec(h->boundId()).name) + " : poignee a " + std::to_string(d) + " px du trace " + when + " un point deplace");
    }
  };
  for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
    const auto ids = EnvelopeEditor::paramsOf(ed->envelope());
    const float dec0 = base(ids[3]), sus0 = base(ids[4]);
    for (int k = 0; k < 3; ++k) setP(ed->curveHandle(k)->boundId(), 0.6f);
    const auto p0 = ed->handlePosition(3);
    const juce::Point<float> p1 = p0 + juce::Point<float>(14.0f, -16.0f);
    ed->mouseDown(mouseMods(*ed, p0, p0, false, 0));
    for (int s = 1; s <= 4; ++s) ed->mouseDrag(mouseMods(*ed, p0 + (p1 - p0) * (static_cast<float>(s) / 4.0f), p0, true, 0));
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    handlesOnTrace(*ed, "pendant");
    ed->mouseUp(mouseMods(*ed, p1, p0, true, 0));
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    handlesOnTrace(*ed, "apres");
    if (base(ids[3]) == dec0 && base(ids[4]) == sus0) ++notMoved, fail("enveloppe " + std::to_string(ed->envelope()) + " : point non deplace");
    setP(ids[3], dec0);
    setP(ids[4], sus0);
    for (int k = 0; k < 3; ++k) setP(ed->curveHandle(k)->boundId(), 0.0f);
  }
  if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0) {  // preuve visuelle : courbures +0,6 / -0,6 / +0,4
    for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
      setP(ed->curveHandle(0)->boundId(), 0.6f);
      setP(ed->curveHandle(1)->boundId(), -0.6f);
      setP(ed->curveHandle(2)->boundId(), 0.4f);
    }
    juce::PNGImageFormat png;
    juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("mm3-courbures-modulation-1440x900.png"));
    if (os.openedOk()) {
      os.setPosition(0);
      os.truncate();
      png.writeImageToStream(o.m->createComponentSnapshot(o.m->getLocalBounds()), os);
    }
    for (auto* ed : eds)
      for (int k = 0; k < 3; ++k) setP(ed->curveHandle(k)->boundId(), 0.0f);
  }
  const bool ok = eds.size() == 5 && missing == 0 && gestures == 15 && upBad == 0 && downBad == 0 && undoBad == 0 && dblBad == 0 && traceBad == 0 && engineBad == 0 &&
                  pointsTaken == 0 && movedChecked == 30 && movedBad == 0 && notMoved == 0;
  TK_CHECK(ok);
  tk::result("MM3-04", ok,
             "MODULATION 1440 x 900 : %zu editeurs, poignees absentes %d ; (b) %d poignees : vers le haut sans courbure > 0 %d, vers le bas sans courbure < 0 %d, "
             "Undo qui ne remet pas 0 %d, double-clic (0 en une transaction) faux %d ; (c) %d poignees sur le trace (courbures -1, 0, +1, LIN et EXP) : pire ecart "
             "%.2f px (<= 2), hors %d ; (d) dessin different du moteur %d (courbures -1, -0,5, 0, +0,5, +1) ; (e) points de temps et de niveau couverts par une poignee "
             "%d / %d ; (f) point deplace a la souris : %d poignees verifiees pendant et apres le geste, pire ecart %.2f px, hors %d, point non deplace %d ; "
             "(a) couverture : UI04-COV, UI04-BIND, AX-01%s%s",
             eds.size(), missing, gestures, upBad, downBad, undoBad, dblBad, onTrace, worstTrace, traceBad, engineBad, pointsTaken, pointsTried, movedChecked,
             worstMoved, movedBad, notMoved,
             first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ Q-DEFAUTS-4-DEC : défauts trouvés dans Reason le 4 déc.
// Critères écrits le 2026-12-04 à 09 h 09, avant le code (Q-DEFAUTS-4-DEC/README.md).
void testMacroNameClear() {
  std::fprintf(stderr, "[Q-5 : nom des macros degage de la poignee de glisser (MAC-NAME-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MAC-NAME-01", false, "editeur indisponible");
    return;
  }
  int checked = 0, hidden = 0, overlap = 0, squeezed = 0, gripsSeen = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1080}}) {
    o.host.setBounds(0, 0, sz.x, sz.y);
    o.m->setBounds(0, 0, sz.x, sz.y);
    o.m->showSpace(0);
    o.m->refreshLayout();
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
    std::vector<juce::Label*> labels;
    std::vector<ModGrip*> grips;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && l->isShowing() && l->getTitle().startsWith("Macro name ")) labels.push_back(l);
      if (auto* g = dynamic_cast<ModGrip*>(&c); g != nullptr && g->isShowing()) grips.push_back(g);
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*o.m);
    gripsSeen += static_cast<int>(grips.size());
    for (int k = 0; k < 4; ++k) {
      ++checked;
      juce::Label* lab = nullptr;
      for (auto* l : labels)
        if (l->getTitle() == "Macro name " + juce::String(k + 1)) lab = l;
      const std::string where = "Macro " + std::to_string(k + 1) + " a " + std::to_string(sz.x) + " px";
      if (lab == nullptr) {
        ++hidden;
        fail(where + " : nom absent");
        continue;
      }
      // R2-T (remontée n° 10) : les poignées de macro ont quitté PERFORMANCE (RT-GRIP-01 vérifie leur absence) ; la clause
      // (a) porte désormais sur toute poignée visible de la page, quelle que soit sa source (T-REPRISES-DES-BANCS.csv)
      for (auto* g : grips)
        if (lab->getScreenBounds().intersects(g->getScreenBounds())) ++overlap, fail(where + " : le nom touche une poignee");
      const auto area = lab->getBorderSize().subtractedFrom(lab->getLocalBounds());
      const float tw = juce::GlyphArrangement::getStringWidth(lab->getFont(), lab->getText());
      if (tw > static_cast<float>(area.getWidth())) ++squeezed, fail(where + " : texte de " + std::to_string(tw) + " px pour " + std::to_string(area.getWidth()) + " px");
    }
  }
  const bool ok = checked == 8 && hidden == 0 && overlap == 0 && squeezed == 0;
  TK_CHECK(ok);
  tk::result("MAC-NAME-01", ok,
             "PERFORMANCE 1440 x 900 et 1920 x 1080 : %d noms ; absents %d ; (a) nom qui touche une poignee visible (%d poignees ; celles des macros retirees par R2-T) %d ; "
             "(b) nom par defaut plus large que sa zone de texte %d ; (c) RJ-MAC-01%s%s",
             checked, hidden, gripsSeen, overlap, squeezed, first.empty() ? "" : " ; premier : ", first.c_str());
}

void testSpectrumDbLabels() {
  std::fprintf(stderr, "[Q-6 : graduations en dB du spectre sans chevauchement (SPEC-DB-01)]\n");
  int heights = 0, overlapAny = 0, stepBad = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  const auto overlapping = [](const std::vector<sbd::r2::SpectrumDbLabel>& v) {
    for (size_t i = 0; i + 1 < v.size(); ++i)
      if (v[i + 1].box.getY() - v[i].box.getBottom() < 1.0f) return true;
    return false;
  };
  // (a) et (b) : hauteurs de zone de 10 à 400 px (zone passée au dessin : 11 px de fréquences en bas comprises)
  for (int h = 10; h <= 400; ++h) {
    ++heights;
    const juce::Rectangle<float> r(0.0f, 0.0f, 300.0f, static_cast<float>(h) + 11.0f);
    const auto v = sbd::r2::spectrumDbLabels(r);
    if (overlapping(v)) ++overlapAny, fail("hauteur " + std::to_string(h) + " : graduations qui se chevauchent");
    float want = 0.0f;
    for (float st : {20.0f, 40.0f, 80.0f})
      if (static_cast<float>(h) * st / 100.0f >= 11.0f) {
        want = st;
        break;
      }
    const size_t n = want > 0.0f ? static_cast<size_t>(80.0f / want) + 1 : 0;
    bool good = v.size() == n;
    for (size_t i = 0; good && i < v.size(); ++i) good = v[i].db == -want * static_cast<float>(i);
    if (!good) ++stepBad, fail("hauteur " + std::to_string(h) + " : pas attendu " + std::to_string(want) + " dB, " + std::to_string(v.size()) + " graduations");
  }
  // (c) MONITOR de PERFORMANCE (même zone que le dessin : contenu de la monture)
  int monitors = 0, monitorBad = 0, monitorLabels = 0;
  {
    RigO o;
    if (o.open()) {
      for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1080}}) {
        o.host.setBounds(0, 0, sz.x, sz.y);
        o.m->setBounds(0, 0, sz.x, sz.y);
        o.m->showSpace(0);
        o.m->refreshLayout();
        for (int i = 0; i < 4; ++i) o.m->refreshNow();
        std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
          if (auto* sv = dynamic_cast<ScopeView*>(&c); sv != nullptr && sv->isShowing()) {
            ++monitors;
            const auto v = sbd::r2::spectrumDbLabels(sbd::r2::hudMountContent(sv->getLocalBounds()));
            monitorLabels += static_cast<int>(v.size());
            if (overlapping(v)) ++monitorBad, fail("MONITOR a " + std::to_string(sz.x) + " px : graduations qui se chevauchent");
          }
          for (auto* ch : c.getChildren()) walk(*ch);
        };
        walk(*o.m);
      }
    }
  }
  // (d) vue de 640 x 220 (SPEC-AX-01) : cinq graduations
  const auto big = sbd::r2::spectrumDbLabels(sbd::r2::hudMountContent({0, 0, 640, 220}));
  const bool bigOk = big.size() == 5 && !overlapping(big);
  if (!bigOk) fail("vue 640 x 220 : " + std::to_string(big.size()) + " graduations au lieu de 5");
  const bool ok = heights == 391 && overlapAny == 0 && stepBad == 0 && monitors == 2 && monitorBad == 0 && bigOk;
  TK_CHECK(ok);
  tk::result("SPEC-DB-01", ok,
             "(a) %d hauteurs de 10 a 400 px : chevauchements %d ; (b) pas different du plus fin possible (20, 40, 80 dB) %d ; (c) MONITOR de PERFORMANCE "
             "1440 x 900 et 1920 x 1080 : %d vues, %d graduations, chevauchements %d ; (d) vue 640 x 220 : %zu graduations%s%s",
             heights, overlapAny, stepBad, monitors, monitorLabels, monitorBad, big.size(), first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ ENV-EFF-01 (Q-7, décision du propriétaire du 4 déc. à 09 h 33) :
// deuxième courbe, l'enveloppe jouée. Critère écrit le 2026-12-04 à 09 h 35, avant le code (Q-DEFAUTS-4-DEC/README.md).
void testEnvEffectiveTrace() {
  std::fprintf(stderr, "[Q-7 : enveloppe jouee dans l'editeur (ENV-EFF-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("ENV-EFF-01", false, "editeur indisponible");
    return;
  }
  DisplayPrefs::setReactive(true);
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MODULATION"));  // MODULATION
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<TimeEnvelopeEditor*> eds;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* e = dynamic_cast<TimeEnvelopeEditor*>(&c); e != nullptr && e->isShowing()) eds.push_back(e);
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  for(int n=0;n<5;n++){o.m->showSubContext(1,4,n);o.m->refreshLayout();walk(*o.m);}
  auto& tel = o.p->telemetry();
  const auto publish = [&](ParamId id, float v) {
    tel.effective[static_cast<size_t>(idx(id))].store(v);
    tel.modulated[static_cast<size_t>(idx(id))].store(1);
  };
  const auto clearAll = [&] {
    for (int i = 0; i < kNumParams; ++i) tel.modulated[static_cast<size_t>(i)].store(0);
  };
  const auto magentaInPlot = [&](TimeEnvelopeEditor& ed) {
    const auto img = ed.createComponentSnapshot(ed.getLocalBounds(), true, 1.0f);
    const auto a = ed.plotArea().toNearestInt();
    int n = 0;
    for (int y = a.getY(); y < a.getBottom(); ++y)
      for (int x = a.getX(); x < a.getRight(); ++x) n += nearCol(img.getPixelAt(x, y), tok::modRing, 40) ? 1 : 0;
    return n;
  };
  int aBad = 0, bBad = 0, baseMoved = 0, cBad = 0, restRepaints = 0, eBad = 0, checked = 0;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  clearAll();
  for (int i = 0; i < 2; ++i) o.m->refreshNow();
  for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
    ++checked;
    const int env = ed->envelope();
    const std::string nm = "enveloppe " + std::to_string(env);
    const auto ids = EnvelopeEditor::paramsOf(env);
    const ParamId bend0 = static_cast<ParamId>(idx(ParamId::AmpAttackCurve) + 3 * env);
    // (a) sans modulation
    if (ed->effectiveShown() || magentaInPlot(*ed) > 0) ++aBad, fail(nm + " : courbe jouee sans modulation");
    // (b) liaisons sur attaque, décroissance, sustain, relâchement et la courbure d'attaque
    const auto base0 = ed->traceLevels(512);
    std::array<juce::Rectangle<int>, 3> h0{};
    for (int k = 0; k < 3; ++k) h0[static_cast<size_t>(k)] = ed->curveHandle(k)->getBounds();
    const auto s0 = ed->shape();
    publish(ids[1], static_cast<float>(s0.attack * 1.8 + 0.01));
    publish(ids[3], static_cast<float>(s0.decay * 0.6));
    publish(ids[4], 0.3f);
    publish(ids[5], static_cast<float>(s0.release * 1.5));
    publish(bend0, 0.5f);
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (!ed->effectiveShown() || magentaInPlot(*ed) == 0) ++bBad, fail(nm + " : courbe jouee absente");
    if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0 && env == 0) {  // preuve visuelle (AMP)
      juce::PNGImageFormat png;
      juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("env-eff-amp-1440x900.png"));
      if (os.openedOk()) {
        os.setPosition(0);
        os.truncate();
        png.writeImageToStream(o.m->createComponentSnapshot(o.m->getLocalBounds()), os);
      }
    }
    {
      const double w = ed->window();
      const auto es = ed->effectiveShape();
      constexpr int kSteps = 2048;
      const double fs = kSteps / w;
      Envelope ref;
      ref.setSampleRate(fs);
      ref.setParameters(es.delay, es.attack, es.hold, es.decay, es.sustain, es.release, es.exp, es.loop);
      ref.setCurves(es.bend[0], es.bend[1], es.bend[2]);
      ref.reset();
      ref.noteOn();
      const long long off = std::llround(es.t[4] * fs);
      const auto drawn = ed->effectiveTraceLevels(kSteps);
      bool same = std::abs(es.sustain - 0.3) < 1e-6 && std::abs(es.bend[0] - 0.5) < 1e-6;
      for (int i = 1; i <= kSteps && same; ++i) {
        if (i - 1 == off) ref.noteOff();
        same = drawn[static_cast<size_t>(i)] == static_cast<float>(ref.next());
      }
      if (!same) ++bBad, fail(nm + " : courbe jouee differente du moteur");
    }
    bool moved = ed->traceLevels(512) != base0;
    for (int k = 0; k < 3; ++k) moved = moved || ed->curveHandle(k)->getBounds() != h0[static_cast<size_t>(k)];
    if (moved) ++baseMoved, fail(nm + " : courbe reglee, points ou losanges deplaces");
    // (c) nouvelle valeur Effective du sustain
    publish(ids[4], 0.7f);
    o.m->refreshNow();
    if (std::abs(ed->effectiveShape().sustain - 0.7) > 1e-6) ++cBad, fail(nm + " : nouvelle valeur Effective non suivie");
    // (d) repos
    const int r0 = ed->effectiveRepaints();
    for (int i = 0; i < 30; ++i) o.m->refreshNow();
    restRepaints += ed->effectiveRepaints() - r0;
    // (e) REACTIVE coupé
    DisplayPrefs::setReactive(false);
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (ed->effectiveShown() || magentaInPlot(*ed) > 0) ++eBad, fail(nm + " : courbe jouee en REACTIVE coupe");
    DisplayPrefs::setReactive(true);
    clearAll();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
  }
  const bool ok = eds.size() == 5 && checked == 5 && aBad == 0 && bBad == 0 && baseMoved == 0 && cBad == 0 && restRepaints == 0 && eBad == 0;
  TK_CHECK(ok);
  tk::result("ENV-EFF-01", ok,
             "MODULATION 1440 x 900, %d editeurs : (a) courbe jouee sans modulation %d ; (b) absente ou differente du moteur %d, courbe reglee, points ou "
             "losanges deplaces %d ; (c) nouvelle valeur non suivie %d ; (d) repeints au repos (30 rafraichissements) %d ; (e) REACTIVE coupe, courbe "
             "presente %d ; (f) MM3-04, RM-LAY-01, SD-FOCUS%s%s",
             checked, aBad, bBad, baseMoved, cBad, restRepaints, eBad, first.empty() ? "" : " ; premier : ", first.c_str());
}


// ================================================================ ENV-PLAY-02 (Q-9, décision du propriétaire du 4 déc. à 13 h 45) :
// tête de lecture des enveloppes, un point sur la courbe réglée. Critère écrit le 2026-12-04 à 14 h 06, avant le code.
void testEnvPlayhead() {
  std::fprintf(stderr, "[Q-9 : tete de lecture des enveloppes (ENV-PLAY-02)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("ENV-PLAY-02", false, "editeur indisponible");
    return;
  }
  DisplayPrefs::setReactive(true);
  o.m->showSpace(1);
  o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MODULATION"));  // MODULATION
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.m->refreshNow();
  std::vector<TimeEnvelopeEditor*> eds;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* e = dynamic_cast<TimeEnvelopeEditor*>(&c); e != nullptr && e->isShowing()) eds.push_back(e);
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  for(int n=0;n<5;n++){o.m->showSubContext(1,4,n);o.m->refreshLayout();walk(*o.m);}
  auto& tel = o.p->telemetry();
  tel.envBpm.store(120.0f);
  for (int i = 0; i < kNumParams; ++i) tel.modulated[static_cast<size_t>(i)].store(0);
  // distance du point au tracé de la courbe réglée (ligne brisée, 2 points par pixel comme le dessin)
  const auto distToBase = [](TimeEnvelopeEditor& ed, juce::Point<float> p) {
    const auto a = ed.plotArea();
    const int n = std::max(16, static_cast<int>(a.getWidth() * 2.0f));
    const auto lv = ed.traceLevels(n);
    float best = 1e9f;
    for (int j = 0; j < n; ++j) {
      const juce::Point<float> p0(a.getX() + a.getWidth() * static_cast<float>(j) / static_cast<float>(n), ed.levelToY(lv[static_cast<size_t>(j)]));
      const juce::Point<float> p1(a.getX() + a.getWidth() * static_cast<float>(j + 1) / static_cast<float>(n), ed.levelToY(lv[static_cast<size_t>(j + 1)]));
      juce::Point<float> q;
      best = std::min(best, juce::Line<float>(p0, p1).getDistanceFromPoint(p, q));
    }
    return best;
  };
  int aBad = 0, bBad = 0, cBad = 0, dBad = 0, eBad = 0, points = 0, checked = 0;
  float worstD = 0.0f, worstX = 0.0f;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  static const char* kStage[7] = {"repos", "delai", "attaque", "maintien", "decroissance", "sustain", "relachement"};
  for (auto* ed : eds) {
    o.m->showSubContext(1,4,ed->envelope());o.m->refreshLayout();
    ++checked;
    const int env = ed->envelope();
    const auto e = static_cast<size_t>(env);
    const std::string nm = "enveloppe " + std::to_string(env);
    // (a) repos
    tel.envStage[e].store(0);
    tel.envStageTime[e].store(0.0f);
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (ed->playheadShown()) ++aBad, fail(nm + " : point au repos");
    // (b) mi-étape de chaque étape
    const auto s = ed->shape();
    const double w = ed->window();
    static constexpr int kFrom[7] = {0, -1, 0, 1, 2, 3, 4};
    for (int st = 1; st <= 6; ++st) {
      const double t0 = kFrom[st] < 0 ? 0.0 : s.t[static_cast<size_t>(kFrom[st])];
      const double t1 = std::max(t0, s.t[static_cast<size_t>(kFrom[st] + 1)]);
      const double mid = 0.5 * (t0 + t1);
      const double secs = s.sync ? (mid - t0) * 60.0 / 120.0 : (mid - t0);
      tel.envStage[e].store(static_cast<std::uint8_t>(st));
      tel.envStageTime[e].store(static_cast<float>(secs));
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      if (mid > w) {
        if (ed->playheadShown()) ++bBad, fail(nm + " " + kStage[st] + " : point hors fenetre affiche");
        continue;
      }
      ++points;
      if (!ed->playheadShown()) {
        ++bBad, fail(nm + " " + kStage[st] + " : point absent");
        continue;
      }
      const auto p = ed->playheadPoint();
      const float d = distToBase(*ed, p), dx = std::abs(p.x - ed->timeToX(mid));
      worstD = std::max(worstD, d);
      worstX = std::max(worstX, dx);
      if (d > 1.5f || dx > 1.0f) ++bBad, fail(nm + " " + kStage[st] + " : point a " + std::to_string(d) + " px du trace, " + std::to_string(dx) + " px en x");
      // (e) télémétrie inchangée : aucun repeint
      const int r0 = ed->playheadRepaints();
      o.m->refreshNow();
      if (ed->playheadRepaints() != r0) ++eBad, fail(nm + " " + kStage[st] + " : repeint sans changement");
    }
    // (c) enveloppe modulée : la 2e courbe s'affiche, le point reste sur la courbe réglée
    {
      const auto ids = EnvelopeEditor::paramsOf(env);
      tel.effective[static_cast<size_t>(idx(ids[4]))].store(0.2f);
      tel.modulated[static_cast<size_t>(idx(ids[4]))].store(1);
      tel.effective[static_cast<size_t>(idx(ids[3]))].store(static_cast<float>(s.decay * 0.5));
      tel.modulated[static_cast<size_t>(idx(ids[3]))].store(1);
      const double t0 = s.t[2], t1 = std::max(t0, s.t[3]), mid = 0.5 * (t0 + t1);
      tel.envStage[e].store(4);
      tel.envStageTime[e].store(static_cast<float>(s.sync ? (mid - t0) * 0.5 : mid - t0));
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      if (!ed->effectiveShown() || !ed->playheadShown() || distToBase(*ed, ed->playheadPoint()) > 1.5f) ++cBad, fail(nm + " : point hors de la courbe reglee (module)");
      tel.modulated[static_cast<size_t>(idx(ids[4]))].store(0);
      tel.modulated[static_cast<size_t>(idx(ids[3]))].store(0);
    }
    // (d) REACTIVE coupé
    DisplayPrefs::setReactive(false);
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    if (ed->playheadShown()) ++dBad, fail(nm + " : point en REACTIVE coupe");
    DisplayPrefs::setReactive(true);
    tel.envStage[e].store(0);
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
  }
  const bool ok = eds.size() == 5 && checked == 5 && points >= 25 && aBad == 0 && bBad == 0 && cBad == 0 && dBad == 0 && eBad == 0;
  TK_CHECK(ok);
  tk::result("ENV-PLAY-02", ok,
             "MODULATION 1440 x 900, %d editeurs, %d points (mi-etape, 6 etapes) : (a) point au repos %d ; (b) absent, hors du trace (> 1,5 px) ou mal place "
             "(> 1 px) %d, pires ecarts %.2f px / %.2f px ; (c) enveloppe modulee, point hors courbe reglee %d ; (d) REACTIVE coupe, point present %d ; (e) "
             "repeint sans changement %d%s%s",
             checked, points, aBad, bBad, worstD, worstX, cBad, dBad, eBad, first.empty() ? "" : " ; premier : ", first.c_str());
}


// ================================================================ MO-RING-GAP-01 (Q-8, décision du propriétaire du 4 déc. à 09 h 50) :
// anneaux espacés (variante B), nom sous le bouton. Critère écrit le 2026-12-04 à 09 h 51, avant le code (Q-DEFAUTS-4-DEC).
void testRingGap() {
  std::fprintf(stderr, "[Q-8 : anneaux espaces, nom sous le bouton (MO-RING-GAP-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO-RING-GAP-01", false, "editeur indisponible");
    return;
  }
  std::set<ParamId> waveIds;
  int legacyLabel = 0, legacyCrossed = 0;
  int knobs = 0, gapBad = 0, outBad = 0, labelBad = 0, crossed = 0;
  float worstGap = 1e9f;
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  std::set<const juce::Component*> seen;
  for (int sp = 0; sp < 3; ++sp)
    for (int st = 0; st < 6; ++st)
      for (int page = 0; page < (sp == 1 && st == 4 ? 15 : sp == 1 && st == 3 ? 10 : sp == 1 && st == 2 ? 37 : sp == 1 && st <= 1 ? 3 : 1); ++page) {
      o.m->showSpace(sp);
      if (sp == 1 && st <= 4) o.m->showSubContext(sp, st, st == 1 && page ? 15 + page : page);
      else o.m->showSubTab(sp, st);
      o.m->refreshLayout();
      for (int i = 0; i < 2; ++i) o.m->refreshNow();
      std::vector<ContinuousControl*> v;
      std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
        if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && k->isShowing() && k->form() == Form::Rotary && k->density() == Density::Micro) v.push_back(k);
        for (auto* ch : c.getChildren()) walk(*ch);
      };
      walk(*o.m);
      for (auto* k : v) {
        if (!seen.insert(k).second) continue;
        ++knobs;
        const std::string nm = std::string(paramSpec(k->boundId()).stableId);
        const auto ka = k->knobBox();
        const auto kg = sbd::r2::nexusKnobGeo(ka, sbd::r2::NexusSize::Micro, k->vividArc());
        std::array<sbd::r2::NexusRingGeo, 3> rg{};
        for (int r = 0; r < 3; ++r) rg[static_cast<size_t>(r)] = sbd::r2::nexusRingGeo(ka, sbd::r2::NexusSize::Micro, r);
        // (a) espaces
        float g0 = rg[0].radius - rg[0].thickness * 0.5f - kg.arcOuter;
        for (int r = 0; r < 2; ++r)
          g0 = std::min(g0, (rg[static_cast<size_t>(r + 1)].radius - rg[static_cast<size_t>(r + 1)].thickness * 0.5f) -
                                (rg[static_cast<size_t>(r)].radius + rg[static_cast<size_t>(r)].thickness * 0.5f));
        worstGap = std::min(worstGap, g0);
        if (g0 < 1.5f - 1e-4f) ++gapBad, fail(nm + " : espace " + std::to_string(g0) + " px");
        // (b) trois anneaux dans la commande : traits partout ; points sur les côtés et en bas (en haut, au ras du bord
        // depuis la demande du propriétaire de 10 h 15 : le point peut y déborder de son rayon au plus)
        const float Rs = rg[2].radius + rg[2].thickness * 0.5f, R = rg[2].radius + rg[2].dot;
        const auto c = kg.centre;
        const float tail = c.y + R * 0.70710678f + rg[2].dot;
        if (c.y - Rs < -0.01f || c.y - R < -rg[2].dot - 0.01f || c.x - R < -0.01f || c.x + R > static_cast<float>(k->getWidth()) + 0.01f ||
            tail > static_cast<float>(k->getHeight()) + 0.01f)
          ++outBad, fail(nm + " : anneaux hors de la commande");
        const bool wave = sp == 1 && st == 0 && k->getParentComponent()->getComponentID() == "u1.wavetable";
        const bool fm = sp == 1 && st == 1 && k->getProperties().contains("u1Moog");
        const bool cross = sp == 1 && st == 2 && k->getProperties().contains("u1Cross");
        const bool modulation = sp==1 && st==4 && k->getParentComponent()->getComponentID()=="u1.mod";
        const bool process = sp==1 && st==3 && k->getProperties().contains("u1Process");
        if (wave) waveIds.insert(k->boundId());
        // (c) nom sous le disque, au-dessus de la valeur, texte entier
        const float px = k->labelPxUsed();
        int lines = 1, split = -1;
        sbd::r2::nexusLabelLayout(k->getLocalBounds(), sbd::r2::NexusSize::Micro, k->labelShown(), px, lines, split);
        const auto la = sbd::r2::nexusLabelArea(k->getLocalBounds(), sbd::r2::NexusSize::Micro, lines == 2, px, true);
        const bool fits = sbd::r2::draw::fitsText(sbd::r2::labelFont(px, false), k->labelShown(), la.getWidth() - 4.0f, lines == 2);
        if (la.getY() < c.y + kg.faceR - 0.01f || la.getBottom() > k->valueBox().getY() + 0.01f || !fits) {
          ++legacyLabel;
          if (!wave && !fm && !cross && !process && !modulation) ++labelBad, fail(nm + " : nom sur le disque, sur la valeur ou coupe");
        }
        // (d) bouts des anneaux (course la plus grande) sur le texte du nom (largeur réelle, centrée) : relevé, rapporté
        const float tw = std::min(la.getWidth(), juce::GlyphArrangement::getStringWidth(sbd::r2::labelFont(px, false), k->labelShown()) + 2.0f);
        const auto textBox = la.withSizeKeepingCentre(lines == 2 ? la.getWidth() : tw, la.getHeight());
        for (int r = 0; r < 3; ++r) {
          const float rr = rg[static_cast<size_t>(r)].radius + rg[static_cast<size_t>(r)].dot;
          const float dy = rr * 0.70710678f;
          const float d = rg[static_cast<size_t>(r)].dot;
          const juce::Rectangle<float> left(c.x - dy - d, c.y + dy - d, 2.0f * d, 2.0f * d), right(c.x + dy - d, c.y + dy - d, 2.0f * d, 2.0f * d);
          if (textBox.expanded(1.0f).intersects(left) || textBox.expanded(1.0f).intersects(right)) {
            ++legacyCrossed;
            if (!wave && !fm && !cross && !process && !modulation) ++crossed;
            break;
          }
        }
      }
    }
  // (d) nom lisible : bouton DEC avec trois liaisons ; à 1 px ou moins d'un pixel du texte, aucun pixel des anneaux
  int haloBad = 0, textPx = 0;
  {
    o.m->showSpace(1);
    o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MODULATION"));
    o.m->showSubContext(1,4,0);
    o.m->refreshLayout();
    for (const auto& r0 : o.p->currentMod().routes) o.p->modRemove(r0.id);
    const ModSource srcs[3] = {ModSource::Lfo1, ModSource::Lfo2, ModSource::EnvAux1};
    const float depths[3] = {-0.9f, 0.9f, -0.6f};
    for (int n = 0; n < 3; ++n) {
      ModRoute r;
      r.source = srcs[n];
      r.dest = ParamId::AmpDecay;
      r.depth = depths[n];
      o.p->modAdd(r);
    }
    for (int i = 0; i < 4; ++i) o.m->refreshNow();
    if (auto* k = o.product(ParamId::AmpDecay)) {
      constexpr float kSc = 3.0f;  // texte de 10 px : capture agrandie pour avoir des pixels de texte francs
      const auto img = k->createComponentSnapshot(k->getLocalBounds(), true, kSc);
      int lines = 1, split = -1;
      sbd::r2::nexusLabelLayout(k->getLocalBounds(), sbd::r2::NexusSize::Micro, k->labelShown(), k->labelPxUsed(), lines, split);
      int legacyPx=0,legacyHalo=0;
      {
      const auto la = (sbd::r2::nexusLabelArea(k->getLocalBounds(), sbd::r2::NexusSize::Micro, lines == 2, k->labelPxUsed(), true) * kSc).toNearestInt();
      for (int y = std::max(1, la.getY()); y < std::min(img.getHeight() - 1, la.getBottom()); ++y)
        for (int x = std::max(1, la.getX()); x < std::min(img.getWidth() - 1, la.getRight()); ++x) {
          const auto p = img.getPixelAt(x, y);
          if (p.getBrightness() < 0.70f || p.getSaturation() > 0.20f) continue;  // pixel du texte (clair, neutre)
          ++legacyPx;
          for (int dy = -3; dy <= 3; ++dy)  // 1 px logique = 3 px de la capture
            for (int dx = -3; dx <= 3; ++dx) {
              const int xx = x + dx, yy = y + dy;
              if (xx >= 0 && yy >= 0 && xx < img.getWidth() && yy < img.getHeight()) legacyHalo += nearCol(img.getPixelAt(xx, yy), tok::modRing, 60) ? 1 : 0;
            }
        }
      }
      tk::info("DEC historique bas : %d pixels, %d contacts",legacyPx,legacyHalo);
      const auto la=(k->labelBox()*kSc).toNearestInt();
      for (int y = std::max(1, la.getY()); y < std::min(img.getHeight() - 1, la.getBottom()); ++y)
        for (int x = std::max(1, la.getX()); x < std::min(img.getWidth() - 1, la.getRight()); ++x) {
          const auto ink = img.getPixelAt(x, y);
          const auto p=juce::Colour::fromRGB(255-ink.getRed(),255-ink.getGreen(),255-ink.getBlue());
          if (p.getBrightness() < 0.70f || p.getSaturation() > 0.20f) continue;  // pixel du texte (clair, neutre)
          ++textPx;
          for (int dy = -3; dy <= 3; ++dy)  // 1 px logique = 3 px de la capture
            for (int dx = -3; dx <= 3; ++dx) {
              const int xx = x + dx, yy = y + dy;
              if (xx >= 0 && yy >= 0 && xx < img.getWidth() && yy < img.getHeight()) haloBad += nearCol(img.getPixelAt(xx, yy), day::modulation, 60) ? 1 : 0;
            }
        }
    } else {
      ++haloBad;
      fail("bouton DEC introuvable");
    }
    for (const auto& r0 : o.p->currentMod().routes) o.p->modRemove(r0.id);
  }
  // A2 : les anciens rectangles sous le cadran restent relevés ci-dessus. Vérifier
  // séparément les 12 noms réellement peints en haut, sans altérer la fixture DEC.
  int points = 0, hidden = 0, clips = 0, contacts = 0, moved = 0, grips = 0;
  const std::set<ParamId> expected{ParamId::WtX, ParamId::WtY, ParamId::WtZ, ParamId::WtZADepth, ParamId::WtZAShape,
      ParamId::WtZBDepth, ParamId::WtZBShape, ParamId::WtCoarse, ParamId::WtFine, ParamId::WtPhase, ParamId::WtChar, ParamId::WtLevel};
  std::set<ParamId> fmExpected{ParamId::FmCharMaster}, fmTested;
  for (auto id : {ParamId::Op1Ratio,ParamId::Op2Ratio,ParamId::Op3Ratio,ParamId::Op4Ratio,
                  ParamId::Op1Level,ParamId::Op2Level,ParamId::Op3Level,ParamId::Op4Level}) fmExpected.insert(id);
  for (auto start : {ParamId::Op1Tune,ParamId::Op2Tune,ParamId::Op3Tune,ParamId::Op4Tune})
    for (auto id : {ParamId::Op1Fixed,ParamId::Op1Coarse,ParamId::Op1Fine,ParamId::Op1Offset,ParamId::Op1WtX,
                    ParamId::Op1WtY,ParamId::Op1Pan,ParamId::Op1Char})
      fmExpected.insert(ParamId(idx(start)+idx(id)-idx(ParamId::Op1Tune)));
  for (int i=0;i<16;++i) fmExpected.insert(routeSlotInfo(routeSlot(i/4+1,i%4+1)).depthParam);
  int fmPoints=0, fmGrips=0, fmHidden=0;
  RigO w;
  int crossPoints=0,crossGrips=0,crossHidden=0;
  std::set<ContinuousControl*> crossTested;
  std::set<ParamId> processTested;
  int pPoints=0,pGrips=0,pHidden=0,mPoints=0,mGrips=0,mHidden=0;
  std::set<ParamId> modTested;
  if (w.open()) {
    auto probe=[&](ContinuousControl* k,ParamId id,bool fm,bool cross,bool process=false) {
        const auto previous = w.p->currentMod().routes;
        for (const auto& route : previous) w.p->modRemove(route.id);
        w.param(id)->setValue(.25f);
        const auto update = [&] { for (int j=0; j<4; ++j) w.m->refreshNow(); k->tick(); };
        update();
        const auto box = k->getBounds();
        const auto knob = k->knobBox(), value = k->valueBox();
        float noonDepth = .25f;
        if (fm || cross || process) {
          float lo = -1.f, hi = 1.f;
          for (int step=0; step<30; ++step) {
            const float mid = (lo+hi)*.5f;
            if (w.param(id)->convertTo0to1(modReach(id,k->shownBase(),mid)) < .5f) lo=mid;
            else hi=mid;
          }
          noonDepth = (lo+hi)*.5f;
          if ((id==ParamId::Op1Ratio || id==ParamId::Op2Ratio || id==ParamId::Op3Ratio || id==ParamId::Op4Ratio) &&
              (knob.getWidth()!=103 || knob.getHeight()!=103 || knob.getCentre()!=juce::Point<float>(63,82.5f))) ++moved;
        }
        if (cross && (id==ParamId::CrossMaster || (id>=ParamId::CrossBusW1 && id<=ParamId::CrossBusW4))) {
          const float d=id==ParamId::CrossMaster ? 35.f : 34.f;
          const auto old=day::workflowNexusAreas(k->getLocalBounds()).knob;
          TK_CHECK(knob==old.withSizeKeepingCentre(d,d));
          tk::info("CROSS %s diametre %.1f -> %.1f centre %.1f %.1f",paramSpec(id).stableId,old.getWidth(),knob.getWidth(),knob.getCentreX(),knob.getCentreY());
        }
        if ((id == ParamId::WtX || id == ParamId::WtY) && (knob.getWidth()!=100 || knob.getHeight()!=100)) ++moved;
        for (int j=0; j<3; ++j) {
          ModRoute route;
          route.source = static_cast<ModSource>(int(ModSource::Macro1)+j);
          route.dest = id;
          route.depth = noonDepth;
          TK_CHECK(w.p->modAdd(route).ok);
          update();
          if (box != k->getBounds() || knob != k->knobBox() || value != k->valueBox()) ++moved;
        }
        const auto label = k->labelBox();
        const bool bold = fm || cross || process ? bool(k->getProperties()["u1Moog"]) : id==ParamId::WtX || id==ParamId::WtY || id==ParamId::WtZ || id==ParamId::WtCoarse ||
                          id==ParamId::WtFine || id==ParamId::WtLevel;
        const auto font = day::painter().font(k->labelPxUsed(), bold ? day::Face::bold : day::Face::label);
        juce::GlyphArrangement glyphs;
        glyphs.addLineOfText(font,k->labelShown(),0,0);
        juce::Path ink;
        glyphs.createPath(ink);
        const auto name = std::string(paramSpec(id).stableId);
        if (!k->selectCrossSlot && (ink.isEmpty() || ink.getBounds().getHeight() > label.getHeight() ||
            juce::GlyphArrangement::getStringWidth(font,k->labelShown()) > label.getWidth() ||
            !k->getLocalBounds().toFloat().contains(label) || !k->textFits())) {
          if(cross || process) tk::info("U1 nom %s zone %.2fx%.2f texte %.2fx%.2f",name.c_str(),label.getWidth(),label.getHeight(),ink.getBounds().getWidth(),ink.getBounds().getHeight());
          ++clips;
          fail(name+" : nom tronque");
        }
        const auto img = k->createComponentSnapshot(k->getLocalBounds(),true,4.f);
        for (int j=0; j<3; ++j) {
          const auto ring = sbd::r2::nexusRingGeo(knob,sbd::r2::NexusSize::Micro,j);
          const auto noon = ring.centre.translated(0,-ring.radius);
          if (label.getBottom() > noon.y-std::max(ring.dot,(ring.thickness+1.f)*.5f) ||
              label.intersects(value) || label.intersects(knob)) ++contacts;
          ++(process ? pPoints : cross ? crossPoints : fm ? fmPoints : points);
          if (!nearCol(img.getPixelAt(int(noon.x*4),int(noon.y*4)),day::modulation,19)) {
            ++hidden;
            if (fm) ++fmHidden;
            if (cross) ++crossHidden;
            if (process) {++pHidden; if(pHidden<=6)tk::info("PROCESS point masque %s, anneau %d, profondeur %.6f",name.c_str(),j,noonDepth);}
            fail(name+" : point masque a midi");
          }
          const auto prior = w.p->currentMod();
          const auto base = k->shownBase();
          const auto to = noon.translated(0,-8);
          k->mouseDown(mouseMods(*k,noon,noon,false,0));
          const bool held = k->heldRing()==j;
          k->mouseDrag(mouseMods(*k,to,noon,true,0));
          k->mouseUp(mouseMods(*k,to,noon,true,0));
          const auto after = w.p->currentMod();
          if(process) TK_CHECK(k->shownBase()==base && w.p->parameters().base(idx(id))==base);
          const bool restored = !(after==prior) && w.p->undo() && w.p->currentMod()==prior;
          if(process){
            const auto immediate=w.p->parameters().base(idx(id));
            TK_CHECK(immediate==base);
            const auto callback=k->shownBase();
            k->tick();
            if(callback!=base) tk::info("PROCESS Undo %s anneau %d, avant %.9g, processeur %.9g, rappel %.9g, tick %.9g",
              name.c_str(),j,base,immediate,callback,k->shownBase());
          }
          if (held && k->heldRing()==-1 && k->shownBase()==base && restored) ++(process ? pGrips : cross ? crossGrips : fm ? fmGrips : grips);
          else {
            if(process)tk::info("PROCESS prise %s %d held %d released %d base %.9g apres %.9g profondeur %.9g modifie %d restaure %d",
                              name.c_str(),j,int(held),k->heldRing(),base,k->shownBase(),noonDepth,int(!(after==prior)),int(restored));
            fail(name+" : prise ou annulation");
          }
          update();
        }
    };
    w.param(ParamId::WtZAType)->setValue(.5f);
    w.param(ParamId::WtZADepth)->setValue(1.f);
    for (int page = -3; page < 18; ++page) {
      const bool fm=page>=0;
      if (fm && page<16) {
        const int from=page/4+1, to=page%4+1;
        const auto routes=w.p->currentRoutes();
        if (std::none_of(routes.begin(), routes.end(), [&](const auto& r){return r.src==from && r.dst==to;}))
          w.p->applyTopology({RouteTable::Op::add(from,to)});
      }
      w.m->showSubContext(1, fm?1:0, fm?page:page+3);
      w.m->refreshLayout();
      for (const auto id : (fm?fmExpected:expected)) {
        auto* k = w.product(id);
        if (!k || (fm ? !k->getProperties().contains("u1Moog") : k->getParentComponent()->getComponentID() != "u1.wavetable")) continue;
        if (fm) fmTested.insert(id);
        probe(k,id,fm,false);
      }
    }
    TK_CHECK(w.p->setBank("factory:metal"));
    for(auto id:{ParamId::Op1Enable,ParamId::Op2Enable,ParamId::Op3Enable,ParamId::Op4Enable,
                 ParamId::CrossMaster,ParamId::CrossFwd,ParamId::CrossRev,ParamId::CrossAudioMode}) w.set(id,1.f);
    w.set(ParamId::CrossDir,0.f);
    for(int i=0;i<kMaxRoutes;i++) {
      const auto& edge=routeSlotInfo(i);
      if(edge.kind==RouteKind::Internal)continue;
      auto routes=w.p->currentRoutes();
      auto found=std::find_if(routes.begin(),routes.end(),[&](const auto& r){return r.src==edge.src && r.dst==edge.dst;});
      if(found==routes.end()) TK_CHECK(w.p->applyTopology({RouteTable::Op::add(edge.src,edge.dst)}).ok);
      else if(!found->enabled) TK_CHECK(w.p->applyTopology({RouteTable::Op::setEnabled(found->id,true)}).ok);
    }
    for(int sub=0;sub<37;sub++) {
      w.m->showSubContext(1,2,sub);
      w.m->refreshLayout(); w.m->refreshNow();
      for(auto* c:w.m->visibleControls()) {
        auto* k=dynamic_cast<ContinuousControl*>(&c->asComponent());
        if(!k || !k->getProperties().contains("u1Cross") || !crossTested.insert(k).second)continue;
        probe(k,k->boundId(),false,true);
      }
    }
    const ParamId types[]={ParamId::FltWtType,ParamId::DstWt1Type,ParamId::DstWt2Type,ParamId::FltFmType,ParamId::DstFm1Type,
                           ParamId::DstFm2Type,ParamId::FltGlType,ParamId::DstGl1Type,ParamId::DstGl2Type};
    for(auto id:types)w.set(id,0);
    w.set(ParamId::OutLimiter,1);
    for(int sub=0;sub<9;++sub){
      w.m->showSubContext(1,3,sub);
      if(sub%3==0)w.set(ParamId(idx(types[sub])+int(FltOff::Exc)),1);
      for(int type=1;type<=(sub%3?8:4);++type){
        w.set(types[sub],float(type));w.m->refreshNow();w.m->refreshLayout();
        for(auto* q:w.m->visibleControls()){
          auto* k=dynamic_cast<ContinuousControl*>(&q->asComponent());
          if(!k || !k->getProperties().contains("u1Process") || !paramModulatable(k->boundId()) ||
             !processTested.insert(k->boundId()).second)continue;
          probe(k,k->boundId(),false,false,true);
        }
      }
      w.set(types[sub],0);
    }
    const int pp=pPoints,pg=pGrips,ph=pHidden;
    for(int n=0;n<15;n++){
      w.m->showSubContext(1,4,n);w.m->refreshLayout();w.m->refreshNow();
      for(auto* q:w.m->visibleControls()){
        auto* k=dynamic_cast<ContinuousControl*>(&q->asComponent());
        if(!k || k->getParentComponent()->getComponentID()!="u1.mod" ||
           !paramModulatable(k->boundId()) || !modTested.insert(k->boundId()).second)continue;
        probe(k,k->boundId(),false,false,true);
      }
    }
    mPoints=pPoints-pp;mGrips=pGrips-pg;mHidden=pHidden-ph;
    pPoints=pp;pGrips=pg;pHidden=ph;
  }
  tk::info("MO-RING-GAP-01 historique : %d boutons, noms %d, traversees %d. WAVETABLE : %d boutons, %d points, %d masques, "
           "%d contacts, %d noms tronques, %d deplacements, %d prises et annulations",
           knobs, legacyLabel, legacyCrossed, int(waveIds.size()), points, hidden-fmHidden-crossHidden-pHidden, contacts, clips, moved, grips);
  labelBad += clips + contacts;
  crossed += contacts;
  tk::info("MO-RING-GAP-01 FM : %d cadrans, %d points, %d masques et %d prises annulees",int(fmTested.size()),fmPoints,fmHidden,fmGrips);
  const bool fmOk = fmExpected.size()==57 && fmTested==fmExpected && fmPoints==171 && fmGrips==171;
  tk::info("MO-RING-GAP-01 CROSS : %d cadrans, %d points, %d masques, %d prises annulees",int(crossTested.size()),crossPoints,crossHidden,crossGrips);
  const bool crossOk=crossTested.size()==82 && crossPoints==246 && crossGrips==246 && !crossHidden;
  TK_CHECK(crossOk && !clips && !contacts && !moved);
  tk::info("MO-RING-GAP-01 PROCESS : %d cadrans, %d points, %d masques, %d prises annulees",int(processTested.size()),pPoints,pHidden,pGrips);
  const bool processOk=processTested.size()==316 && pPoints==948 && pGrips==948 && !pHidden;
  TK_CHECK(processOk);
  tk::info("MO-RING-GAP-01 MODULATION : %d cadrans, %d points, %d masques, %d prises annulees",int(modTested.size()),mPoints,mHidden,mGrips);
  const bool modOk=modTested.size()==60 && mPoints==180 && mGrips==180 && !mHidden;
  TK_CHECK(modOk);
  const bool waveOk = modOk && processOk && crossOk && knobs==206+35+12 && waveIds==expected && points==36 && !hidden && !contacts && !clips && !moved && grips==36;
  const bool tensorOk = noTensorRings(*o.m);
  TK_CHECK(tensorOk);
  const bool ok = fmOk && waveOk && tensorOk && knobs >= 100 && gapBad == 0 && outBad == 0 && labelBad == 0 && textPx > 20 && haloBad == 0;
  TK_CHECK(ok);
  tk::result("MO-RING-GAP-01", ok,
             "%d boutons du produit (toutes les pages, 1440 x 900, trois liaisons) : (a) espace < 1,5 px %d (plus petit %.2f px) ; (b) anneaux hors de la commande %d ; "
             "(c) nom sur le disque, sur la valeur ou coupe %d ; (d) noms traverses par les bouts des anneaux (course maximale) %d, rapportes au proprietaire ; "
             "contour du nom (DEC, trois liaisons) : %d pixels de texte, anneau a 1 px ou moins %d ; (e) MO-RING-01, MO-RING-02, NEXUS, RK-KNOB-01%s%s",
             knobs, gapBad, worstGap, outBad, labelBad, crossed, textPx, haloBad, first.empty() ? "" : " ; premier : ", first.c_str());
}


// ================================================================ MM4-05 (MM-4) : bouton OPTIONS des LFO
// Précisions écrites le 2026-12-04 à 07 h 47, avant le code (N-MISSION-MOTEUR/mm4/README.md).
void testMM4Options() {
  std::fprintf(stderr, "[MM-4 : bouton OPTIONS des LFO (MM4-05)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MM4-05", false, "editeur indisponible");
    return;
  }
  const auto go = [&](int w, int h) {
    o.host.setBounds(0, 0, w, h);
    o.m->setBounds(0, 0, w, h);
    o.m->showSpace(1);
    o.m->showSubTab(1, sbd::testsupport::soundTab(*o.m, "MODULATION"));
    o.m->refreshLayout();
    for (int i = 0; i < 3; ++i) o.m->refreshNow();
  };
  go(1440, 900);
  std::string first;
  const auto fail = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  const auto visibleIds = [&](int k) {  // réglages visibles du LFO k (6 principaux, 4 options)
    int main = 0, opt = 0;
    const int m0 = idx(ParamId::Lfo1Shape) + 6 * k, o0 = idx(ParamId::Lfo1Delay) + 4 * k;
    for (auto* b : o.m->visibleControls()) {
      const int i = idx(b->boundId());
      main += (i >= m0 && i < m0 + 6) ? 1 : 0;
      opt += (i >= o0 && i < o0 + 4) ? 1 : 0;
    }
    return std::make_pair(main, opt);
  };
  // A6, C1. The four choices replace the independent switches. No parameter write.
  int toggles=0,toggleBad=0,otherBad=0,writeBad=0,axBad=0;
  o.m->showSubContext(1,4,5);
  for(int k=0;k<4;k++){
    const auto before=o.p->parameters().values();
    auto* btn=dynamic_cast<juce::Button*>(findById(*o.m,"u1.mod.tile."+juce::String(5+k)));
    if(!btn || !btn->isShowing()){++toggleBad;continue;}
    ++toggles;
    btn->onClick();
    for(int j=0;j<2;j++)o.m->refreshNow();
    if(visibleIds(k)!=std::make_pair(6,4) || !btn->getToggleState())++toggleBad;
    if(btn->getTitle()!="LFO"+juce::String(k+1) || !btn->getWantsKeyboardFocus())++axBad;
    for(int j=0;j<4;j++)if(j!=k && visibleIds(j)!=std::make_pair(0,0))++otherBad;
    std::set<int> accessible;
    for(auto* c:o.m->visibleControls()){
      auto& ch=c->asComponent();int i=idx(c->boundId());
      int a=idx(ParamId::Lfo1Shape)+6*k,b=idx(ParamId::Lfo1Delay)+4*k;
      if(((i>=a&&i<a+6)||(i>=b&&i<b+4)) && ch.isShowing() && ch.getTitle().isNotEmpty() && ch.getWantsKeyboardFocus())accessible.insert(i);
    }
    if(accessible.size()!=10)++axBad;
    if(o.p->parameters().values()!=before)++writeBad;
  }
  // (c) disposition, options montrées : aucune page qui défile (1440 et 1920), aucun chevauchement, rien de coupé
  int cases = 0, scrollBad = 0, overBad = 0, cutBad = 0;
  for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1600, 1000}, {2560, 1600}}) {
    go(sz.x, sz.y);
    for(int l=0;l<4;l++){
    o.m->showSubContext(1,4,5+l);o.m->refreshLayout();
    for (int i = 0; i < 2; ++i) o.m->refreshNow();
    ++cases;
    auto& vp = o.m->viewport();
    auto* view = o.m->currentView();
    if (view == nullptr) {
      ++cutBad;
      continue;
    }
    if (view->getWidth() > vp.getMaximumVisibleWidth()) ++scrollBad, fail("defilement horizontal a " + std::to_string(sz.x));
    if (sz.x >= 1440 && view->getHeight() > vp.getMaximumVisibleHeight()) ++scrollBad, fail("page qui defile a " + std::to_string(sz.x));
    std::vector<juce::Component*> ctl;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      for (auto* ch : c.getChildren()) {
        if (!ch->isVisible()) continue;
        if (dynamic_cast<BoundControl*>(ch) != nullptr || dynamic_cast<juce::Button*>(ch) != nullptr || dynamic_cast<LfoScreen*>(ch) != nullptr) ctl.push_back(ch);
        walk(*ch);
      }
    };
    walk(*view);
    for (size_t i = 0; i < ctl.size(); ++i) {
      auto* par = ctl[i]->getParentComponent();
      if (par != nullptr && !par->getLocalBounds().contains(ctl[i]->getBounds())) ++cutBad, fail("coupe : " + ctl[i]->getTitle().toStdString() + " a " + std::to_string(sz.x));
      const auto bi = view->getLocalArea(ctl[i], ctl[i]->getLocalBounds());
      for (size_t j = i + 1; j < ctl.size(); ++j) {
        if (ctl[i]->isParentOf(ctl[j]) || ctl[j]->isParentOf(ctl[i])) continue;
        const auto x = bi.getIntersection(view->getLocalArea(ctl[j], ctl[j]->getLocalBounds()));
        if (x.getWidth() > 0 && x.getHeight() > 0) ++overBad, fail("chevauchement " + ctl[i]->getTitle().toStdString() + " / " + ctl[j]->getTitle().toStdString() + " a " + std::to_string(sz.x));
      }
    }
    if (sz.x == 1440)
      if (const char* out = std::getenv("SBD_B2_OUT"); out != nullptr && *out != 0) {  // preuve visuelle
        juce::PNGImageFormat png;
        juce::FileOutputStream os(juce::File(juce::String(out)).getChildFile("mm4-options-1440x900.png"));
        if (os.openedOk()) {
          os.setPosition(0);
          os.truncate();
          png.writeImageToStream(o.m->createComponentSnapshot(o.m->getLocalBounds()), os);
        }
      }
    }
  }
  const bool ok = toggles == 4 && toggleBad == 0 && otherBad == 0 && writeBad == 0 && axBad == 0 && cases == 16 && scrollBad == 0 && overBad == 0 && cutBad == 0;
  TK_CHECK(ok);
  tk::result("MM4-05", ok,
             "(b) %d LFO, dix reglages chacun : selection fausse %d, autre LFO change %d, parametre ecrit %d ; (d) accessibilite ou titre faux %d ; (c) options montrees a "
             "1440 x 900, 1920 x 1200, 1600 x 1000, 2560 x 1600 : defilement interdit %d, chevauchements %d, commandes coupees %d ; (a) couverture : UI04-COV, UI04-BIND, "
             "AX-01%s%s",
             toggles, toggleBad, otherBad, writeBad, axBad, scrollBad, overBad, cutBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ================================================================ O-3 : maquette (projet, captures seules)
// Vrais éléments du produit (éditeur réel, réseau NEURAL d'ENGINEERING, réseau de PERFORMANCE) ; les gestes proposés
// (liaison en cours de tirage, valeur de profondeur sur chaque flèche, liste des entrées de WT, menu du clic droit) et les
// mots proposés sont dessinés par-dessus. Annotations en français, en jaune (tok::warn), hors du produit.
namespace {
template <typename T>
T* o3Showing(juce::Component& root) {
  T* f = nullptr;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* x = dynamic_cast<T*>(&c); x != nullptr && f == nullptr && c.isShowing()) f = x;
    for (auto* ch : c.getChildren()) walk(*ch);
  };
  walk(root);
  return f;
}
juce::String o3u(const char* t) { return juce::String::fromUTF8(t); }
void o3Text(juce::Graphics& g, const juce::String& t, juce::Rectangle<float> r, juce::Colour c, float px, bool bold = false,
            juce::Justification j = juce::Justification::centredLeft) {
  g.setFont(uiFont(px, bold));
  g.setColour(c);
  g.drawText(t, r, j, true);
}
// pastille de valeur sur une flèche : verre, bord de la couleur du réseau, valeur et poignée ↕
juce::Rectangle<float> o3Chip(juce::Graphics& g, juce::Point<float> c, const juce::String& t, juce::Colour edge, float px, bool hot) {
  const float w = static_cast<float>(juce::GlyphArrangement::getStringWidthInt(numFont(px), t)) + 26.0f, h = px + 9.0f;
  const auto r = juce::Rectangle<float>(w, h).withCentre(c);
  g.setColour(tok::glass.withAlpha(0.96f));
  g.fillRoundedRectangle(r, h * 0.5f);
  g.setColour(hot ? edge : edge.withAlpha(0.75f));
  g.drawRoundedRectangle(r.reduced(0.5f), h * 0.5f, hot ? 1.6f : 1.0f);
  g.setFont(numFont(px, hot));
  g.setColour(tok::text);
  g.drawText(t, r.withTrimmedLeft(9.0f).withTrimmedRight(15.0f), juce::Justification::centred, false);
  g.setFont(uiFont(px));
  g.setColour(edge);
  g.drawText(o3u("\xe2\x86\x95"), r.withLeft(r.getRight() - 16.0f).translated(-3.0f, 0.0f), juce::Justification::centred, false);
  return r;
}
void o3Callout(juce::Graphics& g, juce::Point<float> c, int n) {
  const auto r = juce::Rectangle<float>(20.0f, 20.0f).withCentre(c);
  g.setColour(tok::warn);
  g.fillEllipse(r);
  g.setColour(tok::carbon);
  g.setFont(uiFont(12.0f, true));
  g.drawText(juce::String(n), r, juce::Justification::centred, false);
}
void o3Arrow(juce::Graphics& g, juce::Point<float> a, juce::Point<float> b, juce::Colour c, float w, bool dashed) {
  juce::Path p;
  p.startNewSubPath(a);
  const auto mid = (a + b) * 0.5f + juce::Point<float>(-(b.y - a.y), b.x - a.x) * 0.12f;
  p.quadraticTo(mid, b);
  g.setColour(c);
  if (dashed) {
    juce::Path d;
    const float dash[2] = {7.0f, 5.0f};
    juce::PathStrokeType(w).createDashedStroke(d, p, dash, 2);
    g.fillPath(d);
  } else {
    g.strokePath(p, juce::PathStrokeType(w));
  }
  const auto dir = (b - mid);
  const float len = std::max(1.0f, std::hypot(dir.x, dir.y));
  const juce::Point<float> u(dir.x / len, dir.y / len), nrm(-u.y, u.x);
  juce::Path head;
  head.addTriangle(b, b - u * 11.0f + nrm * 5.5f, b - u * 11.0f - nrm * 5.5f);
  g.fillPath(head);
}
void o3Cursor(juce::Graphics& g, juce::Point<float> p) {  // flèche de souris
  juce::Path c;
  c.startNewSubPath(p);
  c.lineTo(p + juce::Point<float>(0.0f, 17.0f));
  c.lineTo(p + juce::Point<float>(4.5f, 13.0f));
  c.lineTo(p + juce::Point<float>(8.0f, 20.0f));
  c.lineTo(p + juce::Point<float>(10.5f, 19.0f));
  c.lineTo(p + juce::Point<float>(7.0f, 12.0f));
  c.lineTo(p + juce::Point<float>(12.5f, 12.0f));
  c.closeSubPath();
  g.setColour(juce::Colours::white);
  g.fillPath(c);
  g.setColour(juce::Colours::black);
  g.strokePath(c, juce::PathStrokeType(1.0f));
}
// menu proposé (même allure que les menus du produit : fond sombre, texte clair, coche)
juce::Rectangle<float> o3Menu(juce::Graphics& g, juce::Point<float> tl, const juce::String& title, const std::vector<std::pair<juce::String, bool>>& items, float px,
                              int hot = -1) {
  const float rowH = px + 9.0f, w = 190.0f;
  const auto r = juce::Rectangle<float>(tl.x, tl.y, w, rowH * static_cast<float>(items.size() + 1) + 8.0f);
  g.setColour(juce::Colours::black.withAlpha(0.35f));
  g.fillRoundedRectangle(r.translated(3.0f, 4.0f), 4.0f);
  g.setColour(juce::Colour(0xff22272b));
  g.fillRoundedRectangle(r, 4.0f);
  g.setColour(tok::panelEdge);
  g.drawRoundedRectangle(r.reduced(0.5f), 4.0f, 1.0f);
  auto in = r.reduced(4.0f);
  o3Text(g, title, in.removeFromTop(rowH).withTrimmedLeft(8.0f), tok::textDim, px - 1.0f, true);
  for (size_t i = 0; i < items.size(); ++i) {
    auto row = in.removeFromTop(rowH);
    if (static_cast<int>(i) == hot) {
      g.setColour(tok::text.withAlpha(0.14f));
      g.fillRoundedRectangle(row, 3.0f);
    }
    if (items[i].second) o3Text(g, o3u("\xe2\x9c\x93"), row.removeFromLeft(20.0f).translated(6.0f, 0.0f), tok::text, px);
    else row.removeFromLeft(20.0f);
    o3Text(g, items[i].first, row.withTrimmedLeft(6.0f), tok::text, px);
  }
  return r;
}
void o3Save(const juce::Image& img, const juce::File& f) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}
}  // namespace

static void captureR2O3Mock(RigO& o, const juce::File& out) {
  const auto routes = o.p->currentRoutes();
  const auto depthText = [&](int src, int dst) {
    const int sl = routeSlot(src, dst);
    if (sl < 0) return juce::String();
    const auto id = routeSlotInfo(sl).depthParam;
    return displayValue(id, o.value(id));
  };
  // ---------------------------------------------------------------- planche 1 : ENGINEERING › FM NETWORK
  {
    o.m->showSpace(2);
    o.m->showSubTab(2, 0);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    auto* tool = o3Showing<NetworkTool>(*o.m);
    auto* nv = o3Showing<NeuralView>(*o.m);
    if (tool == nullptr || nv == nullptr) return;
    const auto sc = nv->scene();
    const auto base = o.m->createComponentSnapshot(o.m->getLocalBounds(), true, 1.0f);
    const int bandH = 150;
    juce::Image img(juce::Image::ARGB, base.getWidth(), base.getHeight() + bandH, true);
    juce::Graphics g(img);
    g.fillAll(tok::chassis);
    g.drawImageAt(base, 0, 0);
    const auto ed = [&](juce::Component& c) { return o.m->getLocalArea(&c, c.getLocalBounds()).toFloat(); };
    const auto sp = [&](juce::Point<float> p) { return o.m->getLocalPoint(nv, p); };
    const auto nodeOf = [&](int key) {
      for (const auto& n : sc.nodes)
        if (n.key == key) return n.box;
      return juce::Rectangle<float>();
    };
    const auto bgAt = [&](juce::Rectangle<float> r) { return base.getPixelAt(juce::roundToInt(r.getRight()) - 2, juce::roundToInt(r.getBottom()) - 2); };
    // (4) barre : mêmes composants, mots proposés
    {
      const auto vb = ed(tool->viewSwitch());
      TabStrip t(tok::fm);
      t.setTabs({"GRAPH", "LIST"});
      t.setCurrent(0);
      t.setBounds(vb.toNearestInt().withX(0).withY(0));
      g.setColour(bgAt(vb));
      g.fillRect(vb);
      {
        juce::Graphics::ScopedSaveState ss(g);
        g.setOrigin(vb.getPosition().toInt());
        t.paintEntireComponent(g, false);
      }
      const auto stb = ed(tool->stateTabs());
      TabStrip s2(tok::fm);
      s2.setTabs({"ALL", "CONNECTED", "FREE", "LOOPS"});
      s2.setCurrent(0);
      s2.setBounds(stb.toNearestInt().withX(0).withY(0).withWidth(std::max(juce::roundToInt(stb.getWidth()), s2.preferredWidth())));
      g.setColour(bgAt(stb));
      g.fillRect(stb.withWidth(static_cast<float>(s2.getWidth())));
      {
        juce::Graphics::ScopedSaveState ss(g);
        g.setOrigin(stb.getPosition().toInt());
        s2.paintEntireComponent(g, false);
      }
      const auto ab = ed(tool->availableKey());
      ActionCell a(o3u("SHOW FREE"), tok::fm);
      a.setClickingTogglesState(true);
      a.setToggleState(false, juce::dontSendNotification);
      a.setBounds(ab.toNearestInt().withX(0).withY(0));
      a.setIcon(ActionCell::Icon::None);
      g.setColour(bgAt(ab));
      g.fillRect(ab.expanded(2.0f));
      {
        juce::Graphics::ScopedSaveState ss(g);
        g.setOrigin(ab.getPosition().toInt());
        a.paintEntireComponent(g, false);
      }
      const auto cb = ed(tool->counter());
      g.setColour(bgAt(cb));
      g.fillRect(cb);
      int present = 0, free = 0;
      for (int x : tool->slots()) (tool->present(x) ? present : free)++;
      o3Text(g, juce::String(present) + o3u(" connections \xc2\xb7 ") + juce::String(free) + " free", cb, tok::textDim, 10.5f, false, juce::Justification::centredRight);
      o3Callout(g, {vb.getX() - 1.0f, vb.getY() - 4.0f}, 4);
    }
    // (1) liaison en cours de tirage : OP4 → OP1, cible allumée, curseur, aide au curseur
    const auto op4 = nodeOf(4), op1 = nodeOf(1);
    juce::Point<float> cursorAt;
    if (!op4.isEmpty() && !op1.isEmpty()) {
      const auto a = sp(op4.getCentre()), b1 = sp(op1.getCentre());
      const auto r1 = o.m->getLocalArea(nv, op1.toNearestInt()).toFloat();
      const auto dir = (a - b1);
      const float len = std::max(1.0f, std::hypot(dir.x, dir.y));
      const auto end = b1 + juce::Point<float>(dir.x / len, dir.y / len) * (r1.getWidth() * 0.5f + 7.0f);
      g.setColour(tok::fm.withAlpha(0.22f));
      g.fillEllipse(r1.expanded(13.0f));
      g.setColour(tok::fm);
      g.drawEllipse(r1.expanded(7.0f), 2.5f);
      o3Arrow(g, a + juce::Point<float>(dir.x / len, dir.y / len) * -(r1.getWidth() * 0.5f + 2.0f), end, tok::fm.withAlpha(0.95f), 2.2f, true);
      cursorAt = end + juce::Point<float>(-6.0f, 4.0f);
      const auto help = o3u("OP4 \xe2\x86\x92 OP1 \xc2\xb7 release to connect");
      const float w = static_cast<float>(juce::GlyphArrangement::getStringWidthInt(uiFont(11.0f, true), help)) + 20.0f;
      const auto hr = juce::Rectangle<float>(cursorAt.x - w - 18.0f, cursorAt.y + 22.0f, w, 22.0f);
      g.setColour(tok::glass.withAlpha(0.96f));
      g.fillRoundedRectangle(hr, 4.0f);
      g.setColour(tok::fm);
      g.drawRoundedRectangle(hr.reduced(0.5f), 4.0f, 1.0f);
      o3Text(g, help, hr, tok::text, 11.0f, true, juce::Justification::centred);
      o3Callout(g, {hr.getX() - 14.0f, hr.getCentreY()}, 1);
    }
    // (2) profondeur sur chaque flèche présente (valeur du paramètre de profondeur, texte du produit)
    juce::Rectangle<float> hotChip;
    for (size_t k = 0; k < sc.links.size(); ++k) {
      const auto& l = sc.links[k];
      if (l.id == 0 || l.slot < 0) continue;
      const auto& info = routeSlotInfo(l.slot);
      const bool hot = info.src == kNodeOP2 && info.dst == kNodeOP1;
      const auto c = sp(sbd::r2::net::linkPoint(sc, static_cast<int>(k), 0.5f));
      const auto r = o3Chip(g, c, displayValue(info.depthParam, o.value(info.depthParam)), tok::fm, 11.0f, hot);
      if (hot) hotChip = r;
    }
    if (!hotChip.isEmpty()) {
      const auto tip = o3u("drag \xe2\x86\x95 depth \xc2\xb7 Shift: fine \xc2\xb7 double-click: type");
      const float w = static_cast<float>(juce::GlyphArrangement::getStringWidthInt(uiFont(10.5f), tip)) + 18.0f;
      const auto tr = juce::Rectangle<float>(hotChip.getRight() + 10.0f, hotChip.getY() - 2.0f, w, 22.0f);
      g.setColour(tok::glass.withAlpha(0.96f));
      g.fillRoundedRectangle(tr, 4.0f);
      g.setColour(tok::panelEdge);
      g.drawRoundedRectangle(tr.reduced(0.5f), 4.0f, 1.0f);
      o3Text(g, tip, tr, tok::textDim, 10.5f, false, juce::Justification::centred);
      o3Callout(g, {hotChip.getX() - 16.0f, hotChip.getCentreY()}, 2);
    }
    if (!cursorAt.isOrigin()) o3Cursor(g, cursorAt);
    // (3) clic droit sur une liaison : menu (OP3 → OP2)
    for (size_t k = 0; k < sc.links.size(); ++k) {
      const auto& l = sc.links[k];
      if (l.id == 0 || l.slot < 0) continue;
      const auto& info = routeSlotInfo(l.slot);
      if (!(info.src == kNodeOP3 && info.dst == kNodeOP2)) continue;
      const auto c = sp(sbd::r2::net::linkPoint(sc, static_cast<int>(k), 0.5f));
      const auto m = o3Menu(g, c + juce::Point<float>(28.0f, 18.0f), o3u("OP3 \xe2\x86\x92 OP2 \xc2\xb7 ") + depthText(kNodeOP3, kNodeOP2),
                            {{o3u("Set depth\xe2\x80\xa6"), false}, {"Remove", false}}, 11.0f, 1);
      o3Callout(g, {m.getRight() + 16.0f, m.getY() + 10.0f}, 3);
      o3Cursor(g, m.getPosition() + juce::Point<float>(118.0f, 52.0f));
    }
    // (4) carte FOCUS et lignes d'aide : mots proposés
    {
      auto& card = tool->card();
      const auto cr = ed(card);
      const auto rows = juce::Rectangle<float>(cr.getX() + 12.0f, cr.getY() + 72.0f, cr.getWidth() - 24.0f, 66.0f);
      g.setColour(bgAt(rows));
      g.fillRect(rows);
      const char* k[4] = {"CONNECT", "FEEDBACK", "DEPTH", "REMOVE"};
      const juce::String vs[4] = {"drag from an operator to another", "drop an operator on itself", o3u("drag the value on a link \xe2\x86\x95"), "right-click a link"};
      for (int i = 0; i < 4; ++i) {
        const auto row = rows.withHeight(17.0f).translated(0.0f, 17.0f * static_cast<float>(i) - 4.0f);
        o3Text(g, k[i], row.withWidth(86.0f).withTrimmedLeft(10.0f), tok::textDim, 9.5f, true);
        o3Text(g, vs[i], row.withTrimmedLeft(96.0f), tok::text, 10.5f);
      }
      // ligne SRC de la monture du réseau et ligne d'aide clavier
      const auto nb = ed(*nv);
      const auto src = juce::Rectangle<float>(nb.getX() + 36.0f, nb.getBottom() - 25.0f, 640.0f, 14.0f);
      g.setColour(bgAt(src));
      g.fillRect(src);
      o3Text(g, o3u("solid: immediate \xc2\xb7 \xe2\x86\xba loop: one sample later \xc2\xb7 inner trace: what the engine plays"), src, tok::textMute, 9.5f);
      const auto kb = juce::Rectangle<float>(0.0f, static_cast<float>(base.getHeight()) - 30.0f, static_cast<float>(base.getWidth()), 22.0f);
      g.setColour(bgAt(kb.withWidth(30.0f)));
      g.fillRect(kb);
      o3Text(g, o3u("Keyboard: arrows: from operator to operator \xc2\xb7 Enter: depth or connect \xc2\xb7 Delete: remove (Undo) \xc2\xb7 Esc: leave"), kb.withTrimmedLeft(13.0f),
             tok::textMute, 10.5f);
      o3Callout(g, {cr.getX() + 4.0f, rows.getY() + 4.0f}, 4);
    }
    // bande d'annotations (français, hors produit)
    auto band = juce::Rectangle<float>(0.0f, static_cast<float>(base.getHeight()), static_cast<float>(img.getWidth()), static_cast<float>(bandH)).reduced(24.0f, 12.0f);
    g.setColour(tok::panelEdge);
    g.drawHorizontalLine(base.getHeight(), 0.0f, static_cast<float>(img.getWidth()));
    o3Text(g, o3u("O-3 \xe2\x80\x94 ENGINEERING \xe2\x80\xba FM NETWORK : maquette (vrais \xc3\xa9l\xc3\xa9ments du produit ; gestes et mots propos\xc3\xa9s dessin\xc3\xa9s par-dessus)"),
           band.removeFromTop(24.0f), tok::warn, 13.0f, true);
    const char* lines[4] = {
        ("1  Relier : appuyer sur un op\xc3\xa9rateur, tirer jusqu'\xc3\xa0 un autre, l\xc3\xa2" "cher : la liaison est cr\xc3\xa9\xc3\xa9" "e (une annulation). L\xc3\xa2" "cher sur le m\xc3\xaame "
        "op\xc3\xa9rateur : r\xc3\xa9troaction. D\xc3\xa9j\xc3\xa0 reli\xc3\xa9s : aucun doublon, la liaison existante est choisie."),
        ("2  Profondeur sur la fl\xc3\xa8" "che : la valeur est \xc3\xa9" "crite au milieu de chaque liaison ; la tirer vers le haut ou le bas (Maj : fin ; double-clic : saisir)."),
        ("3  Retirer : clic droit sur la liaison, puis Remove (ou touche Suppr). Le clic droit permet aussi de saisir la profondeur."),
        ("4  Mots simplifi\xc3\xa9s (proposition ; les textes exacts seront valid\xc3\xa9s ensuite) : GRAPH / LIST, CONNECTED / FREE / LOOPS, compteur et aide en clair, sans \xc2\xab D (T2) \xc2\xbb ni num\xc3\xa9ros."),
    };
    for (const auto* l : lines) o3Text(g, o3u(l), band.removeFromTop(26.0f), tok::text, 12.0f);
    o3Save(img, out.getChildFile("r2o3-maquette-engineering-1440x900.png"));
  }
  // ---------------------------------------------------------------- planche 2 : PERFORMANCE, réseau agrandi
  {
    o.m->showSpace(0);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    auto* nvw = o3Showing<NetworkView>(*o.m);
    if (nvw == nullptr) return;
    const auto area = o.m->getLocalArea(nvw, nvw->getLocalBounds());
    const float k = 2.4f;
    const auto shot = o.m->createComponentSnapshot(area, true, k);
    const auto& lay = nvw->layout();
    const int W = 1440, H = 760;
    juce::Image img(juce::Image::ARGB, W, H, true);
    juce::Graphics g(img);
    g.fillAll(tok::chassis);
    const juce::Point<float> org(24.0f, 64.0f);
    g.drawImageAt(shot, juce::roundToInt(org.x), juce::roundToInt(org.y));
    const auto P = [&](juce::Point<float> p) { return org + p * k; };  // coordonnées de la vue -> planche
    o3Text(g, o3u("O-3 \xe2\x80\x94 PERFORMANCE \xe2\x80\xba FM / CROSS NETWORK, agrandi \xc3\x97 2,4 : maquette (vrai r\xc3\xa9seau du produit ; gestes propos\xc3\xa9s par-dessus)"),
           {24.0f, 18.0f, 1300.0f, 26.0f}, tok::warn, 14.0f, true);
    // ligne SRC : mots proposés
    {
      const auto src = juce::Rectangle<float>(org.x + 92.0f, org.y + static_cast<float>(shot.getHeight()) - 58.0f, static_cast<float>(shot.getWidth()) - 125.0f, 30.0f);
      g.setColour(shot.getPixelAt(juce::roundToInt(src.getX() - org.x) + 4, juce::roundToInt(src.getY() - org.y) + 2));
      g.fillRect(src);
      o3Text(g, o3u("solid: immediate \xc2\xb7 dashed: one sample later (loop)"), src, tok::textMute, 20.0f);
    }
    // étiquette survolée (OP2 → OP1) : la profondeur apparaît sur l'étiquette, qu'on tire
    juce::Rectangle<float> hot;
    for (const auto& lb : lay.labels) {
      if (lb.route < 0) continue;
      for (const auto& r : routes) {
        if (!(r.src == kNodeOP2 && r.dst == kNodeOP1) || (networkLinkText(r) != lb.text && networkLinkTextShort(r) != lb.text)) continue;
        const auto b = juce::Rectangle<float>(lb.box.getX() * k, lb.box.getY() * k, lb.box.getWidth() * k, lb.box.getHeight() * k) + org;
        const auto t = lb.text + o3u(" \xc2\xb7 ") + depthText(r.src, r.dst);
        const float w = static_cast<float>(juce::GlyphArrangement::getStringWidthInt(uiFont(22.0f), t)) + 44.0f;
        hot = juce::Rectangle<float>(b.getX() - 4.0f, b.getY() - 2.0f, w, b.getHeight() + 4.0f);
        g.setColour(tok::glass);
        g.fillRoundedRectangle(hot, 5.0f);
        g.setColour(tok::fm);
        g.drawRoundedRectangle(hot.reduced(1.0f), 5.0f, 2.2f);
        o3Text(g, t, hot.withTrimmedLeft(10.0f).withTrimmedRight(28.0f), tok::text, 22.0f);
        o3Text(g, o3u("\xe2\x86\x95"), hot.withLeft(hot.getRight() - 30.0f), tok::fm, 22.0f, true, juce::Justification::centred);
        o3Callout(g, {hot.getRight() + 16.0f, hot.getCentreY()}, 2);
      }
    }
    // tirage OP3 → WT : cible allumée, liste des entrées de WT au lâcher (déjà reliées : cochées)
    const auto wt = P(lay.nodes[kNodeWT]), op3 = P(lay.nodes[kNodeOP3]);
    const float rad = NetworkLayout::kNodeRadius * k;
    g.setColour(tok::wt.withAlpha(0.22f));
    g.fillEllipse(juce::Rectangle<float>(rad * 2.0f + 26.0f, rad * 2.0f + 26.0f).withCentre(wt));
    g.setColour(tok::wt);
    g.drawEllipse(juce::Rectangle<float>(rad * 2.0f + 14.0f, rad * 2.0f + 14.0f).withCentre(wt), 2.5f);
    juce::Point<float> drop;
    {
      const auto d = wt - op3;
      const float len = std::max(1.0f, std::hypot(d.x, d.y));
      const juce::Point<float> u(d.x / len, d.y / len);
      o3Arrow(g, op3 + u * (rad + 3.0f), wt - u * (rad + 9.0f), tok::cross, 2.4f, true);
      drop = wt - u * (rad + 4.0f) + juce::Point<float>(-4.0f, 2.0f);
    }
    std::vector<std::pair<juce::String, bool>> ports;
    const int pp[7] = {kPortWtPhase, kPortWtFreq, kPortWtX, kPortWtY, kPortWtZ, kPortWtLevel, kPortWtChar};
    const char* pn[7] = {"PHASE", "FREQ", "X", "Y", "Z", "LVL", "CHAR"};
    for (int i = 0; i < 7; ++i) {
      bool linked = false;
      for (const auto& r : routes) linked = linked || (r.src == kNodeOP3 && r.dst == pp[i]);
      ports.push_back({pn[i], linked});
    }
    const auto m = o3Menu(g, {wt.x - 52.0f, wt.y + rad + 12.0f}, o3u("Connect OP3 to WT \xe2\x80\xba"), ports, 13.0f, 2);
    o3Cursor(g, {m.getX() + 70.0f, m.getY() + 4.0f + 22.0f * 3.0f + 4.0f});
    o3Callout(g, {m.getRight() + 16.0f, m.getY() + 12.0f}, 1);
    // menu du clic droit d'une étiquette (OP2 → OP1), à droite, relié à l'étiquette
    const auto menuAt = juce::Point<float>(org.x + static_cast<float>(shot.getWidth()) + 40.0f, org.y + 150.0f);
    const auto m2 = o3Menu(g, menuAt, o3u("OP2 \xe2\x86\x92 OP1 \xc2\xb7 ") + depthText(kNodeOP2, kNodeOP1),
                           {{o3u("Set depth\xe2\x80\xa6"), false}, {"Remove", false}, {o3u("Open in ENGINEERING"), false}}, 13.0f, 1);
    if (!hot.isEmpty()) {
      g.setColour(tok::warn.withAlpha(0.7f));
      g.drawLine(juce::Line<float>({hot.getRight() + 30.0f, hot.getCentreY()}, {m2.getX() - 4.0f, m2.getY() + 12.0f}), 1.2f);
    }
    o3Callout(g, {m2.getRight() + 18.0f, m2.getY() + 12.0f}, 3);
    // annotations
    auto ann = juce::Rectangle<float>(m2.getRight() + 50.0f, org.y + 10.0f, static_cast<float>(W) - m2.getRight() - 74.0f, 640.0f);
    const char* notes[] = {
        ("1  M\xc3\xaame geste qu'ENGINEERING : tirer d'un rond \xc3\xa0 un autre. Sur WT, une liste demande l'entr\xc3\xa9" "e (PHASE \xc3\xa0 CHAR) ; "
        "les entr\xc3\xa9" "es d\xc3\xa9j\xc3\xa0 reli\xc3\xa9" "es sont coch\xc3\xa9" "es (aucun doublon)."),
        ("2  Au survol, l'\xc3\xa9tiquette d'une liaison montre sa profondeur ; la tirer vers le haut ou le bas (Maj : fin ; double-clic : saisir). "
        "(Ici le r\xc3\xa9seau est petit : valeur au survol plut\xc3\xb4t que toujours affich\xc3\xa9" "e, choix \xc3\xa0 confirmer.)"),
        ("3  Clic droit sur une liaison : saisir la profondeur, retirer, ou ouvrir le r\xc3\xa9seau complet dans ENGINEERING."),
        ("Dans ENGINEERING \xe2\x80\xba CROSS NETWORK, les entr\xc3\xa9" "es de WT sont d\xc3\xa9j\xc3\xa0 s\xc3\xa9par\xc3\xa9" "es : on l\xc3\xa2" "che directement sur l'entr\xc3\xa9" "e voulue."),
        ("Profondeur \xc3\xa0 la cr\xc3\xa9" "ation : valeur du bouton correspondant, ou 25 % si elle est \xc3\xa0 z\xc3\xa9ro (choix \xc3\xa0 confirmer)."),
    };
    for (const auto* n : notes) {
      juce::AttributedString as;
      as.append(o3u(n), uiFont(13.0f), tok::text);
      as.setWordWrap(juce::AttributedString::byWord);
      juce::TextLayout tl;
      tl.createLayout(as, ann.getWidth());
      tl.draw(g, ann.withHeight(tl.getHeight()));
      ann.removeFromTop(tl.getHeight() + 14.0f);
    }
    o3Save(img, out.getChildFile("r2o3-maquette-performance.png"));
  }
}

// ================================================================ O-3 : réseaux modifiables sur place (projet, captures seules)
// Étape 1 : état actuel des trois réseaux (ENGINEERING › FM NETWORK, CROSS NETWORK, PERFORMANCE), éditeur réel à
// 1440 x 900, routes du preset par défaut plus OP3 → OP2 et OP1 → WT X (exemples).
void captureR2O3(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  RigO o;
  if (!o.open()) return;
  o.m->context().netEdit = false;  // état d'avant O-3 (le plugin l'allume depuis la mise en service du 2026-12-04)
  o.p->applyTopology({RouteTable::Op::add(kNodeOP3, kNodeOP2), RouteTable::Op::add(kNodeOP1, kPortWtX)});
  o.set(ParamId::DepthOp3Op2, 1.6f);
  o.set(ParamId::DepthOp1WtX, 0.4f);
  o.blocks(8);
  const auto shot = [&](int space, int tab, const char* name) {
    o.m->showSpace(space);
    if (tab >= 0) o.m->showSubTab(space, tab);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    const auto img = o.m->createComponentSnapshot(o.m->getLocalBounds(), true, 1.0f);
    const auto f = out.getChildFile(name);
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  };
  shot(2, 0, "r2o3-actuel-eng-fm.png");
  shot(2, 1, "r2o3-actuel-eng-cross.png");
  shot(0, -1, "r2o3-actuel-performance.png");
  captureR2O3Mock(o, out);
  // produit réel, interrupteur allumé : ENGINEERING (tirage OP4 -> OP1 en cours, pastille survolée), CROSS, PERFORMANCE
  o.m->context().netEdit = true;
  {
    o.m->showSpace(2);
    o.m->showSubTab(2, 0);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    if (auto* tool = o3Showing<NetworkTool>(*o.m)) {
      auto& nv = tool->neural();
      const auto& sc = nv.scene();
      juce::Point<float> a, b;
      for (const auto& n : sc.nodes) {
        if (n.key == kNodeOP4) a = n.box.getCentre();
        if (n.key == kNodeOP1) b = n.box.getCentre();
      }
      const auto mk = [&](juce::Point<float> p, juce::Point<float> d, bool dragged) {
        return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), p, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                &nv, &nv, juce::Time::getCurrentTime(), d, juce::Time::getCurrentTime(), 1, dragged);
      };
      for (size_t k = 0; k < sc.links.size(); ++k)
        if (sc.links[k].slot == routeSlot(kNodeOP2, kNodeOP1)) {
          const auto c = sbd::r2::net::valueChipRect(sc, static_cast<int>(k)).getCentre();
          nv.mouseMove(mk(c, c, false));
        }
      nv.mouseDown(mk(a, a, false));
      nv.mouseDrag(mk(a + (b - a) * 0.5f, a, true));
      nv.mouseDrag(mk(b + juce::Point<float>(0.0f, 4.0f), a, true));
      shot(2, -1, "r2o3-produit-eng-fm.png");
      nv.mouseUp(mk(a, a, true));  // lâché sur le nœud de départ : aucune liaison (OP4 -> OP4 non voulu ici)
    }
  }
  if (o.p->currentRoutes().size() != 0) {
    for (const auto& r : o.p->currentRoutes())
      if (r.src == kNodeOP4 && r.dst == kNodeOP4) o.p->applyTopology({RouteTable::Op::remove(r.id)});
  }
  shot(2, 1, "r2o3-produit-eng-cross.png");
  {
    o.m->showSpace(0);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    if (auto* nw = o3Showing<NetworkView>(*o.m)) {
      const auto rs = nw->routes();
      for (const auto& lb : nw->layout().labels)
        if (lb.route >= 0 && rs[static_cast<size_t>(lb.route)].src == kNodeOP2 && rs[static_cast<size_t>(lb.route)].dst == kNodeOP1) {
          const auto c = lb.box.getCentre();
          nw->mouseMove(juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), c, juce::ModifierKeys(), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, nw, nw,
                                         juce::Time::getCurrentTime(), c, juce::Time::getCurrentTime(), 0, false));
        }
      const auto area = o.m->getLocalArea(nw, nw->getLocalBounds());
      const auto img = o.m->createComponentSnapshot(area, true, 2.4f);
      const auto f = out.getChildFile("r2o3-produit-performance-x2.png");
      f.deleteFile();
      juce::FileOutputStream os(f);
      if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
    }
  }
  // essai dans Reason du 2026-12-04 : liaison choisie OP3 -> OP1 à 3,74 rad (comme dans l'essai) ; le libellé de la
  // liaison et sa pastille de valeur (avant la correction, le libellé touchait la pastille, dessinée juste dessous)
  {
    o.p->applyTopology({RouteTable::Op::add(kNodeOP3, kNodeOP1)});
    o.set(ParamId::DepthOp3Op1, 3.74f);
    o.blocks(4);
    o.m->showSpace(2);
    o.m->showSubTab(2, 0);
    o.m->refreshLayout();
    for (int i = 0; i < 6; ++i) o.m->refreshNow();
    if (auto* tool = o3Showing<NetworkTool>(*o.m)) {
      tool->selectSlot(routeSlot(kNodeOP3, kNodeOP1));
      for (int i = 0; i < 4; ++i) o.m->refreshNow();
      auto& nv = tool->neural();
      const auto area = o.m->getLocalArea(&nv, nv.getLocalBounds());
      o3Save(o.m->createComponentSnapshot(area, true, 2.0f), out.getChildFile("r2o3-essai-fm-libelle-x2.png"));
    }
  }
}

// ================================================================ O-3 : réseaux modifiables sur place (critères MO3-*)
// Critères enregistrés le 2026-12-04 à 17 h 58, à la validation du propriétaire, avant tout code (CAHIER-DES-CHARGES.md §9).
namespace {
juce::MouseEvent mouseO3(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool dragged, bool shift, bool right = false) {
  const auto mods = juce::ModifierKeys((right ? juce::ModifierKeys::rightButtonModifier : juce::ModifierKeys::leftButtonModifier) |
                                       (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, 1, dragged);
}
void o3DragOn(juce::Component& c, juce::Point<float> a, juce::Point<float> b) {
  c.mouseDown(mouseO3(c, a, a, false, false));
  c.mouseDrag(mouseO3(c, a + (b - a) * 0.5f + juce::Point<float>(0.0f, 0.01f), a, true, false));
  c.mouseDrag(mouseO3(c, b, a, true, false));
  c.mouseUp(mouseO3(c, b, a, true, false));
}
NetworkTool* o3Tool(RigO& o, int tab) {
  o.m->showSpace(2);
  o.m->showSubTab(2, tab);
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.refreshNow();
  return o3Showing<NetworkTool>(*o.m);
}
// The former compact FM/CROSS view is now an isolated production-component fixture.
// Keep all 55-route/35-port gesture, Undo and menu criteria here; the current FM-only
// SOUND DESIGN panel is exercised by FmInteractionTests.h, without conflating the scopes.
NetworkView* o3Perf(RigO& o) {
  o.m->showSpace(1);
  o.m->showSubTab(1, 1);
  o.m->refreshLayout();
  for (int i = 0; i < 4; ++i) o.refreshNow();
  return o.showLegacyNetwork();
}
bool o3Node(const sbd::r2::net::Scene& s, int key, juce::Point<float>& at) {
  for (const auto& n : s.nodes)
    if (n.key == key) {
      at = n.box.getCentre();
      return true;
    }
  return false;
}
bool o3Has(const std::vector<Route>& rs, int src, int dst) {
  for (const auto& r : rs)
    if (r.src == src && r.dst == dst) return true;
  return false;
}
CausalClass o3Class(const std::vector<Route>& rs, int src, int dst) {
  for (const auto& r : rs)
    if (r.src == src && r.dst == dst) return r.cls;
  return CausalClass::Immediate;
}
CausalClass o3Expected(const std::vector<Route>& before, std::uint32_t next, int src, int dst) {
  RouteTable t;
  std::string err;
  t.assign(before, next, err);
  return t.classify(src, dst);
}
}  // namespace

// MO3-DRAG-01, MO3-SELF-01, MO3-PORT-01
void testR2O3Connect() {
  std::fprintf(stderr, "[R2-O : O-3, relier en tirant (MO3-DRAG-01, MO3-SELF-01, MO3-PORT-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-DRAG-01", false, "editeur indisponible");
    tk::result("MO3-SELF-01", false, "editeur indisponible");
    tk::result("MO3-PORT-01", false, "editeur indisponible");
    return;
  }
  o.m->context().netEdit = true;
  int cases = 0, addBad = 0, classBad = 0, undoBad = 0, dupBad = 0, selfCases = 0, selfBad = 0, forbidBad = 0, revBad = 0, missing = 0;
  int dotCases = 0, dotBad = 0;
  std::string first;
  const auto note = [&](const juce::String& t) {
    if (first.empty()) first = t.toStdString();
  };
  // ---- ENGINEERING : FM NETWORK (16) et CROSS NETWORK (39)
  for (int tab = 0; tab < 2; ++tab) {
    for (int x = 0; x < kMaxRoutes; ++x) {
      auto* tool = o3Tool(o, tab);
      if (tool == nullptr) {
        ++missing;
        break;
      }
      if (!tool->belongs(x)) continue;
      ++cases;
      const auto& info = routeSlotInfo(x);
      const auto before = o.p->currentRoutes();
      const auto next = o.p->currentNextRouteId();
      const auto stBefore = o.p->snapshotState();
      const bool was = tool->present(x);
      const auto [ka, kb] = tool->endKeys(x);
      juce::Point<float> pa, pb;
      if (!o3Node(tool->neural().scene(), ka, pa) || !o3Node(tool->neural().scene(), kb, pb)) {
        ++missing;
        note("noeud absent, emplacement " + juce::String(x));
        continue;
      }
      if (ka == kb) pb = pa + juce::Point<float>(12.0f, 0.0f);  // rétroaction : lâcher sur le même opérateur
      o3DragOn(tool->neural(), pa, pb);
      o.refreshNow();
      const auto after = o.p->currentRoutes();
      if (was) {
        if (!(after == before) || tool->selectedSlot() != x) {
          ++dupBad;
          note("doublon ou liaison existante non choisie, emplacement " + juce::String(x));
        }
        continue;
      }
      if (after.size() != before.size() + 1 || !o3Has(after, info.src, info.dst)) {
        ++addBad;
        note("liaison non creee, emplacement " + juce::String(x));
        continue;
      }
      if (o3Class(after, info.src, info.dst) != o3Expected(before, next, info.src, info.dst)) {
        ++classBad;
        note("classe, emplacement " + juce::String(x));
      }
      if (info.src == portNode(info.dst)) {
        ++selfCases;
        if (o3Class(after, info.src, info.dst) != CausalClass::Delayed) ++selfBad;
      }
      o.p->undo();
      o.refreshNow();
      if (!(o.p->snapshotState().routes == stBefore.routes) || !(o.p->snapshotState().params == stBefore.params)) {
        ++undoBad;
        note("Undo, emplacement " + juce::String(x));
      }
    }
  }
  // tirage à rebours (entrée de WT -> opérateur) et paires interdites, lâcher dans le vide
  if (auto* cross = o3Tool(o, 1)) {
    juce::Point<float> py, p2, p1;
    const bool okN = o3Node(cross->neural().scene(), 100 + kPortWtY, py) && o3Node(cross->neural().scene(), kNodeOP2, p2) && o3Node(cross->neural().scene(), kNodeOP1, p1);
    const auto before = o.p->currentRoutes();
    if (okN && !o3Has(before, kNodeOP2, kPortWtY)) {
      o3DragOn(cross->neural(), py, p2);
      o.refreshNow();
      if (!o3Has(o.p->currentRoutes(), kNodeOP2, kPortWtY)) ++revBad;
      o.p->undo();
      o.refreshNow();
    } else {
      ++revBad;
    }
    // essai dans Reason du 2026-12-04 : le point d'une rangée de WT dépasse du cadre de moitié ; lâcher sur sa moitié droite
    // (hors du cadre), ou partir de là, relie aussi (les 7 entrées et la sortie de WT, avec OP2, dans les deux sens)
    std::vector<std::pair<int, juce::Point<float>>> dots;  // copie : la scène est reconstruite à chaque liaison
    for (const auto& n : cross->neural().scene().nodes)
      if (n.shape == sbd::r2::net::Node::Shape::Port && n.label.isNotEmpty()) dots.push_back({n.key, n.in});
    for (const auto& [key, at] : dots)
      for (int dir = 0; dir < 2 && okN; ++dir) {
        const auto tip = at + juce::Point<float>(3.0f, 0.0f);
        const int slot = cross->hostConnectSlot(kNodeOP2, key);
        if (slot < 0) {
          ++dotBad;
          note("point de rangee sans emplacement, cle " + juce::String(key));
          continue;
        }
        const auto& info = routeSlotInfo(slot);
        if (o3Has(o.p->currentRoutes(), info.src, info.dst)) continue;
        ++dotCases;
        const auto st = o.p->snapshotState();
        if (dir == 0) o3DragOn(cross->neural(), p2, tip);
        else o3DragOn(cross->neural(), tip, p2);
        o.refreshNow();
        if (!o3Has(o.p->currentRoutes(), info.src, info.dst)) {
          ++dotBad;
          note(juce::String(dir == 0 ? "lacher" : "depart") + " sur le point de rangee non relie, cle " + juce::String(key));
        }
        o.p->undo();
        o.refreshNow();
        if (!(o.p->snapshotState().routes == st.routes)) ++dotBad;
      }
    const auto st0 = o.p->snapshotState();
    if (okN) {
      o3DragOn(cross->neural(), p1, p2);  // OP1 -> OP2 : pas une liaison CROSS
      o.refreshNow();
      o3DragOn(cross->neural(), p1, cross->neural().sceneArea().getTopLeft() + juce::Point<float>(3.0f, 3.0f));  // dans le vide
      o.refreshNow();
    }
    if (!(o.p->snapshotState() == st0)) ++forbidBad;
  }
  // ---- fixture du réseau réduit legacy : 55 paires ; entrées de WT par la liste (MO3-PORT-01)
  int perfCases = 0, perfBad = 0, portBad = 0, portCases = 0;
  if (auto* nw = o3Perf(o)) {
    std::vector<std::pair<juce::PopupMenu, std::function<void(int)>>> menus;
    nw->menuHook = [&](juce::PopupMenu m, std::function<void(int)> cb) { menus.emplace_back(std::move(m), std::move(cb)); };
    for (int x = 0; x < kMaxRoutes; ++x) {
      const auto& info = routeSlotInfo(x);
      const auto& L = nw->layout();
      const int from = info.kind == RouteKind::CrossForward ? kNodeWT : info.src;
      const int to = info.kind == RouteKind::CrossReverse ? kNodeWT : portNode(info.dst);
      auto pa = L.nodes[static_cast<size_t>(from)], pb = L.nodes[static_cast<size_t>(to)];
      if (from == to) pb = pa + juce::Point<float>(7.0f, 0.0f);
      const auto before = o.p->currentRoutes();
      const auto stBefore = o.p->snapshotState();
      const bool was = o3Has(before, info.src, info.dst);
      ++perfCases;
      menus.clear();
      o3DragOn(*nw, pa, pb);
      if (info.kind == RouteKind::CrossReverse) {  // sur WT : liste des entrées
        ++portCases;
        if (menus.size() != 1) {
          ++portBad;
          note("NetworkView legacy : liste des entrees de WT absente, emplacement " + juce::String(x));
          continue;
        }
        int items = 0, tickBad = 0;
        bool hasPort = false;
        for (juce::PopupMenu::MenuItemIterator it(menus[0].first); it.next();) {
          const auto& item = it.getItem();
          if (item.itemID <= 0) continue;
          ++items;
          const int port = item.itemID - 1;
          if (item.isTicked != o3Has(before, info.src, port)) ++tickBad;
          hasPort = hasPort || port == info.dst;
        }
        if (items != 7 || tickBad != 0 || !hasPort) {
          ++portBad;
          note("NetworkView legacy : liste " + juce::String(items) + " entrees, coches fausses " + juce::String(tickBad));
        }
        menus[0].second(info.dst + 1);
      }
      o.refreshNow();
      const auto after = o.p->currentRoutes();
      if (was) {
        if (!(after == before)) {
          ++perfBad;
          note("NetworkView legacy : doublon, emplacement " + juce::String(x));
        }
        continue;
      }
      if (after.size() != before.size() + 1 || !o3Has(after, info.src, info.dst)) {
        ++perfBad;
        note("NetworkView legacy : liaison non creee, emplacement " + juce::String(x));
        continue;
      }
      o.p->undo();
      o.refreshNow();
      if (!(o.p->snapshotState().routes == stBefore.routes) || !(o.p->snapshotState().params == stBefore.params)) {
        ++undoBad;
        note("NetworkView legacy : Undo, emplacement " + juce::String(x));
      }
    }
    // interdits : vers BUS, BUS -> opérateur
    menus.clear();
    const auto st0 = o.p->snapshotState();
    const auto& L = nw->layout();
    o3DragOn(*nw, L.nodes[kNodeOP1], L.nodes[kNodeBUS]);
    o3DragOn(*nw, L.nodes[kNodeBUS], L.nodes[kNodeOP2]);
    o.refreshNow();
    if (!(o.p->snapshotState() == st0) || !menus.empty()) ++forbidBad;
    nw->menuHook = nullptr;
  } else {
    ++missing;
  }
  const bool okDrag = missing == 0 && cases == 55 && addBad == 0 && classBad == 0 && undoBad == 0 && dupBad == 0 && revBad == 0 && forbidBad == 0 && perfCases == 55 &&
                      perfBad == 0 && dotCases == 16 && dotBad == 0;
  TK_CHECK(okDrag);
  tk::result("MO3-DRAG-01", okDrag,
             "ENGINEERING (FM et CROSS) : %d emplacements tires d'un noeud a l'autre : liaison non creee %d, classe differente de celle du moteur %d, Undo ne rendant "
             "pas l'etat d'avant %d, doublon ou existante non choisie %d ; tirage a rebours (entree de WT -> OP2) faux %d ; point d'une rangee de WT (moitie hors du "
             "cadre, lacher et depart) : %d tirages, fautes %d ; interdits et vide avec effet %d ; fixture NetworkView legacy : %d paires, fautes %d ; composants absents %d%s%s",
             cases, addBad, classBad, undoBad, dupBad, revBad, dotCases, dotBad, forbidBad, perfCases, perfBad, missing, first.empty() ? "" : " ; premier : ",
             first.c_str());
  const bool okSelf = selfCases == 4 && selfBad == 0;
  TK_CHECK(okSelf);
  tk::result("MO3-SELF-01", okSelf, "lacher un operateur sur lui-meme : %d retroactions creees, classe non retardee %d", selfCases, selfBad);
  const bool okPort = portCases == 35 && portBad == 0;
  TK_CHECK(okPort);
  tk::result("MO3-PORT-01", okPort, "fixture NetworkView legacy, lacher sur WT : %d tirages, liste fausse (7 entrees, coches = deja reliees, entree attendue) ou absente %d", portCases, portBad);
}

// MO3-DEPTH-01, MO3-NEW-01
void testR2O3Depth() {
  std::fprintf(stderr, "[R2-O : O-3, profondeur sur la fleche (MO3-DEPTH-01, MO3-NEW-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-DEPTH-01", false, "editeur indisponible");
    tk::result("MO3-NEW-01", false, "editeur indisponible");
    return;
  }
  o.m->context().netEdit = true;
  int bad = 0;
  std::string first;
  const auto fail = [&](const juce::String& t) {
    ++bad;
    if (first.empty()) first = t.toStdString();
  };
  const auto others = [&](ParamId keep) {
    std::vector<float> v;
    for (int i = 0; i < kNumParams; ++i)
      if (i != idx(keep)) v.push_back(o.p->parameters().base(i));
    return v;
  };
  // ---- ENGINEERING : pastille de OP2 -> OP1
  const auto id = ParamId::DepthOp2Op1;
  const int slot = routeSlot(kNodeOP2, kNodeOP1);
  double normD = 0.0, fineD = 0.0;
  int gestures = 0, chips = 0;
  if (auto* tool = o3Tool(o, 0)) {
    for (bool fine : {false, true}) {
      const auto& sc = tool->neural().scene();
      int k = -1;
      for (size_t i = 0; i < sc.links.size(); ++i)
        if (sc.links[i].slot == slot) k = static_cast<int>(i);
      const auto r = sbd::r2::net::valueChipRect(sc, k);
      if (r.isEmpty()) {
        fail("pastille absente");
        break;
      }
      ++chips;
      if (sc.links[static_cast<size_t>(k)].value != displayValue(id, o.value(id))) fail("valeur affichee differente du texte du parametre");
      GestO gl;
      o.param(id)->addListener(&gl);
      const float v0 = o.param(id)->getValue();
      const auto oth = others(id);
      auto& nv = tool->neural();
      const auto c = r.getCentre();
      nv.mouseMove(mouseO3(nv, c, c, false, fine));
      nv.mouseDown(mouseO3(nv, c, c, false, fine));
      nv.mouseDrag(mouseO3(nv, c + juce::Point<float>(0.0f, -22.0f), c, true, fine));
      nv.mouseDrag(mouseO3(nv, c + juce::Point<float>(0.0f, -44.0f), c, true, fine));
      nv.mouseUp(mouseO3(nv, c + juce::Point<float>(0.0f, -44.0f), c, true, fine));
      o.param(id)->removeListener(&gl);
      o.refreshNow();
      const double d = static_cast<double>(o.param(id)->getValue() - v0);
      (fine ? fineD : normD) = d;
      gestures += gl.n;
      if (gl.n != 2) fail("gestes hote " + juce::String(gl.n) + " (attendu 2)");
      if (!(others(id) == oth)) fail("un autre parametre a bouge");
      o.p->undo();
      o.refreshNow();
      if (std::fabs(o.param(id)->getValue() - v0) > 1.0e-6f) fail("Undo ne rend pas la profondeur");
    }
    if (std::fabs(normD - 44.0 / tok::dragPixelsFull) > 0.01) fail("course normale " + juce::String(normD, 4));
    if (std::fabs(fineD - 44.0 / tok::dragPixelsFull * tok::fineFactor) > 0.002) fail("course fine " + juce::String(fineD, 4));
    // double-clic : saisie
    {
      const auto& sc = tool->neural().scene();
      int k = -1;
      for (size_t i = 0; i < sc.links.size(); ++i)
        if (sc.links[i].slot == slot) k = static_cast<int>(i);
      const auto c = sbd::r2::net::valueChipRect(sc, k).getCentre();
      tool->neural().mouseDoubleClick(mouseO3(tool->neural(), c, c, false, false));
      bool entry = false;
      if (auto* d = tool->card().depth())
        for (auto* ch : d->getChildren()) entry = entry || (dynamic_cast<juce::TextEditor*>(ch) != nullptr && ch->isVisible());
      if (!entry) fail("double-clic sans saisie");
    }
  } else {
    fail("FM NETWORK absent");
  }
  // ---- NetworkView legacy : étiquette survolée de OP2 -> OP1
  int perfGest = 0;
  double perfD = 0.0;
  bool perfEntry = false;
  if (auto* nw = o3Perf(o)) {
    int route = -1;
    const auto rs = nw->routes();
    for (size_t i = 0; i < rs.size(); ++i)
      if (rs[i].src == kNodeOP2 && rs[i].dst == kNodeOP1) route = static_cast<int>(i);
    juce::Rectangle<float> box;
    for (const auto& lb : nw->layout().labels)
      if (lb.route == route) box = lb.box;
    if (box.isEmpty()) {
      fail("NetworkView legacy : etiquette absente");
    } else {
      GestO gl;
      o.param(id)->addListener(&gl);
      const float v0 = o.param(id)->getValue();
      const auto oth = others(id);
      const auto c = box.getCentre();
      nw->mouseMove(mouseO3(*nw, c, c, false, false));
      if (nw->hoverRoute() != route) fail("NetworkView legacy : survol non pris");
      nw->mouseDown(mouseO3(*nw, c, c, false, false));
      nw->mouseDrag(mouseO3(*nw, c + juce::Point<float>(0.0f, -44.0f), c, true, false));
      nw->mouseUp(mouseO3(*nw, c + juce::Point<float>(0.0f, -44.0f), c, true, false));
      o.param(id)->removeListener(&gl);
      perfGest = gl.n;
      perfD = static_cast<double>(o.param(id)->getValue() - v0);
      if (gl.n != 2) fail("NetworkView legacy : gestes hote " + juce::String(gl.n));
      if (std::fabs(perfD - 44.0 / tok::dragPixelsFull) > 0.01) fail("NetworkView legacy : course " + juce::String(perfD, 4));
      if (!(others(id) == oth)) fail("NetworkView legacy : un autre parametre a bouge");
      o.p->undo();
      o.refreshNow();
      if (std::fabs(o.param(id)->getValue() - v0) > 1.0e-6f) fail("NetworkView legacy : Undo");
      // double-clic : saisie, puis Entrée
      nw->mouseMove(mouseO3(*nw, c, c, false, false));
      nw->mouseDoubleClick(mouseO3(*nw, c, c, false, false));
      if (auto* e = nw->depthEntry()) {
        perfEntry = true;
        e->setText("1.5", juce::dontSendNotification);
        if (e->onReturnKey) e->onReturnKey();
        if (std::fabs(o.value(id) - 1.5f) > 1.0e-3f) fail("NetworkView legacy : saisie non appliquee");
        o.p->undo();
      } else {
        fail("NetworkView legacy : double-clic sans saisie");
      }
    }
  } else {
    fail("NetworkView legacy : reseau absent");
  }
  const bool okDepth = bad == 0 && chips == 2;
  TK_CHECK(okDepth);
  tk::result("MO3-DEPTH-01", okDepth,
             "ENGINEERING, pastille de OP2 -> OP1 (%d gestes) : course normale %.4f (attendu %.4f), fine %.4f (attendu %.4f), gestes hote %d (attendu 4) ; "
             "fixture NetworkView legacy, etiquette survolee : course %.4f, gestes hote %d, saisie %d ; fautes %d%s%s",
             chips, normD, 44.0 / tok::dragPixelsFull, fineD, 44.0 / tok::dragPixelsFull * tok::fineFactor, gestures, perfD, perfGest, perfEntry ? 1 : 0, bad,
             first.empty() ? "" : " ; premier : ", first.c_str());
  // ---- MO3-NEW-01 : profondeur à la création
  int newBad = 0;
  std::string newFirst;
  const auto nfail = [&](const juce::String& t) {
    ++newBad;
    if (newFirst.empty()) newFirst = t.toStdString();
  };
  struct C {
    int tab, src, dst;
    float preset;  // < -5 : laissé tel quel (zéro par défaut)
    float expect;
  };
  const C cs[] = {{0, kNodeOP3, kNodeOP1, -9.0f, 0.25f * 8.0f}, {0, kNodeOP4, kNodeOP1, 1.3f, 1.3f}, {1, kNodeOP1, kPortWtY, -9.0f, 0.25f * 1.0f}, {1, kNodeOP2, kPortWtZ, -0.4f, -0.4f}};
  for (const auto& c : cs) {
    const auto dp = routeSlotInfo(routeSlot(c.src, c.dst)).depthParam;
    if (c.preset > -5.0f) o.set(dp, c.preset);
    const float pre = o.value(dp);
    if (c.preset < -5.0f && std::fabs(pre) > 1.0e-6f) nfail("profondeur de depart non nulle");
    auto* tool = o3Tool(o, c.tab);
    if (tool == nullptr) {
      nfail("outil absent");
      continue;
    }
    const auto [ka, kb] = tool->endKeys(routeSlot(c.src, c.dst));
    juce::Point<float> pa, pb;
    if (!o3Node(tool->neural().scene(), ka, pa) || !o3Node(tool->neural().scene(), kb, pb)) {
      nfail("noeud absent");
      continue;
    }
    o3DragOn(tool->neural(), pa, pb);
    o.refreshNow();
    if (!o3Has(o.p->currentRoutes(), c.src, c.dst)) nfail("liaison non creee");
    if (std::fabs(o.value(dp) - c.expect) > 1.0e-4f) nfail("profondeur " + juce::String(o.value(dp), 3) + " au lieu de " + juce::String(c.expect, 3));
    o.p->undo();  // une seule annulation : route et profondeur
    o.refreshNow();
    if (o3Has(o.p->currentRoutes(), c.src, c.dst) || std::fabs(o.value(dp) - pre) > 1.0e-5f) nfail("Undo unique ne rend pas route et profondeur");
  }
  const bool okNew = newBad == 0;
  TK_CHECK(okNew);
  tk::result("MO3-NEW-01", okNew,
             "4 creations (FM et CROSS ; profondeur a zero : 25 %% de la plage positive, 2,00 rad et +0,25 ; deja reglee : gardee, 1,30 rad et -0,40) : fautes %d "
             "(route et profondeur dans une seule annulation)%s%s",
             newBad, newFirst.empty() ? "" : " ; premier : ", newFirst.c_str());
}

// MO3-MENU-01
void testR2O3Menu() {
  std::fprintf(stderr, "[R2-O : O-3, clic droit et clavier (MO3-MENU-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-MENU-01", false, "editeur indisponible");
    return;
  }
  o.m->context().netEdit = true;
  int bad = 0;
  std::string first;
  const auto fail = [&](const juce::String& t) {
    ++bad;
    if (first.empty()) first = t.toStdString();
  };
  const int slot = routeSlot(kNodeOP2, kNodeOP1);
  std::vector<std::pair<juce::PopupMenu, std::function<void(int)>>> menus;
  const auto items = [](const juce::PopupMenu& m) {
    juce::StringArray t;
    for (juce::PopupMenu::MenuItemIterator it(m); it.next();)
      if (it.getItem().itemID > 0) t.add(juce::String(it.getItem().itemID) + ":" + it.getItem().text);
    return t;
  };
  if (auto* tool = o3Tool(o, 0)) {
    tool->menuHook = [&](juce::PopupMenu m, std::function<void(int)> cb) { menus.emplace_back(std::move(m), std::move(cb)); };
    const auto chipAt = [&] {
      const auto& sc = tool->neural().scene();
      for (size_t i = 0; i < sc.links.size(); ++i)
        if (sc.links[i].slot == slot) return sbd::r2::net::valueChipRect(sc, static_cast<int>(i)).getCentre();
      return juce::Point<float>();
    };
    auto c = chipAt();
    tool->neural().mouseDown(mouseO3(tool->neural(), c, c, false, false, true));
    tool->neural().mouseUp(mouseO3(tool->neural(), c, c, false, false, true));
    if (menus.size() != 1) {
      fail("clic droit sans menu");
    } else {
      const auto t = items(menus[0].first);
      if (t.size() != 2 || t[0] != juce::String::fromUTF8("1:Set depth\xe2\x80\xa6") || t[1] != "2:Remove") fail("menu : " + t.joinIntoString(", "));
      const auto before = o.p->snapshotState();
      menus[0].second(2);
      o.refreshNow();
      if (o3Has(o.p->currentRoutes(), kNodeOP2, kNodeOP1)) fail("Remove sans effet");
      o.p->undo();
      o.refreshNow();
      if (!(o.p->snapshotState().routes == before.routes)) fail("Remove : une annulation ne rend pas la route");
      tool->linkMenuAction(slot, 1);
      bool entry = false;
      if (auto* d = tool->card().depth())
        for (auto* ch : d->getChildren()) entry = entry || (dynamic_cast<juce::TextEditor*>(ch) != nullptr && ch->isVisible());
      if (!entry) fail("Set depth sans saisie");
    }
    // clavier : Suppr sur la liaison choisie
    tool->selectSlot(slot);
    tool->neural().keyPressed(juce::KeyPress(juce::KeyPress::deleteKey));
    o.refreshNow();
    if (o3Has(o.p->currentRoutes(), kNodeOP2, kNodeOP1)) fail("Suppr sans effet");
    o.p->undo();
    o.refreshNow();
    tool->menuHook = nullptr;
  } else {
    fail("FM NETWORK absent");
  }
  menus.clear();
  if (auto* nw = o3Perf(o)) {
    nw->menuHook = [&](juce::PopupMenu m, std::function<void(int)> cb) { menus.emplace_back(std::move(m), std::move(cb)); };
    int route = -1;
    const auto rs = nw->routes();
    for (size_t i = 0; i < rs.size(); ++i)
      if (rs[i].src == kNodeOP2 && rs[i].dst == kNodeOP1) route = static_cast<int>(i);
    juce::Point<float> c;
    for (const auto& lb : nw->layout().labels)
      if (lb.route == route) c = lb.box.getCentre();
    nw->mouseDown(mouseO3(*nw, c, c, false, false, true));
    nw->mouseUp(mouseO3(*nw, c, c, false, false, true));
    if (menus.size() != 1) {
      fail("NetworkView legacy : clic droit sans menu");
    } else {
      const auto t = items(menus[0].first);
      if (t.size() != 3 || t[2] != "3:Open in ENGINEERING") fail("NetworkView legacy : menu " + t.joinIntoString(", "));
      menus[0].second(1);
      if (nw->depthEntry() == nullptr) fail("NetworkView legacy : Set depth sans saisie");
      const auto before = o.p->snapshotState();
      nw->routeMenuAction(route, 2);
      o.refreshNow();
      if (o3Has(o.p->currentRoutes(), kNodeOP2, kNodeOP1)) fail("NetworkView legacy : Remove sans effet");
      o.p->undo();
      o.refreshNow();
      if (!(o.p->snapshotState().routes == before.routes)) fail("NetworkView legacy : Remove, une annulation");
      // Open in ENGINEERING : FM NETWORK montré
      auto* nw2 = o3Perf(o);
      if (nw2 != nullptr) {
        const auto rs2 = nw2->routes();
        int r2 = -1;
        for (size_t i = 0; i < rs2.size(); ++i)
          if (rs2[i].src == kNodeOP2 && rs2[i].dst == kNodeOP1) r2 = static_cast<int>(i);
        nw2->routeMenuAction(r2, 3);
        o.refreshNow();
        auto* t2 = o3Showing<NetworkTool>(*o.m);
        if (o.m->space() != 2 || t2 == nullptr || t2->kind() != NetworkTool::Kind::Fm) fail("NetworkView legacy : Open in ENGINEERING");
      }
    }
    if (auto* nw3 = o3Perf(o)) nw3->menuHook = nullptr;
  } else {
    fail("NetworkView legacy : reseau absent");
  }
  const bool ok = bad == 0;
  TK_CHECK(ok);
  tk::result("MO3-MENU-01", ok,
             "clic droit sur une liaison (ENGINEERING : Set depth..., Remove ; fixture NetworkView legacy : en plus Open in ENGINEERING) : menu, Remove = une transaction "
             "(une annulation), Set depth ouvre la saisie, Suppr garde son effet : fautes %d%s%s",
             bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// MO3-WORDS-01
void testR2O3Words() {
  std::fprintf(stderr, "[R2-O : O-3, mots des reseaux (MO3-WORDS-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-WORDS-01", false, "editeur indisponible");
    return;
  }
  const char* forbidden[] = {"D (T2)", "T2", "ADD:", "INACTIVE", "SHOW AVAILABLE", "NEURAL", "Topology", "StableRouteID", "STABLE ID", "ROUTE ID", "Immediate", "Delayed"};
  int texts = 0, hits = 0, offBad = 0;
  std::string first;
  const auto check = [&](const juce::String& t, const char* where) {
    if (t.isEmpty()) return;
    ++texts;
    bool bad = false;
    for (const auto* w : forbidden) bad = bad || t.contains(w);
    for (int i = 0; i + 1 < t.length(); ++i) bad = bad || (t[i] == '#' && juce::CharacterFunctions::isDigit(t[i + 1]));
    if (bad) {
      ++hits;
      if (first.empty()) first = (juce::String(where) + " : " + t).toStdString();
    }
  };
  o.m->context().netEdit = true;
  o.p->applyTopology({RouteTable::Op::add(kNodeOP1, kNodeOP1), RouteTable::Op::add(kNodeOP2, kPortWtX)});  // une boucle, une entrée de WT
  for (int tab = 0; tab < 2; ++tab) {
    auto* tool = o3Tool(o, tab);
    if (tool == nullptr) {
      ++hits;
      continue;
    }
    for (int show = 0; show < 2; ++show) {
      if ((tool->availableKey().getToggleState() ? 1 : 0) != show) tool->availableKey().triggerClick();
      o.refreshNow();
      for (int k = 0; k < tool->viewSwitch().count(); ++k) check(tool->viewSwitch().name(k), "vues");
      for (int k = 0; k < tool->stateTabs().count(); ++k) check(tool->stateTabs().name(k), "filtres");
      check(tool->availableKey().getButtonText(), "bascule");
      check(tool->counter().getText(), "compteur");
      check(tool->hint().getText(), "aide");
      check(tool->neural().mount().title, "titre");
      check(tool->neural().mount().source, "SRC");
      for (const auto& l : tool->neural().scene().links) {
        check(l.text, "liaison");
        check(l.value, "valeur");
      }
      // carte : sans choix, nœud, liaison présente, emplacement libre
      tool->clearSelection();
      check(tool->card().title(), "carte");
      for (const auto& [k, v] : tool->card().rows()) check(k + " " + v, "carte");
      tool->focusNode(tab == 0 ? kNodeOP1 : kNodeOP2);
      for (const auto& [k, v] : tool->card().rows()) check(k + " " + v, "carte noeud");
      for (int x : tool->slots()) {
        tool->selectSlot(x);
        check(tool->card().title(), "carte liaison");
        for (const auto& [k, v] : tool->card().rows()) check(k + " " + v, "carte liaison");
        check(tool->card().routeKey().getButtonText(), "touche");
      }
      tool->clearSelection();
    }
    // vue LIST
    tool->setView(1);
    o.refreshNow();
    for (const auto& h : RouteTableView::headers(true)) check(h, "en-tetes");
    for (auto* r : tool->table().rows()) {
      check(r->routeText(), "rangee");
      check(r->classText(), "rangee");
      check(r->statusText(), "rangee");
      check(r->idText(), "rangee");
      check(r->action().getButtonText(), "rangee");
    }
    check(tool->hint().getText(), "aide LIST");
    tool->setView(0);
  }
  if (auto* nw = o3Perf(o)) {
    check(nw->sourceText(), "NetworkView legacy SRC");
    for (size_t i = 0; i < nw->routes().size(); ++i) {
      const auto m = nw->routeMenu(static_cast<int>(i));  // le menu doit vivre pendant le parcours
      for (juce::PopupMenu::MenuItemIterator it(m); it.next();) check(it.getItem().text, "NetworkView legacy menu");
    }
    for (int src = kNodeOP1; src <= kNodeBUS; ++src) {
      const auto m = nw->portMenu(src);
      for (juce::PopupMenu::MenuItemIterator it(m); it.next();) check(it.getItem().text, "NetworkView legacy entrees");
    }
  } else {
    ++hits;
  }
  // interrupteur éteint : mots d'avant inchangés
  o.m->context().netEdit = false;
  if (auto* tool = o3Tool(o, 0)) {
    tool->clearSelection();
    if (tool->viewSwitch().name(0) == "GRAPH" || tool->stateTabs().name(3) != "D (T2)" || !tool->counter().getText().contains("routes")) ++offBad;
  } else {
    ++offBad;
  }
  if (auto* nw = o3Perf(o))
    if (!nw->sourceText().contains("Delayed (T2)")) ++offBad;
  const bool ok = hits == 0 && offBad == 0 && texts > 200;
  TK_CHECK(ok);
  tk::result("MO3-WORDS-01", ok,
             "interrupteur allume : %d textes lus (FM et CROSS : barre, compteur, aide, titre et SRC, liaisons, valeurs, carte sans choix, noeud, chaque "
             "emplacement, vue LIST ; fixture NetworkView legacy : SRC, menus) : mots de developpeur %d ; interrupteur eteint, mots d'avant absents %d%s%s",
             texts, hits, offBad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// MO3-LAY-01, MO3-COST-01
void testR2O3Layout() {
  std::fprintf(stderr, "[R2-O : O-3, mise en page et cout (MO3-LAY-01, MO3-COST-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-LAY-01", false, "editeur indisponible");
    tk::result("MO3-COST-01", false, "editeur indisponible");
    return;
  }
  o.m->context().netEdit = true;
  // FM : les 16 liaisons ; CROSS : 12 liaisons de plus (avant, arrière, BUS)
  std::vector<RouteTable::Op> ops;
  for (int x = 0; x < kMaxRoutes; ++x) {
    const auto& i = routeSlotInfo(x);
    if (o3Has(o.p->currentRoutes(), i.src, i.dst)) continue;
    if (i.kind == RouteKind::Internal || i.dst == kPortWtFreq || i.dst == kPortWtChar || (i.kind == RouteKind::CrossForward)) ops.push_back(RouteTable::Op::add(i.src, i.dst));
  }
  for (const auto& op : ops) o.p->applyTopology({op});
  for (int x = 0; x < kMaxRoutes; ++x) o.set(routeSlotInfo(x).depthParam, paramSpec(routeSlotInfo(x).depthParam).maxValue * 0.3f);
  int cases = 0, chipNode = 0, chipOut = 0, cut = 0, chipsSeen = 0, labels = 0, labelChip = 0, labelNode = 0, labelOther = 0, labelNoChip = 0, labelTiny = 0, labelTinyHit = 0;
  std::string first;
  const auto note = [&](const juce::String& t) {
    if (first.empty()) first = t.toStdString();
  };
  struct Sz {
    int w, h;
  };
  for (const Sz sz : {Sz{1440, 900}, Sz{960, 640}})
    for (int z : {75, 100, 150}) {
      o.m->setBounds(0, 0, sz.w, sz.h);
      o.m->setZoomPercent(z);
      for (int tab = 0; tab < 2; ++tab) {
        auto* tool = o3Tool(o, tab);
        if (tool == nullptr) continue;
        ++cases;
        const auto& sc = tool->neural().scene();
        for (size_t k = 0; k < sc.links.size(); ++k) {
          const auto r = sbd::r2::net::valueChipRect(sc, static_cast<int>(k));
          if (r.isEmpty()) continue;
          ++chipsSeen;
          if (!sc.area.contains(r)) {
            ++chipOut;
            note("pastille hors de la vue " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " %");
          }
          for (const auto& n : sc.nodes)
            if (r.intersects(n.box)) {
              ++chipNode;
              note("pastille sur un noeud (" + n.label + ") " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " %");
            }
        }
        // carte : valeurs entières (corps de la carte, réduction permise jusqu'à 0,85 comme le dessin) ; sans choix, nœud, liaison
        const auto cardRows = [&](const char* what) {
          const float avail = tool->card().valueWidth();
          for (const auto& [k, v] : tool->card().rows()) {
            const float tw = juce::GlyphArrangement::getStringWidth(sbd::r2::valueFont(11.0f), v) * 0.85f;
            if (v.isNotEmpty() && tw > avail + 0.5f) {
              ++cut;
              note(juce::String("carte (") + what + ") coupee " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " % : " + k + " " + v);
              std::fprintf(stderr, "  MO3-LAY-01 carte (%s) %dx%d %d %% : %s %s (%.0f > %.0f)\n", what, sz.w, sz.h, z, k.toRawUTF8(), v.toRawUTF8(), static_cast<double>(tw),
                           static_cast<double>(avail));
            }
          }
        };
        // libellé de la liaison choisie (essai dans Reason du 2026-12-04) : jamais sur sa pastille de profondeur (à 2 px près)
        // ni sur un nœud ; il ne couvre une autre pastille que faute de place (compté, sans échec)
        for (int x = 0; x < kMaxRoutes; ++x) {
          if (!tool->belongs(x) || !tool->present(x)) continue;
          tool->selectSlot(x);
          const int sel = sbd::r2::net::selectedLink(sc);
          if (sel < 0) continue;
          ++labels;
          const auto lab = sbd::r2::net::linkChipRect(sc, sc.links[static_cast<size_t>(sel)]);
          const auto own = sbd::r2::net::valueChipRect(sc, sel);
          // vue minuscule (960 x 640 à 150 % : réseau de 348 x 178 px) : un libellé de 120 à 200 px n'a nulle part où se
          // poser à l'écart ; la place la moins chargée est prise, relevée sans échec
          if (sc.area.getHeight() < 220.0f || sc.area.getWidth() < 420.0f) {
            ++labelTiny;
            bool hit = !own.isEmpty() && lab.intersects(own.expanded(2.0f));
            for (const auto& n : sc.nodes) hit = hit || lab.intersects(n.box);
            labelTinyHit += hit ? 1 : 0;
            continue;
          }
          if (own.isEmpty()) {
            ++labelNoChip;  // pastille absente faute de place (permis, MO3-LAY-01) : rien à toucher
          } else if (lab.intersects(own.expanded(2.0f))) {
            ++labelChip;
            note("libelle sur sa pastille, emplacement " + juce::String(x) + " " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " %");
          }
          for (size_t k = 0; k < sc.links.size(); ++k) {
            const auto r = sbd::r2::net::valueChipRect(sc, static_cast<int>(k));
            if (static_cast<int>(k) != sel && !r.isEmpty() && lab.intersects(r)) {
              ++labelOther;
              break;
            }
          }
          for (const auto& n : sc.nodes)
            if (lab.intersects(n.box)) {
              ++labelNode;
              note("libelle sur un noeud (" + n.label + "), emplacement " + juce::String(x) + " " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " %");
              break;
            }
        }
        tool->clearSelection();
        cardRows("sans choix");
        tool->focusNode(kNodeOP2);
        cardRows("noeud");
        tool->selectSlot(tab == 0 ? routeSlot(kNodeOP2, kNodeOP1) : routeSlot(kNodeOP1, kPortWtX));
        cardRows("liaison");
        tool->clearSelection();
        // textes : aide et compteur entiers (corps de la police des étiquettes de l'outil)
        for (auto* l : {&tool->hint(), &tool->counter()}) {
          const float tw = juce::GlyphArrangement::getStringWidth(l->getFont(), l->getText());
          if (tw > static_cast<float>(l->getWidth()) + 0.5f) {
            ++cut;
            std::fprintf(stderr, "  MO3-LAY-01 texte %dx%d %d %% : %s (%.0f > %d)\n", sz.w, sz.h, z, l->getText().toRawUTF8(), static_cast<double>(tw), l->getWidth());
            note("texte coupe " + juce::String(sz.w) + "x" + juce::String(sz.h) + " " + juce::String(z) + " % (" + juce::String(tw, 0) + " > " + juce::String(l->getWidth()) + ") : " + l->getText());
          }
        }
      }
    }
  o.m->setZoomPercent(100);
  o.m->setBounds(0, 0, 1440, 900);
  const bool okLay = cases == 12 && chipsSeen > 0 && chipNode == 0 && chipOut == 0 && cut == 0 && labels > 0 && labelChip == 0 && labelNode == 0;
  TK_CHECK(okLay);
  tk::result("MO3-LAY-01", okLay,
             "%d cas (1440 x 900 et 960 x 640, zooms 75 / 100 / 150 %%, FM 16 liaisons et CROSS) : %d pastilles, sur un noeud %d, hors de la vue %d ; libelles de "
             "la liaison choisie %d, sur sa pastille (a 2 px pres) %d, sur un noeud %d (releves sans echec : sans pastille faute de place %d ; couvrant une "
             "autre pastille faute de place %d ; vue minuscule 348 x 178 px %d, dont touchant sa pastille ou un noeud %d) ; aide ou compteur coupes %d%s%s",
             cases, chipsSeen, chipNode, chipOut, labels, labelChip, labelNode, labelNoChip, labelOther, labelTiny, labelTinyHit, cut,
             first.empty() ? "" : " ; premier : ", first.c_str());
  // ---- MO3-COST-01
  auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(o.host.getPeer());
  juce::AudioBuffer<float> buf(2, 256);
  const auto blocks = [&](int n) {
    for (int b = 0; b < n; ++b) {
      buf.clear();
      juce::MidiBuffer midi;
      o.p->processBlock(buf, midi);
      o.refreshNow();
    }
  };
  const auto median = [](juce::Component& c, float scale) {
    juce::Image img(juce::Image::ARGB, std::max(1, juce::roundToInt(static_cast<float>(c.getWidth()) * scale)), std::max(1, juce::roundToInt(static_cast<float>(c.getHeight()) * scale)), true);
    std::vector<double> t;
    for (int i = 0; i < 32; ++i) {
      const auto t0 = std::chrono::steady_clock::now();
      {
        juce::Graphics g(img);
        g.addTransform(juce::AffineTransform::scale(scale));
        c.paintEntireComponent(g, true);
      }
      if (i >= 2) t.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];
  };
  int restEng = -1, restPerf = -1, outside = -1;
  std::string cost;
  if (peer != nullptr) {
    if (auto* tool = o3Tool(o, 0)) {
      blocks(30);
      const auto area = o.host.getLocalArea(tool, tool->getLocalBounds());
      peer->recordCalls = true;
      peer->calls.clear();
      blocks(60);
      restEng = 0;
      for (const auto& c : peer->calls)
        if (c.intersects(area)) ++restEng;
      // pendant un tirage : seul le réseau se redessine
      juce::Point<float> a, b;
      auto& nv = tool->neural();
      if (o3Node(nv.scene(), kNodeOP3, a) && o3Node(nv.scene(), kNodeOP1, b)) {
        nv.mouseDown(mouseO3(nv, a, a, false, false));
        o.refreshNow();
        peer->calls.clear();
        const auto nvArea = o.host.getLocalArea(&nv, nv.getLocalBounds());
        for (int s = 1; s <= 10; ++s) {
          nv.mouseDrag(mouseO3(nv, a + (b - a) * (static_cast<float>(s) / 10.0f), a, true, false));
          o.refreshNow();
        }
        outside = 0;
        for (const auto& c : peer->calls)
          if (!nvArea.contains(c)) ++outside;
        nv.mouseUp(mouseO3(nv, a + juce::Point<float>(1.0f, 1.0f), a, false, false));  // lâché hors cible : aucune liaison
        o.refreshNow();
      }
      peer->recordCalls = false;
      char line[160];
      std::snprintf(line, sizeof line, "FM 16 liaisons et pastilles x1 %.2f ms, x2 %.2f ms", median(tool->neural(), 1.0f), median(tool->neural(), 2.0f));
      cost += line;
    }
    if (auto* tool = o3Tool(o, 1)) {
      char line[96];
      std::snprintf(line, sizeof line, " ; CROSS x1 %.2f ms, x2 %.2f ms", median(tool->neural(), 1.0f), median(tool->neural(), 2.0f));
      cost += line;
    }
    if (auto* nw = o3Perf(o)) {
      blocks(30);
      const auto area = o.host.getLocalArea(nw, nw->getLocalBounds());
      peer->recordCalls = true;
      peer->calls.clear();
      blocks(60);
      restPerf = 0;
      for (const auto& c : peer->calls)
        if (c.intersects(area)) ++restPerf;
      peer->recordCalls = false;
      char line[96];
      std::snprintf(line, sizeof line, " ; NetworkView legacy x1 %.2f ms, x2 %.2f ms", median(*nw, 1.0f), median(*nw, 2.0f));
      cost += line;
    }
  }
  const bool okCost = restEng == 0 && restPerf == 0 && outside == 0;
  TK_CHECK(okCost);
  tk::result("MO3-COST-01", okCost,
             "(a) repos (60 rafraichissements, blocs sans note) : zones invalidees dans FM NETWORK %d, dans le reseau de fixture NetworkView legacy %d ; (b) pendant un tirage "
             "(10 pas) : zones invalidees hors du reseau %d ; (c) cout de dessin publie (mediane de 30) : %s ; (d) ENG-2, GS-05, GS-06 : GC-01 a la mise en service",
             restEng, restPerf, outside, cost.c_str());
}

// MO3-MSG-01 (décision du propriétaire du 2026-12-04, réponse lue à 22 h 43 : « Corriger, même version », verrou plugin/
// levé pour cette seule correction) : après une modification (relier en tirant, Annuler, Rétablir), la barre d'état
// n'annonce plus « State loaded » ; au chargement d'un preset ou d'un projet, si (le message reste le même).
void testR2O3Message() {
  std::fprintf(stderr, "[R2-O : O-3, message d'etat apres une modification (MO3-MSG-01)]\n");
  RigO o;
  if (!o.open()) {
    tk::result("MO3-MSG-01", false, "editeur indisponible");
    return;
  }
  o.m->context().netEdit = true;
  int bad = 0, steps = 0;
  std::string first, seen;
  const auto expect = [&](const char* what, bool loaded) {
    ++steps;
    for (int i = 0; i < 2; ++i) o.refreshNow();
    const auto t = o.m->statusLabel().getText();
    if (t.contains("State loaded") != loaded) {
      ++bad;
      if (first.empty()) first = std::string(what) + " : \"" + t.toStdString() + "\"";
    }
    seen += std::string(seen.empty() ? "" : " ; ") + what + " \"" + t.toStdString() + "\"";
  };
  o.p->loadDefaultPreset();
  expect("preset", true);
  auto* tool = o3Tool(o, 0);
  juce::Point<float> a, b;
  if (tool != nullptr && o3Node(tool->neural().scene(), kNodeOP3, a) && o3Node(tool->neural().scene(), kNodeOP1, b) &&
      !o3Has(o.p->currentRoutes(), kNodeOP3, kNodeOP1)) {
    o3DragOn(tool->neural(), a, b);  // relier OP3 -> OP1 en tirant (ENGINEERING > FM NETWORK)
    o.refreshNow();
    if (!o3Has(o.p->currentRoutes(), kNodeOP3, kNodeOP1)) {
      ++bad;
      if (first.empty()) first = "liaison OP3 -> OP1 non creee";
    }
    expect("relier", false);
    o.p->undo();
    expect("Annuler", false);
    o.p->redo();
    expect("Retablir", false);
  } else {
    ++bad;
    if (first.empty()) first = "outil ou noeuds absents, ou liaison deja presente";
  }
  juce::MemoryBlock mb;  // projet : état relu par l'hôte
  o.p->getStateInformation(mb);
  o.p->setStateInformation(mb.getData(), static_cast<int>(mb.getSize()));
  expect("projet", true);
  const bool ok = tensorMatrixChecks().message && bad == 0 && steps == 5;
  TK_CHECK(ok);
  tk::result("MO3-MSG-01", ok,
             "barre d'etat apres chaque pas (attendu : State loaded au chargement d'un preset ou d'un projet, jamais apres relier, Annuler, Retablir) : %s ; "
             "fautes %d%s%s",
             seen.c_str(), bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// T2-UI-01 : les compléments des douze critères ci-dessus ont leur propre verdict.
// Aucun résultat de la série historique ne sert à valider ces cas.
namespace {
constexpr ModSource tensorKeys[]{ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD};
constexpr const char* tensorNames[]{"TENSOR A", "TENSOR B", "TENSOR C", "TENSOR D"};
constexpr ParamId tensorDests[]{ParamId::WtX, ParamId::WtY, ParamId::WtZ, ParamId::CrossMaster};

void settleMatrix(RigO& rig) {
  for (int i = 0; i < 4; ++i) rig.refreshNow();
}

MatrixPage* openMatrix(RigO& rig) {
  rig.m->showSubTab(1, sbd::testsupport::soundTab(*rig.m, "MATRIX"));
  rig.m->refreshLayout();
  settleMatrix(rig);
  return matrixPageOf(*rig.m);
}

bool matrixButton(MatrixPage& page, const juce::String& text) {
  for (auto* child : page.getChildren())
    if (auto* b = dynamic_cast<juce::TextButton*>(child); b && b->getButtonText() == text && b->onClick) {
      b->onClick();
      return true;
    }
  return false;
}

// Source, Via et « + Add link » : même ordre que le moteur, une seule entrée
// par source. Les choix des parts Via et « None » ont d'autres identifiants.
bool exactSources(const juce::PopupMenu& menu, int base, bool knob = false) {
  std::vector<MenuItemO> items;
  flattenMenu(menu, "", items);
  int count = 0, headings = 0;
  std::set<juce::String> labels;
  std::set<int> ids;
  for (const auto& item : items) {
    if (knob && item.path != "/Modulate by") continue;
    if (item.header && item.text == "TENSOR") {
      if (count != legacySources) return false;
      ++headings;
    }
    if (!item.id) continue;
    if (!ids.insert(item.id).second) return false;
    if (base == 400 && (item.id == 400 || (item.id >= 481 && item.id <= 484))) continue;
    ++count;
    if (count >= kNumModSources || item.id != base + count || !labels.insert(item.text).second) return false;
    const auto source = static_cast<ModSource>(count);
    if (item.text != modSourceLabel(source) || item.text.contains(modSourceName(source))) return false;
    if (count > legacySources && item.text != tensorNames[count - legacySources - 1]) return false;
  }
  return count == 37 && (knob || headings == 1);
}

bool checkTensorTable(MatrixPage& page) {
  if (page.rowCount() != 4 || !exactSources(page.cellMenu(4, 1), 100)) return false;
  auto setting=[&](int index){
    auto* c=page.findChildWithID("mx."+juce::String(index));
    return c&&c->isVisible()?c->getDescription():juce::String();
  };
  if(matrixButton(page,"CARTES")||matrixButton(page,"TABLE")||matrixButton(page,"EDITER")||matrixButton(page,"+ Add link"))return false;
  for(int i=0;i<4;i++){
    if(!exactSources(page.cellMenu(i,1),100)||!exactSources(page.cellMenu(i,6),400))return false;
    page.selectLink(page.rowId(i));
    if(page.cell(i,1)!=tensorNames[i]||page.cell(i,6)!=juce::String(tensorNames[3-i])+juce::String::fromUTF8(" · 100 %")||
       setting(0)!=tensorNames[i]||setting(7)!=tensorNames[3-i]||setting(8)!="+100 %")return false;
  }
  juce::TextEditor* filter=nullptr;
  for(auto* c:page.getChildren())if(auto* e=dynamic_cast<juce::TextEditor*>(c))filter=e;
  if(!filter)return false;
  auto menu=page.cellMenu(page.rowCount(),1);
  int found=0;
  for(juce::PopupMenu::MenuItemIterator it(menu,true);it.next();){
    auto& x=it.getItem();if(!x.itemID)continue;
    if(!x.isEnabled||x.itemID!=100+(++found)||x.text!=modSourceLabel(ModSource(found)))return false;
  }
  if(found!=37)return false;
  for (int i = 0; i < 4; ++i) {
    filter->setText(tensorNames[i], false);
    filter->onTextChange();
    if (page.rowCount() != 1 || page.cell(0, 1) != tensorNames[i] || page.network().scene().visibleLinks != 1) return false;
    page.selectLink(page.rowId(0));
    if(setting(0)!=tensorNames[i]||setting(1)!=paramSpec(tensorDests[i]).name||setting(7)!=tensorNames[3-i])return false;
  }
  filter->setText("", false);
  filter->onTextChange();
  return !matrixButton(page,"REPLIER") && page.rowCount()==4;
}

bool checkTensorSync(MatrixPage& page) {
  if (page.rowCount() != 4) return false;
  auto& network = page.network();
  const auto bounds = network.getBounds();
  const auto zoom = network.zoom();
  const auto check = [&](bool compact) {
    network.setSize(1100, compact ? 500 : 860);
    network.setZoom(1.f);
    page.hostClearSelection();
    if (network.scene().compact != compact) return false;
    for (int i = 0; i < 4; ++i) {
      const auto id = page.rowId(i);
      const int key = compact ? 1007 : int(tensorKeys[i]);
      page.hostFocusNode(key);
      const auto& scene = network.scene();
      if (scene.focusNode < 0 || scene.nodes[size_t(scene.focusNode)].key != key) return false;
      if (!compact)
        for (int j = 0; j < 4; ++j)
          if (page.rowMarked(j) != (j == i)) return false;
      page.selectLink(id);
      if (!id || network.scene().focusLink != id) return false;
      page.hostClearSelection();
      const auto& links = network.scene().links;
      int index = -1;
      for (size_t j = 0; j < links.size(); ++j)
        if (links[j].id == id && links[j].bundle == 1 &&
            network.scene().nodes[size_t(links[j].from)].key == key) index = int(j);
      if (index < 0) return false;
      page.hostSelectLink(index, false);
      if (page.selectedLink() != id || !page.rowVisible(i)) return false;
    }
    return true;
  };
  const bool detailed = check(false), compact = check(true);
  network.setBounds(bounds);
  network.setZoom(zoom);
  page.hostClearSelection();
  return detailed && compact;
}

bool checkTensorNetwork(const ModMatrixState& mod) {
  using namespace sbd::r2::net;
  if (kSourceFamilies != 8 || juce::String(sourceFamilyName(7)) != "TENSOR" || mod.routes.size() != 4) return false;
  MatrixData data;
  data.state = mod;
  data.status = modRouteStatus(mod);
  data.sources.emplace();
  for (int i = 0; i < 4; ++i) (*data.sources)[size_t(tensorKeys[i])] = -0.25f * float(i + 1);
  MatrixLayout layout;
  ViewState view;
  view.plainWords = true;
  for (bool compact : {false, true}) {
    const auto sc = matrixScene({0, 0, 1100, compact ? 500.f : 860.f}, data, layout, view);
    if (sc.compact != compact || sc.links.size() != 4) return false;
    int found = 0;
    for (const auto& n : sc.nodes) {
      if (n.group != 7 || (n.shape != Node::Shape::Family && n.shape != Node::Shape::Source)) continue;
      const int i = compact ? 3 : found;
      if (i > 3 || n.key != (compact ? 1007 : int(tensorKeys[i])) ||
          n.label != (compact ? "TENSOR" : tensorNames[i]) || !sc.area.contains(n.box) ||
          juce::GlyphArrangement::getStringWidthInt(uiFont(12.f), n.label) > n.box.getWidth() - 22.f ||
          !n.activity || std::abs(*n.activity - 0.25f * float(i + 1)) > 1e-6f) return false;
      ++found;
    }
    if (found != (compact ? 1 : 4)) return false;
    for (const auto& link : sc.links) {
      const auto i = std::find_if(mod.routes.begin(), mod.routes.end(), [&](const ModRoute& r) { return r.id == link.id; });
      if (i == mod.routes.end() || sc.nodes[size_t(link.from)].key != (compact ? 1007 : int(i->source))) return false;
      const auto want = juce::String(modSourceLabel(i->source)) + juce::String::fromUTF8(" → ") + paramSpec(i->dest).name +
                        juce::String::fromUTF8(" · +25 % · Linear");
      const auto box = linkChipRect(sc, link);
      if (link.text != want || box.isEmpty() || !sc.area.contains(box)) return false;
      for (const auto& n : sc.nodes) if (box.intersects(n.box)) return false;
      for (const auto& h : sc.headers) if (box.intersects(h.box)) return false;
    }
  }
  return true;
}

bool checkTensorLayout(RigO& rig, MatrixPage& page) {
  int cases = 0;
  for (auto size : {juce::Point<int>{1920,1200}, {1440,900}, {1180,760}, {960,640}})
    for (int zoom : {75, 100, 150}) {
      rig.host.setSize(size.x, size.y);
      rig.m->setSize(size.x, size.y);
      rig.m->setZoomPercent(zoom);
      rig.m->refreshLayout();
      settleMatrix(rig);
      if (page.rowCount() != 4 || !page.isShowing() || !page.cell(0,6).startsWith("TENSOR D")) return false;
      for (int row = 0; row < 4; ++row)
        if (!page.cellFits(row, 1) || !page.cellFits(row, 6)) return false;
      const auto& scene = page.network().scene();
      int nodes = 0;
      for (const auto& node : scene.nodes)
        if (node.group == 7 && (node.shape == sbd::r2::net::Node::Shape::Source || node.shape == sbd::r2::net::Node::Shape::Family)) {
          if (!scene.area.contains(node.box) || juce::GlyphArrangement::getStringWidthInt(uiFont(12.f), node.label) > node.box.getWidth() - 22.f)
            return false;
          ++nodes;
        }
      if (nodes != (scene.compact ? 1 : 4)) return false;
      ++cases;
    }
  return cases == 12;
}

// Les essais historiques conservent 1 et 64 liaisons et les blocs en cours.
// Ici, aucune évolution des mesures : isoler les invalidations dues au masque.
bool checkTensorRest(RigO& rig, MatrixPage& page) {
  auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(rig.host.getPeer());
  if (!peer || page.rowCount() != 4) return false;
  // Publier la matrice, puis suspendre les blocs : même masque et mêmes valeurs
  // durant les 60 rafraîchissements de l'éditeur, sans mouvement des LFO.
  rig.blocks(4);
  for (int i = 0; i < TelemetryWatch::kStalePolls + 4; ++i) rig.refreshNow();
  if (rig.m->context().watch.state() != TelAvail::Stale) return false;
  const unsigned mask = rig.p->telemetry().tensorBipolarMask.load();
  if (rig.m->context().tensorMask != mask) return false;
  const auto area = rig.host.getLocalArea(&page, page.getLocalBounds());
  if (area.isEmpty()) return false;
  for (float scale : {1.f, 2.f}) {
    const auto image = page.createComponentSnapshot(page.getLocalBounds(), true, scale);
    if (!image.isValid()) return false;
    peer->calls.clear();
    peer->recordCalls = true;
    for (int i = 0; i < 60; ++i) {
      rig.refreshNow();
      page.refresh();
    }
    peer->recordCalls = false;
    const auto invalid = std::count_if(peer->calls.begin(), peer->calls.end(), [&](auto call) { return area.intersects(call); });
    tk::info("T2-UI-01 MX-COST-01 : x%.0f, %d invalidations sur 60 au repos", double(scale), int(invalid));
    if (invalid != 0 || rig.m->context().tensorMask != mask) return false;
  }
  return true;
}

bool tensorEdit(RigO& rig, MatrixPage& page) {
  // Deux choix successifs sans lancer la fenêtre asynchrone de la souris.
  page.setVisible(false);
  for (int i = 0; i < 4; ++i) {
    const auto before = rig.p->currentMod();
    const int row = page.rowCount();
    page.cellMenuChosen(row, 1, 100 + int(tensorKeys[i]));
    page.cellMenuChosen(row, 3, 1000 + idx(ParamId::WtLevel));
    const auto added = rig.p->currentMod();
    if (added.routes.size() != before.routes.size() + 1 || added.routes.back().source != tensorKeys[i] ||
        added.routes.back().dest != ParamId::WtLevel || added.routes.back().depth != 0.25f) return false;
    if (!rig.p->undo() || !(rig.p->currentMod() == before) || !rig.p->redo() || !(rig.p->currentMod() == added)) return false;
    settleMatrix(rig);
    page.refresh();
    const auto change = [&](int column, int choice, ModSource source, ModSource via) {
      const auto prior = rig.p->currentMod();
      page.cellMenuChosen(row, column, choice);
      const auto now = rig.p->currentMod();
      if (now == prior || now.routes.size() != prior.routes.size() || now.routes.back().id != prior.routes.back().id ||
          now.routes.back().source != source || now.routes.back().via != via) return false;
      if (!rig.p->undo() || !(rig.p->currentMod() == prior) || !rig.p->redo() || !(rig.p->currentMod() == now)) return false;
      settleMatrix(rig);
      page.refresh();
      return true;
    };
    const auto next = tensorKeys[(i + 1) % 4];
    if (!change(6, 400 + int(tensorKeys[i]), tensorKeys[i], tensorKeys[i]) ||
        !change(6, 400 + int(next), tensorKeys[i], next) ||
        !change(6, 400, tensorKeys[i], ModSource::None) ||
        !change(1, 100 + int(next), next, ModSource::None) ||
        !change(1, 100 + int(ModSource::Velocity), ModSource::Velocity, ModSource::None) ||
        !change(1, 100 + int(tensorKeys[i]), tensorKeys[i], ModSource::None)) return false;
    const auto prior = rig.p->currentMod();
    page.cellMenuChosen(row, 7, 612);
    if (rig.p->currentMod().routes != before.routes || !rig.p->undo() || !(rig.p->currentMod() == prior) ||
        !rig.p->redo()) return false;
    settleMatrix(rig);
    page.refresh();
  }
  page.setVisible(true);
  return true;
}

void tensorDuplicates(RigO& rig, MatrixPage& page, TensorMatrixChecks& out) {
  auto* knob = rig.sheet(ParamId::WtX, Density::S);
  rig.refresh(knob);
  out.menu = exactSources(knob->buildMenu(), 100, true);
  if (page.rowCount() != 4) return;
  const auto original = page.rowId(0);
  ModRoute second;
  second.source = ModSource::TensorA;
  second.dest = ParamId::WtY;
  second.depth = 0.25f;
  if (!rig.p->modAdd(second).ok) return;
  ModRoute extra;
  extra.source = ModSource::Lfo1;
  extra.dest = ParamId::WtLevel;
  if (!rig.p->modAdd(extra).ok || !rig.p->undo()) return;
  rig.refresh(knob);
  page.refresh();
  const auto prior = rig.p->currentMod();
  if (page.rowCount() != 5) return;
  const auto unchanged = [&] { return rig.p->canRedo() && rig.p->currentMod() == prior && page.rowId(0) == original; };
  knob->menuChosen(100 + int(ModSource::TensorA));
  out.duplicate = unchanged();
  page.setVisible(false);
  page.cellMenuChosen(5, 1, 100 + int(ModSource::TensorA));
  page.cellMenuChosen(5, 3, 1000 + idx(ParamId::WtX));
  page.setVisible(true);
  out.duplicate &= unchanged() && page.selectedLink() == original;
  page.selectLink(page.rowId(1));
  page.cellMenuChosen(1, 1, 100 + int(ModSource::TensorA));  // A -> Y existe déjà en dernière ligne
  out.duplicateEdit = unchanged() && page.selectedLink() == page.rowId(4);
  page.cellMenuChosen(4, 3, 1000 + idx(ParamId::WtX));      // A -> X existe en première ligne
  out.duplicateEdit &= unchanged() && page.selectedLink() == original;
}

bool tensorMessages(RigO& rig) {
  auto preset = rig.p->snapshotState();
  const auto bytes = encodeState(preset, "T2-UI-01", StateScope::Preset);
  std::string err;
  if (!decodeState(bytes, preset, err) || preset.sourceVersion != 8 || !rig.p->applyPresetState(preset, "TENSOR")) return false;
  const auto loaded = [&] {
    settleMatrix(rig);
    return rig.p->lastMessage() == "Etat charge" && rig.m->statusLabel().getText().contains("State loaded");
  };
  if (!loaded()) return false;
  juce::MemoryBlock project;
  rig.p->getStateInformation(project);
  if (std::string(static_cast<const char*>(project.getData()), project.getSize()).rfind("SUBDESTRUCKT_STATE 8\n", 0) != 0) return false;
  rig.p->setStateInformation(project.getData(), int(project.getSize()));
  if (!loaded()) return false;
  auto route = preset.mod.routes.front();
  route.depth = -0.5f;
  if (!rig.p->modUpdate(route).ok) return false;
  settleMatrix(rig);
  const auto message = rig.m->statusLabel().getText();
  return !message.contains("State loaded") && !message.containsIgnoreCase("migrat");
}

// Un lot constant injecté à l'entrée de la MATRIX permet de comparer anneau,
// état coché et valeur effective sans dépendre de la position de lecture.
template <unsigned Mask>
void tensorMinimum(TensorBridge& bridge) noexcept {
  tensor::Output out;
  out.curves[0] = Mask ? -1.0 : 0.0;
  TensorTestAccess::supply(bridge, out, Mask);
}

bool tensorPolarity() {
  RigO a, b;
  if (!a.open() || !b.open()) return false;
  const auto dest = ParamId::WtX;
  for (auto* rig : {&a, &b}) {
    rig->set(ParamId::TensorEnabled, 1.0f);
    rig->set(dest, 0.35f);
    ModRoute route;
    route.dest = dest;
    route.source = ModSource::TensorA;
    route.depth = 0.25f;
    if (!rig->p->modAdd(route).ok) return false;
  }
  auto* ka = a.sheet(dest, Density::S);
  auto* kb = b.sheet(dest, Density::S);
  const auto check = [&](RigO& rig, ContinuousControl& knob, bool bipolar, bool invert) {
    auto& e = TensorTestAccess::engine(*rig.p);
    TensorTestAccess::replay(e, bipolar ? tensorMinimum<1> : tensorMinimum<0>);
    rig.blocks(40);
    rig.refresh(&knob);
    const auto& ctx = rig.m->context();
    if (ctx.tensorMask != unsigned(bipolar) || ctx.mod.routes.size() != 1) return false;
    const auto& r = ctx.mod.routes.front();
    if (r.invert != invert || modSpan(r, ctx.tensorMask) != (bipolar ? ModSpan::Bipolar : ModSpan::Unipolar)) return false;
    std::vector<MenuItemP> items;
    flattenTicked(knob.buildMenu(), "", items);
    int modes = 0;
    for (const auto& entry : items) {
      if (entry.text != "Unipolar" && entry.text != "Bipolar") continue;
      if (entry.ticked != (bipolar == (entry.text == "Bipolar"))) return false;
      ++modes;
    }
    const float base = rig.value(dest);
    const float lo = modReach(dest, base, bipolar ? -0.25f : 0.f);
    const float hi = modReach(dest, base, 0.25f);
    const auto& tel = e.telemetry();
    const auto value = tel.effective[size_t(idx(dest))].load();
    if (modes != 2 || !tel.modulated[size_t(idx(dest))].load() ||
        !(std::abs(value - (invert ? hi : lo)) <= 1e-6f)) {
      tk::info("T2-UI-01 MO-POL-01 : BI=%d inversion=%d modes=%d, valeur %.9f attendue %.9f",
               bipolar, invert, modes, double(value), double(invert ? hi : lo));
      return false;
    }
    const auto geo = sbd::r2::nexusRingGeo(knob.knobBox(), sbd::r2::NexusSize::S, 0);
    const auto image = knob.createComponentSnapshot(knob.getLocalBounds(), true, 1.f);
    const auto colour = day::active(knob) ? day::modulation : tok::modRing;
    double left = 0, right = 0;
    if (!scanSweep(image, geo.centre, geo.radius, colour, -1, left) ||
        !scanSweep(image, geo.centre, geo.radius, colour, 1, right)) return false;
    if (invert) left += geo.dot / geo.radius;
    else right -= geo.dot / geo.radius;
    const float start = sbd::r2::nexusAngle(rig.param(dest)->convertTo0to1(lo));
    const float end = sbd::r2::nexusAngle(rig.param(dest)->convertTo0to1(hi));
    const auto error = geo.radius * std::max(std::abs(left - start), std::abs(right - end));
    if (!(error <= 1.0)) tk::info("T2-UI-01 MO-POL-01 : BI=%d inversion=%d anneau %.3f px", bipolar, invert, error);
    return error <= 1.0;
  };
  const bool reactive = DisplayPrefs::reactive();
  DisplayPrefs::setReactive(false);
  bool ok = true;
  for (bool inverse : {false, true}) {
    if (inverse)
      for (auto* rig : {&a, &b}) {
        auto route = rig->p->currentMod().routes.front();
        route.invert = true;
        ok &= rig->p->modUpdate(route).ok;
      }
    for (bool firstBipolar : {false, true}) {
      ok &= check(a, *ka, firstBipolar, inverse);
      ok &= check(b, *kb, !firstBipolar, inverse);
      ok &= a.m->context().tensorMask != b.m->context().tensorMask;
    }
  }
  DisplayPrefs::setReactive(reactive);
  return ok;
}

TensorMatrixChecks probeTensorMatrix() {
  TensorMatrixChecks out;
  out.polarity = tensorPolarity();
  RigO rig;
  if (!rig.open()) return out;
  rig.set(ParamId::TensorEnabled, 1.0f);
  for (int i = 0; i < 4; ++i) {
    ModRoute route;
    route.source = tensorKeys[i];
    route.via = tensorKeys[3 - i];
    route.dest = tensorDests[i];
    route.depth = 0.25f;
    if (!rig.p->modAdd(route).ok) return out;
  }
  auto* page = openMatrix(rig);
  if (!page || page->rowCount() != 4) return out;
  out.network = checkTensorNetwork(rig.p->currentMod());
  out.table = checkTensorTable(*page);
  out.sync = checkTensorSync(*page);
  out.cost = checkTensorRest(rig, *page);
  out.layout = checkTensorLayout(rig, *page);
  rig.host.setSize(1440, 900);
  rig.m->setSize(1440, 900);
  rig.m->setZoomPercent(100);
  rig.m->refreshLayout();
  settleMatrix(rig);
  out.edit = tensorEdit(rig, *page);
  tensorDuplicates(rig, *page, out);
  out.message = tensorMessages(rig);
  return out;
}

const TensorMatrixChecks& tensorMatrixChecks() {
  static const auto result = probeTensorMatrix();
  return result;
}
}  // namespace

bool testTensorMatrix() {
  const auto& m = tensorMatrixChecks();
  const bool nav = tensorNavigation();
  tk::info("T2-UI-01 MX-TAB-01=%d MX-EDIT-01=%d MX-SYNC-01=%d MX-NAV-01=%d MX-LAY-01=%d MX-COST-01=%d MX-NET-01=%d",
           m.table, m.edit, m.sync, nav, m.layout, m.cost, m.network);
  tk::info("T2-UI-01 MO-MENU-01=%d MO-POL-01=%d MO-DUP-01=%d MO-DUP-02=%d MO3-MSG-01=%d",
           m.menu, m.polarity, m.duplicate, m.duplicateEdit, m.message);
  return m.table && m.edit && m.sync && nav && m.layout && m.cost && m.network &&
         m.menu && m.polarity && m.duplicate && m.duplicateEdit && m.message;
}

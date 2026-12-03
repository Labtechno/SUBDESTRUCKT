// SUBDESTRUCKT — ARCH-UI-04-R2-O : modulation à la Serum (étape 4). Maquette des anneaux de profondeur et du
// glisser-déposer pour les choix d'O-1 (cahier des charges : docs/ARCH-UI-04-R2/O-MODULATION/) : captures seules
// (SBD_R2O_CAPTURES=<dossier>), aucun critère. Les boutons sont de vrais NEXUS Micro du produit ; les anneaux, la poignée
// et la surbrillance de dépôt sont dessinés par-dessus (proposition, pas encore dans le produit).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <memory>
#include <vector>

#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
#include "ui/MainEditor.h"
#include "ui/MicroChoice.h"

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
}

// SUBDESTRUCKT — ARCH-UI-04-R2-B2-03 (3) : tests d'intégration des NEURAL CELL R1 de production (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure (B2-ACCEPTANCE-CRITERIA.md, addendum B2-03.3) :
//  NC-G      dans les 12 configurations d'UI04-CLIP et tous les contextes : chaque NeuralCell et chaque ActionCell visible
//            (hors PANIC, B2-03.6) est rendue par le peintre R1 si son libellé tient sur la ligne du gabarit, sinon garde le
//            rendu 0.4.1 avec une raison publiée ; aucun libellé tronqué (textFits) ; rapport des comptes et des raisons.
//  NC-STATES les états de production restent distincts à l'écran et portés par le texte (jamais la couleur seule) :
//            OFF, ON, ARMÉ, ACTIF, REFUS, indisponible ; survol, pression, focus ; action, bascule, armement.
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <map>
#include <set>

#include "TestKit.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"

using namespace sbd;

namespace {

struct NcFixture {
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  ui::MainEditor* m = nullptr;
  NcFixture() {
    p.prepareToPlay(48000.0, 256);
    ed.reset(p.createEditorIfNeeded());
    m = dynamic_cast<ui::MainEditor*>(ed.get());
  }
  ~NcFixture() {
    if (ed) p.editorBeingDeleted(ed.get());
  }
};

void collectAll(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAll(*ch, out);
  }
}

template <class B>  // paintButton est public dans NeuralCell et ActionCell (protégé dans juce::Button)
juce::Image render(B& b, bool over, bool down) {
  juce::Image img(juce::Image::ARGB, b.getWidth() * 2, b.getHeight() * 2, true, juce::SoftwareImageType());
  {
    juce::Graphics g(img);
    g.fillAll(ui::tok::panel);
    g.addTransform(juce::AffineTransform::scale(2.0f));
    b.paintButton(g, over, down);
  }
  return img;
}

int differing(const juce::Image& a, const juce::Image& b) {
  int n = 0;
  for (int y = 0; y < a.getHeight(); ++y)
    for (int x = 0; x < a.getWidth(); ++x) n += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
  return n;
}

}  // namespace

namespace {
double luminanceOf(juce::Colour c) {
  auto lin = [](float v) { return v <= 0.03928f ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
  return 0.2126 * lin(c.getFloatRed()) + 0.7152 * lin(c.getFloatGreen()) + 0.0722 * lin(c.getFloatBlue());
}
double contrastOf(juce::Colour a, juce::Colour b) {
  const double la = luminanceOf(a), lb = luminanceOf(b);
  return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}
}  // namespace

// PANIC-CON (B2-03.6, LAB-A07.1) : contraste du libellé carbone mesuré sur la SURFACE RENDUE de la touche de production
// (peintre R1 avec la vue de production, touche dessinée sans libellé), dans la zone du libellé, pixel par pixel ; états
// normal, survol, pression, focus ; échelles 0,75, 1, 1,5 et 2 ; aux bornes réelles du bouton PANIC de l'éditeur ; seuil 4,5:1.
void testPanicContrast() {
  SubdestrucktProcessor proc;
  std::unique_ptr<juce::AudioProcessorEditor> ed(proc.createEditorIfNeeded());
  auto* m = dynamic_cast<ui::MainEditor*>(ed.get());
  m->setSize(1440, 900);
  auto* panic = dynamic_cast<ui::ActionCell*>(&m->panicButton());
  const bool isR1 = panic != nullptr && panic->danger() && panic->r1();
  const auto b = panic != nullptr ? panic->getLocalBounds() : juce::Rectangle<int>(0, 0, 90, 30);
  double worst = 1.0e9;
  int pixels = 0, configs = 0;
  for (int st = 0; st < 4; ++st)
    for (float sc : {0.75f, 1.0f, 1.5f, 2.0f}) {
      ++configs;
      sbd::r2::CellView v;
      v.kind = sbd::r2::CellKind::Safety;
      v.domain = sbd::r2::Domain::Alert;
      v.label = {};  // touche sans libellé : on mesure le fond réellement rendu sous le libellé
      v.hover = st == 1;
      v.pressed = st == 2;
      v.focus = st == 3;
      juce::Image img(juce::Image::ARGB, juce::roundToInt(static_cast<float>(b.getWidth()) * sc), juce::roundToInt(static_cast<float>(b.getHeight()) * sc), true,
                      juce::SoftwareImageType());
      {
        juce::Graphics g(img);
        g.fillAll(ui::tok::chassis);
        g.addTransform(juce::AffineTransform::scale(sc));
        sbd::r2::paintCell(g, b, v);
      }
      const auto font = sbd::r2::labelFont(sbd::r2::tok2::fontCritical + 1.0f, true);
      const float w = sbd::r2::draw::textWidth(font, panic != nullptr ? panic->getButtonText() : juce::String("PANIC")) + 2.0f, h = font.getAscent();
      const auto face = b.toFloat().reduced(3.0f, 4.0f).translated(0.0f, v.pressed ? 1.0f : 0.0f);
      const auto box = juce::Rectangle<float>(0.0f, 0.0f, w, h).withCentre(face.getCentre()) * sc;
      for (int y = juce::jmax(0, static_cast<int>(box.getY())); y < juce::jmin(img.getHeight(), static_cast<int>(box.getBottom())); ++y)
        for (int x = juce::jmax(0, static_cast<int>(box.getX())); x < juce::jmin(img.getWidth(), static_cast<int>(box.getRight())); ++x) {
          worst = std::min(worst, contrastOf(img.getPixelAt(x, y), sbd::ui::tok::carbon));
          ++pixels;
        }
    }
  if (ed) proc.editorBeingDeleted(ed.get());
  const bool ok = isR1 && pixels > 0 && worst >= 4.5;
  TK_CHECK(ok);
  tk::result("PANIC-CON", ok, "PANIC R1 de production (%dx%d) : contraste minimal du libelle carbone sur la surface rendue %.2f:1 (seuil 4,5), %d configurations "
             "(normal, survol, pression, focus x 0,75 / 1 / 1,5 / 2), %d pixels mesures ; rendu R1 %d",
             b.getWidth(), b.getHeight(), worst, configs, pixels, isR1);
}

void testNeuralCellIntegration() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-03 (3) : NEURAL CELL R1 de production]\n");
  // ---- NC-G
  {
    auto fx = std::make_unique<NcFixture>();
    auto& m = *fx->m;
    int seenCells = 0, r1Cells = 0, seenActions = 0, r1Actions = 0, noReason = 0, clipped = 0;
    std::map<std::string, int> blocked;
    for (auto sz : {std::pair<int, int>{1440, 900}, {960, 640}, {1920, 1200}})
      for (int z : {75, 100, 125, 150}) {
        m.setSize(sz.first, sz.second);
        m.setZoomPercent(z);
        m.setInspectorOpen(sz.first >= 1200);
        for (int s = 0; s < 3; ++s)
          for (int t = 0; t < m.numTabs(s); ++t)
            for (int k = 0; k < m.numSubContexts(s, t); ++k) {
              m.showSubContext(s, t, k);
              m.refreshLayout();
              std::vector<juce::Component*> all;
              collectAll(m, all);
              for (auto* c : all) {
                if (!m.isVisibleInEditor(c)) continue;
                if (auto* n = dynamic_cast<ui::NeuralCell*>(c)) {
                  ++seenCells;
                  if (n->r1()) ++r1Cells;
                  else {
                    noReason += n->r1BlockReason().isEmpty() ? 1 : 0;
                    ++blocked[n->r1BlockReason().toStdString()];
                  }
                  clipped += n->textFits() ? 0 : 1;
                } else if (auto* a = dynamic_cast<ui::ActionCell*>(c)) {
                  // PANIC exclu par identité (B2-03.6, mesuré par PANIC-CON et COV-R1). L'ancien filtre sur le motif
                  // (« PANIC… ») ne l'excluait plus depuis que PANIC est rendu en R1 (motif vide) : de `2717e32` à
                  // `098c4b9`, NC-G comptait PANIC parmi les actions (4 404 = 4 128 + 276)
                  if (c == &m.panicButton()) continue;
                  ++seenActions;
                  if (a->r1()) ++r1Actions;
                  else {
                    noReason += a->r1BlockReason().isEmpty() ? 1 : 0;
                    ++blocked[a->r1BlockReason().toStdString()];
                  }
                  clipped += a->textFits() ? 0 : 1;
                }
              }
            }
      }
    juce::String detail;
    int shown = 0;
    for (const auto& [why, n] : blocked)
      if (shown++ < 12) detail << juce::String::fromUTF8(why.c_str()) << " x" << n << " ; ";
    const bool ok = seenCells > 0 && seenActions > 0 && r1Cells + r1Actions > 0 && noReason == 0 && clipped == 0;
    TK_CHECK(ok);
    const auto dir = juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {});
    if (dir.isNotEmpty()) {
      juce::StringArray rows{"raison;occurrences"};
      for (const auto& [why, n] : blocked) rows.add(juce::String::fromUTF8(why.c_str()) + ";" + juce::String(n));
      juce::File(dir).getChildFile("nc-g-blocages.csv").replaceWithText(rows.joinIntoString("\n") + "\n", false, false, "\n");
    }
    tk::result("NC-G", ok,
               "NEURAL CELL : %d cellules visibles (12 configurations, tous contextes), R1 %d ; %d actions (hors PANIC), R1 %d ; bloquees sans raison %d, "
               "libelles tronques %d ; %d raisons distinctes : %s",
               seenCells, r1Cells, seenActions, r1Actions, noReason, clipped, static_cast<int>(blocked.size()), detail.toRawUTF8());
  }
  // ---- NC-STATES
  {
    SubdestrucktProcessor proc;
    ui::UiContext ctx{proc, nullptr, RandomOptions{}, {}, {}, {}, {}, ParamId::WtX, {}};
    ctx.learnCc.fill(-1);
    ui::NeuralCell cell(ctx, ParamId::DstWt1D2Freeze);
    cell.setCaption("FREEZE");  // libellés courts du gabarit R1 (les libellés de production longs gardent le rendu 0.4.1 : NC-G)
    cell.setBounds(0, 0, 168, 40);
    ui::NeuralCell arm(ctx, ParamId::DstWt1Arm);
    arm.setCaption("ARM");
    arm.setBounds(0, 0, 168, 40);
    ui::ActionCell act("Cross Reset", ui::tok::cross);
    act.setBounds(0, 0, 168, 40);
    ui::ActionCell tog("Inspector", ui::tok::mod);
    tog.setClickingTogglesState(true);
    tog.setBounds(0, 0, 168, 40);
    int pairs = 0, same = 0;
    std::string firstSame;
    const auto distinct = [&](const juce::Image& a, const juce::Image& b, const std::string& what) {
      ++pairs;
      if (differing(a, b) == 0) {
        ++same;
        if (firstSame.empty()) firstSame = what;
      }
    };
    using CS = ui::CellState;
    std::map<int, juce::Image> st;
    for (CS s : {CS::Off, CS::Active, CS::Refused, CS::Disabled}) {
      cell.setCellState(s);
      st[static_cast<int>(s)] = render(cell, false, false);
    }
    distinct(st[0], st[2], "toggle OFF / ON");
    distinct(st[2], st[3], "toggle ON / REFUS");
    distinct(st[0], st[4], "toggle OFF / indisponible");
    std::map<int, juce::Image> sa;
    for (CS s : {CS::Off, CS::Armed, CS::Active, CS::Refused}) {
      arm.setCellState(s);
      sa[static_cast<int>(s)] = render(arm, false, false);
    }
    distinct(sa[0], sa[1], "armement OFF / ARME");
    distinct(sa[1], sa[2], "armement ARME / ACTIF");
    distinct(sa[2], sa[3], "armement ACTIF / REFUS");
    cell.setCellState(CS::Off);
    const auto n0 = render(cell, false, false), nh = render(cell, true, false), np = render(cell, true, true);
    distinct(n0, nh, "survol");
    distinct(nh, np, "pression");
    const auto a0 = render(act, false, false), ap = render(act, true, true);
    distinct(a0, ap, "action pressee");
    tog.setToggleState(false, juce::dontSendNotification);
    const auto t0 = render(tog, false, false);
    tog.setToggleState(true, juce::dontSendNotification);
    const auto t1 = render(tog, false, false);
    distinct(t0, t1, "bascule OFF / ON");
    act.setEnabled(false);
    distinct(a0, render(act, false, false), "action indisponible");
    const bool allR1 = cell.r1() && arm.r1() && act.r1() && tog.r1();
    const bool ok = allR1 && same == 0;
    TK_CHECK(ok);
    tk::result("NC-STATES", ok, "etats NEURAL CELL distincts au rendu R1 : %d paires comparees, identiques %d%s%s ; quatre cellules en R1 : %d", pairs, same,
               firstSame.empty() ? "" : " : ", firstSame.c_str(), allR1);
  }
  testPanicContrast();
}

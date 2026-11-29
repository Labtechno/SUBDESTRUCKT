// SUBDESTRUCKT — ARCH-UI-04-R2-C : PERFORMANCE Adaptive Instrument (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure : docs/ARCH-UI-04-R2/C-PERFORMANCE/README.md (2026-11-29).
//  PT-01  prototype géométrique des dispositions (ui/PerformanceLayout.h, composition en miroir PT-06). Le canvas logique
//         de chaque configuration est celui de l'éditeur réel (taille de fenêtre, zoom, Inspector, hauteur de barre de
//         production). Mesures publiées : disposition, côté du pad (px logiques et px écran), gabarit des commandes
//         majeures, défilement, afficheurs repliés ; invariants de structure : rangs 4 à 9 présents, aucun chevauchement,
//         aucune cellule sous son gabarit R1, tout dans la vue. Deux jeux de seuils : R2-WORKSPACE-SPEC §2.4 (calculés
//         pour la composition 0.4.1) et proposition PT-01. AUCUN seuil n'est jugé ici : les mesures servent à OD-04.
//         Balayage : plus petit canvas de chaque disposition pour un pad >= 300 px. Aucun rendu de production n'est changé.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/PerformanceLayout.h"
#include "ui/r2/R2Painters.h"
#include "ui/r2/R2Style.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

using R = juce::Rectangle<int>;

struct Named {
  const char* name;
  R r;
  int minW, minH;  // gabarit R1 minimal de la cellule (0 : plaque ou zone libre)
};

std::vector<Named> cells(const PerfLayout& L) {
  const auto k = L.xl ? tok::nexusXL : tok::nexusS;
  const bool compact = !L.hudColumn;
  std::vector<Named> v = {
      {"WT X", L.wtKnobs[0], k.w, k.h},           {"WT Y", L.wtKnobs[1], k.w, k.h},          {"WT Z", L.wtKnobs[2], k.w, k.h},
      {"FM INDEX", L.fmKnobs[0], k.w, k.h},       {"FM FDBK", L.fmKnobs[1], k.w, k.h},       {"Core pad", L.pad, 1, 1},
      {"Z CROSS LVL", L.zChannel, tok::plasmaV.w, 1}, {"CROSS / ligne numerique", L.crossStrip, 3 * 60, perfgeo::kNumericLine},
      {"M1", L.macroKnobs[0], tok::nexusS.w, tok::nexusS.h}, {"M2", L.macroKnobs[1], tok::nexusS.w, tok::nexusS.h},
      {"M3", L.macroKnobs[2], tok::nexusS.w, tok::nexusS.h}, {"M4", L.macroKnobs[3], tok::nexusS.w, tok::nexusS.h},
      {"BALANCE", L.balanceControl, compact ? tok::nexusS.w : tok::plasmaH.w, compact ? tok::nexusS.h : tok::plasmaH.h},
      {"OUT GAIN", L.outGain, compact ? tok::nexusS.w : tok::plasmaV.w, compact ? tok::nexusS.h : tok::plasmaV.h},
      {"PEAK", L.peak, 96, 44}};
  for (int i = 0; i < 4; ++i) v.push_back({"macro name", L.macroNames[static_cast<size_t>(i)], 60, 18});
  return v;
}

std::vector<Named> plates(const PerfLayout& L) {
  return {{"WT", L.wt, 0, 0},           {"FM", L.fm, 0, 0},         {"Core", L.core, 0, 0},     {"Monitor", L.monitor, 0, 0},
          {"States", L.states, 0, 0},   {"Macros", L.macros, 0, 0}, {"Balance", L.balance, 0, 0}, {"Output", L.output, 0, 0}};
}

struct Check {
  int overlaps = 0, under = 0, outside = 0, missing = 0;
  std::string first;
  bool ok() const { return overlaps + under + outside + missing == 0; }
};

Check structure(const PerfLayout& L) {
  Check c;
  const auto note = [&c](const std::string& s) {
    if (c.first.empty()) c.first = s;
  };
  const auto ps = plates(L);
  for (size_t i = 0; i < ps.size(); ++i) {
    if (ps[i].r.isEmpty()) {
      ++c.missing;
      note(std::string("plaque absente ") + ps[i].name);
    }
    if (!L.view.contains(ps[i].r)) {
      ++c.outside;
      note(std::string("hors vue ") + ps[i].name);
    }
    for (size_t j = i + 1; j < ps.size(); ++j)
      if (ps[i].r.intersects(ps[j].r)) {
        ++c.overlaps;
        note(std::string("chevauchement ") + ps[i].name + " / " + ps[j].name);
      }
  }
  const auto cs = cells(L);
  for (size_t i = 0; i < cs.size(); ++i) {
    if (cs[i].r.getWidth() < cs[i].minW || cs[i].r.getHeight() < cs[i].minH) {
      ++c.under;
      note(std::string("sous gabarit ") + cs[i].name + " " + std::to_string(cs[i].r.getWidth()) + "x" + std::to_string(cs[i].r.getHeight()));
    }
    if (!L.view.contains(cs[i].r)) {
      ++c.outside;
      note(std::string("hors vue ") + cs[i].name);
    }
    for (size_t j = i + 1; j < cs.size(); ++j)
      if (cs[i].r.intersects(cs[j].r)) {
        ++c.overlaps;
        note(std::string("chevauchement ") + cs[i].name + " / " + cs[j].name);
      }
  }
  // contenu dans sa plaque
  const auto inside = [&](const R& plate, const R& r, const char* n) {
    if (!r.isEmpty() && !plate.contains(r)) {
      ++c.outside;
      note(std::string("hors plaque ") + n);
    }
  };
  for (const auto& k : L.wtKnobs) inside(L.wt, k, "WT");
  for (const auto& k : L.fmKnobs) inside(L.fm, k, "FM");
  inside(L.wt, L.wtDisplay, "afficheur WT");
  inside(L.fm, L.fmDisplay, "afficheur FM");
  for (const auto& r : {L.pad, L.zChannel, L.crossStrip, L.xLabel, L.yLabel}) inside(L.core, r, "Core");
  if (!L.wtDisplay.isEmpty())
    for (const auto& k : L.wtKnobs)
      if (k.intersects(L.wtDisplay)) {
        ++c.overlaps;
        note("afficheur WT / commande");
      }
  if (!L.fmDisplay.isEmpty())
    for (const auto& k : L.fmKnobs)
      if (k.intersects(L.fmDisplay)) {
        ++c.overlaps;
        note("afficheur FM / commande");
      }
  return c;
}

// plus petit canvas d'une disposition pour un pad >= side, structure valide (largeur minimale à grande hauteur, puis hauteur)
juce::Point<int> minimumFor(PerfDisposition d, int side, bool needDisplays) {
  const auto good = [&](int w, int h) {
    const auto L = perfLayoutFor(d, w, h);
    return L.padSide >= side && structure(L).ok() && (!needDisplays || (!L.wtDisplay.isEmpty() && !L.fmDisplay.isEmpty())) && !L.monitorFolded && !L.statesFolded;
  };
  int w = 600, h = 400;
  while (w < 3000 && !good(w, 2000)) w += 2;
  while (h < 2000 && !good(w, h)) h += 2;
  return {w, h};
}

}  // namespace

void testR2CPerformanceLayout() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : PT-01, prototype geometrique des dispositions de PERFORMANCE]\n");
  SubdestrucktProcessor p;
  p.prepareToPlay(48000.0, 256);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("PT-01", false, "editeur indisponible");
    return;
  }
  const juce::Point<int> sizes[] = {{960, 640}, {1080, 700}, {1280, 812}, {1440, 900}, {1920, 1200}, {2560, 1600}};
  const int zooms[] = {75, 100, 150};
  std::string csv = "fenetre;zoom;inspector;canvas_logique;seuils;disposition;defilement;pad_px_logiques;pad_px_ecran;gabarit;afficheur_wt;afficheur_fm;moniteur;etats;structure\n";
  int configs = 0, structBadMirror = 0, structBadSpec = 0, padUnder300Mirror = 0, padUnder300Spec = 0, scrollMirror = 0, minPadMirror = 100000, minScreenMirror = 100000;
  std::string firstBad, key;
  int pad960 = -1;
  std::string disp960, disp1440, disp1440i;
  int pad1440 = -1, pad1440i = -1;
  for (const auto& sz : sizes)
    for (int z : zooms)
      for (bool insp : {false, true}) {
        m->setSize(sz.x, sz.y);
        m->setZoomPercent(z);
        m->setInspectorOpen(insp);
        m->showSpace(0);
        m->refreshLayout();
        const auto cv = m->logicalCanvas();
        ++configs;
        for (int set = 0; set < 2; ++set) {
          const auto& t = set == 0 ? kPerfThresholdsSpec : kPerfThresholdsMirror;
          const auto L = computePerfLayout(cv.x, cv.y, t);
          const auto c = structure(L);
          const int screen = static_cast<int>(L.padSide * z / 100.0 + 0.5);
          const bool judged = L.disposition != PerfDisposition::Constrained;  // CORE-04 : WIDE, STANDARD, COMPACT
          if (set == 0) {
            structBadSpec += c.ok() ? 0 : 1;
            padUnder300Spec += (judged && L.padSide < 300) ? 1 : 0;
          } else {
            structBadMirror += c.ok() ? 0 : 1;
            if (!c.ok() && firstBad.empty()) firstBad = std::to_string(sz.x) + "x" + std::to_string(sz.y) + "@" + std::to_string(z) + (insp ? "+I " : " ") + c.first;
            padUnder300Mirror += (judged && L.padSide < 300) ? 1 : 0;
            scrollMirror += L.scroll ? 1 : 0;
            minPadMirror = std::min(minPadMirror, L.padSide);
            minScreenMirror = std::min(minScreenMirror, screen);
            if (sz.x == 960 && z == 100 && !insp) pad960 = L.padSide, disp960 = perfDispositionName(L.disposition);
            if (sz.x == 1440 && z == 100 && !insp) pad1440 = L.padSide, disp1440 = perfDispositionName(L.disposition);
            if (sz.x == 1440 && z == 100 && insp) pad1440i = L.padSide, disp1440i = perfDispositionName(L.disposition);
          }
          csv += std::to_string(sz.x) + "x" + std::to_string(sz.y) + ";" + std::to_string(z) + ";" + (insp ? "ancre" : "ferme") + ";" + std::to_string(cv.x) + "x" +
                 std::to_string(cv.y) + ";" + (set == 0 ? "spec 2.4" : "PT-01") + ";" + perfDispositionName(L.disposition) + ";" + (L.scroll ? "oui" : "non") + ";" +
                 std::to_string(L.padSide) + ";" + std::to_string(screen) + ";" + (L.xl ? "NEXUS XL" : "NEXUS S") + ";" + (L.wtDisplay.isEmpty() ? "omis" : "oui") + ";" +
                 (L.fmDisplay.isEmpty() ? "omis" : "oui") + ";" + (L.monitorFolded ? "replie" : "visible") + ";" + (L.statesFolded ? "replie" : "visible") + ";" +
                 (c.ok() ? "valide" : c.first) + "\n";
        }
      }
  m->setZoomPercent(100);
  m->setInspectorOpen(true);
  m->setSize(1440, 900);
  p.editorBeingDeleted(ed.get());
  ed.reset();
  // balayage : plus petit canvas de chaque disposition pour un pad >= 300 px (afficheurs ajoutés visibles en WIDE et STANDARD)
  const auto mw = minimumFor(PerfDisposition::Wide, 300, true), ms = minimumFor(PerfDisposition::Standard, 300, true), mc = minimumFor(PerfDisposition::Compact, 300, false);
  std::string scan = "disposition;canvas_min_largeur;canvas_min_hauteur;condition\n";
  scan += "WIDE;" + std::to_string(mw.x) + ";" + std::to_string(mw.y) + ";pad >= 300, afficheurs WT et FM visibles\n";
  scan += "STANDARD;" + std::to_string(ms.x) + ";" + std::to_string(ms.y) + ";pad >= 300, afficheurs WT et FM visibles\n";
  scan += "COMPACT;" + std::to_string(mc.x) + ";" + std::to_string(mc.y) + ";pad >= 300, moniteur et etats visibles\n";
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    std::ofstream(d.getChildFile("pt01-dispositions.csv").getFullPathName().toStdString(), std::ios::binary) << csv;
    std::ofstream(d.getChildFile("pt01-minimums.csv").getFullPathName().toStdString(), std::ios::binary) << scan;
  }
  const bool thresholdsMatchScan = kPerfThresholdsMirror.wideW == mw.x && kPerfThresholdsMirror.wideH == mw.y && kPerfThresholdsMirror.standardW == ms.x &&
                                   kPerfThresholdsMirror.standardH == ms.y && kPerfThresholdsMirror.compactW == mc.x && kPerfThresholdsMirror.compactH == mc.y;
  const bool ok = configs == 36 && structBadMirror == 0 && thresholdsMatchScan;
  TK_CHECK(ok);
  tk::result("PT-01", ok,
             "%d configurations (6 tailles x 3 zooms x Inspector) ; seuils PT-01 : structure invalide %d%s%s, pad < 300 hors CONSTRAINED %d, defilement %d, pad minimal %d px "
             "logiques / %d px ecran ; 960x640 : %s pad %d ; 1440x900 : %s pad %d, Inspector ancre : %s pad %d ; seuils spec 2.4 appliques a la composition en miroir : "
             "structure invalide %d, pad < 300 %d ; minimums balayes (pad >= 300) : WIDE %dx%d, STANDARD %dx%d, COMPACT %dx%d ; seuils PT-01 = minimums : %d ; aucun seuil juge",
             configs, structBadMirror, firstBad.empty() ? "" : " premier ", firstBad.c_str(), padUnder300Mirror, scrollMirror, minPadMirror, minScreenMirror, disp960.c_str(), pad960,
             disp1440.c_str(), pad1440, disp1440i.c_str(), pad1440i, structBadSpec, padUnder300Spec, mw.x, mw.y, ms.x, ms.y, mc.x, mc.y, thresholdsMatchScan);
}

// ================================================================ C-03a : VALUE FIELD (proposé), composant seul
namespace {

struct GestureCount : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0, open = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override {
    starting ? ++begins : ++ends;
    open += starting ? 1 : -1;
  }
};

int drainUndo(SubdestrucktProcessor& p) {
  int n = 0;
  while (n < 400 && p.undo()) ++n;
  return n;
}

juce::MouseEvent mouseAt(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, 1, dragged);
}

}  // namespace

void testR2CValueField() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-03a, VALUE FIELD (propose), composant seul]\n");
  SubdestrucktProcessor p;
  p.prepareToPlay(48000.0, 256);
  UiContext ctx{p, nullptr, RandomOptions{}, {}, {}, {}, {}, ParamId::WtX, {}};
  const auto base = [&p](ParamId id) { return p.parameters().base(idx(id)); };
  auto* prm = p.parameters().param(idx(ParamId::CrossFwd));
  GestureCount gc;
  prm->addListener(&gc);
  const juce::String lx = nomenclatureText("perf.core.x-axis", nomen::kOut, "X  cross.fwd  WT>FM"), ly = nomenclatureText("perf.core.y-axis", nomen::kOut, "Y  cross.rev  FM>WT");
  const juce::String capZ = nomenclatureCaption(ParamId::CrossMaster, "PLASMA V", "Z  Master");  // libellé validé du canal Z du Core
  const juce::String lz = capZ.startsWith("Z") ? capZ : juce::String::fromUTF8("Z \xc2\xb7 ") + capZ;
  bool dragOk = false, fineOk = false, keysOk = false, entryOk = false, destroyOk = false, othersOk = false, axOk = false;
  {
    auto f = std::make_unique<ValueField>(ctx, ParamId::CrossFwd, lx, sbd::r2::Domain::Cross);
    f->setBounds(0, 0, 176, 24);
    const auto before = p.parameters().values();
    // origine de l'historique : cross.fwd à sa valeur par défaut (1,0). Glisser de 40 px vers le bas : −0,25 (160 px = plage)
    drainUndo(p);
    const float origin = base(ParamId::CrossFwd);
    gc = {};
    const juce::Point<float> d0{100.0f, 12.0f};
    f->mouseDown(mouseAt(*f, d0, d0, false, false));
    f->mouseDrag(mouseAt(*f, {100.0f, 32.0f}, d0, false, true));
    f->mouseDrag(mouseAt(*f, {100.0f, 52.0f}, d0, false, true));
    const float mid = base(ParamId::CrossFwd);
    f->mouseUp(mouseAt(*f, {100.0f, 52.0f}, d0, false, true));
    const int undoOne = drainUndo(p);
    dragOk = gc.begins == 1 && gc.ends == 1 && gc.open == 0 && std::abs(mid - (origin - 0.25f)) < 1e-3f && undoOne == 1;
    // Maj : fin (x 0,1)
    f->mouseDown(mouseAt(*f, d0, d0, true, false));
    f->mouseDrag(mouseAt(*f, {100.0f, 52.0f}, d0, true, true));
    f->mouseUp(mouseAt(*f, {100.0f, 52.0f}, d0, true, true));
    fineOk = std::abs(base(ParamId::CrossFwd) - (origin - 0.025f)) < 1e-3f;
    // clavier
    f->userSet(0.5f);
    f->keyPressed(juce::KeyPress(juce::KeyPress::upKey));
    const float up = base(ParamId::CrossFwd);
    f->keyPressed(juce::KeyPress(juce::KeyPress::downKey, juce::ModifierKeys::shiftModifier, 0));
    const float fine = base(ParamId::CrossFwd);
    f->keyPressed(juce::KeyPress(juce::KeyPress::deleteKey));
    const float def = base(ParamId::CrossFwd);
    keysOk = std::abs(up - 0.51f) < 1e-4f && std::abs(fine - 0.509f) < 1e-4f && std::abs(def - paramSpec(ParamId::CrossFwd).defaultValue) < 1e-6f;
    f->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
    entryOk = f->view().entry && f->getNumChildComponents() == 1;
    // aucun autre paramètre écrit
    const auto after = p.parameters().values();
    int others = 0;
    for (int i = 0; i < kNumParams; ++i)
      if (i != idx(ParamId::CrossFwd) && before.v[static_cast<size_t>(i)] != after.v[static_cast<size_t>(i)]) ++others;
    othersOk = others == 0;
    // accessibilité : rôle, titre, valeur (interface de valeur du composant ; le gestionnaire exige un pair natif, AX-01)
    f->userSet(0.68f);
    axOk = f->getTitle() == juce::String(paramSpec(ParamId::CrossFwd).name) && f->valueText() == displayValue(ParamId::CrossFwd, 0.68f) && f->valueText().isNotEmpty();
    // destruction pendant un glisser
    drainUndo(p);
    f->userSet(0.3f);
    drainUndo(p);
    gc = {};
    f->mouseDown(mouseAt(*f, d0, d0, false, false));
    f->mouseDrag(mouseAt(*f, {100.0f, 44.0f}, d0, false, true));
    f.reset();
    const int openAfter = gc.open, beginsAtDestroy = gc.begins, endsAtDestroy = gc.ends;
    auto f2 = std::make_unique<ValueField>(ctx, ParamId::CrossFwd, lx, sbd::r2::Domain::Cross);
    drainUndo(p);
    f2->userSet(0.9f);
    const int undoNext = drainUndo(p);
    destroyOk = beginsAtDestroy == 1 && endsAtDestroy == 1 && openAfter == 0 && undoNext == 1;
  }
  prm->removeListener(&gc);
  const bool f01 = dragOk && fineOk && keysOk && entryOk && destroyOk && othersOk;
  TK_CHECK(f01);
  tk::result("FIELD-01", f01, "glisser = 1 geste, 1 transaction Undo : %d ; Maj fin x 0,1 : %d ; fleches 1 %%, Maj 0,1 %%, Suppr = defaut : %d ; Entree ouvre la saisie : %d ; "
                              "destruction pendant un glisser, geste referme et Undo suivant = 1 : %d ; aucun autre parametre ecrit : %d",
             dragOk, fineOk, keysOk, entryOk, destroyOk, othersOk);
  TK_CHECK(axOk);
  tk::result("FIELD-AX", axOk, "role slider (createAccessibilityHandler), titre = nom hote, valeur accessible = texte affiche : %d", axOk);

  // ---- FIELD-FIT : libellés d'axe et valeurs extrêmes sans troncature (LINE 176 x 24, STACK 176 x 44)
  int fitBad = 0;
  float minLine = 0.0f;
  {
    const struct {
      ParamId id;
      juce::String label;
    } axes[3] = {{ParamId::CrossFwd, lx}, {ParamId::CrossRev, ly}, {ParamId::CrossMaster, lz}};
    for (const auto& a : axes) {
      minLine = std::max(minLine, sbd::r2::fieldMinWidth(a.label, false));
      for (int h : {24, 44}) {
        ValueField f(ctx, a.id, a.label, sbd::r2::Domain::Cross);
        f.setBounds(0, 0, 176, h);
        fitBad += f.textFits() ? 0 : 1;
      }
    }
  }
  const bool fit = fitBad == 0 && minLine <= 176.0f;
  TK_CHECK(fit);
  tk::result("FIELD-FIT", fit, "3 axes x 2 mises en page (LINE 176 x 24, STACK 176 x 44) : troncatures %d ; largeur minimale LINE du libelle le plus long %.1f px (176 disponibles)",
             fitBad, static_cast<double>(minLine));

  // ---- FIELD-CAP : planche pour la validation du propriétaire
  bool cap = false;
  {
    const float sc = 2.0f;
    juce::Image img(juce::Image::ARGB, static_cast<int>(760 * sc), static_cast<int>(330 * sc), true);
    {
      juce::Graphics g(img);
      g.addTransform(juce::AffineTransform::scale(sc));
      g.fillAll(tok::chassis);
      const auto title = [&g](const juce::String& s, int x, int y) {
        g.setColour(tok::textDim);
        g.setFont(sbd::r2::labelFont(10.0f, true));
        g.drawText(s, x, y, 720, 14, juce::Justification::centredLeft, false);
      };
      const auto plate = [&g](juce::Rectangle<int> r) {
        g.setColour(tok::panel);
        g.fillRoundedRectangle(r.toFloat(), 5.0f);
        g.setColour(tok::cross.withAlpha(0.35f));
        g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 5.0f, 1.0f);
      };
      const juce::String labels[3] = {lx, ly, lz}, values[3] = {displayValue(ParamId::CrossFwd, 0.68f), displayValue(ParamId::CrossRev, 0.42f), displayValue(ParamId::CrossMaster, 0.73f)};
      title("VALUE FIELD (PROPOSED)  -  STACK layout, CROSS strip 44 px (WIDE / STANDARD)", 20, 14);
      plate({20, 32, 544, 52});
      for (int k = 0; k < 3; ++k) {
        sbd::r2::FieldView v;
        v.domain = sbd::r2::Domain::Cross;
        v.label = labels[k];
        v.valueText = values[k];
        v.modulated = k == 0;
        sbd::r2::paintField(g, {28 + k * 176, 36, 176, 44}, v);
      }
      title("LINE layout, numeric line 24 px (COMPACT, 960 x 640)", 20, 102);
      plate({20, 120, 544, 32});
      for (int k = 0; k < 3; ++k) {
        sbd::r2::FieldView v;
        v.domain = sbd::r2::Domain::Cross;
        v.label = labels[k];
        v.valueText = values[k];
        v.focus = k == 1;
        sbd::r2::paintField(g, {28 + k * 176, 124, 176, 24}, v);
      }
      title("States (LINE):  rest / hover / focus / pressed / entry / modulated / disabled", 20, 172);
      const char* names[7] = {"REST", "HOVER", "FOCUS", "PRESSED", "ENTRY", "MODULATED", "DISABLED"};
      for (int k = 0; k < 7; ++k) {
        sbd::r2::FieldView v;
        v.domain = sbd::r2::Domain::Cross;
        v.label = "X";
        v.valueText = "0.68";
        v.hover = k == 1;
        v.focus = k == 2;
        v.pressed = k == 3;
        v.entry = k == 4;
        v.modulated = k == 5;
        v.disabled = k == 6;
        const juce::Rectangle<int> r{20 + k * 104, 192, 92, 24};
        sbd::r2::paintField(g, r, v);
        g.setColour(tok::textMute);
        g.setFont(sbd::r2::labelFont(8.5f, false));
        g.drawText(names[k], r.translated(0, 26), juce::Justification::centredRight, false);
      }
      title("Domains (STACK):  WT / FM / CROSS / neutral", 20, 250);
      const sbd::r2::Domain doms[4] = {sbd::r2::Domain::Wt, sbd::r2::Domain::Fm, sbd::r2::Domain::Cross, sbd::r2::Domain::Neutral};
      for (int k = 0; k < 4; ++k) {
        sbd::r2::FieldView v;
        v.domain = doms[k];
        v.label = k == 0 ? "X" : k == 1 ? "FM INDEX" : k == 2 ? "CROSS LVL" : "OUT GAIN";
        v.valueText = k == 3 ? displayValue(ParamId::OutGain, -6.0f) : juce::String("0.50");
        sbd::r2::paintField(g, {20 + k * 120, 268, 104, 44}, v);
      }
    }
    cap = img.isValid();
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
      const juce::File d(juce::String::fromUTF8(dir));
      d.createDirectory();
      juce::File out = d.getChildFile("value-field-proposed.png");
      out.deleteFile();
      juce::FileOutputStream os(out);
      juce::PNGImageFormat png;
      cap = os.openedOk() && png.writeImageToStream(img, os);
    }
  }
  TK_CHECK(cap);
  tk::result("FIELD-CAP", cap, "planche VALUE FIELD (STACK, LINE, 7 etats, 4 domaines) produite : %d (SBD_B2_OUT/value-field-proposed.png) ; validation du proprietaire en attente", cap);
}

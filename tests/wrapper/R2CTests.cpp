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
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/PerformanceLayout.h"
#include "ui/Views.h"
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

// R2-J (clauses remplacées par les décisions de la recette) : NEXUS S partout (INC-08), BALANCE et OUT GAIN en NEXUS S
// (INC-06, INC-12), plus de lecture PEAK dans OUTPUT (INC-12), plus de plaque des états (INC-09), nom de macro porté par
// la sérigraphie de la commande (INC-07)
std::vector<Named> cells(const PerfLayout& L) {
  const auto k = tok::nexusS;
  return {{"WT X", L.wtKnobs[0], k.w, k.h},     {"WT Y", L.wtKnobs[1], k.w, k.h},   {"WT Z", L.wtKnobs[2], k.w, k.h},
          {"FM INDEX", L.fmKnobs[0], k.w, k.h}, {"FM FDBK", L.fmKnobs[1], k.w, k.h}, {"Core pad", L.pad, 1, 1},
          {"Z CROSS LVL", L.zChannel, tok::plasmaV.w, 1}, {"CROSS / ligne numerique", L.crossStrip, 3 * 60, perfgeo::kNumericLine},
          {"M1", L.macroKnobs[0], k.w, k.h},    {"M2", L.macroKnobs[1], k.w, k.h},  {"M3", L.macroKnobs[2], k.w, k.h},
          {"M4", L.macroKnobs[3], k.w, k.h},    {"BALANCE", L.balanceControl, k.w, k.h}, {"OUT GAIN", L.outGain, k.w, k.h}};
}

std::vector<Named> plates(const PerfLayout& L) {
  return {{"WT", L.wt, 0, 0},         {"FM", L.fm, 0, 0},           {"Core", L.core, 0, 0},     {"Monitor", L.monitor, 0, 0},
          {"Macros", L.macros, 0, 0}, {"Balance", L.balance, 0, 0}, {"Output", L.output, 0, 0}};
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
    return L.padSide >= side && structure(L).ok() && (!needDisplays || (!L.wtDisplay.isEmpty() && !L.fmDisplay.isEmpty())) && !L.monitorFolded;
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
  // R2-J : WIDE et STANDARD ont la même composition (NEXUS S partout) ; le seuil WIDE est gardé par convention (nom de la
  // disposition des grandes fenêtres), il doit seulement ne pas être inférieur au minimum balayé
  const bool thresholdsMatchScan = kPerfThresholdsMirror.wideW >= mw.x && kPerfThresholdsMirror.wideH >= mw.y && mw == ms && kPerfThresholdsMirror.standardW == ms.x &&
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

// ================================================================ C-03 : composition en miroir dans PerformanceView
// Critères enregistrés avant mesure (C-PERFORMANCE/README.md, « Critères de C-03 ») : LAY-GEOM, WS-P01, WS-P02, CORE-04,
// WS-P05, CORE-07, WS-P06, WS-P04, WS-P09, CORE-10. Éditeur réel dans un hôte de test, sur le bureau (focus clavier réel).
namespace {

struct PerfRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  juce::Component* view = nullptr;
  PerfProbe* probe = nullptr;
  PerfParts* parts = nullptr;  // R2-K (K-7) : sonde commune aux deux vues
  PerfRig() {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
    m->showSpace(0);
    view = m->currentView();
    probe = dynamic_cast<PerfProbe*>(view);
    parts = dynamic_cast<PerfParts*>(view);
  }
  ~PerfRig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  // R2-K (K-7) : la barre, l'Inspector et les montures ne dépendent pas de la disposition de PERFORMANCE ; seuls les tests de
  // l'ancienne disposition exigent sa sonde (probeOk)
  bool ok() const { return m != nullptr && view != nullptr; }
  bool probeOk() const { return ok() && probe != nullptr; }
  void ticks(int n = 3) {
    for (int k = 0; k < n; ++k) m->refreshNow();
  }
  void configure(int w, int h, int zoom, bool inspector) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->setZoomPercent(zoom);
    m->setInspectorOpen(inspector);
    m->showSpace(0);
    m->refreshLayout();
    ticks();
  }
  R inView(juce::Component& c) const { return view->getLocalArea(&c, c.getLocalBounds()); }
  juce::Component* part(const char* name) const {  // R2-K (K-7) : sonde commune aux deux vues
    if (parts == nullptr) return nullptr;
    for (const auto& q : parts->namedParts())
      if (std::string(q.name) == name) return q.comp;
    return nullptr;
  }
  float base(ParamId id) const { return p->parameters().base(idx(id)); }
  void setParam(ParamId id, float value) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(value));
  }
  void blocks(int n) {
    juce::AudioBuffer<float> buf(2, 256);
    juce::MidiBuffer midi;
    for (int i = 0; i < n; ++i) {
      buf.clear();
      p->processBlock(buf, midi);
    }
  }
  void addCarrierSelfLoop() {  // auto-boucle sur la porteuse de la route FM principale : FM FDBK présent
    int carrier = -1;
    for (const auto& r : p->currentRoutes())
      if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= kNodeOP1 && r.dst <= kNodeOP4 && r.src != r.dst && carrier < 0) carrier = r.dst;
    if (carrier >= 0) p->applyTopology({RouteTable::Op::add(carrier, carrier)});
  }
  PerfDisposition expected() const {
    const auto cv = m->logicalCanvas();
    return computePerfLayout(cv.x, cv.y).disposition;
  }
};

const char* dispName(PerfDisposition d) { return perfDispositionName(d); }

}  // namespace

void testR2CPerformanceView() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-03, composition en miroir dans PerformanceView]\n");
  static const char* ids[] = {"LAY-GEOM", "WS-P01", "WS-P02", "CORE-04", "WS-P05", "CORE-07", "WS-P06", "WS-P04", "WS-P09", "CORE-10"};
  PerfRig rig;
  if (!rig.probeOk()) {
    // R2-K (K-7) : critères de la disposition de R2-J, retirés quand la nouvelle PERFORMANCE est en service
    // (K-PERFORMANCE-2/K-RETIRED-CRITERIA.csv : raison et remplaçant de chacun)
    if (rig.ok() && rig.parts != nullptr) {
      for (const char* id : ids) tk::info("RETIRE %s (R2-K) : disposition de la PERFORMANCE de R2-J, hors service ; voir K-RETIRED-CRITERIA.csv", id);
      return;
    }
    for (const char* id : ids) tk::result(id, false, "editeur ou vue PERFORMANCE indisponible");
    return;
  }
  auto* m = rig.m;
  auto& prm = rig.p->parameters();
  const juce::Point<int> sizes[] = {{960, 640}, {1080, 700}, {1280, 812}, {1440, 900}, {1920, 1200}, {2560, 1600}};
  const int zooms[] = {75, 100, 150};

  // ---- LAY-GEOM, CORE-04 : 36 configurations de PT-01, bornes réelles des plaques et des commandes
  {
    int configs = 0, dispBad = 0, sizeBad = 0, boundsBad = 0, overlap = 0, underR1 = 0, hidden = 0, textBad = 0, padUnder = 0, judged = 0, minPad = 100000, parts = 0;
    int seen[4] = {0, 0, 0, 0}, fdbk[2] = {0, 0}, titleBad = 0;
    std::string first;
    const auto note = [&first](const std::string& s) {
      if (first.empty()) first = s;
    };
    // deux états du réseau FM : préréglage initial (aucune auto-boucle sur la porteuse : FM FDBK absent, comme en 0.4.1),
    // puis auto-boucle ajoutée (FM FDBK présent)
    for (int pass = 0; pass < 2; ++pass) {
      if (pass == 1) rig.addCarrierSelfLoop();
    for (const auto& sz : sizes)
      for (int z : zooms)
        for (bool insp : {false, true}) {
          rig.configure(sz.x, sz.y, z, insp);
          ++configs;
          fdbk[pass] += rig.part("FM FDBK") != nullptr ? 1 : 0;
          const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y) + "@" + std::to_string(z) + (insp ? "+I" : "");
          const auto cv = m->logicalCanvas();
          const auto E0 = computePerfLayout(cv.x, cv.y);
          ++seen[static_cast<int>(E0.disposition)];
          const auto& A = rig.probe->perfLayout();
          const int vw = rig.view->getWidth(), vh = rig.view->getHeight();
          const bool constrained = E0.disposition == PerfDisposition::Constrained;
          // disposition : celle du canvas logique ; en CONSTRAINED, la vue garde la géométrie COMPACT et défile
          const auto wantDisp = constrained ? PerfDisposition::Compact : E0.disposition;
          if (A.disposition != wantDisp) {
            ++dispBad;
            note(cfg + " disposition " + dispName(A.disposition) + " attendu " + dispName(wantDisp));
          }
          const int sb = m->viewport().getScrollBarThickness();
          const bool sizeOk = constrained ? (vw >= kPerfThresholdsMirror.compactW && vh >= kPerfThresholdsMirror.compactH && (vw > cv.x || vh > cv.y) && vw <= std::max(cv.x, kPerfThresholdsMirror.compactW) &&
                                             vh <= std::max(cv.y, kPerfThresholdsMirror.compactH) && vw >= std::max(cv.x - sb, kPerfThresholdsMirror.compactW) &&
                                             vh >= std::max(cv.y - sb, kPerfThresholdsMirror.compactH))
                                          : (vw == cv.x && vh == cv.y);
          if (!sizeOk) {
            ++sizeBad;
            note(cfg + " taille de vue " + std::to_string(vw) + "x" + std::to_string(vh) + " canvas " + std::to_string(cv.x) + "x" + std::to_string(cv.y));
          }
          const auto E = constrained ? perfLayoutFor(PerfDisposition::Compact, vw, vh) : E0;
          std::map<std::string, R> exact = {{"WT", E.wt},           {"FM", E.fm},           {"Core", E.core},          {"Monitor", E.monitor},
                                            {"Macros", E.macros},   {"Balance", E.balance}, {"Output", E.output},      {"WT X", E.wtKnobs[0]},   {"WT Y", E.wtKnobs[1]},
                                            {"WT Z", E.wtKnobs[2]}, {"FM INDEX", E.fmKnobs[0]}, {"FM FDBK", E.fmKnobs[1]}, {"Z CROSS LVL", E.zChannel}, {"M1", E.macroKnobs[0]},
                                            {"M2", E.macroKnobs[1]}, {"M3", E.macroKnobs[2]}, {"M4", E.macroKnobs[3]},   {"BALANCE", E.balanceControl}, {"OUT GAIN", E.outGain},
                                            {"WT display", E.wtDisplay}, {"FM display", E.fmDisplay}};
          std::map<std::string, R> inside = {{"X field", E.crossStrip}, {"Y field", E.crossStrip}, {"Z field", E.crossStrip},
                                             {"Monitor panel", E.monitor}};
          std::vector<std::pair<std::string, R>> cellsReal;  // commandes et afficheurs (hors plaques) : recouvrements
          int nameIdx = 0;
          std::vector<R> macroNamesReal;
          bool wtDisp = false, fmDisp = false;
          for (const auto& q : rig.probe->perfParts()) {
            ++parts;
            const std::string name(q.name);
            if (q.comp == nullptr || !q.comp->isShowing()) {
              ++hidden;
              note(cfg + " masque : " + name);
              continue;
            }
            const auto r = rig.inView(*q.comp);
            wtDisp = wtDisp || name == "WT display";
            fmDisp = fmDisp || name == "FM display";
            bool good = true;
            // R2-J (INC-07) : le nom de la macro est porté par la sérigraphie de sa commande (libellé posé dans sa cellule)
            const bool macroName = name == "macro name";
            // (au plus le demi-écart de part et d'autre : deux noms voisins ne se recouvrent pas)
            if (macroName) {
              good = !r.isEmpty() && E.macroKnobs[static_cast<size_t>(nameIdx++)].expanded(tok::gap / 2, 0).contains(r);
              for (const auto& prev : macroNamesReal) good = good && !prev.intersects(r);
              macroNamesReal.push_back(r);
            }
            else if (auto it = exact.find(name); it != exact.end()) good = r == it->second;
            else if (auto it2 = inside.find(name); it2 != inside.end()) good = it2->second.contains(r) && !r.isEmpty();
            else good = false;
            if (!good) {
              ++boundsBad;
              note(cfg + " bornes " + name + " " + r.toString().toStdString());
            }
            const bool plate = exact.count(name) > 0 && (name == "WT" || name == "FM" || name == "Core" || name == "Monitor" || name == "Macros" ||
                                                         name == "Balance" || name == "Output");
            if (!plate && !macroName) cellsReal.push_back({name, r});
            // gabarit R1 de la commande
            if (auto* cc = dynamic_cast<ContinuousControl*>(q.comp)) {
              bool r1 = true;
              if (cc->form() == Form::Rotary) {
                const bool major = name.rfind("WT ", 0) == 0 || name.rfind("FM ", 0) == 0;
                const auto k = (major && E.xl) ? tok::nexusXL : tok::nexusS;
                r1 = r.getWidth() >= k.w && r.getHeight() >= k.h && cc->density() == ((major && E.xl) ? Density::XL : Density::S);
              } else {
                r1 = cc->plasmaR1() && name != "BALANCE" && name != "OUT GAIN";  // R2-J (INC-06, INC-12) : NEXUS S partout
              }
              if (!r1) {
                ++underR1;
                note(cfg + " gabarit " + name);
              }
            }
            if (auto* b = dynamic_cast<BoundControl*>(q.comp); b != nullptr && !b->textFits()) {
              ++textBad;
              note(cfg + " libelle tronque " + name);
            }
          }
          if (const int cut = rig.probe->perfTitlesTruncated(); cut > 0) {
            titleBad += cut;
            note(cfg + " titre de plaque tronque");
          }
          if (wtDisp != !E.wtDisplay.isEmpty() || fmDisp != !E.fmDisplay.isEmpty()) {
            ++boundsBad;
            note(cfg + " afficheurs WT / FM");
          }
          // plan XY : mesuré sur le composant
          auto& core = rig.probe->perfCore();
          const auto pad = dynamic_cast<CorePad&>(core).padBox();
          const auto padView = rig.view->getLocalArea(&core, pad.toNearestInt());
          if (padView != E.pad || std::abs(pad.getWidth() - pad.getHeight()) > 0.01f) {
            ++boundsBad;
            note(cfg + " pad " + padView.toString().toStdString());
          }
          cellsReal.push_back({"Core pad", padView});
          for (size_t a = 0; a < cellsReal.size(); ++a) {
            if (!R(0, 0, vw, vh).contains(cellsReal[a].second)) {
              ++overlap;
              note(cfg + " hors vue " + cellsReal[a].first);
            }
            for (size_t b = a + 1; b < cellsReal.size(); ++b)
              if (cellsReal[a].second.intersects(cellsReal[b].second)) {
                ++overlap;
                note(cfg + " chevauchement " + cellsReal[a].first + " / " + cellsReal[b].first);
              }
          }
          if (!constrained) {  // CORE-04 : WIDE, STANDARD, COMPACT
            ++judged;
            const int side = static_cast<int>(pad.getWidth() + 0.5f);
            minPad = std::min(minPad, side);
            padUnder += side < 300 ? 1 : 0;
          }
        }
    }
    // largeur mesurée des trois libellés d'axe et marge de la ligne numérique au plus petit canvas COMPACT (police de la
    // plate-forme : information pour la comparaison Linux / macOS)
    float lw[3] = {0.0f, 0.0f, 0.0f}, margin = 0.0f;
    {
      const auto f = sbd::r2::labelFont(sbd::r2::tok2::fontCritical, true);
      const char* names[3] = {"X field", "Y field", "Z field"};
      float total = 0.0f;
      for (int k = 0; k < 3; ++k)
        if (auto* b = dynamic_cast<BoundControl*>(rig.part(names[k]))) total += lw[k] = juce::GlyphArrangement::getStringWidth(f, b->labelShown());
      const auto Lmin = computePerfLayout(kPerfThresholdsMirror.compactW, kPerfThresholdsMirror.compactH);
      margin = static_cast<float>(Lmin.crossStrip.getWidth()) - total - 3.0f * 71.0f;  // 71 px : fenêtre de valeur (64), écart (6), bord (1)
    }
    const bool allSeen = seen[0] > 0 && seen[1] > 0 && seen[2] > 0 && seen[3] > 0 && fdbk[0] == 0 && fdbk[1] == 36;
    const bool ok = configs == 72 && allSeen && dispBad == 0 && sizeBad == 0 && boundsBad == 0 && overlap == 0 && underR1 == 0 && hidden == 0 && textBad == 0 && titleBad == 0;
    TK_CHECK(ok);
    tk::result("LAY-GEOM", ok,
               "%d mesures = 36 configurations x 2 etats du reseau FM (FM FDBK absent %d / 36 sans auto-boucle, present %d / 36 avec) ; WIDE %d, STANDARD %d, COMPACT %d, "
               "CONSTRAINED %d ; %d plaques et cellules mesurees sur les composants : disposition differente %d, taille de vue "
               "differente %d, bornes differentes de computePerfLayout %d, chevauchements ou hors vue %d, sous le gabarit R1 %d, masquees %d, libelles tronques %d, titres de plaque tronques %d ; libelles d'axe %.1f / %.1f / %.1f px, marge de la ligne numerique au plus petit "
               "canvas COMPACT %.1f px%s%s",
               configs, 36 - fdbk[0], fdbk[1], seen[0], seen[1], seen[2], seen[3], parts, dispBad, sizeBad, boundsBad, overlap, underR1, hidden, textBad, titleBad, lw[0], lw[1], lw[2], margin, first.empty() ? "" : " ; premier : ", first.c_str());
    const bool padOk = judged > 0 && padUnder == 0;
    TK_CHECK(padOk);
    tk::result("CORE-04", padOk, "plan XY mesure sur le composant, %d mesures en WIDE, STANDARD ou COMPACT (36 configurations x 2 etats du reseau FM) : sous 300 px logiques %d, minimum %d px", judged, padUnder, minPad);
  }

  // ---- WS-P01, WS-P02 : aucun défilement à 1440 x 900 et à 960 x 640, 100 %, Inspector fermé
  for (int k = 0; k < 2; ++k) {
    const int w = k == 0 ? 1440 : 960, h = k == 0 ? 900 : 640;
    rig.configure(w, h, 100, false);
    auto& vp = m->viewport();
    const auto cv = m->logicalCanvas();
    const bool noScroll = !vp.canScrollVertically() && !vp.canScrollHorizontally() && rig.view->getWidth() == cv.x && rig.view->getHeight() == cv.y &&
                          !vp.getVerticalScrollBar().isVisible() && !vp.getHorizontalScrollBar().isVisible();
    TK_CHECK(noScroll);
    tk::result(k == 0 ? "WS-P01" : "WS-P02", noScroll, "%d x %d, 100 %%, Inspector ferme : canvas logique %d x %d, vue %d x %d, disposition %s, defilement %d", w, h, cv.x, cv.y,
               rig.view->getWidth(), rig.view->getHeight(), dispName(rig.probe->perfLayout().disposition), noScroll ? 0 : 1);
  }

  // ---- WS-P05, CORE-07 : la disposition ne change pas pendant un geste ; elle est appliquée au relâchement
  {
    GestureCount gx, gy, gk;
    prm.param(idx(ParamId::CrossFwd))->addListener(&gx);
    prm.param(idx(ParamId::CrossRev))->addListener(&gy);
    prm.param(idx(ParamId::WtX))->addListener(&gk);
    // (a) glisser du Core, puis Inspector ancré, fenêtre réduite et zoom
    rig.configure(1440, 900, 100, false);
    auto& core = rig.probe->perfCore();
    const bool startWide = rig.probe->perfLayout().disposition == PerfDisposition::Wide;
    const auto c0 = dynamic_cast<CorePad&>(core).padBox().getCentre();
    core.mouseDown(mouseAt(core, c0, c0, false, false));
    core.mouseDrag(mouseAt(core, c0 + juce::Point<float>(20.0f, -20.0f), c0, false, true));
    int held = 0, steps = 0;
    const auto holds = [&] {
      rig.ticks();
      ++steps;
      held += (rig.probe->perfLayout().disposition == PerfDisposition::Wide && rig.probe->perfLayoutPending() && rig.expected() != PerfDisposition::Wide && gx.begins == 1 &&
               gx.ends == 0 && gy.begins == 1 && gy.ends == 0)
                  ? 1
                  : 0;
    };
    m->setInspectorOpen(true);
    holds();
    rig.host->setSize(960, 640);
    m->setSize(960, 640);
    holds();
    m->setZoomPercent(150);
    holds();
    core.mouseDrag(mouseAt(core, c0 + juce::Point<float>(30.0f, -30.0f), c0, false, true));
    const bool finite = std::isfinite(rig.base(ParamId::CrossFwd)) && std::isfinite(rig.base(ParamId::CrossRev));
    core.mouseUp(mouseAt(core, c0 + juce::Point<float>(30.0f, -30.0f), c0, false, true));
    rig.ticks(1);
    const auto after = rig.probe->perfLayout().disposition;
    const auto want = rig.expected() == PerfDisposition::Constrained ? PerfDisposition::Compact : rig.expected();
    const bool coreOk = startWide && held == steps && finite && after == want && after != PerfDisposition::Wide && !rig.probe->perfLayoutPending() && gx.begins == 1 && gx.ends == 1 &&
                        gy.begins == 1 && gy.ends == 1;
    // (b) glisser d'un NEXUS (WT X), puis Inspector ancré : la commande reste en place jusqu'au relâchement. R2-J (INC-08) :
    // il n'y a plus de gabarit XL, la même commande NEXUS S sert toutes les dispositions ; la clause « remplacée par une
    // commande S au relâchement » devient « même commande, déplacée au relâchement, un seul geste ».
    rig.configure(1440, 900, 100, false);
    auto* knob = dynamic_cast<ContinuousControl*>(rig.part("WT X"));
    bool nexusOk = false;
    int nb = -1, ne = -1;
    if (knob != nullptr && rig.probe->perfLayout().disposition == PerfDisposition::Wide) {
      gk = {};
      const auto before = rig.inView(*knob);
      const juce::Point<float> k0(knob->getWidth() * 0.5f, knob->getHeight() * 0.4f);
      knob->mouseDown(mouseAt(*knob, k0, k0, false, false));
      knob->mouseDrag(mouseAt(*knob, k0 + juce::Point<float>(0.0f, -24.0f), k0, false, true));
      const float mid = rig.base(ParamId::WtX);
      m->setInspectorOpen(true);
      rig.ticks();
      const bool heldK = rig.probe->perfLayout().disposition == PerfDisposition::Wide && rig.probe->perfLayoutPending() && knob->isShowing() && rig.part("WT X") == knob &&
                         knob->inGesture() && gk.begins == 1 && gk.ends == 0 && rig.expected() == PerfDisposition::Standard && rig.inView(*knob).getWidth() == before.getWidth() && rig.inView(*knob).getHeight() == before.getHeight();
      knob->mouseUp(mouseAt(*knob, k0 + juce::Point<float>(0.0f, -24.0f), k0, false, true));
      rig.ticks(1);
      auto* now = dynamic_cast<ContinuousControl*>(rig.part("WT X"));
      nb = gk.begins;
      ne = gk.ends;
      nexusOk = heldK && rig.probe->perfLayout().disposition == PerfDisposition::Standard && !rig.probe->perfLayoutPending() && now == knob && now->isShowing() &&
                !now->inGesture() && now->density() == Density::S && gk.begins == 1 && gk.ends == 1 && std::abs(rig.base(ParamId::WtX) - mid) < 1e-6f &&
                std::abs(now->shownBase() - mid) < 1e-6f;
    }
    prm.param(idx(ParamId::CrossFwd))->removeListener(&gx);
    prm.param(idx(ParamId::CrossRev))->removeListener(&gy);
    prm.param(idx(ParamId::WtX))->removeListener(&gk);
    const bool ok = coreOk && nexusOk;
    TK_CHECK(ok);
    for (const char* id : {"WS-P05", "CORE-07"})
      tk::result(id, ok,
                 "glisser du Core en WIDE puis Inspector ancre, fenetre 960 x 640 et zoom 150 %% : disposition conservee %d / %d etapes, valeurs finies %d, appliquee au relachement "
                 "(%s) %d, gestes hote cross.fwd %d / %d, cross.rev %d / %d ; glisser d'un NEXUS (WT X) puis Inspector ancre : %d (gestes %d / %d)",
                 held, steps, finite ? 1 : 0, dispName(after), coreOk ? 1 : 0, gx.begins, gx.ends, gy.begins, gy.ends, nexusOk ? 1 : 0, nb, ne);
  }

  // ---- WS-P06 : paramètre inspecté et focus clavier conservés au changement de disposition
  {
    int cases = 0, focusBad = 0, selBad = 0, noFocus = 0;
    std::string first;
    for (const char* name : {"WT X", "WT Z", "FM INDEX", "Core", "X field", "Z CROSS LVL", "M1", "BALANCE", "OUT GAIN"}) {
      rig.configure(1440, 900, 100, false);
      const auto current = [&]() -> juce::Component* { return std::string(name) == "Core" ? &rig.probe->perfCore() : rig.part(name); };
      auto* c = current();
      if (c == nullptr) continue;
      ++cases;
      c->grabKeyboardFocus();
      if (!c->hasKeyboardFocus(false)) {
        ++noFocus;
        if (first.empty()) first = std::string(name) + " : focus initial refuse";
        continue;
      }
      const auto sel = m->inspector().current();
      const struct {
        int w, h;
        bool insp;
        PerfDisposition d;
      } steps[] = {{1440, 900, true, PerfDisposition::Standard}, {960, 640, false, PerfDisposition::Compact}, {1440, 900, false, PerfDisposition::Wide}};
      for (const auto& st : steps) {
        rig.host->setSize(st.w, st.h);
        m->setSize(st.w, st.h);
        m->setInspectorOpen(st.insp);
        rig.ticks();
        auto* now = current();
        const bool disp = rig.probe->perfLayout().disposition == st.d;
        if (!disp || now == nullptr || !now->hasKeyboardFocus(false)) {
          ++focusBad;
          if (first.empty()) first = std::string(name) + " : focus perdu en " + dispName(st.d);
        }
        if (m->inspector().current() != sel) {
          ++selBad;
          if (first.empty()) first = std::string(name) + " : selection changee en " + dispName(st.d);
        }
      }
    }
    const bool ok = cases >= 8 && noFocus == 0 && focusBad == 0 && selBad == 0;
    TK_CHECK(ok);
    tk::result("WS-P06", ok,
               "%d commandes focalisees en WIDE puis STANDARD, COMPACT et WIDE (variantes de gabarit comprises) : focus initial refuse %d, focus perdu %d, parametre inspecte "
               "change %d%s%s",
               cases, noFocus, focusBad, selBad, first.empty() ? "" : " ; premier : ", first.c_str());
  }

  // ---- WS-P04 : élément replié = indicateur visible et accès en un clic.
  // (1) plaques : balayage de tous les canvas, la composition en miroir ne replie ni le moniteur ni les états à partir du
  //     seuil COMPACT (en dessous la vue défile, CONSTRAINED) ; (2) lignes d'état : quand la plaque ne peut pas toutes les
  //     afficher, l'afficheur montre « +N » et un clic ouvre le panneau complet ; un clic le referme ; (3) sélecteur du
  //     moniteur : aucun libellé tronqué (segments, ou liste R1 quand un libellé ne tient pas).
  {
    int scanned = 0, folded = 0;
    std::string first;
    for (int w = 600; w <= 2800; w += 2)
      for (int h = 360; h <= 1800; h += 2) {
        const auto L = computePerfLayout(w, h);
        ++scanned;
        // R2-J (INC-09, clause remplacée) : plus de plaque des états ; le moniteur n'est jamais replié
        if (L.monitorFolded || L.monitor.getHeight() < perfgeo::kMonitorMinH || L.monitor.getWidth() < perfgeo::kMonitorMinW) {
          ++folded;
          if (first.empty()) first = std::to_string(w) + "x" + std::to_string(h);
        }
      }
    // R2-J (INC-09) : la clause (2) (lignes d'état masquées, indicateur « +N », panneau complet en un clic) n'a plus
    // d'objet : la plaque AUTONOMOUS STATES est retirée de PERFORMANCE ; ses lignes sont dans ENGINEERING › DIAGNOSTICS,
    // qui défile (critère RJ-STATE-01)
    // sélecteur du moniteur : segments ou liste, jamais de libellé tronqué
    int selChecked = 0, selTrunc = 0, selList = 0, selFitted = 0;
    for (const auto& sz : sizes)
      for (int z : zooms)
        for (bool insp : {false, true}) {
          rig.configure(sz.x, sz.y, z, insp);
          std::vector<juce::Component*> all;
          std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
            for (auto* ch : c.getChildren()) {
              all.push_back(ch);
              walk(*ch);
            }
          };
          walk(*rig.view);
          for (auto* c : all)
            if (auto* ms = dynamic_cast<ModeSelector*>(c); ms != nullptr && ms->isShowing()) {
              ++selChecked;
              selList += ms->listMode() ? 1 : 0;
              selFitted += ms->fittedMode() ? 1 : 0;
              if (!ms->listMode()) {
                const auto f = sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true);
                for (int k = 0; k < ModeSelector::kModes; ++k) {  // trois modes depuis R2-I (INC-03 : RESEAU retiré)
                  static const char* refs[] = {"perf.monitor.scope", "perf.monitor.spectrum", "perf.monitor.xy", "perf.monitor.net"};
                  static const char* cur[] = {"SCOPE", "SPECTRE", "XY", "RESEAU"};
                  selTrunc += juce::GlyphArrangement::getStringWidth(f, nomenclatureText(refs[k], nomen::kOut, cur[k])) > ms->segmentBox(k).getWidth() - 6.0f ? 1 : 0;
                }
              }
            }
        }
    const bool ok = folded == 0 && selChecked == 36 && selTrunc == 0;
    TK_CHECK(ok);
    tk::result("WS-P04", ok,
               "[R2-J : plaque des etats retiree de PERFORMANCE (INC-09), clause des lignes masquees sans objet] %d canvas balayes (600 x 360 a 2800 x 1800) : moniteur replie ou sous sa taille "
               "minimale %d%s%s ; selecteur du moniteur : %d configurations, libelles tronques %d, segments egaux %d, segments proportionnels %d, liste R1 %d",
               scanned, folded, first.empty() ? "" : " premier ", first.c_str(), selChecked, selTrunc, selChecked - selList - selFitted, selFitted, selList);
  }

  // ---- WS-P09, CORE-10 : rangs 4 à 9 au clavier dans chaque disposition ; saisie numérique des trois axes du Core
  {
    const struct {
      int w, h;
      bool insp;
      PerfDisposition d;
    } disps[] = {{1440, 900, false, PerfDisposition::Wide}, {1440, 900, true, PerfDisposition::Standard}, {960, 640, false, PerfDisposition::Compact}};
    int checks = 0, bad = 0, entries = 0, entryBad = 0, titleBad = 0, dispBad = 0;
    std::string first, firstEntry;
    const auto keyMoves = [&](juce::Component& c, ParamId id, int keyA, int keyB) {
      const float before = rig.base(id);
      bool handled = c.keyPressed(juce::KeyPress(keyA));
      if (std::abs(rig.base(id) - before) < 1e-7f) handled = c.keyPressed(juce::KeyPress(keyB)) && handled;
      const bool moved = handled && std::abs(rig.base(id) - before) > 1e-7f;
      if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && b->boundId() == id) b->userSet(before);
      else rig.p->parameters().param(idx(id))->setValueNotifyingHost(rig.p->parameters().param(idx(id))->convertTo0to1(before));
      return moved;
    };
    for (const auto& d : disps) {
      rig.configure(d.w, d.h, 100, d.insp);
      dispBad += rig.probe->perfLayout().disposition == d.d ? 0 : 1;
      // rangs 4, 5, 7, 8, 9 : commandes liées
      for (const char* name : {"WT X", "WT Y", "WT Z", "FM INDEX", "FM FDBK", "Z CROSS LVL", "M1", "M2", "M3", "M4", "BALANCE", "OUT GAIN"}) {
        ++checks;
        auto* c = rig.part(name);
        auto* b = dynamic_cast<BoundControl*>(c);
        const bool good = c != nullptr && b != nullptr && c->isShowing() && c->isEnabled() && c->getWantsKeyboardFocus() &&
                          keyMoves(*c, b->boundId(), juce::KeyPress::upKey, juce::KeyPress::downKey);
        if (!good) {
          ++bad;
          if (first.empty()) first = std::string(dispName(d.d)) + " " + name;
        }
      }
      // rang 6 : plan XY (flèches) et Z (Page Haut / Page Bas) depuis le Core
      auto& core = rig.probe->perfCore();
      const struct {
        const char* what;
        ParamId id;
        int a, b;
      } axes[] = {{"Core X", ParamId::CrossFwd, juce::KeyPress::rightKey, juce::KeyPress::leftKey},
                  {"Core Y", ParamId::CrossRev, juce::KeyPress::upKey, juce::KeyPress::downKey},
                  {"Core Z", ParamId::CrossMaster, juce::KeyPress::pageUpKey, juce::KeyPress::pageDownKey}};
      for (const auto& a : axes) {
        ++checks;
        if (!(core.isShowing() && core.getWantsKeyboardFocus() && keyMoves(core, a.id, a.a, a.b))) {
          ++bad;
          if (first.empty()) first = std::string(dispName(d.d)) + " " + a.what;
        }
      }
      // CORE-10 : saisie numérique des trois axes, titre accessible = nom hôte
      const struct {
        const char* part;
        ParamId id;
      } fields[] = {{"X field", ParamId::CrossFwd}, {"Y field", ParamId::CrossRev}, {"Z field", ParamId::CrossMaster}};
      for (const auto& f : fields) {
        ++entries;
        auto* vf = dynamic_cast<ValueField*>(rig.part(f.part));
        if (vf == nullptr || !vf->isShowing() || vf->boundId() != f.id) {
          ++entryBad;
          if (firstEntry.empty()) firstEntry = std::string(dispName(d.d)) + " " + f.part + " absent";
          continue;
        }
        titleBad += vf->getTitle() == juce::String(paramSpec(f.id).name) ? 0 : 1;
        const float before = rig.base(f.id);
        const float target = before > 0.5f ? 0.25f : 0.75f;
        vf->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
        juce::TextEditor* ed = nullptr;
        for (auto* ch : vf->getChildren())
          if (auto* t = dynamic_cast<juce::TextEditor*>(ch)) ed = t;
        bool good = vf->view().entry && ed != nullptr;
        if (good) {
          ed->setText(displayValue(f.id, target).upToFirstOccurrenceOf(" ", false, false), false);
          if (ed->onReturnKey) ed->onReturnKey();
          good = std::abs(rig.base(f.id) - target) < 5e-3f;
        }
        vf->userSet(before);
        if (!good) {
          ++entryBad;
          if (firstEntry.empty()) firstEntry = std::string(dispName(d.d)) + " " + f.part;
        }
      }
    }
    const bool ok9 = dispBad == 0 && bad == 0 && checks == 3 * 15;
    TK_CHECK(ok9);
    tk::result("WS-P09", ok9,
               "WIDE, STANDARD et COMPACT : %d verifications clavier (WT X, Y, Z ; FM INDEX, FM FDBK ; plan XY et Z du Core ; canal Z ; M1 a M4 ; BALANCE ; OUT GAIN) : visibles, "
               "focalisables, valeur modifiee par les fleches ou Page Haut / Bas ; echecs %d%s%s ; dispositions inattendues %d",
               checks, bad, first.empty() ? "" : " premier ", first.c_str(), dispBad);
    const bool ok10 = dispBad == 0 && entryBad == 0 && titleBad == 0 && entries == 9;
    TK_CHECK(ok10);
    tk::result("CORE-10", ok10, "saisie numerique des trois axes du Core (Entree, texte, validation) dans WIDE, STANDARD et COMPACT : %d saisies, echecs %d%s%s ; titre accessible "
               "different du nom hote %d",
               entries, entryBad, firstEntry.empty() ? "" : " premier ", firstEntry.c_str(), titleBad);
  }
  rig.configure(1440, 900, 100, true);
  // ---- captures des trois dispositions (banc neuf : préréglage initial avec auto-boucle FM, aucune saisie ouverte ; pièces
  // pour la revue du propriétaire, aucun critère)
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    PerfRig cap;
    if (cap.ok()) {
      cap.addCarrierSelfLoop();
      const auto shot = [&](int w, int h, bool insp, const char* file) {
        cap.configure(w, h, 100, insp);
        for (int k = 0; k < 34; ++k) {
          cap.blocks(1);
          cap.m->refreshNow();
        }
        const auto img = cap.m->createComponentSnapshot(cap.m->getLocalBounds(), true, 1.0f);
        juce::FileOutputStream out(d.getChildFile(file));
        if (out.openedOk()) {
          out.setPosition(0);
          out.truncate();
          juce::PNGImageFormat().writeImageToStream(img, out);
        }
      };
      shot(1440, 900, false, "c03-performance-wide-1440x900.png");
      shot(1440, 900, true, "c03-performance-standard-1440x900-inspector.png");
      shot(960, 640, false, "c03-performance-compact-960x640.png");
      // état chargé en COMPACT : exécution suspendue, lignes masquées (« +N »), puis panneau complet ouvert d'un clic
      cap.setParam(ParamId::FltWtType, 1.0f);
      cap.setParam(ParamId::FltWtArm, 1.0f);
      cap.p->setDroneRestore(true);
      cap.p->setDrone(true);
      {
        juce::MemoryBlock blob;
        cap.p->getStateInformation(blob);
        cap.p->setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
      }
      shot(960, 640, false, "c03-performance-compact-960x640-suspended.png");
      // R2-J (INC-09) : le panneau des états a quitté PERFORMANCE, sa capture est sans objet
    }
  }
}

// ================================================================ C-04 : barre globale sur deux rangées
// Critères enregistrés avant mesure (C-PERFORMANCE/README.md, « C-04 ») : BAR-01, BAR-R1, EC-25, WS-P13, WS-P15, BAR-AUTO.
namespace {

std::vector<juce::Component*> barParts(MainEditor& m) {
  std::vector<juce::Component*> v;
  for (auto* c : m.barComponent().getChildren())
    if (c->isVisible() && !c->getBounds().isEmpty()) v.push_back(c);
  return v;
}

void loadSuspended(PerfRig& rig) {  // un module armé et le Drone configuré, restaurés sans autorisation : exécution suspendue
  rig.setParam(ParamId::FltWtType, 1.0f);
  rig.setParam(ParamId::FltWtArm, 1.0f);
  rig.p->setDroneRestore(true);
  rig.p->setDrone(true);
  juce::MemoryBlock blob;
  rig.p->getStateInformation(blob);
  rig.p->setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
  rig.blocks(4);
  rig.ticks(4);
}

}  // namespace

void testR2CBar() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-04, barre globale sur deux rangees]\n");
  static const char* ids[] = {"BAR-01", "BAR-R1", "EC-25", "WS-P13", "WS-P15", "BAR-AUTO"};
  const juce::Point<int> sizes[] = {{960, 640}, {1080, 700}, {1280, 812}, {1440, 900}, {1920, 1200}, {2560, 1600}};

  // ---- EC-25 (banc neuf : aucun bloc audio traité au départ)
  {
    PerfRig rig;
    if (!rig.ok()) {
      for (const char* id : ids) tk::result(id, false, "editeur indisponible");
      return;
    }
    auto* m = rig.m;
    auto& pk = m->peakDisplay();
    auto& t = rig.p->telemetry();
    rig.configure(960, 640, 100, false);
    const bool hud = pk.variant() == sbd::r2::HudVariant::Numeric && pk.isShowing() && pk.getHeight() >= 44 && pk.getHeight() < 70 && !pk.flatMount();
    const bool na0 = pk.data().value == juce::String(kTelNoData) && pk.data().unavailable.isNotEmpty() && !pk.data().alert && pk.data().measure;
    rig.blocks(4);
    rig.ticks(2);
    const auto setPeak = [&](float v) {
      rig.blocks(1);
      t.peakL.store(v);
      t.peakR.store(v);
      m->refreshNow();
    };
    setPeak(0.5f);
    const bool live = pk.data().unavailable.isEmpty() && pk.data().value == displayDbfs(20.0f * std::log10(0.5f)) && pk.data().unit.isNotEmpty() && !pk.data().alert;
    setPeak(1.5f);
    const bool red = pk.data().alert;
    // R2-I (INC-10, clause remplacée, docs/ARCH-UI-04-R2/I-CORRECTIONS/README.md) : la lecture de la barre tient la crête
    // 1,5 s ; sans remise à zéro, +3,5 dBFS reste affiché en rouge ; le contrôle « 0 dBFS exactement : pas rouge » se
    // fait après remise à zéro du maintien
    setPeak(1.0f);
    const bool heldRed = pk.data().alert && pk.data().value == displayDbfs(20.0f * std::log10(1.5f));
    m->resetPeakHold();
    setPeak(1.0f);
    const bool zero = heldRed && !pk.data().alert && pk.data().value == displayDbfs(0.0f);  // 0 dBFS exactement : pas rouge
    // invalidation partielle (seule la zone de la lecture) et rendu gardé en image : mêmes pixels qu'un repeint complet
    int partialDiff = 0, partialSteps = 0;
    for (const float v : {0.5f, 1.5f, 0.000002f, 0.25f, 1.0f, 0.03f}) {
      m->resetPeakHold();  // R2-I (INC-10) : chaque lecture de la série est affichée (sans maintien de la précédente)
      setPeak(v);
      const auto a = pk.createComponentSnapshot(pk.getLocalBounds(), true, 2.0f);
      pk.repaint();
      const auto b = pk.createComponentSnapshot(pk.getLocalBounds(), true, 2.0f);
      ++partialSteps;
      for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x) partialDiff += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
    }
    for (int k = 0; k < TelemetryWatch::kStalePolls + 2; ++k) m->refreshNow();  // traitement arrêté : retour à NO DATA
    {
      const auto a = pk.createComponentSnapshot(pk.getLocalBounds(), true, 2.0f);
      pk.repaint();
      const auto b = pk.createComponentSnapshot(pk.getLocalBounds(), true, 2.0f);
      ++partialSteps;
      for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x) partialDiff += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
    }
    const bool naBack = pk.data().unavailable.isNotEmpty();
    // lectures extrêmes dans la zone de valeur du peintre, aux trois largeurs de référence
    int fitChecks = 0, fitBad = 0, minW = 100000;
    for (const auto& sz : {juce::Point<int>{960, 640}, juce::Point<int>{1440, 900}, juce::Point<int>{1920, 1200}}) {
      rig.configure(sz.x, sz.y, 100, false);
      minW = std::min(minW, pk.getWidth());
      const auto font = sbd::r2::valueFont(17.0f, true);
      for (const bool unit : {true, false})
        for (const auto& text : {displayDbfs(-120.0f), displayDbfs(-119.9f), displayDbfs(6.0f), displayDbfs(-48.3f), juce::String(kTelNoData)}) {
          if (unit == (text == juce::String(kTelNoData))) continue;  // NO DATA : sans unité ; mesures : avec unité
          sbd::r2::DisplayData d;
          d.demo = false;
          d.measure = true;
          d.unit = unit ? juce::String("dBFS") : juce::String();
          ++fitChecks;
          fitBad += sbd::r2::draw::textWidth(font, text) > sbd::r2::hudBarValueWidth(pk.getLocalBounds(), d) ? 1 : 0;
        }
    }
    const bool ok = hud && na0 && live && red && zero && fitBad == 0 && fitChecks == 15 && partialDiff == 0 && naBack;
    TK_CHECK(ok);
    tk::result("EC-25", ok,
               "crete de la barre : afficheur HUD Numeric compact R1 d'au moins 44 px %d ; NO DATA avant tout bloc %d ; mesure courante avec unite %d ; rouge au-dessus de 0 dBFS %d, "
               "pas rouge a 0 dBFS %d ; lectures extremes dans la zone de valeur a 960, 1440 et 1920 px : %d verifications, troncatures %d ; largeur minimale %d px ; invalidation "
               "de la seule lecture, rendu garde en image : %d changements (retour a NO DATA %d), pixels differents d'un repeint complet %d",
               hud ? 1 : 0, na0 ? 1 : 0, live ? 1 : 0, red ? 1 : 0, zero ? 1 : 0, fitChecks, fitBad, minW, partialSteps, naBack ? 1 : 0, partialDiff);
  }

  PerfRig rig;
  if (!rig.ok()) return;
  auto* m = rig.m;
  rig.blocks(4);

  // ---- BAR-01 : deux rangées, 82 px, à toutes les largeurs et à tous les zooms
  {
    int configs = 0, bad = 0;
    std::string first;
    for (const auto& sz : sizes)
      for (int z : {75, 100, 125, 150})
        for (bool insp : {false, true}) {
          rig.configure(sz.x, sz.y, z, insp);
          ++configs;
          const auto panic = m->panicButton().getBounds();
          juce::Component* inspBtn = nullptr;
          for (auto* c : barParts(*m))
            if (c->getComponentID() == "action:bar.inspector" || (dynamic_cast<ActionCell*>(c) != nullptr && dynamic_cast<ActionCell*>(c)->getClickingTogglesState())) inspBtn = c;
          const bool two = m->barHeight() == 82 && m->barComponent().getHeight() == 82 && panic.getBottom() <= 47 && inspBtn != nullptr && inspBtn->getY() >= 49 &&
                           inspBtn->getBottom() <= 82;
          if (!two) {
            ++bad;
            if (first.empty()) first = std::to_string(sz.x) + "x" + std::to_string(sz.y) + "@" + std::to_string(z);
          }
        }
    rig.configure(1440, 900, 100, false);
    const auto c1440 = m->logicalCanvas();
    rig.configure(960, 640, 100, false);
    const auto c960 = m->logicalCanvas();
    const bool ok = configs == 48 && bad == 0 && c1440 == juce::Point<int>(1440, 818) && c960 == juce::Point<int>(960, 558);
    TK_CHECK(ok);
    tk::result("BAR-01", ok, "%d configurations (6 tailles x 4 zooms x Inspector) : barre de 82 px sur deux rangees, ecarts %d%s%s ; canvas logique 1440 x 900 : %d x %d ; 960 x 640 : %d x %d",
               configs, bad, first.empty() ? "" : " premier ", first.c_str(), c1440.x, c1440.y, c960.x, c960.y);
  }

  // ---- BAR-R1, WS-P13, WS-P15, BAR-AUTO : états initial puis suspendu
  int cells = 0, notR1 = 0, cut = 0, overlap = 0, outside = 0, rowBad = 0, undoMin = 100000, redoMin = 100000;
  int p15 = 0, p15Bad = 0;
  std::string firstR1, first15;
  struct AutoSeen {
    juce::String text;
    bool shown = false, full = false, authorize = false, suspended = false;
    int led = -1;
  };
  std::map<std::string, AutoSeen> seen;  // "<état>@<largeur>"
  int autoSpaceBad = 0, autoCountBad = 0, authBad = 0;
  const auto sweep = [&](const char* stateName) {
    // BAR-R1 : trois largeurs de référence, trois espaces
    for (const auto& sz : {juce::Point<int>{960, 640}, juce::Point<int>{1440, 900}, juce::Point<int>{1920, 1200}}) {
      juce::String autoText0;
      for (int space = 0; space < 3; ++space) {
        rig.host->setSize(sz.x, sz.y);
        m->setSize(sz.x, sz.y);
        m->setZoomPercent(100);
        m->setInspectorOpen(false);
        m->showSpace(space);
        m->refreshLayout();
        rig.blocks(1);
        rig.ticks(2);
        const std::string cfg = std::string(stateName) + " " + std::to_string(sz.x) + " espace " + std::to_string(space);
        const auto parts = barParts(*m);
        for (auto* c : parts) {
          const auto b = c->getBounds();
          if (!m->barComponent().getLocalBounds().contains(b)) {
            ++outside;
            if (firstR1.empty()) firstR1 = cfg + " hors barre";
          }
          bool r1 = true, fits = true, counted = true;
          if (auto* a = dynamic_cast<ActionCell*>(c)) {
            r1 = a->r1();
            fits = a->textFits();
            if (a->getButtonText() == nomenclatureText("bar.undo", nomen::kOut, "Undo")) undoMin = std::min(undoMin, a->getWidth());
            if (a->getButtonText() == nomenclatureText("bar.redo", nomen::kOut, "Redo")) redoMin = std::min(redoMin, a->getWidth());
          } else if (auto* n = dynamic_cast<NeuralCell*>(c)) {
            r1 = n->r1();
            fits = n->textFits();
          } else if (auto* ts = dynamic_cast<TabStrip*>(c)) {
            r1 = ts->r1();
            fits = ts->textFits();
          } else if (auto* h = dynamic_cast<HudDisplay*>(c)) {
            r1 = !h->flatMount();
            fits = h->variant() == sbd::r2::HudVariant::Autonomy ? (h->rowsFitWidth() && h->hiddenRows() == 0) : h->getHeight() >= 44;
          } else if (auto* cb = dynamic_cast<juce::ComboBox*>(c)) {
            fits = juce::GlyphArrangement::getStringWidth(m->getLookAndFeel().getComboBoxFont(*cb), cb->getText()) <= static_cast<float>(cb->getWidth() - 30);
          } else {
            counted = false;  // nom du préréglage et message d'état : textes libres, coupés par des points de suspension
          }
          if (counted) {
            ++cells;
            if (!r1) {
              ++notR1;
              if (firstR1.empty()) firstR1 = cfg + " non R1 : " + typeid(*c).name();
            }
            if (!fits) {
              ++cut;
              if (firstR1.empty()) firstR1 = cfg + " texte coupe : " + typeid(*c).name();
            }
          }
        }
        for (size_t a = 0; a < parts.size(); ++a)
          for (size_t b = a + 1; b < parts.size(); ++b)
            if (parts[a]->getBounds().intersects(parts[b]->getBounds())) {
              ++overlap;
              if (firstR1.empty()) firstR1 = cfg + " chevauchement";
            }
        // rangées : tout composant est entier dans l'une des deux rangées
        for (auto* c : parts) rowBad += (c->getBottom() <= 47 || c->getY() >= 49) ? 0 : 1;
        // BAR-AUTO : état lu dans la barre, identique dans les trois espaces ; AUTHORIZE si et seulement si suspendu
        auto& ah = m->autonomyDisplay();
        const juce::String text = ah.isVisible() && !ah.data().rows.empty() ? ah.data().rows[0].value : juce::String();
        if (space == 0) {
          autoText0 = text;
          AutoSeen s;
          s.text = text;
          s.shown = ah.isVisible();
          s.full = text.contains(nomenclatureText("state.armed", nomen::kState, juce::String::fromUTF8("ARM\xc3\x89")));
          s.authorize = m->authorizeButton().isVisible();
          s.suspended = rig.p->autonomySuspended();
          s.led = ah.data().rows.empty() ? -1 : ah.data().rows[0].led;
          seen[std::string(stateName) + "@" + std::to_string(sz.x)] = s;
          // même nombre de modules armés que l'afficheur des états autonomes. R2-J (INC-09) : cet afficheur a quitté
          // PERFORMANCE pour ENGINEERING > DIAGNOSTICS ; la comparaison se fait avec lui
          if (s.full) {
            m->showSubContext(2, 8, 0);
            m->refreshLayout();
            rig.ticks(2);
            std::vector<juce::Component*> all;
            std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
              for (auto* ch : c.getChildren()) {
                all.push_back(ch);
                walk(*ch);
              }
            };
            walk(*m);
            juce::String plate;
            for (auto* c : all)
              if (auto* h = dynamic_cast<HudDisplay*>(c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic && m->isVisibleInEditor(h))
                for (const auto& r : h->data().rows)
                  if (r.key == nomenclatureText("perf.auth.armed", nomen::kOut, "Armements")) plate = r.value;
            autoCountBad += (plate.isNotEmpty() && text.endsWith(" " + plate)) ? 0 : 1;
            m->showSpace(0);
            m->refreshLayout();
            rig.ticks(1);
          }
        } else if (text != autoText0) {
          ++autoSpaceBad;
        }
        authBad += m->authorizeButton().isVisible() == rig.p->autonomySuspended() ? 0 : 1;
      }
    }
    // WS-P15 : PANIC et crête entiers et visibles, mêmes bornes à tous les zooms (barre non zoomée)
    for (const auto& sz : {juce::Point<int>{1440, 900}, juce::Point<int>{960, 640}, juce::Point<int>{1920, 1200}}) {
      juce::Rectangle<int> panic0, peak0;
      for (int z : {75, 100, 125, 150})
        for (int space = 0; space < 3; ++space) {
          rig.host->setSize(sz.x, sz.y);
          m->setSize(sz.x, sz.y);
          m->setZoomPercent(z);
          m->setInspectorOpen(sz.x >= 1200);
          m->showSpace(space);
          m->refreshLayout();
          rig.ticks(1);
          ++p15;
          auto& pb = m->panicButton();
          auto& pk = m->peakDisplay();
          const auto pbR = pb.getBounds(), pkR = pk.getBounds();
          if (z == 75 && space == 0) panic0 = pbR, peak0 = pkR;
          const bool good = m->isVisibleInEditor(&pb) && m->isVisibleInEditor(&pk) && m->getLocalBounds().contains(pbR) && m->getLocalBounds().contains(pkR) && pb.getWidth() >= 60 &&
                            pk.getWidth() >= 180 && pbR == panic0 && pkR == peak0 && !pbR.intersects(pkR);
          if (!good) {
            ++p15Bad;
            if (first15.empty()) first15 = std::string(stateName) + " " + std::to_string(sz.x) + "@" + std::to_string(z) + " espace " + std::to_string(space);
          }
        }
    }
    m->setZoomPercent(100);
  };
  sweep("initial");
  // modules armés et autorisés (clic = autorisation explicite) : ACTIVE
  rig.setParam(ParamId::FltWtType, 1.0f);
  rig.setParam(ParamId::FltWtArm, 1.0f);
  rig.p->authorizeAutonomy();
  rig.blocks(4);
  rig.ticks(4);
  rig.configure(1440, 900, 100, false);
  const juce::String armedText = m->autonomyDisplay().data().rows.empty() ? juce::String() : m->autonomyDisplay().data().rows[0].value;
  const int armedLed = m->autonomyDisplay().data().rows.empty() ? -1 : m->autonomyDisplay().data().rows[0].led;
  rig.configure(960, 640, 100, false);
  const bool armed960 = m->autonomyDisplay().isVisible() && m->autonomyDisplay().rowsFitWidth();
  loadSuspended(rig);
  sweep("suspendu");
  // rendu hors temps réel, puis Panic (révocation verrouillée)
  rig.configure(1440, 900, 100, false);
  rig.p->setNonRealtime(true);
  rig.blocks(4);
  rig.ticks(4);
  const juce::String renderText = m->autonomyDisplay().data().rows.empty() ? juce::String() : m->autonomyDisplay().data().rows[0].value;
  rig.p->setNonRealtime(false);
  rig.p->requestPanic();
  rig.blocks(4);
  rig.ticks(4);
  const juce::String panicText = m->autonomyDisplay().data().rows.empty() ? juce::String() : m->autonomyDisplay().data().rows[0].value;
  const bool panicAuth = m->authorizeButton().isVisible() == rig.p->autonomySuspended();

  {
    const bool ok = cells > 0 && notR1 == 0 && cut == 0 && overlap == 0 && outside == 0 && rowBad == 0;
    TK_CHECK(ok);
    tk::result("BAR-R1", ok,
               "960, 1440 et 1920 px x 3 espaces x 2 etats (initial, suspendu) : %d cellules, onglets, afficheurs et listes de la barre : hors gabarit R1 %d, textes coupes %d, "
               "chevauchements %d, hors barre %d, a cheval sur les deux rangees %d%s%s",
               cells, notR1, cut, overlap, outside, rowBad, firstR1.empty() ? "" : " ; premier : ", firstR1.c_str());
    const bool ok13 = undoMin >= 50 && redoMin >= 50 && undoMin < 100000;
    TK_CHECK(ok13);
    tk::result("WS-P13", ok13, "largeur minimale relevee : UNDO %d px, REDO %d px (seuil 50)", undoMin, redoMin);
    const bool ok15 = p15 == 72 && p15Bad == 0;
    TK_CHECK(ok15);
    tk::result("WS-P15", ok15, "PANIC et crete : %d verifications (3 tailles x 4 zooms x 3 espaces x 2 etats), entiers, visibles, memes bornes a tous les zooms ; ecarts %d%s%s", p15,
               p15Bad, first15.empty() ? "" : " premier ", first15.c_str());
  }
  {
    const auto& i1440 = seen["initial@1440"];
    const auto& s1440 = seen["suspendu@1440"];
    const auto& i960 = seen["initial@960"];
    const auto& s960 = seen["suspendu@960"];
    const juce::String kAuth = nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autoris\xc3\xa9" "e")),
                       kSusp = nomenclatureText("state.suspended", nomen::kState, "suspendue"),
                       kRev = nomenclatureText("state.revoked", nomen::kState, juce::String::fromUTF8("r\xc3\xa9voqu\xc3\xa9" "e (Panic)")),
                       kRender = nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps r\xc3\xa9" "el (transport)"));
    const bool initial = i1440.shown && i1440.full && i1440.text.startsWith(kAuth) && i1440.text.endsWith(" 0") && i1440.led == 0 && !i1440.authorize && !i1440.suspended;
    const bool active = armedText.startsWith(kAuth) && armedText.endsWith(" 1") && armedLed == 2 && armed960;
    const bool susp = s1440.shown && s1440.full && s1440.text.startsWith(kSusp) && s1440.text.endsWith(" 1") && s1440.led == 1 && s1440.authorize && s1440.suspended;
    const bool narrow = i960.shown && !i960.authorize && s960.authorize && s960.suspended;  // 960 px : indicateur dans l'état initial ; suspendu : AUTHORIZE au moins
    const bool render = renderText.contains(kRender);
    const bool panic = panicText.startsWith(kRev) && panicAuth;
    const bool ok = initial && active && susp && narrow && render && panic && autoSpaceBad == 0 && autoCountBad == 0 && authBad == 0;
    TK_CHECK(ok);
    tk::result("BAR-AUTO", ok,
               "etat d'autonomie de la barre : initial 1440 px (%s) %d ; module arme et autorise (%s, temoin plein, visible a 960 px) %d ; suspendu 1440 px (%s, temoin anneau, AUTHORIZE "
               "visible) %d ; 960 px : indicateur initial %d, suspendu : indicateur %d et AUTHORIZE %d ; rendu hors temps reel (%s) %d ; Panic (%s) %d ; differences entre espaces %d, "
               "compte different de l'afficheur DIAGNOSTICS %d, AUTHORIZE different de l'etat suspendu %d",
               i1440.text.toRawUTF8(), initial ? 1 : 0, armedText.toRawUTF8(), active ? 1 : 0, s1440.text.toRawUTF8(), susp ? 1 : 0, i960.shown ? 1 : 0, s960.shown ? 1 : 0,
               s960.authorize ? 1 : 0, renderText.toRawUTF8(), render ? 1 : 0, panicText.toRawUTF8(), panic ? 1 : 0, autoSpaceBad, autoCountBad, authBad);
  }

  // ---- captures de la barre (pièces pour la revue du propriétaire)
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    PerfRig cap;
    if (cap.ok()) {
      cap.addCarrierSelfLoop();
      const auto shot = [&](int w, int h, const char* file) {
        cap.configure(w, h, 100, false);
        for (int k = 0; k < 34; ++k) {
          cap.blocks(1);
          cap.m->refreshNow();
        }
        const auto img = cap.m->createComponentSnapshot(cap.m->getLocalBounds(), true, 1.0f);
        juce::FileOutputStream out(d.getChildFile(file));
        if (out.openedOk()) {
          out.setPosition(0);
          out.truncate();
          juce::PNGImageFormat().writeImageToStream(img, out);
        }
      };
      shot(1440, 900, "c04-bar-1440x900.png");
      shot(960, 640, "c04-bar-960x640.png");
      shot(1920, 1200, "c04-bar-1920x1200.png");
      loadSuspended(cap);
      shot(1440, 900, "c04-bar-1440x900-suspended.png");
      shot(960, 640, "c04-bar-960x640-suspended.png");
    }
  }
}

// ================================================================ C-04b : Inspector ancré en PERFORMANCE (INS-DOCK, WS-I06)
// Critère enregistré avant mesure (C-PERFORMANCE/README.md, « C-04b »). Le tiroir est retiré (décision du 2026-11-29).
void testR2CInspectorDock() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-04b, Inspector ancre en PERFORMANCE]\n");
  PerfRig rig;
  if (!rig.ok()) {
    tk::result("INS-DOCK", false, "editeur indisponible");
    return;
  }
  if (rig.probe == nullptr) {
    // R2-K (K-7, clauses remplacées et déclarées) : nouvelle PERFORMANCE, une seule disposition ; sous sa taille minimale
    // elle défile (décision du propriétaire : « Défilement »). Clauses gardées : Inspector ancré à côté de la vue, aucune
    // commande recouverte par lui ; commandes des rangs 4 à 9 et MONITOR présents et atteignables (dans la vue) ;
    // « aucun défilement » et « plan XY d'au moins 300 px » ne s'appliquent plus (défilement décidé ; pad de R2-J retiré)
    if (rig.parts == nullptr) {
      tk::result("INS-DOCK", false, "editeur indisponible");
      return;
    }
    auto* m = rig.m;
    rig.addCarrierSelfLoop();
    for (int k = 0; k < 16; ++k) rig.ticks(1);  // FM FDBK : relu par la vue tous les 15 rafraîchissements
    int configs = 0, scrolled = 0, missing = 0, cover = 0, notDocked = 0, outside = 0;
    std::string first;
    for (int w : {1114, 1160, 1200, 1280, 1360, 1407})
      for (int h : {640, 700, 812, 900}) {
        rig.configure(w, h, 100, true);
        for (int k = 0; k < 16; ++k) rig.ticks(1);
        ++configs;
        const std::string cfg = std::to_string(w) + "x" + std::to_string(h);
        auto& insp = m->inspector();
        auto& vp = m->viewport();
        const auto cv = m->logicalCanvas();
        if (!(insp.isShowing() && insp.getWidth() == tok::inspectorW && cv.x == w - tok::inspectorW)) {
          ++notDocked;
          if (first.empty()) first = cfg + " Inspector non ancre";
        }
        scrolled += vp.canScrollVertically() || vp.canScrollHorizontally() ? 1 : 0;
        const auto inspInEditor = m->getLocalArea(&insp, insp.getLocalBounds());
        const auto vpInEditor = m->getLocalArea(&vp, vp.getLocalBounds());
        static const char* wanted[] = {"WT X", "WT Y", "WT Z", "FM INDEX", "FM FDBK", "M1", "M2", "M3", "M4", "BALANCE", "OUT GAIN", "Monitor panel", "Cross figure"};
        for (const char* n : wanted) {
          juce::Component* comp = nullptr;
          for (const auto& q : rig.parts->namedParts())
            if (std::string(q.name) == n) comp = q.comp;
          if (comp == nullptr || !comp->isShowing()) {
            ++missing;
            if (first.empty()) first = cfg + " absent : " + n;
            continue;
          }
          if (!rig.view->getLocalBounds().contains(rig.inView(*comp))) {
            ++outside;
            if (first.empty()) first = cfg + " hors de la vue (inatteignable) : " + n;
          }
          // partie réellement visible (coupée par la zone de défilement) : jamais sous l'Inspector
          const auto vis = m->getLocalArea(comp, comp->getLocalBounds()).getIntersection(vpInEditor);
          if (!vis.isEmpty() && vis.intersects(inspInEditor)) {
            ++cover;
            if (first.empty()) first = cfg + " recouvert par l'Inspector : " + n;
          }
        }
      }
    const bool ok = configs == 24 && notDocked == 0 && missing == 0 && outside == 0 && cover == 0;
    TK_CHECK(ok);
    tk::result("INS-DOCK", ok,
               "nouvelle PERFORMANCE, Inspector ancre, 100 %% : %d fenetres (1114 a 1407 px x 640 a 900 px) : non ancre %d ; commandes des rangs 4 a 9, MONITOR et figure "
               "croisee absents %d, hors de la vue %d, recouverts par l'Inspector %d ; defilement (decision du proprietaire) dans %d fenetres sur %d%s%s",
               configs, notDocked, missing, outside, cover, scrolled, configs, first.empty() ? "" : " ; premier : ", first.c_str());
    rig.configure(1440, 900, 100, true);
    return;
  }
  auto* m = rig.m;
  rig.addCarrierSelfLoop();
  int configs = 0, scroll = 0, hidden = 0, cover = 0, notDocked = 0, minCanvas = 100000;
  std::string first;
  for (int w : {1114, 1160, 1200, 1280, 1360, 1407})
    for (int h : {640, 700, 812, 900}) {
      rig.configure(w, h, 100, true);
      ++configs;
      const std::string cfg = std::to_string(w) + "x" + std::to_string(h);
      auto& insp = m->inspector();
      auto& vp = m->viewport();
      const auto cv = m->logicalCanvas();
      minCanvas = std::min(minCanvas, cv.x);
      if (!(insp.isShowing() && insp.getWidth() == tok::inspectorW && cv.x == w - tok::inspectorW)) {
        ++notDocked;
        if (first.empty()) first = cfg + " Inspector non ancre";
      }
      if (vp.canScrollVertically() || vp.canScrollHorizontally() || rig.probe->perfLayout().disposition == PerfDisposition::Constrained) {
        ++scroll;
        if (first.empty()) first = cfg + " defilement";
      }
      // zone visible de la vue (canvas logique) et zone de l'Inspector, en coordonnées de l'éditeur
      const auto visible = juce::Rectangle<int>(0, 0, cv.x, cv.y);
      const auto inspInEditor = m->getLocalArea(&insp, insp.getLocalBounds());
      for (const auto& q : rig.probe->perfParts()) {
        const std::string name(q.name);
        static const char* wanted[] = {"WT X", "WT Y", "WT Z", "FM INDEX", "FM FDBK", "Z CROSS LVL", "M1", "M2", "M3", "M4", "BALANCE", "OUT GAIN", "Monitor panel"};  // R2-J (INC-09) : plus d'afficheur des états dans PERFORMANCE
        bool want = false;
        for (const char* n : wanted) want = want || name == n;
        if (!want) continue;
        if (q.comp == nullptr || !q.comp->isShowing() || !visible.contains(rig.inView(*q.comp))) {
          ++hidden;
          if (first.empty()) first = cfg + " hors zone visible : " + name;
        } else if (m->getLocalArea(q.comp, q.comp->getLocalBounds()).intersects(inspInEditor)) {
          ++cover;
          if (first.empty()) first = cfg + " recouvert par l'Inspector : " + name;
        }
      }
      auto& core = rig.probe->perfCore();
      const auto pad = rig.view->getLocalArea(&core, dynamic_cast<CorePad&>(core).padBox().toNearestInt());
      if (!visible.contains(pad) || pad.getWidth() < 300) {
        ++hidden;
        if (first.empty()) first = cfg + " plan XY";
      }
    }
  // information : juste sous la borne, la vue défile (mini-Inspector prévu en R2-E)
  rig.configure(1113, 640, 100, true);
  const bool below = m->viewport().canScrollHorizontally() || m->viewport().canScrollVertically();
  rig.configure(1280, 812, 100, true);
  const int padDocked = static_cast<int>(dynamic_cast<CorePad&>(rig.probe->perfCore()).padBox().getWidth() + 0.5f);
  rig.configure(1280, 812, 100, false);
  const int padOpen = static_cast<int>(dynamic_cast<CorePad&>(rig.probe->perfCore()).padBox().getWidth() + 0.5f);
  const bool ok = configs == 24 && scroll == 0 && hidden == 0 && cover == 0 && notDocked == 0 && minCanvas == kPerfThresholdsMirror.compactW;
  TK_CHECK(ok);
  tk::result("INS-DOCK", ok,
             "PERFORMANCE, Inspector ancre, 100 %% : %d fenetres (1114 a 1407 px x 640 a 900 px) : non ancre %d, defilement %d, commandes des rangs 4 a 9, moniteur ou etats hors zone visible "
             "%d, recouverts par l'Inspector %d%s%s ; canvas minimal %d px ; information : a 1113 px la vue defile %d ; 1280 x 812 : pad %d px Inspector ancre, %d px Inspector ferme",
             configs, notDocked, scroll, hidden, cover, first.empty() ? "" : " ; premier : ", first.c_str(), minCanvas, below ? 1 : 0, padDocked, padOpen);
  rig.configure(1440, 900, 100, true);
}

// ================================================================ C-05 : enveloppe 2D du Core
// Critères enregistrés avant mesure (C-PERFORMANCE/README.md, « C-05 ») : CORE-06, CORE-03, CORE-09, CORE-12, CORE-13, EC-13,
// CORE-05 (information).
void testR2CCore() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-05, enveloppe 2D du Core]\n");
  PerfRig rig;
  if (!rig.probeOk()) {
    if (rig.ok() && rig.parts != nullptr) {  // R2-K (K-7) : Core de R2-J hors service (K-RETIRED-CRITERIA.csv)
      for (const char* id : {"CORE-06", "CORE-03", "CORE-09", "CORE-12", "CORE-13", "EC-13", "CORE-05"})
        tk::info("RETIRE %s (R2-K) : enveloppe 2D du Core de R2-J, hors service ; voir K-RETIRED-CRITERIA.csv", id);
      return;
    }
    for (const char* id : {"CORE-06", "CORE-03", "CORE-09", "CORE-12", "CORE-13", "EC-13", "CORE-05"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  auto* m = rig.m;
  auto& t = rig.p->telemetry();
  const struct {
    int w, h;
    bool insp;
    PerfDisposition d;
  } disps[] = {{1440, 900, false, PerfDisposition::Wide}, {1440, 900, true, PerfDisposition::Standard}, {960, 640, false, PerfDisposition::Compact}};
  const size_t ix = static_cast<size_t>(idx(ParamId::CrossFwd)), iy = static_cast<size_t>(idx(ParamId::CrossRev));
  // peinture propre du Core (enfants exclus), à l'échelle 2
  const auto paintCore = [&](juce::Component& core) {
    juce::Image img(juce::Image::ARGB, core.getWidth() * 2, core.getHeight() * 2, true);
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(2.0f));
    core.paint(g);
    return img;
  };
  const auto setXYZ = [&](float x, float y, float z) {
    for (const auto& [id, v] : {std::pair<ParamId, float>{ParamId::CrossFwd, x}, {ParamId::CrossRev, y}, {ParamId::CrossMaster, z}}) rig.setParam(id, v);
    rig.ticks(2);
  };
  const auto setEffective = [&](bool on, float ex, float ey) {  // télémétrie publiée (aucun bloc audio entre-temps)
    t.modulated[ix].store(on);
    t.modulated[iy].store(on);
    t.effective[ix].store(ex);
    t.effective[iy].store(ey);
    rig.ticks(2);
  };

  int outsideDiff = 0, insideDiff = 0, dispBad = 0, axisBad = 0, zBad = 0, effBad = 0;
  float axisH[3] = {0.0f, 0.0f, 0.0f};
  std::string zLabel;
  for (int k = 0; k < 3; ++k) {
    rig.configure(disps[k].w, disps[k].h, 100, disps[k].insp);
    dispBad += rig.probe->perfLayout().disposition == disps[k].d ? 0 : 1;
    auto& core = rig.probe->perfCore();
    const auto pad = dynamic_cast<CorePad&>(core).padBox();
    // CORE-06 : positions extrêmes et point Effective, Master nul compris
    setEffective(false, 0.0f, 0.0f);
    setXYZ(1.0f, 1.0f, 1.0f);
    const auto a = paintCore(core);
    setXYZ(0.0f, 0.0f, 0.0f);  // Master = 0 : message dans le plan
    const auto b = paintCore(core);
    setXYZ(0.31f, 0.72f, 0.45f);
    setEffective(true, 0.98f, 0.02f);
    const auto c = paintCore(core);
    const auto padPx = (pad * 2.0f).getSmallestIntegerContainer();
    for (const auto* other : {&b, &c})
      for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x)
          if (a.getPixelAt(x, y) != other->getPixelAt(x, y)) ++(padPx.contains(x, y) ? insideDiff : outsideDiff);
    // CORE-12 : point Effective seulement si publié ; les cases gardent la Base
    setEffective(false, 0.98f, 0.02f);
    const auto noEff = paintCore(core);
    setEffective(true, 0.98f, 0.02f);
    const auto withEff = paintCore(core);
    setEffective(true, 0.50f, 0.50f);
    const auto moved = paintCore(core);
    int dEff = 0, dMove = 0;
    for (int y = 0; y < noEff.getHeight(); ++y)
      for (int x = 0; x < noEff.getWidth(); ++x) {
        dEff += noEff.getPixelAt(x, y) != withEff.getPixelAt(x, y) ? 1 : 0;
        dMove += withEff.getPixelAt(x, y) != moved.getPixelAt(x, y) ? 1 : 0;
      }
    auto* fx = dynamic_cast<ValueField*>(rig.part("X field"));
    auto* fy = dynamic_cast<ValueField*>(rig.part("Y field"));
    const bool baseShown = fx != nullptr && fy != nullptr && fx->valueText() == displayValue(ParamId::CrossFwd, 0.31f) && fy->valueText() == displayValue(ParamId::CrossRev, 0.72f) &&
                           std::abs(rig.base(ParamId::CrossFwd) - 0.31f) < 1e-6f;
    effBad += (dEff > 0 && dMove > 0 && baseShown) ? 0 : 1;
    setEffective(false, 0.0f, 0.0f);
    // CORE-03 : libellés d'axe
    axisH[k] = rig.probe->perfAxisFontHeight();
    const bool compact = disps[k].d == PerfDisposition::Compact;
    axisBad += (rig.probe->perfAxisLabelsFit() && (compact ? axisH[k] == 0.0f : axisH[k] >= sbd::r2::tok2::fontCritical)) ? 0 : 1;
    if (compact) {  // libellés portés par la ligne numérique : présents et entiers
      for (const char* n : {"X field", "Y field", "Z field"}) {
        auto* f = dynamic_cast<ValueField*>(rig.part(n));
        axisBad += (f != nullptr && f->isShowing() && f->textFits() && f->labelShown().isNotEmpty()) ? 0 : 1;
      }
    }
    // EC-13 : libellé du canal Z
    auto* z = dynamic_cast<ContinuousControl*>(rig.part("Z CROSS LVL"));
    zBad += (z != nullptr && z->isShowing() && z->form() == Form::LinearV && z->plasmaR1() && z->textFits()) ? 0 : 1;
    if (z != nullptr) zLabel = z->labelShown().toStdString();
    setXYZ(1.0f, 1.0f, 1.0f);
  }
  {
    const bool ok = dispBad == 0 && outsideDiff == 0 && insideDiff > 0;
    TK_CHECK(ok);
    tk::result("CORE-06", ok, "peinture propre du Core, WIDE, STANDARD et COMPACT, 3 etats (extremes, Master nul, Effective) : pixels differents hors du plan XY %d (dans le plan %d)",
               outsideDiff, insideDiff);
    const bool ok3 = dispBad == 0 && axisBad == 0;
    TK_CHECK(ok3);
    tk::result("CORE-03", ok3,
               "libelles d'axe : corps %.0f px en WIDE, %.0f px en STANDARD (corps critique 12), entiers et hors du plan ; COMPACT : portes par la ligne numerique "
               "(corps mesure par INT-08) ; ecarts %d",
               axisH[0], axisH[1], axisBad);
    const bool ok12 = effBad == 0;
    TK_CHECK(ok12);
    tk::result("CORE-12", ok12, "point Effective peint seulement si publie, deplace avec la valeur publiee ; cases X et Y a la Base : ecarts %d / 3 dispositions", effBad);
    const bool ok13 = zBad == 0;
    TK_CHECK(ok13);
    tk::result("EC-13", ok13, "libelle du canal Z (%s) : PLASMA V R1, sans troncature ; ecarts %d / 3 dispositions", zLabel.c_str(), zBad);
  }

  // ---- CORE-09 : clavier, valeurs exactes
  {
    rig.configure(1440, 900, 100, false);
    auto& core = rig.probe->perfCore();
    int bad = 0, steps = 0;
    const auto press = [&](int code, bool shift, ParamId id, float from, float want) {
      rig.setParam(id, from);
      rig.ticks(1);
      drainUndo(*rig.p);
      rig.setParam(id, from);
      drainUndo(*rig.p);
      const bool handled = core.keyPressed(juce::KeyPress(code, shift ? juce::ModifierKeys::shiftModifier : juce::ModifierKeys(), 0));
      const float got = rig.base(id);
      const int undo = drainUndo(*rig.p);
      rig.setParam(id, got);  // l'Undo de mesure a remis la valeur de départ
      ++steps;
      const bool unchanged = std::abs(want - from) < 1e-7f;
      if (!(handled && std::abs(got - want) < 1e-4f && undo == (unchanged ? 0 : 1))) {
        ++bad;
        tk::info("CORE-09 : touche %d maj %d : %.4f -> %.4f (attendu %.4f), transactions %d", code, shift ? 1 : 0, from, got, want, undo);
      }
    };
    press(juce::KeyPress::rightKey, false, ParamId::CrossFwd, 0.50f, 0.51f);
    press(juce::KeyPress::leftKey, false, ParamId::CrossFwd, 0.50f, 0.49f);
    press(juce::KeyPress::rightKey, true, ParamId::CrossFwd, 0.50f, 0.501f);
    press(juce::KeyPress::upKey, false, ParamId::CrossRev, 0.50f, 0.51f);
    press(juce::KeyPress::downKey, false, ParamId::CrossRev, 0.50f, 0.49f);
    press(juce::KeyPress::downKey, true, ParamId::CrossRev, 0.50f, 0.499f);
    press(juce::KeyPress::pageUpKey, false, ParamId::CrossMaster, 0.50f, 0.60f);
    press(juce::KeyPress::pageDownKey, false, ParamId::CrossMaster, 0.50f, 0.40f);
    press(juce::KeyPress::rightKey, false, ParamId::CrossFwd, 1.00f, 1.00f);       // bornes
    press(juce::KeyPress::downKey, false, ParamId::CrossRev, 0.00f, 0.00f);
    press(juce::KeyPress::pageUpKey, false, ParamId::CrossMaster, 0.95f, 1.00f);
    press(juce::KeyPress::pageDownKey, false, ParamId::CrossMaster, 0.05f, 0.00f);
    const bool ok = bad == 0 && steps == 12;
    TK_CHECK(ok);
    tk::result("CORE-09", ok, "clavier du Core : %d frappes (fleches 1 %%, Maj 0,1 %%, Page Haut / Bas 10 %%, bornes) : valeur exacte et une transaction Undo par frappe ; ecarts %d", steps, bad);
    for (ParamId id : {ParamId::CrossFwd, ParamId::CrossRev, ParamId::CrossMaster}) rig.setParam(id, 1.0f);
  }

  // ---- CORE-13 : automation hôte hors geste
  {
    rig.configure(1440, 900, 100, false);
    auto& core = rig.probe->perfCore();
    auto& pad = dynamic_cast<CorePad&>(core);
    GestureCount gx, gy;
    auto* px = rig.p->parameters().param(idx(ParamId::CrossFwd));
    auto* py = rig.p->parameters().param(idx(ParamId::CrossRev));
    px->addListener(&gx);
    py->addListener(&gy);
    int bad = 0, moves = 0;
    for (const auto& v : {std::pair<float, float>{0.20f, 0.80f}, {0.65f, 0.10f}, {0.00f, 1.00f}, {0.42f, 0.42f}}) {
      px->setValueNotifyingHost(px->convertTo0to1(v.first));  // écriture hôte, sans geste
      py->setValueNotifyingHost(py->convertTo0to1(v.second));
      m->refreshNow();
      ++moves;
      const bool followed = std::abs(pad.shownX() - v.first) < 1e-5f && std::abs(pad.shownY() - v.second) < 1e-5f;
      for (int k = 0; k < 30; ++k) m->refreshNow();
      const bool stable = std::abs(rig.base(ParamId::CrossFwd) - v.first) < 1e-6f && std::abs(rig.base(ParamId::CrossRev) - v.second) < 1e-6f;
      bad += (followed && stable) ? 0 : 1;
    }
    px->removeListener(&gx);
    py->removeListener(&gy);
    const bool ok = bad == 0 && gx.begins == 0 && gy.begins == 0 && gx.ends == 0 && gy.ends == 0;
    TK_CHECK(ok);
    tk::result("CORE-13", ok, "automation hote hors geste : %d ecritures, reticule suivi au rafraichissement suivant et valeur hote inchangee apres 30 rafraichissements : ecarts %d ; "
               "gestes ouverts par le Core %d",
               moves, bad, gx.begins + gy.begins);
    for (ParamId id : {ParamId::CrossFwd, ParamId::CrossRev}) rig.setParam(id, 1.0f);
  }

  // ---- CORE-05 (information) : plus petit côté du plan en px écran
  {
    const juce::Point<int> sizes[] = {{960, 640}, {1080, 700}, {1280, 812}, {1440, 900}, {1920, 1200}, {2560, 1600}};
    int minAll = 100000, minJudged = 100000;
    std::string where;
    for (const auto& sz : sizes)
      for (int z : {75, 100, 150})
        for (bool insp : {false, true}) {
          rig.configure(sz.x, sz.y, z, insp);
          const int screen = static_cast<int>(dynamic_cast<CorePad&>(rig.probe->perfCore()).padBox().getWidth() * z / 100.0f + 0.5f);
          const auto cv = m->logicalCanvas();
          const bool constrained = computePerfLayout(cv.x, cv.y).disposition == PerfDisposition::Constrained;
          if (screen < minAll) {
            minAll = screen;
            where = std::to_string(sz.x) + "x" + std::to_string(sz.y) + "@" + std::to_string(z) + (insp ? "+I" : "");
          }
          if (!constrained) minJudged = std::min(minJudged, screen);
        }
    tk::result("CORE-05", true, "[INFORMATION] cote du plan XY en px ecran, 36 configurations : minimum %d px (%s) ; hors CONSTRAINED : %d px ; seuil candidat 220 px non soumis", minAll,
               where.c_str(), minJudged);
  }
  rig.configure(1440, 900, 100, true);
}

// ================================================================ C-06 : ordre de tabulation (AX-02)
// Critère enregistré avant mesure (C-PERFORMANCE/README.md, « C-06 »).
void testR2CTabOrder() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-06, ordre de tabulation]\n");
  PerfRig rig;
  if (!rig.ok() || rig.parts == nullptr) {
    tk::result("AX-02", false, "editeur indisponible");
    return;
  }
  const bool v2 = rig.probe == nullptr;  // R2-K (K-7) : nouvelle PERFORMANCE en service
  auto* m = rig.m;
  rig.addCarrierSelfLoop();
  rig.setParam(ParamId::WtX, 0.2f);  // une édition : UNDO actif
  const struct {
    int w, h;
    bool insp;
    const char* name;
  } disps[] = {{1440, 900, false, "WIDE"}, {1280, 812, false, "STANDARD"}, {960, 640, false, "COMPACT"}, {1440, 900, true, "STANDARD + Inspector"}};
  // R2-K (K-7) : ordre visuel de la nouvelle PERFORMANCE, écrit ici (il n'est pas relu du produit) : colonne WAVETABLE
  // (plaque WAVETABLE // POSITION · TONE, puis LFO 1 – 4), colonne centrale (SYMBIOTIC CORE, MONITOR, types de filtre,
  // MOVEMENT · GLOBAL DISTORTION 1), colonne FM (FM // NETWORK · TONE, puis opérateurs), puis le bandeau ; dans chaque
  // plaque, rangée par rangée, de gauche à droite. Les écrans ne prennent pas le focus : leurs paramètres ont des boutons.
  const auto byId = [&](ParamId id) -> juce::Component* {
    juce::Component* found = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && found == nullptr && b->boundId() == id) found = &c;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*rig.view);
    return found;
  };
  const auto v2Order = [&](std::vector<juce::Component*>& want) {
    using P = ParamId;
    for (const P id : {P::WtX, P::WtY, P::WtZ, P::WtLevel, P::WtCoarse, P::WtFine, P::FltWtCutoff, P::FltWtRes, P::WtChar, P::DstWt1Type, P::DstWt1Mix, P::DstWt1Out,
                       P::Lfo1Rate, P::Lfo1Shape, P::Lfo1Phase, P::Lfo2Rate, P::Lfo2Shape, P::Lfo2Phase, P::Lfo3Rate, P::Lfo3Shape, P::Lfo3Phase, P::Lfo4Rate, P::Lfo4Shape,
                       P::Lfo4Phase, P::CrossFwd, P::CrossRev, P::CrossMaster})
      want.push_back(byId(id));
    if (auto* mon = rig.part("Monitor panel"))
      for (auto* ch : mon->getChildren())
        if (dynamic_cast<ModeSelector*>(ch) != nullptr) want.push_back(ch);
    for (const P id : {P::FltWtType, P::FltFmType, P::FltGlType, P::RndHoldRate, P::RndSmoothRate, P::ChaosRate, P::DstGl1Type, P::DstGl1Mix, P::DstGl1Out}) want.push_back(byId(id));
    want.push_back(rig.part("FM INDEX"));
    want.push_back(rig.part("FM FDBK"));
    for (const P id : {P::FmCharMaster, P::FltFmCutoff, P::FltFmRes, P::FmFbMode, P::DstFm1Type, P::DstFm1Mix, P::DstFm1Out, P::Op1Ratio, P::Op1Fine, P::Op1Level, P::Op2Ratio,
                       P::Op2Fine, P::Op2Level, P::Op3Ratio, P::Op3Fine, P::Op3Level, P::Op4Ratio, P::Op4Fine, P::Op4Level, P::AmpDelay, P::AmpAttack, P::AmpHold, P::AmpDecay,
                       P::AmpSustain, P::AmpRelease, P::AmpCurve, P::FltGlCutoff, P::FltGlRes, P::Macro1, P::Macro2, P::Macro3, P::Macro4, P::PerfBalance, P::OutGain})
      want.push_back(byId(id));
  };
  int bad = 0, visited = 0;
  std::string first;
  const auto label = [&](juce::Component* c) -> std::string {
    if (c == nullptr) return "(aucun)";
    if (auto* b = dynamic_cast<juce::Button*>(c)) return ("bouton " + b->getButtonText()).toStdString();
    if (auto* bc = dynamic_cast<BoundControl*>(c); bc != nullptr && bc->boundId() != ParamId::Count) return paramSpec(bc->boundId()).stableId;
    return (juce::String(typeid(*c).name()) + " " + c->getTitle()).toStdString();
  };
  for (const auto& d : disps) {
    rig.configure(d.w, d.h, 100, d.insp);
    // ordre visuel attendu
    std::vector<juce::Component*> want;
    {
      auto bar = barParts(*m);
      std::stable_sort(bar.begin(), bar.end(), [](juce::Component* a, juce::Component* b) {
        const bool ra = a->getBottom() <= 47, rb = b->getBottom() <= 47;  // rangée 1 avant rangée 2, puis de gauche à droite
        return ra != rb ? ra : a->getX() < b->getX();
      });
      for (auto* c : bar) want.push_back(c);
      if (v2) {
        v2Order(want);
      } else {
      for (const char* n : {"WT X", "WT Y", "WT Z"}) want.push_back(rig.part(n));
      want.push_back(&rig.probe->perfCore());
      for (const char* n : {"Z CROSS LVL", "X field", "Y field", "Z field", "FM INDEX", "FM FDBK"}) want.push_back(rig.part(n));
      // R2-J : ordre visuel de la nouvelle composition. WIDE et STANDARD : le MONITOR est sous le FM, dans la colonne de
      // droite, avant le bandeau ; COMPACT : le MONITOR ferme le bandeau, après OUT GAIN
      const bool monitorLast = rig.probe->perfLayout().disposition == PerfDisposition::Compact;
      const auto pushMonitor = [&] {
        if (auto* mon = rig.part("Monitor panel"))
          for (auto* ch : mon->getChildren())
            if (dynamic_cast<ModeSelector*>(ch) != nullptr) want.push_back(ch);
      };
      if (!monitorLast) pushMonitor();
      for (const char* n : {"M1", "M2", "M3", "M4", "BALANCE", "OUT GAIN"}) want.push_back(rig.part(n));
      if (monitorLast) pushMonitor();
      }
    }
    want.erase(std::remove_if(want.begin(), want.end(), [](juce::Component* c) { return c == nullptr || !c->isShowing() || !c->isEnabled() || !c->getWantsKeyboardFocus(); }),
               want.end());
    if (want.size() < (v2 ? 70u : 20u)) {
      ++bad;
      if (first.empty()) first = std::string(d.name) + " : ordre attendu trop court";
      continue;
    }
    for (const bool forward : {true, false}) {
      // parcours réel : Tab (ou Maj + Tab) depuis la première commande, jusqu'au retour au départ.
      // R2-F (F-00, AddressSanitizer) : pointeurs gardés en SafePointer. Un libellé éditable crée son champ de saisie
      // en recevant le focus et le détruit au Tab suivant : un pointeur brut sur ce champ devenait pendant (lecture
      // après libération par isParentOf, plus bas). Le parcours et les ordres comparés sont inchangés.
      std::vector<juce::Component::SafePointer<juce::Component>> got;
      auto* start = forward ? want.front() : want.back();
      start->grabKeyboardFocus();
      juce::Component::SafePointer<juce::Component> cur(juce::Component::getCurrentlyFocusedComponent());
      for (int k = 0; k < 400 && cur != nullptr; ++k) {
        got.push_back(cur);
        const juce::Component* before = cur.getComponent();
        cur->moveKeyboardFocusToSibling(forward);
        auto* next = juce::Component::getCurrentlyFocusedComponent();
        if (next == before || next == start) break;
        cur = next;
      }
      auto expect = want;
      if (!forward) std::reverse(expect.begin(), expect.end());
      // les commandes attendues, dans l'ordre où le parcours les rencontre
      std::vector<juce::Component*> seq;
      for (auto& c : got)
        if (c != nullptr && std::find(expect.begin(), expect.end(), c.getComponent()) != expect.end()) seq.push_back(c.getComponent());
      visited += static_cast<int>(seq.size());
      if (seq != expect) {
        ++bad;
        size_t k = 0;
        while (k < seq.size() && k < expect.size() && seq[k] == expect[k]) ++k;
        const std::string msg = std::string(d.name) + (forward ? " Tab" : " Maj+Tab") + " rang " + std::to_string(k + 1) + " : obtenu " + label(k < seq.size() ? seq[k] : nullptr) +
                                ", attendu " + label(k < expect.size() ? expect[k] : nullptr) + " (" + std::to_string(seq.size()) + " / " + std::to_string(expect.size()) + ")";
        tk::info("AX-02 : %s", msg.c_str());
        if (first.empty()) first = msg;
      }
      // Inspector ouvert : ses commandes après celles de la vue (parcours avant)
      if (forward && d.insp) {
        int lastView = -1, firstInsp = -1;
        for (int k = 0; k < static_cast<int>(got.size()); ++k) {
          auto* c = got[static_cast<size_t>(k)].getComponent();
          if (c == nullptr) continue;  // champ de saisie temporaire d'un libellé, détruit pendant le parcours
          if (rig.view->isParentOf(c)) lastView = k;
          if (m->inspector().isParentOf(c) && firstInsp < 0) firstInsp = k;
        }
        if (!(firstInsp > lastView && lastView >= 0)) {
          ++bad;
          if (first.empty()) first = std::string(d.name) + " : Inspector avant la fin de la vue";
        }
      }
    }
  }
  const bool ok = bad == 0 && visited > 0;
  TK_CHECK(ok);
  tk::result("AX-02", ok, "barre et PERFORMANCE, 4 situations (WIDE, STANDARD, COMPACT, Inspector ouvert) x Tab et Maj + Tab : %d commandes parcourues dans l'ordre visuel ; ecarts %d%s%s",
             visited, bad, first.empty() ? "" : " ; premier : ", first.c_str());
  rig.configure(1440, 900, 100, true);
}

// ================================================================ C-07 : monture d'afficheur gardée en image (MOUNT-ID)
// Critère enregistré avant mesure (C-PERFORMANCE/README.md, « C-07 (première partie) »).
void testR2CMountCache() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-07, monture d'afficheur gardee en image]\n");
  using sbd::r2::HudVariant;
  const auto render = [](float scale, juce::Rectangle<int> local, const std::function<void(juce::Graphics&)>& paint) {
    juce::Image img(juce::Image::ARGB, juce::roundToInt(local.getWidth() * scale) + 2, juce::roundToInt(local.getHeight() * scale) + 2, true);
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(scale));
    paint(g);
    return img;
  };
  const auto maxDiff = [](const juce::Image& a, const juce::Image& b, int& pixels) {
    int worst = 0;
    for (int y = 0; y < a.getHeight(); ++y)
      for (int x = 0; x < a.getWidth(); ++x) {
        const auto p = a.getPixelAt(x, y), q = b.getPixelAt(x, y);
        const int d = std::max({std::abs(p.getRed() - q.getRed()), std::abs(p.getGreen() - q.getGreen()), std::abs(p.getBlue() - q.getBlue()), std::abs(p.getAlpha() - q.getAlpha())});
        if (d > 0) ++pixels;
        worst = std::max(worst, d);
      }
    return worst;
  };
  const auto data = [](HudVariant v, int step) {
    sbd::r2::DisplayData d;
    d.demo = false;
    d.title = step == 2 ? "TITLE B" : "PEAK";
    d.source = "final output";
    d.measure = v == HudVariant::Numeric || v == HudVariant::Meter || v == HudVariant::Scope;
    d.value = step == 0 ? "-12.3" : "+1.5";
    d.unit = "dBFS";
    d.alert = step != 0;
    d.peakL = step == 0 ? -12.0f : -3.0f;
    d.peakR = -20.0f;
    d.holdL = d.holdR = -6.0f;
    for (int i = 0; i < 512; ++i) d.samples.push_back(std::sin(static_cast<float>(i) * (step == 0 ? 0.05f : 0.11f)));
    for (int i = 0; i < 256; ++i) d.spectrumDb.push_back(-20.0f - static_cast<float>((i * (step + 3)) % 60));
    d.rows = {{"Drone", step == 0 ? "OFF" : "ACTIVE", 0, step, {}}, {"ARMED", "1", 0, 1, tok::warn}, {"Source", "new instance", 1, -1, {}}};
    return d;
  };
  int cases = 0, exactBad = 0, exactPixels = 0, fracWorst = 0, fracPixels = 0;
  std::string first;
  const HudVariant variants[] = {HudVariant::Scope, HudVariant::Spectrum, HudVariant::Numeric, HudVariant::Meter, HudVariant::Autonomy};
  for (float scale : {1.0f, 2.0f, 1.5f})
    for (int vi = 0; vi <= 5; ++vi) {
      sbd::r2::HudMountCache cache;  // un cache par afficheur, gardé d'une étape à l'autre
      // étapes : données initiales, données changées, titre changé, taille changée
      const juce::Rectangle<int> sizes[4] = {{0, 0, 272, 252}, {0, 0, 272, 252}, {0, 0, 272, 252}, {0, 0, 233, 207}};
      for (int step = 0; step < 4; ++step) {
        const auto local = sizes[step];
        std::function<void(juce::Graphics&, sbd::r2::HudMountCache*)> paint;
        if (vi < 5) {
          const auto v = variants[vi];
          paint = [=](juce::Graphics& g, sbd::r2::HudMountCache* c) {
            const auto d = data(v, std::min(step, 2));
            sbd::r2::paintHud(g, {v, sbd::r2::Domain::Neutral, d, local, false}, c);
          };
        } else {  // monture commune (afficheurs XY et réseau)
          paint = [=](juce::Graphics& g, sbd::r2::HudMountCache* c) {
            sbd::r2::HudMount mt;
            mt.domain = sbd::r2::Domain::Wt;
            mt.title = step >= 2 ? "NETWORK" : "XY";
            mt.source = "bank 1x1";
            mt.natures = {sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
            const auto r = sbd::r2::paintHudMount(g, local, mt, c);
            g.setColour(tok::wt);
            g.fillEllipse(r.getCentreX() - 4.0f + static_cast<float>(step), r.getCentreY() - 4.0f, 8.0f, 8.0f);
          };
        }
        const auto direct = render(scale, local, [&](juce::Graphics& g) { paint(g, nullptr); });
        const auto cached = render(scale, local, [&](juce::Graphics& g) { paint(g, &cache); });
        int px = 0;
        const int worst = maxDiff(direct, cached, px);
        ++cases;
        if (scale == 1.5f) {
          fracWorst = std::max(fracWorst, worst);
          fracPixels += px;
        } else if (worst != 0) {
          ++exactBad;
          exactPixels += px;
          if (first.empty()) first = "variante " + std::to_string(vi) + " echelle " + std::to_string(static_cast<int>(scale)) + " etape " + std::to_string(step);
        }
      }
    }
  const bool ok = cases == 72 && exactBad == 0;
  TK_CHECK(ok);
  tk::result("MOUNT-ID", ok,
             "monture gardee en image contre rendu direct : %d comparaisons (6 montures x 4 etapes : donnees, donnees changees, titre change, taille changee x echelles 1, 2 et 1,5) ; "
             "echelles 1 et 2 : comparaisons differentes %d (%d pixels)%s%s ; echelle 1,5 (information) : ecart maximal par canal %d sur 255, %d pixels touches",
             cases, exactBad, exactPixels, first.empty() ? "" : " premiere ", first.c_str(), fracWorst, fracPixels);
}

// ================================================================ C-07 : montures rendues par l'espace masqué (MOUNT-REL)
void testR2CMountRelease() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-C : C-07, montures rendues par l'espace masque]\n");
  PerfRig rig;
  if (!rig.ok()) {
    tk::result("MOUNT-REL", false, "editeur indisponible");
    return;
  }
  auto* m = rig.m;
  rig.configure(1440, 900, 100, false);
  const auto count = [&](juce::Component& root, int& owners) {
    int held = 0;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* o = dynamic_cast<sbd::r2::HudMountOwner*>(&c)) {
        ++owners;
        held += o->holdsMountCache() ? 1 : 0;
      }
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(root);
    return held;
  };
  const auto shot = [&] { return m->createComponentSnapshot(m->getLocalBounds(), true, 2.0f); };
  const auto before = shot();
  int owners = 0, ownersAfter = 0;
  const int heldShown = count(*rig.view, owners);
  m->showSpace(1);
  m->refreshLayout();
  (void)shot();
  const int heldHidden = count(*rig.view, ownersAfter);
  m->showSpace(0);
  m->refreshLayout();
  const auto after = shot();
  int diff = 0;
  for (int y = 0; y < before.getHeight(); ++y)
    for (int x = 0; x < before.getWidth(); ++x) diff += before.getPixelAt(x, y) != after.getPixelAt(x, y) ? 1 : 0;
  int ownersBack = 0;
  const int heldBack = count(*rig.view, ownersBack);
  // R2-J (INC-02, INC-03) : trois afficheurs à monture dans PERFORMANCE (XY de WAVETABLE, réseau FM, oscilloscope) ; les
  // vues XY et réseau du MONITOR n'existent plus
  const bool ok = owners >= 3 && heldShown >= 3 && heldHidden == 0 && heldBack == heldShown && diff == 0;
  TK_CHECK(ok);
  tk::result("MOUNT-REL", ok, "PERFORMANCE : %d afficheurs a monture, images gardees espace affiche %d, espace masque %d, au retour %d ; pixels differents au retour %d", owners, heldShown,
             heldHidden, heldBack, diff);
  rig.configure(1440, 900, 100, true);
}


// ================================================================ C-07 : repères critiques dans la disposition de production (INT-08)
void testR2CCriticalMarks() {
  PerfRig rig;
  if (!rig.ok() || rig.parts == nullptr) {
    tk::result("INT-08", false, "editeur indisponible");
    tk::result("INT-08-R", false, "editeur indisponible");
    return;
  }
  struct Row {
    std::string name;
    int disp = 0;
    float px = 1.0e9f, requested = 0.0f;
    bool zoomed = true;
  };
  std::vector<Row> rows;
  const auto note = [&rows](const CriticalMark& m, int disp) {
    for (auto& r : rows)
      if (r.name == m.name.toStdString() && r.disp == disp) {
        if (m.px < r.px) {
          r.px = m.px;
          r.requested = m.requested;
        }
        return;
      }
    rows.push_back({m.name.toStdString(), disp, m.px, m.requested, m.zoomed});
  };
  int configs = 0;
  bool seen[3] = {false, false, false};
  const juce::Point<int> sizes[] = {{2560, 1440}, {1920, 1080}, {1440, 900}, {1280, 800}, {1180, 760}, {1080, 700}, {960, 640}};
  for (const auto sz : sizes)
    for (int z : {75, 100, 150})
      for (bool insp : {false, true}) {
        rig.configure(sz.x, sz.y, z, insp);
        // R2-K (K-7, clause déclarée) : la nouvelle vue n'a qu'une disposition, avec défilement sous sa taille minimale
        // (décision du propriétaire) ; toutes ses configurations sont jugées, défilement compris (notées WIDE)
        const int disp = rig.probe != nullptr ? static_cast<int>(rig.probe->perfLayout().disposition) : 0;
        if (disp > 2) continue;  // CONSTRAINED : défilement, hors critère (vue de R2-J)
        seen[disp] = true;
        ++configs;
        for (const auto& m : rig.parts->criticalMarks()) note(m, disp);
        for (const auto& m : rig.m->barCriticalMarks()) note(m, disp);
      }
  rig.configure(1440, 900, 100, false);
  static const char* kDisp[] = {"WIDE", "STANDARD", "COMPACT"};
  int under = 0, reduced = 0;
  std::string firstUnder, firstReduced, csv = "repere,disposition,corps_px_log,zoome,px_ecran_75,corps_demande,verdict\n";
  for (const auto& r : rows) {
    const float screen = r.zoomed ? r.px * 0.75f : r.px;
    const bool ok = screen >= 9.0f - 1.0e-3f;
    const bool red = r.px < r.requested - 1.0e-3f;
    if (!ok) {
      ++under;
      if (firstUnder.empty()) firstUnder = r.name + " " + kDisp[r.disp] + " " + juce::String(screen, 2).toStdString() + " px";
    }
    if (red) {
      ++reduced;
      if (firstReduced.empty()) firstReduced = r.name + " " + kDisp[r.disp];
    }
    csv += r.name + "," + kDisp[r.disp] + "," + juce::String(r.px, 2).toStdString() + "," + (r.zoomed ? "oui" : "non") + "," + juce::String(screen, 2).toStdString() + "," +
           juce::String(r.requested, 2).toStdString() + "," + (ok ? (red ? "PASS (reduit)" : "PASS") : "SOUS 9 PX") + "\n";
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("c07-int08.csv").replaceWithText(juce::String(csv));
  }
  const bool all = rig.probe != nullptr ? (seen[0] && seen[1] && seen[2]) : (seen[0] && configs == 42);  // R2-K : une disposition, 42 configurations
  const bool ok = all && !rows.empty() && under == 0;
  TK_CHECK(ok);
  tk::result("INT-08", ok,
             "reperes critiques mesures dans l'editeur de production : %d configurations (7 tailles x zooms 75, 100, 150 x Inspector), dispositions vues WIDE %d STANDARD %d COMPACT %d ; "
             "%d mesures (repere x disposition) ; sous 9 px ecran a 75 %% : %d%s%s (c07-int08.csv)",
             configs, seen[0], seen[1], seen[2], static_cast<int>(rows.size()), under, firstUnder.empty() ? "" : " ; premier : ", firstUnder.c_str());
  const bool okR = all && reduced == 0;
  TK_CHECK(okR);
  tk::result("INT-08-R", okR, "reperes critiques reduits sous le corps demande par la regle d'ajustement : %d%s%s", reduced, firstReduced.empty() ? "" : " ; premier : ",
             firstReduced.c_str());
}

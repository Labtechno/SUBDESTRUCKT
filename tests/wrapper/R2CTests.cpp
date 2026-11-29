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
#include "ui/MainEditor.h"
#include "ui/PerformanceLayout.h"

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

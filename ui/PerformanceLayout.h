// SUBDESTRUCKT — ARCH-UI-04-R2-C — PT-01 : géométrie des dispositions de PERFORMANCE (composition en miroir PT-06).
// Fonction pure : canvas logique -> disposition et rectangles. Aucun composant, aucun rendu, aucune donnée du moteur.
// PROTOTYPE : rien dans l'interface de production n'appelle encore ce fichier ; le câblage relève de C-03, après la décision
// du propriétaire sur les seuils (OD-04). Les constantes de cellule viennent des gabarits R1 (DesignTokens.h).
//
// Composition (maquette validée, docs/ARCH-UI-04-R2/ART-DIRECTION/PT-06-PERFORMANCE) :
//   WIDE      NEXUS XL ; colonnes WT | Core + CROSS | FM | HUD (moniteur, états) ; bandeau macros, BALANCE, OUTPUT
//   STANDARD  même composition, NEXUS S
//   COMPACT   NEXUS S ; plus de colonne HUD : états sous WT, moniteur sous FM (repliés en indicateur si la place manque) ;
//             les libellés d'axe passent dans la ligne numérique du Core ; BALANCE et OUT GAIN en NEXUS S
//   CONSTRAINED  COMPACT à sa taille minimale, avec défilement
#pragma once
#include <juce_graphics/juce_graphics.h>

#include <algorithm>
#include <array>

#include "DesignTokens.h"

namespace sbd::ui {

enum class PerfDisposition { Wide, Standard, Compact, Constrained };
inline const char* perfDispositionName(PerfDisposition d) {
  static const char* n[] = {"WIDE", "STANDARD", "COMPACT", "CONSTRAINED"};
  return n[static_cast<int>(d)];
}

// seuils de disposition sur le canvas logique (largeur et hauteur minimales de chaque disposition)
struct PerfThresholds {
  int wideW, wideH, standardW, standardH, compactW, compactH;
};
// R2-WORKSPACE-SPEC §2.4 (seuils candidats, calculés pour la composition 0.4.1)
inline constexpr PerfThresholds kPerfThresholdsSpec{1280, 812, 1080, 812, 940, 540};
// proposition PT-01 pour la composition en miroir : plus petit canvas de chaque disposition pour un pad >= 300 px, afficheurs
// visibles (valeurs balayées par le test PT-01, qui vérifie qu'elles restent égales au balayage ; à valider : OD-04)
inline constexpr PerfThresholds kPerfThresholdsMirror{1300, 662, 1108, 626, 814, 552};

inline PerfDisposition perfDisposition(int w, int h, const PerfThresholds& t) {
  if (w >= t.wideW && h >= t.wideH) return PerfDisposition::Wide;
  if (w >= t.standardW && h >= t.standardH) return PerfDisposition::Standard;
  if (w >= t.compactW && h >= t.compactH) return PerfDisposition::Compact;
  return PerfDisposition::Constrained;
}

struct PerfLayout {
  using R = juce::Rectangle<int>;
  PerfDisposition disposition = PerfDisposition::Wide;
  R view;                 // taille de la vue ; plus grande que le canvas = défilement
  bool scroll = false;
  bool xl = false;        // gabarit des commandes majeures : NEXUS XL, sinon NEXUS S
  bool hudColumn = false; // colonne HUD à droite (WIDE, STANDARD)
  bool monitorFolded = false, statesFolded = false;  // repliés en indicateur (WS-P04)
  bool axisLabelsInNumericLine = false;              // COMPACT : libellés d'axe portés par la ligne numérique
  // plaques
  R wt, fm, core, monitor, states, macros, balance, output;
  // contenu
  R wtDisplay, fmDisplay;            // afficheurs ajoutés par PT-06 (vides si la hauteur manque)
  std::array<R, 3> wtKnobs;          // X, Y, WT Z
  std::array<R, 2> fmKnobs;          // FM INDEX, FM FDBK
  R pad, zChannel, yLabel, xLabel, crossStrip;  // Core : plan XY carré, canal Z, libellés, ligne numérique / bandeau CROSS
  std::array<R, 4> macroKnobs, macroNames;
  R balanceControl, outGain, peak;
  int padSide = 0;
};

namespace perfgeo {
inline constexpr int kHead = tok::sectionHead;      // 22
inline constexpr int kG = tok::gap;                 // 8
inline constexpr int kP = tok::pad;                 // 8
inline constexpr int kStripFull = 196;              // bandeau 0.4.1 (PLASMA V et afficheur PEAK complet)
inline constexpr int kStripCompact = kHead + 2 * kP + tok::nexusS.h + 22;  // 156 : NEXUS S + nom de macro
inline constexpr int kHudW = 268;
inline constexpr int kZCol = tok::plasmaV.w + 26;   // 74 : canal Z et marge (contrat Core §3.1)
inline constexpr int kYLabel = 18, kXLabel = 14;
inline constexpr int kCrossStrip = 44, kNumericLine = 24;
inline constexpr int kDisplayMin = 96;              // hauteur minimale d'un afficheur ajouté (sinon omis)
inline constexpr int kMonitorMinW = 180, kMonitorMinH = 120, kStatesMinH = 110, kFoldH = 22;
inline juce::Rectangle<int> content(juce::Rectangle<int> plate) { return plate.reduced(kP).withTrimmedTop(kHead); }
}  // namespace perfgeo

// géométrie d'une disposition donnée pour une taille de vue donnée (CONSTRAINED = géométrie COMPACT)
inline PerfLayout perfLayoutFor(PerfDisposition d, int vw, int vh) {
  using namespace perfgeo;
  using R = juce::Rectangle<int>;
  PerfLayout L;
  L.disposition = d;
  const bool compact = d == PerfDisposition::Compact || d == PerfDisposition::Constrained;
  L.xl = d == PerfDisposition::Wide;
  L.hudColumn = !compact;
  L.axisLabelsInNumericLine = compact;
  L.view = {0, 0, vw, vh};
  const tok::Cell cell = L.xl ? tok::nexusXL : tok::nexusS;
  const int colW = 2 * cell.w + kG + 2 * kP;  // deux commandes côte à côte : 288 (XL) ou 192 (S)

  auto r = L.view.reduced(kG);
  auto strip = r.removeFromBottom(compact ? kStripCompact : kStripFull);
  r.removeFromBottom(kG);
  auto left = r.removeFromLeft(colW);
  r.removeFromLeft(kG);
  R hud;
  if (L.hudColumn) {
    hud = r.removeFromRight(kHudW);
    r.removeFromRight(kG);
  }
  auto right = r.removeFromRight(colW);
  r.removeFromRight(kG);
  L.core = r;

  // ---- colonne WT : [afficheur de position] puis X, Y sur une rangée et WT Z dessous
  const int wtKnobsH = 2 * cell.h + (L.xl ? 0 : kG);
  const int fmKnobsH = cell.h;
  const auto column = [&](R col, int knobsH, R& plate, R& display, R& rest) {
    const int plain = kHead + 2 * kP + knobsH;
    int h = plain;
    if (!compact) h = col.getHeight();  // WIDE / STANDARD : la plaque prend la colonne
    plate = col.removeFromTop(std::min(h, col.getHeight()));
    auto c = content(plate);
    auto knobs = c.removeFromBottom(std::min(knobsH, c.getHeight()));
    if (!compact && c.getHeight() - kG >= kDisplayMin) display = c.withTrimmedBottom(kG);
    rest = col;
    return knobs;
  };
  R restL, restR;
  {
    auto k = column(left, wtKnobsH, L.wt, L.wtDisplay, restL);
    auto row = k.removeFromTop(cell.h);
    L.wtKnobs[0] = row.removeFromLeft(row.getWidth() / 2).withSizeKeepingCentre(cell.w, cell.h);
    L.wtKnobs[1] = row.withSizeKeepingCentre(cell.w, cell.h);
    if (!L.xl) k.removeFromTop(kG);
    L.wtKnobs[2] = k.removeFromTop(cell.h).withSizeKeepingCentre(cell.w, cell.h);
  }
  {  // colonne FM : afficheur du réseau à la hauteur de celui de WT, puis FM INDEX et FM FDBK ; le reste : texte contextuel
    R unused;
    column(right, fmKnobsH, L.fm, unused, restR);
    auto c = content(L.fm);
    if (!L.wtDisplay.isEmpty()) {
      L.fmDisplay = c.removeFromTop(L.wtDisplay.getHeight());
      c.removeFromTop(kG);
    }
    auto row = c.removeFromTop(cell.h);
    L.fmKnobs[0] = row.removeFromLeft(row.getWidth() / 2).withSizeKeepingCentre(cell.w, cell.h);
    L.fmKnobs[1] = row.withSizeKeepingCentre(cell.w, cell.h);
  }

  // ---- HUD : colonne (moniteur 58 %, états) ou, en COMPACT, sous les colonnes (états sous WT, moniteur sous FM)
  const auto place = [](R area, int minW, int minH, R& out, bool& folded) {
    if (area.getWidth() >= minW && area.getHeight() >= minH) {
      out = area;
      folded = false;
    } else {
      out = area.removeFromTop(std::min(kFoldH, std::max(0, area.getHeight())));
      folded = true;
    }
  };
  if (L.hudColumn) {
    L.monitor = hud.removeFromTop(hud.getHeight() * 58 / 100);
    hud.removeFromTop(kG);
    L.states = hud;
  } else {
    restL.removeFromTop(kG);
    restR.removeFromTop(kG);
    place(restL, kMonitorMinW, kStatesMinH, L.states, L.statesFolded);
    place(restR, kMonitorMinW, kMonitorMinH, L.monitor, L.monitorFolded);
  }

  // ---- Core : plan XY carré, canal Z à droite, libellés d'axe, bandeau CROSS (ligne numérique en COMPACT)
  {
    auto c = content(L.core);
    L.crossStrip = c.removeFromBottom(compact ? kNumericLine : kCrossStrip);
    // COMPACT : la ligne numérique prend la largeur de la plaque (marge de 2 px) ; au plus petit canvas, les trois libellés
    // d'axe validés et leurs fenêtres de valeur ont besoin de cette largeur (mesure macOS, run 37)
    if (compact) L.crossStrip = L.crossStrip.expanded(kP - 2, 0);
    c.removeFromBottom(6);
    if (!compact) {
      L.xLabel = c.removeFromBottom(kXLabel);
      L.yLabel = c.removeFromLeft(kYLabel);
    }
    L.zChannel = c.removeFromRight(kZCol).withTrimmedBottom(4);  // cellule du PLASMA V (canal et sérigraphie : 74 px, contrat Core §3.1)
    c = c.withTrimmedBottom(4).withTrimmedRight(kP);
    L.padSide = std::max(0, std::min(c.getWidth(), c.getHeight()));
    L.pad = c.withSizeKeepingCentre(L.padSide, L.padSide);
    if (!compact) L.xLabel = L.xLabel.withX(L.pad.getX()).withWidth(L.padSide).withY(L.pad.getBottom() + 2);  // contre l'axe (CORE-03)
  }

  // ---- bandeau : macros, BALANCE, OUTPUT
  {
    const int macroCellW = tok::nexusS.w + (compact ? kG : 26);
    L.macros = strip.removeFromLeft(4 * macroCellW + 2 * kP);
    auto c = content(L.macros);
    const int w = c.getWidth() / 4;
    for (int k = 0; k < 4; ++k) {
      auto cellR = c.removeFromLeft(w);
      L.macroNames[static_cast<size_t>(k)] = cellR.removeFromBottom(22).reduced(4, 1);
      L.macroKnobs[static_cast<size_t>(k)] = cellR.withSizeKeepingCentre(tok::nexusS.w, std::min(cellR.getHeight(), tok::nexusS.h));
    }
    strip.removeFromLeft(kG);
    if (compact) {  // BALANCE et OUT GAIN en NEXUS S (R2-WORKSPACE-SPEC §2.3), crête en lecture compacte
      L.balance = strip.removeFromLeft(tok::nexusS.w + 2 * kP);
      L.balanceControl = content(L.balance).withSizeKeepingCentre(tok::nexusS.w, tok::nexusS.h);
      strip.removeFromLeft(kG);
      L.output = strip;
      auto o = content(L.output);
      L.outGain = o.removeFromLeft(tok::nexusS.w).withSizeKeepingCentre(tok::nexusS.w, tok::nexusS.h);
      L.peak = o.withTrimmedLeft(kG);
    } else {
      L.output = strip.removeFromRight(250);
      strip.removeFromRight(kG);
      L.balance = strip;
      L.balanceControl = content(L.balance).removeFromTop(48);  // PLASMA H R1 : hauteur 44 au moins, largeur de la cellule
      auto o = content(L.output);
      L.outGain = o.removeFromLeft(96).withSizeKeepingCentre(tok::plasmaV.w, std::min(o.getHeight(), tok::plasmaV.h));
      L.peak = o;
    }
  }
  return L;
}

inline PerfLayout computePerfLayout(int canvasW, int canvasH, const PerfThresholds& t = kPerfThresholdsMirror) {
  const auto d = perfDisposition(canvasW, canvasH, t);
  int vw = canvasW, vh = canvasH;
  if (d == PerfDisposition::Constrained) {  // COMPACT à sa taille minimale, défilement
    vw = std::max(vw, t.compactW);
    vh = std::max(vh, t.compactH);
  }
  auto L = perfLayoutFor(d, vw, vh);
  L.scroll = vw > canvasW || vh > canvasH;
  return L;
}

}  // namespace sbd::ui

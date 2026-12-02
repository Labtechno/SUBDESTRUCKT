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
// seuils de la composition R2-J : plus petit canvas de STANDARD et de COMPACT pour un pad >= 300 px, afficheurs visibles
// (valeurs balayées par le test PT-01, qui vérifie qu'elles restent égales au balayage). WIDE et STANDARD ont la même
// composition depuis R2-J (NEXUS S partout) : le seuil WIDE est gardé par convention, il ne change plus la disposition.
inline constexpr PerfThresholds kPerfThresholdsMirror{1300, 662, 940, 564, 814, 530};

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
  R balanceControl, outGain, peak;   // peak : vide depuis R2-J (INC-12 : PEAK reste dans la barre du haut)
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
inline constexpr int kStrip = kHead + 2 * kP + tok::nexusS.h;  // 134 : bandeau R2-J (NEXUS S, nom de macro dans la sérigraphie)
inline constexpr int kLeftExtra = 108;                          // élargissement possible de la colonne WT (192 à 300)
inline constexpr int kRightMinW = 300, kRightMaxW = 520;       // colonne de droite (réseau FM, MONITOR) en WIDE / STANDARD
inline juce::Rectangle<int> content(juce::Rectangle<int> plate) { return plate.reduced(kP).withTrimmedTop(kHead); }
}  // namespace perfgeo

// géométrie d'une disposition donnée pour une taille de vue donnée (CONSTRAINED = géométrie COMPACT).
// R2-J (étape 2 du plan de la recette, décisions du propriétaire du 2026-12-01) :
//   - NEXUS S partout (INC-08) ; plus de plaque AUTONOMOUS STATES (INC-09) ; OUTPUT = OUT GAIN seul (INC-12) ;
//   - macros compactes, un seul nom (INC-07) ; BALANCE réduite, sa place rendue au réseau FM (INC-06) ;
//   - WIDE / STANDARD : colonne de droite sur toute la hauteur (réseau FM agrandi, FM INDEX et FM FDBK, puis MONITOR) ;
//     le bandeau (macros, BALANCE, OUTPUT) ne passe plus que sous WT et le Core ;
//   - COMPACT : colonnes WT | Core | FM ; bandeau sur toute la largeur, MONITOR à sa droite.
inline PerfLayout perfLayoutFor(PerfDisposition d, int vw, int vh) {
  using namespace perfgeo;
  using R = juce::Rectangle<int>;
  PerfLayout L;
  L.disposition = d;
  const bool compact = d == PerfDisposition::Compact || d == PerfDisposition::Constrained;
  L.xl = false;
  L.hudColumn = !compact;
  L.axisLabelsInNumericLine = compact;
  L.view = {0, 0, vw, vh};
  const tok::Cell cell = tok::nexusS;
  const int colW = 2 * cell.w + kG + 2 * kP;  // deux commandes côte à côte : 192

  auto r = L.view.reduced(kG);
  R rightCol;
  int leftW = colW;
  if (!compact) {  // le Core garde la largeur d'un plan carré à cette hauteur ; la colonne de droite prend le reste (bornée)
    const int coreH = r.getHeight() - kStrip - kG;
    const int side = std::max(0, coreH - (kHead + 2 * kP + kCrossStrip + 6 + kXLabel + 4));
    const int coreNeed = side + kZCol + kYLabel + kP + 2 * kP;
    // largeur libre une fois le Core servi : d'abord la colonne de droite à son minimum, puis la colonne WT (afficheur XY
    // pilotable plus large et plus carré : retouche du propriétaire du 2026-12-02), puis la colonne de droite jusqu'à son
    // maximum ; le reste revient au Core
    const int spare = r.getWidth() - colW - coreNeed - 2 * kG;
    leftW += std::clamp(spare - kRightMinW, 0, kLeftExtra);
    const int wr = std::clamp(spare - (leftW - colW), kRightMinW, kRightMaxW);
    rightCol = r.removeFromRight(wr);
    r.removeFromRight(kG);
  }
  auto strip = r.removeFromBottom(kStrip);
  r.removeFromBottom(kG);
  auto left = r.removeFromLeft(leftW);
  r.removeFromLeft(kG);
  if (compact) {
    rightCol = r.removeFromRight(colW);
    r.removeFromRight(kG);
  }
  L.core = r;

  // ---- plaque de colonne : commandes en bas, afficheur au-dessus s'il a la hauteur
  const auto column = [&](R plate, int knobsH, R& display) {
    auto c = content(plate);
    auto knobs = c.removeFromBottom(std::min(knobsH, c.getHeight()));
    if (c.getHeight() - kG >= kDisplayMin) display = c.withTrimmedBottom(kG);
    return knobs;
  };
  {  // WT : afficheur XY, puis X et Y sur une rangée, WT Z dessous
    L.wt = left;
    auto k = column(L.wt, 2 * cell.h + kG, L.wtDisplay);
    auto row = k.removeFromTop(cell.h);
    L.wtKnobs[0] = row.removeFromLeft(row.getWidth() / 2).withSizeKeepingCentre(cell.w, cell.h);
    L.wtKnobs[1] = row.withSizeKeepingCentre(cell.w, cell.h);
    k.removeFromTop(kG);
    L.wtKnobs[2] = k.removeFromTop(cell.h).withSizeKeepingCentre(cell.w, cell.h);
  }
  {  // FM : réseau, puis FM INDEX et FM FDBK ; WIDE / STANDARD : MONITOR sous la plaque FM
    L.fm = rightCol;
    if (!compact) {
      const int mh = std::clamp(rightCol.getHeight() * 30 / 100, kMonitorMinH + kHead + 2 * kP + 30, 250);
      L.monitor = L.fm.removeFromBottom(mh);
      L.fm.removeFromBottom(kG);
    }
    auto row = column(L.fm, cell.h, L.fmDisplay);
    const int half = std::min(row.getWidth() / 2, cell.w + 3 * kG);  // les deux commandes restent groupées au centre
    row = row.withSizeKeepingCentre(2 * half, row.getHeight());
    L.fmKnobs[0] = row.removeFromLeft(half).withSizeKeepingCentre(cell.w, cell.h);
    L.fmKnobs[1] = row.withSizeKeepingCentre(cell.w, cell.h);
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

  // ---- bandeau : macros (un seul nom, dans la sérigraphie de la commande), BALANCE et OUTPUT réduits à leur commande
  // (retouche du propriétaire du 2026-12-02 : la place de BALANCE va aux macros) ; COMPACT : MONITOR à droite
  {
    const int knobPlate = cell.w + 2 * kP;
    if (compact) {
      L.macros = strip.removeFromLeft(4 * (cell.w + kG) + 2 * kP);
      strip.removeFromLeft(kG);
      L.balance = strip.removeFromLeft(knobPlate);
      strip.removeFromLeft(kG);
      L.output = strip.removeFromLeft(knobPlate);
      strip.removeFromLeft(kG);
      if (strip.getWidth() >= kMonitorMinW) L.monitor = strip;  // sinon : pas de moniteur à cette taille (PEAK reste dans la barre)
      else L.monitorFolded = true;
    } else {
      L.output = strip.removeFromRight(knobPlate);
      strip.removeFromRight(kG);
      L.balance = strip.removeFromRight(knobPlate);
      strip.removeFromRight(kG);
      L.macros = strip;
    }
    auto c = content(L.macros);
    const int w = c.getWidth() / 4;
    for (int k = 0; k < 4; ++k) {
      auto cellR = c.removeFromLeft(w);
      L.macroKnobs[static_cast<size_t>(k)] = cellR.withSizeKeepingCentre(cell.w, std::min(cellR.getHeight(), cell.h));
    }
    L.balanceControl = content(L.balance).withSizeKeepingCentre(cell.w, cell.h);
    L.outGain = content(L.output).withSizeKeepingCentre(cell.w, cell.h);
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

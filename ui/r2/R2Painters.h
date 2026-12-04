// SUBDESTRUCKT — ARCH-UI-04-R2-B2 — peintres R1 partagés (TB2-02) : NEXUS Hybrid, PLASMA CHANNEL, NEURAL CELL Machined
// Titanium (PANIC compris), SYNAPTIC Machined Track. Consommés par le plugin et par le Component Lab.
//
// Contrat (B2-00-ADDENDUM.md §6) : un peintre reçoit une VUE (valeurs, textes, états visuels) et une géométrie, et dessine.
// Il n'écrit aucun paramètre, n'ouvre aucun geste hôte, ne lit ni l'automation ni le DSP, et ne garde aucun état mutable
// partagé entre instances. Les gestionnaires d'événements restent propres à chaque consommateur. Les fonctions de
// géométrie (zone de manipulation, zone de valeur, canal, segments) sont publiques pour que le rendu et les interactions
// d'un consommateur utilisent la même définition (DB2-08).
#pragma once
#include <optional>
#include <vector>

#include "ui/r2/R2Style.h"

namespace sbd::r2 {

// ---------------------------------------------------------------- NEXUS Hybrid (LAB-A01, gelé)
enum class NexusSize { XL, S, Micro };

struct NexusView {
  NexusSize size = NexusSize::S;
  Domain domain = Domain::Neutral;
  juce::String label;          // sérigraphie
  float labelPx = 0.0f;        // 0 = corps de la famille
  float norm = 0.0f;           // valeur Base normalisée
  std::optional<float> effective;  // valeur Effective normalisée, présente seulement si la destination est modulée
  bool bipolar = false;
  float zeroNorm = 0.5f;  // position normalisée du zéro d'un paramètre bipolaire (0,5 si la plage est symétrique)
  std::vector<float> routeDepths;  // profondeurs signées des routes vers la destination (au plus quatre marques, puis +n)
  juce::String valueText;      // valeur Base formatée avec unité
  bool inactive = false, entry = false, disabled = false, hover = false, focus = false, pressed = false;
  // R2-K (décision du propriétaire du 2026-12-02, niveau B) : arc de valeur épais dans la couleur de la zone ; corps, bord
  // et index inchangés. Faux par défaut : le rendu R1 de référence ne change pas hors de la nouvelle PERFORMANCE.
  bool vividArc = false;
  // R2-K (décision du propriétaire du 2026-12-02) : état inactif marqué par le seul capuchon rouge du bouton, sans hachures
  // ni mot. Faux par défaut : le marquage R1 (hachures et mention) reste celui du reste du plugin et du laboratoire.
  bool inactiveRedCap = false;
  // mise en page du libellé déjà calculée par le consommateur (même règle : nexusLabelLayout) ; 0 : calculée par le peintre
  int labelLines = 0;   // 1 ou 2
  int labelSplit = -1;  // fittedSplit (si labelLines != 0)
  juce::String inactiveText = "INACTIVE";  // marqueur d'état inactif (nomenclature : la production garde son texte jusqu'à B2-04)
  // R2-O (O-1, maquette validée le 2026-12-03, variante A) : anneaux de profondeur, un par liaison vers ce paramètre, dans
  // l'ordre de la matrice : extrémité normalisée (Base + profondeur x échelle de modulation, bornée) et couleur de la
  // source ; trois dessinés au plus, puis « +n ». Dessinés seulement si modRings, à la place des marques de route ; faux
  // par défaut : rendu R1 inchangé hors du lot.
  // O-1i (gestes de Serum) : course de la liaison, loNorm à hiNorm (négatifs : de la Base à toNorm, rendu d'O-1) ; le
  // point reste à toNorm (valeur atteinte, source au maximum)
  struct Ring {
    float toNorm = 0.0f;
    juce::Colour colour;
    float loNorm = -1.0f, hiNorm = -1.0f;
  };
  std::vector<Ring> rings;
  bool modRings = false;
  int heldRing = -1;  // anneau tiré (O-1b) : dessiné plus épais, l'extrémité suit la souris (aperçu)
  // Q-8 (décision du propriétaire du 2026-12-04) : nom sous le bouton, au-dessus de la valeur, bouton remonté pour que
  // trois anneaux espacés tiennent au-dessus. Faux par défaut : le rendu R1 (nom en haut) ne change pas hors du produit.
  bool labelBelow = false;
};

// R2-O (O-1) : géométrie de l'anneau k (0 à 2) d'un NEXUS dont la zone du bouton est knobArea (nexusKnobAreaLines) ;
// même définition pour le rendu et la prise à la souris (DB2-08)
struct NexusRingGeo {
  juce::Point<float> centre;
  float radius = 0.0f, thickness = 0.0f, dot = 0.0f;
};
constexpr int kNexusRingsShown = 3;
NexusRingGeo nexusRingGeo(juce::Rectangle<float> knobArea, NexusSize size, int k);

float nexusAngle(float norm);
float nexusFamilyLabelPx(NexusSize size);  // corps de sérigraphie de la famille (XL 12,5 gras, S 11, Micro 10)
float nexusValuePx(NexusSize size);        // corps de la valeur (XL 14, S 11, Micro 10)
juce::Rectangle<float> nexusValueArea(juce::Rectangle<int> localBounds, NexusSize size);
juce::Rectangle<float> nexusKnobArea(juce::Rectangle<int> localBounds, NexusSize size, const juce::String& label, float labelPx);
juce::Rectangle<float> nexusKnobAreaLines(juce::Rectangle<int> localBounds, NexusSize size, bool twoLabelLines, float labelPx, bool labelBelow = false);
// cadre du nom (Q-8 : sous le bouton si labelBelow, sinon en haut comme en R1)
juce::Rectangle<float> nexusLabelArea(juce::Rectangle<int> localBounds, NexusSize size, bool twoLabelLines, float labelPx, bool labelBelow);
float nexusRingOuter(NexusSize size);
juce::Rectangle<float> nexusPlusArea(juce::Rectangle<float> labelArea);  // Q-8 : « +n » au bout de la ligne du nom  // Q-8 : rayon extérieur du troisième anneau, point compris, au-delà de l'arc
// Q-8 (MO-RING-GAP-01) : géométrie dessinée du bouton (centre, rayon de l'arc, bord extérieur de l'arc, rayon du disque)
struct NexusKnobGeo {
  juce::Point<float> centre;
  float arcR = 0.0f, arcOuter = 0.0f, faceR = 0.0f;
};
NexusKnobGeo nexusKnobGeo(juce::Rectangle<float> knobArea, NexusSize size, bool vividArc);
// mise en page du libellé selon la règle du peintre : lines = 1 ou 2 (hauteur de la sérigraphie), split = fittedSplit
void nexusLabelLayout(juce::Rectangle<int> localBounds, NexusSize size, const juce::String& label, float labelPx, int& lines, int& split);
juce::String nexusShownValue(const NexusView& v, bool pressed);  // texte de la fenêtre (« OFF » si capuchon rouge)
void paintNexus(juce::Graphics& g, juce::Rectangle<int> localBounds, const NexusView& v);

// ---------------------------------------------------------------- VALUE FIELD (R2-C, PROPOSÉ : validation du propriétaire sur capture avant intégration). Fenêtre de valeur du NEXUS
// seule, avec son libellé : saisie compacte d'un paramètre continu là où un NEXUS ne tient pas (ligne numérique du Core,
// contrat Core §3.1). Deux mises en page selon la hauteur : LINE (< 38 px : libellé à gauche, fenêtre à droite) et STACK
// (libellé au-dessus). Base seulement ; un losange Effective signale une destination modulée.
struct FieldView {
  Domain domain = Domain::Neutral;
  juce::String label, valueText;
  float labelPx = 0.0f;  // 0 = corps des libellés ; repère critique : tok2::fontCritical (OD-06)
  bool modulated = false;
  bool entry = false, disabled = false, hover = false, focus = false, pressed = false;
};
bool fieldStacked(juce::Rectangle<int> localBounds);
juce::Rectangle<float> fieldValueArea(juce::Rectangle<int> localBounds);
juce::Rectangle<float> fieldLabelArea(juce::Rectangle<int> localBounds);
float fieldMinWidth(const juce::String& label, bool stacked, float labelPx = 0.0f);  // largeur sans troncature du libellé
void paintField(juce::Graphics& g, juce::Rectangle<int> localBounds, const FieldView& v);

// ---------------------------------------------------------------- PLASMA CHANNEL (LAB-A05, LAB-A07.2)
enum class PlasmaOrientation { Vertical, Horizontal };

// corps des libellés de la NEURAL CELL (valeurs utilisées par le peintre ; INT-08)
constexpr float kCellLabelPx = tok2::fontLabel, kCellStatePx = 9.5f, kCellDangerLabelPx = tok2::fontCritical + 1.0f;

struct PlasmaView {
  PlasmaOrientation orientation = PlasmaOrientation::Vertical;
  Domain domain = Domain::Neutral;
  juce::String label;
  float labelPx = 0.0f;  // 0 = corps des libellés ; repère critique : tok2::fontCritical (OD-06)
  juce::StringArray graduations;  // du minimum au maximum, réparties régulièrement
  bool compact = false;           // gabarit vertical COMPACT (choisi par le consommateur, CE-B2-02)
  float norm = 0.0f;
  std::optional<float> effective;
  bool bipolar = false;
  float zeroNorm = 0.5f;  // position normalisée du zéro d'un paramètre bipolaire
  juce::String valueText;
  bool disabled = false, hover = false, focus = false, pressed = false;
};

juce::Rectangle<float> plasmaSlot(juce::Rectangle<int> localBounds, PlasmaOrientation o, bool compact);  // canal (zone de manipulation)
juce::Point<float> plasmaPosOf(juce::Rectangle<float> slot, PlasmaOrientation o, float norm);
void paintPlasma(juce::Graphics& g, juce::Rectangle<int> localBounds, const PlasmaView& v);

// ---------------------------------------------------------------- NEURAL CELL Machined Titanium (LAB-A02), PANIC (LAB-A07.1)
enum class CellKind { Action, Toggle, Arm, Select, Safety };
enum class CellArm { Off, Armed, Active, Denied };
enum class CellIcon { Pulse, Capture, Authorize, None };

struct CellView {
  CellKind kind = CellKind::Action;
  Domain domain = Domain::Neutral;
  juce::String label;      // vide : touche dessinée sans libellé (mesure de contraste sur la surface rendue)
  juce::String stateText;  // OFF, ON, ARMED, ACTIVE, DENIED, — (texte d'état, jamais la couleur seule)
  CellArm arm = CellArm::Off;
  CellIcon icon = CellIcon::None;
  bool on = false;        // bascule
  bool selected = false;  // sélection exclusive
  bool disabled = false, hover = false, focus = false, pressed = false;
};

void paintCellIcon(juce::Graphics& g, CellIcon icon, juce::Rectangle<float> r, juce::Colour c);
void paintCell(juce::Graphics& g, juce::Rectangle<int> localBounds, const CellView& v);

// ---------------------------------------------------------------- SYNAPTIC Machined Track (LAB-A03)
enum class TrackMode { Segments, List, Tabs };

struct TrackView {
  TrackMode mode = TrackMode::Segments;
  Domain domain = Domain::Neutral;
  juce::String label;  // légende (segments et liste) ; vide pour les onglets
  juce::StringArray options;
  int index = 0;
  int hover = -1;  // segment survolé (-1 : aucun)
  bool disabled = false, focus = false;
  // R2-C (C-03, proposé) : segments de largeur proportionnelle au libellé (la place restante est répartie à parts égales),
  // pour une piste étroite où un libellé long ne tient pas dans un segment de largeur égale. false : segments égaux (R1).
  bool fitted = false;
};

juce::Rectangle<float> trackArea(juce::Rectangle<int> localBounds, TrackMode mode, bool hasLabel);
juce::Rectangle<float> trackSegment(juce::Rectangle<int> localBounds, const TrackView& v, int k);
void paintTrack(juce::Graphics& g, juce::Rectangle<int> localBounds, const TrackView& v);

}  // namespace sbd::r2

// SUBDESTRUCKT — ARCH-UI-04-R2-B2 — Cybernetic HUD R1 (LAB-A04) : données d'afficheur et peintre partagé des neuf variantes.
// Contrat : aucune donnée inventée ; chaque afficheur nomme sa source ; la nature de chaque donnée est signalée (BASE, EFF,
// MEAS, INDICATIVE, STATE) ; DEMO DATA seulement dans le laboratoire (demo = false en production, obligatoire). Le peintre
// n'écrit rien, n'anime rien et ne lit aucune télémétrie : le consommateur fournit des données publiées.
#pragma once
#include <array>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

#include "ui/r2/R2Style.h"

namespace sbd::r2 {

struct DisplayData {
  bool demo = true;
  bool measure = false;  // la valeur numérique est une MESURE (ex. crête) et non un paramètre BASE / EFF
  bool alert = false;    // lecture compacte d'une mesure au-delà de 0 dBFS (CD-05 : rouge seulement dans ce cas)
  bool held = false;     // R2-I (INC-10) : la valeur numérique est une crête tenue par l'interface (mention HOLD)
  juce::String title, source;  // titre (principal) et source de la donnée (secondaire, obligatoire)
  // valeur numérique (R1 : échelle instrumentale avec repères BASE et EFF)
  juce::String value, unit, secondary, effText, minText, maxText;
  float baseNorm = -1.0f, effNorm = -1.0f;
  // oscilloscope (-1..1) et spectre (dB, bins linéaires de 0 à fs/2 du signal décimé)
  std::vector<float> samples, spectrumDb;
  float decimatedRate = 22050.0f;  // fs hôte / 2 (une valeur sur deux) ; 0 : inconnue (aucune bande ni graduation de fréquence)
  bool fixedFreqAxis = false;       // Q-3 (SPEC-AX-01) : moniteur du produit, axe 20 Hz – 20 kHz quelle que soit la fréquence
  juce::String unavailable;        // B2-06 : mesure indisponible (texte affiché à la place de la trace ; vide : mesure courante)
  // wavetable
  std::vector<std::vector<float>> frames;
  float posBase = 0.0f;
  std::optional<float> posEffective;
  // courbe de modulation (points normalisés)
  std::vector<juce::Point<float>> curve;
  float curveInput = -1.0f;  // < 0 : pas de marqueur d'entrée
  // enveloppe : DLY, ATK, HOLD, DEC, SUS (niveau 0..1), REL (durées relatives)
  std::array<float, 6> env{0.05f, 0.2f, 0.1f, 0.3f, 0.6f, 0.4f};
  std::optional<float> envLevel;  // niveau instantané : publié seulement pour AMP
  // crête (dBFS) et maintien
  float peakL = -120.0f, peakR = -120.0f, holdL = -120.0f, holdR = -120.0f;
  // lignes d'état et de diagnostic : niveau 0 = principal, 1 = secondaire ; témoin 0/1/2 (éteint, anneau, plein)
  struct Row {
    juce::String key, value;
    int level = 0, led = -1;
    juce::Colour colour;
  };
  std::vector<Row> rows;
};

enum class HudVariant { Numeric, Scope, Spectrum, Wavetable, ModCurve, Envelope, Meter, Autonomy, Diagnostic };

struct HudView {
  HudVariant variant;
  Domain domain;
  const DisplayData& data;
  juce::Rectangle<int> local;  // bornes locales du composant
  bool flat = false;           // DB2-12 option B : cadre 0.4.1 plat (panneaux pleine page ENG-0, ENG-3, ENG-8, jusqu'à R2-E)
  bool day = false;            // DA-05 : verre fumé clair
};

// Monture gardée en image (R2-C, C-07, GC-01). La monture d'un afficheur (verre, encadrement, en-tête, pastilles, pied
// SRC) ne dépend pas des données ; elle coûte plus cher à peindre que le contenu. Le composant garde un HudMountCache et
// le passe au peintre : la monture n'est recalculée que si sa description, sa taille ou l'échelle du contexte changent.
// Sans cache (nullptr), le peintre dessine directement : même rendu.
// Composant qui garde une monture en image : l'éditeur lui fait rendre cette mémoire quand son espace est masqué.
struct HudMountOwner {
  virtual ~HudMountOwner() = default;
  virtual void releaseMountCache() = 0;
  virtual bool holdsMountCache() const = 0;
};

class HudMountCache {
 public:
  juce::Rectangle<float> paint(juce::Graphics& g, juce::Rectangle<int> local, const juce::String& key,
                               const std::function<juce::Rectangle<float>(juce::Graphics&)>& draw);
  void release() {  // rend la mémoire de l'image (afficheur masqué) ; elle sera recalculée au prochain rendu
    image_ = {};
    key_.clear();
  }
  bool holdsImage() const { return image_.isValid(); }

 private:
  juce::Image image_;
  juce::String key_;
  juce::Rectangle<int> local_;
  juce::Rectangle<float> content_;
  float scale_ = 0.0f;
};

void paintHud(juce::Graphics& g, const HudView& v, HudMountCache* mount = nullptr);
// Afficheur de barre (variante Numeric de moins de 70 px de haut) : largeur de la zone de la valeur, celle du peintre
// (R2-C, C-04 : vérification que les lectures extrêmes tiennent)
// corps des repères critiques portés par les afficheurs de barre (OD-06, INT-08) : valeurs utilisées par le peintre
constexpr float kHudBarTitlePx = 9.5f, kHudBarValuePx = 17.0f;        // afficheur Numeric de barre (PEAK)
constexpr float kHudRowKeyPx = 9.5f, kHudRowPrimaryValuePx = 11.0f;   // ligne principale d'un afficheur à lignes (état d'autonomie)
float hudBarValueWidth(juce::Rectangle<int> local, const DisplayData& d);
// R2-I (INC-10) : afficheur de barre d'une crête tenue : places du titre (« PEAK ») et de la mention « HOLD », l'une
// au-dessus de l'autre dans la zone du titre (la zone de la valeur est inchangée)
std::pair<juce::Rectangle<float>, juce::Rectangle<float>> hudBarTitleLines(juce::Rectangle<int> local);

// ---- lignes d'état et de diagnostic (variantes Autonomy et Diagnostic) : géométrie partagée par le peintre et par les
// composants (invalidation ligne par ligne, indicateur de lignes masquées). R2-C (C-03, proposé) : sous kHudRowsCompactH de
// haut, l'afficheur n'a ni en-tête ni pied (le titre est porté par la plaque, la source par l'infobulle) ; dans tous les
// cas, seules les lignes qui tiennent sont dessinées : les lignes secondaires (niveau 1) cèdent d'abord la place, et un
// indicateur « +N » signale les lignes masquées. Quand toutes les lignes tiennent, le rendu R1 est inchangé.
inline constexpr float kHudRowsCompactH = 112.0f;
struct HudRowsLayout {
  juce::Rectangle<float> area;  // zone des lignes
  float rowH = 15.0f;
  std::vector<size_t> shown;    // indices des lignes dessinées, dans l'ordre
  int hidden = 0;               // lignes masquées faute de hauteur
  bool compact = false;         // sans en-tête ni pied
};
HudRowsLayout hudRowsLayout(juce::Rectangle<int> local, const DisplayData& d);
// R2-E (E-07, EC-45) : largeur de la colonne des clés appliquée par le peintre (une seule règle, lue aussi par les tests)
float hudRowsKeyColumn(const DisplayData& d, const HudRowsLayout& rl);
// R2-E (E-07b, EC-46) : place du titre d'en-tête (afficheurs à monture) : largeur libre à gauche des pastilles, largeur demandée
struct HudTitleFit {
  bool present = false;
  float available = 0.0f, needed = 0.0f;
};
struct HudView;
HudTitleFit hudTitleFit(const HudView& hv);

// ---- monture commune (DB2-05) : verre, encadrement, onglet du domaine, titre, nature des données, rails, source
enum class HudNature { Base, Eff, Meas, Indicative, State, Lvl };
struct HudMount {
  Domain domain = Domain::Neutral;
  juce::String title, source;
  std::vector<HudNature> natures;
  bool demo = false;
  bool primary = false;
  bool flat = false;  // DB2-12 option B : cadre 0.4.1 plat (panneaux pleine page ENG-0, ENG-3, ENG-8, jusqu'à R2-E)
  bool day = false;
};
// monture complète (en-tête, rails, pied SRC) ; renvoie la zone de contenu (mêmes marges que les variantes du peintre)
juce::Rectangle<float> paintHudMount(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m, HudMountCache* mount = nullptr);
// R2-I (INC-04) : zone de contenu que paintHudMount renvoie pour ces bornes, sans rien dessiner (disposition calculée
// hors du rendu, lue aussi par les tests)
juce::Rectangle<float> hudMountContent(juce::Rectangle<int> local);
// Q-6 (SPEC-DB-01) : graduations en dB du spectre à axe fixe (r : zone passée au dessin, colonne des graduations comprise)
struct SpectrumDbLabel {
  float db;
  juce::Rectangle<float> box;
};
std::vector<SpectrumDbLabel> spectrumDbLabels(juce::Rectangle<float> r);
// monture à géométrie conservée, pour les éditeurs et afficheurs existants : verre et encadrement, titre et nature dans la
// bande d'en-tête de 14 px du contenu 0.4.1, source alignée à droite ; aucune zone de contenu réduite
// R2-D (D-07, EC-42) : même image gardée que paintHudMount (cadre plat : toujours peint directement)
void paintHudBezel(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m, HudMountCache* mount = nullptr);

}  // namespace sbd::r2

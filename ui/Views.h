// SUBDESTRUCKT — UI — vues des trois espaces (ARCH-UI-04) sur un état unique.
//   PERFORMANCE   : WT X/Y/Z, deux commandes FM contextuelles (paramètres existants), SYMBIOTIC CORE (X = cross.fwd,
//                   Y = cross.rev, Z = cross.master, alternative numérique complète), macros, balance, sortie, mètres,
//                   états autonomes, moniteur réel.
//   SOUND DESIGN  : MOTEURS (WT | CROSS central | FM), TRAITEMENTS (chaînes WT, FM, Global : filtre Pre/Post + deux
//                   emplacements Destruction, contextuels à l'algorithme), MODULATION (5 enveloppes, 4 LFO, aléatoire,
//                   chaos, suiveurs).
//   ENGINEERING   : FM Network, Cross Network, matrice globale, Bank Laboratory, Voice/Tuning, Presets/State,
//                   Randomize/Mutate/Evolve, MIDI Learn, Diagnostics, Captures/Assets.
// Naviguer (espaces, onglets, sous-contextes) ne modifie jamais l'état sonore ; les valeurs inactives sont conservées
// (une commande masquée n'efface rien). Les sous-contextes sont énumérables (test de couverture UI04-COV).
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <functional>
#include <memory>
#include <vector>

#include "Components.h"
#include "CurveEditors.h"
#include "Monitors.h"
#include "PerformanceLayout.h"

namespace sbd::ui {

// Vue d'un espace : onglets, sous-contextes (opérateur, enveloppe, LFO, volet local…), rafraîchissements.
class SpaceView : public juce::Component {
 public:
  explicit SpaceView(UiContext& c) : ctx_(c) {}
  virtual int numTabs() const = 0;
  virtual juce::String tabName(int k) const = 0;
  virtual void showTab(int k) = 0;
  virtual int currentTab() const = 0;
  virtual int numSubContexts(int tab) const { juce::ignoreUnused(tab); return 1; }
  virtual void showSubContext(int tab, int sub) { juce::ignoreUnused(tab, sub); }
  virtual juce::String subContextName(int tab, int sub) const { juce::ignoreUnused(tab, sub); return {}; }
  virtual void refreshState() {}   // changement d'état non-hôte ou d'algorithme (disposition contextuelle)
  virtual void tick() {}           // télémétrie et textes (cadence éditeur), vue visible seulement
  // G-03a (TEL-04) : tâches non visuelles (collecte des captures demandées), appelées à chaque rafraîchissement pour chaque
  // espace, que l'éditeur soit affiché ou masqué ; tick() n'est appelé que si l'éditeur est affiché
  virtual void background() {}
  virtual void cancelGestures() {}  // R2-C (CORE-11) : referme tout geste hôte ouvert quand la vue est masquée
  virtual juce::Point<int> minimumSize() const { return {1080, 700}; }
  virtual int minimumHeightFor(int width) const { juce::ignoreUnused(width); return minimumSize().y; }  // R2-E (E-04)

 protected:
  UiContext& ctx_;
};

// SYMBIOTIC CORE : accès de test au geste direct X/Y (même chemin que le glisser).
struct CorePad {
  virtual ~CorePad() = default;
  virtual void userMove(float x, float y) = 0;
  virtual float shownX() const = 0;
  virtual float shownY() const = 0;
  virtual juce::Rectangle<float> padBox() const = 0;  // plan XY en coordonnées locales du Core (R2-C)
  virtual bool effectiveShown() const = 0;           // G-03a (RG-OFF) : point Effective du plan CROSS dessiné
};

// PERFORMANCE (R2-C, C-03) : accès de test à la disposition réellement appliquée (LAY-GEOM, WS-P04 à WS-P06, WS-P09).
// R2-D (D-03) : colonnes de SOUND DESIGN vues par le prototype géométrique (mesure seule, aucun rendu changé)
struct SoundProbe {
  struct Column {
    juce::String name;
    std::function<int(int plateWidth)> neededHeight;  // hauteur de plaque nécessaire à cette largeur, sans défilement
    int tabsWidth = 0;                                 // plancher de largeur de la plaque : onglets locaux, ou plus large commande (0 : aucun)
  };
  virtual ~SoundProbe() = default;
  virtual std::vector<Column> soundColumns() = 0;  // les trois colonnes de l'onglet courant, de gauche à droite
  virtual int soundColumnsTop() const = 0;         // ordonnée du haut des colonnes dans la vue (le bas est à gap du bord)
  // D-04 : répartition de production
  virtual bool soundSolo() const = 0;                 // vrai : un moteur à la fois (vue sous le seuil de largeur)
  virtual int soundFocus() const = 0;                 // colonne servie de l'onglet courant (0 gauche, 1 centre, 2 droite)
  virtual bool soundPending() const = 0;              // transition en cours, activation gardée pendant un geste, ou largeurs à recalculer
  // R2-I (INC-13) : colonne active (contour : survol ou focus clavier) et transition des largeurs
  virtual int soundActive() const = 0;
  virtual bool soundTransition() const = 0;
  // horloge de la transition en ms, injectable pour les tests (vide : compteur haute résolution du système)
  virtual void setSoundClock(std::function<double()> clock) = 0;
  virtual juce::Component* soundColumn(int k) = 0;    // colonne k de l'onglet courant
  virtual juce::Component* soundSelector() = 0;       // sélecteur SOLO
  virtual juce::String soundFlowText() const = 0;     // texte du flux de signal affiché dans PROCESS (WS-S03)
  virtual void setSoundFocus(int k) = 0;              // navigation explicite (même chemin que le sélecteur SOLO) : immédiate
};

// repère critique mesuré dans l'éditeur (INT-08, OD-06) : corps transmis au peintre, corps demandé, zoomé ou non
struct CriticalMark {
  juce::String name;
  float px = 0.0f, requested = 0.0f;
  bool zoomed = true;  // vrai : dans la vue (corps écran = corps x zoom) ; faux : dans la barre (non zoomée)
};

// Parties nommées d'une vue PERFORMANCE (tests et captures) : sonde commune à la vue de R2-J et à la nouvelle vue de R2-K.
// Une vue ne nomme que des composants qui existent ; une partie absente n'est pas listée.
struct PerfPart {
  const char* name;
  juce::Component* comp;
};
struct PerfParts {
  virtual ~PerfParts() = default;
  virtual std::vector<PerfPart> namedParts() = 0;
  // repères critiques (OD-06, INT-08) visibles dans la disposition courante : corps lus sur les composants
  virtual std::vector<CriticalMark> criticalMarks() = 0;
};

struct PerfProbe {
  struct Part {
    const char* name;      // nom de la plaque ou de la cellule (ceux de PT-01)
    juce::Component* comp;  // composant visible qui l'occupe dans la disposition courante
  };
  virtual ~PerfProbe() = default;
  virtual const PerfLayout& perfLayout() const = 0;
  virtual bool perfLayoutPending() const = 0;  // changement de disposition différé par un geste en cours (WS-P05)
  virtual std::vector<Part> perfParts() = 0;
  virtual juce::Component& perfCore() = 0;  // SYMBIOTIC CORE (CorePad)
  virtual float perfAxisFontHeight() const = 0;     // corps des libellés d'axe peints par le Core (0 : portés par la ligne numérique, COMPACT)
  virtual bool perfAxisLabelsFit() const = 0;       // libellés d'axe entiers, hors du plan XY
  virtual int perfTitlesTruncated() const = 0;      // titres de plaque qui ne tiennent pas dans leur bandeau
  virtual std::vector<CriticalMark> perfCriticalMarks() = 0;  // repères critiques visibles dans la disposition courante
};

std::unique_ptr<SpaceView> makePerformanceView(UiContext& c);
// R2-K : nouvelle PERFORMANCE en cours de réalisation (maquette n° 8) ; hors service tant que l'étape K-7 n'est pas faite
std::unique_ptr<SpaceView> makePerformanceView2(UiContext& c);
std::unique_ptr<SpaceView> makeSoundDesignView(UiContext& c);
// R2-M : nouveau SOUND DESIGN en cours de réalisation (maquettes n° 1 validées) ; hors service tant que le lot n'est pas basculé
std::unique_ptr<SpaceView> makeSoundDesignView2(UiContext& c);
std::unique_ptr<SpaceView> makeEngineeringView(UiContext& c);
std::unique_ptr<SpaceView> makeTensorView(UiContext& c);

// Destination Inspector : contexte du paramètre sélectionné (Base / Effective / unités / plage / défaut / automation /
// MIDI / modulations), alias de réglage, ajout de modulation, verrou Randomize, MIDI Learn ; rétractable et épinglable.
class InspectorPanel : public juce::Component {
 public:
  explicit InspectorPanel(UiContext& c);
  ~InspectorPanel() override;
  void cancelTensorEdit();
  void setTensorPlay(const juce::String&);
  void show(ParamId id);
  void refresh();
  ParamId current() const { return id_; }
  bool pinned() const;
  // E-02c : forme choisie par l'éditeur d'après la taille de la fenêtre (ancré 300 px à droite, ou bande basse)
  void setBand(bool band);
  bool band() const { return band_; }
  static constexpr int kBandH = 96, kBandRowH = 30;
  int bandHeight() const;                 // 96 px + une rangée par lien de modulation affiché (quatre au plus)
  std::function<void()> onHeightChanged;  // la hauteur de la bande a changé (liens ajoutés ou retirés)
  void resized() override;
  void paint(juce::Graphics&) override;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
  UiContext& ctx_;
  ParamId id_ = ParamId::WtX;
  bool band_ = false;
};

// Paramètres d'un emplacement de destruction présentés pour son algorithme (exposé pour les tests de couverture).
std::vector<ParamId> destructionParamsFor(ParamId typeParam, int type);
std::vector<ParamId> filterParamsFor(ParamId typeParam, int type);

}  // namespace sbd::ui

// SUBDESTRUCKT — UI — Design System SYMBIOTIC INDUSTRIAL (ARCH-UI-04) : composants réutilisables.
//
//   NEXUS (XL / S / Micro) ... commande continue rotative : arc Base, indicateur Effective distinct, valeur + unité,
//                               réglage fin (Maj), saisie numérique, reset explicite, clavier, molette, geste hôte.
//   PLASMA CHANNEL ............ commande continue linéaire : membrane Base, marqueur Effective, mesure réelle optionnelle.
//   SYNAPTIC TRACK ............ sélection discrète (segments ou liste) ; jamais d'interpolation d'énumération.
//   NEURAL CELL ............... interrupteur à états textuels OFF / ARMÉ / ACTIF (armements autonomes) ; ActionCell :
//                               action momentanée distincte d'un interrupteur.
//   OPTICAL DISPLAY / Plate ... verre optique fumé / plaque usinée titrée à accent sémantique.
//
// ARCH-UI-04-R2-B2-03 : rendu R1 par les peintres partagés (ui/r2/R2Painters.h), même géométrie pour le rendu et les
// gestes, comportements de production inchangés sauf corrections autorisées (PB-01e, DB2-08, DB2-09). NEXUS : toujours
// R1. PLASMA, NEURAL CELL, SYNAPTIC TRACK : R1 quand le gabarit tient réellement (CE-B2-02 ; aucun texte tronqué),
// sinon rendu 0.4.1 conservé avec une raison publiée (plasmaBlockReason, r1BlockReason).
//   ParamPanel ................ disposition en flux de commandes liées, sans troncature (libellés sur deux lignes).
//
// Règles : une commande liée édite la valeur Base du paramètre hôte (juce::ParameterAttachment : begin/end de geste
// cohérents, une transaction Undo par geste) ; elle n'écrit jamais une valeur Effective ; elle affiche l'Effective
// (télémétrie décimée du moteur) quand la destination est modulée ; elle ne connaît pas l'état DSP. Titre accessible =
// libellé du registre ; HelpText = StableID (inventaire de couverture).
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <array>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "DesignTokens.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/HelpBubbles.h"
#include "ui/TelemetryWatch.h"
#include "ui/PeakHold.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Painters.h"

namespace day { bool active(const juce::Component&); }

namespace sbd::ui {

using SelectFn = std::function<void(ParamId)>;
class BoundControl;

// Contexte partagé par toutes les vues de l'éditeur (un par éditeur ; jamais de source de vérité DSP).
// R2-F (F-03, NN-25 en réserve acceptée) : temps de dessin mesuré par une vue réseau NEURAL, affiché par DIAGNOSTICS.
struct NetPaintStats {
  double lastMs = 0.0, sumMs = 0.0, maxMs = 0.0;
  int frames = 0;
  float scale = 1.0f;  // échelle physique du dernier dessin (2 sur écran Retina)
};

struct UiContext {
  SubdestrucktProcessor& proc;
  SelectFn select;
  RandomOptions random;                         // réglages Randomizer de la session (verrous compris)
  std::array<std::uint8_t, kNumParams> modCount{};  // routes globales par destination (rafraîchi à 10 Hz)
  std::array<std::int16_t, kNumParams> learnCc{};   // CC MIDI Learn par paramètre (-1 : aucun)
  std::vector<BoundControl*> registry;          // commandes liées vivantes (télémétrie, couverture)
  std::function<void(ParamId)> requestLearn;    // MIDI Learn depuis le menu contextuel
  ParamId inspected = ParamId::WtX;             // paramètre affiché par l'Inspector
  std::function<void(int space, int tab)> navigate;  // navigation (Ouvrir/Enregistrer, liens d'aide)
  // R2-M (M-6) : remise en page de l'éditeur sans navigation, pour une vue dont la hauteur nécessaire change d'elle-même
  // (SOUND DESIGN en pile : type d'un module de PROCESS changé) ; la position de défilement est gardée
  std::function<void()> relayout;
  ModMatrixState mod;            // configuration publiée de la matrice (copie rafraîchie à 10 Hz par l'éditeur, fil message)
  std::uint64_t modRevision = 0;  // incrémenté à chaque changement de `mod` (marques de routes des NEXUS)
  unsigned tensorMask = 0;       // étendue effectivement publiée par cette instance
  // R2-O (O-1) : interrupteur du lot (anneaux de profondeur, glisser-déposer, menu de modulation). Éteint dans le plugin
  // jusqu'à la validation des nouveaux textes par le propriétaire ; allumé par les bancs.
  bool modRings = false;
  // R2-O (O-2) : interrupteur de la page MATRIX (cinquième onglet du SOUND DESIGN). Éteint dans le plugin jusqu'à la mise
  // en service ; allumé par les bancs. Éteint, le SOUND DESIGN garde ses quatre onglets.
  bool matrixPage = false;
  // R2-O (O-3) : interrupteur des réseaux modifiables sur place (relier en tirant, profondeur sur la flèche, clic droit,
  // mots simplifiés) dans ENGINEERING › FM et CROSS NETWORK et dans le réseau FM / CROSS de PERFORMANCE et d'ENGINES.
  // Éteint dans le plugin jusqu'à la mise en service ; allumé par les bancs.
  bool netEdit = false;
  // R2-P (étape 5, INC-11 b) : interrupteur des nouvelles bulles d'aide (nom, phrase, gestes, état ; français ou anglais,
  // ui/HelpBubbles.h). En service depuis le 2026-12-05 (réponse lue à 19 h 50, allumé par MainEditor) ; éteint par un banc
  // (RP-OFF-01) : infobulles actuelles.
  bool helpBubbles = false;
  // R2-O (O-1c) : demande d'ouverture d'un glisser de source (poignée -> conteneur de l'éditeur)
  std::function<void(ModSource, juce::Component*)> startModDrag;
  TelemetryWatch watch;           // B2-06 : disponibilité des mesures (lue une fois par tick de l'éditeur)
  // R2-F (NN-23) : vue choisie par outil réseau (0 FM, 1 CROSS, 2 MODULATION ; 0 NEURAL, 1 TABLE). État d'interface de
  // l'éditeur, comme le zoom et l'espace : jamais dans le preset ni dans le projet ; un éditeur neuf ouvre NEURAL.
  std::array<int, 3> netView{};
  std::array<NetPaintStats, 3> netPaint{};  // R2-F : coût de dessin des vues NEURAL (DIAGNOSTICS)
  // R2-I (INC-10) : crête tenue, mise à jour une fois par rafraîchissement de l'éditeur ; lue par toutes les lectures
  // chiffrées de la crête ; remise à zéro par un clic sur une lecture (resetPeakHold)
  PeakHold peakHold;
  std::function<void()> resetPeakHold;
  // R2-I (INC-01) : demande explicite de l'Inspector (« Inspect / modulate », destination d'une ligne de la matrice) :
  // sélectionne le paramètre et ouvre l'Inspector, fermé par défaut. select seul ne l'ouvre jamais.
  SelectFn reveal;
};

// ---------------------------------------------------------------- utilitaires du registre
Domain3 domainOf(ParamId id);
std::string shortLabel(ParamId id);   // libellé contextuel (préfixes de groupe retirés), jamais tronqué
// Nomenclature R1 (B2-04) : alias d'affichage validé de l'occurrence (table générée ui/r2/Labels.inc), sinon le libellé
// actuel inchangé. famille = colonne « Famille graphique » du référentiel (NEXUS S, NEXUS XL, NEXUS Micro, PLASMA V,
// PLASMA H, NEURAL, SYNAPTIC) ; option = indice d'option (-1 : libellé de la commande). Le nom hôte ne change jamais.
juce::String nomenclatureCaption(ParamId id, const char* family, const juce::String& current, int option = -1);
// R2-O (O-1) : couleur d'une source de modulation (une teinte par famille, autour de la couleur de modulation tok::mod,
// comme sur la maquette validée) ; valeur atteinte par une liaison de profondeur signée (règle de finalisation du moteur :
// multiplicative en octaves et en temps, additive ailleurs ; bornée à la plage du paramètre)
juce::Colour modSourceColour(ModSource s);
float modReach(ParamId dest, float base, float signedDepth);
// R2-O (O-1i, gestes de Serum ; définitions d'O-MODULATION/README.md, écrites avant le code) : course d'une liaison
// selon la règle du moteur (Engine::evaluateModulation : inversion, courbe, polarité, décalage), en facteurs de la
// profondeur : plus petite et plus grande valeur sur toute la plage de la source, et valeur à son maximum (valeur
// atteinte = modReach(dest, base, facteur x profondeur)). Unipolar / Bipolar (courbe linéaire, aux extrêmes de la
// source), codés avec les réglages existants : mode naturel de la source = Centered ; l'autre = Free, décalage +1 (source
// bipolaire) ou -0,5 (source unipolaire).
struct ModCourse {
  float lo = 0.0f, hi = 1.0f, atMax = 1.0f;
};
ModCourse modCourse(const ModRoute& r, unsigned tensorMask = 0);
// R2-O (O-1k, MO-DUP-01, décision du propriétaire du 2026-12-03) : identifiant de la liaison source -> destination déjà
// présente dans la matrice, sinon 0 ; un ajout d'une source déjà reliée à la même destination reprend l'existante.
std::uint32_t modLinkedId(const ModMatrixState& m, ModSource src, ParamId dest);
enum class ModSpan { Unipolar, Bipolar, Other };
ModSpan modSpan(const ModRoute& r, unsigned tensorMask = 0);
ModRoute modWithSpan(ModRoute r, bool bipolar, unsigned tensorMask = 0);
inline unsigned tensorSourceBit(ModSource source) {
  return isTensorSource(source) ? 1u << (int(source) - int(ModSource::TensorA)) : 0u;
}
// R2-O (O-1e) : compteur de liaisons de la matrice (« Links n / 64 », copie de la matrice de l'éditeur) ; visible
// seulement avec l'interrupteur du lot ; refresh() à la cadence de la vue
class ModLinksCounter : public juce::Component {
 public:
  explicit ModLinksCounter(UiContext& ctx) : ctx_(ctx) { setInterceptsMouseClicks(false, false); }
  void refresh();
  juce::String text() const;
  void paint(juce::Graphics&) override;

 private:
  UiContext& ctx_;
  int shown_ = -1;
};
// R2-O (O-1c) : glisser-déposer d'une source de modulation (description « sbd-mod:<n> »)
juce::var modDragDescription(ModSource s);
bool modDragSource(const juce::var& description, ModSource& out);
// R2-S : ligne Version de DIAGNOSTICS › ENGINE (construction, commit court)
juce::String diagVersionText(const juce::String& buildId, const juce::String& commit);
// R2-O (O-1c) : poignée d'une source (maquette validée : « drag » dans un cadre de la couleur de la source) ; un glisser
// demande à l'éditeur d'ouvrir une opération de glisser qui décrit la source. Visible seulement avec l'interrupteur du
// lot (syncVisible, appelé par la vue qui la porte).
class ModGrip : public juce::Component, public juce::SettableTooltipClient {
 public:
  ModGrip(UiContext& ctx, ModSource s, bool compact = false);  // compact : signe seul (plaques serrées), source en infobulle
  ModSource source() const { return src_; }
  void syncVisible() {
    if (isVisible() != ctx_.modRings) setVisible(ctx_.modRings);
  }
  void paint(juce::Graphics&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseEnter(const juce::MouseEvent&) override { repaint(); }
  void mouseExit(const juce::MouseEvent&) override { repaint(); }

 private:
  UiContext& ctx_;
  ModSource src_;
  bool compact_;
};
// Texte hors registre (barre, titres, états, champs, unités) : référence du référentiel et libellé actuel. Pour un texte
// composé, passer le libellé actuel exact du référentiel puis composer (repli sur l'entrée unique de la référence).
juce::String nomenclatureText(const char* ref, const char* family, const juce::String& current);
namespace nomen {  // familles hors registre du référentiel (colonne « Famille graphique », UTF-8)
inline constexpr const char* kOut = "Hors registre";
inline constexpr const char* kTitle = "Titre";
inline constexpr const char* kField = "Champ";
inline constexpr const char* kState = "\xc3\x89tat";  // « État »
inline constexpr const char* kUnit = "Unit\xc3\xa9";  // « Unité »
}  // namespace nomen
// Trace des textes hors registre effectivement demandés par l'affichage (test P1-APPLY ; fil de message) : chaque appel de
// nomenclatureText y inscrit « référence \x1f texte rendu » ; nullptr hors test, aucun effet sur le rendu.
void nomenclatureTrace(std::set<std::string>* sink);
// Unité affichée (B2-04 : D-5 et D-7, NAM-11) : pos, lin et bip sans unité (units.*), autres unités inchangées.
juce::String displayUnit(const char* unit);
// Valeur affichée : texte du registre (formatValue, inchangé) avec l'unité affichée de displayUnit.
juce::String displayValue(ParamId id, float value);
// Mesure en dBFS (nomenclature §6 : une décimale, signe moins typographique, « −inf » sous −119 dBFS).
juce::String displayDbfs(float db);
std::vector<ParamId> range(ParamId first, ParamId last);  // [first, last] inclus, ordre du registre
std::vector<ParamId> filterOffsets(ParamId base, const std::vector<int>& offsets);
// Analyse d'une saisie numérique (unité facultative, virgule décimale, suffixe k) ; false si illisible.
bool parseValueText(ParamId id, const juce::String& text, float& out);

// Libellé sur une à deux lignes, police réduite jusqu'au plancher tok::fontMicro ; renvoie false si le texte ne tient
// pas (défaut ergonomique mesuré par le test UI04-CLIP), sans jamais insérer d'ellipse.
bool layoutLabel(const juce::String& text, float width, int maxLines, float preferredSize, juce::StringArray& lines, float& size);
void drawLabel(juce::Graphics& g, const juce::String& text, juce::Rectangle<float> area, int maxLines, float size,
               juce::Colour c, juce::Justification j = juce::Justification::centredTop);

// ---------------------------------------------------------------- interface commune des commandes liées
class BoundControl {
 public:
  explicit BoundControl(UiContext& ctx);
  virtual ~BoundControl();
  virtual ParamId boundId() const = 0;
  virtual juce::Component& asComponent() = 0;
  // Geste utilisateur complet (même chemin que la saisie numérique et le clavier) : une transaction hôte.
  virtual void userSet(float base) = 0;
  virtual float shownBase() const = 0;  // valeur Base actuellement affichée par la commande
  virtual void tick() {}                // télémétrie (cadence de l'éditeur), uniquement si visible
  virtual bool textFits() const { return true; }  // libellés et valeurs extrêmes sans troncature
  // Nomenclature R1 affichée (B2-04, test P1-APPLY) : famille graphique du référentiel, libellé et libellés d'option tels
  // qu'ils sont peints (alias validé ou libellé actuel)
  virtual const char* labelFamily() const { return ""; }
  virtual juce::String labelShown() const { return {}; }
  virtual juce::StringArray optionsShown() const { return {}; }

 protected:
  UiContext& ctx_;
};

// Liaison à un paramètre hôte (attachement générique JUCE + valeur Base exacte du pont).
class ParamLink {
 public:
  ParamLink(SubdestrucktProcessor& p, ParamId id, std::function<void()> onChange);
  float base() const;
  float norm() const { return pending() ? toNorm(preview_) : param_.getValue(); }
  float fromNorm(float n) const { return param_.convertFrom0to1(juce::jlimit(0.0f, 1.0f, n)); }
  float toNorm(float v) const { return param_.convertTo0to1(v); }
  void begin();
  void during(float v);
  void end();
  void complete(float v);
  bool isTensor() const { return isTensorParam(id_); }
  bool pending() const { return edit_ != nullptr; }
  void cancel() { edit_.reset(); }  // TENSOR : aucun geste hôte avant la validation
  juce::RangedAudioParameter& param() { return param_; }

 private:
  SubdestrucktProcessor& proc_;
  ParamId id_;
  juce::RangedAudioParameter& param_;
  std::unique_ptr<SubdestrucktProcessor::TensorEdit> edit_;
  float preview_ = 0.0f;
  std::unique_ptr<juce::ParameterAttachment> att_;
};

// ---------------------------------------------------------------- NEXUS / PLASMA CHANNEL
enum class Density { XL, S, Micro };
enum class Form { Rotary, LinearV, LinearH };
class RouteLever;

class ContinuousControl : public juce::Component, public juce::SettableTooltipClient, public BoundControl, private juce::Timer {
 public:
  ContinuousControl(UiContext& ctx, ParamId id, Form form, Density d);
  ~ContinuousControl() override;
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  bool isValueEditable() const { return isEnabled() && !(form_ == Form::Rotary && inactive_); }
  void userSet(float base) override {
    if (!isValueEditable()) return;
    closeWheelGesture();  // PB-01e : aucun geste imbriqué dans un geste molette encore ouvert
    if (isValueEditable()) link_.complete(sanitize(id_, base));
  }
  float shownBase() const override { return shown_; }
  juce::Rectangle<float> valueBox() const { return valueArea(); }  // fenêtre de valeur (preuves VIS-01)
  juce::Rectangle<float> knobBox() const { return knobArea(); }    // zone de manipulation (tests NX-*, PLAS-*)
  juce::Rectangle<float> labelBox() const { return labelArea(); }  // sérigraphie (tests PLAS-*)
  juce::Rectangle<float> channelBox() const { return channelArea(); }  // canal : correspondance valeur <-> position (PLASMA)
  juce::Rectangle<float> manipulationBox() const { return manipulationArea(); }  // zone active des gestes (DB2-08)
  // PLASMA R1 (B2-03.2, CE-B2-02) : gabarit choisi par la surface utile ; false si aucun gabarit R1 ne tient réellement
  // (géométrie, libellé ou valeur) : rendu 0.4.1 conservé, contrat d'interaction DB2-08 / DB2-09 appliqué quand même
  bool plasmaR1() const { return plasma_.r1; }
  bool plasmaCompact() const { return plasma_.compact; }
  juce::Rectangle<int> plasmaTemplate() const { return plasma_.tpl; }
  juce::String plasmaBlockReason() const { return plasma_.why; }
  // CE-B2-08 : zone de l'indicateur MIDI Learn dans la sérigraphie (vide si aucun CC appris, en Micro, ou si la place
  // n'est pas libre à côté du libellé : l'indicateur ne recouvre jamais un élément du composant R1)
  juce::Rectangle<float> ccTagBox() const;
  juce::String valueText() const;
  float needleNorm() const { return dragging_ && followDrag_ ? dragNorm_ : shownNorm(); }
  float shownNorm() const { return link_.toNorm(shown_); }
  float shownEffective() const { return effNorm_; }  // G-03a (RG-OFF) : repère Effective dessiné (-1 : aucun)
  void tick() override;
  bool textFits() const override;
  void setCaption(const juce::String& c);  // libellé contextuel imposé (ex. « FM INDEX »)
  const char* labelFamily() const override;
  juce::String labelShown() const override { return caption_; }
  void setMeter(std::function<float()> dbfs) { meter_ = std::move(dbfs); }  // mesure réelle (PLASMA de sortie)
  bool hasMeter() const { return static_cast<bool>(meter_); }  // EC-03 : aucune mesure dans un canal de paramètre
  Density density() const { return density_; }
  Form form() const { return form_; }
  bool inGesture() const { return dragging_ || wheelGesture_ || link_.pending(); }
  void finishWavetableGesture();
  void cancelGesture();  // aperçu local TENSOR, y compris pendant une saisie
  // Valeur conservée mais sans effet : un potard rotatif OFF est verrouillé jusqu'à sa réactivation.
  // Le paramètre reste disponible pour l'hôte ; l'inactivité ne verrouille pas les contrôles linéaires.
  void setInactive(bool inactive, const juce::String& why = {});
  bool inactive() const { return inactive_; }
  juce::String inactiveWhy() const { return inactiveWhy_; }  // R2-P : raison d'inactivité (ligne d'état de la bulle)

  // CROSS only: a separate binary route switch; zero depth and modulation never operate it.
  void enableRouteLever();
  // CROSS matrix. Select the stable slot before dispatching any edit.
  std::function<void(int)> selectCrossSlot;
  bool hasRouteLever() const { return routeLever_ != nullptr; }
  bool routeLeverOn() const;
  bool routeLeverAvailable() const;
  juce::Rectangle<int> routeLeverBox() const;
  juce::Button* routeLeverButton() const;
  bool userSetRouteEnabled(bool enabled);
  void updateRouteLever(bool on, bool available, const juce::String& why = {});

  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override {
    if (link_.isTensor() && dragging_) cancelGesture();
    repaint();
  }
  void visibilityChanged() override { if (link_.isTensor() && !isVisible()) cancelGesture(); }
  void resized() override;
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;
  void beginNumericEntry();     // saisie numérique (Entrée, double-clic sur la valeur, menu)
  void resetToDefault();        // reset explicite (double-clic, Alt-clic, Suppr, menu)
  // repère critique (OD-06, INT-08) : sérigraphie au corps critique (12 px logiques, soit 9 px écran à 75 %)
  void setCritical(bool critical);
  void setVividArc(bool v) {  // R2-K : arc de valeur épais dans la couleur de la zone (nouvelle PERFORMANCE)
    vivid_ = v;
    repaint();
  }
  bool vividArc() const { return vivid_; }
  void setInactiveRedCap(bool v) {  // R2-K : inactif = capuchon rouge seul (nouvelle PERFORMANCE)
    redCap_ = v;
    repaint();
  }
  bool inactiveRedCap() const { return redCap_; }
  float labelPxRequested() const;  // corps demandé pour la sérigraphie
  float labelPxUsed() const;       // corps réellement transmis au peintre (après la règle d'ajustement)

 private:
  friend class NexusAccessibleValue;
  void timerCallback() override;  // fin de geste molette
  void closeWheelGesture();       // ferme un geste molette ouvert (avant tout geste incompatible : PB-01e)
  void finishNumericEntry(bool commit);  // fermeture différée ; une saisie annulée ne peut plus être validée
  float nexusLabelPx() const;     // corps de sérigraphie R1 tenant sur deux lignes (famille, puis réduction jusqu'au plancher)
  struct NexusLayout {             // mise en page R1 du NEXUS (B2-03.1), recalculée au redimensionnement et au changement de libellé
    float px = 0.0f;
    int lines = 1, split = -1;
    juce::Rectangle<float> knob;
    juce::Rectangle<int> bounds;
    juce::String caption;
  };
  NexusLayout nexus_;
  void layoutNexus();
  juce::Rectangle<int> rotaryContentBounds() const;
  juce::Rectangle<int> dialContentBounds() const;
  void layoutRouteLever();
  void refreshRouteDepths();      // décalages des routes globales vers ce paramètre (configuration publiée)
  void showMenu();
 public:
  // R2-O (O-1d) : menu contextuel construit à part (tests MO-MENU-01) ; menuChosen applique un choix comme le menu affiché
  juce::PopupMenu buildMenu();
  void menuChosen(int result);
  int menuOpens() const { return menuOpens_; }
 private:
  int menuOpens_ = 0;
  std::uint64_t tensorMenu_ = 0;
  void stepNorm(double delta);
  juce::Rectangle<float> knobArea() const;
  juce::Rectangle<float> valueArea() const;
  juce::Rectangle<float> labelArea() const;
  juce::Rectangle<float> channelArea() const;
  juce::Rectangle<float> manipulationArea() const;
  struct PlasmaGeo {
    bool r1 = false, compact = false;
    juce::Rectangle<int> tpl;  // gabarit R1 dans la cellule (STANDARD 64 x 180, COMPACT 48 x 150, horizontal : hauteur 44)
    juce::String why;          // raison du blocage CE-B2-02 (vide si R1)
  };
  PlasmaGeo plasma_;
  void layoutPlasma();
  juce::StringArray plasmaGraduations() const;
  void paintRotary(juce::Graphics&, juce::Rectangle<float>);
  void paintLinear(juce::Graphics&, juce::Rectangle<float>);
  float labelSize() const;
  int labelLines() const;

  ParamId id_;
  Form form_;
  Density density_;
  bool critical_ = false;
  bool vivid_ = false;
  bool redCap_ = false;
  std::unique_ptr<RouteLever> routeLever_;
  bool pushArmed_ = false;
  int routeSlot_ = -1;
  bool routeLeverStateValid_ = false;
  juce::String routeLeverReason_;
  ParamLink link_;
  juce::String caption_;
  float shown_ = 0.0f;
  float effNorm_ = -1.0f;   // Effective normalisée (-1 : non modulée)
  juce::String baseTooltip_;  // infobulle 0.4.1 (nom, StableID, aide ou raison d'inactivité)
  int learnShown_ = -1;       // CC MIDI Learn reflété dans l'infobulle (CE-B2-08)
  void refreshTooltip();
  float meterDb_ = -120.0f;
  std::function<float()> meter_;
  bool dragging_ = false, wheelGesture_ = false, inactive_ = false;
  juce::String inactiveWhy_;  // R2-P : raison courante (vide si actif)
  bool dragFine_ = false;  // O-1j (GEST-FINE-01) : mode fin en vigueur dans le glisser (Maj), pour repartir sans saut
  float dragStartNorm_ = 0.0f, dragNorm_ = 0.f;
  bool followDrag_ = false;
  double tensorDragBase_ = 0.0;  // avant arrondi, y compris lors d'un changement du mode fin
  juce::Point<float> dragStart_;
  std::unique_ptr<juce::TextEditor> entry_;
  bool entryClosing_ = false;
  std::vector<float> routeOffsets_;          // décalages en unités du domaine (profondeur x modScale), signés
  std::vector<ModCourse> routeCourse_;       // R2-O (O-1i) : course de chaque liaison, en facteurs de sa profondeur
  std::vector<ModSource> routeSources_;      // R2-O : source de chaque liaison (couleur de l'anneau)
  std::vector<std::uint32_t> routeIds_;      // R2-O : identifiant de chaque liaison (anneau tiré, menu)
  int heldRing_ = -1;                        // R2-O (O-1b) : anneau tiré (-1 : aucun)
  std::vector<float> routeRaw_;              // R2-O : profondeur de chaque liaison
  float heldRaw_ = 0.0f, heldStartRaw_ = 0.0f;  // R2-O (O-1b) : profondeur de la liaison tirée (aperçu) et au départ
  juce::Point<float> heldStart_;
  bool heldFine_ = false;  // O-1i : Maj tenu pendant le geste de l'anneau (changement : repartir de la position)
  // R2-O (O-1i) : angles de la course de la liaison k (de la plus petite à la plus grande valeur atteinte) et de son point
  void ringAngles(size_t k, float depth, float& aLo, float& aHi, float& aDot) const;
  void toggleSpan(int k);  // O-1i : Maj + Alt + clic, Bipolar <-> Unipolar, une transaction
  void matrixChanged();    // copie de la matrice relue tout de suite après une transaction (règle d'O-1b)
 public:
  // R2-O (O-1b) : anneau sous un point (coordonnées locales), -1 si aucun ; même géométrie que le peintre
  int ringAt(juce::Point<float> p) const;
  int nearestRing(juce::Point<float> p) const;  // O-1k (MO-ALT-02) : anneau au tracé le plus proche du pointeur
  int heldRing() const { return heldRing_; }
 private:
  std::uint64_t routeRevision_ = ~std::uint64_t(0);
  unsigned tensorSources_ = 0, ringMask_ = 0;
};

// ---------------------------------------------------------------- SYNAPTIC TRACK
class SynapticTrack : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  SynapticTrack(UiContext& ctx, ParamId id);
  ~SynapticTrack() override;
  void wavetableStyle(const juce::String& name, bool list);
  bool isDetent() const { return detent_; }
  void finishTurn();
  bool inTurn() const { return armed_; }
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void visibilityChanged() override { if (!isShowing()) finishTurn(); }
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override { link_.complete(static_cast<float>(juce::jlimit(0, count_ - 1, static_cast<int>(base + 0.5f)))); }
  float shownBase() const override { return static_cast<float>(index_); }
  bool textFits() const override;
  void setCaption(const juce::String& c) {
    caption_ = nomenclatureCaption(id_, "SYNAPTIC", c);
    repaint();
  }
  // libellés d'affichage des options (alias de nomenclature ; B2-04), même nombre d'options que le registre ; la valeur
  // transmise à l'hôte reste l'index
  void setOptionLabels(const juce::StringArray& labels) {
    if (labels.size() == count_) {
      labels_ = labels;
      for (int k = 0; k < count_; ++k) labels_.set(k, nomenclatureCaption(id_, "SYNAPTIC TRACK", labels_[k], k));
    }
    repaint();
  }
  const char* labelFamily() const override {
    return wtList_ ? "WAVETABLE LIST" : detent_ ? "WAVETABLE DETENT" : "SYNAPTIC";
  }
  juce::String labelShown() const override { return caption_; }
  juce::StringArray optionsShown() const override { return labels_; }
  bool segmented() const;
  // SYNAPTIC TRACK R1 (B2-03.4) : même mode que 0.4.1 (segments ou liste), rendu par le peintre partagé si tous les
  // textes tiennent sans troncature dans le gabarit R1 ; sinon rendu 0.4.1 conservé (raison publiée)
  bool r1() const;
  juce::String r1BlockReason() const;
  juce::Rectangle<float> segmentBox(int k) const;  // zone de clic du segment k (géométrie du rendu)
  int count() const { return count_; }
  juce::String shownLabel() const { return labels_.isEmpty() ? juce::String() : labels_[juce::jlimit(0, labels_.size() - 1, index_)]; }  // option peinte
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  // R2-M (M-3, INC-15) : la liste du sélecteur, ouverte ici ou sous une autre zone de l'écran (bloc du SIGNAL FLOW) ; le
  // choix passe par la même commande (userSet : un geste hôte complet)
  void openList(juce::Rectangle<int> screenArea = {});
  void chooseFromList(int menuResult);  // rappel du menu (résultat 0 : rien)
  int listsOpened() const { return listsOpened_; }
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;

 private:
  void confirmStep(float value);
  sbd::r2::TrackView r1View() const;
  int hover_ = -1;
  juce::Rectangle<float> bodyArea() const;
  bool detent_ = false, wtList_ = false, armed_ = false, turning_ = false;
  int startIndex_ = 0, lastIndex_ = 0;
  int listsOpened_ = 0;
  ParamId id_;
  ParamLink link_;
  juce::String caption_;
  juce::StringArray labels_;
  int count_ = 1, index_ = 0;
};

// ---------------------------------------------------------------- NEURAL CELL
// Interrupteur (ToggleButton : intention explicite de l'utilisateur). Pour les 9 armements autonomes : OFF / ARMÉ
// (configuré, exécution suspendue faute d'autorisation) / ACTIF (configuré et autorisé). Un clic de mise en marche d'un
// armement vaut autorisation explicite (ARCH-G4.3, TA-07w) ; automation et restauration ne passent jamais par ici.
class NeuralCell : public juce::ToggleButton, public BoundControl {
 public:
  NeuralCell(UiContext& ctx, ParamId id);  // lié à un paramètre Bool du registre
  NeuralCell(UiContext& ctx, const juce::String& text, juce::Colour accent);  // état hors registre (Drone…)
  ~NeuralCell() override;
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override { setToggleState(base >= 0.5f, juce::sendNotification); }
  float shownBase() const override { return getToggleState() ? 1.0f : 0.0f; }
  void tick() override;
  bool textFits() const override;
  int r1Width() const;  // plus petite largeur du composant qui tient le gabarit R1 avec son libellé (R2-C : barre)
  // même largeur pour un libellé donné, sans composant (place réservée d'avance : SOUND DESIGN, en-tête des modules)
  static int r1WidthFor(const juce::String& caption, bool autonomyArm);
  void setCellState(CellState s);
  CellState cellState() const { return state_; }
  void setCaption(const juce::String& c) {
    caption_ = nomenclatureCaption(id_, "NEURAL", c);
    repaint();
  }
  const char* labelFamily() const override { return "NEURAL"; }
  juce::String labelShown() const override { return caption_; }
  void paintButton(juce::Graphics&, bool over, bool down) override;
  bool keyPressed(const juce::KeyPress&) override;  // AX-03 (B2-05) : Espace et Entrée = clic
  std::function<void(bool)> onUserToggle;  // état hors registre
  // NEURAL CELL R1 (B2-03.3) : rendu par le peintre partagé si le libellé tient sur la ligne du gabarit R1, sinon rendu
  // 0.4.1 conservé (raison publiée) ; le comportement est le même dans les deux cas
  bool r1() const;
  juce::String r1BlockReason() const;
  juce::String stateText() const;  // texte d'état affiché (OFF, ON, ARMÉ, ACTIF, REFUS, —)

 private:
  ParamId id_ = ParamId::Count;
  std::unique_ptr<ParamLink> link_;
  juce::String caption_;
  juce::Colour accent_;
  CellState state_ = CellState::Off;
  bool updating_ = false;
};

// Action momentanée (jamais un état persistant) : Panic, Cross Reset, Excitation, captures, Randomize…
class ActionCell : public juce::TextButton {
 public:
  // icônes R1 (LAB-A02) : impulsion (toute action momentanée, par défaut), capture, autorisation
  enum class Icon { None, Pulse, Capture, Authorize };
  ActionCell(const juce::String& text, juce::Colour accent, bool danger = false);
  void paintButton(juce::Graphics&, bool over, bool down) override;
  bool keyPressed(const juce::KeyPress&) override;  // AX-03 (B2-05) : Espace et Entrée = clic
  void setIcon(Icon i) {
    icon_ = i;
    repaint();
  }
  // NEURAL CELL R1 (B2-03.3) : action = touche Action, bascule = Toggle ; PANIC (danger) = touche de sûreté (B2-03.6)
  bool danger() const { return danger_; }
  bool r1() const;
  juce::String r1BlockReason() const;
  int r1Width() const;  // plus petite largeur du composant qui tient le gabarit R1 avec son libellé (R2-C : barre)
  bool textFits() const;
  void setRefused(bool r) {
    refused_ = r;
    repaint();
  }

 private:
  juce::Colour accent_;
  bool danger_, refused_ = false;
  Icon icon_ = Icon::Pulse;  // repère R1 du geste momentané (remplace le repère 0.4.1 en bas à gauche)
};

// R2-P (décision du propriétaire du 2026-12-05 à 0 h 04, « Corriger avec les bulles (Recommandé) ») : liste d'action
// (TOPOLOGY…) qui applique un choix puis revient à « aucune » ; les flèches de la liste de JUCE appliquaient donc le premier
// choix (Cascade) à chaque appui sur Bas. Liste seule : les flèches ne font plus rien ; un clic ou Entrée ouvrent la liste.
class ListOnlyComboBox : public juce::ComboBox {
 public:
  bool keyPressed(const juce::KeyPress& k) override {
    const int c = k.getKeyCode();
    if (c == juce::KeyPress::upKey || c == juce::KeyPress::downKey || c == juce::KeyPress::leftKey || c == juce::KeyPress::rightKey) return true;
    return juce::ComboBox::keyPressed(k);
  }
};

// Onglets (navigation) : jamais une écriture d'état sonore.
class TabStrip : public juce::Component, public help::Provider {
 public:
  explicit TabStrip(juce::Colour accent) : accent_(accent) {}
  // R2-P : une bulle par onglet (références de R2P-TEXTES.csv, dans l'ordre des onglets ; vide : aucune bulle)
  void setHelpRefs(const juce::StringArray& refs) { helpRefs_ = refs; }
  bool helpAt(juce::Point<int> local, help::Lang lang, help::Spot& out) const override;
  void setTabs(const juce::StringArray& names);
  void setSpaceBar() { spaceBar_ = true; }
  int spaceWidth() const;
  float spaceFont() const { return getHeight() >= 32 ? 14.f : 11.f; }
  void setCurrent(int k);
  int current() const { return current_; }
  int count() const { return names_.size(); }
  juce::String name(int k) const { return names_[k]; }
  std::function<void(int)> onChange;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  int preferredWidth() const;
  int r1Width() const;  // R2-D (D-07) : plus petite largeur qui garde le rendu R1
  bool textFits() const;
  // SYNAPTIC TRACK R1, onglets (B2-03.4) : si les onglets tiennent à leur largeur R1 (libellé + 24), sinon rendu 0.4.1
  bool r1() const;
  juce::Rectangle<float> tabBox(int k) const { return tabRect(k); }

 private:
  sbd::r2::TrackView r1View() const;
  virtual juce::Rectangle<float> tabRect(int k) const;
  juce::StringArray names_, helpRefs_;
  bool spaceBar_ = false;
  int current_ = 0, hover_ = -1;
  juce::Colour accent_;
};

// ---------------------------------------------------------------- plaques et afficheurs
// ---------------------------------------------------------------- VALUE FIELD (R2-C, proposé)
// Saisie compacte d'un paramètre continu : fenêtre de valeur du NEXUS seule, avec son libellé (ligne numérique du Core,
// contrat Core §3.1 et CORE-10). Même contrat que les NEXUS : glisser vertical = un geste hôte (Maj : fin), double-clic ou
// Entrée = saisie, flèches / Page / Début / Fin, Suppr = défaut ; titre accessible = nom hôte, valeur = texte affiché.
// Tout geste ouvert est refermé à la destruction (leçon de PB-02a). Pas de molette (aucun minuteur de fin de geste).
class ValueField : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  ValueField(UiContext& ctx, ParamId id, juce::String caption, sbd::r2::Domain domain);
  ~ValueField() override;
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override;
  float shownBase() const override { return shown_; }
  void tick() override;
  bool textFits() const override;
  juce::String labelShown() const override { return caption_; }
  // occurrence du référentiel de nomenclature dont ce champ porte le libellé validé (EC-37 : « NEXUS S » pour le Core)
  void setReferentialFamily(const char* family) { family_ = family; }
  const char* labelFamily() const override { return family_; }
  juce::String valueText() const { return displayValue(id_, shown_); }
  void setCritical(bool critical) {  // repère critique (OD-06, INT-08)
    critical_ = critical;
    repaint();
  }
  float labelPx() const;  // corps transmis au peintre
  juce::Rectangle<float> valueBox() const { return sbd::r2::fieldValueArea(getLocalBounds()); }
  bool inGesture() const { return dragging_; }
  sbd::r2::FieldView view() const;
  void beginNumericEntry();
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void mouseEnter(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }
  void resized() override;  // la saisie numérique en cours suit la fenêtre de valeur
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;

 private:
  friend class FieldAccessibleValue;
  void closeGesture();
  void stepNorm(double delta);
  UiContext& ctx_;
  ParamId id_;
  ParamLink link_;
  juce::String caption_;
  sbd::r2::Domain domain_;
  const char* family_ = "";
  bool critical_ = false;
  float shown_ = 0.0f, startNorm_ = 0.0f;
  int startY_ = 0;
  bool dragging_ = false, hover_ = false, modulated_ = false;
  bool dragFine_ = false;  // O-1j (GEST-FINE-01) : mode fin en vigueur dans le glisser (Maj)
  std::unique_ptr<juce::TextEditor> entry_;
};

class Plate : public juce::Component {
 public:
  Plate(juce::String title, juce::Colour accent) : title_(std::move(title)), accent_(accent) {}
  void setTitle2(juce::String t, juce::String note = {}) {
    title_ = std::move(t);
    note_ = std::move(note);
    repaint();
  }
  void setAccent(juce::Colour c) {
    accent_ = c;
    repaint();
  }
  juce::Rectangle<int> content() const { return getLocalBounds().reduced(tok::pad).withTrimmedTop(tok::sectionHead); }
  void paint(juce::Graphics&) override;
  const juce::String& title() const { return title_; }
  const juce::String& note() const { return note_; }
  // R2-D (D-04, proposé) : marque de la plaque en cours (filet d'accent sur le bord)
  void setActive(bool active) {
    if (active_ == active) return;
    active_ = active;
    repaint();
  }
  bool active() const { return active_; }
  // R2-C : titre complet s'il tient dans le bandeau à la largeur courante, sinon sa partie avant « // » (plaque étroite)
  void setTitleFitted(const juce::String& full);
  bool titleFits() const;  // titre (et note) sans troncature à la largeur courante

 private:
  juce::String title_, note_;
  juce::Colour accent_;
  bool active_ = false;
  std::shared_ptr<const juce::Image> daySurface_;  // acquis au premier dessin, libéré avec la dernière plaque
};

// Verre optique fumé : données réelles uniquement ; le point de prélèvement est nommé.
// Cybernetic HUD R1 (B2-03.5) : données publiées seulement (jamais DEMO DATA), nature et source affichées ; repeint
// seulement quand les données changent
class HudDisplay : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  HudDisplay(sbd::r2::HudVariant v, sbd::r2::Domain d) : variant_(v), domain_(d) { data_.demo = false; }
  void setVariant(sbd::r2::HudVariant v) {
    if (v != variant_) {
      variant_ = v;
      repaint();
    }
  }
  void setData(sbd::r2::DisplayData d);
  const sbd::r2::DisplayData& data() const { return data_; }
  sbd::r2::HudVariant variant() const { return variant_; }
  // DB2-12 option B (clause A-4, approuvée d'avance) : cadre 0.4.1 plat pour un panneau pleine page (ENG-8), jusqu'à R2-E
  void setFlatMount(bool f) {
    if (f != flat_) {
      flat_ = f;
      repaint();
    }
  }
  bool flatMount() const { return flat_; }
  void paint(juce::Graphics& g) override {
    if (keep_ && (variant_ == sbd::r2::HudVariant::Diagnostic || variant_ == sbd::r2::HudVariant::Autonomy)) {
      // R2-S (S-COST-01) : afficheur à lignes gardé entier en image tant que ses données, sa taille et l'échelle ne changent
      // pas ; même peintre, même image dans la fenêtre et seul (HUD-CTX)
      const sbd::r2::HudView hv{variant_, domain_, data_, getLocalBounds(), flat_ && !day::active(*this), day::active(*this)};
      whole_.paint(g, getLocalBounds(), keepKey(), [&](juce::Graphics& gg) {
        sbd::r2::paintHud(gg, hv, nullptr);
        return juce::Rectangle<float>();
      });
      return;
    }
    sbd::r2::paintHud(g, {variant_, domain_, data_, getLocalBounds(), flat_ && !day::active(*this), day::active(*this)}, &mount_);
  }
  // R2-S (S-COST-01) : afficheur à lignes peint une fois puis gardé en image (pages SETUP et TOOLS d'ENGINEERING)
  void setKeepImage(bool on) {
    keep_ = on;
    if (!on) whole_.release();
  }
  // R2-C (WS-P04) : lignes d'état masquées faute de hauteur (indicateur « +N » du peintre) ; accès en un clic par onClick
  void releaseMountCache() override {
    mount_.release();
    whole_.release();
  }
  bool holdsMountCache() const override { return mount_.holdsImage() || whole_.holdsImage(); }
  int hiddenRows() const { return sbd::r2::hudRowsLayout(getLocalBounds(), data_).hidden; }
  // R2-C (C-04) : largeur d'un afficheur d'une seule ligne d'état en lecture compacte (barre) : clé, valeur, marges
  static int rowWidth(const juce::String& key, const juce::String& value);
  bool rowsFitWidth() const;  // lecture compacte : chaque valeur affichée tient à droite de la colonne des clés
  // R2-E (E-07, EC-45) : lignes dessinées dont la clé, ou la valeur, ne tient pas dans sa place (toute lecture)
  void rowsCut(int& rows, int& keysCut, int& valuesCut) const;
  // R2-S : largeur d'afficheur (lecture non compacte) à partir de laquelle aucune clé ni aucune valeur n'est coupée
  int rowsNaturalWidth() const;
  sbd::r2::HudTitleFit titleFit() const {
    return sbd::r2::hudTitleFit({variant_, domain_, data_, getLocalBounds(), flat_ && !day::active(*this), day::active(*this)});
  }                                                                                             // E-07b
  bool compactRows() const { return sbd::r2::hudRowsLayout(getLocalBounds(), data_).compact; }  // lecture compacte : lignes seules
  std::function<void()> onClick;
  void mouseUp(const juce::MouseEvent& e) override {
    if (onClick && e.mouseWasClicked()) onClick();
  }

 private:
  sbd::r2::HudVariant variant_;
  sbd::r2::Domain domain_;
  sbd::r2::DisplayData data_;
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  sbd::r2::HudMountCache whole_;  // R2-S : afficheur entier gardé en image (setKeepImage)
  bool flat_ = false, keep_ = false;
  juce::String keepKey() const {  // tout ce que le peintre d'un afficheur à lignes lit
    const juce::juce_wchar sep = 0x1f;
    juce::String k;
    k << static_cast<int>(variant_) << sep << static_cast<int>(domain_) << sep << (flat_ ? 1 : 0) << (data_.demo ? 1 : 0) << (data_.measure ? 1 : 0)
      << (data_.alert ? 1 : 0) << (data_.held ? 1 : 0) << sep << data_.title << sep << data_.source << sep << data_.value << sep << data_.unit << sep
      << data_.secondary << sep << data_.effText << sep << data_.unavailable;
    for (const auto& row : data_.rows)
      k << sep << row.key << sep << row.value << sep << row.level << sep << row.led << sep << juce::String::toHexString(static_cast<int>(row.colour.getARGB()));
    return k;
  }
};

class OpticalDisplay : public juce::Component {
 public:
  OpticalDisplay(juce::String title, juce::String tap) : title_(std::move(title)), tap_(std::move(tap)) {}
  // monture HUD R1 à géométrie conservée (DB2-05) : domaine de l'onglet et nature des données
  void setHud(sbd::r2::Domain d, std::vector<sbd::r2::HudNature> n) {
    hudDomain_ = d;
    hudNatures_ = std::move(n);
    repaint();
  }
  void setTap(juce::String t) {
    tap_ = std::move(t);
    repaint();
  }
  juce::Rectangle<int> content() const { return getLocalBounds().reduced(6).withTrimmedTop(16); }
  void paint(juce::Graphics&) override;
  const juce::String& title() const { return title_; }  // B2-06 (TEL-SRC)
  const juce::String& tap() const { return tap_; }

 private:
  juce::String title_, tap_;
  sbd::r2::Domain hudDomain_ = sbd::r2::Domain::Neutral;
  std::vector<sbd::r2::HudNature> hudNatures_{sbd::r2::HudNature::State};
};

// ---------------------------------------------------------------- disposition
// Fabrique : commande conforme au type du paramètre (Float/Int -> NEXUS, Choice -> SYNAPTIC TRACK, Bool -> NEURAL CELL).
std::unique_ptr<juce::Component> makeControl(UiContext& ctx, ParamId id, Density d = Density::S);
BoundControl* asBound(juce::Component* c);
juce::Rectangle<int> preferredCell(ParamId id, Density d);

// Flux de commandes liées (lignes de hauteur variable, sans chevauchement ni troncature), éventuellement en groupes
// titrés. Hauteur préférée pour une largeur donnée (défilement local par l'appelant).
class ParamPanel : public juce::Component {
 public:
  ParamPanel(UiContext& ctx, Density d = Density::S) : ctx_(ctx), density_(d) {}
  // R2-D (D-05, WS-S02, WS-S05) : la recomposition réutilise les commandes dont le paramètre reste (même composant, focus
  // et position conservés) et elle est refusée tant qu'une commande du panneau est en geste ; retour : vrai si la
  // composition demandée est en place, faux si elle est différée (l'appelant redemande au rafraîchissement suivant)
  bool setParams(const std::vector<ParamId>& ids);                 // un groupe sans titre
  bool setGroups(const std::vector<std::pair<juce::String, std::vector<ParamId>>>& groups);
  bool inGesture() const;  // bouton de souris enfoncé sur une commande du panneau, ou geste hôte ouvert (molette comprise)
  void setMaxColumns(int n) {
    maxColumns_ = std::max(0, n);
    resized();
  }
  int preferredHeight(int width) const;
  void resized() override;
  void paint(juce::Graphics&) override;
  const std::vector<std::unique_ptr<juce::Component>>& controls() const { return controls_; }
  void setAccent(juce::Colour c) { accent_ = c; }

 private:
  int layout(int width, bool apply);
  UiContext& ctx_;
  Density density_;
  int maxColumns_ = 0;
  juce::Colour accent_ = tok::textDim;
  std::vector<std::pair<juce::String, std::vector<ParamId>>> groups_;
  std::vector<std::unique_ptr<juce::Component>> controls_;
  std::vector<std::pair<juce::String, juce::Rectangle<int>>> heads_;
};

// Panneau défilant (scroll local) contenant un ParamPanel.
class ScrollPanel : public juce::Component {
 public:
  ScrollPanel(UiContext& ctx, Density d = Density::S) : panel(ctx, d) {
    vp_.setViewedComponent(&panel, false);
    vp_.setScrollBarsShown(true, false);
    vp_.setScrollBarThickness(8);
    addAndMakeVisible(vp_);
  }
  void resized() override {
    vp_.setBounds(getLocalBounds());
    const int w = std::max(60, vp_.getWidth() - 10);
    panel.setSize(w, std::max(vp_.getHeight(), panel.preferredHeight(w)));
  }
  ParamPanel panel;
  juce::Viewport& viewport() { return vp_; }

 private:
  juce::Viewport vp_;
};

}  // namespace sbd::ui

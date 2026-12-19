// SUBDESTRUCKT — ARCH-UI-04-R2-P (étape 5, INC-11 b) — bulles d'aide : textes, langue, composition et fenêtre des bulles.
// Cahier des charges : docs/ARCH-UI-04-R2/P-BULLES-AIDE/CAHIER-DES-CHARGES.md (forme validée le 2026-12-03, textes validés
// page par page du 2026-12-04 au 2026-12-05). Une bulle a trois lignes : le nom en gras (libellé de la commande, puis son
// nom complet), une phrase, les gestes de la famille de la commande en texte secondaire ; puis, s'il y a lieu, une ligne
// d'état (INACTIVE, MIDI Learn, action d'UNDO, message entier, crête, autonomie). Français ou anglais : préférence de
// l'ordinateur (installateur, ENGINEERING › DIAGNOSTICS), anglais sans préférence, jamais dans un preset ni un projet.
// Derrière l'interrupteur UiContext::helpBubbles : éteint, les infobulles actuelles restent (getTipFor de JUCE).
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <string>
#include <vector>

namespace sbd::ui {

struct UiContext;

namespace help {

enum class Lang { En, Fr };

// préférence de langue des bulles : fichier help_language.txt dans le dossier de l'utilisateur, à côté de display.txt
// (G-03a). Anglais sans fichier, ou si le fichier est illisible ou invalide (décision du 2026-12-03). Fil message seulement ;
// valeur partagée par les éditeurs du processus (la bulle est composée à l'affichage : les éditeurs ouverts suivent), relue
// à l'ouverture de chaque éditeur (une autre application hôte la voit à sa prochaine ouverture d'éditeur).
class Prefs {
 public:
  static Lang language();
  static void setLanguage(Lang l);  // choix de l'utilisateur : écrit le fichier
  static void reload();
  static unsigned generation();
  static std::string path();
  static std::string defaultPath();
  static void setPathOverride(const std::string& p);  // tests : jamais le fichier réel de l'utilisateur
};

// ---- textes validés (table générée ui/r2/HelpTexts.inc, depuis R2P-TEXTES.csv)
struct Text {
  const char* ref;
  const char* family;
  const char* nameFr;
  const char* phraseFr;
  const char* nameEn;
  const char* phraseEn;
};
const std::vector<Text>& texts();
const Text* find(const juce::String& ref);

// ---- lignes des gestes, par famille de commande : lignes validées avec les textes de chaque page ; Segments, List,
// Rotate, CrossPad, Modes et ModesList validées le 2026-12-05 à 1 h 40 (cahier des charges §14)
enum class Gest {
  None,
  Detent, CrossPush, WaveMap, WaveView,
  Knob,          // bouton rotatif (NEXUS)
  Choice,        // sélecteur compact (MICRO CHOICE) et sélecteur en liste
  Segments,      // sélecteur à segments (SYNAPTIC TRACK, ENGINEERING › VOICE / TUNING)
  List,          // liste de JUCE (QUALITY, taille)
  BankList,      // liste des banques
  TopologyList,  // liste des topologies (TOPOLOGY…)
  Action,        // bouton d'action
  Switch,        // interrupteur (ARM, OPTIONS, DRONE, INSPECTOR)
  Flow,          // schéma SIGNAL FLOW
  EnvScreen,     // écran d'enveloppe
  CurveHandle,   // poignée de courbure
  LfoScreen,     // écran de LFO
  MxHeaders,     // MATRIX : en-têtes du tableau
  MxOn,          // MATRIX : ON
  MxList,        // MATRIX : SOURCE, CURVE, VIA, « … »
  MxAmount,      // MATRIX : AMOUNT
  MxDest,        // MATRIX : DESTINATION
  MxMode,        // MATRIX : MODE
  MxAdd,         // MATRIX : « + Add link »
  Peak,          // PEAK HOLD
  Tabs,          // onglets
  XyPad,         // pavé XY
  MacroName,     // nom de macro
  Grip,          // poignée de source de modulation (macros, enveloppes, LFO…)
  Rotate,        // écran tournant (prisme, onde FM)
  CrossPad,      // figure CROSS de PERFORMANCE
  Modes,         // sélecteur à segments du moniteur
  ModesList,     // le même en liste (libellés trop longs)
  BankGrid,      // R2-R : vignettes de BANK LAB
  BankHeader,    // R2-R : numéros de colonne et noms de table de BANK LAB
  BankDraw,      // R2-R : zone de dessin de BANK LAB
  Slider,        // R2-R : curseur à l'horizontale avec sa valeur (SEED, INTENSITY)
  TextField,     // R2-R : champ de texte (nom dans la bibliothèque)
  Orbit3D,       // R2-T : écran en 3D (prisme) : tourner, zoom à la molette, vue de face
  Enlarge,       // R2-T : écran agrandi au double-clic (MONITOR)
  TensorMicro,
  TensorAction,
  TensorStroke,
  Count
};
juce::String gestures(Gest g, Lang l);
juce::String modulatedExtra(Lang l);  // bouton modulé, en plus de la ligne du bouton

// ---- une bulle à montrer
struct Spot {
  juce::String ref;          // référence de R2P-TEXTES.csv (StableID d'un réglage, ou ui.*)
  juce::String caption;      // libellé montré sur la commande ; vide : le nom seul (première lettre en capitale)
  Gest gest = Gest::None;
  bool modulated = false;    // bouton modulé : ligne des gestes complétée (Alt+glisser, Maj+Alt+clic)
  juce::StringArray states;  // lignes d'état, déjà dans la langue
};

// composant à plusieurs bulles (onglets, tableau MATRIX) : bulle sous un point (coordonnées locales)
class Provider {
 public:
  virtual ~Provider() = default;
  virtual bool helpAt(juce::Point<int> local, Lang lang, Spot& out) const = 0;
};

// étiquette d'un composant sans classe propre (liste de JUCE, texte, bouton) : référence, gestes, libellé ; states donne
// les lignes d'état du moment (UNDO, message, crête, autonomie). Gardée dans les propriétés du composant.
using StateFn = std::function<juce::StringArray(Lang)>;
void tag(juce::Component& c, const juce::String& ref, Gest g, const juce::String& caption = {}, StateFn states = {});
bool tagged(const juce::Component& c);
juce::String textCaption();  // libellé = texte affiché du composant au moment de la bulle (bouton, texte, liste)

// texte composé (marqué pour SymbioticLook) ; vide si la référence n'a pas de texte
juce::String compose(const Spot& s, Lang l);
// bulle du composant sous la souris : premier composant lié en remontant les parents (réglage du registre, Provider,
// étiquette) ; faux si aucun
bool spotFor(UiContext& ctx, juce::Component& c, juce::Point<int> local, Lang l, Spot& out, juce::Component** owner = nullptr);
juce::String bubbleFor(UiContext& ctx, juce::Component& c, juce::Point<int> local, Lang l);
// La garde s'applique aussi aux enfants et au repli JUCE, jamais à la barre commune.
bool localHelpAllowed(const juce::Component& c);

// ---- forme du texte composé : marque, puis une ligne par élément ('N' nom, 'P' phrase, 'G' gestes, 'S' état)
constexpr juce::juce_wchar kMark = 0x01;
bool isComposed(const juce::String& tip);
juce::String plainText(const juce::String& tip);  // lignes sans marques (tests, captures)
struct Lines {
  juce::String name, phrase, gestures;
  juce::StringArray states;
};
Lines lines(const juce::String& tip);

// lignes validées par clé (table générée ui/r2/HelpLines.inc, depuis R2P-LIGNES.csv) ; part remplace « {} »
juce::String line(const char* key, Lang l);
juce::String line(const char* key, Lang l, const juce::String& part);
// textes d'état traduits (raisons d'inactivité connues, libellés des états)
juce::String inactiveLine(const juce::String& why, Lang l);
juce::String learnLine(int cc, Lang l);

// fenêtre des bulles de l'éditeur : nouvelles bulles si l'interrupteur est allumé, sinon infobulles de JUCE
class TooltipWindow : public juce::TooltipWindow {
 public:
  TooltipWindow(juce::Component* parent, UiContext& ctx, int delayMs) : juce::TooltipWindow(parent, delayMs), ctx_(ctx) {}
  juce::String getTipFor(juce::Component& c) override;
  // processus au premier plan (garde de JUCE pour les composants sans infobulle actuelle) ; les bancs, sans fenêtre au
  // premier plan, la remplacent
  static void setForegroundCheck(std::function<bool()> f);

 private:
  UiContext& ctx_;
};

}  // namespace help
}  // namespace sbd::ui

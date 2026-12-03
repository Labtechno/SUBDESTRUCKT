// SUBDESTRUCKT — ARCH-UI-04-R2-G — flux du signal réactif : données, scène et peintre (prototype de G-02, PT-04).
// Contrat (docs/ARCH-UI-04-R2/G-REACTIVE-FLOW/README.md ; TEL-01 à TEL-09) : ordre réel du moteur (Engine.cpp) — moteurs WT
// et FM (modulation CROSS entre eux), gain de l'enveloppe AMP, balance, chaînes locales (filtre Pre ou Post), Cross Audio,
// chaîne globale, gain de sortie et limiteur, crête du bloc à la sortie finale ; lecture seule ; activité seulement sur
// données publiées (classe A) ou dérivées exactement (classe B) ; aucun niveau par étage (classe D, non publié) ; aucune
// estimation (OD-07). En OFF : structure, types, valeurs de base et états logiques seulement. Le peintre n'écrit rien et
// n'anime rien : la cadence et les zones à redessiner appartiennent au consommateur.
// G-02 : prototype non branché dans l'éditeur (planches rendues par les tests) ; repris en G-03 s'il est retenu.
#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

#include "ui/r2/R2Style.h"

namespace sbd::r2::flow {

enum class Mode { Off, Reactive };

// Étage d'une chaîne (filtre ou processeur de destruction), dans l'ordre réel du moteur.
struct Stage {
  juce::String slot;          // « FLT », « DST1 », « DST2 »
  juce::String type;          // code du type chargé (« F1 », « N1 »…) ; « OFF » : étage sans effet
  bool off = true;
  int effParam = -1;          // ParamId dont l'Effective est montrée : premier paramètre de l'étage publié modulé, principal d'abord
  std::optional<float> eff;   // Effective normalisée 0..1 (T-11)
};

// Entrées : modèle réel (registre et topologie) et télémétrie publiée, lus par le consommateur (aucune écriture).
struct Data {
  // structure (registre, toujours disponible)
  std::array<Stage, 3> wt, fm, gl;  // ordre réel (Pre : FLT, DST1, DST2 ; Post : DST1, DST2, FLT)
  int crossMode = 0;                 // Cross Audio : 0 Mix, 1 Crossfade, 2 Ring, 3 AM
  bool amWtToFm = true;              // direction de l'AM
  float crossAmount = 0.0f;          // valeur de base 0..1
  float balance = 0.0f;              // valeur de base -1..1 (WT/FM Balance)
  float outGainDb = 0.0f;            // valeur de base
  bool limiter = false;
  bool crossRoutes = false;          // au moins une route CROSS présente (topologie)
  bool fmRoutes = false;             // au moins une route FM présente (topologie)
  // télémétrie : publiée (au moins un bloc) et courante (bloc récent, TelemetryWatch)
  bool published = false, live = false;
  juce::String unavailable;          // raison affichée sans mesure courante (B2-06)
  int note = -1;                     // T-03
  bool gate = false;                 // T-03
  float env = 0.0f;                  // T-06 niveau de l'enveloppe AMP 0..1
  std::array<float, 3> wtPos{};      // T-12 positions Effective X, Y, Z normalisées 0..1
  float fmDepth = 0.0f;              // T-13 max |profondeur effective| des routes FM présentes / 8 rad
  float crossDepth = 0.0f;           // T-13 max |profondeur effective| des routes CROSS présentes / étendue du paramètre
  bool fmFade = false, crossFade = false;  // T-15 : une route du réseau en fondu (gain de transition publié < 1)
  std::optional<float> balanceEff, crossAmountEff, outGainEff;  // T-11 Effective normalisée (destination publiée modulée)
  float peakDb = -120.0f;            // T-17 crête du dernier bloc, sortie finale (dBFS) : barre et lueur
  // R2-I (INC-10) : crête tenue par l'interface (lecture chiffrée, mention HOLD) ; absente : la lecture montre peakDb
  std::optional<float> peakHoldDb;
  bool limHit = false, elpHit = false, clipHit = false;  // T-20 : compteur augmenté depuis la lecture précédente
  // états (TEL-05) : trois sources distinctes, mêmes libellés qu'AUTONOMOUS STATES
  juce::String transportKey = "Transport", executionKey = "Execution", outputKey = "Output";
  juce::String transport, execution, output;
  bool authorized = false;
};

// Scène : éléments dessinés, chacun avec sa couche et le champ qu'il lit (contrôles RG-MOCK, zones de PT-04).
enum class Layer { Structure, Activity, States, Source };

struct Item {
  enum class Kind { Box, Hatch, Link, Glow, Text, Bar, Bars3, Ring, Chip, Led };
  Kind kind = Kind::Box;
  Layer layer = Layer::Structure;
  juce::Rectangle<float> box;           // emprise (boîte, texte, barre, anneau, pastille)
  juce::Rectangle<float> clip;          // texte : bloc qui le contient (contrôle de débordement)
  std::vector<juce::Point<float>> pts;  // liaison et lueur (polyligne, flèche au dernier point pour une liaison)
  juce::String text;
  float size = 12.0f;
  bool bold = false, mono = false;
  juce::Colour colour;
  float value = 0.0f;                   // barre, anneau, lueur : 0..1
  std::array<float, 3> values{};        // Bars3
  bool on = false;                      // pastille et témoin allumés ; barre en fondu (hachurée)
  int param = -1;                       // anneau : ParamId lu
  int stage = -1;                       // bloc d'étage : chaîne x 3 + étage (0 FLT, 1 DST1, 2 DST2) ; chaînes 0 WT, 1 FM, 2 GLOBAL (R2-M, M-3)
  const char* source = "registry";      // champ lu (« T-06 envelope »…), contrôle de provenance
};

struct Scene {
  Mode mode = Mode::Reactive;
  juce::Rectangle<float> area;
  std::vector<Item> items;
};

// Mise en page et éléments pour une zone de contenu (hauteur de conception : 96 px logiques, panneau de 124 px).
Scene flowScene(juce::Rectangle<float> area, const Data& d, Mode mode);
// Dessin (G-03b) : All = tout, dans l'ordre de la scène ; Static = tout sauf la couche Activity (structure, états, SRC :
// gardé en image par le consommateur) ; Activity = la couche Activity seule, par-dessus (les lueurs ne débordent pas sur
// les blocs) ; les éléments hors de la zone de rognage ne sont pas dessinés.
enum class Pass { All, Static, Activity };
void paintFlow(juce::Graphics& g, const Scene& s, Pass pass = Pass::All);
// G-03b : empreinte des éléments hors couche Activity (changement de structure, d'état, de mode ou de taille)
std::uint64_t staticSignature(const Scene& s);
// PT-04 : emprises des éléments de la couche Activity (élargies de la lueur) : ce qui change d'un rafraîchissement à
// l'autre pendant le jeu ; les états (couche States) ne changent qu'au changement d'état.
std::vector<juce::Rectangle<float>> changingZones(const Scene& s);
juce::Font fontOf(const Item& it);  // police d'un texte de la scène (contrôles)

}  // namespace sbd::r2::flow

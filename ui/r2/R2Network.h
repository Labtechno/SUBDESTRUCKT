// SUBDESTRUCKT — ARCH-UI-04-R2-F — vues NEURAL des trois réseaux : scènes et peintre partagé (prototype de F-02, PT-03).
// Contrat (R2-NEURAL-NETWORK-SPEC.md) : lecture seule du modèle réel (routes de Topology, profondeurs des paramètres,
// liens de ModMatrix) ; aucune activité inventée (profondeur effective, fondus et valeurs de sources seulement s'ils sont
// publiés par le moteur) ; positions de nœuds fixes, calculées par une grille et jamais par une simulation (NN-09, NN-10) ;
// aucun état propre à la vue n'est persisté. Le peintre n'écrit rien et n'anime rien.
// F-02 : prototype non branché dans l'éditeur (planches de maquette rendues par les tests) ; repris en F-03 s'il est retenu.
#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

#include "core/ModMatrix.h"
#include "core/Topology.h"
#include "ui/r2/R2Style.h"

namespace sbd::r2::net {

enum class Network { Fm, Cross, Matrix };
enum class LinkStyle { Organic, Orthogonal };  // choix C1 de F-02 (CROSS et matrice ; FM toujours en courbes)

struct Node {
  enum class Shape { Operator, Port, Source, Domain, Destination, Family };
  Shape shape = Shape::Operator;
  juce::String label;   // libellé fixe du nœud (NN-14)
  juce::String detail;  // détail discret : compteur, valeur
  juce::Colour colour;
  juce::Rectangle<float> box;  // emprise, coordonnées de la scène
  juce::Point<float> in, out;  // accroches d'arrivée et de départ des liaisons
  int key = -1;                // identité stable : nœud du graphe, port, source, destination (ParamId) ou domaine
  int group = -1;              // famille de source ou domaine de destination (matrice)
  bool linked = false;         // au moins une liaison présente
  bool dimmed = false;         // hors focus (matrice : nœuds sans lien avec le focus)
};

struct Link {
  int from = -1, to = -1;          // indices de nœuds de la scène
  std::uint32_t id = 0;            // StableRouteID ou StableModRouteID ; 0 : emplacement libre (liaison fantôme)
  int slot = -1;                   // emplacement FM / CROSS ; -1 pour la matrice
  float amount = 0.0f;             // |profondeur configurée| normalisée 0..1
  bool negative = false;           // profondeur < 0 (domaines bipolaires)
  std::optional<float> effective;  // |profondeur effective| normalisée, publiée et différente de la configurée
  float gain = 1.0f;               // fondu d'ajout ou de retrait (edgeGain publié) ; 1 hors transition
  bool delayed = false;            // classe D (T2)
  bool ghost = false;              // emplacement autorisé sans route (NN-27)
  bool inactive = false;           // lien de matrice inactif (ModInactive)
  int polarity = -1;               // matrice : 0 Centered, 1 Free ; -1 sans objet
  bool invert = false;
  int bundle = 1;                  // > 1 : faisceau de n liaisons (NN-13)
  bool mixedSign = false;          // faisceau aux profondeurs de signes différents
  bool touchesFocus = false;       // liaison du nœud au focus (NN-12)
  float lane = -1.0f;              // couloir vertical du tracé orthogonal (abscisse) ; < 0 : calculé au dessin
  juce::String text;               // libellé de focus : identité, profondeur, classe
  juce::Colour colour;
};

struct Scene {
  Network network = Network::Fm;
  LinkStyle style = LinkStyle::Organic;
  juce::Rectangle<float> area;
  std::vector<Node> nodes;
  std::vector<Link> links;
  struct Header {
    juce::String text;
    juce::Rectangle<float> box;
    juce::Colour colour;
  };
  std::vector<Header> headers;  // bloc WT de CROSS, familles et domaines de la matrice
  struct Fan {  // éventail d'un moyeu de faisceaux vers les membres du groupe d'arrivée (ports de WT, opérateurs)
    juce::Point<float> hub;
    std::vector<juce::Point<float>> ends;
    juce::Colour colour;
  };
  std::vector<Fan> fans;
  int focusNode = -1;           // indice de nœud au focus (-1 : aucun)
  std::uint32_t focusLink = 0;  // identité de la liaison sélectionnée (0 : aucune)
  float fade = 0.25f;           // NN-12 (seuil candidat)
  bool showAvailable = false;   // SHOW AVAILABLE (NN-27)
  int visibleLinks = 0;         // liaisons visibles avant regroupement
  bool bundled = false;         // au-delà du seuil de NN-13
  bool compact = false;         // matrice : familles de sources repliées (hauteur insuffisante pour 12 px)
};

// Entrées : modèle réel, lu par le consommateur (aucune écriture).
struct RouteData {
  std::vector<Route> routes;
  std::array<float, kMaxRoutes> base{};                    // profondeur configurée (paramètres *.depth)
  std::optional<std::array<float, kMaxRoutes>> effective;  // publiée seulement (télémétrie)
  std::optional<std::array<float, kMaxRoutes>> gain;       // publié seulement (télémétrie)
};

struct MatrixData {
  ModMatrixState state;
  std::vector<ModInactive> status;                         // modRouteStatus(state)
  std::optional<std::array<float, kNumModSources>> sources;  // valeurs publiées des sources (activité des nœuds)
};

struct ViewState {
  int focusKey = -1;            // nœud au focus, par identité stable (FM : 1..4 ; CROSS : nœud ou port ; matrice : source)
  int focusDomain = -1;         // matrice : domaine au focus
  std::uint32_t focusRoute = 0; // liaison sélectionnée
  bool showAvailable = false;
  LinkStyle style = LinkStyle::Organic;
  float fade = 0.25f;
  int bundleAbove = 24;
  juce::String filter;          // filtre texte (NN-11) ; vide : aucun
};

// Ordre stable des destinations de la matrice (NN-10) : une destination nouvelle est ajoutée en fin de son domaine ; une
// destination qui n'a plus de lien garde sa place (vide) jusqu'au compactage, qui n'a lieu que sur action explicite.
class MatrixLayout {
 public:
  static constexpr int kDomains = 7;
  void sync(const ModMatrixState& m);
  void compact();
  const std::array<std::vector<int>, kDomains>& order() const { return order_; }
  static int domainOf(ParamId id);  // 0 WT, 1 FM, 2 CROSS, 3 DST, 4 FLT, 5 ENV / LFO, 6 OUT
  static const char* domainName(int d);
  static juce::Colour domainColour(int d);

 private:
  std::array<std::vector<int>, kDomains> order_;
};

int sourceFamily(ModSource s);  // 0 MIDI, 1 ENV, 2 LFO, 3 RANDOM / CHAOS, 4 MACRO, 5 FOLLOWER, 6 Y2
const char* sourceFamilyName(int f);
constexpr int kSourceFamilies = 7;

Scene fmScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v);
Scene crossScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v);
Scene matrixScene(juce::Rectangle<float> area, const MatrixData& d, MatrixLayout& layout, const ViewState& v);

// Dessin d'une scène (fond, liaisons, nœuds, libellés). Libellés de liaison au focus seulement (NN-14).
// Couches (PT-03, mise en cache des parties fixes) : Static = en-têtes et éventails, sous les liaisons ; Links = liaisons ;
// Nodes = nœuds et étiquette de la liaison sélectionnée, au-dessus. All = les trois dans cet ordre.
enum class Layer { All, Static, Links, Nodes };
void paintScene(juce::Graphics& g, const Scene& s, Layer layer = Layer::All);

// Libellés de nœud de la scène (contrôles NN-14 et NN-16 des maquettes) : boîtes de texte et corps logique.
struct LabelBox {
  juce::Rectangle<float> box;
  float size = 0.0f;
};
std::vector<LabelBox> nodeLabels(const Scene& s);

}  // namespace sbd::r2::net

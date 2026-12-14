// SUBDESTRUCKT — ARCH-UI-04-R2-F — vues NEURAL des trois réseaux : scènes et peintre partagé (prototype de F-02, PT-03).
// Contrat (R2-NEURAL-NETWORK-SPEC.md) : lecture seule du modèle réel (routes de Topology, profondeurs des paramètres,
// liens de ModMatrix) ; aucune activité inventée (profondeur effective, fondus et valeurs de sources seulement s'ils sont
// publiés par le moteur) ; positions de nœuds fixes, calculées par une grille et jamais par une simulation (NN-09, NN-10) ;
// aucun état propre à la vue n'est persisté. Le peintre n'écrit rien et n'anime rien.
// F-02 : prototype non branché dans l'éditeur (planches de maquette rendues par les tests) ; repris en F-03 s'il est retenu.
#pragma once
#include <array>
#include <cstdint>
#include <map>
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
  // F-03d-0 (NN-02) : activité publiée, jamais estimée (NN-06) ; absente sans donnée publiée
  std::optional<float> activity;  // matrice : |valeur publiée| de la source, 0..1 (famille repliée : maximum de ses sources)
  std::optional<float> ring;      // matrice : Effective normalisée de la destination publiée modulée, 0..1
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
  bool inactive = false;           // lien de matrice inactif ou route FM/CROSS conservée, commutateur OFF
  int polarity = -1;               // matrice : 0 Centered, 1 Free ; -1 sans objet
  bool invert = false;
  int bundle = 1;                  // > 1 : faisceau de n liaisons (NN-13)
  bool mixedSign = false;          // faisceau aux profondeurs de signes différents
  bool touchesFocus = false;       // liaison du nœud au focus (NN-12)
  float lane = -1.0f;              // couloir vertical du tracé orthogonal (abscisse) ; < 0 : calculé au dessin
  juce::String text;               // libellé de focus : identité, profondeur, classe
  juce::String value;              // O-3 : profondeur écrite au milieu de la flèche (route présente ; vide : rien)
  juce::Rectangle<float> valueBox; // O-3 : place de la pastille (placeValueChips) ; vide : pas de pastille
  juce::Colour colour;
};

struct Scene {
  bool workflowNodes = false;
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
  bool chipAvoid = false;       // O-2e (MX-NET-01) : libellé de liaison placé hors des nœuds et des en-têtes
  struct Fan {  // éventail d'un moyeu de faisceaux vers les membres du groupe d'arrivée (ports de WT, opérateurs)
    juce::Point<float> hub;
    std::vector<juce::Point<float>> ends;
    juce::Colour colour;
  };
  std::vector<Fan> fans;
  int focusNode = -1;           // indice de nœud au focus (-1 : aucun)
  std::uint32_t focusLink = 0;  // identité de la liaison sélectionnée (0 : aucune)
  int focusSlot = -1;           // FM et CROSS (F-03) : emplacement sélectionné, route présente ou liaison fantôme (-1 : aucun)
  int hoverLink = -1;           // F-03 : indice de la liaison survolée (libellé au survol, NN-14) ; -1 : aucune
  float fade = 0.25f;           // NN-12 (seuil candidat)
  bool showAvailable = false;   // SHOW AVAILABLE (NN-27)
  int visibleLinks = 0;         // liaisons visibles avant regroupement
  bool bundled = false;         // au-delà du seuil de NN-13
  bool compact = false;         // matrice : familles de sources repliées (hauteur insuffisante pour 12 px)
  bool valueChips = false;      // O-3 : pastille de profondeur au milieu de chaque liaison présente (Link::value)
  int hotValue = -1;            // O-3 : liaison dont la pastille est saisie ou survolée (bord plein)
  bool plainLoop = false;       // O-3 : marque des liaisons retardées « ↺ » au lieu de « D » (mots simplifiés)
};

// Entrées : modèle réel, lu par le consommateur (aucune écriture).
struct RouteData {
  std::vector<Route> routes;
  std::array<float, kMaxRoutes> base{};                    // profondeur configurée (paramètres *.depth)
  std::optional<std::array<float, kMaxRoutes>> effective;  // publiée seulement (télémétrie)
  std::optional<std::array<float, kMaxRoutes>> gain;       // publié seulement (télémétrie)
};

struct MatrixData {
  std::vector<ParamId> modulatedDest;  // published flags, including when REACTIVE is off
  ModMatrixState state;
  std::vector<ModInactive> status;                         // modRouteStatus(state)
  std::optional<std::array<float, kNumModSources>> sources;  // valeurs publiées des sources (activité des nœuds)
  std::map<int, float> destEffective;                      // ParamId -> Effective normalisée 0..1 des destinations publiées modulées
};

struct ViewState {
  int focusKey = -1;            // nœud au focus, par identité stable (FM : 1..4 ; CROSS : nœud ou port ; matrice : source)
  int focusDomain = -1;         // matrice : domaine au focus
  std::uint32_t focusRoute = 0; // liaison sélectionnée
  int focusSlot = -1;           // FM et CROSS (F-03) : emplacement sélectionné (présent ou fantôme)
  int stateFilter = 0;          // 0 ALL, 1 ACTIVE (présentes ON), 2 INACTIVE (libres ou conservées OFF), 3 D (T2)
  bool showAvailable = false;
  LinkStyle style = LinkStyle::Organic;
  float fade = 0.25f;
  int bundleAbove = 24;
  juce::String filter;          // filtre texte (NN-11) ; vide : aucun
  bool workflowNodes = false;  // Engineering reference: readable full-page operators and WT ports
  bool domainCards = false;    // MATRIX: named domain cards, keeping every individual destination and route
  bool plainWords = false;      // page MATRIX (O-2e, MX-NET-01) : libellés du tableau, sans mots d'ENGINEERING ; libellé hors des nœuds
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

int sourceFamily(ModSource s);  // 0 MIDI, 1 ENV, 2 LFO, 3 RANDOM / CHAOS, 4 MACRO, 5 FOLLOWER, 6 Y2, 7 TENSOR
const char* sourceFamilyName(int f);
constexpr int kSourceFamilies = 8;

Scene fmScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v);
Scene crossScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v);
Scene matrixScene(juce::Rectangle<float> area, const MatrixData& d, MatrixLayout& layout, const ViewState& v);
// libellé d'une liaison (choisie ou survolée) : rectangle où il est dessiné (NN-14 ; O-2e : hors des nœuds si chipAvoid ;
// O-3 : avec les pastilles de profondeur, hors des nœuds, des en-têtes et à kLabelChipGap px au moins de toute pastille)
inline constexpr float kLabelChipGap = 3.0f;
juce::Rectangle<float> linkChipRect(const Scene& s, const Link& l);
// O-3 : pastille de profondeur d'une liaison (milieu du tracé) ; vide si la liaison n'en porte pas
juce::Rectangle<float> valueChipRect(const Scene& s, int index);
int hitValueChip(const Scene& s, juce::Point<float> p);  // pastille de profondeur sous le point (-1 : aucune)
// O-3 (MO3-LAY-01) : place les pastilles le long de chaque liaison, au plus près du milieu, sans toucher un nœud, un
// en-tête ni une autre pastille ; une liaison sans place libre n'a pas de pastille (sa valeur reste dans la carte et le libellé)
void placeValueChips(Scene& s);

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

// ---- F-03 (production) : lecture de la scène par la vue interactive et par les tests (aucun dessin)
// Style d'une liaison (spec §2, NN-01), règle unique appliquée par le peintre : épaisseur, opacité (fondu compris, hors
// estompage du focus), pointillé fin (libre, inactif), tirets longs (négatif), pointe creuse, chevron (libre), marque D.
struct LinkLook {
  float width = 1.0f, alpha = 1.0f;
  bool dotted = false, longDash = false, hollowArrow = false, chevron = false, badgeD = false;
  int origin = 0;    // matrice (spec §2, polarités) : 1 losange plein (Centered), 2 losange creux (Free) ; 0 sans marque
  bool inv = false;  // matrice : marque « INV »
};
LinkLook linkLook(const Link& l);
// Activité d'un nœud telle que le peintre la dessine (F-03d-0, NN-02) : barre de niveau et halo du port (sources et
// familles, 0..1), anneau Effective (destinations, fraction de l'arc de 270°) ; -1 : rien de dessiné.
struct NodeLook {
  float bar = -1.0f, halo = -1.0f, ring = -1.0f;
};
NodeLook nodeLook(const Node& n);
bool linkDrawn(const Scene& s, const Link& l);                       // liaison dessinée (fantômes : SHOW AVAILABLE, focus, sélection)
int selectedLink(const Scene& s);                                     // indice de la liaison sélectionnée (-1 : aucune)
float linkOpacity(const Scene& s, int index);                         // facteur d'estompage appliqué (NN-12) : 1 ou s.fade
int labelChips(const Scene& s);                                       // pastilles de libellé de liaison dessinées (NN-14)
inline constexpr float kPortDotHit = 9.0f;                            // O-3 : rayon de prise du point d'une rangée de WT (dessiné : 4 px)
int hitNode(const Scene& s, juce::Point<float> p);                    // nœud sous le point (-1 : aucun) ; rangée de WT : cadre ou son point
int hitLink(const Scene& s, juce::Point<float> p, float tolerance);   // liaison dessinée la plus proche à moins de `tolerance` px
juce::Point<float> linkPoint(const Scene& s, int index, float t);     // point du tracé (t de 0 à 1, longueur)
std::vector<int> nodeLinkOrder(const Scene& s, int node);              // liaisons dessinées qui touchent le nœud, par emplacement

}  // namespace sbd::r2::net

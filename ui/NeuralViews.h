#pragma once
// R2-F (F-03) — outils réseau d'ENGINEERING en production : vue NEURAL (peintre R2Network), carte de focus, vue TABLE
// (liste à colonnes), barre (bascule NEURAL / TABLE, filtres, SHOW AVAILABLE). Spécification : R2-NEURAL-NETWORK-SPEC.md
// (NN-01 à NN-27) ; maquettes validées par le propriétaire en F-02 ; protocole de F-03a (README de F-NEURAL-NETWORK).
//
// Règles : les deux vues lisent le même modèle (routes compilées, paramètres de profondeur, télémétrie publiée) et écrivent
// par les mêmes chemins (commandes liées ContinuousControl, transactions applyTopology) ; aucun état propre à une vue n'est
// persisté (choix de vue, sélection, filtres : état d'interface de l'éditeur). Aucun nœud ne bouge (grille fixe).

#include <juce_gui_basics/juce_gui_basics.h>

#include <array>
#include <memory>
#include <vector>

#include "core/Topology.h"
#include "ui/Components.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Network.h"

namespace sbd::ui {

class NetworkTool;

// Textes validés des routes (référentiel : eng.matrix.add, eng.matrix.remove, eng.matrix.preview, eng.matrix.port).
// Définis dans EngineeringView.cpp, où sont leurs littéraux inventoriés (M-1, microcopie).
juce::String netRouteAddText();             // « + ROUTE »
juce::String netRouteRemoveText();          // « − ROUTE »
juce::String netPreviewText(bool delayed);  // « OFF · ADD: D » ou « OFF · ADD: I »
juce::String netPortHeader(int port);       // « WT FREQ », « WT X »…
juce::String netRouteTip(bool present);     // infobulle des touches de route (retrait ou ajout, transaction validée)
juce::String netNoRouteText();              // « no route: depth kept, no effect » (profondeur d'une route absente)

// ---------------------------------------------------------------- vue NEURAL
class NeuralView : public juce::Component {
 public:
  explicit NeuralView(NetworkTool& tool);
  void setMount(const sbd::r2::HudMount& m);
  juce::Rectangle<float> sceneArea() const { return area_; }  // zone de la scène (contenu de la monture, marges retirées)
  void setScene(sbd::r2::net::Scene s);
  const sbd::r2::net::Scene& scene() const { return scene_; }
  int paintCount() const { return paints_; }          // dessins effectifs
  int repaintRequests() const { return requests_; }   // demandes de repeint par changement de scène (GS-03 : aucune au repos)

  void paint(juce::Graphics&) override;
  void resized() override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  NetworkTool& tool_;
  sbd::r2::HudMount mount_;
  juce::Rectangle<float> area_;
  sbd::r2::net::Scene scene_;
  int paints_ = 0, requests_ = 0;
};

// ---------------------------------------------------------------- carte de focus
class RouteFocusCard : public juce::Component {
 public:
  explicit RouteFocusCard(NetworkTool& tool);
  void update();  // relit la sélection et les données de l'outil
  const juce::String& title() const { return title_; }
  const std::vector<std::pair<juce::String, juce::String>>& rows() const { return rows_; }
  juce::String row(const juce::String& key) const;
  ContinuousControl* depth() { return depth_.get(); }  // commande liée de la route sélectionnée (nullptr : aucune)
  ActionCell& editKey() { return edit_; }
  ActionCell& routeKey() { return route_; }
  int boundSlot() const { return slot_; }

  void paint(juce::Graphics&) override;
  void resized() override;

 private:
  NetworkTool& tool_;
  int slot_ = -1;
  std::unique_ptr<ContinuousControl> depth_;
  ActionCell edit_, route_;
  juce::String title_;
  std::vector<std::pair<juce::String, juce::String>> rows_;
  int depthRow_ = -1;  // rangée sous laquelle la commande de profondeur est posée
};

// ---------------------------------------------------------------- vue TABLE (liste à colonnes)
// commande de profondeur d'une route : NEXUS Micro, libellé courant de l'ancienne cellule (le référentiel le rend « DEPTH »)
std::unique_ptr<ContinuousControl> makeDepthControl(UiContext& c, int slot);

class RouteRow : public juce::Component {
 public:
  RouteRow(NetworkTool& tool, int slot);
  int slot() const { return slot_; }
  void update();
  ContinuousControl& depth() { return *depth_; }
  ActionCell& action() { return action_; }
  const juce::String& routeText() const { return route_; }
  const juce::String& classText() const { return cls_; }
  const juce::String& statusText() const { return status_; }
  const juce::String& idText() const { return id_; }
  bool selected() const { return selected_; }

  void paint(juce::Graphics&) override;
  void resized() override;
  void mouseDown(const juce::MouseEvent&) override;

 private:
  NetworkTool& tool_;
  int slot_;
  std::unique_ptr<ContinuousControl> depth_;
  ActionCell action_;
  juce::String route_, cls_, status_, id_;
  bool present_ = false, selected_ = false;
};

class RouteTableView : public juce::Component {
 public:
  explicit RouteTableView(NetworkTool& tool);
  static juce::StringArray headers();  // SOURCE → DEST, DEPTH, CLASS, STATUS, ID, (action)
  static std::array<float, 6> columns(float width);  // largeurs des colonnes (partagées par l'en-tête et les rangées)
  int columnCount() const { return cols_; }          // une liste, ou deux côte à côte quand la largeur le permet
  void update();                                      // textes, sélection, filtres (rangées masquées)
  std::vector<RouteRow*> rows() const;
  RouteRow* rowFor(int slot) const;
  void scrollToSlot(int slot);
  int contentHeight() const;

  void paint(juce::Graphics&) override;
  void resized() override;

 private:
  NetworkTool& tool_;
  juce::Viewport vp_;
  juce::Component content_;
  std::vector<std::unique_ptr<RouteRow>> rows_;
  int cols_ = 1;
 public:
  // rangée : profondeur = NEXUS Micro « DEPTH » du référentiel validé (ENGINEERING / FM NETWORK, gabarit 64 x 74)
  static constexpr int kHeadH = 26, kTopPad = 6, kRowH = 76, kTwoColumnsFrom = 1000;
};

// ---------------------------------------------------------------- outil réseau (FM NETWORK en F-03a)
class NetworkTool : public juce::Component {
 public:
  enum class Kind { Fm, Cross };  // outils 0 et 1 d'ENGINEERING ; la matrice (F-03c) a son propre outil
  NetworkTool(UiContext& c, Kind kind);
  ~NetworkTool() override;

  // vues (NN-20, NN-23) : 0 NEURAL, 1 TABLE ; mémoire dans UiContext (jamais dans le preset)
  int view() const { return view_; }
  void setView(int v);
  void tick();                             // lecture du modèle ; reconstruction et repeint seulement si quelque chose change
  int minimumHeight(int width) const;      // hauteur minimale de l'outil pour la largeur donnée

  // sélection (NN-19) : emplacement de route (présent ou libre) et nœud au focus (clé 1..4 en FM)
  int selectedSlot() const { return slot_; }
  int focusKey() const { return focusKey_; }
  void selectSlot(int slot, bool keepNode = false);
  void focusNode(int key);
  void clearLink();
  void clearSelection();
  void setHover(int linkIndex);

  // actions (chemins existants seulement : applyTopology, commande liée)
  void addRoute(int slot);
  void removeRoute(int slot);
  void editDepth();

  // lecture du modèle
  bool present(int slot) const;
  std::uint32_t routeId(int slot) const;
  bool delayed(int slot) const;  // classe de la route présente, ou classe annoncée si elle était ajoutée
  juce::String classToken(int slot) const;   // « I », « D (T2) », « ADD: I », « ADD: D (T2) » (NN-24)
  juce::String statusToken(int slot) const;  // « ON », « ON · 0 », « FADE », « OFF » (spec §2)
  juce::String routeName(int slot) const;    // « OP2 → OP1 », « OP1 → FB », « WT → OP1 », « OP2 → WT X »
  juce::String linkText(int slot) const;     // libellé de liaison (survol, focus) : nom, profondeur, classe, identité
  std::pair<int, int> endKeys(int slot) const;  // clés des nœuds de départ et d'arrivée dans la scène
  juce::String nodeTitle(int key) const;
  Kind kind() const { return kind_; }
  bool belongs(int slot) const;              // emplacement de ce réseau
  std::vector<int> slots() const;            // emplacements du réseau, ordre des emplacements
  bool passesFilters(int slot) const;        // filtre d'état et filtre texte (NN-11)
  const sbd::r2::net::RouteData& data() const { return data_; }
  UiContext& context() { return ctx_; }
  int toolIndex() const { return static_cast<int>(kind_); }  // 0 FM (F-03b : 1 CROSS)
  int stateFilter() const { return stateFilter_; }
  bool showAvailable() const { return showAvail_; }
  int rebuilds() const { return rebuilds_; }
  int dataRevision() const { return revision_; }  // nombre de changements des données lues (signature quantifiée)

  // composants (tests et navigation)
  NeuralView& neural() { return neural_; }
  RouteFocusCard& card() { return card_; }
  RouteTableView& table() { return table_; }
  TabStrip& viewSwitch() { return viewTabs_; }
  TabStrip& stateTabs() { return stateTabs_; }
  ActionCell& availableKey() { return avail_; }
  juce::TextEditor& filterField() { return filter_; }
  // commande supplémentaire de la barre (FM : topologie préréglée, gardée par EngineeringView avec ses textes)
  void setBarExtra(juce::Component* c, int width);
  juce::Component* barExtra() const { return extra_; }
  juce::Label& counter() { return counter_; }
  juce::Label& hint() { return hint_; }

  void resized() override;

 private:
  void readData(sbd::r2::net::RouteData& d) const;
  void rebuild();         // scène, carte, table : depuis les données et l'état de vue
  void syncInspector();   // NN-19 : paramètre de profondeur de l'emplacement sélectionné
  int layoutBar(juce::Rectangle<int>* area, bool apply);  // barre en rangées ; renvoie sa hauteur

  UiContext& ctx_;
  Kind kind_;
  int view_ = 0, slot_ = -1, focusKey_ = -1, hover_ = -1, stateFilter_ = 0, rebuilds_ = 0, revision_ = 0;
  bool showAvail_ = false;
  ParamId lastInspected_ = ParamId::Count;
  sbd::r2::net::RouteData data_;
  bool hasData_ = false;
  std::vector<long long> signature_;  // données quantifiées (changement = repeint)

  TabStrip viewTabs_, stateTabs_;
  juce::Component* extra_ = nullptr;
  int extraW_ = 0;
  ActionCell avail_;
  juce::TextEditor filter_;
  juce::Label counter_, hint_;
  NeuralView neural_;
  RouteFocusCard card_;
  RouteTableView table_;
};

}  // namespace sbd::ui

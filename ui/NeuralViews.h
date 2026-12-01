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
#include <cstdint>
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

// Hôte d'une vue NEURAL (outil FM ou CROSS, ou matrice de MODULATION) : la vue lit la scène et délègue sélection et
// écritures ; les indices de liaison sont ceux de la scène affichée.
class NeuralHost {
 public:
  virtual ~NeuralHost() = default;
  virtual UiContext& context() = 0;
  virtual int toolIndex() const = 0;
  virtual void hostFocusNode(int key) = 0;
  virtual void hostSelectLink(int linkIndex, bool keepNode) = 0;  // un faisceau met sa source au focus (NN-13)
  virtual void hostClearLink() = 0;
  virtual void hostClearSelection() = 0;
  virtual void hostSetHover(int linkIndex) = 0;
  virtual bool hostLinkPresent(int linkIndex) const = 0;  // faux : liaison libre (fantôme)
  virtual void hostActivate(int linkIndex) = 0;           // Entrée, double-clic : éditer la profondeur ou ajouter
  virtual void hostRemove(int linkIndex) = 0;             // Suppr : retrait par transaction validée
};

// ---------------------------------------------------------------- vue NEURAL
// R2-G (G-03c, réserve ENG-2, décision du propriétaire) : le dessin complet de la vue (monture, scène, anneau de focus) est
// gardé en image tant que la scène ne change pas. Une scène nouvelle est dessinée directement (aucun surcoût au jeu) ; dès
// que la même scène est redessinée (fenêtre exposée, retour d'onglet, rendu complet), l'image est faite une fois puis posée.
// L'image couvre l'intérieur du verre (opaque) et y est recopiée sans mélange, alignée sur les pixels physiques ; le bord
// (encadrement, coins arrondis) est dessiné directement autour d'elle : rendu identique, pixel pour pixel, au dessin direct
// aux échelles entières. Monture plate seulement (verre opaque). L'image est rendue dès que la vue est masquée.
class NeuralView : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  NeuralView(NeuralHost& host, const juce::String& title);
  void setMount(const sbd::r2::HudMount& m);
  juce::Rectangle<float> sceneArea() const { return area_; }  // zone de la scène (contenu de la monture, marges retirées)
  void setScene(sbd::r2::net::Scene s);
  const sbd::r2::net::Scene& scene() const { return scene_; }
  int paintCount() const { return paints_; }          // dessins effectifs
  int repaintRequests() const { return requests_; }   // demandes de repeint par changement de scène (GS-03 : aucune au repos)
  // G-03c : image gardée (activée par défaut ; désactivée : dessin direct à chaque fois, pour les relevés NN-25 et RG-ENG2)
  void setImageCache(bool on);
  bool imageCache() const { return cacheOn_; }
  int imageBuilds() const { return builds_; }  // images faites
  int imageBlits() const { return blits_; }    // dessins posés depuis l'image
  juce::Rectangle<int> imageZone() const { return img_.isValid() ? imgKey_.device : juce::Rectangle<int>(); }    // zone recopiée (pixels physiques)
  juce::Rectangle<int> imageCanvas() const { return img_.isValid() ? img_.getBounds() : juce::Rectangle<int>(); }  // image allouée
  void releaseMountCache() override;
  bool holdsMountCache() const override { return img_.isValid(); }

  void paint(juce::Graphics&) override;
  void resized() override;
  void visibilityChanged() override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  // G-03c : clé de l'image (génération de la scène, de la monture et de la taille ; focus ; échelle ; origine et zone en
  // pixels physiques)
  struct ImageKey {
    std::uint64_t gen = 0;
    bool focus = false;
    float scale = 0.0f, ox = 0.0f, oy = 0.0f;
    juce::Rectangle<int> device;
    int canvasH = 0;
    bool operator==(const ImageKey& o) const {
      return gen == o.gen && focus == o.focus && juce::exactlyEqual(scale, o.scale) && juce::exactlyEqual(ox, o.ox) && juce::exactlyEqual(oy, o.oy) && device == o.device &&
             canvasH == o.canvasH;
    }
  };
  struct ImagePlan {
    ImageKey key;
    float scale = 1.0f;
    juce::Point<float> origin;     // origine de la vue en pixels physiques (même transformation que le contexte)
    juce::Rectangle<int> device;   // zone recopiée, en pixels physiques (entiers, dans le verre opaque)
    juce::Rectangle<int> inner;    // zone locale entière contenue dans la zone recopiée (exclue du dessin du bord)
    int canvasH = 0;               // hauteur de l'image : celle de la fenêtre en pixels physiques (CoreGraphics : même retournement)
  };
  bool planImage(juce::Graphics& g, ImagePlan& plan) const;
  void paintDirect(juce::Graphics& g);
  void record(juce::Graphics& g, std::int64_t t0);

  NeuralHost& tool_;
  sbd::r2::HudMount mount_;
  juce::Rectangle<float> area_;
  sbd::r2::net::Scene scene_;
  int paints_ = 0, requests_ = 0;
  std::uint64_t gen_ = 1;
  bool cacheOn_ = true;
  juce::Image img_;
  ImageKey imgKey_, lastKey_;
  int builds_ = 0, blits_ = 0;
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

// ---------------------------------------------------------------- outil MODULATION (F-03c) : interface publique
// L'outil est défini dans EngineeringView.cpp (avec la liste de la matrice et ses textes inventoriés) ; cette interface
// donne sa lecture et ses commandes aux tests et à la navigation.
class MatrixToolApi {
 public:
  virtual ~MatrixToolApi() = default;
  virtual int view() const = 0;
  virtual void setView(int v) = 0;
  virtual std::uint32_t selectedLink() const = 0;
  virtual void selectLink(std::uint32_t id, bool keepNode) = 0;
  virtual int focusKey() const = 0;
  virtual int rebuilds() const = 0;
  virtual int dataRevision() const = 0;
  virtual NeuralView& neuralView() = 0;
  virtual NeuralHost& host() = 0;
  virtual juce::String cardTitle() const = 0;
  virtual juce::String cardRow(const juce::String& key) const = 0;
  virtual juce::Slider* cardDepth() = 0;
  virtual juce::Button* cardLock() = 0;
  virtual juce::Button* cardRemove() = 0;
  virtual std::vector<std::uint32_t> tableIds() const = 0;  // liens montrés par la liste (filtres appliqués)
  virtual juce::StringArray tableHeaders() const = 0;
  virtual juce::Component* tableRow(std::uint32_t id) = 0;
  virtual juce::Slider* rowDepth(std::uint32_t id) = 0;
  virtual juce::Button* rowLock(std::uint32_t id) = 0;
  virtual juce::Button* rowRemove(std::uint32_t id) = 0;
  virtual juce::String rowStatus(std::uint32_t id) const = 0;
  virtual juce::Button* rowOn(std::uint32_t id) = 0;  // bascule « actif » de la rangée (F-03d, NN-27)
  virtual juce::ComboBox& addSourceSelector() = 0;    // sélecteur d'ajout existant de TABLE (F-03d, NN-03)
  virtual juce::ComboBox& addDestSelector() = 0;
  virtual juce::Button& addKey() = 0;
  virtual bool rowSelected(std::uint32_t id) const = 0;
  virtual TabStrip& viewTabs() = 0;
  virtual TabStrip& stateFilterTabs() = 0;
  virtual juce::TextEditor& filterText() = 0;
  virtual ActionCell& addLinkKey() = 0;
};

// ---------------------------------------------------------------- outil réseau (FM NETWORK en F-03a)
class NetworkTool : public juce::Component, public NeuralHost {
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
  UiContext& context() override { return ctx_; }
  int toolIndex() const override { return static_cast<int>(kind_); }  // 0 FM, 1 CROSS
  void hostFocusNode(int key) override { focusNode(key); }
  void hostSelectLink(int linkIndex, bool keepNode) override;
  void hostClearLink() override { clearLink(); }
  void hostClearSelection() override { clearSelection(); }
  void hostSetHover(int linkIndex) override { setHover(linkIndex); }
  bool hostLinkPresent(int linkIndex) const override;
  void hostActivate(int linkIndex) override;
  void hostRemove(int linkIndex) override;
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
  bool showAvail_ = false, pending_ = false;  // pending_ : reconstruction différée tant que l'outil est masqué (GC-01, GP-06)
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

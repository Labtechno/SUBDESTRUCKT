// SUBDESTRUCKT — UI — moniteurs (V1-UI-UX-DESIGN §5) : données réelles uniquement, mesure et dessin hors thread
// audio, cadence de l'éditeur (30 Hz), désactivés quand masqués.
//  - Scope / Spectre (EC-01) : point de prélèvement = SORTIE FINALE du plugin (après gain de sortie, limiteur et rampe
//    PANIC ; Engine.cpp), somme mono (L+R)/2, une valeur sur deux sans filtre (fs/2) ; spectre INDICATIVE (EC-02 :
//    FFT côté UI de la capture décimée, bande 20 Hz - fs/4, repliement possible). Cybernetic HUD R1 (B2-03.5).
//  - XY : grille de la banque active, positions Base et Effective (Z n'est pas une dimension : barre séparée).
//  - Réseau FM/CROSS : graphe compilé réel (nœuds, arêtes, classes I/D, profondeur Effective, gain de transition).
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <array>
#include <functional>
#include <memory>
#include <vector>

#include "plugin/PluginProcessor.h"
#include "ui/HelpBubbles.h"
#include "ui/TelemetryWatch.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Painters.h"

namespace sbd::ui {

class ScopeView : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit ScopeView(SubdestrucktProcessor& p);
  void refresh();
  void paint(juce::Graphics&) override;
  void setSpectrum(bool s) {
    spectrum_ = s;
    repaint();
  }
  bool spectrum() const { return spectrum_; }
  sbd::r2::DisplayData hudData() const;  // données publiées affichées par le HUD (tests HUD-SRC)
  void setWatch(const TelemetryWatch* w) { watch_ = w; }  // B2-06 : disponibilité des mesures (nullptr : toujours courante)
  TelAvail avail() const { return watch_ != nullptr ? watch_->state() : TelAvail::Live; }

 private:
  SubdestrucktProcessor& proc_;
  const TelemetryWatch* watch_ = nullptr;
  TelAvail shownAvail_ = TelAvail::Live;
  std::vector<float> buf_ = std::vector<float>(2048, 0.0f);
  std::vector<float> mag_ = std::vector<float>(1024, -120.0f);
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  bool spectrum_ = false;
  std::uint32_t lastWrite_ = ~0u;  // index d'écriture lu au dernier rafraîchissement (repeint seulement sur données neuves)
};

class XYView : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit XYView(SubdestrucktProcessor& p);
  ~XYView() override;
  void refresh();
  // R2-J (INC-02) : afficheur pilotable. Glisser dans le plan : WT X et WT Y en un geste ; glisser sur la jauge : WT Z ;
  // Maj : fin ; double-clic : valeurs par défaut. Mêmes gestes hôte (automation, Undo) que les commandes.
  void enablePilot();
  bool pilot() const { return pilot_ != nullptr; }
  bool inGesture() const { return drag_ != 0; }
  void closeGesture();
  juce::Rectangle<float> plotBox() const;  // plan XY (coordonnées locales)
  juce::Rectangle<float> zBox() const;     // zone active de la jauge Z
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void visibilityChanged() override {
    if (!isVisible()) closeGesture();
  }
  bool effectiveShown() const { return eff_; }  // G-03a (RG-OFF) : point Effective dessiné
  void paint(juce::Graphics&) override;
  juce::String sourceText() const;  // source affichée (B2-06, TEL-SRC)

 private:
  SubdestrucktProcessor& proc_;
  float bx_ = 0, by_ = 0, ex_ = 0, ey_ = 0, z_ = 0;
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  int nx_ = 1, ny_ = 1;
  bool fresh_ = false;  // au moins un rafraîchissement fait (premier rendu toujours invalidé)
  bool eff_ = true;     // G-03a : point Effective montré (REACTIVE) ; OFF : base seule
  struct Pilot;  // liaisons de paramètre WT X, Y, Z (définies dans Monitors.cpp)
  std::unique_ptr<Pilot> pilot_;
  int drag_ = 0;  // 0 : aucun geste ; 1 : plan XY ; 2 : jauge Z
  juce::Point<float> start_;
  float sx_ = 0.0f, sy_ = 0.0f, sz_ = 0.0f;
};

// R2-K (K-3) : « écran X-Y » de la wavetable, à la manière d'un oscilloscope en mode X-Y (décision du propriétaire du
// 2026-12-02). Réticule = réglage (Base), glissé à la souris ; point = position réellement jouée (Effective publiée) ;
// trace rémanente = positions réellement lues pendant les dernières secondes (jamais interpolées ni simulées) ;
// grille = formes (lignes verticales) et tables (lignes horizontales) de la banque active.
// Aucun repeint quand rien ne bouge ; trace arrêtée et effacée en REACTIVE OFF.
class XyScope : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  struct Sample {
    float x = 0.0f, y = 0.0f;
    double t = 0.0;  // ms (horloge de la vue)
  };
  static constexpr double kTrailMs = 3000.0;  // durée de rémanence
  explicit XyScope(SubdestrucktProcessor& p);
  ~XyScope() override;
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  void refresh();                                // cadence de l'éditeur
  void setClock(std::function<double()> nowMs);  // horloge injectée (tests) ; par défaut l'horloge système
  bool inGesture() const { return dragging_; }
  void closeGesture();
  juce::Rectangle<float> plotBox() const;
  const std::vector<Sample>& trail() const { return trail_; }
  int gridColumns() const { return nx_; }
  int gridRows() const { return ny_; }
  int repaintsAsked() const { return repaints_; }  // demandes de repeint faites par refresh (RK-XY-01, RK-COST-01)
  bool effectiveShown() const { return eff_; }
  float shownX() const { return bx_; }  // réglage affiché par le réticule (Base), relu au dernier rafraîchissement
  float shownY() const { return by_; }
  juce::String sourceText() const;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void visibilityChanged() override {
    if (!isVisible()) closeGesture();
  }
  void paint(juce::Graphics&) override;

 private:
  struct Pilot;
  SubdestrucktProcessor& proc_;
  std::unique_ptr<Pilot> pilot_;
  std::function<double()> clock_;
  sbd::r2::HudMountCache mount_;
  std::vector<Sample> trail_;
  float bx_ = 0.0f, by_ = 0.0f, ex_ = 0.0f, ey_ = 0.0f;
  int nx_ = 1, ny_ = 1, repaints_ = 0;
  bool eff_ = true, fresh_ = false, dragging_ = false;
  juce::Point<float> start_;
  float sx_ = 0.0f, sy_ = 0.0f;
};

// R2-I (INC-04) : géométrie du réseau FM / CROSS et étiquettes des liaisons. Fonction pure (aucun composant, aucun
// rendu) : ronds des nœuds, tracé de chaque liaison, étiquettes « SOURCE → DESTINATION » posées sans chevauchement.
// Liaisons entre opérateurs (même axe vertical) : arcs distincts, l'aller d'un côté de l'axe et le retour de l'autre,
// arc plus ample quand la liaison saute un opérateur. Liaisons avec WT : tracé 0.4.1 inchangé.
struct NetworkLayout {
  static constexpr float kNodeRadius = 13.0f;  // rond d'un nœud
  static constexpr float kLabelPx = 10.0f;     // corps des étiquettes (plancher du Design System : 9,5 px)
  static constexpr float kLabelH = 14.0f;
  juce::Rectangle<float> content;                     // zone de contenu de la monture
  std::array<juce::Point<float>, kNumNodes> nodes{};  // centres des ronds
  struct Link {
    juce::Point<float> from, ctrl, to;  // courbe quadratique
    bool loop = false;                  // rétroaction d'un opérateur sur lui-même : cercle loopBox
    juce::Rectangle<float> loopBox;
    juce::Point<float> at(float t) const {  // point de la courbe, t de 0 (source) à 1 (destination)
      const float u = 1.0f - t;
      return from * (u * u) + ctrl * (2.0f * u * t) + to * (t * t);
    }
  };
  std::vector<Link> links;  // une par route, dans le même ordre
  struct Label {
    int route = -1;  // indice de la route
    juce::String text;
    juce::Rectangle<float> box;
  };
  std::vector<Label> labels;       // étiquettes posées
  int unlabelled = 0;              // liaisons sans place libre : indicateur « +N », jamais d'étiquette en chevauchement
  juce::Rectangle<float> moreBox;  // emplacement réservé de l'indicateur « +N »
};
juce::String networkLinkText(const Route& r);  // « OP2 → OP1 », « OP1 → WT.FREQ »
juce::String networkLinkTextShort(const Route& r);  // R2-K : « 2→1 », « 1→WT.FREQ » (réseau réduit, forme longue sans place)
NetworkLayout computeNetworkLayout(juce::Rectangle<float> content, const std::vector<Route>& routes);

struct UiContext;
class ParamLink;

class NetworkView : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit NetworkView(SubdestrucktProcessor& p);
  explicit NetworkView(UiContext& c);  // R2-O (O-3) : modifiable sur place quand l'interrupteur netEdit est allumé
  ~NetworkView() override;
  void refresh();
  // ---- R2-O (O-3) : gestes (tirer d'un rond à un autre, profondeur sur l'étiquette survolée, clic droit)
  bool editable() const;
  int nodeAt(juce::Point<float> p) const;   // rond sous le point (nœud du graphe, -1 : aucun)
  int labelAt(juce::Point<float> p) const;  // route dont l'étiquette est sous le point (indice de route, -1 : aucune)
  int routeAt(juce::Point<float> p) const;  // route dont l'étiquette ou le tracé est sous le point (-1 : aucune)
  const std::vector<Route>& routes() const { return routes_; }
  // tirage de `from` vers `to` (nœuds du graphe) : port créé ; kNumPorts : WT, entrée à choisir dans une liste ; -1 : interdit
  int connectPort(int from, int to) const;
  juce::PopupMenu portMenu(int src) const;  // entrées de WT (7), cochées si déjà reliées depuis `src` ; identifiant = port + 1
  void portMenuAction(int src, int item);   // crée la route src -> port (une transaction) ; cochée : rien
  juce::PopupMenu routeMenu(int route) const;  // clic droit : Set depth…, Remove, Open in ENGINEERING
  void routeMenuAction(int route, int item);
  void beginDepthEntry(int route);             // saisie de la profondeur sur l'étiquette
  juce::TextEditor* depthEntry() { return entry_.get(); }
  int hoverRoute() const { return hover_; }
  bool connecting() const { return dragging_; }
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  // bancs : reçoit le menu au lieu de l'ouvrir (le rappel applique le choix) ; vide dans le produit
  std::function<void(juce::PopupMenu, std::function<void(int)>)> menuHook;
  // R2-I (INC-04) : disposition dessinée (routes et bornes courantes) ; recalculée seulement si le graphe ou la taille change
  const NetworkLayout& layout() const;
  bool activityShown() const { return act_; }  // G-03a (RG-OFF) : profondeurs effectives et fondus dessinés
  void paint(juce::Graphics&) override;
  juce::String sourceText() const;  // source affichée (B2-06, TEL-SRC)
  // DB2-12 option B (clause A-4, approuvée d'avance) : cadre 0.4.1 plat pour le panneau pleine page de l'ENGINEERING
  // (ENG-0), jusqu'à R2-E ; le moniteur de la PERFORMANCE garde la monture R1
  void setFlatMount(bool f) {
    flat_ = f;
    repaint();
  }
  bool flatMount() const { return flat_; }

 private:
  void connectTo(int src, int port);
  juce::Rectangle<float> hoverBox() const;  // étiquette survolée agrandie (nom et profondeur)
  SubdestrucktProcessor& proc_;
  UiContext* ctx_ = nullptr;
  // O-3 : état des gestes (jamais sauvé)
  int hover_ = -1, dragFrom_ = -1, dragOver_ = -1, dragPort_ = -1;
  bool dragging_ = false;
  juce::Point<float> downPos_, dragPos_;
  std::unique_ptr<ParamLink> depthLink_;
  int depthRoute_ = -1;
  juce::Point<float> depthStart_;
  float depthStartNorm_ = 0.0f;
  bool depthFine_ = false;
  std::unique_ptr<juce::TextEditor> entry_;
  int entryRoute_ = -1;
  std::vector<Route> routes_;
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  std::array<float, kMaxRoutes> depth_{}, gain_{};
  bool flat_ = false;
  bool act_ = true;  // G-03a : profondeurs effectives et fondus (REACTIVE) ; OFF : profondeurs configurées
  // R2-I (INC-04) : disposition gardée tant que les routes et la zone de contenu ne changent pas
  mutable NetworkLayout layout_;
  mutable std::vector<Route> layoutRoutes_;
  mutable bool layoutValid_ = false;
};

// Moniteur commutable Scope / Spectre / XY / Réseau.
// Sélecteur de mode (M21) : SYNAPTIC TRACK en segments (une sélection, pas une action) ; navigation sans écriture
class ModeSelector : public juce::Component, public help::Provider {
 public:
  bool helpAt(juce::Point<int>, help::Lang, help::Spot& out) const override {  // R2-P : bulle du sélecteur (validée le 2026-12-05)
    out.ref = "ui.perf.monitor_mode";
    out.gest = listMode() ? help::Gest::ModesList : help::Gest::Modes;
    return help::find(out.ref) != nullptr;
  }
  static constexpr int kModes = 2;  // SCOPE, SPECTRE (R2-I, INC-03 : plus de réseau ; R2-J, INC-02 : plus de XY)
  ModeSelector();
  std::function<void(int)> onChange;
  void setIndex(int k);
  int index() const { return index_; }
  bool listMode() const;    // R2-C : liste R1 quand les libellés ne tiennent pas, même en segments proportionnels
  bool fittedMode() const;  // R2-C : segments proportionnels au libellé
  juce::Rectangle<float> segmentBox(int k) const;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  sbd::r2::TrackView view() const;
  int index_ = 0, hover_ = -1;
};

class MonitorPanel : public juce::Component {
 public:
  explicit MonitorPanel(SubdestrucktProcessor& p);
  void refresh();
  void resized() override;
  void paint(juce::Graphics&) override;
  ModeSelector& selector() { return modes_; }
  // R2-J : en COMPACT le panneau couvre toute la plaque ; le sélecteur prend place dans la ligne du titre, à droite
  void setHeaderMode(bool on, int titleW) {
    header_ = on;
    titleW_ = titleW;
    resized();
    repaint();
  }
  void setWatch(const TelemetryWatch* w) { scope_.setWatch(w); }
  juce::Component& display() { return scope_; }  // R2-T : écran (SCOPE ou SPECTRUM), double-clic de PERFORMANCE

 private:
  void show(int k);
  ModeSelector modes_;
  ScopeView scope_;
  int mode_ = 0;
  bool header_ = false;
  int titleW_ = 0;
};

}  // namespace sbd::ui

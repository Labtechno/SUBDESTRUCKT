// SUBDESTRUCKT — R2-M (étape M-2) — éditeurs de modulation du nouveau SOUND DESIGN :
//  - TimeEnvelopeEditor (INC-16 b) : enveloppe en VRAI TEMPS. Le tracé est celui du moteur (classe Envelope du cœur,
//    simulée sur la fenêtre affichée : pentes Linear, constantes de temps Exponential, boucle) ; axe des temps exact
//    (secondes, ou valeurs de note quand l'enveloppe est synchronisée au tempo : 1 = une noire), zoom à la molette,
//    double-clic = cadrage automatique ; points déplaçables (délai, attaque, maintien, décroissance et sustain,
//    relâchement) ; un segment tiré vers le haut ou le bas choisit Linear ou Exponential (réglage CURVE existant).
//  - LfoScreen (INC-17) : aperçu de l'onde de chaque LFO ; éditeur Custom toujours visible (tirer sur l'aperçu d'une
//    autre forme la convertit en Custom, approchée par des points) ; repère de phase quand une phase publiée existe.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

#include <array>
#include <functional>
#include <memory>
#include <vector>

#include "Components.h"
#include "CurveEditors.h"
#include "core/StateCodec.h"

namespace sbd::ui {

// MM-3 (décision du propriétaire du 2026-12-04) : poignée de courbure d'un segment d'enveloppe (attaque, décroissance ou
// relâchement), posée sur le tracé au milieu du segment ; tirer vers le haut / le bas = courbure (Maj : fin), double-clic
// = 0 ; une transaction Undo par geste. Commande liée accessible (rôle slider, titre = nom du registre, valeur « +25 % »).
class CurveHandle : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  CurveHandle(UiContext& ctx, ParamId id);
  ~CurveHandle() override;
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override { link_.complete(juce::jlimit(-1.0f, 1.0f, base)); }
  float shownBase() const override { return link_.base(); }
  juce::String valueText() const;  // « +25 % », « −50 % », « 0 % »
  static constexpr int kSize = 16;  // zone de prise (px)
  static constexpr float kPxPerUnit = 100.0f;  // 100 px de glisser = courbure 1 (Maj : 5 fois plus fin)
  void paint(juce::Graphics&) override;
  bool hitTest(int x, int y) override;  // un point de temps ou de niveau sous la souris garde la priorité (rien d'autre ne change)
  void mouseEnter(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;

 private:
  ParamId id_;
  ParamLink link_;
  bool hover_ = false, dragging_ = false;
  float startValue_ = 0.0f, startY_ = 0.0f;
};

class TimeEnvelopeEditor : public juce::Component, public juce::SettableTooltipClient {
 public:
  explicit TimeEnvelopeEditor(UiContext& ctx);
  ~TimeEnvelopeEditor() override;
  void setEnvelope(int k);  // 0 AMP, 1 WT, 2 FM, 3 AUX1, 4 AUX2
  int envelope() const { return env_; }
  void closeGesture();
  bool inGesture() const { return drag_ != Drag::None; }
  void visibilityChanged() override;

  // Instants (unité de la fenêtre : secondes, ou noires si synchronisée) : 0 fin du délai, 1 crête de l'attaque, 2 fin du
  // maintien, 3 fin de la décroissance (Exponential : -60 dB du parcours), 4 note relâchée (position d'affichage : un
  // quart de la fenêtre après 3), 5 fin du relâchement (Exponential : -60 dB). Linear : temps = parcours pleine échelle
  // (décroissance de 1 au sustain en (1 - S) x DECAY, relâchement du sustain à 0 en S x RELEASE), comme le moteur.
  struct Shape {
    double delay = 0.0, attack = 0.0, hold = 0.0, decay = 0.0, sustain = 0.0, release = 0.0;
    double bend[3] = {0.0, 0.0, 0.0};  // MM-3 : courbures de l'attaque, de la décroissance et du relâchement
    bool exp = false, loop = false, sync = false;
    std::array<double, 6> t{};
  };
  Shape shape() const;
  double window() const;                // durée visible
  bool autoZoom() const { return false; }
  void setWindow(double w);             // zoom manuel (bornes minWindow() à 60)
  double minWindow() const;             // 0,02 s ; synchronisée : 0,25 noire
  void resetWindow();                   // cadrage ponctuel, puis échelle manuelle conservée
  juce::Rectangle<float> plotArea() const;
  float timeToX(double t) const;
  double xToTime(float x) const;
  float levelToY(double v) const;
  double yToLevel(float y) const;
  struct Tick {
    double t = 0.0;
    float x = 0.0f;
    juce::String label;
  };
  std::vector<Tick> ticks() const;                      // graduations (hors origine), position exacte de chaque temps
  static juce::String timeLabel(double t, bool sync);  // « 400 ms », « 1.2 s » ; synchronisée : « 1/8 », « 1/4 », « 1 bar »
  static double parseTimeLabel(const juce::String& s);  // inverse de timeLabel (tests)
  juce::Point<float> handlePosition(int h) const;      // 0 délai, 1 attaque, 2 maintien, 3 décroissance / sustain, 5 relâchement
  // RI-ENV-01 remesuré sur cet éditeur (R2-M, M-6) : rectangles réellement peints des étiquettes du temps (origine « 0 »
  // comprise ; une étiquette qui toucherait la précédente n'est pas peinte, son trait reste), bande des repères d'en-tête
  // (zoom, SYNC, LOOP) et rayon des points (survolé ou tiré)
  struct TimeLabel {
    juce::Rectangle<float> box;
    juce::String text;
  };
  std::vector<TimeLabel> timeLabels() const;
  juce::Rectangle<float> headerBand() const;
  static constexpr float kHandleRadius = 4.5f;
  std::vector<float> traceLevels(int n) const;          // niveaux du moteur simulé en n + 1 points de la fenêtre (tests)
  // Q-7 (ENV-EFF-01, décision du propriétaire du 2026-12-04) : deuxième courbe, l'enveloppe jouée (valeurs Effective
  // publiées par le moteur pour les réglages modulés), en REACTIVE seulement ; la courbe réglée garde ses points
  void tick();                                          // lecture de la télémétrie ; repeint seulement si elle change
  bool effectiveShown() const { return effShown_; }
  Shape effectiveShape() const;                         // forme jouée, dans la fenêtre de la courbe réglée
  std::vector<float> effectiveTraceLevels(int n) const;
  int effectiveRepaints() const { return effRepaints_; }  // tests (repos : aucun repeint)
  // Q-9 (décision du propriétaire du 2026-12-04, 13 h 45) : tête de lecture, un point qui glisse sur la courbe réglée,
  // placé d'après l'étape et le temps publiés par le moteur ; au repos ou REACTIVE coupé : aucun point (tick)
  bool playheadShown() const { return playShown_; }
  juce::Point<float> playheadPoint() const { return playPt_; }
  int playheadRepaints() const { return playRepaints_; }      // tests (télémétrie inchangée : aucun repeint)
  double playheadTime() const { return playT_; }              // instant sur la courbe réglée (unité de la fenêtre)

  void paint(juce::Graphics&) override;
  void resized() override;
  CurveHandle* curveHandle(int k) const { return k >= 0 && k < 3 ? bendHandles_[static_cast<size_t>(k)].get() : nullptr; }  // MM-3 (tests)
  juce::Point<float> curveHandleTarget(int k) const;  // MM-3 : point du tracé au milieu (en temps) du segment k
  bool pointAt(juce::Point<float> p) const { return handleAt(p) >= 0; }  // MM-3 : un point de temps ou de niveau est-il sous p ?
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

 private:
  enum class Drag { None, Handle, Curve };
  double autoWindowFor(const Shape& s) const;
  Shape shapeFor(double w) const;
  static void finishTimes(Shape& s, double w);           // instants t[0..5] d'une forme (mêmes formules pour les deux courbes)
  std::vector<float> simulate(const Shape& s, double w, int n) const;
  std::array<double, 9> effVals_{};  // Q-7 : six temps et niveau, trois courbures (Effective si modulé, sinon Base)
  bool effShown_ = false;
  int effRepaints_ = 0;
  bool playShown_ = false;   // Q-9
  juce::Point<float> playPt_;
  double playT_ = 0.0;
  int playRepaints_ = 0;
  int handleAt(juce::Point<float> p) const;
  int segmentAt(juce::Point<float> p) const;  // 1 attaque, 3 décroissance, 5 relâchement ; -1 ailleurs
  void setFromTime(int h, double t, double level);
  UiContext& ctx_;
  int env_ = 0;
  std::array<std::unique_ptr<ParamLink>, 6> links_;  // délai, attaque, maintien, décroissance, sustain, relâchement
  std::unique_ptr<ParamLink> curve_, sync_, loop_;     // loop_ absent pour AMP
  std::array<std::unique_ptr<ParamLink>, 3> bend_;      // MM-3 : courbures (tracé)
  std::array<std::unique_ptr<CurveHandle>, 3> bendHandles_;
  void layoutHandles();
  Drag drag_ = Drag::None;
  int handle_ = -1, segment_ = -1, hover_ = -1;
  bool curveDone_ = false;
  std::array<double, 2> manualWindows_{{2.0, 4.0}};  // secondes / noires, indépendantes
  double dragWindow_ = 0.0;
  juce::TextButton zoomOut_{"-"}, zoomIn_{"+"}, fit_{"Tout voir"};
  juce::Point<float> start_;
};

class LfoScreen : public juce::Component, public juce::SettableTooltipClient {
 public:
  LfoScreen(UiContext& ctx, int lfo);
  ~LfoScreen() override;
  int lfo() const { return lfo_; }
  int shape() const;
  bool custom() const { return shape() == kCustom; }
  PointCurveEditor& editor() { return editor_; }
  void setCurve(const CurvePoints& c);  // courbe Custom publiée par le processeur (sans notification)
  static constexpr int kCustom = 7;
  static double shapeValue(int shape, double p);      // valeur de la forme (formules du moteur ; aléatoires : illustration)
  static CurvePoints approximation(int shape);         // points Custom approchant une forme (conversion)
  std::function<double()> phaseSource;                 // phase publiée [0, 1) ; négative ou absente : pas de repère
  void tick();                                         // repère de phase : repeint seulement s'il bouge d'un pixel
  float phaseMarkerX() const { return markerX_; }      // < 0 : pas de repère affiché
  void paint(juce::Graphics&) override;
  void paintOverChildren(juce::Graphics&) override;
  void resized() override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;

 private:
  void shapeChanged();
  UiContext& ctx_;
  int lfo_;
  ParamLink shapeLink_;
  PointCurveEditor editor_;
  bool converting_ = false, forwarding_ = false;
  juce::Point<float> down_;
  float markerX_ = -1.0f;
};

}  // namespace sbd::ui

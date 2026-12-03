// SUBDESTRUCKT — UI — éditeurs de courbes (ARCH-UI-04, Design System) :
//  - EnvelopeEditor : DAHDSR d'une des cinq enveloppes, poignées liées aux paramètres réels (geste hôte par glisser,
//    une transaction Undo par geste) ; durées affichées en position normalisée du paramètre (correspondance hôte).
//  - PointCurveEditor : courbe à points (2..8, x croissants) : forme Custom d'un LFO (setLfoCurve) ou courbe Custom
//    d'une route de modulation (modUpdate) ; validation au relâchement (une transaction), double-clic = ajout/retrait.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <memory>

#include "Components.h"

namespace sbd::ui {

class EnvelopeEditor : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  explicit EnvelopeEditor(UiContext& ctx);
  // ENV-11 (PB-02d) : un glisser ouvre un ou deux gestes hôte ; ils sont refermés au relâchement, à la destruction, au
  // masquage et au changement d'enveloppe (sinon l'hôte garde un geste ouvert et l'Undo de la session se bloque)
  ~EnvelopeEditor() override { closeGesture(); }
  void closeGesture();
  bool inGesture() const { return drag_ >= 0; }
  juce::Point<float> handlePosition(int handle) const;  // position locale d'une poignée (0 delay, 1 attack, 2 hold, 3 decay/sustain, 5 release) : tests
  void visibilityChanged() override {
    if (!isVisible()) closeGesture();
  }
  void setEnvelope(int k);  // 0 AMP, 1 WT, 2 FM, 3 AUX1, 4 AUX2
  int envelope() const { return env_; }
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  // G-03a (repeints au repos) : redessiné seulement quand une des six valeurs affichées change (les liens le signalent
  // aussi) ; auparavant à chaque rafraîchissement de l'onglet MODULATION, au repos compris (G-01)
  void refresh() {
    std::array<float, 6> n{};
    for (size_t i = 0; i < 6; ++i) n[i] = links_[i] ? links_[i]->norm() : 0.0f;
    if (n == shownNorms_) return;
    shownNorms_ = n;
    repaint();
  }
  static std::vector<ParamId> paramsOf(int env);  // ordre : delay, attack, hold, decay, sustain, release
  // R2-I (INC-16 a) : zone du tracé et étiquettes des poignées. La zone laisse une marge libre sous la bande de titre
  // (étiquettes des poignées hautes) et sous la ligne de base (étiquettes des poignées basses) ; chaque étiquette est
  // posée là où le tracé ne passe pas, puis décalée si elle toucherait sa voisine. Fonctions lues par les tests.
  static constexpr float kHandleRadius = 4.5f, kLabelPx = 9.5f, kLabelH = 11.0f;
  static constexpr float kHeaderBottom = 19.0f;  // bas de la bande d'en-tête de la monture (paintHudBezel)
  static constexpr float kFrameInset = 11.0f;    // encadrement technique intérieur de la monture (côtés et pied, hudFrame)
  juce::Rectangle<float> plotArea() const;
  struct HandleLabel {
    int handle = 0;  // 0 delay, 1 attack, 2 hold, 3 decay / sustain, 5 release
    juce::String text;
    juce::Rectangle<float> box;
  };
  std::vector<HandleLabel> handleLabels() const;
  std::array<juce::Point<float>, 7> tracePoints() const;  // origine puis les six points du tracé

 private:
  struct Seg {
    float x0, x1;
  };
  void geometry(std::array<juce::Point<float>, 6>& pts) const;
  UiContext& ctx_;
  int env_ = 0;
  std::array<std::unique_ptr<ParamLink>, 6> links_;
  std::array<float, 6> shownNorms_{-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f};  // valeurs du dernier rafraîchissement
  int drag_ = -1;
  sbd::r2::HudMountCache mount_;  // D-07 (EC-42) : monture gardée en image
  juce::Point<float> start_;
  float startNx_ = 0.0f, startNy_ = 0.0f;
};

class PointCurveEditor : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  PointCurveEditor(juce::String title, juce::Colour accent, bool bipolarY);
  void setPoints(int n, const float* x, const float* y);  // sans notification
  std::function<void(int n, const float* x, const float* y)> onCommit;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  // R2-D (D-07, EC-31) : équivalent clavier ; chaque touche qui change la courbe émet une validation (onCommit)
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }
  int selectedPoint() const { return sel_; }
  float pointX(int i) const { return x_[static_cast<size_t>(juce::jlimit(0, n_ - 1, i))]; }
  float pointY(int i) const { return y_[static_cast<size_t>(juce::jlimit(0, n_ - 1, i))]; }
  int numPoints() const { return n_; }
  // R2-E (E-08) : fonctions reprises de Serum. Tout se fait ici, avant la validation existante (onCommit).
  static constexpr int kGrid = 8;                      // grille 8 x 8 ; Alt + glisser : point calé sur la grille
  void flip(bool vertical);                            // retournement haut-bas ou gauche-droite (une validation)
  void selectAll();
  void clearMultiSelection();
  bool pointSelected(int i) const { return multi_[static_cast<size_t>(juce::jlimit(0, 7, i))]; }
  int selectedCount() const;
  juce::PopupMenu contextMenu();                       // Flip Vertical, Flip Horizontal, Select All Points
  juce::Rectangle<float> plotArea() const { return area(); }
  // R2-M (M-2) : verre simple sans monture HUD (nouveau SOUND DESIGN, même géométrie d'édition), marque CUSTOM en haut
  void setPlain(bool plain) {
    plain_ = plain;
    repaint();
  }

 private:
  juce::Rectangle<float> area() const { return getLocalBounds().toFloat().reduced(8.0f).withTrimmedTop(14.0f); }
  std::array<bool, 8> multi_{};                        // sélection multiple (cadre tiré, Cmd / Ctrl + A)
  bool banding_ = false, moved_ = false;
  juce::Point<float> bandStart_, bandEnd_, dragStart_;
  std::array<float, 8> x0_{}, y0_{};                   // positions au début d'un glisser de groupe
  void moveGroup(float dx, float dy);                  // écart commun, butées communes (ordre des x conservé)
  juce::Point<float> toScreen(float x, float y) const;
  juce::String title_;
  juce::Colour accent_;
  bool bipolar_;
  int n_ = 2, drag_ = -1, sel_ = 0;
  void describeSelection();
  void commit();
  sbd::r2::HudMountCache mount_;  // D-07 (EC-42)
  bool plain_ = false;
  std::array<float, 8> x_{0.0f, 1.0f}, y_{0.0f, 1.0f};
};

}  // namespace sbd::ui

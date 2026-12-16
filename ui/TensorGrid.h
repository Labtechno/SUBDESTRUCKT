// TENSOR – les écrans partagent les mêmes 33 bords de colonnes.
#pragma once
#include "ui/TensorControls.h"
#include "tensor/PatternStroke.h"

namespace sbd::ui {
class TensorGrid final : public juce::Component {
 public:
  using Box = juce::Rectangle<int>;
  using Edit = SubdestrucktProcessor::TensorEdit;
  using Field = tensor::GateField;
  enum class Zone {
    Keys, CvA, CvB, CvC, CvD, OctMinus, OctPlus, Page1, Page2, Follow,
    Numbers, Draw, FieldMenu, Gate, Rest, Tie, NoteMinus, NotePlus,
    LevelMinus, LevelPlus, LengthMinus, LengthPlus, ProbMinus, ProbPlus,
    Policy, MiniA, MiniB, MiniC, MiniD, OutputA, OutputB, OutputC, OutputD,
    None
  };
  struct Observation {
    int step = -1, original = 0, generated = 0; // pourcentages, -1 absent pour le pas
    bool bipolar = false;
  };
  struct Point {
    bool valid = false;
    double generated = 0; // 0..1, coordonnée de dessin
    bool bipolar = false;
  };
  explicit TensorGrid(UiContext&);
  ~TensorGrid() override;
  std::function<void()> onCommit;
  void sync(const Edit&, const tensor::Pattern&, const TensorFrame&, bool live);
  void cancelGesture();
  bool pending() const { return bool(capture_); }
  int first() const { return first_; }  // 0 ou 32
  int selection() const { return selected_; } // 0..63
  int octave() const { return octave_; } // 0..10
  int curve() const { return curve_; } // -1 pour KEYS, 0..3 pour CV
  bool follow() const { return follow_; }
  bool refused() const { return refused_; }
  Field field() const { return field_; }
  int head() const { return head_; } // pas absolu, -1 si hors page ou absent
  const tensor::Pattern& pattern() const { return preview_; }
  bool bipolar(int track) const { return (polarities_ & (1u << track)) != 0; }
  int valueAtSelection(int track) const;
  Observation observation(int track) const { return observed_[track]; }
  Point point(int track, int step, bool previous) const;
  int rebuilds() const { return rebuilds_; }
  Box box(Zone z) const { return boxes_[static_cast<std::size_t>(z)]; }
  Box cell(Zone, int column) const; // colonne 0..31
  Zone zoneAt(juce::Point<int>) const;
  int sequencerHeight() const { return getWidth() < 970 ? 495 : 431; }
  static constexpr float inset = 0.f, span = 1.f;
  void chooseField(Field);
  void resized() override;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void focusLost(FocusChangeType) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusGainedWithDirection(FocusChangeType, FocusChangeDirection) override;
  void visibilityChanged() override { if (!isVisible()) cancelGesture(); }
  bool keyPressed(const juce::KeyPress&) override;
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;

 private:
  void paintFixed(juce::Graphics&);
  void updateHead();
  void begin(Zone, juce::Point<float>);
  void drag(juce::Point<float>);
  void finish();
  void openFieldMenu();
  void act(Zone);
  void focusZone(Zone);
  int startSelection_ = 0, sourceIndex_ = -1;
  bool changed_ = false;
  juce::Point<float> coordinates(Zone, juce::Point<float>) const;
  UiContext& ctx_;
  Box boxes_[static_cast<int>(Zone::None) + 1];
  int edges_[33]{};
  int target_ = -1, first_ = 0, selected_ = 0, octave_ = 4, curve_ = -1, head_ = -1, playingStep_ = -1;
  bool follow_ = false, refused_ = false;
  unsigned polarities_ = 0;
  Field field_ = Field::Level;
  Zone pressed_ = Zone::None, focus_ = Zone::Keys;
  std::uint64_t revision_ = 0, ticket_ = 0;
  std::unique_ptr<Edit> capture_;
  tensor::Pattern original_, preview_;
  tensor::PatternStroke stroke_;
  Observation observed_[4];
  Point points_[4][2][64]{};
  juce::Image fixed_;
  float fixedScale_ = 0;
  int rebuilds_ = 0;
};
}  // namespace sbd::ui

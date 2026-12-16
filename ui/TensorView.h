// TENSOR – modèle propre à un éditeur, alimenté par le tick commun.
#pragma once
#include "ui/Views.h"
#include "ui/TensorControls.h"
#include "ui/TensorGrid.h"

namespace sbd::ui {
// Le dialogue et l'écriture se déroulent exclusivement sur le fil message.
// La réponse différée n'a accès qu'au texte déjà constitué à l'ouverture.
class TensorDiagnostic final {
 public:
  struct Dialog {
    virtual ~Dialog() = default;
    virtual void select(juce::Component&, std::function<void(juce::File)>) = 0;
    virtual void confirm(juce::Component&, const juce::File&, std::function<void(bool)>) = 0;
    virtual void failure(juce::Component&, const juce::String&) = 0;
    virtual void cancel() = 0;
  };
  explicit TensorDiagnostic(UiContext&, std::unique_ptr<Dialog> = {});
  ~TensorDiagnostic();
  void open(juce::Component& parent);
  void cancel();
  bool pending() const;

 private:
  struct Request;
  UiContext& ctx_;
  std::unique_ptr<Dialog> dialog_;
  std::shared_ptr<Request> request_;
};

// Sélecteurs de DRIFT et du mode mémorisé par courbe.
class TensorTrackChoice final : public juce::Component {
 public:
  using Edit = SubdestrucktProcessor::TensorEdit;
  TensorTrackChoice(UiContext&, bool mode);
  std::function<void(int, const Edit&)> accept;
  void show(int i);
  int selected() const { return selected_; }
  juce::Rectangle<int> keyBox(int i) const;
  bool pending() const { return bool(edit_); }
  void cancelGesture();
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void focusLost(FocusChangeType) override { cancelGesture(); repaint(); }
  void focusGained(FocusChangeType) override { repaint(); }
  bool keyPressed(const juce::KeyPress&) override;
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;
 private:
  void apply(int);
  UiContext& ctx_;
  juce::StringArray labels_;
  int selected_ = 0, down_ = -1;
  std::unique_ptr<Edit> edit_;
};

struct TensorReadout {
  juce::String play, next, origin, step, gate, status;
  int edit = -1, length = 0, bank = -1;
  bool live = false, running = false, localRun = false, follow = false, help = false;
};

class TensorView final : public SpaceView, private juce::FocusChangeListener {
 public:
  explicit TensorView(UiContext&);
  ~TensorView() override;
  int numTabs() const override { return 1; }
  int currentTab() const override { return 0; }
  juce::String tabName(int) const override { return "TENSOR"; }
  void showTab(int) override {}
  int numSubContexts(int) const override { return tensor::curveCount; }
  void showSubContext(int tab, int sub) override;
  juce::String subContextName(int tab, int sub) const override;
  juce::Point<int> minimumSize() const override { return {620, minimumHeightFor(620)}; }
  int minimumHeightFor(int width) const override;
  void resized() override;
  void visibilityChanged() override;
  // Le viewport et la fenêtre peuvent masquer la vue sans changer son propre indicateur de visibilité.
  void invalidateLive() { idle_ = TelemetryWatch::kStalePolls; }
  void paint(juce::Graphics&) override;
  void refreshState() override;
  void tick() override;
  void cancelGestures() override;

  juce::Component& control(ParamId id) const { return *controls_[static_cast<std::size_t>(idx(id) - kNumSoundParams)]; }
  TensorButton& button(TensorCommand id) const { return *buttons_[static_cast<std::size_t>(id)]; }
  const TensorReadout& readout() const noexcept { return display_; }
  TensorGrid& grid() { return grid_; }
  TensorTrackChoice& tracks() { return tracks_; }
  TensorTrackChoice& mode() { return mode_; }
  TensorCompose& compose() { return compose_; }
  auto memoryBox() const { return readMemory_; }
  auto transportBox() const { return readTransport_; }
  auto lengthBox() const { return length_; }
  auto statusBox() const { return status_; }
  auto seedBox() const { return seedPanel_; }
  auto keyboardBox() const { return keyboard_; }
  auto pitchBox() const { return pitchPlate_; }
  auto driftBox() const { return driftPlate_; }
  auto patternBox() const { return patternPlate_; }
  auto transportPlate() const { return transportPlate_; }
  unsigned fixedRebuilds() const { return rebuilds_; }
  bool scaleKey(int note) const { return note >= 0 && note < 12 && (keyMask_ & (1u << note)) != 0; }
  const juce::String& seedText() const { return seed_; }

 private:
  using Box = juce::Rectangle<int>;
  void globalFocusChanged(juce::Component*) override;
  void orderControls();
  void onAction(TensorCommand);
  void updateDisplay();
  void loadDocument();
  bool targetHeld() const;
  void paintFixed(juce::Graphics&);
  void paintReadout(juce::Graphics&);
  void layoutPattern();
  void layoutTransport();
  void layoutGeneration();
  void refreshGeneration();
  void paintGeneration(juce::Graphics&);
  void selectTrack(int);
  TensorKeys& keys() const { return static_cast<TensorKeys&>(control(ParamId::TensorPattern)); }
  std::array<std::unique_ptr<juce::Component>, kNumParams - kNumSoundParams> controls_;
  std::array<std::unique_ptr<TensorButton>, static_cast<std::size_t>(TensorCommand::Count)> buttons_;
  SubdestrucktProcessor::TensorEdit edit_;
  tensor::Pattern pattern_;
  TensorFrame frames_[2];
  TensorGrid grid_;
  TensorTrackChoice tracks_, mode_;
  TensorCompose compose_;
  TensorDiagnostic diagnostic_;
  Box pitchPlate_, driftPlate_, keyboard_, seedPanel_;
  unsigned keyMask_ = 0;
  juce::String seed_;
  std::uint32_t seedValue_ = 0;
  int current_ = 0, idle_ = TelemetryWatch::kStalePolls;
  int drift_ = 0, bank_ = 0;
  bool help_ = false, documentValid_ = false;
  TensorReadout display_;
  Box patternPlate_, transportPlate_, readMemory_, readTransport_, length_, status_;
  juce::Image fixed_;
  unsigned rebuilds_ = 0;
  float fixedScale_ = 0;
};
}  // namespace sbd::ui

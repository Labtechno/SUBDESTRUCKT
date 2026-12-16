// TENSOR – modèle propre à un éditeur, alimenté par le tick commun.
#pragma once
#include "ui/Views.h"
#include "ui/TensorControls.h"
#include "ui/TensorGrid.h"

namespace sbd::ui {
struct TensorReadout {
  juce::String play, next, origin, step, gate, status;
  int edit = -1, length = 0, bank = -1;
  bool live = false, running = false, localRun = false, follow = false, help = false;
};

class TensorView final : public SpaceView {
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
  void paint(juce::Graphics&) override;
  void refreshState() override;
  void tick() override;
  void cancelGestures() override;

  juce::Component& control(ParamId id) const { return *controls_[static_cast<std::size_t>(idx(id) - kNumSoundParams)]; }
  TensorButton& button(TensorCommand id) const { return *buttons_[static_cast<std::size_t>(id)]; }
  const TensorReadout& readout() const noexcept { return display_; }
  TensorGrid& grid() { return grid_; }

 private:
  using Box = juce::Rectangle<int>;
  void onAction(TensorCommand);
  void updateDisplay();
  void loadDocument();
  bool targetHeld() const;
  void paintFixed(juce::Graphics&);
  void paintReadout(juce::Graphics&);
  void layoutPattern();
  void layoutTransport();
  TensorKeys& keys() const { return static_cast<TensorKeys&>(control(ParamId::TensorPattern)); }
  std::array<std::unique_ptr<juce::Component>, kNumParams - kNumSoundParams> controls_;
  std::array<std::unique_ptr<TensorButton>, static_cast<std::size_t>(TensorCommand::Count)> buttons_;
  SubdestrucktProcessor::TensorEdit edit_;
  tensor::Pattern pattern_;
  TensorFrame frames_[2];
  TensorGrid grid_;
  int current_ = 0, idle_ = TelemetryWatch::kStalePolls;
  int drift_ = 0, bank_ = 0;
  bool help_ = false, documentValid_ = false;
  TensorReadout display_;
  Box patternPlate_, transportPlate_, readMemory_, readTransport_, length_, status_;
  juce::Image fixed_;
  float fixedScale_ = 0;
};
}  // namespace sbd::ui

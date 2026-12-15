// TENSOR – commandes du registre et actions des plaques PATTERN et TRANSPORT.
#pragma once
#include "ui/Components.h"

namespace sbd::ui {
juce::String tensorCaption(ParamId);
std::unique_ptr<juce::Component> makeTensorControl(UiContext&, ParamId, bool alias = false);
void cancelTensorGesture(juce::Component&);

enum class TensorCommand {
  Edit, Copy, Paste, LengthMinus, LengthPlus, Follow, Run, Reset, Resync, Help, BankA, BankB, Count
};

// Les deux menus EDIT et les touches visibles partagent la même transaction.
// La vue fournit les états confirmés. Un clic sur RUN ne prédit pas la lecture.
class TensorButton final : public juce::Component {
 public:
  TensorButton(UiContext&, TensorCommand);
  TensorCommand action() const { return command_; }
  std::function<void(TensorCommand)> onAction;
  void update(int editTarget, bool follow, bool localRun, bool help, int bank, bool available = true);
  juce::String valueText() const;
  juce::StringArray menuChoices(bool secondary = false) const;
  bool beginAction(bool secondary = false);
  bool finishAction(int choice = 0);
  bool pending() const { return edit_ != nullptr; }
  int frozenTarget() const;
  void cancelGesture();

  void paint(juce::Graphics&) override;
  void mouseEnter(const juce::MouseEvent&) override { repaint(); }
  void mouseExit(const juce::MouseEvent&) override { repaint(); }
  void mouseDown(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusLost(FocusChangeType) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void visibilityChanged() override { if (!isVisible()) cancelGesture(); }
  void resized() override { cancelGesture(); }
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;

 private:
  using Edit = SubdestrucktProcessor::TensorEdit;
  void openMenu(bool secondary);
  bool apply(const Edit&, int choice);
  SubdestrucktProcessor& processor_;
  TensorCommand command_;
  std::unique_ptr<Edit> edit_;
  std::uint64_t ticket_ = 0;
  int target_ = -1;
  bool secondary_ = false, on_ = false, available_ = false;
};

// Une seule liaison pour les seize mémoires, y compris en vue compacte.
// La banque de la rangée ne modifie ni la demande, ni la cible EDIT.
class TensorKeys final : public juce::Component, public BoundControl, public juce::SettableTooltipClient {
 public:
  TensorKeys(UiContext&, ParamId);
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float value) override;
  float shownBase() const override { return link_.base(); }
  juce::StringArray optionsShown() const override { return options_; }
  juce::String labelShown() const override { return caption_; }
  const char* labelFamily() const override;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusLost(FocusChangeType) override { cancelGesture(); repaint(); }
  void focusGained(FocusChangeType) override { repaint(); }
  void visibilityChanged() override { if (!isShowing()) cancelGesture(); }
  void resized() override { cancelGesture(); }
  void cancelGesture();
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override;
  void showBank(int bank);  // -1 pour les deux rangées
  int bank() const { return bank_; }
  juce::Rectangle<int> keyBox(int index) const;

 private:
  int keyAt(juce::Point<int>) const;
  ParamId id_;
  juce::String caption_;
  juce::StringArray options_;
  ParamLink link_;
  int bank_ = -1;
  int pressed_ = -1;
};
}  // namespace sbd::ui

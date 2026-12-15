// TENSOR – commandes du registre, communes à la plaque et à l’Inspector.
#pragma once
#include "ui/Components.h"

namespace sbd::ui {
juce::String tensorCaption(ParamId);
std::unique_ptr<juce::Component> makeTensorControl(UiContext&, ParamId, bool alias = false);
void cancelTensorGesture(juce::Component&);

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

#pragma once

#include "ui/NeuralViews.h"

namespace sbd::ui {

// Compact musical view of the existing FM routes. Only explicit route/depth actions write sound state.
class FmInteractionPanel final : public juce::Component, public NeuralHost {
 public:
  explicit FmInteractionPanel(UiContext&);
  ~FmInteractionPanel() override;
  void refresh();
  void cancelGestures();
  static int minimumHeight(int width) { return width > 720 ? 246 : 484; }
  bool selectDepth(ParamId);
  void selectSlot(int);
  int selectedSlot() const { return slot_; }
  bool isPresent(int) const;
  std::array<bool, kMaxRoutes> noEffect{};
  NeuralView& neural() { return neural_; }
  const NeuralView& neural() const { return neural_; }
  ContinuousControl* depthControl() const;
  void previewStructure(int);
  bool applyStructure(int);
  int structureIndex() const { return structure_; }
  void connectSelected();
  void removeSelected();
  juce::ComboBox& sourceSelector() { return source_; }
  juce::ComboBox& destinationSelector() { return destination_; }
  juce::ComboBox& structureSelector() { return structures_; }
  ActionCell& applyButton() { return apply_; }
  ActionCell& connectionButton() { return connect_; }
  juce::String statusText() const { return status_.getText(); }
  juce::Component& previewComponent();
  void arrange(juce::Rectangle<int> left, juce::Rectangle<int> editor);
  void resized() override;

  UiContext& context() override { return ctx_; }
  int toolIndex() const override { return 0; }
  void hostFocusNode(int) override;
  void hostSelectLink(int, bool) override;
  void hostClearLink() override;
  void hostClearSelection() override;
  void hostSetHover(int) override;
  bool hostLinkPresent(int) const override;
  void hostActivate(int) override;
  void hostRemove(int) override;
  bool hostEditable() const override { return true; }
  int hostConnectSlot(int, int) const override;
  void hostConnect(int) override;
  ParamId hostDepthParam(int) const override;
  void hostLinkMenu(int) override;

 private:
  class StructurePreview;
  bool validSlot(int) const;
  int linkSlot(int) const;
  void rebuild();
  void updateSelection();
  void makeDepth(int);
  void syncOutput();
  juce::Rectangle<int> panel_, card_;
  UiContext& ctx_;
  NeuralView neural_;
  Plate editPlate_{"CONNEXION", tok::fm}, structurePlate_{"STRUCTURE DE DÉPART", tok::fm};
  struct OpSelector final : juce::ComboBox {
    int start=-1;
    void paint(juce::Graphics&) override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override { start=-1; }
    bool keyPressed(const juce::KeyPress&) override;
    void resized() override;
  };
  OpSelector source_,destination_;
  juce::ComboBox structures_;
  ActionCell connect_{"RELIER", tok::fm}, apply_{"APPLIQUER", tok::fm};
  juce::Label sourceLabel_, destinationLabel_, status_, hint_, selection_, structureHint_, output_;
  std::unique_ptr<StructurePreview> preview_;
  std::array<std::unique_ptr<ContinuousControl>, kMaxRoutes> depths_;
  sbd::r2::net::RouteData data_;
  std::vector<long long> signature_;
  int slot_ = -1, focus_ = -1, hover_ = -1, structure_ = 0;
  bool updating_ = false, cancelling_ = false;
};

}  // namespace sbd::ui

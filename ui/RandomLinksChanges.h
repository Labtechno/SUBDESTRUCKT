#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <memory>

namespace sbd { struct PluginState; }

namespace sbd::ui {

// Relevé du dernier tirage, en lecture seule. Ne conserve pas les états complets
// (banques/captures audio) et ne consulte jamais le processeur pendant le dessin.
class RandomLinksChanges final : public juce::Component, public juce::SettableTooltipClient {
 public:
  RandomLinksChanges();
  ~RandomLinksChanges() override;
  void setStates(const PluginState& before, const PluginState& after);
  void clear();
  int addedCount() const { return added_; }
  int removedCount() const { return removed_; }
  int modifiedCount() const { return modified_; }
  int rowCount() const;
  juce::String rowText(int index) const;
  bool hasResult() const { return result_; }
  void paint(juce::Graphics&) override;
  void resized() override;

 private:
  class Content;
  std::unique_ptr<Content> content_;
  juce::Viewport viewport_;
  int added_ = 0, removed_ = 0, modified_ = 0;
  bool result_ = false;
};

}  // namespace sbd::ui

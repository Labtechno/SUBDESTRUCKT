#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>
#include <memory>
#include <set>
#include <vector>

#include "source/core/PresetOps.h"

namespace sbd {
class SubdestrucktProcessor;
namespace ui {

// Presentation state belongs to this editor. Browsing and metadata actions never
// apply a sound; only the explicit load command invokes the processor transaction.
class PresetLibraryPanel final : public juce::Component, private juce::ListBoxModel, private juce::KeyListener {
 public:
  enum class Source { All, Favorites, Recent, Factory, User };
  enum class Sort { Name, Recent };

  explicit PresetLibraryPanel(SubdestrucktProcessor&);
  ~PresetLibraryPanel() override;
  std::function<void()> onClose;
  void refreshLibrary();
  void refreshCurrentPreset();  // no directory scan unless an actual loaded identity changes
  void focusSearch();
  void paint(juce::Graphics&) override;
  void resized() override;
  bool keyPressed(const juce::KeyPress&) override;

  void setSource(Source);
  Source source() const { return source_; }
  void setSort(Sort);
  void setSearchText(const juce::String&);
  void setTagSelected(const juce::String&, bool);
  void setCollection(const juce::String&);
  void clearFilters();
  int resultCount() const { return static_cast<int>(visible_.size()); }
  const std::vector<PresetInfo>& visiblePresets() const { return visible_; }
  std::string selectedIdentity() const { return selected_; }
  std::string currentIdentity() const { return current_; }
  const PresetInfo* selectedPreset() const;
  bool selectPreset(const std::string& identity);
  bool loadSelected();
  bool toggleSelectedFavorite();
  int importFiles(const std::vector<std::string>& paths);
  juce::String statusText() const { return status_; }
  juce::TextEditor& searchEditor();
  juce::ListBox& resultList();

 private:
  class LibraryLook;
  class ShelfButton;
  class SearchField;
  class ResultList;
  class Sidebar;
  class Details;
  int getNumRows() override { return resultCount(); }
  void paintListBoxItem(int, juce::Graphics&, int, int, bool) override;
  juce::String getNameForRow(int) override;
  juce::String getTooltipForRow(int) override;
  void listBoxItemClicked(int, const juce::MouseEvent&) override;
  void listBoxItemDoubleClicked(int, const juce::MouseEvent&) override;
  void selectedRowsChanged(int) override;
  void returnKeyPressed(int) override;
  bool keyPressed(const juce::KeyPress&, juce::Component*) override;
  void applyFilters();
  void rebuildSidebar();
  void updateButtons();
  void updateSelection();
  void chooseImport();
  bool sourceMatches(const PresetInfo&) const;
  bool toggleFavorite(const std::string&);
  void moveSelection(int delta);
  void setStatus(const juce::String&);

  SubdestrucktProcessor& proc_;
  std::unique_ptr<LibraryLook> look_;
  std::unique_ptr<SearchField> search_;
  std::unique_ptr<ResultList> list_;
  std::unique_ptr<Sidebar> sidebar_;
  std::unique_ptr<Details> details_;
  juce::Viewport sidebarViewport_, detailViewport_;
  juce::ComboBox sortBox_;
  std::unique_ptr<ShelfButton> close_, import_, load_, favorite_, reset_, emptyReset_;
  std::vector<std::unique_ptr<ShelfButton>> sourceButtons_, collectionButtons_, tagButtons_;
  std::unique_ptr<juce::FileChooser> chooser_;
  std::vector<PresetInfo> all_, visible_;
  std::set<juce::String> tags_;
  juce::String collection_, status_, currentName_;
  std::string selected_, current_;
  Source source_ = Source::All;
  Sort sort_ = Sort::Name;
  bool dirty_ = false, rebuilding_ = false;
  bool compact_ = false;
  juce::Rectangle<int> frame_, header_, left_, centre_, right_, searchBox_, footer_;
  juce::Image artwork_;
  std::shared_ptr<const juce::Image> ceramic_;
};

}  // namespace ui
}  // namespace sbd

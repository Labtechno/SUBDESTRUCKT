#pragma once

// Non-parameter choices in SOUND DESIGN (FM editor / modulation matrix).
// Keeps ComboBox's item IDs and notifications while replacing its popup with
// direct mechanical detents. It is not a BoundControl or modulation target.
#include <juce_gui_basics/juce_gui_basics.h>

#include "ui/FocusVisible.h"
#include "ui/MechanicalSelector.h"

namespace sbd::ui {

class MechanicalComboBox final : public juce::ComboBox {
 public:
  MechanicalComboBox() {
    setWantsKeyboardFocus(true);
    setInterceptsMouseClicks(true, false);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
    setDescription(juce::String::fromUTF8("Sélecteur à crans. Flèches : choix précédent/suivant. Taper un nom pour le retrouver."));
  }

  void setAccent(juce::Colour accent) { accent_ = accent; repaint(); }
  std::function<void()> onDismiss;
  std::function<void(int)> onChoiceCommitted;
  bool mechanicalMode() const { return true; }
  int mechanicalLevelCount() const { updateModel(); return mechanical::levels(model_, selectedIndex()); }
  int mechanicalPositionCount(int level = 0) const { updateModel(); return mechanical::positionCount(model_, selectedIndex(), level); }
  juce::Rectangle<float> mechanicalPositionBox(int level, int position) const {
    updateModel();
    return mechanical::positionBox(getLocalBounds().toFloat(), model_, selectedIndex(), level, position);
  }

  void paint(juce::Graphics& g) override {
    updateModel();
    if (static_cast<bool>(getProperties()["selectorOpaque"])) g.fillAll(juce::Colour(0xffe6ecef));
    auto label = getText().isNotEmpty() ? getText() : juce::String::fromUTF8("—");
    const int shown = selectedIndex();
    if (deferredCommit() && browseIndex_ >= 0) label = juce::String::fromUTF8("→ ") + getItemText(browseIndex_);
    mechanical::paint(g, getLocalBounds().toFloat(), model_, options_, {}, shown, accent_,
                      isEnabled(), focusShown(*this, false), isMouseOver(), label);
  }

  void resized() override {
    juce::ComboBox::resized();
    hideComboLabel();
  }
  void lookAndFeelChanged() override {
    juce::ComboBox::lookAndFeelChanged();
    hideComboLabel();
  }
  void parentHierarchyChanged() override {
    juce::ComboBox::parentHierarchyChanged();
    hideComboLabel();
  }

  // Deliberately never opens a popup, including programmatic/AX requests.
  void showPopup() override {
    if (!isEnabled()) return;
    grabKeyboardFocus();
    repaint();
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if (!isEnabled()) return;
    focusNoteMouse();
    grabKeyboardFocus();
    updateModel();
    const auto hit = mechanical::hitInfo(getLocalBounds().toFloat(), model_, selectedIndex(), e.position);
    if (hit.value >= 0) {
      if (hit.leaf) choose(hit.value);
      else { browseIndex_ = hit.value; repaint(); }
    }
  }
  void mouseMove(const juce::MouseEvent& e) override { hoverPoint_ = e.position; hovering_ = true; }
  void mouseEnter(const juce::MouseEvent& e) override { hoverPoint_ = e.position; hovering_ = true; repaint(); }
  void mouseExit(const juce::MouseEvent&) override { hovering_ = false; repaint(); }
  void mouseDrag(const juce::MouseEvent&) override {}
  void mouseUp(const juce::MouseEvent&) override {}
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel) override {
    if (!isEnabled() || wheel.deltaY == 0.f) return;
    step(wheel.deltaY > 0.f ? -1 : 1);
  }
  bool keyStateChanged(bool) override { return false; }
  bool keyPressed(const juce::KeyPress& key) override {
    if (!isEnabled()) return false;
    const int code = key.getKeyCode();
    if (code == juce::KeyPress::leftKey || code == juce::KeyPress::upKey) { step(-1); return true; }
    if (code == juce::KeyPress::rightKey || code == juce::KeyPress::downKey) { step(1); return true; }
    if (code == juce::KeyPress::homeKey) { chooseFirst(0, 1); return true; }
    if (code == juce::KeyPress::endKey) { chooseFirst(getNumItems() - 1, -1); return true; }
    if (code == juce::KeyPress::returnKey) {
      search_.clear();
      if (browseIndex_ >= 0) choose(browseIndex_);
      else { const auto dismiss = onDismiss; if (dismiss) dismiss(); }
      return true;
    }
    if (code == juce::KeyPress::spaceKey &&
        (search_.isEmpty() || juce::Time::getMillisecondCounter() - searchTime_ > 1200)) { step(1); return true; }
    if (code == juce::KeyPress::escapeKey) {
      search_.clear(); browseIndex_ = -1; repaint();
      const auto dismiss = onDismiss;
      if (dismiss) dismiss();
      return true;
    }
    if (key.getModifiers().isCommandDown() || key.getModifiers().isCtrlDown() || key.getModifiers().isAltDown()) return false;
    const auto character = key.getTextCharacter();
    if (character >= 32 && character != 127) {
      const auto now = juce::Time::getMillisecondCounter();
      if (now - searchTime_ > 1200) search_.clear();
      searchTime_ = now;
      search_ += juce::String::charToString(character);
      // Large destination catalogues remain directly reachable without hundreds
      // of arrow presses. No new parameter or routing state is introduced.
      int match = findText(search_);
      if (match < 0 && search_.length() > 1) {
        search_ = juce::String::charToString(character);
        match = findText(search_);
      }
      if (match >= 0) navigateTo(match);
      return true;
    }
    return false;
  }
  void focusLost(FocusChangeType cause) override {
    juce::ComboBox::focusLost(cause);
    if (onDismiss) {
      juce::Component::SafePointer<MechanicalComboBox> self(this);
      juce::MessageManager::callAsync([self] {
        if (self != nullptr && !self->hasKeyboardFocus(true)) {
          const auto dismiss = self->onDismiss;
          if (dismiss) dismiss();
        }
      });
    }
  }

  juce::String getTooltip() override {
    auto tip = juce::ComboBox::getTooltip();
    if (getText().isNotEmpty() && !tip.contains(getText())) tip = getText() + (tip.isEmpty() ? "" : "\n" + tip);
    if (hovering_) {
      updateModel();
      const auto hint = mechanical::hoverLabel(getLocalBounds().toFloat(), model_, selectedIndex(), hoverPoint_);
      if (hint.isNotEmpty()) tip += "\n" + hint;
    }
    return tip + juce::String::fromUTF8("\nSélecteur à crans · flèches ou recherche au clavier");
  }

  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    struct Value final : juce::AccessibilityTextValueInterface {
      explicit Value(MechanicalComboBox& owner) : c(owner) {}
      bool isReadOnly() const override { return !c.isEnabled(); }
      juce::String getCurrentValueAsString() const override {
        return c.deferredCommit() && c.browseIndex_ >= 0
            ? juce::String::fromUTF8("Choix en attente : ") + c.getItemText(c.browseIndex_)
            : c.getText();
      }
      void setValueAsString(const juce::String& text) override {
        if (!c.isEnabled()) return;
        for (int i = 0; i < c.getNumItems(); ++i)
          if (c.getItemText(i).equalsIgnoreCase(text)) { c.choose(i); return; }
      }
      MechanicalComboBox& c;
    };
    return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::slider,
        juce::AccessibilityActions().addAction(juce::AccessibilityActionType::press, [this] {
          if (!isEnabled()) return;
          if (deferredCommit() && browseIndex_ >= 0) choose(browseIndex_); else step(1);
        }),
        juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
  }

 private:
  int selectedIndex() const {
    if (observedId_ != getSelectedId()) { observedId_ = getSelectedId(); browseIndex_ = -1; }
    return browseIndex_ >= 0 ? browseIndex_ : getSelectedItemIndex();
  }
  void updateModel() const {
    // These catalogues are immutable after construction; count invalidates the
    // cache while they are being populated. Parameter changes do not rebuild it.
    if (cachedCount_ == getNumItems()) return;
    options_.clear();
    for (int i = 0; i < getNumItems(); ++i) options_.add(getItemText(i));
    model_ = mechanical::makeModel(options_);
    cachedCount_ = getNumItems();
    browseIndex_ = -1;
  }
  void hideComboLabel() {
    for (auto* child : getChildren()) {
      child->setInterceptsMouseClicks(false, false);
      child->setVisible(false);
      child->setAccessible(false);
    }
  }
  void choose(int index) {
    if (!isEnabled() || index < 0 || index >= getNumItems() || !isItemEnabled(getItemId(index))) return;
    browseIndex_ = -1;
    juce::Component::SafePointer<MechanicalComboBox> self(this);
    setSelectedItemIndex(index, juce::sendNotificationSync);
    if (self != nullptr) {
      self->repaint();
      const auto committed = self->onChoiceCommitted;
      if (committed) committed(self->getSelectedId());
    }
  }
  bool deferredCommit() const { return static_cast<bool>(getProperties()["selectorDeferredCommit"]); }
  void navigateTo(int index) {
    if (deferredCommit()) {
      selectedIndex();  // synchronise the observed external value before a local preview
      if (index >= 0 && index < getNumItems() && isItemEnabled(getItemId(index))) {
        browseIndex_ = index;
        repaint();
        if (auto* ax = getAccessibilityHandler()) ax->notifyAccessibilityEvent(juce::AccessibilityEvent::valueChanged);
      }
    } else choose(index);
  }
  void chooseFirst(int first, int direction) {
    for (int i = first; i >= 0 && i < getNumItems(); i += direction)
      if (isItemEnabled(getItemId(i))) { navigateTo(i); return; }
  }
  void step(int direction) { chooseFirst(selectedIndex() + direction, direction); }
  int findText(const juce::String& query) const {
    for (int i = 0; i < getNumItems(); ++i)
      if (isItemEnabled(getItemId(i)) && getItemText(i).startsWithIgnoreCase(query)) return i;
    for (int i = 0; i < getNumItems(); ++i)
      if (isItemEnabled(getItemId(i)) && getItemText(i).containsIgnoreCase(query)) return i;
    return -1;
  }
  juce::Colour accent_{0xff9b75ff};
  mutable int cachedCount_ = -1;
  mutable juce::StringArray options_;
  mutable mechanical::Model model_;
  mutable int observedId_ = -1, browseIndex_ = -1;
  juce::String search_;
  juce::uint32 searchTime_ = 0;
  juce::Point<float> hoverPoint_;
  bool hovering_ = false;
};

}  // namespace sbd::ui

#include "ui/TensorControls.h"
#include "ui/FocusVisible.h"
#include "ui/MicroChoice.h"
#include "ui/day/DayStyle.h"

namespace sbd::ui {
namespace {
bool lane(ParamId id) {
  return id >= ParamId::TensorSwingPitch && id <= ParamId::TensorSwingD;
}
bool segments(ParamId id) {
  return id == ParamId::TensorSeedMode || id == ParamId::TensorCurveAPolarity ||
         id == ParamId::TensorCurveBPolarity || id == ParamId::TensorCurveCPolarity ||
         id == ParamId::TensorCurveDPolarity;
}
}  // namespace

juce::String tensorCaption(ParamId id) {
  static constexpr const char* names[] = {
      "RATE", "SWING", "CV A OUTPUT", "CV B OUTPUT", "CV C OUTPUT", "CV D OUTPUT",
      "PATTERN", "GATE POLICY", "ENABLED", "PROBABILITY", "RANGE", "ROOT", "SCALE",
      "HIGH WORD", "LOW WORD", "LOCKED / EVOLVING", "PITCH / GATE", "A", "B", "C", "D", "RESYNC"};
  static constexpr const char* drift[] = {
      "VARIATION", "PROBABILITY", "DEVIATION", "HALF LIFE", "UNI / BI", "OUTPUT LEVEL"};
  static_assert(std::size(names) + 4 * std::size(drift) == kNumParams - kNumSoundParams);
  if (!isTensorParam(id)) return {};
  const auto i = static_cast<std::size_t>(idx(id) - kNumSoundParams);
  return i < std::size(names) ? names[i] : drift[(i - std::size(names)) % std::size(drift)];
}

std::unique_ptr<juce::Component> makeTensorControl(UiContext& ctx, ParamId id, bool alias) {
  if (!isTensorParam(id)) return {};
  const auto type = paramSpec(id).type;
  if (type == ParamType::Int) {
    auto micro = std::make_unique<ContinuousControl>(ctx, id, Form::Rotary, Density::Micro);
    micro->setCaption(tensorCaption(id));
    return micro;
  }
  // La liste de l’Inspector montre les seize options de Pattern dans une seule cellule.
  if (type == ParamType::Choice && (alias || (!segments(id) && id != ParamId::TensorPattern)))
    return std::make_unique<MicroChoice>(ctx, id, tensorCaption(id), day::graphite);
  return std::make_unique<TensorKeys>(ctx, id);
}

void cancelTensorGesture(juce::Component& c) {
  if (auto* b = asBound(&c); !b || !isTensorParam(b->boundId())) return;
  if (auto* micro = dynamic_cast<ContinuousControl*>(&c)) micro->cancelGesture();
  if (auto* list = dynamic_cast<MicroChoice*>(&c)) list->cancelGesture();
  if (auto* keys = dynamic_cast<TensorKeys*>(&c)) keys->cancelGesture();
}

TensorKeys::TensorKeys(UiContext& c, ParamId id)
    : BoundControl(c), id_(id), caption_(tensorCaption(id)), link_(c.proc, id, [this] { repaint(); }) {
  const auto& spec = paramSpec(id);
  setTitle(spec.name);
  setHelpText(spec.stableId);
  setTooltip(spec.name);
  setWantsKeyboardFocus(true);
  setMouseCursor(juce::MouseCursor::PointingHandCursor);
  for (int i = 0; i < choiceCount(id); ++i) options_.add(choiceLabel(id, i));
}

const char* TensorKeys::labelFamily() const {
  return options_.isEmpty() ? "NEURAL CELL" : "SYNAPTIC TRACK";
}

void TensorKeys::userSet(float value) {
  if (isEnabled() && std::isfinite(value)) link_.complete(sanitize(id_, value));
}

void TensorKeys::showBank(int bank) {
  if (id_ != ParamId::TensorPattern || bank < -1 || bank > 1 || bank_ == bank) return;
  cancelGesture();
  bank_ = bank;
  repaint();
}

juce::Rectangle<int> TensorKeys::keyBox(int index) const {
  if (index < 0 || index >= std::max(1, options_.size())) return {};
  if (options_.isEmpty()) return getLocalBounds();
  const bool memory = id_ == ParamId::TensorPattern;
  if (memory && bank_ >= 0 && index / 8 != bank_) return {};
  const int cols = memory ? 8 : 2;
  const int rows = memory && bank_ < 0 ? 2 : 1;
  const int x = index % cols, y = rows == 2 ? index / cols : 0;
  return juce::Rectangle<int>::leftTopRightBottom(x * getWidth() / cols, y * getHeight() / rows,
                                                 (x + 1) * getWidth() / cols, (y + 1) * getHeight() / rows);
}

int TensorKeys::keyAt(juce::Point<int> point) const {
  for (int i = 0; i < std::max(1, options_.size()); ++i)
    if (keyBox(i).contains(point)) return i;
  return -1;
}

void TensorKeys::paint(juce::Graphics& g) {
  const auto& p = day::painter();
  const int selected = juce::roundToInt(shownBase());
  const bool focus = focusShown(*this);
  const auto state = day::state(!isEnabled(), pressed_ >= 0, isMouseOver(), focus);
  const auto box = getLocalBounds().toFloat().reduced(2);
  if (segments(id_)) {
    p.tabs(g, box, {options_[0].toUpperCase(), options_[1].toUpperCase()}, selected);
    if (focus) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(box.expanded(1), 3, 1.4f);
    }
  } else if (options_.isEmpty()) {
    if (!lane(id_)) {
      p.key(g, box, caption_, state, day::graphite, true, selected != 0);
      return;
    }
    p.key(g, box, {}, state, day::graphite);
    p.text(g, box.withTrimmedLeft(10), caption_, 10.5f, selected ? day::graphite : day::smoke, day::Face::bold);
    const juce::Rectangle<float> insert(box.getX() + 6, box.getCentreY() - 3, 6, 6);
    g.setColour(selected ? juce::Colours::white : day::smoke);
    g.fillRoundedRectangle(insert, 1);
    g.setColour(day::smoke);
    g.drawRoundedRectangle(insert, 1, 1);
    if (selected) g.fillRoundedRectangle(box.reduced(5, 2).removeFromBottom(1.5f), .7f);
  } else {
    for (int i = 0; i < options_.size(); ++i) {
      const auto r = keyBox(i).toFloat().reduced(2, 3);
      if (r.isEmpty()) continue;
      const auto keyState = day::state(!isEnabled(), pressed_ == i, keyAt(getMouseXYRelative()) == i && isMouseOver(),
                                       focus && i == selected);
      if (i != selected) {
        p.key(g, r, options_[i], keyState);
      } else {
        g.setColour(day::smoke);
        g.fillRoundedRectangle(r, 2);
        p.text(g, r, options_[i], 12, juce::Colours::white, day::Face::bold);
        g.setColour(juce::Colours::white);
        g.fillRoundedRectangle(r.reduced(5, 2).removeFromBottom(1.5f), .7f);
        if (focus) {
          g.setColour(day::graphite);
          g.drawRoundedRectangle(r.expanded(1.5f), 3, 1.4f);
        }
      }
    }
  }
}

void TensorKeys::mouseDown(const juce::MouseEvent& e) {
  if (!isEnabled() || !e.mods.isLeftButtonDown()) return;
  const int hit = keyAt(e.getPosition());
  if (hit < 0) return;
  juce::Component::SafePointer<TensorKeys> self(this);
  if (isShowing()) grabKeyboardFocus();
  if (!self) return;
  link_.begin();
  if (link_.pending()) pressed_ = hit;
  repaint();
  if (ctx_.select) ctx_.select(id_);
}

void TensorKeys::mouseUp(const juce::MouseEvent& e) {
  if (pressed_ < 0) return;
  if (!isEnabled() || pressed_ != keyAt(e.getPosition())) return cancelGesture();
  const int value = options_.isEmpty() ? int(link_.base() < .5f) : pressed_;
  pressed_ = -1;
  link_.during(static_cast<float>(value));
  repaint();
  link_.end();
}

void TensorKeys::cancelGesture() {
  if (pressed_ < 0) return;
  pressed_ = -1;
  link_.cancel();
  repaint();
}

bool TensorKeys::keyPressed(const juce::KeyPress& k) {
  using Key = juce::KeyPress;
  const auto key = k.getKeyCode();
  if (key == Key::escapeKey && pressed_ >= 0) return cancelGesture(), true;
  if (!isEnabled() || pressed_ >= 0) return false;
  const int count = std::max(2, options_.size());
  const int value = juce::roundToInt(shownBase());
  int next = value;
  if (key == Key::returnKey || key == Key::spaceKey) next = (value + 1) % count;
  else if (key == Key::homeKey) next = 0;
  else if (key == Key::endKey) next = count - 1;
  else if (key == Key::leftKey) --next;
  else if (key == Key::rightKey) ++next;
  else if (key == Key::upKey) next -= count == 16 ? 8 : 1;
  else if (key == Key::downKey) next += count == 16 ? 8 : 1;
  else if (key == Key::deleteKey || key == Key::backspaceKey) next = juce::roundToInt(paramSpec(id_).defaultValue);
  else return false;
  next = juce::jlimit(0, count - 1, next);
  if (bank_ >= 0) showBank(next / 8);
  juce::Component::SafePointer<TensorKeys> self(this);
  if (ctx_.select) ctx_.select(id_);
  if (self) userSet(static_cast<float>(next));
  return true;
}

std::unique_ptr<juce::AccessibilityHandler> TensorKeys::createAccessibilityHandler() {
  struct Value final : juce::AccessibilityTextValueInterface {
    explicit Value(TensorKeys& owner) : keys(owner) {}
    bool isReadOnly() const override { return false; }
    juce::String getCurrentValueAsString() const override {
      const auto value = juce::roundToInt(keys.shownBase());
      return keys.options_.isEmpty() ? juce::String(value ? "ON" : "OFF") : keys.options_[value];
    }
    void setValueAsString(const juce::String& text) override {
      const auto i = keys.options_.isEmpty() ? juce::StringArray{"OFF", "ON"}.indexOf(text, true)
                                            : keys.options_.indexOf(text, true);
      if (i >= 0) keys.userSet(static_cast<float>(i));
    }
    TensorKeys& keys;
  };
  return std::make_unique<juce::AccessibilityHandler>(*this,
      options_.isEmpty() ? juce::AccessibilityRole::toggleButton : juce::AccessibilityRole::comboBox,
      juce::AccessibilityActions().addAction(juce::AccessibilityActionType::press, [this] {
        keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
      }), juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}
}  // namespace sbd::ui

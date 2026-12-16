#include "ui/TensorControls.h"
#include "ui/FocusVisible.h"
#include "ui/MicroChoice.h"
#include "ui/day/DayStyle.h"
#include "ui/r2/ComponentIds.h"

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
bool toggleKey(TensorCommand command) {
  return command == TensorCommand::Follow || command == TensorCommand::Run || command == TensorCommand::Help;
}

bool bankKey(TensorCommand command) {
  return command == TensorCommand::BankA || command == TensorCommand::BankB;
}

const char* actionId(TensorCommand command) {
  static constexpr const char* ids[] = {
      "action:t5.edit", "action:t5.copy", "action:t5.paste", "action:t5.length.minus",
      "action:t5.length.plus", "action:t5.follow", "action:t5.run", "action:t5.reset", "action:t5.resync",
      "action:t5.help", "nav:t5/bank/a", "nav:t5/bank/b"};
  static_assert(std::size(ids) == static_cast<std::size_t>(TensorCommand::Count));
  return ids[static_cast<std::size_t>(command)];
}

juce::String actionCaption(TensorCommand command) {
  static constexpr const char* names[] = {"EDIT", "COPY", "PASTE", "LENGTH −", "LENGTH +", "EDIT FOLLOWS PLAY",
                                           "RUN", "RESET", "RESYNC", "HELP", "A", "B"};
  static_assert(std::size(names) == static_cast<std::size_t>(TensorCommand::Count));
  const auto ref = juce::String(actionId(command)).fromFirstOccurrenceOf(":", false, false).replaceCharacter('/', '.');
  return nomenclatureText(ref.toRawUTF8(), nomen::kOut, juce::String::fromUTF8(names[static_cast<std::size_t>(command)]));
}
}  // namespace

// Les zones sont des cibles au sein d'un seul composant de dessin. Les
// cases liées au registre conservent leur propre param:<StableID>.
const char* tensorGridId(int zone) {
  static constexpr const char* ids[] = {
      "nav:t5/grid/keys", "nav:t5/grid/a", "nav:t5/grid/b", "nav:t5/grid/c", "nav:t5/grid/d",
      "action:t5.grid.oct.minus", "action:t5.grid.oct.plus", "nav:t5/grid/page1", "nav:t5/grid/page2",
      "action:t5.grid.follow", "action:t5.grid.numbers", "action:t5.grid.draw", "action:t5.grid.field",
      "action:t5.grid.gate", "action:t5.grid.rest", "action:t5.grid.tie", "action:t5.grid.note.minus",
      "action:t5.grid.note.plus", "action:t5.grid.level.minus", "action:t5.grid.level.plus",
      "action:t5.grid.length.minus", "action:t5.grid.length.plus", "action:t5.grid.probability.minus",
      "action:t5.grid.probability.plus"};
  return juce::isPositiveAndBelow(zone, static_cast<int>(std::size(ids))) ? ids[zone] : "";
}

juce::String tensorGridCaption(int zone) {
  static constexpr const char* names[] = {
      "KEYS", "CV A", "CV B", "CV C", "CV D", "OCT −", "OCT +", "01–32", "33–64", "FOLLOW", "STEP", "KEYS",
      "GATE", "GATE", "REST", "TIE", "NOTE −", "NOTE +", "LEVEL −", "LEVEL +", "LENGTH −", "LENGTH +",
      "PROBABILITY −", "PROBABILITY +"};
  if (!juce::isPositiveAndBelow(zone, static_cast<int>(std::size(names)))) return {};
  const auto ref = juce::String(tensorGridId(zone)).fromFirstOccurrenceOf(":", false, false).replaceCharacter('/', '.');
  return nomenclatureText(ref.toRawUTF8(), nomen::kOut, juce::String::fromUTF8(names[zone]));
}

void attachTensorCompositionIds(TensorCompose& compose) {
  static constexpr const char* ids[] = {
      "action:t5.compose.random", "action:t5.compose.alter", "action:t5.compose.all",
      "action:t5.compose.keys", "action:t5.compose.gate", "action:t5.compose.a", "action:t5.compose.b",
      "action:t5.compose.c", "action:t5.compose.d", "action:t5.compose.musical", "action:t5.compose.free",
      "action:t5.compose.curve", "action:t5.compose.range", "action:t5.compose.low.minus",
      "action:t5.compose.low.plus", "action:t5.compose.high.minus", "action:t5.compose.high.plus",
      "action:t5.compose.root", "action:t5.compose.scale", "action:t5.compose.amount",
      "action:t5.compose.density", "action:t5.compose.tie", "action:t5.compose.execute",
      "action:t5.compose.diagnostic"};
  static_assert(std::size(ids) == static_cast<std::size_t>(TensorCompose::Zone::Count));
  for (std::size_t i = 0; i < std::size(ids); ++i)
    compose.control(static_cast<TensorCompose::Zone>(i)).setComponentID(ids[i]);
}

juce::String tensorCaption(ParamId id) {
  static constexpr const char* names[] = {
      "RATE", "SWING", "CV A OUTPUT", "CV B OUTPUT", "CV C OUTPUT", "CV D OUTPUT",
      "PATTERN", "GATE POLICY", "ENABLED", "PROBABILITY", "RANGE", "ROOT", "SCALE",
      "HIGH WORD", "LOW WORD", "LOCKED / EVOLVING", "PITCH / GATE", "A", "B", "C", "D", "RESYNC"};
  static constexpr const char* drift[] = {
      "VARIATION", "PROBABILITY", "DEVIATION", "HALF LIFE", "UNI / BI", "OUTPUT LEVEL"};
  static_assert(std::size(names) + 4 * std::size(drift) + 1 == kNumParams - kNumSoundParams);
  static_assert(idx(ParamId::TensorEnabled) == kNumParams - 1);
  if (id == ParamId::TensorEnabled) return "TENSOR";
  if (!isTensorParam(id)) return {};
  const auto i = static_cast<std::size_t>(idx(id) - kNumSoundParams);
  return i < std::size(names) ? names[i] : drift[(i - std::size(names)) % std::size(drift)];
}

std::unique_ptr<juce::Component> makeTensorControl(UiContext& ctx, ParamId id, bool alias) {
  if (!isTensorParam(id)) return {};
  const auto type = paramSpec(id).type;
  std::unique_ptr<juce::Component> control;
  if (type == ParamType::Int) {
    auto micro = std::make_unique<ContinuousControl>(ctx, id, Form::Rotary, Density::Micro);
    micro->setCaption(tensorCaption(id));
    control = std::move(micro);
  }
  // La liste de l’Inspector montre les seize options de Pattern dans une seule cellule.
  else if (type == ParamType::Choice && (alias || (!segments(id) && id != ParamId::TensorPattern)))
    control = std::make_unique<MicroChoice>(ctx, id, tensorCaption(id), day::graphite);
  else
    control = std::make_unique<TensorKeys>(ctx, id);
  control->setComponentID(ids::param(id));
  return control;
}

void cancelTensorGesture(juce::Component& c) {
  if (auto* action = dynamic_cast<TensorButton*>(&c)) return action->cancelGesture();
  if (auto* b = asBound(&c); !b || !isTensorParam(b->boundId())) return;
  if (auto* micro = dynamic_cast<ContinuousControl*>(&c)) micro->cancelGesture();
  if (auto* list = dynamic_cast<MicroChoice*>(&c)) list->cancelGesture();
  if (auto* keys = dynamic_cast<TensorKeys*>(&c)) keys->cancelGesture();
}

TensorButton::TensorButton(UiContext& ctx, TensorCommand command)
    : processor_(ctx.proc), command_(command) {
  setComponentID(actionId(command));
  setTitle(actionCaption(command));
  setWantsKeyboardFocus(true);
  setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

void TensorButton::update(int target, bool follow, bool localRun, bool help, int bank, bool available) {
  if (command_ == TensorCommand::Run || command_ == TensorCommand::Reset || command_ == TensorCommand::Resync) {
    const bool enabled = processor_.tensorEnabled();
    if (!enabled) cancelGesture();
    setEnabled(enabled);
  }
  const bool on = (command_ == TensorCommand::Follow && follow) ||
                  (command_ == TensorCommand::Run && available && localRun) ||
                  (command_ == TensorCommand::Help && help) ||
                  (command_ == TensorCommand::BankA && bank == 0) ||
                  (command_ == TensorCommand::BankB && bank == 1);
  const int shown = command_ == TensorCommand::Edit ? target : -1;
  const bool known = command_ != TensorCommand::Run || available;
  if (target_ == shown && on_ == on && available_ == known) return;
  target_ = shown;
  on_ = on;
  available_ = known;
  repaint();
}

int TensorButton::frozenTarget() const {
  if (!pending()) return -1;
  switch (command_) {
    case TensorCommand::Edit:
    case TensorCommand::Copy:
    case TensorCommand::Paste:
    case TensorCommand::LengthMinus:
    case TensorCommand::LengthPlus:
    case TensorCommand::Follow: return edit_->target();
    default: return -1;
  }
}

juce::String TensorButton::valueText() const {
  if (command_ == TensorCommand::Edit) {
    const int target = pending() ? edit_->target() : target_;
    return validTensorMemory(target) ? juce::String(choiceLabel(ParamId::TensorPattern, target))
                                     : juce::String::fromUTF8("—");
  }
  if (command_ == TensorCommand::Run && !available_) return juce::String::fromUTF8("—");
  if (toggleKey(command_) || bankKey(command_)) return on_ ? "ON" : "OFF";
  return {};
}

void TensorButton::paint(juce::Graphics& g) {
  const auto& paint = day::painter();
  const auto box = getLocalBounds().toFloat().reduced(2);
  const auto state = day::state(!isEnabled(), pending(), isMouseOver(), focusShown(*this));
  if (command_ == TensorCommand::Edit) {
    paint.field(g, box, {}, {}, {}, state);
    paint.text(g, box.withTrimmedLeft(9).withTrimmedRight(18), valueText(), 16, day::graphite,
               day::Face::bold, juce::Justification::centredLeft);
  } else if (toggleKey(command_)) {
    paint.key(g, box, getTitle(), state, {}, true, on_, valueText());
  } else if (command_ == TensorCommand::LengthMinus || command_ == TensorCommand::LengthPlus) {
    paint.key(g, box, {}, state);
    paint.text(g, box, getTitle().getLastCharacters(1), 14, day::graphite, day::Face::bold);
  } else {
    paint.key(g, box, getTitle(), state, bankKey(command_) && on_ ? day::graphite : juce::Colour{});
  }
}

juce::StringArray TensorButton::menuChoices(bool secondary) const {
  if (command_ != TensorCommand::Edit) return {};
  if (secondary) return {"Copy", "Paste"};
  juce::StringArray items;
  for (int i = 0; i < tensor::memoryCount; ++i) items.add(choiceLabel(ParamId::TensorPattern, i));
  items.add(actionCaption(TensorCommand::Follow));
  return items;
}

bool TensorButton::beginAction(bool secondary) {
  if (!isEnabled() || pending() || (secondary && command_ != TensorCommand::Edit)) return false;
  auto capture = processor_.beginTensorEdit();
  if (!validTensorMemory(capture.target())) return false;
  edit_ = std::make_unique<Edit>(std::move(capture));
  secondary_ = secondary;
  ++ticket_;
  repaint();
  return true;
}

bool TensorButton::apply(const Edit& capture, int choice) {
  auto command = command_;
  // Une automation peut couper TENSOR entre l'appui et le prochain tick de la vue.
  if ((command == TensorCommand::Run || command == TensorCommand::Reset || command == TensorCommand::Resync) &&
      !processor_.tensorEnabled()) return false;
  if (command == TensorCommand::Edit && secondary_) {
    if (choice != 1 && choice != 2) return false;
    command = choice == 1 ? TensorCommand::Copy : TensorCommand::Paste;
  }

  // Ces quatre opérations délèguent la validation de la cible et de la
  // révision au processeur, sous le même verrou que l'écriture. Le collage
  // y retrouve aussi le presse-papiers de l'appui, même après une autre copie.
  if (command == TensorCommand::Copy) return processor_.copyTensor(capture).status == TensorStatus::Copied;
  if (command == TensorCommand::Paste) return processor_.pasteTensor(capture).changed();
  if (command == TensorCommand::LengthMinus || command == TensorCommand::LengthPlus) {
    tensor::Pattern pattern;
    if (!capture.read(pattern)) return false;
    const int length = pattern.length + (command == TensorCommand::LengthMinus ? -1 : 1);
    if (length < 1 || length > tensor::stepCount) return false;
    pattern.length = static_cast<std::uint8_t>(length);
    return processor_.editTensor(capture, pattern).changed();
  }

  // Le reste utilise les commandes immédiates T3, seulement si le projet
  // est toujours celui du début du geste. PLAY peut avoir avancé entre-temps.
  const auto now = processor_.beginTensorEdit();
  if (!validTensorMemory(now.target()) || now.revision() != capture.revision()) return false;
  switch (command) {
    case TensorCommand::Edit:
      if (choice == tensor::memoryCount + 1) return processor_.setTensorFollow(true);
      return choice >= 1 && choice <= tensor::memoryCount && processor_.selectTensorMemory(choice - 1);
    case TensorCommand::Follow: {
      const bool follow = !capture.projection().tensor.editFollow;
      if (!follow && now.target() != capture.target()) return processor_.selectTensorMemory(capture.target());
      return processor_.setTensorFollow(follow);
    }
    case TensorCommand::Run: processor_.requestTensorRun(); return true;
    case TensorCommand::Reset: processor_.requestTensorReset(); return true;
    case TensorCommand::Resync: processor_.requestTensorResync(); return true;
    case TensorCommand::Help:
    case TensorCommand::BankA:
    case TensorCommand::BankB: return true;  // état local de la vue, sans Undo
    default: return false;
  }
}

bool TensorButton::finishAction(int choice) {
  if (!pending()) return false;
  // Une validation peut notifier l'éditeur et détruire le composant.
  auto capture = std::move(edit_);
  ++ticket_;
  repaint();
  if (!isEnabled() || (command_ == TensorCommand::Edit && choice == 0)) return false;
  const auto command = command_;
  juce::Component::SafePointer<TensorButton> self(this);
  const bool accepted = apply(*capture, choice);
  if (accepted && self && self->onAction) {
    auto callback = self->onAction;
    callback(command);
  }
  return accepted;
}

void TensorButton::cancelGesture() {
  if (!pending()) return;
  ++ticket_;
  edit_.reset();
  repaint();
}

void TensorButton::openMenu(bool secondary) {
  if (!beginAction(secondary)) return;
  const auto choices = menuChoices(secondary);
  const int selected = edit_->projection().tensor.editFollow ? tensor::memoryCount : edit_->target();
  juce::PopupMenu menu;
  for (int i = 0; i < choices.size(); ++i) {
    if (i == tensor::memoryCount) menu.addSeparator();
    menu.addItem(i + 1, choices[i], true, !secondary && i == selected);
  }
  const auto ticket = ticket_;
  juce::Component::SafePointer<TensorButton> self(this);
  menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withDeletionCheck(*this),
                     [self, ticket](int result) {
                       if (self && ticket == self->ticket_) self->finishAction(result);
                     });
}

void TensorButton::mouseDown(const juce::MouseEvent& e) {
  const bool secondary = e.mods.isPopupMenu();
  if (!isEnabled() || (!secondary && !e.mods.isLeftButtonDown())) return;
  juce::Component::SafePointer<TensorButton> self(this);
  if (isShowing()) grabKeyboardFocus();
  if (!self) return;
  if (command_ == TensorCommand::Edit) openMenu(secondary);
  else if (!secondary) beginAction();
}

void TensorButton::mouseUp(const juce::MouseEvent& e) {
  if (command_ == TensorCommand::Edit || !pending()) return;
  if (getLocalBounds().contains(e.getPosition())) finishAction();
  else cancelGesture();
}

void TensorButton::focusLost(FocusChangeType) {
  // Le menu JUCE prend le focus jusqu'au choix ou à Échap.
  if (command_ != TensorCommand::Edit) cancelGesture();
  repaint();
}

bool TensorButton::keyPressed(const juce::KeyPress& k) {
  const auto code = k.getKeyCode();
  if (code == juce::KeyPress::escapeKey && pending()) return cancelGesture(), true;
  if (!isEnabled() || pending()) return false;
  if (command_ == TensorCommand::Edit && code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown())
    return openMenu(true), true;
  if (code != juce::KeyPress::returnKey && code != juce::KeyPress::spaceKey) return false;
  if (command_ == TensorCommand::Edit) openMenu(false);
  else if (beginAction()) finishAction();
  return true;
}

std::unique_ptr<juce::AccessibilityHandler> TensorButton::createAccessibilityHandler() {
  using Role = juce::AccessibilityRole;
  using Action = juce::AccessibilityActionType;
  struct Value final : juce::AccessibilityTextValueInterface {
    explicit Value(TensorButton& owner) : button(owner) {}
    bool isReadOnly() const override { return true; }
    juce::String getCurrentValueAsString() const override { return button.valueText(); }
    void setValueAsString(const juce::String&) override {}
    TensorButton& button;
  };
  const bool edit = command_ == TensorCommand::Edit;
  const bool toggle = toggleKey(command_) || bankKey(command_);
  auto press = [this] { keyPressed(juce::KeyPress(juce::KeyPress::returnKey)); };
  juce::AccessibilityActions actions;
  actions.addAction(Action::press, press);
  if (toggle) actions.addAction(Action::toggle, press);
  if (edit) actions.addAction(Action::showMenu, [this] { openMenu(true); });
  const auto role = edit ? Role::comboBox : toggle ? Role::toggleButton : Role::button;
  return std::make_unique<juce::AccessibilityHandler>(*this, role, std::move(actions),
      juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}

TensorKeys::TensorKeys(UiContext& c, ParamId id)
    : BoundControl(c), id_(id), caption_(tensorCaption(id)), link_(c.proc, id, [this] { repaint(); }) {
  const auto& spec = paramSpec(id);
  setTitle(spec.name);
  setHelpText(spec.stableId);
  setTooltip(spec.name);
  setWantsKeyboardFocus(true);
  setMouseCursor(juce::MouseCursor::PointingHandCursor);
  for (int i = 0; i < choiceCount(id); ++i)
    options_.add(nomenclatureCaption(id, "SYNAPTIC TRACK", choiceLabel(id, i), i));
  caption_ = nomenclatureCaption(id, labelFamily(), caption_);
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
  const auto press = [this] { keyPressed(juce::KeyPress(juce::KeyPress::spaceKey)); };
  juce::AccessibilityActions actions;
  actions.addAction(juce::AccessibilityActionType::press, press);
  if (id_ == ParamId::TensorEnabled) actions.addAction(juce::AccessibilityActionType::toggle, press);
  return std::make_unique<juce::AccessibilityHandler>(*this,
      options_.isEmpty() ? juce::AccessibilityRole::toggleButton : juce::AccessibilityRole::comboBox,
      std::move(actions), juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}
}  // namespace sbd::ui

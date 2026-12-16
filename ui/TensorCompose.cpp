#include "ui/TensorControls.h"
#include "ui/FocusVisible.h"
#include "ui/day/DayStyle.h"
#include "tensor/CompositionDispatch.h"

#include <cmath>

namespace sbd::ui {
namespace {
using Z = TensorCompose::Zone;
int index(Z z) { return static_cast<int>(z); }
Z offset(Z z, int n) { return static_cast<Z>(index(z) + n); }
bool micro(Z z) { return z >= Z::Amount && z <= Z::Tie; }
bool list(Z z) { return z == Z::Curve || z == Z::Root || z == Z::Scale; }
bool step(Z z) { return z >= Z::LowMinus && z <= Z::HighPlus; }
bool high(Z z) { return z == Z::HighMinus || z == Z::HighPlus; }
int initial(Z z) { return z == Z::Amount ? 25 : z == Z::Density ? 60 : 20; }
ParamId namesFor(Z z) { return z == Z::Root ? ParamId::TensorMutationRoot : ParamId::TensorMutationScale; }
int items(Z z) { return z == Z::Curve ? 2 : choiceCount(namesFor(z)); }
juce::String item(Z z, int i) {
  if (z == Z::Curve) return i == 0 ? "Random" : "Smooth";
  return choiceLabel(namesFor(z), i);
}
bool decode(const TensorCompositionOptions& o, tensor::RandomV3Config& c) {
  return tensor::decodeRandomV3Config(o.randomV3Config.data(), o.randomV3Config.size(), c);
}
bool unchanged(const TensorCompositionOptions& o, const TensorState& t) {
  return o.randomV3Config == t.randomV3Config && o.randomScope == t.randomScope && o.alterScope == t.alterScope &&
         o.alterMode == t.alterMode && o.alterAmount == t.alterAmount && o.curveCharacter == t.curveCharacter;
}
}  // namespace

bool TensorCompose::effective(Zone z) const {
  const int s = scope();
  const bool freeMode = alter_ && options_.alterMode == 1;
  if (z == Z::Amount) return alter_;
  if (z == Z::Musical || z == Z::Free) return alter_ && s <= 2;
  if (z == Z::Curve) return s == 0 || s >= 3;
  if (z == Z::Range || step(z)) return s <= 1;
  if (z == Z::Root || z == Z::Scale) return s <= 1 && !freeMode;
  if (z == Z::Density || z == Z::Tie) return (s == 0 || s == 2) && !freeMode;
  if (z >= Z::All && z <= Z::CvD) return index(z) - index(Z::All) < scopeCount();
  return true;
}

juce::String TensorCompose::label(Zone z) const {
  static constexpr const char* names[] = {
    "RANDOM", "ALTER", "ALL", "KEYS", "GATE", "CV A", "CV B", "CV C", "CV D",
    "MUSICAL", "FREE", "CURVE", "MIDI RANGE LOW / HIGH", "LOW −", "LOW +", "HIGH −", "HIGH +",
    "ROOT", "SCALE FILTER", "AMOUNT", "DENSITY", "TIE", "", "DIAG EXPORT"
  };
  static_assert(std::size(names) == static_cast<std::size_t>(Z::Count));
  if (z == Z::Random) return randomScopes_ == 7 ? "RANDOM V6" : randomScopes_ == 5 ? "RANDOM V5" : "RANDOM";
  if (z == Z::Alter) return alterScopes_ == 7 ? "ALTER V3" : alterScopes_ == 5 ? "ALTER V2" : "ALTER";
  if (z == Z::Execute)
    return juce::String(alter_ ? "ALTER " : "RANDOM ") +
           (validTensorMemory(target_) ? juce::String(choiceLabel(ParamId::TensorPattern, target_)) : "-");
  return juce::String::fromUTF8(names[index(z)]);
}

int TensorCompose::number(Zone z) const {
  if (z == Z::Amount) return options_.alterAmount;
  if (z == Z::Curve) return options_.curveCharacter;
  if (z == Z::Random || z == Z::Alter) return alter_ == (z == Z::Alter);
  if (z == Z::Musical || z == Z::Free) return options_.alterMode == index(z) - index(Z::Musical);
  if (z >= Z::All && z <= Z::CvD) return scope() == index(z) - index(Z::All);
  tensor::RandomV3Config c;
  if (!decode(options_, c)) return -1;
  if (z == Z::Root) return c.notes.root;
  if (z == Z::Scale) return static_cast<int>(c.notes.scale);
  if (z == Z::Density) return static_cast<int>(c.notes.densityPercent);
  if (z == Z::Tie) return static_cast<int>(c.tiePercent);
  if (step(z)) return high(z) ? c.notes.highestNote : c.notes.lowestNote;
  return -1;
}

juce::String TensorCompose::valueText(Zone z) const {
  if (z == Z::Range) return valueText(Z::LowMinus) + " / " + valueText(Z::HighPlus);
  if (z == Z::Execute || z == Z::Diagnostic) return label(z);
  const int i = number(z);
  if (i < 0) return {};
  if (list(z)) return item(z, i);
  if (micro(z)) return effective(z) || z == active_ ? juce::String(i) + " %" : juce::String("OFF");
  if (step(z)) return juce::String(i);
  return i ? "ON" : "OFF";
}

void TensorCompose::sync(const Edit& edit) {
  if (!validTensorMemory(edit.target())) return;
  if (revision_ == edit.revision() && validTensorMemory(target_)) {
    if (pending() || target_ == edit.target()) return;
    target_ = edit.target();
    auto& run = control(Z::Execute);
    run.setTitle(label(Z::Execute));
    run.repaint();
    return;
  }
  cancelGesture();
  const auto& t = edit.projection().tensor;
  target_ = edit.target();
  revision_ = edit.revision();
  options_ = tensorCompositionOptions(t);
  const auto& r = t.randomGenerationVersion;
  const auto& a = t.alterGenerationVersion;
  randomScopes_ = tensor::randomEngineScopes(tensor::randomEngine(r.data(), r.size()));
  alterScopes_ = tensor::alterEngineScopes(tensor::alterEngine(a.data(), a.size()));
  layout();
  repaint();
}

bool TensorCompose::begin(Zone z) {
  if (pending() || !control(z).isVisible() || !control(z).isEnabled()) return false;
  auto capture = processor_.beginTensorEdit();
  if (!validTensorMemory(capture.target())) return false;
  if (target_ != capture.target() || revision_ != capture.revision()) {
    // Une touche déjà affichée ne doit jamais agir sur une autre mémoire.
    sync(capture);
    if (onCommit) onCommit();
    return false;
  }
  edit_ = std::make_unique<Edit>(std::move(capture));
  active_ = z;
  ++ticket_;
  control(z).repaint();
  return true;
}

void TensorCompose::cancelGesture() {
  if (!pending()) return;
  options_ = tensorCompositionOptions(edit_->projection().tensor);
  edit_.reset();
  ++ticket_;
  active_ = Z::Count;
  sourceIndex_ = -1;
  entry_.setVisible(false);
  repaint();
}

// Toute la prévisualisation reste locale, y compris les deux bornes réunies.
// Les choix de portée restent séparés, même si les deux actions ont le même moteur de courbes.
bool TensorCompose::preview(Zone z, int value) {
  if (!pending() || (active_ != z && !(active_ == Z::Range && step(z)))) return false;
  if (micro(z) && (value < 0 || value > 100)) return false;
  if (list(z) && (value < 0 || value >= items(z))) return false;
  if (z >= Z::All && z <= Z::CvD) {
    if (!effective(z)) return false;
    (alter_ ? options_.alterScope : options_.randomScope) = index(z) - index(Z::All);
  } else if (z == Z::Free || z == Z::Musical) {
    options_.alterMode = z == Z::Free ? 1 : 0;
  } else if (z == Z::Curve) {
    options_.curveCharacter = value;
  } else if (z == Z::Amount) {
    options_.alterAmount = value;
  } else {
    tensor::RandomV3Config c;
    if (!decode(options_, c)) return false;
    if (step(z)) {
      if (high(z)) c.notes.highestNote = juce::jlimit(c.notes.lowestNote, 127, value);
      else c.notes.lowestNote = juce::jlimit(0, c.notes.highestNote, value);
    } else if (z == Z::Root) c.notes.root = value;
    else if (z == Z::Scale) c.notes.scale = static_cast<tensor::ScaleId>(value);
    else if (z == Z::Density) c.notes.densityPercent = static_cast<unsigned>(value);
    else if (z == Z::Tie) c.tiePercent = static_cast<unsigned>(value);
    else return false;
    if (!tensor::validRandomV3Config(c)) return false;
    char raw[tensor::randomConfigSize + 1];
    tensor::encodeRandomV3Config(c, raw);
    options_.randomV3Config = raw;
  }
  if (step(z)) repaint(0, 130, control(Z::Range).getRight(), 54);
  else control(z).repaint();
  return true;
}

bool TensorCompose::finish() {
  if (!pending()) return false;
  const auto z = active_;
  auto capture = std::move(edit_);
  ++ticket_;
  active_ = Z::Count;
  sourceIndex_ = -1;
  entry_.setVisible(false);
  control(z).repaint();

  // Le processeur vérifie encore la révision sous verrou lors de l'écriture.
  // Une notification peut détruire la vue ou lui apporter la nouvelle projection.
  juce::Component::SafePointer<TensorCompose> self(this);
  bool changed = false;
  if (z == Z::Random || z == Z::Alter) {
    alter_ = z == Z::Alter;
    layout();
    repaint();
  } else if (z == Z::Diagnostic) {
    auto callback = onDiagnostic;
    if (callback) callback();
    return true;
  } else if (z == Z::Execute) {
    const auto verdict = processor_.composeTensor(*capture, alter_ ? TensorAction::Alter : TensorAction::Random);
    if (self) self->result_ = verdict;
    changed = verdict.changed();
  } else if (!unchanged(options_, capture->projection().tensor)) {
    const auto submitted = options_;
    options_ = tensorCompositionOptions(capture->projection().tensor);
    changed = processor_.setTensorComposition(*capture, submitted);
    if (self) self->repaint();
  }
  if (self) {
    self->sync(self->processor_.beginTensorEdit());
    auto callback = self->onCommit;
    if (callback) callback();
  }
  return changed;
}

bool TensorCompose::choose(Zone z, int value) {
  if (!begin(z)) return false;
  if (preview(z, value)) return finish();
  cancelGesture();
  return false;
}

void TensorCompose::openMenu(Zone z) {
  if (!begin(z)) return;
  juce::PopupMenu menu;
  for (int i = 0; i < items(z); ++i) menu.addItem(i + 1, item(z, i), true, i == number(z));
  auto& button = control(z);
  const auto ticket = ticket_;
  juce::Component::SafePointer<TensorCompose> self(this);
  menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&button).withDeletionCheck(button),
                     [self, ticket, z](int answer) {
    if (!self || ticket != self->ticket_) return;
    if (answer > 0 && self->preview(z, answer - 1)) self->finish();
    else self->cancelGesture();
  });
}

void TensorCompose::startEntry(Zone z) {
  if (!begin(z)) return;
  entry_.setBounds(control(z).getBounds().removeFromBottom(21));
  entry_.setTitle(label(z));
  entry_.setText(juce::String(number(z)), false);
  entry_.setVisible(true);
  if (entry_.isShowing()) entry_.grabKeyboardFocus();
  entry_.selectAll();
}

void TensorCompose::finishEntry(bool confirm) {
  if (!entry_.isVisible() || !pending()) return;
  const auto z = active_;
  const bool focus = entry_.hasKeyboardFocus(false);
  auto text = entry_.getText().trim();
  if (text.endsWithChar('%')) text = text.dropLastCharacters(1).trimEnd();
  juce::Component::SafePointer<TensorCompose> self(this);
  if (confirm && text.isNotEmpty() && text.length() <= 3 && text.containsOnly("0123456789") &&
      preview(z, text.getIntValue())) finish();
  else cancelGesture();
  if (self && focus && self->isShowing()) self->control(z).grabKeyboardFocus();
}

void TensorCompose::checkCapture() {
  if (sourceIndex_ < 0) return;
  auto* source = juce::Desktop::getInstance().getMouseSource(sourceIndex_);
  if (!source || !source->isDragging()) cancelGesture();
}

class TensorCompose::Cell final : public juce::Component {
 public:
  Cell(TensorCompose& owner, Zone zone) : owner_(owner), z_(zone) {
    setWantsKeyboardFocus(true);
    setMouseCursor(micro(z_) ? juce::MouseCursor::UpDownResizeCursor :
        z_ == Z::Range ? juce::MouseCursor::LeftRightResizeCursor : juce::MouseCursor::PointingHandCursor);
  }

  void paint(juce::Graphics& g) override {
    const auto& p = day::painter();
    const auto box = getLocalBounds().toFloat();
    const bool dim = !owner_.effective(z_) && !pressed();
    const bool focus = focusShown(*this);
    const auto state = day::state(!isEnabled(), pressed(), isMouseOver(), focus);
    if (micro(z_)) {
      p.dial(g, {32.f, 20.f}, 15.5f, 11.f, owner_.number(z_) * .01f, 0.f, day::tensorArc,
             dim ? day::State::inactive : state, day::DialStyle::tensor);
      p.text(g, {0, 40, 64, 16}, getTitle(), 9.6f, day::graphite, day::Face::label, juce::Justification::centred, 0);
      p.value(g, {7, 56.5f, 50, 14.5f}, owner_.valueText(z_), dim);
    } else if (z_ == Z::Range) {
      const auto a = xFor(Z::LowMinus), b = xFor(Z::HighPlus);
      const float y = box.getCentreY();
      g.setColour(day::smoke.withAlpha(dim ? .3f : .65f));
      g.fillRoundedRectangle(6, y - 2, box.getWidth() - 12, 4, 2);
      g.setColour(day::graphite);
      g.fillRect(a, y - 1.5f, b - a, 3.f);
      for (const float x : {a, b}) {
        g.setColour(day::ceramic.brighter(.6f));
        g.fillEllipse(x - 5, y - 5, 10, 10);
        g.setColour(day::graphite);
        g.drawEllipse(x - 5, y - 5, 10, 10, 1.5f);
      }
    } else if (list(z_)) {
      auto field = box.reduced(3);
      if (z_ != Z::Curve) p.text(g, field.removeFromTop(20), getTitle(), 9.6f, day::graphite);
      p.field(g, field, {}, {}, {}, state);
      g.setColour(day::graphite);
      g.setFont(p.font(z_ == Z::Scale ? 10.f : 11.f, day::Face::bold));
      g.drawFittedText(owner_.valueText(z_), field.withTrimmedLeft(4).withTrimmedRight(16).toNearestInt(),
                       juce::Justification::centred, z_ == Z::Scale ? 3 : 1, .95f);
    } else if (step(z_)) {
      p.key(g, box.reduced(2), {}, state);
      p.text(g, box, getTitle().getLastCharacters(1), 14, day::graphite, day::Face::bold);
    } else if (z_ == Z::Execute || z_ == Z::Diagnostic) {
      p.key(g, box.reduced(2), getTitle(), state);
    } else if (pressed() || isMouseOver()) {
      g.setColour(day::graphite.withAlpha(pressed() ? .16f : .06f));
      g.fillRoundedRectangle(box.reduced(2), 3);
    }
    if (dim && !micro(z_)) {
      g.setColour(day::ceramic.withAlpha(.4f));
      g.fillRoundedRectangle(box, 3);
    }
    if (focus) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(box.reduced(1), 4, 1.4f);
    }
  }

  void mouseEnter(const juce::MouseEvent&) override { repaint(); }
  void mouseExit(const juce::MouseEvent&) override { repaint(); }
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override {
    if (pressed() && !list(z_) && !owner_.entry_.isVisible()) owner_.cancelGesture();
    repaint();
  }

  void mouseDown(const juce::MouseEvent& e) override {
    if (!isEnabled() || !e.mods.isLeftButtonDown()) return;
    juce::Component::SafePointer<Cell> self(this);
    if (isShowing()) grabKeyboardFocus();
    if (!self) return;
    if (micro(z_)) {
      if (e.mods.isCommandDown() || e.mods.isCtrlDown()) return reset();
      if (e.position.y >= 40) return;
      startY_ = e.position.y;
      fine_ = e.mods.isShiftDown();
      startValue_ = owner_.number(z_);
    }
    if (list(z_)) return owner_.openMenu(z_);
    if (!owner_.begin(z_)) return;
    if (e.source.isDragging()) owner_.sourceIndex_ = e.source.getIndex();
    if (z_ == Z::Range) {
      const float lo = xFor(Z::LowMinus), hi = xFor(Z::HighPlus);
      // En cas de jonction, repartir à gauche ou à droite reste possible.
      joint_ = lo == hi && std::abs(e.position.x - lo) < 1.f;
      upper_ = e.position.x > (lo + hi) * .5f;
      if (!joint_) moveTo(e.position.x);
    } else if (step(z_)) {
      const int delta = (z_ == Z::LowMinus || z_ == Z::HighMinus) ? -1 : 1;
      owner_.preview(z_, owner_.number(z_) + delta * (e.mods.isShiftDown() ? 12 : 1));
    } else if (z_ >= Z::All && z_ <= Z::Free) {
      owner_.preview(z_, 0);
    }
  }

  void mouseDrag(const juce::MouseEvent& e) override {
    if (!pressed() || owner_.entry_.isVisible()) return;
    if (z_ == Z::Range) return moveTo(e.position.x);
    if (!micro(z_)) return;
    const auto dy = startY_ - e.position.y;
    const auto value = juce::jlimit(0., 100., startValue_ + dy * 100. / tok::dragPixelsFull *
                                             (fine_ ? tok::fineFactor : 1.));
    if (fine_ != e.mods.isShiftDown()) {
      fine_ = e.mods.isShiftDown();
      startY_ = e.position.y;
      startValue_ = value;
    }
    owner_.preview(z_, static_cast<int>(std::round(value)));
  }

  void mouseUp(const juce::MouseEvent& e) override {
    if (!pressed() || list(z_) || owner_.entry_.isVisible()) return;
    if (!micro(z_) && z_ != Z::Range && !getLocalBounds().contains(e.getPosition()))
      return owner_.cancelGesture();
    owner_.finish();
  }

  void mouseDoubleClick(const juce::MouseEvent& e) override {
    if (!micro(z_) || owner_.pending()) return;
    if (e.position.y >= 56) owner_.startEntry(z_);
    else if (e.position.y < 40) reset();
  }

  bool keyPressed(const juce::KeyPress& k) override {
    const int key = k.getKeyCode();
    if (key == juce::KeyPress::escapeKey && pressed()) return owner_.cancelGesture(), true;
    if (!isEnabled() || owner_.pending()) return false;
    const bool more = key == juce::KeyPress::upKey || key == juce::KeyPress::rightKey;
    const bool less = key == juce::KeyPress::downKey || key == juce::KeyPress::leftKey;
    const bool enter = key == juce::KeyPress::returnKey || key == juce::KeyPress::spaceKey;
    if (micro(z_)) {
      if (key == juce::KeyPress::deleteKey || key == juce::KeyPress::backspaceKey) return reset(), true;
      if (enter) return owner_.startEntry(z_), true;
      if (!more && !less) return false;
      owner_.choose(z_, juce::jlimit(0, 100, owner_.number(z_) + (more ? 1 : -1)));
    } else if (z_ == Z::Range) {
      if (enter) return upper_ = !upper_, true;
      if (!more && !less) return false;
      const auto side = upper_ ? Z::HighPlus : Z::LowMinus;
      owner_.choose(side, owner_.number(side) + (more ? 1 : -1) * (k.getModifiers().isShiftDown() ? 12 : 1));
    } else if (!enter) return false;
    else if (list(z_)) owner_.openMenu(z_);
    else if (step(z_)) {
      const int delta = (z_ == Z::LowMinus || z_ == Z::HighMinus) ? -1 : 1;
      owner_.choose(z_, owner_.number(z_) + delta * (k.getModifiers().isShiftDown() ? 12 : 1));
    } else if (z_ >= Z::All && z_ <= Z::Free) owner_.choose(z_, 0);
    else if (owner_.begin(z_)) owner_.finish();
    return true;
  }

  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    using Role = juce::AccessibilityRole;
    using Action = juce::AccessibilityActionType;
    struct Value final : juce::AccessibilityTextValueInterface {
      explicit Value(Cell& c) : cell(c) {}
      bool isReadOnly() const override { return true; }
      juce::String getCurrentValueAsString() const override { return cell.owner_.valueText(cell.z_); }
      void setValueAsString(const juce::String&) override {}
      Cell& cell;
    };
    auto press = [this] { keyPressed(juce::KeyPress(juce::KeyPress::returnKey)); };
    juce::AccessibilityActions actions;
    actions.addAction(Action::press, press);
    if (list(z_)) actions.addAction(Action::showMenu, press);
    if (z_ <= Z::Free) actions.addAction(Action::toggle, press);
    const auto role = list(z_) ? Role::comboBox : z_ <= Z::Free ? Role::toggleButton :
                      micro(z_) || z_ == Z::Range ? Role::slider : Role::button;
    return std::make_unique<juce::AccessibilityHandler>(*this, role, std::move(actions),
        juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
  }

 private:
  bool pressed() const { return owner_.active_ == z_; }
  void reset() { owner_.choose(z_, initial(z_)); }
  float xFor(Zone side) const { return 7.f + (getWidth() - 14) * owner_.number(side) / 127.f; }
  void moveTo(float x) {
    if (joint_) {
      const auto centre = xFor(Z::LowMinus);
      if (std::abs(x - centre) < 1.f) return;
      upper_ = x > centre;
      joint_ = false;
    }
    owner_.preview(upper_ ? Z::HighPlus : Z::LowMinus, juce::roundToInt((x - 7) * 127 / (getWidth() - 14)));
  }
  TensorCompose& owner_;
  Zone z_;
  float startY_ = 0;
  double startValue_ = 0;
  bool fine_ = false, upper_ = false, joint_ = false;
};

TensorCompose::TensorCompose(UiContext& ctx) : processor_(ctx.proc) {
  setTitle("COMPOSE");
  for (int i = 0; i < index(Z::Count); ++i) {
    auto& cell = cells_[static_cast<std::size_t>(i)];
    cell = std::make_unique<Cell>(*this, static_cast<Zone>(i));
    addAndMakeVisible(*cell);
  }
  addChildComponent(entry_);
  entry_.setFont(day::painter().font(10.5f));
  entry_.setJustification(juce::Justification::centred);
  entry_.onReturnKey = [this] { finishEntry(true); };
  entry_.onEscapeKey = entry_.onFocusLost = [this] { finishEntry(false); };
  sync(processor_.beginTensorEdit());
}

TensorCompose::~TensorCompose() {
  entry_.onFocusLost = nullptr;
  cancelGesture();
}

void TensorCompose::resized() {
  cancelGesture();
  layout();
}

void TensorCompose::layout() {
  const int x = (getWidth() - 392) / 2;
  for (int i = 0; i < index(Z::Count); ++i) {
    const auto z = static_cast<Zone>(i);
    auto& cell = control(z);
    cell.setTitle(label(z));
    if (z >= Z::All && z <= Z::CvD) cell.setVisible(effective(z));
    if (z == Z::Musical || z == Z::Free || z == Z::Amount) cell.setVisible(alter_);
  }
  auto split = [&](Zone first, int count, int left, int y, int width, int height) {
    for (int i = 0; i < count; ++i) {
      const auto a = i * width / count, b = (i + 1) * width / count;
      control(offset(first, i)).setBounds(x + left + a, y, b - a, height);
    }
  };
  split(Z::Random, 2, 138, 7, 236, 28);
  split(Z::All, scopeCount(), 68, 42, 312, 28);
  split(Z::Musical, 2, 15, 76, 174, 30);
  control(Z::Curve).setBounds(x + 246, 74, 134, 34);
  control(Z::Range).setBounds(x + 15, 133, 172, 20);
  control(Z::LowMinus).setBounds(x + 15, 154, 25, 26);
  control(Z::LowPlus).setBounds(x + 75, 154, 25, 26);
  control(Z::HighMinus).setBounds(x + 102, 154, 25, 26);
  control(Z::HighPlus).setBounds(x + 162, 154, 25, 26);
  control(Z::Root).setBounds(x + 196, 114, 68, 68);
  control(Z::Scale).setBounds(x + 264, 114, 116, 68);
  for (int i = 0; i < 3; ++i) control(offset(Z::Amount, i)).setBounds(x + 14 + i * 81, 195, 64, 74);
  control(Z::Execute).setBounds(x + 263, 199, 114, 40);
  control(Z::Diagnostic).setBounds(x + 263, 242, 114, 32);
}

void TensorCompose::paint(juce::Graphics& g) {
  const auto& p = day::painter();
  p.panel(g, getLocalBounds().toFloat(), getTitle(), day::titanium);
  const float x = static_cast<float>((getWidth() - 392) / 2);
  auto tabs = [&](Zone first, int count, int selected) {
    if (!count) return;
    juce::StringArray labels;
    for (int i = 0; i < count; ++i) labels.add(label(offset(first, i)));
    p.tabs(g, control(first).getBounds().getUnion(control(offset(first, count - 1)).getBounds()).toFloat(),
           labels, selected);
  };
  tabs(Z::Random, 2, alter_ ? 1 : 0);
  tabs(Z::All, scopeCount(), scope());
  if (alter_) tabs(Z::Musical, 2, options_.alterMode);
  const auto dim = day::graphite.withAlpha(.62f);
  p.text(g, {x + 12, 42, 53, 28}, "SCOPE", 9.6f, day::graphite);
  p.text(g, {x + 195, 76, 51, 30}, "CURVE", 9.6f, effective(Z::Curve) ? day::graphite : dim);
  p.text(g, {x + 15, 115, 172, 18}, label(Z::Range), 9.6f, effective(Z::Range) ? day::graphite : dim);
  p.value(g, {x + 41, 158, 33, 18}, valueText(Z::LowMinus), !effective(Z::Range));
  p.value(g, {x + 128, 158, 33, 18}, valueText(Z::HighPlus), !effective(Z::Range));
  g.setColour(day::smoke.withAlpha(.42f));
  for (const int y : {111, 187}) g.drawHorizontalLine(y, x + 12, x + 380);
  g.drawVerticalLine(static_cast<int>(x) + 192, 117, 180);
  g.drawVerticalLine(static_cast<int>(x) + 252, 197, 271);
}

}  // namespace sbd::ui

#include "ui/TensorGrid.h"
#include "ui/FocusVisible.h"
#include "ui/day/DayStyle.h"

namespace sbd::ui {
TensorGrid::TensorGrid(UiContext& ctx) : ctx_(ctx) {
  setWantsKeyboardFocus(true);
  setTitle("SEQUENCER");
}
TensorGrid::~TensorGrid() { cancelGesture(); }

TensorGrid::Box TensorGrid::cell(Zone zone, int col) const {
  if (col < 0 || col >= 32) return {};
  return box(zone).withX(edges_[col]).withWidth(edges_[col + 1] - edges_[col]);
}

TensorGrid::Zone TensorGrid::zoneAt(juce::Point<int> p) const {
  for (int i = 0; i < static_cast<int>(Zone::Policy); ++i)
    if (boxes_[i].contains(p)) return static_cast<Zone>(i);
  return Zone::None;
}

void TensorGrid::resized() {
  cancelGesture();
  fixed_ = {};
  const int w = getWidth();
  const bool small = w < 970;
  const int shift = small ? 32 : 0;
  auto set = [this](Zone z, int x, int y, int width, int height) {
    boxes_[static_cast<int>(z)] = {x, y, width, height};
  };
  auto series = [&](Zone z, int n, int x, int y, int width, int height) {
    for (int i = 0; i < n; ++i)
      set(static_cast<Zone>(static_cast<int>(z) + i), x + i * width, y, width, height);
  };
  const int tab = std::min(61, (w - 302) / 5);
  series(Zone::Keys, 5, 165, 7, tab, 29);
  series(Zone::OctMinus, 2, 177 + tab * 5, 7, 62, 29);
  series(Zone::Page1, 2, small ? 165 : 640, 7 + shift, 79, 29);
  set(Zone::Follow, small ? 332 : 807, 7 + shift, 110, 29);
  const int right = w >= 640 ? w - 26 : w - 16;
  const int left = std::min(102, right - 512);
  for (int i = 0; i <= 32; ++i) edges_[i] = left + ((right - left) * i + 16) / 32;
  set(Zone::Numbers, left, 53 + shift, right - left, 19);
  set(Zone::Draw, left, 72 + shift, right - left, 192);
  const int margin = w < 640 ? 13 : 20;
  set(Zone::FieldMenu, margin, 276 + shift, left - margin - 3, 48);
  set(Zone::Gate, left, 276 + shift, right - left, 48);
  set(Zone::Rest, left, 332 + shift, right - left, 19);
  set(Zone::Tie, left, 352 + shift, right - left, 19);
  auto pair = [&](Zone z, int x, int y) {
    set(z, x, y, 26, 28);
    set(static_cast<Zone>(static_cast<int>(z) + 1), x + 76, y, 26, 28);
  };
  const int y = 391 + shift;
  const int squeeze = small ? 0 : std::max(0, 1024 - w);
  pair(Zone::NoteMinus, 152 - squeeze / 9, y);
  pair(Zone::LevelMinus, 312 - squeeze / 4, y);
  pair(Zone::LengthMinus, 482 - 4 * squeeze / 10, y);
  pair(Zone::ProbMinus, small ? 152 : 687 - 3 * squeeze / 5, y + shift);
  set(Zone::Policy, small ? 389 : w - 123, y + shift, 106, 28);

  const int cy = sequencerHeight() + 14;
  const int x = w - (small ? 340 : 662);
  series(Zone::OutputA, small ? 2 : 4, x, cy, 162, 30);
  if (small) series(Zone::OutputC, 2, x, cy + 34, 162, 30);
  for (int i = 0; i < 4; ++i) {
    const int top = 493 + 2 * shift + (small ? 34 : 0);
    set(static_cast<Zone>(static_cast<int>(Zone::MiniA) + i), left, top + i * 174 / 4,
        right - left, (i + 1) * 174 / 4 - i * 174 / 4);
  }
}

int TensorGrid::valueAtSelection(int track) const {
  return tensor::curvePercent(preview_.curves[track].value(selected_), bipolar(track));
}

TensorGrid::Point TensorGrid::point(int track, int step, bool previous) const {
  if (track < 0 || track >= 4 || step < first_ || step >= first_ + 32) return {};
  return points_[track][previous ? 1 : 0][step];
}

void TensorGrid::updateHead() {
  if (!pending() && follow_ && playingStep_ >= 0 && playingStep_ / 32 != first_ / 32) {
    first_ = playingStep_ / 32 * 32;
    selected_ = first_ + selected_ % 32;
    repaint();
  }
  const int next = playingStep_ >= first_ && playingStep_ < first_ + 32 ? playingStep_ : -1;
  if (head_ == next) return;
  for (const int step : {head_, next}) {
    if (step < first_ || step >= first_ + 32) continue;
    const int col = step - first_;
    repaint(cell(Zone::Numbers, col).getUnion(cell(Zone::Tie, col)).expanded(4));
    repaint(cell(Zone::MiniA, col).getUnion(cell(Zone::MiniD, col)).expanded(4));
  }
  head_ = next;
}

void TensorGrid::sync(const Edit& doc, const tensor::Pattern& stored, const TensorFrame& f, bool live) {
  if (sourceIndex_ >= 0) {
    auto* mouse = juce::Desktop::getInstance().getMouseSource(sourceIndex_);
    if (!mouse || !mouse->isDragging()) cancelGesture();
  }
  if (target_ != doc.target() || revision_ != doc.revision()) {
    if (pending()) cancelGesture();
    target_ = doc.target();
    revision_ = doc.revision();
    original_ = preview_ = stored;
    polarities_ = 0;
    for (int i = 0; i < 4; ++i) {
      auto id = static_cast<ParamId>(idx(ParamId::TensorCurveAPolarity) + 6 * i);
      if (doc.projection().params.flag(id)) polarities_ |= 1u << i;
    }
    repaint();
  }
  const bool match = live && f.valid && f.authorized && f.generation == revision_ &&
                     f.running && f.sounding && f.play == target_;
  playingStep_ = match && f.step >= 0 && f.step < tensor::stepCount ? f.step : -1;
  updateHead();
  for (int i = 0; i < 4; ++i) {
    const auto& track = f.tracks[i];
    const bool current = match && track.valid && track.memory == target_ && track.step >= 0 &&
                         track.step < tensor::stepCount && track.event != 0;
    Observation next;
    if (current) {
      next.bipolar = (f.bipolar & (1u << i)) != 0;
      next.step = track.step;
      next.original = tensor::curvePercent(track.original, next.bipolar);
      next.generated = tensor::curvePercent(track.generated, next.bipolar);
    }
    auto& old = observed_[i];
    if (i == curve_ && (old.step != next.step || old.original != next.original ||
                       old.generated != next.generated || old.bipolar != next.bipolar)) {
      const auto lane = box(Zone::Draw);
      repaint(0, lane.getY(), lane.getX(), lane.getHeight());
    }
    old = next;
    for (int step = first_; step < first_ + 32; ++step) {
      bool dirty = false;
      for (int previous = 0; previous < 2; ++previous) {
        const auto turn = track.turn - static_cast<unsigned>(previous);
        const auto& visit = track.points[turn & 1][step];
        const bool valid = current && turn && visit.epoch && visit.epoch == f.epoch && visit.turn == turn;
        auto& dst = points_[i][previous][step];
        dirty |= dst.valid != valid || (valid && (dst.generated != visit.generated || dst.bipolar != visit.bipolar));
        dst = valid ? Point{true, visit.generated, visit.bipolar} : Point{};
      }
      if (dirty && i == curve_) repaint(cell(Zone::Draw, step - first_).expanded(5));
    }
  }
}
}  // namespace sbd::ui

namespace sbd::ui {
namespace {
bool isGridStroke(TensorGrid::Zone zone) {
  using Z = TensorGrid::Zone;
  return zone == Z::Draw || zone == Z::Gate || zone == Z::Rest || zone == Z::Tie;
}

constexpr const char* gateNames[] = {"LEVEL", "LENGTH", "PROBABILITY"};
}  // namespace

// L'abscisse vaut exactement i à la frontière arrondie i, même à largeur
// compacte. En dehors de l'écran, prolonger la première ou dernière colonne
// pour que PatternStroke puisse arrêter le segment au premier bord franchi.
juce::Point<float> TensorGrid::coordinates(Zone zone, juce::Point<float> p) const {
  const auto area = box(zone).toFloat();
  int col = 0;
  while (col < 31 && p.x >= static_cast<float>(edges_[col + 1])) ++col;
  const float x = static_cast<float>(col) + (p.x - static_cast<float>(edges_[col])) /
                                             static_cast<float>(edges_[col + 1] - edges_[col]);
  const float rows = zone == Zone::Draw && curve_ < 0 ? 12.f : 1.f;
  return {x, rows * (p.y - area.getY()) / area.getHeight()};
}

void TensorGrid::begin(Zone zone, juce::Point<float> p) {
  if (pending() || !isEnabled() || zone >= Zone::Policy || box(zone).isEmpty()) return;
  auto edit = ctx_.proc.beginTensorEdit();
  if (!validTensorMemory(edit.target()) || target_ != edit.target() || revision_ != edit.revision()) {
    // PLAY ou le document a déjà changé avant l'appui. Relire la vue
    // au lieu d'écrire sur une mémoire différente de celle affichée.
    auto refresh = onCommit;
    if (refresh) refresh();
    return;
  }
  if (isGridStroke(zone) || zone == Zone::Numbers) {
    const auto pt = coordinates(zone, p);
    const bool keys = zone == Zone::Draw && curve_ < 0;
    if (!tensor::PatternStroke::contains(pt.x, pt.y, keys ? 12.f : 1.f)) return;
    if (keys && octave_ * 12 + 11 - static_cast<int>(pt.y) > 127) return;
    if (keys) {
      stroke_.beginPitch(target_, first_, octave_ * 12, pt.x, pt.y);
    } else if (zone == Zone::Draw) {
      const auto snap = bipolar(curve_) ? tensor::curveBipolarZeroSnap : tensor::curveZeroSnap;
      stroke_.beginCurve(target_, first_, curve_, inset, span, pt.x, pt.y, snap);
    } else if (zone == Zone::Gate) {
      stroke_.beginGate(target_, first_, field_, pt.x, pt.y);
    } else if (zone != Zone::Numbers) {
      const auto rhythm = zone == Zone::Rest ? tensor::RhythmField::Rest : tensor::RhythmField::Tie;
      stroke_.beginRhythm(target_, first_, rhythm, original_, pt.x, pt.y);
    }
  }
  startSelection_ = selected_;
  capture_ = std::make_unique<Edit>(std::move(edit));
  ++ticket_;
  pressed_ = focus_ = zone;
  refused_ = changed_ = false;
  if (zone == Zone::Numbers)
    selected_ = first_ + static_cast<int>(coordinates(zone, p).x);
  if (isGridStroke(zone)) {
    selected_ = stroke_.focus;
    preview_ = original_;
    changed_ = stroke_.apply(preview_, &refused_);
  }
  repaint();
  if (zone == Zone::FieldMenu) openFieldMenu();
}

void TensorGrid::drag(juce::Point<float> p) {
  if (!pending() || !isGridStroke(pressed_)) return;
  const auto pt = coordinates(pressed_, p);
  stroke_.add(pt.x, pt.y);
  selected_ = stroke_.focus;
  preview_ = original_;
  refused_ = false;
  changed_ = stroke_.apply(preview_, &refused_);
  repaint();
}

void TensorGrid::act(Zone z) {
  if (z <= Zone::CvD) {
    curve_ = static_cast<int>(z) - 1;
  } else if (z == Zone::OctMinus || z == Zone::OctPlus) {
    octave_ = std::clamp(octave_ + (z == Zone::OctPlus ? 1 : -1), 0, 10);
  } else if (z == Zone::Page1 || z == Zone::Page2) {
    follow_ = false;
    first_ = z == Zone::Page1 ? 0 : 32;
    selected_ = first_ + selected_ % 32;
  } else if (z == Zone::Follow) {
    follow_ = !follow_;
  } else if (z == Zone::NoteMinus || z == Zone::NotePlus) {
    auto& value = preview_.steps[selected_];
    const int pitch = value & 127;
    const int next = std::clamp(pitch + (z == Zone::NotePlus ? 1 : -1), 0, 127);
    changed_ = next != pitch;
    value = static_cast<std::uint8_t>((value & 128) | next);
  } else if (z >= Zone::LevelMinus && z <= Zone::ProbPlus) {
    const int index = static_cast<int>(z) - static_cast<int>(Zone::LevelMinus);
    const auto f = static_cast<Field>(index / 2);
    auto& value = tensor::gateValue(preview_.articulation[selected_], f);
    const int next = std::clamp(value + (index % 2 ? 1 : -1), tensor::gateMinimum(f), tensor::gateMaximum(f));
    changed_ = next != value;
    value = static_cast<std::uint8_t>(next);
  }
}

void TensorGrid::finish() {
  if (!pending()) return;
  if (!isEnabled()) return cancelGesture();
  act(pressed_);
  auto edit = std::move(capture_);
  auto refresh = onCommit;
  ++ticket_;
  sourceIndex_ = -1;
  pressed_ = Zone::None;
  updateHead();
  repaint();
  if (changed_) {
    changed_ = false;
    // Le rappel d'état peut reconstruire la vue pendant la publication.
    juce::Component::SafePointer<TensorGrid> self(this);
    const bool accepted = ctx_.proc.editTensor(*edit, preview_).changed();
    if (!self) return;
    if (!accepted) preview_ = original_;
  }
  if (refresh) refresh();
}

void TensorGrid::cancelGesture() {
  if (!pending()) return;
  ++ticket_;
  capture_.reset();
  sourceIndex_ = -1;
  pressed_ = Zone::None;
  preview_ = original_;
  selected_ = startSelection_;
  refused_ = changed_ = false;
  updateHead();
  repaint();
}

void TensorGrid::chooseField(Field choice) {
  if (!isEnabled() || (pending() && pressed_ != Zone::FieldMenu) ||
      choice < Field::Level || choice > Field::Probability) return;
  field_ = choice;
  if (pending()) finish();
  else repaint();
}

void TensorGrid::openFieldMenu() {
  juce::PopupMenu menu;
  for (int i = 0; i < 3; ++i) menu.addItem(i + 1, gateNames[i], true, field_ == static_cast<Field>(i));
  const auto token = ticket_;
  juce::Component::SafePointer<TensorGrid> self(this);
  const auto area = localAreaToGlobal(box(Zone::FieldMenu));
  menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withTargetScreenArea(area).withDeletionCheck(*this),
                     [self, token](int choice) {
                       if (!self || token != self->ticket_) return;
                       if (choice >= 1 && choice <= 3) self->chooseField(static_cast<Field>(choice - 1));
                       else self->cancelGesture();
                     });
}

void TensorGrid::mouseDown(const juce::MouseEvent& e) {
  if (!isEnabled() || pending() || !e.mods.isLeftButtonDown() || e.mods.isPopupMenu()) return;
  if (!getLocalBounds().toFloat().contains(e.position)) return;
  const auto zone = zoneAt(e.position.toInt());
  if (zone >= Zone::Policy) return;
  juce::Component::SafePointer<TensorGrid> self(this);
  if (isShowing()) grabKeyboardFocus();
  if (!self) return;
  begin(zone, e.position);
  if (self && pending() && zone != Zone::FieldMenu && e.source.isDragging()) sourceIndex_ = e.source.getIndex();
}

void TensorGrid::mouseDrag(const juce::MouseEvent& e) {
  if (sourceIndex_ >= 0 && e.source.getIndex() != sourceIndex_) return;
  if (!isEnabled()) return cancelGesture();
  drag(e.position);
}

void TensorGrid::mouseUp(const juce::MouseEvent& e) {
  if (!pending() || pressed_ == Zone::FieldMenu || (sourceIndex_ >= 0 && e.source.getIndex() != sourceIndex_)) return;
  if (isGridStroke(pressed_)) drag(e.position);
  else if (!box(pressed_).toFloat().contains(e.position)) return cancelGesture();
  finish();
}

void TensorGrid::focusZone(Zone zone) {
  focus_ = zone;
  repaint();
  // La grille a un seul arrêt dans la traversée JUCE. Les cibles internes
  // sont parcourues dans l'ordre visuel, sans défiler jusqu'aux miniatures.
  auto* viewport = findParentComponentOfClass<juce::Viewport>();
  if (!viewport) return;
  const auto* content = viewport->getViewedComponent();
  if (!content) return;
  const auto area = content->getLocalArea(this, box(zone)).expanded(2);
  const auto visible = viewport->getViewArea();
  int y = visible.getY();
  if (area.getY() < y) y = area.getY();
  else if (area.getBottom() > visible.getBottom()) y = area.getBottom() - visible.getHeight();
  if (y != visible.getY()) viewport->setViewPosition(visible.getX(), y);
}

void TensorGrid::focusGainedWithDirection(FocusChangeType cause, FocusChangeDirection direction) {
  if (cause == focusChangedByTabKey)
    focusZone(direction == FocusChangeDirection::backward ? Zone::ProbPlus : Zone::Keys);
}

void TensorGrid::focusLost(FocusChangeType) {
  if (pressed_ != Zone::FieldMenu) cancelGesture();  // menu modal, choix ou Échap au rappel
  repaint();
}

bool TensorGrid::keyPressed(const juce::KeyPress& k) {
  using Key = juce::KeyPress;
  const auto key = k.getKeyCode();
  if (key == Key::escapeKey && pending()) return cancelGesture(), true;
  const auto modifiers = k.getModifiers();
  if (!isEnabled() || pending() || modifiers.isCtrlDown() || modifiers.isCommandDown() || modifiers.isAltDown()) return false;
  if (key == Key::tabKey) {
    focusNoteKeyboard();
    const int move = modifiers.isShiftDown() ? -1 : 1;
    for (int i = static_cast<int>(focus_) + move; i >= 0 && i < static_cast<int>(Zone::Policy); i += move) {
      const auto z = static_cast<Zone>(i);
      if (!box(z).isEmpty()) return focusZone(z), true;
    }
    return false;  // continuer avec la commande JUCE voisine
  }
  const bool lane = focus_ == Zone::Numbers || isGridStroke(focus_);
  if (lane && (key == Key::leftKey || key == Key::rightKey)) {
    selected_ = std::clamp(selected_ + (key == Key::rightKey ? 1 : -1), first_, first_ + 31);
    repaint();
    return true;
  }
  if (key != Key::returnKey && key != Key::spaceKey) return false;
  if (focus_ == Zone::Draw || focus_ == Zone::Gate) return false;
  const auto r = lane ? cell(focus_, selected_ - first_) : box(focus_);
  juce::Component::SafePointer<TensorGrid> self(this);
  begin(focus_, r.toFloat().getCentre());
  if (self && pending() && pressed_ != Zone::FieldMenu) finish();
  return true;
}

std::unique_ptr<juce::AccessibilityHandler> TensorGrid::createAccessibilityHandler() {
  struct Value final : juce::AccessibilityTextValueInterface {
    explicit Value(TensorGrid& owner) : grid(owner) {}
    bool isReadOnly() const override { return true; }
    void setValueAsString(const juce::String&) override {}
    juce::String getCurrentValueAsString() const override {
      constexpr const char* names[] = {
          "KEYS", "CV A", "CV B", "CV C", "CV D", "OCT -", "OCT +", "01-32", "33-64", "FOLLOW",
          "STEP", "KEYS", "GATE", "GATE", "REST", "TIE", "NOTE -", "NOTE +", "LEVEL -", "LEVEL +",
          "LENGTH -", "LENGTH +", "PROBABILITY -", "PROBABILITY +"};
      const auto z = grid.focus_;
      const auto i = grid.selected_;
      const auto& pattern = grid.pattern();
      const juce::String name(z == Zone::Draw ? names[grid.curve() + 1] : names[static_cast<int>(z)]);
      juce::String value;
      if (z <= Zone::CvD) value = static_cast<int>(z) == grid.curve() + 1 ? "ON" : "OFF";
      else if (z <= Zone::OctPlus) value = juce::String(grid.octave());
      else if (z <= Zone::Page2) value = (z == Zone::Page1) == (grid.first() == 0) ? "ON" : "OFF";
      else if (z == Zone::Follow) value = grid.follow() ? "ON" : "OFF";
      else if (z == Zone::FieldMenu) value = gateNames[static_cast<int>(grid.field())];
      else {
        value = "STEP " + juce::String(i + 1).paddedLeft('0', 2);
        if (z == Zone::Rest) value += (pattern.steps[i] & 128) ? " OFF" : " ON";
        else if (z == Zone::Tie) value += pattern.articulation[i].tie ? " ON" : " OFF";
        else if (z == Zone::Draw && grid.curve() >= 0) value += " " + juce::String(grid.valueAtSelection(grid.curve())) + "%";
        else if (z == Zone::Draw || z == Zone::NoteMinus || z == Zone::NotePlus)
          value += " MIDI " + juce::String(pattern.steps[i] & 127);
        else if (z == Zone::Gate || z >= Zone::LevelMinus) {
          const auto field = z == Zone::Gate ? grid.field()
                                             : static_cast<Field>((static_cast<int>(z) - static_cast<int>(Zone::LevelMinus)) / 2);
          auto art = pattern.articulation[i];
          value += " " + juce::String(static_cast<int>(tensor::gateValue(art, field)));
          if (field != Field::Level) value += "%";
        }
      }
      return z == Zone::Numbers ? value : name + " " + value;
    }
    TensorGrid& grid;
  };
  juce::AccessibilityActions actions;
  actions.addAction(juce::AccessibilityActionType::press, [this] {
    keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
  });
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::group, std::move(actions),
      juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}
}  // namespace sbd::ui

namespace sbd::ui {
namespace {
namespace grid_ink {
using Area = juce::Rectangle<float>;
using G = juce::Graphics;
using Text = juce::String;
using Colour = juce::Colour;
using Z = TensorGrid::Zone;
const Colour light{0xfff2f9ff}, pale{0xffc7dce5}, steel{0xff7f96a5};

Text number(int step) { return Text(step + 1).paddedLeft('0', 2); }
Text note(int pitch) { return juce::MidiMessage::getMidiNoteName(pitch, true, true, 3); }
Text percent(int n, bool bipolar) { return (bipolar && n > 0 ? "+" : Text()) + Text(n) + "%"; }

void shade(G& g, Area b, Colour top, Colour bottom) {
  g.setGradientFill(juce::ColourGradient(top, b.getTopLeft(), bottom, b.getBottomLeft(), false));
  g.fillRoundedRectangle(b, 1.8f);
}

void glass(G& g, Area bounds) {
  day::painter().bezel(g, bounds);
  shade(g, bounds.reduced(5), Colour(0xff50616f), Colour(0xff3d4f5c));
  g.setColour(pale.withAlpha(.82f));
  const auto b = bounds.reduced(10);
  for (const auto x : {b.getX(), b.getRight()})
    for (const auto y : {b.getY(), b.getBottom()}) {
      g.drawLine(x, y, x + (x == b.getX() ? 9 : -9), y, 1);
      g.drawLine(x, y, x, y + (y == b.getY() ? 7 : -7), 1);
    }
}

void ruler(G& g, Area b, int divisions) {
  g.setColour(pale.withAlpha(.22f));
  for (int i = 0; i <= divisions; ++i) {
    const auto y = b.getY() + b.getHeight() * static_cast<float>(i) / static_cast<float>(divisions);
    g.drawLine(b.getX(), y, b.getRight(), y, .7f);
  }
}

void playLine(G& g, Area b) {
  const auto x = b.getCentreX(), y = b.getY(), end = b.getBottom();
  g.setColour(light.withAlpha(.1f));
  g.fillRect(b);
  g.setColour(light);
  g.drawLine(x, y, x, end, 1.4f);
  juce::Path ends;
  ends.addTriangle(x - 4, y, x + 4, y, x, y + 5);
  ends.addTriangle(x - 4, end, x + 4, end, x, end - 5);
  g.fillPath(ends);
}

void keyboard(G& g, Area b, int octave) {
  const auto h = b.getHeight() / 12;
  for (int i = 11; i >= 0; --i) {
    auto key = b.removeFromTop(h).reduced(0, .6f);
    const int pitch = 12 * octave + i;
    if (pitch > 127) continue;
    const bool black = juce::MidiMessage::isMidiNoteBlack(pitch);
    if (black) {
      key.setWidth(key.getWidth() * .78f);
      shade(g, key, Colour(0xff758796), Colour(0xff4d5f6d));
    } else {
      shade(g, key, juce::Colours::white, Colour(0xffc9d4db));
      g.setColour(steel.withAlpha(.44f));
      g.fillRect(key.withWidth(6));
    }
    day::painter().text(g, key.withTrimmedRight(5), note(pitch), 10.f,
                        black ? light : day::graphite, day::Face::bold, juce::Justification::centredRight);
  }
}

void observationText(G& g, Area b, TensorGrid::Observation o) {
  const auto& paint = day::painter();
  const auto none = Text::fromUTF8("—");
  const auto h = b.getHeight() / 3;
  for (int i = 0; i < 3; ++i) {
    auto block = b.removeFromTop(h);
    if (i == 0) paint.text(g, block.removeFromTop(15), "OBSERVED", 9.6f, pale);
    paint.text(g, block.removeFromTop(16), i == 0 ? "STEP" : i == 1 ? "ORIGINAL" : "GENERATED", 9.6f, pale);
    const auto data = o.step < 0 ? none : i == 0 ? number(o.step)
                                                 : percent(i == 1 ? o.original : o.generated, o.bipolar);
    paint.text(g, block.removeFromTop(22), data, 12.f, light, day::Face::bold);
  }
}

void rhythm(G& g, Area b, bool selected, const Text& symbol) {
  b.reduce(2, 2);
  if (selected) {
    shade(g, b, juce::Colours::white, pale);
  } else {
    g.setColour(day::graphite.withAlpha(.5f));
    g.fillRoundedRectangle(b, 2);
    g.setColour(pale.withAlpha(.35f));
    g.drawRoundedRectangle(b, 2, .7f);
  }
  day::painter().text(g, b, symbol, 10.f, selected ? day::graphite : pale, day::Face::bold);
}

void sequence(G& g, const TensorGrid& grid) {
  const auto& p = grid.pattern();
  const auto draw = grid.box(Z::Draw);
  const bool keys = grid.curve() < 0;
  const float h = static_cast<float>(draw.getHeight()) / 12;
  const auto noteY = [&](int step) {
    const int row = grid.octave() * 12 + 11 - (p.steps[step] & 127);
    return static_cast<float>(draw.getY()) + h * (static_cast<float>(row) + .5f);
  };
  for (int i = 0; i < 32; ++i) {
    const auto chip = grid.cell(Z::Numbers, i);
    if (!g.clipRegionIntersects(chip.getUnion(grid.cell(Z::Tie, i)).expanded(4))) continue;
    const int step = grid.first() + i;
    const auto selected = step == grid.selection(), playing = step == grid.head();
    const bool active = (p.steps[step] & 128) != 0, joined = tensor::tieAdjacent(p, step);
    auto articulation = p.articulation[step];
    auto tag = chip.toFloat().reduced(1.5f, 2);
    if (playing) {
      g.setColour(light);
      g.fillRoundedRectangle(tag, 2);
    }
    if (selected) {
      g.setColour(light);
      g.drawRoundedRectangle(playing ? tag.expanded(1.3f) : tag, 2, .9f);
    }
    const bool mark = i % 4 == 0 || selected || playing;
    if (mark || chip.getWidth() >= 21)
      day::painter().text(g, chip.toFloat(), number(step), 10.f, playing ? day::graphite : mark ? light : pale,
                          mark ? day::Face::bold : day::Face::label);
    if (keys) {
      auto key = grid.cell(Z::Draw, i).toFloat();
      const auto y = noteY(step);
      if (y >= key.getY() && y < key.getBottom()) {
        key.setY(y - h / 2);
        key.setHeight(h);
        if (joined && articulation.tie) {
          const auto edge = key.getRight();
          const int next = (step + 1) % p.length;
          g.setColour(pale);
          g.drawLine(edge - 4, y, edge, y, 1.5f);
          if (i < 31 && next == step + 1) {
            const auto v = std::clamp(noteY(next), static_cast<float>(draw.getY()), static_cast<float>(draw.getBottom()));
            g.drawLine(edge, y, edge, v, 1.5f);
            g.drawLine(edge, v, edge + 4, v, 1.5f);
          }
        }
        key.reduce(2.5f, 2.5f);
        if (active) {
          g.setColour(light.withAlpha(.1f));
          g.fillRoundedRectangle(key.expanded(1.5f), 3);
          shade(g, key, juce::Colours::white, pale);
          g.setColour(steel);
          g.fillRoundedRectangle(key.reduced(1.5f, 1).removeFromBottom(1.4f), .7f);
          if (selected) {
            g.setColour(day::smoke);
            g.fillRoundedRectangle(key.reduced(2, 2.5f), 1.5f);
          }
        } else {
          g.setColour(pale.withAlpha(.12f));
          g.fillRoundedRectangle(key, 2);
          g.setColour(pale.withAlpha(.62f));
          g.drawRoundedRectangle(key, 2, .8f);
        }
      }
    }
    auto bar = grid.cell(Z::Gate, i).toFloat();
    bar.reduce(bar.getWidth() * .18f, 0);
    const float fraction = static_cast<float>(tensor::gateValue(articulation, grid.field())) /
                           static_cast<float>(tensor::gateMaximum(grid.field()));
    bar = bar.removeFromBottom(bar.getHeight() * fraction);
    if (active) {
      shade(g, bar, pale, steel);
      g.setColour(light);
      g.fillRoundedRectangle(bar.removeFromTop(2), .6f);
    } else if (!bar.isEmpty()) {
      g.setColour(pale.withAlpha(.52f));
      g.drawRoundedRectangle(bar, 1.5f, .8f);
    }
    rhythm(g, grid.cell(Z::Rest, i).toFloat(), !active, active ? "" : "R");
    const auto tie = articulation.tie ? Text(joined ? "T" : "!") : joined ? Text{} : Text::fromUTF8("—");
    rhythm(g, grid.cell(Z::Tie, i).toFloat(), articulation.tie, tie);
  }
}
void trace(G& g, const TensorGrid& grid, int track, Z zone) {
  const bool detail = zone == Z::Draw;
  const auto band = grid.box(zone);
  if (!g.clipRegionIntersects(band.expanded(5))) return;
  const auto& lane = grid.pattern().curves[track];
  const auto scale = band.toFloat().reduced(0, detail ? 0.f : 6.f);
  const auto vertical = [&](double value) { return scale.getBottom() - static_cast<float>(value) * scale.getHeight(); };
  const float zero = vertical(grid.bipolar(track) ? .5 : 0.);
  g.setColour(pale.withAlpha(.42f));
  g.drawLine(scale.getX(), zero, scale.getRight(), zero, .75f);
  juce::Path path;
  for (int i = 0; i < 32; ++i) {
    const auto b = grid.cell(zone, i).toFloat();
    const auto y = vertical(lane.value(grid.first() + i));
    g.setColour(light.withAlpha(.095f));
    g.fillRect(b.getX() + 2, std::min(zero, y), b.getWidth() - 4, std::abs(y - zero));
    const auto x = lane.linear ? b.getCentreX() : b.getX();
    if (i == 0) path.startNewSubPath(x, y);
    else path.lineTo(x, y);
    if (!lane.linear) path.lineTo(b.getRight(), y);
  }
  g.setColour(light.withAlpha(.12f));
  g.strokePath(path, juce::PathStrokeType(3.2f));
  g.setColour(light);
  g.strokePath(path, juce::PathStrokeType(detail ? 1.65f : 1.25f));
  for (int i = 0; i < 32; ++i) {
    if (!g.clipRegionIntersects(grid.cell(zone, i).expanded(5))) continue;
    const auto b = grid.cell(zone, i).toFloat();
    const int step = grid.first() + i;
    const auto x = b.getCentreX(), y = vertical(lane.value(step));
    if (!detail) {
      g.setColour(light);
      if (lane.linear) g.fillEllipse(x - 1.75f, y - 1.75f, 3.5f, 3.5f);
      else g.fillRoundedRectangle(b.getX() + 6, y - 1, b.getWidth() - 12, 2, .8f);
      continue;
    }
    // Deux visites distinctes au même niveau restent discernables.
    for (bool previous : {true, false}) {
      const auto obs = grid.point(track, step, previous);
      if (!obs.valid) continue;
      const auto cy = vertical(obs.generated);
      g.setColour(day::graphite);
      g.fillEllipse(x - 3.25f, cy - 3.25f, 6.5f, 6.5f);
      g.setColour(light);
      if (previous) g.drawEllipse(x - 4, cy - 4, 8, 8, 1.3f);
      else g.fillEllipse(x - 2.6f, cy - 2.6f, 5.2f, 5.2f);
    }
  }
}

void laneLabel(G& g, const TensorGrid& grid, int track, Area b) {
  const auto& paint = day::painter();
  const Text title = Text("CV ") + Text::charToString(static_cast<juce::juce_wchar>('A' + track));
  const auto value = percent(grid.valueAtSelection(track), grid.bipolar(track));
  const auto mode = grid.pattern().curves[track].linear ? "LINEAR" : "STEPPED";
  if (grid.curve() == track) {
    g.setColour(light);
    g.fillRoundedRectangle(b.getX() - 3, b.getY() + 4, 2, b.getHeight() - 8, 1);
  }
  if (b.getWidth() < 68) {
    const auto h = b.getHeight() / 3;
    paint.text(g, b.removeFromTop(h), title, 9.8f, light, day::Face::bold);
    paint.text(g, b.removeFromTop(h), value, 10.2f, light, day::Face::bold);
    paint.text(g, b, mode, 9.6f, pale);
  } else {
    b.reduce(2, 4);
    auto pair = b.removeFromTop(b.getHeight() * .5f);
    paint.text(g, pair.removeFromLeft(27), title, 10.f, light, day::Face::bold);
    paint.text(g, pair, value, 10.f, light, day::Face::bold, juce::Justification::centredRight);
    paint.text(g, b, mode, 9.6f, pale, day::Face::label, juce::Justification::centredLeft);
  }
}

void scales(G& g, const TensorGrid& grid, TensorGrid::Zone pressed) {
  const auto& paint = day::painter();
  const auto& pat = grid.pattern();
  const auto step = grid.selection();
  const auto& art = pat.articulation[step];
  auto sid = grid.box(Z::NoteMinus).toFloat().withX(14).withWidth(84);
  if (g.clipRegionIntersects(sid.getSmallestIntegerContainer())) {
    paint.text(g, sid.removeFromLeft(44), "STEP", 10.5f, day::smoke, day::Face::bold);
    paint.value(g, sid.reduced(2), number(step));
  }
  const auto scale = [&](Z minus, Z plus, const Text& name, float width, const Text& value) {
    const auto a = grid.box(minus).toFloat(), b = grid.box(plus).toFloat();
    const auto legend = a.withX(a.getX() - width).withWidth(width);
    if (!g.clipRegionIntersects(legend.getUnion(b).expanded(4).getSmallestIntegerContainer())) return;
    paint.text(g, legend, name, 10.3f, day::graphite, day::Face::bold);
    paint.key(g, a.reduced(1.2f), Text::fromUTF8("−"), pressed == minus ? day::State::pressed : day::State::rest);
    paint.key(g, b.reduced(1.2f), "+", pressed == plus ? day::State::pressed : day::State::rest);
    paint.value(g, a.withX(a.getRight()).withWidth(b.getX() - a.getRight()).reduced(1, 2), value);
  };
  scale(Z::NoteMinus, Z::NotePlus, "NOTE", 46, note(pat.steps[step] & 127));
  scale(Z::LevelMinus, Z::LevelPlus, "LEVEL", 48, Text(static_cast<int>(art.level)));
  scale(Z::LengthMinus, Z::LengthPlus, "LENGTH", 58, Text(static_cast<int>(art.lengthPercent)) + "%");
  scale(Z::ProbMinus, Z::ProbPlus, "PROBABILITY", 85, Text(static_cast<int>(art.probability)) + "%");
}
}  // namespace grid_ink
}  // namespace

void TensorGrid::paintFixed(juce::Graphics& g) {
  using namespace grid_ink;
  const auto& paint = day::painter();
  const auto width = static_cast<float>(getWidth());
  const auto cut = static_cast<float>(sequencerHeight());
  paint.panel(g, {0, 0, width, cut}, "SEQUENCER", day::titanium);
  paint.panel(g, {0, cut + 8, width, static_cast<float>(getHeight()) - cut - 8}, "CURVES", day::titanium);
  const auto main = box(Z::Draw).toFloat();
  const auto firstY = static_cast<float>(box(Z::Numbers).getY());
  const auto lastY = static_cast<float>(box(Z::Tie).getBottom());
  const auto mini = box(Z::MiniA).getUnion(box(Z::MiniD)).toFloat();
  const float pad = width < 640 ? 7.f : 11.f;
  glass(g, {pad, firstY - 8, width - 2 * pad, lastY - firstY + 19});
  glass(g, {pad, mini.getY() - 9, width - 2 * pad, mini.getHeight() + 18});
  for (int i = 0; i <= 32; ++i) {
    const auto x = static_cast<float>(edges_[i]);
    g.setColour(pale.withAlpha(i % 4 == 0 ? .32f : .12f));
    g.drawLine(x, main.getY() - 4, x, lastY, .8f);
    g.drawLine(x, mini.getY(), x, mini.getBottom(), .8f);
    if (i == 32) continue;
    for (int n = 1; n < 4; ++n) {
      const auto tick = x + static_cast<float>((edges_[i + 1] - edges_[i]) * n) / 4;
      g.drawLine(tick, main.getY() - 2, tick, main.getY(), .8f);
    }
  }
  for (int i = 1; i < 4; ++i) {
    const auto y = static_cast<float>(box(static_cast<Z>(static_cast<int>(Z::MiniA) + i)).getY());
    g.setColour(pale.withAlpha(.35f));
    g.drawLine(23, y, mini.getRight(), y, .7f);
  }
  ruler(g, box(Z::Gate).toFloat(), 4);
  const auto side = box(Z::FieldMenu).toFloat();
  for (auto z : {Z::Numbers, Z::Rest, Z::Tie}) {
    const auto row = box(z).toFloat();
    const auto left = row.withX(side.getX()).withWidth(side.getWidth());
    paint.text(g, left, z == Z::Numbers ? "STEP" : z == Z::Rest ? "REST" : "TIE", 10.4f, light, day::Face::bold);
    if (z == Z::Numbers) continue;
    g.setColour(pale.withAlpha(.34f));
    g.drawLine(side.getX(), row.getY() - 1, row.getRight(), row.getY() - 1, .7f);
  }
  paint.text(g, side.withHeight(19), "GATE", 10.f, pale, day::Face::bold);
  const auto policy = box(Z::Policy).toFloat();
  paint.text(g, policy.withX(policy.getX() - 85).withWidth(85), "GATE POLICY", 10.f, day::graphite, day::Face::bold);
}

void TensorGrid::paint(juce::Graphics& g) {
  using namespace grid_ink;
  if (getWidth() <= 0 || getHeight() <= 0) return;
  const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
  if (!fixed_.isValid() || scale != fixedScale_) {
    const int w = static_cast<int>(std::ceil(static_cast<float>(getWidth()) * scale));
    const int h = static_cast<int>(std::ceil(static_cast<float>(getHeight()) * scale));
    if (w <= 0 || h <= 0) return;
    fixedScale_ = scale;
    fixed_ = juce::Image(juce::Image::ARGB, w, h, true, juce::SoftwareImageType{});
    juce::Graphics cache(fixed_);
    cache.addTransform(juce::AffineTransform::scale(scale));
    paintFixed(cache);
    ++rebuilds_;
  }
  g.drawImageTransformed(fixed_, juce::AffineTransform::scale(1.f / scale));
  const auto& paint = day::painter();
  auto area = [this](Z z) { return box(z).toFloat(); };
  if (g.clipRegionIntersects(box(Z::Keys).getUnion(box(Z::Follow)).getUnion(box(Z::OctPlus)).expanded(4))) {
    paint.tabs(g, area(Z::Keys).getUnion(area(Z::CvD)).reduced(1), {"KEYS", "CV A", "CV B", "CV C", "CV D"},
               curve_ + 1);
    for (auto z : {Z::OctMinus, Z::OctPlus})
      paint.key(g, area(z).reduced(2, 3), z == Z::OctMinus ? Text::fromUTF8("OCT −") : Text("OCT +"),
                pressed_ == z ? day::State::pressed : day::State::rest);
    paint.tabs(g, area(Z::Page1).getUnion(area(Z::Page2)).reduced(1),
               {Text::fromUTF8("01–32"), Text::fromUTF8("33–64")}, first_ / 32);
    paint.key(g, area(Z::Follow).reduced(2, 3), "FOLLOW", pressed_ == Z::Follow ? day::State::pressed : day::State::rest,
              {}, true, follow_);
  }
  const auto draw = area(Z::Draw);
  const auto side = area(Z::FieldMenu);
  const auto labels = draw.withX(side.getX()).withWidth(side.getWidth());
  if (g.clipRegionIntersects(labels.getSmallestIntegerContainer())) {
    if (curve_ < 0) keyboard(g, labels.reduced(labels.getWidth() > 71 ? 9.f : 2.f, 0), octave_);
    else observationText(g, labels, observation(curve_));
  }
  if (g.clipRegionIntersects(box(Z::FieldMenu))) {
    auto menu = side.withTrimmedTop(20).reduced(side.getWidth() > 70 ? 8.f : 1.f, 3);
    g.setColour(pale.withAlpha(pressed_ == Z::FieldMenu ? .32f : .18f));
    g.fillRoundedRectangle(menu, 2);
    g.setColour(pale);
    g.drawRoundedRectangle(menu, 2, .8f);
    const auto arrow = menu.removeFromRight(12).getCentre();
    g.drawLine(arrow.x - 4, arrow.y - 1, arrow.x - 1, arrow.y + 2, 1.3f);
    g.drawLine(arrow.x - 1, arrow.y + 2, arrow.x + 2, arrow.y - 1, 1.3f);
    const auto fieldName = field_ == Field::Level ? "LEVEL" : field_ == Field::Length ? "LENGTH" :
                           menu.getWidth() < 68 ? "PROB." : "PROBABILITY";
    paint.text(g, menu, fieldName, 9.6f, light, day::Face::bold);
  }
  if (g.clipRegionIntersects(box(Z::Draw))) {
    ruler(g, draw, curve_ < 0 ? 12 : 4);
    if (curve_ < 0) {
      for (int n = 0; n < 12; ++n) {
        const int pitch = octave_ * 12 + 11 - n;
        if (pitch <= 127 && !juce::MidiMessage::isMidiNoteBlack(pitch)) continue;
        g.setColour(day::graphite.withAlpha(pitch > 127 ? .6f : .18f));
        g.fillRect(draw.withY(draw.getY() + static_cast<float>(n) * 16).withHeight(16));
      }
    }
  }
  if (curve_ >= 0) trace(g, *this, curve_, Z::Draw);
  if (g.clipRegionIntersects(box(Z::Numbers).getUnion(box(Z::Tie)))) sequence(g, *this);
  if (g.clipRegionIntersects(box(Z::NoteMinus).getUnion(box(Z::Policy)).expanded(5, 3).withX(0).withWidth(getWidth())))
    scales(g, *this, pressed_);

  const auto title = area(Z::OutputA).withX(124).withWidth(area(Z::OutputA).getX() - 130);
  if (g.clipRegionIntersects(title.getSmallestIntegerContainer())) {
    if (refused_) {
      auto text = title;
      paint.text(g, text.removeFromTop(15), "Both notes must be", 10.f, day::graphite, day::Face::bold);
      paint.text(g, text, "active in the loop.", 10.f, day::graphite, day::Face::bold);
    } else {
      paint.text(g, title, "VALUES AT STEP  " + number(selected_), 10.f, day::smoke, day::Face::bold,
                 juce::Justification::centredLeft);
    }
  }
  for (int j = 0; j < 4; ++j) {
    const auto zone = static_cast<Z>(static_cast<int>(Z::MiniA) + j);
    const auto legend = area(zone).withX(side.getX() + 2).withWidth(side.getWidth() - 3);
    if (g.clipRegionIntersects(legend.getSmallestIntegerContainer())) laneLabel(g, *this, j, legend);
    trace(g, *this, j, zone);
  }

  // Après le dernier pas de la boucle, les données restent lisibles et modifiables.
  const int inside = std::clamp(static_cast<int>(preview_.length) - first_, 0, 32);
  if (inside != 32) {
    g.setColour(day::graphite.withAlpha(.52f));
    const auto visible = static_cast<float>(edges_[inside] - edges_[0]);
    g.fillRect(area(Z::Draw).getUnion(area(Z::Tie)).withTrimmedLeft(visible));
    g.fillRect(area(Z::MiniA).getUnion(area(Z::MiniD)).withTrimmedLeft(visible));
  }
  const auto stripe = [&](Z a, Z b, int step) {
    return cell(a, step - first_).getUnion(cell(b, step - first_)).toFloat();
  };
  if (selected_ >= first_ && selected_ < first_ + 32) {
    g.setColour(light.withAlpha(.88f));
    g.drawRoundedRectangle(stripe(Z::Draw, Z::Gate, selected_).reduced(1, 0).withTrimmedBottom(-3), 2, .9f);
    g.drawRoundedRectangle(stripe(Z::Rest, Z::Tie, selected_).reduced(1, 0), 2, .9f);
    g.drawRoundedRectangle(stripe(Z::MiniA, Z::MiniD, selected_).reduced(1, 0), 2, .9f);
  }
  if (head_ >= first_ && head_ < first_ + 32) {
    playLine(g, stripe(Z::Draw, Z::Gate, head_).withTrimmedBottom(-3));
    playLine(g, stripe(Z::MiniA, Z::MiniD, head_));
  }
  if (focusShown(*this) && focus_ != Z::None) {
    const bool screen = focus_ >= Z::Numbers && focus_ <= Z::Tie;
    const auto mark = screen && focus_ != Z::FieldMenu ? cell(focus_, selected_ - first_).toFloat() : area(focus_);
    g.setColour(screen ? light : day::graphite);
    g.drawRoundedRectangle(mark.reduced(1.5f), 3, 1.8f);
  }
}
}  // namespace sbd::ui

#include "ui/TensorView.h"
#include "ui/FocusVisible.h"
#include "ui/day/DayStyle.h"

namespace sbd::ui {
namespace {
using Cmd = TensorCommand;
using Id = ParamId;
using Rect = juce::Rectangle<int>;
const juce::String dash = juce::String::fromUTF8("—");

juce::String memoryName(int index) {
  return validTensorMemory(index) ? juce::String(choiceLabel(Id::TensorPattern, index)) : dash;
}
juce::String resyncName(tensor::ResyncState value) {
  switch (value) {
    case tensor::ResyncState::Idle: return "IDLE";
    case tensor::ResyncState::Pending: return "PENDING";
    case tensor::ResyncState::Applied: return "APPLIED";
    case tensor::ResyncState::Unavailable: return "UNAVAILABLE";
  }
  return dash;
}

// Rectangles logiques à l'intérieur du viewport, barre commune exclue.
struct Layout {
  Rect pattern, transport, sequencer, curves, pitch, drift, compose;
  int height = 0;
  explicit Layout(int width) {
    const bool wide = width >= 1180;
    const int full = width - 16;
    const int left = wide ? full - 400 : full;
    const int topLeft = wide ? (full - 8 - 56) / 2 : full;
    pattern = {8, 8, topLeft, 112};
    transport = {wide ? pattern.getRight() + 8 : 8, wide ? 8 : 128, wide ? full - topLeft - 8 : full, 112};
    sequencer = {8, transport.getBottom() + 8, left, left >= 970 ? 431 : 495};
    curves = {8, sequencer.getBottom() + 8, left, left >= 970 ? 249 : 283};
    pitch = {wide ? sequencer.getRight() + 8 : 8, wide ? sequencer.getY() : curves.getBottom() + 8, wide ? 392 : full, 214};
    drift = {pitch.getX(), pitch.getBottom() + 8, pitch.getWidth(), 175};
    compose = {pitch.getX(), drift.getBottom() + 8, pitch.getWidth(), 283};
    height = std::max(curves.getBottom(), compose.getBottom()) + 8;
  }
};

void caption(juce::Graphics& g, Rect b, const juce::String& text) {
  day::painter().text(g, b.toFloat(), text, 10.3f, day::smoke, day::Face::bold);
}
void separator(juce::Graphics& g, int x, int y, int h) {
  g.setColour(day::graphite.withAlpha(.23f));
  g.fillRect(x, y, 1, h);
  g.setColour(juce::Colours::white.withAlpha(.8f));
  g.fillRect(x + 1, y, 1, h);
}
void window(juce::Graphics& g, Rect b) {
  auto r = b.toFloat();
  day::painter().bezel(g, r);
  r.reduce(2.5f, 2.5f);
  g.setGradientFill(juce::ColourGradient(juce::Colour(0xff506372), r.getTopLeft(),
                                           juce::Colour(0xff394b59), r.getBottomLeft(), false));
  g.fillRoundedRectangle(r, 2.f);
  g.setColour(day::ceramic.withAlpha(.54f));
  g.drawRoundedRectangle(r.reduced(1.f), 2.f, .65f);
}
}  // namespace

std::unique_ptr<SpaceView> makeTensorView(UiContext& c) { return std::make_unique<TensorView>(c); }

TensorView::TensorView(UiContext& c) : SpaceView(c), grid_(c), tracks_(c, false), mode_(c, true),
                                            compose_(c), diagnostic_(c) {
  day::enable(*this);
  setTitle("TENSOR");
  setComponentID("view:tensor");
  tracks_.setComponentID("nav:t5/drift");
  mode_.setComponentID("action:t5.mode");
  grid_.setComponentID("action:t5.grid");
  compose_.setComponentID("action:t5.compose");
  attachTensorCompositionIds(compose_);
  grid_.onCommit = [this] { refreshState(); };
  addAndMakeVisible(grid_);
  addAndMakeVisible(tracks_);
  addAndMakeVisible(mode_);
  addAndMakeVisible(compose_);
  compose_.onCommit = [this] { refreshState(); };
  compose_.onDiagnostic = [this] { diagnostic_.open(*this); };
  tracks_.accept = [this](int track, const auto&) { selectTrack(track); };
  mode_.accept = [this](int linear, const auto& edit) {
    tensor::Pattern pattern;
    if (!edit.read(pattern)) return;
    pattern.curves[drift_].linear = linear != 0;
    juce::Component::SafePointer<TensorView> self(this);
    ctx_.proc.editTensor(edit, pattern);
    if (self) refreshState();
  };
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto id = static_cast<Id>(i);
    auto& cell = controls_[static_cast<std::size_t>(i - kNumSoundParams)];
    cell = makeTensorControl(c, id);
    addAndMakeVisible(*cell);
  }
  for (std::size_t i = 0; i < buttons_.size(); ++i) {
    auto& b = buttons_[i];
    b = std::make_unique<TensorButton>(c, static_cast<Cmd>(i));
    b->onAction = [this](Cmd action) { onAction(action); };
    addAndMakeVisible(*b);
  }
  selectTrack(0);
  juce::Desktop::getInstance().addFocusChangeListener(this);
  bank_ = static_cast<int>(keys().shownBase()) / 8;
  refreshState();
}

TensorView::~TensorView() {
  juce::Desktop::getInstance().removeFocusChangeListener(this);
  diagnostic_.cancel();
  cancelGestures();
}

void TensorView::globalFocusChanged(juce::Component* c) {
  // TensorGrid défile déjà vers sa zone de focus interne, y compris à rebours.
  if (!c || c == &grid_ || !isParentOf(c) || !c->isShowing()) return;
  auto* viewport = findParentComponentOfClass<juce::Viewport>();
  if (!viewport) return;
  const auto visible = viewport->getViewArea();
  const auto box = getLocalArea(c, c->getLocalBounds());
  if (visible.getY() > box.getY() || box.getHeight() >= visible.getHeight())
    viewport->setViewPosition(0, box.getY());
  else if (box.getBottom() > visible.getBottom())
    viewport->setViewPosition(0, box.getBottom() - visible.getHeight());
}

void TensorView::orderControls() {
  // Ordre de lecture par plaque, puis par ligne. Les commandes de même rôle
  // des quatre pistes partagent une place visuelle, une seule est affichée.
  const auto sort = [](juce::Component& parent, const auto& group) {
    std::vector<juce::Component*> controls;
    for (auto* c : parent.getChildren()) controls.push_back(c);
    std::stable_sort(controls.begin(), controls.end(), [&](auto* a, auto* b) {
      return group(*a) < group(*b);
    });
    int order = 1;
    for (auto* c : controls) c->setExplicitFocusOrder(order++);
  };
  sort(*this, [&](const juce::Component& c) {
    const auto p = c.getBounds().getCentre();
    const int plate = patternPlate_.contains(p) ? 0 : transportPlate_.contains(p) ? 1 :
                      &c == &grid_ ? 2 : grid_.getBounds().contains(p) ? 3 :
                      pitchPlate_.contains(p) ? 4 : driftPlate_.contains(p) ? 5 : 6;
    const bool bank = &c == &button(Cmd::BankA) || &c == &button(Cmd::BankB);
    const int row = plate == 0 ? (c.getY() < patternPlate_.getY() + 34 ? 0 : bank ? 1 : 2) :
                    plate == 1 ? (c.getY() - transportPlate_.getY()) / 33 :
                    plate == 4 ? (p.y - pitchPlate_.getY()) / 52 :
                    plate == 5 ? (c.getY() - driftPlate_.getY()) / 40 : c.getY();
    return std::make_tuple(plate, row, c.getX());
  });
  sort(compose_, [](const juce::Component& c) {
    return std::make_pair(c.getY() / 18, c.getX());
  });
}

void TensorView::showSubContext(int tab, int sub) {
  if (tab == 0 && sub >= 0 && sub < tensor::curveCount) selectTrack(sub);
}
juce::String TensorView::subContextName(int tab, int sub) const {
  if (tab != 0 || sub < 0 || sub >= tensor::curveCount) return {};
  return "CURVE " + juce::String::charToString(static_cast<juce::juce_wchar>('A' + sub)) + " // DRIFT";
}

void TensorView::cancelGestures() {
  grid_.cancelGesture();
  mode_.cancelGesture();
  tracks_.cancelGesture();
  compose_.cancelGesture();
  for (auto& b : buttons_) b->cancelGesture();
  for (auto& c : controls_) if (c) cancelTensorGesture(*c);
}

void TensorView::visibilityChanged() {
  if (isVisible()) {
    refreshState();
  } else {
    diagnostic_.cancel();
    cancelGestures();
    invalidateLive();
  }
}

void TensorView::onAction(Cmd command) {
  if (command == Cmd::Help) help_ = !help_;
  if (command == Cmd::BankA || command == Cmd::BankB) {
    bank_ = command == Cmd::BankB ? 1 : 0;
    keys().showBank(bank_);
  }
  refreshState();
}

bool TensorView::targetHeld() const {
  if (grid_.pending() || mode_.pending() || compose_.pending()) return true;
  for (const auto& b : buttons_)
    if (b->frozenTarget() >= 0) return true;
  return false;
}

void TensorView::loadDocument() {
  auto snapshot = ctx_.proc.beginTensorEdit();
  if (!validTensorMemory(snapshot.target())) return;  // notification pendant une publication
  if (documentValid_ && edit_.revision() == snapshot.revision() &&
      (edit_.target() == snapshot.target() || targetHeld())) return;
  documentValid_ = snapshot.read(pattern_);
  edit_ = std::move(snapshot);
  if (documentValid_) compose_.sync(edit_);
}

void TensorView::refreshState() {
  loadDocument();
  updateDisplay();
}

void TensorView::tick() {
  if (!isVisible()) return;
  compose_.checkCapture();
  if (!ctx_.proc.tensorEnabled()) {
    // Sans trame de lecture, la révision du document peut changer même
    // pour une mémoire épinglée. loadDocument vérifie révision et cible.
    loadDocument();
    updateDisplay();
    return;
  }
  auto& previous = frames_[current_];
  auto& received = frames_[1 - current_];
  if (idle_ < TelemetryWatch::kStalePolls) ++idle_;
  // Une prise commune. Une vue CV suivie peut franchir la frontière des deux
  // pages dans ce même lot. KEYS n'utilise que les champs courants.
  const auto page = std::uint64_t{0xffffffff} << grid_.first();
  const auto points = grid_.curve() < 0 ? 0 : grid_.follow() ? ~std::uint64_t{0} : page;
  if (ctx_.proc.telemetry().tensor.read(received, points)) {
    // Hors masque, le tampon de travail peut contenir un point d'une visite
    // antérieure à la prise. Le rendre inéligible même si le tour est identique.
    for (auto& track : received.tracks)
      for (auto& turn : track.points)
        for (int i = 0; i < tensor::stepCount; ++i)
          if (!(points & (std::uint64_t{1} << i))) turn[i].epoch = 0;
    // Avant le premier bloc du retour ON, la publication peut encore contenir
    // le dernier lot lu avant OFF. Il ne redevient jamais une nouvelle mesure.
    if (!previous.valid && previous.epoch && previous.epoch == received.epoch &&
        previous.batch == received.batch && previous.generation == received.generation)
      received.valid = false;
    if (!received.valid) {
      idle_ = TelemetryWatch::kStalePolls;
    } else if (!previous.valid || received.epoch != previous.epoch || received.batch != previous.batch ||
               received.generation != previous.generation) {
      idle_ = 0;
    }
    current_ = 1 - current_;
  }
  const auto& f = frames_[current_];
  // Le suivi automatique n'écrit rien dans le projet. Ne pas adopter la
  // position momentanée d’un export via les accesseurs de lecture de T3.
  if (!documentValid_ || (f.valid && f.generation > edit_.revision()) ||
      (f.valid && f.generation == edit_.revision() && edit_.projection().tensor.editFollow &&
       f.play != edit_.target() && !targetHeld() && ctx_.proc.tensorEditTarget() == f.play))
    loadDocument();
  updateDisplay();
}

void TensorView::updateDisplay() {
  const bool enabled = ctx_.proc.tensorEnabled();
  auto& f = frames_[current_];
  if (!enabled) {
    f.valid = false;
    invalidateLive();
  }
  const bool available = f.valid && f.authorized && documentValid_ && f.generation == edit_.revision();
  TensorReadout next;
  next.play = available ? memoryName(f.play) : dash;
  next.next = available ? memoryName(f.next) : dash;
  next.live = available && ctx_.watch.live() && idle_ < TelemetryWatch::kStalePolls;
  next.localRun = available && f.localRun;
  next.running = next.live && f.running;
  next.origin = enabled ? dash : juce::String("OFF");
  if (next.live && f.known) {
    if (f.hostPlaying) next.origin = f.running ? "HOST" : "PAUSE";
    else if (f.localRun) next.origin = "RUN";
  }
  next.step = next.live && f.sounding && f.step >= 0 && f.step < tensor::stepCount
                  ? juce::String(f.step + 1).paddedLeft('0', 2) : dash;
  next.gate = next.live ? juce::String(juce::roundToInt(100.0 * f.gate)) + "%" : dash;
  next.status = available ? resyncName(f.resync) : next.origin;
  next.edit = documentValid_ ? edit_.target() : -1;
  next.follow = documentValid_ && edit_.projection().tensor.editFollow;
  next.length = documentValid_ ? pattern_.length : 0;
  next.help = help_;
  if (documentValid_) grid_.sync(edit_, pattern_, f, next.live);
  if (isVisible()) refreshGeneration();
  next.bank = keys().bank();
  if (next.bank >= 0) bank_ = next.bank;
  for (auto& b : buttons_)
    b->update(next.edit, next.follow, next.localRun, next.help, next.bank, available);
  if (isVisible()) {
    if (display_.play != next.play || display_.next != next.next) repaint(readMemory_);
    if (display_.length != next.length) repaint(length_);
    if (display_.status != next.status) repaint(status_);
    if (display_.origin != next.origin || display_.gate != next.gate ||
        display_.step != next.step || display_.running != next.running) repaint(readTransport_);
  }
  display_ = std::move(next);
}

int TensorView::minimumHeightFor(int width) const { return Layout(width).height; }

void TensorView::resized() {
  cancelGestures();
  const Layout plan(getWidth());
  patternPlate_ = plan.pattern;
  transportPlate_ = plan.transport;
  layoutPattern();
  layoutTransport();
  pitchPlate_ = plan.pitch;
  driftPlate_ = plan.drift;
  compose_.setBounds(plan.compose);
  layoutGeneration();
  grid_.setBounds(plan.sequencer.getUnion(plan.curves));
  auto place = [this](Id id, TensorGrid::Zone zone) {
    control(id).setBounds(grid_.box(zone) + grid_.getPosition());
  };
  place(Id::TensorMusicalPolicy, TensorGrid::Zone::Policy);
  for (int i = 0; i < tensor::curveCount; ++i)
    place(static_cast<Id>(idx(Id::TensorCurveAOutput) + i),
          static_cast<TensorGrid::Zone>(static_cast<int>(TensorGrid::Zone::OutputA) + i));
  orderControls();
  updateDisplay();
  fixed_ = {};
}

void TensorView::layoutPattern() {
  const auto b = patternPlate_;
  const int x = b.getX(), y = b.getY(), right = b.getRight();
  button(Cmd::Follow).setBounds(right - 331, y + 6, 185, 26);
  button(Cmd::Copy).setBounds(right - 140, y + 6, 65, 26);
  button(Cmd::Paste).setBounds(right - 73, y + 6, 65, 26);
  const bool compact = b.getWidth() < 660 || getWidth() < 1180;
  const int tail = compact ? 275 : 316;
  const int divide = right - tail;
  keys().showBank(compact ? bank_ : -1);
  for (auto cmd : {Cmd::BankA, Cmd::BankB}) {
    auto& bank = button(cmd);
    bank.setVisible(compact);
    if (compact) bank.setBounds(x + (cmd == Cmd::BankA ? 14 : 54), y + 38, 40, 28);
  }
  keys().setBounds(x + 14, y + (compact ? 69 : 41), divide - x - 30, compact ? 33 : 63);
  button(Cmd::Edit).setBounds(divide + 6, y + 62, 70, 39);
  readMemory_ = {divide + 83, y + 42, compact ? 103 : 134, 59};
  const int width = compact ? 70 : 77;
  length_ = {right - width - 10 + 20, y + 64, width - 40, 35};
  button(Cmd::LengthMinus).setBounds(length_.getX() - 21, y + 62, 23, 39);
  button(Cmd::LengthPlus).setBounds(length_.getRight() - 2, y + 62, 23, 39);
}

void TensorView::layoutTransport() {
  const auto b = transportPlate_;
  const int x = b.getX(), y = b.getY(), right = b.getRight();
  const bool small = b.getWidth() < 708;
  const int lanes = small ? 141 : 156;
  const int laneX = right - lanes - 12;
  const int swing = laneX - (small ? 67 : 84);
  // RATE garde 39 points de texte pour les onze divisions, même en mode compact.
  constexpr int rateWidth = 70;
  const int rate = swing - rateWidth - (small ? 1 : 7);
  const int sync = rate - (small ? 139 : 169);
  control(Id::TensorEnabled).setBounds(x + 125, y + 6, 110, 26);
  button(Cmd::Help).setBounds(x + 239, y + 6, 105, 26);
  readTransport_ = {x + 15, y + 42, sync - x - 35, 27};
  button(Cmd::Run).setBounds(x + 14, y + 73, readTransport_.getWidth() / 2, 30);
  button(Cmd::Reset).setBounds(button(Cmd::Run).getRight() + 2, y + 73, readTransport_.getWidth() / 2, 30);
  button(Cmd::Resync).setBounds(sync, y + 41, small ? 70 : 83, 29);
  control(Id::TensorResyncMode).setBounds(button(Cmd::Resync).getRight() + 1, y + 41, 66, 30);
  status_ = {sync + (small ? 46 : 61), y + 76, small ? 87 : 90, 24};
  control(Id::TensorTimingDivision).setBounds(rate, y + 43, rateWidth, 58);
  control(Id::TensorTimingSwing).setBounds(swing, y + 35, 64, 74);
  control(Id::TensorSwingPitch).setBounds(laneX, y + 41, lanes, 29);
  for (int i = 0; i < 4; ++i) {
    const int start = lanes * i / 4;
    control(static_cast<Id>(idx(Id::TensorSwingA) + i)).setBounds(
        laneX + start, y + 73, lanes * (i + 1) / 4 - start, 29);
  }
}

void TensorView::paintFixed(juce::Graphics& g) {
  const auto& p = day::painter();
  p.panel(g, patternPlate_.toFloat(), nomenclatureText("t5.pattern", nomen::kOut, "PATTERN"), day::titanium);
  p.panel(g, transportPlate_.toFloat(), nomenclatureText("t5.transport", nomen::kOut, "TRANSPORT"), day::titanium);
  const auto ed = button(Cmd::Edit).getBounds();
  const int y = patternPlate_.getY() + 41;
  caption(g, {ed.getX(), y, ed.getWidth(), 20}, "EDIT");
  caption(g, {length_.getCentreX() - 38, y, 76, 20}, nomenclatureText("t5.length", nomen::kOut, "LENGTH"));
  separator(g, ed.getX() - 7, y, 61);
  separator(g, length_.getX() - 28, y, 61);
  const auto lanes = control(Id::TensorSwingPitch).getBounds();
  const int ty = transportPlate_.getY();
  caption(g, {lanes.getX(), ty + 9, lanes.getWidth(), 20}, nomenclatureText("t5.lanes", nomen::kOut, "SWING LANES"));
  const auto sync = button(Cmd::Resync).getX();
  caption(g, {sync, status_.getY(), status_.getX() - sync, status_.getHeight()}, nomenclatureText("t5.status", nomen::kOut, "STATUS"));
  for (const int x : {sync - 10, control(Id::TensorTimingDivision).getX() - 6, lanes.getX() - 6})
    separator(g, x, ty + 42, 59);
  window(g, readMemory_);
  window(g, readTransport_);
}

void TensorView::paintReadout(juce::Graphics& g) {
  const auto& p = day::painter();
  const juce::Colour pale(0xffc7dce5), light(0xfff2f8ff);
  if (g.clipRegionIntersects(readMemory_)) {
    auto row = readMemory_.toFloat().reduced(5);
    for (const bool first : {true, false}) {
      auto r = first ? row.removeFromLeft(row.getWidth() * .5f) : row;
      p.text(g, r.removeFromTop(19), first ? nomenclatureText("t5.play", nomen::kOut, "PLAY") : nomenclatureText("t5.next", nomen::kOut, "NEXT"), 10, pale, day::Face::bold);
      p.text(g, r, first ? display_.play : display_.next, 18, light, day::Face::bold);
    }
    g.setColour(pale.withAlpha(.36f));
    g.fillRect(readMemory_.getCentreX(), readMemory_.getY() + 8, 1, 43);
  }
  if (g.clipRegionIntersects(readTransport_)) {
    auto row = readTransport_.toFloat().reduced(5, 2);
    const auto w = row.getWidth();
    auto source = row.removeFromLeft(w * .345f);
    if (display_.running) {
      const auto t = source.removeFromLeft(9).reduced(1, 6);
      juce::Path triangle;
      triangle.addTriangle(t.getX(), t.getY(), t.getX(), t.getBottom(), t.getRight(), t.getCentreY());
      g.setColour(light);
      g.fillPath(triangle);
    }
    p.text(g, source, display_.origin, 10.5f, light, day::Face::bold);
    p.text(g, row.removeFromLeft(w * .302f), nomenclatureText("t5.step", nomen::kOut, "STEP") + "  " + display_.step, 10, light, day::Face::bold);
    p.text(g, row, nomenclatureText("t5.gate", nomen::kOut, "GATE") + "  " + display_.gate, 10, light, day::Face::bold);
  }
  if (g.clipRegionIntersects(status_)) p.value(g, status_.toFloat(), display_.status);
  if (g.clipRegionIntersects(length_)) p.value(g, length_.toFloat(), display_.length ? juce::String(display_.length) : dash);
}

void TensorView::paint(juce::Graphics& g) {
  const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
  const int width = juce::roundToInt(std::ceil(static_cast<float>(getWidth()) * scale));
  const int height = juce::roundToInt(std::ceil(static_cast<float>(transportPlate_.getBottom() + 6) * scale));
  if (width <= 0 || height <= 0) return;
  if (!fixed_.isValid() || scale != fixedScale_) {
    fixedScale_ = scale;
    fixed_ = juce::Image(juce::Image::ARGB, width, height, true, juce::SoftwareImageType{});
    juce::Graphics cache(fixed_);
    cache.addTransform(juce::AffineTransform::scale(scale));
    paintFixed(cache);
    ++rebuilds_;
  }
  g.drawImageTransformed(fixed_, juce::AffineTransform::scale(1.f / scale));
  paintReadout(g);
  paintGeneration(g);
}
}  // namespace sbd::ui

namespace sbd::ui {
TensorTrackChoice::TensorTrackChoice(UiContext& c, bool mode)
    : ctx_(c), labels_(mode ? juce::StringArray{"STEPPED", "LINEAR"} : juce::StringArray{"A", "B", "C", "D"}) {
  setWantsKeyboardFocus(true);
  setTitle(mode ? "STEPPED / LINEAR" : "CURVE A-D");
  setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

juce::Rectangle<int> TensorTrackChoice::keyBox(int i) const {
  if (i < 0 || i >= labels_.size()) return {};
  const int left = getWidth() * i / labels_.size();
  return {left, 0, getWidth() * (i + 1) / labels_.size() - left, getHeight()};
}

void TensorTrackChoice::show(int i) {
  if (i == selected_ || !juce::isPositiveAndBelow(i, labels_.size())) return;
  selected_ = i;
  repaint();
}

void TensorTrackChoice::paint(juce::Graphics& g) {
  day::painter().tabs(g, getLocalBounds().toFloat().reduced(2), labels_, down_ >= 0 ? down_ : selected_);
  if (focusShown(*this)) {
    g.setColour(day::graphite);
    g.drawRoundedRectangle(keyBox(selected_).toFloat().reduced(1), 3, 1.4f);
  }
}

void TensorTrackChoice::cancelGesture() {
  if (!pending()) return;
  down_ = -1;
  edit_.reset();
  repaint();
}

void TensorTrackChoice::mouseDown(const juce::MouseEvent& e) {
  if (!isEnabled() || pending() || !e.mods.isLeftButtonDown() || e.mods.isPopupMenu()) return;
  juce::Component::SafePointer<TensorTrackChoice> self(this);
  if (isShowing()) grabKeyboardFocus();
  if (!self) return;
  for (int i = 0; i < labels_.size(); ++i) {
    if (!keyBox(i).contains(e.getPosition())) continue;
    edit_ = std::make_unique<Edit>(ctx_.proc.beginTensorEdit());
    down_ = i;
    repaint();
    break;
  }
}

void TensorTrackChoice::apply(int i) {
  if (!isEnabled() || !juce::isPositiveAndBelow(i, labels_.size())) return cancelGesture();
  auto snapshot = std::move(edit_);
  down_ = -1;
  repaint();
  if (!snapshot) snapshot = std::make_unique<Edit>(ctx_.proc.beginTensorEdit());
  auto callback = accept;
  if (callback && validTensorMemory(snapshot->target())) callback(i, *snapshot);
}

void TensorTrackChoice::mouseUp(const juce::MouseEvent& e) {
  if (!pending()) return;
  if (keyBox(down_).contains(e.getPosition())) apply(down_);
  else cancelGesture();
}

bool TensorTrackChoice::keyPressed(const juce::KeyPress& k) {
  using Key = juce::KeyPress;
  const auto code = k.getKeyCode();
  if (code == Key::escapeKey && pending()) return cancelGesture(), true;
  if (pending() || !isEnabled()) return false;
  int i = selected_;
  if (code == Key::returnKey || code == Key::spaceKey) i = (i + 1) % labels_.size();
  else if (code == Key::leftKey || code == Key::upKey) --i;
  else if (code == Key::rightKey || code == Key::downKey) ++i;
  else if (code == Key::homeKey) i = 0;
  else if (code == Key::endKey) i = labels_.size() - 1;
  else return false;
  apply(juce::jlimit(0, labels_.size() - 1, i));
  return true;
}

std::unique_ptr<juce::AccessibilityHandler> TensorTrackChoice::createAccessibilityHandler() {
  struct Value final : juce::AccessibilityTextValueInterface {
    explicit Value(TensorTrackChoice& c) : owner(c) {}
    bool isReadOnly() const override { return false; }
    juce::String getCurrentValueAsString() const override { return owner.labels_[owner.selected_]; }
    void setValueAsString(const juce::String& s) override { owner.apply(owner.labels_.indexOf(s, true)); }
    TensorTrackChoice& owner;
  };
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::comboBox,
      juce::AccessibilityActions().addAction(juce::AccessibilityActionType::press, [this] {
        keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      }), juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}

void TensorView::selectTrack(int track) {
  mode_.cancelGesture();
  drift_ = track;
  tracks_.show(track);
  for (int i = 0; i < 24; ++i) {
    auto& c = control(static_cast<Id>(idx(Id::TensorCurveAEnabled) + i));
    if (i / 6 != drift_) cancelTensorGesture(c);
    c.setVisible(i / 6 == drift_);
  }
  mode_.show(pattern_.curves[track].linear ? 1 : 0);
  repaint(driftPlate_);
}

void TensorView::layoutGeneration() {
  // Gabarit de droite de la planche V1, centré en disposition verticale.
  const int x = pitchPlate_.getCentreX() - 196, y = pitchPlate_.getY(), d = driftPlate_.getY();
  auto put = [&](Id id, int dx, int dy, int w, int h) { control(id).setBounds(x + dx, y + dy, w, h); };
  put(Id::TensorMutationEnabled, 242, 6, 136, 28);
  put(Id::TensorMutationRoot, 14, 47, 67, 52);
  put(Id::TensorMutationScale, 85, 47, 134, 52);
  put(Id::TensorMutationProbability, 233, 41, 64, 74);
  put(Id::TensorMutationRange, 311, 41, 64, 74);
  keyboard_ = {x + 14, y + 102, 205, 25};
  seedPanel_ = {x + 14, y + 140, 181, 24};
  put(Id::TensorSeedMode, 14, 165, 167, 30);
  put(Id::TensorMasterSeedHi, 211, 135, 64, 74);
  put(Id::TensorMasterSeedLo, 302, 135, 64, 74);
  tracks_.setBounds(x + 207, d + 6, 171, 29);
  mode_.setBounds(x + 263, d + 45, 114, 30);
  for (int i = 0; i < 4; ++i) {
    const auto at = [i](Id id) { return static_cast<Id>(idx(id) + i * 6); };
    control(at(Id::TensorCurveAEnabled)).setBounds(x + 14, d + 45, 125, 30);
    control(at(Id::TensorCurveAPolarity)).setBounds(x + 144, d + 45, 115, 30);
    control(at(Id::TensorCurveAProbability)).setBounds(x + 25, d + 84, 64, 74);
    control(at(Id::TensorCurveADeviation)).setBounds(x + 109, d + 84, 64, 74);
    control(at(Id::TensorCurveASpeed)).setBounds(x + 199, d + 91, 73, 52);
    control(at(Id::TensorCurveALevel)).setBounds(x + 299, d + 84, 64, 74);
  }
}

void TensorView::refreshGeneration() {
  // Les mots de la graine reflètent aussi l'aperçu du Micro en cours.
  const auto value = [this](Id id) { return juce::roundToInt(asBound(&control(id))->shownBase()); };
  const auto root = value(Id::TensorMutationRoot);
  const auto& scale = tensor::scales[value(Id::TensorMutationScale)];
  unsigned mask = 0;
  for (int i = 0; i < scale.count; ++i) mask |= 1u << ((root + scale.intervals[i]) % 12);
  if (keyMask_ != mask) {
    keyMask_ = mask;
    repaint(keyboard_);
  }
  const auto seed = tensorSeed(static_cast<std::uint16_t>(value(Id::TensorMasterSeedHi)),
                               static_cast<std::uint16_t>(value(Id::TensorMasterSeedLo)));
  if (seed_.isEmpty() || seed != seedValue_) {
    seedValue_ = seed;
    seed_ = "0x" + juce::String::toHexString(static_cast<juce::int64>(seed)).toUpperCase().paddedLeft('0', 8);
    repaint(seedPanel_);
  }
  mode_.show(pattern_.curves[drift_].linear ? 1 : 0);
}

void TensorView::paintGeneration(juce::Graphics& g) {
  const auto& p = day::painter();
  const int x = pitchPlate_.getCentreX() - 196;
  if (g.clipRegionIntersects(pitchPlate_)) {
    p.panel(g, pitchPlate_.toFloat(), "PITCH MUTATION", day::titanium);
    const auto y = pitchPlate_.getY();
    for (int i = 0; i < 12; ++i) {
      auto r = keyboard_.toFloat().withTrimmedLeft(i * keyboard_.getWidth() / 12.f)
                                  .withWidth(keyboard_.getWidth() / 12.f).reduced(.6f, .8f);
      const bool black = juce::MidiMessage::isMidiNoteBlack(i);
      const auto ink = black ? juce::Colours::white : day::graphite;
      g.setColour(black ? day::smoke : day::ceramic);
      g.fillRoundedRectangle(r, 2);
      g.setColour(day::smoke);
      g.drawRoundedRectangle(r, 2, .7f);
      p.text(g, r, choiceLabel(Id::TensorMutationRoot, i), 9.6f, ink, day::Face::bold);
      if (scaleKey(i)) {
        g.setColour(ink);
        g.fillRoundedRectangle(r.reduced(3, 3).removeFromBottom(1.6f), .8f);
      }
    }
    caption(g, {x + 233, y + 115, 142, 16}, "NEAR  /  PER PHRASE");
    g.setColour(day::smoke.withAlpha(.42f));
    g.drawHorizontalLine(y + 131, x + 12.f, x + 380.f);
    separator(g, x + 225, y + 46, 80);
    separator(g, x + 195, y + 137, 67);
    caption(g, seedPanel_.withWidth(87), "MASTER SEED");
    p.text(g, seedPanel_.toFloat().withTrimmedLeft(90), seed_, 11.f, day::smoke, day::Face::bold);
  }
  if (g.clipRegionIntersects(driftPlate_)) {
    p.panel(g, driftPlate_.toFloat(), subContextName(0, drift_), day::titanium);
    const int d = driftPlate_.getY();
    caption(g, {x + 199, d + 144, 73, 17}, "BEATS");
    separator(g, x + 185, d + 87, 72);
    separator(g, x + 288, d + 87, 72);
  }
}
}  // namespace sbd::ui

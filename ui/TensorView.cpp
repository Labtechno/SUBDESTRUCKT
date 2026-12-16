#include "ui/TensorView.h"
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

TensorView::TensorView(UiContext& c) : SpaceView(c), grid_(c) {
  day::enable(*this);
  setTitle("TENSOR");
  grid_.onCommit = [this] { refreshState(); };
  addAndMakeVisible(grid_);
  for (auto id : {Id::TensorPattern, Id::TensorResyncMode, Id::TensorTimingDivision, Id::TensorTimingSwing,
                  Id::TensorMusicalPolicy, Id::TensorCurveAOutput, Id::TensorCurveBOutput,
                  Id::TensorCurveCOutput, Id::TensorCurveDOutput,
                  Id::TensorSwingPitch, Id::TensorSwingA, Id::TensorSwingB, Id::TensorSwingC, Id::TensorSwingD}) {
    auto& cell = controls_[static_cast<std::size_t>(idx(id) - kNumSoundParams)];
    cell = makeTensorControl(c, id);
    addAndMakeVisible(*cell);
  }
  for (std::size_t i = 0; i < buttons_.size(); ++i) {
    auto& b = buttons_[i];
    b = std::make_unique<TensorButton>(c, static_cast<Cmd>(i));
    b->onAction = [this](Cmd action) { onAction(action); };
    addAndMakeVisible(*b);
  }
  bank_ = static_cast<int>(keys().shownBase()) / 8;
  refreshState();
}

TensorView::~TensorView() { cancelGestures(); }

void TensorView::showSubContext(int tab, int sub) {
  if (tab == 0 && sub >= 0 && sub < tensor::curveCount) drift_ = sub;
}
juce::String TensorView::subContextName(int tab, int sub) const {
  if (tab != 0 || sub < 0 || sub >= tensor::curveCount) return {};
  return "CURVE " + juce::String::charToString(static_cast<juce::juce_wchar>('A' + sub)) + " // DRIFT";
}

void TensorView::cancelGestures() {
  grid_.cancelGesture();
  for (auto& b : buttons_) b->cancelGesture();
  for (auto& c : controls_) if (c) cancelTensorGesture(*c);
}

void TensorView::visibilityChanged() {
  if (isVisible()) {
    refreshState();
  } else {
    cancelGestures();
    idle_ = TelemetryWatch::kStalePolls;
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
  if (grid_.pending()) return true;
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
}

void TensorView::refreshState() {
  loadDocument();
  updateDisplay();
}

void TensorView::tick() {
  if (!isVisible()) return;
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
  const auto& f = frames_[current_];
  const bool available = f.valid && f.authorized && documentValid_ && f.generation == edit_.revision();
  TensorReadout next;
  next.play = available ? memoryName(f.play) : dash;
  next.next = available ? memoryName(f.next) : dash;
  next.live = available && ctx_.watch.live() && idle_ < TelemetryWatch::kStalePolls;
  next.localRun = available && f.localRun;
  next.running = next.live && f.running;
  next.origin = dash;
  if (next.live && f.known) {
    if (f.hostPlaying) next.origin = f.running ? "HOST" : "PAUSE";
    else if (f.localRun) next.origin = "RUN";
  }
  next.step = next.live && f.sounding && f.step >= 0 && f.step < tensor::stepCount
                  ? juce::String(f.step + 1).paddedLeft('0', 2) : dash;
  next.gate = next.live ? juce::String(juce::roundToInt(100.0 * f.gate)) + "%" : dash;
  next.status = available ? resyncName(f.resync) : dash;
  next.edit = documentValid_ ? edit_.target() : -1;
  next.follow = documentValid_ && edit_.projection().tensor.editFollow;
  next.length = documentValid_ ? pattern_.length : 0;
  next.help = help_;
  if (documentValid_) grid_.sync(edit_, pattern_, f, next.live);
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
  grid_.setBounds(plan.sequencer.getUnion(plan.curves));
  auto place = [this](Id id, TensorGrid::Zone zone) {
    control(id).setBounds(grid_.box(zone) + grid_.getPosition());
  };
  place(Id::TensorMusicalPolicy, TensorGrid::Zone::Policy);
  for (int i = 0; i < tensor::curveCount; ++i)
    place(static_cast<Id>(idx(Id::TensorCurveAOutput) + i),
          static_cast<TensorGrid::Zone>(static_cast<int>(TensorGrid::Zone::OutputA) + i));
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
  const int rate = swing - (small ? 66 : 77);
  const int sync = rate - (small ? 139 : 169);
  button(Cmd::Help).setBounds(x + 239, y + 6, 105, 26);
  readTransport_ = {x + 15, y + 42, sync - x - 35, 27};
  button(Cmd::Run).setBounds(x + 14, y + 73, readTransport_.getWidth() / 2, 30);
  button(Cmd::Reset).setBounds(button(Cmd::Run).getRight() + 2, y + 73, readTransport_.getWidth() / 2, 30);
  button(Cmd::Resync).setBounds(sync, y + 41, small ? 70 : 83, 29);
  control(Id::TensorResyncMode).setBounds(button(Cmd::Resync).getRight() + 1, y + 41, 66, 30);
  status_ = {sync + (small ? 46 : 61), y + 76, small ? 87 : 90, 24};
  control(Id::TensorTimingDivision).setBounds(rate, y + 43, small ? 65 : 70, 58);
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
  p.panel(g, patternPlate_.toFloat(), "PATTERN", day::titanium);
  p.panel(g, transportPlate_.toFloat(), "TRANSPORT", day::titanium);
  const auto ed = button(Cmd::Edit).getBounds();
  const int y = patternPlate_.getY() + 41;
  caption(g, {ed.getX(), y, ed.getWidth(), 20}, "EDIT");
  caption(g, {length_.getCentreX() - 38, y, 76, 20}, "LENGTH");
  separator(g, ed.getX() - 7, y, 61);
  separator(g, length_.getX() - 28, y, 61);
  const auto lanes = control(Id::TensorSwingPitch).getBounds();
  const int ty = transportPlate_.getY();
  caption(g, {lanes.getX(), ty + 9, lanes.getWidth(), 20}, "SWING LANES");
  const auto sync = button(Cmd::Resync).getX();
  caption(g, {sync, status_.getY(), status_.getX() - sync, status_.getHeight()}, "STATUS");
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
      p.text(g, r.removeFromTop(19), first ? "PLAY" : "NEXT", 10, pale, day::Face::bold);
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
    p.text(g, row.removeFromLeft(w * .302f), "STEP  " + display_.step, 10, light, day::Face::bold);
    p.text(g, row, "GATE  " + display_.gate, 10, light, day::Face::bold);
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
  }
  g.drawImageTransformed(fixed_, juce::AffineTransform::scale(1.f / scale));
  paintReadout(g);
}
}  // namespace sbd::ui

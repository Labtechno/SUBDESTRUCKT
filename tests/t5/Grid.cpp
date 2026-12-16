// T5-PAGE, STROKE, GATE et CV. Événements JUCE sur les composants de
// production, valeurs lues en retour dans le document et la trame du lot.
#include "Support.h"
#include "support/TensorTestAccess.h"
#include "ui/MicroChoice.h"
#include "ui/TensorGrid.h"
#include "ui/TensorView.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <initializer_list>
#include <memory>

namespace t5 {
namespace {
namespace grid {
using namespace sbd;
using namespace sbd::ui;
using Pattern = tensor::Pattern;
using Grid = TensorGrid;
using Z = Grid::Zone;
using Cmd = TensorCommand;
using Id = ParamId;
using Pt = juce::Point<float>;
using Box = juce::Rectangle<int>;
constexpr Z cvs[] = {Z::CvA, Z::CvB, Z::CvC, Z::CvD};
constexpr Z minis[] = {Z::MiniA, Z::MiniB, Z::MiniC, Z::MiniD};
constexpr Id polarities[] = {Id::TensorCurveAPolarity, Id::TensorCurveBPolarity,
                              Id::TensorCurveCPolarity, Id::TensorCurveDPolarity};

TensorMemory pack(const Pattern& pat) {
  char b[tensor::encodedSize + 1], c[tensor::extraCurvesSize + 1];
  tensor::encodePattern(pat, b);
  tensor::encodeExtraCurves(pat, c);
  return {b, c};
}

// Les pas masqués, les silences et les liaisons inapplicables contiennent
// également des données distinctes. Les comparer, même après un seul clic.
Pattern fixture() {
  Pattern pat;
  pat.length = 64;
  for (int n = 0; n < 64; ++n) {
    pat.steps[n] = static_cast<std::uint8_t>(n + 11 + (n % 3 == 0 ? 0 : 128));
    pat.articulation[n] = {static_cast<std::uint8_t>(n + 1), static_cast<std::uint8_t>(99 - n),
                           n % 5 == 2, static_cast<std::uint8_t>(100 - n)};
    for (int c = 0; c < 4; ++c) {
      pat.curves[c].linear = (c % 2 == 1);
      pat.curves[c].original[n] = static_cast<std::uint16_t>(7000 + 5003 * c + 1793 * n);
    }
  }
  return pat;
}

struct Host final : juce::AudioPlayHead {
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(false);
    info.setBpm(60. * 48000 / 4096);  // une noire en 64 lots de 64 en RUN
    info.setTimeInSamples(0);
    info.setPpqPosition(0.);
    info.setPpqPositionOfLastBarStart(0.);
    info.setTimeSignature(TimeSignature{4, 4});
    return info;
  }
};

struct Mouse {
  juce::Component& target;
  Pt start;
  juce::Time time = juce::Time::getCurrentTime();
  bool moved = false;
  juce::MouseEvent event(Pt pos, bool down) const {
    return {juce::Desktop::getInstance().getMainMouseSource(), pos,
            juce::ModifierKeys(down ? juce::ModifierKeys::leftButtonModifier : 0),
            0, 0, 0, 0, 0, &target, &target, juce::Time::getCurrentTime(), start, time, 1, moved};
  }
  void press() { target.mouseDown(event(start, true)); }
  void drag(Pt pt) {
    moved = true;
    target.mouseDrag(event(pt, true));
  }
  void release(Pt pt) { target.mouseUp(event(pt, false)); }
};

bool click(juce::Component& component, Pt pt) {
  T5_CHECK(component.isEnabled() && component.isVisible() && component.getLocalBounds().toFloat().contains(pt));
  Mouse m{component, pt};
  m.press();
  m.release(pt);
  return true;
}

struct Rig {
  Host host;
  std::unique_ptr<SubdestrucktProcessor> owner;
  SubdestrucktProcessor& p;
  UiContext ctx;
  TensorView view;
  Grid& g;
  explicit Rig(const char* workspace)
      : owner(std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / workspace).string())),
        p(*owner), ctx{p, {}}, view(ctx), g(view.grid()) {
    p.setPlayHead(&host);
    p.prepareToPlay(48000, 64);
    view.setVisible(true);
    resize(1440);
    tick();
  }
  void resize(int width) { view.setSize(width, view.minimumHeightFor(width)); }
  void tick() {
    ctx.watch.poll(p.telemetry());
    view.tick();
  }
  void block() {
    juce::AudioBuffer<float> audio(2, 64);
    audio.clear();
    juce::MidiBuffer midi;
    p.processBlock(audio, midi);
    p.serviceMessageThread();
    tick();
  }
  std::uint64_t revision() const { return p.engine().tensorRevision(); }
  bool restore(const PluginState& song) {
    const auto text = encodeState(song, "T5");
    const auto before = revision();
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    T5_CHECK(revision() == before + 2 && p.snapshotState() == song && !p.canUndo() && !p.canRedo());
    view.refreshState();
    block();
    return true;
  }
  bool load(const Pattern& pat) {
    auto song = p.snapshotState();
    song.tensor.memories[0] = pack(pat);
    T5_CHECK(restore(song) && pack(g.pattern()) == pack(pat));
    return true;
  }
  bool press(Cmd id) {
    auto& button = view.button(id);
    return click(button, button.getLocalBounds().toFloat().getCentre());
  }
  bool hit(Z z, int column = -1) {
    const auto box = column < 0 ? g.box(z) : g.cell(z, column);
    T5_CHECK(!box.isEmpty() && g.getLocalBounds().contains(box));
    return click(g, box.toFloat().getCentre());
  }
  Pt at(Z z, int column, float fraction) const {
    const auto b = g.cell(z, column).toFloat();
    return {b.getCentreX(), b.getY() + fraction * b.getHeight()};
  }
  bool page(int first) {
    T5_CHECK(hit(first ? Z::Page2 : Z::Page1));
    T5_CHECK(!g.follow() && g.first() == first);
    return true;
  }
  bool octave(int destination) {
    for (int n = 0; n < 10 && destination != g.octave(); ++n)
      T5_CHECK(hit(g.octave() < destination ? Z::OctPlus : Z::OctMinus));
    return g.octave() == destination;
  }
  bool exact(const Pattern& expected) const {
    const auto bytes = pack(expected);
    T5_CHECK(!g.pending() && pack(g.pattern()) == bytes && p.snapshotState().tensor.memories[0] == bytes);
    return true;
  }
};

bool layout(Rig& r) {
  auto& g = r.g;
  const auto saved = r.p.snapshotState();
  const auto before = r.revision();
  for (int w : {620, 630, 1079, 1179, 1180, 1440}) {
    r.resize(w);
    T5_CHECK(r.view.getWidth() == w && r.view.getLocalBounds().contains(g.getBounds()));
    const auto draw = g.box(Z::Draw);
    T5_CHECK(!draw.isEmpty() && g.getLocalBounds().contains(draw));
    if (w == 1440) T5_CHECK(g.getX() + draw.getX() == 110 && draw.getWidth() == 896);
    for (auto z : {Z::Numbers, Z::Draw, Z::Gate, Z::Rest, Z::Tie, Z::MiniA, Z::MiniB, Z::MiniC, Z::MiniD}) {
      int x = draw.getX();
      for (int col = 0; col < 32; ++col) {
        const auto cell = g.cell(z, col);
        T5_CHECK(!cell.isEmpty() && g.getLocalBounds().contains(cell) && cell.getX() == x);
        T5_CHECK(cell.getWidth() >= 16 && cell.getCentreX() == g.cell(Z::Draw, col).getCentreX());
        if (w == 1440) T5_CHECK(cell.getWidth() == 28);
        x = cell.getRight();
      }
      T5_CHECK(x == draw.getRight());
    }
    for (int first : {32, 0}) {
      const auto col = g.selection() % 32;
      T5_CHECK(r.page(first) && g.selection() == first + col);
      for (int i = 0; i < 32; ++i) T5_CHECK(r.hit(Z::Numbers, i) && g.selection() == first + i);
    }
  }
  T5_CHECK(r.p.snapshotState() == saved && r.revision() == before);
  return true;
}

bool pages() {
  Rig r("grid-pages");
  auto pat = fixture();
  pat.length = 1;
  T5_CHECK(r.load(pat) && layout(r));
  auto& g = r.g;
  T5_CHECK(r.page(32) && r.hit(Z::Numbers, 31) && g.selection() == 63);
  for (int direction : {1, -1}) {
    for (int i = 1; i < 64; ++i) {
      const auto before = r.revision();
      T5_CHECK(r.press(direction > 0 ? Cmd::LengthPlus : Cmd::LengthMinus));
      r.block();
      pat.length = static_cast<std::uint8_t>(pat.length + direction);
      T5_CHECK(r.revision() == before + 2 && r.view.readout().length == pat.length && r.exact(pat));
    }
    const auto before = r.revision();
    T5_CHECK(r.press(direction > 0 ? Cmd::LengthPlus : Cmd::LengthMinus));
    T5_CHECK(r.revision() == before && r.exact(pat));
  }
  const auto project = r.p.encodeCurrentState();
  {
    Rig opened("grid-reopen");
    opened.p.setStateInformation(project.data(), static_cast<int>(project.size()));
    opened.view.refreshState();
    opened.block();
    T5_CHECK(opened.exact(pat) && opened.p.snapshotState() == r.p.snapshotState());
  }

  T5_CHECK(r.page(0));
  for (int oct = 0; oct < 11; ++oct) {
    const auto before = r.revision();
    T5_CHECK(r.octave(oct) && r.revision() == before && r.exact(pat));
    for (int key = 0; key < 12; ++key) {
      const int note = oct * 12 + key;
      const auto rev = r.revision();
      T5_CHECK(click(g, r.at(Z::Draw, 4, (11.5f - key) / 12.f)));
      if (note < 128) pat.steps[4] = static_cast<std::uint8_t>(128 + note);
      T5_CHECK(r.revision() == rev + (note < 128 ? 2 : 0) && r.exact(pat));
      r.block();
    }
  }
  T5_CHECK(r.hit(Z::Numbers, 4));
  for (int direction : {-1, 1}) {
    for (int i = 0; i < 127; ++i) {
      T5_CHECK(r.hit(direction > 0 ? Z::NotePlus : Z::NoteMinus));
      pat.steps[4] = static_cast<std::uint8_t>(pat.steps[4] + direction);
      T5_CHECK(r.exact(pat));
      r.block();
    }
    const auto before = r.revision();
    T5_CHECK(r.hit(direction > 0 ? Z::NotePlus : Z::NoteMinus) && r.exact(pat) && r.revision() == before);
  }
  return true;
}

bool follow() {
  Rig r("grid-follow");
  r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);
  auto& g = r.g;
  T5_CHECK(r.load(fixture()) && r.page(0) && r.hit(Z::Numbers, 6) && r.hit(Z::Follow));
  T5_CHECK(g.selection() == 6 && g.follow() && g.head() == -1);
  const auto saved = r.p.snapshotState();
  T5_CHECK(r.press(Cmd::Run));
  for (int n = 0; n <= 512; ++n) {
    r.block();
    const int step = n / 16;
    T5_CHECK(g.head() == step && g.first() == (step < 32 ? 0 : 32) && g.selection() == g.first() + 6);
  }
  T5_CHECK(r.page(0) && g.head() == -1 && g.selection() == 6);
  r.block();
  T5_CHECK(g.head() == -1 && !g.follow() && g.first() == 0 && r.p.snapshotState() == saved && !r.p.canUndo());
  T5_CHECK(r.p.selectTensorMemory(1));
  r.view.refreshState();
  r.block();
  T5_CHECK(r.hit(Z::Follow));
  r.block();
  T5_CHECK(g.follow() && r.p.tensorPlaying() == 0 && r.p.tensorEditTarget() == 1);
  T5_CHECK(g.first() == 0 && g.head() == -1 && g.selection() == 6);
  T5_CHECK(r.p.setTensorFollow(true));
  r.view.refreshState();
  r.block();
  T5_CHECK(g.first() == 32 && g.head() == 32 && g.selection() == 38);
  T5_CHECK(r.press(Cmd::Run));
  r.block();
  T5_CHECK(g.head() == -1);
  return true;
}

// Coordonnées en colonnes et demi-tons. Les valeurs des vecteurs sont
// écrites séparément, sans les déduire du composant ni de PatternStroke.
bool pitch(Rig& r, Pattern& pat, int first, std::initializer_list<Pt> path, int firstChanged,
           std::initializer_list<int> notes) {
  T5_CHECK(r.page(first) && r.octave(4));
  const auto saved = r.p.snapshotState();
  const auto revision = r.revision();
  const auto area = r.g.box(Z::Draw).toFloat();
  auto local = [area](Pt p) {
    return Pt{area.getX() + area.getWidth() * (p.x / 32.f), area.getY() + area.getHeight() * (p.y / 12.f)};
  };
  auto cursor = path.begin();
  tensor::PatternStroke native;
  native.beginPitch(0, first, 48, cursor->x, cursor->y);
  Mouse mouse{r.g, local(*cursor)};
  mouse.press();
  Pattern ref;
  for (;;) {
    ref = pat;
    native.apply(ref);
    r.tick();
    T5_CHECK(r.g.pending() && pack(r.g.pattern()) == pack(ref) && r.g.selection() == native.focus);
    T5_CHECK(r.revision() == revision && r.p.snapshotState() == saved);
    if (++cursor == path.end()) break;
    native.add(cursor->x, cursor->y);
    mouse.drag(local(*cursor));
  }
  int index = first + firstChanged;
  for (int note : notes) {
    auto& value = pat.steps[index++];
    value = static_cast<std::uint8_t>((value & 128) | note);
  }
  T5_CHECK(pack(ref) == pack(pat));
  mouse.release(local(*(path.end() - 1)));
  r.block();
  auto expected = saved;
  expected.tensor.memories[0] = pack(pat);
  T5_CHECK(r.revision() == revision + (expected == saved ? 0 : 2));
  T5_CHECK(r.p.snapshotState() == expected && r.exact(pat));
  return true;
}

bool vectors() {
  Rig r("grid-strokes");
  auto pat = fixture();
  T5_CHECK(r.load(pat));
  T5_CHECK(pitch(r, pat, 0, {{.5f, .5f}, {31.5f, 11.5f}}, 0,
                 {59,59,58,58,58,57,57,57,56,56,55,55,55,54,54,54,53,53,53,52,52,52,51,51,50,50,50,49,49,49,48,48}));
  T5_CHECK(pitch(r, pat, 0, {{31.5f, 5.5f}, {.5f, 2.5f}}, 0,
                 {57,57,57,57,57,57,56,56,56,56,56,56,56,56,56,56,55,55,55,55,55,55,55,55,55,55,54,54,54,54,54,54}));
  T5_CHECK(pitch(r, pat, 32, {{2.5f, 2.25f}, {-2.5f, 7.25f}}, 0, {55,56,57}));
  T5_CHECK(pitch(r, pat, 32, {{29.5f, 8.75f}, {34.5f, 3.75f}}, 29, {51,52,53}));
  T5_CHECK(pitch(r, pat, 32, {{10.5f, 2.75f}, {14.5f, -1.25f}}, 10, {57,58,59,59}));
  T5_CHECK(pitch(r, pat, 32, {{20.5f, 9.25f}, {24.5f, 13.25f}}, 20, {50,49,48,48}));
  // Sortir, longer le bord à l'extérieur, rentrer. Les quatre pas intermédiaires restent intacts.
  T5_CHECK(pitch(r, pat, 0, {{.5f, 3.5f}, {-2.f, 3.5f}, {-1.f, 8.5f}, {5.5f, 8.5f}, {6.5f, 8.5f}},
                 0, {56,57,57,57,57,51,51}));
  for (int n = 0; n < 2; ++n)
    T5_CHECK(pitch(r, pat, 0, {{8.5f, 3.5f}, {8.5f, 8.5f}, {8.5f, 8.5f}}, 8, {51}));
  return true;
}

bool cancellations() {
  Rig r("grid-abandon");
  const auto pat = fixture();
  T5_CHECK(r.load(pat) && r.p.setTensorSeed(123) && r.p.undo());
  r.view.refreshState();
  r.block();
  const auto saved = r.p.snapshotState();
  const auto rev = r.revision();
  for (int reason = 0; reason < 5; ++reason) {
    Mouse m{r.g, r.at(Z::Draw, 1, .125f)};
    const Pt end = r.at(Z::Draw, 30, .875f);
    m.press();
    m.drag(end);
    T5_CHECK(r.g.pending() && !(pack(r.g.pattern()) == pack(pat)) && r.p.snapshotState() == saved);
    switch (reason) {
      case 0: T5_CHECK(r.g.keyPressed(juce::KeyPress(juce::KeyPress::escapeKey))); break;
      case 1: r.g.focusLost(juce::Component::focusChangedDirectly); break;
      case 2: r.view.setVisible(false); r.view.setVisible(true); break;
      case 3: r.resize(630); break;
      case 4: r.view.cancelGestures(); break;
    }
    m.release(end);
    T5_CHECK(!r.g.pending() && r.exact(pat) && r.revision() == rev && r.p.snapshotState() == saved);
    T5_CHECK(!r.p.canUndo() && r.p.canRedo());
    r.resize(1440);
  }
  Mouse stale{r.g, r.at(Z::Draw, 1, .125f)};
  stale.press();
  T5_CHECK(r.g.pending() && r.restore(saved));
  stale.release(stale.start);
  T5_CHECK(r.p.snapshotState() == saved && !r.p.canUndo() && r.revision() == rev + 2 && r.exact(pat));
  return true;
}

bool frozen() {
  Rig r("grid-frozen");
  r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);
  auto pat = fixture();
  T5_CHECK(r.load(pat) && r.page(32) && r.octave(4));
  auto expected = r.p.snapshotState();
  auto* parameter = r.p.parameters().param(idx(Id::TensorPattern));
  const auto rev = r.revision();
  Mouse m{r.g, r.at(Z::Draw, 7, .125f)};
  m.press();
  parameter->setValueNotifyingHost(parameter->convertTo0to1(5.f));
  expected.params[Id::TensorPattern] = 5;
  r.block();
  T5_CHECK(r.g.pending() && r.p.tensorEditTarget() == 5 && r.view.readout().edit == 0 && r.g.first() == 32);
  T5_CHECK(r.p.snapshotState() == expected && r.revision() == rev);
  m.release(m.start);
  pat.steps[39] = 58; // 48 + 11 - 1, sans changer le silence
  expected.tensor.memories[0] = pack(pat);
  r.block();
  T5_CHECK(r.revision() == rev + 2 && r.p.snapshotState() == expected && r.view.readout().edit == 5);
  T5_CHECK(r.p.undo() && !r.p.canUndo() && r.p.redo() && r.p.snapshotState() == expected);
  return true;
}

bool histogram() {
  Rig r("grid-histogram");
  auto pat = fixture();
  T5_CHECK(r.load(pat) && r.page(32) && r.hit(Z::Numbers, 6));
  constexpr int low[] = {1, 1, 0}, high[] = {127, 99, 100};
  constexpr Z minus[] = {Z::LevelMinus, Z::LengthMinus, Z::ProbMinus};
  constexpr Z plus[] = {Z::LevelPlus, Z::LengthPlus, Z::ProbPlus};
  for (int f = 0; f < 3; ++f) {
    const auto field = static_cast<Grid::Field>(f);
    r.g.chooseField(field);
    T5_CHECK(r.g.field() == field);
    auto& a = pat.articulation[38];
    auto& value = f == 0 ? a.level : f == 1 ? a.lengthPercent : a.probability;
    for (int n = low[f]; n <= high[f]; ++n) {
      const auto rev = r.revision();
      const bool changed = value != n;
      const float y = static_cast<float>(high[f] - n) / static_cast<float>(high[f] - low[f]);
      T5_CHECK(click(r.g, r.at(Z::Gate, 6, std::clamp(y, .001f, .999f))));
      value = static_cast<std::uint8_t>(n);
      r.block();
      T5_CHECK(r.revision() == rev + (changed ? 2 : 0) && r.g.selection() == 38 && r.exact(pat));
    }
    T5_CHECK(r.hit(cvs[f]) && r.g.curve() == f);
    for (int direction : {-1, 1}) {
      const auto action = direction < 0 ? minus[f] : plus[f];
      for (int n = low[f]; n < high[f]; ++n) {
        const auto rev = r.revision();
        T5_CHECK(r.hit(action));
        value = static_cast<std::uint8_t>(value + direction);
        r.block();
        T5_CHECK(r.revision() == rev + 2 && r.g.selection() == 38 && r.exact(pat));
      }
      const auto rev = r.revision();
      T5_CHECK(r.hit(action) && r.revision() == rev && r.exact(pat));
    }
    T5_CHECK(r.hit(Z::Keys));
  }
  return true;
}

bool rhythm() {
  Rig r("grid-rhythm");
  r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);
  auto pat = fixture();
  pat.length = 5;
  for (int i = 0; i < 6; ++i) {
    pat.steps[i] |= 128;
    pat.articulation[i].tie = false;
  }
  T5_CHECK(r.load(pat));
  auto tie = [&](int index, bool refused) {
    const auto rev = r.revision();
    T5_CHECK(r.hit(Z::Tie, index) && r.g.refused() == refused);
    if (!refused) pat.articulation[index].tie = !pat.articulation[index].tie;
    r.block();
    T5_CHECK(r.revision() == rev + (refused ? 0 : 2) && r.exact(pat));
    return true;
  };
  T5_CHECK(tie(0, false) && tie(4, false) && tie(5, true));
  for (bool silence : {true, false}) {
    const auto rev = r.revision();
    Mouse m{r.g, r.at(Z::Rest, silence ? 1 : 3, .5f)};
    auto last = r.at(Z::Rest, silence ? 3 : 1, .5f);
    m.press();
    m.drag(last);
    T5_CHECK(r.revision() == rev && r.p.snapshotState().tensor.memories[0] == pack(pat));
    m.release(last);
    for (int n = 1; n <= 3; ++n)
      pat.steps[n] = static_cast<std::uint8_t>((pat.steps[n] & 127) | (silence ? 0 : 128));
    r.block();
    T5_CHECK(r.revision() == rev + 2 && r.exact(pat));
    if (silence) {
      // Liaison toujours mémorisée, mais désormais inapplicable. On peut
      // l'enlever. La remettre ou l'ajouter entre deux silences est interdit.
      T5_CHECK(pat.articulation[0].tie && !tensor::tieAdjacent(r.g.pattern(), 0));
      T5_CHECK(tie(0, false) && tie(0, true) && tie(1, true));
    }
  }
  T5_CHECK(tie(0, false));
  for (int i = 0; i < 4; ++i) {
    T5_CHECK(r.press(Cmd::LengthMinus));
    --pat.length;
    r.block();
    T5_CHECK(r.exact(pat));
  }
  T5_CHECK(tensor::tieAdjacent(r.g.pattern(), 0) && tie(0, false) && tie(0, false) && tie(1, true));
  auto* policy = dynamic_cast<MicroChoice*>(&r.view.control(Id::TensorMusicalPolicy));
  T5_CHECK(policy && policy->index() == 0 && policy->fullOption() == "Legacy");
  for (const int mode : {1, 0}) {
    const auto rev = r.revision();
    policy->userSet(static_cast<float>(mode));
    r.block();
    T5_CHECK(policy->index() == mode && policy->fullOption() == (mode ? "Logical V1" : "Legacy"));
    T5_CHECK(TensorTestAccess::bridge(r.p.engine()).sequencer().policy() == static_cast<tensor::MusicalPolicy>(mode));
    T5_CHECK(r.p.parameters().base(idx(Id::TensorMusicalPolicy)) == mode && r.revision() == rev + 2 && r.exact(pat));
  }
  return true;
}

// Valeurs attendues exprimées directement en pourcentage de la source
// avant niveau et avant coupure. Le banc n'appelle pas curvePercent.
int percent(double x, bool bi) {
  return static_cast<int>(std::lround(100. * (bi ? 2. * x - 1. : x)));
}

bool miniature(Rig& r, const Pattern& pat) {
  const auto saved = r.p.snapshotState();
  const auto revision = r.revision();
  const int selected = r.g.selection(), curve = r.g.curve();
  for (int i = 0; i < 4; ++i) {
    const auto box = r.g.box(minis[i]);
    T5_CHECK(!box.isEmpty() && r.g.getLocalBounds().contains(box));
    for (int col = 0; col < 32; ++col) {
      auto a = r.g.cell(Z::Draw, col), b = r.g.cell(minis[i], col);
      T5_CHECK(a.getX() == b.getX() && a.getWidth() == b.getWidth() && box.contains(b));
    }
    Mouse m{r.g, r.at(minis[i], 0, .25f)};
    const Pt end = r.at(minis[i], 31, .75f);
    m.press();
    m.drag(end);
    T5_CHECK(!r.g.pending() && pack(r.g.pattern()) == pack(pat));
    m.release(end);
    const auto raw = pat.curves[i].original[selected];
    const bool bi = saved.params.flag(polarities[i]);
    T5_CHECK(r.g.valueAtSelection(i) == percent(raw / 65535., bi));
  }
  T5_CHECK(r.revision() == revision && r.p.snapshotState() == saved);
  T5_CHECK(r.g.selection() == selected && r.g.curve() == curve && r.exact(pat));
  return true;
}

bool cvMatrix() {
  Rig r("grid-cv");
  int cases = 0;
  for (int i = 0; i < 4; ++i)
    for (int first : {0, 32})
      for (bool linear : {false, true})
        for (bool bi : {false, true}) {
          auto pat = fixture();
          auto& lane = pat.curves[i];
          lane.linear = linear;
          auto saved = r.p.snapshotState();
          saved.tensor.memories[0] = pack(pat);
          saved.params[polarities[i]] = bi ? 1.f : 0.f;
          T5_CHECK(r.restore(saved) && r.page(first) && r.hit(cvs[i]));
          T5_CHECK(r.g.curve() == i && r.g.pattern().curves[i].linear == linear && r.g.bipolar(i) == bi);
          const auto rev = r.revision();
          tensor::PatternStroke ref;
          ref.beginCurve(0, first, i, 0.f, 1.f, .5f, .25f, bi ? 3.f / 215 : 1.f / 256);
          ref.add(31.5f, .75f);
          T5_CHECK(ref.apply(pat));
          T5_CHECK(lane.original[first] == 49151 && lane.original[first + 31] == 16384);
          // Diagonale de 32 colonnes : calcul rationnel indépendant du tracé natif.
          // La valeur avant accrochage est 3/4 - n/62, soit (93 - 2n)/124.
          T5_CHECK(tensor::curveZeroSnap == 1.f / 256 && tensor::curveBipolarZeroSnap == 3.f / 215);
          const auto snapped = [bi](int n) {
            return std::abs(31 - 2 * n) * (bi ? 215 : 256) < 124 * (bi ? 3 : 1);
          };
          for (int n = 0; n < 32; ++n) {
            const int expected = snapped(n) ? 32768 : ((93 - 2 * n) * 65535 + 62) / 124;
            const int current = lane.original[first + n];
            T5_CHECK(current == expected);
            if (n == 0) continue;
            const int previous = lane.original[first + n - 1];
            if (bi && snapped(n - 1) && snapped(n))
              T5_CHECK(previous == 32768 && current == 32768);
            else
              T5_CHECK(current < previous);
          }
          Mouse m{r.g, r.at(Z::Draw, 0, .25f)};
          const auto last = r.at(Z::Draw, 31, .75f);
          m.press();
          m.drag(last);
          T5_CHECK(r.g.pending() && pack(r.g.pattern()) == pack(pat) && r.revision() == rev);
          T5_CHECK(r.p.snapshotState() == saved);
          m.release(last);
          r.block();
          T5_CHECK(r.revision() == rev + 2 && r.exact(pat));

          // Taper au centre et des deux côtés, à l'intérieur de chaque
          // bande et en dehors. Atteindre les bornes par sortie verticale.
          constexpr float ys[] = {-.25f, 1.25f, .5f, .5f - 1.f / 512, .5f + 1.f / 512,
                                  .5f - 1.f / 128, .5f + 1.f / 128, .5f - 1.f / 64, .5f + 1.f / 64};
          constexpr int uni[] = {65535,0,32768,32768,32768,33279,32256,33791,31744};
          constexpr int bipolar[] = {65535,0,32768,32768,32768,32768,32768,33791,31744};
          for (int col = 0; col < 9; ++col) {
            const auto pt = r.at(Z::Draw, col, ys[col]);
            if (col < 2) {
              Mouse b{r.g, r.at(Z::Draw, col, .5f)};
              b.press();
              b.drag(pt);
              b.release(pt);
            } else {
              T5_CHECK(click(r.g, pt));
            }
            lane.original[first + col] = static_cast<std::uint16_t>(bi ? bipolar[col] : uni[col]);
            r.block();
            T5_CHECK(r.g.selection() == first + col && r.exact(pat));
            if (col == 2) T5_CHECK(r.g.valueAtSelection(i) == (bi ? 0 : 50));
          }
          T5_CHECK(r.hit(Z::Numbers, 6) && miniature(r, pat));
          saved.tensor.memories[0] = pack(pat);
          T5_CHECK(r.p.snapshotState() == saved && r.hit(Z::Keys) && r.g.curve() == -1);
          ++cases;
        }
  T5_CHECK(cases == 32);
  return true;
}

bool historical() {
  Rig r("grid-cd-only");
  for (int size : {0, int(tensor::legacySize), int(tensor::b2Size), int(tensor::b3Size)}) {
    auto legacy = pack(fixture()).pattern.substr(0, static_cast<std::size_t>(size));
    if (size) legacy[1] = size == int(tensor::legacySize) ? '1' : size == int(tensor::b2Size) ? '2' : '3';
    for (int i : {2, 3}) {
      auto song = r.p.snapshotState();
      auto& memory = song.tensor.memories[0];
      memory = {legacy, {}};
      Pattern pat;
      T5_CHECK(memory.decode(pat) && r.restore(song) && r.page(32) && r.hit(cvs[i]));
      T5_CHECK(click(r.g, r.at(Z::Draw, 31, .25f)));
      r.block();
      pat.curves[i].original[63] = 49151;
      memory.curvesCD = pack(pat).curvesCD;
      T5_CHECK(pack(r.g.pattern()) == pack(pat) && r.p.snapshotState() == song);
      T5_CHECK(r.p.undo() && r.p.snapshotState().tensor.memories[0].curvesCD.empty());
      T5_CHECK(r.p.redo() && r.p.snapshotState() == song);
    }
  }
  return true;
}

bool noObservation(const Rig& r) {
  T5_CHECK(r.g.head() < 0);
  for (int i = 0; i < 4; ++i) {
    T5_CHECK(r.g.observation(i).step == -1);
    for (int s = 0; s < 64; ++s) T5_CHECK(!r.g.point(i, s, false).valid && !r.g.point(i, s, true).valid);
  }
  return true;
}

bool visits() {
  Rig r("grid-visits");
  auto song = r.p.snapshotState();
  auto pat = fixture();
  pat.length = 4;
  song.tensor.memories[0] = pack(pat);
  song.params[Id::TensorEnabled] = 1;
  song.params[Id::TensorTimingDivision] = 5; // quatre lots par pas
  song.params[Id::TensorTimingSwing] = 75;
  song.params[Id::TensorSwingA] = song.params[Id::TensorSwingC] = 0;
  song.params[Id::TensorCurveDOutput] = 0;
  song.params[Id::TensorCurveDLevel] = 17;
  for (int i = 0; i < 4; ++i) {
    song.params[polarities[i]] = i >= 2 ? 1.f : 0.f;
    song.params[static_cast<Id>(idx(Id::TensorCurveAEnabled) + 6 * i)] = 1;
    song.params[static_cast<Id>(idx(Id::TensorCurveAProbability) + 6 * i)] = 100;
    song.params[static_cast<Id>(idx(Id::TensorCurveADeviation) + 6 * i)] = 65;
  }
  T5_CHECK(r.restore(song) && r.page(0) && r.hit(Z::CvA) && r.hit(Z::Numbers, 2));
  T5_CHECK(noObservation(r) && r.press(Cmd::Run));
  int previousTurns = 0, interpolated = 0, variation = 0;
  bool split = false;
  TensorFrame before;
  for (int n = 0; n < 96; ++n) {
    if (n % 24 == 0) T5_CHECK(r.hit(cvs[n / 24]));
    r.block();
    TensorFrame frame;
    T5_CHECK(r.p.telemetry().tensor.read(frame) && frame.valid && frame.running && frame.sounding && frame.play == 0);
    T5_CHECK(r.g.head() == frame.step && r.g.selection() == 2);
    split |= frame.tracks[0].step != frame.tracks[1].step;
    for (int i = 0; i < 4; ++i) {
      const auto& t = frame.tracks[i];
      const auto obs = r.g.observation(i);
      const bool bi = i >= 2;
      T5_CHECK(t.valid && t.memory == 0 && obs.step == t.step && obs.bipolar == bi);
      T5_CHECK(obs.original == percent(t.original, bi) && obs.generated == percent(t.generated, bi));
      T5_CHECK(r.g.valueAtSelection(i) == percent(pat.curves[i].value(2), bi));
      if (obs.generated != obs.original) variation |= 1 << i;
      const auto& previous = before.tracks[i];
      if (previous.valid && previous.event == t.event && previous.original != t.original) interpolated |= 1 << i;
      for (int step = 0; step < 32; ++step) {
        for (const bool old : {false, true}) {
          const auto turn = t.turn - (old ? 1u : 0u);
          const auto& visited = t.points[turn & 1][step];
          const auto displayed = r.g.point(i, step, old);
          const bool seen = turn > 0 && visited.epoch == frame.epoch && visited.turn == turn;
          T5_CHECK(displayed.valid == seen);
          if (!seen) continue;
          T5_CHECK(displayed.bipolar == bi && displayed.generated == visited.generated);
          if (old) previousTurns |= 1 << i;
        }
      }
    }
    before = frame;
  }
  T5_CHECK(split && interpolated == 10 && variation == 15 && previousTurns == 15);
  for (int n = 0; n < 30; ++n) r.tick();
  T5_CHECK(noObservation(r));
  r.block();
  T5_CHECK(r.g.observation(3).step >= 0);
  T5_CHECK(r.p.selectTensorMemory(1));
  r.view.refreshState();
  T5_CHECK(noObservation(r));
  for (int n = 0; n < 20; ++n) {
    r.block();
    T5_CHECK(r.p.tensorPlaying() == 0 && r.p.tensorEditTarget() == 1 && noObservation(r));
  }
  T5_CHECK(r.p.setTensorFollow(true));
  r.view.refreshState();
  T5_CHECK(noObservation(r)); // révision précédente du même numéro de mémoire
  for (int n = 0; n < 8; ++n) r.block();
  T5_CHECK(r.g.observation(3).step >= 0 && r.g.head() >= 0);
  return true;
}

// Durées brutes indicatives pour E4. Composant entier, premier dessin à froid
// compris. En E6 on mesurera les invalidations dans le véritable éditeur.
bool drawings() {
  for (int width : {1440, 630}) {
    for (bool cv : {false, true}) {
      Rig r("grid-timing");
      r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);
      auto pat = fixture();
      for (int n = 0; n < 64; ++n)
        pat.steps[n] = static_cast<std::uint8_t>((pat.steps[n] & 128) | (48 + (7 * n) % 12));
      T5_CHECK(r.load(pat));
      r.resize(width);
      T5_CHECK(r.hit(cv ? Z::CvA : Z::Keys) && r.g.curve() == (cv ? 0 : -1));
      T5_CHECK(r.press(Cmd::Run));
      const float scale = width == 630 ? 1.5f : 1.f;
      juce::Image image(juce::Image::ARGB, juce::roundToInt(static_cast<float>(r.g.getWidth()) * scale),
                        juce::roundToInt(static_cast<float>(r.g.getHeight()) * scale), true, juce::SoftwareImageType{});
      juce::Graphics paint(image);
      paint.addTransform(juce::AffineTransform::scale(scale));
      std::printf("DESSIN grille %d %s echelle %.1f us", r.g.getWidth(), cv ? "CV-A" : "KEYS", static_cast<double>(scale));
      for (int tick = 0; tick < 31; ++tick) {
        for (int n = 0; n < 16; ++n) r.block();
        T5_CHECK(r.view.readout().running);
        const auto start = std::chrono::steady_clock::now();
        r.g.paintEntireComponent(paint, false);
        const auto elapsed = std::chrono::steady_clock::now() - start;
        std::printf(" %.3f", std::chrono::duration<double, std::micro>(elapsed).count());
      }
      std::printf(" plaques=%d\n", r.g.rebuilds());
    }
  }
  return true;
}

}  // namespace grid
}  // namespace

bool pageTest() {
  T5_CHECK(grid::pages());
  T5_CHECK(grid::follow());
  return true;
}

bool strokeTest() {
  T5_CHECK(grid::vectors());
  T5_CHECK(grid::cancellations());
  T5_CHECK(grid::frozen());
  return true;
}

bool gateTest() {
  T5_CHECK(grid::histogram());
  T5_CHECK(grid::rhythm());
  return true;
}

bool cvTest() {
  T5_CHECK(grid::cvMatrix());
  T5_CHECK(grid::historical());
  T5_CHECK(grid::visits());
  T5_CHECK(grid::drawings());
  return true;
}
}  // namespace t5

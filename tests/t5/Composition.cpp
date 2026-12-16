// T5. Exercices sur les commandes montées dans la vue, avant activation de la barre.
#include "Support.h"
#include "support/TensorTestAccess.h"
#include "ui/TensorView.h"
#include "ui/MicroChoice.h"
#include "tensor/CompositionDispatch.h"
#include <algorithm>
#include <filesystem>

namespace t5 {
namespace generation {
using namespace sbd;
using namespace sbd::ui;
using Id = ParamId;
using Domain = tensor::RandomDomain;

struct GenerationHead final : juce::AudioPlayHead {
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo t;
    t.setTimeInSamples(0);
    t.setIsPlaying(false);
    t.setBpm(60. * 48000 / 4096);
    t.setPpqPosition(0.);
    t.setPpqPositionOfLastBarStart(0.);
    t.setTimeSignature(TimeSignature{4, 4});
    return t;
  }
};

struct Generation {
  GenerationHead head;
  std::unique_ptr<SubdestrucktProcessor> owner;
  SubdestrucktProcessor& p;
  UiContext ctx;
  TensorView view;
  tensor::Pattern pattern;
  explicit Generation(const char* workspace)
      : owner(std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / workspace).string())),
        p(*owner), ctx{p, {}}, view(ctx) {
    p.setPlayHead(&head);
    p.prepareToPlay(48000, 64);
    view.setSize(1440, view.minimumHeightFor(1440));
    view.setVisible(true);
    ctx.watch.poll(p.telemetry());
    pattern.length = 4;
    for (int n = 0; n < 4; ++n) {
      pattern.steps[n] = static_cast<std::uint8_t>(128 + 54 + n);
      for (int i = 0; i < 4; ++i)
        pattern.curves[i].original[n] = static_cast<std::uint16_t>(7000 + i * 4101 + n * 5051);
    }
  }

  bool init() {
    auto state = p.snapshotState();
    state.params[Id::TensorEnabled] = 1;
    ModRoute route;
    route.source = ModSource::TensorA;
    route.dest = Id::WtX;
    route.depth = .25f;
    T5_CHECK(modAdd(state.mod, route).ok);
    const auto text = encodeState(state, "T5");
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    T5_CHECK(p.snapshotState() == state);
    T5_CHECK(p.editTensor(p.beginTensorEdit(), pattern).changed());
    view.refreshState();
    block();
    return true;
  }
  void block() {
    juce::AudioBuffer<float> audio(2, 64);
    audio.clear();
    juce::MidiBuffer midi;
    p.processBlock(audio, midi);
    p.serviceMessageThread();
    ctx.watch.poll(p.telemetry());
    view.tick();
  }
  bool set(Id id, int value) {
    auto& c = view.control(id);
    auto* control = asBound(&c);
    T5_CHECK(control && control->boundId() == id && c.isVisible() && c.isEnabled());
    auto expected = p.snapshotState();
    const auto was = expected.params.choice(id);
    const auto rev = p.engine().tensorRevision();
    expected.params[id] = static_cast<float>(value);
    control->userSet(static_cast<float>(value));
    block();
    T5_CHECK(juce::roundToInt(control->shownBase()) == value && p.snapshotState() == expected);
    T5_CHECK(p.engine().tensorRevision() == rev + (was == value ? 0 : 2));
    return true;
  }
  bool click(juce::Component& target, juce::Rectangle<int> r) {
    T5_CHECK(target.isVisible() && target.isEnabled() && !r.isEmpty() && target.getLocalBounds().contains(r));
    const auto pos = r.toFloat().getCentre();
    const auto now = juce::Time::getCurrentTime();
    const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), pos,
                             juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),
                             0, 0, 0, 0, 0, &target, &target, now, pos, now, 1, false);
    target.mouseDown(e);
    target.mouseUp(e);
    return true;
  }
  bool select(TensorTrackChoice& c, int i) {
    T5_CHECK(click(c, c.keyBox(i)));
    block();
    return c.selected() == i;
  }
  bool command(TensorCommand id) {
    auto& c = view.button(id);
    return click(c, c.getLocalBounds());
  }
};

static bool resetSeries(bool locked) {
  Generation r(locked ? "locked" : "evolving");
  T5_CHECK(r.init() && r.set(Id::TensorMutationEnabled, 1) && r.set(Id::TensorMutationRange, 4));
  T5_CHECK(r.set(Id::TensorMutationProbability, 100) && r.set(Id::TensorSeedMode, locked ? 0 : 1));
  T5_CHECK(r.set(Id::TensorMasterSeedHi, 35243) && r.set(Id::TensorMasterSeedLo, 52719));
  T5_CHECK(r.view.seedText() == "0x89ABCDEF");
  const auto saved = r.p.snapshotState();
  const auto& bridge = TensorTestAccess::bridge(r.p.engine());
  auto& actual = bridge.sequencer();
  tensor::Sequencer reference(48000);
  reference.patterns[0] = r.pattern;
  reference.setGeneration(0x89abcdefu, locked);
  reference.setMutation({true, 100, 4});
  tensor::Transport t;
  t.hostPattern = true;
  t.tempo = 60. * 48000 / 4096;
  auto advance = [&](bool start, bool reset) {
    const auto out = reference.render(t, start, reset);
    r.block();
    T5_CHECK(actual.random().count(Domain::Pitch) == reference.random().count(Domain::Pitch));
    T5_CHECK(bridge.output().gate == out.gate && bridge.output().pitch == out.pitch);
    return true;
  };
  T5_CHECK(r.command(TensorCommand::Run));
  for (int i = 0; i < 96; ++i) T5_CHECK(advance(i == 0, false));
  const auto count = actual.random().count(Domain::Pitch);
  T5_CHECK(count > 0 && actual.random().seed() == 0x89abcdefu);
  T5_CHECK(r.command(TensorCommand::Reset));
  T5_CHECK(advance(false, true));
  T5_CHECK(actual.random().count(Domain::Pitch) == (locked ? 0 : count));
  for (int i = 0; i < 32; ++i) T5_CHECK(advance(false, false));
  T5_CHECK(actual.random().count(Domain::Pitch) > (locked ? 0 : count));
  T5_CHECK(saved == r.p.snapshotState());
  return true;
}

static bool scales() {
  Generation r("generation-keys");
  T5_CHECK(r.init());
  const auto saved = r.p.snapshotState().tensor;
  T5_CHECK(r.set(Id::TensorMutationEnabled, 1));
  for (const int v : {0, 12, 0}) T5_CHECK(r.set(Id::TensorMutationRange, v));
  for (const int v : {0, 100, 0}) T5_CHECK(r.set(Id::TensorMutationProbability, v));
  for (int root = 0; root < 12; ++root) {
    T5_CHECK(r.set(Id::TensorMutationRoot, root));
    for (int scale = 0; scale < 15; ++scale) {
      T5_CHECK(r.set(Id::TensorMutationScale, scale));
      const auto m = tensorSettings(r.p.snapshotState().params).mutation;
      T5_CHECK(m.enabled && m.valid() && m.root == root && static_cast<int>(m.scale) == scale);
      for (int i = 0; i < 12; ++i) {
        const auto key = 48 + i;
        const bool present = tensor::degreeNote(tensor::nearestDegree(key, m), m) == key;
        T5_CHECK(r.view.scaleKey(i) == present);
      }
      T5_CHECK(saved == r.p.snapshotState().tensor);
    }
  }
  return true;
}

static bool panels() {
  Generation r("drift-panel");
  T5_CHECK(r.init());
  auto& v = r.view;
  auto& grid = v.grid();
  using Z = TensorGrid::Zone;
  const char* names[] = {"0.5","1","2","4","8","16","32","64","128"};
  for (int g = 0; g < 5; ++g) {
    const auto start = v.tracks().selected();
    T5_CHECK(r.click(grid, grid.box(static_cast<Z>(g))) && grid.curve() == g - 1 && v.tracks().selected() == start);
    for (int i = 0; i < 4; ++i) {
      auto state = r.p.snapshotState();
      T5_CHECK(r.select(v.tracks(), i) && grid.curve() == g - 1 && r.p.snapshotState() == state);
      const auto id = [i](Id base) { return static_cast<Id>(idx(base) + 6 * i); };
      const auto output = static_cast<Id>(idx(Id::TensorCurveAOutput) + i);
      for (int j = 0; j < 24; ++j)
        T5_CHECK(v.control(static_cast<Id>(idx(Id::TensorCurveAEnabled) + j)).isVisible() == (j / 6 == i));
      T5_CHECK(r.set(id(Id::TensorCurveAEnabled), (g + 1) % 2));
      T5_CHECK(r.set(id(Id::TensorCurveAProbability), g * 25));
      T5_CHECK(r.set(id(Id::TensorCurveADeviation), 100 - g * 25));
      T5_CHECK(r.set(id(Id::TensorCurveAPolarity), (g + 1) % 2));
      T5_CHECK(grid.bipolar(i) == (g % 2 == 0));
      T5_CHECK(r.set(id(Id::TensorCurveALevel), 11 + i + g));
      T5_CHECK(r.set(output, 0) && r.set(output, 1));
      T5_CHECK(r.p.snapshotState().params.choice(id(Id::TensorCurveALevel)) == 11 + i + g);
      const auto speed = id(Id::TensorCurveASpeed);
      auto* menu = dynamic_cast<MicroChoice*>(&v.control(speed));
      for (int j = 0; j < 9; ++j) {
        T5_CHECK(r.set(speed, j) && menu && menu->fullOption() == names[j]);
        T5_CHECK(tensorSettings(r.p.snapshotState().params).curves[i].speed == j);
      }
      T5_CHECK(state.tensor == r.p.snapshotState().tensor && grid.curve() == g - 1);
    }
  }
  for (int i = 0; i < 4; ++i) {
    T5_CHECK(r.select(v.tracks(), i));
    T5_CHECK(r.select(v.mode(), 1) && grid.pattern().curves[i].linear);
    T5_CHECK(r.p.selectTensorMemory(1));
    v.refreshState();
    r.block();
    T5_CHECK(!grid.pattern().curves[i].linear && v.mode().selected() == 0);
    T5_CHECK(r.p.selectTensorMemory(0));
    v.refreshState();
    r.block();
    T5_CHECK(grid.pattern().curves[i].linear && v.mode().selected() == 1);
  }
  return true;
}

static bool progress() {
  Generation r("drift-off");
  T5_CHECK(r.init());
  tensor::Sequencer reference(48000);
  reference.patterns[0] = r.pattern;
  reference.setGeneration(1, true);
  tensor::Transport t;
  t.hostPattern = true;
  t.tempo = 60. * 48000 / 4096;
  for (int i = 0; i < 4; ++i) {
    T5_CHECK(r.select(r.view.tracks(), i));
    const auto id = [i](Id base) { return static_cast<Id>(idx(base) + 6 * i); };
    T5_CHECK(r.set(id(Id::TensorCurveAEnabled), 1) && r.set(id(Id::TensorCurveAProbability), 100));
    T5_CHECK(r.set(id(Id::TensorCurveADeviation), 83) && r.set(id(Id::TensorCurveASpeed), 3));
    T5_CHECK(r.set(id(Id::TensorCurveAPolarity), i % 2) && r.set(id(Id::TensorCurveALevel), 71));
    T5_CHECK(r.set(static_cast<Id>(idx(Id::TensorCurveAOutput) + i), 0));
    reference.setCurveGeneration(i, {true, 100, 83, 3, i % 2 != 0, 71});
  }
  const auto& e = r.p.engine();
  const auto& bridge = TensorTestAccess::bridge(e);
  const auto saved = r.p.snapshotState();
  T5_CHECK(r.command(TensorCommand::Run));
  int nonZero = 0;
  for (int n = 0; n < 160; ++n) {
    const auto out = reference.render(t, n == 0, false);
    r.block();
    TensorFrame frame;
    T5_CHECK(r.p.telemetry().tensor.read(frame, 0) && frame.valid && frame.running);
    for (int i = 0; i < 4; ++i) {
      const auto& obs = reference.curveObservation(i);
      const auto& track = frame.tracks[i];
      T5_CHECK(track.valid && track.step == obs.step && track.event == obs.event && track.memory == obs.memory);
      T5_CHECK(track.generated == obs.generated && track.original == obs.original);
      const auto d = tensor::curveDomain(i);
      T5_CHECK(bridge.sequencer().random().count(d) == reference.random().count(d));
      if (out.curves[i] != 0 && reference.random().count(d)) nonZero |= 1 << i;
      const auto source = static_cast<ModSource>(static_cast<int>(ModSource::TensorA) + i);
      T5_CHECK(e.testSource(source) == 0 && bridge.output().curves[i] == 0);
    }
  }
  T5_CHECK(nonZero == 15 && saved == r.p.snapshotState());
  return true;
}
}  // namespace generation

bool pitchTest() {
  T5_CHECK(generation::scales());
  T5_CHECK(generation::resetSeries(true));
  T5_CHECK(generation::resetSeries(false));
  return true;
}
bool driftTest() {
  T5_CHECK(generation::panels());
  T5_CHECK(generation::progress());
  return true;
}
}  // namespace t5

namespace t5 {
namespace {
namespace composeChecks {
using namespace sbd;
using namespace sbd::ui;
using Z = TensorCompose::Zone;
using Id = ParamId;
using Pt = juce::Point<float>;
using K = juce::KeyPress;
using M = juce::ModifierKeys;
constexpr Z scopes[]{Z::All, Z::Keys, Z::Gate, Z::CvA, Z::CvB, Z::CvC, Z::CvD};
constexpr std::uint32_t seed = 0x12345678u;

// Entrée et témoins BETA-05 C-A1, C-A2 de T3-RNG. Les 48 pas masqués
// restent des sentinelles, tout comme les quinze mémoires hors édition.
tensor::Pattern fixture(unsigned salt) {
  tensor::Pattern pattern;
  pattern.length = salt ? 64 : 16;
  for (int i = 0; i < 64; ++i) {
    pattern.steps[i] = static_cast<std::uint8_t>((i % 3 ? 128 : 0) | (40 + (5 * i + salt) % 40));
    pattern.articulation[i] = {static_cast<std::uint8_t>(1 + i), static_cast<std::uint8_t>(1 + (17 * i) % 99),
                               i % 4 == 1, static_cast<std::uint8_t>((13 * i) % 101)};
    for (int c = 0; c < 4; ++c)
      pattern.curves[c].original[i] = static_cast<std::uint16_t>(i * 2654435761u + c * 977u + salt);
  }
  pattern.curves[1].linear = pattern.curves[3].linear = true;
  return pattern;
}

TensorMemory packed(const tensor::Pattern& pattern) {
  char b[tensor::encodedSize + 1], c[tensor::extraCurvesSize + 1];
  tensor::encodePattern(pattern, b);
  tensor::encodeExtraCurves(pattern, c);
  return {b, c};
}

bool vectors(const TensorMemory& m, bool alter, int character) {
  if (alter) {
    auto expected = fixture(0);
    expected.curves[2].original[7] = 27372;
    expected.curves[2].original[8] = 53138;
    expected.curves[2].original[13] = 16088;
    expected.curves[2].original[15] = 9532;
    expected.curves[3].original[2] = 62323;
    expected.curves[3].original[8] = 52564;
    expected.curves[3].original[12] = 47793;
    expected.curves[3].original[13] = 11424;
    T5_CHECK(m.curvesCD == packed(expected).curvesCD);
  } else {
    constexpr std::uint16_t cv[2][2][16]{
      {{65345, 61028, 55362, 11081, 63669, 34618, 19896, 16560, 35516, 14687, 29298, 5102, 29710, 6598, 8516, 65114},
       {64208, 60691, 45708, 35298, 43259, 38200, 22743, 22133, 25570, 23547, 19596, 17303, 17780, 12856, 22186, 51022}},
      {{5938, 18178, 51231, 25499, 27778, 15042, 60251, 37255, 13290, 11951, 15600, 41415, 42608, 61726, 54568, 7766},
       {9455, 23381, 36535, 32502, 24024, 29528, 43200, 37013, 18947, 13198, 21142, 35260, 47089, 55157, 44657, 19010}}};
    tensor::Pattern actual;
    T5_CHECK(m.decode(actual));
    for (int c = 0; c < 2; ++c)
      T5_CHECK(std::equal(cv[c][character], cv[c][character] + 16, actual.curves[c + 2].original));
  }
  return true;
}

struct Mouse {
  juce::Component& target;
  Pt start;
  int flags = 0;
  juce::MouseEvent event(Pt pos, bool down) const {
    const auto now = juce::Time::getCurrentTime();
    return {juce::Desktop::getInstance().getMainMouseSource(), pos, M(flags | (down ? M::leftButtonModifier : 0)),
            0, 0, 0, 0, 0, &target, &target, now, start, now, 1, pos != start};
  }
  void press() { target.mouseDown(event(start, true)); }
  void drag(Pt pt) { target.mouseDrag(event(pt, true)); }
  void up(Pt pt) { target.mouseUp(event(pt, false)); }
};

struct Rig : generation::Generation {
  explicit Rig(const char* workspace) : Generation(workspace), panel(view.compose()), base(p.snapshotState()) {
    base.params[Id::TensorMasterSeedHi] = 0x1234;
    base.params[Id::TensorMasterSeedLo] = 0x5678;
    for (unsigned i = 0; i < 16; ++i) base.tensor.memories[i] = packed(fixture(i + 1));
    base.tensor.compositionState = "010000000000000029";
    base.tensor.editFollow = false;
    base.tensor.alterScope = 0;
  }
  TensorCompose& panel;
  PluginState base;
  PluginState song(int target) const {
    auto s = base;
    s.tensor.editMemory = target;
    s.tensor.memories[static_cast<std::size_t>(target)] = packed(fixture(0));
    return s;
  }
  bool hit(Z z, int flags = 0) {
    auto& c = panel.control(z);
    T5_CHECK(c.isVisible() && c.isEnabled() && !c.getBounds().isEmpty());
    Mouse m{c, c.getLocalBounds().toFloat().getCentre(), flags};
    m.press();
    m.up(m.start);
    T5_CHECK(!panel.pending());
    return true;
  }
  bool load(const PluginState& s, bool alter) {
    const auto text = encodeState(s, "T5");
    const auto revision = p.engine().tensorRevision();
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    view.refreshState();
    block();
    T5_CHECK(panel.target() == s.tensor.editMemory && hit(alter ? Z::Alter : Z::Random));
    T5_CHECK(p.engine().tensorRevision() == revision + 2 && p.snapshotState() == s);
    T5_CHECK(panel.altering() == alter && !p.canUndo() && !p.canRedo());
    const int t = s.tensor.editMemory;
    const auto action = juce::String(alter ? "ALTER " : "RANDOM ") + (t < 8 ? "A" : "B") + juce::String(t % 8 + 1);
    T5_CHECK(panel.control(Z::Execute).getTitle() == action);
    return true;
  }
  bool draw(bool alter, std::uint64_t beforeCounter) {
    // Référence indépendante du processeur et de son adaptateur de composition.
    auto expected = p.snapshotState();
    auto& t = expected.tensor;
    auto& memory = t.memories[static_cast<std::size_t>(t.editMemory)];
    const auto index = static_cast<tensor::CompositionScope>(alter ? t.alterScope : t.randomScope);
    const auto character = static_cast<tensor::CurveCharacter>(t.curveCharacter);
    const tensor::CompositionState initial{beforeCounter, 1};
    tensor::CompositionState next{};
    tensor::Pattern original, candidate;
    tensor::RandomV3Config config;
    T5_CHECK(memory.decode(original) && tensor::decodeRandomV3Config(t.randomV3Config.data(), t.randomV3Config.size(), config));
    std::uint64_t derived = 0;
    if (alter) {
      const auto& av = t.alterGenerationVersion;
      T5_CHECK(tensor::composeAlter(tensor::alterEngine(av.data(), av.size()), original, memory.pattern.size(),
          seed, initial, config, index, static_cast<tensor::AlterMode>(t.alterMode), character,
          static_cast<unsigned>(t.alterAmount), candidate, next) == tensor::AlterResult::Changed);
    } else {
      const auto& rv = t.randomGenerationVersion;
      tensor::CompositionOperation op{};
      T5_CHECK(tensor::prepareComposition(seed, initial, op) == tensor::CompositionResult::Ready);
      derived = op.derived;
      if (beforeCounter == 41) T5_CHECK(derived == UINT64_C(0x1cca65d7809a6e0a));
      T5_CHECK(tensor::composeRandom(tensor::randomEngine(rv.data(), rv.size()), original, derived,
                                     config, index, character, candidate));
      next = op.next;
    }
    T5_CHECK(next.version == 1 && next.counter == beforeCounter + 1);
    char counter[tensor::compositionStateSize + 1];
    tensor::encodeComposition(next, counter);
    t.compositionState = counter;
    memory = packed(candidate);  // toutes les entrées de ces séries sont B5 + C1
    const auto revision = p.engine().tensorRevision();
    T5_CHECK(hit(Z::Execute) && panel.result().changed() && panel.result().derived == derived);
    T5_CHECK(p.snapshotState() == expected && p.engine().tensorRevision() == revision + 2 && p.canUndo());
    return true;
  }
  bool refuse(const PluginState& s, bool alter, TensorStatus status) {
    T5_CHECK(load(s, alter));
    const auto revision = p.engine().tensorRevision();
    T5_CHECK(hit(Z::Execute) && panel.result().status == status);
    T5_CHECK(!p.canUndo() && !p.canRedo() && p.snapshotState() == s && p.engine().tensorRevision() == revision);
    return true;
  }
};

bool matrix(Rig& r) {
  auto& c = r.panel;
  for (int action = 0; action < 3; ++action) {
    const bool alter = action != 0, free = action == 2;
    for (int i = 0; i < 7; ++i) {
      auto s = r.song(11);
      s.tensor.alterAmount = 100;
      T5_CHECK(r.load(s, alter));
      if (alter) T5_CHECK(r.hit(free ? Z::Free : Z::Musical));
      T5_CHECK(r.hit(scopes[i]) && c.scope() == i && c.scopeCount() == 7);
      const bool keys = i < 2, gates = i == 0 || i == 2;
      for (auto z : {Z::Range, Z::LowMinus, Z::LowPlus, Z::HighMinus, Z::HighPlus})
        T5_CHECK(c.effective(z) == keys);
      T5_CHECK(c.effective(Z::Root) == (keys && !free) && c.effective(Z::Scale) == (keys && !free));
      T5_CHECK(c.effective(Z::Curve) == (i == 0 || i >= 3));
      for (auto z : {Z::Musical, Z::Free, Z::Amount}) {
        T5_CHECK(c.control(z).isVisible() == alter);
        T5_CHECK(c.effective(z) == (alter && (i < 3 || z == Z::Amount)));
      }
      for (auto z : {Z::Density, Z::Tie}) {
        T5_CHECK(c.effective(z) == (gates && !free));
        T5_CHECK((c.valueText(z) == "OFF") == (!gates || free));
      }
      const auto prepared = r.p.snapshotState();
      T5_CHECK(prepared.tensor.memories == s.tensor.memories && prepared.tensor.compositionState == s.tensor.compositionState);
      T5_CHECK(prepared.tensor.randomScope == (alter ? 0 : i) && prepared.tensor.alterScope == (alter ? i : 0));
      T5_CHECK(prepared.tensor.alterMode == (free ? 1 : 0) && r.draw(alter, 41));
      const auto actual = r.p.snapshotState();
      tensor::Pattern out;
      T5_CHECK(actual.tensor.memories[11].decode(out));
      const auto before = fixture(0);
      bool pitch = false, gate = false;
      bool cv[4]{};
      for (int n = 0; n < 64; ++n) {
        const auto& a = before.articulation[n];
        const auto& b = out.articulation[n];
        const bool p = (before.steps[n] & 127) != (out.steps[n] & 127);
        const bool g = (before.steps[n] & 128) != (out.steps[n] & 128) || a.level != b.level ||
                       a.probability != b.probability || a.lengthPercent != b.lengthPercent || a.tie != b.tie;
        T5_CHECK(!p || (keys && n < 16));
        T5_CHECK(!g || (gates && n < 16));
        pitch |= p;
        gate |= g;
        for (int lane = 0; lane < 4; ++lane) {
          T5_CHECK(before.curves[lane].linear == out.curves[lane].linear);
          if (before.curves[lane].original[n] == out.curves[lane].original[n]) continue;
          T5_CHECK(n < 16 && (i == 0 || i == lane + 3));
          cv[lane] = true;
        }
      }
      T5_CHECK(out.length == 16 && pitch == keys && gate == gates);
      for (int lane = 0; lane < 4; ++lane) T5_CHECK(cv[lane] == (i == 0 || i == lane + 3));
    }
  }
  return true;
}

bool range(Rig& r) {
  auto& c = r.panel;
  T5_CHECK(r.load(r.song(7), false));
  auto bounds = [&](int lo, int hi) {
    return c.number(Z::LowPlus) == lo && c.number(Z::HighMinus) == hi;
  };
  T5_CHECK(bounds(48, 72) && r.hit(Z::LowMinus) && r.hit(Z::HighPlus) && bounds(47, 73));
  T5_CHECK(r.hit(Z::LowPlus, M::shiftModifier) && r.hit(Z::HighMinus, M::shiftModifier) && bounds(59, 61));
  T5_CHECK(r.hit(Z::LowPlus, M::shiftModifier) && bounds(61, 61));
  const auto joined = r.p.snapshotState();
  const auto revision = r.p.engine().tensorRevision();
  T5_CHECK(r.hit(Z::HighMinus, M::shiftModifier) && r.hit(Z::LowPlus) && bounds(61, 61));
  T5_CHECK(r.p.snapshotState() == joined && r.p.engine().tensorRevision() == revision);
  auto& slider = c.control(Z::Range);
  auto at = [&](int value) { return Pt{7.f + (slider.getWidth() - 14) * value / 127.f, 10.f}; };
  auto drag = [&](int start, int end, int lo, int hi) {
    const auto before = r.p.snapshotState();
    const auto rev = r.p.engine().tensorRevision();
    Mouse mouse{slider, at(start)};
    mouse.press();
    mouse.drag(at(end));
    r.view.tick();
    T5_CHECK(c.pending() && bounds(lo, hi) && r.p.snapshotState() == before);
    mouse.up(at(end));
    T5_CHECK(!c.pending() && bounds(lo, hi) && r.p.engine().tensorRevision() == rev + 2);
    return true;
  };
  T5_CHECK(drag(61, 127, 61, 127) && drag(61, 0, 0, 127));
  T5_CHECK(drag(126, 54, 0, 54) && drag(1, 119, 54, 54));
  T5_CHECK(drag(54, 12, 12, 54) && drag(53, 0, 12, 12));
  T5_CHECK(drag(12, 127, 12, 127) && drag(12, 0, 0, 127));
  T5_CHECK(r.hit(Z::LowMinus, M::shiftModifier) && r.hit(Z::HighPlus, M::shiftModifier) && bounds(0, 127));
  T5_CHECK(r.p.snapshotState().tensor.randomV3Config == "007F00003C14");
  return true;
}

bool prepare(Rig& r) {
  auto& c = r.panel;
  auto s = r.song(4);
  T5_CHECK(r.load(s, false) && r.hit(Z::Keys) && c.choose(Z::Curve, 1));
  T5_CHECK(r.hit(Z::Alter) && r.hit(Z::CvD) && r.hit(Z::Free));
  T5_CHECK(!c.effective(Z::Free) && c.number(Z::Free) == 1 && c.valueText(Z::Curve) == "Smooth");
  T5_CHECK(c.choose(Z::Root, 2) && c.choose(Z::Scale, 1));
  T5_CHECK(r.hit(Z::LowMinus, M::shiftModifier) && r.hit(Z::HighPlus, M::shiftModifier));
  T5_CHECK(c.valueText(Z::Root) == "D" && c.valueText(Z::Scale) == "Dorian");
  T5_CHECK(r.set(Id::TensorMutationRoot, 11) && r.set(Id::TensorMutationScale, 14));
  T5_CHECK(c.number(Z::Root) == 2 && c.number(Z::Scale) == 1);
  T5_CHECK(c.choose(Z::Root, 9) && c.choose(Z::Scale, 11));
  T5_CHECK(c.valueText(Z::Scale) == "Melodic Minor Ascending");
  T5_CHECK(r.p.snapshotState().params.choice(Id::TensorMutationRoot) == 11);
  T5_CHECK(r.p.snapshotState().params.choice(Id::TensorMutationScale) == 14);
  for (const auto z : {Z::Density, Z::Tie, Z::Amount}) {
    auto& knob = c.control(z);
    T5_CHECK(c.choose(z, 0) && !c.choose(z, 101));
    const auto before = r.p.snapshotState();
    Mouse mouse{knob, {32, 20}, M::shiftModifier};
    mouse.press();
    mouse.drag({177, 20});
    T5_CHECK(c.pending() && c.number(z) == 0 && c.valueText(z) != "OFF");
    mouse.drag({44, -200});
    r.view.tick();
    T5_CHECK(c.number(z) == 10 && r.p.snapshotState() == before);
    T5_CHECK(knob.keyPressed(K(K::escapeKey)));
    mouse.up({44, -200});
    T5_CHECK(!c.pending() && c.number(z) == 0 && r.p.snapshotState() == before);
    mouse.flags = 0;
    mouse.press();
    mouse.drag({32, -200});
    T5_CHECK(c.number(z) == 100 && r.p.snapshotState() == before);
    mouse.up({32, -200});
    T5_CHECK(c.number(z) == 100 && (c.valueText(z) == "OFF") == (z != Z::Amount));
    T5_CHECK(knob.keyPressed(K(K::leftKey)) && c.number(z) == 99);
    T5_CHECK(knob.keyPressed(K(K::deleteKey)) && c.number(z) == (z == Z::Amount ? 25 : z == Z::Tie ? 20 : 60));
    for (const auto* input : {"105", "4.5", "88 %"}) {
      const auto saved = r.p.snapshotState();
      T5_CHECK(knob.keyPressed(K(K::returnKey)) && c.pending());
      juce::TextEditor* entry = nullptr;
      for (auto* child : c.getChildren())
        if (auto* field = dynamic_cast<juce::TextEditor*>(child); field && field->isVisible()) entry = field;
      T5_CHECK(entry && entry->onReturnKey);
      entry->setText(input, false);
      r.view.tick();
      T5_CHECK(c.pending() && r.p.snapshotState() == saved);
      entry->onReturnKey();
      T5_CHECK(!c.pending() && !entry->isVisible());
      if (juce::String(input) == "88 %") T5_CHECK(c.number(z) == 88);
      else T5_CHECK(r.p.snapshotState() == saved);
    }
  }
  T5_CHECK(c.choose(Z::Density, 77) && c.choose(Z::Tie, 33) && r.hit(Z::Random));
  T5_CHECK(c.scope() == 1 && c.number(Z::Curve) == 1 && c.number(Z::Density) == 77 && c.number(Z::Tie) == 33);
  T5_CHECK(c.number(Z::LowMinus) == 36 && c.number(Z::HighPlus) == 84);
  T5_CHECK(r.hit(Z::Alter) && c.scope() == 6 && c.number(Z::Free) == 1);
  const auto after = r.p.snapshotState();
  T5_CHECK(after.tensor.randomScope == 1 && after.tensor.alterScope == 6 && after.tensor.alterMode == 1);
  T5_CHECK(after.tensor.randomV3Config == "24540B094D21" && after.tensor.curveCharacter == 1);
  T5_CHECK(after.tensor.memories == s.tensor.memories && after.tensor.compositionState == s.tensor.compositionState);
  return true;
}

bool versions(Rig& r) {
  auto& c = r.panel;
  for (int target = 0; target < 16; ++target) {
    for (bool alter : {false, true}) {
      const auto latest = alter ? 3 : 6;
      for (int version = 1; version <= latest; ++version) {
        auto s = r.song(target);
        (alter ? s.tensor.alterGenerationVersion : s.tensor.randomGenerationVersion) = "0" + std::to_string(version);
        const auto title = alter ? (version == latest ? "ALTER V3" : "ALTER V2")
                                 : (version == latest ? "RANDOM V6" : "RANDOM V5");
        T5_CHECK(r.load(s, alter) && c.label(alter ? Z::Alter : Z::Random) == title);
        T5_CHECK(c.scopeCount() == (version == latest ? 7 : 5));
        for (int i = 0; i < 7; ++i) T5_CHECK(c.control(scopes[i]).isVisible() == (i < c.scopeCount()));
        T5_CHECK(r.draw(alter, 41));
        const auto index = static_cast<std::size_t>(target);
        const auto first = r.p.snapshotState();
        if (version == latest) T5_CHECK(vectors(first.tensor.memories[index], alter, 0));
        else T5_CHECK(first.tensor.memories[index].curvesCD == s.tensor.memories[index].curvesCD);
        T5_CHECK(r.draw(alter, 42));  // opération suivante, sans restauration ni second tirage de prévisualisation
      }
    }
    auto s = r.song(target);
    s.tensor.curveCharacter = 1;
    T5_CHECK(r.load(s, false) && r.draw(false, 41));
    T5_CHECK(vectors(r.p.snapshotState().tensor.memories[static_cast<std::size_t>(target)], false, 1));
  }
  return true;
}

bool refusals(Rig& r) {
  for (bool alter : {false, true}) {
    auto s = r.song(6);
    for (int scope : {5, 6}) {
      s.tensor.randomGenerationVersion = "05";
      s.tensor.alterGenerationVersion = "02";
      s.tensor.randomScope = s.tensor.alterScope = scope;
      T5_CHECK(r.refuse(s, alter, TensorStatus::OutOfScope));
      T5_CHECK(!r.panel.choose(scopes[scope], 0) && r.p.snapshotState() == s);
    }
    s = r.song(6);
    s.tensor.compositionState = "01FFFFFFFFFFFFFFFF";
    T5_CHECK(r.refuse(s, alter, TensorStatus::Exhausted));
    s = r.song(6);
    s.tensor.randomScope = s.tensor.alterScope = 1;
    s.tensor.randomV3Config = "3D3D00003214";
    T5_CHECK(r.refuse(s, alter, alter ? TensorStatus::NoChange : TensorStatus::NoNote));

    // Une version inconnue est arrêtée par le rappel document avant
    // d'atteindre la vue. Vérifier également le refus direct, sans migration.
    const auto valid = r.p.snapshotState();
    const auto rev = r.p.engine().tensorRevision();
    (alter ? s.tensor.alterGenerationVersion : s.tensor.randomGenerationVersion) = "99";
    const auto original = s;
    const auto text = encodeState(s, "T5");
    PluginState rejected;
    std::string error;
    T5_CHECK(!decodeState(text, rejected, error));
    r.p.setStateInformation(text.data(), static_cast<int>(text.size()));
    T5_CHECK(r.p.snapshotState() == valid && r.p.engine().tensorRevision() == rev);
    const auto result = sbd::composeTensor(s.tensor, 6, seed, alter ? TensorAction::Alter : TensorAction::Random);
    T5_CHECK(result.status == TensorStatus::Unsupported && s == original);
  }
  auto s = r.song(11);
  s.tensor.alterAmount = 0;
  T5_CHECK(r.refuse(s, true, TensorStatus::NoChange));

  // Cas T3-RNG limite : le même contenu neutre en V6 impose une
  // réécriture B5 en V5, y compris au second passage déjà canonique.
  s = r.song(11);
  s.tensor.memories[11] = {};
  s.tensor.randomScope = 1;
  s.tensor.randomV3Config = "3C3C00000000";
  T5_CHECK(r.refuse(s, false, TensorStatus::NoChange));
  s.tensor.randomGenerationVersion = "05";
  T5_CHECK(r.load(s, false));
  for (const auto* counter : {"01000000000000002A", "01000000000000002B"}) {
    s.tensor.memories[11].pattern = packed(tensor::Pattern{}).pattern;
    s.tensor.compositionState = counter;
    T5_CHECK(r.hit(Z::Execute) && r.panel.result().changed() && r.p.snapshotState() == s);
  }
  return true;
}
}  // namespace composeChecks
}  // namespace

bool scopeTest() {
  composeChecks::Rig r("t5-scope");
  T5_CHECK(composeChecks::matrix(r) && composeChecks::range(r) && composeChecks::prepare(r));
  return true;
}

bool composeTest() {
  composeChecks::Rig r("t5-compose");
  T5_CHECK(composeChecks::versions(r) && composeChecks::refusals(r));
  return true;
}
}  // namespace t5

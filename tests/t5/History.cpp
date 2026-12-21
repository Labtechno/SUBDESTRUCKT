// T5-UNDO et T5-ISOL. Une chronologie commune sur le processeur réel.
// Les témoins de notification comptent aussi les réécritures à l'identique.
#include "Support.h"
#include "core/TensorComposition.h"
#include "ui/TensorView.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace t5 {
namespace {
namespace history {
using namespace sbd;
using namespace sbd::ui;
using Processor = SubdestrucktProcessor;
using Id = ParamId;
using Cmd = TensorCommand;
using Z = TensorGrid::Zone;
using C = TensorCompose::Zone;
using Pt = juce::Point<float>;
constexpr Id swing = Id::TensorTimingSwing;
static_assert(kNumSoundParams == 735 && kTensorEnd == 782 && kNumParams == 788);

struct Mouse {
  juce::Component& target;
  Pt start;
  juce::Time time = juce::Time::getCurrentTime();
  bool moved = false;
  juce::MouseEvent at(Pt pt, bool down) const {
    return {juce::Desktop::getInstance().getMainMouseSource(), pt,
            juce::ModifierKeys(down ? juce::ModifierKeys::leftButtonModifier : 0),
            0, 0, 0, 0, 0, &target, &target, juce::Time::getCurrentTime(), start, time, 1, moved};
  }
  void press() { target.mouseDown(at(start, true)); }
  void drag(Pt pt) { moved = true; target.mouseDrag(at(pt, true)); }
  void release(Pt pt) { target.mouseUp(at(pt, false)); }
};

bool click(juce::Component& item, juce::Rectangle<int> box) {
  T5_CHECK(item.isVisible() && item.isEnabled() && !box.isEmpty() && item.getLocalBounds().contains(box));
  Mouse m{item, box.toFloat().getCentre()};
  m.press();
  m.release(m.start);
  return true;
}
bool click(juce::Component& item) { return click(item, item.getLocalBounds()); }

struct Host final : juce::AudioPlayHead {
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(false);
    info.setBpm(120);
    info.setTimeInSamples(0);
    info.setPpqPosition(0.);
    info.setPpqPositionOfLastBarStart(0.);
    info.setTimeSignature(TimeSignature{4, 4});
    return info;
  }
};

struct Machine {
  Host host;
  std::unique_ptr<Processor> owner;
  Processor& p;
  explicit Machine(const char* workspace)
      : owner(std::make_unique<Processor>((std::filesystem::current_path() / workspace).string())), p(*owner) {
    p.setPlayHead(&host);
    p.prepareToPlay(48000, 64);
  }
  void block() {
    juce::AudioBuffer<float> audio(2, 64);
    audio.clear();
    juce::MidiBuffer midi;
    p.processBlock(audio, midi);
    p.serviceMessageThread();
  }
  std::string save() {
    juce::MemoryBlock data;
    p.getStateInformation(data);
    return {static_cast<const char*>(data.getData()), data.getSize()};
  }
  bool restore(const std::string& data, const PluginState& expected) {
    const auto revision = p.engine().tensorRevision();
    p.setStateInformation(data.data(), static_cast<int>(data.size()));
    T5_CHECK(p.engine().tensorRevision() == revision + 2 && p.snapshotState() == expected);
    T5_CHECK(!p.canUndo() && !p.canRedo());
    return true;
  }
};

struct Editor {
  Machine& m;
  Processor& p;
  UiContext ctx;
  TensorView view;
  TensorGrid& grid;
  explicit Editor(Machine& machine) : m(machine), p(m.p), ctx{p, {}}, view(ctx), grid(view.grid()) {
    view.setVisible(true);
    view.setSize(1440, view.minimumHeightFor(1440));
    block();
  }
  void block() {
    m.block();
    ctx.watch.poll(p.telemetry());
    view.tick();
  }
  bool move(bool forward) {
    view.cancelGestures();
    T5_CHECK(forward ? p.redo() : p.undo());
    view.refreshState();
    return true;
  }
  bool draw(TensorAction action) {
    auto& compose = view.compose();
    auto expected = p.snapshotState();
    const auto before = p.encodeCurrentState();
    const auto revision = p.engine().tensorRevision();
    T5_CHECK(click(compose.control(action == TensorAction::Random ? C::Random : C::Alter)));
    T5_CHECK(p.encodeCurrentState() == before && p.engine().tensorRevision() == revision);
    const auto result = sbd::composeTensor(expected.tensor, p.tensorEditTarget(), tensorSeed(expected.params), action);
    T5_CHECK(result.changed() && click(compose.control(C::Execute)));
    T5_CHECK(compose.result().changed() && compose.result().derived == result.derived);
    T5_CHECK(p.snapshotState() == expected && p.engine().tensorRevision() == revision + 2);
    return true;
  }
  bool setWord(Id id, int value) {
    auto* word = dynamic_cast<ContinuousControl*>(&view.control(id));
    T5_CHECK(word && word->isValueEditable());
    word->userSet(static_cast<float>(value));
    T5_CHECK(p.parameters().base(idx(id)) == value);
    view.refreshState();
    return true;
  }
};

struct Snapshot {
  PluginState state;
  std::string bytes, label;
  explicit Snapshot(Processor& p) : state(p.snapshotState()), bytes(p.encodeCurrentState()), label(p.undoLabel()) {}
  bool check(Processor& p) const {
    const auto current = p.snapshotState();
    T5_CHECK(current == state && p.encodeCurrentState() == bytes && p.undoLabel() == label);
    const auto memory = state.tensor.editTarget(p.tensorPlaying());
    T5_CHECK(p.tensorEditTarget() == memory);
    // Calculer le prochain tirage sur deux copies sans avancer la session.
    auto witness = state.tensor, actual = current.tensor;
    const auto a = sbd::composeTensor(witness, memory, tensorSeed(state.params), TensorAction::Random);
    const auto b = sbd::composeTensor(actual, memory, tensorSeed(current.params), TensorAction::Random);
    T5_CHECK(a.changed() && b.changed() && a.derived == b.derived && actual == witness);
    return true;
  }
};

// Relâcher le bouton de la souris après Undo ne doit pas publier l'aperçu,
// même si la révision ne permet pas de déceler le déplacement de l'historique.
bool interrupt(Editor& e, const Snapshot& previous) {
  const auto revision = e.p.engine().tensorRevision();
  const Snapshot before(e.p);
  auto& grid = e.grid;
  Mouse stroke{grid, grid.cell(Z::Draw, 4).toFloat().getCentre()};
  const auto end = grid.cell(Z::Draw, 8).toFloat().getCentre().translated(0.f, 42.f);
  const auto note = grid.pattern().steps[4];
  stroke.press();
  stroke.drag(end);
  T5_CHECK(grid.pending() && grid.pattern().steps[4] != note && before.check(e.p));
  T5_CHECK(e.move(false) && !grid.pending() && grid.pattern().steps[4] == note);
  stroke.release(end);
  T5_CHECK(previous.check(e.p) && e.p.engine().tensorRevision() == revision);
  T5_CHECK(e.p.canRedo() && e.p.redoLabel() == before.label);
  return true;
}

bool chronology() {
  Machine m("history-order");
  auto& p = m.p;
  auto song = defaultState();
  song.params[Id::TensorEnabled] = 1;
  song.tensor.alterScope = 6;  // CV D, même si les hauteurs sont toutes au repos
  song.tensor.alterAmount = 100;
  T5_CHECK(m.restore(encodeState(song, "T5"), song));
  Editor e(m);
  auto& view = e.view;
  auto& g = e.grid;
  std::vector<Snapshot> steps;
  steps.emplace_back(p);
  auto remember = [&]() {
    T5_CHECK(p.canUndo() && !p.canRedo() && !p.undoLabel().empty());
    T5_CHECK(p.encodeCurrentState() != steps.back().bytes);
    steps.emplace_back(p);
    return true;
  };

  T5_CHECK(click(g, g.box(Z::Page2)) && g.first() == 32 && click(g, g.box(Z::Page1)) && g.first() == 0);
  T5_CHECK(click(view.button(Cmd::Help)) && view.readout().help && click(view.button(Cmd::Copy)));
  auto& paste = view.button(Cmd::Paste);
  T5_CHECK(paste.beginAction() && !paste.finishAction());
  bool localRun = false;
  for (auto action : {Cmd::Run, Cmd::Reset, Cmd::Resync, Cmd::Run}) {
    if (action == Cmd::Run) localRun = !localRun;
    T5_CHECK(click(view.button(action)));
    e.block();
    T5_CHECK(view.readout().localRun == localRun);
    T5_CHECK(steps.front().check(p) && !p.canUndo() && !p.canRedo());
  }
  auto* x = p.parameters().param(idx(Id::WtX));
  x->beginChangeGesture();
  x->setValueNotifyingHost(.25f);
  x->setValueNotifyingHost(.875f);
  x->endChangeGesture();
  T5_CHECK(remember() && interrupt(e, steps.front()) && !p.canUndo());
  T5_CHECK(e.move(true) && steps.back().check(p));

  Mouse stroke{g, g.cell(Z::Draw, 0).toFloat().getCentre()};
  const auto end = g.cell(Z::Draw, 3).toFloat().getCentre().translated(0.f, -55.f);
  stroke.press();
  stroke.drag(end);
  T5_CHECK(g.pending() && steps.back().check(p));
  stroke.release(end);
  T5_CHECK(!g.pending() && !p.snapshotState().tensor.memories[0].pattern.empty() && remember());
  T5_CHECK(click(view.button(Cmd::Copy)) && steps.back().check(p));
  auto preset = defaultState();
  preset.params[Id::WtLevel] = .25f;
  T5_CHECK(p.applyPresetState(preset, "T5-History") && remember());
  view.refreshState();
  auto& edit = view.button(Cmd::Edit);
  T5_CHECK(edit.beginAction() && edit.finishAction(2) && p.tensorEditTarget() == 1 && remember());
  T5_CHECK(paste.beginAction() && paste.finishAction() && remember());
  T5_CHECK(steps.back().state.tensor.memories[1] == steps.back().state.tensor.memories[0]);

  auto* knob = dynamic_cast<ContinuousControl*>(&view.control(swing));
  T5_CHECK(knob && knob->shownBase() == 0);
  Mouse turn{*knob, knob->knobBox().getCentre()};
  turn.press();
  for (float dy : {-22.f, -180.f, -110.f}) {
    turn.drag(turn.start.translated(0.f, dy));
    T5_CHECK(knob->inGesture() && steps.back().check(p));
  }
  turn.release(turn.start.translated(0.f, -110.f));
  T5_CHECK(!knob->inGesture() && p.parameters().base(idx(swing)) == 50 && remember());
  T5_CHECK(e.setWord(Id::TensorMasterSeedHi, 35243) && remember());
  T5_CHECK(e.setWord(Id::TensorMasterSeedLo, 52719) && remember());
  T5_CHECK(tensorSeed(steps.back().state.params) == 0x89abcdefu);
  T5_CHECK(e.draw(TensorAction::Random) && remember());
  T5_CHECK(e.draw(TensorAction::Alter) && remember());

  for (auto i = steps.size() - 1; i > 0; --i) {
    T5_CHECK(steps[i].check(p) && e.move(false) && steps[i - 1].check(p));
    T5_CHECK(p.canRedo() && p.redoLabel() == steps[i].label);
  }
  T5_CHECK(!p.canUndo());
  for (std::size_t i = 1; i < steps.size(); ++i)
    T5_CHECK(p.redoLabel() == steps[i].label && e.move(true) && steps[i].check(p));
  T5_CHECK(!p.canRedo());
  T5_CHECK(e.move(false) && click(view.button(Cmd::Copy)) && paste.beginAction() && !paste.finishAction());
  T5_CHECK(steps[steps.size() - 2].check(p) && p.canRedo() && p.redoLabel() == steps.back().label);
  T5_CHECK(e.move(true) && steps.back().check(p) && e.move(false));
  T5_CHECK(e.setWord(Id::TensorMasterSeedLo, 9) && !p.canRedo() && !p.redo());
  return true;
}

bool alreadyRestored() {
  Machine m("history-silent");
  auto& p = m.p;
  Editor e(m);
  const Snapshot initial(p);
  auto* knob = dynamic_cast<ContinuousControl*>(&e.view.control(swing));
  T5_CHECK(knob);
  knob->userSet(63);
  T5_CHECK(p.canUndo() && p.parameters().base(idx(swing)) == 63);
  e.view.refreshState();
  // L'hôte a déjà remis la valeur antérieure, sans geste de l'éditeur.
  auto* param = p.parameters().param(idx(swing));
  param->setValueNotifyingHost(param->convertTo0to1(0));
  T5_CHECK(p.encodeCurrentState() == initial.bytes && interrupt(e, initial));
  T5_CHECK(!p.canUndo() && e.move(true) && p.parameters().base(idx(swing)) == 63);
  return true;
}

struct Notifications final : juce::AudioProcessorListener, juce::AudioProcessorParameter::Listener {
  Processor& p;
  std::array<int, kNumParams> writes{};
  int soundGestures = 0, tensorGestures = 0, documents = 0;
  explicit Notifications(Processor& processor) : p(processor) {
    p.addListener(this);
    for (auto* a : p.getParameters()) a->addListener(this);
  }
  ~Notifications() override {
    for (auto* a : p.getParameters()) a->removeListener(this);
    p.removeListener(this);
  }
  void audioProcessorParameterChanged(juce::AudioProcessor*, int, float) override {}
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails& d) override {
    if (d.nonParameterStateChanged) ++documents;
  }
  void parameterValueChanged(int index, float) override { ++writes[static_cast<std::size_t>(index)]; }
  void parameterGestureChanged(int index, bool) override {
    if (soundIndex(index)) ++soundGestures;
    else ++tensorGestures;
  }
  void clear() {
    writes.fill(0);
    documents = soundGestures = tensorGestures = 0;
  }
  bool restored() const {
    return documents == 0 && soundGestures == 0 && tensorGestures == 0 &&
           std::all_of(writes.begin(), writes.end(), [](int n) { return n == 1; });
  }
};

// Les lignes « mod » appartiennent au son, même lorsqu'elles citent tensor.*.
// En revanche aucune des 47 bases ni des mémoires ne peut entrer dans le preset.
bool presetOnly(Processor& p) {
  const auto text = p.encodeCurrentState(StateScope::Preset);
  PluginState parsed;
  std::string error;
  T5_CHECK(text.find("\nscope preset\n") != std::string::npos && text.find("\ntensor_") == std::string::npos);
  T5_CHECK(text.find("\nparam tensor.") == std::string::npos && decodeState(text, parsed, error));
  T5_CHECK(!parsed.hasInstance && !parsed.tensorSection && !parsed.hasTensorData() && parsed.mod == p.currentMod());
  return true;
}

bool tensorEdits(Editor& e, Notifications& n, bool dirty) {
  auto& p = e.p;
  const auto sound = p.snapshotState();
  const auto preset = p.encodeCurrentState(StateScope::Preset);
  const auto name = p.presetName(), identity = p.currentPresetIdentity();
  std::array<float, kNumParams> normalized{};
  for (int i = 0; i < kNumParams; ++i) if (soundIndex(i))
    normalized[static_cast<std::size_t>(i)] = p.parameters().param(i)->getValue();
  n.clear();
  auto check = [&](int publications) {
    const auto now = p.snapshotState();
    T5_CHECK(std::memcmp(now.params.v.data(), sound.params.v.data(), 735 * sizeof(float)) == 0);
    T5_CHECK(std::memcmp(now.params.v.data()+782, sound.params.v.data()+782, 6 * sizeof(float)) == 0);
    for (int i = 0; i < kNumParams; ++i) if (soundIndex(i)) {
      T5_CHECK(p.parameters().param(i)->getValue() == normalized[static_cast<std::size_t>(i)]);
      T5_CHECK(n.writes[static_cast<std::size_t>(i)] == 0);
    }
    T5_CHECK(n.soundGestures == 0 && n.documents == publications);
    T5_CHECK(now.bank == sound.bank && now.bankRaw == sound.bankRaw && p.currentBank() == sound.bank);
    T5_CHECK(now.bankName == sound.bankName && now.bankNx == sound.bankNx && now.bankNy == sound.bankNy);
    T5_CHECK(now.nextRouteId == sound.nextRouteId && now.routes == sound.routes && now.mod == sound.mod);
    T5_CHECK(now.seed == sound.seed && now.streamCounters == sound.streamCounters && now.instance == sound.instance);
    T5_CHECK(p.dirty() == dirty && p.currentPresetIdentity() == identity && p.presetName() == name);
    T5_CHECK(p.encodeCurrentState(StateScope::Preset) == preset && presetOnly(p));
    return true;
  };
  T5_CHECK(check(0) && e.draw(TensorAction::Random) && check(1));
  T5_CHECK(e.draw(TensorAction::Alter) && check(2));
  T5_CHECK(e.move(false) && check(3) && e.move(true) && check(4));
  T5_CHECK(e.setWord(Id::TensorMasterSeedHi, dirty ? 348 : 235) && check(5));
  T5_CHECK(n.writes[idx(Id::TensorMasterSeedHi)] == 1 && n.tensorGestures == 0);
  T5_CHECK(click(e.view.button(Cmd::Reset)));
  e.block();
  T5_CHECK(check(5));
  return true;
}

std::string tensorSection(const std::string& project) {
  const auto start = project.find("\ntensor_begin 2\n");
  return start == std::string::npos ? std::string{} : project.substr(start);
}

std::vector<ModRoute> protectedRoutes(const PluginState& s) {
  std::vector<ModRoute> links;
  for (const auto& route : s.mod.routes) {
    auto fromCurve = [](ModSource id) {
      return id == ModSource::TensorA || id == ModSource::TensorB ||
             id == ModSource::TensorC || id == ModSource::TensorD;
    };
    if (fromCurve(route.source) || fromCurve(route.via)) links.push_back(route);
  }
  return links;
}

bool soundEdits(Editor& e, Notifications& n) {
  auto& p = e.p;
  const auto before = p.snapshotState();
  const auto tensor = tensorSection(p.encodeCurrentState());
  const auto revision = p.engine().tensorRevision();
  const auto links = protectedRoutes(before);
  T5_CHECK(!tensor.empty() && links.size() == 2 && before.bankRaw.size() == 4096);
  n.clear();
  auto check = [&](bool keepLinks = true) {
    const auto current = p.snapshotState();
    T5_CHECK(current.tensor == before.tensor && tensorSection(p.encodeCurrentState()) == tensor);
    T5_CHECK(std::memcmp(current.params.v.data() + 735, before.params.v.data() + 735, 47 * sizeof(float)) == 0);
    T5_CHECK(p.engine().tensorRevision() == revision && n.tensorGestures == 0);
    T5_CHECK(std::all_of(n.writes.begin() + 735, n.writes.begin() + 782, [](int count) { return count == 0; }));
    if (keepLinks) T5_CHECK(protectedRoutes(current) == links);
    return true;
  };

  RandomOptions opt;
  opt.includeLinks = opt.includeWavetable = true;
  opt.linkNetworks.fill(true);
  opt.linkCount = 16;
  for (bool contextual : {false, true}) {
    opt.contextual = contextual;
    for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
      opt.linkMode = mode;
      for (bool mutate : {false, true}) {
        T5_CHECK(mutate ? p.mutate(opt) : p.randomize(opt));
        T5_CHECK(check() && p.dirty() && p.snapshotState().streamCounters != before.streamCounters);
        if (!mutate) T5_CHECK(p.currentBank() != before.bank);
        T5_CHECK(e.move(false) && check() && p.snapshotState() == before);
      }
    }
  }
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    p.evolveStart(opt, mode, 2.f);
    T5_CHECK(p.evolveRunning() && check());
    p.serviceMessageThread();
    e.block();
    T5_CHECK(check());
    p.evolveReset();
    p.serviceMessageThread();
    T5_CHECK(check() && p.evolveCommit() && check());
    p.evolveStop();
    T5_CHECK(!p.evolveRunning() && check());
    T5_CHECK(p.snapshotState().streamCounters[2] > before.streamCounters[2]);
    T5_CHECK(e.move(false) && check() && p.snapshotState() == before);
  }
  T5_CHECK(p.setBank("factory:harmonic") && p.currentBank() == "factory:harmonic" && check());
  p.loadDefaultPreset();
  T5_CHECK(check(false) && p.currentBank() == defaultState().bank && p.currentMod().routes.empty());
  bool loaded = false;
  for (const auto& item : p.presets())
    if (!item.factory && item.name == "T5History") loaded = p.loadPreset(item);
  T5_CHECK(loaded && !p.dirty() && check() && p.currentBank() == before.bank);
  T5_CHECK(p.snapshotState().bankRaw == before.bankRaw && p.currentMod() == before.mod);
  T5_CHECK(std::all_of(n.writes.begin()+782,n.writes.end(),[](int count){return count>0;}));
  T5_CHECK(n.documents > 0 && std::all_of(n.writes.begin(), n.writes.begin() + 735, [](int count) { return count > 0; }));
  return true;
}

bool isolation() {
  Machine a("history-main"), b("history-other");
  auto& p = a.p;
  Notifications n(p), other(b.p);
  auto song = defaultState();
  song.params[Id::TensorEnabled] = 1;
  song.tensor.alterScope = 6;
  song.tensor.alterAmount = 100;
  song.params[swing] = 17;
  ModRoute route;
  route.source = ModSource::TensorA;
  route.dest = Id::WtX;
  route.depth = .25f;
  T5_CHECK(modAdd(song.mod, route).ok);
  route.source = ModSource::Lfo1;
  route.via = ModSource::TensorD;
  route.viaAmount = .5f;
  route.dest = Id::WtLevel;
  T5_CHECK(modAdd(song.mod, route).ok);
  route.source = ModSource::Velocity;
  route.via = ModSource::None;
  route.depth = -.5f;
  T5_CHECK(modAdd(song.mod, route).ok);
  T5_CHECK(a.restore(encodeState(song, "T5"), song) && n.restored());
  T5_CHECK(p.generateBank(WtProcedure::PulseWidth, 2, 1, 123, .5));
  T5_CHECK(p.savePreset("T5History", {}) && !p.dirty() && presetOnly(p));
  const auto untouched = b.save();
  std::string project;
  {
    Editor first(a);
    T5_CHECK(tensorEdits(first, n, false));
    auto* level = p.parameters().param(idx(Id::WtLevel));
    level->setValueNotifyingHost(level->getValue() < .5f ? .75f : .25f);
    T5_CHECK(p.dirty() && tensorEdits(first, n, true));
    T5_CHECK(soundEdits(first, n));
    project = a.save();
    T5_CHECK(click(first.grid, first.grid.box(Z::Page2)) && first.grid.first() == 32);
    T5_CHECK(click(first.grid, first.grid.box(Z::CvD)) && first.grid.curve() == 3);
    T5_CHECK(click(first.view.button(Cmd::Help)) && first.view.readout().help);
    T5_CHECK(click(first.view.compose().control(C::Alter)) && first.view.compose().altering());
    T5_CHECK(click(first.view.button(Cmd::Copy)) && a.save() == project);
    Mouse preview{first.grid, first.grid.cell(Z::Draw, 2).toFloat().getCentre()};
    preview.press();
    T5_CHECK(first.grid.pending() && a.save() == project);
  }
  T5_CHECK(b.save() == untouched && other.documents == 0 && !b.p.canUndo());
  T5_CHECK(a.save() == project && !p.dirty());
  const auto current = p.snapshotState();
  T5_CHECK(project.rfind("SUBDESTRUCKT_STATE 10\n", 0) == 0 && current.hasTensorData());
  // Reconstituer le même projet tel qu'il s'écrivait sans la 47e ligne.
  auto v9 = project;
  const std::string v10Header = "SUBDESTRUCKT_STATE 10\n";
  const std::string bit = "tensor_param tensor.enabled 1\n";
  T5_CHECK(v9.find("tensor_begin 2\n") != std::string::npos && v9.find(bit) != std::string::npos);
  v9.replace(0, v10Header.size(), "SUBDESTRUCKT_STATE 9\n");
  v9.replace(v9.find("tensor_begin 2\n"), std::string("tensor_begin 2\n").size(), "tensor_begin 1\n");
  v9.erase(v9.find(bit), bit.size());
  other.clear();
  T5_CHECK(b.restore(v9, current) && other.restored() && b.save() == project);
  {
    Editor second(a);
    T5_CHECK(!second.grid.pending() && second.grid.first() == 0 && second.grid.curve() == -1);
    T5_CHECK(!second.view.readout().help && !second.view.compose().altering() && a.save() == project);
    other.clear();
    T5_CHECK(b.restore(project, current) && other.restored() && b.save() == project);
    Editor twin(b);
    T5_CHECK(b.p.pasteTensor(b.p.beginTensorEdit()).status == TensorStatus::Empty);
    n.clear();
    T5_CHECK(twin.draw(TensorAction::Random) && b.save() != project && a.save() == project);
    T5_CHECK(n.documents == 0 && std::all_of(n.writes.begin(), n.writes.end(), [](int count) { return count == 0; }));
    const auto changed = b.save();
    T5_CHECK(second.draw(TensorAction::Random) && a.save() == changed);
    T5_CHECK(second.move(false) && a.save() == project && b.save() == changed);
  }
  auto old = defaultState();
  old.params[Id::AmpAttack] = .125f;
  old.routes.front().enabled = false;
  const auto legacy = encodeState(old, "T5");
  T5_CHECK(legacy.rfind("SUBDESTRUCKT_STATE 7\n", 0) == 0 && tensorSection(legacy).empty());
  n.clear();
  T5_CHECK(a.restore(legacy, old) && n.restored() && !p.snapshotState().hasTensorData());
  T5_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::Empty);
  T5_CHECK(tensorSection(a.save()).empty());
  n.clear();
  T5_CHECK(a.restore(project, current) && n.restored() && a.save() == project);
  return true;
}
}  // namespace history
}  // namespace

bool undoTest() {
  T5_CHECK(history::chronology());
  T5_CHECK(history::alreadyRestored());
  return true;
}

bool isolTest() {
  T5_CHECK(history::isolation());
  return true;
}
}  // namespace t5

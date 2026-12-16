// T2 : le vrai processBlock, un playhead contrôlé et des motifs préparés hors audio.
#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <cmath>
#include <cstring>
#include <limits>
#include <memory>

namespace sbd {
Engine& TensorTestAccess::engine(SubdestrucktProcessor& processor) { return processor.engine_; }
}  // namespace sbd

namespace {
using namespace sbd;
using Access = TensorTestAccess;
using Position = juce::AudioPlayHead::PositionInfo;
using Loop = juce::AudioPlayHead::LoopPoints;
using Signature = juce::AudioPlayHead::TimeSignature;

struct Host final : juce::AudioPlayHead {
  juce::Optional<PositionInfo> position;
  juce::Optional<PositionInfo> getPosition() const override { return position; }
};

struct Run {
  long long allocations = 0;
  int blocks = 0;

  void process(SubdestrucktProcessor& p, juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) {
    const auto input = midi.data;
    audio.clear();
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    p.processBlock(audio, midi);
    tk::countingAllocations().store(false);
    allocations += tk::allocationCount().load();
    ++blocks;
    TK_CHECK(midi.data == input && !p.producesMidi());
  }

  void play(SubdestrucktProcessor& p, int frames) {
    juce::AudioBuffer<float> audio(2, frames);
    juce::MidiBuffer midi;
    process(p, audio, midi);
  }
};

bool noMarkers(const TransportInfo& t) {
  return !t.hasBpm && !t.hasPpq && !t.hasSamples && !t.hasBar && !t.hasSignature && !t.hasLoop && !t.looping;
}

void checkTransport(Run& run) {
  Host host;
  auto p = std::make_unique<SubdestrucktProcessor>();
  auto& e = Access::engine(*p);
  auto& b = Access::bridge(e);
  p->parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.f);
  t2::gates(b.initial);
  Access::activate(e);
  p->prepareToPlay(48000, 256);
  e.setAutonomyAuthorized(false);
  const auto& t = Access::transport(e);
  const auto unknown = [&] {
    run.play(*p, 64);
    TK_CHECK(!t.valid && !t.playing && !t.recording && noMarkers(t));
    TK_CHECK(!p->autonomyAuthorized() && b.output().gate == 0);
  };
  unknown();  // aucun playhead
  p->setPlayHead(&host);
  unknown();  // aucune position
  Position invalid;
  invalid.setIsPlaying(true);
  invalid.setIsRecording(true);
  invalid.setBpm(150.0);
  invalid.setPpqPosition(12.0);
  invalid.setTimeInSeconds(std::numeric_limits<double>::quiet_NaN());
  host.position = invalid;
  unknown();
  p->setNonRealtime(true);
  unknown();
  TK_CHECK(t.offline && !e.autonomyNormallyAuthorized());
  p->setNonRealtime(false);

  host.position = Position{};
  run.play(*p, 9);
  TK_CHECK(t.valid && !t.playing && !t.offline && noMarkers(t) && !p->autonomyAuthorized());
  Position play;
  play.setIsPlaying(true);
  play.setIsRecording(true);
  play.setTimeInSeconds(0.0);
  play.setTimeInSamples(0);
  play.setBpm(90.0);
  play.setPpqPosition(0.0);
  play.setPpqPositionOfLastBarStart(0.0);
  play.setTimeSignature(Signature{7, 8});
  play.setIsLooping(true);
  play.setLoopPoints(Loop{0, 7});
  host.position = play;
  run.play(*p, 17);
  TK_CHECK(t.valid && t.playing && t.recording && !t.offline && t.hasBpm && t.bpm == 90 && t.hasPpq && t.ppq == 0);
  TK_CHECK(t.hasSamples && t.samples == 0 && t.hasBar && t.barStart == 0 &&
           t.hasSignature && t.numerator == 7 && t.denominator == 8);
  TK_CHECK(t.looping && t.hasLoop && t.loopStart == 0 && t.loopEnd == 7);
  TK_CHECK(p->autonomyAuthorized() && e.telemetry().autonomySource.load() == static_cast<int>(AuthSource::Transport));
  TK_CHECK(b.batches() == 1 && b.remaining() == 47 && b.output().gate == 1.0 / 127.0);
  TK_CHECK(b.transport().playing && b.transport().position == 0 && b.transport().tempo == 90 &&
           b.transport().loopEnabled && b.transport().loopStart == 0 && b.transport().loopEnd == 7 * tensor::quarter);

  // Le deuxième lot tombe à l'offset 47 de ce bloc. Le tempo reçu reste 0 pour
  // les consommateurs historiques. Le pont, lui, prolonge le dernier tempo valide.
  Position partial;
  partial.setIsPlaying(true);
  partial.setTimeInSamples(17);
  partial.setBpm(0.0);
  partial.setTimeSignature(Signature{3, 0});
  partial.setIsLooping(true);
  partial.setLoopPoints(Loop{7, 0});
  host.position = partial;
  run.play(*p, 48);
  TK_CHECK(t.valid && t.playing && !t.recording && t.hasSamples && t.samples == 17);
  TK_CHECK(!t.hasBpm && t.bpm == 0 && !t.hasPpq && !t.hasBar && !t.hasSignature && t.looping && !t.hasLoop);
  const double tick = 90 * tensor::quarter / (60 * 48000);
  TK_CHECK(b.batches() == 2 && b.remaining() == 63 && std::abs(b.transport().position - 64 * tick) < 1e-9);
  TK_CHECK(b.transport().tempo == 90 && b.transport().numerator == 7 && b.transport().denominator == 8 &&
           b.transport().barStart == 0 && !b.transport().loopEnabled);
  host.position = {};
  run.play(*p, 64);
  TK_CHECK(!t.valid && noMarkers(t) && p->autonomyAuthorized() && b.transport().playing);
  TK_CHECK(b.batches() == 3 && b.remaining() == 63 && std::abs(b.transport().position - 128 * tick) < 1e-9);

  // Le saut hors boucle reprend immédiatement la main. Les bornes seules ne créent pas de cycle.
  constexpr std::int64_t sample = 5000000000LL;
  play.setTimeInSamples(sample);
  play.setTimeInSeconds(double(sample) / 48000);
  play.setBpm(180.0);
  play.setPpqPosition(10.75);
  play.setPpqPositionOfLastBarStart(10.0);
  play.setTimeSignature(Signature{3, 4});
  play.setIsLooping(false);
  play.setLoopPoints(Loop{7, 10.75});
  host.position = play;
  run.play(*p, 1);
  TK_CHECK(t.hasSamples && t.samples == sample && t.hasPpq && t.ppq == 10.75 && t.hasBar && t.barStart == 10);
  TK_CHECK(!t.looping && t.hasLoop && t.loopStart == 7 && t.loopEnd == 10.75);
  TK_CHECK(b.transport().position == 10.75 * tensor::quarter && b.transport().barStart == 10 * tensor::quarter &&
           b.transport().tempo == 180 && b.transport().numerator == 3 && b.transport().denominator == 4 &&
           !b.transport().loopEnabled && b.remaining() == 63);

  p->requestPanic();
  run.play(*p, 64);
  TK_CHECK(Access::latched(e) && !p->autonomyAuthorized() && b.output().gate == 0);
  host.position = invalid;
  unknown();
  TK_CHECK(Access::latched(e));
  host.position = Position{};
  run.play(*p, 64);
  TK_CHECK(!Access::latched(e) && !p->autonomyAuthorized());
}

bool emptyPatterns(const tensor::Sequencer& s) {
  const tensor::Pattern empty;
  char ab[tensor::encodedSize + 1], cd[tensor::extraCurvesSize + 1];
  tensor::encodePattern(empty, ab);
  tensor::encodeExtraCurves(empty, cd);
  for (const auto& pattern : s.patterns) {
    char actualAB[sizeof ab], actualCD[sizeof cd];
    tensor::encodePattern(pattern, actualAB);
    tensor::encodeExtraCurves(pattern, actualCD);
    if (std::memcmp(ab, actualAB, sizeof ab) || std::memcmp(cd, actualCD, sizeof cd)) return false;
  }
  return true;
}

void checkKeyboard(Run& run) {
  Host host;
  Position play;
  play.setIsPlaying(true);
  host.position = play;  // aucun repère musical au premier Play
  auto active = std::make_unique<SubdestrucktProcessor>();
  auto production = std::make_unique<SubdestrucktProcessor>();
  auto& e = Access::engine(*active);
  auto& b = Access::bridge(e);
  auto& empty = Access::bridge(Access::engine(*production));
  active->parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.f);
  TK_CHECK(production->parameters().base(idx(ParamId::TensorEnabled)) == 0.f);
  t2::curves(b.initial);
  Access::activate(e);
  for (auto* p : {active.get(), production.get()}) {
    p->setPlayHead(&host);
    p->prepareToPlay(48000, 256);
  }
  TK_CHECK(emptyPatterns(empty.initial) && emptyPatterns(empty.sequencer()));

  // Un seul bloc de 257 (maximum préparé 256), face au processeur ordinaire
  // découpé exactement aux deux événements clavier, qui y arrivent à l'offset 0.
  constexpr int on = 17, off = 143, frames = 257;
  juce::MidiBuffer keys;
  keys.addEvent(juce::MidiMessage::noteOn(1, 69, juce::uint8(103)), on);
  keys.addEvent(juce::MidiMessage::noteOff(1, 69), off);
  juce::AudioBuffer<float> output(2, frames);
  run.process(*active, output, keys);
  TK_CHECK(b.batches() == 5 && b.remaining() == 63 && !Access::gate(e));
  TK_CHECK(b.transport().tempo == 120 && b.transport().numerator == 4 && b.transport().denominator == 4 &&
           std::abs(b.transport().position - 256 * tensor::quarter / 24000) < 1e-9);
  TK_CHECK(output.getMagnitude(0, frames) > 0);
  int start = 0;
  for (int end : {on, off, frames}) {
    juce::MidiBuffer midi;
    midi.addEvents(keys, start, end - start, -start);
    juce::AudioBuffer<float> control(2, end - start);
    run.process(*production, control, midi);
    TK_CHECK(Access::gate(production->engine()) == (end == off));
    for (int ch = 0; ch < 2; ++ch)
      TK_CHECK(std::memcmp(output.getReadPointer(ch, start), control.getReadPointer(ch), (end - start) * sizeof(float)) == 0);
    start = end;
  }
  TK_CHECK(empty.output().gate == 0 && emptyPatterns(empty.sequencer()));
}
}  // namespace

void testTensorOperations();
void testTensorStore();
void testTensorInterface();

void testTensorHost() {
  const int before = tk::state().failures;
  Run run;
  checkTransport(run);
  checkKeyboard(run);
  TK_CHECK(run.allocations == 0);
  tk::result("T2-HOST-01", tk::state().failures == before,
             "transport JUCE, replis, Panic, 16 memoires vides, offsets clavier 17/143, MIDI intact, "
             "%d blocs, %lld allocation(s) dans processBlock", run.blocks, run.allocations);
  testTensorOperations();
  testTensorStore();
  testTensorInterface();
}

void testTensorOperations() {
  using namespace sbd;
  const int before = tk::state().failures;
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000, 256);
  auto state = defaultState();
  state.bank = "factory:basic";
  for (auto via : {ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD})
    for (float amount : {0.0f, 0.25f, 1.0f}) {
      ModRoute route;
      route.source = ModSource::Lfo1;
      route.dest = ParamId::WtLevel;
      route.depth = 0.125f;
      route.via = via;
      route.viaAmount = amount;
      TK_CHECK(!route.locked && modAdd(state.mod, route).ok);
    }
  ModRoute ordinary;
  ordinary.source = ModSource::Lfo2;
  ordinary.dest = ParamId::WtX;
  ordinary.depth = -0.5f;
  TK_CHECK(modAdd(state.mod, ordinary).ok);
  TK_CHECK(p->applyState(state));

  // Relire les lignes effectivement écrites, sans se fier au prédicat de protection du générateur.
  const auto signature = [](const PluginState& s) {
    const auto text = encodeState(s, "T2-OPS-01");
    const auto status = modRouteStatus(s.mod);
    std::string proof;
    size_t i = 0;
    for (auto pos = text.find("\nmod "); pos != std::string::npos; pos = text.find("\nmod ", pos + 1), ++i) {
      auto line = text.substr(pos + 1, text.find('\n', pos + 1) - pos);
      if (line.find("tensor.") != std::string::npos && TK_CHECK(i < status.size()))
        proof += line + std::to_string(static_cast<int>(status[i])) + "\n";
    }
    TK_CHECK(i == s.mod.routes.size());
    return proof;
  };
  const auto expected = signature(state);
  TK_CHECK(!expected.empty());
  const auto verify = [&] {
    auto current = p->snapshotState();
    TK_CHECK(signature(current) == expected);
    return current;
  };
  const auto history = [&](const PluginState& prior) {
    const auto current = verify();
    TK_CHECK(current.streamCounters != prior.streamCounters);
    TK_CHECK(p->undo());
    const auto undone = verify();
    TK_CHECK(undone.mod == prior.mod && undone.streamCounters == prior.streamCounters);
    TK_CHECK(p->redo());
    const auto redone = verify();
    TK_CHECK(redone.mod == current.mod && redone.streamCounters == current.streamCounters);
  };

  RandomOptions opt;
  opt.families.fill(false);
  opt.families[static_cast<size_t>(RandomFamily::Wavetable)] = true;
  opt.includeLinks = true;
  opt.linkNetworks = {false, false, true};
  opt.linkCount = 16;
  for (bool contextual : {false, true})
    for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
      opt.contextual = contextual;
      opt.linkMode = mode;
      auto prior = verify();
      TK_CHECK(p->randomize(opt));
      history(prior);
      prior = verify();
      TK_CHECK(p->mutate(opt));
      history(prior);
    }
  juce::AudioBuffer<float> audio(2, 64);
  juce::MidiBuffer midi;
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    const auto prior = verify();
    for (int pass = 0; pass < 2; ++pass) {
      p->evolveStart(opt, mode, 2.0f);
      TK_CHECK(p->evolveRunning());
      p->serviceMessageThread();
      audio.clear();
      p->processBlock(audio, midi);
      TK_CHECK(verify().streamCounters == prior.streamCounters);  // aperçu, sans toucher la Base
      if (pass == 0) {
        p->evolveStop();
        TK_CHECK(!p->evolveRunning());
        verify();
      }
    }
    p->evolveReset();
    verify();
    p->serviceMessageThread();
    TK_CHECK(p->evolveCommit());
    p->evolveStop();
    history(prior);
  }
  juce::MemoryBlock project;
  p->getStateInformation(project);
  p->setStateInformation(project.getData(), static_cast<int>(project.getSize()));
  verify();
  tk::result("T2-OPS-01", tk::state().failures == before,
             "12 Via LFO1 / TENSOR A-D à 0, 25, 100 %% sans verrou, Randomize, Mutate, Evolve, Undo/Redo et restauration");
}

void testTensorStore() {
  using namespace sbd;
  const int before = tk::state().failures;
  const auto folder = juce::File::createTempFile(".t2store");
  if (TK_CHECK(folder.createDirectory().wasOk())) {
    const auto path = folder.getFullPathName().toStdString();
    Host stopped;
    stopped.position = Position{};
    auto source = std::make_unique<SubdestrucktProcessor>(path);
    auto state = defaultState();
    state.instance = {Quality::High, true, true};
    state.streamCounters = {7, 11, 13};
    state.routes.front().enabled = false;
    state.mod.nextId = 32;
    for (auto curve : {ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD})
      for (bool via : {false, true}) {
        ModRoute r;
        r.id = 19 - static_cast<std::uint32_t>(state.mod.routes.size());
        r.source = via ? ModSource::Lfo1 : curve;
        r.via = via ? curve : ModSource::Velocity;
        r.dest = ParamId::WtX;
        r.depth = -0.375f;
        r.viaAmount = via ? 0.0f : 0.25f;
        r.enabled = !via;
        r.locked = curve == ModSource::TensorC;
        state.mod.routes.push_back(r);
      }
    // Charger d'abord le son seul afin de conserver le modèle T2 que le
    // banc injecte dans initial. Le projet v8 à liaisons seules équivaut à ON.
    TK_CHECK(source->applyState(state));
    source->parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.f);
    state.params[ParamId::TensorEnabled] = 1.f;
    TK_CHECK(source->snapshotState() == state);
    auto& engine = TensorTestAccess::engine(*source);
    auto& bridge = TensorTestAccess::bridge(engine);
    t2::load(bridge.initial);
    TensorTestAccess::activate(engine);
    source->setPlayHead(&stopped);
    source->prepareToPlay(48000, 256);
    bridge.toggleRun = true;
    Run run;
    run.play(*source, 64);
    TK_CHECK(bridge.sequencer().localRun && bridge.mask() == 12 && !emptyPatterns(bridge.sequencer()));

    // Même projet dans une instance vierge : même suite d'octets alors que
    // les 16 mémoires, le masque et RUN diffèrent de l'instance d'origine.
    juce::MemoryBlock bytes;
    source->getStateInformation(bytes);
    const std::string text(static_cast<const char*>(bytes.getData()), bytes.getSize());
    TK_CHECK(text.rfind("SUBDESTRUCKT_STATE 8\n", 0) == 0 && text.find("\ninstance ") != std::string::npos);
    auto project = std::make_unique<SubdestrucktProcessor>(path);
    project->prepareToPlay(48000, 256);
    project->setStateInformation(bytes.getData(), static_cast<int>(bytes.getSize()));
    TK_CHECK(project->lastMessage().rfind("Etat charge", 0) == 0 && project->snapshotState() == state);
    TK_CHECK(project->currentMod() == state.mod && project->encodeCurrentState() == text);
    const auto& fresh = TensorTestAccess::bridge(project->engine());
    TK_CHECK(emptyPatterns(fresh.initial) && emptyPatterns(fresh.sequencer()) && !fresh.sequencer().localRun && fresh.mask() == 0);

    auto off = state;
    off.params[ParamId::TensorEnabled] = 0.f;
    project->parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(0.f);
    const auto v10 = project->encodeCurrentState();
    TK_CHECK(v10.rfind("SUBDESTRUCKT_STATE 10\n", 0) == 0 && v10.find("\ntensor_param tensor.enabled 0\n") != std::string::npos);
    project->setStateInformation(text.data(), static_cast<int>(text.size()));
    TK_CHECK(project->snapshotState() == state);
    project->setStateInformation(v10.data(), static_cast<int>(v10.size()));
    TK_CHECK(project->snapshotState() == off && project->currentMod() == state.mod && project->encodeCurrentState() == v10);

    // Preset sur disque : il remplace la matrice, sans remplacer le motif
    // de la troisième instance ni ses réglages de projet.
    TK_CHECK(source->savePreset("T2Store", {}));
    auto preset = std::make_unique<SubdestrucktProcessor>(path);
    auto& local = TensorTestAccess::engine(*preset);
    auto& localBridge = TensorTestAccess::bridge(local);
    t2::gates(localBridge.initial);
    TensorTestAccess::activate(local);
    preset->prepareToPlay(48000, 256);
    ModRoute existing;
    existing.source = ModSource::Lfo2;
    existing.dest = ParamId::WtY;
    TK_CHECK(preset->modAdd(existing).ok);
    const auto preferences = preset->snapshotState().instance;
    int found = 0;
    for (const auto& entry : preset->presets()) {
      if (entry.factory || entry.name != "T2Store") continue;
      ++found;
      const juce::File file(entry.path);
      const auto data = file.loadFileAsString().toStdString();
      TK_CHECK(file.hasFileExtension("sdpreset") && data.rfind("SUBDESTRUCKT_STATE 8\n", 0) == 0);
      TK_CHECK(data.find("\ninstance ") == std::string::npos && data == encodeState(state, "preset", StateScope::Preset));
      TK_CHECK(preset->loadPreset(entry) && preset->lastMessage().rfind("Etat charge", 0) == 0);
      auto expected = state;
      expected.instance = preferences;
      expected.params[ParamId::TensorEnabled] = 0.f; // le preset n’impose jamais la lecture
      TK_CHECK(preset->snapshotState() == expected && preset->currentMod() == state.mod);
      TK_CHECK(encodeState(preset->snapshotState(), "preset", StateScope::Preset) == data);
      const auto& retained = localBridge.sequencer().patterns[0];
      TK_CHECK(retained.length == 4 && retained.steps[0] == 128 + 60 && retained.articulation[0].level == 1 &&
               retained.steps[2] == 128 + 67 && !localBridge.sequencer().localRun);
    }
    TK_CHECK(found == 1);
    TK_CHECK(folder.deleteRecursively());
  }
  tk::result("T2-STORE-01", tk::state().failures == before,
             "v8 entre trois instances, projet ON et .sdpreset, projet OFF v10, ordre des 8 liaisons, préférences et séquence séparées");
}

bool testTensorMatrix();
bool testTensorHelp();
bool testTensorInspector();
bool testTensorTelemetry();

void testTensorInterface() {
  const int before = tk::state().failures;
  const bool matrix = testTensorMatrix();
  const bool help = testTensorHelp();
  const bool inspector = testTensorInspector();
  const bool telemetry = testTensorTelemetry();
  TK_CHECK(matrix && help && inspector && telemetry);
  tk::result("T2-UI-01", tk::state().failures == before,
             "TENSOR A-D, 37 sources, 8 familles. MATRIX et anneaux %d, bulles FR/EN %d, INS-INV %d, TEL-INV %d",
             matrix, help, inspector, telemetry);
}

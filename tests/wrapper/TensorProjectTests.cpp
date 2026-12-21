// T3 · banc de l'instance JUCE. Les commandes passent par le processeur.
// Les accès privés n'observent que les résultats du traitement.
#include "TestKit.h"
#include "core/RandomContext.h"
#include "core/TensorComposition.h"
#include "engine/ModRuntime.h"
#include "plugin/PluginProcessor.h"
#include "support/TensorTestAccess.h"
#include "tensor/AlterPatternV3.h"
#include "ui/DesignTokens.h"
#include "ui/HelpBubbles.h"
#include "ui/SymbioticLook.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <limits>
#include <memory>
#include <sstream>
#include <thread>

namespace tensor_project_host {
using namespace sbd;
using Access = TensorTestAccess;
using Processor = SubdestrucktProcessor;
void history();

void typed(Processor& p) {
  TK_CHECK(p.getParameters().size() == 788);
  if (p.getParameters().size() != 788) return;
  int automatic = 0;
  auto file = juce::File::createTempFile(".tensor-midi");
  for (int i = 735; i < 782; ++i) {
    auto* a = p.parameters().param(i);
    const auto& spec = paramSpec(i);
    const int steps = static_cast<int>(spec.maxValue - spec.minValue) + 1;
    TK_CHECK(a->getParameterID() == spec.stableId && a->getName(256) == spec.name &&
             a->getName(256).startsWith("TENSOR ") && a->isAutomatable() == (i < 742 || i == 781));
    TK_CHECK(a->getNumSteps() == steps && a->convertFrom0to1(0) == spec.minValue &&
             a->convertFrom0to1(1) == spec.maxValue && p.parameters().base(i) == spec.defaultValue);
    TK_CHECK((spec.type == ParamType::Bool && dynamic_cast<juce::AudioParameterBool*>(a)) ||
             (spec.type == ParamType::Int && dynamic_cast<juce::AudioParameterInt*>(a)) ||
             (spec.type == ParamType::Choice && dynamic_cast<juce::AudioParameterChoice*>(a)));
    automatic += a->isAutomatable();
    for (int v = 0; v < steps; ++v) {
      const auto x = static_cast<float>(v);
      const auto normalized = a->convertTo0to1(x);
      a->setValueNotifyingHost(normalized);
      TK_CHECK(a->convertFrom0to1(normalized) == x && p.parameters().base(i) == x);
    }
    a->setValueNotifyingHost(a->getDefaultValue());
    TK_CHECK(!MidiLearnMap::learnableParam(i) && !p.setMidiLearnTarget(i) && p.midiLearnTarget() == -1);
    const std::string forged = std::string("22 ") + spec.stableId + "\n";
    TK_CHECK(file.replaceWithData(forged.data(), forged.size()));
    MidiLearnMap map;
    TK_CHECK(map.load(file.getFullPathName().toStdString()) && map == MidiLearnMap{});
  }
  TK_CHECK(file.deleteFile() && automatic == 8 && !p.canUndo() && !p.dirty());
}

struct Position : juce::AudioPlayHead {
  juce::Optional<PositionInfo> data;
  juce::Optional<PositionInfo> getPosition() const override { return data; }
};

struct Machine {
  Position host;
  std::unique_ptr<Processor> proc = std::make_unique<Processor>();
  Processor& p = *proc;
  const Engine& e = p.engine();
  const TensorBridge& bridge = Access::bridge(e);
  long long allocations = 0;
  int blocks = 0, audible = 0;

  void prepare(int first) {
    auto s = defaultState();
    s.params[ParamId::TensorEnabled] = 1;
    for (int index = 0; index < 16; ++index) {
      tensor::Pattern pattern;
      pattern.length = 4;
      for (int n = 0; n < 4; ++n) pattern.steps[n] = static_cast<std::uint8_t>(128 + first + index + n);
      char ab[tensor::encodedSize + 1];
      tensor::encodePattern(pattern, ab);
      s.tensor.memories[index].pattern = ab;
    }
    const auto text = encodeState(s, "HOST");
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    p.setPlayHead(&host);
    p.prepareToPlay(48000, 64);
  }
  void set(ParamId id, int value) {
    auto* a = p.parameters().param(idx(id));
    a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(value)));
  }
  void stop() {
    juce::AudioPlayHead::PositionInfo pos;
    pos.setBpm(120);
    pos.setTimeInSamples(0);
    pos.setPpqPosition(0);
    pos.setIsPlaying(false);
    host.data = pos;
  }
  void process(int frames) {
    juce::AudioBuffer<float> audio(2, frames);
    audio.clear();
    juce::MidiBuffer midi;
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    p.processBlock(audio, midi);
    tk::countingAllocations().store(false);
    allocations += tk::allocationCount().load();
    TK_CHECK(midi.isEmpty() && !p.producesMidi());
    for (int i = 0; i < frames; ++i) {
      for (int c = 0; c < 2; ++c) {
        const auto v = audio.getSample(c, i);
        TK_CHECK(std::isfinite(v));
        if (v != 0) ++audible;
      }
    }
    if (frames) ++blocks;
  }
};

void playback() {
  Machine a, b;
  a.prepare(48);
  b.prepare(72);
  auto& p = a.p;
  const auto& bridge = a.bridge;
  a.process(0);
  TK_CHECK(bridge.batches() == 0 && a.e.tensorGeneration() == 0 && !Access::gate(a.e));
  p.requestTensorRun();
  a.process(64);  // transport inconnu
  TK_CHECK(!bridge.sequencer().localRun && !Access::gate(a.e));
  a.stop();
  b.stop();
  p.requestTensorRun();
  p.requestTensorRun();
  a.set(ParamId::TensorPattern, 2);
  a.process(17);
  TK_CHECK(p.tensorPlaying() == 2 && p.tensorPending() == -1 && !bridge.sequencer().localRun);
  a.set(ParamId::TensorPattern, 4);
  a.process(47);
  TK_CHECK(p.tensorPlaying() == 2 && bridge.remaining() == 0);
  a.set(ParamId::TensorPattern, 6);
  for (int n = 0; n < 3; ++n) p.requestTensorRun();
  const auto count = bridge.batches();
  a.process(0);
  TK_CHECK(bridge.batches() == count && !Access::gate(a.e));
  a.process(1);
  TK_CHECK(bridge.batches() == count + 1 && bridge.remaining() == 63 && bridge.sequencer().localRun &&
           p.tensorPlaying() == 6 && Access::held(a.e, 54, true) && Access::gate(a.e));
  TK_CHECK(b.bridge.batches() == 0 && b.p.tensorPlaying() == 0 && !Access::gate(b.e));
  b.p.requestTensorRun();
  b.process(512);
  TK_CHECK(Access::held(b.e, 72, true) && !Access::held(b.e, 54, true) && b.audible > 0);
  a.set(ParamId::TensorPattern, 9);
  p.requestTensorResync();
  a.process(257);
  TK_CHECK(bridge.batches() == count + 5 && bridge.remaining() == 62 && p.tensorPending() == 9 &&
           p.tensorPlaying() == 6 && bridge.sequencer().resyncState == tensor::ResyncState::Pending);
  a.set(ParamId::TensorPattern, 6);
  a.process(512);
  TK_CHECK(p.tensorPending() == -1 && Access::held(a.e, 54, true) && a.audible > 0);
  const auto live = bridge.batches();
  p.setNonRealtime(true);
  a.process(64);
  TK_CHECK(bridge.batches() == 1 && !bridge.sequencer().localRun && !Access::gate(a.e));
  p.setNonRealtime(false);
  a.process(64);
  TK_CHECK(bridge.batches() == live + 1 && bridge.sequencer().localRun && Access::held(a.e, 54, true));
  const auto attacks = Access::retriggers(a.e);
  p.requestTensorReset();
  a.process(64);
  TK_CHECK(bridge.sequencer().resyncState == tensor::ResyncState::Idle && !Access::gate(a.e) &&
           !Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks);
  a.process(64);
  TK_CHECK(!Access::gate(a.e) && !Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks);
  a.process(1);  // échantillon 128, après deux lots à Gate fermé (T1, H1-F02)
  TK_CHECK(Access::held(a.e, 54, true) && Access::gate(a.e) && Access::retriggers(a.e) == attacks + 1);
  a.process(63);
  TK_CHECK(Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks + 1);
  p.requestPanic();
  a.process(512);
  TK_CHECK(!Access::gate(a.e) && Access::size(a.e) == 0 && !bridge.sequencer().localRun && bridge.emitted() == -1);
  TK_CHECK(b.bridge.sequencer().localRun && Access::held(b.e, 72, true));
  b.p.requestTensorRun();
  b.process(64);
  TK_CHECK(!Access::gate(b.e) && Access::size(b.e) == 0);
  TK_CHECK(!a.allocations && !b.allocations);
}
}  // namespace tensor_project_host

void testTensorProjectHost() {
  const int before = tk::state().failures;
  auto p = std::make_unique<sbd::SubdestrucktProcessor>();
  tensor_project_host::typed(*p);
  tensor_project_host::playback();
  tensor_project_host::history();
  tk::result("T3-HOST-01", tk::state().failures == before,
             "47 paramètres JUCE, 8 automatisables, deux mots exhaustifs, MIDI, 2 instances, 0/1/17+47+1/64/257/512, RUN, Resync, Reset +128, Panic, export, geste hors fil et Undo/Redo déjà appliqués");
}

namespace tensor_project_store {
using namespace sbd;
using Processor = SubdestrucktProcessor;

// Compter séparément les changements d'état signalés à l'hôte et les écritures JUCE,
// y compris celles d'une valeur identique. Un rappel de projet écrit aussi les 47 bases,
// un chargement de son ne doit en écrire aucune.
struct Notifications final : juce::AudioProcessorListener, juce::AudioProcessorParameter::Listener {
  Processor& p;
  int dirty = 0;
  std::array<int, kNumParams> writes{};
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
    if (d.nonParameterStateChanged) ++dirty;
  }
  void parameterValueChanged(int index, float) override { ++writes[static_cast<std::size_t>(index)]; }
  void parameterGestureChanged(int, bool) override {}
  void clear() { dirty = 0; writes.fill(0); }
  bool counts(int sound, int tensorCount) const {
    for (int i = 0; i < kNumParams; ++i)
      if (writes[static_cast<std::size_t>(i)] != (soundIndex(i) ? sound : tensorCount)) return false;
    return true;
  }
};

static PluginState document() {
  auto s = defaultState();
  s.bank = "factory:basic";
  s.params[ParamId::WtLevel] = 0.75f;
  s.streamCounters = {14, 15, 16};
  ModRoute route;
  route.source = ModSource::TensorA;
  route.via = ModSource::TensorC;
  route.dest = ParamId::WtX;
  route.depth = 0.25f;
  TK_CHECK(modAdd(s.mod, route).ok);
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto id = static_cast<ParamId>(i);
    s.params[id] = paramSpec(i).defaultValue == 0.0f ? 1.0f : 0.0f;
  }
  s.params[ParamId::TensorMasterSeedHi] = 35243.0f;
  s.params[ParamId::TensorMasterSeedLo] = 52719.0f;
  s.params[ParamId::TensorPattern] = 9.0f;
  auto& t = s.tensor;
  t.editFollow = false;
  t.editMemory = 6;
  t.compositionState = "01000000000000007F";
  t.randomV3Config = "29510001421C";
  t.alterAmount = 45;
  t.alterMode = t.curveCharacter = 1;
  for (int m = 0; m < tensor::memoryCount; ++m) {
    tensor::Pattern pattern;
    pattern.length = static_cast<std::uint8_t>(8 + m);
    pattern.steps[0] = static_cast<std::uint8_t>(128 + 48 + m);
    pattern.steps[63] = static_cast<std::uint8_t>(12 + m);
    pattern.curves[0].original[1] = static_cast<std::uint16_t>(100 + m);
    pattern.curves[3].original[63] = static_cast<std::uint16_t>(60000 - m);
    TK_CHECK(editTensorMemory(t, m, pattern).changed());
  }
  return s;
}

static std::string save(Processor& p) {
  juce::MemoryBlock data;
  p.getStateInformation(data);
  return {static_cast<const char*>(data.getData()), data.getSize()};
}

static void restore(Processor& p, Notifications& n, const std::string& data, const PluginState& expectedState) {
  n.clear();
  p.setStateInformation(data.data(), static_cast<int>(data.size()));
  TK_CHECK(p.snapshotState() == expectedState && !p.canUndo() && !p.canRedo());
  TK_CHECK(n.dirty == 0 && n.counts(1, 1));
}

// v1 n'avait ni portée ni préférences. Pour les formats 2 à 5, ne garder que
// le registre de l'époque. v7 et v8 sont réellement émis par l'écrivain.
static std::string legacy(int version) {
  auto s = defaultState();
  s.params[ParamId::AmpAttack] = 0.125f;
  if (version == 7) s.routes.front().enabled = false;
  if (version == 8) {
    s.mod = document().mod;
    s.params[ParamId::TensorEnabled] = 1;
  }
  const auto full = encodeState(s, "T3-STORE-01", StateScope::Daw);
  if (version >= 6) return full;
  std::istringstream input(full);
  std::string line, old = "SUBDESTRUCKT_STATE " + std::to_string(version) + "\n";
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.rfind("param ", 0) == 0) {
      ParamId id;
      if (!TK_CHECK(findParam(line.substr(6, line.find(' ', 6) - 6), id))) return {};
      if (paramSpec(id).version > version) continue;
    } else if (version == 1 && line.rfind("topology ", 0) != 0 && line.rfind("route ", 0) != 0 && line != "end") continue;
    old += line + "\n";
  }
  return old;
}

// Rejouer aussi les anciennes entrées JUCE v9. L'échange de témoins issus de
// l'écrivain c76bf80 lui-même est assuré séparément par T3-REF-01.
static std::string version9(std::string text) {
  const auto replace = [&](const std::string& from, const std::string& to) {
    const auto at = text.find(from);
    if (TK_CHECK(at != std::string::npos && text.find(from, at + 1) == std::string::npos))
      text.replace(at, from.size(), to);
  };
  replace("SUBDESTRUCKT_STATE 10\n", "SUBDESTRUCKT_STATE 9\n");
  replace("tensor_begin 2\n", "tensor_begin 1\n");
  replace("tensor_param tensor.enabled 1\n", "");
  return text;
}

static void samePlayback(Processor& a, Processor& b, int start) {
  struct Head final : juce::AudioPlayHead {
    PositionInfo info;
    juce::Optional<PositionInfo> getPosition() const override { return info; }
  } head;
  head.info.setBpm(120);
  head.info.setIsPlaying(true);
  a.setPlayHead(&head);
  b.setPlayHead(&head);
  juce::AudioBuffer<float> lhs(2, 257), rhs(2, 257);
  juce::MidiBuffer midi;
  bool audible = false;
  for (int i = 0; i < 8; ++i) {
    const auto pos = start + i * 257;
    head.info.setTimeInSamples(pos);
    head.info.setPpqPosition(static_cast<double>(pos) / 24000.0);
    lhs.clear();
    rhs.clear();
    a.processBlock(lhs, midi);
    b.processBlock(rhs, midi);
    for (int channel = 0; channel < 2; ++channel) {
      TK_CHECK(std::memcmp(lhs.getReadPointer(channel), rhs.getReadPointer(channel), sizeof(float) * 257) == 0);
      audible = audible || lhs.getMagnitude(channel, 0, 257) > 0;
    }
  }
  TK_CHECK(audible && a.tensorPlaying() == 9 && b.tensorPlaying() == 9);
  a.setPlayHead(nullptr);
  b.setPlayHead(nullptr);
}

static void checkPreset(const std::string& text, const ModMatrixState& mod) {
  PluginState parsed;
  std::string err;
  TK_CHECK(text.rfind("SUBDESTRUCKT_STATE 8\n", 0) == 0 && text.find("\nscope preset\n") != std::string::npos);
  TK_CHECK(text.find("\ntensor_") == std::string::npos && text.find("\nparam tensor.") == std::string::npos);
  TK_CHECK(decodeState(text, parsed, err) && parsed.mod == mod && !parsed.tensorSection && !parsed.hasTensorData() && !parsed.hasInstance);
}

static void run(const juce::File& dir) {
  const auto path = dir.getChildFile("Presets").getFullPathName().toStdString();
  auto a = std::make_unique<Processor>(path);
  auto b = std::make_unique<Processor>(path);
  Notifications n(*b);
  const auto model = document();
  const auto encoded = encodeState(model, "T3-STORE-01", StateScope::Daw);
  a->setStateInformation(encoded.data(), static_cast<int>(encoded.size()));
  TK_CHECK(a->snapshotState() == model);
  const auto project = save(*a);
  TK_CHECK(project.rfind("SUBDESTRUCKT_STATE 10\n", 0) == 0 && model.params.flag(ParamId::TensorEnabled));
  const auto previous = version9(project);
  restore(*b, n, previous, model);
  TK_CHECK(save(*b) == project);
  restore(*b, n, project, model);
  TK_CHECK(save(*b) == project);
  a->prepareToPlay(48000, 257);
  b->prepareToPlay(48000, 257);
  samePlayback(*a, *b, 0);
  auto one = a->snapshotState(), two = b->snapshotState();
  const auto r1 = composeTensor(one.tensor, one.tensor.editMemory, tensorSeed(one.params), TensorAction::Random);
  const auto r2 = composeTensor(two.tensor, two.tensor.editMemory, tensorSeed(two.params), TensorAction::Random);
  TK_CHECK(r1.changed() && r2.changed() && r1.derived == r2.derived && one == two &&
           one.tensor.compositionState == "010000000000000080" && !(one.tensor.memories[6] == model.tensor.memories[6]));
  TK_CHECK(save(*a) == project && save(*b) == project);

  // Refus sur une paire en cours de lecture. Le bloc suivant doit continuer au même échantillon.
  n.clear();
  auto invalid = project;
  const auto counter = invalid.find("01000000000000007F");
  if (TK_CHECK(counter != std::string::npos)) invalid[counter + 1] = '2';
  const auto invalid9 = version9(invalid);
  for (const auto& bad : {invalid9, invalid}) {
    b->setStateInformation(bad.data(), static_cast<int>(bad.size()));
    TK_CHECK(b->lastMessage().rfind("Etat refuse", 0) == 0 && save(*b) == project && !b->canUndo() && !b->canRedo());
    TK_CHECK(n.dirty == 0 && n.counts(0, 0));
  }
  samePlayback(*a, *b, 8 * 257);

  for (int version = 1; version <= 8; ++version) {
    restore(*b, n, project, model);
    const auto old = legacy(version);
    PluginState prior;
    std::string error;
    if (!TK_CHECK(decodeState(old, prior, error) && prior.sourceVersion == version && !prior.tensorSection &&
                  prior.hasTensorData() == (version == 8) && prior.params.flag(ParamId::TensorEnabled) == (version == 8))) continue;
    if (!prior.hasInstance) prior.instance = model.instance;
    restore(*b, n, old, prior);
    TK_CHECK(b->snapshotState().hasTensorData() == (version == 8) && b->snapshotState().params[ParamId::AmpAttack] == 0.125f);
    if (version == 8) {
      TK_CHECK(save(*b).rfind("SUBDESTRUCKT_STATE 8\n", 0) == 0);
      n.clear();
      TK_CHECK(b->setTensorParameter(ParamId::TensorEnabled, 0));
      prior.params[ParamId::TensorEnabled] = 0;
      const auto off = save(*b);
      TK_CHECK(off.rfind("SUBDESTRUCKT_STATE 10\n", 0) == 0 &&
               off.find("\ntensor_param tensor.enabled 0\n") != std::string::npos);
      TK_CHECK(n.dirty == 1 && n.writes[idx(ParamId::TensorEnabled)] == 1);
      n.writes[idx(ParamId::TensorEnabled)] = 0;
      TK_CHECK(n.counts(0, 0));
      restore(*b, n, off, prior);
      TK_CHECK(save(*b) == off);
    }
  }
  restore(*b, n, project, model);
  n.clear();
  TK_CHECK(a->savePreset("TensorSound", {}));
  const auto disk = dir.getChildFile("Presets/TensorSound.sdpreset");
  checkPreset(disk.loadFileAsString().toStdString(), model.mod);
  const auto exported = a->encodeCurrentState(StateScope::Preset);
  checkPreset(exported, model.mod);
  const auto transfer = dir.getChildFile("Export.sdpreset");
  TK_CHECK(transfer.replaceWithData(exported.data(), exported.size()));
  PresetInfo imported;
  TK_CHECK(b->importPreset(transfer.getFullPathName().toStdString(), &imported));
  TK_CHECK(save(*b) == project && n.counts(0, 0) && n.dirty == 0);
  if (TK_CHECK(!imported.path.empty())) checkPreset(juce::File(imported.path).loadFileAsString().toStdString(), model.mod);
  const auto retained = [&] {
    const auto now = b->snapshotState();
    TK_CHECK(now.tensor == model.tensor &&
             std::equal(now.params.v.begin() + kNumSoundParams, now.params.v.begin()+kTensorEnd, model.params.v.begin() + kNumSoundParams));
    TK_CHECK(n.dirty > 0 && std::all_of(n.writes.begin() + kNumSoundParams, n.writes.begin()+kTensorEnd, [](int count) { return count == 0; }));
    n.clear();
  };
  bool factory = false, user = false;
  const auto presets = b->presets();
  for (const auto& entry : presets)
    if (entry.factory && entry.name == "Cross Metal") {
      factory = b->loadPreset(entry);
      TK_CHECK(!(b->currentMod() == model.mod));
      retained();
    }
  for (const auto& entry : presets)
    if (!entry.factory && entry.name == "TensorSound") {
      user = b->loadPreset(entry);
      TK_CHECK(b->currentMod() == model.mod);
      retained();
    }
  TK_CHECK(factory && user);
  b->loadDefaultPreset();
  TK_CHECK(b->currentMod() == defaultState().mod);
  retained();
  TK_CHECK(b->loadPreset(imported) && b->currentMod() == model.mod);
  retained();
  TK_CHECK(b->setBank("factory:harmonic") && b->currentBank() == "factory:harmonic");
  retained();

  // Projet valide renommé et projet malformé. Inclure un historique non vide dans le témoin.
  const auto current = save(*b);
  const auto identity = b->currentPresetIdentity();
  const auto history = b->undoLabel();
  const auto count = b->presets().size();
  TK_CHECK(b->canUndo());
  for (const std::string& bytes : {previous, invalid9, project, invalid}) {
    PresetInfo forged;
    const auto file = dir.getChildFile("Project.sdpreset");
    forged.path = file.getFullPathName().toStdString();
    forged.name = "Project";
    TK_CHECK(file.replaceWithData(bytes.data(), bytes.size()));
    TK_CHECK(!b->importPreset(forged.path) && !b->loadPreset(forged));
    TK_CHECK(save(*b) == current && b->presets().size() == count && b->currentPresetIdentity() == identity &&
             b->canUndo() && b->undoLabel() == history && !b->canRedo());
    TK_CHECK(n.counts(0, 0) && n.dirty == 0);
  }
  restore(*b, n, project, model);
}
}  // namespace tensor_project_store

void tensor_project_host::history() {
  auto processor = std::make_unique<Processor>();
  auto& p = *processor;
  tensor_project_store::Notifications meter(p);
  const int index = idx(ParamId::WtLevel);
  auto* level = p.parameters().param(index);
  const auto gesture = [&](float v) {
    level->beginChangeGesture();
    level->setValueNotifyingHost(level->convertTo0to1(v));
    level->endChangeGesture();
  };
  // Le même geste JUCE, d'abord hors du fil de messages puis sur ce fil.
  // Lire le témoin après join, sans accès simultané à ses compteurs.
  TK_CHECK(juce::MessageManager::existsAndIsCurrentThread());
  bool worker = false;
  std::thread sender([&] {
    worker = !juce::MessageManager::existsAndIsCurrentThread();
    gesture(.25f);
  });
  sender.join();
  TK_CHECK(worker && meter.writes[index] == 1 && p.parameters().base(index) == .25f &&
           meter.dirty == 0 && !p.canUndo() && !p.canRedo());
  gesture(.75f);
  TK_CHECK(p.canUndo() && p.undoLabel() == "geste" && p.parameters().base(index) == .75f && meter.dirty == 1);

  const int rate = idx(ParamId::TensorTimingDivision);
  auto* division = p.parameters().param(rate);
  TK_CHECK(p.parameters().base(rate) == 3 && p.setTensorParameter(ParamId::TensorTimingDivision, 5));
  TK_CHECK(p.parameters().base(rate) == 5 && p.undoLabel() == "TENSOR Rate");
  const auto revision = p.engine().tensorRevision();
  TK_CHECK(revision > 0);
  int callbacks = 0;
  p.setStateListener([&] { ++callbacks; });
  const auto alreadyApplied = [&](bool redo, int value) {
    division->setValueNotifyingHost(division->convertTo0to1(static_cast<float>(value)));
    meter.clear();
    callbacks = 0;
    TK_CHECK(redo ? p.redo() : p.undo());
    TK_CHECK(meter.dirty == 0 && meter.counts(0, 0) && callbacks == 0 &&
             p.engine().tensorRevision() == revision && p.parameters().base(rate) == value);
  };
  alreadyApplied(false, 3);
  TK_CHECK(p.undoLabel() == "geste" && p.redoLabel() == "TENSOR Rate");
  TK_CHECK(p.undo() && !p.canUndo() && p.parameters().base(index) == .25f);
  TK_CHECK(p.redo() && p.parameters().base(index) == .75f && p.redoLabel() == "TENSOR Rate");
  alreadyApplied(true, 5);
  TK_CHECK(!p.canRedo() && p.undoLabel() == "TENSOR Rate");
  // En l'absence d'une automation, l'annulation doit encore publier une seule fois.
  TK_CHECK(p.undo() && p.parameters().base(rate) == 3 && callbacks == 1 &&
           p.engine().tensorRevision() == revision + 2 && meter.writes[rate] == 1 && meter.dirty == 1);
  p.setStateListener({});

  // Les 45 bases éditables séparément et la graine en une opération.
  auto controls = std::make_unique<Processor>();
  auto& c = *controls;
  const auto initial = c.snapshotState();
  tensor_project_store::Notifications notices(c);
  int separate = 0;
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto id = static_cast<ParamId>(i);
    if (id == ParamId::TensorMasterSeedHi || id == ParamId::TensorMasterSeedLo) continue;
    const auto v = initial.params[id] == paramSpec(id).minValue ? paramSpec(id).maxValue : paramSpec(id).minValue;
    auto expected = initial;
    expected.params[id] = v;
    notices.clear();
    const auto rev = c.engine().tensorRevision();
    TK_CHECK(c.setTensorParameter(id, v) && c.snapshotState() == expected && !c.dirty());
    TK_CHECK(!c.setTensorParameter(id, v) && !c.canRedo() && c.engine().tensorRevision() == rev + 2);
    TK_CHECK(c.undo() && c.snapshotState() == initial && !c.canUndo() && c.canRedo());
    TK_CHECK(c.redo() && c.snapshotState() == expected && c.undo() && !c.canUndo());
    TK_CHECK(notices.writes[i] == 4 && notices.dirty == 4 && c.engine().tensorRevision() == rev + 8);
    notices.writes[i] = 0;
    TK_CHECK(notices.counts(0, 0));
    ++separate;
  }
  TK_CHECK(separate == 45 && c.setTensorSeed(0x89abcdefu) && tensorSeed(c.snapshotState().params) == 0x89abcdefu);
  TK_CHECK(c.undo() && !c.canUndo() && c.snapshotState() == initial);
  notices.clear();
  const auto rev = c.engine().tensorRevision();
  TK_CHECK(!c.setTensorParameter(ParamId::WtLevel, .25f) && !c.setTensorParameter(ParamId::Count, 1));
  TK_CHECK(!c.setTensorParameter(ParamId::TensorMasterSeedHi, 42) &&
           !c.setTensorParameter(ParamId::TensorMasterSeedLo, 42));
  for (float v : {-1.0f, .5f, 16.0f, std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()})
    TK_CHECK(!c.setTensorParameter(ParamId::TensorPattern, v));
  auto options = c.tensorComposition();
  options.randomScope = 6;
  options.alterAmount = 101;
  TK_CHECK(!c.setTensorComposition(options) && c.snapshotState() == initial && c.canRedo());
  TK_CHECK(notices.dirty == 0 && notices.counts(0, 0) && c.engine().tensorRevision() == rev);
  TK_CHECK(c.redo() && tensorSeed(c.snapshotState().params) == 0x89abcdefu && !c.dirty());
  TK_CHECK(notices.writes[idx(ParamId::TensorMasterSeedHi)] == 1 &&
           notices.writes[idx(ParamId::TensorMasterSeedLo)] == 1 && notices.dirty == 1);
  options.alterAmount = 90;
  TK_CHECK(c.setTensorComposition(options) && c.tensorComposition().alterAmount == 90 &&
           c.tensorComposition().randomScope == 6);
  TK_CHECK(c.undo() && c.snapshotState().tensor == initial.tensor && c.canRedo());
}

void testTensorProjectStore() {
  const int before = tk::state().failures;
  const auto dir = juce::File::createTempFile(".tensor-store");
  if (TK_CHECK(dir.createDirectory().wasOk())) {
    tensor_project_store::run(dir);
    TK_CHECK(dir.deleteRecursively());
  }
  tk::result("T3-STORE-01", tk::state().failures == before,
             "DAW v9/v10, son et prochain RANDOM, v1-v8, v8 ON puis OFF v10, usine/utilisateur/export/import/Init/banque, refus et notifications");
}

namespace tensor_project_help {
using namespace sbd;
using namespace sbd::ui;

// Témoins du plan T3 §§ 2 et 8 indépendants du CSV et de sa génération.
constexpr help::Text expected[] = {
    {"tensor.timing_division", "MICRO CHOICE", "Division", "Règle la durée d’un pas.", "Rate", "Sets the duration of a step."},
    {"tensor.timing_swing", "NEXUS Micro", "Swing", "Retarde les contretemps des pistes activées.", "Swing", "Delays offbeats on the enabled lanes."},
    {"tensor.curve_a_output", "INTERRUPTEUR", "Sortie CV A", "Active la sortie A vers la matrice.", "CV A Output", "Enables output A to the matrix."},
    {"tensor.curve_b_output", "INTERRUPTEUR", "Sortie CV B", "Active la sortie B vers la matrice.", "CV B Output", "Enables output B to the matrix."},
    {"tensor.curve_c_output", "INTERRUPTEUR", "Sortie CV C", "Active la sortie C vers la matrice.", "CV C Output", "Enables output C to the matrix."},
    {"tensor.curve_d_output", "INTERRUPTEUR", "Sortie CV D", "Active la sortie D vers la matrice.", "CV D Output", "Enables output D to the matrix."},
    {"tensor.pattern", "MICRO CHOICE", "Pattern", "En lecture, change de pattern à la prochaine mesure.", "Pattern", "During playback, switches patterns at the next bar."},
    {"tensor.musical_policy", "MICRO CHOICE", "Politique de Gate", "Choisit le comportement des Gates et des liaisons de notes.", "Gate Policy: Legacy / Logical V1", "Selects how gates and ties behave."},
    {"tensor.mutation_enabled", "INTERRUPTEUR", "Mutation de hauteur", "Active les variations de hauteur à la lecture.", "Pitch Mutation Enabled", "Enables pitch changes during playback."},
    {"tensor.mutation_probability", "NEXUS Micro", "Probabilité de mutation", "Règle la probabilité de modifier une hauteur.", "Pitch Mutation Probability", "Sets the chance of changing a pitch."},
    {"tensor.mutation_range", "NEXUS Micro", "Étendue de mutation", "Limite le déplacement en degrés de la gamme.", "Pitch Mutation Range in Degrees", "Limits pitch movement in scale degrees."},
    {"tensor.mutation_root", "MICRO CHOICE", "Fondamentale", "Choisit la fondamentale de la gamme de mutation.", "Pitch Mutation Root", "Sets the root of the mutation scale."},
    {"tensor.mutation_scale", "MICRO CHOICE", "Gamme", "Choisit les notes admises pour la mutation.", "Pitch Mutation Scale", "Selects the notes available for pitch mutation."},
    {"tensor.master_seed_hi", "NEXUS Micro", "Graine, poids fort", "Règle une moitié de la graine de TENSOR.", "Master Seed High Word", "Sets one half of the TENSOR seed."},
    {"tensor.master_seed_lo", "NEXUS Micro", "Graine, poids faible", "Règle une moitié de la graine de TENSOR.", "Master Seed Low Word", "Sets one half of the TENSOR seed."},
    {"tensor.seed_mode", "MICRO CHOICE", "Mode de graine", "Choisit entre tirages verrouillés et évolutifs.", "Locked or Evolving", "Selects locked or evolving draws."},
    {"tensor.swing_pitch", "INTERRUPTEUR", "Swing des notes", "Applique le Swing aux hauteurs et aux Gates.", "Swing Pitch Gate", "Applies swing to pitch and gate."},
    {"tensor.swing_a", "INTERRUPTEUR", "Swing de la courbe A", "Applique le Swing à la courbe A.", "Swing Curve A", "Applies swing to curve A."},
    {"tensor.swing_b", "INTERRUPTEUR", "Swing de la courbe B", "Applique le Swing à la courbe B.", "Swing Curve B", "Applies swing to curve B."},
    {"tensor.swing_c", "INTERRUPTEUR", "Swing de la courbe C", "Applique le Swing à la courbe C.", "Swing Curve C", "Applies swing to curve C."},
    {"tensor.swing_d", "INTERRUPTEUR", "Swing de la courbe D", "Applique le Swing à la courbe D.", "Swing Curve D", "Applies swing to curve D."},
    {"tensor.resync_mode", "MICRO CHOICE", "Resynchronisation", "Choisit le temps ou la mesure pour le recalage.", "Resync Beat or Bar", "Selects beat or bar for resync."},
    {"tensor.curve_a_enabled", "INTERRUPTEUR", "Variation A", "Active les variations de la courbe A.", "Curve A Variation Enabled", "Enables variation on curve A."},
    {"tensor.curve_a_probability", "NEXUS Micro", "Probabilité A", "Règle la probabilité d’exciter la dérive de A.", "Curve A Excitation Probability", "Sets the chance of exciting drift on curve A."},
    {"tensor.curve_a_deviation", "NEXUS Micro", "Déviation A", "Règle l’amplitude de la dérive de A.", "Curve A Drift Deviation", "Sets the drift deviation of curve A."},
    {"tensor.curve_a_speed", "MICRO CHOICE", "Demi-vie A", "Règle la demi-vie de la dérive de A en noires.", "Curve A Drift Half Life", "Sets the drift half-life of curve A in quarter notes."},
    {"tensor.curve_a_polarity", "MICRO CHOICE", "Polarité A", "Choisit une sortie A unipolaire ou bipolaire.", "Curve A UNI or BI", "Selects unipolar or bipolar output for curve A."},
    {"tensor.curve_a_level", "NEXUS Micro", "Niveau A", "Règle le niveau de sortie de A.", "Curve A Output Level", "Sets the output level of curve A."},
    {"tensor.curve_b_enabled", "INTERRUPTEUR", "Variation B", "Active les variations de la courbe B.", "Curve B Variation Enabled", "Enables variation on curve B."},
    {"tensor.curve_b_probability", "NEXUS Micro", "Probabilité B", "Règle la probabilité d’exciter la dérive de B.", "Curve B Excitation Probability", "Sets the chance of exciting drift on curve B."},
    {"tensor.curve_b_deviation", "NEXUS Micro", "Déviation B", "Règle l’amplitude de la dérive de B.", "Curve B Drift Deviation", "Sets the drift deviation of curve B."},
    {"tensor.curve_b_speed", "MICRO CHOICE", "Demi-vie B", "Règle la demi-vie de la dérive de B en noires.", "Curve B Drift Half Life", "Sets the drift half-life of curve B in quarter notes."},
    {"tensor.curve_b_polarity", "MICRO CHOICE", "Polarité B", "Choisit une sortie B unipolaire ou bipolaire.", "Curve B UNI or BI", "Selects unipolar or bipolar output for curve B."},
    {"tensor.curve_b_level", "NEXUS Micro", "Niveau B", "Règle le niveau de sortie de B.", "Curve B Output Level", "Sets the output level of curve B."},
    {"tensor.curve_c_enabled", "INTERRUPTEUR", "Variation C", "Active les variations de la courbe C.", "Curve C Variation Enabled", "Enables variation on curve C."},
    {"tensor.curve_c_probability", "NEXUS Micro", "Probabilité C", "Règle la probabilité d’exciter la dérive de C.", "Curve C Excitation Probability", "Sets the chance of exciting drift on curve C."},
    {"tensor.curve_c_deviation", "NEXUS Micro", "Déviation C", "Règle l’amplitude de la dérive de C.", "Curve C Drift Deviation", "Sets the drift deviation of curve C."},
    {"tensor.curve_c_speed", "MICRO CHOICE", "Demi-vie C", "Règle la demi-vie de la dérive de C en noires.", "Curve C Drift Half Life", "Sets the drift half-life of curve C in quarter notes."},
    {"tensor.curve_c_polarity", "MICRO CHOICE", "Polarité C", "Choisit une sortie C unipolaire ou bipolaire.", "Curve C UNI or BI", "Selects unipolar or bipolar output for curve C."},
    {"tensor.curve_c_level", "NEXUS Micro", "Niveau C", "Règle le niveau de sortie de C.", "Curve C Output Level", "Sets the output level of curve C."},
    {"tensor.curve_d_enabled", "INTERRUPTEUR", "Variation D", "Active les variations de la courbe D.", "Curve D Variation Enabled", "Enables variation on curve D."},
    {"tensor.curve_d_probability", "NEXUS Micro", "Probabilité D", "Règle la probabilité d’exciter la dérive de D.", "Curve D Excitation Probability", "Sets the chance of exciting drift on curve D."},
    {"tensor.curve_d_deviation", "NEXUS Micro", "Déviation D", "Règle l’amplitude de la dérive de D.", "Curve D Drift Deviation", "Sets the drift deviation of curve D."},
    {"tensor.curve_d_speed", "MICRO CHOICE", "Demi-vie D", "Règle la demi-vie de la dérive de D en noires.", "Curve D Drift Half Life", "Sets the drift half-life of curve D in quarter notes."},
    {"tensor.curve_d_polarity", "MICRO CHOICE", "Polarité D", "Choisit une sortie D unipolaire ou bipolaire.", "Curve D UNI or BI", "Selects unipolar or bipolar output for curve D."},
    {"tensor.curve_d_level", "NEXUS Micro", "Niveau D", "Règle le niveau de sortie de D.", "Curve D Output Level", "Sets the output level of curve D."},
    {"tensor.enabled", "INTERRUPTEUR", "TENSOR On/Off", "Active les notes et les quatre courbes de TENSOR. Sur OFF, le clavier reste actif et les mémoires restent modifiables.", "TENSOR On/Off", "Turns on TENSOR notes and all four curves. When off, you can still play the keyboard and edit the patterns."},
};
static_assert(sizeof(expected) / sizeof(*expected) == 47);

bool fit(SymbioticLook& look, const help::Text& t, help::Lang lang, bool worst) {
  help::Spot s;
  s.caption = "CAPTION";
  s.ref = t.ref;
  s.gest = juce::String(t.family) == "INTERRUPTEUR" ? help::Gest::Switch :
           juce::String(t.family) == "MICRO CHOICE" ? help::Gest::Choice : help::Gest::Knob;
  if (worst) {
    s.gest = help::Gest::Knob;
    s.modulated = true;
    s.states = {help::inactiveLine("no route: depth kept, no effect", lang), help::learnLine(127, lang)};
  }
  const auto tip = help::compose(s, lang);
  const auto text = help::plainText(tip);
  if (text.isEmpty() || !text.contains(juce::String::fromUTF8(lang == help::Lang::Fr ? t.phraseFr : t.phraseEn))) return false;
  for (int i = 0; i < kNumParams; ++i)
    if (text.contains(paramSpec(i).stableId)) return false;
  const auto bounds = look.getTooltipBounds(tip, {2000, 2000}, {0, 0, 4000, 4000});
  const auto layout = SymbioticLook::tooltipLayout(tip);
  const int w = bounds.getWidth(), h = bounds.getHeight();
  if (layout.getWidth() > 360.0f || w != static_cast<int>(std::ceil(layout.getWidth())) + 2 * SymbioticLook::kTooltipPadX ||
      h != static_cast<int>(std::ceil(layout.getHeight())) + 2 * SymbioticLook::kTooltipPadY) return false;
  // Comme RP-FIT-01, laisser 60 px supplémentaires sous le texte et chercher le dernier pixel d'encre.
  juce::Image image(juce::Image::ARGB, w, h + 60, true);
  {
    juce::Graphics g(image);
    look.drawTooltip(g, tip, w, h + 60);
  }
  const auto bg = tok::carbon;
  for (int y = image.getHeight() - 4; y >= 3; --y)
    for (int x = 4; x < w - 4; ++x) {
      const auto c = image.getPixelAt(x, y);
      if (std::abs(static_cast<int>(c.getRed()) - bg.getRed()) + std::abs(static_cast<int>(c.getGreen()) - bg.getGreen()) +
          std::abs(static_cast<int>(c.getBlue()) - bg.getBlue()) > 60) return y <= h - 2;
    }
  return false;
}
}  // namespace tensor_project_help

void testTensorProjectHelp() {
  using namespace tensor_project_help;
  const int before = tk::state().failures;
  SymbioticLook look;
  const auto csv = juce::File::getCurrentWorkingDirectory().getChildFile("docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv");
  juce::StringArray lines;
  csv.readLines(lines);
  int entries = 0, variants = 0, csvEntries = 0, compiledEntries = 0;
  for (const auto& t : help::texts())
    if (juce::String(t.ref).startsWith("tensor.")) ++compiledEntries;
  for (const auto& line : lines)
    if (line.startsWith("tensor.")) ++csvEntries;
  TK_CHECK(csvEntries == 47 && compiledEntries == 47 && SymbioticLook::kTooltipTextMaxW == 360.0f);
  for (const auto& ref : expected) {
    const juce::String id(ref.ref);
    TK_CHECK(id == paramSpec(kNumSoundParams + entries).stableId);
    int inTable = 0, inCsv = 0;
    for (const auto& t : help::texts())
      if (id == t.ref) ++inTable;
    for (const auto& line : lines) {
      if (!line.startsWith(id + ";")) continue;
      ++inCsv;
      const auto cols = juce::StringArray::fromTokens(line, ";", "\"");
      TK_CHECK(cols.size() == 10 && cols[4] == ref.family && cols[5] == juce::String::fromUTF8(ref.nameFr) &&
               cols[6] == juce::String::fromUTF8(ref.phraseFr) && cols[7] == ref.nameEn && cols[8] == ref.phraseEn &&
               cols[9].startsWith(juce::String::fromUTF8("validé")));
    }
    const auto* t = help::find(id);
    TK_CHECK(inTable == 1 && inCsv == 1);
    ++entries;
    if (!TK_CHECK(t != nullptr)) continue;
    TK_CHECK(juce::String(t->family) == ref.family && juce::String::fromUTF8(t->nameFr) == juce::String::fromUTF8(ref.nameFr) &&
             juce::String::fromUTF8(t->phraseFr) == juce::String::fromUTF8(ref.phraseFr) && juce::String(t->nameEn) == ref.nameEn &&
             juce::String(t->phraseEn) == ref.phraseEn);
    for (auto lang : {help::Lang::Fr, help::Lang::En})
      for (bool worst : {false, true}) {
        if (TK_CHECK(fit(look, *t, lang, worst))) ++variants;
        else tk::info("T3-AIDE-01 %s %s variante %d", t->ref, lang == help::Lang::Fr ? "fr" : "en", static_cast<int>(worst));
      }
  }
  TK_CHECK(entries == 47 && variants == 188);
  tk::result("T3-AIDE-01", tk::state().failures == before,
             "%d textes FR/EN (CSV et table), %d variantes de largeur <= 360 px sans coupe ni identifiant interne", entries, variants);
}

namespace tensor_project_r2 {
using namespace sbd;
using Processor = SubdestrucktProcessor;

static PluginState filled(bool full) {
  auto s = defaultState();
  s.bank = "factory:basic";
  s.params[ParamId::WtX] = 0.375f;
  s.streamCounters = {7, 11, 13};
  for (int i = 735; i < 782; ++i) {
    const auto& spec = paramSpec(i);
    s.params[static_cast<ParamId>(i)] = spec.defaultValue == spec.maxValue ? spec.minValue : spec.maxValue;
  }
  s.params[ParamId::TensorMasterSeedHi] = 35243;
  s.params[ParamId::TensorMasterSeedLo] = 52719;
  auto& t = s.tensor;
  t.editFollow = false;
  t.editMemory = 11;
  t.alterAmount = 81;
  t.alterMode = t.curveCharacter = 1;
  t.randomScope = 3;
  t.alterScope = 4;
  t.randomGenerationVersion = "05";
  t.alterGenerationVersion = "02";
  t.compositionState = "0189ABCDEF12345678";
  t.randomV3Config = "245401025021";
  for (int m = 0; m < 16; ++m) {
    tensor::Pattern pattern;
    pattern.length = static_cast<std::uint8_t>(17 + m);
    pattern.steps[0] = static_cast<std::uint8_t>(128 + 36 + m);
    pattern.steps[63] = static_cast<std::uint8_t>(128 + 100 + m);
    pattern.articulation[63] = {127, 99, true, 11};
    for (int c = 0; c < 4; ++c) {
      auto& curve = pattern.curves[c];
      curve.linear = (m & (1 << c)) != 0;
      curve.original[0] = static_cast<std::uint16_t>(1000 + c * 4096 + m);
      curve.original[63] = static_cast<std::uint16_t>(65535 - m - c);
    }
    TK_CHECK(editTensorMemory(t, m, pattern).changed());
  }

  ModRoute ordinary;
  ordinary.source = ModSource::Velocity;
  ordinary.dest = ParamId::WtLevel;
  ordinary.depth = -0.5f;
  ordinary.rate = full ? ModRate::Audio : ModRate::Control;
  TK_CHECK(modAdd(s.mod, ordinary).ok);
  constexpr ModSource curves[]{ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD};
  for (int i = 0; i < (full ? 63 : 12); ++i) {
    ModRoute route;
    route.source = i % 3 == 1 ? ModSource::Lfo1 : curves[i % 4];
    route.via = i % 3 == 0 ? ModSource::Velocity : curves[(i + 1) % 4];
    route.viaAmount = i % 3 == 1 ? 0.0f : 0.25f;
    route.dest = ParamId::WtLevel;
    route.depth = static_cast<float>(1 + i) / 64;
    route.invert = (i % 2 == 0);
    route.smoothMs = 7.5f;
    route.locked = (i == 5);
    route.enabled = full || i != 3;
    route.rate = full && i < 16 ? ModRate::Audio : ModRate::Control;
    TK_CHECK(modAdd(s.mod, route).ok);
  }
  if (full && TK_CHECK(s.mod.routes.size() == 64)) {
    const auto compiled = compileModMatrix(s.mod);
    TK_CHECK(compiled->status[16] == static_cast<unsigned>(ModInactive::AudioRateBudget));
    auto fewer = s.mod;
    fewer.routes.erase(fewer.routes.begin());
    TK_CHECK(compileModMatrix(fewer)->status[15] == static_cast<unsigned>(ModInactive::Active));
  }
  return s;
}

static std::string section(const std::string& text) {
  const auto pos = text.find("\ntensor_begin 2\n");
  if (!TK_CHECK(pos != std::string::npos && text.find("\ntensor_end\nend\n", pos) != std::string::npos)) return {};
  return text.substr(pos);
}

// Lignes brutes et statuts dans l'ordre des liaisons protégées. Ne pas utiliser
// le prédicat de protection du générateur pour construire le témoin.
static std::string protectedLinks(const std::string& text, const ModMatrixState& matrix) {
  const auto compiled = compileModMatrix(matrix);
  std::string signature;
  std::size_t i = 0;
  for (auto pos = text.find("\nmod "); pos != std::string::npos; pos = text.find("\nmod ", pos + 1), ++i) {
    const auto line = text.substr(pos + 1, text.find('\n', pos + 1) - pos - 1);
    if (line.find("tensor.") == std::string::npos) continue;
    if (TK_CHECK(i < compiled->status.size())) signature += line + std::to_string(compiled->status[i]) + "\n";
  }
  TK_CHECK(i == matrix.routes.size());
  return signature;
}

struct Witness final : juce::AudioProcessorParameter::Listener {
  Processor& p;
  PluginState model;
  std::array<int, 47> writes{};
  int gestures = 0;
  std::uint64_t revision = 0;
  std::string raw, links;
  explicit Witness(Processor& processor) : p(processor) {
    for (int i = 735; i < 782; ++i) p.parameters().param(i)->addListener(this);
  }
  ~Witness() override {
    for (int i = 735; i < 782; ++i) p.parameters().param(i)->removeListener(this);
  }
  void parameterValueChanged(int index, float) override {
    if (TK_CHECK(index >= 735 && index < 782)) ++writes[static_cast<std::size_t>(index - 735)];
  }
  void parameterGestureChanged(int, bool) override { ++gestures; }

  void restore(bool full) {
    model = filled(full);
    const auto bytes = encodeState(model, "T3-R2-01");
    raw = section(bytes);
    links = protectedLinks(bytes, model.mod);
    TK_CHECK(!raw.empty() && std::count(links.begin(), links.end(), '\n') == (full ? 63 : 12));
    writes.fill(0);
    p.setStateInformation(bytes.data(), static_cast<int>(bytes.size()));
    TK_CHECK(std::all_of(writes.begin(), writes.end(), [](int n) { return n == 1; }));
    writes.fill(0);
    revision = p.engine().tensorRevision();
    TK_CHECK(revision > 0 && revision % 2 == 0 && !p.canUndo() && !p.canRedo());
    TK_CHECK(check() == model);
  }

  PluginState check(bool guardLinks = true) const {
    const auto current = p.snapshotState();
    const auto& a = current.tensor;
    const auto& b = model.tensor;
    TK_CHECK(std::memcmp(current.params.v.data() + 735, model.params.v.data() + 735, sizeof(float) * 47) == 0);
    TK_CHECK(a.editFollow == b.editFollow && a.editMemory == b.editMemory && a.mutationDistribution == b.mutationDistribution &&
             a.randomGenerationVersion == b.randomGenerationVersion && a.alterGenerationVersion == b.alterGenerationVersion &&
             a.randomV3Config == b.randomV3Config && a.compositionState == b.compositionState &&
             a.randomScope == b.randomScope && a.alterScope == b.alterScope && a.alterMode == b.alterMode &&
             a.alterAmount == b.alterAmount && a.curveCharacter == b.curveCharacter);
    for (std::size_t i = 0; i < 16; ++i)
      TK_CHECK(a.memories[i].pattern == b.memories[i].pattern && a.memories[i].curvesCD == b.memories[i].curvesCD);
    const auto text = encodeState(current, "T3-R2-01");
    TK_CHECK(section(text) == raw);
    if (guardLinks) TK_CHECK(protectedLinks(text, current.mod) == links);
    TK_CHECK(p.engine().tensorRevision() == revision && gestures == 0 &&
             std::all_of(writes.begin(), writes.end(), [](int n) { return n == 0; }));
    return current;
  }

  // Écriture volontaire de l'hôte sans geste de l'éditeur, au milieu de l'historique du son.
  void automate(int swing) {
    auto* a = p.parameters().param(736);
    a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(swing)));
    TK_CHECK(writes[1] == 1);
    writes[1] = 0;
    model.params[ParamId::TensorTimingSwing] = static_cast<float>(swing);
    raw = section(encodeState(model, "T3-R2-01"));
    check();
  }

  void unwind(const PluginState& after) {
    if (after == model) {
      TK_CHECK(!p.canUndo());
      return;
    }
    TK_CHECK(p.canUndo() && p.undo());
    const auto prior = check();
    TK_CHECK(prior == model && !p.canUndo() && p.canRedo());
  }
};

static bool moved(const PluginState& a, const PluginState& b) {
  return !std::equal(a.params.v.begin(), a.params.v.begin() + 735, b.params.v.begin()) ||
         !std::equal(a.params.v.begin()+782,a.params.v.end(),b.params.v.begin()+782) ||
         a.bank != b.bank || a.routes != b.routes || !(a.mod == b.mod);
}

struct Counts { int draws = 0, random = 0, mutate = 0, evolve = 0, evolutions = 0, context = 0, links = 0; };

static void draws(Witness& w, const RandomOptions& options, Counts& counts) {
  auto& p = w.p;
  for (bool mutate : {false, true}) {
    TK_CHECK(w.check() == w.model);
    const bool success = mutate ? p.mutate(options) : p.randomize(options);
    if (!TK_CHECK(success)) tk::info("T3-R2-01 : %s", p.lastMessage().c_str());
    const auto after = w.check();
    if (options.intensity == 0) TK_CHECK(after == w.model);
    if (!options.includeLinks || !options.linkNetworks[2]) TK_CHECK(after.mod == w.model.mod);
    if (!mutate && options.includeWavetable && options.intensity > 0 && options.families[0])
      TK_CHECK(after.bank != w.model.bank);
    for (auto id : options.locks) TK_CHECK(after.params[id] == w.model.params[id]);
    if (moved(w.model, after)) ++(mutate ? counts.mutate : counts.random);
    if (!(after.mod == w.model.mod)) ++counts.links;
    if (options.contextual && p.randomSkippedInactive() > 0) ++counts.context;
    if (success) ++counts.draws;
    w.unwind(after);
  }
}

static void evolve(Witness& w, const RandomOptions& opt, Counts& counts) {
  auto& p = w.p;
  juce::AudioBuffer<float> audio(2, 64);
  juce::MidiBuffer midi;
  for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
    p.evolveStart(opt, mode, 2.0f);
    TK_CHECK(p.evolveRunning() && w.check() == w.model);
    p.serviceMessageThread();
    audio.clear();
    p.processBlock(audio, midi);
    TK_CHECK(w.check() == w.model);
    p.evolveReset();
    TK_CHECK(w.check() == w.model);
    p.serviceMessageThread();
    if (TK_CHECK(w.check() == w.model && p.evolveCommit())) ++counts.evolutions;
    const auto after = w.check();
    TK_CHECK(after.mod == w.model.mod);
    if (moved(w.model, after)) {
      TK_CHECK(after.streamCounters[2] > w.model.streamCounters[2]);
      ++counts.evolve;
    }
    p.evolveStop();
    TK_CHECK(!p.evolveRunning() && w.check() == after);
    w.unwind(after);
  }
}

static Counts combinations(Witness& w) {
  Counts counts;
  for (auto purpose : {RandomContextPurpose::Variation, RandomContextPurpose::ResetInactive}) {
    const auto context = computeRandomContext(w.model, purpose);
    for (int i = 735; i < 782; ++i) TK_CHECK(!context.active(static_cast<ParamId>(i)));
    TK_CHECK(context.active(ParamId::WtLevel));
  }
  constexpr auto families = static_cast<int>(RandomFamily::Count);
  for (auto profile : {RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental, RandomProfile::Custom})
    for (int family = 0; family < families + 2; ++family)
      for (bool context : {false, true}) {
        RandomOptions opt;
        opt.profile = profile;
        opt.contextual = context;
        opt.families.fill(family == families);
        if (family < families) opt.families[static_cast<std::size_t>(family)] = true;
        opt.includeLinks = true;
        opt.linkNetworks.fill(true);
        opt.linkCount = 16;
        for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
          opt.linkMode = mode;
          draws(w, opt, counts);
        }
        evolve(w, opt, counts);
      }
  for (unsigned networks = 0; networks < 8; ++networks)
    for (bool delays : {false, true})
      for (bool enabled : {false, true}) {
        RandomOptions opt;
        opt.families.fill(true);
        opt.includeLinks = enabled;
        opt.includeEnvelopeDelays = delays;
        opt.includeWavetable = true;
        opt.locks = {ParamId::WtLevel, ParamId::DepthOp2Op1, ParamId::TensorPattern};
        for (int i = 0; i < 3; ++i) opt.linkNetworks[static_cast<std::size_t>(i)] = (networks & (1u << i)) != 0;
        draws(w, opt, counts);
      }
  RandomOptions bad;
  bad.includeLinks = true;
  bad.intensity = 0;
  draws(w, bad, counts);
  bad.intensity = 1;
  bad.linkMode = static_cast<RandomLinkMode>(255);
  TK_CHECK(!w.p.randomize(bad) && w.check() == w.model);
  TK_CHECK(!w.p.mutate(bad) && w.check() == w.model);
  TK_CHECK(counts.draws == 4 * (families + 2) * 2 * 3 * 2 + 8 * 2 * 2 * 2 + 2 &&
           counts.random > 0 && counts.mutate > 0 && counts.evolve > 0 && counts.context > 0 && counts.links > 0);
  return counts;
}

static void historyAndPresets(Witness& w) {
  auto& p = w.p;
  RandomOptions opt;
  opt.includeLinks = true;
  opt.linkNetworks.fill(true);
  opt.includeWavetable = true;
  TK_CHECK(p.randomize(opt));
  auto changed = w.check();
  TK_CHECK(moved(w.model, changed) && p.canUndo());
  w.automate(37);
  changed.params[ParamId::TensorTimingSwing] = 37;
  TK_CHECK(w.check() == changed);
  TK_CHECK(p.undo() && w.check() == w.model);
  w.automate(61);
  changed.params[ParamId::TensorTimingSwing] = 61;
  TK_CHECK(p.redo() && w.check() == changed);
  TK_CHECK(p.undo() && w.check() == w.model);

  // Un masque externe ne peut rouvrir le suffixe, même en fournissant des données invalides.
  TK_CHECK(p.transact([](PluginState& s) {
    s.params[ParamId::WtX] = 0.875f;
    s.params[ParamId::TensorTimingSwing] = -23;
    s.tensor.memories[0].pattern = "B5";
    return true;
  }, "T3-R2-01"));
  const auto masked = w.check();
  TK_CHECK(masked.params[ParamId::WtX] == 0.875f);
  w.unwind(masked);
  TK_CHECK(p.setBank("factory:harmonic") && w.check().bank == "factory:harmonic");
  TK_CHECK(p.generateBank(WtProcedure::PulseWidth, 2, 1, 123, 0.5));
  const auto generated = w.check();
  TK_CHECK(generated.bank.rfind("user:", 0) == 0 && generated.bankRaw.size() == 4096);
  TK_CHECK(p.undo() && w.check().bank == "factory:harmonic");
  TK_CHECK(p.redo() && w.check() == generated);
  TK_CHECK(p.savePreset("TensorR2", {}) && !p.dirty());
  TK_CHECK(w.check() == generated);
  // Seul le son doit peser dans l'indicateur du preset. Pas de geste de
  // l'éditeur ici, afin d'éprouver le calcul après une automation du son.
  w.automate(23);
  TK_CHECK(!p.dirty());
  auto* x = p.parameters().param(idx(ParamId::WtX));
  const auto old = x->getValue();
  x->setValueNotifyingHost(0.875f);
  TK_CHECK(p.dirty());
  w.check();
  x->setValueNotifyingHost(old);
  TK_CHECK(!p.dirty());
  const auto expected = w.check();
  TK_CHECK(expected.params[ParamId::WtX] == generated.params[ParamId::WtX]);
  bool factory = false, user = false;
  const auto entries = p.presets();
  for (const auto& entry : entries)
    if (entry.factory && entry.name == "Cross Metal") {
      factory = p.loadPreset(entry);
      TK_CHECK(factory && moved(expected, w.check(false)));
    }
  for (const auto& entry : entries)
    if (!entry.factory && entry.name == "TensorR2") {
      user = p.loadPreset(entry);
      TK_CHECK(user && w.check() == expected);
    }
  TK_CHECK(factory && user);
  p.loadDefaultPreset();
  const auto init = w.check(false);
  auto expectedInit = defaultState();
  expectedInit.params[ParamId::OutLimiter] = 1.f;
  TK_CHECK(encodeState(init, "Init", StateScope::Preset) == encodeState(expectedInit, "Init", StateScope::Preset));
  TK_CHECK(moved(expected, init));
}

static void run(const juce::File& dir) {
  auto p = std::make_unique<Processor>(dir.getFullPathName().toStdString());
  p->prepareToPlay(48000, 64);
  Witness w(*p);
  w.restore(false);
  auto counts = combinations(w);
  historyAndPresets(w);
  w.restore(true);
  for (bool context : {false, true})
    for (auto mode : {RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate}) {
      RandomOptions opt;
      opt.contextual = context;
      opt.includeLinks = true;
      opt.linkNetworks = {false, false, true};
      opt.linkMode = mode;
      opt.linkCount = 16;
      draws(w, opt, counts);
    }
  TK_CHECK(counts.draws == 558 && counts.evolutions == 160);
  tk::info("T3-R2-01 : %d operations, son effectivement modifie par Randomize %d, Mutate %d, Evolve %d, "
           "matrice variee %d, cas avec inactifs %d", counts.draws, counts.random, counts.mutate, counts.evolve,
           counts.links, counts.context);
}
}  // namespace tensor_project_r2

void testTensorProjectR2() {
  const int before = tk::state().failures;
  const auto dir = juce::File::createTempFile(".tensor-r2");
  if (TK_CHECK(dir.createDirectory().wasOk())) {
    tensor_project_r2::run(dir);
    TK_CHECK(dir.deleteRecursively());
  }
  tk::result("T3-R2-01", tk::state().failures == before,
             "558 Randomize/Mutate, 160 Evolve, 4 profils, toutes familles et masques, 17e Audio, historiques, banque, "
             "preset, Init, aucune notification ni publication TENSOR par le son");
}

namespace tensor_project_edit {
using namespace sbd;
using tensor_project_host::Machine;
using tensor_project_store::Notifications;
using tensor_project_store::save;
using Processor = SubdestrucktProcessor;
using Id = ParamId;
using Status = TensorStatus;
enum class Mode { Follow, Freeze, Manual, Resume };
enum class Action { Edit, Random, Alter, Paste };

static TensorMemory encoded(const tensor::Pattern& pattern) {
  char b[tensor::encodedSize + 1], c[tensor::extraCurvesSize + 1];
  tensor::encodePattern(pattern, b);
  tensor::encodeExtraCurves(pattern, c);
  return {b, c};
}

// Le témoin part du document antérieur et des entrées natives V6/V3.
// Il ne passe ni par le dispatch du produit ni par ses transactions.
static std::uint64_t predict(PluginState& expected, int target, Action action) {
  auto& state = expected.tensor;
  auto& memory = state.memories[static_cast<std::size_t>(target)];
  tensor::Pattern original, candidate;
  tensor::CompositionState initial{}, next{};
  tensor::RandomV3Config config;
  TK_CHECK(state.randomGenerationVersion == "06" && state.alterGenerationVersion == "03");
  TK_CHECK(memory.decode(original));
  TK_CHECK(tensor::decodeComposition(state.compositionState.data(), static_cast<unsigned>(state.compositionState.size()), initial));
  TK_CHECK(tensor::decodeRandomV3Config(state.randomV3Config.data(), state.randomV3Config.size(), config));
  const auto seed = static_cast<std::uint32_t>(expected.params[Id::TensorMasterSeedHi]) * 65536u +
                    static_cast<std::uint32_t>(expected.params[Id::TensorMasterSeedLo]);
  const auto character = static_cast<tensor::CurveCharacter>(state.curveCharacter);
  std::uint64_t derived = 0;
  if (action == Action::Random) {
    TK_CHECK(tensor::deriveComposition(seed, initial, derived));
    TK_CHECK(tensor::generateRandomPatternV6(original, derived, config,
             static_cast<tensor::CompositionScope>(state.randomScope), character, candidate));
    next = {initial.counter + 1, initial.version};
  } else {
    TK_CHECK(tensor::alterPatternV3(original, memory.pattern.size(), seed, initial, config,
             static_cast<tensor::CompositionScope>(state.alterScope), static_cast<tensor::AlterMode>(state.alterMode),
             character, static_cast<unsigned>(state.alterAmount), candidate, next) == tensor::AlterResult::Changed);
  }
  const auto before = encoded(original), after = encoded(candidate);
  TK_CHECK(!(before == after) && next.counter == initial.counter + 1 && next.version == initial.version);
  if (before.pattern != after.pattern) memory.pattern = after.pattern;
  if (before.curvesCD != after.curvesCD) memory.curvesCD = after.curvesCD;
  char counter[tensor::compositionStateSize + 1];
  tensor::encodeComposition(next, counter);
  state.compositionState = counter;
  return derived;
}

struct Bench {
  Machine machine;
  Processor& p = machine.p;
  Notifications notifications{p};

  explicit Bench(int first) {
    machine.prepare(first);
    machine.stop();
    machine.process(64);
  }

  template <class F>
  void publish(const PluginState& expected, F action) {
    const auto revision = machine.e.tensorRevision();
    notifications.clear();
    TK_CHECK(action());
    TK_CHECK((revision & 1u) == 0 && machine.e.tensorRevision() == revision + 2);
    TK_CHECK(notifications.dirty == 1 && notifications.counts(0, 0));
    TK_CHECK(p.snapshotState() == expected && p.canUndo());
  }

  template <class F>
  void unchanged(F action) {
    const auto state = p.snapshotState();
    const auto revision = machine.e.tensorRevision();
    const auto undo = p.undoLabel(), redo = p.redoLabel();
    const bool canUndo = p.canUndo(), canRedo = p.canRedo();
    notifications.clear();
    TK_CHECK(action());
    TK_CHECK(machine.e.tensorRevision() == revision && notifications.dirty == 0 && notifications.counts(0, 0));
    TK_CHECK(p.snapshotState() == state && p.canUndo() == canUndo && p.canRedo() == canRedo &&
             p.undoLabel() == undo && p.redoLabel() == redo);
  }

  void select(int target) {
    auto expected = p.snapshotState();
    expected.tensor.editMemory = target;
    expected.tensor.editFollow = false;
    publish(expected, [&] { return p.selectTensorMemory(target); });
    TK_CHECK(p.tensorEditTarget() == target);
  }

  void follow(bool enable) {
    auto expected = p.snapshotState();
    const int playing = p.tensorPlaying();
    if (!enable) expected.tensor.editMemory = playing;
    expected.tensor.editFollow = enable;
    publish(expected, [&] { return p.setTensorFollow(enable); });
    TK_CHECK(p.tensorEditTarget() == playing);
  }

  void copy() {
    unchanged([&] { return p.copyTensor().status == Status::Copied; });
  }

  void block(int lot) {
    // 256 lots de 64 échantillons par noire, mesure 4/4. Temps et PPQ exacts.
    juce::AudioPlayHead::PositionInfo pos;
    pos.setBpm(60.0 * 48000 / (256 * 64));
    pos.setIsPlaying(true);
    pos.setTimeInSamples(lot * 64);
    pos.setPpqPosition(lot / 256.0);
    pos.setPpqPositionOfLastBarStart(4.0 * (lot / 1024));
    machine.host.data = pos;
    machine.process(64);
  }

  void commit(const Processor::TensorEdit& edit, int target, Action action, const TensorMemory& captured) {
    TK_CHECK(edit.target() == target);
    auto expected = p.snapshotState();
    auto& memory = expected.tensor.memories[static_cast<std::size_t>(target)];
    tensor::Pattern original, pattern;
    TK_CHECK(memory.decode(original) && edit.read(pattern) && encoded(original) == encoded(pattern));
    if (action == Action::Edit) {
      // Plusieurs champs, y compris les pas masqués et les deux blocs, en une transaction.
      pattern.length = 7;
      pattern.steps[0] = static_cast<std::uint8_t>(128 + 70 + target);
      pattern.articulation[0] = {106, 31, true, 93};
      pattern.steps[63] ^= 1;
      pattern.curves[2].linear = !pattern.curves[2].linear;
      pattern.curves[3].original[63] ^= 0x1234;
      memory = encoded(pattern);
      publish(expected, [&] { return p.editTensor(edit, pattern).changed(); });
    } else if (action == Action::Paste) {
      TK_CHECK(!(memory == captured));
      memory = captured;
      publish(expected, [&] { return p.pasteTensor(edit).changed(); });
    } else {
      const auto derived = predict(expected, target, action);
      publish(expected, [&] {
        const auto result = p.composeTensor(edit, action == Action::Random ? TensorAction::Random : TensorAction::Alter);
        return result.changed() && result.derived == derived;
      });
    }
  }

  void crossing(int target, Mode mode, Action action, const TensorMemory& captured) {
    if (!p.snapshotState().tensor.editFollow) follow(true);
    const int first = mode == Mode::Manual ? (target + 2) % 16 : target;
    const int requested = (target + 3) % 16, last = (target + 4) % 16;
    machine.stop();
    machine.set(Id::TensorPattern, first);
    machine.process(64);
    TK_CHECK(p.tensorPlaying() == first && p.tensorPending() == -1 && p.tensorEditTarget() == first);
    block(1021);
    machine.set(Id::TensorPattern, requested);
    block(1022);
    TK_CHECK(p.tensorPlaying() == first && p.tensorPending() == requested && p.tensorEditTarget() == first);
    if (mode == Mode::Freeze) follow(false);
    if (mode == Mode::Manual) select(target);
    if (mode == Mode::Resume) {
      select((target + 5) % 16);
      follow(true);
    }
    const bool follows = mode == Mode::Follow || mode == Mode::Resume;
    TK_CHECK(p.snapshotState().tensor.editFollow == follows && p.tensorEditTarget() == target);
    const auto revision = machine.e.tensorRevision();
    auto automated = p.snapshotState();
    automated.params[Id::TensorPattern] = static_cast<float>(last);
    const auto edit = p.beginTensorEdit();
    TK_CHECK(edit.target() == target);
    // Le choix automatisé change encore après le début du geste, avant la frontière.
    machine.set(Id::TensorPattern, last);
    block(1023);
    TK_CHECK(p.tensorPlaying() == first && p.tensorPending() == last && p.tensorEditTarget() == target);
    block(1024);
    TK_CHECK(machine.bridge.sequencer().running && p.tensorPlaying() == last && p.tensorPending() == -1 &&
             p.tensorEditTarget() == (follows ? last : target) && machine.e.tensorRevision() == revision &&
             p.snapshotState() == automated);
    commit(edit, target, action, captured);
    TK_CHECK(p.parameters().base(idx(Id::TensorPattern)) == last && p.tensorEditTarget() == (follows ? last : target));
    block(1025);
    TK_CHECK(machine.e.tensorGeneration() == revision + 2 && p.tensorPlaying() == last && p.tensorPending() == -1);
    // L'image effectivement installée doit aussi conserver les quinze autres mémoires.
    const auto state = p.snapshotState();
    for (int i = 0; i < 16; ++i) {
      tensor::Pattern want;
      TK_CHECK(state.tensor.memories[static_cast<std::size_t>(i)].decode(want) &&
               encoded(want) == encoded(machine.bridge.sequencer().patterns[i]));
    }
    p.serviceMessageThread();
  }
};

static void allTargets(int& completed, int& recalled) {
  for (int target = 0; target < 16; ++target) {
    Bench a(40);
    auto& p = a.p;
    const int source = (target + 1) % 16;
    a.machine.set(Id::TensorPattern, source);
    a.machine.process(64);
    TK_CHECK(p.tensorEditTarget() == source);
    a.copy();
    const auto captured = p.snapshotState().tensor.memories[static_cast<std::size_t>(source)];
    const auto revision = a.machine.e.tensorRevision();
    TK_CHECK(p.setTensorSeed(0x89ABCDEFu) && a.machine.e.tensorRevision() == revision + 2);
    auto expected = p.snapshotState();
    TK_CHECK(expected.params[Id::TensorMasterSeedHi] == 35243 && expected.params[Id::TensorMasterSeedLo] == 52719);
    auto options = p.tensorComposition();
    options.randomV3Config = expected.tensor.randomV3Config = "29510001421C";
    options.alterScope = expected.tensor.alterScope = 6;  // D uniquement, RANDOM reste sur ALL
    options.alterAmount = expected.tensor.alterAmount = 67;
    options.curveCharacter = expected.tensor.curveCharacter = 1;
    a.publish(expected, [&] { return p.setTensorComposition(options); });
    for (auto mode : {Mode::Follow, Mode::Freeze, Mode::Manual, Mode::Resume})
      for (auto action : {Action::Edit, Action::Random, Action::Alter, Action::Paste}) {
        const auto before = tk::state().failures;
        a.crossing(target, mode, action, captured);
        if (tk::state().failures == before) ++completed;
        else tk::info("T3-EDIT-01 : cible %d, suivi %d, action %d", target, static_cast<int>(mode), static_cast<int>(action));
      }
    // EDIT manuel différent du Pattern enregistré. Le presse-papiers et la lecture ne sont pas sauvegardés.
    a.select(target);
    const auto stored = p.snapshotState();
    const auto bytes = save(p);
    Bench b(72);
    b.copy();
    tensor_project_store::restore(b.p, b.notifications, bytes, stored);
    b.machine.process(64);
    TK_CHECK(b.p.tensorPlaying() == (target + 4) % 16 && b.p.tensorEditTarget() == target &&
             b.p.tensorPending() == -1 && save(b.p) == bytes);
    b.unchanged([&] { return b.p.pasteTensor(b.p.beginTensorEdit()).status == Status::Empty; });
    for (auto action : {Action::Random, Action::Alter}) {
      const auto before = tk::state().failures;
      a.commit(p.beginTensorEdit(), target, action, captured);
      b.commit(b.p.beginTensorEdit(), target, action, captured);
      TK_CHECK(p.snapshotState() == b.p.snapshotState() && save(p) == save(b.p));
      if (tk::state().failures == before) ++recalled;
    }
  }
}

static void isolationAndRefusals() {
  Bench a(40), b(72);
  auto& p = a.p;
  const auto capturedA = p.snapshotState().tensor.memories[0];
  b.commit(b.p.beginTensorEdit(), 0, Action::Edit, {});
  const auto capturedB = b.p.snapshotState().tensor.memories[0];
  TK_CHECK(capturedA.pattern != capturedB.pattern && capturedA.curvesCD.empty() && !capturedB.curvesCD.empty());
  a.copy();
  b.unchanged([&] { return b.p.pasteTensor(b.p.beginTensorEdit()).status == Status::Empty; });
  b.copy();
  a.unchanged([&] { return p.pasteTensor(p.beginTensorEdit()).status == Status::SameSource; });
  const auto stale = p.beginTensorEdit();
  a.commit(p.beginTensorEdit(), 0, Action::Edit, capturedA);
  a.unchanged([&] { return p.composeTensor(stale, TensorAction::Random).status == Status::Invalid; });
  a.select(6);
  b.select(6);
  a.commit(p.beginTensorEdit(), 6, Action::Paste, capturedA);
  b.commit(b.p.beginTensorEdit(), 6, Action::Paste, capturedB);
  a.unchanged([&] { return p.pasteTensor(p.beginTensorEdit()).status == Status::NoChange; });
  a.unchanged([&] { return !p.selectTensorMemory(-1); });
  a.unchanged([&] { return !p.selectTensorMemory(16); });
  a.unchanged([&] { return !p.selectTensorMemory(6); });
  a.unchanged([&] { return !p.setTensorFollow(false); });
  const auto edit = p.beginTensorEdit();
  tensor::Pattern pattern;
  TK_CHECK(edit.read(pattern));
  a.unchanged([&] { return p.editTensor(edit, pattern).status == Status::NoChange; });
  pattern.length = 0;
  a.unchanged([&] { return p.editTensor(edit, pattern).status == Status::Invalid; });
  auto invalid = p.tensorComposition();
  invalid.alterAmount = 101;
  a.unchanged([&] { return !p.setTensorComposition(invalid); });
  b.unchanged([&] { return b.p.composeTensor(edit, TensorAction::Random).status == Status::Invalid; });
  // Même contenu documentaire, nouveau projet : seule l'identité de la révision change.
  const auto saved = save(p);
  tensor_project_store::restore(p, a.notifications, saved, p.snapshotState());
  a.unchanged([&] { return p.composeTensor(edit, TensorAction::Random).status == Status::Invalid; });
  a.unchanged([&] { return p.pasteTensor(p.beginTensorEdit()).status == Status::Empty; });
}
}  // namespace tensor_project_edit

void testTensorProjectEdit() {
  const auto before = tk::state().failures;
  int completed = 0, recalled = 0;
  tensor_project_edit::allTargets(completed, recalled);
  tensor_project_edit::isolationAndRefusals();
  TK_CHECK(completed == 16 * 4 * 4 && recalled == 16 * 2);
  tk::result("T3-EDIT-01", tk::state().failures == before,
             "16 mémoires x 4 suivis x 4 actions : %d/256 bascules PLAY, %d/32 tirages après rappel DAW, "
             "publications, presse-papiers locaux et refus", completed, recalled);
}

namespace tensor_project_r3 {
using namespace sbd;
using Processor = SubdestrucktProcessor;
using tensor_project_store::Notifications;
using tensor_project_r2::protectedLinks;

// Les écritures à valeur égale sont observées par Notifications. Surveiller
// également les ouvertures et fermetures de gestes sans changement de valeur.
struct Witness final : juce::AudioProcessorParameter::Listener {
  Processor& p;
  Notifications& meter;
  const PluginState sound;
  const std::string preset, links, name, identity;
  const bool dirty, authorized, suspended;
  std::array<float, 788> normalized{};
  int gestures = 0;

  Witness(Processor& processor, Notifications& n)
      : p(processor), meter(n), sound(p.snapshotState()), preset(p.encodeCurrentState(StateScope::Preset)),
        links(protectedLinks(preset, sound.mod)), name(p.presetName()), identity(p.currentPresetIdentity()),
        dirty(p.dirty()), authorized(p.autonomyAuthorized()), suspended(p.autonomySuspended()) {
    static_assert(kNumSoundParams == 735);
    for (int i = 0; i < 788; ++i) if (soundIndex(i)) {
      auto* a = p.parameters().param(i);
      normalized[static_cast<std::size_t>(i)] = a->getValue();
      a->addListener(this);
    }
    meter.clear();  // Après le témoin positif de restauration. Cumul jusqu'à la fin du scénario.
  }
  ~Witness() override {
    for (int i = 0; i < 788; ++i) if (soundIndex(i)) p.parameters().param(i)->removeListener(this);
  }
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool) override { ++gestures; }

  PluginState check() const {
    const auto now = p.snapshotState();
    TK_CHECK(std::memcmp(now.params.v.data(), sound.params.v.data(), 735 * sizeof(float)) == 0);
    bool same = true;
    for (int i = 0; i < 788; ++i) if (soundIndex(i))
      same &= p.parameters().param(i)->getValue() == normalized[static_cast<std::size_t>(i)];
    TK_CHECK(std::memcmp(now.params.v.data()+782,sound.params.v.data()+782,6*sizeof(float))==0);
    TK_CHECK(std::all_of(meter.writes.begin()+782,meter.writes.end(),[](int n){return n==0;}));
    TK_CHECK(same && gestures == 0 && std::all_of(meter.writes.begin(), meter.writes.begin() + 735,
                                                 [](int count) { return count == 0; }));
    TK_CHECK(now.nextRouteId == sound.nextRouteId && now.routes == sound.routes && now.mod == sound.mod);
    TK_CHECK(now.bank == sound.bank && now.bankName == sound.bankName && now.bankRaw == sound.bankRaw &&
             now.bankNx == sound.bankNx && now.bankNy == sound.bankNy && p.currentBank() == sound.bank);
    TK_CHECK(now.seed == sound.seed && now.streamCounters == sound.streamCounters &&
             now.lfoCurves == sound.lfoCurves && now.macroNames == sound.macroNames &&
             now.instance == sound.instance && now.captures == sound.captures);
    TK_CHECK(p.presetName() == name && p.currentPresetIdentity() == identity && p.dirty() == dirty &&
             p.autonomyAuthorized() == authorized && p.autonomySuspended() == suspended);
    const auto bytes = p.encodeCurrentState(StateScope::Preset);
    TK_CHECK(bytes == preset && protectedLinks(bytes, now.mod) == links);
    return now;
  }

  void history(const PluginState& before, const PluginState& after) const {
    TK_CHECK(before != after && p.canUndo() && p.undo());
    TK_CHECK(check() == before);
    TK_CHECK(p.canRedo() && p.redo());
    TK_CHECK(check() == after);
  }
};

static void block(Processor& p) {
  juce::AudioBuffer<float> audio(2, 64);
  audio.clear();
  juce::MidiBuffer midi;
  p.processBlock(audio, midi);
  TK_CHECK(midi.isEmpty());
}

static void reset(Witness& w) {
  using A = TensorTestAccess;
  auto& p = w.p;
  const auto& engine = p.engine();
  const auto& seq = A::bridge(engine).sequencer();
  p.requestTensorRun();
  block(p);
  TK_CHECK(seq.localRun && p.tensorPlaying() == 9 && A::held(engine, 57, true) && A::gate(engine));
  TK_CHECK(w.check() == w.sound);
  p.requestTensorResync();
  block(p);
  TK_CHECK(seq.resyncState == tensor::ResyncState::Pending && A::held(engine, 57, true));
  TK_CHECK(w.check() == w.sound);
  const auto attacks = A::retriggers(engine);
  p.requestTensorReset();
  for (int i = 0; i < 2; ++i) {
    block(p);
    TK_CHECK(seq.resyncState == tensor::ResyncState::Idle && !A::gate(engine) &&
             !A::held(engine, 57, true) && A::retriggers(engine) == attacks);
    TK_CHECK(w.check() == w.sound);
  }
  block(p);
  TK_CHECK(A::gate(engine) && A::held(engine, 57, true) && A::retriggers(engine) == attacks + 1);
  TK_CHECK(w.check() == w.sound);
  p.requestTensorRun();
  block(p);
  TK_CHECK(!seq.localRun && !A::gate(engine) && w.check() == w.sound);
}

static void edits(Witness& w) {
  auto& p = w.p;
  TK_CHECK(!p.setTensorParameter(ParamId::WtLevel, 0.25f) && w.check() == w.sound);
  TK_CHECK(p.setTensorSeed(0x89abcdefu));
  const auto seeded = w.check();
  TK_CHECK(seeded.params[ParamId::TensorMasterSeedHi] == 35243 && seeded.params[ParamId::TensorMasterSeedLo] == 52719);
  w.history(w.sound, seeded);
  TK_CHECK(!p.setTensorSeed(0x89abcdefu) && w.check() == seeded);
  TK_CHECK(p.setTensorParameter(ParamId::TensorTimingSwing, 23));
  TK_CHECK(w.check().params[ParamId::TensorTimingSwing] == 23);
  TK_CHECK(p.setTensorFollow(true) && w.check().tensor.editFollow);
  TK_CHECK(p.selectTensorMemory(6) && w.check().tensor.editMemory == 6 && p.tensorEditTarget() == 6);
  const auto prior = w.check();
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::Empty && w.check() == prior);
  tensor::Pattern pattern;
  pattern.length = 0;
  TK_CHECK(p.editTensor(p.beginTensorEdit(), pattern).status == TensorStatus::Invalid && w.check() == prior);

  // Même vecteur d'entrée que T3-SCOPE-01, y compris les pas masqués et C/D.
  pattern.length = 16;
  for (int i = 0; i < 64; ++i) {
    pattern.steps[i] = static_cast<std::uint8_t>((i % 3 ? 128 : 0) | (40 + 5 * i % 40));
    pattern.articulation[i] = {static_cast<std::uint8_t>(1 + i), static_cast<std::uint8_t>(1 + (17 * i) % 99),
                               i % 4 == 1, static_cast<std::uint8_t>((13 * i) % 101)};
    for (int c = 0; c < 4; ++c)
      pattern.curves[c].original[i] = static_cast<std::uint16_t>(i * 2654435761u + c * 977u);
  }
  pattern.curves[1].linear = pattern.curves[3].linear = true;
  TK_CHECK(p.editTensor(p.beginTensorEdit(), pattern).changed());
  const auto edited = w.check();
  TK_CHECK(!(prior.tensor.memories[6] == edited.tensor.memories[6]));
  w.history(prior, edited);
  TK_CHECK(p.copyTensor().status == TensorStatus::Copied && w.check() == edited);
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::SameSource && w.check() == edited);
  TK_CHECK(p.selectTensorMemory(7));
  const auto destination = w.check();
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).changed());
  const auto pasted = w.check();
  TK_CHECK(pasted.tensor.memories[7] == edited.tensor.memories[6]);
  w.history(destination, pasted);
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::NoChange && w.check() == pasted);
}

static void composition(Witness& w) {
  auto& p = w.p;
  TensorCompositionOptions options;
  options.randomV3Config = "304800003C14";
  int changed = 0;
  for (int scope = 0; scope < 7; ++scope) {
    options.randomScope = options.alterScope = scope;
    TK_CHECK(p.setTensorComposition(options));
    const auto before = w.check();
    TK_CHECK(before.tensor.randomScope == scope && before.tensor.alterScope == scope &&
             before.tensor.compositionState == "010000000000000029");
    for (auto action : {TensorAction::Random, TensorAction::Alter}) {
      const auto edit = p.beginTensorEdit();
      TK_CHECK(edit.target() == 7);
      if (TK_CHECK(p.composeTensor(edit, action).changed())) ++changed;
      const auto after = w.check();
      TK_CHECK(!(after.tensor.memories[7] == before.tensor.memories[7]) &&
               after.tensor.compositionState == "01000000000000002A");
      w.history(before, after);
      TK_CHECK(p.undo() && w.check() == before);  // Point de départ identique pour les 14 tirages.
    }
  }
  TK_CHECK(changed == 14);
  options.randomV3Config = "3D3D00003214";  // 61 seul, hors gamme de do majeur.
  options.randomScope = options.alterScope = 1;
  options.alterAmount = 0;
  TK_CHECK(p.setTensorComposition(options));
  const auto refused = w.check();
  const auto writes = w.meter.writes;
  const auto dirty = w.meter.dirty;
  TK_CHECK(p.composeTensor(p.beginTensorEdit(), TensorAction::Random).status == TensorStatus::NoNote);
  TK_CHECK(w.check() == refused);
  TK_CHECK(p.composeTensor(p.beginTensorEdit(), TensorAction::Alter).status == TensorStatus::NoChange);
  TK_CHECK(w.check() == refused && w.meter.writes == writes && w.meter.dirty == dirty);
}

static void run(const juce::File& dir, bool modified) {
  tensor_project_host::Position host;
  juce::AudioPlayHead::PositionInfo pos;
  pos.setBpm(120);
  pos.setTimeInSamples(0);
  pos.setPpqPosition(0);
  pos.setIsPlaying(false);
  host.data = pos;
  auto proc = std::make_unique<Processor>(dir.getFullPathName().toStdString());
  auto& p = *proc;
  Notifications meter(p);
  auto state = tensor_project_store::document();
  state.mod = tensor_project_r2::filled(modified).mod;
  state.seed = 0x1234567887654321ULL;
  state.instance.quality = Quality::High;
  state.instance.droneRestore = true;
  state.macroNames[1] = "Temoin";
  state.lfoCurves[1] = CurvePoints{3, {0, 0.25f, 1}, {-1.0f, 0.5f, 1.0f}};
  state.captures.push_back({0, 0, 48000.0, 64, std::vector<float>(128, 0.125f)});
  for (int i = 735; i < 782; ++i) state.params.v[static_cast<std::size_t>(i)] = paramSpec(i).defaultValue;
  state.params[ParamId::TensorEnabled] = 1;
  state.params[ParamId::TensorPattern] = 9;
  state.tensor.compositionState = "010000000000000029";
  tensor_project_store::restore(p, meter, encodeState(state, "T3-R3-01"), state);
  TK_CHECK(p.generateBank(WtProcedure::PulseWidth, 2, 1, 123, 0.5));
  TK_CHECK(p.savePreset(modified ? "TensorR3B" : "TensorR3A", {}) && !p.dirty());
  p.setPlayHead(&host);
  p.prepareToPlay(48000, 64);
  if (modified) p.parameters().param(idx(ParamId::WtX))->setValueNotifyingHost(0.875f);
  else p.authorizeAutonomy();
  block(p);
  Witness w(p, meter);
  TK_CHECK(!w.identity.empty() && w.dirty == modified && w.authorized == !modified && w.suspended == modified);
  TK_CHECK(w.sound.bankRaw.size() == 4096 && w.sound.captures == state.captures && w.sound.instance == state.instance &&
           w.sound.seed == state.seed && w.sound.streamCounters == state.streamCounters && w.sound.mod == state.mod);
  TK_CHECK(std::count(w.links.begin(), w.links.end(), '\n') == (modified ? 63 : 12));
  if (!modified) reset(w);
  edits(w);
  composition(w);
  block(p);
  w.check();
  TK_CHECK(meter.dirty > 0 && meter.writes[idx(ParamId::TensorMasterSeedHi)] > 0 &&
           meter.writes[idx(ParamId::TensorMasterSeedLo)] > 0);
  p.setPlayHead(nullptr);
}
}  // namespace tensor_project_r3

void testTensorProjectR3() {
  const int before = tk::state().failures;
  const auto dir = juce::File::createTempFile(".tensor-r3");
  if (TK_CHECK(dir.createDirectory().wasOk())) {
    for (bool modified : {false, true}) tensor_project_r3::run(dir, modified);
    TK_CHECK(dir.deleteRecursively());
  }
  tk::result("T3-R3-01", tk::state().failures == before,
             "735 + 6 parametres ecoutes, preset propre et modifie, autorisation et suspension, banque, capture, "
             "12 et 63 liaisons protegees, Reset en lecture, graine, edition, collage, 2 x 14 compositions, refus, Undo/Redo");
}

namespace tensor_project_undo {
using namespace sbd;
using tensor_project_store::Notifications;
using tensor_project_store::Processor;
using tensor_project_store::document;
using tensor_project_store::restore;
using tensor_project_store::save;

static void verify(const Processor& p, const PluginState& expected) {
  const auto current = p.snapshotState();
  TK_CHECK(current == expected && encodeState(current, "T3-UNDO-01") == encodeState(expected, "T3-UNDO-01"));
  // Tirages témoins sur deux copies. Le prochain RANDOM doit rester reproductible
  // après chaque déplacement du curseur, sans faire avancer le projet.
  auto next = current.tensor, control = expected.tensor;
  const auto a = sbd::composeTensor(next, 6, tensorSeed(current.params), TensorAction::Random);
  const auto b = sbd::composeTensor(control, 6, tensorSeed(expected.params), TensorAction::Random);
  TK_CHECK(a.changed() && b.changed() && a.derived == b.derived && next == control);
}

static void chronology() {
  tensor_project_host::Machine machine;
  auto& p = machine.p;
  Notifications n(p);
  auto model = document();
  model.tensor.editFollow = true;
  model.tensor.alterScope = 6;  // CV D
  model.tensor.alterAmount = 100;
  restore(p, n, encodeState(model, "T3-UNDO-01"), model);
  machine.stop();
  p.setPlayHead(&machine.host);
  p.prepareToPlay(48000, 64);
  machine.process(64);
  n.clear();
  TK_CHECK(p.tensorEditTarget() == 9 && p.copyTensor().status == TensorStatus::Copied);
  TK_CHECK(n.dirty == 0 && n.counts(0, 0));
  machine.set(ParamId::TensorPattern, 6);
  model.params[ParamId::TensorPattern] = 6;
  machine.process(64);
  TK_CHECK(p.tensorEditTarget() == 6 && !p.canUndo() && !p.canRedo());
  std::vector<PluginState> steps{model};
  std::vector<std::string> labels;
  int callbacks = 0;
  p.setStateListener([&] { ++callbacks; });
  auto clear = [&] { n.clear(); callbacks = 0; };
  auto checkTensor = [&](const PluginState& from, const PluginState& to) {
    TK_CHECK(n.dirty == 1 && callbacks == 1);
    for (int i = 0; i < kNumParams; ++i) {
      const auto id = static_cast<ParamId>(i);
      const int writes = isTensorParam(id) && from.params[id] != to.params[id] ? 1 : 0;
      TK_CHECK(n.writes[static_cast<std::size_t>(i)] == writes);
    }
  };
  auto remember = [&](bool tensorAction) {
    verify(p, model);
    TK_CHECK(p.canUndo() && !p.canRedo() && !p.undoLabel().empty());
    if (tensorAction) checkTensor(steps.back(), model);
    labels.push_back(p.undoLabel());
    steps.push_back(model);
    clear();
  };
  clear();
  auto* level = p.parameters().param(idx(ParamId::WtLevel));
  level->beginChangeGesture();
  level->setValueNotifyingHost(0.25f);
  level->setValueNotifyingHost(0.5f);
  level->endChangeGesture();
  model.params[ParamId::WtLevel] = 0.5f;
  TK_CHECK(n.dirty == 1 && n.writes[idx(ParamId::WtLevel)] == 2);
  remember(false);

  auto draw = [&](TensorAction action) {
    const auto expected = sbd::composeTensor(model.tensor, 6, tensorSeed(model.params), action);
    const auto result = p.composeTensor(p.beginTensorEdit(), action);
    TK_CHECK(expected.changed() && result.changed() && expected.derived == result.derived);
    remember(true);
  };
  draw(TensorAction::Random);
  TK_CHECK(model.tensor.compositionState == "010000000000000080");
  TK_CHECK(p.generateBank(WtProcedure::PulseWidth, 2, 1, 123, 0.5));
  const auto bank = p.snapshotState();
  TK_CHECK(bank.bank.rfind("user:", 0) == 0 && bank.bankRaw.size() == 4096 && n.counts(0, 0));
  model.bank = bank.bank;
  model.bankRaw = bank.bankRaw;
  model.bankNx = bank.bankNx;
  model.bankNy = bank.bankNy;
  model.bankName = bank.bankName;
  remember(false);
  draw(TensorAction::Alter);
  TK_CHECK(model.tensor.compositionState == "010000000000000081");
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).changed());
  model.tensor.memories[6] = model.tensor.memories[9];
  remember(true);
  TK_CHECK(p.setTensorSeed(0x1234fedcu));
  model.params[ParamId::TensorMasterSeedHi] = 0x1234;
  model.params[ParamId::TensorMasterSeedLo] = 0xfedc;
  remember(true);

  // L'hôte modifie une base de chaque domaine entre deux déplacements de
  // l'historique. Ni la banque ni le geste de volume ne possèdent WT Y.
  auto automate = [&](float y, int swing) {
    clear();
    p.parameters().param(idx(ParamId::WtY))->setValueNotifyingHost(y);
    machine.set(ParamId::TensorTimingSwing, swing);
    TK_CHECK(n.dirty == 0 && callbacks == 0 && n.writes[idx(ParamId::WtY)] == 1 &&
             n.writes[idx(ParamId::TensorTimingSwing)] == 1);
    for (auto& s : steps) {
      s.params[ParamId::WtY] = y;
      s.params[ParamId::TensorTimingSwing] = static_cast<float>(swing);
    }
  };
  auto move = [&](int index, bool redo) {
    const auto i = static_cast<std::size_t>(index);
    const auto& from = steps[redo ? i : i + 1];
    const auto& to = steps[redo ? i + 1 : i];
    const auto revision = p.engine().tensorRevision();
    clear();
    TK_CHECK((redo ? p.redoLabel() : p.undoLabel()) == labels[i]);
    TK_CHECK(redo ? p.redo() : p.undo());
    TK_CHECK((redo ? p.undoLabel() : p.redoLabel()) == labels[i]);
    verify(p, to);
    if (i == 0 || i == 2) {
      TK_CHECK(n.counts(1, 0) && n.dirty == 1 && callbacks == 1 && p.engine().tensorRevision() == revision);
    } else {
      checkTensor(from, to);
      TK_CHECK(p.engine().tensorRevision() == revision + 2);
    }
  };
  TK_CHECK(steps.size() == 7 && labels.size() == 6);
  for (int i = 5; i >= 0; --i) {
    if (i == 4) automate(0.25f, 37);
    move(i, false);
  }
  TK_CHECK(!p.canUndo() && !p.undo());
  for (int i = 0; i < 6; ++i) {
    if (i == 1) automate(0.5f, 83);
    move(i, true);
  }
  TK_CHECK(!p.canRedo() && !p.redo());
  // Vérifier aussi le prochain tirage réel au bout de la branche rétablie.
  auto future = steps[6];
  const auto predicted = sbd::composeTensor(future.tensor, 6, tensorSeed(future.params), TensorAction::Random);
  clear();
  const auto actual = p.composeTensor(p.beginTensorEdit(), TensorAction::Random);
  TK_CHECK(predicted.changed() && actual.changed() && actual.derived == predicted.derived && p.snapshotState() == future);
  checkTensor(steps[6], future);
  TK_CHECK(p.undo() && p.snapshotState() == steps[6]);

  move(5, false);
  const auto saved = save(p);
  const auto revision = p.engine().tensorRevision();
  clear();
  const auto stillThere = [&] {
    TK_CHECK(p.canUndo() && p.canRedo() && p.undoLabel() == labels[4] && p.redoLabel() == labels[5]);
    TK_CHECK(n.counts(0, 0) && n.dirty == 0 && callbacks == 0 && p.engine().tensorRevision() == revision && save(p) == saved);
  };
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::NoChange);
  TK_CHECK(!p.setTensorSeed(tensorSeed(steps[5].params)) && !p.setTensorParameter(ParamId::WtY, 1));
  TK_CHECK(!p.selectTensorMemory(16) && !p.setTensorComposition(p.tensorComposition()));
  TK_CHECK(p.copyTensor().status == TensorStatus::Copied);
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::SameSource);
  stillThere();
  const auto invalid = saved + "extra\n";
  p.setStateInformation(invalid.data(), static_cast<int>(invalid.size()));
  TK_CHECK(p.lastMessage().rfind("Etat refuse", 0) == 0);
  stillThere();
  p.requestTensorRun();
  p.requestTensorResync();
  machine.process(64);
  p.requestTensorReset();
  machine.process(64);
  p.requestPanic();
  machine.process(64);
  stillThere();
  move(5, true);
  TK_CHECK(p.redo() && p.snapshotState() == future && !p.canRedo());
  TK_CHECK(p.undo() && p.snapshotState() == steps[6]);
  move(5, false);
  TK_CHECK(p.setTensorParameter(ParamId::TensorTimingDivision, 5));
  TK_CHECK(!p.canRedo() && !p.redo() && p.undo());
  verify(p, steps[5]);
  TK_CHECK(p.canUndo() && p.canRedo());
  p.setStateListener({});
  restore(p, n, saved, steps[5]);
  TK_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::Empty);
}

// Des éditions différentes, y compris les gestes groupés, restent atomiques.
static void groups(const juce::File& dir) {
  auto processor = std::make_unique<Processor>(dir.getFullPathName().toStdString());
  auto& p = *processor;
  auto s = document();
  Notifications n(p);
  restore(p, n, encodeState(s, "T3-UNDO-01"), s);
  TK_CHECK(p.savePreset("TensorUndo", {}) && !p.dirty());
  const auto sound = p.encodeCurrentState(StateScope::Preset);
  const auto identity = p.currentPresetIdentity();
  std::vector<PluginState> steps{s};
  auto take = [&](bool accepted) {
    const auto state = p.snapshotState();
    TK_CHECK(accepted && state != steps.back() && p.canUndo() && !p.canRedo());
    TK_CHECK(!p.dirty() && p.currentPresetIdentity() == identity && p.encodeCurrentState(StateScope::Preset) == sound);
    steps.push_back(state);
  };
  tensor::Pattern pattern;
  TK_CHECK(s.tensor.memories[6].decode(pattern));
  pattern.steps[1] = 128 + 63;
  pattern.articulation[1] = {93, 67, false, 81};
  take(p.editTensor(p.beginTensorEdit(), pattern).changed());
  pattern.length = 21;
  take(p.editTensor(p.beginTensorEdit(), pattern).changed());
  pattern.curves[2].linear = true;
  take(p.editTensor(p.beginTensorEdit(), pattern).changed());
  for (int i = 0; i < 64; ++i) pattern.curves[2].original[i] = static_cast<std::uint16_t>(i * 911);
  take(p.editTensor(p.beginTensorEdit(), pattern).changed());
  take(p.selectTensorMemory(13));
  take(p.setTensorFollow(true));
  take(p.setTensorParameter(ParamId::TensorTimingSwing, 29));
  auto options = p.tensorComposition();
  options.randomV3Config = "304800003C14";
  options.randomScope = 4;
  options.alterScope = 5;
  options.alterMode = options.curveCharacter = 0;
  options.alterAmount = 71;
  take(p.setTensorComposition(options));
  auto* level = p.parameters().param(idx(ParamId::WtLevel));
  const float original = level->getValue();
  level->setValueNotifyingHost(0.25f);
  TK_CHECK(p.dirty());
  level->setValueNotifyingHost(original);
  TK_CHECK(!p.dirty() && p.snapshotState() == steps.back() && steps.back().tensor != s.tensor);
  for (auto i = steps.size() - 1; i > 0; --i)
    TK_CHECK(p.undo() && p.snapshotState() == steps[i - 1] && !p.dirty());
  TK_CHECK(!p.canUndo());
  for (std::size_t i = 1; i < steps.size(); ++i)
    TK_CHECK(p.redo() && p.snapshotState() == steps[i] && !p.dirty());
  TK_CHECK(!p.canRedo());
}

static void capacity() {
  static_assert(UndoStack::kCapacity == 128 && UndoStack::kMemoryBudget == (64u << 20));
  auto processor = std::make_unique<Processor>();
  auto& p = *processor;
  auto model = p.snapshotState();
  std::vector<PluginState> states{model};
  for (unsigned i = 1; i <= 129; ++i) {
    if (i % 8 == 0) {
      model.bank = i % 16 == 0 ? "factory:basic" : "factory:harmonic";
      TK_CHECK(p.setBank(model.bank));
    } else {
      TK_CHECK(p.setTensorSeed((i << 16) | (i + 1)));
      model.params[ParamId::TensorMasterSeedHi] = static_cast<float>(i);
      model.params[ParamId::TensorMasterSeedLo] = static_cast<float>(i + 1);
    }
    TK_CHECK(p.snapshotState() == model);
    states.push_back(model);
  }
  for (int i = 128; i >= 1; --i)
    TK_CHECK(p.undo() && p.snapshotState() == states[static_cast<std::size_t>(i)]);
  TK_CHECK(!p.canUndo() && !p.undo() && p.snapshotState() == states[1]);
  for (std::size_t i = 2; i < states.size(); ++i)
    TK_CHECK(p.redo() && p.snapshotState() == states[i]);
  TK_CHECK(!p.canRedo() && !p.redo());
}

static void budget() {
  auto a = document();
  a.bankNx = a.bankNy = 8;
  a.bankRaw = generateProcedural(WtProcedure::PulseWidth, 8, 8, 123, 0.5);
  a.bank = userBankId(8, 8, a.bankRaw);
  a.bankName = "TensorUndo";
  auto b = a;
  b.params[ParamId::WtY] = 0.5f;
  b.params[ParamId::TensorTimingSwing] = 22;
  b.params[ParamId::TensorEnabled] = 0;
  const auto cost = [](const PluginState& x, const PluginState& y, HistoryDomain domain) {
    UndoStack single;
    single.push(x, y, "0", domain);
    TK_CHECK(single.size() == 1);
    return single.memoryEstimate();
  };
  const auto tensorBytes = cost(a, b, HistoryDomain::Tensor);
  const auto soundBytes = cost(a, b, HistoryDomain::Sound);
  auto emptyA = a, emptyB = b;
  emptyA.tensor.memories = {};
  emptyB.tensor.memories = {};
  const auto payload = 2 * tensor::memoryCount * (tensor::encodedSize + tensor::extraCurvesSize);
  TK_CHECK(tensorBytes == cost(emptyA, emptyB, HistoryDomain::Tensor) + payload);
  TK_CHECK(soundBytes == cost(emptyA, emptyB, HistoryDomain::Sound) && soundBytes >= 2 * a.bankRaw.size() * sizeof(float));
  // Prédire les retraits FIFO à partir des deux transactions isolées.
  // Le budget doit intervenir avant le plafond de 128 actions.
  UndoStack history;
  std::vector<std::size_t> sizes;
  std::size_t bytes = 0, first = 0;
  for (int i = 0; i < 126; ++i) {
    const auto cause = std::to_string(i);
    const bool sound = i % 2 == 0;
    const bool reverse = i % 4 >= 2;
    history.push(reverse ? b : a, reverse ? a : b, cause, sound ? HistoryDomain::Sound : HistoryDomain::Tensor);
    sizes.push_back((sound ? soundBytes : tensorBytes) + cause.size() - 1);
    bytes += sizes.back();
    while (bytes > UndoStack::kMemoryBudget) bytes -= sizes[first++];
    TK_CHECK(history.memoryEstimate() == bytes && history.size() == static_cast<int>(sizes.size() - first));
  }
  TK_CHECK(first > 0 && history.cursor() == history.size());
  for (auto i = sizes.size(); i > first; --i) {
    TK_CHECK(history.undoCause() == std::to_string(i - 1));
    TK_CHECK(history.undo() != nullptr);
  }
  TK_CHECK(!history.canUndo());
  tk::info("T3-UNDO-01 : %zu octets de motifs par transaction, %zu retraits au plafond de 64 Mio", payload, first);
}
}  // namespace tensor_project_undo

void testTensorProjectUndo() {
  const int before = tk::state().failures;
  tensor_project_undo::chronology();
  const auto dir = juce::File::createTempFile(".tensor-undo");
  if (TK_CHECK(dir.createDirectory().wasOk())) {
    tensor_project_undo::groups(dir);
    TK_CHECK(dir.deleteRecursively());
  }
  tensor_project_undo::capacity();
  tensor_project_undo::budget();
  tk::result("T3-UNDO-01", tk::state().failures == before,
             "historique mixte, deux automations, gestes groupes, branches et rappel, prochain tirage, 129 actions et budget de 64 Mio");
}

void testTensorProject() {
  testTensorProjectHost();
  testTensorProjectStore();
  testTensorProjectR2();
  testTensorProjectHelp();
  testTensorProjectEdit();
  testTensorProjectR3();
  testTensorProjectUndo();
}

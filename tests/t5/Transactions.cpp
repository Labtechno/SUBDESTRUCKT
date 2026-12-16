// T5-TX-01. Gestes différés, automatisations concurrentes et rappels de l'hôte.
#include "Support.h"
#include "plugin/PluginProcessor.h"
#include "support/TensorTestAccess.h"

#include <filesystem>
#include <limits>
#include <memory>
#include <thread>

namespace t5 {
namespace {
using namespace sbd;
using Processor = SubdestrucktProcessor;
using Edit = Processor::TensorEdit;
using Id = ParamId;
constexpr auto rate = Id::TensorTimingDivision;
constexpr auto high = Id::TensorMasterSeedHi;
constexpr auto low = Id::TensorMasterSeedLo;
constexpr auto pattern = Id::TensorPattern;

std::unique_ptr<Processor> instance(const char* name) {
  return std::make_unique<Processor>((std::filesystem::current_path() / name).string());
}

void automate(Processor& p, Id id, float value) {
  auto* parameter = p.parameters().param(idx(id));
  const float normalized = parameter->convertTo0to1(value);
  std::thread host([=] { parameter->setValueNotifyingHost(normalized); });
  host.join();
}

void block(Processor& p) {
  juce::AudioBuffer<float> audio(2, 64);
  juce::MidiBuffer midi;
  audio.clear();
  p.processBlock(audio, midi);
}

bool refused(Processor& p, const Edit& edit) {
  const auto saved = p.snapshotState();
  const auto rev = p.engine().tensorRevision();
  const auto undo = p.undoLabel(), redo = p.redoLabel();
  auto options = p.tensorComposition();
  options.alterAmount = 71;
  T5_CHECK(!p.setTensorParameter(edit, rate, 9));
  T5_CHECK(!p.setTensorSeed(edit, 0xabcdefffu));
  T5_CHECK(!p.setTensorComposition(edit, options));
  T5_CHECK(p.copyTensor(edit).status == TensorStatus::Invalid);
  T5_CHECK(p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::Empty);
  T5_CHECK(p.snapshotState() == saved && p.engine().tensorRevision() == rev);
  T5_CHECK(p.undoLabel() == undo && p.redoLabel() == redo);
  return true;
}

bool staleEdits() {
  auto a = instance("tx-a"), b = instance("tx-b");
  auto& p = *a;
  const auto empty = p.beginTensorEdit();
  T5_CHECK(empty.target() == 0 && empty.revision() == b->beginTensorEdit().revision());
  T5_CHECK(refused(p, Edit{}) && refused(p, b->beginTensorEdit()));
  T5_CHECK(!p.setTensorParameter(empty, Id::WtLevel, 0.5f) && !p.setTensorParameter(empty, Id::Count, 1));
  T5_CHECK(!p.setTensorParameter(empty, high, 1) && !p.setTensorParameter(empty, low, 2));
  for (float v : {-1.0f, 4.5f, 11.0f, std::numeric_limits<float>::quiet_NaN()})
    T5_CHECK(!p.setTensorParameter(empty, rate, v));
  auto options = p.tensorComposition();
  options.alterAmount = 101;
  T5_CHECK(!p.setTensorComposition(empty, options));
  T5_CHECK(!p.canUndo() && p.engine().tensorRevision() == empty.revision());

  // Signatures T3 et projection indépendante des changements ultérieurs.
  T5_CHECK(p.setTensorParameter(rate, 4) && p.setTensorSeed(0x12345678u));
  options.alterAmount = 65;
  T5_CHECK(p.setTensorComposition(options) && p.copyTensor().status == TensorStatus::Copied);
  T5_CHECK(empty.projection().params[rate] == 3 && tensorSeed(empty.projection().params) == 1u);
  T5_CHECK(empty.projection().tensor.alterAmount == 25);
  const auto before = p.beginTensorEdit();
  T5_CHECK(before.revision() == empty.revision() + 6 && before.projection().tensor.alterAmount == 65);
  const auto song = p.encodeCurrentState();
  p.setStateInformation(song.data(), static_cast<int>(song.size()));
  T5_CHECK(p.encodeCurrentState() == song && p.engine().tensorRevision() == before.revision() + 2);
  T5_CHECK(refused(p, before) && !p.canUndo() && !p.canRedo());
  const auto restored = p.beginTensorEdit();
  options.alterAmount = 42;
  T5_CHECK(p.setTensorComposition(restored, options) && p.tensorComposition().alterAmount == 42);
  T5_CHECK(p.undo() && p.encodeCurrentState() == song && p.canRedo());
  T5_CHECK(p.engine().tensorRevision() == restored.revision() + 4 && refused(p, restored));
  const auto current = p.beginTensorEdit();
  T5_CHECK(!p.setTensorParameter(current, rate, 4) && !p.setTensorSeed(current, 0x12345678u));
  T5_CHECK(!p.setTensorComposition(current, p.tensorComposition()));
  T5_CHECK(p.engine().tensorRevision() == current.revision() && !p.canUndo() && p.canRedo());
  T5_CHECK(p.redo() && p.tensorComposition().alterAmount == 42);
  return true;
}

bool hostConflicts() {
  auto a = instance("tx-conflicts");
  auto& p = *a;
  const auto edit = p.beginTensorEdit();
  automate(p, rate, 6);
  T5_CHECK(!p.setTensorParameter(edit, rate, 8) && p.parameters().base(idx(rate)) == 6);
  // L'hôte modifie l'autre mot entre la capture et la validation.
  for (auto id : {high, low}) {
    const auto start = p.beginTensorEdit();
    const auto seed = tensorSeed(start.projection().params);
    automate(p, id, 11);
    const auto expected = p.snapshotState();
    T5_CHECK(!p.setTensorSeed(start, seed ^ (id == high ? 1u : 0x10000u)));
    T5_CHECK(!p.setTensorSeed(start, 0x89abcdefu) && p.snapshotState() == expected);
    T5_CHECK(p.parameters().base(idx(id)) == 11);
  }
  T5_CHECK(p.engine().tensorRevision() == edit.revision() && !p.canUndo() && !p.canRedo());
  return true;
}

struct Stopped : juce::AudioPlayHead {
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(false);
    info.setBpm(120);
    info.setPpqPosition(0);
    return info;
  }
};

bool playAdvances() {
  Stopped host;
  auto a = instance("tx-play");
  auto& p = *a;
  p.setPlayHead(&host);
  p.prepareToPlay(48000, 64);
  automate(p, Id::TensorEnabled, 1);
  T5_CHECK(!p.canUndo() && p.setTensorParameter(pattern, 2));
  block(p);
  T5_CHECK(p.tensorPlaying() == 2);
  tensor::Pattern notes;
  const auto initial = p.beginTensorEdit();
  T5_CHECK(initial.read(notes));
  notes.steps[0] = 128 + 54;
  T5_CHECK(p.editTensor(initial, notes).changed());
  block(p);
  // La demande est déjà enregistrée. Seule la mémoire effective change
  // entre la capture du contrôle et son relâchement.
  T5_CHECK(p.setTensorParameter(pattern, 5));
  const auto press = p.beginTensorEdit();
  T5_CHECK(press.target() == 2 && press.projection().params[pattern] == 5);
  block(p);
  T5_CHECK(p.tensorPlaying() == 5 && p.tensorEditTarget() == 5 && press.target() == 2);
  T5_CHECK(p.copyTensor(press).status == TensorStatus::Copied);
  T5_CHECK(p.engine().tensorRevision() == press.revision() && p.undoLabel() == "TENSOR Pattern");
  T5_CHECK(p.setTensorParameter(press, rate, 6));
  T5_CHECK(p.engine().tensorRevision() == press.revision() + 2 && p.parameters().base(idx(rate)) == 6);
  T5_CHECK(p.pasteTensor(p.beginTensorEdit()).changed());
  T5_CHECK(p.snapshotState().tensor.memories[5] == press.projection().tensor.memories[2]);
  T5_CHECK(p.undo() && p.undo() && p.snapshotState().tensor == press.projection().tensor);
  T5_CHECK(p.parameters().base(idx(rate)) == 3 && p.undoLabel() == "TENSOR Pattern");
  return true;
}

// Exercer le rappel JUCE lui-même. Ses lectures reprennent controlMutex_.
// Une publication sous ce verrou bloquerait la suite, surveillée par run.py.
struct DuringSeed final : juce::AudioProcessorParameter::Listener {
  Processor& p;
  const Edit edit;
  int hi = 0, lo = 0;
  bool coherent = true;
  explicit DuringSeed(Processor& processor) : p(processor), edit(p.beginTensorEdit()) {
    for (auto id : {high, low}) p.parameters().param(idx(id))->addListener(this);
  }
  ~DuringSeed() override {
    for (auto id : {high, low}) p.parameters().param(idx(id))->removeListener(this);
  }
  void parameterGestureChanged(int, bool) override {}
  void parameterValueChanged(int index, float) override {
    hi += index == idx(high);
    lo += index == idx(low);
    const auto doc = p.snapshotState();
    coherent &= p.engine().tensorRevision() == edit.revision() + 1;
    coherent &= tensorSeed(doc.params) == 0x89abcdefu && doc.params[pattern] == 5;
    coherent &= p.beginTensorEdit().target() == -1;
    coherent &= !p.setTensorParameter(edit, rate, 6) && !p.setTensorParameter(rate, 6);
    coherent &= p.copyTensor(edit).status == TensorStatus::Invalid && p.copyTensor().status == TensorStatus::Invalid;
    // Même si le premier mot JUCE est déjà écrit, le moteur conserve
    // l'ancienne paire jusqu'à la clôture de la publication.
    block(p);
    coherent &= p.engine().tensorGeneration() == edit.revision();
    coherent &= TensorTestAccess::bridge(p.engine()).sequencer().random().seed() == 1u;
  }
};

bool callbacks() {
  Stopped host;
  auto a = instance("tx-seed");
  auto& p = *a;
  p.setPlayHead(&host);
  p.prepareToPlay(48000, 64);
  automate(p, Id::TensorEnabled, 1);
  T5_CHECK(!p.canUndo() && p.setTensorParameter(pattern, 2));
  block(p);
  const auto rev = p.engine().tensorRevision();
  T5_CHECK(p.engine().tensorGeneration() == rev);
  int notifications = 0;
  bool complete = true;
  p.setStateListener([&] {
    ++notifications;
    const auto edit = p.beginTensorEdit();
    complete &= edit.revision() == rev + 2 && tensorSeed(edit.projection().params) == 0x89abcdefu;
  });
  {
    DuringSeed observer(p);
    automate(p, pattern, 5);
    T5_CHECK(observer.edit.projection().params[pattern] == 2);
    T5_CHECK(p.setTensorSeed(observer.edit, 0x89abcdefu));
    T5_CHECK(observer.hi == 1 && observer.lo == 1 && observer.coherent);
  }
  p.setStateListener({});
  T5_CHECK(complete && notifications == 1 && p.engine().tensorRevision() == rev + 2);
  block(p);
  T5_CHECK(p.engine().tensorGeneration() == rev + 2 && p.tensorPlaying() == 5);
  T5_CHECK(TensorTestAccess::bridge(p.engine()).sequencer().random().seed() == 0x89abcdefu);
  T5_CHECK(p.undo() && p.parameters().base(idx(pattern)) == 5 && p.undoLabel() == "TENSOR Pattern");
  T5_CHECK(tensorSeed(p.snapshotState().params) == 1u);
  return true;
}
}  // namespace

bool txTest() {
  T5_CHECK(juce::MessageManager::existsAndIsCurrentThread());
  T5_CHECK(staleEdits());
  T5_CHECK(hostConflicts());
  T5_CHECK(playAdvances());
  T5_CHECK(callbacks());
  return true;
}
}  // namespace t5

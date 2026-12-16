// T5-MEM, T5-COPY et T5-LIVE. Événements adressés aux composants JUCE de
// la vue, sans fenêtre système ni simulation de touches du clavier du Mac.
#include "Support.h"
#include "support/TensorTestAccess.h"
#include "ui/TensorView.h"

#include <cmath>
#include <filesystem>
#include <memory>

#if JUCE_MAC
#include <objc/message.h>
#include <objc/runtime.h>
#endif

namespace t5 {
namespace {
namespace memories {
using namespace sbd;
using namespace sbd::ui;
using Cmd = TensorCommand;
using Access = TensorTestAccess;
constexpr auto patternId = ParamId::TensorPattern;

juce::String dash() { return juce::String::fromUTF8("—"); }
juce::String label(int i) {
  return i < 0 ? dash() : juce::String(i < 8 ? "A" : "B") + juce::String(i % 8 + 1);
}

bool click(juce::Component& c, juce::Rectangle<int> box) {
  T5_CHECK(c.isVisible() && c.isEnabled() && !box.isEmpty() && c.getLocalBounds().contains(box));
  const auto pos = box.getCentre().toFloat();
  const auto now = juce::Time::getCurrentTime();
  const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), pos,
                           juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),
                           0, 0, 0, 0, 0, &c, &c, now, pos, now, 1, false);
  c.mouseDown(e);
  c.mouseUp(e);
  return true;
}

// 64 lots de 64 échantillons par noire, barre à 256 lots. Les repères PPQ
// suivent l'hôte seulement. Ils restent fixes pendant le RUN local.
struct Host final : juce::AudioPlayHead {
  int sample = 0;
  bool playing = false, loop = false;
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(playing);
    info.setIsLooping(loop);
    if (loop) info.setLoopPoints(LoopPoints{.25, .5});
    info.setBpm(60. * 48000 / 4096);
    info.setTimeInSamples(sample);
    info.setPpqPosition(sample / 4096.);
    info.setPpqPositionOfLastBarStart(4. * (sample / 16384));
    info.setTimeSignature(TimeSignature{4, 4});
    return info;
  }
};

struct Rig {
  Host host;
  std::unique_ptr<SubdestrucktProcessor> owner;
  SubdestrucktProcessor& p;
  UiContext ctx;
  TensorView view;
  const TensorReadout& d;

  explicit Rig(const char* workspace)
      : owner(std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / workspace).string())),
        p(*owner), ctx{p, {}}, view(ctx), d(view.readout()) {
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
  void block(const juce::MidiMessage* message = nullptr) {
    juce::AudioBuffer<float> audio(2, 64);
    audio.clear();
    juce::MidiBuffer midi;
    if (message) midi.addEvent(*message, 0);
    p.processBlock(audio, midi);
    if (host.playing) host.sample += 64;
    p.serviceMessageThread();
    tick();
  }
  bool restore(const PluginState& song) {
    const auto text = encodeState(song, "T5");
    const auto before = p.engine().tensorRevision();
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    T5_CHECK(p.engine().tensorRevision() == before + 2 && p.snapshotState() == song);
    view.refreshState();
    block();
    return true;
  }
  bool press(Cmd id) {
    auto& button = view.button(id);
    return click(button, button.getLocalBounds());
  }
  void automate(int memory) {
    auto* a = p.parameters().param(idx(patternId));
    a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(memory)));
  }
  bool positions(int play, int next, int edit) const {
    T5_CHECK(p.tensorPlaying() == play && p.tensorPending() == next && p.tensorEditTarget() == edit);
    T5_CHECK(d.play == label(play) && d.next == label(next) && d.edit == edit);
    T5_CHECK(view.button(Cmd::Edit).valueText() == label(edit));
    return true;
  }
};

tensor::Pattern notes() {
  tensor::Pattern pattern;
  pattern.steps[0] = 128 + 54;
  pattern.articulation[0] = {112, 99, false, 100};
  return pattern;
}

TensorMemory encoded(const tensor::Pattern& pattern) {
  char b[tensor::encodedSize + 1], c[tensor::extraCurvesSize + 1];
  tensor::encodePattern(pattern, b);
  tensor::encodeExtraCurves(pattern, c);
  return {b, c};
}

bool choices() {
  Rig r("mem-choices");
  r.p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.f);
  auto* keys = dynamic_cast<TensorKeys*>(&r.view.control(patternId));
  T5_CHECK(keys && keys->optionsShown().size() == 16 && keys->keyBox(16).isEmpty());
  T5_CHECK(r.p.parameters().param(idx(patternId))->getNumSteps() == 16);
  auto& edit = r.view.button(Cmd::Edit);
  const auto menu = edit.menuChoices();
  T5_CHECK(menu.size() == 17 && menu[16] == "EDIT FOLLOWS PLAY");
  for (int pass = 0; pass < 2; ++pass) {
    for (int n = 1; n <= 16; ++n) {
      const int i = n % 16;
      T5_CHECK(menu[i] == label(i) && keys->optionsShown()[i] == label(i));
      if (pass == 0) {
        T5_CHECK(click(*keys, keys->keyBox(i)));
      } else {
        r.automate(i);
      }
      r.block();
      T5_CHECK(keys->shownBase() == i && r.p.parameters().base(idx(patternId)) == i);
      T5_CHECK(r.positions(i, -1, i) && r.d.follow && !r.d.running);
    }
  }
  for (int i = 0; i < 16; ++i) {
    T5_CHECK(edit.beginAction() && edit.finishAction(i + 1));
    r.block();
    T5_CHECK(!r.d.follow && r.positions(0, -1, i) && keys->shownBase() == 0);
  }
  T5_CHECK(edit.beginAction() && edit.finishAction(17));
  r.block();
  T5_CHECK(r.d.follow && r.positions(0, -1, 0));
  r.automate(2);
  r.block();
  T5_CHECK(r.positions(2, -1, 2) && r.press(Cmd::Follow));
  r.block();
  r.automate(5);
  r.block();
  T5_CHECK(!r.d.follow && r.positions(5, -1, 2) && r.press(Cmd::Follow));
  r.block();
  T5_CHECK(r.d.follow && r.positions(5, -1, 5));

  const auto before = r.p.snapshotState();
  const auto revision = r.p.engine().tensorRevision();
  r.resize(620);
  for (int bank : {1, 0}) {
    T5_CHECK(r.press(bank ? Cmd::BankB : Cmd::BankA));
    r.tick();
    T5_CHECK(keys->bank() == bank && r.d.bank == bank);
    for (int i = 0; i < 16; ++i) T5_CHECK(keys->keyBox(i).isEmpty() == (i / 8 != bank));
    T5_CHECK(r.positions(5, -1, 5) && r.p.snapshotState() == before);
  }
  r.resize(1440);
  r.tick();
  T5_CHECK(keys->bank() == -1 && r.d.bank == -1 && revision == r.p.engine().tensorRevision());
  return true;
}

// Le point de bascule est calculé d'après la partition, sans consulter NEXT.
// La dernière note, liée à la première, tient encore au lot précédant la barre.
bool boundary(bool host) {
  Rig r(host ? "mem-host" : "mem-run");
  auto song = r.p.snapshotState();
  song.params[ParamId::TensorEnabled] = 1;
  song.params[patternId] = 2;
  auto pattern = notes();
  pattern.length = 1;
  pattern.articulation[0].tie = true;
  song.tensor.memories[2] = encoded(pattern);
  T5_CHECK(r.restore(song) && r.positions(2, -1, 2));
  r.host.playing = host;
  if (!host) T5_CHECK(r.press(Cmd::Run));
  r.block();
  const auto& engine = r.p.engine();
  T5_CHECK(r.d.running && r.d.origin == (host ? "HOST" : "RUN") && Access::held(engine, 54, true));
  const int requests[] = {8, 11, 2, 5};
  for (int n = 1; n <= 4; ++n) {
    r.automate(requests[n - 1]);
    r.block();
    T5_CHECK(r.positions(2, n == 3 ? -1 : requests[n - 1], 2));
  }
  for (int n = 5; n < 255; ++n) {
    r.block();
    T5_CHECK(r.positions(2, 5, 2));
  }
  const auto key = juce::MidiMessage::noteOn(1, 83, static_cast<juce::uint8>(106));
  r.block(&key);
  T5_CHECK(r.positions(2, 5, 2) && Access::held(engine, 54, true) && Access::held(engine, 83, false));
  const auto count = Access::retriggers(engine);
  const auto frozen = r.p.beginTensorEdit();
  T5_CHECK(frozen.target() == 2 && frozen.projection().tensor.editFollow);
  for (int n = 256; n <= 272; ++n) {
    r.block();
    T5_CHECK(r.positions(5, -1, 5) && r.d.gate == "0%");
    T5_CHECK(!Access::held(engine, 54, true) && Access::held(engine, 83, false));
    T5_CHECK(Access::note(engine) == 83 && Access::gate(engine) && Access::retriggers(engine) == count);
  }
  T5_CHECK(!r.p.canUndo() && !r.p.canRedo() && frozen.revision() == engine.tensorRevision());
  // L'édition commencée sur A3 doit écrire sur A3 malgré le passage automatique à A6.
  pattern.steps[0] = 128 + 57;
  T5_CHECK(r.p.editTensor(frozen, pattern).changed());
  song.tensor.memories[2] = encoded(pattern);
  T5_CHECK(r.p.snapshotState().tensor == song.tensor);
  r.block();
  T5_CHECK(r.press(Cmd::Run));
  r.automate(14);
  T5_CHECK(r.p.tensorPlaying() == 5);
  r.block();
  T5_CHECK(!r.d.running && r.d.origin == (host ? juce::String("PAUSE") : dash()));
  T5_CHECK(r.positions(14, -1, 14));
  return true;
}

#if JUCE_MAC
// Le compteur change à chaque écriture. Aucun contenu système n'est demandé,
// même pour la comparaison initiale.
long pasteboardChanges() {
  const auto sendObject = reinterpret_cast<id (*)(Class, SEL)>(objc_msgSend);
  const auto sendLong = reinterpret_cast<long (*)(id, SEL)>(objc_msgSend);
  const auto board = sendObject(objc_getClass("NSPasteboard"), sel_registerName("generalPasteboard"));
  return board ? sendLong(board, sel_registerName("changeCount")) : -1;
}
#endif

bool noPaste(Rig& r, TensorStatus reason) {
  const auto state = r.p.snapshotState();
  const auto rev = r.p.engine().tensorRevision();
  const auto undo = r.p.undoLabel(), redo = r.p.redoLabel();
  T5_CHECK(r.p.pasteTensor(r.p.beginTensorEdit()).status == reason);
  T5_CHECK(r.press(Cmd::Paste));
  T5_CHECK(r.p.snapshotState() == state && r.p.engine().tensorRevision() == rev);
  T5_CHECK(r.p.undoLabel() == undo && r.p.redoLabel() == redo);
  return true;
}

bool copy() {
  Rig r("copy");
  auto& p = r.p;
  auto& edit = r.view.button(Cmd::Edit);
  const auto menu = edit.menuChoices(true);
  T5_CHECK(menu.size() == 2 && menu[0] == "Copy" && menu[1] == "Paste");
  // Les 57 pas hors longueur restent distincts, modes et quatre pistes compris.
  tensor::Pattern pattern;
  pattern.length = 7;
  for (int i = 0; i < 64; ++i) {
    pattern.steps[i] = static_cast<std::uint8_t>(i + 32 + (i % 3 ? 128 : 0));
    pattern.articulation[i] = {static_cast<std::uint8_t>(127 - i), static_cast<std::uint8_t>(99 - i),
                               i % 4 == 1, static_cast<std::uint8_t>(100 - i)};
    for (int j = 0; j < 4; ++j) {
      pattern.curves[j].linear = (j % 2 == 0);
      pattern.curves[j].original[i] = static_cast<std::uint16_t>(i * 997 + j * 773);
    }
  }
  auto song = p.snapshotState();
  song.tensor.memories[2] = encoded(pattern);
  song.tensor.memories[15] = encoded(notes());
  song.tensor.compositionState = "01000000000000000B";
  song.tensor.alterAmount = 67;
  song.params[ParamId::TensorEnabled] = 1;
  song.params[patternId] = 2;
  T5_CHECK(r.restore(song) && noPaste(r, TensorStatus::Empty));
  const auto rev = p.engine().tensorRevision();
  T5_CHECK(edit.beginAction(true) && edit.frozenTarget() == 2);
  r.automate(5);
  r.block();
  T5_CHECK(r.d.play == "A6" && p.tensorEditTarget() == 5 && edit.pending());
  T5_CHECK(r.d.edit == 2 && edit.valueText() == "A3" && edit.finishAction(1));
  r.tick();
  T5_CHECK(r.positions(5, -1, 5) && !p.canUndo() && p.engine().tensorRevision() == rev);
  song.params[patternId] = 5;
  T5_CHECK(p.snapshotState() == song);
  {
    Rig other("copy-other");
    T5_CHECK(other.restore(song) && noPaste(other, TensorStatus::Empty));
    T5_CHECK(other.p.pasteTensor(p.beginTensorEdit()).status == TensorStatus::Invalid);
    T5_CHECK(other.p.snapshotState() == song && !other.p.canUndo());
  }

  auto pasted = song;
  pasted.tensor.memories[5] = song.tensor.memories[2];
  T5_CHECK(r.press(Cmd::Paste));
  r.block();
  T5_CHECK(p.snapshotState() == pasted && p.engine().tensorRevision() == rev + 2 && r.d.length == 7);
  T5_CHECK(noPaste(r, TensorStatus::NoChange));
  T5_CHECK(p.undo() && p.snapshotState() == song && !p.canUndo());
  T5_CHECK(p.redo() && p.snapshotState() == pasted && !p.canRedo());
  r.block();
  T5_CHECK(r.press(Cmd::Copy) && noPaste(r, TensorStatus::SameSource));

  // Copier A1 vierge, puis commencer à coller sur A6. Une autre copie et le
  // passage à B8 pendant le menu ne doivent déplacer ni la source ni la cible.
  r.automate(0);
  r.block();
  T5_CHECK(r.press(Cmd::Copy));
  r.automate(5);
  r.block();
  T5_CHECK(edit.beginAction(true) && edit.frozenTarget() == 5);
  r.automate(15);
  r.block();
  T5_CHECK(p.copyTensor().status == TensorStatus::Copied && edit.finishAction(2));
  r.block();
  pasted.params[patternId] = 15;
  song.params[patternId] = 15;
  T5_CHECK(p.snapshotState() == song && r.positions(15, -1, 15));
  T5_CHECK(p.undo() && p.snapshotState() == pasted);
  T5_CHECK(p.redo() && p.snapshotState() == song);

  // Restauration même identique, la copie locale et le menu en cours expirent.
  for (int action : {1, 2}) {
    T5_CHECK(r.press(Cmd::Copy));
    r.automate(5);
    r.block();
    song.params[patternId] = 5;
    T5_CHECK(edit.beginAction(true) && r.restore(song));
    T5_CHECK(!edit.finishAction(action) && !p.canUndo() && !p.canRedo());
    T5_CHECK(noPaste(r, TensorStatus::Empty) && p.snapshotState() == song);
    r.automate(15);
    r.block();
  }

  // Injecter une altération par octet directement au validateur employé
  // par le processeur, sans donner de porte d'écriture sur la copie privée.
  TensorClipboard clipboard;
  auto target = song.tensor;
  T5_CHECK(copyTensorMemory(target, 2, clipboard).status == TensorStatus::Copied);
  T5_CHECK(clipboard.size == clipboard.bytes.size());
  for (std::size_t i = 0; i < clipboard.size; ++i) {
    auto damaged = clipboard;
    damaged.bytes[i] ^= 1;
    T5_CHECK(pasteTensorMemory(target, 5, damaged).status == TensorStatus::Invalid && target == song.tensor);
  }
  return true;
}

bool unavailable(const Rig& r) {
  TensorFrame f;
  T5_CHECK(r.p.telemetry().tensor.read(f, 0) && !f.valid);
  T5_CHECK(!r.d.live && !r.d.running && !r.d.localRun && r.d.play == dash() && r.d.next == dash());
  T5_CHECK(r.d.origin == dash() && r.d.step == dash() && r.d.gate == dash() && r.d.status == dash());
  T5_CHECK(r.view.button(Cmd::Run).valueText() == dash());
  return true;
}

bool live() {
  Rig r("live");
  r.p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.f);
  r.tick();
  auto& p = r.p;
  const auto& d = r.d;
  const auto& engine = p.engine();
  T5_CHECK(unavailable(r));
  r.block();
  T5_CHECK(unavailable(r) && !p.canUndo() && !Access::gate(engine));

  // Ce deuxième séquenceur ne reçoit que les données du scénario. Il ne
  // consulte ni la trame ni le pont. Comparer les trois niveaux à chaque lot.
  tensor::Sequencer witness(48000);
  witness.setGeneration(1, true);
  witness.patterns[0] = notes();
  T5_CHECK(p.editTensor(p.beginTensorEdit(), notes()).changed());
  auto lot = [&](Cmd action = Cmd::Count, const juce::MidiMessage* message = nullptr) {
    if (action != Cmd::Count) {
      const auto before = d;
      T5_CHECK(r.press(action));
      T5_CHECK(d.status == before.status && d.step == before.step && d.gate == before.gate);
      T5_CHECK(d.running == before.running && d.localRun == before.localRun);
    }
    tensor::Transport t;
    t.hostPattern = true;
    t.playing = r.host.playing;
    t.tempo = 60. * 48000 / 4096;
    t.position = r.host.sample * tensor::quarter / 4096;
    t.barStart = (r.host.sample / 16384) * 4 * tensor::quarter;
    if (r.host.loop) {
      t.loopEnabled = true;
      t.loopStart = tensor::quarter / 4;
      t.loopEnd = tensor::quarter / 2;
    }
    if (action == Cmd::Resync) witness.requestResync(false);
    const auto out = witness.render(t, action == Cmd::Run, action == Cmd::Reset);
    r.block(message);
    TensorFrame f;
    T5_CHECK(p.telemetry().tensor.read(f, 0) && f.valid && f.authorized && f.known && f.hostPlaying == t.playing);
    T5_CHECK(f.running == witness.running && f.sounding == witness.sounding() && f.localRun == witness.localRun);
    T5_CHECK(f.play == witness.playPattern && f.next == witness.pendingMemory() && f.step == witness.step);
    T5_CHECK(f.resync == witness.resyncState && f.gate == out.gate);
    const auto origin = t.playing ? juce::String(witness.running ? "HOST" : "PAUSE")
                                  : witness.localRun ? juce::String("RUN") : dash();
    const auto step = witness.sounding() && witness.step >= 0
                          ? juce::String(witness.step + 1).paddedLeft('0', 2) : dash();
    const char* status[] = {"IDLE", "PENDING", "APPLIED", "UNAVAILABLE"};
    T5_CHECK(d.live && d.running == f.running && d.localRun == f.localRun && d.origin == origin);
    T5_CHECK(d.step == step && d.status == status[static_cast<int>(witness.resyncState)]);
    T5_CHECK(d.gate == juce::String(static_cast<int>(std::lround(100 * out.gate))) + "%");
    T5_CHECK(r.view.button(Cmd::Run).valueText() == (witness.localRun ? "ON" : "OFF"));
    T5_CHECK(r.positions(f.play, f.next, f.play));
    return true;
  };

  T5_CHECK(lot() && d.gate == "0%" && !d.running);
  T5_CHECK(lot(Cmd::Run) && d.gate == "88%" && d.step == "01" && d.origin == "RUN");
  for (int i = 1; i < 30; ++i) {
    r.tick();
    T5_CHECK(d.live && d.running && d.step == "01" && d.gate == "88%" && d.origin == "RUN");
  }
  r.tick();
  T5_CHECK(!d.live && !d.running && d.step == dash() && d.gate == dash() && d.origin == dash());
  T5_CHECK(d.play == "A1" && d.localRun && d.status == "IDLE");
  const auto key = juce::MidiMessage::noteOn(1, 83, static_cast<juce::uint8>(106));
  T5_CHECK(lot(Cmd::Count, &key) && d.gate == "88%" && Access::held(engine, 83, false));
  T5_CHECK(Access::held(engine, 54, true) && Access::note(engine) == 83 && Access::velocity(engine) == 106);
  const auto cc123 = juce::MidiMessage::allNotesOff(1);
  T5_CHECK(lot(Cmd::Count, &cc123) && !Access::gate(engine) && Access::size(engine) == 0 && d.gate == "88%");
  T5_CHECK(lot(Cmd::Resync) && d.status == "PENDING");
  for (int i = 4; i < 64; ++i) T5_CHECK(lot() && d.status == "PENDING");
  T5_CHECK(lot() && d.status == "APPLIED");
  T5_CHECK(lot(Cmd::Reset) && d.status == "IDLE" && d.step == dash() && d.gate == "0%");
  T5_CHECK(lot() && lot());
  r.host.playing = true;
  T5_CHECK(lot() && d.origin == "HOST" && d.localRun);
  T5_CHECK(lot(Cmd::Run) && d.origin == "PAUSE");
  T5_CHECK(lot(Cmd::Run) && d.origin == "HOST");
  r.host.loop = true;
  r.host.sample = 1024;
  T5_CHECK(lot(Cmd::Resync) && d.status == "UNAVAILABLE");
  r.host.loop = r.host.playing = false;
  T5_CHECK(lot() && !d.running && !d.localRun && d.gate == "0%");

  auto song = p.snapshotState();
  song.instance.droneRestore = song.instance.drone = true;
  T5_CHECK(r.restore(song) && !p.autonomyAuthorized() && !Access::latched(engine));
  T5_CHECK(unavailable(r) && !Access::gate(engine));
  p.authorizeAutonomy();
  r.block();
  T5_CHECK(p.autonomyAuthorized() && d.live && !d.running && d.gate == "0%");
  T5_CHECK(r.press(Cmd::Run));
  r.block();
  T5_CHECK(d.running && d.gate == "88%");
  p.requestPanic();
  r.block();
  T5_CHECK(unavailable(r) && Access::latched(engine) && !p.autonomyAuthorized());
  T5_CHECK(p.telemetry().panics.load() == 1 && !Access::gate(engine));
  return true;
}
}  // namespace memories
}  // namespace

bool memTest() {
  T5_CHECK(memories::choices());
  T5_CHECK(memories::boundary(true));
  T5_CHECK(memories::boundary(false));
  return true;
}

bool copyTest() {
#if JUCE_MAC
  const auto before = memories::pasteboardChanges();
  T5_CHECK(before >= 0);
#endif
  T5_CHECK(memories::copy());
#if JUCE_MAC
  T5_CHECK(memories::pasteboardChanges() == before);
#endif
  return true;
}

bool liveTest() { return memories::live(); }
}  // namespace t5

// Contrôles T5. Une erreur remonte jusqu'au critère, la suite continue.
#pragma once

#include <cstdio>

#define T5_CHECK(condition)                                                         \
  do {                                                                              \
    if (!(condition)) {                                                             \
      std::fprintf(stderr, "  ECHEC %s:%d : %s\n", __FILE__, __LINE__, #condition); \
      return false;                                                                 \
    }                                                                               \
  } while (false)

namespace t5 {
bool clockTest();
bool obsTest();
bool rtTest();
bool legacyControls();
bool txTest();
bool bindTest();
bool microTest();
bool memTest();
bool copyTest();
bool liveTest();
bool pageTest();
bool strokeTest();
bool gateTest();
bool cvTest();
bool pitchTest();
bool driftTest();
bool scopeTest();
bool composeTest();
bool diagTest();
bool undoTest();
bool isolTest();
bool barTest();
bool layTest();
bool styleTest();
bool insTest();
bool keyTest();
bool helpTest();
bool costTest();
}  // namespace t5

#if defined(T5_EDITOR_FIXTURE)
#include "ui/MainEditor.h"
#include "ui/TensorView.h"
#include "ui/MicroChoice.h"
#include "support/HeadlessPeer.h"
#include <filesystem>
#include <fstream>

namespace t5::editor {
using namespace sbd;
using namespace sbd::ui;
using Id = ParamId;
using Rect = juce::Rectangle<int>;
using Z = TensorGrid::Zone;
using C = TensorCompose::Zone;
using Cmd = TensorCommand;
using Key = juce::KeyPress;
using Mods = juce::ModifierKeys;

struct Head final : juce::AudioPlayHead {
  int sample = 0, beat = 4096;
  bool running = false;
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(running);
    info.setTimeInSamples(sample);
    info.setPpqPosition(double(sample) / beat);
    info.setPpqPositionOfLastBarStart(4. * (sample / (beat * 4)));
    info.setBpm(60. * 48000 / beat);
    info.setTimeSignature(TimeSignature{4, 4});
    return info;
  }
};

inline bool click(juce::Component& target, Rect bounds = {}) {
  if (bounds.isEmpty()) bounds = target.getLocalBounds();
  T5_CHECK(target.isShowing() && target.isEnabled() && target.getLocalBounds().contains(bounds) && !bounds.isEmpty());
  const auto pos = bounds.toFloat().getCentre();
  const auto now = juce::Time::getCurrentTime();
  const auto event = [&](bool down) {
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, Mods(down ? Mods::leftButtonModifier : 0),
        0, 0, 0, 0, 0, &target, &target, now, pos, now, 1, false);
  };
  target.mouseDown(event(true));
  target.mouseUp(event(false));
  return true;
}

struct Fixture {
  Head clock;
  std::unique_ptr<SubdestrucktProcessor> owner;
  SubdestrucktProcessor& p;
  testsupport::TestHost host;
  testsupport::TestPeer* peer = nullptr;
  std::unique_ptr<juce::AudioProcessorEditor> win;
  MainEditor* m = nullptr;
  TensorView* view = nullptr;
  juce::AudioBuffer<float> audio{2, 64};

  explicit Fixture(const char* root, bool suspended = false, int beat = 4096)
      : owner(std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / root).string())), p(*owner) {
    clock.beat = beat;
    p.setPlayHead(&clock);
    p.prepareToPlay(48000, 64);
    if (suspended) {
      p.parameters().param(idx(Id::FltWtType))->setValueNotifyingHost(1.f);
      p.parameters().param(idx(Id::FltWtArm))->setValueNotifyingHost(1.f);
      p.setDroneRestore(true);
      p.setDrone(true);
      juce::MemoryBlock data;
      p.getStateInformation(data);
      p.setStateInformation(data.getData(), static_cast<int>(data.getSize()));
    }
    win.reset(p.createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(win.get());
    if (!m) return;
    host.setBounds(0, 0, 1440, 900);
    host.addAndMakeVisible(*m);
    host.setVisible(true);
    host.addToDesktop(0);
    peer = dynamic_cast<testsupport::TestPeer*>(host.getPeer());
    m->showSpace(3);
    view = dynamic_cast<TensorView*>(m->currentView());
    resize(1440, 900, 100, false);
    advance(4);
    m->refreshLayout();
    juce::File::getCurrentWorkingDirectory().getChildFile("preuves").createDirectory();
  }
  ~Fixture() {
    close();
    host.removeFromDesktop();
  }
  void close() {
    if (win) p.editorBeingDeleted(win.get());
    win.reset();
    m = nullptr;
    view = nullptr;
  }
  bool ready() const { return view && peer && view->isShowing(); }
  void resize(int w, int h, int zoom, bool inspect) {
    host.setSize(w, h);
    m->setSize(w, h);
    m->setZoomPercent(zoom);
    m->setInspectorOpen(inspect);
    m->refreshLayout();
  }
  void advance(int count) {
    for (int i = 0; i < count; ++i) {
      audio.clear();
      juce::MidiBuffer midi;
      p.processBlock(audio, midi);
      if (clock.running) clock.sample += 64;
    }
    p.serviceMessageThread();
  }
  bool scene() {
    auto state = p.snapshotState();
    state.params[Id::TensorEnabled] = 1;
    state.params[Id::TensorPattern] = 2;
    state.params[Id::TensorTimingSwing] = 22;
    state.params[Id::TensorSwingC] = 0;
    state.params[Id::TensorCurveDOutput] = 0;
    state.params[Id::TensorMutationEnabled] = 1;
    state.params[Id::TensorMutationRoot] = 2;
    state.params[Id::TensorMutationScale] = 1;
    state.params[Id::TensorMutationRange] = 3;
    state.params[Id::TensorMutationProbability] = 36;
    state.params[Id::TensorMasterSeedHi] = 35243;
    state.params[Id::TensorMasterSeedLo] = 52719;
    tensor::Pattern pattern;
    pattern.length = 32;
    const int notes[]{50, 57, 48, 53, 55, 52, 53, 50};
    for (int n = 0; n < 64; ++n) {
      pattern.steps[n] = static_cast<std::uint8_t>(notes[n % 8] + (n % 5 == 4 ? 0 : 128));
      pattern.articulation[n] = {static_cast<std::uint8_t>(60 + (n * 17) % 68),
                                 static_cast<std::uint8_t>(28 + (n * 7) % 68), n % 7 == 1, 100};
      for (int i = 0; i < 4; ++i)
        pattern.curves[i].original[n] = static_cast<std::uint16_t>(32768 + 27500 * std::sin((i + 1.) * (n + i) * .19));
    }
    pattern.articulation[6] = {103, 68, false, 85};
    pattern.articulation[12] = {112, 80, false, 100};
    for (int i = 0; i < 4; ++i) {
      pattern.curves[i].linear = (i % 2 == 0);
      const auto param = [i](Id start) { return static_cast<Id>(idx(start) + i * 6); };
      state.params[param(Id::TensorCurveAEnabled)] = 1;
      state.params[param(Id::TensorCurveAProbability)] = 80;
      state.params[param(Id::TensorCurveADeviation)] = 40;
      state.params[param(Id::TensorCurveAPolarity)] = static_cast<float>(i % 2);
    }
    T5_CHECK(editTensorMemory(state.tensor, 2, pattern).changed());
    const auto text = encodeState(state, "T5");
    p.setStateInformation(text.data(), static_cast<int>(text.size()));
    T5_CHECK(p.snapshotState() == state);
    advance(2);
    m->refreshLayout();
    auto& grid = view->grid();
    T5_CHECK(click(grid, grid.cell(Z::Numbers, 6)) && grid.selection() == 6);
    T5_CHECK(click(view->compose().control(C::Alter)) && view->compose().altering());
    clock.running = true;
    advance(1);
    m->refreshNow();
    T5_CHECK(view->readout().play == "A3" && view->readout().running);
    return true;
  }
  bool pending() {
    auto* pattern = asBound(&view->control(Id::TensorPattern));
    T5_CHECK(pattern);
    pattern->userSet(5);
    for (int n = 0; n < 255; ++n) {
      advance(1);
      m->refreshNow();
      if (view->grid().head() == 12) break;
    }
    const auto& d = view->readout();
    T5_CHECK(d.play == "A3" && d.next == "A6" && d.edit == 2 && d.step == "13");
    T5_CHECK(view->grid().selection() == 6 && view->grid().head() == 12 && d.gate == "88%");
    return true;
  }
};
}  // namespace t5::editor
#endif

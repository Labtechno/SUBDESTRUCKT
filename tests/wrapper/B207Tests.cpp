// SUBDESTRUCKT — ARCH-UI-04-R2-B2-07 : robustesse de l'interface face au thread audio (CE-B2-06, PERF-ROB).
// Critère enregistré avant mesure : B2-ACCEPTANCE-CRITERIA.md, addendum B2-07 (2026-11-29).
//  ROB-CONC  un thread audio traite des blocs sans interruption (note tenue) pendant que le thread de messages ouvre,
//            rafraîchit, fait naviguer et détruit l'éditeur 30 fois puis 10 fois dans TENSOR et restaure l'état complet de l'instance à chaque
//            cycle (chemin hôte setStateInformation) : aucun plantage, le traitement avance pendant chaque cycle, aucun
//            éditeur résiduel, télémétrie finie, état final identique à l'état restauré.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <thread>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "ui/MainEditor.h"
#include "ui/TensorView.h"

using namespace sbd;

void testB207Robustness() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-07 : robustesse interface / thread audio]\n");
  SubdestrucktProcessor p;
  p.prepareToPlay(48000.0, 256);
  std::atomic<bool> stop{false};
  std::atomic<long> blocks{0};
  std::atomic<double> worstMs{0.0};
  std::thread audio([&] {
    juce::AudioBuffer<float> b(2, 256);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 60, 0.9f), 0);
    while (!stop.load()) {
      b.clear();
      const auto t0 = std::chrono::steady_clock::now();
      p.processBlock(b, midi);
      const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
      if (ms > worstMs.load()) worstMs.store(ms);
      midi.clear();
      blocks.fetch_add(1);
      std::this_thread::sleep_for(std::chrono::microseconds(500));
    }
  });
  juce::MemoryBlock state;
  p.getStateInformation(state);
  int cycles = 0, tensorCycles = 0, residual = 0, stalled = 0, noEditor = 0;
  for (int c = 0; c < 40; ++c) {
    const long b0 = blocks.load();
    std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
    auto* m = dynamic_cast<ui::MainEditor*>(ed.get());
    if (m == nullptr) {
      ++noEditor;
      break;
    }
    m->setSize(c % 2 == 0 ? 1440 : 1080, c % 2 == 0 ? 900 : 700);
    if (c < 30) m->showSubContext(c % 3, 0, 0);
    else {
      m->showSubContext(3, 0, (c - 30) % 4);
      auto* view = dynamic_cast<ui::TensorView*>(m->currentView());
      if (m->space() == 3 && view && view->tracks().selected() == (c - 30) % 4) ++tensorCycles;
    }
    m->refreshLayout();
    for (int k = 0; k < 5; ++k) {
      m->refreshNow();
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    p.setStateInformation(state.getData(), static_cast<int>(state.getSize()));  // chemin hôte, thread de messages
    m->refreshNow();
    p.editorBeingDeleted(ed.get());
    ed.reset();
    if (p.getActiveEditor() != nullptr) ++residual;
    for (int w = 0; w < 200 && blocks.load() == b0; ++w) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    stalled += blocks.load() == b0 ? 1 : 0;
    ++cycles;
  }
  stop.store(true);
  audio.join();
  auto& t = p.telemetry();
  const bool finite = std::isfinite(t.peakL.load()) && std::isfinite(t.peakR.load()) && t.nonFiniteResets.load() == 0;
  juce::MemoryBlock after;
  p.getStateInformation(after);
  const bool sameState = after == state;
  const bool ok = cycles == 40 && tensorCycles == 10 && residual == 0 && noEditor == 0 && stalled == 0 && p.getActiveEditor() == nullptr && finite && sameState && blocks.load() > 40;
  TK_CHECK(ok);
  tk::result("ROB-CONC", ok,
             "%d cycles (dont %d TENSOR) ouverture / rafraichissement / navigation / restauration d'etat / destruction avec thread audio continu : %ld blocs traites, cycles sans "
             "avancee audio %d, editeur residuel %d, telemetrie finie %d, etat final = etat restaure %d ; pire bloc %.2f ms (information, VM)",
             cycles, tensorCycles, blocks.load(), stalled, residual, finite, sameState, worstMs.load());
}

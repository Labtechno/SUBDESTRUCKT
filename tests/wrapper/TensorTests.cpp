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

void testTensorHost() {
  const int before = tk::state().failures;
  Run run;
  checkTransport(run);
  checkKeyboard(run);
  TK_CHECK(run.allocations == 0);
  tk::result("T2-HOST-01", tk::state().failures == before,
             "transport JUCE, replis, Panic, 16 memoires vides, offsets clavier 17/143, MIDI intact, "
             "%d blocs, %lld allocation(s) dans processBlock", run.blocks, run.allocations);
}

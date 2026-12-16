// T2-OFF-01 : les contextes de lecture et de rendu ne partagent ni horloge, ni tirages, ni droits.
#include "TestKit.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <array>
#include <memory>

namespace {
using namespace sbd;
using Access = TensorTestAccess;

struct Trace {
  tensor::Output out;
  std::uint64_t batches;
  int remaining, step;
  tensor::RandomDomains random;

  explicit Trace(const Engine& e) : Trace(Access::bridge(e)) {}
  explicit Trace(const TensorBridge& b)
      : out(b.output()), batches(b.batches()), remaining(b.remaining()), step(b.sequencer().step),
        random(b.sequencer().random()) {}

  bool operator==(const Trace& other) const {
    if (out.gate != other.out.gate || out.pitch != other.out.pitch || batches != other.batches ||
        remaining != other.remaining || step != other.step) return false;
    for (int i = 0; i < tensor::curveCount; ++i)
      if (out.curves[i] != other.out.curves[i]) return false;
    for (int i = 0; i < tensor::randomDomainCount; ++i) {
      auto id = static_cast<tensor::RandomDomain>(i);
      if (random.count(id) != other.random.count(id) || random.state(id) != other.random.state(id)) return false;
    }
    return true;
  }
};

struct Run {
  std::unique_ptr<Engine> owner = std::make_unique<Engine>();
  Engine& engine = *owner;
  TensorBridge& bridge = Access::bridge(engine);
  float left[2049]{}, right[2049]{};

  Run() {
    auto on = sbd::ParamValues::defaults();
    on[sbd::ParamId::TensorEnabled] = 1;
    engine.setParameters(on);
    Access::activate(engine);
    t2::load(bridge.initial);
    TK_CHECK(engine.prepare(48000, 256, Quality::High));
  }

  void block(int sample, int frames, bool offline, bool play = true, bool known = true, bool panic = false) {
    TransportInfo t;
    t.offline = offline;
    t.valid = t.hasPpq = t.hasBpm = t.hasSamples = known;
    t.playing = play && known;
    t.samples = sample;
    t.ppq = 2.0 * sample / engine.setup().hostRate;
    engine.setTransport(t);
    const auto silence = MidiEvent::allSoundOff(0);
    engine.process(left, right, frames, panic ? &silence : nullptr, panic ? 1 : 0);
  }
};

void chunks() {
  Run run;
  for (int rate : {44100, 96000, 48000}) {
    TK_CHECK(run.engine.prepare(rate, 256, Quality::High));
    TK_CHECK(run.bridge.batches() == 0 && run.bridge.remaining() == 0 && !Access::gate(run.engine));
    TK_CHECK(run.bridge.output().gate == 0 && run.bridge.sequencer().patterns[0].length == 64);
    int position = 0;
    for (int n : {0, 17, 48, 0, 1, 63, 64, 65, 127, 128, 257, 512, 2049}) {
      run.block(position, n, false);
      position += n;
      TK_CHECK(run.bridge.batches() == static_cast<std::uint64_t>((position + 63) / 64));
      TK_CHECK(run.bridge.remaining() == (64 - position % 64) % 64);
      if (n != 0) {
        const double expected = ((position - 1) / 64 * 64) * 2.0 * tensor::quarter / rate;
        TK_CHECK(std::abs(run.bridge.transport().position - expected) < 1.e-9);
      }
    }
  }
}

void repeated(bool normal, bool cancel) {
  Run run;
  Run direct;
  run.engine.setAutonomyAuthorized(normal);
  direct.engine.setAutonomyAuthorized(normal);
  run.block(0, 17, false);
  direct.block(0, 17, false);
  TK_CHECK(run.engine.autonomyAuthorized() == normal);
  std::vector<Trace> first;
  bool active = false;
  int live = 17;
  for (int pass = 0; pass < 2; ++pass) {
    for (int k = 0; k < 384; ++k) {
      run.block(k * 64, 64, true);
      TK_CHECK(run.engine.autonomyAuthorized() && run.engine.autonomyNormallyAuthorized() == normal);
      const Trace frame(run.engine);
      active |= frame.out.gate > 0;
      if (pass == 0) first.push_back(frame);
      else TK_CHECK(first[static_cast<size_t>(k)] == frame);
    }
    if (!cancel) run.block(384 * 64, 17, true, false);
    // Retour sans arrêt temps réel intermédiaire. Aucune avancée des tirages du direct pendant le rendu.
    for (int n : {1, 46, 1, 2049, 512, 2049, 2049}) {
      run.block(live, n, false);
      direct.block(live, n, false);
      TK_CHECK(run.engine.autonomyAuthorized() == normal);
      TK_CHECK(Trace(run.engine) == Trace(direct.engine));
      TK_CHECK(Access::gate(run.engine) == Access::gate(direct.engine));
      TK_CHECK(Access::size(run.engine) == Access::size(direct.engine));
      if (Access::gate(run.engine)) {
        TK_CHECK(Access::note(run.engine) == Access::note(direct.engine));
        TK_CHECK(Access::velocity(run.engine) == Access::velocity(direct.engine));
      }
      live += n;
    }
  }
  TK_CHECK(active && first.size() == 384 && first.back().batches == 384);
  run.block(live, 17, false, false);
  TK_CHECK(!Access::gate(run.engine) && run.bridge.output().gate == 0);
}

void returnDuringGate() {
  Run run;
  t2::gates(run.bridge.initial);
  TK_CHECK(run.engine.prepare(48000, 256));
  run.block(0, 17, false);
  TK_CHECK(Access::held(run.engine, 60, true) && Access::velocity(run.engine) == 1);
  run.block(12032, 63, true);
  TK_CHECK(Access::held(run.engine, 67, true) && Access::velocity(run.engine) == 64);
  TK_CHECK(!Access::held(run.engine, 60, true));
  run.block(17, 1, false);
  TK_CHECK(Access::held(run.engine, 60, true) && Access::velocity(run.engine) == 1);
  TK_CHECK(!Access::held(run.engine, 67, true) && run.bridge.remaining() == 46);
  run.block(18, 1, false, false);
  TK_CHECK(!Access::gate(run.engine) && Access::size(run.engine) == 0);
  run.engine.setDrone(true);
  run.block(12032, 63, true);
  TK_CHECK(Access::held(run.engine, 67, true));
  run.block(18, 1, false, false);
  TK_CHECK(!Access::gate(run.engine) && Access::size(run.engine) == 0 && run.engine.telemetry().drone.load());
}

void permissions() {
  Run run;
  run.engine.setAutonomyAuthorized(false);
  run.block(0, 17, true, false, false);
  TK_CHECK(!run.engine.autonomyAuthorized() && run.bridge.output().gate == 0);
  run.block(0, 17, true);
  TK_CHECK(run.engine.autonomyAuthorized() && !run.engine.autonomyNormallyAuthorized());
  run.block(0, 17, false, false, false);
  TK_CHECK(!run.engine.autonomyAuthorized() && !Access::gate(run.engine) && run.bridge.output().gate == 0);
  run.block(0, 64, true);
  run.block(64, 64, true, true, true, true);
  for (bool offline : {true, false}) {
    if (offline) run.block(128, 64, true, false);
    run.block(0, 64, offline, false, false);
    run.block(0, 64, offline);
    TK_CHECK(Access::latched(run.engine) && !run.engine.autonomyAuthorized());
    TK_CHECK(!Access::gate(run.engine) && run.bridge.output().gate == 0);
  }
  run.block(0, 1, false, false);
  TK_CHECK(!Access::latched(run.engine) && !run.engine.autonomyAuthorized());
  run.block(0, 64, false);
  TK_CHECK(run.engine.autonomyNormallyAuthorized());
}
}  // namespace

void test_tensor_offline() {
  const auto before = tk::state().failures;
  chunks();
  for (bool normal : {false, true})
    for (bool cancel : {false, true}) repeated(normal, cancel);
  returnDuringGate();
  permissions();
  tk::result("T2-OFF-01", tk::state().failures == before,
             "retour direct, 2 exports x 384 lots, fin et annulation, autorisations, Inconnu et Panic");
}

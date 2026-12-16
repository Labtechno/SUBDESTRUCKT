// T2-SAFE-01 et T2-RT-01. Tous les événements passent par le vrai Engine::process.
#include "TestKit.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <memory>

namespace {
using namespace sbd;
using Access = TensorTestAccess;
using Event = MidiEvent;

struct Bench {
  std::unique_ptr<Engine> owner = std::make_unique<Engine>();
  Engine& e = *owner;
  TensorBridge& bridge = Access::bridge(e);
  TransportInfo t;
  long long allocations = 0;
  float l[256]{}, r[256]{};

  explicit Bench(bool load = false) {
    auto on = sbd::ParamValues::defaults();
    on[sbd::ParamId::TensorEnabled] = 1;
    e.setParameters(on);
    Access::activate(e);
    if (load) t2::load(bridge.initial);
    else t2::gates(bridge.initial);
    TK_CHECK(e.prepare(48000, 256, Quality::Normal));
    t.valid = t.playing = t.hasPpq = t.hasBpm = t.hasSamples = true;
  }

  void process(int frames, const Event* events, int count) {
    t.ppq = static_cast<double>(t.samples) / 24000.0;
    e.setTransport(t);
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    e.process(l, r, frames, events, count);
    tk::countingAllocations().store(false);
    allocations += tk::allocationCount().load();
    e.modExchange().collectGarbage();
    if (t.valid && t.playing) t.samples += frames;
    TK_CHECK(allocations == 0 && e.telemetry().droppedEvents.load() == 0);
    TK_CHECK(e.telemetry().nonFiniteResets.load() == 0);
  }

  void block(int frames, std::initializer_list<Event> events = {}) {
    process(frames, events.begin(), static_cast<int>(events.size()));
  }

  void until(int sample) {
    while (t.samples < sample) block(std::min(256, sample - static_cast<int>(t.samples)));
  }

  void empty() const {
    TK_CHECK(Access::size(e) == 0 && !Access::gate(e) && bridge.emitted() == -1);
  }
};

void pedal(int value, bool early) {
  Bench b;
  auto& e = b.e;
  b.block(17, {Event::controller(0, 64, value), Event::noteOn(0, 60, 87), Event::noteOff(16, 60)});
  TK_CHECK(Access::held(e, 60, true) && Access::held(e, 60, false) == (value == 64));
  const auto attacks = Access::retriggers(e);
  if (early) {
    b.block(1, {Event::controller(0, 64, 0)});
    TK_CHECK(Access::size(e) == 1 && Access::held(e, 60, true) && Access::velocity(e) == 1);
  }
  // 1 % de 6 000 échantillons, avec minimum natif de deux lots de Gate.
  b.until(128);
  TK_CHECK(Access::held(e, 60, true) && Access::gate(e) && b.bridge.output().gate > 0);
  b.block(1);
  const bool sustained = value == 64 && !early;
  TK_CHECK(!Access::held(e, 60, true) && b.bridge.output().gate == 0);
  TK_CHECK(Access::held(e, 60, false) == sustained && Access::gate(e) == sustained);
  TK_CHECK(Access::retriggers(e) == attacks);
  b.block(1, {Event::controller(0, 64, 0)});
  b.empty();
}

void drone(bool suspend) {
  Bench b;
  b.e.setDrone(true);
  b.block(17);
  TK_CHECK(Access::held(b.e, 60, true));
  if (suspend) b.e.setAutonomyAuthorized(false);
  else b.t.playing = false;
  b.block(1);
  TK_CHECK(b.e.telemetry().drone.load() && b.e.telemetry().autonomySuspended.load() == suspend);
  TK_CHECK(Access::gate(b.e) == !suspend && Access::size(b.e) == 0 && b.bridge.output().gate == 0);
  b.e.setDrone(false);
  b.block(1);
  b.empty();
}

void interrupt(bool reset, int sample) {
  Bench b;
  b.block(1, {Event::noteOn(0, 73, 99)});
  b.until(sample);  // milieu de lot ou date exacte de la troisième porte
  const auto attacks = Access::retriggers(b.e);
  if (reset) b.bridge.reset = true;
  else b.t.playing = false;
  b.block(1);
  TK_CHECK(Access::size(b.e) == 1 && Access::held(b.e, 73, false) && Access::gate(b.e));
  TK_CHECK(Access::retriggers(b.e) == attacks && b.bridge.output().gate == 0);
  b.block(1, {Event::noteOff(0, 73)});
  b.empty();
}

void allNotesOff(bool droneOn, bool simultaneous) {
  Bench b;
  b.e.setDrone(droneOn);
  b.block(17, {Event::controller(0, 64, 127), Event::noteOn(0, 72, 94), Event::noteOff(1, 72)});
  TK_CHECK(Access::size(b.e) == 2);
  if (simultaneous) b.until(12032);
  const auto before = Access::retriggers(b.e);
  b.block(1, {Event::allNotesOff(0)});
  TK_CHECK(!Access::held(b.e, 72, false) && b.bridge.sequencer().running && b.e.autonomyAuthorized());
  if (!simultaneous) {
    TK_CHECK(b.bridge.output().gate > 0 && Access::size(b.e) == 0 && Access::gate(b.e) == droneOn);
    b.until(128);
    TK_CHECK(Access::size(b.e) == 0 && Access::retriggers(b.e) == before);
    b.until(12032);
    b.block(1);
  }
  // Le CC123 supprime les tenues, sans interdire une nouvelle attaque nette au même offset.
  TK_CHECK(Access::size(b.e) == 1 && Access::held(b.e, 67, true) && Access::gate(b.e));
  TK_CHECK(Access::retriggers(b.e) == before + 1);
  b.e.setDrone(false);
  b.t.playing = false;
  b.block(1, {Event::controller(0, 64, 0)});
  b.empty();
}

void panic(bool button, bool simultaneous) {
  Bench b(true);
  b.e.setDrone(true);
  b.t.playing = false;
  b.block(64, {Event::controller(0, 64, 127), Event::noteOn(0, 77, 104), Event::noteOff(1, 77)});
  TK_CHECK(Access::held(b.e, 77, false));
  // Le bouton est décodé par processBlock en allSoundOff(0). CC120 conserve son offset.
  b.bridge.toggleRun = true;
  if (!simultaneous && button) {
    b.block(17);
    TK_CHECK(b.bridge.sequencer().localRun && b.bridge.output().gate > 0);
  }
  const auto attacks = Access::retriggers(b.e);
  const int offset = button || simultaneous ? 0 : 17;
  b.block(64, {Event::allSoundOff(offset)});
  b.empty();
  TK_CHECK(Access::retriggers(b.e) == attacks + (offset ? 1 : 0));
  TK_CHECK(Access::latched(b.e) && !b.e.autonomyAuthorized() && !b.e.telemetry().drone.load());
  TK_CHECK(!b.bridge.sequencer().localRun && !b.bridge.sequencer().running && b.bridge.output().gate == 0);
  for (double cv : b.bridge.output().curves) TK_CHECK(cv == 0);
  b.t.valid = false;
  b.block(256);
  b.t.valid = b.t.offline = true;  // un arrêt hors ligne ne lève pas le verrou
  b.block(64);
  b.t.offline = false;
  b.t.playing = b.t.looping = b.t.hasLoop = true;
  b.t.loopEnd = 1;
  b.t.samples = 23999;
  b.block(64);
  b.t.samples = 63;
  b.block(64);
  TK_CHECK(b.e.telemetry().panics.load() == 1 && Access::latched(b.e) && !b.e.autonomyAuthorized());
  b.empty();
  b.t.playing = false;
  b.block(1);
  TK_CHECK(!Access::latched(b.e) && !b.e.autonomyAuthorized());
  b.empty();
}

void fullQueue(Bench& b) {
  // 512 paires, quatre touches par date. Le dernier relâchement est l'événement 1 024.
  std::array<Event, 1024> events;
  for (int i = 0; i < 128; ++i)
    for (int j = 0; j < 4; ++j) {
      events[8 * i + j] = Event::noteOn(2 * i, 80 + j, 100);
      events[8 * i + 4 + j] = Event::noteOff(2 * i + 1, 80 + j);
    }
  b.process(256, events.data(), static_cast<int>(events.size()));
  TK_CHECK(Access::retriggers(b.e) == 513 && b.bridge.batches() == 4);
  for (int j = 0; j < 4; ++j) TK_CHECK(!Access::held(b.e, 80 + j, false));
}

void matrix(Engine& e, std::uint64_t serial) {
  ModMatrixState m;
  const ModSource historical[]{ModSource::Velocity, ModSource::Note, ModSource::EnvAmp, ModSource::ModWheel};
  for (int i = 0; i < 4; ++i) {
    ModRoute route;
    route.source = serial == 1 ? historical[i] : static_cast<ModSource>(static_cast<int>(ModSource::TensorA) + i);
    route.dest = ParamId::WtX;
    route.depth = serial == 1 ? 0.125f : 0.25f;
    route.polarity = ModPolarity::Free;
    TK_CHECK(modAdd(m, route).ok);
  }
  auto compiled = compileModMatrix(m);
  TK_CHECK(compiled->numRoutes == 4);
  compiled->serial = serial;
  e.modExchange().publish(std::move(compiled));
}

void realtime() {
  const int before = tk::state().failures;
  Bench b(true);
  matrix(b.e, 1);
  fullQueue(b);
  TK_CHECK(b.e.telemetry().modSerial.load() == 1 && Access::size(b.e) == 1);
  int notes = 0, modulations = 0, tensorModulations = 0;
  unsigned curves = 0;
  // Pas 4 lié au pas 5, de l'échantillon 18 048 au changement de hauteur à 24 000.
  for (int k = 4; k < 400; ++k) {
    if (k == 300) matrix(b.e, 2);
    b.block(64);
    TK_CHECK(b.e.telemetry().modSerial.load() == (k < 300 ? 1u : 2u));
    if (b.bridge.output().gate > 0) {
      const int pitch = static_cast<int>(std::lround(127.0 * b.bridge.output().pitch));
      TK_CHECK(Access::gate(b.e) && Access::held(b.e, pitch, true) && Access::note(b.e) == pitch);
      ++notes;
    } else {
      b.empty();
    }
    if (k >= 282 && k <= 375) TK_CHECK(Access::gate(b.e));
    for (int i = 0; i < 4; ++i)
      if (b.bridge.output().curves[i] != 0.0) curves |= 1u << i;
    if (b.e.testEffective(ParamId::WtX) > 0) ++modulations;
    if (k >= 300 && b.e.testEffective(ParamId::WtX) != 0) ++tensorModulations;
  }
  const auto batches = b.bridge.batches();
  TK_CHECK(batches == 400 && notes > 0 && curves == 15 && modulations > 0);
  TK_CHECK(tensorModulations > 0);
  b.t.samples = 96000;
  b.block(17);
  TK_CHECK(b.bridge.transport().position == 4 * tensor::quarter && b.bridge.remaining() == 47);
  b.t.playing = false;
  b.block(1);
  b.empty();
  b.t.offline = b.t.playing = true;
  b.t.samples = 0;
  b.block(129);
  TK_CHECK(b.bridge.batches() == 3 && Access::gate(b.e));
  b.block(256, {Event::allSoundOff(31)});
  b.empty();
  TK_CHECK(Access::latched(b.e) && !b.e.autonomyAuthorized());
  b.t.offline = b.t.playing = false;
  b.block(1);
  b.empty();
  tk::result("T2-RT-01", tk::state().failures == before,
             "%llu lots, %d lots avec note, %d modulés, masque CV %u, %lld allocations/libérations, %u rejets",
             static_cast<unsigned long long>(batches), notes, modulations, curves, b.allocations,
             b.e.telemetry().droppedEvents.load());
}
}  // namespace

void test_tensor_safety() {
  const int before = tk::state().failures;
  pedal(63, false);
  pedal(64, false);
  pedal(64, true);
  for (bool on : {false, true}) {
    drone(on);
    for (bool simultaneous : {false, true}) {
      interrupt(on, simultaneous ? 12032 : 17);
      allNotesOff(on, simultaneous);
      panic(on, simultaneous);
    }
  }
  Bench b;
  fullQueue(b);
  b.empty();
  tk::result("T2-SAFE-01", tk::state().failures == before,
             "CC64 à 63/64, Drone, arrêt, Reset, CC123, CC120, Panic, 1 024 événements et front TENSOR");
  realtime();
}

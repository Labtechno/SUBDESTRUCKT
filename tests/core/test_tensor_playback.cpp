// T3-PLAN § 3, 6 et 9. Le témoin reçoit les commandes et les dates du scénario,
// jamais la sortie du pont. Sous RTSan, c'est Engine::process qui prend les images.
#include "TestKit.h"
#include "core/TensorState.h"
#include "engine/TensorBridge.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <thread>

namespace {
using namespace tensor;
using sbd::Engine;
using sbd::TensorBridge;
using sbd::TensorImage;
using sbd::TensorSettings;
using sbd::TransportInfo;
using Access = sbd::TensorTestAccess;

// 64 lots par noire, donc 240 ticks par lot. Les dates, y compris les fragments
// de bloc, sont représentables exactement en noires et en ticks.
constexpr int rate = 48000, beat = 64, samplesPerBeat = beat * batchFrames;
constexpr double bpm = 60.0 * rate / samplesPerBeat;

struct Grid {
  int numerator = 4, denominator = 4;
  bool rolling = true;
  int start = 0, end = 0;  // bornes de boucle en lots, fin exclue

  int bar() const { return beat * 4 * numerator / denominator; }

  TransportInfo host(int sample) const {
    TransportInfo t;
    t.valid = t.hasPpq = t.hasSamples = t.hasBar = t.hasSignature = t.hasBpm = true;
    t.playing = rolling;
    t.samples = sample;
    t.ppq = double(sample) / samplesPerBeat;
    t.barStart = double(sample / (batchFrames * bar()) * bar()) / beat;
    t.numerator = numerator;
    t.denominator = denominator;
    t.bpm = bpm;
    t.looping = t.hasLoop = end > start;
    t.loopStart = double(start) / beat;
    t.loopEnd = double(end) / beat;
    return t;
  }

  Transport native(int lot, int index) const {
    Transport t;
    t.hostPattern = true;
    t.patternIndex = index;
    t.playing = rolling;
    t.position = lot * 240.0;
    t.barStart = (lot - lot % bar()) * 240.0;
    t.numerator = numerator;
    t.denominator = denominator;
    t.tempo = bpm;
    t.loopEnabled = end > start;
    t.loopStart = start * 240.0;
    t.loopEnd = end * 240.0;
    return t;
  }
};

bool exact(double x, double y) { return std::memcmp(&x, &y, sizeof x) == 0; }

struct Mismatch {};
void require(bool ok, const char* what, int lot) {
  if (!ok) {
    tk::info("T3 lot %d : %s", lot, what);
    tk::check(false, __FILE__, __LINE__, what);
    throw Mismatch{};
  }
}

// Les seize mémoires diffèrent par leurs pas, leurs courbes et leur longueur.
// Les valeurs masquées sont également propres à la génération, pour détecter
// les mélanges même sur une mémoire qui n'est jamais jouée.
TensorImage score(std::uint64_t generation) {
  TensorImage image;
  image.notes = true;
  image.generation = generation;
  for (int m = 0; m < memoryCount; ++m) {
    auto& p = image.patterns[m];
    p.length = static_cast<std::uint8_t>(5 + m);
    for (int i = 0; i < curveCount; ++i) p.curves[i].linear = (m + i) % 2 != 0;
    for (int k = 0; k < stepCount; ++k) {
      p.steps[k] = static_cast<std::uint8_t>(((k % 5 == 4) ? 0 : 128) | (36 + 3 * m + k % 9));
      auto& a = p.articulation[k];
      a.level = static_cast<std::uint8_t>(1 + (m * 5 + k + generation) % 127);
      a.lengthPercent = static_cast<std::uint8_t>(25 + (k * 7) % 50);
      a.tie = k % 5 == 1;
      a.probability = k % 5 == 3 ? 47 : 100;
      for (int i = 0; i < curveCount; ++i)
        p.curves[i].original[k] = static_cast<std::uint16_t>(generation * 101 + m * 53 + i * 7013 + k * 157);
    }
  }
  return image;
}

bool sameImage(const Sequencer& seq, const TensorImage& image) {
  for (int m = 0; m < memoryCount; ++m) {
    const auto& a = seq.patterns[m];
    const auto& b = image.patterns[m];
    if (a.length != b.length) return false;
    for (int i = 0; i < curveCount; ++i) {
      const auto& x = a.curves[i];
      const auto& y = b.curves[i];
      if (x.linear != y.linear || !std::equal(x.original, x.original + stepCount, y.original)) return false;
    }
    for (int k = 0; k < stepCount; ++k) {
      const auto& x = a.articulation[k];
      const auto& y = b.articulation[k];
      if (a.steps[k] != b.steps[k] || x.level != y.level || x.lengthPercent != y.lengthPercent ||
          x.tie != y.tie || x.probability != y.probability) return false;
    }
  }
  return true;
}

struct Witness {
  Sequencer seq{rate};
  unsigned mask = 0;

  void install(const TensorImage& image) {
    std::copy(image.patterns.begin(), image.patterns.end(), seq.patterns);
  }

  Output render(const TensorSettings& s, const Transport& t, bool run, bool reset, bool resync) {
    seq.setGeneration(s.seed, s.locked);
    seq.setPolicy(s.policy);
    seq.setMutation(s.mutation);
    std::uint64_t visits[curveCount];
    for (int i = 0; i < curveCount; ++i) {
      visits[i] = seq.curveObservation(i).event;
      seq.setCurveGeneration(i, s.curves[i]);
    }
    if (resync) seq.requestResync(s.resyncBar);
    seq.setTiming(s.timing);
    const auto output = seq.render(t, run, reset);
    for (int i = 0; i < curveCount; ++i) {
      if (seq.curveObservation(i).event == visits[i]) continue;
      mask &= ~(1u << i);
      if (s.curves[i].bipolar) mask |= 1u << i;
    }
    return output;  // sorties toujours ouvertes côté témoin
  }

  void check(int lot, const TensorBridge& b, const Transport& t, const TensorSettings& s, const Output& out) const {
    const auto& a = b.sequencer();
    const auto& h = b.transport();
    require(h.hostPattern && h.patternIndex == t.patternIndex && h.patternStart == 0 &&
            h.position == t.position && h.barStart == t.barStart && h.playing == t.playing &&
            h.numerator == t.numerator && h.denominator == t.denominator && h.tempo == t.tempo &&
            h.loopEnabled == t.loopEnabled && h.loopStart == t.loopStart && h.loopEnd == t.loopEnd,
            "transport ou demande", lot);
    require(a.playPattern == seq.playPattern && a.requested() == seq.requested() &&
            a.pendingMemory() == seq.pendingMemory() && a.localRun == seq.localRun &&
            a.running == seq.running && a.sounding() == seq.sounding() && a.resyncState == seq.resyncState &&
            a.step == seq.step && exact(a.stepDuration(), seq.stepDuration()) &&
            exact(a.stepFraction(), seq.stepFraction()) && a.policy() == seq.policy(), "PLAY, attente ou phase", lot);
    require(exact(b.output().pitch, out.pitch) && exact(b.output().gate, out.gate), "Pitch ou Gate", lot);
    const auto& p = a.pitchObservation();
    const auto& q = seq.pitchObservation();
    require(p.recorded == q.recorded && p.snapshot == q.snapshot && p.computed == q.computed &&
            p.emitted == q.emitted && p.applied == q.applied && p.choice.displacement == q.choice.displacement &&
            p.choice.selected == q.choice.selected && p.choice.word == q.choice.word && p.choice.reason == q.choice.reason,
            "décision de mutation", lot);
    require(a.random().seed() == seq.random().seed(), "graine", lot);
    for (int i = 0; i < randomDomainCount; ++i) {
      const auto d = static_cast<RandomDomain>(i);
      require(a.random().count(d) == seq.random().count(d) && a.random().state(d) == seq.random().state(d),
              "domaine de tirage", lot);
    }
    require(b.mask() == mask, "masque UNI/BI", lot);
    for (int i = 0; i < curveCount; ++i) {
      const auto& x = a.curveObservation(i);
      const auto& y = seq.curveObservation(i);
      const auto& d = a.drift(i);
      const auto& r = seq.drift(i);
      require(x.step == y.step && x.memory == y.memory && x.event == y.event && exact(x.original, y.original) &&
              exact(x.generated, y.generated) && exact(x.emitted, y.emitted) &&
              d.fixedDrift() == r.fixedDrift() && exact(d.gain(), r.gain()) && exact(d.level(), r.level()) &&
              exact(d.elapsed(), r.elapsed()), "observation ou dérive", lot);
      require(exact(b.output().curves[i], s.output[i] ? out.curves[i] : 0.0), "sortie CV", lot);
    }
  }
};

struct Machine {
  std::unique_ptr<Engine> owner = std::make_unique<Engine>();
  Engine& e = *owner;
  const TensorBridge& b = Access::bridge(e);
  long long allocations = 0;
  int calls = 0;

  Machine() {
    auto on = sbd::ParamValues::defaults();
    on[sbd::ParamId::TensorEnabled] = 1;
    e.setParameters(on);
    TK_CHECK(e.prepare(rate, batchFrames));
  }

  void process(const TransportInfo& t, int n = batchFrames) {
    float left[batchFrames]{}, right[batchFrames]{};
    e.setTransport(t);
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    e.process(left, right, n, nullptr, 0);
    tk::countingAllocations().store(false);
    allocations += tk::allocationCount().load();
    ++calls;
  }
};

struct Selection {
  Machine m;
  Witness witness;
  Grid grid;
  TensorSettings settings;
  int lots = 0, attacks = 0, held = -1;
  unsigned heard = 0;

  Selection() {
    const auto image = score(1);
    witness.install(image);
    m.e.publishTensor(std::make_unique<TensorImage>(image));
  }

  void batch(int n, int index, int presses = 0, bool reset = false, bool fragment = false) {
    auto& e = m.e;
    const auto& b = m.b;
    settings.pattern = index;
    e.setTensorSettings(settings);
    for (int i = 0; i < presses; ++i) e.requestTensorRun();
    if (reset) e.requestTensorReset();
    const auto t = grid.native(n, index);
    const auto out = witness.render(settings, t, presses % 2 != 0, reset, false);
    const auto count = Access::retriggers(e);
    m.process(grid.host(n * batchFrames), fragment ? 17 : batchFrames);
    ++lots;
    const auto verify = [&] {
      witness.check(lots, b, t, settings, out);
      require(e.tensorGeneration() == 1 && e.tensorPlaying() == witness.seq.playPattern &&
              e.tensorPending() == witness.seq.pendingMemory() && b.batches() == std::uint64_t(lots),
              "index ou lot publié", lots);
    };
    verify();
    const int pitch = out.gate > 0 ? int(std::lround(127 * out.pitch)) : -1;
    const bool attack = pitch >= 0 && pitch != held;
    if (attack) ++attacks;
    held = pitch;
    if (pitch >= 0) heard |= 1u << witness.seq.playPattern;
    require(b.emitted() == pitch && Access::gate(e) == (pitch >= 0) && Access::size(e) == int(pitch >= 0) &&
            (pitch < 0 || (Access::note(e) == pitch && Access::held(e, pitch, true) &&
                           Access::velocity(e) == int(std::lround(127 * out.gate)))) &&
            Access::retriggers(e) == count + int(attack), "note, vélocité ou relance en double", lots);
    if (fragment) {
      // Deux autres demandes pendant le même lot. Seule la dernière (6)
      // doit être retenue à sa sortie, sans lire les deux choix entre-temps.
      auto change = settings;
      int offset = 17;
      for (int next : {4, 6}) {
        change.pattern = next;
        e.setTensorSettings(change);
        const int length = next == 4 ? 17 : 30;
        m.process(grid.host(n * batchFrames + offset), length);
        offset += length;
        verify();
        require(Access::retriggers(e) == count + int(attack), "relance dans le reliquat", lots);
      }
    }
    require(b.remaining() == 0, "taille du lot", lots);
  }
};

void patterns() {
  const int before = tk::state().failures;
  int lots = 0, attacks = 0;
  try {
    for (auto signature : {Grid{4, 4}, Grid{7, 8}}) {
      Selection p;
      p.grid = signature;
      auto& e = p.m.e;
      const int bar = signature.bar();
      p.grid.rolling = false;
      for (int index = 0; index < memoryCount; ++index) {
        p.batch(0, index);
        TK_CHECK(e.tensorPlaying() == index && e.tensorPending() == -1);
      }
      p.grid.rolling = true;
      // Sur les trois premières mesures, choix à un lot avant, à la
      // frontière, puis un lot après. Les longueurs ne divisent pas la mesure.
      int request = 0;
      for (int n = 0; n < memoryCount * bar; ++n) {
        if (n == 1) request = 5;
        if (n == 2) request = 9;
        if (n == 3 || n == 6 || n == 14) request = 0;
        if (n == 5) request = 6;
        if (n == 12) request = 8;
        if (n == bar - 1) request = 1;
        if (n == 2 * bar) request = 2;
        if (n > 2 * bar && n % bar == 1 && n / bar + 1 < memoryCount) request = n / bar + 1;
        p.batch(n, request, 0, n == 13, n == 4);
        const int played = n / bar;
        require(e.tensorPlaying() == played && e.tensorPending() == (request == played ? -1 : request),
                "date de la sélection", n);
      }
      TK_CHECK(p.heard == 0xffff && p.attacks > 0);
      int pos = memoryCount * bar;
      p.batch(pos++, 7, 1);  // pause au cours de la lecture hôte
      p.batch(pos++, 13);
      TK_CHECK(!p.m.b.sequencer().running && e.tensorPlaying() == 13);
      p.batch(pos++, 12, 1);
      p.batch(pos++, 8);
      p.batch(18, 8);  // saut arrière
      TK_CHECK(e.tensorPlaying() == 8);
      p.batch(100, 4);  // saut avant
      TK_CHECK(e.tensorPlaying() == 4);
      p.grid.start = 5;
      p.grid.end = 20;
      p.batch(18, 3);
      p.batch(19, 9);
      TK_CHECK(e.tensorPending() == 9);
      p.batch(5, 9);
      TK_CHECK(e.tensorPlaying() == 9 && e.tensorPending() == -1);
      p.grid = signature;
      p.grid.rolling = false;
      p.batch(0, 2, 2);
      TK_CHECK(!p.m.b.sequencer().running);
      for (int n = 0; n <= bar; ++n) {
        p.batch(0, n == 0 ? 11 : 14, n == 0 ? 3 : 0);
        require(p.m.b.sequencer().localRun && e.tensorPlaying() == (n < bar ? 11 : 14),
                "frontière locale", n);
      }
      p.grid.rolling = true;
      p.batch(64, 10);  // reprise hôte en milieu de mesure
      TK_CHECK(e.tensorPlaying() == 10 && e.tensorPending() == -1);
      p.grid.rolling = false;
      p.batch(65, 10);
      TK_CHECK(!p.m.b.sequencer().running && !Access::gate(e) && p.m.allocations == 0);
      lots += p.lots;
      attacks += p.attacks;
    }
  } catch (Mismatch&) {}
  tk::result("T3-PAT-01", tk::state().failures == before && lots && attacks,
             "16 mémoires, 4/4 et 7/8, arrêt, pause, RUN, frontières, sauts, boucle, Reset, %d lots et %d attaques",
             lots, attacks);
}

// Une seule grille, avec des dates de lot déterminées avant le rendu.
// Les réglages sont appliqués par les entrées de production du pont.
struct Playback {
  TensorBridge bridge;
  Witness witness;
  Grid grid;
  TensorSettings s;
  int lots = 0;

  void start(const TensorImage& image) {
    bridge.prepare(rate);
    bridge.setImage(image);
    witness = Witness{};
    witness.install(image);
    lots = 0;
  }

  Output batch(bool run = false, bool reset = false, bool resync = false) {
    const int n = grid.rolling ? lots : 0;
    const auto t = grid.native(n, s.pattern);
    const auto out = witness.render(s, t, run, reset, resync);
    bridge.setSettings(s);
    bridge.toggleRun = run;
    bridge.reset = reset;
    if (resync) bridge.requestResync(s.resyncBar);
    bridge.beginBlock(grid.host(n * batchFrames), true);
    bridge.renderBatch();
    witness.check(lots, bridge, t, s, out);
    bridge.takeFront();
    bridge.advance(batchFrames);
    ++lots;
    return out;
  }
};

void playback() {
  const int before = tk::state().failures;
  int grids = 0, mutations = 0, drift = 0, resyncs = 0, lots = 0;
  unsigned muted = 0, resumed = 0, varied = 0;
  try {
    Playback p;
    auto image = score(1);
    auto& s = p.s;
    for (auto policy : {MusicalPolicy::Legacy, MusicalPolicy::LogicalV1}) {
      s.policy = policy;
      for (int division = 0; division < divisionCount; ++division) {
        s.timing.division = division;
        const int length = int(std::ceil(4 * divisionTicks[division] / 240.0)) + 3;
        for (int swing : {0, 100})
          for (int flags = 0; flags < 32; ++flags) {
            s.timing.swing = swing;
            for (int i = 0; i < timingGroupCount; ++i) s.timing.swung[i] = (flags & (1 << i)) != 0;
            p.start(image);
            for (int n = 0; n < length; ++n) p.batch();
            for (int i = 0; i < curveCount; ++i) TK_CHECK(p.bridge.sequencer().curveObservation(i).event >= 3);
            lots += p.lots;
            ++grids;
          }
      }

      // Les bornes MIDI sont exercées en plus de la gamme et de la fondamentale.
      s.timing = {};
      s.timing.division = 6;
      s.mutation.enabled = true;
      s.seed = 0x89abcdefu;
      for (int root = 0; root < 12; ++root)
        for (int scale = 0; scale < scaleCount; ++scale)
          for (int range : {0, 12})
            for (int probability : {0, 50, 100}) {
              s.mutation.root = root;
              s.mutation.scale = static_cast<ScaleId>(scale);
              s.mutation.range = range;
              s.mutation.probability = probability;
              for (int note : {0, 60, 127}) {
                image.patterns[0].steps[0] = static_cast<std::uint8_t>(128 + note);
                p.start(image);
                p.batch();
                const auto& obs = p.bridge.sequencer().pitchObservation();
                TK_CHECK(obs.recorded == note && obs.emitted >= 0 && obs.emitted <= 127);
                if (probability == 100 && range == 12) TK_CHECK(obs.choice.selected);
                if (!probability || !range) TK_CHECK(!obs.choice.selected);
                mutations += int(obs.applied);
                lots += p.lots;
              }
            }
    }

    image = score(2);
    s.mutation = {true, 77, 7};
    s.timing = {};
    s.timing.division = 5;
    for (bool locked : {true, false})
      for (int speed = 0; speed < 9; ++speed)
        for (bool bipolar : {false, true})
          for (int level : {0, 100}) {
            s.locked = locked;
            for (int i = 0; i < curveCount; ++i) {
              s.curves[i] = {true, 100, 100, (speed + i) % 9, bipolar != (i % 2 != 0), level};
              s.output[i] = true;
            }
            p.start(image);
            for (int n = 0; n < 192; ++n) {
              // Chaque sortie est coupée seule, assez longtemps pour franchir
              // plusieurs visites. Le témoin continue à jouer sans coupure.
              for (int i = 0; i < curveCount; ++i) s.output[i] = n < 32 + 24 * i || n >= 56 + 24 * i;
              const auto raw = p.batch(false, n == 152);
              for (int i = 0; i < curveCount; ++i) {
                if (!s.output[i] && raw.curves[i] != 0) muted |= 1u << i;
                if (n == 56 + 24 * i && raw.curves[i] != 0) resumed |= 1u << i;
                if (p.bridge.sequencer().drift(i).fixedDrift()) varied |= 1u << i;
              }
              if (n == 152) {
                const auto count = p.bridge.sequencer().random().count(RandomDomain::CurveA);
                TK_CHECK(locked ? count == 0 : count > 0);
              }
            }
            lots += p.lots;
            ++drift;
          }

    for (bool local : {false, true})
      for (bool bar : {false, true}) {
        p.grid.rolling = !local;
        s = {};
        s.timing.division = 0;
        s.resyncBar = bar;
        p.start(image);
        const int boundary = bar ? p.grid.bar() : beat;
        for (int n = 0; n < boundary + 2; ++n) {
          p.batch(local && n == 0, false, n == 7);
          const auto state = p.bridge.sequencer().resyncState;
          require(state == (n < 7 ? ResyncState::Idle : n < boundary ? ResyncState::Pending : ResyncState::Applied),
                  "date du Resync Beat/Bar", n);
        }
        lots += p.lots;
        ++resyncs;
      }
    TK_CHECK(grids == 2 * 11 * 2 * 32 && mutations > 0 && drift == 72 && resyncs == 4);
    TK_CHECK(muted == 15 && resumed == 15 && varied == 15);
  } catch (Mismatch&) {}
  tk::result("T3-PLAY-01", tk::state().failures == before && lots,
             "%d lots, %d grilles, 12 x 15, %d mutations, %d cas de dérive, OFF/ON %u/%u, %d Resync",
             lots, grids, mutations, drift, muted, resumed, resyncs);
}

// Le compteur de TestKit est propre au thread. Côté contrôle, allouer chaque
// image AVANT comptage : un delete dans publish est alors un remplacement et
// un delete dans collectGarbage correspond à un retrait du consommateur.
struct Accounting {
  Engine& e;
  long long published = 0, replaced = 0, retired = 0;

  void send(const TensorImage& image) {
    auto pointer = std::make_unique<TensorImage>(image);
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    e.publishTensor(std::move(pointer));
    tk::countingAllocations().store(false);
    ++published;
    replaced += tk::allocationCount().load();
  }

  void collect() {
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    e.collectTensorGarbage();
    tk::countingAllocations().store(false);
    retired += tk::allocationCount().load();
  }
};

void eraseLastGate(bool tied) {
  Machine m;
  Accounting control{m.e};
  TensorSettings settings;
  m.e.setTensorSettings(settings);
  TensorImage empty;
  empty.generation = 1;
  control.send(empty);
  Grid grid;
  grid.rolling = false;
  m.process(grid.host(0));
  TK_CHECK(m.e.tensorGeneration() == 1 && !Access::gate(m.e));
  auto active = empty;
  active.generation = 2;
  active.notes = true;
  auto& p = active.patterns[0];
  p.length = 1;
  p.steps[0] = 128 + 60;
  p.articulation[0] = {97, 99, tied, 100};
  control.send(active);
  grid.rolling = true;
  m.process(grid.host(0), 17);
  TK_CHECK(m.e.tensorGeneration() == 2 && Access::held(m.e, 60, true) && m.b.remaining() == 47);
  const auto attacks = Access::retriggers(m.e);
  empty.generation = 3;
  control.send(empty);
  m.process(grid.host(17), 0);
  TK_CHECK(Access::tensorWaiting(m.e) && m.b.remaining() == 47);
  m.process(grid.host(17), 47);
  TK_CHECK(!Access::tensorWaiting(m.e) && m.e.tensorGeneration() == 2 && m.b.remaining() == 0);
  TK_CHECK(Access::held(m.e, 60, true) && sameImage(m.b.sequencer(), active));
  for (int n = 1; n <= 2 * beat; ++n) {
    m.process(grid.host(n * batchFrames));
    TK_CHECK(m.e.tensorGeneration() == 3 && !Access::gate(m.e) && Access::size(m.e) == 0 &&
             m.b.emitted() == -1 && Access::retriggers(m.e) == attacks);
  }
  control.collect();
  TK_CHECK(sameImage(m.b.sequencer(), empty) && m.allocations == 0 && attacks > 0 &&
           control.retired == 3 && control.replaced == 0);
}

// Reproduire les deux fenêtres de course autour des 46 lectures typées.
// Chaque moitié de la graine et chacun des pas identifient la même révision.
void pairedImages() {
  Machine m;
  auto& e = m.e;
  Grid grid;
  using Id = sbd::ParamId;
  auto p = sbd::ParamValues::defaults();
  p[Id::TensorEnabled] = 1;
  const auto read = [&](std::uint64_t revision, int high, int low) {
    p[Id::TensorMasterSeedHi] = static_cast<float>(high);
    p[Id::TensorMasterSeedLo] = static_cast<float>(low);
    p[Id::TensorPattern] = static_cast<float>(low % 16);
    e.setProjectParameters(p, revision);
  };
  const auto commit = [&](int n) {
    e.finishTensorUpdate(std::make_unique<TensorImage>(score(2 * n)));
  };
  const auto verify = [&](int n) {
    m.process(grid.host(m.calls * batchFrames));
    const auto& seq = m.b.sequencer();
    TK_CHECK(e.tensorGeneration() == std::uint64_t(2 * n) && sameImage(seq, score(2 * n)));
    TK_CHECK(seq.random().seed() == 65537u * n && seq.requested() == n % 16);
  };
  e.beginTensorUpdate();
  commit(1);
  read(e.tensorRevision(), 1, 1);
  verify(1);
  auto first = e.tensorRevision();
  e.beginTensorUpdate();
  read(first, 1, 2);
  verify(1);
  read(e.tensorRevision(), 2, 1);
  commit(2);
  verify(1);
  read(e.tensorRevision(), 2, 2);
  verify(2);
  read(e.tensorRevision(), 2, 2);
  e.beginTensorUpdate();
  commit(3);  // entre la dernière lecture et la prise
  verify(2);
  read(e.tensorRevision(), 3, 3);
  verify(3);
  e.collectTensorGarbage();
  for (int n = 4; n <= 68; ++n) {
    e.beginTensorUpdate();
    commit(n);
    read(e.tensorRevision(), n, n);
    verify(std::min(n, 67));
  }
  TK_CHECK(!Access::canRetireTensor(e) && Access::tensorWaiting(e));
  e.collectTensorGarbage();
  verify(68);

  std::atomic<int> high{68}, low{68};
  std::atomic<int> next{68}, done{68};
  std::thread producer([&] {
    for (int n = 69; n <= 196; ++n) {
      while (next.load() < n) std::this_thread::yield();
      e.beginTensorUpdate();
      high.store(n);
      low.store(n);
      commit(n);
      e.collectTensorGarbage();
      done.store(n);
    }
  });
  for (int n = 69; n <= 196; ++n) {
    next.store(n);
    const auto revision = e.tensorRevision();
    read(revision, high.load(), low.load());
    m.process(grid.host(m.calls * batchFrames));
    const auto serial = e.tensorGeneration();
    const auto& seq = m.b.sequencer();
    TK_CHECK(serial == std::uint64_t(2 * n) || serial == std::uint64_t(2 * n - 2));
    TK_CHECK(seq.random().seed() == 65537u * (serial / 2) && seq.requested() == int(serial / 2 % 16));
    TK_CHECK(sameImage(seq, score(serial)));
    while (done.load() < n) std::this_thread::yield();
    read(e.tensorRevision(), high.load(), low.load());
    verify(n);
  }
  producer.join();
  e.collectTensorGarbage();
  TK_CHECK(m.allocations == 0 && !Access::tensorWaiting(e) && e.tensorRevision() == 392);
}

void realtime() {
  const int before = tk::state().failures;
  pairedImages();
  eraseLastGate(false);
  eraseLastGate(true);
  Machine m;
  auto& e = m.e;
  Accounting control{e};
  const Grid grid;
  TensorSettings settings;
  settings.seed = 0xffffffffu;
  settings.mutation = {true, 100, 8};
  settings.timing.division = 5;
  for (auto& curve : settings.curves) curve = {true, 100, 100, 4, true, 100};
  e.setTensorSettings(settings);

  int taken = 0, sounded = 0;
  bool coherent = true;
  std::uint64_t current = 0;
  const auto consume = [&] {
    m.process(grid.host(m.calls * batchFrames));
    const auto generation = e.tensorGeneration();
    if (generation != current) ++taken;
    coherent &= generation >= current && sameImage(m.b.sequencer(), score(generation));
    current = generation;
    if (Access::gate(e)) ++sounded;
  };

  // Pleine après 64 retraits. Le pointeur de la 65e édition reste disponible,
  // puis la rafale qui suit le remplace avant le prochain bloc admissible.
  for (int n = 1; n <= 64; ++n) {
    TK_CHECK(Access::canRetireTensor(e));
    control.send(score(n));
    consume();
    TK_CHECK(current == std::uint64_t(n) && !Access::tensorWaiting(e));
  }
  TK_CHECK(!Access::canRetireTensor(e) && coherent && taken == 64 && sounded > 0);
  control.send(score(65));
  consume();
  TK_CHECK(current == 64 && Access::tensorWaiting(e) && !Access::canRetireTensor(e));
  for (int n = 66; n <= 160; ++n) control.send(score(n));
  TK_CHECK(control.replaced == 95 && !control.retired);
  control.collect();
  TK_CHECK(control.retired == 64 && Access::canRetireTensor(e));
  consume();
  TK_CHECK(current == 160 && taken == 65 && !Access::tensorWaiting(e));
  control.collect();

  // Le rendez-vous borne le corpus, hors traitement. Les échanges d'images
  // et la collecte ont lieu sur l'autre thread pendant les blocs. L'ordre des
  // prises est libre mais chaque lecture doit correspondre à un bloc complet.
  std::atomic<int> start{0}, finished{0};
  constexpr int rounds = 96, burst = 5;
  std::thread producer([&] {
    for (int i = 1; i <= rounds; ++i) {
      while (start.load(std::memory_order_acquire) < i) std::this_thread::yield();
      for (int j = 1; j <= burst; ++j) control.send(score(160 + (i - 1) * burst + j));
      control.collect();
      finished.store(i, std::memory_order_release);
    }
  });
  for (int i = 1; i <= rounds; ++i) {
    start.store(i, std::memory_order_release);
    consume();
    consume();
    while (finished.load(std::memory_order_acquire) < i) std::this_thread::yield();
    consume();
    TK_CHECK(current == std::uint64_t(160 + i * burst));
  }
  producer.join();
  control.collect();
  TK_CHECK(coherent && current == 160 + rounds * burst && !Access::tensorWaiting(e) && Access::canRetireTensor(e));
  TK_CHECK(taken >= 65 + rounds && control.retired == taken && control.published == control.retired + control.replaced);
  TK_CHECK(m.allocations == 0 && e.telemetry().droppedEvents.load() == 0 && e.telemetry().nonFiniteResets.load() == 0);
  TK_CHECK(m.b.batches() == std::uint64_t(m.calls) && Access::retriggers(e) > 0);
  tk::result("T3-RT-01", tk::state().failures == before,
             "196 générations avec registre, puis %d blocs dont %d avec note, %lld publications, %lld remplacements, %lld retraits, %lld allocations/libérations audio",
             m.calls, sounded, control.published, control.replaced, control.retired, m.allocations);
}
}  // namespace

void runTensorPlaybackTests() {
  patterns();
  playback();
  realtime();
}

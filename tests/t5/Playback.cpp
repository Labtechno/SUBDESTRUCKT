// Le témoin reçoit uniquement la partition, les commandes et les dates du
// scénario. Aucun de ses calculs ne consulte le pont ni sa publication.
#include "Support.h"
#include "TestKit.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cinttypes>
#include <cstdint>
#include <memory>
#include <thread>

namespace t5 {
namespace {
using namespace tensor;
using Access = sbd::TensorTestAccess;
using sbd::TensorFrame;
using sbd::TensorImage;
using sbd::TensorSettings;
using sbd::TransportInfo;

// Les boucles et les frontières tombent sur des dates entières en échantillons.
// Les deux conversions (PPQ hôte et ticks du témoin) sont exactes.
struct Grid {
  int rate = 48000, beat = 4096;
  int num = 4, den = 4;
  int pos = 0, left = 0, right = 0;
  bool rolling = false;

  int bar() const { return beat * 4 * num / den; }
  int at(int delta) const {
    const int n = pos + (rolling ? delta : 0);
    return right > left && n >= right ? left + (n - left) % (right - left) : n;
  }
  TransportInfo host() const {
    TransportInfo t;
    t.valid = t.hasPpq = t.hasBar = t.hasSamples = t.hasSignature = t.hasBpm = true;
    t.samples = pos;
    t.playing = rolling;
    t.ppq = double(pos) / beat;
    t.barStart = double(pos / bar() * bar()) / beat;
    t.numerator = num;
    t.denominator = den;
    t.bpm = 60.0 * rate / beat;
    t.hasLoop = t.looping = right > left;
    t.loopStart = double(left) / beat;
    t.loopEnd = double(right) / beat;
    return t;
  }
  Transport native(int offset, int memory) const {
    Transport t;
    const int sample = at(offset);
    t.hostPattern = true;
    t.patternIndex = memory;
    t.playing = rolling;
    t.tempo = 60.0 * rate / beat;
    t.position = sample * quarter / beat;
    t.barStart = (sample - sample % bar()) * quarter / beat;
    t.numerator = num;
    t.denominator = den;
    t.loopEnabled = right > left;
    t.loopStart = left * quarter / beat;
    t.loopEnd = right * quarter / beat;
    return t;
  }
};

struct Player {
  std::unique_ptr<sbd::Engine> engine = std::make_unique<sbd::Engine>();
  sbd::Engine& e = *engine;
  Grid grid;
  TensorSettings settings;
  Sequencer seq{48000};
  Output out;
  Transport transport;
  TensorFrame frame{};
  std::uint64_t batches = 0, generation = 0;
  int remaining = 0;
  bool known = false;

  void install(const TensorImage& image) {
    std::copy(image.patterns.begin(), image.patterns.end(), seq.patterns);
    generation = image.generation;
    e.publishTensor(std::make_unique<TensorImage>(image));
  }
  bool prepare(int rate, const TensorImage& image) {
    grid.rate = rate;
    seq.setSampleRate(rate);
    auto p = sbd::ParamValues::defaults();
    p[sbd::ParamId::TensorEnabled] = 1;
    e.setParameters(p);
    T5_CHECK(e.prepare(rate, 512));
    T5_CHECK(e.telemetry().tensor.read(frame) && !frame.valid);
    install(image);
    return true;
  }
  void process(const TransportInfo& host, int n) {
    float l[512]{}, r[512]{};
    e.setTensorSettings(settings);
    e.setTransport(host);
    e.process(l, r, n, nullptr, 0);
  }
  void reference(int offset, bool run = false, bool reset = false) {
    transport = grid.native(offset, settings.pattern);
    if (!known) transport.tempo = 120;
    seq.setTiming(settings.timing);
    seq.setGeneration(settings.seed, settings.locked);
    seq.setPolicy(settings.policy);
    seq.setMutation(settings.mutation);
    for (int i = 0; i < curveCount; ++i) seq.setCurveGeneration(i, settings.curves[i]);
    out = seq.render(transport, run && known, reset);
    ++batches;
  }
  bool read() {
    const auto& bridge = Access::bridge(e);
    T5_CHECK(e.telemetry().tensor.read(frame));
    T5_CHECK(bridge.batches() == batches && bridge.remaining() == remaining);
    if (!batches) return !frame.valid;
    const auto& h = bridge.transport();
    T5_CHECK(h.position == transport.position && h.barStart == transport.barStart && h.tempo == transport.tempo);
    T5_CHECK(h.numerator == transport.numerator && h.denominator == transport.denominator &&
             h.loopEnabled == transport.loopEnabled && h.loopStart == transport.loopStart &&
             h.loopEnd == transport.loopEnd && h.patternIndex == transport.patternIndex);
    T5_CHECK(frame.valid && frame.authorized && frame.known == known && frame.hostPlaying == transport.playing);
    T5_CHECK(frame.batch == batches && frame.generation == generation && frame.generation == e.tensorGeneration());
    T5_CHECK(frame.running == seq.running && frame.sounding == seq.sounding() && frame.localRun == seq.localRun);
    T5_CHECK(frame.play == seq.playPattern && frame.next == seq.pendingMemory() &&
             frame.play == e.tensorPlaying() && frame.next == e.tensorPending());
    T5_CHECK(frame.step == seq.step && frame.resync == seq.resyncState && frame.gate == out.gate);
    T5_CHECK(bridge.output().pitch == out.pitch && bridge.output().gate == out.gate);
    return true;
  }
};

// Rejouer chaque scénario à la fois avec ses blocs hôte complets et avec une
// fin de bloc à chaque lot, pour lire aussi les états intermédiaires de 257/512.
struct Clock : Player {
  bool split = false, run = false, reset = false, sync = false;
  unsigned states = 0;

  void toggle() {
    e.requestTensorRun();
    run = !run;
  }
  void resync(bool bar) {
    settings.resyncBar = bar;
    e.setTensorSettings(settings);
    e.requestTensorResync();
    sync = true;
  }
  bool block(int n, bool cut = false, bool absent = false) {
    if (n && (cut || reset)) remaining = 0;
    do {
      const int count = split ? std::min(n, remaining ? remaining : batchFrames) : n;
      if (count && !absent) known = true;
      for (int offset = 0; offset < count;) {
        if (!remaining) {
          if (sync) seq.requestResync(settings.resyncBar);
          reference(offset, run, reset);
          run = reset = sync = false;
          remaining = batchFrames;
          states |= 1u << static_cast<unsigned>(seq.resyncState);
        }
        const int portion = std::min(remaining, count - offset);
        offset += portion;
        remaining -= portion;
      }
      process(absent ? TransportInfo{} : grid.host(), count);
      T5_CHECK(read());
      grid.pos = grid.at(count);
      n -= count;
    } while (n);
    return true;
  }
  bool scenario(int rate, bool byBatch) {
    split = byBatch;
    TensorImage image;
    image.generation = 1;
    image.notes = true;
    for (int m = 0; m < memoryCount; ++m) {
      auto& p = image.patterns[m];
      p.length = 4;
      for (int k = 0; k < 4; ++k) p.steps[k] = static_cast<std::uint8_t>(128 + 48 + m + k);
    }
    T5_CHECK(prepare(rate, image));
    // T3-HOST. Le changement de mémoire et RUN attendent le prochain lot.
    grid.beat = rate / 2;
    T5_CHECK(block(0, false, true));
    toggle();
    T5_CHECK(block(64, false, true) && !frame.known && !frame.running);
    toggle();
    toggle();
    settings.pattern = 2;
    T5_CHECK(block(17) && frame.known && !frame.running && frame.play == 2);
    settings.pattern = 4;
    T5_CHECK(block(47) && frame.play == 2);
    settings.pattern = 6;
    for (int n = 0; n < 3; ++n) toggle();
    T5_CHECK(block(0) && block(1) && frame.localRun && Access::held(e, 54, true));
    settings.pattern = 9;
    resync(false);
    T5_CHECK(block(257) && frame.next == 9 && frame.resync == ResyncState::Pending);
    settings.pattern = 6;
    T5_CHECK(block(512) && frame.next == -1 && Access::held(e, 54, true));
    auto offline = grid.host();
    offline.offline = true;
    process(offline, 64);
    T5_CHECK(block(64) && Access::held(e, 54, true));
    const auto attacks = Access::retriggers(e);
    reset = true;
    e.requestTensorReset();
    for (int i = 0; i < 2; ++i) {
      T5_CHECK(block(64) && frame.gate == 0 && !Access::gate(e) && !Access::held(e, 54, true));
      T5_CHECK(Access::retriggers(e) == attacks);
    }
    // Le premier échantillon du troisième lot est exactement le n° 128.
    for (int n : {1, 63}) {
      T5_CHECK(block(n) && frame.gate > 0 && Access::held(e, 54, true) && Access::gate(e));
      T5_CHECK(Access::note(e) == 54 && Access::size(e) == 1 && Access::retriggers(e) == attacks + 1);
    }

    grid.beat = 4096;
    grid.rolling = true;
    T5_CHECK(block(64, true) && frame.hostPlaying && frame.running && frame.localRun);
    T5_CHECK(block(64, false, true) && frame.hostPlaying && frame.known);
    toggle();
    T5_CHECK(block(64) && frame.hostPlaying && !frame.running);
    toggle();
    T5_CHECK(block(64) && frame.running);
    resync(false);
    T5_CHECK(block(64) && frame.resync == ResyncState::Pending);
    for (int n = 5; n <= 64; ++n) {
      T5_CHECK(block(64));
      T5_CHECK(frame.resync == (n == 64 ? ResyncState::Applied : ResyncState::Pending));
    }
    resync(true);
    for (int n = 65; n <= 256; ++n) {
      T5_CHECK(block(64));
      T5_CHECK(frame.resync == (n == 256 ? ResyncState::Applied : ResyncState::Pending));
    }
    // Changer le tempo et la mesure en conservant la même position musicale.
    grid.beat *= 2;
    grid.pos *= 2;
    grid.num = 7;
    grid.den = 8;
    T5_CHECK(block(17) && block(47) && block(257));
    // Saut avec lot incomplet, puis boucle courte sans aucune noire entière.
    grid.left = grid.beat / 4;
    grid.right = grid.left + 512;
    grid.pos = grid.right - 128;
    T5_CHECK(block(64, true));
    resync(false);
    T5_CHECK(block(64) && frame.resync == ResyncState::Unavailable);
    T5_CHECK(block(512) && block(257) && block(512));
    grid.left = grid.right = 0;
    grid.pos = 7 * grid.beat;
    T5_CHECK(block(1, true) && block(64) && block(0));
    grid.rolling = false;
    T5_CHECK(block(64, true) && !frame.hostPlaying && !frame.localRun && !frame.running && !Access::gate(e));
    T5_CHECK(states == 15u);
    return true;
  }
};

// Contrairement au stockage circulaire du produit, le témoin déplace un
// tableau complet à chaque retour et efface les deux tableaux à la rupture.
struct History {
  struct Point {
    bool seen = false, bipolar = false;
    double value = 0;
  };
  std::array<Point, stepCount> current{}, previous{};
  int last = -1;
  std::uint64_t turn = 0;

  void visit(const CurveObservation& v, bool bipolar) {
    if (last == -1 || v.step <= last) {
      previous = current;
      current = {};
      ++turn;
    }
    last = v.step;
    current[last] = {true, bipolar, v.generated};
  }
  bool check(const TensorFrame& frame, int i, const CurveObservation& v) const {
    const auto& t = frame.tracks[i];
    T5_CHECK(t.valid == (last >= 0));
    if (t.valid) {
      T5_CHECK(t.turn == turn && t.event == v.event && t.step == last && t.step == v.step);
      T5_CHECK(t.memory == v.memory && t.memory == frame.play);
      T5_CHECK(t.original == v.original && t.generated == v.generated);
    }
    for (int k = 0; k < stepCount; ++k) {
      for (unsigned bank = 0; bank < 2; ++bank) {
        const auto& point = t.points[bank][k];
        const bool latest = (turn & 1u) == bank;
        const auto& expected = latest ? current[k] : previous[k];
        const bool visible = point.epoch == frame.epoch && point.turn > 0 &&
                             (point.turn == t.turn || point.turn + 1 == t.turn);
        T5_CHECK(visible == expected.seen);
        if (visible) {
          T5_CHECK(point.turn == (latest ? turn : turn - 1));
          T5_CHECK(point.generated == expected.value && point.bipolar == expected.bipolar);
        }
      }
    }
    return true;
  }
};

struct Observations : Player {
  std::array<History, curveCount> history{};
  unsigned mask = 0, linear = 0, drift = 0;
  bool splitSteps = false;

  void observe(int offset, bool reset, bool rupture) {
    std::array<CurveObservation, curveCount> before{};
    for (int i = 0; i < curveCount; ++i) before[i] = seq.curveObservation(i);
    const int memory = seq.playPattern;
    const auto status = seq.resyncState;
    reference(offset, false, reset);
    const bool applied = status == ResyncState::Pending && seq.resyncState == ResyncState::Applied;
    if (rupture || reset || applied || seq.playPattern != memory) history = {};
    for (int i = 0; i < curveCount; ++i) {
      const auto& v = seq.curveObservation(i);
      const unsigned bit = 1u << i;
      if (v.event != before[i].event) {
        const bool bi = settings.curves[i].bipolar;
        mask = bi ? mask | bit : mask & ~bit;
        history[i].visit(v, bi);
      } else if (history[i].last >= 0 && v.original != before[i].original && v.generated != before[i].generated) {
        linear |= bit;
      }
      if (!settings.output[i] && v.generated != v.original && out.curves[i] != 0 &&
          seq.random().count(curveDomain(i)) != 0) drift |= bit;
    }
    splitSteps |= history[0].last >= 0 && history[1].last >= 0 && history[0].last != history[1].last;
  }
  bool audio(int lots, bool inspect, bool rupture = false, bool reset = false) {
    const auto previousPlay = seq.playPattern;
    const auto previousStatus = seq.resyncState;
    const auto previousEpoch = frame.epoch;
    const bool hadFrame = frame.valid;
    if (reset) e.requestTensorReset();
    for (int k = 0; k < lots; ++k) observe(k * batchFrames, reset && !k, rupture && !k);
    process(grid.host(), lots * batchFrames);
    grid.pos = grid.at(lots * batchFrames);
    if (!inspect) return true;
    T5_CHECK(read());
    const bool applied = previousStatus == ResyncState::Pending && seq.resyncState == ResyncState::Applied;
    const bool change = rupture || reset || applied || seq.playPattern != previousPlay;
    T5_CHECK(!hadFrame || (frame.epoch != previousEpoch) == change);
    T5_CHECK(frame.bipolar == mask && e.telemetry().tensorBipolarMask.load() == mask);
    const auto& bridge = Access::bridge(e);
    for (int i = 0; i < curveCount; ++i) {
      const auto& v = seq.curveObservation(i);
      const auto& actual = bridge.sequencer().curveObservation(i);
      T5_CHECK(actual.step == v.step && actual.event == v.event && actual.memory == v.memory &&
               actual.original == v.original && actual.generated == v.generated);
      T5_CHECK(history[i].check(frame, i, v));
      T5_CHECK(bridge.output().curves[i] == 0);
    }
    return true;
  }
  bool scenario(bool sparse) {
    TensorImage image;
    image.generation = 1;
    for (int m = 0; m < 2; ++m) {
      auto& p = image.patterns[m];
      p.length = m ? 1 : stepCount;
      for (int i = 0; i < curveCount; ++i) {
        p.curves[i].linear = (i % 2) != 0;
        for (int k = 0; k < stepCount; ++k)
          p.curves[i].original[k] = static_cast<std::uint16_t>(7000 + 5003 * i + k * 1793 + m * 941);
      }
    }
    T5_CHECK(prepare(48000, image));
    settings.seed = 0x89abcdefu;
    settings.timing = Timing{5, 75, {true, false, true, false, true}};
    for (int i = 0; i < curveCount; ++i) {
      settings.output[i] = false;
      settings.curves[i] = CurveGeneration{true, 100, 65, 2, i >= 2, 71};
    }
    known = grid.rolling = true;
    grid.right = grid.bar();
    // Quatre lots par pas, Swing de B/D retardé d'un lot sur les pas impairs.
    // La seconde exécution omet des lectures pendant plus de deux tours et
    // regroupe des visites dans des blocs de 512, sans autre consommateur.
    for (int n = 0; n < 768;) {
      if (n == 3 || n == 264)
        for (auto& curve : settings.curves) curve.bipolar = !curve.bipolar;
      if (n == 760) settings.pattern = 1;
      const bool grouped = sparse && n >= 8 && n < 760;
      const int count = grouped ? 8 : 1;
      T5_CHECK(audio(count, !grouped || n == 752));
      if (n == 3) T5_CHECK(frame.bipolar == 12);
      if (n == 4) T5_CHECK(frame.bipolar == 9);
      if (n == 5) T5_CHECK(frame.bipolar == 3);
      n += count;
    }
    T5_CHECK(splitSteps && linear == 10 && drift == 15 && frame.play == 0 && frame.next == 1);
    for (const auto& t : frame.tracks) T5_CHECK(t.turn == 3 && t.event == 192 && t.step == 63);
    // La mémoire suivante n'a qu'un pas. Chaque retour au même indice est
    // une visite nouvelle, contrairement à l'interpolation dans un segment.
    for (int n = 0; n < 16; ++n) T5_CHECK(audio(1, !sparse || n == 0 || n == 15));
    T5_CHECK(frame.play == 1 && frame.next == -1);
    for (const auto& t : frame.tracks) T5_CHECK(t.turn == 4 && t.event == 196 && t.step == 0);

    // Revenir en milieu de pas, après les deux dates de Swing. Le séquenceur
    // conserve les valeurs de sortie mais aucune visite de l'ancienne époque.
    grid.pos = 6 * batchFrames;
    for (int n = 6; n <= 68; ++n) {
      if (n == 9) ++settings.seed;
      if (n == 14) {
        ++image.generation;
        image.patterns[1].curves[0].original[0] = 5454;
        install(image);
      }
      if (n == 19) {
        seq.requestResync(false);
        e.requestTensorResync();
      }
      T5_CHECK(audio(1, true, n == 6 || n == 9 || n == 14, n == 16));
      if (n == 6 || n == 9 || n == 14 || n == 16)
        for (const auto& t : frame.tracks) T5_CHECK(!t.valid);
      if (n == 64) {
        T5_CHECK(frame.resync == ResyncState::Applied);
        for (const auto& t : frame.tracks) T5_CHECK(t.valid && t.turn == 1);
      }
    }
    return true;
  }
};

}  // namespace

bool clockTest() {
  for (int rate : {44100, 48000, 96000})
    for (bool split : {false, true}) {
      Clock c;
      T5_CHECK(c.scenario(rate, split));
    }
  return true;
}

bool obsTest() {
  for (bool sparse : {false, true}) {
    Observations o;
    T5_CHECK(o.scenario(sparse));
  }
  return true;
}

}  // namespace t5

// T5-RT-01 — la charge est identique avec ou sans RealtimeSanitizer.

namespace sbd {
struct TensorPublicationProbe {
  // Simulation déterministe du producteur interrompu entre les deux
  // marqueurs. Le lecteur doit rendre la main même sans aucune progression.
  static bool bounds() {
    TensorPublication p{};
    TensorFrame f{};
    p.sequence.store(1);
    T5_CHECK(!p.read(f));
    p.sequence.store(2);
    T5_CHECK(p.read(f) && !f.valid);
    // Deux extrémités de la grille, puis lecture de la seule colonne 64.
    TensorDirty dirty{};
    f.valid = true;
    f.tracks[0].points[0][0].epoch = 17;
    f.tracks[3].points[1][63].epoch = 42;
    dirty[0][0] = 1;
    dirty[3][1] = std::uint64_t{1} << 63;
    p.publish(f, dirty);
    T5_CHECK(p.sequence.load() == 4);
    f = {};
    T5_CHECK(p.read(f, std::uint64_t{1} << 63) && f.valid);
    T5_CHECK(!f.tracks[0].points[0][0].epoch && f.tracks[3].points[1][63].epoch == 42);
    T5_CHECK(p.read(f) && f.tracks[0].points[0][0].epoch == 17);
    p.invalidate();
    T5_CHECK(p.read(f) && !f.valid);
    return true;
  }
};
}  // namespace sbd

namespace t5::rt {
using namespace sbd;
using Word = std::uint64_t;
constexpr Word total = 100000;
constexpr Word selected = (Word{1} << 63) | (Word{1} << 32) | (Word{1} << 31) | 1;
static_assert(tensor::curveCount == 4 && tensor::stepCount == 64);

// Chaque parité décrit un état. Le numéro unique permet de déceler aussi
// un mélange entre deux occurrences du même état (retour de A après B).
void pattern(TensorFrame& f, Word n) {
  const bool a = (n & 1) != 0;
  f.valid = true;
  f.known = f.authorized = f.hostPlaying = f.running = f.sounding = a;
  f.localRun = !a;
  f.play = a ? 0 : 15;
  f.next = a ? 14 : -1;
  f.step = a ? 63 : -1;
  f.generation = (Word{1} << 35) + 2 * n;
  f.batch = n;
  f.epoch = (Word{1} << 36) + n;
  f.bipolar = a ? 5 : 10;
  f.gate = a ? 0.875 : 0.0;
  f.resync = a ? tensor::ResyncState::Applied : tensor::ResyncState::Unavailable;
  for (int i = 0; i < 4; ++i) {
    auto& t = f.tracks[i];
    t.valid = a != ((i & 1) != 0);
    t.step = a ? 63 - i : i;
    t.memory = f.play;
    t.event = n * 4 + i;
    t.turn = n + 2;
    t.original = (a ? i + 1 : i + 5) / 16.0;
    t.generated = 1.0 - t.original;
    for (int slot = 0; slot < 2; ++slot) {
      for (int step : {0, 31, 32, 63}) {
        auto& point = t.points[slot][step];
        point.epoch = f.epoch;
        point.turn = t.turn - ((t.turn & 1) != static_cast<Word>(slot));
        point.generated = (step + 64 * slot + 128 * i + (a ? 512 : 0)) / 1024.0;
        point.bipolar = (f.bipolar & (1u << i)) != 0;
      }
    }
  }
}

bool same(const TensorFrame& x, const TensorFrame& y, Word mask = ~Word{0}) {
  if (x.valid != y.valid || x.known != y.known || x.authorized != y.authorized ||
      x.hostPlaying != y.hostPlaying || x.localRun != y.localRun || x.running != y.running ||
      x.sounding != y.sounding || x.play != y.play || x.next != y.next || x.step != y.step ||
      x.generation != y.generation || x.batch != y.batch || x.epoch != y.epoch ||
      x.bipolar != y.bipolar || x.gate != y.gate || x.resync != y.resync) return false;
  for (int i = 0; i < 4; ++i) {
    const auto& a = x.tracks[i];
    const auto& b = y.tracks[i];
    if (a.valid != b.valid || a.step != b.step || a.memory != b.memory || a.event != b.event ||
        a.turn != b.turn || a.original != b.original || a.generated != b.generated) return false;
    for (int slot = 0; slot < 2; ++slot) {
      for (int step = 0; step < 64; ++step) {
        if (!(mask & (Word{1} << step))) continue;
        const auto& p = a.points[slot][step];
        const auto& q = b.points[slot][step];
        if (p.epoch != q.epoch || p.turn != q.turn || p.generated != q.generated ||
            p.bipolar != q.bipolar) return false;
      }
    }
  }
  return true;
}

bool publish(TensorPublication& p, TensorFrame& f) noexcept SBD_NONBLOCKING {
  TensorDirty dirty{};
  for (auto& track : dirty)
    for (auto& bits : track) bits = selected;
  p.publish(f, dirty);
  for (const auto& track : dirty)
    for (auto bits : track)
      if (bits) return false;
  return true;
}

bool exercise(bool concurrent) {
  TensorPublication p{};
  TensorFrame sent{}, got{}, expected{};
  T5_CHECK(p.read(got) && !got.valid);
  // Case empoisonnée, jamais signalée. Une copie de toute la grille la publierait.
  sent.tracks[0].points[0][1].epoch = 12345;
  Word seen[2]{}, misses = 0, last = 0, middle = 0;
  bool coherent = true, cleared = true;
  auto read = [&](Word exact) {
    const auto mask = exact ? ~Word{0} : selected;
    if (!p.read(got, mask)) {
      ++misses;
      if (exact) coherent = false;
      return;
    }
    const Word n = got.batch;
    pattern(expected, n);
    if (n < 1 || n > total || n < last || (exact && n != exact) || !same(got, expected, mask)) {
      coherent = false;
      return;
    }
    ++seen[n & 1];
    if (n > 1 && n < total) ++middle;
    last = n;
  };
  tk::allocationCount().store(0);
  auto send = [&](Word n) {
    pattern(sent, n);
    tk::countingAllocations().store(true);
    const bool ok = publish(p, sent);
    tk::countingAllocations().store(false);
    cleared &= ok;
  };
  send(1);
  if (!concurrent) {
    read(1);
    for (Word n = 2; n <= total; ++n) {
      send(n);
      if (n % 127 == 0) read(n);
    }
    read(total);
  } else {
    // Le banc synchronise le départ hors publication. Aucun acquittement
    // du lecteur entre les écritures. Il peut manquer des lots entiers.
    std::atomic<bool> ready{false}, done{false};
    std::thread reader([&] {
      read(1);
      ready.store(true);
      while (!done.load()) read(0);
      read(total);
    });
    while (!ready.load()) std::this_thread::yield();
    for (Word n = 2; n <= total; ++n) {
      send(n);
      if (n % 127 == 0) std::this_thread::yield();  // entre deux appels audio
    }
    done.store(true);
    reader.join();
  }
  const auto allocations = tk::allocationCount().load();
  std::printf("  RT %s : %" PRIu64 " publications, A %" PRIu64 ", B %" PRIu64
              ", lectures differees %" PRIu64 ", dernier %" PRIu64 ", allocations/liberations %lld\n",
              concurrent ? "concurrent" : "ralenti", total, seen[1], seen[0], misses, last, allocations);
  T5_CHECK(cleared && coherent && seen[0] && seen[1] && middle && last == total && allocations == 0);
  return true;
}

bool exportAndStop(bool panic) {
  auto engine = std::make_unique<Engine>();
  auto& e = *engine;
  auto& bridge = TensorTestAccess::bridge(e);
  TensorTestAccess::activate(e);
  t2::gates(bridge.initial);
  auto initial = ParamValues::defaults();
  initial[ParamId::TensorEnabled] = 1;
  e.setParameters(initial);
  T5_CHECK(e.prepare(48000, 256, Quality::Normal));
  TensorFrame live{}, current{};
  const auto& p = e.telemetry().tensor;
  T5_CHECK(p.read(live) && !live.valid);
  float left[256]{}, right[256]{};
  tk::allocationCount().store(0);
  auto block = [&](int sample, int size, bool offline, bool silence = false) {
    TransportInfo t;
    t.valid = t.hasPpq = t.hasBpm = t.hasSamples = t.playing = true;
    t.offline = offline;
    t.samples = sample;
    t.ppq = sample / 24000.0;
    e.setTransport(t);
    const auto event = MidiEvent::allSoundOff(0);
    tk::countingAllocations().store(true);
    e.process(left, right, size, silence ? &event : nullptr, silence ? 1 : 0);
    tk::countingAllocations().store(false);
  };
  block(0, 17, false);
  T5_CHECK(p.read(live) && live.valid && live.running && live.sounding && live.gate > 0);
  // La demande du direct attend le deuxième lot. L'export joue une autre
  // position et atteint plusieurs lots avant le retour aux 46 échantillons.
  bridge.requestResync(false);
  block(17, 1, false);
  T5_CHECK(p.read(current) && same(current, live) && live.resync == tensor::ResyncState::Idle);
  for (int k = 0; k < 4; ++k) {
    block(12000 + k * 256, 256, true);
    T5_CHECK(p.read(current) && same(current, live));
    T5_CHECK(bridge.sequencer().resyncState == tensor::ResyncState::Idle);
  }
  T5_CHECK(bridge.batches() == 16);
  block(18, 46, false);
  T5_CHECK(p.read(current) && same(current, live));
  block(64, 64, false);
  T5_CHECK(p.read(current) && current.valid && current.batch == live.batch + 1);
  T5_CHECK(current.resync == tensor::ResyncState::Pending);
  if (!panic) e.setAutonomyAuthorized(false);
  block(128, 64, false, panic);
  T5_CHECK(p.read(current) && !current.valid && !e.autonomyAuthorized());
  T5_CHECK(TensorTestAccess::latched(e) == panic && e.telemetry().panics.load() == (panic ? 1u : 0u));
  T5_CHECK(!TensorTestAccess::gate(e) && !bridge.sequencer().running);
  T5_CHECK(tk::allocationCount().load() == 0);
  return true;
}
}  // namespace t5::rt

bool t5::rtTest() {
  T5_CHECK(sbd::TensorPublicationProbe::bounds());
  T5_CHECK(rt::exercise(false));
  T5_CHECK(rt::exercise(true));
  T5_CHECK(rt::exportAndStop(true));
  T5_CHECK(rt::exportAndStop(false));
  return true;
}

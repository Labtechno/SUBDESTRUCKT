// T5b §§ 2 et 6 — moteur réel sans JUCE, même parcours en Release et sous RTSan.
#include "TestKit.h"
#include "dsp/WtBank.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

// Compteur du seul fil audio. Les publications et destructions du producteur
// ne sont pas dans le domaine temps réel. RTSan instrumente aussi malloc/free.
void* operator new(std::size_t n) {
  if (tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  if (auto* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete(void* p) noexcept {
  if (p && tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  std::free(p);
}
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { operator delete(p); }

namespace {
using namespace sbd;
using Access = TensorTestAccess;
using Id = ParamId;
using Event = MidiEvent;
using Source = ModSource;
using Word = std::uint64_t;
namespace fs = std::filesystem;
constexpr int lot = tensor::batchFrames;
static_assert(lot == 64 && tensor::curveCount == 4 && tensor::memoryCount == 16);
constexpr int capacity = 4096;
constexpr int rate = 48000;
fs::path evidence;
std::string context;

void require(bool ok, const char* text, int line) {
  if (!ok) throw std::runtime_error("Audio.cpp:" + std::to_string(line) + " " + context + " " + text);
}
#define VERIFY(x) require(static_cast<bool>(x), #x, __LINE__)

Source lane(int i) { return static_cast<Source>(static_cast<int>(Source::TensorA) + i); }
Id param(Id begin, int offset) { return static_cast<Id>(idx(begin) + offset); }

struct Clock {
  int sample = 0, beat = 8192, num = 4, den = 4, left = 0, right = 0;
  bool rolling = true, offline = false;

  int bar() const { return beat * 4 * num / den; }
  int at(int n) const {
    const int pos = sample + (rolling ? n : 0);
    return right > left && pos >= right ? left + (pos - left) % (right - left) : pos;
  }
  TransportInfo host(bool ppq = true) const {
    TransportInfo t;
    t.valid = t.hasSignature = t.hasSamples = t.hasBpm = true;
    t.playing = rolling;
    t.offline = offline;
    t.hasPpq = t.hasBar = ppq;
    t.samples = sample;
    t.bpm = 60.0 * rate / beat;
    t.ppq = ppq ? double(sample) / beat : 0;
    t.barStart = ppq ? double(sample / bar() * bar()) / beat : 0;
    t.numerator = num;
    t.denominator = den;
    t.looping = t.hasLoop = right > left;
    t.loopStart = double(left) / beat;
    t.loopEnd = double(right) / beat;
    return t;
  }
  // Dates du témoin en ticks tirées des positions entières du scénario.
  // Les battements des épreuves d'horloge sont des puissances de deux.
  tensor::Transport native(int n, int memory) const {
    tensor::Transport t;
    const int pos = at(n);
    t.hostPattern = true;
    t.patternIndex = memory;
    t.playing = rolling;
    t.position = tensor::quarter * pos / beat;
    t.tempo = 60.0 * rate / beat;
    t.barStart = tensor::quarter * (pos - pos % bar()) / beat;
    t.numerator = num;
    t.denominator = den;
    t.loopEnabled = right > left;
    t.loopStart = tensor::quarter * left / beat;
    t.loopEnd = tensor::quarter * right / beat;
    return t;
  }
};

TensorImage score(Word revision = 0, bool tie = false) {
  TensorImage image;
  image.notes = true;
  image.generation = revision;
  for (int m = 0; m < tensor::memoryCount; ++m) {
    auto& p = image.patterns[m];
    p.length = 4;
    for (int k = 0; k < 4; ++k) {
      p.steps[k] = static_cast<std::uint8_t>((k != 3 ? 128 : 0) + 60 + m + k * 4);
      p.articulation[k] = {100, 95, tie && k == 0, 100};
      for (int i = 0; i < 4; ++i)
        p.curves[i].original[k] = static_cast<std::uint16_t>(44000 + 3200 * i + 1500 * k + m + revision % 100);
    }
  }
  return image;
}

ParamValues params(bool enabled = true) {
  auto p = ParamValues::defaults();
  p[Id::TensorEnabled] = enabled ? 1.f : 0.f;
  p[Id::AmpRelease] = 0.005f;
  return p;
}

struct Rig {
  std::unique_ptr<Engine> owner = std::make_unique<Engine>();
  Engine& e = *owner;
  TensorBridge& bridge = Access::bridge(e);
  ParamValues p = params();
  Clock clock;
  std::array<float, capacity> l{}, r{};

  void prepare(const TensorImage& image, const ModMatrixState& matrix = {}, int sampleRate = rate) {
    e.setProjectParameters(p, e.tensorRevision());
    e.publishTensor(std::make_unique<TensorImage>(image));
    e.setModMatrixImmediate(*compileModMatrix(matrix));
    VERIFY(e.prepare(sampleRate, 256));
    clock = {};
    if (sampleRate != rate) clock.beat = rate / 2;
  }
  void render(int n, const TransportInfo& t, const Event* events = nullptr, int count = 0, double* tap = nullptr) {
    VERIFY(n >= 0 && n <= capacity);
    e.setTransport(t);
    e.process(l.data(), r.data(), n, events, count, tap);
    for (int i = 0; i < n; ++i) VERIFY(std::isfinite(l[i]) && std::isfinite(r[i]));
    clock.sample = clock.at(n);
  }
  void play(int n, const Event* events = nullptr, int count = 0, bool ppq = true, double* tap = nullptr) {
    e.setProjectParameters(p, e.tensorRevision());
    auto t = clock.host(ppq);
    t.bpm *= e.setup().hostRate / rate;
    render(n, t, events, count, tap);
  }
  void enabled(bool on) { p[Id::TensorEnabled] = on ? 1.f : 0.f; }
  void publish(const ModMatrixState& matrix) {
    e.modExchange().collectGarbage();
    e.modExchange().publish(compileModMatrix(matrix));
  }
  void silentTensor() const {
    VERIFY(bridge.emitted() == -1 && bridge.output().gate == 0 && bridge.remaining() == 0);
    VERIFY(bridge.mask() == 0 && !bridge.sequencer().localRun && !bridge.sequencer().running);
    for (int i = 0; i < 4; ++i) {
      const auto cv = e.testSource(lane(i));
      VERIFY(cv == 0 && !std::signbit(cv));
      VERIFY(bridge.output().curves[i] == 0 && !std::signbit(bridge.output().curves[i]));
    }
    for (int k = 0; k < 128; ++k) VERIFY(!Access::held(e, k, true));
    if (!clock.offline) {
      TensorFrame f{};
      VERIFY(e.telemetry().tensor.read(f, 0) && !f.valid);
      VERIFY(e.telemetry().tensorBipolarMask.load() == 0);
    }
  }
};

bool sameSamples(const Rig& a, const Rig& b, int n) {
  return std::memcmp(a.l.data(), b.l.data(), n * sizeof(float)) == 0 &&
         std::memcmp(a.r.data(), b.r.data(), n * sizeof(float)) == 0;
}
void sameVoice(const Rig& a, const Rig& b) {
  VERIFY(Access::size(a.e) == Access::size(b.e) && Access::gate(a.e) == Access::gate(b.e));
  VERIFY(a.e.testCurrentNote() == b.e.testCurrentNote() && Access::velocity(a.e) == Access::velocity(b.e));
  for (int k = 0; k < 5; ++k) VERIFY(a.e.testEnvStage(k) == b.e.testEnvStage(k));
  VERIFY(a.e.testSource(Source::EnvAmp) == b.e.testSource(Source::EnvAmp));
}
bool sameDraws(const tensor::RandomDomains& a, const tensor::RandomDomains& b) {
  if (a.seed() != b.seed()) return false;
  for (int k = 0; k < tensor::randomDomainCount; ++k) {
    const auto id = static_cast<tensor::RandomDomain>(k);
    if (a.count(id) != b.count(id) || a.state(id) != b.state(id)) return false;
  }
  return true;
}

ModRoute link(Source source, Id dest, float depth, ModRate mode = ModRate::Audio) {
  ModRoute r;
  r.source = source;
  r.dest = dest;
  r.depth = depth;
  r.rate = mode;
  return r;
}
void add(ModMatrixState& m, ModRoute r) { VERIFY(modAdd(m, r).ok); }

// Le témoin reste sur ON. Bloquer uniquement la réémission du Gate déjà
// présenté, puis retirer la note au moyen de l'événement MIDI ordinaire.
Event ordinaryRelease(Rig& r, int pitch) {
  VERIFY(r.bridge.emitted() == pitch && Access::held(r.e, pitch, true));
  r.bridge.silenceNotes();
  return Event::noteOff(0, pitch, Event::Origin::Tensor);
}

struct Step {
  double magnitude = -1;
  int at = -1;
};
struct Capture {
  std::array<std::vector<float>, 2> data;
  void keep(const Rig& r, int n) {
    data[0].insert(data[0].end(), r.l.begin(), r.l.begin() + n);
    data[1].insert(data[1].end(), r.r.begin(), r.r.begin() + n);
  }
  Step peak(int channel, int begin, int end) const {
    Step result;
    const auto& x = data[channel];
    VERIFY(begin > 0 && end <= int(x.size()));
    for (int n = begin; n < end; ++n) {
      const double delta = std::abs(double(x[n]) - double(x[n - 1]));
      if (delta > result.magnitude) result = {delta, n};
    }
    return result;
  }
  int first(int c, const Capture& other) const {
    VERIFY(data[c].size() == other.data[c].size());
    for (std::size_t n = 0; n < data[c].size(); ++n)
      if (std::memcmp(&data[c][n], &other.data[c][n], sizeof(float))) return static_cast<int>(n);
    return -1;
  }
};

// Oracle du banc, indépendant des compteurs et du calcul du moteur.
int duration(int hz) { return std::max(1, (5 * hz + 500) / 1000); }
double shape(int k, int length) {
  if (k <= 0) return 0.;
  if (k >= length) return 1.;
  const double u = double(k) / length;
  return u * u * u * (10. + u * (6. * u - 15.));
}
double gain(double db) { return std::pow(10., db / 20.); }

// Le banc emploie les quatre mêmes courbes que l'étude. Le témoin de retour
// maintient la note de clavier sur OFF. Aucun Gate TENSOR ne peut la remplacer.
TensorImage curves() {
  auto s = score();
  s.notes = false;
  for (auto& p : s.patterns) {
    for (int i = 0; i < 4; ++i) p.steps[i] = 0;
    for (auto& c : p.curves)
      for (int k = 1; k < 4; ++k) c.original[k] = c.original[0];
  }
  return s;
}

// À la descente, le contrôle net enlève physiquement la liaison en même
// temps que le Note Off. À la montée il l'ajoute sur un moteur déjà sur ON.
// Le quatrième moteur rend à 0 dB et sans MATRIX pour fournir le signal
// décimé brut. La scène est mono dupliquée, ce qui est contrôlé à chaque bloc.
bool transients() {
  fs::create_directories(evidence);
  std::ofstream summary(evidence / "transitoires.tsv");
  std::ofstream samples(evidence / "echantillons.tsv");
  VERIFY(summary && samples);
  summary << std::setprecision(17)
          << "sens\tcas\tHz\tfront\tlatence\tcanal\tN\tmax_5ms\tn_5ms\tmax_net\tn_net\tmax_normal\tn_normal\t"
             "rapport\tmax_etendu_5ms\tn_etendu_5ms\tmax_etendu_normal\tmax_apres_front\tn_apres_front\t"
             "delta_front_5ms\tdelta_front_normal\tpremier_ecart_oracle\tpremier_ecart_pre_DC_apres_N\t"
             "premier_ecart_net\tpremier_ecart_normal\texces\tconforme\n";
  samples << std::setprecision(9)
          << "sens\tcas\tHz\techantillon\t5ms_G\t5ms_D\tnet_G\tnet_D\tnormal_G\tnormal_D\toracle_G\toracle_D\n";
  constexpr int front = 1024, frames = 14336;
  bool passed = true;
  int comparisons = 0, louder = 0, notes = 0;
  int valid[2]{}, negative[2]{};
  double worst = 0;
  for (bool rise : {false, true}) for (int hz : {48000, 44100}) {
    const std::string action = rise ? "retour" : "coupure";
    const int length = duration(hz);
    for (int route = rise ? 0 : -1; route < 8; ++route) {
      const bool via = route >= 4;
      const std::string name = route < 0 ? "note" : std::string(via ? "Via-" : "Source-") + char('A' + route % 4);
      context = action + " " + name + " " + std::to_string(hz);
      ModMatrixState matrix;
      if (route >= 0) {
        const auto src = lane(route % 4);
        auto r = link(via ? Source::Expression : src, Id::OutGain, -0.125f, ModRate::Control);
        if (via) r.via = src;
        add(matrix, r);
      }
      std::array<Rig, 4> paths;
      auto& product = paths[0];
      auto& sharp = paths[1];
      auto& normal = paths[2];
      auto& raw = paths[3];
      Capture takes[4];  // produit, coupure nette, témoin ordinaire, oracle
      for (Rig& a : paths) {
        a.p[Id::WtLevel] = 0;
        a.p[Id::Op1Level] = 0.5f;
        if (&a == &raw) a.p[Id::OutGain] = 0;
        a.enabled(!rise || &a == &sharp);
        const bool bare = &a == &raw || (rise && &a == &sharp);
        a.prepare(rise ? curves() : score(), bare ? ModMatrixState{} : matrix, hz);
        if (rise) a.clock.rolling = false;
        VERIFY(!a.p.flag(Id::OutLimiter));
      }
      const int latency = product.e.setup().latencySamples;
      for (const auto& a : paths) VERIFY(a.e.setup().latencySamples == latency);
      const double base = product.p[Id::OutGain];
      double frozen = 0;
      // Décision du 16 décembre 2026 à 15 h 01. Seule la garde historique
      // de source/dsp/Envelope.h:119 (verrou c76bf80) utilise la fusion
      // native prouvée sur le Mac. Le fondu reste calculé sans contraction.
      const double r = std::exp(-2.0 * 3.14159265358979323846 * 5.0 / hz);
      double x1 = 0., y1 = 0.;
      int badTap = -1;
      for (int n = 0; n < frames; n += lot) {
        if (n == front) {
          frozen = product.e.testEffective(Id::OutGain) - base;
          VERIFY(rise || route < 0 ? frozen == 0 : frozen < 0);
          product.enabled(rise);
          if (route >= 0) sharp.publish(rise ? matrix : ModMatrixState{});
        }
        double tap[4][lot]{};
        for (int k = 0; k < 4; ++k) {
          Rig& a = paths[k];
          Event msg = Event::noteOn(0, 60, 100);
          int events = int(rise && n == 0);
          if (n == front) {
            if (rise) a.clock.rolling = true;
            else if (k != 0) {
              msg = ordinaryRelease(a, 60);
              events = 1;
            }
          }
          if (!rise && n == 2048) a.clock.rolling = false;
          if (rise && n == 8448) {
            msg = Event::noteOff(0, 60);
            events = 1;
          }
          a.play(lot, &msg, events, true, tap[k]);
          VERIFY(!std::memcmp(a.l.data(), a.r.data(), lot * sizeof(float)));
          if (k != 3) takes[k].keep(a, lot);
          if (!rise && n < front) VERIFY(a.bridge.emitted() == 60 && Access::gate(a.e));
          if (!rise && n >= front) VERIFY(!Access::gate(a.e) && Access::size(a.e) == 0);
          if (!rise && n == front) VERIFY(a.e.testEnvStage(0) == Envelope::Stage::Release);
          if (!rise && n == front + 9 * lot) VERIFY(a.e.testEnvStage(0) == Envelope::Stage::Idle);
          if (rise && n < 8448) VERIFY(a.e.testCurrentNote() == 60 && Access::held(a.e, 60, false));
          if (k) sameVoice(product, a);
        }
        if (n < front) VERIFY(sameSamples(product, sharp, lot) && sameSamples(product, normal, lot));
        if (n == front) {
          if (rise) VERIFY(sharp.e.testEffective(Id::OutGain) < base && product.e.testSource(lane(route % 4)) > 0);
          else product.silentTensor();
        }
        // La liaison native OutGain est évaluée en fin de segment, même
        // au retour. Seul le poids de sa contribution varie au débit hôte.
        const double current = sharp.e.testEffective(Id::OutGain) - base;
        for (int j = 0; j < lot; ++j) {
          const int time = n + j, k = time - front;
          const double s = shape(k, length);
          const double db = k < 0 ? current : rise ? current * s : frozen * (1. - s);
          const double expected = tap[3][j] * (gain(base) * gain(db));
          const double y = std::fma(r, y1, expected - x1);
          x1 = expected;
          y1 = y;
          const float sample = static_cast<float>(y);
          for (auto& side : takes[3].data) side.push_back(sample);
          if (k >= length && badTap < 0 && std::memcmp(&tap[0][j], &tap[1][j], sizeof(double))) badTap = time;
        }
      }
      for (auto& a : paths) {
        const auto cc = a.e.testCounters();
        VERIFY(!cc.clamp && !cc.elp && !cc.limiter && a.e.testEnvStage(0) == Envelope::Stage::Idle);
      }
      const int end = front + (12 * hz + 999) / 1000 + lot + latency + 1;
      for (int n = front - lot; n < frames; ++n) {
        samples << action << '\t' << name << '\t' << hz << '\t' << n;
        for (const auto& take : takes) samples << '\t' << take.data[0][n] << '\t' << take.data[1][n];
        samples << '\n';
      }
      for (int c = 0; c < 2; ++c) {
        const auto a = takes[0].peak(c, front - lot + 1, front + lot);
        const auto b = takes[1].peak(c, front - lot + 1, front + lot);
        const auto ref = takes[2].peak(c, front - lot + 1, front + lot);
        const auto extended = takes[0].peak(c, front - lot + 1, end);
        const auto ordinary = takes[2].peak(c, front - lot + 1, end);
        const auto post = takes[0].peak(c, front, end);
        VERIFY(a.magnitude > 0 && b.magnitude > 0 && ref.magnitude > 0);
        const auto jump = [c](const Capture& t) { return std::abs(double(t.data[c][front]) - t.data[c][front - 1]); };
        const int net = takes[0].first(c, takes[1]), normalDiff = takes[0].first(c, takes[2]);
        const int mismatch = takes[0].first(c, takes[3]);
        const bool excess = a.magnitude > ref.magnitude || extended.magnitude > ordinary.magnitude;
        const bool witness = route < 0 ? net == -1 && normalDiff == -1 :
            net == front && normalDiff >= front && b.magnitude > ref.magnitude && b.at == front;
        const bool ok = !excess && witness && mismatch < 0 && badTap < 0;
        passed &= ok;
        louder += int(excess);
        ++comparisons;
        if (route < 0) notes += int(ok);
        else {
          valid[int(rise)] += int(ok);
          negative[int(rise)] += int(b.magnitude > ref.magnitude);
          worst = std::max(worst, a.magnitude / ref.magnitude);
        }
        summary << action << '\t' << name << '\t' << hz << '\t' << front << '\t' << latency << '\t' << "GD"[c] << '\t'
                << length << '\t' << a.magnitude << '\t' << a.at << '\t' << b.magnitude << '\t' << b.at << '\t'
                << ref.magnitude << '\t' << ref.at << '\t' << a.magnitude / ref.magnitude << '\t'
                << extended.magnitude << '\t' << extended.at << '\t' << ordinary.magnitude << '\t'
                << post.magnitude << '\t' << post.at << '\t' << jump(takes[0]) << '\t' << jump(takes[2]) << '\t'
                << mismatch << '\t' << badTap << '\t' << net << '\t' << normalDiff << '\t' << excess << '\t' << ok << '\n';
        if (!ok) std::printf("  %s %c : 5ms %.17g @%d, net %.17g @%d, témoin %.17g @%d, excès %d, oracle %d, tap %d\n",
                             context.c_str(), "GD"[c], a.magnitude, a.at, b.magnitude, b.at, ref.magnitude, ref.at,
                             int(excess), mismatch, badTap);
      }
      summary.flush();
      samples.flush();
      VERIFY(summary && samples);
    }
  }
  summary.close();
  samples.close();
  VERIFY(summary && samples && comparisons == 68);
  std::printf("  5 ms : coupure %d/32, retour %d/32, rapport max %.17g, note seule %d/4, "
              "%d excès, contre-épreuves nettes %d/32 + %d/32, echantillons.tsv et transitoires.tsv\n",
              valid[0], valid[1], worst, notes, louder, negative[0], negative[1]);
  return passed;
}

void notePositions() {
  Rig played, normal;
  for (int position = 0; position < lot; ++position) {
    // Une coupure seule, une sur l'autre note de la phrase liée, un Drone
    // avant et après la fin du Gate, un arrêt hôte et les trois priorités.
    for (int kind = 0; kind < 5 + 3 * 2 * 3; ++kind) {
      const bool key = kind >= 5;
      const int which = kind - 5;
      const int priority = key ? which / 6 : 0;
      const bool tie = kind == 1 || (key && position % 2);
      const int pitch = tie ? 64 : 60;
      const int keyboard = key && (which / 3) % 2 ? (position % 4 < 2 ? 48 : 72) : pitch;
      const int when = key ? which % 3 - 1 : 0;
      const bool drone = kind == 2 || kind == 3;
      const bool released = kind == 3;
      const int front = (tie ? 2048 : 0) + 512 + position;
      context = "voix position=" + std::to_string(position) + " cas=" + std::to_string(kind);
      auto image = score(0, tie);
      if (released) image.patterns[0].articulation[0].lengthPercent = 1;
      const Event before[]{Event::noteOn(front - 50, keyboard, 91),
                           Event::controller(front - 32, 64, 127), Event::noteOff(front - 12, keyboard)};
      for (Rig* rig : {&played, &normal}) {
        rig->p = params();
        rig->p[Id::VoiceMode] = float((position / 2) % 2);
        rig->p[Id::VoicePriority] = float(priority);
        rig->prepare(image);
        rig->e.setDrone(drone);
        rig->play(front, before, key && when < 0 ? 3 : 0);
        VERIFY(Access::gate(rig->e));
        VERIFY(rig->bridge.remaining() == (lot - position) % lot);
        VERIFY(rig->bridge.emitted() == (released ? -1 : pitch));
        if (tie) VERIFY(!Access::held(rig->e, 60, true));
        if (kind == 4) rig->clock.rolling = false;
      }
      VERIFY(sameSamples(played, normal, front));
      sameVoice(played, normal);
      if (drone) normal.e.setDrone(false); // témoin : autoriser le relâchement ordinaire
      Event events[2];
      int count = 0;
      if (!released) events[count++] = ordinaryRelease(normal, pitch);
      if (key && when == 0) events[count++] = Event::noteOn(0, keyboard, 91);
      played.enabled(false);
      played.play(1, events + int(!released), count - int(!released));
      normal.play(1, events, count);
      played.silentTensor();
      sameVoice(played, normal);
      VERIFY(sameSamples(played, normal, 1));
      VERIFY(Access::gate(played.e) == (key && when <= 0));
      VERIFY(played.e.telemetry().drone.load() == drone);
      const auto after = Event::noteOn(0, keyboard, 91);
      for (Rig* rig : {&played, &normal}) rig->play(17, &after, key && when > 0 ? 1 : 0);
      VERIFY(sameSamples(played, normal, 17));
      sameVoice(played, normal);
      if (key) {
        VERIFY(Access::held(played.e, keyboard, false) && played.e.testCurrentNote() == keyboard);
        VERIFY(Access::size(played.e) == 1 && Access::velocity(played.e) == 91);
        const Event up = when < 0 ? Event::controller(0, 64, 0) : Event::noteOff(0, keyboard);
        for (Rig* rig : {&played, &normal}) rig->play(1, &up, 1);
        VERIFY(sameSamples(played, normal, 1));
      }
      VERIFY(!Access::gate(played.e) && Access::size(played.e) == 0);
      played.play(512);
      normal.play(512);
      sameVoice(played, normal);
      VERIFY(sameSamples(played, normal, 512));
      VERIFY(played.e.testEnvStage(0) == Envelope::Stage::Idle);
    }
  }
  // Drone clavier seul après extinction du Gate physique. TENSOR est ON
  // mais le motif est vide. Sa coupure n'autorise pas de couper le clavier.
  played.p = params();
  played.prepare(TensorImage{});
  played.e.setDrone(true);
  const Event keys[]{Event::noteOn(0, 71, 84), Event::noteOff(125, 71)};
  played.play(256, keys, 2);
  VERIFY(Access::gate(played.e) && !Access::size(played.e));
  played.enabled(false);
  played.play(64);
  VERIFY(played.e.testCurrentNote() == 71 && Access::velocity(played.e) == 84);
  played.e.setDrone(false);
  played.play(1);
  VERIFY(!Access::gate(played.e));
  std::printf("  Voix : 64 positions x 23 cas, Drone clavier et reprise ordinaire\n");
}

bool notes() {
  const bool clean = transients();
  notePositions();
  return clean;
}

// Construire le graphe témoin par suppression des lignes dans le document,
// sans interroger le classement des voies du compilateur testé.
ModMatrixState withoutTensor(ModMatrixState source) {
  const auto omit = [](const ModRoute& r) {
    return r.source >= Source::TensorA || r.via >= Source::TensorA;
  };
  auto& v = source.routes;
  v.erase(std::remove_if(v.begin(), v.end(), omit), v.end());
  return source;
}

void checkCompilation(const ModMatrixState& m) {
  const auto before = m;
  const auto expected = withoutTensor(m);
  const auto statuses = modRouteStatus(expected);
  const auto full = compileModMatrix(m);
  const auto physical = compileModMatrix(expected);
  const auto& off = full->off;
  VERIFY(before == m && !off.usesTensor);
  VERIFY(off.numRoutes == physical->numRoutes && off.numDests == physical->numDests &&
         off.numMacroRoutes == physical->numMacroRoutes && off.numMacroDests == physical->numMacroDests);
  for (std::size_t k = 0; k < statuses.size(); ++k)
    VERIFY(off.status[k] == static_cast<std::uint8_t>(statuses[k]));
  for (int i = 0; i < off.numRoutes; ++i) {
    const auto& r = off.routes[i];
    const auto& other = physical->routes[i];
    VERIFY(r.id == other.id && r.src == other.src && r.via == other.via && r.tensorSource < 0 && r.tensorVia < 0);
    VERIFY(r.destSlot == other.destSlot && off.dests[r.destSlot] == other.dest && r.audio == other.audio);
  }
}

void laneCases() {
  Rig a, reference;
  int cases = 0;
  for (int i = 0; i < 4; ++i)
    for (bool bi : {false, true})
      for (int role : {0, 1, 2})
        for (float amount : {0.f, 0.25f, 1.f})
          for (bool muted : {false, true})
            for (auto mode : {ModRate::Control, ModRate::Audio})
              for (bool smooth : {false, true}) {
                context = "liaison " + std::to_string(++cases);
                auto r = link(role == 1 ? Source::Expression : lane(i), Id::WtX, 0.25f, mode);
                r.via = role == 0 ? Source::Expression : lane(i);
                r.viaAmount = amount;
                r.invert = true;
                r.polarity = ModPolarity::Free;
                r.offset = 0.25f;
                r.curve = ModCurve::Custom;
                r.py = {0.25f, 0.75f};
                r.smoothMs = smooth ? 5.f : 0.f;
                ModMatrixState m;
                add(m, r);
                checkCompilation(m);
                a.p = params();
                a.p[param(Id::TensorCurveAPolarity, i * 6)] = float(bi);
                a.p[param(Id::TensorCurveAOutput, i)] = float(!muted);
                a.prepare(score(), m);
                a.play(383);
                VERIFY(a.bridge.mask() == (bi ? 1u << i : 0u));
                VERIFY((a.e.testSource(lane(i)) == 0) == muted);
                const bool nullVia = role != 0 && muted && !bi && amount == 1;
                VERIFY((a.e.testEffective(Id::WtX) == a.p[Id::WtX]) == nullVia);
                const auto id = m.routes.front().id;
                const double frozen = a.e.testEffective(Id::WtX);
                VERIFY(a.p[Id::WtX] == 0.f && a.e.testTensorContribution(id) == frozen);
                a.enabled(false);
                // Les sources et le masque disparaissent immédiatement.
                // La dernière contribution de la ligne, après le lissage,
                // décroît pendant N intervalles, même si les deux champs
                // de la ligne citent la même piste.
                for (int k = 0; k <= duration(rate); ++k) {
                  a.play(1);
                  if (k == 0 || k == duration(rate)) a.silentTensor();
                  const double expected = frozen * (1. - shape(k, duration(rate)));
                  const auto contribution = a.e.testTensorContribution(id);
                  VERIFY(contribution == expected && a.e.testEffective(Id::WtX) == expected);
                  VERIFY(!a.e.telemetry().modulated[idx(Id::WtX)].load());
                  if (k == duration(rate)) VERIFY(contribution == 0 && !std::signbit(contribution));
                }
                a.play(127);
                VERIFY(a.e.testEffective(Id::WtX) == a.p[Id::WtX]);
                // Retour à mi-pas. Le Stop natif retient les sorties, le pont
                // doit attendre la prochaine visite avant de les réexposer.
                a.enabled(true);
                const auto event = a.bridge.sequencer().curveObservation(i).event;
                a.play(1);
                VERIFY(a.bridge.sequencer().curveObservation(i).event == event);
                VERIFY(a.e.testSource(lane(i)) == 0);
                VERIFY(a.e.telemetry().modulated[idx(Id::WtX)].load());
                const auto initial = a.e.testTensorContribution(id);
                VERIFY(initial == 0 && !std::signbit(initial));
                a.play(1760);
                VERIFY(a.bridge.sequencer().curveObservation(i).event > event);
                VERIFY((a.e.testSource(lane(i)) == 0) == muted);
                VERIFY((a.e.testEffective(Id::WtX) == a.p[Id::WtX]) == nullVia);

                // Retour avec une vraie visite dès l'échantillon 0. Le moteur
                // ON indépendant reçoit la liaison par une publication ordinaire
                // au même moment. La cible complète change à chaque échantillon
                // en mode contrôle et/ou avec le lissage propre de la ligne.
                reference.p = a.p;
                a.enabled(false);
                a.prepare(curves(), m);
                reference.prepare(curves());
                for (auto* engine : {&a, &reference}) {
                  engine->clock.rolling = false;
                  engine->play(17);
                  engine->clock.rolling = true;
                }
                a.enabled(true);
                reference.publish(m);
                for (int k = 0; k <= duration(rate); ++k) {
                  a.play(1);
                  reference.play(1);
                  VERIFY(a.e.testSource(lane(i)) == reference.e.testSource(lane(i)));
                  const double target = reference.e.testEffective(Id::WtX);
                  const double expected = target * shape(k, duration(rate));
                  const double contribution = a.e.testTensorContribution(id);
                  VERIFY(contribution == expected && a.e.testEffective(Id::WtX) == expected);
                  if (!k) VERIFY(contribution == 0 && !std::signbit(contribution));
                }
                VERIFY((a.e.testEffective(Id::WtX) == 0.) == nullVia);
              }
  VERIFY(cases == 576);
  std::printf("  MATRIX : %d cas A-D, UNI/BI, Source/Via/double, 0/25/100 %%, interrupteur, débit et lissage\n", cases);
}

void macroCases() {
  ModMatrixState m;
  auto first = link(Source::TensorA, Id::Macro1, 0.5f);
  add(m, first);
  add(m, link(Source::Macro1, Id::Macro2, 0.5f));
  auto dependent = link(Source::Expression, Id::WtY, 0.5f);
  dependent.via = Source::Macro2;
  dependent.smoothMs = 12.f;
  add(m, dependent);
  const auto direct = link(Source::Expression, Id::WtY, 0.125f);
  add(m, direct);
  auto survivor = link(Source::Lfo1, Id::WtX, 0.25f, ModRate::Control);
  survivor.smoothMs = 20;
  add(m, survivor);
  checkCompilation(m);
  Rig a, control;
  a.prepare(score(), m);
  control.prepare(score(), withoutTensor(m));
  // Répliquer dans le banc le retard d'un échantillon de macro à
  // macro et les 12 ms du lissage de la liaison dosée par Macro2.
  // La Macro1 est la seule destination directe de TENSOR.
  const double coef = 1. - std::exp(-1000. / (12. * rate));
  double previous = 0., smoothed = 0.;
  const auto chain = [&](double one) {
    const double two = 0.5 * float(previous);
    smoothed += coef * (0.5 * two - smoothed);
    VERIFY(a.e.testTensorContribution(m.routes.front().id) == one);
    VERIFY(a.e.testEffective(Id::Macro1) == one && a.e.testEffective(Id::Macro2) == two);
    VERIFY(a.e.testEffective(Id::WtY) == smoothed + 0.125);
    VERIFY(a.e.testEffective(Id::WtX) == control.e.testEffective(Id::WtX));
    previous = one;
  };
  for (int k = 0; k < 511; ++k) {
    for (auto* r : {&a, &control}) r->play(1);
    chain(0.5 * float(a.e.testSource(Source::TensorA)));
  }
  VERIFY(a.e.testEffective(Id::WtY) > control.e.testEffective(Id::WtY));
  VERIFY(a.e.testEffective(Id::Macro2) > 0 && a.e.testEffective(Id::WtX) != 0);
  const double initial = previous;
  a.enabled(false);
  for (int k = 0; k < duration(rate); ++k) {
    for (auto* r : {&a, &control}) r->play(1);
    chain(initial * (1. - shape(k, duration(rate))));
  }
  // Dès N, le graphe cible prend la relève avec son propre historique.
  for (int n : {1, 1, 17, 63, 512}) {
    for (auto* r : {&a, &control}) r->play(n);
    a.silentTensor();
    for (auto id : {Id::WtX, Id::WtY, Id::Macro1, Id::Macro2})
      VERIFY(a.e.testEffective(id) == control.e.testEffective(id));
    VERIFY(a.e.testEffective(Id::WtY) == 0.125);
  }
  // Les 16 premières voies ont rempli le budget. La 17e doit s'activer
  // immédiatement sur OFF, y compris lors d'une publication à chaud.
  m = {};
  add(m, link(Source::TensorD, Id::WtX, 0.5f));
  for (int k = 0; k < 15; ++k)
    add(m, link(Source::Expression, Id::WtX, float(k + 1) / 1024));
  add(m, link(Source::Expression, Id::WtY, 0.25f));
  VERIFY(modRouteStatus(m)[16] == ModInactive::AudioRateBudget);
  VERIFY(modRouteStatus(withoutTensor(m))[15] == ModInactive::Active);
  checkCompilation(m);
  a.publish(m);
  a.play(1);
  VERIFY(a.e.testEffective(Id::WtY) == 0.25 && a.e.testEffective(Id::WtX) == 120.0 / 1024);
  a.enabled(true);
  a.play(1);
  VERIFY(a.e.testEffective(Id::WtY) == 0);
  a.enabled(false);
  a.play(1);
  VERIFY(a.e.testEffective(Id::WtY) == 0.25);
  m.routes.back().depth = 0.375f;
  a.publish(m);
  a.play(1);
  VERIFY(a.e.testEffective(Id::WtY) == 0.375);
  a.silentTensor();
}


// Deux liaisons identifiées qui ont la même destination. La première
// agit directement, la seconde en Via à 0 %. Leur somme doit décroître
// à tous les décalages et l'effacement manuel reste instantané.
void contributions() {
  ModMatrixState m;
  add(m, link(Source::TensorA, Id::WtX, 0.25f));
  auto via = link(Source::Expression, Id::WtX, 0.125f);
  via.via = Source::TensorB;
  via.viaAmount = 0;
  add(m, via);
  const auto a = m.routes[0].id, b = m.routes[1].id;
  auto removed = m;
  removed.routes.erase(removed.routes.begin());
  Rig r;
  for (int position = 0; position < lot; ++position) {
    context = "somme, décalage " + std::to_string(position);
    r.enabled(true);
    r.prepare(curves(), m);
    r.play(256 + position);
    VERIFY(r.bridge.remaining() == (lot - position) % lot);
    const double start = 0.25 * float(r.e.testSource(Source::TensorA));
    VERIFY(start > 0. && r.e.testEffective(Id::WtX) == start + 0.125);
    r.enabled(false);
    const bool edit = position % 2;
    for (int k = 0; k <= duration(rate); ++k) {
      if (edit && k == 80) r.publish(removed);
      r.play(1);
      const double weight = 1. - shape(k, duration(rate));
      const double x = edit && k >= 80 ? 0. : start * weight;
      const double y = 0.125 * weight;
      VERIFY(r.e.testTensorContribution(a) == x);
      VERIFY(r.e.testTensorContribution(b) == y);
      VERIFY(r.e.testEffective(Id::WtX) == x + y);
    }
    r.silentTensor();
  }
}

ModMatrixState constantVia() {
  ModMatrixState m;
  auto line = link(Source::Expression, Id::WtX, 0.25f);
  line.via = Source::TensorA;
  line.viaAmount = 0;
  add(m, line);
  return m;
}

// Un Via à 0 % a une cible analytique constante, même avant une nouvelle
// visite. Les retours au milieu d'un intervalle doivent partir de la valeur
// atteinte, sans s'accrocher à la position dans le bloc précédent.
void reversals() {
  const auto m = constantVia();
  const auto id = m.routes.front().id;
  Rig r;
  for (int hz : {44100, 48000, 88200, 96000}) {
    context = "inversions à " + std::to_string(hz) + " Hz";
    r.enabled(true);
    r.prepare(curves(), m, hz);
    r.play(19);
    const int K = r.e.setup().oversampling;
    const int N = duration(hz);
    VERIFY(r.e.testTensorContribution(id) == 0.25);
    double last = 0.25;
    for (int count : {17, 63, 1, N + 1, 65, N + 1, N + 1, N + 1}) {
      const bool rise = r.p[Id::TensorEnabled] == 0;
      r.enabled(rise);
      const double start = last;
      for (int i = 0; i < count; ++i) {
        if (i % 41 == 0) {
          r.play(0);
          VERIFY(r.e.testTensorContribution(id) == last);
        }
        r.play(1);
        // testTensorContribution lit le dernier échantillon moteur.
        const int k = (i + 1) * K - 1;
        const double s = shape(k, N * K);
        last = rise ? (k >= N * K ? 0.25 : start + (0.25 - start) * s) : start * (1. - s);
        VERIFY(r.e.testTensorContribution(id) == last);
        VERIFY(r.e.testEffective(Id::WtX) == last);
      }
    }
    // Une préparation complète n'hérite pas du dernier état ON.
    r.enabled(false);
    r.prepare(curves(), m, hz);
    r.play(1);
    VERIFY(r.e.testTensorContribution(id) == 0 && r.e.testEffective(Id::WtX) == 0.);
  }
}

// Vérifier une destination qui influence le son futur. Le témoin reçoit
// directement le coefficient de l'oracle dans une liaison unitaire. Il
// parcourt la même histoire sans changer d'état TENSOR. Le témoin net
// vérifie que la modulation change réellement le son dans chaque sens.
void timbre() {
  context = "Metal WT Y";
  const auto bank = FactoryBanks::get("factory:metal");
  VERIFY(bank && bank->ny() > 1);
  auto m = constantVia();
  m.routes.front().dest = Id::WtY;
  const auto id = m.routes.front().id;
  ModMatrixState unity;
  add(unity, link(Source::Expression, Id::WtY, 1.f));
  auto input = compileModMatrix(unity);
  VERIFY(input->numRoutes == 1 && input->off.numRoutes == 1);
  Rig product, witness, sharp;
  Capture first;
  constexpr int down = 1024, back = 2048, release = 3072, frames = 8192;
  for (int pass = 0; pass < 2; ++pass) {
    for (auto* a : {&product, &witness, &sharp}) {
      a->enabled(true);
      a->p[Id::Op1Level] = 0;
      a->e.setBankImmediate(bank);
      a->prepare(curves(), a == &product ? m : unity);
    }
    Capture stereo;
    bool different[2]{};
    for (int n = 0; n < frames; ++n) {
      const bool on = n < down || n >= back;
      const double weight = n < down ? 1. : n < back ? 1. - shape(n - down, duration(rate))
                                                        : shape(n - back, duration(rate));
      product.enabled(on);
      const auto msg = n == 0 ? Event::noteOn(0, 60, 100) : Event::noteOff(0, 60);
      for (auto* a : {&product, &witness, &sharp}) {
        if (a != &product) {
          input->routes[0].scale = input->off.routes[0].scale = 0.25 * (a == &sharp ? double(on) : weight);
          a->e.setModMatrixImmediate(*input);
        }
        a->play(1, &msg, n == 0 || n == release);
      }
      VERIFY(product.e.testTensorContribution(id) == 0.25 * weight);
      VERIFY(witness.e.testEffective(Id::WtY) == 0.25 * weight);
      VERIFY(product.e.testEffective(Id::WtY) == witness.e.testEffective(Id::WtY));
      VERIFY(sameSamples(product, witness, 1));
      if (n < down) VERIFY(sameSamples(product, sharp, 1));
      if (n >= down && n < release) different[n >= back] |= !sameSamples(product, sharp, 1);
      stereo.keep(product, 1);
    }
    VERIFY(different[0] && different[1] && product.e.testEnvStage(0) == Envelope::Stage::Idle);
    if (!pass) first = stereo;
    else VERIFY(stereo.first(0, first) < 0 && stereo.first(1, first) < 0);
  }
}

bool matrix() {
  laneCases();
  macroCases();
  contributions();
  reversals();
  timbre();
  return true;
}

// Horloge indépendante d'une liaison Expression vers WT X, Via A à 0 %.
// Le débit moteur vaut ici le débit hôte. Les blocs vides ne valident
// aucun front et la répétition ne remet pas le compteur à zéro.
struct LineFade {
  bool ready = false, active = false;
  int elapsed = 0;
  double current = 0., start = 0.;
  void check(const Rig& r, std::uint32_t id, int frames, bool on) {
    VERIFY(r.e.setup().oversampling == 1);
    if (frames > 0) {
      if (!ready) {
        ready = true;
        active = on;
        elapsed = duration(rate);
      } else if (active != on) {
        active = on;
        elapsed = 0;
        start = current;
      }
      elapsed += frames;
      if (elapsed > duration(rate)) current = active ? 0.25 : 0.;
      else {
        const double s = shape(elapsed - 1, duration(rate));
        current = active ? start + (0.25 - start) * s : start * (1. - s);
      }
    }
    VERIFY(r.e.testTensorContribution(id) == current);
    VERIFY(r.e.testEffective(Id::WtX) == current);
  }
};

// Le témoin T1 ne reçoit que la partition, les commandes et les dates calculées
// dans le scénario. La seconde passe observe chaque début de lot à l'échantillon.
struct Timeline {
  Rig live;
  tensor::Sequencer seq{rate};
  tensor::Output out{};
  tensor::Transport last{};
  int remaining = 0, hostOffset = 0, attacks = 0, releases = 0, prior = -1;
  Word batches = 0;
  bool active = false;
  std::array<Word, 4> frozen{};
  bool detailed;
  LineFade fade;
  std::uint32_t viaId = 0;

  explicit Timeline(bool split) : detailed(split) {
    auto image = score();
    std::copy(image.patterns.begin(), image.patterns.end(), seq.patterns);
    live.p[Id::TensorCurveAEnabled] = 1;
    live.p[Id::TensorCurveAProbability] = 100;
    live.p[Id::TensorCurveADeviation] = 65;
    const auto m = constantVia();
    viaId = m.routes.front().id;
    live.prepare(image, m);
  }
  void batch(int offset, bool run) {
    const auto settings = tensorSettings(live.p);
    last = live.clock.native(offset, settings.pattern);
    seq.setTiming(settings.timing);
    seq.setGeneration(settings.seed, settings.locked);
    seq.setPolicy(settings.policy);
    seq.setMutation(settings.mutation);
    for (int i = 0; i < 4; ++i) seq.setCurveGeneration(i, settings.curves[i]);
    out = seq.render(last, run, false);
    ++batches;
    remaining = lot;
  }

  void check() {
    const auto& b = live.bridge;
    const auto& actual = b.sequencer();
    VERIFY(b.batches() == batches && b.remaining() == remaining);
    VERIFY(sameDraws(seq.random(), actual.random()));
    for (int i = 0; i < 4; ++i) VERIFY(seq.curveObservation(i).event == actual.curveObservation(i).event);
    if (!active) {
      live.silentTensor();
      prior = -1;
      return;
    }
    const auto& h = b.transport();
    VERIFY(last.position == h.position && last.tempo == h.tempo && last.barStart == h.barStart);
    VERIFY(last.numerator == h.numerator && last.denominator == h.denominator);
    VERIFY(last.loopEnabled == h.loopEnabled && last.loopStart == h.loopStart && last.loopEnd == h.loopEnd);
    VERIFY(last.playing == h.playing && last.patternIndex == h.patternIndex);
    VERIFY(seq.playPattern == actual.playPattern && seq.step == actual.step);
    VERIFY(seq.stepFraction() == actual.stepFraction() && seq.running == actual.running);
    VERIFY(out.gate == b.output().gate && out.pitch == b.output().pitch);
    for (int i = 0; i < 4; ++i) {
      const auto cv = seq.curveObservation(i).event == frozen[i] ? 0.0 : out.curves[i];
      VERIFY(cv == b.output().curves[i]);
    }
    const int note = out.gate > 0 ? static_cast<int>(std::lround(127 * out.pitch)) : -1;
    VERIFY(b.emitted() == note && Access::gate(live.e) == (note >= 0));
    if (note >= 0) VERIFY(Access::note(live.e) == note && Access::held(live.e, note, true));
    if (note != prior) {
      if (prior >= 0) ++releases;
      if (note >= 0) ++attacks;
      prior = note;
    }
  }

  void block(int n, bool on, bool ppq, bool run = false, bool cut = false) {
    live.enabled(on);
    if (run) live.e.postTensorRun();
    if (n && !on && active) {
      auto stop = live.clock.native(0, live.p.choice(Id::TensorPattern));
      stop.playing = false;
      stop.requestStop = true;
      const auto before = seq.random();
      seq.render(stop, false, false);
      VERIFY(sameDraws(seq.random(), before));
      for (int i = 0; i < 4; ++i) frozen[i] = seq.curveObservation(i).event;
    }
    if (n && (!on || cut)) remaining = 0;
    if (n) active = on;
    do {
      const int count = detailed && on && n ? std::min(n, remaining ? remaining : 1) : n;
      context = "temps n=" + std::to_string(count) + " date=" + std::to_string(live.clock.sample) +
                " lot=" + std::to_string(batches) + " PPQ=" + std::to_string(ppq);
      for (int offset = 0; on && offset < count;) {
        if (!remaining) batch(offset, run);
        run = false;
        const int portion = std::min(remaining, count - offset);
        remaining -= portion;
        offset += portion;
      }
      live.e.setProjectParameters(live.p, live.e.tensorRevision());
      auto host = live.clock.host(ppq);
      host.samples += hostOffset;
      live.render(count, host);
      fade.check(live, viaId, count, on);
      check();
      n -= count;
    } while (n);
  }
};

bool timing() {
  for (bool split : {false, true}) {
    Timeline t(split);
    auto& c = t.live.clock;
    t.block(64, true, true);
    t.block(17, true, true, true);  // pause hôte, reliquat de 47
    VERIFY(!t.seq.running);
    t.block(0, false, true);
    t.block(17, false, true);
    t.live.p[Id::TensorPattern] = 7;
    // Changer le tempo sans réémettre le PPQ. Les dates physiques de l'hôte
    // restent continues, celles du témoin gardent exactement le même temps.
    t.hostOffset = -c.sample;
    c.beat *= 2;
    c.sample *= 2;
    constexpr int sizes[]{0, 1, 17, 63, 64, 65, 127, 512, 2049};
    for (int n : sizes) t.block(n, false, false);
    for (int n : sizes) t.block(n, true, false);
    VERIFY(t.seq.running && t.seq.playPattern == 7);
    t.block(1, false, false);
    c.rolling = false;
    t.block(127, false, false);
    t.block(65, true, false);
    VERIFY(!t.seq.running && !Access::gate(t.live.e));
    t.block(1, false, false);
    c.rolling = true;
    c.num = 7;
    c.den = 8;
    c.beat = 4096;
    c.left = c.bar();
    c.right = 2 * c.bar();
    c.sample = c.right - 91;
    t.hostOffset = 0;
    t.block(63, false, true);
    t.block(127, false, false);  // enroulement pendant OFF
    t.live.p[Id::TensorPattern] = 12;
    t.block(1, true, false);
    VERIFY(t.seq.playPattern == 12);
    t.block(127, true, true);
    t.block(512, false, true);
    c.sample = c.right - 200;   // saut sans PPQ
    t.block(65, false, false);
    for (int n : sizes) t.block(n, true, false);
    c.sample = c.left + 3;
    t.block(1, true, true, false, true);
    for (int k = 0; k < 8; ++k) t.block(2049, true, false);
    VERIFY(t.attacks >= 3 && t.releases >= 2);
  }
  return true;
}


void post(Rig& r, int command) {
  if (command == 0) r.e.postTensorRun();
  if (command == 1) r.e.postTensorReset();
  if (command == 2) r.e.postTensorResync(false);
  if (command == 3) r.e.postTensorResync(true);
}

void actions() {
  Rig live, direct;
  live.enabled(false);
  live.prepare(score());
  live.play(17);
  live.silentTensor();
  live.enabled(true);
  live.play(1);
  VERIFY(live.bridge.sequencer().running && live.bridge.emitted() == 60);

  for (int cmd = 0; cmd < 4; ++cmd) {
    for (bool rolling : {false, true}) {
      context = "action=" + std::to_string(cmd) + " transport=" + std::to_string(rolling);
      for (Rig* r : {&live, &direct}) {
        r->p = params();
        r->p[Id::TensorCurveAEnabled] = 1;
        r->p[Id::TensorCurveADeviation] = 80;
        r->p[Id::TensorCurveAProbability] = 100;
        r->prepare(score());
        r->clock.rolling = rolling;
        if (!rolling) r->e.postTensorRun();
        r->play(17);
        VERIFY(r->bridge.sequencer().running);
        if (r == &live && cmd != 1) post(*r, cmd); // reliquat d'un lot en cours
        r->play(1);
        r->enabled(false);
        if (r == &live && cmd == 1) post(*r, cmd); // RESET s'applique en tête de bloc
        r->play(1);
        r->silentTensor();
        if (r == &live) post(*r, cmd);
        r->play(127);
        r->silentTensor();
        r->enabled(true);
      }
      for (int n : {1, 63, 64, 2049}) {
        live.play(n);
        direct.play(n);
        const auto& seq = live.bridge.sequencer();
        VERIFY(seq.running == rolling && !seq.localRun && seq.resyncState == tensor::ResyncState::Idle);
        VERIFY(seq.step == direct.bridge.sequencer().step && sameSamples(live, direct, n));
        VERIFY(sameDraws(seq.random(), direct.bridge.sequencer().random()));
      }
      post(live, cmd);
      live.play(64);
      const auto& seq = live.bridge.sequencer();
      if (cmd == 0) VERIFY(seq.running == !rolling && seq.localRun == !rolling);
      if (cmd == 1) VERIFY(live.bridge.remaining() == 0 && seq.resyncState == tensor::ResyncState::Idle);
      if (cmd >= 2 && rolling) VERIFY(seq.resyncState == tensor::ResyncState::Pending);
    }
  }
  Rig unknown;
  unknown.enabled(false);
  unknown.prepare(score());
  for (bool on : {false, true, true}) {
    unknown.enabled(on);
    unknown.e.setProjectParameters(unknown.p, unknown.e.tensorRevision());
    unknown.render(127, TransportInfo{});
    VERIFY(!unknown.bridge.sequencer().running && !Access::gate(unknown.e));
  }
}

void safety() {
  context = "CC123 et CC120";
  Rig r;
  r.prepare(score());
  r.play(64);
  const auto release = Event::allNotesOff(0);
  VERIFY(r.bridge.emitted() == 60);
  const auto beforeRelease = Access::retriggers(r.e);
  r.play(1, &release, 1);
  VERIFY(!Access::gate(r.e) && r.bridge.emitted() == -1 && r.bridge.output().gate > 0);
  r.play(1024);
  VERIFY(!Access::gate(r.e) && r.e.autonomyAuthorized());
  r.play(1024);
  // Legacy, 95 % sur 32 lots : 31 lots hauts, un seul lot bas.
  // T1 refuse donc 64 à 2 048. La première attaque nette est 68 à 4 096.
  const auto& pitch = r.bridge.sequencer().pitchObservation();
  VERIFY(pitch.recorded == 64 && pitch.choice.reason == tensor::MutationReason::TemporalSuppression);
  VERIFY(r.bridge.emitted() == -1 && r.bridge.output().gate == 0 && !Access::gate(r.e));
  r.play(4096 - r.clock.sample);
  VERIFY(!Access::gate(r.e) && Access::retriggers(r.e) == beforeRelease);
  r.play(1);
  VERIFY(r.bridge.emitted() == 68 && Access::gate(r.e) && Access::held(r.e, 68, true) &&
         Access::retriggers(r.e) == beforeRelease + 1);
  r.play(64);
  VERIFY(r.bridge.emitted() == 68 && Access::gate(r.e));
  const auto panic = Event::allSoundOff(0);
  const auto panics = r.e.telemetry().panics.load();
  r.play(64, &panic, 1);
  VERIFY(r.e.telemetry().panics.load() == panics + 1 && Access::latched(r.e));
  VERIFY(!r.e.autonomyAuthorized() && !Access::gate(r.e) && !Access::size(r.e));
  r.enabled(false);
  r.play(127);
  r.silentTensor();
  r.enabled(true);
  r.play(64);
  VERIFY(!r.e.autonomyAuthorized() && !r.bridge.sequencer().running);
  r.e.setAutonomyAuthorized(true);
  r.play(1);
  VERIFY(r.e.autonomyAuthorized() && r.bridge.sequencer().running);
  context = "suspension et qualité";
  r.e.setAutonomyAuthorized(false);
  r.play(64);
  const auto before = r.bridge.batches();
  for (bool on : {true, false, true, false}) {
    r.enabled(on);
    VERIFY(r.e.prepare(rate, 256, on ? Quality::High : Quality::Normal, true));
    r.play(127);
    VERIFY(!r.e.autonomyAuthorized() && r.bridge.batches() == before && !Access::gate(r.e));
    TensorFrame frame{};
    VERIFY(r.e.telemetry().tensor.read(frame) && !frame.valid);
  }
  r.e.setAutonomyAuthorized(true);
  r.play(64);
  VERIFY(r.e.autonomyAuthorized());
  r.silentTensor();
  r.enabled(true);
  r.play(17);
  VERIFY(r.bridge.sequencer().running && r.bridge.remaining() == 47);
  VERIFY(r.e.prepare(rate, 256, Quality::High, true));
  r.play(1);
  VERIFY(r.bridge.remaining() == 46 && r.bridge.sequencer().running);
}

struct Trace {
  tensor::Output out;
  tensor::RandomDomains draws;
  Word batches;
  int remaining, pattern, step, emitted;
  explicit Trace(const TensorBridge& b)
      : out(b.output()), draws(b.sequencer().random()), batches(b.batches()), remaining(b.remaining()),
        pattern(b.sequencer().playPattern), step(b.sequencer().step), emitted(b.emitted()) {}
  bool operator==(const Trace& x) const {
    for (int i = 0; i < 4; ++i) if (x.out.curves[i] != out.curves[i]) return false;
    return out.gate == x.out.gate && out.pitch == x.out.pitch && sameDraws(draws, x.draws) &&
           batches == x.batches && remaining == x.remaining && pattern == x.pattern &&
           step == x.step && emitted == x.emitted;
  }
};

void exports(bool directOn) {
  context = directOn ? "export vers ON" : "export vers OFF";
  Rig exportable, direct;
  for (Rig* r : {&exportable, &direct}) {
    r->p[Id::TensorCurveAEnabled] = 1;
    r->p[Id::TensorCurveADeviation] = 80;
    r->p[Id::TensorCurveAProbability] = 100;
    r->prepare(score());
    r->play(17);
  }
  std::vector<Trace> first;
  bool heard = false;
  for (int pass = 0; pass < 2; ++pass) {
    const auto saved = exportable.clock;
    TensorFrame f{};
    VERIFY(exportable.e.telemetry().tensor.read(f));
    exportable.clock = {};
    exportable.clock.offline = true;
    exportable.enabled(true);
    int n = 0;
    for (int k = 0; k < 384; ++k) {
      if (k == 84 || k == 185) {
        exportable.enabled(false);
        exportable.play(127);
        exportable.silentTensor();
        exportable.enabled(true);
      }
      exportable.play(64);
      const Trace frame(exportable.bridge);
      VERIFY(frame.batches == Word(++n));
      heard |= frame.out.gate > 0;
      if (!pass) first.push_back(frame);
      else VERIFY(first[k] == frame);
      TensorFrame live{};
      VERIFY(exportable.e.telemetry().tensor.read(live));
      VERIFY(live.valid == f.valid && live.epoch == f.epoch && live.batch == f.batch &&
             live.play == f.play && live.step == f.step && live.gate == f.gate);
    }
    if (directOn) {
      exportable.enabled(false);
      exportable.play(17);
      exportable.silentTensor();
    }
    exportable.clock = saved;
    exportable.enabled(directOn);
    direct.enabled(directOn);
    for (int count : {1, 46, 1, 2049, 512}) {
      exportable.play(count);
      direct.play(count);
      VERIFY(Trace(exportable.bridge) == Trace(direct.bridge));
      VERIFY(Access::size(exportable.e) == Access::size(direct.e));
      VERIFY(Access::gate(exportable.e) == Access::gate(direct.e));
      if (Access::gate(direct.e)) {
        VERIFY(Access::note(exportable.e) == Access::note(direct.e));
        VERIFY(Access::velocity(exportable.e) == Access::velocity(direct.e));
      }
      if (!directOn) exportable.silentTensor();
    }
  }
  VERIFY(first.size() == 384 && first.back().batches == 384 && heard);
}


// Deux exports à mi-fondu du direct. Le premier bloc de chaque export
// doit déjà être au niveau demandé. Le retour reprend l'échantillon du
// direct laissé en attente, en descente puis en montée.
void contextFades() {
  context = "compteurs direct et export";
  const auto m = constantVia();
  const auto id = m.routes.front().id;
  Rig r;
  r.prepare(curves(), m);
  const auto step = [&](LineFade& fade, bool on, int n) {
    r.enabled(on);
    r.play(n);
    fade.check(r, id, n, on);
  };
  LineFade direct;
  step(direct, true, 64);
  for (bool on : {false, true}) {
    step(direct, on, 17);
    const auto saved = r.clock;
    r.clock = {};
    r.clock.offline = true;
    LineFade render;
    step(render, !on, 64);
    step(render, on, 63);
    step(render, !on, 127);
    r.clock = saved;
    for (int n : {1, 17, 64, 127, 14, 1, 512}) step(direct, on, n);
  }
}

// Trois empreintes indépendantes de la révision, dans les paramètres, dans
// l'image du projet et dans la mémoire demandée au séquenceur.
void stamp(ParamValues& p, int high, int low) {
  p[Id::TensorMasterSeedHi] = float(high);
  p[Id::TensorMasterSeedLo] = float(low);
  p[Id::TensorPattern] = float(low % 16);
}
bool coherent(const TensorBridge& b, int n) {
  const auto& seq = b.sequencer();
  return b.generation() == Word(2 * n) && seq.random().seed() == 65537u * n && seq.requested() == n % 16 &&
         seq.patterns[0].curves[0].original[0] == 44000 + (2 * n) % 100;
}
void commitImage(Engine& e, int n, bool restore) {
  auto image = std::make_unique<TensorImage>(score(2 * n));
  if (restore) image->project = n;
  e.finishTensorUpdate(std::move(image));
}

// Appels au produit, à l'exclusion des synchronisations du pilote d'essai.
void callback(Rig& r, Word revision, const TransportInfo& t, int count,
              const Event* event = nullptr) noexcept SBD_NONBLOCKING {
  r.e.setProjectParameters(r.p, revision);
  r.e.setTransport(t);
  r.e.process(r.l.data(), r.r.data(), count, event, event ? 1 : 0);
}
void counted(Rig& r, Word revision, int count, const Event* event = nullptr) {
  const auto t = r.clock.host();
  tk::countingAllocations().store(true);
  callback(r, revision, t, count, event);
  tk::countingAllocations().store(false);
  r.clock.sample = r.clock.at(count);
}

bool consistent(const Rig& r, int n) {
  if (n % 2) return r.bridge.sequencer().running && coherent(r.bridge, n);
  return !r.bridge.sequencer().running && r.bridge.output().gate == 0 &&
         r.bridge.emitted() == -1 && !Access::gate(r.e);
}

void restorations() {
  context = "restaurations";
  Rig r;
  r.prepare(score());
  auto& e = r.e;
  e.beginTensorUpdate();
  commitImage(e, 1, true);
  stamp(r.p, 1, 1);
  counted(r, 2, lot);
  VERIFY(consistent(r, 1));
  e.beginTensorUpdate();
  stamp(r.p, 1, 2);
  r.enabled(false);
  counted(r, 2, lot);
  VERIFY(consistent(r, 1));
  stamp(r.p, 2, 1);
  counted(r, 3, lot);
  VERIFY(consistent(r, 1));
  commitImage(e, 2, true);
  counted(r, 3, lot);
  VERIFY(consistent(r, 1));
  stamp(r.p, 2, 2);
  counted(r, 4, lot);
  VERIFY(consistent(r, 2));
  std::atomic<int> start{2}, done{2}, high{2}, low{2};
  bool valid = true;
  std::thread producer([&] {
    for (int n = 3; n <= 130; ++n) {
      while (start.load() < n) std::this_thread::yield();
      e.beginTensorUpdate();
      high.store(n);
      low.store(n);
      commitImage(e, n, true);
      e.collectTensorGarbage();
      done.store(n);
    }
  });
  for (int n = 3; n <= 130; ++n) {
    start.store(n);
    const auto revision = e.tensorRevision();
    stamp(r.p, high.load(), low.load());
    r.enabled((low.load() % 2) != 0);
    counted(r, revision, lot);
    valid &= consistent(r, n - 1) || consistent(r, n);
    while (done.load() != n) std::this_thread::yield();
    stamp(r.p, n, n);
    r.enabled((n % 2) != 0);
    counted(r, e.tensorRevision(), lot);
    valid &= consistent(r, n);
  }
  producer.join();
  VERIFY(valid && e.tensorRevision() == 260);
}

bool run() {
  actions();
  safety();
  exports(false);
  exports(true);
  contextFades();
  restorations();
  return true;
}

void gainRealtime(bool offline) {
  context = offline ? "RT gain export" : "RT gain direct";
  Rig r;
  auto m = constantVia();
  auto& route = m.routes.front();
  route.dest = Id::OutGain;
  route.rate = ModRate::Control;
  route.depth = -0.125f;
  r.prepare(curves(), m);
  r.clock.offline = offline;
  const auto key = Event::noteOn(0, 60, 100);
  counted(r, r.e.tensorRevision(), 512, &key);
  const auto frozen = r.e.testTensorContribution(route.id);
  VERIFY(frozen < 0);
  bool heard = false;
  for (bool on : {false, true}) {
    r.enabled(on);
    int position = 0;
    for (int n : {1, 17, 64, 127, 512, 2049}) {
      counted(r, r.e.tensorRevision(), n);
      position += n;
      if (!on) VERIFY(r.e.testTensorContribution(route.id) == frozen * (1. - shape(position - 1, duration(rate))));
      if (on && position > duration(rate)) VERIFY(r.e.testTensorContribution(route.id) == frozen);
      for (int j = 0; j < n; ++j) {
        VERIFY(std::isfinite(r.l[j]) && std::isfinite(r.r[j]));
        heard |= r.l[j] != 0 && r.r[j] != 0;
      }
    }
  }
  VERIFY(heard && tk::allocationCount().load() == 0);
}

void stress(bool offline) {
  context = offline ? "RT export" : "RT direct";
  Rig r;
  auto& e = r.e;
  ModMatrixState full;
  for (int i = 0; i < kMaxModRoutes; ++i) {
    auto route = link(i % 3 ? lane(i % 4) : Source::Expression, Id::WtX, float(i + 1) / 8192,
                      i < kMaxAudioRateRoutes ? ModRate::Audio : ModRate::Control);
    if (i % 3 == 2) route.via = lane((i + 1) % 4);
    add(full, route);
  }
  VERIFY(compileModMatrix(full)->numRoutes == kMaxModRoutes);
  r.prepare(score(), full);
  r.clock.offline = offline;
  e.collectTensorGarbage();
  e.modExchange().collectGarbage();
  // Empiler sans collecter, jusqu'au refus de retraite. La paire suivante
  // reste en attente. L'audio continue avec la révision précédente entière.
  for (int n = 1; n <= 65; ++n) {
    e.beginTensorUpdate();
    commitImage(e, n, false);
    e.modExchange().publish(compileModMatrix(full));
    stamp(r.p, n, n);
    counted(r, e.tensorRevision(), lot);
    VERIFY(coherent(r.bridge, std::min(n, 64)));
  }
  VERIFY(!Access::canRetireTensor(e) && Access::tensorWaiting(e));
  VERIFY(!e.modExchange().canRetire() && e.modExchange().hasPending());
  e.collectTensorGarbage();
  e.modExchange().collectGarbage();
  counted(r, e.tensorRevision(), lot);
  VERIFY(coherent(r.bridge, 65) && !Access::tensorWaiting(e) && !e.modExchange().hasPending());

  const auto tensorId = full.routes[1].id;
  constexpr int pairs = 50000, cadence = 100;
  std::atomic<int> start{65}, done{65}, published{65};
  std::thread producer([&] {
    for (int n = 66; n <= 65 + pairs / cadence; ++n) {
      while (start.load() < n) std::this_thread::yield();
      e.beginTensorUpdate();
      published.store(n);
      commitImage(e, n, false);
      full.routes[0].depth = float(1 + n % 4) / 16384;
      e.modExchange().publish(compileModMatrix(full));
      e.modExchange().collectGarbage();
      e.collectTensorGarbage();
      done.store(n);
    }
  });

  bool valid = true;
  int observed = 0;
  const auto panic = Event::allSoundOff(0);
  const auto panics = e.telemetry().panics.load();
  for (int k = 1; k <= pairs; ++k) {
    const int n = 65 + k / cadence;
    const bool edit = !(k % cadence);
    const bool silence = !(k % 5000);
    if (edit) start.store(n);
    // L'édition peut chevaucher le rappel ON. Si elle tombe exactement
    // entre les lectures, faire aussi constater le refus de la paire au
    // rappel suivant. Les bascules elles-mêmes restent testées ci-dessous.
    if (edit) {
      const auto version = e.tensorRevision();
      const auto current = published.load();
      stamp(r.p, current, current);
      counted(r, version, 1);
      valid &= coherent(r.bridge, n - 1) || coherent(r.bridge, n);
      while (done.load() != n) std::this_thread::yield();
    }
    stamp(r.p, n, n);
    r.enabled(false);
    counted(r, e.tensorRevision(), 1, silence ? &panic : nullptr);
    valid &= r.bridge.emitted() == -1 && !Access::gate(e) && r.bridge.remaining() == 0 && !r.bridge.mask();
    valid &= r.bridge.output().gate == 0 && e.testSource(Source::TensorA) == 0;
    valid &= std::isfinite(r.l[0]) && std::isfinite(r.r[0]);
    valid &= std::isfinite(e.testTensorContribution(tensorId));
    if (silence) {
      valid &= !e.autonomyAuthorized();
      e.setAutonomyAuthorized(true);
    }
    r.enabled(true);
    counted(r, e.tensorRevision(), 1);
    valid &= coherent(r.bridge, n) && r.bridge.remaining() == 63 && r.bridge.sequencer().running;
    valid &= std::isfinite(r.l[0]) && std::isfinite(r.r[0]);
    valid &= std::isfinite(e.testTensorContribution(tensorId));
    observed += int(r.bridge.emitted() >= 0);
  }
  producer.join();
  VERIFY(valid && observed > 0 && published.load() == 565 && e.telemetry().panics.load() == panics + 10);
  VERIFY(tk::allocationCount().load() == 0);
  std::printf("  %s : 100000 bascules, 500 publications concurrentes, 64 liaisons, saturation, "
              "10 Panic, %d Gate, 0 allocation/liberation\n", context.c_str(), observed);
}
bool realTime() {
  tk::allocationCount().store(0);
  gainRealtime(false);
  gainRealtime(true);
  stress(false);
  stress(true);
  return true;
}

struct Case {
  const char* name;
  bool (*test)();
  const char* detail;
};
constexpr Case suite[] = {
    {"T5B-NOTE-01", notes, "64 positions, clavier, Drone, Tie, temoins et transitoires"},
    {"T5B-MATRIX-01", matrix, "A-D, Via, polarites, graphes filtres et transferts"},
    {"T5B-TIME-01", timing, "horloges et redemarrages compares au T1 natif"},
    {"T5B-RUN-01", run, "actions, autorisation, exports et restaurations"},
    {"T5B-RT-01", realTime, "direct et export, publications et bascules"},
};
}  // namespace

int main(int argc, char** argv) {
  evidence = argc > 1 ? argv[1] : ".";
  if (argc == 3 && std::string(argv[2]) == "--transient") {
    try {
      return transients() ? 0 : 1;
    } catch (const std::exception& e) {
      std::fprintf(stderr, "%s\n", e.what());
      return 1;
    }
  }
  if (argc > 2) return 2;
  for (const auto& test : suite) {
    context = test.name;
    bool ok = false;
    try {
      ok = test.test();
    } catch (const std::exception& e) {
      std::fprintf(stderr, "%s\n", e.what());
    }
    ++tk::state().checks;
    tk::result(test.name, ok, "%s", test.detail);
  }
  return tk::finish("t5b_audio");
}

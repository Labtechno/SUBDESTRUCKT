// SUBDESTRUCKT — L2 — télémétrie RT -> UI (V1-SOFTWARE-ARCHITECTURE §3.15).
// Valeurs atomiques écrites par le thread audio en fin de bloc (relaxed), lues par l'UI à sa cadence. Aucune
// contre-pression sur l'audio ; perte de valeurs intermédiaires autorisée. Les captures (scope) passent par
// ScopeRing, file bornée sans verrou.
#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <cstring>

#include "Chain.h"

#include "../core/ModMatrix.h"
#include "../core/Topology.h"
#include "../tensor/Sequencer.h"

namespace sbd {

// Anneau de capture décimée pour l'oscilloscope/spectre (écrit par l'audio, lu par l'UI ; pertes autorisées).
struct ScopeRing {
  static constexpr int kSize = 4096;
  std::array<std::atomic<float>, kSize> data{};
  std::atomic<std::uint32_t> write{0};
  void push(float v) noexcept {
    const std::uint32_t w = write.load(std::memory_order_relaxed);
    data[w % kSize].store(v, std::memory_order_relaxed);
    write.store(w + 1, std::memory_order_release);
  }
};

// TENSOR. Même disposition logique pour la copie privée et les mots partagés.
// Les observations continues et les échantillons des visites sont distincts.
namespace tensor_frame {
template<class T> using Plain = T;
template<class T>
struct Word {
  static_assert(std::atomic<T>::is_always_lock_free, "mot de télémétrie non RT");
  std::atomic<T> value;
  explicit Word(T v) noexcept : value(v) {}
  void operator=(T v) noexcept { value.store(v, std::memory_order_relaxed); }
  operator T() const noexcept { return value.load(std::memory_order_relaxed); }
};

template<template<class> class Field>
struct Point {
  Field<std::uint64_t> epoch{0}, turn{0};
  Field<double> generated{0};
  Field<bool> bipolar{false};
};

template<template<class> class Field>
struct Track {
  Field<bool> valid{false};
  Field<int> step{-1}, memory{-1};
  Field<std::uint64_t> event{0}, turn{1};
  Field<double> original{0}, generated{0};
  Point<Field> points[2][tensor::stepCount];
};

template<template<class> class Field>
struct Frame {
  Field<bool> valid{false}, known{false}, authorized{false}, hostPlaying{false};
  Field<bool> localRun{false}, running{false}, sounding{false};
  Field<int> play{-1}, next{-1}, step{-1};
  Field<std::uint64_t> generation{0}, batch{0}, epoch{0};
  Field<unsigned> bipolar{0};
  Field<double> gate{0};
  Field<tensor::ResyncState> resync{tensor::ResyncState::Idle};
  Track<Field> tracks[tensor::curveCount];
};

template<class Dest, class Source>
void header(Dest& d, const Source& s) noexcept {
  d.valid = s.valid;
  d.known = s.known;
  d.authorized = s.authorized;
  d.hostPlaying = s.hostPlaying;
  d.localRun = s.localRun;
  d.running = s.running;
  d.sounding = s.sounding;
  d.play = s.play;
  d.next = s.next;
  d.step = s.step;
  d.generation = s.generation;
  d.batch = s.batch;
  d.epoch = s.epoch;
  d.bipolar = s.bipolar;
  d.gate = s.gate;
  d.resync = s.resync;
  for (int i = 0; i < tensor::curveCount; ++i) {
    auto& a = d.tracks[i];
    const auto& b = s.tracks[i];
    a.valid = b.valid;
    a.step = b.step;
    a.memory = b.memory;
    a.event = b.event;
    a.turn = b.turn;
    a.original = b.original;
    a.generated = b.generated;
  }
}

template<class Dest, class Source>
void points(Dest& dest, const Source& src, std::uint64_t mask) noexcept {
  static_assert(tensor::stepCount == 64);
  while (mask) {
#if defined(__clang__) || defined(__GNUC__)
    const auto step = __builtin_ctzll(mask);
#else
    int step = 0;
    while (!(mask & (std::uint64_t{1} << step))) ++step;
#endif
    mask &= mask - 1;
    auto& d = dest[step];
    const auto& s = src[step];
    d.epoch = s.epoch;
    d.turn = s.turn;
    d.generated = s.generated;
    d.bipolar = s.bipolar;
  }
}
}  // namespace tensor_frame

using TensorFrame = tensor_frame::Frame<tensor_frame::Plain>;
using TensorTrack = tensor_frame::Track<tensor_frame::Plain>;
using TensorPoint = tensor_frame::Point<tensor_frame::Plain>;
using TensorDirty = std::array<std::array<std::uint64_t, 2>, tensor::curveCount>;

class TensorPublication {
 public:
  // Producteur unique. La rupture d'époque suffit pour invalider les anciens points.
  void publish(const TensorFrame& frame, TensorDirty& dirty) noexcept {
    const auto next = begin();
    tensor_frame::header(shared, frame);
    for (int i = 0; i < tensor::curveCount; ++i) {
      for (int j = 0; j < 2; ++j) {
        auto& mask = dirty[i][j];
        tensor_frame::points(shared.tracks[i].points[j], frame.tracks[i].points[j], mask);
        mask = 0;
      }
    }
    sequence.store(next, std::memory_order_release);
  }

  void invalidate() noexcept {
    if (!shared.valid) return;
    const auto next = begin();
    shared.valid = false;
    sequence.store(next, std::memory_order_release);
  }

  // Hors audio, destination de travail. Ne la retenir que sur succès. Hors du
  // masque, les points ne sont pas lus. Un point exige l'époque et le tour voulus.
  bool read(TensorFrame& out, std::uint64_t steps = ~std::uint64_t{0}) const noexcept {
    for (int attempt = 0; attempt < 2; ++attempt) {
      const auto before = sequence.load(std::memory_order_acquire);
      if (before & 1) continue;
      tensor_frame::header(out, shared);
      for (int i = 0; i < tensor::curveCount; ++i)
        for (int j = 0; j < 2; ++j)
          tensor_frame::points(out.tracks[i].points[j], shared.tracks[i].points[j], steps);
      std::atomic_thread_fence(std::memory_order_acquire);
      if (sequence.load(std::memory_order_relaxed) == before) return true;
    }
    return false;
  }

 private:
  friend struct TensorPublicationProbe;
  std::atomic<std::uint64_t> sequence{0};
  tensor_frame::Frame<tensor_frame::Word> shared;
  std::uint64_t begin() noexcept {
    const auto previous = sequence.load(std::memory_order_relaxed);
    sequence.store(previous + 1, std::memory_order_relaxed);
    // Toute charge qui voit déjà un nouveau mot relie cette barrière à celle
    // du lecteur. Sa vérification finale ne peut alors revoir l'ancien numéro.
    std::atomic_thread_fence(std::memory_order_release);
    return previous + 2;
  }
};

// Canal indépendant, un seul lecteur (qui fait aussi les demandes) et un
// seul écrivain. Le numéro de commande distingue deux ouvertures identiques.
struct ObservationHeader {
  std::uint64_t date, sequence, generation, command, lost;
  double rate;
  ChainLayout layout;
  std::uint8_t factor, profile, count, flags;
};
// Une photographie occupe le début du même tampon qu'une série. L'identité
// bornée de la banque voyage avec elle, sans référence au stockage du moteur.
struct TableOrigin {
  double x, y, fx, fy;
  std::uint8_t x0, x1, y0, y1;
  bool known;
};
struct WtPoint {
  TableOrigin a, b;
  double x, y, weight, gain, phase, sample;
};
struct ZPoint {
  double value, dose[2];
  int type[2];
  bool reverse, active[2];
};
static_assert(sizeof(WtPoint) <= 128 && sizeof(ZPoint) <= 128);
struct ObservationBank {
  std::uint64_t generation;
  std::array<char, 80> id;
  int nx, ny;
  bool known;
};
struct ObservationSnapshot {
  union { WtPoint wt; ZPoint z; };
  ObservationBank bank;
  int fade;
  bool spectral;
};
// Au plus deux états initiaux et un renouvellement par générateur dans
// 64 dates (100 Hz maximum). Le paquet et ses événements sont indivisibles.
struct ObservationEvent {
  std::uint64_t date;
  std::array<double, 2> pair;
  std::uint8_t source;  // 0 Hold, 1 Smooth
  bool initial;
};
struct ObservationPacket {
  ObservationHeader header;
  std::array<std::array<double, 8>, 64> data;
  std::array<ObservationEvent, 4> events;  // effectif dans flags pour 12 et 14
};
static_assert(sizeof(ObservationHeader) <= 64 && sizeof(ObservationEvent) <= 32);
static_assert(sizeof(ObservationPacket) * 256 <= 1080 * 1024);
static_assert(std::atomic<std::uint64_t>::is_always_lock_free);

class ObservationChannel {
 public:
  // Hors traitement, une fois pour toute la durée de vie du lecteur.
  void reserve() {
    if (!packets_) packets_ = std::make_unique<ObservationPacket[]>(capacity);
  }

  // Lecteur. 0 ferme, 1..3 choisissent respectivement WT, FM et GLOBAL.
  // 4 = CROSS, 5 = suiveurs, 6 = table, 7 = Z, 8..11 = LFO 1..4.
  // 12 = Hold et Smooth. 13 = Lorenz. 14 = les deux avec les trois suiveurs.
  // Une demande invalide ferme également la lecture. Rendre tout emprunt
  // avant la demande suivante. Les paquets obsolètes sont rendus à la lecture.
  bool request(int profile) noexcept {
    const bool valid = profile >= 0 && profile <= 14;
    const auto token = (command_.load(std::memory_order_relaxed) & ~std::uint64_t{255}) + 256;
    command_.store(token | static_cast<unsigned>(valid ? profile : 0), std::memory_order_release);
    return valid;
  }
  std::uint64_t command() const noexcept { return command_.load(std::memory_order_acquire); }
  std::uint64_t losses() const noexcept { return lost_.load(std::memory_order_acquire); }
  const ObservationPacket* front() noexcept {
    const auto end = head_.load(std::memory_order_acquire);
    const auto wanted = command();
    auto i = tail_.load(std::memory_order_relaxed);
    while (i != end) {
      const auto* packet = &packets_[i % capacity];
      if (packet->header.command == wanted) return packet;
      tail_.store(++i, std::memory_order_release);
    }
    return nullptr;
  }
  void pop() noexcept {
    tail_.store(tail_.load(std::memory_order_relaxed) + 1, std::memory_order_release);
  }

  // Écrivain. Même en cas de perte, la séquence avance d'un paquet entier.
  void finish() noexcept {
    if (!count_) return;
    if (writing_) {
      writing_->header.count = count_;
      head_.store(++published_, std::memory_order_release);
      writing_ = nullptr;
    } else {
      lost_.store(++dropped_, std::memory_order_release);
    }
    count_ = 0;
    ++sequence_;
  }
  void beginGeneration() noexcept {
    finish();
    ++generation_;
    configured_ = false;
  }
  void deposit(const ObservationSnapshot& point, std::uint64_t date, std::uint64_t token,
               double rate, int factor) noexcept {
    static_assert(sizeof(point) <= sizeof(ObservationPacket::data));
    if (published_ - tail_.load(std::memory_order_acquire) < 64) {
      writing_ = &packets_[published_ % capacity];
      writing_->header = {date, sequence_, generation_, token, dropped_, rate, {},
                          static_cast<std::uint8_t>(factor), static_cast<std::uint8_t>(token), 0, 0};
      std::memcpy(writing_->data.data(), &point, sizeof point);
    }
    count_ = 1;
    finish();
  }
  void deposit(const ChainFrame& frame, std::uint64_t date, std::uint64_t token, double rate, int factor,
               std::uint8_t flags = 0, const ObservationEvent* events = nullptr, int eventCount = 0) noexcept {
    const auto& layout = frame.layout;
    if (!configured_ || flags_ != flags || last_.post != layout.post || last_.type != layout.type || last_.delay != layout.delay) {
      if (configured_) beginGeneration();
      flags_ = flags;
      last_ = layout;
      configured_ = true;
    }
    if (!count_ && published_ - tail_.load(std::memory_order_acquire) < capacity) {
      writing_ = &packets_[published_ % capacity];
      writing_->header = {date, sequence_, generation_, token, dropped_, rate, layout,
                          static_cast<std::uint8_t>(factor), static_cast<std::uint8_t>(token), 0, flags};
    }
    if (writing_) {
      writing_->data[count_] = frame.values;
      if (eventCount) {
        auto& n = writing_->header.flags;
        if (n + eventCount > 4) writing_ = nullptr;  // rejet entier, compté par finish
        else for (int i = 0; i < eventCount; ++i) writing_->events[n++] = events[i];
      }
    }
    if (++count_ == 64) finish();
  }

 private:
  static constexpr std::uint64_t capacity = 256;
  std::unique_ptr<ObservationPacket[]> packets_;
  std::atomic<std::uint64_t> head_{0}, tail_{0}, command_{0}, lost_{0};
  std::uint64_t published_ = 0, sequence_ = 0, generation_ = 0, dropped_ = 0;
  ObservationPacket* writing_ = nullptr;
  ChainLayout last_{};
  std::uint8_t count_ = 0, flags_ = 0;
  bool configured_ = false;
};

struct Telemetry {
  ObservationChannel observation;
  TensorPublication tensor;
  // configuration active (écrite par prepare(), hors RT)
  std::atomic<double> hostRate{0.0};
  std::atomic<double> engineRate{0.0};
  std::atomic<int> oversampling{1};
  std::atomic<double> delaySamples{0.0};
  std::atomic<bool> delayInteger{true};
  std::atomic<double> thiranCoefficient{0.0};
  std::atomic<int> latencySamples{0};
  std::atomic<bool> supported{false};
  std::atomic<int> quality{1};

  // état voix
  std::atomic<int> currentNote{-1};
  std::atomic<bool> gate{false};
  std::atomic<bool> drone{false};
  std::atomic<bool> autonomySuspended{false};  // armement(s) configuré(s) mais autorisation locale retirée (AUT)
  // TRANSPORT AUTHORIZATION (ARCH-G4.3) : état publié par le thread audio (diagnostic, interface, recette)
  std::atomic<bool> autonomyAuthorized{true};
  std::atomic<bool> autonomyLatched{false};       // verrou Panic (levé par un ARRÊT réel ou une autorisation explicite)
  std::atomic<int> autonomySource{1};             // AuthSource
  std::atomic<int> transportState{0};             // TransportObs du dernier état connu (0 = jamais observé)
  std::atomic<bool> offline{false};               // traitement hors temps réel
  std::atomic<std::uint32_t> authGrants{0}, authRevocations{0}, authGeneration{0}, taDropped{0};
  std::atomic<float> envelope{0.0f};

  // sortie
  std::atomic<float> peakL{0.0f}, peakR{0.0f};
  ScopeRing scope;

  // R2-K, mission M-K5 : signaux des deux moteurs à la sortie du réseau (avant enveloppe d'ampli, filtres et distorsions),
  // un échantillon par tick du moteur (fréquence engineRate), écrits ensemble (même indice dans les deux anneaux) et
  // seulement si l'interface les demande (netScopeWanted, lu une fois par bloc) ; fréquence de la note jouée (Hz, 0 sans
  // note). Lecture seule : aucun effet sur le son.
  std::atomic<bool> netScopeWanted{false};
  ScopeRing fmScope;
  ScopeRing wtScope;
  std::atomic<float> noteHz{0.0f};

  // sûreté
  std::atomic<std::uint32_t> nonFiniteResets{0};
  std::atomic<std::uint32_t> outputClampHits{0};
  std::atomic<std::uint32_t> pmClampHits{0};
  std::atomic<std::uint32_t> droppedEvents{0};
  std::atomic<std::uint32_t> panics{0};
  std::atomic<std::uint32_t> limiterHits{0};
  static_assert(std::atomic<float>::is_always_lock_free);
  std::atomic<float> limiterMinGain{1.f};  // Musical limiter only, unity when idle.
  std::atomic<std::uint32_t> elpHits{0};  // SPEC-HR-01 : engagements de la protection d'extrême niveau

  // topologie, matrice et Effective
  std::atomic<std::uint64_t> activeSerial{0};
  std::atomic<std::uint64_t> modSerial{0};
  std::atomic<int> transitionPhase{0};  // 0 repos, 1 fondu de sortie, 2 fondu d'entrée
  std::array<std::atomic<float>, kMaxRoutes> effectiveDepth{};  // après Master/direction et lissage
  std::array<std::atomic<float>, kMaxRoutes> edgeGain{};        // gain de transition par slot (0 si absent)
  std::atomic<float> wtX{0.0f}, wtY{0.0f}, wtZ{0.0f};          // positions Effective
  std::array<std::atomic<float>, kNumModSources> sources{};     // valeurs des sources de modulation
  std::atomic<unsigned> tensorBipolarMask{0};  // un bit par courbe A à D pour l'étendue effective
  // R2-M (RM-LFO-01) : phase de lecture de chaque LFO au dernier échantillon du bloc (phase + PHASE effective, dans
  // [0, 1)), écrite en fin de bloc. Lecture seule : aucun effet sur le son.
  std::array<std::atomic<double>, 4> lfoPhase{};
  // Q-9 (tête de lecture des enveloppes, décision du propriétaire du 2026-12-04) : étape de chacune des 5 enveloppes
  // (Amp, WT, FM, AUX1, AUX2 ; Envelope::Stage, 0 = repos) et temps passé dans cette étape (secondes), au dernier
  // échantillon du bloc ; tempo appliqué aux enveloppes synchronisées (noires par minute). Lecture seule.
  std::array<std::atomic<std::uint8_t>, 5> envStage{};
  std::array<std::atomic<float>, 5> envStageTime{};
  std::atomic<float> envBpm{120.0f};
  std::array<std::atomic<float>, kNumParams> effective{};       // valeur Effective des destinations modulées
  std::array<std::atomic<std::uint8_t>, kNumParams> modulated{};  // 1 si la destination est modulée (matrice active)

  // performance (mesurée par le wrapper, hors moteur)
  std::atomic<float> cpuLoad{0.0f};  // durée de traitement / durée du bloc (dernier bloc)
};

}  // namespace sbd

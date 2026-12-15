// SUBDESTRUCKT — L2 — télémétrie RT -> UI (V1-SOFTWARE-ARCHITECTURE §3.15).
// Valeurs atomiques écrites par le thread audio en fin de bloc (relaxed), lues par l'UI à sa cadence. Aucune
// contre-pression sur l'audio ; perte de valeurs intermédiaires autorisée. Les captures (scope) passent par
// ScopeRing, file bornée sans verrou.
#pragma once
#include <array>
#include <atomic>
#include <cstdint>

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

struct Telemetry {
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

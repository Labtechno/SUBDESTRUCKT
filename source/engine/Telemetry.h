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

struct Telemetry {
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

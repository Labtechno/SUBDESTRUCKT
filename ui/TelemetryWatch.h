// SUBDESTRUCKT — ARCH-UI-04-R2-B2-06 — disponibilité de la télémétrie, dérivée côté interface (classe B, INT-10).
// Le moteur publie en fin de bloc audio ; l'anneau de l'oscilloscope (ScopeRing::write) avance à chaque bloc traité. Sans
// avancée, aucune MESURE n'est courante (crête, oscilloscope, spectre, charge CPU) : l'interface l'affiche comme
// indisponible au lieu de figer la dernière valeur. Les ÉTATS publiés (Effective, autorisation, transport, compteurs)
// restent la dernière valeur, qui est l'état réel du moteur. Aucune écriture, aucun accès au thread audio.
#pragma once
#include <cstdint>

#include "engine/Telemetry.h"

namespace sbd::ui {

enum class TelAvail {
  NotPublished,  // aucun bloc audio traité depuis l'ouverture de l'éditeur et anneau jamais écrit
  Stale,         // aucun bloc traité depuis kStalePolls lectures (1 s à 30 Hz)
  Live           // au moins un bloc traité depuis moins de kStalePolls lectures
};

class TelemetryWatch {
 public:
  static constexpr int kStalePolls = 30;  // 1 s à tok::refreshHz (30 Hz)
  // une lecture par tick du timer de l'éditeur, avant tout afficheur
  void poll(const Telemetry& t) noexcept {
    const std::uint32_t w = t.scope.write.load(std::memory_order_acquire);
    if (!started_) {
      started_ = true;
      last_ = w;
      idle_ = w == 0 ? -1 : kStalePolls;  // anneau déjà écrit à l'ouverture : en attente du bloc suivant
      return;
    }
    if (w != last_) {
      last_ = w;
      idle_ = 0;
    } else if (idle_ >= 0 && idle_ < kStalePolls) {
      ++idle_;
    }
  }
  TelAvail state() const noexcept {
    if (idle_ < 0) return TelAvail::NotPublished;
    return idle_ < kStalePolls ? TelAvail::Live : TelAvail::Stale;
  }
  bool live() const noexcept { return state() == TelAvail::Live; }
  bool published() const noexcept { return idle_ >= 0; }  // au moins un bloc publié (état du moteur disponible)

 private:
  bool started_ = false;
  std::uint32_t last_ = 0;
  int idle_ = -1;  // -1 : jamais publié ; sinon lectures consécutives sans bloc
};

// textes d'état (B2-06) : validés par le propriétaire (DB2-15 = A, 2026-11-29), hors table générée du référentiel
inline const char* kTelNoData = "NO DATA";
inline const char* kTelNoBlock = "no audio block processed";
inline const char* kTelStopped = "audio processing stopped";
inline const char* availReason(TelAvail a) { return a == TelAvail::NotPublished ? kTelNoBlock : kTelStopped; }

}  // namespace sbd::ui

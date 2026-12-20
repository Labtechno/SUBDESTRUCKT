// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03b) — lecteur du SIGNAL FLOW : modèle réel (registre, topologie) et télémétrie
// publiée, lus côté éditeur (TEL-07 : aucune écriture, aucun accès au thread audio autre que les lectures atomiques).
// Ordre réel du moteur : filtre avant (Pre) ou après (Post) les deux destructions de chaque chaîne, tel que le moteur le
// lit (valeur Effective si la position est modulée). Activité seulement sur données publiées (classe A) ou dérivées
// exactement (classe B : maximum des profondeurs effectives, variation des compteurs entre deux lectures).
#pragma once
#include <cstdint>

#include "ui/TelemetryWatch.h"
#include "ui/r2/R2Flow.h"

namespace sbd {
class SubdestrucktProcessor;
}

namespace sbd::ui {

class FlowReader {
 public:
  static float publishedValue(const Telemetry&, int index, float base, bool published);
  static float sceneValue(SubdestrucktProcessor&, int op, int index, float base, float previous,
                          std::uint64_t revision, bool published);
  static float ampLevel(const Telemetry&);
  // une lecture par rafraîchissement (les témoins LIM, ELP et CLIP comparent deux lectures successives)
  sbd::r2::flow::Data read(SubdestrucktProcessor& p, const TelemetryWatch& watch);

 private:
  std::uint32_t lim_ = 0, elp_ = 0, clip_ = 0;
  bool primed_ = false;
};

}  // namespace sbd::ui

// SUBDESTRUCKT — ARCH-UI-04-R2-I (INC-10) — maintien de crête des lectures en dB, calculé par l'interface (CD-05).
// Une seule valeur tenue pour toutes les lectures chiffrées de la crête de sortie (barre du haut, PERFORMANCE › OUTPUT,
// Inspector, SIGNAL FLOW) : une crête supérieure ou égale remplace aussitôt la valeur tenue ; une crête inférieure ne
// change rien pendant kHoldMs ; au-delà, la valeur tenue prend la crête courante. Les barres ne passent pas par ici :
// elles suivent la crête du dernier bloc. Aucune écriture vers le moteur ; fil de message seulement.
#pragma once
#include <algorithm>

namespace sbd::ui {

struct PeakHold {
  static constexpr unsigned kHoldMs = 1000;     // durée du maintien (INC-10 ; 1 s, décision de l'essai en main du 2026-12-02)
  static constexpr float kFloorDb = -120.0f;    // seuil d'affichage « −inf »
  float held[2] = {kFloorDb, kFloorDb};         // valeur tenue par canal (dBFS)
  unsigned at[2] = {0, 0};                      // instant de la prise (ms, compteur monotone ; différences modulo 2^32)
  bool live = false;                            // une mesure courante a été prise depuis le dernier clear()

  // crêtes du dernier bloc en dBFS, une fois par rafraîchissement de l'éditeur
  void update(float dbL, float dbR, unsigned nowMs) {
    const float d[2] = {dbL, dbR};
    for (int k = 0; k < 2; ++k)
      if (!live || d[k] >= held[k] || nowMs - at[k] > kHoldMs) {
        held[k] = d[k];
        at[k] = nowMs;
      }
    live = true;
  }
  // sans mesure courante (NO DATA) ou remise à zéro par l'utilisateur : rien n'est tenu ; la prochaine mesure est prise
  // telle quelle (INT-10 : jamais de dernière valeur figée)
  void clear() {
    held[0] = held[1] = kFloorDb;
    live = false;
  }
  float value() const { return std::max(held[0], held[1]); }
};

}  // namespace sbd::ui

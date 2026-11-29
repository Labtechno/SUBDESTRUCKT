// SUBDESTRUCKT — ARCH-UI-04-R2-D — D-03 : répartition des trois colonnes de SOUND DESIGN (prototype géométrique).
// Fonction pure : largeur disponible, colonne en cours, règle -> trois largeurs. Aucun composant, aucun rendu.
// La somme des largeurs et des deux écarts vaut toujours la largeur disponible (aucun défilement horizontal).
#pragma once
#include <array>

namespace sbd::ui {

enum class SoundRule { Equal, Focus50, Focus60 };

constexpr int kSoundRailMin = 204;  // colonne étroite : deux NEXUS S (84) ou une liste (168), marges et défilement compris

struct SoundColumns {
  std::array<int, 3> w{0, 0, 0};
  bool fellBack = false;  // la règle demandée ne tenait pas (colonne étroite sous le minimum) : EQ appliquée
};

// EQ : identique à la production actuelle (ui/SoundDesignView.cpp, resized) : tiers à gauche et à droite, reste au centre.
inline SoundColumns computeSoundColumns(int availW, int gap, int focus, SoundRule rule) {
  SoundColumns c;
  const int inner = availW - 2 * gap;
  const auto equal = [&] {
    const int w = inner / 3;
    c.w = {w, inner - 2 * w, w};
  };
  if (rule == SoundRule::Equal || focus < 0 || focus > 2) {
    equal();
    return c;
  }
  const int rail = inner * (rule == SoundRule::Focus50 ? 25 : 20) / 100;
  if (rail < kSoundRailMin) {  // garde-fou : on élargit les colonnes étroites au minimum si la colonne en cours reste la plus large
    const int f = inner - 2 * kSoundRailMin;
    if (f <= kSoundRailMin) {
      equal();
      c.fellBack = true;
      return c;
    }
    c.w = {kSoundRailMin, kSoundRailMin, kSoundRailMin};
    c.w[static_cast<size_t>(focus)] = f;
    return c;
  }
  c.w = {rail, rail, rail};
  c.w[static_cast<size_t>(focus)] = inner - 2 * rail;
  return c;
}

}  // namespace sbd::ui

// SUBDESTRUCKT — ARCH-UI-04-R2-D — D-03 : répartition des trois colonnes de SOUND DESIGN (prototype géométrique).
// Fonction pure : largeur disponible, colonne en cours, règle -> trois largeurs. Aucun composant, aucun rendu.
// La somme des largeurs et des deux écarts vaut toujours la largeur disponible (aucun défilement horizontal).
#pragma once
#include <algorithm>
#include <array>
#include <functional>

namespace sbd::ui {

enum class SoundRule { Equal, Focus50, Focus60 };

constexpr int kSoundRailMin = 204;  // colonne étroite : deux NEXUS S (84) ou une liste (168), marges et défilement compris

struct SoundColumns {
  std::array<int, 3> w{0, 0, 0};
  std::array<int, 3> need{0, 0, 0};  // NEED-T : plus petite largeur sans défilement de chaque colonne (plancher sinon)
  int surplus = 0;                    // NEED-T : place restante une fois les trois besoins servis (0 : aucune)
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

// NEED : chaque colonne reçoit d'abord la plus petite largeur qui lui évite de défiler (au moins kSoundRailMin, et au moins
// la largeur de ses onglets locaux quand c'est possible) ; le reste va à la colonne en cours ; s'il manque de la place, la
// colonne en cours est servie la première et les deux autres se partagent le reste.
struct SoundNeed {
  std::function<int(int plateWidth)> neededHeight;
  int tabsWidth = 0;
};
inline SoundColumns computeSoundColumnsByNeed(int availW, int gap, int focus, int availH, const std::array<SoundNeed, 3>& need) {
  SoundColumns c;
  const int inner = availW - 2 * gap;
  if (inner < 3 * kSoundRailMin || focus < 0 || focus > 2) {
    const int w = inner / 3;
    c.w = {w, inner - 2 * w, w};
    c.fellBack = true;
    return c;
  }
  const int maxW = inner - 2 * kSoundRailMin;
  std::array<int, 3> want{};
  for (size_t k = 0; k < 3; ++k) {
    const int lo = std::min(maxW, std::max(kSoundRailMin, need[k].tabsWidth));
    int w = lo;
    while (w < maxW && need[k].neededHeight(w) > availH) w += 2;
    // aucune largeur n'évite le défilement : la colonne se contente de son minimum (elle défilera de toute façon)
    want[k] = need[k].neededHeight(w) > availH ? lo : w;
  }
  const size_t f = static_cast<size_t>(focus), a = (f + 1) % 3, b = (f + 2) % 3;
  const int sum = want[0] + want[1] + want[2];
  if (sum <= inner) {
    c.w = want;
    c.w[f] += inner - sum;
    return c;
  }
  // manque de place : la colonne en cours d'abord, sans descendre les deux autres sous le minimum
  c.w[f] = std::min(want[f], maxW);
  const int rest = inner - c.w[f];
  const int extra = rest - 2 * kSoundRailMin;  // >= 0
  const int wa = want[a] - kSoundRailMin, wb = want[b] - kSoundRailMin;
  const int ea = (wa + wb) > 0 ? extra * wa / (wa + wb) : extra / 2;
  c.w[a] = kSoundRailMin + ea;
  c.w[b] = rest - c.w[a];
  return c;
}

// NEED-T (D-04) : NEED avec un plancher par colonne égal à la largeur de ses onglets locaux (au moins kSoundRailMin), tant
// que la somme des trois planchers tient dans la largeur ; sinon NEED simple. focus = colonne servie (R2-I, INC-13 : elle
// ne change que si la colonne active défile et qu'une largeur plus grande en montre davantage, voir SoundDesignView).
inline SoundColumns computeSoundColumnsNeedT(int availW, int gap, int focus, int availH, const std::array<SoundNeed, 3>& need) {
  const int inner = availW - 2 * gap;
  std::array<int, 3> floor{};
  int floors = 0;
  for (size_t k = 0; k < 3; ++k) floors += floor[k] = std::max(kSoundRailMin, need[k].tabsWidth);
  if (floors > inner || focus < 0 || focus > 2) return computeSoundColumnsByNeed(availW, gap, focus, availH, need);
  SoundColumns c;
  std::array<int, 3> want{};
  for (size_t k = 0; k < 3; ++k) {
    const int maxW = inner - (floors - floor[k]);
    int w = floor[k];
    while (w < maxW && need[k].neededHeight(w) > availH) w += 2;
    want[k] = need[k].neededHeight(w) > availH ? floor[k] : w;
  }
  const size_t f = static_cast<size_t>(focus), a = (f + 1) % 3, b = (f + 2) % 3;
  const int sum = want[0] + want[1] + want[2];
  c.need = want;
  if (sum <= inner) {
    // place en trop : deux parts pour la colonne servie (2 : 1 : 1, décision du propriétaire du 2026-11-29) seulement
    // si elle défile encore à sa largeur de besoin. R2-I (INC-13, décision du 2026-12-01 : pas d'élargissement si ce
    // n'est pas nécessaire) : si elle tient sans défiler, parts égales, et la disposition ne dépend plus de la colonne
    // servie (au reste de la division près, 2 px au plus, qui lui revient)
    c.surplus = inner - sum;
    const bool servedScrolls = need[f].neededHeight(want[f]) > availH;
    const int part = c.surplus / (servedScrolls ? 4 : 3);
    c.w = want;
    c.w[a] += part;
    c.w[b] += part;
    c.w[f] += c.surplus - 2 * part;
    return c;
  }
  c.w[f] = std::min(want[f], inner - floor[a] - floor[b]);
  const int extra = inner - c.w[f] - floor[a] - floor[b];  // >= 0
  const int wa = want[a] - floor[a], wb = want[b] - floor[b];
  const int ea = (wa + wb) > 0 ? extra * wa / (wa + wb) : extra / 2;
  c.w[a] = floor[a] + ea;
  c.w[b] = inner - c.w[f] - c.w[a];
  return c;
}

}  // namespace sbd::ui

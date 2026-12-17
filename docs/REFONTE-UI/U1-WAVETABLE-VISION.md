# Lot U1 — WAVETABLE : vision du propriétaire, au fil de l'échange

*Notes du chef de projet, à jour au 17 décembre 2026 vers 22 h 41. Texte exact des réponses dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Aucune maquette avant la fin de la description.*

## Structure

- Un niveau d'onglets de plus sous WAVETABLE : trois écrans au lieu d'un, pour gagner de la place.
- Onglet 1 : CHOISIR & PARCOURIR (nom à revoir). Onglet 2 : TRANSFORMER. Onglet 3 : ACCORDER & DOSER.
- Pour plus tard : nom de l'onglet 1 à trouver ; langue des noms à harmoniser (les autres sont en anglais).

## Onglet 1 — CHOISIR & PARCOURIR

- Menu des tables d'ondes : inchangé.
- Entre ce menu et les boutons X et Y : un **plan de la table**, sans texte.
  - Une case par onde ; colonnes parcourues par X, rangées parcourues par Y (au plus 64 × 16 : `WtBank::kMaxX`,
    `kMaxY`).
  - Fenêtre de taille fixe en verre fumé ; cases façon petites LED, graphite éteintes, cyan pour l'onde jouée.
  - Cases séparées jusqu'à 16 colonnes ; au-delà, fines barres serrées, comme une règle graduée.
  - Entre deux ondes, la lumière se partage entre les deux cases voisines (fondu visible).
  - Flèche X et flèche Y : trait fin cyan quand le bouton sert, pointillé gris quand il ne sert pas.
  - Le plan suit la position réelle (modulation comprise) : au bord, la lumière se bloque (CLAMP), repart de l'autre
    bout (WRAP) ou rebondit (MIRROR), selon X BOUND et Y BOUND.
  - Au bout de chaque flèche, un petit repère fixe rappelle le réglage : mur (CLAMP), boucle (WRAP), rebond (MIRROR).
  - Affichage seul : aucune fonction nouvelle.
- Sélecteurs rotatifs à libellés pour X BOUND, Y BOUND, X MORPH, Y MORPH, INTERP et RENDER (deux choix pour ces deux
  derniers) ; disposition **B, libellés en colonne** à droite du bouton, chacun face à son cran ; cran choisi en cyan,
  libellé en gras ([planche](maquettes/U1-SELECTEURS-EXEMPLES.png)).
- Suite : à recevoir du propriétaire.

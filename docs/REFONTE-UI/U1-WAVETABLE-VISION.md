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
- Pad X / Y de PERFORMANCE ajouté dans l'onglet, sous la forme **« carte des ondes »** (chaque case montre son onde ;
  réticule = position réglée par glissement, point cyan = position jouée, BASE / EFF conservés ;
  [propositions](maquettes/U1-PAD-XY-PROPOSITIONS.png)).
- **Un seul écran** : le plan de la table est fusionné dans la carte des ondes (flèches X / Y allumées ou en pointillé,
  repères de bord, fondu partagé, barres serrées au-delà de 16 colonnes). Quand les cases deviennent trop petites pour
  montrer leur onde (tables très grandes), elles passent en LED ; l'onde jouée reste lisible.
- Cases adaptatives : elles se partagent toujours toute la surface du cadran (2 ondes sur 1 ligne : deux grandes
  moitiés ; 1 onde : tout le cadran).
- Écran WAVE › HARMONICS de PERFORMANCE ajouté dans l'onglet, en version **C, une vue à la fois** : trois boutons ONDE,
  HARMONIQUES, 3D ; chaque vue prend tout l'écran, passage animé
  ([propositions](maquettes/U1-PRISME-PROPOSITIONS.png)). Hypothèse du chef de projet : la vue 3D reprend la version
  épurée (B) ; contenu inchangé (onde à la position jouée, 16 harmoniques, sans les transformations Z).
- Idées retenues : **clic sur une case** (X et Y vont à cette onde ; interface seule), **traînée de modulation**
  (chemin parcouru par la position jouée ; affichage seul), **trajectoire dessinée** (TRACER : nouvelle source de
  modulation ; touche le moteur sous verrou : rapport distinct et autorisation préalable du propriétaire avant tout code,
  lot moteur à part).
- Maquette V1 de l'onglet : [U1-WAVETABLE-ONGLET1-V1.png](maquettes/U1-WAVETABLE-ONGLET1-V1.png) ; jugée « pas mal ».
- Boutons X et Y : plus gros, façon Moog. Maquette V2 : [U1-WAVETABLE-ONGLET1-V2.png](maquettes/U1-WAVETABLE-ONGLET1-V2.png).
- Position réglée : le réticule devient un **poulpe** (style A, trait ; position exacte entre ses yeux). Maquette V3 :
  [U1-WAVETABLE-ONGLET1-V3.png](maquettes/U1-WAVETABLE-ONGLET1-V3.png), **validée** le 17 décembre vers 23 h 25.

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

## Onglet 2 — TRANSFORMER

- Consigne du propriétaire (17 décembre, vers 23 h 25) : « Pour Transformer , je te laisse me proposer quelque chose
  dans la meme logique que ce qu'on a fait dans Choisir et parcourir ».
- Proposition V1 du chef de projet : [U1-WAVETABLE-ONGLET2-V1.png](maquettes/U1-WAVETABLE-ONGLET2-V1.png),
  **validée** le 17 décembre vers 23 h 40.
  - **À gauche, TRANSFORMATIONS** : TYPE de A et TYPE de B en listes (9 choix, comme la liste des tables), chacune
    affichant l'étape où le type agit ; dessous, la **chaîne de Z**, version graphique de l'affichage « ordre effectif » :
    DÉPART, SPECTRAL, PHASE, LECTURE, FORME, dans l'ordre réel du moteur. Chaque étape montre l'onde après elle (comme les
    cases de la carte des ondes) ; l'étape où agit A ou B est allumée et porte son étiquette ; une étape libre indique en
    pointillé les types qui peuvent s'y placer.
  - **À droite, ONDE** : le même écran WAVE › HARMONICS qu'à l'onglet 1, à la même place, avec l'onde avant Z en gris et
    l'onde après Z en cyan ; carte **DOSAGE PAR Z** : Z en bouton façon Moog qui alimente A et B (comme aujourd'hui), puis
    pour chacun DEPTH, CURVE en sélecteur rotatif à libellés (4 crans), un petit graphe de l'effet de Z selon CURVE, et
    SHAPE ; carte **ORDRE ET PRÉSERVATION** : ORDER, KEEP F0 et GAIN CMP en sélecteurs rotatifs à deux crans (logique
    d'INTERP et RENDER).
  - **Même logique que l'onglet 1** : un réglage sans effet passe en pointillé gris (ORDER quand A et B sont dans deux
    étapes différentes ; SHAPE quand le type ne l'utilise pas), comme les flèches X et Y ; une jauge donne la dose
    actuelle de A et de B (DEPTH × courbe de Z).
  - À vérifier par Codex avant le code : calculer côté interface l'onde après chaque étape sans toucher au moteur (les
    transformations spectrales sont des fonctions appelables ; le pliage, la phase et la courbe de Z sont écrits dans le
    moteur). Si le moteur devait être touché, rapport distinct et autorisation préalable du propriétaire.

## Onglet 3 — ACCORDER & DOSER

- Choix du propriétaire (17 décembre, vers 23 h 42) : « Proposez, même logique ».
- Proposition V1 du chef de projet : [U1-WAVETABLE-ONGLET3-V1.png](maquettes/U1-WAVETABLE-ONGLET3-V1.png),
  **validée** le 17 décembre vers 23 h 47. Les trois onglets de WAVETABLE sont validés.
  - **À gauche, DU JEU AU MIX** : les étapes ACCORD, DÉPART, SYNCHRO, CARACTÈRE, NIVEAU, dans l'ordre du moteur pour ces
    réglages (hauteur, départ à la note, synchro, caractère, niveau). Chaque étape montre l'effet sur l'onde (comme la
    chaîne de Z) et s'allume quand elle change le son ; une étape sans effet indique en pointillé ce qui l'activerait.
  - **À droite, ONDE** : le même écran, à la même place, avant et après ces réglages ; trois cartes dans l'ordre des
    étapes : **ACCORD** (COARSE et FINE en boutons façon Moog), **DÉPART ET SYNCHRO** (PH MODE, PHASE, SYNC, SRC),
    **CARACTÈRE ET NIVEAU** (CHAR, PROFILE, LVL en bouton façon Moog). PH MODE, SYNC, SRC et PROFILE en sélecteurs
    rotatifs à libellés.
  - Pointillé gris quand un réglage est sans effet : PHASE hors du mode FIXED, SRC quand SYNC est sur OFF, PROFILE quand
    CHAR vaut 0 (règles de pertinence du produit).

## Décisions du 18 décembre pour le codage

- Nom de l'onglet 1 : **TABLE & POSITION** ; onglets 2 et 3 : TRANSFORM, TUNE & LEVEL (interface en anglais,
  [lexique](U1-LEXIQUE-EN.md)).
- Bouton TRACER (trajectoire dessinée) : « Ne pas l'afficher (Recommandé) », vers 2 h 22. Il n'apparaîtra que si la
  fonction existe un jour ; son chantier moteur reste à part et n'est pas autorisé.
- Lignes grises du bas des maquettes : « Dans les bulles d'aide ».

## Avertissement de l'étape SPECTRAL : décidé le 18 décembre

- Relevé par Codex (plan U1, Q3). Décision du propriétaire vers 11 h 21 : « Dans l'étape SPECTRAL ». Dans la case SPECTRAL
  de la « CHAÎNE DE Z » (onglet TRANSFORM), sous « agit sur les harmoniques », une ligne « modulation très rapide adoucie »,
  seulement quand A ou B est dans cette étape. La phrase complète du produit (« Spectral: resynthesis ≤ 1/128 engine
  samples (audio-rate modulation attenuated). ») reste dans la bulle d'aide et la description accessible. L'ordre réel
  de Z est déjà montré par la chaîne validée.

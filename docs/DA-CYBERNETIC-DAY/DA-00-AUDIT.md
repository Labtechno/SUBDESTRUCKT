# CYBERNETIC DAY — DA-00 — Audit

État : **présenté, en attente de validation du propriétaire** (2026-12-06). Aucun fichier du produit n'a été modifié.
Référentiel fonctionnel : l'interface du dépôt (PERFORMANCE R2-T validée le 2026-12-06). Référence d'intention :
`MAQUETTE-INTENTION-CYBERNETIC-DAY.png`. Cahier des charges : `CAHIER-DES-CHARGES.md`.

## 1. Écrans à habiller

| Espace | Pages |
|---|---|
| Barre globale (2 rangées, 82 px) | marque, préréglage, PRESETS, SAVE, UNDO, REDO, ligne d'état, crête, PANIC ; onglets, autonomie, QUALITY, DRONE, zoom, INSPECTOR |
| PERFORMANCE | 1 page, 11 plaques, 56 boutons rotatifs, 16 sélecteurs à touche, 3 listes, 5 écrans |
| SOUND DESIGN | ENGINES, CROSS, PROCESS, MODULATION, MATRIX |
| ENGINEERING | FM NETWORK, CROSS NETWORK, MODULATION, BANK LAB, SETUP, TOOLS |
| Transverses | Inspector, bulles d'aide, infobulles, menus, éditeur de diagnostic |

## 2. Composants existants (tous dessinés en code, aucun fichier image)

Bouton rotatif NEXUS (XL, S, Micro), champ de valeur, canal PLASMA, touche NEURAL CELL, liste SYNAPTIC TRACK, sélecteur
à touche (MicroChoice), sélecteur de mode, onglets, afficheurs (crête, autonomie), touches d'action, listes déroulantes,
plaques, surface XY, écrans PRISM, FM WAVE, SYMBIOTIC CORE, MONITOR (SCOPE, SPECTRUM), réseaux, flux, matrice, éditeurs
de courbes, BANK LAB.

## 3. Système de rendu (constats)

- JUCE 9, rendu logiciel (pas d'OpenGL) ; rafraîchissement de l'éditeur à 30 Hz.
- Environ 21 400 lignes d'interface ; les formes sont peintes par des fonctions communes (`ui/r2/R2Painters`,
  `ui/SymbioticLook`, `ui/PerfScreens`, `ui/Monitors`).
- Couleurs : source unique `ui/DesignTokens.h` (+ `ui/r2/R2Style.h`), environ 460 usages ; une trentaine de couleurs
  écrites en dur (blanc, noir, quelques teintes d'écran). Les couleurs sont des constantes globales : passer au clair
  est un changement de valeurs **et** de logique (voir § 5).
- Police : police sans-serif par défaut du système ; aucune police embarquée aujourd'hui.
- Tailles : fenêtre de 960 × 640 à 2560 × 1600 ; zoom 75, 100, 125, 150 % ; PERFORMANCE dessinée pour 1440 × 818 utiles.
- Mise en cache d'image déjà employée par endroits (`setBufferedToImage`).
- Coût graphique : critère GC-01 (mesuré et publié à chaque lot, repos et interaction).

## 4. Écarts entre la maquette d'intention et le produit (à ne pas reproduire)

| Maquette | Produit (fait foi) |
|---|---|
| Rangée X, Y, WT Z, LEVEL ; valeurs à 0.50 | X, Y, WT Z puis LEVEL, COARSE, FINE ; valeurs réelles |
| Filtres : MODE « LP12 », FLT MIX ; distorsion : DRIVE, FOLD, SYM partout | commandes selon le type choisi (FDBK, DAMP, BITS, RATE, JITTER, SIZE, SPEED…) |
| Sélecteurs dessinés en listes déroulantes | touches à choix avec chevron (SYNC, CHAR MODE, DST TYPE, MODE, FREEZE, OP WAVE…) ; 3 vraies listes avec compteur « 3/5 » |
| DRONE et INSPECTOR en listes | touches à état |
| Crête en barre-graphe | afficheur numérique PEAK HOLD en dBFS |
| Core : rosace décorative à 4 pétales, écran large | figure mesurée (signal réel), écran carré ; rien sans signal |
| MONITOR : barres alors que SCOPE est choisi | tracé du mode choisi |
| PRISM : rangée H1…H16 sous l'image | repères d'harmoniques dans la vue 3D, ligne SRC |
| Lignes SRC, compteur des listes, ligne d'état : absents | présents |
| Vert (AUTHORIZED, BASE, LEVEL) | hors palette normative |
| Montants latéraux lumineux, faux voyants en bas | interdits par le cahier (§ 7) ; marges réelles de 8 px |
| Emblème « /// » | logo : à présenter à part (§ 11) |

## 5. Contraintes et risques techniques

1. **Couleurs d'accent sur clair** : cyan 1,4 : 1, orange 1,8 : 1, violet 2,1 : 1 sur céramique : illisibles en trait fin.
   Elles tiennent dans le verre optique (10,2 ; 7,7 ; 6,7 : 1). Conséquence : gorge optique sombre sous chaque arc.
2. **Inversion clair/sombre** : le code suppose un fond sombre (lueurs additives, texte clair, états « éteints » plus
   sombres). Chaque peintre est à reprendre, pas seulement la palette.
3. **Couleurs hors palette utilisées aujourd'hui** : modulation (bleu), anneaux de modulation (magenta, décision du
   2026-12-03), état ARMED (jaune), « autorisé ». Arbitrage nécessaire.
4. **Ombres douces et microtextures** en rendu logiciel : coûteuses si recalculées. Parade : plaques et corps de
   commandes rendus une fois dans des images en cache, refaites seulement au changement de taille ou de zoom, à la
   définition Retina.
5. **Mémoire** : caches à 150 % sur écran Retina (jusqu'à 5120 × 3200 px) ; à mesurer en DA-04.
6. **Police embarquée** : ajout de fichiers de police au binaire (licence OFL), rendu à vérifier à 75 %.
7. **Tests** : environ 350 critères ; plusieurs lisent les couleurs ou mesurent des contrastes sur fond sombre ; les
   captures de référence sont sombres. À adapter et déclarer, sans abaisser un critère.
8. **Mesures sur Apple Silicon** : le cahier cite le Mac M1 ; la machine d'essai connue est un Mac Studio. À préciser.
9. **Coexistence avec l'apparence actuelle** : garder ou non l'apparence sombre (choix au § Arbitrages de DA-01).

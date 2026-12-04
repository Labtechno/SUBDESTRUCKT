# Q-DEFAUTS-4-DEC — défauts trouvés pendant les essais délégués du 4 décembre 2026

**Origine.** Essais faits par Claude dans Reason 14, sur le Mac du propriétaire, à sa demande (délégation du 3 déc. à
22 h 07, accord pour la prise en main de Reason le 4 déc. à 08 h 50). Version essayée : 0.5.0-b263380817, commit
`dfd10083`, confirmée dans le journal d'installation et dans DIAGNOSTICS. Projet vide, puis une copie du morceau d'essai
`INC22.reason` (l'original n'a pas été enregistré). Hôte à 88,2 kHz.

Lignes du tableau de suivi concernées : 38 (MM-3), 19 et 58 (MACROS), 59 (spectre).

## Q-4 — poignées de courbure (MM-3) hors du tracé après un point déplacé

**Constat (09 h 03).** Enveloppe WT, point de décroissance / sustain tiré à la souris : la décroissance et le sustain
suivent, mais les trois losanges de courbure restent à leur ancienne place, jusqu'à 40 px du tracé. Un réglage au bouton
les remettait en place.

**Cause.** L'éditeur ne replaçait les poignées que sur un changement de courbure ou de fenêtre. Pendant le geste, la
fenêtre est figée ; les réglages de temps et de niveau ne faisaient que redessiner.

**Correction** (`ui/ModEditors.cpp`). Tout changement de la forme (six réglages de temps et de niveau, LIN / EXP,
rythme, boucle) replace aussi les poignées, de même que la fin d'un geste.

**Critère.** MM3-04 reçoit un point (f), écrit à 09 h 05 après la correction. Pour les 5 enveloppes, avec des courbures
de 0,6, le point de décroissance / sustain est tiré de (+14, −16) px. Chaque poignée doit rester à ±2 px du tracé,
pendant le geste et après, et le point doit avoir bougé.
- **Vérifié en échec sans la correction** : 11 poignées hors du tracé sur 30, pire écart 40 px.
- **Avec la correction : PASS**, pire écart 0,48 px.

**Adaptation déclarée de SD-FOCUS.** Ce critère vérifie que rien ne bouge pendant un glisser ni juste après (WS-S02).
Avec la correction, il a échoué sur MODULATION, Amp Delay : les losanges suivent désormais le tracé quand un bouton le
change. Les losanges sont des repères posés sur le tracé, pas des éléments de la disposition. Ils sont donc retirés de la
comparaison de SD-FOCUS, et leur place est jugée par MM3-04 (c) et (f). Avant la correction, SD-FOCUS passait parce
que les losanges restaient figés, ce qui était précisément le défaut.

## Q-5 — MACROS : chiffre du nom caché par la poignée de glisser

**Constat.** PERFORMANCE, cadre MACROS : le nom « Macro 1 » à « Macro 4 » est posé sur toute la largeur du bouton. La
poignée de glisser (O-1c, 18 px, coin haut droit) couvre le chiffre.

**Critère MAC-NAME-01** (écrit à 09 h 09, avant le code). Fenêtre de 1440 × 900 et de 1920 × 1080, poignées visibles.
Pour chacune des quatre macros :
- (a) le cadre du nom ne touche pas la poignée ;
- (b) le nom par défaut, à la police du cadre, tient dans sa zone de texte (le cadre moins la bordure du libellé),
  sans être tassé ;
- (c) le nom reste au-dessus de son bouton : RJ-MAC-01 inchangé et PASS.

## Q-6 — petit spectre du MONITOR : graduations en dB superposées

**Constat.** PERFORMANCE, MONITOR, onglet SPECTRUM : la zone de tracé fait environ 25 px de haut. Les cinq graduations
(0, −20, −40, −60, −80 dB), hautes de 10 px chacune, tombent tous les 5 px et se recouvrent.

**Critère SPEC-DB-01** (écrit à 09 h 09, avant le code). Il porte sur le dessin à axe fixe du produit (Q-3). Le dessin
R1 du Component Lab n'est pas touché (plaques R1 identiques).
- (a) Pour toute hauteur de zone de 10 à 400 px, les cadres des graduations ne se chevauchent pas : au moins 1 px entre
  deux cadres.
- (b) Le pas des graduations est le plus fin des pas 20, 40 et 80 dB qui respecte (a). S'il n'y en a aucun, il n'y a
  pas de graduation ; les traits de la grille restent.
- (c) MONITOR de PERFORMANCE à 1440 × 900 et à 1920 × 1080 : aucun chevauchement.
- (d) Vue de 640 × 220 (celle de SPEC-AX-01) : les cinq graduations restent affichées.

## Script de compilation locale — tests du cœur lancés depuis le mauvais dossier

**Constat (08 h 15).** Sur le Mac du propriétaire, la compilation de `dfd10083` est refusée par la barrière : REG-ID en
échec. Le script compile les sources exportées du commit (`local-build/src-<commit>`), mais il lançait les tests du
cœur depuis le dossier courant. Ces tests lisent leurs références en chemin relatif (`tests/core/...`) : ils les
prenaient donc dans la copie de travail du propriétaire, qui était en retard. Les tests du wrapper, eux, étaient déjà
lancés depuis les sources exportées.

**Correction** (`tools/local-build/build_local_macos.sh`). Les tests du cœur sont lancés depuis les sources exportées,
comme la CI les lance depuis la racine du dépôt.

**Critère LB-14** (`tools/local-build/test_build_local.sh`, spécification `docs/V1-ARCH-G4.3-SPEC.md` §8). Le dossier
d'où les tests du cœur sont lancés doit être celui des sources exportées.
- Vérifié en échec avec l'ancien script : tests lancés depuis le dépôt.
- PASS avec la correction ; LB-01 à LB-13 inchangés et PASS.

La compilation réussie de 08 h 23 reste valable : après `git merge --ff-only`, la copie de travail ne différait du
commit compilé que par des commits de documentation du robot.

## Résultat des essais délégués (tableau de suivi, révision 15)

- **22 lignes passées à « Fait – validé »**, avec la mention « vérifié par Claude sur délégation le 4 déc. » : lignes
  16, 17, 20, 21, 23, 24, 25, 27, 34, 41 à 46, 48, 49, 51, 54 à 57.
- **INC-22 (ligne 34)**, vérifié sur une copie enregistrée puis rouverte (`INC22-copie-Claude.reason`, dossier `tests`
  du propriétaire). Ouverte puis fermée sans réglage, la copie ne déclenche aucune question ; un réglage changé, et
  Reason propose d'enregistrer. Un morceau enregistré avec l'état 4 est marqué modifié une fois, à son ouverture :
  c'est la mise à jour du format, attendue.
- **Restent au propriétaire :**
  - les écoutes : lignes 36, 37, 38 et 40 ;
  - Alt + glisser (ligne 52) : l'outil de Claude ne sait pas tenir une touche pendant un glisser ;
  - le cadre BALANCE à juger (lignes 18 et 47) ;
  - la durée du maintien de crête (ligne 14).
- **Ligne 53** : le cas du tableau ne se verra qu'à la mise en service de MATRIX.
- **MX-COST-01 (c)** : non mesurable dans Reason tant que MATRIX n'est pas en service dans la version installée.
  DIAGNOSTICS mesure le réseau FM de PERFORMANCE : 0,46 à 0,61 ms.

## Q-7 — enveloppe AMP modulée par des LFO : rien ne bouge dans l'éditeur (vidéo du propriétaire, 09 h 27)

**Constat du propriétaire.** Des LFO sont liés aux six boutons de l'enveloppe AMP, avec 12 liaisons au total ; les
anneaux sont visibles. Le tracé de l'éditeur d'enveloppe ne bouge pas.

**Lecture du code.** Le moteur applique les valeurs modulées à l'enveloppe, au rythme de la modulation (correction MM-3
acceptée le 4 déc.) ; le maintien suit sa valeur pendant la note tenue. L'éditeur, lui, ne dessine que les valeurs
réglées (Base). Aucun test ne couvrait la modulation des temps et du maintien : seule celle des courbures était
couverte (MM3-03).

**Critère ENV-MOD-01** (cœur, écrit à 09 h 31, avant le code du test). Note longue ; enveloppe AMP avec délai 0,05 s,
attaque 0,2 s, maintien 0,05 s, décroissance 0,3 s, sustain 0,5, relâchement 0,4 s ; LFO1 sinus à 1 Hz.
- (a) LFO1 lié à chacun des six réglages AMP, profondeur 0,5 : la sortie diffère de celle sans liaison.
- (b) Profondeur 0 : la sortie est identique, à l'échantillon près.
- (c) LFO1 lié au sustain : pendant la note tenue (0,7 à 1,45 s), le rapport entre la plus grande et la plus petite
  valeur efficace sur des fenêtres de 20 ms dépasse 1,2. Sans liaison, il reste sous 1,02.

**Première mesure en échec, déclarée (09 h 36).** Deux défauts venaient du critère, pas du moteur :
- (a) Amp Delay ne changeait rien : la note commençait au temps 0, quand LFO1 vaut 0. Le délai est lu au début de la
  note.
- (c) Sans liaison, le rapport valait 1,033 : sur 20 ms, la valeur efficace d'une note de 220 Hz varie déjà avec le
  timbre.

Le sustain modulé, lui, faisait bien varier le niveau (rapport 2312).

**Critère corrigé** (09 h 37) :
- note à 0,25 s, quand LFO1 est à son sommet ;
- fenêtres de 100 ms pendant la note tenue (0,95 à 1,7 s) ;
- sans liaison, rapport sous 1,05 ; (a), (b) et le seuil modulé (> 1,2) inchangés.

L'affichage de la modulation dans l'éditeur est une décision de présentation, posée au propriétaire.

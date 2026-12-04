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

**Décision du propriétaire (09 h 33).** « 2e courbe qui bouge » : la courbe réglée garde ses points à tirer ; une
deuxième courbe, fine et magenta, montre en direct l'enveloppe jouée, comme les repères BASE / EFF du plugin.

**Critère ENV-EFF-01** (wrapper, écrit à 09 h 35, avant le code). Page MODULATION, 1440 × 900, les cinq éditeurs. Les
valeurs Effective sont publiées dans la télémétrie, comme le moteur le fait.
- (a) **Sans modulation** : pas de deuxième courbe (aucun pixel de la couleur de modulation dans la zone du tracé).
- (b) **Avec des liaisons sur les réglages de l'enveloppe** (attaque, décroissance, sustain, relâchement, une
  courbure) : la deuxième courbe est dessinée. Elle est égale, en tout point, à la classe `Envelope` du moteur réglée
  avec les valeurs Effective, dans la même fenêtre. La courbe réglée, ses points et ses losanges sont inchangés.
- (c) **Valeurs Effective nouvelles** : la deuxième courbe les suit au rafraîchissement suivant.
- (d) **Au repos** (valeurs Effective constantes, 30 rafraîchissements) : aucun repeint demandé par la deuxième courbe.
- (e) **Affichage REACTIVE coupé** : pas de deuxième courbe (règle G-03a : le repère Effective n'existe qu'en REACTIVE).
- (f) MM3-04, RM-LAY-01, SD-FOCUS : inchangés et PASS.

## Q-8 — plusieurs anneaux sur un bouton : illisibles (vidéo du propriétaire, 09 h 27)

**Constat du propriétaire.** Avec plusieurs liaisons sur un même bouton, les anneaux sont trop proches. Il suggère un
petit espace entre le bouton et les anneaux, et entre les anneaux.

**Mesure de l'existant** (bouton Micro, le seul du produit) :
- arc de valeur jusqu'à arcR + 1,4 ;
- anneau k centré à arcR + 2 + 2,6 k, trait de 1,8 px : le premier anneau touche l'arc, et il ne reste que 0,8 px
  entre deux anneaux.

**Essai en image** (09 h 45). Bouton DEC de l'enveloppe AMP, 1 à 3 liaisons, quatre variantes : l'actuelle, A, B et C.

**Décision du propriétaire (09 h 50).**
- Variante **B**, la plus aérée : anneau k à arcR + 3,8 + 3,4 k, trait de 1,6 px, point de 2 px.
- **Nom sous le bouton**, au-dessus de la valeur ; **bouton remonté** dans sa case, pour que le nom ait sa place.

**Étendue.** Le produit n'utilise que des boutons Micro : tous changent, pour rester cohérents. Le dessin R1 du
laboratoire de composants (planches de référence, NEXUS gelé) ne change pas : le nouveau placement est une option de
la vue, allumée par les commandes du produit.

**Critère MO-RING-GAP-01** (écrit à 09 h 51, avant le code). Tous les boutons rotatifs du produit, sur toutes les
pages, à 1440 × 900, chacun avec trois liaisons.
- (a) **Espaces** (mesurés sur la géométrie dessinée) : au moins 1,5 px entre le bord extérieur de l'arc de valeur et
  le bord intérieur du premier anneau ; au moins 1,5 px entre deux anneaux voisins.
- (b) **Dans la case** : les trois anneaux, points compris, restent dans les bornes de la commande.
- (c) **Nom** : sous le bouton, au-dessus de la valeur ; son cadre ne coupe ni le disque du bouton ni le cadre de la
  valeur ; le texte tient dans son cadre, une ligne ou deux.
- (d) **Nom et anneaux** : au moins 1 px entre le cadre du nom et les anneaux et leurs points, pour chaque bouton,
  liaisons à leur course la plus grande. Cette clause ne tranche que l'existant : un échec y est rapporté au
  propriétaire, pas contourné.
- (e) Les critères existants des anneaux et des boutons (MO-RING-01, MO-RING-02, NEXUS, RK-KNOB-01) restent PASS. S'ils
  mesurent l'ancienne position du nom, l'adaptation est déclarée.
- (f) Les planches R1 du laboratoire sont identiques (chaîne R2-B1 et comparaison aux références).

**Réalisation.**
- `ui/r2/R2Painters` :
  - anneaux de la variante B ;
  - option de vue `labelBelow` : même taille de bouton, centre remonté au plus haut que permettent trois anneaux
    (1 px sous le bord, jamais plus bas qu'avant), nom sous le disque et au-dessus de la valeur ;
  - `nexusLabelArea`, `nexusKnobGeo` et `nexusRingOuter` donnent la même géométrie au dessin, à la prise à la souris
    et aux tests.
- `ui/Components` : les boutons Micro du produit allument l'option.
- `ui/PerformanceV2` : le nom modifiable des macros se pose sur la nouvelle sérigraphie, sous le bouton, sur toute la
  largeur. La poignée de glisser reste en haut à droite ; elle ne couvre plus le nom (Q-5).

**Première capture (10 h 00).** Avec trois liaisons, les bouts des anneaux traversent les noms longs (CUTOFF, DECAY,
OUT GAIN), en bas, de part et d'autre du nom. Couper les anneaux fausserait leur angle, qui est la valeur. Le nom est
donc dessiné après les anneaux, avec un contour sombre (couleur du carbone) quand des anneaux sont présents. Le nom
modifiable des macros garde son fond.

**Clause (d), déclarée.** Elle demandait au moins 1 px entre le nom et les anneaux ; elle n'est pas tenue.
- 149 noms sur 224, mesurés sur la largeur réelle du texte, sont traversés par un bout d'anneau quand trois liaisons
  vont au bout de leur course.
- Cet écart est rapporté au propriétaire avec la solution du contour, qui reste à valider sur image.
- La mesure qui reste bloquante : le contour du nom. Sur le bouton DEC avec trois liaisons, aucun pixel d'anneau à
  1 px ou moins d'un pixel du texte (268 pixels de texte, capture agrandie trois fois).

**Résultat** (10 h 10, Linux) : MO-RING-GAP-01 **PASS**.
- 224 boutons, sur toutes les pages ;
- (a) plus petit espace 1,60 px ;
- (b) 0 anneau hors de la commande ;
- (c) 0 nom sur le disque, sur la valeur ou coupé ;
- (d) 149 noms traversés, avec contour ; 0 pixel d'anneau contre le texte.

Premières mesures du test en échec, déclarées : la clause (d) a d'abord compté toute la largeur de la case, puis lu trop
peu de pixels de texte à l'échelle 1. C'étaient des erreurs de la mesure, corrigées avant le résultat.

**Demande du propriétaire (10 h 15)** : « remonter un peu plus le bouton pour équilibrer l'espace ».
- Le centre est remonté d'environ 3 px : le trait du troisième anneau vient au ras du bord de la case.
- Son point ne peut déborder qu'en haut de la course, de son rayon au plus (2 px). La clause (b) est précisée dans ce
  sens.
- Le nom remonte avec le bouton : de l'air apparaît au-dessus de la valeur.
- MO-RING-GAP-01 reste PASS : (a) 1,60 px ; (b) 0 ; (c) 0 ; (d) 149, avec contour.

**Adaptation déclarée de NX-GEOM.** Le bouton Micro du produit est comparé à la géométrie « nom sous le bouton »
(`nexusKnobAreaLines` avec `labelBelow`). XL et S restent comparés à l'ancienne. PASS.

**« +n » déplacé (10 h 50).** Avec le bouton remonté, le troisième anneau passe dans le coin haut droit, là où
s'affichait « +n » (plus de trois liaisons). MO-RING-01 (b) l'a détecté. Pour les boutons au nom dessous, « +n » est
désormais au bout de la ligne du nom, à droite, avec le même contour sombre (`nexusPlusArea`).

**Adaptation déclarée de MO-RING-01 (b).**
- La case du « +n » suit sa nouvelle place pour les boutons Micro du produit.
- La place d'un quatrième anneau est cherchée à un pas d'anneau au-delà du troisième (auparavant 3,4 px fixes).
- Le texte « +n » est exclu de ce balayage : ce n'est pas un quatrième anneau.

PASS.

## Essais délégués de la version 37cc01f (tableau de suivi, révision 19)

Installation vérifiée le 4 déc. à 10 h 56 : `installation verifiee : 0.5.0-b263381048 (37cc01f24af0…)`. Essais faits
par Claude dans Reason 14 vers 11 h, sur délégation du propriétaire, dans un projet sans titre non enregistré.

| Ligne | Essai | Résultat |
| --- | --- | --- |
| 19 et 58 (Q-5) | PERFORMANCE, cadre MACROS | « Macro 1 » à « Macro 4 » en entier sous le bouton, rien de caché par le bouton de glisser. Fait – validé |
| 59 (Q-6) | PERFORMANCE, MONITOR, SPECTRUM | deux graduations lisibles, 0 et −80 dB, sans chevauchement. Fait – validé |
| 60 (Q-7) | LFO1, LFO2 et ENV WT glissés sur DEC de l'enveloppe AMP (« Links 3 / 64 ») | 2e courbe magenta qui bouge d'une capture à l'autre ; la courbe réglée garde ses points ; pas de 2e courbe sur une enveloppe sans modulation. Fait – validé |
| 38 (Q-4) | point de fin de decay de l'enveloppe WT tiré (+14, −16) | DEC 1,06 s, SUS 0,81 ; les deux losanges restent sur la courbe. Reste l'écoute du propriétaire |
| 61 (Q-8) | 3 liaisons sur DEC (MODULATION et PERFORMANCE), 3 macros sur SUSTAIN | anneaux espacés, nom sous le bouton au-dessus de la valeur, aucun anneau sur le texte. Reste l'avis du propriétaire sur le contour sombre du nom |

Remarque : si la modulation allonge beaucoup le decay, la 2e courbe sort du cadre de l'éditeur (le cadre suit la
courbe réglée). **Décision du propriétaire (11 h 18)** : laisser tel quel, sans flèche au bord ; la 2e courbe est
indicative, aucune précision de réglage n'en dépend.

Limite de l'essai : les captures de l'outil sont réduites (environ 1 pixel d'écran sur 2). L'espace entre anneaux et
l'absence d'anneau sur le texte se voient à cette échelle ; le détail au pixel reste couvert par MO-RING-GAP-01.

## Chaîne « Component Lab » en échec depuis 37cc01f : VIS-01 et la décision Q-8

Constat (4 déc., vers 12 h 10, en lisant la CI de 3f1492b) : la chaîne R2-B1 Component Lab est **en échec depuis 37cc01f**
(runs 121 et 122). Je ne l'avais pas relevé au moment de Q-8 : la ligne 61 du tableau disait « CI en cours » sans
résultat ensuite. Les chaînes ARCH-G4 (build, tests, paquets) et R2-B2 étaient vertes.

Cause : VIS-01 compare chaque composant de production à la référence R1 historique. Les 9 cas de bouton NEXUS Micro sont
« DIFFERENTE » : la référence a le nom au-dessus du bouton, la production (Q-8, décision du propriétaire) l'a dessous
et le bouton remonté. La fenêtre de valeur est identique au pixel dans les 9 cas (planches d'écart du run 122, par
exemple `ecarts/vis01-01-op1.level-Micro-958-290.png`).

**Adaptation déclarée de VIS-01** (`lab/tools/vis01_compare.py`) : nouveau statut **ECART DECIDE**, liste fermée
(`DECIDED`), un seul cas : NEXUS Micro, décision Q-8, **à la condition que la fenêtre de valeur reste identique au
pixel**. Ce statut n'est jamais « conforme à R1 » ; il est listé dans le bilan avec sa planche d'écart. Tout autre écart
reste DIFFERENTE et fait échouer la chaîne. La nouvelle géométrie Micro est mesurée par NX-GEOM et MO-RING-GAP-01.
Relecture des résultats publiés du run 122 avec la nouvelle règle : 9 ECART DECIDE, 0 DIFFERENTE.

## Q-9 — tête de lecture des enveloppes (demande du propriétaire, 13 h 39)

Demande : « je veux une tête de lecture pour les enveloppes ». Choix du propriétaire (13 h 45, cases cochées) :
**point sur la courbe** ; **les 5 enveloppes** (AMP, WT, FM, AUX1, AUX2, page MODULATION du SOUND DESIGN) ; le point
suit **la courbe réglée** (bleue), même quand l'enveloppe est modulée.

Conception (choix de Claude, réversibles) :
- Le moteur publie, au dernier échantillon de chaque bloc, l'étape de chaque enveloppe (repos, délai, attaque,
  maintien, décroissance, sustain, relâchement) et le temps passé dans cette étape, ainsi que le tempo utilisé pour les
  enveloppes synchronisées. Lecture seule : aucun effet sur le son (même sortie au bit près).
- L'éditeur place le point à l'instant correspondant de la courbe réglée : début de l'étape sur la courbe + temps passé,
  borné à la fin de l'étape (une enveloppe modulée plus lente que la courbe réglée attend au bout du segment) ; en sustain,
  le point avance sur le palier et s'arrête au trait de note relâchée ; au repos, pas de point. Hauteur : la courbe
  réglée elle-même, à cet instant.
- REACTIVE DISPLAY coupé : pas de point (même règle que la 2e courbe). Repeint seulement si le point bouge.

**Critères (écrits le 2026-12-04 à 14 h 06, avant le code)** :
- **ENV-PLAY-01** (cœur) : enveloppe AMP et enveloppe WT, délai 0,1 s, attaque 0,2 s, maintien 0,1 s, décroissance
  0,3 s, sustain 0,5, relâchement 0,4 s, Linear ; note de 0 à 1,0 s, rendu de 2 s, blocs de 256 à 48 kHz : (a) étape
  publiée = étape attendue d'après les instants (0,1 / 0,3 / 0,4 / 0,55 / 1,0 / 1,2 s) dans tous les blocs à plus de
  2 blocs d'une frontière ; (b) temps publié = instant du bloc moins début de l'étape, à 2 blocs près ; (c) repos après
  1,2 s (+2 blocs) et avant la note ; (d) sortie audio identique au bit près à celle d'avant (télémétrie seule).
- **ENV-PLAY-02** (wrapper) : pour chacune des 5 enveloppes, télémétrie posée sur 7 états (repos, délai, attaque,
  maintien, décroissance, sustain, relâchement à mi-étape) : (a) aucun point au repos ; (b) point à moins de 1,5 px du
  tracé de la courbe réglée et à l'abscisse attendue (±1 px) ; (c) enveloppe modulée (2e courbe affichée, sustain
  modulé) : le point reste sur la courbe réglée ; (d) REACTIVE coupé : aucun point ; (e) télémétrie inchangée : aucun
  repeint au tick suivant.

**Verrou de `source/` (14 h 13, case « Oui, pour ça seul (Recommandé) »)** : levé pour la seule publication, en lecture
seule, de l'étape et du temps passé de chacune des 5 enveloppes (et du tempo des enveloppes synchronisées). T-08 passe en
classe A (`R2-TELEMETRY-FEASIBILITY.md`) ; TEL-INV et l'inventaire B2-06 suivent (3 lignes `ModEditors.cpp`). Le verrou
est remis après cette publication.

Réalisation (14 h 13 à 14 h 40) :
- `Envelope` (cœur) compte les échantillons passés dans l'étape courante (relance à chaque note et au relâchement) ;
  aucun effet sur le niveau. Le moteur publie `envStage[5]`, `envStageTime[5]` (secondes) et `envBpm` en fin de bloc.
- `TimeEnvelopeEditor::tick` place le point (instant de début de l'étape sur la courbe réglée + temps passé, borné à la
  fin de l'étape ; enveloppe synchronisée : temps converti en noires) ; `paint` dessine un point clair de 6 px avec un
  halo, au-dessus des points de réglage. Repeint seulement si le point bouge de plus de 0,25 px.
- **Précision déclarée de ENV-PLAY-01 (d)** : « sortie identique au bit près à celle d'avant » est mesurée par les
  rendus figés de la suite (ST-02 et oracles bit à bit), inchangés ; le test ne peut pas rendre la version d'avant dans
  le même binaire.
- ENV-PLAY-01 **PASS** (696 lectures hors frontières, 0 étape fausse, 0 temps hors 2 blocs, 0 repos faux). Premier essai
  en échec : erreur du test (réglages AMP pris par décalage d'indice, alors que l'ordre du registre de l'AMP diffère),
  corrigée avant le résultat.
- ENV-PLAY-02 **PASS** (5 éditeurs, 30 points à mi-étape : pire écart au tracé 0,19 px, en abscisse 0,00 px ; aucun
  point au repos ni en REACTIVE coupé ; enveloppe modulée : point sur la courbe réglée ; aucun repeint sans changement).
- Suites Linux : wrapper 307 critères, seul AUT-02 (connu) ; TEL-INV, ENV-EFF-01, MM3-04 PASS ; cœur 202 critères,
  échecs connus plus ST-02 (39/40, comme avant) et ZC-03, D2R-03 absent (environnement Linux, comme avant) ; clang 0
  nouvel avertissement ; INV-01 PASS.
- **Essai du propriétaire (version 2d560ea, 15 h 09)** : point clair qui glisse sur la courbe des enveloppes pendant la
  note, puis disparaît : « Oui, ça me va ». CI macOS de 2d560ea verte. Ligne 62 : Fait – validé. Verrou de `source/`
  remis (référence 2d560ea).

## Avis du propriétaire du 4 déc., 15 h 17 (cases cochées)

- Contour sombre du nom (Q-8, MO-RING-GAP-01 (d)) : **« Oui, ça me va »** ; ligne 61 validée.
- Maintien de crête de 1 s (ligne 14) : **« 1 s, c'est bien »**.
- Cadre BALANCE à un seul bouton (lignes 18 et 47) : **« Ça me va tel quel »**.

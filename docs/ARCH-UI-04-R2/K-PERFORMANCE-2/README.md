# ARCH-UI-04-R2-K — PERFORMANCE, deuxième passe (écrans et réglages)

Ouvert le 2026-12-02 vers 10 h 22 sur la case cochée par le propriétaire (« Ouvrir le lot (Recommandé) »), suivie de sa
demande « je veux une maquette ». Code de départ : `b9d0f8e` (lot R2-J, recetté sous macOS, essai en main non fait).
**Lot ouvert. Disposition validée le 2026-12-02 à 10 h 52 sur la maquette n° 8 (« Oui, on code ça »). Réalisation par
étapes, ci-dessous. État au 2026-12-02, 16 h 20 : étapes K-1 à K-7 réalisées sous Linux, nouvelle PERFORMANCE en service
dans le plugin, barrière PASS ; restent la recette macOS (dont GC-01 à cinq alternances) et l'essai en main dans Reason.**

Le lot R2-J reste ouvert : son essai en main est reporté par le propriétaire (« Je continue mes modifs »).

## Méthode

1. Maquette de disposition **dessinée hors du plugin**, à l'échelle 1440 × 900 (script Python, dossier `maquettes/`). Elle
   montre les zones, les tailles et le nombre de réglages. Ce n'est pas un rendu du plugin et elle porte cette mention.
2. Une fois la disposition validée : critères du lot enregistrés avant mesure, puis réalisation dans le plugin, captures
   du rendu réel, recette automatique, recette macOS, essai en main.
3. **Mesure ciblée du coût de dessin de PERFORMANCE avant de coder les écrans** (point à surveiller du lot R2-J : GS-02
   PERF-dynamique-total à 1,30, non concluant, cause non mesurée).

Écart déclaré : la mesure ciblée devait venir en premier ; la maquette est passée devant sur la demande du propriétaire.
Aucun code n'étant écrit, l'ordre « mesure avant le code » reste tenu.

## Décisions du propriétaire reprises par ce lot (prises le 2026-12-02, détail au README de R2-J)

| Sujet | Décision |
|---|---|
| SYMBIOTIC CORE | Réduit d'un tiers pour faire de la place. Mesure exacte non décidée ; les maquettes prennent le côté : 554 → 370 px à 1440 × 900 (hypothèse de travail, à confirmer) |
| Boutons | NEXUS Micro (64 × 74) partout dans PERFORMANCE (nouvel arbitrage du Design System R1, registre des décisions) |
| Réglages ajoutés | Filtres, enveloppe d'ampli, LFO, niveaux et accord ; puis accord des opérateurs FM, enveloppe complète, LFO complets |
| Écran de la wavetable | Le « prisme » : onde décomposée en harmoniques rangés en profondeur ; de face l'onde, de profil le spectre ; rotation à la souris |
| Carré XY | « Écran X-Y » d'oscilloscope : point de la position jouée, trace rémanente, réticule de réglage, grille aux cases de la banque |
| Écran FM | Onde de repère nette et son FM en nuage de traces ; pivot fixe et rotation à la souris ; « tambour » à 2 s par trace ; source du nuage (calculée ou mesurée) à décider sur maquette |

## Maquettes et réponses

| Date | Maquette | Réponse du propriétaire |
|---|---|---|
| 2026-12-02, vers 10 h 27 | [n° 1](maquettes/maquette-1-1440x900.png) : prisme et écran FM en grand (464 × 382), Core 370 px, MONITOR sous le Core, 32 réglages | **« Oui, avec des retouches »** : « Pas besoin que l'onde soit si grande, je propose de diminuer de moitié. Le réseau peut rester petit comme sur la maquette, ce qui nous donne de la place pour d'autres contrôles. » Cases cochées ensuite : prisme **« Moitié aussi (Recommandé) »** ; réglages à ajouter : **accord des opérateurs FM, enveloppe complète, LFO complets** |
| 2026-12-02, vers 10 h 33 | [n° 2](maquettes/maquette-2-1440x900.png) : écrans à mi-hauteur, troisième rangée (LFO 1 à 4 complets à gauche, opérateurs FM 1 à 4 à droite), enveloppe complète dans le bandeau, 52 réglages et 3 emplacements libres | **« Encore des retouches »** : « monitor est trop grand, je pense qu'on peut diminuer la hauteur de 1/3 » |
| 2026-12-02, vers 10 h 35 | [n° 3](maquettes/maquette-3-1440x900.png) : MONITOR de 212 à 141 px de haut ; bande libérée de 448 × 63 px, trop basse pour une rangée de boutons Micro (112 px avec le cadre). Trois usages proposés | **« Types de filtre (Recommandé) »** : trois sélecteurs à plat (type des filtres WT, FM, global) |
| 2026-12-02, vers 10 h 36 | [n° 4](maquettes/maquette-4-1440x900.png) : les trois sélecteurs de type de filtre sous le MONITOR (`flt.wt.type`, `flt.fm.type`, `flt.gl.type`) | **« Encore des retouches »**, puis : « j'ai du mal à comprendre le symbiotic core, et je trouve ça moche » |
| 2026-12-02, 10 h 36 à 10 h 45 environ | SYMBIOTIC CORE expliqué (X = `cross.fwd`, Y = `cross.rev`, Z = `cross.master`) ; constat dit au propriétaire : les formes dessinées dans le carré sont des anneaux décoratifs sans mesure (rendu d'attente « STATIC PREVIEW »). Deux refontes montrées en croquis : le « pont » (deux flèches entre WT et FM) et la « figure croisée » (écran X-Y tracé par les deux moteurs, calculé d'après les réglages) | **« La figure croisée »** ; écran aussi **glissable à la souris** pour régler WT→FM et FM→WT d'un geste (**« Oui, écran glissable (Recommandé) »**). Conséquences dites : remplace le rendu 3D du Core prévu en ARCH-UI-05 ; le critère « carré d'au moins 300 px » (CORE-04) devient sans objet |
| 2026-12-02 | [n° 5](maquettes/maquette-5-1440x900.png) : Core en figure croisée (écran 308 px) et trois boutons (WT→FM, FM→WT, CROSS LVL) ; rangée de 6 emplacements libérée | « il reste des emplacements de potards ou autres contrôles libres. Que me proposes-tu ? » |
| 2026-12-02 | [n° 6](maquettes/maquette-6-1440x900.png) : proposition pour les 9 emplacements : mouvement (`rnd.hold.rate`, `rnd.smooth.rate`, `chaos.rate`), distorsion globale 1 (`dst.gl1.type/mix/out`), côté FM `fm.fb_mode` et enveloppe du FM (à vérifier) | « dans wavetable position tone et fm network tone, il y a de l'espace en dessous des potards » |
| 2026-12-02 | [n° 7](maquettes/maquette-7-1440x900.png) : troisième rangée dans ces deux plaques (18 px pris aux écrans du haut : 194 → 176 px) : `wt.char` et distorsion WT 1 ; distorsion FM 1 ; **enveloppe du FM retirée** après vérification (source de modulation : sans effet tant qu'aucun lien ne l'utilise) ; 3 emplacements libres côté FM ; 72 réglages | « la couleur des potards mérite d'être plus vive » |
| 2026-12-02 | Quatre niveaux de couleur montrés en croquis (actuel, arc de valeur, arc et index colorés, bouton teinté). Dit : nouvel arbitrage du Design System R1 gelé, références visuelles du laboratoire à refaire | **« B · Arc de valeur »** : seul l'arc de valeur devient épais et prend la couleur de la zone |
| 2026-12-02, vers 10 h 50 | [n° 8](maquettes/maquette-8-1440x900.png) : boutons au niveau B | **« Oui, on code ça »** (10 h 52) : **disposition validée** |

Choix faits par moi dans la maquette n° 2 et signalés au propriétaire, **non confirmés** : accord fin de chaque opérateur
ajouté à côté du rapport ; bouton CHAR (`fm.char_master`) dans la plaque du réseau ; forme de LFO en sélecteur (paramètre
à choix). Mises en garde données : à 52 réglages la page est dense et ne tiendra pas entière à 960 × 640 (repli ou
défilement à étudier dans le plugin) ; PERFORMANCE reprend des réglages de SOUND DESIGN (mêmes paramètres, affichés deux
fois).

## Faits vérifiés dans le code avant de proposer

- Tailles validées du Design System : XL 132 × 150, S 84 × 96, Micro 64 × 74 (`ui/DesignTokens.h`).
- Tous les réglages des maquettes sont des paramètres existants (`flt.wt/fm/gl.cutoff` et `.res`, `amp.delay/attack/hold/
  decay/sustain/release/curve`, `lfo1..4.rate/shape/phase`, `wt.level/coarse/fine`, `op1..4.ratio/fine/level`,
  `fm.char_master`). Aucun paramètre nouveau ; registre des 703 StableID inchangé.
- Le FM n'a pas de niveau ni d'accord uniques : ils sont par opérateur.
- La banque active et ses harmoniques sont déjà lisibles par l'interface (`resolveBank`, `specMag`) : le prisme ne demande
  aucune ouverture de `plugin/` ni de `source/`.
- Le moteur ne publie pas le signal FM seul : un nuage FM mesuré demanderait la mission moteur.

## Composition validée (maquette n° 8, fenêtre 1440 × 900)

| Zone | Contenu |
|---|---|
| Gauche, haut | WAVETABLE // PRISM : écran du prisme (464 × 176 px) |
| Gauche, milieu | WAVETABLE // POSITION · TONE : écran X-Y (172 px de large) et 12 commandes : X, Y, WT Z, LEVEL ; COARSE, FINE, CUTOFF, RES ; WT CHAR, DST TYPE, DST MIX, DST GAIN (distorsion WT 1) |
| Gauche, bas | LFO 1 à 4 : RATE, SHAPE, PHASE pour chacun (12 commandes) |
| Centre, haut | SYMBIOTIC CORE : figure croisée (écran carré de 308 px, glissable) et WT→FM, FM→WT, CROSS LVL |
| Centre | MONITOR (141 px de haut), puis les trois types de filtre (WT, FM, global), puis MOVEMENT (S&H RATE, SMOOTH, CHAOS) et GLOBAL DISTORTION 1 (TYPE, MIX, GAIN) |
| Droite, haut | FM // WAVE : écran de l'onde FM (464 × 176 px) |
| Droite, milieu | FM // NETWORK · TONE : réseau (172 px de large) et 9 commandes : FM INDEX, FM FDBK, CUTOFF, RES ; FM CHAR, FB RESET ; DST TYPE, DST MIX, DST GAIN (distorsion FM 1) ; 3 emplacements laissés libres |
| Droite, bas | FM // OPERATORS 1 à 4 : RATIO, FINE, LVL pour chacun (12 commandes) |
| Bandeau | AMP ENVELOPE (DELAY, ATTACK, HOLD, DECAY, SUSTAIN, RELEASE, CURVE), GLOBAL FILTER (CUTOFF, RES), MACROS (4), BALANCE, OUTPUT |

72 commandes, toutes sur des paramètres existants. Boutons NEXUS Micro, arc de valeur épais dans la couleur de la zone.

## Étapes de réalisation

Chaque étape se termine par des captures du rendu réel montrées au propriétaire. Aucune étape n'est « finie » sans la
recette automatique ; le lot ne se clôt qu'après la recette macOS et l'essai en main.

| Étape | Contenu |
|---|---|
| K-1 | Mesure ciblée du coût de dessin : afficheurs actuels de PERFORMANCE et tracés du type des futurs écrans (avant tout code de production) |
| K-2 | Ossature : nouvelle disposition, boutons Micro à arc coloré, les 72 commandes liées, sélecteurs de type de filtre ; écrans actuels gardés à leur nouvelle place en attendant |
| K-3 | Écran X-Y (réticule, point, trace rémanente, grille de la banque) |
| K-4 | Prisme |
| K-5 | Écran de l'onde FM (repère, nuage, pivot, tambour) ; décision du propriétaire sur la source du nuage |
| K-6 | Figure croisée glissable |
| K-7 | Petites fenêtres, migration des tests existants, recette macOS, essai en main |

## K-1 : mesure ciblée du coût de dessin (faite le 2026-12-02 à 11 h 00, sous Linux, avant tout code de production)

Mesure d'information, sans critère jugé (`tests/wrapper/R2KTests.cpp`, résultats bruts :
[k01-draw-cost-linux.csv](k01/k01-draw-cost-linux.csv)). Médianes sur 120 à 200 répétitions, rendu logiciel de cette
machine. **Ces durées ne se comparent pas à celles de macOS** : la même mesure tourne dans la CI et sera lue là-bas.

| Élément | Taille | Médiane | p95 |
|---|---|---|---|
| PERFORMANCE entière, code `b9d0f8e`, note tenue | 1440 × 818 | 6,68 ms | 6,95 ms |
| Réseau FM, taille du lot R2-J | 422 × 412 | 0,34 ms | 0,41 ms |
| Réseau FM, taille d'avant R2-J | 256 × 250 | 0,17 ms | 0,20 ms |
| Réseau FM, taille de la maquette n° 8 | 172 × 238 | 0,13 ms | 0,16 ms |
| Afficheur XY du lot R2-J | 284 × 414 | 0,13 ms | 0,16 ms |
| MONITOR (oscilloscope) | 422 × 202 | 1,01 ms | 1,08 ms |
| Un bouton NEXUS S | 84 × 96 | 0,06 ms | 0,08 ms |
| Tracé du type « tambour FM » (22 traces et le repère) | 464 × 176 | 1,36 ms | 1,75 ms |
| Tracé du type « prisme » (12 harmoniques et la somme) | 464 × 176 | 0,63 ms | 0,93 ms |
| Tracé du type « figure croisée » | 308 × 308 | 0,27 ms | 0,31 ms |
| Tracé du type « écran X-Y » (trace de 110 segments) | 172 × 238 | 0,16 ms | 0,19 ms |

Lecture :

- Le réseau FM agrandi par R2-J coûte le double de l'ancien (0,34 contre 0,17 ms), mais l'écart est de 0,17 ms : sous
  Linux, **il n'explique pas à lui seul** la hausse d'un quart relevée sous macOS (GS-02, run 102). La cause de cette
  hausse reste **non établie** ; la lecture de la même mesure sous macOS est nécessaire avant de conclure.
- L'oscilloscope du MONITOR est l'afficheur le plus cher de la page actuelle (1,0 ms).
- Le **tambour FM** serait l'élément le plus cher de la nouvelle page : 1,4 ms par image, à redessiner environ 30 fois par
  seconde tant qu'il tourne, soit environ 40 ms de dessin par seconde sur cette machine. C'est supportable, mais c'est un
  coût permanent : il doit être mesuré sous macOS et s'arrêter en REACTIVE OFF (RK-FM-01, RK-COST-01).
- Le prisme, la figure croisée et l'écran X-Y sont peu coûteux et ne se redessinent que sur changement.
- 72 boutons à 0,06 ms : environ 4,3 ms quand toute la page est redessinée (ouverture, redimensionnement), rien au repos.

### K-1 sous macOS (lu le 2026-12-02 à 11 h 53)

Source : journal du passage ARCH-G4 run 233 (commit `5429156`, machine virtuelle macOS de GitHub, rendu CoreGraphics),
lignes « K-1 ». Le passage des preuves (run 103), qui dépose le fichier CSV, a été **annulé côté GitHub au bout de
15 minutes, sans étape ni journal** ; il est relancé. Les deux autres passages (ARCH-G4 run 233, laboratoire run 86) sont
en succès : le rendu R1 du laboratoire n'a pas changé.

| Élément | Taille | Médiane macOS | p95 macOS | Médiane Linux |
|---|---|---|---|---|
| PERFORMANCE entière, code `b9d0f8e`, note tenue | 1440 × 818 | 18,5 ms | 30,2 ms | 6,7 ms |
| Réseau FM, taille du lot R2-J | 422 × 412 | 0,20 ms | 1,28 ms | 0,34 ms |
| Réseau FM, taille d'avant R2-J | 256 × 250 | 0,14 ms | 0,17 ms | 0,17 ms |
| Réseau FM, taille de la maquette n° 8 | 172 × 238 | 0,11 ms | 0,46 ms | 0,13 ms |
| Afficheur XY du lot R2-J | 284 × 414 | 0,04 ms | 0,10 ms | 0,13 ms |
| **MONITOR (oscilloscope)** | 422 × 202 | **3,68 ms** | 5,75 ms | 1,01 ms |
| Un bouton NEXUS S | 84 × 96 | 0,10 ms | 0,32 ms | 0,06 ms |
| **Tracé du type « tambour FM »** | 464 × 176 | **3,35 ms** | 5,83 ms | 1,36 ms |
| Tracé du type « prisme » | 464 × 176 | 2,67 ms | 3,35 ms | 0,63 ms |
| Tracé du type « figure croisée » | 308 × 308 | 0,51 ms | 1,07 ms | 0,27 ms |
| Tracé du type « écran X-Y » | 172 × 238 | 0,20 ms | 0,24 ms | 0,16 ms |

Lecture (une seule exécution, machine virtuelle : ordres de grandeur, pas des valeurs certifiées) :

- Sous macOS, ce qui coûte, ce sont les **courbes longues tracées à chaque image** : l'oscilloscope (3,7 ms) pèse bien
  plus que le réseau FM (0,2 ms). Le réseau agrandi par R2-J n'est donc **pas** la cause de la hausse relevée au run 102.
  Piste restante, **non prouvée** : l'oscilloscope du MONITOR, plus large depuis R2-J (422 px). Dans la composition R2-K
  il est moins haut (141 px de plaque), ce qui devrait réduire son coût ; à mesurer.
- Le **tambour FM** coûterait autant que l'oscilloscope : 3,3 ms par image sur cette machine. À 30 images par seconde,
  les deux ensemble occuperaient environ 7 ms sur les 33 ms d'une image. C'est tenable, mais cela double à peu près le
  coût permanent de la page en mouvement.
- Mesures prévues à l'étape K-5 pour alléger le tambour sans changer ce que voit le propriétaire : moins de traces
  (une douzaine au lieu de 22), cadence de 20 images par seconde (suffisante pour une trace qui s'efface en 2 s), partie
  fixe (repère, grille) gardée en image. Le résultat sera mesuré de la même façon, puis jugé par RK-FM-01 et RK-COST-01.
- Le prisme coûte 2,7 ms, mais seulement quand la banque, la position ou l'angle change.

## K-2 : ossature (première version, 2026-12-02 à 11 h 17, sous Linux)

Rendu réel : [1440 × 900](k02/r2k-performance-1440x900.png), [1920 × 1200](k02/r2k-performance-1920x1200.png).

Ce qui est fait : la nouvelle vue (`ui/PerformanceV2.cpp`) avec sa disposition, les boutons NEXUS Micro à arc de valeur
vif, les 72 commandes liées à leurs paramètres, les trois sélecteurs de type de filtre, l'afficheur XY pilotable et le
réseau FM à leur nouvelle place, le MONITOR. Les écrans du prisme, de l'onde FM et de la figure croisée sont des
emplacements annoncés (« step K-4 », « K-5 », « K-6 »), sans donnée simulée.

**La nouvelle vue n'est pas en service.** Le plugin livré garde la vue PERFORMANCE du lot R2-J : `MainEditor::
usePerformanceV2()` n'est appelée que par les captures du lot. La bascule se fera à l'étape K-7, avec la migration des
tests. Conséquence : la barrière automatique ne juge pas encore la nouvelle vue (293 critères, 292 PASS, 1 FAIL connu,
inchangés) ; les critères RK-* restent à mesurer.

Écarts par rapport à la maquette n° 8, déclarés :

- Les deux écrans du haut font **158 px** de haut à 1440 × 900 (176 sur la maquette) : la maquette comptait 4 px de moins
  par rangée de boutons que le gabarit réel (cellule de 74 px, écart de 8 px, bandeau de 22 px).
- L'écran de la figure croisée fait 304 px de côté (308 sur la maquette).
- CURVE (enveloppe d'ampli) est un paramètre à choix : c'est un sélecteur, pas un bouton tournant.
- Sélecteurs compacts (forme des LFO, types de distorsion, FB RESET, CURVE) : **composant nouveau** (« MicroChoice », cellule
  de 64 × 74, liste au clic), dessiné sur la maquette mais absent du Design System R1 ; à valider par le propriétaire sur
  capture, puis au laboratoire.
- FM FDBK, quand la porteuse n'a pas d'auto-boucle : cellule grisée avec la raison en infobulle (« no self-loop on the
  carrier »), au lieu d'un trou. Ce texte avait été retiré en R2-J faute d'emplacement.
- Les sélecteurs de type de filtre font 139 px de large (gabarit Micro existant : 140 px).
- Arc de valeur vif : option du peintre NEXUS, désactivée par défaut ; le rendu R1 du reste du plugin et du laboratoire
  ne change pas.

Ajout du 2026-12-02, 11 h 24 : les réglages qu'un type de filtre ou de distorsion n'utilise pas sont marqués inactifs
(hachures et mention INACTIVE du Design System, raison en infobulle), d'après les règles de SOUND DESIGN
(`filterParamsFor`, `destructionParamsFor`). Constat : avec le préréglage Init, où tous les types sont sur OFF, 12 des 72
commandes sont inactives ; en cellule Micro, la mention INACTIVE est serrée contre le libellé. À montrer au propriétaire.

### K-2 mesuré (2026-12-02 à 12 h 30, sous Linux)

Quatre critères de l'ossature sont mesurés sur la nouvelle vue montée dans l'éditeur réel
(`tests/wrapper/R2KTests.cpp`, `testR2KSkeleton`) :

| Critère | Résultat | Mesure retenue |
|---|---|---|
| RK-LAY-02 | PASS | 1440 × 900, 1920 × 1200 et 2560 × 1440 : 60 boutons tournants, tous NEXUS Micro d'au moins 64 × 74 px ; 0 libellé ou valeur coupé ; 42 titres de plaque, 0 coupé |
| RK-CTL-01 | PASS | 72 commandes liées (71 sur le patch initial, où FM FDBK n'a pas de cible) ; les 70 paramètres de la table présents une fois ; 2 commandes FM contextuelles ; pour chacune des 72 : un geste hôte, même valeur à la commande, au pont et chez l'hôte, un Undo qui rend la valeur ; noms hôtes et identifiants identiques à ceux d'un processeur sans éditeur |
| RK-KNOB-01 | PASS (partie AUTO) | arc à 100 % : 5,3 px d'épaisseur ; teinte à 0,003 de celle de la zone ; longueur à 25, 50, 75 % : écart maximal 0,016 ; aucun pixel changé hors de l'anneau de l'arc entre le rendu R1 et le rendu vif ; repère Effective : 98 % au moins de ses pixels francs du rendu R1 ; les 60 boutons de la vue portent l'arc vif. **La planche du laboratoire reste à faire.** |
| RK-FLT-01 | PASS | trois sélecteurs présents ; même nombre d'options que le registre ; mêmes noms que le sélecteur réel de SOUND DESIGN ; aucun nom coupé ; chaque option règle le paramètre ; CUTOFF et RES : 30 cas, 0 écart à la règle de SOUND DESIGN (`filterParamsFor`, la fonction que SOUND DESIGN utilise) |

Wrapper : 298 critères, 297 PASS, 1 FAIL connu (AUT-02), barrière PASS. `source/` et `plugin/` inchangés.

**RK-LAY-01 n'est pas mesuré.** Il demande qu'aucun emplacement vide ne soit dessiné, et la vue montre encore trois écrans
annoncés (prisme, onde FM, figure croisée). Il sera mesuré après l'étape K-6, pas avant.

**Première mesure en échec sur les quatre critères (déclaration).** Trois défauts étaient dans le produit, et sont
corrigés ; les autres étaient dans le banc d'essai. Aucune clause n'a été abaissée.

Défauts du produit trouvés par la mesure :

1. *Disponibilité de CUTOFF et RES en retard* (RK-FLT-01, 15 écarts sur 30). La règle n'était relue que tous les
   15 rafraîchissements : après un changement de type, les boutons gardaient l'ancien marquage pendant une demi-seconde
   environ. Correction : la règle est réappliquée dès que l'un des six types change (`applyTypeRules`).
2. *Repère Effective moins visible* (RK-KNOB-01). L'arc vif s'épaississait des deux côtés et mordait sur l'anneau
   Effective, dessiné juste au-dehors : le repère ne gardait que 80 % de ses pixels francs. Correction : l'arc vif
   s'épaissit **vers l'intérieur seulement** ; son bord extérieur est celui du rendu R1. Le rendu R1 (arc non vif) est
   inchangé au calcul près : le décalage vaut zéro.
3. *Noms d'option coupés dans le sélecteur compact* (RK-LAY-02 : DST TYPE et FB RESET). Les noms validés de la
   nomenclature (« Y2 ENV SHAPER », 68 px ; « CONTINUOUS », 57 px) ne tenaient pas dans 52 px. Correction : le cadre prend
   toute la cellule (62 px) et l'option s'écrit sur une ligne, sinon sur deux lignes coupées à l'espace : c'est la règle
   du Design System pour les libellés (`fittedText`). Aucun nom nouveau n'a été inventé.

Défauts du banc d'essai :

- FM FDBK n'apparaît qu'à la relecture d'état de la vue : le banc attend maintenant 16 rafraîchissements après avoir
  ajouté l'auto-boucle (chemin du produit) ;
- les deux commandes FM contextuelles étaient cherchées sous un mauvais préfixe d'identifiant (`fm.op…depth`) ;
- l'épaisseur et la longueur de l'arc étaient mesurées sur tous les pixels changés, index du bouton compris : elles le sont
  maintenant dans l'anneau de l'arc, repéré dans le secteur du haut où l'index ne passe pas.

**Précision apportée à RK-KNOB-01 après une première mesure (écart de méthode, déclaré).** « Le repère Effective reste
distinct de la base » n'avait pas de mesure définie à l'enregistrement. La première tentative comparait les teintes : elle
était fausse pour la zone MOD, dont la couleur est celle du repère Effective depuis le Design System R1. Définition
retenue, plus exigeante sur ce que le lot change : le repère est présent (4 pixels francs au moins) et il garde au moins
90 % des pixels francs qu'il a sur le rendu R1, au-dessus et au-dessous de la base, dans les cinq zones. C'est cette
définition qui a révélé le défaut n° 2.

Autres précisions : RK-LAY-02 est aussi mesuré à 2560 × 1440 (« et au-delà ») ; un titre de plaque est jugé non coupé
quand sa largeur tient dans le bandeau que dessine `Plate::paint`.

Écarts ajoutés par rapport à la maquette n° 8 : cadre du sélecteur compact de 62 px (58 avant), option sur deux lignes
quand il le faut.

### Passage des preuves macOS, run 103 relancé (lu le 2026-12-02 à 12 h 30)

Le passage relancé est en succès sur le commit `5429156` (ossature K-2, nouvelle vue hors service) : wrapper 293 critères,
292 PASS, 1 FAIL connu, **barrière PASS**. Le fichier `k01-draw-cost.csv` est versé
(`B2-PRODUCTION-INTEGRATION/PB/runs/macos/run103.2-5429156/`) ; ses valeurs sont du même ordre que celles lues au journal
du run 233 (vue entière 17,3 ms ; oscilloscope du MONITOR 2,9 ms ; tracé du type tambour 3,2 ms ; réseau FM 0,17 ms).

Campagne GC-01 de ce passage (2 exécutions de la référence puis 2 du code courant, machine virtuelle, **non
certifiante**), lue en entier :

- **GS-01 : ÉCHEC au texte de campagne**, sur une série : ENG-2 à 100 %, rapport 1,89 (référence 8,12 et 7,48 ms ; courant
  14,47 et 15,02 ms), classée « dépassement reproductible » ; 11 autres séries non concluantes.
- **GS-05 : ÉCHEC**, surcoût mémoire de l'éditeur 1,27 pour un seuil de 1,25.
- GS-02 (PERFORMANCE dynamique) : 1,24, dans le seuil (1,30 au passage 102).

Lecture, sans conclusion au-delà des faits. Ces deux points sont les **réserves connues** des lots précédents, pas des
nouveautés : ENG-2 à 100 % valait 1,69 (run 100), 1,53 (run 101), 1,61 (run 102), chaque fois « non concluant » parce que
les exécutions se dispersaient ; ici les deux exécutions sont proches, donc la série passe en « reproductible ». GS-05
valait 1,22 à 1,27 depuis le run 96. ENG-2 est une vue d'ENGINEERING, que ce lot ne touche pas, et la nouvelle PERFORMANCE
n'était pas en service dans ce commit. Rien ne permet de dire que le lot R2-K en est la cause ; rien ne permet non plus
de dire que la réserve est levée. Elle reste ouverte et sera relue à la campagne de cinq alternances de l'étape K-7.

Reste pour finir K-2 : libellés validés (nomenclature) des nouvelles occurrences, accessibilité au clavier de l'ensemble,
renommage des macros à vérifier, planche du laboratoire pour l'arc vif et le sélecteur compact, RK-LAY-01 après K-6.

### Passage des preuves macOS, run 104 (lu le 2026-12-02 à 12 h 48)

Commit `838cc61` (K-2 mesuré et K-3). Wrapper sous macOS : 298 critères, 297 PASS, 1 FAIL connu, **barrière PASS** ; les
cinq critères RK-LAY-02, RK-CTL-01, RK-KNOB-01, RK-FLT-01 et RK-XY-01 passent donc aussi sous macOS. Laboratoire (run 87) :
succès, le rendu R1 de référence n'a pas changé.

Campagne GC-01 (2 exécutions de chaque, machine virtuelle, non certifiante), lue en entier : **GS-01 ÉCHEC au texte de
campagne**, sur une série, ENG-8 à 100 % : rapport 1,70 (référence 7,87 et 8,81 ms ; courant 14,16 et 14,18 ms) ; 7 séries
non concluantes. GS-05 : 1,21, dans le seuil. Au passage précédent, la série en dépassement était ENG-2 à
100 % ; celle-ci est ENG-8. Les deux sont des vues d'ENGINEERING, que ce lot ne touche pas. Même lecture qu'au run 103 :
réserve connue d'ENGINEERING (rapport de 1,4 à 2,0 depuis le run 95), ni levée ni aggravée de façon démontrée. **Deux
passages de suite la classent « reproductible », sur deux séries différentes** : c'est un point à instruire à part (coût
de dessin d'ENGINEERING face à la référence), à signaler au propriétaire. GS-02 (PERFORMANCE en service, celle du lot
R2-J) : 1,42, non concluant (1,24 au run 103, 1,30 au run 102).

## K-3 : écran X-Y (2026-12-02 à 12 h 10, sous Linux)

Rendu réel : [l'écran agrandi](k03/ecran-xy-agrandi.png), [1440 × 900](k03/r2k-performance-1440x900.png),
[1920 × 1200](k03/r2k-performance-1920x1200.png). La capture utilise la banque `factory:harmonic` (16 formes × 4 tables)
et deux LFO lents sur X et Y ; la courbe visible est faite des positions réellement publiées par le moteur. Depuis la
mesure de K-2, la capture choisit aussi un filtre WT et trois distorsions, pour montrer des réglages actifs et un nom de
type sur deux lignes.

Ce qui est fait (`XyScope`, dans `ui/Monitors.h/.cpp`, monté dans la nouvelle vue) :

- le **réticule** est le réglage (WT X, WT Y) ; il se glisse, Maj pour un pas dix fois plus fin, double-clic pour les
  valeurs par défaut ; un geste hôte par paramètre ;
- le **point** est la position jouée (valeur Effective publiée par le moteur) ;
- la **trace** garde 3 secondes de positions lues, sans interpolation ni position inventée, et s'efface avec l'âge ;
- la **grille** est celle de la banque chargée ;
- aucun repeint quand rien ne bouge ; ni trace ni point en REACTIVE OFF.

**Prémisse corrigée dans RK-XY-01 (déclaration).** Le critère enregistré à 10 h 52 disait « nx + 1 et ny + 1 lignes ».
C'est faux pour ce moteur : les formes et les tables sont **sur les lignes** (X = 0 est la première forme, X = 1 la
dernière), pas dans les cases ; l'afficheur XY existant trace déjà nx et ny lignes. La clause est donc « nx lignes
verticales et ny lignes horizontales ». La correction a été faite dans le test avant sa première mesure, mais elle
n'est écrite ici qu'après : c'est un écart de méthode, déclaré. La correction ne rend pas le critère plus facile, elle le
rend juste : avec « nx + 1 », l'écran aurait montré des positions que la banque ne contient pas.

**Deux mesures en échec avant la mesure retenue (déclaration).** RK-XY-01 a d'abord échoué deux fois, sur les clauses
« trace » et « repos ». Cause trouvée par une trace de diagnostic : le banc d'essai injectait son horloge après un premier
rafraîchissement daté par l'horloge du système ; ce premier point, daté dans une autre base de temps, n'expirait jamais.
La position, elle, était bien immobile et la matrice de modulation bien vide : le produit n'était pas en faute sur ce
point. Deux corrections, aucune clause abaissée :

- produit : changer d'horloge vide la trace (`XyScope::setClock`), des dates de deux horloges ne se comparant pas ;
- test : toutes les positions publiées au moment d'un rafraîchissement sont notées depuis l'horloge injectée, et la
  taille de la trace est relevée avant la phase REACTIVE OFF (elle était imprimée trop tard).

Mesure retenue (Linux) : RK-XY-01 PASS — glisser 1, Maj fin 1, double-clic 1, grille 3 banques sur 3 (1 × 1, 16 × 1,
16 × 4), trace 61 positions sur 63 lectures, 0 position étrangère aux lectures, point = dernière position publiée, durée
≤ 3000 ms, 0 repeint sur 30 rafraîchissements au repos, trace restante 1, REACTIVE OFF sans trace ni point et 0 repeint
sur 20, aucun geste ouvert au masquage ni à la fermeture. Wrapper : 294 critères, 293 PASS, 1 FAIL connu (AUT-02),
barrière PASS. `source/` et `plugin/` inchangés. La vue reste hors service (bascule à l'étape K-7).

À dire au propriétaire : sur l'écran, **les lignes** sont les formes et les tables de la banque, pas les cases.

## K-4 : écran prisme (2026-12-02 à 12 h 48, sous Linux)

Rendu réel : [le prisme sous trois angles](k04/prisme-3-angles.png) (de face, à l'ouverture, de profil),
[1440 × 900](k04/r2k-performance-1440x900.png), [1920 × 1200](k04/r2k-performance-1920x1200.png).

Ce qui est fait (`ui/PerfScreens.h/.cpp`, monté dans la nouvelle vue) :

- la **forme d'onde à la position jouée** (trait épais, couleur WT) et ses **16 premières harmoniques** (traits fins),
  chacune tracée comme une vraie sinusoïde, à l'amplitude et à la phase que la banque stocke (`specMag`, `specPhase`) ;
- entre deux formes, la combinaison suit **la règle du moteur** (bord Clamp, Wrap ou Mirror ; fondu Linear, Stepped ou
  Spectral), recopiée de `Engine::spectralUpdate` ; le moteur n'est pas modifié ;
- **de face**, les harmoniques se superposent à la forme ; **de profil**, chaque harmonique devient une barre : c'est le
  spectre ;
- rotation en glissant la souris à l'horizontale, de −90° à +90°, 0,6° par pixel ; double-clic : de face ; ouverture à
  30° comme sur la maquette. L'angle est un état d'affichage : aucun paramètre, aucun geste hôte, rien dans le preset ;
- en REACTIVE, la position est celle que le moteur publie (jouée) ; en REACTIVE OFF, c'est le réglage ; le pied de
  l'écran le dit (« played position » ou « set position ») ;
- repeint seulement si la banque, la position, un mode ou l'angle change.

Ce que l'écran ne montre pas, pour ne pas le lui faire dire : WT Z (décision du propriétaire), la limitation de bande
que le moteur applique selon la hauteur de la note, et les harmoniques au-delà de la 16ᵉ. Le prisme montre le contenu
de la banque à la position, pas le son en sortie.

Écarts par rapport à la maquette n° 8, déclarés : 16 harmoniques (12 dessinées sur la maquette ; la décision disait
« 16 à 24 ») ; une harmonique d'amplitude nulle n'est pas tracée ; pied d'écran raccourci. Les couleurs sont celles de la
maquette au premier rendu (harmoniques ambre) ; l'ambre étant la couleur de la zone FM, la question a été posée au
propriétaire (voir ci-dessous).

### Choix du propriétaire du 2026-12-02 (réponses lues à 13 h 05, appliqués)

Questions posées avec un aperçu ([trois couleurs](k04/prisme-couleurs-proposees.png), recolorées à partir de la capture
réelle). Réponses du propriétaire, telles qu'il les a écrites :

| Question | Options proposées | Réponse |
|---|---|---|
| Couleur des harmoniques du prisme | B blanc (recommandé), A orange, C vert WT | « Pourquoi pas une déclinaisons du vert wt » |
| Marquage d'un bouton inutilisé (CUTOFF quand le filtre est sur OFF) | hachures seules (recommandé), hachures et mot INACTIVE, juste grisé | « Capuchon du bouton rouge seulement » |

Mise en œuvre ([rendu réel](k04/choix-appliques.png)) :

- **Prisme** : harmoniques dans des teintes du vert WT, claires pour la première, plus profondes et un peu plus bleues vers
  la seizième ; la forme reste le vert WT plein et le trait épais.
- **Bouton inutilisé** : le dessus du bouton devient rouge ; ni hachures ni mot ; le libellé garde sa couleur normale ; la
  raison reste dans l'infobulle. Option du peintre NEXUS (`inactiveRedCap`), active dans la nouvelle PERFORMANCE seulement ;
  le reste du plugin et le laboratoire gardent le marquage R1. Le bouton reste réglable, comme avant.

**Écart au Design System, déclaré.** `ui/DesignTokens.h` réserve le rouge « aux alertes et à Panic uniquement ». Le
capuchon rouge l'utilise pour un état qui n'est pas une alerte. C'est la décision explicite du propriétaire ; elle est
appliquée telle quelle et inscrite ici comme écart. Conséquence possible à surveiller à l'essai en main : le rouge de
PANIC et celui d'un bouton inutilisé se ressemblent. Questions encore ouvertes sur ce point : faut-il le même capuchon
dans SOUND DESIGN, et pour les sélecteurs compacts ? (non tranché, rien changé).

Vérification : contrôle clang sans erreur ni avertissement ; wrapper 299 critères, 298 PASS, 1 FAIL connu, barrière
PASS ; laboratoire construit ; `source/` et `plugin/` inchangés.

**Critère RK-PRISM-01 : PASS**, après une première mesure en échec sur une clause (déclaration). Mesure retenue : 6 formes
exactes de 3 banques ; amplitudes affichées contre `specMag` : 0 écart au-delà de 1 % ; forme de face contre les
échantillons stockés : 0 écart ; chaque sinusoïde tracée, projetée sur la forme stockée complète, redonne son amplitude
(la phase tracée est donc la bonne) : 0 écart ; rotation : ouverture 30°, +50 px = 60°, butée 90° (une barre par
harmonique), double-clic 0° ; 0 geste et 0 changement de paramètre ; repeints au repos 0, 0 et 0 ; 4 après un changement
de position, 1 après un changement de banque, 1 après un changement d'angle ; REACTIVE OFF : réglage montré, 0 repeint
au repos.

- *Clause en échec à la première mesure* : la position 5/15 d'une banque de 16 formes n'était pas reconnue comme « forme
  exacte ». Défaut du produit : le seuil demandait une égalité à 1e-9, qu'une position publiée en simple précision
  n'atteint pas. Seuil porté à 1e-4 (bien en dessous de ce qui se voit). Le test n'a pas changé.
- *Autre échec révélé par la suite* : TEL-INV (lot B2-06). L'écran lit deux valeurs publiées par le moteur (position X
  et Y) qui n'étaient pas à l'inventaire de télémétrie. Deux lignes ajoutées à `B2-06-TELEMETRY-INVENTORY.csv`, et la
  description des deux lignes de l'écran X-Y complétée. La règle « toute lecture est inventoriée » a joué son rôle.

Wrapper : 299 critères, 298 PASS, 1 FAIL connu (AUT-02), barrière PASS. `source/` et `plugin/` inchangés. Laboratoire :
se construit. Coût de dessin de l'écran réel : à mesurer et publier à l'étape K-7 (RK-COST-01) ; le tracé d'essai de K-1
donnait 2,4 ms sous macOS.

**Limite connue de l'écran X-Y, constatée en écrivant le prisme (déclaration).** La grille de l'écran X-Y, comme celle
de l'afficheur XY existant, suppose le mode de bord Clamp (formes sur les lignes, de 0 à 1). En mode Wrap, le moteur
place les formes autrement (n divisions, retour à la première). La grille est alors fausse. Défaut ancien, non corrigé
ici ; à traiter avant la fin du lot.

## Mission moteur M-K5 : publier le signal FM et le signal WT (ouverte le 2026-12-02 à 13 h 07)

**Décision du propriétaire.** Question posée : « L'écran onde FM (et la figure croisée) ont besoin du signal FM seul. Le
moteur ne le publie pas aujourd'hui. Quelle source ? » Options : « Calculé, aperçu (Recommandé) », « Mesuré par le
moteur — Exact, mais il faut lever le verrou du moteur (source/) pour une petite mission dédiée », « Sortie finale
mesurée ». Réponse cochée : **« Mesuré par le moteur »**. Le verrou de `source/` est donc levé, **pour cette mission
seulement** ; la plage et le registre des paramètres restent gelés ; `plugin/` reste inchangé.

**Périmètre, écrit avant tout code.** Le moteur publie, par la télémétrie existante :

1. deux captures de lecture, comme l'oscilloscope du MONITOR : le signal du moteur FM (somme mono des sorties FM du
   réseau) et le signal du moteur WT, **à la sortie du réseau, avant l'enveloppe d'ampli, les filtres et les
   distorsions** ;
2. la fréquence de la note jouée (pour replier les périodes en nuage) ;
3. ces captures ne sont écrites que si un écran les demande (drapeau posé par l'interface) : aucun coût quand l'écran
   est masqué, fermé ou en REACTIVE OFF.

Rien d'autre ne change : ni le son, ni les paramètres, ni l'état sauvegardé, ni l'ordre des calculs.

**Critères (enregistrés avant toute mesure).**

| Critère | Contenu | Type |
|---|---|---|
| RK-ENG-01 | Sortie audio **identique au bit près** avec et sans captures demandées, sur au moins 6 patchs (dont FM avec auto-boucle, échanges CROSS, morph spectral, distorsions) ; suites existantes du cœur et du wrapper inchangées (mêmes résultats qu'avant la mission) | AUTO |
| RK-ENG-02 | Les captures sont les bons signaux : patch FM d'une seule porteuse sinus sans modulation → capture FM = sinusoïde à la fréquence de la porteuse, à 0,5 % près en fréquence ; capture WT = forme stockée jouée ; fréquence publiée = fréquence de la note ; captures vides quand rien n'est demandé | AUTO |
| RK-ENG-03 | Aucune allocation ni verrou dans le thread audio (RealtimeSanitizer, G-18rt, en CI) ; surcoût mesuré du moteur avec captures demandées publié (information) | AUTO et mesure |
| RK-ENG-04 | Inventaire de télémétrie à jour (TEL-INV) ; la référence du verrou de `source/` est mise à jour au registre après la mission | AUTO et document |

### Mission M-K5 réalisée (2026-12-02 à 13 h 45, sous Linux)

Changement du moteur, en entier (16 lignes ajoutées, aucune modifiée ni retirée) :

- `source/engine/Telemetry.h` : deux anneaux `fmScope` et `wtScope`, la fréquence `noteHz`, le drapeau
  `netScopeWanted` ;
- `source/engine/Engine.h` : un booléen `netScopeOn_` ;
- `source/engine/Engine.cpp` : le drapeau lu une fois par bloc hôte ; dans `tick()`, juste après le calcul du réseau,
  deux écritures dans les anneaux si le drapeau est posé ; `noteHz` publié en fin de bloc.

Résultats (Linux) :

| Critère | Résultat | Mesure |
|---|---|---|
| RK-ENG-01 | PASS | 9 patchs (7 d'usine, morph spectral avec distorsions et filtre, CROSS au maximum) : sortie gauche et droite identiques au bit près avec et sans captures demandées |
| RK-ENG-02 | PASS | porteuse sinus seule, note 69 : capture FM à 440,00 Hz (0,5 % admis), crête 1,000, écart à une sinusoïde 0,0000 ; capture WT à 439,97 Hz, écart à la forme stockée lue par le moteur 0,0007 (0,02 admis) ; fréquence publiée 440,00 Hz ; sans demande : rien d'écrit |
| RK-ENG-03 | PASS (partie locale) | 0 allocation pendant `process` avec captures, 9 patchs ; RealtimeSanitizer (G-18rt) : en CI. Information : rendu de 1 s, médiane de 7, 22,93 ms sans captures, 19,19 ms avec (rapport 0,84) : le bruit de la machine dépasse l'effet, le surcoût n'est pas mesurable ainsi ; il sera relu dans la campagne GC-01 (séries ENG et PERF) |
| RK-ENG-04 | PASS | TEL-INV PASS (49 champs, 76 lectures, 76 lignes d'inventaire) ; catalogue T-31 à T-34 ajouté à `R2-TELEMETRY-FEASIBILITY.md` |

Suites complètes sous Linux : cœur 186 critères, mêmes résultats qu'avant la mission (les 8 échecs connus, plus ST-02 et
ZC-03 et l'absence de D2R-03, propres à Linux et déjà constatés au lot R2-I) ; wrapper 300 critères, 299 PASS, 1 FAIL
connu. La barrière locale qui inclut le cœur refuse sous Linux pour ces trois raisons connues ; le juge est le passage
macOS (40 / 40 attendu pour ST-02, comme au lot R2-I).

**Précisions de méthode (déclarées).**

- Les deux anneaux étaient d'abord déclarés sur une même ligne ; le relevé automatique de TEL-INV ne reconnaît qu'un
  anneau par ligne et ne voyait donc pas `fmScope`. Déclarés sur deux lignes : le relevé les voit. Changement de forme
  seulement.
- TEL-INV exige qu'une mesure nomme son point de prélèvement, et ne connaissait que « final output » et « last block ».
  Ajout d'un troisième point reconnu, « network output » : le vocabulaire du test est étendu, la règle n'est pas
  assouplie (une mesure sans point de prélèvement échoue toujours).
- Le signal WT (T-32) est publié mais pas encore lu par l'interface : il servira à la figure croisée (K-6).

**Nouvelle référence du verrou de `source/`** : le commit de cette mission (inscrite au registre après l'envoi). La
règle redevient : `source/` identique à cette référence, sauf décision explicite du propriétaire.

### Passages CI du commit de la mission (`14392b2`, lus le 2026-12-02 à 14 h 06)

- **Preuves macOS, run 106** : wrapper 300 critères, 299 PASS, 1 FAIL connu, **barrière PASS** (RK-FM-01 compris).
  Campagne GC-01 (2 exécutions de chaque, VM, non certifiante) : **GS-01 ÉCHEC au texte de campagne, sur trois séries
  d'ENGINEERING** classées « reproductibles » : ENG-2 à 75 % (2,22), ENG-2 à 100 % (1,73), ENG-8 à 100 % (1,58). GS-02
  (PERFORMANCE en service) 1,37, dans le seuil ; GS-05 1,25, non concluant. Le moteur modifié n'entre pas dans ces
  séries (coût de dessin de l'interface, captures non demandées hors de la nouvelle vue). Troisième passage de suite avec
  des séries d'ENGINEERING en dépassement « reproductible » : **point ouvert à instruire à part, signalé au
  propriétaire**, hors du périmètre de R2-K.
- **Preuves macOS, run 105** (commit `df15e9e`, K-4) : barrière **REFUS** sur RI-COL-05 (lot R2-I, colonnes de SOUND
  DESIGN) : largeurs finales atteintes en 171 ms pour 160 ms admis, clause en temps réel sur la machine virtuelle,
  observée par attente active de 2 ms. Le commit ne touche pas SOUND DESIGN ; au passage suivant (run 106), RI-COL-05 est
  PASS. Lecture : sensibilité au temps de la VM d'une clause « sans marge » ; échec non reproduit, à surveiller ; le
  critère n'est pas modifié.
- **ARCH-G4, run 236** : construction, tests du cœur et du wrapper, barrière, paquets, pluginval : en succès. **Le job
  RealtimeSanitizer (G-18rt) est en échec**, mais la suite est allée au bout sans violation : la garde de la CI cherche le
  mot « RealtimeSanitizer » dans le journal, et le message de mon critère RK-ENG-03 contenait ce mot. **Erreur de ma
  part, déclarée** : un texte de test a déclenché la garde. Mot retiré du message ; G-18rt sera relu au passage suivant.
  Sous macOS : ST-02 et ZC-03 ne sont pas en échec (seuls les échecs connus) ; RK-ENG-01, 02, 03 PASS.
- **Passage suivant, commit `e52d4cb` (lu à 14 h 27)** : ARCH-G4 run en succès complet, **G-18rt PASS** (RealtimeSanitizer,
  0 violation dans `Engine::process` sur toute la suite du cœur, mission M-K5 comprise) ; preuves macOS run 107 :
  barrière PASS ; GC-01 : aucun dépassement reproductible (18 séries non concluantes). **Mission M-K5 close** :
  RK-ENG-01 à 04 PASS sous Linux et macOS. Nouvelle référence du verrou de `source/` : `14392b2` (inscrite au registre).

## K-5 : écran de l'onde FM (2026-12-02 à 13 h 45, sous Linux)

Rendu réel : [l'écran agrandi](k05/ecran-onde-fm-agrandi.png), [1440 × 900](k05/r2k-performance-1440x900.png),
[1920 × 1200](k05/r2k-performance-1920x1200.png). La capture utilise le patch initial avec le modulateur OP2 désaccordé de
9 cents, pour que le nuage bouge d'une fenêtre à l'autre.

Ce qui est fait (`FmWaveScreen`, `ui/PerfScreens.h/.cpp`) :

- **le nuage est mesuré** : signal du moteur FM à la sortie du réseau (mission M-K5), découpé en fenêtres de deux
  périodes de la note, toutes calées sur la note (même départ de période) ; une trace nouvelle toutes les 167 ms, soit
  12 visibles ;
- **tambour** : chaque trace naît de face, bascule vers l'arrière autour de l'axe du temps et s'efface en **2 s** ;
  20 images par seconde tant qu'il tourne ;
- **repère** fixe, de face : une sinusoïde à la hauteur de la note jouée (trait clair) ;
- **pivot** à la souris (−80° à +80°, ouverture 25°), double-clic : de face ; aucun paramètre touché ;
- le pied d'écran dit ce qui est montré (« measured FM engine, network output », la fréquence, ou « no note », ou
  « OFF ») ;
- **aucune capture demandée au moteur** quand l'écran est masqué, l'espace quitté, l'éditeur masqué ou fermé, ou en
  REACTIVE OFF ; sans note, le nuage s'éteint en 2 s puis plus aucun repeint.

Ce que l'écran ne montre pas : l'effet de l'enveloppe d'ampli, des filtres et des distorsions (le prélèvement est avant
eux), ni les variations plus lentes que 2 s. L'échelle verticale suit la plus forte valeur du nuage, au moins 1.

**Critère RK-FM-01 : PASS** à la première mesure. Capture demandée à l'affichage ; mention « measured » ; porteuse sinus
seule : 12 traces en régime, écart à deux périodes de sinusoïde 0,0001, écart entre traces 0,0001 (calage exact) ; durée de
vie d'une trace 2005 ms (2000 ± 10 %), opacité décroissante ; 22,9 images par seconde (pas de 5,3 ms du banc d'essai) ;
pivot 25° puis 45° après 40 px, double-clic 0°, 0 geste et 0 changement de paramètre ; REACTIVE OFF : arrêté, capture
coupée, 0 repeint sur 40 ; sans note : éteint, 0 repeint sur 60 ; espace quitté : capture coupée, rétablie au retour ;
éditeur fermé : capture coupée.

Écarts par rapport aux décisions, déclarés : 12 traces et 20 images par seconde comme prévu ; couleurs : nuage dans la
couleur de la zone FM, repère en blanc (l'image d'oscilloscope du propriétaire avait un repère vert et un nuage jaune) ;
prélèvement avant l'enveloppe et les filtres.

## K-6 : figure croisée (ouverte le 2026-12-02 à 13 h 51)

**Deux clauses de RK-CORE-01 remplacées avant toute mesure, sur décision du propriétaire.**

1. Source : réponse « Mesuré par le moteur » à la question sur la source de l'onde FM, dont le texte nommait aussi la
   figure croisée. La figure est donc tracée avec les signaux mesurés de la mission M-K5 (WT à l'horizontale, FM à la
   verticale), et non calculée d'après les réglages. La clause « la mention calculé est affichée » devient « la mention
   measured est affichée ».
2. Courbe « sans échange » : question posée, « La courbe pointillée « sans échange » ne peut pas être mesurée. Que
   fait-on ? », options « Pas de pointillé (Recommandé) », « Pointillé calculé », « Figure au moment du réglage ».
   Réponse cochée : **« Pas de pointillé »**. La clause « la courbe sans échange est tracée » devient « aucune courbe sans
   échange ».

Ces remplacements suivent des décisions du propriétaire ; ils ne rendent pas le critère plus facile : la figure doit
maintenant être prouvée faite des signaux mesurés.

### K-6 réalisée (2026-12-02 à 14 h 03, sous Linux)

Rendu réel : [la figure agrandie](k06/figure-croisee-agrandie.png), [1440 × 900](k06/r2k-performance-1440x900.png),
[1920 × 1200](k06/r2k-performance-1920x1200.png), [1180 × 760](k06/r2k-performance-1180x760.png) (petites fenêtres :
étape K-7, non jugées ici).

Ce qui est fait (`CrossFigure`, `ui/PerfScreens.h/.cpp`) :

- la courbe X-Y des **deux moteurs mesurés** : signal WT à l'horizontale, signal FM à la verticale, couples publiés au
  même indice d'échantillon (mission M-K5), fenêtre de deux périodes de la note ; une fenêtre nouvelle toutes les
  100 ms, les 5 précédentes s'estompent (traîne) ;
- **glisser** : à l'horizontale CROSS WT>FM, à la verticale CROSS FM>WT, un geste hôte chacun ; Maj : dix fois plus
  fin ; double-clic : valeurs par défaut ; le réglage est marqué par un petit réticule (0 à 1 sur le cadre) ;
- les trois boutons WT>FM, FM>WT, CROSS LVL à côté, comme sur la maquette ;
- pas de courbe « sans échange » (décision du propriétaire) ; plus d'anneaux décoratifs ni de mention « STATIC PREVIEW » ;
- capture demandée au moteur seulement écran affiché et REACTIVE ; la demande est **partagée** avec l'écran de l'onde FM
  (le drapeau du moteur reste posé tant qu'un des deux écrans la tient) ; aucun repeint au repos.

**Critère RK-CORE-01 : PASS** (clauses remplacées comme ci-dessus). Glisser 1, Maj fin 1, double-clic 1 ; boutons 3 / 3 ;
6 fenêtres, 1446 points ; dernière fenêtre : 0 point absent des anneaux (chaque point est un couple WT, FM réellement
publié au même indice) ; mention « measured » ; aucun ancien afficheur à anneaux dans la vue ; au repos 0 repeint sur 60 ;
REACTIVE OFF : vide, capture coupée, 0 repeint sur 30 ; masquage : geste refermé et capture coupée ; fermeture : idem.

Première mesure : critère PASS, mais deux écarts du banc ou de l'inventaire, corrigés et déclarés :

- le nombre de fenêtres était imprimé après que la traîne s'était vidée (« 0 fenêtres » dans le message alors que le
  jugement, fait plus tôt, portait sur 6) : relevé déplacé au moment du jugement ;
- TEL-INV : la lecture du signal WT par la figure n'était pas inventoriée ; ligne ajoutée (T-32).

La clause « aucune courbe sans échange » est vérifiée par lecture du code (aucun tracé de référence dans `CrossFigure::
paint`), pas par une mesure sur l'image.

Wrapper : 301 critères, 300 PASS, 1 FAIL connu (AUT-02), barrière PASS ; laboratoire construit ; contrôle clang sans
erreur ; `plugin/` inchangé. Les quatre écrans de la maquette n° 8 sont faits ; la vue n'est toujours pas en service
(bascule à l'étape K-7).

## K-7 : petites fenêtres, mise en service, recette (ouverte le 2026-12-02 à 14 h 12)

**Règle des petites fenêtres, écrite avant toute mesure de RK-LAY-03.** Question posée au propriétaire : « Nouvelle
PERFORMANCE dans une petite fenêtre du plugin (plus petite que 1440 × 820) : que doit-elle faire ? » ; options
« Défilement (Recommandé) », « Réduction automatique », « Fenêtre plus grande imposée ». Réponse cochée :
**« Défilement »**.

Règle retenue : sous la taille minimale de la vue (1440 × 818 logiques), la nouvelle PERFORMANCE garde sa disposition et
la taille de toutes ses commandes ; la zone de la vue défile (horizontalement et verticalement selon le besoin). Mesure
de RK-LAY-03 à 960 × 640 et 1180 × 760 : chaque commande et chaque écran est atteignable en faisant défiler, entièrement
visible pour une position de défilement au moins, sans chevauchement ; aucune commande coupée par le bord de la vue. À
1440 × 900 et au-delà, aucun défilement (RK-LAY-01). Le minimum de la fenêtre du plugin reste 960 × 640.

**Mesure d'impact de la mise en service (expérience locale, non conservée, 14 h 14).** La nouvelle vue mise à la place de
l'ancienne dans l'éditeur, la suite du wrapper donne 301 critères dont **61 en échec** (60 nouveaux, plus AUT-02 connu).
Classement provisoire, à confirmer critère par critère avant toute modification :

- *tests écrits pour l'ancienne disposition* (parties nommées, carré du SYMBIOTIC CORE, PLASMA, plaques d'R2-C et
  R2-J) : LAY-GEOM, WS-P01, WS-P02, WS-P04, WS-P05, WS-P06, WS-P09, WS-P13, WS-P15, CORE-03 à CORE-07, CORE-09 à
  CORE-13, CORE-11, EC-13, EC-25, EC19-FIX, PLAS-Z, PLAS-G, PB-02a, PB-02b, PB-02c, PB-02e, UI04-CORE, UI04-OPS,
  UI04-ALIAS, UI04-UNDO, BAR-01, BAR-R1, BAR-AUTO, INS-DOCK, RJ-LAY-01 à 03, RJ-MON-01, RJ-XY-01, RJ-MAC-01, RJ-STATE-01,
  RI-NET-02, RI-INSP-02, MOUNT-REL, INT-08, INT-08-R, AX-02 : à migrer vers la nouvelle vue, ou à retirer quand un
  critère RK-* les remplace (clauses remplacées déclarées) ;
- *défauts possibles du produit, à instruire* : **RG-REST** (l'écran X-Y redessine à chaque rafraîchissement pendant
  que sa trace s'efface, 30 fois sur 30 au repos), RG-OFF, ROB-ASYNC, AX-03, AX-MENU et NX-08 (accessibilité au clavier
  et focus, liés en partie à l'absence de PLASMA), TEL-SRC et TEL-CD (sources des afficheurs, mention STATIC PREVIEW
  attendue), P1-APPLY, B204-APPLY et COV-R1 (nomenclature et couverture R1 des nouvelles occurrences).

Ce travail est l'essentiel de K-7. Il se fait critère par critère, sans abaisser de critère ; chaque clause remplacée
est déclarée ici avant d'être mesurée.

**Méthode retenue pour K-7 (14 h 26).** Les bancs d'essai sont d'abord adaptés pour monter la nouvelle vue
(`usePerformanceV2()`), la vue en service restant celle de R2-J : la branche reste verte à chaque envoi. La bascule
(`MainEditor`, une ligne) se fait en dernier, quand la suite passe avec la nouvelle vue.

**Premier défaut du produit corrigé (RG-REST).** L'écran X-Y redessinait à chaque rafraîchissement tant que sa trace
s'effaçait, même position immobile (30 repeints sur 30 dans le contexte PERF-SCOPE de RG-REST, vue en service). Correction :
dès que la position lue ne bouge plus, la trace se réduit au point en un seul repeint, puis plus aucun. Avec la vue en
service (expérience locale), RG-REST passe : 16 contextes sur 16. RK-XY-01 reste PASS.

**Plan par critère** (traitement prévu ; « retrait » = critère qui jugeait un composant de l'ancienne vue disparu, retiré
avec son remplaçant nommé et sa justification dans `K-RETIRED-CRITERIA.csv`, à écrire avant la bascule) :

| Fichier | Critères | Traitement prévu |
|---|---|---|
| R2CTests | BAR-01, BAR-R1, BAR-AUTO, WS-P13, WS-P15, EC-25, INS-DOCK, MOUNT-REL, AX-02, INT-08, INT-08-R | adapter le banc (plus de sonde de l'ancienne vue exigée) ; critères conservés tels quels |
| R2CTests | LAY-GEOM, WS-P01, WS-P02, WS-P04, WS-P05, WS-P06, WS-P09, CORE-03 à CORE-07, CORE-09, CORE-10, CORE-12, CORE-13, EC-13 | retrait ; remplaçants : RK-LAY-01 à 03, RK-CORE-01, RK-XY-01 ; **non couverts par la nouvelle vue, à traiter** : clavier de la figure croisée (CORE-09), saisie numérique des axes (CORE-10 ; les boutons WT>FM, FM>WT l'offrent), repère Effective du Core (CORE-12) |
| GestureTests, PlasmaTests | CORE-11, PB-02a/b/c/e, PLAS-Z, EC19-FIX, PLAS-G | même règle ; PLASMA n'existe plus dans PERFORMANCE : vérifier s'il reste ailleurs avant de retirer |
| R2JTests | RJ-LAY-01 à 03, RJ-MON-01, RJ-XY-01, RJ-MAC-01, RJ-STATE-01 | RJ-MON-01, RJ-MAC-01, RJ-STATE-01 : adapter (MONITOR, macros et état existent dans la nouvelle vue) ; les autres : retrait (RK-LAY-*, RK-XY-01) |
| Ui04Tests | UI04-ALIAS, UI04-UNDO, UI04-CORE, UI04-OPS | adapter : les mêmes règles valent pour la figure croisée et les boutons |
| R2FTests, R2GTests, R2ITests | ROB-ASYNC, RG-OFF, RI-NET-02, RI-INSP-02 | adapter (VALUE FIELD, afficheurs nouveaux, réseau réduit) |
| B204Tests, CoverageTests | P1-APPLY, B204-APPLY, COV-R1 | nomenclature des nouvelles occurrences et dénominateurs de couverture (fichier K, comme pour R2-J) |
| B205Tests, B206Tests | AX-03, AX-MENU, NX-08, TEL-SRC, TEL-CD | accessibilité clavier des nouveaux composants (sélecteur compact, écrans) ; sources des nouveaux écrans |

Restent ensuite : RK-LAY-01 et RK-LAY-03 (mesure), RK-COST-01 (coût de chaque écran), passage macOS et campagne GC-01 à
cinq alternances, essai en main dans Reason par le propriétaire.

**Avancement de K-7.**

- 14 h 32 : banc R2-C séparé en « éditeur présent » et « sonde de l'ancienne vue présente ». Avec la nouvelle vue en service
  (expérience locale), BAR-01, BAR-R1, BAR-AUTO, WS-P13, WS-P15, EC-25 et MOUNT-REL passent sans autre changement :
  7 critères conservés tels quels. Vue de R2-J toujours en service : barrière PASS.
- 14 h 44 : sonde commune des parties nommées (`PerfParts`, `ui/Views.h`) implémentée par les deux vues ; la nouvelle vue ne
  nomme que des composants qui existent. Banc R2-J branché dessus ; RJ-MON-01 séparé du test de disposition de R2-J (il
  en partageait la boucle). Avec la nouvelle vue en service (expérience locale) : **RJ-MON-01 et RJ-MAC-01 PASS**,
  RJ-STATE-01 PASS ; RJ-LAY-01 à 03 et RJ-XY-01 jugent l'ancienne disposition (retrait prévu). Vue de R2-J toujours en
  service : barrière PASS. Reste : 57 critères à migrer ou retirer (sur 60).
- 15 h 16 : **la figure croisée devient le pad du SYMBIOTIC CORE** (interface `CorePad` : un déplacement complet = une
  transaction pour cross.fwd et cross.rev ; titre accessible « Symbiotic Core: X = cross.fwd, Y = cross.rev ») et dessine
  maintenant un **losange Effective** quand cross.fwd ou cross.rev est modulé (même règle que les boutons ; manque de
  K-6 constaté par RG-OFF, corrigé) ; **repères critiques** (OD-06) posés dans la nouvelle vue sur les mêmes commandes
  que R2-J (WT X, WT Y, WT Z, CROSS LVL, M1 à M4) et sur les libellés d'axe de la figure (12 px logiques). Avec la nouvelle
  vue en service (expérience locale) : UI04-UNDO, UI04-CORE, UI04-OPS, UI04-ALIAS, RG-OFF, TEL-SRC, TEL-CD, ROB-ASYNC,
  INT-08, INT-08-R, PB-02a/b/c/e et CORE-11 passent ; RK-* toujours PASS. Reste : 34 critères (sur 60).

  Clauses précisées ou remplacées, déclarées (aucune n'abaisse l'exigence) :
  - UI04-CORE : « au moins 4 commandes numériques » (propre à la disposition de R2-J : trois boutons et des champs) devient
    « au moins une commande numérique par paramètre du Core (cross.fwd, cross.rev, cross.master), toutes cohérentes » ;
  - UI04-ALIAS : les écrans pilotables (pad du Core, écran X-Y) comptent comme commandes de leurs paramètres ; contrôle
    explicite dans PERFORMANCE : la commande règle la valeur, l'écran affiche la même ;
  - RG-OFF : l'écran X-Y et l'onde FM de la nouvelle vue entrent dans le relevé (point joué, tambour) ;
  - TEL-SRC : l'écran X-Y de la nouvelle vue vaut afficheur XY ; les sources du prisme, de l'onde FM et de la figure sont
    relevées (non vides) ; TEL-CD : le contrôle des primitives CRT couvre aussi `ui/PerfScreens.cpp` ; CD-04 « Core STATIC
    PREVIEW avec infobulle illustrative » devient, pour la nouvelle vue, « Core mesuré, dit dans son pied et son
    infobulle, sans le mot illustrative » ;
  - ROB-ASYNC : le cas VALUE FIELD est sans objet quand aucun VALUE FIELD n'existe dans le produit (vérifié dans les trois
    espaces) ;
  - INT-08 : la nouvelle vue n'a qu'une disposition ; ses 42 configurations sont toutes jugées, défilement compris (la vue
    de R2-J excluait les configurations à défilement).
- 15 h 32 : **réseau FM, étiquettes des liaisons (RI-NET-02, lot R2-I).** Avec la nouvelle vue, le réseau de la maquette n° 8
  (zone de contenu 140 × 168 px à 1440 × 900) laissait 24 liaisons sans étiquette sur 112 (patch initial et 10 topologies
  d'usine). Deux changements :
  1. *produit, pose des étiquettes* (`computeNetworkLayout`) : la pose de R2-I est gardée quand elle étiquette tout ;
     sinon, la meilleure de quatre variantes (forme courte « 2→1 », « WT→1 » quand la forme longue n'a pas de place ;
     deux positions de plus le long de la liaison). Résultat : 4 liaisons sans étiquette sur 112 ;
  2. *disposition, décision du propriétaire* : question posée avec [deux captures réelles](k07/reseau-maquette-et-variante.png)
     (« Réseau FM : quelle version garder ? »), options « Droite, réseau élargi (Recommandé) » et « Gauche, comme la
     maquette ». Réponse cochée : **« Droite, réseau élargi »** : les 9 réglages de la plaque FM // NETWORK · TONE passent
     sur 3 colonnes (FM INDEX, FM FDBK, FM CHAR ; CUTOFF, RES, FB RESET ; DST TYPE, DST MIX, DST GAIN), ce qui supprime les
     trois cases vides, et le réseau gagne une colonne. Résultat : **RI-NET-02 PASS, 0 liaison sans étiquette sur 112**
     (aussi 0 sur 56 à 960 × 640) ; RI-NET-01 et RI-NET-03 PASS ; RK-LAY-02 et RK-CTL-01 toujours PASS.

  Clause précisée, déclarée : RI-NET-01 contrôlait que le texte d'une étiquette est la forme longue ; la forme courte
  (mêmes noms de nœuds, sans « OP », sans espaces) est admise. La question des trois emplacements libres de la plaque FM
  est close : il n'y en a plus.
- 15 h 42 : **ordre de tabulation** de la nouvelle vue (produit) : colonne WAVETABLE, colonne centrale, colonne FM, puis le
  bandeau ; dans chaque plaque, rangée par rangée. AX-02 écrit cet ordre dans le test (il n'est pas relu du produit) :
  **AX-02 PASS**, 672 commandes parcourues dans l'ordre, 0 écart (Tab et Maj + Tab, 4 situations). **INS-DOCK PASS** :
  Inspector ancré dans les 24 fenêtres, aucune commande recouverte, toutes atteignables. Avec la nouvelle vue en service :
  plus que 31 critères en échec, tous prévus au plan (famille PLASMA, nomenclature et couverture, anciennes dispositions).

  Clauses remplacées, déclarées (décision du propriétaire « Défilement ») : INS-DOCK « aucun défilement » et « plan XY d'au
  moins 300 px » ne s'appliquent plus à la nouvelle vue ; ses autres clauses sont gardées. **RI-INSP-02** (R2-I : « à 960 ×
  640, PERFORMANCE tient sans défilement ») est remplacé par RK-LAY-03 (tout atteignable en faisant défiler) ; la taille
  d'ouverture du plugin reste 1440 × 900, sans défilement.
- 15 h 49 : **sélecteur compact accessible** (produit) : mêmes touches que SYNAPTIC TRACK (flèches, Début, Fin, Suppr =
  défaut, Entrée ou Espace = liste), liste par Maj + F10 comme au clic droit, focus pris au clic, rôle d'accessibilité
  « liste déroulante » avec l'option affichée pour valeur. AX-03, AX-MENU et NX-08 jugent maintenant la famille MICRO
  CHOICE ; la famille PLASMA est jugée tant qu'une occurrence existe dans le produit (elle n'existait que dans la
  PERFORMANCE de R2-J) et déclarée absente sinon. Avec la nouvelle vue en service : **AX-03, AX-MENU, NX-08 PASS**
  (MICRO CHOICE 4 / 4 touches, focus visible à 100 et 150 %). Reste : PLAS-Z, EC19-FIX, PLAS-G (PLASMA absent du produit :
  retrait), nomenclature et couverture, anciennes dispositions.
- 15 h 53 : **libellés de la nouvelle page.** Le tableau des libellés de la nouvelle PERFORMANCE a été envoyé au
  propriétaire ; réponse cochée (lue avant 15 h 54, heure d'écriture du statut dans le fichier) : **« Ceux de la nouvelle
  page »**. Appliqué : 66 occurrences ajoutées à la nomenclature (`K-LABEL-ADDITIONS.csv` : 54 NEXUS Micro, 9 MICRO
  CHOICE, 3 SYNAPTIC ; 9 en priorité P1, 57 en P2), validées par cette réponse ; 10 occurrences retirées
  (`K-RETIRED-OCCURRENCES.csv` : les deux PLASMA du Core ; les NEXUS S de BALANCE, OUT GAIN, WT→FM et FM→WT ; les axes X et Y
  du Core ; la mention STATIC PREVIEW ; le titre court NETWORK). Table des libellés
  régénérée (`tools/gen_ui_labels.py` : 2 282 occurrences ; `--check` identique octet pour octet). Les totaux attendus de
  LBL-TABLE, P1-APPLY et B204-APPLY augmentent des seules additions déclarées (2 214 + 2 + 66 ; P1 : 324 + 2 + 9) ; la
  liste des occurrences retirées est lue dans les fichiers de R2-J et de R2-K.
- 16 h 01 : **couverture R1 republiée** (`K-COVERAGE-DENOMINATORS.csv`, « avant » = clôture de R2-J) : NEXUS 2 892 → 3 480,
  SYNAPTIC TRACK 816 → 852, Cybernetic HUD 840 → 828, PLASMA 12 → 0, VALUE FIELD 36 → 0 ; chaque écart justifié. Clause
  précisée, déclarée : COV-R1 n'exige plus une famille publiée à 0 avec sa justification (PLASMA et VALUE FIELD n'existent
  plus dans le produit) ; toutes les autres familles restent exigées.
- 16 h 01 : **25 critères retirés** (`K-RETIRED-CRITERIA.csv`, une ligne par critère : lot, fichier, raison, remplaçant) :
  LAY-GEOM, WS-P01, WS-P02, WS-P04, WS-P05, WS-P06, WS-P09, CORE-03 à CORE-07, CORE-09, CORE-10, CORE-12, CORE-13, EC-13,
  RJ-LAY-01 à 03, RJ-XY-01, RI-INSP-02, PLAS-Z, EC19-FIX, PLAS-G. Ils jugeaient l'ancienne disposition ou un composant qui
  n'existe plus dans le produit (PLASMA, VALUE FIELD, pad à anneaux) ; aucun n'est retiré sans remplaçant nommé ou raison
  « sans objet ». Les trois points « non couverts » du plan le sont maintenant : clavier du Core par les boutons WT→FM, FM→WT
  et CROSS LVL (AX-02, AX-03) ; saisie numérique par ces mêmes boutons (UI04-KEY, UI04-CORE) ; repère Effective par le
  losange de la figure (RG-OFF). PLASMA reste au laboratoire. `tests/expected_results.txt` mis à jour ; `known_failures`
  non modifié.
- 16 h 07 à 16 h 18 : **RK-LAY-01, RK-LAY-03 et RK-COST-01 mesurés** (nouveau test du banc R2-K, éditeur réel, nouvelle vue) :
  - **RK-LAY-01 PASS** : à 1440 × 900 et 1920 × 1200, Inspector fermé, 14 plaques par taille, aucune hors de la vue, aucun
    chevauchement, aucune plaque vide, aucun défilement ; 72 commandes par taille (FM FDBK compris), toutes visibles ;
  - **RK-LAY-03 PASS** : à 960 × 640 et 1180 × 760 (règle « Défilement »), les 72 commandes de chaque taille sont
    atteignables en faisant défiler, sans chevauchement ; le défilement est bien présent aux deux tailles ;
  - **RK-COST-01 PASS** : sur 60 rafraîchissements, sans note : 0 repeint pour l'écran X-Y, le prisme, l'onde FM et la
    figure ; note tenue et son stable : 0 pour l'écran X-Y, le prisme et la figure ; le tambour de l'onde FM tourne
    (8 repeints, exception écrite dans le critère). Coût de dessin sous Linux ([k07-screen-cost.csv](k07/k07-screen-cost.csv),
    médiane / p95) : écran X-Y 0,056 / 0,076 ms ; prisme 1,038 / 1,189 ms ; onde FM, tambour en marche, 0,562 / 0,681 ms ;
    figure croisée 0,317 / 0,440 ms.

  **Défaut du produit trouvé par la première mesure de RK-COST-01, corrigé** : note tenue et son stable, la figure croisée
  ajoutait une fenêtre et se redessinait toutes les 100 ms. Correction : une nouvelle fenêtre n'est gardée que si elle
  diffère de la précédente (écart maximal au-dessus de 0,6 fois le plus grand pas entre deux points voisins, plus 1e-4 de
  l'échelle) ; sinon rien n'est ajouté ni redessiné.

  **Banc de RK-CORE-01 précisé, déclaré** : la vérification « chaque point de la figure vient des anneaux du moteur (WT et
  FM au même indice) » se faisait à la fin du test, sur les anneaux du moment. Depuis la correction, une fenêtre gardée plus
  longtemps peut avoir quitté les anneaux : chaque fenêtre est donc vérifiée à son entrée dans la figure, contre les
  anneaux de ce moment-là. La clause est inchangée (0 point absent) ; RK-CORE-01 PASS (2 fenêtres, 482 points vérifiés).

### Mise en service (2026-12-02, 16 h 20, sous Linux)

La nouvelle PERFORMANCE remplace celle de R2-J dans l'éditeur (`ui/MainEditor.cpp`, une ligne). Suite complète du wrapper,
nouvelle vue en service : **279 critères, 278 PASS, 1 échec connu (AUT-02), BARRIÈRE PASS** (301 critères avant la bascule,
moins les 25 retirés, plus RK-LAY-01, RK-LAY-03 et RK-COST-01). Tous les RK-* PASS. Contrôle clang sans erreur (14 fichiers
changés) ; laboratoire construit ; table des libellés identique ; `plugin/` identique à `04b5123` ; `source/` identique à
`14392b2` (RK-G01).

Captures du rendu réel, nouvelle vue en service, note tenue : [1440 × 900](k07/r2k-performance-1440x900.png),
[1920 × 1200](k07/r2k-performance-1920x1200.png), [1180 × 760, avec défilement](k07/r2k-performance-1180x760.png) ;
prisme [de face](k07/r2k-prisme-face.png), [ouvert](k07/r2k-prisme-ouverture.png), [de profil](k07/r2k-prisme-profil.png).

Points de méthode déclarés :

1. l'ancienne vue (`ui/PerformanceView.cpp`) reste compilée mais n'est plus montée : retour arrière possible en une ligne
   jusqu'à l'essai en main ; sa suppression sera proposée au propriétaire après l'essai ;
2. commit `5c3b007` (14 h 44) : les tâches ARCH-G4 (build, tests, paquets) et Component Lab ont été annulées par GitHub au
   bout de 15 minutes sans avoir été prises par une machine (« The job was not acquired by Runner of type hosted even
   after multiple attempts », capacité des machines macOS arm64) ; aucun code en cause ; toutes les tâches du commit
   suivant (`a4ec147`) ont réussi ;
3. **erreur de méthode, corrigée** : au commit de la mise en service (`6f76b55`, 16 h 38), les 25 critères retirés
   l'étaient de l'inventaire (`tests/expected_results.txt`) mais leur code de mesure restait dans les sources, en branches
   devenues mortes. Le contrôle INV-01 de la CI (« tout critère des sources figure dans l'inventaire », tâche
   local-build-script) l'a relevé. Correction (17 h 02), comme pour les retraits des lots précédents (F-03c : « retirés de
   la barrière et des sources ») : le code de mesure des 25 critères est retiré des sources (il reste dans l'historique
   git) ; chaque critère retiré laisse une ligne d'information « RETIRE » dans le journal (25 lignes) ; les aides devenues
   inutiles sont retirées. Le composant PLASMA reste jugé par PB-J1 à PB-J4 (DB2-08, permanents) sur les sujets posés par
   le test (méthode de R2-J). INV-01 refait localement : aucun identifiant manquant ; barrière PASS (279 critères, AUT-02
   seul échec connu), RK-* PASS. Les tâches macOS du commit `6f76b55` (ARCH-G4 et preuves) ont de nouveau été annulées
   par GitHub faute de machine ; elles sont refaites sur le commit de correction.

### Recette macOS du commit `565f426` (lue le 2026-12-02 à 17 h 31)

- ARCH-G4 (build, tests du cœur et du wrapper, paquets, RTSan, contrôle INV-01) : **succès** ; Component Lab (commit
  `6f76b55`, run 95) : 15 / 15 planches identiques aux références R1 (images entières).
- Preuves macOS, run 113 : **BARRIÈRE PASS**, tous les RK-* PASS, captures de production publiées
  (`PB/runs/macos/run113-565f426/`).
- **GC-01, cinq alternances (RK-G04)** : GS-01 0 dépassement reproductible sur 42 séries (9 non concluantes, dont ENG-2 et
  ENG-8, sujet ENGINEERING déjà signalé, hors R2-K) ; GS-06 0 dépassement reproductible sur 5 séries (4 non concluantes).
  **RK-G04 PASS** : aucun dépassement reproductible nouveau par rapport au run 102.
- **Point signalé (information, non jugé par RK-G04)** : GS-05 « surcoût de l'éditeur » (ouverture de l'éditeur) passe à
  un rapport médian de **1,47** (garanti 1,32), contre 1,21 à 1,28 aux runs 102 à 111 avec l'ancienne vue. La nouvelle
  PERFORMANCE (72 commandes, quatre écrans) coûte environ 15 % de plus à l'ouverture. À surveiller à l'essai en main ; à
  mesurer et réduire dans un lot dédié si le propriétaire le juge gênant.

Reste : **essai en main dans Reason par le propriétaire (RK-G05)**.

## Critères (enregistrés le 2026-12-02 à 10 h 52, avant toute mesure et avant tout code)

Généraux : **RK-G01** verrou DSP (~~`git diff d2d08ac -- source/` vide~~ **`git diff 14392b2 -- source/` vide**, nouvelle
référence après la mission M-K5, décision du propriétaire du 2026-12-02 à 13 h 07 ; `plugin/` identique à `04b5123`,
registre des 703 StableID intact) ; **RK-G02** barrière (aucun critère retiré sans clause de remplacement déclarée ; `known_failures` non
modifié) ; **RK-G03** contrôle clang sans erreur ; **RK-G04** campagne GC-01 à cinq alternances : aucun dépassement
reproductible nouveau par rapport au run 102 ; **RK-G05** essai en main du propriétaire.

| ID | Critère | Preuve |
|---|---|---|
| RK-LAY-01 | À 1440 × 900 et 1920 × 1200, Inspector fermé : les plaques de la composition validée sont toutes visibles, sans chevauchement, dans la vue, sans défilement ; les 72 commandes de la table ci-dessus sont visibles ; aucun emplacement vide n'est dessiné | AUTO, éditeur réel |
| RK-LAY-02 | Toute commande rotative de PERFORMANCE est un NEXUS Micro d'au moins 64 × 74 px ; aucun libellé ni titre de plaque n'est coupé à 1440 × 900 et au-delà | AUTO |
| RK-LAY-03 | À 960 × 640 et 1180 × 760 : toute commande reste atteignable (repli ou défilement admis), sans chevauchement ; la règle retenue est écrite dans le compte rendu avant sa mesure | AUTO |
| RK-CTL-01 | Chaque commande pilote le paramètre existant de la table (même valeur, un geste hôte par réglage, même Undo qu'ailleurs) ; noms hôtes et StableID inchangés | AUTO |
| RK-KNOB-01 | Arc de valeur : couleur de la zone, au moins 3 px d'épaisseur à 100 %, longueur proportionnelle à la valeur de base ; corps, bord et index inchangés ; le repère Effective reste distinct de la base | AUTO (mesure sur le rendu) et planche du laboratoire |
| RK-FLT-01 | Les trois sélecteurs pilotent `flt.wt.type`, `flt.fm.type`, `flt.gl.type` avec le même nombre d'options et les mêmes noms qu'en SOUND DESIGN, sans nom coupé ; les boutons CUTOFF et RES suivent la même règle de disponibilité qu'en SOUND DESIGN | AUTO |
| RK-XY-01 | Écran X-Y : le réticule se glisse (clauses de RJ-XY-01 reprises : un geste hôte par paramètre, Maj fin, double-clic, aucun geste laissé ouvert) ; le point est la position Effective publiée ; la trace ne contient que des positions réellement lues ; la grille a ~~nx + 1 et ny + 1~~ **nx et ny** lignes pour une banque nx × ny (prémisse corrigée, voir K-3) ; aucun repeint quand rien ne bouge ; trace arrêtée en REACTIVE OFF | AUTO |
| RK-PRISM-01 | Prisme : sur une forme exacte de la banque, l'amplitude affichée des harmoniques 1 à N est celle de `specMag` à 1 % près, et la somme vue de face reproduit la forme stockée ; la rotation se fait à la souris sans aucun geste de paramètre ; double-clic : retour de face ; repeint seulement si la banque, la position ou l'angle change | AUTO |
| RK-FM-01 | Écran de l'onde FM : repère net et nuage ; la mention « calculé » (ou « mesuré ») correspond à la source réelle ; pivot à la souris sans geste de paramètre ; tambour : une trace met 2 s (± 10 %) pour s'effacer, mesuré avec une horloge injectée ; tambour arrêté en REACTIVE OFF | AUTO |
| RK-CORE-01 | Figure croisée : glisser à l'horizontale règle `cross.fwd`, à la verticale `cross.rev`, un geste hôte chacun ; les trois boutons pilotent `cross.fwd`, `cross.rev`, `cross.master` ; ~~la courbe « sans échange » est tracée ; la mention « calculé » est affichée~~ **la figure est faite des signaux mesurés (WT à l'horizontale, FM à la verticale) et la mention « measured » est affichée ; aucune courbe « sans échange »** (clauses remplacées le 2026-12-02, voir K-6) ; plus aucun anneau décoratif | AUTO |
| RK-COST-01 | Aucun des nouveaux écrans ne repeint périodiquement quand le son et les réglages sont immobiles (hors tambour, qui tourne en REACTIVE) ; le coût de chaque écran est mesuré et publié dans le compte rendu | AUTO et mesure |

Clauses d'anciens critères remplacées par les décisions du propriétaire (CORE-01 à CORE-10, PT-01, LAY-GEOM, RJ-LAY-*,
occurrences de nomenclature, etc.) : listées dans le compte rendu du lot à mesure de l'adaptation des tests.

### Essai en main dans Reason (RK-G05), retours du propriétaire

- 2026-12-02, 19 h 20 : (1) capuchon rouge des boutons sans effet : « ça passe bien, c'était une bonne idée, c'est
  propre », **avec une demande : quand le bouton est OFF, le petit afficheur en dessous doit afficher « OFF »** ;
  (2) sélecteurs compacts : validés (« propre et fonctionnel », finitions plus tard) ; (3) écrans à faire glisser :
  « ça fonctionne », mais **à rediscuter** (améliorations ou changements à prévoir, le propriétaire n'est pas totalement
  satisfait ; il reviendra plus tard après d'autres tests).
- 2026-12-03, 6 h 47 : (4) petite fenêtre, défilement et (5) temps d'ouverture de l'interface : **« aucun problème,
  c'est rapide et fluide »**. La réserve d'information GS-05 (surcoût d'ouverture 1,47) est donc sans gêne ressentie.

Reste pour clore R2-K : l'affichage « OFF » sous un bouton sans effet ; la discussion sur les quatre écrans est
reportée à la demande du propriétaire.
- 2026-12-03, 7 h : **affichage « OFF » réalisé** (demande du point 1). Critère RK-OFF-01, enregistré avant la mesure : un
  bouton sans effet (capuchon rouge) affiche « OFF » dans sa fenêtre ; pendant le geste ou la saisie, la valeur réglée
  revient ; un bouton actif garde sa valeur. **RK-OFF-01 PASS** (5 cas, 0 écart ; PERFORMANCE réelle, filtre WT coupé :
  12 boutons sans effet à capuchon rouge). Suite du wrapper : 280 critères, AUT-02 seul échec connu, BARRIÈRE PASS ;
  clang 0 erreur. À voir dans Reason à la prochaine livraison locale.

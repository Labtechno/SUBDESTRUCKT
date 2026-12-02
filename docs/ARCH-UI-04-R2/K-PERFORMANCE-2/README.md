# ARCH-UI-04-R2-K — PERFORMANCE, deuxième passe (écrans et réglages)

Ouvert le 2026-12-02 vers 10 h 22 sur la case cochée par le propriétaire (« Ouvrir le lot (Recommandé) »), suivie de sa
demande « je veux une maquette ». Code de départ : `b9d0f8e` (lot R2-J, recetté sous macOS, essai en main non fait).
**Lot ouvert. Disposition validée le 2026-12-02 à 10 h 52 sur la maquette n° 8 (« Oui, on code ça »). Réalisation par
étapes, ci-dessous.**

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

Reste pour finir K-2 : libellés validés (nomenclature) des nouvelles occurrences, accessibilité au clavier de l'ensemble,
renommage des macros à vérifier, puis les tests RK-LAY-01, RK-LAY-02, RK-CTL-01, RK-KNOB-01, RK-FLT-01.

## K-3 : écran X-Y (2026-12-02 à 12 h 10, sous Linux)

Rendu réel : [l'écran agrandi](k03/ecran-xy-agrandi.png), [1440 × 900](k03/r2k-performance-1440x900.png),
[1920 × 1200](k03/r2k-performance-1920x1200.png). La capture utilise la banque `factory:harmonic` (16 formes × 4 tables)
et deux LFO lents sur X et Y ; la courbe visible est faite des positions réellement publiées par le moteur.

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

## Critères (enregistrés le 2026-12-02 à 10 h 52, avant toute mesure et avant tout code)

Généraux : **RK-G01** verrou DSP (`git diff d2d08ac -- source/` vide, `plugin/` identique à `04b5123`, registre des 703
StableID intact) ; **RK-G02** barrière (aucun critère retiré sans clause de remplacement déclarée ; `known_failures` non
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
| RK-CORE-01 | Figure croisée : glisser à l'horizontale règle `cross.fwd`, à la verticale `cross.rev`, un geste hôte chacun ; les trois boutons pilotent `cross.fwd`, `cross.rev`, `cross.master` ; la courbe « sans échange » est tracée ; la mention « calculé » est affichée ; plus aucun anneau décoratif | AUTO |
| RK-COST-01 | Aucun des nouveaux écrans ne repeint périodiquement quand le son et les réglages sont immobiles (hors tambour, qui tourne en REACTIVE) ; le coût de chaque écran est mesuré et publié dans le compte rendu | AUTO et mesure |

Clauses d'anciens critères remplacées par les décisions du propriétaire (CORE-01 à CORE-10, PT-01, LAY-GEOM, RJ-LAY-*,
occurrences de nomenclature, etc.) : listées dans le compte rendu du lot à mesure de l'adaptation des tests.

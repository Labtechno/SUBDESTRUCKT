# R2-P — Bulles d'aide : cahier des charges et échantillon (projet, à valider par le propriétaire)

Rédigé le 2026-12-03 en début d'après-midi, étape 5 du plan d'action de la recette du 2026-12-01 : « échantillon
français et anglais à valider, puis rédaction complète ; choix dans l'installateur ». Rien n'est codé dans le produit :
l'échantillon est une maquette dessinée avec les polices, couleurs et marges de la vraie bulle.

**Statut : forme de la bulle validée par le propriétaire le 2026-12-03 vers 13 h 20 (voir §6) ; page PERFORMANCE rédigée
et validée le 2026-12-04 à 23 h 42 (§7) ; page SOUND DESIGN › ENGINES rédigée et validée le 2026-12-05 à
0 h 04 (§8) ; onglet CROSS rédigé et validé le 2026-12-05 à 0 h 10 (§9) ; onglet PROCESS rédigé et validé le 2026-12-05 à 0 h 50
(§10) ; onglet MODULATION rédigé et validé le 2026-12-05
à 0 h 56 (§11) ; onglet MATRIX rédigé et validé le 2026-12-05 à 0 h 59 (§12) ;
VOICE / TUNING et barre du haut rédigés et validés le 2026-12-05 à 1 h 08 (§13) ; phase de code faite derrière
l'interrupteur, écrans de PERFORMANCE et lignes nouvelles validés à 1 h 40 (§14) ; mise en service : « Pas encore »
(réponse lue à 7 h 19), interrupteur éteint ; reste d'ENGINEERING et INSPECTOR avec les étapes 6 et 7.** `source/` et `plugin/` ne sont pas touchés.

## 1. Demande

Recette du 2026-12-01, **INC-11 (b)** : « Bulles d'aide techniques (noms internes) ». Demandé : **nom + phrase +
gestes** ; langue des bulles **français ou anglais** (les noms des commandes restent en anglais), **choisie dans
l'installateur** et modifiable dans ENGINEERING. La partie (a) (bulles qui coupaient leur texte) est faite (R2-I).

Aujourd'hui, une bulle montre le nom de l'hôte et l'identifiant interne (« WT X », « wt.x ») : c'est la plainte.

## 2. Proposition

![Échantillon](r2p-bulles-echantillon.png)

Une bulle a trois lignes :

1. **Le nom**, en gras : le libellé de la commande, puis son nom complet (« WT X — position X dans la table d'ondes »).
2. **Une phrase** : ce que fait le réglage pour le son, avec sa plage quand elle aide (« de 1 ms à 5 s »). Aucun nom
   interne, aucun identifiant.
3. **Les gestes**, en texte secondaire : ceux de la famille de la commande (bouton, sélecteur compact, cellule),
   vérifiés dans le code.

Même fond, même bord, mêmes marges et même largeur maximale (360 px de texte) que la bulle d'aujourd'hui.

Langue :

- français ou anglais, pour les bulles seulement ; les noms des commandes restent en anglais dans les deux langues ;
- choisie à l'installation : une page de l'installateur macOS propose « Français » ou « English » et écrit la
  préférence dans le dossier de l'utilisateur, comme la préférence d'affichage REACTIVE / OFF (jamais dans un preset ni
  dans un projet) ;
- modifiable dans ENGINEERING par un sélecteur « Help language » ; les éditeurs ouverts suivent au rafraîchissement.

## 3. Rédaction complète (après validation de l'échantillon)

- Une bulle par réglage du registre (703) et par bouton d'action, en français et en anglais, rangées dans un fichier
  versionné (une ligne par référence : nom, phrase, gestes de la famille), relu par le propriétaire par lots (une page à
  la fois).
- Règles d'écriture : une seule phrase, mots de musicien, plage seulement si elle aide, aucun nom interne ; une phrase
  dit ce qu'on entend ou ce qui change, jamais comment c'est codé.
- Le texte de chaque bulle est vérifié contre le moteur (plages et unités du registre, comportements lus dans le code),
  comme pour l'échantillon (par exemple : avec SYNC, la vitesse d'un LFO vient de DIV et du tempo de l'hôte).

## 4. Critères (enregistrés à la validation, avant toute mesure)

- **RP-TXT-01** : chaque commande visible a sa bulle dans les deux langues ; aucune bulle ne contient d'identifiant
  interne (StableID) ni de nom de l'hôte non traduit.
- **RP-FIT-01** : aucune bulle coupée (bornes = mise en page, comme R2-I) ; largeur maximale tenue.
- **RP-LANG-01** : la langue choisie (installateur ou ENGINEERING) s'applique à toutes les bulles des éditeurs ouverts ;
  sans préférence, anglais ; un preset ou un projet ne la change jamais.
- **RP-GEST-01** : la ligne des gestes de chaque famille correspond au comportement réel (mesuré : glisser, Maj,
  molette, double-clic, clic droit, clavier).

## 5. Décisions à prendre par le propriétaire

1. Valider la forme de la bulle (trois lignes) et le ton des phrases, sur l'échantillon.
2. Langue par défaut sans préférence : anglais (recommandé, comme les commandes) ou français.
3. Ordre : rédaction complète après la mise en service du nouveau SOUND DESIGN (recommandé : les libellés y changent).

## 6. Décisions du propriétaire (2026-12-03, cases cochées vers 13 h 20)

| Question | Réponse |
|---|---|
| Forme de la bulle (nom, une phrase, gestes) | **« Oui, cette forme (Recommandé) »** |
| Langue sans préférence | **« Anglais (Recommandé) »** |

Critères RP-* enregistrés à cette date, avant toute mesure.

## 7. Rédaction, page 1 : PERFORMANCE (2026-12-04, à relire)

Lot lancé par le propriétaire le 2026-12-04 vers 23 h 30 (« Bulles d'aide (Recommandé) », première page : PERFORMANCE).
Textes dans `R2P-TEXTES.csv` (une ligne par référence : nom et phrase en français et en anglais ; écrit par
`tools/r2p_gen_texts.py`, alors nommé
`r2p_gen_perf_texts.py`) : les 71 réglages de PERFORMANCE, les 16 profondeurs FM (FM INDEX et FM FEEDBACK suivent
la topologie : liaison principale vers la porteuse et boucle de celle-ci), le pavé XY, la case FM FDBK, les noms et les
poignées des macros. Chaque texte est vérifié contre le moteur : plages et unités du registre, comportement lu dans le
code (exemples : LEVEL et OPn LVL ne changent que le son entendu, pas la modulation ; RES n'agit que sur F1 et F3 ; Y est
sans effet sur une banque d'une seule rangée ; ATTACK descend à 0 ms depuis MM-2). Gestes : lignes de l'échantillon validé,
revérifiées dans le code ; nouvelles lignes proposées pour le bouton modulé (Alt+glisser, Maj+Alt+clic), le pavé XY, le
nom et la poignée de macro. Relecture par le propriétaire : document « Bulles d'aide — page PERFORMANCE (à relire) ».
Rien n'est codé dans le produit à ce stade.

**Décisions du propriétaire (2026-12-04, cases cochées, réponses lues à 23 h 42)** : textes de la page PERFORMANCE :
**« Oui, tout valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; gestes : **« Oui, les ajouter
(Recommandé) »** : sur un bouton modulé, en plus « Alt+glisser : profondeur de la modulation · Maj+Alt+clic : Bipolar /
Unipolar » (EN « Alt+drag: modulation depth · Shift+Alt+click: Bipolar / Unipolar ») ; pavé XY « Clic ou glisser : placer ·
Maj+glisser : fin · Double-clic : X et Y par défaut » ; nom de macro « Double-clic : renommer » ; poignée de macro
« Glisser sur un bouton : le relier ».

## 8. Rédaction, page 2 : SOUND DESIGN › ENGINES (2026-12-05, validée)

Rédigée à la suite de la validation de PERFORMANCE (« je rédige la page suivante (SOUND DESIGN) »). Une bulle par
réglage : les 37 commandes d'ENGINES déjà rédigées pour PERFORMANCE (X, Y, Z, LVL, COARSE, FINE et CHAR de la table
d'ondes ; LVL, RATIO et FINE des opérateurs ; les 16 profondeurs de la matrice ; CHAR M ; FB RESET) gardent leur texte
validé, seul le libellé lu sur la commande change. 84 nouvelles bulles dans `R2P-TEXTES.csv` (relues par le propriétaire dans le document « Bulles d'aide — SOUND
DESIGN › ENGINES ») :
22 réglages de la table d'ondes, 15 par opérateur (60), la liste des banques et la liste des topologies. Le générateur
s'appelle désormais `tools/r2p_gen_texts.py` ; il réécrit les lignes de PERFORMANCE à l'identique (vérifié octet par
octet) et refuse une référence en double ou un identifiant interne dans un nom ou une phrase.

Vérifié dans le code du moteur (`source/engine/Engine.cpp`, `source/dsp/WtBank.cpp`, `source/dsp/ZSpectral.h`) :

- bords : CLAMP borne la position, WRAP reprend à l'autre bout, MIRROR revient en arrière ; morphing : STEP prend la
  forme la plus proche sans fondu, SPECTRAL mélange les harmoniques ; CLEAN limite la bande selon la hauteur, RAW lit la
  forme entière (repliement) ; CUBIC = interpolation d'Hermite ;
- départ de phase à chaque note déclenchée (pas en note liée) : RETRIG au début, FIXED au point PHASE, RAND au hasard ;
  synchro HARD = cycle relancé, SOFT = sens de lecture inversé, INT = fréquence de la note ;
- profils de grain : phase en 2048 à 8 marches, 16 à 2 bits, maintien de 1 à 64 échantillons ;
- Z : part effective = DEPTH × courbe(Z) (LIN, x², 1 − (1 − x)², courbe en S) ; l'ordre A>B / B>A ne compte qu'entre
  transformations d'un même stade (harmoniques, lecture, repli), comme l'écran EFFECTIVE Z ORDER ; SHAPE agit sur TILT
  (pente), MASK (période de 2 à 8 rangs), FOCUS (rang 1 à 128), SHIFT (−8 à +16 rangs), SCATTER (motif), sur aucun
  autre type ; KEEP F0 restitue la fondamentale après les transformations d'harmoniques et empêche la dérive de hauteur
  de MUTATION ; GAIN CMP borne la correction à ×0,25 … ×4 (±12 dB) ;
- opérateurs : fréquence = (FIXED, ou note × RATIO) transposée par COARSE et FINE, plus OFFSET en Hz ; MUTE et PAN ne
  touchent que la sortie audio ; ENABLE sur OFF coupe aussi la modulation ; AC retire la part de la modulation envoyée
  sous 5 Hz ; MOD : PM, LIN FM (fréquence bornée à 0), TZFM (passe par 0), EXP FM (en octaves) ; SYNC WT relance le cycle
  à chaque cycle de la table d'ondes ; CHAR lit l'onde en marches, multiplié par CHAR M ; WAVE WT lit la banque commune,
  sans les transformations Z.

Couverture : les 121 commandes de la page ont un texte, y compris les 97 réglages que la carte de l'essai complet range
sous « SOUND DESIGN / ENGINES ». Longueur : aucune phrase au-delà de trois lignes à 360 px (estimation avec une police
plus large que celle du Mac), comme sur PERFORMANCE.

Gestes : boutons et sélecteurs compacts inchangés (KEEP F0, GAIN CMP, MUTE et ENABLE sont des sélecteurs compacts
OFF / ON). Deux lignes proposées pour les listes du haut, lues dans le code de JUCE (un clic droit n'y ouvre rien) :
liste des banques « Clic : liste · Flèches : banque précédente / suivante » (EN « Click: list · Arrows: previous / next
bank ») ; liste des topologies « Clic : liste » (EN « Click: list »).

Points soumis au propriétaire avec la relecture :

1. la matrice d'ENGINES montre les 16 profondeurs FM, liaison ou pas, et une profondeur sans liaison n'agit pas sans
   que le bouton le montre : compléter leurs 16 textes (validés sur PERFORMANCE) par « ; sans effet tant que la liaison
   n'existe pas dans le réseau » (EN « ; no effect until the link exists in the network ») ;
2. TOPOLOGY… au clavier : liste au focus, la flèche bas applique tout de suite la première topologie (Cascade), à chaque
   appui (annulable), la flèche haut ne fait rien (comportement des listes de JUCE, la liste revenant à « aucune » après
   chaque choix) ; proposé : corriger avec le code des bulles (les flèches n'appliquent plus rien).

Pour la phase de code : la bulle actuelle d'un bouton ajoute « INACTIVE: … » quand il est sans effet et « MIDI Learn:
CCn » quand un CC est appris ; la nouvelle bulle gardera ces deux états, traduits, sur une ligne de plus.

Observation hors bulles : l'écran EFFECTIVE Z ORDER affiche des renvois internes en anglais (« Restriction NOT
arbitrated (Z-CONTRACT §3 ter) », « resynthesis ≤ 1/128 engine samples ») ; à reprendre avec la nomenclature.

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 0 h 04)** : textes d'ENGINES : **« Oui, tout
valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; profondeurs FM : **« Oui, compléter
(Recommandé) »** : les 16 textes se terminent par « ; sans effet tant que la liaison n'existe pas dans le réseau » (EN
« ; no effect until the link exists in the network »), leur statut le dit ; gestes des listes : **« Oui, les ajouter
(Recommandé) »** ; TOPOLOGY… au clavier : **« Corriger avec les bulles (Recommandé) »** : les flèches n'appliqueront
plus aucune topologie, correction faite et essayée avec le lot de code des bulles.

## 9. Rédaction, page 3 : SOUND DESIGN › CROSS (2026-12-05, validée)

Lancée après la validation d'ENGINES (« je rédige l'onglet suivant (CROSS) »). 50 nouvelles bulles : DIR, les 4
liaisons WT → OP, les 4 parts et le mode du bus, les 3 réglages de CROSS AUDIO, les 35 profondeurs du tableau FM → WT
(5 sources × 7 destinations), FREQ MODE et le bouton CROSS RESET ; CROSS LVL, WT→FM et FM→WT gardent leur texte de
PERFORMANCE. Les 39 profondeurs se terminent, comme les profondeurs FM depuis la décision de 0 h 04, par « sans effet
tant que la liaison n'existe pas dans le réseau ».

Vérifié dans le code (`source/engine/Engine.cpp`, `source/core/Topology.cpp`) :

- WT → OPn : liaisons « avant », dosées par WT→FM et CROSS LVL, coupées par DIR = REV ; OPn et BUS → table d'ondes
  (phase, FREQ, X, Y, Z, LEVEL, CHAR) : liaisons « arrière », dosées par FM→WT et CROSS LVL, coupées par DIR = FWD ;
- X, Y, Z, LEVEL et CHAR : la modulation s'ajoute au réglage, au rythme de l'onde de la source ; FREQ suit FREQ MODE
  (LIN FM bornée à 0, TZFM, EXP FM en octaves, bornée à ±4) ;
- bus : somme des sorties de modulation des opérateurs, pondérées par OPn W ; NORM la ramène à l'ampleur d'un
  opérateur ;
- CROSS AUDIO, après les chaînes WT et FM et avant la chaîne globale : MIX additionne, XFADE va de la table d'ondes
  seule (0) au FM seul (1) en passant par les deux (0,5), RING va vers le produit, AM suit AM DIR ; AMOUNT 0 = simple
  mélange ;
- CROSS RESET vide les historiques des liaisons CROSS et garde phases, rétroaction FM interne, effets et Drone.

Couverture : les 49 réglages que la carte de l'essai complet range sous « SOUND DESIGN / CROSS » ont un texte ; aucune
phrase au-delà de trois lignes. Gestes : une ligne proposée pour le bouton d'action CROSS RESET, lue dans le code (un
bouton de JUCE réagit au clic gauche comme au droit ; Entrée et Espace valent un clic depuis AX-03) : « Clic (gauche ou
droit) : lancer · Entrée ou Espace : lancer » (EN « Click (left or right): run · Return or Space: run »).

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 0 h 10)** : textes de CROSS : **« Oui, tout
valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; geste des boutons d'action : **« Oui, l'ajouter
(Recommandé) »** (« Clic (gauche ou droit) : lancer · Entrée ou Espace : lancer »).

## 10. Rédaction, page 4 : SOUND DESIGN › PROCESS (2026-12-05, validée)

Lancée après la validation de CROSS (« je rédige l'onglet suivant (PROCESS) »). 411 nouvelles bulles, pour 82 textes
distincts : les 407 réglages de la page (24 par filtre, 53 par emplacement de destruction selon son type, ARM, TYPE, MIX
et OUT de DESTRUCT 2, LIMITER et CEILING), les boutons EXCITE et CAPTURE, la poignée de l'enveloppe Y2 et le schéma
SIGNAL FLOW. CUTOFF, RES et TYPE des filtres, TYPE, MIX et OUT de DESTRUCT 1 gardent leur texte de PERFORMANCE. Les noms
des réglages d'un filtre nomment la chaîne, comme sur PERFORMANCE ; ceux d'un module de destruction ne nomment que la
fonction (la boîte du module dit la chaîne et l'emplacement).

Vérifié dans le code (`source/engine/Chain.cpp`, `source/dsp/Filters.cpp`, `source/dsp/Destruction.cpp`,
`source/engine/Engine.cpp`) : ordre PRE (filtre, DST1, DST2) ou POST (DST1, DST2, filtre) ; excitation = impulsion
d'EXC LVL à chaque note déclenchée (NOTE) ou au bouton EXCITE (MANUAL), sur tous les types de filtre (la bulle actuelle
d'EXCITE ne cite que F4) ; KEY autour du do central ; SPREAD jusqu'à une octave et DETUNE jusqu'à 50 cents en DUAL,
SPREAD sans effet sur F4 ; F2 négatif = son creux une octave plus bas ; F4 : modèles corde, barre, membrane, série
étirée, DECAY 0,01 à 20 s, DAMP jusqu'à 9 fois plus court pour les modes hauts, FREEZE seulement armé ; ARM : valeur
effective = réglage × autorisation (clic sur ARM, lecture ou enregistrement de l'hôte ; PANIC la retire), queue effacée
10 s après la fin de la voix sans ARM ; plages et comportements de N1, D1, Y1, S1, N2, D2, Y2, S2 relus un par un (par
exemple : porte de Y1 inactive à -90 dB, DEPTH de Y2 de « efface » à « triple », DECAY de S2 = demi-vie de 0,1 à 30 s
une fois gelé, sans fin à 1) ; LIMITER à attaque immédiate et relâchement de 100 ms sous CEILING.

Couverture : les 407 réglages que la carte de l'essai complet range sous « SOUND DESIGN / PROCESS » ont un texte ;
aucune phrase au-delà de trois lignes. Restent 110 réglages, sur MODULATION (92) et ENGINEERING › VOICE / TUNING (18).

Gestes : sélecteurs de type (liste) identiques au sélecteur compact, vérifié dans le code ; deux lignes proposées :
interrupteur ARM « Clic (gauche ou droit) : activer / désactiver · Entrée ou Espace : activer / désactiver » (EN
« Click (left or right): on / off · Return or Space: on / off ») ; schéma SIGNAL FLOW « Clic sur FLT, DST1 ou DST2 :
liste du module » (EN « Click FLT, DST1 or DST2: module list »). SIGNAL FLOW n'a pas de bulle aujourd'hui : le code des
bulles lui en ajoutera une.

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 0 h 50)** : textes de PROCESS : **« Oui, tout
valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; gestes : **« Oui, les ajouter (Recommandé) »** :
interrupteur ARM et schéma SIGNAL FLOW, qui recevra sa bulle avec le code.

## 11. Rédaction, page 5 : SOUND DESIGN › MODULATION (2026-12-05, validée)

Lancée après la validation de PROCESS. 120 nouvelles bulles : les 92 réglages de la page (enveloppes WT, FM, AUX1 et
AUX2, VEL, TRIG, SYNC et courbures de l'enveloppe de volume, SYNC, DIV, RETRIG et options des LFO, suiveurs), les cinq
écrans d'enveloppe, les quatre écrans de LFO, les quatre boutons OPTIONS et les quinze poignées de source. Déjà rédigés
pour PERFORMANCE : DELAY à RELEASE et CURVE de l'enveloppe de volume, SHAPE, RATE et PHASE des LFO, vitesses des
aléatoires et du chaos.

Vérifié dans le code (`source/dsp/ModSources.h`, `source/engine/Engine.cpp`, `ui/ModEditors.cpp`,
`ui/CurveEditors.cpp`) : LOOP reprend attaque, maintien et déclin tant que la note est tenue ; courbure par segment de -1
à +1, positive bombée vers le haut, durée inchangée, 0 = forme de CURVE ; TRIG : VOICE suit le mode de voix (MONO,
LEGATO), NOTE toute nouvelle note, GATE la première touche après relâchement de toutes ; SYNC des enveloppes : durées en
temps au tempo de l'hôte ; VEL : gain 1 - VEL + VEL × vélocité ; DIV de 8/1 (32 temps) à 1/32, triolets et pointés ;
RETRIG NOTE relance phase, délai, montée et cycle unique, FREE les laisse à la lecture de l'hôte ; suiveurs 1, 2 et 3 =
son WT, son FM, son après la chaîne globale. Couverture : les 92 réglages de la carte rangés sous « SOUND DESIGN /
MODULATION » ont un texte ; aucune phrase au-delà de trois lignes. Restent dans le registre : les 18 réglages de
ENGINEERING › VOICE / TUNING.

Gestes : trois lignes proposées, lues dans le code : écran d'enveloppe « Glisser un point : temps et niveau · Glisser un
segment vers le haut ou le bas : LIN / EXP · Molette : zoom · Double-clic : tout afficher » ; poignée de courbure
« Glisser vers le haut ou le bas : courber · Maj+glisser : fin · Double-clic : droit » ; écran de LFO « Glisser l'onde :
forme dessinée (CUSTOM) · En CUSTOM : glisser un point, double-clic : ajouter ou retirer (8 au plus), clic droit :
menu ». OPTIONS suit la ligne de l'interrupteur, les poignées celle de la poignée.

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 0 h 56)** : textes de MODULATION : **« Oui, tout
valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; gestes : **« Oui, les ajouter (Recommandé) »** :
écran d'enveloppe, poignée de courbure, écran de LFO.

## 12. Rédaction, page 6 : SOUND DESIGN › MATRIX (2026-12-05, validée)

La page MATRIX n'a aucun réglage du registre en propre, et son tableau n'a pas de bulle aujourd'hui : c'est un seul
composant dessiné, sans bulle par cellule. 10 textes proposés, un par colonne (ON, SOURCE, AMOUNT, DESTINATION, MODE,
CURVE, VIA, « … »), un pour « + Add link » et un pour les en-têtes du tableau ; le code des bulles donnera à chaque
cellule la bulle de sa colonne. Le réseau de droite garde ses étiquettes au survol (validées avec O-3).

Vérifié dans le code (`ui/MatrixPage.cpp`, `ui/Components.cpp`, `source/engine/Engine.cpp`) : quantité de -100 à
+100 % ; Bipolar = de part et d'autre de la valeur du bouton, Unipolar = d'un côté ; courbes Linear à Custom ; VIA
multiplie la modulation par (1 - part) + part × source, part de 25 à 100 % ; « … » : lissage de 5 à 200 ms, Audio rate,
Lock (protégée de RANDOMIZE et MUTATE), Remove.

Gestes proposés, lus dans le code : ON « Clic ou Espace : marche / arrêt » ; SOURCE, CURVE, VIA et « … » « Clic ou
Entrée : liste » ; AMOUNT « Glisser à l'horizontale · Maj+glisser : fin · Double-clic ou Entrée : saisir · Flèches
gauche / droite : ±1 % » ; DESTINATION « Clic sur le nom : aller au réglage · Clic sur ▾ ou Entrée : liste » ; MODE
« Clic ou Entrée : Bipolar / Unipolar » ; « + Add link » « Clic ou Entrée : la source, puis la destination » ; en-têtes
« Haut / Bas : rangée · Tab : colonne · Suppr : supprimer la liaison ».

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 0 h 59)** : textes de MATRIX : **« Oui, tout
valider (Recommandé) »** ; gestes du tableau : **« Oui, les ajouter (Recommandé) »** (une bulle par cellule avec le
code).

## 13. Rédaction, page 7 : ENGINEERING › VOICE / TUNING et barre du haut (2026-12-05, validée)

42 nouvelles bulles. Les 18 réglages de VOICE / TUNING, derniers réglages du registre sans texte : avec eux, les 703
réglages du registre ont tous leur bulle. La barre du haut (24 textes) : ‹ et ›, nom du preset, PRESETS, SAVE…, UNDO,
REDO, message, PEAK HOLD, AUTONOMY, AUTHORIZE, QUALITY, DRONE, taille, INSPECTOR, PANIC, les trois onglets des espaces et
les cinq onglets de SOUND DESIGN.

Vérifié dans le code (`source/engine/Engine.cpp`, `ui/MainEditor.cpp`, `ui/Components.cpp`) : MONO relance quand la note
jouée change, LEGATO seulement sans note tenue ; priorité LAST, LOW, HIGH, retour sans relance ; pitch bend de 0 à 48
demi-tons ; la 4 de 400 à 480 Hz ; CUSTOM = désaccord par nom de note ; QUALITY Eco, Normal, High (suréchantillonnage),
réglage de l'instance enregistré avec le projet ; DRONE tient la note et autorise les sons autonomes ; PANIC coupe le
son en fondu, éteint DRONE et retire l'autorisation ; un clic sur PEAK HOLD le remet à zéro ; onglets : clic, flèches
gauche et droite.

Pour la phase de code : UNDO et REDO (nom de l'action), le message (texte entier), PEAK HOLD (lecture, disponibilité,
compteur ELP) et AUTONOMY (détail) gardent leur donnée du moment sur une ligne d'état sous la phrase, comme les états
INACTIVE et MIDI Learn des boutons.

Gestes proposés : PEAK HOLD « Clic : remettre à zéro » (EN « Click: reset ») ; onglets « Clic : ouvrir · Flèches gauche /
droite : onglet voisin » (EN « Click: open · Left / Right arrows: next tab ») ; QUALITY et taille suivent la ligne des
listes, DRONE et INSPECTOR celle de l'interrupteur, les boutons celle des boutons d'action.

Reste d'ENGINEERING (FM NETWORK, CROSS NETWORK, MODULATION, BANK LAB, PRESETS / STATE, RANDOMIZE, MIDI LEARN,
DIAGNOSTICS, CAPTURES / ASSETS) et panneau INSPECTOR : pages à refaire aux étapes 6 (BANK LAB) et 7 (ENGINEERING trop
technique) ; leur rédaction est soumise au propriétaire (maintenant, ou avec ces étapes).

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 1 h 08)** : textes de VOICE / TUNING et de la
barre du haut : **« Oui, tout valider (Recommandé) »** ; gestes de PEAK HOLD et des onglets : **« Oui, les ajouter
(Recommandé) »** ; reste d'ENGINEERING et panneau INSPECTOR : **« Avec les étapes 6 et 7 (Recommandé) »** ; suite :
**« Oui, lancer le code (Recommandé) »**. Les 703 réglages du registre ont tous un texte validé ; la phase de code
commence.

## 14. Phase de code (2026-12-05, derrière l'interrupteur)

Lancée sur décision du propriétaire du 2026-12-05 à 1 h 08 (« Oui, lancer le code (Recommandé) »). Rien ne change dans le
plugin tant que la mise en service n'est pas décidée : l'interrupteur `UiContext::helpBubbles` est éteint dans le plugin
et allumé par les bancs, comme les lots R2-O.

**Textes.** `tools/r2p_gen_help_inc.py` écrit `ui/r2/HelpTexts.inc` depuis `R2P-TEXTES.csv` (812 références) et
`ui/r2/HelpLines.inc` depuis `R2P-LIGNES.csv` (lignes des gestes et lignes d'état, 42 lignes, chacune avec la date de sa
validation) ; seules les lignes « validé » entrent dans le plugin, `--check` vérifie l'identité octet pour octet. Les textes
français restent hors des sources de `ui/` (audits M1-APPLY et MICRO-COLON).

**Bulle.** `ui/HelpBubbles.h` : la fenêtre des bulles de l'éditeur (`help::TooltipWindow`) compose la bulle à l'affichage,
dans la langue courante ; éteinte, elle rend l'infobulle actuelle (RP-OFF-01). Rendu par `SymbioticLook` avec la forme de
l'échantillon validé : nom en gras (libellé de la commande, puis nom complet ; le nom seul, avec une capitale, s'il contient
déjà le libellé ou s'il n'y a pas de libellé), phrase, gestes en texte secondaire, puis les lignes d'état en couleur
d'avertissement ; mêmes fond, bord, marges, largeur maximale (360 px) et même mise en page pour les bornes et le dessin
qu'en R2-I. Liaisons : les réglages du registre par la classe de leur commande (bouton, sélecteur compact, sélecteur à
segments, interrupteur, poignée de courbure) ; les poignées de modulation par leur source ; les onglets et le tableau
MATRIX par la position du pointeur (une bulle par onglet, par colonne, pour « + Add link » et pour les en-têtes) ; les
autres éléments par une étiquette posée à leur construction (barre du haut, listes, boutons, écrans, SIGNAL FLOW).
Lignes d'état : INACTIF et sa raison traduite, MIDI Learn, nom de la modification d'UNDO et REDO, message entier, mesure
indisponible et compteur ELP de PEAK, détail d'AUTONOMY.

**Langue.** Préférence de l'ordinateur dans `help_language.txt`, à côté de `display.txt`
(`~/Library/Labtechno/SUBDESTRUCKT/`), anglais sans fichier ou si le fichier est invalide ; jamais dans un preset ni dans
un projet. ENGINEERING › DIAGNOSTICS : sélecteur HELP LANGUAGE (English / Français) à côté de REACTIVE DISPLAY, montré
avec l'interrupteur. Installateur : la page « Type d'installation » est montrée et propose la case « Bulles d'aide en
français · Help bubbles in French » ; cochée, un paquet sans charge utile écrit « language fr » pour l'utilisateur de la
session ; décochée, « language en » ; sans session utilisateur, rien n'est écrit ; l'installation n'échoue jamais pour
cela. Contrôles : SBX-14 et SBX-15 (bac à sable), PKG-07 (Installer réel sur la VM de CI).

**TOPOLOGY….** Liste d'action seule (`ListOnlyComboBox`) : les flèches n'appliquent plus aucune topologie, dans ENGINES
et dans ENGINEERING › FM NETWORK (même liste, même défaut) ; un clic ou Entrée ouvrent la liste (RP-TOPO-01).

**Relevé de couverture.** Toutes les commandes de PERFORMANCE, des cinq onglets du SOUND DESIGN, d'ENGINEERING › VOICE /
TUNING et de la barre du haut sont sondées (`SBD_R2P_PROBE`). Cinq écrans de PERFORMANCE n'avaient pas de texte : PRISM,
FM WAVE, la figure WT × FM, MONITOR et son sélecteur SCOPE / SPECTRUM ; textes et lignes nouvelles relus dans le document
« Bulles d'aide — écrans de PERFORMANCE et lignes nouvelles ».

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 1 h 40)** : textes des 5 écrans : **« Oui, tout
valider (Recommandé) »** ; lignes de gestes nouvelles (sélecteur à segments, liste, écran tournant, figure CROSS, sélecteur
du moniteur), lignes d'état et règle du nom sans répétition : **« Oui, tout valider (Recommandé) »**.

Hors de cette phase : les réseaux gardent leurs étiquettes au survol (validées avec O-3) ; les onglets d'outils
d'ENGINEERING, le reste d'ENGINEERING, l'INSPECTOR et la bulle du sélecteur HELP LANGUAGE suivent les étapes 6 et 7.

**Critères** (bancs `subdestruckt_wrapper_tests`, `SBD_R2P_TESTS=1` pour les lancer seuls) : RP-TXT-01, RP-FIT-01,
RP-LANG-01, RP-GEST-01 (enregistrés le 2026-12-03, §4), et deux critères ajoutés : RP-TOPO-01 (TOPOLOGY… au clavier) et
RP-OFF-01 (interrupteur éteint : infobulles actuelles, rien d'autre). Mesure locale (Linux, Xvfb), avant la CI :

| Critère | Mesure |
|---|---|
| RP-TXT-01 | 812 lignes du CSV = 812 textes compilés ; les 734 réglages du registre ont un texte ; 588 commandes sondées, bulle en français et en anglais pour chacune, aucun identifiant interne |
| RP-FIT-01 | 3 248 bulles composées (textes × langues × ligne de la famille et pire cas) : bornes = mise en page, aucun texte hors de la bulle, largeur tenue |
| RP-LANG-01 | anglais sans préférence ; HELP LANGUAGE d'un éditeur met en français les bulles des deux éditeurs ouverts ; état rechargé et preset chargé sans effet sur la langue ; fichier de l'installateur relu |
| RP-GEST-01 | 74 gestes mesurés par le dispatch de JUCE, 28 familles, aucun écart |
| RP-TOPO-01 | Bas, Bas, Haut, Droite, Gauche sans effet sur les deux listes ; un choix dans la liste applique toujours la topologie |
| RP-OFF-01 | interrupteur éteint : 758 composants, bulle = infobulle actuelle, aucune bulle composée, HELP LANGUAGE caché |

Captures (bulles réelles dans l'éditeur, `SBD_R2P_BUBBLES`) : `r2p-bulles-fr.png`, `r2p-bulles-en.png`.

CI du commit a6a5f897 (macos-15 arm64) : barrière PASS, les six critères RP-* PASS ; paquets : SBX-14, SBX-15, PKG-07-en
et PKG-07-fr PASS (Installer réel de la VM, case cochée par `-applyChoiceChangesXML`).

**Décision du propriétaire (2026-12-05, case cochée, réponse lue à 7 h 19)** : mise en service pour l'essai dans Reason :
**« Pas encore »**. L'interrupteur reste éteint dans le plugin, qui garde les infobulles actuelles ; la correction de
TOPOLOGY… et la case de l'installateur sont, elles, en place. La mise en service et l'essai dans Reason restent à décider.

## 15. Reste d'ENGINEERING, INSPECTOR et mise en service (2026-12-05)

Rédigés avec l'étape 7 (phase S-4 de R2-S, choix du propriétaire lu à 18 h 55) : 71 textes, pages « ENGINEERING / … »
et « INSPECTOR » de `R2P-TEXTES.csv` (onglets, FM NETWORK et CROSS NETWORK, MODULATION, SETUP, TOOLS, INSPECTOR) ;
quatre commandes reprennent un texte déjà validé, au même effet (TOPOLOGY…, SOURCE, CURVE, ON). Relus dans le document
« Bulles d'aide — ENGINEERING et INSPECTOR (à relire) ».

**Décisions du propriétaire (2026-12-05, cases cochées, réponses lues à 19 h 50)** : textes : **« Oui, tout valider
(Recommandé) »** ; mise en service des bulles : **« Oui, en service (Recommandé) »**. L'interrupteur `UiContext::helpBubbles`
est allumé dans le plugin (`MainEditor`) : les bulles remplacent les infobulles, HELP LANGUAGE apparaît dans
ENGINEERING › TOOLS › DIAGNOSTICS. RP-TXT-01 couvre désormais tout ENGINEERING et l'INSPECTOR (960 commandes, chacune
avec sa bulle en français et en anglais, hors réseaux et défilement) ; RP-OFF-01 éteint l'interrupteur lui-même et
vérifie toujours le retour aux infobulles. Reste : l'essai dans Reason (Claude, puis le propriétaire) à la prochaine
version.

Version 54b4ffc (build 263392026, CI macOS verte) construite et installée par le propriétaire (bulles en français).
Essai de Claude dans Reason le 2026-12-05 de 20 h 36 à 20 h 40 : 11 contrôles réussis, une observation (O-1, étoile
« modifié » après une ouverture simulée, non reproduite) : [essai-reason/RAPPORT.md](essai-reason/RAPPORT.md).
**Essai en main du propriétaire : « Validé »** (réponse lue le 2026-12-05 à 20 h 44). Étape 5 close.

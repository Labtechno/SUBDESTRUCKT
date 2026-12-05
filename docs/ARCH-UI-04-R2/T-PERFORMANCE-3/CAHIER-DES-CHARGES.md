# R2-T — PERFORMANCE, troisième version : cahier des charges

Origine : dix remontées du propriétaire du 2026-12-05 (20 h 47 à 21 h 15, lignes 64 à 73 du suivi), puis quatre tours
de maquettes (README du lot). Maquette de référence : **version 4**, validée à 22 h 13
(`maquettes/t1-performance-v4-1440x900.png`) ; maquette n° 2 (WAVE › HARMONICS en 3D) validée à 21 h 35
(`maquettes/t2-harmonics-3d.png`). Construction lancée par le propriétaire (« on construit », 22 h 07).

Méthode du projet : critères écrits ici **avant toute mesure** ; tests, barrière, CI macOS ; essai dans Reason par
Claude, puis par le propriétaire. `known_failures` n'est pas touché ; un banc qui encode l'ancienne composition est
repris et déclaré dans `T-REPRISES-DES-BANCS.csv`, sans critère abaissé.

## 1. Décisions du propriétaire prises en compte

| Sujet | Décision (heure de lecture, 2026-12-05) |
|---|---|
| LFO 1-4, AMP ENVELOPE, réseau FM, S&H RATE / SMOOTH / CHAOS, poignées « + » des macros | retirés de PERFORMANCE (20 h 47 à 21 h 14 ; maquettes validées) ; tout reste dans SOUND DESIGN |
| Types de filtre | chacun dans son cadre (21 h 00) |
| FM VOLUME | réglage nouveau du moteur, accord écrit : « Oui, j'autorise » (21 h 53) |
| MONITOR | double-clic : agrandi à la place de SYMBIOTIC CORE ; double-clic : retour (21 h 53) |
| WAVE › HARMONICS | esprit de modélisation 3D, molette : zoom (maquette n° 2, 21 h 35) |
| CARRIER › FM | sans effet stroboscopique, réaction au son gardée (correctif validé à 21 h 53) |
| Menu du clic droit | sans identifiant interne en titre (21 h 53) |
| Commandes ajoutées | DRIVE, SYNC, MODE et AMOUNT du mélange, LIMITER (21 h 53) ; réglages du type choisi après chaque menu TYPE, CAR WAVE (22 h 07) ; cadre XY carré et plus grand, aucune case vide (22 h 07) ; PRISM et CARRIER +20 % à 1440 × 900, OP1 à OP4 WAVE, MOD TYPE à la place de CAR WAVE, CHAR MODE (22 h 13) |

Correction de Claude (21 h 59) : le DRIVE d'un filtre n'agit que sur le type F3 NONLINEAR (`source/dsp/Filters.cpp`) ;
il apparaît donc parmi les réglages de ce type (§3), pas comme bouton fixe.

## 2. Composition (1440 × 900, référence : maquette n° 1, version 4)

Colonne de gauche :

| Cadre | Contenu |
|---|---|
| WAVETABLE // PRISM | écran WAVE › HARMONICS en 3D (§4.2) ; hauteur à 1440 × 900 : 1,20 fois l'actuelle (194 → 232 px, ± 2 px) |
| WAVETABLE // POSITION · TONE | cadre XY carré sur trois rangées, pavé carré à l'intérieur ; à sa droite, trois colonnes : X (`wt.x`), Y (`wt.y`), WT Z (`wt.z`) / LEVEL (`wt.level`), COARSE (`wt.coarse`), FINE (`wt.fine`) / SYNC (`wt.sync`), WT CHAR (`wt.char`), CHAR MODE (`wt.char_mode`) ; rangée 4 sur six colonnes : WT FILTER TYPE (`flt.wt.type`, deux colonnes), CUTOFF, RES, ◆, ◆ ; rangée 5 : DST TYPE (`dst.wt1.type`), DST MIX, DST GAIN, ◆, ◆, ◆ |
| MACROS | Macro 1 à 4, noms ; **sans poignées** |

Colonne du centre :

| Cadre | Contenu |
|---|---|
| SYMBIOTIC CORE | inchangé (figure croisée, WT>FM, FM>WT, CROSS LVL) |
| MONITOR | inchangé ; double-clic : agrandi (§4.1) |
| GLOBAL // FILTER · DISTORTION 1 | rangée 1 : GLOBAL FILTER TYPE (`flt.gl.type`, deux colonnes), CUTOFF, RES, ◆, ◆ ; rangée 2 : DST TYPE (`dst.gl1.type`), DST MIX, DST GAIN, ◆, ◆, ◆ |
| MIX | BALANCE (`perf.balance`), MODE (`cross.audio.mode`), AMOUNT (`cross.audio.amount`) |
| OUTPUT | LIMITER (`out.limiter`), OUT GAIN (`out.gain`) |

Colonne de droite :

| Cadre | Contenu |
|---|---|
| FM // WAVE | écran CARRIER › FM (§4.3) ; même hauteur que PRISM |
| FM // TONE | rangée 1 : FM VOLUME (`fm.volume`, §5), FM INDEX (contextuel, comme aujourd'hui), FM FDBK (contextuel, case grisée sans auto-boucle, comme aujourd'hui), FB RESET (`fm.fb_mode`), FM CHAR (`fm.char_master`), MOD TYPE (`op<n>.mode` de la porteuse de la route principale, celle de FM INDEX ; case grisée sans route) ; rangée 2 : FM FILTER TYPE (`flt.fm.type`, deux colonnes), CUTOFF, RES, ◆, ◆ ; rangée 3 : DST TYPE (`dst.fm1.type`), DST MIX, DST GAIN, ◆, ◆, ◆ |
| FM // OPERATORS 1 – 4 | rangées 1 et 2 inchangées (OPn RATIO, FINE, LVL) ; rangée 3 : OP1 WAVE à OP4 WAVE (`op1.wave` à `op4.wave`), quatre menus larges |

Libellés : ceux de la maquette ; pour les réglages du type choisi et les nouveaux menus, la nomenclature de SOUND DESIGN
(`R2-CONTROL-LABELS-R1.csv`), avec le préfixe « FLT » pour le MIX d'un filtre (FLT MIX), pour le distinguer de DST MIX.

Aux autres tailles : même ordre de lecture ; à 1920 × 1200, la place en plus va aux écrans (comme aujourd'hui) ; sous
1440 × 900, défilement (règle RK-LAY-03, décision du propriétaire), tout reste atteignable.

## 3. Réglages du type choisi (◆)

Après chaque menu TYPE, les réglages qui « font » le son du type choisi. Quand le type change, les cases changent de
réglage (libellé, valeur, geste, Undo, menu du clic droit, Inspector) ; quand il est sur OFF, elles montrent les
réglages du premier type, inactifs (capuchon rouge), comme CUTOFF et RES aujourd'hui. Règle d'activité : celle de SOUND
DESIGN (`filterParamsFor`, `destructionParamsFor`).

| Type de filtre | ◆ 1 | ◆ 2 |
|---|---|---|
| OFF | MODE (`f1_mode`, inactif) | FLT MIX (`mix`, inactif) |
| F1 Multimode | MODE (`f1_mode`) | FLT MIX (`mix`) |
| F2 Comb | FDBK (`comb_fb`) | DAMP (`comb_damp`) |
| F3 Nonlinear | MODE (`f3_mode`) | DRIVE (`drive`) |
| F4 Modal | DECAY (`decay`) | BRIGHT (`bright`) |

| Type de distorsion | ◆ 1 | ◆ 2 | ◆ 3 |
|---|---|---|---|
| OFF | DRIVE (`n1.drive`, inactif) | FOLD (`n1.fold`, inactif) | SYM (`n1.sym`, inactif) |
| N1 Asymmetric Wavefolder | DRIVE (`n1.drive`) | FOLD (`n1.fold`) | SYM (`n1.sym`) |
| D1 Variable Rate Crusher | BITS (`d1.bits`) | RATE (`d1.rate`) | JITTER (`d1.jitter`) |
| Y1 Transient Destroyer | TRANS (`y1.transient`) | THRESH (`y1.thresh`) | RATIO (`y1.ratio`) |
| S1 Ring/Frequency Shifter | MODE (`s1.mode`) | FREQ (`s1.freq`) | SHIFT (`s1.shift`) |
| N2 Feedback Waveshaper | FDBK (`n2.fb`) | DLY (`n2.delay`) | SELF OSC (`n2.selfosc`) |
| D2 Glitch Buffer | SIZE (`d2.size`) | SPEED (`d2.speed`) | FREEZE (`d2.freeze`) |
| Y2 Envelope Shaper | DEPTH (`y2.depth`) | SENS (`y2.sens`) | REL (`y2.release`) |
| S2 Spectral Freeze | FREEZE (`s2.freeze`) | BLUR (`s2.blur`) | SHIFT (`s2.shift`) |

Un réglage à choix (MODE, SELF OSC, FREEZE) prend la forme d'un menu court (celle de DST TYPE) ; un réglage continu, celle
d'un bouton. Six emplacements : filtre et distorsion 1 de WAVETABLE, de FM et de GLOBAL.

## 4. Écrans et gestes

### 4.1 MONITOR agrandi

Double-clic dans l'écran du MONITOR (hors des onglets SCOPE / SPECTRUM) : le cadre prend la place de SYMBIOTIC CORE et
la sienne (du haut de SYMBIOTIC CORE au bas du MONITOR) ; SYMBIOTIC CORE est masqué tant qu'il est agrandi. Nouveau
double-clic : retour exact. Rien n'est enregistré dans le preset ; l'état revient à « normal » à la réouverture de
l'éditeur. Les autres cadres ne bougent pas.

### 4.2 WAVE › HARMONICS en 3D (maquette n° 2)

Caméra en perspective (lacet, tangage, distance) ; sol quadrillé ; harmoniques H1 à H16 en tubes ombrés qui pâlissent
avec la profondeur ; forme jouée lumineuse devant ; plan de la position jouée ; repère d'axes. Glisser : tourner
(lacet ± 80°, tangage 0 à 60°) ; molette au-dessus de l'écran : zoom (la courbe s'éloigne ou s'approche, entre deux
bornes) ; double-clic : vue de face. Mêmes données qu'aujourd'hui (banque, position, 16 harmoniques mémorisées) ; aucun
repeint au repos.

### 4.3 CARRIER › FM sans clignotement

Causes lues dans `FmWaveScreen` : naissance brusque d'une trace de face six fois par seconde, échelle de tout le dessin
recalculée à chaque naissance, fenêtre calée sur la période de la note jouée et non sur le signal. Correctifs :
naissance en fondu, échelle lissée (montée rapide, descente lente), fenêtre calée sur un passage à zéro montant du
signal mesuré (repli : calage actuel). La réaction au son reste (traces nouvelles, rotation, extinction en 2 s).

### 4.4 Menu du clic droit

Titre : le nom du réglage seul (plus de « (wt.x) »), partout où ce menu existe.

## 5. Moteur : FM VOLUME

- Paramètre `fm.volume`, « FM Volume », dB, −48 à +6, défaut 0 dB, automatisable, modulable (rythme de contrôle), non
  tiré au hasard par RANDOMIZE ; ajouté en fin de registre (`tools/gen_params.py`, version 5).
- Gain appliqué au signal du moteur FM au même endroit que l'enveloppe AMP et avant BALANCE (avant la chaîne locale FM,
  comme LEVEL pour la table d'ondes) ; lissé (rampe de 20 ms) ; sans effet sur la modulation, la topologie, les phases et
  l'écran CARRIER (mesuré à la sortie du réseau).
- Format de l'état et des presets : 5. Un état de format 1 à 4 se charge avec FM VOLUME à 0 dB ; un état de format 5 est
  refusé par une version plus ancienne (règle existante : aucune lecture des formats futurs).
- Listes figées mises à jour et déclarées : `tests/core/expected_param_ids.txt`, `tests/host/expected_vst3_param_ids.txt`,
  nombre de paramètres 734 → 735 dans les bancs qui le comptent.

## 6. Bulles d'aide

Les réglages ajoutés existent déjà dans SOUND DESIGN avec un texte validé : leur bulle est reprise telle quelle. Textes
nouveaux ou revus, à faire valider par le propriétaire avant compilation : `fm.volume` ; `ui.perf.prism` (gestes de la
3D) ; `ui.perf.monitor` (double-clic) ; `ui.perf.fm_wave` si son texte décrit le clignotement corrigé.

État (2026-12-05, 23 h 00) : quatre textes soumis (FM VOLUME ; texte du PRISM en 3D ; lignes de gestes gest.orbit3d du
PRISM et gest.enlarge du MONITOR), validés par le propriétaire : « Oui, tout valider (Recommandé) ». Le texte de
`ui.perf.fm_wave` ne décrit pas le clignotement : inchangé.

## 7. Ce qui ne change pas

SOUND DESIGN et ENGINEERING (sauf le titre du menu du clic droit, §4.4) ; identifiants d'automation et noms hôtes des
734 paramètres existants ; son des projets existants (FM VOLUME à 0 dB est un gain de 1 exact).

## 8. Critères d'acceptation (écrits avant mesure)

| Critère | Mesure | Seuil |
|---|---|---|
| RT-CTL-01 composition | commandes liées de PERFORMANCE à 1440 × 900 contre la table du §2 | toutes présentes une fois ; 76 commandes avec auto-boucle sur la porteuse (75 sans) ; aucune hors table ; chaque commande : un début et une fin de geste hôte, même valeur à la commande, au pont et chez l'hôte, Undo qui rend la valeur |
| RT-CTX-01 réglages du type | les six emplacements, chaque type (5 filtres, 9 distorsions, OFF compris) | libellés et réglages du §3 ; valeur réglée par la case = valeur du paramètre ; capuchon rouge si et seulement si la règle de SOUND DESIGN dit inactif ; 0 écart |
| RT-LAY-01 disposition | 1440 × 900 et 1920 × 1200, Inspector fermé | aucun chevauchement de cadres ni de commandes, aucun défilement, toutes les commandes visibles ; aucune case vide dans les grilles de WAVETABLE, GLOBAL, FM // TONE et OPERATORS |
| RT-LAY-03 petites tailles | 960 × 640 et 1180 × 760 | défilement présent, chaque commande atteignable entière, aucun chevauchement |
| RT-SIZE-01 tailles | 1440 × 900 | PRISM et CARRIER de même hauteur, 232 px ± 2 ; cadre XY carré (écart ≤ 1 px), côté ≥ 238 px ; pavé carré, côté ≥ 150 px |
| RT-MON-01 MONITOR | double-clic, puis double-clic | agrandi : bornes = du haut de SYMBIOTIC CORE au bas du MONITOR, SYMBIOTIC CORE masqué, hauteur ≥ 3,4 fois la hauteur normale à 1440 × 900 ; retour : bornes d'avant au pixel près ; un clic simple ne change rien |
| RT-PRISM-01 3D | rendu et gestes | glisser change le lacet et le tangage dans leurs bornes ; molette : distance bornée, deux sens ; double-clic : vue de face ; plan de la position = position jouée ; aucun repeint au repos ; coût de rendu dans le budget de RK-COST-01 |
| RT-CAR-01 clignotement | note tenue (porteuse seule, puis FM), 4 s à 20 images/s | aucune trace qui gagne plus de 0,15 d'opacité d'une image à l'autre ; échelle qui ne change pas de plus de 5 % par image une fois établie ; trace de face qui ne glisse pas de plus de 2 % de la largeur entre deux naissances ; changement de note visible en moins de 200 ms |
| RT-MENU-01 menu | menus de toutes les commandes continues des trois espaces | aucun identifiant interne dans le titre |
| RT-GRIP-01 poignées | PERFORMANCE et SOUND DESIGN | 0 poignée de macro dans PERFORMANCE ; poignées de SOUND DESIGN inchangées |
| RT-FMVOL-01 moteur | rendus hors ligne | FM VOLUME à 0 dB : sortie identique au bit près à celle de la version précédente (bancs de rendu existants inchangés) ; −6,02 dB sur un patch FM seul : RMS × 0,5 ± 1 % ; patch WT seul : sortie identique au bit près ; état de format 4 : chargé, FM VOLUME = 0 dB ; état de format 5 : aller-retour exact |
| RP-TXT-01, S-TXT-01 | bancs existants | tous les textes de la page validés ; aucun jargon |
| Barrière | `tools/check_results.sh` | aucun échec hors `known_failures` |

## 9. Phases

T-1 moteur (FM VOLUME) ; T-2 disposition et composition ; T-3 réglages du type choisi, MOD TYPE ; T-4 écrans (MONITOR,
PRISM 3D, CARRIER) et menu ; T-5 bulles (validation du propriétaire) ; T-6 bancs, barrière, CI ; T-7 essai dans Reason
par Claude, puis par le propriétaire.

# R2-T — PERFORMANCE, remontées du propriétaire du 2026-12-05

Dix remontées données de 20 h 47 à 21 h 15 (lignes 64 à 73 du suivi), puis « que me proposes-tu ? » (21 h 15).

| # | Remontée | Proposition (maquette n° 1 sauf mention) |
|---|---|---|
| 1 | Retirer les réglages LFO 1-4 | Retirés ; restent dans SOUND DESIGN › MODULATION |
| 2 | Retirer AMP ENVELOPE | Retirée ; reste entière dans SOUND DESIGN › MODULATION |
| 3 | MOVEMENT · GLOBAL DISTORTION 1 : garder DST TYPE, DST MIX, DST GAIN | S&H RATE, SMOOTH, CHAOS retirés (restent dans SOUND DESIGN › MODULATION) ; la distorsion rejoint le filtre global dans un cadre GLOBAL // FILTER · DISTORTION 1 |
| 4 | Retirer le réseau FM / CROSS NETWORK | Retiré ; le cadre devient FM // TONE |
| 5 | Un volume général du FM | Réglage nouveau du moteur (FM VOLUME, 0 dB par défaut : son des projets inchangé) : accord du propriétaire demandé pour toucher au moteur ; placé en tête de FM // TONE, FM FDBK garde sa case |
| 6 | Types de filtre dans leur cadre | WT FILTER TYPE dans WAVETABLE // POSITION · TONE, FM FILTER TYPE dans FM // TONE, GLOBAL FILTER TYPE dans GLOBAL // FILTER · DISTORTION 1 |
| 7 | MONITOR : double-clic, 4 fois plus haut | Le cadre agrandi ne tient pas sous lui (il sortirait de la fenêtre) : deux tailles à choisir, à la place de SYMBIOTIC CORE (à 1440 × 900 : 489 px au lieu de 139, environ 3,5 fois, GLOBAL reste visible) ou 4 fois exactement (556 px, cache aussi le haut de GLOBAL) ; geste de retour à choisir |
| 8 | WAVE › HARMONICS : un tiers plus haut, molette pour dézoomer, esprit de modélisation 3D | Un tiers plus haut ; maquette n° 2 : sol quadrillé en perspective, courbes en tubes éclairés, profondeur lisible, plan de la position jouée, repère d'axes ; glisser : tourner, molette : zoom, double-clic : vue de face |
| 9 | CARRIER › FM : un tiers plus haut, effet stroboscopique gênant | Un tiers plus haut. Causes probables, lues dans le code (`FmWaveScreen`, ui/PerfScreens.cpp) et à confirmer par mesure : une trace nouvelle naît d'un coup, de face, six fois par seconde (`kBirthMs` 167 ms) ; l'échelle de tout le dessin est recalculée à chaque naissance (`scale_`) et saute quand une trace forte s'efface ; la fenêtre est calée sur la période de la note jouée (`noteHz`), donc la trace glisse quand le son ne suit pas exactement cette note (rapport d'opérateur, glissando, vibrato). Correctifs proposés : naissance en fondu, échelle qui varie en douceur, calage sur le signal lui-même (passage à zéro montant, comme un oscilloscope) ; la réaction au son reste |
| 10 | Retirer les poignées « + » des macros | Retirées ; clic droit › Modulate by |

Disposition proposée (maquette n° 1) : trois colonnes jusqu'en bas, WAVETABLE à gauche (avec MACROS en bas),
SYMBIOTIC CORE, MONITOR et GLOBAL au centre (avec BALANCE et OUTPUT en bas), FM à droite (WAVE, TONE, OPERATORS 1-4).

Trouvé par Claude pendant le relevé : le menu du clic droit d'un bouton montre l'identifiant interne en titre
(« WT X  (wt.x) ») ; à retirer comme dans ENGINEERING (défaut D-S-3).

Maquettes : `maquettes/t1-performance-1440x900.png` (composée à partir de la capture réelle, `python3
t1-performance.py`), `maquettes/t2-harmonics-3d.png` (`python3 t2-harmonics-3d.py`), capture d'avant
`maquettes/perf-avant-1440x900.png`.

## Réponse du propriétaire (2026-12-05, lue vers 21 h 35) et version 2 de la maquette n° 1

- Maquette n° 2 (WAVE › HARMONICS en 3D) : « ok pour la maquette 2 » : retenue.
- Maquette n° 1 : « il y a beaucoup trop d'espace libre. Propose-moi d'ajouter des potards pertinents pour cette
  vue. » : version 2 ci-dessous.
- Sans réponse : accord pour FM VOLUME, taille et geste du MONITOR. Non cochés : correctif de CARRIER, menu sans
  identifiant. Hypothèses prises en attendant : FM VOLUME n'est pas ajouté au moteur sans un oui écrit (zone
  protégée) ; MONITOR à la place de SYMBIOTIC CORE, refermé par double-clic (choix recommandés) ; correctif de
  CARRIER et menu pas faits sans accord. Tout est redemandé avec la version 2.

### Version 2 (`maquettes/t1-performance-v2-1440x900.png`, `python3 t1-performance-v2.py`)

Sept commandes ajoutées (repère « + » jaune), toutes des réglages qui existent déjà dans le moteur : leur valeur ne
change pas, le son des projets non plus.

| Commande | Réglage du moteur | Cadre |
|---|---|---|
| DRIVE | `flt.wt.drive` (0 à 36 dB) | WAVETABLE, rangée du filtre |
| DRIVE | `flt.fm.drive` (0 à 36 dB) | FM // TONE, rangée du filtre |
| DRIVE | `flt.gl.drive` (0 à 36 dB) | GLOBAL, rangée du filtre |
| SYNC | `wt.sync` (Off, Hard, Soft ; la source reste dans SOUND DESIGN) | WAVETABLE, à côté de COARSE et FINE |
| MODE | `cross.audio.mode` (Mix, Crossfade, Ring, AM) | MIX, cadre nouveau avec BALANCE |
| AMOUNT | `cross.audio.amount` (sans effet en mode Mix) | MIX |
| LIMITER | `out.limiter` (interrupteur, OFF par défaut) | OUTPUT, à côté d'OUT GAIN |

Retouches de place : WT CHAR remonte à côté de SYNC ; WT FILTER TYPE passe sous le pavé XY ; FB RESET passe à côté de
FM FDBK (FM // TONE sur cinq colonnes) ; BALANCE rejoint MODE et AMOUNT dans MIX. Restent dans SOUND DESIGN : CEILING
du limiteur (place) et AM DIR (direction du mode AM).

## Réponse du propriétaire sur la version 2 (2026-12-05, lue vers 21 h 53) et version 3

- Boutons ajoutés de la version 2 : « ok pour toutes tes propositions, mais ce n'est pas suffisant, il reste beaucoup de
  place ; je veux encore des nouveaux contrôles qui ont un impact direct sur le son. L'idée du cadre PERFORMANCE c'est
  d'y mettre les contrôles permettant d'avoir un effet direct sur le son en live. » Disposition : « voir ma réponse
  précédente ».
- FM VOLUME : « Oui, j'autorise (Recommandé) » : accord écrit pour ajouter ce réglage au moteur (`source/` et `plugin/`),
  0 dB par défaut.
- Cochés : MONITOR à la place de SYMBIOTIC CORE ; MONITOR refermé par double-clic ; correctif de CARRIER ; menu sans
  identifiant.

**Correction de Claude** : le DRIVE d'un filtre n'agit que sur le type F3 NONLINEAR (`source/dsp/Filters.cpp`, la
saturation n'est appliquée qu'à ce type) ; avec les autres types il resterait grisé. La version 3 le range donc parmi les
réglages du type F3 ci-dessous.

### Version 3 (`maquettes/t1-performance-v3-1440x900.png`, `python3 t1-performance-v3.py`)

Après chaque menu TYPE (trois filtres, trois distorsions), les réglages du type choisi (repère « ◆ ») ; quand le type est
OFF, les réglages du premier type, inactifs (capuchon rouge, comme CUTOFF et RES aujourd'hui). FM et GLOBAL passent sur six colonnes (grille
de 72 px du plugin). Dans WAVETABLE, le pavé XY laisse la place à un seul ◆ de distorsion.

| Type de filtre | ◆ 1 | ◆ 2 |
|---|---|---|
| OFF | MODE (inactif) | FLT MIX (inactif) |
| F1 Multimode | MODE (LP12, LP24, BP12, BP24, HP12, HP24, NOTCH) | FLT MIX |
| F2 Comb | FDBK | DAMP |
| F3 Nonlinear | MODE (LP, BP, HP) | DRIVE |
| F4 Modal | DECAY | BRIGHT |

| Type de distorsion | ◆ 1 | ◆ 2 | ◆ 3 |
|---|---|---|---|
| OFF | DRIVE (inactif) | FOLD (inactif) | SYM (inactif) |
| N1 Asymmetric Wavefolder | DRIVE | FOLD | SYM |
| D1 Variable Rate Crusher | BITS | RATE | JITTER |
| Y1 Transient Destroyer | TRANS | THRESH | RATIO |
| S1 Ring/Frequency Shifter | MODE (RING, SHIFT) | FREQ | SHIFT |
| N2 Feedback Waveshaper | FDBK | DLY | SELF OSC |
| D2 Glitch Buffer | SIZE | SPEED | FREEZE |
| Y2 Envelope Shaper | DEPTH | SENS | REL |
| S2 Spectral Freeze | FREEZE | BLUR | SHIFT |

Nouveau aussi : CAR WAVE (forme d'onde de l'opérateur porteur de la route principale, celle de FM INDEX), en haut à droite
de FM // TONE. Les libellés suivront la nomenclature de SOUND DESIGN (`R2-CONTROL-LABELS-R1.csv`).

## Réponse du propriétaire sur la version 3 (2026-12-05, lue vers 22 h 07) et version 4

- Réglages du type choisi : « oui, mais agrandis le cadre XY dans WAVETABLE, je veux que ce soit un carré. Le fait
  d'agrandir ce cadre permettra de réorganiser les potards de ce cadre pour qu'il n'y ait plus d'espace libre. »
- CAR WAVE : « Oui (Recommandé) ». Disposition : « Oui, on construit (Recommandé) ».

### Version 4 (`maquettes/t1-performance-v4-1440x900.png`, `python3 t1-performance-v4.py`)

- WAVETABLE : cadre XY carré de 238 px sur trois rangées (aujourd'hui 172 x 238), pavé carré de 152 px (aujourd'hui
  124 x 151) ; à sa droite, trois colonnes : X, Y, WT Z / LEVEL, COARSE, FINE / SYNC, WT CHAR, + CHAR MODE
  (`wt.char_mode` : QUANTIZE, BIT REDUCE, SAMPLE HOLD, ce que fait WT CHAR) ; dessous, sur six colonnes, la rangée du
  filtre (menu, CUTOFF, RES, ◆, ◆) et celle de la distorsion (TYPE, MIX, GAIN, ◆, ◆, ◆). Plus aucune case vide.
- Contrainte à 1440 x 900 (taille minimale) : ces cinq rangées prennent 27 px au PRISM, qui grandit de 20 % au lieu
  d'un tiers ; CARRIER pareil, pour garder les deux colonnes alignées.
- FM : la rangée gagnée à droite va à OPERATORS : forme d'onde de chaque opérateur (OP1 à OP4 WAVE, `op*.wave`). CAR
  WAVE ferait alors doublon avec l'une d'elles ; sa case reçoit MOD TYPE (`op*.mode` de la porteuse de la route
  principale : PM, LINEAR FM, THROUGH-ZERO FM, EXPONENTIAL FM).

## Réponse du propriétaire sur la version 4 (2026-12-05, lue à 22 h 13)

« Oui, 20 % (Recommandé) » ; OP1 à OP4 WAVE et MOD TYPE : « Oui (Recommandé) » ; CHAR MODE : « Oui (Recommandé) ».
La version 4 est la maquette de référence du lot ; construction lancée (« on construit », 22 h 07).

## Construction (2026-12-05, à partir de 22 h 13)

Cahier des charges : `CAHIER-DES-CHARGES.md` (critères écrits avant mesure, §8).

- **Moteur (T-1)** : FM VOLUME (`fm.volume`, dB, −48 à +6, 0 par défaut, format d'état 6) ; 0 dB est un gain de 1
  exact, son des projets existants identique au bit près (RT-FMVOL-01, RT-FMVOL-02).
- **Page (T-2 à T-5)** : `ui/PerformanceV2.cpp` (composition de la version 4, réglages du type choisi, MOD TYPE, OP1 à
  OP4 WAVE, CHAR MODE, SYNC, MIX, OUTPUT, plus de poignées de macro) ; `ui/PerfScreens.cpp` (PRISM en 3D, correctif
  CARRIER) ; `ui/Monitors.cpp` (MONITOR agrandi au double-clic, pavé XY carré) ; `ui/Components.cpp` (titre du menu du
  clic droit sans identifiant interne).
- **Bulles (T-6)** : quatre textes validés le 2026-12-05 à 23 h 00 (« Oui, tout valider (Recommandé) »).
- **Bancs (T-7)** : `tests/wrapper/R2TTests.cpp` (RT-CTL-01, RT-CTX-01, RT-LAY-01, RT-LAY-03, RT-SIZE-01, RT-MON-01,
  RT-PRISM-01, RT-CAR-01, RT-MENU-01, RT-GRIP-01) et `tests/core/test_r2t.cpp` (RT-FMVOL-01, RT-FMVOL-02).
- **Bancs existants** : retirés (`T-RETIRED-CRITERIA.csv` : RK-CTL-01, RK-LAY-01, RK-LAY-03, chacun avec son
  remplaçant) ; repris (`T-REPRISES-DES-BANCS.csv` : fondement et exigence de chaque reprise, aucune exigence abaissée) ;
  libellés ajoutés (`T-LABEL-ADDITIONS.csv`, 25 occurrences validées) et retirés (`T-RETIRED-OCCURRENCES.csv`, 18
  occurrences de la PERFORMANCE de R2-K) ; dénominateurs de couverture republiés (`T-COVERAGE-DENOMINATORS.csv`).
- **Produit corrigé pendant la reprise** : le réseau de SOUND DESIGN › ENGINES laissait une liaison sans étiquette à
  1440 x 900 (Recursive Stack, OP4 → OP3) ; `computeNetworkLayout` essaie désormais, en dernier recours, les mêmes poses
  avec les boucles après les arcs (une pose qui étiquetait déjà tout ne change pas). RI-NET-02 : 0 liaison sans
  étiquette sur 112 (et 0 sur 56 à 960 x 640).

## Clôture (2026-12-06)

- CI macOS verte (3 sur 3) sur 2b594868 : ZC-03, D2R-03 et ST-02 PASS (son des projets existants identique au bit près).
- Essai de Claude dans Reason (2026-12-06, vers 7 h 10) : ancien projet chargé à FM VOLUME 0 dB ; réglages du type choisi
  (F2 COMB, N2 FB SHAPER) ; MONITOR agrandi puis refermé ; PRISM en 3D ; CARRIER stable sur une note tenue ; titres des
  menus du clic droit sans identifiant ; MOD TYPE ; son en sortie. Constat : DRONE tient une note, il ne la déclenche pas.
- Essai du propriétaire : **« tout est ok »** (2026-12-06, 8 h 02). Lot clos.

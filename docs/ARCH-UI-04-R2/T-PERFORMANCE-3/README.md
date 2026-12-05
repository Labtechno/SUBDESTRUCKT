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

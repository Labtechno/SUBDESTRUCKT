# Lot U1 — Inventaire de SOUND DESIGN (état du 17 décembre 2026)

*Étape 1 du lot U1, dressée par le chef de projet. Sources : `ui/SoundDesignV2.cpp`, `ui/FmInteractionPanel.cpp`,
`ui/MatrixPage.cpp`, `ui/ModEditors.cpp`, `ui/CurveEditors.cpp`, `ui/FlowPanel.cpp`, la table des 782 paramètres
(`source/core/ParamTable.inc`) et les captures 1 440 × 900 du 13 décembre
([`retour-menus-2026-12-13/`](../DA-CYBERNETIC-DAY/retour-menus-2026-12-13/)), seules captures postérieures au retour
aux menus. Depuis, MATRIX compte en plus les quatre sources TENSOR A à D.*

Cet inventaire est le contrat du lot : chaque élément listé doit rester accessible dans la nouvelle organisation.

## 0. Vue d'ensemble

SOUND DESIGN compte six pages, choisies par une rangée d'onglets : WAVETABLE, FM, CROSS, PROCESS, MODULATION, MATRIX.
Zone utile à 1 440 × 900 : environ 1 420 × 780 px sous la rangée d'onglets.

| Page | Réglages continus | Choix multiples | Interrupteurs | Actions et affichages |
|---|---|---|---|---|
| WAVETABLE | 12 | 15 | 2 | liste de banques ; affichage de l'ordre effectif des transformations |
| FM | 4 × 10 + 1, plus 16 intensités | 4 × 6 + 1 | 4 × 2 | réseau « Qui transforme qui ? », éditeur de connexion, structures de départ |
| CROSS | 47 | 5 | 39 leviers | CROSS RESET ; schéma WT ⇄ FM |
| PROCESS | par chaîne : 18 + 2 × 45 | par chaîne : 7 + 2 × 8 | par chaîne : 2 + 2 × 4 ; LIMITER | SIGNAL FLOW, EXCITE, CAPTURE, rappel de l'ordre des modules ; seuls les réglages du type actif sont montrés |
| MODULATION | 5 enveloppes, 4 LFO, aléatoire, chaos, 3 suiveurs | 14 + 12 | 5 + 8 | éditeurs de courbes, zoom −/+ et « Tout voir », OPTIONS des LFO |
| MATRIX | 64 liaisons (état du morceau) | — | — | cartes ou table, filtres, recherche, éditeur, réseau des 37 sources |

## 1. WAVETABLE — 29 paramètres et un sélecteur de banque

| Cadre actuel | Contenu |
|---|---|
| CHOISIR & PARCOURIR | banque (liste) ; X, Y ; AXE X : X BOUND, X MORPH ; AXE Y : Y BOUND, Y MORPH ; LECTURE : INTERP, RENDER |
| TRANSFORMER | Z ; ZA et ZB : TYPE, DEPTH, CURVE, SHAPE ; ORDER, KEEP F0, GAIN CMP ; affichage EFFECTIVE Z ORDER |
| ACCORDER & DOSER | ACCORD & DÉPART : COARSE, FINE, PH MODE, PHASE, SYNC, SRC ; CARACTÈRE : PROFILE, CHAR ; NIVEAU DANS LE MIX : LVL |

Ordre réel du moteur, à ne pas contredire : spectral → phase → lecture → forme ; ORDER (A>B, B>A) n'agit qu'entre deux
transformations du même domaine.

## 2. FM — 4 opérateurs, réseau et réglages communs

- **Réseau** « QUI TRANSFORME QUI ? » : quatre opérateurs, flèches de modulation, intensité au survol ; création d'une
  liaison par glissement.
- **CONNEXION** : SOURCE et TRANSFORME (listes), INTENSITÉ (16 profondeurs `fm.matrix`), RETIRER.
- **STRUCTURE DE DÉPART** : liste de structures, aperçu, APPLIQUER.
- **Réglages communs** : GRAIN GLOBAL (`fm.char_master`), DÉPART DES BOUCLES (`fm.fb_mode`, 2 choix). `fm.volume` n'est
  pas sur cette page.
- **Par opérateur (18)** : ACCORD : TUNING (2), RATIO, FIXED, COARSE, FINE, OFFSET ; SOURCE : WAVE (9), WT X, WT Y ;
  INTERACTIONS : MOD (4), COUPL. (2), CHAR ; DÉPART : PH MODE (3), SYNC (2), ENABLE ; VERS LE MIX : LVL, PAN, MUTE.

## 3. CROSS — 52 paramètres et une action

MODULATION CROISÉE : CROSS LVL, DIR (3), CROSS RESET. WT → FM : WT→FM et quatre profondeurs WT→OP1 à OP4, chacune avec
son levier. Bus des opérateurs : OP1 W à OP4 W, BUS MODE (2). FM → WT : FM→WT et matrice de 5 sources (OP1 à OP4, BUS)
× 7 destinations (WT audio, FREQ, X, Y, Z, LEVEL, CHAR), soit 35 profondeurs avec levier ; FREQ MODE (3) pour la seule
colonne FREQ. CROSS AUDIO : MODE (4), AMOUNT, AM DIR (2).

## 4. PROCESS — trois chaînes, sortie et actions

- **SIGNAL FLOW** : WT et FM en parallèle, CROSS AUDIO, chaîne GLOBAL, gain, sortie ; clic sur FLT ou DST pour choisir le
  type.
- **WT CHAIN, FM CHAIN, GLOBAL CHAIN** : FILTER (TYPE, 5 choix, puis les réglages du type actif), DESTRUCT 1 et DESTRUCT 2
  (TYPE, 9 choix, puis les réglages du type actif, avec ARM quand il existe).
- **Filtre, 27 paramètres par chaîne** : types F1 à F4 ; POS (2), STEREO (2), F1 MODE (7), F3 MODE (3), MODAL (4), EXC
  (3) ; MODES (entier), FREEZE, ARM ; F4 Modal porte 16 réglages.
- **Destruction, 57 paramètres par emplacement** : huit algorithmes (N1, D1, Y1, S1, N2, D2, Y2, S2), avec leurs choix
  (D1 MODE et HOLD, S1 MODE et CARRIER, D2 FB MODE, Y2 DETECT, S2 FFT) et interrupteurs (SELF OSC, FREEZE).
- **SORTIE & ACTIONS** : OUTPUT SAFETY (LIMITER, CEILING), EXCITE, CAPTURE, rappel « ORDRE DES MODULES » (PRE et POST).

## 5. MODULATION

- **Cinq enveloppes** (AMP, WT, FM, AUX1, AUX2) : DLY, ATK, HOLD, DEC, SUS, REL (VEL pour AMP), courbes des segments
  réglées dans l'éditeur, CURVE (2), TRIG (3), LOOP (2, sauf AMP), SYNC ; zoom −/+ et « Tout voir » par enveloppe.
- **Quatre LFO** : SHAPE (8), RATE, SYNC, PHASE, DIV (15), RETRIG (2) ; OPTIONS remplace ces six réglages par DELAY,
  RISE, SMOOTH, ONE SHOT ; forme Custom dessinée.
- **RANDOM · CHAOS · FOLLOW** : S&H RATE, SMOOTH ; RATE du chaos ; trois suiveurs (WT, FM, GLOBAL) avec ATK et REL.
- Assignation des sources par clic droit (poignées DRAG retirées le 7 décembre).

## 6. MATRIX

CARTES ou TABLE ; filtres ALL, ACTIVE, INACTIVE, MODULATED ; recherche ; EDITER, + Add link ; 64 liaisons au plus ;
réseau MODULATION · NEURAL : 37 sources (MIDI 8, ENV 5, LFO 4, RANDOM/CHAOS 3, MACRO 4, FOLLOWER 3, Y2 6, TENSOR 4) et
familles de destinations (WT, FM, CROSS, DST, FLT, ENV/LFO, OUT) ; éditeur avancé repliable (courbe Custom,
Control/Audio, lissage, verrouillage).

## 7. Choix multiples : ce qui peut devenir un sélecteur rotatif

Règles par défaut du cadrage, à confirmer sur la première maquette : 3 à 5 options, sélecteur rotatif ; 2 options,
bascule ; plus de 5 options, liste ; banques, presets et tables d'ondes, listes.

| Page | 3 à 5 options : sélecteur rotatif | 2 options : bascule | Plus de 5 : liste |
|---|---|---|---|
| WAVETABLE | X BOUND, Y BOUND, X MORPH, Y MORPH (3) ; PH MODE (4) ; SYNC (3) ; SRC (5) ; PROFILE (3) ; ZA CURVE, ZB CURVE (4) | INTERP, RENDER, ORDER | ZA TYPE, ZB TYPE (9) ; banque |
| FM | MOD (4) ; PH MODE (3), par opérateur | TUNING, COUPL., SYNC ; DÉPART DES BOUCLES | WAVE (9) ; structures |
| CROSS | DIR (3) ; FREQ MODE (3) ; CROSS AUDIO MODE (4) | BUS MODE, AM DIR | — |
| PROCESS | FILTER TYPE (5) ; F3 MODE (3) ; MODAL (4) ; EXC (3) ; S1 CARRIER (3) ; S2 FFT (4) | POS, STEREO, D1 MODE, D1 HOLD, S1 MODE, D2 FB MODE, Y2 DETECT | DESTRUCT TYPE (9) ; F1 MODE (7) |
| MODULATION | TRIG (3) | CURVE, LOOP, RETRIG | SHAPE (8) ; DIV (15) |

## 8. Constats utiles à la refonte

- **Place perdue** : WAVETABLE (grands boutons X, Y, Z et LVL, bas des colonnes vide) ; PROCESS (chaînes sur OFF :
  cartes vides et moitié basse inoccupée) ; MATRIX sans liaison (colonne vide).
- **Pages denses** : FM (quatre cartes de 18 réglages) et MODULATION (cinq enveloppes et quatre LFO) ; CROSS (matrice de
  35 profondeurs à petits boutons).
- **Menus actuels** : boutons soulignés qui ouvrent une liste ; la valeur n'est visible qu'une fois choisie. Un sélecteur
  rotatif montre toutes les options autour du bouton : plus lisible, mais plus large ; c'est la place qui avait manqué
  le 9 décembre.
- **Textes** : mélange de français et d'anglais (« + Add link », « Filter source / dest... », « applies to the FREQ
  column ») ; la traduction reste le choix n° 8, reporté.
- **Défaut d'affichage** : le titre « STRUCTURE DE DÉPART » de FM s'affiche « STRUCTURE DE DÃ}PART » (encodage du texte).

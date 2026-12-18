# WAVETABLE · Bulles d’aide FR et EN

**A2 · Temps 2 · Validé le 18 décembre 2026** — W019 adopté, notes de Z simplifiées et cas incertains tranchés.

Les trois onglets gardent leur nom anglais dans les deux langues. La première section regroupe les gestes communs. Les suivants se lisent dans l’ordre des [32 éléments de WAVETABLE](U1-PLAN/INVENTAIRE.md#WAVETABLE). Les titres en gras et les phrases qui les suivent forment les bulles. Les repères et les statuts restent dans ce document.

- **Repris** — titre et phrase identiques au [catalogue validé](../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv). La ligne de geste dépend de la commande.
- **Modifié** — adaptation proposée pour WAVETABLE. Le texte d’origine reste disponible ailleurs.
- **Nouveau** — aide ajoutée à cette page, y compris les reprises de l’[annexe TEXTES](U1-PLAN/TEXTES.md) et les légendes des maquettes. Les décisions finales figurent dans le [complément](CONSIGNE-CODEX-U1-A2.md).

Pour relire les nouveautés en priorité, voir les gestes, la carte, l’ordre de Z (W019 et W022), l’avertissement W023, les deux pastilles ILLUSTRATION et les états incertains en fin de document.

## Navigation et gestes

| Repère et statut | Français | English |
|---|---|---|
| Accès · **WAVETABLE** <br> `ui.sd.tab.wavetable` <br> repris | **onglet WAVETABLE** — Choisit la banque et organise la lecture X/Y, les transformations Z, l'accord et le niveau de la table d'ondes. | **WAVETABLE tab** — Choose the bank and configure X/Y playback, Z transforms, wavetable tuning and level. |
| Sous-onglet 1 · **nouveau** | **TABLE & POSITION** | **TABLE & POSITION** |
| Sous-onglet 2 · **nouveau** | **TRANSFORM** | **TRANSFORM** |
| Sous-onglet 3 · **nouveau** | **TUNE & LEVEL** | **TUNE & LEVEL** |

Les trois sous-onglets ont seulement leur titre et la ligne de geste des onglets. Les commandes générales au-dessus de WAVETABLE conservent leurs aides.

### Pied de la bulle

| Repère et statut | Français | English |
|---|---|---|
| Onglets <br> `gest.tabs` · repris | Clic : ouvrir · Flèches gauche / droite : onglet voisin | Click: open · Left / Right arrows: next tab |
| W001 · banque <br> `gest.bank` · repris | Clic : liste · Flèches : banque précédente / suivante | Click: list · Arrows: previous / next bank |
| W010 et W011 · listes A et B <br> `gest.choice` · repris | Clic : liste · Flèches : précédent / suivant · Suppr : valeur par défaut · Clic droit : liste | Click: list · Arrows: previous / next · Delete: default · Right-click: list |
| Boutons continus et valeurs <br> `gest.knob` · repris | Glisser · Maj+glisser : fin · Molette · Double-clic : valeur par défaut · Double-clic sur la valeur : la saisir · Clic droit : menu | Drag · Shift+drag: fine · Wheel · Double-click: default · Double-click the value: type it · Right-click: menu |
| Modulation, si disponible <br> `gest.knob_mod` · repris | Alt+glisser : profondeur de la modulation · Maj+Alt+clic : Bipolar / Unipolar | Alt+drag: modulation depth · Shift+Alt+click: Bipolar / Unipolar |
| Sélecteurs à crans <br> `gest.u1_detent` · **modifié** | Tournez pour choisir un cran. Clic droit pour ouvrir la liste. Utilisez les flèches pour changer de cran et Suppr pour revenir au réglage par défaut. | Turn to select a step. Right-click to open the list. Use the arrow keys to change steps and Delete to restore the default. |
| Carte <br> `gest.u1_map` · **nouveau** | Cliquer sur une case ou glisser le poulpe pour placer X et Y | Click a cell or drag the octopus to set X and Y |
| WAVE, HARMONICS et 3D <br> **nouveau** | Cliquez sur une vue ou choisissez-la avec les flèches. | Click a view or use the arrow keys to select it. |

**Répartition des gestes** d’après les [lignes validées](../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv) et les [décisions Q10 et Q10b](CONSIGNE-CODEX-U1-A2.md).

- Crans — W004 à W009, W014, W017, W019 à W021, W026, W028, W029 et W031. Les noms à droite servent de repères. La liste reste accessible au clavier. Le clic droit remplace le clic simple pour la liste de ces 15 sélecteurs.
- Boutons continus — W002, W003, W012, W013, W015, W016, W018, W024, W025, W027, W030 et W032. Sur X et Y, Maj+glisser affine le réglage. Le double-clic sur le bouton rétablit sa valeur par défaut. Sur la valeur, il permet la saisie.
- La carte garde uniquement le clic sur une case et le glissement du poulpe. Sa ligne de geste accompagne le corps « Carte des ondes ». Sur une case, le texte du clic la remplace. Les écrans, étapes, légendes, voyants et jauges se lisent sans geste.

## 1 · TABLE & POSITION

[Maquette V3](maquettes/U1-WAVETABLE-ONGLET1-V3.png) · TABLE, X AXIS, Y AXIS et TABLE READ

| Repère et statut | Français | English |
|---|---|---|
| W001 · **TABLE** <br> `ui.sd.bank` <br> repris | **banque de la table d'ondes** — Choisit la banque de formes d'onde lue par la table d'ondes et par les opérateurs dont WAVE est sur WT ; elle est enregistrée avec le preset, et les banques d'usine ne se modifient pas. | **wavetable bank** — Picks the bank of waveforms read by the wavetable and by the operators whose WAVE is WT; it is saved with the preset, and factory banks cannot be edited. |
| W002 · **X** <br> `wt.x` <br> repris | **position X dans la table d'ondes** — Fait défiler les formes d'onde de la banque sur l'axe X : la principale source de mouvement du timbre. | **wavetable position X** — Moves through the waveforms of the bank along the X axis: the main source of timbre motion. |
| W003 · **Y** <br> `wt.y` <br> repris | **position Y dans la table d'ondes** — Se déplace dans la banque sur l'axe Y ; avec X, choisit la forme d'onde lue dans la grille (sans effet si la banque n'a qu'une rangée). | **wavetable position Y** — Moves through the bank along the Y axis; with X, picks the waveform read in the grid (no effect if the bank has a single row). |
| W004 · **X BOUND** <br> `wt.x_bound` <br> repris | **bord X de la table d'ondes** — Ce qui se passe quand X, avec sa modulation, dépasse le bout de la banque : CLAMP reste sur la dernière forme, WRAP repart de l'autre bout, MIRROR revient en arrière. | **wavetable X edge** — What happens when X, with its modulation, goes past the end of the bank: CLAMP stays on the last waveform, WRAP starts again from the other end, MIRROR comes back. |
| W005 · **X MORPH** <br> `wt.x_morph` <br> repris | **morphing X de la table d'ondes** — Passage d'une forme d'onde à la voisine quand X avance : LIN les fond, STEP saute sans fondu, SPECTRAL mélange leurs harmoniques plutôt que leurs formes. | **wavetable X morphing** — How one waveform turns into the next as X moves: LIN crossfades them, STEP jumps with no fade, SPECTRAL blends their harmonics rather than their shapes. |
| W006 · **Y BOUND** <br> `wt.y_bound` <br> repris | **bord Y de la table d'ondes** — Ce qui se passe quand Y, avec sa modulation, dépasse le bout de la banque : CLAMP reste sur la dernière forme, WRAP repart de l'autre bout, MIRROR revient en arrière ; sans effet si la banque n'a qu'une rangée. | **wavetable Y edge** — What happens when Y, with its modulation, goes past the end of the bank: CLAMP stays on the last waveform, WRAP starts again from the other end, MIRROR comes back; no effect if the bank has a single row. |
| W007 · **Y MORPH** <br> `wt.y_morph` <br> repris | **morphing Y de la table d'ondes** — Passage d'une forme d'onde à la voisine quand Y avance : LIN les fond, STEP saute sans fondu, SPECTRAL mélange leurs harmoniques plutôt que leurs formes ; sans effet si la banque n'a qu'une rangée. | **wavetable Y morphing** — How one waveform turns into the next as Y moves: LIN crossfades them, STEP jumps with no fade, SPECTRAL blends their harmonics rather than their shapes; no effect if the bank has a single row. |
| W008 · **INTERP** <br> `wt.interp` <br> repris | **interpolation de la table d'ondes** — Façon de lire la forme d'onde entre deux points mémorisés : LIN en ligne droite, CUBIC en courbe, un peu plus lisse. | **wavetable interpolation** — How the waveform is read between two stored points: LIN in a straight line, CUBIC along a curve, slightly smoother. |
| W009 · **RENDER** <br> `wt.render` <br> repris | **rendu de la table d'ondes** — CLEAN limite les harmoniques à ce que la note jouée permet, sans repliement ; RAW lit la forme entière, plus brute, avec du repliement (aliasing) dans l'aigu. | **wavetable rendering** — CLEAN limits the harmonics to what the played note allows, with no aliasing; RAW reads the full waveform, rawer, with aliasing in the high range. |

### WAVE MAP et WAVE

| Repère et statut | Français | English |
|---|---|---|
| Carte, cases, poulpe · **nouveau** | **Carte des ondes** — Chaque case représente une onde. Le milieu des yeux du poulpe indique votre réglage X et Y. Pour ajuster un seul axe, utilisez son bouton. | **Wave map** — Each cell represents a wave. The midpoint between the octopus’s eyes shows your X and Y settings. Use the X or Y knob to adjust one axis. |
| Clic sur une case · **nouveau** | **Choix de l’onde** — Un clic place X et Y sur cette onde. Un axe fixe garde sa position. | **Wave selection** — Clicking a cell sets X and Y to that wave. A fixed axis stays in place. |
| Dimensions, barres et voyants · **nouveau** | **Taille de la table** — La taille indique le nombre de colonnes puis de rangées. Dans les grandes tables, des barres ou des points remplacent les petites ondes. | **Table size** — The size shows the number of columns followed by the number of rows. Large tables use bars or dots in place of small waveforms. |
| BASE, EFF et traînée · **nouveau** | **Position** — BASE indique votre réglage. Le point cyan EFF suit la position jouée. La traînée montre le chemin parcouru sous l’effet de la modulation. | **Position** — BASE shows your setting. The cyan EFF dot follows the position being played. The trail shows how modulation moved it. |
| Cases voisines · **nouveau** | **Fondu** — Quand deux ondes se mélangent, les deux cases s’éclairent. | **Crossfade** — When two waves blend, both cells light up. |
| Flèches X et Y, repères BOUND · **nouveau** | **Bords de la table** — Le mur indique l’arrêt, la boucle le retour à l’autre bout et le rebond le changement de sens. Une flèche en pointillé indique un axe sans effet. | **Table edges** — A wall means stop, a loop means wrap around and a bounce means reverse direction. A dotted arrow marks an axis with no effect. |
| Choix de vue, dans les trois onglets · **nouveau** | **Vue de l’onde** — Choisissez WAVE, HARMONICS ou 3D. Une seule vue s’affiche à la fois. | **Wave view** — Choose WAVE, HARMONICS or 3D. One view is shown at a time. |
| WAVE · **nouveau** | **Onde** — Voici la forme de l’onde dans la banque à la position jouée, avant Z. | **Wave** — See the waveform in the bank at the played position, before Z. |
| HARMONICS · **nouveau** | **Harmoniques** — Les barres montrent les 16 premiers harmoniques de cette onde avant Z. | **Harmonics** — The bars show the first 16 harmonics of this wave before Z. |
| 3D · **modifié** d’après `ui.perf.prism` | **Vue 3D** — L’onde apparaît devant et ses 16 premiers harmoniques se déploient en profondeur. Cette vue précède Z. | **3D view** — The wave appears in front, with its first 16 harmonics extending behind it. This view comes before Z. |

La carte reprend la ligne grise sur le clic, la traînée et les bords. La mention de travail TRACER est hors A2. Pour W6, la position jouée tient compte des entrées de CROSS. Pendant un mélange, conserver les positions connues sans inventer un point unique. La forme de la banque reste un aperçu avant Z. Aucune pastille sur W6.

## 2 · TRANSFORM

[Maquette V1](maquettes/U1-WAVETABLE-ONGLET2-V1.png) · TRANSFORMS, AMOUNT BY Z et ORDER AND PRESERVATION

| Repère et statut | Français | English |
|---|---|---|
| W010 · **A · TYPE** <br> `wt.za.type` <br> repris | **transformation ZA** — Dosée par Z et DEPTH : FOLD replie l'onde, WARP tord sa lecture, MUTATION la fait errer, SCATTER brouille ses phases ; TILT, MASK, FOCUS et SHIFT inclinent, creusent, concentrent ou décalent son spectre. | **ZA transform** — Set by Z and DEPTH: FOLD folds the wave, WARP bends how it is read, MUTATION makes it wander, SCATTER scrambles its phases; TILT, MASK, FOCUS and SHIFT tilt, hollow out, focus or shift its spectrum. |
| W011 · **B · TYPE** <br> `wt.zb.type` <br> repris | **transformation ZB** — Dosée par Z et DEPTH : FOLD replie l'onde, WARP tord sa lecture, MUTATION la fait errer, SCATTER brouille ses phases ; TILT, MASK, FOCUS et SHIFT inclinent, creusent, concentrent ou décalent son spectre. | **ZB transform** — Set by Z and DEPTH: FOLD folds the wave, WARP bends how it is read, MUTATION makes it wander, SCATTER scrambles its phases; TILT, MASK, FOCUS and SHIFT tilt, hollow out, focus or shift its spectrum. |
| W012 · **Z** <br> `wt.z` <br> repris | **intensité des transformations Z** — Dose les deux transformations de la table d'ondes choisies dans SOUND DESIGN (ZA et ZB : repli harmonique, déformation de phase…) ; à 0, aucune transformation. | **Z transform amount** — Sets how much of the two wavetable transforms chosen in SOUND DESIGN is applied (ZA and ZB: harmonic fold, phase warp…); at 0, no transform. |
| W013 · **A · DEPTH** <br> `wt.za.depth` <br> repris | **profondeur de la transformation ZA** — Part de la transformation ZA atteinte quand Z est au maximum, de 0 à 1 ; CURVE règle comment elle monte avec Z. | **ZA transform depth** — How much of the ZA transform is reached when Z is at maximum, from 0 to 1; CURVE sets how it builds up with Z. |
| W014 · **A · CURVE** <br> `wt.za.curve` <br> repris | **courbe de la transformation ZA** — Comment ZA monte quand Z avance : LIN régulièrement, EXP lentement puis vite, LOG vite puis lentement, S-CURVE en douceur aux deux bouts. | **ZA transform curve** — How ZA builds up as Z rises: LIN evenly, EXP slowly then fast, LOG fast then slowly, S-CURVE gently at both ends. |
| W015 · **A · SHAPE** <br> `wt.za.shape` <br> repris | **nuance de la transformation ZA** — De -1 à +1 : pente de TILT (à gauche plus sombre), écart des creux de MASK, harmonique mise en avant par FOCUS, sens et taille du décalage de SHIFT, motif de SCATTER ; sans effet sur les autres types. | **ZA transform shape** — From -1 to +1: slope of TILT (left is darker), spacing of the MASK notches, harmonic highlighted by FOCUS, direction and size of the SHIFT, SCATTER pattern; no effect on the other types. |
| W016 · **B · DEPTH** <br> `wt.zb.depth` <br> repris | **profondeur de la transformation ZB** — Part de la transformation ZB atteinte quand Z est au maximum, de 0 à 1 ; CURVE règle comment elle monte avec Z. | **ZB transform depth** — How much of the ZB transform is reached when Z is at maximum, from 0 to 1; CURVE sets how it builds up with Z. |
| W017 · **B · CURVE** <br> `wt.zb.curve` <br> repris | **courbe de la transformation ZB** — Comment ZB monte quand Z avance : LIN régulièrement, EXP lentement puis vite, LOG vite puis lentement, S-CURVE en douceur aux deux bouts. | **ZB transform curve** — How ZB builds up as Z rises: LIN evenly, EXP slowly then fast, LOG fast then slowly, S-CURVE gently at both ends. |
| W018 · **B · SHAPE** <br> `wt.zb.shape` <br> repris | **nuance de la transformation ZB** — De -1 à +1 : pente de TILT (à gauche plus sombre), écart des creux de MASK, harmonique mise en avant par FOCUS, sens et taille du décalage de SHIFT, motif de SCATTER ; sans effet sur les autres types. | **ZB transform shape** — From -1 to +1: slope of TILT (left is darker), spacing of the MASK notches, harmonic highlighted by FOCUS, direction and size of the SHIFT, SCATTER pattern; no effect on the other types. |
| W019 · **ORDER** <br> `wt.z_order` <br> **modifié** | **ordre des transformations Z** — A>B applique A puis B. B>A fait l’inverse. Les deux transformations doivent agir à la même étape. La chaîne de Z montre leur ordre. | **Z transform order** — A>B applies A first, then B. B>A reverses the order. Both transforms must act at the same stage. Z CHAIN shows their order. |
| W020 · **KEEP F0** <br> `wt.z_fund` <br> repris | **fondamentale préservée** — ON : TILT, MASK, FOCUS, SHIFT et SCATTER laissent la fondamentale intacte, et SPECTRAL MUTATION garde la hauteur ; OFF : la fondamentale peut faiblir ou changer, et la hauteur dériver avec SPECTRAL MUTATION. | **keep fundamental** — ON: TILT, MASK, FOCUS, SHIFT and SCATTER leave the fundamental untouched, and SPECTRAL MUTATION keeps the pitch; OFF: the fundamental can weaken or change, and the pitch can drift with SPECTRAL MUTATION. |
| W021 · **GAIN CMP** <br> `wt.z_gain` <br> repris | **compensation de volume des transformations Z** — ON : corrige le volume quand les transformations Z le font monter ou baisser (correction limitée à ±12 dB) ; OFF : le volume suit la transformation. | **Z gain compensation** — ON: corrects the volume when the Z transforms raise or lower it (correction limited to ±12 dB); OFF: the volume follows the transform. |

**W019** — Le titre est repris. La phrase proposée remplace le renvoi à l’ancien écran « sous les opérateurs » par la chaîne de Z de cette page. La référence reste `wt.z_order`. Les autres phrases de paramètres gardent leurs abréviations validées. LIN, STEP, EXP et LOG désignent LINEAR, STEPPED, EXPONENTIAL et LOGARITHMIC. Dans TUNE & LEVEL, RETRIG, RAND et INT correspondent à RETRIGGER, RANDOM et INTERNAL. PH QUANT, BIT RED et S&H correspondent à PHASE QUANTIZE, BIT REDUCE et SAMPLE HOLD. Les valeurs à l’écran suivent les noms complets du registre.

Pour comparaison, voici la phrase validée de W019, conservée ici et remplacée par W019 sur cette page.

- FR · A>B applique ZA puis ZB, B>A l'inverse, mais seulement quand les deux agissent au même stade (harmoniques, lecture ou repli) ; sinon l'ordre est fixe, comme le montre l'écran EFFECTIVE Z ORDER sous les opérateurs.
- EN · A>B applies ZA then ZB, B>A the reverse, but only when both act at the same stage (harmonics, reading or folding); otherwise the order is fixed, as the EFFECTIVE Z ORDER display under the operators shows.

### W022 · Z CHAIN · ACTUAL ENGINE ORDER

| Repère et statut | Français | English |
|---|---|---|
| Chaîne et flèches · **nouveau** | **Chaîne de Z** — Suivez l’onde dans l’ordre du moteur. Le TYPE de A et de B détermine leur étape. | **Z chain** — Follow the wave in engine order. The TYPE of A and B determines their stage. |
| START · **nouveau** | **Départ** — La chaîne commence avec l’onde choisie par X et Y. | **Start** — The chain starts with the wave selected by X and Y. |
| SPECTRAL · **nouveau** | **Harmoniques** — Cette étape transforme les harmoniques de l’onde. | **Harmonics** — This stage changes the harmonics of the wave. |
| PHASE · **nouveau** | **Phase** — Cette étape déplace le point de lecture dans l’onde. | **Phase** — This stage shifts the reading position within the wave. |
| READ · **nouveau** | **Lecture** — Retrouvez INTERP et RENDER dans TABLE & POSITION. | **Read** — Find INTERP and RENDER in TABLE & POSITION. |
| SHAPE · **nouveau** | **Forme** — Harmonic Fold replie l’onde à cette étape. | **Shape** — Harmonic Fold folds the wave at this stage. |
| A et B, cases en pointillé · **nouveau** | **Emplacements** — Les lettres montrent où se placent A et B. Une case en pointillé indique les choix possibles à une étape inutilisée. | **Slots** — The letters show where A and B belong. Dotted boxes list the choices available at an unused stage. |
| Jauges A et B, courbes et points · **nouveau** | **Dosage par Z** — Chaque jauge indique la dose de A ou de B. Le tracé montre la réponse à Z selon CURVE. Le point indique Z sur la courbe. | **Amount by Z** — Each meter shows the amount of A or B. The plot shows how the amount responds to Z for the selected CURVE. The dot marks Z on the curve. |
| ORDER AND PRESERVATION, pointillés · **nouveau** | **Ordre** — Le pointillé indique ce qui reste sans effet. ORDER agit dans une même étape et SHAPE dépend du TYPE. | **Order** — A dotted outline means no effect here. ORDER works within one stage and SHAPE depends on TYPE. |
| BASE et EFF · **nouveau** | **Dosage** — BASE montre le réglage choisi. EFF tient compte de la modulation. Une dose à zéro peut remonter pendant le jeu. | **Amount** — BASE shows your setting. EFF includes modulation. An amount of zero can rise as you play. |
| BEFORE Z et AFTER Z, trois vues · **nouveau** | **Avant et après Z** — Comparez la même onde de référence avant Z en gris et après Z en cyan. | **Before and after Z** — Compare the same reference wave before Z in grey and after Z in cyan. |
| ILLUSTRATION · Z5 · **nouveau** | **ILLUSTRATION** — l’effet des réglages sur une onde type, pas le son du moment | **ILLUSTRATION** — effect of the settings on a reference wave, not the current sound |

Les trois lignes grises de TRANSFORM passent dans les aides de la chaîne, des jauges et de l’ordre. La pastille Z5 concerne les dessins de la chaîne et la comparaison, quelle que soit la vue choisie. L’ordre affiché dépend des types choisis. Les doses EFF de Z3 sont relevées après CROSS, sans pastille. Une dose calculée ne suffit pas à déclarer actif un TYPE sur OFF.

### W023 · Avertissement SPECTRAL

Seulement si A ou B se trouve dans SPECTRAL, ajouter la ligne courte sous **acts on the harmonics** et compléter la bulle de cette étape. Cette indication est propre à la chaîne de Z.

| Repère et statut | Français | English |
|---|---|---|
| Ligne courte · **nouveau** | modulation très rapide adoucie | very fast modulation smoothed |
| Explication · **nouveau** | **Modulation rapide** — Les variations très rapides de Z sont adoucies. | **Fast modulation** — Very fast changes to Z are smoothed. |
| Phrase intégrale du produit · reprise dans les deux langues | Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated). | Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated). |

Conserver la phrase intégrale à la fin de la bulle et dans la description accessible, y compris en français. La version française de la ligne courte sert à la relecture. Seul l’anglais apparaît sur la face avant.

### Détail de l’ordre dans W022

Variantes de la [note actuelle](../../ui/SoundDesignView.cpp), avec l’avertissement intégral dans la bulle et la description accessible de SPECTRAL quand A ou B y figure. Les précisions françaises ci-dessous accompagnent l’ordre constaté.

| Repère et statut | Français | English |
|---|---|---|
| Étapes différentes · FR **nouveau**, EN **modifié** | A et B agissent à des étapes différentes. L’ordre est fixe. ORDER reste sans effet. | A and B act at different stages: the order is fixed, ORDER has no effect. |
| Même étape, A>B · FR **nouveau**, EN **modifié** | Dans cette étape, A passe avant B. | In this stage, A comes before B. |
| Même étape, B>A · FR **nouveau**, EN **modifié** | Dans cette étape, B passe avant A. | In this stage, B comes before A. |
| Un seul TYPE choisi · FR **nouveau**, EN **modifié** | Une seule transformation est choisie. ORDER reste sans effet. | Only one transform is selected: ORDER has no effect. |

Le cas de deux TYPE sur OFF est isolé en fin de document. L’ordre des étapes reste SPECTRAL, PHASE, READ, SHAPE. Aucune transformation A ou B ne se place dans READ.

## 3 · TUNE & LEVEL

[Maquette V1](maquettes/U1-WAVETABLE-ONGLET3-V1.png) · TUNING, START AND SYNC, CHARACTER AND LEVEL

| Repère et statut | Français | English |
|---|---|---|
| W024 · **COARSE** <br> `wt.coarse` <br> repris | **accord de la table d'ondes** — Transpose la table d'ondes de -48 à +48 demi-tons par rapport à la note jouée. | **wavetable tuning** — Transposes the wavetable from -48 to +48 semitones relative to the played note. |
| W025 · **FINE** <br> `wt.fine` <br> repris | **accord fin de la table d'ondes** — Désaccorde finement la table d'ondes, de -100 à +100 cents. | **wavetable fine tuning** — Fine-tunes the wavetable from -100 to +100 cents. |
| W026 · **PH MODE** <br> `wt.phase_mode` <br> repris | **départ de la table d'ondes à chaque note** — Où la table d'ondes reprend son cycle à chaque note déclenchée : FREE continue sans repartir, RETRIG repart du début (attaques identiques), FIXED repart du point PHASE, RAND d'un point au hasard. | **wavetable phase start** — Where the wavetable picks up its cycle at each triggered note: FREE carries on, RETRIG restarts from the beginning (identical attacks), FIXED restarts from the PHASE point, RAND from a random point. |
| W027 · **PHASE** <br> `wt.phase` <br> repris | **point de départ de la table d'ondes** — Point du cycle d'où la table d'ondes repart à chaque note quand PH MODE est sur FIXED, de 0 à 1 cycle (0.25 = un quart) ; sans effet dans les autres modes. | **wavetable start point** — Point of the cycle the wavetable restarts from at each note when PH MODE is FIXED, from 0 to 1 cycle (0.25 = a quarter); no effect in the other modes. |
| W028 · **SYNC** <br> `wt.sync` <br> repris | **synchro de la table d'ondes** — HARD relance le cycle de la table d'ondes à chaque cycle de la source choisie par SRC, le son « déchiré » typique quand elle est accordée plus haut ; SOFT inverse seulement son sens de lecture, plus doux ; OFF : libre. | **wavetable sync** — HARD restarts the wavetable cycle at each cycle of the source chosen with SRC, the classic torn sound when it is tuned higher; SOFT only reverses its reading direction, gentler; OFF: free-running. |
| W029 · **SRC** <br> `wt.sync_src` <br> repris | **source de la synchro** — Oscillation qui commande SYNC : INT suit la note jouée, OP1 à OP4 le cycle de l'opérateur choisi ; sans effet quand SYNC est sur OFF. | **sync source** — Oscillation that drives SYNC: INT follows the played note, OP1 to OP4 the cycle of the chosen operator; no effect when SYNC is OFF. |
| W030 · **CHAR** <br> `wt.char` <br> repris | **grain numérique de la table d'ondes** — Ajoute un grain numérique, selon le profil choisi dans SOUND DESIGN (quantification de phase, réduction de bits ou échantillonnage-blocage). | **wavetable digital grit** — Adds digital grit, using the profile chosen in SOUND DESIGN (phase quantize, bit reduce or sample hold). |
| W031 · **PROFILE** <br> `wt.char_mode` <br> repris | **type de grain de la table d'ondes** — Grain dosé par CHAR (WT CHAR sur PERFORMANCE) : PH QUANT lit l'onde en marches d'escalier, BIT RED réduit le nombre de bits (son granuleux), S&H baisse la fréquence d'échantillonnage (son métallique, repliement). | **wavetable grit type** — Grit set by CHAR (WT CHAR on PERFORMANCE): PH QUANT reads the wave in stair steps, BIT RED lowers the bit depth (grainy sound), S&H lowers the sample rate (metallic sound, aliasing). |
| W032 · **LVL** <br> `wt.level` <br> repris | **volume de la table d'ondes** — Règle sa place dans le mélange, de 0 à 1, sans changer la force avec laquelle elle module le FM. | **wavetable level** — Sets its place in the mix, from 0 to 1, without changing how strongly it modulates the FM. |

### FROM PLAY TO MIX et WAVE

| Repère et statut | Français | English |
|---|---|---|
| STAGES · ENGINE ORDER · **nouveau** | **Du jeu au mix** — Suivez les réglages de la note au mix. Une étape s’allume quand son effet est certain. | **From play to mix** — Follow the settings from the played note to the mix. A stage lights up when its effect is known. |
| TUNING, hauteur · **nouveau** | **Accord** — COARSE règle les demi-tons. FINE affine la hauteur en centièmes de demi-ton. | **Tuning** — COARSE sets the pitch in semitones. FINE adjusts it in hundredths of a semitone. |
| START, repères de départ · **nouveau** | **Départ** — PH MODE indique comment l’onde démarre à chaque note. En mode FIXED, elle repart du point choisi avec PHASE. | **Start** — PH MODE shows how the wave starts on each note. In FIXED mode it restarts at the point set by PHASE. |
| SYNC, mode et source · **nouveau** | **Synchro** — SRC indique quelle onde peut déclencher la synchro. HARD relance la lecture. SOFT en inverse le sens. | **Sync** — SRC shows which wave can trigger sync. HARD restarts playback. SOFT reverses the direction. |
| CHARACTER, profil et jauge · **nouveau** | **Caractère** — PROFILE choisit le grain. La jauge indique la quantité réglée avec CHAR. | **Character** — PROFILE selects the kind of grit. The meter shows the amount set with CHAR. |
| LEVEL, valeur et jauge · **nouveau** | **Niveau** — La jauge indique la part de la table d’ondes envoyée au mix avec LVL. | **Level** — The meter shows how much of the wavetable signal LVL sends to the mix. |
| Pointillés des trois cartes · **nouveau** | **Réglages en pointillé** — PHASE agit en mode FIXED, SRC avec SYNC actif et PROFILE quand CHAR agit. | **Dotted controls** — PHASE works in FIXED mode, SRC with SYNC on and PROFILE when CHAR has an effect. |
| BASE et EFF · **nouveau** | **Valeurs** — BASE indique votre réglage. EFF indique la valeur après modulation quand elle est disponible. | **Values** — BASE shows your setting. EFF shows the value after modulation when available. |
| BEFORE et AFTER, trois vues · **nouveau** | **Avant et après** — La note de référence apparaît en gris avant vos réglages et en cyan après. | **Before and after** — The reference note appears in grey before your adjustments and in cyan after them. |
| ILLUSTRATION · T2 · **nouveau** | **ILLUSTRATION** — l’effet des réglages sur une onde type, pas le son du moment | **ILLUSTRATION** — effect of the settings on a reference wave, not the current sound |

Les deux lignes grises de TUNE & LEVEL passent dans « Du jeu au mix » et « Réglages en pointillé ». La pastille T2 accompagne la comparaison, y compris les variantes HARMONICS et 3D. Les petites ondes illustrent les étapes sur une note de référence. Les valeurs de réglage restent celles du morceau.

Le [lexique](U1-LEXIQUE-EN.md) et l’[annexe](U1-PLAN/TEXTES.md) donnent la même phrase aux deux pastilles. Le tableau de la [planche](maquettes/U1-LEGENDES-V1.png) précise « note type » pour T2. La bulle de comparaison reprend cette précision. L’indication « a fifth above » est réservée au couple exact +7 st et 0 ct. « restarts at the same point » est réservée à FIXED.

## États et légendes courtes

Ces lignes complètent la bulle seulement lorsque l’état correspondant est établi. Les accolades reçoivent la raison, le numéro ou la valeur déjà disponibles.

| Repère et statut | Français | English |
|---|---|---|
| `state.inactive` · repris | INACTIF | INACTIVE |
| `state.inactive_why` · repris | INACTIF : {} | INACTIVE: {} |
| `reason.type_off` · repris | le type est sur OFF | type is OFF |
| `reason.not_used` · repris | inutilisé par ce type | not used by this type |
| `state.learn` · repris | MIDI Learn : CC{} | MIDI Learn: CC{} |
| `state.change` · repris | Modification : {} | Change: {} |

### Q7 · Décisions

Les deux légendes grises sont validées en anglais. Quand l’effet reste incertain, seule la valeur est visible. Les phrases donnent l’aide au survol. Si le fait lui-même est incertain, garder les seuls réglages connus.

| Repère et statut | Français | English |
|---|---|---|
| SYNC réglée, absence de source établie · **nouveau** | **Aucune source** — SYNC est réglée. Aucune source ne la déclenche. | **NO SOURCE** — SYNC is set. No source is triggering it. |
| W022, A et B sur OFF · **nouveau** | **A et B sur OFF** — Les deux transformations sont coupées. ORDER reste sans effet. | **A AND B OFF** — Both transforms are off. ORDER has no effect. |

Une source sélectionnée sans déclenchement observé ne suffit pas à conclure « aucune source ». Dans ce cas, conserver le mode et la source choisis. Un silence, une valeur momentanément nulle ou une mesure ancienne ne prouvent pas qu’un réglage est sans effet. Les pointillés des commandes suivent les [conditions existantes](U1-PLAN/PERTINENCE.md).

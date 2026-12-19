# U1 · Inventaire croisé de SOUND DESIGN

[Plan de codage](../U1-PLAN.md) · [Contrat de contenu](../U1-INVENTAIRE-SOUND-DESIGN.md) · [Consigne](../CONSIGNE-CODEX-U1.md) · [Lexique](../U1-LEXIQUE-EN.md) · [Décisions du propriétaire](../../DA-CYBERNETIC-DAY/DECISIONS.md)

Actualisation du 18 décembre sur `aa91fddf`. Les décisions écrites après les dessins priment pour FULL CHAIN, les accès retirés et la légende de CAPTURE. Il s’agit d’un inventaire documentaire, sans verdict sur les commandes futures.

## 1. Bilan et méthode de comptage

| Page | Placés | Retirés | Sans place ni décision | Ensemble |
|---|---:|---:|---:|---:|
| Accès communs | 6 | 0 | 0 | 6 |
| WAVETABLE | 32 | 0 | 0 | 32 |
| FM | 100 | 0 | 0 | 100 |
| CROSS | 93 | 0 | 0 | 93 |
| PROCESS | 436 | 0 | 0 | 436 |
| MODULATION | 139 | 4 | 0 | 143 |
| MATRIX | 64 | 4 | 0 | 68 |
| **Total** | **870** | **8** | **0** | **878** |

**Passage des 18 aux 23 références.** 679 + 189 réglages denses = 868. Les 72 places de S1 et N2, déjà dans 679 par gabarit, ont maintenant un témoin. Ajouter W023 et P433–P436 donne 873. Retrancher les trois touches déjà placées X001, X002 et X008 donne **870**. X068 et les quatre touches OPTIONS n’étaient déjà plus dans les placés. Sur 878 unités, les 710 paramètres sont tous placés et 160 des 168 autres unités sont conservées. Les 782 paramètres du plugin restent au registre.

**Convention des touches.** Le relevé initial comptait deux touches distinctes CARDS et TABLE. La vue TABLE demeure l’unique présentation, sans touche TABLE. Compter la vue à la place de sa touche donnerait 871 éléments fonctionnels conservés et 7 retraits. Pour garder les mêmes unités que la ligne X001–X002 d’origine, le bilan ci-dessus compte les deux touches retirées. De même, la dernière ligne d’ajout demeure sans restaurer X008. Les sept raccourcis hors inventaire sont suivis séparément.

| Unités ou accès | Décision exacte du 18 décembre 2026 et conséquence |
|---|---|
| M126–M129 | 1 h 14, maquette LFO, « Oui je valide , mais si WT et FM sont relié a rien , je veux qu'il change de nom ça prete a confusion . On pourrais penser que c'est relié en dur a WT et FM ». Le [point 11](../CONSIGNE-CODEX-U1.md) précise la disparition des quatre touches OPTIONS. Dix réglages simultanés par LFO. Le retrait des seules clauses de test attend C1. |
| X008 | Vers 11 h 07, « Retirer le bouton ». En bas, « Non, la garder ». Conserver la ligne d’ajout, source puis destination, le clic droit et les câbles. |
| X001–X002 et X068 | Vers 11 h 07, « Retirer CARTES (Recommandé) ». TABLE seule, sans les deux touches de choix ni EDITER / REPLIER. Carte SETTINGS complète à droite. |
| Six poignées de PROCESS, hors 878 | Vers 11 h 16, « La retirer ». Conserver les six sources Y2 X038–X043 dans MATRIX et le menu au clic droit, ainsi que les 42 réglages P340–P381. |
| Compteur LFO, hors 878 | Vers 11 h 18, « Le retirer ». Conserver le total de MATRIX et la limite X009 de 64 liaisons. |

- Une unité par identifiant de réglage, même quand deux zones le pilotent. Les choix d’un sélecteur comptent ensemble. Les répétitions indiquées par × portent sur la liste entière. Les opérateurs suivent l’ordre 1–4, les enveloppes AMP puis 1–4, les chaînes WT, FM, GLOBAL et les emplacements 1 puis 2 dans chaque chaîne. Pour une grille, parcourir les lignes puis les colonnes dans l’ordre indiqué.
- Les autres unités comptent chaque accès, action, lecture, geste autonome ou source explicitement distingué. Les 39 leviers sont distincts des 39 profondeurs. L’éditeur d’une liaison est décrit champ par champ une fois, la capacité 64 compte pour une limite. Les modalités d’un geste, les raccourcis sur la même commande et les vérifications supplémentaires du code au § 4 ne gonflent pas l’inventaire.
- Les identifiants de ligne et les indices dans la ligne identifient chaque unité. Exemple, la ligne des 35 profondeurs C2 va d’OP1 → WT audio à BUS → CHAR. Une commande grisée reste placée si sa condition d’accès est respectée. Les 54 accès de MORE restent comptés une seule fois dans leurs modules.

## 2. Clé des 23 références

Les heures indiquent la décision portée dans la note de la page, en décembre 2026. Pour MATRIX, X2 montre deux états du **même** panneau gauche. X1 fournit le reste.

| Clé | Onglet ou partie | Dessin validé | Décision |
|---|---|---|---|
| W1 | TABLE & POSITION | [U1-WAVETABLE-ONGLET1-V3](../maquettes/U1-WAVETABLE-ONGLET1-V3.png) | 17 déc. 23 h 25 |
| W2 | TRANSFORM | [U1-WAVETABLE-ONGLET2-V1](../maquettes/U1-WAVETABLE-ONGLET2-V1.png) | 17 déc. 23 h 40 |
| W3 | TUNE & LEVEL | [U1-WAVETABLE-ONGLET3-V1](../maquettes/U1-WAVETABLE-ONGLET3-V1.png) | 17 déc. 23 h 47 |
| F1 | NETWORK | [U1-FM-ONGLET1-V1](../maquettes/U1-FM-ONGLET1-V1.png) | 17 déc. 23 h 58 |
| F2 | TUNING & SOURCE | [U1-FM-ONGLET2-V1](../maquettes/U1-FM-ONGLET2-V1.png) | 18 déc. 0 h 02 |
| F3 | PLAY & MIX | [U1-FM-ONGLET3-V2](../maquettes/U1-FM-ONGLET3-V2.png) | 18 déc. 0 h 14 |
| C1 | WT→FM | [U1-CROSS-ONGLET1-V1](../maquettes/U1-CROSS-ONGLET1-V1.png) | 18 déc. 0 h 20 |
| C2 | FM→WT | [U1-CROSS-ONGLET2-V2](../maquettes/U1-CROSS-ONGLET2-V2.png) | 18 déc. 0 h 36 |
| C3 | AUDIO | [U1-CROSS-ONGLET3-V1](../maquettes/U1-CROSS-ONGLET3-V1.png) | 18 déc. 0 h 41 |
| P1 | WT CHAIN | [U1-PROCESS-ONGLET1-V2](../maquettes/U1-PROCESS-ONGLET1-V2.png) | 18 déc. 0 h 53 |
| P2 | FM CHAIN | [U1-PROCESS-ONGLET2-V1](../maquettes/U1-PROCESS-ONGLET2-V1.png) | 18 déc. 0 h 58 |
| P3 | GLOBAL CHAIN | [U1-PROCESS-ONGLET3-V1](../maquettes/U1-PROCESS-ONGLET3-V1.png) | 18 déc. 0 h 58 |
| PV | HARMONICS et 3D, trois chaînes | [U1-PROCESS-VUES](../maquettes/U1-PROCESS-VUES.png) | 18 déc. 1 h 03 |
| M1 | ENVELOPES | [U1-MOD-ONGLET1-V2](../maquettes/U1-MOD-ONGLET1-V2.png) | 18 déc. 1 h 20 |
| M2 | LFO | [U1-MOD-ONGLET2-V1](../maquettes/U1-MOD-ONGLET2-V1.png) | 18 déc. 1 h 14 |
| M3 | RANDOM & FOLLOWERS | [U1-MOD-ONGLET3-V1](../maquettes/U1-MOD-ONGLET3-V1.png) | 18 déc. 1 h 27 |
| X1 | MATRIX, bandeau et droite | [U1-MATRIX-V1](../maquettes/U1-MATRIX-V1.png) | 18 déc. 1 h 44, principe et gestes |
| X2 | MATRIX, gauche | [U1-MATRIX-V2-LISTE](../maquettes/U1-MATRIX-V2-LISTE.png) | 18 déc. 1 h 56 et 2 h 01 |
| PF | Filtres denses | [U1-PROCESS-FOURNIS-FILTRES-V1](../maquettes/U1-PROCESS-FOURNIS-FILTRES-V1.png) | 18 déc. 8 h 23 |
| PD | Destructions denses | [U1-PROCESS-FOURNIS-DESTRUCTIONS-V1](../maquettes/U1-PROCESS-FOURNIS-DESTRUCTIONS-V1.png) | 18 déc. 8 h 23 |
| P4 | FULL CHAIN | [U1-PROCESS-ONGLET4-V1](../maquettes/U1-PROCESS-ONGLET4-V1.png) | 18 déc. 10 h 48 |
| X3 | MATRIX dense | [U1-MATRIX-V3-DENSE](../maquettes/U1-MATRIX-V3-DENSE.png) | 18 déc. 10 h 56 |
| L | Légendes | [U1-LEGENDES-V1](../maquettes/U1-LEGENDES-V1.png) | 18 déc. 11 h 33 |

Seule la partie 2 de [la correction de CAPTURE](../maquettes/U1-PROCESS-COMPLEMENTS-V1.png) complète P3. Elle ne constitue pas une 24e référence. La partie 1 est écartée.

## 3. De chaque commande au dessin

Les deux colonnes numériques sont exclusives. Le tiret indique zéro. Les abréviations des onglets renvoient au § 2. Les fonctions de référence sont dans [SoundDesignV2](../../../ui/SoundDesignV2.cpp), notamment la construction des pages et la sélection d’une destination depuis MATRIX. Les libellés de travail d’un réglage dans les tables ci-dessous identifient sa fonction. Seuls le lexique et les libellés du produit déterminent le texte d’écran.

### Accès communs

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| A001–A006 | 6 | — | Bandeau SOUND DESIGN | WAVETABLE, FM, CROSS, PROCESS, MODULATION, MATRIX | Six accès. Clic, flèches ← et → de `TabStrip`. Barre générale hors lot. |

### WAVETABLE · [Vision](../U1-WAVETABLE-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| W001 | 1 | — | W1 · TABLE, en haut à gauche | Banque de tables | Liste. Choisir la table conserve l’accès à toutes les banques. |
| W002–W003 | 2 | — | W1 · WAVE MAP et commandes X, Y | X, Y | Deux Moog. Même paire de valeurs que la carte. |
| W004–W007 | 4 | — | W1 · X AXIS et Y AXIS | X BOUND, X MORPH, Y BOUND, Y MORPH | Quatre rotatifs à 3 crans. |
| W008–W009 | 2 | — | W1 · TABLE READ | INTERP, RENDER | 2 crans chacun. |
| W010–W011 | 2 | — | W2 · TRANSFORMS, en haut à gauche | ZA TYPE, ZB TYPE | Listes de 9, domaine indiqué dans la chaîne. |
| W012 | 1 | — | W2 · AMOUNT BY Z | Z | Moog. |
| W013–W018 | 6 | — | W2 · AMOUNT BY Z, lignes A et B | DEPTH, CURVE (4), SHAPE pour chaque emplacement | Les deux courbes restent distinctes, même lorsque le domaine est commun. |
| W019–W021 | 3 | — | W2 · ORDER AND PRESERVATION | ORDER, KEEP F0, GAIN CMP | 2 crans chacun. ORDER agit entre deux transformations actives de même domaine. |
| W022 | 1 | — | W2 · Z CHAIN · ACTUAL ENGINE ORDER | EFFECTIVE Z ORDER | A et B à leur place dans SPECTRAL → PHASE → READ → SHAPE. READ rappelle INTERP et RENDER. |
| W023 | 1 | — | W2 · SPECTRAL | Avertissement de resynthèse | Si A ou B est dans cette case, ligne courte et phrase complète en aide et description accessible. |
| W024–W025 | 2 | — | W3 · TUNING | COARSE, FINE | Deux Moog. |
| W026–W029 | 4 | — | W3 · START AND SYNC | PH MODE (4), PHASE, SYNC (3), SRC (5) | Phase et sélecteurs. Garder les cinq sources. |
| W030–W032 | 3 | — | W3 · CHARACTER AND LEVEL | CHAR, PROFILE (3), LVL | Niveau WT sur le Moog LVL. |

### FM · [Vision](../U1-FM-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| F001 | 1 | — | F1 · NETWORK, haut gauche | STARTING STRUCTURE | Liste de 10. Nom non imprimé sur l’image, prévu au lexique. Corrige l’ancien intitulé mal encodé. |
| F002–F003 | 2 | — | F1 · à côté de la liste | PREVIEW, APPLY | Aperçu de structure puis application explicite. |
| F004 | 1 | — | F1 · WHO TRANSFORMS WHOM? | Réseau des quatre opérateurs | Quatre nœuds, flèches de modulation et boucles. Conserver le clic sur la flèche. |
| F005 | 1 | — | F1 · flèche et valeur | Intensité au survol | Conserver le survol même si le chiffre est déjà affiché. |
| F006 | 1 | — | F1 · nœud vers nœud | Glisser pour relier | Y compris le retour sur soi. Relâcher hors cible abandonne la liaison. |
| F007–F008 | 2 | — | F1 · SELECTED LINK | SOURCE, TRANSFORMS | Deux sélecteurs à 4 crans pour désigner le couple. |
| F009–F024 | 16 | — | F1 · SELECTED LINK et ALL LINKS | INTENSITY, 4 sources × 4 destinations | 16 profondeurs `fm.matrix`. Moog pour le couple choisi, boucles sur la diagonale. Une ligne par source. |
| F025–F026 | 2 | — | F1 · SELECTED LINK | LINK, REMOVE | Deux actions alternatives du même bouton existant. État de la liaison à côté. Décision du 18 décembre vers 23 h 48, « Reliés · intensité nulle, aucun effet » → « Linked · zero intensity » pour la valeur de départ nulle, « Non reliés · intensité mémorisée » → « Not linked · intensity stored », « rétroaction » → « feedback ». |
| F027 | 1 | — | F1 · LOOPS | LOOP START | `fm.fb_mode`, 2 crans. |
| F028–F051 | 24 | — | F2 · quatre cartes, TUNING | TUNING (2), RATIO, FIXED, COARSE, FINE, OFFSET × 4 | RATIO sur Moog. Une carte par OP, de 1 à 4. |
| F052–F063 | 12 | — | F2 · quatre cartes, SOURCE | WAVE (liste de 9), WT X, WT Y × 4 | Les coordonnées restent propres à l’opérateur. |
| F064–F075 | 12 | — | F3 · quatre cartes, INTERACTIONS | MOD (4), COUPL. (2), CHAR × 4 | Couplage et mode propres à chaque OP. |
| F076–F087 | 12 | — | F3 · quatre cartes, START | PH MODE (3), SYNC (2), ENABLE × 4 | Activation distincte de MUTE. |
| F088–F099 | 12 | — | F3 · quatre cartes, TO THE MIX | LVL, PAN, MUTE × 4 | La scène réutilise LVL et PAN. Voir la question sur les coulisses dans le plan. |
| F100 | 1 | — | F3 · CHARACTER | GLOBAL GRAIN | Moog `fm.char_master`. `fm.volume` est hors de cette page. |

### CROSS · [Vision](../U1-CROSS-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| C001–C002 | 2 | — | C1 · CROSS MODULATION | CROSS LVL, DIR (3) | Niveau global et sens. |
| C003 | 1 | — | C1 · CROSS MODULATION | Schéma WT ⇄ FM | Sens de circulation entre les deux moteurs. |
| C004 | 1 | — | C1 · CROSS MODULATION | CROSS RESET | Touche de remise à zéro, périmètre actuel. |
| C005 | 1 | — | C1 · WT → FM AMOUNT | WT→FM | Moog commun à ce sens. |
| C006–C009 | 4 | — | C1 · WT → FM AMOUNT, lignes OP1 à OP4 | Profondeurs WT→OP1, OP2, OP3, OP4 | Valeur rappelée sur la flèche correspondante à gauche. |
| C010–C013 | 4 | — | C1 · flèches et lignes OP1 à OP4 | Leviers WT→OP1 à OP4 | Deux accès à chaque levier. Fermeture avec conservation de la valeur. |
| C014–C048 | 35 | — | C2 · grille et SELECTED LINK | Profondeurs OP1, OP2, OP3, OP4, BUS × WT audio, FREQ, X, Y, Z, LEVEL, CHAR | Tourner dans la case ou utiliser le Moog INTENSITY du couple choisi. |
| C049–C083 | 35 | — | C2 · mêmes couples | Leviers des 35 liaisons FM→WT | Toucher le poussoir de la case ou utiliser le levier de la carte. Même état. |
| C084–C085 | 2 | — | C2 · FM → WT AMOUNT | FM→WT, FREQ MODE (3) | Moog et sélecteur. FREQ MODE s’applique à la seule colonne FREQ. |
| C086–C090 | 5 | — | C2 · OPERATOR BUS | OP1 W, OP2 W, OP3 W, OP4 W, BUS MODE (2) | Quatre poids et choix de combinaison du BUS. |
| C091–C093 | 3 | — | C3 · MIXING | MODE (4), AMOUNT, AM DIR (2) | Même MODE que les quatre cartes MIX, CROSSFADE, RING, AM. Moog AMOUNT. |

### PROCESS · [Vision](../U1-PROCESS-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| P001–P003 | 3 | — | P1–P3 · FILTER | TYPE (5) × 3 | OFF, F1, F2, F3, F4. Rotatif à gauche. |
| P004–P027 | 24 | — | P1–P3 · SELECTED MODULE, FILTER | POS (2), STEREO (2), EXC (3), ARM, SPREAD, EXC LVL, MIX, OUT × 3 | Huit réglages communs par chaîne, hors TYPE. Témoins P1 et P2. |
| P028–P039 | 12 | — | P1–P3 · FILTER F1, témoin P1 | F1 MODE (liste de 7), CUTOFF, RES, KEY × 3 | CUTOFF et KEY sont réutilisés par F2 à F4. RES est réutilisé par F3. |
| P040–P048 | 9 | — | P1–P3 · FILTER F2, témoin P2 | COMB FB, COMB DAMP, DETUNE × 3 | Avec CUTOFF et KEY déjà comptés en F1, cinq boutons sur P2. |
| P049–P060 | 12 | — | P1–P3 · F3 · PF | F3 MODE (3), DRIVE, BIAS, CHAR × 3 | Avec CUTOFF, RES et KEY à restituer également. Sept commandes propres dans la variante F3. |
| P061–P081 | 21 | — | P1–P3 · F4 · PF | MODAL (4), MODES entier, DECAY, DAMP, BRIGHT, INHARM, FREEZE × 3 | Avec CUTOFF et KEY, neuf commandes propres. Écart sur l’effectif total ci-dessous. |
| P082–P087 | 6 | — | P1–P3 · DESTRUCT 1 et 2, en-tête | TYPE (liste de 9) × 6 | OFF et huit algorithmes dans chaque emplacement. |
| P088–P099 | 12 | — | P1–P3 · SELECTED MODULE, DESTRUCT | MIX, OUT × 6 | Témoin P3. Pour chaque emplacement actif. |
| P100–P105 | 6 | — | P1–P3 · SELECTED MODULE, DESTRUCT | ARM × 6 | Témoin S2 en P3. Même identifiant par emplacement dans N2, D2 et S2 uniquement. |
| P106–P141 | 36 | — | P1–P3 · N1, témoin P1 DESTRUCT 1 | DRIVE, FOLD, BIAS, SYM, STAGES, TONE × 6 | Six commandes propres. |
| P142–P171 | 30 | — | P1–P3 · D1, témoin P1 DESTRUCT 2 | BITS, RATE, JITTER, MODE (2), HOLD (2) × 6 | Trois boutons et deux rotatifs à libellés. |
| P172–P219 | 48 | — | P1–P3 · Y1 · PD | THRESH, RATIO, ATTACK, RELEASE, KNEE, GATE, TRANSIENT, MAKEUP × 6 | Huit commandes propres. |
| P220–P255 | 36 | — | P1–P3 · S1, témoin PD | MODE (2), FREQ, SHIFT, CARRIER (3), PHASE, STEREO × 6 | STEREO est ici la phase stéréo continue. |
| P256–P291 | 36 | — | P1–P3 · N2, témoin PD | FB, DELAY, DAMP, BIAS, RES, SELF OSC × 6 | Six dans le module. |
| P292–P339 | 48 | — | P1–P3 · D2 · PD | SIZE, SPEED, REPEAT, POS, FB, XFADE, FREEZE, FB MODE (2) × 6 | FB MODE est ajouté en dehors du bloc contigu dans la table. |
| P340–P381 | 42 | — | P1–P3 · Y2 · PD | ATTACK, RELEASE, SENS, CURVE, DEPTH, HOLD, DETECT (2) × 6 | Sept commandes propres. |
| P382–P405 | 24 | — | P1–P3 · S2, témoin P3 DESTRUCT 2 | FFT (4), FREEZE, DECAY, BLUR × 6 | Quatre commandes présentes sur les sept. L’exemple ne suffit pas pour l’algorithme complet. |
| P406–P423 | 18 | — | P1–P3 · S2 · PD | TILT, DRIFT, SHIFT × 6 | TILT et DRIFT dans le module, SHIFT dans MORE. |
| P424–P425 | 2 | — | P3 · OUTPUT & ACTIONS | LIMITER, CEILING | Sécurité de sortie. Le gain de sortie affiché par SIGNAL FLOW est distinct. |
| P426–P427 | 2 | — | P3 · OUTPUT & ACTIONS | EXCITE, CAPTURE | Actions de portée existante, y compris pour les chaînes sur les autres onglets. |
| P428 | 1 | — | P1 et P2 · ORDER IN THE CHAIN, P3 · chaîne à gauche | Rappel PRE / POST | FILTER avant ou après les deux DESTRUCT. P3 donne l’ordre par la chaîne elle-même. |
| P429 | 1 | — | P1–P3 · entrées et sorties, C3 · PLACE IN THE SIGNAL | Branches WT et FM en parallèle | Convergence vers CROSS AUDIO. Rappel simultané en C3. |
| P430 | 1 | — | C3 · PLACE IN THE SIGNAL | CROSS AUDIO et son mode | Rappel du mode à la jonction. |
| P431 | 1 | — | C3 · PLACE IN THE SIGNAL puis P3 · chaîne de gauche | Chaîne GLOBAL | Après CROSS AUDIO. |
| P432 | 1 | — | P3 · TO THE OUTPUT et OUTPUT & ACTIONS | Sortie et état du limiteur | Le repère de sortie et le limiteur restent visibles. |
| P433 | 1 | — | P4 · FULL CHAIN | SIGNAL FLOW simultané | Neuf modules visibles ensemble. |
| P434 | 1 | — | P4 · FULL CHAIN | Valeur du gain après GLOBAL | Lecture GAIN en dB du panneau actuel. |
| P435 | 1 | — | P4 · FULL CHAIN | Clic FLT depuis SIGNAL FLOW | Accès direct au choix de type dans la vue d’ensemble. |
| P436 | 1 | — | P4 · FULL CHAIN | Clic DST depuis SIGNAL FLOW | Même raccourci pour DST1 et DST2. |

### Capacité du dessin initial, avant PF et PD

[La vision PROCESS](../U1-PROCESS-VISION.md) impose le même gabarit dans les trois chaînes. Les fonctions [filterParamsFor et destructionParamsFor](../../../ui/SoundDesignView.cpp#L19) donnent les identifiants visibles par type. Les cotes sont celles de [chain](../maquettes/u1_process1.py#L84), [chain_fm et chain_global](../maquettes/u1_process23.py#L56), [nexus](../../DA-CYBERNETIC-DAY/da02-composants.py#L92) et [selector](../maquettes/u1_onglet1.py#L61). Mesure sur les scripts, sans exécuter les générateurs.

À 1 440 × 900, les cartes de gauche font 668 × 160, à x = 26 et y = 246, 424, 602. Les abscisses suivantes sont **relatives à la carte**. Le mini-écran occupe x = 532 à 652, y = 44 à 144. Une commande NEXUS occupe 64 × 74. Deux rangées exigeraient 148 px en plus de la tête de 36 px, soit 184 px. Pour FILTER, le choix TYPE commence à 14, largeur 150. Les réglages propres commencent à 196, largeur libre 336, pas de 66. Pour DESTRUCT, la liste TYPE de 290 × 26 est en tête et la rangée habituelle dispose de 510 px, de 22 à 532, pas de 72. S2 est le cas spécial ci-dessous. Le texte des sélecteurs commence 59 px après leur bord gauche, leur largeur dépend des options. On ne réduit ici ni les boutons ni le texte.

**Lecture du tableau** — « Total » inclut TYPE et les réglages de la carte droite, en plus de la rangée propre. Les identifiants partagés sont recomptés ici seulement pour la charge visuelle de chaque configuration.

| Type | Propres | À droite | Total | Tient dans le dessin à 100 % ? |
|---|---:|---:|---:|---|
| FILTER OFF | 0 | 0 | 1 | Oui. TYPE seul dans P3. |
| F1 Multimode | 4 | 8 | 13 | Oui. Liste 118 à x = 196 puis boutons à 326, 392, 458. Fin 522. |
| F2 Comb | 5 | 8 | 14 | Oui. 196 + 4 × 66 + 64 = 524. |
| F3 Nonlinear | 7 | 8 | 16 | Non. Les six boutons seuls prennent au moins 384 px pour 336 disponibles, avant F3 MODE. |
| F4 Modal | 9 | 8 | 18 | Non. Sept boutons dont MODES occupent au moins 448 px, avant MODAL et FREEZE. |
| DESTRUCT OFF | 0 | 0 | 1 | Oui. Liste seule dans P2 et P3. |
| N1 Asymmetric Wavefolder | 6 | 2 | 9 | Oui. 22 + 5 × 72 + 64 = 446. |
| D1 Variable Rate Crusher | 5 | 2 | 8 | Oui. Trois boutons jusqu’à 230, MODE de 236 à 356, HOLD de 360 à 470. |
| Y1 Transient Destroyer | 8 | 2 | 11 | Non. Même jointifs, 8 × 64 = 512 px pour 510 disponibles. Au pas dessiné, la fin serait 590. |
| S1 Ring/Frequency Shifter | 6 | 2 | 9 | Oui en capacité seulement. Quatre boutons prennent 280 px au pas de 72. Deux gabarits de 100 et 110 et deux intervalles de 6 et 4 donnent 500 sur 510. Vérifier Ring/Shift et Sine/Triangle/Square en taille réelle. Aucun agencement n’est validé. |
| N2 Feedback Waveshaper | 6 | 3 | 10 | Oui en capacité seulement. Cinq boutons prennent 352 px au pas de 72. Avec un intervalle de 6 et un choix binaire de 100, 458 sur 510. |
| D2 Glitch Buffer | 8 | 3 | 12 | Non. Six boutons prennent 424 px au pas dessiné. Même joints, six boutons et deux sélecteurs de 96 prendraient 576 px. FB MODE fait partie des huit. |
| Y2 Envelope Shaper | 7 | 2 | 10 | Non au pas dessiné. Six boutons prennent 424 px, il reste 86 px avant tout intervalle. Le sélecteur le plus étroit de ces modules prend 96 px, DETECT doit montrer Peak et RMS. |
| S2 Spectral Freeze | 7 | 3 | 11 | Non. FFT de 14 à 110, FREEZE de 116 à 216, DECAY et BLUR à 236 et 308. Les cinq boutons au même pas finiraient à 236 + 4 × 72 + 64 = 588, soit 56 px dans le mini-écran. |

F4 donne **18** identifiants avec TYPE, **17** sans TYPE, **9** propres. Le « 16 » de l’inventaire ne reproduit aucun de ces trois comptes. Les 27 du filtre complet se retrouvent en dédoublonnant les quatre types. Pour une destruction, 4 communs au catalogue et 6 + 5 + 8 + 6 + 6 + 8 + 7 + 7 = 53 propres donnent 57. Les six FB MODE de D2 sont en fin de série distincte. La mention « 8 / 8 » du dessin S2 numérote les algorithmes actifs. Il faut conserver le neuvième choix OFF.

Au total, 3 × (4 + 7) + 6 × (8 + 8 + 7 + 3) = **189 paramètres sans place**. Les trois derniers par emplacement sont précisément TILT, DRIFT et SHIFT. CUTOFF, RES et KEY existent ailleurs et restent à montrer dans les variantes concernées. Les 72 paramètres de S1 et N2 ont une capacité théorique, sans témoin dédié. Avec eux, 261 paramètres n’ont pas d’exemple direct. Ces chiffres portent sur les 18 références validées. La vérification visuelle de S1 et N2 reste à obtenir.

### Règle SUITE validée, affichée MORE · {type}

Planches PF et PD validées à 8 h 23. Le tableau suivant prévaut sur les limites du dessin initial.

| Type | Dans le module 668 × 160 selon les planches | Dans la carte de 686 × 212 à droite, cadre SUITE de 294 × 168 |
|---|---|---|
| F3 | F3 MODE, CUTOFF, RES, KEY | DRIVE, BIAS, CHAR |
| F4 | CUTOFF, KEY, MODAL, MODES | DECAY, DAMP, BRIGHT, INHARM, FREEZE |
| Y1 | THRESH, RATIO, ATTACK, RELEASE, KNEE, GATE, TRANSIENT | MAKEUP |
| D2 | SIZE, SPEED, REPEAT, POS, FB, XFADE | FREEZE, FB MODE |
| Y2 | ATTACK, RELEASE, SENS, CURVE, DEPTH, HOLD | DETECT |
| S2 | FFT, FREEZE, DECAY, BLUR, TILT, DRIFT | SHIFT |
| S1, N2 | Les six réglages de chacun, dans l’ordre des lignes P220–P291 | Aucun |
| F1, F2, N1, D1 | Réglages propres comme sur les références | Aucun |

La règle déplace dans SUITE 3 × (3 + 5) + 6 × (1 + 2 + 1 + 1) = **54 accès**. Les autres sont dans le module. Carte FILTER identique pour tous les types, POS, STEREO, EXC en haut, SPREAD, MIX, OUT, EXC LVL, ARM en bas, note EXC LVL dans le titre. Dans [les cotes](../maquettes/u1_process_fournis.py), TILT de S2, PHASE et STEREO de S1 prennent 76 px au lieu de 64 pour les valeurs longues. S1 finit à 524 et S2 à 516, avant le petit écran à 532. Vérifier aussi les cibles contiguës, le titre anglais, l’absence de poignée de dépôt Y2 et le titre « MORE · {type} ».

Tester par sélection de chacun des neuf modules, parcours Tab et accès depuis MATRIX jusqu’au réglage de la carte choisie. Rejouer changement de type en cours de geste, PRE/POST, relecture et Undo.

### FULL CHAIN et ordre de Z

La [vue historique](../../../ui/FlowPanel.cpp#L71) et son [raccourci](../../../ui/SoundDesignV2.cpp#L923) passent dans P4. Vérifier AMP, BALANCE, les neuf modules, les barres effectives, PRE/POST, le mode de CROSS AUDIO, GAIN, LIMITER, crête en dBFS avec HOLD, LIM, ELP, CLIP, transport, autonomie, sortie et latence annoncée à l’hôte. Clic ou clavier sur un module pour choisir son type. Les trois « open tab › » rejoignent chacun la bonne chaîne sans modifier le son. Dans P1 à P3, le clic de module sélectionne sa carte.

[Ordre de Z](../../../ui/SoundDesignView.cpp#L57) conservé dans la chaîne de W2. W023 suit la décision de 11 h 21, voir [TEXTES](TEXTES.md).

### MODULATION · [Vision](../U1-MODULATION-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| M001–M030 | 30 | — | M1 · SETTINGS et éditeur de gauche | DLY, ATK, HOLD, DEC, SUS, REL × 5 | AMP et ENV 1 à 4. Points à glisser, dont DEC et SUS sur le même point. |
| M031 | 1 | — | M1 · SETTINGS, AMP | VEL | AMP uniquement. |
| M032–M046 | 15 | — | M1 · SETTINGS | CURVE (2), TRIG (3), SYNC × 5 | Le glissement vertical d’un segment agit aussi sur la loi CURVE générale. |
| M047–M050 | 4 | — | M1 · SETTINGS, ENV 1 à 4 | LOOP (2) × 4 | Pour AMP, rappel inopérant dessiné, aucun paramètre LOOP. |
| M051–M065 | 15 | — | M1 · éditeur de gauche | Courbures ATK, DEC, REL × 5 | Losanges à glisser. Identifiants distincts du choix CURVE. |
| M066–M070 | 5 | — | M1 · ENVELOPE à gauche | Éditeurs temporels × 5 | Par vignette. Points, segments, losanges, NOTE ON et NOTE OFF. |
| M071–M085 | 15 | — | M1 · haut de l’éditeur | Zoom −, zoom +, SHOW ALL × 5 | Fenêtre indépendante pour chaque enveloppe. Molette et double-clic dans le vide conservés. |
| M086–M089 | 4 | — | M2 · SHAPES | SHAPE (8) × 4 | Huit cases par LFO sélectionné, liste remplacée par décision. |
| M090–M109 | 20 | — | M2 · SETTINGS | RATE, SYNC, PHASE, DIV (liste de 15), RETRIG (2) × 4 | RATE sur Moog. Même LFO que la vignette choisie. |
| M110–M125 | 16 | — | M2 · OPTIONS | DELAY, RISE, SMOOTH, ONE SHOT × 4 | Les options restent visibles en même temps que les six réglages. |
| M126–M129 | — | 4 | M2 · touches retirées par décision | Bascule OPTIONS × 4 | Disparition expressément validée, consigne § 11 des décisions communes. Aucune option perdue. |
| M130–M133 | 4 | — | M2 · éditeur à gauche | Dessin Custom × 4 | Glisser dans le cycle pour dessiner. Maintenir l’édition des points. |
| M134–M136 | 3 | — | M3 · SETTINGS · RANDOM | S&H RATE, SMOOTH, RATE du chaos | Trois Moog. `RndHoldRate`, `RndSmoothRate`, `ChaosRate` sont trois vitesses indépendantes. |
| M137–M142 | 6 | — | M3 · SETTINGS · FOLLOWERS | ATK, REL × WT, FM, GLOBAL | Deux boutons par suiveur. Le cadre de gauche donne un second accès par glissement. |
| M143 | 1 | — | M1–M3 · commandes de destination modulables dans SOUND DESIGN | Assignation d’une source par clic droit | Menu de destination existant. Les poignées DRAG retirées de MODULATION restent absentes. Voir ci-dessous pour Y2. |

### MATRIX · [Vision](../U1-MATRIX-VISION.md)

| ID | Placés | Retirés | Onglet et zone | Contenu | Détail |
|---|---:|---:|---|---|---|
| X001–X002 | — | 2 | X2 · retirés | Touches CARDS et TABLE | TABLE unique, sans bascule. |
| X003–X006 | 4 | — | X1 · barre du haut | ALL, ACTIVE, INACTIVE, MODULATED | Conserver les critères de `MatrixPage::Impl::accepts`. |
| X007 | 1 | — | X1 · barre du haut | Filter source / dest... | Recherche sur les noms des deux extrémités. |
| X008 | — | 1 | X1 · retiré | Bouton supérieur + ADD LINK | Ajouter en dernière ligne, par clic droit ou par câble. |
| X009 | 1 | — | X1 · LINKS et X2 · LIST | Capacité de 64 liaisons | Une limite, exemples à 6 et 25. Distinguer taille du morceau et liste filtrée. |
| X010 | 1 | — | X2 · NETWORK | MODULATION · NEURAL | Vue d’ensemble des sources et destinations. La sélection persiste dans les autres vues. |
| X011–X018 | 8 | — | X2 · NETWORK, MIDI | Velocity, Note, Bend, Mod Wheel, Breath, Expression, Pressure, Sustain | Deux lignes de quatre prises. |
| X019–X023 | 5 | — | X2 · NETWORK, ENV | AMP, ENV 1, ENV 2, ENV 3, ENV 4 | Anciens noms WT, FM, AUX1, AUX2 dans cet ordre. AMP conserve son rôle. |
| X024–X027 | 4 | — | X2 · NETWORK, LFO | LFO 1 à 4 | Quatre prises. |
| X028–X030 | 3 | — | X2 · NETWORK, RANDOM | Hold, Smooth, Chaos | Trois prises. |
| X031–X034 | 4 | — | X2 · NETWORK, MACRO | Macro 1 à 4 | Quatre prises. |
| X035–X037 | 3 | — | X2 · NETWORK, FOLLOWERS | WT, FM, GLOBAL | Rejeter les trajets interdits par le moteur. |
| X038–X043 | 6 | — | X2 · NETWORK, Y2 | WT1, WT2, FM1, FM2, GL1, GL2 | Une source par emplacement DESTRUCT. |
| X044–X047 | 4 | — | X2 · NETWORK, TENSOR | A, B, C, D | Les quatre sources du chantier TENSOR restent présentes. |
| X048–X054 | 7 | — | X2 · NETWORK, colonne de droite | Familles WT, FM, CROSS, DST, FLT, ENV/LFO, OUT | Chaque famille garde ses prises. Seuls les réglages admissibles sont des destinations. |
| X055–X061 | 7 | — | X2 · LIST, X1 · SETTINGS et CURVE | ON, SOURCE, AMOUNT, DESTINATION, MODE, CURVE, VIA | Sept champs d’une liaison. Quantité de −100 à +100 %, deux modes, sept courbes. État de morceau. |
| X062 | 1 | — | X1 · EFFECT, vue CURVE | Éditeur Custom | 2 à 8 points. Linear, Exponential, Logarithmic, S-Curve, Stepped, Fold et Custom restent accessibles. |
| X063 | 1 | — | X1 · SETTINGS | RATE | Control ou Audio, au plus 16 liaisons Audio prises en charge. |
| X064–X065 | 2 | — | X1 · SETTINGS | SMOOTH, VIA AMT | Lissage et part de VIA. Valeurs proposées aujourd’hui à conserver, voir I3. |
| X066–X067 | 2 | — | X1 · SETTINGS | LOCK, REMOVE | Protection et retrait de la liaison sélectionnée. |
| X068 | — | 1 | Retiré | EDITER / REPLIER | Tous les réglages de la liaison sont dans SETTINGS. |

## 4. Gestes et raccourcis à vérifier sur leurs commandes

Cette table explicite le comportement lié aux lignes du § 3, y compris les raccourcis trouvés en lisant l’interface actuelle. Les noms de touches décrivent les actions du produit. Aucun raccourci n’a été envoyé au Mac. Les séquences d’automatisation et d’annulation sont traitées dans le plan des composants.

| Support actuel | Point d’arrivée et gestes à préserver | Écart à arbitrer |
|---|---|---|
| [ContinuousControl](../../../ui/Components.cpp#L1285) | Boutons et valeurs correspondants, toutes pages concernées. Glisser, Maj pour le réglage fin, molette, double-clic sur la valeur pour la saisie et sur le bouton rotatif pour le défaut, clic droit pour le menu. Cmd ou Ctrl + clic rétablit le défaut. Alt + clic sans modulation rétablit aussi le défaut. | Sur les emplacements sans dessin, ne pas déduire une zone de clic. Pour le poussoir C2, voir la question du plan. |
| Même commande, anneaux de modulation | Anneau ou Alt + glisser pour doser, Maj + Alt + clic pour changer la polarité. Flèches, Maj pour le pas fin, Page précédente/suivante, Début/Fin, Suppr ou Retour arrière, Entrée, Maj + F10. | Les dessins du nouveau bouton ne détaillent pas tous les états des anneaux. Vérifier aussi les liaisons multiples. |
| [SynapticTrack](../../../ui/Components.cpp#L1904), touches et onglets | Choix discrets aux emplacements du § 3. Flèches, Début/Fin, Suppr ou Retour arrière. Entrée, Espace, Maj + F10 et clic droit pour la liste existante. Touches d’action par Entrée ou Espace, rangée des pages par ← et →. | Les listes remplacées par une autre commande doivent garder l’accès clavier. Seule la nouvelle représentation explicitement validée est prévue. |
| [NeuralView](../../../ui/NeuralViews.cpp#L150) et [FmInteractionPanel](../../../ui/FmInteractionPanel.cpp#L242) | F1, nœuds, flèches, valeurs. Survol, clic du nœud ou de la liaison, glissement de nœud à nœud, glissement vertical de la valeur avec Maj pour affiner, double-clic pour activer ou saisir, clic droit pour saisir ou retirer. | Le chiffre sur la flèche reprend la profondeur. Garder la cible interactive malgré le changement de tracé. |
| [NeuralView au clavier](../../../ui/NeuralViews.cpp#L264) | F1 et X2. Flèches entre nœuds, Tab et Maj + Tab parmi les liaisons du nœud, Entrée pour l’action courante, Suppr ou Retour arrière pour retirer, Échap pour quitter la sélection. En X2, l’activation sélectionne la liaison. | En réseau réduit, la liste reste le moyen de parcourir les liaisons non dessinées. Voir I4. |
| [TimeEnvelopeEditor et CurveHandle](../../../ui/ModEditors.cpp#L81) | M1, glissement d’un point, DEC et SUS couplés au même point, glissement du segment pour CURVE, losange indépendant avec Maj pour affiner et double-clic de réinitialisation. Zoom manuel par boutons ou molette, facteur 1,25. SHOW ALL ou double-clic hors poignée pour recadrer. | Conserver cinq fenêtres de temps, même avec un seul éditeur apparent. |
| [LfoScreen](../../../ui/ModEditors.cpp#L860) et [PointCurveEditor](../../../ui/CurveEditors.cpp#L204) | M2 et X1, Custom. Glisser, cadre de sélection, déplacement de groupe, double-clic pour ajouter ou retirer un point interne, clic droit pour inverser ou tout sélectionner. ←/→ sélectionnent, Cmd ou Ctrl + ←/→ déplacent, ↑/↓ règlent de 1 % ou 10 % avec Maj. Insertion ou +, Suppr ou Retour arrière, Cmd ou Ctrl + A, V, H et Échap. | Conserver les limites de 2 à 8 points et les extrémités fixes en abscisse. Sur M2 garder le geste de passage à Custom. |
| [MatrixPage, cellules](../../../ui/MatrixPage.cpp#L63) | X2, clic de ligne, bascules ON et MODE, menus SOURCE, CURVE, VIA, glisser horizontalement AMOUNT avec Maj pour affiner, double-clic pour saisir. Clic sur le nom de destination pour aller à sa commande, autre cible pour en choisir une. | Conserver le choix de destination et l’accès à sa commande, avec réglages avancés sur la carte de droite. |
| [MatrixPage, clavier](../../../ui/MatrixPage.cpp#L118) | X2, ↑/↓ pour les lignes, Tab et Maj + Tab pour les cellules, Entrée pour agir ou saisir, Espace pour ON, Suppr ou Retour arrière pour retirer, ←/→ pour doser avec Maj pour affiner. | Tester les sept colonnes, l’accès à SETTINGS et la ligne finale. |
| [MatrixPage, création](../../../ui/MatrixPage.cpp#L262) | Le formulaire supérieur disparaît. En fin de liste, choix de la source puis de la destination. | Conserver le clic droit, le tirage de câble, le plafond et le refus des doublons. |
| [MatrixPage, menus](../../../ui/MatrixPage.cpp#L1169) | X1 et X2. Conserver la courbe personnalisée, la sélection d’une source VIA ou None, ses quatre parts, les cinq lissages, Audio, LOCK et REMOVE. | Les valeurs hors liste relues dans un morceau restent intactes jusqu’à une édition explicite. Voir I3. |

### MATRIX dense et accès complémentaires

Les retraits hors contrat sont détaillés au § 1. En X3, 64 liaisons vers 40 réglages dans l’exemple. Afficher autant de réglages par famille que le permet le cadre, deux par famille lorsque les sept sont chargées. Le reste rejoint « + {N} more ». La famille ouverte défile dans son cadre au besoin, les autres gardent leur en-tête et le groupe replié. La cible sélectionnée reste visible, les câbles repliés rejoignent la prise du groupe. Les sept colonnes valent 28 + 100 + 112 + 132 + 76 + 80 + 88 = 616 px. La position haute du séparateur en X2 reste soumise au contrôle C3.

## 5. Du dessin vers le produit

Chaque identifiant N représente une présentation ou une interaction nouvelle dans SOUND DESIGN. Les répétitions ne multiplient pas le total. La colonne décision renvoie à la validation datée au § 2 et aux gestes de la [consigne](../CONSIGNE-CODEX-U1.md). « Tous » renvoie au cadrage, au modèle validé avec W1 puis aux décisions communes du 18 décembre à 2 h 05, 2 h 08 et 2 h 22. Pour les sources, compter aussi NO LINK validé à 1 h 14 et les noms à 1 h 16. Les valeurs d’exemple et les ajouts écartés ne sont pas comptés.

| ID | Décision | Zone | Différence avec la présentation actuelle |
|---|---|---|---|
| N01 | Tous | W1 à M3 | Rangée des trois sous-onglets propres à chaque page, noms anglais, commandes regroupées par étape, sens, chaîne ou famille. MATRIX garde une seule page. |
| N02 | Tous | W1 et écrans dérivés | Sélecteurs rotatifs B, libellés en colonne, cran coloré et mot retenu en gras. Inclut les choix binaires lorsqu’ils sont dessinés ainsi. |
| N03 | Tous | W1 et écrans dérivés | Moog aux seuls emplacements dessinés, jupe, corps, capuchon, index et graduation. Les autres commandes gardent le modèle habituel. |
| N04 | Tous | W1 et écrans dérivés | Signalement en pointillé gris des états sans effet. Les règles et les réserves sont dans le plan. |
| N05 | Tous | W1 et écrans dérivés | Écran haut droit fixe et choix exclusif WAVE / HARMONICS / 3D avec passage animé. Les contenus propres aux pages sont détaillés ci-dessous. Les vues des sources et de MATRIX ont leurs propres libellés. |
| N06 | W1 | Carte | Cases adaptatives par onde, de 1 × 1 à 64 × 16. Barres au-delà de 16 colonnes, LED si la case est trop petite, onde jouée lisible. |
| N07 | W1 | Axes | Flèches X/Y et repères mur, boucle et rebond pour CLAMP, WRAP et MIRROR. |
| N08 | W1 | Position | Poulpe A à glisser, position réglée entre les yeux. Le geste XY existe dans PERFORMANCE, son support dans SOUND DESIGN est nouveau. |
| N09 | W1 | Sélection | Clic sur une case pour positionner X et Y. |
| N10 | W1 | Jeu | Point de jeu, partage lumineux entre cases, limites selon BOUND et distinction BASE / EFF sur la carte. |
| N11 | W1 | Historique | Traînée de la modulation jouée. |
| N12 | W1 | Écran | Ondes et 16 harmoniques avant Z, écran dérivé de PERFORMANCE dans ce nouvel emplacement. La variante 3D épurée reste une hypothèse de la note. |
| N13 | W2 | Emplacements A/B | Indication du domaine près de chaque type et correspondance lumineuse des étapes. Une étape libre indique les types possibles. |
| N14 | W2 | Chaîne | Mini-ondes START, SPECTRAL, PHASE, READ et SHAPE dans l’ordre réel. |
| N15 | W2 | Dose | Graphe de la loi de Z pour chaque CURVE. |
| N16 | W2 | Dose | Deux jauges de dose actuelle. |
| N17 | W2 | Écran | Comparaison avant et après Z. |
| N18 | W3 | Étapes | Ondes TUNING, START, SYNC, CHARACTER, LEVEL. Rappel des réglages et de leur effet ou de leur condition d’activation. |
| N19 | W3 | Écran | Comparaison avant et après accord, départ, synchronisation, caractère et niveau. |
| N20 | F1 | Opérateurs | Onde et ratio dans les quatre nœuds fixes, lecture directe des intensités sur le réseau. |
| N21 | F1 | Sortie | Traits TO THE MIX depuis les opérateurs entendus. |
| N22 | F1 | Grille | ALL LINKS, 4 × 4 intensités et sélection par clic, boucles incluses. |
| N23 | F1–F3 | Écran | Sinus de référence et sortie FM. |
| N24 | F2 | Hauteurs | Règle par octaves de ×0,25 à ×16, repères harmoniques, onde et position de chaque opérateur. |
| N25 | F2–F3 | Cartes | Rôle courant dans le sous-titre des quatre cartes côte à côte. |
| N26 | F3 | Scène | Scène en perspective, place de l’auditeur et coulisses. |
| N27 | F3 | Scène | Déplacement horizontal et en profondeur pour PAN et LVL. |
| N28 | F3 | Coulisses | Entrée sur scène pour rendre audible un opérateur silencieux, cas limites à décider. |
| N29 | C1 | Carte | Onde WT, quatre opérateurs avec leur rôle, flèches dont l’épaisseur traduit la profondeur, valeur et accès supplémentaire au levier sur la flèche. |
| N30 | C1 | Écran | FM sans et avec CROSS. |
| N31 | C2 | Grille | Sélection d’un couple avec rappel du mode en tête de FREQ et de l’état du BUS. |
| N32 | C2 | Cases | Poussoir avec dosage rotatif, couronne violette à l’ouverture et valeur conservée à la fermeture. |
| N33 | C2 | Carte | Couple choisi, état, levier et grand réglage INTENSITY doublant la case. |
| N34 | C2 | Écran | WT sans et avec CROSS. |
| N35 | C3 | Mélange | Ondes des deux entrées et prévisualisation des quatre mélanges possibles. |
| N36 | C3 | Cartes | Choix du mode par clic sur sa carte. |
| N37 | C3 | Écran | PLAIN MIX et sortie pour le mode choisi. |
| N38 | C3 | Trajet | Mini-schéma des deux chaînes vers le mode puis GLOBAL, dans la page CROSS. |
| N39 | P1–P3 | Modules | Cartes en chaîne, éclairage, état OFF traversant et palette par rang de module. FILTER #5AA9FF, DESTRUCT 1 #F2B33D, DESTRUCT 2 #FF6FA8. |
| N40 | P1–P3 | Sélection | Clic sur un module pour afficher ses réglages communs dans SELECTED MODULE. |
| N41 | P1–P3 | Mini-écrans | Onde à la sortie de chaque module actif, remplacée sur OFF par la mention de passage du signal. |
| N42 | P1–P3 | Écran | WAVE avec entrée grise et courbes intermédiaires aux couleurs des modules, dans l’ordre de la chaîne. |
| N43 | PV | Écran | HARMONICS avec barres de l’entrée et ligne par module sur les trois chaînes. |
| N44 | PV | Écran | 3D avec une onde par étape de l’entrée au fond à la sortie devant, sur les trois chaînes. |
| N45 | M1–M3 | Vignettes | Forme, destination ou NO LINK en pointillé et repère de sélection pour les 15 sources de ces onglets. |
| N46 | M1–M3 | Vignettes | Choix de la source à agrandir par clic sur sa vignette. |
| N47 | M1 | Enveloppes | Affichage des nouveaux noms ENV 1 à 4, indication de la sortie fixe d’AMP, marque de boucle et rappel LOOP inapplicable à AMP. |
| N48 | M1 | Écran | Son inscrit dans le contour d’enveloppe. Le repère de position de l’éditeur existe déjà. |
| N49 | M1 | Destination | WHERE THIS ENVELOPE GOES, rôle du volume et liaisons de la source choisie. |
| N50 | M2 | Formes | Huit formes dessinées, clic de choix remplaçant la liste SHAPE. |
| N51 | M2 | Options | Affichage simultané des six réglages et des quatre options. |
| N52 | M2 | Écran | MOTION de la sortie après DELAY et RISE. Le repère de phase dans le cycle existe déjà. |
| N53 | M3 | Chaos | Papillon de Lorenz, trait récent de quatre secondes, point et coordonnée de la valeur jouée. |
| N54 | M3 | Hasard | Tirages en paliers ou lissés en grand. |
| N55 | M3 | Suiveurs | Son écouté, contour et rappel du point d’écoute pour WT, FM et GLOBAL. |
| N56 | M3 | Suiveurs | Glissement d’ATK et REL dans le cadre. |
| N57 | M3 | Écran | MOTION sur quatre secondes pour la source sélectionnée. |
| N58 | X1/X2 | Prises | Prises par réglage relié, prise + par famille, compte et rangement vertical des destinations. |
| N59 | X1/X2 | Câbles | Câbles par famille, pastille de dose, sélection vive et inactivité marquée. En réseau dense, pastilles au survol sauf celle de la sélection. |
| N60 | X1/X2 | Création | Tirer de la source vers une famille, choisir le réglage. Choix interdits grisés avec motif. |
| N61 | X1/X2 | Dose | Glisser la pastille pour régler AMOUNT. |
| N62 | X1/X2 | Navigation | Clic sur câble ou prise, liste positionnée sur la liaison. |
| N63 | X2 | Séparation | Séparation à tirer, réduction progressive jusqu’au seul câble choisi, liste de 6 à 22 lignes à la taille de référence. |
| N64 | X2 | Liste | Plage visible affichée et défilement dans la liste redimensionnée, par molette et barre. Le défilement simple existe déjà. |
| N65 | X1 | Écran | OVER TIME, BASE et EFFECT sur les quatre dernières secondes. |
| N66 | X1 | Écran | Bascule vers CURVE, éditeur de transfert dans le même écran. |
| N67 | X1 | Réglages | Édition du couple à droite par deux listes. Quantité, MODE, VIA, VIA AMT, SMOOTH et RATE réunis avec ON, LOCK et REMOVE. |
| N68 | X1 | Courbe | Sept cases illustrées, clic de sélection. Conserver les gestes Custom. |
| N69 | X1/X2 | Inactivité | Raison présentée sous la liste et état intégré à la ligne. |
| N70 | PF et PD | MORE | Suite du module sélectionné dans la carte de droite. |
| N71 | P4 | FULL CHAIN | Quatrième onglet et vue complète, avec les mesures existantes. |
| N72 | P4 | Navigation | Accès direct depuis chacune des trois chaînes à son onglet. |
| N73 | X3 | Réseau dense | Prise collective, dépliage, repli et défilement dans la famille. |
| N74 | F3 | Scène | Séparation visuelle des opérateurs superposés, sans toucher LVL ni PAN. |
| N75 | L | En-têtes | Signalement des illustrations et démonstrations, aide correspondante. |

**75 familles de présentation ou d’interaction**, les 69 du plan plus six compléments, hors des 878. Pour N14, N48 et les autres étapes Z5, T2, E4, appliquer ILLUSTRATION. Les comparaisons X2 et M4 (dont N65) sont des DEMO sur note témoin. Les huit prises réelles n’ont aucune pastille. Les codes de prise sont ceux de l’étude, distincts des clés de planches.

**Exclusions vérifiées.** Le bouton TRACER visible dans W1 est écarté par la décision du 18 décembre à 2 h 22. Ni bouton, ni dessin de trajectoire, ni source associée dans U1. Les titres de planche et la mention de maquette sont hors écran. Les instructions grises de bas de panneau vont aux aides à valider. Les textes à l’intérieur des cartes et écrans restent. Les exemples de valeurs, de rôles et de liaisons ne modifient aucun défaut. Le suiveur FM de M3 illustre FLT GLOBAL CUTOFF. Les accès et vues de PERFORMANCE restent inchangés.

## 6. Questions encore ouvertes

Voir [les choix réservés à A7](QUESTIONS.md), dont I3 et I4. Un câble identifié rejoint toujours sa propre ligne.

### Correspondances A3 des légendes et options de FM

- F009 à F024. Les seize profondeurs numérotées i → j deviennent INTENSITY avec la paire indiquée dans SELECTED LINK. F027 garde le réglage de départ des boucles sous LOOP START. F100 passe de CHAR M à GLOBAL GRAIN.
- Pour chaque opérateur, TUNING, MOD, COUPL., PH MODE, SYNC, ENABLE et MUTE passent du sélecteur compact aux crans, WAVE à la liste. ENABLE et MUTE restent des Bool, OFF puis ON. RETRIG et RAND deviennent RETRIGGER et RANDOM. LIN FM, TZFM et EXP FM deviennent LINEAR FM, THROUGH-ZERO FM et EXPONENTIAL FM. La liste WAVE reprend les neuf noms complets du registre, rang inchangé. Les [variantes par identifiant et indice](../U1-LABEL-ADDITIONS.csv) complètent les témoins historiques.

### A4 · Correspondance des crans de C002, C085, C090, C091 et C093

Même identifiant, même ordre. En C2, les noms courts de FREQ MODE restent aussi dans l’en-tête de la colonne. N38 porte le texte CROSS AUDIO avant le nom du mode.

| Référence | Légendes historiques dans l’ordre | Légendes des sélecteurs CROSS |
|---|---|---|
| cross.dir | BOTH, FWD, REV | BOTH, FORWARD, REVERSE |
| cross.wt_fmode | LIN FM, TZFM, EXP FM | LINEAR FM, THROUGH-ZERO FM, EXPONENTIAL FM |
| cross.bus.mode | RAW, NORM | RAW, NORMALIZED |
| cross.audio.mode | MIX, XFADE, RING, AM | MIX, CROSSFADE, RING, AM |
| cross.audio.am_dir | WT→FM, FM→WT | WT > FM, FM > WT |

### A6 · Correspondances de MODULATION

- M001–M085. ENVELOPES reste le premier titre. Le zoom de cadrage devient SHOW ALL. CURVE conserve ses rangs LIN et EXP sous les noms LINEAR et EXPONENTIAL. Les quatre LOOP et les cinq TRIG et SYNC passent aux crans, sans LOOP sur AMP.
- M086–M133. Les huit cases SHAPE de SHAPES conservent les indices et les alias du registre visuel. DIV garde ses quinze choix. Chaque ancienne touche OPTIONS donne son titre à la carte OPTIONS toujours visible du même LFO, sans bascule.
- M134–M142. Le titre RANDOM · CHAOS · FOLLOW devient RANDOM & FOLLOWERS. Les neuf réglages gardent leurs noms courts. Les [variantes par identifiant et indice](../U1-LABEL-ADDITIONS.csv) complètent les témoins historiques.

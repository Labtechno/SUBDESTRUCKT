# Refonte de l'interface, lot U1 — lexique français → anglais des textes de SOUND DESIGN

Dressé par Claude, chef de projet, le 18 décembre 2026. Décision du propriétaire (vers 2 h 05) : « Tout en anglais » —
tous les textes de l'interface refondue sont en anglais, traduits fidèlement depuis les maquettes, sans rien ajouter.

Mode d'emploi :

- La colonne de gauche reprend le texte de la maquette validée ; la colonne de droite est le texte du produit.
- Les textes déjà en anglais sur les maquettes ne changent pas et ne sont pas listés (noms de réglages et de valeurs :
  BOUND, CLAMP, DEPTH, LINEAR FM, + ADD LINK, Filter source / dest..., etc.).
- Les noms de réglages et de valeurs viennent du produit, jamais de ce lexique.
- `{…}` : partie variable. Un texte absent d'ici : question au chef de projet, pas de traduction improvisée.
- Les lignes grises d'explication placées sous les cartes, tout en bas des deux panneaux, ne sont pas des textes d'écran
  (décision de 2 h 22 : « Dans les bulles d'aide ») ; la mention « Maquette U1 · … » et les titres de planche ne sont pas
  dans le produit. Les textes placés dans une carte, un écran ou un cadre sont des textes d'écran et figurent ici.
- Étapes de la chaîne de Z : mêmes mots que l'affichage actuel de l'ordre effectif (SPECTRAL, PHASE, READ, SHAPE).

## 1. Noms des onglets (choisis par le propriétaire vers 2 h 08)

| Page | Maquette | Produit |
|---|---|---|
| WAVETABLE | CHOISIR & PARCOURIR · TRANSFORMER · ACCORDER & DOSER | TABLE & POSITION · TRANSFORM · TUNE & LEVEL |
| FM | RÉSEAU · ACCORD & SOURCE · JEU & MIX | NETWORK · TUNING & SOURCE · PLAY & MIX |
| CROSS | WT → FM · FM → WT · AUDIO | WT→FM · FM→WT · AUDIO |
| PROCESS | CHAÎNE WT · CHAÎNE FM · CHAÎNE GLOBALE · SIGNAL FLOW | WT CHAIN · FM CHAIN · GLOBAL CHAIN · FULL CHAIN |
| MODULATION | ENVELOPPES · LFO · HASARD & SUIVEURS | ENVELOPES · LFO · RANDOM & FOLLOWERS |

## 2. Mots communs à toutes les pages

| Maquette | Produit |
|---|---|
| ONDE (titre du panneau de droite, bouton de vue) | WAVE |
| HARMONIQUES (bouton de vue) | HARMONICS |
| MOUVEMENT (titre du panneau de droite) | MOTION |
| AVANT · APRÈS | BEFORE · AFTER |
| ENTRÉE · SORTIE | INPUT · OUTPUT |
| CHOISI | SELECTED |
| ACTIF | ACTIVE |
| RÉGLAGES · {nom} | SETTINGS · {name} |
| AUCUNE LIAISON | NO LINK |
| sans effet | no effect |
| vide | empty |
| DANS LE TEMPS | OVER TIME |
| maintenant (fin de l'axe du temps) | now |
| ILLUSTRATION (pastille) | ILLUSTRATION |
| DÉMO (pastille) | DEMO |
| l’effet des réglages sur une onde type, pas le son du moment (bulle) | effect of the settings on a reference wave, not the current sound |
| calculée à part sur une note type (bulle) | computed separately on a reference note |

## 3. WAVETABLE

| Onglet | Maquette | Produit |
|---|---|---|
| TABLE & POSITION | TABLE — choisir la table, se placer dedans | TABLE — choose the table, find your place in it |
| | CARTE DES ONDES | WAVE MAP |
| | ONDE — ce que l’on entend à cette position | WAVE — what you hear at this position |
| | AXE X · AXE Y | X AXIS · Y AXIS |
| | LECTURE DE LA TABLE | TABLE READ |
| TRANSFORM | TRANSFORMATIONS — choisir A et B, voir où elles agissent | TRANSFORMS — choose A and B, see where they act |
| | CHAÎNE DE Z · ORDRE RÉEL DU MOTEUR | Z CHAIN · ACTUAL ENGINE ORDER |
| | DÉPART — l’onde à la position X, Y | START — the wave at position X, Y |
| | SPECTRAL — agit sur les harmoniques | SPECTRAL — acts on the harmonics |
| | PHASE — agit sur la phase de l’onde | PHASE — acts on the phase of the wave |
| | LECTURE — INTERP et RENDER (onglet 1) | READ — INTERP and RENDER (TABLE & POSITION tab) |
| | FORME — agit sur la forme (pliage) | SHAPE — acts on the shape (folding) |
| | ONDE — ce que l’on entend après Z | WAVE — what you hear after Z |
| | AVANT Z · APRÈS Z | BEFORE Z · AFTER Z |
| | DOSAGE PAR Z | AMOUNT BY Z |
| | ORDRE ET PRÉSERVATION | ORDER AND PRESERVATION |
| TUNE & LEVEL | DU JEU AU MIX — ce que fait chaque groupe de réglages | FROM PLAY TO MIX — what each group of settings does |
| | ÉTAPES · ORDRE DU MOTEUR | STAGES · ENGINE ORDER |
| | ACCORD — la hauteur : COARSE et FINE | TUNING — pitch: COARSE and FINE |
| | DÉPART — où l’onde repart à chaque note | START — where the wave restarts on each note |
| | SYNCHRO — recalée sur une autre onde | SYNC — realigned to another wave |
| | CARACTÈRE — le grain : CHAR et PROFILE | CHARACTER — the grain: CHAR and PROFILE |
| | NIVEAU — la dose envoyée dans le mix | LEVEL — the amount sent to the mix |
| | ONDE — ce que l’on entend, accordé et dosé | WAVE — what you hear, tuned and levelled |
| | ACCORD (carte) | TUNING |
| | DÉPART ET SYNCHRO | START AND SYNC |
| | CARACTÈRE ET NIVEAU | CHARACTER AND LEVEL |
| TRANSFORM | modulation très rapide adoucie (case SPECTRAL, seulement si A ou B y est) | very fast modulation smoothed |

Complément du 18 décembre, 18 h 41 · [aides validées de WAVETABLE](U1-A2-BULLES.md). Pour un effet incertain, afficher la valeur seule.

| Onglet | Français | Produit |
|---|---|---|
| TRANSFORM | A et B agissent à des étapes différentes. L’ordre est fixe. ORDER reste sans effet. | A and B act at different stages: the order is fixed, ORDER has no effect. |
| TRANSFORM | Dans cette étape, A passe avant B. | In this stage, A comes before B. |
| TRANSFORM | Dans cette étape, B passe avant A. | In this stage, B comes before A. |
| TRANSFORM | Une seule transformation est choisie. ORDER reste sans effet. | Only one transform is selected: ORDER has no effect. |
| TUNE & LEVEL | **Aucune source** — SYNC est réglée. Aucune source ne la déclenche. | **NO SOURCE** — SYNC is set. No source is triggering it. |
| TRANSFORM | **A et B sur OFF** — Les deux transformations sont coupées. ORDER reste sans effet. | **A AND B OFF** — Both transforms are off. ORDER has no effect. |

## 4. FM

| Onglet | Maquette | Produit |
|---|---|---|
| NETWORK | RÉSEAU — qui transforme qui | NETWORK — who transforms whom |
| | STRUCTURE DE DÉPART (nom de la liste, non affiché sur la maquette) | STARTING STRUCTURE |
| | APERÇU | PREVIEW |
| | APPLIQUER | APPLY |
| | QUI TRANSFORME QUI ? | WHO TRANSFORMS WHOM? |
| | VERS LE MIX | TO THE MIX |
| | ONDE — ce que le réseau fait au son | WAVE — what the network does to the sound |
| | SINUS · SORTIE FM | SINE · FM OUTPUT |
| | LIAISON CHOISIE | SELECTED LINK |
| | SOURCE · TRANSFORME | SOURCE · TRANSFORMS |
| | INTENSITÉ | INTENSITY |
| | RELIER · RETIRER | LINK · REMOVE |
| | Reliés · la source transforme la destination | Linked · the source transforms the destination |
| | TOUTES LES LIAISONS — lignes : source · colonnes : transformé | ALL LINKS — rows: source · columns: transformed |
| | BOUCLES | LOOPS |
| | DÉPART DES BOUCLES | LOOP START |
| | agit sur les boucles du réseau | acts on the loops of the network |
| TUNING & SOURCE | HAUTEURS — où sonne chaque opérateur | PITCHES — where each operator sounds |
| | RATIOS · PAR RAPPORT À LA NOTE JOUÉE | RATIOS · RELATIVE TO THE PLAYED NOTE |
| | ACCORD · SOURCE (sections d'un opérateur) | TUNING · SOURCE |
| PLAY & MIX | MIX — qui s’entend, où, avec quel grain | MIX — who is heard, where, with what grain |
| | SCÈNE · PLUS PRÈS DE VOUS, PLUS FORT | STAGE · CLOSER TO YOU, LOUDER |
| | VOUS | YOU |
| | COULISSES | BACKSTAGE |
| | CARACTÈRE | CHARACTER |
| | GRAIN GLOBAL | GLOBAL GRAIN |
| | Dose les CHAR des opérateurs. Tous à 0 : aucun grain ajouté. | Scales the operators' CHAR. All at 0: no grain added. |
| | INTERACTIONS · DÉPART · VERS LE MIX (sections d'un opérateur) | INTERACTIONS · START · TO THE MIX |
| Sous-titre d'un opérateur | entendu dans le mix | heard in the mix |
| | transforme OP1 · transforme OP2 et OP3 | transforms OP1 · transforms OP2 and OP3 |
| | sans effet ici (voir RÉSEAU) | no effect here (see NETWORK) |

## 5. CROSS

| Onglet | Maquette | Produit |
|---|---|---|
| WT→FM | WT → FM — la table d’ondes transforme la FM | WT → FM — the wavetable transforms the FM |
| | MODULATION CROISÉE | CROSS MODULATION |
| | LA TABLE TRANSFORME LA FM | THE TABLE TRANSFORMS THE FM |
| | entendu · transforme OP1 · sans effet | heard · transforms OP1 · no effect |
| | ONDE — ce que la table fait à la FM | WAVE — what the table does to the FM |
| | SANS CROSS · AVEC CROSS | WITHOUT CROSS · WITH CROSS |
| | DOSAGE WT → FM | WT → FM AMOUNT |
| | Levier ouvert : la liaison agit. Levier fermé : OFF, valeur gardée en mémoire. | Lever open: the link acts. Lever closed: OFF, value kept in memory. |
| | DIR sur REVERSE : tout ce sens passe en pointillé. | DIR on REVERSE: this whole direction turns dotted. |
| FM→WT | FM → WT — la FM transforme la table d’ondes | FM → WT — the FM transforms the wavetable |
| | LA FM TRANSFORME LA TABLE | THE FM TRANSFORMS THE TABLE |
| | CIBLE DANS LA TABLE → | TARGET IN THE TABLE → |
| | ONDE — ce que la FM fait à la table | WAVE — what the FM does to the table |
| | LIAISON CHOISIE | SELECTED LINK |
| | Levier ouvert : {OP1} transforme le son de la table | Lever open: {OP1} transforms the sound of the table |
| | INTENSITÉ | INTENSITY |
| | DOSAGE FM → WT | FM → WT AMOUNT |
| | pour la colonne FREQ | for the FREQ column |
| | BUS DES OPÉRATEURS | OPERATOR BUS |
| AUDIO | AUDIO — comment la table et la FM se mélangent | AUDIO — how the table and the FM are mixed |
| | MÉLANGE DES DEUX CHAÎNES | MIXING THE TWO CHAINS |
| | CHAÎNE WT · CHAÎNE FM · CHAÎNE GLOBALE | WT CHAIN · FM CHAIN · GLOBAL CHAIN |
| | MIX — les deux s’additionnent | MIX — the two are added |
| | CROSSFADE — fondu de la table vers la FM | CROSSFADE — fade from the table to the FM |
| | RING — les deux se multiplient | RING — the two are multiplied |
| | AM — l’une module le volume de l’autre | AM — one modulates the volume of the other |
| | VERS LA CHAÎNE GLOBALE | TO THE GLOBAL CHAIN |
| | ONDE — ce qui part vers la chaîne globale | WAVE — what goes to the global chain |
| | CROSS › SORTIE | CROSS › OUTPUT |
| | MIX SIMPLE | PLAIN MIX |
| | MÉLANGE (carte) | MIXING |
| | seulement en AM | AM only |
| | PLACE DANS LE SIGNAL | PLACE IN THE SIGNAL |

## 6. PROCESS

| Onglet | Maquette | Produit |
|---|---|---|
| WT CHAIN | CHAÎNE WT — filtrer et détruire le son de la table, dans l’ordre | WT CHAIN — filter and destroy the sound of the table, in order |
| | ENTRÉE · SON DE LA TABLE | INPUT · SOUND OF THE TABLE |
| | ONDE — ce qui sort de la chaîne WT | WAVE — what comes out of the WT chain |
| | CHAÎNE WT › SORTIE | WT CHAIN › OUTPUT |
| FM CHAIN | CHAÎNE FM — filtrer et détruire le son de la FM, dans l’ordre | FM CHAIN — filter and destroy the sound of the FM, in order |
| | ENTRÉE · SON DE LA FM | INPUT · SOUND OF THE FM |
| | ONDE — ce qui sort de la chaîne FM | WAVE — what comes out of the FM chain |
| | CHAÎNE FM › SORTIE | FM CHAIN › OUTPUT |
| GLOBAL CHAIN | CHAÎNE GLOBALE — après CROSS AUDIO, jusqu’à la sortie | GLOBAL CHAIN — after CROSS AUDIO, up to the output |
| | ENTRÉE · SORTIE DE CROSS AUDIO | INPUT · CROSS AUDIO OUTPUT |
| | ONDE — ce qui sort du plugin | WAVE — what comes out of the plugin |
| | GLOBALE › SORTIE | GLOBAL › OUTPUT |
| | VERS LA SORTIE | TO THE OUTPUT |
| | SORTIE & ACTIONS | OUTPUT & ACTIONS |
| | aucun filtre en MANUAL | no filter in MANUAL |
| | garde une copie de D2 / S2 · sauvée avec le preset (remplace « gèle D2 / S2 actifs », décision du 18 décembre) | keeps a copy of D2 / S2 · saved with the preset |
| Les trois | VERS CROSS AUDIO | TO CROSS AUDIO |
| | OFF : signal traversant | OFF: signal passes through |
| | MODULE CHOISI · {FILTER} | SELECTED MODULE · {FILTER} |
| | SUITE · {F3 NONLINEAR} (cadre des réglages qui ne tiennent pas dans le module) | MORE · {F3 NONLINEAR} |
| | EXC LVL : seulement si EXC n’est pas sur OFF | EXC LVL: only if EXC is not OFF |
| | ARM : états autonomes possibles pour ce type. | ARM: autonomous states possible for this type. |
| | ORDRE DANS LA CHAÎNE | ORDER IN THE CHAIN |
| | POS du filtre : PRE, avant D1 et D2 ; POST, après. | Filter POS: PRE, before D1 and D2; POST, after. |
| FULL CHAIN | SIGNAL FLOW — le chemin complet du son, de la note à la sortie, dans l’ordre réel | FULL CHAIN — the complete path of the sound, from the note to the output, in the real order |
| | 1 · DE LA NOTE À CROSS AUDIO | 1 · FROM THE NOTE TO CROSS AUDIO |
| | 2 · DE CROSS AUDIO À LA SORTIE | 2 · FROM CROSS AUDIO TO THE OUTPUT |
| | VOIX · note {C2} | VOICE · note {C2} |
| | AMP : volume des deux moteurs | AMP: volume of both engines |
| | réseau 4 OP | 4-OP network |
| | BALANCE · après AMP | BALANCE · after AMP |
| | ouvrir l’onglet › | open tab › |
| | OFF · le son le traverse | OFF · the sound passes through |
| | GAIN · gain de sortie | GAIN · output gain |
| | LIMITER · plafond de sortie | LIMITER · output ceiling |
| | SORTIE · crête de sortie, mesurée | OUTPUT · output peak, measured |
| | ÉTAT · TRANSPORT · AUTONOMIE · SORTIE | STATUS · TRANSPORT · AUTONOMY · OUTPUT |
| | LATENCE ANNONCÉE À L’HÔTE · {0} échantillon | LATENCY REPORTED TO THE HOST · {0} samples |

## 7. MODULATION

| Onglet | Maquette | Produit |
|---|---|---|
| ENVELOPES | ENVELOPPES — comment un réglage évolue pendant une note | ENVELOPES — how a setting evolves during a note |
| | VOLUME · EN DUR | VOLUME · HARD-WIRED |
| | ENVELOPPE {AMP} (titre de l'éditeur) | ENVELOPE {AMP} |
| | TOUT VOIR | SHOW ALL |
| | ONDE — ce que l’enveloppe fait au son | WAVE — what the envelope does to the sound |
| | {AMP} › SON | {AMP} › SOUND |
| | ENVELOPPE · SON (légende de l'écran) | ENVELOPE · SOUND |
| | LOOP : pas pour AMP | LOOP: not for AMP |
| | OÙ VA CETTE ENVELOPPE | WHERE THIS ENVELOPE GOES |
| | VOLUME DU SON | SOUND VOLUME |
| | AMP règle toujours le volume. | AMP always controls the volume. |
| | ENV 1 à 4 vont où vous les reliez (page MATRIX). | ENV 1 to 4 go where you link them (MATRIX page). |
| LFO | LFO — des mouvements qui se répètent | LFO — motions that repeat |
| | {LFO1} · FORME | {LFO1} · SHAPE |
| | dessiner ici : forme Custom | draw here: Custom shape |
| | FORMES | SHAPES |
| | MOUVEMENT — ce que le LFO fait dans le temps | MOTION — what the LFO does over time |
| | {LFO1} › DANS LE TEMPS | {LFO1} › OVER TIME |
| | SORTIE DU LFO | LFO OUTPUT |
| | seulement si SYNC est sur ON | only if SYNC is ON |
| RANDOM & FOLLOWERS | HASARD & SUIVEURS — des mouvements imprévus, ou qui suivent le son | RANDOM & FOLLOWERS — unpredictable motions, or motions that follow the sound |
| | HASARD | RANDOM |
| | SUIVEURS · ils écoutent le son | FOLLOWERS · they listen to the sound |
| | CHAOS · PAPILLON DE LORENZ | CHAOS · LORENZ BUTTERFLY |
| | plus de RATE : le point va plus vite | more RATE: the dot moves faster |
| | VALEUR JOUÉE | PLAYED VALUE |
| | trait vif : les 4 dernières secondes ; point : maintenant | bright line: the last 4 seconds; dot: now |
| | MOUVEMENT — ce que la source fait dans le temps | MOTION — what the source does over time |
| | SORTIE DU {CHAOS} (légende de l'écran, selon la source choisie) | {CHAOS} OUTPUT |
| | RÉGLAGES · HASARD · RÉGLAGES · SUIVEURS | SETTINGS · RANDOM · SETTINGS · FOLLOWERS |
| | écoute | listens to |
| | le son WT, après sa chaîne | the WT sound, after its chain |
| | le son FM, après sa chaîne | the FM sound, after its chain |
| | la sortie, après la chaîne globale | the output, after the global chain |

## 8. MATRIX

| Zone | Maquette | Produit |
|---|---|---|
| Gauche | LIAISONS — qui fait bouger quoi | LINKS — what moves what |
| | RÉSEAU — les sources à gauche, les réglages à droite | NETWORK — sources on the left, settings on the right |
| | câble : une liaison · pastille : sa dose · pointillé : liaison inactive | cable: a link · badge: its amount · dotted: inactive link |
| | HASARD · SUIVEURS (familles de sources) | RANDOM · FOLLOWERS |
| | {1} LIAISON · {2} LIAISONS (par famille de réglages) | {1} LINK · {2} LINKS |
| | LISTE · {25} LIAISONS | LIST · {25} LINKS |
| | CARTES · TABLE (retirées le 18 décembre : TABLE seule, sans bascule) | — |
| | RÉSEAU · RÉDUIT | NETWORK · REDUCED |
| | {25} câbles : la liaison choisie reste vive, les autres s’estompent | {25} cables: the selected link stays bright, the others fade |
| | Liaisons {1} à {6} sur {25} : la suite en faisant défiler. | Links {1} to {6} of {25}: scroll for the rest. |
| | Liaisons {1} à {22} sur {25}. | Links {1} to {22} of {25}. |
| | tirer vers le haut : la liste s’agrandit | drag up: the list grows |
| | tirer vers le bas : le réseau revient | drag down: the network comes back |
| Droite | EFFET — ce que la liaison fait au réglage | EFFECT — what the link does to the setting |
| | BASE · EFFET (légende de l'écran) | BASE · EFFECT |
| | DANS LE TEMPS · COURBE (vues de l'écran) | OVER TIME · CURVE |
| | RÉGLAGES · LIAISON {4} | SETTINGS · LINK {4} |
| | VIA AMT : seulement avec une source VIA | VIA AMT: only with a VIA source |
| | COURBE (carte) | CURVE |
| | CUSTOM : points à glisser dans l’écran (vue COURBE) | CUSTOM: drag the points in the screen (CURVE view) |
| Réseau dense (V3) | + {N} autres | + {N} more |
| | replier | collapse |
| | {n} RÉGLAGES · {m} LIAISONS | {n} SETTINGS · {m} LINKS |

La raison d'une liaison inactive (exemple de la maquette : « Liaison 6 inactive : ENV 1 ATTACK n’accepte pas le rythme
AUDIO (CONTROL seulement). ») reprend le texte que le produit donne déjà pour cette raison ; s'il n'existe pas en anglais,
le plan le propose (point 6 de la consigne).

## 9. Textes d'exemple qui dépendent d'une valeur

« une quinte au-dessus », « repart au même point », « source : Internal, OP1 à OP4 », « +7 st · 0 ct », « → FM OP2>OP1 »,
« ici OP4 → OP4 », « ici vide : poids à 0 » : ce sont des exemples. Leur règle et leur liste fermée sont à proposer dans
le plan (point 6 de la consigne), en anglais, sans rien inventer au-delà de ce que montrent les maquettes.

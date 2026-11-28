# ARCH-UI-04-R2-B2-04 — nomenclature et typographie : préparation (validation groupée P2/P3 et microcopie)

> **Validé le 2026-11-28 (21 h 49), avec trois amendements** : noms complets des 16 options de type Z, `WT→FM` /
> `FM→WT`, harmonisations M-1. Texte normatif :
> [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §4. Le présent document reste la
> préparation soumise ; ses recommandations s'appliquent sauf amendement.

Date : 2026-11-28. Cadre : [B2-00-ADDENDUM-B2-04.md](../B2-00-ADDENDUM-B2-04.md) §9. Document de **préparation** :

- aucune proposition P2/P3 ni aucune microcopie n'est appliquée ;
- **P1 n'est pas appliqué**, car la barrière B2-03 reste ouverte (CL-08, arbitrage DB2-12).

Annexes, toutes produites par des outils versionnés à partir du référentiel figé `R2-CONTROL-LABELS-R1.csv` (révision R1,
LAB-A08) :

| Annexe | Contenu | Outil |
|---|---|---|
| [B2-04-P1-APPLICATION.csv](B2-04-P1-APPLICATION.csv) | 324 occurrences P1 : libellé de production actuel, libellé validé, changement requis, statut géométrique | `tools/b204_review.py` |
| [B2-04-P2P3-FAMILIES.csv](B2-04-P2P3-FAMILIES.csv) | 373 familles sémantiques P2/P3 (une décision lexicale par ligne) | `tools/b204_review.py` |
| [B2-04-P2P3-TRACEABILITY.csv](B2-04-P2P3-TRACEABILITY.csv) | les 1 890 occurrences P2/P3, chacune avec sa catégorie, sa famille et ses signaux | `tools/b204_review.py` |
| [B2-04-MICROCOPY-INVENTORY.csv](B2-04-MICROCOPY-INVENTORY.csv) | 749 littéraux textuels de `ui/` (langue, nature, couverture par le référentiel) | `tools/b204_microcopy_inventory.py` |
| [B2-04-MICROCOPY.csv](B2-04-MICROCOPY.csv) | 280 littéraux français : proposition anglaise et groupe | `tools/b204_microcopy_proposals.py` |

## 1. Périmètre réel

| Ensemble | Volume | Statut |
|---|---|---|
| Référentiel, lexique **P1** | 324 occurrences, dont 302 changent le libellé de production | Validé (LAB-A08) ; application après la barrière B2-03 |
| Référentiel, **P2 / P3** | 1 890 occurrences (1 884 P2, 6 P3), 373 familles | À valider (§3) |
| Types d'occurrence (2 214) | 703 paramètres canoniques, 851 variantes d'emplacement, 537 options de liste (291 listes, 246 segments), 70 hors registre, 32 titres, 11 états, 6 champs, 4 unités | — |
| Microcopie hors référentiel | 749 littéraux textuels dans `ui/` : 469 en anglais, 280 en français (233 distincts) | 211 littéraux français hors référentiel reçoivent une proposition (§4) ; 69 relèvent du référentiel |
| Formats de valeur | Fenêtres NEXUS et PLASMA, Inspector, HUD (nomenclature §6, P3-01, NAM-11) | À valider (D-5) |

Les chaînes ne sont pas indépendantes :

- une même transformation (par exemple `Attack` → `ATK`) couvre jusqu'à 52 occurrences ;
- les options de liste partagent le lexique des commandes ;
- un même message est souvent composé de plusieurs fragments ;
- les noms complets (Inspector, infobulle, accessibilité) se déduisent du libellé et de son contexte.

D'où une validation par familles plutôt que par occurrences.

Les 469 littéraux anglais hors référentiel ne demandent pas de traduction. Leur cohérence avec le lexique validé est
contrôlée à l'application.

## 2. Application P1 (prête, non exécutée)

**Mécanisme** :

- la table générée `ui/r2/Labels.inc` (alias d'affichage, OD-18) est la seule source des libellés affichés ;
- la recherche se fait par référence (StableID ou référence hors registre), emplacement ou occurrence, et indice
  d'option ;
- les noms hôtes du registre ne changent pas (INV-02), pas plus que les valeurs et indices d'options ;
- automation, sauvegarde et restauration ne changent pas : le libellé est un alias d'affichage, jamais transmis à l'hôte.

**Contrôles à l'application** :

- générateur `tools/gen_ui_labels.py --check` ;
- LBL-TABLE (2 214 entrées, 324 validées) ;
- nouveau test permanent P1-APPLY : chaque occurrence P1 affiche son libellé validé et aucune occurrence P2/P3 ne
  change ;
- tests typographiques dans la géométrie de production (NAM-08, OD-06 : 26 repères ≥ 9 px écran à 75 %) ;
- VIS-01, barrière, CI ;
- mesure intermédiaire de couverture (CE-B2-09).

**Géométrie** (P1-NAMING-VALIDATION) : 287 PASS sous macOS ; 37 largeurs indéterminées, mesurées dans leur gabarit de
production au moment de l'application :

| Gabarit | Lot | Occurrences |
|---|---|---|
| Barre, PERFORMANCE, mots d'état, unité de crête | R2-B2 / R2-C | 20 |
| Titres et onglets SOUND DESIGN | R2-D | 6 |
| Groupes, vues et actions ENGINEERING, Inspector | R2-E | 11 |

Aucune occurrence indéterminée n'est déclarée PASS sans mesure.

**`Z · CROSS LVL` (EC-13)** :

- budget 70 px : 68,96 px sous macOS (marge 1,0 px), 72,91 px sous Windows (deux lignes) ;
- traitement : mesure dans la disposition de production du Core ;
- si la ligne ne tient pas, coupure autorisée sur deux lignes (règle de coupure R1), sans réduction du corps ;
- réserve géométrique affectée à R2-C (disposition du Core), sans changement de libellé.

## 3. Revue groupée P2 / P3 : décisions demandées

Classement automatique et reproductible (`tools/b204_review.py`). Une **famille** est une transformation
« libellé actuel → libellé proposé ». Le **signal « ambiguïté »** reprend la colonne du référentiel : il signale des
homonymes dans un même emplacement, levés par l'en-tête de plaque, de rangée ou de colonne (contrôlés en B1-R1, 16
groupes).

| Décision | Catégorie | Occurrences | Familles | Règle proposée | Exemples (occurrences) | Recommandation |
|---|---|---|---|---|---|---|
| **D-1** | Traductions évidentes | 27 | 26 | Français → anglais, sens inchangé | `Charger` → LOAD (2) ; `CHAÎNE FM` → FM CHAIN ; `Courbe` → CURVE ; `Aucune modulation globale.` → NO MODULATION | Valider en bloc |
| **D-2** | Harmonisation : casse R1 | 724 | 99 | Sérigraphie en capitales R1 ; nom complet en casse normale (Inspector, infobulle, accessibilité) | `Hold` → HOLD (34) ; `Bias` → BIAS (30) ; `Mode` → MODE (24) | Valider en bloc |
| **D-3** | Harmonisation : synonyme, retrait de préfixe, condensation d'option | 143 | 54 | Le contexte (plaque, rangée) porte le préfixe ; l'option garde son code | `Dry/Wet` → MIX (18) ; `Output` → GAIN (18, gain de sortie d'étage, LAB-A08) ; `Crossfade` → XFADE (12) ; `N1 Asymmetric Wavefolder` → N1 FOLD (6, lève EC-24) | Valider en bloc |
| **D-4** | Abréviations | 774 | 111 | Lexique d'abréviations unique pour tout l'instrument (annexe FAMILIES) | `Attack` → ATK (52) ; `Release` → REL (52) ; `Feedback` → FDBK (24) ; `Resonance` → RES (18) | Valider le lexique en bloc |
| **D-5** | Formats numériques et unités | 84, plus les formats de valeur | 19 | Options numériques inchangées (512…4096, 1/16T…) ; formats de valeur de la nomenclature §6 (dB à 1 décimale avec `−`, Hz/kHz, ms/s, demi-tons et cents signés, `lin`/`pos`/`bip` sans unité, ratio « : 1 ») ; NAM-11 | `lin` → aucune unité, 0–1 ; `bip` → −1…+1 | Valider : condition de levée d'EC-22 et des 44 cas VIS-01 « texte de valeur » |
| **D-6** | Termes propres à l'architecture | 62 | 24 | Préfixe de domaine hors de sa plaque ; routes FM compactes ; auto-modulation = FB | `X` → WT X (8) ; `Y` → WT Y (8) ; `OP1 > OP2` → OP1>OP2 ; `OP2 › self` → OP2 FB | Valider en bloc |
| **D-7** | Décisions fonctionnelles | 11 | 11 | Le libellé annonce une action ou une portée (tableau ci-dessous) | — | Choix individuels |
| **D-8** | Exceptions : libellé inchangé | 65 | 29 | Sigles et codes déjà conformes | RMS (6), AC, DC, PM, WT, BP12, HP | Confirmer |
| **Total** | | **1 890** | **373** | | | |

**D-7 — décisions fonctionnelles** (recommandation par ligne) :

| Référence | Actuel | Proposé (R2-A) | Recommandation |
|---|---|---|---|
| `bar.open` | Ouvrir | PRESETS | PRESETS : le bouton ouvre le navigateur de presets ; le libellé nomme la destination |
| `bar.save` | Enregistrer | SAVE… | SAVE… : les points de suspension annoncent une boîte de dialogue |
| `state.refused` | REFUS | DENIED | DENIED |
| `sound.tab.mod` | MODULATION | MOD | **Garder MODULATION** : même terme que le groupe ENGINEERING validé en P1 (`eng.group.modulation`) ; la place existe (onglets R1 876/876) |
| `inspector.stableid` (P3) | StableID | ID | **STABLE ID** : « ID » seul est ambigu dans l'Inspector |
| `inspector.range` | plage … / défaut … | RANGE · UNIT · DEF | RANGE · UNIT · DEFAULT si la largeur le permet, sinon DEF |
| `inspector.cadence` | cadences C A | RATES: CONTROL, AUDIO | Comme proposé |
| `eng.matrix.preview` | absente / ajout : D (T2) | OFF · ADD: D | Comme proposé |
| `units.lin`, `units.pos`, `units.bip` | lin, pos, bip | aucune unité ; 0–1, −1…+1 | Comme proposé (NAM-11) |

## 4. Microcopie hors référentiel (décision M-1)

Propositions détaillées : [B2-04-MICROCOPY.csv](B2-04-MICROCOPY.csv). Règles :

- casse de phrase pour les infobulles et les messages, capitales pour les titres ;
- points de suspension typographiques (…) ;
- termes du lexique validé (P1 puis P2) ;
- unités de la nomenclature §6 ;
- aucun changement de sens.

| Groupe | Littéraux | Exemple |
|---|---|---|
| A Aide aux gestes (infobulles des commandes) | 12 | `glisser : réglage, Maj : fin, double-clic : défaut, Entrée : saisie` → `drag: adjust, Shift: fine, double-click: default, Enter: type a value` |
| B Titres et sources HUD | 26 | `sortie finale, mono (L+R)/2, 1 éch. sur 2, ±1 = 0 dBFS` → `final output, mono (L+R)/2, 1 of 2 samples, ±1 = 0 dBFS` |
| C Diagnostics | 44 | `Événements perdus` → `Lost events` |
| D Inspector | 19 | `Épinglé : la sélection d'une autre commande ne remplace pas ce contexte` → `Pinned: selecting another control does not replace this context` |
| E Engineering (banques, presets, MIDI Learn, captures) | 39 | `Exporter la banque active` → `Export the active bank` |
| F Sûreté et états autonomes | 8 | `PANIC : All Sound Off, désarme le Drone…` → `PANIC: All Sound Off, disarms the Drone…` |
| G Sound Design (chaîne, flux, notes) | 35 | `Suiveurs d'enveloppe` → `Envelope followers` |
| H Accessibilité | 17 | `Autoriser les états autonomes` → `Authorize autonomous states` |
| J Raisons de blocage (diagnostic) | 11 | `libellé de sûreté > face R1` → `safety label > R1 key face` |
| **Total** | **211** | Les 69 autres littéraux français relèvent du référentiel (§3) |

**Recommandation** : valider M-1 en bloc, avec les exceptions signalées par le propriétaire. Certaines chaînes sont
vérifiées par des tests (par exemple « sortie finale » dans EC01-EC02-FIX) : ces tests seront mis à jour en même temps,
sans changement de critère.

## 5. Effet attendu sur les écarts et la couverture

Ces effets sont estimés, pas mesurés : la mesure exhaustive CE-B2-09 suit l'application.

| Écart | Ce que le vocabulaire peut lever | Ce qu'il ne peut pas lever |
|---|---|---|
| EC-21 (MIDI Learn, NEXUS S : indicateur affiché sur 68 S sur 501) | Les libellés courts (`ATK`, `REL`, `FDBK`…) libèrent de la place dans la sérigraphie des S : nouvelle mesure NX-CC-PLACE | Les S dont le cadran occupe toute la largeur : repli DB2-10 |
| EC-23 (NEURAL CELL et ActionCell : 3 428 occurrences bloquées) | Les dépassements de 1 à 14 px, par exemple `Ajouter` 38,0 / 37 px, `Commit` 39,1 / 37, `Effacer FM1` 59,7 / 57, `Reset` 28,6 / 27, `Reprendre` 53,2 / 47 : levés par les libellés anglais courts (ADD, COMMIT, CLEAR FM1…). Ils concernent quelques dizaines d'occurrences. | **660** occurrences bloquées par la hauteur (22 < 24 px) et environ **2 200** cellules de barre dont la zone R1 est trop étroite (`Undo` 5 px, `‹` −25 px, `Inspector` 7 px, `Drone` 19 px) : contrainte structurelle de la barre (R2-C) |
| EC-24 (SYNAPTIC : 72 listes DST) | `N1 Asymmetric Wavefolder` → N1 FOLD (D-3) : couverture attendue de 1 008 sur 1 008 | — |
| EC-22 (PLASMA OUT GAIN et BALANCE) | Formats de valeur (D-5) : la valeur doit tenir dans la fenêtre R1 (44 / 50 px) | Si le format ne suffit pas : cellule de 180 px au moins pour OUT GAIN (R2-C) |
| EC-25 (crête de la barre) | — | Hauteur de barre de 24 px pour un HUD compact de 44 px : R2-C |

## 6. Pré-registre des blocages résiduels

Le registre définitif suit l'application de B2-04 (CE-B2-09). Il reprend ici les blocages structurels déjà connus,
avec une proposition d'affectation. **Aucun de ces lots n'est engagé.**

| Identifiant | Famille | Espace | Configuration | Motif | Rendu courant | Lot cible proposé | Critère de clôture |
|---|---|---|---|---|---|---|---|
| `out.gain` | PLASMA V (COMPACT) | PERFORMANCE | 12 configurations | Largeur de la fenêtre de valeur (44 px) | 0.4.1 | B2-04 (D-5), sinon R2-C | Valeur de production dans la fenêtre R1, PLAS-G |
| `perf.balance` | PLASMA H | PERFORMANCE | 12 configurations | Largeur de la fenêtre de valeur (50 px) | 0.4.1 | B2-04 (D-5), sinon R2-C | Idem |
| `bar.peak` | HUD Numeric compact | Barre | Toutes | Hauteur 24 < 44 px | Texte 0.4.1 | R2-C (barre, une rangée) | HUD compact R1 dans la barre |
| ActionCell de la barre (`bar.undo`, `bar.redo`, `‹`, `›`, `Inspector`, `Drone`, `Ouvrir`, `Enregistrer`) | NEURAL CELL | Barre | 12 configurations | Zone R1 de 5 à 41 px pour le libellé | 0.4.1 | R2-C (barre) | NC-G : cellules de barre en R1 |
| ActionCell de 22 px de haut | NEURAL CELL | SOUND DESIGN, ENGINEERING | 660 occurrences | Hauteur 22 < 24 px | 0.4.1 | R2-D (SOUND DESIGN), R2-E (ENGINEERING) | Hauteur ≥ 24 px |
| NEXUS S, indicateur CC | NEXUS | Tous | 433 sur 501 sans place | Largeur de la sérigraphie | Repli DB2-10 (infobulle, menu, page) | Repli accepté (DB2-10), nouvelle mesure après B2-04 | NX-CC-PLACE |
| Grandes montures HUD (FM NETWORK, BANK LAB, DIAGNOSTICS) | HUD | ENGINEERING | Pleine page | GS-01 : coût du verre proportionnel à la surface | R1 | Selon DB2-12 (R2-E si option A) | GS-01 PASS sur ENG-0, ENG-3, ENG-8 |

R2-C n'est pas une destination automatique : chaque blocage suit la responsabilité architecturale du lot concerné.
R2-C couvre la disposition de PERFORMANCE et la barre, R2-D les plaques de SOUND DESIGN, R2-E le poste ENGINEERING et
l'Inspector, R2-F les réseaux.

## 7. Après validation

1. Application P1 dès la levée de la barrière B2-03, puis P2/P3 et microcopie validés, en commits atomiques par
   catégorie.
2. À chaque étape : générateur et `--check`, tests typographiques, VIS-01, barrière, CI.
3. Mesure exhaustive CE-B2-09 : avant / après, par famille, espace, zoom et configuration ; couverture MIDI Learn
   (DB2-10) et NEURAL CELL (DB2-11).
4. Registre définitif des blocages résiduels.

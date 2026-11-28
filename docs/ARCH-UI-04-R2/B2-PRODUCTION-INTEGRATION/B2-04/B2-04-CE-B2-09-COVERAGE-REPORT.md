# B2-04 — Mesure CE-B2-09 : couverture R1 réelle, avant et après B2-04

Date : 2026-11-29. Norme : [B2-00-ADDENDUM-B2-04.md](../B2-00-ADDENDUM-B2-04.md) §4 (CE-B2-09) et critère **COV-R1**
([B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md)). Instrument : `tests/wrapper/CoverageTests.cpp`.

## 1. Protocole

- **Balayage** : celui de NC-G, TRK-G et PLAS-G. Trois tailles de fenêtre (1440 × 900, 960 × 640, 1920 × 1200), quatre
  zooms (75, 100, 125, 150 %), Inspector ouvert à partir de 1 200 px de large, tous les contextes. Cela donne 12
  configurations × 23 contextes = 276 états. Une occurrence est un composant visible dans un état : ce n'est pas une
  commande unique.
- **Avant** : code final de B2-03 (`b5552a5`), mesuré avec le même instrument, compilé avec `SBD_COV_BEFORE` (aucune
  monture plate à interroger).
- **Après** : code du commit qui introduit COV-R1. Il contient P1, P2/P3, les formats D-5, M-1 et la correction de l'audit.
- **Plateforme** : Linux sous Xvfb, des deux côtés. Les comptes R1 dépendent des métriques de police : les totaux macOS
  publiés servent de contre-mesure, et COV-R1 a aussi tourné sous macOS pour l'après (§6).
- **Fichiers** :
  - avant : [coverage/linux-b5552a5/](coverage/linux-b5552a5/) ;
  - après : [coverage/linux-ce-b2-09/](coverage/linux-ce-b2-09/) ;
  - contenu : `cov-r1-synthese.csv` (comptes par famille, espace, zone, configuration, zoom, rendu, motif et lot) et
    `cov-r1-composants.csv` (occurrences par composant).

Les six dimensions de CE-B2-09 sont mesurées ainsi :

| Dimension | Mesure |
|---|---|
| 1. Famille intégrée | Classe de production présente et vue (huit familles) |
| 2. Composant éligible | Un peintre R1 existe pour ce type de composant. Seule exception : la crête de la barre, un texte 0.4.1 sans peintre R1 (EC-25) |
| 3. Rendu R1 | État publié par le composant : `r1()`, `plasmaR1()`, monture non plate |
| 4. Rendu 0.4.1 conservé | Complément de 3 |
| 5. Motif | Raison publiée par le composant (`r1BlockReason`, `plasmaBlockReason`), DB2-12 B ou EC-25 |
| 6. Lot prévu | Règle de responsabilité de [B2-04-PREPARATION.md](B2-04-PREPARATION.md) §6 : barre et PERFORMANCE → R2-C ; SOUND DESIGN → R2-D ; ENGINEERING et Inspector → R2-E ; montures repliées par DB2-12 B → R2-E |

## 2. Résultat par famille (Linux, R1 / occurrences visibles)

| Famille | Avant (`b5552a5`) | Après | Écart R1 |
|---|---|---|---|
| NEXUS | 3 508 / 3 508 | 3 508 / 3 508 | = |
| PLASMA | 12 / 36 | **36 / 36** | +24 |
| NEURAL CELL | 240 / 540 | 264 / 540 | +24 |
| ActionCell (hors PANIC) | 1 120 / 4 128 | 1 538 / 4 128 | +418 |
| PANIC | 276 / 276 | 276 / 276 | = |
| SYNAPTIC TRACK | 948 / 1 020 | **1 020 / 1 020** | +72 |
| Onglets | 876 / 876 | 876 / 876 | = |
| Cybernetic HUD | 156 / 432 (156 éligibles) | 120 / 432 (156 éligibles) | −36 (DB2-12 B) |
| **Total** | **7 136 / 10 816 (66,0 %)** | **7 638 / 10 816 (70,6 %)** | **+502** |

Aucune occurrence non R1 n'est sans motif, avant comme après.

## 3. Par espace et par zone

| Famille | PERFORMANCE | SOUND DESIGN | ENGINEERING |
|---|---|---|---|
| PLASMA | 12/36 → 36/36 | — | — |
| NEURAL CELL | 0/12 → 0/12 | 228/396 → 252/396 | 12/132 → 12/132 |
| ActionCell | 32/132 → 52/132 | 480/1 680 → 720/1 680 | 608/2 316 → 766/2 316 |
| SYNAPTIC TRACK | 12/12 → 12/12 | 900/972 → 972/972 | 36/36 → 36/36 |
| Cybernetic HUD | 36/48 → 36/48 | 84/228 → 84/228 | 36/156 → **0/156** |

Les familles absentes du tableau sont entièrement R1 dans chaque espace.

| Famille | Barre | Vue | Inspector |
|---|---|---|---|
| NEURAL CELL | 0/276 → 0/276 | 240/264 → 264/264 | — |
| ActionCell | 0/1 932 → **276/1 932** | 384/1 092 → **342/1 092** | 736/1 104 → 920/1 104 |
| Cybernetic HUD | 0/276 → 0/276 | 156/156 → 120/156 | — |

Le zoom ne change presque rien : les quatre zooms donnent 1 908 à 1 911 occurrences R1 sur 2 704 après B2-04 (1 784
avant). La taille 960 × 640 reste la moins couverte (2 177 / 3 176 après, 2 072 avant ; 1440 × 900 et 1920 × 1200 :
2 730 et 2 731 / 3 820).

## 4. Ce qui a changé, et pourquoi

| Changement | Occurrences | Cause |
|---|---|---|
| PLASMA `out.gain` et `perf.balance` en R1 | +24 | Formats D-5 (valeur dans la fenêtre) et unité « bip » retirée (NAM-11) |
| Liste DST : « N1 Asymmetric Wavefolder » | +72 | Libellé d'option P1 (EC-24) |
| NEURAL CELL « Z Gain Compensation », « Z Keep Fundamental » | +24 | Libellés validés plus courts |
| Barre : SAVE en R1 | +276 | « Enregistrer » (52,5 px) ne tenait pas dans 41 px ; SAVE tient |
| Inspector : MIDI LEARN et le verrou Randomize en R1 | +368 | Libellés validés plus courts |
| Inspector : DEFAULT perd le R1 | −184 | « Défaut » tenait ; DEFAULT mesure 44,7 px pour une zone de 43 px |
| ENGINEERING : cinq boutons perdent le R1 | −60 | Capitales anglaises plus larges : CLEAR WT1 et CLEAR WT2 (57,4 px pour 57), COMMIT, FAVORITE, RESET |
| ENGINEERING : REVERT en R1, LOAD en R1 dans une vue sur deux | +18 | « Reprendre » et « Charger » ne tenaient pas ; LOAD tient dans 37 px, pas dans 20 px. ← INSPECTOR reste bloqué, comme « = Inspector » |
| Montures pleine page ENG-0, ENG-3, ENG-8 | −36 | DB2-12 option B : cadre 0.4.1 plat jusqu'à R2-E |

Bilan : +502 occurrences R1 nettes (782 gagnées, 280 perdues). Les pertes, sans troncature, viennent de DEFAULT (184),
de cinq boutons d'ENGINEERING (60) et des montures (36). Elles entrent au registre (§7).

## 5. Dénominateurs

Aucun dénominateur ne change entre l'avant et l'après : NEXUS 3 508, PLASMA 36, NEURAL CELL 540, ActionCell 4 128,
PANIC 276, SYNAPTIC TRACK 1 020, onglets 876, HUD 432. Fichier versionné, contrôlé par COV-R1 :
[B2-04-COVERAGE-DENOMINATORS.csv](B2-04-COVERAGE-DENOMINATORS.csv). Tout écart futur doit y être justifié.

La référence publiée en B2-03 (addendum §4) diffère pour trois familles. Justifications :

- **ActionCell, 1 000 / 4 128** : mesure Windows des étapes B2-03.3 à B2-03.5, antérieure au code final.
- **NC-G comptait PANIC parmi les actions** depuis `2717e32` : 4 404 = 4 128 + 276. Le filtre sur le motif « PANIC… » ne
  l'excluait plus depuis que PANIC est rendu en R1 (motif vide). Correction avec ce commit : exclusion par identité.
  NC-G publie maintenant 4 128 actions hors PANIC.
- **SYNAPTIC TRACK, 1 008** : TRK-G ne compte que `SynapticTrack`. COV-R1 compte aussi le sélecteur du moniteur
  (`ModeSelector`, peintre SYNAPTIC, M21) : +12.
- **Cybernetic HUD** (« couverture partielle documentée ») : 432 occurrences, dont 276 crêtes de barre non éligibles.

## 6. Contre-mesure macOS (cible officielle)

Totaux publiés par la CI (runs 16, code final B2-03, et 22, après M-1) :

| Mesure | Run 16 (`b5552a5`) | Run 22 (`098c4b9`) |
|---|---|---|
| NC-G : NEURAL CELL | 240 / 540 | 264 / 540 |
| NC-G : ActionCell, PANIC compris | 1 384 / 4 404 | 1 838 / 4 404 |
| ActionCell hors PANIC (276 R1 retirés) | 1 108 / 4 128 | 1 562 / 4 128 |
| TRK-G : SYNAPTIC TRACK | 936 / 1 008 | 984 / 1 008 |
| PLAS-G | 12 / 36 | 36 / 36 |
| NX-CC : indicateur MIDI Learn (NEXUS S, 501 paramètres) | 90 | 195 |

Écarts avec Linux, dus aux métriques de police :

- SYNAPTIC : sous macOS seulement, le segment « PH QUANT » dépasse sa largeur R1 (24 occurrences, SOUND DESIGN).
- ActionCell : macOS couvre 24 occurrences de plus que Linux (1 562 contre 1 538). COMMIT (40,8 px) et DEFAULT
  (44,0 px) y restent bloqués.

**COV-R1 sous macOS** (CI du commit de mesure `7fc7d6d` : production 82 et preuves 24, fichiers
[`PB/runs/macos/run24-7fc7d6d/`](../PB/runs/macos/run24-7fc7d6d/)) : **PASS**. Les dénominateurs sont identiques à
ceux de Linux pour les huit familles.

| Famille | Linux | macOS |
|---|---|---|
| NEXUS, PLASMA, PANIC, onglets | Toutes en R1 | Toutes en R1 |
| NEURAL CELL | 264 / 540 | 264 / 540 |
| ActionCell | 1 538 / 4 128 | 1 562 / 4 128 |
| SYNAPTIC TRACK | 1 020 / 1 020 | 996 / 1 020 |
| Cybernetic HUD | 120 / 432 | 120 / 432 |
| **Total** | **7 638 / 10 816** | **7 638 / 10 816** |

Les totaux coïncident : sous macOS, ActionCell gagne 24 occurrences (CLEAR WT1 et CLEAR WT2 tiennent) et SYNAPTIC en
perd 24 (PH QUANT). Lots sous macOS : R2-C (barre) 2 208, R2-E (ENGINEERING) 726, R2-E (Inspector) 184, R2-E (DB2-12 B)
36, R2-D (SOUND DESIGN) 24.

## 7. Registre définitif des blocages résiduels (après B2-04, Linux)

| Blocage | Famille | Espace et zone | Configurations | Occurrences | Motif | Rendu | Lot | Critère de clôture |
|---|---|---|---|---|---|---|---|---|
| ‹, ›, UNDO, REDO, PRESETS, INSPECTOR | ActionCell | Barre | 12 | 6 × 276 = 1 656 | Zone R1 de 5 à 19 px (‹ › : négative) | 0.4.1 | R2-C (barre) | Cellules de barre en R1 (COV-R1) |
| DRONE | NEURAL CELL | Barre | 12 | 276 | 35,6 px pour une zone de 34 px (un emplacement plus large de 3 px suffirait) | 0.4.1 | R2-C (barre) | Idem |
| Crête de la barre (EC-25) | HUD | Barre | 12 | 276 | Hauteur 24 < 44 px, texte sans peintre R1 | Texte 0.4.1 | R2-C (barre) | HUD compact R1 dans la barre |
| + ROUTE, − ROUTE | ActionCell | ENGINEERING, vue | 12 | 660 | Hauteur 22 < 24 px | 0.4.1 | R2-E | Hauteur ≥ 24 px |
| CLEAR WT1, CLEAR WT2, COMMIT, FAVORITE, RESET, ← INSPECTOR, GENERATE, LOAD | ActionCell | ENGINEERING, vue | 12 (GENERATE, LOAD : 6) | 90 | Libellé plus large que la zone R1, de 0,4 à 34 px | 0.4.1 | R2-E | Zone R1 ≥ libellé validé |
| DEFAULT | ActionCell | Inspector | 8 | 184 | 44,7 px pour 43 px | 0.4.1 | R2-E (Inspector) | Idem |
| Montures FM NETWORK, BANK LAB, DIAGNOSTICS | HUD | ENGINEERING, vue | 12 | 36 | DB2-12 B : cadre 0.4.1 plat | Cadre 0.4.1, contenu R1 | R2-E | Monture R1 avec GS-01 dans le seuil |
| Segment PH QUANT (macOS seulement) | SYNAPTIC TRACK | SOUND DESIGN | — | 24 | Segment plus large que sa largeur R1 | 0.4.1 | R2-D | TRK-G sans blocage sous macOS |
| **Total Linux** | | | | **3 178** | | | | |

Hors rendu, la nomenclature garde deux points ouverts : les 18 options Z en arrêt ciblé (EC-28, DB2-13 ; gabarit R1
avec libellé de production) et les 10 occurrences sans élément de production (EC-27, R2-E).

Aucun blocage n'est clos par simple transfert. Chacun reste traçable dans COV-R1 jusqu'à sa résolution ou jusqu'à
l'acceptation explicite de son repli.

## 8. Réévaluation des écarts EC-21 à EC-25

| Écart | Avant | Après | État |
|---|---|---|---|
| EC-21 (indicateur MIDI Learn, NEXUS S) | S 90 / 501 (macOS), 113 (Linux) ; XL 458 | S 195 / 501 (macOS et Linux) ; XL 458 | Repli DB2-10 maintenu. Couverture S plus que doublée. Reste ouvert (pas de couverture graphique complète) |
| EC-22 (géométrie PLASMA) | 12 / 36 | 36 / 36 (Linux et macOS) | **Levé** : les trois PLASMA en R1 |
| EC-23 (NEURAL CELL et ActionCell) | 240 / 540 ; 1 120 / 4 128 (Linux) | 264 / 540 ; 1 538 / 4 128 (Linux), 1 562 (macOS) | Ouvert : blocages de barre (R2-C), de hauteur et de libellé (R2-E), §7 |
| EC-24 (option N1 Asymmetric Wavefolder) | 72 occurrences 0.4.1 | 0 | **Levé**. Nouveau blocage sous macOS seulement : segment PH QUANT (24, R2-D) |
| EC-25 (crête de la barre) | Texte 0.4.1 | Inchangé | Ouvert, R2-C |

## 9. Limites

- L'avant n'est mesuré que sous Linux. Les comptes R1 dépendent des polices : sous macOS, ±24 occurrences selon la
  famille (§6). Les dénominateurs sont identiques sur les deux plateformes ; COV-R1 le vérifie sous macOS à chaque
  exécution de la CI.
- Une occurrence est un état d'affichage, pas une commande : une cellule de barre compte 276 fois.
- L'éditeur de banque (classe locale d'`EngineeringView.cpp`) est reconnu par son nom de type. Son état plat est fixé
  par le code (DB2-12 B), il n'est pas interrogé.
- Les plaques (`Plate`) et les widgets JUCE hors familles ne sont pas dans les dénominateurs, avant comme après.

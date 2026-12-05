# ARCH-UI-04-R2-A — registre des décisions

Ce registre consigne les **15 arbitrages validés** par le propriétaire. Ils ne sont pas rouverts par R2-A. Chaque
arbitrage est accompagné de son texte normatif, de ses limites et des exigences qu'il produit. Les modalités que le
propriétaire n'a pas validées sont classées à part (§3). Elles ne sont pas normatives.

## 1. Arbitrages validés

| ID | Domaine | Option retenue | Texte normatif (traduction R2) | Ce que l'arbitrage n'autorise pas | Exigences dérivées |
|---|---|---|---|---|---|
| DA-A01 | Langue et nomenclature | **C — English technical compact** | Toute l'interface visible est en anglais. La sérigraphie est compacte, en majuscules, et dépend du contexte. Le nom complet anglais apparaît au focus, dans l'Inspector et dans l'infobulle. | Renommer les noms hôtes ou les StableID. Abréger au point de créer une homonymie. Appliquer automatiquement les 1 102 propositions Codex. | NAM-01..NAM-14 |
| DA-A02 | Identité globale | **C — SYMBIOTIC INDUSTRIAL Hybrid** | Le châssis industriel porte des signaux vivants issus du moteur (master §4) | Un décor animé sans donnée. Le style CRT ou rétro. L'abandon de la palette de référence. | DS-01..DS-05 |
| DA-A03 | Commandes continues | **C — NEXUS Hybrid** | Rotatif usiné : index de Base, anneau d'Effective, marques de modulation. Trois tailles (XL, S, Micro). | Changer les gestes ou la granularité de l'automation | NX-01..NX-12 |
| DA-A04 | Interrupteurs et actions | **C — NEURAL CELL Hybrid** | Cellule à six types distincts (action instantanée, bascule, armement, sélection exclusive, sûreté, indisponible). L'état est porté par la forme et le texte. | Fusionner FREEZE, ARM, AUTHORIZE et CAPTURE. Modifier PANIC. | NC-01..NC-10 |
| DA-A05 | Afficheurs | **D — Cybernetic Display** (et non Optical Glass Hybrid) | Instrumentation futuriste : graduations techniques, marqueurs lumineux maîtrisés, données dynamiques, encadrements optiques, hiérarchie stricte. S'applique aux valeurs, courbes, enveloppes, tables WT, analyseurs, crêtes, états et diagnostics. | Afficher une mesure non publiée. Le balayage CRT. Les faux instruments de mesure. | CD-01..CD-08 |
| DA-A06 | Canaux | **C — Plasma Hybrid** | Curseur mécanique, canal lumineux de Base, marqueur d'Effective indépendant, graduations et unité lisibles. La mesure audio est visuellement distincte. | Confondre gain réglé et crête mesurée | PL-01..PL-06 |
| DA-A07 | Core | **C — Hybrid Reactive Core** | Core central X = `cross.fwd`, Y = `cross.rev`, Z = `cross.master`, réactif aux valeurs Effective. Alternative numérique et repli 2D. | Livrer un rendu 3D avant ARCH-UI-05. Changer les axes. Laisser l'animation compromettre les gestes. | CORE-01..CORE-16 |
| DA-A08 | PERFORMANCE | **C — Adaptive Instrument** | L'organisation s'adapte à la taille et à l'Inspector. Les éléments essentiels ne sont jamais masqués sans indication. L'objectif est d'éviter le défilement au nominal et au minimum. | Masquer PANIC, la crête de sortie ou l'état d'autonomie. Faire défiler la PERFORMANCE au nominal à 100 %. | WS-P01..WS-P16 |
| DA-A09 | SOUND DESIGN | **C — Adaptive Engine Workspace** | WT, FM et CROSS restent simultanément accessibles. La répartition des surfaces suit le contexte d'édition explicite (WT XYZ, WT Z, FM, CROSS, PROCESS, MOD), dans l'ordre réel du moteur. | Redistribuer les zones pendant un geste. Réordonner le DSP ou changer les capacités des moteurs. Rendre inaccessible un paramètre conditionnel. | WS-S01..WS-S10 |
| DA-A10 | ENGINEERING | **C — Engineering Workbench** | Cinq groupes : NETWORK (FM, CROSS), MODULATION (Mod Matrix, MIDI Learn), BANK LAB, STATE (Voice/Tuning, Presets/State, Captures/Assets), TOOLS (Randomize, Diagnostics). Les dix outils sont conservés. | Supprimer ou fusionner un outil. Dégrader significativement les parcours actuels. | WS-E01..WS-E09 |
| DA-A11 | Inspector | **C — Adaptive Inspector** | Ordre d'affichage : 1 nom complet, 2 Base, 3 Effective, 4 plage et unité, 5 modulations, 6 automation, 7 détails techniques, 8 StableID et diagnostics. Mode compact selon l'espace. | Masquer Base ou Effective en mode compact. Monopoliser une part disproportionnée de la façade. | WS-I01..WS-I10 |
| DA-A12 | Représentation des réseaux | **D — Neural Network** | FM Network, CROSS Network et Global Modulation Matrix sont représentés comme des réseaux de nœuds et de liaisons | Un patcher libre. Une modification de topologie ou de causalité. Un modèle de routage artificiellement identique pour les trois réseaux. | NN-01..NN-08, NN-26, NN-27 |
| DA-A13 | Adaptativité des réseaux | **C — Adaptive Neural Network** | Positions des nœuds stables. Filtres, focus et regroupement suivent l'usage. Lisibilité garantie à la densité maximale. | Déplacer des nœuds spontanément. Réorganiser pendant un geste. | NN-09..NN-16, NN-25 |
| DA-A14 | Double vue | **C — Dual View** | Vues NEURAL et TABLE sur les mêmes paramètres, le même état, les mêmes identités de route, avec sélection synchronisée et transactions identiques. Changer de vue n'écrit rien. | Deux modèles de données. Une vue qui écrit l'état. | NN-17..NN-24 |
| DA-A15 | Flux du signal | **C — Reactive Signal Flow** | Le flux réagit à l'activité réelle publiée par le moteur | Une animation décorative. Une donnée non publiée. Une modification du moteur sans autorisation distincte. | TEL-01..TEL-09 |

Les identifiants d'exigences renvoient à [R2-ACCEPTANCE-MATRIX.md](R2-ACCEPTANCE-MATRIX.md).

## 2. Éléments dérivés (conséquences directes, normatives)

| ID | Élément | Arbitrages | Justification |
|---|---|---|---|
| DE-01 | Les libellés courts sont des alias d'affichage. Le nom hôte reste celui du registre. | DA-A01 + INV-02 | L'automation et les sessions existantes dépendent des noms hôtes |
| DE-02 | Une même fonction porte le même libellé court dans tous les espaces. Un même libellé ne désigne jamais deux fonctions dans un même champ visuel. | DA-A01 | Constat Codex DA-09 : homonymie « Z Master » |
| DE-03 | La grammaire de route est unique : `SOURCE→DEST`, flèche unique, ports en majuscules | DA-A01, A12, A14 | Constat Codex DA-08 |
| DE-04 | La crête de sortie (PEAK, dBFS) est un afficheur de mesure permanent. Elle n'est pas un libellé du gain. | DA-A06, A08 | Codex P1-01 |
| DE-05 | Les vues NEURAL et TABLE partagent les composants de liaison (`ParamLink`) et les transactions (`Topology` / `ModMatrix`) | DA-A14 | Aucun second modèle |
| DE-06 | Le Core accepte le geste XY sur le plan X/Y et le geste Z sur un canal dédié. Les trois axes restent pilotables au clavier et par saisie numérique. | DA-A07 | Accessibilité, automation |
| DE-07 | Les cinq groupes ENGINEERING sont des niveaux de navigation, pas de nouveaux espaces | DA-A10 | Les trois espaces restent |
| DE-08 | Toute animation est une projection d'une donnée publiée. Trois cadences distinctes (C05) : lecture de la télémétrie (30 Hz en 0.4.1), rafraîchissement des composants (à la lecture ou à l'événement) et rendu du futur Core 3D (fixé par ARCH-UI-05, pas imposé à 30 FPS). Une interpolation visuelle ne crée pas de donnée. | DA-A02, A05, A15 | INV-11 |

## 3. Propositions non validées (non normatives)

| ID | Proposition | Origine | Statut |
|---|---|---|---|
| PR-01 | Modes de réactivité du flux OFF / REACTIVE / IMMERSIVE | Brief R2-A | **Tranchée par OD-07 (propriétaire, 2026-12-01)** : OFF et REACTIVE seulement (pas d'IMMERSIVE, donc aucune estimation dans le flux) ; REACTIVE au premier lancement ; choix retenu comme préférence de l'ordinateur, jamais dans le preset. Précisé en G-02 (propriétaire, 2026-12-01, sur captures macOS) : forme du SIGNAL FLOW validée (124 px) ; OFF arrête le flux, les réseaux et les repères Effective des commandes, jamais les mesures ni les états ; interrupteur dans ENGINEERING › DIAGNOSTICS. Production validée en G-03 (propriétaire, 2026-12-01, captures macOS du run 94) ; réserve ENG-2 de R2-F : correction par image tentée en G-03c sur décision du propriétaire, en échec sous macOS (RG-ENG2, run 95 : gain 13 à 19 %, mémoire ×1,73), retirée ; ENG-2 gardée en réserve (seconde décision du propriétaire, 2026-12-01). Sémantique : [R2-TELEMETRY-FEASIBILITY.md](R2-TELEMETRY-FEASIBILITY.md) §5 ; lot : [G-REACTIVE-FLOW](G-REACTIVE-FLOW/README.md). |
| PR-02 | Seuils de disposition PERFORMANCE (WIDE / COMPACT / MINIMAL) | R2-A | Seuils candidats ([R2-WORKSPACE-SPEC.md](R2-WORKSPACE-SPEC.md) §2.4). Arbitrage OD-04. |
| PR-03 | Inspector adaptatif DOCKED / BAND / DRAWER. Passage hors de DOCKED quand l'ancrage ramènerait le canvas logique sous 1 080 px. | Codex DA-12, P1-04, R2-A | Seuil candidat. Arbitrage OD-05. |
| PR-04 | Plancher typographique de 9 px écran pour les repères critiques à 75 % | Codex P1-05 | Seuil candidat. Arbitrage OD-06. |
| PR-05 | Boutons de barre « Ouvrir » / « Enregistrer » renommés PRESETS et SAVE… (navigation vers Presets/State) | R2-A, constat Codex | Proposition de nomenclature (CSV) |
| PR-06 | Libellés contextuels FM INDEX / FM FDBK en PERFORMANCE | ARCH-UI-03 §8 (non arbitré) | Conservés tels quels, à arbitrer (OD-08) |
| PR-07 | Libellés courts du CSV hors exemples du propriétaire | R2-A | « Proposé R2-A — validation propriétaire » |
| PR-08 | Exemples du brief (X, WT Z, CROSS LVL, FREQ, RES, FDBK, FB MODE, ATK, REL, MIX, GAIN, ARM, FREEZE, AUTHORIZE, CAPTURE, BASE, EFFECTIVE) | Propriétaire, à titre d'orientation | « Orientation propriétaire (§7) — à confirmer R2-B ». Écart R2-A : `out.gain` → OUT GAIN (et non GAIN), pour le distinguer du GAIN de sortie des étages. |
| PR-09 | Rattacher l'application de la nomenclature à R2-B (le brief définit R2-B comme « composants et tokens graphiques ») | R2-A | Proposition (OD-18) |
| PR-10 | Sous-lots R2-F1 (réseaux fixes FM, CROSS) et R2-F2 (matrice configurable) | R2-A, brief §19 | Proposition (OD-19) |

## 3 bis. Arbitrages complémentaires (R2-B1)

OD-01 B, OD-02 B, OD-06 B, OD-10 B, OD-11 B, OD-17 A, OD-18 A : détail dans `R2-RISKS-AND-OPEN-DECISIONS.md` §2 bis.
PR-09 (nomenclature rattachée à R2-B) est donc retenue (OD-18 A).

Corrections issues de la contre-expertise de R2-A, intégrées en R2-B1 :

| ID | Correction | Documents |
|---|---|---|
| C01 | Les 2 213 occurrences sont mesurées avec les polices JUCE (PT-02). Les largeurs du CSV R2-A restent des estimations. | `B1-COMPONENT-LAB/TYPOGRAPHY-MEASUREMENTS.csv` |
| C02 | Les outils de génération et de vérification sont versionnés (`lab/tools/`). Le CSV se régénère à l'identique, octet pour octet. | `lab/README.md` |
| C03 | Le spectre est indicatif dans toute sa bande affichée, la limite à fs/4 n'empêche pas la contamination par repliement | `R2-TELEMETRY-FEASIBILITY.md` T-19, RK-17, CD-06 |
| C04 | STOP, SUSPENDED et silence sont trois états distincts ; SUBDESTRUCKT peut produire un signal transport arrêté | TEL-05 |
| C05 | Trois cadences distinctes ; 30 FPS non imposé au rendu ARCH-UI-05 | DE-08, TEL-04, contrat Core §7 |
| C06 | `tests/known_failures.txt` : dix entrées = huit échecs documentés + deux critères remplacés (ZC-15, TA-15) | INV-09, réserves |

## 3 ter. Arbitrages artistiques du Component Lab (R2-B1-R1)

| ID | Option | Décision |
|---|---|---|
| LAB-A01 | A | Conservation des NEXUS Hybrid (géométrie, moletage XL, biseau S, Micro, index, graduations, arc BASE, marqueur EFFECTIVE, fenêtre numérique, états) |
| LAB-A02 | B | NEURAL CELL Machined Titanium |
| LAB-A03 | B | SYNAPTIC Machined Track |
| LAB-A04 | C | Cybernetic HUD (neuf variantes) |
| LAB-A05 | A | Conservation de l'apparence PLASMA |
| LAB-A06 | C | Symbiotic Industrial Hybrid |
| LAB-A07.1 | B | PANIC : libellé carbone sur rouge (≥ 4,5:1 sur la surface rendue) |
| LAB-A07.2 | C | PLASMA vertical STANDARD 64 x 180 et COMPACT 48 x 150, même composant |
| LAB-A08 | B | Nomenclature P1 optimisée : AMOUNT et MODE sous CROSS AUDIO (XAUDIO abandonné), KEEP FUND, OUT GAIN ; P2 et P3 restent sous OD-02 |

Application et preuves : `B1-R1-FINAL-ARTISTIC-REFINEMENT/LAB-ARTISTIC-DECISIONS.md`. PR-05 et PR-08 sont
précisées par LAB-A08 ; la variante PANIC et le gabarit PLASMA vertical, soumis en B1, sont tranchés.

## 3 quater. Validation artistique finale (AR-15) et gel du Design System R1

| ID | Option | Décision | Date |
|---|---|---|---|
| AR-15 | A | Validation artistique complète du Component Lab R1 : **PASS** (décision humaine). B1-R1 GO FINAL ; Design System R1 gelé (NEXUS Hybrid, NEURAL CELL Machined Titanium, SYNAPTIC Machined Track, Cybernetic HUD, PLASMA STANDARD et COMPACT, PANIC carbone sur rouge, tokens Symbiotic Industrial Hybrid, nomenclature R1) ; R2-B2 autorisé en commençant par R2-B2-00 seul. Toute modification du Design System R1 exige un nouvel arbitrage. | 2026-11-28 |

Trace : `B1-R1-FINAL-ARTISTIC-REFINEMENT/OWNER-DECISION-AR15.md`. Décisions ouvertes par R2-B2-00 : DB2-01 à DB2-07
(`B2-PRODUCTION-INTEGRATION/B2-00-DOSSIER.md` §12).

## 3 quinquies. Arbitrages R2-B2 (DB2) et amendements de contre-expertise (CE-B2)

| ID | Option | Décision | Date |
|---|---|---|---|
| DB2-01 | C | M3 de base minimum officiel ; M1 et M2 hors support ; mesures M1 complémentaires autorisées sans extension du support | 2026-11-28 |
| DB2-02 | A | Gestes PLASMA 0.4.1 conservés ; PL-06 amendé | 2026-11-28 |
| DB2-03 | B | P2, P3 et microcopie validés par lots groupés en B2-04 ; interface finale entièrement en anglais ; NAM-01 à la clôture | 2026-11-28 |
| DB2-04 | A | 0.4.1 pendant l'intégration ; 0.5.0 préparée à la clôture, sur autorisation finale | 2026-11-28 |
| DB2-05 | A | Monture HUD R1 seule pour les afficheurs sans variante validée | 2026-11-28 |
| DB2-06 | A | Habillage R1 des widgets JUCE génériques par le LookAndFeel | 2026-11-28 |
| DB2-07 | B | Seuils GS-01 à GS-07 définitifs (amendés) | 2026-11-28 |
| CE-B2-01 à 05 | — | Tests de reproduction permanents ; géométrie PLASMA par surface utile ; indépendance des preuves visuelles ; robustesse de GC-01 ; corrections EC-01 à EC-03 autorisées | 2026-11-28 |

Texte normatif : `B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM.md`. R2-B2-00 : GO ; R2-B2 : exécution autorisée.

## 3 sexies. DB2-08 (2026-11-28)

| ID | Option | Décision |
|---|---|---|
| DB2-08 | A | Zone active des PLASMA limitée au canal : clic absolu et geste de modification seulement dans le canal ; libellé et valeur sans écriture (valeur : double-clic = saisie). Vertical et horizontal. Correction d'EC-17 en B2-03 (2). |

PB-02a (Core) et PB-02d (éditeur d'enveloppe) sont **reclassés défauts fonctionnels majeurs**, à corriger obligatoirement
en R2-C et R2-D avant toute validation pré-BETA. **DB2-09** (EC-19) est ouvert. Texte :
`B2-PRODUCTION-INTEGRATION/B2-DECISIONS-PENDING.md`.

## 3 septies. DB2-09 et CE-B2-06 à CE-B2-08 (2026-11-28)

| ID | Option | Décision |
|---|---|---|
| DB2-09 | B | Plus de réinitialisation par double-clic dans le canal des PLASMA ; retour au défaut par Alt+clic, Suppr et menu |
| CE-B2-06 | — | Performances audio : l'intégrité de `source/` et de `plugin/` ne suffit pas ; GS-04 et GS-07 restent non concluants sans preuve |
| CE-B2-07 | — | Évolution du banc GC-01 versionnée, référence rejouée, A/A, aucune comparaison entre méthodologies |
| CE-B2-08 | — | Indicateur MIDI Learn (CC) des NEXUS conservé en surimpression R1 (EC-21) |

B2-02 : GO technique avec réserves GC-01. B2-03 : exécution autorisée. Texte : `B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM-B2-03.md`.

## 3 octies. DB2-10, DB2-11 et CE-B2-09 à CE-B2-12 (2026-11-28)

| ID | Option | Décision |
|---|---|---|
| DB2-10 | A | Indicateur MIDI Learn dans la sérigraphie quand la place est libre, sans recouvrement ; sinon infobulle, menu contextuel et page MIDI Learn ; NX-CC permanent |
| DB2-11 | A | Icône d'impulsion conservée sur les actions ; rendu R1 seulement si le libellé tient ; NC-G et NC-STATES permanents |
| CE-B2-09 | — | Couverture réelle du Design System R1 suivie selon six dimensions, avant / après B2-04 |
| CE-B2-10 | — | Seuils GC-01 relatifs et absolus indépendants ; statuts PASS, ÉCHEC, NON CONCLUANT, NON EXÉCUTÉ ; campagne ciblée si insuffisant |
| CE-B2-11 | — | Preuves structurelles du HUD ; quatre dimensions de conformité distinctes |
| CE-B2-12 | — | Un dossier de preuves par campagne, identification complète, aucun écrasement |

B2-03 : intégration des six familles réalisée, clôture technique sous conditions. B2-04 : préparation documentaire
autorisée. Les onze arbitrages DB2 et les douze amendements CE-B2 sont validés. Texte :
`B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM-B2-04.md`.

## 3 nonies. DB2-12, validation groupée B2-04 et écrivain unique (2026-11-28, 21 h 49)

| ID | Option | Décision |
|---|---|---|
| DB2-12 | A | Réserve GS-01 acceptée sur ENG-0, ENG-3 et ENG-8 (rendu à froid seulement), avec quatre clauses : portée limitée ; borne absolue **GS-01-ABS ≤ 33 ms** sur M3 (B2-07), enregistrée avant mesure ; sortie à R2-E (surface des montures bornée ou GS-01 PASS, sinon nouvel arbitrage) ; **bascule sur B approuvée d'avance** si la hausse mémoire de 18 à 20 Mo (GS-05) est attribuée aux grandes montures |
| B2-04 (DB2-03) | — | D-1 à D-8 et M-1 validés, avec trois amendements : noms complets des 16 options de type Z ; `WT→FM` et `FM→WT` (DE-03) ; harmonisations M-1 (« every 2nd sample », « Dropped events ») |
| Écrivain unique | — | La session de passation écrit seule sur la branche ; la session d'exécution est fermée |
| B2-03 | — | **GO technique avec réserves** (CL-01 à CL-09 satisfaits, CL-08 par DB2-12) |

Texte normatif : `B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM-B2-04-APPLICATION.md`.

## Décisions de la recette physique du 2026-12-01 (R2-H), par étape du plan d'action

Source : [`H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md`](H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md) (21 points
relevés par le propriétaire, ses décisions cochées pendant la recette). Seules les décisions qui **modifient un arbitrage
ou un critère antérieur** sont reprises ici ; les autres sont dans le bilan.

| Décision | Choix du propriétaire | Arbitrage ou critère antérieur modifié | Application |
|---|---|---|---|
| INC-01 (2026-12-01 ; précision cochée à 23 h 35) | Inspector **fermé par défaut, toujours fermé à l'ouverture** de la fenêtre ; ouvert au besoin par le bouton INSPECTOR ; rien n'est mémorisé | L'Inspector était ouvert à l'ouverture de l'éditeur (WS-P03 se lisait Inspector ouvert) | R2-I ([`I-CORRECTIONS/`](I-CORRECTIONS/README.md)) |
| INC-10 (2026-12-01) | **Maintien de crête** (environ 1,5 s, clic pour remettre à zéro, mention HOLD) sur tous les afficheurs dB ; les barres restent rapides | CD-05 (maintien côté interface) ne visait que PERFORMANCE › OUTPUT ; la barre du haut affichait la crête du dernier bloc (clauses d'EC-25 et de TEL-PEAK remplacées, listées dans R2-I) | R2-I |
| INC-13 (2026-12-01) | Colonnes de SOUND DESIGN : la colonne active s'élargit **au survol, sans délai, et seulement si son contenu en a besoin** ; jamais pendant un geste ; animation courte ; contour actif immédiat | D-04 (2026-11-29) : colonne en cours désignée par clic, appliquée 600 ms après le geste ; place en trop partagée 2 : 1 : 1 dans tous les cas. Le partage 2 : 1 : 1 n'est conservé que pour une colonne servie qui défile encore ; clauses de SD-FOCUS remplacées, listées dans R2-I | R2-I |
| INC-08 (2026-12-01) | WT X, WT Y, WT Z et FM INDEX passent du gabarit **NEXUS XL (132 × 150) au gabarit NEXUS S (84 × 96)** dans PERFORMANCE ; texte technique sous FM INDEX retiré | **Nouvel arbitrage du Design System R1 gelé** (AR-15 : « toute modification du Design System R1 exige un nouvel arbitrage ») : l'usage du gabarit XL pour ces quatre commandes est abandonné ; les gabarits eux-mêmes ne changent pas | Étape 2 (nouvelle PERFORMANCE, sur maquette) |
| INC-02, INC-03, INC-09, INC-12 (2026-12-01) | Onglets XY et NETWORK retirés du MONITOR ; plaque AUTONOMOUS STATES retirée de PERFORMANCE ; PEAK et compteurs retirés d'OUTPUT | Composition de PERFORMANCE validée en R2-C (PT-06) | INC-03 : R2-I (`0908ac3`) ; le reste : R2-J ([`J-PERFORMANCE/`](J-PERFORMANCE/README.md)), proposition codée et validée sur captures du rendu réel (« Oui, avec des retouches », 2026-12-02), sans maquette préalable (écart de méthode déclaré) |
| INC-14 (2026-12-01) | Règle générale : pas d'onglets tant que la place suffit ; onglets seulement quand les commandes remplissent le panneau | Onglets locaux des colonnes de SOUND DESIGN et groupes d'outils d'ENGINEERING (R2-D, R2-E) | Étapes 3 et 7 (sur maquette) |
| INC-06, INC-07 (2026-12-01) ; retouches cochées le 2026-12-02 (« Afficheur XY trop étroit », « Cadre BALANCE encore vide ») | BALANCE réduite à **un bouton** (NEXUS S) ; MACROS : **un seul nom par macro**, celui que l'utilisateur donne, à la place du libellé « M1 » à « M4 » ; afficheur XY de WAVETABLE élargi et pilotable | Occurrences validées de la nomenclature R1 (P1) : `perf.balance` PLASMA H, `out.gain` PLASMA V, libellés courts M1 à M4, `perf.balance.note` (PRE-CHAIN) ; onze occurrences retirées, quatorze textes M-1 retirés ou déplacés (listes fermées du lot) | R2-J ([`J-PERFORMANCE/`](J-PERFORMANCE/README.md)) |
| Méthode (2026-12-02, 8 h 00) | « On verra les tests plus tard, passons à toutes les autre modif il faut avancer » : la revérification en main des deux changements de R2-I et le jugement d'ensemble E-08 sont **reportés** ; les étapes suivantes s'enchaînent | Décision du même jour vers 6 h 10 : « Non, attendez l'essai » avant d'ouvrir l'étape 2 | R2-J ouvert sans attendre ; R2-I reste ouvert |
| Taille des boutons de PERFORMANCE (2026-12-02, case cochée) | **NEXUS Micro (64 × 74) partout** dans PERFORMANCE, pour ajouter des réglages (filtres, enveloppe d'ampli, LFO, niveaux et accord) | **Nouvel arbitrage du Design System R1 gelé** (AR-15), qui remplace celui d'INC-08 (NEXUS S, appliqué en R2-J le même jour) : le gabarit Micro était réservé aux matrices, réseaux et listes denses | Lot suivant R2-J, sur maquette dans le plugin ; à juger à l'essai en main |
| SYMBIOTIC CORE (2026-12-02, cases cochées) | Le carré à glisser et ses anneaux décoratifs sont remplacés par la **« figure croisée »** : écran X-Y tracé par les deux moteurs (calculé d'après les réglages, mention affichée), glissable à la souris, et trois boutons (WT→FM, FM→WT, CROSS LVL) | Composition du Core validée en R2-C (CORE-01 à CORE-10, dont CORE-04 « plan d'au moins 300 px ») ; rendu 3D du Core prévu en ARCH-UI-05 | Lot R2-K, sur maquette puis dans le plugin |
| Aspect des boutons NEXUS (2026-12-02, case cochée) | **Arc de valeur épais dans la couleur de la zone** (niveau B) ; corps, bord et index inchangés | **Nouvel arbitrage du Design System R1 gelé** (AR-15 ; LAB-A01 conservait l'arc BASE tel quel) ; références visuelles R1 du laboratoire à refaire | Lot R2-K |
| Couleur des harmoniques du prisme (2026-12-02, réponse écrite) | « Pourquoi pas une déclinaisons du vert wt » : teintes du vert WT, claires pour la 1ʳᵉ harmonique, plus profondes vers la 16ᵉ | Maquette n° 8 : harmoniques ambre (couleur de la zone FM) | Appliqué au prisme (R2-K, K-4) ; `K-PERFORMANCE-2/README.md` |
| Marquage d'un réglage inutilisé dans PERFORMANCE (2026-12-02, réponse écrite) | « Capuchon du bouton rouge seulement » : dessus du bouton rouge, ni hachures ni mot ; raison en infobulle | Design System R1 : hachures et mention INACTIVE ; rouge réservé aux alertes et à PANIC (**écart déclaré**) | Option du peintre NEXUS, nouvelle PERFORMANCE seulement (R2-K) ; SOUND DESIGN et sélecteurs compacts non tranchés |
| Verrou du moteur (2026-12-02, 13 h 07, case cochée) | Source de l'écran onde FM et de la figure croisée : **« Mesuré par le moteur »** ; le verrou de `source/` est levé pour la seule mission M-K5 (publier le signal FM, le signal WT et la fréquence de la note ; aucun changement du son) | DSP FINAL LOCK : `source/` identique à `d2d08ac` | Mission M-K5, critères RK-ENG-01 à 04 (`K-PERFORMANCE-2/README.md`) ; mission close (RK-ENG-01 à 04 PASS, G-18rt PASS) ; **nouvelle référence du verrou de `source/` : `14392b2`** |
| Référence de la figure croisée (2026-12-02, 13 h 51, case cochée) | **« Pas de pointillé »** : la figure croisée montre seulement les signaux mesurés et leur traîne | Décision du matin : courbe « sans échange » en pointillé, figure calculée | RK-CORE-01 : deux clauses remplacées avant mesure (`K-PERFORMANCE-2/README.md`, K-6) |
| Réseau FM de la nouvelle PERFORMANCE (2026-12-02, 15 h 32, case cochée sur deux captures réelles) | **« Droite, réseau élargi »** : réglages de la plaque FM // NETWORK · TONE sur 3 colonnes, réseau plus large, toutes les liaisons étiquetées | Maquette n° 8 : réseau petit, grille de 4 colonnes avec trois cases vides | Appliqué (R2-K, K-7) ; RI-NET-02 PASS |
| Nouvelle PERFORMANCE dans une petite fenêtre (2026-12-02, K-7, case cochée) | **« Défilement »** : sous 1440 × 818 logiques, la page garde sa disposition et la taille de ses commandes, la vue défile | R2-I (RI-INSP-02) : à 960 × 640, PERFORMANCE tient sans défilement | Appliqué (R2-K, K-7) ; RI-INSP-02 retiré, remplacé par RK-LAY-03 PASS |
| Libellés de la nouvelle PERFORMANCE (2026-12-02, K-7, case cochée sur le tableau envoyé) | **« Ceux de la nouvelle page »** : 66 occurrences ajoutées à la nomenclature, validées ; 10 retirées | Occurrences validées de la nomenclature R1 et de R2-J pour l'ancienne PERFORMANCE | Appliqué (R2-K, K-7) ; `K-LABEL-ADDITIONS.csv`, `K-RETIRED-OCCURRENCES.csv` |
| Ordre de la suite (2026-12-02, 22 h 35, cases cochées) | **« INC-22 puis SOUND DESIGN »** ; mission moteur : **« Cahier des charges d'abord »** ; lenteurs : **« Dans chaque étape »** | Plan d'action de la recette R2-H | Appliqué |
| Mission moteur (2026-12-02, 23 h 10 à 23 h 12, cases cochées) | Cahier des charges **validé** ; verrou de `source/` levé pour **MM-1 (R-30) seul** ; anciens morceaux **corrigés aussi** ; registre **au-delà de 703 paramètres accepté** pour MM-2 à MM-4 (chacun attend sa propre levée du verrou) | Verrou du moteur (`14392b2`), registre figé à 703 | `N-MISSION-MOTEUR/CAHIER-DES-CHARGES.md` §5 ; MM-1 réalisé le 2026-12-03 |
| Nouveau SOUND DESIGN (2026-12-02, 23 h 12, cases cochées) | Maquettes n° 1 **« OK, on code ça »** ; CROSS **sur sa propre page** | SOUND DESIGN à sous-onglets (ENGINES, PROCESS, MODULATION) | `M-SOUND-DESIGN/README.md` ; code à venir |
| INC-22, correction (2026-12-03, ~8 h 05, case cochée) | **« Partout, touche plugin/ »** : verrou de `plugin/` levé pour cette correction seule | `plugin/` identique à `04b5123` | Appliqué (`9efb24e5`, nouvelle référence de `plugin/`) ; L-04, L-05 PASS ; L-06 dans Reason à faire |
| Modulation à la Serum, O-1 (2026-12-03, 13 h 20, cases cochées) | Cahier des charges **validé** ; un anneau par source (trois puis « +n ») ; 25 % au dépôt ; profondeur en tirant l'anneau ; anneau fin sur les Micro | Modulation par l'Inspector et ENGINEERING seulement | Appliqué (`O-MODULATION/README.md`, O-1a à O-1f) |
| Modulation à la Serum, mise en service (2026-12-03, réponses lues à 16 h 02) | Textes **validés** ; profondeur entendue en direct : verrou de `plugin/` **levé pour le seul geste de la matrice** ; **mise en service** pour l'essai du lendemain | Clause (c) de MO-RING-02 (« la matrice ne change pas pendant le glisser ») ; référence de `plugin/` `9efb24e5` | Appliqué (`808edb47`, nouvelle référence de `plugin/`) ; essai dans Reason à faire |
| Gestes de Serum, O-1i (2026-12-03, réponses lues à 16 h 28 et 16 h 29) | **Alt + glisser** sur un bouton modulé = profondeur ; **Maj + Alt + clic** et clic droit = Unipolar / Bipolar (textes validés) ; double-clic **inchangé** ; **ce soir**, pour l'essai du lendemain | Clause « Alt + clic (existant) inchangé » de SERUM-RESET (R2-E), désormais réservée aux boutons sans modulation | Appliqué (`83d87334`) ; MO-ALT-01, MO-POL-01 PASS (Linux et Mac) ; essai dans Reason à faire |
| Page MATRIX, O-2 (2026-12-03, réponses lues à 17 h 46, cases cochées sur la maquette) | **5e onglet du SOUND DESIGN** ; **tableau à gauche, réseau à droite** ; **l'essentiel visible, le reste sous « … »** ; clic sur une destination : **ouvre sa page et montre le bouton** | Matrice visible seulement dans ENGINEERING (vues NEURAL et TABLE) | Critères MX-* enregistrés ; code à venir |
| R-05 / NC-07 (2026-12-01, clôture de R2-H) | Critère précisé : pendant un export hors ligne, RENDER doit toujours apparaître ; une autorisation donnée avant l'export peut rester affichée à côté | NC-07 (« RENDER, jamais AUTHORIZED ») | Aucun changement de code |
| B-03 (2026-12-01, séance d'écoute) | Règles d'enveloppe définitives : NOTE, GATE, VOICE, LOOP, SYNC en noires | B-03 était provisoire | Aucun changement de code |
| Méthode (2026-12-01) | Chaque lot qui touche l'interface se clôt aussi par **un essai en main dans Reason** par le propriétaire | Les lots R2-C à R2-G se closaient sur captures et tests | Dès R2-I |

## 4. Orientation rejetée

| ID | Orientation | Motif |
|---|---|---|
| RJ-01 | Propositions de libellés Codex en français (`CONTROL-LABELS-PROPOSALS.csv`, 1 102 lignes) | Contraire à DA-A01. Les mesures, budgets, familles, priorités et constats Codex sont conservés comme données d'entrée ([R2-CONTROL-NAMING-SPEC.md](R2-CONTROL-NAMING-SPEC.md) §9). |

## 5. Décisions héritées, toujours en vigueur

| Décision | Référence |
|---|---|
| DSP FINAL LOCK révisé 0.4.1 | `../V1-DSP-FINAL-LOCK.md` §7 |
| Autorisation de rendu temporaire et ressynchronisation | `../V1-AUTONOMY-CONTRACT.md` §2 bis |
| Restriction d'ordre inter-domaines des transformations Z, **non validée** et à représenter fidèlement | `../V1-Z-TRANSFORMS-CONTRACT.md` §3 ter |
| Balance audio post-Amp, avant les chaînes (B-02) | tracker §7 |
| Backlog PB-01 / PB-02 (état au 2026-11-28 : PB-01 initial non reproduit ; PB-01e et PB-01f corrigés en B2-03.1 ; PB-02a et PB-02d défauts fonctionnels majeurs, corrections R2-C et R2-D avant la pré-BETA, §3 sexies) | tracker, Backlog pré-BETA |
| Note descriptive Codex 6,7/10 et contre-expertise 5,7/10 : constats, pas critères | `../ARCH-UI-04-DA/SCORECARD.md` |

**Modification du 2026-11-29 (R2-D, D-06) — DA-A09 et WS-S04.** Sur constat SD-COND (440 paramètres conditionnels masqués dans l'état initial, dont 415 dans PROCESS) et après recommandation demandée, le propriétaire décide de laisser masqués les paramètres des types non sélectionnés : ils sont atteints par le choix du type. La section « ALL PARAMETERS » de WS-S04 n'est pas réalisée. Détail : `D-SOUND-DESIGN/README.md`, D-06.

## DB2-12 : arbitrage de sortie (R2-E, E-11, 2026-11-30)

| Décision | Choix | Contenu |
|---|---|---|
| DB2-12 (sortie) | Garder le cadre plat | Après l'échec mesuré de la monture R1 à surface bornée (run 70 : GS-01 ENG-8 ×3,5 à ×4,6 reproductible ; GS-05 +7,9 MiB), le cadre plat de l'option B devient définitif sur les trois panneaux pleine page d'ENGINEERING. Case cochée par le propriétaire. |
| MM-2, attaque à 0 ms (2026-12-03, 22 h 00, cases cochées) | Élargir les cinq attaques existantes jusqu'à 0 ms (dérogation à la règle « plage d'un StableID figée » pour ces cinq-là) ; fondu anti-clic de moins d'1 ms ; réalisation demain, verrou maintenu ce soir | Règle 3 du cahier MM (plages figées) | `N-MISSION-MOTEUR/CAHIER-DES-CHARGES.md`, section MM-2 |
| « Passer tout au vert » (2026-12-03, 22 h 07 ; réponses cochées à 22 h 08) | Tableau de suivi des demandes de la semaine (artefact Sheets « SUBDESTRUCKT — demandes de la semaine ») ; **essais en main délégués à Claude** (« tu peux faire les tests toi même ») : une ligne passe au vert quand Claude l'a vérifiée dans Reason, avec la mention « vérifié par Claude sur délégation » ; **verrou de `source/` levé une fois pour MM-2 à MM-5** (chacun se clôt sur une écoute) ; ordre : ce qui débloque les essais d'abord ; travail de nuit (code et tests automatiques, rien de publié) | Clôture des lots d'interface par l'essai en main du propriétaire (méthode du 2026-12-01) ; levée du verrou sous-lot par sous-lot (cahier MM §2) ; MM-2 « demain » (22 h 00) | Ce registre ; `N-MISSION-MOTEUR/CAHIER-DES-CHARGES.md` |
| Résumé de la nuit du 3 au 4 déc. (questions de 01 h 04, réponses lues le 2026-12-04 à 06 h 59) | MM-3 : courbures réglées **dans l'éditeur d'enveloppe, comme Serum** (poignée au milieu de chaque segment, double-clic = droit) ; **modulation des réglages d'enveloppe corrigée** (elle était sans effet ; les projets qui en contiennent sonneront autrement) ; **textes de la page MATRIX validés** (17, O-NOUVEAUX-TEXTES.csv ; « already linked » reste proposé) ; MM-4 **sans mode unipolaire au LFO** (celui des liaisons suffit : 16 paramètres) | Cases cochées par le propriétaire |
| MM-4 et essais (questions de 07 h 45, réponses lues le 2026-12-04 à 07 h 47) | Options des LFO derrière un **bouton OPTIONS par LFO** (un clic remplace les 6 réglages par DELAY, RISE, SMOOTH, ONE SHOT) ; version **dfd1008 compilée et installée par le propriétaire** pour les essais délégués dans Reason | Cases cochées par le propriétaire |
| Journée du 4 déc. (cases cochées de 11 h 18 à 14 h 13) | 2e courbe d'enveloppe hors cadre : **laisser tel quel** (11 h 18) ; options des LFO : noms **DELAY, RISE, SMOOTH, ONE SHOT**, bouton **OPTIONS**, aperçu 28 px moins haut accepté (11 h 27) ; délai et montée des LFO **selon RETRIG** (NOTE : chaque note relance ; FREE : depuis Play) (13 h 35) ; **tête de lecture des enveloppes** : point sur la courbe réglée, 5 enveloppes (13 h 45) ; **verrou de `source/` levé pour la seule publication de l'étape et du temps des enveloppes** (T-08 en classe A), son inchangé (14 h 13) | Écart à « rien d'autre ne bouge » (aperçu des LFO) ; T-08 classe C | `N-MISSION-MOTEUR/mm4/README.md` ; `Q-DEFAUTS-4-DEC/README.md` (Q-9) ; `R2-TELEMETRY-FEASIBILITY.md` (T-08) |
| Écoutes et avis du 4 déc. (13 h 10 à 15 h 17, cases cochées) | Gel S2 aux 4 fréquences : pareil (MM1-05) ; attaque à 0 ms : nette, sans clic (MM2-05) ; courbure : OK (MM3-05) ; LFO selon RETRIG : FREE et NOTE OK ; FREEZE du F4 : différence nette (MM5-01) ; tête de lecture : OK ; contour sombre du nom : OK ; maintien de crête 1 s : OK ; cadre BALANCE à un bouton : tel quel | — | `N-MISSION-MOTEUR/mm1` à `mm5` ; `Q-DEFAUTS-4-DEC/README.md` ; tableau de suivi, révision 37 |
| Page MATRIX, coût du réseau (question de 17 h 21, réponse lue le 2026-12-04 à 17 h 22) | **Accepter tel quel** : coût mesuré dans Reason sur l'écran du propriétaire (21 liaisons, échelle x1) moyenne 1,24 ms, maximum 2,06 ms au premier affichage, aucun redessin au repos ; pire cas du banc 3,52 ms (64 liaisons, Retina) ; pas d'optimisation du dessin | Phrase du 2026-12-04 à 00 h 37 (« s'il dépasse 2 ms, une optimisation sera nécessaire ») ; MX-COST-01 (c) ouvert | `O-MODULATION/README.md` (essai et mesure dans Reason) ; tableau de suivi, révision 41 |
| O-3, réseaux modifiables sur place (questions de 17 h 56, réponses lues le 2026-12-04 à 17 h 58) | Fonctionnement **validé** : relier en tirant (même opérateur = rétroaction, aucun doublon), profondeur sur la flèche, clic droit pour retirer, moins de jargon dans les trois réseaux ; profondeur à la création : **valeur du bouton, ou 25 % si zéro** ; PERFORMANCE : **valeur au survol** ; mots : **partir des mots proposés**, textes exacts soumis ensuite | — | `O-MODULATION/CAHIER-DES-CHARGES.md` §9 ; maquettes `o3/` |
| O-3, textes et mise en service (questions de 18 h 37, réponses lues le 2026-12-04 à 18 h 38) | **Textes validés** (« Oui, tout valider (Recommandé) », 33 lignes de `o3/O3-NOUVEAUX-TEXTES.csv`) ; **mise en service** des réseaux modifiables (« Oui, mettre en service (Recommandé) ») : `ctx_.netEdit = true` dans l'éditeur | Lot éteint dans le plugin jusqu'à cette décision | `O-MODULATION/README.md` (O-3) |
| O-3, message « State loaded » après une modification (question vers 22 h 36, réponse lue le 2026-12-04 à 22 h 43) | **Corriger, même version** (« Corriger, même version (Recommandé) ») : **verrou `plugin/` levé pour cette seule correction** ; après une modification (transaction, Annuler, Rétablir), la barre d'état n'annonce plus « State loaded », réservé au chargement d'un preset ou d'un projet ; la barre reste vide (un avertissement de l'état, banque absente, est gardé) ; critère MO3-MSG-01 | Après chaque transaction, Annuler et Rétablir : « State loaded » (`transact` et l'historique appliquent l'état complet) | `O-MODULATION/README.md` (O-3) |
| O-3, étiquette survolée du réseau de PERFORMANCE (question vers 23 h 27, réponse lue le 2026-12-04 à 23 h 28) | **Laisser tel quel** (« Laisser tel quel (Recommandé) ») : au survol, l'étiquette « nom · valeur ↕ » s'élargit et couvre le rond voisin le temps du survol, comme une bulle d'aide ; pas de « valeur seule au survol » | Texte validé « nom · valeur ↕ » inchangé | `O-MODULATION/README.md` (O-3) |
| Suite du plan d'action après O-3 (question vers 23 h 29, réponse lue le 2026-12-04 vers 23 h 30) | **Bulles d'aide (Recommandé)** : étape 5 (R2-P) lancée, première page PERFORMANCE | Ordre du plan : 5, 6, 7 | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §7 |
| R2-P, page PERFORMANCE (questions vers 23 h 41, réponses lues le 2026-12-04 à 23 h 42) | Textes **validés** (« Oui, tout valider (Recommandé) », 90 références de `R2P-TEXTES.csv`) ; gestes **ajoutés** (« Oui, les ajouter (Recommandé) ») : bouton modulé (Alt+glisser, Maj+Alt+clic), pavé XY, nom et poignée de macro | Seules les deux lignes de gestes de l'échantillon du 3 déc. | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §7 |
| R2-P, page SOUND DESIGN › ENGINES (questions vers 0 h 03, réponses lues le 2026-12-05 à 0 h 04) | Textes **validés** (« Oui, tout valider (Recommandé) », 84 nouvelles références de `R2P-TEXTES.csv`) ; les 16 profondeurs FM **complétées** (« Oui, compléter (Recommandé) ») par « ; sans effet tant que la liaison n'existe pas dans le réseau » ; gestes des listes **ajoutés** (« Oui, les ajouter (Recommandé) ») : banques « Clic : liste · Flèches : banque précédente / suivante », topologies « Clic : liste » ; flèches de TOPOLOGY… **à corriger** (« Corriger avec les bulles (Recommandé) ») : elles n'appliqueront plus aucune topologie, correction faite et essayée avec le code des bulles | Les 37 autres commandes de la page gardent leur texte de PERFORMANCE ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §8 |
| R2-P, onglet SOUND DESIGN › CROSS (questions vers 0 h 09, réponses lues le 2026-12-05 à 0 h 10) | Textes **validés** (« Oui, tout valider (Recommandé) », 50 nouvelles références de `R2P-TEXTES.csv`) ; geste des boutons d'action **ajouté** (« Oui, l'ajouter (Recommandé) ») : « Clic (gauche ou droit) : lancer · Entrée ou Espace : lancer » | CROSS LVL, WT→FM et FM→WT gardent leur texte de PERFORMANCE ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §9 |
| R2-P, onglet SOUND DESIGN › PROCESS (questions vers 0 h 20, réponses lues le 2026-12-05 à 0 h 50) | Textes **validés** (« Oui, tout valider (Recommandé) », 411 nouvelles références de `R2P-TEXTES.csv`, 82 textes) ; gestes **ajoutés** (« Oui, les ajouter (Recommandé) ») : interrupteur ARM « Clic (gauche ou droit) : activer / désactiver · Entrée ou Espace : activer / désactiver », schéma SIGNAL FLOW « Clic sur FLT, DST1 ou DST2 : liste du module » | CUTOFF, RES et TYPE des filtres, TYPE, MIX et OUT de DESTRUCT 1 gardent leur texte de PERFORMANCE ; SIGNAL FLOW recevra sa bulle avec le code ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §10 |
| R2-P, onglet SOUND DESIGN › MODULATION (questions vers 0 h 55, réponses lues le 2026-12-05 à 0 h 56) | Textes **validés** (« Oui, tout valider (Recommandé) », 120 nouvelles références de `R2P-TEXTES.csv`) ; gestes **ajoutés** (« Oui, les ajouter (Recommandé) ») : écran d'enveloppe, poignée de courbure, écran de LFO | Les textes de PERFORMANCE de l'enveloppe de volume, des LFO, des aléatoires et du chaos sont gardés ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §11 |
| R2-P, onglet SOUND DESIGN › MATRIX (questions vers 0 h 58, réponses lues le 2026-12-05 à 0 h 59) | Textes **validés** (« Oui, tout valider (Recommandé) », 10 références de `R2P-TEXTES.csv`) ; gestes du tableau **ajoutés** (« Oui, les ajouter (Recommandé) »), une ligne par colonne | Le tableau n'a pas de bulle aujourd'hui : le code des bulles en donnera une par cellule ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §12 |
| R2-P, ENGINEERING › VOICE / TUNING et barre du haut (réponses lues le 2026-12-05 à 1 h 08) | Textes **validés** (« Oui, tout valider (Recommandé) », 42 nouvelles références de `R2P-TEXTES.csv` : 18 réglages de VOICE / TUNING, 24 textes de la barre du haut et des onglets) ; gestes **ajoutés** (« Oui, les ajouter (Recommandé) ») : PEAK HOLD « Clic : remettre à zéro », onglets « Clic : ouvrir · Flèches gauche / droite : onglet voisin » ; reste d'ENGINEERING et panneau INSPECTOR rédigés **avec les étapes 6 et 7** (« Avec les étapes 6 et 7 (Recommandé) ») ; phase de code **lancée** (« Oui, lancer le code (Recommandé) ») | Les 703 réglages du registre ont tous un texte validé ; UNDO, REDO, le message, PEAK HOLD et AUTONOMY gardent leur donnée du moment sur la ligne d'état ; rien n'est codé à ce stade | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §13 |
| R2-P, phase de code : écrans de PERFORMANCE et lignes nouvelles (réponses lues le 2026-12-05 à 1 h 40) | Textes des 5 écrans **validés** (« Oui, tout valider (Recommandé) » : PRISM, FM WAVE, figure WT × FM, MONITOR, sélecteur SCOPE / SPECTRUM) ; lignes de gestes nouvelles, lignes d'état et règle du nom sans répétition **validées** (« Oui, tout valider (Recommandé) ») | Code fait derrière l'interrupteur `UiContext::helpBubbles`, éteint dans le plugin jusqu'à la mise en service ; langue : HELP LANGUAGE dans DIAGNOSTICS et case de l'installateur ; TOPOLOGY… sans flèches ; critères RP-TXT-01, RP-FIT-01, RP-LANG-01, RP-GEST-01, RP-TOPO-01, RP-OFF-01 | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §14 |
| R2-P, mise en service des bulles pour l'essai dans Reason (réponse lue le 2026-12-05 à 7 h 19) | **« Pas encore »** | Interrupteur `UiContext::helpBubbles` éteint dans le plugin : infobulles actuelles ; CI du commit a6a5f897 : barrière PASS, RP-* PASS, SBX-14, SBX-15, PKG-07 PASS ; mise en service et essai dans Reason à décider | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §14 |
| R2-R (étape 6, BANK LAB), cahier des charges et maquettes n° 1 et n° 2 (questions vers 7 h 52, réponses lues le 2026-12-05 à 7 h 55) | Maquettes : **« Oui, on code ça (Recommandé) »** ; écoute : **« Après APPLY (Recommandé) »** ; INSERT : **« Une copie (Recommandé) »** ; défaut D-2 (mémoire des banques jamais rendue) : **« Corriger dans l'étape 6 (Recommandé) »** | Critères BL-* enregistrés à cette date, avant toute mesure ; verrou de `source/` levé pour la seule fonction de libération des banques (`source/core/WtAssets`), `plugin/` reste verrouillé ; [cahier des charges](R-BANK-LAB/CAHIER-DES-CHARGES.md) |
| R2-R, textes et mise en service de la nouvelle page BANK LAB (questions vers 8 h 50, réponses lues le 2026-12-05 à 8 h 54) | 33 bulles de BANK LAB : **« Oui, tout valider (Recommandé) »** ; 5 lignes de gestes : **« Oui, les ajouter (Recommandé) »** ; 22 textes de la page hors maquettes : **« Oui, tout valider (Recommandé) »** ; mise en service : **« Oui, pour l'essai (Recommandé) »** (dès que la CI macOS est verte) | Textes compilés (HelpTexts.inc : 845 références ; HelpLines.inc : 47 lignes) ; la phrase anglaise de chaque bulle sert d'infobulle tant que les bulles sont éteintes ; interrupteur `UiContext::bankLab` allumé dans le plugin (ancienne page gardée derrière l'interrupteur jusqu'à la fin de l'essai) ; dénominateurs de couverture republiés ; essai dans Reason à faire |
| R2-R, conflit avec ENG-VS avant la mise en service de BANK LAB (question vers 9 h 08, réponse lue le 2026-12-05 à 9 h 10) | **« BANK LAB défile en petite fenêtre (Recommandé) »** | ENG-VS amendé pour le seul outil BANK LAB : défilement relevé sous 1440 × 900, jamais à 1440 × 900 aux zooms 75 et 100 % ; les 9 autres outils gardent le critère (`R-BANK-LAB/R-CRITERIA-AMENDMENTS.csv`) |
| R2-R, construction locale pour l'essai dans Reason (questions de 9 h 20 à 10 h 04 environ, réponses lues le 2026-12-05 de 9 h 27 à 10 h 11 environ) | Construction : **« Double-clic sur un fichier (Recommandé) »**, puis **« je prefere quand tu me donne la commande terminal pour lancé l'install »** (commande collée par le propriétaire dans le Terminal) ; licence JUCE déclarée pour cette construction : **« Starter, comme avant »** ; installation : **« C'est installé »** | Build locale 0.5.0-b263391004 (commit 78729a3) construite sur le Mac du propriétaire avec `--juce-licence=starter`, barrière PASS, installée par lui ; essai délégué fait de 10 h 11 à 10 h 15 | `R-BANK-LAB/essai-reason/RAPPORT.md` |
| R2-R, essai en main de BANK LAB et niveau des formes après APPLY (questions vers 10 h 36, réponses lues le 2026-12-05 à 11 h 56) | Essai : **« Validé »** ; niveau : **« On garde (Recommandé) »** (une forme dessinée est remise à pleine échelle par APPLY, comme les banques d'usine) | Ligne 31 du tableau « Fait – validé » ; les corrections D-BL-1 à D-BL-3 de l'essai délégué arrivent à la prochaine construction ; normalisation par forme inchangée | `R-BANK-LAB/essai-reason/RAPPORT.md` |
| R2-S (étape 7, ENGINEERING), disposition, textes et Inspector (questions vers 12 h 12, réponses lues le 2026-12-05 à 12 h 15) | Disposition (une rangée de 6 onglets, SETUP et TOOLS en sections, maquettes n° 1 et n° 2) : **« Oui, on code ça (Recommandé) »** ; 37 textes d'ENGINEERING de la planche n° 3 : **« Oui, tout valider (Recommandé) »** ; quatre lignes techniques de l'Inspector : **« Oui (Recommandé) »** | Critères S-* enregistrés à cette date, avant toute mesure ; code derrière un interrupteur éteint dans le plugin jusqu'à la mise en service ; les 40 lignes de `S-NOUVEAUX-TEXTES.csv` passent à « validé » | `S-ENGINEERING/CAHIER-DES-CHARGES.md` |
| R2-S (étape 7, ENGINEERING), mise en service (question vers 14 h 35, réponse lue le 2026-12-05 à 15 h 53) | Mise en service de la nouvelle ENGINEERING pour l'essai dans Reason : **« Oui, mettre en service (Recommandé) »** ; licence JUCE déclarée pour la construction sur le Mac : **« Starter, comme avant »** | Interrupteur de service allumé (`kEng7InService`) ; « A4 REFERENCE » et « BEND DOWN » appliqués à la table (`S-AMENDMENTS.csv`) ; suite complète passée avant la question, interrupteur allumé (hors AUT-02, échec connu) ; CI macOS verte au commit 41fcb645 | `S-ENGINEERING/README.md` |
| R2-S (étape 7, ENGINEERING), essai en main (question vers 17 h 46, réponse lue le 2026-12-05 à 17 h 57) | Version b218e42 (corrections D-S-1 et D-S-2), construite sur le Mac par le propriétaire (licence Starter) et installée par lui : **« Validé »** | Étape 7 close ; lignes 26 (INC-14) et 32 (A-10) du suivi : « Fait – validé » | `S-ENGINEERING/essai-reason/RAPPORT.md` |
| Après l'étape 7 : suite du travail (question posée après la clôture, réponse lue le 2026-12-05 vers 18 h 00) | **« Ménage du code »** (« Retirer l'ancienne ENGINEERING et l'ancien BANK LAB du code ; rien ne change à l'écran. ») | Ancien code et interrupteurs `UiContext::eng7` / `UiContext::bankLab` retirés ; preuve : 114 vues photographiées avant et après, 0 image différente ; adaptations déclarées des bancs (S-SAME-01, UI04-OPS, P1-APPLY, B204-APPLY, M1-APPLY), aucun critère abaissé | `S-ENGINEERING/MENAGE-DU-CODE.md` |
| Après le ménage du code : installation et suite (questions vers 18 h 54, réponses lues le 2026-12-05 à 18 h 55) | Installation de la version du ménage : **« Avec la prochaine version (Recommandé) »** ; suite : **« Bulles d'ENGINEERING (Recommandé) »** | Ligne 63 du suivi : « Fait – à essayer » jusqu'à la prochaine construction ; phase S-4 ouverte : bulles d'aide d'ENGINEERING et de l'Inspector, textes français et anglais à faire valider par le propriétaire (ligne 30 du suivi, R2-P) | `S-ENGINEERING/README.md` |
| R2-S phase S-4 et R2-P, bulles d'ENGINEERING et de l'INSPECTOR, mise en service des bulles (questions vers 19 h 27, réponses lues le 2026-12-05 à 19 h 50) | 71 textes : **« Oui, tout valider (Recommandé) »** ; mise en service des bulles : **« Oui, en service (Recommandé) »** | Statut « validé » dans `R2P-TEXTES.csv` (916 textes compilés) ; `UiContext::helpBubbles` allumé dans le plugin ; RP-TXT-01 étendu à ENGINEERING et à l'INSPECTOR ; essai dans Reason (Claude, puis le propriétaire) à la prochaine version | `P-BULLES-AIDE/CAHIER-DES-CHARGES.md` §15 |
| R2-P et R2-S S-4, essai en main des bulles en service (question vers 20 h 42, réponse lue le 2026-12-05 à 20 h 44) | Version 54b4ffc (bulles en service, ménage du code), construite et installée par le propriétaire : **« Validé »** | Étape 5 (bulles d'aide) et phase S-4 closes ; lignes 30 (INC-11 b) et 63 (ménage) du suivi : « Fait – validé » | `P-BULLES-AIDE/essai-reason/RAPPORT.md` |
| R2-T (remontées PERFORMANCE du 2026-12-05), proposition (maquettes envoyées vers 21 h 25, réponse lue le 2026-12-05 vers 21 h 35) | Maquette n° 2 (WAVE › HARMONICS en 3D) : **« ok pour la maquette 2 »** ; maquette n° 1 : **« il y a beaucoup trop d'espace libre. Propose-moi d'ajouter des potards pertinents pour cette vue. »** ; sans réponse : accord pour FM VOLUME, taille et geste du MONITOR ; non cochés : correctif de CARRIER, menu sans identifiant | Maquette n° 2 retenue ; maquette n° 1 refaite (version 2 : sept commandes ajoutées, toutes des réglages existants du moteur) ; rien n'est ajouté au moteur sans un oui écrit ; MONITOR : choix recommandés pris en attendant ; les points sans réponse sont redemandés avec la version 2 | `T-PERFORMANCE-3/README.md` |
| R2-T, version 2 de la maquette n° 1 (questions vers 21 h 52, réponses lues le 2026-12-05 vers 21 h 53) | Boutons de la version 2 (DRIVE, SYNC, MODE et AMOUNT, LIMITER) : **« ok pour toutes tes propositions, mais ce n'est pas suffisant, il reste beaucoup de place ; je veux encore des nouveaux contrôles qui ont un impact direct sur le son »** ; disposition : « voir ma réponse précédente » ; FM VOLUME : **« Oui, j'autorise (Recommandé) »** ; cochés : MONITOR à la place de SYMBIOTIC CORE, MONITOR refermé par double-clic, correctif de CARRIER, menu sans identifiant | Accord écrit pour ajouter FM VOLUME au moteur (`source/`, `plugin/`), 0 dB par défaut ; MONITOR, correctif de CARRIER et menu retenus ; correction de Claude : le DRIVE d'un filtre n'agit que sur le type F3 NONLINEAR ; version 3 proposée (réglages du type choisi après chaque menu TYPE, CAR WAVE) | `T-PERFORMANCE-3/README.md` |
| R2-T, version 3 de la maquette n° 1 (questions vers 22 h 05, réponses lues le 2026-12-05 vers 22 h 07) | Réglages du type choisi : **« oui, mais agrandis le cadre XY dans WAVETABLE, je veux que ce soit un carré ; le fait d'agrandir ce cadre permettra de réorganiser les potards de ce cadre pour qu'il n'y ait plus d'espace libre »** ; CAR WAVE : **« Oui (Recommandé) »** ; disposition : **« Oui, on construit (Recommandé) »** | Réglages du type choisi retenus ; version 4 : cadre XY carré de 238 px, WAVETABLE sur cinq rangées sans case vide ; à 1440 x 900, PRISM et CARRIER à +20 % au lieu d'un tiers (question posée) ; OP1 à OP4 WAVE et MOD TYPE à la place de CAR WAVE (question posée) | `T-PERFORMANCE-3/README.md` |
| R2-T, version 4 de la maquette n° 1 (questions vers 22 h 12, réponses lues le 2026-12-05 à 22 h 13) | PRISM et CARRIER : **« Oui, 20 % (Recommandé) »** ; OP1 à OP4 WAVE et MOD TYPE à la place de CAR WAVE : **« Oui (Recommandé) »** ; CHAR MODE : **« Oui (Recommandé) »** | Version 4 retenue comme maquette de référence ; construction du lot R2-T (cahier des charges, moteur pour FM VOLUME, page PERFORMANCE, essais) | `T-PERFORMANCE-3/README.md` |

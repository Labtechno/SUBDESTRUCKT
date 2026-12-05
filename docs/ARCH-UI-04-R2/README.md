# SUBDESTRUCKT · ARCH-UI-04-R2 — référentiel Design & Ergonomics

Point d'entrée du référentiel produit par **ARCH-UI-04-R2-A** (mission exclusivement documentaire, 2026-11-28). Ce
dossier transforme les **15 arbitrages DA-A01 à DA-A15** validés par le propriétaire en spécifications mesurables pour
les lots de développement R2-B à R2-H, puis ARCH-UI-05 (Core 3D) et ARCH-UI-06 (intégration finale).

> **Statut.** Référentiel proposé, en attente de la contre-expertise de l'architecte (ChatGPT) et de la validation
> explicite du propriétaire. **Aucun lot de développement n'est autorisé par ce dossier**, en particulier ni R2-B ni
> ARCH-UI-05. Les éléments marqués « proposition », « seuil candidat » ou « arbitrage résiduel » ne sont pas normatifs.

## Références

| Élément | Valeur |
|---|---|
| Branche | `feature/arch-g4-full-development` |
| Version fonctionnelle de référence | 0.4.1 (DSP verrouillé) ; version du produit 0.5.0 depuis la clôture de R2-B2 (`f4bd475`) |
| Révision DSP verrouillée | `d2d08ac1bb6ed09ee3ea1b5e5d5d409c41b586af` (invariant : `git diff d2d08ac -- source/` vide) |
| Build macOS audité physiquement | 0.4.1-b263320802 (Reason 14.1d100, Mac Studio M4 Max) |
| Revue indépendante Codex | `dbc21c8cb29c28a7d8ab7aea049d72e0ccec28fe`, dossier [`../ARCH-UI-04-DA/`](../ARCH-UI-04-DA/README.md) |
| Notes de référence | Codex 6,7/10 (descriptive, 101/150) ; contre-expertise ChatGPT 5,7/10 (descriptive) |

## Documents (ordre de lecture conseillé)

| # | Document | Périmètre (sans recouvrement) |
|---|---|---|
| 1 | [R2-A-MASTER-SPEC.md](R2-A-MASTER-SPEC.md) | Cadre : objectifs, invariants, identité SYMBIOTIC INDUSTRIAL, conventions normatives, divergences avec les contrats historiques |
| 2 | [R2-DECISION-REGISTER.md](R2-DECISION-REGISTER.md) | Registre des 15 arbitrages (texte normatif), éléments dérivés, propositions non validées, orientation rejetée |
| 3 | [R2-DESIGN-SYSTEM-SPEC.md](R2-DESIGN-SYSTEM-SPEC.md) | Tokens, matériaux, typographie ; NEXUS Hybrid, NEURAL CELL Hybrid, Cybernetic Display, Plasma Hybrid ; états ; gestes |
| 4 | [R2-CONTROL-NAMING-SPEC.md](R2-CONTROL-NAMING-SPEC.md) | Nomenclature anglaise compacte : règles, lexique, distinctions critiques, budgets, méthode du CSV |
| 5 | [R2-CONTROL-LABELS-PROPOSALS.csv](R2-CONTROL-LABELS-PROPOSALS.csv) | 2 213 occurrences : 703 StableID canoniques, 851 variantes d'emplacement, 537 options, 122 hors registre / titres / états / champs / unités (UTF-8 avec BOM) |
| 6 | [R2-WORKSPACE-SPEC.md](R2-WORKSPACE-SPEC.md) | Adaptive Instrument (Performance), Adaptive Engine Workspace (Sound Design), Engineering Workbench, Adaptive Inspector ; étude géométrique |
| 7 | [R2-NEURAL-NETWORK-SPEC.md](R2-NEURAL-NETWORK-SPEC.md) | Adaptive Neural Network et Dual View pour FM Network, CROSS Network, Global Modulation Matrix ; faisabilité |
| 8 | [R2-CORE-INTEGRATION-CONTRACT.md](R2-CORE-INTEGRATION-CONTRACT.md) | Enveloppe graphique et interactive du SYMBIOTIC CORE avant ARCH-UI-05 |
| 9 | [R2-TELEMETRY-FEASIBILITY.md](R2-TELEMETRY-FEASIBILITY.md) | Inventaire de la télémétrie réelle et classement pour Reactive Signal Flow |
| 10 | [R2-ACCEPTANCE-MATRIX.md](R2-ACCEPTANCE-MATRIX.md) | Critères d'acceptation traçables (obligatoires, objectifs, seuils candidats, faisabilité) |
| 11 | [R2-EXECUTION-PLAN.md](R2-EXECUTION-PLAN.md) | Lots R2-B à R2-H, ARCH-UI-05/06, dépendances, prototypes, ordonnancement recommandé |
| 12 | [R2-RISKS-AND-OPEN-DECISIONS.md](R2-RISKS-AND-OPEN-DECISIONS.md) | Risques techniques, ergonomiques et de gouvernance ; décisions restant à arbitrer |
| 13 | [R2-A-REPORT.md](R2-A-REPORT.md) | Rapport de clôture de R2-A |
| 14 | [B1-COMPONENT-LAB/](B1-COMPONENT-LAB/README.md) | R2-B1 : Component Lab (preuves historiques) |
| 15 | [B1-R1-FINAL-ARTISTIC-REFINEMENT/](B1-R1-FINAL-ARTISTIC-REFINEMENT/README.md) | R2-B1-R1 : Design System R1 final (AR-15 PASS, gelé) |
| 16 | [B2-PRODUCTION-INTEGRATION/](B2-PRODUCTION-INTEGRATION/README.md) | R2-B2 : intégration en production (R2-B2-00 : audit et contractualisation) |
| 17 | [ART-DIRECTION/](ART-DIRECTION/README.md) | Références artistiques complémentaires, **non normatives** (concept 01 : ambition visuelle de PERFORMANCE ; [ADDITIONAL-MOCKUPS/](ART-DIRECTION/ADDITIONAL-MOCKUPS/README.md), 2026-12-01 : CONCEPT-02-GLOBAL, référence prioritaire du propriétaire pour ARCH-UI-05 et ARCH-UI-06, concepts 03 à 06 pour la richesse des autres vues) |
| 18 | [C-PERFORMANCE/](C-PERFORMANCE/README.md) | R2-C : PERFORMANCE Adaptive Instrument (plan, critères, étapes) |
| 19 | [D-SOUND-DESIGN/](D-SOUND-DESIGN/README.md) | R2-D : SOUND DESIGN Adaptive Engine Workspace |
| 20 | [E-ENGINEERING/](E-ENGINEERING/README.md) | R2-E : ENGINEERING Workbench |
| 21 | [F-NEURAL-NETWORK/](F-NEURAL-NETWORK/README.md) | R2-F : Adaptive Neural Network (FM, CROSS, matrice de modulation) |
| 22 | [G-REACTIVE-FLOW/](G-REACTIVE-FLOW/README.md) | R2-G : Reactive Signal Flow |
| 23 | [H-VALIDATION/](H-VALIDATION/README.md) | R2-H : validation ; recette physique du 2026-12-01 ([bilan](H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md), [clôture](H-VALIDATION/R2-H-CLOSURE-REPORT.md)) |
| 24 | [I-CORRECTIONS/](I-CORRECTIONS/README.md) | R2-I : corrections immédiates de l'interface issues de la recette (étape 1 du plan d'action) |
| 25 | [J-PERFORMANCE/](J-PERFORMANCE/README.md) | R2-J : nouvelle PERFORMANCE (étape 2 du plan d'action) ; [compte rendu](J-PERFORMANCE/R2-J-REPORT.md) |
| 26 | [K-PERFORMANCE-2/](K-PERFORMANCE-2/README.md) | R2-K : PERFORMANCE, deuxième passe (Core réduit, boutons Micro, réglages ajoutés, prisme, écran X-Y, écran FM) ; maquettes de disposition ; nouvelle PERFORMANCE en service depuis K-7 (2026-12-02), recette macOS et essai en main à faire |
| 27 | [L-INC22-SAUVEGARDE/](L-INC22-SAUVEGARDE/README.md) | INC-22 : le plugin signale à l'hôte chaque changement d'état de l'utilisateur (Reason propose d'enregistrer) ; correction dans `plugin/` sur décision du propriétaire, essai L-06 dans Reason à faire |
| 28 | [M-SOUND-DESIGN/](M-SOUND-DESIGN/README.md) | R2-M : nouveau SOUND DESIGN (étape 3 du plan d'action) ; maquettes n° 1 validées le 2026-12-02 ; étapes M-1 à M-5 faites le 2026-12-03 ; **mis en service le 2026-12-03** sur décision du propriétaire (critères généraux de R2-D et R2-I remesurés, 14 critères de l'ancienne disposition retirés, libellés validés) ; phase des LFO publiée par le moteur (M-7 : RM-LFO-01 PASS, son inchangé bit à bit) ; essai en main dans Reason à faire |
| 29 | [N-MISSION-MOTEUR/](N-MISSION-MOTEUR/CAHIER-DES-CHARGES.md) | Mission moteur : cahier des charges validé ; MM-1 (R-30, hauteur du gel S2) faite ; MM-2 à MM-5 à venir, chacune sur levée du verrou de `source/` |
| 30 | [O-MODULATION/](O-MODULATION/README.md) | R2-O : modulation à la Serum (étape 4 du plan d'action : INC-18, INC-20, INC-19, INC-05) ; cahier des charges et choix d'O-1 validés le 2026-12-03 ; O-1 fait (anneaux, tirer un anneau, poignées et dépôt, clic droit, compteur et limite) : MO-RING-01, MO-RING-02, MO-DND-01, MO-MENU-01, MO-LIM-01 PASS sous Linux, MO-COST-01 (a, b) PASS ; textes validés et **mis en service le 2026-12-03** (profondeur en direct : verrou de `plugin/` levé pour ce seul geste) ; essai en main dans Reason à faire |
| 31 | [P-BULLES-AIDE/](P-BULLES-AIDE/CAHIER-DES-CHARGES.md) | R2-P : bulles d'aide (étape 5, INC-11 b) ; forme validée le 2026-12-03 (anglais par défaut) ; textes validés jusqu'au 2026-12-05 (1 h 40) ; phase de code faite derrière l'interrupteur, éteint dans le plugin (« Pas encore », 2026-12-05, 7 h 19) ; textes du reste d'ENGINEERING et de l'INSPECTOR avec les étapes 6 et 7 ; reste d'ENGINEERING et INSPECTOR validés et bulles en service le 2026-12-05 (réponses lues à 19 h 50), essai de Claude dans Reason (11 contrôles réussis) puis essai en main du propriétaire **validé** (réponse lue à 20 h 44) ; version 54b4ffc |
| 32 | [R-BANK-LAB/](R-BANK-LAB/README.md) | R2-R : BANK LAB (étape 6, INC-21) : vignettes de toutes les formes avec opérations, outils de dessin sur grille ; cahier des charges et maquettes n° 1 et n° 2 validés le 2026-12-05 (7 h 55) ; code fait, textes validés et mise en service décidée à 8 h 54 ; en service dans le plugin après la CI macOS verte de 3887c783 ; essai délégué dans Reason fait (78729a3, 3 défauts corrigés ensuite) ; validé par le propriétaire le 2026-12-05 à 11 h 56 |
| 33 | [S-ENGINEERING/](S-ENGINEERING/README.md) | R2-S : ENGINEERING, moins d'onglets et moins de jargon (étape 7, A-10, INC-14) ; relevé, cahier des charges et maquettes n° 1 (SETUP) et n° 2 (TOOLS) validés par le propriétaire le 2026-12-05 à 12 h 15 (disposition, 37 textes, Inspector) ; en service depuis le 2026-12-05 (réponse lue à 15 h 53) ; essai de Claude dans Reason (2 défauts corrigés), essai en main du propriétaire **validé** (réponse lue à 17 h 57) ; version b218e42 ; ménage du code fait ensuite (ancienne ENGINEERING et ancien BANK LAB retirés, 0 image différente sur 114 : [MENAGE-DU-CODE.md](S-ENGINEERING/MENAGE-DU-CODE.md)) |

## Conventions

- **DOIT / NE DOIT PAS** : exigence normative issue d'un arbitrage validé ou d'un contrat en vigueur.
- **DEVRAIT** : objectif de conception, à démontrer.
- **Seuil candidat** : valeur proposée, à confirmer avant mesure (jamais abaissée après mesure).
- **Proposition / arbitrage résiduel** : non validé ; listé dans [R2-RISKS-AND-OPEN-DECISIONS.md](R2-RISKS-AND-OPEN-DECISIONS.md).
- Les mesures citées proviennent soit des tests archivés (UI04, TA-R), soit des relevés de Codex, soit d'un **calcul à
  partir du code 0.4.1** explicitement signalé. Aucune mesure nouvelle n'est inventée.

## Production du CSV

Le CSV est produit de manière déterministe à partir du registre compilé (`source/core/ParamTable.inc`), de la
cartographie UI04-COV (`../V1-ARCH-UI-04-STABLEID-MAP.md`), des mesures JUCE de Codex
(`../ARCH-UI-04-DA/CONTROL-LABELS-MEASUREMENTS.csv`, `CONTROL-LABELS-CHOICES.csv`) et de ses propositions. Les règles
(lexique, libellés contextuels, modèle de largeur, calcul des collisions) sont intégralement décrites dans
[R2-CONTROL-NAMING-SPEC.md](R2-CONTROL-NAMING-SPEC.md) §8 ; le script de génération n'est pas versionné (mission
documentaire) et peut être reconstitué à partir de ces règles.

## Historique préservé

Les rapports historiques (`../V1-ARCH-UI-04-REPORT.md`, `../V1-ARCH-UI-04-R1-REPORT.md`, `../V1-ARCH-UI-04-DESIGN-SYSTEM.md`,
`../ARCH-UI-04-DA/`) ne sont pas modifiés. Le tracker principal référence R2-A (`../V1-ARCH-G4-TRACKER.md` §3nonies).

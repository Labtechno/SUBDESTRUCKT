# SUBDESTRUCKT · ARCH-UI-04-R2-B2 — intégration des composants en production

Transfert du Design System R1 (gelé par la décision AR-15 PASS du 2026-11-28) du Component Lab vers le plugin de
production. C'est une mission d'intégration, de robustesse, de conformité et de non-régression. Ce n'est ni une mission
artistique ni une réorganisation spatiale.

**État : R2-B2 clos (GO technique avec réserves, 2026-11-29), version 0.5.0.** B2-03 : **GO technique avec réserves** (DB2-12 : A, puis B par la clause A-4) ;
B2-04 : **clos, GO technique avec réserves** (2026-11-29 ; [rapport de clôture](B2-04/B2-04-CLOSURE-REPORT.md),
[mesure CE-B2-09](B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md)). Arbitrages DB2-01 à DB2-16 et amendements CE-B2-01 à
CE-B2-12 validés (DB2-13 = A, DB2-14 = A ; addendum B2-04-APPLICATION §8). B2-05 (accessibilité, clavier, textes du
moteur) : **clos, GO technique avec réserves** ([rapport](B2-05/B2-05-REPORT.md)). B2-06 (télémétrie) : **clos, GO technique avec réserves** (DB2-15 = A ; [rapport](B2-06/B2-06-REPORT.md)). B2-07 (performances) : **clos avec réserves** (DB2-16 : pas de M3 accessible ; [rapport](B2-07/B2-07-REPORT.md)). B2-08 (validation finale) : **R2-B2 clos, GO technique avec réserves** (2026-11-29 ; [rapport de clôture](B2-08/B2-08-CLOSURE-REPORT.md)) ; version **0.5.0** (`f4bd475`). État détaillé et prochaine action :
[tracker §6](../../V1-ARCH-G4-TRACKER.md).

| Document | Contenu |
|---|---|
| [B2-00-ADDENDUM-B2-04-APPLICATION.md](B2-00-ADDENDUM-B2-04-APPLICATION.md) | **Addendum normatif le plus récent** : écrivain unique, DB2-12 = A (quatre clauses), verdict B2-03, validation groupée B2-04 et règles d'application |
| [B2-00-ADDENDUM-B2-04.md](B2-00-ADDENDUM-B2-04.md) | **Addendum normatif** : DB2-10 = A, DB2-11 = A, CE-B2-09 à 12, critères de clôture B2-03 (CL-01 à CL-09), cadre B2-04 |
| [B2-00-ADDENDUM-B2-03.md](B2-00-ADDENDUM-B2-03.md) | **Addendum normatif B2-03** : DB2-09 = B, CE-B2-06 à 08, contrat NEXUS / PLASMA définitif, critères EC-19 |
| [B2-00-ADDENDUM.md](B2-00-ADDENDUM.md) | **Addendum normatif** : GO, DB2-01 à DB2-07, CE-B2-01 à CE-B2-05, seuils GS définitifs, PL-06 amendé (prime sur le dossier) |
| [B2-00-DOSSIER.md](B2-00-DOSSIER.md) | Dossier d'exécution : état du dépôt, stratégie, dépendances, risques, PB-01 et PB-02, performances, fichiers, décisions, verdict |
| [B2-00-COMPONENT-MAP.md](B2-00-COMPONENT-MAP.md) | Cartographie de la production, du laboratoire et des données disponibles |
| [B2-CONFORMITY-MATRIX.md](B2-CONFORMITY-MATRIX.md) / [.csv](B2-CONFORMITY-MATRIX.csv) | Composant actuel → composant R1 → contrat → dépendances → risques → tests |
| [B2-ACCEPTANCE-CRITERIA.md](B2-ACCEPTANCE-CRITERIA.md) | Critères INT-01 à INT-21 (enregistrés avant mesure) |
| [B2-TEST-PLAN.md](B2-TEST-PLAN.md) | Plan de tests, reproductions PB-01 et PB-02, migrations OD-01 |
| [B2-GRAPHICS-PERFORMANCE-PROTOCOL.md](B2-GRAPHICS-PERFORMANCE-PROTOCOL.md) | Protocole GC-01 comparatif 0.4.1 / intégré |
| [B2-DEVIATIONS-REGISTER.md](B2-DEVIATIONS-REGISTER.md) | Registre des écarts (EC-01 à EC-26) |
| [B2-DECISIONS-PENDING.md](B2-DECISIONS-PENDING.md) | Décisions soumises au propriétaire (STOP ciblés) : DB2-08 à DB2-12 (validées) |
| [B2-02-REPORT.md](B2-02-REPORT.md) | **B2-02** : fondation (module partagé `ui/r2/`, identifiants, habillage R1), verdict GO technique avec réserves GC-01 |
| [B2-03-REPORT.md](B2-03-REPORT.md) | **B2-03** : intégration des familles (NEXUS, puis PLASMA, NEURAL CELL, SYNAPTIC, HUD, PANIC) |
| [B2-04/B2-04-PREPARATION.md](B2-04/B2-04-PREPARATION.md) | **B2-04** : préparation validée (familles P2/P3, microcopie, plan P1, pré-registre des blocages) |
| [B2-04/B2-04-P1-APPLICATION-REPORT.md](B2-04/B2-04-P1-APPLICATION-REPORT.md) | **B2-04 étape 1** : 317 occurrences P1 appliquées sur 324, 7 sans élément de production (EC-27), recouvrements P1 / M-1, précisions d'application |
| [B2-04/B2-04-P2P3-APPLICATION-REPORT.md](B2-04/B2-04-P2P3-APPLICATION-REPORT.md) | **B2-04 étape 2** : 1 872 occurrences P2/P3 appliquées, amendements, arrêt ciblé Z-NAMES (levé par DB2-13 = A), précisions d'application |
| [B2-04/B2-04-M1-APPLICATION-REPORT.md](B2-04/B2-04-M1-APPLICATION-REPORT.md) | **B2-04 étape 3** : microcopie M-1 (211 lignes), complément d'inventaire à confirmer (80), audit des littéraux et sa correction (§3.1), EC-29 |
| [B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md](B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md) | **Mesure CE-B2-09** (COV-R1) : couverture R1 avant / après B2-04 par famille, espace, zone, zoom et configuration ; dénominateurs ([B2-04-COVERAGE-DENOMINATORS.csv](B2-04/B2-04-COVERAGE-DENOMINATORS.csv)) ; registre définitif des blocages résiduels ; EC-21 à EC-25 |
| [B2-04/B2-04-CLOSURE-REPORT.md](B2-04/B2-04-CLOSURE-REPORT.md) | **Clôture de B2-04** : étapes, critères, couverture, blocages, quatre décisions attendues |
| [B2-05/B2-05-REPORT.md](B2-05/B2-05-REPORT.md) | **B2-05** : AX-01, AX-03, AX-MENU, NX-08, RS-01, ENG-TEXT (textes du moteur, [inventaire](B2-05/B2-05-ENGINE-TEXT.csv)), MICRO-COLON ; surfaces au pointeur seul (EC-31) |
| [B2-06/B2-06-REPORT.md](B2-06/B2-06-REPORT.md) | **B2-06** : TEL-INV ([inventaire](B2-06/B2-06-TELEMETRY-INVENTORY.csv)), TEL-AVAIL (NO DATA), TEL-SRC, TEL-STATES (TEL-05), TEL-PEAK (CD-05), TEL-CD ; EC-32 à EC-34 ; DB2-15 |
| [B2-07/B2-07-REPORT.md](B2-07/B2-07-REPORT.md) | **B2-07** : campagne finale VM (PERF-FINAL), kit M3 ([tools/m3](../../../tools/m3/README.md)), ROB-CONC, [recette physique](B2-07/B2-07-RECETTE-PHYSIQUE.md) ; DB2-16 |
| [B2-08/B2-08-CLOSURE-REPORT.md](B2-08/B2-08-CLOSURE-REPORT.md) | **B2-08** : critères INT-01 à INT-21, non-régression, périmètre ([fichiers modifiés](B2-08/B2-08-MODIFIED-FILES.csv)), captures finales, réserves consolidées, préparation de 0.5.0 |
| [EVIDENCE-INDEX.md](EVIDENCE-INDEX.md) | Index des campagnes de preuves (CE-B2-12) : workflow, run, SHA testé, plateforme, résultat |
| [PB/](PB/README.md) | **B2-01** : reproductions PB-01, PB-02, PB-N, PB-J (journaux Windows et macOS) |
| [GC01/](GC01/README.md) | **GC-01** : banc, référence figée `0517426`, mesures comparatives |
| [VIS/](VIS/README.md) | **Conformité visuelle** (CE-B2-03) : chaîne référence R1 → laboratoire → production |
| `CAPTURES/` | **Captures de production** (`MainEditor` réel, rendu hors écran), par plateforme et par jalon. Ce ne sont jamais des planches du laboratoire. Depuis le 13 décembre 2026, elles ne sont plus versées : elles restent 30 jours dans l'artefact du passage (voir [EVIDENCE-INDEX.md](EVIDENCE-INDEX.md), § 1). |

**Livrables à venir** (étapes 01 à 08, après GO) :

- `PB/` (reproductions) ;
- rapport de performances ;
- rapport d'accessibilité ;
- `CAPTURES/` de production (distinctes des planches du laboratoire) ;
- rapport de non-régression ;
- rapport de clôture R2-B2.

Références : référentiel [`../README.md`](../README.md) ; Design System R1
[`../B1-R1-FINAL-ARTISTIC-REFINEMENT/COMPONENT-DESIGN-FINAL.md`](../B1-R1-FINAL-ARTISTIC-REFINEMENT/COMPONENT-DESIGN-FINAL.md) ;
décision [`../B1-R1-FINAL-ARTISTIC-REFINEMENT/OWNER-DECISION-AR15.md`](../B1-R1-FINAL-ARTISTIC-REFINEMENT/OWNER-DECISION-AR15.md).

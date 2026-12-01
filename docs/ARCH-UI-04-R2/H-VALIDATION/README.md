# ARCH-UI-04-R2-H — Validation (recette de l'ensemble intégré)

Lot ouvert le 2026-12-01, après la clôture de R2-G (`../G-REACTIVE-FLOW/R2-G-CLOSURE-REPORT.md`). Objet (plan
d'exécution, `../R2-EXECUTION-PLAN.md`) : recette automatique, physique, ergonomique et artistique de l'ensemble
intégré ; zooms, accessibilité, coût graphique mesuré, Reason 14. Critères : PHYS et SUBJ de la matrice
d'acceptation (`../R2-ACCEPTANCE-MATRIX.md`), VAL-01 (validation artistique globale), GC-01. Règles de méthode
inchangées : protocole et critères enregistrés **avant** mesure ; aucun critère abaissé ; un critère non exécuté reste
NON EXÉCUTÉ, jamais PASS (INV-09) ; erreurs de méthode déclarées ; campagne GC-01 lue à chaque run macOS ; `source/` et
`plugin/` inchangés (DSP FINAL LOCK) ; `known_failures` inchangé ; aucune publication de binaire (une compilation sur le
Mac du propriétaire, pour lui seul, n'est pas une publication).

## Décisions du propriétaire

| Date | Question | Réponse (case cochée) |
|---|---|---|
| 2026-12-01 (après la clôture de R2-G) | Faire la recette à distance sur le Mac du propriétaire, absent ? (constat : le Mac répond, mais l'interpréteur fourni est un Linux dans le Mac, et l'outil d'écran interdit d'écrire dans le Terminal) | **« Non, on attend mon retour »** |
| 2026-12-01 | Que faire en attendant (la recette précède les lots suivants) ? | **« Partie automatique de R2-H »** : ouverture de R2-H, partie automatique sans le propriétaire ; la partie physique, ergonomique et artistique ce soir avec lui |

## Découpage

| Partie | Contenu | Qui, quand |
|---|---|---|
| **H-A** (automatique) | Barrières complètes sur le code recetté ; traçabilité de toute la matrice ; zooms et accessibilité ; coût graphique sur machine virtuelle ; captures pour la validation artistique ; fiche de la recette physique | Sans le propriétaire, 2026-12-01 en journée |
| **H-P** (physique, ergonomique, artistique) | Compilation et installation privées sur le Mac Studio M4 Max ; kit GC-01 sur machine physique ; Reason 14 ; lectures de DIAGNOSTICS (NN-25) ; critères PHYS et SUBJ restants ; VAL-01 globale | Le propriétaire, sur sa machine, à partir du soir du 2026-12-01 |

**Code recetté : `04b5123`.** Depuis ce commit, seuls des documents ont changé (`ui/`, `tests/`, `source/`, `plugin/`
identiques) : les runs des commits de documentation qui suivent mesurent le même code.

Constat préalable (déclaré, avant l'écriture de ce protocole) : la suite core exécutée sous Linux (compilation locale,
plate-forme « other ») rapporte ST-02 à 39 / 40 rendus identiques bit à bit, ZC-03 sans empreintes 0.3.1 pour cette
plate-forme et D2R-03 absent (empreintes 0.3.1 propres à macOS) ; la barrière core fait foi sous macOS (job ARCH-G4),
où le même code donne 184 critères, 9 échecs tous connus, ST-02 40 / 40 et D2R-03 PASS. Linux n'est pas une plate-forme
livrée ; le résultat core Linux est une information.

## H-A — partie automatique (protocole enregistré avant mesure)

| ID | Objet | Méthode | Critère |
|---|---|---|---|
| HA-01 | Barrières complètes | Wrapper sous Linux (compilation locale) et sous macOS (run du commit de ce protocole) ; core sous macOS (ARCH-G4) ; AddressSanitizer d'un seul tenant (Linux, G-04, même code) ; ARCH-G4 : compilation, tests, paquets, pluginval rigueur 10, RealtimeSanitizer | Barrière wrapper PASS sous Linux et macOS (seul AUT-02 connu) ; barrière core PASS sous macOS (échecs connus seulement) ; AddressSanitizer 0 erreur ; ARCH-G4 vert |
| HA-02 | Traçabilité de la matrice | Les 171 critères des §1 à §8 de la matrice : nature, vérification, lots, preuve (résultat nommé des runs finaux, audit, validation datée du propriétaire, réserve), statut. Fichier `R2-H-ACCEPTANCE-STATUS.csv` et synthèse | Chaque critère a un statut ; un statut PASS cite un résultat PASS des runs finaux ou un audit refait sur le code recetté ; sans preuve : **NON EXÉCUTÉ** (listé) ; PHYS et SUBJ restants : « ce soir » ; tout critère O en ÉCHEC ou NON EXÉCUTÉ est signalé au propriétaire avant la recette physique |
| HA-03 | Zooms et accessibilité | ZM-01 (UI04-CLIP, UI04-NAV, INT-08 au plancher de 9 px à 75 %, WS-P15) ; AX-01, AX-02, AX-03 | PASS sous Linux et sous macOS dans les runs finaux |
| HA-04 | Coût graphique sur machine virtuelle (GC-01) | Campagne finale du run 97 (cinq alternances, même code) ; run du commit de ce protocole (deux alternances, information) | Publié avec sa lecture (critère F : mesure et conclusion, sans certification) |
| HA-05 | Captures pour la validation artistique globale (VAL-01) | Run du commit de ce protocole avec le marqueur de captures : captures de production (éditeur réel) de tous les espaces et outils, aux tailles et zooms du jeu UI04, plus les captures des tests de lot du même run ; planches de lecture | Une capture au moins par espace et par outil à 1440 × 900, plus 960 × 640 et les zooms 75 et 150 % ; planches remises au propriétaire avant la recette physique |
| HA-06 | Fiche de la recette physique | `R2-H-RECETTE-PHYSIQUE.md` : compilation privée, kit GC-01 physique, contrôles dans Reason 14, lectures de DIAGNOSTICS, critères PHYS et SUBJ restants issus de HA-02, VAL-01 | Chaque critère PHYS ou SUBJ restant de HA-02 a une ligne de la fiche ; durée annoncée ; aucun résultat présumé |

## H-P — partie physique, ergonomique et artistique

Faite par le propriétaire avec la fiche de HA-06. Les critères sont ceux de la matrice (PHYS, SUBJ, VAL-01) ; ses
réponses font preuve ; rien n'est présumé. Le kit GC-01 physique (`tools/m3/run_m3_gc01.sh`) publie sur un M4 Max une
mesure **complémentaire, non certifiante** (DB2-01 : seul un M3 de base certifie).

## Clôture

Rapport de recette, puis décision du propriétaire (case à cocher). La numérotation 0.5.0 (OD-17 : « 0.5.0 à la fin de
R2-H ») est soumise au propriétaire à la clôture ; aucune version n'est publiée par ce lot.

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

Rapport de recette, puis décision du propriétaire (case à cocher). Version : le code porte 0.5.0 depuis R2-B2 (OD-17
tranchée « A » : 0.5.x par lot livré, 0.5.0 à la première livraison intégrée) ; tout changement de numéro à la clôture de
R2-H est soumis au propriétaire ; aucune version n'est publiée par ce lot. *(Correction du 2026-12-01, avant tout
résultat : la première rédaction citait la proposition initiale d'OD-17, « 0.5.0 à la fin de R2-H », au lieu de la
décision prise.)*

## H-A — résultats (code recetté `04b5123`)

| ID | Résultat | Verdict |
|---|---|---|
| HA-01 | Wrapper : Linux (compilation locale) 259 critères, barrière PASS, seul AUT-02 ; macOS runs 96.2, 97 et 98, barrière PASS (259 critères, seul AUT-02). Core : macOS (ARCH-G4 du code recetté) 184 critères, 9 échecs tous connus, barrière PASS ; Linux : information (constat préalable). AddressSanitizer d'un seul tenant (G-04) : 259 critères, 0 erreur mémoire. ARCH-G4 du code recetté (relancé après une file d'attente macOS) : compilation, tests, paquets, pluginval rigueur 10, RealtimeSanitizer verts | **PASS** |
| HA-02 | 171 critères tracés ([`R2-H-ACCEPTANCE-STATUS.csv`](R2-H-ACCEPTANCE-STATUS.csv)) : **139 acquis** (dont 22 par preuve groupée de R2-B2, sans test dédié : nomenclature, NEXUS, cellules, PLASMA ; laboratoire du même code : LAB-G01 à G15 PASS, VIS-01 sans différence), **23 à faire ce soir** (PHYS ou SUBJ), **1 critère obligatoire sans preuve automatique : WS-P11** (noms de macro éditables ; à vérifier ce soir), 3 amendés par le propriétaire (WS-P07, WS-S04, WS-E05), 1 non traité (WS-E04, objectif), 1 réserve (NN-10), 3 hors lot (CORE-14 à 16, ARCH-UI-05). **Aucun ÉCHEC** | **PASS** (WS-P11 signalé au propriétaire) |
| HA-03 | UI04-CLIP (zooms 75 à 150 %, 3 940 commandes : troncature, chevauchement 0), UI04-NAV (624 vues), INT-08 et INT-08-R (repères critiques ≥ 9 px à 75 %), WS-P15, HUD-CTX, NX-CC ; AX-01 (703 / 703), AX-02, AX-03 : PASS sous Linux et macOS (runs 96.2 et 98) | **PASS** |
| HA-04 | Campagne finale du run 97 : aucun dépassement reproductible (ENG-2 en réserve ×1,32 à ×1,84 ; GS-05 ×1,27, non concluant). Run 98 (deux alternances, information) : aucun dépassement reproductible ; ENG-2 ×1,29 à ×1,71 ; ENG-8 ×1,37 à ×1,51 ; GS-06 sans dépassement ; GS-05 ×1,25 | Publié (critère F) |
| HA-05 | Run 98 (marqueur de captures) : 28 captures de production dans `B2-PRODUCTION-INTEGRATION/CAPTURES/macos/run98-9f0ebf1/` (PERFORMANCE, SOUND DESIGN ×3, ENGINEERING ×10 à 1440 × 900 ; 960 × 640 ; zooms 75 et 150 %) ; trois planches de lecture dans [`planches/`](planches/) | **PASS** ; planches remises au propriétaire |
| HA-06 | [`R2-H-RECETTE-PHYSIQUE.md`](R2-H-RECETTE-PHYSIQUE.md) : préparation, kit GC-01 physique, compilation privée, 14 contrôles dans Reason 14, 11 questions artistiques et ergonomiques ; les 23 critères « ce soir » et WS-P11 y ont chacun une ligne ; environ deux heures en tout, dont une sans toucher la machine | **PASS** |

Lecture des planches (pour le propriétaire, sans jugement à sa place) : au zoom 150 %, PERFORMANCE défile localement avec
l'Inspector en bande basse (comportement prévu quand la taille logique passe sous le minimum de l'espace) ; les outils
PRESETS / STATE, VOICE / TUNING et CAPTURES gardent de grandes zones vides (WS-E05 partiel, décision du propriétaire en
R2-E).

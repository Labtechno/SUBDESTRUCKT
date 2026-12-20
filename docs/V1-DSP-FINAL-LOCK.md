# SUBDESTRUCKT — DSP FINAL LOCK (0.3.3) — consignation avant ARCH-UI-04

Date : 2026-11-27. Décision du propriétaire : **DSP FINAL LOCK prononcé avec acceptation des risques résiduels**.
Ce document consigne les faits déclarés par le propriétaire et l'état des tests ; il ne déclare PASS aucun essai non
exécuté. Il précède toute modification UI d'ARCH-UI-04 et n'autorise aucune modification du DSP.

## 1. Référence verrouillée

| Élément | Valeur |
|---|---|
| Version | 0.3.3 (ARCH-G4.3-R1) |
| SHA source testé physiquement | `0469c4da6181eaa000bfc402b70b97e1dfef989b` |
| Build | 263311915 |
| Machine | Mac Studio M4 Max, macOS 26.5.2 |
| Hôte | Reason 14.1d100 (version 20 457), 44,1 kHz |
| HEAD de la branche au verrouillage | `004a98b88ce83254dddebca43716e80933323d84` (documentaire seul après 0469c4d) |
| CI de référence | run 44 (0469c4d) et run 45 (004a98b) SUCCESS, macOS 15 arm64 |

Périmètre verrouillé : `source/dsp/**`, `source/engine/**`, `source/core/**` (registre, codec d'état, topologie,
matrice, presets, actifs), causalité B-T2, TRANSPORT AUTHORIZATION, comportement des captures R2, ordre effectif des
transformations Z, liste et ordre des 703 StableID, format d'état version 4. Toute modification de ce périmètre exige
un rapport distinct et une autorisation préalable du propriétaire.

## 2. Recette physique 0.3.3

| ID | Statut | Détail |
|---|---|---|
| R-26 Reason 14 | **GO** (déclaré par le propriétaire) | 14 critères fonctionnels validés ; journal technique fourni par le propriétaire (non versionné dans le dépôt) |
| R-26 — périmètre | validé | sept instances simultanées ; Drone, D2 Legacy, S2, D2 Regenerative, Panic, sauvegarde, restauration, duplication, transport, coexistence, dans le périmètre testé |
| R-26 — réserve D2 Repeat | **levée** | sur confirmation du propriétaire |
| R-26 — Drone après réouverture collective | **non consignée** | la dernière confirmation spécifique du Drone après réouverture collective du projet n'a pas été consignée ; ce point n'est pas déclaré PASS |
| R-27 Ableton Live | **RETIRÉ** | décision explicite du propriétaire ; compatibilité Ableton Live **non certifiée** |
| R-28 exports hors ligne (TRANSPORT AUTHORIZATION) | **NON EXÉCUTÉ jusqu'à son terme** | risque accepté par le propriétaire |
| R-29 écoute Z (Tilt, Shift) | **NON EXÉCUTÉ jusqu'à son terme** | risque accepté par le propriétaire |
| R-30 écoute A/B des captures R2 | **NON EXÉCUTÉ jusqu'à son terme** | risque accepté par le propriétaire |

Aucun de R-28, R-29, R-30 n'est PASS. Le verrouillage repose sur l'acceptation de risque, pas sur leur réussite.

## 3. Échecs historiques et réserves conservés

Les échecs documentés de `tests/known_failures.txt` restent FAIL, non masqués, sans assouplissement de critère :
`core:ELP-01`, `core:D2-04`, `core:D2-04c`, `wrapper:AUT-02` (clause c), `core:R2-02`, `core:ZC-05`, `core:ZC-13`,
`core:ZC-15` (critère remplacé), `core:R2-02R` (clause a). Les FAIL historiques G-15 et DST-09 (commit c741fb8) restent
consignés (rapports ARCH-G4 / G4.1). Arbitrage non résolu conservé : restriction d'ordre inter-domaines des
transformations Z (`docs/V1-Z-TRANSFORMS-CONTRACT.md` §3 ter, **non validée par le propriétaire**), à représenter
fidèlement dans l'interface sans la considérer comme résolue. Licence JUCE (B-04) : non résolue.

## 4. Corrections documentaires (sans modification DSP)

Le code (`plugin/PluginProcessor.cpp`, `taFlagPath()` / `taLogPath()`) utilise
`juce::File::userApplicationDataDirectory`, qui vaut `~/Library` sur macOS. Les chemins effectifs sont donc :

- journal : `~/Library/Labtechno/SUBDESTRUCKT/ta_log.txt`
- fichier d'activation : `~/Library/Labtechno/SUBDESTRUCKT/ta_diagnostics.on`

La mention antérieure `~/Library/Application Support/Labtechno/SUBDESTRUCKT/` était erronée ; corrigée dans
`docs/V1-LOCAL-BUILD.md` §5 et `docs/V1-AUTONOMY-CONTRACT.md` §4. Les manuels déjà publiés (`manual/dist/0.3.3` et
antérieurs) sont des éditions figées et ne sont pas réécrits ; l'édition suivante du manuel doit porter le chemin
corrigé.

## 5. Contrôle de non-modification

Pour toute mission postérieure (ARCH-UI-04 et suivantes) : `git diff 0469c4d -- source/` doit être vide, la liste
`tests/core/expected_param_ids.txt` inchangée, et les rendus de référence (REG-01, goldens `tests/core/golden_g43_*`)
identiques. Le rapport ARCH-UI-04 publie ce contrôle.

## 6. Dérogation ciblée ARCH-UI-04-R1 (0.4.1) — TRANSPORT AUTHORIZATION, anomalie R-28

Autorisée par le propriétaire (« GO ARCH-UI-04-R1 ») pour la seule correction d'autorisation autonome. Aucune
modification des algorithmes de synthèse, des transformations Z, des algorithmes des chaînes de destruction et de
filtrage, des 703 StableID ni du format d'état 4. Chaque modification de `source/` est justifiée par un test qui
échouait sur la baseline 0.4.0 (`tests/core/test_ui04r1_ta.cpp`, commit de reproduction `7d57d94`) :

| Fichier | Modification | Justification démontrée |
|---|---|---|
| `source/engine/AutonomyGate.h/.cpp` | autorisation temporaire de RENDU distincte de l'autorisation normale ; fin au premier bloc temps réel ; historique temps réel et verrou Panic figés pendant le rendu ; première observation après le rendu sans arête ; Panic et suspension retirent aussi l'autorisation de rendu ; vue « normale » pour le thread de contrôle ; événement de journal « fin de l'autorisation de rendu » (ajouté en fin d'énumération, non persisté) | TA-R01..R03, R05..R11, R13 : autorisation « transport » permanente obtenue par un export, conservée après le rendu ; ARRÊT pendant le rendu levant le verrou Panic (TA-R06) |
| `source/engine/Engine.h/.cpp` | `resetAfterRender()` au retour en temps réel sans autorisation normale (voix, lignes, chaînes, lignes d'alignement remises à zéro par les primitives existantes de fin de rampe Panic) ; accesseur `autonomyNormallyAuthorized()` | contre-épreuve : machine d'états corrigée SANS cette remise à zéro → restitution résiduelle après la fin du rendu (D2 Legacy 6,9e-3, D2 Regenerative 8,8e-3, S2 9,1e-2, N2 1,9e-2, Drone 5,0e-2 RMS sur la première seconde ; TA-R01, R02, R16 en échec) |
| `plugin/PluginProcessor.cpp` (hors `source/`) | capture automatique à la sauvegarde et capture demandée conditionnées par l'autorisation NORMALE | TA-R14 : la sauvegarde DAW pendant ou après un export réécrivait les captures persistées |

Coût mesuré de la machine d'autorisation (Windows MSVC, TA-20) : 5,8 → 7,8 ns par bloc hôte (0,011 % d'un bloc de
256 échantillons). Aucune allocation, aucun verrou, aucun accès disque ajoutés sur le thread audio (TA-R15, TA-R15w,
TA-20 ; RTSan en CI). Tous les verdicts historiques sont inchangés, sauf TA-15 clause (e), critère remplacé
(`tests/known_failures.txt`).

## 7. Révision du DSP FINAL LOCK : 0.4.1 (2026-11-28)

La référence verrouillée devient **0.4.1**, SHA `d2d08ac1bb6ed09ee3ea1b5e5d5d409c41b586af` (CI run 50 SUCCESS ; build
physique 263320802, Reason 14.1d100, Mac Studio M4 Max). Synthèse, transformations Z, chaînes, 703 StableID et format
d'état 4 identiques à 0.3.3 ; seule différence : TRANSPORT AUTHORIZATION (§6). Contre-audit physique indépendant de Codex (Mac Studio M4 Max, Reason 14.1d100, build physique 263320802, SHA
`d2d08ac1bb6ed09ee3ea1b5e5d5d409c41b586af`, CI run 50 SUCCESS). Rapport
indépendant et archive de preuves conservés localement par le propriétaire.

| Point | État |
|---|---|
| R-26 Reason 14 | GO (0.3.3) |
| R-27 Ableton Live | retiré ; compatibilité non certifiée |
| R-28 exports | **PASS physique dans le périmètre Reason 14 exécuté (0.4.1)** ; PANIC pendant un export et sauvegarde pendant un export NON EXÉCUTÉS physiquement (dialogue modal), couverts automatiquement (TA-R06, TA-R14) |
| R-29, R-30 | non exécutés, risques acceptés (réserves maintenues) |
| Échecs historiques | neuf, documentés (`tests/known_failures.txt`), dont TA-15 clause (e) critère remplacé |
| Limites d'API VST3 | `docs/V1-AUTONOMY-CONTRACT.md` §5 |

Erratum (ARCH-UI-04-R2-B1, 2026-11-28, correction C06) : `tests/known_failures.txt` contient **dix** entrées en 0.4.1 et non neuf. Ce sont huit échecs documentés (ELP-01, D2-04, D2-04c, AUT-02 clause c, R2-02, ZC-05, ZC-13, R2-02R) et deux critères remplacés (ZC-15 depuis ARCH-G4.3-R1, TA-15 clause (e) depuis ARCH-UI-04-R1). Les résultats et justifications historiques sont inchangés. Le décompte de neuf du §3 (0.3.3) était exact à cette date.

Contrôle de non-modification pour les missions suivantes : `git diff d2d08ac -- source/` vide (remplace la référence
`0469c4d` du §5).

## 8. Amendement validé le 13 décembre 2026 (remise en ordre, phase 4)

Le propriétaire a validé le 13 décembre 2026 vers 18 h 48 l'amendement du verrou qui couvre les 18 commits ayant modifié
`source/` depuis `0469c4d` : question « Verrou du DSP : validez-vous l'amendement ? », option cochée « Tout valider »
(liste, citations et classement dans [V1-DSP-LOCK-AMENDEMENTS.md](V1-DSP-LOCK-AMENDEMENTS.md) ; décision recopiée dans
`DA-CYBERNETIC-DAY/DECISIONS.md`).

| Élément | Nouvelle référence |
|---|---|
| `source/` | tel qu'au commit `be4efd7e` (dernier commit à modifier `source/` ; inchangé jusqu'à `6940892f`, tête de la branche au moment de la validation) |
| Paramètres | 735 : les 703 StableID du verrou, plus 15 courbures (MM-3), 16 options de LFO (MM-4) et `fm.volume` (R2-T), ajoutés à la fin |
| Format d'état | lit les versions 1 à 7 ; écrit la version 6, ou la version 7 seulement si une liaison est OFF |
| Tests de la référence | LOCK-ST-01 (états v4 écrits par l'encodeur de `0469c4d` relus au bit près, v5 à v7), LOCK-ST-02 (v6 relu à l'identique), LOCK-OFF-01 (liaison OFF muette) : PASS sur macOS (ARCH-G4 n° 423) |

Les réserves des § 2 et § 3 (R-27 à R-30, échecs historiques documentés) restent inchangées. Toute modification
ultérieure de `source/dsp/**`, `source/engine/**` ou `source/core/**` exige toujours un rapport distinct et une
autorisation préalable du propriétaire. Contrôle de non-modification pour les missions suivantes : `git diff be4efd7e --
source/` vide (remplace la référence `d2d08ac` du § 7).

## 9. Amendement validé le 14 décembre 2026 (TENSOR, lots T1 et T2)

Le propriétaire a validé le 14 décembre 2026 vers 18 h 03 la nouvelle référence proposée dans
[TENSOR/T2-PROJET-AMENDEMENT.md](TENSOR/T2-PROJET-AMENDEMENT.md) : question « T2 est terminé et vérifié. Le cœur du son a
changé (TENSOR branché), mais vos sons restent identiques au bit près. Validez-vous ce nouveau cœur comme référence
protégée, à la place de celle du 13 décembre ? », option cochée « Oui, valider (Recommandé) » (décision recopiée dans
`DA-CYBERNETIC-DAY/DECISIONS.md`).

| Élément | Nouvelle référence |
|---|---|
| `source/` | arbre du commit `b1042494` (identifiant d'arbre `1d77242111caf17e8240721bbccddec3f12068cb`, inchangé jusqu'à `1a04954`, tête de la branche au moment de la validation) : référence du 13 décembre, plus la copie figée de TENSOR (`source/tensor/`, lot T1) et son raccordement (lot T2) |
| Paramètres | 735, inchangés et dans le même ordre |
| Sources de modulation | 37 : les 33 précédentes, plus TENSOR A à D (`tensor.a` à `tensor.d`) |
| Format d'état | lit les versions 1 à 8 ; écrit la version 6, la version 7 si une liaison de topologie est OFF, la version 8 si une liaison a TENSOR A à D en Source ou en Via |
| Tests de la référence | LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 ; T2, 21 sur 21, dont T2-R1-01 (84 rendus et 84 passages forcés identiques au bit près à `b4d73b8`) ; T1, 36 sur 36 : PASS sur macOS (ARCH-G4 n° 449 et n° 450) |
| Compilation | `source/tensor/Sequencer.cpp` compilé sans contraction des multiplications-additions ni calcul rapide (`-ffp-contract=off`, `-fno-fast-math` ; `/fp:strict` sous MSVC) |

Réserves : la recette physique R7 dans Reason (transport réellement transmis au plugin) reste à faire, avec l'essai
final T6 (décision du 14 décembre) ; les réserves des § 2 et § 3 restent inchangées. `source/tensor/` reste une copie
figée. Toute modification ultérieure de `source/` exige toujours un rapport distinct et une autorisation préalable du
propriétaire. Contrôle de non-modification pour les missions suivantes : `git diff b1042494 -- source/` vide, hors
changements autorisés du lot en cours (remplace la référence `be4efd7e` du § 8).

## 10. Amendement validé le 15 décembre 2026 (TENSOR, lot T3)

Le propriétaire a validé le 15 décembre 2026 vers 3 h 16 la nouvelle référence proposée dans
[TENSOR/T3-RAPPORT.md](TENSOR/T3-RAPPORT.md), § « Projet d'amendement du verrou » : question « T3 est terminé et vérifié.
Validez-vous le cœur du son de T3 comme nouvelle référence protégée, à la place de celle de T2 ? Avec TENSOR par
défaut, vos sons restent identiques au bit près. », option cochée « Oui, valider (Recommandé) » (décision recopiée dans
`DA-CYBERNETIC-DAY/DECISIONS.md`).

| Élément | Nouvelle référence |
|---|---|
| `source/` | arbre du commit `1d6adf52` (identifiant d'arbre `967723e8b89662f1e941f36dead02194f87e5777`, inchangé jusqu'à `755d9a5`, tête de la branche au moment de la validation) : référence du § 9, plus S01 à S17 du plan T3 (`a793d8e`) |
| `source/tensor/` | copie figée T1 inchangée (mêmes 17 empreintes) ; `source/dsp/` intact |
| Paramètres | 781 : les 735 bases sonores, inchangées et dans le même ordre, plus 46 bases de projet `tensor.*` (préfixe « TENSOR » dans les noms exposés à l'hôte) ; 7 automatisables (Rate, Swing, CV A à D Output, Pattern), 39 enregistrées avec le projet |
| Sources de modulation | 37, inchangées ; aucune destination ni famille TENSOR ; RANDOM sonore sans effet sur TENSOR en Source ou en Via |
| Format d'état | lit les versions 1 à 9 ; écrit la version 9 si une valeur ou une donnée TENSOR diffère du défaut, sinon v8, v7 ou v6 selon les règles du § 9 ; les presets restent limités au son (v6 à v8) |
| Tests de la référence | LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 ; T3, 20 sur 20, dont T3-R1-01 (84 paires et 84 à pont vide identiques au bit près à `1a049546`) ; T2, 21 sur 21 ; T1, 36 sur 36 : PASS sur macOS (ARCH-G4 n° 460 et n° 461) |
| Compilation | `source/tensor/Sequencer.cpp` et `source/core/TensorComposition.cpp` sans contraction des multiplications-additions ni calcul rapide |

Réserves : la recette physique R7 dans Reason, l'essai des entrées CV et l'écoute restent à faire en T6 ; le premier
FAIL de T2-CPU-01 au n° 455 reste au bilan (PASS aux trois passages suivants) ; les réserves des § 2, § 3 et § 9 restent
inchangées. Toute modification ultérieure de `source/` exige toujours un rapport distinct et une autorisation préalable
du propriétaire. Contrôle de non-modification pour les missions suivantes : `git diff 1d6adf52 -- source/` vide, hors
changements autorisés du lot en cours (remplace la référence `b1042494` du § 9).

## 11. Amendement validé le 16 décembre 2026 (TENSOR, lot T5)

Le propriétaire a validé le 16 décembre 2026 vers 10 h 01 la nouvelle référence proposée dans
[TENSOR/T5-RAPPORT.md](TENSOR/T5-RAPPORT.md), § « Projet d’amendement du verrou · § 11 proposé, à valider » : question
« Le bouton, si vous le voulez, viendrait par-dessus T5 sans le modifier. Validez-vous dès maintenant T5 comme nouvelle
référence protégée ? », option cochée « Oui, valider T5 (Recommandé) » (« Avec TENSOR au repos, vos sons restent
identiques au bit près. L'essai dans Reason reste à faire. ») ; décision recopiée dans `DA-CYBERNETIC-DAY/DECISIONS.md`.

| Élément | Nouvelle référence |
|---|---|
| `source/` | arbre du commit `c76bf80` (identifiant d'arbre `8fe567ba1baabdb1468279d3da6f38b6c87b1b22`, inchangé jusqu'à `347abb5`, tête de la branche au moment de la validation) : référence du § 10, plus S01 à S04 du plan T5 (`08b4cb7`) : `source/engine/TensorBridge.h`, `TensorBridge.cpp`, `Telemetry.h` et `Engine.cpp` (publication bornée des données de lecture pour l'affichage, sans effet sur le calcul du son) |
| `plugin/` | arbre du même commit (identifiant `882f18530cbf3646c35c079de410a76362ed7556`) : P01 et P02 du plan T5 (révision et projection TENSOR lisibles hors audio, copie vérifiée sous le verrou de contrôle) |
| `source/tensor/`, `source/dsp/`, `source/core/` | inchangés depuis le § 10 ; copie figée T1 intacte |
| Paramètres | 781, inchangés : 735 bases sonores dans le même ordre et 46 bases de projet `tensor.*` ; 7 automatisables, 39 enregistrées avec le projet |
| Sources de modulation | 37, inchangées ; aucune destination ni famille TENSOR ; RANDOM sonore sans effet sur TENSOR |
| Format d'état | inchangé depuis le § 10 : lit les versions 1 à 9, écrit la version 9 si TENSOR diffère du défaut, sinon v8, v7 ou v6 ; presets limités au son |
| Tests de la référence | passages Mac conformes `3889727d-1` et `26bdeda1-1` (relevés dans `TENSOR/PASSAGES-MAC/`, archives au registre) : T5 28 sur 28, dont T5-R1-01 (TENSOR par défaut identique au bit près à `755d9a5`, 84 paires et 84 à pont vide forcé) ; T3 20 sur 20 ; T2 21 sur 21 ; T1 36 sur 36 ; LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 PASS ; mesures CPU T2-CPU-01, T3-CPU-01 et témoin CPU-NEG-01 PASS. Volet RTSan de T5-RT-01 : PASS sur GitHub au n° 488 (`96b36a4`, même produit), témoin G-18rt-neg détecté |
| Compilation | inchangée : `source/tensor/Sequencer.cpp` et `source/core/TensorComposition.cpp` sans contraction des multiplications-additions ni calcul rapide |
| Lieu du contrôle | depuis le 15 décembre 2026 vers 23 h : passage sur le Mac du propriétaire, seul juge (`AGENTS.md`) |

Réserves : la recette physique R7 dans Reason, l'essai des entrées CV et l'écoute restent à faire en T6 ; la barrière
conserve les 19 échecs historiques de l'interface ; les passages refusés `7906079d-1`, `9c86db48-1` et `1cd37553-1`
restent au registre ; les réserves des § 2, § 3, § 9 et § 10 restent inchangées, dont le premier FAIL de T2-CPU-01 au
n° 455 et les mesures non concluantes de GitHub (n° 474, 480, 483, 484). Le projet d'amendement de `T5-RAPPORT.md`
indiquait à tort que le volet RTSan n'avait pas été exécuté. Toute modification ultérieure de `source/` exige toujours
un rapport distinct et une autorisation préalable du propriétaire ; celle de `plugin/`, sa décision explicite.
Contrôle de non-modification pour les missions suivantes : `git diff c76bf80 -- source/ plugin/` vide, hors changements
autorisés du lot en cours (remplace la référence `1d6adf52` du § 10).

## 12. Amendement validé le 16 décembre 2026 (TENSOR, lot T5b)

Le propriétaire a validé le 16 décembre 2026 vers 16 h 41 la nouvelle référence proposée dans
[TENSOR/T5B-RAPPORT.md](TENSOR/T5B-RAPPORT.md), § « Proposition d’amendement du verrou · § 12 à soumettre au
propriétaire » : question « T5b (bouton TENSOR On/Off) est vérifié et conforme sur votre Mac. Validez-vous cette version
comme nouvelle référence protégée du plugin, à la place de celle de ce matin ? », option cochée « Oui, valider T5b
(Recommandé) » (« Elle remplace la référence de ce matin. Toute modification future du moteur restera soumise à votre
accord. ») ; décision recopiée dans `DA-CYBERNETIC-DAY/DECISIONS.md`.

| Élément | Nouvelle référence |
|---|---|
| `source/` | arbre du commit `d1f7f359` (identifiant `6ccf720cbe47854663e5d57e7118642a1a1862bf`) : référence du § 11, plus S01 à S10 du plan T5b (`6a28fb1`) : `source/core/ParamTable.inc`, `StateCodec.h`, `StateCodec.cpp`, `PresetOps.cpp`, `source/engine/ModRuntime.h`, `ModRuntime.cpp`, `TensorBridge.h`, `TensorBridge.cpp`, `Engine.h` et `Engine.cpp` (interrupteur `tensor.enabled`, deux vues de la MATRIX, fondu quintique de 5 ms des seules contributions des liaisons TENSOR, gain de transition dans `Engine::renderSegment`) |
| `plugin/` | arbre du même commit (identifiant `c2086c9fe2556532861b8a1a475095006c0ab23c`) : P01 et P02 du plan T5b (choix demandé exposé à la vue, RUN, RESET et RESYNC refusés sur OFF, révision lue avant les valeurs) |
| `source/tensor/`, `source/dsp/` | inchangés depuis le § 11 ; copie figée T1 et garde DC intactes |
| Paramètres | 782 : 735 bases sonores dans le même ordre et 47 bases de projet `tensor.*`, dont 8 automatisables ; le dernier, `tensor.enabled` (« TENSOR On/Off »), sur OFF par défaut |
| Sources de modulation | 37, inchangées ; aucune destination ni famille ajoutée |
| Format d'état | lit les versions 1 à 10 ; écrit la v10 seulement si nécessaire (bit différent du choix implicite, ou contenu TENSOR qui l'exige), sinon les formats minimaux ; anciens projets v8 et v9 rouverts sur ON si une mémoire est remplie ou si une liaison TENSOR existe en Source ou Via ; presets limités au son |
| Tests de la référence | passages Mac conformes `2f701b81-1` (envoi 1) et `3399766d-1` (envois 2 et 3) : T5B 17 sur 17, dont T5B-DEFAULT-01 (84 rendus identiques à `755d9a5`), T5B-OFF-01 (identique au témoin sans TENSOR aux trois fréquences) et T5B-ON-01 (84 scènes identiques à `c76bf80`) ; T5 28 sur 28 ; T3 20 sur 20 ; T2 21 sur 21 ; T1 36 sur 36 ; LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 PASS ; mesures CPU conformes au premier essai ; transitoire à 5 ms conforme dans les 68 cas, identité float32 intégrale ; preuve de la garde native dans `TENSOR/T5B-GARDE-DC/` |
| Compilation | options du produit inchangées ; calcul neuf du fondu sans contraction flottante (`#pragma clang fp contract(off)` dans `Engine.h`) |
| Lieu du contrôle | passage sur le Mac du propriétaire, seul juge (`AGENTS.md`) |

Réserves : la recette physique R7 dans Reason, l'essai des entrées CV, l'écoute du propriétaire et l'usage du bouton
dans Reason restent à faire en T6 ; la barrière conserve les 19 échecs historiques de l'interface ; les trois premiers
refus du fondu et le premier refus de UI04-DECO restent consignés dans `TENSOR/T5B-RAPPORT.md` ; à la validation, le
contrôle RTSan de T5B-RT-01 sur GitHub n'avait pas encore tourné (lecture pour information) ; les réserves des § 2,
§ 3, § 9, § 10 et § 11 restent inchangées. Toute modification ultérieure de `source/` exige toujours un rapport distinct
et une autorisation préalable du propriétaire ; celle de `plugin/`, sa décision explicite. Contrôle de non-modification
pour les missions suivantes : `git diff d1f7f359 -- source/ plugin/` vide, hors changements autorisés du lot en cours
(remplace la référence `c76bf80` du § 11).

Complément du 16 décembre 2026 vers 17 h 15 : le contrôle RTSan de GitHub a tourné après la validation (ARCH-G4 n° 513
et n° 514, job RealtimeSanitizer réussi). Journal du n° 514 relu par le chef de projet : T5B-RT-01, T5-RT-01 et G-18rt
PASS (0 violation dans `Engine::process`), témoin G-18rt-neg PASS (code 134). Lecture pour information ; le Mac reste
seul juge.

## 13. Amendement validé le 18 décembre 2026 (refonte de l'interface, lot U1 moteur 1)

Le propriétaire a validé le 18 décembre 2026 vers 14 h 40 la nouvelle référence proposée dans
[REFONTE-UI/U1-MOTEUR1-RAPPORT.md](REFONTE-UI/U1-MOTEUR1-RAPPORT.md), § « Décision restante » : question « Le moteur avec
les 8 points d'écoute (son identique au bit près, vérifié sur votre Mac) devient-il la nouvelle référence protégée du
plugin, à la place de celle du 16 décembre ? », option cochée « Oui, valider (Recommandé) » (« Toute modification future
du moteur restera soumise à votre accord. ») ; décision recopiée dans `DA-CYBERNETIC-DAY/DECISIONS.md`. Lot autorisé au
préalable : « Oui, feu vert (Recommandé) », 18 décembre vers 11 h 54, dans la liste fermée de
[REFONTE-UI/U1-MOTEUR1-DOSSIER.md](REFONTE-UI/U1-MOTEUR1-DOSSIER.md).

| Élément | Nouvelle référence |
|---|---|
| Commit | `537aa8b40918cdbbb1369358ad3020108c65432a`, arbres identiques au commit mesuré `ef325900cc67f7accfad042161933c95ca3c2e65` (source, plugin, ui, tests, tools) |
| `source/` | arbre `54b55c093025aecf7c56c5eb17682e9c9fcbb6f7` : référence du § 12 (`d1f7f359`, arbre `6ccf720cbe47854663e5d57e7118642a1a1862bf`) plus un canal d'observation en lecture seule dans six fichiers : `source/engine/Telemetry.h`, `Engine.h`, `Engine.cpp`, `Chain.h`, `Chain.cpp` et `source/dsp/ModSources.h` (sorties d'observation facultatives et accesseurs constants) ; huit observations W6, Z3, X4, P3, L4, R2, R4, R6 |
| `plugin/` | inchangé : arbre `c2086c9fe2556532861b8a1a475095006c0ab23c` |
| `ui/` | inchangé : arbre `6ee716cd63085e2dd2a9a09c955a4a46dc0de125` |
| Son, paramètres, format d'état, sources | inchangés : 782 paramètres, 37 sources de modulation, format du § 12 ; son identique au bit près à `d1f7f359` |
| Tests de la référence | banc autonome `tests/u1-moteur1/` 16/16 (U1M-SON 216/216 rendus identiques au bit près, U1M-ETAT 864/864, U1M-REG 782/782, U1M-PERIM 12/12, U1M-RT 1 952/1 952, U1M-FILE 90/90, U1M-FERME 256/256, U1M-CPU 480/480 au premier essai) ; passage Mac `ef325900-1` CONFORME (1110 s), 675 critères présents, mêmes 28 échecs qu'au passage `3399766d-1` (9 documentés, 19 refus historiques de l'interface), aucun nouvel échec ni absence |
| Charge | écarts maximaux appariés : +0,131250 point (médiane) et +0,150150 (95e centile) à vide ; +0,116016 et +0,124800 en charge ; limites +0,5 et +1, +2 et +5 inchangées ; réserve de 1 072 Kio par instance |
| Lieu du contrôle | passage sur le Mac du propriétaire, seul juge (`AGENTS.md`) |

Réserves : les bancs du lot lisent l'activité de TENSOR par les lectures existantes de `tests/support/TensorTestAccess.h`
(autorisation du propriétaire du 18 décembre vers 12 h 27, « Oui, l'autoriser (Recommandé) ») ; la première tentative P3
en échec technique reste consignée dans le rapport ; à la validation, ARCH-G4 n° 607 (RTSan compris) tournait encore
(lecture pour information) ; aucun affichage n'utilise encore ces observations : les pages viennent avec les envois A0 à
A7, sur autorisation séparée. Les réserves des § 2, § 3 et § 9 à § 12 restent inchangées. Toute modification ultérieure
de `source/` exige toujours un rapport distinct et une autorisation préalable du propriétaire ; celle de `plugin/`, sa
décision explicite. Contrôle de non-modification pour les missions suivantes : `git diff 537aa8b4 -- source/ plugin/`
vide, hors changements autorisés du lot en cours (remplace la référence `d1f7f359` du § 12).

## 14. Amendement validé le 18 décembre 2026 (refonte de l'interface, U1 A1)

**La référence protégée du moteur est désormais [`1676f801`](https://github.com/Labtechno/SUBDESTRUCKT/commit/1676f8011df72f8d7a2f7e3cc743ee0472fc7cc6).** Elle remplace la référence `537aa8b4` du § 13.

Le 18 décembre vers 16 h 57, le propriétaire a autorisé l’envoi d’A1, y compris le renommage dans la bulle d’aide des délais
d’ENGINEERING, en répondant « Oui, il l'envoie (Recommandé) ». À la question « La version avec les enveloppes renommées
ENV 1 à 4 (son identique au bit près) devient-elle la nouvelle référence protégée du moteur ? », il a répondu
« Oui, valider (Recommandé) ». Les deux réponses figurent dans le [journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md).

| Élément | Référence validée |
|---|---|
| Commit A1 publié | `1676f8011df72f8d7a2f7e3cc743ee0472fc7cc6` |
| `source/` | `33870d8b92718abfaa776f80e85f50178d0959ec` |
| `plugin/` | `c2086c9fe2556532861b8a1a475095006c0ab23c`, inchangé depuis le § 13 |
| Rapport et relevés publiés | [`1dee8ae8`](https://github.com/Labtechno/SUBDESTRUCKT/commit/1dee8ae80ac223d7b2d8329dd97dbb521b4c6051) |

Les arbres `source/`, `plugin/`, `ui/`, `tests/` et `tools/` du commit publié sont identiques à ceux du commit mesuré
`65164c73a3551dbe7f33f124b2e693e9ad08c98e`. Le rebasage a intégré uniquement les mises à jour du journal et d’`AGENTS.md`.

Dans le périmètre du verrou, seuls les noms affichés de 52 paramètres dans `source/core/ParamTable.inc` et de quatre sources
dans `source/core/ModMatrix.cpp` changent. ENV WT, ENV FM, ENV AUX1 et ENV AUX2 deviennent respectivement ENV 1, ENV 2,
ENV 3 et ENV 4. AMP reste inchangé. Les 782 identifiants, les indices, les plages, les valeurs par défaut, les crans,
l’automatisation et le format d’état sont conservés. Les 24 comparaisons stéréo et de latence sont identiques au bit près.

Le [rapport A1](REFONTE-UI/U1-A1-RAPPORT.md) détaille les 56 noms. Le [premier refus](TENSOR/PASSAGES-MAC/ebd23023-1/resultats.txt)
reste consigné. Après adaptation de LBL-TABLE et T5-BIND-01, le [passage Mac 65164c73-1](TENSOR/PASSAGES-MAC/65164c73-1/resultats.txt)
est conforme en 1 117 s, avec 653 succès et les mêmes 28 échecs historiques sur 681 résultats. Aucun changement de produit
entre les deux passages. Les réserves antérieures restent en vigueur.

Pour les missions suivantes, `git diff 1676f801 -- source/ plugin/` doit être vide hors changements autorisés du lot en cours.
Toute modification de `source/` exige toujours une autorisation préalable et un rapport distinct. Toute modification de
`plugin/` exige une décision explicite du propriétaire.

## 15. Amendement validé le 20 décembre 2026 (sûreté de sortie, S1 et S2)

**La nouvelle référence protégée est le couple d’arbres `source/` et `plugin/` du commit mesuré
[`29cea2ad`](https://github.com/Labtechno/SUBDESTRUCKT/commit/29cea2adbab047830204d38a5008d03bddf8e1dc).**
Elle remplace `1676f801` (§ 14). Le propriétaire a publié la version accompagnée du rapport et des relevés sous
[`4545e59a`](https://github.com/Labtechno/SUBDESTRUCKT/commit/4545e59a53a1cd6e9c9aa587f68474be688390a3).
Les deux empreintes Git ont été vérifiées sur ces deux commits et sur la branche distante
`feature/arch-g4-full-development` à `a4a0df89`.

| Arbre | Empreinte commune à la mesure et à la publication |
|---|---|
| `source/` | `609577dc1010653936b02a39bf0ddfc563efc1e6` |
| `plugin/` | `090959b807457a662eb0247ac22d3f239c0822c9` |

### Décisions et essai dans Reason

Le [journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md) consigne les réponses du 19 décembre 2026 vers 23 h 41
sur le seuil, les anciens sons et l’ordre des travaux, « −0,10 dB (Recommandé) », « Protéger et signaler (Recommandé) »
et « Oui, S1 puis S2 enchaînés (Recommandé) ». Le 20 décembre vers 10 h 10, après l’essai dans Reason, le propriétaire
a répondu « Je valide, je publie » à la question de validation de l’étape 2 (10 h 11), puis « Oui, adopter (Recommandé) »
à celle de la nouvelle référence du verrou.

Dans le morceau d’essai, Claude a constaté que l’Init neuf ouvre LIMITER sur ON avec REDUCTION à 0.0 dB et que
Ring Destroyer restitue OFF avec le témoin grisé. Sur ON, à la vélocité 127, le témoin a indiqué −0.4 dB à l’attaque,
puis 0.0 dB. UNDO a rétabli OFF. Cette lecture mesure le limiteur musical seul.

### Périmètre et preuves

- **[S1](REFONTE-UI/SURETE-S1-RAPPORT.md)**, commit mesuré `9ddc1955524f5306eaca0cc33d331d5935fdbf86`.
  Dans `plugin/`, seuls `PluginProcessor.cpp`, `PluginProcessor.h` et le nouveau `OutputSafety.h` changent.
  LIMITER démarre sur ON à la création et à l’Init explicite. Le défaut déclaré à l’hôte reste OFF et les états
  restaurés gardent leur réglage. Le garde-fou agit sur les deux canaux en dernière sortie, y compris sur OFF.
  À réglages égaux, chaque mot fini jusqu’à −0,10 dBFS inclus est conservé. Au-dessus, la sortie suit la courbe
  vérifiée indépendamment, avec une borne de −0,01 dBFS. L’arbre `source/` est celui du § 14.
  Après rebase, `53e91901` ne diffère du commit mesuré que par le journal. Le correctif séparé `0758c27d`
  a rétabli les 64 trames du banc autonome. Les preuves ont été refaites sur des exports propres, dates et
  empreintes consignées dans le rapport S1.
- **[S2](REFONTE-UI/SURETE-S2-RAPPORT.md)**, commit mesuré `29cea2adbab047830204d38a5008d03bddf8e1dc`.
  Dans le périmètre protégé, seuls `source/engine/Engine.cpp`, `Engine.h` et `Telemetry.h` changent.
  Le moteur publie le minimum du gain stéréo appliqué par LIMITER pour l’affichage en lecture seule de
  PROCESS › GLOBAL CHAIN. L’arbre `plugin/` reste celui de S1. Les 188 rendus comparés entre S1 et S2 sont
  identiques au bit près, y compris en surcharge.

| Passage Mac | Durée | Verdicts |
|---|---:|---|
| [9ddc1955-1](TENSOR/PASSAGES-MAC/9ddc1955-1/resultats.txt) | 1 277 s | CONFORME, 686 PASS et 19 FAIL historiques |
| [29cea2ad-1](TENSOR/PASSAGES-MAC/29cea2ad-1/resultats.txt) | 1 279 s | CONFORME, 686 PASS et 19 FAIL historiques |

Les 705 verdicts concordent par identifiant avec `eb719aa5-1`. Aucun nouvel échec ni résultat absent.
Les 44 cas CPU autonomes de chaque version sont conformes. Les deux archives du [registre Mac](TENSOR/PASSAGES-MAC/REGISTRE.md)
ont été vérifiées par SHA-256. Leurs quatre relevés de sûreté concordent à l’octet près sur les 927 comparaisons
T2, T3, T5 et T5b. Les témoins d’origine, les latences, les traces et les contrôles d’inversion d’un bit sont conservés.
Le signal avant protection est identique aux témoins et chaque mot livré est égal au calcul indépendant.

### Crêtes modifiées et réserves

Sur les sept anciens sons du corpus, seul **Ring Destroyer** dépasse le seuil. Le tableau donne les maxima absolus
en amplitude linéaire sur les deux canaux et les trois fréquences, avant puis après protection.

| Scène | Série principale | T5b OFF |
|---|---:|---:|
| A · silence | 0 → 0 | 0 → 0 |
| B · lecture | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |
| C · boucle et PANIC | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |
| D · export | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |

Le [relevé par fréquence et canal](REFONTE-UI/SURETE-S1-RAPPORT.md#relevé-complet-des-crêtes-concernées)
dénombre 5 490 mots modifiés dans la série principale et 5 982 sur 5 988 franchissements dans T5b OFF.
Six mots retrouvent leur valeur par arrondi. Ces écarts de sortie sont acceptés par la décision du 20 décembre.

La borne concerne les échantillons remis par le plugin. Les crêtes entre échantillons et le mixage ultérieur de Reason
restent hors garantie. Le banc temps réel couvre les appels interceptés, sans instrumentation interne des bibliothèques
système. Les réserves antérieures restent en vigueur dans leur périmètre, notamment les 19 échecs historiques,
Ableton Live non certifié (R-27), les limites de l’essai d’export Reason (R-28, § 7) et les écoutes R-29 et R-30
inachevées. L’essai du 20 décembre ne lève aucune de ces réserves.

Pour les missions suivantes, `git diff 29cea2ad -- source/ plugin/` doit être vide hors changements autorisés du lot
en cours. Toute modification de `source/` exige une autorisation préalable et un rapport distinct. Toute modification
de `plugin/` exige une décision explicite du propriétaire.

## 16. Amendement validé le 20 décembre 2026 (trajets de la scène FM)

Le 20 décembre vers 16 h 28, après écoute dans Reason, le propriétaire a répondu
« Oui, valider, adopter, publier (Recommandé) » dans le [journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md).
**La référence du § 16 remplace celle du § 15** (`29cea2ad`, publiée sous `4545e59a`).
Le propriétaire a publié le travail mesuré sur `447d450ee6b9aca8abfc5ef09939dc66e887fc18`
sous [145c2eef](https://github.com/Labtechno/SUBDESTRUCKT/commit/145c2eef1bd2eadee7b34f23d03ab5cbabd02c7d).
Après rebasage, seules des différences documentaires subsistent. Les deux arbres protégés ont été vérifiés
sur le commit mesuré, le commit publié et le journal `c95d6db4`.

| Arbre | Identifiant Git commun |
|---|---|
| `source/` | `51b3b0ef1c7dc941644695d57c31fd6a0377c073` |
| `plugin/` | `7e71356ada17bbc4703234684ee377751c5c3ceb` |

### Décisions et périmètre

- Vers 10 h 55, le propriétaire a autorisé le [plan](REFONTE-UI/TRAJETS-PLAN.md) par « Oui, enchaîner les 2 livraisons (Recommandé) ».
  Ses réponses Q1 à Q6 sont « Additionner : +0,70 (Recommandé) », « Elle s'immobilise (Recommandé) »,
  « Non, pas pour l'instant (Recommandé) », « À vitesse régulière (Recommandé) »,
  « Oui, dans le preset et le morceau (Recommandé) » et « Oui, il repart (Recommandé) ».
- Vers 12 h 01, « Oui, corriger et règle permanente (Recommandé) » autorise la correction de TR-MIX.
  Le moteur publie une dernière fois PAN et LVL avant de retirer l’opérateur du suivi.
- À 15 h 02, après T2, « Valider, corriger les 2 points après (Recommandé) » et « Après les 2 corrections (Recommandé) »
  reportent l’adoption au contrôle du départ de la boule et de la bulle d’aide. T3 traite ces deux points.
  À 16 h 14, « Oui, avec les précautions (Recommandé) » autorise la seule sonde privée. La décision de 16 h 28 clôt le lot.

Les changements protégés depuis le § 15 se limitent à huit fichiers de la liste du § 5 du plan.
Ils concernent `source/core/ScenePaths.h`, `source/core/StateCodec.h` et `.cpp`, `source/engine/ScenePaths.h`,
`source/engine/Engine.h` et `.cpp`, `plugin/PluginProcessor.h` et `.cpp`.

T1 ajoute une horloge dédiée, commune à quatre boucles de 256 points. Un trajet fournit PAN et LVL avant
addition des modulations MATRIX. Les raccords durent 5 ms. SYNC propose 17 divisions de 1/32 à 64 mesures
ou, en mode libre, une durée de 60 ms à 5 min. En SYNC ON, START A suit la position musicale et se fige à l’arrêt.
START B repart à chaque attaque acceptée, y compris en legato. T2 ajoute la bande PATHS, l’affichage des positions
effectives et le verrouillage de la boule jusqu’à CLEAR. T3 adapte l’aide française et anglaise et l’attente du premier repère.

### État et limites de lecture

Les états historiques v1 à v10 restent lisibles. Sans dessin et aux réglages initiaux, l’encodage historique
est inchangé à l’octet près. Un dessin ou un réglage SPEED, SYNC ou START non initial, même après CLEAR,
ajoute l’enveloppe `SUBDESTRUCKT_PATHS 1` au preset et au morceau (8 230 octets supplémentaires).
La phase courante et les esquisses restent privées à l’instance. Les anciens lecteurs ne peuvent pas lire
cette enveloppe. Une version inconnue, une troncature ou une enveloppe imbriquée entraîne un refus intégral.
La limite de 64 Mio par fichier de preset reste en vigueur. Les 782 paramètres hôte restent inchangés.
SPEED, SYNC et START ne sont pas automatisables par l’hôte.

### Preuves sur le Mac

| Livraison et rapport | Commit mesuré | Passage conforme | Durée | TR-CPU |
|---|---|---|---:|---:|
| [T1](REFONTE-UI/TRAJETS-T1-RAPPORT.md) | `61546b9c` | [61546b9c-1](TENSOR/PASSAGES-MAC/61546b9c-1/resultats.txt) | 1 271 s | 112/112 |
| [T2](REFONTE-UI/TRAJETS-T2-RAPPORT.md) | `e1ae0fba` | [e1ae0fba-1](TENSOR/PASSAGES-MAC/e1ae0fba-1/resultats.txt) | 1 281 s | 112/112 |
| [T3](REFONTE-UI/TRAJETS-T3-RAPPORT.md) | `447d450e` | [447d450e-1](TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt) | 1 282 s | 112/112 |

Chacun retrouve les 705 verdicts de [29cea2ad-1](TENSOR/PASSAGES-MAC/29cea2ad-1/resultats.txt) par identifiant,
soit 686 PASS et les mêmes 19 FAIL historiques. Le premier refus T2 (`86f3c073-1`, TEL-INV et T2-UI-01)
reste consigné au rapport T2. La scène passe par le processeur pour lire les positions.

Sur T3, les 216 rendus sans trajet et les 188 rendus protégés sont identiques au bit près à T2 et au § 15.
Les 55 446 comparaisons de position donnent un écart maximal de 0,0000000297999 pour une limite de 0,000001.
Les contrôles couvrent 6 528 combinaisons d’état et 34 353 refus. TR-RT n’a détecté aucun appel interdit
sur 22 056 blocs dans le périmètre intercepté. Il ne couvre ni tous les appels système ni les autres fils.

Face au § 15, les hausses maximales T3 au 95e centile sont de 0,170325 point à vide et 0,225000 point
en charge, pour des limites de 1 et 5 points du temps de bloc. Quatre tracés contre zéro donnent
0,224850 et 0,231300 point. Cette dernière mesure isole le mouvement avec MUTE des deux côtés.
Elle ne prédit pas le coût de tous les sons dans Reason.

### Diagnostic dans Reason et réserves

Le relevé SBDT4Probe du 20 décembre vers 16 h 21 confirme un transport valide dès le premier bloc
à l’arrêt (PPQ 0, 120 BPM, 4/4). Sur Init, SYNC ON, START A, le tracé d’OP1 commence près de YOU.
Avant Play, OP1 reste au premier point pendant 6 241 blocs, avec LVL effectif 0,9847 et crête FM OUTPUT 0,9845.
Après Play puis Stop, la boule se fige loin de YOU, avec LVL 0,2273 et crête 0,2081 sur la même note.

**Aucun défaut démontré.** Un départ au bord de la scène peut donner un niveau nul et placer la boule
en coulisses. Les premiers dessins n’ont pas été enregistrés, donc leur niveau exact reste inconnu.
Reason fournissait déjà le repère dans cet essai. La correction T3 reste utile aux hôtes sans position
musicale exploitable au démarrage, pour maintenir l’opérateur au premier point en SYNC ON et START A.
La sonde distincte a été retirée. L’exécutable installé a conservé son empreinte SHA-256
`ec6b78d4d568fb8fed1a4248fbd137676108c0f3208d092c2a24fe6fa1f7cfcd`. Aucun changement du produit après T3.

Parmi les 19 échecs historiques, BL-COST-01 et S-COST-01 restent ouverts. Les médianes de BANK LAB,
SETUP et TOOLS atteignent respectivement 2,92, 2,92 et 4,25 ms sur T3, au-dessus du seuil de 2 ms.
Les autres réserves du § 15 demeurent, dont Ableton Live non certifié (R-27),
les limites de l’export Reason (R-28, § 7) et les écoutes R-29 et R-30 inachevées. Les écarts de Ring Destroyer
acceptés au § 15 restent acquis. La borne de sortie de −0,01 dBFS concerne les échantillons remis par le plugin.
Elle ne couvre ni les crêtes entre échantillons ni le mixage ultérieur de l’hôte.

La dérogation TRAJETS est close. Pour les missions suivantes, `git diff 145c2eef -- source/ plugin/` doit être vide
hors changements autorisés du lot en cours. Toute modification de `source/` exige une autorisation préalable et un
rapport distinct. Toute modification de `plugin/` exige une décision explicite du propriétaire.

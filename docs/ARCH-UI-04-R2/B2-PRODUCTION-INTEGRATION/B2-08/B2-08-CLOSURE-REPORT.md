# B2-08 — Validation finale et clôture de R2-B2 : rapport

Date : 2026-11-29. Périmètre : [B2-00-DOSSIER.md](../B2-00-DOSSIER.md) (B2-08), critères INT-01 à INT-21 et
addendum B2-08 de [B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md) (commit `43800e4`, enregistré avant
mesure). Départ de R2-B2 : `73b633b`. État final mesuré : `43800e4` (code identique à `5cc24fc`, seuls des documents
diffèrent).

## 1. En bref

R2-B2 voulait intégrer dans le vrai plugin le Design System R1 mis au point dans le laboratoire, sans toucher au son.
C'est fait : les six familles de commandes (NEXUS, PLASMA, NEURAL CELL, SYNAPTIC TRACK, HUD, PANIC) sont dessinées par
les mêmes peintres que le laboratoire, au pixel près ; les noms validés sont appliqués ; l'accessibilité et le clavier
sont en place ; les afficheurs disent d'où viennent leurs données et quand elles manquent. Le DSP n'a pas bougé d'un
octet.

Ce n'est **pas** une version publiable : des réserves restent ouvertes (§7), dont deux défauts fonctionnels majeurs
affectés aux lots suivants (PB-02a, PB-02d), la performance sur la machine minimale jamais mesurée (EC-35) et la
recette physique dans Reason non faite.

## 2. Lots

| Lot | Contenu | Verdict |
|---|---|---|
| B2-00 à B2-02 | Audit, arbitrages DB2-01 à DB2-07, ligne de base GC-01, fondation `ui/r2/` | GO (2026-11-28) |
| B2-03 | Six familles intégrées, corrections PB-01e, EC-17, EC-19, EC-01 à EC-03 | GO technique avec réserves |
| B2-04 | Nomenclature P1, P2 / P3, microcopie M-1, couverture CE-B2-09 | GO technique avec réserves |
| B2-05 | Accessibilité (AX-01 703 / 703), clavier, menus, textes du moteur traduits | GO technique avec réserves |
| B2-06 | Télémétrie fidèle, NO DATA explicite, trois états TEL-05, inventaire INV-11 | GO technique avec réserves |
| B2-07 | Campagne finale VM, kit M3, robustesse face au thread audio | Clos avec réserves (DB2-16 : pas de M3) |

## 3. Critères INT (FIN-INT)

Preuves de l'état final : CI de production 100 (`43800e4`, SUCCESS) ; preuves macOS run 31 (`43800e4`, lancé à la main, SUCCESS) (wrapper, captures, GC-01) ;
laboratoire et VIS-01 run 30 (`cd14e35`, interface identique à l'état final hors commentaires) ; campagne GC-01 en cinq
alternances run 30 (`5cc24fc`).

| INT | Objet | Statut | Preuve |
|---|---|---|---|
| INT-01 | DSP FINAL LOCK | **PASS** | `git diff d2d08ac -- source/` vide ; `plugin/` inchangé depuis `73b633b` ; REG-01 et goldens (cœur, CI de production) |
| INT-02 | Design System R1 sans dérive | **PASS** | VIS-01 : 84 cas, 0 DIFFÉRENTE, contrôles identiques ; planches R1 15 / 15 identiques (images entières) |
| INT-03 | Identifiants et contrats | **PASS** | UI04-COV 703 / 703, G-22w, ID-UNIQ ; listes d'identifiants inchangées |
| INT-04 | Interactions et gestes hôte | **PASS** | PB-N1 à N3, PB-J1 à J4, PLAS-Z, EC19-FIX, UI04-KEY, UI04-BIND |
| INT-05 | PB-01 | **PASS** | Reproduction publiée avant correction (EC-14 : PB-01 de base NON REPRODUIT ; EC-20 : PB-01e corrigé) |
| INT-06 | PB-02 | **PASS avec réserve** | PB-02a et PB-02d REPRODUITS, défauts fonctionnels majeurs affectés à R2-C et R2-D (EC-18) |
| INT-07 | Nomenclature R1 | **PASS avec réserves** | P1-APPLY, B204-APPLY, M1-APPLY, LBL-TABLE, Z-NAMES ; EC-27 (10 occurrences sans élément), EC-30 (débords légers) |
| INT-08 | Repères critiques (OD-06) | **PASS avec réserve** | Par équivalence : 26 / 26 repères ≥ 9 px à 75 % dans le laboratoire (R2-B1) et rendu de production identique aux peintres partagés (VIS-01) ; mesure directe dans la disposition de production non faite ; `Z · CROSS LVL` (EC-13) affecté à R2-C |
| INT-09 | Accessibilité | **PASS (automatique)** ; VoiceOver NON EXÉCUTÉ | AX-01, AX-03, AX-MENU, NX-08 ; lecture VoiceOver : recette physique |
| INT-10 | Télémétrie | **PASS** | TEL-INV, TEL-AVAIL, TEL-SRC, TEL-STATES, TEL-PEAK, TEL-CD ; EC-01, EC-02 corrigés |
| INT-11 | PANIC | **PASS (automatique)** ; partie physique NON EXÉCUTÉE | UI04-PANIC, PANIC-CON, PANIC-SAFE, NC-STATES |
| INT-12 | Performances graphiques | **Réserve acceptée** | GC-01 mesuré (seuils DB2-07 avant mesure) ; GS-02, GS-03, GS-05 PASS ; GS-01 ÉCHEC v3 non reproductible ; GS-04, GS-06, GS-07 NON CONCLUANTS (VM) ; DB2-14 ; EC-35 |
| INT-13 | Sauvegarde, restauration, automation | **PASS (automatique)** ; partie physique NON EXÉCUTÉE | UI04-STATE, UI04-AUTO, G-21w, ROB-CONC, UR-01 |
| INT-14 | Tests historiques et nouveaux | **PASS** | Barrière PASS (seul échec AUT-02, connu) ; `known_failures.txt` inchangé ; `expected_results.txt` : 62 ajouts, aucun retrait |
| INT-15 | CI de production verte | **PASS** | `arch-g4.yml` sur `43800e4` |
| INT-16 | Périmètre | **PASS** | §5 |
| INT-17 | Preuves et documentation | **PASS** | Rapports des lots, registres, dossiers PB, GC01, VIS, CAPTURES ; SHA distant vérifié à la clôture |
| INT-18 | Réserves de recette physique | **PASS** (réserves conservées) | Recette Reason 14 et VoiceOver NON EXÉCUTÉES, déclarées ; VM ≠ machine physique |
| INT-19 | Zooms et redimensionnement | **PASS** | UI04-CLIP, HUD-CTX (3 zooms), NX-CC (zooms), RS-01 |
| INT-20 | Laboratoire opérationnel | **PASS** | Laboratoire run 30 SUCCESS ; planches 15 / 15 ; VIS-01 |
| INT-21 | Undo / Redo, instances multiples | **PASS** | UI04-UNDO, UI04-MULTI, RS-01 |

Aucun critère en ÉCHEC sans décision du propriétaire : l'ÉCHEC v3 de GS-01 relève de la réserve INT-12 (DB2-12,
DB2-14, DB2-16).

## 4. Non-régression (FIN-NR)

| Contrôle | Résultat |
|---|---|
| CI de production 100 (`43800e4`) | **SUCCESS** : build ; cœur 184 critères (échecs connus seulement) ; cœur sous RealtimeSanitizer G-18rt PASS (contrôle négatif PASS) ; wrapper 119 critères ; hôte PASS ; pluginval v1.0.4 rigueur 10 avec tests d'interface PASS ; paquets ; barrière PASS |
| Preuves macOS run 31 | Barrière PASS : 119 critères, seul échec AUT-02 (connu, documenté) |
| `tests/known_failures.txt` | Inchangé depuis `73b633b` |
| `tests/expected_results.txt` | 62 critères ajoutés, aucun retiré |
| GC-01 run 31 (deux alternances) | GS-02, GS-03, GS-05 PASS ; GS-04, GS-07 NON CONCLUANTS ; GS-01 ÉCHEC sur ENG-8 (75, 100, 150 %), dépassement reproductible dans ce run : vue couverte par la réserve DB2-14 (clause A-1), aucun dépassement reproductible ailleurs ; **GS-06 ÉCHEC** sur le glisser d'un NEXUS (×1,69 ; 1,97 ms contre 1,16 ms) : voir EC-36 |

**EC-36 (nouveau).** Dans ce run très peu dispersé, le traitement et le rendu d'un glisser de NEXUS sont 1,7 fois plus
lents qu'en 0.4.1, aux deux passages. Le temps absolu reste minuscule (2 ms, pour un objectif de 16,7 ms), mais le seuil
GS-06 est relatif (×1,5). La campagne en cinq alternances du run 30 donnait ×1,30, NON CONCLUANT, et l'historique varie
de ×0,90 à ×2,24 (runs 24 à 31). Un run à deux alternances ne suffit pas à conclure au sens de CE-B2-10 (cinq passages
de chaque côté) : une campagne ciblée a été faite (run 32, `3c8c9ae`, cinq alternances).

**Campagne ciblée (run 32).** GS-06 : **NON CONCLUANT**, aucun dépassement reproductible sur les 5 séries ; glisser d'un
NEXUS ×1,11 en médiane (référence 1,15 à 3,39 ms, courant 1,97 à 2,33 ms). GS-01 : NON CONCLUANT, aucun dépassement
reproductible sur 42 séries (ENG-8@100 ×1,60, garanti ×1,05). EC-36 n'est pas confirmé : il ne demande pas d'arbitrage
(clause A-1). Vigilance conservée : sur machine calme, le courant se tient vers 2 ms quand la référence descend à 1,2 ms ;
l'écart absolu reste négligeable devant l'objectif de 16,7 ms. Données :
[GC01/macos/run32-3c8c9ae](../GC01/macos/run32-3c8c9ae).

## 5. Périmètre (FIN-SCOPE, INT-16)

79 fichiers hors documentation modifiés depuis `73b633b` : liste complète
[B2-08-MODIFIED-FILES.csv](B2-08-MODIFIED-FILES.csv). Répartition : `ui/` (interface de production), `tests/wrapper/`,
`tests/perf/` et `tests/support/` (tests), `tools/` (outils de mesure et de génération), `lab/` (laboratoire),
`cmake/Plugin.cmake` (sources de l'interface et des tests), workflows `component-lab.yml` et `r2b2-evidence.yml`.
**Aucun** fichier de `source/`, `plugin/`, `tests/core/`, des listes d'identifiants, de `tests/known_failures.txt`, de
`packaging/`, de `manual/`, ni des workflows `arch-g4.yml` et `arch-g3.yml`. Documentation : seulement sous
`docs/ARCH-UI-04-R2/`, plus le tracker et `PROJECT-GOVERNANCE.md`.

## 6. Captures de production (FIN-CAP)

Run 31 (`43800e4`) : 28 captures du MainEditor réel, rendu hors écran sous macOS 15 (VM), dans
[CAPTURES/macos/run31-43800e4](../CAPTURES/macos/run31-43800e4) : PERFORMANCE, SOUND DESIGN (processus, modulation),
ENGINEERING (réseaux FM et CROSS, matrice, banques, laboratoire de banque, randomisation, MIDI Learn, presets et état,
captures, diagnostics, accord des voix). Les mesures y sont courantes (un bloc audio traité avant chaque capture).

## 7. Réserves ouvertes (FIN-RES)

| Réserve | Objet | Affectation |
|---|---|---|
| **EC-18** (PB-02a, PB-02d) | Défauts fonctionnels majeurs : destruction de l'éditeur pendant un glisser du Core ou d'une poignée d'enveloppe | R2-C (Core), R2-D (enveloppe) ; **obligatoires avant la pré-BETA** |
| **EC-35** | Machine minimale (M3 de base, DB2-01) jamais mesurée ; GS-01-ABS, GS-02 et GS-06 absolus sans mesure physique | Avant toute distribution : mesure, ou révision du minimum annoncé |
| INT-12 | GS-01 ÉCHEC v3 non reproductible ; GS-04, GS-06, GS-07 NON CONCLUANTS sur VM | Avant toute distribution (mesure physique) |
| EC-26 (DB2-14) | Cadre 0.4.1 plat sur ENG-0, ENG-3, ENG-8 ; réserve GS-01 sur ces vues | R2-E |
| Recette physique | Reason 14 (CPU, fluidité, Retina, PANIC, sauvegarde), VoiceOver ([liste](../B2-07/B2-07-RECETTE-PHYSIQUE.md)) | Avant toute distribution ; faisable sur le Mac Studio du propriétaire |
| EC-21, EC-23, EC-25, EC-27, EC-30 | Couverture R1 incomplète (indicateur MIDI Learn S, NEURAL CELL et ActionCell, crête de la barre, occurrences sans élément, débords légers) | R2-C (barre), R2-E (ENGINEERING, Inspector) ; registre CE-B2-09 §7 |
| EC-13 | `Z · CROSS LVL` : marge géométrique dans le Core | R2-C |
| EC-31 | Éditeurs au pointeur seul (courbe à points, dessin de banque) sans équivalent clavier | R2-D, R2-E |
| INT-08 | Repères critiques mesurés par équivalence, pas dans la disposition de production | R2-C (disposition PERFORMANCE) |
| PERF-ROB | Rappels asynchrones : audit seulement | Prochain lot qui touche l'éditeur |
| EC-06 | `DiagnosticEditor` compilé mais jamais créé | Hors périmètre, documenté |
| EC-36 | Glisser d'un NEXUS : ×1,69 dans un run, non confirmé en campagne (×1,11) ; 2 ms | Vigilance ; mesure physique avant distribution |

## 8. Version (FIN-VER, DB2-04)

DB2-04 = A : 0.4.1 conservée pendant l'intégration ; le passage à 0.5.0 (OD-17 = A : « première livraison intégrée
R2-B : 0.5.0 ») a été préparé, puis **autorisé par le propriétaire le 2026-11-29 (10 h 48) et appliqué** au commit
`f4bd475` (deux lignes : `CMakeLists.txt` et `arch-g4.yml`). CI de production 105 SUCCESS : paquet `v0.5.0-b105` construit et vérifié (non publié), découverte VST3 G-20a, pluginval rigueur 10, barrière PASS.

| Fichier | Changement | Effet |
|---|---|---|
| `CMakeLists.txt` | `project(SUBDESTRUCKT VERSION 0.4.1 …)` → `0.5.0` | Version du bundle, `SUBDESTRUCKT_BUILD_ID` (affiché dans Diagnostics), `BuildInfo.h` |
| `.github/workflows/arch-g4.yml` | `VERSION: "0.4.1"` → `"0.5.0"` | Contrôles du paquet (`CFBundleShortVersionString`, clé de build) ; fichier normalement interdit, levé ici par DB2-04 à la clôture |
| `packaging/` | Aucun changement : la version est injectée à la construction (`@VERSION@`) | — |
| `manual/versions.json` | Entrée 0.5.0 à ajouter quand une livraison est construite | Hors périmètre R2-B2 (`manual/` interdit) ; à décider avec la livraison |
| `source/core/StateCodec.h` | Aucun changement (`kStateVersion = 4`) : le format d'état n'a pas changé | Presets et projets 0.4.1 relus à l'identique |

Rien de tout cela n'est une release : aucun tag, aucun paquet publié, aucun merge vers `main`.

## 9. Verdict (2026-11-29, 10 h 48, « go » du propriétaire)

**R2-B2 clos : GO technique avec réserves.** Le propriétaire accepte les réserves du §7, en particulier EC-18 (à corriger
avant la pré-BETA), EC-35 et la recette physique (avant toute distribution), et autorise le passage à 0.5.0 (§8). La
campagne ciblée (run 32) ne confirme pas EC-36 : aucun nouvel arbitrage.

Ce verdict n'est ni une validation artistique, ni une certification des performances, ni une autorisation de release.

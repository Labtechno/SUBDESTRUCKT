# Passation — Claude, phase 3 de la remise en ordre (13 décembre 2026, midi)

Complète `PASSATION-CLAUDE-2026-12-13.md` (rôle, règles du propriétaire, façon de communiquer : inchangés, voir aussi
`AGENTS.md`). À lire avant de reprendre la phase 3.

## État

- Phases 1 et 2 terminées ([phase 1](REMISE-EN-ORDRE-PHASE-1.md), [phase 2](REMISE-EN-ORDRE-PHASE-2.md)). Codex est
  écarté : « Abandonne codex reprend tout toi même . » Claude conduit la phase 3, **groupe par groupe**, un envoi vérifié
  par la CI par groupe (décisions datées dans `DA-CYBERNETIC-DAY/DECISIONS.md`).
- Le plantage de la suite wrapper est réglé : sur macOS, la suite rapporte ses 349 critères. La construction principale
  (ARCH-G4) va de nouveau jusqu'à la barrière des résultats ; elle y échoue sur les critères restants.
- Suivi détaillé, groupe par groupe : [REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md). Retraits partiels :
  [REMISE-EN-ORDRE-RETIRED-CRITERIA.csv](REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).
- Groupes traités et confirmés sur macOS (barrière d'ARCH-G4) : R2-O (19 sur 24), R2-D, R2-M, R2-T (3 sur 5), DAY-RINGS
  (n° 404, n° 409), R2F03a (FA-COLS, FB-COLS : n° 410), R2E avec RT-MENU-01 (6 : n° 411), UI04 (4 : n° 412). Au passage
  n° 412 : **75 échecs restants sur 115, aucun nouveau**. Envoyés ensuite (13 décembre, après-midi) : R2-S (`3d1420d`,
  n° 413 : S-TAB-01, S-PAINT-01, S-KEY-01 avec correction de `ui/EngineeringView.cpp`), bancs dynamiques (`3a7aafc`,
  n° 414 : 17 critères de GestureTests.cpp) ; prêts ou envoyés selon l'avancement : R2-C (BAR-01, MOUNT-REL avec
  correction de `ui/MainEditor.cpp`), B205 (AX-03), petits groupes (BL-GRID-01, RP-GEST-01, TEL-INV, ROB-ASYNC en
  partie). Vérifier avec `git log origin/feature/arch-g4-full-development` ce qui a été versé.
- **Huit choix posés au propriétaire le 13 décembre** (messages de 13 h et 13 h 50, heure de Paris), sans réponse au
  moment de cette passation : 1. tests de l'ancien ENGINEERING › MODULATION (FC, FD, ENG-EMPTY, EC31-ROUTE, UI04-OPS,
  ROB-ASYNC, RI-INSP-04, une part de S-SAME-01) ; 2. défilement de FM NETWORK et CROSS NETWORK sous 1440 × 900 (ENG-VS) ;
  3. petite vue réseau FM (RI-NET-01 à 03, TEL-SRC) ; 4. taille de PRISM et CARRIER (RT-SIZE-01) ; 5. message « State v6
  migrated and loaded » (MO3-MSG-01, plugin/, phase 4) ; 6. TOOLS à 1440 × 900 (S-FIT-01, ENG-VS) ; 7. rouge et barre
  rapide du SIGNAL FLOW (RI-HOLD-02, RI-HOLD-05, RG-FLOW) ; 8. textes français dans l'interface (MICRO-COLON,
  ENG-TEXT). Options et recommandations : `REMISE-EN-ORDRE-CI.md`, section « À arbitrer ». Recopier chaque réponse,
  mot pour mot et datée, dans `DECISIONS.md` avant d'agir. La question MO-RING-GAP-01 reste à poser, avec des captures.
- Sans arbitrage, à faire ensuite : famille des coûts de dessin (S-COST-01, BL-COST-01, MX-COST-01 : mise en cache des
  plaques peintes, sans changer l'aspect) ; famille des textes coupés (UI04-CLIP, TRK-G, BAR-R1 : correction de mise en
  page à montrer par des captures) ; HUD-CTX, COV-R1, B204-APPLY, M1-APPLY, RP-TXT-01, MX-SYNC-01, MX-LAY-01. Proposer
  aussi de remettre DAY-RINGS dans la suite principale (la consigne de la phase 1 l'inscrivait à l'inventaire ; son banc
  ciblé, comme ceux des potards OFF ou du panneau FM, n'est lancé par aucun workflow).

## Lire la CI

- Selon la session, `gh api` (REST) fonctionne ou non. Quand il fonctionne (13 décembre après-midi) :
  `gh api "repos/Labtechno/subdestruckt/actions/runs?branch=feature/arch-g4-full-development&per_page=10"` donne l'état des
  passages, et `gh api repos/Labtechno/subdestruckt/actions/jobs/<id>/logs` le journal complet (barrière comprise).
  Sinon, l'état se lit dans le navigateur intégré (page Actions publique) ; les journaux exigent une connexion GitHub.
- Le workflow R2-B2 verse ses résultats dans le dépôt (commit du robot) :
  `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run<N>-<sha>/barrier.txt` et `wrapper-results.txt`. C'est la
  source la plus complète des échecs macOS, lisible sans connexion. Penser à `git pull --rebase` avant chaque envoi.
- Accès en écriture : `add_repo` (owner `Labtechno`, repo `SUBDESTRUCKT`, access `push`) puis clone dans
  `/home/claude/subdestruckt`. Procédure d'envoi inchangée (message par fichier, contrôle du marqueur de saut de CI,
  `pull --rebase`, `push.negotiate`, vérification du passage sur le SHA de tête).

## Banc Linux

- Paquets : `libasound2-dev libxrandr-dev libxinerama-dev libxcursor-dev libxcomposite-dev libgl1-mesa-dev libxi-dev
  libegl-dev libgles-dev libglu1-mesa-dev libjack-jackd2-dev` (plus freetype, fontconfig, X11 déjà présents).
- JUCE 9.0.6, commit `654bdbc7a9db0dae90849b44abe91f339e9f0768` ; configuration CMake Ninja `RelWithDebInfo` avec
  `-DSUBDESTRUCKT_JUCE_DIR=...` ; cible `subdestruckt_wrapper_tests` en `-j 2`, environ 25 minutes la première fois.
- La suite complète s'arrête tôt sous xvfb (erreur X11 `BadWindow` dans `testGestureReproduction` puis dans les bancs
  NEXUS R1 de B2-03). Méthode retenue : un point d'entrée **local, jamais versé** dans `main()` de
  `tests/wrapper/WrapperTests.cpp`, qui lance un groupe de fonctions de test (variable `SBD_LOCAL_ONE`, liste de noms de
  fonctions séparés par des virgules). Ce point d'entrée local installe aussi un gestionnaire d'erreurs X11 non fatal
  (`XSetErrorHandler` par `dlopen`) : les reproductions de `GestureTests.cpp` tournent alors sous xvfb et reproduisent
  les échecs de macOS. Garde-fous locaux, non versés : `.git/hooks/pre-commit` (refuse `SBD_LOCAL_ONE`, `source/`,
  `plugin/`, `known_failures`) et `.git/hooks/commit-msg` (refuse le marqueur de saut de CI). Les étapes ciblées de la
  CI (`SBD_DAY_WORKFLOW_TEST`, `SBD_RANDOM_TOOLS_TEST`) tournent normalement ; les autres bancs ciblés
  (`SBD_DAY_MOD_RINGS_TEST`, `SBD_OFF_KNOB_LOCK_TEST`, `SBD_FM_INTERACTION_TEST`, etc.) ne sont lancés par aucun
  workflow : à signaler dans le rapport de phase.

## Causes communes trouvées

1. **Six pages de SOUND DESIGN** (décision du 2026-12-07) : WAVETABLE, FM, CROSS, PROCESS, MODULATION, MATRIX. Les bancs
   visaient les pages par leur ancien rang (ENGINES, CROSS, PROCESS, MODULATION, MATRIX). Remède :
   `sbd::testsupport::soundTab(m, "NOM")` (`tests/wrapper/SoundTabs.h`).
2. **Potards OFF verrouillés** (décision du 2026-12-08) : avec la table Saw par défaut, WT X et WT Y sont OFF. Remède :
   table `factory:harmonic` (X et Y disponibles) ou `factory:basic` (X seul), ou vérifier qu'un potard OFF ne répond pas.
   Après un geste sans effet, un `undo()` inconditionnel défait une autre étape : n'annuler que si quelque chose a changé.
3. **Poignées de MODULATION retirées** (décision du 2026-12-07) : seules les poignées Y2 de PROCESS restent.
4. **Peintre CYBERNETIC DAY** : dispositions propres (`day::workflowNexusAreas`) ; ne pas supposer la géométrie R2.

## Groupes restants

Voir le tableau de départ et les sections « Restent à établir » et « À arbitrer » de
[REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md), tenus à jour à chaque envoi.

Recette Playwright (site GitHub Pages absent) : phase 5, pas la phase 3.

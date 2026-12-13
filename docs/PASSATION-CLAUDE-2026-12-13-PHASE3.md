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
- Groupes traités et confirmés sur macOS (ARCH-G4 n° 404 et n° 409, R2-B2 n° 197 : 87 échecs restants sur 115, aucun
  nouveau) : R2-O (19 sur 24), R2-D, R2-M, R2-T (3 sur 5), DAY-RINGS. Groupes suivants : voir le suivi détaillé et la
  section « À arbitrer par le propriétaire » de [REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md). À arbitrer aussi :
  MO-RING-GAP-01 (aspect des potards DAY à plusieurs anneaux) et MO3-MSG-01 (message « State v6 migrated and loaded »
  depuis le format v7 du 2026-12-09, lié à `plugin/` et au verrou du DSP, phase 4).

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

## Groupes restants (échecs macOS au passage R2-B2 n° 193)

R2F03aTests (18, NEURAL et TABLE), R2ETests (8, ENGINEERING), Ui04Tests (6), R2STests (6), R2ITests (6 ; RI-NET-01 à 03 visent
`NetworkView`, qui n'est plus montrée par aucune page de production depuis le panneau FM validé le 2026-12-07 :
reprendre la vue isolée comme les bancs O-3, ou retirer avec remplacement par les critères du panneau FM, à soumettre
au propriétaire), GestureTests.cpp (18 : bancs dynamiques ENV-11, PB-N1, PB-N2, RS-01, SD-FOCUS, SD-RESIZE ;
reproductions PB-01a, PB-01d, PB-01e, PB-01f, PB-01m, PB-02a à PB-02e ; CORE-11, TRK-G), R2TTests (RT-MENU-01 : aucune commande continue montrée dans ENGINEERING, à établir avec le groupe ENGINEERING ;
RT-SIZE-01 : PRISM et CARRIER à 240 px pour 232 ± 2 attendus depuis la demande du 2026-12-05, disposition DA-05),
R2CTests (3),
B205Tests (3), R2RTests, R2PTests, B206Tests, B204Tests (2 chacun), R2GTests, R2FTests, HudTests,
CoverageTests (1 chacun), et dans R2OTests : MX-SYNC-01, MX-LAY-01, MX-COST-01, MO-RING-GAP-01, MO3-MSG-01.

Recette Playwright (site GitHub Pages absent) : phase 5, pas la phase 3.

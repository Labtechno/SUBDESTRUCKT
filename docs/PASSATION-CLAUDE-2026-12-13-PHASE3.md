# Passation — Claude, phase 3 de la remise en ordre (13 décembre 2026, après-midi)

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
- Groupes traités et confirmés sur macOS (barrière d'ARCH-G4) : R2-O (19 sur 24), R2-D, R2-M, R2-T, DAY-RINGS (n° 404,
  n° 409), FA-COLS et FB-COLS (n° 410), R2-E avec RT-MENU-01 (n° 411), UI04 (n° 412), R2-S (n° 413), bancs dynamiques
  (n° 414), R2-C (n° 415), B205 (n° 416) : **52 échecs restants sur 115 au n° 416, aucun nouveau**. BL-FLUID-01 est
  intermittent (n° 411 et 413) : arrêts de l'interface pendant APPLY au-dessus de 50 ms certaines fois.
- Envoyés ensuite, un passage chacun (vérifier leur barrière) : petits groupes (n° 417), décisions et choix 2, 4 et 6
  (n° 418) ; prêts localement, à envoyer dans cet ordre : choix 3 (avec la nouvelle étape FM-INTERACTIONS d'ARCH-G4),
  puis S-SAME-01, COV-R1 et la partie commune du choix 1 (ENG-EMPTY, RI-INSP-04, UI04-OPS).
- **Choix du propriétaire du 13 décembre à 14 h 23** et **précision de 14 h 26** (« Relis j ai demandé de ne pas passer
  de temps sur l interface ») : recopiés dans `DECISIONS.md`. La phase 3 se limite aux tests ; les choix 7 (SIGNAL FLOW)
  et 8 (textes en anglais) ne sont pas engagés, comme les autres échecs qui demandent une modification de l'interface
  (liste dans `REMISE-EN-ORDRE-CI.md`, section « En attente des demandes du propriétaire sur l'interface »).
  MO3-MSG-01 attend la phase 4 (choix 5).
- **Question n° 9 sans réponse** (posée vers 15 h, heure de Paris) : retirer maintenant FC-*, FD-ACT, FD-STATES-MOD,
  FD-REACH-MOD, FD-CREATE-MOD, EC31-ROUTE et le menu de courbe de ROB-ASYNC (A, recommandé), ou les réécrire sur MATRIX
  (B, plusieurs heures). Les questions sont dans un questionnaire à cocher publié pour le propriétaire (page « Choix de la
  phase 3 ») ; ses réponses sont dans la base de cette page, collection `reponses`, un document par question (`q1` à
  `q9`), lues avec l'outil des données d'artefact. Recopier la réponse mot pour mot et datée dans `DECISIONS.md` avant
  d'agir. Correspondance test par test avec MATRIX (étude du 13 décembre) : voir la ligne n° 1 du tableau des choix dans
  `REMISE-EN-ORDRE-CI.md`.
- Fin de phase 3 : rapport court dans `docs/`, envoi vérifié par la CI, puis question au propriétaire ; ne pas commencer
  la phase 4 sans son accord.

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

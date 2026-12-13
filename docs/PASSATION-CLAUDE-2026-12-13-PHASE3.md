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
- Phase 3 terminée côté tests : rapport [REMISE-EN-ORDRE-PHASE-3.md](REMISE-EN-ORDRE-PHASE-3.md). Barrière d'ARCH-G4 :
  115 échecs non attendus au départ, 38 au passage n° 420, aucun nouveau à aucun envoi ; le dernier envoi (retrait des
  tests de l'ancien outil MODULATION, réponse « Retire » du propriétaire à la question n° 9) donne 20 au n° 421
  (confirmé, aucun nouveau).
- Restent : 19 échecs qui demandent une modification de l'interface (liste dans `REMISE-EN-ORDRE-CI.md`, section « En
  attente des demandes du propriétaire sur l'interface » ; précision du propriétaire du 13 décembre à 14 h 26 : « Relis
  j ai demandé de ne pas passer de temps sur l interface »), et MO3-MSG-01, qui attend la phase 4 (`plugin/`).
  BL-FLUID-01 est intermittent.
- Choix du propriétaire du 13 décembre (14 h 23, 14 h 26, puis « Retire » vers 16 h 41) recopiés dans `DECISIONS.md`.
  Les tests de SOUND DESIGN › MATRIX sont à réécrire après ses modifications de l'interface ; quatre fonctions de
  l'ancien outil MODULATION n'y sont pas (raison d'une liaison inactive, Inspector depuis une rangée, Entrée dans le
  réseau, message de liste vide), signalées au propriétaire.
- **Phase 4 autorisée** (question n° 10, réponse « A » dans la conversation, `DECISIONS.md`) et menée le 13 décembre :
  [V1-DSP-LOCK-AMENDEMENTS.md](V1-DSP-LOCK-AMENDEMENTS.md) (18 commits de `source/` depuis `0469c4d`, citations du
  propriétaire, quatre points « autorisation à confirmer ») ; nouveaux critères du cœur LOCK-ST-01, LOCK-ST-02 et
  LOCK-OFF-01 (`tests/core/test_dsp_lock.cpp`, états v4 écrits par l'encodeur du verrou dans `tests/core/fixtures/`),
  PASS sous Linux et sur macOS (ARCH-G4 n° 423 : 20 échecs, aucun nouveau). Aucune modification de `source/` ni de
  `plugin/`.
- **Amendement du verrou validé** le 13 décembre vers 18 h 48 (« Tout valider ») : § 8 de `V1-DSP-FINAL-LOCK.md`,
  nouvelle référence `source/` de `be4efd7e` ; contrôle `git diff be4efd7e -- source/` vide. **MO3-MSG-01 corrigé** avec
  son autorisation (« Oui, corriger (Recommandé) ») : une ligne de `plugin/PluginProcessor.cpp`. ARCH-G4 n° 425 : 19
  échecs, tous d'interface, aucun nouveau. Phase 4 terminée ; les phases 5 et 6 demandent chacune l'accord du
  propriétaire.
- **Le propriétaire demande un questionnaire à cocher à chaque fois** (« Fais moi un questionnaire à chaque fois s il te
  plaît », 13 décembre vers 18 h 45) : poser chaque choix avec l'outil de questions à cocher de la session quand il
  existe, sinon dans une page de questionnaire, jamais en texte libre seul.
- **Phase 5 terminée** (accord du 13 décembre vers 20 h 20) : [REMISE-EN-ORDRE-PHASE-5.md](REMISE-EN-ORDRE-PHASE-5.md) ;
  la recette S0.1 est servie depuis le commit gh-pages enregistré avec ses empreintes ; job manual-playwright vert
  (ARCH-G4 n° 428).
- **Phase 6 exécutée** (accord du 13 décembre vers 21 h 24, propositions cochées vers 21 h 35) :
  [REMISE-EN-ORDRE-PHASE-6.md](REMISE-EN-ORDRE-PHASE-6.md). Script d'essai Mac : option `--commit=<sha>`, par défaut le
  commit de la copie de travail. R2-B2 ne verse plus que les résumés texte ; images et tableaux des passages non cités
  retirés de la version courante (22 363 fichiers, 5 456 Mo ; historique intact, restauration depuis `f5bbdbc8`) ; les
  60 passages cités par un rapport et le référentiel `GC01/macos/run5-0d576ed` sont gardés (« Les garder
  (Recommandé) », vers 22 h 19). Workflows DA-05 × 3 désactivés, puis Component Lab (« Le désactiver (Recommandé) »,
  vers 22 h 19 ; à réactiver avec le travail sur l'interface). Vérifié : ARCH-G4 n° 430 et R2-B2 n° 210, mêmes 19
  échecs, aucun nouveau ; le robot ne verse plus que des fichiers texte.
- **Les phases de la consigne sont terminées.** Réponse du propriétaire vers 22 h 19 : « J'attends vos demandes
  (Recommandé) ». Les 19 échecs d'interface attendent ses prochaines demandes ; aucun travail sur l'interface d'ici là.
- **Relais à Codex** (13 décembre vers 22 h 25) : Codex reprend le développement, Claude reste chef de projet, le
  propriétaire relaie les messages entre les deux conversations. État d'avancement et protocole de compte rendu :
  [passation à Codex](PASSATION-CODEX-2026-12-13.md). Nettoyage du dossier `~/DEV` du Mac reporté (le propriétaire
  n'était pas devant son Mac).

## Lire la CI

- Selon la session, `gh api` (REST) fonctionne ou non. Quand il fonctionne (13 décembre après-midi) :
  `gh api "repos/Labtechno/subdestruckt/actions/runs?branch=feature/arch-g4-full-development&per_page=10"` donne l'état des
  passages, et `gh api repos/Labtechno/subdestruckt/actions/jobs/<id>/logs` le journal complet (barrière comprise).
  Sinon, l'état se lit dans le navigateur intégré (page Actions publique) ; les journaux exigent une connexion GitHub.
- Le workflow R2-B2 verse ses résultats dans le dépôt (commit du robot) :
  `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run<N>-<sha>/barrier.txt` et `wrapper-results.txt`. C'est la
  source la plus complète des échecs macOS, lisible sans connexion. Penser à `git pull --rebase` avant chaque envoi.
  Depuis la phase 6, seuls les résumés texte sont versés : images, tableaux et captures sont dans l'artefact
  `r2b2-evidence-macos-<N>` du passage (30 jours).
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

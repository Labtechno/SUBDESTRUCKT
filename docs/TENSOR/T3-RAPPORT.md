# TENSOR T3 · Projet, composition et historique

**15 décembre 2026 · Branche `feature/arch-g4-full-development` · Envoi documentaire 5/5**

**20 critères T3 sur 20 réussis sur le [dernier commit de code](https://github.com/Labtechno/SUBDESTRUCKT/commit/1d6adf528385448c17c3fa8f3824dd73abd5c7ce).** T2 atteint 21/21, T1 atteint 36/36 et les trois contrôles du verrou passent. Les deux CI restent rouges sur les 19 échecs d’interface connus. Aucun critère retiré, aucune nouvelle exception et aucun seuil assoupli. Le premier échec CPU du n° 455 et le premier échec local de T3-HOST-01 restent au bilan.

Le morceau conserve les seize mémoires et le prochain tirage. Un changement de son laisse la séquence en place. Une action TENSOR laisse le son, sa banque et l’état modifié du preset intacts. Un seul historique permet d’annuler les actions des deux domaines dans l’ordre inverse. Les commandes de l’instance sont prêtes pour les futurs gestes. L’interface visible reste celle de T2.

La référence en vigueur reste `b1042494`. Le [projet d’amendement](#projet-damendement-du-verrou) est soumis au propriétaire. Aucune modification du verrou dans ces cinq envois.

## Périmètre et chronologie

[Plan approuvé à a793d8e](https://github.com/Labtechno/SUBDESTRUCKT/blob/a793d8e56a588a97bed4325e8d238acee46c1e18/docs/TENSOR/T3-PLAN.md) · [Consigne de phase 2](CONSIGNE-CODEX-T3.md) · [Cadrage](CADRAGE-2026-12-14.md) · [Décisions du 14 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Déclarations des bancs](../REMISE-EN-ORDRE-CI.md).

En heures de Paris, le propriétaire a autorisé la réalisation le 14 décembre vers 19 h 23, la seule nouvelle mesure CPU vers 22 h 39 (réponse lue vers 22 h 41) et les corrections ci-dessous vers 23 h 37. Les décisions incluent S14 à S17, le préfixe anglais « TENSOR » des 46 noms hôte, les textes d’aide du § 8 sans ce préfixe, sept automatisations et un historique commun. Les identifiants stables et les numéros VST3 suivent la table du plan.

| Envoi | Contenu et commit distant | ARCH-G4 | R2-B2 | Critères T3 exigés |
|---|---|---|---|---|
| 1 | [1ed1fb3e](https://github.com/Labtechno/SUBDESTRUCKT/commit/1ed1fb3e1970eb36d40c166fed1baac951cbf5bf) · deux références, générateur et garde du préfixe | [454.2](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49360852837/job/151929735336) · 19 | Non déclenché | 1/1 |
| 2 | [a2727f55](https://github.com/Labtechno/SUBDESTRUCKT/commit/a2727f55137b3ce21a0415917d2139cba18fb940) · modèle et lecture des seize mémoires | [455.4](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/job/152001826078) · 20, dont T2-CPU-01, puis [455.5](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/job/152046701397) · 19 | [215](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251160/job/152001874104) · 19 | 8/8 |
| 3 | [eef2e431](https://github.com/Labtechno/SUBDESTRUCKT/commit/eef2e43117e0c2b16fdc38262f29e2327e408ae0) · registre, projet et isolation du son | [459.2](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49413229381/job/152104442338) · 19 | [216.2](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49413229369/job/152104494623) · 19 | 17/17 |
| 4 | [1d6adf52](https://github.com/Labtechno/SUBDESTRUCKT/commit/1d6adf528385448c17c3fa8f3824dd73abd5c7ce) · actions et historique | [460](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49422820605/job/152127382849) · 19 | [217](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49422820640/job/152127381303) · 19 | 20/20 |
| 5 | Le présent rapport et son projet d’amendement, documentation seule | Verdict du commit communiqué au propriétaire après publication | Hors chemins de déclenchement de ce document | 20 requis |

Les nombres des colonnes CI comptent les échecs non attendus par la barrière. Les verdicts ont été contrôlés avant chaque envoi suivant. Des tâches macOS des n° 454, 455, 215, 459 et 216 ont été annulées avant toute étape, sans résultat de test. Seules les tâches manquantes ont été redemandées. Les n° 456, 457 et 458 du journal de décisions ont été annulés volontairement et laissés en l’état. Le n° 455.5 est la seule répétition d’une **mesure** du n° 455, à code, tests et seuils identiques.

## Corrections autorisées après la première exécution locale

### Réattaque après Reset

Dans `tests/wrapper/TensorProjectTests.cpp`, l’ancienne ligne 166 du brouillon exigeait la note 54 après le lot de Reset et un appel supplémentaire de 64 échantillons. Ce second appel ne couvrait encore que les indices 64 à 127. La condition échouait. Le compteur du banc avait enregistré deux échecs pour cette seule cause, l’assertion puis le verdict du critère.

```cpp
TK_CHECK(Access::held(a.e, 54, true));
```

Le [séquenceur figé](../../source/tensor/Sequencer.h#L256) exige deux lots à Gate fermé après la libération d’une note tenue. Le [témoin natif H1-F02](../../tests/tensor/test_h1.cpp#L94) prévoit le même délai. Dans le [test livré](../../tests/wrapper/TensorProjectTests.cpp#L174), le compteur est lu avant Reset. Le contrôle porte sur l’absence de note, le Gate et le nombre d’attaques à chaque frontière. Une seule nouvelle attaque est admise dès l’échantillon 128.

```cpp
  const auto attacks = Access::retriggers(a.e);
  p.requestTensorReset();
  a.process(64);
  TK_CHECK(bridge.sequencer().resyncState == tensor::ResyncState::Idle && !Access::gate(a.e) &&
           !Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks);
  a.process(64);
  TK_CHECK(!Access::gate(a.e) && !Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks);
  a.process(1);  // échantillon 128, après deux lots à Gate fermé (T1, H1-F02)
  TK_CHECK(Access::held(a.e, 54, true) && Access::gate(a.e) && Access::retriggers(a.e) == attacks + 1);
  a.process(63);
  TK_CHECK(Access::held(a.e, 54, true) && Access::retriggers(a.e) == attacks + 1);
```

Seul le contrôle temporel de ce scénario a changé. Aucun changement de `source/tensor/`, du délai, du seuil ni de l’exigence musicale. T3-HOST-01 passe localement puis dans les deux CI des envois 3 et 4.

### Annulation et notifications

1. **Fil d’exécution.** Le brouillon de `GestureListener::parameterGestureChanged` consultait `applyingHistory_` et `restoringFromHost_` avant d’écarter un geste reçu hors du fil de messages. Le [garde de fil](../../plugin/PluginProcessor.cpp#L566) précède désormais toute lecture de ces indicateurs. Dans `tensor_project_host::history`, un geste JUCE complet fixe WT Level à 0,25 sur un fil secondaire. On observe une écriture, aucun signal de modification de projet et aucune entrée. Le même geste à 0,75 sur le fil de messages crée exactement une entrée et un signal. Ce contrôle fonctionnel est complété par la lecture de l’ordre des accès. RTSan porte sur le traitement audio.
2. **Valeur déjà rétablie par l’hôte.** Une transaction TENSOR neutre est refusée à la création. Pendant Undo ou Redo, ce même refus ramenait le curseur à sa position de départ et pouvait bloquer l’accès au geste précédent. [`applyHistory`](../../plugin/PluginProcessor.cpp#L720) compare désormais la projection voulue à la projection courante après conservation des automations étrangères. Si elles sont égales, seul le curseur se déplace d’une entrée. Un vrai refus remet le curseur à sa place. L’essai passe Rate de 3 à 5 après le geste sonore. L’hôte remet 3 avant Undo, puis 5 avant Redo. Aucune écriture, aucune notification ni publication supplémentaire. Le geste sonore reste accessible dans les deux sens. Sans cette automation, Undo écrit Rate une fois et publie une génération.

Envoi 3, le banc appelait la transaction de production au moyen de l’accès réservé aux tests. Envoi 4, `setTensorParameter` remplace ce relais. Les mêmes assertions restent actives. Le banc vérifie individuellement les 44 réglages distincts de la graine, Rate compris. La graine `0x89ABCDEF` écrit les mots 35 243 et 52 719 dans une seule transaction. Une valeur fractionnaire, non finie ou hors plage, un mot isolé, une destination du son ou un groupe invalide n’effacent pas Redo.

## Résultats du code au n° 460

Les 20 identifiants ci-dessous sont distincts et obligatoires. Dix relèvent du cœur, sept du processeur JUCE et trois du banc de comparaison `t2`. Les preuves combinent le [journal de compilation et d’essais](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49422820605/job/152127382849), [RTSan](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49422820605/job/152127382858) et [l’inventaire indépendant](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49422820605/job/152127382395).

| Critère | Verdict | Observation |
|---|---|---|
| T3-R1-01 | PASS | Sept presets identiques, 84 paires stéréo puis 84 passages forcés à vide, bits et latence identiques à `1a049546`. Un bit inversé est détecté. |
| T3-RNG-01 | PASS | 3 584 cas, dont 1 760 RANDOM V6, 1 290 ALTER V3 et 534 neutres. Vecteurs natifs et 32 reprises exactes. |
| T3-SCOPE-01 | PASS | Neuf versions × sept portées, 49 acceptations et 14 refus. Contrôle des 64 pas et du compteur 64 bits. |
| T3-COPY-01 | PASS | 16 × 16 × 7 essais, 1 440 collages, 240 contenus identiques, 112 sources identiques. Vérification du format et de la somme. |
| T3-PAT-01 | PASS | 8 218 lots, 382 attaques. Seize mémoires, 4/4 et 7/8, arrêt, pause, RUN, sauts, boucle et Reset. |
| T3-PLAY-01 | PASS | 196 824 lots, 1 408 grilles, 12 racines × 15 gammes, 2 160 mutations, 72 cas de dérive, reprises des sorties et Resync. |
| T3-RT-01 | PASS | 196 générations avec registre, puis 354 blocs dont 164 avec note. En Release, 640 publications, 400 remplacements et 240 retraits. Zéro allocation ou libération audio. |
| T3-CPU-01 | PASS | 16 configurations et huit mesures de remplacement. 114 688 prises hors chauffe. Comparaisons audio exactes. |
| T3-REG-01 | PASS | 735 + 46 = 781 noms et identifiants. Options, bornes, pas, familles, destinations MATRIX, sept automatisables et 39 autres. |
| T3-SEED-01 | PASS | 262 144 paires de mots et retenue 65 535 → 65 536. Six vecteurs × deux modes × 512 lots, Reset et compteur. |
| T3-STATE-01 | PASS | 267 différences isolées et 300 tirages exacts, 16 mémoires, formats B1, B2, B3, B5 et C1. Retour de v9 à v6, v7 ou v8. |
| T3-BAD-01 | PASS | 2 070 refus atomiques avec diagnostic, dont 1 663 troncatures. |
| T3-REF-01 | PASS | 388 témoins et 16 cas v8 identiques dans les deux sens. Le lecteur `1a049546` refuse 16 v9 sans mutation. |
| T3-HOST-01 | PASS | Types et automatisation, deux mots exhaustifs, MIDI Learn refusé, deux instances, tailles 0, 1, 17 + 47 + 1, 64, 257 et 512. RUN, Resync, Reset, Panic, export et historique. |
| T3-STORE-01 | PASS | v9, son et prochain RANDOM, rappels v1 à v8, usine, utilisateur, export, import, Init, banque, refus et notifications. |
| T3-R2-01 | PASS | 558 opérations Randomize ou Mutate et 160 pas Evolve. Quatre profils, familles, masques, 17ᵉ liaison Audio, historique et banque. Le son n’écrit aucun réglage TENSOR. |
| T3-AIDE-01 | PASS | 46 textes contrôlés dans le CSV et la table. 184 variantes FR/EN, largeur ≤ 360 px, sans coupe ni identifiant interne. |
| T3-EDIT-01 | PASS | 256/256 bascules de PLAY, dont les sélections gelées et manuelles. Les quatre actions se terminent sur leur cible initiale. 32/32 tirages après rappel du morceau. |
| T3-R3-01 | PASS | Aucune écriture du son sur les 735 paramètres surveillés. Preset propre puis modifié, autorisation et suspension, capture, banque, 12 et 63 liaisons protégées, 28 compositions et cas de refus. |
| T3-UNDO-01 | PASS | Geste sonore → RANDOM → banque → ALTER → collage → graine, dans les deux sens avec deux automations étrangères. 129 actions pour 128 places. Les motifs occupent 49 472 octets par entrée du témoin lourd. Cinq retraits pour respecter 64 Mio. |

**Références indépendantes.** T2 utilise `b4d73b8aa3be83ef252968a06aa6ab6418ee5b64`. T3 utilise `1a049546e47d560751ff0504f35e9b098643ed10`. Les deux arbres sont extraits séparément. T2 garde ses 84 paires et 84 passages forcés, ses 388 états et les 16 refus v8. T2-STATE-01 vérifie 576 allers-retours v8. Le contrôle numérique T2-FP-01 conserve les 17 unités d’origine et la trace BETA-05. Les 36 tests T1 comprennent le contrôle des 17 SHA-256 de la copie `54d678654c256d96c20e219af7e7997e40a35c28`.

**Temps réel et verrou.** LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, G-18rt et G-18rt-neg passent. L’allocation volontaire du témoin négatif est détectée. Sur le cœur instrumenté, T3-RT-01 observe 478 remplacements et 162 retraits pour 640 publications. Cette répartition dépend de l’ordonnancement. La campagne JUCE G-18w observe zéro allocation et zéro libération sur les deux campagnes 735 et 781, avec notes TENSOR dans les huit combinaisons prévues. Le témoin INV-01 accepte le journal complet et rejette absence, doublon, échec et interruption.

**VST3 local.** Les cinq tests G-20a, G-20, G-22, G-21 et G-19h passent sur le module Release des envois 3 et 4. L’hôte JUCE vérifie les 781 identifiants attendus du produit, dont les 46 noms préfixés, et les sept drapeaux automatisables. Le décompte brut des paramètres de l’interface VST3 est de 2 862 sur ce banc. G-22 contrôle la correspondance par nom et identifiant et l’ensemble des 46 noms TENSOR. Le processeur JUCE lui-même en déclare 781. Le rendu est identique entre tailles de bloc aux quatre fréquences et après rechargement du bloc d’état de 44 162 octets. La barrière rouge précède la phase de signature et d’essai du paquet dans ARCH-G4. Aucun binaire publié ni installation.

## Différences par rapport au verrou

[Comparaison intégrale](https://github.com/Labtechno/SUBDESTRUCKT/compare/b1042494d8f2c6763294e4e77e2d378d13c84fb7...1d6adf528385448c17c3fa8f3824dd73abd5c7ce). Le relevé par fichier compte les lignes ajoutées et retirées entre les deux arbres. Il sépare le code et ses bancs des décisions, des documents déjà présents avant le feu vert et des preuves versées automatiquement par la CI.

### Les 20 fichiers de production

La comparaison donne 1 302 ajouts et 98 retraits. Dans `source/`, 17 fichiers dont quatre créations, 983 ajouts et 65 retraits. Les seuls commits touchant `source/`, `plugin/` ou `ui/` sont les envois 2, 3 et 4.

| Plan | Fichier | + / − | Fonctions, changement et contrôle |
|---|---|---:|---|
| S01 | `source/core/ParamTable.inc` | 46 / 0 | `SBD_PARAM` ajoute 46 lignes v9 après `FmVolume`, de `TensorTimingDivision` à `TensorCurveDLevel`, dont sept automatisables. Les 742 lignes antérieures restent intactes. |
| S02 | `source/core/Parameters.h` | 4 / 0 | `kNumSoundParams` fixe la limite du son à 735 et `isTensorParam` reconnaît les 46 ajouts. La table porte `ParamId::Count` et `kNumParams` à 781. `kNumV1Params` reste à 22. |
| S03 | `source/core/Parameters.cpp` | 2 / 1 | `kSpecs` attribue `presetScope` selon `isTensorParam`, soit `project` pour TENSOR et `preset` pour le son. Les conversions typées existantes restent inchangées. |
| S04 | `source/core/TensorState.h` | 73 / 0 | `TensorMemory` et `TensorState` définissent les 16 paires brutes, les 12 champs et leurs défauts. `TensorImage` et `TensorSettings` séparent les mémoires décodées par génération et projet des réglages de lecture. `validTensorMemory` borne les index et `tensorSeed` assemble les deux mots. |
| S05 | `source/core/TensorState.cpp` | 138 / 0 | `tensorSeed` et `tensorSettings` convertissent le registre. `TensorMemory::decode`, `TensorState::operator==`, `editTarget`, `selectEditMemory` et `setEditFollow` gèrent le document et EDIT. `checkState`, `validateTensorState` et `prepareTensorImage` valident les versions, le compteur et les mémoires puis repèrent les Gates dans les longueurs actives. |
| S06 | `source/core/TensorComposition.h` | 42 / 0 | `TensorAction`, `TensorStatus`, `TensorResult`, `TensorCompositionOptions` et `TensorClipboard` définissent les opérations hors audio sur une cible EDIT figée, leurs résultats et la capture brute de 1 556 octets au maximum. |
| S07 | `source/core/TensorComposition.cpp` | 224 / 0 | `tensorCompositionOptions`, `editTensorComposition` et `editTensorMemory` traitent les éditions. `composeTensor`, `tensorChangesWithinScope` et `storePattern` vérifient les tirages natifs par version, les 64 pas, les blocs B5/C1 et le compteur. `copyTensorMemory` et `pasteTensorMemory` contrôlent la capture, ses longueurs, sa source et sa somme FNV-1a. |
| S08 | `source/core/StateCodec.h` | 10 / 5 | `kStateVersion` passe à 9. `PluginState::operator==` compare aussi `tensor`. `tensorSection` signale la présence de la section lue et `hasTensorData` détecte les écarts aux défauts actuels. |
| S09 | `source/core/StateCodec.cpp` | 151 / 18 | `encodeState` écrit la v9 uniquement pour un projet DAW si `PluginState::hasTensorData` est vrai. `validateState`, `decodeState`, `tensorFields`, `appendTensorSection`, `TensorInput` et `readTensorSection` encadrent la section ordonnée de 32 Kio maximum. `defaultState` reste inchangé grâce aux défauts des types et du registre. |
| S10 | `source/core/PresetOps.h` | 5 / 1 | `HistoryDomain`, `Transaction::domain` et `UndoStack::push` distinguent son et TENSOR. `UndoStack::next` permet de consulter la transaction avant de déplacer le curseur. |
| S11 | `source/core/PresetOps.cpp` | 74 / 21 | `eligible`, `paramInFamily`, `randomModLinks`, `randomOp`, `Evolver::whitelisted`, `start`, `step`, `apply` et `commit` bornent les opérations au son. `UndoStack::next`, `push` et `memoryEstimate` isolent les domaines et appliquent les limites de 128 entrées et 64 Mio. `PresetLibrary::load` refuse les projets v9. `retainUsefulLinks`, `undo`, `redo`, `save` et `importPreset` restent inchangés. |
| S12 | `source/core/RandomContext.cpp` | 3 / 3 | `computeRandomContext` limite les groupes et paramètres de sources aux 735 bases sonores. La garde de destination se trouve aussi dans `Analysis::effectiveMod`, auxiliaire du calcul de contexte. |
| S13 | `source/core/ModMatrix.cpp` | 2 / 2 | `paramModulatable` et `validateModMatrix` refusent toute destination hors des 735 paramètres sonores, y compris les identifiants TENSOR. |
| S14 | `source/engine/Engine.h` | 47 / 1 | `SpscExchange<TensorImage>`, `publishTensor`, `beginTensorUpdate`, `finishTensorUpdate` et `collectTensorGarbage` organisent la publication et la collecte. Les commandes RUN, Reset et Resync et les accès `tensorRevision`, `tensorGeneration`, `tensorPlaying`, `tensorPending` sont propres à chaque instance. |
| S15 | `source/engine/Engine.cpp` | 68 / 4 | `prepare` peut préserver l’horloge à fréquence identique. `setProjectParameters`, `setParameters`, `acceptTensorBlock` et `process` associent réglages, image et commandes. `processChunk` maintient le traitement des fronts et publie PLAY, attente et génération. `mergeTensor` et `resetAfterRender` restent inchangés. |
| S16 | `source/engine/TensorBridge.h` | 31 / 1 | `Context`, `stage`, `ready`, `installStaged`, `setImage`, `setSettings` et `requestResync` préparent les données et les commandes des deux contextes. `needsFronts`, `generation` et `reconcileVoice` assurent le suivi des notes et de la génération. `initial` est conservé. |
| S17 | `source/engine/TensorBridge.cpp` | 63 / 8 | `Context::prepare`, `prepare`, `installStaged`, `setImage`, `beginBlock`, `renderBatch` et `release` gèrent les contextes direct et export et appliquent les données à la frontière du lot. `takeFront` libère la note liée après suppression du dernier Gate. Seul un commentaire change dans `Clock::atBatch`. |
| P01 | `plugin/PluginProcessor.h` | 52 / 3 | `requestTensorRun`, `requestTensorReset`, `requestTensorResync`, `tensorPlaying`, `tensorPending` et `tensorEditTarget` exposent les commandes et les statuts. `TensorEdit` (`target`, `read`) fige la cible et les données de départ. Le processeur déclare les actions de P02, `tensorState_`, `tensorClipboard_`, `tensorProject_` et `publishingTensor_` pour isoler chaque instance et suivre la publication. `GestureListener::parameterValueChanged`, `evolved_` et `evolvedOn_` se limitent aux 735 bases sonores. |
| P02 | `plugin/PluginProcessor.cpp` | 221 / 30 | `ParameterBridge::base` et `setExact` utilisent directement les entiers JUCE de TENSOR. `MidiLearnMap::learnableParam`, `GestureListener::parameterGestureChanged`, `dirty` et `rememberPresetParams` isolent les 735 bases. `prepareToPlay`, `reprepareLocked` et `processBlock` transmettent la révision avec les valeurs et préservent la lecture lors d’une reconstruction du son. `serviceMessageThread` récupère les images retirées et borne CC et Evolve au son. `snapshotState` et `applyState` gèrent le projet complet et sa restauration. `transact` et `applyPresetState` protègent TENSOR et refusent les projets v9 comme presets. `tensorEditTarget`, `beginTensorEdit`, `selectTensorMemory` et `setTensorFollow` gèrent EDIT. `setTensorParameter`, `setTensorSeed`, `tensorComposition`, `setTensorComposition`, `editTensor`, `composeTensor`, `copyTensor` et `pasteTensor` raccordent les actions. `finishTensorEdit`, `sameTensorProjection`, `applyTensorChange` et `finishTensorChange` valident et publient les changements, avec notifications hors verrou. `applyHistory`, `undo` et `redo` respectent le domaine et les automatisations étrangères. |
| U01 | `ui/r2/HelpTexts.inc` | 46 / 0 | Ajout de 46 entrées `SBD_HELP_TEXT`, de `tensor.timing_division` à `tensor.curve_d_level`, pour les noms et phrases d’aide en français et en anglais des indices 735 à 780. Les lignes existantes et les commandes graphiques restent inchangées. |

**Emplacement précis des changements.** La protection des destinations de S12 comprend le garde de `Analysis::effectiveMod`. La fin du dernier Gate du § 6 s’applique dans `TensorBridge::takeFront` (S17). `Engine::mergeTensor` et `resetAfterRender` restent intacts. En P02, `getStateInformation`, `setStateInformation`, `record`, `loadPreset` et `savePreset` bénéficient des chemins communs du registre, de l’état et de la pile. Ils n’ont pas nécessité d’édition directe. L’envoi 4 réutilise S10 et S11 de l’envoi 3 sans nouvelle modification de ces fichiers. Aucun nouveau contrôle graphique.

### Bancs, outillage et CI

| Fichier | + / − | Fonctions, changement et contrôle |
|---|---:|---|
| `.github/workflows/arch-g4.yml` | 40 / 14 | ARCH-G4 vérifie trois préfixes Git et deux générations, isole les références T2 et T3 pour R1, REF et CPU, puis exige un PASS unique de T3-RT-01 en plus de T2-RT-01 sous G-18rt. |
| `CMakeLists.txt` | 14 / 3 | `subdestruckt_core` ajoute `TensorState.cpp` et `TensorComposition.cpp`. Calcul strict pour la composition et son témoin, comme pour `Sequencer.cpp` (T2-FP-01). Ajout des trois suites du cœur T3. |
| `cmake/Plugin.cmake` | 1 / 1 | `target_sources(subdestruckt_wrapper_tests)` inclut `TensorProjectTests.cpp` pour les sept contrôles JUCE de T3. |
| `tests/core/expected_param_ids.txt` | 46 / 0 | REG-ID, ID-UNIQ et UI04-INV conservent le préfixe de 739 lignes. Ajout des 46 identifiants, types et versions 9. |
| `tests/core/main.cpp` | 6 / 0 | `main` appelle `runTensorCompositionTests`, `runTensorPlaybackTests` et `runTensorProjectTests` dans le groupe `tensor` (dix contrôles T3). |
| `tests/core/test_engine.cpp` | 42 / 9 | G-15 conserve les 200 rendus sonores de `testBounds` et en ajoute 200 sur 781 valeurs. `tensor_bounds::setup` et `active` imposent puis vérifient un Gate joué. |
| `tests/core/test_g41_audit.cpp` | 95 / 4 | AUD-01 conserve les 735 contrôles de `runAuditTests`. `auditImage` et `auditTensor` isolent l’effet audio de chacun des 46 réglages, y compris les échéances de Reset et Resync. |
| `tests/core/test_g43_d2.cpp` | 2 / 1 | D2R-01 vérifie dans `testD2Regenerative` les effectifs 735 + 46 = 781 et maintient le premier mode de retour D2 à l’indice 695. |
| `tests/core/test_g43_z.cpp` | 2 / 1 | ZC-01 vérifie dans `testZ` les effectifs 735 + 46 = 781 et conserve les indices et options de ZA et ZB. |
| `tests/core/test_g4_features.cpp` | 44 / 15 | ST-01 étend `randomState` et `testStateV2` à quatre séries de 300 projets et presets. `testBoundsExtended` double G-15c avec TENSOR actif et conserve G-15b sur les 22 paramètres v1. |
| `tests/core/test_r2t.cpp` | 5 / 4 | RT-FMVOL-01 maintient `fm.volume` en fin de préfixe sonore à l’indice 734. `testFmVolumeRegistry` vérifie les effectifs et indique la version réellement relue. |
| `tests/core/test_state.cpp` | 16 / 6 | G-03a ajoute dans `testDefaultAndRoundTrip` 300 projets v9 aux 300 états historiques et compare les presets à la projection sonore exacte. |
| `tests/core/test_tensor_composition.cpp` | 501 / 0 | `runTensorCompositionTests` réunit `randomAndAlter`, `scopes` et `copyPaste`. T3-RNG-01, T3-SCOPE-01 et T3-COPY-01 contrôlent tirages, portées, versions, compteurs, intégrité et 16 × 16 × 7 cas de copie. |
| `tests/core/test_tensor_playback.cpp` | 734 / 0 | `patterns` et `playback` confrontent le moteur au séquenceur natif (T3-PAT-01, T3-PLAY-01). `pairedImages` et `realtime` vérifient générations, saturation, reprises et allocations (T3-RT-01). |
| `tests/core/test_tensor_project.cpp` | 687 / 0 | `project::stateTests` et `badTests` couvrent v9, presets et refus atomiques (T3-STATE-01, T3-BAD-01). `test_tensor_registry::registry` et `playback` vérifient les 46 contrats et la graine complète (T3-REG-01, T3-SEED-01). |
| `tests/core/test_tensor_state.cpp` | 2 / 1 | T2-STATE-01 conserve dans `formats` le refus du v8 renommé v9 sans section et ajoute le rejet du format futur v10. |
| `tests/expected_results.txt` | 20 / 0 | Inscription des 20 contrôles T3 obligatoires pour INV-01 et la vérification des journaux, dont dix `core`, sept `wrapper` et trois `t2`. |
| `tests/host/HostTests.cpp` | 13 / 2 | G-22 ajoute dans `main` le contrôle des 46 noms TENSOR sans doublon et des sept paramètres automatisables sur le bundle VST3. |
| `tests/host/expected_vst3_param_ids.txt` | 46 / 0 | G-22w et G-22 conservent le préfixe de 740 lignes et ajoutent les 46 couples StableID et identifiant VST3 du plan. |
| `tests/support/TensorTestAccess.h` | 2 / 0 | `canRetireTensor` et `tensorWaiting` rendent observables la saturation de la file de retrait et l’image en attente pour T3-RT-01. |
| `tests/tensor-integration/check-inventory.sh` | 3 / 2 | INV-01 compare les entrées T2 et T3 de `CASES` avec le groupe `t2`, exige R1, CPU et REF de T3 et conserve le témoin positif et les quatre refus. |
| `tests/tensor-integration/compare.py` | 139 / 25 | `renders_t3`, `states_t3` et `cpu_t3` ajoutent T3-R1-01, T3-REF-01 et T3-CPU-01. `cpu_series` contrôle les prises et `floating_point` vérifie les deux nouvelles unités pour T2-FP-01. |
| `tests/tensor-integration/cpu.cpp` | 102 / 12 | `Images::stage`, `Images::observe` et `main` distinguent charge, image stable et remplacement des 16 mémoires pour T3-CPU-01. Préparation et collecte hors mesure, témoin T2-CPU-01 conservé. |
| `tests/tensor-integration/drivers.cmake` | 7 / 1 | `sbd_add_comparison_drivers` réserve `T3_CANDIDATE` au générateur v9 et au nouveau binaire `t3_cpu` pour T3-REF-01 et T3-CPU-01. |
| `tests/tensor-integration/reference.cpp` | 87 / 9 | `version8`, `version9` et `main` ajoutent les échanges v8 dans les deux sens et les 16 refus v9 sans mutation pour T3-REF-01. T2-REF-01 conserve les refus v8. |
| `tests/wrapper/B205Tests.cpp` | 10 / 4 | AX-01 compare dans `testB205Accessibility` les ensembles des 735 commandes vues et accessibles. `tensor_host_access::verify` contrôle les 46 accès par l’hôte. |
| `tests/wrapper/R2B2Tests.cpp` | 10 / 4 | ID-UNIQ vérifie dans `testR2B2Foundation` l’ordre figé et l’unicité des 781 identifiants de paramètres avec les 74 identifiants hors paramètres. |
| `tests/wrapper/TensorProjectTests.cpp` | 1951 / 0 | `testTensorProject` appelle `testTensorProjectHost`, `testTensorProjectStore`, `testTensorProjectR2`, `testTensorProjectHelp`, `testTensorProjectEdit`, `testTensorProjectR3` et `testTensorProjectUndo` pour T3-HOST-01, T3-STORE-01, T3-R2-01, T3-AIDE-01, T3-EDIT-01, T3-R3-01 et T3-UNDO-01. Vérifications sur processeur réel des deux domaines et de l’historique commun. |
| `tests/wrapper/Ui04Tests.cpp` | 103 / 13 | `testUi04Coverage` vérifie les 781 identifiants pour UI04-INV. UI04-COV et UI04-BIND maintiennent 735 commandes, 84 OFF, 36 contextes et 1 788 états. `tensor_host_access::verify` contrôle les 46 lignes hôte distinguées dans la cartographie. |
| `tests/wrapper/WrapperTests.cpp` | 52 / 6 | `realtimeCampaign` et `testRealtimeAndLatency` doublent G-18w avec un projet v9 en lecture, sans modifier la campagne historique ni G-06w. `main` appelle `testTensorProject`. |
| `tools/gen_params.py` | 88 / 6 | `ENVELOPES`, `V5`, `V9` et `--output-root` rétablissent les 735 réglages historiques puis ajoutent les 46 réglages TENSOR. L’empreinte `blob` protège le préfixe de 742 lignes pour REG-ID et T3-REG-01. |
| `tools/r2p_gen_texts.py` | 56 / 1 | `tensor_text` ajoute les 46 entrées d’aide validées sans préfixer les titres. Le contrôle des identifiants internes couvre aussi `tensor.` pour T3-AIDE-01, RP-TXT-01 et RP-FIT-01. |

Les 21 contrôles existants concernés sont détaillés avec leur motif dans le [journal de CI](../REMISE-EN-ORDRE-CI.md). `render.cpp` est réutilisé tel quel pour les deux références. Les statuts de génération et de mémoire passent par les accesseurs de production. Le fichier `tests/wrapper/WrapperTests.cpp` conserve son entrée normale. Le lanceur local ciblé reste hors dépôt. Les diagnostics de portée et de structure de v9 réutilisent des fragments déjà traduits. Le fichier `tests/known_failures.txt` n’a pas changé.

### Données et reproductibilité

- `docs/generated/PARAMETERS.md` (+90, −6) suit le générateur rétabli sur les 735 réglages avant l’ajout des 46. Les cinq minima d’attaque sont maintenus. Les deux générations temporaires concordent avec les fichiers livrés.
- `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv` (+46, −0) porte le total à 979. Le générateur historique omet 16 références anciennes. Seul l’appendice validé a été repris de la génération temporaire. Les anciennes lignes sont conservées.
- `docs/REMISE-EN-ORDRE-CI.md` (+102, −0) consigne les critères, adaptations, mesures de reprise et corrections. Les décisions du propriétaire et les rapports du robot de CI ont leur propre historique.
- Empreintes Git des préfixes inchangés. `ParamTable.inc`, 742 lignes, `b24d3152ef31fea2cdf6d863f1c1399fdf973361`. Liste du cœur, 739 lignes, `1dfd83fc3fb45d20e78256c32e6e0b99d9a9ec08`. Liste VST3, 740 lignes, `f703af1955f3d732fd41e32da26831d992a02ecb`.

## Mesure CPU et reprise du n° 455

**Au n° 460, les huit comparaisons à vide et les huit en charge passent pour chaque série.** Le plus grand écart T3 au 95ᵉ centile atteint +0,680475 point à vide et +4,016419 points en charge, tous deux sur Cross Metal à 96 kHz et 512 échantillons. Le plus grand écart médian atteint respectivement +0,062550 et +0,218700 point. Les limites sont +0,5 et +1 point à vide, +2 et +5 points en charge, médiane puis P95. La mesure des remplacements est publiée séparément.

### Série ayant provoqué l’arrêt de l’envoi 2

Cross Metal à vide, 96 kHz, bloc de 512 échantillons, durée disponible 5 333,333 µs. Les deux séries d’un même commit utilisent le même candidat à vide, avec deux références historiques distinctes.

| ARCH-G4 | Série | Référence | P95 témoin µs | P95 candidat µs | Écart apparié en points | Verdict |
|---|---|---|---:|---:|---:|---|
| 454.2 | T2 | b4d73b8 | 1129,833 | 1128,917 | −0,238275 | PASS |
| 455.4 | T2 | b4d73b8 | 602,292 | 692,208 | +2,884369 | **FAIL** |
| 455.4 | T3 | 1a049546 | 349,625 | 351,459 | +0,003131 | PASS |
| 455.5 | T2 | b4d73b8 | 361,042 | 354,459 | −0,071888 | PASS |
| 455.5 | T3 | 1a049546 | 308,292 | 311,458 | +0,008588 | PASS |
| 459.2 | T2 | b4d73b8 | 385,833 | 373,334 | −0,331237 | PASS |
| 459.2 | T3 | 1a049546 | 339,958 | 340,959 | −0,024994 | PASS |
| 460 | T2 | b4d73b8 | 1041,959 | 1033,208 | −0,414075 | PASS |
| 460 | T3 | 1a049546 | 484,916 | 654,834 | +0,680475 | PASS |

**Le premier FAIL est conservé.** La seule configuration en dépassement au n° 455.4 donne +2,884369 points dans T2 et +0,003131 point dans T3. Les références passent de 349,625 à 602,292 µs entre les deux séries. Au n° 454, les deux côtés étaient proches de 1 130 µs. Au n° 455.5, la limite de +1 point est tenue. Ces variations sont compatibles avec une machine virtuelle de charge variable. Elles ne permettent pas d’établir la cause du premier dépassement. Aucun changement de code, de test ni de seuil entre les deux mesures du n° 455.

### Protocole et interprétation

Le n° 460 utilise macOS 15.8.3, Apple M1 virtuel arm64, trois processeurs logiques, 7 168 Mio, Xcode 16.4 et Apple Clang 17.0.0. Compilation Release, qualité Normal. [Pilote](../../tests/tensor-integration/cpu.cpp) et [calcul](../../tests/tensor-integration/compare.py). Vérification préalable des octets stéréo. Les sept paires alternent l’ordre des deux versions. Chaque mesure comporte 256 blocs de chauffe et 2 048 blocs conservés intégralement.

- À vide, le pilote compare `Engine::process` avec la même note de clavier. Il ne chronomètre pas la lecture JUCE des paramètres.
- En charge, le témoin rejoue des notes et quatre courbes précalculées. Le candidat T2 utilise la lecture active. Le candidat T3 utilise l’image du projet et le passage des réglages dans le moteur, y compris `setProjectParameters` à partir de l’envoi 3.
- En mode « prise », le témoin conserve l’image et le candidat remplace les 16 mémoires à chaque bloc. Le contrôle observe la génération effectivement installée. Production, vérification et collecte restent hors du chronomètre. 14 336 prises par configuration, 114 688 par passage T3.
- Les durées centrales sont les médianes de sept médianes et de sept P95. Chaque écart est la médiane des sept différences appariées, rapportée à la durée du bloc. La soustraction des deux colonnes de P95 peut donc donner une autre valeur. Le maximum absolu est relevé sur toutes les séries sans écarter de valeur.

### Maxima par groupe de huit configurations

Chaque colonne retient son propre maximum. La dernière indique combien de configurations présentent au moins un bloc candidat plus long que le temps disponible.

| ARCH-G4 | Série | Cas | Δ médiane (points) | Δ P95 (points) | Pic candidat µs | Pic au-delà du bloc |
|---|---|---|---:|---:|---:|---:|
| 454.2 | T2 | vide | +0,018600 | +0,368550 | 20532,500 | 6/8 |
| 454.2 | T2 | charge | +0,048436 | +0,784762 | 29719,708 | 3/8 |
| 455.4 | T2 | vide | +0,108206 | +2,884369 | 17164,958 | 5/8 |
| 455.4 | T2 | charge | +0,087450 | +2,071875 | 22222,875 | 4/8 |
| 455.4 | T3 | vide | +0,050775 | +0,537600 | 8939,000 | 1/8 |
| 455.4 | T3 | charge | +0,081150 | +0,793725 | 9832,625 | 2/8 |
| 455.4 | T3 | prise | +0,100050 | +0,364069 | 12591,917 | 2/8 |
| 455.5 | T2 | vide | +0,007031 | +0,104681 | 26245,500 | 3/8 |
| 455.5 | T2 | charge | +0,032813 | +0,093600 | 24052,541 | 2/8 |
| 455.5 | T3 | vide | +0,033984 | +0,283594 | 18719,042 | 1/8 |
| 455.5 | T3 | charge | +0,010931 | +0,143775 | 2225,375 | 0/8 |
| 455.5 | T3 | prise | +0,087600 | +0,093750 | 1015,583 | 0/8 |
| 459.2 | T2 | vide | +0,034350 | +0,799228 | 37495,708 | 5/8 |
| 459.2 | T2 | charge | +0,043725 | +0,509400 | 15954,875 | 3/8 |
| 459.2 | T3 | vide | +0,018750 | +0,218775 | 3372,875 | 1/8 |
| 459.2 | T3 | charge | +0,218700 | +0,418800 | 2015,875 | 0/8 |
| 459.2 | T3 | prise | +0,199950 | +0,331350 | 4315,750 | 0/8 |
| 460 | T2 | vide | +0,084375 | +0,181200 | 97779,958 | 6/8 |
| 460 | T2 | charge | +0,051562 | +1,800788 | 64666,291 | 4/8 |
| 460 | T3 | vide | +0,062550 | +0,680475 | 12046,000 | 4/8 |
| 460 | T3 | charge | +0,218700 | +4,016419 | 6471,667 | 1/8 |
| 460 | T3 | prise | +0,250050 | +1,007812 | 6384,917 | 2/8 |

**Réserve sur les pics.** Au n° 460, le maximum candidat T2 atteint 97,780 ms à 48 kHz, 64 échantillons, Cross Metal vide. Le maximum T3 atteint 12,046 ms à 48 kHz, 512 échantillons, Init vide. Des pics excèdent aussi une durée de bloc chez les témoins. Les budgets du plan portent sur les différences appariées des médianes et des P95. Une machine virtuelle ne garantit aucune latence maximale sur le poste physique. Les mesures d’une prise sont descriptives. Elles ne modifient aucun seuil.

### Détail des mesures

Dans chaque cellule de durée et de pourcentage, lire médiane / P95 / maximum absolu. Les durées sont arrondies au millième de microseconde. Le calcul du verdict conserve les données brutes. Les journaux de chaque envoi sont liés dans la chronologie.

<details>
<summary>ARCH-G4 n° 460 · 40 configurations</summary>

| Série | kHz | Bloc | Preset | Cas | Témoin µs | Candidat µs | Témoin % | Candidat % | Δ médiane / P95 (points) | Prises |
|---|---:|---:|---|---|---|---|---|---|---|---:|
| T2 | 48 | 64 | Init | vide | 16,375 / 20,792 / 10466,208 | 17,083 / 21,833 / 57110,167 | 1,228 / 1,559 / 784,966 | 1,281 / 1,637 / 4283,263 | +0,084375 / +0,075000 | — |
| T2 | 48 | 64 | Init | charge | 18,416 / 27,167 / 651,959 | 18,584 / 54,625 / 267,583 | 1,381 / 2,038 / 48,897 | 1,394 / 4,097 / 20,069 | −0,003075 / +0,006225 | — |
| T2 | 48 | 64 | Cross Metal | vide | 47,000 / 169,708 / 19442,292 | 45,750 / 161,875 / 97779,958 | 3,525 / 12,728 / 1458,172 | 3,431 / 12,141 / 7333,497 | −0,087487 / −0,859350 | — |
| T2 | 48 | 64 | Cross Metal | charge | 46,250 / 118,791 / 37983,542 | 47,188 / 145,042 / 1326,500 | 3,469 / 8,909 / 2848,766 | 3,539 / 10,878 / 99,487 | −0,001537 / +0,065700 | — |
| T2 | 48 | 512 | Init | vide | 130,041 / 160,666 / 13434,584 | 130,520 / 148,041 / 51146,917 | 1,219 / 1,506 / 125,949 | 1,224 / 1,388 / 479,502 | −0,010355 / −0,020316 | — |
| T2 | 48 | 512 | Init | charge | 149,208 / 493,500 / 2492,584 | 149,979 / 503,375 / 2760,959 | 1,399 / 4,627 / 23,368 | 1,406 / 4,719 / 25,884 | +0,019720 / +0,083606 | — |
| T2 | 48 | 512 | Cross Metal | vide | 372,625 / 1144,625 / 40326,125 | 380,416 / 1156,000 / 56041,458 | 3,493 / 10,731 / 378,057 | 3,566 / 10,838 / 525,389 | −0,113278 / +0,124219 | — |
| T2 | 48 | 512 | Cross Metal | charge | 369,791 / 1150,833 / 58727,792 | 368,416 / 1138,291 / 29719,583 | 3,467 / 10,789 / 550,573 | 3,454 / 10,671 / 278,621 | −0,036323 / −0,012506 | — |
| T2 | 96 | 64 | Init | vide | 16,125 / 49,375 / 1351,584 | 16,333 / 55,666 / 374,959 | 2,419 / 7,406 / 202,738 | 2,450 / 8,350 / 56,244 | +0,031350 / +0,181200 | — |
| T2 | 96 | 64 | Init | charge | 18,167 / 33,750 / 2859,250 | 18,209 / 22,750 / 2993,334 | 2,725 / 5,063 / 428,887 | 2,731 / 3,413 / 449,000 | +0,012450 / −0,049950 | — |
| T2 | 96 | 64 | Cross Metal | vide | 43,041 / 136,375 / 1122,584 | 43,458 / 71,208 / 1241,375 | 6,456 / 20,456 / 168,388 | 6,519 / 10,681 / 186,206 | −0,018900 / −1,300050 | — |
| T2 | 96 | 64 | Cross Metal | charge | 45,583 / 140,417 / 1238,625 | 46,500 / 62,417 / 522,166 | 6,837 / 21,063 / 185,794 | 6,975 / 9,363 / 78,325 | +0,024900 / +0,687450 | — |
| T2 | 96 | 512 | Init | vide | 130,063 / 432,416 / 4249,666 | 131,520 / 407,959 / 29137,417 | 2,439 / 8,108 / 79,681 | 2,466 / 7,649 / 546,327 | +0,033600 / −0,458569 | — |
| T2 | 96 | 512 | Init | charge | 147,875 / 281,208 / 1698,791 | 148,083 / 218,583 / 8986,209 | 2,773 / 5,273 / 31,852 | 2,777 / 4,098 / 168,491 | +0,016791 / −0,759375 | — |
| T2 | 96 | 512 | Cross Metal | vide | 351,709 / 1041,959 / 2770,250 | 353,959 / 1033,208 / 5120,667 | 6,595 / 19,537 / 51,942 | 6,637 / 19,373 / 96,013 | −0,186328 / −0,414075 | — |
| T2 | 96 | 512 | Cross Metal | charge | 361,938 / 1161,541 / 15295,083 | 366,416 / 1195,417 / 64666,291 | 6,786 / 21,779 / 286,783 | 6,870 / 22,414 / 1212,493 | +0,051562 / +1,800788 | — |
| T3 | 48 | 64 | Init | vide | 16,688 / 59,584 / 1215,625 | 17,105 / 61,708 / 3371,583 | 1,252 / 4,469 / 91,172 | 1,283 / 4,628 / 252,869 | +0,018750 / +0,068775 | — |
| T3 | 48 | 64 | Init | charge | 18,209 / 24,083 / 2394,834 | 20,125 / 66,583 / 303,458 | 1,366 / 1,806 / 179,613 | 1,509 / 4,994 / 22,759 | +0,134325 / +2,828100 | — |
| T3 | 48 | 64 | Init | prise | 20,000 / 41,208 / 1435,750 | 21,041 / 54,291 / 525,500 | 1,500 / 3,091 / 107,681 | 1,578 / 4,072 / 39,413 | +0,075000 / +0,168825 | 14 336 |
| T3 | 48 | 64 | Cross Metal | vide | 43,167 / 134,125 / 2899,166 | 42,959 / 135,208 / 473,917 | 3,238 / 10,059 / 217,437 | 3,222 / 10,141 / 35,544 | −0,018750 / −0,062475 | — |
| T3 | 48 | 64 | Cross Metal | charge | 45,042 / 133,334 / 1569,084 | 46,583 / 140,417 / 2566,250 | 3,378 / 10,000 / 117,681 | 3,494 / 10,531 / 192,469 | +0,106275 / +0,387450 | — |
| T3 | 48 | 64 | Cross Metal | prise | 47,709 / 156,583 / 2909,333 | 48,375 / 149,000 / 2247,625 | 3,578 / 11,744 / 218,200 | 3,628 / 11,175 / 168,572 | +0,049987 / −0,131250 | 14 336 |
| T3 | 48 | 512 | Init | vide | 127,125 / 237,750 / 3162,125 | 128,125 / 252,750 / 12046,000 | 1,192 / 2,229 / 29,645 | 1,201 / 2,370 / 112,931 | +0,011325 / +0,004687 | — |
| T3 | 48 | 512 | Init | charge | 143,583 / 490,709 / 3087,500 | 147,458 / 497,000 / 6471,667 | 1,346 / 4,600 / 28,945 | 1,382 / 4,659 / 60,672 | +0,044142 / −0,014062 | — |
| T3 | 48 | 512 | Init | prise | 145,708 / 492,083 / 2697,458 | 146,500 / 257,334 / 1619,917 | 1,366 / 4,613 / 25,289 | 1,373 / 2,413 / 15,187 | +0,013083 / −1,733981 | 14 336 |
| T3 | 48 | 512 | Cross Metal | vide | 346,417 / 1095,334 / 7801,000 | 349,312 / 1044,000 / 5337,666 | 3,248 / 10,269 / 73,134 | 3,275 / 9,787 / 50,041 | −0,007814 / −1,038675 | — |
| T3 | 48 | 512 | Cross Metal | charge | 358,583 / 945,417 / 7950,375 | 361,833 / 864,166 / 3371,208 | 3,362 / 8,863 / 74,535 | 3,392 / 8,102 / 31,605 | +0,012694 / −0,066009 | — |
| T3 | 48 | 512 | Cross Metal | prise | 362,792 / 758,125 / 4295,000 | 366,667 / 836,542 / 6384,917 | 3,401 / 7,107 / 40,266 | 3,438 / 7,843 / 59,859 | +0,080859 / +1,007812 | 14 336 |
| T3 | 96 | 64 | Init | vide | 16,291 / 20,959 / 861,167 | 16,208 / 18,208 / 439,583 | 2,444 / 3,144 / 129,175 | 2,431 / 2,731 / 65,937 | −0,006300 / −0,412650 | — |
| T3 | 96 | 64 | Init | charge | 18,333 / 59,000 / 2058,000 | 19,709 / 22,833 / 415,625 | 2,750 / 8,850 / 308,700 | 2,956 / 3,425 / 62,344 | +0,218700 / −0,162600 | — |
| T3 | 96 | 64 | Init | prise | 19,834 / 65,958 / 919,792 | 20,875 / 30,958 / 435,334 | 2,975 / 9,894 / 137,969 | 3,131 / 4,644 / 65,300 | +0,150000 / +0,168750 | 14 336 |
| T3 | 96 | 64 | Cross Metal | vide | 43,500 / 137,250 / 1817,167 | 43,292 / 141,250 / 1110,125 | 6,525 / 20,587 / 272,575 | 6,494 / 21,188 / 166,519 | +0,062550 / −0,062400 | — |
| T3 | 96 | 64 | Cross Metal | charge | 44,042 / 51,959 / 1608,459 | 45,292 / 51,000 / 403,250 | 6,606 / 7,794 / 241,269 | 6,794 / 7,650 / 60,487 | +0,193650 / −0,112500 | — |
| T3 | 96 | 64 | Cross Metal | prise | 46,625 / 145,333 / 3169,250 | 47,438 / 140,792 / 1268,292 | 6,994 / 21,800 / 475,387 | 7,116 / 21,119 / 190,244 | +0,250050 / −0,900000 | 14 336 |
| T3 | 96 | 512 | Init | vide | 131,520 / 432,208 / 3504,125 | 129,666 / 429,291 / 3409,875 | 2,466 / 8,104 / 65,702 | 2,431 / 8,049 / 63,935 | +0,009375 / +0,378131 | — |
| T3 | 96 | 512 | Init | charge | 141,167 / 284,458 / 3714,792 | 145,084 / 209,208 / 1302,958 | 2,647 / 5,334 / 69,652 | 2,720 / 3,923 / 24,430 | +0,074597 / −1,036725 | — |
| T3 | 96 | 512 | Init | prise | 146,459 / 328,834 / 1467,333 | 145,834 / 490,500 / 2638,667 | 2,746 / 6,166 / 27,512 | 2,734 / 9,197 / 49,475 | +0,017972 / −0,081244 | 14 336 |
| T3 | 96 | 512 | Cross Metal | vide | 335,771 / 484,916 / 2409,500 | 332,791 / 654,834 / 5953,083 | 6,296 / 9,092 / 45,178 | 6,240 / 12,278 / 111,620 | +0,011334 / +0,680475 | — |
| T3 | 96 | 512 | Cross Metal | charge | 358,666 / 638,167 / 6589,750 | 361,583 / 689,917 / 3521,916 | 6,725 / 11,966 / 123,558 | 6,780 / 12,936 / 66,036 | +0,046097 / +4,016419 | — |
| T3 | 96 | 512 | Cross Metal | prise | 365,208 / 549,333 / 2522,917 | 355,125 / 521,625 / 2971,292 | 6,848 / 10,300 / 47,305 | 6,659 / 9,780 / 55,712 | −0,135928 / −1,904681 | 14 336 |

</details>

<details>
<summary>ARCH-G4 n° 459.2 · 40 configurations</summary>

| Série | kHz | Bloc | Preset | Cas | Témoin µs | Candidat µs | Témoin % | Candidat % | Δ médiane / P95 (points) | Prises |
|---|---:|---:|---|---|---|---|---|---|---|---:|
| T2 | 48 | 64 | Init | vide | 16,042 / 20,542 / 301,833 | 16,542 / 21,875 / 13102,291 | 1,203 / 1,541 / 22,637 | 1,241 / 1,641 / 982,672 | +0,034350 / +0,103125 | — |
| T2 | 48 | 64 | Init | charge | 18,583 / 25,000 / 377,417 | 18,667 / 25,334 / 1171,000 | 1,394 / 1,875 / 28,306 | 1,400 / 1,900 / 87,825 | +0,006263 / +0,093825 | — |
| T2 | 48 | 64 | Cross Metal | vide | 43,542 / 76,000 / 1119,458 | 43,458 / 63,917 / 37495,708 | 3,266 / 5,700 / 83,959 | 3,259 / 4,794 / 2812,178 | −0,012525 / −0,456150 | — |
| T2 | 48 | 64 | Cross Metal | charge | 44,833 / 58,750 / 5904,459 | 45,334 / 91,250 / 1465,292 | 3,362 / 4,406 / 442,834 | 3,400 / 6,844 / 109,897 | +0,043725 / +0,509400 | — |
| T2 | 48 | 512 | Init | vide | 130,167 / 302,958 / 1701,333 | 129,500 / 215,750 / 3581,916 | 1,220 / 2,840 / 15,950 | 1,214 / 2,023 / 33,580 | −0,001950 / +0,292584 | — |
| T2 | 48 | 512 | Init | charge | 143,458 / 175,875 / 3224,500 | 144,166 / 180,666 / 4183,292 | 1,345 / 1,649 / 30,230 | 1,352 / 1,694 / 39,218 | +0,010345 / +0,014841 | — |
| T2 | 48 | 512 | Cross Metal | vide | 344,625 / 671,584 / 18663,791 | 347,646 / 820,791 / 36410,708 | 3,231 / 6,296 / 174,973 | 3,259 / 7,695 / 341,350 | +0,018553 / +0,799228 | — |
| T2 | 48 | 512 | Cross Metal | charge | 364,459 / 510,167 / 12315,458 | 363,104 / 490,917 / 15954,875 | 3,417 / 4,783 / 115,457 | 3,404 / 4,602 / 149,577 | +0,019922 / +0,071878 | — |
| T2 | 96 | 64 | Init | vide | 16,083 / 17,792 / 1122,500 | 16,167 / 17,375 / 1252,125 | 2,412 / 2,669 / 168,375 | 2,425 / 2,606 / 187,819 | +0,018750 / +0,025050 | — |
| T2 | 96 | 64 | Init | charge | 17,875 / 18,875 / 91,417 | 18,041 / 19,833 / 112,000 | 2,681 / 2,831 / 13,713 | 2,706 / 2,975 / 16,800 | +0,012600 / +0,175050 | — |
| T2 | 96 | 64 | Cross Metal | vide | 42,584 / 50,750 / 547,167 | 41,667 / 49,833 / 4138,083 | 6,388 / 7,612 / 82,075 | 6,250 / 7,475 / 620,712 | −0,037650 / −0,068850 | — |
| T2 | 96 | 64 | Cross Metal | charge | 44,208 / 52,917 / 2270,042 | 45,042 / 53,708 / 9338,000 | 6,631 / 7,938 / 340,506 | 6,756 / 8,056 / 1400,700 | −0,049950 / +0,043800 | — |
| T2 | 96 | 512 | Init | vide | 128,833 / 142,834 / 13094,875 | 129,542 / 146,416 / 1494,417 | 2,416 / 2,678 / 245,529 | 2,429 / 2,745 / 28,020 | +0,020316 / +0,042187 | — |
| T2 | 96 | 512 | Init | charge | 142,250 / 166,000 / 2810,125 | 143,291 / 164,083 / 1408,500 | 2,667 / 3,112 / 52,690 | 2,687 / 3,077 / 26,409 | +0,018750 / −0,159375 | — |
| T2 | 96 | 512 | Cross Metal | vide | 336,979 / 385,833 / 6241,375 | 334,646 / 373,334 / 2155,417 | 6,318 / 7,234 / 117,026 | 6,275 / 7,000 / 40,414 | −0,033600 / −0,331237 | — |
| T2 | 96 | 512 | Cross Metal | charge | 347,833 / 396,625 / 4794,584 | 349,041 / 398,166 / 3872,208 | 6,522 / 7,437 / 89,898 | 6,545 / 7,466 / 72,604 | −0,007819 / −0,103125 | — |
| T3 | 48 | 64 | Init | vide | 16,083 / 17,500 / 173,750 | 15,917 / 20,000 / 1184,625 | 1,206 / 1,313 / 13,031 | 1,194 / 1,500 / 88,847 | +0,003075 / +0,028125 | — |
| T3 | 48 | 64 | Init | charge | 17,500 / 19,584 / 190,833 | 19,166 / 21,417 / 165,083 | 1,313 / 1,469 / 14,312 | 1,437 / 1,606 / 12,381 | +0,124950 / +0,218775 | — |
| T3 | 48 | 64 | Init | prise | 19,667 / 23,167 / 112,666 | 20,125 / 23,084 / 166,500 | 1,475 / 1,738 / 8,450 | 1,509 / 1,731 / 12,488 | +0,071850 / −0,031200 | 14 336 |
| T3 | 48 | 64 | Cross Metal | vide | 42,167 / 52,625 / 7321,500 | 42,355 / 55,750 / 401,125 | 3,163 / 3,947 / 549,112 | 3,177 / 4,181 / 30,084 | +0,003075 / +0,218775 | — |
| T3 | 48 | 64 | Cross Metal | charge | 45,167 / 61,042 / 666,000 | 47,584 / 63,459 / 1319,333 | 3,388 / 4,578 / 49,950 | 3,569 / 4,759 / 98,950 | +0,087525 / +0,418800 | — |
| T3 | 48 | 64 | Cross Metal | prise | 44,833 / 55,250 / 203,125 | 47,041 / 57,083 / 249,458 | 3,362 / 4,144 / 15,234 | 3,528 / 4,281 / 18,709 | +0,117188 / +0,209400 | 14 336 |
| T3 | 48 | 512 | Init | vide | 125,167 / 138,959 / 891,292 | 126,750 / 143,792 / 2393,667 | 1,173 / 1,303 / 8,356 | 1,188 / 1,348 / 22,441 | +0,015234 / +0,058978 | — |
| T3 | 48 | 512 | Init | charge | 136,375 / 150,250 / 3882,542 | 143,250 / 167,000 / 1352,417 | 1,279 / 1,409 / 36,399 | 1,343 / 1,566 / 12,679 | +0,031247 / +0,057412 | — |
| T3 | 48 | 512 | Init | prise | 142,188 / 157,792 / 704,875 | 140,875 / 159,292 / 1751,958 | 1,333 / 1,479 / 6,608 | 1,321 / 1,493 / 16,425 | −0,000778 / −0,017972 | 14 336 |
| T3 | 48 | 512 | Cross Metal | vide | 320,791 / 360,250 / 1149,875 | 321,354 / 364,167 / 3372,875 | 3,007 / 3,377 / 10,780 | 3,013 / 3,414 / 31,621 | +0,005278 / +0,119138 | — |
| T3 | 48 | 512 | Cross Metal | charge | 343,416 / 389,250 / 1818,125 | 342,834 / 376,083 / 2015,875 | 3,220 / 3,649 / 17,045 | 3,214 / 3,526 / 18,899 | −0,004097 / −0,027337 | — |
| T3 | 48 | 512 | Cross Metal | prise | 348,271 / 406,792 / 6856,958 | 341,938 / 380,375 / 4315,750 | 3,265 / 3,814 / 64,284 | 3,206 / 3,566 / 40,460 | −0,090042 / −0,145706 | 14 336 |
| T3 | 96 | 64 | Init | vide | 15,584 / 16,792 / 102,667 | 15,709 / 17,291 / 801,958 | 2,338 / 2,519 / 15,400 | 2,356 / 2,594 / 120,294 | +0,018750 / +0,062550 | — |
| T3 | 96 | 64 | Init | charge | 17,792 / 19,208 / 91,583 | 19,125 / 20,958 / 162,875 | 2,669 / 2,881 / 13,737 | 2,869 / 3,144 / 24,431 | +0,187500 / +0,256050 | — |
| T3 | 96 | 64 | Init | prise | 20,000 / 25,042 / 218,084 | 21,125 / 27,792 / 182,833 | 3,000 / 3,756 / 32,713 | 3,169 / 4,169 / 27,425 | +0,156150 / +0,199950 | 14 336 |
| T3 | 96 | 64 | Cross Metal | vide | 41,500 / 50,083 / 218,125 | 40,291 / 47,625 / 497,958 | 6,225 / 7,512 / 32,719 | 6,044 / 7,144 / 74,694 | −0,106275 / −0,437550 | — |
| T3 | 96 | 64 | Cross Metal | charge | 42,333 / 47,750 / 3187,125 | 43,834 / 49,542 / 138,667 | 6,350 / 7,162 / 478,069 | 6,575 / 7,431 / 20,800 | +0,218700 / +0,343800 | — |
| T3 | 96 | 64 | Cross Metal | prise | 43,708 / 49,417 / 153,208 | 45,041 / 51,417 / 174,084 | 6,556 / 7,413 / 22,981 | 6,756 / 7,713 / 26,113 | +0,199950 / +0,331350 | 14 336 |
| T3 | 96 | 512 | Init | vide | 120,458 / 133,083 / 432,500 | 121,875 / 137,875 / 358,458 | 2,259 / 2,495 / 8,109 | 2,285 / 2,585 / 6,721 | +0,017175 / +0,025800 | — |
| T3 | 96 | 512 | Init | charge | 135,500 / 146,833 / 270,167 | 138,416 / 151,916 / 361,583 | 2,541 / 2,753 / 5,066 | 2,595 / 2,848 / 6,780 | +0,053906 / +0,073444 | — |
| T3 | 96 | 512 | Init | prise | 138,605 / 154,625 / 391,417 | 139,416 / 151,291 / 669,958 | 2,599 / 2,899 / 7,339 | 2,614 / 2,837 / 12,562 | +0,019519 / −0,007838 | 14 336 |
| T3 | 96 | 512 | Cross Metal | vide | 314,209 / 339,958 / 1414,917 | 314,979 / 340,959 / 616,000 | 5,891 / 6,374 / 26,530 | 5,906 / 6,393 / 11,550 | +0,014456 / −0,024994 | — |
| T3 | 96 | 512 | Cross Metal | charge | 330,791 / 353,000 / 498,208 | 336,125 / 375,959 / 837,750 | 6,202 / 6,619 / 9,341 | 6,302 / 7,049 / 15,708 | +0,057825 / +0,132019 | — |
| T3 | 96 | 512 | Cross Metal | prise | 333,000 / 356,584 / 3440,500 | 333,500 / 363,166 / 650,791 | 6,244 / 6,686 / 64,509 | 6,253 / 6,809 / 12,202 | +0,024206 / +0,099225 | 14 336 |

</details>

<details>
<summary>ARCH-G4 n° 455.5 · 40 configurations</summary>

| Série | kHz | Bloc | Preset | Cas | Témoin µs | Candidat µs | Témoin % | Candidat % | Δ médiane / P95 (points) | Prises |
|---|---:|---:|---|---|---|---|---|---|---|---:|
| T2 | 48 | 64 | Init | vide | 15,334 / 16,416 / 6633,709 | 15,083 / 16,500 / 110,292 | 1,150 / 1,231 / 497,528 | 1,131 / 1,238 / 8,272 | −0,006300 / +0,012525 | — |
| T2 | 48 | 64 | Init | charge | 16,750 / 17,833 / 105,125 | 16,834 / 17,834 / 210,083 | 1,256 / 1,337 / 7,884 | 1,263 / 1,338 / 15,756 | +0,006225 / +0,028050 | — |
| T2 | 48 | 64 | Cross Metal | vide | 39,459 / 43,875 / 173,000 | 39,709 / 44,792 / 174,459 | 2,959 / 3,291 / 12,975 | 2,978 / 3,359 / 13,084 | −0,009375 / −0,049950 | — |
| T2 | 48 | 64 | Cross Metal | charge | 41,625 / 48,416 / 446,167 | 41,708 / 50,792 / 7056,084 | 3,122 / 3,631 / 33,463 | 3,128 / 3,809 / 529,206 | +0,003150 / +0,040650 | — |
| T2 | 48 | 512 | Init | vide | 123,583 / 143,250 / 15077,500 | 125,541 / 141,750 / 16146,958 | 1,159 / 1,343 / 141,352 | 1,177 / 1,329 / 151,378 | +0,007031 / −0,048834 | — |
| T2 | 48 | 512 | Init | charge | 144,771 / 156,042 / 5969,459 | 143,542 / 156,167 / 24052,541 | 1,357 / 1,463 / 55,964 | 1,346 / 1,464 / 225,493 | −0,009567 / −0,004687 | — |
| T2 | 48 | 512 | Cross Metal | vide | 320,875 / 369,875 / 24010,875 | 319,500 / 373,250 / 26245,500 | 3,008 / 3,468 / 225,102 | 2,995 / 3,499 / 246,052 | −0,038283 / +0,104681 | — |
| T2 | 48 | 512 | Cross Metal | charge | 365,042 / 459,667 / 16263,458 | 363,125 / 401,708 / 2035,166 | 3,422 / 4,309 / 152,470 | 3,404 / 3,766 / 19,080 | +0,010739 / −0,248447 | — |
| T2 | 96 | 64 | Init | vide | 16,292 / 17,791 / 409,375 | 16,334 / 17,667 / 286,917 | 2,444 / 2,669 / 61,406 | 2,450 / 2,650 / 43,038 | +0,006300 / +0,037500 | — |
| T2 | 96 | 64 | Init | charge | 18,209 / 19,959 / 295,000 | 18,334 / 20,583 / 374,667 | 2,731 / 2,994 / 44,250 | 2,750 / 3,087 / 56,200 | +0,012450 / +0,093600 | — |
| T2 | 96 | 64 | Cross Metal | vide | 42,125 / 47,459 / 11631,917 | 40,938 / 47,125 / 227,042 | 6,319 / 7,119 / 1744,788 | 6,141 / 7,069 / 34,056 | −0,012450 / +0,056250 | — |
| T2 | 96 | 64 | Cross Metal | charge | 43,042 / 48,417 / 211,334 | 42,000 / 46,375 / 202,042 | 6,456 / 7,263 / 31,700 | 6,300 / 6,956 / 30,306 | −0,068700 / −0,268800 | — |
| T2 | 96 | 512 | Init | vide | 124,167 / 134,209 / 503,834 | 124,291 / 134,333 / 271,041 | 2,328 / 2,516 / 9,447 | 2,330 / 2,519 / 5,082 | +0,003112 / −0,034388 | — |
| T2 | 96 | 512 | Init | charge | 142,541 / 153,459 / 714,459 | 144,250 / 155,000 / 2211,709 | 2,673 / 2,877 / 13,396 | 2,705 / 2,906 / 41,470 | +0,032813 / +0,027337 | — |
| T2 | 96 | 512 | Cross Metal | vide | 335,791 / 361,042 / 752,583 | 332,604 / 354,459 / 8905,000 | 6,296 / 6,770 / 14,111 | 6,236 / 6,646 / 166,969 | −0,045703 / −0,071888 | — |
| T2 | 96 | 512 | Cross Metal | charge | 351,563 / 383,334 / 14140,958 | 353,750 / 381,750 / 5049,250 | 6,592 / 7,188 / 265,143 | 6,633 / 7,158 / 94,673 | +0,006253 / −0,024225 | — |
| T3 | 48 | 64 | Init | vide | 16,166 / 19,291 / 118,625 | 15,875 / 19,375 / 132,250 | 1,212 / 1,447 / 8,897 | 1,191 / 1,453 / 9,919 | −0,003150 / +0,006300 | — |
| T3 | 48 | 64 | Init | charge | 16,791 / 18,041 / 94,459 | 16,833 / 17,583 / 267,667 | 1,259 / 1,353 / 7,084 | 1,262 / 1,319 / 20,075 | +0,003150 / −0,046800 | — |
| T3 | 48 | 64 | Init | prise | 18,208 / 22,334 / 2464,375 | 18,625 / 21,875 / 73,750 | 1,366 / 1,675 / 184,828 | 1,397 / 1,641 / 5,531 | −0,009375 / +0,021825 | 14 336 |
| T3 | 48 | 64 | Cross Metal | vide | 39,000 / 43,500 / 142,083 | 39,125 / 44,250 / 148,791 | 2,925 / 3,263 / 10,656 | 2,934 / 3,319 / 11,159 | +0,015600 / +0,109350 | — |
| T3 | 48 | 64 | Cross Metal | charge | 42,959 / 52,458 / 638,541 | 42,125 / 52,625 / 302,291 | 3,222 / 3,934 / 47,891 | 3,159 / 3,947 / 22,672 | −0,039113 / +0,143775 | — |
| T3 | 48 | 64 | Cross Metal | prise | 42,208 / 53,709 / 1093,625 | 42,563 / 54,916 / 1015,583 | 3,166 / 4,028 / 82,022 | 3,192 / 4,119 / 76,169 | +0,040650 / −0,006225 | 14 336 |
| T3 | 48 | 512 | Init | vide | 125,458 / 140,000 / 2999,500 | 125,855 / 166,500 / 18719,042 | 1,176 / 1,313 / 28,120 | 1,180 / 1,561 / 175,491 | +0,017972 / +0,174225 | — |
| T3 | 48 | 512 | Init | charge | 138,583 / 153,334 / 561,208 | 139,583 / 152,166 / 2225,375 | 1,299 / 1,438 / 5,261 | 1,309 / 1,427 / 20,863 | +0,004486 / −0,002738 | — |
| T3 | 48 | 512 | Init | prise | 136,709 / 153,584 / 244,792 | 136,708 / 152,125 / 242,708 | 1,282 / 1,440 / 2,295 | 1,282 / 1,426 / 2,275 | −0,011325 / −0,018741 | 14 336 |
| T3 | 48 | 512 | Cross Metal | vide | 305,375 / 316,667 / 2129,167 | 308,333 / 353,041 / 669,000 | 2,863 / 2,969 / 19,961 | 2,891 / 3,310 / 6,272 | +0,033984 / +0,283594 | — |
| T3 | 48 | 512 | Cross Metal | charge | 325,959 / 360,500 / 2873,166 | 325,354 / 353,708 / 732,292 | 3,056 / 3,380 / 26,936 | 3,050 / 3,316 / 6,865 | −0,005662 / −0,117188 | — |
| T3 | 48 | 512 | Cross Metal | prise | 328,125 / 364,333 / 2169,417 | 327,209 / 361,584 / 935,125 | 3,076 / 3,416 / 20,338 | 3,068 / 3,390 / 8,767 | +0,020119 / +0,015619 | 14 336 |
| T3 | 96 | 64 | Init | vide | 14,959 / 17,958 / 85,125 | 15,666 / 18,917 / 115,167 | 2,244 / 2,694 / 12,769 | 2,350 / 2,838 / 17,275 | 0,000000 / +0,031350 | — |
| T3 | 96 | 64 | Init | charge | 16,708 / 17,166 / 71,167 | 16,750 / 17,250 / 57,500 | 2,506 / 2,575 / 10,675 | 2,513 / 2,587 / 8,625 | +0,006300 / +0,012450 | — |
| T3 | 96 | 64 | Init | prise | 16,750 / 17,209 / 60,333 | 17,208 / 17,667 / 84,542 | 2,513 / 2,581 / 9,050 | 2,581 / 2,650 / 12,681 | +0,068700 / +0,068700 | 14 336 |
| T3 | 96 | 64 | Cross Metal | vide | 38,333 / 39,417 / 137,416 | 38,458 / 39,625 / 165,333 | 5,750 / 5,913 / 20,612 | 5,769 / 5,944 / 24,800 | +0,018750 / +0,049950 | — |
| T3 | 96 | 64 | Cross Metal | charge | 40,792 / 43,792 / 133,417 | 40,792 / 44,208 / 111,375 | 6,119 / 6,569 / 20,013 | 6,119 / 6,631 / 16,706 | −0,006300 / +0,024900 | — |
| T3 | 96 | 64 | Cross Metal | prise | 40,625 / 41,917 / 86,708 | 41,250 / 42,584 / 104,708 | 6,094 / 6,288 / 13,006 | 6,188 / 6,388 / 15,706 | +0,087600 / +0,093750 | 14 336 |
| T3 | 96 | 512 | Init | vide | 115,708 / 119,375 / 211,250 | 117,041 / 119,250 / 236,875 | 2,170 / 2,238 / 3,961 | 2,195 / 2,236 / 4,441 | +0,003919 / −0,013275 | — |
| T3 | 96 | 512 | Init | charge | 130,250 / 133,584 / 185,458 | 130,917 / 134,875 / 329,667 | 2,442 / 2,505 / 3,477 | 2,455 / 2,529 / 6,181 | +0,010931 / +0,021862 | — |
| T3 | 96 | 512 | Init | prise | 130,875 / 135,542 / 366,834 | 131,583 / 135,208 / 257,666 | 2,454 / 2,541 / 6,878 | 2,467 / 2,535 / 4,831 | +0,013275 / −0,003131 | 14 336 |
| T3 | 96 | 512 | Cross Metal | vide | 301,208 / 308,292 / 427,791 | 302,167 / 311,458 / 439,833 | 5,648 / 5,780 / 8,021 | 5,666 / 5,840 / 8,247 | +0,017184 / +0,008588 | — |
| T3 | 96 | 512 | Cross Metal | charge | 320,084 / 329,709 / 599,458 | 319,416 / 329,333 / 548,167 | 6,002 / 6,182 / 11,240 | 5,989 / 6,175 / 10,278 | −0,010162 / −0,014831 | — |
| T3 | 96 | 512 | Cross Metal | prise | 319,666 / 329,083 / 478,084 | 320,084 / 329,917 / 668,167 | 5,994 / 6,170 / 8,964 | 6,002 / 6,186 / 12,528 | +0,015234 / +0,023419 | 14 336 |

</details>

<details>
<summary>ARCH-G4 n° 455.4 · 40 configurations</summary>

| Série | kHz | Bloc | Preset | Cas | Témoin µs | Candidat µs | Témoin % | Candidat % | Δ médiane / P95 (points) | Prises |
|---|---:|---:|---|---|---|---|---|---|---|---:|
| T2 | 48 | 64 | Init | vide | 16,791 / 22,375 / 345,292 | 16,708 / 55,208 / 17164,958 | 1,259 / 1,678 / 25,897 | 1,253 / 4,141 / 1287,372 | −0,012487 / +0,118650 | — |
| T2 | 48 | 64 | Init | charge | 18,208 / 19,959 / 181,583 | 18,645 / 63,208 / 1515,292 | 1,366 / 1,497 / 13,619 | 1,398 / 4,741 / 113,647 | +0,007762 / +2,071875 | — |
| T2 | 48 | 64 | Cross Metal | vide | 44,250 / 135,125 / 1939,250 | 44,000 / 135,292 / 732,167 | 3,319 / 10,134 / 145,444 | 3,300 / 10,147 / 54,913 | −0,018712 / +0,012525 | — |
| T2 | 48 | 64 | Cross Metal | charge | 47,041 / 146,250 / 379,000 | 47,959 / 153,250 / 3589,042 | 3,528 / 10,969 / 28,425 | 3,597 / 11,494 / 269,178 | +0,068775 / +0,484425 | — |
| T2 | 48 | 512 | Init | vide | 133,167 / 441,542 / 1640,625 | 133,250 / 444,791 / 13271,083 | 1,248 / 4,139 / 15,381 | 1,249 / 4,170 / 124,416 | +0,004294 / +0,048431 | — |
| T2 | 48 | 512 | Init | charge | 152,104 / 521,208 / 38836,416 | 150,729 / 519,500 / 22222,875 | 1,426 / 4,886 / 364,091 | 1,413 / 4,870 / 208,339 | −0,008592 / +0,003516 | — |
| T2 | 48 | 512 | Cross Metal | vide | 348,604 / 1036,125 / 16992,291 | 353,354 / 1065,500 / 6031,916 | 3,268 / 9,714 / 159,303 | 3,313 / 9,989 / 56,549 | +0,038869 / +0,318366 | — |
| T2 | 48 | 512 | Cross Metal | charge | 373,604 / 1150,875 / 18213,500 | 374,708 / 1164,875 / 9820,541 | 3,503 / 10,789 / 170,752 | 3,513 / 10,921 / 92,068 | +0,024802 / +0,206250 | — |
| T2 | 96 | 64 | Init | vide | 16,583 / 56,625 / 736,000 | 16,666 / 50,667 / 3458,500 | 2,487 / 8,494 / 110,400 | 2,500 / 7,600 / 518,775 | +0,012600 / −0,375000 | — |
| T2 | 96 | 64 | Init | charge | 18,480 / 61,458 / 595,459 | 18,458 / 62,375 / 128,292 | 2,772 / 9,219 / 89,319 | 2,769 / 9,356 / 19,244 | +0,012450 / +0,018750 | — |
| T2 | 96 | 64 | Cross Metal | vide | 43,125 / 134,500 / 1625,417 | 43,375 / 136,167 / 2013,667 | 6,469 / 20,175 / 243,813 | 6,506 / 20,425 / 302,050 | +0,024900 / +0,331350 | — |
| T2 | 96 | 64 | Cross Metal | charge | 45,583 / 144,042 / 1527,208 | 45,583 / 141,875 / 1357,958 | 6,837 / 21,606 / 229,081 | 6,837 / 21,281 / 203,694 | +0,087450 / +0,100050 | — |
| T2 | 96 | 512 | Init | vide | 126,375 / 427,083 / 20423,375 | 125,834 / 428,958 / 15800,625 | 2,370 / 8,008 / 382,938 | 2,359 / 8,043 / 296,262 | −0,004687 / +0,050794 | — |
| T2 | 96 | 512 | Init | charge | 144,145 / 366,708 / 1494,500 | 142,333 / 484,667 / 1626,542 | 2,703 / 6,876 / 28,022 | 2,669 / 9,088 / 30,498 | +0,027337 / −0,022650 | — |
| T2 | 96 | 512 | Cross Metal | vide | 335,084 / 602,292 / 6484,542 | 339,896 / 692,208 / 4901,459 | 6,283 / 11,293 / 121,585 | 6,373 / 12,979 / 91,902 | +0,108206 / +2,884369 **FAIL** | — |
| T2 | 96 | 512 | Cross Metal | charge | 352,688 / 887,417 / 3566,541 | 353,333 / 727,542 / 2677,916 | 6,613 / 16,639 / 66,873 | 6,625 / 13,641 / 50,211 | −0,026578 / −6,491400 | — |
| T3 | 48 | 64 | Init | vide | 16,666 / 55,416 / 799,417 | 16,625 / 54,750 / 630,959 | 1,250 / 4,156 / 59,956 | 1,247 / 4,106 / 47,322 | −0,009375 / −0,006225 | — |
| T3 | 48 | 64 | Init | charge | 18,667 / 62,667 / 1838,583 | 18,770 / 23,541 / 1577,875 | 1,400 / 4,700 / 137,894 | 1,408 / 1,766 / 118,341 | −0,001538 / −0,421875 | — |
| T3 | 48 | 64 | Init | prise | 18,584 / 62,250 / 2045,375 | 18,833 / 28,500 / 710,625 | 1,394 / 4,669 / 153,403 | 1,412 / 2,138 / 53,297 | +0,037500 / +0,037575 | 14 336 |
| T3 | 48 | 64 | Cross Metal | vide | 44,583 / 136,917 / 2515,583 | 44,417 / 138,292 / 4514,583 | 3,344 / 10,269 / 188,669 | 3,331 / 10,372 / 338,594 | +0,021862 / −0,065625 | — |
| T3 | 48 | 64 | Cross Metal | charge | 46,292 / 139,250 / 2626,292 | 46,500 / 149,833 / 9832,625 | 3,472 / 10,444 / 196,972 | 3,487 / 11,237 / 737,447 | +0,024975 / +0,793725 | — |
| T3 | 48 | 64 | Cross Metal | prise | 47,542 / 160,750 / 21447,125 | 48,688 / 169,375 / 1555,583 | 3,566 / 12,056 / 1608,534 | 3,652 / 12,703 / 116,669 | +0,053100 / −0,037575 | 14 336 |
| T3 | 48 | 512 | Init | vide | 131,583 / 345,250 / 3727,083 | 132,375 / 431,167 / 3445,875 | 1,234 / 3,237 / 34,941 | 1,241 / 4,042 / 32,305 | +0,027347 / +0,054300 | — |
| T3 | 48 | 512 | Init | charge | 142,458 / 194,208 / 3956,916 | 141,708 / 307,584 / 2956,000 | 1,336 / 1,821 / 37,096 | 1,329 / 2,884 / 27,712 | +0,009375 / +0,121491 | — |
| T3 | 48 | 512 | Init | prise | 141,209 / 484,792 / 13456,000 | 145,334 / 498,042 / 12591,917 | 1,324 / 4,545 / 126,150 | 1,363 / 4,669 / 118,049 | +0,034772 / +0,090244 | 14 336 |
| T3 | 48 | 512 | Cross Metal | vide | 329,541 / 352,333 / 9584,084 | 331,458 / 361,834 / 8939,000 | 3,089 / 3,303 / 89,851 | 3,107 / 3,392 / 83,803 | +0,008208 / −0,036319 | — |
| T3 | 48 | 512 | Cross Metal | charge | 355,291 / 497,333 / 4202,792 | 351,917 / 391,042 / 1549,458 | 3,331 / 4,662 / 39,401 | 3,299 / 3,666 / 14,526 | −0,002733 / −0,968353 | — |
| T3 | 48 | 512 | Cross Metal | prise | 355,084 / 434,958 / 3734,834 | 354,938 / 419,666 / 6988,500 | 3,329 / 4,078 / 35,014 | 3,328 / 3,934 / 65,517 | +0,013467 / +0,277350 | 14 336 |
| T3 | 96 | 64 | Init | vide | 16,125 / 18,458 / 244,625 | 16,083 / 54,291 / 257,625 | 2,419 / 2,769 / 36,694 | 2,412 / 8,144 / 38,644 | −0,006300 / +0,537600 | — |
| T3 | 96 | 64 | Init | charge | 17,959 / 18,958 / 200,459 | 18,542 / 23,875 / 210,708 | 2,694 / 2,844 / 30,069 | 2,781 / 3,581 / 31,606 | +0,081150 / +0,356250 | — |
| T3 | 96 | 64 | Init | prise | 18,000 / 18,792 / 224,250 | 18,542 / 19,542 / 194,833 | 2,700 / 2,819 / 33,638 | 2,781 / 2,931 / 29,225 | +0,075000 / +0,093750 | 14 336 |
| T3 | 96 | 64 | Cross Metal | vide | 41,625 / 129,958 / 606,208 | 41,708 / 47,125 / 619,166 | 6,244 / 19,494 / 90,931 | 6,256 / 7,069 / 92,875 | +0,012450 / −12,631200 | — |
| T3 | 96 | 64 | Cross Metal | charge | 44,250 / 48,334 / 241,791 | 44,125 / 47,000 / 197,417 | 6,638 / 7,250 / 36,269 | 6,619 / 7,050 / 29,613 | −0,006300 / −0,225000 | — |
| T3 | 96 | 64 | Cross Metal | prise | 44,083 / 48,167 / 317,000 | 44,792 / 48,250 / 184,958 | 6,612 / 7,225 / 47,550 | 6,719 / 7,237 / 27,744 | +0,100050 / −0,018600 | 14 336 |
| T3 | 96 | 512 | Init | vide | 124,291 / 129,791 / 568,750 | 125,063 / 133,500 / 2039,291 | 2,330 / 2,434 / 10,664 | 2,345 / 2,503 / 38,237 | +0,006244 / +0,032044 | — |
| T3 | 96 | 512 | Init | charge | 140,750 / 150,750 / 877,875 | 141,750 / 152,625 / 1631,583 | 2,639 / 2,827 / 16,460 | 2,658 / 2,862 / 30,592 | +0,011719 / +0,077344 | — |
| T3 | 96 | 512 | Init | prise | 142,292 / 152,667 / 3301,458 | 143,416 / 154,500 / 680,334 | 2,668 / 2,863 / 61,902 | 2,689 / 2,897 / 12,756 | +0,018769 / +0,059362 | 14 336 |
| T3 | 96 | 512 | Cross Metal | vide | 329,063 / 349,625 / 1594,417 | 331,416 / 351,459 / 2795,667 | 6,170 / 6,555 / 29,895 | 6,214 / 6,590 / 52,419 | +0,050775 / +0,003131 | — |
| T3 | 96 | 512 | Cross Metal | charge | 351,583 / 375,708 / 1687,375 | 351,604 / 390,542 / 2325,416 | 6,592 / 7,045 / 31,638 | 6,593 / 7,323 / 43,602 | +0,053128 / +0,267187 | — |
| T3 | 96 | 512 | Cross Metal | prise | 359,604 / 385,500 / 1349,250 | 361,104 / 392,625 / 2444,792 | 6,743 / 7,228 / 25,298 | 6,771 / 7,362 / 45,840 | +0,045300 / +0,364069 | 14 336 |

</details>

<details>
<summary>ARCH-G4 n° 454.2 · 16 configurations</summary>

| Série | kHz | Bloc | Preset | Cas | Témoin µs | Candidat µs | Témoin % | Candidat % | Δ médiane / P95 (points) | Prises |
|---|---:|---:|---|---|---|---|---|---|---|---:|
| T2 | 48 | 64 | Init | vide | 16,291 / 18,542 / 129,625 | 16,167 / 20,042 / 879,834 | 1,222 / 1,391 / 9,722 | 1,213 / 1,503 / 65,988 | −0,003075 / +0,131250 | — |
| T2 | 48 | 64 | Init | charge | 18,083 / 21,125 / 300,209 | 18,125 / 20,041 / 128,958 | 1,356 / 1,584 / 22,516 | 1,359 / 1,503 / 9,672 | −0,006300 / −0,087525 | — |
| T2 | 48 | 64 | Cross Metal | vide | 43,125 / 64,416 / 1915,917 | 43,416 / 84,834 / 2908,167 | 3,234 / 4,831 / 143,694 | 3,256 / 6,363 / 218,113 | −0,003150 / −0,018750 | — |
| T2 | 48 | 64 | Cross Metal | charge | 45,750 / 53,416 / 2957,875 | 45,834 / 56,167 / 713,875 | 3,431 / 4,006 / 221,841 | 3,438 / 4,213 / 53,541 | +0,046875 / +0,065625 | — |
| T2 | 48 | 512 | Init | vide | 130,667 / 182,583 / 1853,542 | 133,083 / 251,333 / 12594,916 | 1,225 / 1,712 / 17,377 | 1,248 / 2,356 / 118,077 | −0,001561 / −0,019528 | — |
| T2 | 48 | 512 | Init | charge | 145,958 / 209,667 / 16214,417 | 151,125 / 335,875 / 29719,708 | 1,368 / 1,966 / 152,010 | 1,417 / 3,149 / 278,622 | +0,048436 / +0,784762 | — |
| T2 | 48 | 512 | Cross Metal | vide | 353,396 / 1117,708 / 15990,459 | 361,604 / 865,375 / 18310,542 | 3,313 / 10,479 / 149,911 | 3,390 / 8,113 / 171,661 | +0,018356 / −0,616013 | — |
| T2 | 48 | 512 | Cross Metal | charge | 394,291 / 1183,125 / 19225,292 | 377,646 / 1201,708 / 8196,625 | 3,696 / 11,092 / 180,237 | 3,540 / 11,266 / 76,843 | −0,043162 / +0,129291 | — |
| T2 | 96 | 64 | Init | vide | 16,563 / 54,375 / 1086,542 | 16,667 / 54,041 / 236,500 | 2,484 / 8,156 / 162,981 | 2,500 / 8,106 / 35,475 | +0,018600 / −0,262350 | — |
| T2 | 96 | 64 | Init | charge | 18,250 / 20,125 / 1178,583 | 18,375 / 23,625 / 184,750 | 2,737 / 3,019 / 176,787 | 2,756 / 3,544 / 27,712 | +0,018600 / +0,568650 | — |
| T2 | 96 | 64 | Cross Metal | vide | 43,334 / 140,917 / 1749,958 | 43,750 / 142,625 / 10161,917 | 6,500 / 21,138 / 262,494 | 6,563 / 21,394 / 1524,288 | 0,000000 / +0,368550 | — |
| T2 | 96 | 64 | Cross Metal | charge | 47,667 / 147,458 / 7768,042 | 47,792 / 150,000 / 3015,458 | 7,150 / 22,119 / 1165,206 | 7,169 / 22,500 / 452,319 | +0,012450 / +0,518700 | — |
| T2 | 96 | 512 | Init | vide | 129,375 / 438,917 / 12517,958 | 130,208 / 441,666 / 20532,500 | 2,426 / 8,230 / 234,712 | 2,441 / 8,281 / 384,984 | +0,013678 / +0,007819 | — |
| T2 | 96 | 512 | Init | charge | 151,917 / 483,625 / 3635,125 | 154,292 / 484,250 / 3378,541 | 2,848 / 9,068 / 68,159 | 2,893 / 9,080 / 63,348 | +0,018750 / +0,058594 | — |
| T2 | 96 | 512 | Cross Metal | vide | 359,333 / 1129,833 / 54199,584 | 368,813 / 1128,917 / 16372,000 | 6,737 / 21,184 / 1016,242 | 6,915 / 21,167 / 306,975 | −0,036319 / −0,238275 | — |
| T2 | 96 | 512 | Cross Metal | charge | 396,209 / 1082,208 / 6989,250 | 395,750 / 909,542 / 6517,416 | 7,429 / 20,291 / 131,048 | 7,420 / 17,054 / 122,202 | +0,035541 / −0,013275 | — |

</details>

## Interface, résultats historiques et limites

L’envoi 4 donne 246 critères du cœur (8 FAIL déjà documentés), 340 du processeur (AUT-02 déjà documenté et 19 autres FAIL), 36 du moteur T1 (zéro FAIL) et sept du banc indépendant (zéro FAIL). Les échecs déjà inscrits dans la barrière sont distincts des 19 suivants. Tous restent visibles. [Preuve R2-B2 n° 216](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run216.2-eef2e43/barrier.txt) · [Preuve R2-B2 n° 217](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run217-1d6adf5/barrier.txt).

`RG-FLOW`, `UI04-CLIP`, `TRK-G`, `HUD-CTX`, `B204-APPLY`, `M1-APPLY`, `MICRO-COLON`, `ENG-TEXT`, `BAR-R1`, `RI-HOLD-02`, `RI-HOLD-05`, `MX-SYNC-01`, `MX-LAY-01`, `MX-COST-01`, `MO-RING-GAP-01`, `RP-TXT-01`, `RP-GEST-01`, `BL-COST-01`, `S-COST-01`.

Comparaison des noms et des motifs avec le n° 455.5, puis entre les n° 459 et 460 et les passages R2-B2 correspondants. Les effectifs observés par les deux tests de texte augmentent comme prévu. Les trois contrôles de coût varient en millisecondes. Aucun nouveau motif d’échec identifié.

- ENG-TEXT retrouve les mêmes 26 fragments français après traduction. Les fichiers contiennent 716 littéraux au n° 455.5, 765 au n° 459 et 773 au n° 460. La comparaison des 26 textes retrouve le même ensemble après neutralisation des seuls numéros de ligne.
- RP-TXT-01 garde l’écart `ui.bar.presets`. De 933 à 979 lignes, aucun identifiant du registre sans texte. Les 1 027 commandes sondées conservent 983 bulles et 44 absences. RP-FIT-01 couvre 3 916 variantes. LBL-TABLE conserve les 2 957 occurrences, dont 537 options. UI04-COV, UI04-BIND et AX-01 gardent les 735 commandes, avec 46 accès par l’hôte et 1 788 états explorés.
- Au n° 460, MX-COST-01 conserve les 120 zones invalidées et mesure 31,27 ms pour le réseau à 64 liaisons, échelle 2. BL-COST-01 mesure 4,88 ms. S-COST-01 mesure 4,37 ms pour SETUP et 6,91 ms pour TOOLS. Les coûts sont relevés à part des contrôles de calcul audio.

### BL-FLUID-01, relevé distinct

| CI | Opération lente ms | APPLY ms | CREATE ms | Verdict |
|---|---:|---:|---:|---|
| ARCH-G4 454.2 | 13,0 | 25,7 | 23,0 | PASS |
| ARCH-G4 455.4 | 14,0 | 24,9 | 22,6 | PASS |
| R2-B2 215.4 | 14,2 | 26,1 | 23,8 | PASS |
| ARCH-G4 455.5 | 11,9 | 24,1 | 19,4 | PASS |
| ARCH-G4 459.2 | 14,0 | 25,0 | 22,5 | PASS |
| R2-B2 216.2 | 44,8 | 23,3 | **69,6 puis 41,8** | PASS |
| ARCH-G4 460 | 14,7 | 25,2 | 27,8 | PASS |
| R2-B2 217 | 17,4 | 20,5 | 30,5 | PASS |

Le dépassement isolé de 50 ms pour CREATE au n° 216.2 ne s’est pas répété à la seconde mesure du test. Le critère existant exige une répétition pour conclure à l’échec. Aucune relance du passage pour ce motif.

## Projet d’amendement du verrou

**À soumettre au propriétaire.** Proposition relative au [§ 9 en vigueur](../V1-DSP-FINAL-LOCK.md). La décision du 14 décembre autorisait le développement dans le périmètre du plan. La validation de la référence proposée reste distincte.

| Élément | Référence en vigueur | Proposition après T3 |
|---|---|---|
| Commit de référence | `b1042494d8f2c6763294e4e77e2d378d13c84fb7` | `1d6adf528385448c17c3fa8f3824dd73abd5c7ce` |
| Arbre Git `source/` | `1d77242111caf17e8240721bbccddec3f12068cb` | `967723e8b89662f1e941f36dead02194f87e5777` |
| Copie T1 `source/tensor/` | `77ca1ca1670909acd1ebe87bff0890cc68b91137` | Même arbre et mêmes 17 empreintes |
| Synthèse et MATRIX | Voix unique, clavier prioritaire à égalité en Last, CC64 réservé au clavier, 37 sources, 64 liaisons dont 16 Audio au maximum | Identiques. Protection du RANDOM sonore pour TENSOR en Source ou Via. Aucune destination ni famille TENSOR. |
| Registre | 735 bases sonores | Préfixe inchangé, 46 bases de projet en plus. Rate, Swing, CV A à D Output et Pattern automatisables. Les 39 autres sont enregistrées avec le projet. |
| États | Lecture v1–8 et écriture v6, v7 ou v8 | Lecture v1–9. Projet v9 si une valeur ou donnée TENSOR diffère du défaut. Sinon v8 si TENSOR est en Source ou Via, v7 si une liaison de topologie est OFF, v6 dans les autres cas. Presets limités au son en v6–8. |
| Lecture | Quatre CV et séquenceur natif | Seize mémoires, 64 pas, deux contextes direct et export. Sélection Pattern à la frontière native, édition figée sur la cible initiale, publication par génération. |
| Calcul | `Sequencer.cpp` en calcul strict | Même règle pour `TensorComposition.cpp`, sans contraction ni calcul rapide. `source/dsp/` intact. |
| Témoins | T1, T2, LOCK et temps réel | Conserver ces contrôles, les deux références historiques et les vingt T3. Maintenir les seuils et les témoins négatifs. |

**Texte soumis.** Retenir, si le propriétaire le valide, l’arbre `source/` de `1d6adf52` comme nouvelle référence après les trois commits de code T3. L’exception couvre exclusivement S01 à S17, P01, P02 et les données U01 inventoriées ci-dessus. Conserver les réserves existantes, la copie T1 figée, le rapport distinct et l’accord préalable pour toute modification future de `source/`. L’empreinte retenue après validation permettrait de contrôler `git diff 1d6adf52 -- source/`. Dans l’intervalle `b1042494` reste la seule référence.

**Limites.** Aucune maquette T4, aucun geste T5, aucune recette physique R7 dans Reason, aucun essai des entrées CV de Reason. La présentation des automatisations dans Reason, les données de transport réellement transmises et l’écoute restent à vérifier en T6 avec autorisation. La décision sur le verrou et l’autorisation du lot suivant relèvent du propriétaire.

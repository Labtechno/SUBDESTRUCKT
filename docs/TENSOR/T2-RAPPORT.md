# TENSOR T2 · Raccordement au moteur

**14 décembre 2026 · Branche `feature/arch-g4-full-development` · Envoi 5**

**21 résultats T2 sur 21 réussis dans [ARCH-G4 n° 449](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/job/151779962437).**
Les 36 résultats T1 et les 17 empreintes sont conformes. La barrière globale refuse toujours les 19 échecs
d’interface de référence. Aucun échec supplémentaire. [R2-B2 n° 214](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776255/job/151777853845)
retrouve les mêmes 19 échecs. Le test T2-OPS-01 va au bout et donne **PASS** dans les deux passages.

Les quatre sources sont disponibles dans la MATRIX. En production, les 16 mémoires restent silencieuses.
Seuls les bancs injectent des motifs. La recette physique R7 dans Reason attend une autorisation distincte.
Le [projet d’amendement](T2-PROJET-AMENDEMENT.md) est soumis au propriétaire. La référence du verrou reste `be4efd7e`.

## Envois et décisions

Les références sont le [plan figé à d4933c0](https://github.com/Labtechno/SUBDESTRUCKT/blob/d4933c0e962b801386700968e4b8466bd2775250/docs/TENSOR/T2-PLAN.md),
la [phase 2 de la consigne](CONSIGNE-CODEX-T2.md) et le [cadrage](CADRAGE-2026-12-14.md).
Chaque envoi de code a attendu les verdicts de l’envoi précédent. Les liens des commits ouvrent leurs différences.

| Envoi | Commit et contenu | ARCH-G4 | R2-B2 | Résultats T2 alors exigés |
|---|---|---|---|---|
| 1 | [5600ae73](https://github.com/Labtechno/SUBDESTRUCKT/commit/5600ae73043b436fc607fe8be925c7b0d09e6bef) · Pilotes, témoin indépendant et contrôle négatif sur produit inchangé | [444](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49290070207/job/151666535778) | Non déclenché | 2/2 PASS |
| 2 | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073) · Transport, sorties natives et plugin | [445](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49300644465/job/151691719522) | [212](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49300644469/job/151691719435) | 8/8 PASS |
| 3 | [4d53330c](https://github.com/Labtechno/SUBDESTRUCKT/commit/4d53330cbd97700123b8ce53fdc03ead42fef3f5) · Notes, sécurité et temps réel | [446](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49310298989/job/151725732587) | [213](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49310299138/job/151725731906) | 13/13 PASS |
| 4 | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7) · MATRIX, RANDOM, état, interface et mesure CPU | [449](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122) | [214, tentative 2](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776255/attempts/2) | 21/21 PASS |
| 5 | Le présent rapport et le projet d’amendement uniquement | Verdict à relever après publication dans le rapport de transmission | Selon déclenchement | Même inventaire obligatoire |

**Verdicts globaux des envois 1 à 4** — Tous les passages indiqués ont échoué sur les mêmes 19 résultats
non attendus. Pour le n° 445, la tâche RealtimeSanitizer annulée avant exécution a été
[relancée sur le même commit](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49300644465/job/151711993908) et réussie. Même absence
de journal et d’étapes pour la première tentative de R2-B2 n° 214. Le verdict ci-dessus vient de la
suite complète relancée à commit identique. Les envois ont utilisé le connecteur GitHub en raison de
l’absence d’authentification Git HTTPS locale. Le contenu distant a été comparé aux arbres Git locaux.

### Autorisation applicable aux seize lignes

Le [14 décembre vers 13 h 39](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L392-L398), le propriétaire a choisi « Feu vert (Recommandé) »
pour les 14 fichiers du cœur et les deux fichiers du plugin, avec la précision « Verrou levé pour ces seuls changements »
et « Oui, une note à la fois (Recommandé) ». Même accord pour la seule bulle `ui.mx.source`,
« Oui, le valider (Recommandé) ». Les renvois dans le tableau précisent les choix complémentaires.

- [Q1, Q2 et Q3](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L375-L385) du 14 décembre — « Celle du clavier (Recommandé) » en cas d’égalité en Last,
  « Le clavier seul, pour garder le rythme de TENSOR (Recommandé) » pour CC64,
  « Oui, protéger aussi ces liaisons (Recommandé) » pour Via.
- [A et C](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L325-L334) du 14 décembre vers 10 h 14 — « Non, jamais (Recommandé) » pour le RANDOM du synthé
  sur les liaisons issues de TENSOR et « Oui, avec le morceau (Recommandé) » pour les réglages de séquence.
  Dans T2, seuls les liens de modulation sont enregistrés. La section de projet des séquences relève de T3.

### Correspondance du plan et des différences

Chaque lien pointe sur le fichier du commit concerné. Les nombres comptent les lignes ajoutées et supprimées
dans ce commit. Les abréviations CLOCK, HOST, etc. désignent T2-CLOCK-01, T2-HOST-01, etc.
Les résultats complets figurent plus bas. Toutes les preuves de cette colonne passent au n° 449.

| Plan et fichier | Diff par commit | Changement vérifié | Preuves |
|---|---|---|---|
| S01 · `source/engine/TensorBridge.h` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-e003028e761938ab23ee7cfdc1f43323816c03a05063640e1fb5596675e86452) +86/−0 | Deux contextes fixes par instance, reliquat du lot, courbes, polarité et note émise. | CLOCK, OFF, RT |
| S02 · `source/engine/TensorBridge.cpp` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-d281ddc67b8743013e31e2ca6180e3f808ab390343eae9704e46a31fd188958d) +223/−0 | Transport, recalage, calcul natif et sorties par lots de 64 échantillons, gestion des fronts. | TR, CLOCK, NOTE, TIE, CV |
| S03 · `source/engine/MidiEvent.h` | [4d53330c](https://github.com/Labtechno/SUBDESTRUCKT/commit/4d53330cbd97700123b8ce53fdc03ead42fef3f5#diff-d7453cddcec71454181fc2fd3fd8e58e8b7fcd2d1e40a0fa612e4cdecf4183b3) +6/−4 | Origine de note, clavier par défaut. Ordre existant des catégories MIDI conservé. Q1 et Q2. | VOICE, MIDI-01 à 04 |
| S04 · `source/engine/Engine.h` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-9fc631d20c7181dee165a0a4a60a6f990f698319a061851ec6a1df6ee4a17c8c) +11/−0<br>[4d53330c](https://github.com/Labtechno/SUBDESTRUCKT/commit/4d53330cbd97700123b8ce53fdc03ead42fef3f5#diff-9fc631d20c7181dee165a0a4a60a6f990f698319a061851ec6a1df6ee4a17c8c) +15/−5<br>[b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-9fc631d20c7181dee165a0a4a60a6f990f698319a061851ec6a1df6ee4a17c8c) +3/−0 | Présences du transport, pont, pile typée, accès ami au banc. La relecture précalculée sert au témoin CPU. Q1 et Q2. | HOST, VOICE, RT, CPU |
| S05 · `source/engine/Engine.cpp` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-7265832e63dad9d7653fbea985c4d10e5cd25243cd19e017ebae2bea0d63d00a) +12/−0<br>[4d53330c](https://github.com/Labtechno/SUBDESTRUCKT/commit/4d53330cbd97700123b8ce53fdc03ead42fef3f5#diff-7265832e63dad9d7653fbea985c4d10e5cd25243cd19e017ebae2bea0d63d00a) +99/−48<br>[b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-7265832e63dad9d7653fbea985c4d10e5cd25243cd19e017ebae2bea0d63d00a) +28/−10 | Horloge, fusion des attaques et relâchements, voix unique, retour de rendu, modulation et télémétrie. Q1 et Q2. | R1, VOICE, SAFE, OFF, MOD, RT, CPU |
| S06 · `source/core/ModMatrix.h` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-d8db30ef8dfb2b9e7de005e9058e46fb2744fa97d80a92757e8859e40e2324b0) +12/−0 | Indices 34 à 37 après Y2 GL2. Détection commune de TENSOR en Source ou Via. A et Q3. | MOD, STATE, RND-01/02 |
| S07 · `source/core/ModMatrix.cpp` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-6d7daac13e89aec9c402fba62a96995dc2220dd1321c5be3e9ea29b9fa5e9763) +8/−0 | Noms stables tensor.a à tensor.d, libellés A à D, étage −1 et polarité par instance. | MOD, UI |
| S08 · `source/engine/ModRuntime.h` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-4133df39e48e0588fb6d2369f71abe7d917c67ff61fc00b455fdfb0acb811943) +2/−0 | Indices de courbe Source et Via précalculés dans chaque liaison compilée. | MOD, CPU |
| S09 · `source/engine/ModRuntime.cpp` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-e2676b6c7da7ce565733bee7f491c5fcf90083aca9f808489e2328241928a3a2) +3/−0 | Résolution des indices hors audio. Les anciennes sources conservent leurs indicateurs. | MOD, MOD-01 historique |
| S10 · `source/engine/Telemetry.h` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-69f1d60ef6ce962366159bcac3a41b41cb31973ff30d30a0ffb2dafe37a3ffc8) +1/−0 | Masque atomique des quatre polarités. Les valeurs sont publiées par instance. | TEL-INV, MOD, UI |
| S11 · `source/core/PresetOps.cpp` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-c7f464f7b7fdcff8d465631df73060726bff0fea6c0edd242efc95db9f7a65cd) +46/−7 | Exclusion des tirages et protection des liaisons, y compris au nettoyage et au contrôle des statuts. A et Q3. | RND-01/02, OPS |
| S12 · `source/core/RandomContext.cpp` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-9c4965fbd1939e30345b8aa14472b8af581cd783ae8fcf5a9b5cfda01e6aa394) +11/−4 | Conserver les dépendances sonores utiles sans autoriser le tirage des liaisons protégées. A et Q3. | RND-02, ST-RND-01 à 11 |
| S13 · `source/core/StateCodec.h` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-858407bf1be84dca369432a44b2a3225bc31787567d8f602184a907912b558d2) +8/−5 | Lecteur v8 et règle de choix de la version minimale. C. | STATE, LOCK-ST-01 |
| S14 · `source/core/StateCodec.cpp` | [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-6d7a1abfdab521b23e745690e681d2737c93706bd2c45eb218dc0a7a0b15b793) +4/−2 | Validation des deux noms avant publication. Écriture selon les liaisons, refus atomique des versions incompatibles. C. | STATE, STORE, REF, LOCK-ST-02, LOCK-OFF-01 |
| P01 · `plugin/PluginProcessor.h` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-95e6cdf01511f60a95b8a7ea6fa83d4d6cf0634c89b0b12f06663310a5e1ac0f) +1/−0 | Accès ami réservé au banc, sans commande publique ni nouveau champ persistant. | HOST, STORE |
| P02 · `plugin/PluginProcessor.cpp` | [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073#diff-38f9145c6999267ed654f0f36ce1ce5a322daebb7c31f36ad812bd2156865d4a) +30/−2 | Lecture des champs disponibles dans PositionInfo. Le chemin MIDI, la latence et l’appel moteur restent en place. | HOST, R1, G-18w, TA-R13w |

Entre [b4d73b8 et b1042494](https://github.com/Labtechno/SUBDESTRUCKT/compare/b4d73b8aa3be83ef252968a06aa6ab6418ee5b64...b1042494d8f2c6763294e4e77e2d378d13c84fb7),
14 fichiers dans `source/` (+569/−76, dont deux nouveaux) et deux dans `plugin/` (+31/−2).
Depuis `be4efd7e`, les 18 autres fichiers du cœur sont la copie T1, 17 fichiers et son relevé.
Aucun changement de `source/dsp/`, de la copie T1, de la table des paramètres ou de `tests/known_failures.txt` dans T2.

## T2-OPS-01 · Correction et verdict

Le [14 décembre vers 16 h 08](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L400-L420), « Oui, corriger et reprendre (Recommandé) ».
La trace locale du processus de test à 16 h 05 montre SIGSEGV dans la chaîne
`tk::result` → `vsnprintf` → `vfprintf` → `strlen`. Dans le format initial, `% s` faisait lire
un argument chaîne absent. [Ligne 341 du test](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/tests/wrapper/TensorTests.cpp#L340-L341),
avant et après correction locale, avant l’envoi 4.

```diff
-             "12 Via LFO1 / TENSOR A-D à 0, 25, 100 % sans verrou, Randomize, Mutate, Evolve, Undo/Redo et restauration");
+             "12 Via LFO1 / TENSOR A-D à 0, 25, 100 %% sans verrou, Randomize, Mutate, Evolve, Undo/Redo et restauration");
```

Comparaison de la fonction entière avant et après correction, un seul caractère ajouté. Aucun argument changé.
Le prédicat reste `tk::state().failures == before`. Le premier nouvel essai du banc seul, avec les mêmes
empreintes des bibliothèques cœur et plugin, a terminé avec le code 0, 1 111 contrôles et les trois résultats
HOST, OPS, STORE réussis. Le banc local incluant ensuite UI a terminé avec 1 117 contrôles, zéro échec.
La sortie montre bien « 100 % sans verrou ». Les deux suites complètes sur GitHub confirment ce résultat.

## Les 21 contrôles du plan

Résultats au commit `b1042494`. La deuxième colonne indique la portée et l’envoi de première inscription.
Le [journal n° 449](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/job/151779962437) fait foi. Les reprises de lignes en fin
de journal par la barrière ne sont pas de nouvelles exécutions. L’[inventaire](../../tests/expected_results.txt)
compte 13 résultats du cœur, quatre du wrapper et quatre comparaisons.

| Résultat | Portée · envoi | Verdict | Mesure ou vérification |
|---|---|---|---|
| T2-R1-01 | t2 · 1 | PASS | 84 paires stéréo + 84 à pont vide forcé, latences et bits identiques, altération d'un bit détectée |
| T2-REF-01 | t2 · 1 | PASS | 388 fichiers identiques, v6/v7 dans les deux sens, tirages historiques et 16 refus v8 atomiques |
| T2-FP-01 | t2 · 2 | PASS | 17 unités intactes, calcul strict isolé, trace BETA-05 native et production |
| T2-CPU-01 | t2 · 4 | PASS | 16 configurations, signaux identiques, 7 paires alternées × 2048 blocs après 256 de chauffe |
| T2-CLOCK-01 | core · 2 | PASS | 3 fréquences, 11 découpages de 1024 lots, changements de fréquence et témoin à 12032 |
| T2-TR-01 | core · 2 | PASS | 198 grilles, limites de tempo, ruptures, boucles, replis, Resync et RUN |
| T2-CV-01 | core · 2 | PASS | 4 courbes, modes croisés, 3 niveaux, Swing, Drift, sorties coupées et reprises |
| T2-OFF-01 | core · 2 | PASS | retour direct, 2 exports x 384 lots, fin et annulation, autorisations, Inconnu et Panic |
| T2-NOTE-01 | core · 3 | PASS | hauteurs et niveaux, 1/50/99 %, deux passes, refus, Swing, tempo, Mutation et départ à 12032 |
| T2-TIE-01 | core · 3 | PASS | Tie montant, descendant, identique, Rest, rebouclage, interruptions et enveloppes Voice/Note/Gate |
| T2-VOICE-01 | core · 3 | PASS | 6 modes et priorités, 108 confrontations à -1/0/+1, ordres de retrait et 128 touches avec Tie |
| T2-SAFE-01 | core · 3 | PASS | CC64 à 63/64, Drone, arrêt, Reset, CC123, CC120, Panic, 1 024 événements et front TENSOR |
| T2-RT-01 | core · 3 | PASS | 400 lots, 255 lots avec note, 396 modulés, masque CV 15, 0 allocations/libérations, 0 rejets |
| T2-RND-01 | core · 4 | PASS | matrices vide, mixte, protégée et pleine, 17e Audio, profils, familles, modes, réseaux et graines |
| T2-RND-02 | core · 4 | PASS | macros, Via, FM/CROSS, profondeur nulle, DELAY, banque et compteurs historiques |
| T2-MOD-01 | core · 4 | PASS | 37 sources, deux masques, 64/16, cycle, 73 728 points, écart maximal 1,47840472087 × 10⁻⁸ |
| T2-STATE-01 | core · 4 | PASS | v1 à v7, projet et preset, A-D en Source/Via, 576 allers-retours v8, retour v7 puis v6, rejets atomiques |
| T2-HOST-01 | wrapper · 2 | PASS | transport JUCE, replis, Panic, 16 mémoires vides, offsets clavier 17/143, MIDI intact, 16 blocs, 0 allocation(s) dans processBlock |
| T2-OPS-01 | wrapper · 4 | PASS | 12 Via LFO1 / TENSOR A-D à 0, 25, 100 % sans verrou, Randomize, Mutate, Evolve, Undo/Redo et restauration |
| T2-STORE-01 | wrapper · 4 | PASS | v8 entre trois instances, projet et .sdpreset, ordre des 8 liaisons, préférences et séquence séparées |
| T2-UI-01 | wrapper · 4 | PASS | TENSOR A-D, 37 sources, 8 familles. MATRIX et anneaux, bulles FR/EN, INS-INV et TEL-INV conformes |

- **Référence et son.** Deux arbres Release séparés et les mêmes entrées d’usine. Sept presets × quatre scénarios ×
  trois configurations. Les 84 passages forcés ont parcouru 118 321 lots directs, 36 008 lots d’export et
  59 983 segments DSP. La latence et les canaux stéréo sont identiques dans les deux séries.
- **Horloge et voix.** Le banc JUCE simule les champs présents et absents. Une seule pile distingue l’origine des notes.
  L’essai couvre les mêmes hauteurs, la priorité à −1, 0 et +1 échantillon, les changements de note liée, les arrêts,
  le retour de rendu et les autorisations. MIDI-01 à 04, TA-R13w et G-18w réussissent.
- **Modulation et état.** Plafonds de 64 liaisons et 16 Audio. L’écart maximal est inférieur à 10⁻⁶.
  MOD-01 et ST-RND-01 à 11 réussissent. ST-01 réussit les 300 états historiques et les 300 états à 37 sources.
  En v8, les noms de source et Via sont portés par les lignes `mod`. Retirer la dernière référence rétablit v7
  si une liaison de topologie est OFF, v6 sinon. Le lecteur historique refuse v8 sans modifier l’état courant.
- **Compilation et temps réel.** Seul `Sequencer.cpp` reçoit le calcul strict dans le cœur Apple Clang.
  Les 17 unités historiques conservent leurs options. G-18rt et G-18rt-neg réussissent avec
  [T2-RT-01 actif](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/job/151779962370). Le témoin négatif détecte son allocation
  volontaire. Aucune allocation ou libération mesurée par G-18w.
- **Inventaire.** [INV-01 et LB-10](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/job/151779961821) réussissent.
  Le contrôle de portée `t2` refuse absence, doublon, échec et interruption. La synthèse des quatre
  comparaisons donne zéro échec et le code 0. Les contrôles T1 et les trois LOCK restent distincts.
  Les bancs et leurs raisons sont [déclarés en détail](../REMISE-EN-ORDRE-CI.md#tensor-t2--14-décembre-2026).

## Mesures CPU du n° 449

Machine virtuelle GitHub Apple M1 arm64, 3 processeurs logiques, 7 168 Mio, macOS 15.8.3 (24H241),
Xcode 16.4 et Apple Clang 17.0.0, JUCE 9.0.6. Release, qualité Normal, éditeur fermé.
Le [pilote](../../tests/tensor-integration/cpu.cpp) mesure `process` de l’extérieur.
À vide, le témoin est `b4d73b8` au même clavier. En charge, le témoin est le candidat avec relecture
des mêmes notes et courbes précalculées. Le candidat actif joue le motif Charge avec quatre liaisons.
L’[outil de comparaison](../../tests/tensor-integration/compare.py) a vérifié les octets audio avant chronométrage.

**Budgets respectés dans les 16 cas.** Surcoûts maximaux observés en points de temps de bloc, médiane puis 95ᵉ centile.

| État | Médiane observée / limite | 95ᵉ centile observé / limite |
|---|---:|---:|
| À vide | 0,051638 / 0,5 | 0,328894 / 1 |
| En charge | 0,065241 / 2 | 0,714844 / 5 |

Chaque série comporte 256 blocs de chauffe et 2 048 mesurés. Sept paires alternées, aucune élimination.
Les durées sont la médiane des sept médianes, la médiane des sept 95ᵉ centiles et le maximum absolu,
en microsecondes. Les deux colonnes de droite donnent la médiane et le 95ᵉ centile, en pourcentage du temps
de bloc pour le candidat, puis en points d’écart. Chaque écart est la médiane des sept différences appariées.
Il peut donc différer de la soustraction des deux colonnes de durées.

| Hz · bloc · preset · état | Témoin µs, méd. / p95 / max. | Candidat µs, méd. / p95 / max. | Candidat % | Écart en points |
|---|---:|---:|---:|---:|
| 48000 · 64 · Init · vide | 16,334 / 20,417 / 3360,416 | 16,209 / 19,333 / 107,750 | 1,216 / 1,450 | -0,009375 / -0,150000 |
| 48000 · 64 · Init · charge | 18,375 / 35,334 / 1624,167 | 18,625 / 30,791 / 7293,208 | 1,397 / 2,309 | 0,003150 / 0,087450 |
| 48000 · 64 · Cross Metal · vide | 46,375 / 157,958 / 21369,667 | 47,584 / 145,792 / 63876,042 | 3,569 / 10,934 | 0,051638 / 0,328200 |
| 48000 · 64 · Cross Metal · charge | 48,542 / 153,250 / 5715,917 | 48,834 / 160,042 / 4029,958 | 3,663 / 12,003 | 0,043725 / 0,678075 |
| 48000 · 512 · Init · vide | 134,417 / 432,750 / 6290,625 | 133,958 / 288,250 / 2259,000 | 1,256 / 2,702 | -0,002541 / -0,186722 |
| 48000 · 512 · Init · charge | 154,875 / 385,458 / 30116,375 | 157,875 / 499,792 / 35149,334 | 1,480 / 4,686 | 0,037889 / 0,714844 |
| 48000 · 512 · Cross Metal · vide | 367,688 / 827,375 / 32924,792 | 363,479 / 675,000 / 27685,167 | 3,408 / 6,328 | -0,063867 / -2,136722 |
| 48000 · 512 · Cross Metal · charge | 379,438 / 675,709 / 35596,666 | 386,125 / 553,708 / 19997,917 | 3,620 / 5,191 | 0,065241 / -1,596103 |
| 96000 · 64 · Init · vide | 16,458 / 30,750 / 4232,542 | 16,334 / 30,833 / 15019,125 | 2,450 / 4,625 | -0,012450 / -0,024900 |
| 96000 · 64 · Init · charge | 18,500 / 23,958 / 9892,334 | 18,583 / 24,416 / 23720,542 | 2,787 / 3,662 | -0,024900 / -0,162600 |
| 96000 · 64 · Cross Metal · vide | 42,875 / 57,916 / 51279,166 | 43,041 / 53,708 / 23267,625 | 6,456 / 8,056 | 0,047025 / 0,274950 |
| 96000 · 64 · Cross Metal · charge | 47,209 / 91,584 / 838,125 | 46,375 / 74,875 / 14403,959 | 6,956 / 11,231 | -0,068700 / -2,925000 |
| 96000 · 512 · Init · vide | 129,583 / 172,250 / 23907,792 | 129,438 / 194,167 / 16109,041 | 2,427 / 3,641 | -0,002728 / 0,328894 |
| 96000 · 512 · Init · charge | 150,875 / 510,958 / 35430,167 | 149,770 / 502,459 / 18320,916 | 2,808 / 9,421 | 0,022659 / -0,278119 |
| 96000 · 512 · Cross Metal · vide | 348,646 / 1004,334 / 20737,750 | 351,354 / 780,500 / 26579,166 | 6,588 / 14,634 | -0,055078 / -1,379681 |
| 96000 · 512 · Cross Metal · charge | 381,833 / 532,667 / 6700,583 | 376,438 / 573,625 / 21658,791 | 7,058 / 10,755 | -0,037106 / -0,271894 |

**Limite de la mesure.** Les maxima dépassent parfois la durée d’un bloc sur la VM, jusqu’à 63,876 ms pour
le candidat et 51,279 ms pour les témoins. Ils sont conservés sans rejet. Les seuils approuvés portent sur
la médiane et le 95ᵉ centile des surcoûts. Ces résultats ne garantissent pas une lecture sans interruption
sur un Mac physique. Les [journaux et mesures brutes](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/artifacts/16776727762)
contiennent sous `t2/cpu/` les fichiers de temps en nanosecondes, les empreintes des signaux,
`machine.txt` et `summary.tsv`. Le [journal RealtimeSanitizer](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122/artifacts/16774793546)
est distinct.

## Interface et 16 adaptations de tests

Les changements visibles du [quatrième envoi](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7) concernent les 37 choix de Source et Via,
la huitième famille du réseau et l’étendue des anneaux selon le masque de chaque instance. La seule entrée
d’aide modifiée est `ui.mx.source` dans les deux langues. Les lecteurs de télémétrie et les textes sont
recensés dans les deux CSV. Aucune commande de séquence ni modification de disposition.

**Différences d’interface et relevés** — [B2-06-TELEMETRY-INVENTORY.csv](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-aa2d6bf6068cdee23a9eb2d1bedfa05dd1bb597e60487b023cd00e4e333473d0), [R2P-TEXTES.csv](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-b88400e2b68ebaea6e83cefc72a22b2967cc5f0b53600f97853499724a5de398), [r2p_gen_texts.py](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-bb7e9128faf656d46730ad1de4df51003628e011d90d85e610b23c55a46d1588), [Components.cpp](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-d9ac35523b0bb89cfc21cd9175104ae8830cbbe3b7e5fb4d1911a9ec0e60df43), [Components.h](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-d685f2a8bc132df79a33ba1950067bd788fb32db1bf50d95b89727207ab051b2), [MainEditor.cpp](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-49023ce7a096bc4be531cae77cb36cf6145ebaf10f064c3daed0edad1574b444), [MatrixPage.cpp](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-d4735885867725c5ebc10de7aab6fb242f3917c099ad8a225032f001eade9ae9), [HelpTexts.inc](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-c2fae7de680ad542c445d83ea37096b48518d8e887d141fa00cc150de80ece41), [R2Network.cpp](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-527cf433086a4d6babaf9614dffb0c61bc0359ed29119f62bbad666183019364), [R2Network.h](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7#diff-58eabbdcead80846f85d78b73f19eb06e65cf21bb879363a7d371195052fd2ab).

Les bancs de [R2O](../../tests/wrapper/R2OTests.cpp), [R2P](../../tests/wrapper/R2PTests.cpp),
[R2E](../../tests/wrapper/R2ETests.cpp) et [B2-06](../../tests/wrapper/B206Tests.cpp) complètent les cas historiques.
La colonne TENSOR est mesurée séparément dans T2-UI-01. Même constat dans les
[résultats du wrapper de R2-B2](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run214.2-b104249/wrapper-results.txt).
Les quatre diagnostics déjà rouges sont comparés à [ARCH-G4 n° 443, e1418bd4](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49288488895/job/151649398140).

| Contrôle | Verdict du contrôle au n° 449 | Cas TENSOR au n° 449 |
|---|---|---|
| MX-TAB-01 | PASS · 97 rangées historiques | PASS · A–D, deux vues, Source, Via, ajout et recherche |
| MX-EDIT-01 | PASS · 32 réglages historiques | PASS · ajout, édition, retrait, Undo et Redo |
| MX-SYNC-01 | FAIL · mêmes 56 écarts sur la visibilité, zéro sur les autres sous-cas | PASS · nœuds A–D et famille compacte, sélection dans les deux sens et rangées visibles |
| MX-NAV-01 | PASS | PASS · six destinations visibles et deux absentes, zéro erreur |
| MX-LAY-01 | FAIL · mêmes 24 cas, 168 en-têtes coupés, 168 hors plaque, 12 inatteignables, zéro cellule coupée | PASS · libellés, TENSOR D en Via, quatre tailles et trois zooms |
| MX-COST-01 | FAIL · toujours 120 invalidations sur 60 rafraîchissements avec 64 liaisons et blocs sans note | PASS · quatre sources au repos après suspension des blocs, zéro invalidation sur 60 à chaque échelle ×1 et ×2 |
| MX-NET-01 | PASS · 128 libellés | PASS · famille et quatre nœuds, positions, activité et libellés |
| MO-MENU-01 | PASS | PASS · 37 choix uniques sans nom interne |
| MO-POL-01 | PASS | PASS · deux instances opposées, inversion, coche, étendue dessinée et valeur effective |
| MO-DUP-01 | PASS | PASS · paire existante retrouvée sans doublon |
| MO-DUP-02 | PASS | PASS · refus en changeant Source ou destination |
| MO3-MSG-01 | PASS | PASS · projet et preset v8, absence de fausse migration et de message après édition |
| RP-TXT-01 | FAIL · même écart sur ui.bar.presets et 44 commandes sans bulle sur 1 027 | PASS · quatre champs de ui.mx.source, cellules Source, Via et ajout en FR et EN |
| RP-FIT-01 | PASS · 3 732 bulles | PASS · quatre variantes de la phrase, largeur ≤ 360 px, aucune coupe |
| INS-INV | PASS · neuf configurations | PASS · 36 choix accessibles sur 36 |
| TEL-INV | PASS · 89 lectures et 89 lignes dans 12 fichiers, aucun orphelin | PASS · une entrée pour le masque dans MainEditor |

Les temps de dessin de MX-COST-01 varient. Pour une liaison à ×1 puis ×2, 13,51 et 51,56 ms au n° 443,
14,21 et 51,57 ms au n° 449. Pour 64 liaisons, 51,42 et 104,99 ms puis 50,52 et 108,44 ms.
Réseau seul à ×2, 31,28 puis 33,17 ms. La cible de 2 ms sur machine physique reste la réserve NN-25.
Les autres nombres d’écarts des quatre diagnostics sont identiques. Les séries historiques utilisant
le nombre de sources conservent leur diviseur 33. Aucune réintroduction d’un ancien test retiré.

**Surveillance du plan.** LBL-TABLE conserve 2 957 occurrences et 537 options. UI04-INV confirme les 735
identifiants dans le même ordre. ENG-INV, RG-INV, RI-TIP-01 à 03, RP-LANG-01, RP-OFF-01, MO-RING-01/02,
MO-COL-01, MO-LIM-01 et le banc Random Tools passent. Les autres contrôles surveillés déjà rouges restent
dans la liste ci-dessous.

## Verdict global et limites

Sur 236 résultats du cœur, huit FAIL connus de la barrière. Sur 333 du wrapper, 20 FAIL dont AUT-02 connu
de la barrière et les 19 échecs non attendus ci-dessous. Les 36 résultats T1 et les quatre comparaisons
de portée `t2` sont tous réussis. Voir aussi la [barrière R2-B2](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run214.2-b104249/barrier.txt) et la [preuve T1](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run214.2-b104249/tensor-results.txt).

`RG-FLOW`, `UI04-CLIP`, `TRK-G`, `HUD-CTX`, `B204-APPLY`, `M1-APPLY`, `MICRO-COLON`, `ENG-TEXT`, `BAR-R1`, `RI-HOLD-02`, `RI-HOLD-05`, `MX-SYNC-01`, `MX-LAY-01`, `MX-COST-01`, `MO-RING-GAP-01`, `RP-TXT-01`, `RP-GEST-01`, `BL-COST-01`, `S-COST-01`.

**BL-FLUID-01, relevé distinct** — PASS aux quatre envois. R2-B2 n° 212 a relevé deux dépassements
non reproduits du seuil de 50 ms, opération 53,3 puis 19,3 ms et APPLY 57,0 puis 40,2 ms.
Au n° 449, opération 13,5 ms, APPLY 33,8 ms, CREATE 22,4 ms. Au n° 214, 19,4 ms, 23,5 ms et 32,9 ms respectivement.

**R7, non exécuté dans Reason.** Le banc simule la position en échantillons, le PPQ, le tempo, le début de mesure,
la signature et les bornes de cycle, ainsi que les drapeaux lecture, boucle et rendu. Leur disponibilité réelle
dans Reason reste à relever sur le Mac du propriétaire, notamment en prélecture, lors d’un saut, en boucle,
à l’export et au retour au direct. Aucune installation ni validation à l’oreille. Aucune diffusion binaire.

**Suite proposée** — Faire relire le bilan et le projet d’amendement par Claude, puis soumettre au propriétaire la
validation du verrou et, séparément, la recette R7. Aucun changement de référence ni démarrage de T3 à T6 dans cet envoi.

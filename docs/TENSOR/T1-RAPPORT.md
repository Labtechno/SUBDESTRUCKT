# T1 · Copie figée du moteur TENSOR

Le 14 décembre 2026, le propriétaire a autorisé T1 seul. Voir le [cadrage](CADRAGE-2026-12-14.md),
la [consigne et les critères fixés avant mesure](CONSIGNE-CODEX-T1.md) et les [décisions](../DA-CYBERNETIC-DAY/DECISIONS.md).
Dans le périmètre du verrou DSP, l’autorisation se limite à l’ajout de `source/tensor/`. Les fichiers préexistants
de `source/`, le plugin et l’interface restent hors du lot. Aucun branchement audio à cette étape.

La référence est `Labtechno/Rack-EX-sequencer-g-n-` au commit `54d678654c256d96c20e219af7e7997e40a35c28`.
Les critères sont 17 empreintes SHA-256 identiques, 36 résultats TENSOR réussis et aucun nouvel échec
dans ARCH-G4. Les contrôles LOCK, INV-01, RealtimeSanitizer, manual-playwright et local-build-script doivent rester verts.

## Résultats

**T1 satisfait les cinq critères techniques.** Au commit [`d8923048`](https://github.com/Labtechno/SUBDESTRUCKT/commit/d8923048647f1f751b3884c28c472ef41e9aa2ae),
les 36 résultats TENSOR sont identiques sur le Mac local et dans les deux passages macOS.
La barrière globale reste en échec sur les 19 mêmes critères d’interface que dans
[ARCH-G4 n° 435](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49251523887).
Aucun nouvel échec. BL-FLUID-01 passe.

| Vérification | TENSOR | Verdict global |
|---|---|---|
| [ARCH-G4 n° 438](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49254687138/job/151536247315) | 36/36 PASS | Refus sur les 19 échecs d’interface. 223 critères du cœur et 329 du wrapper rapportés. |
| [R2-B2 n° 211](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49254687228) | [36/36 PASS](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run211-d892304/tensor-results.txt) | [Même refus](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run211-d892304/barrier.txt). |
| Mac arm64, Release | 36/36 PASS | Mêmes 19 échecs. CTest ciblé et harnais local réussis. |

ARCH-G4 n° 438 confirme LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, RealtimeSanitizer, manual-playwright
et local-build-script (14 contrôles). Sur une copie temporaire, un octet ajouté à `Random.h` fait échouer
TENSOR-COPY-01 et bloque la barrière. LB-10 confirme le refus de livraison si la suite échoue ou s’interrompt.
Les commandes Ninja du cœur, du wrapper et du VST3 ne référencent ni les fichiers ni les options de TENSOR.

## Copie et adaptations

- Les 17 fichiers de `re/TENSOR/` sont copiés sous `source/tensor/`. Les 27 tests et `test_assertions.h`
  viennent de `tools/`. Les 46 fichiers, sonde comprise, ont été comparés octet par octet à la référence après envoi.
- `tests/tensor/CompositionProbe.h` est la sonde de B8-A autorisée le 14 décembre. Elle reste hors du moteur.
  CMake reconstitue les chemins relatifs dans le dossier de construction. Aucun test natif ni `#include` modifié.
- C++17, assertions actives même en Release, calcul rapide désactivé et `-ffp-contract=off` sous Clang et GCC.
  Seul H1-B utilise `TENSOR_H1B_OBSERVER`, sur le test et sa propre compilation de `Sequencer.cpp`.
- Les workflows ARCH-G4 et R2-B2 et le script local exécutent le même lanceur. INV-01 et LB-10 sont
  complétés [dans le suivi de la CI](../REMISE-EN-ORDRE-CI.md). Aucun changement de seuil, de
  `tests/known_failures.txt`, de `plugin/`, de `ui/` ou des fichiers préexistants de `source/`.

## Les 36 résultats réussis sur ARCH-G4 n° 438

- `TENSOR-COPY-01`, `TENSOR-B1`, `TENSOR-B2`, `TENSOR-B3`
- `TENSOR-B4`, `TENSOR-B5`, `TENSOR-B6`, `TENSOR-B7`
- `TENSOR-B8-A`, `TENSOR-B8-B`, `TENSOR-B8-C`, `TENSOR-B8-D`
- `TENSOR-B8-E`, `TENSOR-B8-F`, `TENSOR-B8-G`, `TENSOR-B8-H`
- `TENSOR-B8-I`, `TENSOR-B8-J`, `TENSOR-B8-L`, `TENSOR-BETA01`
- `TENSOR-BETA02`, `TENSOR-BETA03`, `TENSOR-BETA05-A6`, `TENSOR-BETA05-CA2`
- `TENSOR-FT02B`, `TENSOR-H1-F01`, `TENSOR-H1-F02`, `TENSOR-H1-F06-BACKWARD`
- `TENSOR-H1-F06-RESYNC`, `TENSOR-H1-F06-LINEAR`, `TENSOR-H1-F06-OFF`, `TENSOR-H1B-FOCUSED`
- `TENSOR-H1B-PHYSICAL`, `TENSOR-H1B-LIVE-REST`, `TENSOR-H1B-MULTIRATE`, `TENSOR-H1B-REUSE`

## Empreintes SHA-256

Les 17 premières lignes forment `TENSOR-COPY-01`. La dernière concerne la sonde de test uniquement.

| Fichier | Référence `54d6786` | Copie |
|---|---|---|
| `AlterPatternV1.h` | `db8320d051e99b802eb0d6269f26df57e748d5e82e539819361887f3bac8a8a8` | `db8320d051e99b802eb0d6269f26df57e748d5e82e539819361887f3bac8a8a8` |
| `AlterPatternV2.h` | `122a942414db258ffd77391fadb22763fac0e12633e8a35bfda4a4037971a0c9` | `122a942414db258ffd77391fadb22763fac0e12633e8a35bfda4a4037971a0c9` |
| `AlterPatternV3.h` | `5b8ded65f313bdacaa280c60e065fd7a406ba024ab7d05253eb5b3d344be735b` | `5b8ded65f313bdacaa280c60e065fd7a406ba024ab7d05253eb5b3d344be735b` |
| `CompositionDispatch.h` | `328c7d6983858ee22cda7828b71c637ea7fbf2c3e29ccc56c0ef32d8474bb20c` | `328c7d6983858ee22cda7828b71c637ea7fbf2c3e29ccc56c0ef32d8474bb20c` |
| `CompositionRandom.h` | `11a925a2535efad9590ab7fed78b7032ce0801727fdff1c29a448e3eb1e83115` | `11a925a2535efad9590ab7fed78b7032ce0801727fdff1c29a448e3eb1e83115` |
| `Drift.h` | `635ad2048fe496bdbda174c92827de9c7a55dfa443c80c6f77d40f92283cefdd` | `635ad2048fe496bdbda174c92827de9c7a55dfa443c80c6f77d40f92283cefdd` |
| `Mutation.h` | `6df812fd30cd45e451d1f84e40c48ee34d0474412cc1f0490e2d4858420001ee` | `6df812fd30cd45e451d1f84e40c48ee34d0474412cc1f0490e2d4858420001ee` |
| `PatternStroke.h` | `efd7ed97f3112c0b49f04e524a9ef003fc9fd8b685f5ce9289a2970e67477ac9` | `efd7ed97f3112c0b49f04e524a9ef003fc9fd8b685f5ce9289a2970e67477ac9` |
| `Random.h` | `136c20f3e2638045f7901576af90bd45813d6a90a48ed54b64a96f7930249827` | `136c20f3e2638045f7901576af90bd45813d6a90a48ed54b64a96f7930249827` |
| `RandomPatternV1.h` | `f5e7ef859166016a6266f319431379e537c29eba53eab6e0472a3c8cb46a1ac4` | `f5e7ef859166016a6266f319431379e537c29eba53eab6e0472a3c8cb46a1ac4` |
| `RandomPatternV2.h` | `c7426f8c0335fec170386ee43f83e124dd5ff78641f4e88540e2a87bfba2fac1` | `c7426f8c0335fec170386ee43f83e124dd5ff78641f4e88540e2a87bfba2fac1` |
| `RandomPatternV3.h` | `7f4dffd49b823cde63b8589d57dc9eccd8fdb6203d86e82435972c606abb1a4b` | `7f4dffd49b823cde63b8589d57dc9eccd8fdb6203d86e82435972c606abb1a4b` |
| `RandomPatternV4.h` | `6d3bc8faaf91217a5e4ddc71ae486e8fe7b5a8c01f24e9c81060e6750b44c9bb` | `6d3bc8faaf91217a5e4ddc71ae486e8fe7b5a8c01f24e9c81060e6750b44c9bb` |
| `RandomPatternV5.h` | `29fff5ca3d8930436dd92b2b92546a5d0b8c3ec841d7127cedeeed6eecc5c8de` | `29fff5ca3d8930436dd92b2b92546a5d0b8c3ec841d7127cedeeed6eecc5c8de` |
| `RandomPatternV6.h` | `c429801d3dbee75272afb2453bfda27eaa6cf9d2c7851bff09102330949e99ec` | `c429801d3dbee75272afb2453bfda27eaa6cf9d2c7851bff09102330949e99ec` |
| `Sequencer.cpp` | `a48eaddb8bf1fd84a942720c751b64ffbfabac178f3bf3b86a57f40d3c060167` | `a48eaddb8bf1fd84a942720c751b64ffbfabac178f3bf3b86a57f40d3c060167` |
| `Sequencer.h` | `f6835247bb2a06e4cc7f5495ca1a149bb6cc00a046902d745c4e1a7f7f0fe493` | `f6835247bb2a06e4cc7f5495ca1a149bb6cc00a046902d745c4e1a7f7f0fe493` |
| `CompositionProbe.h` | `5904085913644c48d9518e3e95a07ccff16c484f202e63afff5b8b412c581130` | `5904085913644c48d9518e3e95a07ccff16c484f202e63afff5b8b412c581130` |

## Périmètre du verrou DSP

Sortie de `git diff --stat be4efd7e -- source/` pour le lot T1.

```text
 source/tensor/AlterPatternV1.h      |  82 +++
 source/tensor/AlterPatternV2.h      | 177 +++++++
 source/tensor/AlterPatternV3.h      |  99 ++++
 source/tensor/CompositionDispatch.h |  80 +++
 source/tensor/CompositionRandom.h   |  79 +++
 source/tensor/Drift.h               | 135 +++++
 source/tensor/Mutation.h            | 129 +++++
 source/tensor/PatternStroke.h       | 238 +++++++++
 source/tensor/README.md             |  28 ++
 source/tensor/Random.h              |  83 +++
 source/tensor/RandomPatternV1.h     |  74 +++
 source/tensor/RandomPatternV2.h     |  32 ++
 source/tensor/RandomPatternV3.h     |  59 +++
 source/tensor/RandomPatternV4.h     |  48 ++
 source/tensor/RandomPatternV5.h     |  34 ++
 source/tensor/RandomPatternV6.h     |  92 ++++
 source/tensor/Sequencer.cpp         | 971 ++++++++++++++++++++++++++++++++++++
 source/tensor/Sequencer.h           | 276 ++++++++++
 18 files changed, 2716 insertions(+)
```

## Décision demandée

Autorisez-vous T2 pour le transport, les notes et les quatre sources de la MATRIX, avec un rapport distinct
sur la levée du verrou DSP ? T2 reste en attente de votre accord.

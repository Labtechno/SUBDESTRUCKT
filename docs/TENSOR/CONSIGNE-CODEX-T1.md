# Consigne Codex — lot T1 du chantier TENSOR

**14 décembre 2026. Rédigée par Claude, chef de projet.** Lot autorisé par le propriétaire vers 10 h 14 : « Valider et
autoriser T1 (Recommandé) » ([DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md)). Cadrage validé :
[CADRAGE-2026-12-14.md](CADRAGE-2026-12-14.md).

## Message à coller dans Codex

```text
Nouveau lot pour SUBDESTRUCKT : T1 du chantier TENSOR, autorisé par moi le
14 décembre. Dépôt Labtechno/SUBDESTRUCKT, branche
feature/arch-g4-full-development (jamais main).

Fais git pull, puis lis dans cet ordre :
1. AGENTS.md (règles, elles priment) ;
2. docs/TENSOR/CADRAGE-2026-12-14.md (le chantier) ;
3. docs/TENSOR/CONSIGNE-CODEX-T1.md (ce lot : quoi faire, critères, rapport).

T1 : copier le moteur de TENSOR à l'identique dans source/tensor/ et faire
tourner ses tests dans la CI. Aucun fichier existant de source/ ni de plugin/
ne change, et le plugin ne change pas. Termine par le bloc « RAPPORT POUR
CLAUDE » décrit dans la consigne.
```

## 1. Périmètre autorisé

- **Autorisé** : ajouter des fichiers sous `source/tensor/` ; ajouter les tests de TENSOR sous `tests/tensor/` ;
  modifier `CMakeLists.txt`, `tests/expected_results.txt`, les scripts et workflows qui lancent la barrière des
  résultats ; écrire le rapport `docs/TENSOR/T1-RAPPORT.md`.
- **Interdit** : modifier un fichier existant de `source/` ou de `plugin/` ; ajouter TENSOR à la bibliothèque
  `subdestruckt_core` ou au plugin ; modifier `tests/known_failures.txt` ; tout travail sur l'interface ; abaisser un
  critère. Si une étape semble l'exiger : arrête-toi, explique, demande au propriétaire.

## 2. Référence à copier

Dépôt privé `Labtechno/Rack-EX-sequencer-g-n-`, commit `54d678654c256d96c20e219af7e7997e40a35c28` (`main` au
22 novembre 2026). Ne modifie rien dans ce dépôt. Si tu n'y as pas accès, arrête-toi et dis-le au propriétaire.

**Moteur, 17 fichiers de `re/TENSOR/`, copiés octet pour octet dans `source/tensor/`** : `Random.h`, `Mutation.h`,
`Drift.h`, `Sequencer.h`, `Sequencer.cpp`, `PatternStroke.h`, `RandomPatternV1.h`, `RandomPatternV2.h`,
`RandomPatternV3.h`, `RandomPatternV4.h`, `RandomPatternV5.h`, `RandomPatternV6.h`, `AlterPatternV1.h`,
`AlterPatternV2.h`, `AlterPatternV3.h`, `CompositionRandom.h`, `CompositionDispatch.h`. Ils n'incluent que
eux-mêmes et la bibliothèque standard. Ne copie pas dans `source/tensor/` `TENSOR.cpp`, `PanelUI.h`, `CompositionProbe.h`
ni les fichiers Lua : ils dépendent du SDK de Reason ou ne servent qu'aux sondes (pour `CompositionProbe.h`, voir la
correction plus bas : copie dans `tests/tensor/` seulement). Ajoute `source/tensor/README.md` : provenance (dépôt,
commit, liste), « © LABTECHNO », et la règle « copie figée : aucune modification sans autorisation du propriétaire »,
sur le modèle de l'oracle `tests/regression/b5`.

**Tests, depuis `tools/` de TENSOR, vers `tests/tensor/`** : `test_assertions.h` et les 27 fichiers qui tournent sans
le SDK : `test_b1.cpp` à `test_b7.cpp` ; `test_b8_a.cpp` à `test_b8_j.cpp` et `test_b8_l.cpp` ; `test_beta01.cpp`,
`test_beta02.cpp`, `test_beta03.cpp` ; `test_beta05.cpp`, `test_beta05_compose.cpp` ; `test_ft02b.cpp` ; `test_h1.cpp`,
`test_h1_b.cpp`, `test_h1_b_reuse.cpp`. Exclus : `test_b8_m.cpp` (il lit des relevés faits dans Recon, absents du
dépôt) et `test_beta05_gesture.cpp`, `test_beta05_pattern.cpp`, `test_beta05_ui.cpp` (SDK de Reason).

**Correction du 14 décembre, vers 10 h 25** (question de Codex, accord du propriétaire dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md)) : `test_b8_a.cpp` inclut `../re/TENSOR/CompositionProbe.h`.
Ce fichier est copié à l'identique dans `tests/tensor/` seulement, jamais dans `source/tensor/` ni dans le plugin. Son
empreinte figure aussi dans le tableau du rapport. `test_h1_b_reuse.cpp` inclut `test_h1.cpp` et `test_b6.cpp`, déjà
copiés.

Les tests incluent `../re/TENSOR/<fichier>`. Préfère une solution qui ne modifie aucun fichier de test, par exemple
recréer à la configuration, dans le dossier de construction, l'arborescence `re/TENSOR/` et `tools/` de TENSOR. Sinon,
seules les lignes `#include` peuvent changer ; chaque fichier modifié est déclaré (fichier et raison) dans le rapport
et dans `docs/REMISE-EN-ORDRE-CI.md`.

## 3. Lancement des tests et barrière

Relevé du chef de projet sous Linux (GCC, `-std=c++17 -O2`, avec `Sequencer.cpp`), 14 décembre : les 27 fichiers
passent. Lancement attendu, comme dans les scripts `validate*.py` de TENSOR :

- sans argument : tous, sauf `test_h1` et `test_h1_b` ;
- `test_h1` : cas `f01`, `f02`, `f06-backward`, `f06-resync`, `f06-linear`, `f06-off` ;
- `test_h1_b`, compilé avec `-DTENSOR_H1B_OBSERVER` (le test et `Sequencer.cpp`) comme dans
  `tools/validate_h1_b.py` : cas `focused`, `physical`, `live-rest`, `multirate`.

TENSOR est qualifié sous MSVC avec `/fp:strict`. **Compile toutes ses cibles avec `-ffp-contract=off`** et sans option
de calcul rapide. Vérifié par le chef de projet le 14 décembre sur un processeur à multiplication-addition fusionnée
(FMA) : avec `-ffp-contract=fast`, `test_beta05` échoue sur sa trace de référence
(`legacyTrace(false) == goldenTrace`, ligne 132) ; avec `-ffp-contract=off`, il passe. Clang sur Mac arm64 fusionne
ces opérations par défaut.

Un résultat par fichier et par cas, sous une nouvelle portée `tensor`. Identifiants proposés : `TENSOR-B1` à
`TENSOR-B7` ; `TENSOR-B8-A` à `TENSOR-B8-J` et `TENSOR-B8-L` ; `TENSOR-BETA01` à `TENSOR-BETA03` ; `TENSOR-BETA05-A6` ;
`TENSOR-BETA05-CA2` ; `TENSOR-FT02B` ; `TENSOR-H1-F01`, `TENSOR-H1-F02`, `TENSOR-H1-F06-BACKWARD`,
`TENSOR-H1-F06-RESYNC`, `TENSOR-H1-F06-LINEAR`, `TENSOR-H1-F06-OFF` ; `TENSOR-H1B-FOCUSED`, `TENSOR-H1B-PHYSICAL`,
`TENSOR-H1B-LIVE-REST`, `TENSOR-H1B-MULTIRATE` ; `TENSOR-H1B-REUSE` ; plus `TENSOR-COPY-01` : empreintes SHA-256 des
17 fichiers de `source/tensor/` égales à celles de la référence (36 résultats).

- Journal au format de la barrière : une ligne `RESULT <identifiant> PASS|FAIL <détail>` par résultat, puis
  `tensor_tests : N controles, M echecs, K criteres rapportes` ; code de sortie non nul si un résultat échoue.
- Les identifiants sont ajoutés à `tests/expected_results.txt` sous la portée `tensor` (INV-01).
- **Tous les appels de la barrière** reçoivent la portée `tensor` et lancent ces tests : au relevé du 14 décembre,
  `.github/workflows/arch-g4.yml`, `.github/workflows/r2b2-evidence.yml`, `tools/local-build/build_local_macos.sh` et,
  si besoin, `tools/local-build/test_build_local.sh`. Vérifie avec `grep -rn check_results.sh` qu'il n'en manque aucun :
  sinon la barrière refusera la prochaine compilation sur le Mac du propriétaire.
- Les options d'avertissement du cœur ne s'appliquent pas au moteur copié ; ne modifie jamais le moteur pour faire
  taire un avertissement.

## 4. Critères d'acceptation de T1

1. Les 17 fichiers de `source/tensor/` sont identiques à la référence (`TENSOR-COPY-01` PASS).
2. Les 36 résultats `tensor` passent sur la CI macOS (ARCH-G4).
3. Aucun nouvel échec ailleurs : seuls restent les 19 échecs d'interface connus (BL-FLUID-01, intermittent, peut s'y
   ajouter : le signaler sans rien y changer).
4. `git diff --stat be4efd7e -- source/` ne montre, en plus de l'état actuel, que des ajouts sous `source/tensor/` ;
   `plugin/` est inchangé ; les sources de `subdestruckt_core` et du plugin dans `CMakeLists.txt` sont inchangées.
5. LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, RealtimeSanitizer, manual-playwright et local-build-script restent
   verts.

## 5. Envoi et rapport

- Règles d'envoi d'AGENTS.md : contrôle de chaque message avec `grep -n -i -E "skip|\[ci|no ci"` avant
  `git commit -F`, puis `git pull --rebase`, puis `git -c push.negotiate=true push`. Vérifie qu'un passage ARCH-G4 a
  démarré pour le SHA de tête et attends son verdict.
- Rapport court `docs/TENSOR/T1-RAPPORT.md` : provenance, tableau des empreintes (référence et copie), adaptations
  déclarées, liste des 36 résultats, numéro et verdict du passage ARCH-G4, sortie de `git diff --stat be4efd7e --
  source/`, question au propriétaire : autoriser T2.
- Termine ta réponse par ce bloc, que le propriétaire recopiera tel quel à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <une ligne par changement>
Commits : <sha court> <titre>, …
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun> ; résultats tensor : <n> PASS sur 36
Décisions du propriétaire reçues : <citations exactes et datées, ou aucune>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

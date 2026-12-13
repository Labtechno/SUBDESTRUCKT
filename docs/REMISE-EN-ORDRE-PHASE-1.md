# Remise en ordre — phase 1, 13 décembre 2026

## Portée et décision

Le propriétaire a répondu « oui » à la proposition de commencer la phase 1 de la [consigne](CONSIGNE-CODEX-2026-12-13.md). La citation et sa portée figurent dans [DECISIONS.md](DA-CYBERNETIC-DAY/DECISIONS.md). Cette phase concerne uniquement les règles, la documentation et les deux entrées d'inventaire demandées.

Base de travail : `3e9f4f10d31a83336c8a1829501b3932b68b071e`, branche `feature/arch-g4-full-development`. Le dernier changement produit reste `fd260ed98859f170fe482d96c6741812d63e2db2` : menus SOUND DESIGN rétablis, 39 leviers CROSS conservés. Les 877 vérifications Linux ciblées de ce retour aux menus ne constituent pas une qualification macOS complète.

## Critères fixés avant les contrôles de phase 1

- Diff limité à `AGENTS.md`, `README.md`, aux documents de suivi et à `tests/expected_results.txt` ; aucun changement du produit, des workflows, des scripts de construction ou de l'installateur.
- Règles des § 1 et 2 de la consigne reproduites mot pour mot dans `AGENTS.md` ; historique des deux anciens documents conservé intégralement ; liens locaux ajoutés valides.
- Inventaire : exactement deux ajouts uniques, `core PRE-BROWSER-01` et `wrapper DAY-RINGS`, aucun retrait. Le bloc INV-01 existant du workflow doit réussir. `tests/known_failures.txt` doit rester identique à la base.
- Aucun seuil abaissé, aucun critère retiré, aucune nouvelle validation du propriétaire déduite.
- Envoi sur la branche de développement, sans désactivation de CI, puis vérification du SHA exécuté et attente du verdict. Aucune phase suivante engagée sans accord.

## Changements et vérifications

`AGENTS.md` regroupe les règles, la communication, les références et la limite de phase. Le README décrit l'état réel et la dernière CI principale entièrement verte. Les anciennes consignes de `REPRISE-CODEX.md` et `AUDIT-GITHUB-2026-12-06.md` sont précédées de renvois actuels ; leur texte antérieur est conservé comme archive.

**Adaptation de test déclarée :** `tests/expected_results.txt` reçoit les deux identifiants explicitement demandés pour réparer INV-01. Aucun oracle, seuil ou test produit n'est modifié. Aucun critère n'est retiré : pas de fichier de retrait nécessaire.

Le bloc INV-01 original, extrait de `.github/workflows/arch-g4.yml`, a été exécuté localement : **PASS, code 0**. Les deux lignes sont uniques et toutes les anciennes lignes sont identiques. Aucun banc produit n'est relancé localement pour cette phase documentaire ; la CI exécute ses contrôles habituels.

Les contrôles documentaires ont réussi : reproduction exacte des règles et du mode de communication, archives intégrales, liens locaux valides, `git diff --check` propre. La comparaison à la base confirme le périmètre prévu et l'absence de changement dans les fichiers du produit, les workflows et `tests/known_failures.txt`.

**Réserve d'inventaire :** `DAY-RINGS` n'est actuellement émis que dans la branche d'échec « editor missing » de `tests/wrapper/ModRingDayTests.h`. Le banc est appelé sous `SBD_DAY_MOD_RINGS_TEST` ; son parcours réussi n'émet pas ce résultat. L'inventaire statique est réparé, mais cela ne garantit pas que la barrière d'exécution reçoive le résultat attendu. Le banc reste inchangé ; ce point relève de la phase 3.

## Preuves CI et limites

| Exécution vérifiée | Résultat et portée |
| --- | --- |
| [ARCH-G4 #379](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47675637303), `f8926a483921d4d44ad82e4f3333feeb8ccaa6d2` | Dernier workflow principal entièrement vert vérifié, terminé le 6 décembre 2026 à 18 h 18, heure de Paris ; ses quatre jobs réussissent. |
| [ARCH-G4 #396](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49088811648), `9cf4d477cdb9def3a30c7767d6ebb1e17b0029be` | Échec avant cette phase : inventaire incomplet, parcours CYBERNETIC DAY et tests Playwright du manuel en échec ; RealtimeSanitizer réussit. Le code actuel n'est pas qualifié par cette exécution. |
| [R2-B2 #192](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/48191035273), `b5ac36594b7b63eff8e1b50f20c809857560f6a2` | Arrêt du processus de tests wrapper après l'annonce MO-ALT-02, segmentation fault, code 139, aucune ligne `RESULT MO-ALT-02`. Cause produit ou banc non établie. |

Les exécutions du nouvel envoi sont consultables dans [Actions sur la branche](https://github.com/Labtechno/SUBDESTRUCKT/actions?query=branch%3Afeature%2Farch-g4-full-development). Leur verdict doit être vérifié après l'envoi avant de présenter la fin de phase ; les résultats historiques ci-dessus ne le remplacent pas.

Le crash du processus de tests n'établit pas à lui seul un crash du plugin dans Reason. Le diagnostic reste à faire en phase 2. Les autres échecs de qualification et les réserves DA-05/GC-01 restent ouverts ; aucune correction hors phase 1 n'est tentée. Le verrou DSP reste inchangé, son éventuel amendement relève de la phase 4.

## Hors périmètre et suite

L'API GitHub indique le dépôt **public** au relevé du 13 décembre (`isPrivate: false`). La décision antérieure « non laisse le modu publique , c'est moi qui gere ca » est rappelée sans inventer sa date initiale. Aucun réglage de visibilité n'a changé. Aucune publication web ou de binaire n'est effectuée dans cette phase.

L'installateur est reporté par le propriétaire. Le travail préexistant non suivi sous `tools/soundbanks/` est préservé et exclu de l'envoi. Aucun merge vers `main`, aucune réécriture de l'historique.

**Décision à demander après le verdict CI :** autoriser la phase 2 de diagnostic du plantage MO-ALT-02. Cet accord n'est pas acquis par la phase 1 ; toute modification éventuelle de `source/` ou `plugin/` reste soumise aux règles de la consigne.

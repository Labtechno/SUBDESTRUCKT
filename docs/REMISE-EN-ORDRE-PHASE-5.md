# Remise en ordre — phase 5, 13 décembre 2026 : recette

## Décision et portée

Le propriétaire a choisi la phase 5 le 13 décembre vers 20 h 20, dans un questionnaire à cocher : « Phase 5, recette
(Recommandé) » (« Je fais tourner les 2 tests Playwright du manuel sur la page de recette tirée du dépôt, sans
publication web. L'installateur reste hors périmètre. Le job de la CI qui échoue aujourd'hui (manual-playwright) doit
alors passer. »). Décision recopiée dans [DECISIONS.md](DA-CYBERNETIC-DAY/DECISIONS.md).

Installateur : hors périmètre, non touché. Aucune publication web, aucun changement de visibilité du dépôt.

## Résultat

**Le job manual-playwright d'ARCH-G4 est vert** (passage n° 428) : les six éditions du manuel (0.1.0-b5, 0.2.0, 0.3.0,
0.3.1, 0.3.2, 0.3.3) passent tous leurs tests, y compris les deux tests de la plateforme de recette S0.1.

- **Cause de l'échec** : les deux tests de la recette S0.1 (`test_s01_platform_unchanged`,
  `test_s01_platform_still_works`) lisaient le site GitHub Pages de la recette, qui n'existe plus (erreur 404).
- **Correction** : la CI extrait la plateforme du commit de la branche gh-pages enregistré avec ses empreintes
  (`3f79c91`, `tests/manual/s01_expected.json`), et les tests la servent en local (fixture `s01_base`, mêmes requêtes
  partielles que GitHub Pages).
- **Mêmes vérifications** : l'empreinte SHA-256 de chacun des 22 fichiers ; la page chargée sans erreur, avec le titre
  enregistré. Ce titre est désormais relevé dès l'analyse de la page : servie en local, la page charge sa campagne plus
  vite, et relu après le chargement, le titre pouvait déjà être celui de la campagne (n° 427, deux éditions sur six).

## Preuves

| Preuve | Où |
| --- | --- |
| Job manual-playwright vert, six éditions | ARCH-G4 n° 428 (« plateforme S0.1 : commit 3f79c9108a54e9229a6a9832dcdaf93ffd44cf14, 22 fichiers ») |
| Empreintes des 22 fichiers au commit enregistré | vérifiées sous Linux avant envoi, puis par la CI |
| Adaptation déclarée | [REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md), ligne « Recette Playwright » |

La barrière principale d'ARCH-G4 reste à 19 échecs, tous liés à l'interface, en attente des demandes du propriétaire.
La phase 6 demande un nouvel accord.

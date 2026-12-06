# Arrêt anticipé après exclusion — non retenu

Prototype local sur le produit `9445601` : ajout de `if (g.isClipEmpty()) return;` après les exclusions de fond dans `Plate::paint`. Deux alternances séquentielles, même banc et mêmes objets sauf `Components.cpp`, Linux logiciel, mode rapide (8 rendus GP-01, 48 mises à jour GP-02). Diagnostic seulement ; aucune qualification GC-01.

| Série | Témoin médiane / p95 dynamique (ms) | Prototype médiane / p95 (ms) |
|---|---:|---:|
| 1 | 19,0213 / 22,8045 | 18,5867 / 25,3520 |
| 2 | 18,9924 / 22,9213 | 19,7259 / 23,4419 |

Pas de gain dynamique reproductible ; ligne retirée du produit. Le contrôle HUD passe 8/8, dont HUD-CTX avec zéro écart. Les CSV sont conservés sans déduire un bénéfice mémoire (RSS indisponible sur ce banc Linux). Cet essai ne remet pas en cause l’exclusion déjà intégrée et testée ; il portait seulement sur un retour anticipé supplémentaire.

# Intégration de la découpe limitée au zoom 100 %

La peinture des plaques DAY est regroupée dans une routine commune. Sur macOS uniquement, au zoom composant unitaire, avec translations et échelle physique entières, sans transparence ni effet dans l’ascendance, elle est appelée sur les rectangles visibles disjoints. Les autres cas conservent le chemin antérieur. Ni origine physique reconstruite ni transformation du Graphics manipulée ; aucun cache, timer ou état persistant ajouté. Aucun code DSP, identifiant, contrôle ou placement modifié.

La [preuve native du prototype](../zones-visibles-100-fidelite-macos-47677399695/RESULTATS.md) donne 18 captures contrôlées et HUD/R2T réussis. La [mesure](../zones-visibles-100-macos-47677399752/RESULTATS.md) montre un gain à 100 % dans deux séries sur trois, sans gain mémoire reproductible. Elle ne vaut pas qualification GC-01.

Contrôles du code intégré sous Linux : compilation Release réussie ; captures nominales 1×/2× strictement identiques au produit précédent ; HUD 8/8, R2T 10/10 et partage/libération de matière entre deux éditeurs PASS. L’optimisation y est désactivée.

Actualisation du 6 décembre : les [résultats natifs de f2ebe47](../../AUDIT-GITHUB-2026-12-06.md) sont reçus. Fidélité ciblée réussie (18 images, écart maximal 3/255 ; neuf images aux zooms intermédiaires identiques ; HUD 8/8, R2-T 10/10). **CI complète et barrière wrapper refusées sur ROB-ASYNC**, GC-01 run 180 conserve ses dépassements. Le diagnostic ne démontre ni gain général ni réduction mémoire reproductible. Les tests ne sont pas filtrés dans les workflows de production ; aucune qualification globale déduite des contrôles ciblés.

Le générateur `diagnose_regions.py` sait activer/désactiver cette branche dans une copie exportée pour comparer le même binaire. Les études de cache historiques refusent le nouveau corps de peinture et doivent être rejouées sur la révision indiquée dans leurs rapports, afin de ne pas produire une instrumentation erronée.

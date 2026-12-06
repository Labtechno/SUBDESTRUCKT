# Zones visibles sans cache — diagnostic Linux

Le profilage natif motive le dessin de chaque zone visible de plaque séparément, afin de réduire les boîtes englobantes des gradients. Aucun cache, DSP ou placement modifié. Source produit `9263817`, prototype isolé.

La première découpe en coordonnées logiques provoque des coutures aux zooms fractionnaires : rejetée. La seconde découpe sur les pixels physiques, avec exclusions arrondies vers l'intérieur des zones opaques garanties. Repli vers le dessin actuel pour transformations non uniformes ou rotatives. L'origine physique déduite de la racine reste une hypothèse à qualifier dans les hôtes natifs, pas une API produit validée.

18 captures comparées : nominales 1×/2× et 16 configurations du banc R2T, dont trois tailles et quatre zooms. Écart maximum 2/255, quelques dizaines de pixels par capture. Nouveau témoin R2T produit capturé dans la même session pour éliminer une ancienne variation de capture. HUD 8/8 ; HUD-CTX : 30 afficheurs, 2 301 478 pixels opaques comparés, zéro écart. Aucun seuil d'oracle modifié.

La première version n'apportait pas de gain Linux reproductible ; ce moteur logiciel ne permet pas de prédire le bénéfice CoreGraphics. La seconde doit être mesurée dans trois séries macOS, avec témoins avant/après, avant toute décision d'intégration. Aucun bénéfice ni validation DA-05 revendiqué.

Contrôles complémentaires : R2T 10/10 et JSON PERFORMANCE identique au témoin. Les résultats d'images sont dans `comparaison-images.csv`. Deux alternances complètes Linux (30 répétitions, 5 échauffements) ne montrent pas de gain : à 100 %, 70,52 → 71,33 ms puis 70,48 → 70,98 ms. Les résultats à 75/150 % varient dans les deux sens. RSS non pris en charge par ce banc Linux (`-1` ; le delta affiché zéro n'est pas une mesure mémoire). CSV bruts, conditions et synthèses conservés. Aucun gain Linux revendiqué.

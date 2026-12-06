# Fidélité native des zones visibles — intégration refusée en l’état

Campagne [47675637375](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47675637375), source `f8926a4`, macos-15 Apple Silicon, JUCE 9.0.6. Même exécutable instrumenté, sélection témoin/prototype dans des processus séparés, 18 captures chacun. Aucun code produit modifié.

**Le gain mesuré ne suffit pas : le prototype n’est pas intégré.** Les captures natives présentent des écarts aux zooms fractionnaires bien supérieurs aux 2/255 observés sous Linux. Au zoom 75 %, 140 à 473 pixels dépassent 8/255 selon la taille ; au zoom 150 % de la capture 2560×1600, l’écart maximal atteint 119/255 (52 pixels au-dessus de 8). Sans inspection et attribution pixel par pixel, on ne peut imputer chaque maximum au même mécanisme. Ces écarts non résolus suffisent à refuser l’intégration ; aucun seuil visuel n’est assoupli.

À 100 % et dans les captures nominales, les écarts maximaux restent de 2–3/255, avec de nombreux pixels différant d’un faible niveau. Les CSV complets sont conservés dans `comparaison.csv`. Les images témoin/prototype sont dans l’artefact GitHub `da05-regions-fidelity-47675637375` ; aucune comparaison Linux n’est substituée à ce contrôle natif.

Contrôles fonctionnels : JSON PERFORMANCE identique ; HUD 8/8 ; HUD-CTX 30 afficheurs, 2 301 430 pixels opaques comparés, zéro écart ; R2T 10/10. Ils ne constituent pas une validation des surfaces décoratives hors HUD. Le workflow termine en succès parce que le comparateur décrit les écarts sans prononcer de verdict visuel : le présent examen refuse l’intégration.

La [campagne de temps](../zones-visibles-macos-47674104697/RESULTATS.md) reste une preuve expérimentale (gain à 100 % de 6,2–25,2 %), **pas un gain livré**. Pas de baisse mémoire reproductible. La passe s’arrête ici, sans nouvelle variante. Le produit reste celui de `9263817` ; sa CI complète [18a5801](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47674104795) a terminé en succès. Les réserves GC-01, M3 physique et Reason 14 restent ouvertes.

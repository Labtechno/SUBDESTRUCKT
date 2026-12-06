# Répétition explicite du grain — prototype isolé

Le grain, son image et son échelle sont conservés. Une boucle de tuiles de 64 unités logiques, découpée au contour de plaque, remplace le remplissage répétitif du rasteriseur. Aucun cache supplémentaire. Ce prototype n’est pas intégré au produit ; le workflow de diagnostic peut l’instrumenter dans une copie exportée.

Deux captures nominales 1×/2× comparées au produit déterministe `9263817` : zéro pixel différent. HUD 8/8, HUD-CTX zéro écart. Cela ne vaut pas encore validation de toutes les tailles, tous les états ou du rendu CoreGraphics.

Deux alternances Linux après reliaison avec les mêmes objets courants sauf CeramicPainters.cpp (sans l’essai de clip vide). GP-01 PERFORMANCE seul, 30 répétitions et 5 préchauffages ; aucun autre banc ni compilation local concurrent. Code témoin `9445601`. Aucun verdict GC-01 ni mesure mémoire Linux.

| Zoom | Témoin 1 ms | Tuiles 1 ms | Témoin 2 ms | Tuiles 2 ms |
|---|---:|---:|---:|---:|
| 75 % | 63,5412 | 60,1718 | 65,3981 | 62,4738 |
| 100 % | 68,4096 | 63,6969 | 73,9006 | 64,1119 |
| 150 % | 50,0829 | 47,4627 | 54,3875 | 46,4708 |

Gain de 7–13 % à 100 % sur ces séries locales. Une première exploration donnait environ 9 %, mais son objet Components.cpp conservait le retour anticipé sur clip vide ; la table ci-dessus la remplace pour retirer cette différence. Les résultats macOS doivent décider de la suite ; aucun élément décoratif n’est supprimé et aucun seuil n’est changé.

## Contrôles supplémentaires avant décision macOS

Les 16 captures tailles/zooms/états complètent les deux captures nominales : écart maximal 2/255, avec identité aux vues nominales et aux quatre captures d’états. La disposition n’est pas changée.

Un comparateur isolé du peintre conserve l’ancienne méthode dans une unité séparée et dessine les deux versions dans le même processus : 96 cas, huit échelles (0,75 à 3, dont 1,875), quatre positions et trois tailles, 96 146 128 pixels. Origine graphique entière : zéro différence. Avec origine graphique fractionnaire : 473 267 pixels différents, maximum 3/255. L’identité stricte aux transformations fractionnaires n’est donc pas revendiquée. Le script de préparation et les journaux sont conservés ; l’exécutable reste hors produit. Ce contrôle Linux ne prédit pas la rasterisation CoreGraphics.

Le comparateur se reproduit dans un export isolé de `49988bf` : appliquer `preparer-comparaison-isolee.py`, puis `tools/da05/diagnose_render.py`, ajouter `ui/day/GrainReference.cpp` aux sources de `subdestruckt_gc01_bench` et compiler cette cible. Lancer le banc avec `SBD_DA05_DIAG=tiles SBD_DA05_GRAIN_COMPARE=1` : il s’arrête après le relevé visuel, avant ouverture d’un éditeur, sans verdict GC-01. Le script conservé inclut l’origine fractionnaire ; le premier journal correspond à sa version précédente, avec la transformation réduite à `scale(scale)`.

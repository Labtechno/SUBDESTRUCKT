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

# Cache des fonds statiques — étude non livrable

Prototype isolé sur le produit de `49988bf`. Le cache contient uniquement le fond de chaque plaque ; les enfants, écrans et commandes sont dessinés normalement. La clé inclut taille, échelle physique, phase fractionnaire, titre, note, accent, état actif, géométrie/visibilité des enfants et de la poignée de fenêtre. La forme instrumentée ajoute les régions garanties opaques à la clé et les exclut aussi lors de la fabrication de l’image.

La phase fractionnaire est dessinée dans l’image puis compensée à la copie, sans redimensionnement intermédiaire. Les ombres et biseaux restent directs ; le cache est copié dans une union de rectangles intérieurs. **Le registre global temporaire n’est pas une implémentation livrable** : rétention possible après fermeture du dernier éditeur, pas de budget natif qualifié ni de validation multi-instance. Les entrées invisibles ou dont le composant est détruit sont purgées au prochain dessin seulement. Aucun fichier produit n’est modifié.

## Visuel et fonctionnel

Le premier cache complet différait jusqu’à 15/255 sur les biseaux : écart trop important, forme écartée. La variante rectangle intérieur conserve au plus 2/255. La variante par union couvre davantage de gravure : 18 captures, au plus 5/255 (huit pixels dépassent 2/255 dans la capture nominale Retina, sur deux biseaux droits). Ces résidus restent à corriger avant intégration ; l’identité stricte n’est pas revendiquée. Le contrôle final de la forme instrumentée est consigné séparément.

HUD 8/8, HUD-CTX zéro différence sur les écrans opaques ; R2-T 10/10. Relevé JSON nominal identique en octets. Cela ne qualifie ni CoreGraphics ni la durée de vie du nouveau cache.

## Rendu chaud Linux

Deux alternances séquentielles, mêmes objets sauf Components.cpp ; 30 répétitions et 5 préchauffages, PERFORMANCE aux trois zooms, autres pages omises. Aucune autre mesure ni compilation locale concurrente. Valeurs en ms, non certifiantes GC-01.

| Zoom | Témoin 1 | Cache 1 | Témoin 2 | Cache 2 |
|---|---:|---:|---:|---:|
| 75 % | 66,2241 | 45,2067 | 65,7298 | 45,0261 |
| 100 % | 69,9111 | 42,1320 | 70,2194 | 43,6488 |
| 150 % | 54,8257 | 31,9048 | 51,4859 | 34,2111 |

Gain de 38–40 % à 100 % dans ces deux séries. RSS Linux indisponible : aucune conclusion mémoire.

## Coût du premier rendu

La forme instrumentée finale est compilée puis vérifiée (HUD et R2-T) avant envoi. Un passage témoin/cache confirme les temps chauds, mais met en évidence un surcoût au premier affichage :

| Zoom | Premier témoin ms | Premier cache ms | Chaud témoin ms | Chaud cache ms |
|---|---:|---:|---:|---:|
| 75 % | 133,813 | 185,570 | 66,153 | 47,065 |
| 100 % | 83,140 | 121,625 | 69,973 | 43,795 |
| 150 % | 66,595 | 112,103 | 51,660 | 31,946 |

Un seul premier rendu par cas, pas un percentile. Ce coût doit être traité ; le gain chaud ne suffit pas pour l’ouverture ou une suite de tailles nouvelles. Le journal instrumenté imprime désormais le premier rendu PERFORMANCE avant les cinq préchauffages, sans changer les répétitions ni calculer un verdict GC-01 sur le prototype. La campagne macOS compare trois séries témoin/cache/témoin, toutes pages, mémoire après parcours et premiers rendus. Les seuils restent inchangés.

## Correction géométrique supplémentaire : agrafe inférieure droite

L’agrafe diagonale est conservée entièrement en dessin direct en soustrayant son carré de coin de 18×18 unités à la région de copie. Ce carré couvre la pièce géométrique, pas une liste de pixels issus d’une capture. Prototype local seulement, distinct du code de la campagne macOS `3f37841`.

Sur 18 captures : nominales 1×/2× au plus 1/255, un cas 1440×900 à 125 % au plus 2/255, tous les autres au plus 1/255. HUD 8/8 et HUD-CTX zéro différence. Deux alternances complètes GP-01 PERFORMANCE : à 100 %, 68,3118 / 42,6527 ms puis 68,6048 / 42,7596 ms (témoin / cache), soit environ 38 % de gain. À 75 % : 65,4153 / 48,3811 puis 68,3035 / 45,0756 ; à 150 % : 52,0270 / 32,4624 puis 50,0711 / 33,3358. Séries dans `coin-direct/`.

Le coût à froid, le registre temporaire et sa rétention après fermeture restent des limitations ; ce correctif visuel ne les qualifie pas et ne vaut pas mesure macOS de cette forme finale.

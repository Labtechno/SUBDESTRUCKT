# Attribution mémoire macOS — ressources et dessin

[Campagne 47663896219](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47663896219), code `9445601`, même produit que `9263817`. Trois séries terminées, témoins avant/après, ordre des variantes inversé dans la seconde série. Mesures extraites du journal et arrondies à trois décimales ; les CSV bruts restent dans l’artefact GitHub. Les variantes sont appliquées à une copie exportée seulement ; aucune image incomplète ne vaut validation artistique ou GC-01.

## Mémoire après le parcours de toutes les pages et zooms

Surcoût par rapport au moteur avant l’ouverture de l’éditeur, en Mio. Ce n’est pas la seule empreinte de PERFORMANCE et ce n’est pas une preuve de fuite.

| Variante | Série 1 | Série 2 | Série 3 |
|---|---:|---:|---:|
| Témoin avant | 237.438 | 229.266 | 245.000 |
| DAY désactivé | 205.000 | 216.609 | 204.906 |
| Sans dessin des plaques | 204.469 | 247.688 | 224.828 |
| Polices système | 215.516 | 225.516 | 230.547 |
| Sans préparation des matériaux | 230.031 | 153.375 | 220.516 |
| Témoin après | 224.641 | 213.578 | 234.609 |

L’initialisation seule du peintre, après la même première activité audio et avant tout éditeur, augmente le RSS de **9,625 / 9,594 / 9,328 Mio**. Elle n’explique donc pas à elle seule les 213–245 Mio des témoins après dessin.

La suppression de la préparation des matériaux n’abaisse la mémoire sous les deux témoins que dans deux séries, avec une amplitude très instable (153–230 Mio) et un rendu nettement ralenti. L’omission des plaques est même au-dessus des deux témoins dans la série 2. Les polices et DAY désactivé restent entre les témoins dans cette série. Ces données ne permettent ni d’attribuer tout le surcoût à une ressource ni de retenir une suppression. Le mode « DAY désactivé » conserve le reste de l’arbre actuel, dont sa configuration de polices ; ce n’est pas la référence historique GC-01.

## Temps de PERFORMANCE à 100 %

| Variante | Série 1 ms | Série 2 ms | Série 3 ms |
|---|---:|---:|---:|
| Témoin avant | 131.451 | 134.896 | 119.575 |
| DAY désactivé | 85.535 | 71.801 | 64.793 |
| Sans dessin des plaques | 86.950 | 73.035 | 70.037 |
| Polices système | 132.057 | 169.076 | 110.929 |
| Sans préparation des matériaux | 210.797 | 188.908 | 173.053 |
| Témoin après | 131.307 | 126.575 | 131.591 |

Le dessin des plaques contribue nettement au temps de rendu : l’omission descend sous les deux témoins dans les trois séries. Les matériaux préparés restent utiles : les supprimer ralentit chaque série. Aucune police ni matière n’est supprimée du produit. Le prochain essai conserve le même grain et remplace seulement son mode de répétition ; il doit être mesuré et comparé visuellement avant toute intégration. DA-05 reste ouvert, seuils et exceptions inchangés.

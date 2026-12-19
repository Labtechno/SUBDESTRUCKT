# RAPPORT POUR CLAUDE

## A6 MODULATION · 19 décembre 2026

MODULATION passe le contrôle du Mac et résout les deux échecs de lisibilité et d’anneaux relevés sur A5.

- 5b2abb091d607532d2854a5eddd60050a8fb79c0, [passage 5b2abb09-1](../TENSOR/PASSAGES-MAC/5b2abb09-1/resultats.txt), CONFORME en 1 165 s. 680/702, dont 326/340 anciens contrôles de l’éditeur et 20/20 U1. Les 22 échecs restants sont antérieurs, huit dans le cœur et quatorze dans l’éditeur. Aucun nouveau. T5 28/28, T5b 17/17, verrou 3/3. PANIC-SAFE 0, 0, 1. Son et latence 24/24. Zéro allocation ou libération sur 22 056 blocs.
- UI04-CLIP passe sur 26 736 commandes visibles et douze configurations. Les 20 troncatures et les 26 chevauchements d’A5 passent à zéro. MO-RING-GAP-01 passe sur 253 cadrans, zéro anneau hors cadre contre neuf, zéro nom sur le disque, coupé ou sur la valeur contre 48. Le relevé historique des extrémités d’anneaux à course maximale garde 40 noms traversés contre 79 auparavant. Pour MODULATION, 60 cadrans, 180 points à midi, zéro masqué et 180 prises annulées.
- P1-APPLY passe, 424 occurrences, 184 appliquées, 240 retraits antérieurs et aucune absence. B204-APPLY garde son échec historique, 3 absences, 0 non appliquée et 17 textes hors table contre 3, 0 et 21 en A5. MODULATION 198/198. SD-FOCUS passe toujours.
- 360 sélections sur 24 configurations, 99 commandes et 15 losanges. NO LINK exige zéro ligne enregistrée, y compris les citations VIA et les lignes désactivées. Une même ligne compte une fois. Au-delà d’une liaison, la vignette indique leur nombre. Les historiques réels couvrent dix fenêtres de quatre secondes, 400 tirages par générateur, Lorenz et trois suiveurs, relance et rupture. Le sinus des enveloppes reste une illustration. RM-COST-01, zéro repeint des trois vues au repos hors 120 bandes de phase LFO de 5 px au plus prévues par le contrôle.

## Adaptations déclarées et premiers écarts

[Déclarations](../REMISE-EN-ORDRE-CI.md) et [retraits partiels](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

1. [Douze aides FR et EN](U1-A6-BULLES.md) pour relecture par Claude. R2P, T5 et T5b vérifient les ajouts et le corpus précédent, y compris les quatre anciennes fiches OPTIONS sans cible.
2. À 1 424 px de largeur utile, la cinquième vignette débordait de 163 px de la zone intérieure de 665 px sur quatre colonnes. Cinq colonnes donnent 3 px de marge. RANDOM et FOLLOWERS passent de quatre colonnes dont une vide à trois remplies. Les LFO gardent quatre colonnes. Noms au-dessus des petits cadrans fixes de 32 px. Le premier parcours du contour de DEC finissait sur FOLLOWER GLOBAL. Après retour sur AMP, conserver la bande basse historique à part et mesurer les lettres sombres à leur vraie place, contraste inversé pour les mêmes seuils, anneau magenta sur l’original. 965 pixels de texte et aucun pixel d’anneau à 1 px ou moins.
3. Lecture de phase historique rétablie dans SoundDesignV2.cpp. TEL-INV retrouve le relevé antérieur et contrôle aussi observation et sources, 106 lectures dans 19 fichiers. Maintien du zoom et des gestes des éditeurs.
4. Parcours des quinze sélections dans les bancs de navigation, de visibilité, de géométrie, de coût et de couverture. 98 contextes historiques et quatre TENSOR, 1 156 et 300 états. UI04-RT et DSP retrouvent les deux étapes AMP et LFO1 dans les 300 blocs historiques et les 28 visites TENSOR. Zéro allocation, 153 600 échantillons identiques. Dans le nouveau témoin de HOLD, le second canal est 1, correction de l’indice −5 calculé par la formule des suiveurs. Comparaison exacte maintenue.
5. Textes M001 à M143, titres OPTIONS, SHOW ALL et SHAPES. Les 20 gestes manqués dans ENV-11 venaient du cadrage encore recherché sous « Tout voir ». 25/25 avec SHOW ALL. Les premières comparaisons de listes P1 relevaient 229 écarts.
6. C1 remplace l’attente de la bascule OPTIONS par les dix commandes visibles et indépendantes de chacun des quatre LFO. Treize Bool à zéro option moteur, deux crans OFF puis ON. 39 sélecteurs, 159 positions au clavier avec annulation et 32 cases SHAPE. Premier CROSS_LEVER 418/420, AMP SYNC pris pour une liste et retour faux à la fermeture du menu, déjà observé en A2. La cause de ce second retour reste indéterminée. Contrôle de fermeture inchangé. Après adaptation des Bool et des quinze sélections, 562/562. CROSS_OFF 185/185, DAY_MOD_RINGS 81/81.

Archive privée vérifiée. Le relevé joint masque les chemins personnels. Aucun écart avec 1676f801 dans source/, plugin/ et tests/known_failures.txt. Aucun envoi distant, aucune installation.

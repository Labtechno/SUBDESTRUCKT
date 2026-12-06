# DA-05 — étude décorative hors production

`DecorProposal.h` contient les primitives JUCE de la proposition (agrafes de cadre, gaines, brides). `DecorProposal.patch` indique précisément les trois points de montage dans l'éditeur. **Ce patch n'est pas appliqué ; aucun de ces éléments ne fait partie du produit.** Il est destiné à une copie de travail temporaire fondée sur `8330668`, uniquement pour vérifier et capturer la maquette.

La version d'étude a été compilée en Release avec JUCE 9.0.6 à partir des sources de l'éditeur et de trois copies temporaires des unités de compilation du patch. `git apply --check tools/da05/DecorProposal.patch` contrôle la possibilité de montage sans modifier les sources. Dans un arbre d'étude isolé, ce patch permet de reconstruire `subdestruckt_wrapper_tests` et `subdestruckt_gc01_bench`. Les modes `SBD_R2U_DUMP`, `SBD_R2T_CAPTURES`, `SBD_DA05_ZOOMS` et `SBD_R2T_TESTS` permettent les mêmes contrôles que pour DA-05.

Le code de cette étude est volontairement statique, sans image externe, sans nouveau composant, animation, timer ou logique DSP. Les décors s'effacent de la barre si la place réelle manque. Les clips protègent les zones de contenu, enfants interactifs et poignée de redimensionnement.

Voir [maquette et résultat des vérifications](../../docs/DA-CYBERNETIC-DAY/DA-05-PROPOSITION-DECOR.md).

La variante renforcée demandée par le propriétaire est dans `DecorProposalB.h` et `DecorProposalB.patch` ; le patch n'est pas appliqué. Elle se reconstruit de la même façon que la première proposition.

L'étude C (`DecorProposalC.h`, `DecorProposalC.patch`, `DecorCTexture.png`) explore une texture originale raster et des câbles de couleur. `SBD_DA05_DECOR_C_IMAGE` indique le chemin du PNG pour les captures. Le placement est un prototype non optimisé, hors produit ; voir le rapport avant d'envisager une intégration.

L'étude D (`DecorProposalD.h`, `DecorProposalD.patch`, `DecorDSurface.png`) conserve la disposition et introduit un fond de plaque usiné derrière les contrôles transparents. Le binaire de capture utilise `SBD_DA05_DECOR_D_IMAGE` pour trouver la matière ; le patch est hors production. Les peintres fonctionnels restent inchangés, mais les pixels de fond sous ces commandes changent.

L'étude E (`DecorProposalE.patch`) reprend la matière de D et retire les passages de câbles. Elle reste hors produit et utilise le même fichier `DecorDSurface.png` et `SBD_DA05_DECOR_D_IMAGE`.

L'étude F (`DecorProposalF.patch`) explore une monture optique usinée sur la base de l'étude E, réutilise `DecorProposalD.h` et `DecorDSurface.png`, et demeure non appliquée au produit.

L'étude G (`DecorProposalG_b.h`, `DecorProposalG_b.patch`) explore un châssis à texture plus présente et des bandeaux renforcés sur la base de F. Elle modifie uniquement le rendu d'un prototype isolé, jamais le produit.

L'étude H (`DecorProposalH.h`, `DecorProposalH.patch`) retire les bandeaux refusés de G et conserve les montures F ; elle reste hors production.

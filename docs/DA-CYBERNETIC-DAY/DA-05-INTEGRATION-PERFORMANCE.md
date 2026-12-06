# DA-05 · Intégration PERFORMANCE

Ouverture autorisée par le propriétaire le 6 décembre 2026 après la clôture DA-04. Référence visuelle : DA-03 validée en verre fumé, avec les décisions de DA-01 à DA-04.

## État actuel — 6 décembre 2026

La direction H est intégrée : céramique usinée et montures F, sans câbles ni bandeaux ajoutés. Après l’occlusion des fonds cachés (`9263817`), une [correction limitée au zoom normal sur Mac](da05-preuves/zones-visibles-100-integration/RESULTATS.md) est intégrée : dessin des plaques par rectangles visibles, sans cache ni changement des commandes. Les zooms intermédiaires et les autres plateformes gardent le dessin précédent. [Capture macOS de la direction validée](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run179-9445601/r2i-performance-ouverture-1440x900.png).

Les résultats du code intégré `f2ebe47` sont désormais disponibles dans l’[audit GitHub du 6 décembre](AUDIT-GITHUB-2026-12-06.md). La fidélité native ciblée confirme 18 images avec écart maximal 3/255, neuf images aux zooms intermédiaires strictement identiques, des témoins répétés identiques, le relevé JSON inchangé et HUD/R2T PASS. Le diagnostic de rendu montre un gain variable à 100 % ; pas de baisse mémoire reproductible ni de gain général garanti. **La CI complète et la barrière wrapper échouent sur ROB-ASYNC : témoin non traité dans le délai après fermeture du menu NEXUS.** Ce résultat reste à diagnostiquer, sans modification des critères.

La dernière campagne GC-01 **du code intégré f2ebe47** est le [run 180](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310299) : GS-01 ×3,874, GS-02 ×2,366, GS-05 ×2,500 et GS-06 ×2,975 en échec ; GS-03 PASS ; audio non concluant. La mesure physique du Mac Studio porte sur `83edaa9`, avant même l’occlusion, et conserve ses [réserves](da05-preuves/mac-studio-20261206-83edaa9/RESULTATS.md). Ne pas attribuer aux nouveaux changements les valeurs d’anciennes campagnes ou les variations entre VM.

**DA-05 reste ouvert.** Aucune recette Reason 14 ni qualification physique M3 validée. La livraison privée `18a5801`, version `0.5.0-b263401846`, a été construite avec succès sur le Mac Studio : barrière PASS avec les neuf échecs connus, pluginval rigueur 10 PASS, installateur prêt. Elle précède f2ebe47 ; installation et [essai d’usage dans Reason](DA-05-ESSAI-USAGE-MAC-STUDIO.md) restent non confirmés. Les échecs de seuils ne démontrent pas à eux seuls une inutilisabilité sur le Mac Studio M4 Max 36 Go. Les critères et exceptions du protocole restent inchangés. Les caches ARGB/RGB et l’ancienne découpe fractionnaire restent écartés. Les sections suivantes conservent l’historique.

## Critères avant l'intégration et les mesures

- Appliquer la finition CYBERNETIC DAY à PERFORMANCE et à la barre qui l'accompagne. Préserver les bornes des composants, leurs libellés, valeurs, unités, états, sources, données, comportement et interactions. Conserver les dispositions existantes aux quatre zooms et aux différentes tailles de fenêtre.
- Réutiliser les matières et couleurs validées et les polices Inter/Exo 2 sous licence OFL. Le rouge reste réservé aux fonctions critiques et la modulation est représentée en graphite. Maintenir les repères de traçage et d'accessibilité fonctionnels.
- Comparer les captures du véritable éditeur à la DA-03, en distinguant écarts graphiques et fonctionnels. Vérifier les états et les fenêtres à 75, 100, 125 et 150 %.
- Exécuter le cœur et le wrapper avec leur barrière, préserver les critères et la liste des exceptions. Documenter chaque adaptation d'un oracle de couleur devenu obsolète et vérifier le nouveau contrat sans assouplissement.
- Exécuter GC-01 sur l'éditeur réel avec son protocole et sa référence historique, publier les résultats y compris les réserves. Les seuils restent ceux de l'addendum B2-00. La cible physique GC-01 est le M3 de base.
- Qualifier la construction et l'usage dans Reason 14 sur le Mac du propriétaire, après la CI et la comparaison visuelle. Clôture sur décision du propriétaire.

[Rapport DA-04](DA-04-QUALIFICATION.md) · [Décisions](DECISIONS.md) · [Protocole GC-01](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-GRAPHICS-PERFORMANCE-PROTOCOL.md)

## Première intégration (en cours de qualification)

Le peintre de matières DA-04 est déplacé dans `ui/day/CeramicPainters` et partagé par le banc et le produit. Les fontes sont embarquées par JUCE BinaryData. La racine PERFORMANCE et sa barre activent localement le rendu CYBERNETIC DAY. Les autres pages continuent d'utiliser les peintres historiques en attendant leurs lots de déclinaison.

Les panneaux, la barre, les rotatifs, les choix, les listes, les onglets, les touches et les montures sont dessinés à partir des géométries et données du véritable éditeur. Les anneaux de modulation utilisent un graphite ardoise, en conservant les rayons et les positions de prise à la souris. Les contrôles de couleur MO-RING-01 et de course O-1i sélectionnent la couleur attendue selon la page. Leurs critères géométriques et leurs seuils sont inchangés. Les peintres R1 et les oracles historiques indépendants restent disponibles pour les autres pages.

### Première vérification Linux

Compilation du wrapper en Release avec JUCE 9.0.6 réussie. Le mode SBD_R2U_DUMP a fourni les captures à densité 1× et 2× du véritable éditeur. Les **120 éléments du relevé JSON sont strictement identiques** au relevé DA-03, y compris leurs bornes, libellés, valeurs et états.

![Comparaison PERFORMANCE](da05-preuves/linux-premiere-integration/comparaison-performance.png)

Les dix critères de la suite ciblée SBD_R2T_TESTS passent, dont le nombre de commandes, les changements de types contextuels, les dispositions nominales et compactes, l'agrandissement de MONITOR, les gestes du prisme, la stabilité de CARRIER et les menus. L'image Linux nominale montre les signaux réels PRISM, FM WAVE et SCOPE. Dans cette première capture, la courbe CROSS est absente à l'instant du relevé. Les 12 captures complémentaires aux différents zooms confirment la présence de la courbe CROSS mesurée en violet.

[Capture native Retina](da05-preuves/linux-premiere-integration/dev-2x.png) · [Relevé JSON](da05-preuves/linux-premiere-integration/perf.json) · [Tests R2-T](da05-preuves/linux-premiere-integration/r2t-tests.txt) · [MONITOR agrandi](da05-preuves/linux-premiere-integration/t-perf-1440x900-monitor.png)

### Captures des tailles et zooms pris en charge

L'option de capture `SBD_DA05_ZOOMS=1` du banc R2-T produit les douze images (trois tailles et quatre zooms), avec le signal issu du véritable processeur. Les zones qui dépassent la fenêtre utilisent le défilement existant, dont l'accessibilité a été contrôlée par RT-LAY-03. Le moniteur est également capturé agrandi.

![Douze configurations](da05-preuves/linux-zooms/planche.png)

[Captures natives](da05-preuves/linux-zooms/) · [Barrière Linux](da05-preuves/linux-premiere-integration/barriere.txt) · [Journal wrapper](da05-preuves/linux-premiere-integration/wrapper-complet.txt)

La tentative de suite Linux complète reprend le journal du cœur de DA-04, dont les sources, la configuration et les tests sont inchangés. Le wrapper s'interrompt au même événement X11 BadWindow (PB) qu'avant l'intégration. La barrière reste refusée sur cet environnement. La suite macOS complète fait foi.

### Suite du lot

La première intégration est proposée pour qualification. CI macOS complète, campagne GC-01, contrôle des oracles de couleur, lisibilité de la télémétrie et recette Reason 14 restent à vérifier. Les critères de clôture demeurent ceux définis en tête de ce rapport. DA-05 est ouvert.

### Premier diagnostic de performances sur l'éditeur réel

Le banc GC-01 a terminé 71 séries sous Linux en mode rapide (commit d'intégration `4c12b77`, 8 passages + 2 chauffes pour GP-01). Les journaux de cette mesure non probante sont disponibles [ici](da05-preuves/linux-gc01-rapide/). Aucun repeint périodique au repos. Le p95 du geste NEXUS est de 3,03 ms. Le p95 de la série PERFORMANCE dynamique (tick et rendu forcé) est de 59,30 ms et le rendu complet à 100 % a une médiane de 130,85 ms. Le coût d'ouverture au zoom et de redimensionnement doit être examiné avec la comparaison sur la même machine. Le banc rapide Linux ne valide aucun seuil comparatif GC-01 ni le seuil physique M3.

Les campagnes de qualification du commit `4c12b77` sont lancées sur GitHub : [production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521296), [preuves GC-01](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521142), [bibliothèque](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521318) et [banc isolé DA-04](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521126).

### Optimisation des matières après le diagnostic rapide

Le banc rapide avant DA-05, reconstruit à partir de `cdb32d0` avec les mêmes modules JUCE et le même cœur, attribue un surcoût significatif à la première intégration. Des diagnostics isolés ont temporairement supprimé le grain puis les ombres dans des binaires de mesure distincts. Ces variantes servent uniquement à attribuer le coût. Les matériaux retenus conservent le grain, les reliefs et les ombres.

Le code produit utilise maintenant des tuiles de grain prééchantillonnées aux échelles physiques usuelles, des corps de NEXUS Micro de deux tailles préconstruits pour cinq états et sept échelles, et huit morceaux du flou de plaque préparés à partir du peintre d'origine. Ces ressources sont immuables et indépendantes des paramètres du synthétiseur. Leur stockage théorique cumulé, images comprises, est d'environ 2,33 Mio (hors surcharge d'allocateur et polices). Aucun cache de plaque entière. Une variante à rubans de matière mis en cache par plaque a été mesurée puis écartée car ses résultats à 75 % et en redimensionnement maximal sont moins bons.

Les résultats du banc rapide sur le même hôte Linux sont publiés ci-dessous. Ils ne constituent pas le verdict GC-01 (le banc de qualification compare l'éditeur à la référence historique en alternance).

| Mesure | Avant DA-05 | Première intégration | Après optimisation |
|---|---:|---:|---:|
| GP-01, médiane à 75 % | 25,10 ms | 141,09 ms | 53,82 ms |
| GP-01, médiane à 100 % | 23,29 ms | 130,85 ms | 54,66 ms |
| GP-01, médiane à 150 % | 17,84 ms | 109,63 ms | 46,72 ms |
| GP-02, p95 dynamique total | 21,97 ms | 59,30 ms | 24,19 ms |
| GP-07, p95 du geste NEXUS | 0,64 ms | 3,03 ms | 1,02 ms |
| GP-06, p95 à 1440 × 900 | 29,64 ms | 126,58 ms | 58,16 ms |
| GP-06, p95 à 2560 × 1440 | 80,01 ms | 438,18 ms | 207,45 ms |

L'écart moyen avant/après optimisation au niveau des 56 cellules de potentiomètres est de 0,373 niveau RVB sur 255 (écart maximal ponctuel de 23 niveaux au lissage d'une arête). L'écart moyen des titres de plaques est de 0,0145 niveau, maximal de 3. Les 120 entrées du relevé restent identiques et les dix critères R2-T repassent. Le coût dynamique se rapproche de celui de l'ancien rendu, avec un coût de dessin complet et de redimensionnement encore supérieur. Les seuils de GC-01 restent inchangés.

[Preuves des diagnostics et mesures](da05-preuves/linux-optimisation/) · [Capture optimisée Retina](da05-preuves/linux-optimisation/dev-2x.png)

Le banc DA-04 partagé a été exécuté sur le premier commit DA-05 via [GitHub Actions](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521126). Les 24 configurations réussissent et les trois captures sont identiques en octets aux preuves DA-04 macOS optimisées. La [CI du laboratoire historique](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521318) réussit également. Les matériaux mis en cache sont activés seulement dans le peintre produit.

### Première campagne macOS et affinage du rendu

La [CI de production de `4c12b77`](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521296) réussit (construction, tests, sanitisation temps réel, recette de l'installateur VM). La campagne distincte [GC-01 run 171](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521142), antérieure aux caches, est en revanche refusée : GS-01 (4,31×), GS-02 comparatif (3,25×), GS-05 (2,20×) et GS-06 comparatif (5,02×) en échec, GS-03 PASS, GS-04 et GS-07 non concluants. La barrière wrapper signale un écart `ROB-ASYNC` sur l'attente de la file de messages du menu NEXUS (un écart sur 46 vérifications) en plus de l'exception AUT-02 documentée. Aucun oracle n'est abaissé. Les [verdicts](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/macos/run171-4c12b77/gc01-verdicts.txt) et la [barrière](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run171-4c12b77/barrier.txt) sont conservés.

Une seconde campagne qualifie les caches du commit `03c29d8` : [production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47640254721) et [GC-01](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47640254733). Le banc indépendant DA-04 et le Component Lab historique de ce commit ont réussi.

La lecture du code de JUCE 9.0.6 identifie une autre source de coût sur macOS : CoreGraphics reconstruit le CGImage et copie les pixels à chaque affichage d'une image de type `SoftwareImageType`, alors qu'une image native conserve son CGImage. Le produit convertit donc les tuiles immuables déjà rasterisées en images natives sur macOS uniquement. Les pixels d'origine ne sont pas redessinés ; les tailles, le nombre de tuiles et les états sont inchangés. Cette conversion peut conserver une seconde copie des pixels (environ 2,33 Mio supplémentaires au maximum théorique hors alignement et métadonnées). La campagne GC-01 doit établir l'effet réel sur le temps et la mémoire. Le laboratoire indépendant conserve son chemin de dessin initial.

Les petites pastilles des écrans PERFORMANCE adoptent également l'insert verre fumé `#3E4E5B` au lieu de l'ancien carbone, sans modifier leur géométrie, leur nature ou leur texte. Le rendu historique reste intact hors PERFORMANCE. Les dix tests R2-T ont de nouveau réussi après cette retouche.

La recette sur Mac Studio et dans Reason 14 demeure à faire. Le [kit GC-01 physique](../../tools/m3/README.md) et le [protocole Reason 14](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-07/B2-07-RECETTE-PHYSIQUE.md) sont prêts ; sur M4 Max, la mesure physique est complémentaire et ne certifie pas la cible M3 de base.

[PERFORMANCE avec CROSS mesuré](da05-preuves/linux-verre-fume/da05-1440x900-zoom-100.png) · [Capture Retina](da05-preuves/linux-verre-fume/dev-2x.png) · [Tests ciblés](da05-preuves/linux-verre-fume/r2t-tests.txt) · [Relevé fonctionnel](da05-preuves/linux-verre-fume/perf.json), identique en octets au précédent.

**Arbitrage visuel du 6 décembre 2026 :** après avoir demandé des retouches, le propriétaire a précisé qu’il valide le rendu fonctionnel déjà réalisé. Il souhaite une proposition de détails décoratifs cybernétiques (structure robotique, passages de câbles), qui ne modifient pas ce rendu ni le fonctionnement. Voir [DECISIONS](DECISIONS.md). La proposition reste indépendante du produit jusqu’à son accord ; DA-05 reste ouvert techniquement.

Le [run GC-01 172](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47640254733) du commit `03c29d8` a terminé avec la **barrière wrapper PASS** (ROB-ASYNC 46 vérifications, 0 écart ; seule exception AUT-02 connue). Les quatre écarts GC-01 persistent : GS-01 3,74×, GS-02 comparatif 2,85×, GS-05 2,13×, GS-06 comparatif 2,53× ; GS-03 PASS, GS-04/GS-07 non concluants. Voir les [verdicts](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/macos/run172-03c29d8/gc01-verdicts.txt). La [CI de production de `03c29d8`](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47640254721) a également réussi. La campagne qui mesure la conversion native des images (`8330668`) est [en cours](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47641095474) ; la [CI de production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47641095429) est en attente. Les deux laboratoires indépendants de ce commit passent.

[Étude décorative « Châssis robotique »](DA-05-PROPOSITION-DECOR.md) : proposition distincte, sans modification de production, à arbitrer après examen des captures.

### Intégration de la finition choisie H

La variante H a été choisie par le propriétaire le 6 décembre 2026 ; son avis reste réservé quant à l'ambition de la direction artistique. Le choix porte sur l'aspect, pas sur la clôture du lot ni sur les performances. Critères avant intégration : conserver la géométrie, les libellés, les valeurs, les tracés et les interactions ; conserver les montures optiques et la matière choisies, sans passages de câbles ni bandeaux refusés ; embarquer les ressources dans le produit sans dépendance à un chemin local ; comparer l'éditeur réel à la capture H ; exécuter les tests ciblés et les barrières inchangées ; mesurer le surcoût à l'aide de GC-01 ; conserver la qualification sur Mac Studio / Reason et la cible M3 physique distinctes. Les seuils GC-01 restent ceux de l'addendum B2-00.

La finition H choisie est intégrée aux sources de l'éditeur réel. La texture est embarquée dans la cible JUCE et partagée entre les plaques des éditeurs ouverts, sans cache à minuterie ; elle est libérée lorsque la dernière plaque est détruite. Le test dédié `SBD_DA05_MATERIAL_TEST=1` a vérifié le partage par deux éditeurs réels, la conservation après fermeture du premier et la libération après fermeture du second. La capture Retina du produit intégré est **identique pixel par pixel** à la maquette H sur Linux ; le relevé des 120 éléments est identique en octets et les dix critères R2-T réussissent. [Preuves](da05-preuves/integration-h-linux/).

Ces vérifications ne constituent pas une qualification GC-01 ni une recette Reason. Les campagnes comparatives macOS précédentes indiquent des dépassements des seuils graphiques ; un cache expérimental est étudié séparément, sans réduction de seuil ni changement fonctionnel.

La suite complète Linux donne une [barrière refusée](da05-preuves/integration-h-linux/barrier.txt), **identique en octets à celle de la première intégration sur le même environnement** : résultats obligatoires D2R-03 absents ; ST-02 et ZC-03 en échec non attendu sur Linux, en plus des échecs connus ; interruption du wrapper par X11 `BadWindow`. La suite macOS reste nécessaire : aucune conformité globale n'est déduite des tests ciblés Linux.

La campagne GitHub de la version intégrée `3055e65586a368d8667a5a7bdc7d6f55f2cdbb4a` est lancée : [construction et tests macOS](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47650220758), [barrière wrapper et GC-01](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47650220752) et [Component Lab](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47650220739).

#### Diagnostic non intégré : cache sélectif de matière

Un cache expérimental est étudié uniquement sous Linux, sans changement du produit. Le premier cache de 12 Mio se dégradait à 150 % car deux grandes surfaces se chassaient mutuellement ; la variante sélective les départage et n'utilise le cache qu'aux échelles physiques entières ≥ 2. Deux passages rapides alternés donnent, pour le dessin complet à 100 %, 93,1 / 106,7 ms en direct contre 68,0 / 74,4 ms avec le cache ; p95 dynamique 41,4 / 45,3 contre 29,9 / 29,4 ms ; à 75 % le cache est désactivé et les résultats sont dispersés ; au redimensionnement 2560 × 1440 aucun gain stable n'est établi. Les captures Retina aux quatre zooms ont un écart maximal de 0 ou 1 niveau RVB sur 255, hors tracé dynamique. [Mesures et patch expérimental](da05-preuves/cache-experimental-linux/).

Ce prototype conserve actuellement ses images dans un cache `thread_local` et **n'est pas intégrable en l'état** : il devrait être lié à la durée de vie des éditeurs et testé à deux instances. Le plafond de 12 Mio de pixels ne borne pas la mémoire réelle sur macOS : CoreGraphics peut en garder une copie. Les seuils de mémoire étant déjà en échec avant cette finition, aucune amélioration ni conformité GC-01 macOS ne peut en être déduite.

Le test de partage/libération à deux éditeurs est ajouté à la CI de production pour les futures campagnes macOS. Il reste distinct de l'inventaire de barrière existant ; aucune exception ni aucun seuil n'a été modifié.

La campagne macOS [run 174](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47650220752) de `3055e65` refuse la barrière wrapper : `HUD-CTX` signale un pixel d'écart sur la monture de SCOPE à 150 % (en plus de l'exception AUT-02). L'écart est reproduit sous Linux et attribué à la monture ajoutée, pas à la texture ; une correction est en cours, sans assouplissement de l'oracle. GC-01 comparatif donne GS-01 5,019×, GS-02 2,735×, GS-05 2,303× et GS-06 3,846× (échecs), GS-03 PASS, GS-04 et GS-07 non concluants. Les [verdicts](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/macos/run174-3055e65/gc01-verdicts.txt) et la [barrière](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run174-3055e65/barrier.txt) sont conservés. Le [workflow production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47650220758) échoue également à la barrière. La VM est comparative et non certifiante ; la cible physique M3 et la recette Reason restent non exécutées pour cette version.

La différence HUD-CTX a été reproduite localement (SCOPE, zoom 150 %, pixel monture `(650,4)` : `#80919a` contre `#80919b`) puis isolée à la monture : retirer la texture de plaque ne change rien, retirer uniquement la monture supprime l'écart. Une sous-couche titane opaque, arrondie et contenue dans le bord de la monture, fait repasser HUD-CTX aux trois zooms sur Linux, sans changement du test. La comparaison Retina indique 12 pixels d'angle modifiés sur chacun des écrans statiques PRISM / XY / MONITOR / CARRIER, écart maximal 21 à 23 niveaux RVB sur ces pixels, moyenne inférieure à 0,001 sur chaque zone ; les 120 éléments du relevé restent identiques. [Diagnostic](da05-preuves/hud-ctx-linux/). La confirmation macOS reste requise.

Après recompilation complète du wrapper avec la correction, les vérifications ciblées repassent : `HUD-CTX` PASS (30 afficheurs, 2 301 478 pixels opaques, 0 écart, trois zooms), suite HUD 8/8, partage/libération à deux éditeurs PASS et R2-T 10/10. Les [journaux](da05-preuves/hud-ctx-linux/) sont conservés. Une nouvelle campagne macOS doit confirmer ces résultats et re-mesurer GC-01.

#### Optimisation sans cache : cadre annulaire

Un remplissage de bordure de plaque s'effectuait aussi au centre, intégralement recouvert ensuite par une plaque opaque. Le chemin produit ne dessine maintenant que son anneau, avec une marge de recouvrement, sans mémoire persistante supplémentaire. La voie du laboratoire DA-04 reste inchangée. Sur Linux, les 12 captures à densité 1× et les quatre captures Retina nominales aux zooms 75/100/125/150 sont identiques pixel pour pixel ; les trois captures DA-04 sont identiques en octets, les 120 éléments du relevé sont identiques et R2-T 10/10 réussit.

En mode rapide Linux alterné, la médiane de rendu complet à 100 % passe de 92,28 / 90,47 ms à 83,32 / 86,19 ms ; le p95 dynamique de 44,51 / 40,08 à 39,50 / 37,55 ms. Le gain est variable, non établi à 75 % ni au redimensionnement maximum, et n'est pas un verdict macOS ou GC-01. [Rapport et mesures](da05-preuves/optimisation-anneau-linux/). Les seuils restent inchangés.

Après application de l'anneau aux sources, recompilation incrémentale et nouvelle liaison du wrapper : HUD-CTX PASS aux trois zooms (0 pixel d'écart), partage/libération de la texture à deux éditeurs PASS et R2-T 10/10 PASS ; [journaux](da05-preuves/optimisation-anneau-linux/). Le banc DA-04 partagé et les vérifications macOS sont à confirmer par la CI.

La campagne [run 175](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47653161334) de `8a6dccb` confirme la correction sur macOS : barrière wrapper PASS, seule exception AUT-02 documentée ; le test dédié de partage/libération à deux éditeurs a réussi dans le [workflow de production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47653161335). GC-01 reste en échec sur GS-01 (3,690×), GS-02 (2,968×), GS-05 (2,628×) et GS-06 (3,309×). GS-03 passe ; GS-04 et GS-07 sont aussi en échec sur le p99 éditeur fermé (1,357×, bruit A/A 0,160). Cette mesure comparative VM ne prouve pas une cause audio, et ne constitue pas une qualification physique. Les [verdicts](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/macos/run175-8a6dccb/gc01-verdicts.txt) et la [barrière](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run175-8a6dccb/barrier.txt) sont conservés. DA-05 reste ouvert.

La variante d'optimisation par exclusion du fond derrière les écrans reste une étude Linux, non intégrée : elle demande notamment un contrat et des tests d'opacité, ainsi que des garde-fous sur les effets, transformations et zones découpées. La correction retenue conserve le dessin complet du fond.

La campagne comparative CE-B2-10 à cinq alternances est demandée sur le code `83edaa9`, après les premiers dépassements observés en VM. Elle ne modifie aucun seuil et ne remplace ni la mesure physique ni la recette dans Reason.


### Suivi du 6 décembre — code `83edaa9`

La campagne [run 176](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47654035433) conserve les échecs GS-01 (3,414×), GS-02 (2,598×), GS-05 (2,681×) et GS-06 (3,647×). GS-03 passe ; GS-04 et GS-07 sont non concluants. Ces résultats ne démontrent pas un gain macOS de l'optimisation en anneau. La barrière wrapper refuse S-COST-01 : SETUP médiane 2,29 ms pour un seuil de 2 ms, contre 0,99 ms au run 175. Ce dépassement reste ouvert, sans modification du seuil ni des exceptions. Le contrôle ciblé Linux ultérieur passe (SETUP 0,80 ms ; TOOLS 0,84 ms ; huit critères réussis), ce qui ne remplace pas le verdict macOS. Les preuves brutes sont conservées dans les dossiers GC01 et PB du run 176.

La campagne [run 177 à cinq alternances](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47656204863) est en cours sur `b69b455`, identique en code produit à `83edaa9`. La mesure physique complémentaire utilise le kit existant `tools/m3/run_m3_gc01.sh` dans une copie isolée de `83edaa9a46eb96624cbdc01c7687a114d6197c98` : A/A local, cinq alternances, référence et seuils inchangés. Aucun plugin n'est installé par ce kit. Le Mac Studio M4 Max du propriétaire ne vaut pas qualification du minimum M3. La recette Reason reste distincte et DA-05 ouvert.


### Mesure physique reçue — Mac Studio M4 Max

Les cinq alternances du code `83edaa9` confirment les dépassements : rendu PERFORMANCE jusqu'à ×4,496, rafraîchissement ×2,914 (32,535 ms pour la cible de 11,1 ms), mémoire ×2,575 (245,453 Mio de surcoût éditeur), quatre redimensionnements en dépassement reproductible. GS-03 passe ; l'audio GS-04/07 reste non concluant. Les verdicts recalculés correspondent exactement à l'archive remise. Le PASS absolu du glisser NEXUS ne vaut pas PASS des redimensionnements. Voir le [rapport et les mesures physiques](da05-preuves/mac-studio-20261206-83edaa9/RESULTATS.md). DA-05 reste ouvert ; aucune validation ni modification de seuil n'est déduite de l'envoi de l'archive.


### Diagnostic de coût après mesure physique

La suppression du dessin masqué dans les montures a été essayée hors produit ; le gain local est faible et variable, elle n'est pas intégrée ([preuves](da05-preuves/diagnostic-monture-linux/RESULTATS.md)). Un workflow manuel `da05-diagnostic.yml` exporte le code dans une copie isolée puis mesure trois séries, avec témoins avant/après et ordre inversé au milieu, en omettant séparément gravure, grain, textes, NEXUS ou ombres. Le script refuse le dépôt de travail et vérifie ses points d'insertion avant toute écriture ; les trois sources instrumentées compilent sous Linux. Il utilise GP-01 et RSS ouvert du diagnostic existant, toutes vues, répétitions complètes ; aucun verdict officiel GC-01 n'est calculé sur ces images volontairement incomplètes. Le produit, ses seuils et ses exceptions restent inchangés. Le but est d'attribuer le coût sur CoreGraphics avant toute nouvelle optimisation.


### Correction du dessin des fonds recouverts

Le contrat d'opacité est maintenant explicite et testé : seules les régions centrales garanties des cinq classes d'écran sont exclues du fond de plaque, avec retour au dessin complet si les conditions changent. Le wrapper Release passe 1 920 contrôles d'opacité, 14 cas de repli, HUD 8/8, R2-T 10/10 et la durée de vie de la texture ; 18 captures ont un écart maximal de 1/255 et le relevé reste identique. Le gain local est de 14–16 % à 100 %, 33–37 % à 150 % ; aucune conclusion mémoire ou macOS n'est déduite. [Contrat, adaptations de capture et preuves](da05-preuves/occlusion-linux/RESULTATS.md). La CI macOS devra exécuter le nouveau contrôle avant toute qualification ; DA-05 reste ouvert.

La campagne précédente à cinq alternances [run 177](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47656204863) termine avec barrière PASS (AUT-02 connu uniquement), mais GS-01 ×4,153, GS-02 ×3,291, GS-05 ×2,511 et GS-06 ×3,842 restent en échec. GS-03 passe ; l'audio GS-04/07 reste non concluant. Elle précède la correction d'occlusion.


Le [diagnostic macOS par couches](da05-preuves/attribution-macos-47660050646/RESULTATS.md) est terminé : la gravure et le grain contribuent au coût à 100 % malgré une forte variation des témoins ; la gravure contribue également à la mémoire, sans expliquer tout le surcoût. Aucun élément artistique n'est retiré. Le prochain diagnostic compare le recadrage de l'image source, sans cache ajouté, à des témoins encadrants.


Le [run 178](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47661198565) de l'occlusion `9263817` termine avec barrière PASS ; les contrôles d'opacité et de texture passent aussi dans la CI de production. GC-01 reste en échec : GS-01 ×3,809, GS-02 ×2,199, GS-05 ×2,507 (227,961 Mio), GS-06 ×3,436. GS-03 passe ; l'audio demeure non concluant. La variation entre machines virtuelles ne permet pas de déduire un gain exact par comparaison avec le run 177. DA-05 reste ouvert.

Le [recadrage est rejeté après mesure macOS](da05-preuves/recadrage-macos-47662443675/RESULTATS.md) : plus lent à 100 % dans les trois séries, sans baisse mémoire reproductible. Il n'entre pas dans le produit. Le diagnostic suivant distingue le dessin DAY, les plaques, les polices et la préparation des matériaux. Trois séries avec témoins encadrants et ordre inversé au milieu ; le mode `init` mesure uniquement l'initialisation du peintre après la même première activité audio, avant ouverture d'un éditeur. Les variantes sont appliquées seulement à une copie exportée ; aucune ne vaut qualification ni proposition artistique. Leurs sources instrumentées ont compilé sous Linux avant envoi.

Le test d'opacité utilise désormais trois fichiers temporaires pour les préférences d'affichage, d'aide et de MIDI Learn ; il les supprime à sa sortie afin de ne pas influencer les tests suivants. Il repasse avec 1 920 rendus, zéro pixel non opaque et 14 replis vérifiés.


La [CI de production `9263817`](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47661198493) termine en succès pour ses quatre jobs (build/test/package, script local, manuel Playwright, RealtimeSanitizer). Cela valide les contrôles de cette campagne, pas les seuils GC-01 ci-dessus. L’arrêt anticipé supplémentaire quand le clip devient vide a été [essayé puis retiré](da05-preuves/clip-vide-linux/RESULTATS.md), faute de gain reproductible. La campagne mémoire [47663896219](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47663896219) porte sur `9445601`, même code produit que `9263817` ; elle reste une étude isolée.


La [campagne mémoire est terminée](da05-preuves/memoire-macos-47663896219/RESULTATS.md). Initialisation du peintre : 9,3–9,6 Mio ; témoins après toutes les vues : 213–245 Mio. Les omissions ne désignent pas une cause unique ; retirer les matériaux préparés ralentit le rendu. Le dessin des plaques reste une cible d’optimisation. Un prototype isolé répète explicitement les mêmes tuiles de grain ; captures nominales 1×/2× identiques sous Linux, HUD 8/8. Il doit être évalué sur macOS avant intégration.


La CI `9445601` termine en succès, y compris le test d’opacité avec préférences isolées. Le [run 179](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47663896224) passe la barrière wrapper mais conserve GS-01 ×4,024, GS-05 ×2,191 (206,836 Mio) et GS-06 ×3,158 en échec ; GS-02 devient non concluant compte tenu du bruit, pas PASS. GS-03 passe et l’audio reste non concluant. Même produit que `9263817` ; ne pas convertir cette variation de VM en gain causal. Le [prototype de répétition explicite du grain](da05-preuves/grain-tuiles-linux/RESULTATS.md) demeure hors produit ; son contrôle élargi montre jusqu’à 3/255 aux origines fractionnaires.


La [mesure du grain sur macOS est terminée](da05-preuves/grain-tuiles-macos-47666153308/RESULTATS.md) : amélioration à 75 % dans les trois séries, mais pas de gain généralisable à 100/150 % dans la dernière, ni de baisse mémoire reproductible. Variante non intégrée à ce stade ; fidélité CoreGraphics encore à qualifier. Une étude isolée des fonds statiques complets est engagée, sans modifier le produit ni ses seuils.


L’[étude Linux des fonds statiques](da05-preuves/fonds-cache-linux/RESULTATS.md) donne 38–40 % de gain à 100 % en régime chaud, mais ralentit le premier affichage et conserve quelques écarts de biseau. Registre temporaire non livrable (durée de vie et budget non qualifiés). La campagne macOS doit mesurer temps chauds, premiers rendus et RSS ; aucun cache n’est intégré au produit à ce stade. La CI de production `49988bf` a terminé en succès.


La [campagne macOS des fonds ARGB](da05-preuves/fonds-cache-macos-47669019981/RESULTATS.md) ne retient pas ce cache : mémoire en hausse dans deux séries sur trois, premiers rendus nettement ralentis, gain chaud moins probant que sous Linux. Une dernière étude compare [RGB et ARGB avec coin direct](da05-preuves/fonds-opaques-linux/RESULTATS.md), avec deux profils natifs séparés des mesures. Le produit reste identique à `9263817` ; DA-05 reste ouvert.


La [comparaison RGB/ARGB macOS](da05-preuves/fonds-opaques-macos-47671098486/RESULTATS.md) écarte les deux caches : surcoût RSS supérieur aux témoins dans les trois séries. Le profilage cible les gradients des plaques. Une [découpe expérimentale des zones visibles sans cache](da05-preuves/zones-visibles-linux/RESULTATS.md) préserve les captures Linux à 2/255 maximum et passe HUD 8/8 ; elle reste isolée, à mesurer sur Mac. La CI de production `e380919` a terminé en succès.


La [découpe sans cache sur macOS](da05-preuves/zones-visibles-macos-47674104697/RESULTATS.md) améliore les neuf couples série/zoom face aux deux témoins (6,2–25,2 % à 100 %). La mémoire ne baisse pas de manière reproductible. Un contrôle natif des captures, HUD et R2T est engagé ; le prototype demeure hors produit. Cette passe se termine par ce contrôle et son bilan, sans nouvelle piste expérimentale.


Le [contrôle natif final](da05-preuves/zones-visibles-fidelite-macos-47675637375/RESULTATS.md) passe HUD 8/8 et R2T 10/10, avec JSON identique, mais relève des écarts décoratifs aux zooms fractionnaires (jusqu’à 119/255 ponctuellement). Le prototype de découpe n’est pas intégré. La CI complète `18a5801` a terminé en succès pour le produit inchangé. Cette passe est terminée ; restent les corrections de performance GC-01 et la qualification physique/Reason, sans clôture de DA-05.


Reprise à la demande du propriétaire : correction limitée au zoom 100 %, avec repli vers le dessin actuel pour les autres transformations. Les [captures Linux](da05-preuves/zones-visibles-100-linux/RESULTATS.md) confirment l’identité aux zooms intermédiaires ; contrôles natifs en cours, prototype non intégré. Un [essai d’usage Reason sur Mac Studio](DA-05-ESSAI-USAGE-MAC-STUDIO.md) distingue la question pratique des critères GC-01 : les échecs du banc ne démontrent pas à eux seuls une inutilisabilité sur M4 Max.


La correction limitée à 100 % est maintenant [intégrée](da05-preuves/zones-visibles-100-integration/RESULTATS.md), uniquement sur Mac et sous conditions d’alignement. Le contrôle Linux du produit intégré passe avec identité nominale 1×/2×. La CI native complète, la comparaison du code intégré et GC-01 sont nécessaires avant toute conclusion technique ; aucun seuil assoupli et aucune clôture de DA-05.

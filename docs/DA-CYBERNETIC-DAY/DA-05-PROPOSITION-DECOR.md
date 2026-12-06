# DA-05 — Proposition « Châssis robotique »

Le 6 décembre 2026, le propriétaire a validé le rendu fonctionnel PERFORMANCE et demandé une étude de détails de structure robotique et de passages de câbles. La maquette doit être réalisable sans modifier les composants artistiques fonctionnels. Cette étude a donc été **dessinée et compilée en JUCE** dans un binaire d'essai de l'éditeur réel, à partir du commit `8330668`. Elle n'est pas intégrée au produit ; aucun fichier de production n'a été modifié pour cette étude.

![Proposition à 1440 × 900](da05-preuves/proposition-decor/PROPOSITION-PERFORMANCE-1440.png)

## Décoration proposée

- Agrafes de maintien biseautées aux angles des plaques, nervures d'usinage en titane ; elles restent dans la bordure existante.
- Passages de trois conducteurs gainés dans certaines jointures entre plaques, avec brides métalliques. Pas de flèche, d'indication de routage ni de nouvelle couleur de moteur : ces conduits sont purement décoratifs.
- Gaine exposée dans l'espace libre de la deuxième rangée de la barre supérieure, calculé à partir des rectangles des vrais composants visibles. Elle disparaît dès que cet espace est insuffisant.
- Palette neutre de titane, ardoise et graphite déjà utilisée dans CYBERNETIC DAY. Aucune animation ni couche d'image importée.

![Détails extraits de la capture Retina](da05-preuves/proposition-decor/DETAILS-DECOR.png)

[Version large 2560 × 1600](da05-preuves/proposition-decor/PROPOSITION-PERFORMANCE-2560.png) · [Version compacte 960 × 640](da05-preuves/proposition-decor/PROPOSITION-COMPACTE.png) · [MONITOR agrandi](da05-preuves/proposition-decor/PROPOSITION-MONITEUR-AGRANDI.png)

## Faisabilité constatée

Les décors utilisent seulement des chemins, traits, aplats et dégradés JUCE. La peinture du fond est limitée aux jointures existantes ; le dessin des fixations exclut le contenu de la plaque, les rectangles des enfants visibles et la poignée de redimensionnement. Les zones non concernées ne déclenchent pas la construction des chemins décoratifs. La maquette a été capturée aux tailles 960 × 640, 1440 × 900 et 2560 × 1600 et aux quatre zooms existants, sans modification de la disposition.

- Relevé JSON : **120 entrées strictement identiques en octets** au rendu fonctionnel validé.
- Comparaison pixel à pixel à 2× : **103 zones fonctionnelles, zéro pixel différent dans ces zones** (contrôles, textes, écrans et poignée de redimensionnement). Au total, 102 047 des 5 184 000 pixels de la capture changent (1,97 %), dans les espaces structurels.
- Suite R2-T réelle : **10 critères PASS**, aucun échec.
- Aucun nouveau composant ni événement de souris ; le patch de démonstration reste non appliqué.

[Preuve des pixels](da05-preuves/proposition-decor/pixel-proof.json) · [Relevé](da05-preuves/proposition-decor/perf.json) · [Tests](da05-preuves/proposition-decor/r2t-tests.txt) · [Code et patch d'étude](../../tools/da05/README.md)

La qualification GC-01 intégrale du produit n'est pas acquise ; le coût spécifique des détails décoratifs est étudié par un banc rapide sur le même hôte Linux. Une future intégration, si le propriétaire la valide, sera soumise aux seuils GC-01 inchangés ainsi qu'à la recette dans Reason 14. Les mesures physiques du Mac Studio et la cible M3 de base restent distinctes.

### Diagnostic rapide du coût de cette proposition, Linux

Même banc et même hôte, deux binaires (rendu fonctionnel validé et proposition), mode rapide non probant. Le rendu après les protections de clip donne exactement la même capture Retina en octets que la maquette présentée. Aucun nouveau repeint au repos.

| Mesure | Sans décors | Proposition |
|---|---:|---:|
| GP-01 médiane, PERFORMANCE 100 % | 54,80 ms | 59,95 ms |
| GP-02 médiane, rafraîchissement dynamique | 17,88 ms | 17,73 ms |
| GP-02 p95, rafraîchissement dynamique | 21,60 ms | 26,30 ms |
| GP-07 p95, geste NEXUS | 1,18 ms | 0,97 ms |
| GP-06 p95, redimensionnement 1440 × 900 | 64,02 ms | 61,55 ms |
| GP-03, repeints au repos | 0 | 0 |

Le rendu complet ajoute environ 5 ms dans cette exécution ; la dispersion du p95 dynamique comporte plusieurs valeurs aberrantes. La décoration est donc réalisable graphiquement mais son coût final devra être confirmé (en particulier la marge sur les seuils déjà en échec pour le rendu de base), **sans attribuer à ce diagnostic un PASS GC-01 ni une garantie physique**. [Mesures brutes et conditions](da05-preuves/proposition-decor/gc01-rapide/).

## Variante B — caractère cybernétique renforcé

À la demande du propriétaire (« B »), la version renforcée agrandit la gaine de la barre, ajoute un quatrième conducteur, multiplie les brides dans les jointures et enrichit les biseaux avec des rainures. Les éléments restent confinés aux espaces disponibles : sur la fenêtre compacte, la gaine de barre disparaît si elle ne tient pas. La variante est une **maquette JUCE isolée**, pas une modification du produit.

![Version renforcée](da05-preuves/proposition-decor-b/PERFORMANCE.png)

[Voir les détails](da05-preuves/proposition-decor-b/DETAILS.png) · [Fenêtre compacte](da05-preuves/proposition-decor-b/COMPACT.png) · [Fenêtre large](da05-preuves/proposition-decor-b/LARGE.png) · [Prototype reproductible](../../tools/da05/DecorProposalB.patch)

Le relevé des 120 éléments est identique en octets à la version sans décoration. La comparaison de la capture 2× relève zéro pixel différent dans les 103 zones fonctionnelles du relevé. Les 10 tests R2-T réussissent. Un essai rapide Linux (non certifiant) mesure un rendu complet à 100 % de 62,36 ms en médiane et un rafraîchissement dynamique à 23,99 ms au p95, avec zéro repeint au repos ; il ne remplace pas GC-01 macOS ni une recette physique. [Mesures](da05-preuves/proposition-decor-b/).

## Étude C — textures et faisceaux de câbles

À la demande du propriétaire, une étude a exploré des câbles tressés cyan, cuivre et violet et une pièce de titane usinée. Une texture transparente originale a été produite et affichée dans une version de test JUCE du véritable éditeur. Les textures et le code d'étude restent hors production.

La capture à taille réelle montre une limite importante : sans déplacer de commande, l'espace disponible dans la barre et aux flancs du CORE est très restreint. Réduite à une vingtaine de pixels, la pièce perd sa finesse et ressemble à un autocollant. **Cette implantation n'est pas considérée comme une proposition finale satisfaisante.** [Capture de l'essai](da05-preuves/proposition-decor-c/ESSAI-ECHELLE-REELLE.png) · [Capture compacte](da05-preuves/proposition-decor-c/ESSAI-COMPACT.png) · [Matériau d'étude](../../tools/da05/DecorCTexture.png).

L'étude conserve 120 entrées de géométrie identiques, aucune différence sur les 103 zones fonctionnelles testées à 2×, et les 10 tests R2-T réussissent. Elle n'a pas été qualifiée en performance sur macOS : le placement cherche les zones libres lors du dessin, ce qui doit être optimisé et mesuré avant toute intégration. Le produit reste inchangé. Le propriétaire devra arbitrer l'espace décoratif supplémentaire si le niveau de détail souhaité ne peut être rendu lisiblement dans les surfaces disponibles.

# Bibliothèque de presets — CYBERNETIC DAY

Le propriétaire valide le 9 décembre 2026 la proposition inspirée de la navigation de Massive X : « Oui c est un bon début je valide, on modifiera après si besoin ».

Référence visuelle : [maquette validée](bibliotheque-presets/MAQUETTE-VALIDEE.png). Le panneau reprend la céramique, les cadres de titane, le verre fumé et les illustrations vectorielles de collection. La maquette ne constitue pas une capture du produit ; les captures de validation native sont identifiées séparément.

## Parcours

PRESETS ouvre et ferme la bibliothèque sous la barre globale, sans nouvel onglet. Le panneau couvre les vues de synthèse et l'Inspector, conserve la page et sa position de défilement, et laisse PANIC accessible. Fermer la bibliothèque restitue la vue précédente. Choisir un espace ou SAVE ferme le panneau et poursuit la navigation demandée.

- À gauche : Tous, Favoris, Récents, Usine, Mes presets ; collections réellement présentes et filtres par tags.
- Au centre : recherche, tri, liste de presets et favoris. Les filtres se combinent ; un résultat vide permet de les effacer.
- À droite : fiche du preset sélectionné, illustration de collection, origine, tags, description lorsqu'elle existe et action Charger.
- Un clic sélectionne. Double-clic, Entrée ou Charger déclenche le chargement existant avec Undo. Les flèches parcourent ; Échap ferme, y compris depuis la recherche.
- Le preset sélectionné et le son effectivement chargé sont distincts. Le favori de la liste et celui de la fiche représentent le même état.

La bibliothèque montre le contenu réel : les sept presets usine et les fichiers utilisateur présents. Aucune collection fictive ni préécoute audio indépendante n'est ajoutée. Les réglages de synthèse ne changent pas lors d'une recherche, d'un filtrage, d'une sélection ou d'un ajout aux favoris.

## Métadonnées et import

Les favoris usine et utilisateur ainsi que l'ordre des sons récemment chargés sont persistants. Le format historique des tags utilisateur reste lisible. Les collections et descriptions restent des métadonnées de navigation, distinctes de l'état sonore. L'identité du fichier différencie deux presets portant le même nom.

Importer accepte plusieurs fichiers `.sdpreset`, les valide et les ajoute sans les charger. Les collisions de nom ne remplacent pas les fichiers existants. Les tags d'un manifeste `library.txt` adjacent sont repris lorsqu'ils correspondent au fichier importé, notamment pour la banque PERC01 existante.

Les favoris, collections et l'historique ne sont pas écrits sur le fil audio. Les textures et illustrations sont fixes ; l'affichage du son chargé ne nécessite pas de parcourir les fichiers à chaque rafraîchissement de l'éditeur.

La lecture bornée accepte jusqu'à 64 Mio : cette borne couvre les six captures D2 et la banque intégrée maximales permises par le codec, avec une marge de métadonnées. Un preset avec capture de plus de 8 Mo est vérifié à l'import et à la relecture. Le codec et les algorithmes audio restent inchangés.

## Vérification

Banc cœur ciblé : `SBD_ONLY=presetbrowser`. Banc natif de l'éditeur : `SBD_PRESET_BROWSER_TEST=<dossier>` avec `subdestruckt_wrapper_tests`. La validation porte sur la séparation sélection/chargement, l'Undo, la persistance, les imports, la navigation clavier et les dispositions à 1440 × 900 et 960 × 640.

Compilation Release GCC 14.2/JUCE 9.0.6 réussie. **345 contrôles, aucun échec**, tous les processus terminés avec le code 0 :

- 71 contrôles du stockage et de l'import (`presetbrowser`).
- 129 contrôles du véritable éditeur, avec événements clavier transmis par la fenêtre native.
- 9 contrôles existants d'état, de bibliothèque, de Random, d'Undo, d'Evolve et de tables intégrées (`state2`).
- 136 contrôles de régression des potards OFF verrouillés.

À 1440 × 900, les sept presets sont visibles ensemble. À 960 × 640, les tags passent sous les noms ; le défilement reste local à la liste et aux colonnes, avec l'action Charger et PANIC toujours accessibles. Les différences de contenu avec la maquette proviennent des véritables tags et de l'état de tri/favoris utilisé dans le banc.

- [Capture native à 1440 × 900](bibliotheque-presets/validation-linux/presets-library-1440x900.png)
- [Capture native à 960 × 640](bibliotheque-presets/validation-linux/presets-library-960x640.png)
- [Recherche sans résultat](bibliotheque-presets/validation-linux/presets-empty-results-1440x900.png)
- [Preset importé](bibliotheque-presets/validation-linux/presets-user-import-1440x900.png)
- Journaux : [stockage/import](bibliotheque-presets/validation-linux/core-tests.log), [interface](bibliotheque-presets/validation-linux/ui-tests.log), [état existant](bibliotheque-presets/validation-linux/state-regression.log), [potards OFF](bibliotheque-presets/validation-linux/off-regression.log).

Ces résultats qualifient les contrôles ciblés sous Linux. L'installation et pluginval sur le Mac Studio restent exécutés par le chemin d'essai local ; aucune validation macOS de cette révision n'est déduite des mesures Linux.

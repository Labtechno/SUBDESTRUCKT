# Random contextuel et catalogue 30 — validation Linux

8 décembre 2026. Compilation Release GCC 14.2, JUCE 9.0.6, éditeur réel sous Xvfb. Les empreintes des fichiers concernés sont dans `source-sha256.txt` ; les journaux sont conservés à côté de ce document.

| Vérification | Résultat |
|---|---|
| Dépendances et opérations contextuelles, ST-RND-06/07 | 220 contrôles, 0 échec |
| Catalogue, données, axes X/Y, anciens contenus et codec, WT-CAT-01…05 | 101 contrôles, 0 échec |
| Opérations créatives historiques, ST-RND-01…05, Undo, Evolve, presets et assets | 9 critères, tous PASS |
| Option Random dans l'éditeur réel, protections, liens, Undo/Redo et disposition 1440 × 900 | 28 contrôles, 0 échec |
| Parcours UI, dont les deux sélecteurs de banques et leur annulation | 163 contrôles, 0 échec |
| Aides générées | 932 références et 49 lignes conformes aux sources |

Les tests de catalogue comparent les sept banques anciennes, échantillon par échantillon et sur tous les niveaux de lecture, à leurs générateurs précédents. Les 23 nouveautés comportent chacune 8 × 4 formes. Chaque parcours X et Y change les amplitudes harmoniques normalisées au-delà du seuil de 0,1 ; les minima mesurés sont 0,1446 et 0,1246.

L'aperçu audio est produit par `tools/manual-audio/render_factory_catalog.cpp`, avec le moteur réel à 48 kHz, une note MIDI 45, le moteur WT seul et sans effets ajoutés. Chaque banque est parcourue en X puis en Y pendant trois secondes ; un silence de 250 ms sépare les banques. Le rendu ne déclenche aucune garde numérique ni limitation de sortie. `audio-catalogue.tsv` contient l'ordre, les repères temporels et les crêtes. L'archive audio reste un livrable de session et n'est pas ajoutée au dépôt.

Les contrôles contextuels sont des analyses de dépendances, pas un jugement de différence perceptible. Les suiveurs sont considérés potentiellement non nuls sur une note. Le catalogue ne change pas le traitement Z et ne remplace pas la demande distincte d'expressivité de cette section.

Cette validation porte sur les changements ci-dessus. Elle ne constitue pas une qualification complète de toutes les suites historiques ni un essai de cette version sur le Mac physique ou dans Reason. Le workflow macOS inclut désormais le test de l'interface Random ; son exécution sur GitHub reste distincte de ces résultats Linux.

Commandes ciblées : `SBD_ONLY=randomcontext`, `SBD_ONLY=factorycatalog` et `SBD_ONLY=state2` avec `subdestruckt_core_tests`, puis `SBD_RANDOM_TOOLS_TEST=<dossier>` et `SBD_DAY_WORKFLOW_TEST=<dossier>` avec `subdestruckt_wrapper_tests`.

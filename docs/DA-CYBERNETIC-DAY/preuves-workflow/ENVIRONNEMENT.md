# Preuves locales du 7 décembre 2026

Base Git : `599e5c7e440df368bbcce0239375a83009cf72e1` ; sources de la révision qui contient ce dossier.
Linux x86_64, compilation Release, JUCE 9.0.6. Éditeur JUCE réel, rendu logiciel.
Captures : banc `SBD_DAY_WORKFLOW_TEST`, fenêtre 1440 × 1000 ; également testé à 960 × 760 et à 150 % avec Inspector. Xvfb 1920 × 1200, 24 bits, démarré dans le même processus de contrôle que le banc. BANK LAB est testé avec cette même méthode de fenêtre native.

La suite RPG utilise un pair de fenêtre simulé : tentative Linux avec Xvfb interrompue par `BadWindow`, tentative sans DISPLAY interrompue par un signal 11. Aucun verdict de réussite pour cette suite. Les contrôles de gestes/Undo réalisés par le nouveau banc sont distincts et ne remplacent pas toute la suite historique.

Les journaux conservent les échecs. Les images sont des captures de composants du produit, sans retouche. Le compteur « 2 échecs » de BANK LAB correspond au même critère BL-COST-01 compté comme assertion et comme résultat, pas à deux fonctions distinctes.

Aucun binaire macOS livré ou installé par cette vérification.

Archivage texte : espaces de fin de ligne retirés des journaux ; résultats et valeurs conservés.

# Preuves de la reprise de fidélité — 7 décembre 2026

Sources du produit et du banc de captures : `658ad306d9f7e65749045ca736bea26f3d856faa`. Révision antérieure : `47c10f3`.
Linux x86_64, GCC 14.2.0, compilation Release, JUCE 9.0.6 (`654bdbc7a9db0dae90849b44abe91f339e9f0768`).
Éditeur JUCE réel, rendu logiciel, fenêtre native Xvfb 1920 × 1200, 24 bits. Le serveur graphique et les bancs sont exécutés dans le même shell.

## Reproduction

Compiler la cible `subdestruckt_wrapper_tests` avec les dépendances JUCE/Linux du projet, puis lancer le binaire Release avec un DISPLAY X11 actif :

```sh
SBD_DAY_WORKFLOW_TEST=/tmp/captures-reprise ./subdestruckt_wrapper_tests
SBD_S7_FIX=F03a,F03b,O3 ./subdestruckt_wrapper_tests
SBD_R2R_TESTS=1 ./subdestruckt_wrapper_tests
```

Les journaux `workflow.log`, `networks.log`, `bank-lab.log` et `build.log` conservent les résultats. Les contrôles réseaux et BANK LAB ont précédé les dernières retouches de titre, de hauteur de l'éditeur avancé MATRIX et de couleur de texte indicatif des listes ; le banc workflow et les captures portent sur toutes les sources finales. Aucun seuil ni fichier d'exceptions n'a été changé.

## Images

22 captures principales : onze pages à 1536 × 1024 et à 1440 × 1000. Le banc couvre aussi 960 × 760 et 150 % avec Inspector. Les quatre images supplémentaires montrent les réseaux denses et des états contextuels.

PROCESS emploie les types de modules et l'ordre PRE/POST de la référence. Les deux réseaux ENGINEERING ont une connexion sélectionnée. MATRIX montre huit routes avec son panneau avancé ouvert ; les 64 routes sont testées séparément. Les données illustratives des maquettes ne sont pas injectées comme télémétrie réelle.

Les PNG sont des captures directes, sans retouche. Le banc tronque explicitement les fichiers avant écriture pour empêcher la concaténation de plusieurs PNG lors d'une nouvelle exécution. La fin de chaque fichier a été vérifiée au marqueur IEND. `manifest.json` donne les SHA-256 des 22 captures principales.

Le wrapper local affiche `0.5.0-b0 · commit unknown`, car la configuration du banc n'injecte pas de numéro de livraison. L'identité des sources est celle donnée en tête de ce document. Il ne s'agit pas d'un paquet macOS.

Aucune installation ni qualification Reason/Mac Studio n'est déclarée. Le résultat BANK LAB est 10 critères PASS sur 11 ; le seul critère de coût échoue et est compté comme assertion et comme résultat. La suite historique FC de l'ancien onglet ENGINEERING → MODULATION reste non qualifiée.

Les journaux `initial-networks.log` et `initial-bank-lab.log` conservent les premiers passages : navigation ancienne, coordonnées de dessin anciennes et contrôles FC de la page supprimée. Les verdicts actuels sont ceux des fichiers sans préfixe `initial-`.

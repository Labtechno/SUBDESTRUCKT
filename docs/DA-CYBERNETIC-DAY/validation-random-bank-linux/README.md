# Changement de banque dans Randomize — validation Linux

8 décembre 2026. Compilation Release GCC 14.2, JUCE 9.0.6 ; tests de l'éditeur réel sous Xvfb. La demande impose de conserver le Random contextuel récemment livré.

| Vérification | Résultat |
|---|---|
| Changement de banque, ST-RND-08/09 | 1 326 contrôles, 0 échec ; 30 banques atteintes en 145 seeds |
| Dépendances contextuelles précédentes, ST-RND-06/07 | 220 contrôles, 0 échec |
| Random historique, protections, Undo/Evolve, presets et assets, groupe state2 | 9 critères, tous PASS |
| Interface Random réelle | 37 contrôles, 0 échec |
| Parcours UI et dispositions | 163 contrôles, 0 échec |
| Aides générées | 933 références et 49 lignes conformes |

Les quatre états complets produits avec l'option désactivée sont comparés aux mêmes tirages compilés depuis les sources précédentes : **107 891 octets identiques**, y compris les paramètres, les rapports de changements et les compteurs RNG. Voir `comparison-off.txt`. Cette comparaison est réalisée sur une même plateforme ; aucun hash de flottants Linux n'est imposé aux tests macOS.

Les tests vérifient que le choix se fait parmi les banques usine en excluant la banque courante, puis que le contexte utilise la nouvelle banque : Saw conserve X/Y, une banque à une rangée conserve Y, une grille permet les deux axes. Les paramètres verrouillés, familles exclues, délais et liaisons protégés restent intacts. Le passage depuis une banque utilisateur intégrée, le codec, Undo et Redo sont vérifiés.

L'option est désactivée par défaut. Elle agit exclusivement dans Randomize avec la famille Wavetable sélectionnée et une intensité non nulle. Mutate et Evolve conservent exactement leurs résultats et compteurs, même si la case est cochée.

Les journaux et les empreintes des sources sont conservés dans ce dossier. Ces contrôles ciblés ne constituent pas une qualification complète de toutes les suites historiques ni un essai sur le Mac physique ou dans Reason.

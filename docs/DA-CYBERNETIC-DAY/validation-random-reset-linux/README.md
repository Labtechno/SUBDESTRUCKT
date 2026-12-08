# Randomize : inactifs au défaut — validation Linux

8 décembre 2026. Nouvelle règle validée : après Randomize contextuel, les réglages éligibles sans rôle dans le patch final reviennent au défaut du registre. Mutate et Evolve conservent les valeurs inactives. Les verrous, familles exclues, délais protégés et autorisations de liaisons restent prioritaires.

Compilation Release GCC 14.2, JUCE 9.0.6 ; éditeur réel sous Xvfb.

| Vérification | Résultat |
|---|---|
| Nouvelle règle, ST-RND-10/11 | 114 contrôles, 0 échec |
| Dépendances contextuelles, ST-RND-06/07 | 220 contrôles, 0 échec |
| Banques et transactions, ST-RND-08/09 | 1 326 contrôles, 0 échec |
| Random historique, protections, Undo/Evolve, presets/assets, groupe state2 | 9 critères, tous PASS |
| Interface Random réelle, résumé et disposition 1440 × 900 | 42 contrôles, 0 échec |
| Aides générées | 933 références et 49 lignes conformes |

Les nouveaux tests réalisent deux tirages successifs : filtre actif avec cutoff modifié, puis filtre OFF. Ils vérifient son retour au défaut, sa réactivation manuelle et l'annulation complète des deux tirages. Ils couvrent aussi les axes sans variation, LFO/enveloppes inutilisés, les protections, le compte des remises au défaut et l'analyse du contexte final.

Trois contrôles réellement utiles sont protégés lors du nettoyage : crossfade masquant la seule source sonore, position PRE/POST du gain d'un filtre sec, Morph spectral sur un axe constant. Le masque historique de Mutate/Evolve reste inchangé. Aucun traitement DSP n'est modifié.

Comparaison avant/après des sources sur la même plateforme : **8 états complets, 214 373 octets identiques** pour Randomize sans contexte, Mutate avec/sans contexte et Evolve Anchored/Drift. Voir `comparison-unchanged.txt` et `comparison-probe.cpp`. Cette preuve inclut les valeurs, comptes de changements et compteurs RNG ; aucun hash de flottants Linux n'est imposé à macOS.

Le compteur « inactifs réinitialisés » compte uniquement les valeurs mémorisées effectivement changées vers leur défaut, parmi les inactifs finaux éligibles. Un réglage déjà au défaut n'est pas compté à nouveau. L'intensité zéro ne réinitialise rien ; les entrées invalides sont refusées sans mutation partielle.

Ces contrôles ciblés ne constituent pas une qualification complète de toutes les suites historiques ni un essai sur le Mac physique ou dans Reason. Les journaux et empreintes des fichiers concernés sont conservés dans ce dossier. Les anciennes preuves du comportement précédent restent historiques : Randomize contextuel change volontairement dans cette révision.

# Random : paramètres utiles au patch

Demande validée le 8 décembre 2026 : éviter les tirages de paramètres qui n'ont aucun rôle dans le son, notamment le cutoff d'un filtre désactivé et les axes d'une banque sans variation correspondante.

Dans ENGINEERING → TOOLS, **Paramètres utiles uniquement** est activé par défaut. Il s'applique à Randomize, Mutate et Evolve. Selon la dernière règle validée, **Randomize remet les réglages inactifs éligibles à leur valeur par défaut**, tandis que Mutate et Evolve conservent leurs valeurs mémorisées. Le résumé affiche les valeurs effectivement réinitialisées après Randomize, ou les paramètres préservés après Mutate. Désactiver la case rétablit le tirage historique sans réinitialisation contextuelle.

L'option indépendante **Changer de table d'onde** est désactivée par défaut. Lorsqu'elle est cochée et que la famille Wavetable est sélectionnée, **Randomize** choisit d'abord une autre banque parmi les 30 banques usine, puis applique l'analyse contextuelle à cette banque. Une intensité nulle reste sans effet, y compris pour la remise au défaut. Mutate et Evolve conservent leur banque. Option de banque désactivée, aucun tirage supplémentaire pour ce choix n'est consommé ; la remise au défaut des paramètres inactifs reste applicable.

Le choix de banque et les variations de paramètres constituent une seule transaction. Undo restaure aussi la banque précédente, y compris les données intégrées d'une banque utilisateur ; Redo retrouve exactement le résultat du tirage. Les verrous de paramètres, les familles exclues, les protections de délais et l'autorisation séparée des liaisons continuent de s'appliquer. L'option choisit des références usine et n'efface aucun fichier de banque utilisateur.

## Règles

- Les familles sélectionnées, les verrous, l'intensité et les profils restent prioritaires. Les délais des cinq enveloppes restent protégés par défaut. Les liaisons demandent toujours leur propre activation explicite.
- Randomize et Mutate proposent la structure autorisée, puis analysent les commandes sans rôle dans le patch obtenu. Randomize les remet au défaut ; Mutate conserve leurs valeurs antérieures. Un filtre peut être activé si sa famille est sélectionnée ; ses commandes deviennent alors pertinentes. Si son type est verrouillé sur OFF, Randomize remet ses réglages internes éligibles au défaut, en respectant leurs propres verrous.
- La pertinence se calcule sur une note jouée et ses connexions, sans dépendre du niveau sonore à l'instant du clic. Un opérateur dont le niveau audio est nul peut rester utile pour moduler un autre opérateur audible.
- Les variations X/Y sont vérifiées dans les données de la banque. Sur une banque 1 × 1 comme Saw (b5), Randomize remet X/Y et leurs options de parcours au défaut, sauf protection ; Mutate/Evolve les conservent. Les nouvelles banques 8 × 4 rendent les deux axes disponibles.
- Les commandes de filtres et de destruction suivent le type actif et ses modes. Le gain de sortie d'un effet reste utile à mix nul quand le moteur l'applique aussi au signal sec. Les excitations et les détecteurs de modulation sont traités selon leur rôle propre.
- Les sources de modulation sont prises en compte par leurs destinations, y compris les chaînes indirectes. Les réglages de vitesse et de division des LFO suivent leur synchronisation.
- Evolve fixe la liste des commandes pertinentes au démarrage, à partir de son ancre. Il ne crée pas de structure et n'effectue aucune analyse sur le thread audio.
- Les réseaux générés recherchent des connexions utiles. Le nombre demandé est une cible : les protections et l'absence de destinations pertinentes peuvent réduire le résultat. Rebrancher conserve le réseau si les destinations disponibles ne permettent pas de conserver son nombre de liaisons.
- Le contexte est recalculé après chaque passe de remise au défaut. Une valeur déjà au défaut n'est pas comptée comme réinitialisée. Les profondeurs de liaisons restent régies par leur option séparée : le nettoyage des réglages ne leur applique pas les défauts du registre.

Exemple : un premier Randomize règle un filtre actif à 800 Hz ; le second désactive ce filtre. Son cutoff éligible revient alors au défaut du registre. Une réactivation manuelle retrouve ce défaut. Undo restaure le premier tirage complet, cutoff et compteurs compris.

## Portée

Il s'agit d'une analyse des dépendances du moteur, pas d'un seuil psychoacoustique. Elle ne promet pas que chaque différence sera spectaculaire pour toute note, tout volume et tout preset. Elle ne modifie pas les traitements INTERP, RENDER ou Z, et ne remplace pas la demande distincte d'expressivité des transformations Z.

`source/core/RandomContext.cpp` contient l'analyse. `PresetOps.cpp` l'applique hors du traitement audio. Les transactions, les compteurs déterministes et l'annulation restent gérés par le mécanisme existant ; aucun paramètre hôte ni format de preset n'est ajouté.

Le nettoyage utilise une analyse dédiée `ResetInactive`, qui protège aussi trois commandes ayant un effet réel malgré une branche apparemment inactive : le crossfade masquant la seule source sonore, la position PRE/POST d'un filtre sec mais avec gain, et un Morph spectral activant le lecteur spectral sur un axe constant. Le masque de variation précédent reste celui de Mutate/Evolve ; leur sélection et leurs tirages ne changent pas.

## Vérification

Les critères `ST-RND-06/07` couvrent les dépendances contextuelles et leur application aux opérations créatives. Les critères historiques `ST-RND-04/05` isolent explicitement le mode sans contexte pour conserver leurs assertions exhaustives sur les délais et le nombre de liaisons ; les nouveaux critères vérifient le filtrage contextuel. Les tests de l'éditeur réel couvrent la valeur par défaut, le retour au comportement historique, le résumé, Undo/Redo et la conservation des options pendant la navigation.

Les critères `ST-RND-08/09` couvrent l'option de changement de banque : 30 références atteintes, déterminisme, contexte recalculé sur la banque choisie, champs d'une banque utilisateur intégrée, codec et transaction complète. Ils vérifient aussi que l'option reste sans effet si la famille WT est exclue, si l'intensité est nulle, ou dans Mutate/Evolve.

Les critères `ST-RND-10/11` couvrent la remise au défaut, deux clics successifs, la réactivation manuelle, les protections, le compte des remises au défaut et les exceptions d'audibilité. Une comparaison avant/après séparée vérifie les états complets de Mutate, Evolve et Randomize avec contexte désactivé. Les rapports des étapes précédentes conservent leurs résultats historiques ; la réinitialisation validée ensuite change volontairement le résultat de Randomize contextuel.

# Random : paramètres utiles au patch

Demande validée le 8 décembre 2026 : éviter les tirages de paramètres qui n'ont aucun rôle dans le son, notamment le cutoff d'un filtre désactivé et les axes d'une banque sans variation correspondante.

Dans ENGINEERING → TOOLS, **Paramètres utiles uniquement** est activé par défaut. Il s'applique à Randomize, Mutate et Evolve. Le dernier tirage affiche le nombre de paramètres éligibles conservés par cette analyse. Désactiver la case rétablit le tirage historique.

## Règles

- Les familles sélectionnées, les verrous, l'intensité et les profils restent prioritaires. Les délais des cinq enveloppes restent protégés par défaut. Les liaisons demandent toujours leur propre activation explicite.
- Randomize et Mutate proposent la structure autorisée, puis conservent les valeurs des commandes sans rôle dans le patch obtenu. Un filtre peut donc être activé si sa famille est sélectionnée ; ses commandes deviennent alors pertinentes. Si son type est verrouillé sur OFF, ses réglages internes restent conservés.
- La pertinence se calcule sur une note jouée et ses connexions, sans dépendre du niveau sonore à l'instant du clic. Un opérateur dont le niveau audio est nul peut rester utile pour moduler un autre opérateur audible.
- Les variations X/Y sont vérifiées dans les données de la banque. Une banque 1 × 1 comme Saw (b5) conserve X/Y et leurs options de parcours. Les nouvelles banques 8 × 4 rendent les deux axes disponibles.
- Les commandes de filtres et de destruction suivent le type actif et ses modes. Le gain de sortie d'un effet reste utile à mix nul quand le moteur l'applique aussi au signal sec. Les excitations et les détecteurs de modulation sont traités selon leur rôle propre.
- Les sources de modulation sont prises en compte par leurs destinations, y compris les chaînes indirectes. Les réglages de vitesse et de division des LFO suivent leur synchronisation.
- Evolve fixe la liste des commandes pertinentes au démarrage, à partir de son ancre. Il ne crée pas de structure et n'effectue aucune analyse sur le thread audio.
- Les réseaux générés recherchent des connexions utiles. Le nombre demandé est une cible : les protections et l'absence de destinations pertinentes peuvent réduire le résultat. Rebrancher conserve le réseau si les destinations disponibles ne permettent pas de conserver son nombre de liaisons.

## Portée

Il s'agit d'une analyse des dépendances du moteur, pas d'un seuil psychoacoustique. Elle ne promet pas que chaque différence sera spectaculaire pour toute note, tout volume et tout preset. Elle ne modifie pas les traitements INTERP, RENDER ou Z, et ne remplace pas la demande distincte d'expressivité des transformations Z.

`source/core/RandomContext.cpp` contient l'analyse. `PresetOps.cpp` l'applique hors du traitement audio. Les transactions, les compteurs déterministes et l'annulation restent gérés par le mécanisme existant ; aucun paramètre hôte ni format de preset n'est ajouté.

## Vérification

Les critères `ST-RND-06/07` couvrent les dépendances contextuelles et leur application aux opérations créatives. Les critères historiques `ST-RND-04/05` isolent explicitement le mode sans contexte pour conserver leurs assertions exhaustives sur les délais et le nombre de liaisons ; les nouveaux critères vérifient le filtrage contextuel. Les tests de l'éditeur réel couvrent la valeur par défaut, le retour au comportement historique, le résumé, Undo/Redo et la conservation des options pendant la navigation.

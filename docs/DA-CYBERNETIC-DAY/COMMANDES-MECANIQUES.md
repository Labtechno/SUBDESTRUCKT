# SOUND DESIGN — leviers CROSS conservés, sélecteurs annulés

> **Mise à jour du 13 décembre :** la demande de remplacement des menus et toutes ses suites sont annulées. Les leviers CROSS restent conservés. Les descriptions et validations des sélecteurs ci-dessous documentent uniquement la révision historique `be4efd7`. Le résultat actuel est décrit dans [RETOUR-MENUS-2026-12-13.md](RETOUR-MENUS-2026-12-13.md).

Décision historique du propriétaire du 9 décembre 2026 : levier **C** de la planche des cinq commutateurs, remplacement des listes de choix de SOUND DESIGN par des sélecteurs à cinq positions au maximum, exclusion des banques/presets/tables d'ondes, et conservation des proportions actuelles des cadres. Réalisation autorisée par « Go je valide ».

[Planche de proposition : variante C retenue](commandes-mecaniques/COMMUTATEURS-PROPOSITION-C-RETENU.png).

## Connexions CROSS

Les quatre envois WT → opérateurs et les trente-cinq retours opérateurs/bus → WT disposent chacun d'un petit levier métallique à côté du dosage. Le voyant violet et la position haute indiquent ON. La position basse indique OFF.

- La première activation crée la route si elle n'existe pas. Les bascules suivantes conservent son identité, sa classe causale, sa profondeur et les modulations assignées.
- À OFF, le dosage reste mémorisé et le potard suit la règle existante : capuchon graphite, index fixe en bas à gauche, saisie manuelle bloquée.
- À ON, une profondeur de base nulle reste permise. Une enveloppe ou un LFO peut la faire varier ; aucun passage par zéro ne change le levier.
- Les facteurs CROSS Master, WT→FM et FM→WT, la direction et les incompatibilités de destination conservent leur rôle. Le levier reste actionnable sous un facteur nul ; une destination structurellement indisponible garde son explication.
- Le fondu de topologie existant, sur 128 échantillons hôte, coupe ou rétablit la contribution complète, après modulation de la profondeur. Le graphe conserve la réservation causale de la route OFF ; la bascule ne reclasse pas les boucles.
- Undo/Redo, sauvegarde et restauration conservent l'état du levier. Les vues réseau distinguent une route mémorisée OFF d'une route absente. La suppression explicite des réseaux reste disponible.
- Le Random et Evolve respectent les routes volontairement coupées ; leur mémoire ne consomme pas le budget des liaisons actives.

Le levier n'est pas ajouté aux niveaux de branche, aux poids de bus ni au mélange CROSS AUDIO.

## Sélecteurs — annulés le 13 décembre

Les commandes à deux choix utilisent une bascule ; celles à trois, quatre ou cinq choix utilisent un sélecteur cranté. Le nom de l'option courante reste affiché. Les identifiants et valeurs des paramètres restent identiques.

Les listes plus longues gardent toutes leurs options : familles musicales lorsque la classification est naturelle (filtres, transformations, distorsions, formes LFO), puis variantes. Chaque sélecteur conserve au maximum cinq positions. Parcourir une famille n'écrit pas de paramètre : la sélection finale applique le choix en un geste Undo. Les catalogues de destinations de la matrice disposent également d'une recherche au clavier. Les choix source/destination/courbe/via des cellules MATRIX s'éditent sur place ; Échap et la perte de focus annulent le choix en attente.

Les contrôles de banque, de preset et de table d'onde restent des listes. Les menus contextuels d'actions sur le réseau restent disponibles. PERFORMANCE et ENGINEERING conservent leurs commandes de choix actuelles.

L'exclusion des paramètres discrets des destinations de modulation est préexistante et reste appliquée par le moteur, la matrice, l'assignation et le Random de liaisons.

## Mise en page et compatibilité

Les dimensions et proportions des plaques, cartes et colonnes ne sont pas modifiées. Les nouvelles commandes occupent les cellules existantes. Les dispositions à 1440 × 900 et à petite taille sont vérifiées dans le véritable éditeur JUCE.

Les états antérieurs se chargent avec les routes existantes ON. L'écriture reste au format v6 si toutes les routes sont ON ; le format v7 n'est utilisé que lorsqu'une route OFF doit être mémorisée. Un état v7 nécessite cette version du plugin ou une version ultérieure pour être relu.

## Validation historique de be4efd7

Compilation Release GCC 14.2 / JUCE 9.0.6 réussie. **1 618 contrôles ciblés, aucun échec**, processus terminés avec code 0 :

| Banc | Contrôles |
|---|---:|
| Cœur : leviers, persistance, transitions audio Normal/High, modulation à base nulle et zéro allocation RT | 108 |
| Cœur : topologie, états v1–v6, volume FM, Random contextuel et remise à zéro | 351 |
| Éditeur : sélecteurs, familles, MATRIX en ligne, 39 leviers, Undo, cadres et captures | 836 |
| Régression disponibilité CROSS | 185 |
| Régression potards OFF verrouillés | 136 |
| Raccourcis PROCESS : 18 clics vers les neuf sélecteurs, focus sans liste, gestes et paramètres contextuels | 2 |

Le banc historique du flux PROCESS a été adapté au numéro actuel de l'onglet et au nouveau geste validé (focus direct du sélecteur, aucun popup). Les seuils de performance ne sont pas modifiés. Le banc global historique DAY-WORKFLOW n'est pas annoncé comme réussi : trois échecs étaient déjà présents sur le binaire précédent avant ces changements. Les nouveaux bancs ciblés vérifient les interactions de cette livraison.

Captures natives à 1440 × 900 :

- [WAVETABLE](commandes-mecaniques/validation-linux/1440x900-sound-design-0.png)
- [FM](commandes-mecaniques/validation-linux/1440x900-fm-mechanical-selectors.png)
- [CROSS et ses leviers](commandes-mecaniques/validation-linux/1440x900-cross-levers.png)
- [PROCESS et familles](commandes-mecaniques/validation-linux/1440x900-process-families.png)
- [MODULATION](commandes-mecaniques/validation-linux/1440x900-sound-design-4.png)
- [MATRIX, édition d'une destination sur place](commandes-mecaniques/validation-linux/1440x900-matrix-inline-destination.png)
- [CROSS à 960 × 760](commandes-mecaniques/validation-linux/960x760-cross-levers.png)

Les journaux sont conservés dans le même dossier. Cette vérification Linux ne constitue pas un essai sur le Mac physique du propriétaire ni une clôture de la qualification générale DA-05/GC-01.

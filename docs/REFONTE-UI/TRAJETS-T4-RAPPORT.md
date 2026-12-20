# TRAJETS T4 · RAPPORT POUR CLAUDE

Le contrôle de T3 ne suffisait pas à établir le comportement du VST3 dans Reason.

## Déclaration préalable du 20 décembre 2026

Le propriétaire signale sur 447d450e, avant le premier Play dans Reason, la présence d’OP1 en coulisses, FM OUTPUT plat sur note tenue, puis le retour du son après Play et Stop. L’aide corrigée est confirmée. Il demande une observation de l’hôte avant toute correction, une reproduction automatisée et la vérification dans le périmètre fermé de [TRAJETS](TRAJETS-PLAN.md). La règle des défauts du code neuf reste applicable.

- Vérifier le binaire installé, enregistrer dans une copie privée de 447d450e le premier bloc, le dessin, les blocs avec note tenue et la reprise après Play et Stop. Relever les champs de TransportInfo, leurs indicateurs de présence, la fréquence, la taille et la suite des blocs. Distinguer une valeur par défaut d’une valeur fournie. Comparer le premier point mémorisé et les PAN et LVL effectifs à la sortie du calcul. Relever la crête de FM OUTPUT indépendamment de la sortie générale, qui peut inclure WT. Seul le fil de service écrit le journal sur disque. Ne pas déduire le comportement de Reason d’un hôte de validation.
- Déclarer le nouvel essai ciblé à partir du constat réel. Exiger la reproduction sur 447d450e puis le départ sur le tracé en SYNC ON et START A avant une première position musicale utilisable. Garder la tolérance TR-MIX de 0,000001 par axe après le raccord, et contrôler le signal FM sous note et les témoins muets. Vérifier la mise en lecture, l’arrêt et la reprise. Ne retirer ni adapter aucun essai existant.
- Refaire les preuves privées, dont l’identité au bit près sans trajet face au produit installé et au § 15. Vérifier le passage Mac sur le commit mesuré, sans nouvel échec ni résultat absent. Aucune publication, aucune adoption du § 16.

## Préparation de la mesure

Le VST3 installé et l’exécutable de l’essai signé de 447d450e ont la même empreinte SHA-256 `ec6b78d4d568fb8fed1a4248fbd137676108c0f3208d092c2a24fe6fa1f7cfcd`. Le journal de transport historique ne conserve pas le PPQ, le tempo et la signature bloc par bloc. Les données de l’essai initial ne sont donc pas récupérables rétroactivement.

Une copie de mesure SBDT4Probe a été construite hors dépôt à partir d’un export de 447d450e, avec identité VST3 distincte et relevé privé dans la copie des deux fichiers PluginProcessor. Son exécutable a pour SHA-256 `7a898cc3187fb93d0bc33562765586b9fba4d18c9ebfb5d7668aaa3bd903cfec`. Le contrôle d’ouverture, de duplication et d’isolation VST3 et pluginval niveau 5 passent. Les relevés de cette validation technique sont isolés de la recette Reason.

## Conclusion après l’essai du 20 décembre

Aucun défaut démontré sur ce trajet. À la demande du propriétaire après l’essai, la suite prévue ci-dessus est close sans correction du produit, ajout de test ni nouveau passage Mac.

Sur les 6 241 blocs du dessin à Play (3 278 à 9 518), chaque position effective correspond exactement au premier point enregistré, PAN +0,024658 et LVL 0,984680. Un départ au bord extérieur donnerait bien LVL zéro et placerait la boule en coulisses. Les anciens tracés n’ont pas été enregistrés par la sonde. Cette explication est donc plausible, sans preuve de leur point de départ.

| Note tenue | LVL effectif | Crête FM OUTPUT |
|---|---:|---:|
| Avant Play, blocs 8 579 à 9 138 | 0,984680 | 0,984496 |
| Après Stop, blocs 10 611 à 11 175 | 0,227288 | 0,208059 |

La crête FM baisse de 13,5 dB. START A conserve la position atteinte à l’arrêt. Dès le bloc 1 et pendant la première note, Reason indique un arrêt valide, PPQ présent à 0, 120 BPM et 4/4 (88 200 Hz, blocs de 512). Après Stop, PPQ reste à 10,599935. Le cas d’attente ajouté en T3 pour une position absente ne s’active jamais dans cette séquence. Cette recette ne justifie donc pas cette modification pour Reason. Le cas distinct sans position reste couvert par le banc de T3.

SBDT4Probe retirée du dossier VST3 utilisateur. Les six fichiers de SUBDESTRUCKT sont identiques au relevé initial, signature vérifiée. Le journal reste privé. Aucun changement de code ni publication.

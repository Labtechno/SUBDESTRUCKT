# RAPPORT POUR CLAUDE

## A7 MATRIX · 19 décembre 2026

MATRIX passe le contrôle du Mac et résout les trois échecs historiques de synchronisation, de disposition et de coût du réseau.

[Passage 259019d7-1](../TENSOR/PASSAGES-MAC/259019d7-1/resultats.txt) sur 259019d7cd86b53f18b0ebe912efbe6f9888508b. CONFORME en 1 157 s, sans relance. 685 réussites sur 704 critères, dont 329/340 historiques de l’éditeur et 22/22 U1. Les 19 échecs restants sont antérieurs, huit dans le cœur et onze dans l’éditeur. Aucun nouveau, aucun absent. Les 22 assertions en échec du journal de l’éditeur correspondent à onze critères distincts.

- TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et verrou 3/3. PANIC-SAFE 0, 0, 1. Son stéréo et latence identiques sur 24/24. Zéro allocation ou libération sur 22 056 blocs. TEL-INV 109 lectures sur 19 fichiers, 89 lectures initiales intactes et zéro orpheline.
- MX-SYNC-01 zéro écart sur 20 lignes, 64 câbles et 192 marquages. MX-LAY-01 zéro coupe, recouvrement, sortie ou commande inaccessible sur 24 cas. MX-COST-01 zéro invalidation sur 60 rafraîchissements au repos. Réseau à 64 liaisons et échelle 2 en 0,10 ms pour une cible de 2 ms. RM-COST-01 zéro repeint des deux vues MATRIX au repos. UI04-CLIP 26 744 commandes visibles sur douze configurations, sans coupe ni chevauchement.
- P1-APPLY passe. B204-APPLY reste en échec historique, trois absences, zéro non appliquée et 17 textes hors table, à égalité avec A6. RP-TXT-01 garde l’écart de table ui.bar.presets, avec 17 commandes sans bulle contre 44 en A6.

## Ce qui a été vérifié

- La liste, la pastille et la carte SETTINGS renvoient à la même liaison. Le banc parcourt 0 à 64 liaisons, les 37 sources dans huit familles, les sept familles de destinations, les 64 liaisons vers 40 puis 64 réglages distincts. La prise commune garde la sélection quand elle convient, sinon elle rappelle la première ligne compatible. L’ajout, le doublon, le refus à la limite et les trois trajets interdits des suiveurs ont été éprouvés.
- Au clavier, le séparateur parcourt une ligne par flèche et le réseau garde au moins 180 px de haut. Les sept courbes, ON, LOCK, MODE, RATE, les quatre crans de VIA AMT et les cinq de SMOOTH sont éprouvés avec annulation. Les valeurs d’origine 17 % et 17 ms sont conservées jusqu’au geste.
- OVER TIME est une démonstration. Sur deux instances privées, la même note 57 de vélocité 100 est jouée pendant 375 blocs de 512 échantillons à 48 kHz, soit quatre secondes. La première lecture désactive la seule liaison choisie. La seconde la garde. Le test compare la première à une troisième lecture où la ligne a été retirée. Il vérifie aussi le changement de cible pendant le calcul, le retour à CURVE, TENSOR coupé, 16 liaisons Audio actives et le motif de la dix-septième avant et après filtrage. Ce tracé ne mesure pas le morceau en cours.
- CROSS_LEVER 562/562 au premier essai A7. CROSS_OFF 185/185, DAY_MOD_RINGS 81/81, DAY-WORKFLOW zéro échec. La première anomalie CROSS_LEVER d’A6 reste dans [son rapport](U1-A6-RAPPORT.md).

## Adaptations déclarées et écarts de mise au point

Voir les [déclarations avant mesure](../REMISE-EN-ORDRE-CI.md) et les [six lignes de retrait partiel](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

1. [Aides FR et EN](U1-A7-BULLES.md) pour relecture par Claude. Quatorze ajouts et deux textes modifiés. R2P, T5 et T5b contrôlent les ajouts et l’ancien corpus. Le relevé RI-TIP-01 comptait 618 visites mais en attendait encore 612. Application des §§ I et J du plan, six fois 103 dont 24 visites TENSOR. Aucune sortie de bulle.
2. La liste de 616 px garde 88 px pour VIA. La septième ligne partielle de 8 px est supprimée au profit de six lignes entières au nominal. Fond de l’écran déplacé derrière les deux touches de 106 × 29 px et l’éditeur Custom. Deux touches entièrement recouvertes avant, zéro après. Quand la première ligne FM restait sélectionnée, son rappel masquait la dernière destination au défilement. En le calant sur le bord quitté, le décompte passe de 51/52 à 52/52 dans les deux sens, sans changer les prises.
3. MX-EDIT-01 saturait dès +20 px sur une piste de 48 px. Retour aux 58 px de la planche, maintien du glisser +20 puis +40. Les recherches TENSOR utilisent une copie de la disposition pour ne plus laisser de trous dans les familles. Les lampes et couronnes ne redessinent plus le réseau pour des variations brutes sans effet visible. Le filtre MODULATED reste évalué. MX-COST-01 passe de 120 invalidations sur A6 à 60 au premier essai puis zéro. Les deux vues MATRIX rejoignent les contrôles R2-M.
4. Passage à 85 sélections SOUND DESIGN et 103 contextes dans les parcours du plan. Conservation de la séquence audio historique et des 28 visites TENSOR. RP-GEST-01, le premier glisser de +30 px depuis +30 % atteignait la butée. Départ à −30 % pour garder de la course, mêmes deux glissers, même comparaison fine. Deux écarts au premier essai, puis la seule poignée introuvable déjà relevée en A6. Après restauration, les bancs neufs attendent les trois rafraîchissements de publication. Après deux, le contexte affichait encore 3 lignes sur 17 et une annulation portait sur une opération sans changement. Les deux contrôles vérifient le contexte chargé.
5. Les libellés de la liste, des familles et de SETTINGS suivent l’inventaire et le lexique. P1-APPLY garde ses 424 occurrences, dont 240 retraits. MX-NET-01 plaçait encore les noms complets sur les câbles, avec 42 conflits au premier relevé. Application de C4 sur les 128 identités de pastille, ligne et carte, sans modifier ENGINEERING.
6. Selon le § J, remplacement du formulaire et des bascules CARTES et EDITER dans S-SAME, T2-UI, MX-TAB, RP-GEST et DAY-WORKFLOW. Vérification des sept colonnes, de la dernière ligne, des 37 choix, de la neuvième liaison, de son passage en Audio, de Custom, de l’Inspector et des annulations. La couverture U1 passe de 20 à 22 critères nommés, les 340 historiques restent obligatoires.

## Observation indépendante à transmettre

Le premier témoin de saturation ne sollicitait pas la borne attendue. Sur la copie de diagnostic, au début et à la fin de la note 57, Velocity publie 0 comme source de MATRIX, Expression publie 1 et Macro 1 vaut 0,75. Avec Velocity, WT X atteint 0,65 avec ou sans la liaison. Ce résultat porte uniquement sur la modulation observée dans cette expérience. Il ne permet pas de conclure que le volume ignore la vélocité.

Avec Expression, le calcul donne 0,65 et 1,3625 sur WT X. Le moteur borne les axes X et Y entre −8 et +8 avant la lecture de table. Le banc de saturation emploie donc Expression et WT Level, borné à 1 à cet endroit, sans modifier la comparaison ni la tolérance. Velocity reste présente dans les essais d’accès et de geste. Aucun changement de moteur ni de plugin.

## Fin des quatre pages

| Page | Commit mesuré conforme | Rapport | Aides |
|---|---|---|---|
| A4 CROSS | 3c3287b8e1ff9bd1a4dd4570d17cc19a6e8a7f95 | [A4](U1-A4-RAPPORT.md) | [CROSS](U1-A4-BULLES.md) |
| A5 PROCESS | f3c02ce1fa1757d1829cd195beb46237d24af370 | [A5](U1-A5-RAPPORT.md) | [PROCESS](U1-A5-BULLES.md) |
| A6 MODULATION | 5b2abb091d607532d2854a5eddd60050a8fb79c0 | [A6](U1-A6-RAPPORT.md) | [MODULATION](U1-A6-BULLES.md) |
| A7 MATRIX | 259019d7cd86b53f18b0ebe912efbe6f9888508b | Présent document | [MATRIX](U1-A7-BULLES.md) |

Le [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md) conserve aussi le passage A4 d03c955e, les refus A4 6f522fb2 et A5 031b89f2. Les documents A7 ne contiennent ni chemin personnel ni binaire. Les chemins locaux et sept espaces de fin de ligne ont été retirés du relevé de dépôt. L’archive brute 259019d7-1.tar.gz reste sur le Mac. SHA-256 relu et conforme au registre, 8a651e980d67c46a84e4baaa1fc3829e54060a4c7dfb282588956b13e3397c5e.

Aucun écart avec 1676f801 dans source/, plugin/ et tests/known_failures.txt. Aucune installation ni publication. Essai sur le Mac du propriétaire avec la licence déjà déclarée.

```sh
cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=259019d7cd86b53f18b0ebe912efbe6f9888508b
```

Après relecture, le propriétaire peut-il valider et publier les commits locaux A5 à A7 sur la seule branche feature/arch-g4-full-development ?

# RAPPORT POUR CLAUDE

## A5 PROCESS · 19 décembre 2026

PROCESS passe la barrière officielle du Mac, sans nouvel échec. Aucun envoi distant.

- [031b89f2-1](../TENSOR/PASSAGES-MAC/031b89f2-1/resultats.txt), 031b89f207373215b2d5ef66ff8c2aac1fc10741, REFUS en 1 163 s. T5-HELP-01 seul nouveau refus. 677 réussites sur 702, dont 324/340 anciens contrôles de l’éditeur et 20/20 U1.
- [f3c02ce1-1](../TENSOR/PASSAGES-MAC/f3c02ce1-1/resultats.txt), f3c02ce1fa1757d1829cd195beb46237d24af370, CONFORME en 1 169 s. 678 réussites sur 702, dont 324/340 anciens contrôles de l’éditeur et 20/20 U1. 24 échecs historiques au total. RG-FLOW, RI-HOLD-02, RI-HOLD-05 et TRK-G passent à présent. T5 28/28, T5b 17/17, verrou 3/3. Son et latence 24/24. Aucune allocation ou libération sur 22 056 blocs. Les arbres du produit sont identiques entre les deux passages. Seul tests/t5/Editor.cpp change dans les tests.

## Décisions et mesures

- [Aides PROCESS](U1-A5-BULLES.md) en français et anglais. 14 fiches supplémentaires et neuf fiches ARM modifiées. Dans ui/MainEditor.cpp, seule la ligne de l’Inspector a changé. Elle indique « switching ARM from OFF to ON in the editor authorizes all armed modules and Drone ».
- ARM en rotation ne donne l’autorisation qu’au relâchement sur ON après un départ sur OFF. Choix de ON et touche OFF vers ON donnent chacun une autorisation. TA-07w garde le Drone et le vrai dst.gl1.arm après restauration. Les neuf ARM sont éprouvés avec un bloc audio pendant le geste, retour sur OFF, répétition, liste sans choix, interruption, hôte, Undo, Redo et priorité de PANIC. Banc ciblé avec transport, 702 vérifications sans échec.
- SD-FOCUS, décision du 19 décembre à 10 h 07. Après activation de F1 par l’hôte, le double-clic était reçu une fois mais le retour était à 999,999694824 Hz. La conversion JUCE isolée reproduit exactement cette valeur. Le seul flt.wt.cutoff exige maintenant 1 000 Hz au registre, la position normalisée du défaut et la même position lue, 0,549002707005. La base est comparée à l’aller-retour de ce défaut à 0,000001 Hz près. Écart au nominal consigné séparément, −0,000305176 Hz. Dix cas, aucun autre changement de comparaison.

## Contrôles de PROCESS

- 24 configurations de taille, zoom et Inspector × 69 états des neuf modules. 425 identifiants dont 54 dans MORE. 100 sélecteurs, 296 positions éprouvées au clavier avec annulation. Trois chaînes et FULL CHAIN. 120 clics, 240 flèches et 24 retours par « open tab › » sans modifier le morceau ni l’historique.
- P3, PRE et POST, 12 288 points comparés au témoin stéréo après alignement des retards, seuil d’un pixel et rejet des fenêtres périmées. MO-RING-GAP-01, partie PROCESS, 316 cadrans modulables, 948 points à midi, zéro masqué et 948 prises annulées. Les mesures historiques des autres pages restent au bilan. MO-DND-01, zéro poignée Y2 et 105 dépôts contrôlés.
- P1-APPLY passe, 424 occurrences, 184 appliquées, 240 retraits antérieurs et aucune absence. B204-APPLY garde son échec historique, 3 absences, 0 non appliquée et 21 textes hors table contre 3, 0 et 26 en A4. Les trois absences sont sound.mod.env, eng.mod.curve et eng.mod.active. Les 402 variantes A5 sont retrouvées et les 31 booléens gardent zéro option moteur et les deux crans OFF puis ON.
- UI04-COV, 782/782 identifiants, 89 contextes et 1 467 états. RM-CTL-01, 331 commandes, 69 états. RM-FLOW-01, 18 clics. RM-LAY-01 et 02, 64 et 40 cas. RM-COST-01, zéro repeint au repos sur les quatre onglets PROCESS. PANIC-SAFE, 0, 0, 1. CROSS_LEVER 475/475 sans réapparition du premier défaut, CROSS_OFF 185/185, DAY_MOD_RINGS 81/81.

## Adaptations et premiers écarts conservés

Détail dans [le journal de contrôle](../REMISE-EN-ORDRE-CI.md) et [les retraits partiels](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

1. Aides. R2PTests et T5B-HELP-01 vérifient les ajouts et la restitution des octets A4. Le premier passage officiel a révélé une seconde borne dans tests/t5/Editor.cpp, ligne 609. Le contrôle s’arrêtait à 1 262 fiches. Le nouveau total exige les 14 fiches PROCESS en ordre, leurs noms et phrases dans les deux langues, avec les anciens contrôles inchangés. Reprise ciblée t5_ui, 24/24.
2. Recalage. Le pointillé des deux commandes EXC LVL et CEILING était à 1 px à l’intérieur de la bande du nom. Placement à 2 px au-dessus, déplacement de 3 px sans toucher aux prises. Les petits cadrans réutilisent le format fixe 32 px de FM.
3. Comportement rétabli. RM-CTL-01 avait manqué 435 réglages après changement de type à page cachée. SoundDesignV2.cpp rafraîchit les modules cachés à nouveau, sans ouvrir de captation. Zéro réglage manquant.
4. Préparation. Activer le filtre WT dans SD-FOCUS, viser le cadran réel dans SD-RESIZE. Dans R2D, R2G, R2I, R2M, R2O, R2P et DaWorkflow, rejoindre les cartes et FULL CHAIN. RG-MOCK retrouve le témoin de 124 px aux largeurs 1 114, 1 424 et 934 px, 18 planches, deux montages et 12 coûts. DAY_WORKFLOW cherchait les neuf étapes sur WT aux trois tailles. Les neuf cartes sont vérifiées avant FULL CHAIN, zéro échec après correction. Pour 36 prises de Y1 RELEASE et D2 SIZE, le rappel JUCE pendant Undo montrait l’arrondi intermédiaire. Vérifier la base du processeur immédiatement et le cadran après son rafraîchissement normal, égalité exacte. Les neuf contextes supplémentaires sont comptés dans Coverage, Ui04, NeuralCell, B205, B206, Wrapper et U1. Le relevé indépendant corrige l’estimation de 613 états à 571 pour PROCESS. TEL-INV, 104 lectures dans 18 fichiers, dont les points de prélèvement P3.
5. Textes. RK-FLT-01 vérifie les noms complets de PERFORMANCE et les codes de PROCESS. R2B2, B204 et le générateur contrôlent les correspondances par identifiant, famille et indice. Premier relevé de préparation, 37 absences P1 et 570 écarts d’options, puis 104 absences, 69 non appliquées et 232 hors table sur B204. Catalogue généré identique octet par octet après régénération.
6. Formes. TA-07w, B205, R2P, B204 et U1 contrôlent ARM et les sélecteurs du dessin. Les anciens critères transformés selon le plan, poignées Y2, panneau du flux et pile sous le minimum de production, restent tracés. Les deux glissements de SD-RESIZE passent, y compris le témoin isolé à 1 000 px.

Aucune modification de source/, plugin/ ni tests/known_failures.txt par rapport à 1676f801. Aucun binaire publié ni installé. Archives brutes privées du Mac, copies du registre sans chemins personnels.

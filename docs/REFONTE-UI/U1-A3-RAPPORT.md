# U1 A3 · FM · Rapport pour Claude du 19 décembre 2026

La page FM a passé le contrôle officiel du Mac au premier essai. Les trois vues restent immobiles sans note et reprennent dès le jeu.

## Verdict et commande d’essai

- Commit mesuré 270d97d05ca13343a5d025bbb94b6de8029ae407 sur feature/arch-g4-full-development. Le premier commit local contient le code, les contrôles, les documents de travail et [les bulles validées](U1-A3-BULLES.md). Le second contient uniquement le rapport, le registre et les quatre relevés.
- Passage [270d97d0-1](../TENSOR/PASSAGES-MAC/270d97d0-1/resultats.txt) CONFORME en 1 156 s, soit 19 min 16 s, le 19 décembre à 1 h 24 min 40 s, heure de Paris. Apple M4 Max, macOS 26.5.2 arm64. Aucun passage refusé ou relancé sur ce commit.
- RM-COST-01 PASS dans le wrapper complet de préparation puis sur l’export propre. Sur 60 cycles par vue, aucun repeint au repos sur les trois pages de WAVETABLE, les trois pages FM, CROSS ou PROCESS. Pendant le passage officiel, médiane et p95 des dessins à 1 440 × 900 en ms, NETWORK 2,30 et 2,56, TUNING & SOURCE 7,56 et 8,00, PLAY & MIX 4,85 et 5,05.
- U1 20/20 PASS. Interface historique 320/340 PASS. Hôte VST3 5/5, FM-INTERACTIONS 40/40, INV-01 PASS. Aucun résultat absent. L’ensemble des 702 couples identifiant et verdict des lignes RESULT est identique à A2. La barrière brute indique toujours REFUS, avec 9 échecs documentés et 19 refus individuels. Le bilan Mac compare les 28 échecs à la référence et confirme zéro nouvel échec, 8 dans le cœur et 20 dans l’interface historique.
- TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et verrou 3/3. [Mesures CPU](../TENSOR/PASSAGES-MAC/270d97d0-1/cpu.txt) isolées. T2-CPU-01 et T3-CPU-01 PASS, 32 configurations et 8 remplacements, signaux identiques. CPU-NEG-01 rejette les deux ralentissements attendus. T5B-CPU-01 PASS.
- [Registre](../TENSOR/PASSAGES-MAC/REGISTRE.md), [machine](../TENSOR/PASSAGES-MAC/270d97d0-1/machine.txt) et [empreintes](../TENSOR/PASSAGES-MAC/270d97d0-1/empreintes.txt). Archive brute locale 270d97d0-1.tar.gz, SHA-256 vérifié a6672296097e64b2d7fd03fb9c317e4d38380a203a93af364b8bf2c2171449a5. Dans la copie destinée au dépôt, retrait du chemin personnel RP-LANG-01 et masquage du préfixe temporaire ML-03w, suppression des espaces de fin de ligne. Tous les verdicts vérifiés après cette opération. L’archive reste intacte sur le Mac.
- Aucun changement de source/ ni plugin/ depuis 1676f801. Aucun changement de tests/known_failures.txt. Pas de binaire livré, de publication, d’installation, de modification de main ou de lancement de A4. L’essai du propriétaire dans Reason reste à faire.

Commande d’essai sur le Mac depuis la copie locale contenant le commit mesuré

`cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=270d97d05ca13343a5d025bbb94b6de8029ae407`

**Demande au propriétaire.** Autorisez-vous la publication des deux commits A3, code, tests, documents et relevés compris, sur le dépôt public Labtechno/SUBDESTRUCKT, uniquement sur feature/arch-g4-full-development, sans binaire ni archive brute ?

## FM WAVE au repos

Décision du 19 décembre à 1 h 18, « Figé + « jouez une note » (Recommandé) ». Dans [Fm.inc](../../ui/u1/Fm.inc), la trame visible et la hauteur qui a servi à la dessiner restent mémorisées quand la hauteur publiée revient à zéro. L’écran affiche « Play a note to see the reference sine wave. ». Avant le premier jeu, le tracé est vide. Lors du relâchement, seule la bande du message est invalidée. Une nouvelle note relance l’animation. La première fenêtre complète et stable est lue dès sa disponibilité, les captures suivantes sont espacées de 100 ms. La demande au moteur et les anneaux de données restent inchangés.

**Contrôles ciblés hors dépôt.** Sur le Mac, 314 contrôles réussis, avec l’éditeur JUCE du produit, 48 kHz, blocs de 256. Avant le premier jeu, aucune courbe et le message exact. Sur NETWORK, TUNING & SOURCE et PLAY & MIX, gel vérifié en WAVE, HARMONICS et 3D. Sur les neuf combinaisons, zéro différence des pixels du tracé au relâchement et zéro demande de repeint du tracé. À la nouvelle note, changement visible. Vue suivante et hauteur suivante également contrôlées. L’absence de nouveaux blocs retire la courbe, affiche le tiret et rend l’indisponibilité explicite dans l’aide. Zéro repeint supplémentaire tant que le signal reste indisponible. Retour des courbes à la reprise.

- Amorçage sur note tenue, aucun dessin à 256 échantillons, premier dessin à 512, aucun à 768 ou 1 024 avant le délai, nouveau dessin après 110 ms. Les compteurs de WT et FM coïncident.
- Le seuil s’applique aux ordonnées projetées et aux hauteurs des barres. Le témoin à fenêtres contrôlées donne pour les trois modes aucun repeint à 0,40 et 0,95 px, un à 1,05, aucun à 1,80 puis un à 2,10. Les déplacements s’accumulent depuis le tracé retenu. Le premier banc du 19 décembre utilisait 224 px au lieu de 236 pour la zone du tracé. Ses six discordances de conversion ont été résolues dans le banc externe seul.
- Recalage du bandeau. Le premier essai à 224 contrôles passait. L’essai élargi à HARMONICS a montré deux différences dans la bande comparée. Elle atteignait y = 45 et les barres pouvaient commencer à 38, soit 7 px en commun. La bande occupe désormais [27, 37[, à 1 px des barres. Le tracé n’a pas bougé.
- Deux échecs de préparation de RM-COST-01 sont conservés au bilan avant la décision de 1 h 18. Chacun donnait un repeint sur TUNING & SOURCE. Le seuil d’un pixel seul ne suffisait pas. Sans note, la crête proche de 0,50 masquait des déplacements de 105,91 px du signal avant AMP. Le délai initial pouvait aussi placer la première image au milieu du comptage. Le contrôle n’a reçu aucune exception. L’objet Git de tests/wrapper/R2MTests.cpp est resté 84fd56e4e91ba85a9ccce7fb8a4e9fac252ce49a depuis la relecture.

## Contrôles historiques et U1



Échecs historiques déjà présents en A2 dans le wrapper, conservés sans modifier tests/known_failures.txt. RG-FLOW, UI04-CLIP, AUT-02, TRK-G, HUD-CTX, B204-APPLY, M1-APPLY, MICRO-COLON, ENG-TEXT, BAR-R1, RI-HOLD-02, RI-HOLD-05, MX-SYNC-01, MX-LAY-01, MX-COST-01, MO-RING-GAP-01, RP-TXT-01, RP-GEST-01, BL-COST-01 et S-COST-01. UI04-CLIP relève 45 troncatures, zéro hors parent et 26 chevauchements contre 237/0/26 en A2. MO-RING-GAP-01 relève 48 sorties, 96 noms et 88 croisements contre 88/138/90. Les deux contrôles RM-LAY passent sur 18 cas chacun. Les 56 comparaisons historiques restent dans le parcours.

U1 à part. 72 configurations FM, 90 commandes et 106 positions. Sur les deux pages migrées, 576 clics, 192 focus, 1 152 points d’aide FR/EN. U1-SON-01 passe 24/24, U1-RT-01 mesure 22 056 blocs sans allocation ni libération. UI04-DSP retrouve 153 600 valeurs identiques.

U1-COUT-01 PASS. Le réseau seul respecte 2 ms sur les huit séries, médianes de 0,532 à 1,168 ms. Pour chaque vue complète, 30 dessins par série après trois chauffes à 1 ou 64 liaisons, ×1 ou ×2, au repos ou en animation. Limite du p95 animé à 33,33 ms. Les valeurs suivantes viennent du journal officiel du wrapper.

- F1 · 8 séries · médiane maximale 7,637 ms · p95 animé maximal 7,768 ms · maximum 7,794 ms · tampon image maximal 17657600 octets · capacité minimale 130,9 Hz
- F2 · 8 séries · médiane maximale 15,712 ms · p95 animé maximal 15,972 ms · maximum 16,015 ms · tampon image maximal 17657600 octets · capacité minimale 63,6 Hz
- F3 · 8 séries · médiane maximale 10,622 ms · p95 animé maximal 11,07 ms · maximum 11,08 ms · tampon image maximal 17657600 octets · capacité minimale 94,1 Hz

## Périmètre et décisions

Branche feature/arch-g4-full-development. Reprise avec git pull --rebase --autostash, dernière base 57d967d4. Les deux conflits de journal successifs ont été résolus en conservant les décisions locales et celles de Claude. Les trois modifications A2 sont déjà publiées par le propriétaire sous 64663599, 51ff502e et 027a95eb. Les trois patch-id correspondent dans l’ordre à c336e1a2, dd25c61d et f5678455. Les six arbres mesurés sont identiques à 59f7a9c7 avant A3. Aucun renvoi de A2.

NETWORK réunit le graphe, les 16 paires, le choix de structure, le départ des boucles et la comparaison de la sortie avec le sinus. TUNING & SOURCE regroupe les hauteurs et les quatre sources. PLAY & MIX règle la scène et le caractère. Chaque vue garde son mode WAVE, HARMONICS ou 3D. F8 utilise les captures existantes, 512 échantillons frais, avec arrêt dès masquage et maintien de la demande indépendante de PERFORMANCE. La position sur scène édite LVL et PAN seulement. Les 16 gestes en partant des coulisses conservent MUTE et ENABLE et passent l’annulation.

## Contrôles demandés et antécédents

- P1-APPLY passe de 176 à 184 applications. Les 240 retraits restent absents. Total 424, aucune absence, aucune option moteur ni aucun nom ou identifiant hôte modifié sur 782. Le premier écart de 296 comparaisons venait de 8 commandes × 37 états. Chacun des huit identifiants op1 à op4, enable et mute, est exigé une fois sur la page, avec le nom exact ENABLE ou MUTE, le type Bool, zéro option moteur et les deux crans OFF puis ON. Comparaison générique ailleurs.
- B204-APPLY reste en échec historique. Sur 3 444 occurrences, 1 963 appliquées et 1 475 retirées, 3 absences, zéro non appliquée, 26 libellés hors table. A2 donnait 3 / 17 / 44 et le premier montage A3 30 / 39 / 128. Premiers cas restants sur sound.mod.env et dst.fm1.y2.curve. Les plafonds demandés sont respectés. LBL-TABLE et Z-NAMES sont vérifiés avec les anciennes correspondances et les entrées FM. Le générateur retrouve la table à l’octet près.
- Premier CROSS_LEVER en A2, 1 échec sur 456, fermeture du menu. Reproduit en A3 sur la même assertion de fermeture du menu WAVETABLE, 1 sur 480. Trois répétitions strictement inchangées à 480/480 puis 480/480 après recalage du bandeau. Le premier échec est conservé. CROSS_LEVER est un contrôle ciblé distinct du lanceur Mac. L’intermittence reste inexpliquée.
- FM-INTERACTIONS 40/40 et DAY_MOD_RINGS 81/81 au contrôle ciblé. MO-RING-GAP-01 conserve son échec historique hors pages migrées. Sur les commandes migrées, 36/36 points WAVETABLE et 171/171 FM, prises et annulations, aucun point masqué à midi. MO-POL-01 passe.

## Mesures et corrections de la page

- Scène à 1 440 × 900. Origine x de 30 à 46, centre x de 263 à 279. Casque et YOU descendus de 18 px, y à 462 et 488. Le témoin géométrique des disques passe de 126 contacts à zéro sur 3 444 configurations. Pire dégagement de −13,409 à +3,493 px. Les 8 200 centres simulés retrouvent la bonne boule.
- Les 36 petits cadrans ont un diamètre utile fixe de 32 px au lieu de 35, de zéro à trois anneaux. Hauteur libre de 6,70 à 8,20 px, bande de 8 px pour des noms de 6,9844 à 7,1859 px. Les 432 géométries et 648 prises du banc ciblé couvrent les extrêmes, midi et l’annulation. Le premier montage sans dayWorkflow a été écarté.
- Décision « Oui, 103 px fixes (Recommandé) ». Sur les quatre RATIO, 112 → 103 px pour 0 à 3 anneaux. Centre (63, 82,5), cadre 126 × 169, valeurs et espacement conservés. Marge latérale au point extrême de −4,25 à +0,25 px. Dessin et prises emploient le même rayon.
- MOD des quatre opérateurs. THROUGH-ZERO FM en gras de 122,5595 à 106,5735 px pour 108 disponibles, corps de 11,5 à 10. NETWORK, bas du bandeau TO THE MIX de 848 à 835 pour une limite à 837. Le niveau d’OP1 finit à 798 au lieu de 805, l’étiquette de boucle commence à 799.
- Coût du réseau. Les huit premières médianes de 3,540 à 12,630 ms dépassaient 2 ms. Le cadre seul prenait 3,040 et 11,431 ms. Réemploi de HudMountCache pour ce cadre fixe uniquement. Nœuds, flèches et surimpressions restent dessinés à chaque passage. À deux valeurs et deux densités, zéro pixel différent entre captures PNG comparées au même format, ainsi que sur les cadres en mémoire. La première comparaison entre PNG relu et mémoire brute donnait 23 et 26 différences dues à la conversion. Médianes ciblées après correction de 0,509 à 1,160 ms.

## Adaptations déclarées avant mesure

Les déclarations détaillées figurent dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md), sections U1 A3.

1. Aides. T5-HELP-01, T5B-HELP-01 et R2P conservent les préfixes historiques et contrôlent les 136 fiches et 51 lignes complémentaires de [U1-A3-BULLES](U1-A3-BULLES.md). 1 245 fiches, 4 980 compositions et 2 292 sondes RP-TXT avec la cible d’aperçu F002.
2. Recalages de scène, des quatre MOD et du bandeau détaillés ci-dessus. Les deux diamètres ont chacun reçu un accord distinct.
3. Visibilité. U1-VIE-01 applique F8 sur accord. Après un premier maintien indu à 1 lors du masquage de l’ancêtre, la vue libère sa demande immédiatement. La demande propre de PERFORMANCE reste indépendante.
4. Préparation. DAY_WORKFLOW vise RATIO sur TUNING & SOURCE. CROSS_LEVER ouvre NETWORK pour les menus. Le test des tiers amène la rangée dans la zone visible avant de sonder ses centres, après 15 points hors fenêtre et 6 sous l’inspecteur. Pour les points à midi, les conversions de profondeur suivent la plage réelle de chaque paramètre, après 18 points manqués et 16 prises manquées au premier parcours. Le témoin de MOD isole OP2 → OP1 en mettant l’autre entrée WT → OP1 de 0,50 à zéro. UI04-RT et DSP gardent le parcours audio A2 de 300 blocs et 28 visites de TENSOR.
5. Textes. FM-INTERACTIONS vérifie la phrase entière « Linked · zero intensity » au lieu de « nulle », avec liaison présente et commande active. Correspondance à l’inventaire. Le catalogue ajoute 50 commandes et 106 positions. Les 40 autres commandes gardent leurs noms.
6. Formes. Les huit Bool sont isolés dans P1. Les 106 positions des 33 sélecteurs FM sont exercées au clavier avec les gestes hôte, Undo et Redo. Les menus et listes historiques restent couverts.
7. Parcours du plan. 16 paires et deux vues supplémentaires portent l’interface de 42 à 44 contextes. Après les premiers échecs de dénombrement, mise à jour de UI-01w, TRK-G/MAP, NC-G, AX-01 et RI-TIP-01. UI04 et AX parcourent 1 012 états, dont 300 TENSOR. TEL-INV recense les quatre lectures supplémentaires, soit 97. R2-M étendu à FM et WAVETABLE, parcours historiques conservés ailleurs. Seuils et liste des échecs connus inchangés.


## Fichiers des deux commits

- `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv`
- `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv`
- `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv`
- `docs/DA-CYBERNETIC-DAY/DECISIONS.md`
- `docs/REFONTE-UI/U1-A3-BULLES.md`
- `docs/REFONTE-UI/U1-LABEL-ADDITIONS.csv`
- `docs/REFONTE-UI/U1-PLAN/INVENTAIRE.md`
- `docs/REMISE-EN-ORDRE-CI.md`
- `docs/REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv`
- `tests/t5/Editor.cpp`
- `tests/t5b/Editor.cpp`
- `tests/wrapper/B204Tests.cpp`
- `tests/wrapper/B205Tests.cpp`
- `tests/wrapper/B206Tests.cpp`
- `tests/wrapper/CoverageTests.cpp`
- `tests/wrapper/CrossLeverTests.h`
- `tests/wrapper/DaWorkflowTests.h`
- `tests/wrapper/FmInteractionTests.h`
- `tests/wrapper/GestureTests.cpp`
- `tests/wrapper/ModRingDayTests.h`
- `tests/wrapper/NeuralCellTests.cpp`
- `tests/wrapper/R2B2Tests.cpp`
- `tests/wrapper/R2ITests.cpp`
- `tests/wrapper/R2MTests.cpp`
- `tests/wrapper/R2OTests.cpp`
- `tests/wrapper/R2PTests.cpp`
- `tests/wrapper/U1Tests.h`
- `tests/wrapper/Ui04Tests.cpp`
- `tests/wrapper/WrapperTests.cpp`
- `tools/gen_ui_labels.py`
- `ui/Components.cpp`
- `ui/FmInteractionPanel.cpp`
- `ui/FmInteractionPanel.h`
- `ui/HelpBubbles.cpp`
- `ui/NeuralViews.cpp`
- `ui/NeuralViews.h`
- `ui/SoundDesignV2.cpp`
- `ui/r2/HelpLines.inc`
- `ui/r2/HelpTexts.inc`
- `ui/r2/Labels.inc`
- `ui/u1/Components.inc`
- `ui/u1/Fm.inc`
- `docs/REFONTE-UI/U1-A3-RAPPORT.md`
- `docs/TENSOR/PASSAGES-MAC/REGISTRE.md`
- `docs/TENSOR/PASSAGES-MAC/270d97d0-1/cpu.txt`
- `docs/TENSOR/PASSAGES-MAC/270d97d0-1/empreintes.txt`
- `docs/TENSOR/PASSAGES-MAC/270d97d0-1/machine.txt`
- `docs/TENSOR/PASSAGES-MAC/270d97d0-1/resultats.txt`

# SOUND DESIGN — organisation validée le 7 décembre 2026

> Mise en œuvre autorisée le 7 décembre (« go pour toutes les modifs »). Pour l’état du code, les captures réelles et les réserves, voir [le compte rendu d’intégration](DA-05-INTEGRATION-WORKFLOW.md). Les statuts de proposition ci-dessous sont conservés comme historique des décisions.

Le propriétaire valide WAVETABLE et FM par « ok je valide », puis CROSS et PROCESS, chacun par « je valide ». Il valide ensuite MATRIX par « je valide ». Ces images générées sont des **maquettes d’organisation**, non des captures du produit ni une validation technique. Leur inventaire est fondé sur `ui/SoundDesignV2.cpp::buildEngines`, `buildCross`, `buildProcess`, les paramètres contextuels de `ui/SoundDesignView.cpp` et les relations décrites dans `ui/r2/HelpTexts.inc` et `ui/FlowReader.cpp`.

## Navigation

Remplacer ENGINES par **WAVETABLE** et **FM**, puis conserver CROSS, PROCESS, MODULATION, MATRIX. Le propriétaire autorise explicitement cette exception à sa consigne de limiter les onglets et la réorganisation de ces deux pages. Thor est un exemple de lisibilité du parcours, pas un modèle à reproduire ni une architecture DSP à importer.

La barre supérieure, le logo et les composants doivent reprendre la finition déjà validée du produit. Les différences de typographie, couleurs de sélection, jauge PEAK et formes de boutons des images ne constituent pas une nouvelle spécification. Préserver les identifiants, valeurs, unités, automatisations, gestes, presets et traitements sonores. Les intitulés et états exacts viennent du produit, non du texte rasterisé des images.

## WAVETABLE

![Organisation WAVETABLE validée](maquettes-sound-design/WAVETABLE-ORGANISATION-VALIDEE.png)

- À gauche : banque ; X/Y avec leurs bornes et morphings respectifs ; INTERP et RENDER.
- Au centre : Z partagé, ZA et ZB (TYPE, DEPTH, CURVE, SHAPE), ORDER, KEEP F0, GAIN CMP et affichage de l’ordre effectif actuellement placé sous les opérateurs FM.
- À droite : accord, phase et synchro ; caractère ; niveau dans le mix.
- Inventaire : **29 paramètres et un sélecteur de banque**, conservés ; l’affichage d’ordre est déplacé.
- Les trois colonnes sont des groupes de travail : elles ne prétendent pas que l’accord se produit après les transformations. L’ordre moteur spectral → phase → lecture → forme reste exact ; A/B n’agit qu’entre transformations du même domaine. Z dose les deux transformations ; LVL ne règle pas leur modulation vers FM.

## FM

![Organisation FM validée](maquettes-sound-design/FM-ORGANISATION-VALIDEE.png)

- En haut : réseau FM/CROSS en lecture, sélection de topologie, réglages communs CHAR M / FB RESET et matrice 4 × 4 source → destination.
- En dessous : quatre cartes OP1 à OP4 simultanément visibles, contrôles alignés, mêmes regroupements : accord, source, interactions, départ, niveau audible.
- Inventaire : **18 paramètres par opérateur**, 16 profondeurs matricielles, deux paramètres communs et un sélecteur de topologie. Réutiliser le réseau existant ; aucune nouvelle interaction de routage n’est créée par la maquette.
- Les opérateurs ne constituent pas une chaîne fixe. Une profondeur n’agit que si la connexion correspondante existe. LVL/PAN/MUTE affectent l’écoute sans couper la modulation ; ENABLE OFF arrête l’opérateur. Les états sans effet sont expliqués à partir du fonctionnement réel.

## CROSS

![Organisation CROSS validée](maquettes-sound-design/CROSS-ORGANISATION-VALIDEE.png)

- En haut : CROSS LVL et DIR, schéma des deux sens de modulation et action CROSS RESET. Le reset efface la mémoire des liaisons sans toucher aux réglages ni aux phases.
- À gauche : WT→FM et les quatre profondeurs WT→OP1 à WT→OP4 ; en dessous, les quatre poids OP1 W à OP4 W et BUS MODE composent le bus de modulation.
- À droite : FM→WT et une matrice **5 sources × 7 destinations**. Sources : OP1, OP2, OP3, OP4, BUS. Destinations : WT (audio), FREQ, X, Y, Z, LEVEL, CHAR. FREQ MODE est rattaché à la seule colonne FREQ ; le bus pondéré correspond à la ligne BUS.
- En bas : CROSS AUDIO, après les chaînes WT/FM et avant la chaîne globale. MODE, AMOUNT et AM DIR sont conservés. En MIX, AMOUNT et AM DIR sont sans effet. Ne pas faire dépendre ce mélange audio des commandes générales de modulation.
- Inventaire : **52 paramètres et une action CROSS RESET** : quatre paramètres directs, quatre profondeurs WT→OP, cinq paramètres du bus, 35 cellules, FREQ MODE et trois paramètres CROSS AUDIO.
- Les flèches sont explicatives, non des câbles interactifs. Le dessin final doit relier le dosage WT→FM aux quatre destinations et le bus à sa ligne sans ambiguïté. Les profondeurs ne créent pas de connexion ; elles agissent sur les liaisons existantes. Aucun paramètre ni traitement ajouté.

## PROCESS

![Organisation PROCESS validée](maquettes-sound-design/PROCESS-ORGANISATION-VALIDEE.png)

- En haut : SIGNAL FLOW représente les chaînes WT et FM en parallèle, leur réunion dans CROSS AUDIO, puis la chaîne GLOBAL, le gain et la sortie. Conserver les états et données du lecteur existant ; aucun signal ni indicateur fictif ajouté. Le clic existant sur FLT/DST ouvre le sélecteur de type du module correspondant.
- En dessous : trois colonnes WT CHAIN, FM CHAIN, GLOBAL CHAIN ; les neuf emplacements restent visibles. Chaque chaîne conserve un FILTER et deux DESTRUCT. Les blocs OFF sont compacts, avec leur sélecteur de type accessible.
- Les paramètres du type actif sont regroupés dans sa carte, avec ARM lorsqu’il existe. La sélection des paramètres repose sur `filterParamsFor` / `destructionParamsFor` ; conserver également les cas non illustrés, notamment le mode de feedback D2 et les poignées de modulation Y2.
- Le filtre est placé avant les deux DESTRUCT en PRE, après en POST, conformément au moteur et au comportement existant. L’exemple montre WT en PRE et GLOBAL en POST ; il ne crée ni réordonnancement libre ni nouveaux routages.
- À droite : OUTPUT SAFETY avec LIMITER et CEILING, puis les actions EXCITE et CAPTURE. EXCITE envoie une impulsion aux filtres configurés pour l’excitation manuelle ; CAPTURE conserve son action sur les modules D2/S2 actifs. Le gain montré dans SIGNAL FLOW reste une lecture, sans nouveau réglage ajouté ici.
- Les types illustrés sont des exemples : WT F1 MULTI / N1 FOLD / OFF ; FM OFF / D1 CRUSH / S2 SPECTRAL ; GLOBAL S1 RING/SHIFT / OFF / F3 DRIVE en POST. Ils ne constituent pas une modification du preset initial. Les unités, couleurs et états finaux restent ceux du produit.
- La légende PRE/POST devra écrire DESTRUCT 1 / DESTRUCT 2 ou DST1 / DST2 : les abréviations D1/D2 de l’image ne doivent pas être confondues avec les algorithmes D1 CRUSH et D2 GLITCH. Vérifier la lisibilité et le défilement pour les combinaisons de modules plus chargées que cet exemple.

## MODULATION — simplification approuvée, maquette proposée

Le 7 décembre, le propriétaire juge les poignées « DRAG » inutiles puisque l’assignation est accessible par clic droit, puis valide la proposition de les retirer par « je valide ».

- Retirer les poignées d’assignation par glisser-déposer des cinq enveloppes et des quatre LFO, ainsi que les petites poignées de Random, Chaos et Followers dans la page MODULATION.
- Conserver l’assignation par le menu du clic droit, les sources et les liaisons existantes. Aucun paramètre de modulation ni routage enregistré n’est supprimé.
- Conserver les gestes d’édition des courbes d’enveloppe et de LFO : la suppression vise l’assignation par poignées, pas la manipulation de la forme.
- Cette exception à la conservation des interactions est explicitement approuvée pour MODULATION. Elle ne s’étend pas automatiquement aux poignées Y2 de PROCESS ou à d’autres pages.
- Décision enregistrée pour la maquette et l’intégration ; aucun changement produit effectué dans ce commit documentaire.

Une maquette a été présentée le 7 décembre : cinq enveloppes à gauche (courbe, étapes temporelles, puis choix de comportement), quatre LFO en grille à droite, Random / Chaos / Followers en bas. Les suiveurs indiquent WT, FM et après GLOBAL, conformément aux aides du produit. LFO4 illustre OPTIONS actif, qui remplace les six commandes principales par DELAY / RISE / SMOOTH / ONE SHOT. Les sources restent indépendantes : aucune chaîne enveloppes → LFO → suiveurs n’est créée. Cette proposition complète n’a pas encore reçu de validation ; le propriétaire demande ensuite un changement du zoom des enveloppes.

### Zoom des enveloppes — fonctionnement validé

Le propriétaire refuse le zoom automatique et demande un contrôle manuel pour chaque enveloppe. Cette instruction concerne AMP, WT, FM, AUX1 et AUX2, indépendamment ; elle ne vaut pas validation de toute la maquette.

- Supprimer le mode de cadrage automatique continu : modifier une durée, le sustain, une courbure ou recevoir une valeur modulée ne doit pas recadrer la vue. L’échelle choisie reste fixe, y compris à la fin d’un geste d’édition.
- Proposition de commandes à représenter dans la prochaine maquette : **− / +**, durée visible avec unité, molette sur la courbe. Chaque enveloppe conserve son propre réglage ; changer d’onglet ne le réinitialise pas. Il s’agit d’un état de vue, pas d’un paramètre sonore automatisable.
- Proposer **Tout voir** pour un cadrage ponctuel, déclenché uniquement par l’utilisateur, puis conserver ce cadrage fixe. Le double-clic sur le fond peut reprendre cette action ; il ne doit plus réactiver un suivi automatique. Préserver les gestes sur les points et les poignées de courbure.
- Prévoir une échelle initiale fixe et lisible. En SYNC, afficher les unités musicales ; hors SYNC, les secondes / millisecondes. Définir explicitement la conversion ou les échelles indépendantes lors d’un changement d’unité, sans ajustement dépendant de la forme.
- Vérification du fonctionnement actuel : `ui/ModEditors.h/.cpp`, `TimeEnvelopeEditor` possède déjà `manualWindow_` par instance et le zoom à la molette. `window()` revient à `autoWindowFor()` quand cet état vaut zéro ; `resetWindow()`, appelé au double-clic sur le fond, remet actuellement cet état à zéro. Cette réactivation doit disparaître lors de l’intégration.
- Recette future : modifier ATK/DEC/REL et les courbures sans déplacement de l’échelle ; vérifier l’indépendance des cinq vues, le retour après changement d’onglet, le cadrage ponctuel suivi d’une nouvelle édition, ainsi que SYNC et les bornes du zoom. Aucun changement de son, de preset ou d’automatisation ne doit découler du zoom.

Le propriétaire valide cette proposition par « je valide » le 7 décembre : zoom manuel indépendant pour les cinq enveloppes, commandes − / + et molette, durée visible et Tout voir ponctuel, sans retour au cadrage automatique au double-clic. Ces commandes sont donc retenues pour la prochaine révision, **non encore intégrées au produit ni dessinées dans l’image présentée**. Cette réponse porte sur la proposition de zoom qui la précède.

## MATRIX — organisation validée

![Organisation MATRIX avancée validée](maquettes-sound-design/MATRIX-AVANCEE-ORGANISATION-VALIDEE.png)

**Référence actuelle : MATRIX avancée**, validée le 7 décembre après décision de regrouper ici les fonctions d’ENGINEERING → MODULATION. La [première maquette en cartes](maquettes-sound-design/MATRIX-ORGANISATION-VALIDEE.png) reste conservée comme historique ; les compléments ci-dessous priment.

Le propriétaire apprécie les fonctionnalités actuelles et le cadre réseau, mais demande une présentation distincte de Serum. Après présentation de la maquette en cartes, il valide par « je valide » le 7 décembre.

- À gauche : cartes de liaison en deux colonnes dans l’ordre actuel de la matrice, avec défilement. Les six cartes illustrées ne constituent pas une limite : conserver la capacité de **64 liaisons**, le compteur et l’action **+ Add link**. La moindre densité par rapport au tableau a été explicitée lors de la présentation.
- Chaque carte conserve ON, SOURCE, AMOUNT signé avec zéro central, DESTINATION, MODE, CURVE, VIA et le menu **…**. Le menu garde Smooth, Audio rate, Lock (Randomize) et Remove. VIA conserve sa source et ses dosages existants ; aucune nouvelle transformation ni possibilité de routage n’est introduite.
- Conserver les interactions de `ui/MatrixPage.h/.cpp` : choix des sources/destinations, gestes et saisie numérique du dosage, modes unipolaire/bipolaire, choix de courbe, ajout et suppression, activation et navigation au clavier. Le nom de destination ouvre sa commande ; son chevron ouvre le sélecteur. Préserver les identifiants des liaisons, les transactions et Undo/Redo.
- À droite : conserver le cadre **MODULATION · NEURAL**, ses familles de sources et ses blocs de destination, ainsi que toutes les interactions existantes du réseau. La sélection d’une carte et celle d’une connexion restent liées ; le choix d’une source continue de marquer ses liaisons. Ne pas remplacer le réseau réel par une illustration statique ou par le graphe FM/CROSS.
- La miniature CURVE représente la fonction de transfert existante. Les tracés, décomptes, sélections et couleurs du réseau proviennent de la matrice publiée ; les six connexions dessinées servent uniquement d’exemple, sans modification du preset initial.
- Les marqueurs orange uniformes de l’image ne prescrivent pas une nouvelle couleur FM pour les liaisons : conserver la sémantique des couleurs de sources et la finition commune validée. Les proportions de dosage et les libellés rasterisés restent illustratifs ; utiliser les valeurs et noms réels du produit.
- Adapter les cartes et le réseau aux petites fenêtres, au zoom et à Inspector, avec toutes les commandes accessibles. Vérifier notamment navigation clavier, défilement jusqu’à la 64e liaison, sélection réciproque carte/réseau et accès aux destinations après séparation WAVETABLE/FM.

Référence de présentation approuvée ; **aucun changement produit effectué par cet enregistrement**.

### Regroupement de la modulation avancée — validé

Le propriétaire approuve la suppression de l’onglet MODULATION d’ENGINEERING après transfert de ses fonctions, puis valide la nouvelle maquette MATRIX par « je valide ». SOUND DESIGN → MODULATION reste la page des sources (enveloppes, LFO, etc.). MATRIX devient le lieu commun de leurs assignations et de leur édition avancée ; aucune matrice supplémentaire n’est créée.

- Conserver les cartes et le réseau à droite. Sous les cartes, ajouter un **éditeur avancé repliable**, associé à l’identifiant de la liaison sélectionnée. Carte, graphe et éditeur partagent la sélection. Replier cet éditeur libère la hauteur pour les cartes ; les quatre cartes montrées sur six liaisons illustratives ne sont pas une limitation de capacité.
- Transférer l’éditeur de courbe personnalisée `PointCurveEditor` et le comportement de validation de `ModTool` (`ui/EngineeringView.cpp`) : modifier les points met à jour la courbe Custom de la même liaison, avec ses transactions existantes. Le graphe représente une fonction de transfert entrée/sortie, pas une enveloppe temporelle. Aucun bouton APPLY ni duplication d’état n’est introduit.
- Présenter RATE (Control/Audio), SMOOTH, LOCK (protection Randomize/Mutate), état de la liaison et REMOVE à côté de la courbe. Conserver MODE, VIA et son dosage ainsi que les commandes déjà décrites sur les cartes. L’état ACTIVE est une lecture ; ON reste la commande d’activation.
- Conserver une vue **TABLE**, la recherche source/destination et les filtres ALL / ACTIVE / INACTIVE / MODULATED. Ce sont des modes locaux de MATRIX, pas de nouveaux onglets principaux. Préserver les causes d’inactivité, compteurs, raccourcis clavier et accès Inspector.
- Lors du transfert de l’ajout de liaison, conserver les fonctions de sélection de source/destination, destination depuis l’Inspector, profondeur et cadence ; elles restent accessibles via **+ Add link**, même si le formulaire n’est pas ouvert dans la maquette.
- Ne supprimer l’ancien onglet qu’après vérification de la couverture fonctionnelle : ajout/retrait, absence de doublons, 64 liaisons, activation, dosage signé, modes, courbes prédéfinies/personnalisées, VIA, cadence, lissage, verrous, recherche, filtres, sélection et navigation réseau, Undo/Redo et persistance. Rediriger les anciennes adresses d’outil et les raccourcis vers MATRIX sans modifier les données sonores.
- Corriger à la réalisation les écarts de l’image générée : la miniature Custom doit correspondre exactement aux points du grand éditeur ; les autres miniatures reflètent leurs courbes réelles. Les chevrons, valeurs, couleurs et légendes doivent venir des composants du produit.

La nouvelle maquette est validée comme organisation ; le regroupement et la suppression de l’ancien onglet ne sont **pas encore implémentés**. Voir aussi [ENGINEERING — organisation](ENGINEERING-ORGANISATION.md).

### Dézoom automatique du réseau NEURAL — demande du propriétaire

Le 7 décembre, après validation de MATRIX avancée, le propriétaire demande un dézoom automatique lorsque de nombreuses liaisons dépasseraient le cadre **MODULATION · NEURAL**. Cette instruction complète la maquette validée et concerne uniquement la vue réseau de MATRIX ; les cinq enveloppes gardent leur zoom manuel indépendant.

- Ajuster automatiquement l’échelle du contenu du graphe lorsqu’il dépasserait la surface intérieure disponible, avec une marge pour les nœuds, libellés, courbes de liaison et annotations. Le cadre, son titre, les cartes et leurs commandes conservent leur taille.
- Déclencher l’ajustement sur un changement structurel du graphe ou de l’espace disponible (ajout/chargement de liaisons, développement d’une destination, redimensionnement, Inspector). Le nombre de liaisons seul ne doit pas provoquer un dézoom si le contenu tient déjà dans le cadre.
- Stabiliser l’échelle pendant les gestes d’édition et les animations de modulation ; ne pas recadrer à chaque bloc de télémétrie. Un retrait de liaison ne doit pas entraîner un va-et-vient de zoom. Ces règles de stabilité sont des précisions de réalisation de la demande, pas une nouvelle commande sonore.
- Conserver la sélection et adapter les zones de clic à la transformation du graphe. Aucune liaison ne doit être supprimée ou masquée par cet ajustement. Les cartes, la vue TABLE et l’éditeur avancé restent disponibles pour lire et éditer précisément un réseau dense.
- Recette future : réseau clairsemé inchangé, réseau chargé jusqu’à 64 liaisons, destinations développées, petite fenêtre et Inspector ouvert, sélection et édition après dézoom. Vérifier les bornes dessinées et la lisibilité ; ne pas promettre que 64 liaisons simultanées seront toutes également faciles à lire.

Demande enregistrée pour l’intégration ; comportement non encore implémenté.

## Portée et suite

Les cinq organisations WAVETABLE, FM, CROSS, PROCESS et MATRIX sont validées comme références de réalisation. Cette validation ne clôt ni DA-05 ni les réserves ROB-ASYNC/GC-01 et ne vaut pas preuve de bon fonctionnement d’écrans encore non intégrés. Vérifier les tailles, zooms et le mode Inspector lors de la réalisation : le repli adaptatif doit conserver toutes les commandes accessibles. La maquette globale MODULATION reste proposée ; le retrait des poignées DRAG et le fonctionnement du zoom manuel indépendant sont validés séparément.

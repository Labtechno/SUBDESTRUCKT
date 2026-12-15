# TENSOR · T5 · Plan de réalisation de l’onglet

**15 décembre 2026 · Phase 1 · Document pour relecture**

Branche `feature/arch-g4-full-development` · examen de `d0511588` puis décision complémentaire de `e90fdb74` après synchronisation · [consigne T5](CONSIGNE-CODEX-T5.md) · [cadrage R1–R10](CADRAGE-2026-12-14.md) · [maquette V1](T4-MAQUETTE/T4-MAQUETTE-V1.png) et [légende](T4-MAQUETTE/T4-MAQUETTE.md).

## 1. Résumé pour le propriétaire

1. TENSOR sera le quatrième onglet. Il reprendra les huit zones de la maquette validée, jusque dans la fenêtre de 960 × 640.
2. Les indicateurs suivront les vrais pas du séquenceur. Un tiret signalera une mesure absente.
3. Chaque geste accepté s’annulera en une fois dans l’historique commun. La séquence restera dans le morceau et le son dans le preset.
4. DIAG EXPORT enregistrera sur votre Mac un fichier texte choisi par vous. Il ne contiendra ni notes ni données personnelles.
5. Je prévois sept envois après accord, environ 14 à 20 heures avec les vérifications. Cette phase livre uniquement le plan.

**Périmètre proposé.** 22 fichiers dans `ui/` dont 8 nouveaux, 2 dans `plugin/`, 4 dans `source/engine/`. Adaptation de 60 critères existants dans 20 unités du banc d’interface, ajout de 28 critères de portée `t5`. Les nombres désignent des fichiers distincts pour le produit et des identifiants distincts pour les critères. Les listes sont fermées. Les tableaux de tests définissent les exigences avant mesure. Ils ne constituent pas des résultats.

Le [règlement du dépôt](../../AGENTS.md) et le [verrou, § 10](../V1-DSP-FINAL-LOCK.md) restent en vigueur. Aucune mise en œuvre avant relecture de Claude et accord explicite du propriétaire couvrant aussi les six fichiers du § 2. Toute extension, tout retrait de critère ou tout indicateur sans source réelle impose un arrêt et une décision avant de poursuivre. Pas de modification de la banque, du format du morceau, du registre, du traitement musical, de l’installateur ou des autres espaces hors barre et intégrations communes décrites. Essais de Reason et des entrées CV réservés à T6.

## 2. Projet d’amendement du verrou et accès du processeur

Base de comparaison `1d6adf528385448c17c3fa8f3824dd73abd5c7ce`, arbre `source/` **`967723e8b89662f1e941f36dead02194f87e5777`**. Le [rapport T3](T3-RAPPORT.md) décrit les accès déjà livrés. Les 17 fichiers de `source/tensor/`, `source/dsp/`, `source/core/`, `Engine.h`, les formats, les droits d’automatisation et le calcul des sorties restent intacts. Le moteur de référence reste celui de BETA-05, commit `54d678654c256d96c20e219af7e7997e40a35c28`. Aucune copie de la façade du Rack ou de son SDK.

Dans les tableaux, CLOCK désigne T5-CLOCK-01, et de même pour chaque nom court du § 8.

| Repère et fichier | Fonctions et changement limitatif | Nécessité | Preuve |
|---|---|---|---|
| S01 · `source/engine/TensorBridge.h` | Décrire dans Context les données d’observation de taille fixe du § 3. Accès en lecture au contexte actif, au repère connu, à l’autorisation, au lot, aux visites et à leur validité, réservés à la publication par le moteur. | Le séquenceur conserve la dernière observation de chaque piste. L’écran a besoin de deux passages par pas. | CLOCK, OBS, RT |
| S02 · `source/engine/TensorBridge.cpp` | Context::prepare, beginBlock, renderBatch et release. Marquer ruptures et validité, relever les valeurs natives après render et le masque effectif à chaque nouvelle visite. Deux historiques séparés en direct et hors ligne. | Plusieurs visites peuvent séparer deux lectures de l’écran. La valeur LINEAR peut aussi évoluer entre deux visites. | CLOCK, OBS, RT, R1 |
| S03 · `source/engine/Telemetry.h` | Ajouter à Telemetry une publication TENSOR bornée, initialement indisponible, et une lecture cohérente hors audio. Garder les champs existants, dont tensorBipolarMask. | Éviter la lecture concurrente du séquenceur et le mélange de deux lots. | RT, OBS, LIVE |
| S04 · `source/engine/Engine.cpp` | Dans prepare invalider la publication lors d’une vraie préparation ou d’un format non pris en charge. À la fin de processChunk et dans publishTelemetry, publier la dernière trame admissible à côté des informations T3. Isoler l’export et le fournisseur témoin tensorInput_. | Les chemins avec et sans fronts de note doivent tous deux alimenter l’écran. Aucune activation par l’interface. | CLOCK, RT, R1, LIVE |
| P01 · `plugin/PluginProcessor.h` | Sur TensorEdit, rendre lisibles hors audio la révision et la projection TENSOR capturée, en lecture seule et sans référence interne au processeur. Déclarer des surcharges de setTensorParameter, setTensorSeed, setTensorComposition et copyTensor recevant l’édition de départ. Conserver les signatures T3. | Un réglage continu ou une liste ouverte peut chevaucher une restauration. La projection fournit aussi le suivi, les versions et les données de DIAG sans copier les captures sonores. | TX, MICRO, DIAG |
| P02 · `plugin/PluginProcessor.cpp` | Conserver les entrées immédiates. Pour copyTensor avec capture, vérifier origine, révision et cible sous le verrou de contrôle puis appeler copyTensorMemory sur la mémoire figée, sans toucher à l’historique. Faire déléguer les trois autres entrées instantanées à leurs surcharges avec beginTensorEdit. Pour les trois réglages différés, partir de la capture fournie et réutiliser applyTensorChange et finishTensorChange. Vérifier propriétaire de la capture, révision, validité et valeurs ciblées, y compris les deux mots de graine. Conserver la publication T3 et les notifications JUCE hors du verrou de contrôle. | Aujourd’hui ces trois méthodes prennent un nouveau départ à l’appel. Un relâchement tardif pourrait réécrire un nouveau projet, même identique. La copie actuelle relit EDIT à l’exécution du menu. Un contrôle JUCE direct contournerait l’historique TENSOR. | TX, BIND, MICRO, UNDO, ISOL, COPY |

Les deux changements du processeur servent aux gestes différés et à la projection documentaire. La télémétrie seule passe déjà par `p.telemetry()`. Les actions immédiates et les méthodes editTensor, composeTensor, pasteTensor, copyTensor, selectTensorMemory, setTensorFollow et requestTensor… gardent leur fonctionnement. Aucun nouveau paramètre, rappel audio ou deuxième historique.

**Clôture du verrou envisagée.** En phase 2 seulement, rapport distinct `docs/TENSOR/T5-RAPPORT.md` avec le diff complet par fonction S01–S04 et P01–P02, empreintes, grandeurs mesurées, essais négatifs et limites. Comparer à chaque envoi le périmètre cumulé à la base ci-dessus. Toute différence hors liste bloque la suite. La référence et les documents du verrou restent en place jusqu’à la décision du propriétaire relayée par Claude.

## 3. De chaque lot audio à l’écran

**Constat pour le propriétaire.** Toutes les indications ont une donnée d’origine. Une instance vierge, inactive et sans liaison peut ne traiter aucun lot TENSOR. Avant une première donnée exploitable, en suspension ou après péremption d’une mesure, le champ concerné affiche « — » et la tête disparaît. L’ouverture de l’onglet ne fait ni tourner ni réinitialiser TENSOR.

| Indication de la V1 | Origine et trajet | Règle de lecture |
|---|---|---|
| Touche demandée, PLAY, NEXT | Valeur de `tensor.pattern` par le pont JUCE pour la touche. Dans le lot accepté, Sequencer::playPattern et pendingMemory() via S01–S04, cohérents avec tensorPlaying et tensorPending de T3. | Afficher A1–B8. NEXT vaut « — » si −1. Conserver l’écart entre demande, attente et mémoire effective. Un clic ne prouve aucune prise en compte. |
| EDIT et suivi | TensorState::editFollow, editMemory, tensorEditTarget() et TensorEdit::target/read côté message. Réconcilier la génération de la trame et la révision capturée. | Montrer la cible documentaire même sans lecture. Pendant le trait, conserver la cible de départ et différer le changement de vue automatique. |
| Triangle, HOST, RUN, pause | Clock::known, autorisation, dernier Transport::playing consommé, Sequencer::localRun, running et sounding(). Même lot S01–S04. | HOST prime quand l’hôte joue, même si localRun reste armé. Pause si l’hôte joue et que le séquenceur autorisé est suspendu par RUN. RUN local seulement si l’arrêt hôte est connu et le local engagé. Triangle si lecture. Un repère hôte absent ne crée jamais un arrêt. |
| STEP et tête | Sequencer::step de 0 à 63, −1 absent, avec sounding(), mémoire et lot valides. | Numéro sur deux chiffres, plus un. Trait vertical discret au centre de la colonne dans les deux écrans seulement si EDIT = PLAY et si le pas est sur la page. Ni balayage graphique ni calcul depuis le tempo. Un silence peut avoir un pas. |
| GATE OUT | TensorBridge::output().gate après le lot, avant le partage avec le clavier. | Arrondir 100 fois le niveau natif. Un Gate réellement nul donne 0 %. Exemple 112/127 → 88 %. Ni gate commun, ni note courante, ni crête audio. CC123 peut taire la voix en laissant progresser le séquenceur. |
| STATUS et RESYNC | Sequencer::resyncState après consommation de la demande. | Idle, Pending, Applied, Unavailable donnent IDLE, PENDING, APPLIED, UNAVAILABLE. La demande envoyée au processeur ne fabrique pas un état. |
| CURVES, VALUES AT STEP | TensorEdit::read, Pattern::curves, mode et original du pas **sélectionné**, interprétés par curvePercent selon la polarité. | Tracé continu des données enregistrées. Les quatre chiffres restent ceux du pas 07 dans l’exemple avec le pas 13 joué. Aucun effet de Drift, de niveau ou de coupure de sortie sur ces chiffres. |
| OBSERVED STEP, ORIGINAL, GENERATED | curveObservation(i) du séquenceur, champs event, memory, step, original et generated avant niveau et sortie. Masque effectif de la visite de chaque piste. Chemin S01–S04 distinct du dessin mémorisé. | Pour la bonne mémoire et la bonne génération uniquement. UNI 0…100 %, BI −100…+100 %, une conversion. La valeur LINEAR instantanée peut changer sans nouvel événement. Jamais de reconstruction à partir de la MATRIX ou d’OUTPUT. |
| Points pleins et creux | Dans renderBatch, exploiter la comparaison de event déjà faite pour chaque polarité. Conserver par piste et par pas la valeur générée réellement visitée, sa polarité, son tour et sa validité. | Tour courant plein et tour précédent creux. Sur un nouvel événement qui revient à un indice inférieur, changer de tour pour cette piste. Traiter aussi le retour au même indice pour une boucle d’un pas. Ne jamais confondre une mise à jour LINEAR sans visite et un changement de tour. Un pas non visité reste vide. La coupure OUTPUT ne coupe pas Drift. |

**Publication R8.** Deux contextes fixes live et render. Par contexte, quatre pistes de 64 cases sur deux tours, identifiant de passage et champs de validité. Écrire uniquement les visites changées dans le lot natif de 64 échantillons. Un numéro de tour ou d’époque invalide les anciennes cases sans parcourir le tableau à chaque lot. Changement de mémoire, de projet ou de graine, Reset, Resync appliqué et saut discontinu rompent l’historique correspondant. Une boucle normale conserve le tour précédent. Rejeter toute observation périmée après édition, même si le numéro de pas coïncide. Conserver séparément le dernier instant LINEAR. Une interruption, un arrêt et Panic suppriment la lecture visible selon T2. L’export intercalé ne remplace jamais l’état direct et ne consomme aucun événement en attente du direct.

Le producteur audio seul dépose les champs courants et les cases modifiées depuis la publication précédente, repérées par des masques fixes. À la première publication et aux ruptures, changer l’époque. Tous les mots partagés, indices et numéros de publication sont atomiques et garantis sans verrou sur les cibles de compilation. Marquer la séquence impaire avant les écritures et paire après elles, avec les barrières mémoire qui interdisent leur déplacement hors de la section. Le lecteur valide les deux lectures concordantes et paires entourant les charges atomiques. Aucun accès concurrent à une structure ordinaire, aucune attente, allocation, libération, chaîne, notification JUCE ou prise de verrou dans le traitement audio. Même coût borné si le lecteur est absent.

Côté éditeur, une prise par tick existant à 30 Hz, deux essais maximum, sinon conserver la dernière trame encore valable. Lire les cases nécessaires à la vue. Suivre TelemetryWatch et le renouvellement des lots directs. Après 30 lectures sans bloc frais, retirer les mesures instantanées et garder uniquement les états connus du même projet. Invalider aussi si l’audio du synthé continue sans lot TENSOR admissible. En vue masquée, aucun dessin ni minuteur parallèle. Relire le motif uniquement sur ouverture, nouvelle cible ou révision documentaire, hors peinture. Ne jamais appeler engine() depuis l’interface.

## 4. Fichiers d’interface et géométrie

Tous les chemins du tableau partent de `ui/`. Fichiers TENSOR à plat pour rester dans les parcours d’audit des textes. Les composants des autres espaces conservent leurs gestes, leurs gabarits et leurs critères.

| N° | Fichier | Responsabilité et limite | Preuve |
|---|---|---|---|
| U01 | `Views.h` | Déclarer la fabrique makeTensorView(UiContext&) et le contrat SpaceView, un onglet logique et quatre sous-contextes DRIFT accessibles au banc. | BAR, DRIFT |
| U02 | `MainEditor.h` | Porter les vues et viewports de trois à quatre avec une borne commune. Conserver les indices 0, 1, 2 et les états de défilement. | BAR, LAY |
| U03 | `MainEditor.cpp` | Construction/destruction, positions au changement de zoom, spaces_, setHelpRefs, showSpace, contextName, numTabs, numSubContexts, showSubContext, resized, layoutBar, layoutContent, refreshLayout, timerCallback et InspectorPanel. Monter l’index 3, conserver menus et autorisation. Annuler les gestes ouverts avant Undo/Redo, y compris via l’alias. Un seul tick visible. Router l’alias TENSOR par le même geste et afficher PLAY effectif pour Pattern. | BAR, INS, LAY, COST |
| U04 | `Components.h` | Déclarer dans ParamLink le chemin transactionnel facultatif du suffixe, sa capture et son annulation. Prévoir pour ContinuousControl les seuls gestes et le dessin Micro TENSOR et pour TabStrip le mode barre commune. | BIND, MICRO, BAR |
| U05 | `Components.cpp` | Adapter ParamLink (base, begin, during, end, complete, annulation) et ContinuousControl (tick, peinture, glisser, défaut, saisie, clavier, accessibilité et perte du geste) pour TENSOR uniquement. Unifier mesure, dessin, cible et aide de TabStrip pour spaces_ aux deux hauteurs. Pour le Micro TENSOR uniquement, appeler directement Paint::dial avec le gabarit U17 au lieu du trajet commun day::nexus. Ne pas modifier le chemin sonore. | BIND, MICRO, STYLE, INS |
| U06 | `MicroChoice.h` | Pour les listes TENSOR, armer le geste à l’ouverture, protéger la durée de vie du rappel et annuler sur Échap. Présenter l’option en entier dans la liste et l’aide. Garder la nomenclature et la liaison communes. | BIND, KEY, HELP |
| U07 | `TensorView.h` | Nouveau. Déclarer la vue, les plaques et le modèle local par éditeur, la sélection, la page, les deux suivis distincts, le cache de trame, les commandes groupées et la durée de vie du dialogue. | LAY, MEM, LIVE |
| U08 | `TensorView.cpp` | Nouveau. Fabrique, espaces de travail, minimumSize, minimumHeightFor, resized, refreshState, tick, cancelGestures, sous-contextes, PATTERN, TRANSPORT, PITCH MUTATION, MASTER SEED, DRIFT et sorties. Lire les données réelles et invalider les seules zones modifiées. | LAY, MEM, LIVE, PITCH, DRIFT, COST |
| U09 | `TensorControls.h` | Nouveau. Déclarer le modèle de geste T3 commun au contrôle et à son alias, le sélecteur Pattern, les choix segmentés et les contrôles de données hors registre. | TX, MICRO, BIND |
| U10 | `TensorControls.cpp` | Nouveau. Construire Micro, listes, bascules, champs et touches. Relier userSet, lecture, gestes, focus, aide, titres accessibles, sélection de mémoire, COPY et PASTE. Un seul BoundControl pour les seize touches Pattern. Pour les Micro hors registre, appeler directement Paint::dial avec le même gabarit TENSOR. | BIND, COPY, MICRO, INS, KEY |
| U11 | `TensorGrid.h` | Nouveau. Définir les coordonnées partagées, le trait local, la sélection et les quatre vues réduites. La mémoire et les outils sont figés au début du geste. | PAGE, STROKE |
| U12 | `TensorGrid.cpp` | Nouveau. Dessin et ciblage de KEYS, CV, histogramme, REST, TIE, réglettes, pages, tête, points observés et miniatures. Déléguer les traits à PatternStroke. | STROKE, GATE, CV, PAGE |
| U13 | `TensorCompose.cpp` | Nouveau. Plaque COMPOSE, versions, portées, disponibilité, réglages groupés, deux poignées, légendes dynamiques et exécution sur la seule mémoire figée. | SCOPE, COMPOSE, UNDO |
| U14 | `TensorDiagnostic.cpp` | Nouveau. Formater une copie documentaire bornée au contenu approuvé. Dialogue de sauvegarde asynchrone, annulation, erreurs, remplacement confirmé et nettoyage. | DIAG, KEY |
| U15 | `HelpBubbles.h` | Déclarer les gestes spécifiques du § 7 et la garde locale de HELP. Réutiliser Provider, Spot, les états et la langue existants. | HELP |
| U16 | `HelpBubbles.cpp` | Résoudre zone, nom, phrase et état pour les commandes composées. Appliquer la garde avant les bulles enrichies et le repli JUCE, y compris les enfants. Aucune modification globale de Prefs. | HELP, KEY |
| U17 | `day/CeramicPainters.h` | Prévoir dans Paint::dial un gabarit d’arc TENSOR explicite, optionnel, avec comportement actuel par défaut. | STYLE |
| U18 | `day/CeramicPainters.cpp` | Dans Paint::dial limiter l’arc de 3,1 points et le capuchon ardoise au gabarit demandé. Garder la gorge de 4,6 et l’arc de 2,2 des autres vues. | STYLE, COST |
| U19 | `r2/Labels.inc` | Ajouter les occurrences de T5 générées, dont space.tensor, les 46 légendes, les 104 options et les libellés hors registre. | BAR, BIND, HELP |
| U20 | `r2/ComponentIds.inc` | Ajouter les identifiants non paramétriques des actions, états et navigations à partir de la liste fermée de T5. Conserver chaque identifiant actuel. | BAR, LAY, KEY |
| U21 | `r2/HelpTexts.inc` | Ajouter les noms et phrases approuvés du § 7 avec les références ui.bar.tab.tensor et ui.t5.*. Aucun ajout sous tensor.*. | HELP |
| U22 | `r2/HelpLines.inc` | Ajouter les seules lignes de gestes et d’état approuvées au § 7, après le préfixe existant. | HELP |

**Barre fixe.** PERFORMANCE, SOUND DESIGN, ENGINEERING, TENSOR dans cet ordre. À partir de 1 280 px physiques, hauteur 76, lignes de 44 et 32. Sous ce seuil, hauteur 82 et zoom en haut si nécessaire. Mesurer les quatre noms avant de répartir les touches. Partager la même géométrie entre dessin, clic, clavier et aide, y compris au changement de hauteur de TabStrip. Réserver d’abord les largeurs de sécurité et de navigation, puis ajuster les intervalles et l’espace des messages. Garder la marque, le preset et ses flèches, PRESETS, SAVE…, UNDO, REDO, messages, PEAK, PANIC, AUTONOMY, QUALITY, DRONE, zoom, INSPECTOR et AUTHORIZE quand suspendu. Conserver le routage des raccourcis vers ENGINEERING. Aucune couleur WT, FM ou CROSS pour l’espace actif. Touche claire soulignée en graphite, rouge réservé à PANIC dans cette composition.

**Recette de référence.** À 1 440 × 900 et 100 %, Inspector fermé, mesurer en points logiques depuis le coin supérieur gauche de l’éditeur. Doubler les coordonnées pour la planche Retina. Gouttières de 8 points. Exo 2 pour les titres, Inter pour les valeurs et légendes. Céramique et titane de CYBERNETIC DAY, écran ardoise fumé, Micro de 64 × 74. Reconstituer la scène avec les vraies données du banc, sans incorporer l’image à l’éditeur.

| Zone | Plaque | X | Y | Largeur | Hauteur |
|---|---|---:|---:|---:|---:|
| 1 | Barre commune | 0 | 0 | 1 440 | 76 |
| 2 | PATTERN | 8 | 84 | 680 | 112 |
| 3 | TRANSPORT | 696 | 84 | 736 | 112 |
| 4 | SEQUENCER et réglette | 8 | 204 | 1 024 | 431 |
| 5 | CURVES | 8 | 643 | 1 024 | 249 |
| 6 | PITCH MUTATION et MASTER SEED | 1 040 | 204 | 392 | 214 |
| 7 | CURVE A // DRIFT | 1 040 | 426 | 392 | 175 |
| 8 | COMPOSE | 1 040 | 609 | 392 | 283 |

Le clavier et les quatre courbes partagent la grille de 896 points, de x = 110 à la limite x = 1 006. Chaque centre est distant du suivant de 28 points. Exemple de témoin visuel V1 à reproduire avec un transport piloté par le banc, sans en faire les défauts du produit. PLAY = EDIT = A3, NEXT = A6, pas joué 13, sélection 07 sur F2, niveau 103, durée 68 %, probabilité 85 %, Swing 22 %, C droit, sortie D coupée, DRIFT A, ré dorien, ALTER A3. Toute comparaison de tête attend le lot voulu. L’appréciation finale des images appartient au propriétaire.

**Adaptation.** Appliquer la règle actuelle de l’Inspector de 300 points à droite, bande basse si largeur physique < 1 200 ou reste logique < 1 080 pour TENSOR. Conserver l’exception de PERFORMANCE. Calculer la largeur utile après Inspector, zoom et éventuelle barre verticale de 10 points. Sous 1 180 utiles, PATTERN et TRANSPORT sur deux rangées si besoin, puis SEQUENCER en largeur complète, CURVES, mutation et graine, DRIFT, COMPOSE. À partir de 1 180, colonnes et plaques de droite comme en V1, avec retour à la ligne des commandes si nécessaire. Hauteur recalculée par minimumHeightFor après retrait de la barre verticale. Défilement vertical du seul contenu. Garder les colonnes alignées par une table commune de bords arrondis.

À 960 × 640 et 150 %, 640 points logiques avant défilement, environ 630 après. Plancher de contenu 620, dont 108 pour marges et clavier, donc 32 × 16 pour les pas. Ne jamais fabriquer une largeur supérieure au viewport. Étiqueter les groupes de quatre, la sélection et la lecture, conserver les 32 cibles. Sélecteur de banque A/B et huit touches si nécessaire, sorties sur deux lignes. Afficher entièrement les noms longs dans les listes et l’aide. L’ordre visuel reste l’ordre de Tab, avec défilement vers la cible.

**Matrice à éprouver.** 960 × 640, 1 440 × 900 et 1 920 × 1 200, chacun aux zooms 75, 100, 125 et 150 %, avec et sans Inspector, autorisé et suspendu, soit 48 configurations de base. Ajouter les largeurs physiques 1 199/1 200 et 1 279/1 280 et les largeurs logiques résiduelles 1 079/1 080 et 1 179/1 180. Sonder aussi le gabarit à 620. Vérifier captures à 1× et 2×, positions, noms, valeurs, focus, défilement, extrémités et absence de collision. Ne jamais réduire une police sous son minimum pour faire passer le contrôle.

## 5. Contrats d’édition, gestes et commandes hors registre

### 5.1. Une seule transaction

- Lors de l’appui, de l’ouverture d’un menu ou de la saisie, prendre `beginTensorEdit()` sur le fil message. Vérifier la validité et afficher la même cible que celle de l’action. Pour un dessin, figer aussi page, colonne, outil, vue, octave, piste, polarité et repères de la grille. Bâtir l’aperçu à partir de la copie de départ. Le suivi attend la fin du geste. Le changement de PLAY seul ne déplace jamais l’édition commencée.
- Au relâchement ou à la confirmation, une seule validation T3 si la valeur a changé. Appeler editTensor pour le motif, la surcharge de setTensorParameter pour les 44 réglages ordinaires, setTensorSeed pour l’ensemble des deux mots, setTensorComposition pour le groupe des options. Publier la valeur exacte une seule fois. La notification existante de finishTensorChange passe déjà par setExact. Aucun second envoi par le lien JUCE.
- Le GestureListener de T3 exclut les 46 paramètres. Réserver ParameterAttachment à l’écoute de ce suffixe et conserver le comportement historique pour les 735 autres. Pour chacun des sept automatisables touchés par l’utilisateur, entourer la validation d’un seul couple beginChangeGesture/endChangeGesture équilibré, y compris en cas de refus tardif. Pas de publication pour une prévisualisation, ni geste d’automatisation artificiel pour les 39 autres. Un événement hôte actualise les commandes sans écho ni Undo. Le tick n’écrase pas l’aperçu.
- Échap, perte de capture, disparition de la vue, fermeture de l’éditeur, refus, données identiques ou révision périmée abandonnent l’aperçu sans toucher au projet, à Redo ni au compteur. Avant une action UNDO ou REDO depuis l’éditeur, annuler les gestes en cours, y compris si l’annulation du son laisse la révision TENSOR intacte. Une saisie non valide reste sans écriture. Si le nouveau contexte est valide, relire la cible réelle. Les changements de zoom ou de taille qui invalident le repère géométrique annulent le trait avant recalcul.
- Le domaine Tensor de l’historique commun restaure la projection exacte et le prochain tirage. Intercaler des opérations du son ne modifie ni l’ordre ni les automatisations étrangères. Conserver les protections T3 de RANDOM, Mutate, Evolve, Init, presets, banque et liaisons Source ou Via. Pas de Learn, de destination MATRIX ou de verrou de RANDOM pour le suffixe. L’Inspector épinglé conserve l’alias, sa saisie et son défaut. Pour Pattern, BASE montre la demande et NOW la lecture connue, ou la mention d’indisponibilité de l’Inspector.

### 5.2. PATTERN, TRANSPORT et HELP

| Commande | Donnée, geste et effet |
|---|---|
| A1–A8, B1–B8 | Un unique choix automatisable, `tensor.pattern`. Deux rangées à pleine taille. La banque compacte change seulement les touches accessibles. Conformément à la décision de 6 h 58, choisir une mémoire vide pour ne plus jouer de notes TENSOR. Ni interrupteur général ni dix-septième choix « sans pattern ». La dernière demande remplace NEXT. Revenir à PLAY annule l’attente. En lecture, bascule à la mesure suivante, y compris en RUN. À l’arrêt ou en pause, application au premier lot traité. Départ et repositionnement selon T3. |
| EDIT | Menu principal des seize mémoires ou suivi. selectTensorMemory fixe la cible et coupe le suivi sans modifier PLAY. Menu secondaire Copy / Paste. |
| EDIT FOLLOWS PLAY | setTensorFollow suit la mémoire effective ou fige celle en cours. L’action manuelle relève de l’historique documentaire. Le déplacement automatique n’y écrit rien. |
| COPY, PASTE | copyTensor et pasteTensor sur le presse-papiers de l’instance. Figer EDIT à l’ouverture du menu ou à l’appui sur COPY. Garder la mémoire de départ si seul PLAY avance. Refuser toute copie devenue caduque après restauration ou modification documentaire. Figer la cible et la copie au départ d’un collage. Les deux chaînes brutes, modes, articulations et 64 pas sont conservés, sans transfert des réglages ni du compteur. Un collage vierge peut effacer. Absence, copie corrompue, source ou contenu identique ne produisent aucune écriture. |
| LENGTH − / + | Modifier uniquement la longueur de la mémoire EDIT de 1 à 64. Atténuer les pas au-delà sans les effacer. |
| RUN | requestTensorRun. Démarrer ou arrêter le local si l’hôte est arrêté. Si l’hôte joue, suspendre ou reprendre TENSOR. L’arrêt réel de l’hôte termine le local. Conserver autorisation, suspension et Panic de T2. |
| RESET | requestTensorReset. En RUN local, repartir du début. Si l’hôte joue, le moteur se replace sur son ancre. Respecter le lot de relâchement, conserver la demande de mémoire en attente et attendre la visite réelle pour réafficher le pas. Tirages selon Locked ou Evolving. |
| RESYNC | requestTensorResync prend le choix Beat ou Bar au moment de la demande. Afficher le retour du § 3. |
| RATE, SWING, SWING LANES | Onze divisions dans l’ordre du registre, de 1/2 à 1/64 puis de 1/4T à 1/64T. Swing 0–100 %, interrupteurs indépendants PITCH / GATE, A, B, C, D avec insert et trait de sélection. |
| HELP | Interrupteur local à l’éditeur TENSOR. Respecter la préférence FR/EN existante sans la modifier. Aucun survol hérité dans la vue quand HELP est coupé. Conserver la barre commune hors de cette garde. |

### 5.3. SEQUENCER et CURVES

| Commande | Règle retenue |
|---|---|
| KEYS, CV A–D | Cinq vues de la même grille. Employer PatternStroke::beginPitch, beginCurve, beginGate ou beginRhythm selon la zone. La sélection DRIFT est indépendante. Les quatre vues réduites de CURVES restent en lecture seule. |
| Tracé et aperçu | Transformer le point local dans le repère des 32 colonnes. Appeler add sur les déplacements, avec interpolation de toutes les colonnes franchies et fin au premier bord. La rentrée commence un nouveau segment. Appliquer le trait à une copie fraîche du motif initial pour chaque aperçu. Un seul editTensor au relâchement. Réutiliser le principe d’aperçu et d’annulation de CurveEditors. Ses courbes libres de 2 à 8 points ne représentent pas les 32 cases, les fichiers CurveEditors restent intacts. |
| OCT − / + et NOTE − / + | Douze demi-tons visibles, octave de base 0 à 10. MIDI 0 = C−2, 60 = C3, 127 = G8. Lignes au-delà de 127 inertes. OCT déplace la vue. NOTE avance par demi-ton sur le seul pas choisi. KEYS préserve le bit d’attaque et l’articulation de chaque pas, note pleine ou creuse. |
| Numéros, pages et FOLLOW | Un numéro sélectionne le pas exact. Page 01–32 ou 33–64, colonne conservée. Le choix manuel coupe FOLLOW. Le suivi de page ne change de page que pendant la lecture de la mémoire éditée. Il ne choisit jamais la mémoire. |
| GATE et réglette | Choisir le champ de l’histogramme, LEVEL 1–127, LENGTH 1–99 % ou PROBABILITY 0–100 %. Dessiner uniquement ce champ. Garder les trois valeurs exactes accessibles par unité, quelle que soit la vue. |
| REST et TIE | Première case déterminant le sens du trait. REST préserve la hauteur. TIE requiert deux voisins actifs dans LENGTH avec retour circulaire, y compris à longueur 1. Dessiner T et le lien, « — » si indisponible, « ! » si la liaison mémorisée ne s’applique plus. Signaler l’ajout refusé, permettre le retrait. Aucune normalisation silencieuse. |
| GATE POLICY | Legacy par défaut, Logical V1 en option. Changer la politique de lecture sans réécriture du motif. L’effet entendu dépend du mode de voix. |
| CV et modes | Original sur 16 bits, 0…65 535. curveValueAt et curvePercent, centre 32 768. Accrochage UNI 1/256 et BI 3/215 de la hauteur utile. La polarité réinterprète les mêmes points. STEPPED conserve la valeur, LINEAR relie les points. Mode propre à la courbe de la mémoire EDIT, réglages DRIFT communs aux mémoires. |

### 5.4. Mutation, graine et DRIFT

ENABLED, PROBABILITY 0–100 %, RANGE 0–12 degrés, ROOT sur douze notes avec dièses et SCALE sur les quinze gammes du registre. Clavier miniature en lecture seule. NEAR / PER PHRASE fixe. Ne pas modifier les hauteurs écrites. HIGH WORD et LOW WORD entiers de 0 à 65 535, assemblés par tensorSeed et affichés sur huit chiffres hexadécimaux. Avec 35 243 et 52 719, exiger `0x89ABCDEF`. LOCKED reprend les tirages de lecture à RESET, EVOLVING garde leur progression. Le compteur de composition reste indépendant.

Dans DRIFT, sélectionner A, B, C ou D puis VARIATION, PROBABILITY, DEVIATION, HALF LIFE, UNI/BI et OUTPUT LEVEL. Trois pourcentages de 0 à 100. Demi-vie en noires parmi 0.5, 1, 2, 4, 8, 16, 32, 64 et 128. Les quatre CV OUTPUT du bas gardent leur accès direct. OFF met la source à zéro sans modifier les points, le calcul ni la progression des tirages.

### 5.5. COMPOSE et DIAG EXPORT

Sélectionner RANDOM V6 ou ALTER V3 affiche les réglages sans tirer. Conserver randomScope et alterScope séparément. Seule la touche dynamique RANDOM A3 ou ALTER A3, nommée selon EDIT, lance composeTensor sur la capture correspondante. Conserver les options T3, décoder et réencoder randomV3Config par les aides natives. MIDI RANGE LOW et HIGH vont de 0 à 127. La poignée la plus proche reste saisie, les limites peuvent se rejoindre sans se croiser. Les touches avancent d’un demi-ton, d’une octave avec Maj. ROOT et SCALE FILTER de composition sont indépendants de ceux de la mutation. CURVE, densité, liaison et registre MIDI sont partagés entre les deux actions.

| Portée | Données concernées dans EDIT | Réglages utiles |
|---|---|---|
| ALL | Hauteurs, rythme, articulations et courbes admises | Réunion des réglages des trois lignes suivantes |
| KEYS | Hauteurs seules | Limites MIDI et, sauf ALTER FREE, ROOT et SCALE FILTER |
| GATE | Attaques, silences, durées, niveaux, probabilités et liaisons | DENSITY et TIE de 0 à 100 %, sauf ALTER FREE |
| CV A, B, C ou D | Points de cette seule courbe | CURVE, Random ou Smooth |

AMOUNT 0–100 % agit dans toutes les portées d’ALTER. MUSICAL / FREE n’intervient que dans ALL, KEYS et GATE. Les réglages de composition sans effet restent préparables. Afficher capuchon ardoise et OFF au repos, valeur à l’édition, autres choix atténués, aide du § 7. Ne pas leur appliquer le verrou des potards sonores inactifs. Préserver les modes, la longueur, les pas masqués et les quinze autres mémoires.

Respecter CompositionDispatch.h. Les versions enregistrées RANDOM 01–05 utilisent V5, ALTER 01–02 utilisent V2 et cinq portées seulement, jusqu’à CV B. Les versions 06 et 03 ont sept portées. Afficher le moteur réellement sélectionné, aucune migration, aucun sélecteur ajouté. Conserver le verdict TensorResult natif, y compris la réécriture historique B5. Un Changed emporte le compteur avec la mémoire. Un NoChange ou un refus n’avance rien. Aucun deuxième tirage pour prévisualiser ou rétablir.

**DIAG EXPORT.** Sur action explicite, lire une projection cohérente T3, hors audio. Enregistrer en texte UTF-8 anglais uniquement les versions de composition enregistrées et effectives, les deux portées, le compteur partagé décodé et les seize empreintes SHA-256 A1–B8. Pour chaque mémoire, exclure son nom du calcul et hacher ses deux blocs bruts dans l’ordre pattern puis curvesCD, chacun précédé de sa longueur non signée sur quatre octets, poids fort en premier. Conserver la différence entre vide et ancien format. Aucune chaîne musicale brute, note, graine, capture, identité, chemin, nom de projet, preset ou donnée système dans le fichier. Aucun réseau ni journal automatique. Dialogue local asynchrone de choix du fichier .txt, confirmation si remplacement, fichier temporaire au même endroit et remplacement seulement après écriture complète. Annulation ou erreur sans altération de l’ancien fichier. Message d’erreur en anglais. Aucun état de morceau, Undo ou tirage modifié.

### 5.6. Gestes communs

Glisser les Micro verticalement. Maj donne un dixième du déplacement avant arrondi à l’entier. Double-clic sur le corps ou Cmd/Ctrl + clic pour le défaut, double-clic sur la valeur ou Entrée pour saisir, flèches par pas et Suppr pour le défaut ciblé. Liste ou bascule par clic, Entrée ou Espace. Échap ferme une liste sans choix ou annule un trait. Clavier limité au focus du plugin. Les essais de cette étape emploient des événements JUCE du banc. Toute manipulation ultérieure avec Computer Use sur le Mac privilégiera les menus et clics natifs, avec vérification préalable des touches de la disposition active dans un contexte sans effet. Une erreur d’automatisation devra être distinguée d’un défaut applicatif.

## 6. Les 46 liaisons du registre

Table rapprochée du registre à `d0511588` et de la légende T4. Noms hôte complets avec le préfixe « TENSOR », titres et phrases d’aide inchangés du [plan T3, § 8](T3-PLAN.md). Les indices 735–741 sont automatisables. Les 39 suivants sont enregistrés avec le morceau. Choix segmentés et touches de mémoire restent des paramètres de type Choice. Les indications, gestes et réglages documentaires du § 5 n’ajoutent aucun identifiant au registre.

| Index | Identifiant stable | Zone et commande | Présentation | Automation |
|---:|---|---|---|---|
| 735 | `tensor.timing_division` | 3 · RATE | Liste | Oui |
| 736 | `tensor.timing_swing` | 3 · SWING | Micro | Oui |
| 737 | `tensor.curve_a_output` | 5 · CV A OUTPUT | Bascule | Oui |
| 738 | `tensor.curve_b_output` | 5 · CV B OUTPUT | Bascule | Oui |
| 739 | `tensor.curve_c_output` | 5 · CV C OUTPUT | Bascule | Oui |
| 740 | `tensor.curve_d_output` | 5 · CV D OUTPUT | Bascule | Oui |
| 741 | `tensor.pattern` | 2 · A1 à B8 | 16 touches | Oui |
| 742 | `tensor.musical_policy` | 4 · GATE POLICY | Liste | Non |
| 743 | `tensor.mutation_enabled` | 6 · ENABLED | Bascule | Non |
| 744 | `tensor.mutation_probability` | 6 · PROBABILITY | Micro | Non |
| 745 | `tensor.mutation_range` | 6 · RANGE | Micro | Non |
| 746 | `tensor.mutation_root` | 6 · ROOT | Liste | Non |
| 747 | `tensor.mutation_scale` | 6 · SCALE | Liste | Non |
| 748 | `tensor.master_seed_hi` | 6 · HIGH WORD | Micro | Non |
| 749 | `tensor.master_seed_lo` | 6 · LOW WORD | Micro | Non |
| 750 | `tensor.seed_mode` | 6 · LOCKED / EVOLVING | 2 segments | Non |
| 751 | `tensor.swing_pitch` | 3 · PITCH / GATE | Bascule | Non |
| 752 | `tensor.swing_a` | 3 · SWING LANES / A | Bascule | Non |
| 753 | `tensor.swing_b` | 3 · SWING LANES / B | Bascule | Non |
| 754 | `tensor.swing_c` | 3 · SWING LANES / C | Bascule | Non |
| 755 | `tensor.swing_d` | 3 · SWING LANES / D | Bascule | Non |
| 756 | `tensor.resync_mode` | 3 · BEAT / BAR | Liste | Non |
| 757 | `tensor.curve_a_enabled` | 7 · A / VARIATION | Bascule | Non |
| 758 | `tensor.curve_a_probability` | 7 · A / PROBABILITY | Micro | Non |
| 759 | `tensor.curve_a_deviation` | 7 · A / DEVIATION | Micro | Non |
| 760 | `tensor.curve_a_speed` | 7 · A / HALF LIFE | Liste | Non |
| 761 | `tensor.curve_a_polarity` | 7 · A / UNI / BI | 2 segments | Non |
| 762 | `tensor.curve_a_level` | 7 · A / OUTPUT LEVEL | Micro | Non |
| 763 | `tensor.curve_b_enabled` | 7 · B / VARIATION | Bascule | Non |
| 764 | `tensor.curve_b_probability` | 7 · B / PROBABILITY | Micro | Non |
| 765 | `tensor.curve_b_deviation` | 7 · B / DEVIATION | Micro | Non |
| 766 | `tensor.curve_b_speed` | 7 · B / HALF LIFE | Liste | Non |
| 767 | `tensor.curve_b_polarity` | 7 · B / UNI / BI | 2 segments | Non |
| 768 | `tensor.curve_b_level` | 7 · B / OUTPUT LEVEL | Micro | Non |
| 769 | `tensor.curve_c_enabled` | 7 · C / VARIATION | Bascule | Non |
| 770 | `tensor.curve_c_probability` | 7 · C / PROBABILITY | Micro | Non |
| 771 | `tensor.curve_c_deviation` | 7 · C / DEVIATION | Micro | Non |
| 772 | `tensor.curve_c_speed` | 7 · C / HALF LIFE | Liste | Non |
| 773 | `tensor.curve_c_polarity` | 7 · C / UNI / BI | 2 segments | Non |
| 774 | `tensor.curve_c_level` | 7 · C / OUTPUT LEVEL | Micro | Non |
| 775 | `tensor.curve_d_enabled` | 7 · D / VARIATION | Bascule | Non |
| 776 | `tensor.curve_d_probability` | 7 · D / PROBABILITY | Micro | Non |
| 777 | `tensor.curve_d_deviation` | 7 · D / DEVIATION | Micro | Non |
| 778 | `tensor.curve_d_speed` | 7 · D / HALF LIFE | Liste | Non |
| 779 | `tensor.curve_d_polarity` | 7 · D / UNI / BI | 2 segments | Non |
| 780 | `tensor.curve_d_level` | 7 · D / OUTPUT LEVEL | Micro | Non |

## 7. Aides supplémentaires validées par le propriétaire

Le panneau reste en anglais. La préférence existante choisit uniquement la langue des bulles. Les titres suivent les commandes visibles. Les 46 réglages de T3 gardent les deux textes validés à l’identique. Les textes ci-dessous complètent ceux de T3. Le contenu des deux tableaux reste celui du plan publié dans `33571fee`. Les lettres entre accolades sont remplacées par le nom affiché.

| Commande | Bulle française | English tooltip |
|---|---|---|
| TENSOR | Ouvre le séquenceur du morceau. | Opens the song’s sequencer. |
| A / B | Affiche les huit mémoires de la banque choisie. | Shows the eight memories in the selected bank. |
| EDIT | Cliquez pour choisir la mémoire à modifier. Un clic droit propose Copier et Coller. | Click to choose the memory to edit. Right-click for Copy and Paste. |
| PLAY | Indique la mémoire en cours de lecture. | Shows which memory is playing. |
| NEXT | Indique la mémoire en attente de lecture. | Shows which memory will play next. |
| EDIT FOLLOWS PLAY | Affiche la mémoire jouée dès qu’elle prend le relais. | Switches editing to the new memory when it starts playing. |
| COPY | Copie la mémoire éditée dans cette instance de TENSOR. | Copies the edited memory within this instance of TENSOR. |
| PASTE | Remplace toute la mémoire éditée, même si la copie est vide. | Replaces the entire edited memory, even with a blank copy. |
| LENGTH du motif | Règle le nombre de pas joués. Les autres pas restent en mémoire. | Sets how many steps play. Hidden steps are kept. |
| HOST / RUN | Indique si l’hôte ou TENSOR dirige la lecture. | Shows whether the host or TENSOR controls playback. |
| STEP en lecture | Indique le pas en cours de lecture. | Shows the step currently playing. |
| GATE OUT | Affiche le niveau du Gate de TENSOR. | Shows TENSOR’s current gate level. |
| RUN | Lance ou arrête la lecture locale. Si l’hôte joue, suspend ou reprend TENSOR. | Starts or stops local playback. While the host plays, pauses or resumes TENSOR. |
| RESET | Relance la séquence au début en local ou à la position de l’hôte. La demande en attente est conservée. | Restarts locally from the beginning or at the host position. Keeps the queued memory change. |
| RESYNC | Demande un recalage sur le prochain temps ou la prochaine mesure. | Requests alignment to the next beat or bar. |
| STATUS | Indique si le recalage est en attente, appliqué, indisponible ou au repos. | Shows whether resync is pending, applied, unavailable or idle. |
| HELP | Affiche les explications au survol dans TENSOR. | Shows tips when you point at controls in TENSOR. |
| KEYS | Dessinez les hauteurs sans changer les silences ni les articulations. | Draw pitches while keeping rests and articulations. |
| CV {A–D} | Cliquez ou glissez pour dessiner la courbe {A}. | Click or drag to draw curve {A}. |
| OCT − / + | Décale la vue d’une octave sans transposer les notes. | Moves the view by one octave without transposing the notes. |
| 01–32 / 33–64 | Affiche cette page et quitte le suivi de page. | Shows this page and turns off page following. |
| FOLLOW | Suit la page jouée quand EDIT et PLAY coïncident. | Follows the playing page when EDIT and PLAY match. |
| STEP dans la grille | Cliquez sur un numéro pour modifier les valeurs de ce pas. | Click a step number to edit its values. |
| NOTE − / + | Déplace la note choisie d’un demi-ton. | Moves the selected note by one semitone. |
| GATE | Choisissez le niveau, la durée ou la probabilité, puis dessinez sur les barres. | Choose level, length or probability, then draw across the bars. |
| LEVEL | Règle la vélocité du pas choisi. | Sets the velocity of the selected step. |
| LENGTH du pas | Règle la durée du Gate en pourcentage du pas. | Sets gate length as a percentage of the step. |
| PROBABILITY du pas | Règle la probabilité de jouer le pas choisi. | Sets the chance of playing the selected step. |
| REST | Cliquez ou glissez pour couper ou rétablir les notes sans effacer leur hauteur. | Click or drag to mute or restore notes while keeping their pitches. |
| TIE | Relie deux notes actives consécutives, y compris de la dernière à la première. | Ties adjacent active notes, including the last and first. |
| CURVES | Affiche les valeurs enregistrées au pas choisi, avant variation. | Shows stored values at the selected step before variation. |
| OBSERVED STEP | Indique le dernier pas visité par cette courbe. | Shows the last step visited by this curve. |
| ORIGINAL / GENERATED | Compare la valeur d’origine à la valeur après variation, avant la sortie. | Compares the original value with the varied value before output. |
| A–D dans DRIFT | Choisit la courbe à régler sans changer la vue de la grille. | Selects the curve to adjust while keeping the grid view. |
| STEPPED / LINEAR | Maintient chaque valeur ou relie les points de cette mémoire. | Holds each value or joins the points in this memory. |
| MASTER SEED | Réunit les deux moitiés de la graine en une valeur hexadécimale. | Shows both halves of the seed as one hexadecimal value. |
| RANDOM / ALTER | Affiche les réglages de l’action sans la lancer. | Shows settings for the action without running it. |
| RANDOM {A3} | Génère de nouvelles données dans la portée choisie de {A3}. | Generates new data in the selected scope of {A3}. |
| ALTER {A3} | Modifie une partie des données dans la portée choisie de {A3}. | Changes some of the data in the selected scope of {A3}. |
| RANDOM · ALL | Génère les notes, les Gates et toutes les courbes prises en charge. | Generates notes, gates and all supported curves. |
| RANDOM · KEYS | Génère uniquement les hauteurs. | Generates pitches only. |
| RANDOM · GATE | Génère uniquement le rythme et les articulations. | Generates rhythm and articulations only. |
| RANDOM · CV {A–D} | Génère uniquement les valeurs de la courbe {A}. | Generates values for curve {A} only. |
| ALTER · ALL | Modifie une partie des notes, Gates et courbes prises en charge. | Changes some notes, gates and supported curve values. |
| ALTER · KEYS | Modifie uniquement certaines hauteurs. | Changes some pitches only. |
| ALTER · GATE | Modifie uniquement certains rythmes et articulations. | Changes some rhythms and articulations only. |
| ALTER · CV {A–D} | Modifie certaines valeurs de la seule courbe {A}. | Changes some values on curve {A} only. |
| MUSICAL / FREE | En mode libre, seules les limites de hauteur restent imposées aux notes. | In Free mode, only the pitch limits constrain notes. |
| AMOUNT | Dose l’altération dans la portée choisie. | Sets the amount of change in the selected scope. |
| CURVE | Choisit des valeurs aléatoires ou adoucies pour les courbes composées. | Chooses random or smoothed values for generated curves. |
| MIDI RANGE · LOW / HIGH | Fixe les notes extrêmes. Les touches − et + avancent d’un demi-ton, ou d’une octave avec Maj. | Sets the note limits. Use − and + for semitones or hold Shift for octaves. |
| ROOT de composition | Choisit la fondamentale du filtre de composition. | Sets the root of the composition scale filter. |
| SCALE FILTER | Limite les notes composées à la gamme choisie. | Limits generated notes to the selected scale. |
| DENSITY | Règle la proportion de pas joués. | Sets the proportion of active steps. |
| TIE de composition | Règle la probabilité de lier des notes voisines. | Sets the chance of tying adjacent notes. |
| DIAG EXPORT | Enregistre un diagnostic local sans notes ni données personnelles. | Saves a local diagnostic report without notes or personal data. |

Lignes complémentaires, à utiliser seulement dans leur contexte. Les textes existants restent en place là où les gestes coïncident.

| Usage | Français | English |
|---|---|---|
| Micro | Glisser verticalement. Maj pour affiner. Entrée pour saisir. Double-clic sur le corps pour rétablir le défaut. | Drag vertically. Hold Shift for fine adjustment. Press Return to type. Double-click the knob to reset. |
| Choix ou action | Clic, Entrée ou Espace. | Click, Return or Space. |
| Trait | Glisser pour dessiner. Relâcher pour valider. Échap pour annuler. | Drag to draw. Release to apply. Press Escape to cancel. |
| Sans effet | Sans effet dans ce contexte. | No effect in this context. |
| Liaison refusée | Les deux notes doivent être actives dans la boucle. | Both notes must be active in the loop. |

## 8. Critères nouveaux, fixés avant mesure

Chaque ligne produit un résultat obligatoire distinct sous la portée **t5**. E indique le premier envoi de phase 2 qui doit le produire. Les fichiers de la colonne Banc partent de `tests/t5/`. Éprouver les composants de production avec JUCE, un processeur réel et des entrées déterministes. Les témoins indépendants fixent les attentes avant le premier essai. Aucun résultat de phase 2 n’est revendiqué ici.

| E | Identifiant | Banc | Condition de réussite |
|---:|---|---|---|
| 1 | T5-R1-01 | `render.py` | Référence indépendante 755d9a5, corpus et contrôle négatif du § 8. 84 paires ordinaires et 84 forcées identiques, y compris les latences. |
| 1 | T5-CLOCK-01 | `Playback.cpp` | Comparer chaque lot à un Sequencer témoin distinct, hôte absent, arrêté, actif, pause, reprise sur RUN, boucle, saut, changement de tempo et de mesure, arrêt réel, Reset, Resync Beat/Bar et les quatre statuts. Blocs 0, 1, 17 + 47, 64, 257, 512 aux trois fréquences R1. Zéro décalage. Vérifier aussi la réattaque unique de 54 à l’échantillon 128 du scénario T3-HOST. |
| 1 | T5-OBS-01 | `Playback.cpp` | Sur les quatre pistes avec Swing dissocié, comparer événement, pas, mémoire, masque, valeurs originales et générées à chaque lot, au moins trois tours de 64 pas, puis trois tours de longueur 1. Sauter plusieurs lectures UI, contrôler deux tours, retour arrière, changement de mémoire, graine et polarité, LINEAR sans nouvel événement, Drift en sortie coupée, aucun point fantôme. |
| 1 | T5-RT-01 | `Playback.cpp` | Faire alterner deux états contradictoires pendant 100 000 publications avec lecteur ralenti puis concurrent. Au moins une lecture complète de chaque état et du dernier, zéro mélange, zéro blocage, zéro allocation ou libération audio. Vérifier les bornes du § 3, export intercalé, Panic et suspension. Même charge sous RTSan, témoin négatif obligatoire. |
| 2 | T5-TX-01 | `Transactions.cpp` | Appeler les entrées avec cible figée et les entrées T3 conservées. Refuser édition invalide, autre instance, projet rechargé même identique, révision changée après Undo TENSOR, réentrance et écart de valeur hôte du paramètre cible. Accepter le seul avancement de PLAY. Aucune publication partielle, aucun écrasement concurrent, aucun rappel sous verrou. |
| 2 | T5-BIND-01 | `Controls.cpp` | 46 identifiants et noms hôte exacts, 17 entiers, 14 booléens, 15 listes et leurs 104 options. Piloter chaque contrôle puis piloter le processeur, vérifier les deux sens, min/défaut/max, toutes les options et tous les alias. Un seul paramètre changé par action simple, zéro écho, 7 automatisables et 39 autres. |
| 2 | T5-MICRO-01 | `Controls.cpp` | Sur les 17 Micro, simuler les deux axes, Maj, saisie, défauts et gestes au clavier du § 5. Vérifier les pas entiers, le rapport de mouvement 10 avant arrondi, zéro effet horizontal, aperçu conservé au tick, un geste validé ou zéro si annulé. Deux mots extrêmes et 35 243 / 52 719 donnent la graine exacte, sans état intermédiaire publié. |
| 3 | T5-MEM-01 | `Memories.cpp` | 16 demandes manuelles puis automatisées, 16 cibles EDIT, sélection de banque compacte, suivi activé puis coupé. Vérifier NEXT remplacé puis annulé, changement à la barre en HOST et RUN, arrêt/pause au prochain lot, cible figée A3 pendant passage à A6. Aucun Undo sur le seul suivi automatique. Vérifier les 16 choix sans interrupteur général et le passage quantifié d’une mémoire jouée à une mémoire vide, sans nouvelle attaque TENSOR ni coupure du clavier. |
| 3 | T5-COPY-01 | `Memories.cpp` | Menu secondaire et touches, passage A3 vers A6 pendant le menu sans dévier la copie, refus après restauration, toutes les données d’une mémoire, masquées comprises. Collage vide effaçant la cible, puis Undo/Redo exacts. Zéro écriture pour source, égalité, absence, corruption et autre instance. Compteur, options, autres mémoires et presse-papiers système intacts. |
| 3 | T5-LIVE-01 | `Memories.cpp` | Cliquer sur RUN, RESET et RESYNC via les vrais composants. Confronter témoins, mémoire, origine, statut, STEP et Gate à la trame du lot. 112/127 donne 88 %. Note concurrente du clavier, CC123, suspension, Panic, ouverture à froid, inactivité 30 ticks et reprise. Aucun mouvement extrapolé ni démarrage à l’ouverture. |
| 4 | T5-PAGE-01 | `Grid.cpp` | Pages 01–32 et 33–64, frontières 1, 32, 33, 64, LENGTH 1 à 64 puis retour, 11 positions d’octave et 128 notes. Comparer les 64 pas après réouverture. Même colonne au changement manuel, FOLLOW limité à PLAY = EDIT, cadre et tête indépendants. Aucun défilement horizontal. |
| 4 | T5-STROKE-01 | `Grid.cpp` | Comparer les données complètes à PatternStroke avec des vecteurs fixes calculés séparément. Aller, retour, saut de 31 colonnes, quatre bords, sortie et rentrée, répétition, annulation et perte de capture. Garder la cible, préserver les bits voisins. Zéro écriture avant relâchement, au plus une ensuite. |
| 4 | T5-GATE-01 | `Grid.cpp` | Balayer 1–127, 1–99 et 0–100 par histogramme et pas de un. Vérifier REST dans les deux sens et TIE accepté, refusé, retiré, devenu inapplicable, dernier vers premier et boucle d’un pas. Legacy et Logical V1 sur les mêmes octets. |
| 4 | T5-CV-01 | `Grid.cpp` | 4 courbes × 2 pages × 2 modes × 2 polarités. Bornes, accrochage de part et d’autre du centre et zéro exact, interpolation, édition isolée de C/D avec B absent ou ancien. Quatre miniatures alignées et non modifiables. Chiffres sur la sélection, observations sur la bonne mémoire et la bonne visite. |
| 5 | T5-PITCH-01 | `Composition.cpp` | 12 fondamentales × 15 gammes de mutation, limites de RANGE et de probabilité, touches du clavier témoin, modes Locked et Evolving. Comparer au modèle de T3, notes et gamme de composition inchangées. |
| 5 | T5-DRIFT-01 | `Composition.cpp` | Changer les six réglages de chacune des quatre pistes et les neuf demi-vies dans les cinq vues. Vérifier indépendance des sélecteurs, mode par mémoire, niveau séparé des interrupteurs, zéro à la MATRIX sur OFF et progression des observations identique à la référence. |
| 5 | T5-SCOPE-01 | `Composition.cpp` | Comparer la matrice d’effet du § 5 pour chacune des sept portées en RANDOM puis ALTER Musical et Free. Vérifier les réglages préparables hors contexte, les deux limites de 0 à 127, poignées jointes, Maj, les deux ROOT et SCALE indépendants et les deux portées conservées. |
| 5 | T5-COMPOSE-01 | `Composition.cpp` | Sur les 16 mémoires, rejouer les versions enregistrées 01–06 et 01–03 contre les vecteurs T3 et le dispatch natif. Données brutes, prochaine opération et compteur exacts. Tester refus C/D historique, version inconnue, aucune note possible, saturation et neutralité. Seul Changed avance d’une unité. |
| 5 | T5-DIAG-01 | `Diagnostic.cpp` | Comparer le texte UTF-8 de deux exports identiques puis d’un motif changé à un témoin indépendant. Une seule empreinte différente. Contrôler la liste fermée du § 5, l’annulation, le refus d’écraser, l’erreur d’écriture et la fermeture pendant le dialogue. Zéro fichier résiduel, aucune modification du projet ni du prochain tirage. |
| 5 | T5-UNDO-01 | `History.cpp` | Entrelacer son, dessin, preset, collage, mouvements de contrôles, graine, RANDOM et ALTER, puis annuler et rétablir pas à pas. Comparer les octets et le prochain tirage. Zéro entrée pour navigation, aperçu, annulation, refus, copie ou transport. Annuler le geste en cours avant Undo du son ou Undo sans changement de révision. Redo conservé après refus, invalidé par une nouvelle édition. |
| 5 | T5-ISOL-01 | `History.cpp` | Comparer les 735 bases, banque, liaisons, salissure du preset et notifications aux deux sens de R2/R3, y compris Via. Réouvrir projet courant et ancien, deux éditeurs successifs et deux instances distinctes. Ni préférence de vue dans le morceau, ni TENSOR dans le preset, ni écriture de son par TENSOR. |
| 6 | T5-BAR-01 | `Editor.cpp` | Dans le véritable éditeur, ordre exact des quatre espaces, clic, focus, aide et sélection à chaque frontière. Tester les deux états d’autorisation, zoom, historique, statut, PEAK et PANIC. Aucun onglet dédoublé, recouvrement, couleur de moteur ou effet sur le projet. |
| 6 | T5-LAY-01 | `Editor.cpp` | Recette V1 et matrice de tailles du § 4. Présence, ordre, ancrages, dimensions et alignements à ±1 point de conversion, cadrage des deux pages, accès par défilement et valeurs extrêmes entières. Zéro coupe, chevauchement de cibles, option illisible ou élément inaccessible. Captures jointes. |
| 6 | T5-STYLE-01 | `Editor.cpp` | Vérifier sur les composants peints les polices, les couleurs de référence, la gorge de 4,6 et l’arc de 3,1 points (géométrie ±0,1), le soulignement graphite, OFF ardoise et l’absence de rouge dans la vue. Distinguer sélection, lecture et attente même en niveaux de gris par les formes de T4. |
| 6 | T5-INS-01 | `Editor.cpp` | 46/46 commandes retrouvées, épinglées, réinitialisées puis rééditées via alias. Vérifier BASE/NOW de Pattern en attente, aucun Learn, verrou de hasard ni destination. Contrôler le passage côté/bas et les quatre zooms. Aucun doublon d’Undo. |
| 6 | T5-KEY-01 | `Editor.cpp` | Déclencher les gestes du § 5 via le répartiteur JUCE. Vérifier ordre Tab, cible visible, titre, rôle, valeur, menus, annulation et restitution du focus. Fermer puis rouvrir pendant un tracé, une liste et un choix de fichier. Aucun accès détruit ni touche captée hors focus. |
| 6 | T5-HELP-01 | `Editor.cpp` | 46 textes T3 et 184 variantes intactes. Chaque entrée du § 7, ses substitutions, chaque portée et les cinq lignes, en FR et EN. Comparer au corpus approuvé, largeur ≤ 360 px, zéro coupe, texte manquant, identifiant brut ou repli parasite. HELP local ON/OFF sans effet sur les autres espaces et instances. |
| 6 | T5-COST-01 | `Cost.cpp` | Exécuter le protocole et les seuils du § 8 sur la vue réellement montée. Durées brutes, surfaces repeintes et compteurs de reconstruction archivés. Échec si un seul budget est dépassé. |

**R1.** Construire séparément `755d9a57230781099166fc2dc1ece6fbd22b99f8` et vérifier son arbre source `967723e8b89662f1e941f36dead02194f87e5777`. Employer le pilote existant `tests/tensor-integration/render.cpp` via `drivers.cmake`, sans modifier les références et sans drapeau candidat dans le témoin. Exécuter de nouveau le corpus commun T2/T3 par le processeur. Sept presets générés par ce témoin, identiques aux entrées T2/T3, quatre scènes A–D, 44,1/48/96 kHz, mêmes blocs et queues. TENSOR par défaut, motifs vides, aucune liaison TENSOR. Comparer au témoin le candidat normal, puis celui à pont vide forcé. Liste exacte des 84 fichiers par passe, longueurs, latences et bits des deux canaux float32 identiques, échantillons finis et Init joué non nul. Archiver les empreintes des trois jeux, localiser le premier octet divergent et détecter le bit inversé sur copie. Conserver intégralement T2-R1-01 contre `b4d73b8` et T3-R1-01 contre `1a049546`. Pour comparer les presets, régénérer les entrées de ces deux binaires dans des répertoires isolés si les temporaires de leurs campagnes ne sont plus disponibles.

**Temps réel et son.** Exiger T1 36/36 et empreintes des 17 fichiers, T2 21/21, T3 20/20, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, G-18w, G-18rt et G-18rt-neg au vert. Zéro allocation, libération ou verrou audio. Conserver les précautions de calcul flottant et tous les témoins T2/T3. À 48 et 96 kHz, blocs de 64 et 512, Init et Cross Metal, vérification des octets puis 256 blocs de chauffe et 7 paires alternées de 2 048 blocs. Écarts appariés en points de temps de bloc, médiane et 95e centile respectivement ≤ +0,5 et +1 à vide, ≤ +2 et +5 en charge. Conserver les 114 688 prises T3 séparées. Archiver microsecondes, ratios, maxima et toutes les séries. En cas de dépassement, garder la première mesure et arrêter pour diagnostic.

**Coût d’affichage proposé pour T5-COST-01.** macOS arm64 Release, 1 440 × 900 à 100 % et 960 × 640 à 150 %, KEYS puis CV A avec quatre courbes, activité réelle et même séquence de données. Après 30 ticks de chauffe à 30 Hz, relever 300 ticks par cas. Chronométrer sur le fil message le rafraîchissement et le dessin des zones invalidées dans une image préallouée. Exiger une médiane ≤ 8 ms et un 95e centile ≤ 16 ms pour leur somme, sans retrancher de mesure. Relever maximum et surfaces. Sur 30 ticks stabilisés, au repos au plus une invalidation propre à TENSOR, masqué zéro invalidation et zéro reconstruction. Pendant la lecture sans changement de page, zéro reconstruction de la plaque fixe et aucune remise en peinture systématique de toute la vue. Conserver les seuils historiques de chaque autre banc. Les limites de ce paragraphe sont des propositions préalables à l’essai sur CI, sans prétention de mesure physique sur le Mac du propriétaire.

## 9. Adaptations de tests, déclarations et CI

**60 identifiants distincts dans 20 fichiers existants.** Préfixe de chaque chemin du tableau `tests/wrapper/`. Le changement peut être un parcours, une table, une vérification d’effectif ou le compte rendu du critère. Inscrire chaque adaptation et sa raison dans [REMISE-EN-ORDRE-CI.md](../REMISE-EN-ORDRE-CI.md) avec le premier envoi concerné. Ni suppression ni relâchement. Aucun changement de `tests/known_failures.txt`, aucun retrait de critère. Les 28 identifiants du § 8 sont supplémentaires.

| Fichier | Critères concernés | Adaptation et exigences conservées |
|---|---|---|
| `Ui04Tests.cpp` | UI04-COV, UI04-INACT, UI04-BIND, UI04-ALIAS, UI04-NAV, UI04-CLIP, UI04-PANIC, UI04-OPEN, UI04-RT, UI04-DSP, UI04-DECO, UI04-OPS | contexts, testUi04Coverage, Layout, Runtime et Operations. Décompte ci-dessous, vérification des alias et contrôles OFF. Navigation 24 × 40 sans écriture ni destruction, contrôle des coupes 12 × 40. Garder les 12 contrôles PANIC et ajouter ceux de TENSOR. 100 cycles d’ouverture, 300 × 256 stéréo, zéro allocation, bits identiques. Distinguer les nouvelles actions par identifiant exact. |
| `B204Tests.cpp` | P1-APPLY, B204-APPLY | testB204Application, visit, record et explore à profondeur 3. Exiger bijection des légendes et options pour 735 + 46 et des nouvelles occurrences, variantes et commandes hors registre. Conserver les listes fermées, les traces et les motifs antérieurs. |
| `B205Tests.cpp` | AX-01, AX-03 | testB205Accessibility et axCheck. Garder 735 témoins et 46 accès hôte, ajouter 46 graphiques sans compensation arithmétique. Titre du registre exact, rôle, valeur, cible clavier et nouveaux types contrôlés sur 12 configurations. |
| `B206Tests.cpp` | TEL-INV, TEL-SRC | telemetryInventory et testB206Telemetry. Conserver les 89 lectures et leur source. Ajouter les couples fichier/champ exacts du § 3, y compris les champs groupés, à l’analyse et au CSV. Exiger égalité dans les deux sens, classes A/B seules, aucun accès direct à engine(), point de prélèvement nommé et zéro donnée inventée. |
| `B207Tests.cpp` | ROB-CONC | testB207Robustness. Aux 30 cycles concurrents ajouter 10 cycles TENSOR. Même vérification de l’état, aucun blocage, rappel sur éditeur détruit ou instance résiduelle. |
| `CoverageTests.cpp` | COV-R1 | testCoverageR1, lotFor, spaceNames et classify. 432 passages historiques plus 48 nouveaux. Conserver les 9 dénominateurs et motifs historiques par famille, compter séparément toutes les occurrences T5 attendues, y compris les sélecteurs compacts. Aucune classification par défaut dans une famille vide. |
| `HudTests.cpp` | HUD-CTX | testHudIntegration. Ajouter le couple espace 3, onglet 0 aux deux couples actuels sur les trois zooms. Comparer les pixels opaques sur surfaces non vides. Zéro nouvel écart, recadrage ou transformation hors périmètre. |
| `R2B2Tests.cpp` | ID-UNIQ, LBL-TABLE | testR2B2Foundation. Conserver le préfixe 74 identifiants hors paramètres et 2 957 occurrences, dont 537 options. Exiger exactement les ajouts validés, 641 options au total. Ordre, unicité, familles, unités, validation et clés inchangés. |
| `R2CTests.cpp` | BAR-R1, BAR-AUTO, WS-P13, WS-P15 | testR2CBar. 18 → 24 cas taille/état/espace et 72 → 96 avec zoom. Garder les 48 cas BAR-01. PANIC ≥ 60 px, PEAK ≥ 180, UNDO et REDO ≥ 50, mêmes emprises à tous les zooms et libellés complets. Vérifier les 4 onglets et AUTHORIZE aux seuils. |
| `R2DTests.cpp` | MOUNT-TAB | testR2DMountTab. Ajouter l’espace 3 aux détours par 1 et 2. Garder 60 rafraîchissements, aucun cache de monture caché et zéro pixel d’écart à 2× au retour au même état. |
| `R2ETests.cpp` | T2-UI-01, INS-INV, INS-ORD, INS-FORM, INS-BAND, WS-I02, WS-I07, WS-I10, HUD-KEYS, HUD-TITLE | testTensorInspector, testR2EInventory, InspectorOrder, InspectorForm et HudKeys. Étendre 36 → 48 sélections, 9 → 12 configurations, 54 → 72 passages d’ordre, 45 → 60 de forme. Conserver les constats et seuils distincts, 300 px, bande basse, six actions visibles, 60 cas HUD avec 5 passages. T2-UI-01 reste émis une seule fois, avec tous ses témoins. |
| `R2FTests.cpp` | ROB-ASYNC | testR2FAsync. Conserver les 30 cycles et en ajouter 10 avec TENSOR, menus et dialogue différé. Zéro utilisation après destruction, aucune fuite de rappel, aucun blocage. |
| `R2GTests.cpp` | RG-INV, RG-OFF, RG-HIDE, RG-REST | testR2GInventory et testR2GProdA. Ajouter le 17e contexte en fin des deux tables, indices antérieurs fixes. Trois états × 30 lectures, témoins OFF/ON, repos ≤ 1/30, aucune reconstruction ou invalidation masquée. Garder collecte 1/1 et mesure au retour. |
| `R2ITests.cpp` | RI-TIP-01, RI-TIP-02, RI-TIP-03, RI-INSP-05 | testTooltips et testInspector. 6 × 40 contextes, plus de 20 bulles, largeur et bords, coins et centre à 960 × 640. Étendre le relevé Inspector à 4 × 2, médiane de 5. Conserver le statut de constat des mesures non jugées. |
| `WrapperTests.cpp` | UI-01w, AUT-08 | testUiCoherence et testAutonomyWrapper. Garder les vues, sélections et tailles historiques. Ajouter TENSOR réellement monté, titre et identifiant exacts, état et suspension inchangés. Aucun point d’entrée local dans ce fichier. |
| `GestureTests.cpp` | TRK-G, TRK-MAP, TRK-TABS | runTrackContract. Conserver les parcours existants puis inclure le 4e espace, sa géométrie, ses listes et le choix effectif de la quatrième touche. Événements réels aux zooms 75, 100 et 150, une ouverture et une fin par geste. |
| `NeuralCellTests.cpp` | NC-G | testNeuralCellIntegration. Parcourir 12 × 40 contextes. Ajouter les bascules et actions T5 avec leurs motifs fermés. Zéro nouvelle coupe ou commande bloquée sans justification. |
| `R2OTests.cpp` | MO-RING-01, MO-DND-01, MO-RING-GAP-01 | testR2ORings, testR2ODragDrop et testRingGap. Garder trois espaces de destinations valides, six poignées, 21 sources et 1,5 px. Dans le quatrième, vérifier le refus de toute destination TENSOR et l’absence d’anneau parasite. |
| `R2PTests.cpp` | RP-TXT-01, RP-OFF-01, RP-FIT-01 | scopeContexts, probesOf, testR2PText, testR2POff et checkBubbleFit. Quatrième onglet, chacune des zones, 781 paramètres, plus de 300 sondes, deux langues, 4 aides de sources préservées, 3 916 variantes antérieures plus toutes les nouvelles à ≤ 360 px. Afficher le compte réel au lieu du nombre 812 périmé. Préserver le désaccord ui.bar.presets. |
| `R2TTests.cpp` | RT-MENU-01 | testMenuT. Étendre perSpace à quatre, au moins un menu de commande continue contrôlé dans chacun, zéro identifiant interne affiché dans les titres. Conserver la redirection de l’ancien onglet 2 d’ENGINEERING vers SOUND DESIGN › MATRIX. |

**Inventaires à conserver et à étendre.**

- UI04-INV garde exactement les 781 identifiants ordonnés et le préfixe de 735. Aucun changement du fichier des identifiants VST3. UI04-COV, UI04-BIND et AX-01 gardent la preuve indépendante tensor_host_access::verify sur 46 accès hôte. Ajouter à la preuve graphique des 735 l’ensemble exact et disjoint des 46, avec recette et nombre positif de visites pour chacun dans ui04_map.tsv. Aucune mention « HOTE SEUL » résiduelle pour un paramètre accessible. Zéro écriture latérale, restauration exacte et 84 contrôles OFF sonores verrouillés toujours vérifiés.
- Conserver les 36 contextes et 1 788 états historiques. Ajouter un onglet logique TENSOR et quatre sous-contextes DRIFT A–D, sans onglet visuel supplémentaire. Chacun montre 28 identifiants distincts, dont 9 choix à 71 options au total et 11 booléens. Les réglages discrets n’en cachent aucun autre. L’exploration donne 1 + (71 − 9) + 11 = 74 états par sous-contexte, donc 40 contextes et 2 084 états. Les vues de grille, pages, modes et portées hors registre sont exercés séparément au § 8. Un écart exige une explication avant modification du plan.
- Pour chaque contrôle ancien déjà en échec, séparer sa preuve historique et les observations TENSOR. Les listes fermées indépendantes de la vue attendue et les comparaisons de T5-BAR, LAY, STYLE, INS, BIND, KEY, HELP et LIVE doivent faire échouer T5 en cas de nouveau défaut, même si le contrôle général échouait déjà. Pas de réussite déduite du seul nombre d’échecs.
- Conserver les 19 échecs non attendus connus avec leurs motifs, sans les inscrire en exceptions. `RG-FLOW`, `UI04-CLIP`, `TRK-G`, `HUD-CTX`, `B204-APPLY`, `M1-APPLY`, `MICRO-COLON`, `ENG-TEXT`, `BAR-R1`, `RI-HOLD-02`, `RI-HOLD-05`, `MX-SYNC-01`, `MX-LAY-01`, `MX-COST-01`, `MO-RING-GAP-01`, `RP-TXT-01`, `RP-GEST-01`, `BL-COST-01`, `S-COST-01`. Comparer les messages, contextes et dénominateurs au témoin documentaire immédiat. Rapporter BL-FLUID-01 séparément en cas de réapparition. Les exceptions déjà enregistrées pour le cœur et le wrapper restent traitées par leur portée. Un résultat manquant, un motif nouveau, un échec supplémentaire ou une disparition inexpliquée arrête la suite.

### Fichiers de soutien prévus pour la phase 2

| Fichier ou groupe | Intervention |
|---|---|
| `docs/TENSOR/T5-LABEL-ADDITIONS.csv`, `tools/gen_ui_labels.py` | Liste fermée tirée de T4, avant mesure. Définir références, variantes, options indexées, famille, nom affiché, statut et types des actions, états ou textes statiques. Ajouter space.tensor comme titre P3, sans produire automatiquement une navigation de ce seul titre. Générer U19 et U20 et contrôler le préfixe R1 inchangé. |
| `tools/r2p_gen_texts.py`, `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv` et `R2P-LIGNES.csv` du même dossier | Ajouter en phase 2 les entrées validées du § 7 et les cinq lignes, puis générer U21 et U22 avec l’outil existant `tools/r2p_gen_help_inc.py` en dossier temporaire. Deux générations identiques des ajouts. Ne remplacer aucun préfixe. L’écart ancien de ui.bar.presets et les 16 entrées anciennes omises par la régénération générale restent isolés. |
| `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv` | Ajouter les seules lectures effectives et leur classe, la grandeur, la source et le traitement de l’absence de données à chaque nouveau consommateur. |
| `CMakeLists.txt`, `cmake/Plugin.cmake` | Déclarer une cible de contrôle sans JUCE utilisable sous RTSan, puis les nouvelles unités UI dans la liste partagée et le banc séparé T5 lié aux mêmes objets de production, aux polices et à JUCE. Aucun point d’entrée local versé dans WrapperTests.cpp. |
| `tests/t5/CMakeLists.txt`, `tests/t5/Main.cpp`, `tests/t5/Support.h` et les unités du § 8 | Bancs autonomes, séparation audio et JUCE, mêmes unités de vérification audio en Release et sous instrumentation. Dossiers éphémères pour préférences, exports et presets. Témoins, captures, durées et vérifications des échecs par critère. |
| `tests/t5/run.py`, `tests/t5/check-inventory.sh`, `tests/expected_results.txt` | Ajouter les identifiants au fur et à mesure des envois. Collecter les résultats réels de render.py et des bancs, conserver les codes de sortie, vérifier leurs synthèses et produire une seule synthèse t5_tests au format de la barrière. Un plantage ou un résultat manquant ne peut produire de réussite. Liste extraite des producteurs comparée à l’inventaire par INV-01. Essayer journal valide, absence, ajout, doublon, FAIL, signal, troncature et code incohérent sur copies. |
| `.github/workflows/arch-g4.yml` | Construire la troisième référence R1 isolément. Lancer T5 avant la barrière, publier les preuves et passer le couple journal/code de t5 à `tools/check_results.sh` sans modifier cet outil. Ajouter le contrôle d’inventaire sous Linux et exiger le même T5-RT-01 dans le journal RTSan séparé avec les témoins existants. Garder les tâches, délais et verdicts antérieurs. |
| `docs/REMISE-EN-ORDRE-CI.md` et `docs/TENSOR/T5-RAPPORT.md` | Déclarations datées avant chaque mesure concernée, puis rapport de clôture distinct avec preuves, limites, captures dans les artefacts et projet d’amendement. Le journal des décisions et la validation du verrou relèvent du chef de projet. |

INV-01 doit retrouver exactement les 246 critères core, 340 wrapper, 36 tensor et 7 t2 existants, puis 28 t5 à terme. Chaque identifiant est émis une fois dans son journal de référence. Le second passage de RT sous instrumentation ne s’ajoute pas au journal t5. Vérifier tout code de sortie, la synthèse, les doublons et les premiers écarts. Les tâches postérieures à une barrière rouge ne sont jamais présentées comme réussies si elles n’ont pas tourné.

## 10. Envois proposés après autorisation

Pour garder les 735 contrôles établis et éviter un onglet public incomplet, préparer la vue par composants de production instanciés par le banc, puis la monter dans la barre en E6. Les contrôles JUCE antérieurs à E6 utilisent ces composants avec le processeur réel. Les contrôles de l’éditeur complet d’E6 rejouent les chemins intégrés. Aucun interrupteur caché, mode de démonstration ou raccourci de test dans le produit.

| Envoi | Contenu et dépendances | Critères t5 ajoutés, total exigé | Durée indicative |
|---|---|---|---|
| E1 | Lecture S01–S04, premier banc, référence R1, inventaire et CI. Aucun contrôle graphique exposé. | R1, CLOCK, OBS, RT · 4/4 | 2–3 h |
| E2 | P01–P02 et liaisons transactionnelles, U04–U06 et U09–U10 pour la partie commune. Dessin ciblé U17–U18. Ne pas encore activer la barre. | TX, BIND, MICRO · 7/7 | 2–3 h |
| E3 | U01, U07–U10, gabarit et vraies plaques PATTERN et TRANSPORT, données de lecture. Déclarer TEL-INV et mettre à jour le CSV dès la première lecture. | MEM, COPY, LIVE · 10/10 | 1 h 30–2 h |
| E4 | U07–U08, U11–U12. Grille, articulation, vues CV, pages, courbes réduites, focus et suivi. | PAGE, STROKE, GATE, CV · 14/14 | 2–3 h |
| E5 | U07–U10, U13–U14. Mutation, graine, DRIFT, COMPOSE et DIAG EXPORT. Vérifier isolation, historique et anciens projets. | PITCH, DRIFT, SCOPE, COMPOSE, DIAG, UNDO, ISOL · 21/21 | 2–3 h |
| E6 | U01–U10 et U15–U22 pour la finition, les aides validées, les nomenclatures, la barre, l’Inspector et le montage complet. Adapter les parcours du § 9 ensemble à l’activation. Étendre l’inventaire des lectures et vérifier à nouveau les 21 critères précédents. | BAR, LAY, STYLE, INS, KEY, HELP, COST · 28/28 | 3 h 30–4 h 30 |
| E7 | Rapport documentaire seul. Écarts exacts au verrou, tableaux des résultats, liens vers les preuves et proposition de clôture. | Repasser les 28/28 et la totalité des contrôles conservés. | 1–1 h 30 |

**Total estimé de 14 à 20 heures**, CI comprise hors attente de décision, incident de plateforme ou correction. Les unités communes de compilation, critères, déclarations et inventaires accompagnent l’envoi auquel ils deviennent nécessaires. La présence d’un fichier dans plusieurs envois ne permet aucune intervention supplémentaire hors des fonctions décrites.

À chaque envoi, contrôler le message, synchroniser la seule branche de développement, pousser sans forcer et vérifier qu’ARCH-G4 a démarré sur le SHA exact. Attendre sa fin et celle de R2-B2 quand les chemins le déclenchent. Conserver le verdict GitHub réel, même rouge pour les 19 échecs d’interface historiques. Passage à l’envoi suivant seulement après vérification complète du SHA, des résultats cumulés, du périmètre, des 19 motifs sans aggravation, des témoins, coûts et verrou. Tout contrôle nouveau absent ou en échec, interruption sans verdict, changement non prévu ou dépassement impose une pause et un compte rendu.

## 11. Risques, décisions et suite

| Risque | Prévention et preuve |
|---|---|
| Confondre demande, lecture et édition | Trois origines identifiées, scène A3/A6, sélection 07 et lecture 13. MEM, LIVE et INS. |
| Perdre des visites ou afficher un ancien projet | Deux tours distincts, validité par génération et observation native. OBS, CLOCK, RT et CV. |
| Écraser une restauration ou doubler Undo | Capture au premier geste jusque dans l’alias, un seul chemin de validation. TX, MICRO et UNDO. |
| Masquer une régression dans un échec historique | Comparer les causes et exiger une preuve T5 séparée. Déclarations par fichier et contrôles négatifs d’inventaire. |
| Couper une commande en petite fenêtre ou surcharger l’affichage | Vérification des seuils intermédiaires, des cibles et des invalidations en conditions réelles de dessin. BAR, LAY et COST. |
| Modifier le son, le hasard ou une sauvegarde | Empreintes du moteur, témoins R1, rejet des transformations de versions, T1 à T3, COMPOSE et ISOL. |

**Décisions du propriétaire, 15 décembre 2026.** La validation antérieure « Je valide la maquette V1 » fixe la référence visuelle. La demande « T5 » de 6 h 42 ouvre la phase de plan. Les réponses ci-dessous concernent cette phase uniquement.

1. DIAG EXPORT. À la question du choix entre enregistrer localement le journal technique et reporter la commande, réponse reçue le 15 décembre. « Enregistrer ce journal dans un fichier texte choisi par vous (Recommandé) »
2. Interrupteur général, réponse lue par Claude vers 6 h 58 et consignée dans `e90fdb74`. « Non, la mémoire vide suffit (Recommandé) »
3. Aides supplémentaires FR/EN du § 7, réponse reçue le 15 décembre vers 7 h 12 après publication du plan `33571fee`. « Je valide les textes complémentaires du § 7 (Recommandé) » Cette validation porte uniquement sur les aides.

**Questions fonctionnelles encore ouvertes pour le propriétaire.** Aucune. Le feu vert de réalisation reste distinct de la validation des textes.

**Pour Claude.** Relire notamment la portée fermée S01–S04 et P01–P02, les seuils proposés et la comparaison des échecs antérieurs. Relayer les réponses datées dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Aucun autre arbitrage fonctionnel identifié. Le prochain accord explicite du propriétaire après relecture reste indispensable avant E1.

### Trace de la phase documentaire

Le [passage ARCH-G4 n° 468](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49475898876/job/152312574212) sur `33571fee` a été refusé avec les 19 échecs d’interface connus et **T2-CPU-01 en échec**. Cette mesure est conservée. T1 36/36, T2 20/21, T3 20/20. Les deux comparaisons R1 existantes, les trois contrôles du verrou, INV-01, G-18w, RTSan et son témoin négatif passent. Les contrôles T5 du § 8 sont à réaliser après accord.

Pour Cross Metal à vide, 48 kHz et 512 échantillons, T2 mesure 357,271 puis 353,938 µs en médiane et 846,458 puis 1 056,958 µs au 95e centile, référence puis candidat. Les écarts appariés sont de −0,024614 et +1,973438 point pour des limites de +0,5 et +1. Les 15 autres configurations T2 respectent leurs limites. La série T3 du même passage, même candidat à vide mais référence différente, mesure 401,417 puis 404,875 µs au 95e centile, soit +0,001959 point selon la médiane des sept écarts appariés. Dans le [passage n° 466](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49473373408/job/152298975530) sans différence de code, T2 mesurait 433,458 puis 374,875 µs et −0,589838 point au même centile. Ces chiffres montrent une variation entre séries. Ils ne suffisent pas à établir sa cause.

Aucun nouvel essai du n° 468, aucune modification du produit, du banc ou des seuils. L’envoi suivant consigne la validation reçue et cette trace dans le seul plan. Son verdict sera donné séparément à Claude.

# TENSOR · T5b · Interrupteur de lecture

**16 décembre 2026 · Plan pour relecture par Claude · Aucun code autorisé à ce stade**

[Consigne](CONSIGNE-CODEX-T5B.md) · [Décisions du 16 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Cadrage](CADRAGE-2026-12-14.md) · [T5 validé](T5-RAPPORT.md) · [Règles](../../AGENTS.md) · [Verrou § 11](../V1-DSP-FINAL-LOCK.md). Branche `feature/arch-g4-full-development`, consigne reçue à `9f5e8ec5`.

## 1. Ce que vous entendrez

- **Nouveau morceau, OFF.** Vous jouez au clavier ou depuis Reason. Même une mémoire pleine reste silencieuse. Vous pouvez préparer les notes et les courbes en écoutant le son seul.
- **ON.** TENSOR rejoint la position de Reason. Vous retrouvez les priorités de notes, les quatre interrupteurs de courbes et le jeu de T5. Vous pouvez automatiser le bouton.
- **Retour sur OFF.** La note de TENSOR se relâche. Le clavier continue. Les quatre courbes reviennent à zéro. Toute liaison qui utilise TENSOR, y compris dans Via, cesse d’agir. Vos réglages restent en place.
- **Ancien morceau.** À la première ouverture, ON si une mémoire est remplie ou si la MATRIX contient une liaison TENSOR. Le morceau retient ensuite votre choix. Un preset ne commande jamais ce bouton.

Les réponses reçues pendant la rédaction figurent au § 10. Les § 2 à 9 sont des propositions et des critères avant mesure. Ce document et les deux formats du même dessin constituent l’unique envoi de cette phase. Le propriétaire garde la décision sur l’image, l’écoute et le passage au code.

## 2. Contrat de lecture

### 2.1. Une décision par bloc hôte

Un bloc désigne un appel non vide de `processBlock`. Un lot du séquenceur dure 64 échantillons hôte. Lire une seule fois les valeurs JUCE à l’entrée du bloc, avec la révision du projet. Si la publication est en cours, si la révision a changé ou si l’image correspondante manque, garder ensemble le dernier état accepté, les 46 réglages et l’interrupteur. Ne consommer aucune action de la nouvelle révision avant cohérence. Un rappel vide n’avance rien. Plusieurs écritures avant une prise donnent la dernière valeur observée. Une écriture après la prise attend le prochain bloc cohérent. Si l’hôte découpe son bloc, chaque appel a sa propre prise. Aucune promesse de localisation plus fine dans Reason.

| État accepté | Action au premier échantillon, avant les événements concomitants | Suite |
|---|---|---|
| Initial, OFF → OFF | Aucune attaque, aucune commande TENSOR différée. Appliquer les éditions documentaires et la vue MATRIX sans TENSOR. | Suivre le temps hôte seul. Aucun lot rendu, aucune découpe audio supplémentaire, aucun tirage de lecture. |
| ON → OFF | Couper la contribution des liaisons, actualiser les destinations, retirer une seule fois la tenue d’origine TENSOR, même au milieu d’un lot ou d’un Tie. Annuler le reliquat, le RUN local et les demandes en attente. | Sorties nulles dès cet échantillon. Relâchement normal de la voix. Clavier, événements MIDI du bloc et autres modulations traités dans leur ordre habituel. |
| OFF → ON, hôte en lecture autorisée | Nouveau lot à l’échantillon 0, sur le repère courant et le Pattern demandé, avec la dernière image complète. Appliquer la reprise native de T1. | Respecter la phase, les règles de placement et le minimum de Gate bas. Une attaque seulement si le moteur la produit. Aucun parcours des pas écoulés. |
| OFF → ON, hôte arrêté ou inconnu | Armer sans démarrer. Aucune ancienne commande ne revient. | Attendre le vrai départ hôte ou un nouveau RUN local admissible. L’activation seule ne donne aucune autorisation d’autonomie. |
| ON → ON | Aucun redémarrage, même si l’hôte répète la valeur. | Conserver le reliquat du lot, les changements ordinaires de Pattern, le Swing, les quantifications, les sorties et les priorités de T5. |

**Horloge.** Même sur OFF, relever à chaque bloc le transport du contexte concerné, y compris sans image ni liaison. Suivre PPQ, échantillons, tempo, signature, début de mesure, boucle, saut et arrêt comme `Clock::update/atBatch`. Avancer le repère du nombre exact d’échantillons traités une seule fois, uniquement en lecture. Garder la projection existante quand un repère manque, sans inventer de PLAY. L’horloge locale, les visites, Drift et l’aléatoire de lecture ne tournent pas sur OFF. Ce partage évite une reprise en retard, même après un changement de tempo sans nouveau PPQ.

**Arrêt interne.** Sur un vrai front descendant seulement, faire observer une fois au séquenceur du contexte actif un transport arrêté, avec demande d’arrêt, sans bascule RUN ni Reset. Utiliser `Sequencer::render` et son `restart` natif, sans publier un pas, décompter un lot musical ou avancer le temps. `TensorBridge::release` seul laisserait le précédent PLAY et un Gate privés dans T1. Nettoyer aussi le pont et ouvrir une nouvelle époque d’observation. Ne pas réinitialiser graine, motifs ou origine de Drift. Le premier PLAY après OFF lève une éventuelle pause hôte. Après cette coupure, masquer les valeurs que T1 garde sur Stop jusqu’à la première nouvelle visite effective de chaque piste (progression de `curveObservation(i).event`). Préserver le chemin initial ON de T5 et ses arrêts ordinaires. Voir [transport natif](../../source/tensor/Sequencer.cpp#L675-L777) et [pont](../../source/engine/TensorBridge.cpp#L169-L239).

**Voix unique.** Retirer par couple hauteur et origine. Conserver la pile clavier, vélocités, priorités et CC64, même si les hauteurs coïncident. Si le clavier reprend la main, appliquer la sélection normale sans lui envoyer de Note Off. Reste la possibilité d’un Gate Drone maintenu après la fin de la note émise. Si la pile est vide et la voix encore ouverte appartient à TENSOR, lui appliquer le relâchement ordinaire même dans ce cas. Laisser intact un Drone clavier. Ni Panic de substitution ni coupure du signal de sortie. Les queues d’enveloppe et la mémoire physique du son déjà produit suivent leur cours. Le § 6 distingue ce transitoire de l’identité depuis le début d’un rendu.

### 2.2. Les quatre courbes et la MATRIX

**Repos immédiat, +0,0 exact en UNI comme en BI.** En UNI c’est le minimum, en BI le neutre. Reprendre le zéro de [applyOutputSwitches](../../source/tensor/Sequencer.h), sans rampe ajoutée. Le code de point 32 768 sur 65 535 ne produit pas le zéro bipolaire exact à plein niveau. Aucun point, niveau, mode, masque enregistré ou interrupteur individuel n’est réécrit. Pendant OFF, sorties et masque de lecture exposés à zéro. Au retour, respecter les sorties individuelles et la polarité des nouvelles visites.

Mettre seulement la source à zéro laisserait agir l’inversion UNI, un décalage, une courbe libre ou un Via partiel. Un Via BI à zéro peut encore doser à moitié. **OFF retire du calcul toute liaison dont la Source ou le Via est TENSOR A, B, C ou D**, même à 0 % de Via. Le graphe enregistré reste intact. Les autres sources, dont les commandes envoyées par Reason, restent actives.

Préparer hors audio deux vues fixes de la même MATRIX. Construire la vue OFF comme si les liaisons concernées avaient été supprimées **avant** le calcul d’activité, de budget audio, d’ordre des macros et de destinations. La 17e liaison doit par exemple pouvoir retrouver une place si l’une des 16 disparaît. Garder la vue ON dans l’ordre exact de T5. Publier et retirer les deux sous le même propriétaire. Aucun tri, construction, copie dynamique ou destruction dans le rappel audio.

Au front, sélectionner la vue et transférer par identifiant stable les états des liaisons inchangées avec une correspondance précalculée. Préserver leur lissage, interpolation et compteur de contrôle. Purger les contributions disparues, recalculer depuis les valeurs courantes les destinations affectées, y compris communes et en chaîne par macros, et réamorcer les seuls états dépendants ou nouvellement actifs. Le faire avant la lecture des sources, les enveloppes et les nouveaux événements, sans avancer deux fois le DSP. Vérifier aussi les remplacements de MATRIX pendant OFF. L’interface de câblage conserve la configuration éditable. Le son et les valeurs effectives suivent la vue active.

### 2.3. Interactions

| Situation | Règle prévue |
|---|---|
| RUN, RESET et RESYNC | Sur OFF, commandes indisponibles, rejet à l’entrée et purge à la consommation, y compris action tardive. Aucun RUN local ni RESYNC différé. Réglage Beat/Bar éditable. Si OFF survient pendant une pause, le prochain ON rejoint le transport réel. |
| Panic, CC120, CC123 et pédale | Les sécurités T5 restent prioritaires. Panic conserve sa portée globale, CC123 garde sa règle de réarmement et CC64 reste réservé au clavier. Aucun de ces gestes ne change le bouton. |
| Suspension d’autonomie | Garder le droit d’exécution distinct du choix ON/OFF. En suspension aucune exécution TENSOR, aucune mesure prétendument active. Un retour d’autorisation respecte OFF ou reprend ON selon le transport. Un changement de qualité ne vaut ni commande ni autorisation. |
| Export et retour en direct | Même choix par bloc, deux horloges, deux reliquats et états de coupure séparés. Initialiser chaque export selon T5. Ne jamais publier son curseur en direct. Réconcilier la voix au changement de contexte, appliquer au retour le choix réellement demandé en direct. Aucun arrêt privé d’export ne détruit la position directe. |
| Édition et presse-papiers | Écrire, composer, RANDOM de TENSOR, ALTER, effacer, copier et coller restent disponibles sur OFF sans le rallumer. Ne copier que la mémoire. Avec Follow sans PLAY, cibler le Pattern demandé. Une mémoire épinglée reste la cible. Figer la cible d’un geste, rejeter une capture périmée après restauration. |
| Son et historique | RANDOM sonore, Mutate, Evolve, Init, chargement de preset et banque préservent les 47 valeurs et les mémoires. Garder la protection des liaisons TENSOR par RANDOM, même en Via. Une action manuelle acceptée donne une seule entrée dans l’historique commun et un seul geste hôte. Pas d’entrée pour une valeur inchangée, une restauration ou une automation hôte. Une annulation étrangère ne réécrit pas le bouton. |

## 3. Paramètre et compatibilité

### 3.1. Une seule ligne en fin de registre

| Propriété | Proposition |
|---|---|
| Identité | `TensorEnabled`, StableID `tensor.enabled`, nom hôte et Inspector `TENSOR On/Off`, groupe `tensor`, version et indice de version JUCE 10. |
| Domaine | Booléen discret, deux états 0 OFF et 1 ON, défaut 0, événement sans lissage. Entrée normalisée JUCE sous 0,5 OFF, à partir de 0,5 ON. Sur disque uniquement 0 ou 1 canonique. |
| Portée | Projet, automatisable, sans RANDOM sonore, Learn, verrou de hasard ni destination de MATRIX. Le Programmer de Reason vise ce même paramètre. Aucune entrée CV propriétaire supplémentaire. |
| Indices à partir de zéro | 0–734 son. 735–741 les 7 automatisables de T3 dans leur ordre. 742–780 les 39 autres de T3. **781** après `tensor.curve_d_level`. Total 735 + 47 = 782, dont 8 automatisables dans TENSOR. |
| Identité VST3 prévue | `1612275372`. Calcul sur « tensor.enabled » à partir de 0, multiplier par 31 puis ajouter le caractère en arithmétique 32 bits, garder les 31 bits faibles. Aucun doublon dans la table existante. |

Placer le nouveau booléen après Pattern déplacerait les 39 suivants. L’ajout terminal laisse la projection des 781 entrées égale à l’ancienne par construction. Vérification indépendante prévue sur les octets et dans les deux VST3 réellement chargés. Préserver les trois contrôles de préfixe 735 de T3 (742, 739, 740 lignes) **et** vérifier les préfixes T5 suivants, en-têtes et blancs compris, avant et après deux générations. Chaque fichier gagne exactement une ligne.

| Fichier | Lignes gardées → total | Objet Git du préfixe à `c76bf80` |
|---|---:|---|
| `source/core/ParamTable.inc` | 788 → 789 | `e80f06d83827ddc97ebd3ce30f9593264900d8a6` |
| `tests/core/expected_param_ids.txt` | 785 → 786 | `ae6081433c70725031fda312ec82f3d8d2a3904f` |
| `tests/host/expected_vst3_param_ids.txt` | 786 → 787 | `2ec756ff0a6dc67abd0f520d2267e38f66f23dca` |

Relever par index l’ordre observé, les noms, ParamID, unités, valeurs par défaut, pas et droits d’automation. Comparer les 781 anciens à la référence indépendante et vérifier le dernier. Distinguer les paramètres techniques JUCE du registre du produit, relever leurs positions séparément. Une simple recherche par nom ne démontre pas l’ordre. Le câble CV, les seuils réellement envoyés par Reason et la conservation des affectations dans un morceau du propriétaire seront à essayer en T6.

### 3.2. Lecture, migration et écriture

**Migration à la lecture intégrale d’un ancien projet seulement.** Une mémoire est remplie si, parmi les 16 paires, au moins une chaîne `pattern` ou `curvesCD` validée est présente. Inclure C/D seuls, mémoire non sélectionnée, données hors longueur active et motif stocké au repos. Une liaison est toute route reconnue par `isTensorRoute`, y compris désactivée, verrouillée ou de profondeur nulle. Ce choix conserve aussi les anciens câblages à inversion ou décalage. Ne jamais déduire ON d’une édition, d’un collage ou d’un changement de son dans un projet en cours.

| Entrée | Valeur obtenue |
|---|---|
| Nouveau projet, v1 à v7 | OFF. Garder les migrations antérieures, notamment le mode D2 historique. Une restauration remplace les anciennes données de l’instance. |
| v8 projet | ON si liaison TENSOR en Source ou Via, sinon OFF. Aucune section TENSOR dans ce format. |
| v9 projet | Lire strictement `tensor_begin 1` et les **46** lignes d’origine. ON si mémoire remplie ou liaison TENSOR. OFF si seulement réglages, paramètres d’édition ou section vide au défaut. |
| v10 projet | `tensor_begin 2` et **47** lignes. Le bit explicite l’emporte dans tous les cas, notamment OFF avec mémoire et liaisons, ou ON à vide. |
| Preset, y compris v8 avec MATRIX | Aucune migration d’interrupteur. Ne jamais appliquer de réglage de projet depuis le preset. Refuser les sections de projet v9/v10 par le chemin preset. |

**Écriture minimale proposée.** D’abord isoler le son, les 46 anciens réglages et le document des 16 mémoires. Pour un projet, si un ancien réglage ou le document diffère des défauts, écrire v10. Si tout cela est au défaut, le format ancien sans section ne convient que si la valeur relue selon le tableau est exactement celle demandée.

| Projet sans autre donnée TENSOR | OFF | ON |
|---|---|---|
| Sans liaison TENSOR | v6 ou v7 si topologie coupée | v10, bit 1 |
| Avec liaison TENSOR | **v10, bit 0**, même avec les 16 mémoires vides | v8, bit implicite 1 à la relecture |

Ainsi un aller-retour v8 historique reste identique à auteur égal. Retirer sa dernière liaison en gardant ON impose v10. Repasser aussi sur OFF rétablit v6/v7. Pour un preset, garder strictement le choix T2, v8 avec liaison, sinon v7 si topologie coupée, sinon v6. Aucun `tensor_param` ni donnée de mémoire. Les anciens lecteurs refusent v10, raison de conserver les formats plus anciens partout où ils représentent exactement le projet.

En v10, conserver les 735 lignes sonores. Après `instance`, une seule section, les 46 identifiants historiques ordonnés puis `tensor_param tensor.enabled 0` ou `1`, les mêmes 12 champs et 16 paires indexées, `tensor_end` et `end`. Garder les espaces, entiers et LF canoniques, limite de section de 32 768 octets et toutes les validations de T3. Aucun 47e champ toléré en v9. Vérifier format, portée, données et fin avant publication. Au moindre refus, conserver état, voix, historique, presse-papiers et image antérieurs. Aucun renommage des paramètres v9.

## 4. Interface proposée et choix d’aspect retenu

![Plaque TRANSPORT, OFF par défaut, ON en lecture puis OFF en fenêtre étroite](T5B-MAQUETTE/T5B-TRANSPORT.png)

[Dessin vectoriel](T5B-MAQUETTE/T5B-TRANSPORT.svg) · [Vue entière T5 de référence](T5-CAPTURES/3889727d-TENSOR-V1-1x.png) · [Matrice T5 § 4](T5-PLAN.md). La planche illustre trois cas. Les captures réelles du produit viendront après accord.

- Dans TRANSPORT, placer la touche à **x + 125, y + 6, 110 × 26 points**, soit (821, 90) à 1 440 × 900, 100 %, sans Inspector. Fin à +235, HELP commence à +239. Titre, HELP et toutes les autres cibles gardent leur place.
- Reprendre la touche grise CYBERNETIC DAY, « TENSOR » à gauche, état écrit à droite, repère sombre OFF et centre clair ON. Forme, texte et contraste distinguent les états sans couleur. Conserver la marque de focus, le rôle de bascule et la valeur accessible. HELP reste indépendant.
- Sur OFF, origine et STATUS affichent OFF. PLAY, NEXT, STEP, GATE, état RUN et PLAY dans l’Inspector affichent « — ». RUN, RESET et RESYNC sont grisés. Masquer tête, attentes, visites passées et valeurs de lecture. Conserver le Pattern demandé, EDIT, sélection, notes, points et valeurs originales éditables. Une valeur indisponible ne doit jamais passer pour une nouvelle mesure. Sur ON, attendre une trame directe valide et fraîche avant de repeindre la lecture. Maintenir les règles de péremption de T5.
- Tab suit l’ordre visuel, de LENGTH + à TENSOR puis HELP, inverse en Maj+Tab. Sauter les actions indisponibles, garder la cible visible par défilement. Clic, Espace, Entrée et action accessible passent par le même geste. Alias Inspector, épinglage et retour au défaut OFF passent par la même transaction.
- Matrice complète des 48 cas, 960 × 640, 1 440 × 900 et 1 920 × 1 200, zooms 75/100/125/150 %, Inspector fermé/ouvert, autonomie autorisée/suspendue. Ajouter 1 199/1 200 et 1 279/1 280 physiques, 1 079/1 080 et 1 179/1 180 logiques résiduels. Garder le repli TRANSPORT sous PATTERN, l’Inspector côté/bas et le défilement existants. Au plancher 620, la plaque reste large de 604 points. Vérifier les deux états à 1× et 2×, sans abaisser les minima typographiques.

**Aide choisie par le propriétaire le 16 décembre.**

- FR « Active les notes et les quatre courbes de TENSOR. Sur OFF, le clavier reste actif et les mémoires restent modifiables. »
- EN “Turns on TENSOR notes and all four curves. When off, you can still play the keyboard and edit the patterns.”

## 5. Périmètre fermé du produit proposé à l’autorisation

Base `c76bf801a9046b4a28a27444a31414039852d0a4`. Arbre `source/` `8fe567ba1baabdb1468279d3da6f38b6c87b1b22`, arbre `plugin/` `882f18530cbf3646c35c079de410a76362ed7556`. **10 fichiers source, 2 plugin, 5 ui**. Comparer chaque écart à ces arbres et à la présente liste. Les fonctions de support nouvelles restent locales au fichier qui les décrit. Les noms courts des preuves renvoient au § 6.

| Repère | Fichier | Fonctions et limites de l’intervention | Preuves |
|---|---|---|---|
| S01 | `source/core/ParamTable.inc` | Une ligne générée terminale `TensorEnabled`. Les bornes de `Parameters.h`, le groupe projet et les types en découlent déjà. | REG, HOST |
| S02 | `source/core/StateCodec.h` | `kStateVersion` à 10, commentaire de format et contrat de `PluginState`. Aucun champ persistant en double. | STATE |
| S03 | `source/core/StateCodec.cpp` | `encodeState`, `appendTensorSection`, `readTensorSection`, `decodeState`, validation et prédicat d’écriture selon § 3.2. Distinguer le besoin de section de `hasTensorData` qui doit toujours détecter ON seul. Migrer dans la copie validée. | STATE, BAD, R2 |
| S04 | `source/core/PresetOps.cpp` | `PresetLibrary::load`, diagnostic de section projet refusée. Afficher la version réellement lue au lieu de toujours annoncer v9, conserver le refus et le message v9. Aucun changement de hasard ni d’historique. | BAD, R2 |
| S05 | `source/engine/ModRuntime.h` | `CompiledMod`, vue de calcul fixe OFF, correspondances des routes, destinations et dépendances de macros. Conserver la représentation ON visible des contrôles et la copie immédiate. | MATRIX, RT |
| S06 | `source/engine/ModRuntime.cpp` | `compileModMatrix`, factoriser le calcul d’une vue. Filtrer avant attribution des statuts, slots et ordre. Construire les deux vues et leur correspondance hors audio. | MATRIX, OFF, ON |
| S07 | `source/engine/TensorBridge.h` | `Context`, `Clock`, `beginBlock`, `publishLive` et aides privées de coupure, avance d’horloge seule et validité des quatre sorties. États fixes par contexte. Maintenir l’entrée native des bancs directs. | TIME, RUN, RT |
| S08 | `source/engine/TensorBridge.cpp` | `Context::prepare/beginEpoch`, `beginBlock`, `release`, `advance`, `renderBatch`, `takeFront`. Réutiliser `Clock::update/atBatch`. Distinguer coupure, arrêt ordinaire et suspension. Appliquer les § 2.1 et 2.3. | NOTE, TIME, RUN |
| S09 | `source/engine/Engine.h` | Choix demandé et accepté, vue active, mémoires de transfert fixes, aides privées de transition et de relâchement. Garder les primitives directes de test sans contournement du choix produit. | NOTE, MATRIX, RT |
| S10 | `source/engine/Engine.cpp` | `prepare`, `setProjectParameters/setParameters`, `acceptTensorBlock`, `process/processChunk`, `mergeTensor`, `noteOff/releaseGateIfIdle`, `setModMatrixImmediate`, prise de MATRIX publiée, `updateSources/evaluateModulation`, `publishTelemetry`. Distinguer les 46 valeurs du bit, traiter le front une fois avant le son, basculer aussi lors d’un échange de matrice, garder les découpes MIDI normales sur OFF, invalider la lecture directe sans nouvel accès à distance. | OFF, ON, NOTE, MATRIX, TIME, RT, CPU |
| P01 | `plugin/PluginProcessor.h` | Accesseur de l’état demandé pour l’éditeur et garde de `requestTensorRun/Reset/Resync`. Pas d’accès de la vue au séquenceur. | RUN, UI |
| P02 | `plugin/PluginProcessor.cpp` | Garder dans `processBlock` la prise de révision avant les valeurs et aligner `prepareToPlay/reprepareLocked` sur cet ordre. `makeParameter` construit déjà le booléen JUCE avec la bonne version. `tensorEditTarget/beginTensorEdit/setTensorFollow/copyTensor`, cible du § 2.3. Réemployer `setTensorParameter(TensorEdit…)`, `applyTensorChange/finishTensorChange`, `applyHistory` et les restaurations existantes pour le 47e. Notifications hors verrou, sans écho d’automation. | HOST, RUN, R2, UNDO |
| U01 | `ui/TensorControls.cpp` | `tensorCaption`, borne 22 + 4 × 6 + 1, cas terminal hors DRIFT. `makeTensorControl`, `TensorKeys::paint/userSet/keyPressed/createAccessibilityHandler`, touche et alias. `TensorButton::update/apply` et peinture des actions indisponibles. | UI, HELP, UNDO |
| U02 | `ui/TensorView.cpp` | Constructeur, `layoutTransport/orderControls`, `loadDocument/tick/updateDisplay/paintReadout`. Utiliser `grid_.sync` sans lecture sur OFF, oublier l’ancienne trame et son suivi. | UI, RUN |
| U03 | `ui/MainEditor.cpp` | `MainEditor::timerCallback` et `InspectorPanel::refresh/setTensorPlay`, alias et PLAY indisponible sur OFF, réutiliser les lectures existantes. | UI, HOST |
| U04 | `ui/r2/Labels.inc` | Table générée, ajouter une seule occurrence canonique P2, NEURAL CELL, TRANSPORT. | UI, HELP |
| U05 | `ui/r2/HelpTexts.inc` | Table d’aide compilée, une entrée bilingue après les 1 074 existantes. | HELP |

Les 17 fichiers `source/tensor/` restent figés, comme `source/dsp/`, les algorithmes de composition, la topologie, l’accordage et la banque. Pas de nouvelle télémétrie, de changement dans les trois autres espaces, de nouveau SDK, de modification de l’installateur ou de distribution. Le rapport distinct de phase 2 décrira chaque écart S01–S10 et P01–P02. Le § 11 reste en vigueur jusqu’à une nouvelle décision explicite.

## 6. Dix-sept nouveaux critères avant mesure

Les noms du tableau sont les identifiants complets. Un seul résultat chacun. Chaque ligne exige toutes ses vérifications. Aucune écoute ni mesure n’a eu lieu pour ce plan.

### 6.1. Trois preuves sonores distinctes

Réutiliser le corpus de [T5-R1-01](T5-PLAN.md), sept presets générés par la référence, quatre scènes A–D, 44,1/48/96 kHz, soit 84 rendus par passe. Conserver découpes, événements, queues et options flottantes. Figer les entrées, y compris les graines. Construire chaque témoin à partir d’un export Git indépendant et le lier uniquement à son produit. Pour chaque comparaison, exiger inventaire exact, mêmes longueurs, latences, échantillons stéréo float32 finis **identiques bit à bit**, Init joué non nul. Archiver les SHA-256, localiser le premier octet divergent et détecter un bit inversé dans une copie. Zéro tolérance et aucune égalisation de volume.

| Identifiant | Expérience et critère de réussite |
|---|---|
| T5B-DEFAULT-01 | Nouveau projet intact, aucune mémoire ni liaison TENSOR. Comparer les 84 rendus OFF dès l’ouverture à `755d9a57230781099166fc2dc1ece6fbd22b99f8`, arbre source `967723e8b89662f1e941f36dead02194f87e5777`. Conserver en plus les deux passes ordinaires et pont forcé de T5-R1-01. |
| T5B-OFF-01 | Sur chacun des 84 cas, remplir les 16 mémoires de motifs et A–D non nuls. Câbler les quatre en Source puis en Via avec inversion, décalage et liens vers macros. Garder une modulation sans TENSOR dont une vers OutGain. Comparer chaque passe OFF à la même entrée sans mémoires ni liaisons TENSOR, obtenue en supprimant physiquement ces seules lignes dans la préparation du témoin indépendant `c76bf80`. Même clavier, mêmes notes hôte, même ordre des autres routes. Vérifier aussi le témoin vide candidat. Relancer la scène jouée sur ON et exiger une différence constatée pour les notes seules puis les courbes seules. |
| T5B-ON-01 | Comparer ON avant le premier échantillon à `c76bf80` sur les 84 cas de T5-R1-01 et sur une scène active aux trois fréquences. Employer A3 puis A6, Gate, Tie, silences, Swing, Drift déterministe, notes hôte en concurrence, A–D vers destinations audibles, changement de Pattern, boucle et arrêt. Exiger attaques réellement observées, quatre pistes visitées et effet audible mesurable par différence binaire avec le témoin silencieux de TENSOR. Comparer aussi les événements, hauteurs, dates, lots et sorties. |

### 6.2. Fonctionnement et limites

| Identifiant | Expérience et critère de réussite |
|---|---|
| T5B-REG-01 | Vérifier les six préfixes du § 3, la régénération, les 782 identifiants et noms uniques, le calcul indépendant des ParamID, les domaines, pas, valeurs initiales et la liste fermée 735–741 et 781. Toute permutation, collision ou modification d’une ancienne ligne est refusée. |
| T5B-HOST-01 | Dans le wrapper puis le VST3 réellement hébergé, comparer l’ordre au témoin, automatiser 0, 0,499, 0,5, 0,501, 1, répétitions et deux écritures avant prise. Vérifier valeurs observées par bloc, activation réelle, retour écran, aucune notification parasite, aucune entrée Undo hôte. Vérifier les sept autres automations et les 39 interdictions, avec et sans éditeur, deux instances isolées. |
| T5B-STATE-01 | Relire v1–v9 indépendants et les deux états v10. Balayer les 16 emplacements, chaînes B1/B2/B3/B5/C1, C/D seuls, réglages seuls, liaisons seules en Source et Via, actives et inactives. Vérifier le tableau § 3.2, notamment v8 → ON → OFF → sauvegarde → OFF, ON à vide, OFF rempli et ancien v9 chargé sur une instance déjà active. Comparer données et nouvel encodage canonique au caractère près, puis deuxième relecture identique. |
| T5B-BAD-01 | Refuser doublon, absence, mauvais ordre, mot inconnu, bit hors 0/1, signes, décimales, espaces et fins non canoniques, section croisée v9/v10, fausse portée, octets après fin, chaque troncature et v11. Vérifier la borne 32 768 et le rejet à 32 769 indépendamment de la grammaire. Refuser les projets comme presets. Diagnostic de la bonne version et zéro effet sur un état sentinelle. |
| T5B-NOTE-01 | Front à chacune des 64 positions du lot avec Gate, Tie, Drone, pause, pédale, notes égales et distinctes, priorités dernière/haute/basse, clavier avant, pendant ou après le front. Comparer la voix et l’enveloppe à un relâchement ordinaire de même origine au même échantillon. Zéro tenue TENSOR restante, aucune perte clavier. Vérification du transitoire ci-dessous. |
| T5B-MATRIX-01 | A–D × UNI/BI × Source/Via/les deux, Via à 0/25/100 %, sorties coupées ou ouvertes, courbe libre non nulle à zéro, inversion, décalage, contrôle et audio, lissage, macros en chaîne, destination commune, routes 16/17, remplacement à chaud. Exiger +0 exact et aucune contribution résiduelle dès le front, mêmes statuts de calcul que le graphe filtré, état documentaire identique, restauration ON sans réapparition d’un ancien point. |
| T5B-TIME-01 | Blocs 0, 1, 17, 63, 64, 65, 127, 512 et bloc plus grand que la préparation. Basculer à plusieurs tempos avec PPQ présent puis absent, arrêt, 4/4 et 7/8, saut, boucle, pause et Pattern modifié sur OFF. Comparer position, phase, premier pas, Gate, hauteurs et dates au redémarrage de T1 au même repère. Zéro pas écoulé rejoué, zéro tirage de lecture sur OFF, aucune relance par valeur répétée. |
| T5B-RUN-01 | Matrice des actions du § 2.3. Déclencher aussi RUN/RESET/RESYNC juste avant la coupure, pendant OFF et au retour. Aucune action différée. Vérifier Panic, CC120/123, suspension, reprise d’autorisation, changements de qualité, deux exports identiques de 384 lots intercalés et retour direct sans contamination. Vérifier les restaurations concurrentes, aucune association de deux révisions. |
| T5B-R2-01 | Pour les deux états et les 16 mémoires, rejouer la campagne R2 complète en observant 47 bases, mémoire, génération, notifications, protections Source/Via et état sérialisé du preset. Zéro altération du domaine TENSOR. Réciproquement, une bascule seule ne salit pas le preset et ne change aucun des 735 réglages ni compteur sonore. |
| T5B-UNDO-01 | Son, bouton, édition, copie/collage, RANDOM TENSOR, alias, hôte, annulations et rétablissements alternés. Un geste accepté donne un début, une valeur, une fin et une entrée. Aucun doublon, aucune action pour annulation de geste ou capture périmée. Restaurer les valeurs visées sans écraser les automations étrangères. Cible Follow et cible épinglée vérifiées sur OFF. |
| T5B-UI-01 | Toute la matrice § 4, deux états, deux densités. Position à ±1 point de conversion, zéro collision, coupe ou commande inaccessible. Comparer à T5 les pixels hors touche et indications dont l’état change, dans une scène calée au même lot. Vérifier ordre Tab aller/retour, lecture accessible, souris, clavier, focus, inspection et édition sur OFF, jamais de vieille tête ni de mesure d’export. Captures jointes pour décision du propriétaire. |
| T5B-HELP-01 | Égalité des deux textes approuvés entre CSV, table compilée et bulles, sur les quatre pistes et l’alias. Tester les variantes FR/EN, normal et pire cas. Largeur ≤ 360 px, zéro coupe, repli ou identifiant brut, aucune altération des anciennes entrées et indépendance de HELP par instance. |
| T5B-RT-01 | Sur deux contextes, au moins 100 000 blocs chacun, bascules répétées à chaque bloc, éditions et publications concurrentes, matrice pleine, exports, saturation de file et Panic. Zéro allocation, libération, verrou, attente bloquante ou destruction sur le fil audio. Aucune perte de cohérence. Refaire sous RTSan en arrière-plan avec son témoin négatif. Rapporter séparément chaque exécution. |
| T5B-CPU-01 | Exiger toutes les preuves et limites du § 6.3 sur le produit final, chemin vide OFF et chemins actifs ON. Vérifier le jugement réel des deux ralentissements, les huit remplacements et le coût T5 de l’écran. Aucun PASS déduit d’une campagne partielle. |

**Transitoire de coupure.** Comparer les deux canaux depuis un bloc avant le front jusqu’à la fin du relâchement et de la latence. Pour la note seule, rendre un témoin avec le même historique et le Note Off ordinaire au même instant. Exiger la même suite de bits et de fronts. Avec routage, reproduire séparément dans le témoin la suppression des liaisons concernées au même instant, sans employer l’interrupteur testé. Comparer aussi au relâchement ordinaire, liaison par liaison, le maximum de la différence absolue entre échantillons consécutifs autour de la coupure (un bloc de chaque côté), sans hausse acceptée au-delà du relâchement correspondant. Garder les extraits et dates du plus grand saut. Si le retour immédiat d’une modulation crée un excès, arrêter et soumettre le cas avant tout lissage ou changement du son. L’écoute finale appartient au propriétaire.

### 6.3. Charge et garde-fous

Appliquer [la méthode T5](T5-MESURE-CPU.md) avec la règle Mac de [l’étape C](CONSIGNE-CODEX-T5.md). T5B-CPU-01 vérifie les mesures existantes sur ce candidat, sans troisième juge. T2-CPU-01 et T3-CPU-01 gardent chacun 16 cas, 48/96 kHz × 64/512 × Init/Cross Metal × vide/charge. Références historiques à vide, relecture précalculée contre voie active ou image en charge. Preuve des octets, puis sept paires alternées, 256 blocs de chauffe et 2 048 mesurés par série. Médiane des sept écarts appariés, en points de temps de bloc, avant arrondi.

| Charge | Médiane maximale | 95e centile maximal |
|---|---:|---:|
| Vide | +0,5 | +1 |
| Active | +2 | +5 |

Pour chacune des deux statistiques, largeur des cinq valeurs centrales des références R ≤ L et des différences D ≤ 2 L. Premier essai valide définitif, même en échec. Six essais complets maximum par cas non valide, surcoût total borné à 12 min selon la méthode. Huit cas de remplacement et 114 688 prises T3 séparées. CPU-NEG-01 impose deux refus valides des deux limites, retard ≥ 100 µs sur Cross Metal, 48 kHz/64. Aucune autre activité lancée pendant `compare.py`. Archiver tous les essais. Aucun nouveau passage pour effacer un FAIL valide.

Conserver [T5-COST-01](T5-PLAN.md) sur la vue active, 30 ticks de chauffe puis 300 à 30 Hz, KEYS et CV A, 1 440 × 900 à 100 % et 960 × 640 à 150 %. Médiane ≤ 8 ms, 95e centile ≤ 16 ms. Sur 30 ticks stabilisés, au repos au plus une invalidation propre, masqué zéro invalidation et zéro reconstruction. Pendant la lecture, conserver les interdictions de reconstruction et de repeinture globale. Vérifier aussi le repos OFF. Toute régression documentée bloque la suite.

## 7. Inventaire fermé des adaptations historiques

**91 identifiants distincts dans 44 fichiers existants de tests**. Les trois tableaux comptent les modifications de données d’entrée, de bornes, d’attentes, de diagnostics et de pilotes, une fois par identifiant. Les annexes qui parcourent déjà la table et les contrôles d’infrastructure sont distingués au § 7.4. Base de lecture, [dernier relevé T5](PASSAGES-MAC/26bdeda1-1/resultats.txt). Toute adaptation sera déclarée par fichier et raison dans [REMISE-EN-ORDRE-CI.md](../REMISE-EN-ORDRE-CI.md) avant le passage. Aucune tolérance augmentée, aucun contrôle retiré, une seule émission de chaque résultat.

« Activer » signifie rendre explicite ON pour retrouver le scénario qui jouait implicitement sous T5, avant son premier bloc et hors du comptage des gestes. Les témoins sans TENSOR restent au défaut. Ne pas ajouter un tirage dans les suites historiques. Une borne de 46, 781 ou 7 décrivant le passé reste en place pour son témoin, avec vérification distincte du nouveau cas. Pour les séries 735 avec Source ou Via TENSOR, le témoin v8 DAW reçoit le ON implicite sans nouveau tirage. Ajouter son homologue OFF v10. Pour les séries 781, vérifier les octets v9 avec l’écrivain historique indépendant, puis la lecture par le candidat et sa réécriture selon le § 3.2. Conserver les mêmes projections preset et les anciennes séries sans liaison.

### 7.1. Cœur, VST3 et comparaisons · 34 identifiants, 22 fichiers

| Chemins sous `tests/` | Contrôles | Fonctions, ancienne → nouvelle attente et invariants |
|---|---|---|
| `core/expected_param_ids.txt` | REG-ID | Liste lue par `testRegistry` de test_g4.cpp inchangé. 781 → 782 dans le même ordre, ajout unique `tensor.enabled Bool 10`. Conserver les 22 v1. |
| `host/expected_vst3_param_ids.txt`, `host/HostTests.cpp` | G-22 | Table et `main`, 781 → 782, ajouter la paire § 3. Conserver la correspondance par nom, exiger aussi l’ordre hôte et 47 indicateurs au lieu de 46, 8 vrais aux seuls indices prévus et 39 faux. |
| `core/test_g43_d2.cpp` | D2R-01 | `testD2Regenerative`, 735 + 46 → 735 + 47. D2 aux indices 695–700 inchangés. |
| `core/test_g43_z.cpp` | ZC-01 | `testZ`, même extension du total, Z 701–702 et anciennes énumérations identiques. |
| `core/test_r2t.cpp` | RT-FMVOL-01 | `testFmVolumeRegistry`, même extension du total, FM Volume reste le dernier sonore à 734. |
| `core/test_state.cpp` | G-03a, G-03b | `testDefaultAndRoundTrip/testRefusals`, garder 300 historiques et 300 v9, ajouter 300 v10 à 782. Versions futures 10 → 11 en conservant le faux v10 incomplet, 16 → 17 refus sans effet. Presets limités à 735. |
| `core/test_g4_features.cpp` | ST-01, ST-03, G-15c | `randomState/testStateV2`, 300 par série 33/37 sources, 735/781 conservés, plus 782 avec bit indépendant. 23 → 24 refus dont faux v10 et futur 11. `testBoundsExtended`, garder les 200 sons et les 200 avec TENSOR actif de deux secondes, ajouter le nouveau domaine séparément, gains ≤ 0 dB et mêmes gardes. |
| `core/test_engine.cpp` | G-15 | `testBounds` et préparation `tensor_bounds`, idem 200 + 200 de deux secondes, suite aléatoire identique, activer les 200 TENSOR. Ajouter des bascules sans remplacer ces rendus. G-15b garde ses 22 v1. |
| `core/test_g41_audit.cpp` | AUD-01 | `runAuditTests/auditTensor`, 772 → 773 effets mesurés dont 46 → 47 TENSOR, 9 exceptions, zéro muet. Activer les 46, borner les 24 DRIFT à D Level, éviter un cinquième canal. Pour le dernier, même clavier non nul et séquence active, comparer les deux états avec le seuil historique. |
| `core/test_tensor_state.cpp` | T2-STATE-01 | `formats/roundTrip`, 576 allers-retours v8 conservés. Représenter le projet v8 avec liaison par ON, preset sans bit. Tester en plus OFF explicite v10, retrait du dernier lien ON puis OFF pour les retours v7/v6. Conserver les faux v9/v10 et ajouter futur 11. |
| `core/test_tensor_project.cpp` | T3-REG-01, T3-SEED-01, T3-STATE-01, T3-BAD-01 | `table/registry/run/playback`, 46 v9 + 1 v10, 781 → 782, 7/39 → 8/39. Activer les vecteurs, conserver 262 144 paires, retenue et 6 × 2 × 512 lots. `complete/clearProject/section/roundTrip/historicalStrings/stateTests/badTests`, conserver le corpus v9 indépendant, 267 différences isolées, 300 tirages, 2 070 refus dont 1 663 troncatures. Ajouter v10, 3 cas isolés du bit en plus des 267, 300 tirages, 16 mémoires, variantes des sections et tous les rejets v10. Distinguer v8 implicite et OFF explicite. |
| `core/test_tensor_voice.cpp` | T2-NOTE-01, T2-TIE-01, T2-VOICE-01 | `Voice::prepare`, activer. Préserver hauteurs extrêmes, durées et Gate, Tie et ruptures, enveloppes, 108 confrontations et 128 touches. |
| `core/test_tensor_offline.cpp` | T2-OFF-01 | `Run::Run`, activer. Deux exports de 384 lots et retour direct, mêmes notes et reliquats. |
| `core/test_tensor_safety.cpp` | T2-SAFE-01, T2-RT-01 | `Bench::Bench`, activer. Conserver les 1 024 événements, CC, pédale, Drone, Panic, 400 lots, masque 15 et zéro opération interdite. |
| `core/test_tensor_mod.cpp` | T2-MOD-01 | `Instance::Instance`, activer. Préserver les 73 728 points, 64/16, quatre interrupteurs individuels et écart ≤ 10⁻⁶. |
| `core/test_tensor_playback.cpp` | T3-PAT-01, T3-RT-01 | `Machine::Machine/pairedImages`, activer. 16 mémoires, 8 218 lots, 382 attaques, 196 générations et 640 publications conservés. |
| `tensor-integration/render.cpp` | T2-R1-01, T3-R1-01, T5-R1-01 | `render/EmptyPass::observe`, préserver pour chaque référence 84 cas normaux au défaut OFF et 84 à pont vide réellement forcé en ON, avec contrôles des lots et découpes. Témoins `b4d73b8`, `1a049546` et `755d9a5`, mêmes presets et bit corrompu détecté. |
| `tensor-integration/cpu.cpp` | T2-CPU-01, T3-CPU-01, CPU-NEG-01 | `runSeries/Images`, vide par défaut OFF, chemins actifs et témoins correspondants ON, y compris relecture, image, stable, remplacement et ralentissement. Choisir avant la boucle de mesure. Zéro changement du chronométrage, juge, ordre ou limites § 6.3. |
| `tensor-integration/reference.cpp`, `tensor-integration/compare.py`, `tensor-integration/drivers.cmake` | T2-REF-01, T3-REF-01 | `version8/version9`, `states` et appel principal, `sbd_add_comparison_drivers`. V8 projet à liaison côté candidat avec ON implicite, mêmes octets. Garder les 388 témoins, 16 refus v8 par `b4d73b8`, 16 v8 croisés avec `1a049546`. Les 16 v9 distincts viennent désormais de `c76bf80` et restent refusés atomiquement par `1a049546`. Les faire migrer par le candidat. Vérifier en plus les refus v10 par `c76bf80`. Isoler les définitions de compilation par version. |

### 7.2. Processeur et interface commune · 36 identifiants, 12 fichiers

| Chemins sous `tests/` | Contrôles | Fonctions, ancienne → nouvelle attente et invariants |
|---|---|---|
| `wrapper/WrapperTests.cpp` | G-18w, G-06w, G-21w, G-22w, UI-01w | `realtimeCampaign/testRealtimeAndLatency`, conserver campagnes 735/781, 8/8 notes avec ON, ajouter 782, zéro allocation, latence inchangée sur quatre fréquences et deux blocs. `testState/testIdentity/testUiCoherence`, v10 et futur 11 en plus des anciens, 781 → 782, 46 → 47 titres et identifiants, 28 → 29 visibles, trois tailles et 112 sélections plus la nouvelle. |
| `wrapper/TensorTests.cpp` | T2-HOST-01, T2-STORE-01, T2-UI-01 | `checkTransport/checkKeyboard`, activer les parcours joués, garder le clavier seul, événements 17/143, découpe 17 + 47 et 16 vides. `testTensorStore`, activer avant RUN et conserver ON dans l’état témoin v8 à liaisons seules, masque 12, 8 liens et preset v8 intacts. Ajouter la variante projet OFF v10. `testTensorInterface`, activer les observations de polarité. |
| `wrapper/TensorProjectTests.cpp` | T3-HOST-01, T3-EDIT-01, T3-STORE-01, T3-AIDE-01, T3-R2-01, T3-R3-01, T3-UNDO-01 | `typed/Machine::prepare/playback/history/Bench/allTargets`, 44 → 45 paramètres isolés plus paire de graine, 54 à 128, 256 changements PLAY et 32 rappels actifs. `document/legacy/run/restore`, v9 lu et v10 écrit, v8 avec liaison ON, 47 notifications suivies, une par valeur changée. `testTensorProjectHelp`, 46 → 47, 184 → 188 variantes bilingues. `filled/Witness/combinations/tensor_project_r3::run/reset/chronology/checkTensor/budget`, 47 bases et 782 indices. Préserver 558 tirages, 160 Evolve, 12/63 liens, 129 actions et 64 Mio. |
| `wrapper/Ui04Tests.cpp` | UI04-INV, UI04-COV, UI04-INACT, UI04-BIND, UI04-ALIAS, UI04-NAV, UI04-CLIP | `tensor_host_access::expected/verify/testUi04Coverage`, 781 → 782, 46 → 47 hôte, 54 → 55 alias au total. Par piste 22 → 23 communes + 6, 11 → 12 booléens, 9 choix et 71 options. 74 → 75 états, 296 → 300 dans TENSOR, 2 084 → 2 088 sur 40 contextes. 80 → 84 retours supplémentaires, 84 verrous sonores inchangés. `testUi04Layout`, 960 vues, 261 sélections conservées, 1 376 → 1 424 cibles TENSOR sur 48 vues. Isoler l’ajout des 20 484 historiques et des 646/68/36 défauts connus. |
| `wrapper/B204Tests.cpp` | P1-APPLY, B204-APPLY | `testB204Application/visit/record/explore`, 296 → 300 états TENSOR, 46 → 47 commandes et alias, 52 → 53 libellés de paramètres avec variantes, 104 options et 64 actions/navigation inchangées. P1 reste à 424. Table 3 187 → 3 188, P2 +1. Préserver à part les 4 absences, 17 non appliqués et 46 hors table. |
| `wrapper/B205Tests.cpp` | AX-01, AX-03 | `testB205Accessibility/axCheck`, 781 → 782 titres, rôles et valeurs, 2 084 → 2 088 états, 46 → 47 hôte. 28 → 29 visibles sur 48 vues. Zéro écart TENSOR de focus ou d’accessibilité. |
| `wrapper/B206Tests.cpp` | TEL-INV, TEL-SRC | `telemetryInventory/testB206Telemetry/tapTensor`, activer pour les mesures. 89 historiques + 2 T5 = 91 lectures dans 13 fichiers, 55 champs inchangés. Vérifier RUN, Gate 112/127, NEXT, RESYNC, fraîcheur à 29 et péremption à 30. Aucune lecture audio ajoutée. |
| `wrapper/CoverageTests.cpp` | COV-R1 | `testCoverageR1`, DRIFT limité à 757–780, nouveau cas terminal. 46 → 47 identités, une touche de plus par vue. Conserver les 432 contextes historiques et les 48 de TENSOR, 288 menus et 48 Panic. |
| `wrapper/NeuralCellTests.cpp` | NC-G | `testNeuralCellIntegration`, 11 → 12 bascules par contexte et 43 → 44 identifiants distincts sur les 48 contextes TENSOR (15 + 12 + 17). Vérifier séparément les 48 cellules nouvelles, toutes visibles et lisibles. |
| `wrapper/R2B2Tests.cpp` | ID-UNIQ, LBL-TABLE | `testR2B2Foundation`, 781 → 782, registre 74 + 69 inchangé. Garder séparément les empreintes des 2 957 et des 230 lignes, vérifier les dix champs de l’unique ajout P2. Total 3 188 dont 47 commandes TENSOR, 6 variantes, 104 options, 74 autres. 641 options globales, P2/P3 2 763 → 2 764. |
| `wrapper/R2OTests.cpp` | MO-DND-01, MO-POL-01 | `testR2ODragDrop/tensorPolarity/testR2OPolarity`, 966 → 987 refus de dépôt (47 × 21), activer pour les deux masques, mêmes valeurs à 10⁻⁶ et anneau à 1 px. |
| `wrapper/R2PTests.cpp` | RP-TXT-01, RP-FIT-01 | `testR2PText/checkBubbleFit`, 1 074 → 1 075 textes, 781 → 782 paramètres, 8 sondes de plus sur quatre pistes et deux modes. Garder le conflit ui.bar.presets et les 44 absences historiques à part. 3 916 + 380 + 4 = 4 300 bulles au lieu de 4 296, plafond 360 px. |

### 7.3. Onglet T5 · 21 identifiants, 10 fichiers

T5-R1-01 est déjà compté au § 7.1.

| Chemins sous `tests/` | Contrôles | Fonctions, ancienne → nouvelle attente et invariants |
|---|---|---|
| `t5/Playback.cpp` | T5-CLOCK-01, T5-OBS-01, T5-RT-01 | `Player::prepare/rt::exportAndStop`, activer les scènes jouées, conserver réattaque de 54 à 128, quatre observations et 2 × 100 000 blocs, Panic et suspension. |
| `t5/Transactions.cpp` | T5-TX-01 | `playAdvances/callbacks`, activer sans geste du banc, PLAY 2 → 5 reste vérifié sans ajouter d’Undo. |
| `t5/Controls.cpp`, `t5/Main.cpp` | T5-BIND-01 | `table/Pair::binding/committed/bindTest` et message du banc. 46 → 47 commandes et alias, 14 → 15 booléens, 17 entiers, 15 choix, 104 options, 7 → 8 gestes automatisables (début, valeur, fin pour 735–741 et 781, valeur seule pour les 39 autres), indices de graine 748/749 intacts. Comparaison pixel des 735 conservée. |
| `t5/Memories.cpp` | T5-MEM-01, T5-COPY-01, T5-LIVE-01 | `choices/boundary/copy/live`, activer la lecture des 16 mémoires et le suivi avant les prises, sans changer l’édition épinglée, les cibles ou la fraîcheur. |
| `t5/Grid.cpp` | T5-PAGE-01, T5-STROKE-01, T5-CV-01 | `follow/frozen/visits/drawings`, activer pour les visites et déplacements, deux pages, quatre courbes, deux tours, quatre calages temporels conservés. |
| `t5/Composition.cpp` | T5-PITCH-01, T5-DRIFT-01 | `Generation::init`, activer pour entendre et observer les séquences. Conserver tirages et les 24 seuls réglages de Drift. |
| `t5/History.cpp` | T5-UNDO-01, T5-ISOL-01 | `chronology/soundEdits/isolation`, 781 → 782 écouteurs, 46 → 47 bases comparées, v9 historique lu et v10 écrit, v7 et protections identiques. Activer les scénarios avec transport. |
| `t5/Support.h`, `t5/Editor.cpp` | T5-LAY-01, T5-STYLE-01, T5-INS-01, T5-COST-01, T5-KEY-01, T5-HELP-01 | `Fixture::scene` dans Support.h, `reference/targets/layTest/styleTest/insTest` dans Editor.cpp, activer le témoin V1 de lecture A3, NEXT A6, pas 13, sélection 07. 28 → 29 visibles dont 8 Micro, 46 → 47 alias, aucun canal E. Le coût reprend cette scène par Support.h sans modifier Cost.cpp. `keyTest`, accessibilité et parcours avec Tab supplémentaire. `Checks::corpus/registry/helpTest`, 46 + 1 commandes, 184 → 188 variantes, 1 075 entrées, garder les 56 patrons et cinq lignes. |

### 7.4. Contrôles entraînés sans réécriture de leurs assertions

- **LOCK-ST-01** garde 1 406 paramètres relus au bit près, les deux projections comptent automatiquement 156 → 158 ajouts au défaut. **LOCK-ST-02, LOCK-OFF-01, ST-02** gardent formats minimaux, historiques et 40 v1, avec OFF par défaut. **G-21** parcourt 781 → 782 par la borne existante. G-20a, G-20 et G-19h conservent leurs objets. Ces quatre derniers avec G-22 forment les cinq épreuves VST3 en annexe.
- **T2-CLOCK-01, T2-TR-01, T2-CV-01 et T3-PLAY-01** exercent directement les primitives natives. Maintenir leurs entrées et exigences. Même principe pour T2-RND-01/02, T2-FP-01, T3-RNG-01, T3-SCOPE-01 et T3-COPY-01. Préserver les 36 T1 et leurs empreintes. Garder G-18, G-18rt et G-18rt-neg et les contrôles T2/T3 instrumentés.
- **AUT-05, AUT-07, RI-TIP-01/02/03, TRK-MAP, UI04-DECO et UI04-OPS** gardent leurs parcours dynamiques ou de choix. La touche booléenne n’ajoute aucune liste ni option. Relever les dénominateurs constatés avant/après, aucune omission d’une cible historique. T5-MICRO-01, T5-GATE-01, T5-SCOPE-01, T5-COMPOSE-01, T5-DIAG-01 et T5-BAR-01 conservent leurs critères propres.
- **INV-01** vérifie en plus la bijection des 17 producteurs T5b et de leur portée. Les décomptes de la barrière sont au § 8. Conserver les lignes distinctes des 19 échecs historiques, les motifs et les sous-totaux historiques. Les nouvelles observations sont comptées séparément, sans masquer le verdict global. Garder la trace des succès éventuels.

## 8. Nouveaux bancs, outils et preuves à prévoir après accord

**50 chemins dans `tests/`**, soit les 44 du § 7, les cinq nouveaux ci-dessous et l’inventaire existant. Les identifiants sont répartis une seule fois entre producteurs. Les témoins indépendants ne produisent pas de deuxième résultat homonyme.

| Fichier sous `tests/` | Fonction prévue |
|---|---|
| `t5b/Audio.cpp` | Entrée audio sans JUCE, scénarios NOTE, MATRIX, TIME, RUN et RT du § 6, compteurs, mesures au front et témoin d’arrêt indépendant. Même exécutable pour le volet instrumenté. |
| `t5b/Editor.cpp` | Entrée JUCE dédiée pour REG, HOST, STATE, BAD, R2, UNDO, UI et HELP. Charger les deux bundles isolément, enregistrer l’ordre comparé, capturer les vues et vérifier les transactions. |
| `t5b/Render.cpp` | Pilote commun lié séparément à la référence et au candidat. Export des cas, témoins sans liaison et actifs, événementiel et fichiers binaires des trois preuves sonores. Ne référencer le 782e que côté candidat. |
| `t5b/run.py` | Après les campagnes t2 et t5, lire leurs preuves et leurs statuts. Lancer et contrôler chaque sous-processus. Vérifier DEFAULT, OFF, ON et CPU, réunir les 5 + 8 + 4 résultats, refuser absence, doublon, surplus, troncature, sortie anormale ou échec. Conserver entrées et détails hors du journal agrégé. |
| `t5b/check-inventory.sh` | Vérifier les 17 producteurs et leur inventaire dans les deux sens, collecteur et barrière sur copies altérées, succès témoin puis refus pour chaque anomalie. Conserver les contrôles T2/T3 et T5. |
| `expected_results.txt` | Ajouter uniquement les 17 couples de portée `t5b`. 658 → 675 entrées, dont les 246 core, 340 wrapper, 36 tensor, 8 t2 et 28 t5 intactes. |

**Autres fichiers techniques, liste fermée.**

| Fichier | Point d’intervention |
|---|---|
| `tools/gen_params.py` | Déclaration terminale booléenne et garde de préfixe avant écriture. Régénérer S01 et `docs/generated/PARAMETERS.md`. Les deux tables témoins restent indépendantes du générateur. |
| `tools/gen_ui_labels.py` | Lecture des ajouts, validation et émission de U04. Garder les 230 T5, statut et empreintes inchangés. Valider séparément une ligne T5b P2 de `docs/TENSOR/T5-LABEL-ADDITIONS.csv`, avec la date réelle d’autorisation. 46 → 47 paramètres, 104 options. `ComponentIds.inc` inchangé. |
| `tools/r2p_gen_texts.py` | Ajouter les deux textes du § 4 dans une entrée distincte de `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv`. Utiliser `tools/r2p_gen_help_inc.py` sans le modifier pour produire U05 en temporaire. Vérifier l’ajout seul et conserver tous les choix et omissions historiques. `HelpLines.inc` inchangé. |
| `CMakeLists.txt` | À côté des tests T5, déclarer la cible audio T5b sans JUCE, options strictes des bancs, activation dans la construction instrumentée et exécution séparée. |
| `cmake/Plugin.cmake` | Cible JUCE pour l’éditeur, mêmes définitions, polices et bibliothèques de test. Compiler séparément la variante hôte de `Editor.cpp` avec ses propres modules JUCE et `JUCE_PLUGINHOST_VST3=1` comme `subdestruckt_host_tests`. Charger chaque version dans un processus distinct pour exclure la réutilisation d’un module de même identité. Aucune modification du binaire de distribution pour les besoins d’un banc. |
| `tools/passage-mac/passage-mac.sh` | Export propre, vérification des préfixes, quatrième référence, appel des bancs et inventaires, contrôle annexe hôte, ajout du journal et du code de sortie à la barrière, protection de la nouvelle portée, contrôles d’effectif et empreintes des binaires. Décrire les ajouts dans `tools/passage-mac/README.md`. |
| `.github/workflows/arch-g4.yml` | Sous réserve du feu vert explicite de T5b, ajouter les préfixes, la référence nécessaire à l’échange d’états, l’inventaire et le volet RTSan séparé. Conserver les jobs et tests actuels, leur barrière, le témoin négatif et le lancement à chaque envoi. Aucun verdict GitHub substitué au Mac. |

**Références.** Dans les deux lanceurs, vérifier commit et arbres du § 5 avant l’export de `c76bf80`. Reprendre `tests/tensor-integration/drivers.cmake` pour T5b après l’inclusion particulière de `tests/t5/CMakeLists.txt` pour T5. Distinguer `T5B_REFERENCE` du candidat dans `sbd_add_comparison_drivers`. Dans `reference.cpp`, faire également produire hors audio les séries aléatoires v9 du § 7 avec les graines et l’ordre historiques. Ne pas ajouter d’écrivain v9 à la production. Produire le pilote d’états et de rendus du témoin et le VST3 de référence sans toucher à son arbre. Passer cette référence à `compare.py` pour l’échange d’états, sans changer ses décisions CPU. Garder les trois références antérieures sans leur injecter les déclarations du nouveau produit. Le lanceur Mac garde ses trois témoins antérieurs et en ajoute un quatrième. ARCH-G4 ajoute `c76bf80` à ses témoins T2/T3 pour la lecture croisée, sans déplacer la campagne T5 du Mac.

**Mac du propriétaire, seul juge.** Appliquer intégralement [l’étape C](CONSIGNE-CODEX-T5.md) et [AGENTS.md](../../AGENTS.md). Une ligne au [registre](PASSAGES-MAC/REGISTRE.md) avant chaque passage. Machine, commit, six empreintes Git, empreintes des binaires, archives brutes et tentatives CPU conservées. Relevés `resultats.txt`, `cpu.txt`, `machine.txt` et `empreintes.txt` dans `docs/TENSOR/PASSAGES-MAC/<sha>-<numéro>/`, archive non écrasée dans `~/DEV/SUBDESTRUCKT-PASSAGES-MAC/`. Exiger T1 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 sur le candidat final, les trois LOCK et le § 6.3. Zéro nouvel échec, doublon ou absence. Aucun changement de `tests/known_failures.txt` ni de `tools/check_results.sh`.

- Avant la barrière, charger le VST3 Release local sans l’installer. Exiger `out/host.log`, code 0, synthèse complète et cinq PASS uniques G-20a, G-20, G-22, G-21, G-19h. Exécuter directement l’inventaire T5b en plus de l’inventaire global. Conserver la règle de signalement d’INV-01 propre au Mac.
- Ajouter la paire `out/t5b_tests.log` et `out/t5b_exit.txt` à la barrière. Synthèse attendue « t5b_tests : 17 controles, 0 echecs, 17 criteres rapportes ». En comptant les deux annexes actuelles FM-INTERACTIONS et INV-01 et les cinq lignes d’hôte, le bilan complet passe de 660 à 682 résultats. Distinguer le refus brut de la barrière et le bilan Mac. Dans ce dernier, si et seulement si un cas CPU historique est déclaré non concluant par le juge existant et que toutes les autres preuves sont conformes, propager à T5B-CPU-01 le même motif et la même sortie Mac 2. Garder les deux lignes FAIL brutes. Tester sur copie le refus de tout motif isolé, divergent, technique ou de dépassement valide.
- **RTSan sur GitHub en arrière-plan.** Garder G-18rt, le refus attendu G-18rt-neg et les trois résultats de `t5_audio` dont T5-RT-01. Exécuter séparément le binaire T5b instrumenté et exiger ses cinq PASS uniques dont RT, synthèse exacte et code 0, sans violation. Relever numéro et verdict disponible, signaler si non exécuté ou incomplet. Ne jamais présenter le résultat normal comme un verdict RTSan.
- Les passages antérieurs n’autorisent aucune reprise d’un FAIL valide, d’une différence de signal ou d’un témoin mal jugé. Pour une mesure CPU non concluante seulement, vérifier l’isolement puis trois passages maximum par commit, tous inscrits. Toujours conserver le premier résultat et le diagnostic.

## 9. Envois envisagés après autorisation

**Trois envois, environ 8 à 12 heures au total**, hors attente de décision et diagnostic d’un blocage. Les deux derniers passages T5 ont pris 907 et 897 secondes. Prévoir ici 25 à 45 minutes par passage, comprises dans les durées, pour l’hébergement et la quatrième construction. Le présent envoi documentaire est distinct.

| Envoi | Contenu et condition de sortie | Durée estimée |
|---|---|---:|
| 1 · Références et mesures à 781 | Préparer dans les lanceurs les six préfixes, l’export indépendant de `c76bf80` et les contrôles VST3 complets. Dans les pilotes § 7.1, ajouter la production indépendante v9 et la comparer aux 16 états encore écrits par le candidat T5. Conserver toute la campagne T5 et ses anciens décomptes. Aucun changement de produit. Passage Mac obligatoire car les pilotes de tests changent. | 1 h 30 à 2 h |
| 2 · Interrupteur complet à 782 | D’abord écrire les vérifications §§ 6–8, les déclarations et les témoins, puis registre, état, vues de MATRIX, pont, moteur, processeur, interface, aides et inventaires. Un seul envoi de produit pour éviter de publier un registre à 782 sans sa commande, sa migration ou sa protection audio. Passage Mac complet, captures et rapport. Déclencher le volet RTSan séparé avec cet envoi. | 6 à 9 h |
| 3 · Clôture documentaire | Rapprocher les six empreintes du passage 2, l’archive et le diff depuis `c76bf80`. Joindre bilan complet, défauts et premiers refus éventuels, vérification disponible de RTSan et proposition d’amendement. Pas de nouveau passage si les six empreintes sont identiques. | 30 min à 1 h |

Pour chaque envoi mesuré, commit local, passage du commit exact, relevé et registre dans un second commit de documents puis publication commune après conformité. Vérifier le départ d’ARCH-G4 sur chaque tête envoyée, sans attendre sa conclusion. À chaque publication et arrêt, compléter `docs/TENSOR/T5B-RAPPORT.md`, rapport distinct du verrou, avec les preuves, comparaisons, refus et diagnostics. Captures PNG 1× et 2× dans `docs/TENSOR/T5B-CAPTURES/`, nommées par commit mesuré. Les tableaux du § 7 ont valeur de périmètre maximal sous réserve de la décision spécifique du § 10. Ni T6, ni installation, ni nouvelle référence protégée sans décision du propriétaire.

## 10. Décisions et questions au propriétaire

Le 16 décembre vers 10 h 01–02, le propriétaire a validé T5 et demandé la préparation du plan, le défaut OFF, la coupure des courbes et le pilotage hôte. [Journal du chef de projet](../DA-CYBERNETIC-DAY/DECISIONS.md). Voici les réponses directes du 16 décembre pendant la rédaction, à reporter au journal par le chef de projet. La consigne présente limite l’envoi à ce document et à la maquette.

| Question de fond | Choix résumés | Réponse du propriétaire |
|---|---|---|
| À la réouverture d’un ancien morceau enregistré avec une mémoire TENSOR remplie, quel réglage souhaitez-vous retrouver ? | ON pour conserver la lecture d’origine (Recommandé) / OFF pour appliquer le nouveau défaut | « ON pour conserver la lecture d’origine (Recommandé) » |
| Pour l’aspect du bouton TENSOR ON/OFF, la proposition entre TRANSPORT et HELP, en gris avec l’état écrit à droite, vous convient-elle ? | Conserver cette proposition / Demander une retouche | « Conserver cette proposition » |
| Quand une courbe TENSOR dose une autre modulation dans la case « Via », que doit faire OFF ? | Couper toute la liaison concernée (Recommandé) / Laisser la source agir sans le dosage de TENSOR | « Couper toute la liaison concernée (Recommandé) » |
| Pour le plan T5b, souhaitez-vous conserver cette aide du bouton ? Textes FR et EN du § 4. | Conserver ces deux textes / Revoir les textes avant le code | « Conserver ces deux textes » |
| Pour un ancien morceau sans aucune mémoire remplie, mais dont la MATRIX utilise TENSOR, certaines liaisons peuvent encore agir sur le son. Quel réglage souhaitez-vous à la réouverture ? | ON pour préserver aussi ces anciens sons (Recommandé) / OFF dès que toutes les mémoires sont vides | « ON pour préserver aussi ces anciens sons (Recommandé) » |

La recommandation ON pour les anciens morceaux protège la lecture d’origine et les liaisons qui agissaient même au repos. Celle de couper toute la liaison Via évite de laisser sa source principale agir soudain à pleine intensité. La réponse du propriétaire détermine ces deux comportements.

### À décider après relecture de Claude

**1. Autorisez-vous le code de T5b dans les seules limites de ce plan, y compris S01–S10, P01–P02 et les ajouts de vérification à ARCH-G4 ?**

- [ ] Oui, selon ce plan (Recommandé)
- [ ] Demander une révision du plan
- [ ] Garder T5 en l’état

**2. Pour T5b seulement, souhaitez-vous reconduire les trois règles de correction de T5 avec les limites ci-dessous ?**

- [ ] Oui, aux conditions ci-dessous (Recommandé)
- [ ] Corriger uniquement les défauts du code neuf
- [ ] Arrêt et rapport à chaque refus

Ces trois autorisations ont expiré à la clôture de T5. Leur reconduction serait limitée aux conditions des [décisions de 1 h 39, 6 h 50 et 7 h 30](CONSIGNE-CODEX-T5.md) du 16 décembre, transposées ainsi.

1. **Banc neuf de l’envoi en cours.** Seulement avant première conformité, pour une contradiction démontrée avec le plan approuvé ou T1 figé. Citer le texte, le fichier, la ligne et les deux assertions. Exiger une vérification au moins aussi forte.
2. **Contrôle oublié.** Uniquement si le seul changement de nombre de paramètres ou d’automatisables empêche un contrôle absent du § 7 de parcourir la même catégorie. Ajustement minimal de borne, table ou effectif sur le modèle de son voisin. Garder les anciennes attentes sur leur préfixe et les résultats antérieurs. Aucun changement de scénario, format, seuil, motif ni tolérance sous cette règle. Déclarer avant passage le fichier, la ligne, les deux expressions, la raison et la décision datée mot pour mot. Compter l’ajout au rapport.
3. **Défaut du produit neuf non publié.** Corriger uniquement son code dans le périmètre approuvé, sans toucher au contrôle révélateur. Donner valeur mesurée, cause, fichiers et correction.

Nouveau commit et passage pour toute correction. Conserver chaque refus et son archive. Arrêt au troisième refus d’un envoi, en cas de doute, contradiction, extension, minimum typographique menacé, anomalie d’un produit déjà publié, régression audio, FAIL CPU valide, témoin mal jugé ou différence de signal. Aucun assouplissement de la barrière, du juge, des critères ou des listes. Claude relit chaque adaptation et peut invalider l’envoi et les suivants. Sans reconduction explicite, ces exceptions ne s’appliquent pas.

**État de cette phase.** Plan et maquette seulement. Aucun code, aucun passage Mac, aucune manipulation de l’installateur. Prochaine décision après relecture de Claude.

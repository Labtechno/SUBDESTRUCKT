# U1 · 7 et 8 — Renommage et liste fermée des changements proposés

[Plan](../U1-PLAN.md) · Pour le futur code seulement, sous réserve de réponse et de validation du plan. Ce manifeste est une limite, sans obligation de réécrire un fichier si son comportement suffit. Arrêt et rapport avant toute autre cible ou toute autre fonction de produit. Les noms des nouvelles unités indiquent leur rôle prévu.

## 7 · Envoi N isolé, noms des enveloppes

| Avant | Nom affiché après accord | Identifiant stable de la source et préfixe des paramètres |
|---|---|---|
| ENV WT | ENV 1 | `env.wt` |
| ENV FM | ENV 2 | `env.fm` |
| ENV AUX1 | ENV 3 | `env.aux1` |
| ENV AUX2 | ENV 4 | `env.aux2` |

AMP reste AMP. Pour chaque famille, les treize suffixes sont `delay`, `attack`, `hold`, `decay`, `sustain`, `release`, `curve`, `loop`, `trigger`, `sync`, `attack.curve`, `decay.curve` et `release.curve`. **52 noms de paramètres et quatre noms de sources.** Aucun remplacement global de WT, FM, de leur banque, de leur moteur ni des identifiants. Le propriétaire a autorisé cette portée nominale. L’application reste subordonnée au feu vert sur A1 et à la vérification proposée en Q9b. Q8 porte sur le calendrier des aides.

1. Partir d’un arbre [§ 12 du verrou](../../V1-DSP-FINAL-LOCK.md) identique à `d1f7f359`. Vérification documentaire effectuée sur `28bd2f09`, arbre `source/` = `6ccf720cbe47854663e5d57e7118642a1a1862bf`, arbre `plugin/` = `c2086c9fe2556532861b8a1a475095006c0ab23c`, identiques à cette référence. Archiver le différentiel de N séparément du travail graphique.
2. Préparer les contrôles de noms et les doubles empreintes ci-dessous. Modifier uniquement les quatre chaînes d’`ENVELOPES` dans `tools/gen_params.py` pour la partie générée et les quatre champs d’affichage de `kSources`. Double génération indépendante, comparaison octet par octet. Pas de modification manuelle des fichiers produits. Reporter les noms dans le catalogue actif, les aides et les titres accessibles. Rechercher d’anciennes occurrences visibles, y compris au clavier et dans les menus d’assignation. Ne pas réécrire les maquettes, décisions, rapports datés, générateurs de manuels archivés ou documents historiques.
3. Énumérer les 782 paramètres, 735 du son et 47 TENSOR. Comparer à la référence l’index, le symbole, l’identifiant stable, la version, les types, valeurs, unités, défauts, pas, modulation, domaines, automatisabilité, choix et groupes. Seul le champ nom des 52 lignes autorisées diffère. Pour chaque source, même clé, même index et mêmes propriétés. Pour le VST3, comparer les ID numériques dans le même ordre, y compris les entrées additionnelles du banc hôte. Les deux fichiers attendus d’ID restent inchangés. Lire les noms longs et les noms tronqués fournis à l’hôte et contrôler la liste d’automatisation de Reason sur une copie de morceau.
4. Relire dans les deux sens les états vierges, historiques, TENSOR désactivé/actif, les presets usine et les témoins contenant chacun des quatre groupes en source, en VIA et en destination. Comparer la représentation persistée canonique, les paramètres, routes, captures, courbes, mémoires et résultats de chargement, y compris refus. Même restitution audio binaire sur le corpus du § 10 à paramètres, événements et graine identiques. Une différence, même minime, arrête l’envoi.
5. Verser `docs/REFONTE-UI/U1-NOMS-RAPPORT.md`, relevé de passage et proposition d’amendement dans `docs/V1-DSP-LOCK-AMENDEMENTS.md` et `docs/V1-DSP-FINAL-LOCK.md`, avec les deux arbres, les 56 champs, les invariants et le verdict. Validation explicite du propriétaire avant tout déplacement du verrou ou changement de référence dans `AGENTS.md`. Pour toutes les pages, le témoin sonore reste `d1f7f359`.

### Les doubles empreintes ne peuvent pas être remplacées à l’aveugle

Les contrôles de préfixe portent aussi sur les noms. Les valeurs suivantes sont des **prévisions calculées en mémoire** en substituant seulement les quatre préfixes des champs nom dans la table existante. Aucun générateur ni essai du produit n’a été lancé. Les vérifier indépendamment au moment de N.

| Lignes de ParamTable.inc | Objet Git historique → projeté | SHA-256 historique → projeté |
|---|---|---|
| 742 · 735 paramètres | `b24d3152ef31fea2cdf6d863f1c1399fdf973361` → `0015d8e0b6504c6b59c3128998e64f93029f5d3b` | `11a1da17c324c88e05b9366bc595892bf108ce35ed6bed0663ef91a858b58ea3` → `03b4d64e701c3a56ee5920676d81c42e1b9f2a5a0cfa0a6baad32cf760ca15be` |
| 788 · 781 paramètres | `e80f06d83827ddc97ebd3ce30f9593264900d8a6` → `9cdc13c737a3cfaf7129272e847acefaae07655e` | `b7ae4196656b399f1c6626416e2370763e6bb91b395e01f76aead592f00dd4dc` → `203d46eb7272503c3c100ef431609a6b69a1be13713ac58d4e04db8bd9ccabe9` |

Vérifier **à la fois** le nouveau préfixe brut et l’ancien après inversion limitée aux 52 couples exacts ID/nom dans une copie de contrôle. Refuser substitution absente, en double, inattendue ou hors champ. Contrôler aussi les 789 lignes complètes, SHA-256 attendu `505741d015e3f0dc384ee52b9a8326f0ccc1880d049296fdb82f615991b72633`, sans changement du dernier paramètre. Les quatre contrôles des listes d’ID historiques sont conservés sans retouche. Le générateur, l’outil Mac, le contrôle T5b et ARCH-G4 doivent rester d’accord. Si l’adaptation des garde-fous est refusée, N reste en attente.

## 8 · Produit futur

**Version du 18 décembre après les neuf compléments.** Le [lot moteur 1](../U1-MOTEUR1-DOSSIER.md) vient séparément avant A0. Ses six chemins sous `source/` et ses six fichiers de banc ont leur propre liste fermée. Ils ne sont jamais modifiés dans A0–A7. Pour A, les deux fichiers ci-dessous restent réservés au renommage A1. Les huit lectures réelles remplacent les replis correspondants du plan initial seulement après validation du lot moteur. Les autres pages n’ajoutent aucun prélèvement. Le calendrier de l’étude ne constitue pas un feu vert.


**Deux fichiers dans source/ et aucun dans plugin/.**

| Fichier | Modification permise dans N seulement |
|---|---|
| `source/core/ParamTable.inc` | Troisième champ des 52 entrées `SBD_PARAM` nommées ci-dessus, généré par `gen_params.py`. |
| `source/core/ModMatrix.cpp` | Deuxième champ des quatre lignes de `kSources` lu par `modSourceName`. Algorithmes, motifs et clés intacts. |

**29 chemins dans ui/**, dont 7 inclusions nouvelles. Trois ajouts au périmètre initial, lignes 27 à 29. Les chemins ci-dessous sont relatifs à `ui/`. Les fonctions de raccord sont limitées aux responsabilités indiquées. Pour chaque fonction neuve, la liste des opérations et liaisons est fermée par [COMPOSANTS](COMPOSANTS.md) et [INVENTAIRE](INVENTAIRE.md).

| Nº | Fichier | Fonctions ou blocs visés |
|---|---|---|
| 1 | `SoundDesignV2.cpp` | `SoundDesignView2`, constructeur, `showTab/syncTabs/numSubContexts/subContextName/showSubContext`, `locateText/findControl/revealParam`, `cancelGestures/refreshState/background/minimumSize/minimumHeightFor/resized`. Conserver les six adresses et la variante à cinq si MATRIX n’est pas exposée. Reprendre `buildEngines/buildCross/buildProcess/buildModule/buildModulation` et leurs dispositions listées aux lignes 22–26. Dans N, uniquement `envNames`. |
| 2 | `Components.h` | Déclarations de variantes locales `ContinuousControl`, `SynapticTrack`, zones, choix discret et état de geste. `BoundControl` et contrat `ParamLink` inchangés. |
| 3 | `Components.cpp` | `shortLabel` pour retirer uniquement le préfixe numérique des quatre ENV dans N. `ContinuousControl`, rendu, zones corps/valeur/levier, `mouseDown/Drag/Up`, fermeture, appui clavier pour le poussoir. `SynapticTrack`, dessin, cible, glissement, clic et clavier du rotatif B. Conserver le type détecté par l’inspecteur, le réglage fin, la molette, le menu et l’anneau existants. |
| 4 | `FmInteractionPanel.h` | Membres et déclarations de la grille, des choix de nœud et de la sélection, sans nouvelle commande de son. |
| 5 | `FmInteractionPanel.cpp` | Constructeur, `StructurePreview`, `rebuild/resized/refresh/updateSelection/selectSlot/makeDepth/syncOutput/previewStructure/applyStructure/cancelGestures`, raccord du réseau et des titres. Réutiliser `hostConnect/hostActivate/hostLinkMenu/connectSelected/removeSelected` sans altérer leur action. |
| 6 | `NeuralViews.h` | `NeuralView`, déclaration de rendu et de zones locales réservées aux deux réseaux U1. |
| 7 | `NeuralViews.cpp` | `NeuralView::setScene/resized/paint/mouseMove/mouseDown/mouseDrag/mouseUp/mouseDoubleClick/keyPressed` pour les seuls hôtes U1. Ne pas déplacer les tracés ni les cibles d’ENGINEERING. |
| 8 | `MatrixPage.h` | Déclarations de vue, séparation, taille et accès de sélection, `stackedHeight` et observation des zones de liste. Pas de changement de la structure d’une liaison. |
| 9 | `MatrixPage.cpp` | `Impl`, ligne, suppression du formulaire supérieur et des bascules, `syncAdvanced` pour la carte toujours disponible, `accepts/rebuildRows/rebuildScene/rowsHeight/relayoutTable/paintRows`. `refresh/resized/stackedHeight/paintOverChildren/selectLink/revealRow/rowVisible/closeGestures/helpAt`. Faces des menus, `cellMenu/cellMenuChosen`, fonctions `host…` des câbles et de la pastille, carte et courbe. Conserver filtres, édition, transactions et messages de refus. |
| 10 | `ModEditors.cpp` | N, `kEnvNames` et titre de `TimeEnvelopeEditor::setEnvelope`. M, habillage de `TimeEnvelopeEditor::paint`, zones de `CurveHandle` et de `LfoScreen` aux dimensions du cadre, `shapeChanged/setCurve`. Garder lois, conversion et zoom. |
| 11 | `CurveEditors.cpp` | N, `EnvelopeEditor::paint`, noms seuls. M et X, adaptation locale du tracé de `PointCurveEditor::paint` à son cadre, sans changer l’édition ni ses autres utilisateurs. |
| 12 | `SoundDesignView.cpp` | N, initialisation du sélecteur d’enveloppe du constructeur historique `SoundDesignView`. Conserver `ZOrderDisplay::refresh` et sa note accessible comme source de référence, sans refaire cette vue. |
| 13 | `EngineeringView.cpp` | N, décision « Partout (Recommandé) », **seulement** la chaîne d’aide locale de `envelopeDelays_.setTooltip` du constructeur `EngineeringView`. La page est hors lot. Aucun autre texte ni geste dans cet espace. |
| 14 | `HelpBubbles.h` | `Gest`, les quatre lignes de geste de [TEXTES](TEXTES.md), interface de fournisseur existante. |
| 15 | `HelpBubbles.cpp` | `gestures/spotFor/compose`, branchement des références et des états U1, pas de réécriture du choix de langue ou de l’aide globale. |
| 16 | `r2/HelpTexts.inc` | Génération des noms et phrases approuvés uniquement. |
| 17 | `r2/HelpLines.inc` | Génération des lignes de geste approuvées uniquement. |
| 18 | `r2/Labels.inc` | Génération des noms complets et occurrences visuelles validées, contrôles et choix distincts. |
| 19 | `r2/ComponentIds.inc` | Génération des nouveaux identifiants de navigation, d’action et d’état, en ajout seul, sans réaffecter un ID historique. |
| 20 | `u1/Displays.inc` | Nouveau. Fonctions de lecture, horodatage, invalidation, préparation par lots et libération des seuls profils autorisés au [§ 2](AFFICHAGES.md). Lire le canal validé du lot moteur 1 à la visibilité, fermer à la sortie, jamais de commande CAPTURE. Préparer hors audio les cinq aperçus sur copies privées. |
| 21 | `u1/Components.inc` | Nouveau. Tracé des écrans et étapes, vignettes, cartes, sous-onglets, mesure et focus. Porte les seules conditions de [PERTINENCE](PERTINENCE.md) nécessaires au dessin. Rendu des éléments communs, sans changement des composants hors U1. |
| 22 | `u1/Wavetable.inc` | Nouveau. Construction et `layoutWavetable`, banque, carte, repères, choix de l’onde, branchement X/Y et chaîne Z, étapes de jeu. |
| 23 | `u1/Fm.inc` | Nouveau. Construction et `layoutFm`, liaison au panneau F1, règle F2, scène et paires PAN/LVL F3, rôle de chaque OP. |
| 24 | `u1/Cross.inc` | Nouveau. `layoutCross/layoutCrossGrid`, sélection par slot, leviers et poussoirs, BUS et choix des quatre modes. |
| 25 | `u1/Process.inc` | Nouveau. `layoutProcess/layoutChain/layoutSafety`, cartes par type, ordre, module sélectionné, sortie et actions existantes. MORE dans les trois chaînes, quatrième onglet FULL CHAIN et les trois accès directs. |
| 26 | `u1/Modulation.inc` | Nouveau. `layoutModulation/layoutEnvPlate/layoutLfoPlate/layoutRndPlate`, états de vignette, destinations, éditeurs uniques et ATK/REL. Retrait de `showOpts/lfoOptionsShown` après accord sur les contrôles. |
| 27 | `MainEditor.cpp` | A2, dans le constructeur de `MainEditor`, uniquement la limite minimale de `setResizeLimits`, de 960 × 640 à 1 440 × 900. Initialisation déjà à 1 440 × 900 et plafond 2 560 × 1 600 conservés. Toutes les pages, aucun changement de la barre ni de `layoutContent`. |
| 28 | `FlowPanel.h` | A5, dans `FlowPanel`, déclaration de la présentation FULL CHAIN, des neuf zones de choix et des trois accès d’onglet. Conserver les accès aux données et les preuves de cache. |
| 29 | `FlowPanel.cpp` | A5, `workflowScene/paintWorkflow`, `FlowPanel::rebuild/resized/paint/stageAt/stageBox/mouseMove/mouseDown`. Répartir les deux parties et les états selon P4, sans changer `FlowReader::read`, l’ordre du son ou les autres utilisateurs. Conserver les invalidations locales, le repos et le mode OFF. |

### Limites supplémentaires des lignes 1 à 26

- **A0–A2** · A0 établit les accès sur copie, sans modifier la taille. A1 remplace également les seuls noms dans l’aide de secours d’ENGINEERING. En A2, lignes 1, 14 à 22 et 27, adapter navigation et géométrie des pages refondues au minimum général. Aucune variante compacte nouvelle, ni pile approuvée implicitement. Aux zooms et avec l’Inspector, vérifier le rectangle réellement disponible avant validation. Lignes 20–22, W6, Z3, pastilles de Z5 et T2 et ligne conditionnelle de SPECTRAL.
- **A3 et A4** · Lignes 4 à 7 et 23 pour les cibles des opérateurs. S’il y a recouvrement, centres espacés horizontalement d’un diamètre plus 4 px autour du centre commun, par numéro. Ne changer ni PAN ni LVL par cet écart. Au glissement, seule la boule tenue suit le pointeur, les autres reprennent leur place. Coulisses inchangées. Lignes 20, 21 et 24 pour la prise X4 et la démonstration X2.
- **A5** · Lignes 1, 20, 21, 25, 28 et 29. Dans `SoundDesignV2.cpp`, `buildProcess/buildModule/moduleHeadHeight/processHeight/layoutProcess/stackProcess`, membres `Module::grip` et six créations de poignées Y2 à retirer. Pas de suppression de source. `refreshState/background`, raccord du flux, libellé et description accessible, raccourcis vers type ou onglet. Dans `u1/Process.inc`, conserver les 54 réglages MORE, partager une seule prise P3 entre écrans et placer la légende de CAPTURE corrigée.
- **A6** · Lignes 1, 10, 11, 20, 21, 26. Dans la construction, la mise à jour et le placement de la plaque LFO, retirer uniquement le compteur local `links_`. Ne pas supprimer la classe de compteur de MATRIX. Gérer L4, R2, R4, R6, l’illustration E4 et les dix réglages simultanés du LFO.
- **A7** · Lignes 6 à 9, 11, 20 et 21. `MatrixPage::Impl` et les fonctions de la ligne 9 retirent la création supérieure, CARTES et EDITER / REPLIER. Maintenir le choix source puis destination en dernière ligne, SETTINGS, compteur et édition Custom. VIA à 88 px, liste de 616 px. Dans la scène et les zones de `NeuralView` réservées à MATRIX, groupes « + {N} more », câble vers le groupe, défilement dans la famille, maintien de la sélection, démonstration M4 à droite. Aucun changement de réseau dans ENGINEERING.
- **Transversal** · Lignes 14 à 19 seulement au fil des pages pour les aides, libellés, identifiants et gestes de [TEXTES](TEXTES.md). Pour chaque page migrée, utiliser les seuls composants et raccords de page 1 à 3 et 20 à 21 nécessaires. Aucun autre fichier de production prévu.

Les inclusions des pages sont rattachées à `SoundDesignV2.cpp`, les utilitaires communs ne sont inclus dans d’autres unités U1 que selon leurs besoins, avec définitions internes sans doublons. Les accès de télémétrie de ces inclusions doivent être recensés dans TEL-INV. Le balayage actuel de `B206Tests.cpp::uiFiles` ne lit que les extensions cpp et h. L’étendre explicitement aux sept fichiers nommés, vérifier que le même appel n’est pas compté deux fois. Sans preuve d’exhaustivité, arrêt. Les composants partagés optent pour U1 seulement sous SOUND DESIGN actif. Hors minimum du constructeur, la barre, la navigation générale, `Views.h`, PERFORMANCE et TENSOR restent intacts.

### Tests, outils et dossiers de preuve après feu vert

| Cibles fermées | Modification envisagée |
|---|---|
| `tests/wrapper/`, les 26 fichiers du [§ I](CONTROLES.md#i--liste-fermée-des-bancs-à-adapter-après-accord) | Noms et fonctions détaillés dans le tableau lié. Repérage, inventaire, géométrie et seules clauses documentées en [J](CONTROLES.md#j--décisions-du-18-décembre), plus raccord des nouveaux contrôles dans la suite normale de `WrapperTests.cpp`. Aucun point d’entrée local de circonstance versé. |
| `tests/t5b/Editor.cpp` | `registry`, double contrôle de préfixes T5B-REG-01 décrit au § 7. |
| `tests/wrapper/U1Tests.h` | Nouveau, fonctions de vérification des 22 critères du § 10, dont les six du § 2. Données de contrôle construites indépendamment de la vue. |
| `tests/expected_results.txt` | Ajouter uniquement les identifiants U1 effectivement exercés, portée wrapper. 340 + 22 = 362 à terme. Avant chaque envoi, annoncer le nombre et les intitulés du nouveau sous-ensemble. Aucun succès d’attente. |
| `tools/gen_params.py` | `ENVELOPES` et contrôles des deux préfixes avant écriture. |
| `tools/gen_ui_labels.py` | Lecture des ajouts U1 selon le dispositif d’ajout existant, substitution des seuls noms d’enveloppes dans les colonnes affichées et emplacements concernés, émission des labels et ID. R1 et ajouts historiques intacts. |
| `tools/r2p_gen_texts.py` | Blocs enveloppes et aide des délais, FM, MODULATION, PROCESS et MATRIX. Nouvelles entrées et statuts après validation. Utiliser `tools/r2p_gen_help_inc.py` sans le modifier pour les deux sorties. |
| `tools/passage-mac/passage-mac.sh` | `check_prefixes` selon N. Dans la vérification d’effectifs, conserver 340 anciens résultats wrapper et exiger en plus le nombre exact de résultats U1 activés à chaque étape. Ne modifier aucun verdict, plafond, historique ou essai CPU. |
| `.github/workflows/arch-g4.yml` | Uniquement les deux contrôles de préfixe ParamTable du bloc de génération, lignes 70 et 73 à la référence, à doubler dans N selon § 7. Aucun changement de déclenchement, aucun travail ou contrôle désactivé. |

Soit **29 fichiers de tests** en incluant l’inventaire et l’en-tête neuf, plus quatre outils et un workflow. Toute modification d’attente est déclarée, fichier et cause, dans `docs/REMISE-EN-ORDRE-CI.md`. Le registre `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` n’est alimenté que si nécessaire après accord cité mot pour mot et daté. `tests/known_failures.txt` n’est jamais une cible.

**Documents actifs de référence et preuves envisagées**, outre le rapport et les deux pièces du verrou du § 7, le journal des décisions et les deux registres ci-dessus.

- `docs/generated/PARAMETERS.md` régénéré, `docs/REFONTE-UI/U1-LABEL-ADDITIONS.csv` pour les seuls ajouts approuvés, `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv` et `R2P-LIGNES.csv` du même dossier. L’inventaire daté et le lexique actuel gardent la correspondance ancienne/nouvelle.
- `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv` pour les lectures UI permises, sans déplacer une lecture scellée. Voir TEL-INV. Si le propriétaire valide une nouvelle disposition, la citer dans `docs/DA-CYBERNETIC-DAY/DECISIONS.md` avant le changement qu’elle autorise.
- `docs/REFONTE-UI/U1-RAPPORT.md` pour le suivi des envois et les relevés des critères nouveaux. `docs/TENSOR/PASSAGES-MAC/REGISTRE.md` et relevés par empreinte et essai dans son dossier selon la procédure existante. Pas de binaire, de session Reason personnelle ni de chemin privé dans le dépôt. Tous ces travaux appartiennent à la phase suivante.

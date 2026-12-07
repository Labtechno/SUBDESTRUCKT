# Comparaison des maquettes et de l’intégration — 7 décembre 2026

La réalisation c7d06a0 ne peut pas être déclarée visuellement conforme aux maquettes. Les grandes familles de commandes ont été reprises, mais leurs proportions, leur hiérarchie et plusieurs compositions ne l’ont pas été suffisamment. Il s’agit d’un écart d’intégration, pas d’une validation de la fidélité obtenue.

## Portée et méthode

Comparaison du 7 décembre 2026 : onze maquettes originales 1536 × 1024 et onze captures existantes du véritable éditeur JUCE sous Linux, généralement 1440 × 1000, issues de la livraison c7d06a0. Aucune nouvelle capture Mac/Reason n’a été produite. Les images sont intactes, affichées à largeur comparable sans déformation ; les dimensions, presets et sélections diffèrent. L’audit porte sur la composition et la lisibilité, sans score pixel à pixel ni verdict de performance.

## Référence qui fait foi

- Les onze images listées ci-dessous constituent désormais la référence visuelle prioritaire de ces onglets : disposition, proportions, hiérarchie, matériaux et lisibilité. Les anciennes formulations « organisation seulement » ne permettent plus de s’écarter librement de leur présentation.
- MATRIX utilise la dernière maquette avancée, pas la première variante.
- Les décisions fonctionnelles explicites ultérieures restent applicables : zoom manuel indépendant des enveloppes, adaptation automatique du seul réseau MATRIX en cas de débordement, suppression des poignées d’assignation de MODULATION et de l’onglet ENGINEERING → MODULATION.
- Les textes imparfaits d’une image générée, les nombres illustratifs et les états de preset ne justifient pas de faux paramètres, de fausses mesures ou de connexions fictives. Les fonctions existantes doivent être conservées.
- PERFORMANCE n’est pas réauditée ici. Cette comparaison porte sur les six pages SOUND DESIGN et les cinq pages ENGINEERING demandées.

## Écarts communs

- Échelle : navigation, titres et commandes sont généralement trop petits ; la priorité des commandes principales se perd.
- Composition : des groupes voisins dans les références sont empilés, des zones importantes sortent du cadre, tandis que d’autres restent presque vides.
- Lecture du parcours : les cartes, étapes, flèches et explications ne jouent plus suffisamment leur rôle.
- Matière : les textures diagonales et rainures répétées dominent plusieurs panneaux, alors que les références de ces pages ont des surfaces plus calmes. Il faut ajuster leur intensité à ces images, sans inventer une nouvelle direction artistique.
- Traitement : bordures, reliefs, graphes et boutons reprennent le thème général mais pas la finesse et la hiérarchie des références.

## Comparaison des onze onglets

### 01 — WAVETABLE : Écart majeur

[Maquette](maquettes-sound-design/WAVETABLE-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/01-wavetable.png)

**Repris :** Les trois familles choisir/parcourir, transformer et accorder/doser sont présentes.

**Écart :** La hiérarchie des commandes disparaît : X/Y/Z restent minuscules, ZA et ZB sont empilés au lieu de former deux cartes parallèles. Les cartes secondaires et les relations graphiques manquent. De grandes surfaces restent vides.

**À corriger :** Reprendre les proportions des trois colonnes ; donner leur place dominante à X/Y et Z ; encadrer AXE X/AXE Y, ZA/ZB, accord, caractère et niveau ; restituer les relations du parcours.

### 02 — FM : Écart majeur

[Maquette](maquettes-sound-design/FM-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/02-fm.png)

**Repris :** Réseau, commandes communes, matrice et quatre opérateurs sont regroupés.

**Écart :** Le réseau occupe trop de place en hauteur et en largeur ; les commandes communes et la matrice sont comprimées. Les quatre opérateurs ne forment pas les cartes lisibles de la maquette. La partie VERS LE MIX dépasse la fenêtre capturée.

**À corriger :** Rééquilibrer le bandeau réseau/commun/matrice ; afficher la matrice avec des en-têtes de lignes et colonnes ; réaliser quatre cartes OP alignées dont le niveau, le panoramique et le mute restent visibles au format cible.

### 03 — CROSS : Écart critique de composition

[Maquette](maquettes-sound-design/CROSS-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/03-cross.png)

**Repris :** Les groupes WT→FM, bus, FM→WT et CROSS AUDIO existent dans l’implémentation.

**Écart :** Dans la capture 1440 × 1000, les groupes sont empilés sur toute la largeur. La matrice de retour est coupée et CROSS AUDIO sort du cadre. La lecture simultanée des deux directions et les schémas de liaison de la maquette sont perdus.

**À corriger :** Rétablir WT→FM et bus à gauche, la matrice complète à droite, CROSS AUDIO en bas ; corriger le seuil de disposition et la hauteur utile. Le parcours doit être visible sans faire défiler cette page au format cible.

### 04 — PROCESS : Structure proche, présentation insuffisante

[Maquette](maquettes-sound-design/PROCESS-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/04-process.png)

**Repris :** Trois chaînes et une colonne de sortie/actions restent reconnaissables.

**Écart :** Le signal flow devient un bandeau de petits textes, les étages ont une hiérarchie faible et la colonne de sortie manque de lisibilité. Les séparations et les flèches ne rendent pas le parcours aussi évident.

**À corriger :** Rendre le chemin du signal lisible, renforcer les titres et les cartes d’étages, identifier nettement SORTIE & ACTIONS et PRE/POST.

**Limite de comparaison :** La capture utilise davantage de modules actifs et d’autres algorithmes que la maquette. Cette différence de contenu n’est pas, à elle seule, une erreur de présentation. Les contrôles contextuels et les poignées Y2 autorisées doivent être conservés.

### 05 — MODULATION : Écart majeur

[Maquette](maquettes-sound-design/MODULATION-ORGANISATION-REFERENCE.png) · [Capture intégrée](preuves-workflow/05-modulation.png)

**Repris :** Cinq enveloppes à gauche, quatre LFO à droite ; zoom manuel individuel intégré.

**Écart :** La hauteur des graphes absorbe la page. Random, Chaos et Followers sont partiellement hors cadre. Les cartes LFO et les titres sont moins distincts ; les commandes de zoom sont trop discrètes.

**À corriger :** Rétablir les cinq lignes d’enveloppes compactes, les quatre cartes LFO en grille et les sources secondaires visibles en bas ; donner aux commandes de zoom manuel une place lisible.

**Limite de comparaison :** Cette image précède la demande de zoom manuel. Ajouter −/+, la durée visible et Tout voir ponctuel, sans cadrage automatique, demeure une exigence explicite. Le zoom automatique de MATRIX ne s’applique jamais aux enveloppes.

### 06 — MATRIX : Écart majeur de hiérarchie

[Maquette](maquettes-sound-design/MATRIX-AVANCEE-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/06-matrix.png)

**Repris :** Cartes en deux colonnes, réseau à droite, accès TABLE et éditeur avancé.

**Écart :** Les filtres visibles de la maquette deviennent un menu. Les cartes perdent leur numéro et la flèche source→destination. Le réseau utilise une liste de destinations fines, au lieu des grands repères de domaines. L’éditeur avancé a une hiérarchie et des axes moins explicites.

**À corriger :** Restituer les filtres directs, l’identité et le sens des cartes, le panneau avancé et les repères lisibles du réseau. Préserver toutes les routes, les fonctions et la sélection ; adapter la présentation des domaines sans masquer les connexions.

**Limite de comparaison :** La capture principale a huit routes et l’éditeur fermé ; la maquette en illustre six et montre l’éditeur ouvert. La capture complémentaire 12-matrix-advanced.png montre l’éditeur avec 64 routes : elle sert à examiner ses composants, pas à comparer équitablement la densité du graphe. Il manque une capture avec mêmes routes, sélection et panneau ouvert.

### 07 — FM NETWORK : Écart majeur

[Maquette](maquettes-engineering/FM-NETWORK-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/07-fm-network.png)

**Repris :** Outils à gauche, réseau central et focus à droite.

**Écart :** Les outils et titres sont tassés en haut, laissant une grande colonne décorative vide. Le focus est un écran sombre étroit au lieu de la grande carte claire. Les nœuds, valeurs de liaison et légendes sont beaucoup plus petits.

**À corriger :** Reprendre les proportions des trois zones, les groupes TOPOLOGIE/VUE/filtres et la lisibilité des nœuds ; réaliser le traitement clair et la hiérarchie de FOCUS — CONNEXION.

**Limite de comparaison :** La capture est sans sélection, la maquette sélectionne OP2→OP1. L’absence de potentiomètre dans cette capture ne prouve pas l’absence du réglage. Une capture sélectionnée est requise pour conclure sur tous les contrôles du focus.

### 08 — CROSS NETWORK : Écart majeur

[Maquette](maquettes-engineering/CROSS-NETWORK-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/08-cross-network.png)

**Repris :** Ports WT à gauche du graphe, opérateurs et bus à droite ; deux connexions visibles.

**Écart :** Les ports, opérateurs et valeurs sont trop petits dans un graphe très vaste. Les outils latéraux sont comprimés et le focus reste un petit écran sombre, très éloigné de la carte claire de référence.

**À corriger :** Rétablir la taille des ports, nœuds et indications de profondeur ; organiser les outils en sections ; restituer la carte de connexion claire et lisible.

**Limite de comparaison :** Même réserve que FM NETWORK : le focus est vide dans la capture, sélectionné dans la maquette. Comparer ensuite la même liaison et le même état.

### 09 — BANK LAB : Écart majeur de parcours

[Maquette](maquettes-engineering/BANK-LAB-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/09-bank-lab.png)

**Repris :** Préparation à gauche, formes et dessin au centre, brouillon et bibliothèque à droite.

**Écart :** Le bandeau BANK/IMPORT/CYCLE/EXPORT est déplacé dans la colonne gauche. Les titres PRÉPARER/ÉDITER/APPLIQUER/CONSERVER disparaissent. Les textes explicatifs et graduations du dessin sont trop faibles ou absents ; les vides latéraux deviennent décoratifs.

**À corriger :** Restaurer le bandeau supérieur, les quatre étapes nommées, les proportions des panneaux et les axes lisibles du dessin ; distinguer explicitement brouillon appliqué et banque conservée.

**Limite de comparaison :** Ne pas créer de fausses cases de banque pour imiter l’illustration : le nombre de tables et de formes affichées doit rester réel.

### 10 — SETUP : Structure proche, échelle incorrecte

[Maquette](maquettes-engineering/SETUP-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/10-setup.png)

**Repris :** VOICE/TUNING à gauche ; PRESETS/MIDI LEARN/CAPTURES à droite ; notes sur deux rangées de six.

**Écart :** L’ensemble est comprimé dans les deux tiers supérieurs de la fenêtre. Le titre JEU ET ACCORDAGE manque et les explications sont minuscules. Les six actions de capture sont tassées sur une ligne au lieu de cartes en deux rangées.

**À corriger :** Employer la hauteur disponible pour rendre les sections et consignes lisibles ; rétablir les cartes de captures et les proportions de la référence.

### 11 — TOOLS : Structure proche, hiérarchie insuffisante

[Maquette](maquettes-engineering/TOOLS-ORGANISATION-VALIDEE.png) · [Capture intégrée](preuves-workflow/11-tools.png)

**Repris :** Périmètre, variation, évolution en haut ; cinq panneaux de diagnostic en bas.

**Écart :** Les trois étapes ne sont plus des cartes titrées et numérotées. Les boutons ont presque tous le même poids visuel ; les textes et données sont petits. Une texture diagonale forte occupe le fond des commandes.

**À corriger :** Restituer les trois étapes délimitées, leur numérotation et les actions principales ; redonner aux diagnostics leurs titres et données lisibles, sur des surfaces plus calmes.

[Capture MATRIX avancée complémentaire, 64 routes](preuves-workflow/12-matrix-advanced.png).

## Vérifications dans le code

- `ui/SoundDesignV2.cpp` crée les potentiomètres de ces groupes avec `Density::Micro` : une densité uniforme est effectivement réutilisée là où les maquettes hiérarchisent leur taille.
- `full(pageW)` utilise un seuil de 1424 px de largeur intérieure et appelle `stackCross` sous ce seuil. La capture montre cette disposition empilée ; le calcul des marges et de la largeur disponible doit être corrigé/validé à la taille de fenêtre cible.
- `layoutFm` réserve 360 px au bloc supérieur en disposition large et 592 px aux opérateurs, avant les autres marges : la hauteur explique le défilement constaté. Le problème ne se résout pas en agrandissant seulement les titres.

Ces points sont des causes concrètes à traiter, pas une limitation démontrée de JUCE. Aucune correction produit n’a été réalisée pendant cet audit.

## Ordre de reprise et preuve attendue

1. Corriger d’abord l’échelle commune (navigation, titres, libellés, commandes, marges et matière), avec les maquettes ouvertes à côté du rendu.
2. Recomposer WAVETABLE, FM, CROSS et MODULATION pour rétablir leur parcours et la visibilité des sections au format cible.
3. Restituer les cartes et le panneau avancé MATRIX ; reprendre les panneaux latéraux des réseaux, le parcours BANK LAB, puis affiner PROCESS, SETUP et TOOLS.
4. Avant toute déclaration de conformité, produire onze nouvelles captures au même format que les références (1536 × 1024), plus le format d’usage 1440 × 1000. Employer des états comparables : routes et sélection MATRIX identiques, liens sélectionnés pour les deux réseaux, mêmes algorithmes PROCESS.
5. Vérifier séparément les contraintes fonctionnelles : toutes les commandes accessibles, transactions et Undo conservés, enveloppes sans zoom automatique, réseau de 64 routes sans débordement. Une réussite fonctionnelle ne vaut pas validation visuelle.

## Traçabilité

Les empreintes SHA-256 des onze paires sont conservées dans [COMPARAISON-MAQUETTES-MANIFEST.json](COMPARAISON-MAQUETTES-MANIFEST.json). La maquette MODULATION, retrouvée parmi les images générées puis remise au propriétaire, est maintenant archivée sans retouche. Les captures existantes sont conservées : elles documentent les écarts et ne sont pas remplacées par des maquettes.

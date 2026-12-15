# TENSOR · Maquette V1 de l’onglet

**Proposition du 15 décembre 2026 à examiner à 100 %.** La fenêtre mesure 1 440 × 900 points. [Ouvrir la planche Retina de 2 880 × 1 800 pixels](T4-MAQUETTE-V1.png). Aucun écran du produit n’a été modifié.

![TENSOR actif dans la barre du synthé. Le pas 13 de la mémoire A3 est joué, le pas 07 est sélectionné et A6 est en attente. Quatre courbes partagent la grille des notes.](T4-MAQUETTE-V1.png)

## Légende de la planche

| Zone | Emplacement | À lire sur l’image |
|---|---|---|
| 1 · Barre commune | Deux lignes fixes en haut | TENSOR, quatrième espace, est souligné en graphite. Le preset et l’historique restent accessibles. |
| 2 · PATTERN | En haut à gauche | **A3** est jouée et éditée. La demande **A6** est signalée par la touche enfoncée et par NEXT. |
| 3 · TRANSPORT | En haut à droite | L’hôte joue le pas **13**. RUN local est éteint. Swing vaut 22 % et la courbe C garde la grille droite. |
| 4 · SEQUENCER | Grand écran central et réglette inférieure | La ligne claire indique la lecture. Le cadre fin sélectionne le pas **07**, note F2, niveau 103, durée 68 %, probabilité 85 %. |
| 5 · CURVES | Écran inférieur | Les quatre tracés sont alignés sur les 32 colonnes des notes. Les nombres à gauche sont les valeurs enregistrées au pas 07. D reste dessinée avec sa sortie coupée. |
| 6 · PITCH MUTATION et MASTER SEED | À droite, en haut | La mutation joue en ré dorien. Les deux mots de la graine se lisent ensemble. |
| 7 · CURVE A // DRIFT | À droite, au milieu | La courbe A est réglée en UNI, LINEAR avec variation active. Le choix de courbe reste indépendant de KEYS. |
| 8 · COMPOSE | À droite, en bas | L’action visible est **ALTER A3**. Sa portée ALL concerne uniquement les données musicales de cette mémoire. |

Il s’agit d’un **exemple composé pour la planche**. Les niveaux de crête et de Gate et les positions illustrent cet instant. Ce document ne rapporte aucune mesure en hôte. Sur les 32 pas de la page, les touches creuses gardent la hauteur des silences. Les liaisons verticales correspondent aux T de la rangée TIE. La valeur de Gate affichée au pas 13 correspond à 112 sur 127, soit 88 % après arrondi. Le dessin des courbes représente les valeurs mémorisées avant variation et niveau de sortie.

## Du Rack à l’onglet

Les façades Essential et Advanced sont réunies. Les quatre zones de travail PITCH, GATE, CURVES et COMPOSE gardent leurs fonctions, réparties entre la grille et les trois plaques de droite. Le choix de vue dans la grille et le choix de courbe de réglage restent indépendants. Les fonctions qui changent avec la vue sont précisées ci-dessous.

### 1 · Commandes de SUBDESTRUCKT

- La première ligne conserve la marque, le preset précédent et suivant, PRESETS, SAVE…, UNDO, REDO, la place des messages, PEAK et PANIC. La seconde porte PERFORMANCE, SOUND DESIGN, ENGINEERING, TENSOR, AUTONOMY, QUALITY, DRONE, le zoom et INSPECTOR. AUTHORIZE apparaît quand l’autorisation est suspendue.
- La séquence et ses réglages appartiennent au morceau. Un rappel de son laisse TENSOR en place. Une action dans TENSOR laisse le son, le preset et sa banque intacts. Le RANDOM du synthé ne figure pas dans COMPOSE.
- L’historique commun annule les gestes acceptés dans l’ordre inverse, y compris les actions du son intercalées. Une composition rétablie retrouve le résultat et le prochain tirage. Copier, suivre PLAY automatiquement ou actionner le transport ne crée aucune entrée.

### 2 · Mémoires et presse-papiers

| Référence | Proposition et effet |
|---|---|
| Sélection de banque A ou B et huit touches | Deux rangées permanentes à pleine largeur. Les seize touches forment un seul réglage Pattern, automatisable. La touche enfoncée indique la demande. |
| PLAY, NEXT | PLAY montre la mémoire réellement active. NEXT montre la dernière demande en attente, sinon un tiret. Pendant la lecture, la demande prend effet à la prochaine mesure, y compris sous RUN local. Revenir à PLAY annule l’attente. À l’arrêt ou en pause, application au premier lot traité. Départ et repositionnement suivent les règles de T3. |
| EDIT | Clic sur le champ pour choisir A1 à B8 ou le suivi. Choisir une mémoire fixe désactive le suivi et laisse PLAY intact. Le clic secondaire ouvre Copy et Paste. Les deux actions sont aussi visibles sur la plaque. |
| EDIT FOLLOWS PLAY | Suit la mémoire effectivement jouée. Sa désactivation garde la mémoire en cours. Un geste commencé sur A3 s’y termine même si la lecture passe à A6. |
| COPY, PASTE | Copie locale à l’instance de la mémoire complète, avec longueur, articulations, courbes, modes et pas masqués. Collage en une annulation, sans transférer les réglages ni le compteur. Une mémoire vierge peut effacer la cible. Une copie absente ou corrompue, la mémoire source et deux contenus identiques ne donnent lieu à aucune écriture. |
| LENGTH et − / + | Longueur de 1 à 64 pas de la mémoire EDIT. Les pas masqués restent mémorisés et visuellement atténués. |

### 3 · Horloge, jeu et aide

| Référence | Proposition et effet |
|---|---|
| Indicateur de lecture, STEP et GATE OUT | Le triangle et HOST ou RUN désignent l’origine. STEP indique le pas réel. GATE affiche le niveau instantané propre à TENSOR. À l’arrêt, la tête disparaît. Une donnée absente reçoit un tiret. |
| RUN | Quand l’hôte est arrêté, démarre ou arrête la lecture locale. Quand l’hôte joue, suspend ou reprend TENSOR. Un arrêt réel de l’hôte termine aussi RUN local. Les règles de PANIC et d’autorisation de T2 priment. |
| RESET | Repart du début suivant les règles de la référence et conserve l’éventuel changement en attente. Le mode de graine régit la reprise des tirages de lecture. |
| RESYNC et STATUS | Beat ou Bar règle la prochaine demande. RESYNC la déclenche. États IDLE, PENDING, APPLIED et UNAVAILABLE. |
| RATE | 1/2, 1/4, 1/8, 1/16, 1/32, 1/64, 1/4T, 1/8T, 1/16T, 1/32T, 1/64T. Liste des onze divisions. |
| SWING et SWING LANES | 0 à 100 %. Cinq bascules indépendantes pour PITCH / GATE et les courbes A, B, C, D. Le trait sous la touche et l’insert clair indiquent l’activation. |
| ? / HELP | HELP active les explications au survol. Les 46 réglages utilisent les textes validés en fin de document. L’aide d’EDIT distingue les deux clics. L’aide d’une courbe décrit le dessin. Les portées indiquent l’effet de l’opération choisie. |

### 4 · Grille, articulation et précision

| Référence | Commande, geste et effet |
|---|---|
| KEYS et clavier vertical | Une ligne par demi-ton. Cliquer ou dessiner une hauteur préserve Gate ou Rest et l’articulation de chaque pas. Une note pleine joue, une note creuse reste silencieuse si REST est actif. |
| OCT−, OCT+ et NOTE | Deux touches de même taille déplacent la vue d’une octave. MIDI 60 = C3, 0 = C−2, 127 = G8. Les lignes au-delà de G8 sont inertes. NOTE − / + déplace la hauteur du seul pas sélectionné d’un demi-ton. OCT ne transpose rien. |
| 01–32, 33–64 et FOLLOW | Deux pages de 32, sans glissement horizontal. Un choix manuel quitte FOLLOW en gardant la colonne. FOLLOW change de page pendant la lecture quand EDIT correspond à PLAY. Il ne change jamais de mémoire. |
| STEP et tête de lecture | Cliquer sur un numéro sélectionne le pas pour les valeurs exactes. La tête discrète passe de centre en centre, selon BETA-05 F2. Elle apparaît uniquement pour la mémoire jouée, sur la page qui contient le pas. |
| GATE et histogramme | Le menu de gauche choisit LEVEL (1–127), LENGTH (1–99 %) ou PROBABILITY (0–100 %). Glisser sur les barres dessine ce seul champ. Les trois valeurs du pas sélectionné restent accessibles en dessous, par pas de un. |
| REST | Cliquer ou peindre pour retirer ou rétablir les attaques. R désigne un silence. La première case détermine le sens du trait. |
| TIE | Peindre T relie le pas au suivant s’ils sont actifs dans LENGTH, dernier vers premier compris. Un tiret identifie une liaison indisponible. Un Tie mémorisé devenu inapplicable est marqué « ! ». Un ajout refusé indique la condition des deux voisins. L’effet entendu dépend du mode de voix. |
| GATE POLICY | Legacy par défaut ou Logical V1. La politique de lecture change le traitement des attaques et liaisons. Elle ne réécrit pas le motif. |

### 5 et 7 · Courbes, sorties et variation

- **Édition.** Choisir CV A, B, C ou D à la place de KEYS ouvre la courbe dans la grande grille. Cliquer ou glisser inscrit les valeurs. Les quatre vues réduites de CURVES reprennent les données de la page et restent en lecture seule. La rangée de Gate et les pas restent alignés. KEYS revient aux hauteurs.
- **Réglages.** Le sélecteur A–D de droite choisit le groupe de réglages. STEPPED conserve la valeur jusqu’au pas suivant. LINEAR relie les valeurs consécutives. Ce choix appartient à chaque courbe de la mémoire EDIT. Les réglages de lecture de cette courbe sont communs aux mémoires.
- **Variation.** VARIATION commande la génération Drift. PROBABILITY règle la probabilité d’excitation, DEVIATION son amplitude et OUTPUT LEVEL le niveau de la source, tous de 0 à 100 %. HALF LIFE règle la vitesse de dérive en noires, parmi 0.5, 1, 2, 4, 8, 16, 32, 64 et 128.
- **Lecture de la valeur.** En UNI, la grille va de 0 à 100 %. En BI, elle va de −100 à +100 %, avec zéro au centre et accrochage autour de cette ligne. La polarité réinterprète les mêmes points. En vue détaillée, le tracé mémorisé se distingue des observations par sa ligne continue. Les visites courante et précédente sont des points pleins et creux. Les mentions OBSERVED STEP, ORIGINAL et GENERATED sont réservées à des observations de la bonne mémoire.
- **Sorties.** CV A OUTPUT à CV D OUTPUT sont les quatre interrupteurs vers la MATRIX. OFF impose zéro à la source tout en conservant les points, le calcul de variation et la progression des tirages. D l’illustre. Le niveau et l’interrupteur restent deux commandes distinctes.

### 6 · Mutation et graine

ENABLED active la mutation de hauteur pendant la lecture. ROOT propose les douze fondamentales, de C à B avec dièses. Le petit clavier repère les notes de la gamme. NEAR / PER PHRASE indique la distribution fixe. PROBABILITY va de 0 à 100 %, RANGE de 0 à 12 degrés. Ces réglages de lecture préservent les notes écrites.

SCALE et le SCALE FILTER de composition utilisent les mêmes quinze choix mais enregistrent deux sélections distinctes. Ionian, Dorian, Phrygian, Lydian, Mixolydian, Aeolian, Locrian, Major Pentatonic, Minor Pentatonic, Minor Blues, Harmonic Minor, Melodic Minor Ascending, Whole Tone, Diminished Half-Whole et Diminished Whole-Half. Les deux ROOT sont également indépendants.

MASTER SEED réunit HIGH WORD et LOW WORD, de 0 à 65 535 chacun. La lecture hexadécimale commune montre les 32 bits. Les deux mots 35 243 et 52 719 forment `0x89ABCDEF`. Un geste valide la graine complète en une transaction. LOCKED reprend les tirages de lecture à RESET, EVOLVING conserve leur progression. Le compteur partagé de composition reste distinct.

### 8 · Composition de la mémoire EDIT

Les deux vues gardent chacune leur portée. Choisir RANDOM V6 ou ALTER V3 affiche les réglages sans lancer de tirage. Seule la touche portant le nom de la mémoire exécute l’action. Sur la planche, ALTER A3 change une partie de A3. En vue RANDOM, la touche devient RANDOM A3. Un seul Undo restaure la mémoire et le compteur. Une action refusée ou neutre ne consomme aucun tirage.

| Portée SCOPE | Données que l’action peut changer | Réglages utiles |
|---|---|---|
| ALL | Hauteurs, Gate, articulations et valeurs des quatre courbes | Réunion des réglages ci-dessous |
| KEYS | Hauteurs uniquement | MIDI RANGE, SCALE FILTER, ROOT |
| GATE | Gate ou Rest, Level, Length, Probability et Tie | DENSITY et TIE |
| CV A, CV B, CV C, CV D | Valeurs de la seule courbe désignée | CURVE, choix Random ou Smooth |

Les limites MIDI LOW et HIGH vont de 0 à 127. La poignée la plus proche reste saisie pendant le glisser. Les deux limites peuvent se rejoindre sans se croiser. Les touches − / + de chaque extrémité avancent par demi-ton ou par octave avec Maj. L’image couvre C2 à B3, soit 48 à 71. DENSITY et TIE vont de 0 à 100 %. CURVE règle le caractère des valeurs composées. Smooth rapproche les nouvelles valeurs de leurs voisines. Tous ces réglages sont partagés entre les deux actions.

- **RANDOM V6** génère de nouvelles données dans la portée choisie. Le mode de variation et AMOUNT sont propres à ALTER.
- **ALTER V3** conserve AMOUNT de 0 à 100 % dans toutes les portées. MUSICAL ou FREE intervient seulement pour ALL, KEYS ou GATE. FREE conserve les bornes MIDI pour les notes, ignore la gamme et sa fondamentale et utilise ses propres règles de Gate sans DENSITY ni TIE. Le choix de caractère des courbes reste indépendant.
- **Sans effet dans la portée.** Valeurs conservées. Les réglages de composition restent préparables comme dans BETA-05 E-C1. Capuchon ardoise et OFF pour le potentiomètre au repos, valeur mémorisée à l’édition, autres choix atténués, aide « No effect in this context. ». Aucun rouge.
- **Compatibilité.** Les versions indiquées correspondent à un projet courant. Les anciennes versions RANDOM V1–V5 et ALTER V1–V2 restent lues selon T3, avec les portées d’origine limitées à A et B pour les courbes. Aucun sélecteur de conversion. Les quinze autres mémoires, la longueur, les pas masqués et les modes Stepped ou Linear restent inchangés.
- **DIAG EXPORT** est la commande technique de la façade d’origine. Elle décrit les versions, portées, empreintes et le compteur dans le journal, en lecture seule. La maquette réserve son emplacement. Son éventuel raccord dans SUBDESTRUCKT reste à cadrer avec Claude.

## Gestes proposés et fenêtre réduite

| Cible | Souris et clavier dans l’éditeur |
|---|---|
| Tracé de notes, de Gate ou de CV | Appui pour figer EDIT, page, vue, outil, octave et polarité utiles. Aperçu pendant le glisser, interpolation des colonnes franchies, arrêt du segment au bord. Une rentrée redémarre le segment. Relâcher valide une opération. Annuler le geste laisse la mémoire intacte. |
| Potentiomètre Micro | Glisser verticalement. Maj donne le réglage fin au dixième du déplacement, sans fractionner un entier. Double-clic sur le corps ou Cmd/Ctrl + clic pour le défaut. Double-clic sur la valeur ou Entrée pour saisir. Flèches par pas et Suppr pour le défaut du paramètre ciblé. |
| Liste et bascule | Clic, Entrée ou Espace sur la commande ciblée. Échap quitte une liste ouverte sans choix. Un libellé long reste lisible intégralement dans la liste et l’aide. Tab parcourt les commandes dans leur ordre visuel. |
| Annulation et saisie | UNDO et REDO de la barre restent accessibles. Les raccourcis proposés supposent le focus du plugin. Les touches de l’hôte et le clavier AZERTY devront être vérifiés avant tout essai. |

**À 1 440 × 900 et 100 %**, la barre fixe occupe 76 points et les plaques se terminent à 892. Les 32 colonnes de 28 points utilisent 896 points sur les deux écrans. Les cellules des potentiomètres Micro mesurent 64 × 74. L’arc clair de 3,1 points s’inscrit dans une gorge fumée de 4,6 points. Les titres utilisent Exo 2, les valeurs et libellés Inter. Céramique, titane et repères graphite suivent DA-02 et la version fumée de DA-03. Les couleurs de moteur restent réservées, le rouge identifie PANIC.

**En dessous de 1 180 points utiles**, proposition calée sur SOUND DESIGN. La grille prend toute la largeur. PATTERN et TRANSPORT passent sur deux rangées si nécessaire. Sous la grille viennent CURVES, PITCH MUTATION et MASTER SEED, DRIFT puis COMPOSE. Les commandes se répartissent sur plusieurs lignes, avec défilement vertical du contenu seulement. Les valeurs de zoom de 75, 100, 125 et 150 % restent disponibles. La barre commune garde les quatre espaces, passe à 82 points sous 1 280 pixels et déplace le zoom en haut si nécessaire.

**Au minimum de 960 × 640**, le cas le plus étroit à 150 % laisse 640 points logiques avant déduction du défilement. Sur 620 points utiles, réserver 108 points aux marges et au clavier laisse 32 × 16 points. Les numéros intermédiaires cèdent la place aux débuts des groupes de quatre, au pas choisi et au pas joué. Les deux pages et le focus restent identiques. Les banques A et B retrouvent au besoin la présentation native de huit touches avec sélection de banque. Les quatre sorties se rangent sur deux lignes. L’Inspector de 300 points descend en bas si la largeur physique est inférieure à 1 200 ou si la vue restante fait moins de 1 080 points logiques. Ce dimensionnement est proposé sur plan. Il reste à vérifier dans le futur éditeur, notamment avec AUTHORIZE visible.

## Périmètre et points à vérifier avant T5

| Élément du Rack | Traitement |
|---|---|
| Prises physiques Pitch, Gate et CV A à D | La voix unique reçoit les notes et partage le jeu avec le clavier. Gate Level fournit la vélocité, Gate Length la durée. Les sorties de courbe alimentent les sources internes TENSOR A à D de la MATRIX. Aucun envoi vers un autre appareil. |
| Piste de patterns, Pattern Clips, Offset et index sans pattern | Le paramètre Pattern fournit la sélection et son automation. Aucun sélecteur de lecture supplémentaire. |
| Run/Stop du Combinator, façade repliée, ouverture d’Advanced | Fonctions de l’environnement Rack. La barre commune et les plaques de l’onglet donnent accès aux commandes dans la même fenêtre. |
| Transposition au clavier, TENSION, HARVEST | Hors du cadrage. Le clavier joue à côté de la séquence. |

**Limite de la maquette.** T3 expose PLAY, la demande en attente, la cible EDIT et les commandes de transport. Les [accès du processeur](../../../plugin/PluginProcessor.h#L149) et [informations de lecture](../../../source/engine/Telemetry.h) ne fournissent pas directement à l’éditeur tout l’état illustré. Claude devra confirmer le périmètre de lecture du pas courant, de RUN local et de la pause, du statut Resync, du Gate de TENSOR, des observations originales et générées par pas et de DIAG EXPORT. Un retour de l’horloge graphique, du Gate commun ou du dernier clic ne suffit pas à établir ces valeurs. Aucun raccord, aucune extension de T5 et aucune modification du verrou dans T4.

## Les 46 réglages et leurs aides validées

Les indices renvoient au registre T3. Les **sept « Oui »** identifient les réglages automatisables. Les 39 autres réglages sont enregistrés avec le morceau. La grille, les outils de composition et les commandes momentanées n’ajoutent aucun paramètre hôte. Le nom complet apparaît en aide dans le contexte de la plaque. Le préfixe « TENSOR » est réservé à la liste de l’hôte. Les phrases proviennent des [textes validés](../../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv) et du [plan T3, § 8](../T3-PLAN.md).

| Nº | Nom anglais | Zone et repère | Autom. | Aide FR | Aide EN |
|---|---|---|---|---|---|
| 735 | Rate | 3 · RATE | **Oui** | Division — Règle la durée d’un pas. | Sets the duration of a step. |
| 736 | Swing | 3 · SWING | **Oui** | Swing — Retarde les contretemps des pistes activées. | Delays offbeats on the enabled lanes. |
| 737 | CV A Output | 5 · CV A OUTPUT | **Oui** | Sortie CV A — Active la sortie A vers la matrice. | Enables output A to the matrix. |
| 738 | CV B Output | 5 · CV B OUTPUT | **Oui** | Sortie CV B — Active la sortie B vers la matrice. | Enables output B to the matrix. |
| 739 | CV C Output | 5 · CV C OUTPUT | **Oui** | Sortie CV C — Active la sortie C vers la matrice. | Enables output C to the matrix. |
| 740 | CV D Output | 5 · CV D OUTPUT | **Oui** | Sortie CV D — Active la sortie D vers la matrice. | Enables output D to the matrix. |
| 741 | Pattern | 2 · A1 à B8 | **Oui** | Pattern — En lecture, change de pattern à la prochaine mesure. | During playback, switches patterns at the next bar. |
| 742 | Gate Policy: Legacy / Logical V1 | 4 · GATE POLICY | Non | Politique de Gate — Choisit le comportement des Gates et des liaisons de notes. | Selects how gates and ties behave. |
| 743 | Pitch Mutation Enabled | 6 · ENABLED | Non | Mutation de hauteur — Active les variations de hauteur à la lecture. | Enables pitch changes during playback. |
| 744 | Pitch Mutation Probability | 6 · PROBABILITY | Non | Probabilité de mutation — Règle la probabilité de modifier une hauteur. | Sets the chance of changing a pitch. |
| 745 | Pitch Mutation Range in Degrees | 6 · RANGE | Non | Étendue de mutation — Limite le déplacement en degrés de la gamme. | Limits pitch movement in scale degrees. |
| 746 | Pitch Mutation Root | 6 · ROOT | Non | Fondamentale — Choisit la fondamentale de la gamme de mutation. | Sets the root of the mutation scale. |
| 747 | Pitch Mutation Scale | 6 · SCALE | Non | Gamme — Choisit les notes admises pour la mutation. | Selects the notes available for pitch mutation. |
| 748 | Master Seed High Word | 6 · HIGH WORD | Non | Graine, poids fort — Règle une moitié de la graine de TENSOR. | Sets one half of the TENSOR seed. |
| 749 | Master Seed Low Word | 6 · LOW WORD | Non | Graine, poids faible — Règle une moitié de la graine de TENSOR. | Sets one half of the TENSOR seed. |
| 750 | Locked or Evolving | 6 · LOCKED / EVOLVING | Non | Mode de graine — Choisit entre tirages verrouillés et évolutifs. | Selects locked or evolving draws. |
| 751 | Swing Pitch Gate | 3 · PITCH / GATE | Non | Swing des notes — Applique le Swing aux hauteurs et aux Gates. | Applies swing to pitch and gate. |
| 752 | Swing Curve A | 3 · SWING LANES / A | Non | Swing de la courbe A — Applique le Swing à la courbe A. | Applies swing to curve A. |
| 753 | Swing Curve B | 3 · SWING LANES / B | Non | Swing de la courbe B — Applique le Swing à la courbe B. | Applies swing to curve B. |
| 754 | Swing Curve C | 3 · SWING LANES / C | Non | Swing de la courbe C — Applique le Swing à la courbe C. | Applies swing to curve C. |
| 755 | Swing Curve D | 3 · SWING LANES / D | Non | Swing de la courbe D — Applique le Swing à la courbe D. | Applies swing to curve D. |
| 756 | Resync Beat or Bar | 3 · BEAT / BAR | Non | Resynchronisation — Choisit le temps ou la mesure pour le recalage. | Selects beat or bar for resync. |
| 757 | Curve A Variation Enabled | 7 · A / VARIATION | Non | Variation A — Active les variations de la courbe A. | Enables variation on curve A. |
| 758 | Curve A Excitation Probability | 7 · A / PROBABILITY | Non | Probabilité A — Règle la probabilité d’exciter la dérive de A. | Sets the chance of exciting drift on curve A. |
| 759 | Curve A Drift Deviation | 7 · A / DEVIATION | Non | Déviation A — Règle l’amplitude de la dérive de A. | Sets the drift deviation of curve A. |
| 760 | Curve A Drift Half Life | 7 · A / HALF LIFE | Non | Demi-vie A — Règle la demi-vie de la dérive de A en noires. | Sets the drift half-life of curve A in quarter notes. |
| 761 | Curve A UNI or BI | 7 · A / UNI / BI | Non | Polarité A — Choisit une sortie A unipolaire ou bipolaire. | Selects unipolar or bipolar output for curve A. |
| 762 | Curve A Output Level | 7 · A / OUTPUT LEVEL | Non | Niveau A — Règle le niveau de sortie de A. | Sets the output level of curve A. |
| 763 | Curve B Variation Enabled | 7 · B / VARIATION | Non | Variation B — Active les variations de la courbe B. | Enables variation on curve B. |
| 764 | Curve B Excitation Probability | 7 · B / PROBABILITY | Non | Probabilité B — Règle la probabilité d’exciter la dérive de B. | Sets the chance of exciting drift on curve B. |
| 765 | Curve B Drift Deviation | 7 · B / DEVIATION | Non | Déviation B — Règle l’amplitude de la dérive de B. | Sets the drift deviation of curve B. |
| 766 | Curve B Drift Half Life | 7 · B / HALF LIFE | Non | Demi-vie B — Règle la demi-vie de la dérive de B en noires. | Sets the drift half-life of curve B in quarter notes. |
| 767 | Curve B UNI or BI | 7 · B / UNI / BI | Non | Polarité B — Choisit une sortie B unipolaire ou bipolaire. | Selects unipolar or bipolar output for curve B. |
| 768 | Curve B Output Level | 7 · B / OUTPUT LEVEL | Non | Niveau B — Règle le niveau de sortie de B. | Sets the output level of curve B. |
| 769 | Curve C Variation Enabled | 7 · C / VARIATION | Non | Variation C — Active les variations de la courbe C. | Enables variation on curve C. |
| 770 | Curve C Excitation Probability | 7 · C / PROBABILITY | Non | Probabilité C — Règle la probabilité d’exciter la dérive de C. | Sets the chance of exciting drift on curve C. |
| 771 | Curve C Drift Deviation | 7 · C / DEVIATION | Non | Déviation C — Règle l’amplitude de la dérive de C. | Sets the drift deviation of curve C. |
| 772 | Curve C Drift Half Life | 7 · C / HALF LIFE | Non | Demi-vie C — Règle la demi-vie de la dérive de C en noires. | Sets the drift half-life of curve C in quarter notes. |
| 773 | Curve C UNI or BI | 7 · C / UNI / BI | Non | Polarité C — Choisit une sortie C unipolaire ou bipolaire. | Selects unipolar or bipolar output for curve C. |
| 774 | Curve C Output Level | 7 · C / OUTPUT LEVEL | Non | Niveau C — Règle le niveau de sortie de C. | Sets the output level of curve C. |
| 775 | Curve D Variation Enabled | 7 · D / VARIATION | Non | Variation D — Active les variations de la courbe D. | Enables variation on curve D. |
| 776 | Curve D Excitation Probability | 7 · D / PROBABILITY | Non | Probabilité D — Règle la probabilité d’exciter la dérive de D. | Sets the chance of exciting drift on curve D. |
| 777 | Curve D Drift Deviation | 7 · D / DEVIATION | Non | Déviation D — Règle l’amplitude de la dérive de D. | Sets the drift deviation of curve D. |
| 778 | Curve D Drift Half Life | 7 · D / HALF LIFE | Non | Demi-vie D — Règle la demi-vie de la dérive de D en noires. | Sets the drift half-life of curve D in quarter notes. |
| 779 | Curve D UNI or BI | 7 · D / UNI / BI | Non | Polarité D — Choisit une sortie D unipolaire ou bipolaire. | Selects unipolar or bipolar output for curve D. |
| 780 | Curve D Output Level | 7 · D / OUTPUT LEVEL | Non | Niveau D — Règle le niveau de sortie de D. | Sets the output level of curve D. |

## Références de conception

- [Consigne T4](../CONSIGNE-CODEX-T4.md), [cadrage](../CADRAGE-2026-12-14.md), [rapport T3](../T3-RAPPORT.md) et [verrou, § 10](../../V1-DSP-FINAL-LOCK.md).
- CYBERNETIC DAY, [cahier](../../DA-CYBERNETIC-DAY/CAHIER-DES-CHARGES.md), [DA-01](../../DA-CYBERNETIC-DAY/DA-01-REFERENTIEL.md), [DA-02](../../DA-CYBERNETIC-DAY/DA-02-DESIGN-SYSTEM.md), [planche des composants](../../DA-CYBERNETIC-DAY/DA-02-PLANCHE-COMPOSANTS.png), [DA-03](../../DA-CYBERNETIC-DAY/DA-03-MAQUETTE-PERFORMANCE.md), [image retenue](../../DA-CYBERNETIC-DAY/DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png), [commandes mécaniques](../../DA-CYBERNETIC-DAY/COMMANDES-MECANIQUES.md) et [décisions](../../DA-CYBERNETIC-DAY/DECISIONS.md). Les listes restent des listes. Les leviers CROSS restent propres à CROSS.
- Référence TENSOR privée au commit `54d678654c256d96c20e219af7e7997e40a35c28`. Façades de `re/TENSOR/GUI2D/hdgui_2D.lua`, `re/TENSOR/PanelUI.h` (Essential, Pitch, Gate, Curves, Compose et gestes), `docs/BETA-05.md` (B, C, D, E et F). Les textes et les commandes sont rapprochés du registre de SUBDESTRUCKT. Aucune ressource du Rack n’est embarquée.
- Implantation de référence de la [barre commune](../../../ui/MainEditor.cpp#L793), [petites fenêtres de SOUND DESIGN](../../../ui/SoundDesignV2.cpp#L368) et [tracés du moteur figé](../../../source/tensor/PatternStroke.h).

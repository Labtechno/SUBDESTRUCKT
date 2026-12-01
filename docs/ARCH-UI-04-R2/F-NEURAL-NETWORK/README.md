# ARCH-UI-04-R2-F — Adaptive Neural Network et Dual View (FM, CROSS, matrice globale)

Lot ouvert le 2026-11-30 sur l'ordre du propriétaire (« go »), après la clôture de R2-E et la revue courte des
réserves (`docs/RESERVES-REVIEW-2026-11-30.md`). Spécification : [R2-NEURAL-NETWORK-SPEC.md](../R2-NEURAL-NETWORK-SPEC.md)
(NN-01 à NN-27, DA-A12 à A14). Règles de méthode inchangées : protocole et critères enregistrés **avant** mesure ;
état « avant » publié ; rendus nouveaux « proposés » jusqu'à validation du propriétaire sur capture macOS ; erreurs de
méthode déclarées ; **campagne GC-01 lue à chaque run macOS** (leçon de R2-E, E-09) ; `source/` et `plugin/` inchangés.

## Décisions du propriétaire

| Date | Question | Réponse (case cochée) |
|---|---|---|
| 2026-11-30 | OD-19 : R2-F en un bloc ou en deux sous-lots (F1 FM et CROSS, F2 matrice) | **« Un seul bloc »** (recommandation présentée : deux parties) : une maquette d'ensemble, une clôture |
| 2026-11-30 (revue des réserves) | PERF-ROB et EC-27 | Traités **au début de R2-F**, avant tout nouveau code dans l'éditeur |
| 2026-11-30 (F-02, planches macOS du run 77.2) | Direction des maquettes NEURAL | **« Oui, je valide »** |
| 2026-11-30 (F-02, C1) | Tracé des liaisons de CROSS et de la matrice | **« Courbes organiques »** |
| 2026-11-30 (F-02, C2) | Vue TABLE de FM et CROSS | **« Liste à colonnes »** |
| 2026-11-30 (F-02, C3) | Seuils candidats NN-12, NN-13, NN-25 | **« Oui, je les garde »** : estompage 25 %, faisceaux au-delà de 24 liaisons visibles, 2 ms par image |
| 2026-11-30 (F-02b, PT-03, après les chiffres macOS des runs 78.3 et 79.4) | Animation des liaisons pendant le jeu | Réponse libre : « J'aimerais animer aussi les liaisons, est-ce que mon Mac supporterait ? J'imagine que oui. » Réponse donnée (estimation déclarée, non mesurée : M4 Max 2 à 3 fois plus rapide que la machine virtuelle, soit environ 2 à 12 ms par image selon la vue, au-dessus de 2 ms mais sous les 33 ms d'une image à 30 Hz). Question reposée : première case « Finalement, liaisons fixes » **annulée par le propriétaire** (« Je me suis trompé de choix ») ; case retenue : **« Tout animer, même au-delà de 2 ms »** |

| 2026-11-30 (F-03a, captures macOS du run 80) | Vue NEURAL de FM NETWORK en production | **« Oui, je valide »** |
| 2026-11-30 (F-03a, capture macOS du run 80) | Profondeur dans la vue TABLE : NEXUS Micro « DEPTH » du référentiel (rangées plus hautes, deux colonnes en grande largeur) ou barre fine de la maquette | **« Oui, garder le bouton DEPTH »** |

| 2026-11-30 (F-03b, captures macOS du run 82) | CROSS NETWORK en production | **« Oui, je valide »** |
| 2026-11-30 (F-03b, capture macOS du run 82) | TABLE de CROSS : 39 rangées sur deux colonnes, avec défilement | **« Oui, le défilement me va »** |

| 2026-12-01 (F-03c, captures macOS des runs 84 et 86) | Vue NEURAL de MODULATION en production | **« Oui, je valide »** |
| 2026-12-01 (F-03c, capture macOS du run 84) | TABLE de MODULATION (en-têtes, colonne LOCK, profondeur au clavier) | **« Oui, je valide »** |
| 2026-12-01 (F-03c, réserve NN-10 de la matrice) | Destination nouvelle en fin de son groupe : les lignes du dessous descendent d'un cran (24 liens visibles ou moins, tiroir d'une source reliée à plusieurs groupes) ; les retraits ne déplacent rien ; l'ajout se fait dans TABLE ou l'Inspector | **« Garder tel quel »** : réserve acceptée, rien à refaire |
| 2026-12-01 (F-03d-0, captures macOS du run 88) | Activité en direct de la matrice : remplissage et halo des sources, anneau Effective des destinations modulées, familles repliées | **« Oui, je valide »** |
| 2026-12-01 (clôture, après la campagne finale du run 89) | Clôture de R2-F avec cinq réserves nommées (NN-25 à lire sur le Mac ; coût d'ENG-2 ; 1080 × 700 et mémoire ; NN-10 de la matrice ; aucune mesure physique) | **« Oui, on clôt »** : lot clos |

Conséquence de « un seul bloc » : les trois réseaux sont maquettés ensemble (F-02) et clos ensemble. Les étapes
internes gardent leurs critères et leurs validations sur captures ; la matrice à 64 liens, risque principal du lot
(saturation, stabilité des positions, coût de rendu), est maquettée et mesurée **dès F-02**, pas après FM et CROSS.

## Plan

| Étape | Objet | État |
|---|---|---|
| F-00 | PERF-ROB : rappels différés de l'éditeur prouvés en faisant tourner la file de messages | **Fait** (`6e50986`, Linux et macOS run 75) ; PERF-ROB clos |
| F-00b | EC-27 : noms des cinq groupes d'ENGINEERING lus dans le référentiel | **Fait** (`6e50986`, Linux et macOS run 75) |
| F-01 | État des lieux mesuré des trois réseaux contre NN-01 à NN-27 ; consignation de DV-01 (OD-14) | **Fait** : DV-01 consigné (`6516b69`) ; protocole `f832a64`, test `517ef5c` ; Linux et macOS run 76 |
| F-02 | Maquettes NEURAL / TABLE des trois réseaux (PT-03), matrice à 64 liens, coût de rendu ; choix du propriétaire | **Fait** : maquettes validées (C1 à C3) ; PT-03 conclu, NN-25 non tenu sur la machine virtuelle, dépassement accepté par le propriétaire (réserve) |
| F-03-0 | Inventaire des critères qui lisent les outils réseau, règles de migration | **Fait** (`fa8fb5f`) |
| F-03a | FM NETWORK en production (NEURAL, TABLE, carte, clavier, synchronisation, coût affiché) | **Fait** : protocole `6d2ff77`, code `21ff64f` (corrections `785ca45`, `3c4afd4`) ; Linux et macOS run 80 PASS ; rendu validé par le propriétaire |
| F-03b | CROSS NETWORK en production (même outil, faisceaux, ports bipolaires, TABLE de 39 rangées) | **Fait** : protocole `9626cd0`, code `dc47784` ; Linux, AddressSanitizer et macOS run 82 PASS ; ARCH-G4 vert ; rendu validé par le propriétaire |
| F-03c et F-03d | MODULATION, recette d'ensemble, revue courte des réserves, clôture | À faire |

## F-00 — rappels différés de l'éditeur (PERF-ROB, réserve de B2-07 restée orpheline)

### État « avant »

B2-07 (rapport §4) : « deux `callAsync` dans `ui/`, gardés par un `SafePointer` ; audit seulement, **non concluant**
(aucune preuve expérimentale de la file de messages dans les tests) ». Inventaire du code actuel (2026-11-30) :

| Site | Mécanisme | Garde |
|---|---|---|
| `MainEditor` (écouteur d'état du processeur) | `setStateListener` → `MessageManager::callAsync` → `refreshState()` des vues | `SafePointer<MainEditor>` ; écouteur retiré au destructeur sous le verrou du processeur |
| `ContinuousControl` (saisie numérique NEXUS / PLASMA) | fin de saisie → `callAsync` (retrait du champ, focus) | `SafePointer` |
| `ValueField` (saisie numérique du Core) | idem | `SafePointer` |
| `ContinuousControl::showMenu` | `PopupMenu::showMenuAsync` | `SafePointer` |
| `SynapticTrack::openList` | `showMenuAsync` | `SafePointer` |
| `ModeSelector` (liste du moniteur) | `showMenuAsync` | `SafePointer` |
| `PointCurveEditor` (menu ajouté en R2-E, E-08) | `showMenuAsync` | `SafePointer` |
| `EngineeringView` (import et export WAV) | `FileChooser::launchAsync`, rappel qui capture `this` | Aucune garde propre : sûreté par la durée de vie (voir ci-dessous) |

Trois sites de plus qu'à l'audit de B2-07 (deux menus et la saisie du Core existaient déjà mais n'étaient pas comptés
comme « rappels asynchrones » ; le menu de l'éditeur de courbe est nouveau).

Sélecteurs de fichier, sûreté par construction (code de JUCE 9.0.6 lu, non modifié) : `FileChooser::~FileChooser`
efface le rappel ; `FileChooser::finished` ne l'appelle que s'il existe encore ; sous macOS, le gestionnaire de fin du
panneau natif garde un `SafePointer` sur sa fenêtre, détruite avec le `FileChooser`. Le `FileChooser` est un membre de
`EngineeringView` (`chooser_`) : il est détruit avec la vue, donc aucun rappel ne peut viser une vue détruite. Ces deux
sites ne sont **pas lancés** par les tests (dialogue natif du système) : audit déclaré.

### Moyen de mesure

Les tests ne faisaient jamais tourner la file de messages. Le nouveau test la vide de façon déterministe : il poste un
message témoin et traite la file jusqu'à ce que le témoin passe (ordre d'arrivée), avec un délai maximal. Sous Linux
par la fonction de traitement d'un message de JUCE (`juce::detail::dispatchNextMessageOnSystemQueue`), sous macOS par
la boucle d'exécution du système (`CFRunLoopRunInMode`). Si le témoin ne passe pas, le test échoue (pompe inopérante) :
il ne peut pas réussir à vide.

### Critère (enregistré avant mesure)

| ID | Mesure | Critère |
|---|---|---|
| ROB-ASYNC | (a) **Pompe** : témoin traité ; (b) **contrôles positifs**, rien n'est détruit : sauvegarde d'un preset → la liste de PRESETS / STATE ne change **pas** avant le traitement de la file et contient le preset **après** ; fin de saisie d'un NEXUS et d'un VALUE FIELD → le champ de saisie existe avant le traitement, a disparu après ; chacun des quatre menus s'ouvre (une fenêtre modale de plus), se ferme sans choix (`dismissAllActiveMenus`) et la file traitée laisse 0 fenêtre modale et la valeur inchangée ; (c) **destruction avant traitement**, pour chacun de ces sept sites : déclencher, détruire l'éditeur entier, traiter la file pendant au moins 300 ms : aucun plantage, aucun menu restant, état du processeur (octets) identique à celui relevé juste après le déclenchement ; (d) **concurrence** : 30 cycles où un second thread restaure l'état par le chemin hôte (`setStateInformation`, qui notifie l'écouteur) pendant que le thread principal crée l'éditeur, traite la file, le détruit et traite encore la file : aucun plantage, le second thread termine | (a) à (d) : 0 écart |
| Information | Même suite complète sous AddressSanitizer (Linux, compilation locale), si la construction aboutit | Relevé : rapports d'erreur mémoire |

### F-00 — résultats Linux

Test : `testR2FAsync` (`tests/wrapper/R2FTests.cpp`), placé **en tête de la suite** pour que la file de messages ne
contienne que ce que le test y poste (les autres tests ne la traitent jamais).

**Premier passage : ROB-ASYNC en échec sur (c), 4 écarts sur 53.** La pompe fonctionne (témoin traité), les sept
contrôles positifs passent, aucune destruction ne plante ni n'écrit dans le processeur, la concurrence passe. Mais les
**quatre menus restent ouverts 400 ms après la destruction de l'éditeur**. Cause, lue dans JUCE 9.0.6
(`juce_PopupMenu.cpp`, `MenuWindow::windowIsStillValid`) : le menu compare sa cible mémorisée (`componentAttachedTo`)
à celle de ses options (`Options::targetComponent`) ; **les deux sont des références faibles**, toutes deux nulles une
fois la cible détruite : la comparaison reste égale et le menu ne se ferme jamais seul. Conséquence réelle : un éditeur
fermé par l'hôte pendant qu'un menu est ouvert laissait ce menu flottant à l'écran (sans danger : un choix n'y écrit
rien, les rappels étant gardés). Ce défaut n'était pas visible sans faire tourner la file.

Correction (`ui/MainEditor.cpp`, destructeur) : `PopupMenu::dismissAllActiveMenus()` avant tout le reste. Un seul
pointeur et un menu modal : un menu ouvert à cet instant appartient à l'éditeur détruit. Effet de bord déclaré : avec
deux éditeurs SUBDESTRUCKT ouverts, fermer l'un par programme fermerait un menu ouvert dans l'autre (cas sans geste
possible de l'utilisateur, un menu ouvert captant la souris). Les listes déroulantes de JUCE (`ComboBox`) passent par
le même mécanisme : elles sont couvertes par la même correction, mais **non mesurées** par ce test.

| ID | Résultat |
|---|---|
| ROB-ASYNC | **PASS** après correction : pompe réelle ; 7 contrôles positifs (liste des presets mise à jour par le rappel, et seulement après traitement ; champ de saisie NEXUS et VALUE FIELD retiré après traitement ; 4 menus ouverts puis fermés sans écriture) ; 9 destructions avant traitement (état du processeur inchangé, aucun menu restant ; dont 2 destructions avec une saisie ouverte) ; 30 cycles d'éditeur pendant des restaurations d'état sur un autre thread ; 53 vérifications, 0 écart |

Barrière Linux PASS (208 critères, seul échec AUT-02 connu). Vérification clang (`-fsyntax-only`) des fichiers modifiés,
avant l'envoi (leçon de `0849bbc`) : 0 erreur.

Ajout constaté en lisant JUCE, déclaré : chaque commande suit son paramètre par `juce::ParameterAttachment`, qui
diffère lui aussi la mise à jour (`AsyncUpdater`) quand la valeur change hors du fil principal. Ce mécanisme de JUCE
annule ses mises à jour en attente à sa destruction ; le cas (d) l'exerce (restaurations d'état sur un autre thread
pendant la création et la destruction de l'éditeur).

### F-00 — résultats macOS et AddressSanitizer

**macOS (CI, run 75, `6e50986`)** : ROB-ASYNC **PASS**, 53 vérifications, 0 écart. La file y est traitée par la boucle
d'exécution du système (`CFRunLoopRunInMode`) : le témoin passe, les sept contrôles positifs passent, les neuf
destructions avant traitement laissent l'état du processeur intact et aucun menu ouvert, les 30 cycles de concurrence
passent. Barrière macOS PASS (208 critères, seul AUT-02 connu). Campagne GC-01 du run lue (`gc01-campagne.txt`) :
**aucun dépassement reproductible** (GS-01 : 0 sur 42 séries, 7 non concluantes ; GS-06 : 0 sur 5) ; GS-05 (surcoût de
l'éditeur, information) ×1,18, contre ×1,22 à la campagne finale de R2-E. PERF-ROB est **clos**.

**AddressSanitizer (information, Linux, compilation locale `RelWithDebInfo`)**. Options : `detect_leaks=0` (fuites
hors sujet) et `alloc_dealloc_mismatch=0`. Cette seconde option est déclarée : l'exécutable de test remplace
`operator new` et `operator delete` pour compter les allocations, mais pas la variante `nothrow` utilisée par
`std::stable_sort` ; sous AddressSanitizer seulement, la mémoire allouée par cette variante est rendue par le
`delete` du test. Les 188 rapports de ce type du premier passage portaient tous sur ce couple (bibliothèque standard,
cadre de test) ; hors AddressSanitizer, la variante `nothrow` passe par l'`operator new` du test et le couple est cohérent.

- ROB-ASYNC sous AddressSanitizer : PASS, aucune erreur mémoire.
- **Une erreur réelle, dans un test** : lecture après libération dans AX-02 (`testR2CTabOrder`, R2-C). Le parcours au
  clavier gardait des pointeurs bruts sur les composants traversés. Un libellé éditable crée un champ de saisie
  temporaire en recevant le focus et le détruit au Tab suivant ; le test relisait ensuite ce champ détruit
  (`isParentOf`). Défaut du test, sans effet sur le produit. Correction : pointeurs gardés en `SafePointer`, champs
  détruits ignorés ; parcours et ordres comparés inchangés. AX-02 reste PASS (224 commandes, 0 écart) sous Linux.
- Après correction : suite complète sous AddressSanitizer, **0 erreur mémoire** (208 critères ; seul AUT-02 en échec,
  connu). Avec NET-INV (F-01, `517ef5c`) : 209 critères, 0 erreur mémoire, barrière PASS.

## F-00b — noms des groupes d'ENGINEERING lus dans le référentiel (EC-27)

Critère (enregistré avec la revue des réserves, `RESERVES-REVIEW-2026-11-30.md`) : les cinq groupes lus par
`nomenclatureText` (`eng.group.network`, `.modulation`, `.banklab`, `.state`, `.tools`) ; exemption retirée du test ;
aucun changement visible.

| ID | Résultat |
|---|---|
| P1-APPLY | **PASS** : 326 occurrences P1, **324 appliquées** (319 avant), 2 sans élément de production (`eng.view.neural`, `eng.view.table` : la bascule NEURAL / TABLE, objet même de R2-F), liste fermée |
| B204-APPLY | **PASS** : 2 211 appliquées, 5 sans élément (liste fermée) |
| ENG-NAV, WS-E07 | PASS : mêmes cinq libellés à l'écran, navigation identique |

macOS (run 75, `6e50986`) : P1-APPLY 324 / 326, B204-APPLY 2 211 / 2 216 (5 sans élément, liste fermée), ENG-NAV et
WS-E07 PASS, résultats identiques à Linux. EC-27 est réduit aux deux libellés de la bascule NEURAL / TABLE (à produire en
R2-F) et aux trois P2 déjà listés.

## F-01 — état des lieux mesuré des trois réseaux (protocole enregistré avant mesure)

### Objet

Décrire ce que l'éditeur offre **aujourd'hui** pour les trois réseaux, exigence par exigence (NN-01 à NN-27, dont NN-25
de la matrice d'acceptation), et publier l'état « avant » : chiffres et captures. Aucun code de production n'est modifié
par cette étape (`ui/`, `plugin/`, `source/` inchangés). Rien n'est jugé contre les exigences NN : elles visent les
futures vues NEURAL et TABLE. Les relevés sont des constats, point de départ et base de comparaison de F-02 et suivantes.

DV-01 (OD-14) : consigné le 2026-11-30 (`6516b69`) dans `V1-UI-UX-DESIGN.md` et `V1-ARCH-UI-03-SPEC.md`.

### Ce qui existe (relevé du code)

| Réseau | Outil d'ENGINEERING | Éléments |
|---|---|---|
| FM | FM NETWORK (outil 0) | Liste des 10 topologies préréglées ; texte d'aide ; grille 4 × 4 (`NetGrid`) : par emplacement, une profondeur NEXUS micro, la classe et l'identifiant de route (ou l'aperçu « ADD: I / D (T2) »), la profondeur effective, un bouton + ROUTE / − ROUTE ; graphe **en lecture seule** (`NetworkView`, cadre plat), WT à gauche, BUS à droite, OP1 à OP4 **en colonne** au centre, ports de WT confondus avec le nœud WT |
| CROSS | CROSS NETWORK (outil 1) | Deux grilles du même type : WT → OP1…OP4 (4 cellules) et {OP1…OP4, BUS} → 7 ports de WT (35 cellules), repliées en bandes, dans une zone qui défile verticalement. **Pas de graphe** |
| Matrice | MODULATION (outil 2) | Rangée d'ajout (source, destination, « = Inspector », cadence, profondeur, + LINK, filtre texte) ; résumé ; une rangée par lien (source, destination → Inspector, profondeur, courbe, bouton CURVE, cadence, « via », actif, retrait, état) ; éditeur de courbe. **Pas de graphe** |

Le moniteur de PERFORMANCE (mode RÉSEAU) montre le même graphe `NetworkView`, avec la monture R1.

### États mesurés

Construits par les transactions existantes, comme le ferait l'utilisateur (`applyTopology`, `modAdd`) :

- **S0** : état initial du processeur (routes et liens présents relevés, pas supposés) ;
- **S55** : les 55 routes autorisées présentes (une transaction d'ajout des routes manquantes ; classes calculées par
  B-T2) ;
- **S64** : matrice pleine, **64 liens vers 64 destinations modulables distinctes**, réparties dans tous les domaines
  (destinations prises à intervalle régulier dans l'ordre du registre), sources en rotation sur les 33 sources,
  profondeurs de signe alterné, cadence audio demandée pour les 16 premiers liens dont la destination l'accepte, courbes
  variées. Un 65e ajout est tenté : il doit être refusé (capacité).

### Mesures (test `testR2FInventory`, résultat NET-INV)

| Mesure | Détail |
|---|---|
| M1 Emplacements | FM NETWORK et CROSS NETWORK : cellules de route trouvées ; pour chacune, la commande de profondeur et le paramètre auquel elle est liée (`*.depth` de l'emplacement) ; chaque emplacement une fois ; cellules pour une paire non autorisée (0 attendu) |
| M2 Graphe actuel | À S0 et S55, d'après les règles de dessin du code (`NetworkView::paint`), pas par analyse d'image : routes dessinées ; tracés distincts (deux routes de même origine et de même nœud d'arrivée sont dessinées sur le même tracé : les 7 ports de WT sont confondus) ; libellés de liaison à une position identique ; liaisons FM qui passent par un autre opérateur (opérateurs alignés en colonne) ; corps des libellés de nœud à 75 % de zoom, comparé au plancher de 9 px (OD-06) |
| M3 Coût de rendu du graphe actuel | Durée d'un dessin complet de `NetworkView` dans une image, à sa taille dans FM NETWORK à 1440 × 900, à l'échelle 1 et 2 (écran Retina) : 30 dessins à S0 et à S55, médiane et maximum. Linux (rendu logiciel) et macOS (CI, rendu CoreGraphics, machine virtuelle) |
| M4 Matrice à 64 liens | Liens acceptés et 65e refusé ; rangées dans MODULATION ; rangées entièrement visibles sans défilement à 1440 × 900, 1180 × 760 et 960 × 640 ; hauteur de la liste ; composants créés par la liste ; états des liens par raison (`ModInactive`) ; durée d'une **reconstruction complète** de la liste (ce que déclenche chaque frappe dans le filtre), 10 mesures ; durée d'un **rafraîchissement à 30 Hz** de l'outil sans changement (`tick`), 30 mesures ; durée d'un **dessin complet** de l'outil, 30 mesures, échelles 1 et 2 ; médiane et maximum |
| M5 Filtre de la matrice | Saisie d'un filtre par la file de messages (chemin réel du champ) : rangées restantes ; état du processeur (octets) identique avant et après (NN-11, INV-03, sur le filtre existant) |
| M6 Clavier | Par outil, à S55 et S64 : commandes atteintes par la tabulation (parcours de JUCE, `KeyboardFocusTraverser`) ; présence du bouton de route de chaque emplacement dans ce parcours ; commande de profondeur d'un lien de matrice atteignable ou non |
| M7 Captures | FM NETWORK et CROSS NETWORK à S55, MODULATION à S64, aux trois tailles ; contenu complet de la zone qui défile (grilles CROSS, liste des 64 liens) et graphe seul à l'échelle 2, à 1440 × 900. Sous macOS par la CI, sous Linux en local |

Les durées sont des **informations**. Sur la CI macOS (machine virtuelle partagée), elles ne valent pas mesure sur la
machine de recette. Le budget candidat de NN-25 (≤ 2 ms par image, 64 + 55 liaisons) vise les nouvelles vues. C'est un
seuil candidat : il sera soumis au propriétaire avant la mesure du prototype PT-03 (F-02), avec ceux de NN-12 (25 %),
NN-13 (24 liaisons) et NN-16.

### Critère (enregistré avant mesure)

| ID | Critère |
|---|---|
| NET-INV | Relevé complet : 16 cellules FM et 39 CROSS trouvées, chacune liée à la profondeur de son emplacement, chaque emplacement une fois, aucune cellule pour une paire non autorisée ; S55 atteint (55 routes) ; S64 atteint (64 liens, 65e refusé) ; 64 rangées dans MODULATION ; toutes les durées relevées (nombre d'échantillons prévu) ; filtre sans écriture ; captures écrites. **Aucun seuil sur les valeurs relevées** (constats) |
| Invariant | Étape sans code de production : `ui/`, `plugin/`, `source/` inchangés par les commits de F-01 ; barrière Linux et macOS inchangée hors ajout de NET-INV |

### Relevé par exigence (méthode)

| Exigence | Objet | Méthode du relevé |
|---|---|---|
| NN-01 | Huit états de route | Audit de la grille et du graphe ; captures (M7) |
| NN-02 | Profondeur configurée et activité | Audit (données lues : paramètres, `effectiveDepth`, `edgeGain`) |
| NN-03 à NN-08, NN-26 | Interdits ; modèles propres aux trois réseaux | Audit des chemins d'écriture de chaque outil |
| NN-09, NN-10 | Positions fixes, aucun déplacement | M2 ; audit |
| NN-11 | Filtres sans écriture | M5 ; audit |
| NN-12 | Focus et estompage | Audit |
| NN-13 | Densité 16 / 39 / 64, faisceaux | M2, M4, M7 |
| NN-14 | Libellés sans chevauchement | M2 |
| NN-15 | Clavier | M6 ; audit |
| NN-16 | Libellés de nœud à 75 % | M2 |
| NN-17 à NN-24 | Double vue NEURAL / TABLE | Audit : aucune bascule n'existe aujourd'hui ; ce qui en tient lieu |
| NN-25 | Coût de rendu | M3, M4 (information) |
| NN-27 | Routes inactives atteignables | M1, M6 ; audit |

### F-01 — résultats Linux (`517ef5c`, compilation locale)

NET-INV **PASS** : relevé complet, 0 écart. Barrière Linux PASS (209 critères, seul AUT-02 connu). Valeurs détaillées :
`f01-inventory.csv` (sous macOS : dans les preuves du run de la CI). Les durées Linux sont celles du rendu logiciel de
JUCE dans un serveur X virtuel : informations seulement.

| Mesure | Relevé |
|---|---|
| S0 | 3 routes, 0 lien de matrice |
| M1 | FM NETWORK : 16 cellules, une par emplacement, chacune liée à la profondeur de son emplacement, 16 boutons de route. CROSS NETWORK : 39 cellules (4 WT → OPn, 35 vers les ports de WT), 39 boutons. Doublons 0, hors type 0. Toutes les positions des grilles sont des emplacements autorisés : la « paire inexistante » n'y apparaît jamais |
| S55 | 55 routes, dont 45 en D (T2) (classes calculées par B-T2 lors de l'ajout groupé) |
| M2 graphe actuel | S0 → S55 : 3 → 55 routes dessinées sur 3 → 25 tracés distincts. 35 routes sur un tracé partagé : les 7 ports de WT étant confondus, les 7 routes d'une même source suivent la même courbe. 39 des 51 libellés de liaison sont à la même position qu'un autre (texte superposé, illisible : `f01-graphe-s55-x2.png`). 6 liaisons FM passent par un autre opérateur ; les 12 liaisons FM non bouclées se superposent sur la colonne des opérateurs |
| M3 coût du graphe actuel | Graphe de 420 × 736 px. Médianes : S0 0,92 ms (×1) et 1,67 ms (×2) ; S55 2,26 ms (×1) et 3,73 ms (×2) ; maximums S55 2,57 et 4,94 ms |
| S64 | 64 liens, 0 refus en route, cadence audio demandée pour 16 ; 65e refusé (« matrice : plus de 64 connexions ») ; 58 liens actifs, 6 inactifs (« suiveur : destination en amont du point mesuré (cycle audio) »). Le registre compte **486 destinations modulables** sur 703 paramètres (la spécification écrit « 703 destinations potentielles » : c'est le nombre de paramètres) |
| M4 matrice à 64 liens | 64 rangées de 30 px (60 px, sur deux lignes, sous 1 000 px de large), liste de 2 048 px, 1 024 composants. Rangées visibles sans défilement : 22 à 1440 × 900, 17 à 1180 × 760, 6 à 960 × 640. Reconstruction complète de la liste (à chaque frappe dans le filtre) : 7,2 ms (max 8,3). Rafraîchissement à 30 Hz sans changement : 0,12 ms (max 0,29). Dessin complet de l'outil : 8,9 ms (×1) et 17,2 ms (×2) |
| M5 filtre | « LFO1 » : 2 rangées, 64 après effacement ; état du processeur identique octet par octet |
| M6 clavier | FM NETWORK : 36 arrêts de tabulation ; 16 / 16 boutons de route et 16 / 16 profondeurs atteints. CROSS NETWORK : 81 arrêts ; 39 / 39 et 39 / 39. MODULATION à 64 liens : 586 arrêts ; profondeur des liens **0 / 64 atteinte** (curseur JUCE, non focalisable par défaut) ; listes déroulantes 256 / 256 |
| M7 | 12 captures écrites (FM et CROSS à S55, MODULATION à S64, aux trois tailles ; contenu complet de CROSS ; liste des 64 liens ; graphe à l'échelle 2) |

### État avant, exigence par exigence (constats)

| Exigence | Aujourd'hui |
|---|---|
| NN-01 états de route | Grilles FM et CROSS : états lisibles en texte. Route absente : « OFF · ADD: I » ou « OFF · ADD: D (T2) », profondeur grisée. Route présente : « I » ou « D (T2) », identifiant, profondeur effective ; signe de la profondeur sur la commande. Le fondu (`edgeGain`) n'y est pas montré. Graphe : routes présentes seulement (aucune liaison fantôme) ; retard en tirets ; fondu en opacité ; **ni flèche ni signe** (épaisseur d'après la valeur absolue). Matrice : raison d'inactivité en texte dans la rangée |
| NN-02 profondeur et activité | Grilles : profondeur configurée (commande) et effective (« eff », télémétrie publiée) distinctes. Graphe : épaisseur d'après la profondeur **effective**, opacité d'après le fondu ; la profondeur configurée n'y figure pas. Matrice : aucune activité dans la liste (l'Inspector donne l'Effective de la destination). Aucune activité non publiée n'est affichée |
| NN-03 à NN-08, NN-26 | Respectés : seuls les 55 emplacements ont une cellule ; la matrice ne propose que des destinations modulables ; ajout et retrait par les transactions validées (`applyTopology`, `modAdd`, `modUpdate`, `modRemove`), profondeurs par `ParamLink` ; aucun réordonnancement ; les trois réseaux gardent des présentations propres (grille 4 × 4, grilles bipartites, liste) |
| NN-09, NN-10 positions | Graphe : positions fixes, mais pas la disposition spécifiée (opérateurs en colonne et non en losange, ports de WT confondus) ; ni graphe CROSS séparé ni graphe de matrice. Grilles : cellules fixes, rien ne bouge à l'ajout ou au retrait. Liste de la matrice : un retrait reconstruit la liste et remonte les rangées suivantes |
| NN-11 filtres | Matrice : filtre texte (source, destination, StableID), sans écriture (M5). Aucun filtre par état ou par domaine ; aucun filtre dans FM et CROSS |
| NN-12 focus | Ni focus de nœud ni estompage |
| NN-13 densité | Graphe illisible à 55 routes (M2), sans faisceau. Grilles : 55 cellules toujours présentes ; CROSS défile. Matrice : 22 rangées sur 64 visibles à 1440 × 900, 6 à 960 × 640 |
| NN-14 libellés | Graphe : libellés de liaison toujours dessinés, 39 sur 51 superposés à S55 |
| NN-15 clavier | Grilles : Tab de cellule en cellule, profondeur au clavier, bouton de route ; pas de flèches de nœud en nœud ; graphe non focalisable. Matrice : 586 arrêts à 64 liens ; profondeur d'un lien inatteignable au clavier |
| NN-16 75 % | Libellés de nœud du graphe : 10 px logiques (code), 7,5 px à 75 %, sous le plancher de 9 px. Noms de lignes et de colonnes des grilles : 11 px logiques, 8,25 px à 75 % |
| NN-17 à NN-24 double vue | Pas de bascule. FM : grille (rôle de TABLE) et graphe en lecture seule côte à côte ; CROSS : grille seule ; matrice : liste seule. Identités : « id N » dans les grilles, « #N » dans la liste, absentes du graphe ; StableID de profondeur dans l'Inspector après sélection de la commande. Sélection : commande de profondeur → Inspector ; bouton de destination d'un lien → Inspector sur la destination (pas sur le lien) ; le graphe ne sélectionne rien. Colonnes de la liste : source, destination, profondeur, courbe, cadence, via, actif, état. **LOCK absent** (le champ `locked` existe dans le modèle) ; polarité, inversion, offset et lissage non éditables. Classe causale : « D (T2) » dans les grilles, « D » dans le graphe |
| NN-25 coût de rendu | Information (Linux) : graphe actuel 2,26 ms à 55 routes (×1) ; outil MODULATION 8,9 ms à 64 liens (×1) |
| NN-27 routes inactives | Grilles : chaque emplacement inactif a sa cellule, atteignable à la souris et au clavier, avec l'aperçu de classe avant validation : respecté. Graphe : routes inactives absentes. Matrice : ajout par la rangée d'ajout, au clavier compris |

### F-01 — résultats macOS (CI, run 76, `517ef5c`)

NET-INV **PASS** (0 écart) ; barrière macOS PASS (209 critères, seul AUT-02 connu). Relevés structurels identiques à
Linux : M1 (16 et 39 cellules), S55 (55 routes dont 45 en D (T2)), S64 (64 liens, 65e refusé, 58 actifs), M2, M4
(rangées, 22 / 17 / 6 visibles), M5 (filtre sans écriture), M6 (36, 81 et 586 arrêts ; profondeur des liens 0 / 64
atteinte). Captures et `f01-inventory.csv` dans
`B2-PRODUCTION-INTEGRATION/PB/runs/macos/run76-517ef5c/`.

Durées macOS (machine virtuelle de la CI, rendu CoreGraphics ; informations, pas mesures de recette) :

| Mesure | Médiane (max) |
|---|---|
| Graphe actuel, S0 | 0,51 ms (0,90) à l'échelle 1 ; 1,33 ms (1,95) à l'échelle 2 |
| Graphe actuel, S55 | 2,47 ms (2,99) à l'échelle 1 ; **5,36 ms (8,47) à l'échelle 2** |
| MODULATION à 64 liens, reconstruction complète de la liste | 6,9 ms (7,2) |
| MODULATION à 64 liens, rafraîchissement à 30 Hz sans changement | 0,15 ms (0,21) |
| MODULATION à 64 liens, dessin complet de l'outil | 13,9 ms (17,4) à l'échelle 1 ; **32,3 ms (47,8) à l'échelle 2** |

Lecture : le graphe actuel, qui ne montre que 55 routes sans la matrice, dépasse déjà sur cette machine virtuelle le
budget candidat de NN-25 (2 ms par image) : 2,47 ms à l'échelle 1 et 5,36 ms à l'échelle 2 (écran Retina). La machine
de recette (Mac Studio M4 Max) est plus rapide que cette machine virtuelle ; l'écart n'est pas mesuré. Le coût de la future vue NEURAL dépendra de ce
qu'elle dessine et de ce qui est mis en cache ; il sera mesuré sur le prototype de F-02 (PT-03), budget confirmé par le
propriétaire avant mesure.

Campagne GC-01 du run 76 lue (`gc01-campagne.txt`) : aucun dépassement reproductible (GS-01 : 0 sur 42, 4 non
concluantes ; GS-06 : 0 sur 5) ; GS-05 ×1,24, non concluant (aucun code de production modifié par F-01 : écart de
bruit de la machine virtuelle).

### Bilan de F-01

État de départ établi, sans changement du produit. Les **grilles** de FM et CROSS remplissent déjà le rôle de vue
TABLE : chaque emplacement y est présent, atteignable à la souris et au clavier, avec la classe causale et l'aperçu
avant ajout. Le **graphe** actuel est en lecture seule, n'existe que pour FM et CROSS ensemble, confond les ports de WT,
aligne les opérateurs et superpose ses libellés : il devient illisible à densité maximale. La **matrice** n'a qu'une
liste : à 64 liens, un tiers des rangées est visible à 1440 × 900 et un dixième à 960 × 640 ; la profondeur d'un lien
n'est pas atteignable au clavier ; la colonne LOCK manque. Ces constats sont la base de F-02.

## F-02 — maquettes NEURAL / TABLE et prototype PT-03 (protocole enregistré avant mesure)

### Objet

Proposer au propriétaire l'aspect et le comportement des vues NEURAL des trois réseaux, et les compléments de leurs vues
TABLE, sur les données réelles, pour un choix sur captures macOS (F-02a). Puis mesurer le coût de rendu de la vue
retenue (PT-03, NN-25), budget confirmé avant la mesure (F-02b).

### Forme

- **Prototype de peintre partagé** `ui/r2/R2Network.h` / `.cpp` : construction des scènes (positions fixes des nœuds,
  liaisons, faisceaux, focus) à partir du modèle réel (routes de `Topology`, profondeurs des paramètres, télémétrie
  publiée, liens de `ModMatrix`), puis dessin. Il **n'est pas branché** dans l'éditeur en F-02 : aucun changement
  visible du produit. Il est écrit dans `ui/r2/` pour être repris tel quel en F-03 si le propriétaire le retient, comme
  les peintres R1 de R2-B2. Les maquettes de PT-06 (R2-C) étaient dessinées à part ; ici le prototype dessine avec le
  moteur de rendu du produit, ce qui permet aussi la mesure PT-03 sur le même code.
- **Planches** rendues par un test (`testR2FMockups`, résultat NET-MOCK) : capture réelle de l'outil d'ENGINEERING dont
  la zone de contenu est remplacée par la vue proposée (montage). Chaque planche porte la mention « MAQUETTE —
  PROPOSÉE ». Linux en local pour la mise au point ; macOS par la CI pour le choix du propriétaire.
- **États** : S0, S55 et S64 de F-01 (mêmes constructions par les transactions existantes).
- **Ajout déclaré avant le premier rendu (2026-11-30)** : à S55, toutes les profondeurs de route valent 0 sauf trois ;
  les épaisseurs de liaison ne s'y voient pas. Les planches FM et CROSS utilisent donc **S55p** : S55 dont les 55
  profondeurs sont posées par le chemin hôte des paramètres (`setValueNotifyingHost`), selon un motif déterministe
  (signes alternés sur les ports bipolaires). Puis le moteur réel traite une seconde de blocs avec une note tenue : les
  profondeurs effectives, fondus et valeurs de sources affichés sont ceux qu'il publie. Aucune valeur n'est inventée.

### Ce que montrent les planches

| Vue | Règles appliquées |
|---|---|
| NEURAL FM | Losange : OP1 en haut, OP2 à droite, OP3 en bas, OP4 à gauche (NN-09). Les deux sens d'une paire sont courbés de part et d'autre. Rétroactions en boucle vers l'extérieur. Flèche à l'arrivée. Épaisseur selon la profondeur configurée ; trait intérieur pour l'Effective quand elle est publiée et différente (NN-02). D (T2) : marque « D » et pastille de retard au port d'arrivée (NN-01, NN-24). Fondu : opacité. Liaisons fantômes en pointillé fin au survol, au focus ou avec SHOW AVAILABLE (NN-27). Libellés de liaison au survol et au focus seulement ; libellés de nœud fixes, 12 px logiques au moins (NN-14, NN-16) |
| NEURAL CROSS | Colonne WT à gauche (ports dans l'ordre phase, FREQ, X, Y, Z, LVL, CHAR, et la sortie de WT), colonne OP1 à OP4 et BUS à droite (NN-09). Profondeur négative des ports bipolaires : tirets longs et flèche creuse (NN-01). Au-delà de 24 liaisons visibles, les liaisons d'une source vers les ports de WT forment un faisceau avec compteur, déplié au focus (NN-13) |
| NEURAL matrice | Sources par famille à gauche (MIDI, ENV, LFO, RANDOM / CHAOS, MACRO, FOLLOWER, Y2), destinations liées par domaine à droite (WT, FM, CROSS, DST, FLT, ENV / LFO, OUT), insertion en fin de groupe (NN-09, NN-10). Au-delà de 24 liaisons visibles : faisceaux d'une source vers un domaine, avec compteur, dépliés au focus (NN-13). Polarité à l'origine (losange plein Centered, creux Free), INV, lien inactif en pointillé gris, raison au focus (§2 de la spécification) |
| Commun | Focus : liaisons du nœud en évidence, les autres à 25 % (NN-12). Barre de l'outil : NEURAL / TABLE, filtres par état, domaine et texte, SHOW AVAILABLE (NN-11, NN-23). Carte de focus : liaison sélectionnée, identité de route, profondeur et son StableID, classe, Effective (NN-18, NN-19) |
| TABLE | FM et CROSS : grilles actuelles, ou liste à colonnes SOURCE → DEST, DEPTH, CLASS, STATUS (NN-22). Matrice : liste actuelle complétée de LOCK et de la profondeur au clavier |

### Choix soumis au propriétaire (cases à cocher, captures macOS montrées avant)

| Choix | Options |
|---|---|
| C1 Tracé des liaisons | Courbes organiques (référence d'ambiance) ou tracé orthogonal |
| C2 TABLE de FM et CROSS | Grilles actuelles ou liste à colonnes |
| C3 Valeurs candidates | Estompage 25 % (NN-12), faisceaux au-delà de 24 liaisons visibles (NN-13), budget de 2 ms par image (NN-25) : confirmées ou modifiées avant la mesure PT-03 |

### Critère NET-MOCK (enregistré avant mesure)

Planches complètes : toutes écrites ; scènes construites sur les données réelles (FM 16 liaisons à S55, CROSS 39 dont les
4 WT → OPn, matrice 64 liens à S64) ; positions des nœuds identiques avant et après l'ajout et le retrait d'une route et
d'un lien (NN-09, NN-10, sur la géométrie du prototype) ; aucun chevauchement entre libellés de nœud (NN-14) ; libellés
de nœud de 12 px logiques au moins (NN-16) ; aucune écriture dans le processeur par la construction ou le dessin des
scènes (état identique octet par octet). Ce critère porte sur les maquettes ; l'acceptation des vues relève de F-03 et
suivantes.

### PT-03 (F-02b)

Protocole complété et enregistré après le choix du propriétaire et avant la mesure : durée d'un dessin complet de
chaque vue NEURAL retenue à densité maximale (FM 16, CROSS 39, matrice 64, et la somme 64 + 55), échelles 1 et 2, 30
dessins, médiane et maximum, Linux et macOS (CI), avec et sans mise en cache des parties fixes ; jugement contre le
budget confirmé en C3. Repli prévu par la spécification si le budget n'est pas tenu : n'animer que les nœuds.

### F-02a — résultats Linux (`5ccf965`, compilation locale)

NET-MOCK **PASS** : 15 planches ; données réelles (FM 16 liaisons à S55p, CROSS 39 dont les 4 WT → OPn, matrice 64 liens
à S64) ; **0 nœud déplacé** après l'ajout ou le retrait d'une route et d'un lien ; 251 libellés de nœud, **0
chevauchement, 0 sous 12 px** ; état du processeur identique octet par octet avant et après les planches. Barrière Linux
PASS (210 critères, seul AUT-02 connu). Vérification clang : 0 erreur. Le peintre n'est pas branché : aucun changement
visible du produit.

| Planche | Contenu |
|---|---|
| `f02-fm-neural-s55p-1440x900.png`, `f02-fm-neural-focus-1440x900.png` | FM en losange à densité maximale (16 liaisons) ; focus sur OP2 et route OP2 → OP1 sélectionnée (étiquette et carte de focus) |
| `f02-fm-neural-s0-available-1440x900.png` | État initial avec SHOW AVAILABLE : 15 emplacements libres en pointillé, classe d'ajout annoncée (« D » si l'ajout serait D (T2)) |
| `f02-cross-neural-organic-1440x900.png`, `f02-cross-neural-orthogonal-1440x900.png` | CROSS, 39 routes en faisceaux (5 vers les ports de WT, 1 vers les opérateurs), moyeux et éventails ; choix C1 |
| `f02-cross-neural-focus-1440x900.png` | OP2 au focus : ses 7 routes dépliées vers les ports, profondeurs négatives en tirets à pointe creuse |
| `f02-mod-neural-organic-1440x900.png`, `f02-mod-neural-orthogonal-1440x900.png` | Matrice à 64 liens : 32 sources par famille, 7 domaines, faisceaux ; choix C1 |
| `f02-mod-neural-focus-1440x900.png` | Domaine FLT au focus : tiroir aligné sur le domaine, 7 liens dépliés, lien sélectionné |
| `f02-mod-neural-filter-1440x900.png` | Filtre « lfo » : 9 liens, sous le seuil, un par un vers leurs destinations |
| `f02-fm-table-list-1440x900.png`, `f02-cross-table-list-1440x900.png` | Choix C2, option B : liste à colonnes (option A : grilles actuelles, captures de F-01) |
| `f02-*-neural-960x640.png` | Petite taille : vue sans carte de focus ; matrice à sources repliées par famille (rangées sous 14 px) |

Mise au point avant toute présentation au propriétaire (déclarée) :

- Premier rendu : les faisceaux de CROSS aboutissaient à un point situé devant le port Y, ce qui laissait croire qu'ils
  y entraient tous. Corrigé : moyeu en retrait et éventail vers chaque port atteint (et vers chaque opérateur).
- Premier rendu : la matrice repliait les familles de sources dès 1440 × 900 (rangées sous 15 px). Seuil ramené à des
  rangées de 14 px (libellés de 12 px) : les 32 sources sont visibles une à une à 1440 × 900 ; repli à 960 × 640.
- Compteurs de faisceau superposés : chaque compteur prend la première place libre le long de son faisceau ; un
  compteur sans place libre n'est pas dessiné (NN-14).
- Constat de conception : à S64 (64 liens, 2 par source, vers 64 destinations distinctes), les faisceaux source →
  domaine sont presque tous d'un seul lien ; la réduction vient du regroupement des destinations en 7 domaines. Avec des
  presets réels (plusieurs liens d'une source vers un même domaine), les faisceaux réduiront davantage : à vérifier en
  production sur des presets réels.

Taille des scènes : 1062 × 592 px (FM) et 1062 × 626 px (CROSS, matrice) à 1440 × 900 avec la carte de focus ;
892 × 332 px à 960 × 640, sans carte.

### F-02a — résultats macOS (CI, run 77.2, `5ccf965`) et choix du propriétaire

NET-MOCK **PASS** sous macOS : 15 planches, mêmes contrôles qu'en Linux (0 nœud déplacé, 251 libellés de nœud sans
chevauchement ni corps sous 12 px, état du processeur inchangé). Barrière macOS PASS (210 critères, seul AUT-02 connu).
Campagne GC-01 du run lue (`gc01-campagne.txt`) : **aucun dépassement reproductible** (GS-01 : 0 sur 42, 3 non
concluantes ; GS-06 PASS) ; GS-05 ×1,22, dans le seuil. Les relances du run (77.2) et du job RTSan d'ARCH-G4 tiennent
à l'attente des machines macOS de la CI (travaux annulés au bout de 15 minutes de file), pas au code.

Présentation au propriétaire : cinq planches de comparaison assemblées à partir des captures macOS (images juxtaposées
et réduites, non retouchées). Réponses (cases cochées, 2026-11-30) : direction **validée** ; tracé **courbes
organiques** ; TABLE de FM et CROSS en **liste à colonnes** ; valeurs **gardées** (25 %, 24 liaisons, 2 ms). Ces valeurs
deviennent les seuils de NN-12, NN-13 et NN-25 pour R2-F.

## F-02b — PT-03 : coût de rendu de la vue NEURAL retenue (protocole enregistré avant mesure)

### Objet

Mesurer le temps de dessin des trois vues NEURAL retenues (tracé organique) à densité maximale, et conclure sur NN-25
(budget de 2 ms par image confirmé par le propriétaire), avant la production (F-03). NN-25 est un critère de
faisabilité à seuil candidat (matrice d'acceptation : F + SC) : le livrable est la mesure et sa conclusion.

### Mesure (test `testR2FCost`, résultat NET-COST)

- **États** : S55p (FM 16 liaisons, CROSS 39) et S64 (matrice 64 liens), moteur réel une seconde (Effective publiée),
  mêmes constructions que NET-MOCK.
- **Vues** : FM, CROSS (faisceaux) et matrice (faisceaux), dans la disposition des planches à 1440 × 900 (monture plate
  et scène), sans focus et avec focus (FM : OP2 ; CROSS : OP2 ; matrice : domaine FLT, lien sélectionné), car le
  dépliage ajoute des liaisons. Échelles 1 et 2 (écran Retina).
- **Deux façons de dessiner** :
  (a) **complète** : monture et scène entières à chaque image ;
  (b) **parties fixes en cache** : monture, en-têtes et éventails dans une image de fond, nœuds et étiquette dans une
  image de premier plan, préparées une fois (elles ne changent qu'au focus, à la sélection ou au redimensionnement) ;
  à chaque image : fond posé, liaisons redessinées, premier plan posé.
- 3 dessins de chauffe puis 30 dessins mesurés par cas ; médiane et maximum ; Linux (information) et macOS (CI).
- Somme FM + CROSS + matrice (64 + 55 liaisons) relevée pour information : les trois vues sont des outils distincts,
  jamais dessinés dans la même image (interprétation déclarée de « 64 + 55 liaisons »).

### Critère (enregistré avant mesure)

| ID | Critère |
|---|---|
| NET-COST | Barrière : relevé complet (3 vues × 2 états de focus × 2 échelles × 2 façons, 30 dessins chacun ; données réelles comme NET-MOCK ; aucune écriture dans le processeur) |
| NN-25 (conclusion, dans le texte du résultat et ici) | Sous macOS (machine virtuelle de la CI, plus lente que la machine de recette : mesure par excès), à l'échelle 2 : pour chaque vue et chaque état de focus, la médiane d'au moins une des deux façons ≤ 2,0 ms. La façon qui tient le budget est retenue pour F-03. Sinon : repli de la spécification (liaisons figées dans l'image, redessinées seulement sur changement de structure ou de profondeur, pas à 30 Hz), mesuré de la même façon, et décision du propriétaire |

### F-02b — résultats de PT-03

**Linux** (`5a7173e`, rendu logiciel, information) : NET-COST PASS (24 cas) ; NN-25 tenu pour 0 cas sur 6.

**macOS** (CI, run 78.3, `980af42`, machine virtuelle) : NET-COST **PASS** (24 cas × 30 dessins, état du processeur
inchangé). Médianes à l'échelle 2 (Retina) :

| Vue | Sans focus : complète / en cache | Avec focus : complète / en cache |
|---|---|---|
| FM (16) | 5,33 / 14,36 ms | 5,61 / 14,34 ms |
| CROSS (39, faisceaux) | 8,03 / 15,56 ms | 9,99 / 17,56 ms |
| Matrice (64, faisceaux) | 15,63 / 25,39 ms | 17,54 / 26,70 ms |

À l'échelle 1 : FM 1,54 ms, CROSS 2,46 ms, matrice 6,49 ms (dessin complet, sans focus). Somme FM + CROSS + matrice à
l'échelle 2 (information) : 28,99 ms.

**Conclusion : NN-25 n'est pas tenu (0 cas sur 6) sur la machine virtuelle de la CI**, ni en dessin complet ni avec les
parties fixes en cache. Le cache est plus lent que le dessin complet sur cette machine : poser deux images transparentes
de la taille de la vue coûte plus que de dessiner les liaisons sur un fond presque vide. La machine de recette est plus
rapide ; l'écart n'est pas mesuré et ne suffit pas à conclure. Conformément au protocole : mesure du repli, puis décision
du propriétaire.

Campagne GC-01 du run 78.3 lue (`gc01-campagne.txt`) : **un dépassement reproductible**, ENG-8@100 (DIAGNOSTICS),
×1,80 (courant 8,98 et 9,20 ms contre 5,25 et 4,87 ms à la référence, dispersion 0,08) ; GS-01 ECHEC pour ce run.
Déclaré. Cause : la réserve connue DB2-14 (vitesse de rendu de DIAGNOSTICS, ×1,27 à ×1,64 et non concluante aux runs 71 à
76 ; ×1,33 à la campagne finale de R2-E). Ce run l'a mesurée avec une dispersion faible. R2-F ne touche pas DIAGNOSTICS :
depuis la clôture de R2-E (`bb44e23`), le code de production n'a changé que par les noms des groupes (constructeur), la
fermeture des menus (destructeur) et le peintre R2Network, non branché. À remesurer par la campagne ciblée de F-03d ;
DB2-14 passe de vigilance à réserve active dans le registre.

CI de production (ARCH-G4, run du commit `c8efbbf`) : **build-test-package et RealtimeSanitizer en succès**. C'est le
premier passage complet depuis la modification de production de F-00 (`6e50986`) : les runs précédents avaient été
annulés par l'attente des machines macOS (15 minutes de file), pas par le code. Il couvre F-00, F-00b et le peintre
R2Network non branché.

### Amendement (enregistré avant mesure) : mesure du repli de PT-03

Repli de la spécification (§7) : les liaisons sont figées dans une image, redessinées seulement quand la structure, une
profondeur, le focus ou la sélection change (sur geste ou édition, pas à 30 Hz). À 30 Hz, seuls les nœuds sont
redessinés (activité des nœuds : valeur des sources, anneau Effective des destinations ; NN-02). La profondeur effective
des routes FM et CROSS n'est plus animée sur les liaisons : elle reste lisible dans la carte de focus et en TABLE.

| ID | Mesure et critère |
|---|---|
| NET-COST-R | Mêmes états, vues, focus et échelles que NET-COST, 3 + 30 dessins. Par image : zone de découpe = réunion des boîtes de nœuds (agrandies de 4 px), image complète de la vue posée dans cette zone, puis nœuds redessinés (pire cas : tous les nœuds actifs). Barrière : relevé complet. Conclusion NN-25 : médiane ≤ 2,0 ms à l'échelle 2 sous macOS pour chaque vue et chaque focus. Le coût d'une image complète « sur geste » est celui du dessin complet de NET-COST, rappelé pour information |

### Repli de PT-03 — résultats (macOS, CI, run 79.4, `c8efbbf`)

NET-COST-R **PASS** (12 cas × 30 dessins, état du processeur inchangé) ; barrière macOS PASS (212 critères, seul AUT-02
connu). Médianes à l'échelle 2, tous les nœuds redessinés à chaque image (pire cas) :

| Vue | Sans focus | Avec focus |
|---|---|---|
| FM (4 nœuds, 3 % de la vue) | 0,37 ms | 0,55 ms |
| CROSS (13 nœuds, 11 %) | 1,65 ms | 1,99 ms |
| Matrice (40 nœuds, 14 % ; 47 et 21 % avec le tiroir déplié) | 1,55 ms | **3,44 ms** |

**NN-25 tenu pour 5 cas sur 6** avec le repli ; non tenu pour la matrice au tiroir déplié. Linux (information) : 4 sur 6.
Dans le même run, NET-COST a été remesuré : dessin complet à l'échelle 2 de 7,2 à 23,6 ms selon la vue (0 sur 6), plus
lent qu'au run 78.3 sur la même machine virtuelle (variance de la CI).

Lecture : le pire cas mesuré redessine **tous** les nœuds entiers (libellés compris) à chaque image. En production, seuls
les témoins d'activité des nœuds dont la valeur publiée change sont à redessiner (valeur des sources, anneau Effective des
destinations de la matrice ; FM et CROSS n'ont pas d'activité de nœud publiée), sur une surface bien plus petite. Ce
réglage reste à mesurer en production (F-03) contre 2 ms.

Campagne GC-01 du run 79.4 lue (`gc01-campagne.txt`) : **aucun dépassement reproductible** (GS-01 : 0 sur 42, 1 non
concluante) ; ENG-8@100 ×1,11, dans le seuil (dispersion 0,50). Le signalement du run 78.3 relevait donc de la variance de
la machine virtuelle sur une série déjà en réserve (DB2-14), qui reste à remesurer par la campagne ciblée de F-03d.

### Conclusion de PT-03 et décision du propriétaire

NN-25 (2 ms par image à l'échelle 2) **n'est pas tenu** sur la machine virtuelle macOS de la CI avec les liaisons animées
(5,3 à 23,6 ms selon la vue et le run) ; le repli (liaisons figées, nœuds seuls) le tient pour 5 cas sur 6. Le
propriétaire choisit d'**animer toutes les liaisons, même au-delà de 2 ms**. NN-25 devient une **réserve acceptée par le
propriétaire** (2026-11-30), à vérifier sur sa machine (Mac Studio M4 Max) à la recette physique.

Conséquences pour F-03 :

- les liaisons de FM et de CROSS montrent l'activité publiée (trait Effective, fondus) et sont redessinées quand elle
  change ; aucun repeint quand rien ne change (règle GS-03 inchangée : aucun repeint à 30 Hz au repos) ;
- le temps de dessin de la vue réseau est mesuré par l'éditeur et affiché dans DIAGNOSTICS, pour que la recette sur la
  machine du propriétaire donne le vrai chiffre ; NET-COST est repris sur la vue de production ;
- le dépassement est tenu à jour dans le registre (réserve), jamais présenté comme tenu.

## F-03 — production : plan (chaque étape ouvre par son protocole, enregistré avant mesure)

Décisions appliquées : direction des maquettes, tracé organique, TABLE de FM et CROSS en liste à colonnes, seuils 25 % /
24 liaisons / 2 ms, liaisons animées au-delà de 2 ms (réserve acceptée, mesure affichée dans DIAGNOSTICS).

| Étape | Objet | Critères visés |
|---|---|---|
| F-03-0 | Préparation sans changement visible : inventaire des critères existants qui lisent les outils réseau (R2-E, couverture, P1-APPLY, B204-APPLY, UI04) ; NEURAL et TABLE déclarés comme sous-contextes des trois outils réseau, pour que les tests qui parcourent l'éditeur visitent les deux vues | Barrière inchangée ; liste des critères à migrer, enregistrée |
| F-03a | FM NETWORK : vue NEURAL réelle (peintre R2Network), carte de focus réelle (profondeur liée au paramètre, + / − ROUTE par transaction validée), bascule NEURAL / TABLE mémorisée par outil hors preset (NEURAL par défaut), liste à colonnes en TABLE, clavier, synchronisation avec l'Inspector | NN-09, NN-10, NN-12, NN-14 à NN-24, NN-27 ; GC-01 ; captures macOS pour validation |
| F-03b | CROSS NETWORK : même socle, faisceaux au-delà de 24 liaisons, ports bipolaires | NN-01, NN-13 et les critères de F-03a appliqués à CROSS |
| F-03c | MODULATION : vue NEURAL de la matrice (sources par famille, domaines, tiroir, ordre stable), TABLE = liste actuelle complétée de LOCK et de la profondeur au clavier, filtres | NN-11, NN-13, NN-22, NN-26 et les critères communs |
| F-03d | Recette d'ensemble NN-01 à NN-27 sous Linux et macOS, campagne GC-01, revue courte des réserves, clôture | Rapport de clôture |

### F-03-0 — inventaire des critères qui lisent les outils réseau, règles de migration (avant tout code)

Relevé par lecture des tests (`grep` des ouvertures des outils 0, 1 et 2 d'ENGINEERING, de `NetworkView` et des libellés
`eng.matrix.*`) :

| Critère | Ce qu'il lit aujourd'hui | Effet des vues NEURAL / TABLE | Migration |
|---|---|---|---|
| ENG-INV, ENG-LAY, ENG-VS, ENG-EMPTY, WS-E02, WS-E03, WS-E05, WS-E06, WS-E08 (R2-E) | Disposition de chaque outil (débordements, défilement, remplissage, ordre de tabulation) en parcourant les outils | Le contenu des outils réseau change | Aucune : critères inchangés, reparcourus sur le nouveau contenu ; les sous-contextes NEURAL et TABLE sont parcourus tous les deux (voir ci-dessous) |
| WS-E07 | Un NEXUS de FM NETWORK, tenu enfoncé pendant le contrôle de la table groupe → outils | En NEURAL sans sélection, aucune commande liée n'est visible dans FM NETWORK | Le test ouvre la vue TABLE de FM NETWORK avant de chercher la commande (critère inchangé, déclaré) |
| EC31-ROUTE, SERUM-GRID, SERUM-FLIP, SERUM-MULTI, WS-E05 (liste vide), capture `e01-ins` | La liste de MODULATION (bouton CURVE d'une rangée, éditeur de courbe, message de liste vide) | En F-03c, MODULATION s'ouvre en NEURAL | Les tests ouvrent la vue TABLE de MODULATION (critères inchangés, déclaré à F-03c) |
| HUD-REPAINT-PANELS, B206 (inventaire des afficheurs), couverture `cov-r1` | `NetworkView` (graphe de FM NETWORK, monture plate) | Le graphe quitte FM NETWORK ; il reste dans le moniteur de PERFORMANCE | La vue NEURAL est classée comme afficheur à cadre plat (DB2-12 B, définitif) ; HUD-REPAINT-PANELS garde sa `NetworkView` autonome |
| P1-APPLY, B204-APPLY, UI04 (libellés, titres) | Occurrences des libellés `eng.view.*`, `eng.matrix.*`, « + ROUTE », « Preset FM topology » | La bascule donne un élément de production à `eng.view.neural` et `eng.view.table` ; « + ROUTE » reste (carte de focus, TABLE) | La liste fermée des P1 sans élément perd ces deux entrées quand la bascule existe (EC-27 se referme) ; aucun autre changement |
| NET-INV (F-01) | Les grilles et le graphe actuels (état « avant ») | L'état mesuré disparaît | Retiré de la barrière à F-03a ; ses résultats restent dans les preuves des runs 76 à 79 (déclaré) |
| NET-MOCK, NET-COST, NET-COST-R (F-02) | Le prototype non branché | Remplacés par les mesures de la vue de production | Retirés quand la mesure de production les remplace (F-03a pour FM, puis F-03b et F-03c), chaque retrait déclaré |

Règles :

- **Sous-contextes** : dans chaque outil réseau qui a reçu sa bascule, NEURAL et TABLE sont les sous-contextes 0 et 1
  (`numSubContexts` = 2, noms lus dans le référentiel). Les tests qui parcourent l'éditeur espace par espace, outil par
  outil et sous-contexte par sous-contexte visitent ainsi les deux vues sans modification.
- Un critère existant n'est ni abaissé ni retiré pour faire passer le nouveau contenu ; seuls les deux cas ci-dessus
  (état « avant » de F-01, prototypes de F-02) sortent de la barrière, parce que ce qu'ils mesuraient n'existe plus.

## F-03a — FM NETWORK en production (protocole enregistré avant mesure)

### Objet

Remplacer le contenu de l'outil FM NETWORK (grille de 16 cellules et graphe `NetworkView`) par l'outil validé en F-02 :
barre (bascule NEURAL / TABLE, topologie préréglée, filtre d'état ALL / ACTIVE / INACTIVE / D (T2), SHOW AVAILABLE,
filtre texte, compteur), vue NEURAL (peintre R2Network, monture HUD plate), carte de focus à droite, ligne d'aide clavier,
et vue TABLE en liste à colonnes. Le moniteur de PERFORMANCE garde sa `NetworkView` (inchangée).

### Forme de la production (décidée avant mesure)

- **Vues** : NEURAL et TABLE sont les sous-contextes 0 et 1 de l'outil 0 (`numSubContexts` = 2, noms `eng.view.neural`
  et `eng.view.table` lus dans le référentiel). Le choix est gardé par outil dans l'état d'interface de l'éditeur
  (`UiContext`), comme le zoom et l'espace : jamais dans le preset ni dans le projet ; un éditeur neuf ouvre NEURAL
  (DA-A12).
- **Lecture** : routes compilées (`currentRoutes`), profondeurs de base (paramètres), profondeur effective et fondu
  d'arête (`effectiveDepth`, `edgeGain`) seulement quand la télémétrie est publiée (NN-06 : aucune activité inventée).
- **Écriture** : profondeur par la commande liée `ContinuousControl` (chemin `ParamLink`, un geste hôte par glisser) ;
  ajout et retrait par `applyTopology` (transaction validée, Undo). Aucun autre chemin (NN-07).
- **Sélection** : une seule par outil (emplacement de route et nœud), partagée par NEURAL, TABLE et la carte ; toute
  sélection de route montre sa profondeur dans l'Inspector ; un paramètre de profondeur FM montré dans l'Inspector depuis
  ailleurs sélectionne la route correspondante au tick suivant (NN-19).
- **États (définition du spec, §2)** : ACTIVE = route présente ; INACTIVE = emplacement autorisé sans route (« OFF »,
  liaison fantôme) ; D (T2) = route présente de classe retardée. Les filtres n'écrivent rien (NN-11).
- **Animation** (décision du propriétaire, PT-03) : la vue est reconstruite et redessinée quand les données lues
  changent (routes, profondeurs au centième, effectif au centième, fondu au 1/64) ; aucun repeint quand rien ne change
  (GS-03).
- **Coût affiché** : la vue mesure son temps de dessin ; DIAGNOSTICS l'affiche (dernier, moyenne, maximum, nombre
  d'images, échelle d'affichage), pour la recette sur la machine du propriétaire (NN-25, réserve acceptée).
- **Clavier (NN-15)** : flèches = nœud dans la direction (sans focus : nœud de ce côté du losange) ; Tab / Maj+Tab =
  liaisons dessinées du nœud ; Entrée = éditer la profondeur (liaison présente) ou ajouter (liaison fantôme, classe
  montrée avant) ; double-clic = idem ; Suppr = retirer (transaction validée) ; Échap = liaison, puis nœud, puis sortie
  de la vue (Tab passe alors à la commande suivante).
- **Libellés (NN-14)** : libellé de liaison seulement au survol et au focus ; libellés de nœud fixes.

### Critères (enregistrés avant mesure ; test `testR2F03a`)

| ID | Exigences | Mesure | Seuil |
|---|---|---|---|
| FA-SWITCH | NN-20, NN-23 | Éditeur neuf : FM NETWORK en NEURAL. Bascules par clic sur la bascule et par `showSubContext` : état sauvé (`getStateInformation`), pile Undo (`canUndo`, libellé) et marque « modifié » avant / après ; mémoire : TABLE choisi, autre outil, autre espace, retour ; éditeur fermé puis rouvert | NEURAL par défaut ; aucun octet d'état changé ; Undo et « modifié » inchangés ; TABLE retrouvé ; NEURAL après réouverture |
| FA-POS | NN-09, NN-10 | Centres des quatre nœuds : sélection d'un nœud et d'une liaison, ajout (Entrée sur fantôme), retrait (Suppr), glisser de profondeur ouvert dans la carte, SHOW AVAILABLE, filtres d'état et de texte, retour de TABLE | Losange OP1 haut, OP2 droite, OP3 bas, OP4 gauche ; déplacement maximal 0 px |
| FA-KEYS | NN-15 | Touches envoyées à la vue NEURAL focalisée : quatre flèches, Tab sur les liaisons d'un nœud (chacune une fois avant de reboucler), Entrée (saisie numérique de la profondeur ouverte), Suppr (route retirée, Undo la rend), Entrée sur fantôme (route ajoutée), Échap trois fois puis Tab (le focus quitte la vue) | Chaque étape conforme |
| FA-SYNC | NN-19 | Sélection d'une liaison en NEURAL, puis d'une rangée en TABLE, puis d'un paramètre de profondeur FM depuis l'extérieur (Inspector) | Même emplacement sélectionné dans les deux vues et profondeur dans l'Inspector, dans les trois sens |
| FA-WRITE | NN-17, NN-21 | Même départ, même route : + ROUTE de la carte et de la TABLE ; − ROUTE de la carte, de la TABLE et Suppr ; glisser de profondeur dans la carte et dans la TABLE (écouteur des gestes hôte) | États sauvés identiques et mêmes libellés Undo entre les vues ; un `begin` et un `end` par glisser ; une entrée Undo par action |
| FA-ID | NN-18, NN-24 | Pour les 16 emplacements FM en S55p puis en S0 : identifiant de route, classe (« I », « D (T2) », « ADD: I », « ADD: D (T2) ») et StableID de profondeur lus dans la carte, la rangée de TABLE et le rang 8 de l'Inspector | Textes identiques, 16 / 16 dans les deux états |
| FA-COLS | NN-22 | En-têtes et rangées de TABLE ; commande de profondeur de chaque rangée (paramètre lié, focus clavier, Entrée, flèches) | Colonnes SOURCE → DEST, DEPTH, CLASS, STATUS, ID ; 16 rangées ; 16 profondeurs liées au bon paramètre, atteignables et éditables au clavier |
| FA-GHOST | NN-27 | SHOW AVAILABLE ON puis OFF ; chaque emplacement libre atteint au clavier depuis un de ses nœuds ; ajout par Entrée et par double-clic | ON : toutes les liaisons libres dessinées ; OFF : seulement celles du nœud au focus ; chaque emplacement libre atteint et ajouté, classe annoncée = classe obtenue |
| FA-LABELS | NN-14, NN-16 | Pastilles de libellé de liaison au repos, au survol, au focus ; boîtes des libellés de nœud ; zoom 75 % | 0 au repos, 1 au survol, 1 au focus ; 0 chevauchement ; libellés de nœud ≥ 9 px à 75 % (OD-06) |
| FA-FADE | NN-12 | Nœud au focus : opacité appliquée à chaque liaison (modèle de scène) | 25 % pour toute liaison qui ne touche pas le nœud, 100 % pour les autres, 16 / 16 |
| FA-PAINT | NN-25 (réserve), GS-03 | (a) ligne de DIAGNOSTICS avant et après un dessin de la vue ; (b) 60 ticks de l'éditeur sans changement de données ; (c) lien de modulation sur une profondeur FM et blocs audio entre les ticks ; (d) coût de la vue de production ×1 et ×2 (S0, S55p, avec et sans focus) | (a) « — » avant, valeur mesurée > 0 après ; (b) 0 repeint ; (c) au moins un repeint par tick dont les données ont changé, aucun sinon ; (d) relevé, **non jugé** (réserve NN-25 acceptée, jamais présentée comme tenue) |

Barrière : tous les critères existants restent PASS, sauf AUT-02 (connu). Migrations déclarées (règles de F-03-0) :

- **NET-INV** retiré de la barrière (l'état « avant » mesuré n'existe plus ; résultats conservés dans les preuves des
  runs 76 à 79) ;
- **WS-E07** ouvre la vue TABLE de FM NETWORK avant de chercher la commande liée tenue enfoncée (critère inchangé) ;
- **B204** : `eng.view.neural` et `eng.view.table` quittent la liste fermée des P1 sans élément (EC-27 se referme) ;
- **NET-MOCK, NET-COST, NET-COST-R** : gardés tels quels jusqu'à F-03c (aucun retrait à F-03a ; la partie FM est
  désormais doublée par FA-* et le relevé (d)) ; pour que leurs planches restent celles de F-02, la zone de contenu
  qu'ils utilisent ne tient compte que des deux rangées de navigation (`eng.groups`, `eng.tools`), pas de la nouvelle
  barre de l'outil (précision de test, déclarée).

Run macOS : barrière, FA-*, campagne GC-01 lue, captures pour validation du propriétaire (NEURAL S0 avec SHOW AVAILABLE,
NEURAL S55p sans focus et avec focus, TABLE S55p, 960 × 640, zoom 75 %). Le rendu reste « proposé » jusqu'à sa
validation sur ces captures.

### F-03a — résultats Linux (`21ff64f`, compilation locale ; protocole `6d2ff77`)

Barrière PASS : 222 critères, seul AUT-02 (connu) en échec. Même suite sous AddressSanitizer (compilation
RelWithDebInfo, options inchangées depuis F-00) : 0 erreur, barrière PASS. `git diff d2d08ac -- source/` vide ;
`plugin/` inchangé.

| ID | Résultat | Mesure |
|---|---|---|
| FA-SWITCH | PASS | NEURAL par défaut ; bascules par clic et par sous-contexte ; état sauvé, pile Undo et marque « modifié » inchangés ; TABLE retrouvé après un autre outil et un autre espace ; NEURAL après réouverture de l'éditeur |
| FA-POS | PASS | Losange OP1 haut, OP2 droite, OP3 bas, OP4 gauche ; déplacement maximal 0,00 px sur 16 opérations (nœud, liaison, ajout, retrait, glisser ouvert, SHOW AVAILABLE, filtres d'état et de texte, retour de TABLE) |
| FA-KEYS | PASS | 17 étapes conformes : flèches (5), Tab sur les 7 liaisons de OP1 puis rebouclage, Entrée (saisie), Suppr (retrait, Undo), Entrée sur fantôme (ajout), Échap × 3, Tab hors de la vue |
| FA-SYNC | PASS | NEURAL → TABLE et Inspector ; TABLE → NEURAL et Inspector ; Inspector → NEURAL et TABLE |
| FA-WRITE | PASS | Ajout carte / TABLE : états identiques, libellé Undo « topologie » ; retrait carte / TABLE / Suppr : états et libellés identiques ; glisser de profondeur : 1 `begin` / 1 `end` dans la carte et dans la TABLE, libellé « geste », une entrée Undo chacun |
| FA-ID | PASS | 16 / 16 en S0 et 16 / 16 en S55p (identifiant de route, classe, StableID de profondeur : carte, rangée de TABLE, rang 8 de l'Inspector) |
| FA-COLS | PASS | En-têtes SOURCE → DEST, DEPTH, CLASS, STATUS, ID ; 16 rangées ; 16 / 16 profondeurs liées, dans l'ordre de tabulation, éditables aux flèches et par Entrée (S0 et S55p) ; deux colonnes à 1440 × 900 |
| FA-GHOST | PASS | SHOW AVAILABLE ON : 15 / 15 liaisons libres dessinées ; OFF avec focus OP3 : 7 (celles de OP3) ; 15 / 15 atteintes au clavier et ajoutées par Entrée, classe annoncée = obtenue 15 ; ajout par double-clic |
| FA-LABELS | PASS | Pastilles de libellé de liaison : repos 0, survol 1, focus 1 ; 0 chevauchement des libellés de nœud ; plus petit libellé de nœud à 75 % : 10,5 px (plancher 9) |
| FA-FADE | PASS | 64 / 64 liaisons conformes (16 par nœud au focus, S55p) |
| FA-PAINT | PASS | (a) DIAGNOSTICS « — (no network view drawn yet) » avant dessin, « FM NEURAL: last 0.91 ms … » après ; (b) 60 ticks au repos : 0 reconstruction, 0 demande de repeint, 0 dessin ; (c) 30 ticks modulés : données changées dans 16, repeint demandé dans les 16, aucun sans changement ; (d) relevé non jugé ci-dessous |

Relevé (d), rendu logiciel de la machine de compilation (information, non jugé ; NN-25 reste une réserve acceptée,
jamais présentée comme tenue) : vue de production S55p 1,15 ms (× 1) et 2,35 ms (× 2) sans focus, 1,29 / 2,60 ms avec
focus ; S0 avec SHOW AVAILABLE 1,03 / 2,07 ms (médianes de 15 dessins, `f03a-cost.csv`).

Écarts de forme par rapport aux maquettes de F-02 (rendu « proposé », soumis au propriétaire sur captures macOS) :

- **Profondeur dans TABLE et dans la carte** : la commande est le NEXUS Micro « DEPTH », seule forme validée par le
  référentiel pour ces paramètres dans ENGINEERING / FM NETWORK (la barre fine de la maquette n'est pas une commande
  du référentiel ; B204-APPLY l'a signalée : libellés peints hors table). Les rangées font 76 px au lieu de 24 ; la
  liste passe sur deux colonnes à partir de 1 000 px de large, et tient sans défilement à 1440 × 900 avec l'Inspector.
- **Topologie préréglée** : même commande, posée dans la barre de l'outil (ses textes restent dans
  `EngineeringView.cpp`, inventaire M-1 inchangé).
- **SHOW AVAILABLE** : touche bascule ; son état ON / OFF est montré par la touche elle-même (le texte ne le répète pas).

Migrations et inventaires (déclarés, règles de F-03-0) : NET-INV retiré de la barrière ; WS-E07 ouvre la vue TABLE ;
liste fermée des P1 sans élément de B204 vidée (`eng.view.neural`, `eng.view.table` ont leur élément) ; zone des
planches de NET-MOCK, NET-COST et NET-COST-R limitée aux rangées de navigation (planches inchangées, ces trois critères
PASS) ; inventaire de télémétrie complété (deux lectures de `NeuralViews.cpp`, TEL-INV PASS) ; vue NEURAL et carte de
focus classées montures plates DB2-12 B dans la couverture ; dénominateurs de couverture republiés
(`F-COVERAGE-DENOMINATORS.csv`, avant = clôture de R2-E, chaque écart justifié : un contexte de plus par configuration
pour le sous-contexte TABLE, et le nouveau contenu de l'outil ; COV-R1 PASS).

### F-03a — résultats macOS (CI, run 80, `21ff64f`) et lecture de GC-01

Preuves R2-B2 (run 80) : barrière PASS, 222 critères, seul AUT-02 (connu) en échec ; les onze FA-* PASS avec les mêmes
constats que sous Linux (FA-FADE 64 / 64, FA-GHOST 15 / 15, FA-ID 16 / 16 en S0 et en S55p, FA-COLS 16 / 16).
Relevé (d) sur la machine virtuelle macOS (information, non jugé) : S55p 3,80 ms (× 1) et 6,10 ms (× 2) sans focus,
2,16 / 6,15 ms avec focus ; S0 avec SHOW AVAILABLE 1,78 / 5,70 ms (médianes de 15 dessins, monture comprise). NN-25
(2 ms) n'est pas tenu sur cette machine : réserve acceptée par le propriétaire, à vérifier sur son Mac avec la ligne
« Network view » de DIAGNOSTICS.

Campagne GC-01 lue (`GC01/macos/run80-21ff64f/gc01-campagne.txt`) : GS-01 NON CONCLUANT, aucun dépassement
reproductible sur 42 séries, 6 non concluantes (ENG-1@100, ENG-8 à 75, 100 et 150 %, ENG-2 à 100 et 150 %). Les valeurs
courantes de ces séries sont celles du run 79.4 (ENG-1@100 : 29,9 et 31,4 ms contre 30,1 et 29,6 ms ; ENG-8@100 : 10,2
et 8,9 ms contre 11,4 et 10,0 ms) ; ce sont les exécutions de référence qui ont été plus rapides cette fois. ENG-0
(FM NETWORK, l'outil remplacé) est dans le seuil. GS-06 PASS ; surcoût mémoire de l'éditeur inchangé (111 à 115 Mio
contre 111 Mio au run 79.4). DB2-14 (coût de DIAGNOSTICS) reste une réserve active, à remesurer en F-03d.

Erreurs de méthode déclarées (CI du même commit) :

- **INV-01** (ARCH-G4, `local-build-script`) : la fonction du test NET-INV était restée dans les sources après le retrait
  du critère ; INV-01 exige que tout identifiant des sources figure dans l'inventaire. Fonction et aides retirées
  (`3c4afd4`) ; vérifié par la même boucle en local.
- **R2-B1 Component Lab** : édition de liens du comparatif `sbd_lab_compare`, seconde liste de sources de production
  (`lab/CMakeLists.txt`) oubliée pour `NeuralViews.cpp` et `R2Network.cpp`. Corrigé (`785ca45`) ; comparatif compilé en
  local.
- **G-23** (ARCH-G4, `build-test-package`) : téléchargement de pluginval en échec (« FAILED open or read », empreinte non
  vérifiable) ; incident d'infrastructure, sans lien avec le code ; relancé avec les deux corrections.

### Validation du propriétaire (F-03a)

Captures macOS du run 80 montrées avant la question (NEURAL S0 avec SHOW AVAILABLE, NEURAL S55p avec focus, TABLE S55p,
960 × 640 au zoom 75 %). Réponses (cases cochées, 2026-11-30) : vue NEURAL **« Oui, je valide »** ; vue TABLE **« Oui,
garder le bouton DEPTH »**. Le rendu de FM NETWORK n'est plus « proposé » ; F-03a est fait. Suite : F-03b (CROSS NETWORK).

## F-03b — CROSS NETWORK en production (protocole enregistré avant mesure)

### Objet et forme

Même outil que FM NETWORK (forme validée en F-03a), appliqué à CROSS NETWORK (outil 1) : NEURAL et TABLE en
sous-contextes 0 et 1, mémoire par outil (indépendante de FM), carte de focus, filtres, SHOW AVAILABLE, clavier NN-15,
synchronisation avec l'Inspector, temps de dessin affiché dans DIAGNOSTICS (« CROSS NEURAL »). Propre à CROSS :

- **Disposition (NN-09)** : bloc WT à gauche (ports PHASE, FREQ, X, Y, Z, LVL, CHAR dans cet ordre, puis la sortie OUT),
  colonne OP1, OP2, OP3, OP4, BUS à droite ; tracé organique (C1).
- **Faisceaux (NN-13)** : au-delà de 24 liaisons visibles, les liaisons d'une même source sont regroupées avec compteur ;
  le nœud au focus les déplie ; un clic sur un faisceau met sa source au focus.
- **Ports bipolaires** (X, Y, Z, LVL, CHAR) : profondeur négative en tirets longs et flèche creuse (spec §2).
- **TABLE** : 39 rangées, deux colonnes en grande largeur, défilement vertical dans la liste ; profondeur = NEXUS Micro
  « DEPTH » (forme validée par le référentiel pour ENGINEERING / CROSS NETWORK et par le propriétaire en F-03a).
- **Textes validés du référentiel** dans les deux outils : touches de route `eng.matrix.add` (« + ROUTE ») et
  `eng.matrix.remove` (« − ROUTE ») ; statut d'une route absente en TABLE `eng.matrix.preview` (« OFF · ADD: D » ou
  « OFF · ADD: I ») ; la colonne CLASS garde « ADD: D (T2) » / « ADD: I » (NN-24).
- Les grilles de cellules de CROSS (`NetGrid`, `NetCell`) disparaissent du code ; la ligne d'information B-T2 n'est plus
  affichée dans les outils réseau (la carte de focus porte la classe sticky) ; son texte reste dans `EngineeringView.cpp`
  (inventaire M-1).

### Critères (enregistrés avant mesure ; test `testR2F03b`, mêmes mesures que F-03a sauf indication)

| ID | Exigences | Mesure | Seuil |
|---|---|---|---|
| FB-SWITCH | NN-20, NN-23 | Comme FA-SWITCH sur l'outil 1 ; en plus : TABLE choisi pour FM ne change pas la vue de CROSS, et l'inverse | NEURAL par défaut ; aucune écriture ; mémoires indépendantes ; NEURAL après réouverture |
| FB-POS | NN-09, NN-10 | Centres des 13 nœuds ; mêmes opérations que FA-POS, plus le dépliage et le repliage d'un faisceau (S55p, focus puis Échap) | Ports dans l'ordre PHASE … CHAR puis OUT de haut en bas, colonne WT à gauche de la colonne OP1 … BUS ; déplacement maximal 0 px |
| FB-KEYS | NN-15 | Flèches (sans focus : nœud de ce côté ; haut et bas dans une colonne ; gauche et droite entre colonnes), Tab sur les liaisons d'OP1 (S0 : 8), Entrée, Suppr, Entrée sur fantôme, Échap × 3, Tab hors de la vue | Chaque étape conforme |
| FB-SYNC | NN-19 | Comme FA-SYNC | Trois sens conformes |
| FB-WRITE | NN-17, NN-21 | Comme FA-WRITE, sur une route vers un port bipolaire | États et libellés Undo identiques ; un `begin` / `end` par glisser ; une entrée Undo par action |
| FB-ID | NN-18, NN-24 | Comme FA-ID, pour les 39 emplacements | 39 / 39 en S0 et en S55p |
| FB-COLS | NN-22 | Comme FA-COLS | En-têtes ; 39 rangées ; 39 profondeurs liées, dans l'ordre de tabulation, éditables au clavier |
| FB-GHOST | NN-27 | Comme FA-GHOST (S0 : 37 emplacements libres) | ON : 37 dessinées ; OFF : seulement celles du nœud au focus ; 37 / 37 atteintes et ajoutées, classe annoncée = obtenue ; double-clic |
| FB-LABELS | NN-14, NN-16 | Comme FA-LABELS (libellés de port et d'opérateur) | 0 au repos, 1 au survol, 1 au focus ; 0 chevauchement ; ≥ 9 px à 75 % |
| FB-FADE | NN-12 | Nœud au focus (13 nœuds, S55p) : opacité de chaque liaison et de chaque faisceau dessinés | 25 % hors du nœud, 100 % pour les siennes |
| FB-BUNDLE | NN-13 | S0 et S55p : liaisons visibles, faisceaux, compteurs ; focus sur chaque nœud | S0 sans faisceau ; S55p : 39 visibles, regroupées, somme des compteurs et des liaisons isolées = 39 ; au focus, toutes les liaisons du nœud dépliées |
| FB-STATES | NN-01 | Sept états applicables (libre, active à 0, positive, négative, retard, transition ; « inexistante » : aucune liaison hors des 39 paires) : style lu par la même fonction que le peintre, texte de TABLE | Chaque état distingué par trait, flèche et texte, sans la couleur seule (INV-12) |
| FB-PAINT | NN-25 (réserve), GS-03 | Comme FA-PAINT (b, c, d) ; (a) ligne « CROSS NEURAL » dans DIAGNOSTICS après un dessin | (a) présente ; (b) 0 ; (c) repeint à chaque changement, aucun sinon ; (d) relevé non jugé |

FA-* restent dans la barrière (FM). Barrière : tous les critères existants PASS sauf AUT-02. Migrations déclarées (règles
de F-03-0) : dénominateurs de couverture republiés (le sous-contexte TABLE de CROSS ajoute un contexte par
configuration ; les cellules de grille sont remplacées) ; ligne de l'inventaire de télémétrie de `EngineeringView.cpp`
(`effectiveDepth`, cellule de route) retirée avec la cellule et reportée sur `NeuralViews.cpp` ; NET-MOCK, NET-COST,
NET-COST-R gardés jusqu'à F-03c. Run macOS : barrière, FB-*, campagne GC-01 lue, captures pour validation du propriétaire
(NEURAL S0 avec SHOW AVAILABLE, S55p regroupé, S55p avec focus déplié, TABLE S55p, 960 × 640, zoom 75 %).

### F-03b — résultats Linux (`dc47784`, compilation locale ; protocole `9626cd0`)

Barrière PASS : 235 critères, seul AUT-02 (connu) en échec ; INV-01 vérifié en local ; comparatif du laboratoire compilé.
`git diff d2d08ac -- source/` vide ; `plugin/` inchangé.

| ID | Résultat | Mesure |
|---|---|---|
| FB-SWITCH | PASS | NEURAL par défaut ; bascules ; aucune écriture ; mémoires de FM et de CROSS indépendantes ; NEURAL à la réouverture |
| FB-POS | PASS | Ports PHASE … CHAR puis OUT de haut en bas, colonne WT à gauche de OP1 … BUS ; déplacement maximal 0,00 px (S0 : 16 opérations ; S55p : dépliage et repliage des faisceaux sur les 13 nœuds) |
| FB-KEYS | PASS | Flèches (5, entre colonnes et dans une colonne), Tab sur les 8 liaisons d'OP1 puis rebouclage, Entrée, Suppr et Undo, Entrée sur fantôme, Échap × 3, Tab hors de la vue |
| FB-SYNC | PASS | Trois sens conformes |
| FB-WRITE | PASS | OP2 → WT X (port bipolaire) : ajout carte / TABLE identiques (« topologie ») ; retrait carte / TABLE / Suppr identiques ; glisser 1 `begin` / 1 `end` dans la carte et dans la TABLE, « geste » ; état S0 retrouvé |
| FB-ID | PASS | 39 / 39 en S0 et en S55p |
| FB-COLS | PASS | 39 rangées ; 39 / 39 profondeurs liées, dans l'ordre de tabulation, éditables au clavier (S0 et S55p) ; deux colonnes à 1440 × 900 |
| FB-GHOST | PASS | ON : 37 / 37 libres dessinées (39 liaisons en tout, aucune hors des 39 paires) ; OFF avec focus OP3 : 8 ; 37 / 37 atteintes au clavier et ajoutées, classe annoncée = obtenue ; double-clic |
| FB-LABELS | PASS | Pastilles : repos 0, survol 1, focus 1 ; 0 chevauchement ; plus petit libellé à 75 % : 9,0 px (plancher 9, atteint exactement : libellés de port de 12 px) |
| FB-FADE | PASS | 150 / 150 liaisons et faisceaux dessinés conformes (13 nœuds au focus, S55p) |
| FB-BUNDLE | PASS | S0 sans faisceau ; S55p : 39 visibles, 5 faisceaux, membres + isolées = 39 ; au focus, toutes les liaisons du nœud dépliées pour 13 / 13 nœuds |
| FB-STATES | PASS | Six états relus par la règle du peintre (libre, active à 0, positive, négative sur X, retard, transition : fondu 0,25 observé avec des blocs de 32 échantillons, statut « FADE ») ; six styles distincts sans la couleur ; aucune liaison hors des 39 paires |
| FB-PAINT | PASS | (a) « CROSS NEURAL: last 1.69 ms … » ; (b) repos : 0 reconstruction, 0 demande, 0 dessin ; (c) 18 ticks à données changées, 18 repeints demandés, aucun sans changement ; (d) S55p regroupé 1,40 / 3,05 ms (× 1 / × 2), avec focus 1,76 / 3,70 ms (relevé non jugé) |

Constats et ajustements de méthode : le fondu d'arête du moteur dure 128 échantillons hôte (contrat causal), moins qu'un
bloc de 256 ; la télémétrie, publiée en fin de bloc, ne le montre donc jamais en cours avec des blocs de 256. Le test
observe la transition avec des blocs de 32 échantillons (déclaré ; aucun changement du moteur). Les infobulles des
touches de route et le texte « no route: depth kept, no effect » des anciennes cellules sont repris par les deux outils
(M1-APPLY les attend dans `EngineeringView.cpp`, où ils restent définis).

Migrations (déclarées) : dénominateurs de couverture republiés pour F-03a et F-03b ensemble (avant = clôture de R2-E ;
deux contextes de plus par configuration ; touches de route des grilles remplacées par celles des rangées de TABLE ;
COV-R1 PASS) ; ligne `EngineeringView.cpp;effectiveDepth` de l'inventaire de télémétrie retirée avec la cellule
(TEL-INV PASS, 54 lectures, 54 lignes).

### F-03b — résultats macOS (CI, run 82, `dc47784`), AddressSanitizer et lecture de GC-01

Preuves R2-B2 (run 82) : barrière PASS, 235 critères, seul AUT-02 (connu) en échec ; les treize FB-* PASS avec les
mêmes constats que sous Linux. CI de production ARCH-G4 verte sur `dc47784` (compilation, tests, paquets, pluginval,
INV-01, RealtimeSanitizer). Suite complète sous AddressSanitizer (Linux) : 0 erreur, barrière PASS. Relevé (d) sur la
machine virtuelle macOS (information, non jugé) : S55p regroupé 2,31 ms (× 1) et 12,24 ms (× 2), avec focus déplié
3,64 / 9,66 ms ; NN-25 reste une réserve acceptée (vérification sur la machine du propriétaire, ligne « Network view »).

Campagne GC-01 lue (`GC01/macos/run82-dc47784/gc01-campagne.txt`) : aucun dépassement reproductible. GS-01 NON CONCLUANT
(3 séries sur 42 : ENG-8@75, réserve DB2-14 connue, ENG-4@75 et une troisième à forte dispersion) ; ENG-0 et ENG-1 (les
deux outils remplacés) dans le seuil. GS-06 NON CONCLUANT (2560 × 1440 et 1920 × 1200, dispersions 0,79 et 1,08 ; aucun
dépassement garanti). GS-05 (information, mémoire de l'éditeur) NON CONCLUANT : 115,3 et 113,7 Mio contre 115,1 et
108,1 au run 80 et 111,9 et 111,2 au run 79.4, référence 96,5 et 90,1 ; à remesurer en F-03d avec DB2-14 (point de
vigilance noté, pas de dépassement établi).

Component Lab (R2-B1) : runs de `cbf18e5` et `dc47784` annulés par la file d'attente macOS (incident d'infrastructure) ;
relancé.

### Validation du propriétaire (F-03b)

Captures macOS du run 82 montrées avant la question (S0 avec SHOW AVAILABLE, S55p en faisceaux, OP2 déplié avec une
liaison sélectionnée, TABLE). Réponses (cases cochées, 2026-11-30) : CROSS NETWORK **« Oui, je valide »** ; TABLE de 39
rangées avec défilement **« Oui, le défilement me va »**. F-03b est fait. Suite : F-03c (MODULATION).

## F-03c — MODULATION en production (protocole enregistré avant mesure)

### Objet et forme

L'outil MODULATION (outil 2) reçoit la bascule NEURAL / TABLE (sous-contextes 0 et 1, mémoire par outil, NEURAL par
défaut), la barre (filtre d'état ALL / ACTIVE / INACTIVE / MODULATED, filtre texte, « + LINK », compteur), la carte de
focus et la ligne d'aide, comme FM et CROSS (forme validée). Propre à la matrice (NN-26 : modèle de routage propre) :

- **NEURAL** (peintre de F-02, maquettes validées) : sources groupées par famille à gauche (MIDI, ENV, LFO, RANDOM /
  CHAOS, MACRO, FOLLOWER, Y2 ; familles repliées si la hauteur manque), destinations groupées par domaine à droite (WT,
  FM, CROSS, DST, FLT, ENV / LFO, OUT) dans un **ordre stable** (une destination nouvelle s'ajoute en fin de son domaine ;
  une destination sans lien garde sa place jusqu'à un compactage explicite) ; au-delà de 24 liens visibles, faisceaux
  source → domaine et tiroir du domaine ou de la source au focus (NN-13).
- **Sélection** par identité de lien (`StableModRouteID`) ; le lien sélectionné montre sa destination dans l'Inspector
  (NN-19) ; un paramètre montré dans l'Inspector depuis ailleurs sélectionne son lien s'il en a exactement un.
- **Carte de focus** : SOURCE → DEST, LINK ID, STATUS (raison d'inactivité en anglais), DEPTH (commande au clavier),
  CURVE, VIA, RATE, LOCK ; touches EDIT DEPTH (Entrée), REMOVE (Suppr), LOCK. Écritures par les transactions existantes
  de la matrice (`modUpdate`, `modRemove`) : aucun autre chemin (NN-07, NN-17).
- **TABLE** = la liste actuelle (ajout par le sélecteur existant de source et de destination modulable, courbe, filtre),
  complétée d'une colonne **LOCK** (protection contre Randomize / Mutate, champ `locked` du lien) et d'une **profondeur
  au clavier** (focus, flèches, Entrée = saisie). Colonnes : SOURCE → DEST, DEPTH, CURVE, RATE, VIA, STATUS, LOCK.
  CLASS : sans objet pour la matrice (aucune classe causale B-T2 sur un lien de modulation ; la cadence est en RATE) —
  interprétation déclarée de NN-22.
- **« + LINK »** dans NEURAL ouvre la vue TABLE avec le sélecteur d'ajout existant au focus (spec §2, NN-27 pour la
  matrice).
- Filtre d'état : ACTIVE = lien actif ; INACTIVE = lien avec une raison d'inactivité ; MODULATED = lien actif dont la
  destination est publiée comme modulée par la télémétrie (`modulated`). Aucun filtre n'écrit (NN-11).

### Critères (enregistrés avant mesure ; test `testR2F03c`)

| ID | Exigences | Mesure | Seuil |
|---|---|---|---|
| FC-SWITCH | NN-20, NN-23 | Comme FA-SWITCH sur l'outil 2 ; mémoires des trois outils indépendantes | NEURAL par défaut ; aucune écriture ; mémoires indépendantes ; NEURAL à la réouverture |
| FC-POS | NN-09, NN-10 | S64 : centres des sources et des domaines ; positions des destinations avant et après ajout et retrait d'un lien, glisser de profondeur, focus et tiroir, filtres | Sources par famille, destinations par domaine dans l'ordre stable ; aucun nœud existant ne bouge (0 px) ; une destination nouvelle apparaît en fin de son domaine |
| FC-KEYS | NN-15 | Flèches entre sources et destinations, Tab sur les liens d'une source, Entrée (saisie de la profondeur), Suppr (retrait, Undo le rend), Échap × 3, Tab hors de la vue | Chaque étape conforme |
| FC-SYNC | NN-19 | Lien sélectionné en NEURAL → TABLE et Inspector ; rangée de TABLE → NEURAL et Inspector ; destination à un seul lien montrée dans l'Inspector depuis ailleurs → les deux vues | Trois sens conformes |
| FC-WRITE | NN-17, NN-21 | Même lien : profondeur au clavier dans la carte et dans la TABLE, LOCK de la carte et de la TABLE, REMOVE de la carte, de la TABLE et Suppr | États sauvés identiques et mêmes libellés Undo entre les vues ; une entrée Undo par action |
| FC-ID | NN-18 | S64 : identité `#n` de chaque lien dans la carte et dans la rangée de TABLE ; StableID de la destination dans l'Inspector | 64 / 64 |
| FC-COLS | NN-22 | En-têtes de TABLE ; LOCK de chaque rangée (lu et écrit) ; profondeur de chaque rangée au clavier | Colonnes SOURCE → DEST, DEPTH, CURVE, RATE, VIA, STATUS, LOCK ; 64 / 64 rangées avec LOCK et profondeur atteignables et éditables au clavier |
| FC-FILTER | NN-11 | Filtres ALL / ACTIVE / INACTIVE / MODULATED et texte, dans les deux vues | Liens montrés conformes à la définition, mêmes ensembles en NEURAL et en TABLE ; aucune écriture |
| FC-BUNDLE | NN-13 | S64 : liens visibles, faisceaux source → domaine, compteurs ; focus sur une source et sur un domaine | Au-delà de 24 : regroupés, somme = liens visibles ; tiroir : tous les liens du nœud au focus dépliés |
| FC-LABELS | NN-14, NN-16 | Pastilles de libellé de lien au repos, au survol, au focus ; libellés de nœud | 0 / 1 / 1 ; 0 chevauchement ; ≥ 9 px à 75 % |
| FC-FADE | NN-12 | Source au focus : opacité des liens dessinés | 25 % hors du nœud, 100 % pour les siens |
| FC-PAINT | NN-25 (réserve), GS-03 | (a) ligne « MODULATION NEURAL » de DIAGNOSTICS ; (b) repos ; (c) sources publiées qui bougent ; (d) coût S64 × 1 et × 2 | (a) présente ; (b) 0 ; (c) repeint à chaque changement, aucun sinon ; (d) relevé non jugé |

Barrière : tous les critères existants PASS sauf AUT-02 (FA-* et FB-* compris). Migrations déclarées (règles de
F-03-0) : EC31-ROUTE, SERUM-GRID, SERUM-FLIP, SERUM-MULTI, WS-E05 et la capture `e01-ins` ouvrent la vue TABLE de
MODULATION (critères inchangés) ; dénominateurs de couverture republiés (un contexte de plus par configuration) ;
NET-MOCK, NET-COST et NET-COST-R retirés de la barrière et des sources (les trois réseaux ont leur mesure de production :
FA-*, FB-*, FC-* ; résultats conservés dans les preuves des runs 77 à 82). Run macOS : barrière, FC-*, campagne GC-01
lue, captures pour validation du propriétaire (NEURAL S0, S64 regroupé, S64 avec tiroir et lien sélectionné, TABLE
S64, 960 × 640, zoom 75 %).

### F-03c — résultats Linux (`f0851fc`, compilation locale ; protocole `4f1a880`)

Le message du commit `f0851fc` cite l'identifiant local du protocole avant publication (`5a6a1e7`) ; le protocole publié
est `4f1a880` (rebasage sur un commit de preuves du laboratoire ; contenu identique).

Barrière PASS : 244 critères (247 moins les trois critères du prototype retirés), seul AUT-02 (connu) en échec ; INV-01
vérifié en local ; comparatif du laboratoire compilé. `git diff d2d08ac -- source/` vide ; `plugin/` inchangé.

| ID | Résultat | Mesure |
|---|---|---|
| FC-SWITCH | PASS | NEURAL par défaut ; bascules ; aucune écriture ; mémoires des trois outils indépendantes ; TABLE retrouvé ; NEURAL à la réouverture |
| FC-POS | PASS | Sources par famille à gauche des domaines ; déplacement maximal des nœuds existants 0,00 px (ajout et retrait d'un lien avec le tiroir d'un domaine ouvert, glisser de profondeur, filtres d'état et de texte) ; destination nouvelle en fin de son domaine |
| FC-KEYS | PASS | Flèches, Tab sur les liens d'une source, Entrée (saisie), Suppr et Undo, Échap × 3, Tab hors de la vue |
| FC-SYNC | PASS | Trois sens conformes (dont une destination à un seul lien montrée dans l'Inspector depuis ailleurs) |
| FC-WRITE | PASS | Profondeur au clavier carte / TABLE « matrice : modification » ; LOCK carte / TABLE identiques ; retrait carte / TABLE / Suppr « matrice : retrait » ; états identiques entre les vues |
| FC-ID | PASS | 64 / 64 (identité `#n` dans la carte et la rangée, StableID de la destination dans la carte et l'Inspector) |
| FC-COLS | PASS | Colonnes SOURCE → DEST, DEPTH, CURVE, RATE, VIA, STATUS, LOCK ; 64 / 64 rangées avec LOCK lu et écrit et profondeur au clavier |
| FC-FILTER | PASS | ALL / ACTIVE / INACTIVE / MODULATED et texte : mêmes ensembles en NEURAL et en TABLE, conformes à la définition ; aucune écriture |
| FC-BUNDLE | PASS | S64 : 64 visibles, regroupés au-delà de 24 (membres + isolés = 64) ; tiroir de la source 2 / 2 liens ; tiroir du domaine : tous ses liens dépliés |
| FC-LABELS | PASS | Pastilles : repos 0, survol 1, focus 1 ; 0 chevauchement ; plus petit libellé à 75 % : 9,0 px |
| FC-FADE | PASS | 2 080 / 2 080 liens et faisceaux dessinés conformes (33 sources au focus) |
| FC-PAINT | PASS | (a) « MODULATION NEURAL: last 2.76 ms … » ; (b) repos : 0 / 0 / 0 ; (c) sources publiées en mouvement : 30 ticks à données changées, 30 repeints demandés, aucun sans changement ; (d) S64 regroupé 4,28 / 8,04 ms (× 1 / × 2), tiroir ouvert 4,83 / 9,04 ms (relevé non jugé) |

Constats, ajustements et réserve (déclarés) :

- **Ordre stable du peintre corrigé** (NN-10) : le tiroir d'un domaine était centré sur son nombre de rangées ; une
  destination nouvelle décalait les autres de 11 px (FC-POS, première mesure). Le tiroir d'un domaine est désormais ancré
  en haut et garde la place des destinations retirées ; la liste non regroupée garde aussi ces places.
- **Réserve NN-10 (matrice, à présenter au propriétaire)** : une destination **nouvelle** se place en fin de son domaine
  (règle de la spécification) ; dans la liste non regroupée (24 liens visibles ou moins) et dans le tiroir d'une source
  liée à plusieurs domaines, elle décale d'une rangée les domaines qui suivent. Les retraits ne déplacent rien ; les
  ajouts vers une destination déjà placée non plus.
- **Faisceaux de la matrice** : ils regroupent les liens d'une même source vers un même domaine ; avec S64 (64 liens, 33
  sources), un seul faisceau se forme, les autres paires n'ayant qu'un lien (forme validée en F-02).
- **Inventaire F-03-0 incomplet** : ROB-ASYNC (F-00) et EC31-KB lisaient aussi la liste de MODULATION ; ils ouvrent la vue
  TABLE comme les critères inventoriés (critères inchangés).

Migrations (déclarées, règles de F-03-0) : EC31-ROUTE, ENG-EMPTY (message de liste vide de WS-E05), la capture
`e01-ins`, EC31-KB et ROB-ASYNC ouvrent la vue TABLE ; NET-MOCK, NET-COST et NET-COST-R retirés de la barrière et des
sources ; dénominateurs de couverture republiés pour les trois outils (avant = clôture de R2-E, COV-R1 PASS) ; inventaire
de télémétrie complété (`modulated`, `sources` lus par l'outil MODULATION ; TEL-INV PASS).

### F-03c — résultats macOS (CI, runs 83 à 85), AddressSanitizer et lecture de GC-01

**Run 83 (`f0851fc`)** : barrière REFUS. FC-WRITE, FC-ID (63 / 64), FC-COLS (0 / 64), FC-FILTER (texte) et FC-PAINT
(repos : 2 reconstructions, 2 demandes, 2 dessins) en échec, plus AUT-02 (connu). Pour les quatre premiers, causes
établies : les bascules LOCK étaient cliquées par `Button::triggerClick`, qui passe par la file de messages ; selon le
minutage, l'état était lu avant le clic et l'annulation suivante défaisait une autre action (défaut de méthode du test,
déclaré) ; le test clique désormais de façon synchrone, même effet que l'utilisateur (`8267c63`). Le filtre texte de la
barre de MODULATION atteignait la liste par deux notifications différées ; il reconstruit désormais les deux vues tout
de suite (`8267c63`, correction du produit). **Erreur de méthode (déclarée)** : FC-PAINT n'a pas été analysé à part au
run 83 ; il a été attribué aux mêmes causes, à tort (voir le run 85).

**Run 84 (`8267c63`)** : barrière PASS, 244 critères, seul AUT-02 (connu) en échec ; les douze FC-* PASS ; ARCH-G4 et
R2-B1 verts. Relevé (d) sur la machine virtuelle (information, non jugé) : S64 regroupé 9,52 / 16,32 ms (× 1 / × 2),
tiroir ouvert 8,65 / 14,62 ms ; dernier dessin lu dans DIAGNOSTICS 2,70 ms (NN-25 reste une réserve acceptée). Captures
de validation versées (`PB/runs/macos/run84-8267c63/f03c-*.png`). À 960 × 640 avec l'Inspector en bas, la vue de
MODULATION (300 px au moins) dépassait la place disponible : barre de défilement, ligne d'aide du clavier à moitié
cachée. Corrigé (`69cc8db`) : 260 px au moins, comme FM et CROSS ; la capture Linux tient sans défilement.

GC-01 du run 84 : **GS-06 ÉCHEC**, 1080 × 700 en dépassement reproductible (rapport 2,29, garanti 1,92). Cause : les
outils réseau masqués reconstruisaient leur scène à chaque redimensionnement. Correction `5921a47` : un outil masqué
reconstruit sa scène à son prochain affichage.

**Run 85 (`5921a47`)** : barrière REFUS, un seul écart hors AUT-02 : FC-PAINT (b), repos : 2 reconstructions,
2 demandes, 1 dessin. Même signature qu'au run 83 et sous AddressSanitizer (run 4, ci-dessous). Cause établie sous
AddressSanitizer par une trace de pile (instrumentation locale, non versée) : les deux reconstructions viennent de
`TextEditor::handleCommandMessage` → `onTextChange` du filtre texte de MODULATION, c'est-à-dire des deux saisies
notifiées de FC-POS (`setText(…, true)` suivi d'une attente fixe de 30 ms). Sur une machine plus lente, l'attente
finissait avant le traitement : le contrôle « filtre texte » de FC-POS portait sur un filtre pas encore appliqué
(contrôle vide) et les notifications arrivaient plus tard, dans la fenêtre de repos de FC-PAINT. Le produit n'est pas
en cause (en usage, une frappe donne une notification et une reconstruction). **Défaut de méthode du test (déclaré)** :
FA-POS, FB-POS et FC-POS attendent désormais que l'outil ait traité la saisie (son compteur de reconstructions avance ;
10 s au plus) et échouent sinon (`9d608e1`). Critères inchangés ; barrière Linux PASS sur ce code (244 critères).

GC-01 du run 85 : GS-06 NON CONCLUANT, 1080 × 700 n'est plus en dépassement reproductible (rapport 1,40, garanti 0,98).
GS-01 NON CONCLUANT : ENG-8 (réserve DB2-14 connue) et **ENG-2 (MODULATION)** : rapport des médianes à 100 % de 1,67,
1,62 et 1,53 aux runs 83, 84 et 85 (garanti 1,49, 1,00 et 1,26 ; seuil 1,5). Le rendu complet de l'onglet coûte plus
qu'avec l'ancienne liste vide (à S0, la vue dessine les 33 sources). Aucun dépassement garanti : **point de vigilance**
tranché par la campagne ciblée de F-03d (plus d'exécutions) ; si le dépassement est établi, le rendu est allégé avant la
clôture. GS-05 (information, mémoire de l'éditeur) : rapport 1,22 au run 84 puis 1,24 au run 85 (limite d'information
1,25) ; à remesurer en F-03d avec DB2-14.

**AddressSanitizer (Linux), run 4 (code `8267c63`)** : arrêté par la limite de 6 600 s après 234 des 244 critères (la
suite complète dépasse désormais 1 h 50 sous AddressSanitizer ; les dernières lignes encore en tampon sont perdues :
HUD-KEYS, HUD-TITLE, SERUM-FLIP, SERUM-GRID, SERUM-MULTI, DIAG-NOINV, WS-E06, MOUNT-TAB, SD-TYPE, SD-TYPE-K manquent).
**0 erreur AddressSanitizer** ; FA-* et FB-* PASS ; FC-* PASS sauf FC-PAINT (cause ci-dessus). Sur le code corrigé :
tests R2-F et fin de suite relancés sous AddressSanitizer (résultats à la section suivante).

### F-03c — run 86, seconde correction de l'attente de saisie, AddressSanitizer sur le code corrigé

**Run 86 (`526e4a6`, avec `9d608e1` et `69cc8db`)** : barrière PASS, 244 critères, seul AUT-02 (connu) en échec ; les
douze FC-* PASS, FC-PAINT (b) au repos 0 / 0 / 0 ; ARCH-G4 et R2-B1 verts. À 960 × 640 avec l'Inspector en bas, la vue
de MODULATION tient sans défilement et la ligne d'aide du clavier est entière (`f03c-mod-neural-960x640.png`). Relevé
(d) (information) : S64 regroupé 12,36 / 17,19 ms (× 1 / × 2), tiroir ouvert 9,23 / 21,54 ms ; dernier dessin lu dans
DIAGNOSTICS 7,47 ms (machine virtuelle ; NN-25 reste une réserve acceptée).

GC-01 du run 86 : GS-01 NON CONCLUANT (ENG-2 à 75 % : rapport des médianes 1,50, garanti 1,31 ; à 100 % : 1,31 et 0,96 ;
ENG-8 en baisse). GS-06 NON CONCLUANT : 1080 × 700 rapport 1,73, garanti 1,32 (série dispersée : PASS au run 83,
dépassement au run 84, 1,40 au run 85, 1,73 au run 86 ; bruit A/A 0,14). GS-05 dans le seuil (rapport 1,20). Ces trois
séries (ENG-2, 1080 × 700, GS-05) sont tranchées par la campagne ciblée de F-03d (cinq alternances).

**Seconde correction de l'attente de saisie (déclarée)** : sous AddressSanitizer, sur le code de `9d608e1`, FC-PAINT
restait en échec avec 1 reconstruction au repos. Nouvelle trace de pile : encore une notification de saisie du filtre de
MODULATION. L'attente de `9d608e1` s'arrêtait à la première reconstruction de l'outil, qui pouvait venir d'un autre
message déjà en file (le rafraîchissement qui suit l'annulation précédente dans FC-POS) ; la notification de la saisie
arrivait ensuite. Correction `2bdf4b9` : après la saisie, le test poste un message témoin et traite la file jusqu'à lui
(la file est traitée dans l'ordre : la notification l'est avant), puis vérifie que l'outil a reconstruit sa scène.
Critères inchangés ; barrière Linux PASS (244 critères).

**AddressSanitizer sur le code corrigé (Linux)** : tests R2-F (ROB-ASYNC, FA-*, FB-*, FC-*, 37 critères) sur `2bdf4b9` :
37 / 37 PASS, FC-PAINT au repos 0 / 0 / 0, 0 erreur AddressSanitizer (binaire portant la trace locale de diagnostic,
inactive hors fenêtre de repos, sans effet sur le comportement) ; fin de suite manquante au run 4 (HUD-KEYS, HUD-TITLE,
SERUM-GRID, SERUM-FLIP, SERUM-MULTI, DIAG-NOINV, WS-E06, MOUNT-TAB, SD-TYPE, SD-TYPE-K) sur `69cc8db` : 10 / 10 PASS,
0 erreur. Les 244 critères ont donc été exécutés sous AddressSanitizer sur le code de F-03c, en trois exécutions : tous
PASS sauf AUT-02 (échec connu), aucune erreur mémoire ; une suite complète d'un seul tenant sur le code final est prévue
à la recette de F-03d (limite de temps portée au-delà de 2 h).

### Validation du propriétaire (F-03c)

Captures macOS montrées avant la question : runs 84 (S64 regroupé, source au focus avec son tiroir et un lien
sélectionné, TABLE S64) et 86 (S0, 960 × 640 sans défilement, zoom 75 %). Réponses (cases cochées, 2026-12-01) : vue
NEURAL de MODULATION **« Oui, je valide »** ; TABLE de MODULATION **« Oui, je valide »** ; réserve NN-10 de la matrice
(destination nouvelle en fin de son groupe, lignes du dessous décalées d'un cran) **« Garder tel quel »** : réserve
acceptée, notée dans la matrice d'acceptation. F-03c est fait. Suite : F-03d (recette d'ensemble NN-01 à NN-27, campagne
GC-01 ciblée avec DB2-14, revue courte des réserves, clôture).

## F-03d — recette d'ensemble et clôture de R2-F (protocole enregistré avant mesure)

### Lacune trouvée en préparant la recette (déclarée)

La vue NEURAL de la matrice **ne dessine pas l'activité publiée** : l'outil remplit `MatrixData::sources`, mais la
scène ne le lit pas, et la valeur Effective des destinations ne lui est pas transmise. NN-02 (spécification §3 :
activité du nœud source ∝ sa valeur ; anneau Effective du nœud destination modulé) et la décision du propriétaire
« Tout animer » ne sont donc pas tenues pour la matrice ; FM et CROSS les tiennent (trait Effective, fondus).
**Erreur de méthode (déclarée)** : FC-PAINT (c) vérifiait qu'un changement des sources publiées demandait un repeint,
pas que la vue montrait ces valeurs ; ce repeint ne changeait rien de visible. Le propriétaire en a été informé le
2026-12-01 ; sa validation de F-03c porte sur la disposition et les styles (captures fixes), qui ne changent pas.

### F-03d-0 — activité de la matrice (complément de production, avant la recette)

Forme :

- **Nœud source** (et famille repliée) : barre de niveau au bas de la case, longueur ∝ |valeur publiée| (0 à 1 ;
  famille : maximum de ses sources), et halo du port de sortie dont le rayon et l'opacité suivent la même valeur
  (pulsation). La forme (longueur, rayon) porte la valeur, pas la couleur seule (INV-12).
- **Nœud destination** (tiroir ou liste non regroupée) : anneau Effective autour du point d'arrivée, arc de 270°
  proportionnel à la valeur Effective normalisée (même normalisation que l'anneau des commandes), seulement si la
  télémétrie publie la destination comme modulée.
- **Sans donnée publiée** (aucun bloc audio traité) : ni barre, ni halo, ni anneau. Aucune contribution de lien
  estimée (NN-06). Aucune écriture.
- **Repeint** : quand une valeur affichée change (signature quantifiée au centième), jamais au repos (GS-03).
- Inventaire de télémétrie complété (`effective` lu par l'outil MODULATION).
- **Amendement (déclaré, après la première capture Linux, avant la mesure macOS et la validation du propriétaire)** :
  dans une rangée de source de 15 px, la barre au bas de la case barrait le libellé ; l'activité est un remplissage
  derrière le libellé (longueur ∝ valeur), avec le trait de niveau au bas de la case seulement quand elle est assez
  haute (familles repliées), plus le halo du port. Au point d'arrivée, la pointe de la liaison cachait l'anneau
  Effective ; il est placé dans la case de la destination, avant la valeur (libellé raccourci de 16 px). Critère
  FD-ACT inchangé.
- La fonction de style des liaisons porte aussi la marque d'origine (losange plein Centered, creux Free) et INV, que
  le peintre dessinait jusque-là directement : changement sans effet sur le rendu, vérifié par comparaison pixel à pixel
  des captures Linux de F-03c avant et après.

### Critères de la recette (enregistrés avant mesure ; test `testR2F03d`)

| ID | Exigences | Mesure | Critère |
|---|---|---|---|
| FD-ACT | NN-02, NN-06, GS-03 | Matrice. (a) Éditeur ouvert sans bloc audio ; (b) S64 joué (note tenue, LFO libres), 30 relevés de 6 blocs ; (c) scènes construites avec les mêmes valeurs publiées et d'autres profondeurs ; (d) source au focus, tiroir ouvert ; vue repliée à 960 × 640 ; (e) 60 rafraîchissements au repos ; (f) valeurs lues par la fonction qu'utilise le peintre | (a) aucun nœud avec activité ni anneau ; (b) activité de chaque nœud source = \|valeur publiée\| à 0,01 près ; au moins deux valeurs distinctes pour LFO1 ; (c) activités identiques ; (d) anneau présent si et seulement si la destination est publiée modulée, valeur = Effective normalisée à 0,01 près ; famille repliée = maximum de ses sources ; (e) 0 reconstruction ; (f) identiques |
| FD-STATES-FM | NN-01, INV-12 | FM, états applicables : libre (SHOW AVAILABLE), active à 0, positive, retard D (T2), transition (fondu de 128 échantillons observé par blocs de 32) ; style lu par la fonction du peintre, texte de TABLE. Sans objet : négative (profondeurs de 0 à 8 rad), inexistante (les 16 emplacements sont autorisés, FA-GHOST) | Chaque état distingué par trait, flèche et texte, sans la couleur seule ; transition : opacité = base × gain publié à 0,03 près, statut « FADE » |
| FD-STATES-MOD | NN-01, INV-12, spec §2 (polarités) | Matrice, patch d'essai : positive, négative, active à 0, inactive (raison), Centered et Free, INV ; style lu par la fonction du peintre, texte de TABLE et de la carte | Positive : trait plein, épaisseur ∝ \|profondeur\| ; négative : tirets longs, flèche creuse, « − » en TABLE ; à 0 : trait fin à 30 % ; inactive : pointillé, raison dans STATUS et dans la carte ; losange plein / creux ; « INV » ; styles deux à deux distincts sans la couleur seule |
| FD-FILTER | NN-11 | FM (S55p) et CROSS (S55p) : filtres ALL, ACTIVE, INACTIVE, D (T2) et texte « op2 » | Mêmes emplacements en NEURAL et en TABLE, conformes à la définition (ACTIVE présentes, INACTIVE libres, D (T2) présentes retardées, texte dans les noms de nœuds) ; aucune écriture (état identique octet pour octet, aucune entrée Undo). Matrice : FC-FILTER |
| FD-REACH-MOD | NN-27 | Matrice, patch d'essai avec liens inactifs (Disabled et une autre raison) : NEURAL (focus de la source, Tab), carte, TABLE (rangée, profondeur au clavier), bascule ON de la rangée pour un lien Disabled | Chaque lien inactif atteint au clavier dans les deux vues ; raison lue dans la carte et dans STATUS ; ON le réactive par une transaction (« matrice : modification »), Undo le rend ; état final identique |
| FD-CREATE-MOD | NN-03, INV-05 | Matrice : Entrée et double-clic sur chaque sorte de nœud (source, famille, domaine, destination), sur un lien et sur le vide de la vue NEURAL ; sélecteur d'ajout de TABLE | NEURAL ne crée aucun lien (nombre de liens et état inchangés) ; le sélecteur propose exactement les destinations modulables (`paramModulatable`) ; un ajout par le sélecteur donne un lien et l'entrée Undo de la matrice. FM et CROSS : FA-GHOST et FB-GHOST (16 et 39 emplacements, aucun autre) |

Captures pour la validation du propriétaire (F-03d-0) : S64 sources en mouvement sans focus, source au focus avec son
tiroir et les anneaux Effective, vue repliée à 960 × 640.

### Relevé exigence × réseau (la recette lit ces preuves sur le code final)

| Exigence | FM | CROSS | Matrice |
|---|---|---|---|
| NN-01 | FD-STATES-FM | FB-STATES | FD-STATES-MOD |
| NN-02 | FA-PAINT (c) | FB-PAINT (c) | FD-ACT |
| NN-03, INV-05 | FA-GHOST | FB-GHOST | FD-CREATE-MOD |
| NN-04 | FA-WRITE (classe annoncée = obtenue, transaction « topologie ») | FB-WRITE | sans objet (aucune classe causale) ; audit |
| NN-05, NN-07, NN-17, NN-26 | audit + WRITE | audit + WRITE | audit + WRITE ; NN-26 : validations du propriétaire F-03a, F-03b, F-03c |
| NN-06 | FA-PAINT (a), TEL-INV | FB-PAINT, TEL-INV | FD-ACT (a), TEL-INV |
| NN-08, NN-20, NN-23, INV-03 | FA-SWITCH, FA-COLS | FB-SWITCH, FB-COLS | FC-SWITCH, FC-COLS |
| NN-09, NN-10 | FA-POS | FB-POS | FC-POS (réserve NN-10 acceptée le 2026-12-01) |
| NN-11 | FD-FILTER | FD-FILTER | FC-FILTER |
| NN-12 | FA-FADE | FB-FADE | FC-FADE |
| NN-13 | sans faisceau (16 ≤ 24) | FB-BUNDLE | FC-BUNDLE |
| NN-14, NN-16 | FA-LABELS | FB-LABELS | FC-LABELS |
| NN-15 | FA-KEYS | FB-KEYS | FC-KEYS |
| NN-18 | FA-ID | FB-ID | FC-ID |
| NN-19 | FA-SYNC | FB-SYNC | FC-SYNC |
| NN-21, INV-06 | FA-WRITE (un `begin` / `end` par glisser) | FB-WRITE | FC-WRITE (profondeur de la matrice : pas un paramètre hôte, aucun geste hôte) |
| NN-22 | FA-COLS | FB-COLS | FC-COLS (CLASS sans objet, déclaré) |
| NN-24 | FA-ID | FB-ID | sans objet |
| NN-25 | réserve acceptée (relevé FA-PAINT (d), DIAGNOSTICS) | réserve (FB-PAINT (d)) | réserve (FC-PAINT (d)) |
| NN-27 | FA-GHOST | FB-GHOST | FD-REACH-MOD |
| INV-07, INV-09, INV-11 | UI04-COV, COV-R1 ; `known_failures` inchangé ; TEL-INV | idem | idem |

**Audit statique** (consigné dans le rapport de clôture) : appels d'écriture de `ui/NeuralViews.cpp` et de l'outil
MODULATION (`ParamLink`, transactions de topologie et de la matrice, aucun autre chemin) ; aucune fonction de
réordonnancement ; aucune dépendance nouvelle (INV-08) ; DSP FINAL LOCK.

### Suite, macOS, AddressSanitizer, GC-01

- Code arrêté après F-03d-0 et les critères FD-* (aucune modification de `ui/` ni de `tests/` ensuite, sauf correction
  déclarée). Barrière PASS sous Linux et macOS ; suite complète sous AddressSanitizer **d'un seul tenant** (limite
  portée à 4 h) : 0 erreur, barrière PASS.
- **Campagne GC-01 finale à cinq alternances**, déclenchée à la main sur un commit de documentation portant la marque
  de campagne, même code (précédent : clôture de R2-E). Elle fait foi. Règle : ÉCHEC si une série est en dépassement
  reproductible ; dans ce cas, la cause est allégée avant la clôture et la campagne refaite. NON CONCLUANT sans
  dépassement reproductible : clôture possible, séries hautes portées en vigilance. Séries suivies : ENG-0, ENG-1, ENG-2
  (les trois outils réseau), ENG-8 (DB2-14), GS-06 1080 × 700, GS-05 (information).

### Revue courte des réserves, puis clôture

NN-25 (2 ms par image, réserve acceptée : à lire sur le Mac du propriétaire, ligne « Network view » de DIAGNOSTICS, à
la recette physique), DB2-14, GS-05, ENG-2, GS-06 1080 × 700, NN-10 de la matrice (acceptée). Rapport de clôture
`R2-F-CLOSURE-REPORT.md` (même plan que celui de R2-E), suivi mis à jour ; clôture soumise au propriétaire (cases à
cocher).

### F-03d — résultats Linux (`b012bd4`, compilation locale) et macOS (CI, run 88, `c6214e5`)

Protocole `b172059`. Barrière PASS sous Linux et sous macOS : 250 critères (244 + six FD-*), seul AUT-02 (connu) en
échec ; ARCH-G4 et R2-B1 verts sur `c6214e5` ; INV-01 vérifié ; comparatif du laboratoire compilé ; `git diff d2d08ac
-- source/` vide, `plugin/` inchangé. Mêmes constats sous Linux et sous macOS :

| ID | Résultat | Mesure |
|---|---|---|
| FD-ACT | PASS | (a) sans donnée publiée : 0 nœud actif ; (b) 990 lectures de sources, 0 écart, LFO1 : 27 valeurs distinctes ; (c) profondeurs changées : activités identiques ; (d) tiroir de LFO1 : 2 destinations, 2 anneaux, 0 écart ; 7 familles repliées, 0 écart ; (e) repos : 0 reconstruction ; (f) valeurs du peintre = données de la scène |
| FD-STATES-FM | PASS | 5 états : libre, active à 0, positive, retard D (T2), transition (fondu 0,25 observé, statut « FADE ») ; 5 styles distincts |
| FD-STATES-MOD | PASS | Positive (trait plein, losange plein), négative Free INV (tirets longs, pointe creuse, losange creux, « INV », signe en TABLE), active à 0 (trait fin à 30 %), inactive (pointillé, « disabled » en STATUS et dans la carte) ; 4 styles distincts |
| FD-FILTER | PASS | FM : ALL 16, ACTIVE 12, INACTIVE 4, D (T2) 8, « op2 » 7 ; CROSS : 39, 35, 4, 32, 8 ; mêmes emplacements en NEURAL et en TABLE ; aucune écriture |
| FD-REACH-MOD | PASS | « disabled » et « audio rate not supported by the destination » : 2 / 2 atteints au clavier, raison dans la carte et dans STATUS, rangée et profondeur focalisables ; ON réactive par transaction, Undo rend l'état |
| FD-CREATE-MOD | PASS | Double-clic et Entrée sur source, domaine, faisceau, destination, lien, vide, famille : aucun lien créé, état inchangé ; sélecteur d'ajout : 486 destinations, toutes modulables ; ajout et Undo par la transaction de la matrice |

Constats déclarés :

- **Première mesure de FD-FILTER (Linux)** : le test ne lisait pas les liaisons de CROSS regroupées en faisceaux (S55p
  dépasse 24 liaisons visibles) ; il les lit dépliées au focus de chaque nœud et compte les liaisons visibles (défaut
  de l'instrument, critère inchangé).
- **Marques d'origine et INV dans la fonction de style** : scène d'essai de la matrice (Centered, Free, INV, lien
  désactivé, négatif, profondeur nulle), sans donnée publiée, dessinée avant et après : images identiques pixel à pixel.
- **Rendu de l'activité** : amendement de forme déclaré (remplissage des sources, anneau dans la case), puis validé par
  le propriétaire sur les captures macOS du run 88 (« Oui, je valide »).

Relevé FC-PAINT (d) au run 88 (information) : S64 regroupé 7,43 / 14,63 ms (× 1 / × 2), tiroir ouvert 11,16 / 17,35 ms ;
dernier dessin lu dans DIAGNOSTICS 3,21 ms (NN-25 reste une réserve acceptée).

GC-01 des runs 87 (`2bdf4b9`) et 88 (`c6214e5`) : GS-01 et GS-06 NON CONCLUANT, aucun dépassement reproductible. ENG-2
(MODULATION) : rapport des médianes 1,88 et 1,58 (run 87, 75 % et 100 %), 1,65 et 1,76 (run 88), garanti au plus 1,41.
GS-06 1080 × 700 : 1,34 puis 1,70 (garanti 1,16 puis 1,39) ; 2560 × 1440 : 1,37 au run 88. GS-05 : 1,24 au run 87,
1,17 (dans le seuil) au run 88. **Lecture de la cause d'ENG-2** (mesure locale sous Linux, instrumentation non versée,
éditeur entier à l'échelle 2, S0) : avec MODULATION en NEURAL l'éditeur coûte 9,4 à 12,6 ms contre 6,0 à 8,1 ms en TABLE
(l'ancienne liste) ; la vue NEURAL seule 3,2 à 3,5 ms, dont la scène 1,4 à 1,6 ms (texte 0,7 ms, activité 0,1 ms) et le
fond de la monture de grande taille ; la carte de focus 0,7 à 1,0 ms. Le surcoût vient surtout du remplissage de deux
grands panneaux là où l'ancienne liste était presque vide, pas d'un calcul. La campagne finale à cinq alternances
tranche (règle du protocole).

### F-03d — AddressSanitizer d'un seul tenant, campagne GC-01 finale, revue des réserves

**AddressSanitizer (Linux), code `c6214e5`, suite complète d'un seul tenant** : 250 critères, barrière PASS (seul AUT-02
connu), **0 erreur mémoire**. Une première exécution avec la quarantaine par défaut a été arrêtée par la limite de
mémoire du conteneur (6,1 Gio, après 247 critères, aucune erreur jusque-là) : celle qui fait foi ajoute
`quarantine_size_mb=64` et `allocator_release_to_os_interval_ms=500` aux options déclarées en F-00 (déclaré ; la
détection des débordements est inchangée, la fenêtre de détection d'un usage après libération est plus courte).
L'arrêt du run 4 à 6 600 s était la limite de temps. Seule sur la machine, la suite complète dure environ 15 minutes ;
la lenteur des exécutions précédentes (plus de 110 minutes pour 234 critères) n'est pas expliquée avec certitude
(elles partageaient la machine avec des compilations).

**Campagne GC-01 finale** (cinq alternances, run 89, déclenchée à la main sur `7e46374`, code `c6214e5` ;
`GC01/macos/run89-7e46374/gc01-campagne.txt`) : **aucun dépassement reproductible**, barrière PASS (250 critères).
GS-01 NON CONCLUANT (23 séries non concluantes sur 42, 19 dans le seuil) : ENG-0 et ENG-1 dans le seuil (×0,59 à
×0,84) ; ENG-2 médian ×1,89 / ×1,66 / ×1,30 (100 / 75 / 150 %), garanti ×1,08 à ×1,11 ; ENG-8 ×1,15 à ×1,41. GS-06 NON
CONCLUANT : 1080 × 700 médian ×1,55, garanti ×0,95. GS-05 (information) : ×1,21, extrême ×1,30. Règle du protocole :
NON CONCLUANT sans dépassement reproductible, clôture possible, séries hautes en vigilance.

**Revue courte des réserves** : NN-25 (2 ms par image, réserve acceptée, à lire sur le Mac du propriétaire) ; NN-10 de
la matrice (acceptée) ; ENG-2, GS-06 1080 × 700 et la mémoire de l'éditeur (EC-44) en vigilance, sans dépassement
reproductible ; DB2-14 (ENG-8) inchangée ; aucune mesure sur machine physique (EC-35). Rapport de clôture :
`R2-F-CLOSURE-REPORT.md`.

**R2-F est clos par le propriétaire le 2026-12-01** (« Oui, on clôt », réserves nommées ; `R2-F-CLOSURE-REPORT.md`).

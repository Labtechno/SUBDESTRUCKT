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

Conséquence de « un seul bloc » : les trois réseaux sont maquettés ensemble (F-02) et clos ensemble. Les étapes
internes gardent leurs critères et leurs validations sur captures ; la matrice à 64 liens, risque principal du lot
(saturation, stabilité des positions, coût de rendu), est maquettée et mesurée **dès F-02**, pas après FM et CROSS.

## Plan

| Étape | Objet | État |
|---|---|---|
| F-00 | PERF-ROB : rappels différés de l'éditeur prouvés en faisant tourner la file de messages | Fait sous Linux (`6e50986`) ; macOS en cours |
| F-00b | EC-27 : noms des cinq groupes d'ENGINEERING lus dans le référentiel | Fait sous Linux (`6e50986`) ; macOS en cours |
| F-01 | État des lieux mesuré des trois réseaux contre NN-01 à NN-27 ; consignation de DV-01 (OD-14) | DV-01 consigné (`6516b69`) ; état des lieux : protocole enregistré, mesure à faire |
| F-02 | Maquettes NEURAL / TABLE des trois réseaux (PT-03), matrice à 64 liens, coût de rendu ; choix du propriétaire | À faire |
| F-03 et suivantes | Production par étapes, mesures, validations, clôture et revue courte des réserves | À définir |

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

## F-00b — noms des groupes d'ENGINEERING lus dans le référentiel (EC-27)

Critère (enregistré avec la revue des réserves, `RESERVES-REVIEW-2026-11-30.md`) : les cinq groupes lus par
`nomenclatureText` (`eng.group.network`, `.modulation`, `.banklab`, `.state`, `.tools`) ; exemption retirée du test ;
aucun changement visible.

| ID | Résultat |
|---|---|
| P1-APPLY | **PASS** : 326 occurrences P1, **324 appliquées** (319 avant), 2 sans élément de production (`eng.view.neural`, `eng.view.table` : la bascule NEURAL / TABLE, objet même de R2-F), liste fermée |
| B204-APPLY | **PASS** : 2 211 appliquées, 5 sans élément (liste fermée) |
| ENG-NAV, WS-E07 | PASS : mêmes cinq libellés à l'écran, navigation identique |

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

# ARCH-UI-04-R2-J — Compte rendu d'exécution (avant l'essai en main)

Lot : nouvelle PERFORMANCE, étape 2 du plan d'action de la recette du 2026-12-01. Critères et décisions :
[README du lot](README.md). Rédigé le 2026-12-02 à 9 h 05, avant l'envoi et avant la recette macOS.

**État au 2026-12-02, 9 h 36 : code écrit, recette automatique passée sous Linux puis sous macOS (section 8). L'essai en
main du propriétaire reste à faire. Lot ouvert.**

## 1. Ce qui change à l'écran

| Avant (0908ac3) | Après |
|---|---|
| Colonne de droite : FM, MONITOR, puis plaque AUTONOMOUS STATES | Colonne de droite : FM (réseau agrandi), puis MONITOR. Plus de plaque des états |
| MONITOR à trois modes : SCOPE, SPECTRE, XY | Deux modes : SCOPE, SPECTRE |
| Afficheur XY de WAVETABLE : lecture seule | Pilotable à la souris : glisser dans le plan (WT X et WT Y), glisser sur la jauge (WT Z), Maj pour un réglage fin, double-clic pour les valeurs par défaut |
| WT X, WT Y, WT Z, FM INDEX : grands boutons (NEXUS XL) dans les grandes fenêtres | Boutons de taille courante (NEXUS S) partout |
| MACROS : un libellé « M1 » sur le bouton et un nom en dessous | Un seul nom par macro, à la place du libellé ; double-clic pour le renommer |
| BALANCE : curseur horizontal dans un large cadre | Un bouton dans un cadre étroit ; la place va aux macros |
| OUTPUT : curseur vertical, lecture PEAK, compteurs de sûreté | OUT GAIN seul (bouton). La lecture PEAK reste dans la barre du haut ; les compteurs sont dans DIAGNOSTICS |
| États autonomes (Drone, armements, autorisation, transport, sortie) dans PERFORMANCE | Dans ENGINEERING › DIAGNOSTICS. Le bouton AUTHORIZE reste dans la barre |

Captures du rendu réel sous Linux : [captures-linux/](captures-linux/) (960 × 640, 1180 × 760, 1440 × 900, 1920 × 1200, et
1440 × 900 avec la topologie FM la plus dense). Les captures macOS viendront de la CI.

Zone du réseau FM à 1440 × 900 : **422 × 412 px** (elle était d'environ 256 × 250 px).

## 2. Résultats sous Linux

- Suite du wrapper : **293 critères, 292 PASS, 1 FAIL connu (AUT-02)** ; barrière `check_results.sh` : PASS.
  `tests/expected_results.txt` : 475 → 482 lignes (sept lignes RJ-* ajoutées, aucune retirée). `known_failures` non modifié.
- Les sept critères du lot sont passés **à leur première mesure** :

| ID | Résultat |
|---|---|
| RJ-LAY-01 | PASS : aux quatre tailles, aucune plaque ni afficheur des états autonomes ; OUTPUT = OUT GAIN seul ; 28 plaques visibles sur 28, 0 chevauchement, 0 hors vue ; aucun défilement |
| RJ-LAY-02 | PASS : 20 commandes sur 20 en NEXUS S ; aucun texte sous FM INDEX quand une route existe |
| RJ-LAY-03 | PASS : zone 422 × 412 px ; 33 cas (patch initial et dix topologies d'usine, à 1180 × 760, 1440 × 900 et 1920 × 1200), 168 liaisons, 0 sans étiquette |
| RJ-MON-01 | PASS : deux modes ; MONITOR présent aux quatre tailles ; aucune vue XY ni réseau dedans |
| RJ-XY-01 | PASS : plan = WT X et WT Y, un geste hôte chacun ; jauge = WT Z ; Maj dix fois plus fin (0,02 pour un déplacement de 0,2 du plan) ; double-clic = valeurs par défaut ; disposition appliquée à la fin du geste ; aucun geste ouvert au masquage ni à la fermeture |
| RJ-MAC-01 | PASS : nom affiché à la place du libellé 4 / 4 ; renommable par double-clic 4 / 4 ; aucun second libellé M1 à M4 ; renommage relu d'un état enregistré |
| RJ-STATE-01 | PASS : exécution suspendue : AUTHORIZE visible dans la barre aux quatre tailles ; DIAGNOSTICS donne Drone, armements, modules armés, autorisation et sa source, transport, sortie, ELP, guard, limiteur |

- Mesure d'information, hors critère : un glisser dans le plan XY s'annule en **un** pas d'UNDO (WT X et WT Y reviennent
  ensemble).
- RI-MON-01 (lot R2-I) reste produit et passe ; RJ-MON-01 s'y ajoute, il ne le retire pas de la barrière.
- RJ-G01 : `git diff d2d08ac -- source/` vide ; `plugin/` identique à `04b5123` ; registre des 703 StableID intact
  (B204-APPLY : 0 nom hôte ou StableID modifié).
- RJ-G03 : contrôle de syntaxe clang sur 13 fichiers C++ modifiés ou ajoutés : 0 erreur ; seul avertissement, celui
  attendu (`createEditorIfNeeded`).
- RJ-G04 (campagne GC-01) et RJ-G05 (essai en main) : à faire.

## 3. Tests existants adaptés

Règle suivie : aucun critère retiré. Quand une clause contredisait une décision du propriétaire, elle est remplacée et
nommée ici. « Mise en place » veut dire que seule la façon d'atteindre l'objet testé change.

| Critère | Nature | Ce qui change |
|---|---|---|
| PT-01 | clause remplacée (INC-08, INC-09, INC-12) | Structure attendue : plus de plaque States, de cellule PEAK ni de cellules de nom de macro ; BALANCE et OUT GAIN en NEXUS S. Seuils : voir D-2 |
| LAY-GEOM | clause remplacée (INC-06, 07, 08, 09, 12) | Mêmes retraits ; le nom de macro doit tenir dans la cellule de sa commande (plus ou moins un demi-écart) et deux noms voisins ne doivent pas se toucher ; gabarit : NEXUS S pour BALANCE et OUT GAIN partout |
| WS-P05, CORE-07 | clause remplacée (INC-08) | « Le grand bouton est remplacé par un petit au relâchement » devient « même bouton, un seul geste, disposition appliquée au relâchement » |
| WS-P04 | clause remplacée (INC-09) | Le moniteur n'est plus jamais replié ; la clause sur le panneau des états est sans objet |
| MOUNT-REL | clause remplacée (INC-02, INC-09) | Au moins 3 afficheurs gardés en image au lieu de 4 |
| AX-02 | clause remplacée (nouvelle composition) | Ordre de tabulation attendu = ordre visuel : en COMPACT le MONITOR vient après OUT GAIN |
| BAR-AUTO | clause remplacée (INC-09) | Le compte d'armements de la barre est comparé à celui de DIAGNOSTICS, plus à la plaque de PERFORMANCE |
| HUD-DATA, HUD-SRC, EC03-FIX | clause remplacée (INC-09, INC-12) | PEAK : lecture de la barre ; états autonomes : lignes de DIAGNOSTICS ; « une seule lecture PEAK, dans la barre » |
| MON-SEL | clause remplacée (INC-02) | Deux modes au lieu de trois |
| TEL-STATES, TEL-SRC, TEL-PEAK | clause remplacée (INC-02, 09, 12) | États lus dans DIAGNOSTICS ; point XY lu sur l'afficheur de WAVETABLE ; PEAK sur la barre seule |
| TEL-INV | inventaire mis à jour | Dix lectures retirées de `PerformanceView.cpp`, trois ajoutées dans `EngineeringView.cpp` (`B2-06-TELEMETRY-INVENTORY.csv`) |
| P1-APPLY, B204-APPLY | liste déclarée, fermée | Onze occurrences validées retirées par décision : [R2-J-RETIRED-OCCURRENCES.csv](R2-J-RETIRED-OCCURRENCES.csv). Le test échoue si une ligne de la liste est encore présente, ou si une occurrence absente n'y figure pas. Le nom de macro peint est le nom saisi par l'utilisateur |
| M1-APPLY | liste déclarée, fermée | Quatorze textes validés retirés de `PerformanceView.cpp` ou déplacés : [R2-J-M1-RETIRED.csv](R2-J-M1-RETIRED.csv). « Déplacé » exige le texte dans le nouveau fichier ; chaque ligne doit servir |
| COV-R1 | dénominateurs republiés | [J-COVERAGE-DENOMINATORS.csv](J-COVERAGE-DENOMINATORS.csv) : NEXUS 2880 → 2892, PLASMA 24 → 12, Cybernetic HUD 852 → 840, chaque écart justifié |
| RI-HOLD-02 à 06 | clause remplacée (INC-12) | Trois lectures de crête au lieu de quatre (celle d'OUTPUT n'existe plus) |
| RI-MON-01 | clause remplacée (INC-02) | Deux modes ; aucune vue XY dans le MONITOR |
| PB-J3, PLAS-Z, EC19 et le test à deux éditeurs | mise en place | Les curseurs PLASMA V et PLASMA H ne sont plus dans PERFORMANCE : le test crée un vrai curseur lié à OUT GAIN ou à BALANCE pour exercer le composant |
| ROB-ASYNC | mise en place (déjà dans `0908ac3`) | Sélecteur rétréci à 60 px pour atteindre le mode liste |
| Captures C-03 | sans objet | La capture du panneau des états ouvert n'est plus produite |

## 4. Déclarations de méthode

- **D-1. Proposition codée sans maquette préalable.** Déclaré à l'ouverture (README). Le propriétaire a validé sur des
  captures du rendu réel, avec deux retouches, appliquées.
- **D-2. Seuils de disposition recalculés.** La règle de PT-01 est gardée : le seuil d'une disposition est le plus petit
  canvas où le pad fait 300 px, afficheurs visibles. Avec la nouvelle composition : STANDARD 1108 × 626 → **940 × 564** ;
  COMPACT 814 × 552 → **814 × 530**. WIDE et STANDARD ont maintenant la même composition ; le seuil WIDE (1300 × 662) est
  gardé par convention et ne change plus rien à l'écran. Effet visible : une fenêtre de 1080 × 700 passe de la composition
  COMPACT à la composition des grandes fenêtres. 960 × 640 reste en COMPACT, comme sur la capture validée.
- **D-3. Texte du FM sans route.** La capture montrée au propriétaire portait une phrase nouvelle (« No FM route yet… »).
  Elle n'avait pas été validée comme texte : le code reprend le texte validé M-1, mot pour mot.
- **D-4. Défaut trouvé par un test adapté.** Les noms de macro débordaient de 6 px de chaque côté ; en COMPACT, deux noms
  voisins se recouvraient de 4 px. Corrigé (débord d'un demi-écart au plus) ; LAY-GEOM le vérifie désormais.
- **D-5. Textes retirés sans remplacement à l'écran.** « no self-loop on the carrier » (expliquait l'absence de FM FDBK)
  et le libellé court « PRE-CHAIN » de BALANCE ne sont plus affichés. Le nom complet de BALANCE est dans son infobulle.
  L'explication de FM FDBK est à reprendre avec le réseau modifiable (INC-05, étape 4).
- **D-6. Ligne R2-I devenue sans objet.** Le remplacement « 1 s hold » enregistré à l'essai du matin visait l'infobulle
  de la lecture PEAK d'OUTPUT, retirée par INC-12. La ligne de `B2-06-M1-SUPERSEDED.csv` est annotée. Le maintien de 1 s
  lui-même reste en place (lecture de la barre).
- **D-7. Recette macOS du dernier envoi R2-I (`0908ac3`) lue ce matin** : CI ARCH-G4 run 227, preuves run 101,
  laboratoire run 84 : succès ; barrière PASS (286 critères, 1 FAIL connu). Campagne GC-01 à cinq alternances lue :
  aucun dépassement reproductible ; réserves connues inchangées (ENG-2 à 75 % : 1,66 ; GS-06 1080 × 700 : 1,33 ;
  GS-05 : 1,27).

- **D-8. Envoi fait pendant qu'une CI tournait (erreur de méthode).** Le 2026-12-02 à 10 h 06, l'envoi du commit de
  documentation `4bc0a3f` est parti alors que le run 230 (documentation aussi) était en cours : la vérification « CI au
  repos » et l'envoi étaient dans la même commande, et la condition ne couvrait que la récupération, pas l'envoi. Aucun
  code n'est concerné, et le run 231 s'est mis en file normalement. La règle reste : vérifier dans une commande séparée,
  puis envoyer.

## 5. Limites à connaître

- Les critères RJ-* sont mesurés sous Linux seulement à ce stade.
- Le pilotage XY est vérifié par des événements souris injectés, pas par une vraie souris : c'est l'objet de l'essai en main.
- L'afficheur XY pilote WT X, WT Y et WT Z. Il ne montre pas la forme d'onde.
- À 960 × 640 le réseau FM reste petit : des liaisons peuvent rester sans étiquette (indicateur « +N », limite déjà
  déclarée en R2-I).

## 6. Demandes du propriétaire reçues pendant le lot, non traitées ici

Le 2026-12-02 à 8 h 58, le propriétaire demande : réduire le graphique SYMBIOTIC CORE d'un tiers pour préparer deux
évolutions, un graphique spectral 3D des formes d'onde de la wavetable et un écran de la forme d'onde FM. Sa consigne :
« Finis ton lot en cours pour le moment, nous ferons un autre lot après car je n'ai pas fini de te donner des modifs. »
**Rien n'est décidé** sur la mesure de la réduction, l'usage de la place libérée ni la date des deux écrans : les trois
questions posées sont restées sans réponse et seront reposées à l'ouverture du lot suivant. Deux contraintes ont été
signalées : l'interface ne lit pas aujourd'hui les formes d'onde de la banque (un accès en lecture toucherait `plugin/`,
sous verrou) ; le moteur ne publie pas le signal FM seul.

**Correction du 2026-12-02, 9 h 48 (erreur de ma part, déclarée).** La première contrainte est fausse. Vérifié dans le
code : l'interface lit déjà la banque active (`resolveBank(proc.currentBank())`, déjà utilisé par l'afficheur XY) ; la
banque donne ses formes (`sample`, `raw`) et le spectre de chaque forme (`specMag`, 1 024 harmoniques, préparé hors temps
réel). Un écran de la wavetable ne demande donc **aucune** ouverture de `plugin/` ni de `source/`. Le propriétaire en a
été informé vers 9 h 41. Ce qui reste vrai : l'effet de WT Z est calculé par le moteur et n'est pas dans la banque.

Écran FM, décisions du même matin (détail au README) : la piste « orbite FM » est refusée (« gadget ») ; le style retenu
pour la maquette du lot suivant est celui de l'image de référence du propriétaire, une onde de repère nette et le son FM
en nuage de traces superposées ; la source du nuage (calculée ou mesurée) sera décidée sur maquette.

## 7. Suite

1. Envoi, recette macOS (CI), lecture de la campagne GC-01.
2. Compilation locale sur le Mac du propriétaire, essai en main dans Reason (avec la revérification des deux changements
   de R2-I : maintien de 1 s, NETWORK retiré du MONITOR).
3. Lot suivant : selon les modifications que le propriétaire donnera.

## 8. Recette macOS du code `b9d0f8e`

Lue le 2026-12-02 à 9 h 35. Les trois passages de la CI sont en succès : ARCH-G4 run 228, preuves run 102, laboratoire
run 85.

- Barrière : PASS. 293 critères, 1 FAIL connu (AUT-02). Les sept lignes RJ-* sont PASS, avec les mêmes valeurs que sous
  Linux (zone du réseau 422 × 412 px ; 33 cas, 168 liaisons, 0 sans étiquette).
- Capture macOS de PERFORMANCE à 1440 × 900 regardée
  (`B2-PRODUCTION-INTEGRATION/PB/runs/macos/run102-b9d0f8e/c03-performance-wide-1440x900.png`) : conforme à la capture
  Linux validée.
- **Campagne GC-01, cinq alternances (RJ-G04)** : **aucun dépassement reproductible** (GS-01 : 0 sur 42 séries ; GS-06 :
  0 sur 5). Le critère est tenu à la lettre.

**Ce que la campagne ne permet pas de dire.** Cette exécution est plus bruitée que la précédente : 19 séries GS-01 « non
concluant » au lieu de 4 au run 101, et les cinq séries GS-06 non concluantes. La première alternance de chaque série est
lente pour la référence comme pour le code courant (par exemple ENG-2 à 75 % : référence 10,36 puis 7,56 à 5,57). Les
réserves connues sont toujours là, sans conclusion nouvelle : ENG-2 à 75 % 1,80 ; GS-06 1080 × 700 1,24 ; GS-05 1,27.

**Point à surveiller, déclaré.** La série d'information GS-02 « PERF-dynamique-total » (p95) passe d'un rapport 0,99 au
run 101 à **1,30** ici, verdict « non concluant ». Hors première alternance, les valeurs sont pourtant régulières :
référence 19,3 / 20,1 / 18,5 / 18,4 ; code courant 32,2 / 24,5 / 25,2 / 24,5. PERF-0 à 100 % va dans le même sens (1,19,
dans le seuil). Lecture prudente : la PERFORMANCE en mouvement coûte probablement un quart de plus à dessiner avec ce lot.
Cause vraisemblable, **non mesurée** : les afficheurs agrandis (réseau FM de 256 × 250 à 422 × 412 px, afficheur XY
élargi), redessinés quand le son bouge. Ce n'est pas un dépassement établi, mais ce n'est pas rien non plus : la mesure
ciblée est à faire avant d'agrandir encore des afficheurs ou d'ajouter une animation permanente (demandes du lot suivant).


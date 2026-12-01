# ARCH-UI-04-R2-F — Adaptive Neural Network et Dual View — rapport de clôture

Date : 2026-12-01. Branche : `feature/arch-g4-full-development`. Statut : **LOT CLOS par le propriétaire le 2026-12-01**
(case à cocher, §3).
Code arrêté à `c6214e5` (aucune modification de `ui/` ni de `tests/` depuis). Le détail des protocoles, critères,
mesures et états « avant » est dans `README.md` (même dossier). Lot ouvert le 2026-11-30 en **un seul bloc** (OD-19) :
une maquette d'ensemble des trois réseaux, une clôture.

## 1. Ce que le lot a livré

| Étape | Contenu | Preuve (macOS) |
|---|---|---|
| F-00 | Rappels différés de l'éditeur sans plantage à la destruction (PERF-ROB, réserve de B2-07) | ROB-ASYNC (run 75) |
| F-00b | Noms des groupes d'ENGINEERING lus dans le référentiel (EC-27 réduit) | Run 75 |
| F-01 | État des lieux mesuré des trois réseaux (état « avant ») | NET-INV (run 76) |
| F-02a | Maquettes NEURAL / TABLE des trois réseaux, validées : tracé organique, TABLE de FM et CROSS en liste à colonnes, seuils 25 % / 24 liaisons / 2 ms | NET-MOCK (run 77.2) |
| F-02b | PT-03 : coût de rendu ; 2 ms non tenues sur la machine virtuelle ; liaisons animées par décision du propriétaire | NET-COST, NET-COST-R (runs 78.3, 79.4) |
| F-03-0 | Inventaire des critères qui lisent les outils réseau ; règles de migration | — |
| F-03a | FM NETWORK en production : vues NEURAL et TABLE, carte de focus, clavier, synchronisation avec l'Inspector, temps de dessin dans DIAGNOSTICS | FA-* 11 / 11 (run 80) |
| F-03b | CROSS NETWORK en production : faisceaux au-delà de 24 liaisons, six états de liaison | FB-* 13 / 13 (run 82) |
| F-03c | MODULATION en production : vue NEURAL de la matrice (sources par famille, domaines, tiroirs), TABLE complétée de LOCK et de la profondeur au clavier | FC-* 12 / 12 (runs 84, 86, 87) |
| F-03d-0 | Activité publiée de la matrice : remplissage et halo des sources, anneau Effective des destinations modulées | FD-ACT (run 88) |
| F-03d | Recette d'ensemble : états de FM et de la matrice, filtres de FM et CROSS, liens inactifs, création réservée au sélecteur | FD-* 6 / 6 (run 88) |

## 2. Exigences du lot

| Exigence | FM | CROSS | Matrice | État |
|---|---|---|---|---|
| NN-01 États de liaison | FD-STATES-FM | FB-STATES | FD-STATES-MOD | PASS |
| NN-02 Profondeur et activité distinctes | FA-PAINT (c) | FB-PAINT (c) | FD-ACT | PASS |
| NN-03, INV-05 Aucune connexion libre | FA-GHOST | FB-GHOST | FD-CREATE-MOD | PASS |
| NN-04 Classe causale par transaction validée | FA-WRITE | FB-WRITE | sans objet | PASS ; audit |
| NN-05 Aucun réordonnancement | audit | audit | audit | PASS (audit, §2 bis) |
| NN-06 Aucune activité non publiée | FA-PAINT (a), TEL-INV | FB-PAINT, TEL-INV | FD-ACT (a), TEL-INV | PASS |
| NN-07, NN-17 Un modèle, mêmes chemins d'écriture | FA-WRITE + audit | FB-WRITE + audit | FC-WRITE + audit | PASS |
| NN-08, NN-20, NN-23, INV-03 TABLE gardée ; bascule sans écriture ; mémoire hors preset, NEURAL par défaut | FA-SWITCH, FA-COLS | FB-SWITCH, FB-COLS | FC-SWITCH, FC-COLS | PASS |
| NN-09 Positions fixes | FA-POS | FB-POS | FC-POS | PASS |
| NN-10 Aucun déplacement | FA-POS | FB-POS | FC-POS | PASS ; matrice : **réserve acceptée** (destination nouvelle en fin de son groupe) |
| NN-11 Filtres sans écriture | FD-FILTER | FD-FILTER | FC-FILTER | PASS |
| NN-12 Estompage 25 % | FA-FADE | FB-FADE | FC-FADE | PASS |
| NN-13 Densité, faisceaux au-delà de 24 | sans faisceau (16) | FB-BUNDLE | FC-BUNDLE | PASS |
| NN-14, NN-16 Libellés sans chevauchement, ≥ seuil à 75 % | FA-LABELS | FB-LABELS | FC-LABELS | PASS |
| NN-15 Clavier | FA-KEYS | FB-KEYS | FC-KEYS | PASS |
| NN-18 Identités de route | FA-ID | FB-ID | FC-ID | PASS |
| NN-19 Sélection synchronisée | FA-SYNC | FB-SYNC | FC-SYNC | PASS |
| NN-21, INV-06 Même transaction, mêmes gestes | FA-WRITE | FB-WRITE | FC-WRITE (pas de geste hôte : profondeur de matrice) | PASS |
| NN-22 Colonnes de TABLE | FA-COLS | FB-COLS | FC-COLS (CLASS sans objet) | PASS |
| NN-24 Classe identique dans les deux vues | FA-ID | FB-ID | sans objet | PASS |
| NN-25 2 ms par image | relevé | relevé | relevé | **Réserve acceptée** (2026-11-30) : non tenu sur la machine virtuelle ; à lire sur le Mac du propriétaire |
| NN-26 Modèles de routage propres | validation F-03a | validation F-03b | validation F-03c | PASS (SUBJ + audit) |
| NN-27 Routes inactives atteignables | FA-GHOST | FB-GHOST | FD-REACH-MOD | PASS |
| INV-07, INV-09, INV-11 | UI04-COV, COV-R1 ; `known_failures` inchangé ; TEL-INV | | | PASS |

### 2 bis. Audit statique

- **Chemins d'écriture** (NN-07, NN-17) : `ui/NeuralViews.cpp` n'écrit que par la commande liée de profondeur
  (`ParamLink`, gestes hôte) et par les transactions de topologie du processeur (ajout, retrait de route) ; l'outil
  MODULATION (`EngineeringView.cpp` : `MatrixTool`, `MatrixCard`, `ModMatrixPage`, `ModRow`) n'écrit que par
  `modAdd`, `modUpdate`, `modRemove`. Aucun autre chemin.
- **Réordonnancement** (NN-05) : aucune fonction ne change l'ordre du signal ni des nœuds du moteur ; les positions des
  vues sont calculées par des grilles (NN-09).
- **Dépendances** (INV-08) : aucune bibliothèque, aucun SDK ni licence nouvelle ; aucun rendu 3D.
- **DSP FINAL LOCK** : `git diff d2d08ac -- source/` vide ; `plugin/` inchangé.

## 3. Décisions et validations du propriétaire (cases à cocher)

2026-11-30 : un seul bloc (OD-19) ; PERF-ROB et EC-27 au début du lot ; direction des maquettes ; tracé organique ;
TABLE en liste à colonnes ; seuils 25 % / 24 / 2 ms ; « Tout animer, même au-delà de 2 ms » (NN-25 en réserve) ; vue
NEURAL de FM ; profondeur en TABLE par le bouton DEPTH du référentiel ; CROSS ; TABLE de CROSS avec défilement.
2026-12-01 : vue NEURAL et TABLE de MODULATION ; réserve NN-10 de la matrice « Garder tel quel » ; activité en direct
de la matrice. Chaque validation est datée et citée dans `README.md`.

Clôture (2026-12-01, après la campagne finale du run 89 et la suite AddressSanitizer d'un seul tenant) : question posée
avec les cinq réserves nommées (2 ms par image à lire sur le Mac ; coût de l'onglet MODULATION ; redimensionnement en
1080 × 700 et mémoire de l'éditeur ; destination nouvelle en fin de groupe ; aucune mesure sur machine physique) —
**« Oui, on clôt »**.

## 4. Erreurs de méthode déclarées pendant le lot

- F-00 (constat) : AddressSanitizer a trouvé une lecture après libération réelle dans un test d'un lot précédent
  (AX-02, R2-C), corrigée.
- F-03c : le message du commit `f0851fc` cite l'identifiant local du protocole (`5a6a1e7`) au lieu du publié (`4f1a880`).
- F-03c, run 83 : clics de bascule asynchrones dans le test (FC-WRITE, FC-ID, FC-COLS) ; **FC-PAINT non analysé à
  part**, attribué à tort aux mêmes causes.
- F-03c, runs 85 et AddressSanitizer : la saisie du filtre texte était attendue par un délai fixe de 30 ms (FA-POS,
  FB-POS, FC-POS) : contrôle vide sur machine lente et notifications arrivant dans la fenêtre de repos de FC-PAINT ;
  première correction insuffisante (attente arrêtée à la première reconstruction), seconde correction par un message
  témoin. Causes établies par trace de pile.
- F-03c : défilement et ligne d'aide à moitié cachée à 960 × 640 avec l'Inspector en bas, vus sur capture et corrigés.
- F-03c, GC-01 du run 84 : dépassement reproductible à 1080 × 700 (outils masqués reconstruits à chaque
  redimensionnement), corrigé.
- **F-03d : l'activité publiée de la matrice n'était pas dessinée (NN-02)** alors que l'inventaire de télémétrie la
  déclarait ; FC-PAINT (c) vérifiait la demande de repeint, pas ce que la vue montrait. Trouvé en préparant la
  recette, signalé au propriétaire, ajouté (F-03d-0) et validé sur capture.
- F-03d : première mesure de FD-FILTER sans lecture des faisceaux de CROSS (instrument corrigé, critère inchangé).
- AddressSanitizer : deux exécutions complètes arrêtées avant la fin (limite de temps, puis mémoire du conteneur) ;
  suite complète d'un seul tenant obtenue avec une quarantaine réduite (§5).

## 5. État à la clôture

Code arrêté à `c6214e5`.

- **Linux** : barrière PASS, 250 critères, seul AUT-02 (connu) ; `known_failures` non modifié.
- **macOS (run 88)** : barrière PASS, 250 critères, seul AUT-02 ; ARCH-G4 (compilation, tests, paquets, pluginval,
  INV-01, RealtimeSanitizer) et R2-B1 verts.
- **AddressSanitizer (Linux), d'un seul tenant** : 250 critères, barrière PASS, **0 erreur mémoire**. Options :
  `detect_leaks=0`, `alloc_dealloc_mismatch=0` (déclarée en F-00), `quarantine_size_mb=64` et
  `allocator_release_to_os_interval_ms=500` : la suite entière dépassait la mémoire du conteneur (arrêt à 6,1 Gio) avec
  la quarantaine par défaut.
- **Campagne GC-01 finale** (cinq alternances, run 89, déclenchée à la main sur le commit de documentation `7e46374`,
  même code ; `GC01/macos/run89-7e46374/gc01-campagne.txt`) : **aucun dépassement reproductible** ; barrière du run PASS
  (250 critères). Elle fait foi.

| Seuil | Résultat |
|---|---|
| GS-01 | NON CONCLUANT, 0 dépassement reproductible (42 séries : 23 non concluantes, 19 dans le seuil). ENG-0 (FM) et ENG-1 (CROSS) dans le seuil et plus rapides que la référence (×0,59 à ×0,84). ENG-2 (MODULATION) médian ×1,89 à 100 %, ×1,66 à 75 %, ×1,30 à 150 %, garanti ×1,08 à ×1,11. ENG-8 (DB2-14) ×1,15 à ×1,41 |
| GS-06 | NON CONCLUANT, 0 dépassement reproductible ; 1080 × 700 médian ×1,55, garanti ×0,95 |
| GS-05 (mémoire, information) | médian ×1,21, garanti ×1,15, extrême ×1,30 : non concluant par l'extrême (comme EC-44) |
| GS-02 (information) | médian ×0,99 |

ENG-2 : le rendu complet de l'onglet MODULATION coûte plus que l'ancienne liste, presque vide à l'état initial ; la
mesure locale (§ « Lecture de la cause d'ENG-2 » du README) attribue le surcoût surtout au remplissage de deux grands
panneaux (vue NEURAL et carte de focus), pas à un calcul ; l'activité ajoutée en F-03d-0 pèse 0,1 ms.

## 6. Réserves portées après la clôture

| Réf. | Réserve | Suite |
|---|---|---|
| NN-25 | 2 ms par image non tenues sur la machine virtuelle (liaisons animées, décision du propriétaire) | Lecture sur le Mac du propriétaire (DIAGNOSTICS, ligne « Network view ») à la recette physique |
| NN-10 (matrice) | Une destination nouvelle se place en fin de son groupe ; les lignes du dessous descendent d'un cran | Acceptée par le propriétaire (2026-12-01) |
| ENG-2 | Rendu complet de l'onglet MODULATION jusqu'à ×1,9 la référence (médian), sans dépassement reproductible | Vigilance ; mesure physique |
| GS-06 | Redimensionnement à 1080 × 700 : médian ×1,55, sans dépassement reproductible | Vigilance ; mesure physique |
| EC-44 | Mémoire de l'éditeur : ×1,17 à ×1,24 selon les runs, extrême ×1,30 à la campagne finale (seuil d'information ×1,25) | Vigilance ; mesure physique |
| DB2-14 | ENG-8 (connue avant R2-F) | Vigilance |
| EC-35 | Aucune mesure sur machine physique | Avant distribution |

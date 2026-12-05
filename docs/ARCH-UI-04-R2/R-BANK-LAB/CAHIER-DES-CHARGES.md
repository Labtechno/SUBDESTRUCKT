# R2-R — BANK LAB : cahier des charges (projet, à valider par le propriétaire)

Rédigé le 2026-12-05 au matin, étape 6 du plan d'action de la recette du 2026-12-01 (« Étape 6 : BANK LAB
(Recommandé) »). Rien n'est codé : ce document et les deux maquettes sont à valider avant tout code.

**Statut : validé par le propriétaire le 2026-12-05 à 7 h 55 (cases cochées, voir §8) ; critères BL-* enregistrés à
cette date, avant toute mesure.** `plugin/` n'est pas touché. Le verrou de `source/` est levé pour une seule fonction
(R-4, question 4 : `UserBanks` dans `source/core/WtAssets`). Le moteur sait déjà tout faire : une banque est une grille de formes (au plus 64 par table et
16 tables), immuable, identifiée par son contenu ; changer de banque passe par l'Undo. Le lot change la façon de
fabriquer une banque et de la comprendre.

## 1. Sources

- Recette du 2026-12-01 (`H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md`), **INC-21** : « BANK LAB ressemble à Serum
  mais ne se comprend pas ». Décision du propriétaire : **vignettes** de toutes les formes avec opérations (déplacer,
  copier, coller, insérer, supprimer) ; **outils de dessin** sur grille. Capture : `recette-2026-12-01/INC-21-bank-lab.png`.
- Plan d'action (même document, §3) : étape 6, maquette **oui**, ordre de grandeur **moyen**.
- Bulles d'aide (R2-P) : les textes de BANK LAB s'écrivent avec cette étape (choix du 2026-12-04, 1 h 08).
- Méthode : critères écrits avant la mesure et jamais abaissés ; maquette validée ; tests et barrière ; GC-01 ; essai en
  main dans Reason par le propriétaire pour clore.

## 2. Ce qui existe aujourd'hui (relevé du code, 2026-12-05)

| Où | Ce qu'on peut faire | Problème |
|---|---|---|
| Rangée du haut | Importer un WAV (longueur de cycle 256 à 4096), exporter la banque active en WAV | « cycle 2048 » sans explication |
| Éditeur de forme | Choisir une forme par un curseur (numérotée **à partir de 0**), la redessiner à la souris ou au clavier sur **64 points**, APPLY WAVE / REVERT | On ne voit qu'une forme à la fois ; aucune vue d'ensemble de la banque ; pas de déplacer, copier, coller, insérer, supprimer |
| Rangée « Générer » | Cinq recettes (Harmonic Tilt, Pulse Width, Random Spectra, Formant, Fold), tailles 16 × 1, 16 × 4, 64 × 16, graine, intensité | Libellés bruts (curseurs sans nom) |
| Bibliothèque | Nom, SAVE .SDWT, liste, LOAD | « .sdwt », « library: 0 file(s) » |
| Liste « BANKS » | Texte : identifiants `factory:` / `user:`, Kio, « immutable, shared, copy-on-write », SHA-256 | Console de développeur (A-10) |

Défauts relevés pendant ce relevé (à corriger dans le lot) :

| # | Constat | Mesure |
|---|---|---|
| D-1 | Le dessin part de **64 points** : APPLY remplace toute la forme par 64 segments droits, même si un seul point a bougé. Le détail fin d'une forme importée ou générée est perdu (visible sur la capture INC-21 : trait gris détaillé, trait vert simplifié). | Code de `WaveEditor` (`ui/EngineeringView.cpp`) |
| D-2 | Chaque banque créée (APPLY, Générer, Importer, Charger) **reste en mémoire jusqu'à la fermeture de Reason**, même abandonnée, et s'ajoute aux listes (« Saw (b5) * », puis « * * »…). | 16 × 4 : 6 Mio par banque ; 64 × 16 : 96 Mio par banque (mesuré, conteneur Linux) |
| D-3 | L'interface se **fige** pendant la fabrication d'une grande banque (APPLY, Générer, Importer). | 64 × 16 : 0,48 s de fabrication + 0,04 s d'identifiant (conteneur Linux ; à mesurer sur le Mac) ; 16 × 4 : 0,03 s |
| D-4 | Jargon sur la page (identifiants internes, SHA-256, copy-on-write, Kio). | Capture INC-21 |

Contrainte connue : l'historique Undo a un budget de 64 Mio. Un changement de banque 64 × 16 y prend jusqu'à 16 Mio
(l'état avant et l'état après contiennent chacun la banque). Une banque 16 × 4 y prend 1 Mio.

## 3. Ce que fait le musicien (maquettes n° 1 et n° 2)

Maquette n° 1 (`maquettes/bank-lab-1-1440x900.png`) : la page entière avec la banque usine Metal Spectra
(16 × 4), formes réelles. Maquette n° 2 (`maquettes/bank-lab-2-1440x900.png`) : planche des gestes (avant → après).

Repères de la maquette n° 1 :

1. **Banque active** : liste (mêmes banques que dans SOUND DESIGN), IMPORT WAV… avec la longueur d'une forme dans le
   fichier (CYCLE), EXPORT WAV….
2. **Brouillon** : toujours visible (rien ne bouge quand il change). « 3 changes not heard yet: APPLY to hear them »,
   REVERT, APPLY.
3. **SHAPES** : toutes les formes en vignettes. Une rangée par table (WT Y), une colonne par place dans la table
   (WT X), numérotées à partir de 1. Un point jaune marque une forme changée et pas encore appliquée. Le repère bleu ▶
   montre la forme lue à la valeur de base de WT X et WT Y (sans la modulation), avec les mêmes règles de bord que le
   moteur (X BOUND, Y BOUND).
4. **Opérations** : COPY, PASTE, INSERT, DELETE ; glisser pour déplacer, Alt + glisser pour copier ; clic droit : le
   même menu.
5. **DRAW** : la forme choisie en grand, avec ‹ › pour passer à la voisine ; outils PENCIL et LINE ; grille (GRID)
   avec SNAP ; boutons SINE, CLEAR, INVERT, REVERSE.
6. **Nouvelle banque** : recettes (CREATE) et bibliothèque (SAVE TO LIBRARY, OPEN).

### 3.1 Choisir

| Geste | Effet |
|---|---|
| Clic sur une vignette | La forme est choisie et s'affiche dans DRAW |
| Maj + clic | Bloc rectangulaire de formes |
| Clic sur un numéro de colonne (Maj : plusieurs) | La colonne, dans toutes les tables |
| Clic sur TABLE n (Maj : plusieurs) | La table entière |
| Clavier (grille active) | Flèches : forme voisine ; Maj + flèches : étendre ; Entrée : aller dans DRAW ; Suppr : DELETE |

### 3.2 Opérations (planche n° 2)

| Opération | Règle | Limites |
|---|---|---|
| Déplacer (glisser une vignette dans sa table) | La forme va là où on la lâche ; celles d'entre les deux se décalent d'une place ; les autres tables ne changent pas | — |
| Déplacer une colonne ou une table (glisser son numéro ou son nom) | Toute la colonne (ou la table) change de place ; les autres se décalent | — |
| Échanger (lâcher sur une forme d'une autre table) | Les deux formes échangent leur place : chaque table garde sa longueur | — |
| Copier sur (Alt + glisser) | La forme visée est remplacée par une copie ; l'original reste | — |
| COPY puis PASTE | Le bloc copié remplace les formes à partir de la forme choisie ; la banque garde sa taille (bloc coupé au bord) | — |
| INSERT | Ajoute, juste après, une copie de la ou des colonnes couvertes par la sélection, dans toutes les tables ; si des tables entières sont choisies : une copie de ces tables (contenu : question 3, §8) | 64 formes par table, 16 tables ; au-delà : refusé, avec la raison dans la bulle |
| DELETE | Retire la ou les colonnes couvertes par la sélection, dans toutes les tables ; ou les tables entières choisies | Il reste au moins une colonne et une table |

En pointant INSERT ou DELETE, les vignettes concernées sont entourées **avant** le clic (jaune pour INSERT, rouge pour
DELETE) : on voit qu'une colonne entière est touchée. Une banque à une seule table se comporte comme la liste des
formes de Serum.

Dans Reason, les raccourcis Cmd + C et Cmd + V peuvent être pris par Reason : les boutons COPY, PASTE et le clic droit
marchent toujours.

### 3.3 Brouillon et APPLY (proposé, question 2)

- Toutes les opérations et tous les dessins sont **instantanés à l'écran** et ne changent pas le son.
- **APPLY** fabrique la nouvelle banque **en arrière-plan** (le bouton affiche APPLYING…, l'interface reste utilisable),
  puis la rend active : **un seul pas d'UNDO** pour tous les changements. La banque s'appelle « nom * » (une seule
  étoile, jamais « * * »).
- **REVERT** abandonne le brouillon et revient à la banque active.
- Si la banque active change par un autre chemin (liste des banques, UNDO, preset, CREATE, IMPORT, OPEN), le brouillon
  repart de la nouvelle banque ; les bulles de ces commandes le signalent quand un brouillon attend.
- Le brouillon non appliqué ne survit pas à la fermeture de la fenêtre du plugin (la barre DRAFT le montre).

### 3.4 DRAW

- **PENCIL** : dessin à main levée ; Maj : ligne plate à la hauteur du premier clic (comme aujourd'hui, SERUM-FLAT).
  Le trait ne remplace **que** les points qu'il traverse : le reste de la forme garde tout son détail (corrige D-1).
- **LINE** : appuyer, tirer, lâcher : un segment droit.
- **GRID** : nombre de cases en largeur et en hauteur (Off, 4, 8, 16, 32, 64 × Off, 2, 4, 8, 16, 32), dessinées.
  **SNAP** : PENCIL dessine des marches posées sur la grille ; LINE s'accroche aux croisements.
- **SINE** (remplace par une sinusoïde), **CLEAR** (ligne plate, forme muette), **INVERT** (haut-bas), **REVERSE**
  (avant-arrière).
- Clavier : inchangé (64 positions, flèches, Maj, Suppr ; EC31-BANK), mais seule la portion touchée change.
- En gris : la forme telle qu'elle est dans la banque active. Chaque forme est jouée à plein niveau (sa crête est
  ramenée au maximum à la fabrication) : dessiner petit ne rend pas la forme plus douce.

### 3.5 Ce qui ne change pas

Moteur, 703 paramètres, format de l'état (la banque reste intégrée au projet et aux presets), fichiers de
bibliothèque, export WAV, sens de WT X et WT Y, liste des banques de SOUND DESIGN.

## 4. Sous-lots, dans l'ordre

| # | Contenu | Défauts | Maquette |
|---|---|---|---|
| R-1 | Brouillon, vignettes, sélection, opérations, APPLY en arrière-plan | D-3 | n° 1 et n° 2 |
| R-2 | DRAW sur la forme entière : PENCIL, LINE, GRID, SNAP, SINE, CLEAR, INVERT, REVERSE | D-1 | n° 1 |
| R-3 | Rangées banque, recettes, bibliothèque ; page sans jargon ; textes des bulles de BANK LAB (à valider) | D-4 | n° 1 |
| R-4 | Si la question 4 l'accepte : libérer les banques qui ne servent plus (`source/core/WtAssets`, une fonction) | D-2 | — |

La nouvelle page remplace l'ancienne quand tous les critères passent. Le lot se clôt par l'essai en main dans Reason.

## 5. Critères (seuils candidats, enregistrés à la validation, avant toute mesure)

| ID | Exigence | Mesure | Seuil |
|---|---|---|---|
| BL-GRID-01 | Autant de vignettes que de formes, dans l'ordre du moteur (rangée = table, colonne = place), numérotées à partir de 1 ; chaque vignette trace sa forme | Banc : 7 banques usine, 1 × 1, 64 × 16 | 100 % |
| BL-OPS-01 | Chaque opération donne la banque attendue (§3.2), limites comprises (64, 16, au moins 1) | Banc : comparaison exacte, échantillon par échantillon | 0 écart |
| BL-APPLY-01 | Avant APPLY : ni banque nouvelle, ni changement de son ; APPLY = un pas d'UNDO ; UNDO rend la banque d'avant à l'identique ; REDO ; REVERT | Banc | 0 écart |
| BL-EXACT-01 | Une forme qu'on n'a pas touchée reste identique, au bit près, après APPLY ; un trait de PENCIL ne change que les points traversés | Banc | 0 écart |
| BL-DRAW-01 | PENCIL, LINE, GRID, SNAP, SINE, CLEAR, INVERT, REVERSE donnent les formes attendues | Banc | 0 écart |
| BL-KEY-01 | Clavier de la grille (§3.1), ordre de tabulation, focus visible ; EC31-BANK et SERUM-FLAT passent toujours | Banc | 0 écart |
| BL-FLUID-01 | Jamais figé : une opération sur 64 × 16 tient sous 50 ms ; pendant APPLY d'une 64 × 16, l'interface ne s'arrête jamais plus de 50 ms | Banc (Linux), puis Mac | ≤ 50 ms (dépassement retenu s'il se reproduit, 3 mesures au plus : `R-CRITERIA-AMENDMENTS.csv`) |
| BL-MEM-01 | Les opérations avant APPLY ne créent aucune banque ; un APPLY en crée une au plus. Avec R-4 : après 20 APPLY sur une 16 × 4, au plus 2 des banques ainsi créées restent en mémoire (l'active et la précédente) | Banc | tel quel |
| BL-TXT-01 | Aucun nom interne sur la page (`factory:`, `user:`, SHA-256, copy-on-write, immutable, Kio, « file(s) ») ; formes et tables numérotées à partir de 1 | Banc | 0 |
| BL-FIT-01 | Page sans chevauchement à 1440 × 900 et 1920 × 1200 ; règle « Défilement » de R2-K en dessous | Banc | 0 |
| BL-COST-01 | Coût d'un dessin de la page à 64 × 16 (vignettes en cache) | Banc | ≤ 2 ms |
| RP-* | Bulles : chaque commande de BANK LAB en a une, dans les deux langues (textes validés) | Bancs R2-P étendus | 100 % |
| GC-01 | Campagne de performance | CI macOS | pas pire |
| Essai | Essai en main dans Reason | Propriétaire | son verdict |

## 6. Ce que le lot ne fait pas

- Pas d'écoute d'une forme seule, pas de morphing dessiné entre deux formes, pas de traitement spectral (filtres,
  harmoniques) : à proposer plus tard si l'essai le demande.
- Le nom et la disposition des autres outils d'ENGINEERING ne changent pas (étape 7).

## 7. Risques

| Risque | Parade |
|---|---|
| Grande banque : mémoire et temps | Brouillon (une banque par APPLY), fabrication en arrière-plan, vignettes en cache ; R-4 si accepté |
| Raccourcis pris par Reason | Boutons et clic droit toujours présents |
| Perte d'un brouillon non appliqué | Barre DRAFT toujours visible ; bulles des commandes qui changent la banque |

## 8. Décisions demandées au propriétaire

1. Les maquettes n° 1 et n° 2 conviennent-elles ?
2. Quand entend-on un changement ? **Après APPLY (Recommandé)** ou aussitôt, comme Serum (exige R-4 ; sur une
   banque 64 × 16, l'historique UNDO ne garderait que les 4 derniers pas).
3. Que met INSERT ? **Une copie (Recommandé)**, une sinusoïde ou un silence.
4. D-2 (mémoire jamais rendue, défaut existant) : lever le verrou de `source/` pour une fonction, **dans cette étape
   (Recommandé)**, plus tard, ou non.

Réponses du propriétaire, lues le 2026-12-05 à 7 h 55 (consignées aussi dans `R2-DECISION-REGISTER.md`) :

| # | Question | Réponse |
|---|---|---|
| 1 | Maquettes n° 1 et n° 2 | « Oui, on code ça (Recommandé) » |
| 2 | Quand entend-on un changement | « Après APPLY (Recommandé) » |
| 3 | Contenu d'INSERT | « Une copie (Recommandé) » |
| 4 | D-2, mémoire jamais rendue | « Corriger dans l'étape 6 (Recommandé) » : verrou de `source/` levé pour cette seule fonction ; `plugin/` reste verrouillé |

## 9. Phase de code (2026-12-05, matin)

Code fait derrière l'interrupteur `UiContext::bankLab`, **éteint dans le plugin** : l'ancienne page reste en service tant
que la mise en service n'est pas décidée (textes nouveaux et bulles à valider, essai dans Reason). Les bancs allument
l'interrupteur.

| Fichier | Contenu |
|---|---|
| `ui/BankDraft.h`, `ui/BankDraft.cpp` | Brouillon (logique pure) : déplacer, échanger, copier sur, colonnes, tables, COPY, PASTE, INSERT (copie), DELETE, limites, formes changées |
| `ui/BankLab.h`, `ui/BankLab.cpp` | Page : grille des vignettes (`ShapeGrid`, défilante au-delà de 16 × 4, vignettes en cache), DRAW (`WaveEditor`, nom gardé pour le relevé de couverture), sélecteur TOOL, barre DRAFT, APPLY, recettes, bibliothèque |
| `ui/EngineeringView.cpp` | BANK LAB : nouvelle page si l'interrupteur est allumé, ancienne sinon (ancien éditeur renommé `WaveEditor0`) |
| `source/core/WtAssets.h`, `.cpp` | R-4 : `UserBanks::release`, seule fonction ajoutée (verrou levé pour elle, question 4) |
| `tests/core/test_r2r.cpp`, `tests/wrapper/R2RTests.cpp` | BL-MEM-01a (cœur), BL-* (interface) ; `SBD_R2R_TESTS=1` : bancs seuls ; `SBD_R2R_CAPTURES=<dossier>` : captures |

Choix de réalisation (dans le cadre validé) :

- **APPLY** : jusqu'à 64 formes, la banque est fabriquée tout de suite (quelques dizaines de millisecondes au plus) ;
  au-delà, en arrière-plan, puis rendue active par la commande `setBank` du processeur (un pas d'Undo « banque »).
  CREATE, IMPORT et OPEN passent par le même chemin (IMPORT et OPEN toujours en arrière-plan : fichier). `plugin/`
  n'est pas touché.
- **R-4** : la page rend les banques qu'elle a fabriquées et qui ne servent plus. APPLY : l'active et la précédente
  restent (UNDO immédiat). CREATE, IMPORT, OPEN : les plus récentes restent tant qu'elles tiennent dans 64 Mio (on peut y
  revenir par la liste). Le moteur garde la banque qu'il quitte jusqu'au changement de banque suivant (échange sans
  verrou) : une banque laissée est rendue au plus tard un changement plus tard. Une banque rendue revient à l'identique
  par UNDO (l'état garde ses formes brutes).
- **DRAW** : 64 positions au clavier comme avant ; la souris dessine à la résolution de la forme (2048 points). Échelle
  d'affichage ±1, ou la crête de la forme quand une forme brute dépasse 1. GRID : Off, 4 × 2, 4 × 4, 8 × 4, 8 × 8,
  16 × 8 (par défaut), 16 × 16, 32 × 16, 32 × 32, 64 × 32 ; SNAP éteint par défaut.
- **Coût du dessin** : chaque commande de la page garde son rendu en image (fonction de JUCE) ; la grille et la zone de
  dessin sont opaques, la zone de dessin garde sa couche fixe (verre, grille, forme grise) en image.

Mesures sous Linux (conteneur, rendu logiciel), commit à venir ; la CI macOS refait tout :

| Critère | Résultat |
|---|---|
| BL-MEM-01a | PASS (cœur) |
| BL-OPS-01 | PASS : 35 vérifications |
| BL-GRID-01 | PASS : 10 banques, 1318 vignettes, 64 sur 64 tracent leur forme |
| BL-APPLY-01 | PASS : 14 vérifications |
| BL-EXACT-01 | PASS : 58 formes non touchées identiques au bit près ; trait : 0 point changé hors du trait |
| BL-DRAW-01 | PASS : 12 vérifications |
| BL-KEY-01 | PASS : 25 vérifications (dont les gestes d'EC31-BANK et de SERUM-FLAT sur DRAW) |
| BL-FLUID-01 | PASS : opération la plus lente 8,8 ms ; arrêt le plus long pendant APPLY 64 × 16 : 33 ms, pendant CREATE : 29 ms (seuil 50) |
| BL-COST-01 | PASS : 1,2 ms, médiane de 31 dessins (moyenne et plus long rapportés ; la médiane écarte les pauses du système) ; seuil 2 ; pour information, premier affichage sans cache : 4,5 ms |
| BL-MEM-01 | PASS : 2 banques gardées après 20 APPLY ; UNDO reconstruit 5 sur 5 |
| BL-TXT-01 | PASS : 116 textes, aucun nom interne |
| BL-FIT-01 | PASS : 1440 × 900, 1920 × 1200, 1180 × 760 (défilement) |
| Suite complète | interface : seul échec AUT-02, échec connu (`known_failures.txt`) ; cœur : mêmes 10 échecs propres au conteneur Linux qu'avant le lot (ST-02, ELP-01, D2-04, D2-04c, ZC-03, TA-15, R2-02, ZC-05, ZC-15, ZC-13), BL-MEM-01a en plus, PASS |

Captures (interrupteur allumé) : `captures/r2r-bank-lab-1440x900.png` (Metal Spectra, brouillon de trois changements),
`captures/r2r-bank-lab-64x16-1440x900.png` (grille défilante), `captures/r2r-bank-lab-1180x760.png`.

Reste avant la mise en service : CI macOS ; textes nouveaux qui ne figurent pas sur les maquettes et textes des bulles de
BANK LAB, à valider ; décision de mise en service ; essai en main dans Reason.

## 10. Textes et mise en service (2026-12-05, 8 h 54)

Réponses du propriétaire, lues à 8 h 54 (document « BANK LAB — textes à valider (R2-R) ») :

| Question | Réponse | Effet |
|---|---|---|
| 33 bulles de BANK LAB (français, anglais) | « Oui, tout valider (Recommandé) » | `R2P-TEXTES.csv`, page ENGINEERING / BANK LAB, validée ; `HelpTexts.inc` : 845 références |
| 5 lignes de gestes | « Oui, les ajouter (Recommandé) » | `R2P-LIGNES.csv` : `gest.bank_grid`, `gest.bank_header`, `gest.bank_draw`, `gest.slider`, `gest.text_field` ; `HelpLines.inc` : 47 lignes |
| 22 textes de la page hors maquettes | « Oui, tout valider (Recommandé) » | `R-NOUVEAUX-TEXTES.csv` : tous validés |
| Mise en service | « Oui, pour l'essai (Recommandé) » | Interrupteur `UiContext::bankLab` allumé dans le plugin, dès la CI macOS verte ; l'ancienne page n'est plus montrée |

Chaque commande de la page porte sa bulle (étiquettes `help::tag`, zones de la grille et du sélecteur TOOL) ; tant que
les bulles d'aide restent éteintes dans le plugin (R2-P, « Pas encore »), la phrase anglaise de la bulle sert
d'infobulle. L'ancienne page reste dans le code, derrière l'interrupteur, jusqu'à la fin de l'essai dans Reason (retour
en arrière immédiat si besoin) : ses libellés restent donc au relevé de la nomenclature (B204-APPLY) ; ils seront
déclarés retirés quand son code partira. Dénominateurs de couverture republiés (`R-COVERAGE-DENOMINATORS.csv` :
NEURAL CELL +12, SNAP ; ActionCell +120, 17 actions au lieu de 7 par contexte BANK LAB). Le banc EC31-BANK retrouve
APPLY et REVERT par leur identifiant stable et met la navigation au clavier en place avant de vérifier le cadre de focus
(règle du 2026-12-03, O-1k : cadre après une navigation au clavier seulement).

Conflit trouvé avant la mise en service (relevé de la suite complète, interrupteur allumé) : ENG-VS (R2-E) interdit
qu'un outil d'ENGINEERING défile en hauteur aux zooms 75 et 100 % ; la nouvelle page demande 640 à 780 px et défilait
dans 7 cas (fenêtres 960 × 640, 1180 × 760, 1280 × 700). Décision du propriétaire, lue le 2026-12-05 à 9 h 10 :
« BANK LAB défile en petite fenêtre (Recommandé) ». ENG-VS est amendé pour ce seul outil (`R-CRITERIA-AMENDMENTS.csv`) :
défilement relevé sous 1440 × 900, jamais à 1440 × 900 aux zooms 75 et 100 % ; les 9 autres outils gardent le critère.

# R2-M — Nouveau SOUND DESIGN (étape 3 du plan d'action de la recette du 2026-12-01)

Préparé le 2026-12-02 à partir de 22 h 50, sur l'ordre du propriétaire (« reprend le travail », puis « INC-22 puis SOUND
DESIGN (Recommandé) »). Statut : **maquettes n° 1 validées par le propriétaire le 2026-12-02 vers 23 h 12 (« OK, on code ça », case cochée) ; CROSS sur sa propre page (« Oui, page à part (Recommandé) ») ; étapes M-1 à M-5 faites et mise en service préparée
(M-6) le 2026-12-03 ; **mise en service le 2026-12-03 sur décision du propriétaire (13 h 19)** ; phase des LFO publiée par
le moteur (M-7, RM-LFO-01 PASS, son inchangé) ; essai en main dans Reason à faire.**
`plugin/` inchangé ; `source/` modifié pour la seule publication de la phase des LFO (M-7, verrou levé pour cela seul).

Périmètre (décisions du propriétaire, bilan R2-H) : INC-14 (pas d'onglets tant que la place suffit ; onglets seulement
si les commandes remplissent tout), INC-15 (SIGNAL FLOW cliquable : FLT, DST1, DST2 ouvrent le menu du type), INC-16 b
(éditeur d'enveloppe en vrai temps avec zoom, points déplaçables, courbe à la souris), INC-17 (aperçu de l'onde des LFO
sur la phase réelle publiée, éditeur Custom toujours visible). Contrainte décidée le 2026-12-02 (« Dans chaque étape ») :
la nouvelle page ne doit pas aggraver les lenteurs mesurées (ENG-2, GS-05, GS-06).

Méthode : maquettes dessinées hors du plugin à l'échelle 1440 × 900 (scripts Python, dossier `maquettes/`), validées
par le propriétaire avant tout code ; critères RM-* enregistrés avant mesure.

## Maquettes et réponses

| Date | Maquette | Réponse du propriétaire |
|---|---|---|
| 2026-12-02, 23 h | [MODULATION n° 1](maquettes/sd-modulation-1-1440x900.png) : sous-onglets AMP / WT / FM / AUX1 / AUX2 et LFO1 à LFO4 supprimés ; les cinq enveloppes en rangées (éditeur en vrai temps 250 × 84 + 7 boutons + 4 sélecteurs) ; les quatre LFO en rangées (aperçu sur la phase réelle, Custom par glisser) ; RANDOM · CHAOS · FOLLOW sur une rangée ; place laissée à l'accès MATRIX (étape 4) | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [ENGINES n° 1](maquettes/sd-engines-1-1440x900.png) : WAVETABLE (29 commandes en sept sections) et FM / PM (quatre opérateurs côte à côte, 18 commandes chacun, matrice 4 × 4, réglages communs) sans sous-onglets ; place libre sous les opérateurs pour le réseau modifiable (étape 4) | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [CROSS n° 1](maquettes/sd-cross-1-1440x900.png) : le CROSS (52 commandes) passe sur sa propre page ; tableau « source → destination » (OP1 à OP4 et BUS vers WT, FREQ, X, Y, Z, LEVEL, CHAR) ; direct, WT → opérateurs, bus et CROSS AUDIO à gauche | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [PROCESS n° 1](maquettes/sd-process-1-1440x900.png) : SIGNAL FLOW cliquable (menu du type ouvert sur DST1 de la chaîne WT) ; chaque module montre les réglages de son type actif | « OK, on code ça » (2026-12-02, 23 h 12) |

Lecture de la règle INC-14 retenue pour ces maquettes, à juger par le propriétaire : ENGINES (WAVETABLE + FM + CROSS =
171 commandes) ne tient pas sur une page avec des boutons lisibles ; plutôt que des sous-onglets dans chaque cadre, le
CROSS devient une quatrième page de SOUND DESIGN (ENGINES, CROSS, PROCESS, MODULATION). Les valeurs affichées sur les
maquettes sont des exemples.

## Plan de réalisation (écrit le 2026-12-03 à 9 h 30, avant tout code)

Même méthode que R2-K : nouvelle vue construite **à côté** de l'actuelle (`ui/SoundDesignV2.cpp`), essayée par les
captures et les tests, puis mise en service en une ligne ; l'ancienne vue reste compilée jusqu'à l'essai en main.
`source/` et `plugin/` non touchés par ce lot.

| Étape | Contenu | Captures |
|---|---|---|
| M-1 | Ossature : quatre pages (ENGINES, CROSS, PROCESS, MODULATION), plaques aux tailles des maquettes, toutes les commandes en NEXUS Micro et sélecteurs compacts (MicroChoice), sans sous-onglets ; défilement sous 1440 × 818 (règle « Défilement » de R2-K) | Les quatre pages à 1440 × 900 |
| M-2 | MODULATION : éditeur d'enveloppe en vrai temps par rangée (axe en ms / s, zoom, points déplaçables, courbe à la souris dans les limites des réglages existants : LIN / EXP) ; aperçu des LFO sur la phase réelle publiée ; éditeur Custom toujours visible | Rangées, éditeur en cours de geste |
| M-3 | PROCESS : SIGNAL FLOW cliquable (FLT, DST1, DST2 ouvrent le menu du type, même commande que le sélecteur) ; chaque module ne montre que les réglages de son type actif | Menu ouvert, types variés |
| M-4 | ENGINES et CROSS : tableau « source → destination » du CROSS, opérateurs côte à côte, matrice 4 × 4 | Les deux pages |
| M-5 | Tests : migration des bancs qui visent l'ancien SOUND DESIGN (R2-D, R2-I colonnes, R2-E, gestes, B2-05, R2-G), retrait déclaré des critères de l'ancienne disposition avec remplaçant ; nomenclature des nouveaux textes (validation du propriétaire) ; coût de dessin (RM-COST) | — |
| M-6 | Mise en service, recette macOS (GC-01), essai en main dans Reason | Pages en service |

Critères enregistrés avant mesure :

- **RM-LAY-01** à 1440 × 900 et 1920 × 1200, Inspector fermé : chaque page tient sans défilement, aucune plaque hors de la
  vue, aucun chevauchement, aucune commande coupée ; **RM-LAY-02** à 1180 × 760 et 960 × 640 : toutes les commandes
  atteignables par défilement, sans chevauchement.
- **RM-CTL-01** chaque paramètre affiché par l'ancien SOUND DESIGN l'est aussi par le nouveau (aucun réglage perdu),
  avec le même identifiant d'hôte, le même geste, la même valeur et le même Undo.
- **RM-TAB-01** (INC-14) aucun sous-onglet dans une page dont les commandes tiennent ; **RM-FLOW-01** (INC-15) un clic sur
  FLT, DST1 ou DST2 du SIGNAL FLOW ouvre la liste du type du module visé et le choix agit comme le sélecteur ;
  **RM-ENV-01** (INC-16 b) l'éditeur d'enveloppe montre le temps réel (graduations en ms / s exactes à ±1 px) et un
  point déplacé change le bon paramètre d'une valeur cohérente avec la position ; **RM-LFO-01** (INC-17) l'aperçu suit la
  phase publiée par le moteur et l'éditeur Custom reste visible pour chaque LFO.
- **RM-COST-01** aucun repeint à l'arrêt hors écrans animés ; coût de dessin publié pour chaque page.

## Étape M-1 : ossature (2026-12-03, matin)

Réalisée sous Linux ; la vue n'est pas en service (le plugin monte toujours l'ancien SOUND DESIGN).

- `ui/SoundDesignV2.cpp` : quatre pages ENGINES, CROSS, PROCESS, MODULATION, sans sous-onglets ; plaques aux tailles des
  maquettes à 1440 × 900 ; commandes en NEXUS Micro (arc vif, dessus rouge des boutons inutilisés comme en PERFORMANCE)
  et sélecteurs compacts ; défilement sous 1440 × 818 (règle de R2-K).
- `ui/MicroChoice.h` : le sélecteur compact de R2-K sort de `ui/PerformanceV2.cpp` (fichier partagé, sans changement de
  rendu) et accepte aussi un interrupteur du registre (OFF / ON).
- `MainEditor::useSoundDesignV2()` monte la nouvelle vue pour les captures et les tests ; le plugin ne l'appelle pas.
- `tests/wrapper/R2MTests.cpp` : captures du lot (`SBD_R2M_CAPTURES=<dossier>`), aucune mesure de critère à ce stade.

Captures (dossier [m1/](m1/)) : les quatre pages à 1440 × 900 et 1920 × 1200, ENGINES à 1180 × 760 (défilement),
PROCESS au pire cas de hauteur ([r2m-process-pire-cas-1440x900.png](m1/r2m-process-pire-cas-1440x900.png) : F4 Modal,
Y1 et D2 dans les trois chaînes ; tout tient, rien n'est coupé).

Écarts aux maquettes, à juger par le propriétaire :

| Page | Écart | Raison |
|---|---|---|
| Toutes | Intitulés de section en anglais (« Position and level », « Matrix (source → destination) », « before Cross Audio »…) au lieu du français des maquettes | Règle de langue de l'interface (audit M1-APPLY de la nomenclature : aucun texte français affiché hors nomenclature) ; les sérigraphies des boutons sont celles des maquettes |
| PROCESS | OUTPUT SAFETY (LIMITER, CEILING) sort de la chaîne GLOBAL et passe dans une colonne étroite juste après elle (modifié en M-6 : d'abord placé à côté du SIGNAL FLOW, ce qui contredisait WS-S03) ; les chaînes montrent six réglages par rangée au lieu de sept à 1440 px | Le filtre F4 Modal porte 16 réglages (trois rangées) : une chaîne F4 + Y1 + D2 remplit déjà toute la hauteur à 1440 × 900 ; la maquette montrait F4 avec 11 réglages (erreur de ma part dans la maquette) |
| PROCESS | EXCITE et CAPTURE gardés, sous OUTPUT SAFETY dans la même colonne (modifié en M-6) | Absents de la maquette, présents dans le SOUND DESIGN en service (aucune action perdue) |
| PROCESS | ARM est la cellule d'armement du registre (ARM · OFF) | Même commande que dans le SOUND DESIGN en service |
| ENGINES | La place libre sous les opérateurs montre le réseau FM / CROSS actuel (lecture seule) | En attendant le réseau modifiable sur place (étape 4, INC-05) |
| CROSS, MODULATION | Places « libre » laissées vides | Réservées aux étapes suivantes |
| MODULATION | Éditeurs d'enveloppe et de LFO actuels | Remplacés à l'étape M-2 (INC-16 b, INC-17) |
| PROCESS | SIGNAL FLOW pas encore cliquable | Étape M-3 (INC-15) |

Inventaire préliminaire (le critère RM-CTL-01 sera mesuré à l'étape M-5) : l'ancien SOUND DESIGN lie 239 paramètres en
parcourant tous ses onglets et sous-contextes (état par défaut), le nouveau 265 ; aucun paramètre de l'ancien n'est
absent du nouveau. Les 26 ajoutés sont des réglages que l'ancien ne montrait que dans leur contexte (DIV des LFO, phase
et source de synchro de la WT, profondeur, courbe et forme des transformations ZA / ZB, FIXED, WT X et WT Y des
opérateurs, AM DIR, CEILING) ; le nouveau les montre toujours. Les réglages des modules de PROCESS viennent des mêmes
fonctions de liste que l'ancien (`filterParamsFor`, `destructionParamsFor`). Détail : [m1/r2m-inventaire.txt](m1/r2m-inventaire.txt).

Vérifications : compilation du plugin, des tests et du Component Lab ; contrôle clang des fichiers C++ changés (0
erreur, 0 avertissement) ; suite du wrapper complète et barrière **PASS** (282 critères, AUT-02 seul échec connu).
`source/` et `plugin/` inchangés.

## Étape M-2 : MODULATION (2026-12-03, matin)

- **Enveloppes en vrai temps** (INC-16 b, `ui/ModEditors.cpp`, `TimeEnvelopeEditor`) : le tracé est celui du moteur
  (la classe `Envelope` du cœur, simulée sur la fenêtre affichée, Linear, Exponential et boucle compris) ; axe des temps
  en ms / s, ou en valeurs de note quand l'enveloppe est synchronisée au tempo (1/4 = une noire) ; zoom à la molette,
  double-clic = cadrage automatique ; les cinq points se tirent (délai, attaque, maintien, décroissance avec le sustain,
  relâchement), un geste hôte par point ; un segment tiré vers le haut ou le bas choisit Linear ou Exponential (réglage
  CURVE existant, en attendant les courbures par segment de MM-3).
  À savoir pour la lecture : en Linear, DECAY et RELEASE sont des temps de parcours pleine échelle (règle du moteur) ;
  la décroissance de 1 au sustain dure donc (1 - S) x DECAY, et le relâchement S x RELEASE : c'est ce que montre l'axe.
- **LFO** (INC-17, `LfoScreen`) : aperçu de l'onde de chaque LFO (mêmes formules que le moteur ; formes aléatoires
  montrées en illustration) ; l'éditeur Custom est toujours disponible : tirer l'onde d'une autre forme la convertit en
  Custom (points approchant la forme, le point le plus proche suit la souris) ; en Custom, les points se tirent comme
  avant (grille, Alt, menu, clavier : éditeur de R2-E, verre simple).
- **Repère de phase des LFO : en attente.** Le moteur ne publie pas la phase des LFO (la télémétrie publie leur valeur,
  pas leur phase). Le repère est prêt côté interface ; il faut une publication en lecture seule dans le moteur (son
  inchangé), donc une levée du verrou de `source/` : **décision du propriétaire à demander**.

Mesures (sous Linux) :

| Critère | Résultat |
|---|---|
| **RM-ENV-01** | **PASS** : 65 graduations contrôlées, toutes à leur temps exact (0,00 px ≤ 1) et libellées de ce temps ; instants dessinés = instants du moteur à 48 kHz (crête d'attaque, fin de décroissance, fin du relâchement ; Linear et Exponential), pire écart 0,58 ms (seuil de -60 dB de l'Exponential) ; 50 points tirés sur les cinq enveloppes (Linear et Exponential) : chacun change son paramètre et lui seul (sustain en plus pour la décroissance), se redessine sous la souris (0,00 px ≤ 1), en un geste hôte ; segments tirés : attaque vers le haut = Exponential, décroissance vers le haut = Linear |
| RM-LFO-01 | **Partie interface mesurée, sans résultat** (le critère exige la phase publiée par le moteur) : formes 0 à 4 de l'aperçu = moteur (écart 0) ; éditeur Custom visible si et seulement si Custom (16 / 16) ; sinus tiré → Custom à 8 points, point sous la souris (0,00 px) ; repère placé à la phase fournie (±1 px) |

Captures : [m2/](m2/) (page à 1440 × 900 et 1920 × 1200 ; états : AMP en Exponential, WT synchronisée, AUX1 en boucle,
LFO en triangle, carré et aléatoire lissé). Suite du wrapper et barrière **PASS** (283 critères, AUT-02 seul échec
connu) ; contrôle clang 0 erreur, 0 avertissement. `source/` et `plugin/` inchangés.

## Étape M-3 : PROCESS (2026-12-03, matin)

- **SIGNAL FLOW cliquable** (INC-15) : un clic sur FLT, DST1 ou DST2 d'une des trois chaînes ouvre la liste du type de
  ce module, sous le bloc cliqué ; le choix passe par le sélecteur du module (même commande, un geste hôte). Les blocs
  savent quel module ils montrent (place réelle : le filtre global avant ou après les destructions). Le SOUND DESIGN en
  service n'en est pas changé (sans rappel, le clic ne fait rien, comme avant).
- Chaque module ne montre que les réglages de son type actif (fait dès M-1, mêmes fonctions de liste que l'ancien).

| Critère | Résultat |
|---|---|
| **RM-FLOW-01** | **PASS** : 18 clics (9 étages, filtre global Pre puis Post) ; chaque clic ouvre une liste, celle du sélecteur du module visé et d'aucun autre ; le choix change le type du module en un geste hôte complet ; les réglages du type choisi s'affichent |

Fichiers touchés hors de la nouvelle vue (sans effet sur l'interface en service) : `ui/r2/R2Flow` (identifiant d'étage sur
les blocs), `ui/FlowPanel` (clic optionnel), `ui/Components` (la liste du sélecteur s'ouvre aussi sous une autre zone).
Suite du wrapper et barrière **PASS** (284 critères, AUT-02 seul échec connu) ; contrôle clang 0 erreur, 0 avertissement.

## Étape M-4 : ENGINES et CROSS

Faite dans l'ossature (M-1) : tableau « source → destination » du CROSS (OP1 à OP4 et BUS vers WT, FREQ, X, Y, Z, LEVEL,
CHAR), quatre opérateurs côte à côte (18 réglages chacun), matrice 4 × 4. Rien d'autre à faire à cette étape ; le réseau
modifiable sur place reste à l'étape 4 du plan d'action (INC-05).

## Étape M-5 : mesures (2026-12-03, fin de matinée)

Critères enregistrés avant mesure (plan du 2026-12-03, 9 h 30), mesurés sur la nouvelle vue (pas encore en service) :

| Critère | Résultat |
|---|---|
| **RM-LAY-01** | **PASS** : 10 cas (4 pages à 1440 × 900 et 1920 × 1200, PROCESS aussi au pire cas F4 + Y1 + D2 dans les trois chaînes) ; aucune page qui défile, aucun chevauchement, aucune commande coupée, aucune plaque hors de la vue |
| **RM-LAY-02** | **PASS** : 8 cas (4 pages à 1180 × 760 et 960 × 640) : la vue défile, aucun chevauchement, toute commande dans la vue (atteignable) ; **remesuré en M-6** sur la disposition en pile (voir plus bas) |
| **RM-TAB-01** | **PASS** : 4 pages, aucun sous-onglet, une seule rangée d'onglets (celle des pages) ; pages tenues sans défilement (RM-LAY-01) |
| **RM-CTL-01** | **PASS** : l'ancien SOUND DESIGN (tous onglets et sous-contextes) lie 239 paramètres, tous présents dans le nouveau (265) ; tous les réglages des domaines du SOUND DESIGN sont montrés ; 69 états de type des 9 modules : tous les réglages de chaque type montrés ; 265 commandes : un geste hôte chacune, même valeur, Undo qui rend la valeur |
| **RM-COST-01** | **PASS** : aucun repeint de la vue au repos (60 rafraîchissements, chaque page) ; coût de dessin publié (page entière 1424 × 780, médiane sous Linux) : ENGINES 7,6 ms, CROSS 4,9 ms, PROCESS 2,3 ms, MODULATION 6,6 ms (`m5-page-cost.csv` de la CI) |
| **RM-ENV-01** | **PASS** (M-2) |
| **RM-FLOW-01** | **PASS** (M-3) |
| RM-LFO-01 | Partie interface mesurée (M-2) ; phase publiée par le moteur : **décision du propriétaire à demander** |

Restent pour la mise en service (M-6) : **décisions du propriétaire** (écarts aux maquettes ci-dessus, liste des nouveaux
textes [M-NOUVEAUX-TEXTES.csv](M-NOUVEAUX-TEXTES.csv), publication de la phase des LFO), puis bascule en une ligne,
retrait déclaré des critères de l'ancienne disposition avec remplaçant (bancs R2-D, R2-I colonnes, R2-E, gestes, B2-05,
R2-G qui visent l'ancien SOUND DESIGN), recette macOS (GC-01) et essai en main dans Reason.

Suite du wrapper et barrière **PASS** (289 critères, AUT-02 seul échec connu).

## Étape M-6 : préparation de la mise en service (2026-12-03, fin de matinée)

La vue reste hors service dans ce qui est envoyé : la mise en service attend les décisions du propriétaire ci-dessous.
Les mesures « nouvelle vue en service » viennent d'une bascule d'essai locale (une ligne du constructeur de l'éditeur),
jamais envoyée.

### Erreurs de méthode, déclarées

1. **Règle de défilement du plan (M-1).** Le plan disait « défilement sous 1440 × 818 (règle « Défilement » de R2-K) ».
   Cela contredisait la décision du propriétaire du 2026-11-29 (R2-D) : « Tout tenir en largeur… défilement vertical
   seul admis (WS-S08 devient une exigence du lot) ». Corrigé : sous la largeur des maquettes (page de 1424 px, vue de
   1440 px), les plaques s'empilent et la page ne défile qu'en hauteur ([captures en pile](m6/)).
2. **OUTPUT SAFETY à côté du SIGNAL FLOW (M-1).** Cela contredisait WS-S03 (« GLOBAL CHAIN après, puis OUTPUT
   SAFETY »). Corrigé : OUTPUT SAFETY est dans une colonne étroite juste après GLOBAL CHAIN, avec EXCITE et CAPTURE ; le
   SIGNAL FLOW reprend toute la largeur, comme sur la maquette. Les chaînes passent de sept à six réglages par rangée à
   1440 px ; le pire cas reste à sept rangées et tient ([pire cas](m6/r2m-process-pire-cas-1440x900.png)).
3. **Banc de RM-LAY-02 (M-5).** Il exigeait un défilement même quand la page tient, ce que le critère ne demande pas.
   Corrigé : une vue plus grande que sa fenêtre doit défiler. Ajouté au banc : aucun défilement en largeur (R2-D), et
   PROCESS après un changement de type pendant l'affichage.
4. **Ordre Z absent de M-1.** Le banc TEL-CD l'a vu : l'afficheur de l'ordre effectif des transformations Z manquait.
   Il est ajouté sous les opérateurs (ENGINES) ; il est vérifié par TEL-CD et WS-S03.
5. RM-LFO-01 demande la phase des LFO publiée par le moteur, qui n'existe pas (déclaré en M-2).

### Défauts trouvés par les bancs, corrigés (nouvelle vue)

| Banc | Défaut | Correction |
|---|---|---|
| RM-LAY-02 (ajout) | En pile, un changement de type dans PROCESS (liste, SIGNAL FLOW ou automation) appliquait la disposition pleine largeur : 93 commandes hors de la vue | Remise en pile et nouvelle hauteur de la vue, sans navigation (`UiContext::relayout`) |
| WS-S01 | Cette remise en page ramenait la page en haut | Chaque espace garde sa position de défilement |
| SD-TYPE-K | Avec les chaînes plus étroites, le sélecteur de type changeait de largeur selon que le type a une cellule ARM | Place d'ARM toujours réservée |
| RI-ENV-01 | Éditeur d'enveloppe synchronisé, temps très courts : fenêtre de 0,1 noire, sans aucune graduation | Fenêtre minimale d'une double croche (0,25 noire) ; tracé et étiquettes écartés de 2 px (un point survolé ne touche ni la bande d'en-tête ni les étiquettes) |

### Critères généraux remesurés sur la nouvelle vue

Les critères de R2-D et R2-I qui ne dépendent pas des colonnes sont mesurés sur la nouvelle vue avec leur texte
enregistré. Chaque banc garde sa mesure d'origine tant que l'ancienne vue est en service.

| Critère | Nouvelle vue en service (essai local) |
|---|---|
| WS-S01 | **PASS** : 7 cas (4 pages pleine largeur ; PROCESS et MODULATION en pile, défilés à mi-course), 719 vérifications, 698 automations de l'hôte, Undo et Redo : contexte (espace, page, rangée des pages, défilement) jamais changé sans action ; contre-épreuve (clic sur la rangée des pages) |
| WS-S03 | **PASS** : WT CHAIN, FM CHAIN (before Cross Audio), GLOBAL CHAIN (after Cross Audio), puis OUTPUT SAFETY, à 1440 × 900 et en pile ; modules dans l'ordre réel, filtre en Pre puis en Post ; texte du flux ; ordre Z affiché (25 vérifications) |
| WS-S05 | **PASS** : 265 commandes ; mêmes composants et mêmes parents après les quatre pages et pleine largeur → pile → pleine largeur |
| WS-S07 | **PASS** : aucune vue plus large que sa fenêtre au nominal ; aucune zone interne qui défile en largeur |
| WS-S08 | **PASS** : 24 configurations (4 fenêtres × Inspector × zooms 75, 100, 150 %), 96 cas : aucun défilement en largeur |
| SD-FOCUS | **PASS** sur ses clauses générales (8 commandes, dispatch réel) : rien ne bouge pendant un glisser ni juste après ; double-clic = valeur par défaut ; clauses de colonne sans objet (voir le retrait) |
| SD-RESIZE | **PASS** : passage pleine largeur → pile pendant un glisser : 1 début, 1 fin, 1 Undo |
| SD-SOLO-NAV (WS-S09) | **PASS** : quatre pages atteintes au clic et au clavier (960 × 640 et 1440 × 900) ; aller-retour sans perte ; nom accessible. WT et FM ensemble sur ENGINES ; CROSS sur sa propre page (décision du propriétaire du 2026-12-02) |
| RI-ENV-01 | **PASS** : 15 éditeurs (182, 244 et 360 px), 2910 cas (minima, maxima, Sustain 0 / 0,5 / 1, défauts ; synchronisé ou non) : étiquettes et points sans chevauchement ni débordement, corps 9,5 px |
| SD-TYPE-K | **PASS** : 9 commandes qui recomposent leur module : aucune ne bouge, ni ne perd le focus |
| RM-LAY-01, RM-LAY-02 | **PASS** (10 cas chacun ; RM-LAY-02 avec le changement de type pendant l'affichage) |

### Bilan

- **Ancienne vue en service (ce qui est envoyé)** : suite du wrapper et barrière **PASS** (289 critères, AUT-02 seul
  échec connu) ; contrôle clang 0 erreur (seuls avertissements : l'obsolescence connue de `createEditorIfNeeded`).
- **Nouvelle vue en service (essai local)** : 289 critères, 21 en échec :
  - AUT-02, échec connu ;
  - 14 critères de l'ancienne disposition en colonnes, à retirer au basculement avec leurs remplaçants :
    [M-RETIRED-CRITERIA.csv](M-RETIRED-CRITERIA.csv) ;
  - 6 critères qui attendent une décision du propriétaire, listés ci-dessous.

### Nomenclature préparée pour le basculement (après midi)

- La nouvelle vue demande ses titres validés à la nomenclature (onglets ENGINES, PROCESS, MODULATION ; WT CHAIN,
  FM CHAIN, GLOBAL CHAIN ; FILTER ; OUTPUT SAFETY ; ENVELOPES ; RANDOM · CHAOS · FOLLOW ; CROSS AUDIO), comme
  l'ancienne : ils comptent désormais comme appliqués.
- Un interrupteur montré en sélecteur compact n'annonce plus d'options (OFF / ON sont des états, comme sur une NEURAL
  CELL) : P1-APPLY ne relève plus de nombre d'options modifié.
- Listes en projet, à valider avec les nouveaux textes, puis appliquées au basculement comme pour R2-K :
  [M-LABEL-ADDITIONS.csv](M-LABEL-ADDITIONS.csv) (630 occurrences de la nouvelle vue : 467 NEXUS Micro, 163 sélecteurs
  compacts, dont 89 de priorité P1) et [M-RETIRED-OCCURRENCES.csv](M-RETIRED-OCCURRENCES.csv) (670 occurrences de
  l'ancienne vue : 488 NEXUS S, 131 SYNAPTIC, 41 NEURAL, 10 titres de sous-onglets). Les dénominateurs de COV-R1 seront
  republiés à la même occasion.

### Décisions du propriétaire (2026-12-03, cases cochées entre 13 h 18 et 13 h 20)

| Sujet | Critère | Question posée | Réponse |
|---|---|---|---|
| OUTPUT SAFETY | WS-S03 | Garder la colonne juste après GLOBAL CHAIN ? | **« Oui, garder (Recommandé) »** |
| Écarts aux maquettes | — | Titres en anglais, ordre Z sous les opérateurs, cadres empilés sous 1440 px ? | **« Oui, valider (Recommandé) »** |
| Libellés | P1-APPLY, B204-APPLY, UI04-CLIP | Valider les 630 libellés, avec LOG et « −6.0 dB/oct » ? | **« Oui, tout valider (Recommandé) »** |
| Types Z | Z-NAMES | Garder le petit sélecteur (nom sur deux lignes) au lieu des listes de 180 px (DB2-13) ? | **« Oui, petit sélecteur (Recommandé) »** |
| SIGNAL FLOW | RG-FLOW (a) | Remplacer les largeurs de G-02 par « toute la largeur de la page » ? | **« Oui, remplacer (Recommandé) »** |
| Réglages ON / OFF | — | Petit sélecteur OFF / ON, cellules NEURAL pour ARM seulement ? | **« Oui, garder (Recommandé) »** |
| Phase des LFO | RM-LFO-01 | Lever le verrou de `source/` pour la publication de la phase seule ? | **« Oui, pour ça seul (Recommandé) »** |
| Mise en service | — | Mettre le nouveau SOUND DESIGN en service, 14 critères retirés ? | **« Oui, mettre en service (Recommandé) »** |

### Mise en service (2026-12-03, après les réponses)

- Le constructeur de l'éditeur monte la nouvelle vue ; l'ancienne reste compilée (`useSoundDesignV1()`, utilisée par
  RM-CTL-01) jusqu'à l'essai en main.
- Les 14 critères de l'ancienne disposition sont retirés de l'inventaire ([M-RETIRED-CRITERIA.csv](M-RETIRED-CRITERIA.csv)).
- Les libellés sont validés et ajoutés à la table ([M-LABEL-ADDITIONS.csv](M-LABEL-ADDITIONS.csv), 630 occurrences ;
  [M-AMENDMENTS.csv](M-AMENDMENTS.csv), LOG). Les 670 occurrences de l'ancienne vue sont retirées
  ([M-RETIRED-OCCURRENCES.csv](M-RETIRED-OCCURRENCES.csv)).
- COV-R1 : dénominateurs republiés ([M-COVERAGE-DENOMINATORS.csv](M-COVERAGE-DENOMINATORS.csv), 216 contextes au
  lieu de 312).
- Clauses remplacées par décision du propriétaire :
  - RG-FLOW (a) : le SIGNAL FLOW occupe toute la largeur de la page PROCESS, au lieu des largeurs de G-02 ;
  - Z-NAMES : sélecteur compact au lieu des listes de 180 px de DB2-13 (noms complets, deux lignes au plus, sans
    troncature) ;
  - WS-S09 : WT et FM restent ensemble sur ENGINES ; CROSS est sur sa propre page (décision du 2026-12-02).
- Format de valeur ajouté : les dB/oct ont une décimale et le vrai signe moins.
- Hors du lot, sur décision du même moment : R2-02R est retiré de `tests/known_failures.txt`. Il passe depuis MM-1.
- Phase des LFO : sous-lot suivant, avec le verrou levé pour cette publication seulement.

### Recette macOS de la mise en service (commit `79f04322`)

- **Erreur de méthode, déclarée** : le code de mesure des 14 critères retirés est resté dans les sources, en branches
  mortes. Le contrôle INV-01 de la CI (tout identifiant de résultat écrit dans les sources figure dans l'inventaire) a
  donc échoué (run 47107598474) : compilation, tests et paquets macOS annulés. **C'est la même erreur qu'en R2-K** (K-7,
  commit `6f76b55`), déjà déclarée alors : la leçon n'avait pas été appliquée. Corrigé : le code des 14 critères est
  retiré des sources (une ligne RETIRE par critère, code dans l'historique git) ; INV-01 est désormais contrôlé sous
  Linux avant chaque envoi. Sans effet sur ce qui est mesuré.
- Preuves macOS du wrapper (run 122, même commit) : **barrière PASS**. Campagne GC-01 à 5 alternances (VM de la CI,
  comparative, non certifiante), lue : aucune série en dépassement reproductible au GS-01 ; ENG-2 (rapports 1,37 à
  1,68), GS-05 (surcoût de l'éditeur, rapport 1,37) et GS-06 (non concluant, 1,44 au pire) restent dans leurs plages
  des runs 115 à 121. **Point à surveiller** : la page ENGINES (série SD-0) se dessine plus lentement que l'ancienne
  page ENGINES à 75 % (médiane 42 ms contre 27 ms, rapport 1,56, non concluant à cause de la dispersion) et à 100 %
  (1,22) ; égale à 150 % (0,98). PROCESS (SD-2) est plus rapide (0,60 à 0,73). Les séries SD-1 à SD-3 ne comparent
  plus les mêmes pages (CROSS est une page de plus).

## Étape M-7 : phase des LFO publiée par le moteur (sous-lot, 2026-12-03 après-midi)

Verrou de `source/` levé pour cette publication seulement (décision du propriétaire, 13 h 19 : « Oui, pour ça seul
(Recommandé) »). Le son ne doit pas changer : le moteur écrit une valeur de plus en télémétrie, rien d'autre.

### Mesure de RM-LFO-01, enregistrée le 2026-12-03 à 13 h 46, avant tout code et toute mesure

Texte du critère inchangé (enregistré le 2026-12-03 à 9 h 30) : « l'aperçu suit la phase publiée par le moteur et
l'éditeur Custom reste visible pour chaque LFO ». Résultat **PASS** si toutes les clauses passent.

- **(a) Formes** : formes 0 à 4 de l'aperçu = formules du moteur (`Lfo` du cœur), écart ≤ 1e-9 (déjà mesuré en M-2).
- **(b) Éditeur Custom** : visible si et seulement si la forme est Custom, pour chaque LFO (16 cas sur 16, M-2).
- **(c) Conversion** : un sinus tiré devient Custom à 8 points, le point tiré sous la souris à 1 px près (M-2).
- **(d) Publication** : en fin de bloc, le moteur publie pour chaque LFO la phase de lecture du dernier échantillon
  calculé (phase + PHASE effective, ramenée dans [0, 1)). Banc : processeur réel, 48 kHz, blocs de 256 :
  - (d1) **cohérence** : la forme évaluée à la phase publiée redonne la valeur publiée du LFO (T-09) à 1e-6 près, à
    chaque bloc mesuré (formes 0 à 4 et Custom, 4 LFO, en libre puis en synchronisé) ;
  - (d2) **libre** : d'un bloc au suivant, la phase publiée avance de n × f / Fs moteur (modulo 1) à 1e-9 près
    (4 vitesses, 4 valeurs de PHASE) ;
  - (d3) **synchronisé, transport en lecture** : phase publiée = (position du transport au dernier échantillon moteur
    du bloc / durée de la division + PHASE), modulo 1, à 1e-9 près (2 tempos, 4 divisions).
- **(e) Repère dans la vue en service** (SOUND DESIGN › MODULATION) : après chaque bloc et un rafraîchissement de
  l'éditeur, le repère de chaque LFO est à la phase publiée à 1 px près (mêmes conditions que (d)) ; aucun repère tant
  qu'aucun bloc n'est publié ; après 1 s sans bloc, le repère reste à la dernière phase publiée (c'est l'état réel du
  moteur : règle des états de B2-06, comme les valeurs des sources T-09).
- **(f) Son inchangé** (mesure du sous-lot, hors CI) : rendus identiques bit à bit avant et après la publication, sur
  12 configurations où les quatre LFO modulent le son (8 formes, libre et synchronisé, RETRIG, PHASE) ; suite du cœur :
  mêmes résultats, critère par critère.

### Réalisation (2026-12-03, de 13 h 47 à 14 h 15)

- `source/`, trois fichiers : `dsp/ModSources.h` (le LFO garde la phase de lecture de son dernier échantillon : une
  affectation, aucun calcul du son ne change), `engine/Telemetry.h` (champ `lfoPhase[4]`), `engine/Engine.cpp`
  (écriture en fin de bloc, avec les autres valeurs publiées). `plugin/` inchangé.
- Interface : chaque aperçu de LFO de SOUND DESIGN › MODULATION lit cette phase ; aucun repère avant le premier bloc
  publié. Un repère qui bouge ne repeint que deux bandes de 5 px (ancienne et nouvelle position), pas tout l'aperçu.
- Télémétrie : T-10 (phase des LFO) passe de la classe C à la classe A dans le catalogue
  ([R2-TELEMETRY-FEASIBILITY.md](../R2-TELEMETRY-FEASIBILITY.md)) ; inventaire de B2-06 : une lecture de plus.

### Mesures (Linux)

| Critère | Résultat |
|---|---|
| **RM-LFO-01** | **PASS** : (a) écart 0 ; (b) 0 erreur sur 16 ; (c) point sous la souris à 0,00 px ; (d1) 1 440 mesures, pire écart 3,0e-8 (≤ 1e-6) ; (d2) 456 mesures, pire 8,5e-15 (≤ 1e-9) ; (d3) 960 mesures, pire 1,8e-13 (≤ 1e-9) ; (e) 1 440 mesures, pire 0,99 px (≤ 1), repère branché sur les 4 aperçus, absent avant le premier bloc, gardé après 1 s sans bloc |
| **(f) son inchangé** | **PASS** : 12 configurations, empreintes identiques bit à bit avant et après. Contrôles de sensibilité du harnais, eux aussi identiques avant et après : sans les routes des LFO, les 12 empreintes changent ; PHASE du LFO1 + 0,01 cycle, 10 changent (les 2 autres ont le LFO1 en Random Hold ou Random Smooth, formes que PHASE ne décale pas dans le moteur). [Empreintes](m7/lfo-son-avant-apres.txt), [harnais](m7/lfo-son-harnais.cpp). Suite du cœur : 188 critères, mêmes statuts ; 8 lignes diffèrent, toutes par des temps machine (ns, facteur temps réel) ([comparaison](m7/coeur-avant-apres.txt)) |
| **RM-COST-01** | **PASS** (banc complété, ci-dessous) : aucun repeint au repos sur les quatre pages ; MODULATION : 240 repeints de bandes de repère (écrans animés) en 60 rafraîchissements ; coût de dessin (médiane) 9,3 / 5,0 / 2,5 / 6,7 ms |
| **TEL-INV** | **PASS** : 50 champs publiés, 80 lectures, 80 lignes d'inventaire, aucune donnée C/D lue |

Suite du wrapper et barrière **PASS** (276 critères, AUT-02 seul échec connu). Contrôle clang : 0 erreur ; un
avertissement de clang déjà présent, hors de ce lot : champ `tailEnergy_` inutilisé dans `source/engine/Engine.h`
(depuis `f103fd3f` ; fichier non modifié, gcc ne le signale pas ; non corrigé, verrou). Capture :
[m7/m7-lfo-reperes-1440x900.png](m7/m7-lfo-reperes-1440x900.png).

Changements de banc, déclarés :

1. **RM-COST-01** : le texte du critère exclut les écrans animés (« aucun repeint à l'arrêt hors écrans animés ») ;
   SOUND DESIGN n'en avait pas jusqu'ici. Depuis M-7, l'aperçu de chaque LFO avance avec le LFO dès que l'hôte traite
   l'audio, même sans note (les LFO tournent librement). Le banc compte donc à part un repeint confiné à la bande du
   repère d'un aperçu (5 px de large au plus) ; tout autre repeint de la vue, aperçus compris, reste un repeint au
   repos (0 exigé, 0 mesuré).
2. **TEL-INV** : la liste des données C/D du banc suit le catalogue ; T-10 en sort, puisqu'elle est publiée.

Recette macOS (CI du commit `2ff43f83`, qui porte la mise en service, M-7 et le retrait des sources, run 47115510760,
2026-12-03) : workflow ARCH-G4 **succès** ; barrière **PASS** (cœur 189 critères, 8 échecs connus ; wrapper 276
critères, AUT-02 seul) ; **RM-LFO-01 PASS** ; TEL-INV PASS ; R2-02R PASS ; RealtimeSanitizer : 0 violation dans
`Engine::process` (G-18rt) ; pluginval rigueur 10 PASS (G-23) ; bundle livré 0.5.0 build 260 (G-24). **Nouvelle
référence du verrou de `source/` : `27974a80`** (commit de M-7 ; `git diff 27974a80 -- source/` vide depuis). Reste :
essai en main dans Reason.

GC-01 du même commit (preuves, run 123, 2 alternances, VM bruitée : 21 séries non concluantes sur 42), lu : aucune
série en dépassement reproductible ; GS-05 1,31 (dans sa plage) ; ENG-2 (2,09 à 75 %, dispersion 1,10) et GS-06 (1,43 au
pire) non concluants ; **page ENGINES (SD-0) de nouveau au-dessus de 1** (1,44 à 1,68, non concluant) : le point à
surveiller se confirme d'un run à l'autre. Le propriétaire est prévenu ; une mesure ciblée du coût de dessin
d'ENGINES est à proposer après son essai.

### Essai en main dans Reason (après la mise en service)

À faire par le propriétaire sur la compilation qui suit le basculement, fenêtre de SUBDESTRUCKT d'abord grande, puis
petite (moins de 1440 px de large) :

1. **Les quatre pages** : ENGINES, CROSS, PROCESS, MODULATION ; tout est visible sans onglet caché ; en petite fenêtre,
   les cadres s'empilent et la page défile seulement de haut en bas.
2. **PROCESS** : un clic sur FLT, DST1 ou DST2 du SIGNAL FLOW ouvre la liste du type ; choisir un type change le module
   et ses réglages ; OUTPUT SAFETY est juste après GLOBAL CHAIN ; en petite fenêtre, changer un type ne fait pas sauter
   la page.
3. **MODULATION** : tirer un point d'une enveloppe (le réglage suit), tirer un segment vers le haut ou le bas (LIN /
   EXP), molette pour zoomer, double-clic pour revenir au cadrage automatique ; dessiner une forme de LFO (elle passe
   en Custom) ; dans chaque aperçu de LFO, un trait vertical avance avec le LFO (plus vite quand RATE monte ; en SYNC,
   calé sur le tempo quand Reason joue).
4. **Gestes** : glisser, Maj + glisser, double-clic (valeur par défaut), clic droit (menu) sur quelques boutons ; Undo
   et Redo de Reason ; l'automation d'un réglage depuis Reason ne fait pas bouger la page.
5. **Son** : un preset enregistré avant le changement sonne pareil.

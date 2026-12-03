# R2-M — Nouveau SOUND DESIGN (étape 3 du plan d'action de la recette du 2026-12-01)

Préparé le 2026-12-02 à partir de 22 h 50, sur l'ordre du propriétaire (« reprend le travail », puis « INC-22 puis SOUND
DESIGN (Recommandé) »). Statut : **maquettes n° 1 validées par le propriétaire le 2026-12-02 vers 23 h 12 (« OK, on code ça », case cochée) ; CROSS sur sa propre page (« Oui, page à part (Recommandé) ») ; code à venir.**
`source/` et `plugin/` inchangés.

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
| PROCESS | OUTPUT SAFETY (LIMITER, CEILING) passe de la chaîne GLOBAL à la rangée du SIGNAL FLOW | Le filtre F4 Modal porte 16 réglages (trois rangées) : une chaîne F4 + Y1 + D2 remplit déjà toute la hauteur à 1440 × 900 ; la maquette montrait F4 avec 11 réglages (erreur de ma part dans la maquette) |
| PROCESS | EXCITE et CAPTURE gardés, à droite du SIGNAL FLOW | Absents de la maquette, présents dans le SOUND DESIGN en service (aucune action perdue) |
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
| **RM-LAY-02** | **PASS** : 8 cas (4 pages à 1180 × 760 et 960 × 640) : la vue défile, aucun chevauchement, toute commande dans la vue (atteignable) |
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

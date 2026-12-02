# ARCH-UI-04-R2-I — Compte rendu d'exécution (avant l'essai en main)

État au 2026-12-02. Le code des sept points du lot est écrit et la recette automatique est passée sous Linux. Il reste
trois choses avant de proposer la clôture : la recette sous macOS par la CI (barrière, captures, campagne GC-01 à cinq
alternances), puis **l'essai en main du propriétaire dans Reason**, qui est la condition de clôture (RI-G05). **Le lot
n'est pas clos.** Les rendus nouveaux restent « proposés » jusqu'à la validation du propriétaire.

Périmètre, critères et protocoles : [`README.md`](README.md) (enregistrés avant mesure). Code de départ : `04b5123`.
Les résultats macOS seront ajoutés à ce compte rendu après le run de la CI ; les chiffres ci-dessous sont ceux de Linux
(machine de développement, polices Liberation Sans et DejaVu Sans Mono ; macOS utilise Lucida Grande et Menlo).

## 1. Ce qui change à l'écran

| Point | Avant (recette du 2026-12-01) | Après (proposé) |
|---|---|---|
| **INC-01** Inspector | Ouvert à chaque ouverture de la fenêtre ; à 960 × 640, Inspector ouvert, PERFORMANCE demandait un défilement (R-06) | Fermé à chaque ouverture ; le bouton INSPECTOR l'ouvre et le referme ; rien n'est mémorisé. Deux actions l'ouvrent d'elles-mêmes parce qu'elles le demandent : « Inspect / modulate » du menu contextuel d'une commande, et le bouton de destination d'une ligne de la matrice de modulation |
| **INC-10** chiffres en dB | La crête changeait trente fois par seconde, illisible | Une seule valeur tenue 1,5 s, partagée par les quatre lectures (barre du haut, PERFORMANCE › OUTPUT, ligne « measure » de l'Inspector, SIGNAL FLOW) ; mention **HOLD** ; un clic sur la lecture de la barre du haut ou d'OUTPUT remet à zéro ; les barres restent rapides |
| **INC-04** réseau FM / CROSS | Étiquettes de 9 px, abrégées (« OP1 I »), cachées sous les ronds ; deux liaisons entre les mêmes opérateurs tracées l'une sur l'autre | Étiquettes « OP2 → OP1 » de 10 px, jamais sur un rond ni sur une autre étiquette ; chaque liaison entre opérateurs a son arc (aller d'un côté, retour de l'autre) ; une liaison sans place libre n'a pas d'étiquette et un compteur « +N » le dit |
| **INC-11 a** bulles d'aide | Dernière ligne coupée | La taille de la bulle et son dessin utilisent la même mise en page : le texte tient en entier |
| **INC-16 a** enveloppe | Lettres des poignées dans la bande du titre, lettres voisines superposées, tracé qui les traverse | Marge libre sous le titre et sous la ligne de base ; chaque lettre posée là où le tracé ne passe pas, décalée si elle toucherait sa voisine |
| **R-10** DIAGNOSTICS | Les temps de dessin des trois vues réseau sur une seule ligne, coupée | Une ligne par vue dessinée (« Network FM », « Network CROSS », « Network MOD » : dernier, moyen, maximum) et une ligne « draw » (images, échelle, cible) |
| **INC-13** colonnes de SOUND DESIGN | Colonne désignée par un clic, élargie et marquée 0,6 s plus tard, même quand tout tenait | Le contour suit la souris sans délai ; une colonne ne s'élargit que si son contenu défile **et** qu'une largeur plus grande en montre davantage ; transition de 0,12 s ; rien ne bouge pendant un geste ; quand tout tient, la place est partagée à parts égales |

## 2. Ce qui a été fait, point par point

**INC-11 a — bulles d'aide.** Cause confirmée : la taille de la bulle était calculée avec
`createLayoutWithBalancedLineLengths`, qui rend la largeur réelle du texte ; le dessin refaisait la mise en page dans
cette largeur arrondie à l'entier inférieur, ce qui ajoutait une ligne, alors coupée. Correction : une seule fonction de
mise en page (`SymbioticLook::tooltipLayout`), utilisée pour les bornes et pour le dessin ; bornes arrondies à l'entier
supérieur. Fichiers : `ui/SymbioticLook.h`, `ui/SymbioticLook.cpp`.

**INC-04 — réseau FM / CROSS.** La géométrie et les étiquettes sont calculées hors du rendu
(`computeNetworkLayout`, `ui/Monitors.h` et `.cpp`) et gardées tant que le graphe et la taille ne changent pas (le repeint
conditionnel est conservé). Liaisons entre opérateurs : arcs distincts (7 px pour deux voisins, plus amples quand la
liaison saute un opérateur ; les liaisons montantes passent à droite de l'axe, les descendantes à gauche). Les liaisons
avec WT gardent le tracé de la 0.4.1. Étiquettes : texte « SOURCE → DESTINATION », corps 10 px ; pour chaque liaison,
première place libre parmi des places candidates le long de sa courbe ; jamais sur un rond, sur une autre étiquette ni
hors de la zone de contenu ; sinon pas d'étiquette et compteur « +N ». La classe Immediate / Delayed reste portée par le
trait (plein ou pointillé) et par la ligne de source.

**INC-16 a — enveloppe.** Hauteur de l'éditeur inchangée (150 px), textes inchangés. La zone du tracé commence sous la
bande du titre et s'arrête au-dessus du pied du cadre ; lettres D et R sous la ligne de base, A et H au-dessus de leur
poignée, D/S en haut à droite ; une lettre qui toucherait sa voisine est décalée ; toutes restent entre les montants du
cadre. Fichiers : `ui/CurveEditors.h`, `ui/CurveEditors.cpp`. Conséquence déclarée : la zone du tracé est moins haute
(environ 84 px au lieu de 116).

**R-10 — DIAGNOSTICS.** `ui/EngineeringView.cpp` : une ligne principale par vue réseau dessinée et une ligne
secondaire ; la ligne unique « Network view » ne reste que lorsque rien n'a été dessiné.

**INC-10 — maintien de crête.** Une règle unique (`ui/PeakHold.h`, 37 lignes) : par canal, une crête supérieure ou égale
remplace aussitôt la valeur tenue ; une crête inférieure ne change rien pendant 1 500 ms ; ensuite la valeur tenue
reprend la crête courante. La valeur est calculée par l'interface à chaque rafraîchissement (`MainEditor::updatePeakHold`),
sans aucune écriture vers le moteur, et effacée dès qu'il n'y a plus de mesure (jamais de dernière valeur figée). Les
quatre lectures l'affichent avec la mention HOLD (`ui/r2/R2Hud`, `ui/r2/R2Flow`, `ui/FlowPanel.cpp`,
`ui/PerformanceView.cpp`, `ui/MainEditor.cpp`, `ui/Components`). Les barres L et R du vumètre et la barre du SIGNAL FLOW
suivent toujours la crête du dernier bloc. Le texte de crête du SIGNAL FLOW passe au rouge au-delà de 0 dBFS comme les
autres lectures (il le faisait dès −0,5 dBFS ; précision de RI-HOLD-04 au README).

**INC-01 — Inspector.** `ui/MainEditor` : fermé à la création de l'éditeur, bouton à l'état OFF, aucun fichier de
préférence. La sélection d'un paramètre ne l'ouvre pas. Les deux actions qui le demandent passent par une fonction
unique (`UiContext::reveal` : sélection, puis ouverture).

**INC-13 — colonnes.** `ui/SoundDesignView.cpp`, `ui/SoundLayout.h`, `ui/Views.h`. Deux notions séparées : la colonne
**active** (contour : celle que survole la souris ou qui reçoit le focus clavier, marquée dans le traitement de
l'événement) et la colonne **servie** (celle que la règle NEED-T sert en premier), qui ne change que si la colonne active
défile à sa largeur du moment et y gagnerait. Place en trop : deux parts pour la colonne servie seulement si elle défile
encore ; sinon parts égales, le reste de la division (2 px au plus) allant à la colonne servie. Transition de 120 ms,
gelée pendant un geste ; l'ancien délai de 600 ms est supprimé. La disposition SOLO (vue de moins de 1 080 px) est
inchangée.

Étendue : 30 fichiers modifiés et 2 ajoutés (`ui/PeakHold.h`, `tests/wrapper/R2ITests.cpp`) ; `source/` et `plugin/`
non touchés.

## 3. Résultats des critères sous Linux

Exécution finale du 2026-12-02 sur le binaire reconstruit après la dernière modification des sources : suite du wrapper,
**285 critères rapportés, 284 PASS, 1 FAIL connu** (AUT-02, `tests/known_failures.txt`) ; les 26 lignes RI-* sont PASS
(23 critères jugés, 3 constats). 259 critères avant le lot, 26 ajoutés, aucun retiré.

| ID | Verdict | Mesure (Linux) |
|---|---|---|
| RI-TIP-01 | PASS | 356 bulles distinctes dans 156 contextes (3 tailles, Inspector fermé et ouvert) : aucune coupée |
| RI-TIP-02 | PASS | Plus grande bulle 374 × 76 px, entière dans 960 × 640 aux quatre coins et au centre |
| RI-TIP-03 | Constat | L'ancien calcul coupait la dernière ligne de 320 bulles sur 356 sous Linux |
| RI-NET-01 | PASS | 55 vues réseau, 224 étiquettes de 10 px, aucun écart ; cas denses : 75 étiquettes, aucun écart ; zone de contenu égale à celle du peintre de la monture |
| RI-NET-02 | PASS | 1440 × 900 et 1920 × 1200 : 224 liaisons, toutes étiquetées. Constat : à 960 × 640, **aucune** des 56 liaisons n'a d'étiquette (voir §6) ; cas denses : 41 sur 116 sans étiquette |
| RI-NET-03 | PASS | 10 allers-retours de part et d'autre de l'axe ; 70 passages devant un rond sauté, tous à 2 px ou plus |
| RI-NET-04 | PASS | HUD-REPAINT-PANELS (test existant, non modifié) |
| RI-ENV-01 | PASS | 15 éditeurs (largeurs 476 à 928 px), 1 455 cas, aucun écart |
| RI-ENV-02 | PASS | ENV-11 (test existant, non modifié) |
| RI-DIAG-01 | PASS | 30 configurations, 158 lignes « Network », aucune clé ni valeur coupée |
| RI-DIAG-02 | PASS | HUD-KEYS (test existant, non modifié) |
| RI-HOLD-01 à 06 | PASS | Aucun écart (règle, quatre lectures, NO DATA, rouge au-delà de 0 dBFS, barres rapides, clic réel) |
| RI-HOLD-07 | PASS | EC-25 et INT-08 (EC-25 : une clause remplacée, voir §4) |
| RI-INSP-01 à 03 | PASS | Fermé à la création, y compris après un éditeur laissé ouvert ; aucun fichier de préférence ; 960 × 640 sans ascenseur ; la sélection ne l'ouvre pas |
| RI-INSP-04 | PASS | Bouton de destination de la matrice : clic réel. Entrée « Inspect / modulate » : vérifiée par l'action qu'elle déclenche (voir §5, D-5) |
| RI-INSP-05 | Constat | Rendu complet à 1440 × 900, Inspector fermé / ouvert : PERFORMANCE 10,0 / 10,0 ms ; SOUND DESIGN 9,9 / 10,9 ms ; ENGINEERING 6,2 / 6,3 ms (d'une exécution à l'autre ces valeurs bougent d'environ 1 ms) |
| RI-COL-01 | PASS | 108 survols sur trois tailles : contour dans le traitement de l'événement |
| RI-COL-02 | PASS | (a) 72 survols d'une colonne entièrement visible : rien ne bouge ; (b) 26 colonnes qui défilent et y gagnent : servies aux largeurs NEED-T ; (c) 10 colonnes qui défilent sans gain : rien ne bouge |
| RI-COL-03 | PASS | 9 288 cas : parts égales 5 254, partage 2 : 1 : 1 1 448, dispositions comparées 1 354 (2 px au plus) |
| RI-COL-04 | PASS | Glisser au-dessus d'une colonne qui défile : rien ne change ; transition suspendue pendant un geste, reprise ensuite |
| RI-COL-05 | PASS | 26 transitions, largeurs finales en 128 ms au plus (160 ms attendus) |
| RI-COL-06 | PASS | Image de transition 17,4 ms, image de redimensionnement 27,5 ms : rapport 0,63 (1,10 au plus) |
| RI-COL-07 | PASS | SD-LAY, SD-SHARE, SD-PT02-INV, WS-S05, WS-S07, WS-S08, SD-SOLO-NAV, SD-RESIZE, SD-TYPE-GEST (non modifiés) |
| RI-COL-08 | PASS | Souris immobile : 4 941 216 positions simulées sur les panneaux réels, dont 505 967 où la colonne servie change ; **aucune oscillation** ; constats : aucun second changement à la suite du premier ; aucune colonne plus étroite servie que non servie |

Non-régression visuelle du laboratoire de composants (contrôle ajouté, hors critères) : les 15 planches du laboratoire
et les 10 rendus VIS-01 produits sous Linux avec le code d'avant le lot (`6a14160`) et avec le code du lot sont
**identiques octet par octet**. Les composants montrés au laboratoire ne changent donc pas d'aspect dans leur état par
défaut.

## 4. Tests existants adaptés

| Test | Changement | Nature |
|---|---|---|
| SD-FOCUS | Réécrit : contour immédiat au survol, élargissement seulement si la colonne défile, rien pendant un glisser, double-clic conservé, focus clavier, mémoire par onglet | Clauses (a), (c), (d) remplacées par la décision INC-13 (tableau enregistré à l'ouverture) |
| EC-25 | « 0 dBFS exactement : pas rouge » contrôlé après remise à zéro du maintien ; maintien remis à zéro avant chaque valeur de la série d'invalidation partielle | Clause remplacée par INC-10 (enregistrée à l'ouverture) ; la remise à zéro de la série est une mise en place |
| TEL-PEAK | La barre tient +3,5 dBFS en rouge, puis revient à la crête courante après remise à zéro | Clause remplacée par INC-10 (enregistrée à l'ouverture) |
| TEL-AVAIL, RG-OFF, RG-HIDE | La barre égale la valeur tenue, jamais inférieure à la crête du dernier bloc, égale après remise à zéro | Clause remplacée (précision du 2026-12-01, 23 h 55, voir D-1) |
| FA-PAINT, FB-PAINT, FC-PAINT | Lisent les lignes « Network FM / CROSS / MOD » au lieu de « Network view » | Ligne renommée par R-10 ; critère inchangé. **Découvert à la première exécution** |
| PB-J1 à PB-J4 | Ouvrent l'Inspector explicitement | Mise en place (ces tests supposaient l'Inspector ouvert) ; critère inchangé. **Découvert à la première exécution** |
| Banc GC-01 | Ouvre l'Inspector explicitement | Mise en place : la configuration mesurée reste celle de toutes les campagnes (précision au README) |

`tests/known_failures.txt` n'est pas modifié. Aucun critère n'est retiré de `tests/expected_results.txt`.

## 5. Déclarations de méthode

- **D-1. Précisions écrites avant les exécutions, envoyées avec le code.** Cinq précisions du README ont été écrites
  après l'envoi d'ouverture (`6a14160`) et avant les exécutions qu'elles concernent, mais elles partent dans le même
  commit que le code : le dépôt n'en porte pas d'horodatage indépendant. Il s'agit de la clause de TEL-AVAIL, RG-OFF et
  RG-HIDE, de la précision de RI-HOLD-04 (rouge du SIGNAL FLOW), de RI-COL-03 (« à 2 px près »), de RI-INSP-05 (constat)
  et de la précision GC-01 (banc, Inspector ouvert).
- **D-2. Deux adaptations découvertes en exécutant la suite**, non prévues à l'ouverture : les lignes lues par
  FA / FB / FC-PAINT et la mise en place de PB-J1 à PB-J4 (tableau du §4). Les critères de ces tests sont inchangés.
- **D-3. Preuves renforcées après la première exécution** (précisions au README, 2026-12-02 ; aucun critère abaissé).
  (a) À 1440 × 900, aucun des 36 survols ne rencontrait la clause (c) de RI-COL-02 (colonne qui défile sans qu'une
  largeur plus grande y change rien) : elle passait sans être exercée. Une sonde a montré qu'elle se présente dans une
  fenêtre plus petite. Le test parcourt désormais aussi 1180 × 760 et 1180 × 640 (108 survols au lieu de 36) et **exige**
  qu'un cas (c) soit rencontré : 10 cas, aucun écart. (b) **RI-COL-08 ajouté à la relecture du code** : quand les colonnes
  se déplacent, JUCE renvoie un événement de survol à la position inchangée de la souris ; la règle pouvait donc, en
  théorie, s'appliquer en chaîne sans que la main bouge. Les tests à événements réels ne le voient pas (ils n'exécutent
  pas ces événements différés) ; une simulation de la règle sur les panneaux réels montre qu'il n'y a ni oscillation ni
  second changement. (c) RI-NET-01 : le test vérifie désormais que la zone de contenu des étiquettes est celle que le
  peintre de la monture dessine.
- **D-4. Tolérance d'observation de RI-COL-05.** Le test échoue au-delà de 172 ms (160 ms du critère plus 12 ms, le pas
  d'observation du test). Le critère reste 160 ms : la valeur mesurée, 128 ms, le respecte sans cette marge. Une valeur
  rapportée entre 160 et 172 ms sur une autre machine serait déclarée « non démontrée », pas « conforme ».
- **D-5. Limite de RI-INSP-04.** Le test ne déroule pas le menu contextuel : il appelle l'action que l'entrée
  « Inspect / modulate » déclenche. Le bouton de la matrice, lui, reçoit un clic réel. L'entrée du menu est à vérifier à
  l'essai en main (E-01).
- **D-6. Binaire et sources.** Une exécution de contrôle avait été faite sur un binaire antérieur à la dernière
  retouche d'un fichier de test (accolades demandées par clang, sans effet sur le comportement). Le binaire a été
  reconstruit et la suite rejouée ; les résultats cités ici sont ceux de l'exécution finale.
- **D-7. Barrière locale sous Linux : REFUS pour la portée `core`, PASS pour la portée `wrapper`.** Trois points de la
  suite du moteur sont propres à Linux : ST-02 (39 rendus sur 40 identiques bit à bit à l'oracle), ZC-03 et D2R-03
  (empreintes 0.3.1 publiées pour clang-arm64 seulement ; D2R-03 n'est pas produit). Ils sont identiques, identifiant
  par identifiant, dans un journal local du 2026-12-01 à 11 h 34, antérieur au lot ; le binaire du moteur ne dépend pas de
  `ui/` et `source/` n'a pas changé. Sous macOS (CI de `6a14160`) : ST-02 PASS 40 / 40, ZC-03 PASS, D2R-03 PASS, barrière
  PASS. La CI macOS reste le juge du verdict ; `tests/known_failures.txt` n'est pas touché.
- **D-8. Deux heures notées de mémoire** dans des précisions du README avaient été corrigées à l'horloge réelle
  (23 h 55 et 0 h 02) avant tout envoi.
- **D-9. Essai complémentaire avec des polices plus larges** (non enregistré, non jugé). La suite a été rejouée sous
  Linux, sur le binaire final, avec DejaVu Sans à la place de Liberation Sans, pour approcher les largeurs de texte de
  macOS : les 26 lignes RI-* restent PASS. Deux tests antérieurs au lot (UI04-CLIP, LAY-GEOM) échouent dans cette
  configuration alors qu'ils passent sous macOS : elle est donc plus sévère que macOS et ne le remplace pas.
- **D-10. Le banc GC-01 a été exécuté une fois en local** pour vérifier qu'il va au bout avec l'Inspector ouvert
  explicitement (65 séries, code de sortie 0). Ses chiffres Linux ne sont pas comparables à la référence et ne sont pas
  cités.

## 6. Limites et constats à connaître

- **Réseau à 960 × 640 : aucune étiquette.** À la plus petite taille de fenêtre, la vue réseau n'existe que dans
  MONITOR › NETWORK (168 × 160 px, zone utile 136 × 90) : aucune étiquette de 10 px n'y trouve de place sans chevaucher.
  Le compteur « +N » est affiché et le graphe reste lisible par ses traits. C'est conforme au critère enregistré (constat
  du nombre à cette taille), mais le propriétaire doit le savoir. Dès 1440 × 900, toutes les liaisons du patch initial et
  des dix topologies d'usine sont étiquetées.
- **Colonnes : l'accordéon existe encore quand plusieurs colonnes défilent.** Dans SOUND DESIGN › PROCESS avec des
  chaînes chargées, les trois colonnes défilent à toute largeur : chaque survol d'une autre colonne en fait la colonne
  servie (déplacement d'environ 130 px en 0,12 s). De même dans une petite fenêtre (1180 × 640, MODULATION). C'est la
  règle demandée (« la colonne active s'élargit […] immédiatement », « pas d'élargissement si ce n'est pas nécessaire »),
  à juger à l'essai en main (E-06).
- **Enveloppe : tracé moins haut** (environ 84 px au lieu de 116) pour loger les lettres ; la refonte de l'éditeur
  (INC-16 b) relève de l'étape 3 du plan.
- **WS-P03 n'est tenu que dans l'état d'ouverture.** À 960 × 640, PERFORMANCE tient sans défiler Inspector fermé ;
  Inspector ouvert, ce n'est toujours pas le cas.
- **GC-01 ne mesure pas l'état d'ouverture.** Le banc mesure Inspector ouvert, comme toutes les campagnes précédentes ;
  RI-INSP-05 donne le coût du rendu Inspector fermé à titre de constat.
- **Capture du vumètre.** Aux trois tailles capturées, la lecture d'OUTPUT est dans sa forme compacte ; la forme vumètre
  avec HOLD est testée (RI-HOLD-02) mais n'a pas de capture.
- **La crête affichée n'est pas une crête vraie.** Le moteur publie la crête du dernier bloc audio ; l'interface la lit
  trente fois par seconde et tient la plus haute lecture 1,5 s. Une crête tombée dans un bloc qui n'a pas été lu n'est
  pas vue. C'était déjà le cas avant le lot ; le corriger demande de toucher au moteur, verrouillé : point à inscrire au
  cahier des charges de la mission moteur. La bulle d'aide de la lecture le dit exactement.
- **RI-COL-08 est une simulation de la règle**, pas un essai à la souris : l'essai en main (E-06) reste le juge du
  confort.
- **Manuel** : toujours à la version 0.3.3 ; sa mise à jour n'est pas dans ce lot.

## 7. Critères généraux

| ID | État | Preuve |
|---|---|---|
| RI-G01 | Conforme | `git diff d2d08ac -- source/` vide ; `plugin/` identique à `04b5123` ; tests du registre PASS |
| RI-G02 | Linux : conforme pour la portée `wrapper` (285 résultats attendus produits une fois, seul FAIL : AUT-02 connu) ; portée `core` : voir D-7. **macOS : à lire** | `tools/check_results.sh` ; CI |
| RI-G03 | Conforme | clang 18.1.3, `-fsyntax-only`, 19 fichiers `.cpp` modifiés ou ajoutés (les en-têtes modifiés sont inclus par eux) : 0 erreur ; 17 avertissements, tous l'obsolescence connue de `createEditorIfNeeded` |
| RI-G04 | **À faire** | Campagne GC-01 à cinq alternances du run macOS |
| RI-G05 | **À faire** | Essai en main du propriétaire (fiche E-01 à E-08 du README) |

Inventaire INV-01 (tout identifiant de résultat des sources figure dans `tests/expected_results.txt`) : contrôlé en
local, aucun manquant.

## 8. Suite

1. Run macOS de la CI sur le commit de ce compte rendu : barrière, captures de production, campagne GC-01 à cinq
   alternances ; lecture de `gc01-campagne.txt` ; résultats ajoutés ici.
2. Build local sur le Mac du propriétaire, puis essai en main dans Reason avec la fiche E-01 à E-08.
3. Clôture proposée seulement après sa décision ; les réserves qu'il formulerait sont reprises dans le lot ou reportées
   à l'étape suivante du plan, à son choix.

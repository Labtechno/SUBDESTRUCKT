# ARCH-UI-04-R2-I — Compte rendu d'exécution (avant l'essai en main)

État au 2026-12-02, 3 h 03. Le code des sept points du lot est écrit et **la recette automatique est passée sous
Linux et sous macOS** sur le code final (`a09558b`) : barrière PASS, 26 lignes RI-* PASS, paquets et pluginval conformes,
campagne GC-01 à cinq alternances lue sans dépassement reproductible (§10). Le premier envoi (`d8ad83b`) avait été
refusé par la barrière sous macOS pour deux critères de la transition des colonnes ; l'analyse et les corrections sont au
§9. **Il reste l'essai en main du propriétaire dans Reason, qui est la condition de clôture (RI-G05). Le lot n'est pas
clos.** Les rendus nouveaux restent « proposés » jusqu'à la validation du propriétaire.

Périmètre, critères et protocoles : [`README.md`](README.md) (enregistrés avant mesure). Code de départ : `04b5123`.
Les chiffres du §3 sont ceux de Linux (machine de développement, polices Liberation Sans et DejaVu Sans Mono ; macOS
utilise Lucida Grande et Menlo) ; ceux de macOS sont aux §9 et §10.

## 1. Ce qui change à l'écran

Planche avant / après (avant : captures de la recette sur le Mac du propriétaire ; après : rendu macOS de la CI,
run 99) : [`planche-avant-apres-macos.png`](planche-avant-apres-macos.png). Les colonnes de SOUND DESIGN sont un
mouvement : elles se jugent à la souris, pas sur une image.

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
gelée pendant un geste, avec une échéance de 160 ms depuis le second envoi (§9) ; l'ancien délai de 600 ms est supprimé. La disposition SOLO (vue de moins de 1 080 px) est
inchangée.

Étendue (code et tests, de `04b5123` à `a09558b`) : 29 fichiers modifiés et 2 ajoutés (`ui/PeakHold.h`,
`tests/wrapper/R2ITests.cpp`) ; `source/` et `plugin/`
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
| RI-COL-05 | PASS (protocole corrigé, §9) | 26 transitions, largeurs finales en 123 ms au plus (160 ms, sans marge) ; règle à l'horloge injectée conforme aux trois cadences ; constats : `Thread::sleep(8)` dure 8,2 ms sous Linux, plus long rafraîchissement 1,2 ms |
| RI-COL-06 | PASS (protocole corrigé, §9) | Mesures alternées : image de transition 16,9 ms (dont disposition 0,3 ms), image de redimensionnement 32,6 ms (dont disposition 10,7 ms) : rapport 0,52 (1,10 au plus) |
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
- **D-4. Tolérance d'observation de RI-COL-05.** Au premier envoi, le test n'échouait qu'au-delà de 172 ms (160 ms du
  critère plus 12 ms, le pas d'observation du test), marge qui n'était pas écrite dans le critère. Elle est supprimée au
  second envoi : le test échoue dès 160 ms (§9).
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
| RI-G02 | Linux : conforme pour la portée `wrapper` (285 résultats attendus produits une fois, seul FAIL : AUT-02 connu) ; portée `core` : voir D-7. macOS : REFUS au premier envoi (`d8ad83b`, §9) ; **PASS sur le code final** (`a09558b`, runs 223 et 100, §10) | `tools/check_results.sh` ; CI |
| RI-G03 | Conforme | clang 18.1.3, `-fsyntax-only`, 19 fichiers `.cpp` modifiés ou ajoutés (les en-têtes modifiés sont inclus par eux) : 0 erreur ; 17 avertissements, tous l'obsolescence connue de `createEditorIfNeeded` |
| RI-G04 | **Conforme** : campagnes à cinq alternances lues sur le premier envoi (run 99) et sur le code final (run 100) : aucun dépassement reproductible ; réserves connues relevées, non requalifiées (§10) | `gc01-campagne.txt`, `gc01-verdicts.txt` |
| RI-G05 | **À faire** | Essai en main du propriétaire (fiche E-01 à E-08 du README) |

Inventaire INV-01 (tout identifiant de résultat des sources figure dans `tests/expected_results.txt`) : contrôlé en
local, aucun manquant.

## 8. Suite

1. Build local du code final (`a09558b`) sur le Mac du propriétaire, puis essai en main dans Reason avec la fiche
   E-01 à E-08 du README.
2. Clôture proposée seulement après sa décision ; les réserves qu'il formulerait sont reprises dans le lot ou reportées
   à l'étape suivante du plan, à son choix.

## 9. Recette macOS du premier envoi (`d8ad83b`) et corrections

Trois exécutions de la CI sur `d8ad83b` (VM GitHub macOS 15, arm64 : comparatif, non certifiant) :

| Exécution | Résultat |
|---|---|
| ARCH-G4, run 222 | Compilation, tests du moteur (184 critères, 9 FAIL connus), RealtimeSanitizer, INV-01 : conformes. Suite du wrapper : 285 critères, 3 FAIL : AUT-02 (connu), **RI-COL-05**, **RI-COL-06**. **Barrière : REFUS** ; paquets et pluginval non exécutés (étapes sautées après le refus) |
| Preuves, run 99 | Suite du wrapper : 285 critères, 2 FAIL : AUT-02 (connu), **RI-COL-05** ; RI-COL-06 PASS. **Barrière : REFUS**. Campagne GC-01 à cinq alternances et captures versées |
| Laboratoire, run 82 | Succès : auto-tests, non-régression et VIS-01 inchangés (cohérent avec les planches identiques octet par octet sous Linux) |

Les 24 autres lignes RI-* sont PASS sous macOS, avec ces valeurs propres à la plate-forme : RI-TIP-03, l'ancien calcul
coupait 282 bulles sur 356 (le défaut vu par le propriétaire était donc général) ; RI-TIP-02, plus grande bulle
369 × 87 px ; RI-NET-02, toutes les liaisons étiquetées à 1440 × 900 et 1920 × 1200, aucune à 960 × 640 ; RI-COL-02,
76 survols (a), 26 (b), 6 (c) ; RI-COL-08, aucune oscillation ; RI-INSP-05, rendu Inspector fermé / ouvert :
PERFORMANCE 11,4 / 11,9 ms, SOUND DESIGN 12,5 / 13,6 ms, ENGINEERING 6,4 / 5,5 ms.

**RI-COL-06 (coût d'une image de transition) : erreur de méthode.** Run 222 : 37,8 ms contre 29,9 ms, rapport 1,27,
FAIL. Run 99, même code : 32,8 ms contre 41,3 ms, rapport 0,79, PASS. Le verdict change d'une exécution à l'autre parce
que les deux séries étaient mesurées l'une après l'autre : sur ces machines le coût d'une même image varie de plus de
30 % d'une minute à l'autre. La mesure dépendait aussi d'un sommeil de 40 ms dont la durée réelle a laissé la transition
se terminer avant la mesure quatre fois sur neuf. Correction (README, précisions de 2 h 21) : mesures alternées, milieu
de transition fixé par l'horloge injectée, un rendu avant chaque mesure, 15 et 30 mesures. Seuil inchangé.

**RI-COL-05 (largeurs finales en 160 ms au plus) : FAIL aux deux exécutions** (7 transitions sur 26 au-delà de 172 ms,
200 ms au plus ; puis 4 sur 26, 198 ms au plus). Deux causes possibles, non départagées par ce premier run : la durée
réelle du sommeil de 8 ms de la boucle d'observation, et la durée d'un rafraîchissement de l'éditeur sur une machine
lente, qui peut retarder la dernière image. Les deux sont traitées, sans toucher au critère :

- l'observation se fait par attente active de 2 ms et le test échoue dès 160 ms (la marge de 12 ms est supprimée) ; la
  boucle d'origine et la durée réelle du sommeil sont rapportées comme constats, pour départager les causes au
  prochain run ;
- **le produit porte désormais une échéance** : si l'image suivante ne pouvait pas être appliquée avant 160 ms, l'image
  en cours est la dernière. Sur une machine lente la transition finit un peu plus tôt, jamais en retard ; à 60 images
  par seconde rien ne change (120 ms). Règle jugée à l'horloge injectée, à trois cadences.

**Campagne GC-01 du run 99 (cinq alternances, `d8ad83b`), lue.** Aucun dépassement reproductible dans aucun groupe,
comme à la clôture de R2-G (run 97). GS-01 : 42 séries, 26 dans le seuil, 16 non concluantes (18 au run 97). GS-03
(zones invalidées au repos) PASS. Réserves connues relevées, non requalifiées : ENG-2 à 100 % (rapport médian 1,74 ;
1,84 au run 97), GS-06 à 1080 × 700 (1,22 ; 1,35), GS-05 surcoût mémoire de l'éditeur (1,22 ; 1,27). Une série passe de
« dans le seuil » à « non concluante » : SD-0 à 100 % (rapport médian 1,13 contre 1,22 au run 97 ; une exécution
isolée à 52,8 ms disperse la série). Cette campagne porte sur le premier envoi : elle est à refaire sur le code final.

**Captures macOS « après »** : `../B2-PRODUCTION-INTEGRATION/PB/runs/macos/run99-d8ad83b/` (fichiers `r2i-*.png`) et
`../B2-PRODUCTION-INTEGRATION/CAPTURES/macos/run99-d8ad83b/` (captures de production). Le second envoi ne change aucun
rendu (durée de la transition et outillage de test seulement).

Déclarations ajoutées :

- **D-11.** RI-COL-06 : séries non alternées et milieu de transition par sommeil (erreur de méthode, ci-dessus).
- **D-12.** RI-COL-05 : boucle d'observation dépendante de la précision des temporisations du système ; borne de 160 ms
  qui ne tenait qu'à la cadence des images. Corrigé dans le test et dans le produit.
- **D-13.** Deux heures de précisions du README avaient encore été notées de mémoire (« 2 h 40 », « 2 h 30 ») ; elles ont
  été corrigées à l'horloge réelle (2 h 21 et 2 h 26) avant l'envoi.
- **D-14.** Le compte rendu du premier envoi annonçait RI-COL-05 et RI-COL-06 PASS : c'était vrai sous Linux seulement.
  Les essais locaux (polices larges compris) n'avaient pas reproduit les conditions de temps de la VM macOS.

## 10. Recette macOS du code final (`a09558b`)

| Exécution | Résultat |
|---|---|
| ARCH-G4, run 223 | **Succès.** Moteur : 184 critères, 9 FAIL connus. Wrapper : 285 critères, 1 FAIL connu (AUT-02) ; 26 lignes RI-* PASS. **Barrière : PASS.** Paquets Installer / Uninstaller, bundle, tests d'hôte VST3, pluginval 1.0.4 rigueur 10, RealtimeSanitizer, INV-01 : conformes |
| Preuves, run 100 | **Succès.** Wrapper : 285 critères, 1 FAIL connu ; 26 lignes RI-* PASS. **Barrière : PASS.** Campagne GC-01 à cinq alternances versée |
| Laboratoire, run 83 | **Succès** |

**RI-COL-05, cause du premier refus établie par les constats.** Sur ces machines, `Thread::sleep(8)` dure 31,7 ms en
médiane et jusqu'à 82,1 ms (run 223) ; 22,5 ms et jusqu'à 71,1 ms (run 100). L'ancienne boucle d'observation pouvait donc
voir les largeurs finales plus de 80 ms après qu'elles étaient dues : c'est le retard relevé au premier envoi (200 et
198 ms). Le rafraîchissement le plus long pendant une transition dure 0,6 ms (run 223) et 11,2 ms (run 100) : le
produit n'était pas en cause. Observées par attente active, les largeurs finales sont atteintes en **123 ms** (run 223)
et **126 ms** (run 100) au plus, pour 160 ms autorisés, sans marge. L'échéance ajoutée au produit n'était donc pas
nécessaire pour passer ces runs ; elle est conservée comme garantie sur une machine lente et elle est jugée à l'horloge
injectée (trois cadences, conformes). Avec elle, même l'ancienne boucle reste sous 160 ms dans ces deux runs (124 et
153 ms), sans que ce soit garanti.

**RI-COL-06, mesures alternées.** Run 223 : image de transition 22,4 ms, image de redimensionnement 34,2 ms, rapport
0,66. Run 100 : 28,9 ms et 39,3 ms, rapport 0,74. La part de la disposition des colonnes dans une image de transition
est de 0,2 ms ; le reste est le rendu de l'éditeur, commun aux deux images.

**Campagne GC-01 du run 100 (cinq alternances, code final), lue.** Aucun dépassement reproductible dans aucun groupe.
GS-01 : 42 séries, 37 dans le seuil, 5 non concluantes (18 à la clôture de R2-G, run 97). GS-03 (zones invalidées au
repos) PASS. Réserves connues relevées, non requalifiées :

| Réserve | Run 97 (clôture R2-G) | Run 99 (`d8ad83b`) | Run 100 (`a09558b`) |
|---|---|---|---|
| ENG-2 à 100 %, rapport médian (seuil 1,5) | 1,84 | 1,74 | 1,69 |
| GS-06 à 1080 × 700, p95 (seuil 1,5) | 1,35 | 1,22 | 1,36 |
| GS-05, surcoût mémoire de l'éditeur (seuil 1,25) | 1,27 (ÉCHEC) | 1,22 (PASS) | 1,25 (PASS, à la limite : 1,2495) |

GS-05 oscille autour de son seuil d'une campagne à l'autre ; son origine reste à établir (réserve ouverte avant ce lot).

**Rappel des limites de ces preuves** : machines virtuelles GitHub, comparatives et non certifiantes ; ni une recette
sur le Mac du propriétaire, ni un essai dans Reason.

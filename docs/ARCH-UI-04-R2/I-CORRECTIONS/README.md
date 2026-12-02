# ARCH-UI-04-R2-I — Corrections immédiates de l'interface (étape 1 du plan d'action de la recette)

Lot ouvert le 2026-12-01 à 23 h 17 sur l'ordre du propriétaire (« go »), après la clôture de R2-H, la séance d'écoute du
moteur et la mesure GC-01 sur son Mac. Origine : le bilan de la recette physique
([`../H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md`](../H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md), §3, étape 1).
Code de départ : `04b5123` (code recetté ; depuis, seule la documentation a changé).

Périmètre, et rien d'autre : les défauts de la catégorie A (INC-04, INC-11 a, INC-16 a, R-10), le maintien de crête
(INC-10), l'Inspector fermé par défaut (INC-01, qui règle aussi R-06 / WS-P03 à l'ouverture) et l'élargissement des
colonnes de SOUND DESIGN au survol, seulement si nécessaire (INC-13, qui règle aussi le contour en retard de R-13).
Les changements de disposition (nouvelle PERFORMANCE, nouveau SOUND DESIGN), la rédaction des bulles d'aide (INC-11 b)
et tout ce qui touche le moteur restent pour les étapes suivantes du plan.

Règles de méthode inchangées : protocole et critères enregistrés **avant** mesure et jamais abaissés ; état « avant »
publié (captures de la recette, [`../H-VALIDATION/recette-2026-12-01/`](../H-VALIDATION/recette-2026-12-01/)) ; erreurs de
méthode déclarées ; **campagne GC-01 lue à chaque run macOS** ; contrôle de syntaxe clang des fichiers C++ modifiés ;
`source/` et `plugin/` inchangés (DSP FINAL LOCK) ; `tests/known_failures.txt` non modifié ; rendus nouveaux
« proposés » jusqu'à la validation du propriétaire. **Règle ajoutée par la recette : le lot ne se clôt qu'après un essai
en main dans Reason par le propriétaire** (fiche d'essai en fin de document), en plus des captures et des tests.

## Décisions du propriétaire

| Date | Question | Réponse (case cochée ou texte) |
|---|---|---|
| 2026-12-01 (recette) | INC-01 : sort de l'Inspector | « je pense qu'il faut cacher ce menu, et avoir la possibilité de l'ouvrir seulement en cas de besoin » |
| 2026-12-01, 23 h 35 (ouverture du lot) | INC-01 : état de l'Inspector à l'ouverture de la fenêtre | **« Toujours fermé (Recommandé) »** : fermé à chaque ouverture, ouvert par le bouton INSPECTOR ; rien n'est mémorisé |
| 2026-12-01 (recette) | INC-04 : étiquettes du réseau FM / CROSS | Défaut à corriger ; étiquettes explicites du type « OP2 → OP1 » |
| 2026-12-01 (recette) | INC-10 : chiffres en dB illisibles | **« Maintien de crête (Recommandé) »** : environ 1,5 s, clic pour remettre à zéro, mention HOLD, sur tous les afficheurs dB ; les barres restent rapides |
| 2026-12-01 (recette) | INC-11 a : bulles d'aide coupées | Défaut à corriger (« tout le texte n'est pas visible ») |
| 2026-12-01 (recette) | INC-13 : colonnes de SOUND DESIGN qui bougent avec retard | « Garder, sans retard. La colonne active s'élargit, mais immédiatement lorsque je passe la souris au dessus, pas besoin de cliquer », puis « pas d'élargissement si ce n'est pas nécessaire » ; jamais pendant un geste ; animation courte ; contour actif immédiat |
| 2026-12-01 (recette) | INC-16 a : étiquettes de l'enveloppe | **« Étiquettes lisibles »** (la refonte de l'éditeur, INC-16 b, relève de l'étape 3) |
| 2026-12-02, 6 h 07 | Suite à donner après le compte rendu du lot (envoyé à 3 h 27 avec la planche avant / après) | « go » : préparer l'essai en main |
| 2026-12-02, vers 6 h 38 | Moment de l'essai en main (l'écran du Mac n'était pas visible à distance ; la compilation se lance au clavier du Mac) | **« Plus tard »** : l'essai se fera quand le propriétaire sera devant le Mac ; le lot reste ouvert |
| 2026-12-02, 6 h 39 | Commencer l'étape 2 du plan (maquettes de la nouvelle PERFORMANCE) en attendant l'essai ? | **« Non, attendez l'essai »** : aucun autre travail avant l'essai en main |
| 2026-12-02, 7 h 21 à 7 h 37 | Essai en main sur son Mac (build local de `a09558b` : barrière PASS, 459 critères PASS, 10 FAIL connus, pluginval rigueur 10 PASS ; installé par le propriétaire ; Reason 14) | Verdicts ci-dessous (« Essai en main du 2026-12-02 ») |
| 2026-12-02, vers 7 h 35 | INC-10 : durée du maintien, après l'essai (« Ça marche mais maintient trop long d une demi seconde ») | **« Oui, 1 s dans ce lot (Recommandé) »** : maintien de 1 s au lieu de 1,5 s |
| 2026-12-02, vers 7 h 35 | INC-03 : l'onglet NETWORK du MONITOR, dont le retrait (bilan R2-H) était rangé à l'étape 2 (« Je pensais que tu devais retirer network du monitor ») | **« Retirer maintenant (Recommandé) »** : retiré dans ce lot ; XY, AUTONOMOUS STATES et OUTPUT restent pour l'étape 2 |

Lecture retenue de « seulement si nécessaire » (INC-13), à juger par le propriétaire à l'essai en main : une colonne ne
s'élargit au survol que si **son contenu n'est pas entièrement visible** à sa largeur du moment (elle défile) **et** si
une largeur plus grande en montre davantage. Si tout son contenu est déjà visible, rien ne bouge.

## Plan

| Étape | Objet | État |
|---|---|---|
| I-01 | Ouverture, périmètre, critères et protocoles (ce document), registre des décisions | Fait |
| I-02 | Défauts d'affichage : bulles entières (INC-11 a), étiquettes du réseau (INC-04), étiquettes de l'enveloppe (INC-16 a), lignes « Network » de DIAGNOSTICS (R-10) | Code écrit ; recette Linux et macOS passée |
| I-03 | Maintien de crête sur les lectures en dB (INC-10) | Code écrit ; recette Linux et macOS passée |
| I-04 | Inspector toujours fermé à l'ouverture (INC-01) | Code écrit ; recette Linux et macOS passée |
| I-05 | Colonnes de SOUND DESIGN : contour immédiat, élargissement au survol seulement si nécessaire (INC-13) | Code écrit ; recette Linux et macOS passée |
| I-06 | Recette automatique (Linux, puis macOS), campagne GC-01, captures macOS « après » | Fait sur le code final `a09558b` (CI ARCH-G4 run 223, preuves run 100, laboratoire run 83 : succès ; campagne GC-01 lue) ; premier envoi `d8ad83b` refusé sous macOS pour RI-COL-05 et RI-COL-06, corrigé (compte rendu, §9 et §10) |
| I-07 | Essai en main du propriétaire dans Reason ; revue courte des réserves ; clôture sur sa décision | En attente du propriétaire : essai reporté par lui le 2026-12-02 (« Plus tard ») ; rien d'autre n'est engagé avant |

Compte rendu d'exécution (ce qui a été fait, résultats, tests adaptés, déclarations de méthode, limites) :
[`R2-I-REPORT.md`](R2-I-REPORT.md).

## Critères (enregistrés avant toute mesure)

Tailles de référence : 960 × 640, 1440 × 900, 1920 × 1200 ; zoom 100 % sauf mention. « AUTO » : test automatique de la
suite du wrapper (`tests/wrapper/R2ITests.cpp`, identifiants ajoutés à `tests/expected_results.txt`), exécuté sous Linux
puis sous macOS par la CI. « Dispatch réel » : événements souris et clavier envoyés par JUCE à l'éditeur de production.

### Critères généraux

| ID | Critère | Preuve |
|---|---|---|
| RI-G01 | `git diff d2d08ac -- source/` vide ; `plugin/` inchangé ; registre des 703 StableID et plages inchangés ; format d'état version 4 inchangé | Commande git ; tests du registre |
| RI-G02 | Barrière : chaque résultat de `tests/expected_results.txt` produit une fois ; aucun FAIL hors `tests/known_failures.txt` (fichier non modifié) ; les critères nouveaux y sont ajoutés, aucun n'est retiré | `tools/check_results.sh`, CI macOS |
| RI-G03 | Contrôle de syntaxe clang de chaque fichier C++ modifié : aucune erreur | Journal du contrôle |
| RI-G04 | Campagne GC-01 à cinq alternances lue : aucun dépassement reproductible **nouveau** par rapport à la campagne de clôture de R2-G (run 97) ; seuils inchangés ; réserves connues (ENG-2, GS-05, GS-06 à 1080 × 700) relevées sans être requalifiées | `gc01-campagne.txt` du run macOS |
| RI-G05 | Essai en main du propriétaire dans Reason sur son Mac (fiche ci-dessous) : condition de clôture | Cases cochées par le propriétaire |

### INC-11 a — bulles d'aide entières

Défaut constaté ([capture](../H-VALIDATION/recette-2026-12-01/INC-11-infobulle.png)) : la dernière ligne de la bulle est
coupée. Cause à corriger : la taille de la bulle et son dessin ne calculent pas la mise en page du texte avec la même
largeur.

| ID | Critère | Preuve |
|---|---|---|
| RI-TIP-01 | Pour 100 % des bulles d'aide de l'inventaire (toute commande et tout afficheur porteur d'une bulle non vide, dans tous les contextes des trois espaces, aux trois tailles de référence, Inspector ouvert et fermé), le texte dessiné tient en entier dans la bulle : même nombre de lignes au calcul des bornes et au dessin ; largeur et hauteur de la mise en page dessinée ≤ zone utile de la bulle | AUTO |
| RI-TIP-02 | La bulle reste dans la fenêtre de l'éditeur à 960 × 640 (bornes contenues) pour le texte le plus long de l'inventaire, aux quatre coins et au centre | AUTO |
| RI-TIP-03 | [Constat, non jugé] Nombre de bulles de l'inventaire que le calcul d'avant correction coupait sur la plate-forme d'exécution (attendu : au moins une sous macOS, où le défaut a été relevé) | AUTO |

### INC-04 — étiquettes du réseau FM / CROSS

Défaut constaté ([capture](../H-VALIDATION/recette-2026-12-01/INC-05-reseau-performance.png)) : étiquettes de 9 px (sous le
plancher de 9,5 px du Design System, NX-10), abrégées (« OP1 I »), posées au point de contrôle de la courbe et recouvertes
par les ronds. Constat complémentaire fait à la lecture du code : les liaisons entre opérateurs sont tracées sur le même
axe vertical ; deux liaisons superposées ne peuvent pas porter deux étiquettes distinctes. Correction : chaque liaison
entre opérateurs devient un arc distinct (aller d'un côté de l'axe, retour de l'autre ; arc plus ample quand la liaison
saute un opérateur). Les liaisons avec WT gardent leur tracé. La classe Immediate / Delayed reste portée par le trait
(plein ou pointillé) et par la ligne de source de l'afficheur ; elle n'est plus répétée dans l'étiquette.

| ID | Critère | Preuve |
|---|---|---|
| RI-NET-01 | Chaque étiquette de liaison se lit « SOURCE → DESTINATION » avec les noms du moteur (WT, OP1 à OP4, ports de WT) ; corps ≥ 9,5 px logiques ; entièrement dans la zone de contenu de l'afficheur ; aucune intersection avec un rond de nœud ni avec une autre étiquette | AUTO, sur les deux emplacements de la vue (plaque FM de PERFORMANCE, MONITOR › NETWORK), aux trois tailles, pour le patch initial, les dix topologies FM d'usine et deux cas denses de synthèse |
| RI-NET-02 | Couverture : pour le patch initial et chacune des dix topologies FM d'usine, 100 % des liaisons portent leur étiquette à 1440 × 900 et à 1920 × 1200. Une liaison sans place libre n'est jamais étiquetée en chevauchement : son étiquette est omise et un indicateur « +N » (nombre de liaisons sans étiquette) est affiché. À 960 × 640 et dans les cas denses : constat du nombre | AUTO |
| RI-NET-03 | Arcs distincts : entre deux mêmes opérateurs, l'aller et le retour passent de part et d'autre de l'axe (sommets distants d'au moins 12 px) ; une liaison qui saute un opérateur passe à au moins 2 px du rond intermédiaire | AUTO |
| RI-NET-04 | Repeint conditionnel conservé (HUD-REPAINT-PANELS, GS-03) : aucune invalidation au repos ; la disposition des étiquettes n'est recalculée que si le graphe ou la taille change | AUTO (test existant inchangé) |

Précision de RI-NET-01 (2026-12-02, 1 h 40, à la relecture du code). La « zone de contenu de l'afficheur » est calculée hors
du rendu (`hudMountContent`). Le test vérifiait que la disposition utilisait cette zone, pas que cette zone était bien
celle que le peintre de la monture dessine. Contrôle ajouté : la zone calculée égale celle que `paintHudMount` renvoie,
cadre en relief et cadre plat, pour chaque vue réseau du relevé. Critère inchangé, preuve renforcée.

### INC-16 a — étiquettes et poignées de l'enveloppe

Défaut constaté ([capture](../H-VALIDATION/recette-2026-12-01/INC-16-enveloppe.png)) : les étiquettes des poignées hautes
sont dessinées dans la bande du titre ; les étiquettes de poignées voisines se recouvrent ; le tracé traverse des
étiquettes. Correction limitée à la lisibilité (hauteur de l'éditeur inchangée, 150 px ; textes inchangés) : la zone du
tracé laisse une marge libre sous le titre et sous la ligne de base ; chaque étiquette est posée là où le tracé ne passe
pas (au-dessus des poignées hautes, au-dessous des poignées de la ligne de base, en haut à droite de la poignée
Decay / Sustain) et décalée si elle toucherait sa voisine.

| ID | Critère | Preuve |
|---|---|---|
| RI-ENV-01 | Pour les cinq enveloppes, sur une grille de valeurs (tous minima, tous maxima, valeurs par défaut, Sustain 0 / 0,5 / 1, Hold 0, Delay 0 et leurs combinaisons) et aux largeurs de l'éditeur rencontrées aux trois tailles de référence (trois colonnes et SOLO) : aucune poignée ni étiquette ne touche la bande d'en-tête de la monture ; les étiquettes sont deux à deux disjointes, ne touchent aucune poignée autre que la leur, ne sont pas traversées par le tracé et restent dans l'éditeur ; corps ≥ 9,5 px | AUTO |
| RI-ENV-02 | Gestes inchangés : les tests existants de l'éditeur d'enveloppe (ENV-11, cinq poignées, Undo) passent sans modification | AUTO (tests existants) |

### R-10 — lignes « Network » de DIAGNOSTICS

Défaut constaté ([capture](../H-VALIDATION/recette-2026-12-01/R-10-DIAGNOSTICS.jpg)) : les temps de dessin des trois vues
réseau tiennent sur une seule ligne, coupée par des points de suspension. Correction : une ligne principale par vue
dessinée (dernier, moyen, maximum) et une ligne secondaire (images, échelle, cible).

| ID | Critère | Preuve |
|---|---|---|
| RI-DIAG-01 | Avec les trois vues réseau dessinées et des statistiques extrêmes (999,99 ms ; 9 999 999 images ; échelle ×2,0), aucune clé ni aucune valeur des lignes « Network » de DIAGNOSTICS n'est coupée, aux cinq fenêtres du relevé HUD-KEYS (960 × 640 à 1920 × 1200), Inspector fermé et ouvert, zooms 75, 100 et 150 % | AUTO |
| RI-DIAG-02 | HUD-KEYS (aucune clé coupée) passe sans modification | AUTO (test existant) |

### INC-10 — maintien de crête

État de départ : la lecture de PERFORMANCE › OUTPUT tient déjà la crête 1,5 s (CD-05) ; la barre du haut, le vumètre
d'OUTPUT (chiffre), la ligne « measure » de l'Inspector et le SIGNAL FLOW affichent la crête du dernier bloc, trente fois
par seconde ([capture](../H-VALIDATION/recette-2026-12-01/INC-10-peak.png)). Correction : une seule valeur tenue, calculée
par l'interface (aucune écriture vers le moteur), partagée par toutes les lectures chiffrées de la crête.

| ID | Critère | Preuve |
|---|---|---|
| RI-HOLD-01 | Règle de maintien (horloge injectée, par canal) : une crête supérieure ou égale à la valeur tenue la remplace aussitôt ; une crête inférieure ne change rien pendant 1 500 ms ; au-delà, la valeur tenue prend la crête courante ; après une remise à zéro, la valeur tenue est la crête courante dès le rafraîchissement suivant | AUTO |
| RI-HOLD-02 | Les quatre lectures chiffrées (barre du haut ; PERFORMANCE › OUTPUT, lecture compacte et vumètre ; ligne « measure » de l'Inspector ; SIGNAL FLOW) affichent la même valeur tenue ; la mention HOLD est visible sur chacune quand une mesure est affichée | AUTO |
| RI-HOLD-03 | Sans mesure courante (NO DATA) : aucune valeur tenue n'est affichée ni conservée, aucune mention HOLD (INT-10 : jamais de dernière valeur figée) | AUTO |
| RI-HOLD-04 | Rouge si et seulement si la valeur affichée dépasse 0 dBFS (CD-05) ; le compteur ELP n'en décide pas (EC-32) ; à 0 dBFS exactement : pas rouge | AUTO |
| RI-HOLD-05 | Les barres restent rapides : les barres L et R du vumètre et la barre du SIGNAL FLOW suivent la crête du dernier bloc, pas la valeur tenue | AUTO |
| RI-HOLD-06 | Dispatch réel : un clic sur la lecture de la barre du haut, ou sur celle d'OUTPUT, remet le maintien à zéro pour toutes les lectures | AUTO |
| RI-HOLD-07 | Non-régression de la barre : lectures extrêmes dans la zone de valeur (clause d'EC-25), corps des repères critiques (INT-08), invalidation de la seule lecture | AUTO (tests existants) |

Clauses remplacées par la décision INC-10 (le reste de chaque test est inchangé) :

| Test | Clause d'origine | Clause de remplacement |
|---|---|---|
| EC-25 | Après +3,5 dBFS, une crête à 0 dBFS exactement n'est pas rouge (lecture instantanée) | Même contrôle après remise à zéro du maintien ; sans remise à zéro, la lecture tient +3,5 dBFS en rouge pendant 1,5 s (RI-HOLD-01, RI-HOLD-04) |
| TEL-PEAK | Après +3,5 dBFS puis −20 dBFS : la barre du haut n'est pas rouge (lecture instantanée) | La barre du haut tient +3,5 dBFS en rouge pendant 1,5 s, comme la lecture d'OUTPUT, puis revient à la crête courante |
| TEL-AVAIL (mesure courante), RG-OFF (mesures vivantes en mode OFF), RG-HIDE (crête à jour au retour de l'éditeur masqué) | La lecture de la barre du haut égale la crête du dernier bloc | La lecture de la barre du haut égale la valeur tenue du moment ; celle-ci n'est jamais inférieure à la crête du dernier bloc et lui est égale après remise à zéro |

Relevé fait à la lecture des tests, avant toute exécution (2026-12-01, 23 h 55) : ce sont les seuls contrôles existants qui
comparent une lecture chiffrée de la crête à la valeur du dernier bloc (`peakDisplay()`, `barPeakLive`, `barRed`).

Précision de RI-HOLD-04, avant mesure (2026-12-01, 23 h 55). Le SIGNAL FLOW colore aujourd'hui sa crête en rouge dès
−0,5 dBFS (constante du peintre, sans critère enregistré), alors que CD-05 dit « rouge seulement au-delà de 0 dBFS ».
RI-HOLD-04 s'applique aux quatre lectures : le texte de crête du SIGNAL FLOW passe donc au rouge au-delà de 0 dBFS, comme
les autres (valeur tenue) ; sa barre garde sa couleur d'après la crête du dernier bloc, avec le même seuil.

### INC-01 — Inspector toujours fermé à l'ouverture

| ID | Critère | Preuve |
|---|---|---|
| RI-INSP-01 | À la création de l'éditeur, l'Inspector est fermé et le bouton INSPECTOR est à l'état OFF, y compris après un éditeur précédent de la même instance laissé ouvert ; le bouton l'ouvre et le referme ; aucun fichier de préférence n'est écrit ni lu pour cet état | AUTO |
| RI-INSP-02 | WS-P03 à l'ouverture : à 960 × 640, zoom 100 %, dans l'état d'ouverture, PERFORMANCE tient sans défilement | AUTO |
| RI-INSP-03 | La sélection d'un paramètre (clic sur une commande) n'ouvre pas l'Inspector d'elle-même ; ouvert à la demande, il montre le paramètre sélectionné entre-temps | AUTO |
| RI-INSP-04 | « En cas de besoin » : les deux actions qui demandent explicitement l'Inspector l'ouvrent sur le paramètre visé : l'entrée « Inspect / modulate » du menu contextuel d'une commande, et le bouton de destination d'une ligne de la matrice de modulation (bulle « open in the Inspector ») | AUTO |

| RI-INSP-05 | [Constat, non jugé ; ajouté le 2026-12-02 avant mesure] Coût d'un rendu complet de chaque espace à 1440 × 900, Inspector fermé (nouvel état d'ouverture) et ouvert | AUTO |

Les tests existants qui supposaient l'Inspector ouvert par défaut l'ouvrent désormais explicitement (mise en place du
test, critère inchangé) ; leur liste est donnée au compte rendu.

Précision de méthode pour GC-01, enregistrée avant la campagne (2026-12-02). Le banc `tests/perf/Gc01Bench.cpp` ne fixait
pas l'état de l'Inspector : il mesurait l'éditeur dans son état d'ouverture, donc Inspector ouvert, depuis la ligne de
base 0.4.1. Avec INC-01, l'état d'ouverture change ; sans précaution, la campagne comparerait deux configurations
différentes (courant fermé, référence ouverte) et ne dirait plus si le code a ralenti. Le banc ouvre donc
l'Inspector explicitement : la configuration mesurée reste celle de toutes les campagnes précédentes, la référence
n'est pas touchée (il y est ouvert par défaut), les seuils sont inchangés. Conséquence déclarée : GC-01 ne mesure pas
le nouvel état d'ouverture (Inspector fermé) ; RI-INSP-05 en donne le coût de rendu à titre de constat.

### INC-13 — colonnes de SOUND DESIGN

État de départ (D-04) : la colonne en cours est désignée par un clic ; ses largeurs et son contour ne sont appliqués
qu'après 600 ms sans geste ; la place en trop est partagée 2 : 1 : 1 au profit de la colonne en cours, même quand tout
tient ([vidéo](../H-VALIDATION/recette-2026-12-01/INC-13-colonnes-qui-bougent.mp4),
[contour en retard](../H-VALIDATION/recette-2026-12-01/R-13-contour-cadre-proprietaire.png)).

Règle nouvelle. La **colonne active** (contour) est celle que survole la souris, ou celle qui reçoit le focus clavier ;
elle est marquée sans délai. La **colonne servie** (celle que la règle NEED-T sert en premier) ne change que si la
colonne active défile à sa largeur du moment et qu'une largeur plus grande réduit sa hauteur nécessaire. La place en
trop n'est donnée en double part à la colonne servie que si celle-ci défile encore ; sinon elle est partagée à parts
égales, de sorte que la disposition ne dépend pas de l'historique quand tout tient. Aucun changement pendant un geste
(WS-S02 conservé). Le passage d'une disposition à l'autre est une transition courte, sans attente. La disposition SOLO
(vue de moins de 1 080 px logiques) est inchangée.

| ID | Critère | Preuve |
|---|---|---|
| RI-COL-01 | Contour immédiat (dispatch réel) : la colonne survolée est la colonne active dès le traitement de l'événement souris ; un clic l'active de même ; le focus clavier amené dans une colonne l'active au rafraîchissement suivant (34 ms au plus) | AUTO |
| RI-COL-02 | Seulement si nécessaire : (a) survol d'une colonne dont tout le contenu est visible : aucune borne de colonne ne change ; (b) survol d'une colonne qui défile et qu'une largeur plus grande ferait moins défiler : elle devient la colonne servie et les largeurs finales sont celles de la règle NEED-T pour elle ; (c) si l'élargissement ne réduirait pas sa hauteur nécessaire : rien ne change | AUTO, sur les trois onglets, états du préréglage initial et « chargé » de SD-PT02 |
| RI-COL-03 | Partage : colonne servie qui tient sans défiler : place en trop partagée à parts égales (écart d'au plus 2 px entre colonnes) et disposition identique, à 2 px près, quelle que soit la colonne servie (voir la précision ci-dessous) ; colonne servie qui défile encore : deux parts pour elle (2 : 1 : 1, décision du 2026-11-29 conservée dans ce cas) ; somme des largeurs et des écarts toujours égale à la largeur disponible ; aucune colonne sous son plancher | AUTO, balayage de SD-PT02 |
| RI-COL-04 | Jamais pendant un geste (dispatch réel) : pendant un glisser, le survol d'une autre colonne ne change ni le contour ni les largeurs ; une transition en cours est suspendue pendant un geste et reprend ensuite ; à la fin du geste, la colonne sous la souris est évaluée | AUTO |
| RI-COL-05 | Transition : elle démarre au traitement de l'événement (aucune attente) ; durée nominale 120 ms ; largeurs finales atteintes au plus tard 160 ms après le survol, hors geste ; à chaque image, somme des largeurs et des écarts égale à la largeur disponible | AUTO |
| RI-COL-06 | Coût : à 1440 × 900, une image de transition (nouvelle disposition des colonnes, puis rendu de l'éditeur) ne coûte pas plus de 1,10 fois une image de redimensionnement (taille de l'éditeur changée de 2 px, puis rendu de l'éditeur), les deux mesurées dans la même exécution (médianes de 9 mesures ; la marge de 10 % couvre le bruit de mesure, le rendu étant commun aux deux) | AUTO |
| RI-COL-07 | Non-régression de D-04 : SD-LAY, SD-SHARE, SD-PT02-INV, WS-S05, WS-S07, WS-S08, SD-SOLO-NAV, SD-RESIZE et SD-TYPE-GEST passent sans modification | AUTO (tests existants) |

Précision de RI-COL-03, avant mesure (2026-12-02, 0 h 02). Tel qu'enregistré à l'ouverture, RI-COL-03 demandait une
disposition « identique » quelle que soit la colonne servie, et RI-COL-07 demande que SD-SHARE passe sans modification.
Or SD-SHARE exige que la part de la colonne servie ne soit jamais inférieure à celle des deux autres : quand la place en
trop n'est pas un multiple de trois, les deux exigences se contredisent au pixel près. Le reste de la division (2 px au
plus) va donc à la colonne servie, SD-SHARE reste inchangé et RI-COL-03 se lit « identique à 2 px près ». Incohérence
entre deux critères relevée à l'écriture du code, avant toute exécution des tests du lot.

Précisions du 2026-12-02 (1 h 40), après la première exécution des tests du lot. Aucun critère n'est abaissé.

- **Couverture de RI-COL-01, 02 et 05 étendue.** À 1440 × 900, aucun des 36 survols du protocole ne rencontrait la
  clause (c) de RI-COL-02 : elle passait sans être exercée. Une sonde (non versée) a montré qu'elle se présente dans une
  fenêtre plus petite. Le test parcourt désormais 1180 × 760, 1180 × 640 et 1440 × 900, et échoue si aucun cas (c) n'est
  rencontré.
- **Tolérance d'observation de RI-COL-05.** Le test n'échoue qu'au-delà de 172 ms : 160 ms du critère, plus 12 ms qui
  sont le pas d'observation du test (sommeil de 8 ms, puis rafraîchissement). Cette marge n'était pas écrite dans le
  critère. Le critère reste 160 ms : une valeur rapportée entre 160 et 172 ms sera déclarée « non démontrée ».
- **RI-COL-08, critère ajouté à la relecture du code, avant sa mesure.**

| ID | Critère | Preuve |
|---|---|---|
| RI-COL-08 | Souris immobile : quand la colonne servie change, les bornes des colonnes se déplacent et JUCE renvoie un événement de survol à la position inchangée de la souris ; la colonne sous la souris peut donc changer sans que la main bouge. Pour toute colonne servie de départ et toute position de la souris (pas de 2 px), la suite des changements de colonne servie s'arrête sans jamais revenir à une colonne déjà quittée (aucune oscillation). Constats : nombre de positions où un second changement suit le premier ; nombre de cas où une colonne est plus étroite servie que non servie | AUTO, règle de production appliquée aux panneaux réels, mêmes cas que RI-COL-03 |

Précisions du 2026-12-02 (2 h 21), après le premier envoi du code (`d8ad83b`) et ses deux exécutions macOS, enregistrées
avant toute nouvelle mesure. Aucun critère ni aucun seuil n'est changé.

Résultats macOS de `d8ad83b` : 24 lignes RI-* sur 26 sont PASS. **RI-COL-05 est FAIL aux deux exécutions** (CI ARCH-G4
run 222 : 7 transitions sur 26 observées au-delà de 172 ms, 200 ms au plus ; preuves run 99 : 4 sur 26, 198 ms au plus).
**RI-COL-06 est FAIL à l'une (rapport 1,27 : 37,8 ms contre 29,9 ms) et PASS à l'autre (0,79 : 32,8 ms contre 41,3 ms)**,
sur le même code. La barrière est donc refusée pour ce commit.

- **RI-COL-06 : erreur de méthode déclarée.** Les deux séries étaient mesurées l'une après l'autre (neuf images de
  transition, puis neuf images de redimensionnement). Sur les machines virtuelles macOS, le coût d'une même image varie
  de plus de 30 % d'une minute à l'autre : le rapport de deux séries successives mesure la dérive de la machine autant
  que le code (c'est la raison pour laquelle GC-01 alterne référence et courant). De plus le milieu de transition était
  obtenu par un sommeil de 40 ms, dont la durée réelle a laissé la transition se terminer avant la mesure quatre fois
  sur neuf au run 222. Protocole corrigé : mesures **alternées** (une image de transition, puis deux images de
  redimensionnement, quinze fois) ; milieu de transition fixé par l'horloge de la transition, injectée par le test
  (40 ms sur 120) ; un rendu avant chaque mesure, pour que chaque image mesurée parte d'un état déjà rendu ; médianes de
  15 et de 30 mesures. Seuil inchangé : 1,10.
- **RI-COL-05 : observation corrigée, critère appliqué sans marge.** La boucle d'observation dormait 8 ms entre deux
  rafraîchissements. Hypothèse, à vérifier par les constats ci-dessous : sur ces machines la durée réelle de ce sommeil
  est très supérieure à 8 ms, et c'est elle, non le produit, qui retarde l'observation. La boucle attend désormais
  2 ms par attente active (sans temporisation du système) et le test échoue dès 160 ms (la marge de 12 ms disparaît).
  Ajouts : (1) jugé, la règle de la transition à l'horloge injectée : démarrée à l'événement, en cours à 60 ms avec des
  largeurs intermédiaires de somme constante, encore en cours à 119 ms, largeurs finales à 120 ms ; (2) constats : durée
  la plus longue obtenue avec la boucle d'origine (sommeil de 8 ms) sur huit transitions, durée réelle médiane et
  maximale de ce sommeil, plus long rafraîchissement pendant une transition, plus long intervalle entre deux
  observations. **Si l'attente active montre encore un dépassement de 160 ms, RI-COL-05 reste FAIL et c'est le produit
  qui sera corrigé.**
- **Code de production touché pour ces mesures** : l'horloge de la transition devient injectable
  (`SoundProbe::setSoundClock`), comme celle du maintien de crête. Sans injection, le comportement est inchangé.
- **Échéance ajoutée au produit (2 h 26, avant mesure).** La borne de 160 ms de RI-COL-05 ne dépendait que de la cadence
  des images : sur une machine où chaque rafraîchissement de l'éditeur est long, la dernière image pouvait arriver
  après 160 ms. La transition porte désormais sa propre échéance : si l'image suivante, attendue après le même
  intervalle que la précédente, ne pouvait pas être appliquée avant 160 ms, l'image en cours est la dernière. Sur une
  machine lente la transition se termine donc un peu plus tôt, jamais en retard ; à la cadence normale (60 images par
  seconde) rien ne change et la durée reste de 120 ms. Règle jugée par RI-COL-05 à l'horloge injectée, à trois
  cadences : une image toutes les 10 ms (en cours jusqu'à 119 ms, largeurs finales à 120 ms) ; une image toutes les
  50 ms (largeurs finales à 100 ms) ; première image 70 ms après le départ (largeurs finales aussitôt).

Clauses de SD-FOCUS remplacées par la décision INC-13 (l'identifiant est conservé dans l'inventaire) :

| Clause d'origine (D-04) | Clause de remplacement |
|---|---|
| (a) clic puis glisser dans une colonne étroite : bornes inchangées pendant le geste, changement « en attente » | Bornes inchangées pendant le geste (RI-COL-04) ; l'élargissement, s'il est nécessaire, a lieu au survol, avant le clic |
| (b) double-clic avant le délai : retour à la valeur par défaut, colonnes immobiles | Conservée : double-clic = valeur par défaut, colonnes immobiles entre les deux clics |
| (c) après 700 ms, la colonne cliquée est la colonne en cours, élargie et marquée | La colonne survolée est marquée sans délai (RI-COL-01) ; elle n'est élargie que si nécessaire (RI-COL-02) |
| (d) focus clavier amené dans une autre colonne : elle devient la colonne en cours après le délai | Elle devient la colonne active au rafraîchissement suivant ; servie seulement si nécessaire |
| (e) colonne en cours conservée par onglet | Conservée (colonne active et colonne servie, par onglet) |

## Préparation de l'essai en main

Code à essayer : `a09558b` (code final du lot ; les commits suivants ne portent que des preuves et des documents). Le
propriétaire lance lui-même la compilation dans le Terminal de son Mac (Reason fermé), puis installe avec
`SUBDESTRUCKT_Installer.pkg`, dont le script affiche le chemin à la fin :

```
cd ~/DEV/SUBDESTRUCKT && git fetch origin && tools/local-build/build_local_macos.sh --juce-licence=starter --commit=a09558b
```

Le script compile le commit demandé, rejoue toutes les suites de tests et pluginval sur le Mac, assemble la livraison
et n'installe rien. L'accès de Claude au Terminal (lecture et clic seulement) et à Reason sert à suivre la compilation
et à regarder le plugin pendant l'essai ; il se redemande à chaque séance.

## Essai en main du 2026-12-02 (propriétaire, Reason 14, Mac Studio M4 Max)

| # | Verdict coché | Suite |
|---|---|---|
| E-01 Inspector | « Ça me va » | — |
| E-02 Crête en dB | « Ça marche mais maintient trop long d une demi seconde » | Maintien ramené à 1 s (décision ci-dessus) ; à revérifier |
| E-03 Réseau FM | « Ça me va » | — |
| E-03 suite, petite taille | « Je pensais que tu devais retirer network du monitor » | Onglet NETWORK retiré du MONITOR (décision ci-dessus) ; à revérifier |
| E-04 Bulles d'aide | « Ça me va » | — |
| E-05 Enveloppe | « Ça me va » | — |
| E-06 Colonnes de SOUND DESIGN | « Ça me va » | — |
| E-07 DIAGNOSTICS | « Ça me va » | — |
| E-08 Jugement d'ensemble | Non posé : après les deux changements et leur revérification | — |

Changements décidés à l'essai, enregistrés avant leur mesure (2026-12-02, 7 h 39). Aucun critère n'est abaissé.

- **RI-HOLD-01, clause « 1 500 ms » remplacée par « 1 000 ms »** (décision du propriétaire). Les autres critères RI-HOLD
  sont inchangés ; leurs instants de test suivent la nouvelle durée. Les bulles d'aide disent « 1 s ».
- **Critère ajouté RI-MON-01 (INC-03)** : le sélecteur du MONITOR de PERFORMANCE n'offre plus que SCOPE, SPECTRE et XY
  (trois segments, clavier sur trois positions) ; aucune vue réseau n'est dans le MONITOR, à 960 × 640, 1440 × 900 et
  1920 × 1200 ; le réseau reste dans le cadre FM de PERFORMANCE (quand la taille le permet) et dans ENGINEERING › NETWORK.
  Constat rapporté : nombre de vues réseau visibles sur PERFORMANCE à chaque taille.
- **Clauses remplacées par INC-03** : MON-SEL (quatre segments → trois) ; le contexte « PERF-NETWORK » des relevés de
  R2-G (RG-INV, RG-OFF, RG-HIDE, RG-REST : 17 contextes → 16) disparaît avec l'onglet ; TEL-INV ne relève plus de vue
  réseau dans le MONITOR (celle du cadre FM reste relevée) ; RI-NET-01 à 03 mesurent les vues réseau du cadre FM et
  d'ENGINEERING au lieu de celle du MONITOR.

## Fiche de l'essai en main (propriétaire, dans Reason, sur son Mac)

Build local du commit recetté du lot, installé par le propriétaire ; Claude pilote, le propriétaire juge et coche.

| # | Geste | Question posée |
|---|---|---|
| E-01 | Ouvrir la fenêtre de SUBDESTRUCKT ; puis clic droit sur une commande, « Inspect / modulate » | L'Inspector est-il fermé à l'ouverture ? Le bouton INSPECTOR l'ouvre-t-il et le referme-t-il ? « Inspect / modulate » l'ouvre-t-il sur la commande ? (entrée de menu non déroulée par les tests) |
| E-02 | Jouer un son, regarder PEAK dans la barre du haut | Le chiffre se lit-il ? La mention HOLD est-elle claire ? Un clic le remet-il à zéro ? |
| E-03 | PERFORMANCE, cadre FM : regarder le réseau (patch initial, puis une topologie FM d'usine) ; puis réduire la fenêtre à sa plus petite taille et regarder MONITOR › NETWORK | Les étiquettes « OP2 → OP1 » se lisent-elles ? Comprend-on quelle liaison chacune désigne ? À la plus petite taille il n'y a plus d'étiquette, seulement « +N » : est-ce acceptable ? |
| E-04 | Laisser la souris sur plusieurs commandes | Les bulles d'aide s'affichent-elles en entier ? |
| E-05 | SOUND DESIGN › MODULATION : enveloppe AMP avec des temps très courts | Les lettres des poignées se lisent-elles, sans se chevaucher ni passer sous le titre ? |
| E-06 | SOUND DESIGN, les trois onglets : promener la souris d'une colonne à l'autre, puis régler des commandes ; refaire l'essai dans PROCESS avec des chaînes chargées (les trois colonnes défilent : chaque survol déplace les colonnes) et dans une fenêtre réduite | Le contour suit-il la souris sans retard ? Les colonnes ne bougent-elles que quand c'est utile ? Le mouvement gêne-t-il pour viser une commande ? |
| E-07 | ENGINEERING › DIAGNOSTICS après avoir ouvert les vues réseau | Les lignes « Network » sont-elles entières ? |
| E-08 | Jugement d'ensemble | Le lot peut-il être clos ? Réserves ? |

## Constats d'ouverture

- **CI du 2026-12-01, 22 h 16 UTC (`dcdc6d5`, documentation seule)** : exécution en échec sans qu'aucune étape n'ait
  tourné. Les deux travaux macOS (`build-test-package`, `RealtimeSanitizer`) ont été annulés par GitHub après quinze
  minutes d'attente (« The job was not acquired by Runner of type hosted even after multiple attempts » ; avis de
  capacité réduite des machines macOS arm64). Même cause pour le travail `RealtimeSanitizer` de `2d5baf7` à 17 h 54 UTC.
  Ce n'est pas un échec de test : le même code passe sur `9d37aed` et `fc3e494`. Le prochain envoi relance la CI.
- **Ligne de base locale (Linux, code `04b5123`)** : suite du wrapper, 259 critères rapportés, 258 PASS, 1 FAIL connu
  (AUT-02, `tests/known_failures.txt`) ; 78 s.
- **Manuel** : la dernière version du manuel décrit la 0.3.3 ; sa mise à jour n'est pas dans ce lot.

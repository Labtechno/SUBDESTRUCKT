# ARCH-UI-04-R2-E — ENGINEERING Workbench (DA-A10) et Adaptive Inspector (DA-A11)

Lot ouvert le 2026-11-30 sur ordre du propriétaire (« Go », après la clôture de R2-D). Règles du lot : critères et
protocoles enregistrés et versés avant mesure ; ajouts au Design System « proposés » jusqu'à validation du propriétaire
sur capture macOS ; DSP FINAL LOCK (`git diff d2d08ac -- source/` vide, `plugin/` inchangé) ; `known_failures` non
modifié ; aucune validation du propriétaire supposée.

## Reçu des lots précédents

| Réf. | Sujet |
|---|---|
| DB2-14 | Rendu d'ENGINEERING : ENG-0, ENG-3, ENG-8 (ENG-8 × 1,45 à × 1,71 selon les runs), ENG-1@75 en vigilance |
| DB2-12 B | 36 afficheurs à cadre plat (non R1 par décision) |
| COV-R1 | 750 occurrences non R1 dans ENGINEERING (dont « + ROUTE » × 624 : hauteur 22 < 24) ; 184 dans l'Inspector (libellé DEFAULT : 44 px pour 43) |
| OD-05 | Modes de l'Inspector hors PERFORMANCE (BAND) ; mini-Inspector en petite fenêtre (décision du 2026-11-29) |
| EC-31 | Équivalent clavier : courbe des routes (vérification), dessin de l'éditeur de banque |
| EC-43, EC-44, EC-35 | Courbe LFO hors Undo (verrou `plugin/`) ; mémoire à 1,18 ; pas de mesure physique |

## Plan

| Étape | Contenu | Critères | État |
|---|---|---|---|
| E-00 | Ce plan ; protocole de E-01 enregistré avant mesure | — | Fait |
| E-01 | État des lieux mesuré d'ENGINEERING et de l'Inspector, sans changer le rendu ; pièces pour les décisions du propriétaire | ENG-INV, INS-INV (constats) | **Fait sous Linux** : constat ci-dessous ; macOS à confirmer |
| — | Décisions du propriétaire d'après E-01 | — | **Fait** (2026-11-30, ci-dessous) |
| E-02 | Inspector : hiérarchie §5.1 | INS-ORD (WS-I01), WS-I02, WS-I07, WS-I09 | **Fait** (`4a81597`) : Linux et macOS (run 57) PASS ; rendu non encore validé par le propriétaire |
| E-02b | Deux maquettes de l'Inspector en petite fenêtre | INS-PT (constat) | **Fait** (`8c13fd6`, macOS run 58) : le propriétaire retient la bande basse (2026-11-30) |
| E-02c | Inspector en bande basse, en production | INS-FORM (WS-I03, I04), WS-I10, INS-BAND, WS-I05, WS-I08 | **Fait sous Linux** ; macOS et validation du propriétaire à venir |
| E-03 | ENGINEERING sans défilement horizontal ; navigation groupe / outil | ENG-LAY, ENG-NAV (WS-E01, E02), WS-E03, E07, E08 | **Fait sous Linux** ; macOS et validation du propriétaire à venir |
| E-04 (1re partie) | Boutons d'ENGINEERING et de l'Inspector au rendu R1, hauteur minimale selon la largeur | COV-R1, ENG-VS | **Fait sous Linux** ; macOS et validation à venir |
| E-05 et suivantes | Outils presque vides (WS-E05), cadres plats (DB2-12 B), clavier (EC-31), EC-45 | à enregistrer avant mesure | À définir |

Hors périmètre : vues NEURAL / TABLE des réseaux (R2-F), moteur 3D du Core (ARCH-UI-05), `plugin/` et `source/`.

## E-01 — protocole de constat enregistré avant mesure

| ID | Mesure | Nature |
|---|---|---|
| ENG-INV | Pour chacun des dix outils d'ENGINEERING × fenêtres 1 440 × 900, 1 180 × 760 et 960 × 640 × Inspector ouvert et fermé, zoom 100 % : dépassement de la vue sur sa fenêtre défilante (largeur, hauteur) ; pour chaque zone défilante interne : défilement nécessaire et vide sous le contenu ; nombre de commandes liées visibles ; part de la surface de la vue occupée par des composants visibles feuilles (indice de remplissage). Table : `e01/eng-inventaire-<plateforme>.csv` | Constat, AUTO |
| INS-INV | Inspector, paramètre `wt.x` sélectionné, mêmes fenêtres : largeur de l'Inspector et part de la largeur de fenêtre (WS-I10) ; ordre vertical des éléments affichés (rapproché de la hiérarchie §5.1 à la lecture) ; hauteur du contenu contre hauteur visible ; présence et atteignabilité en un clic de PIN, LOCK, DEFAULT, ENTER, LEARN, + MOD (WS-I07) ; largeur logique laissée à la vue (WS-I04). Table : `e01/ins-inventaire-<plateforme>.csv` | Constat, AUTO |
| — | Captures des dix outils à 1 440 × 900 et de trois outils à 960 × 640 (`e01-eng-*.png`) | Pièces pour le propriétaire |

Aucun seuil jugé. Rappels chiffrés déjà disponibles (COV-R1, GC-01) : repris dans l'analyse sans nouvelle mesure.

## E-01 — constat (Linux, préréglage initial, zoom 100 %)

Pièces : `e01/linux/e01-eng-inventaire.csv` (60 mesures), `e01-ins-inventaire.csv` (117 éléments), 16 captures.

### ENGINEERING

| Constat | Mesure |
|---|---|
| Petite fenêtre | À 960 × 640 comme à 1 180 × 760, la vue garde son minimum hérité de 1 080 × 700 : elle dépasse la fenêtre dans 30 mesures sur 60 en largeur (130 px à 960 × 640 sans Inspector) et 40 sur 60 en hauteur. Même défaut que celui corrigé en SOUND DESIGN (WS-S08) |
| Onglets | Dix onglets à plat ; à 960 px avec l'Inspector ils ne tiennent plus dans la largeur (« RANDOMIZE » coupé sur la capture) |
| Outils presque vides | Vide sous le contenu à 1 440 × 900 : MODULATION 682 px (matrice vide dans l'état initial), MIDI LEARN 672 px, RANDOMIZE 464 px, VOICE / TUNING 410 px (WS-E05) |
| Outils pleins | DIAGNOSTICS (96 % de la surface) et CAPTURES / ASSETS (92 %) : un afficheur de texte pleine page |
| Zones défilantes | CROSS NETWORK seul : 68 px à 1 440 × 900, 186 px à 960 × 640 |

Rappels déjà mesurés (sans nouvelle mesure) : 750 occurrences non R1 (COV-R1), dont « + ROUTE » × 624 et « − ROUTE » × 36
(hauteur 22 < 24), 36 afficheurs à cadre plat (DB2-12 B) ; rendu : ENG-8 en réserve (DB2-14).

### Inspector (paramètre `wt.x`)

| Constat | Mesure |
|---|---|
| Largeur | 300 px fixes : 20,8 % de la fenêtre à 1 440 px, **25,4 % à 1 180 px, 31,2 % à 960 px** (WS-I10 : 25 % au plus) ; la vue ne garde que 880 px puis 650 px logiques |
| Ordre affiché | nom ; PIN, LOCK ; commande (BASE) ; DEFAULT, ENTER, LEARN ; puis un bloc de texte qui commence par **STABLE ID** et contient chemin, unité, plage, défaut, BASE, EFFECTIVE, cadences, automation ; puis l'ajout de modulation et la liste des modulations |
| Écart à la hiérarchie §5.1 (WS-I01) | Le StableID vient en tête du bloc (rang 8 attendu) ; EFFECTIVE (rang 3) est noyé en septième ligne du bloc ; plage, unité, défaut (rang 4) ne sont pas sur une ligne |
| Actions (WS-I07) | PIN, LOCK, DEFAULT, ENTER, LEARN, + MOD présentes et atteignables dans les 9 configurations |
| Hauteur | Le contenu tient dans la hauteur dans les 9 configurations (aucun défilement) |

Limites déclarées : préréglage initial seulement ; un seul paramètre inspecté (`wt.x`, sans modulation) ; l'indice de
remplissage additionne les surfaces des composants feuilles (un afficheur pleine page compte pour sa surface entière).

## Décisions du propriétaire (2026-11-30, cases à cocher, sur deux captures Linux de l'écran hérité)

| Question | Réponse |
|---|---|
| ENGINEERING coupé à droite en petite fenêtre : même règle que SOUND DESIGN ? | « Oui, tout tenir en largeur » : plus de défilement horizontal ; défilement vertical seul admis |
| Inspector à près d'un tiers de la largeur en petite fenêtre | « Deux maquettes, je choisis sur image » : bande basse compacte et panneau étroit réduit à l'essentiel, à composants réels, à soumettre sur capture macOS |

Ces réponses fixent une direction, pas un rendu.

## E-02 — Inspector : hiérarchie §5.1 — critères enregistrés avant mesure

Changement prévu : le bloc de texte unique est scindé en deux. Sous la commande d'édition : BASE, EFFECTIVE, puis RANGE,
UNIT, DEFAULT (rangs 2 à 4). Puis les modulations (rang 5). En bas : automation et MIDI (rang 6), cadences et chemin
(rang 7), **STABLE ID en dernier** (rang 8). Aucun texte validé n'est modifié : seules les lignes changent de place.
Les modes compacts (bande, panneau étroit) viennent ensuite, sur maquettes.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| INS-ORD (WS-I01) | Inspector ancré, fenêtres 1 440 × 900, 1 180 × 760, 960 × 640 × trois espaces × trois paramètres (`wt.x` sans modulation, `wt.x` avec un lien de modulation global, `out.gain`) : ordre vertical strict — nom ; commande d'édition (BASE) ; ligne BASE ; ligne EFFECTIVE ; lignes RANGE, UNIT, DEFAULT ; ajout de modulation ; liste des modulations ; ligne automation ; ligne des cadences ; ligne du chemin ; ligne STABLE ID, qui est la dernière ligne de texte de l'Inspector | O | AUTO |
| WS-I02 | Mêmes configurations, plus le zoom de 150 % à 960 × 640 : le bas de la ligne DEFAULT (fin du rang 4) est dans la hauteur visible de l'Inspector, sans défilement | O | AUTO |
| WS-I07 | Mêmes configurations : PIN, LOCK, DEFAULT, ENTER, LEARN, + MOD visibles, activables et dans les bornes de l'Inspector (inchangé par rapport au constat) | O | AUTO |
| WS-I09 | Pour un paramètre de chaque unité du registre : les valeurs des lignes BASE, RANGE et DEFAULT sont exactement celles du format de la nomenclature (`displayValue`, unité comprise) ; EFFECTIVE aussi quand le moteur publie une valeur modulée ; sans bloc audio publié, EFFECTIVE affiche NO DATA et jamais une valeur déduite (INV-11) | O | AUTO |
| — | M1-APPLY, LBL-TABLE, TEL-*, UI04-CLIP et toute la barrière : inchangés, PASS | O | AUTO |

## E-02 — hiérarchie de l'Inspector, résultats Linux

Code : `ui/MainEditor.cpp` (bloc principal : BASE, EFFECTIVE, RANGE, UNIT, DEFAULT ; bloc technique en bas : automation,
MIDI, cadences, chemin, STABLE ID en dernier). Aucun texte validé modifié (M1-APPLY et LBL-TABLE PASS).

| ID | Résultat |
|---|---|
| INS-ORD (WS-I01) | **PASS** : 36 cas, 0 écart |
| WS-I02 | **PASS** : fin du rang 4 dans la hauteur visible, 36 cas dont 960 × 640 au zoom de 150 % |
| WS-I07 | **PASS** : six actions visibles et dans les bornes, 36 cas |
| WS-I09 | **PASS** : 19 paramètres (un par unité et par type) ; EFFECTIVE = NO DATA sans bloc audio 19 / 19 ; EFFECTIVE publié par le moteur lu au format de la nomenclature |

Barrière Linux PASS (184 critères, seul échec AUT-02 connu). Captures : `e02/linux/`.

Écarts déclarés : TEL-AVAIL repérait le texte de l'Inspector par la ligne « path », passée dans le bloc technique ; le
repérage se fait maintenant par la ligne EFFECTIVE (critère inchangé, règle OD-01). WS-I01 ne vérifie pas les rangs
« repliables » (6 à 8) en mode compact : ces modes n'existent pas encore (E-02b). Les colonnes du texte ne sont pas
alignées (police proportionnelle) : état antérieur, non traité ici.

## E-02b — maquettes de l'Inspector en petite fenêtre — protocole enregistré avant mesure

Deux formes à comparer à l'Inspector ancré actuel (300 px), à composants réels, par un mode prototype **inactif en
production** (valeur par défaut : ancré 300 px, rendu inchangé) :

| Forme | Principe |
|---|---|
| BAND | Bande horizontale de 96 px en bas de l'éditeur, sur toute la largeur : nom, PIN, LOCK ; commande d'édition ; BASE, EFFECTIVE, RANGE, UNIT, DEFAULT ; DEFAULT, ENTER, LEARN ; source, cadence, profondeur, + MOD. Liste des modulations et bloc technique (rangs 5 détaillé, 6 à 8) non affichés dans cette forme |
| NARROW | Panneau ancré à droite de 204 px : mêmes éléments que l'ancré, boutons sur deux rangées ; bloc technique non affiché |

| ID | Mesure | Nature |
|---|---|---|
| INS-PT | À 960 × 640 et 1 180 × 760, zoom 100 %, dans SOUND DESIGN et ENGINEERING, pour les trois formes : largeur et hauteur logiques laissées à la vue ; disposition de SOUND DESIGN obtenue (trois colonnes ou un moteur à la fois) ; rangs 1 à 4 visibles ; six actions présentes et dans les bornes ; libellés d'action tronqués. Table : `e02b/ins-pt-<plateforme>.csv` ; captures `e02b-ins-*.png` | Constat, AUTO |
| INS-PT-OFF | Mode prototype inactif : INS-ORD, WS-I02, WS-I07, WS-I09 et toute la barrière inchangés, PASS | O | AUTO |

Aucun seuil jugé : la forme retenue est décidée par le propriétaire sur captures macOS.

## E-02b — maquettes de l'Inspector, mesures Linux (`e02b/linux/`)

| Forme | Vue à 960 × 640 | Vue à 1 180 × 760 | SOUND DESIGN à 1 180 × 760 |
|---|---|---|---|
| Ancré 300 px (actuel) | 660 × 558 | 880 × 678 | un moteur à la fois |
| BAND (bande basse 96 px) | 960 × 462 | 1 180 × 582 | **trois colonnes** |
| NARROW (ancré 204 px) | 756 × 558 | 976 × 678 | un moteur à la fois |

Dans les trois formes : rang 4 visible, six actions dans les bornes, aucun libellé d'action tronqué. Défauts des
maquettes relevés à la lecture des captures (non mesurés par le test) : la ligne EFFECTIVE passe sur deux lignes dans
BAND et NARROW ; en NARROW le curseur de profondeur de modulation est réduit à une vingtaine de pixels, inutilisable tel
quel ; en BAND la liste des modulations et le bloc technique ne sont pas affichés.

INS-PT-OFF : barrière Linux PASS (185 critères) avec le mode prototype à 0.

## E-02 et E-02b — macOS et décision du propriétaire

E-02, macOS run 57 (`4a81597`) : barrière PASS (184 critères) ; INS-ORD, WS-I02, WS-I07, WS-I09 PASS, mêmes nombres que
Linux ; ENG-INV et INS-INV : mêmes constats que Linux.

E-02b, macOS run 58 (`8c13fd6`) : barrière PASS (185 critères, mode prototype à 0) ; table INS-PT identique à Linux ;
captures `e02b/macos/`.

Décision du propriétaire (2026-11-30, case à cocher, sur une planche de trois captures macOS du run 58 : ancré actuel,
bande basse, panneau étroit ; les défauts connus des deux maquettes étaient écrits dans la question) : **« Maquette 1 :
bande en bas »**. Le panneau étroit est écarté.

Ce choix valide une forme sur maquette. Restent à décider et à mesurer avant le code de production (E-02c) : le seuil
de largeur qui fait passer de l'ancré à la bande ; le cas de PERFORMANCE en petite fenêtre (mini-Inspector prévu depuis
R2-C) ; l'accès à la liste des modulations et au bloc technique depuis la bande ; la ligne EFFECTIVE sur deux lignes.
Le mode prototype reste inactif en production d'ici là.

## E-02c — bande basse en production — protocole de constat pour PERFORMANCE, enregistré avant mesure

PERFORMANCE a besoin de hauteur (disposition COMPACT : 814 × 552 px logiques au moins). La bande basse en prend 96.

| ID | Mesure | Nature |
|---|---|---|
| INS-PT-PERF | PERFORMANCE, Inspector ouvert, zoom 100 %, fenêtres 960 × 640, 1 080 × 700, 1 180 × 760, 1 280 × 800 et 1 440 × 900, pour l'ancré 300 px et la bande basse (mode prototype) : taille logique de la vue, disposition obtenue (WIDE, STANDARD, COMPACT, CONSTRAINED), côté du pad, dépassement de la vue sur la fenêtre en largeur et en hauteur. Table `e02c/ins-pt-perf-<plateforme>.csv` ; captures à 960 × 640 et 1 180 × 760 | Constat, AUTO |

Aucun seuil jugé : la forme de l'Inspector en PERFORMANCE en petite fenêtre est décidée par le propriétaire.

### E-02c — constat INS-PT-PERF (Linux, `e02c/linux/`) et décision du propriétaire

| Fenêtre | Ancré 300 px : vue, pad, dépassement | Bande basse : vue, pad, dépassement |
|---|---|---|
| 960 × 640 | 660 × 558, pad 300, **164 px en largeur** | 960 × 462, pad 300, 90 px en hauteur |
| 1 080 × 700 | 780 × 618, pad 300, 34 px en largeur | 1 080 × 522, pad 300, 30 px en hauteur |
| 1 180 × 760 | 880 × 678, pad 366, aucun | 1 180 × 582, pad 330, aucun |
| 1 280 × 800 | 980 × 718, pad 466, aucun | 1 280 × 622, pad 370, aucun |
| 1 440 × 900 | 1 140 × 818, STANDARD, pad 332 | 1 440 × 722, WIDE, pad 396 |

En très petite fenêtre la bande supprime le défilement horizontal de PERFORMANCE ; en fenêtre moyenne l'ancré laisse un
pad plus grand. Décision du propriétaire (2026-11-30, case à cocher, sur une planche de deux captures Linux à
1 180 × 760) : **« Même règle sur les trois écrans »** — pour une taille de fenêtre donnée, l'Inspector est au même
endroit quel que soit l'espace.

Trouvé à la lecture de la capture ancrée à 1 180 × 760 (hors sujet de la mesure) : dans la plaque AUTONOMOUS STATES de
PERFORMANCE, les clés de l'afficheur sont tronquées et une valeur chevauche sa clé (« TRANSPOnever observed »).
Inscrit EC-45, à instruire.

## E-02c — bande basse en production — critères enregistrés avant mesure

Règle : l'Inspector est **ancré à droite (300 px)** si la largeur logique laissée à la vue est d'au moins 1 080 px
(`(largeur de fenêtre − 300) / zoom ≥ 1 080`) **et** s'il n'occupe pas plus de 25 % de la largeur de la fenêtre
(fenêtre ≥ 1 200 px) ; sinon il est **en bande basse** sur toute la largeur. Même règle dans les trois espaces.

Bande : 96 px ; nom, PIN, LOCK ; commande ; BASE, EFFECTIVE, RANGE, UNIT, DEFAULT ; DEFAULT, ENTER, LEARN ; source,
cadence, profondeur, + MOD. Quand le paramètre a des modulations, la bande gagne une rangée par lien (quatre au plus),
avec son bouton de retrait. Les rangs 6 à 8 (automation, MIDI, cadences, chemin, STABLE ID) sont repliés : ils sont
donnés par l'infobulle et la description accessible du nom. Aucun nouveau libellé n'est créé. Le mode prototype de
E-02b (dont le panneau étroit) est retiré, avec ses tests INS-PT et INS-PT-PERF (les tables restent publiées).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| INS-FORM (WS-I03, WS-I04) | Fenêtres 1 920 × 1 200, 1 440 × 900, 1 280 × 800, 1 180 × 760, 960 × 640 × zooms 75, 100, 150 % × trois espaces : forme = ancré si et seulement si la règle ci-dessus est vraie ; ancré : 300 px à droite sur toute la hauteur sous la barre ; bande : toute la largeur, en bas, hauteur = 96 px + 30 px par lien affiché ; la vue et l'Inspector ne se recouvrent jamais | O | AUTO |
| WS-I10 | Dans toutes ces configurations, l'Inspector ancré n'occupe pas plus de 25 % de la largeur de la fenêtre | O | AUTO |
| INS-BAND | En bande, mêmes configurations : ordre de gauche à droite — nom, commande, bloc BASE … DEFAULT, actions, modulation ; ligne DEFAULT entièrement visible (WS-I02) ; six actions visibles, dans les bornes, libellés non tronqués (WS-I07) ; aucune ligne du bloc principal sur deux lignes dans l'état sans bloc audio ; infobulle du nom contenant automation, RATES, path et STABLE ID (STABLE ID en dernier). Avec 1 puis 5 liens de modulation vers le paramètre : 1 puis 4 rangées, chaque bouton de retrait dans les bornes, un clic retire le lien (nombre de liens − 1) | O | AUTO |
| WS-I05 | Paramètre inspecté épinglé, focus clavier sur sa commande dans l'Inspector ; redimensionnement 1 440 × 900 → 960 × 640 → 1 440 × 900 : même paramètre, épinglage conservé, même composant avec le focus, à chaque étape | O | AUTO |
| WS-I08 | Changement de forme et sélection de 30 paramètres : aucune commande de l'Inspector détruite (mêmes composants d'alias à la re-sélection) | O | AUTO |
| INS-ORD, WS-I02, WS-I07 | Inchangés pour la forme ancrée ; **amendement déclaré** : leurs configurations à 1 180 × 760 et 960 × 640, où l'Inspector était ancré, relèvent désormais d'INS-BAND | O | AUTO |
| — | INS-DOCK (R2-C), SD-LAY, LAY-GEOM, UI04-CLIP, COV-R1 et toute la barrière : PASS ; tout changement de dénominateur ou de configuration est déclaré | O | AUTO |

### E-02c — information incomplète corrigée et seconde décision du propriétaire (2026-11-30)

En passant à la production, INS-DOCK (critère de R2-C) a échoué : avec la règle unique, PERFORMANCE défilait
verticalement dans 12 des 24 fenêtres de 1 114 à 1 407 px de large (hauteurs 640 et 700 px), alors que l'Inspector
ancré y montrait tout. **La mesure INS-PT-PERF présentée au propriétaire ne couvrait que cinq tailles et ne montrait
pas ce cas** : sa première réponse reposait sur une information incomplète. Le point lui a été soumis tel quel.
Réponse (case à cocher) : **« Exception pour PERFORMANCE »**.

Règle finale :

- PERFORMANCE : ancré tant que la vue garde 814 px logiques de large (`(largeur − 300) / zoom ≥ 814`), bande en dessous.
- SOUND DESIGN et ENGINEERING : ancré si `(largeur − 300) / zoom ≥ 1 080` et fenêtre ≥ 1 200 px, bande sinon.
- Conséquence acceptée : en fenêtre moyenne, l'Inspector change de place entre PERFORMANCE et les deux autres espaces.
  WS-I10 (25 % au plus) n'est pas tenu en PERFORMANCE entre 1 114 et 1 199 px de large (27 % au plus) : exception.

### E-02c — résultats Linux

Code : `ui/MainEditor.cpp`, `ui/Views.h` (forme choisie à la mise en page ; bande : rangées de liens avec retrait ;
rangs 6 à 8 dans l'infobulle et la description accessible du nom). Mode prototype de E-02b retiré, avec les tests
INS-PT et INS-PT-PERF (tables conservées dans `e02b/` et `e02c/`).

| ID | Résultat |
|---|---|
| INS-FORM | **PASS** : 45 cas (22 ancrés, 23 en bande), 0 écart |
| WS-I10 | **PASS** pour SOUND DESIGN et ENGINEERING (0 cas sur 12) ; PERFORMANCE : 3 cas au-delà de 25 % (exception) |
| INS-BAND | **PASS** : ordre, cinq lignes sur une ligne chacune, six actions non tronquées, infobulle ; 1 lien : 1 rangée ; 5 liens : 4 rangées ; retrait au clic |
| WS-I05 | **PASS** : paramètre, épinglage et focus conservés (2 changements de forme) |
| WS-I08 | **PASS** : 90 sélections, 0 commande d'alias recréée |
| INS-ORD, WS-I02, WS-I07 | PASS sur les cas ancrés ; cas en bande renvoyés à INS-BAND (amendement déclaré) |
| INS-DOCK (R2-C) | PASS, inchangé (grâce à l'exception) |

Barrière Linux PASS (189 critères, seul échec AUT-02 connu). Captures : `e02c/linux/e02c-band-*.png`,
`e02c-docked-*.png`.

Écarts déclarés :

- **Minimum de SOUND DESIGN : 640 × 300** (360 avant). À 960 × 640 au zoom de 150 % avec la bande, la vue fait 308 px
  de haut ; à 360 la barre de défilement mangeait la largeur (SD-LAY et WS-S08 échouaient, 36 cas).
- **COV-R1** : dénominateurs republiés (`E-COVERAGE-DENOMINATORS.csv`) : avec la bande, SOUND DESIGN affiche plus de
  commandes dans les petites configurations (NEXUS 2 699 → 2 856, NEURAL CELL 470 → 484, ActionCell 4 098 → 4 104,
  SYNAPTIC TRACK 765 → 816, onglets 851 → 856).
- Avec cinq liens ou plus, la bande n'en montre que quatre (comme l'ancré) ; le cinquième n'a pas d'accès dans la
  bande. À 960 × 640 en PERFORMANCE, la bande laisse 90 px de défilement vertical (164 px horizontaux avec l'ancré).
- Le bloc technique en infobulle n'est pas atteignable au clavier seul autrement que par la description accessible
  (lecteur d'écran) : limite déclarée, recette VoiceOver du propriétaire.

### E-02c — résultats macOS (run 59, commit `8335727`)

Barrière PASS (189 critères, seul échec AUT-02 connu). INS-FORM (45 cas : 22 ancrés, 23 en bande, 0 écart), WS-I10,
INS-BAND, WS-I05, WS-I08, INS-ORD, WS-I02, INS-DOCK, SD-LAY, WS-S08 et COV-R1 : PASS, mêmes chiffres que sous Linux.
Captures : `e02c/macos/`. Rendu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-02c — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 59)

- Bande basse de l'Inspector : **« Oui, je valide »**.
- Bloc technique (rangs 6 à 8) visible au survol du nom quand l'Inspector est en bande : **« Oui, au survol suffit »**.

Présentées avec la question : limite de quatre liens affichés, 90 px de défilement vertical en PERFORMANCE à 960 × 640,
débordement horizontal d'ENGINEERING encore présent (E-03). **E-02c clos.** Reste hors de cette validation : accès au
bloc technique au clavier seul (recette VoiceOver), EC-45.

## E-03 — ENGINEERING : tout tenir en largeur, navigation groupe / outil

### Protocole et critères (enregistrés le 2026-11-30, avant toute mesure et avant toute modification du code de production)

État « avant » : constat E-01 (la vue garde 1 080 × 700 ; dépassement en largeur dans 30 mesures sur 60 ; dix onglets
à plat, coupés à 960 px avec l'Inspector). Décision du propriétaire déjà inscrite : « Oui, tout tenir en largeur ».

Choix de conception soumis au propriétaire sur capture macOS (rien n'est validé avant sa réponse) :

- Une seule rangée, comme SOUND DESIGN : groupes à gauche (NETWORK, MODULATION, BANK LAB, STATE, TOOLS), outils du
  groupe ouvert à droite. Table groupe → outils : celle de R2-WORKSPACE-SPEC §4.1, fixe.
- **Les dix noms d'outils de 0.4.1 sont conservés** (FM NETWORK, PRESETS / STATE…) : écart déclaré à la colonne
  « Libellés R2 » de §4.1 (FM, CROSS, MOD MATRIX, PRESETS), qui sera proposée au propriétaire comme option.
  Libellés nouveaux : les trois noms de groupes NETWORK, STATE, TOOLS.
- WS-E03, interprétation déclarée : l'identifiant d'outil 0 à 9 de `navigate` et `showSubTab` reste l'adresse stable.
  Il désigne un outil (donc un couple groupe, outil par la table fixe), plus une position d'onglet à l'écran.

| ID | Mesure | Critère |
|---|---|---|
| ENG-LAY | 4 fenêtres (960 × 640, 1 180 × 760, 1 280 × 700, 1 440 × 900) × Inspector ouvert / fermé × zooms 75, 100, 150 % × 10 outils = 240 cas. Pour les cas où la vue dispose d'au moins 640 px logiques : (a) largeur de la vue contre sa fenêtre défilante ; (b) zones défilantes internes dont le contenu dépasse en largeur ; (c) composants visibles feuilles hors des bornes de leur parent ou de la vue ; (d) recouvrements entre commandes visibles (boutons, listes, champs, NEXUS, cellules) | (a) 0 ; (b) 0 ; (c) 0 ; (d) 0. Hauteur : défilement vertical permis, relevé en information |
| ENG-NAV (WS-E01, E02) | Rangée de groupes : cinq noms, ordre de §4.1 ; chaque outil dans un seul groupe ; clic sur un groupe : ouvre le dernier outil ouvert de ce groupe (le premier par défaut) ; mémoire non persistée : état du plugin (octets) identique avant et après navigation | 10 outils atteints, 0 écart, octets identiques |
| WS-E03 | `showSubTab(2, id)` pour les 10 identifiants ; boutons de barre PRESETS et SAVE… | Outil et groupe attendus dans les 10 cas ; PRESETS et SAVE… ouvrent STATE › PRESETS / STATE ; SAVE… donne le focus clavier au champ de nom |
| WS-E07 | Table groupe → outils relevée dans les 240 cas de ENG-LAY et pendant un geste ouvert sur un NEXUS de FM NETWORK | Identique partout. Interprétation déclarée : « redistribution » = changement de la composition des groupes |
| WS-E08 | Clics simulés sur les deux rangées, de chaque outil vers chaque autre (90 trajets), mémoire des groupes dans l'état initial puis après visite de tous les outils | Au plus 2 clics (0.4.1 : 1) ; distribution publiée |

Non couverts par E-03 (E-04 et suivantes) : outils presque vides (WS-E05), éléments non R1, rendu, clavier (EC-31).

### E-03 — résultats Linux

Code : `ui/EngineeringView.cpp` (deux rangées d'onglets, table fixe, minimum 620 px de large et hauteur par outil,
rangées de commandes repliées, liens de modulation sur deux lignes sous 1 000 px, grille CROSS repliée en bandes),
`ui/MainEditor.cpp` (SAVE… : focus sur le champ de nom). Test : `testR2EWorkbench` (`tests/wrapper/R2ETests.cpp`).

| ID | Résultat |
|---|---|
| ENG-LAY | **PASS** : 240 cas, tous jugés (largeur logique ≥ 640 px) ; vue plus large que sa fenêtre 0 (30 mesures sur 60 avant) ; zones à défilement horizontal 0 ; feuilles hors bornes 0 ; recouvrements 0 |
| ENG-NAV | **PASS** : cinq groupes, 10 outils atteints par clic, outil par défaut et mémoire du dernier outil : 0 écart ; état du plugin identique avant et après navigation (25 013 octets) |
| WS-E03 | **PASS** : 10 identifiants, 0 écart ; PRESETS et SAVE… ouvrent STATE › PRESETS / STATE ; SAVE… donne le focus au champ de nom |
| WS-E07 | **PASS** : table conforme dans les 240 cas et pendant un appui maintenu sur un NEXUS de FM NETWORK |
| WS-E08 | **PASS** : pire cas 2 clics (0.4.1 : 1). Sur 180 trajets : 49 à 1 clic, 131 à 2 clics |

Barrière Linux PASS (194 critères, seul échec AUT-02 connu). Pièces : `e03/linux/` (table des 240 cas, 7 captures).

Écarts et limites déclarés :

- **WS-E08, coût réel** : changer d'outil coûte un clic de plus qu'en 0.4.1 dans 131 trajets sur 180 (73 %), et non
  « 0 à +1 » dans quelques cas comme le laissait entendre l'analyse de §4.3. Le seuil candidat (au plus un clic de plus)
  est tenu. À présenter au propriétaire.
- **Premier essai en échec** : la grille CROSS inverse (7 colonnes, 674 px) défilait horizontalement à 616 px (2 cas).
  Corrigé : la grille se replie en bandes (mêmes lignes de sources, colonnes suivantes en dessous).
- **Défilement vertical restant** (permis par le critère) : 16 cas sur 240, pire 212 px, sur BANK LAB (6 cas),
  RANDOMIZE (8 cas) et PRESETS / STATE (2 cas), presque tous au zoom de 150 %. Les hauteurs minimales de ces trois
  outils (460, 520, 360 px) sont fixes et calculées pour la largeur la plus étroite : à affiner en E-04.
- **COV-R1** : dénominateur des onglets republié (856 → 976 : une rangée de plus dans les 120 contextes d'ENGINEERING).
- Noms d'outils de 0.4.1 conservés ; trois libellés nouveaux (NETWORK, STATE, TOOLS), hors référentiel de micro-texte.
- La rangée d'outils reste affichée pour BANK LAB (un seul onglet) : disposition stable, redondance assumée.
- WS-E07 et WS-E03 : interprétations déclarées au protocole, inchangées.

### E-03 — résultats macOS (run 60, commit `ea65cce`)

Barrière PASS (194 critères, seul échec AUT-02 connu). ENG-LAY, ENG-NAV, WS-E03, WS-E07, WS-E08 : PASS, mêmes chiffres
que sous Linux. COV-R1 PASS (ActionCell au rendu R1 : 3 243 sur 4 104, contre 3 240 au run 59). Captures :
`e03/macos/`. Rendu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-03 — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 60)

- ENGINEERING en cinq groupes, le coût « souvent 2 clics au lieu de 1 (73 % des trajets) » énoncé dans la question :
  **« Oui, je valide »**.
- Noms des onglets d'outils : **« Garder les noms actuels »** (la colonne « Libellés R2 » de R2-WORKSPACE-SPEC §4.1
  n'est pas appliquée : décision du propriétaire).

Présenté avec la question : défilement vertical restant au zoom de 150 % sur BANK LAB, RANDOMIZE et PRESETS / STATE.
**E-03 clos.** Restent pour E-04 et suivantes : hauteurs minimales à affiner, outils presque vides (WS-E05), éléments
non R1, rendu (DB2-14), clavier (EC-31), EC-45, WS-E04, E06, E09.

## E-04 — finition d'ENGINEERING, première partie : boutons au rendu R1 et hauteurs

### Protocole et critères (enregistrés le 2026-11-30, avant toute modification du code de production)

État « avant » (macOS, run 60, table `cov-r1-synthese.csv`) : par configuration, 55 boutons « + ROUTE » / « − ROUTE »
hauts de 22 px (24 requis) ; libellés plus larges que la zone R1 : COMMIT (40,8 > 37), FAVORITE (48 > 42), GENERATE
(50,7 > 37), RESET (29,4 > 27), « ← INSPECTOR » (66,6 > 47), SAVE dans deux configurations (zone négative) ; DEFAULT de
l'Inspector ancré (44 > 43). Total : 722 occurrences en ENGINEERING et 139 dans l'Inspector sur 4 104. Sous Linux
s'ajoutent CLEAR WT1 et WT2 (57,4 > 57). Défilement vertical : 16 cas sur 240 (ENG-LAY), dont 1 au zoom de 100 %.

| ID | Mesure | Critère |
|---|---|---|
| COV-R1 (existant) | ActionCell au rendu R1 / visibles, 12 configurations | macOS : 4 104 sur 4 104 (dénominateur republié si la disposition le change, avec justification) ; lots « R2-E (ENGINEERING) » et « R2-E (Inspector) » à 0. Linux : relevé, écarts de police déclarés |
| ENG-VS | Table de ENG-LAY : cas à défilement vertical de la vue | Zooms 75 et 100 % : 0 cas. Zoom 150 % : relevé (attendu en baisse ; plancher physique quand la hauteur logique est inférieure au besoin de l'outil) |
| ENG-LAY, INS-FORM, INS-BAND, WS-I07 | inchangés | PASS |

Moyen : largeurs de boutons portées à ce que demande le rendu R1, boutons de route à 24 px (cellule de réseau plus
haute de 2 px), hauteur minimale de la vue calculée d'après la largeur réelle au lieu d'une valeur fixe. Aucun libellé
changé. Reste pour la suite : outils presque vides (WS-E05), 36 afficheurs à cadre plat (DB2-12 B, lié à EC-44),
clavier (EC-31), EC-45.

### E-04 (première partie) — résultats Linux

| ID | Résultat |
|---|---|
| COV-R1 | **PASS** : ActionCell 4 104 sur 4 104 au rendu R1 (3 219 avant sous Linux) ; lots « R2-E (ENGINEERING) » et « R2-E (Inspector) » vides. Restent hors R1 : 36 afficheurs à cadre plat (DB2-12 B) |
| ENG-VS | **PASS** : zooms 75 et 100 % : 0 cas de défilement vertical (1 avant) ; zoom 150 % : 8 cas, pire 244 px (15 cas, pire 212 px avant) |
| ENG-LAY, INS-FORM, INS-BAND, WS-I07 | PASS, inchangés |

Barrière Linux PASS (195 critères, seul échec AUT-02 connu). Pièces : `e04/linux/`.

Écarts déclarés :

- **Cellules de réseau plus larges** (96 px au lieu de 84) et plus hautes de 2 px : la mise en hauteur des boutons de
  route (22 → 24 px) ne suffisait pas, le libellé « + ROUTE » dépassait encore la zone R1 (42,9 > 31 px, premier essai).
  Conséquences : la grille FM mesure 442 px de large (394 avant) ; sous 710 px de large le graphe du réseau passe
  **sous** la grille (220 px de haut) au lieu de rester à droite ; la grille CROSS inverse se replie plus tôt.
- Le pire défilement vertical au zoom de 150 % augmente (244 px contre 212) à cause de cet empilement en FM NETWORK à
  960 × 640 ; le nombre de cas baisse de 15 à 8.
- Rangée de sauvegarde de PRESETS / STATE : le bouton SAVE a une largeur garantie, les deux champs se partagent le reste.
- Inspector ancré : DEFAULT élargi de 4 px, ENTER réduit de 2 px.
- Aucun libellé changé, aucun dénominateur de couverture changé.

### E-04 (première partie) — macOS, premier passage en échec du critère (run 61, commit `f15e864`)

Barrière PASS, ENG-VS, ENG-LAY, INS-FORM, INS-BAND, WS-I07 PASS, mais **critère COV-R1 de E-04 non tenu sur macOS** :
ActionCell 3 444 sur 4 104. Les 660 boutons de route restent hors R1 : libellé 43,6 px pour une zone de 43,0 px
(sous Linux le libellé mesure 42,9 px : la mesure Linux ne prédisait pas macOS à 0,7 px près). Correction : marge
latérale du bouton de route ramenée de 2 à 1 px (zone de 45 px). Nouveau passage macOS requis.

### E-04 (première partie) — résultats macOS, second passage (run 62, commit `e3f69be`)

Barrière PASS (195 critères, seul échec AUT-02 connu). COV-R1 : ActionCell **4 104 sur 4 104** au rendu R1 (3 243 au
run 60) ; lots « R2-E (ENGINEERING) » et « R2-E (Inspector) » vides ; restent 36 afficheurs à cadre plat (DB2-12 B).
ENG-VS PASS (0 cas aux zooms 75 et 100 % ; 8 cas au zoom de 150 %, pire 244 px). Captures : `e04/macos/`.
Rendu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-04 (première partie) — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 62)

Boutons d'ENGINEERING au rendu R1, cellules de réseau élargies : **« Oui, je valide »**. Présentés avec la question :
le graphe du réseau sous la grille en fenêtre très étroite, le premier passage macOS en échec, les 36 afficheurs à
cadre plat restants. **E-04 (première partie) clos.** Suite choisie par le propriétaire : **outils presque vides**
(WS-E05), maquette avant production.

## E-05 — listes vides de MODULATION et de MIDI LEARN (WS-E05)

### Décisions du propriétaire (2026-11-30, cases à cocher) et critères (enregistrés avant toute modification du code)

- Listes vides : **« Message d'aide + cadre »** (maquette montrée avant validation).
- RANDOMIZE et VOICE / TUNING : **« Oui, les laisser »** (un outil court n'est pas un défaut). WS-E05 est donc traité
  pour les deux listes seulement ; écart à l'exigence déclaré pour DIAGNOSTICS (déjà plein à 96 %, constat E-01).

État « avant » (E-01) : vide sous le contenu à 1 440 × 900, MODULATION 682 px, MIDI LEARN 672 px.

Textes proposés (anglais, nouveaux, hors référentiel de micro-texte ; soumis au propriétaire sur capture macOS) :

- MODULATION : « NO MODULATION LINK YET » ; « 1. Choose a source and a destination in the row above. » ;
  « 2. Set the depth, then press + LINK. » ; « A link can also be added from the Inspector (+ MOD). »
- MODULATION, filtre sans résultat : « No link matches the filter. »
- MIDI LEARN : « NO MIDI ASSIGNMENT YET » ; « 1. Select a control: it appears in the Inspector. » ;
  « 2. Press LEARN TARGET, then move a knob or a fader on your MIDI controller. » ;
  « The assignment is listed here. Click it to remove it. »

| ID | Mesure | Critère |
|---|---|---|
| ENG-EMPTY | (a) état initial, 4 fenêtres × Inspector ouvert / fermé à 100 %, plus 960 × 640 à 150 % : message visible dans les deux outils, dans les bornes de la zone de liste, texte entier (hauteur du bloc ≥ hauteur du texte mis en page à la largeur donnée) ; (b) MODULATION : un lien ajouté → message masqué, rangée visible ; lien retiré → message revenu ; filtre sans résultat avec un lien existant → message du filtre, pas le message d'aide ; (c) MIDI LEARN : une affectation apprise (CC envoyé au processeur) → message masqué ; retirée → revenu ; (d) le message est un texte accessible (composant de texte, pas une peinture seule) | 0 écart sur (a) à (d) |
| ENG-LAY, ENG-VS, COV-R1 | inchangés | PASS |

### E-05 — résultats Linux

Code : `ui/EngineeringView.cpp` (`styleEmptyHint`, `placeEmptyHint`, `frameList`). Test : `testR2EEmptyLists`.

| ID | Résultat |
|---|---|
| ENG-EMPTY | **PASS** : (a) 20 cas, 0 écart ; (b) lien ajouté, filtre sans résultat, filtre vidé, lien retiré : 0 écart ; (c) affectation apprise par un CC réel puis retirée : 0 écart ; (d) composant de texte |
| ENG-LAY, ENG-VS, COV-R1 | PASS, inchangés |

Barrière Linux PASS (196 critères, seul échec AUT-02 connu). Captures : `e05/linux/`.

Déclaré : premier passage du test en échec sur (c), par erreur du test (le service du fil de messages du processeur
n'était pas appelé après le bloc audio) ; corrigé dans le test, code de production inchangé. Le critère (d) est
vérifié par le type du composant, pas par un lecteur d'écran (recette VoiceOver du propriétaire). Le message est
centré dans la zone de liste.

### E-05 — résultats macOS (run 63, commit `82a781c`)

Barrière PASS (196 critères, seul échec AUT-02 connu). ENG-EMPTY, ENG-LAY, ENG-VS, COV-R1 : PASS, mêmes chiffres que
sous Linux. Captures : `e05/macos/`. Rendu et textes soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-05 — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 63)

Cadre, emplacement (centré) et textes des listes vides, textes cités en entier dans le message : **« Oui, je valide »**.
**E-05 clos.** Les huit lignes de texte validées sont celles de la section « Textes proposés » ci-dessus. Suite choisie
par le propriétaire : **usage au clavier** (EC-31, partie R2-E).

## E-06 — usage au clavier (EC-31, partie R2-E) : dessin de l'éditeur de banque, courbe des routes

### Protocole et critères (enregistrés le 2026-11-30, avant toute modification du code de production)

État « avant » : le dessin de BANK LAB (64 points) n'est modifiable qu'à la souris (`WaveEditor::mouseDrag`), sans
focus clavier. La courbe des routes (MODULATION, bouton CURVE) utilise l'éditeur à points qui a reçu son clavier en
R2-D (EC31-KB) : à vérifier dans ce contexte, pas à refaire.

Modèle clavier proposé pour le dessin (calqué sur l'éditeur à points) : Gauche / Droite : point précédent / suivant ;
Haut / Bas : valeur ± 0,01 (Maj : ± 0,10) ; Début / Fin : premier / dernier point ; Suppr : valeur 0. Comme à la souris,
le dessin reste un brouillon jusqu'à APPLY SHAPE. Le texte validé « draw with the mouse (shape n) » n'est pas changé.
Texte nouveau, affiché seulement quand le dessin a le focus, soumis au propriétaire :
« keyboard: arrows select and change · Shift: larger step · Delete: zero ».

| ID | Mesure | Critère |
|---|---|---|
| EC31-BANK | (a) le dessin figure dans l'ordre de tabulation de BANK LAB ; (b) point et valeur lus dans la description accessible (« Point n of 64: value v ») : Droite, Gauche, bornes 1 et 64, Début, Fin, Haut, Bas, Maj + Haut, bornes ± 1, Suppr ; (c) après modification au clavier, APPLY SHAPE produit la même transaction qu'à la souris (annulable : `canUndo`) et REVERT rétablit le brouillon ; (d) focus visible : pixels de la zone différents avec et sans focus ; (e) un clic dans la zone donne le focus ; les touches sont ignorées pendant un glisser à la souris | 0 écart |
| EC31-ROUTE | MODULATION, un lien, clic sur CURVE : éditeur visible, dans l'ordre de tabulation ; Haut sur un point : la route publiée devient Custom avec le point modifié ; état de l'historique relevé (Undo enregistré ou non : constat, comparé à EC-43) | éditeur atteint et route modifiée au clavier : 0 écart ; Undo : relevé |
| ENG-LAY, ENG-VS, COV-R1, M1-APPLY | inchangés | PASS |

### E-06 — amendement du protocole : demande du propriétaire en cours d'étape (2026-11-30)

Demande : « Inspire toi des raccourcis clavier du synthétiseur Xfer Serum si possible ». Constat de recherche : Serum
n'a presque pas de raccourcis au clavier seul ; ses conventions sont des touches de modification à la souris
(Cmd / Ctrl + clic : valeur par défaut d'une commande ; Maj dans un graphe : ligne plate ou pas sur la grille ;
double-clic : ajouter ou retirer un point, déjà en place ici). Le clavier des flèches ci-dessus (déjà codé au moment de
la demande, selon le protocole enregistré) est conservé : c'est lui qui répond à EC-31, Serum n'a pas d'équivalent.

Ajouts inspirés de Serum, enregistrés ici avant d'être codés :

| ID | Mesure | Critère |
|---|---|---|
| SERUM-RESET | Cmd (macOS) ou Ctrl (Windows, Linux) + clic sur une commande continue (NEXUS, PLASMA) dont la valeur n'est pas la valeur par défaut | Valeur par défaut rétablie, aucun geste laissé ouvert ; Alt + clic (existant) inchangé |
| SERUM-FLAT | Dessin de BANK LAB : Maj + glisser de x1 à x2 | Tous les points parcourus prennent la hauteur du premier clic (ligne plate) ; sans Maj : dessin libre inchangé |

Non repris de Serum (hors périmètre de la finition, à proposer plus tard si souhaité) : grille aimantée, sélection
multiple de points, menu Flip, Maj + Alt + clic pour basculer une modulation en bipolaire.

**Suite (2026-12-03, R2-O, O-1i, décision du propriétaire)** : Maj + Alt + clic (Unipolar / Bipolar) et Alt + glisser
sur un bouton modulé (profondeur) sont repris de Serum ; la clause « Alt + clic (existant) inchangé » de SERUM-RESET ne
vaut plus que pour les boutons sans modulation. Critères MO-ALT-01 et MO-POL-01 :
[O-MODULATION/README.md](../O-MODULATION/README.md), section O-1i.

### E-06 — résultats Linux

Code : `ui/EngineeringView.cpp` (`WaveEditor` : focus, `keyPressed`, description accessible, Maj + glisser),
`ui/Components.cpp` (Cmd / Ctrl + clic). Test : `testR2EKeyboard`.

| ID | Résultat |
|---|---|
| EC31-BANK | **PASS** : 18 vérifications, 0 écart (ordre de tabulation, sélection, bornes, pas, Suppr, REVERT, APPLY SHAPE annulable, focus visible, focus au clic, touches ignorées pendant un glisser) |
| EC31-ROUTE | **PASS** : éditeur atteint, route passée en Custom au clavier. Relevé : **Undo enregistré et effectif** (« matrice : modification ») — à la différence de la courbe des LFO (EC-43) |
| SERUM-RESET | **PASS** : 6 commandes de PERFORMANCE, valeur par défaut rétablie, aucun geste ouvert |
| SERUM-FLAT | **PASS** : 20 points parcourus, 20 à la hauteur du premier clic ; sans Maj le tracé suit la souris |
| ENG-LAY, ENG-VS, COV-R1, M1-APPLY | PASS, inchangés |

Barrière Linux PASS (200 critères, seul échec AUT-02 connu). Captures : `e06/linux/`.

Déclaré : les essais portent sur les composants (touches et clics remis directement au composant), pas sur le clavier
physique ni sur VoiceOver (recette du propriétaire). Sur macOS, Ctrl + clic reste le clic droit (menu) : la convention
Serum y est Cmd + clic. Une clause du test SERUM-FLAT (hauteur minimale du premier clic) a été retirée avant le premier
envoi car elle dépendait de la géométrie de l'écran, pas du comportement ; le critère enregistré est inchangé.

### E-06 — résultats macOS (run 64, commit `9dcab0b`)

Barrière PASS (200 critères, seul échec AUT-02 connu). EC31-BANK (18 vérifications, 0 écart), EC31-ROUTE (Undo
enregistré et effectif), SERUM-RESET, SERUM-FLAT, ENG-LAY, ENG-VS, COV-R1, M1-APPLY : PASS. Captures : `e06/macos/`.
Rendu, touches et texte d'aide soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-06 — validation du propriétaire (2026-11-30, cases à cocher, sur capture macOS du run 64)

- Clavier de BANK LAB, Cmd / Ctrl + clic = défaut, Maj + glisser = ligne plate, texte d'aide cité dans le message :
  **« Oui, je valide »**. **E-06 clos.** EC-31 : partie R2-E traitée ; restent la recette VoiceOver et le clavier
  physique (propriétaire).
- Fonctions de Serum à reprendre dans les éditeurs de courbe (choix multiple) : **« Grille aimantée »**,
  **« Retourner la courbe »**, **« Déplacer plusieurs points »**. Ce sont des fonctions nouvelles : inscrites comme
  étape **E-08**, à cadrer (protocole, critères, maquette) avant tout code. Rien n'est commencé.
- Suite choisie : **libellés coupés sur PERFORMANCE** (EC-45), étape E-07.

## E-07 — libellés coupés dans AUTONOMOUS STATES (EC-45)

### Protocole et critère (enregistrés le 2026-11-30, avant toute mesure et toute modification)

Hypothèse à vérifier (lecture du peintre `r1Rows`) : hors lecture compacte, la colonne des clés vaut 40 % de la largeur
de l'afficheur, quelle que soit la longueur des clés ; sur une plaque étroite la clé est coupée et la valeur commence
aussitôt après.

| ID | Mesure | Critère |
|---|---|---|
| HUD-KEYS | Tous les afficheurs à lignes visibles (états d'autonomie, diagnostic, barre) dans les trois espaces, fenêtres 960 × 640, 1 180 × 760, 1 280 × 700, 1 440 × 900, 1 920 × 1 200 × Inspector ouvert / fermé × zooms 75, 100, 150 % ; état initial puis Drone armé (valeurs plus longues). Pour chaque ligne dessinée : largeur du texte de la clé contre la place que lui laisse la colonne (colonne − 16 px du témoin) ; valeur : largeur du texte contre la place restante (relevé) | Clés coupées : 0. Valeurs coupées : relevé (les points de suspension sont permis pour une valeur), nombre publié |

Étape 1 : mesure de l'état « avant » avec le peintre inchangé (constat). Étape 2 : correction, même mesure.

### E-07 — constat « avant » et résultats Linux

Constat (peintre inchangé, `e07/linux/e07-hud-cles-avant.csv`) : 360 afficheurs mesurés, 1 524 lignes ; **20 clés
coupées dans 10 afficheurs**, tous l'afficheur AUTONOMOUS STATES de PERFORMANCE à 176 px de large ; 2 valeurs coupées.
Hypothèse confirmée : colonne des clés fixée à 40 %.

Correction (`ui/r2/R2Hud.cpp`, `hudRowsKeyColumn`) : la colonne prend la largeur de la clé la plus longue (plus témoin
et marge), plafonnée à 60 %, sans descendre sous les 40 % du gabarit R1 quand la place suffit.

| ID | Résultat |
|---|---|
| HUD-KEYS | **PASS** : 60 configurations, 360 afficheurs, 1 524 lignes ; clés coupées **0** (20 avant). Relevé : valeurs coupées 12 (2 avant) |

Barrière Linux PASS (201 critères, seul échec AUT-02 connu).

Déclaré :

- **Contrepartie** : sur l'afficheur étroit, la place rendue aux clés est prise aux valeurs ; 12 valeurs sur 1 524 se
  terminent par des points de suspension (2 avant). Le critère enregistré le permet ; le nombre est publié.
- **Nouveau constat, non traité ici (EC-46)** : sur ce même afficheur étroit, le titre « AUTONOMOUS STATES » de la
  monture est coupé (« AUTONOMOUS STATE ») et touche la pastille de nature des données. Lu sur la capture
  `e07-perf-1180x760.png` ; non mesuré par HUD-KEYS (qui ne mesure que les lignes).

### E-07 — résultats macOS (run 65, commit `5040939`)

Barrière PASS (201 critères, seul échec AUT-02 connu). HUD-KEYS PASS : 360 afficheurs, 1 524 lignes, clés coupées 0 ;
relevé : 12 valeurs coupées (par exemple « never obser… » sur la ligne TRANSPORT de l'afficheur étroit). Captures :
`e07/macos/` (dont un agrandissement). EC-46 (titre de la monture) visible sur la même capture, non traité.
Rendu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-07 — validation du propriétaire (2026-11-30, cases à cocher, sur capture macOS agrandie du run 65)

Libellés entiers, une valeur en points de suspension sur le bloc étroit montrée et acceptée : **« Oui, je valide »**.
**E-07 clos, EC-45 clos.** Titre coupé de la monture (EC-46) : **« Oui, maintenant »** → étape E-07b.

## E-07b — titre de monture coupé (EC-46)

### Protocole et critère (enregistrés le 2026-11-30, avant mesure et avant modification)

Lecture du peintre (`mountChrome`) : le titre est dessiné sur toute la largeur de l'en-tête, puis les pastilles de
nature sont dessinées par-dessus à droite ; quand la place manque, les pastilles sont réduites à leur forme, mais rien
ne réserve la place du titre.

| ID | Mesure | Critère |
|---|---|---|
| HUD-TITLE | Mêmes 60 configurations et mêmes espaces que HUD-KEYS, tous les afficheurs à en-tête (`HudDisplay`, toutes variantes) : largeur du titre contre la place libre à gauche des pastilles (après leur réduction éventuelle) | Titres qui recouvrent une pastille ou sont coupés : 0. Moyen prévu : titre resserré horizontalement jusqu'à 80 % au plus ; en dessous, points de suspension (compté comme coupé). Relevé : nombre de titres resserrés |

Étape 1 : mesure « avant » (peintre inchangé). Étape 2 : correction, même mesure. Non mesurés par ce test : les
montures des éditeurs d'enveloppe et de courbe (`paintHudMount`), qui passent par le même code.

### E-07b — constat « avant » et résultats Linux

Constat (peintre inchangé) : 160 afficheurs à en-tête ; **10 titres plus larges que leur place**, tous « AUTONOMOUS
STATES » à 176 px ; tous rattrapables par un resserrement d'au moins 80 %.

Correction (`ui/r2/R2Hud.cpp`, `titleFit`, `mountChrome`) : le titre est limité à la place libre à gauche des
pastilles ; trop large, il est resserré horizontalement (80 % au plus bas), sinon terminé par des points de suspension.

| ID | Résultat |
|---|---|
| HUD-TITLE | **PASS** : 160 afficheurs ; 10 titres resserrés, 0 coupé, 0 sous une pastille |

Barrière Linux PASS (202 critères, seul échec AUT-02 connu). Capture : `e07/linux/e07b-perf-1180x760.png`.

Déclaré : le test lit la même règle de place que le peintre (`hudTitleFit`) ; il ne vérifie pas les pixels. Le rendu
est vérifié à la lecture de la capture. Les montures d'éditeurs d'enveloppe et de courbe passent par le même code et
ne sont pas mesurées.

### E-07b — résultats macOS (run 66, commit `65aef0a`)

Barrière PASS (202 critères, seul échec AUT-02 connu). HUD-TITLE PASS (160 afficheurs, 10 titres resserrés, 0 coupé) ;
HUD-KEYS PASS. Capture agrandie : `e07/macos/e07b-perf-1180x760-agrandi.png` (titre entier, séparé de la pastille).
Rendu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-07b — validation du propriétaire (2026-11-30, cases à cocher, sur capture macOS agrandie du run 66)

Titre de monture entier et séparé de la pastille : **« Oui, je valide »**. **E-07b clos, EC-46 clos.**
Suite choisie : **fonctions Serum demandées** (E-08 : grille aimantée, retournement de courbe, déplacement de
plusieurs points), à cadrer avec maquette avant tout code.

## E-08 — fonctions de l'éditeur de courbe à points reprises de Serum (demande du propriétaire)

### Décisions du propriétaire (2026-11-30, cases à cocher) et critères (enregistrés avant toute modification du code)

- Grille : **« Alt tenu = aimanté, comme Serum »** (grille 8 × 8 dessinée ; sans Alt, déplacement libre inchangé).
- Retourner : **« Menu clic droit + touches »** (touches V et H ; rien de nouveau à l'écran).
- Plusieurs points : **« Tirer un cadre, comme Serum »** (puis déplacer un des points ; Cmd / Ctrl + A au clavier).

Périmètre : `PointCurveEditor` (forme CUSTOM des LFO, courbe des routes), 8 points au plus. Tout se fait dans
l'éditeur avant la validation existante (`onCommit`) : `source/` et `plugin/` inchangés. Conséquence annoncée au
propriétaire : la courbe des LFO reste hors de l'historique (EC-43, inchangé) ; celle des routes y entre.
Le texte d'infobulle validé n'est pas changé. Textes nouveaux soumis au propriétaire : entrées de menu
« Flip Vertical », « Flip Horizontal », « Select All Points ». Rendu nouveau (grille, cadre de sélection, points
sélectionnés) : proposé, validé seulement sur capture macOS. Il n'y a pas de maquette séparée : le comportement a été
choisi par cases à cocher, le rendu est jugé sur le code réel avant clôture.

| ID | Mesure (composant seul, unipolaire et bipolaire) | Critère |
|---|---|---|
| SERUM-GRID | Alt + glisser d'un point intérieur vers une position quelconque : x et y relâchés ; sans Alt : mêmes gestes | Avec Alt : x multiple de 1/8, y sur la grille (1/8 de la hauteur), point toujours strictement entre ses voisins ; sans Alt : position libre (celle de la souris) ; une validation par geste |
| SERUM-FLIP | Touches V et H, et fonctions du menu ; contenu du menu | V : y → 1 − y (unipolaire) ou − y (bipolaire), x inchangés ; H : x → 1 − x, ordre inversé, extrémités à 0 et 1 ; deux retournements = courbe d'origine ; une validation par retournement ; le menu contient les trois entrées |
| SERUM-MULTI | Cadre tiré sur deux points intérieurs ; glisser de l'un ; glisser au-delà d'un voisin ; clic dans le vide ; Cmd / Ctrl + A puis Haut | Le cadre sélectionne exactement les points qu'il contient, sans validation ; les points sélectionnés se déplacent du même écart ; x strictement croissants, extrémités fixes en x, nombre de points inchangé ; butée commune à 0,01 du voisin (écart entre points sélectionnés conservé) ; une validation au relâchement ; clic dans le vide : sélection vidée ; Cmd / Ctrl + A : tous sélectionnés, Haut les monte tous de 0,01 |
| EC31-KB, EC31-ROUTE, ENV-11, PB-02d, BEZEL-ID | inchangés | PASS |

Relevé (pas un critère) : après un retournement dans MODULATION, Undo effectif ou non.

### E-08 — résultats Linux

Code : `ui/CurveEditors.h`, `ui/CurveEditors.cpp` (`PointCurveEditor` : grille, `flip`, `contextMenu`, sélection
multiple, `moveGroup`). Test : `testR2ECurveSerum`.

| ID | Résultat |
|---|---|
| SERUM-GRID | **PASS** : 10 vérifications (unipolaire et bipolaire), 0 écart |
| SERUM-FLIP | **PASS** : 10 vérifications, 0 écart |
| SERUM-MULTI | **PASS** : 20 vérifications, 0 écart |
| EC31-KB, EC31-ROUTE, ENV-11, PB-02d, BEZEL-ID, M1-APPLY | PASS, inchangés |

Relevé : après un retournement d'une courbe de route dans MODULATION, Undo effectif (route d'avant rétablie).
Barrière Linux PASS (205 critères, seul échec AUT-02 connu). Captures : `e08/linux/`.

Déclaré :

- Les essais portent sur le composant (événements remis directement), pas sur la souris ni le clavier physiques. Le
  menu du clic droit n'est pas ouvert par le test : son contenu et les fonctions qu'il appelle sont vérifiés, pas son
  affichage (recette du propriétaire).
- Alt + glisser : si aucune ligne de grille ne se trouve entre les deux voisins du point, la butée habituelle
  s'applique et le point n'est pas sur la grille en x (cas non couvert par le critère, comportement choisi).
- En glisser de groupe avec Alt, c'est le point saisi qui se cale ; les autres gardent leur écart avec lui.
- Touches ajoutées au-delà des décisions cochées : Échap vide la sélection ; avec plusieurs points sélectionnés, Haut /
  Bas les déplacent tous et Cmd / Ctrl + Gauche / Droite aussi (même logique que pour un point).
- Une vérification du test était trop faible à la première écriture (elle ne pouvait pas échouer) ; resserrée avant
  l'envoi, résultat inchangé.
- Courbe des LFO : hors de l'historique comme avant (EC-43, non mesuré de nouveau ici).

### E-08 — résultats macOS (run 67, commit `a8ecf69`)

Barrière PASS (205 critères, seul échec AUT-02 connu). SERUM-GRID (10 vérifications), SERUM-FLIP (10), SERUM-MULTI
(20) : PASS, 0 écart. Le relevé « Undo après retournement » n'est publié que dans le journal Linux (ligne
d'information, non reprise dans les résultats macOS). Captures : `e08/macos/`.
Rendu, touches et textes de menu soumis au propriétaire ; aucune validation inscrite avant sa réponse.

### E-08 — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 67)

- Grille avec Alt, retournements, sélection de plusieurs points, rendu et trois textes de menu : **« Oui, je valide »**.
- Touches ajoutées hors décisions (Échap ; flèches sur la sélection) : **« Oui, on les garde »**.

**E-08 clos.** Suite choisie : **bilan du lot R2-E**.

## E-09 — régression de vitesse d'affichage introduite par E-05 (GS-01)

### Erreur de méthode déclarée (2026-11-30)

Chaque passage macOS du banc ARCH-UI-04-R2-B2 produit une campagne GC-01 en deux alternances
(`GC01/macos/runN-sha/gc01-campagne.txt`). **Je ne l'ai pas lue entre les runs 57 et 67** : je ne contrôlais que la
barrière, qui ne contient pas GC-01. Le bilan d'étape écrit avant cette section affirmait « GC-01 non mesuré depuis
R2-D » : **c'est faux**, la mesure existait à chaque passage ; elle n'était pas lue. Le bilan est corrigé ci-dessous.

### Constat (campagnes à deux alternances, règle des dépassements reproductibles, CE-B2-10)

| Runs | Étape | GS-01 |
|---|---|---|
| 56 à 62 | E-01 à E-04 | NON CONCLUANT, **0** dépassement reproductible |
| 63 à 67 | à partir de E-05 | **ECHEC** : 4 à 5 dépassements reproductibles, tous sur **ENG-2** (MODULATION) et **ENG-7** (MIDI LEARN), plus ENG-1@75 une fois (run 63). Run 67 : ENG-2@100 rapport médian 2,45 (garanti 1,95) ; ENG-7@100 1,97 (garanti 1,90) |

Le fichier `gc01-verdicts.txt` (règle v3 de la pire série) affichait déjà ECHEC aux runs 59, 61, 62 (ENG-8, ENG-1)
sans dépassement reproductible ; c'est la campagne qui fait foi (PERF-FINAL).

### Cause (mesure locale Linux, banc `rapide`, médianes en ms, `e09/linux/`)

| Variante du cadre des listes vides | ENG-2 @75 / 100 / 150 | ENG-7 @75 / 100 / 150 | ENG-3 (témoin) @100 |
|---|---|---|---|
| E-05 tel que validé (fond translucide + contour) | 9,5 / 8,0 / 8,7 | 10,8 / 7,7 / 8,3 | 7,4 |
| Contour seul | 5,7 / 6,0 / 7,0 | 5,5 / 6,0 / 6,9 | 8,4 |
| Aucun cadre | 6,4 / 6,0 / 7,1 | 5,3 / 6,0 / 6,8 | 8,5 |

Le fond translucide peint sur toute la zone de liste coûte l'essentiel ; le contour seul ne coûte rien de mesurable.

### Correction proposée et critère (enregistrés avant modification)

Correction : **contour seul** (le fond assombri est retiré). Changement d'un rendu validé : soumis au propriétaire sur
capture macOS. Message d'aide inchangé.

| ID | Mesure | Critère |
|---|---|---|
| GS-01 (campagne) | Campagne macOS **cinq alternances** (`[gc01-campagne]`) sur le commit de la correction | 0 dépassement reproductible sur ENG-2 et ENG-7 ; statut GS-01 publié tel quel. Tout autre dépassement reproductible : analysé et soumis au propriétaire |
| ENG-EMPTY, barrière | inchangés | PASS |

### E-09 — résultats

Linux (banc `rapide`, `e09/linux/gc01-summary-fix.csv`) : ENG-2 @75 / 100 / 150 = 6,0 / 6,4 / 8,4 ms ; ENG-7 = 6,0 /
6,1 / 7,7 ms (témoin ENG-3 : 7,6 / 8,9 / 9,8). Barrière PASS (205 critères), ENG-EMPTY PASS.

macOS, **campagne à cinq alternances** (run 68, commit `e639970`, `e09/macos/gc01-campagne.txt`) :

| Statut | Résultat |
|---|---|
| GS-01 | NON CONCLUANT, **0 dépassement reproductible** (5 à 4 aux runs 63 à 67). ENG-2 et ENG-7 : seuls ENG-7@75 (médian 1,28) et ENG-2@150 (1,20) restent non concluants. **Critère de E-09 tenu** |
| GS-06 | NON CONCLUANT, 0 dépassement reproductible |
| GS-05 (mémoire) | médian 1,19, garanti 1,15, extrême 1,27 (seuil 1,25) : non concluant par la valeur extrême seule ; EC-44 inchangé |
| GS-02, GS-03 | PASS |

Relevé, non traité ici : séries non concluantes à médian ≥ 1,4 sur ENG-0, ENG-8 (réserve DB2-14) et **ENG-1** (CROSS
NETWORK, hors réserve : médian 1,53 à 75 %, garanti 1,19). Le fichier `gc01-verdicts.txt` (règle v3 de la pire série)
affiche ECHEC sur ENG-1@75 ; la règle de la campagne (dépassements reproductibles) fait foi (PERF-FINAL).
Barrière macOS PASS. Rendu du cadre (contour seul) : captures `e09/macos/`, soumis au propriétaire.

### E-09 — validation du propriétaire (2026-11-30, case à cocher, sur captures macOS du run 68)

Cadre des listes vides en contour seul : **« Oui, je valide »** (remplace le rendu « fond + contour » validé en E-05).
**E-09 clos.** Restent pour la clôture du lot : WS-E06 (DIAGNOSTICS), séries ENG-1 non concluantes (relevé),
36 afficheurs à cadre plat (DB2-12 B), décision du propriétaire.

## E-10 — DIAGNOSTICS sans valeur inventée (WS-E06, INV-11)

### Protocole et critères (enregistrés le 2026-11-30, avant mesure et avant toute modification)

Lecture du code (`EngineeringView::refreshDiag`) : les lignes viennent de la télémétrie du moteur. Une partie est écrite
par `prepare()` (fréquences, K, T2, latence de décimation), une autre à chaque fin de bloc audio (autorisation, source,
verrou Panic, transport, compteurs). **Avant `prepare()` ou avant le premier bloc, la télémétrie contient ses valeurs
initiales** (K = 1, T2 = 0, autorisation accordée, source 1), qui ne sont pas des mesures. Les fréquences et la charge
CPU sont déjà traitées (INT-10). Hypothèses à vérifier : K, T2 et la latence de décimation s'affichent en chiffres avant
préparation ; l'autorisation affichée peut contredire l'état du moteur (`autonomyAuthorized()`, celui de la barre)
tant qu'aucun bloc n'a été publié.

| ID | Mesure (HUD Diagnostic et texte accessible, mêmes règles) | Critère |
|---|---|---|
| DIAG-NOINV | Scénarios : S0 éditeur ouvert, processeur **non préparé** ; S1 préparé, aucun bloc ; S2 préparé, 20 blocs traités ; S3 état restauré portant un armement (autorisation retirée par la restauration), aucun bloc ; S4 = S3 puis 20 blocs. Pour chaque scénario, lignes Fs, K, T2, latence, CPU, autorisation, source, transport, compteurs, journal TA | (a) sans préparation : aucune valeur chiffrée issue de `prepare()` (Fs, K, T2, décimation) ; marque « not prepared » ; (b) la ligne d'autorisation (accordée / retirée) égale `autonomyAuthorized()` dans les cinq scénarios ; (c) avant le premier bloc publié, la source et le verrou Panic portent la marque « no audio block processed » ; (d) après des blocs (S2, S4) : valeurs chiffrées présentes, Fs égale à la fréquence de préparation, latence égale à `getLatencySamples()` ; (e) le texte accessible suit (a) à (c) |
| WS-E06 (présence) | Lignes affichées | Autorisation, transport, compteurs de sûreté (non-finite, garde +30 dBFS, borne PM, limiteur, ELP, événements perdus, Panic) et journal TA présents dans les cinq scénarios |

Étape 1 : mesure « avant ». Étape 2 : correction dans `ui/` seulement (marques existantes, validées : « not prepared »,
`kTelNoBlock` « no audio block processed »), même mesure.

### E-10 — constat « avant » et résultats Linux

Constat (`e10/linux/e10-avant.txt`, captures `*-avant.png`) : DIAG-NOINV **12 écarts sur 30**. Toutes les hypothèses
confirmées : sans préparation, « K 1 », « T2 0.0000 engine samples exact integer », « decimation 0 » ; avant le premier
bloc, « source new instance » ; **après restauration d'un état armé et avant tout bloc, DIAGNOSTICS affichait
AUTHORIZED alors que le moteur (et la barre) avaient retiré l'autorisation**. WS-E06 (présence) : déjà PASS.

Correction (`ui/EngineeringView.cpp`, `refreshDiag`) : marque « — (not prepared) » pour K, T2 et la décimation tant que
la fréquence hôte n'est pas publiée ; autorisation lue sur le moteur (`autonomyAuthorized()`, même source que la
barre) ; source et verrou Panic remplacés par « (no audio block processed) » tant qu'aucun bloc n'est publié ; qualité
lue sur le réglage de l'instance. Aucun texte nouveau (marques déjà validées).

| ID | Résultat |
|---|---|
| DIAG-NOINV | **PASS** : 30 vérifications, 0 écart (12 avant) |
| WS-E06 | **PASS** : lignes requises présentes dans les 5 scénarios |
| TEL-INV, M1-APPLY | PASS après mise à jour déclarée (ci-dessous) |

Barrière Linux PASS (207 critères, seul échec AUT-02 connu).

Déclaré :

- **Inventaire de télémétrie mis à jour** (`B2-06-TELEMETRY-INVENTORY.csv`) : lignes `EngineeringView.cpp;autonomyAuthorized`
  et `EngineeringView.cpp;quality` retirées, ces deux valeurs n'étant plus lues dans la télémétrie mais sur le
  processeur. Premier passage de TEL-INV en échec pour cette raison, avant la mise à jour.
- **M1-APPLY** a échoué au premier passage : la correction avait déplacé la parenthèse du littéral
  « )\nCPU load » enregistré au complément de micro-texte ; le littéral est rétabli à l'identique.
- Le test lit les données du HUD et le texte accessible, pas les pixels. La couleur jaune de la ligne d'autorisation
  (« warn ») est inchangée dans les deux états, comme avant la correction.

### E-10 — résultats macOS (run 69, commit `46d5199`)

Barrière PASS (207 critères, seul échec AUT-02 connu). DIAG-NOINV (30 vérifications, 0 écart), WS-E06, TEL-INV,
M1-APPLY : PASS. GC-01 (deux alternances) : GS-01 et GS-06 non concluants, **0 dépassement reproductible** ; GS-05
dans le seuil. Captures : `e10/macos/` (S0 non préparé, S3 état armé restauré). Soumis au propriétaire.

### E-10 — validation du propriétaire (2026-11-30, cases à cocher, sur captures macOS du run 69)

DIAGNOSTICS corrigé : **« Oui, je valide »**. **E-10 clos, WS-E06 tenu.** Suite choisie : **36 afficheurs à cadre plat**
(DB2-12 B), mémoire mesurée avant et après.

## E-11 — sortie de DB2-12 option B : monture R1 à surface bornée (EC-26)

### Contexte, protocole et critères (enregistrés le 2026-11-30, avant toute modification et toute mesure)

Option B (DB2-12, clause A-4, 2026-11-28) : cadre 0.4.1 plat sur trois panneaux pleine page (réseau d'ENG-0, éditeur
de banque d'ENG-3, HUD Diagnostic d'ENG-8) ; 36 occurrences hors R1 (COV-R1, lot « DB2-12 B »). Sortie prévue à R2-E :
« surface des montures bornée ou GS-01 PASS, sinon nouvel arbitrage ». Historique (GC01/README §13) : avec la monture
R1, ENG-8 coûtait ×6 et le surcoût mémoire ×1,24 ; le résidu d'ENG-8 sous option B vient du contenu du HUD, pas du cadre.

Lecture de `draw::hudFrame` : les parties dont le coût suit la **surface** sont le dégradé du biseau (rectangle plein),
le relief, le joint carbone, le dégradé radial du verre et le reflet (32 % de la hauteur). Rails, encadrement intérieur,
vignettage et repères d'angle suivent le **périmètre**.

Proposition (rendu proposé, validé seulement sur capture macOS) : `draw::hudFrameBounded`, même dessin que la monture
R1, à trois différences près : biseau, relief et joint peints en **anneaux** (pourtour seul) ; verre en **teinte unie**
(mélange cœur / bord) au lieu du dégradé radial ; reflet limité à **48 px** de haut. Peinte directement (pas d'image en
cache : aucune mémoire ajoutée). Appliquée aux trois panneaux à la place du cadre plat ; l'éditeur de banque reçoit le
cadre seul, sans bande d'en-tête (il n'en avait pas en 0.4.1 ; écart déclaré au propriétaire).

| ID | Mesure | Critère |
|---|---|---|
| COV-R1 | Familles Cybernetic HUD | 720 / 720 au rendu R1 ; lot « DB2-12 B » vide (bank-editor compté R1 avec le cadre seul : déclaré) |
| GS-01 (campagne) | macOS, cinq alternances, commit de la modification | 0 dépassement reproductible ; ENG-0, ENG-3, ENG-8 publiés |
| GS-05 | même campagne | Rapport médian ≤ 1,25 (seuil) **et** surcoût médian au plus 2 MiB au-dessus du run 68 (109,78 MiB) |
| BEZEL-ID, HUD-TITLE, HUD-KEYS, ENG-LAY | inchangés | PASS |
| Information | Banc local Linux, ENG-0/3/8 aux trois zooms, avant et après | Relevé |

Si GS-01 ou GS-05 n'est pas tenu : retour au cadre plat et nouvel arbitrage du propriétaire (pas de requalification).

### E-11 — résultats : critère non tenu, retour au cadre plat (2026-11-30)

Linux (`e11/linux/`) : COV-R1 Cybernetic HUD 720 / 720, barrière PASS ; banc local trop bruité pour conclure (même code :
écarts de 3 à 8 ms d'un essai à l'autre), écart apparent de +1 à +4 ms sur ENG-0, ENG-3, ENG-8. Une optimisation
appliquée avant l'envoi : graduations des rails dessinées en rectangles.

macOS, **campagne à cinq alternances** (run 70, commit `6795a65`, `e11/macos/gc01-campagne.txt`) :

| Critère | Résultat |
|---|---|
| COV-R1 | Cybernetic HUD 720 / 720 (tenu) |
| GS-01 | **ECHEC** : 3 dépassements reproductibles, tous ENG-8 : ×3,54 (75 %), ×4,27 (100 %), ×4,55 (150 %) ; ENG-0 ×1,64 à ×2,04 et ENG-3 ×1,28 à ×2,05, non concluants (**non tenu**) |
| GS-05 | médian ×1,25, extrême ×1,38 ; surcoût médian 117,70 MiB, soit **+7,9 MiB** sur le run 68 (limite +2 MiB) (**non tenu**) |
| Barrière | PASS |

Le travail RealtimeSanitizer du workflow ARCH-G4 a été annulé au premier passage sans exécuter une seule étape
(incident de machine, ne compile pas l'interface) ; relancé seul.

**Conséquence appliquée, conformément au protocole** : retour exact au code d'avant E-11 pour `ui/` et le test de
couverture (cadre plat sur les trois panneaux, Cybernetic HUD 684 / 720) ; pas de requalification. Le dossier EC-26
revient au propriétaire. Constat utile pour sa décision : même en limitant la surface des dégradés, ENG-8 reste
largement hors seuil sur macOS ; la cause précise (primitive coûteuse sous CoreGraphics, ou repeinte pleine page à
chaque rafraîchissement du HUD Diagnostic) n'est pas isolée.
Relance du travail RealtimeSanitizer sur `6795a65` : **succès** (incident de machine confirmé).

### E-11 — décision du propriétaire (2026-11-30, case à cocher)

Question posée après le retour au cadre plat, capture macOS du cadre essayé à l'appui : **« Garder le cadre plat »**
(options non retenues : chercher encore ; nouveau cadre sauf DIAGNOSTICS). Le cadre plat devient une **exception
définitive** au style R1 pour les trois panneaux pleine page d'ENGINEERING (réseau d'ENG-0, éditeur de banque d'ENG-3,
HUD Diagnostic d'ENG-8). **EC-26 clos par décision du propriétaire. E-11 clos.**

Conséquence déclarée dans le test de couverture (`tests/wrapper/CoverageTests.cpp`, texte seulement) : le motif des
36 occurrences devient « cadre plat définitif (décision du propriétaire du 2026-11-30, E-11) » et leur lot « aucun
(DB2-12 B, exception definitive) » (sans accent : la ligne de résultat est en ASCII) au lieu de « R2-E (DB2-12 B) ». Familles et dénominateurs inchangés (684 / 720).

Erreur déclarée (commit `0849bbc`) : le nouveau motif du test de couverture contenait la séquence `\xa9` suivie de la
lettre « f » ; clang (macOS) la lit comme une séquence hexadécimale trop longue et refuse de compiler (runs ARCH-G4 et
R2-B2 de `0849bbc` en échec à la compilation) ; GCC (Linux) ne donnait qu'un avertissement. Corrigé en coupant la
chaîne ; recherche dans `ui/`, `tests/`, `plugin/` : aucune autre occurrence.

## Correction apportée par la revue des réserves (2026-11-30)

E-03 déclarait « trois libellés nouveaux (NETWORK, STATE, TOOLS), hors référentiel de micro-texte ». **C'est faux** :
les cinq noms de groupes sont des entrées P1 validées du référentiel (`eng.group.network`, `.modulation`, `.banklab`,
`.state`, `.tools`, LAB-A08), et le code affiche exactement ces libellés. Reste à faire (EC-27) : les lire dans le
référentiel au lieu de les écrire en dur, et retirer leur exemption du test B204-APPLY.

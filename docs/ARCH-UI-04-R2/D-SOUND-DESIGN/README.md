# ARCH-UI-04-R2-D — SOUND DESIGN (Adaptive Engine Workspace, DA-A09)

Lot ouvert le 2026-11-29 sur ordre du propriétaire (« Continue », après la clôture de R2-C). Règles du lot : critères
enregistrés et versés avant mesure ; ajouts au Design System « proposés » jusqu'à validation du propriétaire sur capture
macOS ; DSP FINAL LOCK (`git diff d2d08ac -- source/` vide, `plugin/` inchangé) ; `known_failures` non modifié.

## Plan

| Étape | Contenu | Critères | État |
|---|---|---|---|
| D-00 | Ce plan ; critères de D-01 enregistrés avant mesure | — | Fait |
| D-01 | **PB-02d** (défaut majeur, EC-18) : gestes de l'éditeur d'enveloppe toujours refermés | ENV-11, PB-02d | **Fait** (`3b82ff2`) : ENV-11 PASS, PB-02d NON REPRODUIT, Linux et macOS (run 47) |
| D-02 | État des lieux mesuré de SOUND DESIGN face à WS-S01 à WS-S10, sans changer le rendu ; pièces pour les décisions du propriétaire | constat (SD-INV) | **Fait sous Linux** : constat ci-dessous ; décisions du propriétaire demandées |
| — | Décisions du propriétaire d'après D-02 (répartition par contexte, WS-S08) | — | **Fait** (2026-11-29, ci-dessous) |
| D-03 | Prototype géométrique de la répartition adaptative (fonction pure, mesurée sans changer le rendu) et maquette pour validation avant tout code de production | SD-PT01, SD-PT01-INV, SD-PT01-NEED | **Fait** (`ff5892a`) : Linux et macOS (run 49) identiques ; maquettes validées par le propriétaire (2026-11-29) |
| D-04 | Répartition de production : NEED-T en trois colonnes à partir de 1 080 px, SOLO en dessous, colonne en cours choisie par clic, changement différé après le geste | SD-PT02, SD-LAY, WS-S05, S07, S08, SD-FOCUS, SD-SOLO-NAV, SD-RESIZE | **Fait** (`1dcded5`) : macOS PASS (run 50), validé par le propriétaire sur captures macOS (2026-11-29) |
| D-05 | Changements de type et de mode : commandes conservées, aucune recomposition pendant un geste | SD-TYPE (constat), SD-TYPE-K (WS-S05), SD-TYPE-GEST (WS-S02) | **Fait** (`c747b70`) : Linux et macOS (run 51) PASS |
| D-06 | Paramètres conditionnels (WS-S04) : constat, décision du propriétaire | SD-COND (constat) | **Fait** : WS-S04 amendé par le propriétaire (2026-11-29) |
| D-07 | EC-42 (coût de rendu), WS-S01, WS-S03, EC-24, EC-31 (partie LFO), onglets locaux en R1, partage de la place en trop | BEZEL-ID, MOUNT-TAB, WS-S01, WS-S03, SD-R1, EC31-KB, SD-SHARE | **Fait** : macOS PASS (runs 53 à 55) ; **lot clos par le propriétaire le 2026-11-30** |
| — | Sans objet (lot clos) (contexte, ancrage, ordre moteur, conditionnels, éditeurs de courbes ; EC-24 segment PH QUANT, EC-31 équivalent clavier des éditeurs à points) | WS-S01 à S10, CD-07, CD-08 | À définir |

Hors périmètre : modes de l'Inspector (R2-E), moteur 3D du Core (ARCH-UI-05).

## D-01 — critères enregistrés avant mesure

État de départ : PB-02d REPRODUIT (B2-01, et à chaque run depuis) : la destruction de l'éditeur pendant le glisser
d'une poignée d'enveloppe laisse un geste hôte ouvert ; l'Undo de la session se bloque.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| **ENV-11** | Gestes de l'éditeur d'enveloppe toujours refermés, pour les cinq poignées (dont la poignée decay/sustain, qui ouvre deux gestes). (a) Destruction de l'éditeur pendant un glisser : 0 geste hôte ouvert, débuts = fins, et l'édition suivante dans un nouvel éditeur fait **1 transaction Undo**. (b) Masquage pendant un glisser (changement d'espace ou de sous-onglet) : 0 geste ouvert dès le masquage ; le relâchement tardif n'émet aucune fin en double. (c) Changement d'enveloppe affichée (`setEnvelope`) pendant un glisser : gestes de l'ancienne enveloppe refermés, aucun geste ouvert sur la nouvelle. (d) Glisser normal : débuts = fins, 1 transaction Undo par geste (inchangé) | O | AUTO |
| PB-02d | Le test de reproduction devient une assertion : NON REPRODUIT exigé | O | AUTO |

## D-01 — PB-02d corrigé (ENV-11) — résultats Linux

Cause : l'éditeur d'enveloppe ne refermait ses gestes hôte qu'au relâchement de la souris. Correction
(`ui/CurveEditors.*`, `ui/SoundDesignView.cpp`) : fermeture unique (`closeGesture`) appelée au relâchement, à la
destruction, au masquage de l'espace (`cancelGestures`), au changement de sous-onglet et au changement d'enveloppe.
`source/` et `plugin/` inchangés.

| ID | Résultat |
|---|---|
| ENV-11 | **PASS** : 25 cas (5 poignées × destruction, changement d'espace, de sous-onglet, d'enveloppe, glisser normal), 5 cas à deux gestes (decay/sustain) ; 0 geste ouvert, 0 fin en double, débuts = fins, 1 transaction Undo par geste |
| PB-02d | **PASS** (assertion) : NON REPRODUIT ; édition suivante : 1 transaction Undo |

Contre-épreuve : correction retirée pour le masquage et le changement d'enveloppe, le test échoue (15 cas sur 25 :
geste ouvert à la coupure, fin tardive). Le test détecte donc bien le défaut. Barrière Linux PASS (155 critères, seul
échec AUT-02 connu).

Non couvert : l'éditeur de courbe à points n'ouvre aucun geste hôte (validation au relâchement) ; une destruction
pendant son glisser abandonne la modification en cours, sans geste ouvert.

## D-02 — état des lieux de SOUND DESIGN — protocole enregistré avant mesure

But : mesurer l'écran actuel (hérité de la 0.4.1), sans rien changer au rendu, pour préparer les décisions du
propriétaire. **Aucun seuil n'est jugé ici** : c'est un constat.

| ID | Mesure | Nature |
|---|---|---|
| SD-INV | Pour chaque onglet (ENGINES, PROCESS, MODULATION) × chaque sous-contexte × fenêtres 1 440 × 900, 1 180 × 760 et 960 × 640 × Inspector ouvert et fermé, zoom 100 % : pour chaque zone défilante visible, hauteur visible, hauteur du contenu utile (bas de la dernière commande visible), **défilement nécessaire** (px) et **vide** sous le contenu (px) ; largeur du contenu contre largeur visible (défilement horizontal) ; nombre de commandes visibles sans défiler sur le total de la zone. Table publiée : `d02/sd-inventaire-<plateforme>.csv` ; synthèse par onglet et fenêtre | Constat (information), AUTO |
| — | Captures des trois onglets à 1 440 × 900 et 960 × 640 (`d02-sound-*.png`) | Pièces pour le propriétaire |

Rapprochement avec WS-S06 (réglages liés rapprochés), WS-S07 (pas de défilement horizontal au nominal), WS-S08
(défilement vertical seul au minimum) et WS-S10 (pas de grande zone vide face à un défilement évitable) : fait dans
l'analyse, après la mesure.

## D-02 — constat (Linux, préréglage initial, zoom 100 %)

Pièces : `d02/linux/d02-sd-inventaire.csv` (216 mesures de zones), `d02-sd-synthese.csv`, six captures.

| Fenêtre | ENGINES : commandes hors vue (sur 168 mesurées dans 6 sous-contextes) | Pire défilement d'une zone | La vue entière dépasse la fenêtre |
|---|---|---|---|
| 1 440 × 900, sans Inspector | 14 | 446 px (CROSS, BUS / CROSS AUDIO) | non |
| 1 440 × 900, Inspector | 29 | 946 px | non |
| 1 180 × 760, sans Inspector | 33 | 564 px | 22 px en hauteur |
| 1 180 × 760, Inspector | 50 | 1 064 px | **210 px en largeur**, 32 px en hauteur |
| 960 × 640, sans Inspector | 50 | 1 064 px | **130 px en largeur**, 152 px en hauteur |
| 960 × 640, Inspector | 50 | 1 064 px | **430 px en largeur**, 152 px en hauteur |

Lecture face aux exigences :

- **WS-S07** (pas de défilement horizontal au nominal, Inspector ancré) : tenu à 1 440 × 900.
- **WS-S08** (au minimum, Inspector fermé : défilement vertical seul) : **non tenu**. À 960 × 640 la vue garde sa
  taille minimale héritée et défile dans les deux sens (130 px en largeur) ; la colonne FM est coupée à droite.
- **WS-S10** (pas de grande zone vide face à un défilement évitable) : **non tenu**. En ENGINES, dans 5 sous-contextes
  sur 6 dès que l'Inspector est ouvert (1 sur 6 sans Inspector à 1 440 × 900), une colonne défile pendant qu'une
  autre a plus de 100 px de vide. Les trois colonnes ont toujours la même largeur (un tiers), quel que soit leur
  contenu : WT XYZ occupe 6 commandes dans une colonne de 760 px de haut, FM OP1 en occupe 15 et remplit la sienne (elle déborde dès que l'Inspector est ouvert).
- **WS-S06** (réglages liés rapprochés) : à juger sur captures par le propriétaire.
- MODULATION : aucun défilement à 1 440 × 900 ; 60 px (ENVELOPES) dès 1 180 × 760 avec Inspector.
- PROCESS : aucun défilement de zone avec le préréglage initial.

Limites déclarées : mesure faite sur le préréglage initial seulement (filtres et destructions sur Off : PROCESS ne
montre que 10 commandes ; avec des algorithmes actifs les colonnes s'allongent) ; zoom 100 % seulement ; Linux
(confirmation macOS avec le prochain run).

D-01, macOS (run 47, `3b82ff2`) : barrière PASS ; ENV-11 PASS (25 cas) ; PB-02d NON REPRODUIT ; GC-01 : aucun dépassement reproductible.

## Décisions du propriétaire (2026-11-29, cases à cocher, sur captures Linux de l'écran hérité)

| Question | Réponse |
|---|---|
| Petite fenêtre : l'écran est coupé à droite, défilement gauche-droite | « Tout tenir en largeur » : plus de défilement horizontal ; défilement vertical seul admis (WS-S08 devient une exigence du lot) |
| Trois colonnes égales, WT et CROSS à moitié vides, FM pleine | « La colonne en cours s'agrandit » : le moteur en cours d'édition prend plus de place, les deux autres restent visibles en plus étroit ; jamais de redistribution pendant un geste (WS-S02), changement de contexte par action explicite seulement (WS-S01) |

Ces réponses fixent une direction, pas un rendu : la maquette de D-03 sera soumise au propriétaire sur capture macOS
avant le code de production.

## D-03 — prototype géométrique de la répartition adaptative — protocole enregistré avant mesure

But : choisir sur mesures la règle de largeur des trois colonnes, **sans changer le rendu de production**. Fonction
pure `computeSoundColumns` (`ui/SoundLayout.h`) : largeur disponible, colonne en cours, règle → trois largeurs. Les
hauteurs nécessaires sont lues sur les panneaux réels (`preferredHeight` à la largeur candidate), dans l'éditeur réel.

Règles comparées (la somme des largeurs et des écarts vaut toujours la largeur disponible : **aucun défilement
horizontal par construction**, décision du 2026-11-29) :

| Règle | Colonne en cours | Deux autres colonnes |
|---|---|---|
| EQ (héritée, référence) | un tiers | un tiers chacune |
| F50 | 50 % | 25 % chacune |
| F60 | 60 % | 20 % chacune |

Garde-fou commun à F50 et F60 : une colonne étroite ne descend pas sous 204 px (deux NEXUS S côte à côte ou une liste
de 168 px, marges et barre de défilement comprises) ; si la largeur ne le permet pas, la règle retombe sur EQ.

| ID | Mesure | Nature |
|---|---|---|
| SD-PT01 | Pour 1 440 × 900, 1 180 × 760 et 960 × 640 × Inspector ouvert et fermé (zoom 100 %, largeur logique réelle, sans minimum de vue) × onglets × sous-contextes × chaque colonne prise comme colonne en cours × chaque règle : dépassement vertical de chaque colonne (px), onglets locaux qui ne tiennent pas dans la largeur de la colonne. Synthèse par règle et fenêtre : cas où la colonne en cours défile, cas où une colonne étroite défile, pire dépassement, onglets locaux trop larges. Tables : `d03/sd-pt01-<plateforme>.csv`, `sd-pt01-synthese-<plateforme>.csv` | Constat, AUTO |
| SD-PT01-INV | Invariants de la fonction pure, toutes règles : somme des largeurs + écarts = largeur disponible ; aucune largeur sous 204 px quand la largeur disponible le permet (≥ 3 × 204 + écarts) ; EQ identique à la répartition de production actuelle | O | AUTO |

Aucun seuil n'est jugé sur SD-PT01 : la règle retenue et les seuils du lot seront décidés par le propriétaire d'après
ces mesures et une maquette.

### D-03 — première mesure (Linux) et règle ajoutée avant sa mesure

Constat brut (`d03/linux/`, 1 512 mesures) : **F50 et F60 font pire que la répartition héritée.** La colonne en cours ne
défile presque plus, mais les deux colonnes étroites défilent beaucoup plus (leurs commandes passent sur plus de
lignes). À 1 440 × 900 sans Inspector : EQ, 1 cas sur 12 avec défilement ; F50, 11 cas sur 36 ; F60, 13 sur 36.
À 960 × 640 : EQ 11 sur 12 ; F50 et F60 33 sur 36. Les onglets locaux d'une colonne étroite ne tiennent plus (jusqu'à
79 cas). Une part fixe donnée à la colonne en cours n'est donc pas la bonne règle.

Règle candidate ajoutée, **enregistrée ici avant d'être mesurée** :

| Règle | Principe |
|---|---|
| NEED | Chaque colonne reçoit d'abord la plus petite largeur qui lui évite de défiler (au moins 204 px, et au moins la largeur de ses onglets locaux quand c'est possible). S'il reste de la place, elle va à la colonne en cours. S'il en manque, la colonne en cours est servie la première et les deux autres se partagent le reste (elles défilent). Les largeurs ne changent que sur action explicite (changement de colonne en cours, d'onglet, de type), jamais pendant un geste |

Mêmes mesures et même synthèse que pour EQ, F50 et F60 (SD-PT01) ; invariant ajouté à SD-PT01-INV : somme des largeurs
+ écarts = largeur disponible, aucune colonne sous 204 px quand la largeur le permet.

### D-03 — règle SOLO pour les petites fenêtres, enregistrée avant sa mesure

| Règle | Principe |
|---|---|
| SOLO | Une seule colonne affichée sur toute la largeur (la colonne en cours) ; les deux autres restent atteignables par un sélecteur à trois positions en tête d'écran (WS-S09 : atteignables sans quitter SOUND DESIGN). Mesure : dépassement vertical de la colonne en cours à pleine largeur |

Même synthèse que les autres règles (SD-PT01).

### D-03 — résultats Linux (2 376 mesures, `d03/linux/`)

Cas où au moins une colonne défile (préréglage initial, zoom 100 %) :

| Fenêtre | EQ (héritée) | F50 | F60 | **NEED** | **SOLO** (colonne en cours seule) |
|---|---|---|---|---|---|
| 1 440 × 900, sans Inspector | 1 / 12 | 11 / 36 | 13 / 36 | **0 / 36** | 0 / 36 |
| 1 440 × 900, Inspector | 5 / 12 | 13 / 36 | 13 / 36 | **3 / 36** | 0 / 36 |
| 1 180 × 760, sans Inspector | 4 / 12 | 21 / 36 | 21 / 36 | **3 / 36** | 1 / 36 |
| 1 180 × 760, Inspector | 10 / 12 | 24 / 36 | 24 / 36 | 14 / 36 | **1 / 36** |
| 960 × 640, sans Inspector | 11 / 12 | 33 / 36 | 33 / 36 | 33 / 36 | **6 / 36** (pire : 214 px) |
| 960 × 640, Inspector | 11 / 12 | 33 / 36 | 33 / 36 | 33 / 36 | **6 / 36** |

Lecture :

- Une part fixe pour la colonne en cours (F50, F60) est écartée : pire que l'écran hérité partout.
- **NEED** est la meilleure règle à trois colonnes : plus aucun défilement à 1 440 × 900 sans Inspector, et la colonne
  en cours ne défile presque jamais. Elle applique la décision « la colonne en cours s'agrandit » en donnant d'abord
  aux deux autres juste ce qu'il leur faut.
- En petite fenêtre, trois colonnes ne tiennent pas, quelle que soit la règle (33 cas sur 36). **SOLO** ramène le
  défilement à 6 cas sur 36, vertical seulement, et tient la décision « tout tenir en largeur ».
- Proposition à soumettre au propriétaire : NEED quand la largeur le permet, SOLO en dessous d'un seuil de largeur à
  fixer (entre 1 180 px avec Inspector, où SOLO est nettement meilleur, et 1 180 px sans Inspector, où NEED suffit).

SD-PT01-INV PASS (2 709 cas) ; SD-PT01-NEED PASS (216 cas). Barrière Linux PASS (159 critères, seul échec AUT-02 connu).

Maquettes : la vue réelle porte un mode prototype (`setSoundPrototype`), **inactif en production** (valeur par
défaut 0 : répartition héritée inchangée, tous les critères existants passent). Sept captures à composants réels :
`d03-maquette-*.png`. Limites des maquettes : aucune mise en évidence de la colonne en cours ; le changement de colonne
en cours par clic n'est pas encore câblé en NEED ; les onglets locaux des colonnes étroites sont serrés.

### D-03 — macOS (run 49, `ff5892a`) et décisions du propriétaire (2026-11-29, cases à cocher, sur maquettes macOS)

Barrière macOS PASS ; SD-PT01-INV et SD-PT01-NEED PASS ; synthèse SD-PT01 identique à Linux (mêmes nombres de cas pour
EQ, NEED et SOLO). Maquettes macOS : `d03/macos/`.

| Question | Réponse |
|---|---|
| Grande fenêtre : le moteur en cours prend la place qu'il lui faut, les deux autres gardent ce qui leur évite de défiler (NEED) | « Oui, on part là-dessus » |
| Petite fenêtre : un seul moteur à la fois, trois boutons en haut pour passer de l'un à l'autre (SOLO) | « Oui, un moteur à la fois » |
| Désigner le moteur en cours en grande fenêtre | « En cliquant dans sa colonne » : la colonne s'élargit une fois le geste terminé |

Ces réponses valident un principe sur maquette. Le rendu de production (D-04) sera soumis à nouveau sur capture macOS.
Reste à fixer avant D-04 : le seuil de largeur entre NEED et SOLO (critère à enregistrer avant mesure).

## D-04 — seuil entre trois colonnes (NEED) et un moteur à la fois (SOLO) — protocole enregistré avant mesure

| ID | Mesure | Nature |
|---|---|---|
| SD-PT02 | Balayage de la largeur logique de la vue de 660 à 1 500 px par pas de 20 px, pour trois hauteurs de vue (558, 678 et 818 px : fenêtres de 640, 760 et 900 px de haut), tous les onglets et sous-contextes, chaque colonne prise comme colonne en cours, **deux états du préréglage** : initial, et « chargé » (filtres des trois chaînes actifs, deux destructions actives par chaîne, limiteur actif, synchronisation WT active, transformations Z actives). Pour chaque largeur : part des cas où la colonne en cours défile en NEED, part des cas où une colonne quelconque défile en NEED, part des cas où la colonne défile en SOLO, onglets locaux trop larges en NEED. Table : `d04/sd-pt02-<plateforme>.csv` | Constat, AUTO |

Lecture prévue : le seuil proposé est la plus petite largeur à partir de laquelle, en NEED, la colonne en cours ne
défile pas plus souvent qu'en SOLO et aucun onglet local n'est trop large. Le seuil est décidé par le propriétaire.

### D-04 — première lecture de SD-PT02 (Linux) et variante NEED-T enregistrée avant sa mesure

Constat (`d04/linux/d04-sd-pt02-need.csv`) : en NEED, la colonne en cours ne défile pas plus souvent qu'en SOLO à partir
d'une vue de 1 020 à 1 080 px de large selon la hauteur. Mais des onglets locaux restent trop larges pour leur colonne
jusqu'à 1 440 px (préréglage initial) ou 1 500 px (chargé) : 2 à 17 colonnes sur 108. Lu strictement, le critère
enregistré donnerait un seuil de 1 440 à 1 500 px, donc un seul moteur à la fois dès que l'Inspector est ouvert à
1 440 × 900. Cause : quand la place manque, NEED partage le reste entre les deux colonnes étroites sans tenir compte de
la largeur de leurs onglets (272, 318 et 310 px en ENGINES : 916 px avec les écarts).

| Règle | Principe |
|---|---|
| NEED-T | NEED, avec un plancher par colonne égal à la largeur de ses onglets locaux (au moins 204 px), dans tous les cas où la somme des trois planchers tient dans la largeur. La colonne en cours reçoit ce qui reste après les planchers des deux autres, plafonné à son besoin ; le surplus éventuel revient aux deux autres selon leur besoin |

Mesure : mêmes colonnes que SD-PT02, pour NEED-T, dans le même balayage (`d04-sd-pt02.csv`). Invariant ajouté
(SD-PT02-INV, O, AUTO) : en NEED-T, somme des largeurs + écarts = largeur disponible, et aucune colonne sous son
plancher quand la somme des planchers tient.

### D-04 — SD-PT02 avec NEED-T (Linux, `d04/linux/d04-sd-pt02.csv`)

SD-PT02-INV PASS (9 288 cas). Avec NEED-T, **plus aucun onglet local trop large à partir d'une vue de 960 px**.
Cas où la colonne en cours défile (NEED-T / SOLO, sur 36), et cas où une colonne quelconque défile en NEED-T :

| Largeur de la vue | Initial, h 818 | Initial, h 678 | Chargé, h 818 | Chargé, h 678 |
|---|---|---|---|---|
| 1 020 px | 5 / 0 ; 12 | 5 / 1 ; 12 | 9 / 1 ; 15 | 9 / 4 ; 15 |
| 1 080 à 1 140 px | 1 / 0 ; 3 | 5 / 1 ; 12 | 4 / 1 ; 9 | 9 / 4 ; 15 |
| 1 200 px | 1 / 0 ; 3 | 1 / 1 ; 3 | 4 / 1 ; 6 | 5 / 4 ; 9 |
| 1 260 à 1 380 px | 0 / 0 ; 3 | 1 / 1 ; 3 | 3 / 1 ; 6 | 4 / 4 ; 9 |
| 1 440 px | 0 / 0 ; 0 | 1 / 1 ; 3 | 1 / 1 ; 3 | 4 / 4 ; 9 |

Deux seuils candidats, à trancher par le propriétaire :

- **1 080 px** : trois colonnes dès qu'une fenêtre de 1 440 × 900 a l'Inspector ouvert (vue de 1 140 px). La colonne en
  cours y défile un peu plus souvent qu'en SOLO (1 cas sur 36 contre 0 ; préréglage chargé : 4 contre 1).
- **1 200 px** : la colonne en cours ne défile presque pas plus souvent qu'en SOLO, mais l'ouverture de l'Inspector à
  1 440 × 900 fait passer l'écran à un seul moteur à la fois.

La lecture stricte du critère enregistré (jamais plus souvent qu'en SOLO, dans les deux états) donnerait 1 440 px ; elle
est signalée et non retenue comme proposition, car elle supprimerait les trois colonnes dans presque toutes les fenêtres.

## D-04 — répartition de production — décision et critères enregistrés avant mesure

Décision du propriétaire (2026-11-29, case à cocher) : à 1 440 × 900 avec l'Inspector ouvert, « Garder les 3 moteurs
visibles ». **Seuil retenu : trois colonnes (NEED-T) quand la vue fait au moins 1 080 px logiques de large ; un moteur
à la fois (SOLO) en dessous.** Minimum de la vue : 640 × 420 px logiques (au lieu de 1 080 × 700).

Colonne en cours : une par onglet (ENGINES, PROCESS, MODULATION), désignée par un clic dans la colonne ou par l'arrivée
du focus clavier dans la colonne. Le changement de largeur est appliqué **600 ms après la fin du dernier geste**, jamais
pendant un geste, pour qu'un double-clic (retour à la valeur par défaut) tombe deux fois sur la même commande.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| SD-LAY | Fenêtres 1 920 × 1 200, 1 440 × 900, 1 180 × 760, 960 × 640 × Inspector ouvert et fermé × zooms 75, 100, 150 % × onglets × sous-contextes × chaque colonne en cours : disposition = trois colonnes si et seulement si la largeur logique de la vue ≥ 1 080 px ; en trois colonnes, bornes des colonnes mesurées sur les composants = `computeSoundColumnsNeedT`, aucune colonne sous son plancher (onglets locaux, 204 px), aucun chevauchement ; en SOLO, une seule colonne visible sur toute la largeur, sélecteur à trois positions visible, position courante = colonne en cours | O | AUTO |
| WS-S07, WS-S08 | Dans toutes ces configurations où la largeur logique de la vue est ≥ 640 px : la vue n'est jamais plus large que sa fenêtre défilante (0 px de défilement horizontal) ; aucune zone interne ne défile horizontalement | O | AUTO |
| SD-FOCUS | Trois colonnes, distribution JUCE réelle. (a) Clic puis glisser sur une commande d'une colonne étroite : bornes des trois colonnes inchangées pendant le glisser et juste après le relâchement (WS-S02). (b) Double-clic sur une commande d'une colonne étroite : la commande revient à sa valeur par défaut (le second clic tombe sur la même commande). (c) Après le délai : la colonne cliquée est la colonne en cours, bornes = NEED-T pour elle. (d) Focus clavier amené dans une autre colonne : même effet après le délai. (e) Changement d'onglet et retour : colonne en cours de chaque onglet conservée | O | AUTO |
| SD-SOLO-NAV (WS-S09) | SOLO : les trois colonnes sont atteignables par le sélecteur, au clic et au clavier ; l'onglet local de chaque colonne est conservé après un aller-retour ; nom accessible du sélecteur présent | O | AUTO |
| WS-S05 | Changement de colonne en cours, passage trois colonnes ↔ SOLO (redimensionnement) et retour : aucune commande détruite ni recréée (mêmes composants avant et après) | O | AUTO |
| SD-RESIZE | Redimensionnement qui franchit le seuil pendant un glisser : geste poursuivi, refermé au relâchement (débuts = fins), 1 transaction Undo, aucun plantage | O | AUTO |
| — | UI04-CLIP, UI04-COV, COV-R1, LBL-TABLE, AX-02 et toute la barrière : inchangés, PASS | O | AUTO |

Ajouts proposés au Design System (jusqu'à validation sur capture macOS) : marque de la colonne en cours (filet d'accent
sur la plaque) ; sélecteur SOLO (SYNAPTIC TRACK, onglets, composant existant). Le mode prototype de D-03
(`setSoundPrototype`) est retiré.

## D-04 — répartition de production — résultats Linux

Code : `ui/SoundLayout.h` (NEED-T), `ui/SoundDesignView.cpp` (disposition, colonne en cours, sélecteur SOLO, délai),
`ui/Components.*` (marque de la plaque en cours). Le mode prototype de D-03 est retiré. `source/` et `plugin/` inchangés.

| ID | Résultat |
|---|---|
| SD-LAY | **PASS** : 24 configurations, 792 cas (504 en trois colonnes, 288 en SOLO), 0 écart |
| WS-S07 | **PASS** : nominal 1 440 × 900 avec Inspector, 0 défilement horizontal |
| WS-S08 | **PASS** : 792 cas de largeur logique ≥ 640 px, 0 défilement horizontal (vue et zones internes) |
| SD-FOCUS | **PASS** (distribution JUCE réelle) : rien ne bouge pendant le glisser ni juste après ; double-clic = valeur par défaut ; colonne en cours appliquée après le délai ; focus clavier vérifié ; colonne en cours conservée par onglet |
| SD-SOLO-NAV | **PASS** : trois colonnes atteintes au clic et au clavier, onglet local conservé |
| WS-S05 | **PASS** : 239 commandes, mêmes composants avant et après |
| SD-RESIZE | **PASS** : débuts 1, fins 1, 0 geste ouvert, 1 transaction Undo |

Barrière Linux PASS (168 critères, seul échec AUT-02 connu).

Écarts au texte enregistré, déclarés :

- **Minimum de la vue : 640 × 360** et non 640 × 420. À 960 × 640 au zoom de 150 %, la vue fait 640 × 372 px logiques ;
  avec un minimum de 420 px, la barre de défilement verticale mangeait la largeur et WS-S08 échouait (36 cas).
- **Plancher des colonnes de chaînes (PROCESS) : 212 px**, et non 204 : une liste de 168 px dans un emplacement demande
  cette largeur ; avec l'ancien minimum interne de 200 px, 84 zones défilaient horizontalement (trouvé par WS-S07).
- **COV-R1** : dénominateurs republiés (`D-COVERAGE-DENOMINATORS.csv`). En SOLO, seules les commandes de la colonne en
  cours sont visibles ; celles des deux autres colonnes ne sont plus comptées dans les configurations étroites (NEXUS
  3 484 → 2 699, NEURAL CELL 540 → 470, ActionCell 4 128 → 4 098, SYNAPTIC TRACK 1 020 → 765, onglets 876 → 851). Elles
  restent vérifiées R1 dans les configurations à trois colonnes et atteignables par le sélecteur (SD-SOLO-NAV).
- NX-08 (focus visible) : le test choisit la colonne FM quand la vue est en SOLO, pour y trouver une liste et une cellule.

Limites déclarées : le délai de 600 ms repose sur l'horloge système (le test attend 700 ms) ; la marque de la colonne en
cours et le sélecteur SOLO sont « proposés » jusqu'à validation sur capture macOS ; le coût de rendu de SOUND DESIGN
(GC-01, séries SD) est à lire sur macOS.

## D-04 — macOS (run 50, `1dcded5`) et validation du propriétaire

Barrière macOS PASS (168 critères, seul échec AUT-02 connu). SD-LAY, WS-S05, WS-S07, WS-S08, SD-FOCUS, SD-SOLO-NAV,
SD-RESIZE, SD-PT02-INV : PASS, mêmes nombres que sous Linux. Captures : `d04/macos/`.

GC-01 (VM, comparatif, non certifiant, deux alternances) : aucun dépassement reproductible. **Vigilance (EC-42)** :
SD-2@150 non concluant à × 1,59 (× 1,24, dans le seuil, au run 46) ; SD-2@100 × 1,08 et SD-2@75 × 1,05, dans le seuil.
À remesurer par une campagne de cinq alternances au prochain commit de code du lot.

Validation du propriétaire (2026-11-29, cases à cocher, sur trois captures macOS du run 50) :

| Question | Réponse |
|---|---|
| Grande fenêtre, sans et avec Inspector : rendu de production | « Oui, je valide » |
| Marque du moteur en cours : fin contour de la couleur du domaine | « Oui, le contour fin » |
| Petite fenêtre : un moteur à la fois, sélecteur à droite des onglets | « Oui, je valide » |

La marque de plaque en cours et le sélecteur SOLO ne sont plus « proposés » : validés. Non montrés au propriétaire :
onglets PROCESS et MODULATION (captures disponibles), sélecteur sur une seconde rangée quand la largeur manque.

## D-05 — changements de type et de mode (WS-S02, WS-S05) — protocole de constat enregistré avant mesure

Lecture du code avant mesure : `ParamPanel::setGroups` détruit et recrée **toutes** les commandes d'un panneau dès que
sa liste de paramètres change (changement de type de filtre, de destruction, de transformation Z, de mode). À mesurer,
sans rien corriger :

| ID | Mesure | Nature |
|---|---|---|
| SD-TYPE | Trois colonnes, 1 440 × 900. Pour chaque commande de choix ou d'interrupteur visible dans chaque onglet et sous-contexte de SOUND DESIGN, changement de valeur par le chemin utilisateur (`userSet`), puis retour : nombre de commandes détruites, la commande modifiée est-elle elle-même détruite, le focus clavier posé sur elle est-il conservé, sa position change-t-elle. Table : `d05/sd-type-<plateforme>.csv` | Constat, AUTO |
| SD-TYPE-GEST | Distribution JUCE réelle : glisser d'une commande rotative d'un panneau pendant que l'hôte change le type de ce panneau (automation) : la commande survit-elle, le geste est-il poursuivi ou coupé, la disposition change-t-elle pendant le geste | Constat, AUTO |

Exigences visées ensuite (critères à enregistrer avant correction) : WS-S02 (aucune redistribution pendant un geste,
commande sous le pointeur en place), WS-S05 (panneaux persistants, pas de recréation pendant l'interaction).

### D-05 — constat SD-TYPE (Linux, `d05/linux/d05-sd-type-avant.csv`) et critères de correction enregistrés avant mesure

102 commandes de choix ou d'interrupteur essayées ; **29 changent la composition de leur panneau** (TUNING et WAVE des
quatre opérateurs, PHASE MODE et SYNC de la wavetable, types Z A et Z B, mode CROSS AUDIO, types des trois filtres et
des six destructions, SYNC des LFO). Pour ces 29 : **la commande modifiée est elle-même détruite et recréée (29 sur
29), le focus clavier posé sur elle est perdu (29 sur 29)** ; jusqu'à 12 commandes détruites d'un coup (TUNING de OP1).
Un utilisateur au clavier perd donc le focus à chaque changement de type : défaut d'accessibilité, antérieur au lot.
Les 9 « positions changées » viennent du recalcul des largeurs de colonnes (D-04), pas du panneau.

Correction prévue : `ParamPanel::setGroups` réutilise les commandes dont le paramètre reste dans le panneau, et la
recomposition d'un panneau est différée tant qu'une de ses commandes est en geste.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| SD-TYPE-K (WS-S05) | Pour chaque commande qui change la composition de son panneau : la commande modifiée n'est pas détruite (même composant), le focus clavier posé sur elle est conservé, sa position dans son panneau est inchangée ; seules sont détruites les commandes dont le paramètre quitte le panneau (aucune commande dont le paramètre reste n'est recréée) | O | AUTO |
| SD-TYPE-GEST (WS-S02) | Distribution JUCE réelle. (a) Glisser d'une commande dont le paramètre reste, pendant que l'hôte change le type du panneau : même composant, geste poursuivi (aucune fin pendant le glisser), composition du panneau inchangée pendant le geste, recomposition faite après le relâchement ; débuts = fins = 1, 1 transaction Undo. (b) Même essai avec une commande dont le paramètre quitte le panneau : elle reste jusqu'au relâchement, puis le panneau est recomposé ; débuts = fins = 1 | O | AUTO |

État avant correction de SD-TYPE-GEST : mesuré par le même test, avant le correctif, et consigné tel quel.

### D-05 — SD-TYPE-GEST avant correction (Linux)

Mesuré par le test, avant tout correctif : automation du type de filtre WT (1 → 2) pendant un glisser. Dans les deux
variantes (paramètre qui reste, paramètre qui quitte le panneau) : **le panneau est recomposé pendant le geste, le geste
est coupé** (une fin émise pendant le glisser, la suite du mouvement n'écrit plus rien). Aucun geste ne reste ouvert
(débuts 1, fins 1) et l'Undo reste correct (1 transaction) : ce n'est pas un blocage de l'historique comme PB-02, mais
une interruption du geste de l'utilisateur, contraire à WS-S02. Le test compare désormais les composants par pointeur
sûr (une adresse mémoire réutilisée faisait passer à tort une commande recréée pour la même).

### D-05 — correction et résultats Linux

Correction (`ui/Components.*`, `ui/SoundDesignView.cpp`) : `ParamPanel::setGroups` réutilise les commandes dont le
paramètre reste dans le panneau (même composant, même place, focus conservé) ; il refuse de recomposer tant qu'une
commande du panneau est en geste (bouton de souris enfoncé ou geste hôte ouvert, molette comprise) et l'appelant
redemande au rafraîchissement suivant. Une chaîne de traitement (filtre, destructions, sortie) n'est ni recomposée ni
réordonnée (Pre / Post) pendant un geste sur une de ses commandes. `source/` et `plugin/` inchangés.

| ID | Avant | Après (Linux) |
|---|---|---|
| SD-TYPE-K (WS-S05) | 29 commandes sur 29 détruites elles-mêmes, focus clavier perdu 29 fois | **PASS** : 30 commandes qui changent la composition de leur panneau (créations comptées) ; 0 détruite, 0 focus perdu, 0 déplacée dans son panneau, 0 commande recréée alors que son paramètre reste |
| SD-TYPE-GEST (WS-S02) | geste coupé, panneau recomposé pendant le glisser (2 variantes sur 2) | **PASS** : même composant, composition inchangée pendant le geste, geste poursuivi, recomposition après le relâchement, débuts = fins = 1, 1 transaction Undo (2 variantes) |

Barrière Linux PASS (171 critères, seul échec AUT-02 connu). Pièces : `d05/linux/d05-sd-type-avant.csv`,
`d05-sd-type-apres.csv`.

Limites déclarées : SD-TYPE-GEST couvre le filtre de la chaîne WT (automation du type pendant un glisser) ; les autres
panneaux passent par le même code mais n'ont pas chacun leur essai de geste. Après la recomposition, la largeur des
colonnes peut être recalculée (D-04), toujours hors geste et après le délai.

## D-06 — paramètres conditionnels (WS-S04) — protocole de constat enregistré avant mesure

UI04-COV atteint les 703 StableID, mais en parcourant les algorithmes et les modes (662 états explorés) : un paramètre
d'un type non sélectionné n'est atteint qu'après avoir changé le type. WS-S04 demande qu'il reste atteignable **sans**
changer le type, avec la mention INACTIVE et sa raison.

| ID | Mesure | Nature |
|---|---|---|
| SD-COND | Trois colonnes, 1 440 × 900, préréglage initial. Pour chaque onglet et sous-contexte de SOUND DESIGN : paramètres visibles dans l'état courant ; paramètres qui n'apparaissent qu'après un changement de valeur d'une commande de choix ou d'interrupteur du même contexte (un seul changement à la fois, puis retour). Par contexte et au total : nombre de paramètres conditionnels masqués, commande et valeur qui les font apparaître ; existence d'un autre chemin d'accès dans l'état courant (section de plaque, Inspector). Table : `d06/sd-cond-<plateforme>.csv` | Constat, AUTO |

Aucun seuil jugé : la forme de la correction (section « ALL PARAMETERS », Inspector, ou autre) est une décision du
propriétaire, prise sur ce constat et sur maquette.

### D-06 — constat SD-COND (Linux, `d06/linux/d06-sd-cond.csv`)

Préréglage initial, 12 contextes de SOUND DESIGN, 298 commandes visibles cumulées : **440 paramètres conditionnels
distincts sont masqués** (sur 703 StableID). Ils n'apparaissent qu'après un changement de type ou de mode, donc après
avoir changé le son.

| Famille | Paramètres masqués | Apparaissent quand |
|---|---|---|
| Destructions (6 emplacements) | 336 | on choisit un type de destruction (8 types par emplacement) |
| Filtres (3 chaînes) | 78 | on choisit un type de filtre |
| Wavetable | 8 | type Z A ou Z B, SYNC, PHASE MODE |
| Opérateurs FM | 12 | TUNING fixe, forme d'onde |
| CROSS, sortie, LFO | 6 | mode CROSS AUDIO, limiteur, SYNC des LFO |

415 des 440 sont dans l'onglet PROCESS. Autre chemin d'accès dans l'état courant : aucun trouvé **à la lecture du
code** (l'Inspector n'affiche que le paramètre d'une commande visible sélectionnée ; aucune liste de paramètres dans
SOUND DESIGN). Ce point du protocole n'est pas mesuré par le test : écart déclaré. **WS-S04 n'est pas tenu** par l'écran hérité, et l'arbitrage DA-A09
interdit de « rendre inaccessible un paramètre conditionnel ». La forme de la correction est à décider par le
propriétaire.

Rapprochement des autres exigences (sans nouvelle mesure) : WS-S09 est couvert par SD-LAY et SD-SOLO-NAV (les trois
moteurs restent atteignables sans quitter SOUND DESIGN, onglet local conservé) ; CD-07 et CD-08 sont tenus par TEL-CD
(PASS depuis R2-B2, inchangé) ; WS-S01 et WS-S03 restent à mesurer (D-07).

### D-06 — décision du propriétaire sur WS-S04 (2026-11-29, case à cocher, après recommandation demandée)

Le propriétaire a d'abord répondu « Je souhaite une recommandation avant de choisir ». Recommandation donnée : laisser
masqué (usage rare, 440 commandes grisées de plus dont 415 dans PROCESS, chaque paramètre atteint en un geste par le
choix du type, Undo disponible, automation de l'hôte inchangée ; perte assumée : voir un paramètre d'un type inactif
sans changer le son). Réponse : **« Laisser caché »**.

Conséquences :

- **WS-S04 est amendé** : un paramètre conditionnel d'un type non sélectionné est atteignable par le choix du type (une
  action explicite) ; la section « ALL PARAMETERS » n'est pas réalisée. La mention INACTIVE avec sa raison reste exigée
  pour les paramètres affichés mais sans effet (NX-07, inchangé).
- **DA-A09 est modifié sur ce point** par le propriétaire : « rendre inaccessible un paramètre conditionnel » s'entend
  désormais comme « le rendre inatteignable par une action explicite de l'interface ». INV-07 (UI04-COV : 703 / 703
  StableID atteints, états explorés) reste la vérification.
- SD-COND reste un constat publié (440 paramètres masqués dans l'état initial), pour mémoire si le volet est demandé
  plus tard.

### D-05 — macOS (run 51, `c747b70`) et campagne GC-01 de cinq alternances (EC-42)

Barrière macOS PASS (171 critères, seul échec AUT-02 connu) ; SD-TYPE-K et SD-TYPE-GEST PASS, mêmes nombres que Linux.

Campagne ciblée (cinq alternances, VM comparative, non certifiante) : **aucun dépassement reproductible**, mais 17 séries
sur 42 non concluantes (VM bruyante ce jour-là). SOUND DESIGN : SD-2@150 rapport médian 1,46 (garanti 1,36), SD-2@75
1,44 (garanti 0,96), SD-2@100 1,31 (dans le seuil). La hausse à 150 % est donc probable sans être établie ; EC-42 reste
en vigilance. Mesure prise à la suite : les largeurs NEED-T ne sont plus calculées que pour l'onglet affiché (elles
l'étaient pour les trois à chaque mise en page), ce qui divise ce calcul par trois ; effet à lire au prochain run.

### EC-42 — run 52 (`b63474c`, deux alternances) après l'allègement

Barrière macOS PASS (172 critères). **L'allègement n'a pas corrigé SD-2@150** : rapport médian 1,56, garanti 1,49,
dispersion 0,07 (runs 50, 51, 52 : 1,59 ; 1,46 ; 1,56). SD-2@100 × 1,13 et SD-2@75 × 1,20, dans le seuil. Le
ralentissement à 150 % est donc **très probablement réel**, même si le protocole ne le classe pas « reproductible »
(garanti juste sous le seuil). Hypothèse non vérifiée : à 150 % la vue est en SOLO et la colonne affichée occupe toute
la largeur, donc une surface peinte plus grande. À instruire en D-07 (banc local, puis macOS) ; critère à enregistrer
avant mesure.

## D-07 — EC-42, coût de rendu de SOUND DESIGN à 150 % — protocole de diagnostic enregistré avant mesure

| ID | Mesure | Nature |
|---|---|---|
| EC42-DIAG | Banc GC-01 local (Linux, bac à sable bruyant, **non certifiant**), mode rapide, cinq alternances référence (`ff5892a`, avant D-04) / courant : séries GP-01 SD-0, SD-1, SD-2 aux zooms 75, 100, 150 % ; médiane des médianes et rapport. Décomposition de SD-2@150 dans les deux versions : disposition, nombre de commandes visibles dans la fenêtre, surface des afficheurs et de l'éditeur d'enveloppe. But : dire si le surcoût vient d'un contenu plus riche à l'écran (la vue tient désormais dans la fenêtre au lieu de défiler) ou d'un défaut de rendu à corriger | Constat, AUTO + lecture |

Aucun seuil jugé. Si un défaut de rendu est trouvé, son critère de correction sera enregistré avant la mesure suivante.

### D-07 — EC42-DIAG (Linux, `d07/ec42-diag-linux-avant.csv`) et critères de correction enregistrés avant mesure

Cinq alternances locales, référence `ff5892a` contre courant `b63474c` (bac à sable, non certifiant) :

| Série | 75 % | 100 % | 150 % |
|---|---|---|---|
| SD-0 (ENGINES) | × 1,06 | × 1,00 | × 0,70 |
| SD-1 (PROCESS) | × 1,03 | × 1,07 | × 0,89 |
| **SD-2 (MODULATION)** | **× 1,26** | **× 1,23** | **× 1,12** |

Le surcoût ne touche que l'onglet MODULATION, à tous les zooms, y compris en trois colonnes. **L'hypothèse du passage en
SOLO était donc incomplète.** Cause trouvée à la lecture du code : la monture HUD de l'éditeur d'enveloppe, de l'éditeur
de courbe à points et des afficheurs `OpticalDisplay` est repeinte entièrement à chaque rendu (`paintHudBezel`, sans
image gardée), alors que les montures des autres afficheurs sont gardées en image depuis C-07 (MOUNT-ID). Avec D-04, la
colonne ENVELOPES est la colonne en cours par défaut : l'éditeur d'enveloppe est plus large, sa monture coûte plus cher.
Le défaut de fond est antérieur à D-04 ; D-04 l'a rendu visible.

Correction prévue : `paintHudBezel` accepte la même image gardée que `paintHudMount` ; les trois composants deviennent
des `HudMountOwner` (image rendue quand l'espace est masqué).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| BEZEL-ID | Monture gardée en image contre rendu direct, pour `paintHudBezel` : identiques pixel pour pixel aux échelles 1 et 2, sur quatre étapes (données initiales, titre changé, source changée, taille changée), pour une monture d'éditeur d'enveloppe, d'éditeur de courbe et d'`OpticalDisplay` ; échelle 1,5 : information | O | AUTO |
| MOUNT-REL | Inchangé, étendu de fait aux trois nouveaux porteurs d'image : aucun afficheur d'un espace masqué ne garde d'image ; rendu identique au retour | O | AUTO |
| EC42-LOCAL | Banc local, cinq alternances, même référence : rapport de SD-2 aux trois zooms après correction, comparé à l'état avant | Constat | AUTO |
| EC-42 (macOS) | Campagne GC-01 de cinq alternances : SD-2@150 dans le seuil du protocole ; GS-05 (mémoire) sous le seuil de 1,25 | O | AUTO (VM comparative) |

### D-07 — correction d'EC-42 et résultats Linux

Correction (`ui/r2/R2Hud.*`, `ui/CurveEditors.*`, `ui/Components.*`, `ui/SoundDesignView.cpp`) : `paintHudBezel` garde la
monture en image (même mécanisme que `paintHudMount`) ; l'éditeur d'enveloppe, l'éditeur de courbe à points et
`OpticalDisplay` rendent leur image quand l'espace est masqué ; la bannière d'une colonne a une largeur paire.

| ID | Résultat (Linux) |
|---|---|
| BEZEL-ID | **PASS** : 72 comparaisons, 0 différente aux échelles 1 et 2 ; écart 0 à l'échelle 1,5 |
| MOUNT-REL | PASS, inchangé. **Limite : ce test ne mesure que l'espace PERFORMANCE** ; pour les trois nouveaux porteurs d'image (dans SOUND DESIGN), la libération passe par le même code mais n'a pas d'essai propre. Le texte « étendu de fait » enregistré plus haut était trop affirmatif |
| EC42-LOCAL | Sept alternances, même référence (`d07/ec42-local-linux-apres.csv`) : SD-2 × 0,87 à 75 %, × 0,90 à 100 %, × 0,58 à 150 % (avant : × 1,26 ; × 1,23 ; × 1,12) |

Étape intermédiaire consignée : avec l'image gardée seule, SD-2 restait à × 1,31 au zoom de 75 % (dix alternances).
Cause : à 75 % sur écran Retina, un pixel logique vaut 1,5 pixel physique ; une monture de largeur impaire ne tombe pas
sur un nombre entier de pixels et l'image gardée est refusée (règle de netteté de C-07). D'où la largeur paire de la
bannière. Limite : sur un écran non Retina au zoom de 75 %, l'image gardée reste le plus souvent inutilisable.

Barrière Linux PASS (173 critères, seul échec AUT-02 connu). Reste : campagne macOS de cinq alternances (critère EC-42).

## D-07 (suite) — WS-S01 et WS-S03 — critères enregistrés avant mesure

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| WS-S01 | Le contexte de SOUND DESIGN (onglet, onglet local de chaque colonne, colonne en cours de chaque onglet) ne change que par une action explicite. Essai : contexte relevé dans chaque onglet, puis sans aucune action de l'interface : 200 rafraîchissements, automation par l'hôte de tous les paramètres de choix et d'interrupteur visibles (chaque valeur), Undo et Redo ; contexte identique après chaque étape. Contre-épreuve : un clic sur un onglet local le change bien | O | AUTO |
| WS-S03 | Ordre affiché = ordre du moteur. (a) Trois colonnes de PROCESS de gauche à droite : chaîne WT, chaîne FM, chaîne globale ; même ordre dans le sélecteur SOLO ; mentions « before Cross Audio » sur WT et FM, « after Cross Audio » sur la globale. (b) Dans chaque chaîne, de haut en bas : filtre puis destructions 1 et 2 quand le filtre est en Pre, destructions 1 et 2 puis filtre quand il est en Post (chaque chaîne, les deux positions) ; la sortie (sûreté) est la dernière plaque de la chaîne globale. (c) Le texte du flux nomme les étages dans le même ordre. L'ordre Z effectif et le signalement de la restriction inter-domaines restent vérifiés par TEL-CD (CD-08) | O | AUTO |

### D-07 (suite) — WS-S01 et WS-S03, résultats Linux

| ID | Résultat |
|---|---|
| WS-S01 | **PASS** : 143 vérifications dans les trois onglets (200 rafraîchissements, 134 automations de choix ou d'interrupteur par l'hôte, Undo, Redo) ; 0 changement de contexte sans action ; contre-épreuve positive (un clic sur un onglet local change le contexte) |
| WS-S03 | **PASS** : 11 vérifications (ordre des colonnes et mentions, plaques de chaque chaîne en Pre et en Post, sortie en dernier, texte du flux, sélecteur SOLO) ; 0 écart |

Aucune correction nécessaire : l'écran tenait déjà ces deux exigences ; elles sont maintenant vérifiées en permanence.
Barrière Linux PASS (175 critères). Limite : WS-S01 n'essaie pas le chargement d'un préréglage ni le changement de
banque.

## D-07 (suite) — derniers éléments non R1 de SOUND DESIGN (EC-24, onglets locaux) — critères enregistrés avant mesure

État de départ (macOS, run 52, COV-R1 et TRK-G) : 124 occurrences non R1 affectées à R2-D — 100 barres d'onglets locaux
trop étroites pour leur largeur R1 (colonnes étroites), et 24 occurrences de la piste `wt.char_mode` dont le segment
« PH QUANT » dépasse la largeur R1 sous macOS seulement (EC-24). Dans les deux cas le rendu 0.4.1 est conservé en repli.

Corrections prévues : (1) le plancher de largeur d'une colonne devient la largeur **R1** de ses onglets locaux (libellé
+ 24 px par onglet, marges de la piste), au lieu de la largeur 0.4.1 ; (2) une piste de choix n'est en segments que si
chaque libellé tient aussi dans le segment R1 (texte en gras) ; sinon elle passe en liste R1 (composant existant).
Conséquence déclarée : `wt.char_mode` est en segments sous Linux et en liste sous macOS.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| SD-R1 | COV-R1 et TRK-G : plus aucune occurrence non R1 affectée à R2-D (SOUND DESIGN) — barres d'onglets 851 / 851, pistes SYNAPTIC toutes R1 dans SOUND DESIGN — sous Linux **et** sous macOS ; dénominateurs inchangés ; UI04-CLIP inchangé (0 troncature) ; SD-LAY, SD-PT02-INV inchangés PASS avec les nouveaux planchers | O | AUTO |

### D-07 (suite) — SD-R1, résultats Linux

COV-R1 : barres d'onglets **851 / 851** (751 avant), SYNAPTIC TRACK 765 / 765 ; plus aucune occurrence affectée à R2-D.
TRK-G : 753 pistes R1 sur 753, 851 barres d'onglets R1 sur 851, aucune raison de repli. Barrière Linux PASS (175
critères) ; SD-LAY, SD-PT02-INV et UI04-CLIP PASS avec les nouveaux planchers. La levée d'EC-24 (segment « PH QUANT »)
ne peut être constatée que sous macOS : à confirmer au prochain run.

## D-07 (suite) — EC-31, équivalent clavier de l'éditeur de courbe à points — critères enregistrés avant mesure

Périmètre de R2-D : la forme Custom des LFO. Le composant (`PointCurveEditor`) sert aussi à la courbe des routes
(ENGINEERING) : il y gagne le clavier, mais sa vérification dans cet espace reste à R2-E, comme le dessin de banque.

Touches proposées : flèches gauche / droite : point précédent / suivant ; flèches haut / bas : valeur du point ± 1 % de
la hauteur (Maj : ± 10 %) ; Cmd ou Ctrl + flèches gauche / droite : position du point ± 1 % (extrémités fixes, points
intérieurs entre leurs voisins) ; Inser ou « + » : nouveau point entre le point sélectionné et le suivant (8 au plus) ;
Suppr ou Retour arrière : retire le point sélectionné (extrémités non retirables, 2 points au moins).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| EC31-KB | (a) L'éditeur prend le focus clavier et figure dans l'ordre de tabulation ; point sélectionné distinct à l'écran quand il a le focus (rendu avec et sans focus différents). (b) Chaque touche ci-dessus produit l'effet décrit sur les points (valeurs vérifiées) ; les bornes sont tenues (x croissants, écart ≥ 0,01, y dans la plage, 2 à 8 points). (c) Chaque touche qui change la courbe émet exactement une validation (`onCommit`) ; une touche sans effet (borne atteinte, extrémité) n'en émet aucune. (d) Dans l'éditeur réel, LFO en forme Custom : une touche = une transaction Undo, et Undo rétablit la courbe. (e) Nom accessible, aide listant les touches, et description du point sélectionné (rang, position, valeur) mise à jour | O | AUTO |

Rendu du point sélectionné : « proposé » jusqu'à validation du propriétaire. Recette VoiceOver : propriétaire.

### D-07 (suite) — EC31-KB : défaut antérieur trouvé (EC-43), décision du propriétaire, critère amendé

Première mesure : EC31-KB **FAIL** sur (d) — « une touche = une transaction Undo ». Cause : `setLfoCurve`
(`plugin/PluginProcessor.cpp`) applique la courbe sans l'inscrire dans l'historique. **Les modifications de la courbe
Custom d'un LFO ne s'annulent donc pas, à la souris comme au clavier**, alors que l'infobulle de l'éditeur annonçait
« (Undo) ». Défaut antérieur au lot (EC-43). La correction propre est dans `plugin/`, que la consigne interdit de
modifier ; la voie de contournement par l'interface (`transact`) réapplique tout l'état à chaque touche, avec un effet
sur l'audio non mesuré : écartée.

Décision du propriétaire (2026-11-29, case à cocher) : **« Garder le verrou, noter le défaut »**.

Conséquences, déclarées comme un amendement d'un critère déjà enregistré et déjà mesuré :

- EC31-KB (d) devient : « une touche = une validation appliquée au processeur (courbe relue identique) ». Le nombre de
  transactions Undo après une touche est publié pour information (0 attendu tant qu'EC-43 est ouvert).
- L'infobulle de l'éditeur ne promet plus l'annulation (« not recorded in Undo »).
- EC-43 est inscrit au registre, à corriger quand `plugin/` sera rouvert.

### D-07 (suite) — EC31-KB, résultat Linux après amendement

EC31-KB **PASS** : 25 vérifications (sélection, valeur, position, ajout, retrait, bornes, validations ; dans l'éditeur
réel : focus pris et visible, ordre de tabulation, une touche = une validation appliquée au processeur) ; information
EC-43 : 0 transaction Undo après une touche. Le remplacement de l'infobulle est inscrit dans
`B2-06/B2-06-M1-SUPERSEDED.csv` (M1-APPLY PASS, 2 remplacements). Barrière Linux PASS (176 critères).

EC-31 : partie R2-D (forme Custom des LFO) traitée ; restent à R2-E la vérification de la courbe des routes et le dessin
de l'éditeur de banque. Recette VoiceOver : propriétaire.

### D-07 — EC-42, macOS : campagne de cinq alternances (run 53, `6529e7e`)

Barrière macOS PASS ; BEZEL-ID PASS (0 comparaison différente). **Rendu : EC-42 corrigé** — SD-2@150 rapport médian
1,02 (1,56 au run 52), SD-2@100 1,13, SD-2@75 1,12, tous dans le seuil ; aucun dépassement reproductible.

**Contrepartie relevée : mémoire.** Le surcoût mémoire de l'éditeur (GS-05) passe de 1,09 – 1,12 à **1,19** (garanti
1,13, extrême 1,26 ; seuil 1,25 ; classé non concluant) : environ 18 Mo au lieu de 9. Hypothèse **à vérifier avant de
corriger** : les images de monture ne sont rendues qu'au changement d'espace ; à l'intérieur d'un espace, les afficheurs
d'un onglet quitté gardent la leur, et le banc visite tous les onglets.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| MOUNT-TAB | Dans SOUND DESIGN puis dans ENGINEERING : après la visite de tous les onglets de l'espace, puis 60 rafraîchissements sur le dernier, aucun porteur d'image **non affiché** ne garde d'image ; au retour sur le premier onglet, le rendu est identique, pixel pour pixel, à celui d'avant la visite. État avant correction mesuré par le même test et consigné | O | AUTO |
| GS-05 (macOS) | Surcoût mémoire de l'éditeur : rapport médian revenu sous 1,15 (seuil du protocole inchangé : 1,25) | O | AUTO (VM comparative) |

### D-07 — mémoire : constat MOUNT-TAB, correction, résultats Linux

État avant correction (test MOUNT-TAB, FAIL) : dans SOUND DESIGN, 2 porteurs non affichés gardaient leur image après la
visite des onglets ; dans ENGINEERING, aucun (3 porteurs, aucune image). **L'hypothèse n'était qu'en partie juste** :
l'accumulation par onglet existe mais reste petite. L'historique de GS-05 (runs 46 à 52 : 1,08 à 1,13 ; run 53 : 1,19)
désigne le correctif du run 53 lui-même : au zoom de 150 % sur écran Retina, l'image de la monture de l'éditeur
d'enveloppe pèse environ 4 Mo et celle de l'afficheur du flux de PROCESS environ 2,5 Mo (estimation par les dimensions,
non mesurée séparément).

Correction : (1) `OpticalDisplay` revient au rendu direct (aucune image gardée) : son coût de rendu n'était pas en cause
dans EC-42 ; (2) une fois par seconde, les porteurs non affichés de l'espace courant rendent leur image.

| ID | Résultat (Linux) |
|---|---|
| MOUNT-TAB | **PASS** : SOUND DESIGN, 2 porteurs, 0 image gardée par un porteur non affiché ; ENGINEERING, 3 porteurs, 0 ; 0 pixel différent au retour |
| EC42-LOCAL | Cinq alternances (`d07/ec42-local-linux-final.csv`) : SD-2 × 0,93 à 75 %, × 0,89 à 100 %, × 0,69 à 150 % ; SD-0 et SD-1 entre × 0,76 et × 1,00 : le gain de rendu est conservé |

Barrière Linux PASS (177 critères). GS-05 ne se mesure que sur macOS (le banc local ne relève pas la mémoire) : critère
« sous 1,15 » à lire au prochain run. Écart au texte enregistré : BEZEL-ID reste vérifié pour une monture de type
`OpticalDisplay`, bien que ce composant n'utilise plus l'image gardée.

### D-07 — macOS, campagne de cinq alternances (run 54, `1759110`)

Barrière macOS PASS (177 critères, seul échec AUT-02 connu). MOUNT-TAB, EC31-KB, WS-S01, WS-S03, SD-LAY, SD-FOCUS,
BEZEL-ID : PASS. **SD-R1 PASS sous macOS : EC-24 est levé** (TRK-G : 753 pistes R1 sur 753, 851 barres d'onglets R1 sur
851 ; COV-R1 : plus aucune occurrence affectée à R2-D).

Rendu (EC-42) : les neuf séries SD sont dans le seuil ; SD-2@150 rapport médian 1,08 (1,56 au run 52). **EC-42 clos
pour le rendu.**

Mémoire (GS-05) : rapport médian **1,196** (garanti 1,145, extrême 1,239), classé « dans le seuil » du protocole
(1,25). **Le critère enregistré « sous 1,15 » n'est pas tenu.** La correction mémoire de ce run (retrait de l'image
d'`OpticalDisplay`, images rendues par les onglets quittés) n'a rien changé au chiffre : l'attribution faite après le
run 53 était fausse sur ce point. Reste l'image gardée de l'éditeur d'enveloppe et de l'éditeur de courbe, environ
8 à 10 Mo de plus à l'ouverture de l'éditeur (lecture des relevés bruts : surcoût de 100 à 108 Mo aux runs 50 à 52, 111
aux runs 53 et 54, avec un bruit de plusieurs Mo d'un run à l'autre). Arbitrage technique retenu : garder le gain de
rendu (SD-2 à 150 % : de × 1,56 à × 1,08) au prix de cette mémoire. **EC-44 ouvert** : marge mémoire réduite à 0,05
sous le seuil ; toute nouvelle image gardée devra être pesée ; mesure physique avant distribution (EC-35).

### D-04 (amendement) — partage de la place en trop — décision du propriétaire et critère enregistrés avant mesure

Constat sur les captures macOS de PROCESS et MODULATION (jamais montrées jusque-là) : la colonne en cours reçoit toute
la place restante et reste en grande partie vide quand elle a peu de commandes (WS-S10). Décision du propriétaire
(2026-11-29, case à cocher, sur deux captures macOS du run 54) : **« Partager la place en trop »**.

Règle NEED-T amendée : quand les trois besoins tiennent dans la largeur, la place restante est partagée 2 : 1 : 1 (deux
parts pour la colonne en cours, une part pour chacune des deux autres). Sans place restante, rien ne change.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| SD-SHARE | Sur le balayage SD-PT02 (toutes largeurs, hauteurs, onglets, sous-contextes, colonnes en cours, deux états du préréglage) : somme des largeurs + écarts = largeur disponible ; chaque colonne ≥ son besoin quand il y a de la place en trop ; la part en trop de la colonne en cours est ≥ à celle de chacune des deux autres, et l'écart entre les parts des deux autres est ≤ 1 px ; aucun cas ne défile davantage qu'avec la règle précédente (nombre de cas où une colonne défile : inférieur ou égal, largeur par largeur). SD-LAY, WS-S07, WS-S08, SD-FOCUS inchangés PASS | O | AUTO |

### D-04 (amendement) — partage de la place en trop, résultats Linux

SD-SHARE **PASS** : 9 288 cas dont 6 696 avec de la place en trop ; 0 écart sur la somme, le besoin tenu et les parts ;
0 largeur sur 258 où une colonne défile davantage qu'avec la règle précédente. SD-LAY, WS-S07, WS-S08, SD-FOCUS,
SD-PT02-INV : PASS. Barrière Linux PASS (178 critères). Table : `d04/linux/d04-sd-pt02-partage.csv`.

### Clôture de R2-D (2026-11-30)

macOS run 55 (`a2ca2d3`) : barrière PASS (178 critères) ; SD-SHARE PASS (9 288 cas, 0 écart) ; GC-01 sans dépassement
reproductible ; GS-05 à 1,18. Le propriétaire a validé le rendu de PROCESS et MODULATION avec la place partagée, WS-S06
et WS-S10, et **clos le lot** (rapport : `R2-D-CLOSURE-REPORT.md`). Captures de référence : `reference/macos/` (run 55).

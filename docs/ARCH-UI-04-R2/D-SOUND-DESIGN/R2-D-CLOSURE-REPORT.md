# ARCH-UI-04-R2-D — SOUND DESIGN — rapport de clôture

Dates : 2026-11-29 et 2026-11-30. Branche : `feature/arch-g4-full-development`. Code du lot arrêté à `a2ca2d3` (macOS :
run 55). Statut : **LOT CLOS par le propriétaire le 2026-11-30** (cases à cocher, §3). Les validations sont datées au §3. Le détail des critères, des mesures et des états « avant »
est dans `README.md` (même dossier).

## 1. Ce que le lot a livré

| Étape | Contenu | Preuve |
|---|---|---|
| D-01 | Gestes de l'éditeur d'enveloppe toujours refermés (PB-02d, défaut majeur EC-18) | ENV-11 PASS (25 cas), PB-02d non reproduit ; EC-18 clos |
| D-02 | État des lieux mesuré de l'écran hérité | SD-INV |
| D-03 | Prototype des règles de largeur (EQ, F50, F60, NEED, SOLO) et maquettes | SD-PT01 |
| D-04 | Répartition de production : trois colonnes à la largeur utile dès 1 080 px, un moteur à la fois en dessous ; colonne en cours par clic, appliquée 600 ms après le geste ; place en trop partagée 2 : 1 : 1 | SD-PT02, SD-LAY, SD-SHARE, WS-S05, S07, S08, SD-FOCUS, SD-SOLO-NAV, SD-RESIZE |
| D-05 | Changement de type : commandes conservées, focus clavier gardé, aucune recomposition pendant un geste | SD-TYPE-K, SD-TYPE-GEST |
| D-06 | Paramètres conditionnels : constat (440 masqués), décision du propriétaire | SD-COND ; WS-S04 et DA-A09 amendés |
| D-07 | Coût de rendu (EC-42) ; contexte stable et ordre du moteur ; onglets locaux et piste PH QUANT en R1 (EC-24) ; clavier de l'éditeur de courbe (EC-31, partie LFO) | BEZEL-ID, MOUNT-TAB, WS-S01, WS-S03, SD-R1, EC31-KB |

## 2. Exigences du lot

| Exigence | État |
|---|---|
| WS-S01 contexte par action explicite | PASS (AUTO) |
| WS-S02 aucune redistribution pendant un geste | PASS : SD-FOCUS (largeurs), SD-TYPE-GEST (recomposition) |
| WS-S03 ordre du moteur | PASS (AUTO) ; ordre Z et restriction inter-domaines : TEL-CD (CD-08) |
| WS-S04 paramètres conditionnels | **Amendé par le propriétaire** : laissés masqués, atteints par le choix du type |
| WS-S05 panneaux persistants | PASS : WS-S05, SD-TYPE-K |
| WS-S06 réglages liés rapprochés | Validé par le propriétaire (2026-11-30) |
| WS-S07, WS-S08 défilement horizontal | PASS : 0 dans 792 cas dès 640 px logiques |
| WS-S09 trois moteurs atteignables | PASS : SD-LAY, SD-SOLO-NAV |
| WS-S10 répartition par contexte | Règle mesurée (SD-PT01, SD-PT02, SD-SHARE) ; validé par le propriétaire (2026-11-30) |
| CD-07, CD-08 | PASS (TEL-CD, inchangé) |

## 3. Décisions et validations du propriétaire (2026-11-29, cases à cocher)

Largeur tenue en petite fenêtre ; colonne en cours agrandie ; règle NEED et SOLO sur maquettes macOS ; colonne en cours
par clic ; trois moteurs gardés avec l'Inspector (seuil 1 080 px) ; rendu de production ENGINES (grande fenêtre, avec
Inspector, petite fenêtre) et contour de la colonne en cours, sur captures macOS du run 50 ; paramètres conditionnels
laissés masqués (après recommandation demandée) ; verrou `plugin/` maintenu pour EC-43 ; place en trop partagée.

Clôture (2026-11-30, sur captures macOS du run 55) : rendu de PROCESS et MODULATION avec la place partagée — « Oui, je
valide » ; regroupement des réglages et répartition de l'écran (WS-S06, WS-S10) — « Oui, ça me convient » ; clôture,
avec EC-43 et EC-44 nommés dans la question — « Oui, on clôt ».

État macOS à la clôture (run 55, `a2ca2d3`) : barrière PASS (178 critères, seul échec AUT-02 connu, `known_failures`
non modifié) ; SD-SHARE, SD-LAY, WS-S08, SD-FOCUS PASS ; GC-01 : aucun dépassement reproductible, GS-05 à 1,18.
DSP FINAL LOCK : `git diff d2d08ac -- source/` vide ; `plugin/` inchangé.

## 4. Réserves portées après la clôture

| Réf. | Réserve | Lot |
|---|---|---|
| EC-43 | Les modifications de la courbe Custom d'un LFO ne s'annulent pas (Undo) ; correction dans `plugin/`, verrouillé | Réouverture de `plugin/` |
| EC-44 | Mémoire : surcoût de l'éditeur à 1,196 fois la référence (seuil 1,25) depuis l'image gardée des éditeurs ; critère interne « sous 1,15 » non tenu | Vigilance ; mesure physique |
| EC-35 | Aucune mesure de performance sur machine physique | Avant distribution |
| EC-31 | Clavier : courbe des routes et dessin de banque | R2-E |
| DB2-14 | ENG-8, ENG-1 : rendu d'ENGINEERING | R2-E |
| — | SD-COND : 440 paramètres masqués dans l'état initial (volet « tous les réglages » possible plus tard) | Sur demande |
| — | Recette physique dans Reason 14, VoiceOver | Propriétaire |

Limites déclarées des vérifications : mesures de défilement faites sur deux états du préréglage seulement ; SD-TYPE-GEST
sur le filtre de la chaîne WT seulement ; WS-S01 sans chargement de préréglage ni changement de banque ; délai de
600 ms mesuré sur l'horloge système ; sur écran non Retina au zoom de 75 %, l'image gardée des éditeurs est le plus
souvent inutilisable (rendu direct) ; `wt.char_mode` est en segments sous Linux et en liste sous macOS.

## 5. Erreurs de méthode du lot, consignées

- Hypothèse « le ralentissement vient du passage en SOLO » : incomplète ; la cause était la monture des éditeurs.
- Attribution de la hausse mémoire aux images d'`OpticalDisplay` et aux onglets quittés : fausse ; la correction faite
  sur cette base n'a pas changé le chiffre.
- « MOUNT-REL étendu de fait » : trop affirmatif ; remplacé par un essai propre (MOUNT-TAB).
- Constat SD-COND : le point « autre chemin d'accès » du protocole n'a pas été mesuré par le test (lecture du code).
- EC31-KB (d) et le minimum de vue (420 → 360) : critères enregistrés puis amendés après mesure, amendements déclarés.
- Une part du travail de D-05 a été reprise depuis le dépôt après une interruption de session : commits et documents
  relus avant de poursuivre.

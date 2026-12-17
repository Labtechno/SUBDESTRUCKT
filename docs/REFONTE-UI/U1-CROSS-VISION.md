# Refonte de l'interface, lot U1 — page CROSS de SOUND DESIGN

Notes de travail de la page CROSS, décisions du propriétaire recopiées mot pour mot et datées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Contrat de contenu : [inventaire](U1-INVENTAIRE-SOUND-DESIGN.md), § 3.

## Démarche et structure

- 18 décembre 2026 : « Proposez, même logique ».
- Découpage choisi : **« WT→FM · FM→WT · AUDIO »** — un onglet par sens, puis CROSS AUDIO ; CROSS LVL, DIR et RESET en
  tête du premier onglet. Noms provisoires.
- Couleurs des moteurs de la direction artistique : table d'ondes en cyan, opérateurs FM en orange, liens CROSS en violet.
- Les leviers (ouvrir ou fermer une liaison) sont conservés tels quels (retour des menus du 13 décembre).

## Onglet 1 — WT → FM

- Proposition V1 du chef de projet : [U1-CROSS-ONGLET1-V1.png](maquettes/U1-CROSS-ONGLET1-V1.png), **validée** le
  18 décembre vers 0 h 20.
  - **En tête, MODULATION CROISÉE** : CROSS LVL, DIR en sélecteur rotatif à trois crans avec un petit schéma WT ⇄ FM des
    sens ouverts, CROSS RESET.
  - **À gauche, la carte « la table transforme la FM »** : la table d'ondes (son onde) reliée aux quatre opérateurs ; une
    flèche par liaison WT→OP (épaisseur = profondeur, valeur affichée), avec son levier ; clic sur un levier pour
    l'ouvrir ou le fermer.
  - **À droite, ONDE** : l'écran FM WAVE à la même place (sortie FM sans et avec CROSS) ; carte **DOSAGE WT → FM** :
    WT→FM en bouton façon Moog, puis pour chaque opérateur son levier et sa profondeur WT→OP.
  - Pointillé gris quand une liaison est sans effet : levier fermé (OFF, valeur gardée), sens coupé par DIR, opérateur
    sans effet audible.

## Onglet 2 — FM → WT

- Proposition V1 du chef de projet, à valider : [U1-CROSS-ONGLET2-V1.png](maquettes/U1-CROSS-ONGLET2-V1.png).
  - **À gauche, la grille « la FM transforme la table »** : une case par liaison, 5 sources (OP1 à OP4, BUS) × 7 cibles
    (WT audio, FREQ, X, Y, Z, LEVEL, CHAR) ; dans chaque case son levier et sa profondeur ; clic pour la choisir. FREQ MODE
    rappelé en tête de la colonne FREQ.
  - **À droite, ONDE** : l'écran WAVE › HARMONICS à la même place (table sans et avec CROSS) ; carte **LIAISON CHOISIE**
    (levier et INTENSITÉ en bouton façon Moog) ; carte **DOSAGE FM → WT** (FM→WT façon Moog, FREQ MODE en sélecteur
    rotatif à trois crans, pour la colonne FREQ) ; carte **BUS DES OPÉRATEURS** (OP1 W à OP4 W, BUS MODE à deux crans).
  - Pointillé gris quand une liaison est sans effet : levier fermé, profondeur nulle, BUS vide (poids à 0), sens coupé
    par DIR.
- Retour du propriétaire (18 décembre) : « c'est bien sauf pour les petits commutator ils ont l'air ridicule dans ce
  cadran , propose moi autre chose comme commutator ». Trois propositions, même fonction (ouvrir ou fermer une liaison ;
  fermée : OFF, valeur gardée) : [planche](maquettes/U1-CROSS-COMMUTATEURS.png) — 1 PADS LUMINEUX (toute la case
  s'allume), 2 MATRICE À FICHES (fiche enfoncée, comme sur un modulaire), 3 VOYANTS (voyant dans le coin de la case).
- Réponses (18 décembre) : le nouveau commutateur ne vaut que pour la grille (« Non, la grille seulement » ; les leviers
  restent dans l'onglet WT → FM) ; première série jugée « moches ». Deuxième série, cases à la taille réelle :
  [planche](maquettes/U1-CROSS-COMMUTATEURS-2.png) — 1 BOUTON-POUSSOIR façon Moog (le bouton de la case : toucher ouvre
  ou ferme, tourner dose ; couronne violette quand la liaison est ouverte), 2 BASCULE FAÇON MOOG (comme sur le Minimoog),
  3 TOUCHE À VOYANT (touche de la direction artistique).
- Choix du propriétaire : **« 1 — Bouton-poussoir »**. Maquette V2 : [U1-CROSS-ONGLET2-V2.png](maquettes/U1-CROSS-ONGLET2-V2.png),
  **validée** le 18 décembre vers 0 h 36 : chaque case de la grille porte un petit bouton façon Moog ; le toucher ouvre ou ferme la liaison, le
  tourner dose ; couronne violette quand la liaison est ouverte ; fermée : OFF, valeur gardée. Le reste de l'onglet est
  inchangé (le levier de la carte LIAISON CHOISIE reste, la grille seule change).

## Onglet 3 — AUDIO

- Proposition V1 du chef de projet : [U1-CROSS-ONGLET3-V1.png](maquettes/U1-CROSS-ONGLET3-V1.png), **validée** le
  18 décembre vers 0 h 41 (les trois onglets de CROSS sont validés).
  - **À gauche, MÉLANGE DES DEUX CHAÎNES** : en haut, la chaîne WT (cyan) et la chaîne FM (orange) ; dessous, les quatre
    modes en cartes (MIX, CROSSFADE, RING, AM), chacune montrant ce qu'elle ferait des deux chaînes (comme les cases de la
    carte des ondes) ; clic sur une carte pour choisir le mode ; en bas, « vers la chaîne globale ».
  - **À droite, ONDE** : l'écran de sortie à la même place (mix simple en gris, mode choisi en violet) ; carte
    **MÉLANGE** : MODE en sélecteur rotatif à quatre crans, AMOUNT en bouton façon Moog, AM DIR à deux crans ; carte
    **PLACE DANS LE SIGNAL** : chaîne WT + chaîne FM → CROSS AUDIO → chaîne globale.
  - Pointillé gris quand un réglage est sans effet (règles de pertinence du produit) : AMOUNT en MIX ; AM DIR hors du
    mode AM.

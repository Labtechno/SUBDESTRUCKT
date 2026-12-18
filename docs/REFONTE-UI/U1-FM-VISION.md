# Refonte de l'interface, lot U1 — page FM de SOUND DESIGN

Notes de travail de la page FM, décisions du propriétaire recopiées mot pour mot et datées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Contrat de contenu : [inventaire](U1-INVENTAIRE-SOUND-DESIGN.md), § 2.

## Démarche et structure

- 17 décembre 2026 : « Proposez, même logique » (même démarche que WAVETABLE).
- Découpage choisi : **« 3 onglets par étape »** — RÉSEAU (qui transforme qui) · ACCORD & SOURCE · JEU & MIX ; les
  quatre opérateurs côte à côte dans chaque onglet. Noms provisoires, comme pour WAVETABLE.
- Accent du moteur FM (orange de la direction artistique) à la place du cyan de la table d'ondes.

## Onglet 1 — RÉSEAU

- Proposition V1 du chef de projet : [U1-FM-ONGLET1-V1.png](maquettes/U1-FM-ONGLET1-V1.png), **validée** le
  17 décembre vers 23 h 58 (grille des 16 liaisons et trait « vers le mix » compris).
  - **À gauche, RÉSEAU** : STRUCTURE DE DÉPART en liste (10 choix, comme la liste des tables), avec son aperçu et
    APPLIQUER ; dessous, le grand réseau « QUI TRANSFORME QUI ? » : les quatre opérateurs à place fixe (ratio et onde
    rappelés), une flèche par liaison (épaisseur = intensité, valeur affichée), la boucle sur l'opérateur, et en bas
    « VERS LE MIX » avec un trait depuis chaque opérateur entendu. Glisser pour relier et clic sur une flèche, comme
    aujourd'hui.
  - **À droite, ONDE** : l'écran FM WAVE à la même place que l'écran de WAVETABLE (sortie FM, sinus de la note en
    gris) ; carte **LIAISON CHOISIE** : SOURCE et TRANSFORME en sélecteurs rotatifs (4 crans), INTENSITÉ en bouton façon
    Moog, RELIER ou RETIRER et l'état de la liaison ; carte **TOUTES LES LIAISONS** : les 16 intensités en grille
    (lignes : source, colonnes : transformé ; diagonale : boucles), clic sur une case pour la choisir ; carte
    **BOUCLES** : DÉPART DES BOUCLES en sélecteur rotatif à deux crans.
  - **Même logique que WAVETABLE** : pointillé gris pour ce qui est sans effet (flèche à intensité nulle ; opérateur
    qui ne va pas au mix et ne transforme rien d'audible).
  - Nouveautés d'interface à valider : la grille des 16 intensités et le trait « vers le mix » (affichage et sélection
    seulement, aucune fonction de son nouvelle).

## Onglet 2 — ACCORD & SOURCE

- Proposition V1 du chef de projet : [U1-FM-ONGLET2-V1.png](maquettes/U1-FM-ONGLET2-V1.png), **validée** le
  18 décembre vers 0 h 02.
  - **En haut à gauche, HAUTEURS** : une règle des ratios (de ×0.25 à ×16, par octaves, lignes des harmoniques de la
    note) avec une ligne par opérateur : son onde et sa position. Sur une ligne : son harmonique ; entre deux lignes :
    son métallique.
  - **En haut à droite, ONDE** : l'écran FM WAVE, à la même place que dans les autres onglets.
  - **En bas, les quatre opérateurs côte à côte** (choix du propriétaire), chacun avec son rôle dans le réseau en
    sous-titre : ACCORD (RATIO en bouton façon Moog, TUNING en sélecteur rotatif à deux crans, FIXED, COARSE, FINE,
    OFFSET) et SOURCE (WAVE en liste, 9 choix ; WT X et WT Y).
  - Pointillé gris quand un réglage est sans effet (règles de pertinence du produit) : FIXED quand TUNING est sur RATIO
    (et RATIO quand il est sur FIXED) ; WT X et WT Y quand l'onde n'est pas la table d'ondes ; l'opérateur sans effet
    audible sur la règle.

## Onglet 3 — JEU & MIX

- Proposition V1 du chef de projet, à valider : [U1-FM-ONGLET3-V1.png](maquettes/U1-FM-ONGLET3-V1.png).
  - **En haut à gauche, MIX** : un plan niveau (bas-haut) et panoramique (gauche-droite) où chaque opérateur entendu est
    un point qu'on peut glisser (LVL et PAN, interface seule) ; dessous, le bac « SILENCIEUX » des opérateurs qui
    transforment sans être entendus (en glisser un vers le haut le rend audible) ; à droite, GRAIN GLOBAL en bouton façon
    Moog, avec la phrase actuelle (« Dose les CHAR des opérateurs. Tous à 0 : aucun grain ajouté. »).
  - **En haut à droite, ONDE** : l'écran FM WAVE, à la même place.
  - **En bas, les quatre opérateurs côte à côte** : INTERACTIONS (MOD en sélecteur rotatif à 4 crans, COUPL. à 2 crans,
    CHAR), DÉPART (PH MODE à 3 crans, SYNC et ENABLE à 2 crans), VERS LE MIX (LVL, PAN, MUTE à 2 crans).
  - Pointillé gris quand un réglage est sans effet (règles de pertinence du produit) : MOD pour un opérateur que rien ne
    transforme ; COUPL. pour un opérateur qui ne transforme rien ; PAN quand l'opérateur n'est pas entendu ; GRAIN GLOBAL
    quand tous les CHAR sont à 0.
- Retouche demandée (18 décembre, 0 h 06) : « cadran niveau et panoramique : propose moi un cadran plus ludique moin
  ennuyeux ». Trois propositions, mêmes réglages (LVL et PAN de chaque opérateur), silencieux à part :
  [planche](maquettes/U1-FM-MIX-PROPOSITIONS.png) — 1 SCÈNE (plus près de l'auditeur = plus fort, gauche-droite =
  panoramique, silencieux en coulisses) ; 2 CONSOLE (fader, panoramique et LED par opérateur) ; 3 BULLES (taille de la
  bulle = niveau, place = panoramique).
- Choix du propriétaire : **« 1 — Scène »**. Maquette V2 : [U1-FM-ONGLET3-V2.png](maquettes/U1-FM-ONGLET3-V2.png),
  **validée** le 18 décembre vers 0 h 14 (les trois onglets de FM sont validés) : glisser un opérateur sur la scène (plus près de vous, plus fort ; à gauche ou à droite, panoramique) ; les
  silencieux attendent en coulisses et entrent en scène quand on les glisse ; le reste de l'onglet est inchangé.

## Scène : opérateurs au même endroit, décidé le 18 décembre

- Relevé par Codex (plan U1, Q5b). Décision du propriétaire vers 11 h 29 : « Les boules s'écartent (Recommandé) ».
- Règle : quand deux boules ou plus se recouvrent (centres plus proches que le diamètre d'une boule), elles se placent
  côte à côte, à l'horizontale, centrées sur leur position commune, dans l'ordre des numéros (OP1 à gauche), écartées du
  diamètre d'une boule plus 4 px ; chacune garde son nom. L'écart est seulement visuel : LVL et PAN ne changent pas.
  Chaque boule s'attrape séparément ; pendant le glissement, la boule tenue suit le pointeur et les autres reprennent
  leur place. Les coulisses (opérateurs à LVL nul) ne changent pas.

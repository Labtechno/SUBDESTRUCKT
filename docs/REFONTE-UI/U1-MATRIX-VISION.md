# Lot U1 — page MATRIX : vision et maquettes

- Choix du propriétaire (18 décembre 2026, vers 1 h 28) : « MATRIX : proposez ». Dernière page de SOUND DESIGN.

## Ce que la page doit garder (lecture seule du moteur et de l'interface actuelle)

- **Moteur** (source/core/ModMatrix.h et .cpp) : 64 liaisons au plus. Une liaison : SOURCE (37 sources), DESTINATION
  (réglages continus), AMOUNT (−100 à +100 %), CURVE (Linear, Exponential, Logarithmic, S-Curve, Stepped, Fold, Custom
  de 2 à 8 points), MODE (Unipolar / Bipolar, c'est-à-dire polarité et décalage), VIA (une seconde source) et sa part,
  SMOOTH (0 à 1000 ms), RATE (Control / Audio ; 16 liaisons Audio au plus), ON, LOCK (protégée de Randomize / Mutate).
- **Règles à montrer** : une liaison Audio vers un réglage qui ne l'accepte pas reste inactive, avec sa raison ; au-delà
  de 16 liaisons Audio, inactive (budget) ; suiveurs et Y2 : la destination doit être en aval du son écouté, sinon la
  liaison est refusée ; une boucle entre macros est refusée ; pas plus de 64 liaisons.
- **Interface actuelle** (ui/MatrixPage.cpp) : filtres ALL, ACTIVE, INACTIVE, MODULATED ; recherche « Filter source /
  dest... » ; CARTES ou TABLE ; + Add link ; colonnes ON, SOURCE, AMOUNT, DESTINATION, MODE, CURVE, VIA ; réseau des
  sources et des familles de réglages (WT, FM, CROSS, DST, FLT, ENV/LFO, OUT) ; édition avancée (courbe, SMOOTH, RATE,
  LOCK, REMOVE). Couleurs des familles de sources : celles du produit (ui/Components.cpp).

## Proposition V1 — à valider

[U1-MATRIX-V1.png](maquettes/U1-MATRIX-V1.png). Exemple : les liaisons dessinées dans les onglets de MODULATION, plus
VELOCITY → FLT WT CUTOFF et MACRO 1 → ENV 1 ATTACK en Audio (inactive) ; liaison 4, CHAOS → FLT WT CUTOFF, choisie.

- **Barre du haut**, à la place des onglets : ALL · ACTIVE · INACTIVE · MODULATED, recherche, LINKS 6 / 64, + ADD LINK.
- **À gauche, LIAISONS** :
  - **RÉSEAU**, façon panneau à prises : les sources par familles (MIDI, ENV, LFO, HASARD, MACRO, SUIVEURS, Y2,
    TENSOR) à gauche, les familles de réglages à droite, avec une prise par réglage relié et une prise « + » ; une
    liaison est un câble à la couleur de la famille de sa source ; sa pastille donne l'AMOUNT ; câble en pointillé et
    pastille « ! » : liaison inactive ; clic sur un câble : la liaison est choisie.
  - **LISTE** : les mêmes liaisons (CARTES ou TABLE ; ON, SOURCE, AMOUNT, DESTINATION, MODE, CURVE, VIA), la liaison
    choisie en surbrillance, l'inactive en pointillé, sa raison écrite sous la liste.
- **À droite, EFFET** :
  - l'écran à la même place : le réglage sans la liaison (BASE, en pointillé) et avec (EFFET), sur les 4 dernières
    secondes ; vue COURBE : la courbe de transfert, points CUSTOM à glisser ;
  - carte **RÉGLAGES** : SOURCE → DESTINATION, ON, LOCK, REMOVE, AMOUNT en bouton façon Moog, MODE, VIA et VIA AMT,
    SMOOTH, RATE ;
  - carte **COURBE** : les 7 courbes en cases, chacune avec son dessin ; clic pour choisir.
- Pointillé gris quand un réglage est sans effet : liaison inactive (avec sa raison) ; VIA AMT quand VIA est sur None.
- **Gestes proposés, nouveaux dans MATRIX** (ils existent dans les réseaux FM et CROSS) : tirer un câble d'une source
  vers une famille de réglages crée la liaison (la liste de ses réglages s'ouvre ; ceux qu'une source ne peut pas
  atteindre sont grisés, avec la raison) ; glisser la pastille règle l'AMOUNT. Décision du propriétaire demandée.
- À vérifier par Codex avant le code : l'écran EFFET (valeur du réglage, avec et sans la liaison, dans le temps) à
  partir de ce que le moteur publie déjà, sans toucher au moteur. Si le moteur devait être touché : rapport distinct et
  autorisation préalable du propriétaire.

## Réponses du propriétaire à la V1 (18 décembre, vers 1 h 44)

- Maquette : « Sur le principe je valide mais si ma liste de liaisons dépasse largement ce que tu me montre en exemple .
  Image 25 liasons . Comment accède au liasons en bas de la liste ? Je pourrais scroll ? ».
- Gestes du réseau : « Oui, les ajouter (Recommandé) » — tirer un câble pour créer une liaison, glisser la pastille pour
  l'AMOUNT.
- Longue liste, vers 1 h 56 : « Défiler + séparation (Recommandé) ».

## Proposition V2, partie gauche — validée le 18 décembre vers 2 h 01 (« Oui, valider »)

[U1-MATRIX-V2-LISTE.png](maquettes/U1-MATRIX-V2-LISTE.png), avec 25 liaisons d'exemple, toutes permises par le moteur.

- La liste défile (molette ou barre de défilement) ; raccourcis : recherche, filtres, clic sur un câble ou une prise
  (la liste se place sur la liaison).
- Une séparation à tirer entre le réseau et la liste : en bas, le réseau en grand et 6 liaisons visibles ; tirée vers le
  haut, 22 liaisons visibles et le réseau réduit à la liaison choisie ; entre les deux, le réseau rapetisse.
- Avec beaucoup de câbles : celui de la liaison choisie reste vif, les autres s'estompent ; seule la liaison choisie
  garde sa pastille (les autres au survol).
- Dans chaque famille de réglages, les réglages reliés sont rangés en colonne, pour tenir même nombreux.
- La partie droite (EFFET) ne change pas.

## Réseau avec beaucoup de réglages modulés : planche V3, validée le 18 décembre

- Problème relevé par Codex (plan U1, Q11) : au-delà d'environ 20 réglages distincts, la colonne des réglages du réseau
  dépasse son cadre (628 × 430). Choix du propriétaire (18 décembre, vers 10 h 53) : « A · « + N autres » ».
- Planche à l'échelle réelle : [U1-MATRIX-V3-DENSE.png](maquettes/U1-MATRIX-V3-DENSE.png), script
  `maquettes/u1_matrix3.py`, 64 liaisons vers 40 réglages (exemple fictif).
- Règle dessinée : chaque famille montre ses premiers réglages, autant que la hauteur le permet ; **à pleine charge, 2 par
  famille** (le croquis du choix en montrait 4, qui ne tiennent pas) ; le reste derrière « + N autres », dépliable au clic ;
  famille dépliée : les autres se replient sur leur en-tête et leur « + N autres » ; « replier » la referme ; famille
  dépliée trop longue : elle défile dans son encadré. Le réglage de la liaison choisie reste toujours visible. Un câble vers
  un réglage replié aboutit à la prise de « + N autres ». En-tête de famille : nombre de réglages et de liaisons.
- Correction sans effet visible, relevée par Codex : colonnes de la liste 618 px pour 616 ; VIA passe de 90 à 88 px.
- La liste du bas (V2 validée) ne change pas.
- **Validée par le propriétaire vers 10 h 56 : « Oui, valider ».**

## Ajout de liaison et vue CARTES : décisions du 18 décembre (vers 11 h 07)

- **Bouton « + ADD LINK » de la barre du haut : retiré** (« Retirer le bouton ») ; la barre garde ALL · ACTIVE ·
  INACTIVE · MODULATED, la recherche et LINKS {n} / 64.
- **Dernière ligne de la liste, « + Add link » : gardée** (« Non, la garder ») : la source, puis le réglage, comme
  aujourd'hui ; elle suit la liste en TABLE (dernière ligne, au bout du défilement).
- **Vue CARTES : retirée** (« Retirer CARTES (Recommandé) ») : plus de bascule CARTES · TABLE, plus de bascule EDITER /
  REPLIER des cartes ; la liste est en TABLE seule ; la carte RÉGLAGES de droite (V1) garde tous les réglages de la
  liaison choisie (SOURCE, DESTINATION, ON, LOCK, REMOVE, AMOUNT, MODE, VIA, VIA AMT, SMOOTH, RATE, COURBE).
- Restent : clic droit d'assignation sur les commandes, câble tiré sur le réseau.
- Les maquettes V1 et V2 montrent encore « + ADD LINK » et « CARTES · TABLE » : ces deux éléments sont à ignorer.

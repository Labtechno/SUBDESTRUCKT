# Refonte de l'interface, lot U1 — page PROCESS de SOUND DESIGN

Notes de travail de la page PROCESS, décisions du propriétaire recopiées mot pour mot et datées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Contrat de contenu : [inventaire](U1-INVENTAIRE-SOUND-DESIGN.md), § 4.

## Démarche et structure

- 18 décembre 2026 : « Proposez, même logique ».
- Découpage choisi : **« Un onglet par chaîne »** — CHAÎNE WT · CHAÎNE FM · CHAÎNE GLOBALE ; FILTER, DESTRUCT 1 et 2 en
  grand ; SORTIE & ACTIONS avec la chaîne globale. Noms provisoires.

## Onglet 1 — CHAÎNE WT

- Proposition V1 du chef de projet, à valider : [U1-PROCESS-ONGLET1-V1.png](maquettes/U1-PROCESS-ONGLET1-V1.png).
  - **À gauche, la chaîne** dans l'ordre réel : entrée (son de la table), FILTER, DESTRUCT 1, DESTRUCT 2, vers CROSS
    AUDIO. Chaque module montre l'onde après lui (comme la chaîne de Z) ; FILTER : TYPE en sélecteur rotatif à cinq crans
    (OFF, F1 à F4) et les réglages du type choisi (F1 MODE en liste, 7 choix) ; DESTRUCT : TYPE en liste (9 choix) et les
    réglages du type choisi ; module sur OFF en pointillé, « signal traversant ». Clic sur un module pour le choisir.
  - **À droite, ONDE** : l'écran à la même place (entrée en gris, sortie de la chaîne en cyan) ; carte **MODULE
    CHOISI** : réglages communs du module (pour FILTER : POS, STEREO, EXC, ARM en sélecteurs rotatifs ; SPREAD, EXC LVL,
    MIX, OUT) ; carte **ORDRE DANS LA CHAÎNE** (PRE : FILTER → D1 → D2 ; POST : D1 → D2 → FILTER).
  - Pointillé gris quand un réglage est sans effet : module sur OFF ; EXC LVL quand EXC est sur OFF.
- Retouche demandée (18 décembre, 0 h 46) : « Le filtre doit etre d'une couleur , destruct 1 d'une autre couleur ,
  destruct 2 d'une autre couleur. Dans le cadran de l'onde je veux voir la curve ou la courbe appliqué sur l'onde a la
  couleur de l'effet correspondant ». Le cahier de la direction artistique demande une validation pour toute nouvelle
  couleur d'accent : trois jeux proposés ([planche](maquettes/U1-PROCESS-COULEURS.png)) — A ciel, ambre, rose (trois
  nouvelles couleurs) ; B nuances du cyan de la chaîne ; C cyan, céramique, titane (aucune nouvelle couleur). Dans
  l'écran : l'entrée en gris, puis l'onde après chaque module, à la couleur du module.
- Choix du propriétaire : **« A — Ciel, ambre, rose »** (amendement de la palette pour les modules de PROCESS : FILTER
  #5AA9FF, DESTRUCT 1 #F2B33D, DESTRUCT 2 #FF6FA8, dans les trois chaînes). Maquette V2 :
  [U1-PROCESS-ONGLET1-V2.png](maquettes/U1-PROCESS-ONGLET1-V2.png), **validée** le 18 décembre vers 0 h 53 (CHAÎNE FM
  et CHAÎNE GLOBALE suivent ce modèle) : chaque module à sa couleur (barre de
  titre, réglages, petit écran) ; dans l'écran ONDE, l'entrée en gris puis l'onde après FILTER, après DESTRUCT 1 et après
  DESTRUCT 2, chacune à la couleur de son module ; DESTRUCT 2 actif dans l'exemple (D1 Variable Rate Crusher).

## Onglets 2 et 3 — CHAÎNE FM et CHAÎNE GLOBALE

- Sur le modèle de CHAÎNE WT validé : [U1-PROCESS-ONGLET2-V1.png](maquettes/U1-PROCESS-ONGLET2-V1.png) (entrée : son de
  la FM ; titre à la couleur de la FM) et [U1-PROCESS-ONGLET3-V1.png](maquettes/U1-PROCESS-ONGLET3-V1.png) (entrée :
  sortie de CROSS AUDIO ; vers la sortie du plugin), **validées** le 18 décembre vers 0 h 58 (les trois onglets de
  PROCESS sont validés).
- CHAÎNE GLOBALE porte en bas à droite **SORTIE & ACTIONS** : LIMITER en sélecteur rotatif à deux crans, CEILING (sans
  effet quand LIMITER est sur OFF), EXCITE (sans effet tant qu'aucun filtre n'est en excitation MANUAL), CAPTURE (gèle les
  modules D2 et S2 actifs). La carte « ordre dans la chaîne » des deux autres onglets y est remplacée ; l'ordre reste
  visible dans la chaîne de gauche.

## Vues HARMONIQUES et 3D de l'écran

- Question du propriétaire (18 décembre, vers 1 h 00) : « Mais voit on l'effet applique sur la vue harminiques et 3D ? ».
- Proposition **validée** le 18 décembre vers 1 h 03 : [U1-PROCESS-VUES.png](maquettes/U1-PROCESS-VUES.png) — mêmes
  couleurs dans les trois vues.
  HARMONIQUES : barres grises = harmoniques de l'entrée, puis une ligne par module (après FILTER, après DESTRUCT 1, après
  DESTRUCT 2) à sa couleur. 3D : l'onde à chaque étape, de l'entrée au fond jusqu'à la sortie devant, chaque étape à la
  couleur de son module. Valable pour les trois chaînes.

## Points repérés par le chef de projet avant le codage (18 décembre, vers 2 h 30)

- Exemple incomplet dans [U1-PROCESS-ONGLET3-V1.png](maquettes/U1-PROCESS-ONGLET3-V1.png) : le module S2 Spectral Freeze
  ne montre que FFT, FREEZE, DECAY et BLUR ; il porte sept réglages (avec TILT, DRIFT et SHIFT), qui restent tous
  accessibles. Erreur de dessin, signalée au propriétaire.
- Types les plus fournis, non dessinés sur les trois maquettes des chaînes : F3 (7 réglages propres), F4 Modal (9), Y1
  (8), D2 (8 avec FB MODE), Y2 (7), S2 (7). Dessinés et validés depuis : section suivante.
- Le panneau SIGNAL FLOW actuel n'est pas dessiné tel quel : le plan dira ce que les trois chaînes en reprennent.

## Modules les plus fournis : planches validées le 18 décembre

- Demande du propriétaire (réponse lue vers 7 h 10) : « Oui, dessinez-les (Recommandé) ».
- **Validées par le propriétaire le 18 décembre, réponse lue vers 8 h 23 : « Oui, valider ».** Les deux planches sont des
  images de référence, pour les trois chaînes.
- Planches à l'échelle réelle des maquettes validées (module 668 × 160, carte du module choisi 686 × 212) :
  [filtres F3 et F4](maquettes/U1-PROCESS-FOURNIS-FILTRES-V1.png),
  [destructions Y1, D2, Y2, S2, S1 et N2](maquettes/U1-PROCESS-FOURNIS-DESTRUCTIONS-V1.png).
- **Règle validée** : les réglages du type se rangent dans le module, dans l'ordre du produit, au pas des maquettes
  validées ; ceux qui ne tiennent pas vont à droite, dans la carte du module choisi, dans un cadre « SUITE · {type} »,
  avec les réglages communs. Le module et son petit écran ne changent pas. À l'écran, en anglais : « MORE · {type} »
  ([lexique](U1-LEXIQUE-EN.md), § 6).
- **Ce que les planches remplacent** : pour la carte du module choisi du filtre, la disposition des réglages communs
  dessinée sur les maquettes des trois chaînes ; pour S2, l'exemple incomplet de
  [U1-PROCESS-ONGLET3-V1.png](maquettes/U1-PROCESS-ONGLET3-V1.png). Tout le reste de ces maquettes fait toujours foi.
- Sur les planches, les titres gris au-dessus de chaque exemple (« F3 NONLINEAR · 7 réglages : … ») et les deux lignes
  du haut sont des mentions de maquette, hors produit.
- Résultat, type par type : F3 Nonlinear, 4 dans le module (F3 MODE, CUTOFF, RES, KEY) et 3 dans SUITE (DRIVE, BIAS,
  CHAR) ; F4 Modal, 4 (CUTOFF, KEY, MODAL, MODES) et 5 (DECAY, DAMP, BRIGHT, INHARM, FREEZE) ; Y1, 7 et 1 (MAKEUP) ; D2,
  6 et 2 (FREEZE, FB MODE) ; Y2, 6 et 1 (DETECT) ; S2, 6 (FFT, FREEZE, DECAY, BLUR, TILT, DRIFT) et 1 (SHIFT) ; S1 et N2 :
  tout tient ; F1, F2, N1 et D1 : comme sur les maquettes validées.
- **Retouche de la carte du filtre, validée avec les planches** : pour faire place à SUITE, ses réglages communs se resserrent à gauche
  (POS, STEREO, EXC en haut ; SPREAD, MIX, OUT, EXC LVL et ARM en bas ; la phrase sur EXC LVL passe sur la ligne du
  titre). Même disposition pour tous les types de filtre, pour que les réglages ne changent pas de place.
- Les valeurs longues (« 0.000 cyc », « 0.0 dB/oct ») demandent une cellule un peu plus large que les 64 px du bouton.

## Onglet 4 — FULL CHAIN (vue d'ensemble, ancien SIGNAL FLOW), validé le 18 décembre

- Choix du propriétaire, vers 10 h 42 : « B » (4e onglet dans PROCESS ; les trois onglets validés ne changent pas).
- Proposition V1 : [U1-PROCESS-ONGLET4-V1.png](maquettes/U1-PROCESS-ONGLET4-V1.png), script `maquettes/u1_process4.py`.
  Tout le contenu du SIGNAL FLOW actuel, sur toute la largeur : 1 · de la note à CROSS AUDIO (VOIX et AMP, WAVETABLE et
  FM, BALANCE après AMP, chaînes WT et FM avec PRE ou POST, CROSS AUDIO et son mode) ; 2 · de CROSS AUDIO à la sortie
  (chaîne GLOBALE, GAIN, LIMITER, SORTIE : crête mesurée, HOLD, LIM, ELP, CLIP) ; ÉTAT (transport, autonomie, sortie,
  latence annoncée à l'hôte). Couleurs des modules validées. Barre sous un module : réglage effectif, comme aujourd'hui.
- Gestes : clic sur un module, liste de son type (raccourci actuel, inchangé) ; **nouveau, validé** : « ouvrir
  l'onglet › » au-dessus de chaque chaîne.
- **Validé par le propriétaire vers 10 h 48** : « Oui, valider » ; nom : « FULL CHAIN » (onglet et titre du panneau ; le
  titre « SIGNAL FLOW » dessiné devient FULL CHAIN) ; geste « ouvrir l'onglet › » : « Oui, le garder ».

## Compléments : poignée Y2 et légende de CAPTURE, décidés le 18 décembre

- Relevés par Codex (plan U1, Q2c et Q7c). Planche : [U1-PROCESS-COMPLEMENTS-V1.png](maquettes/U1-PROCESS-COMPLEMENTS-V1.png),
  script `maquettes/u1_process_complements.py`.
- **Poignée de la source Y2** (existe aujourd'hui, absente des maquettes) : quand un emplacement DESTRUCT est sur Y2
  Envelope Shaper, une poignée « Y2 {emplacement} » se place dans la ligne du titre du module, entre le type et
  « CHOISI » ; on la glisse sur un bouton pour créer une liaison depuis cette source, comme aujourd'hui.
- **Légende de CAPTURE** : « gèle D2 / S2 actifs » (maquette de GLOBAL CHAIN) est faux ; proposé : « garde une copie de
  D2 / S2 · sauvée avec le preset » ; en anglais « keeps a copy of D2 / S2 · saved with the preset ».
- **Décisions du propriétaire vers 11 h 16** : poignée Y2, « La retirer » (les six poignées Y2 disparaissent ; Y2 reste
  branchable par le clic droit sur un bouton et dans MATRIX) ; CAPTURE, « Oui, corriger (Recommandé) ». Seule la partie 2
  de la planche fait référence.

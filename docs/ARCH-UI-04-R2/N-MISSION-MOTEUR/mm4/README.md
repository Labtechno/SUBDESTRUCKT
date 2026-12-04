# MM-4 — options des LFO : délai, montée progressive, lissage, une fois

Demande de la recette (1er déc.), cahier des charges validé le 2 déc., ajout de paramètres accepté le 2 déc., verrou de
`source/` levé pour MM-2 à MM-5 le 3 déc. (22 h 08). Décision du 4 déc. (lue à 06 h 59) : **pas de mode unipolaire au
LFO** (celui des liaisons suffit) ; 4 options par LFO, **16 nouveaux paramètres**.

## 1. Conception (écrite le 2026-12-04 à 07 h 28, avant tout code)

Choix de Claude, réversibles tant que rien n'est publié :

- Paramètres ajoutés après les 718 (indices 718 à 733), version 5 (format d'état 5 de MM-3) : pour chaque LFO,
  `lfoN.delay` « LFOn Delay » (0 à 10 s), `lfoN.rise` « LFOn Rise » (0 à 10 s), `lfoN.smooth` « LFOn Smooth » (0 à
  1 s), `lfoN.oneshot` « LFOn One Shot » (Off / On). Défauts 0 / Off. Les trois durées sont automatisables et
  modulables, comme les autres durées ; « One Shot » suit Sync et Retrigger (non automatisable). Hors Randomize /
  Mutate, comme MM-3.
- Tout est appliqué **après** la forme du LFO, dans cet ordre : une fois (valeur tenue) → délai et montée (gain) →
  lissage. Classe à part (`LfoShaper`) ; **toutes les options à 0 / Off : la sortie du LFO est celle d'avant, au bit
  près** (aucun calcul).
- Déclenchement : la note qui relance déjà les LFO en mode « Note » (même événement) relance aussi le délai, la montée
  et le cycle unique, en mode Free comme en mode Note.
- Délai : sortie 0 (le centre d'un LFO bipolaire) pendant le délai. Montée : gain linéaire de 0 à 1 sur la durée.
  Lissage : filtre à un pôle de constante de temps « Smooth » (aucun dépassement par construction). Une fois : à la
  note, la phase repart de l'offset de phase, le LFO fait **un seul cycle**, puis garde sa dernière valeur jusqu'à la
  note suivante.

## 2. Critères (écrits le 2026-12-04 à 07 h 28, avant tout code ; ceux du cahier, précisés)

- **MM4-01** (cahier) : réglages à 0 / Off = son actuel à l'échantillon près. Mesure : (a) `LfoShaper` à 0 / Off rend
  son entrée au bit près sur 10 000 suites tirées (formes, relances) ; (b) suite du cœur : statuts de la base (rendus
  figés des LFO compris, RM-LFO-01).
- **MM4-02** (cahier) : une fois = un seul cycle puis valeur tenue. Mesure : formes Sine, Triangle, Saw Up, Saw Down,
  Square et Custom ; 0,5 / 2 / 20 Hz ; 44,1 / 48 / 96 kHz (fréquence moteur) : après la note, la sortie suit le LFO
  pendant une période (fs / fréquence, ±1 échantillon) puis reste constante, égale à sa dernière valeur du cycle ; la
  note suivante relance un cycle.
- **MM4-03** (cahier) : lissage sans dépassement. Mesure : entrée carrée ±1, lissages 1 ms à 1 s : sortie toujours dans
  [−1 ; +1], chaque transition monotone, 63 % du saut atteint en une constante de temps (±1 échantillon) ; lissage 0 =
  entrée au bit près.
- **MM4-04** (délai et montée) : sortie exactement 0 pendant le délai (délai × fs ±1 échantillon) ; pendant la montée,
  gain = temps écoulé / montée (écart ≤ 1e-9) ; relance à chaque note.
- **MM4-05** (interface) : selon la décision du propriétaire sur la place des 16 réglages (la plaque LFO de la page
  MODULATION est pleine) — question posée avant tout code d'interface.
- **MM4-06** : écoute (déléguée ; le jugement d'oreille reste signalé comme tel).

## 3. Journal
- **Moteur (de 07 h 29 à 07 h 33)** : classe `LfoShaper` (`source/dsp/ModSources.h`) ; 16 paramètres en fin de
  `ParamTable.inc` (version 5) ; `Engine` : options lues sur les valeurs effectives (modulées), appliquées après la forme
  de chaque LFO ; la note qui relance les LFO relance aussi délai, montée et cycle unique (« une fois » relance la phase).
- **Valeurs attendues changées, déclarées (07 h 35)** : listes figées d'identifiants (+16, identifiants VST3 par la
  formule du fichier), D2R-01 et ZC-01 (718 → 734), D2R-02 (le preset de format 3 du banc retire aussi les options des
  LFO), UI04-INV et ID-UNIQ (718 → 734).
- **Mesure (07 h 34 à 07 h 43)** : MM4-01 **PASS** ((a) 10 000 suites, 5 120 000 échantillons, 0 écart ; (b) suite du
  cœur : statuts de la base plus MM3 et MM4, 199 critères) ; MM4-02 **PASS** (54 cas, 0 écart) ; MM4-03 **PASS**
  (4 lissages, 0 dépassement) ; MM4-04 **PASS** (8 cas, 0 écart).
- **Interface : question au propriétaire (07 h 44)** : la plaque LFO de la page MODULATION est pleine (6 réglages par
  LFO) ; la place des 16 réglages lui revient. Branche locale `mm4-local`, non publiée tant que la couverture
  (UI04-COV, AX-01) n'est pas tenue.
- **Décision du propriétaire (lue le 2026-12-04 à 07 h 47)** : **« Bouton OPTIONS par LFO (Recommandé) »** — un clic
  remplace les 6 réglages du LFO par ses 4 options (DELAY, RISE, SMOOTH, ONE SHOT), un autre clic revient ; rien d'autre
  ne bouge.

### Précisions de MM4-05, écrites le 2026-12-04 à 07 h 47, avant le code de l'interface

Réalisation retenue (décision du propriétaire) : dans chaque rangée LFO de la page MODULATION, un bouton **OPTIONS**
(dans la ligne de titre de la rangée, à droite) ; un clic remplace les 6 réglages de ce LFO (SHAPE, RATE, SYNC, PHASE,
DIV, RETRIG) par ses 4 options (DELAY, RISE, SMOOTH, ONE SHOT) aux mêmes places ; un autre clic revient. État de
l'éditeur seulement (ni preset ni projet), comme le zoom. Pour la couverture, la page MODULATION expose un second
contexte « options montrées » (mécanisme des sous-contextes déjà utilisé par ENGINEERING).

- (a) **couverture** : UI04-COV, UI04-BIND et AX-01 à 734 / 734 ; UI04-INV et ID-UNIQ à 734 ;
- (b) **bascule** : pour chaque LFO, un clic montre ses 4 options et cache ses 6 réglages, les autres LFO ne changent
  pas, un second clic revient ; aucun paramètre écrit (valeurs identiques avant et après) ;
- (c) **disposition** : options montrées, aux tailles et règles de RM-LAY-01 (1440 × 900, 1920 × 1200 : aucune
  page qui défile, aucun chevauchement, aucune commande coupée) et RM-LAY-02 (1180 × 760, 960 × 640) ;
- (d) **bouton accessible** : rôle bouton, titre « LFOn options », état coché quand les options sont montrées ;
  identifiants `action:sound.mod.lfoN.options` enregistrés.
- **Interface, premier jet (07 h 48 à 07 h 57)** : bouton OPTIONS (bascule) par LFO, **sous l'aperçu** — la ligne de
  titre n'a qu'environ 45 px libres entre la poignée « drag » et la grille ; **l'aperçu perd 24 px de hauteur** (écart
  à « rien d'autre ne bouge », à signaler au propriétaire). Les 4 options prennent les places des 6 réglages.
  MM4-05 **PASS** au banc ciblé ((d) mesuré sur le titre et l'état de bascule : ce montage sans fenêtre native n'a pas
  de gestionnaire d'accessibilité, précision déclarée).
- **Suite complète (07 h 58)** : couverture 734 / 734 (UI04-COV, UI04-BIND, AX-01), mais 5 nouveaux échecs :
  RM-TAB-01 et COV-R1 (le second contexte « options montrées » de la page compte comme un sous-onglet et change les
  dénominateurs publiés) ; B204-APPLY (DELAY, RISE, SMOOTH, ONE SHOT hors de la table des libellés) ; FC-BUNDLE et
  FD-CREATE-MOD (réseau d'ENGINEERING, cause à établir). Suite : remplacer le second contexte par une exploration qui
  clique les boutons OPTIONS (adaptation déclarée d'UI04-COV et d'AX-01), libellés à faire valider, enquête réseau.
- **Suite (08 h 00 à 08 h 07)** : S64 (FC-BUNDLE, FD-CREATE-MOD) ramené au registre d'origine de 703 paramètres, sa
  définition en F-01 / F-02 (déclaré) : PASS ; bouton OPTIONS passé à 24 px (cellule R1 ; l'aperçu perd 28 px) ;
  RM-TAB-01 exclut le contexte OPTIONS, qui n'est pas un onglet (aucune rangée d'onglets dessinée : déclaré) : PASS.
  **Restent** : COV-R1 (republication des dénominateurs : 228 contextes au lieu de 216, précédent de R2-F) et
  B204-APPLY (DELAY, RISE, SMOOTH, ONE SHOT à valider puis à inscrire dans la table des libellés). Interrompu à 08 h 07
  pour les essais dans Reason (version dfd1008 installée par le propriétaire).

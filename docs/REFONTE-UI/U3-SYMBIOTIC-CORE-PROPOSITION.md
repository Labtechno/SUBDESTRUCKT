# U3 PERFORMANCE · SYMBIOTIC CORE · proposition de réalisation (Claude, 21 décembre 2026)

Source : demande du propriétaire du 21 décembre 2026, 17 h 25. Elle comprend :
- le texte « Prompt-Claude-SYMBIOTIC-CORE.txt », recopié en annexe A ;
- la planche `maquettes/U3-CORE-REFERENCE-4-REPERES.jpg` ;
- la vidéo SYMBIOTIC-CORE.mp4 (5 s, 1440 × 1440, 60 i/s), gardée hors Git dans
  `~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/U3-CORE-REFERENCE/`.

Prototype vivant, avec les mêmes règles que ci-dessous et un son simulé : l'artefact « SYMBIOTIC CORE · prototype
vivant » de Claude. Il sert à juger l'aspect et la lisibilité du sens de l'influence. Ce n'est pas du code du produit.

## 1. Principe

Le cadran montre deux encres faites de particules. Le **cyan (WT)** forme des nappes souples ; l'**orange (FM)** forme
des filaments nerveux. Les deux sont plongées dans un volume noir. Chaque encre suit son propre courant. Un échange
consiste à **injecter le courant d'une encre dans celui de l'autre** : l'encre qui reçoit se déforme comme celle qui
donne. Une simple variation de lumière ou de vitesse ne suffirait pas.

- **Courant propre.** On définit une fonction de courant ψ, somme de quelques sinus, et la vitesse vaut son
  rotationnel. Le courant ne comprime donc jamais la matière : pas d'amas, pas de traits qui s'écrasent.
  - WT : 5 composantes de grande longueur d'onde, lentes, d'où les nappes amples.
  - FM : 10 composantes courtes et rapides, d'où les plis courts et les vibrations fines.
- **Inertie.** Chaque particule garde sa vitesse et rejoint la vitesse visée avec une constante de temps : 0,30 s
  pour WT (lourde), 0,12 s pour FM (vive). Les réglages lus sont lissés : montée en 0,35 s, retombée en 0,8 s.
- **Encre.** Chaque particule dépose un segment de sa position précédente à sa position actuelle, par addition.
  Ce dépôt s'efface d'environ 7 % par image pour WT et 9 % pour FM, ce qui laisse des traînées de fumée. L'encre naît
  de quelques buses qui tournent autour du centre de sa matière (4 pour WT, 6 pour FM). Ce sont elles qui forment
  nappes et filaments.
- **Violet.** Il apparaît seulement là où les deux encres se recouvrent : violet ≈ √(cyan × orange), renforcé par la
  force des échanges. Le cyan et l'orange restent lisibles l'un sur l'autre grâce à un mélange « écran » ; le violet
  remplace localement, il ne blanchit pas.
- **Ce qui est absent.** Aucun axe, quadrillage, réticule, texte ni tracé d'oscilloscope dans le cadran, conformément
  à la décision du propriétaire. Le fond est noir et le cadran carré, avec un bord doux circulaire : rien ne sort du
  volume.

## 2. Transmettre le mouvement d'une matière à l'autre

| Sens | Ce que reçoit la matière entraînée | Ce qu'on voit |
|---|---|---|
| WT → FM (kF) | On ajoute à la vitesse de chaque particule orange le courant WT au même point, retardé de 0,18 s, plus une longue vague. Le courant propre de FM est réduit de 60 % × kF. Le centre de l'orange glisse vers le cyan de 35 % × kF. | L'orange s'allonge et reprend la courbure de la vague cyan, avec un léger retard. |
| FM → WT (kR) | On ajoute à la vitesse de chaque particule cyan le courant FM, court, retardé de 0,18 s. Le courant propre de WT est réduit de 35 % × kR. Le centre du cyan glisse vers l'orange. | Des plis fins se propagent dans la nappe cyan et déforment son contour. |
| Les deux | Un tourbillon commun autour du centre, de force √(kF·kR). Les deux centres se rejoignent au milieu. Les tourbillons propres s'effacent. | Mouvements amples et vibrations fines dans un seul tourbillon ; le violet monte au contact. |
| CROSS LVL à 0 | kF et kR valent 0. | Chaque moteur actif garde sa vie propre ; les deux courants se frôlent. |

Le retard de 0,18 s est le signe qui permet de **lire la direction** : on voit la matière qui donne bouger d'abord,
puis la matière qui reçoit la suivre. La « longue vague » est elle aussi une fonction de courant (onde plane) : elle
étire la matière sans la comprimer.

## 3. Données déjà disponibles (aucune modification du moteur audio)

- **Force réelle des échanges.** Pour chaque sens, kF est la somme des |effectiveDepth| (`Telemetry::effectiveDepth`)
  des liaisons CrossForward, et kR celle des liaisons CrossReverse.
  - Ces valeurs sont prises après CROSS Master, `cross.dir` et le lissage, comme le calcule le moteur
    (`Engine::evaluateNetwork`, `testEffectiveDepth`). Seules les liaisons dont l'interrupteur est actif comptent.
  - La somme est ramenée entre 0 et 1 par une courbe douce, 1 − e^(−x/0,5).
  - Cela respecte le sens autorisé, les liaisons réellement actives et les valeurs modulées, sans relire la matrice.
  - Si `effectiveDepth` n'est pas publié pour une liaison, on prend base × Master × FWD (ou REV) × direction ;
    l'écart est consigné.
- **Vie propre de chaque moteur.** On calcule l'énergie RMS des 2 dernières périodes de la note, lue sur `wtScope` et
  `fmScope` au même indice d'échantillon (comme `CrossFigure::capture`). Elle passe par un suiveur : montée en 30 ms,
  retombée en 600 ms.
  - L'énergie règle la densité d'encre déposée et l'élan des particules.
  - Sans son, la matière ralentit, retombe et s'éteint.
- **Plis.** Le rapport RMS(différence première) / RMS(signal), divisé par la fréquence de la note, mesure la richesse
  de la forme d'onde. Il règle l'amplitude des composantes courtes de chaque matière : un son plus riche donne plus de
  plis.
- **Limite.** `wtScope` et `fmScope` sont lus à la sortie du réseau, donc échanges compris. Le **sens** de l'influence
  vient des liaisons et non d'une mesure causale tirée du signal : une telle mesure serait coûteuse et peu fiable.
  C'est l'approximation visuelle demandée par le point « si une information manque ». Aucune donnée nouvelle n'est
  nécessaire.

## 4. Coût graphique sur Mac

- **Rendu.** Dessin sur le processeur, dans une image ARGB de 256 × 256, agrandie en lissé dans le cadran, à
  30 images par seconde au plus.
  - Pas d'OpenGL, déprécié sur macOS, ni de nouvelle dépendance.
  - Aucun calcul sur le fil audio. Aucune allocation par image : tampons alloués une fois, dans le composant, sans
    variable statique mutable.
- **Champs de courant.** Ils sont calculés sur une grille 32 × 32, mise à jour à 30 Hz. Une copie retardée de 0,18 s
  est gardée dans un anneau de 6 grilles. Chaque particule lit la grille en bilinéaire au lieu d'évaluer des sinus.
- **Travail par image.**
  - 2 × 2 600 particules et environ 30 000 écritures de pixels.
  - Effacement de 2 × 65 536 valeurs.
  - Halo calculé au quart de résolution (64 × 64, flou séparable) et lu en bilinéaire.
- **Repos.** Cadran masqué, REACTIVE OFF ou autre page affichée : la minuterie s'arrête et la demande de scope est
  rendue (`setNetScopeDemand(false)`). Avec REACTIVE OFF, le cadran montre une image fixe de la matière au repos,
  calculée une fois à partir des réglages.
- **Critères à écrire avant la mesure.** Ils suivent le modèle GS/RK-COST :
  - temps de calcul et de dessin par image : médiane ≤ 1,0 ms, p95 ≤ 2,0 ms sur la machine de passage ;
  - 0 repeint cadran masqué ;
  - 0 allocation par image ;
  - son identique au bit près.
  Les seuils exacts sont soumis au propriétaire avec le plan de Codex.

## 5. Gestes, commandes et règles conservés

- **Gestes du pavé.** Glisser à l'horizontale règle CROSS WT>FM, glisser à la verticale règle FM>WT. Maj donne le
  réglage fin. Double-clic remet les valeurs par défaut. Chaque glissement est une transaction d'annulation.
- **Commandes.** Les trois boutons WT>FM, FM>WT et CROSS LVL, l'automation et l'annulation sont inchangés.
- **Changements visuels.** Le repère Effective et le point sont retirés, à la demande du propriétaire. Pendant un
  glissement, les valeurs se lisent sur les boutons à droite.
- **Périmètre.** Le rendu est indépendant du traitement audio. Le reste de la page PERFORMANCE n'est pas touché par
  ce lot.
- **Fichiers.** Seuls ui/PerfScreens.cpp et ui/PerfScreens.h (CrossFigure) sont touchés, plus ui/PerformanceV2.cpp
  si l'intitulé change. Les tests liés à la figure croisée (UI04-CORE, RG-OFF, UI04-UNDO, OD-06 pour les libellés
  d'axe retirés) sont mis à jour en citant la décision, sans seuil assoupli.
- **Moteur audio.** Aucune modification nécessaire.

## 6. Essai de validation dans Reason

On joue une note tenue, MIDI 60, sur le preset Init, avec une liaison CrossForward et une liaison CrossReverse
configurées dans CROSS NETWORK, CROSS LVL à 1. Le clic (métronome) est coupé.

1. FWD 0, REV 0 : vies propres, les courants se frôlent.
2. FWD 0,9, REV 0 : l'orange suit la vague cyan.
3. FWD 0, REV 0,9 : le cyan se plisse.
4. FWD 0,85, REV 0,85 : tourbillon commun, violet.
5. CROSS LVL ramené à 0 : retour aux vies propres.
6. Note relâchée : la matière retombe.

**Test décisif.** Claude règle les états au hasard, commandes masquées. Le propriétaire coche le sens qu'il voit
(4 choix). Le prototype vivant propose le même test dès maintenant.

## 7. Ordre proposé

1. Le propriétaire juge le prototype vivant, aspect et test à l'aveugle, et donne ses retouches.
2. Ce document va dans la consigne de Codex : plan, critères écrits avant la mesure, code, passage Mac.
3. Recette et test décisif dans Reason.

## Annexe A · texte du propriétaire (recopié tel quel)

```
SUBDESTRUCKT  /  PERFORMANCE  /  SYMBIOTIC CORE

Je veux faire évoluer le visuel du cadran SYMBIOTIC CORE. Regarde la vidéo jointe et la planche de quatre images. Si tu ne peux lire que la planche, suis les repères temporels ci-dessous.

Mon critère principal est simple. En regardant le cadran, je veux pouvoir sentir lequel des deux moteurs entraîne l’autre, puis reconnaître le moment où ils s’influencent mutuellement. Pour le vérifier, regarde surtout comment se déforme le fluide qui reçoit la modulation.

L’ASPECT RECHERCHÉ

Deux encres lumineuses, de matières différentes, restent en suspension dans un même volume noir. Le cyan représente la Wavetable (WT). Il se déplace en nappes souples, avec des ondulations amples et continues. L’orange représente le moteur FM. Il se ramifie en filaments plus nerveux, avec des plis courts et des vibrations fines.

Les deux matières ont de l’inertie. Elles peuvent se frôler, s’étirer, passer l’une devant l’autre et s’enrouler ensemble. Un reflet violet apparaît localement au contact des filaments. On doit toujours pouvoir suivre du regard le cyan et l’orange, même quand les échanges sont intenses.

Garde le cadran carré, la caméra fixe, le fond noir et une impression de profondeur. À l’intérieur du visuel, je veux voir uniquement la matière en mouvement. Aucun axe, quadrillage, réticule, texte ou tracé d’oscilloscope. Les légendes de la planche servent à expliquer la référence.

COMMENT LIRE LES CINQ SECONDES

• 0,30 s — Les deux moteurs sont actifs et peu couplés. Les courants se frôlent. Chacun conserve son mouvement propre.
• 1,50 s — WT → FM domine. Une longue vague cyan traverse le centre. La matière orange s’allonge et reprend la courbure de cette vague avec un léger retard.
• 2,55 s — FM → WT domine. Le courant orange pénètre le cyan. Des plis plus fins se propagent dans la nappe cyan et déforment son contour.
• 3,75 s — Les deux sens sont actifs. Les mouvements amples et les vibrations fines coexistent dans un tourbillon commun. Des filaments violets apparaissent là où les deux matières se croisent.
• Vers 5 s — Les échanges diminuent. Les filaments se délient progressivement et les mouvements individuels réapparaissent.

Ces instants illustrent des états possibles. La vidéo est une maquette visuelle créée hors du VST. Dans l’instrument, chaque état doit pouvoir durer, évoluer ou s’inverser selon le son et les réglages. Ne lis pas le MP4 en boucle dans le cadran et ne programme pas cette chronologie.

LIEN AVEC LE SYNTHÉTISEUR

Pars de la vue PERFORMANCE active dans ui/PerformanceV2.cpp et de CrossFigure dans ui/PerfScreens.cpp et ui/PerfScreens.h. Vérifie les noms dans la version du projet sur laquelle tu travailles.

• Utilise les signaux WT et FM déjà mesurés dans wtScope et fmScope, au même instant. Par exemple, leur énergie lissée peut nourrir la densité de chaque matière et les variations de forme d’onde peuvent agir sur ses plis. Préserve une évolution fluide et lisible à la taille réelle du cadran.
• Distingue l’activité propre de chaque moteur de la force des échanges. Pour WT → FM (cross.fwd), le mouvement du cyan déforme l’orange. Pour FM → WT (cross.rev), le mouvement de l’orange déforme le cyan. Faire varier uniquement la luminosité ou la vitesse globale ne suffira pas.
• CROSS LVL (cross.master) règle l’intensité commune des échanges. À zéro, chaque moteur actif conserve sa vie propre. Respecte le sens autorisé, les liaisons réellement actives et les valeurs modulées disponibles. Si une information manque à l’interface, indique quelle approximation visuelle serait nécessaire.
• Lorsque le son cesse, laisse retomber la matière. Respecte REACTIVE OFF et interromps le calcul lorsque le cadran est masqué.
• L’absence d’axes est une décision visuelle. Conserve les gestes du pavé, les trois commandes existantes, l’automation et l’annulation. Le rendu doit rester indépendant du traitement audio. Préserve le son et le reste de la page PERFORMANCE.

CE QUE J’ATTENDS DE TOI

Prépare une proposition de réalisation pour ce cadran dans SUBDESTRUCKT. Explique comment transmettre le mouvement d’une matière à l’autre, comment exploiter les données déjà disponibles et comment limiter le coût graphique sur Mac. Si des modifications du moteur audio te semblent nécessaires, identifie-les séparément et respecte les règles de validation du projet.

Pour valider le résultat, propose un essai à note tenue avec les liaisons correspondantes configurées. Isole chaque sens, active ensuite les deux, puis ramène CROSS LVL à zéro. Le test décisif est de pouvoir reconnaître la direction de l’influence en observant les déformations, même lorsque les commandes sont cachées.
```

# Refonte de l'interface — lot U1, SOUND DESIGN : consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 2 h 30. Décisions du propriétaire recopiées mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md), du 17 décembre vers 21 h 52 au 18 décembre vers 2 h 22. Mise à jour du
18 décembre vers 8 h 30 : planches des modules les plus fournis de PROCESS validées (« Oui, valider », vers 8 h 23) ;
vers 10 h 48 : 4e onglet de PROCESS, FULL CHAIN (ancien SIGNAL FLOW), validé ; vers 10 h 56 : réseau MATRIX dense validé ; vers 11 h 07 : bouton « + ADD LINK » du haut et vue CARTES de MATRIX
retirés, ajout par la dernière ligne de la liste gardé ([notes de MATRIX](U1-MATRIX-VISION.md)) ; vers 11 h 16 : poignées
de source Y2 de PROCESS retirées, légende de CAPTURE corrigée ([notes de PROCESS](U1-PROCESS-VISION.md)) ; vers 11 h 33 : pastilles ILLUSTRATION et DÉMO
validées. Compléments décidés sans planche : avertissement SPECTRAL ([notes de WAVETABLE](U1-WAVETABLE-VISION.md)),
boules écartées sur la scène FM ([notes de FM](U1-FM-VISION.md)), compteur LFO retiré ([notes de MODULATION](U1-MODULATION-VISION.md)).

## Situation

- Référence du son et du format d'état : `source/` et `plugin/` du commit `d1f7f359` (§ 12 de
  [V1-DSP-FINAL-LOCK.md](../V1-DSP-FINAL-LOCK.md)). Chantier TENSOR terminé.
- Refonte de l'interface demandée le 17 décembre, [cadrage](CADRAGE-2026-12-17.md) validé. Lot U1 : les six pages de
  SOUND DESIGN sont dessinées par Claude et **validées une à une par le propriétaire**, à 1 440 × 900.
- Aucun code n'est écrit. Le propriétaire a choisi de tout dessiner avant de coder (« Tout dessiner d'abord »), puis
  « Noms, puis consigne (Recommandé) », puis, vers 2 h 22 : **« Un plan d'abord (Recommandé) »**.
- Ce message demande donc **un plan, sans aucun code**. Le code ne commencera qu'après l'accord du propriétaire sur le
  plan, donné par un nouveau message.

## Ce que le propriétaire a validé : les 23 images de référence

Les images sont dans [`maquettes/`](maquettes/) ; les scripts `u1_*.py` qui les dessinent donnent les cotes exactes. Les
notes de chaque page disent ce que montre chaque zone, ce qui est à glisser ou à cliquer, et ce qui passe en pointillé.

| Page | Onglets (noms anglais décidés) | Images de référence | Notes |
|---|---|---|---|
| WAVETABLE | TABLE & POSITION · TRANSFORM · TUNE & LEVEL | `U1-WAVETABLE-ONGLET1-V3`, `-ONGLET2-V1`, `-ONGLET3-V1` | [vision](U1-WAVETABLE-VISION.md) |
| FM | NETWORK · TUNING & SOURCE · PLAY & MIX | `U1-FM-ONGLET1-V1`, `-ONGLET2-V1`, `-ONGLET3-V2` | [vision](U1-FM-VISION.md) |
| CROSS | WT→FM · FM→WT · AUDIO | `U1-CROSS-ONGLET1-V1`, `-ONGLET2-V2`, `-ONGLET3-V1` | [vision](U1-CROSS-VISION.md) |
| PROCESS | WT CHAIN · FM CHAIN · GLOBAL CHAIN · FULL CHAIN | `U1-PROCESS-ONGLET1-V2`, `-ONGLET2-V1`, `-ONGLET3-V1`, `-ONGLET4-V1`, `U1-PROCESS-VUES`, `U1-PROCESS-FOURNIS-FILTRES-V1`, `U1-PROCESS-FOURNIS-DESTRUCTIONS-V1` | [vision](U1-PROCESS-VISION.md) |
| MODULATION | ENVELOPES · LFO · RANDOM & FOLLOWERS | `U1-MOD-ONGLET1-V2`, `-ONGLET2-V1`, `-ONGLET3-V1` | [vision](U1-MODULATION-VISION.md) |
| MATRIX | pas d'onglets : filtres, recherche et + ADD LINK à leur place | `U1-MATRIX-V1`, `U1-MATRIX-V2-LISTE` (partie gauche), `U1-MATRIX-V3-DENSE` (réseau dense) | [vision](U1-MATRIX-VISION.md) |
| Toutes | pastilles ILLUSTRATION (Z5, T2, E4) et DÉMO (X2, M4) | `U1-LEGENDES-V1` | [lexique](U1-LEXIQUE-EN.md) |

Les autres images du dossier (propositions écartées, versions remplacées, planches de choix) ne sont pas des références.
Contrat de contenu : [inventaire de SOUND DESIGN](U1-INVENTAIRE-SOUND-DESIGN.md) — chaque élément listé reste accessible.

## Décisions qui valent pour toutes les pages

1. **Langue** : « Tout en anglais ». Tous les textes de l'interface refondue sont en anglais, traduits fidèlement depuis
   les maquettes, sans rien ajouter : [lexique](U1-LEXIQUE-EN.md). Un texte absent du lexique : question, pas
   d'invention.
2. **Lignes grises d'explication** du bas des maquettes (sous les cartes, tout en bas des deux panneaux) : pas à
   l'écran, « Dans les bulles d'aide ». Les textes placés dans une carte, un écran ou un cadre restent à l'écran. La
   dernière ligne (« Maquette U1 · … valeurs d'exemple ») et les titres de planche sont des mentions de maquette, hors
   produit. Les valeurs, tables et liaisons dessinées sont des exemples.
3. **Même paramètre, mêmes valeurs, même automatisation : seul le geste change.** Les 782 paramètres gardent leurs
   identifiants, leur ordre, leurs plages et leurs défauts ; seuls les noms affichés des quatre enveloppes changent
   (point 10). Presets et morceaux existants se rouvrent à l'identique. Le son ne change pas.
4. **Sélecteurs rotatifs à libellés** (disposition B : libellés en colonne à droite du bouton, cran choisi à la couleur
   de la page, libellé en gras) partout où la maquette en montre ; listes là où elle montre une liste. Les paramètres
   discrets ne deviennent jamais des destinations de modulation.
5. **Boutons façon Moog** (jupe noire, corps cannelé, capuchon aluminium, trait blanc, graduation) là où la maquette en
   montre ; les autres boutons restent ceux de la direction artistique.
6. **Pointillé gris = sans effet ici.** Les règles sont celles écrites dans les notes de chaque page, tirées des règles
   de pertinence du produit ; aucune règle nouvelle. Une source de modulation reliée à rien : vignette en pointillé et
   « NO LINK ».
7. **Un écran par onglet, toujours à la même place** (en haut à droite), avec les vues que montre sa maquette, une à la
   fois : WAVE, HARMONICS et 3D pour les écrans d'onde, OVER TIME et CURVE dans MATRIX ; BASE / EFF conservés.
8. **Couleurs** : celles de la direction artistique (table d'ondes cyan, FM orange, CROSS violet, modulation bleu).
   Seul amendement de la palette, validé le 18 décembre pour les modules de PROCESS dans les trois chaînes : FILTER ciel
   `#5AA9FF`, DESTRUCT 1 ambre `#F2B33D`, DESTRUCT 2 rose `#FF6FA8`. Aucune autre couleur nouvelle.
9. **Gestes nouveaux décidés** (interface seule, sur des réglages existants ; le détail est dans les notes de chaque
   page, qui font foi) : clic sur une case de la carte des ondes (X et Y vont à cette onde) et traînée de la position
   jouée ; clic sur une case de la grille des 16 liaisons FM ; glisser un opérateur sur la scène de PLAY & MIX (LVL et
   PAN), des coulisses vers la scène pour le rendre audible ; bouton-poussoir de la grille FM→WT (toucher ouvre ou ferme
   la liaison, tourner dose) ; clic sur une carte de mode de CROSS AUDIO, sur une forme de LFO (à la place de la liste
   SHAPE), sur une vignette, sur un module de PROCESS ; ATK et REL d'un suiveur à glisser dans son cadre ; dans MATRIX,
   tirer un câble pour créer une liaison, glisser la pastille pour l'AMOUNT, liste qui défile et séparation à tirer
   entre le réseau et la liste. Les gestes existants restent (glisser pour relier dans le réseau FM, leviers de CROSS
   dans l'onglet WT→FM et dans la carte de la liaison choisie de FM→WT, points et courbes des éditeurs, forme Custom
   dessinée, assignation par clic droit, zoom manuel des enveloppes).
10. **Enveloppes renommées** : ENV WT, ENV FM, ENV AUX1 et ENV AUX2 deviennent ENV 1, ENV 2, ENV 3 et ENV 4 partout
    (interface, matrice, liste d'automatisation de Reason) ; AMP garde son nom. Autorisation du propriétaire limitée à
    ces noms dans `source/` (détail dans les [notes de MODULATION](U1-MODULATION-VISION.md)) : identifiants stables, son,
    presets et identifiants VST3 inchangés ; rapport distinct et amendement du verrou.
11. **Bouton OPTIONS des LFO** : il disparaît, les six réglages et les quatre options sont visibles ensemble.
12. **Bouton TRACER** (trajectoire dessinée) de la carte des ondes : « Ne pas l'afficher (Recommandé) ». Sa fonction
    touche le moteur : chantier à part, non autorisé. Rien de TRACER dans ce lot.

Hors du lot : PERFORMANCE, ENGINEERING, la barre d'onglets générale, l'onglet TENSOR, l'installateur. L'écran WAVE ›
HARMONICS et le pad X / Y de PERFORMANCE restent tels quels dans PERFORMANCE.

## Message à coller dans Codex

```text
Nouveau chantier, décidé le 17 décembre : refonte de l'interface, lot U1,
SOUND DESIGN. Les écrans sont dessinés par Claude et validés par moi.
Prépare le plan de codage. Plan seulement : aucun code avant mon accord.

Fais git pull, puis lis docs/REFONTE-UI/CONSIGNE-CODEX-U1.md, les notes
U1-*-VISION.md, le lexique, et la fin de docs/DA-CYBERNETIC-DAY/DECISIONS.md.
Applique-les à la lettre et termine par le bloc « RAPPORT POUR CLAUDE ».
```

## Le plan attendu : `docs/REFONTE-UI/U1-PLAN.md`

Un seul commit de documents (aucune empreinte du produit ne change : pas de passage Mac). Contenu :

1. **Contrôle de complétude.** Un tableau : chaque élément de l'inventaire (réglage, choix, interrupteur, action,
   affichage, geste, raccourci) → page, onglet et zone de la maquette où il se trouve. Tout élément introuvable sur une
   maquette est signalé, sans lui inventer de place. Même contrôle dans l'autre sens : tout élément dessiné qui n'existe
   pas dans le produit est listé (affichage nouveau, geste nouveau), avec la décision du propriétaire qui le couvre.
   Points déjà repérés par le chef de projet, à confirmer et à compléter :
   - PROCESS, types les plus fournis : les maquettes montrent F1 (F1 MODE et 3 boutons), F2 (5 boutons), N1 (6 boutons),
     D1 (3 boutons et 2 sélecteurs) et S2. D'après `filterParamsFor` et `destructionParamsFor`, F3 porte 7 réglages
     propres, F4 Modal 9, Y1 8, D2 8 avec FB MODE, Y2 7, S2 7 : dire, type par type, si les réglages tiennent dans le
     module tel qu'il est dessiné. Pour ceux qui ne tiennent pas : ne pas inventer de disposition. Claude a dessiné ces
     cas à l'échelle réelle (`U1-PROCESS-FOURNIS-FILTRES-V1`, `U1-PROCESS-FOURNIS-DESTRUCTIONS-V1`) et **le propriétaire
     les a validés le 18 décembre vers 8 h 23 (« Oui, valider »)** : règle « SUITE » des
     [notes de PROCESS](U1-PROCESS-VISION.md), valable pour les trois chaînes, affichée « MORE · {type} ». Ces deux
     planches sont des références ; pour la carte du module choisi du filtre, elles remplacent la disposition des
     réglages communs dessinée sur les maquettes des trois chaînes. Le plan confirme, type par type, que le compte des
     planches est exact ; un écart est signalé, sans disposition inventée.
   - PROCESS, exemple incomplet : dans `U1-PROCESS-ONGLET3-V1`, le module S2 Spectral Freeze ne montre que FFT, FREEZE,
     DECAY et BLUR ; ses sept réglages (avec TILT, DRIFT et SHIFT) restent tous accessibles. Erreur de dessin du chef de
     projet, signalée au propriétaire ; aucun réglage n'est retiré. La planche validée des destructions fait foi pour
     S2 : six réglages dans le module, SHIFT dans le cadre.
   - PROCESS, SIGNAL FLOW : le panneau actuel (vue d'ensemble, clic sur FLT ou DST pour choisir le type) n'est pas
     dessiné tel quel ; dire ce que les trois chaînes et la carte « PLACE DANS LE SIGNAL » de CROSS AUDIO en reprennent,
     et ce qui ne serait plus accessible.
   - WAVETABLE, ordre effectif : la phrase affichée aujourd'hui sous l'ordre (resynthèse spectrale) n'est pas sur la
     maquette de la chaîne de Z.
2. **Faisabilité des affichages vivants sans toucher au moteur** : c'est le premier risque du lot. Pour chacun, dire
   d'où viennent les données : (a) déjà publiées par le moteur vers l'interface ; (b) recalculées côté interface en
   appelant, en lecture seule, des fonctions de `source/` ; (c) impossibles sans modifier `source/`. Dans le cas (c) :
   ne rien décider, décrire ce qu'il faudrait (rapport distinct, autorisation préalable du propriétaire) et proposer ce
   qu'on peut afficher sans cela. À traiter au moins :
   - carte des ondes : onde de chaque case, position jouée, fondu entre cases, traînée, comportement CLAMP / WRAP /
     MIRROR au bord ;
   - écrans WAVE / HARMONICS / 3D de chaque onglet, avec leurs courbes avant et après ;
   - chaîne de Z (onde après DÉPART, SPECTRAL, PHASE, LECTURE, FORME) et jauges de dose ;
   - étapes de TUNE & LEVEL ;
   - FM : onde de sortie, sans et avec CROSS ; règle des ratios ; scène ;
   - CROSS AUDIO : ce que donnerait chacun des quatre modes avec les deux chaînes du moment ;
   - PROCESS : onde après FILTER, après DESTRUCT 1 et après DESTRUCT 2, dans les trois vues et les trois chaînes ;
   - enveloppes : position jouée, son dans le contour ; LFO : position jouée, sortie dans le temps ;
   - RANDOM & FOLLOWERS : papillon du chaos, tirages, son écouté par chaque suiveur, quatre dernières secondes ;
   - MATRIX : réglage sans la liaison (BASE) et avec (EFFET) dans le temps ; raisons d'une liaison inactive.
   Pour chaque affichage : coût pour l'interface, cadence de rafraîchissement, et preuve que le fil audio ne reçoit ni
   allocation, ni verrou, ni travail de plus.
3. **Composants** : la liste des composants nouveaux (bouton façon Moog, sélecteur rotatif à libellés, carte des ondes
   et poulpe, chaînes à étapes, réseau FM et grille, scène, bouton-poussoir, cartes de modes, modules de PROCESS,
   vignettes et éditeurs, réseau à câbles, liste avec séparation) et des composants existants réutilisés (leviers,
   listes, boutons de la direction artistique). Pour chacun : paramètres liés, gestes (clic, glisser, molette,
   double-clic, clic droit), clavier et ordre de Tab, début et fin de geste pour l'automatisation, Undo.
4. **Règles « sans effet »** : chaque pointillé des maquettes, avec la règle du produit qui le commande (fichier et
   fonction). Une règle dessinée qui n'existe pas dans le produit : la signaler.
5. **Textes** : tous les libellés par le lexique. Pour les bulles d'aide (textes validés par le propriétaire, générés
   depuis `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv`) : la liste des bulles à créer, à modifier ou à retirer,
   avec le texte proposé en français et en anglais, tiré des lignes grises des maquettes et des bulles existantes. Ces
   textes seront soumis au propriétaire : ne pas les mettre en service avant.
6. **Textes qui dépendent d'une valeur** (exemples des maquettes : « une quinte au-dessus », « repart au même point »,
   rôle d'un opérateur « transforme OP1 », destination d'une source « → FM OP2>OP1 », raison d'une liaison inactive) :
   pour chacun, la règle exacte proposée et la liste fermée des textes possibles ; reprendre les textes du produit quand
   ils existent. Sans règle sûre : question.
7. **Renommage des enveloppes** : sous-lot séparé, avec son rapport et son amendement du verrou. Fichiers touchés
   (`tools/gen_params.py`, `source/core/ParamTable.inc` régénéré, libellés de `source/core/ModMatrix.cpp`, bulles,
   documents en cours), et preuves prévues : identifiants stables et ordre des paramètres inchangés, identifiants VST3
   inchangés, états et presets relus à l'identique, son identique au bit près, seuls les noms affichés changent.
8. **Fichiers** : liste fermée, par fichier et fonction. Dans `source/` : rien d'autre que le renommage du point 7. Dans
   `plugin/` : rien ; si un besoin apparaît, s'arrêter, expliquer, demander.
9. **Tailles de fenêtre** : comportement de chaque onglet aux autres tailles et échelles que 1 440 × 900 à 100 %
   (ce qui se resserre, ce qui défile, taille minimale), sans défilement à la taille par défaut.
10. **Contrôles.** Critères nouveaux `U1-…` écrits avant la mesure : complétude de l'inventaire, aucun chevauchement,
    zones de clic, focus clavier, lisibilité, automatisation et Undo de chaque composant nouveau, pointillés conformes
    aux règles, textes conformes au lexique, son identique au bit près à `d1f7f359`, états et presets inchangés, charge
    de l'interface, fil audio sans allocation. **Liste exhaustive des contrôles existants touchés** par la nouvelle
    disposition, avec pour chacun l'ancienne et la nouvelle attente. Les critères de géométrie des écrans refaits sont
    remplacés par des critères écrits pour la nouvelle disposition ; un critère devenu sans objet se retire dans
    `REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` en citant la décision du propriétaire : préparer la question, ne rien
    retirer. Les tests fonctionnels restent inchangés et doivent passer. **Les 19 échecs historiques de l'interface**
    (`REMISE-EN-ORDRE-CI.md`) : lesquels concernent SOUND DESIGN, et pour chacun s'il est corrigé par la nouvelle
    disposition ou s'il demande une décision. Aucun seuil abaissé, `tests/known_failures.txt` intouché.
11. **Découpage et durée.** Au moins deux découpages possibles, chacun avec ses envois, leur ordre, la durée estimée de
    chaque envoi (passages Mac compris) et les essais dans Reason avec questionnaire : par exemple page par page avec
    un essai après chaque page, ou par groupes de pages. Dire lequel est conseillé et pourquoi ; le propriétaire choisit.
    Dire aussi par où commencer pour lever les risques du point 2 le plus tôt possible.
12. **Questions pour le propriétaire**, chacune fermée, 2 à 4 options, l'option conseillée en premier avec
    « (Recommandé) », sauf pour les choix de goût, présentés sans recommandation.

## Règles

- [AGENTS.md](../../AGENTS.md) sans assouplissement. Dans ce message : aucun fichier hors `docs/REFONTE-UI/U1-PLAN.md`
  (et ses pièces éventuelles sous `docs/REFONTE-UI/U1-PLAN/`). Aucun fichier du produit, aucun test.
- Les maquettes validées font foi pour la disposition, les composants et les textes ; l'inventaire fait foi pour le
  contenu ; le produit fait foi pour le comportement des réglages. S'ils se contredisent : ne pas choisir, le signaler
  dans le plan avec une question.
- Liberté fonctionnelle nulle : aucune fonction, aucun réglage, aucun geste au-delà de ce que montrent les maquettes et
  de ce que listent les décisions ci-dessus.
- Les jugements à l'œil appartiennent au propriétaire : tout ce qui ne peut pas être rendu comme sur la maquette est
  dit dans le plan, avec ce qui est proposé à la place.
- Pour la suite (code) : passage Mac conforme avant chaque envoi du produit, critères écrits avant la mesure, pas de
  marqueur de saut de CI, `git pull --rebase` puis `git -c push.negotiate=true push`, vérification qu'une construction
  démarre pour le SHA de tête.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : plan U1 rédigé
Commit : <sha court> <titre>
Fichiers : <liste>
Complétude : <n> éléments de l'inventaire placés, <n> introuvables, <n> éléments dessinés sans équivalent dans le produit
Affichages vivants : <n> en (a), <n> en (b), <n> en (c) — pour (c) : <lesquels>
Fichiers du produit prévus : source/ <n> (renommage seul), plugin/ <n>, ui/ <n>, tests <n>
Contrôles existants touchés : <nombre> ; échecs historiques de l'interface concernés : <nombre>
Découpages proposés : <résumé>, durée estimée <heures ou jours> ; conseillé : <lequel>
Questions pour le propriétaire : <liste>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

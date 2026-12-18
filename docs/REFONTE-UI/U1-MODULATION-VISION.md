# Refonte de l'interface, lot U1 — page MODULATION de SOUND DESIGN

Notes de travail de la page MODULATION, décisions du propriétaire recopiées mot pour mot et datées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Contrat de contenu : [inventaire](U1-INVENTAIRE-SOUND-DESIGN.md), § 5.

## Démarche et structure

- 18 décembre 2026 : « MODULATION : proposez ».
- Découpage proposé avec la première maquette et **validé** avec elle : ENVELOPPES · LFO · HASARD & SUIVEURS. Accent de la
  modulation (bleu de la direction artistique).

## Onglet 1 — ENVELOPPES

- Proposition V1 du chef de projet : [U1-MOD-ONGLET1-V1.png](maquettes/U1-MOD-ONGLET1-V1.png), **validée** le
  18 décembre vers 1 h 07.
  - **À gauche** : les cinq enveloppes en vignettes (AMP, WT, FM, AUX1, AUX2), chacune montrant sa forme ; clic pour la
    choisir (logique de la carte des ondes) ; dessous, le grand éditeur de l'enveloppe choisie : points et losanges de
    courbe à glisser, NOTE ON et NOTE OFF, point lumineux de la position jouée, zoom − / + / TOUT VOIR.
  - **À droite, ONDE** : l'écran à la même place, qui montre ce que l'enveloppe fait au son (le son dans le contour de
    l'enveloppe) ; carte **RÉGLAGES** de l'enveloppe choisie : DLY, ATK, HOLD, DEC, SUS, REL (VEL pour AMP), CURVE,
    TRIG, LOOP, SYNC en sélecteurs rotatifs ; carte **OÙ VA CETTE ENVELOPPE** (destinations, réglées dans MATRIX).
  - Pointillé gris quand un réglage est sans effet : LOOP pour AMP.
- Question du propriétaire (18 décembre, vers 1 h 06) : « les envollopes WT et FM sont relié a quoi par defaut ? Je sais
  que AMP est sur le global ». Réponse vérifiée dans le moteur : par défaut, ENV WT et ENV FM ne sont reliées à rien
  (l'état initial n'a aucune liaison de modulation, 0 sur 64) ; AMP est câblée en dur sur le volume des deux moteurs,
  avant leurs chaînes. Proposition : une source reliée à rien passe en pointillé dans les vignettes (enveloppes et LFO).
- Validé le 18 décembre vers 1 h 14 (« Oui, partout ») : une source reliée à rien passe en pointillé dans les vignettes,
  avec « AUCUNE LIAISON » (enveloppes et LFO). Les vignettes WT, FM, AUX1 et AUX2 seront redessinées (V2).
- Demande du propriétaire, même heure : renommer les enveloppes WT et FM, car leur nom « prete a confusion » (on pourrait
  les croire reliées en dur aux moteurs WT et FM). Nouveaux noms et portée à choisir.
- Noms décidés vers 1 h 16 (« ENV 1 · 2 · 3 · 4 », « Partout (Recommandé) ») : ENV WT, ENV FM, ENV AUX1 et ENV AUX2
  deviennent ENV 1, ENV 2, ENV 3 et ENV 4 partout (interface, matrice, liste d'automatisation de Reason) ; AMP garde son nom.
  - Pour Codex, pendant le codage de l'interface (autorisation du propriétaire limitée à ces noms dans source/) : changer
    les noms dans tools/gen_params.py (tuple ENVELOPES) puis régénérer source/core/ParamTable.inc ; changer les libellés
    de source/core/ModMatrix.cpp ; ne toucher à aucun identifiant stable (paramètres env.wt.*, env.fm.*, env.aux1.*,
    env.aux2.* et noms de sources env.wt, env.fm, env.aux1, env.aux2), donc ni au son, ni aux presets, ni aux identifiants
    VST3 ; mettre à jour les documents en cours qui citent ces noms, pas les rapports historiques. Vérification sur le Mac
    du propriétaire, avec l'interface : liste d'automatisation de Reason, et automatisation d'un morceau existant toujours
    en place. Comme toute modification de source/ : rapport distinct et amendement du verrou (docs/V1-DSP-FINAL-LOCK.md).
- Proposition V2, **validée** vers 1 h 20 (« Oui, valider ») : [U1-MOD-ONGLET1-V2.png](maquettes/U1-MOD-ONGLET1-V2.png). Vignettes avec les nouveaux noms ;
  en bas de chaque vignette, où va l'enveloppe (« → VOLUME · EN DUR » pour AMP, « → destination » si elle est reliée) ou
  « AUCUNE LIAISON » en pointillé. Exemple : ENV 1 reliée à FM OP2>OP1, ENV 2 à 4 reliées à rien.

## Onglet 2 — LFO

- Validé par le propriétaire le 18 décembre vers 1 h 14 : [U1-MOD-ONGLET2-V1.png](maquettes/U1-MOD-ONGLET2-V1.png).
  - **À gauche** : les quatre LFO en vignettes (forme, et « → destination » ou « aucune liaison » en pointillé) ; dessous,
    l'éditeur de la forme du LFO choisi (un cycle, point lumineux de la position jouée ; dessiner crée la forme Custom) et
    la carte des huit formes, chacune montrant sa forme ; clic pour choisir (remplace la liste SHAPE).
  - **À droite, MOUVEMENT** : l'écran à la même place, sortie du LFO dans le temps après DELAY et RISE ; carte
    **RÉGLAGES** : RATE en bouton façon Moog, SYNC, DIV (liste, 15 choix), PHASE, RETRIG ; carte **OPTIONS** : DELAY,
    RISE, SMOOTH, ONE SHOT. Les six réglages et les quatre options sont visibles ensemble : le bouton OPTIONS, qui ne
    faisait que basculer l'affichage, disparaît (aucune fonction perdue).
  - Pointillé gris quand un réglage est sans effet : DIV quand SYNC est sur OFF, RATE quand SYNC est sur ON, LFO relié
    à rien.

## Onglet 3 — HASARD & SUIVEURS

- Proposition V1 du chef de projet, **validée** le 18 décembre vers 1 h 27 : [U1-MOD-ONGLET3-V1.png](maquettes/U1-MOD-ONGLET3-V1.png).
  Les trois onglets de MODULATION sont validés.
  Correction de Claude le 18 décembre, exemple seulement : FOLLOWER FM → WT X est refusé par le moteur (un suiveur n'agit
  qu'en aval du son qu'il écoute) ; l'image montre désormais FOLLOWER FM → FLT GLOBAL CUTOFF.
  - **À gauche** : six sources en vignettes, sur deux rangées. HASARD : RANDOM HOLD (un tirage par période, en paliers),
    RANDOM SMOOTH (les mêmes tirages reliés en douceur), CHAOS (attracteur de Lorenz). SUIVEURS : FOLLOWER WT, FM et
    GLOBAL, qui suivent le volume du son WT après sa chaîne, du son FM après sa chaîne, de la sortie après la chaîne
    globale. Chaque vignette montre la forme de la source et où elle va ; reliée à rien : pointillé et « AUCUNE
    LIAISON ». Dessous, la source choisie en grand : CHAOS, son « papillon de Lorenz » (point lumineux, trait vif des
    4 dernières secondes ; la valeur jouée est la position gauche-droite du point) ; HASARD, ses tirages ; SUIVEUR, le
    son écouté et sa courbe, ATK et REL à glisser.
  - **À droite, MOUVEMENT** : l'écran à la même place, sortie de la source choisie pendant les 4 dernières secondes ;
    carte **RÉGLAGES · HASARD** : les trois RATE en boutons façon Moog ; carte **RÉGLAGES · SUIVEURS** : ATK et REL de
    chaque suiveur, avec ce qu'il écoute. Les neuf réglages de l'onglet sont visibles ensemble.
  - Pointillé gris quand un réglage est sans effet : source reliée à rien.
  - À vérifier par Codex avant le code : afficher, sans toucher au moteur, la position du point sur le papillon (état
    complet du chaos), le niveau du son écouté par chaque suiveur et l'historique des 4 dernières secondes. Si le moteur
    devait être touché : rapport distinct et autorisation préalable du propriétaire ; à défaut, n'afficher que ce qui est
    lisible (la valeur jouée).

## Compteur de liaisons de l'onglet LFO : retiré le 18 décembre

- Relevé par Codex (plan U1, Q6c). Décision du propriétaire vers 11 h 18 : « Le retirer » ; le compte des liaisons se lit
  en haut de MATRIX (LINKS {n} / 64).

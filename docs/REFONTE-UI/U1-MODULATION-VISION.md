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

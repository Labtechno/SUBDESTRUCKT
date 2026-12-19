# Refonte de l'interface — lot U1, corrections après les essais du propriétaire (étape 1)

Rédigée par Claude, chef de projet, le 19 décembre 2026 vers 20 h 50. Décisions du propriétaire recopiées mot pour mot
et datées dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) (19 décembre, de 17 h 51 à 20 h 47). **Aucun code avant
le feu vert du propriétaire sur cette consigne.**

## Feu vert

« Oui, enchaîner C1 puis C2 (Recommandé) » (19 décembre vers 20 h 49) : après le rapport de C1, enchaîne C2 sans attendre
l'essai du propriétaire ; ses retours sur C1 seront traités ensuite.

## Ordre et livraisons

Ordre adopté par le propriétaire (« Oui, cet ordre (Recommandé) », vers 20 h 47) ; étape 1 en deux essais (« Deux
essais (Recommandé) ») :

- **Envoi C1** (premier essai sur le Mac du propriétaire) : points 1 à 4 ci-dessous, dans cet ordre.
- **Envoi C2** (second essai) : point 5, PROCESS selon la maquette V5.

Par envoi : code, passage Mac conforme, commit local, rapport `U1-C<n>-RAPPORT.md` avec une phrase simple en tête,
commande d'essai du propriétaire (`try_workflow_macos.sh --juce-licence=starter --commit=<sha>`). **Aucune
publication** : le propriétaire publie lui-même.

## Point 1 — gestes de dose et rotatifs à crans (problème 7)

Constat de Claude sur le Mac (20 h 25 à 20 h 34) : le grand rotatif AMOUNT, la réglette AMOUNT de la liste et la
pastille de pourcentage du réseau sautent dès les premiers pixels (−100 % → −55 %, −79 %, +27 % → +44 %), puis la
valeur reste bloquée jusqu'à la fin du geste et après. Cause probable (ui/MatrixPage.cpp) : les trois passent par le
geste de la réglette (`Table::beginGesture` / `mouseDrag`), qui ramène toute la course à la largeur de la réglette
(`perPx_ = 2 / largeur`, environ 45 px), mélange deux repères de coordonnées pour le grand rotatif et ferme le geste
sans message quand `modUpdateLive` échoue.

À faire :

- Les trois réglages de dose de MATRIX (grand rotatif, réglette de la liste, pastille du réseau) : **course complète
  de −100 % à +100 % sur environ 250 px**, à vitesse constante, sans saut, blocage ni crantage ; valeur affichée en
  direct à chaque mouvement (rotatif, ligne, pastille et carte ensemble, règle C4) ; **Maj** pour le réglage fin ;
  **double-clic pour revenir à 0 %**. La saisie au clavier reste accessible par Entrée. Une seule transaction
  d'annulation par geste.
- Trouver et corriger la cause de l'arrêt du geste ; si une mise à jour en direct est refusée, le geste ne doit
  jamais se fermer en silence : il reprend au mouvement suivant, et le refus est signalé au rapport.
- **SMOOTH** et **VIA AMT** : rotatifs qui tournent par crans sur leurs valeurs actuelles (SMOOTH 0, 5, 20, 50,
  200 ms ; VIA AMT 25, 50, 75, 100 %) ; le clic ouvre toujours le menu ; VIA AMT reste inactif sans source VIA ;
  aucune nouvelle valeur ; valeur hors liste conservée tant qu'on n'y touche pas (décision I3).
- **Toutes les autres pages de SOUND DESIGN** : même test sur chaque réglage continu (un seul geste du début à la fin
  de la course, relevé de la valeur à chaque pas, puis annulation) ; corriger ceux qui sautent, se bloquent ou
  crantent sans raison ; liste des réglages testés et résultat au rapport.
- Banc de test automatique du geste continu (valeurs successives strictement croissantes, fin de course atteinte,
  une seule transaction), ajouté aux contrôles U1.
- **Complément du 19 décembre, après les rapports C1** (« L'aiguille suit la souris (Recommandé) », remplace « Laisser
  tel quel ») : pendant un geste, l'aiguille de chaque rotatif suit la position du geste elle-même, sans attendre que
  la valeur relue change ; hors geste et au relâchement, elle montre la valeur enregistrée comme aujourd'hui. Échelle,
  conversion, valeurs, son, `plugin/` et `source/` inchangés ; aucune échelle locale. U1-DRAG-01 pour les 527
  rotatifs : position affichée pendant le geste jamais immobile et sans pas supérieur à 2/longueur de course par
  pixel, valeur lue jamais décroissante, fin de course atteinte, une seule annulation, aiguille égale à la position de
  la valeur enregistrée après le relâchement. Les trois prises de dose de MATRIX gardent en plus la valeur strictement
  croissante.

## Point 2 — bulles « no effect » (problème 3)

Bulles de l'état « no effect » d'un opérateur muet (CROSS WT→FM et FM→WT, cartes OP de FM) : ajouter la phrase
FR « Pour l'entendre, sortez-le des coulisses dans PLAY & MIX ou reliez-le à un opérateur entendu dans NETWORK. » et
EN « To hear it, bring it on stage in PLAY & MIX or link it to a heard operator in NETWORK. » Textes seulement,
écran inchangé (règle 1).

## Point 3 — FM WAVE fluide, rémanence, vue 3D retirée (problème 1)

- WAVE et HARMONICS : redessinés de **30 à 60 images par seconde** pendant le jeu ; chaque nouvelle forme fondue dans
  la précédente avec une **rémanence d'environ 60 ms, toujours active** (tout tempo, toute division, TENSOR ou clavier
  MIDI, toute durée de note ; aucun seuil, aucun réglage pour la couper).
- Entre les notes et après la dernière : atténuation douce puis immobilité, **zéro repeint une fois immobile**.
- « Play a note to see the reference sine wave. » seulement avant la première note depuis l'ouverture.
- **Vue 3D de FM WAVE retirée** (bouton, rendu, bulle) dans les trois onglets FM ; WAVE et HARMONICS en deux parts
  égales ; retraits de vérifications propres à cette vue déclarés avant mesure dans REMISE-EN-ORDRE-CI.md et au
  registre des retraits ; aucune autre vérification affaiblie. 3D de WAVETABLE conservée.
- Contrôle sur le Mac en 1/32 à 200 BPM : aucune saccade, aucun retour à « Play a note » pendant le jeu. RM-COST-01
  ne doit pas empirer.

## Point 4 — scène FM : une boule qui suit la modulation (problème 2)

Sur la scène de PLAY & MIX, chaque boule d'opérateur est dessinée à sa **position effective** (PAN et LVL après
modulation, lus dans la télémétrie existante) et bouge en direct ; une seule boule, pas de repère de base ; elle
s'attrape à sa position affichée ; pendant le glissement, elle suit le pointeur et règle la base ; au relâchement,
elle reprend la modulation ; sans modulation, aucun repeint au repos ; règle des hauteurs et carte CROSS inchangées.
Si la télémétrie existante ne donne pas PAN ou LVL effectif : **vrai arrêt**, rapport, aucune modification de
`source/`.

## Point 5 — PROCESS selon la maquette V5 (problème 4, envoi C2)

Référence : [U1-PROCESS-V5.png](maquettes/U1-PROCESS-V5.png) (script `maquettes/u1_process_v5.py`), pour les quatre
onglets de PROCESS (WT CHAIN et FM CHAIN sur la même organisation, FULL CHAIN inchangé sauf noms) :

- chaîne verticale pleine largeur ; chaque module (FILTER, DESTRUCT 1, DESTRUCT 2) sur une rangée, **tous ses
  réglages dans un seul cadre**, écran du module centré verticalement à droite, tracés épais ; OUTPUT & ACTIONS en
  dernier maillon ;
- type du filtre et des DESTRUCT en **menu déroulant avec les noms, sans code** (« Modal », « Glitch Buffer ») ;
- module sur OFF **replié sur une ligne** ;
- panneau SELECTED MODULE, écran GLOBAL › OUTPUT (avec ses vues HARMONICS et 3D) et bandeaux INPUT · CROSS AUDIO
  OUTPUT et TO THE OUTPUT **supprimés** ;
- libellés éloignés des traits de couleur ; textes explicatifs d'EXCITE et de CAPTURE seulement dans les bulles ;
- remplissage maximal (FILTER Modal à 17 réglages, Glitch Buffer, Transient Destroyer, tous actifs) sans défilement à
  1 440 × 900 ;
- décisions P001 à P003 (codes et rotatif de type) remplacées pour PROCESS ; retraits de vérifications liés aux écrans
  supprimés déclarés avant mesure, comme au point 3.

## Règles sans arrêt (déclarées avant mesure, listées au rapport)

1. Bulles validées ajoutées. 2. Recalage d'un texte, d'un cadre ou d'un petit élément de décor. 3. Comportement déjà
validé rétabli. 4. Préparation des bancs. 5. Textes renommés selon l'inventaire. 6. Réglage qui change de forme selon
la maquette ou la présente consigne (toutes positions, clavier, annulation).

Tout le reste arrête : nouveauté de dessin, de son ou de geste hors de cette consigne, modification d'une assertion ou
d'un seuil hors de ces règles et des retraits déclarés, `source/` ou `plugin/`, FAIL nouveau accepté.

## Limites

`git diff 1676f801 -- source/ plugin/` vide ; `tests/known_failures.txt` intouché ; aucune ligne retirée de
`expected_results.txt` hors retraits déclarés ; aucun FAIL nouveau au bilan (référence : 19 échecs historiques
après A7) ; aucun marqueur de saut de CI ; aucune publication, aucun merge vers main. Validation finale : l'oreille
et l'œil du propriétaire dans Reason, à chaque envoi.

# Réponses de Claude à la boîte aux lettres de Codex

Règle « Rythme de travail » d'AGENTS.md (21 décembre 2026, 12 h 33). Chaque réponse cite la question (date, heure, commit)
et la décision ; les décisions du propriétaire sont recopiées mot pour mot depuis DECISIONS.md.

## 21 décembre 2026, 12 h 33 · mise en service

Boîte aux lettres ouverte. Questions dans docs/REFONTE-UI/BOITE-CLAUDE.md (commit local suffisant, Claude le lit sur le Mac).
Dernières réponses en vigueur : 425871b7 (règle de compensation validée), 892b4f3e (borne basse du contrôle bruit
comparée à Multimode). Formant : reprendre la grille complète.

## 21 décembre 2026, 12 h 44 · réponse au rapport de 12 h 44 (cas 92, bruit à −6,207 dB sous Multimode)

Bruit blanc et Init complet : borne basse en relevé seulement, sans arrêt (écarts au filtre coupé et à Multimode publiés
pour tous les cas). Bloquants : zéro écrêtage, au plus +6 dB au-dessus du filtre coupé. Dent de scie : ±3 dB, bloquant.
Exécuter la grille complète jusqu'au bout et grouper tous les écarts dans un seul rapport.

## 21 décembre 2026, 13 h 13 · réponse à la question de 13 h 03 (PROPRIÉTAIRE, compensation)

Décision du propriétaire, mot pour mot : « Simple et sûre (Recommandé) » (voir DECISIONS.md, même heure).
- Gain fixe selon RES et la position VOWEL seulement (table interpolée continue), sans hauteur de note ni détection du signal,
  commun aux deux canaux, lissé 20 ms. Abandon de la table à 73 hauteurs.
- Gain le plus haut possible sous ces contraintes bloquantes : zéro crête ≥ 0 dBFS au module sur toute la grille
  (dent de scie, bruit, Init, 72 parcours de notes, excitations) ; FO-STABLE au moins aussi bon que F2 sans compensation ;
  aucune dent de scie au-dessus de +1 dB du filtre coupé ; FO-CPU sous la garde 0d9a4751 ; anciens types et cinq témoins
  identiques au bit près.
- Niveaux (dent de scie, bruit, Init) relevés sans arrêt : distribution complète, médianes et extrêmes au rapport.
- Grille complète, écarts groupés, puis passage Mac officiel et commande d'essai. L'écoute du propriétaire jugera.
- Périmètre inchangé : source/dsp/Formant.h, source/dsp/Filters.cpp, tests/formant/. Aucune publication.

## 21 décembre 2026, 13 h 45 · réponse à la question de 13 h 44 (gain fixe, CPU et OUT +24 dB)

Option recommandée retenue, par délégation du propriétaire (règle des défauts du code neuf ; ses décisions restent inchangées) :
- diagnostic puis optimisation exacte sur copie : mêmes seuils, mêmes échantillons, même périmètre, comparaison au bit près,
  puis grille et FO-CPU complets ;
- 96000-512-1-A-3DF : distinguer calcul et interruptions sur copie, sans effacer ni rejouer le premier résultat valide ; rapporter ;
- OUT 0 dB reste la référence de niveau ; OUT +24 dB relevé sans arrêt, table inchangée ;
- garde 0d9a4751 et seuils inchangés. Si les trois cas restent au-delà de la garde après optimisation exacte : arrêt et question
  PROPRIÉTAIRE dans la boîte.
Ensuite : passage Mac officiel et commande d'essai. Aucune publication.

## 21 décembre 2026, 14 h 49 · réponse à la question de 14 h 45 (T5-KEY-01)

Diagnostic autorisé sur copies privées de 999f8cfd et 6b6e1216, fonction gestures seulement, tel que proposé.
Aucune modification de tests/t5/Editor.cpp, des assertions, des délais ni du produit ; aucun passage officiel relancé
pour obtenir un succès. Rapport dans la boîte. Correction hors liste éventuelle : question PROPRIÉTAIRE.
Constat de Claude : 6b6e1216-1 = 19 FAIL historiques + T5-KEY-01. CPU sous la garde : bien noté.

## 21 décembre 2026, 15 h 16 · réponse à la question de 15 h 06 (T5-KEY-01, PROPRIÉTAIRE)

Décision du propriétaire, mot pour mot : « Oui, couper en 4 (Recommandé) » (DECISIONS.md, même heure).
tests/t5/Editor.cpp, fonction gestures, ligne 1525 seulement : quatre T5_CHECK successifs, même ordre, arrêt au premier faux,
aucun événement ni délai ajouté, 2 000 ms par rappel inchangés, ligne 1526 et autres contrôles intacts. Refus 6b6e1216-1 inscrit.
Puis passage Mac officiel sur ce commit. Si T5-KEY-01 échoue encore : rapport avec la condition fautive, sans relance.
Si tout est conforme : commande d'essai. Aucune publication.

## 21 décembre 2026, 16 h 25 · Formant validé par le propriétaire (4dd09cff)

Décision du propriétaire, mot pour mot : « Je valide, je publie » (DECISIONS.md, a33fdd3c). Volume : « Oui, volume correct ».
Recette Claude dans Reason : 5 témoins identiques au § 16 octet par octet ; « È → É » à 27,5 %, « É » à 28 %, « I » à 43,5 % ;
crête −24,5 dBFS (A, RES 0,85, OUT 0 dB) contre −15,2 filtre coupé.
À faire par Codex, en commits locaux, sans toucher source/, plugin/, ui/ ni tests/ :
1. rapport final Formant (FORMANT-RAPPORT-FINAL.md) et adoption § 17 dans DECISIONS.md, sur le modèle du § 16, qui cite ce passage ;
2. ensuite, cadrage de Ladder (étape 4, deuxième filtre) dans la boîte : réglages proposés, rendus de référence et tests prévus,
   même méthode que Formant ; aucun code avant ma réponse.
Aucune publication : le propriétaire publie.

## 21 décembre 2026, 16 h 27 · changement de suite : filtres reportés, passage à U2 ENGINEERING

Décision du propriétaire, mot pour mot : « on remet les autre filtre a plus tard » (DECISIONS.md, même heure).
Le point 2 de ma réponse précédente (cadrage de Ladder) est annulé. Le point 1 (rapport final Formant et adoption § 17) reste.
Ensuite, lot U2 ENGINEERING, étape 1 du cadrage du 17 décembre seulement : inventaire de toutes les pages d'ENGINEERING
(chaque cadre, commande, paramètre, action, choix multiple avec son nombre d'options, place actuelle), sur le modèle
de l'inventaire U1, dans docs/REFONTE-UI/. Documents seulement : aucun changement dans source/, plugin/, ui/ ni tests/.
Puis question dans la boîte pour la maquette. Aucune publication.

## 21 décembre 2026, 16 h 34 · U2 ENGINEERING réduit : TOOLS en premier et ouvert par défaut

Décisions du propriétaire, mot pour mot (DECISIONS.md, même heure) : « je veux juste que tool soit le premier onglet de cette
catégorie » ; page ouverte en cliquant ENGINEERING : « Sur TOOLS (Recommandé) ».
L'inventaire U2 demandé à 16 h 29 est annulé. Le rapport final Formant et l'adoption § 17 restent à faire en premier.
Mission U2, liste fermée :
- ui/EngineeringView.cpp : rangée des pages dans l'ordre TOOLS, FM NETWORK, CROSS NETWORK, BANK LAB, SETUP ; à l'ouverture
  d'ENGINEERING sur une nouvelle instance, page TOOLS (section RANDOMIZE en haut, comme aujourd'hui quand on ouvre TOOLS).
  Si une page ouverte est déjà rétablie depuis un morceau ou une préférence, ce rétablissement reste tel quel.
- Rien d'autre ne bouge : adresses d'outils 0 à 9 et kPageOf, noms, contenu et disposition des pages, zones de clic,
  raccourcis, aides, paramètres, presets, morceaux, automatisation. Aucun son modifié.
- tests/ : seulement les attentes qui fixent l'ordre des pages ou la page d'ouverture, mises à jour en citant cette décision ;
  aucun seuil assoupli, aucun retrait de critère, known_failures intouché. Toute autre retouche : question dans la boîte.
- Passage Mac officiel : mêmes 19 FAIL historiques, aucun nouveau ; puis commande d'essai. Recette par Claude dans Reason.
Aucune publication.

## 21 décembre 2026, 18 h 01 · nouvelle mission : maquette U3 PERFORMANCE

Décision du propriétaire, mot pour mot : « c'est mieux mais pas encore ça delegue a codex cette partie ».
Consigne : docs/REFONTE-UI/CONSIGNE-CODEX-U3-MAQUETTE.md. Documents et images seulement, aucun code du produit.
Ordre : 1. rapport final Formant et § 17 ; 2. U2 ENGINEERING jusqu'à la commande d'essai ; 3. cette maquette, qui peut
avancer pendant les attentes de U2. Choix final : question PROPRIÉTAIRE dans la boîte. Aucune publication.

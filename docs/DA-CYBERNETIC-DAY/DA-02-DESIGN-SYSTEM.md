# CYBERNETIC DAY — DA-02 — Design system (bibliothèque de composants)

État : **validé par le propriétaire le 2026-12-06 : « Validée, passer à DA-03 »** ; arbitrages : paramètre sans effet **« Capuchon graphite + OFF (Recommandé) »**, onglet actif **« Graphite (Recommandé) »**. Planche : `DA-02-PLANCHE-COMPOSANTS.png` (script `da02-composants.py`).
Base : DA-01 validé le 2026-12-06 (gorge optique, modulation en graphite, titres en Exo 2, apparence sombre remplacée).

Retouche demandée le 2026-12-08 : les plages de modulation des potentiomètres passent en **magenta néon `#FF00D4`**.
Le premier anneau reste séparé de la coque et les points alignés restent distincts, y compris pendant le glisser.
Cette demande remplace la modulation graphite ci-dessous ; les couleurs des moteurs et les gestes restent identiques.

## Règles communes

- Chaque composant garde sa cellule, son libellé, sa valeur, son unité et son geste. Seul le dessin change.
- Couleur de moteur : uniquement dans un insert de verre optique (arc, trait de touche, marqueur de titre, voyant).
- Texte graphite sur céramique ; texte céramique dans le verre ; aucune lueur.
- États toujours dits par la forme ou le texte, jamais par la couleur seule.
- Lumière du haut à gauche ; trois niveaux de relief (châssis, plaque, commande).

## Composants

| Composant | Dessin | États |
|---|---|---|
| Potentiomètre NEXUS | gorge de verre sur 270°, arc fin de couleur, capuchon de céramique à bague de titane, index graphite, afficheur de valeur en verre | repos ; survolé (capuchon plus clair, ombre plus longue) ; pressé (capuchon enfoncé) ; modulé (plage en trait graphite autour, valeur effective en point clair dans la gorge) ; sans effet (capuchon graphite, « OFF ») ; désactivé (sans relief ni couleur) ; bipolaire (arc depuis le haut) ; focus (contour graphite) |
| Sélecteur à touche | libellé, touche de céramique à pans coupés portant le choix, trait de couleur dans une fente de verre, chevron | repos, survolé, pressé, désactivé, focus |
| Liste | champ encastré clair, insert de couleur à gauche, compteur, chevron | repos, survolé, focus |
| Touche d'action | pièce de céramique en relief | repos, survolée, pressée (enfoncée), désactivée (à plat, texte atténué) |
| Touche à état | voyant dans un insert de verre et texte ON / OFF | éteinte, allumée |
| PANIC | pièce rouge critique, texte blanc (4,6 : 1) | repos, pressée |
| Afficheur numérique | verre encastré, chiffres céramique | normal, atténué |
| Afficheur de crête | verre dans une monture de titane | — |
| Navigation | glissière encastrée ; onglet actif : pièce de graphite, texte céramique | actif, inactif |
| Panneau | cadre de titane biseauté, plaque de céramique, marqueur de titre incliné, filet | — |
| Écran | verre profond, monture de titane, grille discrète, tracé fin et net, pastilles BASE / EFF / MEAS | — |

## Écarts par rapport au produit actuel soumis à arbitrage

1. Paramètre sans effet : capuchon rouge aujourd'hui ; proposé en graphite (le rouge reste à la sécurité).
2. Onglet actif : graphite (aucune couleur de moteur pour la navigation) ; la maquette d'intention le montre en cyan.

## Reste à faire après validation

DA-03 : maquette complète de PERFORMANCE à 1440 × 900 sur le relevé réel du plugin, comparée à l'interface existante.
Les composants de SOUND DESIGN et ENGINEERING propres à ces pages (réseaux, matrice, courbes, BANK LAB) seront
ajoutés à la bibliothèque en DA-06 et DA-07.

## Mise à jour du 2026-12-06 (retouche demandée en DA-03 : éviter le noir)

Planche régénérée. Inserts de couleur en verre fumé (ardoise) au lieu du verre noir ; afficheurs de valeur en verre
clair à chiffres graphite ; onglet actif en céramique claire en relief soulignée de graphite ; capuchon « sans effet »
ardoise. Ces points remplacent les lignes correspondantes du tableau ci-dessus ; ils restent soumis à la validation de
DA-03.

# Consigne Codex · U3 PERFORMANCE · maquette (21 décembre 2026)

Décision du propriétaire, mot pour mot, à 18 h 01, au sujet de la maquette v3 de Claude : « c'est mieux mais pas encore
ça delegue a codex cette partie ».

**Mission : documents et images seulement.** Aucun changement dans `source/`, `plugin/`, `ui/` ni `tests/`. Aucun code
du produit, aucune publication. Le propriétaire est le seul juge à l'œil.

## 1. Point de départ

- Maquettes de Claude : `docs/REFONTE-UI/maquettes/U3-PERFORMANCE-MAQUETTE-V1.png`, `-V2.png` et `-V3.png`, avec leurs
  scripts Python. La v3 est la plus proche (« c'est mieux mais pas encore ça »).
- Écran actuel : `maquettes/U3-PERFORMANCE-AVANT.png`.
- Capture réelle à 1440 × 900, d'où viennent les boutons et la barre du haut :
  `local-build/out-59f7a9c73c6a-263522240/ui_ui04_performance.png`.
- Décisions du jour, mot pour mot : `docs/DA-CYBERNETIC-DAY/DECISIONS.md`, entrées du 21 décembre à partir de 16 h 35.

## 2. Exigences du propriétaire (toutes obligatoires)

1. Retirés de PERFORMANCE : WAVE › HARMONICS, CARRIER › FM et le pavé XY. Les boutons X et Y restent.
2. Les 9 effets sont accessibles en live : FILTER, DESTRUCT 1 et DESTRUCT 2 pour WT, FM et GLOBAL. Chacun montre son
   type et ses 5 à 6 réglages principaux : pour DESTRUCT, MIX, GAIN et les 3 réglages du type ; pour FILTER, les
   réglages du type. EXCITE n'est pas dans PERFORMANCE.
3. Retiré : le cadre FM // OPERATORS 1 – 4.
4. SYMBIOTIC CORE :
   - le motif est sans cadre ni bordure, sur la couleur de fond du plugin ;
   - sa place a été réduite de moitié (environ 172 px de côté) ;
   - les commandes WT > FM, FM > WT et CROSS LVL restent.
5. Organisation repensée entièrement, avec une logique claire. Il n'est pas nécessaire de repartir de l'écran actuel.
6. Menus déroulants cohérents et de la même taille partout, plus petits qu'aujourd'hui.
7. Noms d'effets sans préfixe, dans tout le plugin : Multi, Comb, Drive, Modal, Formant ; Fold, Crush, Transient,
   Ring/Shift, FB Shaper, Glitch, Env Shaper, Spectral. Les noms exacts doivent être vérifiés dans `ui/r2/Labels.inc`
   et soumis à Claude.
8. Symétrie dans la disposition des cadres et dans la position des commandes et des menus.
9. Dans PERFORMANCE seulement : aucune case de valeur sous les boutons. Une vignette volante montre le nom et la valeur
   tant qu'on tient le clic sur un bouton ; elle doit figurer sur la maquette.
10. Équilibre de l'ensemble à 1440 × 900, taille par défaut, sans défilement. Toutes les autres commandes de l'écran
    actuel restent présentes : MACROS, MIX, OUTPUT (LIMITER, OUT GAIN), MONITOR (au moins le scope) et les réglages
    des moteurs.

## 3. Livrables

- 2 ou 3 propositions d'organisation différentes, en PNG à 1440 × 900, avec leurs scripts, dans
  `docs/REFONTE-UI/maquettes/U3-CODEX-*.png`. Une légende hors image dit ce qui change.
- Un inventaire `docs/REFONTE-UI/U3-INVENTAIRE-PERFORMANCE.md`. Il donne chaque commande de l'écran actuel avec sa
  place dans chaque proposition : rien ne doit se perdre sans décision.
- Une question **PROPRIÉTAIRE** dans `BOITE-CLAUDE.md`, avec cases à cocher, pour qu'il choisisse. Claude la lui pose.

## 4. Ordre

1. Rapport final Formant et adoption § 17.
2. U2 ENGINEERING (TOOLS en premier), jusqu'à la commande d'essai.
3. Cette maquette. Elle peut avancer pendant les attentes de U2 (règle du travail continu), sans rien publier.

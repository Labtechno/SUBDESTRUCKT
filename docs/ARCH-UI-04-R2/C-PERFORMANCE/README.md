# ARCH-UI-04-R2-C — PERFORMANCE Adaptive Instrument

Lot ouvert le 2026-11-29 sur « go » du propriétaire, après la clôture de R2-B2 (0.5.0). Références : plan
([R2-EXECUTION-PLAN.md](../R2-EXECUTION-PLAN.md) §1), espaces ([R2-WORKSPACE-SPEC.md](../R2-WORKSPACE-SPEC.md) §2),
contrat du Core ([R2-CORE-INTEGRATION-CONTRACT.md](../R2-CORE-INTEGRATION-CONTRACT.md)), maquette validée
([ART-DIRECTION/PT-06-PERFORMANCE](../ART-DIRECTION/PT-06-PERFORMANCE/README.md)). Invariants : DSP FINAL LOCK
(`git diff d2d08ac -- source/` vide), `plugin/` inchangé, Design System R1 gelé, registre de 703 StableID, aucune donnée
de télémétrie C ou D, seuils GC-01 inchangés.

## Étapes

| Étape | Contenu | Critères | État |
|---|---|---|---|
| C-00 | Ce plan ; critères de C-01 et C-02 enregistrés avant mesure | — | Fait |
| C-01 | **PB-02a** : fermeture garantie des gestes du Core (destruction, masquage) | CORE-11 | En cours |
| C-02 | **PT-01** : prototype géométrique des dispositions (composition PT-06), mesuré sans changer le rendu | PT-01 ; prépare OD-04, CORE-04, CORE-05 | À faire |
| — | **Décision du propriétaire** : seuils de disposition (OD-04) et seuils candidats du lot, d'après PT-01 | Règle de lot « critères avant mesure » | Après C-02 |
| C-03 | Composition en miroir dans `PerformanceView`, dispositions par seuils, changement différé pendant un geste | WS-P01 à P06, P08, P09, CORE-04, 05, 07 | — |
| C-04 | Barre : crête en HUD compact, état d'autonomie, une rangée à 1 440 px | WS-P07, P13, P15 ; EC-25, EC-23 (barre) | — |
| C-05 | Enveloppe 2D du Core : axes, statut secondaire, Z au clavier, ligne numérique COMPACT, bandeau CROSS | CORE-01 à 14, WS-P12 ; EC-13 | — |
| C-06 | Afficheurs ajoutés par PT-06 (position wavetable, réseau FM), ordre de tabulation | AX-02, INV-11, GC-01 | — |
| C-07 | Mesures GC-01, captures, repères critiques dans la disposition (INT-08), rapport | GS-01 à GS-07, WS-P16 | — |

Hors périmètre : rendu volumétrique du Core (ARCH-UI-05), PB-02d (R2-D), modes de l'Inspector hors PERFORMANCE (R2-E),
réactivité (R2-G).

## Critères enregistrés avant mesure (2026-11-29)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| **CORE-11** | Gestes du Core toujours refermés. (a) Destruction de l'éditeur pendant un glisser du pad : 0 geste hôte ouvert après la destruction, 2 débuts = 2 fins (`cross.fwd`, `cross.rev`), et l'édition suivante dans un nouvel éditeur fait **1 transaction Undo** (0 avant correction, PB-02a). (b) Changement d'espace pendant un glisser : 0 geste ouvert dès le masquage, le relâchement tardif n'écrit rien. (c) Composant modal et redimensionnement pendant un glisser : le geste continue et se referme au relâchement (inchangé, CORE-07). Limite déclarée : JUCE ne signale pas la perte de capture souris ; elle est couverte par le relâchement, toujours livré tant que le composant existe | O | AUTO |
| PB-02a | Le test de reproduction devient une assertion : NON REPRODUIT exigé | O | AUTO |
| PB-02b, c, e ; PB-02d | PB-02b, c, e : NON REPRODUIT, sans régression ; PB-02d (enveloppe) : inchangé, REPRODUIT, réservé à R2-D | O | AUTO |
| UI04-CORE, UI04-UNDO, RS-01, ROB-CONC, AX-03 | Sans régression | O | AUTO |
| **PT-01** | Prototype géométrique : une fonction pure donne, pour un canvas logique, la disposition (WIDE, STANDARD, COMPACT, CONSTRAINED, seuils candidats du §2.4) et les rectangles de la composition PT-06 (WT, Core et CROSS, FM, HUD, macros, BALANCE, OUTPUT). Mesures publiées pour 960 × 640, 1 080 × 700, 1 280 × 812, 1 440 × 900, 1 920 × 1 200 et 2 560 × 1 600, à 75, 100 et 150 %, Inspector fermé et ancré : côté du pad (px logiques et px écran), gabarit des NEXUS (XL ou S), rangs 4 à 9 présents, aucun chevauchement, aucune cellule sous son gabarit R1, défilement nécessaire ou non. Le prototype ne change aucun rendu de production. **Aucun seuil n'est jugé à cette étape** : les mesures servent à la décision OD-04 | O | AUTO |

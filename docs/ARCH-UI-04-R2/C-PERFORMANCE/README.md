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
| C-01 | **PB-02a** : fermeture garantie des gestes du Core (destruction, masquage) | CORE-11 | **Fait** (`03a4cc3`) : CORE-11 PASS, PB-02a NON REPRODUIT |
| C-02 | **PT-01** : prototype géométrique des dispositions (composition PT-06), mesuré sans changer le rendu | PT-01 ; prépare OD-04, CORE-04, CORE-05 | **Fait** : mesures ci-dessous |
| — | **Décision du propriétaire** : seuils de disposition (OD-04) et seuils candidats du lot, d'après PT-01 | Règle de lot « critères avant mesure » | **Fait** (2026-11-29, ci-dessous) |
| C-03 | Composition en miroir dans `PerformanceView`, dispositions par seuils, changement différé pendant un geste | WS-P01 à P06, P08, P09, CORE-04, 05, 07 | **Fait** (`21014e5`, `ea0e354`) : validé par le propriétaire sur captures macOS (run 38) |
| C-04 | Barre sur deux rangées (décision du 2026-11-29) : cellules R1, crête en HUD compact, état d'autonomie | BAR-01, BAR-R1, BAR-AUTO, WS-P13, P15 ; EC-25, EC-23 (barre) ; WS-P07 retiré | **Fait** (`06bc547`, `c00144e`) : macOS PASS (runs 39 et 40), validé par le propriétaire sur captures |
| C-04b | Inspector en PERFORMANCE : tiroir retiré (décision du 2026-11-29), Inspector ancré vérifié ; mini-Inspector en R2-E | INS-DOCK (WS-I06) | Fait (Linux) |
| C-05 | Enveloppe 2D du Core : rendu rogné au plan, libellés d'axe au corps critique, Base et Effective, automation, clavier | CORE-03, 05, 06, 09, 12, 13 ; EC-13 | **Fait** (`b0b90cf`) : macOS PASS (run 42) |
| C-06 | Ordre de tabulation de la barre et de PERFORMANCE ; afficheurs ajoutés par PT-06 (déjà en place depuis C-03) | AX-02 ; INV-11 et GC-01 : constat | **Fait** (`88db25d`) : macOS PASS (run 43) |
| C-07 | Mesures GC-01, captures, repères critiques dans la disposition (INT-08), rapport | GS-01 à GS-07, WS-P16 ; MOUNT-ID, MOUNT-REL | **Fait** (coût de rendu : `9df6968`, `0e18735` ; repères critiques : `3be7dbc`, macOS PASS run 46) ; rapport : `R2-C-CLOSURE-REPORT.md` ; libellés critiques et WS-P16 validés, **lot clos par le propriétaire le 2026-11-29** |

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

## C-01 — PB-02a corrigé (CORE-11)

Un glisser du pad ouvre deux gestes hôte (`cross.fwd`, `cross.rev`). Avant : détruire l'éditeur pendant le glisser les
laissait ouverts et bloquait l'historique Undo de la session. Maintenant : le destructeur du Core et le changement
d'espace (`SpaceView::cancelGestures`) les referment. Mesure (Linux) : destruction : 2 débuts, 2 fins, 0 ouvert, édition
suivante = 1 transaction Undo ; masquage : 0 ouvert dès le masquage, relâchement tardif sans écriture ; modal et
redimensionnement : geste poursuivi, refermé au relâchement. PB-02a à PB-02e (Core) sont devenus des assertions. PB-02d
(enveloppe) reste REPRODUIT, réservé à R2-D. `source/` et `plugin/` inchangés.

## C-02 — PT-01 : prototype géométrique (mesures, aucun seuil jugé)

Fonction pure `ui/PerformanceLayout.h` (non câblée : aucun rendu de production ne change). Canvas logique lu sur
l'éditeur réel (barre de production : deux rangées sous 1 572 px de large, soit 82 px). Mesures complètes :
[pt01/linux/pt01-dispositions.csv](pt01/linux/pt01-dispositions.csv) (36 configurations × 2 jeux de seuils).

**Plus petit canvas de chaque disposition pour un pad ≥ 300 px** (balayage,
[pt01-minimums.csv](pt01/linux/pt01-minimums.csv)) :

| Disposition | Contenu | Canvas minimal |
|---|---|---|
| WIDE | NEXUS XL, colonne HUD, afficheurs WT et FM | 1 300 × 662 |
| STANDARD | NEXUS S, colonne HUD, afficheurs WT et FM | 1 108 × 626 |
| COMPACT | NEXUS S, états sous WT et moniteur sous FM (visibles), libellés d'axe dans la ligne numérique | 814 × 552 |
| CONSTRAINED | COMPACT à 814 × 552, défilement | en dessous |

**Points de repère** (seuils PT-01, Inspector fermé sauf mention) :

| Fenêtre, zoom | Canvas | Disposition | Pad (px logiques) | Défilement |
|---|---|---|---|---|
| 960 × 640, 100 % | 960 × 558 | COMPACT | 306 | non |
| 1 280 × 812, 100 % | 1 280 × 730 | STANDARD | 404 | non |
| 1 440 × 900, 100 % | 1 440 × 818 | WIDE | 440 (418 en 0.4.1) | non |
| 1 440 × 900, 100 %, Inspector ancré | 1 140 × 818 | STANDARD | 332 (376 en 0.4.1) | non |
| 1 440 × 900, 150 % | 960 × 545 | CONSTRAINED | 300 | oui, 7 px (disparaît si la barre tient sur une rangée : canvas 960 × 570, étape C-04) |
| 960 × 640, 100 %, Inspector ancré | 660 × 558 | CONSTRAINED | 300 | oui |
| 1 920 × 1 200, 100 % | 1 920 × 1 156 | WIDE | 830 | non |

Constats :

1. **WS-P02 paraît tenable** : à 960 × 640, tout tient sans défilement, pad de 306 px, moniteur et états visibles (pas
   seulement repliés). C'est une géométrie calculée, pas encore un rendu : PASS seulement après C-03.
2. **Les seuils du §2.4 ne conviennent pas à la composition en miroir** : ils ont été calculés pour la disposition
   0.4.1 (hauteur 812). Avec eux, presque tout tombe en COMPACT (canvas de 818 px de haut à 1 440 × 900, 730 à
   1 280 × 812). Les seuils PT-01 sont les minimums balayés ci-dessus.
3. **En COMPACT, le pad n'atteint 300 px que si les libellés d'axe passent dans la ligne numérique** (306 px) ; avec
   une ligne de libellé séparée, il fait 292 px.
4. **Inspector ancré** (il prend 300 px) : COMPACT sous 1 408 px de largeur de fenêtre, défilement sous 1 114 px. C'est
   le cas que le tiroir de l'Inspector (OD-05) doit résoudre.
5. Sur très grand canvas, le pad devient très grand (1 230 px à 2 560 × 1 600) : un plafond du pad est à décider en C-03.
6. Dans tous les cas mesurés : aucune plaque ni cellule ne se chevauche, aucune cellule sous son gabarit R1, pad ≥ 230 px
   écran.

macOS (preuves run 34, `ffedce2`) : CORE-11 PASS, PB-02a NON REPRODUIT, PT-01 PASS avec des mesures identiques à Linux
(36 configurations, mêmes minimums) ; barrière PASS, 121 critères, seul échec AUT-02 (connu). GC-01 (deux alternances,
information) : GS-02, GS-03, GS-05, GS-06 PASS ; GS-01 ÉCHEC v3 sur **ENG-1@100 : ×1,88 aux deux alternances (garanti ×1,65)**, ainsi que
ENG-8@100 (×1,71, couvert par DB2-14). ENG-1 (matrice de modulation) n'est pas modifiée par R2-C et n'est pas couverte
par la réserve DB2-14 ; elle revient en tête depuis B2-05 (×1,94 au run 26, ×1,66 non concluant en cinq alternances au
run 30, ×1,53 au run 31). Deux alternances ne suffisent pas à conclure (CE-B2-10).

**Campagne en cinq alternances (run 35, `3e065c0`)** : GS-01 **NON CONCLUANT**, aucun dépassement reproductible sur 42
séries. ENG-1 : ×1,48 à 75 % (garanti ×1,22), ×1,38 à 150 % ; ENG-8@100 ×1,65 (garanti ×1,16, réserve DB2-14). GS-06 :
NON CONCLUANT également (redimensionnement 1 080 × 700 ×1,55, garanti ×1,08 ; glisser d'un NEXUS ×1,55, garanti ×0,79). Pas de nouvel écart ni d'arbitrage. Constat conservé : ENG-1 est durablement 1,2 à 1,5 fois plus lente que la
référence, près du seuil ; à surveiller en R2-E (matrice de modulation) et à mesurer sur machine physique (EC-35).

Décisions demandées au propriétaire avant C-03 : seuils de disposition (OD-04), libellés d'axe en COMPACT, seuils
candidats du lot (CORE-04, CORE-05, WS-P07, WS-P13, CORE-09), Inspector en tiroir en PERFORMANCE (OD-05).

## Décisions du propriétaire (2026-11-29, après PT-01)

| Sujet | Décision |
|---|---|
| Seuils de disposition (OD-04) | **Seuils mesurés par PT-01** : WIDE ≥ 1 300 × 662, STANDARD ≥ 1 108 × 626, COMPACT ≥ 814 × 552 (canvas logique) ; CONSTRAINED en dessous |
| Libellés d'axe du Core en COMPACT | **À côté des valeurs, dans la ligne numérique sous le pad** (pad de 306 px à 960 × 640) ; WIDE et STANDARD gardent une ligne de libellé |
| Inspector ouvert sur petite fenêtre (OD-05, PERFORMANCE) | **Tiroir au-dessus du moniteur** : les commandes de jeu restent visibles (WS-I06) |
| Règles du lot | **Validées** : pad ≥ 300 px en WIDE, STANDARD et COMPACT (CORE-04) ; barre sur une rangée à 1 440 px (WS-P07) ; UNDO et REDO ≥ 50 px (WS-P13) ; Page Haut / Page Bas pour Z (CORE-09) |

CORE-05 (pad ≥ 220 px écran à tout zoom) n'a pas été soumis : il reste un seuil candidat ; mesure PT-01 : 230 px au
minimum.

## Critères de C-03 (enregistrés avant mesure, 2026-11-29)

C-03 câble la géométrie de PT-01 dans `PerformanceView` (plaques, colonnes, bandeau, gabarit XL ou S, moniteur et états)
et l'intérieur du Core qui en dépend (pad, canal Z, ligne de libellé, bandeau CROSS ou ligne numérique). Le tiroir de
l'Inspector, la barre et les afficheurs ajoutés suivent en C-04 à C-06.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| LAY-GEOM | Pour les 36 configurations de PT-01, les bornes réelles des plaques et des commandes de `PerformanceView` sont celles de `computePerfLayout` (seuils OD-04) ; aucun chevauchement ; chaque commande à son gabarit R1 | O | AUTO |
| WS-P01, WS-P02 | Aucun défilement à 1 440 × 900 et à 960 × 640, 100 %, Inspector fermé (éditeur réel) | O | AUTO |
| CORE-04 | Pad ≥ 300 px logiques en WIDE, STANDARD et COMPACT, mesuré sur le composant | O | AUTO |
| WS-P05, CORE-07 | Un redimensionnement ou un zoom pendant un glisser (Core, NEXUS) ne change pas la disposition avant la fin du geste ; elle est appliquée au relâchement | O | AUTO |
| WS-P06 | Paramètre inspecté et focus clavier conservés au changement de disposition | O | AUTO |
| WS-P04 | Moniteur ou états repliés : indicateur visible, accès en un clic | O | AUTO |
| WS-P09, CORE-10 | Rangs 4 à 9 pilotables au clavier dans chaque disposition ; saisie numérique des trois axes du Core, titre accessible = nom hôte | O | AUTO |
| Non-régression | UI04-COV 703 / 703, UI04-CLIP, UI04-CORE, UI04-UNDO, AX-01, AX-03, NX-08, CORE-11, TEL-*, HUD-* ; COV-R1 : dénominateurs republiés et écarts justifiés (les commandes changent de gabarit selon la disposition) ; GC-01 mesuré, seuils inchangés | O | AUTO |

## C-03a — VALUE FIELD (proposé) : critères enregistrés avant mesure (2026-11-29)

Décision du propriétaire (2026-11-29) : pour la ligne numérique du Core, **créer une petite case de valeur** (fenêtre de
valeur du NEXUS seule, avec son libellé), **montrée sur capture avant intégration**. Le composant est écrit et testé
seul ; aucun écran de production ne l'utilise tant que la capture n'est pas validée.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| FIELD-01 | Composant seul, sur le vrai processeur (`cross.fwd`) : un glisser vertical = 1 début et 1 fin de geste hôte et 1 transaction Undo ; Maj = réglage fin (× 0,1) ; flèches = ± 1 % ; Suppr = valeur par défaut ; Entrée ouvre la saisie ; destruction pendant un glisser : geste refermé, édition suivante = 1 transaction ; aucune écriture sur un autre paramètre | O | AUTO |
| FIELD-AX | Rôle slider, titre accessible = nom hôte du registre, valeur accessible = texte affiché (format D-5) | O | AUTO |
| FIELD-FIT | Les trois libellés d'axe validés (`X · WT→FM`, `Y · FM→WT`, `Z · CROSS LVL`) et les valeurs extrêmes tiennent sans troncature dans la ligne numérique COMPACT (tiers de 528 px, 24 px de haut) et dans le bandeau CROSS (44 px) | O | AUTO |
| FIELD-CAP | Planche de capture produite (états : repos, survol, focus, appui, saisie, modulé, désactivé ; mises en page LINE et STACK) pour la validation du propriétaire | O | AUTO + SUBJ |

### C-03a — résultats (Linux)

FIELD-01, FIELD-AX, FIELD-FIT et FIELD-CAP PASS ; barrière PASS (125 critères, seul échec AUT-02 connu). Planche :
[value-field/value-field-proposed-linux.png](value-field/value-field-proposed-linux.png). Largeur minimale LINE du libellé
le plus long (`Z · CROSS LVL`) : 146 px pour 176 disponibles. Limites déclarées : pas de molette, pas de menu contextuel
(MIDI Learn et Inspect restent sur le pad, le canal Z et l'Inspector). macOS (preuves run 36, `2f5bbc7`) : mêmes résultats, barrière PASS.

**Capture macOS validée par le propriétaire le 2026-11-29** (« Oui, je valide ») : le VALUE FIELD entre dans le jeu de
composants pour la ligne numérique du Core ; intégration en C-03.

## C-03 — composition en miroir câblée : résultats (Linux, 2026-11-29)

`PerformanceView` applique la géométrie de `ui/PerformanceLayout.h` (seuils OD-04). Les commandes qui changent de gabarit
selon la disposition existent en deux exemplaires créés ensemble (NEXUS XL et NEXUS S pour WT X, WT Y, WT Z, FM INDEX,
FM FDBK ; PLASMA et NEXUS S pour BALANCE et OUT GAIN) : la disposition ne détruit aucun composant, elle affiche l'un ou
l'autre et lui transmet le focus clavier. L'intérieur du Core suit la disposition : plan XY carré, canal Z, libellés d'axe
contre le plan, trois VALUE FIELD (bandeau CROSS en WIDE et STANDARD, ligne numérique en COMPACT).

| Critère | Résultat | Mesure |
|---|---|---|
| LAY-GEOM | PASS | 36 configurations × 2 états du réseau FM (sans et avec auto-boucle : FM FDBK absent puis présent) ; 2 204 plaques et cellules mesurées sur les composants : 0 écart avec `computePerfLayout`, 0 chevauchement, 0 sous le gabarit R1, 0 libellé tronqué |
| WS-P01, WS-P02 | PASS | 1 440 × 900 : WIDE, vue = canvas 1 440 × 818 ; 960 × 640 : COMPACT, vue = canvas 960 × 558 ; aucun défilement |
| CORE-04 | PASS | plan XY mesuré sur le composant : 306 px au minimum en WIDE, STANDARD et COMPACT |
| WS-P05, CORE-07 | PASS | glisser du Core puis Inspector ancré, fenêtre 960 × 640 et zoom 150 % : disposition conservée, appliquée au relâchement ; 1 début et 1 fin de geste hôte par axe ; même résultat pour un NEXUS XL (WT X) |
| WS-P06 | PASS | 9 commandes focalisées : focus et paramètre inspecté conservés de WIDE à STANDARD, COMPACT et retour |
| WS-P04 | PASS | voir « Éléments repliés » ci-dessous |
| WS-P09 | PASS | 45 vérifications clavier (rangs 4 à 9) dans les trois dispositions |
| CORE-10 | PASS | 9 saisies numériques (trois axes × trois dispositions), titre accessible = nom hôte |
| Non-régression | PASS | barrière : 135 critères, seul échec AUT-02 (connu). UI04-NAV : 0 composant détruit par la navigation. GC-01 : mesuré par l'intégration continue macOS |

Preuves : [c03/linux/](c03/linux/) (résultats, captures des trois dispositions, couverture).

### Éléments repliés (WS-P04)

- **Plaques.** Aucun canvas (793 821 balayés) ne replie la plaque MONITOR ou AUTONOMOUS STATES à partir du seuil COMPACT ;
  en dessous, la vue défile (CONSTRAINED).
- **Lignes d'état en COMPACT.** PT-01 avait prévu 110 px pour la plaque des états ; l'afficheur R1 complet (en-tête, pied,
  sept lignes) en demande davantage (EC-38). En dessous de 112 px de haut, l'afficheur passe en **lecture compacte** :
  lignes seules (le titre est celui de la plaque, la source est dans l'infobulle). Si toutes les lignes ne tiennent pas,
  les lignes secondaires cèdent d'abord et un indicateur **« +N »** le signale. **Un clic ouvre le panneau complet**
  au-dessus de la composition ; un clic le referme. Mesure à 960 × 640 : 6 lignes sur 6 dans l'état initial ; 4 sur 7 et
  « +3 » avec un module armé, le Drone configuré et l'exécution suspendue (bouton AUTHORIZE affiché).
- **Sélecteur du moniteur.** La colonne HUD de 268 px ne laisse pas toujours « SPECTRUM » tenir dans un segment de
  largeur égale. Règle : segments égaux s'ils tiennent tous (rendu R1 inchangé) ; sinon segments proportionnels au
  libellé ; sinon liste R1 (COMPACT). Linux : segments proportionnels dans 20 configurations, liste dans 16, aucun libellé
  tronqué. Le résultat dépend de la police de la plate-forme : à relever sur macOS.

### Première mesure macOS (run 37, `21014e5`) : deux défauts, corrigés

La barrière macOS a refusé `21014e5` : UI04-CLIP et LAY-GEOM signalaient le libellé `Y · FM→WT` de la ligne numérique
trop large de quelques pixels au plus petit canvas COMPACT (champ de 127 px ; la police de macOS est un peu plus large que
celle de Linux, où le test passait). La capture macOS montrait aussi le titre de la plaque BALANCE coupé en COMPACT.
Corrections : la ligne numérique COMPACT prend la largeur de la plaque (+ 12 px) et répartit la place selon la largeur de
chaque libellé ; un titre de plaque qui ne tient pas est réduit à sa partie avant « // » ; LAY-GEOM vérifie désormais les
titres de plaque et publie la largeur mesurée des libellés d'axe et la marge restante (Linux : 54,7 / 54,5 / 55,6 px, marge
16,2 px). Les seuils OD-04 ne changent pas.

### Résultats macOS (run 38, `ea0e354`)

Barrière **PASS** (135 critères, seul échec AUT-02 connu) ; les dix critères de C-03 PASS ; UI04-CLIP PASS. Mêmes mesures
que sous Linux, à trois différences près, dues à la police de la plate-forme : libellés d'axe 56,4 / 56,6 / 51,9 px (marge
de la ligne numérique au plus petit canvas COMPACT : 16,1 px) ; sélecteur du moniteur en **segments égaux** dans 20
configurations (les segments proportionnels ne servent pas sur macOS) et en liste R1 dans 16 ; COV-R1 : ActionCell et
SYNAPTIC TRACK rendus R1 comme au run 36. GC-01 (deux alternances, VM comparative) : aucun dépassement reproductible ;
GS-01 NON CONCLUANT sur ENG-8 (réserve DB2-14 inchangée). Preuves :
`B2-PRODUCTION-INTEGRATION/PB/runs/macos/run38-ea0e354/` (captures `c03-performance-*.png`) et
`B2-PRODUCTION-INTEGRATION/GC01/macos/run38-ea0e354/`. Component Lab : comparaison aux références R1 inchangée (run 35).

Relevé pour C-04 : à 960 × 640, quand le bouton AUTHORIZE de la barre est affiché, la crête PEAK de la barre n'a plus de
place (rang 2 : toujours visible).

### Ajouts soumis au propriétaire : validés le 2026-11-29 sur captures macOS (run 38)

Réponses du propriétaire (cases à cocher, captures `c03-performance-*.png` du run 38) : BALANCE et OUT GAIN en petits
boutons ronds en petite fenêtre : **« Oui, d'accord »** ; liste des états raccourcie avec « +3 » et liste entière en un
clic : **« Oui, d'accord »** ; choix du moniteur en liste déroulante en petite fenêtre, inchangé en grande fenêtre :
**« Oui, d'accord »** ; écran entier (images WIDE et STANDARD) : **« Oui, je valide »**.

Non présenté : les segments proportionnels du sélecteur du moniteur. Ils n'apparaissent pas sur macOS (segments égaux
dans les 20 configurations larges) ; ils restent un repli technique pour une police plus large, sans validation propre.

| Ajout | Nature | Fichier |
|---|---|---|
| BALANCE et OUT GAIN en NEXUS S en COMPACT | 2 occurrences ajoutées au référentiel R1, qui reste figé : même paramètre, même libellé validé (BALANCE, OUT GAIN), forme nouvelle | [C-LABEL-ADDITIONS.csv](C-LABEL-ADDITIONS.csv), `tools/gen_ui_labels.py` (2 214 + 2 = 2 216 occurrences ; P1 : 324 + 2) |
| Lecture compacte des lignes d'état, indicateur « +N », panneau complet en un clic | extension du peintre Cybernetic HUD (variantes Autonomy et Diagnostic). Quand toutes les lignes tiennent dans le gabarit R1, le rendu est inchangé | `ui/r2/R2Hud.cpp` (`hudRowsLayout`) |
| Segments proportionnels du sélecteur du moniteur | option du peintre SYNAPTIC (`TrackView::fitted`), inactive par défaut | `ui/r2/R2Painters.cpp` |

Les deux premiers points sont **validés** ; pour le troisième, seule la liste en petite fenêtre a été présentée et
validée.

### Couverture R1 (COV-R1)

Dénominateurs republiés dans [C-COVERAGE-DENOMINATORS.csv](C-COVERAGE-DENOMINATORS.csv), chaque écart justifié : NEXUS
3 508 → 3 484, PLASMA 36 → 24, Cybernetic HUD 432 → 444, nouvelle famille VALUE FIELD 36 (toutes R1). La mesure compte
désormais neuf familles.

### Limites déclarées de C-03

- LAY-GEOM vérifie les bornes, les recouvrements et le gabarit des commandes ; il ne juge pas la lisibilité des afficheurs
  HUD. Le défaut des lignes d'état en COMPACT (EC-38) a été trouvé à la lecture des captures, pas par un test ; WS-P04 le
  couvre désormais.
- En lecture compacte, une valeur secondaire trop longue est abrégée par des points de suspension (« never observ… ») ;
  le texte entier est dans le panneau complet.
- Le panneau complet des états s'ouvre à l'échelle du zoom, dans la vue ; il se ferme par un clic, au changement de
  disposition et au changement d'espace. Pas de fermeture par Échap.
- EC-37 : les trois occurrences « NEXUS S » du Core dans le référentiel sont portées par des VALUE FIELD ; la troisième
  affiche son libellé validé `CROSS LVL` (le canal Z garde `Z · CROSS LVL`).
- Barre, tiroir de l'Inspector, ordre de tabulation et afficheurs détaillés : C-04 à C-06.

## C-04 — barre globale : décision et critères enregistrés avant mesure (2026-11-29)

**Décision du propriétaire (2026-11-29, case à cocher, croquis à l'échelle) : barre sur deux rangées, comme la maquette
PT-06.** La règle WS-P07 (une rangée à 1 440 px), validée plus tôt le même jour, est **retirée** : avec les cellules au
gabarit R1 (icône d'impulsion conservée, DB2-11), il manque environ 190 px à 1 440 px pour tout tenir sur une rangée.
Conséquence : la barre garde 82 px de haut à toutes les largeurs ; les fenêtres de 1 572 px et plus, qui avaient une
barre d'une rangée (44 px), perdent 38 px de canvas (mesures PT-01 republiées).

Composition visée (maquette PT-06) : rangée 1 : marque (si la place le permet), préréglage (‹ nom ›), PRESETS, SAVE…,
UNDO, REDO, message d'état, crête PEAK, PANIC ; rangée 2 : espaces, état d'autonomie, QUALITY, DRONE, AUTHORIZE (si
l'exécution est suspendue), zoom, INSPECTOR.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| BAR-01 | Barre sur deux rangées et 82 px de haut à toutes les largeurs (960 à 2 560 px) et à tous les zooms ; canvas logique inchangé à 1 440 × 900 (1 440 × 818) et à 960 × 640 (960 × 558) | O | AUTO |
| BAR-R1 (EC-23, barre) | À 960, 1 440 et 1 920 px de large, dans l'état initial et dans l'état suspendu (AUTHORIZE affiché) : toutes les cellules de la barre (‹, ›, PRESETS, SAVE…, UNDO, REDO, DRONE, AUTHORIZE, INSPECTOR, PANIC) sont rendues en R1 ; aucun libellé tronqué, aucun chevauchement, tout dans la barre | O | AUTO |
| EC-25 | La crête de la barre est un afficheur Cybernetic HUD Numeric compact (MEAS) d'au moins 44 px de haut ; NO DATA sans bloc audio ; rouge seulement au-dessus de 0 dBFS ; les lectures extrêmes (−120.0, +6.0, −inf, NO DATA) tiennent sans troncature | O | AUTO |
| WS-P13 | UNDO et REDO : au moins 50 px de large | O | AUTO |
| WS-P15 | PANIC et la crête entiers et visibles dans les 12 configurations d'UI04-CLIP, dans les trois espaces, états initial et suspendu ; barre non zoomée (mêmes bornes à 75, 100 et 150 %) | O | AUTO |
| BAR-AUTO (rang 3) | État d'autonomie dans la barre, lu sur la télémétrie publiée, identique dans les trois espaces : indicateur AUTONOMY (AUTHORIZED, SUSPENDED, REVOKED ; RENDER en rendu hors temps réel ; ARMED n quand la largeur le permet) ; AUTHORIZE affiché si et seulement si l'exécution est suspendue. À 1 440 px : indicateur et AUTHORIZE visibles ensemble. À 960 px, exécution suspendue : le bouton AUTHORIZE (affiché seulement dans cet état) peut tenir lieu d'indicateur (limite déclarée) | O | AUTO |
| Non-régression | UI04-PANIC, UI04-CLIP, TEL-PEAK et TEL-* (l'afficheur remplace le texte), AX-01, AX-03, COV-R1 (barre en R1 ; dénominateurs et motifs republiés), PT-01 et LAY-GEOM (canvas des fenêtres larges), GC-01 mesuré, seuils inchangés | O | AUTO |

Le tiroir de l'Inspector (OD-05, WS-I06) suit en C-04b, avec ses critères.

### C-04 — résultats (Linux, 2026-11-29)

| Critère | Résultat | Mesure |
|---|---|---|
| BAR-01 | PASS | 48 configurations (6 tailles × 4 zooms × Inspector) : 82 px, deux rangées ; canvas 1 440 × 818 et 960 × 558 inchangés |
| BAR-R1 | PASS | 960, 1 440 et 1 920 px × 3 espaces × 2 états : 258 cellules, onglets, afficheurs et listes ; 0 hors gabarit R1, 0 texte coupé, 0 chevauchement |
| EC-25 | PASS | crête en afficheur HUD Numeric compact de 44 px ; NO DATA avant tout bloc ; rouge seulement au-dessus de 0 dBFS ; 15 lectures extrêmes sans troncature ; largeur 230 px |
| WS-P13 | PASS | UNDO 79 px, REDO 79 px |
| WS-P15 | PASS | 72 vérifications : PANIC et crête entiers, visibles, mêmes bornes à tous les zooms |
| BAR-AUTO | PASS | initial : `AUTHORIZED · ARMED 0` ; module armé et autorisé : `AUTHORIZED · ARMED 1`, témoin plein ; suspendu à 1 440 px : `SUSPENDED · ARMED 1`, témoin anneau, AUTHORIZE visible ; rendu hors temps réel : `· RENDER` ; Panic : `REVOKED` ; identique dans les trois espaces ; même compte que la plaque de PERFORMANCE |
| Non-régression | PASS | barrière : 141 critères, seul échec AUT-02 (connu) ; COV-R1 : barre entièrement en R1 |

Ce qui change dans la barre :

- **Cellules R1.** Chaque cellule a la largeur de son gabarit R1 : ActionCell de la barre 1 932 / 1 932 en R1 (276 avant),
  DRONE en R1 (0 avant). Couverture ActionCell totale : 3 194 / 4 128 (Linux).
- **Crête (EC-25 levé).** Afficheur Cybernetic HUD Numeric compact (MEAS), 230 × 44 px, 204 px au moins.
- **État d'autonomie (rang 3).** Une ligne d'état en lecture compacte (même rendu que les états de PERFORMANCE en petite
  fenêtre) : témoin, `AUTONOMY`, état, et `ARMED n` quand la largeur le permet. Trois lectures de télémétrie ajoutées à
  l'inventaire B2-06 (`autonomyAuthorized`, `autonomyLatched`, `offline` ; classe A).
- **Marque.** `SUBDESTRUCKT — SYMBIOTIC HYBRID SYNTHESIZER`, comme la maquette, seulement si la rangée 1 a la place.
- **Zoom.** En rangée 2 ; il passe en rangée 1 quand la rangée 2 est pleine (960 px, exécution suspendue).
- **Canvas.** Les fenêtres de 1 572 px et plus perdent 38 px de haut (PT-01 republié,
  [pt01/linux/](pt01/linux/)) ; aucune disposition ne change dans les 36 configurations.

Preuves : [c04/linux/](c04/linux/).

### C-04 — première mesure macOS (run 39, `06bc547`) : fonctionnel PASS, coût de rendu en hausse, corrigé

Barrière macOS PASS, les six critères de C-04 PASS. **GC-01 (deux alternances, VM comparative) : dépassements
reproductibles** que le run 38 ne montrait pas : GS-02 (rafraîchissement dynamique de PERFORMANCE) × 2,10 ; GS-06
(redimensionnement 1 080 × 700) × 1,77 ; GS-01 sur ENG-8@100 (× 2,04, réserve DB2-14), ENG-1@75 (× 1,60) et ENG-2@75
(× 1,57). Lecture : la médiane des rapports ENG passe de 1,21 (run 38) à 1,40 ; chaque rendu complet coûte 2 à 4 ms de
plus. Cause mesurée sous Linux : la barre en R1 (dégradés, biseaux, deux montures HUD) coûte 3,4 ms par rendu complet, et
la crête redessinait sa monture entière 30 fois par seconde.

Corrections : (1) les cellules, les onglets et les afficheurs de la barre gardent leur rendu en image tant qu'ils ne
changent pas (0,66 ms au lieu de 3,4 ms sous Linux) ; (2) quand seule la lecture de la crête change, seule sa zone est
invalidée ; EC-25 vérifie que ce rendu partiel donne les mêmes pixels qu'un repeint complet (7 changements, 0 pixel
différent). Limite déclarée : après le premier rendu, GP-01 mesure pour la barre le coût d'une copie d'image ; le premier
rendu complet garde son coût réel. Campagne GC-01 de cinq alternances lancée sur la correction.

**Campagne run 40 (`c00144e`, cinq alternances, VM comparative)** : barrière macOS PASS ; **aucun dépassement
reproductible** (GS-01 : 0 sur 42 séries, 20 non concluantes ; GS-06 : 0 sur 5 ; GS-02 : non concluant). Ce n'est pas un
PASS de performance : plusieurs séries restent non concluantes, dont le rafraîchissement dynamique de PERFORMANCE (GS-02,
rapport médian 1,75, garanti 1,21 ; il était déjà à 1,86 au run 36, avant R2-C) et ENG-1@75 (rapport médian 1,50). Ces
points restent en vigilance jusqu'à une mesure sur machine physique (EC-35, EC-36).

### C-04 — validations du propriétaire (2026-11-29, captures macOS du run 39)

Cases à cocher, image des quatre situations de la barre (1 440 px et 960 px, état initial et exécution suspendue) :

- Barre entière (marque à gauche, crête en afficheur, état AUTONOMY, `‹` et `›` sans icône d'impulsion) : **« Oui, je
  valide »**.
- À 960 px, exécution suspendue : AUTHORIZE tient lieu d'indicateur AUTONOMY : **« Oui, d'accord »**.

Non montrés sur capture, donc sans validation propre : la place du compteur ELP (point 2 ci-dessous) et la lecture NO DATA
de la crête (point 5).

### C-04b — Inspector en PERFORMANCE : le tiroir est retiré (décisions du 2026-11-29)

Mesures (PT-01, éditeur réel) : avec l'Inspector ancré (300 px), une fenêtre de 1 114 px de large ou plus garde un canvas
d'au moins 814 px : disposition COMPACT ou mieux, sans défilement, rangs 4 à 9, moniteur et états visibles. À
1 280 × 812, l'Inspector ancré donne un pad de 466 px ; en tiroir au-dessus de la colonne HUD il donnerait 404 px et
cacherait le moniteur et les états. Sous 1 114 px, aucune zone libre ne peut recevoir l'Inspector entier sans couvrir un
rang 4 à 9 (le moniteur de la disposition COMPACT fait 192 × 214 px).

| Sujet | Décision du propriétaire |
|---|---|
| Fenêtre moyenne et grande | **L'Inspector reste ancré à droite** (« Le laisser à droite »). La décision OD-05 du matin (tiroir au-dessus du moniteur) est remplacée ; je l'avais présentée à tort comme acquise pour les fenêtres moyennes |
| Petite fenêtre (moins de 1 114 px) | **Comme aujourd'hui** (la vue rétrécit et défile) ; **un mini-Inspector à la place du moniteur sera fait avec le lot Inspector (R2-E)** |

Critère enregistré avant mesure :

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| INS-DOCK (WS-I06) | PERFORMANCE, Inspector ancré, 100 % : pour une fenêtre de 1 114 à 1 407 px de large et de 640 px de haut ou plus, aucun défilement ; WT X, Y, Z, FM INDEX, FM FDBK, plan XY, canal Z, M1 à M4, BALANCE, OUT GAIN, moniteur et états entiers dans la zone visible ; l'Inspector ne recouvre pas la vue | O | AUTO |

**INS-DOCK : PASS (Linux)** : 24 fenêtres de 1 114 à 1 407 px de large et de 640 à 900 px de haut, Inspector ancré :
0 défilement, 0 commande hors de la zone visible, 0 recouvrement ; canvas minimal 814 px ; à 1 113 px la vue défile ;
1 280 × 812 : pad de 466 px Inspector ancré, 404 px Inspector fermé.

### C-04 — points proposés (détail)

1. `‹` et `›` sans l'icône d'impulsion (DB2-11 la conservait sur les actions) : le glyphe sert d'icône ; avec elle, chaque
   touche prendrait 52 px au lieu de 30.
2. Compteur ELP : il n'est plus dans le texte de la crête ; il précède le message d'état (rouge) et figure dans
   l'infobulle de la crête. À 960 px le message d'état n'a pas toujours la place : infobulle seulement.
3. À 960 px, exécution suspendue : l'indicateur AUTONOMY n'a pas la place ; le bouton AUTHORIZE et la cellule DRONE
   (`ARMED`) portent l'état (limite déclarée dans BAR-AUTO).
4. Marque en rangée 1.
5. Afficheur de barre : une lecture NO DATA est dessinée en texte atténué et sans unité (règle B2-06, peintre HUD).

## C-05 — enveloppe 2D du Core : critères enregistrés avant mesure (2026-11-29)

Déjà acquis par les étapes précédentes : CORE-01 et CORE-02 (UI04-CORE), CORE-04, CORE-07, CORE-10 (C-03), CORE-08
(WS-P05 : un geste hôte par axe), CORE-11 (C-01), WS-P12 (statut STATIC PREVIEW secondaire, à droite du titre : écran
validé par le propriétaire en C-03). CORE-14 : le rendu 2D est le seul rendu jusqu'à ARCH-UI-05. CORE-16 : sans objet
(aucune animation avant ARCH-UI-05).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| CORE-06 | Le rendu du plan XY (membranes, grille, réticule Base, point Effective, message Master = 0) est rogné au carré du plan : pour deux positions différentes de X, Y, Z et avec un point Effective, aucun pixel ne change hors du carré dans la peinture propre du Core (enfants exclus), en WIDE, STANDARD et COMPACT | O | AUTO |
| CORE-03 | WIDE et STANDARD : libellés `X · WT→FM` et `Y · FM→WT` peints au corps critique (12 px, OD-06) hors du plan, sans troncature. COMPACT : libellés portés par la ligne numérique (décision du 2026-11-29), au corps des libellés (11 px) : mesuré et consigné comme écart pour INT-08 (C-07), non jugé ici | O | AUTO |
| CORE-09 | Clavier, valeurs exactes : flèches ± 1 % (X gauche / droite, Y bas / haut), Maj ± 0,1 %, Page Haut / Bas ± 10 % pour Z ; bornes 0 et 1 respectées ; une transaction Undo par frappe | O | AUTO |
| CORE-12 | Le point Effective n'est peint que si `modulated[cross.fwd]` ou `modulated[cross.rev]` est publié ; les valeurs des trois cases restent la Base quand l'Effective diffère | O | AUTO |
| CORE-13 | Une écriture hôte hors geste (automation) déplace le réticule au rafraîchissement suivant ; le Core n'ouvre aucun geste et n'écrit rien en retour (valeur hôte inchangée après 30 rafraîchissements) | O | AUTO |
| EC-13 | Libellé `Z · CROSS LVL` du canal Z dans la disposition de production : gabarit PLASMA V R1 tenu, aucune troncature, dans les trois dispositions | O | AUTO |
| CORE-05 | Information (seuil candidat non soumis) : plus petit côté du plan en px écran sur les 36 configurations | — | AUTO |

### C-05 — résultats (Linux, 2026-11-29)

| Critère | Résultat | Mesure |
|---|---|---|
| CORE-06 | PASS | peinture propre du Core, trois dispositions, trois états : 0 pixel différent hors du plan XY |
| CORE-03 | PASS | libellés d'axe à 12 px en WIDE et STANDARD, entiers, hors du plan. COMPACT : 11 px dans la ligne numérique (écart consigné, non jugé) |
| CORE-09 | PASS | 12 frappes : valeurs exactes, bornes respectées, une transaction Undo par frappe |
| CORE-12 | PASS | point Effective seulement si publié, déplacé avec la valeur publiée ; cases à la Base |
| CORE-13 | PASS | 4 écritures hôte hors geste : réticule suivi, aucune écriture en retour, aucun geste ouvert |
| EC-13 | PASS | `Z · CROSS LVL` : PLASMA V R1, sans troncature, dans les trois dispositions |
| CORE-05 | information | plus petit plan : 230 px écran (1 280 × 812, 75 %, Inspector ancré) ; seuil candidat de 220 px non soumis |

Barrière : 149 critères, seul échec AUT-02 (connu). Preuves : [c05/linux/](c05/linux/).

**macOS (run 42, `b0b90cf`)** : barrière PASS, les sept résultats de C-05 identiques. GC-01 (deux alternances, VM
comparative) : GS-01 et GS-06 sans dépassement reproductible ; GS-02 (rafraîchissement dynamique de PERFORMANCE)
reproductible à × 1,70. Ce dépassement n'est pas apparu avec C-05 : il était à × 1,86 au run 36, avant R2-C (× 1,46,
× 2,10, × 1,75 aux runs 38, 39 et 40). Il reste à traiter en C-07 (mesures GC-01 du lot) et à mesurer sur machine
physique (EC-35).

Deux changements du Core :

- **Rendu rogné au plan (CORE-06).** Avant, les membranes et le réticule débordaient du plan aux valeurs extrêmes (dont les
  valeurs par défaut X = Y = 1) et passaient sur le canal Z et l'en-tête.
- **Zone utile du plan réduite de 8 px (validé par le propriétaire le 2026-11-29 sur capture macOS avant / après, runs 38
  et 42 : « Oui, je valide »).** Pour que le réticule reste entier aux valeurs extrêmes malgré le
  rognage, le tracé et le clic utilisent le plan réduit de 8 px ; un clic dans la marge donne 0 ou 1. Conséquence : la
  course du glisser est plus courte de 16 px (3,6 % à 1 440 × 900, 5,2 % à 960 × 640). Les gestes ne changent pas.

Écart consigné (EC-41) : en COMPACT, les libellés d'axe sont au corps de 11 px (8,25 px écran à 75 %), sous le corps
critique de 12 px ; à traiter avec INT-08 en C-07.

## C-06 — ordre de tabulation : critère enregistré avant mesure (2026-11-29)

Les deux afficheurs ajoutés par PT-06 (position WT, réseau FM) sont en place depuis C-03. Constat, sans nouveau critère :
ils réutilisent les vues du moniteur (`XYView`, `NetworkView`), dont les lectures de télémétrie figurent déjà à
l'inventaire B2-06 (TEL-INV PASS, aucune lecture ajoutée : INV-11) ; au repos ils n'invalident rien (GS-03 PASS aux runs
38 à 42).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| AX-02 | Barre et PERFORMANCE, en WIDE, STANDARD et COMPACT, Inspector fermé : la touche Tab parcourt chaque commande visible, active et focalisable une fois et une seule, dans l'ordre visuel : barre (rangée 1 de gauche à droite, puis rangée 2), puis WT X, WT Y, WT Z, plan XY du Core, canal Z, cases X, Y, Z, FM INDEX, FM FDBK, sélecteur du moniteur, M1 à M4, BALANCE, OUT GAIN ; Maj + Tab parcourt l'ordre inverse. Inspector ouvert : ses commandes viennent après celles de la vue. Le focus conservé au changement de disposition est déjà vérifié par WS-P06 | O | AUTO |

### C-06 — résultats (Linux, 2026-11-29)

Première mesure : dans PERFORMANCE, l'ordre de tabulation suivait déjà l'ordre visuel ; dans la barre, il sautait de REDO
à DRONE (rangée 2) avant PANIC. Correction : la barre fixe son ordre de tabulation d'après la position de ses commandes
(rangée 1 de gauche à droite, puis rangée 2), à chaque disposition. **AX-02 PASS** : quatre situations (WIDE, STANDARD,
COMPACT, Inspector ouvert), Tab et Maj + Tab, 224 commandes parcourues dans l'ordre visuel, 0 écart ; avec l'Inspector
ouvert, ses commandes viennent après celles de la vue. Barrière : 150 critères, seul échec AUT-02 (connu).

Limite déclarée : AX-02 couvre la barre et PERFORMANCE ; SOUND DESIGN, ENGINEERING et l'intérieur de l'Inspector
relèvent de R2-D et R2-E.

## C-07 (première partie) — coût de rendu de PERFORMANCE : critère enregistré avant mesure (2026-11-29)

Constat (banc local Linux, mesure du temps par composant à 1 440 × 900) : les montures des afficheurs Cybernetic HUD
(verre, encadrement, en-tête, pied) coûtent 3 à 5 ms chacune par rendu (moniteur 4,7 ms, états 2,9 ms, position WT
3,3 ms, réseau FM 3,5 ms) contre 0,5 ms pour un NEXUS XL ; les deux afficheurs ajoutés par PT-06 se redessinent à chaque
rafraîchissement quand WT ou FM est modulé. C'est la part dominante du dépassement GS-02.

Correction prévue : la monture d'un afficheur, qui ne dépend pas des données, est gardée en image et n'est recalculée que
si sa description, sa taille ou l'échelle changent (cadres plats exclus : peu coûteux et souvent pleine page) ; le Core
n'invalide que son plan.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| MOUNT-ID | Pour les variantes Scope, Spectrum, Numeric, Meter, Autonomy et la monture commune (afficheurs XY et réseau), aux échelles 1 et 2 : le rendu avec monture gardée en image est identique, pixel pour pixel, au rendu direct, y compris après un changement de données, de titre et de taille. À l'échelle 1,5 : écart maximal par canal publié (information) | O | AUTO |
| GC-01 | Campagne de cinq alternances sur macOS : aucun dépassement reproductible sur GS-01, GS-02 et GS-06 ; seuils inchangés | O | AUTO (VM comparative) |

### C-07 (première partie) — résultats (Linux, 2026-11-29)

**MOUNT-ID PASS** : 72 comparaisons, 0 pixel différent aux échelles 1 et 2 ; à l'échelle 1,5 : 0 aussi. L'image n'est
utilisée que si la monture tombe sur un nombre entier de pixels physiques ; sinon elle est peinte directement (aucun
lissage, aucune perte de netteté). Barrière : 151 critères, seul échec AUT-02 (connu).

Banc local (mode rapide, machine de développement bruitée : ordre de grandeur seulement,
[c07/linux/](c07/linux/)) :

| Série | Avant | Après |
|---|---|---|
| Rafraîchissement dynamique de PERFORMANCE (rendu, médiane) | 20,4 ms | 9,9 ms |
| Rendu complet de PERFORMANCE, 100 % | 36,3 ms | 21,0 ms |
| Redimensionnement 1 440 × 900 | 41,6 ms | 29,2 ms |
| ENG-8 (cadre plat, sans image) | 10,6 ms | 12,0 ms (dans le bruit du banc local) |

Essai écarté : garder en image la couche Base du plan du Core. Aucun gain mesuré (17,9 ms avant et après) ; retiré.

Limites déclarées : sous un zoom qui place l'afficheur à cheval sur deux pixels physiques, l'image est posée sur le pixel
le plus proche (décalage d'un demi-pixel au plus par rapport au rendu direct) ; mémoire : une image par afficheur R1
visible (272 × 252 px à l'échelle 2 : 1,1 Mo). La mesure macOS (campagne de cinq alternances) fait foi.

### C-07 (première partie) — campagne macOS run 44 (`9df6968`) et critère mémoire enregistré avant mesure

Barrière macOS PASS ; MOUNT-ID PASS (0 pixel différent). Campagne de cinq alternances (VM comparative) : **aucun
dépassement reproductible**. Rapports médians : rafraîchissement dynamique de PERFORMANCE (GS-02) **0,98** (1,75 au
run 40) ; rendu complet de PERFORMANCE 0,91 à 1,05 (1,37 à 1,39 au run 40). Les verdicts restent « non concluant » pour
la plupart des séries (dispersion de la VM), dont le redimensionnement 1 080 × 700 (rapport médian 1,74, garanti 0,98) et
ENG-8 (1,65, réserve DB2-14) : pas de PASS de performance sans mesure physique (EC-35).

**Contrepartie relevée : mémoire.** Le surcoût mémoire de l'éditeur (GS-05) passe de 1,02 à 1,10 fois la référence
(runs 38 à 40) à **1,17** (seuil 1,25 ; une alternance à 1,25) : environ 15 Mo d'images de montures, gardées pour tous
les espaces visités. Correction : les afficheurs d'un espace masqué rendent leur image.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| MOUNT-REL | Après un changement d'espace, aucun afficheur de l'espace masqué ne garde d'image de monture ; au retour, le rendu de l'espace est identique, pixel pour pixel, à celui d'avant | O | AUTO |
| GS-05 | macOS : surcoût mémoire de l'éditeur revenu sous 1,15 fois la référence (seuil du protocole inchangé : 1,25) | O | AUTO (VM comparative) |

### C-07 (première partie) — résultats macOS après la correction mémoire (run 45, `0e18735`, deux alternances)

Barrière PASS (152 critères, seul échec AUT-02 connu) ; MOUNT-REL PASS ; AX-02 PASS (run 43). GS-02 : rapport 0,93,
**dans le seuil** ; GS-05 : **1,12** (critère « sous 1,15 » tenu) ; GS-06 : aucun dépassement reproductible. GS-01 : un
dépassement reproductible, ENG-8@100 (× 1,71), couvert par la réserve DB2-14 jusqu'à R2-E ; ENG-1@75 non concluant à
× 1,48 (ENGINEERING, hors du périmètre de R2-C : vigilance pour R2-E).

Reste de C-07 : repères critiques dans la disposition (INT-08, EC-41), captures de référence du lot, rapport de clôture.


### C-07 (seconde partie) — repères critiques dans la disposition de production (INT-08, EC-41) — critère enregistré avant mesure

INT-08 a été levé à la clôture de R2-B2 « par équivalence » (mesure du Component Lab). La mesure directe se fait ici,
dans l'éditeur réel. Règle (OD-06, `R2-DESIGN-SYSTEM-SPEC.md` §3) : un repère critique fait au moins 9 px à l'écran au
zoom de 75 %. La vue est zoomée (corps logique × 0,75 : il faut 12 px logiques) ; la barre ne l'est pas (corps logique
= corps écran : il faut 9 px).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| INT-08 | Dans l'éditeur de production, en WIDE, STANDARD et COMPACT, le corps réellement utilisé pour peindre chaque repère critique visible — barre : PANIC, PEAK (titre et valeur), état d'autonomie (clé et valeur), AUTHORIZE, DRONE ; vue : libellés d'axe X et Y du Core, WT X, WT Y, WT Z, Z · CROSS LVL, M1 à M4 — donne au moins 9 px écran au zoom de 75 %, sans troncature ni chevauchement (UI04-CLIP et LAY-GEOM inchangés). Le corps est lu sur le composant (celui que le peintre reçoit), pas recalculé par le test | O | AUTO |
| INT-08-R | Aucun repère critique n'est réduit sous le corps critique par la règle d'ajustement (libellé trop large) : corps obtenu = corps demandé | O | AUTO |

Le test publie la table mesurée (`c07/int08-<plateforme>.csv`) : repère, disposition, corps logique, zoomé ou non, px
écran à 75 %, verdict. État avant correction consigné tel que mesuré. Toute correction qui relève un corps est une
application d'OD-06 (déjà décidé), mais son rendu reste « proposé » jusqu'à validation du propriétaire sur capture macOS.

### C-07 (seconde partie) — résultats (Linux, puis macOS run 46, `3be7dbc`)

État avant correction, tel que mesuré (`c07/int08-linux-avant.csv`) : **23 mesures sur 51 sous 9 px écran à 75 %**
(8,25 px) — WT X, Y, Z en STANDARD et COMPACT (NEXUS S), Z · CROSS LVL et M1 à M4 dans les trois dispositions, libellés
d'axe du Core en COMPACT. La levée « par équivalence » d'INT-08 à la clôture de R2-B2 ne tenait donc pas en production.
Tous les repères de la barre étaient conformes (barre non zoomée : 9,5 à 17 px écran).

Correction (application d'OD-06) : ces libellés passent au corps critique de 12 px logiques (`setCritical` sur les
commandes concernées ; les peintres gardent leur corps par défaut, le Component Lab est inchangé — comparaison R1
macOS run 42 : succès).

| ID | Linux | macOS (run 46) |
|---|---|---|
| INT-08 | PASS : 51 mesures, 0 sous 9 px | PASS : 51 mesures, 0 sous 9 px (`c07/int08-macos.csv`) |
| INT-08-R | PASS : 0 repère réduit | PASS : 0 repère réduit |
| UI04-CLIP, LAY-GEOM | PASS (0 troncature, 0 chevauchement) | PASS ; marge de la ligne numérique au plus petit canvas COMPACT : **1,1 px** (16,1 px avant) |

Barrière macOS PASS (154 critères, seul échec AUT-02 connu). GC-01 run 46 (deux alternances, VM comparative) : aucun
dépassement reproductible ; GS-06 PASS ; GS-02 0,87 ; GS-05 1,09 ; ENG-8@100 et @150 non concluants (× 1,45 et × 1,71,
réserve DB2-14).

Limite déclarée : au plus petit canvas COMPACT, la ligne numérique du Core n'a plus que 1,1 px de marge sur macOS. Tout
allongement d'un libellé d'axe ou changement de police demandera de revoir cette ligne (LAY-GEOM le détectera).

Captures de référence du lot : `reference/macos/` (run 46, 10 captures, empreintes dans `SHA256SUMS`).

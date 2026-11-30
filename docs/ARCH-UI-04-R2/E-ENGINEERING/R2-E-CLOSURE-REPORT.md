# ARCH-UI-04-R2-E — ENGINEERING et Inspector — rapport de clôture

Date : 2026-11-30. Branche : `feature/arch-g4-full-development`. Statut : **LOT CLOS par le propriétaire le 2026-11-30**
(case à cocher, §3). Code arrêté à `bb44e23`. Le détail des protocoles, critères, mesures et états « avant » est dans
`README.md` (même dossier). Bilan d'étape : `R2-E-BILAN.md`.

## 1. Ce que le lot a livré

| Étape | Contenu | Preuve (macOS) |
|---|---|---|
| E-01 | État des lieux d'ENGINEERING et de l'Inspector | ENG-INV, INS-INV (run 57) |
| E-02, E-02c | Hiérarchie de l'Inspector ; bande basse en petite fenêtre, exception PERFORMANCE | INS-ORD, INS-FORM, INS-BAND, WS-I05, I07, I08, I10 (runs 57, 59) |
| E-03 | ENGINEERING en largeur ; cinq groupes, dix outils, mémoire du dernier outil | ENG-LAY, ENG-NAV, WS-E03, E07, E08 (run 60) |
| E-04 | Tous les boutons au rendu R1 ; hauteur minimale selon la largeur | COV-R1 ActionCell 4 104 / 4 104 ; ENG-VS (run 62) |
| E-05, E-09 | Listes vides de MODULATION et MIDI LEARN (aide + cadre) ; régression de vitesse corrigée | ENG-EMPTY (run 63) ; GS-01 0 dépassement reproductible, 5 alternances (run 68) |
| E-06 | Clavier de BANK LAB, courbe des routes ; Cmd / Ctrl + clic, Maj + glisser | EC31-BANK, EC31-ROUTE, SERUM-RESET, SERUM-FLAT (run 64) |
| E-07, E-07b | Afficheur AUTONOMOUS STATES : clés et titre entiers | HUD-KEYS, HUD-TITLE (runs 65, 66) |
| E-08 | Éditeur de courbe : grille (Alt), retournements, plusieurs points | SERUM-GRID, SERUM-FLIP, SERUM-MULTI (run 67) |
| E-10 | DIAGNOSTICS sans valeur initiale présentée comme réelle | DIAG-NOINV, WS-E06 (run 69) |
| E-11 | Monture R1 bornée essayée, critère non tenu, retour exact ; cadre plat définitif | Run 70 (échec mesuré), run 71 (retour) |

## 2. Exigences du lot

| Exigence | État |
|---|---|
| WS-E01, E02, E03, E07 | PASS (AUTO) |
| WS-E08 (au plus un clic de plus) | PASS ; coût réel : 2 clics dans 73 % des trajets, accepté par le propriétaire |
| WS-E04 (PRESETS : sélection et validation rapprochées) | **Non traité** (objectif) |
| WS-E05 (outils courts) | MODULATION et MIDI LEARN traités ; RANDOMIZE et VOICE / TUNING laissés par décision du propriétaire |
| WS-E06 (DIAGNOSTICS) | PASS (E-10) |
| WS-E09 (ENGINEERING lisible) | Non jugé (validation subjective du propriétaire) |
| WS-I01, I02, I05, I07, I08, I09 | PASS |
| WS-I03, I04, I06 (mode tiroir) | **Remplacés par décision du propriétaire** : bande basse, exception PERFORMANCE (E-02c). Spécification non amendée à ce jour |
| WS-I10 | PASS hors exception PERFORMANCE (décision du propriétaire) |
| COV-R1 | ActionCell 4 104 / 4 104 ; Cybernetic HUD 684 / 720, les 36 restants par exception définitive (EC-26) |

## 3. Décisions et validations du propriétaire (2026-11-30, cases à cocher)

Bande basse et exception PERFORMANCE ; bloc technique au survol ; cinq groupes et noms d'outils actuels ; boutons R1 et
cellules élargies ; listes vides (textes) puis cadre en contour seul ; clavier de BANK LAB et conventions Serum ;
fonctions Serum de l'éditeur de courbe et touches ajoutées ; libellés et titre d'AUTONOMOUS STATES ; DIAGNOSTICS ;
cadre plat définitif. Chaque validation est datée et citée dans `README.md`.

Clôture (2026-11-30, après la campagne finale du run 74.2) : question posée avec les cinq réserves nommées (Undo des
LFO ; mémoire et CROSS à surveiller ; PRESETS non retravaillé ; bande de l'Inspector ; recette physique) —
**« Oui, on clôt »**.

## 4. Erreurs de méthode déclarées pendant le lot

- E-02c : information incomplète donnée au propriétaire (exception PERFORMANCE), corrigée et soumise de nouveau.
- E-04 : critère non tenu au premier passage macOS (0,6 px), corrigé.
- **E-09 : les campagnes GC-01 des runs 57 à 67 n'ont pas été lues ; la régression de vitesse de E-05 est restée cinq
  runs sans être vue, et le bilan d'étape affirmait à tort « GC-01 non mesuré ».** Désormais lues à chaque run.
- E-10 : deux contrôles de registre en échec au premier passage local (littéral déplacé, inventaire), corrigés avant envoi.
- E-11 : commit `0849bbc` non compilable sous clang (séquence hexadécimale), corrigé dans `bb44e23`.
- Tests sur composants, pas sur clavier, souris ni lecteur d'écran réels.

## 5. État macOS à la clôture

Code arrêté à `bb44e23` (macOS : run 73, barrière PASS, 207 critères, seul échec connu AUT-02, `known_failures` non
modifié). Campagne finale à cinq alternances (run 74.2, commit de documentation `ecb9567`, même code ;
`gc01-campagne-finale-run74.2.txt`) :

| Statut | Résultat |
|---|---|
| GS-01 | NON CONCLUANT, **0 dépassement reproductible** (42 séries). Le plus haut : ENG-1@75 (CROSS) médian ×1,55, garanti ×1,04 ; ENG-1@100 ×1,45 ; ENG-8@100 ×1,33 |
| GS-06 | NON CONCLUANT, 0 dépassement reproductible |
| GS-05 (mémoire) | médian ×1,22, garanti ×1,09, extrême ×1,27 : non concluant par l'extrême (EC-44) |
| GS-02 | dans le seuil |

Le run 73 (deux alternances) classait ENG-1@75 en dépassement reproductible (×1,68) ; la campagne à cinq alternances,
qui fait foi (PERF-FINAL), ne le confirme pas. ENG-1 est passé de ×1,1 (run 56, avant R2-E) à ×1,4–1,7 depuis E-02c et
E-03 : vigilance, cause non isolée. DSP FINAL LOCK : `git diff d2d08ac -- source/` vide ; `plugin/` inchangé.

## 6. Réserves portées après la clôture

| Réf. | Réserve | Lot |
|---|---|---|
| EC-43 | Courbe Custom des LFO hors de l'historique (Undo) | Réouverture de `plugin/` |
| EC-44 | Mémoire : surcoût de l'éditeur entre ×1,19 et ×1,26 selon les runs (seuil ×1,25) | Vigilance ; mesure physique |
| EC-35 | Aucune mesure sur machine physique | Avant distribution |
| — | ENG-1 (CROSS) et ENG-8 non concluants à médian ≥ 1,4 (pas de dépassement reproductible) | Vigilance |
| — | WS-E04 (PRESETS) non traité ; WS-E09 non jugé | Sur demande |
| — | Inspector en bande : cinquième lien non affiché ; bloc technique non atteignable au clavier seul | Sur demande / recette |
| — | Défilement vertical d'ENGINEERING au zoom de 150 % (8 cas sur 80) | Sur demande |
| — | Spécification R2-WORKSPACE-SPEC §5 (WS-I03, I04, I06) à amender selon la décision E-02c | Documentation |
| — | Recette physique : Reason 14, VoiceOver, clavier et souris réels (menus du clic droit, touches des éditeurs) | Propriétaire |

Campagne finale demandée : code arrêté à `bb44e23` (aucune modification de `ui/` ni de `tests/` après ce commit),
cinq alternances, déclenchée à la main sur un commit de documentation portant la marque de campagne.

Complément (revue des réserves du 2026-11-30) : hiérarchie de l'Inspector (E-02) validée par le propriétaire (« Oui, je
valide ») ; voir `docs/RESERVES-REVIEW-2026-11-30.md`.

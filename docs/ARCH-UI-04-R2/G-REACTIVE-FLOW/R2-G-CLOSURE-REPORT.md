# ARCH-UI-04-R2-G — Reactive Signal Flow — rapport de clôture

Date : 2026-12-01. Branche : `feature/arch-g4-full-development`. Statut : **LOT CLOS par le propriétaire le 2026-12-01**
(case à cocher, §3).
Code arrêté à `04b5123` (aucune modification de `ui/` ni de `tests/` depuis). Le détail des protocoles, critères, mesures
et décisions est dans `README.md` (même dossier). Lot ouvert le 2026-12-01 après la clôture de R2-F ; OD-07 tranchée par
le propriétaire à l'ouverture : modes OFF et REACTIVE, REACTIVE au premier lancement, préférence de l'ordinateur hors
preset.

## 1. Ce que le lot a livré

| Étape | Contenu | Preuve (macOS) |
|---|---|---|
| G-01 | État des lieux mesuré de la réactivité : 17 contextes × 3 états (jeu, repos, éditeur masqué), zones redessinées et leur coût | RG-INV (run 90) |
| G-02 | Maquettes du flux réactif (prototype `ui/r2/R2Flow`) : 6 états × 3 largeurs, montages de la page PROCESS ; périmètre du mode OFF ; PT-04 (coût de la réactivité) ; validées | RG-MOCK, RG-COST (run 91) |
| G-03a | Préférence REACTIVE / OFF de l'ordinateur, interrupteur dans ENGINEERING › DIAGNOSTICS ; mode OFF (flux, réseaux, repères Effective arrêtés ; crêtes, oscilloscope, spectre, états et DIAGNOSTICS vivants) ; éditeur masqué : plus aucune animation (TEL-04) ; repos | RG-PREF, RG-OFF, RG-HIDE, RG-REST (run 92) |
| G-03b | SIGNAL FLOW réactif de production dans SOUND DESIGN › PROCESS (ordre réel du moteur, activité publiée, états, point de prélèvement) : structure gardée en image, seules les zones d'activité redessinées ; validé sur captures | RG-FLOW, RG-COST-P (runs 93, 94) |
| G-03c | Réserve ENG-2 de R2-F : vue NEURAL gardée en image. **En échec sous macOS** (gain 13 à 19 % au lieu de 25 %, mémoire ×1,73) ; **retirée** sur décision du propriétaire | RG-ENG2 ÉCHEC (run 95) ; retrait vérifié (run 96.2) |
| G-04 | Recette TEL-01 à TEL-09 et CD-04 ; AddressSanitizer d'un seul tenant ; campagne GC-01 finale ; revue des réserves | Run 96.2, run 97 (campagne), AddressSanitizer (Linux) |

## 2. Exigences du lot (recette de G-04)

| ID | Preuve | Verdict |
|---|---|---|
| TEL-01 Données A ou B seulement | TEL-INV (77 lectures inventoriées, hors A / B : 0) ; RG-MOCK, RG-FLOW (provenance de chaque élément) | **PASS** |
| TEL-02 ESTIMATE pour les dérivations approximatives | Aucune donnée B approximative ; TEL-CD : ESTIMATE 0 | **Sans objet, constaté** |
| TEL-03 Aucune donnée C ou D | TEL-INV (accès C / D dans `ui/` : 0) ; TEL-CD ; `source/` inchangé | **PASS** |
| TEL-04 Cadences distinctes ; rien n'anime un éditeur masqué | RG-HIDE (17 / 17 contextes), RG-REST, RG-FLOW (c) | **PASS** |
| TEL-05 STOP, SUSPENDED et silence distincts | TEL-STATES (8 / 8), RG-MOCK (états 4 à 6), RG-FLOW (b) ; planches validées | **PASS** |
| TEL-06 Point de prélèvement indiqué | TEL-SRC ; ligne SRC du flux | **PASS** |
| TEL-07 Rien d'ajouté sur le thread audio | `source/` et `plugin/` inchangés ; RealtimeSanitizer d'ARCH-G4 vert | **PASS** |
| TEL-08 Coût de la réactivité mesuré | RG-COST ; RG-COST-P : 0,20 à 0,32 ms par rafraîchissement du flux sous macOS (seuil 2 ms) | **PASS** (mesure physique en R2-H) |
| TEL-09 Modes OFF / REACTIVE | RG-PREF, RG-OFF, RG-FLOW (b, c) ; validation du propriétaire | **PASS** |
| CD-04 STATIC PREVIEW et ESTIMATE | TEL-CD | **PASS** |

Audit : `git diff d2d08ac -- source/` vide ; `plugin/` inchangé (DSP FINAL LOCK) ; `known_failures` non modifié ;
aucune bibliothèque, aucun SDK, aucune licence ajoutés.

## 3. Décisions et validations du propriétaire (cases à cocher)

2026-12-01 : OD-07 (modes OFF et REACTIVE, REACTIVE au premier lancement, préférence de l'ordinateur hors preset) ;
G-02 : forme du flux validée, périmètre du mode OFF « flux, réseaux et repères Effective », interrupteur dans
« ENGINEERING › DIAGNOSTICS » ; G-03 : SIGNAL FLOW de production, mode OFF et interrupteur validés sur les captures du
run 94 ; réserve ENG-2 : « Le corriger dans R2-G », puis, après l'échec de G-03c, « Garder ENG-2 en réserve ». Chaque
décision est datée et citée dans `README.md`.

Clôture (2026-12-01, après la campagne finale du run 97 et la suite AddressSanitizer d'un seul tenant) : question posée
avec les réserves nommées (page MODULATION plus lente, gardée en réserve ; 2 ms par image du réseau ; mémoire de
l'éditeur ×1,27 pour un repère de ×1,25 ; redimensionnement en 1080 × 700 ; page DIAGNOSTICS ; aucune mesure sur
machine réelle) — **« Oui, on clôt »**.

## 4. Erreurs de méthode et écarts déclarés pendant le lot

- G-02 : huit écarts au tableau du protocole (AMP, CROSS, fondus, paramètre principal d'un étage, ordre des étages,
  couches d'activité, deux montages, durée de construction relevée) décidés en écrivant le peintre mais **non enregistrés
  à part avant le premier passage** ; critères inchangés.
- G-03a : première définition de « masqué » trop large (`isShowing()` seul : 15 critères en échec sur les éditeurs de
  test sans fenêtre), corrigée avant tout commit ; instrument de RG-HIDE et capture de RG-REST mis au point ;
  dénominateurs de couverture republiés.
- G-03a : **commit poussé alors que la CI du commit précédent tournait encore** (règle non respectée ; aucune preuve
  touchée).
- G-03b : sonde de disposition `soundColumnsTop()` restée à 64 px (SD-LAY) ; audit CD-07 resserré à la seule lecture du
  niveau d'enveloppe AMP (T-06, classe A) dans `FlowReader.cpp`, justifié.
- G-03c : clause « coût d'une image de la vue » ambiguë, précisée avant mesure ; première version de l'image non identique
  au pixel près (le moteur logiciel de JUCE n'est pas invariant par translation entière), corrigée avant le run de
  verdict ; **RG-ENG2 en échec sous macOS et régression mémoire GS-05 ×1,73** : correction retirée sur décision du
  propriétaire, test retiré de la barrière avec elle (verdict du run 95 conservé).
- Infrastructure : pluginval non téléchargé sur `304cf75` ; run 96 annulé faute de machine macOS en 15 minutes, relancé.

## 5. État à la clôture

Code arrêté à `04b5123`.

- **Linux** : barrière PASS, 259 critères, seul AUT-02 (connu).
- **macOS (run 96.2)** : barrière PASS, 259 critères, seul AUT-02 ; ARCH-G4 (compilation, tests, paquets, pluginval,
  RealtimeSanitizer) et R2-B1 verts.
- **AddressSanitizer (Linux), d'un seul tenant** : 259 critères, barrière PASS, **0 erreur mémoire** (options de R2-F).
- **Campagne GC-01 finale** (cinq alternances, run 97, déclenchée à la main sur le commit de documentation `5d5e7e5`,
  même code ; `GC01/macos/run97-5d5e7e5/gc01-campagne.txt`) : **aucun dépassement reproductible** ; barrière du run PASS
  (259 critères). Elle fait foi.

| Seuil | Résultat |
|---|---|
| GS-01 | NON CONCLUANT, 0 dépassement reproductible (42 séries : 18 non concluantes, 24 dans le seuil). ENG-2 (réserve) ×1,32 à ×1,84, garanti ×0,97 à ×1,21 ; ENG-8 (DB2-14) ×1,41 à ×1,63, garanti ×1,14 à ×1,26 |
| GS-06 | NON CONCLUANT, 0 dépassement reproductible ; 1080 × 700 ×1,35, garanti ×0,76 |
| GS-05 (mémoire, information) | médian ×1,27, garanti ×1,19, extrême ×1,36 : non concluant pour la campagne ; la médiane seule dépasse le seuil d'information ×1,25 |
| GS-02 (information) | ×1,09 |

## 6. Réserves portées après la clôture

| Réf. | Réserve | Suite |
|---|---|---|
| ENG-2 | Rendu complet de l'onglet MODULATION jusqu'à ×1,84 la référence (médian), sans dépassement reproductible ; correction par image essayée et retirée (G-03c) ; acceptée par le propriétaire | Mesure physique (R2-H) |
| NN-25 | 2 ms par image non tenues sur la machine virtuelle (liaisons animées) | Lecture sur le Mac du propriétaire (DIAGNOSTICS, « Network view ») |
| EC-44 / GS-05 | Mémoire de l'éditeur ×1,22 à ×1,27 selon les runs (image de la structure du SIGNAL FLOW : contribution probable, non mesurée à part) | Vigilance ; mesure physique |
| GS-06 | Redimensionnement à 1080 × 700 : ×1,35, sans dépassement reproductible | Vigilance ; mesure physique |
| DB2-14 | ENG-8 (DIAGNOSTICS) ×1,41 à ×1,63 ; l'interrupteur REACTIVE / OFF y a été ajouté | Vigilance |
| NN-10 (matrice) | Destination nouvelle en fin de son groupe | Acceptée (2026-12-01) |
| TEL-08 (PHYS), EC-35 | Aucune mesure sur machine physique | Recette physique de R2-H ; avant distribution |

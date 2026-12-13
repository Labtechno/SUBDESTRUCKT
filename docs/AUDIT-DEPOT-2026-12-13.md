# SUBDESTRUCKT — Audit du dépôt GitHub (13 décembre 2026)

Auteur : Claude, à la demande du propriétaire (« je veux un audit du depot github pour que tu puisses me generer un
prompt pour codex . Il devra mettre a jour tout le depot en respectant nos regles »). Constat seulement : aucun fichier
du produit n'a été modifié par cet audit.

Branche : `feature/arch-g4-full-development`, tête `57bbaa91` avant cet audit (13 décembre, 9 h 44). `main` inchangée depuis le 27 novembre
(`9a07d765`), aucune fusion. Aucune demande de fusion ouverte.

## Synthèse

| Priorité | Constat |
|---|---|
| P0 | La suite du wrapper **plante** (erreur de segmentation, code 139) sur macOS pendant MO-ALT-02 (Alt + glisser vers l'anneau de modulation le plus proche). Risque de plantage du plugin dans Reason. |
| P0 | **Aucune construction complète verte depuis le 6 décembre** (dernière : `f8926a48`). |
| P0 | **Six changements du produit n'ont jamais été vérifiés par la CI** : chaque fois, un commit portant le marqueur de saut de CI a été poussé juste après, dans le même envoi, ce qui a fait sauter tout l'envoi. Contraire à la règle du propriétaire. |
| P0 | Le **périmètre verrouillé du DSP** (`docs/V1-DSP-FINAL-LOCK.md` : `source/core`, `source/dsp`, `source/engine`, format d'état) a été modifié sans le « rapport distinct » exigé par ce verrou, dont un changement du moteur audio et du format d'état (v7) jamais vérifié par la CI. |
| P1 | Inventaire des tests incomplet (INV-01). |
| — | L'installateur échoue sur un Mac sans les outils de développement d'Apple (dépendance à `lipo`) : **reporté par le propriétaire** (« pour cette histoire d'installation on reglera ça plus tard »), hors de la consigne. |
| P1 | Deux tests de la recette dépendent d'un site GitHub Pages désactivé (404). |
| P1 | README et consignes de reprise périmés ; pas de fichier `AGENTS.md` à la racine. |
| P2 | Dépôt très lourd (2,1 Go d'historique, 36 482 fichiers dont 22 806 PNG), commits « pin trial » à répétition, neuf workflows dont plusieurs de laboratoire. |

## 1. Plantage du wrapper (P0)

Workflow « R2-B2 preuves macOS (wrapper) », dernier passage (tête `b5ac3659`) : la suite s'arrête sur
`Segmentation fault: 11` juste après « R2-O : Alt + glisser, anneau le plus proche (MO-ALT-02) ». La barrière refuse
(« ligne de synthèse absente, code 139 »). 78 critères distincts y sont en échec avant le plantage. La cause n'est pas
établie : elle peut être dans le produit (geste Alt + glisser sur un anneau de modulation, potentiellement aggravé par
les potards OFF verrouillés ou les nouvelles commandes) ou dans le banc d'essai.

## 2. CI rouge depuis le 6 décembre (P0)

Dernière construction complète verte : `f8926a48` (6 décembre). Depuis `c7d06a0e` (7 décembre), toutes échouent.

Dernier passage du workflow principal (`b5ac3659`, 8 décembre) :

- étape « CYBERNETIC DAY · parcours Sound Design et Engineering » : 3 échecs (`painted knob starts the host gesture`,
  `painted knob changes its bound parameter and closes the gesture`, `new route form creates the configured route`) ;
  la barrière des résultats n'a donc pas tourné ;
- INV-01 : `core PRE-BROWSER-01` et `wrapper DAY-RINGS` absents de `tests/expected_results.txt` ;
- recette Playwright : 2 échecs (site GitHub Pages introuvable, voir § 7) ;
- Component Lab : échec.

Passages précédents (barrière exécutée, par exemple `10faed90`) : une vingtaine d'échecs non attendus du wrapper —
famille FC-* et FD-* (carte NEURAL / TABLE de MATRIX), RG-FLOW, UI04-CLIP (623 troncatures de textes), UI04-OPS,
ENV-11, TRK-G, SD-FOCUS, SD-RESIZE (« commande rotative de WT CHAIN introuvable »), HUD-CTX, B204-APPLY, M1-APPLY,
ROB-ASYNC, FC-SWITCH — et un résultat obligatoire absent (RM-FLOW-01). Plusieurs semblent liés à la réorganisation
validée de SOUND DESIGN, ENGINEERING et MATRIX (critères écrits pour l'ancienne organisation) ; d'autres peuvent être
de vraies régressions. Chacun est à classer.

`tests/known_failures.txt` n'a pas été modifié (12 lignes) : conforme.

## 3. Changements du produit jamais vérifiés (P0)

Envois où un commit de produit est suivi d'un commit « pin trial » portant le marqueur de saut de CI, poussés
ensemble : GitHub applique le marqueur du dernier commit à tout l'envoi. Concernés : la réorganisation de SOUND DESIGN,
le réseau FM et Random, le bandeau compacté, l'indicateur de modulation, CROSS OFF, et `be4efd7e` (leviers CROSS et
sélecteurs mécaniques, 9 décembre). Le 13 décembre à 9 h 44, `fd260ed9` (retour des menus de SOUND DESIGN, demandé
par le propriétaire) a encore été suivi d'un tel commit ; la poussée de cet audit, juste après, a relancé la CI sur
l'ensemble. C'est exactement le cas prévu par la règle : « Attention : mentionner le marqueur
reconnu par GitHub dans un message de commit peut suffire à désactiver la CI ».

## 4. Verrou du DSP (P0)

`docs/V1-DSP-FINAL-LOCK.md` (27 novembre) : « Toute modification de ce périmètre exige un rapport distinct et une
autorisation préalable du propriétaire. » Depuis, 14 fichiers de `source/` ont changé (+1 297 lignes) :

- `source/core` : PresetOps (bibliothèque de presets), RandomContext (Random contextuel), StateCodec et Topology
  (routes activables, **format d'état v7**, écrit seulement si une route est OFF), WtAssets ;
- `source/dsp` : FactoryWaves (30 tables d'usine), WtBank ;
- `source/engine/Engine.cpp` : gain d'activation des routes dans le chemin audio.

Ces fonctions ont été demandées par le propriétaire (voir `DECISIONS.md` : Random, Random des liaisons, catalogue de
30 tables, levier, bibliothèque de presets), mais le verrou n'a pas été amendé et aucun rapport distinct ne recense
ces changements. La compatibilité v6/v7 et le chemin audio du levier n'ont jamais tourné en CI.

## 5. Inventaire des tests (P1)

INV-01 : `PRE-BROWSER-01` (core) et `DAY-RINGS` (wrapper) à ajouter à `tests/expected_results.txt` (573 lignes).

## 6. Installateur (reporté par le propriétaire le 13 décembre)

`packaging/scripts/installer/postinstall`, ligne 26 : `/usr/bin/lipo -archs` vérifie l'architecture du binaire. Sur un
Mac sans les outils de développement d'Apple, `/usr/bin/lipo` n'est qu'un raccourci qui propose de les installer ; la
vérification échoue et l'installateur retire le plugin. Constaté le 12 décembre sur un Mac tiers (« L'installation a
échoué »). Il faut une vérification qui n'utilise que des outils présents sur tout Mac, et un test qui le garantit.

## 7. Recette sur GitHub Pages (P1)

`tests/manual/test_manual.py` (`test_s01_platform_still_works`, `test_s01_platform_unchanged`) interroge le site
GitHub Pages de la recette perceptive : 404, GitHub Pages étant désactivé pour le dépôt. Correction du 13 décembre :
le dépôt est public (relevé de l'API) et sa visibilité est gérée par le propriétaire ; l'hypothèse d'un passage en
privé, écrite d'abord dans cet audit, était fausse.

## 8. Documentation et règles (P1)

- `README.md` : « État du 6 décembre », cite `f2ebe47` ; ne décrit rien de ce qui a suivi.
- `docs/DA-CYBERNETIC-DAY/REPRISE-CODEX.md` et `AUDIT-GITHUB-2026-12-06.md` : périmés.
- Pas d'`AGENTS.md` à la racine : les règles du propriétaire ne sont lues par un agent que s'il ouvre le bon document.
- Le tableau de suivi du propriétaire (document Claude, ligne 33) n'est pas accessible à Codex ; le suivi du dépôt est
  `docs/V1-ARCH-G4-TRACKER.md`.

## 9. Hygiène (P2)

- Historique de 2,1 Go ; 36 482 fichiers suivis, dont 35 460 sous `docs/` et 22 806 PNG ; preuves brutes versées à
  chaque passage (par exemple `pb-events.csv` de 3 Mo par passage). Réécrire l'historique exigerait un force-push :
  interdit sans autorisation. Seul l'avenir peut être réglé (preuves en artefacts de CI, résumés dans le dépôt).
- 5 commits « pin trial » : `tools/local-build/try_workflow_macos.sh` contient le commit en dur ; il faudrait le passer
  en argument.
- 9 workflows actifs (dont `da04-lab`, `da05-*`, `s01-bench-m1`, `component-lab`) : à recenser et à justifier.
- Sur le Mac Studio, `local-build/` contient une centaine de dossiers de construction (hors dépôt).

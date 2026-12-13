# ARCH-UI-04-R2-B2 — index des campagnes de preuves (CE-B2-12)

Date : 2026-11-28. Chaque campagne est identifiée par son workflow, son run (numéro et identifiant), le SHA réellement
testé, sa plateforme, sa date et son résultat. Les liens mènent aux journaux GitHub (conservés selon la politique de
GitHub ; non téléchargeables sans authentification depuis le poste de travail).

## 1. Conventions

- Un dossier par campagne : `run<N>-<SHA>/` (CI), `run<N>.<tentative>-<SHA>/` pour une relance, `local-<AAAAMMJJ>-<SHA>/`
  (campagne locale Windows).
- Fiche `campaign.txt` dans chaque dossier versé par la CI, à partir des runs qui suivent le commit d'introduction de
  cette règle : workflow, run, SHA testé, plateforme, configuration, version du banc, références, dates, résultat.
- Les workflows refusent de réécrire un dossier existant (échec explicite) ; aucun conflit de versement n'est résolu en
  faveur du run courant.
- Un commit automatique de preuves est postérieur au SHA testé : seuls des fichiers de `docs/` changent entre les deux
  (vérifié pour chaque commit `[skip ci]` du robot : il n'écrit que sous `docs/`).
- Depuis le 13 décembre 2026 (décision du propriétaire, phase 6 de la remise en ordre : « Résumés seuls + ménage
  (Recommandé) »), le workflow R2-B2 ne verse plus que les résumés texte (`.txt`) dans `PB/runs/macos/` et `GC01/macos/`.
  Images, tableaux, captures de production et journaux bruts restent 30 jours dans l'artefact du passage
  (`r2b2-evidence-macos-<N>`). Les images et tableaux des passages qu'aucun document ne cite ont été retirés de la version
  courante ; ils restent dans l'historique : `git checkout f5bbdbc8 -- <dossier du passage>` les restaure. Les passages
  cités et le référentiel de bruit `GC01/macos/run5-0d576ed` sont gardés en entier : liste dans
  [REMISE-EN-ORDRE-PHASE-6-PREUVES-GARDEES.csv](../../REMISE-EN-ORDRE-PHASE-6-PREUVES-GARDEES.csv).

## 2. CI de production (`arch-g4.yml`, macOS 15, build, tests, paquets)

| Run | Identifiant | SHA testé | Début (UTC) | Résultat | Note |
|---|---|---|---|---|---|
| 62 | [46162937319](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46162937319) | `0d576ed` | 2026-11-28 16:01 | succès |  |
| 63 | [46163567136](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46163567136) | `25702f5` | 2026-11-28 16:08 | succès |  |
| 64 | [46165640987](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46165640987) | `42a605e` | 2026-11-28 16:31 | succès |  |
| 65 | [46171526196](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46171526196) | `f22bf8c` | 2026-11-28 17:38 | succès |  |
| 66 | [46174346938](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46174346938) | `28024df` | 2026-11-28 18:09 | succès |  |
| 67 | [46175338277](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46175338277) | `dce72ab` | 2026-11-28 18:20 | annulé | Annulé par le push suivant ; code de dce72ab couvert par le run 68 (435e6d5) |
| 68 | [46175476975](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46175476975) | `435e6d5` | 2026-11-28 18:22 | succès |  |
| 69 | [46176312557](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46176312557) | `03ae5fd` | 2026-11-28 18:31 | succès |  |
| 70 | [46177643396](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46177643396) | `1b77a3e` | 2026-11-28 18:46 | annulé | Annulé par le push suivant ; code de 1b77a3e couvert par le run 71 (2717e32) |
| 71 | [46178014090](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46178014090) | `2717e32` | 2026-11-28 18:50 | succès | **État final B2-03** |

## 3. Preuves macOS (`r2b2-evidence.yml` : wrapper, barrière, GC-01, captures de production)

| Run | Identifiant | SHA testé | Début (UTC) | Résultat | Objet | Dossiers |
|---|---|---|---|---|---|---|
| 1 | [46150615659](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46150615659) | `b1502c8` | 2026-11-28 13:38 | succès | B2-01 : reproductions PB historiques → `PB/macos/` (publiées par 43ed70e) | `PB/macos/` |
| 2 | [46151969650](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46151969650) | `ad180b9` | 2026-11-28 13:54 | succès | Ligne de base GC-01, banc v1 | `GC01/macos/run2-ad180b9/` |
| 3 | [46153201188](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46153201188) | `44fc225` | 2026-11-28 14:09 | succès | Ligne de base GC-01, banc v2 | `GC01/macos/run3-44fc225/` |
| 4 | [46154028253](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46154028253) | `0517426` | 2026-11-28 14:19 | succès | **Référence GC-01 figée** (banc v3, `0517426`) | `GC01/macos/run4-0517426/` |
| 5 | [46162937359](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46162937359) | `0d576ed` | 2026-11-28 16:01 | succès | **Contrôle A/A** (module ui/r2 sans changement de rendu) : plancher de bruit | `GC01/macos/run5-0d576ed/` |
| 6 | [46163567128](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46163567128) | `25702f5` | 2026-11-28 16:08 | échec | **Invalidée** : versement en échec, aucun résultat publié | — |
| 7 | [46165641018](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46165641018) | `42a605e` | 2026-11-28 16:31 | succès | Fondation B2-02 | `GC01/macos/run7-42a605e/`, `CAPTURES/macos/run7-42a605e/` |
| 8 | [46171526277](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46171526277) | `f22bf8c` | 2026-11-28 17:38 | succès | NEXUS (B2-03.1) | `GC01/macos/run8-f22bf8c/`, `CAPTURES/macos/run8-f22bf8c/`, `PB/b2-03-1/macos/` |
| 9 | [46174346954](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46174346954) | `28024df` | 2026-11-28 18:09 | succès | PLASMA (B2-03.2) | `PB/runs/macos/run9-28024df/`, `GC01/macos/run9-28024df/`, `CAPTURES/macos/run9-28024df/` |
| 10 | [46175338280](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46175338280) | `dce72ab` | 2026-11-28 18:20 | succès | NEURAL CELL (B2-03.3) | `PB/runs/macos/run10-dce72ab/`, `GC01/macos/run10-dce72ab/`, `CAPTURES/macos/run10-dce72ab/` |
| 11 | [46176312555](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46176312555) | `03ae5fd` | 2026-11-28 18:31 | succès | SYNAPTIC (B2-03.4, code de 82c92b8 + commentaire d'en-tête) | `PB/runs/macos/run11-03ae5fd/`, `GC01/macos/run11-03ae5fd/`, `CAPTURES/macos/run11-03ae5fd/` |
| 12 | [46177643464](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46177643464) | `1b77a3e` | 2026-11-28 18:46 | succès | HUD (B2-03.5) | `PB/runs/macos/run12-1b77a3e/`, `GC01/macos/run12-1b77a3e/`, `CAPTURES/macos/run12-1b77a3e/` |
| 13 | [46178014139](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46178014139) | `2717e32` | 2026-11-28 18:50 | succès | PANIC (B2-03.6), **état final B2-03** | `PB/runs/macos/run13-2717e32/`, `GC01/macos/run13-2717e32/`, `CAPTURES/macos/run13-2717e32/` |

`PB/macos/` (reproductions historiques B2-01, run 1, `b1502c8`) a été réécrit par erreur par les runs 2 à 8 (versions
conservées dans l'historique git : f2bb83e, d97e633, 0ddff52, 3e335b2, 9e3564e, 199edde), puis restauré à l'état du run 1
par 28024df. Depuis le run 9, chaque run écrit dans `PB/runs/macos/run<N>-<SHA>/`.

## 4. Component Lab macOS (`component-lab.yml` : étape 1 et VIS-01)

| Run | Identifiant | SHA testé | Début (UTC) | Résultat | Note |
|---|---|---|---|---|---|
| 1 | [46137485084](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46137485084) | `a8a172b` | 2026-11-28 10:56 | succès |  |
| 2 | [46137847705](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46137847705) | `ab06b8c` | 2026-11-28 11:01 | succès |  |
| 3 | [46138338083](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46138338083) | `1530687` | 2026-11-28 11:07 | succès |  |
| 4 | [46144007733](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46144007733) | `e896dba` | 2026-11-28 12:18 | succès |  |
| 5 | [46144906132](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46144906132) | `7cbfa43` | 2026-11-28 12:29 | succès |  |
| 6 | [46162937329](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46162937329) | `0d576ed` | 2026-11-28 16:01 | succès |  |
| 7 | [46163567120](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46163567120) | `25702f5` | 2026-11-28 16:08 | succès |  |
| 8 | [46171526274](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46171526274) | `f22bf8c` | 2026-11-28 17:38 | échec | **Invalidée** : étape VIS-01 interrompue avant versement (shell -e), aucun résultat publié |
| 9 | [46174346986](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46174346986) | `28024df` | 2026-11-28 18:09 | échec | VIS-01 : un cas DIFFÉRENTE (lfo1.rate), antérieur à la règle des données non équivalentes (435e6d5) |
| 10 | [46175338378](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46175338378) | `dce72ab` | 2026-11-28 18:20 | échec | Idem run 9 |
| 11 | [46175476956](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46175476956) | `435e6d5` | 2026-11-28 18:22 | échec | **Invalidée** : versement en échec (conflit), aucun résultat publié |
| 12 | [46176312577](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46176312577) | `03ae5fd` | 2026-11-28 18:31 | succès | VIS-01 : 69 cas, 0 DIFFÉRENTE |
| 13 | [46177643387](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46177643387) | `1b77a3e` | 2026-11-28 18:46 | succès | VIS-01 : 69 cas, 0 DIFFÉRENTE |
| 14 | [46178014258](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/46178014258) | `2717e32` | 2026-11-28 18:50 | succès | VIS-01 : 72 cas, 0 DIFFÉRENTE ; **état final B2-03** |

Étape 1 : jusqu'au run 14, les résultats étaient versés à la racine de `VIS/lab/macos/` et réécrits à chaque run. Les
versions successives restent dans l'historique git (runs 6, 7, 9, 10, 12, 13, 14 : 1922986, 51a605c, c3d43a2, 009ca8f,
8ed3782, 7d639bb, f5fc696). La racine contient celles du run 14. VIS-01 : la racine de `VIS/b2-03/macos/` contient le
run 10 (009ca8f ; run 9 : c3d43a2) ; depuis le run 12, un dossier par run.

## 5. Campagnes locales Windows (poste de développement, Direct2D ; rendu logiciel JUCE pour les mesures de temps)

| Jalon | Commit qui les publie (= code testé) | Dossiers |
|---|---|---|
| NEXUS | f22bf8c | `PB/b2-03-1/windows/`, `CAPTURES/windows/b2-03-1-nexus/`, `VIS/b2-03/windows/` (version de f22bf8c) |
| PLASMA | 28024df | `PB/b2-03-2/windows/`, `CAPTURES/windows/b2-03-2-plasma/`, `VIS/b2-03/windows/` (version de 28024df) |
| NEURAL CELL | dce72ab, 435e6d5 | `PB/b2-03-3/windows/`, `CAPTURES/windows/b2-03-3-neural-cell/`, `VIS/b2-03/windows/` (versions de dce72ab et 435e6d5) |
| SYNAPTIC | 82c92b8 | `PB/b2-03-4/windows/`, `CAPTURES/windows/b2-03-4-synaptic/`, `VIS/b2-03/windows/` (version de 82c92b8) |
| HUD | 1b77a3e | `PB/b2-03-5/windows/`, `CAPTURES/windows/b2-03-5-hud/` |
| PANIC | 2717e32 | `PB/b2-03-6/windows/`, `CAPTURES/windows/b2-03-6-panic/`, `VIS/b2-03/windows/` (version de 2717e32) |

Ces campagnes ont été exécutées sur l'arbre de travail commité ensuite tel quel : le code testé est celui du commit qui
les publie. La racine de `VIS/b2-03/windows/` a été réécrite à chaque jalon (versions dans l'historique git) ; les
campagnes suivantes utilisent `local-<AAAAMMJJ>-<SHA>/`.

## 6. Attribution des preuves par famille (SHA réellement testés)

| Famille | Jalon | Production (arch-g4) | Preuves macOS | Lab macOS (VIS-01) | Windows |
|---|---|---|---|---|---|
| NEXUS | f22bf8c | 65 | 8 | 8 invalidé ; couvert par 12 à 14 | f22bf8c |
| PLASMA | 28024df | 66 | 9 | 9 (avant la règle des données non équivalentes) ; couvert par 12 à 14 | 28024df |
| NEURAL CELL | dce72ab | 67 annulé → 68 (435e6d5) | 10 | 10 ; 11 invalidé ; couvert par 12 à 14 | dce72ab, 435e6d5 |
| SYNAPTIC | 82c92b8 | 69 (03ae5fd) | 11 (03ae5fd) | 12 (03ae5fd) | 82c92b8 |
| HUD | 1b77a3e | 70 annulé → 71 (2717e32) | 12 | 13 | 1b77a3e |
| PANIC | 2717e32 | 71 | 13 | 14 | 2717e32 |

82c92b8 n'a déclenché aucune CI (poussé sous un commit `[skip ci]`) : ses preuves macOS portent sur 03ae5fd, qui ne
diffère que par un commentaire d'en-tête de `ui/Components.h` (`git diff 82c92b8 03ae5fd -- . ':!docs'`).

## 7. Campagnes invalidées ou incomplètes (conservées)

| Campagne | Motif | Ce qui subsiste |
|---|---|---|
| Preuves macOS run 6 (25702f5) | Versement en échec | Journal GitHub du run |
| Lab macOS run 8 (f22bf8c) | VIS-01 interrompu avant versement | Journal GitHub du run |
| Lab macOS run 11 (435e6d5) | Versement en échec (conflit) | Journal GitHub du run |
| Lab macOS runs 9 et 10 | Verdict VIS-01 en échec (un cas DIFFÉRENTE avant la règle des données non équivalentes) | Résultats versés (c3d43a2, 009ca8f) |
| Production 67 et 70 | Annulés par le push suivant | Code couvert par les runs 68 et 71 |
| `PB/macos/` runs 2 à 8 | Réécriture par erreur des reproductions B2-01 | Historique git ; restauration 28024df |

## 8. Campagnes postérieures à l'index initial (2026-11-28)

| Workflow | Run | SHA testé | Résultat | Dossiers | Note |
|---|---|---|---|---|---|
| Production | 72 | `4fcde66` | succès | — | Code de production de `2717e32` |
| Production | 73, 74 | `11c4a0a`, `b5552a5` | succès, succès | — | `b5552a5` : repeint conditionnel des panneaux HUD (code final) |
| Component Lab | 15 | `4fcde66` | succès | `VIS/lab/macos/run15-4fcde66/`, `VIS/b2-03/macos/run15-4fcde66/` | Premiers dossiers par run de l'étape 1 et fiches `campaign.txt` (CE-B2-12) |
| Component Lab | 16 | `11c4a0a` | succès | `VIS/lab/macos/run16-11c4a0a/`, `VIS/b2-03/macos/run16-11c4a0a/` | HUD-STRUCT macOS : 12 cas STRUCTURE IDENTIQUE ; 84 cas, 0 DIFFÉRENTE |
| Preuves macOS | 14 | `4fcde66` | barrière **REFUS** (défaut de test PB-01a, corrigé par `b5552a5`) | `PB/runs/macos/run14-4fcde66/`, `GC01/macos/run14-4fcde66/` | **Campagne ciblée CE-B2-10** (5 alternances) |
| Preuves macOS | 15, 16 | `11c4a0a`, `b5552a5` | barrière PASS, barrière PASS (HUD-CTX, HUD-REPAINT-PANELS, PB-01a) | `…/run15-11c4a0a/`, `…/run16-b5552a5/` | GC-01 en deux alternances |
| Component Lab | 17 | `b5552a5` | succès : étape 1 à 15/15 ; VIS-01 84 cas, 0 DIFFÉRENTE | `VIS/lab/macos/run17-b5552a5/`, `VIS/b2-03/macos/run17-b5552a5/` | — |
| Local Windows | — | `11c4a0a` | VIS-01 84 cas, 0 DIFFÉRENTE ; barrière PASS (99) | `VIS/b2-03/windows/local-20261128-11c4a0a/`, `PB/runs/windows/local-20261128-11c4a0a/` | — |
| Local Windows | — | `2717e32` (+ variantes de diagnostic) | diagnostic de la cause de GS-01, aucun verdict | `GC01/windows/local-20261128-2717e32/` | — |

`b5552a5` contient, outre le correctif annoncé, la préparation B2-04 et la consolidation documentaire de B2-03 (index
resté préparé lors d'une mise à jour locale) : commit non atomique, contenu entièrement voulu.


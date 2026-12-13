# Remise en ordre — phase 6, 13 décembre 2026 : hygiène du dépôt

## Décision et portée

Le propriétaire a choisi la phase 6 le 13 décembre vers 21 h 24, dans un questionnaire à cocher : « Phase 6, hygiène
(Recommandé) ». Les trois propositions ont été soumises dans un second questionnaire, réponses lues vers 21 h 35 :
« Commit en argument (Recommandé) », « Résumés seuls + ménage (Recommandé) », « DA-05 × 3 (Recommandé) ». Questions et
réponses recopiées mot pour mot dans [DECISIONS.md](DA-CYBERNETIC-DAY/DECISIONS.md).

Hors périmètre et non touchés : `source/` (verrou du DSP), `plugin/`, `tests/known_failures.txt`, la barrière,
l'installateur, la publication GitHub Pages et la visibilité du dépôt. Aucune réécriture de l'historique, aucun
force-push.

## 1. Script d'essai sur le Mac

`tools/local-build/try_workflow_macos.sh` ne contient plus de commit écrit en dur : plus de commit « pin trial » avant
un essai.

- Sans option, il compile le commit de la copie de travail (`HEAD`, le dernier récupéré par `git pull`).
- `--commit=<sha>` (7 à 40 caractères hexadécimaux) choisit un autre commit.
- Avant la compilation, il affiche le commit essayé (empreinte, titre, date). Le dossier d'essai porte ses 7 premiers
  caractères. Les modifications locales non versées ne sont jamais compilées : l'export reste exact.
- Inchangé : licence JUCE déclarée obligatoire, Mac Apple Silicon, outils requis, pluginval rigueur 10 avec empreinte
  épinglée, sauvegarde de l'installation avant l'ouverture de l'installateur, aucun binaire publié.

Vérifié sous Linux : syntaxe Bash ; refus de chaque argument invalide (licence absente ou inconnue, empreinte invalide
ou vide, option donnée deux fois, option inconnue) ; refus d'une autre plateforme que le Mac. Puis, dans un clone de
travail avec des outils macOS simulés : commit par défaut (`f5bbdbc8`) et commit choisi (`14b9ee85`), dossiers
`essai-f5bbdbc-…` et `essai-14b9ee8-…`, export complet des sources, arrêt propre au premier outil simulé en échec
(« installation non ouverte ») ; refus d'un commit absent (`0000000`) et d'un commit trop ancien (le premier du dépôt).
La compilation réelle sur le Mac reste à observer. Mode d'emploi :
[ESSAI-WORKFLOW-MAC-STUDIO.md](DA-CYBERNETIC-DAY/ESSAI-WORKFLOW-MAC-STUDIO.md).

## 2. Preuves de la CI (workflow R2-B2)

**Nouvelle règle.** Le workflow `r2b2-evidence.yml` ne verse plus que les résumés texte (`.txt`) : fiche de campagne,
machine, barrière, résultats du wrapper, verdicts GC-01. Images, tableaux, captures de production et journaux bruts
restent 30 jours dans l'artefact du passage (`r2b2-evidence-macos-<N>`). Le marqueur `[captures]` n'a plus d'effet.
Chaque fiche `campaign.txt` versée nomme cet artefact.

**Ménage.** Les images et tableaux des passages précédents sont retirés de la version courante : **22 363 fichiers
(17 070 PNG, 5 293 CSV), 5 456 Mo**. Ils restent dans l'historique ; `git checkout f5bbdbc8 -- <dossier du passage>`
les restaure. Les résumés texte et les journaux de tous les passages restent en place : aucun dossier de passage n'est
vidé. Les trois dossiers de preuves passent d'environ 5,9 Go à 0,75 Go sur le disque.

**Écart déclaré, dans le sens prudent.** En préparant le ménage, Claude a relevé que des rapports du dépôt citent
certains passages comme preuves : par exemple la « Capture macOS de la direction validée » (DA-05), les captures
acceptées du run 28 (CD-03), les 28 captures de production de HA-05 ou les campagnes GC-01 des clôtures. Retirer leurs
images aurait laissé ces liens sans contenu. Ces **60 passages cités** gardent donc leurs images et tableaux
(3 364 fichiers, 745 Mo), avec le référentiel de bruit GC-01 `run5-0d576ed`, lu par `tools/gc01_compare.py` et
`tools/gc01_campaign.py`. Liste et documents citants :
[REMISE-EN-ORDRE-PHASE-6-PREUVES-GARDEES.csv](REMISE-EN-ORDRE-PHASE-6-PREUVES-GARDEES.csv). Écart soumis au
propriétaire, qui a répondu vers 22 h 19 : « Les garder (Recommandé) ».

Contrôles : aucun test, outil ou workflow ne lit les fichiers retirés (les tests lisent seulement les inventaires
`B2-04`, `B2-05` et `B2-06`, hors ménage) ; le laboratoire Component Lab lit les captures R1 d'un autre dossier
(`B1-R1-FINAL-ARTISTIC-REFINEMENT/CAPTURES/macos`), non touché. Les fichiers `B2-*`, `VIS/` et `PB/macos` (B2-01)
ne sont pas touchés.

## 3. Workflows

Dix workflows sont inscrits sur GitHub. Les trois diagnostics DA-05 sont désactivés depuis le 13 décembre, puis Component
Lab vers 22 h 19, à la réponse du propriétaire « Le désactiver (Recommandé) » (il échouait à la compilation depuis le
8 décembre, à chaque modification de l'interface). Un clic les réactive : onglet Actions, workflow, « Enable workflow ».
Les autres restent actifs.

| Workflow | Fichier | Se lance sur | Rôle | État |
| --- | --- | --- | --- | --- |
| ARCH-G4 | `arch-g4.yml` | chaque push de la branche de développement | construction, tests, barrière, paquets (CI principale) | actif |
| R2-B2 | `r2b2-evidence.yml` | push touchant `tests/wrapper`, `tests/perf`, `tests/support`, `ui/` ou le workflow | preuves macOS du wrapper et de GC-01 | actif, résumés texte seuls |
| DA-04 | `da04-lab.yml` | push touchant les fichiers qu'il qualifie (outils DA-04, peintres céramiques, polices), ou lancement manuel | qualification JUCE sur Apple Silicon (dernier passage le 8 décembre, réussi) | actif |
| R2-B1 Component Lab | `component-lab.yml` | push touchant `lab/`, `ui/` ou le workflow | laboratoire des composants (hors production) ; échoue à la compilation depuis le 8 décembre (n° 157 à 166 ; dernier succès : n° 155, 7 décembre) | **désactivé** (à réactiver avec le travail sur l'interface) |
| ARCH-G3 | `arch-g3.yml` | push de l'ancienne branche `feature/arch-g3-vertical-slice` | CI de la tranche verticale G3 (dernier passage le 25 novembre) | actif, ne se lance plus depuis la branche de développement |
| S0.1 bench | `s01-bench-m1.yml` | branche du spike S0.1 (fichier absent de la branche de développement) | banc Apple Silicon S0.1 (dernier passage le 25 novembre) | actif, idem |
| pages-build-deployment | (GitHub) | branche `gh-pages` | publication GitHub Pages, gérée par le propriétaire | non touché |
| DA-05 analyse des captures | `da05-capture-audit.yml` | son propre fichier, ou lancement manuel | diagnostic ponctuel (1 passage, le 6 décembre) | **désactivé** |
| DA-05 attribution du rendu | `da05-diagnostic.yml` | ses propres fichiers, ou lancement manuel | diagnostic ponctuel (9 passages, le 6 décembre) | **désactivé** |
| DA-05 fidélité des zones | `da05-regions-fidelity.yml` | ses propres fichiers, ou lancement manuel | diagnostic ponctuel (3 passages, le 6 décembre) | **désactivé** |

## 4. Vérifications après envoi

Envoi de la phase 6 : commits `8446e79` (script), `d291bec` (workflow R2-B2), `27c6237` (ménage), `c296737`
(documents). Les deux passages attendus ont démarré sur le commit de tête `c296737`.

| Passage | Résultat |
| --- | --- |
| ARCH-G4 n° 430 | mêmes 19 échecs d'interface qu'aux n° 428 et 429, aucun échec nouveau ; manual-playwright, local-build-script et RealtimeSanitizer verts ; FM-INTERACTIONS, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 et MO3-MSG-01 PASS |
| R2-B2 n° 210 | **nouvelle règle vérifiée** : le commit du robot (`7ffd91f`) ne verse que 17 fichiers texte, aucune image ni aucun tableau ; `campaign.txt` nomme l'artefact `r2b2-evidence-macos-210` (74 Mo, disponible jusqu'au 12 janvier 2027). Barrière : 19 échecs non attendus, ceux d'ARCH-G4 ; MO3-MSG-01, encore en échec au n° 209, passe ; aucun échec nouveau |

Le verdict final des deux passages reste « échec », à cause des 19 échecs d'interface qui attendent les demandes du
propriétaire.

## 5. Suite

Réponse du propriétaire vers 22 h 19 : « J'attends vos demandes (Recommandé) ». Les phases de la consigne sont
terminées ; les 19 échecs d'interface attendent ses prochaines demandes, sans travail sur l'interface d'ici là.

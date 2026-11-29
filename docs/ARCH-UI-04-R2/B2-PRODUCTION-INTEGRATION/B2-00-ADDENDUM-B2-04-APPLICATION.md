# ARCH-UI-04-R2-B2 — addendum normatif : DB2-12, validation groupée B2-04, écrivain unique, clôture B2-03

Date : 2026-11-28, 21 h 49 (Paris). Décision du propriétaire : « GO pour toutes tes recommandations », en réponse à la
contre-expertise de la session de passation qui portait sur le rapport final de la session d'exécution (HEAD
`080364b`). Cet addendum complète [B2-00-ADDENDUM.md](B2-00-ADDENDUM.md),
[B2-00-ADDENDUM-B2-03.md](B2-00-ADDENDUM-B2-03.md) et [B2-00-ADDENDUM-B2-04.md](B2-00-ADDENDUM-B2-04.md), qui restent
normatifs. Il prime sur eux pour les points qu'il traite.

## 1. Écrivain unique de la branche

| Élément | Décision |
|---|---|
| Écrivain | La session de passation (Claude, `session_01Dk2Ah7c4kysGHC4KkBRwAx`) devient l'**unique écrivain** de `feature/arch-g4-full-development` |
| Session d'exécution | `session_01Dk2Ah6ujrgocohFTVpZb2S` cesse d'écrire. Son dernier commit est `080364b`, dépôt propre (HEAD local = distant, déclaré par elle). Elle est fermée par le propriétaire |
| Règle | « Un agent, une branche » ([`PROJECT-GOVERNANCE.md`](../../PROJECT-GOVERNANCE.md) §1). Avant chaque écriture, l'écrivain vérifie le HEAD distant et les workflows en cours |

## 2. DB2-12 : option A, réserve acceptée avec quatre clauses

GS-01 reste **ÉCHEC** sur les vues concernées. C'est un risque accepté, jamais un PASS (CE-B2-10). INT-12 passe à
« réserve acceptée ». CL-08 est satisfait par l'arbitrage, car le dépassement est arbitré.

| Clause | Contenu |
|---|---|
| **A-1 Portée** | Exception limitée à ENG-0 FM NETWORK, ENG-3 BANK LAB et ENG-8 DIAGNOSTICS, pour le seul rendu complet à froid (GP-01). Toutes les autres vues restent soumises à GS-01, y compris ENG-1, ENG-5 et PERF-0, proches du seuil et non concluantes. Un nouveau dépassement reproductible ailleurs ouvre un nouvel écart et un nouvel arbitrage |
| **A-2 Borne absolue** (enregistrée avant mesure) | **GS-01-ABS** : sur M3 physique (DB2-01), rendu complet de ENG-0, ENG-3 et ENG-8 à 75, 100 et 150 %, même méthode que GP-01 (banc v3, échelle 2), médiane **≤ 33 ms**, soit deux images à 60 Hz. Mesure en B2-07. Un dépassement n'est pas couvert par la réserve : nouvel arbitrage |
| **A-3 Sortie** | Le mandat de R2-E inclut de borner la surface des montures HUD des panneaux ENGINEERING (gabarits HUD), ou d'obtenir GS-01 PASS sur ces trois vues par un autre moyen compatible avec le Design System gelé. Critère de clôture de la réserve : **GS-01 PASS sur ENG-0, ENG-3 et ENG-8**. Si R2-E se clôt sans l'atteindre, nouvel arbitrage obligatoire : la réserve ne se prolonge pas implicitement |
| **A-4 Condition mémoire** | Le surcoût mémoire de l'éditeur a augmenté de 18 à 20 Mo depuis le jalon HUD (`1b77a3e`). GS-05 est entre ×1,22 et ×1,245 pour une limite de ×1,25 ; le cas extrême des campagnes est à ×1,26–1,28. L'origine de cette hausse est mesurée sur macOS. **Si elle est attribuée aux grandes montures, DB2-12 bascule sur l'option B** (rendu 0.4.1 de ces trois panneaux jusqu'à R2-E), sans nouvel arbitrage : ce basculement est approuvé d'avance. Le résultat est consigné dans [GC01/README.md](GC01/README.md) |

Rappel : depuis `b5552a5`, les panneaux pleine page ne sont plus repeints à 30 Hz sans changement de donnée (CE-B2-06,
test permanent HUD-REPAINT-PANELS). Le coût accepté se limite au rendu à froid : changement d'onglet ou de zoom.

## 3. Verdict B2-03 : GO technique avec réserves

| Critère | État | Preuve |
|---|---|---|
| CL-01 CI de production finale verte | Satisfait | Run 74 (`b5552a5`) SUCCESS |
| CL-02 Preuves macOS | Satisfait | Run de preuves 16 (`b5552a5`) : barrière PASS, 100 critères, AUT-02 connu ; runs 8 à 13 par famille ([B2-03-REPORT.md](B2-03-REPORT.md) §9.2) |
| CL-03 Six familles intégrées | Satisfait | B2-03-REPORT §1 à §8 |
| CL-04 Corrections démontrées | Satisfait | B2-03-REPORT §9.3 ; PASS sur macOS (runs 13 et 16) |
| CL-05 Preuves visuelles | Satisfait | VIS-01 macOS run 17 (`b5552a5`) : 84 cas, 0 DIFFÉRENTE, 12 HUD « structure identique », contrôles 10/10 ; étape 1 15/15 ; HUD-CTX ; captures par famille |
| CL-06 Blocages documentés | Satisfait | EC-21 à EC-26 ; pré-registre ([B2-04-PREPARATION.md](B2-04/B2-04-PREPARATION.md) §6) |
| CL-07 Critères INT applicables | Satisfait | INT-01 à 06, 10, 14 à 17, 19 à 21 ; INT-11 et INT-13 pour leur **partie automatique** (partie physique en B2-07) ; INT-12 réserve acceptée (§2) ; INT-07 et INT-08 relèvent de B2-04, INT-09 de B2-05, INT-18 réserves conservées |
| CL-08 Aucun dépassement reproductible non arbitré | Satisfait par DB2-12 | §2 |
| CL-09 DSP FINAL LOCK intact | Satisfait | `git diff d2d08ac -- source/` vide, `plugin/` inchangé au HEAD `080364b` |

**B2-03 : GO technique avec réserves.** Comme le rappelle l'addendum B2-04 §8, ce n'est :

- ni une validation artistique du produit intégré ;
- ni une certification des performances sur M3 ;
- ni une couverture R1 intégrale ;
- ni une clôture de PB-02a et PB-02d, affectés à R2-C et R2-D et obligatoires avant la pré-BETA ;
- ni une autorisation de release.

La barrière B2-03 est levée : l'application de B2-04 commence.

## 4. Validation groupée B2-04 (DB2-03)

Base : [B2-04-PREPARATION.md](B2-04/B2-04-PREPARATION.md) et ses annexes.

| Décision | Validation |
|---|---|
| D-1 Traductions évidentes (27 occurrences) | Validée en bloc |
| D-2 Casse R1 (724) | Validée en bloc |
| D-3 Synonymes, retrait de préfixe, condensations (143) | Validée en bloc, **sauf** `wt.za.type#3` et `wt.zb.type#3` (§4.1) |
| D-4 Lexique d'abréviations (774) | Validé en bloc, **sauf** les options de type Z `wt.za.type#1, #2, #4 à #8` et `wt.zb.type#1, #2, #4 à #8` (§4.1) |
| D-5 Formats numériques et unités (84, plus les formats de valeur) | Validée |
| D-6 Termes propres à l'architecture (62) | Validée en bloc |
| D-7 Décisions fonctionnelles (11) | Validée selon les recommandations du dossier : PRESETS, SAVE…, DENIED, MODULATION (conservé), STABLE ID, RANGE · UNIT · DEFAULT (DEF seulement si la largeur l'exige), RATES: CONTROL, AUDIO, OFF · ADD: D ; `lin`, `pos` et `bip` sans unité |
| D-8 Exceptions (65) | Validée, avec un amendement : `cross.audio.am_dir#0` et `#1` deviennent `WT→FM` et `FM→WT` (grammaire de route unique, DE-03, comme D-6) |
| M-1 Microcopie hors référentiel (211 littéraux) | Validée en bloc, avec deux harmonisations (§4.2) |

### 4.1 Noms des transformations Z : noms complets conservés

Les 16 options gardent leur nom complet en capitales :

- HARMONIC FOLD, PHASE WARP, SPECTRAL MUTATION, HARMONIC TILT ;
- HARMONIC MASK, HARMONIC FOCUS, HARMONIC SHIFT, PHASE SCATTER.

L'option 0 (`Off`) suit D-2 et devient OFF.

Motifs :

1. **Homonymes.** Les formes courtes proposées en créaient quatre :
   - FOLD, aussi paramètre du wavefolder N1 ;
   - SHIFT et TILT, aussi paramètres de S1 et S2 ;
   - MUTATE, aussi action de l'outil RANDOMIZE.
2. **Information de domaine.** Le qualificatif indique le domaine de la transformation. L'utilisateur en a besoin pour
   comprendre l'ordre inter-domaines fixe (OD-16, [`V1-Z-TRANSFORMS-CONTRACT.md`](../../V1-Z-TRANSFORMS-CONTRACT.md)
   §3 ter).
3. **Place.** Le budget de la liste est de 136 px, et la largeur des noms complets est estimée entre 60 et 100 px.

Les largeurs sont mesurées dans le gabarit de production à l'application (NAM-08). Si un nom ne tient pas : arrêt
ciblé, sans abréviation implicite ni réduction typographique.

### 4.2 Harmonisations de la microcopie

- « 1 éch. sur 2 » et « une valeur sur deux » se traduisent tous deux par **every 2nd sample**. « every second sample »
  est exclu : *second* y serait ambigu avec l'unité de temps.
- « Événements perdus » se traduit par **Dropped events**, et non *Lost events* : c'est la sémantique de la télémétrie
  `droppedEvents`.

### 4.3 Règles d'application

| Règle | Contenu |
|---|---|
| Ordre | P1 (324 occurrences), puis P2/P3 par catégorie, puis M-1 ; un commit atomique par étape |
| Contrôles à chaque étape | `tools/gen_ui_labels.py --check`, tests typographiques dans la géométrie de production, VIS-01, barrière, CI |
| Invariants | StableID, noms hôtes, valeurs et indices d'options, automation, sauvegarde et restauration inchangés : un libellé est un alias d'affichage |
| Tests existants | Un test qui vérifie une chaîne affichée est mis à jour avec elle, sans changement de critère (par exemple EC01-EC02-FIX et « sortie finale ») |
| Relecture | Les messages composés de fragments (infobulles, diagnostics) sont relus dans leur rendu réel |
| Clôture de B2-04 | Mesure exhaustive CE-B2-09 avant / après, puis registre définitif des blocages résiduels |

## 5. Autres recommandations validées

| Sujet | Décision |
|---|---|
| Workflow de preuves | Le job `r2b2-evidence.yml` échoue quand la barrière est refusée, après le versement des preuves. Au run 14, il était resté vert malgré un refus |
| GS-06 | La série de redimensionnement (GP-06 1080 × 700, ×1,49 à ×1,51 aux runs 13, 14 et 16, non concluante) est ajoutée à la mesure M3 de B2-07 |
| INT-11 et INT-13 | Satisfaits pour leur partie automatique ; partie physique (PANIC, sauvegarde et restauration dans Reason) en B2-07 |
| Suggestions au propriétaire, non exécutables par Claude | Sessions d'écoute R-29 (transformations Z) et R-30 (captures R2), avec confirmation des règles provisoires de déclenchement des enveloppes (B-03) ; accès à un M3 de base physique pour GS-02 et GS-06 (parties absolues), GS-04, GS-07 et GS-01-ABS |

## 6. Suite

Ordre :

1. B2-04 : application, puis mesure CE-B2-09.
2. B2-05 : interactions et accessibilité.
3. B2-06 : intégrité de la télémétrie.
4. B2-07 : mesures GC-01 et M3.
5. B2-08 : validation finale, avec la version selon DB2-04.

Arrêt anticipé seulement en cas de :

- régression bloquante ;
- violation d'invariant ;
- dépassement persistant nécessitant un arbitrage ;
- contradiction normative ;
- modification fonctionnelle ou artistique non autorisée ;
- nom Z qui ne tient pas (§4.1).

R2-C, R2-D, R2-E, R2-F, ARCH-UI-05 et ARCH-UI-06 restent non autorisés.

## 7. Exécution de la clause A-4 (2026-11-28)

Le diagnostic mémoire enregistré avant mesure ([GC01/README.md](GC01/README.md) §13.1) donne **ATTRIBUÉE** au run 17
(§13.2 : écart 43,5 MiB sans ENG-0, ENG-3 et ENG-8, contrôle 0,6 MiB). DB2-12 bascule donc sur **l'option B**, sans
nouvel arbitrage.

| Point | Sous l'option B |
|---|---|
| Rendu | Cadre 0.4.1 plat (verre fumé uni, liseré) à la place de la monture HUD R1 sur les trois panneaux pleine page : réseau FM / CROSS d'ENG-0, éditeur de banque d'ENG-3, afficheur Diagnostic d'ENG-8. Contenu, chrome HUD (titre, natures, source), données et gestes inchangés. Le moniteur Réseau de la PERFORMANCE garde la monture R1 |
| DB2-05 | Exception temporaire limitée à ces trois panneaux, jusqu'à R2-E |
| A-1 et A-2 | La réserve GS-01 devient sans objet si la campagne de vérification confirme GS-01 dans le seuil. GS-01-ABS reste enregistré et sera mesuré en B2-07, à titre d'information sur ces vues |
| A-3 | Le mandat de R2-E devient : rétablir la monture R1 de ces panneaux avec une surface bornée (gabarits HUD), GS-01 et GS-05 dans leurs seuils. L'exception prend fin à R2-E |
| EC-26 | Ouvert jusqu'à la vérification ; ensuite suivi comme exception DB2-05 temporaire |

Les panneaux ne choisissent pas le cadre par un plafond de surface, contrairement à l'idée du dossier DB2-12 : un relevé
des surfaces de production (quatre tailles, trois zooms) montre que le réseau d'ENG-0 aux petites tailles est plus petit
que l'oscilloscope de la PERFORMANCE aux grandes tailles. La désignation explicite des trois panneaux correspond
exactement à la portée décidée.

### 7.1 Vérification de la bascule (2026-11-29)

Le critère de vérification n'est pas atteint ([GC01/README.md](GC01/README.md) §13.3) :

- GS-05 baisse comme prévu : ×1,01–1,06 au lieu de ×1,24.
- GS-01 reste en dépassement reproductible sur ENG-8 à 100 % (×1,83 à ×1,88). ENG-0 à 150 % l'est une fois (×1,74).

Cause : le HUD Diagnostic lui-même, qui a remplacé le texte 0.4.1 d'ENG-8, et non la monture.

Conformément au critère, le dossier revient au propriétaire : **DB2-14**. Jusqu'à sa décision :

- l'option B reste en place ;
- la ligne A-1 et A-2 ci-dessus ne s'applique pas, puisque GS-01 n'est pas confirmé dans le seuil ;
- EC-26 reste ouvert.

## 8. Décisions du 2026-11-29 et clôture de B2-04

Le propriétaire a validé les quatre recommandations du [rapport de clôture](B2-04/B2-04-CLOSURE-REPORT.md) (« go »,
2026-11-29, 01 h 08).

| Décision | Contenu normatif |
|---|---|
| **DB2-13 = A** | Listes de type Z (`wt.za.type`, `wt.zb.type`) à 180 px, toutes densités : champ R1 de 110 px. Arrêt ciblé levé (`B2-04-HOLDS.csv` vide) : 2 204 occurrences appliquées sur 2 214, 10 sans élément de production (EC-27). Critère Z-NAMES : 18 options au nom validé, listes en gabarit R1, aucune troncature |
| **DB2-14 = A** | Option B maintenue. Réserve GS-01 sur ENG-8 et ENG-0, rendu à froid seulement ; borne GS-01-ABS ≤ 33 ms sur M3 (B2-07) ; sortie à R2-E (monture R1 à surface bornée, GS-01 et GS-05 dans leurs seuils, sinon nouvel arbitrage). ENG-3 sort de la réserve. GS-01 reste ÉCHEC (risque accepté) |
| **Complément M-1** | Les 80 traductions de `B2-04-MICROCOPY-COMPLEMENT.csv` sont confirmées |
| **EC-29 = A** | Table de traduction, côté interface, des messages connus du moteur et du processeur, en B2-05 ; `source/` et `plugin/` restent verrouillés |

Gouvernance : la configuration des rôles est confirmée (écrivain unique, exécution et direction dans la même session ;
[`PROJECT-GOVERNANCE.md`](../../PROJECT-GOVERNANCE.md) §1).

# Consigne Codex — lot T5 du chantier TENSOR, phase 1 : le plan

**15 décembre 2026. Rédigée par Claude, chef de projet.** Demande du propriétaire à 6 h 42 : « T5 », recopiée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Cadrage : [CADRAGE-2026-12-14.md](CADRAGE-2026-12-14.md). Référence
visuelle : [maquette V1](T4-MAQUETTE/T4-MAQUETTE-V1.png) et sa [légende](T4-MAQUETTE/T4-MAQUETTE.md), validées le
15 décembre. Référence du verrou : arbre `source/` de `1d6adf52` (§ 10).

## Message à coller dans Codex

```text
Lot T5 du chantier TENSOR, phase 1 : le plan seulement, demandé par moi le
15 décembre à 6 h 42. Dépôt Labtechno/SUBDESTRUCKT, branche
feature/arch-g4-full-development (jamais main).

Fais git pull, puis relis AGENTS.md, docs/TENSOR/CADRAGE-2026-12-14.md,
docs/TENSOR/T4-MAQUETTE/T4-MAQUETTE.md et docs/TENSOR/CONSIGNE-CODEX-T5.md.

Rédige docs/TENSOR/T5-PLAN.md : chaque changement prévu dans ui/, plugin/ et
source/, les tests et leurs critères, et mes questions éventuelles. Aucun code
et aucune modification de source/, plugin/, ui/ ou tests/ dans cette phase.
Termine par le bloc « RAPPORT POUR CLAUDE ».
```

## 1. Autorisé maintenant, et après

- **Phase 1, maintenant** : rédiger `docs/TENSOR/T5-PLAN.md`, et rien d'autre dans le dépôt.
- **Phase 2, plus tard** : le code, seulement après relecture du plan par Claude et feu vert explicite du propriétaire.
  Si le plan demande des changements dans `source/` ou `plugin/`, le verrou ne sera levé que pour ceux qu'il liste.
- Questions au propriétaire : par questionnaire, une ou deux à la fois, sur les choix fonctionnels que la maquette et
  le cadrage ne règlent pas ; jamais sur ses goûts. Réponses reproduites mot pour mot dans le plan.

## 2. Ce que T5 doit faire

L'onglet TENSOR, quatrième espace de la barre, fidèle à la maquette V1 validée (disposition, commandes, libellés,
comportement en petite fenêtre, gestes et raccourcis décrits dans sa légende), branché sur les paramètres et les
données de T3, avec les textes d'aide validés (§ 8 du plan T3) et les tests d'interface. Critère R9 du cadrage.
Liberté fonctionnelle nulle : rien d'autre que ce que montre la maquette et ce que fait TENSOR.

**Pas dans T5** : la recette physique dans Reason et l'essai des entrées CV (T6), la refonte générale de l'interface
(reportée), toute nouvelle fonction.

## 3. Points que le plan doit trancher

1. **Indicateurs de lecture à raccorder** : la maquette affiche le pas joué, la tête de lecture, HOST ou RUN, STATUS
   (IDLE, Resync en attente…), le niveau GATE de TENSOR, la mémoire NEXT en attente et les valeurs des courbes au pas
   courant. T3 n'expose à l'éditeur que `tensorPlaying`, `tensorPending`, `tensorEditTarget` et le masque UNI/BI
   (`Telemetry.h`, `PluginProcessor.h`). Pour chaque indicateur : la donnée nécessaire, où elle naît, comment elle
   arrive à l'écran sans allocation ni verrou dans l'audio (R8), et les fichiers de `source/` ou `plugin/` à toucher,
   chacun justifié. Un indicateur que le moteur ne peut pas fournir est signalé au propriétaire avant le code, jamais
   simulé.
2. **Édition des pas et des courbes** : gestes de la légende (tracé, interpolation des colonnes franchies, annulation
   du geste), vue KEYS et vues CV, pages 01–32 et 33–64, LENGTH, OCT, articulations (Gate, Rest, Tie, Level, Length,
   Probability) ; passage par `beginTensorEdit` et l'historique commun de T3 ; une opération d'annulation par geste.
3. **Mémoires** : sélection PLAY, EDIT, NEXT, EDIT FOLLOWS PLAY, COPY et PASTE (presse-papiers local de T3).
4. **Commandes** : chaque commande de la maquette reliée à son paramètre `tensor.*` (46) ou à son action (RUN, RESET,
   RESYNC, RANDOM V6, ALTER A3, HELP), composants existants de `ui/Components.h`, `MicroChoice.h` et `CurveEditors`
   réutilisés quand ils conviennent ; potards Micro ; état « sans effet » par capuchon et « OFF », jamais en rouge ;
   onglet actif sans couleur de moteur.
5. **DIAG EXPORT** : la maquette réserve la place de la commande technique d'origine. Proposer son contenu (journal en
   lecture seule) ou son report, à décider par le propriétaire.
6. **Barre du haut** : quatrième espace ajouté à `spaces_` (`MainEditor.cpp`, nomenclature `space.tensor`) ; effet sur
   les largeurs, la petite fenêtre (minimum 960 × 640, zooms 75 à 150 %) et l'INSPECTOR.
7. **Textes** : anglais partout (EC-29) ; bulles d'aide du § 8 du plan T3 pour les 46 réglages, et textes à proposer
   pour les commandes qui n'en ont pas (mémoires, grille, COPY, PASTE, RUN, RESET, RESYNC, HELP, DIAG EXPORT), à
   valider par le propriétaire.
8. **Tests d'interface** : nouveaux critères écrits avant la mesure (présence et ordre des commandes, liaison
   commande-paramètre dans les deux sens, gestes d'édition, pages, mémoires, annulation, petite fenêtre, textes, coût
   d'affichage), identifiants sous une portée `t5` ; liste des tests existants touchés par le quatrième espace
   (B204, B205, B206, Coverage, Hud, R2C à R2I, UI04-INV, BAR-R1, RP-TXT-01, inventaires…) avec l'adaptation prévue,
   déclarée sans abaisser aucun critère. `tests/known_failures.txt` intouché ; les 19 échecs connus restent tels quels.
9. **R1 maintenu** : TENSOR par défaut, son identique au bit près à `755d9a5` sur les rendus de T2 et T3 ; T1, T2, T3
   et le verrou au vert.
10. **Sous-étapes** : découpage en envois successifs (par exemple barre et squelette de l'onglet, mémoires et
    transport, grille et courbes, mutation, drift et composition, textes et tests), chacun avec son verdict de CI.
11. **Amendement du verrou, en projet**, si `source/` ou `plugin/` doivent changer : fichier, fonction, changement,
    raison, test ; sinon, l'écrire.
12. **Estimation** : nombre d'envois et durée prévue, pour le propriétaire.

## 4. Livrable et rapport

- `docs/TENSOR/T5-PLAN.md` : résumé de cinq lignes pour le propriétaire, tableau des changements prévus par fichier,
  tests et critères, textes proposés, sous-étapes, risques, questions et réponses du propriétaire.
- Envoi des documents seuls selon AGENTS.md, avec un passage de CI réellement lancé.
- Termine ta réponse par ce bloc, que le propriétaire recopiera tel quel à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : plan T5 rédigé (docs/TENSOR/T5-PLAN.md), aucun code
Commits : <sha court> <titre>
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Changements prévus : <nombre> dans ui/, <nombre> dans plugin/, <nombre> dans source/, <nombre> tests touchés, <nombre> nouveaux
Indicateurs de lecture : <raccordés / à signaler>
Décisions du propriétaire reçues : <citations exactes, ou aucune>
Questions pour le propriétaire : <nombre, et une ligne chacune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : relecture du plan par Claude, puis feu vert du propriétaire
```

## Phase 2 : le code

**Feu vert du propriétaire, 15 décembre vers 8 h 26** : « Feu vert (Recommandé) » (« Verrou levé pour ces seuls
changements ; Codex démarre quand votre Mac est rallumé. »), après relecture et approbation du plan par Claude.
Décisions recopiées dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Feu vert pour le code de T5 (chantier TENSOR), donné par moi le 15 décembre
vers 8 h 26. Branche feature/arch-g4-full-development (jamais main).

Mon Mac a été éteint depuis ta dernière réponse : vérifie d'abord l'état
local (branche, git status, SHA), puis fais git pull. Lis la section
« Phase 2 » de docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md (nouvelle règle pour les mesures CPU).

Code exactement le plan docs/TENSOR/T5-PLAN.md (commit 08b4cb7), dans l'ordre
de ses 7 envois, chacun vérifié par la CI avant le suivant. Pour toute
extension du plan, arrête-toi et demande. Termine par le bloc
« RAPPORT POUR CLAUDE ».
```

### Périmètre limitatif

Le plan `docs/TENSOR/T5-PLAN.md` au commit `08b4cb7` fait foi : S01 à S04 dans `source/engine/`, P01 et P02 dans
`plugin/`, U01 à U22 dans `ui/`, fichiers de soutien, bancs et adaptations de tests de ses § 8 et § 9. `source/tensor/`,
`source/dsp/`, `source/core/`, `Engine.h`, le registre des 781 paramètres et les formats restent intacts. Référence du
verrou : `1d6adf52` jusqu'à la validation du bilan de T5. `tests/known_failures.txt` intouché, aucun critère abaissé,
aucun point d'entrée local versé.

**Décisions à respecter, en plus du plan :**

- Maquette V1 validée : disposition, commandes, libellés et gestes de sa légende ; rien de plus, rien de moins.
- Aucun interrupteur général de TENSOR, aucun dix-septième choix « sans pattern » (décision du 15 décembre, 6 h 58).
- DIAG EXPORT : « Enregistrer ce journal dans un fichier texte choisi par vous (Recommandé) », confirmée à 8 h 26 ;
  contenu limité à la liste fermée du § 5.5 du plan, sans notes ni données personnelles.
- Aides supplémentaires du § 7 du plan : « Je valide les textes complémentaires du § 7 (Recommandé) », confirmée à
  8 h 26 ; textes repris mot pour mot. Les 46 textes de T3 ne changent pas.
- Décisions de T2 et T3 toujours tenues : A, B, C, Q1 à Q3, voix unique, sept réglages automatisables, historique
  commun, préfixe « TENSOR » des noms exposés à l'hôte.

### Règle pour les mesures de charge processeur (décision du 15 décembre, 8 h 26)

« Relancer une fois, continuer si vert (Recommandé) » (« Limites inchangées, premier échec gardé au bilan ; si la relance
échoue aussi, arrêt et diagnostic. »). Elle vaut pour T5 seulement et s'applique ainsi :

1. Cas visé : après un envoi, les seuls échecs en dehors des 19 connus sont des mesures de charge processeur du
   traitement audio, c'est-à-dire T2-CPU-01, T3-CPU-01 ou le budget CPU de T5 (§ 8 du plan, « Temps réel et son »).
2. Une seule relance du même passage sur le même commit, sans rien changer : ni code, ni test, ni seuil.
3. Le premier FAIL reste au bilan : tableau des occurrences dans `T5-RAPPORT.md` (passage, contrôle, configuration,
   valeurs de la première mesure et de la relance).
4. Si la relance ne montre que les 19 échecs connus et que tous les critères exigés passent : poursuite.
5. Si la relance montre un échec nouveau, même sur un autre contrôle CPU : arrêt, diagnostic et rapport. Pas de
   troisième passage sans accord du propriétaire.
6. La règle ne s'étend à aucun autre contrôle, en particulier pas à T5-COST-01. Un passage annulé par GitHub avant
   exécution, faute de machine, se relance comme avant : ce n'est pas une mesure.

Relevé à l'origine de cette règle : ARCH-G4 n° 455 (première mesure), n° 468 et n° 469, trois échecs sur trois
configurations différentes, à code identique à des passages réussis (n° 461, 462, 465, 466).

### Remarques de relecture du chef de projet

1. **Composants communs** (U04 à U06, U17, U18) : aucun changement de comportement ni de dessin pour les commandes
   des trois autres espaces. Le prouver dans le rapport de l'envoi concerné (comparaisons de pixels des contrôles
   existants, UI04), en plus des tests prévus.
2. **Budget CPU de T5** : dans le rapport de l'envoi 1, nomme l'identifiant qui porte les limites du § 8 « Temps réel
   et son ».
3. **Coût d'affichage** : dès l'envoi 4, donne pour information les durées brutes de dessin de la grille sur la CI,
   sans verdict, pour anticiper T5-COST-01 à l'envoi 6. Les seuils du § 8 ne changent pas ; un dépassement à l'envoi 6
   impose l'arrêt et un rapport.
4. **Les 19 échecs connus** : compare leurs messages et leurs dénominateurs, pas seulement leurs identifiants ; signale
   tout changement de libellé.
5. **Commits du chef de projet** : des envois de documents (journal des décisions) peuvent arriver entre les tiens ;
   fais `git pull --rebase` avant chaque envoi. Leurs passages de CI peuvent être annulés par le chef de projet.
6. **Mac éteint entre deux séances** : à chaque reprise, vérifie l'état local avant de continuer ; ne repars jamais
   d'un travail local non vérifié et ne refais pas un envoi déjà publié.

### Déroulement et rapport

- **Avant l'envoi 1 : l'envoi 0, stabilité des mesures CPU** (décision du 15 décembre, 13 h 49), décrit en fin de
  document. L'envoi 1 n'est publié qu'après la fin de l'envoi 0.
- Les 7 envois du plan, dans l'ordre. Pour chacun : message de commit contrôlé, synchronisation, envoi, verdict
  d'ARCH-G4 (et de R2-B2 s'il est lancé) avant le suivant. Si tout est conforme, enchaîne sans attendre.
  **Depuis le 15 décembre vers 23 h** : le contrôle de chaque envoi est le passage Mac de l'« Étape C de l'envoi 0 »,
  fait avant le push ; le verdict de GitHub n'est plus attendu.
- Arrête-toi et écris le bloc ci-dessous **dès** qu'un nouvel échec apparaît (hors règle CPU ci-dessus), qu'un critère
  n'est pas tenu, qu'un indicateur n'a pas de source réelle, ou que le plan devrait être étendu. Signale à part toute
  occurrence de BL-FLUID-01.
- Après chaque envoi, une ligne d'avancement pour le propriétaire suffit.
- À l'envoi 7 : `docs/TENSOR/T5-RAPPORT.md` et le projet d'amendement du verrou par rapport à `1d6adf52`. La référence
  du verrou ne change qu'après validation du propriétaire. L'essai sur le Mac (T6) demande une autorisation distincte.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois terminés, une ligne chacun>
Commits : <sha court> <titre>, …
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun> ; R2-B2 n° <N>
Nouveaux résultats : <n> PASS sur 28 ; T3 : 20 sur 20 ; T2 : 21 sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Relances CPU : <passage, contrôle, configuration, verdict de la relance, ou aucune>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

## Envoi 0 : stabilité des mesures CPU, avant l'envoi 1

**Décision du propriétaire, 15 décembre vers 13 h 49** : « Oui, avant l'envoi 1 (Recommandé) » (« Codex propose la
méthode, je la relis, vous validez ; environ 2 à 3 h, puis T5 reprend. »), à la question recopiée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) : rendre la mesure plus stable, limites inchangées, la mesure étant
refaite quand la machine est agitée, avec un essai témoin qui vérifie qu'un vrai ralentissement est toujours détecté.

### Message à coller dans Codex

```text
Changement d'ordre pour T5, décidé par moi le 15 décembre vers 13 h 49 :
avant l'envoi 1, traite l'« envoi 0 » sur la stabilité des mesures CPU.

Fais git pull, puis lis la section « Envoi 0 » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md.

Étape A, maintenant : rédige seulement la note de méthode
docs/TENSOR/T5-MESURE-CPU.md (aucun code), puis envoie-la et termine par le
bloc « RAPPORT POUR CLAUDE ». Si tu as déjà commencé l'envoi 1, garde ce
travail en local sans le publier : il reprendra après l'envoi 0.
```

### Constat

T2-CPU-01 ou T3-CPU-01 ont échoué quatre fois sans changement de code du produit : ARCH-G4 n° 455 (première mesure),
puis n° 468, 469 et 470 à la suite, sur quatre configurations « Cross Metal, à vide » différentes. Dans
`tests/tensor-integration/compare.py`, l'écart du 95ᵉ centile est la médiane de sept différences appariées et sa
limite « à vide » vaut 1 point, soit 6,7 µs à 96 kHz et 13,3 µs à 48 kHz pour des blocs de 64. Aux n° 469 et 470, le
95ᵉ centile de la référence elle-même valait environ trois fois sa valeur d'un passage calme (136,8 µs contre 51,1 µs
au n° 466 pour `96000-64-CrossMetal-vide`), à médianes égales : la résolution de la mesure était inférieure à la limite.

### Étape A : note de méthode (documents seulement)

`docs/TENSOR/T5-MESURE-CPU.md`, courte, avec :

1. **Relecture des séries brutes** des passages n° 455, 468, 469, 470 et d'au moins quatre passages réussis (n° 461,
   462, 465, 466), à partir des artefacts de CI : dispersion des sept différences appariées, valeurs de la référence
   seule, ce qui distingue un passage agité d'un passage calme.
2. **Règle de validité d'une mesure**, écrite avant toute nouvelle mesure et chiffrée : la machine est jugée assez
   calme à partir de données qui ne dépendent pas du résultat du candidat (référence seule, comparaison de la référence
   à elle-même, ou dispersion des paires). Dire pourquoi cette règle ne peut pas servir à faire passer un candidat plus
   lent.
3. **Règle de reprise** : une mesure non valide est refaite dans le même passage, avec un nombre d'essais et une durée
   bornés ; chaque essai est écrit dans le relevé ; le verdict suit une règle fixée d'avance (on ne retient jamais « le
   meilleur essai »).
4. **Verdicts** : PASS si une mesure valide tient les limites ; FAIL si une mesure valide les dépasse ; FAIL avec un
   message distinct « mesure non concluante » si aucune mesure valide n'est obtenue dans les bornes. Jamais de succès
   silencieux.
5. **Essai témoin** : un candidat ralenti exprès, d'une quantité connue supérieure aux limites, doit être refusé par
   la même procédure à chaque passage ; dire comment il est construit sans toucher à `source/` ni au produit livré.
6. **Limites inchangées** : +0,5 et +1 point à vide, +2 et +5 points en charge, mêmes statistiques, mêmes seize
   configurations (et huit de remplacement), mêmes 7 paires de 2 048 blocs après 256 de chauffe pour la mesure de base.
   La même procédure s'applique à T2-CPU-01, à T3-CPU-01 et au budget CPU de T5.
7. **Effet rétroactif** : tableau de ce que la méthode aurait conclu pour les huit passages du point 1.
8. **Coût** : durée ajoutée au passage ARCH-G4, bornée.
9. **Fichiers touchés** : bancs et outils de test seulement (`tests/tensor-integration/`, `CMakeLists.txt` ou `cmake/`
   pour le témoin, `tests/expected_results.txt`, workflows si nécessaire). Aucun changement dans `source/`, `plugin/`
   ni `ui/`. Adaptation à déclarer dans `docs/REMISE-EN-ORDRE-CI.md` avec la décision citée ; aucun critère retiré.
10. **Question au propriétaire**, fermée et compréhensible sans connaissance technique, si un choix reste ouvert.

### Étape B : code de l'envoi 0

Seulement après la relecture de la note par Claude et la validation du propriétaire. Un envoi, bancs et outils seuls ;
verdict d'ARCH-G4 : les 19 échecs connus et rien d'autre, témoin refusé comme prévu, relevé des essais publié. Ensuite
seulement, l'envoi 1 du plan. La relance unique décidée à 8 h 26 reste en vigueur pour T5.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : note de méthode T5-MESURE-CPU.md rédigée, aucun code (ou : envoi 0 codé)
Commits : <sha court> <titre>
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Méthode proposée : <trois lignes : validité, reprise, témoin>
Effet rétroactif : <verdict de la méthode sur les n° 455, 468, 469, 470 et sur quatre passages réussis>
État de l'envoi 1 : <non commencé / en cours en local, non publié>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : relecture par Claude, puis validation du propriétaire
```

### Étape B de l'envoi 0 : feu vert

**Validation du propriétaire, 15 décembre vers 19 h 54** : « Oui, je valide (Recommandé) » (« Codex la programme dès son
rapport rendu ; aucun fichier du plugin n'est touché. »), après relecture et approbation de la note par Claude.
Décisions recopiées dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

#### Message à coller dans Codex

```text
Méthode de mesure CPU validée par moi le 15 décembre vers 19 h 54, après
relecture de Claude. Feu vert pour l'étape B de l'envoi 0.

Fais git pull, puis lis « Étape B de l'envoi 0 : feu vert » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md.

Programme exactement la méthode de docs/TENSOR/T5-MESURE-CPU.md (commit
95d88ca), bancs et outils de test seulement. Quand la CI de l'envoi 0 est
conforme, enchaîne avec l'envoi 1 du plan T5, puis les suivants. Termine par
le bloc « RAPPORT POUR CLAUDE ».
```

#### Conditions de la relecture

1. **Méthode figée** : celle de `T5-MESURE-CPU.md` au commit `95d88ca`, sans variante. Largeur des cinq valeurs
   centrales sur sept, R ≤ L et D ≤ 2 L pour la médiane et le 95ᵉ centile ; six essais complets au plus par cas ;
   premier essai valide définitif ; aucune reprise interne d'un FAIL valide ; « FAIL — mesure non concluante » sans
   essai valide ; 12 minutes ajoutées au plus par passage. Aucun de ces paramètres ne change après coup, surtout pas au
   vu des résultats : toute modification revient au propriétaire.
2. **Journal lisible sans archive** : pour chaque essai, le journal de CI affiche les sept valeurs de la référence et
   les sept différences appariées (médiane et 95ᵉ centile, en points), R, D, la validité et la décision. Le chef de
   projet recalculera à partir du journal seul.
3. **Témoin CPU-NEG-01** à chaque passage et dans la barrière. Le retard ne vit que dans le pilote de test
   (`tests/tensor-integration/cpu.cpp`), jamais dans `source/` ni dans un binaire livré. Il échoue si le candidat
   ralenti est accepté, si la mesure n'est pas concluante ou sur erreur.
4. **Relance unique, étendue** (décision de 19 h 54 : « Oui, une relance aussi (Recommandé) ») : elle couvre aussi le
   cas où le seul échec nouveau est CPU-NEG-01 en « mesure non concluante ». Un témoin ralenti accepté à tort ou une
   erreur technique imposent l'arrêt. Le reste de la règle de 8 h 26 ne change pas.
5. **Périmètre** : `tests/tensor-integration/` (`compare.py`, `cpu.cpp`, `check-inventory.sh`),
   `tests/expected_results.txt` (CPU-NEG-01), déclaration dans `docs/REMISE-EN-ORDRE-CI.md` avec les décisions citées.
   Si un workflow ou la compilation devait changer malgré la note, arrête-toi et demande.
6. **Verdict attendu de l'envoi 0** : les 19 échecs connus et rien d'autre ; T2-CPU-01 et T3-CPU-01 en PASS valide sur
   leurs 32 cas avec la nouvelle règle ; CPU-NEG-01 PASS (témoin refusé sur ses deux cas) ; T1, T2, T3 et le verrou
   au vert. Ce passage rétablit l'état CPU de T2 et T3 sous la nouvelle règle.
7. **Relevé par passage**, dans chaque rapport et dans `T5-RAPPORT.md` : cas non valides au premier essai, reprises,
   cas non concluants, durée ajoutée ; tout FAIL valide mis en évidence, même si une relance externe passe ensuite.
8. **Suite** : envoi 0 conforme, puis envoi 1 et suivants selon la phase 2, sans nouveau message. Le budget CPU de T5
   utilise le même juge.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : envoi 0 codé (méthode CPU), puis <envois T5 terminés>
Commits : <sha court> <titre>, …
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Mesures CPU : <cas non valides au premier essai> / <reprises> / <non concluants> ; durée ajoutée <min> ; témoin CPU-NEG-01 <verdict>
Relances externes : <passage, contrôle, verdict, ou aucune>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

### Étape C de l'envoi 0 : mesures et tests sur le Mac du propriétaire

**Constat du chef de projet, 15 décembre vers 22 h 45.** Rapport de Codex de 22 h 25 vérifié et exact : `beead34`
ne touche que les cinq fichiers autorisés, le produit est identique à `1d6adf52`, le code suit la note `95d88ca`.
ARCH-G4 n° 474 : aux deux mesures, les seuls échecs en plus des 19 connus sont des « mesures non concluantes »
(T2-CPU-01 puis T2-CPU-01, T3-CPU-01 et CPU-NEG-01), sur Cross Metal à vide. Les 160 essais recalculés à partir du
journal donnent les mêmes largeurs et les mêmes décisions ; aucun dépassement valide, aucun témoin accepté à tort.
Les tentatives 2 et 3 n'ont jamais tourné (GitHub sans machine disponible) : la relance unique a bien été respectée,
et elle est consommée. L'envoi 0 n'est pas conforme au sens de l'étape B ; la cause est la machine de mesure, pas le
banc ni le produit.

**Décisions du propriétaire, 15 décembre vers 22 h 46** : « Sur votre Mac (Recommandé) » (« Même méthode, mêmes
limites, rien n'est assoupli. GitHub continue de vérifier tout le reste. Mac à laisser tranquille environ 15 min par
mesure. ») et « Oui, il enchaîne (Recommandé) » (« T5 avance cette nuit si le Mac reste allumé. Je contrôle la mesure
à son prochain rapport ; si elle ne tient pas, l'envoi est annulé. »). Questions et portée recopiées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

**Décision du propriétaire, 15 décembre vers 23 h.** Message de 22 h 54 : « Je pense qu il faut privilégier les
mesures et tests sur mon Mac ». À la question « Pour les tests, que doit faire Codex pendant T5 ? », réponse saisie :
« L idée c est de gagner du temps en le fesant sur le mac seulement. Je te rappelle que je ne compte pas distribuer ».
Le Mac devient donc le seul juge, pour les tests comme pour les mesures : la règle ci-dessous remplace celle publiée
à 22 h 52 (`a9b9011`), qui gardait GitHub comme juge des tests.

**Réponse à la question de Codex** (« peut-on vérifier la reproductibilité du banc sur une machine macOS arm64 à
charge maîtrisée, en conservant intégralement la méthode validée ? ») : oui, sur le Mac du propriétaire, qui devient
le juge. Règle ci-dessous.

#### Message à coller dans Codex

```text
Décisions du 15 décembre au soir, après relecture de Claude : les mesures et
les tests se font désormais sur mon Mac seulement, mêmes tests et mêmes
limites. On n'attend plus GitHub. Si le passage sur le Mac est bon, tu
enchaînes avec l'envoi 1 et les suivants sans m'attendre.

Fais git pull, puis lis « Étape C de l'envoi 0 » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5.md, la règle « Mesures et tests sur le Mac »
d'AGENTS.md et la fin de docs/DA-CYBERNETIC-DAY/DECISIONS.md. Si tu avais
commencé avec la version de 22 h 52, celle-ci la remplace. Applique-la à la
lettre et termine par le bloc « RAPPORT POUR CLAUDE ».
```

#### Règle du passage Mac (version de 23 h 05, qui remplace celle de 22 h 52)

1. **Le Mac du propriétaire est le seul juge.** Un envoi est conforme quand son passage Mac l'est. Le verdict de GitHub
   n'est plus attendu ni exigé, y compris en fin de T5. ARCH-G4 continue de tourner à chaque push : aucun marqueur de
   saut, aucun workflow désactivé ni modifié. Le chef de projet le lit pour information et signale au propriétaire ce
   qu'il montrerait de nouveau. Les relances GitHub de 8 h 26 et de 19 h 54 n'ont plus d'objet.
2. **Aucun critère ne change.** Mêmes tests, même barrière (`tools/check_results.sh`, `tests/expected_results.txt`,
   `tests/known_failures.txt` intouché), mêmes limites, même méthode CPU : celle de `beead34`, `compare.py` et
   `cpu.cpp` inchangés. Aucun critère retiré ni abaissé.
3. **Contenu du passage Mac.** Sur un export propre du commit mesuré, les commandes du job `build-test-package`
   d'ARCH-G4, de « TENSOR T3 · préfixes du registre » à « Barrière des résultats » incluse : compilation, T2 et T3
   avec les références indépendantes `b4d73b8` et `1a049546`, DA-05, parcours CYBERNETIC DAY, TOOLS, panneau FM,
   tests natifs TENSOR, cœur, wrapper, barrière. Mêmes options qu'en CI. Ce sont les étapes que GitHub exécutait
   réellement : au n° 474, rien ne tourne après la barrière. L'inventaire INV-01 s'y ajoute s'il tourne tel quel sur
   macOS ; sinon, le signaler au rapport sans l'adapter ni s'arrêter.
4. **Mesure CPU isolée.** Pendant `compare.py` (ses huit résultats, dont T2-CPU-01, T3-CPU-01 et CPU-NEG-01), Codex ne
   lance rien d'autre : ni compilation, ni test, ni autre tâche.
5. **Lanceur unique.** `tools/passage-mac/passage-mac.sh` et un `README.md` court, sur le modèle de `tools/m3/` :
   export, compilation, tests, barrière, mesure CPU, relevé, archive, registre. Une seule commande, que le propriétaire
   peut lancer lui-même. Un lanceur déjà commencé pour la version de 22 h 52 y est fondu. Le lanceur s'adapte au Mac ;
   les tests et le juge CPU, jamais. Si le juge CPU devait être modifié pour tourner sur le Mac : arrêt et question.
6. **Registre.** `docs/TENSOR/PASSAGES-MAC/REGISTRE.md` : une ligne écrite **avant** chaque passage (date, heure,
   commit mesuré, numéro), complétée après (verdict, durée, nom et SHA-256 de l'archive). Tout passage lancé y figure,
   même interrompu ou en échec. Rien n'y est effacé ni réécrit.
7. **Relevé versé.** `docs/TENSOR/PASSAGES-MAC/<sha court>-<numéro>/` : `resultats.txt` (toutes les lignes RESULT et
   la sortie complète de la barrière), `cpu.txt` (lignes « CPU … » et bilans), `machine.txt` (modèle, macOS, date et
   heure, charge du système avant et après) et `empreintes.txt` (commit mesuré ; empreintes git de `source`, `plugin`,
   `ui`, `cmake`, `CMakeLists.txt` et `tests` à ce commit ; SHA-256 des binaires ; SHA-256 de l'archive).
8. **Archive brute hors dépôt.** Journaux complets et séries CPU dans
   `~/DEV/SUBDESTRUCKT-PASSAGES-MAC/<sha court>-<numéro>.tar.gz`, jamais écrasée ni supprimée : le chef de projet la
   relit depuis son poste.
9. **Passage conforme.**
   - Barrière : aucun résultat dupliqué ; aucun échec ni résultat absent hors de l'état de référence du Mac (point 10).
   - Charge processeur : T2-CPU-01 et T3-CPU-01 PASS avec leurs 32 cas valides et les 8 cas de remplacement,
     CPU-NEG-01 PASS (deux refus valides), budget CPU de T5 PASS dès qu'il existe.
   - T1 36 sur 36, T2 21 sur 21, T3 20 sur 20 ; LOCK-ST-01, LOCK-ST-02 et LOCK-OFF-01 PASS.

   FAIL valide, témoin mal jugé, signal différent, nouvel échec ou erreur technique : arrêt, diagnostic, rapport ;
   jamais de nouveau passage pour l'effacer, même après correction supposée. Mesure CPU non concluante sur le Mac :
   vérifier que rien d'autre ne tourne, puis nouveau passage ; trois passages au plus par commit, tous au registre ;
   au-delà, arrêt et rapport.
10. **État de référence du Mac.** Le premier passage porte sur le produit du verrou (`1d6adf52`, envoi 0). Ses échecs
    forment l'état de référence, attendu dans les 19 échecs connus. Un échec connu qui réussit sur le Mac est signalé,
    sans autre action. Un contrôle qui échoue, ou ne peut pas tourner tel quel, sur le Mac alors qu'il a réussi au
    n° 474 sur le même produit tient à la machine, pas à T5 : Codex le liste à part avec son message, ne modifie aucune
    liste ni aucun test, et continue ; le chef de projet le soumettra au propriétaire. Cette tolérance vaut pour cinq
    contrôles au plus, tous hors T1, T2, T3 et verrou ; au-delà, arrêt et rapport. Ensuite, aucun envoi ne doit
    ajouter d'échec à cet état de référence.
11. **Portée d'un relevé.** Il vaut pour tout commit dont les empreintes git de `source`, `plugin`, `ui`, `cmake`,
    `CMakeLists.txt` et `tests` sont celles du commit mesuré. Un commit de documents ou d'outils sous `tools/` ne
    demande donc pas de nouveau passage.
12. **Un passage par envoi, avant le push.** Commit local de l'envoi, passage sur ce commit, relevé et registre dans un
    second commit (documents seulement), puis un seul push. Aucune attente de GitHub.
13. **Envoi 0.** Le lanceur, le relevé et la déclaration forment un envoi d'outils et de documents : `source`,
    `plugin`, `ui`, `cmake`, `CMakeLists.txt` et `tests` y restent ceux de `beead34`. L'envoi 0 est conforme si son
    passage l'est. Le n° 474 reste au bilan avec ses deux mesures.
14. **Enchaînement.** Envoi 0 conforme : envoi 1 puis les suivants selon la phase 2, sans nouveau message, avec la
    même règle à chaque envoi ; là où la phase 2 demande le verdict d'ARCH-G4 avant l'envoi suivant, lire « passage
    Mac conforme ». Les motifs d'arrêt de la phase 2 restent en vigueur. Le chef de projet contrôle chaque relevé au
    rapport suivant ; un relevé qui ne tient pas annule la conformité de l'envoi concerné et de ceux qui s'appuient
    dessus.
15. **Déclaration.** Dans `docs/REMISE-EN-ORDRE-CI.md` : lieu du contrôle (le Mac, seul juge), avec les décisions de
    22 h 46 et de 23 h citées mot pour mot. Dans `T5-RAPPORT.md`, par envoi : numéro de passage, verdict, cas CPU non
    valides au premier essai, reprises, non concluants.
16. **Périmètre de l'étape C.** `tools/passage-mac/` (nouveau), `docs/TENSOR/PASSAGES-MAC/` (nouveau),
    `docs/REMISE-EN-ORDRE-CI.md`, `docs/TENSOR/T5-RAPPORT.md`. Rien sous `tests/`, aucun workflow, aucune option de
    compilation, aucun fichier du produit.
17. **Fin de T5.** Le dernier envoi se termine par un passage Mac conforme, puis viennent le rapport et le projet
    d'amendement du verrou. Le chef de projet proposera au propriétaire de lancer lui-même un passage avec le lanceur
    (contrôle indépendant). L'essai dans Reason (T6) demande toujours une autorisation distincte.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : étape C (lanceur, passage Mac de l'envoi 0), puis <envois T5 terminés>
Commits : <sha court> <titre>, …
Passages Mac : commit <sha court>, passage n° <n> sur <total lancés>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts> ; connus qui réussissent : <liste ou aucun>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Nouveaux résultats : <n> PASS sur 28 ; T3 : 20 sur 20 ; T2 : 21 sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

### Envoi 4 : correction de T5-CV-01 et tests de l'envoi en cours

**Constat du chef de projet, 16 décembre vers 1 h 35.** Rapport de 1 h 02 vérifié. Envois 0 à 3 conformes : arbres
publiés identiques aux arbres mesurés, 19 échecs connus et rien d'autre aux quatre relevés, 168 mesures CPU valides au
premier essai et recalculées, empreintes des archives conformes au registre, périmètre du plan respecté. Sont
acceptées la publication par le connecteur GitHub à arbres identiques et l'abréviation du dossier personnel dans les
relevés publics, archives intactes. Diagnostic de l'envoi 4 confirmé avec `curveValueAt` du moteur figé : sur 64
colonnes en bipolaire, les deux colonnes centrales valent 32 768 ; l'assertion de `tests/t5/Grid.cpp:560` contredit
le plan § 5.3 et le critère T5-CV-01.

**Décisions du propriétaire, 16 décembre vers 1 h 39** : « Oui, corriger ce test (Recommandé) » et « Corriger et
continuer (Recommandé) » (« Seulement si le test contredit le plan validé ou le moteur d'origine, texte cité à
l'appui. Refus gardé au registre. Je contrôle après coup et j'annule si besoin. La nuit n'est pas perdue. »).
Questions et portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

#### Message à coller dans Codex

```text
Décisions du 16 décembre vers 1 h 39, après vérification de Claude : envois 0
à 3 conformes. Tu peux corriger le test T5-CV-01, et corriger sans m'attendre
une autre erreur dans un test de l'envoi en cours, aux conditions écrites.

Fais git pull, puis lis « Envoi 4 : correction de T5-CV-01 et tests de l'envoi
en cours » à la fin de docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre, reprends les
envois et termine par le bloc « RAPPORT POUR CLAUDE ».
```

#### Correction de T5-CV-01

1. Seule l'assertion de décroissance stricte de `tests/t5/Grid.cpp` (ligne 560 au commit `7906079d`) change. Aucun
   fichier du produit n'est modifié pour elle ; le critère du plan § 8 reste entier.
2. La nouvelle vérification est au moins aussi exigeante que le plan : chaque colonne égale la valeur calculée à part
   par le témoin (centre 32 768, accrochage UNI 1/256 et BI 3/215 de la hauteur utile) ; décroissance stricte pour
   toute paire de colonnes successives, sauf celles dont les deux colonnes tombent dans la bande d'accrochage, qui
   valent alors exactement 32 768 ; en unipolaire, sur le même tracé, décroissance stricte sans aucune égalité. Une
   bande d'accrochage fausse, trop large, trop étroite ou appliquée à la mauvaise polarité, doit faire échouer le banc.
3. Le passage refusé `7906079d-1` reste au registre avec son archive. L'envoi 4 corrigé est un nouveau commit, avec
   son propre passage.
4. Déclaration dans `docs/REMISE-EN-ORDRE-CI.md` : fichier, ligne, ancienne et nouvelle assertion, texte du plan
   cité, décision de 1 h 39 citée mot pour mot.

#### Règle des tests de l'envoi en cours (jusqu'à la fin de T5)

5. **Champ.** Un banc écrit pour l'envoi en cours et jamais publié comme conforme. Tout le reste est intouchable et
   son échec impose l'arrêt comme avant : T1, T2, T3, verrou, contrôles historiques, bancs T5 des envois déjà publiés,
   juge CPU, barrière, `tests/expected_results.txt` hors ajouts du plan, `tests/known_failures.txt`, critères du § 8.
6. **Condition.** L'assertion en échec contredit une phrase du plan validé (`T5-PLAN.md`) ou le code du moteur figé
   (`source/tensor/`). Codex cite ce texte (fichier, paragraphe ou ligne). Sans texte à citer : arrêt et rapport.
7. **Correction.** Remplacer l'assertion par une vérification au moins aussi exigeante que le texte cité. Ne supprimer
   aucun contrôle, n'élargir aucune tolérance, ne rien retirer de la « condition de réussite » du critère.
8. **Erreur du produit.** Si l'échec vient du code nouveau de l'envoi en cours, Codex le corrige dans le périmètre du
   plan, sans arrêt. Si la correction demandait un fichier hors périmètre, ou un changement du plan : arrêt et rapport.
9. **Trace.** Chaque passage refusé reste au registre avec son archive ; l'envoi corrigé est un nouveau commit avec
   son propre passage. Au plus trois passages refusés par envoi ; au-delà, arrêt et rapport.
10. **Rapport.** Pour chaque correction de test : fichier, ligne, ancienne et nouvelle assertion, texte cité. Le chef
    de projet contrôle chacune au rapport suivant ; une correction qui ne tient pas annule la conformité de l'envoi et
    de ceux qui s'appuient dessus.
11. **Le reste de la règle du passage Mac ne change pas.** En particulier : FAIL valide de charge processeur, témoin
    mal jugé, signal différent, échec d'un contrôle déjà publié : arrêt, diagnostic, rapport.

**À porter au rapport de T5.** Le volet « sous RTSan » de T5-RT-01 (plan § 8 et § 9) n'a encore tourné nulle part :
ne pas le présenter comme acquis ; il sera traité avant la clôture du lot, sur décision du propriétaire.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois T5 terminés>
Commits : <sha court publié> <titre> (mesuré : <sha court local>), …
Passages Mac : commit <sha court>, passage n° <n>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte> ; refusés : <liste ou aucun>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Nouveaux résultats : <n> PASS sur 28 ; T3 : 20 sur 20 ; T2 : 21 sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Corrections de tests : <fichier:ligne, ancienne assertion, nouvelle assertion, texte cité> ou aucune
Corrections du produit après refus : <fichier, raison> ou aucune
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

### Envoi 6 : RP-GEST-01 et contrôles historiques oubliés par le plan § 9

**Constat du chef de projet, 16 décembre vers 6 h 45.** Rapport de 2 h 51 vérifié. Envois 4 et 5 conformes : six
empreintes du produit identiques entre commits mesurés et publiés, 19 échecs connus et rien d'autre aux deux relevés,
84 mesures CPU valides au premier essai et recalculées, périmètre du plan respecté. Correction de T5-CV-01 contrôlée :
conforme aux conditions de 1 h 39 et plus exigeante que l'assertion remplacée. L'arrêt pour RP-GEST-01 était
conforme à la règle. Constat sur le code : `tests/wrapper/R2PTests.cpp`, ligne 1128, repère la barre par
`t.count() == 3` ; avec quatre onglets, les deux gestes de la famille « onglets » deviendraient « onglets de page
introuvables ».

**Décision du propriétaire, 16 décembre vers 6 h 50** : « Oui, et pour tout oubli du même genre (Recommandé) »
(« Même ajustement minimal si un autre ancien contrôle oublié par le plan bute sur le quatrième onglet. Ses mesures et
ses exigences restent identiques. Je contrôle chaque cas après coup. Évite un nouvel arrêt. »). Question et portée
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

#### Message à coller dans Codex

```text
Décision du 16 décembre vers 6 h 50, après vérification de Claude : envois 4
et 5 conformes. Tu peux adapter le repérage des quatre onglets dans
RP-GEST-01, et faire le même ajustement minimal, sans m'attendre, pour tout
autre ancien contrôle oublié par le plan § 9, aux conditions écrites.

Fais git pull, puis lis « Envoi 6 : RP-GEST-01 et contrôles historiques
oubliés par le plan § 9 » à la fin de docs/TENSOR/CONSIGNE-CODEX-T5.md et la
fin de docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre, termine
les envois 6 et 7 et finis par le bloc « RAPPORT POUR CLAUDE ».
```

#### RP-GEST-01

1. Dans `tests/wrapper/R2PTests.cpp`, seul le repérage de la barre change : quatre onglets exactement, le premier
   toujours reconnu par « ui.bar.tab.performance ». Aucune autre ligne du contrôle.
2. Les deux gestes mesurés restent les mêmes, sur les mêmes onglets, avec les mêmes attentes (clic sur le deuxième
   onglet : espace 1 ; flèche droite : espace 2 ; retour par flèche gauche).
3. Le résultat attendu sur le Mac reste celui de l'état de référence : FAIL, 80 gestes, 31 familles, 1 écart
   (« ecran d'enveloppe : Glisser un point : temps et niveau »). Tout autre compte ou motif : arrêt et rapport. Les
   gestes de l'onglet TENSOR relèvent de T5-BAR-01, pas de ce contrôle.

#### Règle des contrôles historiques oubliés par le plan § 9 (jusqu'à la fin de T5)

4. **Champ.** Un contrôle historique absent de la liste du § 9 que le seul passage de trois à quatre onglets ou
   espaces empêche de tourner comme avant : repérage de la barre, borne de parcours, effectif ou table qui suppose
   trois. Pour un contrôle déjà listé au § 9, c'est le plan qui s'applique.
5. **Ajustement.** Le minimum pour que le contrôle retrouve la barre ou parcoure les quatre espaces, selon ce que le
   § 9 fait pour ses voisins. Ni suppression ni relâchement : aucune mesure retirée, aucun seuil, aucune attente,
   aucune tolérance modifiés ; le résultat reste émis une seule fois.
6. **Résultat inchangé.** Un contrôle qui réussissait réussit toujours. Un des 19 échecs connus garde son motif, ses
   comptes et ses dénominateurs historiques ; ce qu'il observe en plus sur TENSOR est rapporté à part. Si le résultat
   change autrement : arrêt et rapport.
7. **Hors champ, donc arrêt et rapport comme avant.** Tout changement d'un contrôle historique qui ne tient pas au
   seul nombre d'onglets ou d'espaces ; `tests/known_failures.txt`, la barrière, le juge CPU, les critères du § 8 ;
   tout échec nouveau d'un contrôle historique que cet ajustement ne suffit pas à expliquer.
8. **Trace.** Chaque ajustement est déclaré dans `docs/REMISE-EN-ORDRE-CI.md` avant le passage (fichier, ligne,
   ancien et nouveau code, raison, décision de 6 h 50 citée mot pour mot) et porté au rapport. Le chef de projet
   contrôle chaque cas au rapport suivant ; un ajustement qui ne tient pas annule la conformité de l'envoi.
9. **Le reste ne change pas** : règle du passage Mac, règle des tests de l'envoi en cours (1 h 39), périmètre du
   plan, volet RTSan de T5-RT-01 à ne pas présenter comme acquis.

**Pour information.** Sur GitHub, le n° 484 (envoi 5) montre BL-MEM-01 en échec (« apres 20 APPLY, 3 gardee(s) (2 au
plus) ») alors qu'il réussit sur le Mac au même envoi et sur GitHub à l'envoi 4. Aucune action demandée ; si ce
contrôle échouait sur le Mac, arrêt et rapport.

**Dossier de travail.** Le blocage des lectures du dossier Documents tient probablement à une demande d'accès du chef
de projet, qui n'y touchera plus. La reprise dans une copie indépendante à empreintes identiques est acceptée.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois T5 terminés>
Commits : <sha court publié> <titre> (mesuré : <sha court local>), …
Passages Mac : commit <sha court>, passage n° <n>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte> ; refusés : <liste ou aucun>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Nouveaux résultats : <n> PASS sur 28 ; T3 : 20 sur 20 ; T2 : 21 sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Ajustements de contrôles historiques hors § 9 : <fichier:ligne, ancien et nouveau code, résultat avant et après> ou aucun
Corrections de tests de l'envoi en cours : <fichier:ligne, ancienne assertion, nouvelle assertion, texte cité> ou aucune
Corrections du produit après refus : <fichier, raison> ou aucune
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

### Envoi 6 : défauts du code neuf révélés par les contrôles

**Constat du chef de projet, 16 décembre vers 7 h 30.** Rapport de 7 h 18 reçu ; rien de publié depuis `50c51e6`,
donc rien de vérifiable sur relevé à ce stade. Les quatre refus (WS-P13, TRK-MAP, T5-BAR-01, T5-LAY-01) correspondent
à des exigences écrites avant la mesure (plan § 4, § 8 et § 9) et désignent le code neuf de l'envoi 6. L'arrêt était
conforme à la lettre des consignes de 1 h 39 et de 6 h 50, qui ne distinguaient pas ce cas : la règle ci-dessous les
précise.

**Décision du propriétaire, 16 décembre vers 7 h 30** : « Corriger son code et continuer (Recommandé) » (« Les anciens
contrôles et leurs seuils ne changent pas : c'est le code neuf qui s'y plie. Même règle ensuite : Codex ne s'arrête
plus quand un contrôle trouve un défaut dans son code de l'envoi en cours. Je vérifie tout après coup. »). Question et
portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

#### Message à coller dans Codex

```text
Décision du 16 décembre vers 7 h 30, après lecture de Claude : corrige ton
code de l'envoi 6 et continue. Les anciens contrôles et leurs seuils ne
changent pas. Désormais, quand un contrôle trouve un défaut dans ton code de
l'envoi en cours, tu le corriges et tu continues sans m'attendre.

Fais git pull, puis lis « Envoi 6 : défauts du code neuf révélés par les
contrôles » à la fin de docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre, termine les
envois 6 et 7 et finis par le bloc « RAPPORT POUR CLAUDE ».
```

#### Envoi 6

1. Corriger dans le code de l'envoi 6 les deux défauts de disposition : la barre (UNDO et REDO à 50 px au moins,
   message d'état visible, à toutes les tailles et dans les deux états d'autorisation de la matrice du § 4) et la vue
   TENSOR (largeur de RATE, géométrie relevée par TRK-MAP). Respecter le plan § 4, notamment : réserver d'abord les
   largeurs de sécurité et de navigation, ne jamais réduire une police sous son minimum.
2. Compléter la préparation du banc T5-LAY-01 pour qu'il transmette l'état suspendu, comme l'exige la matrice
   « autorisé et suspendu » du § 4 : règle des tests de l'envoi en cours (1 h 39), texte du plan cité.
3. WS-P13, TRK-MAP et tout autre contrôle historique : aucune ligne modifiée au-delà des adaptations du § 9 et de
   l'ajustement de RP-GEST-01. Seuils et attentes inchangés.
4. Le passage refusé `9c86db48-1` reste au registre avec son archive. Nouveau commit, nouveau passage.

#### Règle des défauts du code neuf (jusqu'à la fin de T5)

5. **Champ.** Un passage Mac refusé parce qu'un contrôle, historique, T5 d'un envoi publié ou T5 de l'envoi en cours,
   échoue à cause du code du produit écrit pour l'envoi en cours et pas encore publié.
6. **Action.** Codex corrige ce code, dans le périmètre du plan, puis nouveau commit et nouveau passage. Pas d'arrêt.
7. **Intouchable.** Le contrôle qui a échoué, ses seuils, ses attentes, ses comptes ; `tests/known_failures.txt`, la
   barrière, le juge CPU, les critères du § 8. Un contrôle historique n'est jamais retouché pour faire passer le code
   neuf, hors adaptations du § 9 et ajustements de la décision de 6 h 50 (nombre d'onglets ou d'espaces seulement).
8. **Arrêt et rapport, comme avant,** si : la correction demande un fichier hors périmètre ou un changement du plan,
   d'un critère ou de la recette V1 ; deux exigences écrites se contredisent ; une police devrait passer sous son
   minimum ; un contrôle audio régresse (T1, T2, T3, verrou, signal différent, FAIL valide de charge processeur) ;
   l'échec vient d'un code déjà publié ; l'envoi compte trois passages refusés ; il y a un doute sur la cause.
9. **Trace.** Chaque passage refusé reste au registre avec son archive. Le rapport donne, par défaut corrigé : le
   contrôle, la valeur mesurée, la cause, les fichiers modifiés.
10. Cette règle précise le point 5 de la consigne de 1 h 39 et le point 7 de celle de 6 h 50. Le reste ne change pas.

#### Rapports et captures dans le dépôt

11. Le chef de projet ne lit ni `~/.codex` ni le dossier Documents. À chaque publication et à chaque arrêt, verser le
    rapport complet et le diagnostic dans `docs/TENSOR/T5-RAPPORT.md` ; un commit de documents seul est permis pendant
    un arrêt.
12. Verser les captures réelles de l'onglet TENSOR (PNG 1×, et 2× si disponible) dans `docs/TENSOR/T5-CAPTURES/`,
    nommées par commit mesuré, à chaque envoi qui change son aspect. La première dès la prochaine publication.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois T5 terminés>
Commits : <sha court publié> <titre> (mesuré : <sha court local>), …
Passages Mac : commit <sha court>, passage n° <n>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte> ; refusés : <liste ou aucun>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Nouveaux résultats : <n> PASS sur 28 ; T3 : 20 sur 20 ; T2 : 21 sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Défauts du code neuf corrigés après refus : <contrôle, valeur mesurée, cause, fichiers> ou aucun
Ajustements de contrôles historiques hors § 9 : <fichier:ligne, ancien et nouveau code, résultat avant et après> ou aucun
Corrections de tests de l'envoi en cours : <fichier:ligne, ancienne assertion, nouvelle assertion, texte cité> ou aucune
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Rapport complet et captures versés : <chemins dans le dépôt>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

### Fin de T5 : volet RTSan sur GitHub

**Constat du chef de projet, 16 décembre vers 8 h 50.** Rapport de 8 h 31 vérifié. Envois 6 et 7 conformes : six
empreintes identiques, 19 échecs connus et rien d'autre, 28 contrôles T5 sur 28, mesures CPU valides et recalculées.
Les conditions de réussite modifiées dans les 20 fichiers de `tests/wrapper/` ont été relues : toutes renforcées ou
étendues, aucune relâchée. Corrections après refus faites dans le produit seulement. Rapport et captures bien versés.

**Décisions du propriétaire, 16 décembre vers 9 h 02** : « Oui, je l'essaie maintenant (Recommandé) » pour l'essai
dans Reason (T6, commande donnée par le chef de projet, commit `96b36a4`) ; « Sur GitHub, en arrière-plan
(Recommandé) » pour RTSan (« Comme le plan le prévoyait. Codex ajoute ce test au passage GitHub ; personne ne
l'attend, je lis le résultat. Rien à installer sur votre Mac. »). Questions et portée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

#### Message à coller dans Codex

```text
Décisions du 16 décembre vers 9 h 05, après vérification de Claude : envois 6
et 7 conformes. Construis d'abord la version d'essai pour Reason et ouvre
l'installateur. Ensuite, le contrôle RTSan de T5-RT-01 se fait sur GitHub, en
arrière-plan, comme le plan le prévoyait.

Fais git pull, puis lis « Fin de T5 : volet RTSan sur GitHub » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

#### Volet RTSan

1. **Objet.** Faire tourner T5-RT-01 sous RTSan dans le job RealtimeSanitizer d'ARCH-G4, avec son témoin négatif
   obligatoire, comme le prévoient le plan § 8 et § 9. Rien d'autre.
2. **Périmètre.** `.github/workflows/arch-g4.yml` pour ce seul ajout, et, si le plan § 9 l'exige, la cible de
   contrôle sans JUCE sous `tests/t5/` et sa déclaration CMake. Aucun fichier de `source/`, `plugin/` ou `ui/`. Aucun
   autre job, aucune autre étape, aucun seuil modifiés ; aucun marqueur de saut.
3. **Passage Mac.** Si une des six empreintes du produit change (`tests`, `cmake`, `CMakeLists.txt`), passage Mac
   conforme avant publication, comme pour tout envoi. Si seul le workflow change, pas de passage.
4. **Résultat.** Personne n'attend GitHub. Dès que le job a tourné, porter au rapport son numéro, son verdict et les
   lignes du journal RTSan (T5-RT-01 et témoin). Un témoin négatif qui ne détecte rien, ou une alerte RTSan sur le
   code de T5 : ne rien corriger, rapport au chef de projet.
5. **Machines de GitHub.** Un job annulé faute de machine se relance ; ce n'est pas un échec.
6. **Essai privé d'abord, lancé par Codex** (message du propriétaire de 9 h 05 : « Toutes ces actions doivent être
   faites par codex »). Avant le volet RTSan, dans la copie `~/DEV/SUBDESTRUCKT` du propriétaire :
   `cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=96b36a4b610c4a5367341244fb34bacf7fd1e407`.
   Ne rien lancer d'autre pendant cette construction, et aucun passage Mac avant sa fin. Si le script s'arrête,
   rapporter son message sans le contourner. Quand l'installateur s'ouvre, le dire au propriétaire en une phrase :
   c'est lui qui ferme Reason, suit l'installateur et saisit son mot de passe. Codex ne clique pas dans l'installateur,
   ne saisit aucun mot de passe et ne juge pas l'onglet à sa place. Porter au rapport le dossier `essai-96b36a4-…`,
   la version affichée et le verdict de pluginval.
7. **Hors de ce travail.** L'amendement du verrou (§ 11 proposé) n'est pas validé : la référence reste `1d6adf52`.
   Aucune autre modification du produit sans nouvelle demande du propriétaire.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : essai privé construit (dossier, version, pluginval), puis volet RTSan de T5-RT-01 ajouté au passage GitHub
Commits : <sha court publié> <titre>
Fichiers modifiés : <liste>
Passage Mac : <sans objet, ou commit, verdict, archive et SHA-256>
GitHub : ARCH-G4 n° <N>, job RealtimeSanitizer <verdict> ; T5-RT-01 sous RTSan <verdict> ; témoin négatif <verdict>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

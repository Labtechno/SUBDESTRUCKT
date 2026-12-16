# TENSOR — lot T5b, interrupteur TENSOR ON/OFF : consigne pour Codex

Rédigée par Claude, chef de projet, le 16 décembre 2026 vers 10 h 05. Décisions du propriétaire recopiées dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md), section « fonctionnement sans TENSOR, validation de T5, interrupteur
TENSOR (lot T5b) ».

## Situation

- T5 est validé : nouvelle référence du verrou, `source/` et `plugin/` du commit `c76bf80` (§ 11 de
  [V1-DSP-FINAL-LOCK.md](../V1-DSP-FINAL-LOCK.md)).
- Aujourd'hui TENSOR n'a pas d'interrupteur : une mémoire remplie joue dès la lecture de l'hôte, et on le fait taire en
  choisissant une mémoire vide. Le propriétaire veut un bouton TENSOR ON/OFF.
- L'essai dans Reason (T6) n'est pas encore fait. Un installateur de `96b36a4` est ouvert sur le Mac : ne pas le fermer,
  ne pas cliquer dedans.

## Ce que le propriétaire a décidé (vers 10 h 01 et 10 h 02)

1. Un interrupteur TENSOR ON/OFF, préparé maintenant, **plan d'abord** : aucun code avant l'approbation du plan.
2. **OFF par défaut** dans un nouveau morceau : TENSOR ne joue jamais tant qu'on ne l'allume pas, même avec une mémoire
   remplie.
3. **Sur OFF, TENSOR n'influe plus du tout sur le son** : aucune note TENSOR, et ses quatre sources TENSOR A à D au
   repos.
4. **Pilotable depuis l'hôte** : réglage automatisable (automation de Reason, ou câble CV par le Programmer du
   conteneur VST).

Restent inchangés : le clavier et les notes de l'hôte jouent SUBDESTRUCKT en toutes circonstances ; le RANDOM sonore,
Init, les presets et les banques ne touchent jamais TENSOR, donc jamais son interrupteur (règle R2) ; TENSOR et son
interrupteur s'enregistrent avec le morceau, pas avec les presets.

## Message à coller dans Codex

```text
Nouveau lot T5b, décidé le 16 décembre vers 10 h 02 après vérification de
Claude : T5 est validé (nouvelle référence c76bf80). Prépare le plan d'un
interrupteur TENSOR ON/OFF, OFF par défaut, qui coupe notes et courbes, et
pilotable depuis Reason. Plan seulement : aucun code avant mon accord.

Fais git pull, puis lis docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

## Le plan attendu : `docs/TENSOR/T5B-PLAN.md`

Un seul commit de documents (pas de passage Mac nécessaire : aucune des six empreintes du produit ne change). Contenu :

1. **Comportement exact**, transition par transition, au bloc près :
   - ON vers OFF pendant la lecture : la note TENSOR tenue est relâchée proprement (aucune note suspendue, aucun clic
     audible au-delà de ce que fait déjà un relâchement ordinaire) ; une note du clavier tenue continue ; les sources
     TENSOR A à D rejoignent leur valeur de repos (dire laquelle, en UNI et en BI, et si le retour est immédiat ou
     lissé, en s'appuyant sur ce que fait déjà le moteur).
   - OFF vers ON pendant la lecture : reprise à la position de l'hôte, comme une reprise de transport ordinaire du
     moteur figé ; pas de rafale de notes de rattrapage.
   - Sur OFF : l'horloge et la position continuent-elles d'avancer, pour qu'un ON reprenne en place ? Proposer, avec la
     raison.
   - RUN local, RESYNC, Panic, suspension d'autonomie, export, copie et collage de mémoires, édition de l'onglet : effet
     de l'interrupteur sur chacun.
   - L'affichage sur OFF (lecture, tête, valeurs des courbes) : ce qui reste visible et ce qui indique l'état coupé.
2. **Réglage** : identifiant stable proposé (préfixe `tensor.`), nom exposé à l'hôte (« TENSOR … », comme les 46
   autres), type, défaut OFF, automatisable, enregistré avec le projet. Position dans la liste des paramètres : à la fin,
   pour que les automations et les liaisons Programmer existantes ne changent pas d'indice ; le démontrer.
3. **Format d'état** : version écrite, lecture des états v1 à v9 existants. **Question à poser au propriétaire** dans le
   rapport : un morceau enregistré avant T5b avec une mémoire TENSOR remplie se rouvre-t-il OFF (le nouveau défaut) ou
   ON (comme il jouait) ? Donner la recommandation et sa raison, sans trancher.
4. **Identité du son**, à prouver par des critères écrits avant la mesure :
   - OFF, mémoires remplies et courbes reliées par la MATRIX : son identique au bit près au même morceau sans TENSOR
     (mêmes notes de clavier et d'hôte).
   - ON : son identique au bit près à `c76bf80` sur les scènes de T5-R1-01 et sur une scène qui joue.
   - Défaut (OFF, mémoires vides) : identique au bit près à `755d9a5`, comme T5-R1-01.
5. **Interface** : emplacement proposé dans l'onglet, cohérent avec la maquette V1 validée (sans la changer ailleurs),
   texte, aspect ON et OFF, comportement à toutes les tailles de la matrice du plan T5 § 4, aide FR et EN, ordre de Tab.
   Joindre une maquette ou une capture de la proposition : **l'appréciation de l'image appartient au propriétaire**,
   qui choisira.
6. **Fichiers** : liste fermée, par fichier et fonction, comme le plan T5 (S.., P.., U.., tests). Toute modification de
   `source/` et `plugin/` sera autorisée, ou non, à l'approbation du plan (verrou § 11).
7. **Contrôles** : nouveaux critères T5B-… écrits avant la mesure (identité du son ci-dessus, transitions, automation,
   R2, enregistrement, interface, aide, temps réel sans allocation, charge processeur dans les limites existantes).
   **Liste exhaustive des contrôles existants touchés** par le passage de 781 à 782 paramètres et de 7 à 8
   automatisables (comptes, tables, inventaires, empreintes), avec pour chacun l'ancienne et la nouvelle attente, sur
   le modèle du plan T5 § 9. Aucun seuil abaissé, aucun critère retiré, `tests/known_failures.txt` intouché.
8. **Envois prévus** et durée estimée de chaque envoi, passages Mac compris.
9. **Questions pour le propriétaire**, chacune fermée, 2 à 4 options, l'option conseillée en premier avec
   « (Recommandé) », sauf pour les choix d'aspect (emplacement, texte, couleur), présentés sans recommandation.

## Règles

- AGENTS.md sans assouplissement. Plan seulement dans ce message : aucun fichier hors `docs/TENSOR/T5B-PLAN.md` (et
  une maquette éventuelle sous `docs/TENSOR/T5B-MAQUETTE/`).
- Les règles de travail adoptées pendant T5 (tests de l'envoi en cours, 1 h 39 ; contrôles oubliés par le plan, 6 h 50 ;
  défauts du code neuf, 7 h 30) valaient « jusqu'à la fin de T5 ». Leur reconduction pour T5b sera proposée au
  propriétaire avec l'approbation du plan.
- Le Mac est occupé par un installateur ouvert : aucun passage Mac n'est nécessaire pour ce plan.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : plan T5b rédigé
Commit : <sha court> <titre>
Fichiers : <liste>
Résumé du comportement proposé : <3 lignes>
Fichiers du produit prévus : source/ <n>, plugin/ <n>, ui/ <n>, tests <n>
Contrôles existants touchés : <nombre> identifiants dans <nombre> fichiers
Envois prévus : <nombre>, durée estimée <heures>
Questions pour le propriétaire : <liste>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

## Phase 2 : le code (feu vert du 16 décembre vers 11 h)

**Constat du chef de projet, vers 10 h 59.** Plan `6a28fb1` relu : conforme aux décisions de 10 h 01–02 et aux cinq
réponses recueillies pendant la rédaction (recopiées dans DECISIONS.md). Maquette regardée.

**Décisions du propriétaire, vers 11 h** : « Oui, selon ce plan (Recommandé) » et « Oui, les reconduire (Recommandé) ».

### Message à coller dans Codex

```text
Feu vert du 16 décembre vers 11 h, après relecture de Claude : code T5b selon
ton plan 6a28fb1, et les trois règles de correction de T5 sont reconduites aux
conditions de ton § 10.

Fais git pull, puis lis « Phase 2 : le code » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Enchaîne les trois envois sans
m'attendre si tout est conforme et termine par le bloc « RAPPORT POUR CLAUDE ».
```

### Règles

1. **Périmètre** : celui de `T5B-PLAN.md` (`6a28fb1`), et rien d'autre. `source/` S01–S10, `plugin/` P01–P02,
   `ui/` U01–U05, tests et outils des § 7 et 8, ajouts à `arch-g4.yml` du § 8. Tout fichier ou toute fonction hors de
   cette liste : arrêt et rapport. `source/tensor/`, `source/dsp/`, `tests/known_failures.txt`,
   `tools/check_results.sh` intouchés.
2. **Contrôle** : passage Mac conforme avant chaque publication (étape C de T5, avec les ajouts du plan § 8) ;
   `T5B-RAPPORT.md` et captures `T5B-CAPTURES/` versés à chaque publication et à chaque arrêt. GitHub tourne à chaque
   envoi, lu pour information.
3. **Règles de correction reconduites** (plan § 10, question 2) : banc neuf de l'envoi en cours, contrôle oublié par
   le seul passage à 782 paramètres ou 8 automatisables, défaut du produit neuf non publié. Chaque cas déclaré avant le
   passage et porté au rapport. Arrêt dans tous les cas listés par le plan (troisième refus d'un envoi, doute,
   contradiction, extension, minimum typographique, produit déjà publié, régression audio, FAIL CPU valide, témoin mal
   jugé, différence de signal).
4. **Transitoire** : si le retour immédiat d'une modulation à la coupure crée un saut au-delà du relâchement ordinaire
   (plan § 6.1), arrêt et rapport avant tout lissage : l'écoute appartient au propriétaire.
5. **Mac** : un installateur de `96b36a4` peut rester ouvert ou être utilisé par le propriétaire ; ne pas le toucher.
   Si le propriétaire utilise le Mac pendant une mesure, la mesure non concluante se refait selon la règle.
6. **Hors de ce travail** : T6 (Reason), installation, nouvelle référence du verrou.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois T5b terminés>
Commits : <sha court publié> <titre> (mesuré : <sha court local>), …
Passages Mac : commit <sha court>, passage n° <n>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte> ; refusés : <liste ou aucun>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Nouveaux résultats : T5B <n> sur 17 ; T5 28 sur 28 ; T3 20 sur 20 ; T2 21 sur 21 ; T1 36 sur 36 ; verrou 3 sur 3
Corrections sous les règles reconduites : <règle, fichier:ligne, avant, après, texte cité> ou aucune
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Rapport et captures versés : <chemins>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

## Envoi 2 : étude du fondu (décision du 16 décembre vers 12 h 26)

**Constat du chef de projet.** Envoi 1 vérifié et conforme. Arrêt de l'envoi 2 conforme à la règle 4. Le saut vient de
la disparition immédiate de l'atténuation portée par la liaison ; la suppression physique d'une liaison en pleine
lecture fait déjà le même saut dans T5.

**Décision du propriétaire** : « Étudier un fondu court (Recommandé) » (« Codex propose d'abord 2 ou 3 durées avec de
courts extraits audio, que vous écoutez sur votre téléphone. Vous choisissez, puis il code. Environ 1 h de plus avant
de reprendre. »).

### Message à coller dans Codex

```text
Décision du 16 décembre vers 12 h 26, après vérification de Claude : envoi 1
conforme. Étudie sur document un fondu court à la coupure et au retour de
TENSOR, avec 2 ou 3 durées et de courts extraits audio que j'écouterai sur mon
téléphone. Aucun code de produit avant mon choix.

Fais git pull, puis lis « Envoi 2 : étude du fondu » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Cadre de l'étude (réponse à la question de Codex au chef de projet)

1. **Champ du fondu.** Seulement les contributions des liaisons dont la Source ou le Via est TENSOR A à D, au moment
   d'une bascule ON vers OFF et OFF vers ON (étudier les deux sens). Ne changent pas : la coupure des notes (Note Off
   d'origine TENSOR et relâchement ordinaire, immédiats), la suppression manuelle d'une liaison, le jeu des courbes
   pendant ON, tout le reste du son.
2. **Forme.** Une durée fixe, en millisecondes, convertie en échantillons par une règle d'arrondi écrite ; une forme
   écrite (linéaire ou autre, justifiée) ; aucune durée variable ni adaptative. Dire où se ferait le fondu dans les
   fichiers déjà autorisés (S05–S10) ; tout fichier en plus du périmètre approuvé doit être signalé comme tel.
3. **Exigences inchangées.** T5B-DEFAULT-01, T5B-OFF-01 (OFF dès le début du rendu, sans bascule : identité au bit près
   avec le même morceau sans liaison TENSOR) et T5B-ON-01 (ON identique au bit près à `c76bf80`) restent tels quels. Le
   contrôle du transitoire garde son seuil : le plus grand saut entre échantillons voisins autour de la bascule ne doit
   pas dépasser celui du relâchement ordinaire correspondant. Les limites CPU et l'absence d'allocation en temps réel
   restent les mêmes.
4. **Exigence remplacée, à proposer.** Seule l'identité au bit près avec la suppression physique **dès l'échantillon de
   la bascule** change. Proposer son remplacement : (a) pendant le fondu, la contribution de chaque liaison suit
   exactement la courbe attendue, calculée à part par le banc, jusqu'à +0 exact (ou depuis +0 au retour) ; (b) à la fin
   du fondu, plus aucune contribution, et des valeurs de destination identiques à celles du témoin sans liaison ; (c)
   pour le signal audio après le fondu, le critère le plus strict tenable, justifié (par exemple identité une fois les
   mémoires du son écoulées). Ce remplacement sera inscrit dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` et
   `docs/REMISE-EN-ORDRE-CI.md` avec la décision du propriétaire, après son choix.
5. **Extraits audio** dans `docs/TENSOR/T5B-FONDU/` : WAV stéréo 48 kHz, 24 bits, 1 à 2 secondes chacun, sans
   normalisation ni écrêtage, noms clairs en français. Pour la scène de mesure et pour au moins une scène musicale (un
   des presets du corpus, courbe vers le volume puis vers une autre destination audible) : relâchement ordinaire de
   référence, coupure nette actuelle, puis chaque durée proposée. Moins de 3 Mo au total. Rendus avec le code local de
   l'envoi 2, non publié : préciser l'empreinte de l'arbre local utilisé.
6. **Document** `docs/TENSOR/T5B-FONDU.md` : mesures des sauts pour chaque durée et chaque cas des 32 comparaisons,
   coût CPU estimé, effet sur les témoins, critères remplacés proposés (point 4), fichiers concernés, temps de reprise
   estimé. **Question au propriétaire** : la durée, présentée sans recommandation (choix d'écoute), en indiquant la plus
   courte qui passe le contrôle du transitoire ; l'option « coupure nette » reste proposée.
7. **Envoi** : un seul commit de documents et d'extraits ; six empreintes du produit inchangées, donc pas de passage
   Mac. Puis arrêt et rapport. Reprise du code de l'envoi 2 seulement après le choix du propriétaire et la relecture du
   chef de projet.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : étude du fondu
Commit : <sha court> <titre>
Durées étudiées : <liste> ; plus courte qui passe le transitoire : <durée>
Extraits : <liste des fichiers>
Critère remplacé proposé : <résumé>
Fichiers du produit concernés : <liste, et hors périmètre éventuel>
Questions pour le propriétaire : <liste>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

## Envoi 2 : reprise avec le fondu de 5 ms (décisions du 16 décembre vers 14 h 04)

**Constat du chef de projet.** Étude `1626737` vérifiée : documents et extraits seulement, empreintes du produit
inchangées ; mesures des WAV recalculées à part et cohérentes avec l'étude.

**Décisions du propriétaire** : « Fondu de 5 ms » ; « Oui, autoriser (Recommandé) » pour `Engine::renderSegment`.
Questions et portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Décisions du 16 décembre vers 14 h 04, après vérification de Claude : fondu de
5 ms, et Engine::renderSegment ajoutée au périmètre pour ce seul fondu. Reprends
l'envoi 2 puis l'envoi 3, sans m'attendre si tout est conforme.

Fais git pull, puis lis « Envoi 2 : reprise avec le fondu de 5 ms » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Règles de la reprise

1. **Fondu** : 5 ms, `N = max(1, floor(F × 5 / 1000 + 0,5))`, forme quintique et comportement exactement comme écrits
   dans `T5B-FONDU.md` (« Ce qui changerait pendant la bascule »), dans les deux sens, bascule inverse comprise.
2. **Critère remplacé, déclaré avant toute adaptation** : dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` (l'attente
   antérieure : identité au bit près avec le retrait physique dès l'échantillon de la bascule) et dans
   `docs/REMISE-EN-ORDRE-CI.md` (la remplaçante : points 1 à 4 de « Proposition de remplacement du critère »), avec les
   deux décisions de 12 h 26 et de 14 h 04 citées mot pour mot depuis DECISIONS.md. Rien d'autre n'est retiré ni
   abaissé : seuil du transitoire, T5B-DEFAULT-01, T5B-OFF-01, T5B-ON-01, CPU, temps réel et RTSan inchangés. La
   contre-épreuve de coupure nette reste un témoin du banc.
3. **Périmètre** : celui du plan `6a28fb1`, plus `Engine::renderSegment` pour le seul fondu (suite à la fréquence hôte
   pour la part en transition, avant la garde DC et le limiteur ; chemin ordinaire inchangé hors transition). Toute
   autre fonction ou tout autre fichier hors liste : arrêt et rapport.
4. **Le reste ne change pas** : phase 2 (règles 1 à 6), règles de correction reconduites, passage Mac conforme avant
   chaque publication, `T5B-RAPPORT.md` et captures à chaque publication et à chaque arrêt. Joindre au rapport de
   l'envoi 2 la mesure du transitoire à 5 ms sur le produit réel (et non plus en simulation), pour les 32 cas dans
   chaque sens.
5. **Écoute** : si le fondu réel s'écarte de l'étude (saut au-dessus du seuil, ou effet audible autre que celui des
   extraits), arrêt et rapport avec un nouvel extrait.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois T5b terminés>
Commits : <sha court publié> <titre> (mesuré : <sha court local>), …
Passages Mac : commit <sha court>, passage n° <n>, <verdict>, durée <min>, archive <nom> SHA-256 <empreinte> ; refusés : <liste ou aucun>
Barrière sur le Mac : <nombre> échecs, tous dans l'état de référence : <oui ou liste des écarts>
Mesures CPU sur le Mac : <cas non valides au premier essai> / <reprises> / <non concluants> ; témoin <verdict>
Transitoire à 5 ms sur le produit : coupure <n>/32, retour <n>/32, plus grand rapport au relâchement ordinaire <valeur>
Nouveaux résultats : T5B <n> sur 17 ; T5 28 sur 28 ; T3 20 sur 20 ; T2 21 sur 21 ; T1 36 sur 36 ; verrou 3 sur 3
Corrections sous les règles reconduites : <règle, fichier:ligne, avant, après, texte cité> ou aucune
Critère remplacé : <lignes ajoutées aux deux registres>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Rapport et captures versés : <chemins>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

## Témoins historiques à mettre sur ON (décision du 16 décembre vers 14 h 16)

**Décision du propriétaire** : « Oui, et tout cas identique (Recommandé) » (« Même ajout d'une ligne ON au départ pour
tout ancien test oublié du même genre, avec résultat identique à avant. Je contrôle chaque cas après coup. Évite
d'autres arrêts. »). Question et portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Décision du 16 décembre vers 14 h 16, après vérification de Claude : ajoute la
mise sur ON dans probeTensorMatrix, et fais le même ajout sans m'attendre pour
tout ancien test du même genre, aux conditions écrites. Reprends les envois 2
et 3.

Fais git pull, puis lis « Témoins historiques à mettre sur ON » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Conditions

1. **`probeTensorMatrix`** (`tests/wrapper/R2OTests.cpp`) : `rig.set(ParamId::TensorEnabled, 1.0f);` après la ligne
   6838, et rien d'autre dans la fonction.
2. **Même genre** : un contrôle historique absent du § 7 dont le scénario faisait jouer TENSOR implicitement sous T5
   (mémoire remplie, liaison TENSOR, lecture ou état écrit qui en dépend), et que le seul défaut OFF fait échouer.
3. **Ajout permis** : une seule mise sur ON explicite au début de la préparation du scénario, avant son premier bloc,
   hors du comptage des gestes, des notifications et de l'historique, comme le prévoit le § 7 (« Activer »). Aucune
   autre ligne, aucune assertion, aucun seuil, aucun format attendu, aucune donnée d'entrée modifiés. Les témoins qui
   doivent rester sans TENSOR restent au défaut.
4. **Résultat identique** : le résultat et son message restent identiques à ceux du relevé `2f701b81-1`. Sinon, ou si
   l'ajout ne suffit pas, arrêt et rapport.
5. **Trace** : déclaration avant le passage dans `docs/REMISE-EN-ORDRE-CI.md` (fichier, fonction, ligne, identifiant du
   résultat, raison, décision de 14 h 16 citée mot pour mot) et liste au rapport. Le chef de projet contrôle chaque cas
   au rapport suivant ; un ajout qui ne tient pas annule la conformité de l'envoi.
6. **Le reste ne change pas** : règles de la reprise de 14 h 04, de la phase 2 et règles de correction reconduites.

## Écarts d'arrondi du code neuf (décision du 16 décembre vers 14 h 46)

**Constat du chef de projet.** Rapport `63e361b` vérifié : documents seuls, empreintes du produit inchangées. Arrêt
conforme au § 10 du plan. Le fondu de 5 ms passe le contrôle du transitoire dans les 68 cas ; l'écart est un arrondi
(2⁻⁴², 2 valeurs sur 856 064), dont la cause probable est un ordre d'opérations du moteur différent de l'arithmétique
écrite dans `T5B-FONDU.md`.

**Décision du propriétaire** : « Oui, et cas identiques (Recommandé) » (« Si un autre écart du même genre apparaît dans
son code neuf, Codex le corrige de la même façon sans s'arrêter. Le contrôle ne bouge jamais, l'identité exacte reste
exigée, je vérifie après coup. »). Question et portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Décision du 16 décembre vers 14 h 46, après vérification de Claude : remets le
calcul du gain en transition dans l'ordre écrit dans l'étude, sans toucher au
banc ni au témoin, et corrige de la même façon tout écart d'arrondi du même
genre dans ton code neuf. Reprends les envois 2 et 3.

Fais git pull, puis lis « Écarts d'arrondi du code neuf » à la fin de
docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Conditions

1. **Correction** : dans le seul code neuf de l'envoi 2 (périmètre déjà ouvert, `Engine::renderSegment` comprise),
   aligner le calcul du produit sur l'arithmétique écrite dans `T5B-FONDU.md` (ordre des opérations, double, sans
   contraction flottante). Le banc `tests/t5b/Audio.cpp`, le témoin indépendant, les fenêtres, la durée et toutes les
   exigences restent inchangés : c'est le produit qui rejoint la spécification, jamais l'inverse.
2. **Vérification** : de nouveau les 32 cas dans chaque sens, les 4 notes seules, les deux fenêtres et l'identité
   float32 complète, puis les autres contrôles de l'envoi.
3. **Même genre** (sans arrêt, jusqu'à la fin de T5b) : un écart limité à l'arrondi (exports PCM 24 bits identiques,
   aucun saut ni différence audible), dans du code écrit pour l'envoi en cours et non publié, dont la cause est un ordre
   d'opérations qui s'écarte de l'arithmétique écrite dans le plan ou l'étude. Correction de la même façon ; si
   l'identité exacte n'est pas obtenue après la correction, ou si la cause est autre : arrêt et rapport.
4. **Trace** : le premier refus reste au rapport et à ses archives ; chaque correction est portée au rapport (fichier,
   lignes, ancien et nouvel ordre, texte de l'étude cité).
5. **`probeTensorMatrix`** : comparer, comme prévu, les lignes complètes de MO3-MSG-01 et T2-UI-01 au relevé
   `2f701b81-1` ; tout écart de message impose l'arrêt.
6. **Le reste ne change pas.**

## Garde DC historique : diagnostic, puis alignement du témoin (décision du 16 décembre vers 15 h 01)

**Constat du chef de projet.** Rapports `a513336` et `333fd12` vérifiés : documents et tracés seuls, empreintes du
produit inchangées, arrêts conformes. L'écart de 2⁻⁴² à l'échantillon 8 488 résiste à la correction de l'ordre du gain
(14 h 46) et à l'interdiction des fusions dans le calcul neuf du fondu (14 h 53). Piste restante : la garde DC
historique (`source/dsp/Envelope.h`, lignes 117 à 120) est compilée dans le produit avec `fmadd`, comme dans l'objet de
`c76bf80`, alors que la garde du témoin calcule sans fusion. L'étude demande au banc d'appliquer « la garde DC native à
5 Hz avec son historique complet sur chaque canal » (`T5B-FONDU.md`, « Gain ») : si la garde du témoin s'en écarte,
c'est le témoin qu'il faut corriger, jamais le produit. Le diagnostic sur copie proposé par Codex est autorisé par le
chef de projet : il reste dans le périmètre de T5b et ne modifie rien.

**Décision du propriétaire** : « Oui, si c'est prouvé (Recommandé) » (« Codex continue seul si la preuve est complète.
Sinon, il s'arrête. Le calcul neuf du fondu reste vérifié indépendamment ; je contrôle la preuve après coup. »).
Question et portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Décision du 16 décembre vers 15 h 01, après relecture de Claude : fais le
diagnostic de la garde DC sur une copie, sans rien modifier. Si la preuve est
complète, aligne la seule garde du témoin sur le calcul historique figé, puis
reprends les envois 2 et 3. Sinon, arrête-toi et fais ton rapport.

Fais git pull, puis lis « Garde DC historique : diagnostic, puis alignement du
témoin » à la fin de docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Conditions

1. **Copie séparée.** Le diagnostic se fait dans une copie de travail distincte de l'arbre de l'envoi 2. Pendant le
   diagnostic, rien ne change : produit, `source/`, `plugin/`, banc, témoin, seuils, barrière.
2. **Relevé depuis l'échantillon 0.** Sur le cas en échec (coupure, source B vers le gain, 44,1 kHz), à chaque
   échantillon et sur chaque canal, pour le produit et pour le témoin : entrée de la garde, états `x1` et `y1`, sortie
   en double et sortie float32, en hexadécimal exact. Indiquer le premier échantillon où une valeur diffère, et à quel
   étage. Sur tous les cas comparés au témoin (68 attendus), comparer aussi les entrées de la garde du produit et du
   témoin depuis l'échantillon 0 : nombre de valeurs identiques, premier écart éventuel.
3. **Trois calculs de la garde sur la suite d'entrées du produit**, avec le coefficient `r` calculé comme dans
   `DcGuard::setup` : (A) la classe `DcGuard` de `source/dsp/Envelope.h`, compilée seule avec exactement le compilateur
   et les options de l'objet moteur du produit, avec un relevé `otool` qui montre le même `fmadd` que l'objet de
   `c76bf80` ; (B) `y = std::fma(r, y1, x - x1)` ; (C) `y = (x - x1) + (r * y1)`, sans contraction.
4. **Preuve complète** si et seulement si ces quatre points sont vrais :
   a. `git diff --exit-code c76bf80 -- source/dsp/` ne montre aucune différence ;
   b. les entrées de la garde du produit et du témoin sont identiques au bit près depuis l'échantillon 0, sur tous les
      cas comparés ;
   c. (A) et (B) sont identiques au bit près à chaque échantillon (états et sorties) et égaux à la garde du produit ;
   d. (C) est identique au bit près à la garde du témoin, et l'écart s'explique : avec (B), le témoin donne
      `0x363782e5` à 8 488 sur les deux canaux.
5. **Alignement, seulement si le point 4 est complet.** Dans le témoin, remplacer le seul calcul de la sortie de la
   garde par la forme (B), avec un commentaire qui cite `source/dsp/Envelope.h` ligne 119, le verrou `c76bf80` et cette
   décision. Rien d'autre ne change dans le témoin : son fondu, son retrait des liaisons, l'ordre de ses autres calculs
   et ses options de compilation restent indépendants du produit. Aucune autre partie du produit n'est recopiée dans le
   témoin, et le témoin n'est jamais ajusté sur une sortie du candidat : sa référence est la garde figée (A). Fenêtres,
   durée, seuils et exigence d'identité float32 inchangés.
6. **Vérification, puis reprise.** De nouveau les 32 cas dans chaque sens, les 4 notes seules, les deux fenêtres et
   l'identité float32 complète sur tous les cas, puis les autres contrôles de l'envoi (dont `probeTensorMatrix`) et le
   passage Mac. Ensuite l'envoi 3, comme prévu.
7. **Trace et preuves.** Déclarer l'adaptation dans `docs/REMISE-EN-ORDRE-CI.md` (fichier, ligne, raison : reproduction
   exacte de la garde native exigée par l'étude ; aucun critère abaissé) et ajouter à `T5B-FONDU.md`, sous le point 3,
   une note datée qui renvoie à cette section. Verser dans `docs/TENSOR/T5B-GARDE-DC/` le programme du diagnostic, ses
   options de compilation exactes, le relevé complet du cas en échec (TSV compressé, hexadécimal) et les extraits
   `otool` ; garder les relevés de tous les cas dans `outputs/`, avec leurs SHA-256 au rapport. Publier ces preuves
   (documents seulement) dès qu'elles sont prêtes, sans attendre la relecture du chef de projet pour continuer.
8. **Arrêt et rapport** si un point de 4 manque, si l'identité exacte n'est pas obtenue sur tous les cas après
   l'alignement, ou si la cause est autre. Seule exception, déjà prévue : un écart d'ordre des calculs dans le code neuf
   du produit relève de la règle de 14 h 46 (correction sans arrêt).
9. **Le reste ne change pas.**

## UI04-DECO et cas identiques du § 7 à mettre sur ON (décision du 16 décembre vers 15 h 43)

**Constat du chef de projet.** Rapports `0444c47` et `27a1885` vérifiés : documents, preuves et captures seuls,
empreintes du produit inchangées. Preuve de la garde DC recalculée de façon indépendante sur les 28 672 lignes de la
scène en échec : les quatre conditions sont réunies, l'alignement de la garde du témoin est accepté. Arrêt sur
UI04-DECO conforme : contrôle cité au § 7.4, hors de la règle de 14 h 16. Les corrections des bancs neufs (CC123,
Gate) relèvent de la règle 3 de la phase 2 ; elles seront relues avec le code à la publication, comme les déclarations
de `REMISE-EN-ORDRE-CI.md` (lignes 594 à 609) et les ajouts aux outils du passage (§ 8 du plan : juge, seuils et listes
historiques intacts).

**Décision du propriétaire** : « Oui, et tout cas identique (Recommandé) » (« Même ajout sans arrêt pour un autre ancien
test qui échouerait pour cette seule raison, avec un résultat identique à avant. Évite un nouvel arrêt pendant le
passage complet. Je contrôle chaque cas après coup. »). Question et portée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Décision du 16 décembre vers 15 h 43, après vérification de Claude : la preuve
de la garde DC est acceptée. Ajoute la mise sur ON au départ de
testUi04Operations, sans toucher à ses assertions, et fais de même sans
t'arrêter pour tout ancien contrôle du § 7 qui échouerait pour cette seule
raison. Reprends les envois 2 et 3.

Fais git pull, puis lis « UI04-DECO et cas identiques du § 7 à mettre sur ON »
à la fin de docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Conditions

1. **UI04-DECO.** Ajouter seulement la mise sur ON proposée par Codex (`TensorEnabled` à 1 par le paramètre, avant
   tout geste du scénario) au départ de `testUi04Operations`. Assertions de focus et de présence inchangées. Lignes
   complètes de UI04-DECO et UI04-OPS identiques au relevé `2f701b81-1`, fin de ligne comprise ; compteur TENSOR des
   commandes non reliées revenu à 0.
2. **Cas identiques, sans arrêt, jusqu'à la fin de T5b** : un contrôle historique cité au § 7 pour lequel le plan ne
   prévoit pas « activer », si ces quatre points sont vrais :
   a. son scénario faisait jouer TENSOR implicitement sous T5 ;
   b. son échec s'explique entièrement par un comportement d'OFF écrit dans le plan (passage cité au rapport) ;
   c. la correction est une seule mise sur ON explicite au début de sa préparation, avant son premier bloc et hors du
      comptage des gestes ; aucune assertion, borne, seuil ni ligne du produit ne change ;
   d. sa ligne de résultat et son message sont identiques au relevé `2f701b81-1`, fin de ligne comprise, hormis les
      seuls dénominateurs dont le § 7.4 prévoit le relevé avant et après.
3. **Trace.** Chaque cas est déclaré dans `docs/REMISE-EN-ORDRE-CI.md` (fichier, ligne, raison) et porté au rapport,
   avec le passage du plan cité et la comparaison des lignes (octets et SHA-256).
4. **Arrêt et rapport** si un point de 2 manque : échec qu'aucun comportement d'OFF écrit dans le plan n'explique,
   mise sur ON insuffisante, ligne ou message différents.
5. **Le reste ne change pas.**

## Fin de T5b : nouvelle référence et installateur d'essai (décisions du 16 décembre vers 16 h 41)

**Constat du chef de projet.** Clôture vérifiée : passage `3399766d-1` conforme (barrière, résultats et CPU
recalculés), arbre publié de `d1f7f359` identique à l'arbre mesuré, archive conforme au registre, sept lignes
historiques identiques, 17 fichiers du produit autorisés, zones intouchables inchangées. Détail dans `DECISIONS.md`.

**Décisions du propriétaire** : « Oui, valider T5b (Recommandé) » ; « Nouvel installateur (Recommandé) ». Questions et
portée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Le verrou passe à `d1f7f359` (§ 12 de
`V1-DSP-FINAL-LOCK.md`).

### Message à coller dans Codex

```text
Décisions du 16 décembre vers 16 h 41, après vérification de Claude : T5b est
validé, la nouvelle référence du verrou est d1f7f359 (§ 12). Construis le
nouvel installateur d'essai privé de d1f7f359, sans le publier ni l'installer,
puis relève le contrôle RTSan de GitHub quand il aura tourné.

Fais git pull, puis lis « Fin de T5b : nouvelle référence et installateur
d'essai » à la fin de docs/TENSOR/CONSIGNE-CODEX-T5B.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

### Conditions

1. **Essai privé.** Dans la copie `~/DEV/SUBDESTRUCKT` du propriétaire :
   `cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=d1f7f359bf415ade71debae4099a4f5a0cb0eb84`.
   Ne rien lancer d'autre pendant la construction. Si le script s'arrête, rapporter son message sans le contourner.
2. **Installateur.** L'ancien installateur de `96b36a4` n'est plus utilisé : ne pas le toucher, le propriétaire le
   ferme. Quand le nouveau s'ouvre, le dire au propriétaire en une phrase : c'est lui qui ferme Reason, suit
   l'installateur et saisit son mot de passe. Codex ne clique pas dans l'installateur, ne saisit aucun mot de passe et
   ne juge pas l'onglet à sa place. Rien n'est publié ni diffusé.
3. **Rapport.** Dossier `essai-d1f7f35-…`, version affichée, verdict de pluginval (rigueur 10) et SHA-256 du VST3 de
   l'essai.
4. **RTSan.** Quand ARCH-G4 a tourné sur la tête de la branche, porter au rapport son numéro, le verdict du job
   RealtimeSanitizer et les lignes de T5B-RT-01, T5-RT-01, G-18rt et du témoin G-18rt-neg. Personne ne l'attend. Alerte
   RTSan ou témoin muet : ne rien corriger, rapport au chef de projet. Un job annulé faute de machine se relance.
5. **Hors de ce travail.** Aucune modification de `source/`, `plugin/`, `ui/` ni des tests, donc aucun passage Mac.
   T6 (recette dans Reason) commence après l'installation, sur décision du propriétaire.

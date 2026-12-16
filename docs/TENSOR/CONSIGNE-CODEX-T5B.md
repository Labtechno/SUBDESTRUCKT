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

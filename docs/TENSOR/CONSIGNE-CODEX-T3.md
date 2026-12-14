# Consigne Codex — lot T3 du chantier TENSOR, phase 1 : le plan

**14 décembre 2026. Rédigée par Claude, chef de projet.** Autorisation du propriétaire vers 18 h 03 : « Oui, plan
d'abord (Recommandé) » (« Codex rédige le plan, je le relis, vous donnez le feu vert avant le code. »), recopiée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Cadrage : [CADRAGE-2026-12-14.md](CADRAGE-2026-12-14.md). Lot T2
terminé : [rapport](T2-RAPPORT.md). **Nouvelle référence du verrou** : arbre `source/` de `b1042494`
([§ 9](../V1-DSP-FINAL-LOCK.md)), validée le même jour vers 18 h 03.

## Message à coller dans Codex

```text
Lot T3 du chantier TENSOR, phase 1 : le plan seulement, autorisé par moi le
14 décembre vers 18 h 03. Dépôt Labtechno/SUBDESTRUCKT, branche
feature/arch-g4-full-development (jamais main).

Fais git pull, puis relis AGENTS.md (nouvelle référence du verrou : b1042494),
docs/TENSOR/CADRAGE-2026-12-14.md et docs/TENSOR/CONSIGNE-CODEX-T3.md.

Rédige docs/TENSOR/T3-PLAN.md : chaque changement prévu dans source/, plugin/
et ui/, les tests et leurs critères, et mes questions éventuelles. Aucun code
et aucune modification de source/, plugin/, tests/ ou ui/ dans cette phase.
Termine par le bloc « RAPPORT POUR CLAUDE ».
```

## 1. Autorisé maintenant, et après

- **Phase 1, maintenant** : rédiger `docs/TENSOR/T3-PLAN.md`, et rien d'autre dans le dépôt. Les essais restent hors
  du dépôt.
- **Phase 2, plus tard** : le code, seulement après relecture du plan par Claude et feu vert explicite du propriétaire.
  Le verrou ne sera levé que pour les changements listés dans le plan approuvé.
- Questions au propriétaire : par questionnaire, comme pour T2. Reproduis ses réponses mot pour mot dans le plan ;
  Claude les recopie dans `DECISIONS.md`.

## 2. Ce que T3 doit faire

D'après le cadrage et les décisions du 14 décembre : réglages de TENSOR en paramètres, réglage « Pattern »
automatisable (décision B), sauvegarde des patterns et des réglages avec le morceau et jamais dans un preset
(décisions C), RANDOM et ALTER propres à TENSOR, Undo, et les deux RANDOM séparés dans les deux sens. Critères R2 à R5
du cadrage, R1 maintenu, R4 pour les tirages, R8 pour le temps réel.

**Pas dans T3** : l'onglet et ses gestes (T4 et T5), la recette physique R7 et l'essai des entrées CV de Reason (T6),
TENSION et HARVEST, toute sortie MIDI ou CV, toute transposition par le clavier.

## 3. Points que le plan doit trancher

1. **Liste exacte des paramètres** : les réglages qui portent une étiquette d'automatisation dans
   `re/TENSOR/motherboard_def.lua` de la référence `54d6786` (environ 45 : politique, mutation, graine et son mode,
   division, swing et ses interrupteurs, resync, réglages des quatre courbes, sorties). Pour chacun : nom anglais
   (EC-29), plage, pas, valeur par défaut, identifiant stable ajouté en fin de table (`tools/gen_params.py`, ajout
   seulement), groupe `tensor`, `randomizable = false`. Ce qui n'est pas automatisable dans TENSOR ne l'est pas ici.
   Représentation de la graine de 32 bits, justifiée.
2. **Réglage « Pattern »** : valeurs A1 à B8, valeur par défaut, moment où un changement prend effet (comparer avec le
   comportement des sélecteurs natifs de TENSOR dans Reason), rapport avec la mémoire éditée (EDIT relève de T5).
3. **Sauvegarde avec le morceau** : les 16 mémoires et les réglages, y compris les réglages de composition non
   automatisables, dans une section propre au projet, sur le modèle de `instance`, jamais écrite dans un preset. Un
   chargement de preset, Init, un changement de banque ou le RANDOM ne modifient ni les paramètres `tensor.*` ni les
   données de TENSOR. Règle de version : une version plus récente n'est écrite que si le projet contient des données
   TENSOR différentes des valeurs par défaut, comme pour v6, v7 et v8 ; refus propre par l'ancien lecteur.
4. **RANDOM et ALTER de TENSOR** : RANDOM V6 et ALTER V3, leurs portées (ALL, KEYS, GATE, CV A à D) et réglages, à
   partir des fonctions de la copie figée ; comportement de référence `TENSOR.cpp` (`performRandomV6`,
   `performAlterV3`, contrôle de portée, enregistrement de la composition). Mêmes tirages que la référence pour les mêmes
   entrées (R4).
5. **Copier/Coller d'une mémoire** : logique dans T3 ou dans T5, à proposer.
6. **Undo** : opérations de TENSOR annulables (édition, RANDOM, ALTER, collage…), granularité, et rapport avec l'Undo des
   opérations de son de SUBDESTRUCKT.
7. **Isolement dans les deux sens** : R2 (Randomize, Mutate, Evolve, Random contextuel, banque, Init et preset laissent
   TENSOR intact : paramètres `tensor.*`, mémoires, graines, réglages de composition) et R3 (RANDOM, ALTER, Reset et
   graine de TENSOR laissent intacts les paramètres, liaisons et banque du son). Décisions A et Q3 toujours tenues.
8. **Temps réel** : les opérations de composition se font hors du traitement audio ; passage des nouvelles données au
   moteur sans allocation ni verrou dans l'audio (R8, RealtimeSanitizer).
9. **Effets visibles** : la liste d'automatisation de Reason gagne les nouveaux paramètres. Lister les tests touchés par
   le nombre de paramètres (UI04-INV, LBL-TABLE, nomenclature, etc.) et l'adaptation prévue, à déclarer sans abaisser
   aucun critère. Aucun onglet ni commande nouvelle dans T3.
10. **R1 maintenu** : TENSOR par défaut, le son reste identique au bit près à `1a04954` sur les rendus de T2.
11. **Tests** : critères écrits avant la mesure pour R2 à R5, R4, le réglage « Pattern », l'Undo et R8 ; nouveaux
    identifiants dans `tests/expected_results.txt`.
12. **Amendement du verrou, en projet** : chaque changement prévu dans `source/` et `plugin/` par rapport à
    `b1042494` (fichier, fonction, changement, raison, test).
13. **Sous-étapes** : découpage du code en envois successifs, chacun avec son verdict de CI.
14. **Questions pour le propriétaire** : seulement les choix fonctionnels que le cadrage ne règle pas. Questions
    fermées, 2 à 4 options, la conseillée en premier avec « (Recommandé) », compréhensibles sans connaissance technique.

## 4. Livrable et rapport

- `docs/TENSOR/T3-PLAN.md` : résumé de cinq lignes pour le propriétaire, tableau des changements prévus, tests et
  critères, projet d'amendement du verrou, sous-étapes, risques, questions et réponses du propriétaire.
- Envoi des documents seuls selon AGENTS.md, avec un passage de CI réellement lancé.
- Termine ta réponse par ce bloc, que le propriétaire recopiera tel quel à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : plan T3 rédigé (docs/TENSOR/T3-PLAN.md), aucun code
Commits : <sha court> <titre>
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Changements prévus : <nombre> dans source/, <nombre> dans plugin/, <nombre> dans ui/, <nombre> tests touchés
Décisions du propriétaire reçues : <citations exactes, ou aucune>
Questions pour le propriétaire : <nombre, et une ligne chacune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : relecture du plan par Claude, puis feu vert du propriétaire
```

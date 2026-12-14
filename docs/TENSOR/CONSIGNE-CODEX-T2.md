# Consigne Codex — lot T2 du chantier TENSOR, phase 1 : le plan

**14 décembre 2026. Rédigée par Claude, chef de projet.** Autorisation du propriétaire vers 11 h 57 : « Oui, plan
d'abord (Recommandé) » (« Codex liste chaque changement du cœur et de plugin/, je vérifie, vous donnez le feu vert avant
le code. »), recopiée dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Cadrage :
[CADRAGE-2026-12-14.md](CADRAGE-2026-12-14.md). Lot T1 terminé : [rapport](T1-RAPPORT.md).

## Message à coller dans Codex

```text
Lot T2 du chantier TENSOR, phase 1 : le plan seulement, autorisé par moi le
14 décembre. Dépôt Labtechno/SUBDESTRUCKT, branche
feature/arch-g4-full-development (jamais main).

Fais git pull, puis relis AGENTS.md, docs/TENSOR/CADRAGE-2026-12-14.md et
docs/TENSOR/CONSIGNE-CODEX-T2.md.

Rédige docs/TENSOR/T2-PLAN.md : chaque changement prévu dans source/ et
plugin/, les tests et leurs critères, et mes questions éventuelles. Aucun code
et aucune modification de source/, plugin/, tests/ ou ui/ dans cette phase.
Termine par le bloc « RAPPORT POUR CLAUDE ».
```

## 1. Autorisé maintenant, et après

- **Phase 1, maintenant** : rédiger `docs/TENSOR/T2-PLAN.md`, et rien d'autre dans le dépôt. Les essais de
  lecture ou les prototypes restent hors du dépôt et ne sont pas versés.
- **Phase 2, plus tard** : le code, seulement après la relecture du plan par Claude et le feu vert explicite du
  propriétaire. Le verrou du DSP ne sera levé que pour les changements listés dans le plan approuvé.

## 2. Ce que T2 doit faire

D'après le cadrage : TENSOR suit la lecture de l'hôte ou son RUN local, ses notes jouent les voix de SUBDESTRUCKT avec
le clavier, et ses courbes deviennent les sources TENSOR A à TENSOR D de la MATRIX. Critères R1, R6, R7 et R8, plus la
décision A (§ 3, point 6).

**Pas dans T2**, réservé à T3 : réglages `tensor.*` en paramètres, réglage « Pattern » automatisable, sauvegarde des
patterns et des réglages, RANDOM et ALTER de TENSOR, Undo. L'onglet relève de T4 et T5. Sans interface ni sauvegarde,
TENSOR reste vide dans le plugin : ses patterns par défaut ne sont que des silences, ce qui garantit R1. Les tests le font
jouer avec des patterns d'essai.

## 3. Points que le plan doit trancher

1. **Copie figée** : `source/tensor/` n'est jamais modifié ; le code d'intégration va dans de nouveaux fichiers hors de
   ce dossier.
2. **Blocs de 64 échantillons** : TENSOR calcule par lots de 64 ; les blocs de l'hôte varient. Report du reste d'un
   bloc à l'autre, changement de fréquence d'échantillonnage, précision des notes documentée.
3. **Transport** : champs nécessaires (lecture, position, tempo, début de mesure, signature, boucle), ce que Reason
   transmet vraiment à un VST3 et le repli s'il manque une information ; règle ARCH-G4.3 (transport inconnu jamais
   assimilé à un arrêt) ; rendu hors temps réel ; RUN local sans interface (dans T2, par les tests seulement) ; notes de
   TENSOR relâchées à l'arrêt et au Reset.
4. **Notes** : origine marquée pour qu'une note du clavier ne coupe pas une note de TENSOR de même hauteur, et
   inversement ; Gate Level vers vélocité ; Gate Length vers durée ; Tie transmis en legato selon `voice.mode` et
   `voice.priority` ; vol de voix entre clavier et TENSOR ; All Notes Off, All Sound Off et panique ; mode Drone ;
   pédale de maintien.
5. **Sources de la MATRIX** : noms persistants `tensor.a` à `tensor.d` ajoutés en fin de liste ; libellés en anglais
   (EC-29). TENSOR règle UNI ou BI courbe par courbe, alors que la polarité d'une source est fixe aujourd'hui
   (`modSourceBipolar`) : proposer une solution. Valeur de la source quand TENSOR est arrêté, et quand OUTPUT est OFF.
6. **Décision A dès T2** (« Non, jamais », 14 décembre) : dès leur ajout, Randomize, Mutate, Evolve et le Random
   contextuel ne créent, ne modifient ni ne retirent aucune liaison dont la source est TENSOR A à D. Repérer tous les
   endroits concernés (au moins `randomModLinks` et `randomTopologyLinks` dans `PresetOps.cpp`, les tableaux `possible`
   et `used` de `RandomContext.cpp`) et prévoir les tests.
7. **Liaisons sauvegardées** : une liaison partant de TENSOR A à D, dans un preset ou un projet, se relit à
   l'identique. Une version plus récente de l'état n'est écrite que si une telle liaison existe, sur le principe de v6 et
   v7. Tests de compatibilité.
8. **Effets visibles** : les 4 sources apparaissent dans les menus et listes de la MATRIX (libellés, bulles d'aide,
   nomenclature). Lister chaque test d'interface touché (MX-*, RP-TXT-01, inventaires, etc.), avec l'adaptation prévue,
   à déclarer sans abaisser aucun critère. Aucune autre modification de l'interface.
9. **Calcul** : `source/tensor/Sequencer.cpp` compilé avec `-ffp-contract=off` et `-fno-fast-math` dans le cœur, sans
   changer les options des autres fichiers.
10. **Temps réel** : aucune allocation ni verrou dans le traitement audio ; objets TENSOR préalloués ; chemin TENSOR
    couvert par RealtimeSanitizer ; coût CPU mesuré, avec un budget proposé.
11. **R1, défini avant le code** : liste des rendus de référence (presets, scénarios, avec notes du clavier, hors temps
    réel), comparés au bit près entre `b4d73b8` et le résultat de T2, TENSOR vide.
12. **Tests** : critères écrits avant la mesure pour R1, R6, R7, R8, la décision A et les liaisons sauvegardées ;
    nouveaux identifiants dans `tests/expected_results.txt`.
13. **Amendement du verrou, en projet** : sur le modèle de `docs/V1-DSP-LOCK-AMENDEMENTS.md`, chaque changement prévu
    dans `source/` et `plugin/` (fichier, fonction, changement, raison, test qui le couvre).
14. **Sous-étapes** : découpage du code en envois successifs, chacun avec son verdict de CI.
15. **Questions pour le propriétaire** : seulement les choix fonctionnels que le cadrage ne règle pas. Questions fermées
    de 2 à 4 options, la conseillée en premier avec « (Recommandé) », compréhensibles sans connaissance technique.

## 4. Livrable et rapport

- `docs/TENSOR/T2-PLAN.md` : résumé de cinq lignes pour le propriétaire, tableau des changements prévus, tests et
  critères, projet d'amendement du verrou, sous-étapes, risques, questions pour le propriétaire.
- Envoi des documents seuls selon AGENTS.md, avec un passage de CI réellement lancé.
- Termine ta réponse par ce bloc, que le propriétaire recopiera tel quel à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : plan T2 rédigé (docs/TENSOR/T2-PLAN.md), aucun code
Commits : <sha court> <titre>
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Changements prévus : <nombre> dans source/, <nombre> dans plugin/, <nombre> tests d'interface touchés
Questions pour le propriétaire : <nombre, et une ligne chacune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : relecture du plan par Claude, puis feu vert du propriétaire
```

## Phase 2 : le code

**Feu vert du propriétaire, 14 décembre vers 13 h 39** : « Feu vert (Recommandé) » (« Verrou levé pour ces seuls
changements ; Codex s'arrête au moindre écart. »), après relecture et approbation du plan par Claude. Décisions
recopiées dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

### Message à coller dans Codex

```text
Feu vert pour le code de T2 (chantier TENSOR), donné par moi le 14 décembre
vers 13 h 39. Branche feature/arch-g4-full-development (jamais main).

Fais git pull, puis lis la section « Phase 2 » de
docs/TENSOR/CONSIGNE-CODEX-T2.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md.

Code exactement le plan docs/TENSOR/T2-PLAN.md (commit d4933c0), dans l'ordre
de ses 5 envois, chacun vérifié par la CI avant le suivant. Pour toute
extension du plan, arrête-toi et demande. Termine par le bloc
« RAPPORT POUR CLAUDE ».
```

### Périmètre limitatif

Le plan `docs/TENSOR/T2-PLAN.md` au commit `d4933c0` fait foi :

- `source/` : changements S01 à S14 ; `plugin/` : P01 et P02. `source/tensor/` reste identique à la référence T1.
- `ui/` : seulement les modifications de la section « Conséquences visibles » (menus et listes de la MATRIX, famille
  du réseau, étendue UNI/BI, relevé de télémétrie) et la seule entrée de bulle `ui.mx.source`, avec le texte validé mot
  pour mot :
  - anglais : « Modulation sources include MIDI, envelopes, LFOs, random signals, chaos, macros, followers, Y2
    envelopes and TENSOR A to D. »
  - français : « Les sources de modulation comprennent le MIDI, les enveloppes, les LFO, les signaux aléatoires, le
    chaos, les macros, les suiveurs, les enveloppes Y2 et TENSOR A à D. »
- Tests : les 21 nouveaux résultats du plan et les 16 adaptations listées, chacune déclarée dans
  `docs/REMISE-EN-ORDRE-CI.md` dans l'envoi correspondant ; `CMakeLists.txt`, `cmake/` et workflows comme décrit dans
  le plan. `tests/known_failures.txt` intouché, aucun critère abaissé, aucun point d'entrée local versé.

**Décisions à respecter** : A et Q3 (aucune liaison avec TENSOR en Source ou en Via créée, modifiée ou retirée par le
RANDOM) ; Q1 (clavier prioritaire à attaque simultanée en Last) ; Q2 (pédale réservée au clavier) ; C (aucune donnée de
séquence dans un preset, seules les liaisons de la MATRIX y figurent) ; une seule voix (aucune deuxième voix).

**Hors de ce feu vert** : la recette physique dans Reason sur le Mac (sonde de transport, R7) se fera plus tard, avec
l'accord du propriétaire ; tout ce qui relève de T3 à T6.

### Déroulement et rapport

- Les 5 envois du plan, dans l'ordre. Pour chacun : message de commit contrôlé, synchronisation, envoi, verdict
  d'ARCH-G4 (et de R2-B2 s'il est lancé) avant le suivant. Si tout est conforme, enchaîne sans attendre.
- Arrête-toi et écris le bloc ci-dessous **dès** qu'un nouvel échec apparaît, qu'un critère n'est pas tenu, qu'une
  information de Reason manque, ou que le plan devrait être étendu. Signale à part toute occurrence de BL-FLUID-01.
- Après chaque envoi, une ligne d'avancement pour le propriétaire suffit.
- À l'envoi 5 : `docs/TENSOR/T2-RAPPORT.md`, qui rapproche chaque ligne du plan de son commit, de son diff et de ses
  résultats, et le **projet d'amendement du verrou** sur le modèle de `docs/V1-DSP-LOCK-AMENDEMENTS.md`. La référence
  du verrou ne change qu'après la validation du propriétaire.

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <envois terminés, une ligne chacun>
Commits : <sha court> <titre>, …
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun> ; R2-B2 n° <N>
Nouveaux résultats : <n> PASS sur 21 ; T1 : 36 sur 36 ; verrou : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le propriétaire : <ou aucune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

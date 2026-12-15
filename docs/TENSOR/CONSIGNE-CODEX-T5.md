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

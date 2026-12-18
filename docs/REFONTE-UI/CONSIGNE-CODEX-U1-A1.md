# Refonte de l'interface — lot U1, envoi A1 : renommage des enveloppes, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 15 h 48. Décisions du propriétaire recopiées mot pour mot
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Décisions du propriétaire (vers 15 h 45)

| Question | Réponse | Conséquence |
|---|---|---|
| Feu vert A1 | « Oui, feu vert A1 (Recommandé) » | Envoi A1 seulement : plan § 7, [FICHIERS](U1-PLAN/FICHIERS.md), § 11 A (ligne A1 · N) |
| Q9b, vérification des anciens morceaux | « On se moque des anciens morceaux » | Pas de vérification dédiée aux anciens morceaux (réouverture, automation enregistrée) ; voir ci-dessous |
| F8, captation pour les écrans d'onde | « Oui, l'autoriser (Recommandé) » | Pour les pages A2 à A4 : les écrans d'onde de SOUND DESIGN peuvent allumer eux-mêmes la demande de captation existante (`netScopeWanted`, comme PERFORMANCE), seulement quand ils sont visibles ; son inchangé ; coût mesuré dans les limites habituelles. **Rien à faire en A1.** |

Rappel des décisions du 18 décembre (1 h – 2 h) : ENV WT, ENV FM, ENV AUX1 et ENV AUX2 deviennent ENV 1, ENV 2, ENV 3 et
ENV 4, **partout** (« Oui, partout », « ENV 1 · 2 · 3 · 4 », « Partout (Recommandé) ») ; AMP ne change pas.

## Ce que couvre A1

- Les **noms affichés seulement** : les 52 noms de paramètres et les quatre noms de sources du § 7 du plan, dans le cœur,
  et partout où ils s'affichent (y compris textes d'aide déjà existants), selon la liste fermée de
  [FICHIERS](U1-PLAN/FICHIERS.md). Dans `source/`, rien d'autre que ces noms.
- **Identifiants inchangés** : indices, identifiants stables, identifiants VST3, ordre, plages, défauts, automatisation.
  C'est ce qui garde presets et morceaux lisibles. Aucun changement de format d'état.
- **Vérification** : la liste renommée complète, plus la preuve que, face à `537aa8b4`, seuls ces 52 + 4 noms diffèrent
  (même nombre de paramètres, 782, mêmes identifiants, même son au bit près). Les empreintes de listes de noms utilisées
  par les contrôles existants sont mises à jour par adaptation **déclarée** dans `docs/REMISE-EN-ORDRE-CI.md`, sans
  abaisser aucun critère. Le contrôle de réouverture d'anciens morceaux prévu par le plan pour A1 n'est pas exigé
  (réponse du propriétaire) ; les contrôles historiques qui relisent d'anciens états restent tels quels.
- **Pas de page** : aucune nouvelle vue, aucun changement de taille de fenêtre.

## Verrou et rapport

`source/` change : rapport distinct `docs/REFONTE-UI/U1-A1-RAPPORT.md`, une phrase simple en tête, et **proposition** de
§ 14 du verrou ; le propriétaire le validera à part. `plugin/` : zéro fichier ; s'il en fallait un, arrête-toi et
demande. Passage Mac conforme avant l'envoi.

## Règles

Celles d'[AGENTS.md](../../AGENTS.md), sans les assouplir : critères écrits avant la mesure ; aucun critère abaissé ;
`tests/known_failures.txt` intouché ; aucune validation inventée ; contrôle du message de commit ; pas de marqueur de
saut de CI ; pas d'envoi forcé ; rien vers `main` ; identité de commit de `586b6184`.

## À rapprocher

Écart signalé dans ton rapport A0 : 84 sélections SOUND DESIGN dans le plan (§ 10), 85 dans l'annexe CONTROLES.
Donne le bon compte et corrige le document fautif avec l'envoi A1.

## Rapport attendu

Bloc « RAPPORT POUR CLAUDE » : SHA, fichiers touchés, liste des 56 noms changés, preuve des identifiants et du son,
adaptations déclarées, passage Mac, proposition de § 14, compte 84 / 85.

## Complément du 18 décembre vers 15 h 51 : deux tests historiques

Décision du propriétaire : « Oui, adapter (Recommandé) ». `tests/t5b/Editor.cpp` s'ajoute à la liste fermée de A1,
**pour ces deux seules adaptations**, déclarées dans `docs/REMISE-EN-ORDRE-CI.md` :

1. **T5B-HELP-01** (`helpTest`) : vérifier l'ancienne empreinte sur l'ancien contenu et la nouvelle sur le nouveau, plus
   la preuve que la différence entre les deux fichiers d'aide (CSV et table) se limite aux occurrences renommées
   (60 titres et l'aide ENGINEERING), tout le reste identique à l'octet près ; le contrôle de `tensor.enabled` inchangé.
2. **T5B-HOST-01** (`hosted`, `host`) : vérifier séparément les 52 noms anciens et nouveaux, puis l'identité de toutes
   les autres données des deux VST3 (indices, identifiants, valeurs par défaut, crans, automatisation, ordre).

Les aides et la table sont modifiées **en place, nom par nom** ; ne pas relancer le générateur historique (il omet 16
entrées et change deux textes FM). Aucun autre test historique modifié ; s'il en faut un autre, arrête-toi et rapporte.
Corrige aussi le compte du plan : 85 sélections SOUND DESIGN, 103 contextes.

## Complément du 18 décembre vers 16 h 29 : LBL-TABLE, T5-BIND-01 et règle pour la suite

Décisions du propriétaire : « Oui, adapter (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- `tests/wrapper/R2B2Tests.cpp` (LBL-TABLE) et `tests/t5/Main.cpp` (T5-BIND-01) s'ajoutent à la liste fermée : ancienne
  empreinte sur l'ancien contenu, nouvelle sur le nouveau, preuve que seuls les noms d'enveloppes diffèrent ; pour les
  images, dessins à légendes identiques avant puis après, **tolérance zéro pixel gardée**.
- **Règle pour la suite de A1** : un ancien contrôle qui échoue **uniquement** à cause des noms ENV 1 à 4 est adapté de la
  même façon sans t'arrêter, déclaré dans `docs/REMISE-EN-ORDRE-CI.md` et listé dans le rapport. Tout autre écart (son,
  identifiant, seuil, autre texte, autre fichier) : arrêt et rapport, comme avant.

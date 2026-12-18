# Refonte de l'interface — lot U1, envoi A0 : préparer les vérifications, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 14 h 43. Décisions du propriétaire recopiées mot pour mot
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Décisions du propriétaire (vers 14 h 42)

| Question | Réponse | Conséquence |
|---|---|---|
| Feu vert A0 | « Oui, feu vert A0 (Recommandé) » | Envoi A0 seulement, tel que décrit dans le [plan](U1-PLAN.md), § 11 A (ligne A0 · R) |
| Q8, relecture des bulles d'aide | « Avec chaque page (Recommandé) » | Les bulles FR et EN de chaque page sont soumises au propriétaire juste avant le codage de cette page ; pas en A0 |
| Q9c, bilan des nouveaux contrôles | « Même bilan, comptés à part (Recommandé) » | Un seul bilan : les 340 contrôles historiques de l'interface et les nouveaux contrôles U1 comptés séparément ; une absence d'un ancien contrôle se voit même si tous les nouveaux réussissent |

## Ce que couvre A0

D'après le plan (§ 2, § 10 et § 11 A, ligne A0 · R) et les choix du propriétaire :

- Prouver sur copie les accès de lecture W1, W4, F8, L3 et M1 du § 2, et ceux du lot moteur 1 par la télémétrie (référence
  § 13 du verrou, `537aa8b4`) ; comparer les chemins audio ; lever les impossibilités, ou les rapporter.
- Préparer les parcours et le bilan unique des contrôles (Q9c), avec les dénominateurs transitoires calculés avant le
  passage.
- Morceau témoin et contrôle d'absence de changement à l'ouverture.

**Rien de visible pour le propriétaire** : aucune nouvelle vue publiée, aucune page, aucun changement de taille de
fenêtre (il viendra avec les pages). Pas de `plugin/`. Pas de `source/` : `git diff 537aa8b4 -- source/ plugin/` doit
rester vide. Si une preuve exige de toucher `source/`, `plugin/` ou de publier une vue, arrête-toi et rapporte.

## Règles

Celles d'[AGENTS.md](../../AGENTS.md), sans les assouplir : critères écrits avant la mesure ; aucun critère abaissé ;
toute adaptation déclarée dans `docs/REMISE-EN-ORDRE-CI.md` ; aucun retrait sans décision citée ;
`tests/known_failures.txt` et `tests/expected_results.txt` intouchés sauf décision ; passage Mac conforme avant l'envoi ;
contrôle du message de commit ; pas de marqueur de saut de CI ; pas d'envoi forcé ; rien vers `main` ; identité de
commit de `586b6184`.

## Rapport attendu

Rapport court `docs/REFONTE-UI/U1-A0-RAPPORT.md`, une phrase simple en tête ; bloc « RAPPORT POUR CLAUDE » : SHA,
fichiers touchés, accès prouvés ou impossibles, bilan (anciens et nouveaux comptés à part), passage Mac, questions.

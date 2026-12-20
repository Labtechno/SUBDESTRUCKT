# Étape 3 — trajets de la scène : code autorisé (TRAJETS T1 puis T2)

Rédigée par Claude, chef de projet, le 20 décembre 2026 vers 10 h 55. Décisions mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Feu vert et réponses du § 8

« Oui, enchaîner les 2 livraisons (Recommandé) » pour `docs/REFONTE-UI/TRAJETS-PLAN.md` au commit `fc2e3956`.
Q1 « Additionner : +0,70 (Recommandé) » ; Q2 « Elle s'immobilise (Recommandé) » ; Q3 « Non, pas pour l'instant
(Recommandé) » ; Q4 « À vitesse régulière (Recommandé) » ; Q5 « Oui, dans le preset et le morceau (Recommandé) » ;
Q6 « Oui, il repart (Recommandé) ». Le scénario recommandé des §§ 2 à 7 s'applique sans mise à jour.

**Verrou levé pour les seuls fichiers de la liste fermée du § 5** et les pièces documentaires nommées. Référence du verrou
inchangée (§ 15, `29cea2ad`) jusqu'à l'adoption séparée après l'essai du propriétaire.

## Déroulement

1. `git pull --rebase` (ton commit du plan passe au-dessus des notes de Claude).
2. Critères TR-* déclarés avant mesure ; références du § 15 figées avant tout changement.
3. **TRAJETS T1**, puis **TRAJETS T2** après conformité de T1 : bancs ciblés, commit local, passage Mac officiel
   conforme, rapport avec une phrase simple en tête. Enchaîne T2 sans attendre.
4. Après T2 : commande d'essai du propriétaire (`try_workflow_macos.sh --juce-licence=starter --commit=<sha T2>`).

## Règles

- Toute extension de fichier, assertion historique incompatible, fichier manquant ou écart au plan : **vrai arrêt**,
  rapport, question au propriétaire. Aucun témoin remplacé, aucun seuil assoupli.
- Aucun FAIL nouveau ; `tests/expected_results.txt`, `tests/known_failures.txt`, lanceur et barrière inchangés ; aucun
  marqueur de saut de CI ; aucune publication, aucun installateur, aucun changement du verrou.

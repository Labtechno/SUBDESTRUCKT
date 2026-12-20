# Étape 4, filtre 1 — Formant : code autorisé

Rédigée par Claude, chef de projet, le 20 décembre 2026 vers 18 h 37. Décisions mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Réponses au § 8 de FORMANT-PLAN.md (commit `e5dd3b85`)

- Q1 : remplacée par une **règle permanente du registre étendu** (« Oui, cette règle, Claude valide (Recommandé) ») :
  les contrôles historiques vérifient les **782 paramètres d'origine à l'identique** (identifiants, ordre, types,
  plages, défauts, associations VST3) ; les ajouts sont **en fin de registre et vérifiés à part** ; le total attendu
  devient 782 plus les ajouts déclarés. Jamais de registre simulé à 782. Vaut aussi pour Ladder, Morph et Diode.
- Q2 : EU « Comme dans « feu » ». Q3 : SHIFT « Une octave de chaque côté (Recommandé) ».
- Q4 : RANDOM « Pas encore, les 4 filtres ensemble plus tard (Recommandé) » : tirages existants préservés.
- Q5 : « Sans pourcentage » : l'écran affiche « I → U ».

## Feu vert

« Oui, tout enchaîner (Recommandé) ». **Verrou levé pour la seule liste fermée du § 5 du plan** et, après validation
de Claude, pour les adaptations de tests de l'inventaire. Référence du verrou inchangée (§ 16) jusqu'à l'adoption.

## Déroulement

1. `git pull --rebase`.
2. **Inventaire** : document `docs/REFONTE-UI/FORMANT-INVENTAIRE.md` listant chaque assertion historique touchée
   (fichier, ligne, ancien et nouvel effectif, adaptation exacte selon la règle) et les bulles FR/EN prévues.
   Commit local, rapport court, **puis arrêt pour validation de Claude** (relayée par le propriétaire).
3. Après validation : déclarations avant mesure, **F1** (banque isolée, produit sans type 5), puis **F2** (intégration
   complète), chacun avec passage Mac conforme, commit local et rapport ; après F2, commande d'essai.

## Règles

Règle des défauts du code neuf applicable. Tout fichier hors liste, assertion hors inventaire validé, critère à changer
ou conflit imprévu : arrêt et question. Aucun FAIL nouveau ; `known_failures`, `expected_results`, lanceur,
barrière, témoins et seuils inchangés ; aucun marqueur de saut de CI ; aucune publication.

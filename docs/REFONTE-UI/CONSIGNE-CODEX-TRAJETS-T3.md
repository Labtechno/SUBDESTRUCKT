# Étape 3 — TRAJETS T3 : deux corrections après l'essai

Rédigée par Claude, chef de projet, le 20 décembre 2026. Décisions dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md)
(« Valider, corriger les 2 points après (Recommandé) » ; « Après les 2 corrections (Recommandé) »).

Constats de Claude dans Reason (version e1ae0fba, morceau neuf, SUBDESTRUCKT neuf) :

1. **Avant toute lecture de Reason, SYNC ON, START A** : après le dessin d'un tracé sur OP1, la scène montrait OP1 en
   coulisses (niveau effectif nul) au lieu de son point de départ. Après une première lecture puis un arrêt, la boule
   s'immobilisait correctement sur le tracé, et un nouveau tracé dessiné à l'arrêt s'affichait à son point de départ.
   → Trouver la cause (affichage seul ou valeur audio). Exiger : boule et valeurs effectives au point de départ du tracé
   tant que la position musicale n'est pas connue, et opérateur audible sur une note jouée avant la première lecture,
   avec un contrôle automatique qui reproduit ce cas.
2. **Bulle d'aide de la scène** : elle dit « Drag a ball closer… » même quand l'opérateur a un tracé et que sa boule est
   verrouillée. → Texte adapté dans ce cas (boule qui suit son tracé, CLEAR pour reprendre la main), FR et EN, dans le
   catalogue PATHS existant.

## Périmètre et règles

- Fichiers de la liste fermée du § 5 de `TRAJETS-PLAN.md` uniquement ; règle des défauts du code neuf applicable ;
  tout autre fichier, critère à changer ou assertion historique incompatible : arrêt et question.
- Sans trajet, son identique au bit près à `e1ae0fba` et à `29cea2ad`.
- Passage Mac officiel conforme, commit local, rapport `TRAJETS-T3-RAPPORT.md` avec une phrase simple en tête, commande
  d'essai du propriétaire. Aucune publication ; § 16 seulement après l'essai et la décision du propriétaire.

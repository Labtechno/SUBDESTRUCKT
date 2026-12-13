# Remise en ordre — phase 3 : retrouver une CI verte

Phase 3 conduite par Claude depuis le 13 décembre 2026 (décisions dans `DA-CYBERNETIC-DAY/DECISIONS.md`). Objectif de
la consigne : workflow principal macOS vert de bout en bout, barrière des résultats comprise, puis les workflows de
preuves. Classement de chaque échec :

- **(a)** vraie régression du produit → correction et test ;
- **(b)** critère écrit pour l'ancienne organisation, rendu caduc par une décision citée du propriétaire → adaptation
  ou retrait déclaré ;
- **(c)** banc d'essai défaillant → correction du banc.

Aucun seuil n'est abaissé et `tests/known_failures.txt` reste intact. Chaque adaptation indique son fichier et sa raison.

## Tableau des échecs

| Échec | Où | Classe | Cause | Traitement | Vérification |
| --- | --- | --- | --- | --- | --- |
| Arrêt de la suite wrapper sur MO-ALT-02 (code 139) | R2-B2, suite wrapper | (b) et (c) | WT X est OFF, donc verrouillé, avec la table Saw par défaut (décision du 2026-12-08 sur les potards OFF). Le test annulait sa préparation puis lisait une liste vide. | `tests/wrapper/R2OTests.cpp` (`1158727`) : table Basic, contrôle de la taille des listes, Undo seulement après un changement | Linux : PASS, 12 cas sur 12. macOS : à confirmer |
| DAY-WORKFLOW : « painted knob starts the host gesture » et « painted knob changes its bound parameter and closes the gesture » | ARCH-G4, étape CYBERNETIC DAY | (b) | Même cause : le geste visait WT X sous Saw, verrouillé par décision. | `tests/wrapper/DaWorkflowTests.h` : table Basic avant les gestes ; critères inchangés | Linux : 0 échec. macOS : à confirmer |
| DAY-WORKFLOW : « new route form creates the configured route » | ARCH-G4, étape CYBERNETIC DAY | (c) | Conséquence des deux échecs précédents. L'Undo appelé après un geste sans effet défaisait une étape antérieure, si bien qu'une liaison manquait ensuite. | Même fichier : Undo seulement si le geste a changé la valeur | Linux : 0 échec. macOS : à confirmer |
| INV-01 (inventaire des résultats) | ARCH-G4, local-build-script | (c) | Deux identifiants absents de l'inventaire | Phase 1 (`d11ec6b`) | macOS : vert au passage n° 401 |
| Recette Playwright : 2 tests par version du manuel | ARCH-G4, manual-playwright | — | Le site GitHub Pages de la recette n'existe plus | Prévu en phase 5 de la consigne | — |
| Échecs de la barrière relevés par l'audit (FC-*, FD-*, RG-FLOW, UI04-CLIP, UI04-OPS, ENV-11, TRK-G, SD-FOCUS, SD-RESIZE, HUD-CTX, B204-APPLY, M1-APPLY, ROB-ASYNC, FC-SWITCH ; RM-FLOW-01 absent) et, depuis le 9 décembre, MO-RING-02, MO-ALT-01, MO-POL-01, GEST-FINE-01 | barrière ARCH-G4 et R2-B2 | à classer | — | Un traitement vérifié à la fois, d'après le premier passage macOS où la barrière s'exécute | — |

## Limites du banc Linux

Sous Linux avec xvfb, la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`) pendant les reproductions
PB-01 à PB-J. Les étapes ciblées (CYBERNETIC DAY, TOOLS) et les tests isolés y tournent normalement. La CI macOS fait foi.

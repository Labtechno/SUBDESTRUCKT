# Étape 3 — trajets de la scène : plan d'abord, aucun code

Rédigée par Claude, chef de projet, le 20 décembre 2026. Décisions du propriétaire recopiées mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) (19 décembre, 18 h 31 à 18 h 45 ; 20 décembre, entrée « étape 3 »).

**Ce travail est un plan écrit. Aucune modification de `source/`, `plugin/`, `ui/` ou des tests.** Référence du verrou :
§ 15 (`29cea2ad`). Le code viendra seulement après l'accord explicite du propriétaire sur ce plan.

## Ce qui est décidé

1. Dans FM › PLAY & MIX, pour chacun des 4 opérateurs, un **trajet complet** (PAN et distance, c'est-à-dire LVL)
   **dessiné au crayon dans la scène**. Le tracé se **referme en boucle** au relâchement.
2. **Horloge dédiée et invisible, commune aux 4 trajets.** Aucun LFO ni aucune liaison MATRIX consommés.
3. **Un rotatif SPEED commun** avec **SYNC** (« Jusqu'à 64 mesures (Recommandé) », « 5 minutes (Recommandé) ») :
   ON, durée d'un tour en divisions du tempo de Reason : 1/32, 1/16, 1/8, 1/4, 1/2, 1, 2, 3, 4, 6, 8, 12, 16, 24, 32,
   48, 64 mesures ; OFF, durée continue de 60 ms à 5 min, échelle donnant la moitié de la course aux vitesses lentes,
   Maj pour le réglage fin.
4. **START commun** : A, en continu (même entre les notes) ; B, repart du début à chaque note.
5. **Bande PATHS sous la scène**, à la place de la phrase d'aide, dans le cadre MIX : choix de l'opérateur,
   DRAW PATH, CLEAR, SPEED, SYNC, START.
6. **Trajet fixe dans la scène** : tant qu'un opérateur a un trajet, sa boule ne se déplace pas à la main ; CLEAR efface
   le trajet et rend la main. La boule affichée reste la position effective (décision du 19 décembre, 18 h 19).
7. Sans trajet, **son identique au bit près** à la référence sur tous les sons existants.

## Ce que le plan doit contenir (`docs/REFONTE-UI/TRAJETS-PLAN.md`)

- **Moteur** : où l'horloge et la lecture des trajets agissent sur PAN et LVL de chaque opérateur (avant ou après les
  modulations MATRIX, et comment elles se combinent) ; lissage pour éviter les clics ; cadence ; comportement de
  START A et B, de SYNC avec le transport de Reason (lecture, arrêt, boucle), de PANIC et de l'export.
- **Format d'état** : stockage des 4 tracés (nombre de points, résolution, taille), du rotatif SPEED, de SYNC et de
  START ; nouvelle version de lecture ; anciens états lus sans trajet ; automation (quels réglages sont automatisables
  dans Reason) ; Undo/Redo d'un tracé ; presets.
- **Interface** : dessin, fermeture de la boucle, CLEAR, verrouillage de la boule, bande PATHS selon les 6 points
  ci-dessus ; clavier et bulles d'aide FR/EN.
- **Liste fermée des fichiers** à modifier, avec la raison de chacun.
- **Critères écrits avant la mesure** : identité au bit près sans trajet (sons de référence et scènes TENSOR) ;
  trajet suivi exactement (valeurs de PAN et LVL attendues à des instants donnés, A et B, SYNC ON et OFF) ; aucune
  allocation pendant le traitement ; CPU avant et après ; tests historiques et barrière inchangés.
- **Envois, durée estimée, amendement du verrou** (§ 16 après essai du propriétaire).
- **Questions** restantes, à cocher, avec une option conseillée et un exemple concret.

## Limites

Aucun code ; `tests/known_failures.txt` intouché ; aucun marqueur de saut de CI ; commit local du plan, rapport court
avec une phrase simple en tête ; aucune publication.

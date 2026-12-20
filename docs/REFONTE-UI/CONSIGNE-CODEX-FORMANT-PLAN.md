# Étape 4, filtre 1 — Formant : plan d'abord, aucun code

Rédigée par Claude, chef de projet, le 20 décembre 2026. Décisions mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) (19 décembre, problème 5 ; 20 décembre, entrée « étape 4 »).
Référence du verrou : § 16 (`447d450e`, publié `145c2eef`). **Plan écrit seulement : aucune modification de
`source/`, `plugin/`, `ui/` ou des tests.**

## Ce qui est décidé

1. Nouveau type de filtre **Formant** (5e type après Off, Multimode, Comb, Nonlinear, Modal), disponible dans les trois
   emplacements de filtre (WT, FM, GLOBAL), affiché avec son nom sans code dans le menu de PROCESS V5.
2. Réglages propres : **VOWEL** (continu), **SHIFT**, **RES**, **KEY**. Réglages communs à tous les filtres, comme les
   autres types : POS, STEREO, SPREAD, EXCITE, EXC LEVEL, MIX, OUT, ARM (proposer la liste exacte selon l'usage
   existant).
3. **VOWEL parcourt 8 voyelles françaises**, dans l'ordre **A, È, É, I, U, EU, O, OU**, avec un glissement continu
   entre voisines (aucun saut audible) ; modulable par MATRIX comme tout réglage.
4. Les sons existants restent **identiques au bit près** ; les 4 filtres suivants (Ladder, Morph, Diode) viendront
   plus tard, un à la fois.

## Ce que le plan doit contenir (`docs/REFONTE-UI/FORMANT-PLAN.md`)

- **DSP** : structure (nombre de résonances, filtres, interpolation des formants entre voyelles, table des formants
  avec sa source), effet de SHIFT et KEY, plages et unités des réglages, stabilité à RES élevé et aux 4 fréquences,
  suréchantillonnage, coût CPU, comportement de STEREO/SPREAD et d'EXCITE avec ce type.
- **Registre et état** : nouveaux paramètres (identifiants ajoutés en fin de registre, sans renumérotation),
  automation dans Reason, version d'état, anciens sons lus sans changement, presets.
- **Interface** : rangée FILTER de PROCESS V5 avec Formant (maquette à dessiner par Claude si nécessaire), affichage
  du module (voyelle courante), bulles FR/EN.
- **Liste fermée des fichiers**, **critères écrits avant la mesure** (identité au bit près des sons existants,
  formants mesurés pour chaque voyelle avec tolérance, glissement sans discontinuité, aucune allocation, CPU avant et
  après, tests historiques et barrière inchangés), **envois, durée, amendement § 17**.
- **Questions** restantes à cocher, avec option conseillée et exemple concret.

## Limites

Aucun code ; `tests/known_failures.txt` intouché ; aucun marqueur de saut de CI ; commit local du plan (avec le rapport
T4 du diagnostic laissé hors commit), rapport court ; aucune publication.

# Étape 2 — sûreté de sortie : plan d'abord, aucun code

Rédigée par Claude, chef de projet, le 19 décembre 2026 vers 23 h 30. Décisions du propriétaire recopiées mot pour mot
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) (19 décembre, 20 h 11 à 20 h 14, puis 20 h 47 et 23 h 30).

**Ce travail est un plan écrit. Aucune modification de `source/`, `plugin/`, `ui/` ou des tests.** Le code viendra
seulement après l'accord explicite du propriétaire sur ce plan (verrou du DSP, `docs/V1-DSP-FINAL-LOCK.md`).

## Ce qui est décidé

1. **LIMITER sur ON par défaut pour les nouveaux sons** (« LIMITER sur ON par défaut (Recommandé) ») ; les presets
   existants restent inchangés, au bit près.
2. **Garde-fou de sortie invisible** (« Garde-fou de sortie invisible (Recommandé) ») : toujours actif, écrêtage doux
   juste sous 0 dBFS, **sans effet sur un son normal** ; aucun réglage.
3. **Indicateur de réduction du limiter** (« Indicateur de réduction seulement (Recommandé) ») selon la maquette validée
   [SURETE-V1](maquettes/SURETE-V1.png) et ses [états](maquettes/SURETE-V1-ETATS.png) : barre de 0 à −12 dB, valeur en dB,
   à côté de CEILING ; gris et « OFF » quand LIMITER est sur OFF. Aucun autre réglage (pas de RELEASE, LOOKAHEAD, KNEE,
   DRIVE).
4. **PANIC reste manuel.**

## Ce que le plan doit contenir (`docs/REFONTE-UI/SURETE-PLAN.md`)

- **Liste fermée des fichiers** à modifier dans `source/`, `plugin/`, `ui/` et `tests/`, avec la raison de chacun.
- **Défaut du LIMITER** : comment un nouveau son (Init, son vide, nouvelle instance) reçoit ON tandis qu'un preset ou un
  état enregistré sans la clé, ou avec OFF, garde exactement son comportement actuel ; effet sur le format d'état, sur
  l'automation de Reason et sur l'Init ; preuve prévue.
- **Garde-fou** : place exacte dans la chaîne (après CEILING ou non), seuil, courbe d'écrêtage doux, comportement avec
  LIMITER OFF et ON, latence (doit rester celle d'aujourd'hui), cas des NaN et des valeurs infinies (déjà traités par
  G-16) ; démonstration chiffrée qu'un son normal (crête sous le seuil) sort **identique au bit près**.
- **Indicateur** : mesure de réduction exposée par le moteur en lecture seule (télémétrie existante ou ajout minimal),
  sans aucun effet sur le son ; cadence d'affichage ; zéro repeint au repos.
- **Critères écrits avant la mesure** : rendus identiques au bit près sur les sons de référence (nombre et liste) pour
  les presets existants ; nouvelle Init identique à l'actuelle sauf le LIMITER ; garde-fou inactif sous le seuil, actif
  au-dessus sans dépasser 0 dBFS ; aucune allocation pendant le traitement ; CPU mesuré avant et après ; tests
  historiques G-01 à G-19 et barrière inchangés.
- **Amendement du verrou** prévu (nouvelle référence après validation), nombre d'envois, durée estimée.
- **Questions** pour le propriétaire, s'il en reste, sous forme de choix à cocher avec une option conseillée.

## Limites

`git diff 1676f801 -- source/ plugin/` vide pendant ce travail ; `tests/known_failures.txt` intouché ; aucun marqueur de
saut de CI ; commit local du plan, rapport court avec une phrase simple en tête ; aucune publication.

# MM-2 — Attaque à 0 ms (mission moteur)

Ouvert le 2026-12-03 à 22 h 12. Demande de la recette du 2026-12-01 (catégorie F) ; décisions du propriétaire du
2026-12-03 : 22 h 00 « Élargir les 5 boutons (Recommandé) », « Oui, sans clic (Recommandé) » ; 22 h 08 verrou de
`source/` levé pour MM-2 à MM-5, travail de nuit. Référence de départ : `source/` = `27974a80`, `plugin/` = `808edb47`.

## Ce qui change (écrit avant le code)

1. **Plage.** `amp.attack`, `env.wt.attack`, `env.fm.attack`, `env.aux1.attack`, `env.aux2.attack` : minimum (plage
   artistique et borne dure) 0,001 s → **0 s**. Maximum, défaut, StableID, unité inchangés.
2. **Hôte et boutons** (même correspondance, `plugin/`). `amp.attack` (paramètre v1) garde sa correspondance linéaire ;
   les quatre attaques v2 gardent la courbure centrée sur la moyenne géométrique calculée comme avant
   (√(0,001 × max)), sur une plage qui commence à 0. Touche à `plugin/` : conséquence directe du choix « élargir les
   5 boutons » (le propriétaire a été prévenu que seules d'anciennes automations bougeraient) ; déclarée ici.
3. **Anti-clic.** Une attaque **inférieure à 1 ms** n'est plus une rampe : c'est un fondu en cosinus surélevé de
   durée max(attaque ; **0,8 ms**), depuis le niveau courant jusqu'à 1, en Linear comme en Exponential. Durée choisie
   par une maquette Python avant le code (fondu 0,5 ms : −55 dB ; 0,7 ms : −61 dB ; 0,8 ms : environ −64 dB ; rampe
   linéaire de 1 ms, minimum actuel : −46 dB, information). Pour une attaque ≥ 1 ms, **rien ne change**. Le suivi d'un
   sustain qui monte garde la pente d'une attaque de 1 ms au plus vite (aucun saut).
4. **Modulation d'une attaque** (moteur et anneaux). Inchangée pour une Base ≥ 1 ms (Base × 2^acc). Sous 1 ms :
   Base + 1 ms × (2^acc − 1), continu à 1 ms, borné à [0 ; max], pour qu'une modulation agisse aussi depuis 0.
5. **Randomize / Mutate** : position normalisée de ces cinq paramètres, 0 à 1 ms sur le premier 1/32 de la course
   (linéaire), puis logarithmique de 1 ms au maximum.

## Critères (enregistrés avant le code, 2026-12-03 22 h 12 ; jamais abaissés)

- **MM2-01** (précision de mesure déclarée avant le code : « crête de discontinuité » = crête de la sortie passée dans un
  passe-haut Butterworth d'ordre 4 à 8 kHz, sur les 20 premières millisecondes) : enveloppe à attaque 0, en Linear et en
  Exponential, multipliée par un sinus de 110 Hz à 0 dBFS, à 44,1, 48 et 96 kHz, phases de départ 0, π/2 et 16 tirées :
  crête ≤ **−60 dBFS** dans tous les cas. Relevé pour information : même mesure pour une rampe linéaire de 1 ms.
- **MM2-02** : anciens projets identiques à l'échantillon près. (a) Pour une attaque ≥ 1 ms, la sortie de l'enveloppe
  est identique au bit près à celle de l'ancienne classe (copie figée dans le test) sur 10 000 configurations tirées
  (délai, attaque ≥ 1 ms, hold, decay, sustain, release, Linear / Exponential, Loop, relances, sustain modifié en
  cours) ; (b) la finalisation d'une modulation d'attaque est identique au bit près à l'ancienne formule pour une Base
  ≥ 1 ms (100 000 tirages) ; (c) tous les tests du cœur et du wrapper existants passent **sans changer aucune valeur
  attendue** ; un test qui dépend de la plage (registre, normalisation) et devrait changer est déclaré ici avant
  d'être modifié.
- **MM2-03** : attaque à 0 : l'enveloppe atteint 1 en ≤ 1 ms ; attaque A entre 0 et 1 ms : atteint 1 en
  max(A ; 0,8 ms) ± 1 échantillon ; montée monotone, sans dépassement ; relance depuis un niveau non nul : départ du
  niveau courant, sans saut.
- **MM2-04** : les cinq boutons descendent à 0 : valeur 0 atteinte à la souris et à la saisie, affichée « 0 ms » ;
  plage hôte commençant à 0 ; aller-retour valeur → position → valeur exact à 1e-6 près (relatif) sur toute la plage ;
  modulation depuis une Base 0 effective dans le moteur et sur l'anneau (même valeur à 1e-6 près).
- **MM2-05** : écoute dans Reason (déléguée à Claude le 2026-12-03 : jugement d'oreille signalé comme tel) — attaque à 0
  sur un son percussif : attaque franche, sans clic.

Barrière, INV-01, contrôle clang, RTSan et pluginval comme d'habitude ; GC-01 lu.

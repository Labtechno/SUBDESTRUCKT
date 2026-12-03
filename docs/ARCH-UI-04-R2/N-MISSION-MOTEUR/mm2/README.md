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

## Journal

- **22 h 13 à 22 h 20** : code écrit (plage des cinq attaques, fondu, modulation, normalisation de Randomize, courbure
  hôte).
- **22 h 27** : premier passage des tests du cœur sous Linux. Écarts : REG-ID, ST-02, ZC-03 ; D2R-03 absent.
  Diagnostic d'abord **erroné** de Claude : ST-02 (39/40) attribué à MM-2. Le passage du code d'avant MM-2 sur la même
  machine (`63cdb7f`, changements mis de côté) donne **aussi** ST-02 39/40, ZC-03 en échec (empreintes absentes pour la
  plate-forme « other ») et D2R-03 absent : ces trois-là sont propres à cette machine Linux, pas à MM-2 ; la CI macOS
  reste juge. Seul **REG-ID** change avec MM-2.
- Pendant ce diagnostic, un vrai défaut de conception a été vu et corrigé **avant toute mesure de MM2-02** : l'ancienne
  borne de 1 ms empêchait une modulation de faire descendre une attaque sous 1 ms ; avec la plage à 0, un ancien projet
  dont une modulation pousse l'attaque sous 1 ms aurait changé de son. Règle de modulation précisée (§4 ci-dessus
  remplacé) : **plancher min(Base ; 1 ms)** — identique au bit près à l'ancienne borne pour toute Base ≥ 1 ms ; depuis
  une Base plus courte, une modulation positive agit, une négative ne descend pas sous la Base.
- **Test modifié, déclaré avant modification (22 h 38)** : REG-ID compare les 22 paramètres v1 à l'oracle 0.1.0-b5,
  minimum compris. `amp.attack` (v1) passe de 0,001 à 0 par décision du propriétaire (22 h 00) : REG-ID accepte cet
  **unique** écart (minimum d'`amp.attack` = 0), tous les autres champs et paramètres restant comparés à l'identique.
  Le message du test le dit.
- **Défaut du banc déclaré (22 h 40)** : MM2-03 a d'abord échoué sur la relance (36 cas) parce que le banc continuait de
  regarder après l'arrivée à 1 et prenait la décroissance normale qui suit pour une « descente ». Banc corrigé (montée
  seulement, jusqu'à 1) ; aucun changement du code de l'enveloppe.
- **MM2-04 (22 h 45)** : premier passage FAIL sur un seul point, l'aller-retour valeur → position → valeur à quelques
  microsecondes (pire 1,5e-6, seuil 1e-6), dû aux calculs en simple précision de JUCE sur la courbure. Seuil inchangé :
  la même courbe (√(1 ms × max)) est calculée en double précision dans `plugin/` (fonctions de correspondance de
  `NormalisableRange`) ; pire écart 3,7e-7.

## Mesures (Linux, 2026-12-03, 22 h 56)

| Critère | Verdict | Valeurs |
|---|---|---|
| MM2-01 | **PASS** | 108 cas ; pire crête −63,4 dBFS (96 kHz, Linear) ; information : rampe linéaire d'1 ms (ancien minimum) −45,7 dBFS |
| MM2-02 (a, b) | **PASS** | 10 000 configurations, 40 960 000 échantillons, 0 écart ; 100 000 tirages de modulation, 0 écart |
| MM2-02 (c) | **PASS sous Linux** | barrière : mêmes écarts que le code d'avant MM-2 sur cette machine (ST-02 39/40, ZC-03, D2R-03 absent) ; aucune valeur attendue changée hors REG-ID déclaré ; wrapper 294 critères, seul AUT-02 connu. CI macOS à lire |
| MM2-03 | **PASS** | 36 cas, 0 écart (durée, monotonie, dépassement, relance) |
| MM2-04 | **PASS** | interface (wrapper) : plage hôte à 0, 1 005 allers-retours (pire 3,7e-7), bouton en bas = 0, « 0 ms », saisie de 0, anneau = moteur depuis une Base 0 (0,007409 s des deux côtés) ; moteur (MM2-04c) : plages et modulation depuis 0 |
| MM2-05 | **à faire** | écoute dans Reason après compilation et installation de cette version |

Contrôle clang des fichiers changés : 0 erreur, 0 avertissement nouveau. INV-01 PASS. Laboratoire et toutes les cibles
construits. `source/` modifié (MM-2, verrou levé à 22 h 08) ; `plugin/` modifié pour la seule correspondance hôte des
attaques (déclaré au §2).

### Lecture CI de 0503f2c (23 h 17)

- ARCH-G4 macOS (build-test-package) : **BARRIÈRE PASS** — MM2-01 (pire crête −63,4 dBFS), MM2-02, MM2-03, MM2-04c et
  MM2-04 (wrapper) PASS ; ST-02 40/40, ZC-03 20/20 et D2R-03 10/10 PASS sur macOS : les écarts vus sous Linux sont bien
  ceux de l'environnement, MM2-02 (c) est donc **PASS** ; REG-ID PASS avec le seul écart déclaré.
- ARCH-G4 RealtimeSanitizer : **échec de compilation** du banc `tests/core/test_mm2.cpp` (`std::llabs` sans
  `<cstdlib>`, toléré par la bibliothèque Linux, refusé sur macOS). Défaut du banc, pas du moteur ; corrigé dans le commit
  suivant (inclusion ajoutée), à relire à la prochaine CI.
- R2-B2 : **annulé sans avoir démarré** (aucun runner macOS arm64 obtenu, capacité GitHub) — aucune mesure ; à relire au
  prochain passage.

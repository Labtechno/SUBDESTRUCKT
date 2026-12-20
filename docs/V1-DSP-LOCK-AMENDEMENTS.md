# SUBDESTRUCKT — amendements au verrou du DSP depuis `0469c4d`

**Statut : validé par le propriétaire le 13 décembre 2026 vers 18 h 48**, dans un questionnaire à cocher. À la question
« Verrou du DSP : validez-vous l'amendement ? », il a coché « Tout valider » (« La référence du verrou devient le cœur
actuel (735 réglages, sauvegardes en version 6, ou 7 si une liaison est OFF). Je mets à jour le document du verrou. »).
Les 18 changements ci-dessous, y compris les points marqués (c), sont donc validés ; nouvelle référence : § 8 de
[V1-DSP-FINAL-LOCK.md](V1-DSP-FINAL-LOCK.md). Citation complète de la question : `DA-CYBERNETIC-DAY/DECISIONS.md`.

Le verrou du DSP a été prononcé le 2026-11-27 sur `0469c4d` ([V1-DSP-FINAL-LOCK.md](V1-DSP-FINAL-LOCK.md)) : périmètre
`source/dsp/**`, `source/engine/**`, `source/core/**`, format d'état 4, 703 StableID ; « Toute modification de ce
périmètre exige un rapport distinct et une autorisation préalable du propriétaire. » Ce document dresse la liste exacte
des 18 commits qui ont modifié `source/` depuis (`git log 0469c4d..HEAD -- source/`), avec, pour chacun, la citation du
propriétaire qui l'a demandé ou autorisé, ou la mention « autorisation à confirmer ». Il est établi pendant la phase 4 de
la remise en ordre (réponse du propriétaire du 13 décembre : « A », `DA-CYBERNETIC-DAY/DECISIONS.md`).

## État du cœur aujourd'hui

| Élément | Au verrou (`0469c4d`) | Aujourd'hui (`source/` de `be4efd7e`, inchangé depuis) |
| --- | --- | --- |
| Paramètres | 703 StableID | 735 : les 703 StableID du verrou, toujours lus au bit près (LOCK-ST-01), plus 15 courbures (MM-3), 16 options de LFO (MM-4) et `fm.volume` (R2-T), ajoutés à la fin |
| Format d'état | écrit et lit la version 4 | lit les versions 1 à 7 ; écrit la version 6, ou la version 7 seulement si une liaison est OFF |
| Son | — | changements voulus : gel S2 (MM-1), attaques jusqu'à 0 ms (MM-2), courbures et modulation des réglages d'enveloppe (MM-3), options de LFO (MM-4), FM VOLUME (R2-T), liaisons OFF muettes (leviers CROSS) ; 30 tables d'ondes d'usine au lieu de 7, les 7 anciennes identiques au bit près (WT-CAT-02) |

## Liste des changements

Classement : **(a)** le propriétaire a explicitement levé le verrou ou autorisé le changement du moteur ; **(b)** il a
demandé ou validé la fonction, sans mention du verrou ; **(c)** aucune citation trouvée : autorisation à confirmer.
Chemins : R2 = `docs/ARCH-UI-04-R2/`, DA = `docs/DA-CYBERNETIC-DAY/`, MM = `R2/N-MISSION-MOTEUR/CAHIER-DES-CHARGES.md`.

| # | Commit, date | Ce qui change dans `source/` | Citation du propriétaire (lieu) | Classe |
| --- | --- | --- | --- | --- |
| 1 | `d2d08ac` 2026-11-28 | `engine/AutonomyGate`, `Engine` : autorisation de rendu temporaire (TRANSPORT AUTHORIZATION, R-28), qui prend fin au premier bloc temps réel. Format 4 et 703 StableID gardés. | « GO ARCH-UI-04-R1 » (`V1-DSP-FINAL-LOCK.md`, l. 69 ; verrou reporté sur `d2d08ac`, § 7) | (a) |
| 2 | `14392b2` 2026-12-02 | `Engine`, `Telemetry.h` : le moteur publie sur demande le signal FM et le signal WT à la sortie du réseau, et la fréquence de la note. Son inchangé. | Réponse cochée « Mesuré par le moteur » à l'option « Mesuré par le moteur — Exact, mais il faut lever le verrou du moteur (source/) pour une petite mission dédiée », 2026-12-02 à 13 h 07 (R2/K-PERFORMANCE-2/README.md, l. 416-419) | (a) |
| 3 | `9274b06` 2026-12-03 | `dsp/Destruction` : le gel S2 est resynthétisé à la fréquence vraie des partielles. Son : oui, voulu. | « MM-1 (R-30) seul (Recommandé) » et « Oui, corriger partout (Recommandé) », 2026-12-02 vers 23 h 10 (MM, l. 54-55) | (a) |
| 4 | `27974a8` 2026-12-03 | `ModSources.h`, `Engine`, `Telemetry.h` : publication de la phase des LFO. Son inchangé. | « Oui, pour ça seul (Recommandé) », 2026-12-03 à 13 h 19 (R2/M-SOUND-DESIGN/README.md, l. 258) | (a) |
| 5 | `0503f2c` 2026-12-03 | `ParamTable.inc` (minimum des 5 attaques : 0 ms au lieu de 1), `PresetOps`, `ModSources.h` (fondu anti-clic de 0,8 ms), `Engine`. Toujours 703 StableID et format 4 ; son changé seulement sous 1 ms. | « Une fois, MM-2 à MM-5 (Recommandé) », 2026-12-03 à 22 h 08 (MM, l. 84) ; méthode : « Élargir les 5 boutons (Recommandé) » (MM, l. 78) | (a) |
| 6 | `f3efa7f` 2026-12-04 | 15 paramètres de courbure (703 → 718), **format d'état 4 → 5**, `ModSources.h`, `Engine` ; la modulation des réglages d'enveloppe agit enfin (son changé pour les projets qui en ont). | Levée du 2026-12-03 à 22 h 08 ; au-delà de 703 : « Oui, ajouter (Recommandé) » (MM, l. 56) ; correction de la modulation : « Oui, corriger (Recommandé) » (MM, l. 97) | (a) |
| 7 | `4c0caca` 2026-12-04 | 16 options de LFO (718 → 734, format 5) ; neutres à leurs valeurs par défaut. | Levée du 2026-12-03 à 22 h 08 ; « Non, garder celui des liaisons (Recommandé) » (MM, l. 98) | (a) |
| 8 | `fe355a6` 2026-12-04 | `Engine` : délai, montée et cycle unique des LFO selon RETRIG. Son : oui. | Levée du 2026-12-03 à 22 h 08 ; case « Selon RETRIG (Recommandé) », 2026-12-04 à 13 h 35 (R2/N-MISSION-MOTEUR/mm4/README.md, l. 148) | (a) |
| 9 | `2d560ea` 2026-12-04 | `ModSources.h`, `Engine`, `Telemetry.h` : étape, temps et tempo des enveloppes publiés (tête de lecture). Son inchangé. | Case « Oui, pour ça seul (Recommandé) », 2026-12-04 à 14 h 13 (R2/Q-DEFAUTS-4-DEC/README.md, l. 295) | (a) |
| 10 | `092d9cd` 2026-12-05 | `core/WtAssets` : la mémoire des banques utilisateur inutilisées est rendue. | « Corriger dans l'étape 6 (Recommandé) » : verrou de `source/` levé pour cette seule fonction, 2026-12-05 à 7 h 55 (R2/R-BANK-LAB/CAHIER-DES-CHARGES.md, l. 183) | (a) |
| 11 | `940459f` 2026-12-05 | `fm.volume` (734 → 735), **format 5 → 6**, `Engine` : gain FM appliqué avant BALANCE. Son identique au bit près à 0 dB. | « Oui, j'autorise (Recommandé) », 2026-12-05 vers 21 h 53 (R2/T-PERFORMANCE-3/README.md, l. 63) | (a) |
| 12 | `8365124` 2026-12-07 | `PresetOps` : les 5 DELAY d'enveloppe sont protégés du Random par défaut ; Random des liaisons sur option (réseaux FM, CROSS, MODULATION ; varier, rebrancher, créer). Format inchangé (6). | « j'aimerais avoir le choix qu'un random n'agisse pas sur les délais des enveloppes (je souhaite que ce soit son fonctionnement par défaut) » ; « j'aimerais aussi avec une option qui permet du ramdom sur les liasons , que me propose tu ? » puis « je valide », 2026-12-07 (DA/DECISIONS.md, l. 100-101) | (b) |
| 13 | `c880ac7` 2026-12-08 | `RandomContext` (nouveau) et `PresetOps` : Random contextuel, actif par défaut. `dsp/FactoryWaves.h` (nouveau), `WtBank` : 30 banques d'usine au lieu de 7, les 7 anciennes identiques au bit près. Moteur inchangé ; format inchangé. | Tables d'ondes : « Je veux aussi plus de modele de table d'onde […] j'aierais en avoir une trentaine toute differentes. », 2026-12-08 (DA/WT-CATALOGUE-30.md, l. 3 ; la coupure […] figure dans la source). Random contextuel : autorisation à confirmer (DA/RANDOM-CONTEXTUEL.md, l. 3, ne cite pas le propriétaire) | (b) et (c) |
| 14 | `40ce6b0` 2026-12-08 | `PresetOps` : choix d'une autre banque d'usine avant Randomize, sur option (désactivée par défaut). Format inchangé. | Autorisation à confirmer (fonction décrite dans DA/RANDOM-CONTEXTUEL.md, l. 7, sans citation) | (c) |
| 15 | `e5b4bd0` 2026-12-08 | `PresetOps`, `RandomContext` : le Randomize contextuel remet les réglages inactifs éligibles à leur valeur par défaut. Format inchangé. | Autorisation à confirmer (« dernière règle validée », DA/RANDOM-CONTEXTUEL.md, l. 5, sans citation) | (c) |
| 16 | `899bb58` 2026-12-08 | `RandomContext`, `WtAssets` : la comparaison X / Y existante est exposée à l'interface (axes inactifs montrés OFF). Aucun changement de comportement. | Autorisation à confirmer (DA/AXES-WAVETABLE-OFF.md, l. 3, sans citation) | (c) |
| 17 | `b5ac365` 2026-12-09 | `PresetOps` : bibliothèque de presets (favoris, récents, collection, description), écritures atomiques, import `.sdpreset`. **La taille maximale d'un preset lu passe de 4 à 64 Mio.** Codec et format inchangés. | « Oui c est un bon début je valide, on modifiera après si besoin », 2026-12-09 (DA/BIBLIOTHEQUE-PRESETS.md, l. 3) ; la limite de 64 Mio n'y figure pas : autorisation à confirmer | (b) et (c) |
| 18 | `be4efd7` 2026-12-09 | `Topology` (liaison activable), `StateCodec`, `Engine` (une liaison OFF a un gain nul et le fondu existant), `PresetOps`, `RandomContext` (le Random ignore les liaisons OFF). 735 paramètres. **Format : lit jusqu'à 7, écrit 7 seulement si une liaison est OFF, sinon 6.** Son : liaison OFF muette. | « abandonne cette idée , je préfère l'idée d'un bouton actionner type commutator qui active la liaison placer a coté du potard concerné » ; « je choisi le levier . J'ai d'autre remonté a faire » ; « Go je valide », 2026-12-09 (DA/DECISIONS.md, l. 107-111). L'annulation du 2026-12-13 ne touche que les sélecteurs, sans fichier de `source/` (`git diff be4efd7 HEAD -- source/` vide) | (b) |

Onze changements (1 à 11) ont une levée explicite du verrou. Les sept suivants (12 à 18), versés du 7 au 9 décembre sous
l'identité « Jeremy Douillard » (Codex), n'en ont aucune : le cahier des charges CYBERNETIC DAY fourni par le
propriétaire le 2026-12-06 disait « Aucune modification DSP n'est autorisée. » (DA/CAHIER-DES-CHARGES.md, l. 363). Ils
répondent à des demandes du propriétaire (classe b), sauf les points marqués (c).

## Tests

Nouveaux critères du cœur, écrits avant mesure (`tests/core/test_dsp_lock.cpp`, inventaire `tests/expected_results.txt`) :

| Critère | Ce qu'il vérifie | Résultat |
| --- | --- | --- |
| LOCK-ST-01 | Lecture des états v4 à v7. Les états v4 sont écrits par l'encodeur du verrou lui-même (`0469c4d`, projet et preset, `tests/core/fixtures/state-v4-0469c4d-*.txt`) : les 703 paramètres sont relus au bit près, les 32 réglages ajoutés depuis sont à leur valeur par défaut, liaisons, matrice et macros conservées ; réécrits aujourd'hui en v6 et relus à l'identique. v5, v6 et v7 relus à l'identique. | PASS sous Linux et sur macOS (ARCH-G4 n° 423) : 1 406 paramètres, 64 réglages ajoutés |
| LOCK-ST-02 | Un état sans liaison OFF est écrit en v6, relu égal et réécrit au caractère près (projet et preset) ; avec une liaison OFF, v7 ; un état v6 portant « enabled=0 » est refusé sans rien changer. | PASS sous Linux et sur macOS (n° 423) |
| LOCK-OFF-01 | Une liaison OFF est muette dans le chemin audio : rendu identique au bit près au rendu sans liaison, rendu ON différent, qualités Normal et High, avec et sans modulation, sans allocation ni valeur non finie. | PASS sous Linux et sur macOS (n° 423) : 4 cas |

Ces vérifications existaient en partie sans identifiant (`tests/core/test_cross_switch.cpp`) : la barrière de la CI ne
pouvait pas les juger. Autres critères voisins : RT-FMVOL-01 (lecture v5 et v6), G-03a et ST-01 (aller-retour d'état).

## Effets de l'amendement

1. **MO3-MSG-01.** Depuis le format 7, tout projet sans liaison OFF était relu avec le message « Etat v6 migre et
   charge » (« State v6 migrated and loaded »), alors que la version 6 est le format écrit normalement aujourd'hui :
   `plugin/PluginProcessor.cpp` comparait la version lue à 7. Corrigé le 13 décembre avec l'autorisation du propriétaire
   (« Oui, corriger (Recommandé) ») : une migration n'est annoncée que pour une version antérieure à 6 (MO3-MSG-01 et
   AUT-07 PASS sous Linux et sur macOS, ARCH-G4 n° 425).
2. Une version du plugin antérieure à `be4efd7` refuse un état qui contient une liaison OFF (format futur) : c'est le
   comportement attendu d'un format 7.
3. `V1-DSP-FINAL-LOCK.md` est mis à jour : § 8, nouvelle référence du verrou.

## Amendement du 14 décembre 2026 — TENSOR, lots T1 et T2

Liste, classement (classe a) et preuves : [TENSOR/T2-PROJET-AMENDEMENT.md](TENSOR/T2-PROJET-AMENDEMENT.md) et
[rapport T2](TENSOR/T2-RAPPORT.md). Quatre commits modifient `source/` depuis `be4efd7e` : `d8923048` (T1), `5766b4c1`,
`4d53330c` et `b1042494` (T2), chacun autorisé au préalable (décisions citées dans `DA-CYBERNETIC-DAY/DECISIONS.md`).
Validé par le propriétaire le 14 décembre 2026 vers 18 h 03 : « Oui, valider (Recommandé) ». `V1-DSP-FINAL-LOCK.md` est
mis à jour : § 9, nouvelle référence du verrou.

## Amendement du 15 décembre 2026 — TENSOR, lot T3

Liste, classement et preuves : [TENSOR/T3-RAPPORT.md](TENSOR/T3-RAPPORT.md), § « Différences par rapport au verrou »
et « Projet d'amendement du verrou ». Trois commits modifient `source/` depuis `b1042494` : `1ed1fb3e`, `a2727f55` et
`1d6adf52` (plus `eef2e431` pour `plugin/` et `ui/`), chacun autorisé au préalable (décisions citées dans
`DA-CYBERNETIC-DAY/DECISIONS.md`). Validé par le propriétaire le 15 décembre 2026 vers 3 h 16 : « Oui, valider
(Recommandé) ». `V1-DSP-FINAL-LOCK.md` est mis à jour : § 10, nouvelle référence du verrou.

## Amendement du 16 décembre 2026 — TENSOR, lot T5

Liste, diff par fonction et preuves : [TENSOR/T5-RAPPORT.md](TENSOR/T5-RAPPORT.md), § « Écarts exacts au verrou, par
fonction » et « Projet d’amendement du verrou ». Deux commits modifient `source/` et `plugin/` depuis `1d6adf52` :
`376b2c7` (envoi 1) et `19e1285` (envoi 2), autorisés au préalable par le plan T5 approuvé et le feu vert du 15 décembre
(décisions citées dans `DA-CYBERNETIC-DAY/DECISIONS.md`). Validé par le propriétaire le 16 décembre 2026 vers 10 h 01 :
« Oui, valider T5 (Recommandé) ». `V1-DSP-FINAL-LOCK.md` est mis à jour : § 11, nouvelle référence du verrou.

## Amendement du 16 décembre 2026 — TENSOR, lot T5b

Liste par repère, preuves et proposition : [TENSOR/T5B-RAPPORT.md](TENSOR/T5B-RAPPORT.md), § « Écarts du produit par
rapport au verrou » et « Proposition d’amendement du verrou · § 12 à soumettre au propriétaire ». Un seul commit modifie
`source/` et `plugin/` depuis `c76bf80` : `d1f7f359` (envoi 2 ; 17 fichiers, repères S01 à S10, P01, P02 et U01 à U05),
autorisé au préalable par le plan T5b approuvé, le feu vert du 16 décembre vers 11 h et les décisions du fondu de
12 h 26 et 14 h 04 (citées dans `DA-CYBERNETIC-DAY/DECISIONS.md`). Validé par le propriétaire le 16 décembre 2026 vers
16 h 41 : « Oui, valider T5b (Recommandé) ». `V1-DSP-FINAL-LOCK.md` est mis à jour : § 12, nouvelle référence du
verrou.

## Amendement du 18 décembre 2026 — refonte de l'interface, lot U1 moteur 1

Liste fermée, critères et preuves : [REFONTE-UI/U1-MOTEUR1-DOSSIER.md](REFONTE-UI/U1-MOTEUR1-DOSSIER.md) et
[REFONTE-UI/U1-MOTEUR1-RAPPORT.md](REFONTE-UI/U1-MOTEUR1-RAPPORT.md). Sept commits modifient `source/` et les bancs depuis
`d1f7f359` (`0b113ff8` à `537aa8b4`), autorisés au préalable par le feu vert du 18 décembre vers 11 h 54 (décisions citées
dans `DA-CYBERNETIC-DAY/DECISIONS.md`) ; `plugin/` et `ui/` inchangés. Validé par le propriétaire le 18 décembre 2026 vers
14 h 40 : « Oui, valider (Recommandé) ». `V1-DSP-FINAL-LOCK.md` est mis à jour : § 13, nouvelle référence du verrou.

## Amendement validé le 18 décembre 2026 — refonte de l'interface, U1 A1

Le [journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md) consigne les deux réponses du propriétaire vers 16 h 57.
Il a autorisé l’envoi d’A1, y compris la ligne d’aide des délais d’ENGINEERING, par « Oui, il l'envoie (Recommandé) ».
Il a approuvé la nouvelle référence protégée du moteur par « Oui, valider (Recommandé) ».

Le [§ 14 du verrou](V1-DSP-FINAL-LOCK.md) remplace `537aa8b4` par le commit publié
`1676f8011df72f8d7a2f7e3cc743ee0472fc7cc6`. Ses arbres `source/` et `plugin/` sont identiques à ceux du commit mesuré
`65164c73`. Le [rapport A1](REFONTE-UI/U1-A1-RAPPORT.md) et les relevés du commit local `34436c0c` sont publiés
sous `1dee8ae80ac223d7b2d8329dd97dbb521b4c6051`.

Les seuls écarts du cœur sont les 52 noms de paramètres et quatre libellés de sources des enveloppes ENV 1 à 4.
Les identifiants et le son sont conservés. Aucun changement dans `plugin/`. Le [registre Mac](TENSOR/PASSAGES-MAC/REGISTRE.md)
conserve le refus initial `ebd23023-1` et le passage conforme `65164c73-1` après les deux adaptations de tests autorisées.

## Amendement validé le 20 décembre 2026 — sûreté de sortie, S1 et S2

Après l’essai dans Reason, le propriétaire a répondu « Je valide, je publie » puis « Oui, adopter (Recommandé) »
le 20 décembre vers 10 h 10 ([journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md), question à 10 h 11).
Le [§ 15 du verrou](V1-DSP-FINAL-LOCK.md#15-amendement-validé-le-20-décembre-2026-sûreté-de-sortie-s1-et-s2)
remplace `1676f801` par les arbres de `29cea2ad`, vérifiés identiques dans la version publiée par le propriétaire
sous `4545e59a` et dans la branche distante à `a4a0df89`.

- `source/` — `609577dc1010653936b02a39bf0ddfc563efc1e6`
- `plugin/` — `090959b807457a662eb0247ac22d3f239c0822c9`

[S1](REFONTE-UI/SURETE-S1-RAPPORT.md), mesuré sur `9ddc1955`, active LIMITER à la création et à l’Init explicite,
conserve le réglage des sons restaurés et protège la sortie même sur OFF. [S2](REFONTE-UI/SURETE-S2-RAPPORT.md),
mesuré sur `29cea2ad`, ajoute la lecture du gain pour REDUCTION. Les 188 rendus S2 sont identiques à S1 au bit près.
Les passages [9ddc1955-1](TENSOR/PASSAGES-MAC/9ddc1955-1/resultats.txt) et
[29cea2ad-1](TENSOR/PASSAGES-MAC/29cea2ad-1/resultats.txt) sont conformes, chacun avec 686 PASS et les mêmes
19 FAIL historiques.

Le 19 décembre vers 23 h 41, le propriétaire avait choisi « −0,10 dB (Recommandé) » et « Protéger et signaler (Recommandé) ».
Seul Ring Destroyer dépasse ce seuil dans le corpus historique, en B, C et D. La crête de la série principale passe
de 2,099788189 à 0,998754799 (5 490 mots modifiés) et celle de T5b OFF de 2,143842936 à 0,998758376
(5 982 mots modifiés). La scène A reste silencieuse. La borne de −0,01 dBFS concerne les échantillons de sortie
du plugin. Les crêtes entre échantillons et le mixage de l’hôte restent hors garantie. Les réserves détaillées au
§ 15 sont maintenues.

## Amendement validé le 20 décembre 2026 — trajets de la scène FM, T1 à T3

Le 20 décembre à 15 h 02, le propriétaire a répondu « Valider, corriger les 2 points après (Recommandé) »
et « Après les 2 corrections (Recommandé) ». Après T3 et le diagnostic dans Reason, il a répondu vers
16 h 28 « Oui, valider, adopter, publier (Recommandé) » ([journal des décisions](DA-CYBERNETIC-DAY/DECISIONS.md)).
Le [§ 16 du verrou](V1-DSP-FINAL-LOCK.md#16-amendement-validé-le-20-décembre-2026-trajets-de-la-scène-fm) remplace la référence
`29cea2ad` par les arbres de `447d450e`, vérifiés identiques dans la version publiée par le propriétaire
sous `145c2eef` et dans `c95d6db4`.

- `source/` — `51b3b0ef1c7dc941644695d57c31fd6a0377c073`
- `plugin/` — `7e71356ada17bbc4703234684ee377751c5c3ceb`

[T1](TENSOR/PASSAGES-MAC/61546b9c-1/resultats.txt) (`61546b9c-1`) ajoute l’horloge, les quatre trajets
PAN/LVL et leur état. [T2](TENSOR/PASSAGES-MAC/e1ae0fba-1/resultats.txt) (`e1ae0fba-1`) ajoute la bande PATHS.
[T3](TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt) (`447d450e-1`) adapte l’aide et le départ en SYNC ON, START A.
Les trois passages sont conformes avec 686 PASS et les mêmes 19 FAIL historiques. Les 216 rendus sans trajet
et les 188 rendus protégés de T3 sont identiques au bit près à ceux du § 15.

SBDT4Probe a relevé dans Reason une position valide dès le premier bloc (PPQ 0, 120 BPM, 4/4).
Le niveau effectif d’OP1 suit le tracé, de 0,9847 au départ près de YOU à 0,2273 après Stop.
Aucun défaut démontré. Les premiers dessins restent inconnus. La sonde a été retirée et le VST3 installé
est intact. T3 conserve l’attente du premier repère pour les hôtes sans position musicale.
Les anciens lecteurs ne prennent pas en charge l’enveloppe PATHS. Les réserves de coût, de temps réel,
d’écoute, d’export et de sûreté détaillées au § 16 demeurent. La dérogation est close.

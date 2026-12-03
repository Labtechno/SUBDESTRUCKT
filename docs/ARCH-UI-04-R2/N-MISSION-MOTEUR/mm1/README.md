# MM-1 — R-30 : grave faux du gel S2 (état au 2026-12-03, vers 0 h)

Verrou levé pour MM-1 seul (décision du propriétaire, 23 h 10). **Aucune modification de `source/` n'est enregistrée :**
le prototype ci-dessous est gardé en fichier de différence et retiré du code ; `git diff 14392b2 -- source/` reste vide.

## Cause trouvée (mesure, avant correction)

Le défaut n'est **pas** propre au changement de fréquence d'échantillonnage : un gel S2 rejoué **à sa propre fréquence**
a déjà un grave faux. Le spectre gelé est resynthétisé **au centre de chaque bin** (avance de phase `2π·k·H/N`) : une
partielle tombe sur le centre d'un bin voisin (largeur de bin du moteur : 43,1 Hz ou 46,9 Hz selon la fréquence et le
suréchantillonnage). Note 45 (110 Hz), mesuré : **117,19 Hz à 48 kHz, 129,20 Hz à 44,1 et 88,2 kHz, 93,75 Hz à 96 kHz** : exactement les
valeurs entendues et mesurées à la séance d'écoute du 2026-12-01 (117 / 129 / 94 Hz). Journal : [mm1-avant-correction.log](mm1-avant-correction.log)
(MM1-01 FAIL, pire écart 21,7 % ; MM1-03 PASS 0,40 dB ; coût de référence MM1-04 : 250 ms pour 10 s gelées).

## Prototype n° 1 (non retenu)

Fréquence vraie de chaque pic par interpolation parabolique, bins du lobe verrouillés sur le pic
([mm1-prototype-1.diff](mm1-prototype-1.diff), [journal](mm1-prototype-1.log)) :

- même fréquence : grave juste (109,6 à 109,7 Hz pour 110 Hz, écart 0,25 à 0,33 %) ;
- autre fréquence : encore faux (jusqu'à 10,9 %), car le rééchantillonnage du spectre (en énergie, par bande) étale les
  pics avant qu'on les retrouve ;
- **régressions** : R2-01, R2-02, R2-03, R2-04 et R2-02R passent en échec (bandes faibles entre les harmoniques, qui
  dépendent désormais des phases). Critères non abaissés : prototype rejeté.

## Piste retenue pour la suite (à réaliser, critères inchangés)

Représenter le spectre gelé comme une liste de **partielles (fréquence vraie, amplitude)** relevées sur la grille de la
capture, plus un **résidu** (le reste du spectre) : à la restitution, chaque partielle est redessinée sur la grille de
destination avec le noyau exact de la fenêtre de Hann à sa fréquence vraie, le résidu est rééchantillonné en énergie
comme aujourd'hui. La capture enregistrée ne change pas de format (les anciens morceaux en profitent, décision « corriger
partout »). Critères : MM1-01 à MM1-05 du cahier des charges, et R2-01 à R2-05, R2-02R sans changement.

## Prototypes n° 2 à 4 (2026-12-02, 23 h 30 à minuit ; non retenus, code retiré de `source/`)

Modèle de partielles : position fractionnaire exacte de Grandke pour la fenêtre de Hann, noyau exact de la fenêtre,
phase qui avance de 2π·f·H/N ; à la restitution sur une autre grille, partielles relevées sur la grille de la capture et
redessinées sur la grille cible, résidu rééchantillonné en énergie. Critères inchangés, mesurés à chaque essai :

| Essai | MM1-01 grave | MM1-03 niveau | R2-01 | R2-02 | R2-02R | Coût (MM1-04, réf. 250 ms) |
|---|---|---|---|---|---|---|
| Avant correction | FAIL 21,7 % | PASS 0,40 dB | PASS | PASS | FAIL (a) 3,37 dB | 250 ms |
| n° 2 : partielles + résidu au centre des bins | **PASS 0,10 %** | **PASS 0,05 dB** | FAIL 0,81 dB | FAIL 18,3 dB (bande 250 Hz à 96 kHz) | **PASS** (a) 0,58 dB | 305 ms (+22 %) FAIL |
| n° 3 : n° 2 + résidu nul près des partielles | PASS 0,08 % | FAIL 2,36 dB | **PASS** 0,36 dB | FAIL 17,7 dB | FAIL (a) 1,92 dB | 280 ms (+12 %) |
| n° 4 : partielles seules, énergie de chaque région | PASS 0,10 % | FAIL 2,36 dB | FAIL 0,85 dB | FAIL 27,7 dB | FAIL (a) 1,89 dB | 272 ms |

Journaux : `mm1-prototype-2.log` à `-4.log` ; code du n° 4 : `mm1-prototype-4.diff` ; test MM1-01 / MM1-03 / MM1-04 :
`mm1-test.diff`.

**Ce qui est acquis** : la cause (resynthèse au centre des bins) et le principe de la correction (partielles à leur
fréquence vraie) : le grave est juste à 0,1 % près dans les 32 couples, à toutes les fréquences. **Ce qui reste** : les
bandes faibles situées entre deux harmoniques (250 Hz pour une note à 110 Hz) et l'écart entre une trajectoire
continuée et une trajectoire restaurée (R2-01) dépendent encore de la façon dont le résidu est traité ; et le coût doit
redescendre sous +10 %. Prochaine étape : mesurer précisément d'où vient l'énergie de ces bandes dans la référence (le
résidu au centre des bins, c'est-à-dire le défaut lui-même, ou la fuite des partielles), puis décider avec le
propriétaire si un critère écrit pour l'ancien comportement doit être relu (jamais abaissé sans sa décision).

**Erreur de méthode déclarée (2026-12-02, 23 h 41)** : le commit `4bdc0aae` (documentation seule) a été poussé alors
qu'une exécution de la CI était encore en cours : la boucle d'attente s'est arrêtée au bout de dix minutes sans
retrouver la CI au repos, et l'envoi a suivi dans la même commande au lieu d'être refait après une vérification séparée.
Aucun code n'était concerné. Règle rappelée : vérifier la CI au repos dans une commande séparée, puis pousser.

## Correction retenue (version n° 5, 2026-12-03, 8 h 30 à 11 h)

Construite sur les acquis des prototypes, avec quatre causes trouvées par mesure et corrigées une à une :

1. **Phases et grille de trames fixées à l'application d'une capture** (R2-01, R2-03, R2-04) : les phaseurs du gel
   repartent d'un état fixe et la prochaine trame de synthèse tombe au premier échantillon qui suit l'application ; une
   capture restituée donne donc le même son quel que soit le moment où elle est appliquée (référence, restauration
   suspendue, rendu hors temps réel : écart 0,000 dB).
2. **Signe du noyau dans la synthèse** : la première écriture du lobe donnait un signe faux aux bins situés entre 1 et 2
   bins du pic ; le niveau d'une partielle dépendait alors de sa position (jusqu'à 2,4 dB). Trouvé avec des spectres de
   synthèse (lobe exact, bruit, plat, partielles serrées) : après correction, puissance de sortie / énergie d'analyse
   constante à ±1 % pour toutes ces formes.
3. **Même gain pour les partielles et le résidu** : un lobe resynthétisé de façon cohérente rend toute la puissance de la
   sinusoïde, alors que des bins indépendants (le gel d'avant MM-1) en rendent les 2/3 ; les partielles sont donc
   jouées avec un gain √(2/3), ce qui **garde le niveau du gel d'avant MM-1** et le même gain pour tout le spectre.
4. **Résidu sans double compte, région par région**, et **phases de départ du résidu dispersées** (suite fixe du nombre
   d'or) : l'énergie de chaque région du spectre est conservée, et le résidu d'un bin ne s'ajoute plus en phase avec la
   partielle voisine de même fréquence.

Estimation des partielles : pics au-dessus de -80 dB du maximum de la trame, position fractionnaire exacte de Grandke
pour la fenêtre de Hann, deux passes de correction retirant l'énergie des lobes voisins, amplitude au sens des moindres
carrés sur trois bins. Capture restituée sur une autre grille : partielles relevées sur la grille de la capture et
redessinées sur la grille cible, résidu rééchantillonné en énergie. Le format des captures ne change pas : les anciens
morceaux en profitent (décision « Oui, corriger partout »).

### Mesures (Linux, 2026-12-03 ; journal `mm1-correction-g43ta.log`)

| Critère | Avant | Après |
|---|---|---|
| **MM1-01** grave principal, 32 couples Fc → Fr, scie et Metal | FAIL 21,7 % | **PASS 0,08 %** (110 Hz rendu entre 109,95 et 110,07 Hz) |
| **MM1-02** = R2-02R (a) sans abaisser le seuil | FAIL 3,37 dB (échec connu) | **PASS : R2-02R entier passe** ((a) 0,68 dB, (b) 0,12 dB, (c) 0,00 dB) |
| **MM1-03** niveau à une autre fréquence | PASS 0,40 dB | **PASS 0,03 dB** |
| **MM1-04** coût d'un moteur gelé (mesure locale alternée, mêmes binaires, 3 fois) | 262,7 / 262,7 / 263,5 ms | 279,5 / 276,5 / 276,9 ms : **+5,2 % ≤ +10 %, PASS** |
| R2-01, R2-03, R2-04, R2-05 | PASS | **PASS** (R2-01 : 0,000 dB) |
| R2-02 (échec connu) | FAIL 2,06 dB | FAIL 2,29 dB : 44,1 kHz désormais dans la tolérance (0,42 dB), 96 kHz : une seule bande hors tolérance (250 Hz, bande faible entre deux harmoniques, -2,28 dB) |
| Suite complète du cœur (188 critères) | — | **aucune autre différence** avec la référence (comparaison critère par critère) |

Points déclarés :

- **R2-02R passe désormais** : il reste inscrit comme échec connu dans `tests/known_failures.txt`, que je ne modifie pas
  (règle) ; la barrière le signale comme information. **Décision du propriétaire** : le retirer de la liste.
- **R2-02 reste un échec connu** : la seule bande hors tolérance à 96 kHz est une bande faible située entre deux
  harmoniques, qui ne contient que la fuite du lobe de l'harmonique 220 Hz ; sa grille (46,9 Hz) ne la résout pas (moins
  de deux bins), ce que R2-02R traite justement en ne jugeant que les bandes résolubles.
- **Changement audible voulu** : le gel S2 (capture restituée ou gel en direct) sonne maintenant à la bonne hauteur ;
  le niveau d'ensemble reste celui d'avant. Le moment exact où les trames démarrent après l'application d'une capture
  change (aligné sur l'application).
- MM1-04 n'est pas un critère de la CI (temps dépendant de la machine) : mesure locale déclarée.
- **MM1-05 (écoute A/B dans Reason par le propriétaire) reste à faire** : clôture de MM-1.

### Recette macOS (CI du commit `9274b068`, run 47065198013, 2026-12-03)

Workflow ARCH-G4 (macos-15 arm64) : **succès** ; barrière **PASS**. Tests du cœur (job principal et passage sous
RTSan) : **MM1-01 PASS 0,08 %**, **MM1-03 PASS 0,03 dB**, **R2-02R PASS** ((a) 0,68 dB, (b) 0,12 dB), mêmes valeurs
que sous Linux ; R2-02 reste un échec connu (2,285 dB, bande de 250 Hz à 96 kHz, comme sous Linux). La barrière écrit
« information : l'échec connu core:R2-02R passe désormais (liste à revoir) » : retrait de la liste à décider par le
propriétaire. Nouvelle référence du verrou de `source/` : `9274b068`.

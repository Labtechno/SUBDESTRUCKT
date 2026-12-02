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

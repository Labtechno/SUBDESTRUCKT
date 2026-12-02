# MM-1 — R-30 : grave faux du gel S2 (état au 2026-12-02, 23 h 45)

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

# Formant · proposition de compensation de niveau

21 décembre 2026 · Rapport pour Claude · **À valider avant code et mesure**

Le propriétaire a décidé « Garder −12 à +12 » et « Oui, compenser (Recommandé) »
([journal](../DA-CYBERNETIC-DAY/DECISIONS.md), 9 h 28, `397a63a4`). Je propose de viser
**1 dB sous le niveau efficace du filtre coupé**, avec une exigence de **−3 à +3 dB par cas par rapport au filtre coupé**.
Ce léger retrait laisse de la marge aux crêtes. Il faudra la vérifier.

Sur Init, WT seul, C2, RES 0,85, Claude a relevé des crêtes de −15,2 dB filtre coupé,
−9,7 dB avec Multimode et −40,3 dB avec Formant. L’écart de 25,1 dB concerne deux crêtes
dans une configuration. Appliquer +25,1 dB partout risquerait de trop amplifier une voyelle
dont une bande coïncide avec une harmonique de la note. Le +24 dB d’OUT a servi à l’écoute.
Pour la comparaison, OUT reste à 0 dB. Aucun preset ne sera réécrit.

## 1. Règle proposée

Un seul multiplicateur positif par filtre Formant, commun aux deux canaux. L’appliquer à la somme
des trois bandes (0,50 / 0,30 / 0,20), **après** le suivi d’énergie existant et **avant** MIX.
Le type effectivement actif doit être 5, y compris pendant les fondus. Le signal sec, les fréquences,
les largeurs, les mémoires, la phase, les proportions des bandes, la stéréo, l’excitation et les fondus
gardent leur calcul. Aucun réglage supplémentaire. OUT, MIX, limiteur et garde de sortie restent intacts.

Le gain dépend des réglages et de la hauteur, sans détection de volume sur la musique.
À réglages et note fixes, doubler l’entrée doit doubler la sortie du filtre. Une pause ne doit
entraîner aucune montée du gain. La seule révision du § 1.2 du [plan](FORMANT-PLAN.md)
est cette compensation déterministe sur la partie filtrée.

### Calcul proposé, à effectuer après accord

1. Prévoir hors du traitement audio la fraction de puissance transmise pour une dent de scie.
   Pour chaque canal, prendre la hauteur de la note en demi-tons relatifs à MIDI 60, moins la
   transposition effective du canal (SHIFT, KEY et SPREAD, bornée comme aujourd’hui à ±24).
   Utiliser la hauteur aussi avec KEY à zéro, uniquement pour le gain. Si elle manque, conserver
   la dernière hauteur valide, MIDI 60 à l’initialisation. Aucun changement de suivi des centres.
2. Pour une hauteur relative d en demi-tons, prendre f = 261,6255653005986 × 2^(d/12) Hz.
   Comme modèle de calibration, pour chacune des 256 premières harmoniques h, prendre
   u = h × f / Fⱼ et Hⱼ = 1 / [1 + i × Q × (u − 1/u)], avec Q = 5 + 19 × RES et les
   centres Fⱼ du plan à la position VOWEL effectivement parcourue, avant transposition.
   Calculer **R = Σ(|0,50 H₁ + 0,30 H₂ + 0,20 H₃|² / h²) / Σ(1/h²)**.
   La somme complexe tient compte des déphasages. Ce modèle sert seulement à établir le gain.
   Le filtre numérique existant reste la référence pour la forme et les mesures.
3. Proposer une table fixe de 73 hauteurs (−48 à +24 par demi-ton), 15 positions (huit voyelles
   et sept milieux) et cinq RES (0 / 0,20 / 0,60 / 0,85 / 1). Interpoler linéairement
   10 log₁₀ R sur les trois axes, prolonger aux extrémités par la valeur de bord puis revenir en puissance.
   Linked utilise R directement. Dual Mono utilise (R gauche + R droite) / 2. Ne jamais corriger
   les canaux séparément. Le gain cible en dB vaut **−1 − 10 log₁₀ R**, limité à **[0, +36] dB**.
   Ce plafond proposé limite le rattrapage des creux. Chaque atteinte du plafond sera relevée.
4. Mettre à jour la cible au plus une fois par milliseconde (pas de N = plafond(Fs / 1 000)
   échantillons moteur, indépendant des blocs). Initialiser au premier réglage après remise à zéro.
   Ensuite avancer en dB d’une fraction 1 − exp(−N / (0,020 × Fs)) de l’écart à chaque pas,
   avec pente limitée à 1 dB/ms. Répartir cette variation uniformément en dB sur les N échantillons
   suivants, sans saut au raccord. Réutiliser les calculs constants. Les centres et VOWEL continuent
   leur parcours à chaque échantillon. Tester aussi le changement de note, le relâchement et la reprise.

La table n’est pas un témoin de mesure. Le comportement réel peut s’écarter du modèle, notamment
entre deux harmoniques, en mouvement ou aux extrêmes de SHIFT. Si la cible ou la garde CPU échoue,
arrêt et relevé du cas exact avant toute autre règle.

## 2. Critères à figer avant les essais

**Niveau.** Injecter à l’entrée du module la même dent de scie mono sur les deux canaux,
harmoniques en 1/h sous Nyquist, phase et niveau identiques pour chaque paire, crête d’entrée
−18 dBFS. Aucun ajustement par voyelle. Enregistrer filtre coupé, Formant actuel, candidat
et Multimode comme repère d’écoute. Même état initial, MIX 100 %, OUT 0 dB, EXCITE coupé,
KEY et SHIFT à zéro. Mesurer sur les deux dernières secondes de trois secondes de tenue.
Sur N trames, RMS = √(Σ(G² + D²) / (2N)). Comparer 20 log₁₀(RMS candidat / RMS coupé).
Toute référence silencieuse invalide le cas. Conserver aussi les deux canaux séparés.

- A, È, É, I, U, EU, O, OU × C2, C3, C4 (MIDI 36, 48, 60) × RES 0,20 / 0,60 / 0,85
  × Linked et Dual Mono (SPREAD 0,5), soit **144 cas** par emplacement, fréquence et qualité.
  Refaire Dual Mono à SPREAD 0 et 1. Consigner les hauteurs en Hz et inclure aussi MIDI 72
  pour couvrir le décalage possible de nom d’octave dans l’hôte.
- WT, FM et GLOBAL séparément, 44,1 / 48 / 88,2 / 96 kHz, Eco, Normal et High.
  Exiger **|écart| ≤ 3 dB** pour chaque combinaison ci-dessus, sans moyenne entre voyelles,
  notes ou modes. Publier extrêmes, identifiants, RMS, gain appliqué et crêtes.
  Relever à part les sept milieux, SHIFT ±12 et KEY 0,5 / 1 pour déceler les écarts hors cible.
- Refaire en situation l’écoute Init, WT seul, note du C2 de Reason vérifiée, RES 0,85,
  OUT 0 dB, A et I, puis triangle lent sur les huit voyelles. Relever les niveaux à l’entrée
  et à la sortie du filtre puis à la sortie de l’instrument. Couper le métronome à l’écoute.

**Crêtes.** Contrôler aussi les attaques, transitions et fins de notes. Sur la grille nominale et
l’essai Init, exiger zéro écrêtage, crêtes sous 0 dBFS à la sortie du module et aucune intervention
du limiteur ni de la garde de sortie pour obtenir le résultat. Relever avant les protections et
après, sans les désactiver dans le produit. Une compensation positive ne garantit pas de marge
pour toute entrée arbitrairement forte, en particulier un sinus résonant avec OUT déjà à +24 dB.
Éprouver ces cas séparément, y compris les anciens réglages d’écoute. Conserver FO-STABLE intégral,
la borne −0,01 dBFS et le relevé des réductions. Signaler toute saturation ou besoin de protection
supplémentaire et s’arrêter. Aucune compression ni écrêtage ajouté.

**Forme et mouvement.** Conserver [FO-HZ, FO-GLISSE et FO-STABLE](FORMANT-PLAN.md#61-son-et-mesures-des-voyelles).
Calculer dans le banc le gain théorique indépendamment du produit, sans le déduire du signal mesuré.

- Chaque bande brute garde 0 ±0,1 dB à son centre. Avec le gain déclaré G en dB,
  exiger G ±0,1 dB sur chaque contribution isolée avant pondération. Vérifier la somme
  pondérée avec ce même facteur. Conserver les centres, largeurs, trois maxima à RES maximal,
  erreur complexe ≤ 0,0001 sur 2 048 fréquences et toutes les tolérances de F1.
- Contrôler échantillon par échantillon le produit de la sortie brute par le gain prévu,
  sur sinus, dent de scie et bruit fixe. Erreurs maximales 10⁻⁵ en amplitude et 2 × 10⁻⁵
  en différence successive. Garder les balayages de 7 s et 70 ms et les sauts de FO-GLISSE.
  Ajouter VOWEL, SHIFT et RES seuls puis combinés, en automation et par MATRIX, franchissements
  de cellules et de blocs, notes liées et silences. Exiger une variation du gain ≤ 1 000/Fs dB
  par échantillon après initialisation. Refuser sur copie un gain manquant, un saut et une bande
  modifiée. Vérifier à l’écoute les sept raccords dans les deux sens, sans clic ni crépitement.

**Identité et coût.** Reprendre FO-SON intégral contre le § 16, les 125 triplets historiques,
les presets et les 927 comparaisons de sûreté. Zéro bit différent pour les anciens types.
Sur copies des cinq témoins Reason 012, 123, 234, 340, 401, vérifier les choix et comparer
octet par octet les réexports WAV au § 16 après essai du candidat (88 200 Hz, tampon 512,
24 bits stéréo, 8 s, sans dithering). Séparer cette recette des preuves du banc.

Refaire FO-RT et les 144 cas FO-CPU du § 6.2, premier résultat valide, sept paires alternées,
256 blocs de chauffe et 2 048 mesurés. Conserver +0,5/+1 point à vide et +2/+5 en charge.
Selon `0d9a4751`, conserver les huit FAIL historiques `96000-{64,512}-{0,1}-V-3{L,D}M`
au bilan. Seuls ces identifiants admettent l’exception, avec hausse brute au plus **+0,849216**
en médiane et **+1,093650** au p95. La campagne précédente atteint déjà ce dernier maximum.
Tout dépassement ou autre FAIL impose l’arrêt.

## 3. Périmètre et suite

- Produit proposé dans `source/dsp/Formant.h` (table et lissage) et `source/dsp/Filters.cpp`
  (seule application du gain au type 5). Preuves privées dans `tests/formant/Bandes.cpp`,
  `Rendus.cpp` et `run.py`. Aucun changement de registre, d’état, de plugin, de témoin,
  de test historique, de limite ou du verrou § 16.
- La décision d’affichage `4dfe1b00` est déjà réalisée. Nom seul à moins de 1/140,
  sinon « X → Y », valeur directe et modulée. Le passage Mac `999f8cfd-1` est conforme.
  Après rebasage, les arbres source, plugin, ui et tests de `656816d9` sont identiques
  à ceux du commit mesuré. Refaire FO-UI sur le candidat avec les 282 vérifications.
- Après accord, déclarer avant mesure, figer les références, préparer la table et le candidat,
  vérifier les critères puis effectuer un nouveau passage Mac officiel sur le commit local.
  Fournir la commande d’essai seulement après conformité. La recette Reason sur le candidat
  reste alors à faire. Aucune publication.

**Question pour Claude** — Validez-vous cette règle de gain, la grille de mesure et la seule
adaptation de gain de crête F1 décrite ci-dessus avant le début des travaux ?

- [ ] Oui, valider la règle et le protocole.
- [ ] Revoir la proposition avant code et mesure.

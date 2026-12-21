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

## 4. Rapport d’arrêt du 21 décembre 2026 · premier écart de niveau

**25 PASS et 1 FAIL sur 26 comparaisons effectuées.** La série s’est arrêtée sur le
bruit blanc à **−7,341695 dB** du filtre coupé. La borne basse de −6 dB est franchie
de **1,341695 dB**. Aucune reprise. Aucune autre règle appliquée.

Claude a validé le document initial `6310dd15` (devenu `20be8e1f`) par délégation.
Le journal `425871b7` ajoute le contrôle ±6 dB et zéro écrêtage sur bruit blanc et Init complet,
les changements de note et le maintien du gain sans note. Déclaration avant mesure dans
[le registre](../REMISE-EN-ORDRE-CI.md). Les arbres source de la référence locale,
de `999f8cfd` et de `625f6c5d` sont identiques. Copie exportée avant modification et
compilée séparément pour comparer les deux versions sur la même entrée.

### Cas exact

WT, A, MIDI 48 (130,812783 Hz), RES 0,20, Linked, SHIFT, KEY et SPREAD à zéro.
MIX 100 %, OUT 0 dB, EXCITE coupé. Hôte 44 100 Hz, Eco, module à 88 200 Hz.
Entrée mono dupliquée, crête −18 dBFS, bruit xorshift32 initialisé à 0x425871b7.
Trois secondes par entrée. Niveaux efficaces en dBFS sur les deux dernières secondes
et crête du candidat sur les trois, directement au module avant les protections.

| Entrée | Coupé | Multimode | Formant F2 | Compensé | Crête compensée | Écart au coupé | Verdict |
|---|---:|---:|---:|---:|---:|---:|---|
| Dent de scie | −24,183142 | −24,328307 | −45,830530 | −25,189403 | −14,645070 | −1,006260 | PASS ±3 |
| Bruit blanc | −22,780838 | −37,688315 | −50,763661 | −30,122534 | −16,460614 | −7,341695 | FAIL ±6 |

Le modèle demande **+20,641127 dB** pour ces deux entrées, loin du plafond de +36 dB.
Le banc indépendant retrouve le signal F2 multiplié par ce gain, avec une erreur maximale
de 1,71 × 10⁻¹⁶ en amplitude sur la fenêtre stable. Aucune saturation observée sur cette paire.
Le filtre brut atténue le bruit de 27,982823 dB et la dent de scie de 21,647388 dB.
La répartition d’énergie entre les bandes diffère selon la source. À réglages et note fixes,
la table calibrée sur la dent de scie applique le même gain aux deux. Le modèle respecte donc
la règle de calcul mais manque la cible sur le bruit. Cette seule paire ne permet pas de
conclure pour les autres réglages.

### Étendue du relevé privé

Les 24 premiers contrôles couvrent A, MIDI 36, les trois RES, Linked et Dual Mono
(SPREAD 0,5 / 0 / 1), les deux entrées. La dent de scie passe ensuite à MIDI 48,
puis le bruit échoue. Le relevé du banc est conservé sous `level-44100-0.txt`.
SHA-256 `d1ea918a4545cae5df11f3a6ee256641bec60a3076e9529108169aa7bfcdbfeb`.

Candidat local non livré. Modifications du produit dans `Formant.h` et `Filters.cpp`,
premier banc de niveau dans `Bandes.cpp` et `run.py`. `Rendus.cpp` intact.
Le reste de la grille, Init complet, changements de note, DRONE, silences, contrôles F1
et F2 complets, témoins, CPU et passage Mac officiel restent à faire après décision.
Aucune commande d’essai pour ce candidat. Aucun changement de seuil, de verrou ou de témoin.

## 5. Reprise du 21 décembre 2026 après 892b4f3e · arrêt au cas 92

**91 PASS, 1 FAIL.** Sur bruit blanc, Formant est à **−6,206857 dB de Multimode**.
L’écart dépasse de 0,206857 dB la limite de 6 dB. Arrêt à la première violation,
sans autre mesure. Le § 4 et son relevé d’origine restent intacts.

Avant reprise, déclaration dans [le registre](../REMISE-EN-ORDRE-CI.md) et
[les retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Selon la décision de Claude
par délégation du propriétaire à 12 h 27, pour le bruit et Init complet, la borne basse
devient Multimode moins 6 dB, la borne haute reste le filtre coupé plus 6 dB.
Le banc initialise Multimode aux valeurs d’usine, dont Linked et CUTOFF 1 000 Hz,
puis impose le type et le même RES que Formant. Chaque filtre reçoit les mêmes échantillons.
La dent de scie garde ±3 dB du filtre coupé. Les empreintes de Formant.h et Filters.cpp
sont inchangées depuis le § 4. Le banc a repris au premier cas sur un nouvel export
de la même référence, sans modifier la règle de gain.

Le précédent cas WT / A / MIDI 48 / RES 0,20 / Linked est repassé à la comparaison 26.
Sur bruit blanc, Formant à −30,122534 dBFS dépasse Multimode à −37,688315 dBFS de
7,565781 dB et reste 7,341695 dB sous le filtre coupé. Les deux bornes sont respectées.

### Premier écart de la reprise

WT, A, **MIDI 72** (523,251131 Hz, octave complémentaire prévue au § 2), RES 0,85,
Formant Dual Mono, SPREAD 0,5. Même préparation et mêmes fenêtres qu’au § 4.
Hôte 44 100 Hz, Eco, module 88 200 Hz. Les valeurs sont en dBFS, les écarts en dB.

| Entrée | RMS coupé | RMS Multimode | RMS Formant F2 | RMS compensé | Crête compensée | Écart au coupé | Verdict |
|---|---:|---:|---:|---:|---:|---:|---|
| Dent de scie | −24,146971 | −18,356844 | −42,981009 | −25,127963 | −15,086948 | −0,980992 | PASS |
| Bruit blanc | −22,780838 | −30,574021 | −54,633925 | −36,780878 | −18,832094 | −14,000040 | FAIL |

Pour le bruit blanc, l’intervalle admis est [−36,574021, −16,780838] dBFS.
Le signal brut se situe 24,059903 dB sous Multimode. Le gain prévu et appliqué est
+17,853046 dB, commun aux deux entrées. Le plafond de +36 dB n’est pas atteint.
Sur le bruit, écart maximal au calcul indépendant de 1,98 × 10⁻¹⁶ en amplitude.
Le gain calibré pour la dent de scie laisse donc cette entrée sous la borne basse.

**Portée.** 46 dents de scie conformes (écarts de −1,015281 à −0,980652 dB),
45 bruits conformes et un bruit hors cible. Aucune crête compensée au-dessus de
−11,921905 dBFS sur les 92 comparaisons. Relevé privé de la reprise
`comp892b4f3e/level-44100-0.txt`, SHA-256
`fffe81dfa91b333af648de15c38b227ae3db1a286acc66ee874a213019314fd0`.

Pas de suite de grille, d’Init complet, de changements de note, de DRONE, de silences,
de validation F1/F2 complète, de témoins, de CPU ni de passage Mac officiel pour ce candidat.
Travail local conservé sans livraison, installation ou publication. Nouvelle décision attendue.

## 6. Grille complète du 21 décembre 2026 après de336750

**Le candidat échoue.** La dent de scie atteint la cible sur toute la grille.
La même règle de gain ne permet pas de respecter toutes les exigences sur le bruit
et Init. Les §§ 4 et 5 conservent les deux arrêts précédents. Ils ne sont pas
ajoutés aux effectifs de cette troisième campagne.

Le produit a les mêmes empreintes qu’aux deux premiers essais. Référence avant
compensation exportée de `0d9951ae`, arbre source identique à F2. Registre de tests
complété avant mesure. Aucune publication, aucune installation, aucun changement de verrou.
Les preuves détaillées sont conservées sur le Mac dans
`~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/Formant-Compensation-de336750/`.
Le fichier `grille.csv` donne chaque identifiant, les trois niveaux efficaces,
la crête du candidat et le verdict. SHA-256
`b19681e9c0d9db595f08d78d416ea544217aff033d28c6fb15aa229e638c1027`.
Les journaux de `niveaux/` donnent aussi les deux canaux, le gain et le témoin F2
pour les signaux synthétiques. Le champ modelError du CSV n’est mesuré que
sur ces deux signaux. Pour Init, se reporter aux mesures de niveau.

### 6.1 Les 41 472 comparaisons de niveau

Pour chaque signal, quatre fréquences × trois qualités × trois emplacements ×
huit voyelles × quatre notes × trois RES × quatre configurations stéréo.
Le bruit et la dent de scie ont la même crête d’entrée, −18 dBFS.
Pour Init, on enregistre dans le moteur le signal stéréo WT + FM sans normalisation,
juste avant GLOBAL, avec la vélocité 100. On vérifie les deux composantes et leur somme
à chaque trame, puis on présente cette même somme aux trois emplacements séparément.
Cette comparaison de modules diffère d’une écoute dans Reason où WT et FM
reçoivent chacun leur branche. Le niveau du module est mesuré avant les protections.

| Entrée | PASS | Sous la borne basse | Au-dessus de la borne haute RMS | Crête ≥ 0 dBFS | Total |
|---|---:|---:|---:|---:|---:|
| Dent de scie | 13 824 | 0 | 0 | 0 | 13 824 |
| Bruit blanc | 12 723 | 1 101 | 0 | 0 | 13 824 |
| Init complet | 3 564 | 6 666 | 0 | 3 594 | 13 824 |
| Ensemble | 30 111 | 7 767 | 0 | 3 594 | 41 472 |

Vérification indépendante des 41 472 clés et des verdicts à partir des RMS et crêtes.
Aucun double compte. Chaque emplacement a 367 bruits trop faibles, 2 222 Init trop
faibles et 1 198 crêtes Init hors cible. Les écarts ne se limitent pas à l’octave complémentaire.

| MIDI | Bruit sous Multimode −6 | Init sous Multimode −6 | Init crête ≥ 0 |
|---|---:|---:|---:|
| 36 | 0 | 3 240 | 0 |
| 48 | 201 | 2 196 | 0 |
| 60 | 468 | 576 | 1 944 |
| 72 | 432 | 654 | 1 650 |

- Dent de scie de −1,044669 à −0,952542 dB du filtre coupé. Crête maximale −10,573614 dBFS.
  Le calcul indépendant retrouve le signal F2 multiplié par le gain sur les deux entrées
  synthétiques à moins de 1,08 × 10⁻¹⁵ en amplitude sur la fenêtre stable.
- Bruit au minimum à −16,059270 dB de Multimode sur È, MIDI 72, RES 0,85, Linked,
  48 kHz Eco. Valeur maximale par rapport au filtre coupé +1,298422 dB.
- Init au minimum à −15,605078 dB de Multimode sur OU, MIDI 72, RES 0,85, Linked,
  44,1 kHz High. Valeur maximale par rapport au filtre coupé +0,780418 dB.
  Crête maximale **+4,895127 dBFS** sur O, MIDI 72, RES 0,85, Dual Mono, SPREAD 0,5,
  48 kHz Eco. Sur ce cas, Multimode culmine aussi au-dessus de zéro (+3,215206 dBFS).
  Une crête flottante interne hors cible ne démontre pas à elle seule une coupure
  du signal dans le fichier livré.

### 6.2 Pourquoi une autre table fixe ne suffirait pas

À configuration identique, la variation de gain encore permise par la dent de scie
est au plus 3 dB moins son écart actuel au filtre coupé. Le rattrapage minimal d’une
autre entrée vaut −6 dB moins son écart actuel à Multimode. Si le second excède
le premier, les deux plages sont disjointes, même avant le contrôle des crêtes.

Cela arrive pour **501 couples dent de scie / bruit** et **1 806 couples dent de scie / Init**,
dont 249 et 1 530 respectivement sur les seules notes MIDI 36, 48 et 60.
Ces effectifs sont des comparaisons par paire. Ne pas les additionner entre eux.

- OU, MIDI 60, RES 0,85, Dual Mono, SPREAD 0,5, 96 kHz High. Le bruit est à −15,400090 dB
  de Multimode. Il exige +9,400090 dB supplémentaires. La dent de scie est à −1,001976 dB
  du filtre coupé et autorise au plus +4,001976 dB.
- È, MIDI 60, RES 0,85, Linked, 44,1 kHz Eco. Init exige +6,932583 dB supplémentaires.
  La dent de scie autorise au plus +3,995418 dB.

L’énergie réellement présente dans les trois bandes dépend de l’entrée. Le gain actuel
s’appuie sur la répartition des harmoniques de la dent de scie. Augmenter le gain
uniformément aggraverait aussi les dépassements de crête. Proposition soumise à décision
dans la boîte de Claude, sans nouvelle loi appliquée.

### 6.3 Mouvement et stabilité

Les 72 parcours de notes (12 couples fréquence / qualité, trois emplacements, notes liées
ou doubles croches à 120 BPM) satisfont les contrôles de mouvement. DRONE conserve la
hauteur de la dernière note et le gain reste fixe au repos. Pente maximale 0,163232 dB/ms.
Écarts au calcul indépendant sous 2,54 × 10⁻¹³ en amplitude et 1,13 × 10⁻¹⁴ en différence
successive. Ces résultats ne remplacent pas une écoute. La crête de gauche mesurée à la
sortie du filtre dépasse aussi 0 dBFS dans 52 parcours, hors décompte de la grille statique.

Douze séries FO-HZ, FO-GLISSE et stabilité de la banque isolée conformes. Erreur de gain
≤ 0,000061 dB. Les trois emplacements intégrés passent la réponse complexe, les transitions,
les sauts, les queues et les 648 combinaisons par couple fréquence / qualité.

**FO-STABLE moteur en échec sur les 12 séries.** Les douze premiers refus sont conservés.
Le relevé intégral des mêmes scènes de 61 s compte 11 931 784 valeurs de canal au-delà
de −0,01 dBFS avant la protection finale du plugin. Trois filtres simultanés, RES maximal,
64 liaisons et excitations. La crête atteint 5,30735 en amplitude, soit +14,50 dBFS.
Aucun passage dans le limiteur du moteur dans cette configuration. Le retour après PANIC
est silencieux. Appliquée à une copie, la fonction de sûreté du § 15 ramène le maximum
à 0,998825 environ, sous la borne exacte. Ce diagnostic laisse les 12 FAIL intacts.
La compensation augmente le signal avant les protections, y compris les excitations.
Conserver ce témoin de surcharge pour toute étude de correction.

### 6.4 Contrôles indépendants

- FO-RT, 22 056 blocs sans allocation, libération, verrou, attente ni entrée-sortie interceptés.
- FO-UI, 9 contrôles sans échec, dont 282 légendes (141 directes et 141 modulées),
  18 prises, 72 dispositions et 4 320 cycles au repos.
- FO-SON, 16 séries de 792 scènes à 44,1 / 48 / 88,2 / 96 kHz, blocs 64 et 257,
  commandes fixes ou en mouvement. Identité à l’octet près avec le § 16, y compris
  les 125 triplets historiques. Inversion d’un bit et décalage d’une latence rejetés.
  Références vérifiées avant et après. Les cinq paires de WAV d’archives
  447d450e et 625f6c5d restent identiques. Aucun nouveau rendu Reason du candidat.
- Complément de niveau, 5 616 PASS sur dent de scie à RES 0,85, Linked. Les sept milieux
  et les huit voyelles à SHIFT ±12 et KEY 0,5 ou 1 donnent de −1,237797 à −0,952985 dB
  du filtre coupé. Crête maximale −12,509164 dBFS.
- Modulations, 288 PASS. VOWEL, SHIFT et RES séparés et ensemble, mouvement des
  paramètres et MATRIX. Pente maximale 0,732513 dB/ms. Le contrôle distingue une
  suppression de gain, un saut et une variation de la première bande sur copies en mémoire.

### 6.5 FO-CPU · échec de la campagne complète

144 cas distincts, un essai par cas, aucune reprise. 134 PASS, 10 FAIL bruts,
dont 4 couverts par la garde `0d9a4751` et **6 bloquants**. Les 72 cas en charge
passent. Tous les FAIL concernent trois Formant avec VOWEL modulé, TENSOR coupé.
Hausses en points de temps de bloc, calculées sur les valeurs brutes des sept paires.
0 désigne Init et 1 Cross Metal. L désigne Linked et D Dual Mono.

| Cas | Médiane | p95 | Décision |
|---|---:|---:|---|
| 48000-64-1-V-3DM | 0,531225 | 0,625050 | Hors exception |
| 48000-512-1-V-3DM | 0,541800 | 0,5746125 | Hors exception |
| 96000-64-0-V-3LM | 0,750000 | 0,831150 | FAIL couvert |
| 96000-64-0-V-3DM | 0,943800 | 1,018800 | Dépassement médiane |
| 96000-64-1-V-3LM | 0,787500 | 0,993900 | FAIL couvert |
| 96000-64-1-V-3DM | 0,975000 | 1,124850 | Dépassement médiane et p95 |
| 96000-512-0-V-3LM | 0,77109375 | 0,8242125 | FAIL couvert |
| 96000-512-0-V-3DM | 0,9328125 | 1,0249875 | Dépassement médiane |
| 96000-512-1-V-3LM | 0,830071875 | 0,8687625 | FAIL couvert |
| 96000-512-1-V-3DM | 1,054678125 | 1,0750125 | Dépassement médiane |

À 48 kHz, la médiane dépasse +0,5. À 96 kHz, les bornes des huit cas nommés
restent +0,849216 et +1,093650. Les dépassements concernent tous Dual Mono,
qui évalue deux transpositions. Le banc mesure le coût du bloc complet. Il ne permet
pas d’attribuer l’écart à une instruction particulière. Proposition de profilage
sur copie après décision, sans approximation ni modification de seuil.

**Arrêt avant livraison.** Le passage Mac officiel et l’essai du candidat dans Reason
restent suspendus. Aucun résultat de la version précédente ne valide ce candidat.
La [question groupée](BOITE-CLAUDE.md) porte sur les incompatibilités de niveau,
les crêtes, la stabilité moteur et le coût CPU. Les vérifications indépendantes
peuvent se poursuivre pendant la relecture.

## 7. Verdict en vigueur après réception de 7fd2cfd0 · 21 décembre 2026 à 13 h 04

**37 878 PASS et 3 594 FAIL sur les 41 472 comparaisons de la grille.**
Le § 6 décrit le premier classement. La décision de 12 h 44 a été récupérée après
la campagne, lors du relevé de la boîte de Claude. Elle retire uniquement le caractère
bloquant des niveaux bas du bruit et d’Init. La question groupée du 21 décembre à 13 h 03
reste ouverte pour les crêtes, la stabilité moteur et le CPU.

Après déclaration dans les deux registres, recalcul ligne par ligne sur les mêmes
échantillons déjà mesurés. Pas de nouvelle tentative. Les cinq fichiers en travail
avaient les mêmes empreintes après le pull. Les contrôles de niveau de Bandes.cpp
et Rendus.cpp ont ensuite été alignés sur cette lecture et vérifiés à la compilation.
Aucun changement des deux fichiers DSP.

| Entrée | PASS | Dont sous Multimode −6 dB, pour information | FAIL |
|---|---:|---:|---:|
| Dent de scie | 13 824 | Sans objet | 0 |
| Bruit blanc | 13 824 | 1 101 | 0 |
| Init complet | 10 230 | 6 666 | 3 594 |

Aucun dépassement du plafond RMS. Les 3 594 FAIL sont des dépassements de la
borne de crête au module. Les douze échecs de stabilité moteur et les six échecs CPU
hors garde sont distincts et restent bloquants. Les incompatibilités du § 6.2
expliquent les relevés. Elles ne constituent plus des refus à elles seules.

### Distribution des niveaux

Écarts en dB, RMS Formant compensé moins RMS de la référence. Chaque ligne vaut
pour les trois emplacements WT, FM et GLOBAL. L/D0 signifie Linked et Dual Mono
à SPREAD nul. D0,5 et D1 désignent Dual Mono à SPREAD 0,5 et 1.

| Entrée | Référence | Extrême | Écart | kHz et qualité | Voyelle, MIDI, RES, stéréo |
|---|---|---|---:|---|---|
| Bruit | Coupé | Min | −26,689452 | 96 High | È, 72, 0,85, L/D0 |
| Bruit | Coupé | Max | +1,298422 | 48 Eco et Normal | O, 72, 0,85, L/D0 |
| Bruit | Multimode | Min | −16,059270 | 48 Eco et Normal | È, 72, 0,85, L/D0 |
| Bruit | Multimode | Max | +11,205977 | 96 High | A, 36, 0,20, D1 |
| Init | Coupé | Min | −12,637989 | 44,1 et 88,2 High | OU, 72, 0,85, L/D0 |
| Init | Coupé | Max | +0,780418 | 48 Eco et Normal | OU, 60, 0,85, D0,5 |
| Init | Multimode | Min | −15,605078 | 44,1 et 88,2 High | OU, 72, 0,85, L/D0 |
| Init | Multimode | Max | +0,573275 | 96 High | OU, 60, 0,20, D0,5 |

Toutes les lignes sont disponibles sur le Mac dans
`~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/Formant-Compensation-de336750/grille-7fd2cfd0.csv`,
SHA-256 `2f2ab71aa672b4081d9a15b31a949a6e7ba276f4d92e6fa2617ff888a09bbd91`.
Colonnes offDelta et vsMulti pour les deux écarts, verdict892b4f3e et verdict7fd2cfd0
pour les deux lectures. Qualité 0/1/2 = Eco/Normal/High, voyelle 0 à 7 = A, È, É, I, U, EU, O, OU.
Le relevé ne préjuge pas de l’écoute du propriétaire.

### Contrôle indépendant pendant la relecture

Le banc historique a terminé sur une construction privée sans installation. La série
de référence (433 fichiers), le dossier audio (201 fichiers) et les quatre variantes
(433 fichiers chacune) sont conformes aux comparaisons historiques de F2. Le manifeste
du § 16 reste identique avant et après. Les empreintes avant et après reclassement
sont dans le sous-dossier privé `controles/`. Seuls les deux bancs de niveau ont
changé entre ces deux relevés. Le produit reste en travail sans commit de livraison.

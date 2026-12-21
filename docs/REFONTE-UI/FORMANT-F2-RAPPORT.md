# Formant F2 · RAPPORT POUR CLAUDE · 21 décembre 2026

**Passage Mac 625f6c5d-1 CONFORME en 1 320 s.** Le commit local mesuré
`625f6c5d7cfe5a82f6a7297d4c52e9faf814c808` ajoute Formant sur WT, FM et GLOBAL.
Les huit FAIL privés de FO-CPU sont conservés selon la décision du propriétaire.
Aucune publication ni installation. Le verrou reste au § 16.

### Verdict officiel et comparaison au § 16

Les [résultats F2](../TENSOR/PASSAGES-MAC/625f6c5d-1/resultats.txt) et ceux de
[447d450e-1](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt) ont exactement les mêmes
705 identifiants et les mêmes verdicts individuels, 686 PASS et 19 FAIL historiques,
zéro absent. Le moteur compte 238 PASS sur 246, l’interface 352 sur 363 dont 23/23 pour U1.
Les 89 critères TENSOR, T2/T3, T5 et T5b passent. L’hôte VST3 passe 5/5 et LOCK 3/3.
Les 19 FAIL restent visibles dans les journaux de la barrière.
Les quatre relevés de sûreté de l’archive officielle sont identiques octet par octet
au § 16, soit 168 + 168 + 168 + 423 = 927 comparaisons.

| Dessin de page, médiane de 31 en ms | § 16 | F2 | Écart | Maximum § 16 puis F2 | Seuil |
|---|---:|---:|---:|---:|---:|
| SETUP | 2,92 | 2,86 | −0,06 | 2,94 puis 3,00 | 2 |
| TOOLS | 4,25 | 4,23 | −0,02 | 4,30 puis 4,43 | 2 |
| BANK LAB | 2,92 | 2,93 | +0,01 | 3,06 puis 3,07 | 2 |

Les médianes officielles de SETUP et TOOLS ne reproduisent pas la hausse de l’essai privé.
Les trois pages dépassent encore la cible et les maxima sont légèrement plus élevés.
Un passage ne suffit pas pour conclure à une évolution durable de ces temps.

Parmi les autres FAIL, douze détails sont inchangés à l’octet près. B204-APPLY ajoute
douze occurrences et douze applications, toujours trois absences, zéro non appliquée,
17 textes hors table. M1-APPLY et MICRO-COLON examinent 4 087 littéraux au lieu de 4 068,
avec 138 et 18 résidus inchangés. ENG-TEXT en examine 789 au lieu de 787, toujours 26 résidus.
RP-TXT-01 passe de 1 297 à 1 303 fiches, conserve un écart et 17 commandes sans bulle,
avec couverture des 788 paramètres.

[Empreintes du passage](../TENSOR/PASSAGES-MAC/625f6c5d-1/empreintes.txt) et
[mesures CPU officielles](../TENSOR/PASSAGES-MAC/625f6c5d-1/cpu.txt).
Les arbres mesurés sont `21b12fa3500c5198296a26a5c538a0eee950fd4f` pour source et
`b8647f1e1c297e3c5d9a8b4db1143a9275c1da85` pour plugin.
L’archive privée vérifiée a pour SHA-256
`20cf85fe64636b886ddcb16bc74ab698c96d18d28e1fbaa20136a7906433025a`.
Seules les copies documentaires sont nettoyées des chemins personnels et espaces finaux.
Le VST3 installé conserve l’empreinte `ec6b78d4d568fb8fed1a4248fbd137676108c0f3208d092c2a24fe6fa1f7cfcd`.

### Commande du propriétaire pour l’essai privé, Reason fermé

```sh
cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=625f6c5d7cfe5a82f6a7297d4c52e9faf814c808
```

## Décision CPU et contrôles privés du 21 décembre

Le propriétaire a répondu « Accepter ce cas extrême (Recommandé) » à 7 h 41
([journal 0d9a4751](../DA-CYBERNETIC-DAY/DECISIONS.md)).
[Déclaration avant mesure](../REMISE-EN-ORDRE-CI.md). Les plafonds restent +0,5/+1 point
à vide et +2/+5 en charge pour la médiane et le 95e centile.

**FO-CPU, 136 PASS et 8 FAIL acceptés sur 144.** La seconde campagne reste la campagne de référence
de F2. La reprise n’a changé ni ses binaires de mesure ni le DSP. Le contrôle de la décision a relu
les 144 identifiants uniques et le tableau d’empreinte `bbaef762…`, sans relancer de mesure valide.
Les seuls FAIL correspondent à `96000-{64,512}-{0,1}-V-3{L,D}M`, soit les deux sons,
les deux tailles de bloc et les deux modes stéréo à 96 kHz, TENSOR coupé, trois Formant modulés.
Chaque valeur non arrondie respecte la garde. Maxima bruts +0,849215625 sur +0,849216
en médiane et +1,093650 sur +1,093650 au p95.

Le banc privé conserve le verdict initial et vérifie ces deux bornes avant tout arrondi.
Sur copie, refus d’un FAIL en charge, d’un résultat invalide et du dépassement de chacune des
deux bornes de 0,000000001 point. Le premier essai du script privé de contre-épreuve avait gardé
le dernier identifiant PASS de la boucle, au lieu du dernier FAIL. Les quatre refus sont vérifiés
avec l’identifiant approprié. Aucune modification du lanceur, de la barrière, de known_failures,
de expected_results ni des témoins. Aucun partage entre chaînes, aucune approximation.

### Mesures complémentaires sur le produit

- **FO-SON et FO-RT.** Nouvelle comparaison intégrale des 216 rendus et états, des quatre séries
  de 216 avec trajets et des 188 rendus protégés. Les 6 336 scènes puis les mêmes 6 336 avec
  mouvement des six réglages sur les anciens types passent. Manifeste du § 16 inchangé
  `341af53a53751b1c281d5e97fe008bf20e38270ac0eee6b1fcc8ef5614a81566`.
  Zéro interception sur les 22 056 blocs par version dans les limites précisées plus bas.
- **FO-HZ et FO-GLISSE.** Dans Bandes.cpp, cible privée fo_Module, trois emplacements et douze
  couples fréquence/qualité. Après les fondus, 3 317 760 points de réponse complexe, erreur
  maximale 2,44 × 10⁻¹³ pour 10⁻⁴ admis. Les 108 821 880 trames de glissement dans les modules
  complètent les essais de la banque isolée. Les 246 528 trames supplémentaires vérifient les
  cibles intégrées des trois chaînes sur changements de paramètre, LFO carré et molette MIDI via
  MATRIX. Un filtre alimenté par la cible relevée reçoit un sinus connu, avec comparaison
  indépendante de la trajectoire à la cadence de cette lecture. Erreurs maximales en amplitude
  8,16 × 10⁻¹⁵ et sur la différence entre trames 1,98 × 10⁻¹⁶.
- **FO-STABLE.** Douze passages de 60 s puis 1 s de contrôle final, notes 0 et 127, 64 liaisons
  actives dont 16 audio, RES maximal, SPREAD maximal, excitations, changements de type et deux
  PANIC par passage. Crête 0,0125172, aucun non-fini,
  sortie nulle sur la dernière demi-seconde, latence inchangée. À 75 Hz, crête de quatrième
  seconde ≤ 3,30 × 10⁻¹⁷, ARM ON et OFF. 7 776 cas de chaîne PRE/POST, excitation Off/Note/Manual,
  niveaux 0/1, MIX 0/50/100 % et OUT −24/0/+24 dB.
- **FO-MATRIX.** 288 cas, six destinations, contrôle et audio, trois positions de base,
  deux signes, saturation, TENSOR A en Source ou Via, ON/OFF. Cible à 10⁻⁶ près et deux canaux
  comparés au réglage direct. 96 différences de signal mesurées, tous attendus.
  Vérifications du son hors type, du retour à Formant et du retrait de la liaison.
- **FO-REG et FO-ÉTAT.** Les trois empreintes annoncées correspondent aux 798 lignes de table,
  792 lignes de liste cœur et 793 lignes de liste VST3. Relecture des 500 fichiers gelés, 125 presets
  et 125 blocs VST3 avec et sans éditeur. 82 restaurations v11 sur deux instances et dix refus
  sans mutation. Les 18 Undo et 18 Redo alternent son, PATHS et TENSOR, chaque état réencodé
  à l’identique. MIDI Learn des six destinations, 18 valeurs et six retraits, refus des trois TYPE,
  retour au preset initial vérifié.
- **Correction du banc neuf Registre.cpp.** Le premier essai attendait un indicateur propre après
  18 annulations. Les états étaient déjà identiques. Dans le § 16, les transactions de son et de
  trajet marquent le preset modifié jusqu’au chargement suivant. Après déclaration, le banc
  vérifie ce comportement pour WT Level puis pour les ajouts, et l’état propre au chargement.
  Série complète refaite avec succès. Aucun changement de l’historique du produit.
- **FO-UI.** PROCESS sur trois chaînes, trois tailles, quatre zooms et deux positions de
  l’Inspector. 72 configurations, 72 retours de FULL CHAIN, 12 réglages plus TYPE, aides FR/EN,
  45 légendes comparées pixel par pixel (8 voyelles et 7 transitions par chaîne), clavier,
  saisie, rotation, annulation et 18 prises à midi. Zéro invalidation de la zone de légende
  sur 4 320 rafraîchissements au repos. Aucun déclenchement d’ARM ou de PANIC.
  PERFORMANCE conserve ses emplacements et les cinq retours historiques par chaîne.
  Zéro geste MODE, zéro écriture pendant les gestes, 30 notifications de restauration
  identiques par chaîne pour 30 annulations. UI04-COV et AX-01 retrouvent 788/788 paramètres
  dans 1 712 états, dont les 3 nouveaux choix de PERFORMANCE. Neuf contrôles privés d’interface conformes.

### Adaptations déclarées

L’[inventaire validé](FORMANT-INVENTAIRE.md) et les [déclarations](../REMISE-EN-ORDRE-CI.md)
détaillent les contrôles historiques. Après l’inventaire initial, HR-01 conserve les tirages
des 50 anciens sons et contrôle 50 sons étendus. RT-CTX-01 conserve les 42 cas et 111 cases
et ajoute les trois paires VOWEL/SHIFT, soit 45 cas et 117 cases. UI04-COV et AX-01 distinguent
les 1 709 états prévus des trois choix supplémentaires. U1-ETAT-01, T5-BIND-01 et T5-HELP-01
sont détaillés avec les premiers refus dans l’historique ci-dessous. Les deux nouveaux diagnostics
de StateCodec.cpp sont en anglais. Le passage officiel reste le juge de la suite historique.

### Essai Reason à effectuer après installation par le propriétaire

Les cinq témoins 012, 123, 234, 340 et 401 ont été préparés par Claude sur 447d450e avant
installation de Formant. Utiliser uniquement des copies. À 88 200 Hz, tampon 512, vérifier
les quinze choix des morceaux et les quinze choix des presets à l’arrêt, après lecture et après
réouverture. Les trois TYPE doivent rester non automatisables. Refaire les exports WAV stéréo
24 bits sans dithering, de 1.1.1.0 à 5.1.1.0, et comparer aux originaux. À surveiller,
l’étiquette « Init (0.1.0-b5) * » était déjà visible après réouverture sous le § 16.
Écouter les sept transitions dans les deux sens et essayer les six automatismes sur un morceau neuf.
La validation de ces essais et l’adoption éventuelle du § 17 restent au propriétaire.

## Historique · bilan de la deuxième campagne avant la décision de 7 h 41

Les arrêts et demandes d’accord ci-dessous décrivent les étapes précédentes.
La décision 0d9a4751 lève le blocage et écarte la piste Chain.h. Les deux tableaux bruts sont conservés.

**F2 en arrêt sur FO-CPU après optimisation.** 136 PASS et 8 FAIL valides sur 144,
contre 132 et 12 avant. Les quatre refus à 48 kHz sont levés. Les huit refus à 96 kHz
persistent, uniquement à vide, avec trois Formant et VOWEL modulé. La plus forte hausse
médiane à vide passe de +1,207031 à +0,849216 point pour un plafond de +0,5.
Aucune différence de son détectée sur les comparaisons binaires ci-dessous.

## Optimisation et contrôle d’identité

Accord du [journal du 21 décembre à 1 h 23](../DA-CYBERNETIC-DAY/DECISIONS.md), `114c5797`.
Branche `feature/arch-g4-full-development`, tête locale `05ed7598` après rebase.
[Déclaration avant mesure](../REMISE-EN-ORDRE-CI.md). Seul fichier de produit modifié lors de cette reprise,
[`source/dsp/Formant.h`](../../source/dsp/Formant.h). La première campagne figure intégralement plus bas.

**Constat et correction.** VOWEL en mouvement entraînait le recalcul de 21 rapports
logarithmiques possibles, trois par filtre et par trame, et des facteurs de transposition
même quand leurs entrées restaient fixes. Les 21 logarithmes des rapports de fréquences sont
maintenant calculés une fois avec les mêmes opérandes. Chaque filtre conserve ses facteurs
de transposition et son amortissement. Le premier réglage après remise à zéro les recalcule,
puis tout changement de SHIFT, KEY, fréquence suivie ou écart stéréo renouvelle les facteurs,
et tout changement de RES renouvelle l’amortissement. La position reste suivie à chaque échantillon.
Chaque changement de position recalcule les trois centres puis les coefficients, dans le même ordre.

**Profil sur copie.** Trois banques à 96 kHz, 384 000 trames stéréo par série, sept séries,
médiane en ns par trame, compilation Clang -O3 sans compteurs. Une seconde copie compte les appels.
Les six sommes de sortie ont les mêmes représentations hexadécimales avant et après.

| Mode | Position | Avant (ns) | Après (ns) |
|---|---|---:|---:|
| Linked | fixe | 28,644 | 33,106 |
| Linked | VOWEL mobile | 102,543 | 74,039 |
| Linked | VOWEL et SHIFT mobiles | 102,593 | 79,648 |
| Dual Mono | fixe | 27,136 | 26,985 |
| Dual Mono | VOWEL mobile | 131,604 | 99,486 |
| Dual Mono | VOWEL et SHIFT mobiles | 131,623 | 107,354 |

En Dual Mono avec VOWEL seul mobile, les appels à log2 pendant la série passent de 3 456 000 à zéro
et les appels à exp2 de 5 760 000 à 3 456 006. Les 6 912 000 tangentes restent nécessaires au calcul
actuel, soit 18 par trame. Le comptage ne mesure pas le coût de chaque fonction. Le cas fixe Linked
est plus lent sur ce profil isolé. Le verdict repose sur les mesures de processBlock complet.

**Identité avant chronométrage.** Comparaisons privées sur le Mac, sans changer les bancs du dépôt.

- Banque originale et banque modifiée en parallèle sur les mêmes entrées du banc Bandes.
  Douze séries, quatre fréquences et trois qualités. Comparaison binaire des segments,
  positions, bandes et sorties, dont la position après chacun des 339 569 280 appels de réglage.
  52 024 189 824 valeurs double comparées sans écart. Les 12 relevés du banc restent identiques à F1.
- Deux exécutables F2, avant et après, mêmes 16 rendus historiques et deux côtés de chacune
  des 128 comparaisons de coût. 272 flux stéréo complets de 2 304 blocs, chauffe comprise,
  soit 360 972 288 mots de 32 bits. Zéro octet différent. Les 272 empreintes correspondent
  aussi aux journaux des deux campagnes.

Empreintes SHA-256 de Formant.h avant et après, puis des exécutables F2 dans le même ordre.

```text
786e5e55d632fa6d5c0761ce1b4cf75a5a6e5d88098333f00f499d86357c32f7
f81e4b3d6311eac808abe8fa868b2a6da252c0907d8131087dc7086591636158
54cd9b41a0adf152b1bb635bdf8b26fcba195c2893af77e71cd2801c53409f6c
965ee3e4f48bcac186747039d2e21f7dd76edd5fe967faee088ae52d2146e1d9
```

## Seconde campagne FO-CPU · verdict complet

Même protocole, sept paires alternées, 256 blocs de chauffe, 2 048 mesurés, p95 au rang 1 946.
Témoin retardé de 100 µs refusé comme attendu à 48 kHz/64 sur Cross Metal
(+7,496925/+7,468725 points à vide et +7,490700/+7,450050 en charge, médiane/p95).
Témoin 6,421 s, contrôle 13,006 s, aucune invalidité, aucune reprise.
Les 144 identifiants sont identiques à la première campagne. Chaque premier verdict valide est conservé.

- 16 comparaisons historiques avec le § 16 conformes, audio compris.
- À vide, note tenue et TENSOR coupé, 64 PASS sur 72. Plafonds médiane/p95 +0,5/+1.
  Au maximum +0,373444 en médiane avec un seul filtre modulé et +0,191016 avec trois filtres fixes.
- En charge avec TENSOR, 72 PASS sur 72. Maxima +0,873047/+0,998437 pour des plafonds de +2/+5.

### Trois filtres modulés à vide · écarts en points de temps de bloc

Cas dans l’ordre fréquence en Hz, trames, son (0 Init, 1 Cross Metal), V à vide,
3 filtres, L Linked ou D Dual Mono, M modulé.

| Cas | Médiane avant | Médiane après | p95 avant | p95 après | Verdict après |
|---|---:|---:|---:|---:|---|
| 48000-64-0-V-3LM | 0,478200 | 0,328125 | 0,718725 | 0,362550 | PASS |
| 48000-64-0-V-3DM | 0,593775 | 0,415650 | 0,834375 | 0,475050 | PASS |
| 48000-64-1-V-3LM | 0,450000 | 0,306225 | 0,650025 | 0,340575 | PASS |
| 48000-64-1-V-3DM | 0,546900 | 0,359325 | 0,712500 | 0,387525 | PASS |
| 48000-512-0-V-3LM | 0,487894 | 0,342187 | 0,540244 | 0,381253 | PASS |
| 48000-512-0-V-3DM | 0,602742 | 0,423052 | 0,672272 | 0,494531 | PASS |
| 48000-512-1-V-3LM | 0,456647 | 0,321872 | 0,488278 | 0,337116 | PASS |
| 48000-512-1-V-3DM | 0,564066 | 0,378909 | 0,616406 | 0,403519 | PASS |
| 96000-64-0-V-3LM | 0,956250 | 0,693900 | 1,231350 | 0,825000 | FAIL valide |
| 96000-64-0-V-3DM | 1,181250 | 0,793800 | 1,531200 | 1,093650 | FAIL valide |
| 96000-64-1-V-3LM | 0,887550 | 0,600000 | 1,062450 | 0,887550 | FAIL valide |
| 96000-64-1-V-3DM | 1,118700 | 0,715725 | 1,575000 | 0,912450 | FAIL valide |
| 96000-512-0-V-3LM | 0,980456 | 0,697659 | 1,056244 | 0,764062 | FAIL valide |
| 96000-512-0-V-3DM | 1,207031 | 0,849216 | 1,343738 | 0,910144 | FAIL valide |
| 96000-512-1-V-3LM | 0,935934 | 0,665241 | 0,999994 | 0,705450 | FAIL valide |
| 96000-512-1-V-3DM | 1,162500 | 0,792206 | 1,244531 | 0,807806 | FAIL valide |

**Pourquoi s’arrêter ici.** Dans le cas le plus coûteux, Init à 96 kHz/512 en Dual Mono,
les hausses médianes des sept paires sont +0,849216 / +0,837516 / +0,855863 / +0,859763 /
+0,839850 / +0,792975 / +0,890241 point. Les sept dépassent +0,5. R vaut 0,030469 et D vaut
0,022247. Sur un bloc de 5 333,33 µs, la hausse médiane est passée de 64,38 à 45,29 µs
pour un budget de 26,67 µs. Il manque encore 18,62 µs par bloc, soit environ 36,4 ns par trame.
Le p95 dépasse aussi son plafond de +1 dans un cas, Init à 96 kHz/64 en Dual Mono (+1,093650).

**Piste à soumettre, non réalisée.** Les trois destinations du banc reçoivent le même LFO1
à la même profondeur. Vérifier sur copie si les trois calculs ont effectivement des entrées
identiques à chaque trame. Dans ce seul cas, étudier le calcul des coefficients une fois par trame
dans l’instance, avec égalité exacte de tous les opérandes, y compris la position après lissage.
Chaque filtre garderait son lissage, ses mémoires audio et ses canaux. Dès qu’une entrée diffère,
le calcul indépendant doit rester intégral. Mesurer aussi trois voyelles différentes et deux instances
pour quantifier le coût hors du cas commun et contrôler l’isolation. Aucun gain garanti.
Le contexte commun aux trois chaînes passe par `source/engine/Chain.h` et `Chain.cpp`,
hors liste. Cette piste demande donc un accord distinct avant tout prototype. Aucun partage global,
aucun calcul espacé ou approché, aucun changement de seuil proposé.

**Suite suspendue.** Les contrôles restants d’intégration, glissement, stabilité, MATRIX,
historique, MIDI et interface ne sont pas terminés. Aucun commit F2, passage officiel,
essai, installation, changement du verrou § 16 ou publication. La comparaison officielle
SETUP/TOOLS reste à faire avec 447d450e-1 (2,92 et 4,25 ms). Les valeurs privées de
3,32 et 4,89 ms précèdent cette optimisation.

### Mesures complètes de la seconde campagne

Colonnes et unités identiques à la première campagne. A désigne la charge, F la voyelle fixe,
1 le filtre GLOBAL seul et ref la comparaison historique. SHA-256 du tableau brut sans en-tête
`bbaef7626f4f3db4de05ac2263bbf5d3e527bac66f4421a2e04310f6843c3e52`.

```tsv
cas	essai	verdict	base_med_us	base_p95_us	base_max_us	F2_med_us	F2_p95_us	F2_max_us	delta_med	delta_p95	base_med_pct	base_p95_pct	base_max_pct	F2_med_pct	F2_p95_pct	F2_max_pct
48000-64-0-V-ref	1	PASS	14.375000	16.167000	30.250000	14.959000	16.833000	31.084000	0.046950	0.049950	1.078125	1.212525	2.268750	1.121925	1.262475	2.331300
48000-64-0-V-1LF	1	PASS	15.000000	16.834000	32.292000	15.416000	17.292000	31.042000	0.034350	0.031275	1.125000	1.262550	2.421900	1.156200	1.296900	2.328150
48000-64-0-V-1LM	1	PASS	15.583000	17.541000	31.750000	17.583000	19.792000	44.208000	0.150000	0.178125	1.168725	1.315575	2.381250	1.318725	1.484400	3.315600
48000-64-0-V-1DF	1	PASS	15.041000	16.916000	87.833000	15.500000	17.500000	37.042000	0.034425	0.043800	1.128075	1.268700	6.587475	1.162500	1.312500	2.778150
48000-64-0-V-1DM	1	PASS	15.583000	17.459000	36.792000	17.875000	20.041000	37.166000	0.178125	0.199950	1.168725	1.309425	2.759400	1.340625	1.503075	2.787450
48000-64-0-V-3LF	1	PASS	15.000000	16.833000	66.791000	16.167000	17.917000	35.500000	0.078075	0.081225	1.125000	1.262475	5.009325	1.212525	1.343775	2.662500
48000-64-0-V-3LM	1	PASS	16.250000	18.292000	69.917000	20.625000	23.209000	47.958000	0.328125	0.362550	1.218750	1.371900	5.243775	1.546875	1.740675	3.596850
48000-64-0-V-3DF	1	PASS	15.042000	16.875000	31.791000	16.125000	18.041000	42.000000	0.078150	0.087450	1.128150	1.265625	2.384325	1.209375	1.353075	3.150000
48000-64-0-V-3DM	1	PASS	16.042000	18.000000	37.208000	21.584000	24.292000	42.417000	0.415650	0.475050	1.203150	1.350000	2.790600	1.618800	1.821900	3.181275
48000-64-1-V-ref	1	PASS	28.416500	32.458000	58.167000	29.084000	33.291000	73.084000	0.053175	0.075000	2.131238	2.434350	4.362525	2.181300	2.496825	5.481300
48000-64-1-V-1LF	1	PASS	29.000000	32.833000	50.459000	28.584000	33.166000	107.875000	-0.034350	-0.031275	2.175000	2.462475	3.784425	2.143800	2.487450	8.090625
48000-64-1-V-1LM	1	PASS	29.208000	33.167000	53.041000	30.417000	34.291000	56.375000	0.093750	0.093750	2.190600	2.487525	3.978075	2.281275	2.571825	4.228125
48000-64-1-V-1DF	1	PASS	29.083000	33.209000	112.959000	28.625000	34.291000	86.083000	-0.031275	0.040650	2.181225	2.490675	8.471925	2.146875	2.571825	6.456225
48000-64-1-V-1DM	1	PASS	29.125000	33.875000	124.417000	30.584000	36.083000	147.416000	0.109350	0.156225	2.184375	2.540625	9.331275	2.293800	2.706225	11.056200
48000-64-1-V-3LF	1	PASS	29.166500	35.958000	125.875000	29.125000	35.167000	74.583000	-0.004763	-0.040650	2.187488	2.696850	9.440625	2.184375	2.637525	5.593725
48000-64-1-V-3LM	1	PASS	30.166000	41.500000	494.792000	34.042000	45.542000	461.250000	0.306225	0.340575	2.262450	3.112500	37.109400	2.553150	3.415650	34.593750
48000-64-1-V-3DF	1	PASS	29.208000	38.750000	137.583000	29.333000	38.792000	136.584000	0.009300	-0.025050	2.190600	2.906250	10.318725	2.199975	2.909400	10.243800
48000-64-1-V-3DM	1	PASS	29.709000	35.167000	79.541000	34.500000	40.833000	144.333000	0.359325	0.387525	2.228175	2.637525	5.965575	2.587500	3.062475	10.824975
48000-512-0-V-ref	1	PASS	86.792000	94.791000	1653.958000	84.917000	95.292000	243.209000	-0.004102	0.010556	0.813675	0.888666	15.505856	0.796097	0.893362	2.280084
48000-512-0-V-1LF	1	PASS	82.541500	98.083000	155.958000	86.500000	103.542000	577.583000	0.036525	0.064453	0.773827	0.919528	1.462106	0.810937	0.970706	5.414841
48000-512-0-V-1LM	1	PASS	89.854500	100.125000	135.209000	105.458000	119.000000	150.333000	0.145303	0.176953	0.842386	0.938672	1.267584	0.988669	1.115625	1.409372
48000-512-0-V-1DF	1	PASS	86.520500	95.125000	182.042000	88.917000	99.583000	140.083000	0.029691	0.051169	0.811130	0.891797	1.706644	0.833597	0.933591	1.313278
48000-512-0-V-1DM	1	PASS	89.479500	100.792000	131.875000	107.917000	122.250000	168.541000	0.173437	0.207038	0.838870	0.944925	1.236328	1.011722	1.146094	1.580072
48000-512-0-V-3LF	1	PASS	84.333000	95.375000	133.500000	94.750000	105.291000	396.500000	0.091012	0.096872	0.790622	0.894141	1.251562	0.888281	0.987103	3.717188
48000-512-0-V-3LM	1	PASS	94.416500	104.625000	138.834000	131.458500	145.791000	224.083000	0.342187	0.381253	0.885155	0.980859	1.301569	1.232423	1.366791	2.100778
48000-512-0-V-3DF	1	PASS	81.833000	99.417000	209.417000	94.167000	107.542000	217.125000	0.112308	0.069919	0.767184	0.932034	1.963284	0.882816	1.008206	2.035547
48000-512-0-V-3DM	1	PASS	93.312000	105.250000	174.625000	138.625000	158.458000	301.000000	0.423052	0.494531	0.874800	0.986719	1.637109	1.299609	1.485544	2.821875
48000-512-1-V-ref	1	PASS	190.958500	215.041000	302.875000	192.125000	215.084000	280.625000	0.010739	0.001950	1.790236	2.016009	2.839453	1.801172	2.016412	2.630859
48000-512-1-V-1LF	1	PASS	192.791000	215.583000	267.084000	189.875000	215.459000	281.292000	-0.028130	-0.036328	1.807416	2.021091	2.503913	1.780078	2.019928	2.637112
48000-512-1-V-1LM	1	PASS	194.895500	217.500000	353.417000	205.000000	230.000000	331.917000	0.110944	0.104691	1.827145	2.039062	3.313284	1.921875	2.156250	3.111722
48000-512-1-V-1DF	1	PASS	192.292000	216.250000	302.292000	189.584000	211.875000	300.666000	-0.025388	-0.039066	1.802738	2.027344	2.833987	1.777350	1.986328	2.818744
48000-512-1-V-1DM	1	PASS	193.334000	216.250000	271.083000	205.916500	229.292000	289.084000	0.115036	0.123834	1.812506	2.027344	2.541403	1.930467	2.149612	2.710163
48000-512-1-V-3LF	1	PASS	192.417000	215.417000	1493.958000	196.542000	218.333000	282.833000	0.028711	0.019912	1.803909	2.019534	14.005856	1.842581	2.046872	2.651559
48000-512-1-V-3LM	1	PASS	197.750000	220.709000	556.583000	232.125000	257.542000	405.250000	0.321872	0.337116	1.853906	2.069147	5.217966	2.176172	2.414456	3.799219
48000-512-1-V-3DF	1	PASS	192.458000	215.500000	438.125000	194.917000	218.625000	308.875000	0.021094	0.023438	1.804294	2.020313	4.107422	1.827347	2.049609	2.895703
48000-512-1-V-3DM	1	PASS	197.375000	220.500000	312.917000	237.875000	264.333000	322.583000	0.378909	0.403519	1.850391	2.067188	2.933597	2.230078	2.478122	3.024216
96000-64-0-V-ref	1	PASS	14.250000	16.333000	37.083000	14.958000	17.208000	36.666000	0.112500	0.131250	2.137500	2.449950	5.562450	2.243700	2.581200	5.499900
96000-64-0-V-1LF	1	PASS	15.000000	17.083000	32.666000	15.334000	17.708000	41.000000	0.043800	0.093750	2.250000	2.562450	4.899900	2.300100	2.656200	6.150000
96000-64-0-V-1LM	1	PASS	15.500000	17.625000	34.083000	17.479500	19.834000	42.625000	0.306300	0.331350	2.325000	2.643750	5.112450	2.621925	2.975100	6.393750
96000-64-0-V-1DF	1	PASS	15.000000	17.041000	33.917000	15.417000	17.667000	34.833000	0.056250	0.112500	2.250000	2.556150	5.087550	2.312550	2.650050	5.224950
96000-64-0-V-1DM	1	PASS	15.458000	17.666000	35.666000	17.750000	20.667000	37.750000	0.343650	0.431250	2.318700	2.649900	5.349900	2.662500	3.100050	5.662500
96000-64-0-V-3LF	1	PASS	14.917000	16.917000	75.833000	16.084000	18.459000	36.000000	0.168750	0.212400	2.237550	2.537550	11.374950	2.412600	2.768850	5.400000
96000-64-0-V-3LM	1	FAIL valide	16.000000	18.708000	46.208000	20.583000	25.125000	45.917000	0.693900	0.825000	2.400000	2.806200	6.931200	3.087450	3.768750	6.887550
96000-64-0-V-3DF	1	PASS	15.000000	16.917000	32.875000	16.083000	18.417000	37.500000	0.156300	0.193650	2.250000	2.537550	4.931250	2.412450	2.762550	5.625000
96000-64-0-V-3DM	1	FAIL valide	16.000000	18.209000	35.625000	21.292000	25.500000	73.083000	0.793800	1.093650	2.400000	2.731350	5.343750	3.193800	3.825000	10.962450
96000-64-1-V-ref	1	PASS	28.041000	32.833000	52.625000	28.667000	33.833000	79.458000	0.087450	0.081300	4.206150	4.924950	7.893750	4.300050	5.074950	11.918700
96000-64-1-V-1LF	1	PASS	28.750000	33.583000	115.708000	28.250000	33.125000	57.834000	-0.075000	0.000000	4.312500	5.037450	17.356200	4.237500	4.968750	8.675100
96000-64-1-V-1LM	1	PASS	28.834000	34.334000	56.875000	30.250000	36.500000	60.333000	0.206400	0.287400	4.325100	5.150100	8.531250	4.537500	5.475000	9.049950
96000-64-1-V-1DF	1	PASS	28.667000	33.500000	52.583000	28.333000	33.125000	58.917000	-0.062400	-0.068850	4.300050	5.025000	7.887450	4.249950	4.968750	8.837550
96000-64-1-V-1DM	1	PASS	28.833000	33.833000	57.500000	30.250000	35.291000	57.417000	0.212550	0.187500	4.324950	5.074950	8.625000	4.537500	5.293650	8.612550
96000-64-1-V-3LF	1	PASS	28.666000	34.500000	87.708000	28.875000	34.375000	56.834000	0.037500	0.000000	4.299900	5.175000	13.156200	4.331250	5.156250	8.525100
96000-64-1-V-3LM	1	FAIL valide	29.333000	33.959000	55.000000	33.417000	39.375000	60.500000	0.600000	0.887550	4.399950	5.093850	8.250000	5.012550	5.906250	9.075000
96000-64-1-V-3DF	1	PASS	28.750000	33.541000	112.417000	28.834000	34.167000	55.000000	0.018750	0.012450	4.312500	5.031150	16.862550	4.325100	5.125050	8.250000
96000-64-1-V-3DM	1	FAIL valide	29.416000	34.083000	57.875000	34.208000	40.291000	59.750000	0.715725	0.912450	4.412400	5.112450	8.681250	5.131200	6.043650	8.962500
96000-512-0-V-ref	1	PASS	82.833000	93.292000	328.959000	85.375000	93.250000	213.875000	0.031247	-0.003900	1.553119	1.749225	6.167981	1.600781	1.748438	4.010156
96000-512-0-V-1LF	1	PASS	83.041000	93.792000	129.833000	87.229500	99.250000	131.209000	0.053897	0.114825	1.557019	1.758600	2.434369	1.635553	1.860937	2.460169
96000-512-0-V-1LM	1	PASS	88.792000	98.500000	133.084000	105.625000	117.041000	188.709000	0.307819	0.347644	1.664850	1.846875	2.495325	1.980469	2.194519	3.538294
96000-512-0-V-1DF	1	PASS	84.000000	94.000000	130.917000	87.334000	98.041000	183.666000	0.070725	0.072656	1.575000	1.762500	2.454694	1.637512	1.838269	3.443738
96000-512-0-V-1DM	1	PASS	87.250000	98.584000	164.500000	106.916000	119.167000	179.292000	0.373444	0.396881	1.635938	1.848450	3.084375	2.004675	2.234381	3.361725
96000-512-0-V-3LF	1	PASS	84.104500	94.375000	125.083000	94.375000	105.625000	205.084000	0.173044	0.190612	1.576959	1.769531	2.345306	1.769531	1.980469	3.845325
96000-512-0-V-3LM	1	FAIL valide	92.000000	108.500000	202.958000	129.458500	146.333000	2549.500000	0.697659	0.764062	1.725000	2.034375	3.805462	2.427347	2.743744	47.803125
96000-512-0-V-3DF	1	PASS	83.083000	96.792000	201.666000	94.041000	105.042000	169.166000	0.191016	0.165637	1.557806	1.814850	3.781238	1.763269	1.969537	3.171863
96000-512-0-V-3DM	1	FAIL valide	93.291500	103.625000	185.209000	138.417000	151.666000	228.917000	0.849216	0.910144	1.749216	1.942969	3.472669	2.595319	2.843738	4.292194
96000-512-1-V-ref	1	PASS	187.958000	211.583000	330.375000	188.833500	212.084000	269.583000	0.021872	0.029681	3.524212	3.967181	6.194531	3.540628	3.976575	5.054681
96000-512-1-V-1LF	1	PASS	189.875000	213.000000	265.875000	188.583000	210.083000	302.000000	-0.028913	-0.022650	3.560156	3.993750	4.985156	3.535931	3.939056	5.662500
96000-512-1-V-1LM	1	PASS	191.083000	214.750000	268.833000	204.667000	228.042000	322.500000	0.242194	0.262500	3.582806	4.026562	5.040619	3.837506	4.275787	6.046875
96000-512-1-V-1DF	1	PASS	190.084000	215.916000	340.583000	189.000000	212.041000	304.542000	-0.022659	-0.074231	3.564075	4.048425	6.385931	3.543750	3.975769	5.710162
96000-512-1-V-1DM	1	PASS	190.875000	215.625000	309.583000	204.792000	229.916000	327.625000	0.267572	0.267956	3.578906	4.042969	5.804681	3.839850	4.310925	6.142969
96000-512-1-V-3LF	1	PASS	189.895500	211.458000	258.208000	193.375000	215.792000	299.750000	0.073444	0.074213	3.560541	3.964837	4.841400	3.625781	4.046100	5.620312
96000-512-1-V-3LM	1	FAIL valide	194.792000	217.459000	305.208000	230.458000	254.958000	346.500000	0.665241	0.705450	3.652350	4.077356	5.722650	4.321087	4.780462	6.496875
96000-512-1-V-3DF	1	PASS	190.604500	214.666000	1862.416000	193.750000	216.500000	388.292000	0.080850	0.054694	3.573834	4.024987	34.920300	3.632812	4.059375	7.280475
96000-512-1-V-3DM	1	FAIL valide	194.895500	219.167000	318.500000	236.417000	262.833000	329.708000	0.792206	0.807806	3.654291	4.109381	5.971875	4.432819	4.928119	6.182025
48000-64-0-A-ref	1	PASS	15.625000	17.709000	33.917000	16.500000	18.792000	36.792000	0.068700	0.084375	1.171875	1.328175	2.543775	1.237500	1.409400	2.759400
48000-64-0-A-1LF	1	PASS	16.542000	19.083000	38.083000	17.000000	20.125000	37.125000	0.037425	0.021900	1.240650	1.431225	2.856225	1.275000	1.509375	2.784375
48000-64-0-A-1LM	1	PASS	16.875000	19.542000	37.167000	18.708000	21.416000	82.708000	0.143775	0.156300	1.265625	1.465650	2.787525	1.403100	1.606200	6.203100
48000-64-0-A-1DF	1	PASS	16.583000	19.000000	36.084000	17.041000	19.208000	33.750000	0.025050	0.034350	1.243725	1.425000	2.706300	1.278075	1.440600	2.531250
48000-64-0-A-1DM	1	PASS	16.833000	19.500000	39.709000	19.083000	22.625000	38.958000	0.174975	0.196875	1.262475	1.462500	2.978175	1.431225	1.696875	2.921850
48000-64-0-A-3LF	1	PASS	16.520500	19.459000	35.458000	17.500000	20.333000	41.541000	0.075000	0.053100	1.239037	1.459425	2.659350	1.312500	1.524975	3.115575
48000-64-0-A-3LM	1	PASS	17.500000	22.708000	44.375000	22.125000	28.459000	55.959000	0.346875	0.446850	1.312500	1.703100	3.328125	1.659375	2.134425	4.196925
48000-64-0-A-3DF	1	PASS	16.542000	21.250000	237.083000	17.583000	23.041000	104.125000	0.075000	0.100050	1.240650	1.593750	17.781225	1.318725	1.728075	7.809375
48000-64-0-A-3DM	1	PASS	17.417000	20.166000	42.625000	23.084000	27.833000	82.750000	0.418725	0.537525	1.306275	1.512450	3.196875	1.731300	2.087475	6.206250
48000-64-1-A-ref	1	PASS	29.625000	34.625000	54.750000	30.375000	36.000000	147.875000	0.053175	0.093675	2.221875	2.596875	4.106250	2.278125	2.700000	11.090625
48000-64-1-A-1LF	1	PASS	30.375000	35.291000	64.500000	29.750000	35.416000	63.375000	-0.046800	-0.012600	2.278125	2.646825	4.837500	2.231250	2.656200	4.753125
48000-64-1-A-1LM	1	PASS	30.750000	35.750000	63.167000	31.917000	37.041000	52.792000	0.090637	0.121875	2.306250	2.681250	4.737525	2.393775	2.778075	3.959400
48000-64-1-A-1DF	1	PASS	30.542000	35.625000	58.708000	29.750000	35.292000	53.875000	-0.043725	0.006300	2.290650	2.671875	4.403100	2.231250	2.646900	4.040625
48000-64-1-A-1DM	1	PASS	30.666000	35.208000	66.500000	32.083000	37.792000	63.333000	0.115650	0.149925	2.299950	2.640600	4.987500	2.406225	2.834400	4.749975
48000-64-1-A-3LF	1	PASS	30.375000	36.250000	60.833000	30.334000	36.250000	59.375000	-0.004687	0.031275	2.278125	2.718750	4.562475	2.275050	2.718750	4.453125
48000-64-1-A-3LM	1	PASS	31.500000	37.250000	53.750000	35.292000	42.041000	107.875000	0.287475	0.362475	2.362500	2.793750	4.031250	2.646900	3.153075	8.090625
48000-64-1-A-3DF	1	PASS	30.375000	35.083000	68.583000	30.667000	35.208000	55.542000	0.000075	0.015600	2.278125	2.631225	5.143725	2.300025	2.640600	4.165650
48000-64-1-A-3DM	1	PASS	31.583000	36.583000	62.000000	36.042000	42.291000	68.208000	0.334425	0.418725	2.368725	2.743725	4.650000	2.703150	3.171825	5.115600
48000-512-0-A-ref	1	PASS	95.854500	106.208000	161.458000	96.479500	107.250000	234.333000	0.006253	0.011709	0.898636	0.995700	1.513669	0.904495	1.005469	2.196872
48000-512-0-A-1LF	1	PASS	96.833000	109.084000	178.958000	100.667000	112.750000	153.458000	0.033989	0.034763	0.907809	1.022663	1.677731	0.943753	1.057031	1.438669
48000-512-0-A-1LM	1	PASS	99.937500	110.041000	158.541000	113.709000	126.958000	175.083000	0.135937	0.160931	0.936914	1.031634	1.486322	1.066022	1.190231	1.641403
48000-512-0-A-1DF	1	PASS	95.709000	107.333000	169.958000	100.646000	111.959000	148.750000	0.050592	0.050784	0.897272	1.006247	1.593356	0.943556	1.049616	1.394531
48000-512-0-A-1DM	1	PASS	99.500000	110.375000	151.250000	117.125000	130.292000	194.500000	0.160739	0.188278	0.932813	1.034766	1.417969	1.098047	1.221488	1.823438
48000-512-0-A-3LF	1	PASS	97.520500	108.041000	189.375000	107.416000	117.750000	239.125000	0.090431	0.091022	0.914255	1.012884	1.775391	1.007025	1.103906	2.241797
48000-512-0-A-3LM	1	PASS	103.041500	117.041000	216.125000	142.041000	156.833000	245.542000	0.373636	0.390628	0.966014	1.097259	2.026172	1.331634	1.470309	2.301956
48000-512-0-A-3DF	1	PASS	97.208500	108.250000	189.125000	108.083500	117.916000	181.459000	0.103908	0.093750	0.911330	1.014844	1.773047	1.013283	1.105463	1.701178
48000-512-0-A-3DM	1	PASS	102.375000	122.458000	214.333000	149.479500	170.791000	295.292000	0.441605	0.476175	0.959766	1.148044	2.009372	1.401370	1.601166	2.768362
48000-512-1-A-ref	1	PASS	202.833000	229.709000	336.334000	203.834000	231.959000	2342.083000	0.009769	0.025397	1.901559	2.153522	3.153131	1.910944	2.174616	21.957028
48000-512-1-A-1LF	1	PASS	203.687500	231.250000	354.291000	199.625000	227.083000	404.042000	-0.040631	-0.042966	1.909570	2.167969	3.321478	1.871484	2.128903	3.787894
48000-512-1-A-1LM	1	PASS	205.834000	238.625000	347.917000	216.583000	248.625000	364.375000	0.095897	0.088669	1.929694	2.237109	3.261722	2.030466	2.330859	3.416016
48000-512-1-A-1DF	1	PASS	203.062500	230.625000	568.667000	198.792000	224.333000	299.708000	-0.036520	-0.046481	1.903711	2.162109	5.331253	1.863675	2.103122	2.809763
48000-512-1-A-1DM	1	PASS	206.687500	243.791000	1071.750000	217.708000	245.875000	458.875000	0.103903	0.104691	1.937695	2.285541	10.047656	2.041012	2.305078	4.301953
48000-512-1-A-3LF	1	PASS	204.208000	237.125000	427.167000	206.042000	237.375000	361.834000	0.008789	-0.004687	1.914450	2.223047	4.004691	1.931644	2.225391	3.392194
48000-512-1-A-3LM	1	PASS	210.708000	242.500000	345.417000	244.875000	280.375000	437.250000	0.321872	0.376172	1.975388	2.273438	3.238284	2.295703	2.628516	4.099219
48000-512-1-A-3DF	1	PASS	204.209000	240.959000	403.958000	205.937500	244.500000	801.084000	0.014841	0.033197	1.914459	2.258991	3.787106	1.930664	2.292187	7.510162
48000-512-1-A-3DM	1	PASS	212.583000	254.666000	716.500000	253.125000	296.625000	769.708000	0.378525	0.394144	1.992966	2.387494	6.717187	2.373047	2.780859	7.216012
96000-64-0-A-ref	1	PASS	15.542000	21.541000	82.416000	16.417000	21.833000	106.042000	0.137550	0.093750	2.331300	3.231150	12.362400	2.462550	3.274950	15.906300
96000-64-0-A-1LF	1	PASS	16.458000	22.333000	58.875000	16.834000	22.625000	109.666000	0.068700	-0.012600	2.468700	3.349950	8.831250	2.525100	3.393750	16.449900
96000-64-0-A-1LM	1	PASS	16.667000	23.000000	62.458000	18.667000	24.917000	90.333000	0.299850	0.393750	2.500050	3.450000	9.368700	2.800050	3.737550	13.549950
96000-64-0-A-1DF	1	PASS	16.542000	22.042000	82.041000	16.834000	21.625000	48.625000	0.037500	0.018600	2.481300	3.306300	12.306150	2.525100	3.243750	7.293750
96000-64-0-A-1DM	1	PASS	16.666000	22.625000	95.000000	18.916000	24.458000	82.000000	0.331350	0.431100	2.499900	3.393750	14.250000	2.837400	3.668700	12.300000
96000-64-0-A-3LF	1	PASS	16.458000	20.833000	49.166000	17.541000	23.458000	52.917000	0.174900	0.393750	2.468700	3.124950	7.374900	2.631150	3.518700	7.937550
96000-64-0-A-3LM	1	PASS	17.375000	22.750000	48.459000	21.958000	29.666000	106.750000	0.684375	0.925050	2.606250	3.412500	7.268850	3.293700	4.449900	16.012500
96000-64-0-A-3DF	1	PASS	16.417000	21.250000	114.875000	17.416000	24.041000	77.833000	0.149850	0.275100	2.462550	3.187500	17.231250	2.612400	3.606150	11.674950
96000-64-0-A-3DM	1	PASS	17.416000	22.000000	79.750000	22.834000	28.542000	103.125000	0.812700	0.981300	2.612400	3.300000	11.962500	3.425100	4.281300	15.468750
96000-64-1-A-ref	1	PASS	29.125000	38.000000	119.834000	30.000000	39.625000	114.583000	0.131250	0.268650	4.368750	5.700000	17.975100	4.500000	5.943750	17.187450
96000-64-1-A-1LF	1	PASS	30.041000	40.167000	157.041000	29.500000	38.417000	132.917000	-0.062400	-0.200100	4.506150	6.025050	23.556150	4.425000	5.762550	19.937550
96000-64-1-A-1LM	1	PASS	30.209000	36.500000	72.959000	31.500000	38.250000	66.791000	0.206250	0.162600	4.531350	5.475000	10.943850	4.725000	5.737500	10.018650
96000-64-1-A-1DF	1	PASS	30.000000	38.959000	113.083000	29.583000	38.541000	131.208000	-0.056250	0.025050	4.500000	5.843850	16.962450	4.437450	5.781150	19.681200
96000-64-1-A-1DM	1	PASS	30.250000	38.167000	119.667000	31.709000	39.542000	73.000000	0.206250	0.212400	4.537500	5.725050	17.950050	4.756350	5.931300	10.950000
96000-64-1-A-3LF	1	PASS	30.041000	38.542000	147.917000	30.354500	39.916000	115.292000	0.059475	0.218700	4.506150	5.781300	22.187550	4.553175	5.987400	17.293800
96000-64-1-A-3LM	1	PASS	31.041000	39.667000	189.708000	34.959000	44.625000	135.958000	0.600000	0.649950	4.656150	5.950050	28.456200	5.243850	6.693750	20.393700
96000-64-1-A-3DF	1	PASS	29.916000	38.333000	85.958000	30.084000	38.333000	122.458000	0.018750	0.043800	4.487400	5.749950	12.893700	4.512600	5.749950	18.368700
96000-64-1-A-3DM	1	PASS	31.000000	39.584000	140.917000	35.750000	45.000000	119.375000	0.731250	0.737400	4.650000	5.937600	21.137550	5.362500	6.750000	17.906250
96000-512-0-A-ref	1	PASS	94.333000	110.041000	211.791000	94.208500	110.208000	207.333000	0.017972	0.003131	1.768744	2.063269	3.971081	1.766409	2.066400	3.887494
96000-512-0-A-1LF	1	PASS	93.875000	112.958000	202.542000	96.959000	115.833000	188.791000	0.058997	0.058575	1.760156	2.117962	3.797662	1.817981	2.171869	3.539831
96000-512-0-A-1LM	1	PASS	95.875000	114.166000	213.625000	111.041000	132.042000	239.417000	0.289050	0.336731	1.797656	2.140613	4.005469	2.082019	2.475788	4.489069
96000-512-0-A-1DF	1	PASS	94.104000	110.917000	224.916000	96.958000	114.625000	201.417000	0.052725	0.067181	1.764450	2.079694	4.217175	1.817962	2.149219	3.776569
96000-512-0-A-1DM	1	PASS	96.208000	113.292000	206.459000	113.583000	136.000000	283.625000	0.333600	0.410156	1.803900	2.124225	3.871106	2.129681	2.550000	5.317969
96000-512-0-A-3LF	1	PASS	94.000000	111.083000	219.083000	104.270500	122.166000	232.250000	0.192966	0.177338	1.762500	2.082806	4.107806	1.955072	2.290612	4.354687
96000-512-0-A-3LM	1	PASS	101.333500	123.458000	209.166000	139.792000	165.958000	278.209000	0.732028	0.794550	1.900003	2.314837	3.921863	2.621100	3.111712	5.216419
96000-512-0-A-3DF	1	PASS	94.917000	109.333000	175.417000	103.666000	122.541000	226.833000	0.164044	0.221887	1.779694	2.049994	3.289069	1.943737	2.297644	4.253119
96000-512-0-A-3DM	1	PASS	100.708000	124.208000	213.875000	147.354500	176.625000	442.083000	0.873047	0.998437	1.888275	2.328900	4.010156	2.762897	3.311719	8.289056
96000-512-1-A-ref	1	PASS	200.020500	233.625000	527.042000	200.437500	234.708000	372.042000	0.008606	0.040613	3.750384	4.380469	9.882037	3.758203	4.400775	6.975788
96000-512-1-A-1LF	1	PASS	200.833000	231.459000	506.459000	198.187500	226.542000	598.875000	-0.037903	-0.102337	3.765619	4.339856	9.496106	3.716016	4.247662	11.228906
96000-512-1-A-1LM	1	PASS	202.354000	228.000000	366.500000	214.270500	243.500000	360.459000	0.227334	0.249225	3.794138	4.275000	6.871875	4.017572	4.565625	6.758606
96000-512-1-A-1DF	1	PASS	199.625000	224.542000	369.208000	197.375000	225.042000	346.333000	-0.038288	-0.029681	3.742969	4.210163	6.922650	3.700781	4.219538	6.493744
96000-512-1-A-1DM	1	PASS	202.125000	233.208000	527.834000	215.666000	244.625000	378.916000	0.239447	0.205462	3.789844	4.372650	9.896887	4.043737	4.586719	7.104675
96000-512-1-A-3LF	1	PASS	199.687500	227.250000	322.208000	203.375000	232.542000	485.750000	0.058594	0.120319	3.744141	4.260937	6.041400	3.813281	4.360163	9.107812
96000-512-1-A-3LM	1	PASS	208.083000	237.166000	367.541000	241.833000	269.875000	400.083000	0.620306	0.636713	3.901556	4.446862	6.891394	4.534369	5.060156	7.501556
96000-512-1-A-3DF	1	PASS	201.666500	222.583000	292.916000	205.292000	226.500000	335.292000	0.075384	0.078900	3.781247	4.173431	5.492175	3.849225	4.246875	6.286725
96000-512-1-A-3DM	1	PASS	207.167000	229.583000	296.708000	248.270500	272.584000	368.666000	0.769912	0.773438	3.884381	4.304681	5.563275	4.655072	5.110950	6.912488
```

## Historique · première campagne avant optimisation

Les demandes et statuts qui suivent sont ceux du premier relevé. L’accord 114c5797
et les résultats ci-dessus les actualisent.

**Arrêt avant le passage officiel.** Le coût supplémentaire de Formant dépasse le plafond du plan.
Le premier refus valide concerne Init à 48 kHz, blocs de 64 trames, trois filtres en Dual Mono
avec VOWEL modulé et TENSOR coupé. Hausse médiane de 0,593775 point de temps de bloc pour
un maximum de 0,5. Les sept différences de médiane sont positives et au-dessus de la limite
(0,600000 / 0,596925 / 0,593775 / 0,593775 / 0,568800 / 0,593775 / 0,600075).
Dispersion R = 0,009375 et D = 0,006225. Le 95e centile passe dans ce cas à +0,834375 point.
Aucun refus valide n’est relancé.

Travail local sur `feature/arch-g4-full-development`. Récupération avec rebase et restauration
automatique jusqu’à 9e7ac56d, F1 local en tête à 8326f3da. Aucune publication, installation ou
modification du verrou § 16. Aucun commit F2. La commande d’essai reste réservée au passage conforme.

## Décisions et contrôles repris

[Décision de Claude du 21 décembre à 0 h 39 et règle du propriétaire à 0 h 52](../DA-CYBERNETIC-DAY/DECISIONS.md)
(cfabe53b, 9e7ac56d). Adaptations [déclarées avant mesure](../REMISE-EN-ORDRE-CI.md).

- `tests/t5/Main.cpp`, `legacyControls`. T5-BIND-01 PASS. Les douze grands dessins TYPE des
  trois chaînes à quatre zooms restent identiques aux images attendues, à cinq choix pour le flux
  historique et six pour le candidat. Seul le compteur du peintre varie. Toutes les lignes de
  chaque image sont comparées, sans masque ni tolérance. 5 932 comparaisons directes préservées,
  735 paramètres, 5 944 dessins, 79 787 040 pixels et fin de flux exacte. Premier écart avant
  adaptation sur WT à 75 %, ligne 39.
- `tests/t5/Editor.cpp`, `Checks::corpus`. T5-HELP-01 PASS. Le premier refus portait sur la
  longueur du tableau. 1 297 fiches historiques et 188 variantes TENSOR maintenues. Les six
  fiches de WT, FM et GLOBAL sont vérifiées dans l’ordre, clés, famille et quatre champs
  bilingues exacts, total de 1 303. Les 24 contrôles de t5_ui et les 8 de t5b_editor passent.
- `tests/wrapper/U1Tests.h`, `canonical` (af105eb9). U1-ETAT-01 PASS sur 23 états et deux
  portées, empreinte cd529670… inchangée. Les messages du double en-tête et du refus v12 sont
  vérifiés ainsi que l’absence de mutation. Seul le diagnostic § 16 est reconstitué dans l’empreinte.
- Les deux nouveaux messages de `source/core/StateCodec.cpp` sont désormais en anglais.
  ENG-TEXT revient de 28 à 26 messages résiduels, comme au § 16. Le banc privé général termine
  avec 13 525 059 vérifications, 22 échecs individuels, 352 PASS et les 11 FAIL historiques
  sur 363 critères. Aucun nouvel identifiant en échec dans ce banc.
- Dernier S-COST-01 privé, SETUP 3,32 ms et TOOLS 4,89 ms. Ces mesures privées ont été faites
  pendant d’autres travaux. Seuil de 2 ms inchangé. Le § 16 officiel donne 2,92 et 4,25 ms.
  La comparaison officielle F2 demandée reste à faire.

## Preuves privées supplémentaires

- `tests/formant/Registre.cpp`. 82 restaurations v11 sur deux instances, 10 refus atomiques.
  Les 500 fichiers gelés, 125 presets et 125 états VST3 du § 16 sont relus. Les deux derniers
  groupes ont été vérifiés avec et sans éditeur. Les témoins Reason de Claude précèdent F2.
- `tests/formant/drivers.cmake` et `run.py`, bancs neufs. Les pilotes privés de TRAJETS et
  de sûreté lisent le vrai registre à 788 paramètres. Premier défaut du nouveau juge, le demi-cran
  32/256 du TYPE historique donnait 0 et le juge attendait 1. JUCE arrondit les égalités à
  l’entier pair sur ce Mac. Le contrôle exige les indices exacts. Deuxième défaut, la comparaison
  brute du relevé de métadonnées host.txt ne distinguait pas les ajouts. Après déclaration,
  contrôle de 782 lignes dont trois extensions de TYPE, six ajouts exacts et 2 081 lignes
  techniques au décalage d’indice de six près, 2 863 puis 2 869. Aucune adaptation des
  fichiers historiques de TRAJETS ou de sûreté. Nouvelle série intégrale réussie.
- Identité exacte des 216 rendus et états, des quatre variantes de 216 avec trajets et des
  104 + 84 rendus protégés. Empreinte du manifeste § 16 inchangée, 341af53a… .
  Les 6 336 scènes des anciens types puis les mêmes avec mouvement de VOWEL et SHIFT
  avaient déjà passé la comparaison intégrale, y compris les refus d’altération du son et de la latence.
- `tests/formant/TempsReel.cpp`. FO-RT PASS sur 22 056 blocs par version, deux instances,
  direct et export, éditeur absent, ouvert puis fermé, blocs de 1, 64, 257, 512 et 4 097 pour
  64 préparées. Trois Formant modulés côté candidat. Témoins positifs puis zéro interception
  sur le fil surveillé pour new/delete, pthread_mutex_lock, os_unfair_lock_lock, usleep,
  read et write. Les appels internes non interceptés et les autres fils ne sont pas couverts.

## FO-CPU · relevé privé

Le témoin ralenti de 100 µs est bien refusé à vide et en charge sur Cross Metal à 48 kHz/64.
Hausses médiane/p95 en points de bloc de +7,509375/+7,603200 et +7,512525/+7,631250.
Cas précédés de 256 blocs de chauffe, puis sept paires alternées de 2 048 blocs.
Le rang du 95e centile est 1 946. Les maxima médiane/p95 sont +0,5/+1 à vide et +2/+5 en charge.
Le cas à vide du protocole utilise une note tenue, TENSOR désactivé. En charge, notes et
quatre courbes de TENSOR sont vérifiées hors chronométrage.

Pour les cas historiques, comparaison du § 16 avec F2, y compris l’audio exact. Pour le coût
ajouté, comparaison de F2 filtres coupés avec F2 GLOBAL seul ou WT, FM et GLOBAL ensemble.
Même projet, mêmes liaisons et même entrée de chaque côté. Le banc contrôle les deux sorties
complètes, la présence de signal, leur différence et le mouvement de la cible après chauffe.

### Verdict et diagnostic

132 PASS, 12 FAIL valides sur 144 cas, aucun cas invalide, aucune reprise.
Le témoin coûte 6,434 s et le contrôle 12,967 s. Les 16 comparaisons § 16 avec F2 passent.
Les 72 cas en charge passent. Les 12 refus se concentrent sur trois filtres avec VOWEL
modulé, TENSOR coupé, pour les deux presets et les deux tailles de bloc.

| Configuration avec trois filtres modulés, TENSOR coupé | PASS | FAIL | Plus forte hausse médiane (points) | Plus forte hausse p95 (points) |
|---|---:|---:|---:|---:|
| 48 kHz, Linked | 4 | 0 | 0,487894 | 0,718725 |
| 48 kHz, Dual Mono | 0 | 4 | 0,602742 | 0,834375 |
| 96 kHz, Linked | 0 | 4 | 0,980456 | 1,231350 |
| 96 kHz, Dual Mono | 0 | 4 | 1,207031 | 1,575000 |

À 96 kHz/512 sur Init, Dual Mono, la hausse médiane des trois filtres passe de
0,149212 point à position fixe à 1,207031 point sur VOWEL modulé. Le plafond de
0,5 point correspond à 26,67 µs par bloc. La médiane des différences est de
64,38 µs. Il faudrait en retirer environ 37,71 µs. Le plus fort dépassement au
95e centile atteint +1,575 point à 96 kHz/64 sur Cross Metal.

Les mesures isolent le coût de la variation des coefficients. Elles ne suffisent pas à
attribuer le dépassement à une opération précise. Dans la banque du lot F1
[`Formant.h`](../../source/dsp/Formant.h), `segment` recalcule les rapports
logarithmiques des centres, et `tune` recalcule les facteurs de transposition et
les tangentes quand la voyelle bouge. Trois filtres en Dual Mono peuvent demander
18 tangentes par échantillon. Le profil de coût exact reste à établir.

**Décision demandée avant de modifier le calcul F1.** Profiler sur copie, puis tester
la mise en mémoire des rapports constants et la réutilisation des facteurs inchangés.
Exiger le même ordre de calcul, les mêmes échantillons, le même suivi de VOWEL à chaque
échantillon, les mêmes critères et une nouvelle campagne complète sur le code corrigé.
Si une approximation, un autre dessin du filtre ou un assouplissement devient nécessaire,
soumettre d’abord une nouvelle proposition. Aucun de ces changements n’a été réalisé.

Restent à terminer les contrôles d’intégration de la banque, du glissement, de la stabilité,
de MATRIX, de l’historique, du MIDI et de l’interface, puis le passage Mac sur commit local.
Les deux refus T5 de l’historique ci-dessous sont levés.

### Mesures complètes de la première campagne FO-CPU

Identifiant de ligne dans l’ordre fréquence en Hz, bloc, preset (0 Init, 1 Cross Metal),
activité (V à vide, A en charge) et comparaison. `ref` compare le § 16 à F2. Sinon,
le chiffre indique le nombre de filtres, L ou D le mode Linked ou Dual Mono, F ou M
la voyelle fixe ou modulée. Les deux groupes de trois durées sont la médiane, le p95
et le maximum en µs. Les deux deltas sont les médianes des sept écarts appariés en
points. Les six dernières colonnes donnent les durées en pourcentage du temps de bloc.

Empreintes SHA-256 du binaire de mesure § 16, du binaire F2 et du tableau brut, dans cet ordre.

```text
8613f3e7f10ee1937aaf94d7572b173b06775910ba5dfeb8ee68ced219b6f750
54cd9b41a0adf152b1bb635bdf8b26fcba195c2893af77e71cd2801c53409f6c
ebd0b385618e70732b9cfd8b66a4ba330c29c5b47f28c2add41486ab63858f90
```

```tsv
cas	essai	verdict	base_med_us	base_p95_us	base_max_us	F2_med_us	F2_p95_us	F2_max_us	delta_med	delta_p95	base_med_pct	base_p95_pct	base_max_pct	F2_med_pct	F2_p95_pct	F2_max_pct
48000-64-0-V-ref	1	PASS	14.500000	17.334000	74.209000	15.083000	17.625000	60.917000	0.043800	0.021825	1.087500	1.300050	5.565675	1.131225	1.321875	4.568775
48000-64-0-V-1LF	1	PASS	15.083000	17.666000	93.000000	15.417000	18.042000	86.708000	0.028125	0.025050	1.131225	1.324950	6.975000	1.156275	1.353150	6.503100
48000-64-0-V-1LM	1	PASS	15.583000	18.375000	93.750000	18.250000	22.167000	105.916000	0.203175	0.284400	1.168725	1.378125	7.031250	1.368750	1.662525	7.943700
48000-64-0-V-1DF	1	PASS	15.041000	17.500000	42.625000	15.500000	17.792000	41.833000	0.034425	0.018750	1.128075	1.312500	3.196875	1.162500	1.334400	3.137475
48000-64-0-V-1DM	1	PASS	15.625000	17.959000	88.084000	18.625000	22.291000	88.542000	0.231225	0.300000	1.171875	1.346925	6.606300	1.396875	1.671825	6.640650
48000-64-0-V-3LF	1	PASS	15.041000	17.250000	71.792000	16.042000	18.667000	53.125000	0.075000	0.109425	1.128075	1.293750	5.384400	1.203150	1.400025	3.984375
48000-64-0-V-3LM	1	PASS	16.167000	18.834000	76.084000	22.583000	28.583000	81.958000	0.478200	0.718725	1.212525	1.412550	5.706300	1.693725	2.143725	6.146850
48000-64-0-V-3DF	1	PASS	15.041000	17.584000	92.666000	16.042000	18.916000	86.625000	0.078075	0.065625	1.128075	1.318800	6.949950	1.203150	1.418700	6.496875
48000-64-0-V-3DM	1	FAIL valide	16.208000	19.125000	47.250000	24.084000	30.167000	104.083000	0.593775	0.834375	1.215600	1.434375	3.543750	1.806300	2.262525	7.806225
48000-64-1-V-ref	1	PASS	28.333000	35.875000	135.584000	29.083000	36.959000	67.875000	0.056325	0.112500	2.124975	2.690625	10.168800	2.181225	2.771925	5.090625
48000-64-1-V-1LF	1	PASS	29.042000	37.416000	87.875000	28.625000	36.292000	115.667000	-0.031200	-0.121875	2.178150	2.806200	6.590625	2.146875	2.721900	8.675025
48000-64-1-V-1LM	1	PASS	29.667000	37.833000	110.834000	31.833000	39.958000	1217.042000	0.143700	0.190650	2.225025	2.837475	8.312550	2.387475	2.996850	91.278150
48000-64-1-V-1DF	1	PASS	29.000000	36.500000	108.791000	28.542000	36.292000	62.292000	-0.034350	-0.003075	2.175000	2.737500	8.159325	2.140650	2.721900	4.671900
48000-64-1-V-1DM	1	PASS	29.208000	37.666000	123.542000	31.375000	40.042000	118.084000	0.156300	0.178200	2.190600	2.824950	9.265650	2.353125	3.003150	8.856300
48000-64-1-V-3LF	1	PASS	29.041000	36.791000	905.416000	29.187500	37.500000	101.083000	0.009375	0.050100	2.178075	2.759325	67.906200	2.189062	2.812500	7.581225
48000-64-1-V-3LM	1	PASS	29.792000	38.292000	114.375000	35.792000	46.167000	140.125000	0.450000	0.650025	2.234400	2.871900	8.578125	2.684400	3.462525	10.509375
48000-64-1-V-3DF	1	PASS	29.500000	37.041000	114.875000	29.416000	37.125000	126.792000	0.010913	0.006300	2.212500	2.778075	8.615625	2.206200	2.784375	9.509400
48000-64-1-V-3DM	1	FAIL valide	29.833000	37.292000	121.708000	37.083000	46.792000	169.458000	0.546900	0.712500	2.237475	2.796900	9.128100	2.781225	3.509400	12.709350
48000-512-0-V-ref	1	PASS	79.750000	98.292000	188.750000	80.542000	99.459000	184.417000	0.009769	0.010153	0.747656	0.921488	1.769531	0.755081	0.932428	1.728909
48000-512-0-V-1LF	1	PASS	80.666000	98.167000	192.125000	83.958000	100.417000	195.000000	0.028903	0.026953	0.756244	0.920316	1.801172	0.787106	0.941409	1.828125
48000-512-0-V-1LM	1	PASS	85.208000	101.583000	340.458000	106.417000	127.417000	246.166000	0.200391	0.221869	0.798825	0.952341	3.191794	0.997659	1.194534	2.307806
48000-512-0-V-1DF	1	PASS	80.875000	97.584000	185.875000	83.791000	100.417000	207.709000	0.029681	0.033206	0.758203	0.914850	1.742578	0.785541	0.941409	1.947272
48000-512-0-V-1DM	1	PASS	85.208000	102.625000	197.750000	111.042000	130.708000	214.291000	0.230072	0.264066	0.798825	0.962109	1.853906	1.041019	1.225388	2.008978
48000-512-0-V-3LF	1	PASS	80.375000	97.250000	183.458000	89.250000	109.083000	185.792000	0.082425	0.103903	0.753516	0.911719	1.719919	0.836719	1.022653	1.741800
48000-512-0-V-3LM	1	PASS	89.750000	107.834000	206.500000	140.958000	165.917000	280.541000	0.487894	0.540244	0.841406	1.010944	1.935938	1.321481	1.555472	2.630072
48000-512-0-V-3DF	1	PASS	80.709000	96.875000	226.459000	88.584000	105.750000	189.500000	0.076172	0.087112	0.756647	0.908203	2.123053	0.830475	0.991406	1.776563
48000-512-0-V-3DM	1	FAIL valide	89.792000	107.250000	204.083000	153.750000	180.292000	302.375000	0.602742	0.672272	0.841800	1.005469	1.913278	1.441406	1.690238	2.834766
48000-512-1-V-ref	1	PASS	190.187500	217.041000	323.458000	192.041500	219.958000	321.542000	0.017962	0.028519	1.783008	2.034759	3.032419	1.800389	2.062106	3.014456
48000-512-1-V-1LF	1	PASS	191.834000	219.334000	1602.250000	188.479500	216.750000	324.625000	-0.028317	-0.004303	1.798444	2.056256	15.021094	1.766995	2.032031	3.043359
48000-512-1-V-1LM	1	PASS	192.417000	220.750000	325.041000	208.937500	239.167000	340.791000	0.154880	0.168750	1.803909	2.069531	3.047259	1.958789	2.242191	3.194916
48000-512-1-V-1DF	1	PASS	192.042000	219.167000	787.375000	188.041000	215.792000	1657.333000	-0.038283	-0.032034	1.800394	2.054691	7.381641	1.762884	2.023050	15.537497
48000-512-1-V-1DM	1	PASS	193.041000	219.250000	318.084000	210.291500	237.791000	342.958000	0.162891	0.175388	1.809759	2.055469	2.982038	1.971483	2.229291	3.215231
48000-512-1-V-3LF	1	PASS	191.958000	218.917000	321.500000	192.895500	219.583000	316.958000	0.008789	0.006244	1.799606	2.052347	3.014063	1.808395	2.058591	2.971481
48000-512-1-V-3LM	1	PASS	197.916500	236.042000	887.375000	246.812500	286.250000	1282.875000	0.456647	0.488278	1.855467	2.212894	8.319141	2.313867	2.683594	12.026953
48000-512-1-V-3DF	1	PASS	192.125000	221.541000	766.000000	194.292000	223.750000	445.750000	0.019134	0.013678	1.801172	2.076947	7.181250	1.821487	2.097656	4.178906
48000-512-1-V-3DM	1	FAIL valide	196.041500	219.625000	326.042000	255.834000	286.458000	1713.958000	0.564066	0.616406	1.837889	2.058984	3.056644	2.398444	2.685544	16.068356
96000-64-0-V-ref	1	PASS	14.167000	16.167000	42.750000	14.834000	17.000000	91.292000	0.106200	0.131250	2.125050	2.425050	6.412500	2.225100	2.550000	13.693800
96000-64-0-V-1LF	1	PASS	14.834000	17.167000	68.958000	15.333000	17.583000	98.541000	0.075000	0.062550	2.225100	2.575050	10.343700	2.299950	2.637450	14.781150
96000-64-0-V-1LM	1	PASS	15.500000	17.792000	66.583000	18.166000	21.125000	67.166000	0.412350	0.499950	2.325000	2.668800	9.987450	2.724900	3.168750	10.074900
96000-64-0-V-1DF	1	PASS	14.917000	17.125000	64.458000	15.292000	17.542000	77.875000	0.056100	0.068700	2.237550	2.568750	9.668700	2.293800	2.631300	11.681250
96000-64-0-V-1DM	1	PASS	15.458000	17.709000	86.541000	18.541000	21.916000	117.500000	0.462300	0.631200	2.318700	2.656350	12.981150	2.781150	3.287400	17.625000
96000-64-0-V-3LF	1	PASS	14.834000	17.083000	63.291000	15.958000	18.708000	42.958000	0.156300	0.187500	2.225100	2.562450	9.493650	2.393700	2.806200	6.443700
96000-64-0-V-3LM	1	FAIL valide	16.000000	18.500000	62.209000	22.417000	26.750000	109.208000	0.956250	1.231350	2.400000	2.775000	9.331350	3.362550	4.012500	16.381200
96000-64-0-V-3DF	1	PASS	14.875000	17.208000	52.375000	15.958000	18.375000	104.000000	0.150000	0.193800	2.231250	2.581200	7.856250	2.393700	2.756250	15.600000
96000-64-0-V-3DM	1	FAIL valide	16.042000	18.375000	92.125000	23.875000	28.583000	96.416000	1.181250	1.531200	2.406300	2.756250	13.818750	3.581250	4.287450	14.462400
96000-64-1-V-ref	1	PASS	27.917000	34.375000	97.917000	28.583000	35.417000	118.166000	0.099900	0.106350	4.187550	5.156250	14.687550	4.287450	5.312550	17.724900
96000-64-1-V-1LF	1	PASS	28.667000	35.375000	120.208000	28.167000	34.208000	125.834000	-0.075000	-0.162450	4.300050	5.306250	18.031200	4.225050	5.131200	18.875100
96000-64-1-V-1LM	1	PASS	28.834000	34.709000	130.417000	30.875000	38.625000	119.209000	0.300000	0.518550	4.325100	5.206350	19.562550	4.631250	5.793750	17.881350
96000-64-1-V-1DF	1	PASS	28.625000	35.250000	113.958000	28.208000	35.208000	118.208000	-0.075000	-0.081300	4.293750	5.287500	17.093700	4.231200	5.281200	17.731200
96000-64-1-V-1DM	1	PASS	28.833000	36.500000	91.500000	30.958000	38.875000	95.625000	0.318900	0.256200	4.324950	5.475000	13.725000	4.643700	5.831250	14.343750
96000-64-1-V-3LF	1	PASS	28.709000	35.208000	131.875000	28.875000	35.708000	69.875000	0.018750	0.075150	4.306350	5.281200	19.781250	4.331250	5.356200	10.481250
96000-64-1-V-3LM	1	FAIL valide	29.333000	35.875000	113.458000	35.291000	43.584000	134.125000	0.887550	1.062450	4.399950	5.381250	17.018700	5.293650	6.537600	20.118750
96000-64-1-V-3DF	1	PASS	28.667000	36.042000	116.542000	28.834000	35.417000	108.542000	0.025200	-0.325050	4.300050	5.406300	17.481300	4.325100	5.312550	16.281300
96000-64-1-V-3DM	1	FAIL valide	29.250000	35.375000	114.875000	36.708000	46.416000	112.584000	1.118700	1.575000	4.387500	5.306250	17.231250	5.506200	6.962400	16.887600
96000-512-0-V-ref	1	PASS	78.750000	94.875000	192.292000	79.875000	95.875000	172.000000	0.019537	0.018750	1.476562	1.778906	3.605475	1.497656	1.797656	3.225000
96000-512-0-V-1LF	1	PASS	79.958000	96.167000	190.958000	83.208000	99.000000	205.417000	0.064050	0.071869	1.499213	1.803131	3.580462	1.560150	1.856250	3.851569
96000-512-0-V-1LM	1	PASS	84.584000	103.167000	188.167000	105.833000	125.917000	217.458000	0.392175	0.438281	1.585950	1.934381	3.528131	1.984369	2.360944	4.077337
96000-512-0-V-1DF	1	PASS	80.000000	95.166000	188.000000	83.292000	99.084000	183.917000	0.062494	0.071887	1.500000	1.784363	3.525000	1.561725	1.857825	3.448444
96000-512-0-V-1DM	1	PASS	84.417000	100.750000	229.958000	108.833000	128.625000	223.209000	0.453900	0.522656	1.582819	1.889063	4.311712	2.040619	2.411719	4.185169
96000-512-0-V-3LF	1	PASS	79.750000	96.625000	176.666000	88.000000	106.667000	210.625000	0.154706	0.193744	1.495313	1.811719	3.312488	1.650000	2.000006	3.949219
96000-512-0-V-3LM	1	FAIL valide	88.916000	105.250000	235.709000	141.166000	161.750000	247.917000	0.980456	1.056244	1.667175	1.973437	4.419544	2.646863	3.032812	4.648444
96000-512-0-V-3DF	1	PASS	79.916000	95.917000	194.042000	87.959000	104.583000	246.083000	0.149212	0.195300	1.498425	1.798444	3.638288	1.649231	1.960931	4.614056
96000-512-0-V-3DM	1	FAIL valide	88.500000	107.291000	188.083000	153.979500	178.542000	291.583000	1.207031	1.343738	1.659375	2.011706	3.526556	2.887116	3.347663	5.467181
96000-512-1-V-ref	1	PASS	187.625000	211.834000	320.584000	188.583000	214.208000	314.125000	0.025781	0.019537	3.517969	3.971887	6.010950	3.535931	4.016400	5.889844
96000-512-1-V-1LF	1	PASS	188.854500	216.167000	329.792000	186.083500	214.625000	326.583000	-0.051562	-0.057825	3.541022	4.053131	6.183600	3.489066	4.024219	6.123431
96000-512-1-V-1LM	1	PASS	189.895500	215.625000	335.417000	207.166500	235.625000	348.666000	0.328894	0.377344	3.560541	4.042969	6.289069	3.884372	4.417969	6.537488
96000-512-1-V-1DF	1	PASS	188.750000	214.208000	341.333000	185.916000	210.542000	311.000000	-0.054675	-0.051562	3.539062	4.016400	6.399994	3.485925	3.947662	5.831250
96000-512-1-V-1DM	1	PASS	190.000000	216.625000	342.917000	207.958500	235.333000	320.875000	0.332794	0.335944	3.562500	4.061719	6.429694	3.899222	4.412494	6.016406
96000-512-1-V-3LF	1	PASS	188.708000	210.083000	277.875000	192.708500	214.834000	519.709000	0.076153	0.103125	3.538275	3.939056	5.210156	3.613284	4.028137	9.744544
96000-512-1-V-3LM	1	FAIL valide	194.083000	216.458000	267.333000	244.708500	269.750000	484.416000	0.935934	0.999994	3.639056	4.058587	5.012494	4.588284	5.057812	9.082800
96000-512-1-V-3DF	1	PASS	188.916500	210.042000	296.875000	192.958000	214.500000	589.083000	0.077325	0.083587	3.542184	3.938287	5.566406	3.617962	4.021875	11.045306
96000-512-1-V-3DM	1	FAIL valide	195.104500	216.708000	325.375000	256.500000	282.208000	394.834000	1.162500	1.244531	3.658209	4.063275	6.100781	4.809375	5.291400	7.403137
48000-64-0-A-ref	1	PASS	15.583000	17.500000	31.916000	16.584000	18.709000	72.250000	0.075075	0.084375	1.168725	1.312500	2.393700	1.243800	1.403175	5.418750
48000-64-0-A-1LF	1	PASS	16.542000	18.625000	34.084000	16.958000	19.000000	35.250000	0.028125	0.024975	1.240650	1.396875	2.556300	1.271850	1.425000	2.643750
48000-64-0-A-1LM	1	PASS	16.875000	19.000000	43.958000	19.416000	21.750000	44.292000	0.184425	0.203100	1.265625	1.425000	3.296850	1.456200	1.631250	3.321900
48000-64-0-A-1DF	1	PASS	16.708000	21.167000	108.625000	17.166000	21.291000	35.625000	0.031275	0.031275	1.253100	1.587525	8.146875	1.287450	1.596825	2.671875
48000-64-0-A-1DM	1	PASS	17.000000	20.333000	1628.250000	19.750000	22.542000	137.209000	0.212550	0.140625	1.275000	1.524975	122.118750	1.481250	1.690650	10.290675
48000-64-0-A-3LF	1	PASS	16.667000	18.708000	50.750000	17.708000	19.792000	35.750000	0.071925	0.081300	1.250025	1.403100	3.806250	1.328100	1.484400	2.681250
48000-64-0-A-3LM	1	PASS	17.584000	19.709000	34.333000	24.000000	27.167000	87.166000	0.490575	0.553125	1.318800	1.478175	2.574975	1.800000	2.037525	6.537450
48000-64-0-A-3DF	1	PASS	16.667000	18.750000	32.416000	17.625000	19.833000	48.708000	0.071850	0.074925	1.250025	1.406250	2.431200	1.321875	1.487475	3.653100
48000-64-0-A-3DM	1	PASS	17.750000	19.750000	73.958000	26.000000	28.791000	51.041000	0.626587	0.681225	1.331250	1.481250	5.546850	1.950000	2.159325	3.828075
48000-64-1-A-ref	1	PASS	29.541000	33.667000	57.500000	30.416000	35.292000	76.833000	0.062550	0.065625	2.215575	2.525025	4.312500	2.281200	2.646900	5.762475
48000-64-1-A-1LF	1	PASS	30.417000	34.208000	58.958000	29.667000	33.209000	78.458000	-0.056250	-0.074925	2.281275	2.565600	4.421850	2.225025	2.490675	5.884350
48000-64-1-A-1LM	1	PASS	30.583000	34.500000	63.416000	32.500000	37.292000	64.416000	0.140700	0.162525	2.293725	2.587500	4.756200	2.437500	2.796900	4.831200
48000-64-1-A-1DF	1	PASS	30.375000	34.167000	127.041000	29.667000	33.209000	58.917000	-0.046950	-0.065625	2.278125	2.562525	9.528075	2.225025	2.490675	4.418775
48000-64-1-A-1DM	1	PASS	30.667000	34.416000	60.792000	32.708000	36.667000	62.042000	0.153225	0.162525	2.300025	2.581200	4.559400	2.453100	2.750025	4.653150
48000-64-1-A-3LF	1	PASS	30.333000	34.334000	54.083000	30.459000	34.458000	61.125000	0.015600	0.012525	2.274975	2.575050	4.056225	2.284425	2.584350	4.584375
48000-64-1-A-3LM	1	PASS	31.333000	35.166000	57.666000	37.208000	41.584000	89.750000	0.437400	0.481200	2.349975	2.637450	4.324950	2.790600	3.118800	6.731250
48000-64-1-A-3DF	1	PASS	30.375000	34.083000	57.958000	30.417000	34.333000	53.667000	0.003112	0.009375	2.278125	2.556225	4.346850	2.281275	2.574975	4.025025
48000-64-1-A-3DM	1	PASS	31.375000	35.666000	59.167000	38.542000	44.459000	68.000000	0.540600	0.603150	2.353125	2.674950	4.437525	2.890650	3.334425	5.100000
48000-512-0-A-ref	1	PASS	96.167000	103.542000	335.125000	96.625000	104.625000	155.792000	0.004102	0.011325	0.901566	0.970706	3.141797	0.905859	0.980859	1.460550
48000-512-0-A-1LF	1	PASS	96.812500	105.208000	287.417000	100.666500	108.416000	185.875000	0.035161	0.033591	0.907617	0.986325	2.694534	0.943748	1.016400	1.742578
48000-512-0-A-1LM	1	PASS	97.458500	108.000000	144.041000	118.542000	130.000000	162.375000	0.191400	0.213675	0.913673	1.012500	1.350384	1.111331	1.218750	1.522266
48000-512-0-A-1DF	1	PASS	97.125000	105.500000	140.625000	101.083500	108.791000	145.125000	0.044138	0.030853	0.910547	0.989062	1.318359	0.947658	1.019916	1.360547
48000-512-0-A-1DM	1	PASS	98.312500	108.083000	187.625000	121.187500	133.042000	163.625000	0.219534	0.233597	0.921680	1.013278	1.758984	1.136133	1.247269	1.533984
48000-512-0-A-3LF	1	PASS	96.084000	111.834000	277.333000	106.250000	117.125000	189.500000	0.096877	0.068747	0.900787	1.048444	2.599997	0.996094	1.098047	1.776563
48000-512-0-A-3LM	1	PASS	104.542000	117.458000	228.458000	157.021000	175.500000	281.417000	0.493359	0.546881	0.980081	1.101169	2.141794	1.472072	1.645312	2.638284
48000-512-0-A-3DF	1	PASS	96.604500	108.333000	161.458000	106.125000	118.041000	535.792000	0.083981	0.110156	0.905667	1.015622	1.513669	0.994922	1.106634	5.023050
48000-512-0-A-3DM	1	PASS	103.083000	120.500000	292.000000	170.354500	189.292000	293.542000	0.629105	0.645309	0.966403	1.129687	2.737500	1.597073	1.774612	2.751956
48000-512-1-A-ref	1	PASS	202.812500	228.584000	376.041000	204.458000	234.167000	749.625000	0.019134	0.074213	1.901367	2.142975	3.525384	1.916794	2.195316	7.027734
48000-512-1-A-1LF	1	PASS	203.208000	226.083000	794.583000	199.333500	221.833000	465.375000	-0.038681	-0.044925	1.905075	2.119528	7.449216	1.868752	2.079684	4.362891
48000-512-1-A-1LM	1	PASS	204.583000	227.625000	500.291000	220.708000	245.083000	359.083000	0.146878	0.149606	1.917966	2.133984	4.690228	2.069138	2.297653	3.366403
48000-512-1-A-1DF	1	PASS	203.437500	225.875000	312.458000	199.417000	221.500000	306.250000	-0.037894	-0.039844	1.907227	2.117578	2.929294	1.869534	2.076563	2.871094
48000-512-1-A-1DM	1	PASS	205.333500	232.542000	364.667000	223.458000	253.834000	544.333000	0.166406	0.166022	1.925002	2.180081	3.418753	2.094919	2.379694	5.103122
48000-512-1-A-3LF	1	PASS	203.500000	226.708000	343.208000	204.333500	227.542000	304.542000	0.011719	0.007819	1.907812	2.125387	3.217575	1.915627	2.133206	2.855081
48000-512-1-A-3LM	1	PASS	210.417000	233.375000	1156.375000	259.083000	285.583000	445.000000	0.458587	0.491794	1.972659	2.187891	10.841016	2.428903	2.677341	4.171875
48000-512-1-A-3DF	1	PASS	204.208500	228.125000	1631.125000	205.292000	229.917000	715.000000	0.009380	0.013678	1.914455	2.138672	15.291797	1.924613	2.155472	6.703125
48000-512-1-A-3DM	1	PASS	210.000000	231.833000	1783.375000	270.583000	297.209000	387.125000	0.563672	0.592191	1.968750	2.173434	16.719141	2.536716	2.786334	3.629297
96000-64-0-A-ref	1	PASS	15.541000	17.459000	30.875000	16.500000	18.583000	31.417000	0.159375	0.156300	2.331150	2.618850	4.631250	2.475000	2.787450	4.712550
96000-64-0-A-1LF	1	PASS	16.542000	18.625000	34.958000	17.000000	19.166000	32.375000	0.068700	0.068850	2.481300	2.793750	5.243700	2.550000	2.874900	4.856250
96000-64-0-A-1LM	1	PASS	16.834000	18.792000	46.084000	19.250000	21.583000	38.417000	0.362550	0.412500	2.525100	2.818800	6.912600	2.887500	3.237450	5.762550
96000-64-0-A-1DF	1	PASS	16.500000	18.583000	35.500000	16.958000	19.125000	35.375000	0.056250	0.062700	2.475000	2.787450	5.325000	2.543700	2.868750	5.306250
96000-64-0-A-1DM	1	PASS	16.792000	18.792000	33.750000	19.625000	22.000000	35.000000	0.431250	0.481200	2.518800	2.818800	5.062500	2.943750	3.300000	5.250000
96000-64-0-A-3LF	1	PASS	16.500000	18.500000	31.625000	17.375000	19.500000	30.334000	0.143700	0.156300	2.475000	2.775000	4.743750	2.606250	2.925000	4.550100
96000-64-0-A-3LM	1	PASS	17.583000	19.750000	39.417000	23.875000	26.958000	46.084000	0.937350	1.074900	2.637450	2.962500	5.912550	3.581250	4.043700	6.912600
96000-64-0-A-3DF	1	PASS	16.500000	18.459000	44.167000	17.500000	19.542000	110.667000	0.156150	0.162600	2.475000	2.768850	6.625050	2.625000	2.931300	16.600050
96000-64-0-A-3DM	1	PASS	17.500000	19.584000	33.459000	25.333000	28.375000	47.708000	1.174950	1.300050	2.625000	2.937600	5.018850	3.799950	4.256250	7.156200
96000-64-1-A-ref	1	PASS	29.062500	32.666000	119.625000	30.000000	33.709000	438.125000	0.143700	0.156450	4.359375	4.899900	17.943750	4.500000	5.056350	65.718750
96000-64-1-A-1LF	1	PASS	29.917000	33.708000	62.583000	29.584000	33.750000	50.458000	-0.049950	-0.043800	4.487550	5.056200	9.387450	4.437600	5.062500	7.568700
96000-64-1-A-1LM	1	PASS	30.292000	33.833000	50.375000	32.250000	36.166000	61.208000	0.300000	0.349950	4.543800	5.074950	7.556250	4.837500	5.424900	9.181200
96000-64-1-A-1DF	1	PASS	30.041000	34.334000	109.000000	29.542000	33.333000	57.250000	-0.074850	-0.124800	4.506150	5.150100	16.350000	4.431300	4.999950	8.587500
96000-64-1-A-1DM	1	PASS	30.375000	34.875000	132.833000	32.417000	36.542000	70.958000	0.309375	0.256200	4.556250	5.231250	19.924950	4.862550	5.481300	10.643700
96000-64-1-A-3LF	1	PASS	30.041000	35.292000	78.334000	30.250000	35.875000	79.750000	0.031350	0.087450	4.506150	5.293800	11.750100	4.537500	5.381250	11.962500
96000-64-1-A-3LM	1	PASS	30.875000	35.500000	65.833000	36.958000	41.791000	122.667000	0.912450	0.999900	4.631250	5.325000	9.874950	5.543700	6.268650	18.400050
96000-64-1-A-3DF	1	PASS	30.000000	36.500000	1556.667000	30.334000	35.459000	58.833000	0.049950	-0.006300	4.500000	5.475000	233.500050	4.550100	5.318850	8.824950
96000-64-1-A-3DM	1	PASS	30.958000	34.875000	61.958000	38.250000	43.042000	67.250000	1.087500	1.187400	4.643700	5.231250	9.293700	5.737500	6.456300	10.087500
96000-512-0-A-ref	1	PASS	93.833000	101.833000	126.500000	95.167000	104.458000	131.292000	0.010528	0.043744	1.759369	1.909369	2.371875	1.784381	1.958587	2.461725
96000-512-0-A-1LF	1	PASS	96.833000	106.417000	144.000000	100.104500	110.791000	209.584000	0.050794	0.064069	1.815619	1.995319	2.700000	1.876959	2.077331	3.929700
96000-512-0-A-1LM	1	PASS	97.958000	109.917000	7286.375000	119.417000	134.458000	305.458000	0.400378	0.403913	1.836712	2.060944	136.619531	2.239069	2.521088	5.727338
96000-512-0-A-1DF	1	PASS	95.083000	109.875000	446.458000	99.938000	113.833000	203.709000	0.050784	0.057019	1.782806	2.060156	8.371087	1.873838	2.134369	3.819544
96000-512-0-A-1DM	1	PASS	98.792000	108.708000	291.041000	122.520500	135.916000	212.000000	0.438675	0.492975	1.852350	2.038275	5.457019	2.297259	2.548425	3.975000
96000-512-0-A-3LF	1	PASS	96.062500	106.042000	142.208000	104.625000	115.292000	257.458000	0.153131	0.174206	1.801172	1.988287	2.666400	1.961719	2.161725	4.827338
96000-512-0-A-3LM	1	PASS	104.000000	115.250000	201.458000	156.583000	172.084000	220.167000	0.992962	1.084388	1.950000	2.160938	3.777337	2.935931	3.226575	4.128131
96000-512-0-A-3DF	1	PASS	95.667000	105.583000	140.917000	105.500000	115.583000	325.042000	0.206250	0.188287	1.793756	1.979681	2.642194	1.978125	2.167181	6.094537
96000-512-0-A-3DM	1	PASS	103.895500	114.792000	228.375000	168.250000	184.792000	235.708000	1.207022	1.330463	1.948041	2.152350	4.282031	3.154688	3.464850	4.419525
96000-512-1-A-ref	1	PASS	199.000000	222.333000	296.167000	200.604000	223.459000	417.042000	0.019537	0.005475	3.731250	4.168744	5.553131	3.761325	4.189856	7.819538
96000-512-1-A-1LF	1	PASS	199.875000	222.750000	278.375000	197.875000	220.000000	288.375000	-0.035156	-0.047662	3.747656	4.176563	5.219531	3.710156	4.125000	5.407031
96000-512-1-A-1LM	1	PASS	201.958000	225.334000	295.333000	220.083000	245.083000	300.292000	0.327741	0.351562	3.786713	4.225013	5.537494	4.126556	4.595306	5.630475
96000-512-1-A-1DF	1	PASS	199.583000	226.542000	710.541000	197.708000	220.208000	500.125000	-0.031247	-0.054675	3.742181	4.247662	13.322644	3.707025	4.128900	9.377344
96000-512-1-A-1DM	1	PASS	202.166500	226.333000	388.459000	221.625000	247.750000	1867.625000	0.364453	0.388275	3.790622	4.243744	7.283606	4.155469	4.645313	35.017969
96000-512-1-A-3LF	1	PASS	199.500000	222.500000	312.334000	203.666000	226.250000	322.958000	0.083587	0.105469	3.740625	4.171875	5.856262	3.818738	4.242188	6.055463
96000-512-1-A-3LM	1	PASS	209.020500	240.500000	528.458000	258.000000	289.250000	499.167000	0.949603	1.032019	3.919134	4.509375	9.908587	4.837500	5.423438	9.359381
96000-512-1-A-3DF	1	PASS	200.291500	225.125000	304.416000	202.875000	227.416000	1424.875000	0.048441	0.034388	3.755466	4.221094	5.707800	3.803906	4.264050	26.716406
96000-512-1-A-3DM	1	PASS	208.667000	236.208000	822.875000	268.708000	302.834000	383.916000	1.125769	1.174219	3.912506	4.428900	15.428906	5.038275	5.678138	7.198425
```

## Historique du 21 décembre · deux refus T5 levés par cfabe53b

Récupération du [journal](../DA-CYBERNETIC-DAY/DECISIONS.md) af105eb9 avec rebase et
restauration automatique du travail. Adaptation de U1-ETAT-01 déclarée avant mesure dans
[REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Seule `canonical` a été retouchée pour cette
décision. Les deux messages sont vérifiés séparément, ainsi que l’état et le réencodage
après chaque refus. Pour le calcul historique, seul le message du § 16 est reconstitué.
Empreinte cd529670… inchangée. Compilation réussie. La nouvelle exécution de U1-ETAT-01
et d’ENG-TEXT reste à faire. Les deux diagnostics de refus introduits dans StateCodec.cpp
sont désormais en anglais conformément à la règle des défauts du code neuf.

Le banc privé `t5_ui` a terminé ses 24 contrôles, avec 22 PASS et 2 FAIL.
Les deux contrôles étaient PASS au [§ 16](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt).
Les deux comparaisons en échec sont intactes. Aucune nouvelle mesure lancée après le constat.

### T5-BIND-01

Le témoin T5 de 755d9a57 a produit les 5 944 dessins des 735 paramètres,
soit 79 787 040 pixels. Premier écart du candidat dans [legacyControls](../../tests/t5/Main.cpp#L96)
sur `flt.wt.type`, 160 × 96, zoom 75 %, ligne 39, workflow 0. La comparaison s’interrompt à
cette ligne. Les deux autres chaînes et la suite du flux ne sont donc pas encore vérifiées.

Le sélecteur générique lit le nombre d’options réel. En mode liste,
[day::track](../../ui/day/DayStyle.cpp#L267) peint l’indice et l’effectif. L’ajout de Formant
fait passer le compteur de 1/5 à 1/6 pour Off. Cette explication doit encore être prouvée
pixel par pixel. L’[inventaire](FORMANT-INVENTAIRE.md) exclut tout changement de cette comparaison.

Proposition à valider pour `legacyControls` seulement. Pour les trois TYPE en grand format
aux quatre zooms, produire deux dessins attendus avec le peintre public et les libellés attendus.
Vérifier intégralement le rendu à cinq choix contre le flux historique et le rendu à six contre
la commande réelle. Exiger que la seule différence provienne du compteur, sans masque ni
tolérance. Vérifier les six choix dans l’ordre et la valeur initiale. Garder la comparaison
directe pour les 5 932 autres dessins, y compris les versions compactes, les 16 légendes
du second passage et la fin stricte du flux. Aucun registre simulé ni témoin remplacé.
Si l’écart déborde cette explication, arrêt.

### T5-HELP-01

[Checks::corpus](../../tests/t5/Editor.cpp#L609) exige encore 1 297 fiches en tout.
Le fichier en contient 1 303. Les 1 299 premières lignes physiques, dont les 1 297 fiches
historiques, sont identiques octet par octet au fichier de 447d450e. Les six fiches ajoutées
sont VOWEL et SHIFT dans l’ordre WT, FM, GLOBAL. L’assertion de fin de tableau doit aussi
suivre ces six fiches. La ligne 828 relaie l’échec du même contrôle.

Proposition à valider pour `Checks::corpus` uniquement. Maintenir les 1 297 fiches et les
188 variantes TENSOR. Vérifier séparément les six dernières fiches dans l’ordre, clés,
famille et quatre champs FR/EN exacts de l’inventaire. Exiger 1 303 fiches, recherche de
chaque clé à sa position et fin stricte. Toutes les autres vérifications restent inchangées.

Passage Mac officiel non lancé. La comparaison officielle de SETUP et TOOLS reste à faire
face aux 2,92 et 4,25 ms du § 16, seuil inchangé de 2 ms. Il reste également des preuves
privées, notamment état v11, MATRIX, interface, stabilité, temps réel et CPU.
Aucun commit F2, aucune publication ni installation. Verrou § 16 inchangé.

## Historique du 20 décembre 2026

### Arrêt sur U1-ETAT-01, levé par af105eb9

Le 20 décembre 2026 à 23 h 13, Claude a précisé le critère MODE et les trois choix supplémentaires
de PERFORMANCE par délégation du propriétaire ([journal](../DA-CYBERNETIC-DAY/DECISIONS.md)).
Récupération par rebase automatique avec restauration du travail local. Critères
[déclarés avant mesure](../REMISE-EN-ORDRE-CI.md) sur la branche de développement.

### Résultats privés

Le banc général de l’éditeur termine avec 363 critères, 351 PASS et 12 FAIL, dont les 11 FAIL
historiques et U1-ETAT-01. Il compte 13 518 479 contrôles et 23 échecs individuels contre 22 au § 16.
Les médianes de dessin de SETUP et TOOLS sont de 3,27 et 4,98 ms sur ce parcours privé
(2,92 et 4,25 ms au § 16). Ces deux valeurs dépassent toujours le seuil de 2 ms.
BANK LAB donne 2,87 ms contre 2,92 ms. Aucun verdict officiel F2 à ce stade.

- Interface a vérifié 10 annulations par chaîne, 30 au total. Changement de type et gestes sans
  écriture de MODE. Chacune des trois chaînes a reçu une seule notification de restauration
  identique par annulation (30/30), sans geste MODE. Les 30 états complets ont été rétablis.
  Mécanisme d’annulation du § 16 inchangé.
- UI04-COV et AX-01 réussissent chacun sur 1 709 états prévus plus 3 choix distincts de PERFORMANCE.
  Total réel de 1 712, 788 paramètres sur 788. RT-CTX-01 réussit sur 42 cas et 111 cases
  historiques plus 3 cas et 6 cases Formant, soit 45 cas et 117 cases.
- P1-APPLY conserve les 424 occurrences. B204-APPLY applique les 12 ajouts et conserve
  les 3 absences, 0 non appliquée et 17 textes hors table de la référence.
- 500 fichiers historiques relus après activation de Formant. Les 125 presets et les 125 états VST3
  du § 16 passent avec et sans éditeur. Les 6 336 rendus des anciens types, puis les mêmes
  avec mouvement des six nouveaux réglages, sont identiques au bit près. La comparaison dans
  Reason reste à faire sur F2. Les preuves privées du lot restent incomplètes.
- Premier passage privé de l’éditeur, ENG-TEXT a relevé 28 messages français résiduels contre 26.
  Les deux nouveaux diagnostics de refus d’un type ou d’une destination dans un ancien format
  n’étaient pas traduits. Ils sont désormais rédigés en anglais dans StateCodec.cpp.
  Reconstruction réussie. La nouvelle mesure complète reste à faire après validation.

### Incompatibilité à soumettre à Claude

Le [témoin du § 16](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt) donne PASS pour U1-ETAT-01.
Sur F2, les 23 états et les cinq vérifications par état passent avant l’échec de la ligne 357 de
[U1Tests.h](../../tests/wrapper/U1Tests.h). L’empreinte exigée reste
`cd529670abf193caa099dad805e1db21f5121ba3a4b5fd624c8649411f3ee556`.

La ligne 229 préfixe chaque texte par `SUBDESTRUCKT_STATE 11`. Les deux lecteurs refusent bien
ce double en-tête sans modifier l’état. La ligne 231 inclut le diagnostic dans l’empreinte pour
chacune des 46 combinaisons état et portée. La lecture du code établit une différence certaine.

- § 16, maximum 10, le lecteur renvoie `etat ecrit par une version plus recente (format 11) : refuse, aucune lecture des formats futurs`.
- F2, maximum 11, le lecteur accepte le premier en-tête puis renvoie `ligne inconnue : SUBDESTRUCKT_STATE` au second.

L’[inventaire](FORMANT-INVENTAIRE.md) couvre le refus aux lignes 227–230. Il ne couvre pas
l’assemblage de la preuve à la ligne 231. L’identité de tous les autres octets de cette empreinte
reste à prouver. Aucune modification du témoin ni de cette comparaison.

Proposition pour `canonical` uniquement, à déclarer après validation. Exiger le diagnostic exact
du double en-tête, vérifier séparément le refus de la version future 12 avec son message exact
et l’absence de mutation après chaque refus. Pour la seule comparaison historique, conserver
chaque encodage réel et reconstituer uniquement le diagnostic du § 16 après ces contrôles.
Exiger l’empreinte d’origine inchangée. Tout autre écart impose un nouvel arrêt.

Aucun commit F2, passage officiel, changement du verrou, installation ou publication.
Commande d’essai réservée à la conformité de F2.

## Historique du précédent arrêt, levé par b18598aa

**Arrêt sur la réécriture de MODE par Annuler.** Le 20 décembre à 22 h 08,
Claude a validé RT-CTX-01 par délégation du propriétaire ([journal](../DA-CYBERNETIC-DAY/DECISIONS.md),
`c2d749b5`). Rebase et restauration locale réussis. L’adaptation a été déclarée
avant mesure. Dans `R2TTests.cpp`, seules `wantFilter` et `testCtxT` ont changé.
Le registre réel fournit les 45 cas attendus. La vérification des 42 cas et 111
cases historiques reste distincte des 3 cas et 6 cases Formant. Le verdict
d’exécution de RT-CTX-01 reste à obtenir.

## Premier essai de PERFORMANCE

Les cases du type 5 de WT, FM et GLOBAL utilisent directement les identifiants
des deux commandes ajoutées, sans changement de FltOff ni de géométrie.
Le banc privé Interface a compilé. Sur WT, avec MODE fixé à 4, sa première
assertion de surveillance de MODE a échoué. Un second essai avec journal par
action, même assertion, a isolé la notification.

| Action sur WT | MODE relu | Notifications cumulées | Gestes MODE |
|---|---:|---:|---:|
| Choix du type 5 | 4 | 0 | 0 |
| VOWEL à 0,75 | 4 | 0 | 0 |
| Annuler | 4 | 1 | 0 |

Sur ce premier cas, le filtre 5 n’a plus de sélecteur MODE et VOWEL occupe
la position attendue. L’arrêt est intervenu avant la vérification de SHIFT. À l’annulation du son, `applyHistory` passe par `applyState(target, true)`.
Dans `plugin/PluginProcessor.cpp` du § 16, lignes 837, 515 et 98, ce chemin
appelle déjà `setExact` puis `setValueNotifyingHost` pour chaque base du son,
y compris MODE à valeur inchangée. Le constat sur le § 16 vient de la lecture du
code. La mesure ci-dessus vient du candidat. Aucune modification du mécanisme
d’annulation.

Décision demandée sur la distinction entre la commande et sa restauration.
Exiger zéro écriture MODE au changement de type et pendant le geste, puis une
seule notification de restauration avec valeur identique, zéro geste MODE et
état intégralement rétabli. Vérifier les 30 annulations sur les trois chaînes.

Autre point à confirmer avant l’exploration complète. Les 1 709 états prévus
par l’inventaire UI04-COV et AX-01 ajoutent 54 états de PROCESS aux 1 655
historiques. Les deux parcours incluent aussi les trois menus de PERFORMANCE.
Prévision à vérifier séparément, 3 choix supplémentaires, soit 1 712 états.
Aucun total modifié sur cette hypothèse.

La toute première configuration CMake a demandé Interface.cpp avant sa création.
Après ajout du fichier le banc privé a compilé. La compilation du banc général reste
à terminer avec les adaptations inventoriées de WrapperTests et Ui04Tests
(assertions de compilation à 782 paramètres et version 10). Passage Mac officiel
non lancé, aucun commit F2, aucune installation ni publication.

## Historique de la décision RT-CTX-01

Le propriétaire a validé les deux cases
de PERFORMANCE le 20 décembre à 21 h 28, « Oui, VOWEL et SHIFT (Recommandé) »
([journal](../DA-CYBERNETIC-DAY/DECISIONS.md), `346c467c`). Récupération par
rebase avec restauration des modifications locales. Extension déclarée dans
[REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) avant mesure. L’autorisation ne
couvre aucun changement de contrôle historique.

## Incompatibilité constatée à la lecture, sans exécution

[RT-CTX-01](../../tests/wrapper/R2TTests.cpp#L329) ne figure pas dans
l’inventaire validé. Trois exigences empêchent de satisfaire ce contrôle
avec le registre réel et les commandes décidées.

- Lignes 180–186, le type 5 reçoit par défaut les attentes MODE et FLT MIX.
- Lignes 352–369, le test parcourt tous les choix mais écarte les identifiants
  hors du bloc FltOff. Les deux cases des paires 782–783, 784–785 et 786–787
  ne seraient donc jamais relevées.
- Lignes 405–408, le test impose exactement 42 cas et 111 cases. Même avant
  de remplacer MODE et FLT MIX, le sixième type porte le parcours à 45 cas.

Demande limitée à `tests/wrapper/R2TTests.cpp`, fonctions `wantFilter` et
`testCtxT`. Conserver les 42 cas et 111 cases historiques, en vérifier
séparément 3 et 6 de plus. Pour le filtre 5, contrôler la paire exacte
de la chaîne, dans l’ordre VOWEL puis SHIFT, et refuser tout intrus ou doublon.
Exiger 45 cas et 117 cases au total, les mêmes vérifications de légende,
disponibilité, commande et valeur, les mêmes tolérances et zéro écart.
Le nouveau banc Interface reste chargé notamment de l’annulation, de MODE
et du retour aux types 0 à 4.

Cette demande a été acceptée dans le journal c2d749b5.

## Origine de la décision sur PERFORMANCE

L’éditeur utilise PERFORMANCE V2 (`ui/MainEditor.cpp:571`). Sur WT, FM et GLOBAL,
`typeItems` ne distingue que les types 2, 3 et 4 du cas par défaut
(`ui/PerformanceV2.cpp:75–84`). Pour le type 5, il renvoie donc MODE du filtre
Multimode et FLT MIX. MODE est un sélecteur `MicroChoice` (lignes 521–528).
La règle qui grise les commandes inutilisées ne traite que les commandes
continues (lignes 304–314). On peut donc modifier le MODE mémorisé de Multimode
sans agir sur Formant. Le calcul du type 5 ne lit jamais ce MODE
(`source/dsp/Filters.cpp:170–176`). Ce constat reste à éprouver dans l’éditeur.

Décision limitée à `ui/PerformanceV2.cpp` pour le type 5 des trois chaînes.
Affecter les deux cases contextuelles existantes à VOWEL et SHIFT, sans
déplacer les commandes. Conserver CUTOFF inactif et RES actif. Dans le nouveau
banc `tests/formant/Interface.cpp`, vérifier les associations sur chaque chaîne,
la commande et son annulation, l’absence d’écriture dans MODE, puis le retour aux
réglages des types 0 à 4. La vérification du contrôle historique a ensuite révélé le conflit ci-dessus.

## Travail local avant l’arrêt

- Récupération de `433f658c` sur la branche de développement. Déclaration de
  HR-01 et des trois empreintes attendues dans REMISE-EN-ORDRE-CI avant mesure.
- Registre étendu à 788 paramètres. Les trois fichiers générés comptent 798,
  792 et 793 lignes et leurs SHA-256 correspondent aux prévisions.
  Première compilation privée du VST3 réussie. Les preuves F2 restent à faire.
- Témoins Reason de Claude sur le § 16, version complète `447d450e`, avant
  installation. Empreinte du binaire installé vérifiée
  `ec6b78d4d568fb8fed1a4248fbd137676108c0f3208d092c2a24fe6fa1f7cfcd`.
  D’après sa recette privée, 012, 123, 234, 340 et 401 sont conservés à l’arrêt,
  après lecture, après réouverture et sur instance neuve. Aucun TYPE automatisable.
  Après réouverture, l’étiquette indique « Init (0.1.0-b5) * » malgré les valeurs
  restaurées. Cet écart précède F2. WAV stéréo de 8 s, 88 200 Hz, 24 bits, sans
  dithering, tampon 512, note 60 à vélocité 100 de 2.1.1.0 à 3.1.1.0,
  export de 1.1.1.0 à 5.1.1.0. Son de 2 à 5 s. Aucune comparaison avec F2 à ce stade.

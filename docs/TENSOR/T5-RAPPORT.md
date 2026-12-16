# TENSOR T5 · Rapport des passages Mac

Branche `feature/arch-g4-full-development`. [Règle de 23 h 05](CONSIGNE-CODEX-T5.md) et [registre](PASSAGES-MAC/REGISTRE.md). Le verdict du Mac conditionne la suite. Chaque relevé identifie le commit local mesuré, son arbre et les six empreintes Git requises. Le fichier `out/commit.txt` de l’archive permet de retrouver son identifiant avec `git hash-object -t commit` si la publication GitHub recrée le commit avec d’autres métadonnées.

## Envoi 0 · 15 décembre 2026

**Passage Mac [83105c6b-1](PASSAGES-MAC/83105c6b-1/resultats.txt) conforme en 12 min 13 s.** Export du commit local `83105c6b1735b7cfcacdef427c3369bdf32fd99c`. Les [six empreintes](PASSAGES-MAC/83105c6b-1/empreintes.txt) sont celles de `beead34`. Le produit correspond au verrou `1d6adf52`. Le [Mac M4 Max](PASSAGES-MAC/83105c6b-1/machine.txt) constitue la référence des envois suivants.

- Barrière brute en refus. Les 19 échecs d’interface du n° 474 subsistent. Libellés et dénominateurs identiques, seules les durées de MX-COST-01, BL-COST-01 et S-COST-01 changent. Les neuf exceptions documentées restent présentes. Aucun écart propre au Mac, doublon ou résultat absent. INV-01 et BL-FLUID-01 passent.
- T1 36/36, T2 21/21, T3 20/20. Les deux R1, G-18w, LOCK-ST-01, LOCK-ST-02 et LOCK-OFF-01 passent. Aucun changement de test, workflow ou option de compilation. RTSan, manuel, installation et Reason hors du passage Mac.
- [Mesures CPU](PASSAGES-MAC/83105c6b-1/cpu.txt). Aucun cas invalide au premier essai, aucune reprise, aucun cas non concluant. T2-CPU-01 et T3-CPU-01 passent sur 32 cas, huit remplacements et 114 688 prises. CPU-NEG-01 passe. Les deux refus valides donnent +7,503075 et +7,381200 points à vide, +7,493775 et +7,371900 en charge, médiane puis 95e centile. Durée ajoutée 6,580 s.

**Historique conservé.** [ARCH-G4 n° 474](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49623785962) sur `beead34`. Tentative 1, 13 cas invalides au premier essai, 27 reprises, un cas T2 non concluant, témoin réussi, 215,090 s ajoutées. Tentatives 2 et 3 annulées avant exécution. Tentative 4, 13 cas invalides, 49 reprises, six non concluants dont deux T2, trois T3 et un témoin, 319,804 s ajoutées. Aucune mesure valide du produit au-delà des limites. Aucun témoin ralenti accepté à tort. Les deux refus sont conservés.

Le [n° 472](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49604642985) sur `95d88ca` utilisait encore l’ancien banc. À 96 kHz/512, Cross Metal à vide, T3-CPU-01 a donné +1,458581 point au 95e centile puis −0,007031 à la relance. Les dépassements initiaux n° 455 et 468–471 sont détaillés dans la [note de méthode](T5-MESURE-CPU.md).

## Envoi 1 · 15 décembre 2026

**Passage Mac [d5a56d43-1](PASSAGES-MAC/d5a56d43-1/resultats.txt) conforme en 13 min 28 s.** T5 **4/4**. Commit local `d5a56d43422b356ed23ad04ad792a9187d879b8e`. [Empreintes et archive](PASSAGES-MAC/d5a56d43-1/empreintes.txt), [machine](PASSAGES-MAC/d5a56d43-1/machine.txt), [séries et décisions](PASSAGES-MAC/d5a56d43-1/cpu.txt). Le premier relevé `83105c6b-1` correspond à la publication `3f3f6c24` et au relevé `2a3b6b91`, arbres comparés à l’identique.

- S01–S02. Dans `TensorBridge::Context`, deux historiques fixes distincts, un par contexte. `prepare`, `beginBlock`, `renderBatch` et `release` bornent leur validité. `beginEpoch` périme les visites par époque. Les points des deux tours conservent la polarité et la valeur générée à la visite. La valeur instantanée suit aussi LINEAR entre deux événements. `publishLive` transfère les seuls points modifiés, sans publier l’export.
- S03–S04. `Telemetry.h` publie des mots atomiques sans verrou entre deux changements de numéro de séquence. Deux essais de lecture au plus. Dans `Engine.cpp`, invalidation à la préparation complète ou au format refusé, publication du direct à la fin de `processChunk`, retrait dans `publishTelemetry` si l’horloge ou l’autorisation manque. Fournisseur témoin isolé. Seuls ces quatre fichiers du moteur diffèrent du verrou. Plugin et interface intacts.
- T5-R1-01 passe contre `755d9a5`, sept entrées identiques à celles de T2/T3. Identité des 84 paires ordinaires et 84 forcées, latence comprise. Bit inversé détecté. T5-CLOCK-01 et T5-OBS-01 passent, dont réattaque unique de 54 à l’échantillon 128, décalage Swing, mémoire d’un seul pas, sauts et lectures omises.
- T5-RT-01 passe. Deux fois 100 000 publications. En concurrence, 397 lectures A et 402 B acceptées, 7 683 001 lectures différées par la borne de deux essais, dernière publication complète. Aucun mélange, allocation ou libération. Export intercalé, Panic et suspension vérifiés. G-18 et G-18w passent. Cible instrumentée réservée à GitHub, aucun verdict RTSan revendiqué.
- Le budget audio T5 est porté par **T2-CPU-01 et T3-CPU-01**. 32 cas valides, huit remplacements et 114 688 prises. Zéro cas invalide au premier essai, zéro reprise, zéro non concluant. CPU-NEG-01 passe avec deux refus valides, à vide +7,499925 et +7,340700 points, en charge +7,496850 et +7,353075. Durée ajoutée 6,575 s.
- T1 36/36, T2 21/21, T3 20/20, trois LOCK, INV-01, inventaire T5 et BL-FLUID-01 réussis. Barrière brute en refus sur les 19 mêmes messages et dénominateurs. Seules les durées de MX-COST-01, BL-COST-01 et S-COST-01 évoluent. Neuf exceptions documentées inchangées. Aucun absent, doublon ni nouvel échec. Intégration dans le lanceur Mac selon la règle de 23 h 05, sans modification de workflow.

Le relevé public de cet envoi abrège le dossier personnel en `~` dans le seul message RP-LANG-01. Vérification octet par octet après expansion de ce préfixe, barrière intégrale inchangée. Le journal complet reste dans l’archive brute.

## Envoi 2 · 16 décembre 2026

**Passage Mac [cbb6f2c5-1](./PASSAGES-MAC/cbb6f2c5-1/resultats.txt) conforme en 13 min 37 s.** T5 **7/7**. Commit local `cbb6f2c5126cc1e09d07618a6ff68226775b1da0`. [Empreintes et archive](./PASSAGES-MAC/cbb6f2c5-1/empreintes.txt), [machine](./PASSAGES-MAC/cbb6f2c5-1/machine.txt), [mesures CPU](./PASSAGES-MAC/cbb6f2c5-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `376b2c72` et `96918eb5`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

- P01–P02. Les surcharges de réglage, de graine, de composition et de copie gardent le départ de l’édition. Contrôles de propriétaire, révision, cible et des deux mots de graine. Les rappels voient la projection complète avec les automatisations étrangères conservées. T5-TX-01 passe, y compris réentrance, rechargement identique, Undo, changement de PLAY seul et copie de la cible figée.
- U04–U06, U09–U10, U17–U18. Capture et aperçu dans ParamLink pour le suffixe. Un seul envoi de valeur par T3. Les sept automatismes ont un début et une fin équilibrés. Glisser vertical, saisie, annulation et listes, bascules, segments et Pattern sur une seule liaison. Arc TENSOR de 3,1 points sur demande. Aucun onglet monté à cette étape.
- T5-BIND-01 et T5-MICRO-01 passent. 46 commandes et 46 alias, 17 entiers, 14 bascules, 15 listes et 104 options. Test des deux axes, de Maj avant arrondi, des annulations, des deux mots de graine et de la valeur 0x89ABCDEF. Sur les 735 paramètres sonores, **5 880 dessins et 79 380 000 pixels identiques** à la référence indépendante, deux présentations et quatre zooms. UI04-COV, BIND et ALIAS passent. UI04-CLIP inchangé sur 20 484 commandes, 646 troncatures, 68 sorties, 36 chevauchements et aucun onglet tronqué.
- Barrière brute en refus sur les mêmes 19 motifs. M1-APPLY et MICRO-COLON examinent 3 681 littéraux au lieu de 3 636 avec les nouvelles commandes. Les 171 textes, la proposition absente et les 21 espaces signalés sont inchangés. ENG-TEXT retrouve le même texte ligne 920 au lieu de 893 dans PluginProcessor.cpp, toujours 26 sur 773. Seules les durées des trois contrôles de coût historiques changent ailleurs. Aucun absent, doublon ou échec supplémentaire. Neuf exceptions documentées inchangées.
- T1 36/36, T2 21/21, T3 20/20, trois LOCK, G-18, G-18w, INV-01 et BL-FLUID-01 réussis. T2-CPU-01 et T3-CPU-01 passent, 32 cas, huit remplacements et 114 688 prises. Zéro cas invalide au premier essai, zéro reprise, zéro non concluant. CPU-NEG-01 passe avec deux refus valides. Durée ajoutée 6,592 s.

## Envoi 3 · 16 décembre 2026

**Passage Mac [20a3c72e-1](./PASSAGES-MAC/20a3c72e-1/resultats.txt) conforme en 13 min 40 s.** T5 **10/10**. Commit local `20a3c72eddae7f71d472ff0d302b07ded99c2a91`. [Empreintes et archive](./PASSAGES-MAC/20a3c72e-1/empreintes.txt), [machine](./PASSAGES-MAC/20a3c72e-1/machine.txt), [mesures CPU](./PASSAGES-MAC/20a3c72e-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `19e12852` et `494ef086`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

- PATTERN et TRANSPORT sur la vue de production, montage dans la barre réservé à E6. T5-MEM-01, COPY et LIVE réussis. Les deux modes changent de mémoire au lot 256 sans réattaque ni coupure du clavier. La copie suit la capture A3 pendant le passage à A6. Les quatre états de resynchronisation, les 30 lectures sans progrès, CC123, suspension et Panic ont été confrontés à la lecture. Aucun changement de `source/` ni `plugin/` en E3.
- TEL-INV et TEL-SRC réussis. 55 champs, 90 lectures dans 13 fichiers, aucun orphelin et les 89 premières lignes de données inchangées. Les 85 occurrences historiques restent contrôlées. La mesure supplémentaire indique 88 % pour le Gate de 112/127 malgré le niveau différent du clavier. UI04-COV, BIND et ALIAS réussis. Comparaison des 79 380 000 pixels historiques identique.
- 19 refus identiques par motif, 9 exceptions documentées, aucun absent, doublon ou succès parmi les 19. Comparé à E2, M1-APPLY et MICRO-COLON passent de 3 681 à 3 726 littéraux examinés pour toujours 171 textes, une proposition absente et 21 espaces. ENG-TEXT reste à 26/773, UI04-CLIP à 646, 68 et 36 sur 20 484. Seules les durées varient dans les trois refus de coût. BL-FLUID-01 PASS.
- CPU T2 et T3, budget T5 et CPU-NEG PASS. 32 cas, 8 remplacements, 114 688 prises hors chauffe, 588 séries brutes vérifiées. 0 cas non valide au premier essai, 0 reprise, 0 non concluant. Deux refus valides du témoin. T1 36/36, T2 21/21, T3 20/20, trois verrous, G-18, G-18w et INV-01 réussis.

## Envoi 4 · 16 décembre 2026 · premier passage refusé

**[7906079d-1](PASSAGES-MAC/7906079d-1/resultats.txt) · REFUS en 13 min 40 s.** [Empreintes et archive](PASSAGES-MAC/7906079d-1/empreintes.txt), [machine](PASSAGES-MAC/7906079d-1/machine.txt), [mesures CPU](PASSAGES-MAC/7906079d-1/cpu.txt). Un seul passage de ce commit. T5 13/14. T5-CV-01 échoue dans le témoin avant le geste bipolaire, `tests/t5/Grid.cpp:560`. La comparaison stricte rejetait le palier de deux colonnes à 32 768. La suite du contrôle et les temps bruts de dessin n’ont pas été obtenus sur ce passage. [Ancienne et nouvelle assertions et citations](../REMISE-EN-ORDRE-CI.md) selon les décisions de 1 h 39. Le § 5.3 impose l’accrochage, dont le témoin doit tenir compte sur les 32 colonnes de chaque page.

- 20 refus dont 19 historiques, neuf exceptions documentées, aucun absent ou doublon. PAGE, STROKE, GATE, T1 36/36, T2 21/21, T3 20/20, trois verrous, BL-FLUID-01, INV-01 réussis. T2-CPU-01 et T3-CPU-01 passent, 32 cas, 8 remplacements, 114 688 prises. 0 cas non valide au premier essai, 0 reprise, 0 non concluant. Deux refus valides du témoin CPU-NEG-01.
- Reprise dans une copie indépendante sur le Mac après blocage des lectures de Documents. L’export du premier passage redonne exactement l’arbre `1e719ce9d126ca09f66b05266a289a78abfcd6f8` sur le parent `4a0ec0f0`. L’objet commit de l’archive vérifie l’identité `7906079d402f15ba56ff8eb964ac7116f956f67d`. Relevé repris de l’archive intégrale, même ligne au registre, préfixe du dossier personnel abrégé dans la copie publique. Le volet sous RTSan de T5-RT-01 reste à traiter sur décision du propriétaire avant clôture.

## Envoi 4 · 16 décembre 2026

**Passage Mac [85a3425d-1](./PASSAGES-MAC/85a3425d-1/resultats.txt) conforme en 13 min 40 s.** T5 **14/14**. Commit local `85a3425daa1c3062610f20542c0d9f40841326ad`. [Empreintes et archive](./PASSAGES-MAC/85a3425d-1/empreintes.txt), [machine](./PASSAGES-MAC/85a3425d-1/machine.txt), [mesures CPU](./PASSAGES-MAC/85a3425d-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `5a65c995` et `4a0ec0f0`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

- T5-PAGE-01, STROKE, GATE et CV passent. Matrice CV de 32 cas, données anciennes, observations sur deux tours, dessin intégral. Le produit est identique à celui de `7906079d`. Seule la ligne 560 de `tests/t5/Grid.cpp` a été remplacée dans les six empreintes. Ancienne assertion `lane.original[first + n] < lane.original[first + n - 1]`. Nouvelle assertion `current == expected` pour chaque colonne, puis `previous == 32768 && current == 32768` pour deux points dans la bande BI, `current < previous` dans tous les autres cas. Témoin rationnel indépendant et contrôle des constantes exactes. § 5.3 du plan : « Accrochage UNI 1/256 et BI 3/215 de la hauteur utile. » § 8 : « accrochage de part et d’autre du centre et zéro exact ». Aucun changement de seuil.
- 19 refus historiques, neuf exceptions documentées, aucun résultat absent, dupliqué ou nouvellement réussi. Comparé à E3, M1-APPLY et MICRO-COLON passent de 3 726 à 3 825 littéraux pour toujours 171 textes, une proposition absente et 21 espaces. ENG-TEXT reste à 26/773, UI04-CLIP à 646, 68 et 36 sur 20 484. Les trois refus de coût ne diffèrent que par leurs durées. BL-FLUID-01, TEL-INV et TEL-SRC passent.
- T1 36/36, T2 21/21, T3 20/20, trois verrous, G-18w, INV-01 réussis. T2-CPU-01 et T3-CPU-01 PASS, 32 cas, 8 remplacements, 114 688 prises. 0 cas non valide au premier essai, 0 reprise, 0 non concluant. CPU-NEG PASS avec deux refus valides. 588 séries brutes vérifiées.

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 6941.500 2164.042 2140.959 2121.291 2112.208 2111.084 2118.667 2110.625 2114.333 2135.542 2117.833 2118.083 2109.583 2109.209 2128.708 2112.500 2112.250 2122.167 2108.459 2128.875 2111.292 2111.083 2118.542 2115.500 2154.625 2107.708 2107.166 2114.125 2113.208 2108.209 2127.084 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5673.500 1980.042 1975.500 1976.000 1977.875 1996.125 1978.542 1987.584 1975.209 2008.000 1984.458 2003.458 1986.417 1985.666 1996.209 2008.167 1989.208 2017.917 1988.500 2029.667 2020.083 2022.667 2001.750 2027.542 2003.500 2021.792 2118.917 2052.709 2016.083 2042.958 2025.625 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 8882.416 2770.625 2729.667 2732.958 2698.000 2715.250 2716.833 2733.500 2687.917 2720.291 2722.958 2716.625 2697.541 2714.875 2706.500 2713.167 2690.000 2713.250 2701.958 2700.958 2691.458 2700.084 2706.458 2702.542 2687.667 2699.667 2713.750 2712.083 2713.542 2744.291 2748.666 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 7866.458 2496.417 2524.125 2497.958 2482.958 2525.042 2517.166 2512.250 2514.750 2530.708 2631.708 2603.916 2545.666 2531.708 2522.167 2521.709 2516.042 2542.334 2526.167 2531.250 2520.125 2547.583 2544.375 2534.083 2536.583 2546.416 2550.333 2555.084 2553.625 2559.208 2574.167 plaques=1
```

## Envoi 5 · 16 décembre 2026

**Passage Mac [a933096f-1](./PASSAGES-MAC/a933096f-1/resultats.txt) conforme en 13 min 40 s.** T5 **21/21**. Commit local `a933096f88fc8e571b88f90df65dc9f19820d08b`. [Empreintes et archive](./PASSAGES-MAC/a933096f-1/empreintes.txt), [machine](./PASSAGES-MAC/a933096f-1/machine.txt), [mesures CPU](./PASSAGES-MAC/a933096f-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `9d4b11ea` et `5db822b2`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

- T5-PITCH-01 et DRIFT vérifient 180 couples de fondamentale et gamme, les deux modes à RESET avec 0x89ABCDEF et les observations natives sur les quatre sorties coupées. T5-SCOPE-01 et COMPOSE couvrent les sept portées, les seize mémoires, 01–06 et 01–03, le prochain tirage et les refus.
- T5-DIAG-01 emploie les écritures réelles et des réponses simulées aux dialogues. Empreintes témoins, remplacement, refus et annulation vérifiés. T5-UNDO-01 et ISOL vérifient l’ordre commun, les gestes annulés, les projets v7 et v9, les deux instances et la protection des liaisons Source et Via. Aucun refus de passage, aucune correction après mesure. Barre et Inspector réservés à E6.
- T1 36/36, T2 21/21, T3 20/20, trois verrous PASS. CPU 32 cas et 8 remplacements, signaux identiques, 0 invalide au premier essai, 0 reprise, 0 non concluant, CPU-NEG-01 PASS avec deux refus valides. INV-01 conforme. T5-RT-01 en Release, volet RTSan toujours à traiter.
- 653 résultats. Aucun absent, 9 exceptions documentées et 19 refus historiques. Comparés à E4, 14 messages de refus identiques. Les temps de MX-COST, BL-COST et S-COST varient, mêmes motifs et bases. M1-APPLY et MICRO-COLON portent sur 3 927 littéraux au lieu de 3 825, toujours 171 français, une proposition absente et 21 espaces. ENG-TEXT 26/773, UI04-CLIP 646/68/36 pour 20 484 commandes. BL-FLUID-01 PASS.

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 6833.000 2146.000 2130.000 2114.958 2100.416 2104.834 2117.125 2105.459 2104.917 2111.917 2111.500 2133.500 2115.375 2116.125 2126.958 2135.042 2116.625 2126.625 2118.791 2121.834 2119.875 2121.667 2138.125 2129.125 2103.667 2104.375 2103.750 2112.500 2119.875 2137.042 2123.792 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5700.083 1988.333 1988.125 1968.583 1988.166 1981.708 2157.542 1974.833 1979.083 1982.500 2041.958 1973.542 1983.166 1994.958 1975.958 2001.958 1975.375 1993.333 1999.125 1984.084 2008.333 1986.708 2010.500 1990.000 2013.375 2112.958 2048.875 2025.791 2008.834 2019.250 2017.209 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 8859.333 2760.250 2737.625 2722.000 2710.208 2722.709 2708.292 2711.875 2720.250 2726.584 2703.916 2707.250 2699.750 2709.667 2709.292 2745.541 2691.958 2732.167 2712.916 2727.916 2693.375 2705.166 2736.500 2714.625 2707.833 2726.666 2722.750 2717.500 2698.417 2833.292 2759.875 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 7734.084 2543.958 2528.041 2517.834 2504.166 2518.833 2510.833 2517.375 2516.750 2549.417 2526.000 2552.708 2531.167 2584.834 2579.958 2561.625 2588.583 2577.291 2577.833 2602.458 2598.834 2609.250 2576.834 2588.958 2600.375 2648.917 2608.292 2621.167 2589.583 2631.375 2638.708 plaques=1
```

## Envoi 6 · 16 décembre 2026 · premier passage refusé

**[9c86db48-1](PASSAGES-MAC/9c86db48-1/resultats.txt) · REFUS en 14 min 40 s.** [Empreintes et archive](PASSAGES-MAC/9c86db48-1/empreintes.txt), [machine](PASSAGES-MAC/9c86db48-1/machine.txt), [CPU](PASSAGES-MAC/9c86db48-1/cpu.txt). Un seul passage de ce commit. Arrêt avant publication pour deux nouveaux refus historiques, en plus des deux nouveaux critères T5 en échec. La règle des contrôles oubliés du 16 décembre vers 6 h 50 ne s’étend pas à ces refus. Aucune relance.

- 660 résultats, aucun absent ni doublon, neuf exceptions, 23 refus dont les 19 historiques. T5 26/28. STYLE, INS, KEY, HELP et COST passent ainsi que les 21 précédents. T1 36/36, T2 21/21, T3 20/20, trois verrous, INV-01, BL-FLUID-01 et BL-MEM-01 PASS. Après 20 APPLY, deux banques conservées sur deux au plus. T5-BIND-01 conserve les pixels témoins. UI04-COV atteint 781 identifiants, les 46 accès hôte, 40 contextes et 2 084 états.
- Seul ajustement hors § 9, [déclaration RP-GEST-01](../REMISE-EN-ORDRE-CI.md). Dans `tests/wrapper/R2PTests.cpp`, ligne 1128 avant, 1199 après, `t.count() == 3` devient `t.count() == 4`. Le reste de la fonction est identique. Résultat intégral inchangé entre E5 ligne 622 et E6 ligne 629, FAIL, 80 gestes, 31 familles, seul écart « ecran d'enveloppe : Glisser un point : temps et niveau ».
- **T5-BAR-01 et WS-P13.** À 960 px, zoom 75 %, état initial, le message de la barre ne passe pas le contrôle de visibilité et de contenu (`tests/t5/Editor.cpp:74`). La première rangée ne réserve pas sa place. WS-P13 relève un minimum de 47 px pour UNDO et 78 pour REDO, contre 78 et 78 en E5, seuil de 50. WS-P15 passe les 96 vérifications. BAR-R1 passe de 60 cellules hors gabarit sur 258 à 63 sur les 258 historiques et 21 sur 86 dans TENSOR. Le témoin d’autonomie et AUTHORIZE sont tous deux présents à 960 en suspension. Corriger la répartition des largeurs dans `ui/MainEditor.cpp` requiert une décision après ce refus historique.
- **T5-LAY-01 et TRK-MAP.** `tests/t5/Editor.cpp:211` signale RATE, rectangle 976, 51, 65 × 58. Avec 31 points réservés dans `ui/MicroChoice.h`, il en reste 34. UI04-CLIP retrouve 20 484 commandes historiques et leurs 646 troncatures, 68 sorties et 36 chevauchements. Sur les 1 376 commandes ajoutées, 12 troncatures. Le relevé géométrique de TRK-G indique 12 écarts sur 48 contextes TENSOR. Il entre dans TRK-MAP (`GestureTests.cpp:1590,1748`). Les 36 pistes et 84 segments historiques et les 852 choix TENSOR ont zéro écart de geste. TRK-MAP passe de PASS à FAIL. La concordance des douze écarts avec le manque de largeur de RATE reste à vérifier après correction. Anomalie distincte repérée à la lecture, le constructeur de la matrice LAY à la ligne 265 ne reçoit pas l’argument de suspension prévu au § 4. La campagne s’est interrompue dans le premier état de cette matrice.
- **Comparaison des autres motifs avec E5.** HUD-CTX conserve 693 727 écarts sur 2 101 030 pixels, TENSOR ajoute 49 548 pixels sans écart. B204-APPLY passe de 2 957 à 3 187 occurrences et de 1 458 à 1 688 appliquées, mêmes absences et mêmes défauts. M1-APPLY et MICRO-COLON portent sur 4 146 littéraux au lieu de 3 927, toujours 171 français, une proposition absente et 21 espaces. RP-TXT-01 garde 983 bulles sur 1 027 et les 44 manques historiques, 988/988 de TENSOR et du quatrième onglet, 152/152 communes revisitées, 1 074 textes et même désaccord ui.bar.presets. RP-FIT-01 passe 4 296 variantes. Les trois mesures de durée MX-COST, BL-COST et S-COST varient. Neuf des 19 lignes de résultat restent identiques, dont TRK-G dont le complément géométrique est détaillé ci-dessus.
- **CPU.** 32 cas, 8 remplacements, deux témoins refusés à juste titre, 588 séries. 0 cas invalide au premier essai, 0 reprise, 0 non concluant. T2-CPU-01, T3-CPU-01 et CPU-NEG-01 PASS. Signaux identiques, témoin de bit altéré détecté. T5-RT-01 en Release, volet RTSan toujours en attente.
- **Coût de l’affichage.** Médiane, 95e centile et maximum en ms sur 300 lectures après chauffe par cas. À 1 440, KEYS 0,293 / 2,774 / 3,710 et CV A 1,123 / 4,058 / 22,736. À 960, KEYS 0,223 / 1,581 / 4,785 et CV A 1,222 / 4,042 / 11,085. Aucune mesure retranchée. Limites respectées de 8 ms en médiane et 16 ms au 95e centile. Chaque série, une invalidation au repos, zéro en masqué, zéro reconstruction après chauffe et zéro dessin plein en lecture. Captures V1 et CV A en 1× et 2× dans `out/t5/preuves/`. Les captures étroites n’ont pas été atteintes.

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 6942.542 2144.459 2118.583 2107.667 2090.250 2098.375 2101.041 2093.834 2084.333 2091.083 2096.292 2092.542 2085.709 2096.000 2099.667 2110.083 2089.667 2093.750 2101.708 2094.209 2083.291 2102.584 2092.583 2092.834 2089.375 2093.167 2100.750 2246.625 2148.000 2120.625 2104.917 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5573.583 1981.167 1969.083 1965.167 1960.458 1970.208 1973.708 1989.042 1964.542 1968.208 2039.625 2060.708 2005.041 1996.750 1988.916 1984.416 1976.125 1990.584 1986.458 2001.208 1996.750 1991.667 1995.375 1995.208 1994.750 1999.333 2005.375 2003.792 2007.167 2011.875 2015.333 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 8882.875 2768.083 2733.625 2722.042 2704.667 2718.750 2713.375 2717.209 2702.625 2713.333 2710.750 2716.625 2695.958 2708.125 2719.083 2711.084 2693.708 2711.916 2714.541 2729.917 2698.250 2712.584 2717.500 2714.041 2800.708 2786.375 2735.375 2708.125 2685.375 2694.750 2690.208 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 7724.958 2513.125 2495.000 2492.500 2487.250 2502.958 2495.458 2514.750 2509.208 2504.250 2502.750 2528.458 2506.875 2516.000 2516.125 2562.166 2521.750 2537.166 2535.250 2536.583 2546.459 2545.000 2574.417 2542.833 2571.667 2564.584 2581.917 2587.541 2554.916 2573.833 2592.959 plaques=1
```

## Envoi 6 · 16 décembre 2026 · deuxième passage refusé

**[1cd37553-1](PASSAGES-MAC/1cd37553-1/resultats.txt) · REFUS en 15 min.** [Empreintes et archive](PASSAGES-MAC/1cd37553-1/empreintes.txt), [machine](PASSAGES-MAC/1cd37553-1/machine.txt), [mesures CPU](PASSAGES-MAC/1cd37553-1/cpu.txt). Nouveau commit après le [premier refus](PASSAGES-MAC/9c86db48-1/resultats.txt), un passage de ce commit. [Décision de 7 h 30 et préparation du banc](../REMISE-EN-ORDRE-CI.md).

- **WS-P13 et T5-BAR-01.** La barre épuisait la largeur de la première rangée avant la fin des actions. `ui/MainEditor.cpp` réserve désormais la navigation et la taille des actions avant les textes. En disposition étroite, 18 points pour la marque et le message au-dessus des quatre actions de 26 points de haut. UNDO passe de 47 à 78 px, REDO mesure 78 px, seuil de 50 px. Les 56 configurations de BAR passent, y compris les deux états à 960 px. Les 96 contrôles WS-P15 passent. Dans BAR-R1, 60 cellules historiques hors gabarit sur 261, puis 20 sur 87 dans TENSOR, sans coupe ni chevauchement de ces cellules. Les trois cellules de plus par rapport aux 258 d’E5 proviennent de l’indicateur AUTONOMY désormais visible en suspension à 960 dans chacun des trois espaces, en présence d’AUTHORIZE.
- **TRK-MAP et T5-LAY-01.** `ui/TensorView.cpp` réserve 70 points à RATE au lieu de 65 dans la disposition étroite. Le texte en garde 39 au lieu de 34. Les 12 écarts ont disparu. TRK-MAP réussit les gestes historiques et les 852 choix TENSOR. UI04-CLIP retrouve 646 troncatures, 68 sorties et 36 chevauchements sur 20 484 commandes historiques et aucun écart sur les 1 376 supplémentaires. Dans `tests/t5/Editor.cpp:265`, `Fixture f(suspended ? "sizes-paused" : "sizes");` devient `Fixture f(suspended ? "sizes-paused" : "sizes", suspended);`. § 4, ligne 110 du plan, « avec et sans Inspector, autorisé et suspendu, soit 48 configurations de base. » La ligne 277 et toutes les assertions sont inchangées.
- **EC-25, nouveau refus.** Dans la barre étroite de ce commit, la largeur réservée à PEAK est passée de 204 à 184 px. La largeur dépasse les 180 px de sécurité mais ne suffit pas aux valeurs extrêmes avec unité. Trois troncatures sur les 15 vérifications contre zéro à 204 px lors du premier passage. La hauteur, les états et les sept repeints sont conformes. Correction prévue dans le seul `ui/MainEditor.cpp` de l’envoi 6, restitution des 204 px en resserrant les intervalles en amont. Aucune modification du contrôle.
- **Bilan.** 660 résultats, aucun absent ou doublon. Neuf exceptions documentées et 20 refus, dont les 19 connus. Les compléments de HUD-CTX et RP-TXT-01 et les motifs de B204-APPLY restent ceux du premier passage. RP-GEST-01 identique à E5. T5 28/28, T1 36/36, T2 21/21, T3 20/20, trois verrous, BL-MEM-01, BL-FLUID-01 et INV-01 PASS. T5-RT-01 en Release seulement.
- **CPU.** 0 invalide au premier essai, 0 reprise, 0 non concluant. T2-CPU-01 et T3-CPU-01 PASS, 32 cas, huit remplacements et signaux identiques. Deux refus valides du témoin CPU-NEG-01. 588 séries, durée ajoutée 6,722 s.
- **Affichage.** Médiane / 95e centile / maximum en ms. À 1 440, KEYS 0,507 / 2,983 / 4,113 et CV A 1,471 / 4,559 / 23,651. À 960, KEYS 0,321 / 1,938 / 4,059 et CV A 1,568 / 4,570 / 10,671. Toutes les mesures sont conservées. Repos 1/30, masqué 0/30, aucune reconstruction après chauffe. Douze captures de ce passage en 1× et 2×.

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 7156.583 2167.084 2146.208 2241.458 2169.666 2116.458 2117.167 2162.542 2196.292 2194.291 2133.417 2160.459 2109.791 2125.875 2121.958 2259.750 2148.042 2127.708 2115.375 2140.500 2111.333 2144.333 2136.250 2136.708 2117.084 2118.583 2108.625 2152.083 2197.209 2151.750 2116.625 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5670.791 1971.583 2003.792 1950.791 1959.750 1961.083 2005.375 1969.083 1974.416 1968.208 2020.375 1987.083 1998.625 1976.917 2004.958 1997.542 1997.625 2023.041 1994.375 2012.709 1998.125 2007.125 2005.750 2048.542 2020.333 2040.958 2029.625 2017.792 2029.208 2038.208 2025.375 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 9036.542 2789.375 2758.917 2826.875 2764.708 2862.250 2774.083 2760.792 2829.875 2756.917 2721.541 2775.333 2730.291 2738.584 2745.709 2714.875 2705.416 2709.333 2802.458 2714.458 2705.041 2753.792 2759.250 2722.750 2793.583 2738.708 2754.792 2711.708 2722.833 2710.667 2799.125 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 7892.958 2566.000 2531.000 2532.833 2518.584 2505.917 2520.000 2550.500 2541.875 2553.917 2524.125 2567.292 2546.750 2547.666 2599.041 2577.792 2591.583 2620.250 2585.708 2628.458 2591.625 2613.083 2585.000 2610.250 2588.708 2622.791 2642.042 2630.542 2614.750 2633.708 2670.375 plaques=1
```

## Envoi 6 · 16 décembre 2026

**Passage Mac [3889727d-1](./PASSAGES-MAC/3889727d-1/resultats.txt) conforme en 15 min 7 s.** T5 **28/28**. Commit local `3889727d404b3be37718f92267050179415f4736`. [Empreintes et archive](./PASSAGES-MAC/3889727d-1/empreintes.txt), [machine](./PASSAGES-MAC/3889727d-1/machine.txt), [mesures CPU](./PASSAGES-MAC/3889727d-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `a7fafeee` et `50c51e66`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

**Décision après les deux refus.** Le troisième passage de l’envoi 6 est conforme. Chacun a son propre commit, son relevé et son archive au [registre](PASSAGES-MAC/REGISTRE.md). Les deux versions refusées n’ont pas été publiées comme code. La correction après le deuxième refus porte uniquement sur `ui/MainEditor.cpp`. Sous 1 080 px, les espaces en amont de PEAK passent de 4 ou 6 à 2 px. Les 204 px de PEAK sont rétablis. EC-25 passe de 3 valeurs extrêmes tronquées sur 15 à 0 sur 15. Ses sept repeints sont identiques au dessin complet. Aucun seuil, contrôle historique ou minimum de police modifié pour corriger les défauts.

- **Barre et contenu.** T5-BAR-01 passe 56 configurations, WS-P13 relève UNDO et REDO à 78 px chacun, WS-P15 passe 96 vérifications. Le message est visible à 960 px. T5-LAY-01 passe avec les deux états effectivement transmis. TRK-MAP retrouve zéro écart sur les 36 pistes et 84 segments historiques et sur les 852 choix TENSOR. Les 12 écarts de géométrie ont disparu. T5-STYLE, INS, KEY, HELP et COST passent. UI04-COV couvre 781/781 identifiants, 46/46 via l’hôte, 40 contextes et 2 084 états. T5-BIND-01 préserve les pixels de référence. Les changements apportés à RP-GEST-01 et à la préparation de LAY sont cités dans les deux diagnostics précédents. Aucun autre ajustement hors § 9.
- **Barrière.** 660 résultats, aucun absent ou doublon. Neuf exceptions documentées et les 19 échecs individuels de la référence Mac, aucun échec ajouté. T1 36/36, T2 21/21, T3 20/20, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 et INV-01 PASS. BL-MEM-01 passe avec deux banques sur deux au plus après 20 APPLY. BL-FLUID-01 passe avec 13,9 ms au plus par opération et des arrêts de 16,7 ms pendant APPLY et 8,6 ms pendant CREATE, limite 50 ms.
- **Comparaison avec E5.** Neuf des 19 lignes sont identiques, dont RP-GEST-01 avec les 80 gestes, 31 familles et le seul écart de l’écran d’enveloppe. Les durées de BL-COST, MX-COST et S-COST varient. UI04-CLIP conserve 646 troncatures, 68 sorties et 36 chevauchements sur 20 484 commandes, aucun écart sur les 1 376 commandes ajoutées. HUD-CTX conserve 693 727 écarts sur 2 101 030 pixels, aucun sur les 49 548 ajoutés. BAR-R1 retrouve les mêmes 60 cellules historiques hors gabarit, sur 261 au lieu de 258 avec les trois témoins d’autonomie en suspension à 960 px. L’espace TENSOR en ajoute 20 sur 87, sans coupe ni chevauchement. Ce défaut de gabarit reste visible dans la ligne globale de BAR-R1.
- **Textes.** B204-APPLY passe de 2 957 à 3 187 occurrences et de 1 458 à 1 688 appliquées. Il reste quatre absences, 17 non appliquées, 46 libellés hors table et zéro arrêt ciblé. M1-APPLY et MICRO-COLON examinent 4 146 littéraux au lieu de 3 927, toujours 171 français, une proposition absente et 21 espaces. RP-TXT-01 garde 983/1 027 bulles historiques, 988/988 de TENSOR et du quatrième onglet, 152/152 communes revisitées, 1 074 textes et le même désaccord sur ui.bar.presets. RP-FIT-01 passe 4 296 variantes. ENG-TEXT garde 26 littéraux français sur 773.
- **CPU.** 0 cas invalide au premier essai, 0 reprise, 0 non concluant. T2-CPU-01 et T3-CPU-01 PASS, signaux identiques, 32 cas, huit remplacements. CPU-NEG-01 PASS avec deux refus valides. 588 séries, 42 décisions et 84 statistiques, 6,685 s ajoutées. T5-RT-01 passe en Release. Le volet RTSan reste à faire sur décision du propriétaire.

### T5-COST-01 et captures de l’envoi 6

Quatre séries de 300 lectures après chauffe. Limites de 8 ms en médiane et de 16 ms au 95e centile. Le pic isolé de 23,146 ms en CV A est conservé. Aucun dessin complet en lecture.

| Cas | Médiane (ms) | 95e centile (ms) | Maximum (ms) | Surface TENSOR maximale (px) | Repos | Masqué | Reconstructions barre / grille |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1440 KEYS | 0,448 | 2,786 | 3,643 | 42057 | 1/30 | 0/30 | 0 / 0 |
| 1440 CV A | 1,189 | 4,331 | 23,146 | 229149 | 1/30 | 0/30 | 0 / 0 |
| 960 KEYS | 0,311 | 1,739 | 4,440 | 31464 | 1/30 | 0/30 | 0 / 0 |
| 960 CV A | 0,917 | 3,287 | 8,671 | 282760 | 1/30 | 0/30 | 0 / 0 |

Captures réelles extraites des archives sans retouche. Le nom porte le commit mesuré. Les captures étroites du premier passage n’ont pas été produites avant l’échec du contrôle.

| Commit mesuré | Vue | Capture 1× | Capture 2× |
|---|---|---|---|
| `3889727d` | Vue de référence, pas 13 | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-V1-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-V1-2x.png) |
| `3889727d` | Courbe A | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-CV-A-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-CV-A-2x.png) |
| `3889727d` | 960 × 640, zoom 150 %, autorisé, haut | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-960-150-autorise-haut-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-960-150-autorise-haut-2x.png) |
| `3889727d` | 960 × 640, zoom 150 %, autorisé, bas | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-960-150-autorise-bas-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-960-150-autorise-bas-2x.png) |
| `3889727d` | 960 × 640, zoom 150 %, suspendu, haut | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-960-150-suspendu-haut-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-960-150-suspendu-haut-2x.png) |
| `3889727d` | 960 × 640, zoom 150 %, suspendu, bas | [PNG 1×](T5-CAPTURES/3889727d-TENSOR-960-150-suspendu-bas-1x.png) | [PNG 2×](T5-CAPTURES/3889727d-TENSOR-960-150-suspendu-bas-2x.png) |
| `1cd37553` | Vue de référence, pas 13 | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-V1-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-V1-2x.png) |
| `1cd37553` | Courbe A | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-CV-A-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-CV-A-2x.png) |
| `1cd37553` | 960 × 640, zoom 150 %, autorisé, haut | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-960-150-autorise-haut-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-960-150-autorise-haut-2x.png) |
| `1cd37553` | 960 × 640, zoom 150 %, autorisé, bas | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-960-150-autorise-bas-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-960-150-autorise-bas-2x.png) |
| `1cd37553` | 960 × 640, zoom 150 %, suspendu, haut | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-960-150-suspendu-haut-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-960-150-suspendu-haut-2x.png) |
| `1cd37553` | 960 × 640, zoom 150 %, suspendu, bas | [PNG 1×](T5-CAPTURES/1cd37553-TENSOR-960-150-suspendu-bas-1x.png) | [PNG 2×](T5-CAPTURES/1cd37553-TENSOR-960-150-suspendu-bas-2x.png) |
| `9c86db48` | Vue de référence, pas 13 | [PNG 1×](T5-CAPTURES/9c86db48-TENSOR-V1-1x.png) | [PNG 2×](T5-CAPTURES/9c86db48-TENSOR-V1-2x.png) |
| `9c86db48` | Courbe A | [PNG 1×](T5-CAPTURES/9c86db48-TENSOR-CV-A-1x.png) | [PNG 2×](T5-CAPTURES/9c86db48-TENSOR-CV-A-2x.png) |

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 7070.250 2175.250 2192.500 2177.542 2123.209 2146.417 2147.291 2148.125 2131.959 2146.667 2145.750 2144.750 2141.209 2151.875 2158.833 2168.042 2575.000 2331.833 2257.625 2271.083 2209.542 2145.375 2158.334 2126.042 2148.000 2128.916 2172.625 2148.750 2161.125 2254.417 2162.167 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5913.667 2035.000 2055.500 2017.041 2028.583 2047.750 2040.417 2048.917 2031.541 2148.042 2028.416 2077.542 2086.458 2062.459 2057.292 2038.334 2070.084 2060.375 2082.708 2095.875 2061.292 2075.208 2074.125 2130.500 2084.584 2101.416 2094.000 2111.667 2098.625 2091.584 2094.375 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 8959.084 2765.958 2846.125 2739.000 2760.042 2785.916 2771.333 2775.916 2753.292 2751.750 2803.958 2766.292 2813.666 2797.625 2795.750 2769.792 2788.375 2791.042 2762.625 2769.708 2766.583 2770.750 2780.166 2840.667 2758.167 2807.542 2785.458 2810.041 2763.625 2759.750 2888.333 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 7895.625 2563.208 2524.417 2592.167 2534.000 2561.875 2608.458 2572.459 2561.167 2615.667 2568.750 2610.458 2630.916 2599.667 2629.584 2612.583 2605.375 2638.041 2615.750 2635.417 2769.375 2680.583 2620.541 2729.041 2597.833 2640.125 2663.500 2642.709 2617.334 2679.458 2651.000 plaques=1
```

## Bilan technique de T5 avant le dernier passage

La version publiée dans `c76bf801` réunit les 28 contrôles T5 sur le Mac. Les 19 échecs historiques de l’interface restent au bilan. La vérification instrumentée sous RTSan reste ouverte. Le verrou en vigueur demeure celui du [§ 10](../V1-DSP-FINAL-LOCK.md) jusqu’à décision du propriétaire. La décision sur le son à l’écoute et sur l’aspect revient au propriétaire.

### Périmètre et preuves

[Plan au commit approuvé](https://github.com/Labtechno/SUBDESTRUCKT/blob/08b4cb7/docs/TENSOR/T5-PLAN.md). Pour chaque envoi conforme, les six empreintes du relevé ont été rapprochées de celles des deux commits publiés. Les trois refus ont chacun leur archive, leur diagnostic et une entrée au [registre](PASSAGES-MAC/REGISTRE.md). Les lignes de refus ne désignent aucune version publiée du produit. Les nombres de fichiers indiquent le cumul par rapport à `1d6adf52`, dans l’ordre `source/`, `plugin/`, `ui/`. La colonne CPU donne les cas invalides au premier essai, les reprises et les non concluants. Le temps ajouté inclut le témoin et le contrôle.

| Envoi | Passage Mac | Verdict | T5 | Publication / relevé | Fichiers | CPU | Ajout (s) |
|---|---|---|---:|---|---:|---:|---:|
| E0 | [83105c6b-1](PASSAGES-MAC/83105c6b-1/resultats.txt) | Conforme | — | `3f3f6c24` / `2a3b6b91` | 0/0/0 | [0 / 0 / 0](PASSAGES-MAC/83105c6b-1/cpu.txt) | 6,580 |
| E1 | [d5a56d43-1](PASSAGES-MAC/d5a56d43-1/resultats.txt) | Conforme | 4/4 | `376b2c72` / `96918eb5` | 4/0/0 | [0 / 0 / 0](PASSAGES-MAC/d5a56d43-1/cpu.txt) | 6,575 |
| E2 | [cbb6f2c5-1](PASSAGES-MAC/cbb6f2c5-1/resultats.txt) | Conforme | 7/7 | `19e12852` / `494ef086` | 4/2/7 | [0 / 0 / 0](PASSAGES-MAC/cbb6f2c5-1/cpu.txt) | 6,592 |
| E3 | [20a3c72e-1](PASSAGES-MAC/20a3c72e-1/resultats.txt) | Conforme | 10/10 | `5a65c995` / `4a0ec0f0` | 4/2/10 | [0 / 0 / 0](PASSAGES-MAC/20a3c72e-1/cpu.txt) | 6,639 |
| E4 | [7906079d-1](PASSAGES-MAC/7906079d-1/resultats.txt) | Refus | 13/14 | Relevé seul | 4/2/12 | [0 / 0 / 0](PASSAGES-MAC/7906079d-1/cpu.txt) | 6,588 |
| E4 | [85a3425d-1](PASSAGES-MAC/85a3425d-1/resultats.txt) | Conforme | 14/14 | `9d4b11ea` / `5db822b2` | 4/2/12 | [0 / 0 / 0](PASSAGES-MAC/85a3425d-1/cpu.txt) | 6,582 |
| E5 | [a933096f-1](PASSAGES-MAC/a933096f-1/resultats.txt) | Conforme | 21/21 | `a7fafeee` / `50c51e66` | 4/2/14 | [0 / 0 / 0](PASSAGES-MAC/a933096f-1/cpu.txt) | 6,591 |
| E6 | [9c86db48-1](PASSAGES-MAC/9c86db48-1/resultats.txt) | Refus | 26/28 | Relevé seul | 4/2/22 | [0 / 0 / 0](PASSAGES-MAC/9c86db48-1/cpu.txt) | 6,571 |
| E6 | [1cd37553-1](PASSAGES-MAC/1cd37553-1/resultats.txt) | Refus | 28/28 | Relevé seul | 4/2/22 | [0 / 0 / 0](PASSAGES-MAC/1cd37553-1/cpu.txt) | 6,722 |
| E6 | [3889727d-1](PASSAGES-MAC/3889727d-1/resultats.txt) | Conforme | 28/28 | `c76bf801` / `edbb8d78` | 4/2/22 | [0 / 0 / 0](PASSAGES-MAC/3889727d-1/cpu.txt) | 6,685 |

De E0 à E6, les 32 cas de T2-CPU-01 et T3-CPU-01 sont valides dès le premier essai à chaque passage. Huit remplacements T3 à part, signaux identiques, témoin CPU-NEG-01 refusé à vide et en charge comme attendu. Les largeurs R et D et les médianes des sept écarts ont été recalculées sur les lignes de chaque relevé. Les 588 séries par passage sont conservées dans les archives brutes du Mac. Aucun échec CPU valide du produit sur ces passages. La barrière brute reste en échec sur les 19 contrôles de référence, en plus des neuf exceptions qu’elle reconnaît. Les écarts propres aux passages refusés sont détaillés sous E4 et E6.

### Historique CPU conservé

[Mesures et protocole](T5-MESURE-CPU.md). Pour les mesures antérieures au changement de méthode, les valeurs indiquent les écarts au 95e centile en points du temps de bloc, sur Cross Metal à vide. Les relances n’effacent aucun premier échec.

| ARCH-G4 | Contrôle | kHz / bloc | Première mesure | Relance |
|---|---|---|---|---|
| 455 | T2-CPU-01 | 96 / 512 | +2,884 FAIL | −0,072 PASS |
| 468 | T2-CPU-01 | 48 / 512 | +1,973 FAIL | Aucune |
| 469 | T3-CPU-01 | 48 / 64 | +1,159 FAIL | Aucune |
| 470 | T3-CPU-01 | 96 / 64 | +1,225 FAIL | Aucune |
| 471 | T2-CPU-01 | 96 / 512 | +1,160 FAIL | Aucune |
| 472 | T3-CPU-01 | 96 / 512 | +1,458581 FAIL | −0,007031 PASS |
| 474 | Nouveau banc, tous cas | Toutes | Essai 1, 13 invalides, 27 reprises, un T2 non concluant, +215,090 s | Essai 4, 13 invalides, 49 reprises, deux T2, trois T3 et un témoin non concluants, +319,804 s |

Les essais 2 et 3 du n° 474 ont été annulés avant exécution. Le premier passage Mac sur le même produit établit la référence locale. Seul le Mac fait foi depuis la décision du 15 décembre au soir.

### Écarts exacts au verrou, par fonction

| Arbre Git | Référence `1d6adf52` | Produit `c76bf801` | Stable depuis |
|---|---|---|---|
| `source/` | `967723e8b89662f1e941f36dead02194f87e5777` | `8fe567ba1baabdb1468279d3da6f38b6c87b1b22` | E1, `376b2c72` |
| `plugin/` | `6be35ffc8743b464fd8d2ada599d8d023eb74e20` | `882f18530cbf3646c35c079de410a76362ed7556` | E2, `19e12852` |

Les quatre fichiers S sont dans `source/engine/`, les deux P dans `plugin/`. Six fichiers, 264 lignes ajoutées et huit retirées. Aucun autre écart dans ces deux arbres. Les noms courts des contrôles renvoient à T5 et aux [résultats du passage E6](PASSAGES-MAC/3889727d-1/resultats.txt).

| Fichier | Fonctions et modifications | Raison | Contrôles |
|---|---|---|---|
| S01 · `TensorBridge.h` (+9) | `Context` détient la trame, les masques de points modifiés et `beginEpoch`. Accès réservé à `Engine`. `publishLive` transfère le direct valide ou invalide la publication. | Garder deux tours par piste sans lire le séquenceur depuis l’écran. | CLOCK, OBS, RT |
| S02 · `TensorBridge.cpp` (+56 −1) | `Context::beginEpoch` périme pistes et masques. `prepare` et `release` invalident la trame. `beginBlock` repère les sauts. `renderBatch` change d’époque après réinitialisation, changement de génération, graine ou mémoire, arrêt sonore ou resynchronisation appliquée. Il relève le transport, le lot, PLAY, NEXT, le pas et Gate. Il sépare LINEAR des visites. Seule une visite courante écrit le point et sa polarité. Un pas égal ou inférieur au précédent ouvre le tour suivant. | Préserver les visites entre deux lectures, même pour un motif d’un pas. Historiques du direct et de l’export séparés. | CLOCK, OBS, RT, R1 |
| S03 · `Telemetry.h` (+153) | `header` et `points` copient les champs et les points masqués de 4 pistes × 2 tours × 64 pas. Mots atomiques sans verrou. `TensorPublication::begin`, `publish` et `invalidate` encadrent l’écriture par une séquence impaire puis paire. `read` exige une séquence stable en deux essais au plus. | Empêcher le mélange de deux lots, sans attente du producteur. | RT, OBS, LIVE |
| S04 · `Engine.cpp` (+5) | `prepare` invalide si l’horloge est abandonnée ou le format refusé. `processChunk` publie seulement en direct autorisé avec horloge. `publishTelemetry` invalide le direct sans horloge ou sans autorisation. Les deux excluent le fournisseur témoin. | Donner la lecture effective même sans front de note et isoler l’export. | CLOCK, RT, R1, LIVE |
| P01 · `PluginProcessor.h` (+7) | `TensorEdit::revision` et `projection` exposent la révision et la copie détenue en lecture seule. Quatre surcharges reçoivent l’édition de départ. | Conserver les données de départ du geste et du diagnostic sans référence à l’état vivant. | TX, MICRO, DIAG |
| P02 · `PluginProcessor.cpp` (+34 −7) | `setTensorParameter`, `setTensorSeed` et `setTensorComposition` délèguent par `beginTensorEdit` ou partent de la capture. `copyTensor(edit)` vérifie instance, révision, cible et état de publication, historique et restauration sous le verrou de contrôle. Copie de la mémoire figée sans annulation ajoutée. `applyTensorChange` vérifie aussi la cible et les deux mots de graine. Les rappels voient les bases étrangères actualisées sans réécriture. `finishTensorChange` et les notifications hors verrou sont conservés. | Écarter une édition périmée après restauration, préserver l’automatisation et le fil commun des annulations. | TX, BIND, MICRO, UNDO, ISOL, COPY |

<details>
<summary>Diff intégral de source/ et plugin/ entre 1d6adf52 et c76bf801, sans lignes de contexte</summary>

```diff
diff --git a/plugin/PluginProcessor.cpp b/plugin/PluginProcessor.cpp
index 1c62a997..44f11cc9 100644
--- a/plugin/PluginProcessor.cpp
+++ b/plugin/PluginProcessor.cpp
@@ -613,0 +614,4 @@ bool SubdestrucktProcessor::setTensorParameter(ParamId id, float value) {
+  return setTensorParameter(beginTensorEdit(), id, value);
+}
+
+bool SubdestrucktProcessor::setTensorParameter(const TensorEdit& edit, ParamId id, float value) {
@@ -615 +618,0 @@ bool SubdestrucktProcessor::setTensorParameter(ParamId id, float value) {
-  const auto edit = beginTensorEdit();
@@ -622 +625,4 @@ bool SubdestrucktProcessor::setTensorSeed(std::uint32_t seed) {
-  const auto edit = beginTensorEdit();
+  return setTensorSeed(beginTensorEdit(), seed);
+}
+
+bool SubdestrucktProcessor::setTensorSeed(const TensorEdit& edit, std::uint32_t seed) {
@@ -635 +641,4 @@ bool SubdestrucktProcessor::setTensorComposition(const TensorCompositionOptions&
-  const auto edit = beginTensorEdit();
+  return setTensorComposition(beginTensorEdit(), options);
+}
+
+bool SubdestrucktProcessor::setTensorComposition(const TensorEdit& edit, const TensorCompositionOptions& options) {
@@ -665,0 +675,7 @@ TensorResult SubdestrucktProcessor::copyTensor() {
+TensorResult SubdestrucktProcessor::copyTensor(const TensorEdit& edit) {
+  std::lock_guard<std::mutex> lock(controlMutex_);
+  if (publishingTensor_ || applyingHistory_ || restoringFromHost_ || edit.owner_ != this ||
+      edit.revision_ != engine_.tensorRevision() || !validTensorMemory(edit.target_)) return {};
+  return copyTensorMemory(edit.before_.tensor, edit.target_, tensorClipboard_);
+}
+
@@ -693,0 +710 @@ bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const P
+  auto publication = after.params;
@@ -700 +717 @@ bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const P
-    if (edit && (edit->owner_ != this || edit->revision_ != engine_.tensorRevision() ||
+    if (edit && (edit->owner_ != this || !validTensorMemory(edit->target_) || edit->revision_ != engine_.tensorRevision() ||
@@ -701,0 +719,3 @@ bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const P
+    // La graine est une seule cible, y compris quand le geste ne modifie
+    // qu'un mot. Une écriture hôte sur l'autre mot périme aussi la capture.
+    const bool seedEdit = edit && tensorSeed(before.params) != tensorSeed(after.params);
@@ -705,2 +725,9 @@ bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const P
-      if (!std::isfinite(value) || sanitize(id, value) != value ||
-          (before.params[id] != value && bridge_.base(i) != before.params[id])) return false;
+      const bool seedWord = id == ParamId::TensorMasterSeedHi || id == ParamId::TensorMasterSeedLo;
+      if (!std::isfinite(value) || sanitize(id, value) != value) return false;
+      if (before.params[id] != value || (seedEdit && seedWord)) {
+        if (bridge_.base(i) != before.params[id]) return false;
+      } else if (edit) {
+        // Le rappel synchrone qui relit snapshotState voit aussi l'automation
+        // étrangère survenue pendant le geste. Aucune réécriture de cette base.
+        publication[id] = bridge_.base(i);
+      }
@@ -711 +738 @@ bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const P
-    publishingTensor_ = &after.params;
+    publishingTensor_ = &publication;
diff --git a/plugin/PluginProcessor.h b/plugin/PluginProcessor.h
index 063663b2..4323112b 100644
--- a/plugin/PluginProcessor.h
+++ b/plugin/PluginProcessor.h
@@ -160,0 +161,3 @@ class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
+    std::uint64_t revision() const noexcept { return revision_; }
+    // Vue de la copie détenue par cette édition, sans accès à l'état vivant.
+    const PluginState& projection() const noexcept { return before_; }
@@ -176,0 +180 @@ class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
+  bool setTensorParameter(const TensorEdit& edit, ParamId id, float value);
@@ -177,0 +182 @@ class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
+  bool setTensorSeed(const TensorEdit& edit, std::uint32_t seed);
@@ -179,0 +185 @@ class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
+  bool setTensorComposition(const TensorEdit& edit, const TensorCompositionOptions& options);
@@ -182,0 +189 @@ class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
+  TensorResult copyTensor(const TensorEdit& edit);
diff --git a/source/engine/Engine.cpp b/source/engine/Engine.cpp
index d77f2425..ed1342b6 100644
--- a/source/engine/Engine.cpp
+++ b/source/engine/Engine.cpp
@@ -180,0 +181 @@ bool Engine::prepare(double hostRate, int maxBlockHost, Quality q, bool preserve
+  if (!keepClock || !setup_.supported) telemetry_.tensor.invalidate();
@@ -822,0 +824,2 @@ void Engine::processChunk(float* outL, float* outR, int n, const MidiEvent* even
+  if (!transport_.offline && !tensorInput_ && tensorClocked_ && auth_.authorized())
+    tensor_->publishLive(telemetry_.tensor);
@@ -2071,0 +2075,2 @@ void Engine::publishTelemetry() noexcept {
+  if (!transport_.offline && !tensorInput_ && (!tensorClocked_ || !auth_.authorized()))
+    t.tensor.invalidate();
diff --git a/source/engine/Telemetry.h b/source/engine/Telemetry.h
index 7034a38a..4da4407a 100644
--- a/source/engine/Telemetry.h
+++ b/source/engine/Telemetry.h
@@ -11,0 +12 @@
+#include "../tensor/Sequencer.h"
@@ -26,0 +28,151 @@ struct ScopeRing {
+// TENSOR. Même disposition logique pour la copie privée et les mots partagés.
+// Les observations continues et les échantillons des visites sont distincts.
+namespace tensor_frame {
+template<class T> using Plain = T;
+template<class T>
+struct Word {
+  static_assert(std::atomic<T>::is_always_lock_free, "mot de télémétrie non RT");
+  std::atomic<T> value;
+  explicit Word(T v) noexcept : value(v) {}
+  void operator=(T v) noexcept { value.store(v, std::memory_order_relaxed); }
+  operator T() const noexcept { return value.load(std::memory_order_relaxed); }
+};
+
+template<template<class> class Field>
+struct Point {
+  Field<std::uint64_t> epoch{0}, turn{0};
+  Field<double> generated{0};
+  Field<bool> bipolar{false};
+};
+
+template<template<class> class Field>
+struct Track {
+  Field<bool> valid{false};
+  Field<int> step{-1}, memory{-1};
+  Field<std::uint64_t> event{0}, turn{1};
+  Field<double> original{0}, generated{0};
+  Point<Field> points[2][tensor::stepCount];
+};
+
+template<template<class> class Field>
+struct Frame {
+  Field<bool> valid{false}, known{false}, authorized{false}, hostPlaying{false};
+  Field<bool> localRun{false}, running{false}, sounding{false};
+  Field<int> play{-1}, next{-1}, step{-1};
+  Field<std::uint64_t> generation{0}, batch{0}, epoch{0};
+  Field<unsigned> bipolar{0};
+  Field<double> gate{0};
+  Field<tensor::ResyncState> resync{tensor::ResyncState::Idle};
+  Track<Field> tracks[tensor::curveCount];
+};
+
+template<class Dest, class Source>
+void header(Dest& d, const Source& s) noexcept {
+  d.valid = s.valid;
+  d.known = s.known;
+  d.authorized = s.authorized;
+  d.hostPlaying = s.hostPlaying;
+  d.localRun = s.localRun;
+  d.running = s.running;
+  d.sounding = s.sounding;
+  d.play = s.play;
+  d.next = s.next;
+  d.step = s.step;
+  d.generation = s.generation;
+  d.batch = s.batch;
+  d.epoch = s.epoch;
+  d.bipolar = s.bipolar;
+  d.gate = s.gate;
+  d.resync = s.resync;
+  for (int i = 0; i < tensor::curveCount; ++i) {
+    auto& a = d.tracks[i];
+    const auto& b = s.tracks[i];
+    a.valid = b.valid;
+    a.step = b.step;
+    a.memory = b.memory;
+    a.event = b.event;
+    a.turn = b.turn;
+    a.original = b.original;
+    a.generated = b.generated;
+  }
+}
+
+template<class Dest, class Source>
+void points(Dest& dest, const Source& src, std::uint64_t mask) noexcept {
+  static_assert(tensor::stepCount == 64);
+  while (mask) {
+#if defined(__clang__) || defined(__GNUC__)
+    const auto step = __builtin_ctzll(mask);
+#else
+    int step = 0;
+    while (!(mask & (std::uint64_t{1} << step))) ++step;
+#endif
+    mask &= mask - 1;
+    auto& d = dest[step];
+    const auto& s = src[step];
+    d.epoch = s.epoch;
+    d.turn = s.turn;
+    d.generated = s.generated;
+    d.bipolar = s.bipolar;
+  }
+}
+}  // namespace tensor_frame
+
+using TensorFrame = tensor_frame::Frame<tensor_frame::Plain>;
+using TensorTrack = tensor_frame::Track<tensor_frame::Plain>;
+using TensorPoint = tensor_frame::Point<tensor_frame::Plain>;
+using TensorDirty = std::array<std::array<std::uint64_t, 2>, tensor::curveCount>;
+
+class TensorPublication {
+ public:
+  // Producteur unique. La rupture d'époque suffit pour invalider les anciens points.
+  void publish(const TensorFrame& frame, TensorDirty& dirty) noexcept {
+    const auto next = begin();
+    tensor_frame::header(shared, frame);
+    for (int i = 0; i < tensor::curveCount; ++i) {
+      for (int j = 0; j < 2; ++j) {
+        auto& mask = dirty[i][j];
+        tensor_frame::points(shared.tracks[i].points[j], frame.tracks[i].points[j], mask);
+        mask = 0;
+      }
+    }
+    sequence.store(next, std::memory_order_release);
+  }
+
+  void invalidate() noexcept {
+    if (!shared.valid) return;
+    const auto next = begin();
+    shared.valid = false;
+    sequence.store(next, std::memory_order_release);
+  }
+
+  // Hors audio, destination de travail. Ne la retenir que sur succès. Hors du
+  // masque, les points ne sont pas lus. Un point exige l'époque et le tour voulus.
+  bool read(TensorFrame& out, std::uint64_t steps = ~std::uint64_t{0}) const noexcept {
+    for (int attempt = 0; attempt < 2; ++attempt) {
+      const auto before = sequence.load(std::memory_order_acquire);
+      if (before & 1) continue;
+      tensor_frame::header(out, shared);
+      for (int i = 0; i < tensor::curveCount; ++i)
+        for (int j = 0; j < 2; ++j)
+          tensor_frame::points(out.tracks[i].points[j], shared.tracks[i].points[j], steps);
+      std::atomic_thread_fence(std::memory_order_acquire);
+      if (sequence.load(std::memory_order_relaxed) == before) return true;
+    }
+    return false;
+  }
+
+ private:
+  friend struct TensorPublicationProbe;
+  std::atomic<std::uint64_t> sequence{0};
+  tensor_frame::Frame<tensor_frame::Word> shared;
+  std::uint64_t begin() noexcept {
+    const auto previous = sequence.load(std::memory_order_relaxed);
+    sequence.store(previous + 1, std::memory_order_relaxed);
+    // Toute charge qui voit déjà un nouveau mot relie cette barrière à celle
+    // du lecteur. Sa vérification finale ne peut alors revoir l'ancien numéro.
+    std::atomic_thread_fence(std::memory_order_release);
+    return previous + 2;
+  }
+};
+
@@ -27,0 +180 @@ struct Telemetry {
+  TensorPublication tensor;
diff --git a/source/engine/TensorBridge.cpp b/source/engine/TensorBridge.cpp
index 1f27d55a..1033430c 100644
--- a/source/engine/TensorBridge.cpp
+++ b/source/engine/TensorBridge.cpp
@@ -30,0 +31,10 @@ bool usableTempo(double bpm, double rate) noexcept {
+void TensorBridge::Context::beginEpoch() noexcept {
+  ++frame.epoch;
+  dirty = {};
+  for (auto& track : frame.tracks) {
+    track.valid = false;
+    track.step = track.memory = -1;
+    track.turn = 1;
+  }
+}
+
@@ -31,0 +42,2 @@ void TensorBridge::Context::prepare(const tensor::Sequencer& model) noexcept {
+  frame.valid = false;
+  beginEpoch();
@@ -165,0 +178,2 @@ void TensorBridge::beginBlock(const TransportInfo& host, bool authorized) noexce
+  // Le passage en export ne coupe pas le reliquat de lecture directe.
+  if (moved) c.beginEpoch();
@@ -190,0 +205,2 @@ void TensorBridge::renderBatch() noexcept {
+  const auto seed = c.seq.random().seed();
+  const auto memory = c.seq.playPattern;
@@ -214,0 +231 @@ void TensorBridge::renderBatch() noexcept {
+  const bool pending = c.seq.resyncState == tensor::ResyncState::Pending;
@@ -215,0 +233,5 @@ void TensorBridge::renderBatch() noexcept {
+  auto& f = c.frame;
+  if (reset || c.generation != f.generation || c.seq.random().seed() != seed ||
+      c.seq.playPattern != memory || (f.valid && f.sounding && !c.seq.sounding()) ||
+      (pending && c.seq.resyncState == tensor::ResyncState::Applied))
+    c.beginEpoch();
@@ -218,0 +241,14 @@ void TensorBridge::renderBatch() noexcept {
+  f.valid = true;
+  f.known = c.clock.known;
+  f.authorized = c.authorized;
+  f.hostPlaying = c.last.playing;
+  f.localRun = c.seq.localRun;
+  f.running = c.seq.running;
+  f.sounding = c.seq.sounding();
+  f.play = c.seq.playPattern;
+  f.next = c.seq.pendingMemory();
+  f.step = c.seq.step;
+  f.generation = c.generation;
+  f.batch = c.batches;
+  f.gate = c.output.gate;
+  f.resync = c.seq.resyncState;
@@ -221 +257,9 @@ void TensorBridge::renderBatch() noexcept {
-    if (c.seq.curveObservation(i).event == visits[i]) continue;
+    const auto& obs = c.seq.curveObservation(i);
+    auto& track = f.tracks[i];
+    track.event = obs.event;
+    track.original = obs.original;
+    track.generated = obs.generated;
+    const bool visited = obs.event != visits[i];
+    const bool current = f.sounding && obs.memory == f.play && obs.step >= 0;
+    track.valid = current && (visited || track.valid);
+    if (!visited) continue;
@@ -224,0 +269,8 @@ void TensorBridge::renderBatch() noexcept {
+    if (!current) continue;
+    // Un retour au même indice compte aussi pour un motif de longueur un.
+    if (obs.step <= track.step) ++track.turn;
+    track.step = obs.step;
+    track.memory = obs.memory;
+    const auto slot = track.turn & 1;
+    track.points[slot][obs.step] = {f.epoch, track.turn, obs.generated, (c.bipolar & bit) != 0};
+    c.dirty[i][slot] |= std::uint64_t{1} << obs.step;
@@ -225,0 +278 @@ void TensorBridge::renderBatch() noexcept {
+  f.bipolar = c.bipolar;
@@ -266,0 +320,2 @@ void TensorBridge::release() noexcept {
+  c.frame.valid = false;
+  c.beginEpoch();
diff --git a/source/engine/TensorBridge.h b/source/engine/TensorBridge.h
index ac985b5d..1da0b8a2 100644
--- a/source/engine/TensorBridge.h
+++ b/source/engine/TensorBridge.h
@@ -7,0 +8 @@
+#include "Telemetry.h"
@@ -70,0 +72 @@ class TensorBridge {
+  friend class Engine;
@@ -101,0 +104,3 @@ class TensorBridge {
+    TensorFrame frame;
+    TensorDirty dirty{};
+    void beginEpoch() noexcept;
@@ -114,0 +120,4 @@ class TensorBridge {
+  void publishLive(TensorPublication& dest) noexcept {
+    if (live_.frame.valid) dest.publish(live_.frame, live_.dirty);
+    else dest.invalidate();
+  }
```

</details>

### Résultats cumulés du produit publié en E6

| Depuis | Identifiant | Mac | Portée |
|---|---|---|---|
| E1 | T5-R1-01 | PASS | référence 755d9a5, 7 presets T2/T3 identiques, 84 paires stéréo + 84 à pont vide forcé, latences et bits identiques, altération d'un bit détectée |
| E1 | T5-CLOCK-01 | PASS | transport, horloge et lecture |
| E1 | T5-OBS-01 | PASS | observations et historique des quatre pistes |
| E1 | T5-RT-01 | PASS | publication, export, Panic et suspension en Release, RTSan à faire |
| E2 | T5-TX-01 | PASS | captures, restauration et notifications |
| E2 | T5-BIND-01 | PASS | 46 liaisons et alias, commandes historiques au pixel près |
| E2 | T5-MICRO-01 | PASS | 17 Micro et graine à deux mots |
| E3 | T5-MEM-01 | PASS | 16 mémoires, demande, attente, lecture et édition |
| E3 | T5-COPY-01 | PASS | copie et collage sur mémoires figées |
| E3 | T5-LIVE-01 | PASS | lecture réelle, transport, Gate et péremption |
| E4 | T5-PAGE-01 | PASS | longueur, pages et suivi de lecture |
| E4 | T5-STROKE-01 | PASS | tracés, interpolation, captures et abandon |
| E4 | T5-GATE-01 | PASS | articulations, liaisons et politique |
| E4 | T5-CV-01 | PASS | quatre courbes, deux tours, polarités, modes et sélection |
| E5 | T5-PITCH-01 | PASS | gammes, mutation et graine |
| E5 | T5-DRIFT-01 | PASS | réglages et sorties des quatre courbes |
| E5 | T5-SCOPE-01 | PASS | portées et réglages de composition |
| E5 | T5-COMPOSE-01 | PASS | versions, tirages et refus |
| E5 | T5-DIAG-01 | PASS | journal local et fermeture du dialogue |
| E5 | T5-UNDO-01 | PASS | historique commun et abandon des gestes |
| E5 | T5-ISOL-01 | PASS | isolation du son, des instances et des projets |
| E6 | T5-BAR-01 | PASS | navigation, états et limites de la barre commune |
| E6 | T5-LAY-01 | PASS | géométrie T4 et accès aux deux pages |
| E6 | T5-STYLE-01 | PASS | composants peints, polices, couleurs et géométrie |
| E6 | T5-INS-01 | PASS | alias, historique et Pattern effectif |
| E6 | T5-KEY-01 | PASS | gestes JUCE, ordre du focus et fermetures |
| E6 | T5-HELP-01 | PASS | aides approuvées, substitutions et indépendance |
| E6 | T5-COST-01 | PASS | rafraîchissement et dessin, 4 séries de 300 ticks |

- **Son.** T5-R1-01 reprend sept presets identiques à ceux de T2/T3. À TENSOR par défaut, 84 paires ordinaires et 84 à pont vide forcé sont identiques à `755d9a5`, bits et latence compris. Le témoin à un bit altéré est détecté. LOCK-ST-01 relit au bit près 1 406 paramètres des projets et presets v4, les 156 ajouts aux valeurs par défaut. LOCK-ST-02 rejette une liaison OFF illégale en v6 sans modifier l’état. LOCK-OFF-01 distingue ON du rendu sans liaison et retrouve celui-ci à l’identique sur OFF dans les quatre cas.
- **Temps réel.** G-18 et G-18w relèvent zéro allocation ou libération, avec les deux tailles de registre et huit cas de notes TENSOR réussis sur huit pour le processeur. T5-RT-01 éprouve la lecture différée et concurrente, la suspension, Panic et l’export dans le banc Release. Le résultat ne couvre ni l’exécution instrumentée de T5-RT-01 ni G-18rt et G-18rt-neg dans ce passage Mac. Le contrôle sous RTSan, témoin négatif compris, reste à traiter avant clôture sur décision du propriétaire.
- **Interface.** UI04-INV, UI04-COV, UI04-BIND et AX-01 retrouvent les 781 identifiants dont 46 via l’hôte, sans écriture annexe ni modification des 84 commandes OFF. Le contrôle des composants partagés compare 5 880 dessins et 79 380 000 pixels. TEL-INV recense 91 lectures dans 13 fichiers, les 89 lectures initiales intactes et aucune lecture orpheline. L’onglet expose les 16 mémoires et les deux pages de 32 pas, sans interrupteur général ni choix de mémoire supplémentaire. DIAG EXPORT reste local, sur choix du fichier, sans notes ni données personnelles.
- **Périmètre.** Les 17 fichiers de T1, `source/core/`, `source/dsp/`, `Engine.h` et les formats sont conservés. Le relevé par envoi documente les changements de dénominateurs. Les [adaptations déclarées](../REMISE-EN-ORDRE-CI.md) préservent les critères. Aucun retrait, aucun changement de `tests/known_failures.txt`, aucun seuil assoupli. Aucun verdict d’écoute ou de recette dans Reason.

La reprise a utilisé une copie Git indépendante sur le même Mac après le blocage de la lecture de Documents. La publication par le connecteur GitHub recrée les métadonnées des commits. Les arbres Git du code et du relevé ont été vérifiés à l’identique. ARCH-G4 n° 487 et R2-B2 n° 222 ont été déclenchés sur `edbb8d78`. Le verdict attendu pour la poursuite est celui du Mac.

## Envoi 7 · 16 décembre 2026

**Passage Mac [26bdeda1-1](./PASSAGES-MAC/26bdeda1-1/resultats.txt) conforme en 14 min 57 s.** T5 **28/28**. Commit local `26bdeda1b16de2c58c62a925fb602f2d4e8a3a28`. [Empreintes et archive](./PASSAGES-MAC/26bdeda1-1/empreintes.txt), [machine](./PASSAGES-MAC/26bdeda1-1/machine.txt), [mesures CPU](./PASSAGES-MAC/26bdeda1-1/cpu.txt). Les arbres de l’envoi précédent correspondent aux publications `c76bf801` et `edbb8d78`. Le préfixe du dossier personnel est abrégé en `~` pour RP-LANG-01 dans la copie publique. Archive vérifiée, barrière intégrale.

**Envoi documentaire seul.** Les six empreintes de `26bdeda1` et celles de `3889727d` et de la publication `c76bf801` sont identiques. Le diff intégral ci-dessus a été vérifié sur les deux commits publics. Le [registre](PASSAGES-MAC/REGISTRE.md) conserve les onze passages effectués de E0 à E7, dont les trois refus. Aucun passage du même commit n’a été relancé.

| Contrôles | Résultat du passage final |
|---|---|
| T5 | 28/28, mêmes résultats et libellés qu’en E6. Le volet instrumenté reste en attente. |
| T1, T2, T3 | 36/36 dont TENSOR-COPY-01, 21/21, 20/20. Les 17 empreintes du moteur T1 sont intactes. |
| R1 et verrou | T5-R1-01, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, G-18 et G-18w PASS. Bit altéré détecté. |
| Inventaire | 660 résultats, aucun absent ou doublon. Neuf exceptions documentées et les 19 échecs individuels de la référence Mac. |
| Comparaison E6 → E7 | Sur les 19 lignes, 16 identiques et trois variations de durées seulement, MX-COST-01, BL-COST-01 et S-COST-01. Mêmes motifs et dénominateurs. RP-GEST-01 reste à un écart sur 80 gestes de 31 familles. |
| Barre et TENSOR | UNDO et REDO 78 px, PEAK 204 px et zéro troncature sur 15, 56 configurations de barre. Zéro écart de géométrie sur 48 contextes TENSOR. Les 12 PNG de l’archive ont les mêmes SHA-256 que ceux d’E6, y compris les captures à 960 px. |
| BL-MEM-01 | PASS, deux banques conservées après 20 APPLY pour deux au plus. Le résultat GitHub du n° 484 avec trois banques reste signalé à titre informatif. |
| BL-FLUID-01 | PASS, opération la plus lente 13,9 ms. Arrêts de 7,7 ms pendant APPLY et 8,5 ms pendant CREATE, limite 50 ms. |

### Mesures finales

T2-CPU-01 et T3-CPU-01 PASS. 32 cas valides et huit remplacements, 114 688 prises T3 vérifiées, signaux identiques. **0 cas invalide au premier essai, 0 reprise, 0 non concluant, 6,649 s ajoutées.** Recalcul des largeurs et médianes sur les 84 lignes statistiques des 42 décisions. Aucun dépassement du produit. Le tableau donne les plus grands écarts appariés observés par limite, en points de temps de bloc.

| Situation | Médiane | Limite | 95e centile | Limite |
|---|---:|---:|---:|---:|
| À vide | +0,024975 | +0,5 | +0,020325 | +1 |
| En charge | +0,162450 | +2 | +0,187350 | +5 |
| Témoin ralenti à vide | +7,493775 | +0,5 | +7,334400 | +1 |
| Témoin ralenti en charge | +7,493775 | +2 | +7,375050 | +5 |

CPU-NEG-01 PASS. Les deux cas ralentis sont valides et refusés. À vide, les maxima du produit viennent de T2 Init à 96 kHz, blocs de 64 pour la médiane et de 512 pour le 95e centile. En charge, ils viennent de T3 Cross Metal à 96 kHz par blocs de 64.

T5-COST-01 PASS. Recalcul des quatre séries sur les 300 mesures actives de chacune. Les limites portent sur la médiane (8 ms) et le 95e centile (16 ms). Le maximum de 23,263 ms à 1 440 en CV A figure dans le relevé.

| Cas | Médiane (ms) | 95e centile (ms) | Maximum (ms) | Surface TENSOR maximale (px) | Repos | Masqué | Reconstructions barre / grille |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1440 KEYS | 0,583 | 3,108 | 3,866 | 42057 | 1/30 | 0/30 | 0 / 0 |
| 1440 CV A | 1,547 | 4,648 | 23,263 | 229149 | 1/30 | 0/30 | 0 / 0 |
| 960 KEYS | 0,379 | 2,012 | 4,693 | 31464 | 1/30 | 0/30 | 0 / 0 |
| 960 CV A | 1,648 | 4,771 | 10,517 | 282760 | 1/30 | 0/30 | 0 / 0 |

Durées brutes de dessin intégral de la grille, en µs, extraites de `out/t5/t5_ui.log`. Chaque série contient le premier dessin à froid puis 30 dessins. Une seule construction du fond par série. Relevé indicatif, sans verdict de coût.

```text
DESSIN grille 1024 KEYS echelle 1.0 us 7020.542 2168.500 2172.792 2156.125 2108.917 2125.500 2137.625 2138.875 2109.750 2116.333 2163.333 2132.916 2127.208 2150.834 2141.958 2112.167 2105.916 2146.042 2126.916 2121.000 2159.459 2138.791 2111.084 2147.416 2142.542 2148.708 2135.750 2193.125 2118.667 2144.792 2165.916 plaques=1
DESSIN grille 1024 CV-A echelle 1.0 us 5780.625 2012.917 1997.125 1982.666 2010.708 1996.709 1977.167 2026.041 1988.250 2011.584 2007.542 2017.542 2012.667 1996.791 2058.084 2117.291 2010.584 2022.084 2000.334 1980.208 1984.416 1987.417 2011.334 2025.375 2004.292 2028.750 2046.959 2044.125 2058.833 2088.542 2023.125 plaques=1
DESSIN grille 614 KEYS echelle 1.5 us 9164.083 2870.541 2827.834 2774.792 2778.667 2820.542 2818.084 2810.667 2785.583 2790.291 2823.166 2802.666 2796.375 2803.583 2831.000 2824.000 2782.708 2832.417 2805.417 2828.458 2795.542 2784.833 2812.583 2939.000 2983.583 2771.875 2754.625 2758.375 2721.583 2792.292 2783.875 plaques=1
DESSIN grille 614 CV-A echelle 1.5 us 8031.291 2581.000 2602.250 2551.666 2576.792 2613.083 2614.167 2590.958 2594.250 2606.542 2630.792 2641.042 2605.375 2617.917 2638.000 2592.667 2631.125 2672.791 2656.584 2683.292 2634.709 2664.167 2662.584 2655.875 2640.458 2681.917 2670.458 2678.542 2645.708 2743.125 2685.709 plaques=1
```

### Projet d’amendement du verrou · § 11 proposé, à valider

**Aucun changement du verrou à ce stade.** La référence reste `1d6adf52`. Proposition à soumettre au propriétaire après relecture de Claude et traitement de la vérification sous RTSan.

| Élément | Proposition pour T5 |
|---|---|
| Référence du moteur | Arbre `source/` du commit publié [c76bf801](https://github.com/Labtechno/SUBDESTRUCKT/commit/c76bf801a9046b4a28a27444a31414039852d0a4), empreinte `8fe567ba1baabdb1468279d3da6f38b6c87b1b22`. § 10 complété uniquement par S01 à S04 du plan `08b4cb7`. Les données de lecture alimentent l’affichage sans modifier le calcul sonore. |
| Processeur associé | Arbre `plugin/` du même commit, empreinte `882f18530cbf3646c35c079de410a76362ed7556`. P01 et P02 seulement, pour les gestes différés, la projection et la copie. |
| Invariants | Moteur T1 figé, DSP et cœur inchangés. 735 paramètres sonores dans le même ordre et 46 réglages de projet avec préfixe TENSOR, sept automatisables et 39 enregistrés avec le projet. Toujours 37 sources de modulation, aucune destination ni famille TENSOR. Protection des liaisons Source et Via lors de RANDOM sonore. |
| États | Lecture v1 à v9. Projet en v9 lorsque TENSOR diffère du défaut, sinon v8, v7 ou v6 suivant le § 9. Presets sonores en v6 à v8. Historique commun. |
| Compilation | Conserver `source/tensor/Sequencer.cpp` et `source/core/TensorComposition.cpp` sans contraction des multiplications-additions ni calcul rapide. |
| Preuve sur le Mac | Passages conformes [3889727d-1](PASSAGES-MAC/3889727d-1/empreintes.txt) et [26bdeda1-1](PASSAGES-MAC/26bdeda1-1/empreintes.txt). T5-R1-01 à TENSOR par défaut identique à `755d9a5`, 84 paires et 84 à pont vide forcé, T1, T2, T3 et trois LOCK complets. |

**Réserves maintenues.** Conserver les réserves des § 2, 3, 9 et 10, dont le premier échec de T2-CPU-01 au n° 455, et les occurrences CPU consignées plus haut. La barrière brute conserve les 19 échecs historiques. Les deux refus de disposition et le refus du témoin de courbe sont archivés. Le volet RTSan de T5-RT-01 n’a pas été exécuté. Il reste à organiser avec son témoin négatif sur décision du propriétaire avant clôture. La recette R7 dans Reason, les entrées CV et l’écoute relèvent de T6 et exigent une autorisation distincte.

**Suite proposée.** Claude vérifie les relevés et propose au propriétaire un passage indépendant avec le lanceur Mac. Si le propriétaire valide ultérieurement l’amendement, la comparaison de référence proposée devient `git diff c76bf801 -- source/` vide hors changements autorisés. Toute modification ultérieure du moteur ou du processeur reste soumise à autorisation préalable et au rapport requis. Les documents du verrou et AGENTS.md sont inchangés par ces deux envois.

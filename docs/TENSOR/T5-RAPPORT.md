# TENSOR T5 · Rapport des passages Mac

Branche `feature/arch-g4-full-development`. [Règle de 23 h 05](CONSIGNE-CODEX-T5.md) et [registre](PASSAGES-MAC/REGISTRE.md). Le verdict du Mac conditionne la suite. Chaque relevé identifie le commit local mesuré, son arbre et les six empreintes Git requises. Le fichier `out/commit.txt` de l’archive permet de retrouver son identifiant avec `git hash-object -t commit` si la publication GitHub recrée le commit avec d’autres métadonnées.

## Envoi 0 · 15 décembre 2026

**Passage Mac [83105c6b-1](PASSAGES-MAC/83105c6b-1/resultats.txt) conforme en 12 min 13 s.** Export du commit local `83105c6b1735b7cfcacdef427c3369bdf32fd99c`. Les [six empreintes](PASSAGES-MAC/83105c6b-1/empreintes.txt) sont celles de `beead34`. Le produit correspond au verrou `1d6adf52`. Le [Mac M4 Max](PASSAGES-MAC/83105c6b-1/machine.txt) constitue la référence des envois suivants.

- Barrière brute en refus. Les 19 échecs d’interface du n° 474 subsistent. Libellés et dénominateurs identiques, seules les durées de MX-COST-01, BL-COST-01 et S-COST-01 changent. Les neuf exceptions documentées restent présentes. Aucun écart propre au Mac, doublon ou résultat absent. INV-01 et BL-FLUID-01 passent.
- T1 36/36, T2 21/21, T3 20/20. Les deux R1, G-18w, LOCK-ST-01, LOCK-ST-02 et LOCK-OFF-01 passent. Aucun changement de test, workflow ou option de compilation. RTSan, manuel, installation et Reason hors du passage Mac.
- [Mesures CPU](PASSAGES-MAC/83105c6b-1/cpu.txt). Aucun cas invalide au premier essai, aucune reprise, aucun cas non concluant. T2-CPU-01 et T3-CPU-01 passent sur 32 cas, huit remplacements et 114 688 prises. CPU-NEG-01 passe. Les deux refus valides donnent +7,503075 et +7,381200 points à vide, +7,493775 et +7,371900 en charge, médiane puis 95e centile. Durée ajoutée 6,580 s.

**Historique conservé.** [ARCH-G4 n° 474](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49623785962) sur `beead34`. Tentative 1, 13 cas invalides au premier essai, 27 reprises, un cas T2 non concluant, témoin réussi, 215,090 s ajoutées. Tentatives 2 et 3 annulées avant exécution. Tentative 4, 13 cas invalides, 49 reprises, six non concluants dont deux T2, trois T3 et un témoin, 319,804 s ajoutées. Aucune mesure valide du produit au-delà des limites. Aucun témoin ralenti accepté à tort. Les deux refus sont conservés.

Le [n° 472](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49604642985) sur `95d88ca` utilisait encore l’ancien banc. À 96 kHz/512, Cross Metal à vide, T3-CPU-01 a donné +1,458581 point au 95e centile puis −0,007031 à la relance. Les dépassements initiaux n° 455 et 468–471 sont détaillés dans la [note de méthode](T5-MESURE-CPU.md).

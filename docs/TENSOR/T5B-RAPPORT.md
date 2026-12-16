# TENSOR · T5b · Rapport de réalisation

**16 décembre 2026 · Branche `feature/arch-g4-full-development`**. [Feu vert et conditions de 11 h](CONSIGNE-CODEX-T5B.md) · [Plan approuvé à 6a28fb1](https://github.com/Labtechno/SUBDESTRUCKT/blob/6a28fb1992bc98bf5ad4e861eac092b4263a9c99/docs/TENSOR/T5B-PLAN.md) · [Décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Registre du Mac](PASSAGES-MAC/REGISTRE.md).

Référence du [verrou § 11](../V1-DSP-FINAL-LOCK.md) conservée, `c76bf801a9046b4a28a27444a31414039852d0a4`. L’essai Reason, l’installation et la décision sur une nouvelle référence sont hors de ce lot.

## Envoi 1 · Référence à 781 paramètres

**Commit mesuré** `2f701b81972dccbee3ce08d6f88101c9d06759ea`. Aucune modification de `source/`, `plugin/`, `ui/`, `cmake/` ou `CMakeLists.txt`. Arbres source `8fe567ba1baabdb1468279d3da6f38b6c87b1b22` et plugin `882f18530cbf3646c35c079de410a76362ed7556` identiques à T5.

**Périmètre du contrôle.** La [déclaration avant mesure](../REMISE-EN-ORDRE-CI.md) précise les interventions dans `tests/tensor-integration/`, les deux lanceurs et la documentation. Les deux écrivains de projets v9 sont construits séparément, avec le code de T5 et celui du candidat à 781 paramètres. Les comparaisons couvrent les 16 familles avant le refus de ces projets par l’ancienne version `1a049546`. Les cinq tests hôte portent sur le VST3 réellement chargé depuis le répertoire de compilation temporaire. Aucun accès à Reason ni à l’installateur. Les 17 critères T5B et le nouveau réglage sont réservés à l’envoi 2.

**Passage 2f701b81-1 conforme**, du 16 décembre à 11 h 04 min 40 s, durée 15 min 36 s. [Résultats complets](PASSAGES-MAC/2f701b81-1/resultats.txt) · [CPU](PASSAGES-MAC/2f701b81-1/cpu.txt) · [Machine](PASSAGES-MAC/2f701b81-1/machine.txt) · [Empreintes](PASSAGES-MAC/2f701b81-1/empreintes.txt). Archive `2f701b81-1.tar.gz`, SHA-256 recalculé `d5adc5cb5ed76cc159b2dc7c7812f077cacbed559b70ac9dbac1437b0ddc712f`.

- 665 résultats, 637 PASS, 28 FAIL. Les 660 verdicts déjà présents au passage 26bdeda1-1 sont identiques. La barrière brute retrouve les 19 refus individuels de référence, en plus de 9 échecs documentés. Aucune absence, aucun doublon, aucun nouveau refus. Les cinq épreuves VST3 ajoutées sont PASS, dont G-22 à 781 paramètres, 7 automatisables et 39 non automatisables dans TENSOR.
- T1 36/36, T2 21/21, T3 20/20, T5 28/28, verrou 3/3, INV-01 PASS. Six préfixes et double génération conformes. 16 paires de SHA-256 v9 égales, 16 empreintes distinctes, 16 refus atomiques. T2/T3/T5-R1, pour chacun 84 paires et 84 à pont forcé identiques, altération d’un bit détectée.
- CPU T2 et T3, 32 cas valides au premier essai, 0 reprise et 0 non concluant. 8 remplacements, 114 688 prises. Deux refus valides du témoin ralenti, coût additionnel total 6,560 s. Aucun passage refusé ou correction au titre des trois règles.
- [Captures réelles](T5B-CAPTURES/) extraites de l’archive, sans retouche. Les 12 PNG à 1× et 2× sont identiques octet pour octet aux captures T5 de `3889727d`. [Lecture V1](T5B-CAPTURES/2f701b81-TENSOR-V1-1x.png) · [Courbes](T5B-CAPTURES/2f701b81-TENSOR-CV-A-1x.png) · [Vue étroite](T5B-CAPTURES/2f701b81-TENSOR-960-150-autorise-haut-1x.png).

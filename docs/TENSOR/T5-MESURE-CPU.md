# TENSOR · T5 · Stabilité des mesures CPU

**Envoi 0, étape A · 15 décembre 2026 · Proposition pour relecture par Claude, puis validation du propriétaire**

**Reprendre uniquement les configurations dont la mesure manque de précision, même si elles ont réussi.** Conserver le premier essai valide, y compris un échec. Aucun seuil de performance ne change. Si la machine reste instable, la CI échoue explicitement. Cette note précède tout nouveau chronométrage et tout code de l’envoi 0.

[Consigne, envoi 0](CONSIGNE-CODEX-T5.md) · [Décisions du 15 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Plan approuvé, § 8](T5-PLAN.md) · [Calcul actuel](../../tests/tensor-integration/compare.py#L214-L305)

## 1. Mesure et règle de validité proposées

Un essai porte sur **un contrôle et une configuration**. Conserver pour T2-CPU-01 et T3-CPU-01 les 16 cas chacun, 48/96 kHz × 64/512 échantillons × Init/Cross Metal × vide/charge. Le budget audio T5 du § 8 reprendra ces contrôles sur le candidat T5 avec la même règle. Aucun changement de T5-COST-01, qui concerne le dessin.

- Conserver les preuves d’identité audio et les deux côtés du banc. À vide, référence historique `b4d73b8` pour T2 ou `1a049546` pour T3 contre le candidat. En charge, comparer la relecture précalculée du banc candidat à la voie active T2 ou à la voie avec image T3. Les huit cas T3 de remplacement, hors décision de reprise, gardent leur relevé séparé, les générations et les 114 688 prises obligatoires, sans leur inventer de limite de temps.
- Chaque fois, sept paires dans l’ordre alterné actuel, 256 blocs de chauffe puis 2 048 mesurés par série. Calculer la médiane et le 95e centile (1 946e valeur triée sur 2 048). Pour chaque statistique, soustraire la référence du candidat **dans chaque paire**, puis prendre la médiane des sept écarts. Un point vaut 1 % du temps d’un bloc, soit 6,667 µs à 96 kHz/64 et 13,333 µs à 48 kHz/64. Juger avant arrondi.
- Pour chaque statistique, **L** est sa limite en points. À vide, **+0,5** en médiane et **+1** au 95e centile. En charge, **+2** et **+5**. Les mêmes limites servent à définir la précision nécessaire.

**Précision.** Trier sept valeurs et mesurer la largeur des cinq centrales, soit la sixième moins la deuxième. Calculer cette largeur en points sur les sept références (R) et sur les sept différences appariées (D), séparément pour la médiane et le 95e centile. L’essai est valide si les quatre comparaisons passent, **R ≤ L et D ≤ 2 × L** pour chacune des deux statistiques. Les sept paires, extrêmes compris, restent dans le calcul du verdict.

La référence doit se reproduire à l’échelle de l’écart qu’on veut détecter. La différence cumule les fluctuations des deux côtés, d’où deux fois cette largeur admissible. D protège aussi contre un gain apparent erratique. Au n° 470, T2 à 96 kHz/64 semble gagner 9,900 points au 95e centile sur Cross Metal à vide, mais D atteint 12,969 points.

Figer la validité avant de comparer le résultat aux limites. Ni le signe ni la valeur centrale du gain ne servent au choix. Ajouter un retard constant au candidat décale les sept écarts de la même quantité, laisse R et D inchangées et augmente d’autant le résultat. Un ralentissement irrégulier peut aussi disperser les mesures. Toutes les valeurs restent visibles et une dispersion persistante bloque la validation. Ces largeurs sont une règle de reproductibilité proposée, sans garantie statistique sur la cause des écarts.

## 2. Relecture des archives et effet rétroactif

Les numéros ouvrent les archives GitHub. Vérification du SHA du commit, de l’empreinte SHA-256 de chaque archive, des fichiers bruts `.ns` et `.tsv` de `t2/cpu/` et `t2/t3/cpu/`, des générations et des deux `summary.tsv`. Sur les dix archives, les 400 lignes recalculées à partir de 5 600 séries de 2 048 blocs retrouvent les valeurs publiées à l’arrondi près. Le n° 455 porte sur `a2727f55`. Du n° 461 au n° 471 du tableau, le produit et le banc restent identiques à `755d9a57`.

Zoom sur Cross Metal à vide. Pour chaque dépassement, la ligne montre le cas concerné. Les quatre passages CPU réussis reprennent les quatre mêmes cas dans l’ordre. **Réf.** donne la médiane des sept médianes et celle des sept 95es centiles en µs. **R** et **D** donnent leurs largeurs (médiane / 95e) en points. Étendue et Δ95 donnent le minimum, le maximum et la médiane des sept écarts au 95e centile, en points. La dernière colonne compte **tous** les cas à refaire, sur 16 pour T2 et 16 pour T3.

| ARCH-G4 | CPU réel | Cas kHz/bloc | Réf. µs | R | D | Étendue des écarts au 95e | Δ95 | Cas illustré selon la règle | À refaire T2 / T3 |
|---|---|---|---:|---:|---:|---:|---:|---|---:|
| [455.4](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/artifacts/16810503968) | FAIL | T2 · 96/512 | 335,1 / 602,3 | 0,108 / 3,639 | 0,200 / 6,844 | −3,159 à +9,232 | +2,884 | Reprise | 9 / 7 |
| [455.5](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/artifacts/16813618000) | PASS | T2 · 96/512 | 335,8 / 361,0 | 0,094 / 0,095 | 0,087 / 0,177 | −0,230 à +0,045 | −0,072 | PASS | 0 / 0 |
| [461](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49431029455/artifacts/16831316559) | PASS | T2 · 96/512 | 356,2 / 1099,5 | 0,254 / 0,638 | 0,400 / 1,012 | −7,968 à +0,998 | +0,005 | PASS | 5 / 6 |
| [462](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49445644293/artifacts/16837663099) | PASS | T2 · 48/512 | 349,1 / 513,3 | 0,150 / 4,786 | 0,160 / 3,941 | −4,891 à +1,204 | +0,088 | Reprise | 6 / 1 |
| [465](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49452673561/artifacts/16840576415) | PASS | T3 · 48/64 | 43,5 / 52,5 | 0,128 / 1,784 | 0,166 / 7,728 | −3,344 à +6,450 | −0,003 | Reprise | 9 / 3 |
| [466](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49473373408/artifacts/16849428499) | PASS | T3 · 96/64 | 45,2 / 51,1 | 0,769 / 0,375 | 0,341 / 0,687 | −0,125 à +0,687 | +0,106 | Reprise | 3 / 5 |
| [468](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49475898876/artifacts/16850753553) | FAIL | T2 · 48/512 | 357,3 / 846,5 | 0,088 / 2,019 | 0,182 / 2,387 | +1,221 à +5,349 | +1,973 | Reprise | 3 / 1 |
| [469](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49482034887/artifacts/16853224320) | FAIL | T3 · 48/64 | 45,3 / 150,6 | 0,342 / 1,569 | 0,333 / 1,428 | −2,109 à +1,391 | +1,159 | Reprise | 7 / 6 |
| [470](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49488163397/artifacts/16855703507) | FAIL | T3 · 96/64 | 44,1 / 136,8 | 0,337 / 12,931 | 0,188 / 5,662 | −11,944 à +13,306 | +1,225 | Reprise | 9 / 9 |
| [471](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49543936678/artifacts/16885247450) | FAIL | T2 · 96/512 | 357,6 / 903,0 | 0,362 / 4,279 | 0,407 / 5,105 | −1,858 à +10,788 | +1,160 | Reprise | 4 / 9 |

Entre 466 et 470, à 96 kHz/64 en T3, la médiane de référence bouge de 1,1 µs alors que son 95e centile passe de 51,1 à 136,8 µs. Au n° 466, c’est la dispersion des médianes qui impose une reprise. Un 95e centile élevé mais reproductible peut rester valide, comme au n° 461 sur le cas illustré. Au n° 468, **les sept écarts dépassent +1**. Le manque de précision justifie une nouvelle mesure sans prouver que le ralentissement est fictif.

**Bilan des huit passages demandés.** 167 cas valides sur 256, tous dans les limites. Les 89 reprises incluent les quatre FAIL et 85 anciens PASS, dont 38 cas sur les quatre passages réussis. Chacun des huit passages aurait donc nécessité au moins une reprise. Le n° 471 ajouté au relevé en demande 13, dont le cinquième FAIL. **Aucun des neuf passages initiaux ne peut être validé sur ces seules archives.** Les reprises internes n’existaient pas, leur résultat est inconnu. La relance séparée 455.5 satisfait les 32 cas, sans effacer 455.4.

## 3. Reprises, verdicts et coût

1. Pour chaque contrôle, lancer sa campagne initiale entière. Dans le même passage, sur la même machine avec les mêmes binaires, reprendre ensuite les seuls cas non valides, une fois par tour dans l’ordre initial, jusqu’à **six essais complets par cas au total**. À chaque reprise, refaire la preuve et les sept paires depuis zéro. Aucun assemblage de paires entre essais.
2. **Premier essai valide définitif.** PASS si les deux écarts médians respectent leurs limites, FAIL dès qu’une limite est dépassée. Aucune reprise interne d’un FAIL valide. Sans essai valide au terme des six essais ou du temps alloué, **FAIL — mesure non concluante**, avec le cas et la raison. Erreur de processus, données absentes ou invalides, signal différent ou génération incorrecte donnent un FAIL technique immédiat. Un seul résultat par identifiant, tous les motifs conservés.
3. Archiver par tentative, sous un chemin distinct dans `out/`, le commit, la machine, le contrôle, le cas, l’ordre, les empreintes, les séries brutes, les sept différences, les statistiques, maxima, largeurs, durées et décision, y compris tout essai interrompu. Inscrire le départ avant exécution. Ne jamais écraser le premier essai.
4. **Surcoût maximal de 12 minutes par passage** pour le protocole ajouté, toutes suites cumulées. Réserver 2 minutes au témoin, 9 min 30 aux reprises et 30 secondes au contrôle et à la clôture du relevé. Utiliser une horloge monotone, borner chaque sous-processus au solde et journaliser toute interruption. La campagne de base reste entière. Sur les horodatages des n° 468–471, un premier tour des seuls cas à refaire représenterait environ 41, 101, 108 et 83 secondes si leurs durées se répétaient. Les tours suivants restent à mesurer.
5. La relance externe de 8 h 26 reste distincte. Si les seules anomalies en plus des 19 connues sont les mesures de charge audio de T2, T3 ou T5, une relance du même passage et du même SHA sans modification. Garder le premier FAIL au bilan. Second échec, arrêt. Aucun troisième passage, aucune extension au témoin, aux erreurs techniques ou au coût d’affichage.

## 4. Témoin obligatoire et périmètre de l’étape B

À chaque passage, sur Cross Metal à 48 kHz/64, comparer le même binaire candidat à lui-même, d’abord `empty` contre `empty` ralenti, puis `replay` contre `replay` ralenti. Dans le seul pilote de test, sélectionner avant la boucle le mode ralenti. Ajouter **100 µs minimum par bloc** après le traitement et avant la fin du chronométrage, par attente active sur horloge monotone. Appliquer aussi le retard à la chauffe. Vérifier la durée injectée et l’identité audio. Cela représente **au moins +7,5 points**, au-delà des quatre limites. Le retard seul coûte environ 3,23 s par premier tour des deux cas, hors preuve.

Utiliser exactement le même juge, les mêmes reprises et la même limite de six essais. Le témoin **CPU-NEG-01** ne réussit que si les deux cas ralentis obtiennent chacun un FAIL valide pour dépassement des deux limites. Une réussite du ralenti, une mesure non concluante ou une erreur font échouer le témoin. À titre de vérification arithmétique, décaler les deux statistiques de +7,5 points sur les 186 cas valides des neuf passages initiaux laisse la sélection intacte et dépasse les deux limites 186 fois. L’essai réel reste à effectuer en B.

**Fichiers prévus en B.** Sous `tests/tensor-integration/`, `compare.py` pour la décision et le journal, `cpu.cpp` pour le mode témoin réservé au banc et `check-inventory.sh` pour les contrôles d’exhaustivité. Inscrire CPU-NEG-01 dans `tests/expected_results.txt` en plus des sept résultats de portée t2, séparément des 28 prévus pour T5. Le workflow ARCH-G4 collecte déjà `out/` et les codes de sortie. Aucun changement de workflow ou de compilation prévu. Déclarer l’adaptation dans `docs/REMISE-EN-ORDRE-CI.md` avec la décision de 13 h 49 « Oui, avant l'envoi 1 (Recommandé) ». Aucun retrait de critère ni modification de `tests/known_failures.txt`, de `source/`, de `plugin/` ou de `ui/`.

**Suite.** Aucun choix fonctionnel en suspens. Après relecture de Claude, question à soumettre au propriétaire avant tout code de l’étape B. « Validez-vous cette méthode qui refait seulement les mesures trop instables, pendant douze minutes supplémentaires au maximum, et bloque la suite si elles restent incertaines ? » L’envoi 1 attend la fin de l’envoi 0.

# TRAJETS T1 · RAPPORT POUR CLAUDE

T1 est conforme sur le Mac. Après CLEAR, l’écran reçoit bien les deux valeurs finales.

## Déclaration préalable du 20 décembre 2026 à 10 h 57

Décision « Oui, enchaîner les 2 livraisons (Recommandé) » et Q1 à Q6 du [journal](../DA-CYBERNETIC-DAY/DECISIONS.md), consigne b2458eb8. [Plan](TRAJETS-PLAN.md) fc2e3956 rebasé en 3b6dc41b sans changement de contenu. Ses §§ 5 à 7 fixent le périmètre, les conditions et les limites de réussite avant tout essai. Aucun test historique à adapter.

| Contrôles | Exigences avant mesure |
|---|---|
| TR-PERIM, TR-SON | Liste fermée. 782 paramètres identiques, défaut hôte OFF et création ON pour LIMITER. Référence § 15 et candidat sur exports distincts. Zéro bit différent sans chemin, 216 rendus, états historiques, latences et événements. Durée seule et fin de CLEAR à état égal. |
| TR-TENSOR | 188 rendus protégés identiques, quatre relevés et 927 comparaisons du passage officiel. Rejet des altérations sur copies. |
| TR-ETAT, TR-HIST | v1 à v10, enveloppe PATHS 1, 16 masques × 17 crans × 2 modes × 2 départs × 3 durées × 2 portées. Refus atomiques. Historique commun, notifications, presets, aléatoire, hôte et isolation. Gestes de la page en T2. |
| TR-POS, TR-START, TR-SYNC, TR-MIX | Oracles et trames du § 6.2. Zéro décalage d’événement, erreur absolue ≤ 0,000001 par axe. 4 fréquences, 2 qualités, tailles 1/64/257/512/4 097, transport, 0 et 64 liaisons, raccord 5 ms, PANIC et export. |
| TR-RT, TR-CPU | Au moins 22 056 blocs par version, zéro appel interdit. 7 paires, 256 blocs de chauffe, 2 048 mesurés. Limites en points médiane et p95 de +0,5 et +1 à vide, +2 et +5 en charge. 0/1/4 tracés, coût marginal et témoin négatif. Premier résultat valide définitif. |
| TR-UI en T2 | 24 configurations à deux échelles, 3 444 configurations de scène, un pixel physique, 60 rafraîchissements au repos, clavier et neuf aides bilingues. |
| TR-MAC | Après les bancs privés, deux passages officiels sur commits distincts, un par livraison. Comparaison nominative aux 705 verdicts de 29cea2ad-1, 686 PASS et 19 FAIL historiques. Aucun échec nouveau, absence ou dégradation. |

Référence exportée avant modification, 29cea2adbab047830204d38a5008d03bddf8e1dc. Arbres source 609577dc1010653936b02a39bf0ddfc563efc1e6 et plugin 090959b807457a662eb0247ac22d3f239c0822c9. Empreinte SHA-256 de la liste Git récursive source, plugin, ui, tests et tools `f0d43cbbd5040ad2d684dcf92da5574d440064b70cc2399261e18fb3398825ca`. Archive officielle vérifiée `1223d37f150be313580611260fafbf7267235ef5ed4c79c65d645e449db5ac2e`.

## Premier arrêt · 20 décembre 2026 vers 11 h 09

**TR-MIX — FAIL au premier essai privé.** Le banc Horloge a quitté avec le code 1 après le verdict positif de TR-POS, TR-SYNC et TR-START. Sortie conservée ci-dessous. Le banc écrit le message d’erreur et le verdict sur deux flux distincts.

    observé=0.749981 attendu=0.750000
    TR-POS TR-SYNC TR-START PASS

Exécutable Release arm64 `trajets_Horloge`, SHA-256 `44240ed6f5733b605509fa59080c88088fa3773d25e085fdad7dc34fd5797a1d`. Code local au-dessus de 3b6dc41b. Aucun nouvel essai, aucune correction après ce résultat.

### Diagnostic par lecture et calcul

Le dernier CLEAR du [scénario de raccords](../../tests/trajets/Horloge.cpp#L249) ramène OP1 sur les bases PAN +0,75 et LVL 0,25 après 40 000 trames de stabilisation. La matrice est vide. À 48 kHz Normal, le raccord de 5 ms comporte 240 intervalles. [Le banc](../../tests/trajets/Horloge.cpp#L71) compare d’abord les deux valeurs effectives à l’oracle puis les deux valeurs publiées aux valeurs effectives. Le message imprimé ne donne ni la ligne ni la trame. Le calcul suivant identifie la cause probable sans seconde exécution.

- La dernière position avant effacement est celle de la trame 40 562 du losange. PAN vaut 2 − 40 562 / 24 000, soit 0,3099166667.
- À la trame 239, la fraction restante de l’ancienne position vaut (1 + cos(π × 239 / 240)) / 2. Le PAN calculé vaut 0,7499811485, soit 0,7499811649 une fois stocké en simple précision. L’arrondi à six décimales reproduit exactement le message. L’écart calculé de 0,0000188351 dépasse la limite de 0,000001.
- À la trame 240, [ScenePlayer::install](../../source/engine/ScenePaths.h#L183) remet les axes effectifs à la base manuelle et retire aussitôt le bit de mouvement. [Engine::publishTelemetry](../../source/engine/Engine.cpp#L2627) saute alors la publication du dernier couple. Si un autre opérateur bouge encore, [ScenePlayer::publish](../../source/engine/ScenePaths.h#L209) omet aussi l’opérateur effacé. Sans liaison MATRIX il n’y a aucune autre écriture de ces axes dans la télémétrie.
- La même lecture prédit LVL 0,249995932 au lieu de 0,25. Cette seconde valeur est une prévision, le banc s’est interrompu au premier écart. Aucune conclusion sur une différence audible.

### Correction proposée, à autoriser

Dans les seuls fichiers neufs ou modifiés `source/engine/ScenePaths.h` et `source/engine/Engine.cpp`, garder les bits des opérateurs dont le raccord vient de finir jusqu’à la prochaine publication des valeurs effectives. Publier une fois leur PAN et leur LVL de fin de bloc avec ceux des opérateurs encore actifs. Vider ensuite les bits en attente. L’état actif, la phase, les calculs audio, les gestes, le banc et le seuil restent inchangés. Refaire le banc Horloge complet, puis poursuivre uniquement s’il passe.

### État des preuves

- Avant modification du produit, 216 rendus de référence et 188 rendus protégés. Inventaire de 641 empreintes avec les sept entrées, SHA-256 du manifeste `3e7078acfd8b108cd2c687865b3bfa41b6c7d1b40047dea7beb287fb00a991cf`. Les fichiers protégés sont identiques à la copie S2. La commande enveloppante a tenté d’écrire dans la variable réservée zsh `status` après le pilote. Vérification directe des fichiers et des empreintes sans relancer les mesures.
- Construction de travail T1 et VST3 aboutie. Premiers contrôles privés positifs pour 6 528 combinaisons d’état, 34 353 refus, quatre tirages, historique, notifications, presets, duplication, isolation et réouverture VST3. Ces constats précèdent la dernière modification du traitement des attaques simultanées. Reprendre les preuves sur export propre du candidat final.
- Les contrôles de matrice placés après le raccord interrompu, les comparaisons complètes contre le § 15, TR-RT, TR-CPU et TR-MAC restent à faire. Le banc TempsReel prévu au § 5 reste à écrire. Aucun passage officiel, aucun commit de livraison, aucune publication. T2 non commencé. Aucun changement de l’interface, des témoins, des seuils, du lanceur, de la barrière ou du verrou § 15.

## Reprise après décision du 20 décembre vers midi

Le propriétaire a répondu « Oui, corriger et règle permanente (Recommandé) » dans le [journal](../DA-CYBERNETIC-DAY/DECISIONS.md), commit de932d89. Le plan est rebasé en 613db9d9, contenu inchangé. Le premier échec ci-dessus reste au bilan.

### Corrections du code neuf et nouvelles mesures

1. **Dernière publication de CLEAR.** L’opérateur quittait le suivi une trame trop tôt pour la télémétrie. Le nouveau masque de fin conserve l’opérateur jusqu’à l’écriture des deux axes effectifs, même si d’autres opérateurs restent en mouvement. Il est ensuite vidé. Aucun changement de rampe, de son ou de seuil. Le banc a passé la fin de CLEAR, puis a rencontré le deuxième constat ci-dessous.
2. **Préparation de TR-MIX.** Après OFF puis ON à mi-pas, le nouveau banc exigeait une contribution de TENSOR dès la première fenêtre. Au retour, A et B valaient zéro, comme les contributions. Le pont historique attend la visite du pas suivant. Le scénario du banc neuf emploie désormais un arrêt puis un départ au premier pas, comme le cas de visite immédiate de T5B. L’exigence de contributions non nulles reste intacte. Nouvelle exécution complète de Horloge réussie, 55 446 comparaisons, erreur maximale 0,0000000297999 pour 0,000001 admis. En contrôle et en audio, Source et Via passent respectivement de +0,167849 et −0,0610361 à zéro, puis retrouvent ces deux valeurs. TR-POS, TR-SYNC, TR-START et TR-MIX réussis.
3. **Préparation de TR-SON après CLEAR.** Le pilote faisait précéder le candidat de deux blocs de 512 trames avec une note, puis d’une nouvelle préparation. La référence partait à froid. Premier écart à 44,1 kHz, bloc 256, qualité 1, scène 1, trame 1 gauche, octet 12, `ba70519d` contre `085f529d`. 120 fichiers audio sur 216 différaient. La même préparation sur le seul § 15 sans aucun trajet reproduit les 120 écarts face au départ à froid et donne zéro écart face au candidat après CLEAR. Le nouveau pilote distingue donc les deux historiques. Le témoin à froid reste figé. La comparaison supplémentaire à chaud garde toutes les trames du rendu, les états, la latence et la tolérance zéro. La variante sans trajet avec la même préparation contrôle également le candidat.

4. **ENG-TEXT.** Le passage [0fa855ab-1](../TENSOR/PASSAGES-MAC/0fa855ab-1/resultats.txt) sur 0fa855ab5fb172e509ad32c50a768608d76987bd est CONFORME en 1 280 s avec les mêmes 705 verdicts. Le journal complet de l’éditeur identifie pourtant une 27e chaîne française résiduelle au lieu de 26, « enveloppe PATHS inconnue ou invalide » dans StateCodec.cpp. Les deux diagnostics PATHS neufs ont été rédigés en anglais dans ce seul fichier. Aucun changement de format, de calcul, de traduction historique ou de test. L’archive initiale et ses quatre relevés sont conservés. Les quatre fichiers de sûreté y étaient déjà identiques au § 15.

### Résultats avant la correction des diagnostics

La reprise intégrale des contrôles privés a réussi. Le contrôle CPU a accepté les 112 cas au premier essai et rejeté les deux témoins ralentis. Plus fortes hausses médiane et p95 face au § 15, +0,156225 et +0,193800 point à vide, +0,193800 et +0,232838 en charge. Coût marginal maximal de quatre trajets, +0,156300 et +0,158606 à vide, +0,175050 et +0,249900 en charge. SHA-256 du tableau `ba5ddd43f55f7f5c713afdc6bd5fbbd09736467e50797cc287314b423bad938d`.

## Bilan de la reprise complète sur 61546b9c

**[Passage 61546b9c-1](../TENSOR/PASSAGES-MAC/61546b9c-1/resultats.txt) CONFORME en 1 271 s.** Export de `61546b9c3e105e48ba0471e7f3207a17898ecbbf`. Les 705 verdicts correspondent un par un à 29cea2ad-1, 686 PASS et 19 FAIL déjà connus. Aucun échec ajouté ou résultat manquant. ENG-TEXT retrouve 26 textes résiduels pour 787 littéraux examinés contre 779. Aucun des quatre messages réels contrôlés n’est en français. Les durées historiques varient sur des pages inchangées. BANK LAB 2,95 contre 2,90 ms, SETUP 2,90 contre 2,84 et TOOLS 4,28 contre 4,20. Ces dépassements du seuil de 2 ms restent ouverts. Archive SHA-256 `774d0427810c7129dd9edfd73f66bccf63889460ee07b5c53a68d91e27a0a8a5`. Les deux archives brutes restent privées. Seuls chemins personnels et espaces de fin de ligne ont été retirés des copies documentaires.

- TR-PERIM. Quatorze fichiers du § 5. Arbre source `8317b145f7e1b1f21e544abf16dfee87e307f6da`, plugin `659ce103601502d936369e435fa7f8ee75df057b`. UI intacte. 782 paramètres, 257 positions par conversion, LIMITER à la création ON et défaut déclaré OFF.
- TR-SON et TR-TENSOR. Identité intégrale des 216 rendus sans trajet et des 188 rendus protégés, y compris Ring Destroyer. Copies refusées à l’octet 4 (première trame gauche) et 0 (latence). Identité des 216 cas avec durée seule, des 216 après CLEAR et des 216 témoins à historique égal. 216 rendus supplémentaires avec les quatre trajets, variation audible du signal à confirmer à l’écoute. Les quatre fichiers de sûreté du passage sont identiques au § 15, 168 + 168 + 168 + 423 = 927 lignes SHA-256. Aucune substitution.
- TR-ETAT et TR-HIST. Les 6 528 combinaisons, 34 353 refus, quatre tirages, gestes simulés par le processeur, notifications et deux instances VST3 passent à nouveau. Les contrôles v1 à v10 et l’état canonique du § 15 sont repris. L’essai réel dans Reason reste à faire.
- TR-POS, TR-SYNC, TR-START et TR-MIX. Nouveau passage complet, mêmes 55 446 comparaisons et même erreur maximale 0,0000000297999. Le losange atteint +0,70 et 0,50 après addition. Les transitions, l’interruption d’un raccord, la reprise des bases automatisées et les liaisons Source et Via passent.
- TR-RT. 22 056 blocs par version, direct et export, deux instances, éditeurs fermés ou ouverts puis fermés, aucune interception interdite. Saturation de la file de retrait et reprise de la révision 200 sans mélange. Interceptions contrôlées de new/delete, pthread_mutex_lock, os_unfair_lock_lock, usleep, read et write sur le fil mesuré. Ce contrôle ne couvre pas tous les appels système, malloc direct, les autres fils ou un blocage actif sans appel.
- TR-CPU. Premier essai valide dans les 112 cas, aucun nouvel essai. Les deux ralentissements sont rejetés pour dépassement. Mesures complètes ci-dessous. Les durées brutes par paire et les journaux sont conservés dans le dossier temporaire privé des mesures.

| Série | PASS | Plus forte hausse médiane | Plus forte hausse p95 |
|---|---:|---:|---:|
| § 15 à vide | 40 | 0,225000 | 0,174206 |
| § 15 en charge | 40 | 0,185147 | 0,206400 |
| Quatre contre zéro à vide | 16 | 0,178125 | 0,231300 |
| Quatre contre zéro en charge | 16 | 0,218700 | 0,212400 |

Écarts en points de temps de bloc. 112 essais pour 112 cas. Empreinte du tableau privé complet `cccde589dadde3ceaff74ccc27834e0f08956d25eb7f56575b568789acb181b9`.

<details>
<summary>Relevé des comparaisons CPU avant le passage officiel</summary>

Les colonnes de temps sont en microsecondes. V et A désignent les configurations à vide et en charge. N est le mix d’origine. M isole le retour stéréo des quatre OP avec MUTE des deux côtés pour conserver l’identité du signal. Le clavier ou les notes et courbes TENSOR, le masque et la progression de chaque tracé sont contrôlés hors chronométrage. La modulation entre opérateurs reste active. Les chiffres de M décrivent cette configuration isolée. L’écoute dans Reason reste à faire.

```text
cas	essai	verdict	ref_med_us	ref_p95_us	ref_max_us	cand_med_us	cand_p95_us	cand_max_us	delta_med_points	delta_p95_points	ref_med_pct	ref_p95_pct	ref_max_pct	cand_med_pct	cand_p95_pct	cand_max_pct
VN0A-48000-64-0	1	PASS	14.459000	16.292000	55.041000	14.458000	16.334000	41.417000	-0.000075	-0.003150	1.084425	1.221900	4.128075	1.084350	1.225050	3.106275
VM1A-48000-64-0	1	PASS	14.250000	16.125000	52.458000	14.625000	17.833000	44.542000	0.028125	0.075000	1.068750	1.209375	3.934350	1.096875	1.337475	3.340650
VM1B-48000-64-0	1	PASS	14.292000	16.125000	113.625000	14.583000	16.542000	41.375000	0.024975	0.021900	1.071900	1.209375	8.521875	1.093725	1.240650	3.103125
VM4A-48000-64-0	1	PASS	14.333000	16.250000	79.750000	15.042000	17.000000	74.541000	0.053175	0.043725	1.074975	1.218750	5.981250	1.128150	1.275000	5.590575
marginal-VM4A-48000-64-0	1	PASS	14.125000	16.292000	96.083000	15.000000	17.333000	106.042000	0.062475	0.075000	1.059375	1.221900	7.206225	1.125000	1.299975	7.953150
VM4B-48000-64-0	1	PASS	14.250000	16.125000	40.125000	15.000000	17.000000	59.500000	0.059325	0.065625	1.068750	1.209375	3.009375	1.125000	1.275000	4.462500
marginal-VM4B-48000-64-0	1	PASS	14.292000	16.167000	36.542000	15.084000	17.125000	76.500000	0.059400	0.075000	1.071900	1.212525	2.740650	1.131300	1.284375	5.737500
VN0A-48000-64-1	1	PASS	28.375000	34.917000	118.417000	28.333000	34.209000	139.750000	-0.006225	-0.053100	2.128125	2.618775	8.881275	2.124975	2.565675	10.481250
VM1A-48000-64-1	1	PASS	27.792000	32.250000	69.167000	28.250000	33.000000	1047.958000	0.021900	0.081225	2.084400	2.418750	5.187525	2.118750	2.475000	78.596850
VM1B-48000-64-1	1	PASS	27.792000	32.375000	107.250000	28.209000	34.209000	84.333000	0.034425	0.096825	2.084400	2.428125	8.043750	2.115675	2.565675	6.324975
VM4A-48000-64-1	1	PASS	27.792000	33.042000	59.750000	28.750000	33.542000	109.000000	0.068775	0.071925	2.084400	2.478150	4.481250	2.156250	2.515650	8.175000
marginal-VM4A-48000-64-1	1	PASS	27.791500	32.833000	63.084000	28.875000	34.125000	111.792000	0.075037	0.096900	2.084363	2.462475	4.731300	2.165625	2.559375	8.384400
VM4B-48000-64-1	1	PASS	27.792000	34.583000	129.084000	28.750000	33.333000	115.542000	0.068700	-0.018675	2.084400	2.593725	9.681300	2.156250	2.499975	8.665650
marginal-VM4B-48000-64-1	1	PASS	27.750000	32.291000	67.250000	28.750000	33.792000	64.792000	0.078075	0.121875	2.081250	2.421825	5.043750	2.156250	2.534400	4.859400
VN0A-48000-512-0	1	PASS	82.979500	95.375000	183.125000	80.166000	96.041000	189.583000	-0.029489	-0.003909	0.777933	0.894141	1.716797	0.751556	0.900384	1.777341
VM1A-48000-512-0	1	PASS	78.583000	98.417000	191.083000	81.042000	98.667000	181.917000	0.021492	0.008991	0.736716	0.922659	1.791403	0.759769	0.925003	1.705472
VM1B-48000-512-0	1	PASS	78.333000	92.500000	176.792000	81.750000	98.416000	192.584000	0.030469	0.062887	0.734372	0.867188	1.657425	0.766406	0.922650	1.805475
VM4A-48000-512-0	1	PASS	79.417000	98.500000	208.167000	85.520500	107.958000	217.375000	0.065625	0.098053	0.744534	0.923438	1.951566	0.801755	1.012106	2.037891
marginal-VM4A-48000-512-0	1	PASS	78.479000	97.750000	187.000000	85.834000	106.417000	191.791000	0.059963	0.090244	0.735741	0.916406	1.753125	0.804694	0.997659	1.798041
VM4B-48000-512-0	1	PASS	78.125000	93.708000	184.666000	85.041500	103.542000	196.375000	0.063867	0.097266	0.732422	0.878513	1.731244	0.797264	0.970706	1.841016
marginal-VM4B-48000-512-0	1	PASS	78.167000	96.959000	183.250000	85.959000	104.833000	237.625000	0.076959	0.066009	0.732816	0.908991	1.717969	0.805866	0.982809	2.227734
VN0A-48000-512-1	1	PASS	191.750000	219.541000	325.958000	191.583000	219.459000	343.792000	0.006445	0.035541	1.797656	2.058197	3.055856	1.796091	2.057428	3.223050
VM1A-48000-512-1	1	PASS	188.562500	215.875000	347.375000	191.729000	218.583000	394.208000	0.025781	0.063281	1.767773	2.023828	3.256641	1.797459	2.049216	3.695700
VM1B-48000-512-1	1	PASS	188.041500	216.750000	346.209000	192.167000	226.625000	327.958000	0.035550	0.084769	1.762889	2.032031	3.245709	1.801566	2.124609	3.074606
VM4A-48000-512-1	1	PASS	187.250000	211.584000	323.000000	195.833000	223.125000	317.750000	0.078900	0.099619	1.755469	1.983600	3.028125	1.835934	2.091797	2.978906
marginal-VM4A-48000-512-1	1	PASS	187.625000	212.625000	342.791000	195.729000	221.542000	314.875000	0.076364	0.069150	1.758984	1.993359	3.213666	1.834959	2.076956	2.951953
VM4B-48000-512-1	1	PASS	188.084000	210.125000	1477.375000	197.292000	222.917000	502.834000	0.080273	0.123441	1.763287	1.969922	13.850391	1.849613	2.089847	4.714069
marginal-VM4B-48000-512-1	1	PASS	189.833000	208.666000	279.666000	198.479500	217.667000	294.917000	0.087497	0.075787	1.779684	1.956244	2.621869	1.860745	2.040628	2.764847
VN0A-96000-64-0	1	PASS	14.500000	16.042000	32.541000	14.584000	16.000000	32.125000	-0.018750	0.006300	2.175000	2.406300	4.881150	2.187600	2.400000	4.818750
VM1A-96000-64-0	1	PASS	14.291000	15.916000	63.458000	14.583000	16.209000	32.084000	0.043800	0.049800	2.143650	2.387400	9.518700	2.187450	2.431350	4.812600
VM1B-96000-64-0	1	PASS	14.209000	16.125000	32.375000	14.583000	16.417000	39.917000	0.056250	0.043800	2.131350	2.418750	4.856250	2.187450	2.462550	5.987550
VM4A-96000-64-0	1	PASS	14.333500	15.750000	25.042000	14.959000	16.625000	27.084000	0.100050	0.125100	2.150025	2.362500	3.756300	2.243850	2.493750	4.062600
marginal-VM4A-96000-64-0	1	PASS	14.000000	15.833000	27.833000	15.041000	16.750000	27.667000	0.162450	0.131250	2.100000	2.374950	4.174950	2.256150	2.512500	4.150050
VM4B-96000-64-0	1	PASS	14.291000	16.209000	33.334000	14.917000	18.000000	36.750000	0.118650	0.131100	2.143650	2.431350	5.000100	2.237550	2.700000	5.512500
marginal-VM4B-96000-64-0	1	PASS	14.375000	15.959000	27.875000	15.083000	16.833000	28.875000	0.100050	0.118650	2.156250	2.393850	4.181250	2.262450	2.524950	4.331250
VN0A-96000-64-1	1	PASS	28.125000	31.542000	144.333000	28.250000	31.916000	89.583000	0.012450	-0.012600	4.218750	4.731300	21.649950	4.237500	4.787400	13.437450
VM1A-96000-64-1	1	PASS	27.917000	30.875000	52.042000	28.041000	31.292000	56.625000	-0.006300	0.043800	4.187550	4.631250	7.806300	4.206150	4.693800	8.493750
VM1B-96000-64-1	1	PASS	27.583000	31.625000	76.250000	28.292000	31.791000	56.542000	0.049950	0.081300	4.137450	4.743750	11.437500	4.243800	4.768650	8.481300
VM4A-96000-64-1	1	PASS	27.625000	30.959000	48.750000	28.958500	31.875000	55.208000	0.225000	0.137550	4.143750	4.643850	7.312500	4.343775	4.781250	8.281200
marginal-VM4A-96000-64-1	1	PASS	27.500000	31.791000	58.125000	28.625000	33.417000	111.166000	0.150000	0.231300	4.125000	4.768650	8.718750	4.293750	5.012550	16.674900
VM4B-96000-64-1	1	PASS	27.458000	30.791000	59.208000	28.666000	31.958000	56.583000	0.162450	0.162450	4.118700	4.618650	8.881200	4.299900	4.793700	8.487450
marginal-VM4B-96000-64-1	1	PASS	27.459000	31.583000	54.875000	28.583000	33.875000	63.000000	0.178125	0.193800	4.118850	4.737450	8.231250	4.287450	5.081250	9.450000
VN0A-96000-512-0	1	PASS	86.125000	90.625000	180.167000	84.666000	90.584000	132.667000	-0.027356	0.003131	1.614844	1.699219	3.378131	1.587487	1.698450	2.487506
VM1A-96000-512-0	1	PASS	83.583000	88.459000	138.583000	86.417000	91.916000	180.292000	0.053137	0.060937	1.567181	1.658606	2.598431	1.620319	1.723425	3.380475
VM1B-96000-512-0	1	PASS	82.959000	88.541000	136.750000	84.666000	92.084000	120.042000	0.012881	0.054694	1.555481	1.660144	2.564062	1.587487	1.726575	2.250787
VM4A-96000-512-0	1	PASS	83.333000	88.750000	179.250000	90.312500	96.083000	126.500000	0.125381	0.124238	1.562494	1.664062	3.360937	1.693359	1.801556	2.371875
marginal-VM4A-96000-512-0	1	PASS	82.709000	89.042000	130.459000	90.666500	96.625000	130.416000	0.134362	0.142162	1.550794	1.669537	2.446106	1.699997	1.811719	2.445300
VM4B-96000-512-0	1	PASS	82.104500	88.291000	169.084000	89.084000	96.000000	137.459000	0.146091	0.139088	1.539459	1.655456	3.170325	1.670325	1.800000	2.577356
marginal-VM4B-96000-512-0	1	PASS	82.666500	88.416000	139.250000	88.687500	95.375000	192.125000	0.115238	0.131250	1.549997	1.657800	2.610937	1.662891	1.788281	3.602344
VN0A-96000-512-1	1	PASS	190.208500	209.667000	295.042000	189.583500	210.125000	330.750000	-0.022659	-0.000019	3.566409	3.931256	5.532037	3.554691	3.939844	6.201562
VM1A-96000-512-1	1	PASS	187.146000	204.500000	289.209000	191.083000	209.417000	264.125000	0.072656	0.076556	3.508987	3.834375	5.422669	3.582806	3.926569	4.952344
VM1B-96000-512-1	1	PASS	186.375000	206.042000	1033.708000	190.250000	208.209000	1097.500000	0.072656	0.053119	3.494531	3.863288	19.382025	3.567188	3.903919	20.578125
VM4A-96000-512-1	1	PASS	186.437500	204.959000	359.167000	194.958500	213.958000	275.042000	0.170316	0.162506	3.495703	3.842981	6.734381	3.655472	4.011712	5.157037
marginal-VM4A-96000-512-1	1	PASS	186.625000	206.083000	285.958000	195.708500	212.917000	288.125000	0.159384	0.153131	3.499219	3.864056	5.361713	3.669534	3.992194	5.402344
VM4B-96000-512-1	1	PASS	186.459000	205.458000	249.917000	194.708000	213.667000	286.208000	0.153900	0.174206	3.496106	3.852337	4.685944	3.650775	4.006256	5.366400
marginal-VM4B-96000-512-1	1	PASS	186.875000	205.084000	283.416000	194.375000	213.250000	264.500000	0.140625	0.164081	3.503906	3.845325	5.314050	3.644531	3.998438	4.959375
AN0A-48000-64-0	1	PASS	15.667000	17.875000	88.958000	15.708000	17.667000	39.417000	0.003075	-0.006225	1.175025	1.340625	6.671850	1.178100	1.325025	2.956275
AM1A-48000-64-0	1	PASS	15.667000	17.375000	34.708000	15.958000	17.792000	33.916000	0.015600	0.034350	1.175025	1.303125	2.603100	1.196850	1.334400	2.543700
AM1B-48000-64-0	1	PASS	15.625000	17.333000	36.458000	16.042000	17.792000	95.458000	0.028125	0.031275	1.171875	1.299975	2.734350	1.203150	1.334400	7.159350
AM4A-48000-64-0	1	PASS	15.709000	17.417000	31.000000	16.625000	18.333000	36.667000	0.056250	0.065625	1.178175	1.306275	2.325000	1.246875	1.374975	2.750025
marginal-AM4A-48000-64-0	1	PASS	15.709000	17.375000	35.625000	16.917000	18.333000	38.625000	0.065625	0.071850	1.178175	1.303125	2.671875	1.268775	1.374975	2.896875
AM4B-48000-64-0	1	PASS	15.708000	17.417000	37.083000	16.833000	18.334000	41.416000	0.092213	0.071850	1.178100	1.306275	2.781225	1.262475	1.375050	3.106200
marginal-AM4B-48000-64-0	1	PASS	16.250000	17.458000	27.791000	16.875000	18.542000	38.875000	0.075000	0.090675	1.218750	1.309350	2.084325	1.265625	1.390650	2.915625
AN0A-48000-64-1	1	PASS	30.042000	33.334000	45.167000	29.834000	33.375000	56.500000	0.012450	0.006300	2.253150	2.500050	3.387525	2.237550	2.503125	4.237500
AM1A-48000-64-1	1	PASS	29.167000	32.791000	55.459000	29.375000	33.167000	54.542000	0.018750	0.037500	2.187525	2.459325	4.159425	2.203125	2.487525	4.090650
AM1B-48000-64-1	1	PASS	29.125000	32.709000	54.042000	29.834000	33.292000	56.708000	0.056250	0.046875	2.184375	2.453175	4.053150	2.237550	2.496900	4.253100
AM4A-48000-64-1	1	PASS	29.208000	33.625000	60.209000	30.312500	35.250000	92.792000	0.101587	0.121875	2.190600	2.521875	4.515675	2.273438	2.643750	6.959400
marginal-AM4A-48000-64-1	1	PASS	29.250000	32.666000	64.666000	30.625000	34.000000	62.417000	0.100013	0.099975	2.193750	2.449950	4.849950	2.296875	2.550000	4.681275
AM4B-48000-64-1	1	PASS	29.062500	33.375000	56.917000	30.458000	34.667000	81.000000	0.100050	0.096900	2.179688	2.503125	4.268775	2.284350	2.600025	6.075000
marginal-AM4B-48000-64-1	1	PASS	29.875000	32.750000	50.917000	30.416000	34.000000	90.708000	0.082837	0.090600	2.240625	2.456250	3.818775	2.281200	2.550000	6.803100
AN0A-48000-512-0	1	PASS	97.209000	104.000000	193.625000	97.125000	104.417000	152.375000	-0.001364	0.001950	0.911334	0.975000	1.815234	0.910547	0.978909	1.428516
AM1A-48000-512-0	1	PASS	95.625000	102.084000	140.500000	98.750000	105.667000	168.416000	0.023428	0.028903	0.896484	0.957037	1.317187	0.925781	0.990628	1.578900
AM1B-48000-512-0	1	PASS	96.000000	102.000000	284.500000	99.500000	106.500000	222.917000	0.031256	0.042188	0.900000	0.956250	2.667187	0.932813	0.998437	2.089847
AM4A-48000-512-0	1	PASS	94.895500	101.500000	133.458000	101.667000	109.791000	184.125000	0.051567	0.078900	0.889645	0.951562	1.251169	0.953128	1.029291	1.726172
marginal-AM4A-48000-512-0	1	PASS	95.062500	101.958000	178.792000	102.750000	110.209000	384.458000	0.073247	0.080081	0.891211	0.955856	1.676175	0.963281	1.033209	3.604294
AM4B-48000-512-0	1	PASS	96.292000	102.250000	131.084000	104.479000	110.417000	148.041000	0.072455	0.070706	0.902737	0.958594	1.228913	0.979491	1.035159	1.387884
marginal-AM4B-48000-512-0	1	PASS	95.020500	103.084000	163.875000	102.395500	109.958000	146.500000	0.079880	0.076172	0.890817	0.966413	1.536328	0.959958	1.030856	1.373438
AN0A-48000-512-1	1	PASS	203.916000	223.167000	327.708000	203.917000	222.958000	317.375000	0.000778	0.007416	1.911712	2.092191	3.072263	1.911722	2.090231	2.975391
AM1A-48000-512-1	1	PASS	200.396000	219.916000	321.709000	204.645500	224.625000	322.417000	0.036722	0.036722	1.878713	2.061713	3.016022	1.918552	2.105859	3.022659
AM1B-48000-512-1	1	PASS	200.021000	219.584000	1294.333000	204.458500	223.875000	648.375000	0.041400	0.049997	1.875197	2.058600	12.134372	1.916798	2.098828	6.078516
AM4A-48000-512-1	1	PASS	200.167000	219.166000	279.416000	210.208000	229.750000	292.625000	0.097266	0.092184	1.876566	2.054681	2.619525	1.970700	2.153906	2.743359
marginal-AM4A-48000-512-1	1	PASS	200.145500	219.625000	271.542000	208.709000	229.875000	333.583000	0.083002	0.105469	1.876364	2.058984	2.545706	1.956647	2.155078	3.127341
AM4B-48000-512-1	1	PASS	199.375000	218.792000	295.959000	209.125000	230.000000	509.166000	0.092386	0.110944	1.869141	2.051175	2.774616	1.960547	2.156250	4.773431
marginal-AM4B-48000-512-1	1	PASS	200.042000	222.041000	271.958000	210.270500	229.583000	323.166000	0.087497	0.092963	1.875394	2.081634	2.549606	1.971286	2.152341	3.029681
AN0A-96000-64-0	1	PASS	15.709000	17.583000	67.000000	15.625000	17.500000	451.250000	-0.006300	0.012600	2.356350	2.637450	10.050000	2.343750	2.625000	67.687500
AM1A-96000-64-0	1	PASS	15.542000	17.500000	46.708000	15.916000	18.416000	39.750000	0.031350	0.068850	2.331300	2.625000	7.006200	2.387400	2.762400	5.962500
AM1B-96000-64-0	1	PASS	16.375000	17.291000	30.000000	16.167000	17.792000	29.916000	0.012450	0.081150	2.456250	2.593650	4.500000	2.425050	2.668800	4.487400
AM4A-96000-64-0	1	PASS	15.542000	17.250000	29.542000	16.542000	18.291000	28.333000	0.143700	0.143700	2.331300	2.587500	4.431300	2.481300	2.743650	4.249950
marginal-AM4A-96000-64-0	1	PASS	15.542000	17.583000	38.250000	16.292000	18.625000	44.166000	0.112650	0.162600	2.331300	2.637450	5.737500	2.443800	2.793750	6.624900
AM4B-96000-64-0	1	PASS	15.958000	17.333000	29.125000	16.459000	18.375000	44.292000	0.075150	0.156150	2.393700	2.599950	4.368750	2.468850	2.756250	6.643800
marginal-AM4B-96000-64-0	1	PASS	15.625000	17.250000	36.750000	16.729500	18.250000	46.416000	0.162450	0.156150	2.343750	2.587500	5.512500	2.509425	2.737500	6.962400
AN0A-96000-64-1	1	PASS	29.250000	33.375000	81.500000	29.375000	33.625000	58.916000	0.024900	0.000000	4.387500	5.006250	12.225000	4.406250	5.043750	8.837400
AM1A-96000-64-1	1	PASS	28.812500	32.250000	49.375000	29.167000	32.750000	57.250000	0.056100	0.075000	4.321875	4.837500	7.406250	4.375050	4.912500	8.587500
AM1B-96000-64-1	1	PASS	28.708000	32.583000	66.708000	29.125000	32.833000	58.416000	0.056250	0.056250	4.306200	4.887450	10.006200	4.368750	4.924950	8.762400
AM4A-96000-64-1	1	PASS	28.833000	32.500000	66.291000	29.834000	33.542000	121.625000	0.181200	0.206400	4.324950	4.875000	9.943650	4.475100	5.031300	18.243750
marginal-AM4A-96000-64-1	1	PASS	28.625000	32.292000	51.916000	30.042000	33.541000	64.583000	0.218700	0.187350	4.293750	4.843800	7.787400	4.506300	5.031150	9.687450
AM4B-96000-64-1	1	PASS	28.709000	33.500000	54.875000	29.791000	34.083000	60.708000	0.174900	0.187350	4.306350	5.025000	8.231250	4.468650	5.112450	9.106200
marginal-AM4B-96000-64-1	1	PASS	28.979500	32.125000	57.541000	30.062500	33.583000	58.166000	0.187575	0.212400	4.346925	4.818750	8.631150	4.509375	5.037450	8.724900
AN0A-96000-512-0	1	PASS	95.417000	103.500000	163.750000	96.750000	103.417000	157.625000	0.007416	0.006262	1.789069	1.940625	3.070312	1.814062	1.939069	2.955469
AM1A-96000-512-0	1	PASS	94.375000	101.708000	131.333000	96.916000	104.375000	222.167000	0.050372	0.065644	1.769531	1.907025	2.462494	1.817175	1.957031	4.165631
AM1B-96000-512-0	1	PASS	95.062000	101.250000	142.500000	99.000000	105.250000	184.458000	0.057422	0.075000	1.782412	1.898438	2.671875	1.856250	1.973437	3.458588
AM4A-96000-512-0	1	PASS	93.645500	101.750000	152.459000	100.666000	109.833000	154.834000	0.141797	0.160163	1.755853	1.907812	2.858606	1.887487	2.059369	2.903138
marginal-AM4A-96000-512-0	1	PASS	95.458000	101.875000	176.209000	102.625000	109.125000	150.958000	0.135553	0.136725	1.789837	1.910156	3.303919	1.924219	2.046094	2.830462
AM4B-96000-512-0	1	PASS	94.854500	101.042000	146.541000	103.500000	109.584000	146.916000	0.178509	0.160163	1.778522	1.894537	2.747644	1.940625	2.054700	2.754675
marginal-AM4B-96000-512-0	1	PASS	93.458000	101.917000	129.667000	101.604000	109.541000	223.792000	0.157031	0.131250	1.752338	1.910944	2.431256	1.905075	2.053894	4.196100
AN0A-96000-512-1	1	PASS	200.750000	220.833000	421.792000	201.125000	220.500000	281.208000	0.009759	-0.002363	3.764063	4.140619	7.908600	3.771094	4.134375	5.272650
AM1A-96000-512-1	1	PASS	197.146000	216.500000	329.833000	200.833000	220.750000	306.708000	0.062109	0.060150	3.696487	4.059375	6.184369	3.765619	4.139062	5.750775
AM1B-96000-512-1	1	PASS	196.875000	217.333000	283.958000	200.042000	222.541000	290.833000	0.047644	0.080475	3.691406	4.074994	5.324213	3.750787	4.172644	5.453119
AM4A-96000-512-1	1	PASS	197.187500	216.292000	285.750000	206.750000	226.833000	313.416000	0.179297	0.197644	3.697266	4.055475	5.357812	3.876562	4.253119	5.876550
marginal-AM4A-96000-512-1	1	PASS	197.167000	215.708000	322.583000	207.209000	226.584000	431.667000	0.190238	0.205481	3.696881	4.044525	6.048431	3.885169	4.248450	8.093756
AM4B-96000-512-1	1	PASS	195.958500	216.333000	287.750000	206.416500	226.291000	295.500000	0.185147	0.173419	3.674222	4.056244	5.395313	3.870309	4.242956	5.540625
marginal-AM4B-96000-512-1	1	PASS	197.250000	216.500000	341.916000	207.292000	225.875000	290.584000	0.186731	0.201563	3.698437	4.059375	6.410925	3.886725	4.235156	5.448450
```

</details>

Aucune publication, aucune installation. Le verrou reste au § 15. T2 peut commencer.

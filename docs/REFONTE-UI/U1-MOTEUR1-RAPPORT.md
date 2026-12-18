# U1 · Lot moteur 1 · Huit observations du son joué

Les huit observations suivent le son joué. Sur les 216 essais, le son et le délai sont restés identiques, et les 480 mesures de charge respectent les limites.

18 décembre 2026 · [Consigne](CONSIGNE-CODEX-U1-MOTEUR1-CODE.md) · [Dossier](U1-MOTEUR1-DOSSIER.md) · [Décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) · Branche `feature/arch-g4-full-development`

## Version mesurée

| Élément | Empreinte Git |
|---|---|
| Commit commun aux deux campagnes | `ef325900cc67f7accfad042161933c95ca3c2e65` |
| Arbre source du candidat | `54b55c093025aecf7c56c5eb17682e9c9fcbb6f7` |
| Référence du § 12 | `d1f7f359bf415ade71debae4099a4f5a0cb0eb84` |
| Arbre source de référence | `6ccf720cbe47854663e5d57e7118642a1a1862bf` |
| Plugin commun | `c2086c9fe2556532861b8a1a475095006c0ab23c` |
| Interface commune | `6ee716cd63085e2dd2a9a09c955a4a46dc0de125` |

## Banc autonome sur Mac · 16/16, sortie 0

[Journal et sept paires par essai](U1-MOTEUR1-PREUVES/Lot-ef325900.txt) · [433 paires d’empreintes](U1-MOTEUR1-PREUVES/Lot-ef325900-empreintes.tsv) · [480 essais détaillés](U1-MOTEUR1-PREUVES/Lot-ef325900-cpu.tsv)

Deux exports propres, Release arm64, du 18 décembre à 12 h 46 min 28 s à 13 h 17 min 17 s, soit environ 30 min 49 s d’après les dates du journal. Les deux compilations emploient les mêmes pilotes de comparaison. Aucune divergence de son, de retard ou d’état sur ce corpus. Les empreintes des fichiers ont été relues des deux côtés.

| Contrôle | Verdict | Détail |
|---|---|---|
| U1M-P3 | PASS 168/168 | 3 440 640 dates natives, 2 985 168 fenêtres compensées, 92 340 dates dans le moteur. |
| U1M-X4 | PASS 24/24 | 196 608 dates et 2/2 extrêmes de balance. |
| U1M-R6 | PASS 192 000/192 000 | 1 152 000 valeurs des trois suiveurs. |
| U1M-W6 | PASS 60/60 | 128/128 lectures de synchro, 128/128 poids, banque 2/2. |
| U1M-Z3 | PASS 80/80 | 160/160 doses. |
| U1M-L4 | PASS 12/12 | 2 304 000 dates et 12/12 réouvertures. |
| U1M-R2 | PASS 800/800 | Deux états initiaux, 400 renouvellements par générateur à 100 Hz, nouvelle graine et deux vitesses variables. |
| U1M-R4 | PASS 192 000/192 000 | Deux coordonnées de Lorenz, changement de vitesse et de graine. Profil commun sur 240 001 dates, plus 192 000 avec suiveurs actifs. |
| U1M-PERIM | PASS 12/12 | 2/2 arbres de référence, six fichiers moteur et six fichiers nouveaux de test depuis `af33a8a9`. |
| U1M-SON | PASS 216/216 | Stéréo et latence identiques bit à bit. 18 scènes × 3 fréquences × 2 blocs × 2 qualités, dont 108 ON et 108 OFF par version. |
| U1M-ETAT | PASS 864/864 | Projet et preset, avant et après lecture, réécriture, refus, état modifié et libellé d’annulation. Captures D2 et S2 présentes dans 12 scènes par version. |
| U1M-REG | PASS 782/782 | Registre identique, six préfixes et deux générations contrôlés. |
| U1M-RT | PASS 1 952/1 952 | 5/5 catégories témoins détectées. Aucun appel interdit intercepté pendant le traitement. |
| U1M-FILE | PASS 90/90 | Deux instances, 576 000 dates à 30 Hz, quatre pertes provoquées toutes signalées. |
| U1M-FERME | PASS 256/256 | 16 profils × 16 cas sans demande active. Aucun dépôt sur 960/960 blocs de contrôle après arrêt. |
| U1M-CPU | PASS 480/480 | 30 profils × 16 cas, tous valides au premier essai. Les deux témoins ralentis ont été refusés comme prévu. |

## Temps de traitement

Pour chaque profil et charge, huit cas couvrent Init et Cross Metal, 48 et 96 kHz, blocs de 64 et 512. La colonne donne le plus grand écart apparié en points de temps de bloc, suivi entre parenthèses de son équivalent en µs. Chaque colonne choisit son maximum séparément. Le [tableau complet](U1-MOTEUR1-PREUVES/Lot-ef325900-cpu.tsv) indique les temps absolus, écarts, durées et empreintes de signal par configuration. Les écarts en µs sont calculés sur les sept paires en demi-nanosecondes. Les limites s’appliquent avant arrondi.

| Profil | À vide médiane | À vide 95e | En charge médiane | En charge 95e |
|---|---:|---:|---:|---:|
| Limite en points | +0,5 | +1 | +2 | +5 |
| WT | 0,100013 (5,3340) | 0,103125 (5,5000) | 0,093759 (5,0005) | 0,100050 (0,6670) |
| FM | 0,118650 (0,7910) | 0,143700 (0,9580) | 0,087450 (0,5830) | 0,099900 (0,6660) |
| GLOBAL | 0,125784 (6,7085) | 0,139088 (7,4180) | 0,111713 (5,9580) | 0,118650 (0,7910) |
| fermé | 0,056400 (0,3760) | 0,060937 (3,2500) | 0,073041 (3,8955) | 0,056250 (0,3750) |
| ouvert | 0,054291 (2,8955) | 0,068700 (0,4580) | 0,048441 (2,5835) | 0,060937 (3,2500) |
| après-WT | 0,055481 (2,9590) | 0,051562 (2,7500) | 0,050100 (0,3340) | 0,059362 (3,1660) |
| après-FM | 0,060937 (3,2500) | 0,068738 (3,6660) | 0,087506 (4,6670) | 0,062400 (0,4160) |
| après-GLOBAL | 0,052331 (2,7910) | 0,050794 (2,7090) | 0,071081 (3,7910) | 0,065644 (3,5010) |
| X4 | 0,118650 (0,7910) | 0,150000 (1,0000) | 0,078506 (4,1870) | 0,092963 (4,9580) |
| R6 | 0,112500 (6,0000) | 0,089850 (4,7920) | 0,096881 (5,1670) | 0,106200 (0,7080) |
| après-X4 | 0,056250 (0,3750) | 0,058575 (3,1240) | 0,060937 (3,2500) | 0,056250 (0,3750) |
| après-R6 | 0,051966 (2,7715) | 0,059381 (3,1670) | 0,056250 (0,3750) | 0,075000 (0,5000) |
| W6 | 0,068700 (0,4580) | 0,072675 (3,8760) | 0,053512 (2,8540) | 0,057806 (3,0830) |
| Z3 | 0,048431 (2,5830) | 0,053906 (2,8750) | 0,073444 (3,9170) | 0,068756 (3,6670) |
| après-W6 | 0,056400 (0,3760) | 0,056250 (3,0000) | 0,056250 (0,3750) | 0,068700 (0,4580) |
| après-Z3 | 0,056250 (0,3750) | 0,062512 (3,3340) | 0,049950 (0,3330) | 0,056250 (0,3750) |
| LFO1 | 0,093675 (0,6245) | 0,100781 (5,3750) | 0,104681 (5,5830) | 0,103913 (5,5420) |
| après-LFO1 | 0,046088 (2,4580) | 0,056250 (0,3750) | 0,056259 (3,0005) | 0,065625 (3,5000) |
| LFO2 | 0,100050 (0,6670) | 0,106350 (0,7090) | 0,099900 (0,6660) | 0,106200 (0,7080) |
| après-LFO2 | 0,052350 (2,7920) | 0,066394 (3,5410) | 0,058978 (3,1455) | 0,074850 (0,4990) |
| LFO3 | 0,096863 (5,1660) | 0,099900 (0,6660) | 0,106256 (5,6670) | 0,102356 (5,4590) |
| après-LFO3 | 0,056400 (0,3760) | 0,056250 (0,3750) | 0,043950 (0,2930) | 0,056100 (0,3740) |
| LFO4 | 0,112500 (0,7500) | 0,106350 (0,7090) | 0,084394 (4,5010) | 0,085144 (4,5410) |
| après-LFO4 | 0,081638 (4,3540) | 0,062400 (0,4160) | 0,062400 (0,4160) | 0,068700 (0,4580) |
| R2 | 0,112500 (0,7500) | 0,125100 (0,8340) | 0,099975 (0,6665) | 0,124800 (0,8320) |
| après-R2 | 0,057037 (3,0420) | 0,071869 (3,8330) | 0,066019 (3,5210) | 0,056250 (0,3750) |
| R4 | 0,088284 (4,7085) | 0,089831 (4,7910) | 0,083597 (4,4585) | 0,087450 (0,5830) |
| après-R4 | 0,062400 (0,4160) | 0,065606 (3,4990) | 0,056250 (0,3750) | 0,056250 (0,3750) |
| R2-R4-R6 | 0,131250 (0,8750) | 0,150150 (1,0010) | 0,116016 (6,1875) | 0,118800 (0,7920) |
| après-R2-R4-R6 | 0,059362 (3,1660) | 0,068700 (0,4580) | 0,043800 (0,2920) | 0,059362 (3,1660) |

Les 480 essais ont duré environ 1 698 s au total. Chacun a comparé le signal avant les sept paires alternées, avec 256 blocs de chauffe et 2 048 mesurés par série. Le juge TENSOR inchangé rapporte 6,390 s de témoin, 0 s de reprise, 10,873 s de contrôle, soit 17,263 s sur les 720 s supplémentaires autorisées. Le plus grand écart en charge au 95e centile est celui de R2 sur Cross Metal à 96 kHz par blocs de 64, à +0,124800 point.

## Mémoire et chemin audio

Réserve fixe par instance de 1 097 728 octets (1 072 Kio pour un plafond de 1 080 Kio). Les 256 paquets contiennent 1 Mio de valeurs, 16 Kio d’en-têtes et 32 Kio d’événements. W6 et Z3 réutilisent le début des mêmes emplacements avec 64 instantanés au plus. Les points bornés sont accompagnés des métadonnées de banque. Le canal lui-même occupe 96 octets hors réserve. Les champs privés supplémentaires de Engine représentent environ 520 octets par calcul d’alignement arm64 (dates, sélection, déclenchement, quatre événements, coordonnées, un instantané et deux origines). Ces valeurs décrivent les structures, sans les frais de l’allocateur ni l’historique du futur lecteur.

Un lecteur, un écrivain. Les demandes sont lues une fois par bloc. La saturation rejette un paquet entier et avance le numéro de séquence. Sur 260 paquets sans lecture, les quatre pertes sont visibles. Après fermeture, le moteur conserve la lecture de commande, les branchements et le suivi de date. Aucune réserve supplémentaire par vue.

Revue depuis `process` des seuls ajouts. La réservation a lieu dans `prepare`. Les prises copient des valeurs et des données bornées, sans transfert de propriété, attente, verrou ou entrée/sortie. Les atomiques du canal sont sans verrou sur cette cible. Le banc intercepte les appels directs de l’exécutable et du cœur lié statiquement à new/delete, pthread_mutex_lock, os_unfair_lock_lock, usleep, read et write. Il inclut les changements de banque et les demandes concurrentes. Il ne couvre pas les appels internes des bibliothèques système. Aucune exécution RTSan revendiquée.

## Fonctions modifiées dans source/

- `engine/Chain.h` et `engine/Chain.cpp` ajoutent la destination facultative de ChainContext, les trames et retards, et les relevés dans `ProcessingChain::process`.
- `engine/Telemetry.h` ajoute le canal indépendant, ses paquets, événements et instantanés. Les anciennes publications restent intactes.
- `engine/Engine.h` et `engine/Engine.cpp` ajoutent les champs privés et `openObservation`, `invalidateObservation`, `closeObservation`. Réserve, ruptures et dates dans `prepare`, `setSeed`, `setBankImmediate`, `process`, `processChunk`, `renderSegment` et `purgeStates`. Prises dans `tick`, `evaluateNetwork`, `spectralUpdate`, `readWt`, `triggerVoice` et `updateSources`. Le retour d’export passe par les chemins existants. `resetAfterRender` et le calcul du gain restent intacts.
- `dsp/ModSources.h` expose le facteur et le maintien dans `LfoShaper::process`, le renouvellement dans `RandomSource::next`, le couple par `pair` et les coordonnées par `Chaos::x` et `Chaos::z`.

Les [six fichiers de banc](../../tests/u1-moteur1/) sont isolés des bancs historiques. Seules les lectures existantes de `TensorTestAccess::bridge` vérifient l’activité de TENSOR hors chronométrage. La télémétrie fournit les huit observations. Aucun changement de plugin, d’interface, d’outil, de barrière, de seuil, de test historique ou de workflow.

## Passage Mac · conforme au premier essai

[Registre](../TENSOR/PASSAGES-MAC/REGISTRE.md) · [Résultats](../TENSOR/PASSAGES-MAC/ef325900-1/resultats.txt) · [Temps historiques](../TENSOR/PASSAGES-MAC/ef325900-1/cpu.txt) · [Empreintes](../TENSOR/PASSAGES-MAC/ef325900-1/empreintes.txt) · [Machine](../TENSOR/PASSAGES-MAC/ef325900-1/machine.txt)

Le 18 décembre à 13 h 17 min 35 s, après la fin du banc autonome, `tools/passage-mac/passage-mac.sh` a exporté le même SHA. Mac Apple M4 Max sous macOS 26.5.2, JUCE 9.0.6. Durée 1 110 s, dont 185 s pour la mesure isolée. Code 0, CONFORME. Archive privée `ef325900-1.tar.gz` conservée sur le Mac. SHA-256 relu et identique au registre, `e9eb92e5ea69ea906d53b163ee84be27e43f7624ae729ab21de754aa585edfe9`.

Dans la copie publique du relevé RP-LANG-01, le chemin personnel est intégralement retiré. Les espaces en fin de ligne ont été retirés sur neuf lignes. Toutes les lignes et tous les verdicts sont conservés. L’archive locale contient l’original intégral.

**Barrière brute en refus.** 675/675 critères présents. 647 succès et les mêmes 28 échecs que dans [le passage précédent](../TENSOR/PASSAGES-MAC/3399766d-1/resultats.txt). Les huit du cœur et les vingt du banc d’interface se répartissent en neuf échecs documentés et dix-neuf refus individuels d’interface. Aucun nouvel échec, aucune absence. Le banc d’interface a rapporté ses 340 critères. Aucun résultat n’a été retiré.

Hôte VST3 5/5, FM-INTERACTIONS 40/40, INV-01 conforme. Le bilan par famille indique TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et LOCK 3/3. T2-CPU-01, T3-CPU-01, CPU-NEG-01 et T5B-CPU-01 sont conformes, y compris les 114 688 prises hors chauffe. Aucun installateur.

## Correspondance des commits

En l’absence d’identifiants Git HTTPS, le connecteur GitHub recrée les métadonnées. Après récupération, les arbres entiers des sept étapes, les messages et l’identité de commit correspondent aux originaux. Les deux campagnes ont tourné sur le même commit local `ef325900`. Son équivalent GitHub est `537aa8b40918cdbbb1369358ad3020108c65432a`. Le commit suivant contient uniquement les documents et relevés.

| Local | GitHub | Arbre complet identique |
|---|---|---|
| `2c50bfb6` | [0b113ff8](https://github.com/Labtechno/SUBDESTRUCKT/commit/0b113ff8fb73b45ecac6064c30e4b76ef8c68aed) | `66a28bbcb9d0c4dd4a7b57965381732d1fe5f084` |
| `ca4b7b1a` | [d653d41f](https://github.com/Labtechno/SUBDESTRUCKT/commit/d653d41f6ce196cc38777428c51d4a146886d008) | `d280a4da4040f449e4b3561a35bd40b769f596a3` |
| `d33ec568` | [2fbe6342](https://github.com/Labtechno/SUBDESTRUCKT/commit/2fbe6342819a52fdc9625e4faaa8b0d44902e67e) | `99ab4b23c6eae5c2c4a273685c99cc65d04735bc` |
| `0e67e561` | [d44746fb](https://github.com/Labtechno/SUBDESTRUCKT/commit/d44746fbae52e718bf1409d65f31b7593dd360a7) | `bc78cbbfd7e01bdb41aa156428d28e2e89df4fc9` |
| `fb2ebb61` | [1b180f4f](https://github.com/Labtechno/SUBDESTRUCKT/commit/1b180f4f9ba1aa6ff40f47ac90c37ef2f6e00185) | `8b431ea3c9fb782263153c407dfc0066c2e524ee` |
| `fb2cb858` | [f6a97058](https://github.com/Labtechno/SUBDESTRUCKT/commit/f6a97058071d925eed015ada9ce89d498c06ca59) | `f5fa77bd2774fcead12289f0e7bc70c8b90eeba1` |
| `ef325900` | [537aa8b4](https://github.com/Labtechno/SUBDESTRUCKT/commit/537aa8b40918cdbbb1369358ad3020108c65432a) | `3cedeb94b6f1df92cd30c730f48dc3a71bff8fc5` |

## Décision restante

**Proposition de § 13 pour relecture.** Après décision explicite du propriétaire seulement, prendre le commit GitHub `537aa8b40918cdbbb1369358ad3020108c65432a`, équivalent du commit mesuré `ef325900`, et les arbres ci-dessus comme référence pour les six fichiers du moteur, en conservant l’origine `d1f7f359`, le plugin identique et les deux preuves de lecture seule. Aucun changement de son, de paramètre ou de format admis. Le § 12 reste en vigueur. Aucune page A0 à A7 engagée.

## Historique des étapes

### Réserve levée par le propriétaire le 18 décembre à 12 h 27

« Oui, l'autoriser (Recommandé) ». [Décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) · Le propriétaire confirme aussi « Oui, corriger les deux bancs et refaire P3 (Recommandé) ». Claude a relu P3 et l'a déclaré conforme. Le banc lit `TensorTestAccess::bridge` uniquement pour contrôler l'activité de TENSOR, après la mesure. Aucun appel à activate, replay ou supply dans les nouveaux pilotes. Les huit observations restent réservées à la télémétrie.

Le rebase sur `af33a8a9` a intégré le journal des décisions. Les trois commits de P3, `54c0f65f`, `5c5bdd28` et `db4a397a`, sont devenus respectivement `2c50bfb6`, `ca4b7b1a` et `d33ec568`. Les fichiers mesurés sont identiques. Les pièces de preuve gardent les identifiants des essais d'origine.

### Étapes après P3

Les contrôles intermédiaires comparent deux compilations indépendantes et les rendus complets du corpus étendu. Chaque pilote s'arrête sur la première différence. La campagne de charge de toutes les prises et le passage Mac sont réservés au commit complet.

- [X4 et R6](U1-MOTEUR1-PREUVES/X4-R6-0e67e561.txt) · [empreintes](U1-MOTEUR1-PREUVES/X4-R6-0e67e561-empreintes.tsv) · `0e67e561`. Les deux captures D2 du banc contiennent des impulsions, des canaux opposés puis des niveaux fixes. S2 impose un retard de 512 dates sur WT. Les témoins partent des captures d'entrée. Les quatre lois de CROSS dans les deux sens et aux trois dosages donnent 24/24, plus 2/2 extrêmes de balance. Les trois suiveurs donnent 1 152 000/1 152 000 valeurs exactes. Le banc vérifie aussi la valeur antérieure publiée pour la modulation. Rendus 108/108, états 432/432.
- [W6 et Z3](U1-MOTEUR1-PREUVES/W6-Z3-fb2ebb61.txt) · [empreintes](U1-MOTEUR1-PREUVES/W6-Z3-fb2ebb61-empreintes.tsv) · `fb2ebb61`. Une publication par bloc, y compris si le dernier segment contient la modulation. Pour W6, 60/60 positions, 128/128 lectures principales en synchronisation, 128/128 poids des deux origines spectrales et 2/2 phases du changement de banque. Pour Z3, 80/80 situations et 160/160 doses, y compris une case éteinte. Rendus 132/132, états 528/528.
- [L4](U1-MOTEUR1-PREUVES/L4-fb2cb858.txt) · [empreintes](U1-MOTEUR1-PREUVES/L4-fb2cb858-empreintes.tsv) · `fb2cb858`. Douze cas sur quatre LFO, 2 304 000 dates et 12/12 réouvertures. Rendus 180/180 et états 720/720.
- [R2 et R4](U1-MOTEUR1-PREUVES/Lot-ef325900.txt) · `ef325900`. La comparaison finale inclut les suites privées des deux générateurs, l’intégration indépendante de Lorenz, la lecture simultanée et la vérification des trois suiveurs actifs. Résultats en tête de rapport.

### Reprise P3 du 18 décembre 2026

Le propriétaire a répondu « Oui, corriger les deux bancs et refaire P3 (Recommandé) ». Le commit local `db4a397a54b36cc790c7a0915eda1fbd4933b1d7` change seulement [Cpu.cpp](../../tests/u1-moteur1/Cpu.cpp#L59) et [Render.cpp](../../tests/u1-moteur1/Render.cpp#L113). Les arbres du moteur, du plugin et de l’interface restent ceux de `5c5bdd28`. Le juge, les seuils et les budgets sont inchangés.

Après le chargement du son, les deux pilotes reprennent l'état installé, y ajoutent la mémoire et l'interrupteur TENSOR prévus, puis chargent ce projet avec `applyState`. Ils vérifient la préparation, l'interrupteur, la mémoire et les liaisons. En lecture, le banc de rendu exige la note 54 dans les scènes ON et vérifie aussi le projet réencodé. En charge, le banc CPU exige une note du motif et l'activité des quatre courbes. Ces contrôles se font hors chronométrage. Sur OFF, les pilotes vérifient l'absence d'activité du séquenceur.

La reprise sur deux copies propres a terminé avec le code 0. [Journal et séries](U1-MOTEUR1-PREUVES/P3-db4a397a.txt) · [Empreintes des rendus et états](U1-MOTEUR1-PREUVES/P3-db4a397a-empreintes.tsv) · [128 mesures et empreintes des signaux CPU](U1-MOTEUR1-PREUVES/P3-db4a397a-cpu.tsv)

| Contrôle à cette étape | Résultat de la reprise |
|---|---|
| P3 | 168/168, 3 440 640 dates natives, 2 985 168 fenêtres compensées, 92 340 dates dans le moteur. Aucun écart. |
| SON et ETAT | 84/84 rendus identiques bit à bit, dont 36 ON et 48 OFF de chaque côté. 336/336 comparaisons d'état identiques. Les 169 paires d'empreintes, registre compris, ont été revérifiées sur les fichiers. |
| REG | 782/782 paramètres, 6/6 préfixes et 2/2 générations. |
| FILE, RT et FERME | 90/90 cycles, 4/4 pertes provoquées signalées, 896/896 blocs sans appel intercepté et 5/5 catégories témoins détectées. 256/256 blocs sans publication après fermeture. Pas de RTSan. |
| CPU | 128/128 dès le premier essai, dont 48 sur les chaînes actives et 80 avec l'éditeur fermé, ouvert sans demande ou après arrêt. Les deux ralentissements volontaires ont bien été refusés. Aucun essai imprécis à reprendre. |

| Charge | Plus grand écart médian en points | Plus grand écart au 95e centile en points | Limites respectives |
|---|---:|---:|---:|
| À vide | +0,096094 | +0,112500 | +0,5 et +1 |
| En charge | +0,065606 | +0,068756 | +2 et +5 |

Chaque maximum est pris séparément. Les écarts en microsecondes du tableau détaillé proviennent des écarts appariés en points publiés à six décimales. Le juge décide avant arrondi. Le cas initialement bloqué, WT à 48 kHz, 64 échantillons, Init en charge, est conforme avec +0,018750 et +0,015600 point.

### Première tentative conservée · 5c5bdd28

Le lanceur s'est arrêté avec le code 1. Au premier essai WT, Init, 48 kHz, 64 échantillons, en charge, le pilote de la **référence** a refusé la préparation avant le premier bloc de preuve. Le candidat n'a donc pas été lancé sur ce cas. Aucun temps en charge, aucun dépassement établi, aucune reprise.

Mon erreur dans le nouveau banc concerne [Cpu.cpp, lignes 41 à 60](../../tests/u1-moteur1/Cpu.cpp#L41) et [Render.cpp, lignes 96 à 111](../../tests/u1-moteur1/Render.cpp#L96). Les deux pilotes renseignent TENSOR puis appellent `applyPresetState`. Cet appel transmet `fromPreset=true` à [applyState](../../plugin/PluginProcessor.cpp#L439). Seuls les paramètres de son sont copiés. L'image du projet TENSOR et son interrupteur restent ceux de l'instance neuve. Le message « préparation » regroupe deux vérifications. Le chemin de chargement établit à lui seul que la condition ON est fausse. Les états des scènes 1, 3 et 5 le confirment sur les deux arbres. Aucun des 36 fichiers attendus par côté ne contient de section TENSOR.

**Proposition au moment de l’arrêt.** Dans les deux pilotes uniquement, après le preset, charger le projet de test avec `applyState` comme dans [le témoin T5b](../../tests/t5b/Render.cpp#L267). Vérifier séparément la préparation, ON/OFF, la mémoire attendue, les liaisons et l'activité réelle avant de compter une scène. Garder mêmes entrées, mêmes seuils, même juge et première tentative. Refaire P3 sur les deux exports propres. La reprise autorisée figure ci-dessus.

### Première tentative · résultats partiels sur Mac Apple Silicon, Release

| Contrôle | Constat |
|---|---|
| P3, valeurs et retards | 168/168 cas sur WT, FM, GLOBAL, PRE et POST. 3 440 640 dates natives, 2 985 168 fenêtres compensées et 92 340 dates dans le moteur. Aucun écart détecté, double retard de 8 192 inclus. |
| SON et ETAT | 84/84 paires de rendus identiques bit à bit, 336/336 comparaisons d'état identiques pour les entrées effectivement jouées. Couverture incomplète pour les 36 rendus ON et les 144 comparaisons associées. Aucun verdict global. |
| REG | 782/782, six préfixes et deux générations contrôlés. |
| FILE | 90/90 cycles, 576 000 dates à 30 Hz, 4/4 pertes provoquées signalées. Réserve P3 de 1 064 960 octets, dont 16 384 d'en-têtes, plus 96 octets pour le canal hors réserve. |
| RT et FERME | 896/896 blocs sans appel intercepté, cinq catégories témoins détectées. Portée limitée aux interceptions du banc, sans RTSan. 256/256 blocs sans publication après arrêt. Coût de fermeture non mesuré. |
| CPU | Le témoin ralenti a été refusé comme prévu 2/2. Un seul des 128 cas P3 jugé. WT, Init, 48 kHz, 64 à vide, sept paires conformes. Médiane 14,209 → 14,417 µs, 95e centile 15,916 → 16,167 µs. Écarts appariés de +0,015675 point chacun, soit +0,209 µs chacun. Limites respectives +0,5 et +1 point. Deuxième cas en échec technique. |

### Périmètre de la première tentative de P3

Base documentaire `3a9f157d`. Les six fichiers de banc et les seize critères ont été déposés localement avant la première prise dans `54c0f65f`. Candidat local `5c5bdd28ff2296813c6fb58874bce610d40812db`, arbre source `4368ab63766fe6b64b59892587a7d3acc0a01531`. Référence `d1f7f359bf415ade71debae4099a4f5a0cb0eb84`, arbre source `6ccf720cbe47854663e5d57e7118642a1a1862bf`. Arbre plugin commun `c2086c9fe2556532861b8a1a475095006c0ab23c`. Arbre ui commun `6ee716cd63085e2dd2a9a09c955a4a46dc0de125`.

Sous `source/engine/`, seuls `Chain.h` et `Chain.cpp` (contexte et relevé dans `ProcessingChain::process`), `Telemetry.h` (canal indépendant), `Engine.h` et `Engine.cpp` ont changé. Dans Engine, les interventions concernent `prepare`, `setSeed`, `setBankImmediate`, `process`, `renderSegment`, `tick`, `purgeStates` et les trois auxiliaires d'ouverture, d'invalidation et de clôture. Aucun changement de page, plugin, test historique, seuil ou verrou.

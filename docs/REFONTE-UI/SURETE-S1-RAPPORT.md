# RAPPORT POUR CLAUDE

## Complément du 20 décembre 2026 à 9 h 15 · preuves autonomes refaites

La reconstruction confirme SUR-INIT et SUR-ETAT sur les deux produits d’origine. Le passage 9ddc1955-1 reste celui de S1.

Décision du propriétaire « Oui, corriger et enchaîner (Recommandé) », journal 1d2cb479. Après le rebase demandé, 53e91901 diffère de 9ddc1955 par le seul journal. Déclaration dans les deux registres avant reconstruction. La seule correction du banc, ligne 272 de `tests/surete/Etat.cpp`, remplace `p->prepareToPlay(48000,maximum);` par `p->prepareToPlay(48000,64);`. Le traitement VST3 demeure inchangé. SHA-256 du fichier commun corrigé `38c6a63cf140e1f3e77d30b483e177535484c17dc266ae828b31c4801eb0816c`.

Exports privés indépendants de 63bdc55e et 9ddc1955, répertoires de compilation neufs, Release arm64. Chaque date vérifiée est postérieure à la correction et au début de la reconstruction à 9 h 09 min 16 s, heure du Mac. Même témoin CPU historique t2_cpu des deux côtés. Les quatre exécutables issus d’Etat.cpp sont distincts.

| Produit | Exécutable | 20 décembre | SHA-256 |
|---|---|---|---|
| 63bdc55e | surete_Etat | 09 h 10 min 16 s | `4913f1466bb966ca6781d2f3d55739c0cf64f4d025873b9b20488b324aa9e7b2` |
| 63bdc55e | surete_host | 09 h 09 min 42 s | `7d1624cf2af3a8204804bf305fbed9685da13b960387b101e00fa43f51a71cda` |
| 63bdc55e | surete_Audio | 09 h 10 min 16 s | `9de4fd42e8d0edbedfd09fec3a2c93fe45fdee8da3db0a3d5b85c31b8d1ca963` |
| 63bdc55e | surete_TempsReel | 09 h 10 min 16 s | `a4b0b0ec98e100f7e5cf266840547a6905990c8400b83178cb2659f1c362b557` |
| 63bdc55e | surete_CPU | 09 h 10 min 16 s | `2e061281efa84c428f7ed6e6b6c810520abae02ea090cf586fc94acc0e86a199` |
| 63bdc55e | t2_render | 09 h 10 min 16 s | `d0e929386267c54358661eab4321adcd85b2431c7c5fd7b4e7d7e2726f607a84` |
| 63bdc55e | t2_cpu | 09 h 09 min 37 s | `0d8546284f8a440d9454af32e66339111e747984c6467ef6968f3afe64cdf7af` |
| 63bdc55e | SUBDESTRUCKT | 09 h 10 min 20 s | `281ba1d14aea19d16cdccd7e66c56d9be030431ac51f36f5e80bf897c1fd7b07` |
| 9ddc1955 | surete_Etat | 09 h 11 min 19 s | `aae6c92e1f7c35f920c3a4d5c571f1cccc3f27d0713d49dce4a0cc837513a976` |
| 9ddc1955 | surete_host | 09 h 10 min 47 s | `95bf776400bc8717c2549be3ae8a7b724f0b633b2a931e4728396e2ad5e525a7` |
| 9ddc1955 | surete_Audio | 09 h 11 min 19 s | `33b55cafa17a5dc33ae0a7fae4b516294a269194ba85ba2c59eabb5efeedc9db` |
| 9ddc1955 | surete_TempsReel | 09 h 11 min 19 s | `a212c6e4c380617874d2a9ea456a31f518fa74bc4e07387e47ad7f4321b00304` |
| 9ddc1955 | surete_CPU | 09 h 11 min 19 s | `582df271df95f719b86669c04709a0a5cf62b85998ce32d53e4ed0d1d0c5d477` |
| 9ddc1955 | t2_render | 09 h 11 min 48 s | `4a76f02e588f9a96dad52499837ee8e7bb62f761e332aafea1a00105925a41fe` |
| 9ddc1955 | t2_cpu | 09 h 10 min 41 s | `0d8546284f8a440d9454af32e66339111e747984c6467ef6968f3afe64cdf7af` |
| 9ddc1955 | SUBDESTRUCKT | 09 h 11 min 23 s | `92cbb40ff69f2dab7209c99b510792469b93a487f201c548058b4ba20ad65a09` |

**Nouvelle exécution de 9 h 11 min 58 s à 9 h 12 min 22 s.** 33 acceptations et 96 refus par produit. Création et Init d’usine propres. Après Ring Destroyer puis Init direct, identité effacée et état modifié, LIMITER à 0 en référence et à 1 sur S1. Identité intégrale des encodages à réglage égal, SHA-256 `09d09b2eaaf705ff56fe4b9529106a836f908c3445c0b17a8ebf6680770b4488`. Registre hébergé identique `bb10ae04d13e42e3936c62fa3eee6b37f8a325acf205fe75c3ffe3df8128374a`. Les 84 rendus du corpus, 96 cas complémentaires et 8 rendus hébergés reproduisent les 188 lignes de samples.txt à l’octet près, SHA-256 `6a5ebbc848333e229d0d03f9e63ce24e4263c73b2509879509ad250bb69ce560`. SUR-GARDE à zéro écart et SUR-RT à zéro appel interdit sur les 22 056 blocs de chaque version.

**Nouvelle série CPU de 9 h 12 min 30 s à 9 h 15 min 09 s.** 44 essais dont 0 invalides. Les 44 premiers résultats valides sont conformes. Maxima des écarts appariés en points de temps de bloc, par colonne.

| Série | Cas | Médiane | 95e centile |
|---|---:|---:|---:|
| OFF à vide | 8 | 0,018750 | 0,025050 |
| OFF en charge | 8 | 0,007425 | 0,006300 |
| ON à vide | 8 | 0,012600 | 0,012450 |
| ON en charge | 8 | 0,018750 | 0,037350 |
| Surcharge | 8 | 0,006300 | 0,024900 |
| Démarrage ON contre OFF | 4 | 0,010158 | 0,009375 |

### Historique de l’arrêt avant cette correction

> **Rectificatif du 20 décembre à la reprise de S2.** Le [passage Mac officiel](../TENSOR/PASSAGES-MAC/9ddc1955-1/resultats.txt) est conforme. Je retire la validation autonome de SUR-INIT et SUR-ETAT sur les sources du commit 9ddc1955. J’ai relancé ces contrôles avec les exécutables de 7 h 21 et 7 h 22, antérieurs à ma modification du fichier commun Etat.cpp. Sa variante hors VST3 ne compile plus à la ligne 272. Le résultat du VST3 hébergé, recompilé à 8 h 12, reste distinct. Voir le [rapport d’arrêt S2](SURETE-S2-RAPPORT.md).

## Rapport initial

S1 protège les crêtes en sortie, active LIMITER pour les nouveaux sons et conserve le réglage des sons enregistrés.

## Livraison locale

Commit `9ddc1955524f5306eaca0cc33d331d5935fdbf86` sur `feature/arch-g4-full-development`. [Passage Mac 9ddc1955-1](../TENSOR/PASSAGES-MAC/9ddc1955-1/resultats.txt). CONFORME dès le premier passage en 1 277 s. Les 705 verdicts sont identiques à eb719aa5-1, dont 686 PASS et les mêmes 19 FAIL historiques. Zéro absence, zéro nouvel échec. Archive privée vérifiée. Deux chemins personnels sont masqués dans la copie documentaire et les blancs de fin de ligne retirés. Aucun témoin remplacé. Aucun changement dans `source/`, `ui/`, les listes de résultats, le lanceur, la barrière ou le verrou § 14. Arbre `plugin/` du commit `090959b807457a662eb0247ac22d3f239c0822c9`. Aucune publication ou installation.

## Diagnostic du VST3 hébergé

Décision du 20 décembre vers 8 h 10, « Diagnostic, piste lecture d'abord (Recommandé) ». Déclaration dans les deux registres avant mesure. Le premier échec est conservé. Le facteur déterminant est **la préparation après le chargement du preset**. Le banc initial préparait Init puis chargeait Ring Destroyer à chaud. Le pilote direct chargeait Ring Destroyer avant préparation. Lors de la préparation, le processeur installe immédiatement les paramètres, la banque, la topologie et la matrice. Une restauration à chaud n’emprunte pas ce même chemin.

Essai sur 15 360 trames à 48 kHz, blocs de 64, vélocité 100, note 60 à la trame 17. LIMITER OFF, CEILING automatisé à −6 dB, gain −6 dB, latence 0, TENSOR OFF. Les quatre états relus après traitement sont identiques. La lecture B à 120 BPM a fourni 240 positions par essai. La scène A du pilote historique ne joue aucune note. Dans les rendus ordinaires B, C et D du pilote, les notes viennent du clavier MIDI du banc.

| Préparation | Transport | Crête 63bdc55e | Trame G | Crête S1 |
|---|---|---:|---:|---:|
| À chaud | absent | 0,753997684 | 633 | 0,753997684 |
| À chaud | lecture B | 0,753997684 | 633 | 0,753997684 |
| Refaite après chargement | lecture B | 2,087711334 | 247 | 0,998753786 |
| Refaite après chargement | absent | 2,087711334 | 247 | 0,998753786 |

À préparation constante, le transport seul ne change aucun mot. À transport constant, seule la nouvelle préparation restaure la surcharge. Elle reproduit le fichier direct de référence jusqu’à la trame 4 094 incluse, juste avant la deuxième note du pilote direct. Aucune variation de la taille des blocs nécessaire. Les deux essais en surcharge modifient chacun 236 mots par canal dès la trame 155. Les huit rendus hébergés, quatre parcours sur OFF et quatre sur ON, sont conformes au mot près. Le parcours à chaud conserve l’automation, l’isolation, la réouverture et les deux états. Le VST3 testé est privé. L’essai Reason du propriétaire reste à faire.

## Contrôles de S1

- **SUR-PERIM, SUR-INIT, SUR-ETAT.** Métadonnées, paramètres, conversions et états encodés à réglage égal vérifiés. Fichier commun SHA-256 `09d09b2eaaf705ff56fe4b9529106a836f908c3445c0b17a8ebf6680770b4488`. Par version, 33 cas v1 à v10 et 96 refus atomiques. L’Init direct préserve le témoin de modification historique. La création et l’Init d’usine sont propres.
- **SUR-SON, SUR-GARDE, SUR-CHAINE.** 84 rendus sur sept presets, 21 067 200 valeurs de canal. 96 rendus complémentaires en direct et en export, Init ON ou restauré OFF, quatre plafonds et une modulation, PANIC et latences. Fonction de transfert sur 1 000 010 amplitudes, deux signes et deux canaux, écart maximal nul. Contrôles des non-finis, des zéros signés et des voisins du seuil. Borne binaire `3f7fb497`, soit 0,9988493323326111. Elle concerne les échantillons de sortie du plugin.
- **SUR-RT.** 22 056 blocs, deux instances, avec et sans éditeur, direct et export, 1 à 257 trames pour 64 préparées. Les interceptions des appels directs du banc ne relèvent aucune allocation, libération, prise de verrou, attente ou entrée-sortie surveillée. Les appels internes des bibliothèques système ne sont pas instrumentés.
- **SUR-CPU.** 44 premiers essais valides, aucune reprise, 7 paires alternées × 2 048 blocs après 256 de chauffe. Témoin ralenti refusé à vide et en charge. Maxima des écarts appariés en points de temps de bloc, calculés séparément par colonne.

| Série | Cas | Médiane | 95e centile |
|---|---:|---:|---:|
| OFF à vide | 8 | +0,007819 | +0,093750 |
| OFF en charge | 8 | +0,006300 | 0,000000 |
| ON à vide | 8 | +0,037500 | +0,071925 |
| ON en charge | 8 | +0,017953 | +0,187500 |
| Surcharge | 8 | +0,021900 | +0,160931 |
| Démarrage neuf ON contre OFF | 4 | +0,025050 | +0,168750 |

## Intégrité et crêtes

SHA-256 de `plugin/PluginProcessor.cpp` dans le commit 9ddc1955 et de la copie privée dont on retire uniquement l’inclusion du collecteur et l’appel de lecture. Concordance vérifiée dans la configuration officielle et par extraction séparée.

| Objet | SHA-256 |
|---|---|
| Commit S1 | `3a2c625c39e1997dff20c14e0d62dc4ff42fe5a374adbc7a8b7fe3e0b31606c7` |
| Copie privée restaurée | `3a2c625c39e1997dff20c14e0d62dc4ff42fe5a374adbc7a8b7fe3e0b31606c7` |

Les six contrôles T2-R1-01, T3-R1-01, T5-R1-01, T5B-DEFAULT-01, T5B-ON-01 et T5B-OFF-01 passent. Sur 927 comparaisons, identité intégrale du signal avant protection, de la latence et des traces, puis égalité exacte des deux sorties avec la courbe indépendante. Les altérations d’un bit sont refusées. Les quatre relevés officiels sont identiques aux fichiers préparatoires, avec les SHA-256 `228275efcb7bcc47df8f1ddf90358f14689e5d91156c71307d967243b00f10ca` pour T2, T3 et T5 puis `88f77734eaeaedb6ce1bfeea64ef7901e67d4ad0d1e9632f5cce9d7c31160ca5` pour T5b. L’archive privée du [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md) conserve les empreintes des rendus.

Seul **Ring Destroyer** change dans le corpus historique. Écouter l’attaque de B, puis la boucle de C et le rendu hors ligne de D. Maxima absolus avant → après sur les deux canaux et les trois fréquences.

| Scène | Repère | Série principale | T5b OFF |
|---|---|---:|---:|
| A | Sans note, silence attendu | 0.000000000 → 0.000000000 | 0.000000000 → 0.000000000 |
| B | Lecture continue, attaque des notes 60 et 67 | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |
| C | Boucle, changement de tempo et PANIC manuel | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |
| D | Export puis arrêt du transport | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |

Série principale, 5 490 dépassements et autant de mots modifiés. T5b OFF, 5 988 dépassements et 5 982 mots modifiés. Six mots retrouvent leur valeur par arrondi. Les 48 lignes de mesures par fréquence et canal, avec les premiers écarts, restent dans le relevé détaillé ci-dessous.

## Adaptations soumises à relecture

Les six comparaisons et les attentes initiales T5B-REG-01 et T5B-R2-01 suivent le plan complété. T3-R2-01 a été autorisé séparément dans `25ca0cec`, T5-BIND-01 dans `e53b7c1a`, SUR-INIT dans `8300e4d3` et le diagnostic hébergé par la réponse relayée de 8 h 10. Tous déclarés avant mesure. Aucun cas supplémentaire sous la règle de nuit. T5-BIND-01 retrouve les 79 787 040 pixels d’origine. Les premiers échecs et les demandes désormais résolues sont conservés dans l’historique.

<details>
<summary>Relevés détaillés et rapports d’arrêt successifs, décisions acquises</summary>

# RAPPORT POUR CLAUDE

S1 est arrêté. Le VST3 historique hébergé produit du son, mais la scène du nouveau banc ne démontre pas la surcharge exigée sur OFF.

## Décision demandée le 20 décembre 2026

Autoriser un diagnostic dans le seul banc [tests/surete/Etat.cpp](../../tests/surete/Etat.cpp#L95), sans changer le produit ni abaisser la moindre exigence.

- Journaliser la crête et sa trame avant l’assertion, les réglages réellement relus, la préparation, le transport et la latence. Conserver le premier échec et reproduire le parcours actuel sur la référence.
- Isoler d’abord l’ordre de préparation, un facteur à la fois sur la référence, à son, gain, note et événements identiques. Comparer le chargement à chaud et le même chargement suivi d’une nouvelle préparation avant la note. Si nécessaire, isoler ensuite le transport et la taille des blocs en reprenant la scène B. Ne déduire aucune cause du seul succès d’un second rendu.
- Si la préparation seule explique l’écart, conserver le parcours à chaud pour l’automation, l’isolation et la réouverture, et ajouter la preuve de surcharge dans les conditions identiques établies des deux côtés. Exiger une crête strictement supérieure à 1 en référence et la sortie S1 conforme à la courbe sur les mêmes échantillons, sous la borne exacte. Garder les réglages et témoins. Déclarer avant mesure. En cas de cause non établie ou d’autre écart, arrêt.

## Premier échec du VST3 hébergé

Exécutable privé `surete_host`, export de `63bdc55eb94fc5fdaa8e1db4b3a09ae9a5ad2cca`, sortie 1. Le candidat S1 n’a pas été exécuté dans ce contrôle. Deux instances sans éditeur, préparation à 48 kHz par 64, un bloc préalable sur la première, chargement de Ring Destroyer, LIMITER à OFF, CEILING automatisé à −6 dB, note 60 de vélocité 100 à la trame 17. Maximum des deux canaux sur 240 blocs, soit 15 360 trames.

La ligne 105 a vérifié OFF, −6 dB et une crête positive. La ligne 106 a échoué sur la branche de référence.

```cpp
if (!bit) REQUIRE(initial ? peak<=0.9988493323326111f && peak>0.988553f : peak>1);
```

La seule conclusion chiffrée possible est **0 < crête ≤ 1**. J’ai placé l’impression de la valeur après l’assertion, à la ligne 115. La valeur précise manque. Les vérifications suivantes, dont la réouverture et le second état ON dans ce banc, ne sont pas acquises. La règle de nuit ne s’applique pas à cette référence qui démarre sur OFF.

**Comparaison avec les fichiers déjà produits.** Le rendu direct 48 kHz `ref63/06-B-1.bin` dépasse 1 dès la trame 156. Sa crête de 2,087711334 à la trame 247 précède la deuxième note. Le fichier direct S1 correspondant donne 0,998753786 à cette trame. Ces chiffres ne concernent pas le VST3 hébergé. Le [pilote direct](../../tests/tensor-integration/render.cpp#L154) charge le preset avant préparation, fournit le transport et emploie des blocs irréguliers. Le [processeur](../../plugin/PluginProcessor.cpp#L199) installe immédiatement la banque, la topologie et la matrice lors de la préparation. L’ordre de chargement est donc une hypothèse à vérifier. Aucun défaut du produit établi. Aucune relance depuis l’arrêt.

| Pièce privée | SHA-256 |
|---|---|
| `b0/surete_host` | `b7d9ca04cfbb1ba6d29bbb4463571d3fa18de7fdeb71433180d2581b7bb4ccab` |
| VST3 de référence, exécutable | `281ba1d14aea19d16cdccd7e66c56d9be030431ac51f36f5e80bf897c1fd7b07` |
| `hostB/0/host.log` | `be8ec7e90248c3e62f8484062c8dfde15edc71e85ff05e5a4b9b7d62be36b453` |
| `hostB/0/host.txt` | `bb10ae04d13e42e3936c62fa3eee6b37f8a325acf205fe75c3ffe3df8128374a` |

## Contrôles acquis depuis la reprise de 7 h 22

« Oui, corriger et enchaîner (Recommandé) » a été inscrit avant mesure dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) et le [registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Dans le seul banc Etat.cpp, les assertions ont été séparées. Le diagnostic isolé sur la référence a confirmé le réglage OFF et le témoin modifié après Init direct. Ensuite seulement, récupération de `8300e4d3` par rebase avec restauration des travaux locaux. Plans locaux `96a64a77` et `bdba9128`.

| SUR-INIT | LIMITER référence | LIMITER S1 | Témoin des deux versions |
|---|---|---|---|
| Création | OFF | ON | Propre |
| Init d’usine | OFF | ON | Propre |
| Init direct après Ring Destroyer | OFF | ON | Modifié, nom Ring Destroyer conservé et identité de fichier vide |

En réappliquant les réglages mémorisés puis ceux de l’Init sans recharger un preset, le témoin s’éteint puis se rallume des deux côtés. Les deux fichiers d’états complets à réglage égal sont identiques octet par octet. SHA-256 commun `09d09b2eaaf705ff56fe4b9529106a836f908c3445c0b17a8ebf6680770b4488`. Pour v1 à v10, 33 cas acceptés et 96 refus atomiques par version du produit, premier échec conservé dans l’historique.

**T5-BIND-01 PASS.** Vérification des états de départ, puis réglage identique. 735 paramètres, 5 944 dessins et 79 787 040 pixels, zéro différence. Le fichier de référence régénéré est identique à celui du premier essai, SHA-256 `62bb117c4fff5c5162327813521d1c4b84a2b9a57390fee58dedb3344b7ea85c`. Parcours T5 de l’interface complet, 24 PASS sur 24. Aucune adaptation supplémentaire au titre de la règle de nuit.

**Livraison.** Aucun échec accepté. Travail local uniquement. Aucun commit S1, passage officiel, démarrage de S2, essai Reason, envoi ou installation. Témoins, listes de résultats, lanceur, barrière et verrou § 14 intacts. La commande d’essai reste réservée au commit S2 conforme.

---

<details>
<summary>Historique des arrêts précédents et relevés de Ring Destroyer. Les décisions antérieures sont acquises.</summary>

# RAPPORT POUR CLAUDE

S1 est arrêté sur le banc SUR-INIT de la référence historique. Le banc exige « non modifié » après un retour direct à Init depuis Ring Destroyer.

## Reprise du 20 décembre 2026 après e53b7c1a

Le journal `e53b7c1a` est intégré sur `feature/arch-g4-full-development`. Le rebase a restauré le travail local et les deux plans sont désormais `4dcdf0aa` et `15117243`.

- **T5-BIND-01** — « Oui, adapter (Recommandé) ». Déclaration avant mesure dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) et le [registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Dans [legacyControls](../../tests/t5/Main.cpp#L27), vérification de la valeur déclarée OFF et des valeurs neuves OFF en référence, ON sur le candidat. Seul le candidat passe ensuite sur OFF. Les comparaisons restent intactes. Le premier FAIL figure dans le rapport précédent. Les deux exécutables ont compilé. La comparaison des 735 paramètres, 5 944 dessins et 79 787 040 pixels reste à exécuter. Aucun PASS revendiqué.
- **Règle de nuit** — « Oui, même règle (Recommandé) ». Aucun autre contrôle adapté à ce titre. L’échec ci-dessous s’est produit sur le produit de référence, avant toute exécution de ce banc sur S1.
- **T3-R2-01** — la correction déjà autorisée au journal `25ca0cec` reste en place. Le parcours préparatoire précédent retrouvait les 363 verdicts de C2.

## Premier échec de SUR-INIT

La commande privée `surete_Etat` de la référence `63bdc55eb94fc5fdaa8e1db4b3a09ae9a5ad2cca`, compilée avec `SURETE_REFERENCE=ON`, sort avec le code 1. L’attendu de LIMITER est donc OFF. [Etat.cpp, ligne 163](../../tests/surete/Etat.cpp#L163) regroupe deux conditions.

```cpp
REQUIRE(s.params[lim]==initial && !p->dirty());
```

Le fichier partiel contient 15 états complets, soit la création puis les sept paires bibliothèque et état chargé. L’historique de bibliothèque confirme Ring Destroyer en septième position. La création et l’Init d’usine ont donc passé ce contrôle. Il s’arrête au troisième appel, [ligne 190](../../tests/surete/Etat.cpp#L190), immédiatement après `p->loadDefaultPreset()`. Le journal ne donne pas les deux valeurs séparément. Aucun second essai.

**Diagnostic par lecture.** J’ai appliqué la même exigence de propreté aux trois chemins. Dans `63bdc55e`, l’appel direct exécute `applyState(defaultState(), true)`. Le défaut du registre vaut OFF. L’appel réécrit les réglages sans remplacer les paramètres mémorisés pour la comparaison par `dirty()`. Le chargement de bibliothèque passe par `applyPresetState`, qui mémorise ces paramètres. Après Ring Destroyer, l’Init direct diffère donc du dernier preset chargé. Ce mécanisme explique l’échec probable de la deuxième condition. Il reste à isoler les valeurs pour le confirmer. Aucun défaut S1 établi.

| Pièce privée | SHA-256 |
|---|---|
| `b0/surete_Etat` | `74e05a55e245467a374ba4eecebdef7b529f807da18cef24eb662e03f145c132` |
| `phaseA/0/Etat.log` | `98f52c59e738832451d8687ba05ac4f91a4bd80a746c1e69af911261d1e311ca` |
| `phaseA/0/states.txt` partiel | `fa4a93727aa37914ea0eaad6a2e88cb7a051724a6ff3bbe675abc95c1f293271` |

## Décision proposée

Le [plan](SURETE-PLAN.md) demande de préserver le témoin de modification au § 1 et de vérifier l’état propre au § 5. La règle de nuit couvre uniquement les différences dues à LIMITER sur ON. Cette référence échoue déjà avec l’attendu OFF.

- [ ] Autoriser à distinguer les trois chemins dans le seul banc `tests/surete/Etat.cpp`. Déclarer avant mesure, séparer les deux assertions, exiger l’état propre à la création et à l’Init d’usine. Pour l’appel direct après Ring Destroyer, vérifier séparément que la référence garde le nom Ring Destroyer et ses réglages comme base de comparaison, efface l’identité du fichier et indique « modifié ». Exiger exactement ce comportement sur S1, avec OFF en référence et ON en S1, et conserver la comparaison des états encodés complets à réglage égal. Si ce diagnostic ne se confirme pas, arrêter. Sinon reprendre T5-BIND-01, S1 puis S2.
- [ ] Maintenir l’arrêt pour relecture.

Aucun nouvel essai lancé après le constat. Aucun témoin remplacé, aucun échec accepté. Travail local uniquement. Aucun commit S1, aucun passage officiel, aucun démarrage de S2, aucune publication ni installation. Verrou § 14 inchangé.

---

<details>
<summary>Historique intégral des arrêts précédents et des relevés. Les demandes antérieures ont reçu leur réponse.</summary>

# RAPPORT POUR CLAUDE

T3-R2-01 passe. S1 est arrêté sur T5-BIND-01, qui compare le dessin de LIMITER sur OFF dans l’ancien plugin à celui de LIMITER sur ON dans S1.

## Décision demandée le 20 décembre 2026

Le fichier [`tests/t5/Main.cpp`](../../tests/t5/Main.cpp#L15) est hors liste. Proposition limitée à la préparation de `legacyControls()`, avant la création des commandes.

- Vérifier le défaut déclaré OFF sur les deux versions et la valeur courante de chaque instance neuve, OFF sur la référence et ON sur S1.
- Mettre ensuite le seul `out.limiter` du candidat sur OFF dans cette instance privée et vérifier son état. Garder la référence intacte. Comparer les 735 paramètres, les 5 944 dessins et les 79 787 040 pixels historiques, sans aucune tolérance. Ne changer ni les légendes, ni les composants, ni les comparaisons, ni le produit.
- Si l’accord est donné, déclarer la préparation dans les deux registres avant mesure et refaire T5-BIND-01 en entier. Garder le premier FAIL au rapport. Tout autre écart impose l’arrêt.

- [ ] Autoriser cette seule préparation de T5-BIND-01 puis reprendre S1 et S2.
- [ ] Maintenir l’arrêt.

## Preuve de l’arrêt

Le banc privé T5 de l’interface a donné 23 PASS et 1 FAIL sur 24. [C2](../TENSOR/PASSAGES-MAC/eb719aa5-1/resultats.txt) donnait PASS à T5-BIND-01. Premier écart consigné par le banc, avant tout essai de correction.

```text
Pixels historiques : out.limiter, zoom 0.75, ligne 33, workflow 0
tests/t5/Main.cpp:85 : compare(*c, i, 160, 96, false)
```

La [fonction](../../tests/t5/Main.cpp#L25) crée un processeur neuf de chaque côté. Le premier écart concerne la commande normale de 160 × 96, à 75 %, ligne 33 de l’image, indice de paramètre 682. La [comparaison ligne par ligne](../../tests/t5/Main.cpp#L54) s’interrompt à la première différence. L’identité de la suite et la disparition de cet écart à réglage égal restent à prouver. Le fichier du test est inchangé.

Le binaire privé de référence provient du [passage 04527125-1](../TENSOR/PASSAGES-MAC/04527125-1/empreintes.txt) avec le produit `755d9a57`. Le pilote `Main.cpp` de ce passage et celui du travail en cours sont identiques. Empreintes SHA-256 des pièces privées.

| Pièce | Empreinte |
|---|---|
| `t5-ref/t5_pixels` | `b688ba15563f30cd70daf8f9415b200e6a259fd4e2da03a41166a5276cc2b442` |
| `tests/t5/Main.cpp` des deux versions du pilote | `013533c4e8eddcca64de92aec127961bb3f1d6b92befe9824b02d8305d059dc1` |
| `reference.argb` de 319 148 160 octets | `62bb117c4fff5c5162327813521d1c4b84a2b9a57390fee58dedb3344b7ea85c` |
| `s1t5/ui.log` | `ea29e270c3440d509c34a0576665938fbfaf471de511992f4bc80997a76f66aa` |

## T3-R2-01 corrigé et vérifié

Le journal `25ca0cec` a été récupéré par `git pull --rebase --autostash` sur `feature/arch-g4-full-development`. Le travail local a été restauré. Le complément `fa20ab16` est devenu `d3eddea7` à contenu identique. Le travail préparatoire engagé avant validation a été conservé conformément à la décision du propriétaire.

La réponse « Oui, adapter et enchaîner (Recommandé) » est consignée avant mesure dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) et [le registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Dans [historyAndPresets](../../tests/wrapper/TensorProjectTests.cpp#L1080), une seule ligne a été remplacée par les trois lignes suivantes.

```cpp
  auto expectedInit = defaultState();
  expectedInit.params[ParamId::OutLimiter] = 1.f;
  TK_CHECK(encodeState(init, "Init", StateScope::Preset) == encodeState(expectedInit, "Init", StateScope::Preset));
```

Le premier FAIL est conservé dans l’historique ci-dessous. Après adaptation, T3-R2-01 passe, avec 558 opérations Randomize/Mutate et 160 Evolve. Les 363 verdicts du parcours JUCE sont identiques à C2, avec 352 PASS et les 11 FAIL historiques sur 13 501 515 contrôles. SHA-256 du journal privé `preS1b.log` — `5c387f664138882be6a5b2a13d81d7f2edf67dc9dfc79f72b8fdfeb86faf9439`.

## État de livraison

Les deux parcours ci-dessus sont préparatoires. Aucun nouveau FAIL accepté. Le développement des bancs autonomes a été interrompu au constat du FAIL T5. La compilation déjà lancée ne vaut pas validation. Aucun changement de `tests/t5/Main.cpp`, aucun témoin remplacé, aucune nouvelle mesure après le constat. Aucun commit S1, passage Mac officiel, démarrage de S2, installateur ni publication. Le verrou reste au § 14. Les relevés de Ring Destroyer et les empreintes provisoires du processeur sont conservés ci-dessous.

---

<details>
<summary>Arrêts précédents et relevés détaillés. Les décisions relatives à ces deux arrêts sont acquises.</summary>

# RAPPORT POUR CLAUDE

S1 est arrêté. T3-R2-01 compare le nouvel Init au défaut historique OFF et son fichier est hors de la liste autorisée.

## Reprise du 19 au 20 décembre 2026

Le propriétaire a délégué la validation du complément à Claude vers 23 h 53, journal `41f91a6c`. Claude a validé [le complément](SURETE-PLAN-COMPLEMENT.md) `fa20ab16` vers 23 h 58. Les déclarations des six comparaisons ont précédé le code et les mesures dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) et le [registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Les deux déclarations T5b de l’Init sont conservées.

**Décision demandée.** Autoriser uniquement la comparaison d’Init dans [`tests/wrapper/TensorProjectTests.cpp`, ligne 1080](../../tests/wrapper/TensorProjectTests.cpp#L1080), fonction `historyAndPresets` de T3-R2-01. Avant mesure, déclarer cette adaptation dans les deux registres et citer la réponse. Construire l’attendu en copiant `defaultState()` puis en mettant son seul `ParamId::OutLimiter` à 1. Comparer intégralement les deux encodages de preset avec le même auteur « Init ». Conserver les vérifications de TENSOR, des transactions, des sons restaurés et du changement de son. Aucun changement de produit, de témoin, de seuil ou d’autre contrôle pour cette adaptation.

- [ ] Autoriser cette adaptation après relecture, puis reprendre S1 et S2.
- [ ] Maintenir l’arrêt.

## Écart constaté

Le [passage de référence](../TENSOR/PASSAGES-MAC/eb719aa5-1/resultats.txt) donnait PASS. Le parcours JUCE préparatoire de S1 donne **FAIL**. Après `p.loadDefaultPreset()` et `const auto init = w.check(false)`, l’attente est restée exactement la suivante.

```cpp
TK_CHECK(encodeState(init, "Init", StateScope::Preset) == encodeState(defaultState(), "Init", StateScope::Preset));
```

Le [défaut historique](../../source/core/StateCodec.cpp#L331) reprend les valeurs du registre, dont [out.limiter à 0](../../source/core/ParamTable.inc#L686). L’action Init applique une copie avec LIMITER à 1, conformément au [§ 1 du plan](SURETE-PLAN.md). L’assertion compare donc deux états qui doivent différer. Le parcours compte 558 opérations Randomize/Mutate et 160 Evolve. Aucune autre assertion de T3-R2-01 ne signale d’écart. La vérification complète avec le seul booléen corrigé reste à faire dans ce test. L’adaptation de T5B-R2-01 déjà autorisée vérifie l’Init de cette manière et passe.

Le parcours déjà lancé s’est terminé sans relance. Comparaison nominative des 363 critères avec le parcours C2, sur 13 501 515 contrôles dans chaque cas.

| Parcours JUCE | PASS | FAIL | Nouveaux FAIL | Absents |
|---|---:|---:|---|---:|
| C2 | 352 | 11 | — | — |
| S1 préparatoire | 351 | 12 | T3-R2-01 | 0 |

Les 11 autres FAIL étaient déjà présents. Le compteur interne passe de 22 à 24 car [TestKit](../../tests/TestKit.h#L37) compte l’assertion puis le verdict. La seule ligne d’assertion ajoutée est celle de l’Init. Journal privé `preS1.log`, SHA-256 `23c532a690a8d30fc02972e3e3bc7b8fb5229cf48bc55bf8a86e199b202b21c9`.

## Preuves préparatoires acquises

- Les huit contrôles de l’éditeur T5b passent, dont T5B-REG-01, T5B-R2-01, T5B-STATE-01 et T5B-HOST-01.
- 591 comparaisons stéréo sur le Mac. La référence T5 a servi à 84 rendus ordinaires et 84 forcés. Les contrôles T5b ajoutent 84 rendus au défaut, 3 × 84 sur OFF et 84 + 3 sur ON. Identité avant protection, sortie ordinaire et sortie observée conformes mot à mot au calcul indépendant, latences et traces contrôlées, altérations d’un bit détectées. Les passes distinctes T2 et T3 du protocole complet restent à faire. Ces résultats ne valent pas passage officiel.
- Les relevés privés `e1/surete.txt` et `e1/t5b/surete.txt` contiennent les empreintes des rendus et chaque premier écart par canal. Leurs SHA-256 respectifs sont `228275efcb7bcc47df8f1ddf90358f14689e5d91156c71307d967243b00f10ca` et `88f77734eaeaedb6ce1bfeea64ef7901e67d4ad0d1e9632f5cce9d7c31160ca5`.

### Intégrité du processeur

Aucun commit produit S1 n’a été créé. La comparaison au commit S1 reste obligatoire après reprise. Empreintes SHA-256 relevées sur les éléments de ce contrôle préparatoire après retrait de l’inclusion du collecteur et de son appel dans la copie privée uniquement.

| Objet | SHA-256 |
|---|---|
| `plugin/PluginProcessor.cpp` de travail S1 compilé | `3a2c625c39e1997dff20c14e0d62dc4ff42fe5a374adbc7a8b7fe3e0b31606c7` |
| `ObservedProcessor.cpp` privé, deux insertions retirées en mémoire | `3a2c625c39e1997dff20c14e0d62dc4ff42fe5a374adbc7a8b7fe3e0b31606c7` |
| Ancien fichier de `fa20ab16`, avant S1 | `2daa5487107a876bba7f0294e6f7a395a5b55ac7eb3b92f9da7ba92253a7dd81` |

La copie débarrassée des deux ajouts et le fichier de travail sont aussi identiques octet par octet. La protection est active dans les deux rendus.

### Ring Destroyer à l’écoute

Crêtes mesurées en amplitude linéaire avant → après, maximum sur les deux canaux et les trois fréquences par scène. Écouter en priorité l’attaque de B. C permet d’écouter la boucle et D le rendu hors ligne.

| Scène | Repère | Série principale | Série T5b OFF |
|---|---|---:|---:|
| A | Sans note, silence attendu | 0.000000000 → 0.000000000 | 0.000000000 → 0.000000000 |
| B | Lecture continue, attaque des notes 60 et 67 | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |
| C | Boucle, changement de tempo et PANIC manuel | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |
| D | Export puis arrêt du transport | 2.099788189 → 0.998754799 | 2.143842936 → 0.998758376 |

Les six autres sons restent inchangés. Pour chaque série de 84 rendus, les neuf rendus modifiés sont les scènes B, C et D de Ring Destroyer à trois fréquences. Sur 21 067 200 valeurs de canal, la série principale compte 5 490 dépassements et 5 490 changements. T5b OFF compte 5 988 dépassements et 5 982 changements. Six mots gardent leur valeur par arrondi. Les trois lectures actives supplémentaires restent sous le seuil.

<details>
<summary>Relevé mesuré des douze rendus de Ring Destroyer dans chaque série, par canal</summary>

Les lignes principales sont communes aux modes ordinaire, forcé, default et plain. Les lignes T5b OFF sont communes à clean, source et via. Les relevés du même groupe ont été comparés sur tous les champs affichés. Trames comptées à partir de zéro, après l’en-tête de latence. Les mots sont les flottants binaires sur 32 bits écrits en hexadécimal.

| Série | Son-scène-format | Hz | Canal | > seuil | Modifiés | Première trame | Premier mot avant → livré | Crête avant → livrée |
|---|---|---:|:---:|---:|---:|---:|---|---:|
| Principale | 06-A-0 | 44100 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-A-0 | 44100 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-A-1 | 48000 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-A-1 | 48000 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-A-2 | 96000 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-A-2 | 96000 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-0 | 44100 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-0 | 44100 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-1 | 48000 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-1 | 48000 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-2 | 96000 | G | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| T5b OFF | 06-A-2 | 96000 | D | 0 | 0 | — | — | 0.000000000 → 0.000000000 |
| Principale | 06-B-0 | 44100 | G | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-B-0 | 44100 | D | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-B-1 | 48000 | G | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-B-1 | 48000 | D | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-B-2 | 96000 | G | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| Principale | 06-B-2 | 96000 | D | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| T5b OFF | 06-B-0 | 44100 | G | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-B-0 | 44100 | D | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-B-1 | 48000 | G | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-B-1 | 48000 | D | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-B-2 | 96000 | G | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-B-2 | 96000 | D | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |
| Principale | 06-C-0 | 44100 | G | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-C-0 | 44100 | D | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-C-1 | 48000 | G | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-C-1 | 48000 | D | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-C-2 | 96000 | G | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| Principale | 06-C-2 | 96000 | D | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| T5b OFF | 06-C-0 | 44100 | G | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-C-0 | 44100 | D | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-C-1 | 48000 | G | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-C-1 | 48000 | D | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-C-2 | 96000 | G | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-C-2 | 96000 | D | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |
| Principale | 06-D-0 | 44100 | G | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-D-0 | 44100 | D | 217 | 217 | 175 | bf7e5c43 → bf7defa2 | 2.078263283 → 0.998752952 |
| Principale | 06-D-1 | 48000 | G | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-D-1 | 48000 | D | 236 | 236 | 155 | bf7f6553 → bf7e4e26 | 2.087711334 → 0.998753786 |
| Principale | 06-D-2 | 96000 | G | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| Principale | 06-D-2 | 96000 | D | 462 | 462 | 332 | bf7e048d → bf7dc455 | 2.099788189 → 0.998754799 |
| T5b OFF | 06-D-0 | 44100 | G | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-D-0 | 44100 | D | 240 | 240 | 174 | bf809e3a → bf7eaf20 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-D-1 | 48000 | G | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-D-1 | 48000 | D | 255 | 255 | 154 | bf7d21a6 → bf7d2149 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-D-2 | 96000 | G | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-D-2 | 96000 | D | 503 | 502 | 311 | bf7d1d25 → bf7d1cf5 | 2.143438578 → 0.998758376 |

</details>

## État laissé pour la reprise

Travail local sur `feature/arch-g4-full-development`. Aucun essai supplémentaire lancé après le constat. Aucun témoin remplacé, aucun échec accepté. Fichier T3 intact. Les bancs autonomes S1 restent à terminer. Aucun passage officiel S1, aucun démarrage de S2, aucun envoi de produit, aucune publication ni installation. `source/`, `ui/`, listes de résultats, lanceur, barrière et verrou inchangés. Le § 14 reste à `1676f801`. La durée totale et le nombre d’envois définitifs seront indiqués à la fin de S2.

---

<details>
<summary>Historique intégral du premier arrêt, avant validation du complément. La question de cette archive est résolue.</summary>

# RAPPORT POUR CLAUDE

S1 est arrêté avant le code. Six contrôles historiques imposent de conserver des crêtes que le garde-fou doit réduire.

## Décision de la nuit du 19 décembre 2026

Le propriétaire a choisi « −0,10 dB (Recommandé) », « Protéger et signaler (Recommandé) » et « Oui, S1 puis S2 enchaînés (Recommandé) » vers 23 h 41. Le [§ 2 du plan](SURETE-PLAN.md) et la [consigne de code](CONSIGNE-CODEX-SURETE-CODE.md) imposent l’arrêt si une identité historique est incompatible. Cette condition est établie sur **Ring Destroyer**, fichier 06, LIMITER à OFF.

La mise à jour par `git pull --rebase` a récupéré `51a59fdb` sur `feature/arch-g4-full-development`. Le plan `c269e514` est devenu `70c42298`, contenu identique. Les deux adaptations d’Init prévues ont été déclarées avant mesure dans les deux registres. Elles n’ont pas été appliquées. Aucun changement dans `source/`, `plugin/`, `ui/`, `tests/`, le lanceur, la barrière ou le verrou. Aucun témoin remplacé, aucun commit de produit, aucune publication, aucune installation.

## Preuve

1. Les empreintes SHA-256 des exécutables historiques de rendu T5 et T5b utilisés correspondent à celles du [passage C2](../TENSOR/PASSAGES-MAC/eb719aa5-1/empreintes.txt). Les sept entrées et les rendus ont été vérifiés contre les inventaires de l’archive privée `eb719aa5-1.tar.gz`.
2. Un export neuf du commit publié `63bdc55eb94fc5fdaa8e1db4b3a09ae9a5ad2cca` a été compilé en Release arm64. Comparaison exacte des fichiers de ce produit inchangé avec T5, T5b clean, T5b plain et T5b active. Les 3 × 84 rendus et les 3 lectures actives sont identiques, latences et traces comprises. Les empreintes T2, T3 et T5 de l’archive coïncident pour les 84 scènes, dans les trois modes référence, candidat et pont forcé.
3. Les nombres « avant » viennent des échantillons historiques. Les nombres « après » sont des **projections hors produit**, calculées en double selon le plan, puis arrondies en flottant 32 bits. Aucun binaire S1 n’a été construit. Pour une amplitude a au-dessus de T = 0,9885530946569389, prendre d = a − T, C = 0,9988493323326111 et H = C − T. L’amplitude devient T + H × d / (H + d), de même signe. C est le flottant inférieur ou égal à la borne de −0,01 dBFS. Sous le seuil et au seuil, conserver le mot initial.
4. Le seul fichier `06-B-0.bin`, 44 100 Hz, suffit à prouver le conflit. Dans la série principale, au canal gauche à la trame 175, le mot `bf7e5c43` (−0,993595302) deviendrait `bf7defa2` (−0,991937757). Le maximum de cette scène est 2,078263283 et dépasserait la borne même si l’on déplaçait le début de la transition jusqu’à 0 dBFS. Dans T5b OFF, dès la trame 174 du même fichier, `bf809e3a` deviendrait `bf7eaf20`. Empreintes historiques respectives `ad0e34f1151ed50457cf2b405647be81aac65ac93fdb19a0538ce487cc274bf3` et `38cfbdc1834935becf815f32cc80a60626b2a88518db38cbaa01bff036d4674f`.

## Portée de l’arrêt

| Contrôles | Comparaison obligatoire | Conséquence prévue |
|---|---|---|
| T2-R1-01, T3-R1-01, T5-R1-01 | `tests/tensor-integration/compare.py`, fonction `renders` et comparaison `identical`, également appelée par `tests/t5/render.py`. Comparaison à l’octet près, modes normal et forcé. | Série principale, 9 rendus sur 84 différents dans chaque mode. |
| T5B-DEFAULT-01 | `tests/t5b/run.py`, comparaison `pairs` entre T5 et le défaut. | Même série principale. |
| T5B-ON-01 | Comparaison de plain avec plain-ref et de trois lectures actives avec leurs témoins. | Même série principale. Les trois lectures actives restent sous le seuil, maximum 0,645375133. |
| T5B-OFF-01 | Comparaison de clean, source et via à clean-ref. | Série T5b OFF, 9 rendus sur 84 différents pour chaque variante. |

Les [verdicts historiques](../TENSOR/PASSAGES-MAC/eb719aa5-1/resultats.txt) restent PASS. Il s’agit d’une incompatibilité démontrée avant mise en œuvre. Aucun FAIL de S1 n’a été mesuré ni accepté. Aucun passage officiel S1, aucun démarrage de S2 et aucune commande d’essai S2.

## Relevé complet des crêtes concernées

Les sept sons sont Init (0.1.0-b5), Cross Metal, FM Bell Bank, Doom Fold Comb, Glitch Lab, Spectral Formants et Ring Destroyer. Dans chacune des deux séries, les six premiers sons et la scène A du dernier restent sous le seuil, soit 75 rendus sur 84. Les seules scènes concernées sont B, C et D de Ring Destroyer aux trois fréquences. Ne pas additionner les répétitions d’une même série dans les six contrôles.

- Série principale, 5 490 mots au-dessus du seuil, tous différents après calcul, sur 21 067 200 valeurs de canal. Crête 2,099788189 (+6,44 dBFS) ramenée à 0,998754799.
- T5b OFF, 5 988 mots au-dessus du seuil, 5 982 mots différents après calcul. Six retrouvent leur mot initial par arrondi à 96 kHz. Crête 2,143842936 (+6,62 dBFS) ramenée à 0,998758376.

Le numéro de trame commence à zéro, après l’en-tête de latence. Les valeurs sont des amplitudes linéaires. Les colonnes « seuil » et « modifiés » comptent les échantillons sur chaque canal. Le premier écart garde le signe. Les crêtes sont en valeur absolue.

| Série | Scène | Hz | Canal | > seuil | Modifiés | Première trame | Premier écart avant → prévu | Crête avant → prévue |
|---|---|---:|:---:|---:|---:|---:|---:|---:|
| Principale | 06-B-0 | 44100 | G | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-B-0 | 44100 | D | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-B-1 | 48000 | G | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-B-1 | 48000 | D | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-B-2 | 96000 | G | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| Principale | 06-B-2 | 96000 | D | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| Principale | 06-C-0 | 44100 | G | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-C-0 | 44100 | D | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-C-1 | 48000 | G | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-C-1 | 48000 | D | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-C-2 | 96000 | G | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| Principale | 06-C-2 | 96000 | D | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| Principale | 06-D-0 | 44100 | G | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-D-0 | 44100 | D | 217 | 217 | 175 | -0.993595302 → -0.991937757 | 2.078263283 → 0.998752952 |
| Principale | 06-D-1 | 48000 | G | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-D-1 | 48000 | D | 236 | 236 | 155 | -0.997639835 → -0.993379951 | 2.087711334 → 0.998753786 |
| Principale | 06-D-2 | 96000 | G | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| Principale | 06-D-2 | 96000 | D | 462 | 462 | 332 | -0.992256939 → -0.991277039 | 2.099788189 → 0.998754799 |
| T5b OFF | 06-B-0 | 44100 | G | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-B-0 | 44100 | D | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-B-1 | 48000 | G | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-B-1 | 48000 | D | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-B-2 | 96000 | G | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-B-2 | 96000 | D | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-C-0 | 44100 | G | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-C-0 | 44100 | D | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-C-1 | 48000 | G | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-C-1 | 48000 | D | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-C-2 | 96000 | G | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-C-2 | 96000 | D | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-D-0 | 44100 | G | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-D-0 | 44100 | D | 240 | 240 | 174 | -1.004828691 → -0.994859695 | 2.143842936 → 0.998758376 |
| T5b OFF | 06-D-1 | 48000 | G | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-D-1 | 48000 | D | 255 | 255 | 154 | -0.988794684 → -0.988789141 | 2.114484549 → 0.998756051 |
| T5b OFF | 06-D-2 | 96000 | G | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |
| T5b OFF | 06-D-2 | 96000 | D | 503 | 502 | 311 | -0.988725960 → -0.988723099 | 2.143438578 → 0.998758376 |

## Question au propriétaire après relecture

Une décision séparée est nécessaire pour changer la règle de comparaison. Proposition à étudier uniquement après accord de principe. Conserver les fichiers témoins d’origine, les épreuves d’inversion d’un bit et l’égalité historique du signal avant protection. Vérifier en plus chaque mot effectivement livré à Reason contre un calcul indépendant de la courbe à partir du témoin, avec identité stricte sous le seuil, mêmes latences et traces. Aucun mode de contournement du garde-fou dans le produit. Préparer d’abord un complément de plan, avec la liste exacte des fichiers et des contrôles à autoriser. Ne rien modifier dans les bancs avant approbation.

- [ ] Demander ce complément de plan après relecture de Claude.
- [ ] Maintenir l’arrêt sans adaptation.

</details>

</details>

</details>

</details>

</details>

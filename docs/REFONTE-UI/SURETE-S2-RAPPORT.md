# RAPPORT POUR CLAUDE

S2 affiche la réduction du limiteur dans GLOBAL CHAIN sans changer le son de S1. Le passage Mac est conforme.

**Commit à essayer** `29cea2adbab047830204d38a5008d03bddf8e1dc`, branche `feature/arch-g4-full-development`. [Passage 29cea2ad-1](../TENSOR/PASSAGES-MAC/29cea2ad-1/resultats.txt) conforme au premier essai en 1 279 s. Comparaison nominative des 705 verdicts avec 9ddc1955-1 et eb719aa5-1, 686 PASS et les mêmes 19 FAIL historiques, aucun absent, aucun nouvel échec. TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et verrou 3/3.

[Registre](../TENSOR/PASSAGES-MAC/REGISTRE.md) et archive privée vérifiés. SHA-256 `1223d37f150be313580611260fafbf7267235ef5ed4c79c65d645e449db5ac2e`. Deux chemins locaux masqués et sept fins de ligne nettoyées dans la copie documentaire de resultats.txt. Les archives privées originales sont conservées.

## Essai du propriétaire dans Reason

```sh
cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=29cea2adbab047830204d38a5008d03bddf8e1dc
```

La commande compile la version mesurée, lance pluginval, sauvegarde l’installation existante et ouvre l’installateur. Elle n’a pas été exécutée ici. Essayer une instance neuve, puis un ancien son enregistré sur OFF. Dans SOUND DESIGN › PROCESS › GLOBAL CHAIN, vérifier la réaction de REDUCTION en abaissant CEILING sur ON, puis son extinction sur OFF. Pour Ring Destroyer, écouter surtout l’attaque. L’essai, la publication éventuelle et l’adoption d’une nouvelle référence du verrou restent des décisions séparées.

## Reprise après l’arrêt du banc

Le propriétaire a répondu « Oui, corriger et enchaîner (Recommandé) » le 20 décembre vers 9 h 08, journal `1d2cb479`. La reprise avec autostash a conservé le travail local. Le commit S1 mesuré `9ddc1955` et son équivalent après rebase `53e91901` ne diffèrent que dans le journal. Le rapport initial est passé de `f90ed2b1` à `c1569c48`.

Correctif séparé `0758c27d`. Après déclaration dans les deux registres, seule la ligne 272 d’`Etat.cpp` a changé dans le code des bancs, avec `p->prepareToPlay(48000,64);`. Les [dates et les 16 empreintes SHA-256](SURETE-S1-RAPPORT.md) sont celles des reconstructions sans réemploi. Sur 63bdc55e et 9ddc1955, les variantes autonome et hébergée ont confirmé 33 acceptations et 96 refus par version, les états entiers à réglage égal, les 188 rendus et les 44 cas CPU. Aucun changement de produit ni nouvelle exécution du passage officiel 9ddc1955-1. L’arrêt initial figure en fin de ce rapport.

## Ce qui change dans S2

- Le moteur relève le minimum du gain stéréo effectivement appliqué par LIMITER, avec le minimum intégral du bloc et deux fenêtres à 30 Hz. Un seul champ atomique sans verrou, par instance. Les valeurs sont remises à l’unité sur OFF, à la préparation ou à la purge. Aucun calcul de gain audio modifié.
- Dans PROCESS › GLOBAL CHAIN, REDUCTION lit ce champ à la cadence de l’éditeur. OFF grise le témoin. Une mesure périmée revient à 0.0 dB sur ON. La barre sature à −12 dB et le chiffre continue au-delà. Seuls le texte, l’état ou le nombre de pixels de remplissage déclenchent le repeint du témoin. Aucun geste, paramètre ni focus ajouté.
- Le garde-fou de sortie reste indépendant de l’affichage. Il protège aussi sur OFF. Seuil −0,10 dBFS, borne −0,01 dBFS sur les échantillons du plugin. Les crêtes entre échantillons et le mixage ultérieur de Reason ne sont pas couverts par cette mesure.

**Déclaration préalable** dans [REMISE-EN-ORDRE-CI.md](../REMISE-EN-ORDRE-CI.md). Seule adaptation historique de S2, TEL-INV et son inventaire. 57 champs publiés, 109 lectures dans 19 fichiers, 110 lignes avec en-tête, empreintes antérieures vérifiées, aucun orphelin. Aucun retrait ni usage supplémentaire de la règle de nuit. Les listes de résultats, témoins, lanceur, barrière et verrou § 14 restent inchangés.

| Arbre du commit S2 | Empreinte Git |
|---|---|
| source | `609577dc1010653936b02a39bf0ddfc563efc1e6` |
| plugin, identique à S1 | `090959b807457a662eb0247ac22d3f239c0822c9` |
| ui | `1a7511d9bd7f34a1c07e0ce0c24f6cab1fedfbc2` |
| tests | `5e490bee3781b2c5949dac789cfe9643daeb3f1a` |

## Contrôles autonomes

**SUR-RED.** Deux moteurs privés avec Ring Destroyer, quatre fréquences de 44,1 à 96 kHz et quatre plafonds de −24 à 0 dB. Gain reconstruit sur la paire stéréo avant protection, y compris les blocs plus longs que les 64 trames préparées. 2 040 blocs, 2 190 attaques, 2 235 049 échantillons de retour, 2 017 blocs où le minimum retenu est inférieur au dernier gain. Écart absolu maximal de gain 4,49867 × 10⁻⁸, zéro écart au dixième de dB. La surcharge sur OFF ne provoque aucune réduction affichée.

**SUR-UI.** 24 configurations à remplissage maximal, sept états, deux échelles, soit 336 dessins. Contrôle du texte et du remplissage à un pixel physique près. Sur 190 px, les largeurs théoriques sont 0 à 0 dB, 47,5 à −3, 50,67 à −3,2, 95 à −6 et 190 à −12 comme à −18 dB. Quatorze captures privées à 1 440 × 900 sans Inspector, sans défilement à 100 %. Cibles et aides FR/EN de LIMITER, CEILING, EXCITE et CAPTURE, ordre clavier, annulation de LIMITER et CEILING conformes. Zéro repeint sur trois séries de 60 rafraîchissements au repos, sur OFF et à page masquée. Neuf lectures en réduction pendant le jeu. 38 400 échantillons identiques avec ou sans ouverture et fermeture de l’éditeur. La validation visuelle dans Reason revient au propriétaire.

**SUR-SON, SUR-CHAINE, SUR-ETAT, SUR-INIT, SUR-GARDE et SUR-RT.** Comparaisons intégrales contre la référence et contre S1 reconstruit. Zéro bit différent entre S2 et S1 pour 84 rendus historiques, 96 cas complémentaires, huit rendus hébergés et huit états associés. Les 188 lignes de mesures ont le même SHA-256 que S1, `6a5ebbc848333e229d0d03f9e63ce24e4263c73b2509879509ad250bb69ce560`. Frontière sur 1 000 010 amplitudes, deux signes et deux canaux, écart maximal nul. Sur 22 056 blocs par version, aucune allocation, libération, prise de verrou, attente ou entrée-sortie interceptée. Limite du contrôle, les appels internes des bibliothèques système échappent à ces interceptions.

**SUR-CPU.** 44 essais dont 0 invalides. Les 44 premiers résultats valides sont conformes. Maxima des écarts appariés en points de temps de bloc, par colonne.

| Série | Cas | Médiane | 95e centile |
|---|---:|---:|---:|
| OFF à vide | 8 | 0,012450 | 0,024975 |
| OFF en charge | 8 | 0,015628 | 0,000075 |
| ON à vide | 8 | 0,018750 | 0,013275 |
| ON en charge | 8 | 0,015675 | 0,078113 |
| Surcharge | 8 | 0,018750 | 0,024206 |
| Démarrage ON contre OFF | 4 | 0,021478 | 0,012450 |

**Parcours JUCE préalable.** Les 363 verdicts concordent nominativement avec S1. Les 22 assertions en échec sur 13 501 515 contrôles correspondent aux mêmes 11 critères historiques. Le verdict officiel ci-dessus inclut ces critères.

## Sortie des anciens sons

Les six contrôles T2-R1-01, T3-R1-01, T5-R1-01, T5B-DEFAULT-01, T5B-ON-01 et T5B-OFF-01 sont PASS. Les 927 comparaisons donnent les mêmes relevés qu’en S1, latences et traces comprises. SHA-256 `228275efcb7bcc47df8f1ddf90358f14689e5d91156c71307d967243b00f10ca` pour T2, T3 et T5, `88f77734eaeaedb6ce1bfeea64ef7901e67d4ad0d1e9632f5cce9d7c31160ca5` pour T5b. Le processeur du commit et la copie privée une fois les deux insertions retirées ont la même empreinte `3a2c625c39e1997dff20c14e0d62dc4ff42fe5a374adbc7a8b7fe3e0b31606c7`.

Seul Ring Destroyer franchit le seuil parmi les sept anciens sons du corpus. Les [48 lignes par scène, fréquence et canal](SURETE-S1-RAPPORT.md#relevé-complet-des-crêtes-concernées) s’appliquent à l’identique. Série principale, 5 490 mots modifiés. T5b OFF, 5 988 franchissements dont 5 982 mots modifiés. Six mots retrouvent leur valeur par arrondi.

| Scène | Crête absolue de référence → S2 | T5b OFF, référence → S2 |
|---|---:|---:|
| A, silence | 0 → 0 | 0 → 0 |
| B, attaque en lecture | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |
| C, boucle et PANIC | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |
| D, export | 2,099788189 → 0,998754799 | 2,143842936 → 0,998758376 |

## Bilan de durée et de livraison

Deux envois produit locaux, S1 et S2, et un correctif séparé du seul banc accompagné de ses déclarations et preuves. Deux passages officiels sans reprise, 1 277 s et 1 279 s, soit 42 min 36 s cumulées. Le 20 décembre, de la première vérification horodatée à 9 h 08 min 27 s à la fin du passage à 9 h 47 min 57 s, la reprise a pris 39 min 30 s, hors rédaction finale. Du feu vert initial vers 23 h 41 le 19 décembre à ce verdict, environ 10 h 07 écoulées, attentes des décisions incluses. Le temps actif des séquences antérieures n’a pas été chronométré séparément. Zéro publication, aucune installation, aucun changement de référence.

<details>
<summary>Arrêt initial de S2, résolu par le correctif 0758c27d</summary>

# RAPPORT POUR CLAUDE

S2 est arrêté à la recompilation. Le passage Mac officiel de S1 est conforme, mais la preuve autonome des états de S1 doit être refaite.

## Cause et portée

J’ai remplacé trop largement une taille de bloc de 64 dans [tests/surete/Etat.cpp](../../tests/surete/Etat.cpp#L272) lors du diagnostic VST3. La constante locale `maximum` vaut 64 dans la variante `SURETE_HOST`, ligne 79. Elle n’existe pas dans l’autre variante. La première reconstruction de la cible privée `surete_Etat` depuis la modification du fichier a échoué.

```text
tests/surete/Etat.cpp:272:28: error: use of undeclared identifier 'maximum'
```

Le fichier est identique à celui du commit produit S1 `9ddc1955524f5306eaca0cc33d331d5935fdbf86`. SHA-256 `1221019cf1e065cb10c97c4a3b349dfb07b0fd299361352fdc01ff459bbf6727`. Les ajouts en cours dans le moteur et l’interface de S2 ne sont pas la cause du diagnostic de compilation.

| Exécutable privé | Construction du 20 décembre | Portée |
|---|---|---|
| surete_Etat référence | 07 h 21 min 59 s | Antérieur au changement |
| surete_Etat candidat | 07 h 22 min 35 s | Antérieur au changement |
| surete_host référence | 08 h 12 min 06 s | Variante VST3 reconstruite |
| surete_host candidat | 08 h 12 min 07 s | Variante VST3 reconstruite |

Les 33 acceptations et 96 refus de chaque côté et l’égalité des encodages ont été réellement observés sur les exécutables antérieurs. Je ne les valide pas comme preuve reproductible du commit. Le [rapport S1](SURETE-S1-RAPPORT.md) a reçu un rectificatif local. Le lanceur officiel ne construit pas les bancs autonomes de sûreté. Son verdict [9ddc1955-1](../TENSOR/PASSAGES-MAC/9ddc1955-1/resultats.txt) de 1 277 s reste inchangé, avec 686 PASS et les mêmes 19 FAIL historiques sur 705 critères. Aucune relance du passage.

## Diagnostic hébergé acquis

La lecture B seule ne change aucun mot du son à chaud. La référence atteint 0,753997684 à la trame 633. La préparation après chargement rétablit 2,087711334 à la trame 247 avec et sans lecture. S1 livre 0,998753786 à cette même trame. Les huit rendus hébergés respectent le calcul indépendant. Le contrôle à chaud conserve l’automation, l’isolation et la réouverture.

## Décision proposée

La règle de nuit concerne uniquement la valeur de création de LIMITER. L’erreur de compilation impose donc l’arrêt. La correction proposée porte exclusivement sur le banc. À la ligne 272, rétablir `p->prepareToPlay(48000,64);` à la place de `p->prepareToPlay(48000,maximum);`. Cela restitue exactement le corps antérieur de la variante hors hébergement. Aucun changement de seuil, de scénario, de produit S1 ou de témoin.

Après accord, conserver les commits et les journaux antérieurs, déclarer la correction, puis recompiler les deux variantes dans deux exports privés propres de la référence et de S1 avec la ligne corrigée. Vérifier les dates et les empreintes des exécutables, rejouer les contrôles autonomes et conserver les résultats. Consigner le correctif de banc et les preuves sans réécrire S1. Reprendre S2 seulement après conformité.

## État de S2

La déclaration TEL-INV, le relevé de gain, l’inventaire et la présentation PROCESS sont en cours dans l’arbre local. Aucun verdict S2. Le brouillon du banc de réduction dans Audio.cpp emploie encore l’accesseur constant `engine()` pour traiter des blocs. Il reste à utiliser des moteurs privés modifiables dans le banc, sans changer l’API du produit. Le banc Affichage.cpp, les vérifications autonomes, la comparaison binaire à S1 et le passage officiel S2 restent à faire.

Une livraison produit locale et son rapport `f90ed2b1`. Aucun commit S2, aucune publication, aucune installation. Témoins, listes de résultats, lanceur, barrière et verrou § 14 intacts. Pas de commande d’essai S2 tant que sa version n’est pas validée.

</details>

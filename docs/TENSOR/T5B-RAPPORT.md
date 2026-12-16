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

**Publication sur la branche de développement.** [993c0fcd](https://github.com/Labtechno/SUBDESTRUCKT/commit/993c0fcd993452f0256eb629945b9bce8db42d47) puis [65c7f069](https://github.com/Labtechno/SUBDESTRUCKT/commit/65c7f0690cec93044bfb62ac5c22377824213a3a). Contenu Git vérifié par égalité des arbres. [ARCH-G4 nº 497](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49773978754) en cours lors du relevé de 11 h 37. Ce passage porte sur la référence à 781 paramètres.

## Envoi 2 · Arrêt sur la coupure du gain

**16 décembre 2026 à 11 h 34 min 32 s, heure de Paris.** Le contrôle isolé du transitoire de T5B-NOTE-01 a échoué. Sur les quatre courbes en Source puis en Via, les **32 comparaisons avec liaison** dépassent le maximum du relâchement ordinaire. Les **4 comparaisons de la note seule** sont identiques au bit près. La coupure par OFF et la suppression physique de la liaison donnent le même signal dans les 36 comparaisons. Aucun jugement d’écoute.

**Décision appliquée.** Arrêt immédiat prévu par la [règle 4 de la phase 2](CONSIGNE-CODEX-T5B.md) et le [contrôle de transitoire après le tableau du § 6.2](T5B-PLAN.md). Aucun lissage ajouté, aucun seuil changé, aucune reprise, aucune correction sous les trois règles. L’envoi 2 reste local et incomplet. Aucun lancement de l’envoi 3. Seuls ce rapport et les deux tracés de mesure sont versés à l’arrêt. Les six empreintes de cette publication documentaire restent celles du passage conforme 2f701b81-1.

### Ce que montrent les échantillons

![Coupure D vers le gain à 44,1 kHz, à gauche](T5B-CAPTURES/65c7f069-fe088b54-coupure-1x.png)

[Tracé 2×](T5B-CAPTURES/65c7f069-fe088b54-coupure-2x.png). Les deux images sont des tracés des mesures brutes. Il n’existe encore aucune capture de l’interrupteur dans un éditeur construit.

La courbe D en Source à 44,1 kHz donne le même résultat à gauche et à droite. Les trois voix sont identiques avant la coupure. De 1 023 à 1 024, OFF passe de −0,0656937063 à −0,120010704. Le retrait physique donne les mêmes valeurs. La note relâchée sans débrancher D atteint −0,0629668832. Son saut à cet instant vaut 0,002726823. Son plus grand saut sur la fenêtre entière vaut 0,003635521 à 961. C’est cette dernière valeur, plus élevée, qui sert de comparaison. Le maximum OFF de 0,054316998 est **14,94 fois** celui du relâchement. D en Via atteint le même maximum OFF.

**Cause délimitée.** L’enveloppe entre bien en relâchement et la voix ne garde aucune note. Le problème apparaît quand le retrait de la liaison rend immédiatement le gain de base à un signal encore non nul. La vue OFF locale, `Engine.cpp`, `selectTensorView` à la ligne 529, retire la destination modulée. Le [calcul de sortie hérité de T5](https://github.com/Labtechno/SUBDESTRUCKT/blob/c76bf801a9046b4a28a27444a31414039852d0a4/source/engine/Engine.cpp#L829-L850) applique alors un multiplicateur de 1 dès le premier échantillon du segment. La rampe du bouton de gain ne reçoit aucune nouvelle consigne. Le relâchement de la note seule ne peut donc pas compenser la disparition de l’atténuation. Cette observation concerne la scène testée sur le moteur local. Elle ne permet de conclure ni sur les autres destinations, ni sur l’audibilité dans Reason.

### Méthode et résultats

- Trois moteurs Release sur le Mac avec le même historique, note MIDI 60, OP1 sinusoïdal à 0,5, WT coupé, relâchement de 5 ms, gain de base −6 dB, sans normalisation. Une seule liaison au débit de contrôle, profondeur −0,125, vers le gain de sortie. Pour Via, la source principale est Expression. Les quatre valeurs de pas sont 44 000, 47 200, 50 400 et 53 600 sur 65 535.
- À 1 024, le premier moteur passe sur OFF. Le deuxième reste sur ON, reçoit un Note Off d’origine TENSOR et la MATRIX privée de cette liaison. Le troisième reçoit ce même Note Off et garde la liaison. Les deux témoins empêchent seulement la réémission du Gate déjà reçu. Contrôles de la pile, du Gate, du stade des enveloppes et de l’inactivité finale.
- Fenêtre des maxima de 960 à 1 087 inclus, 127 différences absolues entre voisins par canal. L’indice indiqué est celui du second échantillon. Comparaison binaire stéréo des extraits de 960 à 1 535 à 48 kHz, latence nulle, et de 960 à 1 599 à 44,1 kHz, latence de 32 échantillons. Les queues couvrent la fin du relâchement et la latence.
- Recalcul indépendant des maxima et de leurs dates sur les 10 944 lignes de valeurs stéréo relues en float32, sans rejouer le moteur. Les deux canaux concordent. Les 32 excès vont de 10,53 à 14,94 fois le maximum ordinaire, tous à 1 024. La ligne note seule constitue le témoin sans liaison.

| kHz | Liaison | Maximum OFF et retrait, indice | Maximum ordinaire, indice | Rapport |
|---:|---|---:|---:|---:|
| 48 | note | 0,006324918 à 1009 | 0,006324918 à 1009 | 1,00 |
| 48 | Source A | 0,039536696 à 1024 | 0,003753690 à 1009 | 10,53 |
| 48 | Source B | 0,041408584 à 1024 | 0,003613921 à 1009 | 11,46 |
| 48 | Source C | 0,043210778 à 1024 | 0,003479357 à 1009 | 12,42 |
| 48 | Source D | 0,044945862 à 1024 | 0,003349802 à 1009 | 13,42 |
| 48 | Via A | 0,039536696 à 1024 | 0,003753690 à 1009 | 10,53 |
| 48 | Via B | 0,041408584 à 1024 | 0,003613921 à 1009 | 11,46 |
| 48 | Via C | 0,043210778 à 1024 | 0,003479357 à 1009 | 12,42 |
| 48 | Via D | 0,044945862 à 1024 | 0,003349802 à 1009 | 13,42 |
| 44,1 | note | 0,006864396 à 961 | 0,006864396 à 961 | 1,00 |
| 44,1 | Source A | 0,046244226 à 1024 | 0,004073857 à 961 | 11,35 |
| 44,1 | Source B | 0,049037881 à 1024 | 0,003922167 à 961 | 12,50 |
| 44,1 | Source C | 0,051727511 à 1024 | 0,003776125 à 961 | 13,70 |
| 44,1 | Source D | 0,054316998 à 1024 | 0,003635521 à 961 | 14,94 |
| 44,1 | Via A | 0,046244226 à 1024 | 0,004073857 à 961 | 11,35 |
| 44,1 | Via B | 0,049037881 à 1024 | 0,003922167 à 961 | 12,50 |
| 44,1 | Via C | 0,051727511 à 1024 | 0,003776125 à 961 | 13,70 |
| 44,1 | Via D | 0,054316998 à 1024 | 0,003635520 à 961 | 14,94 |

### État conservé pour la reprise

- Base Git `65c7f069`. Arbre de travail local figé pour reproduction `fe088b54b90bc72f419e5c517bf6d9064af50bbe`, sous-arbre source `d2d988b794a6b81719c8fa98ed0ea7ec962c324d`. Aucun commit de produit T5b envoyé. Le fichier local `work/T5b-20261216-113432/envoi-2-inacheve.patch`, SHA-256 `ac61de65a846b72d6d68c434f6a90bf831d9b078c49aa374940a9ba292bf491b`, a été vérifié par `git apply --check` sur une copie de cette base.
- S01 ajoute le 782e paramètre après contrôle de préfixe. S02–S03 préparent la section v10, la lecture v9 et la migration conditionnelle des anciens projets. S04 distingue le diagnostic de refus v9/v10 en preset. S05–S06 compilent les vues de MATRIX et les correspondances des liaisons. S07–S08 séparent le suivi du temps et l’arrêt de la lecture par contexte. S09–S10 traitent la décision en tête de bloc, la sélection de vue et le relâchement par origine. Ces modifications sont **incomplètement vérifiées**. `source/tensor/`, `source/dsp/`, `plugin/` et `ui/` restent intacts. P01–P02 et U01–U05 restent à faire après décision.
- Déclaration préalable des adaptations dans la copie locale de `docs/REMISE-EN-ORDRE-CI.md`. Les bancs et les adaptations des § 7–8 sont en cours. Restent notamment à harmoniser les chemins du sous-dossier `v9/` entre les pilotes, terminer les anciennes vérifications d’interface et achever les contrôles d’inventaire. Aucun changement de `tests/known_failures.txt` ni de `tools/check_results.sh`.
- Banc isolé `tests/t5b/Audio.cpp`, fonction `transients` à la ligne 252, SHA-256 `02bbc3a0b25d33a8bdeccf1715001e34c4107bbcbc38d1654866661906bcb0d8`. Cible `t5b_audio` compilée sans plugin, SHA-256 `8756795ce76ca4d9c9b1659a8a04a401dce759c6f959120902f2b4f030675c2e`. Exécution unique `t5b_audio front-1 --transient`, sortie 1. Le premier lancement de la commande d’encadrement s’était arrêté dans zsh sur le nom réservé `status` avant exécution du binaire. Aucun second rendu.
- Sur le Mac, `outputs/T5b-20261216-113432/` conserve les sorties, dates et extraits. SHA-256 de `transitoires.tsv`, `42d97c2cca7956b7f3a19e6de41d59ded2fcdea6ce0d4be3eceb744cb812dfd5`. SHA-256 de `echantillons.tsv`, `734f96d555520528586d1fc0903a81d30cd3c706a6b1b7c8c6da5d33ce2282fe`.
- Aucun passage Mac complet de l’envoi 2. Aucun des 17 résultats T5B acquis. Le sous-contrôle de T5B-NOTE-01 est en échec. Aucun verdict CPU ni RTSan sur cet envoi. Référence `c76bf80` inchangée. Aucun accès à Reason ni à l’installateur.

### Décision à obtenir

Le propriétaire accepte-t-il l’étude sur papier d’une courte transition du gain lors du retrait, avec une durée bornée à définir et une écoute avant validation ? La coupure immédiate des notes et la mise à zéro des quatre sources resteraient distinctes de la transition sonore. Cette piste modifierait l’exigence d’identité immédiate au retrait physique. Elle exige donc une décision préalable, des témoins adaptés explicitement et une nouvelle relecture de Claude. Aucune durée retenue et aucune modification du son engagée.

## Envoi 2 · Reprise du 16 décembre et arrêt de périmètre sur le témoin v8

**Décisions du 16 décembre à 14 h 04.** Le propriétaire a choisi « Fondu de 5 ms » après [l’étude publiée à 16267371](T5B-FONDU.md). Il a autorisé `Engine::renderSegment` pour ce seul fondu. [Décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) et [règles de reprise](CONSIGNE-CODEX-T5B.md) récupérées à `1d239e66`.

**Arrêt avant modification de la fonction manquante.** La préparation du projet v8 pour MO3-MSG-01 et T2-UI-01 demande une intervention dans `probeTensorMatrix`, absente du § 7.2. La règle 3 de la reprise impose l’arrêt. Cette incompatibilité résulte de la lecture du chemin de sauvegarde. Aucun FAIL d’exécution n’est imputé au produit ou au banc.

### Chemin vérifié dans le code

1. [R2OTests.cpp, lignes 6834 à 6862](https://github.com/Labtechno/SUBDESTRUCKT/blob/1d239e667f69fa502cdb6b604fd8f9fae15da8ce/tests/wrapper/R2OTests.cpp#L6834-L6862). Après l’essai de polarité sur deux autres instances, `probeTensorMatrix` ouvre une instance neuve `RigO rig` et crée des liaisons TENSOR. Le réglage neuf est OFF par défaut. L’ajout de liaisons n’allume jamais le bouton.
2. [Même fichier, lignes 6726 à 6746](https://github.com/Labtechno/SUBDESTRUCKT/blob/1d239e667f69fa502cdb6b604fd8f9fae15da8ce/tests/wrapper/R2OTests.cpp#L6726-L6746). `tensorMessages` écrit un preset v8 et le recharge. R2 impose de garder le choix du projet, toujours OFF. À la ligne 6738, le contrôle du **projet** exige ensuite `SUBDESTRUCKT_STATE 8`. La sauvegarde en cours de réalisation produit obligatoirement v10 dans ce cas. Une relecture v8 rétablirait ON, contrairement au choix OFF.
3. [Plan § 3.2](T5B-PLAN.md). Sans autre donnée de projet, une liaison TENSOR donne un preset v8, un projet ON v8 et un projet OFF v10. Les vérifications historiques de chargement et du message « State loaded » doivent conserver leur scénario v8. Les deux critères étaient PASS au [passage de référence](PASSAGES-MAC/2f701b81-1/resultats.txt).
4. Le § 7.2 cite `R2OTests.cpp` pour `testR2ODragDrop`, `tensorPolarity` et `testR2OPolarity`. L’activation des deux instances de polarité ne change pas celle de `probeTensorMatrix`. L’exception sur les anciens contrôles oubliés couvre uniquement le passage à 782 paramètres ou 8 automatisables. Ici il s’agit de la valeur initiale et du format d’état. Les deux autres exceptions concernent les nouveaux bancs et le nouveau produit.

**Autorisation demandée.** Dans `tests/wrapper/R2OTests.cpp`, fonction `probeTensorMatrix`, juste après la ligne 6838 et avant la première liaison, ajouter uniquement `rig.set(ParamId::TensorEnabled, 1.0f);`. Aucune modification de `tensorMessages`, de son exigence v8, des messages, du défaut du produit ni du scénario OFF v10 distinct. Aucun changement de seuil. La ligne proposée n’a pas été ajoutée.

### État local conservé

- Avant toute adaptation, inscription dans la copie de travail de `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`, ligne 19, et `docs/REMISE-EN-ORDRE-CI.md`, lignes 577 à 586. Les décisions du propriétaire du 16 décembre vers 12 h 26 « Étudier un fondu court (Recommandé) » puis vers 14 h 04 « Fondu de 5 ms » et « Oui, autoriser (Recommandé) » y sont citées. Seule l’identité immédiate au retrait physique est remplacée par les quatre points de l’étude. Le retrait net reste une contre-épreuve. Ces inscriptions font partie de l’envoi 2 encore local.
- Le banc du transitoire dans `tests/t5b/Audio.cpp` est en préparation. Le lecteur de l’éditeur rejoint les sous-dossiers de l’écrivain v9. P01 et P02 sont amorcés pour les commandes, les cibles d’édition sur OFF et l’ordre de lecture de la révision. Aucun changement supplémentaire du moteur depuis l’étude. Le fondu du produit reste à coder. La configuration de développement a abouti. Une commande de compilation préparatoire a été rejetée par CMake pour l’option `-k` avant compilation. Aucun résultat de test n’en découle.
- Travail non publié préservé sur la base `1d239e66`, arbre local `fde200d607818b288ac025e9b1756fb09d342ca7`. Copie `work/T5b-20261216-1411/envoi-2-inacheve.patch`, SHA-256 `622eefc98ff8df49107852d237f6b216f800ab33bf57822b7e2ca83284d28791`, applicabilité vérifiée sur une copie de la branche.
- Les [captures déjà versées](T5B-CAPTURES/) restent celles de la référence et du diagnostic initial, arbre `196b9cfba4cebc0fba2690cc617f9f10a986d95c`. [Éditeur 1×](T5B-CAPTURES/2f701b81-TENSOR-V1-1x.png) · [Éditeur 2×](T5B-CAPTURES/2f701b81-TENSOR-V1-2x.png) · [Tracé initial](T5B-CAPTURES/65c7f069-fe088b54-coupure-2x.png). Aucun nouvel éditeur construit, aucune nouvelle mesure sonore ou écoute à signaler.
- Les six empreintes de cette publication documentaire restent celles du passage conforme `2f701b81-1`. Aucun passage Mac de l’envoi 2, aucune mesure du fondu réel, aucun verdict T5B acquis et aucune des trois règles de correction utilisée. Envoi 3 non commencé. Référence `c76bf80` inchangée.

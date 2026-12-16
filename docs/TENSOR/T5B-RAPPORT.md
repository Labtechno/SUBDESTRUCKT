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

## Envoi 2 · 16 décembre à 14 h 25 · Arrêt sur une différence de signal à 44,1 kHz

**Résultat du premier rendu réel avec fondu de 5 ms.** Aucun saut ne dépasse celui du témoin ordinaire. Le contrôle complet du transitoire échoue à la coupure de la source B sur les deux canaux. Une seule trame stéréo diffère du calcul indépendant, d’un bit par canal. Le [point 3 de la méthode](T5B-FONDU.md#proposition-de-remplacement-du-critère) exige « sur chaque canal l’identité float32 au bit près avec un témoin indépendant qui a parcouru toute la même transition ». Le § 10 du [plan](T5B-PLAN.md) et la [phase 2](CONSIGNE-CODEX-T5B.md) imposent l’arrêt pour différence de signal. Aucune correction audio ou nouvelle exécution après le constat.

### Décision de 14 h 16 appliquée localement

Dans `tests/wrapper/R2OTests.cpp`, `probeTensorMatrix`, une seule ligne ajoutée après [la ligne 6838 de la base](https://github.com/Labtechno/SUBDESTRUCKT/blob/e1a56afabf507aac524c51bb36abaf7addca4eda/tests/wrapper/R2OTests.cpp#L6838), avant toute liaison de cette instance. Ligne 6840 dans la copie locale, compte tenu de l’ajout antérieur prévu dans `tensorPolarity`.

```cpp
rig.set(ParamId::TensorEnabled, 1.0f);
```

Un seul cas hors § 7. Aucune autre ligne de la fonction modifiée. Le projet avec liaison doit rester v8 comme sous T5. Déclaration locale préalable dans `docs/REMISE-EN-ORDRE-CI.md`, lignes 588 à 592, [choix du propriétaire vers 14 h 16](../DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et tout cas identique (Recommandé) » (« Même ajout d'une ligne ON au départ pour tout ancien test oublié du même genre, avec résultat identique à avant. Je contrôle chaque cas après coup. Évite d'autres arrêts. »). MO3-MSG-01 et T2-UI-01 étaient PASS au [relevé 2f701b81-1](PASSAGES-MAC/2f701b81-1/resultats.txt). Leurs deux lignes complètes, message compris, restent à comparer après autorisation de reprise. Aucun verdict anticipé.

### Mesure du produit et contre-épreuves

Exécution isolée unique sur le Mac du propriétaire, de 14 h 25 min 33 s à 14 h 25 min 34 s, `t5b_audio trans1 --transient`, sortie 1. 48 et 44,1 kHz, quatre pistes en Source ou en Via, un verdict par canal. La note seule ajoute quatre comparaisons. Les fenêtres couvrent le voisinage du front et la durée étendue, puis la comparaison des échantillons se poursuit jusqu’à 14 335 inclus.

| Épreuve | Aucun excès sur les deux fenêtres | Identité avant garde DC dès N avec la bascule nette | Verdict avec identité float32 sur toute la suite |
|---|---:|---:|---:|
| Coupure | 32/32 | 32/32 | **30/32** |
| Retour | 32/32 | 32/32 | **32/32** |
| Note seule | 4/4 | 4/4 | 4/4 |

Le plus grand rapport au relâchement ordinaire est **1,000000** dans les deux fenêtres. La contre-épreuve nette dépasse le témoin dans les 32 cas de chaque sens. Pour la source B en coupure à 44,1 kHz, maximum commun de 0,0039221667684614658 à 961. La coupure nette atteint 0,049037881195545197 à 1 024. La transition commence à 1 024 et termine ses 221 intervalles à 1 245. La latence vaut 32 échantillons. À partir de N, le gain avant garde DC est identique au retrait physique. Sur le signal de sortie, à **8 488**, soit 7 464 échantillons après le front, les valeurs sont les suivantes.

| Stéréo, canaux identiques | Valeur float32 | Mot hexadécimal |
|---|---:|---|
| Produit | 0,0000027345315629645484 | `0x363782e5` |
| Témoin et étude | 0,000002734531335590873 | `0x363782e4` |

L’écart absolu est de 2⁻⁴², environ 2,274 × 10⁻¹³. Vérification sur les traces conservées, sans second rendu. Les 32 scènes routées de [l’étude 16267371](T5B-FONDU.md), de 960 à 14 335 inclus, fournissent 856 064 valeurs de canal. Les 856 064 valeurs du témoin indépendant restituent exactement ces données. 856 062 valeurs du produit leur sont identiques. Les deux autres correspondent à la trame ci-dessus. L’export en PCM 24 bits des deux extraits donne les mêmes octets. L’exigence en float32 demeure entière. Aucune appréciation à l’oreille.

[Mesures des 68 cas et dates des maxima](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-transitoires.tsv) · [Tracé 1×](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-1x.png) · [Tracé 2×](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-2x.png) · [WAV du produit](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-produit-B-44100-float32.wav) · [WAV du témoin](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-temoin-B-44100-float32.wav). Les deux WAV contiennent chacun les 13 376 trames stéréo enregistrées, en float32 à 44,1 kHz, sans normalisation. La trame d’écart se trouve à l’indice 7 528 des extraits. Les tracés montrent le front. Les [captures de l’éditeur](T5B-CAPTURES/) restent celles de l’envoi 1.

![Coupure de la source B et différence en fin de signal](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-1x.png)

### Diagnostic et demande de reprise

Le calcul des facteurs de gain n’applique pas les opérations dans le même ordre. Dans le banc `tests/t5b/Audio.cpp`, lignes 332 et 375–377, comme dans l’étude, le départ est le gain effectif moins la base, puis cette différence en dB est multipliée par `1 − s`. Dans `source/engine/Engine.cpp`, lignes 641, 1055 et 1067–1068, le moteur conserve la contribution de liaison, la pondère, la réajoute à la base de −6 dB dans `finalize` et soustrait la base avant conversion en amplitude. Ces opérations ne garantissent pas le même arrondi en double. La garde DC récursive peut conserver la trace de ces écarts après N. C’est une cause probable. Le relevé n’isole pas la première différence interne pendant les 221 intervalles.

**Proposition soumise au propriétaire.** Autoriser la vérification des valeurs en double et la correction de l’ordre des opérations dans le seul code neuf du gain en transition, dans le périmètre déjà ouvert, sans modifier la durée, la note, les autres liaisons, les bornes, le témoin ni aucune exigence. Vérifier de nouveau les 32 cas dans chaque sens, les quatre notes seules, les deux fenêtres et l’identité complète avant de reprendre les autres contrôles. Conserver ce premier refus isolé. Aucune autorisation présumée.

### Ajustements locaux avant l’arrêt

Ces éléments concernent l’envoi 2 en développement. Chaque ligne cite le [plan 6a28fb1](T5B-PLAN.md). Les lignes de code indiquées sont celles de la copie de travail et les vérifications d’exécution restent à faire.

- **Règle 1, lecture du registre.** `tests/t5b/Editor.cpp`, anciennes lignes 314–315 et 323, nouvelles 316–331. Après deux ou trois lignes d’en-tête, `(labels >> sid >> type >> version) && (ids >> vst >> hash)` aurait lu les commentaires internes MM-3 et MM-4 comme des données. Pour « Vérifier les six préfixes du § 3, la régénération, les 782 identifiants et noms uniques », isoler les commentaires `#` lors de la lecture des champs uniquement. Exiger `(label >> sid >> type >> version) && !(label >> extra)` et `(id >> vst >> hash) && !(id >> extra)` pour chaque ligne de données. Fin de fichier et six empreintes brutes conservées.
- **Règle 1 et code neuf, Inspector.** Le § 4 exige « PLAY, NEXT, STEP, GATE, état RUN et PLAY dans l’Inspector affichent “—” ». Dans `tests/t5b/Editor.cpp`, ancien contrôle ligne 1120, A6 et `kTelNoData` sur OFF, nouvelle ligne 1132, A6 et `juce::String::fromUTF8("—")`. Dans `ui/MainEditor.cpp`, lignes 179–180, l’ancienne garde commune de la première ébauche affichait `NO DATA` sur OFF. La garde distingue maintenant OFF avec le tiret et ON sans mesure avec `NO DATA`. Écart repéré à la lecture avant le premier essai. Aucun ancien contrôle modifié pour cette correction.
- **Compilation et préparation.** `ui/TensorControls.cpp:89`, l’assertion de taille refusait 46 contre 47. U01 impose « borne 22 + 4 × 6 + 1 ». Le bouton terminal est compté. Pour `tests/t5b/Editor.cpp`, ajout de la déclaration de `editTensorMemory` par son en-tête et qualification de `Rect` ambigu par `TestRect = juce::Rectangle<int>`, ligne 254. L’export des projets du § 8 doit « faire également produire hors audio les séries aléatoires v9 ». Ancienne ligne 438, seule création du dossier parent. Lignes 446–450, création vérifiée aussi de `v9/` et `draws-v9/` sous le parent pour les deux appels. Les cibles de développement de l’éditeur, de l’hôte et du VST3 ont fini de compiler. Aucune exécution de ces contrôles.
- **Bancs en construction.** `tests/t5b/run.py`, à partir de la ligne 60, restitution prévue d’un FAIL complet CPU ou coût au lieu d’une exception avant synthèse. Lignes 167–194, comparaison ON actif et témoin muet aux trois fréquences, en plus des vérifications séparées. Le plan exige un « effet audible mesurable par différence binaire avec le témoin silencieux de TENSOR » et « Conserver entrées et détails hors du journal agrégé ». `tools/passage-mac/passage-mac.sh`, lignes 307–360, ajout du contrôle de la synthèse exacte « t5b_tests : 17 controles, 0 echecs, 17 criteres rapportes » pour une réussite et de la cohérence du code. Ces modifications restent à vérifier. Les refus sur copies des quatre anomalies CPU du § 8 restent à compléter. Aucune mesure CPU de l’envoi 2.
- **Critère remplacé avant travaux.** Inscription locale au CSV de retrait ligne 19 et dans `docs/REMISE-EN-ORDRE-CI.md` lignes 577–586, décisions du 16 décembre vers 12 h 26 et 14 h 04. Seule l’identité immédiate au retrait physique au front est remplacée par les points 1 à 4 de l’étude. Le refus ci-dessus porte sur le point 3. Aucun changement de seuil, du juge ni des listes à la suite de ce refus.

### État conservé et limites de la publication

- Base Git `e1a56afabf507aac524c51bb36abaf7addca4eda`. Copie locale figée `486d4be486a2f9ceb428662b702a9c3b7fd2672c`, arbre source `96f8defcd23b924ccf0d7d20d23ef54a03d60707`. Les 10 fichiers source, 2 plugin et 5 ui sont en cours de vérification. `source/tensor/`, `source/dsp/`, `tests/known_failures.txt` et `tools/check_results.sh` sont intacts. Copie `work/T5b-20261216-142533/envoi-2-inacheve.patch`, SHA-256 `d3953895ad6bf14ac0367d1f45d7865d47bf736972c5ed26c8b334679376f766`, contrôlée par `git apply --check` sur la base.
- SHA-256 de `tests/t5b/Audio.cpp` `c699c24c52ada8e167a509d9f1015929a2595f0e3e421b83183821a81a5fbc9e`. Exécutable `t5b_audio` `dd40c1d731d6218c133f724fe7bdacac570be19950d481d1bf6f34a5f2b211b8`. Les journaux, les deux extraits et les données complètes sont conservés dans `outputs/T5b-20261216-142533/`. SHA-256 de `echantillons.tsv` `c4fe0ec9cd3fa25755430b79e334f695ab063c57a037ab7f396106f039c1baf1` et de `transitoires.tsv` `1c1defcd37e5fc8f6e8637e9e5206493582d6423ba657d70a934022f025acf39`.
- Aucun passage Mac complet de l’envoi 2. Aucun des 17 verdicts T5B acquis. Le sous-contrôle de T5B-NOTE-01 a échoué. Les six empreintes de cette publication documentaire sont celles de [2f701b81-1](PASSAGES-MAC/2f701b81-1/empreintes.txt). Seuls le rapport, les deux tracés, les deux extraits et le tableau sont versés. Aucun code de l’envoi 2 publié, envoi 3 non commencé, aucun RTSan sur le candidat. Référence `c76bf80` inchangée. Aucun accès à Reason ni à l’installateur.

## Envoi 2 · 16 décembre à 14 h 48 · Même écart après réordonnancement du gain

**Arrêt à la première vérification de la correction.** Le fondu réel de 5 ms ne dépasse le relâchement ordinaire dans aucun des 68 contrôles. L’identité float32 échoue encore pour la source B vers le gain à 44,1 kHz, à l’échantillon 8 488 des deux canaux. Le [point 3 de la consigne de 14 h 46](CONSIGNE-CODEX-T5B.md#écarts-darrondi-du-code-neuf-décision-du-16-décembre-vers-14-h-46) impose « si l'identité exacte n'est pas obtenue après la correction, ou si la cause est autre : arrêt et rapport ». Aucun second essai après la correction. Aucun envoi de produit.

### Modification locale demandée

[Décision de 14 h 46](../DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et cas identiques (Recommandé) ». Par rapport à l’arbre local `486d4be4` de l’arrêt précédent, seule la partie neuve de `source/engine/Engine.cpp` a changé dans le code, 23 lignes ajoutées et 4 retirées. Les indications de lignes ci-dessous concernent cette copie locale.

- **Avant.** Lignes 641, 1055, 1067–1068 de la première version. Mémoriser la valeur de liaison, la pondérer, ajouter la base pour finaliser le gain, puis retrancher la base avant conversion en amplitude.
- **Après.** `selectTensorView` lignes 639–648 et `renderSegment` lignes 1048–1051, 1066–1070 et 1081–1088. Pour une liaison unique vers le gain, prendre d’abord la différence en dB entre le gain effectif et la base. À la descente, multiplier cette différence mémorisée par `1 − s`. À la montée, calculer la contribution courante avant de la multiplier par `s`. Appliquer les limites à la somme en dB relatifs, puis convertir directement cette somme en amplitude. La base n’est réajoutée que pour la lecture de la valeur effective. La base lissée garde son parcours propre. En cas d’inversion, conserver la valeur atteinte.
- **Texte de [l’étude](T5B-FONDU.md).** « À k, appliquer cette valeur multipliée par `1 − s`, puis +0 exact à N. » Au retour, « Partir de +0 et multiplier par `s` la contribution courante de la liaison calculée selon le transport et les nouvelles visites. » L’exigence « Même ordre arithmétique en double, sans contraction flottante » reste à satisfaire dans le binaire. J’ai vérifié cette dernière condition trop tard, après le rendu. Le contrôle initial des options de compilation ne visait pas spécifiquement l’objet du moteur.

### Premier refus conservé et résultat de la reprise

| Exécution isolée du 16 décembre | Coupure avec identité float32 | Retour avec identité float32 | Note seule | Excès, deux fenêtres | Rapport maximal |
|---|---:|---:|---:|---:|---:|
| 14 h 25 min 33 s · premier refus, arbre `486d4be4` | 30/32 | 32/32 | 4/4 | 0 | 1,000000 |
| 14 h 48 min 11 s · après correction, arbre `d9d56d47` | 30/32 | 32/32 | 4/4 | 0 | 1,000000 |

Le Mac a recompilé `Engine.cpp`, reconstruit la bibliothèque du cœur et relié `t5b_audio` sans recompiler le banc. Une exécution de `t5b_audio trans2 --transient`, sortie 1 à 14 h 48 min 12 s. Fichiers des 68 mesures, enregistrements des échantillons et sorties texte comparés octet pour octet avec le refus de 14 h 25. Identité intégrale des deux jeux de traces. Le témoin reproduit les 856 064 valeurs de canal disponibles dans l’étude pour les 32 scènes routées. Le produit en reproduit 856 062.

À 44,1 kHz, le front est à 1 024, la fin du fondu à 1 245. Aucune différence avant garde DC par rapport au retrait physique dès N. Le produit donne `0x363782e5` et le témoin `0x363782e4` à 8 488, soit 2⁻⁴² par canal. Les deux exports PCM 24 bits restent identiques. Les 32 contre-épreuves de bascule nette de chaque sens dépassent bien le témoin. Aucune tolérance ajoutée, aucune appréciation à l’oreille.

[Nouveau tracé 1×](T5B-CAPTURES/9f1a52ec-d9d56d47-arrondi-1x.png) · [2×](T5B-CAPTURES/9f1a52ec-d9d56d47-arrondi-2x.png). Les fichiers suivants ont été vérifiés identiques à ceux de la reprise et restent disponibles sans duplication. [68 mesures](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-transitoires.tsv) · [WAV float32 du produit](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-produit-B-44100-float32.wav) · [WAV float32 du témoin](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-temoin-B-44100-float32.wav).

![Même écart à la coupure de la source B après réordonnancement](T5B-CAPTURES/9f1a52ec-d9d56d47-arrondi-1x.png)

### Constat sur les objets arm64, sans nouvelle exécution audio

Le changement dans l’ordre des opérations du gain **ne suffit pas**. L’inspection des instructions par `otool -tvV` met en évidence deux différences arithmétiques. Une opération fusionnée `fmadd` arrondit une seule fois le produit et l’addition. Deux instructions distinctes arrondissent d’abord le produit, puis la somme.

1. **Courbe du fondu neuf.** Dans `source/engine/Engine.h:337–340`, le calcul de `s` est en double. Dans `Engine.cpp.o`, `renderSegment` contient deux `fmadd` aux décalages hexadécimaux `e2c4` et `e2cc`, pour `6u − 15` puis `10 + u × (6u − 15)`. L’objet `Audio.cpp.o` calcule séparément les produits et les sommes, notamment à `2148–2154`. Il est compilé avec `-fno-fast-math -ffp-contract=off`. La ligne de compilation de `Engine.cpp.o` ne porte pas ces deux options.
2. **Garde DC existante.** Les deux canaux de `renderSegment`, appel ligne 1100, comportent aussi une fusion pour `(x − x1) + r × y1` aux décalages `e7b4` et `e810`. Ce calcul figure déjà dans l’objet de référence de `c76bf80` aux décalages `c510` et `c564`. La garde indépendante du banc n’emploie aucune fusion. Le code historique de `source/dsp/Envelope.h:117–120` reste intact.

Vérification arithmétique du seul polynôme, sans signal audio. Pour chaque position entière `0 ≤ k < N`, calcul de `u = k/N` en double puis comparaison du calcul séparé à celui des deux opérations fusionnées, chacune simulée par un produit et une somme exacts suivis d’un arrondi en double. Pour N = 221, les poids de descente `1 − s` diffèrent à 77 positions. Première différence à k = 99, `0x1.31985ff9613f6p-1` en calcul séparé et `0x1.31985ff9613f7p-1` en calcul fusionné. Pour N = 240, 76 positions, première à k = 58. Ces différences sont établies pour les poids. La première divergence interne du signal double n’est pas localisée. Les traces disponibles comparent l’entrée de la garde au retrait physique dès N et les sorties float32 au témoin. Elles ne départagent pas l’effet des deux fusions du fondu et celui de la garde historique à 8 488.

### État conservé et décision nécessaire

- Base `9f1a52ec02ac1dfc85dcc0c7ab3633ede52b6583`, arbre de travail local `d9d56d476f36fa6a9d447abeeacd91bf2549cf54`, sous-arbre source `453e52c623cd9d22df07bce12909d97b257b5e7a`. Copie `work/T5b-20261216-144811/envoi-2-inacheve.patch`, SHA-256 `cb3a15180ca82845fcdc707761e8f35253ccf679f9e6ae71b322e7c1d4210e67`, vérifiée par `git apply --check` sur la base. Copie du changement de gain seul, journaux de construction, objets et relevés des instructions conservés dans le même dossier.
- Banc `tests/t5b/Audio.cpp` inchangé, SHA-256 `c699c24c52ada8e167a509d9f1015929a2595f0e3e421b83183821a81a5fbc9e`. Exécutable corrigé `0e639bee91d182cf92cc051f19ab1feb61cb3ccc6c109039849e32ebafb5ff19`. Preuves distinctes dans `outputs/T5b-20261216-142533/` et `outputs/T5b-20261216-144811/`. Pour les deux essais, SHA-256 des mesures `1c1defcd37e5fc8f6e8637e9e5206493582d6423ba657d70a934022f025acf39` et des échantillons `c4fe0ec9cd3fa25755430b79e334f695ab063c57a037ab7f396106f039c1baf1`.
- Aucun passage Mac complet de l’envoi 2, aucun des 17 résultats T5B acquis. Sous-contrôle de T5B-NOTE-01 en échec. Aucun essai supplémentaire, aucune mesure CPU ou RTSan du candidat. L’unique ajout hors § 7 dans `probeTensorMatrix` reste local. La comparaison intégrale de MO3-MSG-01 et T2-UI-01 avec `2f701b81-1` est suspendue avant exécution. Aucun nouveau cas historique. Les déclarations des lignes 577–586, 588–592 et du CSV ligne 19 demeurent inchangées.
- Publication limitée au rapport et aux deux nouveaux tracés. Les six empreintes restent celles du [passage conforme 2f701b81-1](PASSAGES-MAC/2f701b81-1/empreintes.txt). Envoi 3 non commencé, référence `c76bf80` maintenue. Aucun accès à Reason ni à l’installateur.

**Proposition au propriétaire après relecture de Claude.** Autoriser une correction locale empêchant les fusions dans le seul calcul neuf des poids et des inversions de fondu. Contrôler les instructions compilées avant toute nouvelle mesure. Conserver intégralement le banc, le témoin, le fonctionnement historique de la garde DC, les options globales, la durée et les seuils. Si la différence persiste, arrêter de nouveau avant toute autre intervention.

## Envoi 2 · 16 décembre à 14 h 53 · Arrêt après vérification des instructions du fondu

**Même écart à 8 488.** Le propriétaire a autorisé dans la conversation une intervention locale supplémentaire après le [rapport a513336a](https://github.com/Labtechno/SUBDESTRUCKT/commit/a513336a084ec75be79a759efd4025dc9e68933e). Réponse du 16 décembre vers 14 h 53 « Oui, corriger localement et vérifier (Recommandé) ». Portée de la question « empêcher ces fusions uniquement dans le calcul neuf du fondu, à vérifier le code compilé avant un nouvel essai, puis à reprendre si l’identité exacte est obtenue ». L’identité exacte manque toujours. Aucun autre essai ni autre changement du produit après le constat.

### Correction et contrôle avant exécution

Le réordonnancement du gain de l’essai de 14 h 48 reste en place. Depuis l’arbre `d9d56d47`, la seule modification du code est dans `source/engine/Engine.h`, lignes 337–351, sept lignes ajoutées. Dans `TensorFade::progress` et `TensorFade::weight`, `#pragma clang fp contract(off)` s’applique uniquement au corps de chacune des deux fonctions. Les expressions et la durée ne changent pas. [Étude, point 1](T5B-FONDU.md#proposition-de-remplacement-du-critère) « Même ordre arithmétique en double, sans contraction flottante. » Le témoin, le banc, les options globales, le parcours ordinaire et la garde DC restent intacts.

Lecture de `Engine.cpp.o` sur le Mac avec `otool -tvV`, avant exécution. Les adresses indiquées ci-dessous sont celles de cet objet, en hexadécimal.

| Calcul neuf | Avant | Après, dans le rendu hôte | Après, dans le calcul de modulation |
|---|---|---|---|
| Courbe quintique | Deux multiplications et additions fusionnées | Multiplications et additions distinctes, additions à `e2c8` et `e2d4` | Additions à `1090c` et `10918` |
| Inversion avant la fin | Addition du produit en une opération | Soustraction, multiplication, addition à `e530`, `e534`, `e538` | Même ordre à `10a3c`, `10a40`, `10a44` |

L’objet du banc `Audio.cpp.o` est identique octet pour octet à celui de 14 h 48, SHA-256 `5b5aa3d77cb36d2c88d20083687847e6b96ffb89c3fd3bb9a3e75276edcdf169`. Les opérations fusionnées de la garde DC des deux canaux restent aux décalages `e7c0` et `e81c` dans le moteur, comme dans le parcours historique. Aucun changement de `source/dsp/` ni de `source/tensor/`.

### Verdict et conservation des preuves

Une exécution isolée de `t5b_audio trans3 --transient`, de 14 h 53 min 37 s à 14 h 53 min 38 s, sortie 1. **Coupure 30/32, retour 32/32, note seule 4/4.** Sur les 68 comparaisons, zéro saut excessif dans les deux fenêtres. Rapport maximal 1,000000. Les contre-épreuves de bascule nette dépassent le témoin dans les 32 cas de chaque sens. Aucune différence avant garde DC avec le retrait physique dès N. L’identité de la sortie complète avec le témoin indépendant échoue en coupure de la source B à 44,1 kHz. Une trame, 8 488, canaux gauche et droit, produit `0x363782e5` et témoin `0x363782e4`, écart 2⁻⁴² par canal. Les 856 062 autres valeurs routées correspondent. Les exports PCM 24 bits sont identiques.

Les trois sorties texte, les trois tableaux de 68 mesures et les trois enregistrements des échantillons sont identiques octet pour octet, vérification effectuée sur les fichiers conservés séparément. La série de 14 h 25 demeure le premier refus. La correction du gain puis la suppression vérifiée des fusions du fondu ne suffisent donc pas à expliquer la divergence. **La responsabilité de la garde DC reste à établir.** La comparaison avant garde dès N porte sur le retrait physique, sans relever les états internes en double depuis l’origine face au témoin.

![Écart par trame pour la coupure de la source B](T5B-CAPTURES/a513336a-fb804c22-identite-1x.png)

[Tracé 1×](T5B-CAPTURES/a513336a-fb804c22-identite-1x.png) · [2×](T5B-CAPTURES/a513336a-fb804c22-identite-2x.png) · [Mesures identiques aux trois essais](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-transitoires.tsv) · [Extrait du produit](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-produit-B-44100-float32.wav) · [Extrait du témoin](T5B-CAPTURES/e1a56afa-486d4be4-fondu-5ms-temoin-B-44100-float32.wav). Les deux nouveaux extraits comparés aux deux fichiers déjà versés sont identiques à leurs homologues.

- Base `a513336a084ec75be79a759efd4025dc9e68933e`, arbre de travail non publié `fb804c2253643d72699d34438eacee9790822d10`, sous-arbre source `2ee791f45fc7ccdf3a8963d2c1a490e606cb5964`. Copie `work/T5b-20261216-145310/envoi-2-inacheve.patch`, SHA-256 `7692c1b1e9cd5175f498c92b7a6a903fd63832ceb558e26497dfc76e35a4a917`, applicabilité vérifiée sur cette base. Objet moteur `851959724456a7eb2b505aba95369730d194b35d09fdddadf6a334857e73e02b`. Exécutable `26d818b439e67e722877e1b02bfe952879eae2b5bc8b70d5235332886d9aa109`.
- Preuves locales dans `outputs/T5b-20261216-145310/`, les deux précédentes séries restent dans les dossiers `142533` et `144811` du même jour. Les SHA-256 des traces sont ceux indiqués au relevé de 14 h 48. Trois refus isolés du sous-contrôle de T5B-NOTE-01 avec fondu de 5 ms. Aucun passage Mac complet de l’envoi 2, aucune mesure CPU ou RTSan du candidat et aucun des 17 résultats T5B acquis. Le test historique `probeTensorMatrix` reste à contrôler sur les deux lignes intégrales de MO3-MSG-01 et T2-UI-01. Aucun autre témoin historique ajouté.
- Seuls ce rapport et les deux nouveaux tracés sont publiés. Les six empreintes restent celles du passage conforme `2f701b81-1`. Le code de l’envoi 2 reste local et l’envoi 3 n’a pas commencé. Le verrou `c76bf80` est inchangé. Aucun accès à Reason ni à l’installateur.

**Prochaine décision proposée après relecture de Claude.** Un diagnostic séparé, uniquement sur copie, pourrait comparer les entrées en double de la garde DC depuis l’échantillon zéro puis isoler les deux ordres d’arrondi de cette garde sur une même suite d’entrées. Cette comparaison nécessiterait une nouvelle autorisation. Aucune modification du DSP historique, du témoin, du banc ou des seuils proposée à ce stade.

## Envoi 2 · 16 décembre · Preuve de la garde DC et alignement à 15 h 19

**Les quatre conditions de la décision de 15 h 01 sont réunies.** L’écart d’un bit provenait de l’arrondi de la garde du témoin indépendant. Le produit conserve la garde historique. Après alignement du seul calcul du témoin, coupure **32/32**, retour **32/32**, note seule **4/4**, rapport maximal au relâchement ordinaire **1,000000**. Les deux fenêtres et l’identité complète float32 sont satisfaites dans les 68 cas. La bascule nette dépasse le témoin dans les 32 cas de chaque sens comme attendu.

### Diagnostic sur copie, avant toute modification

[Décision du propriétaire](../DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, si c'est prouvé (Recommandé) » (« Codex continue seul si la preuve est complète. Sinon, il s'arrête. Le calcul neuf du fondu reste vérifié indépendamment ; je contrôle la preuve après coup. »). La copie distincte reprend l’arbre `fb804c2253643d72699d34438eacee9790822d10`. Les fichiers d’origine sont identiques avant et après le diagnostic. [Méthode et programme](T5B-GARDE-DC/) · [Options](T5B-GARDE-DC/compilation.txt) · [Instructions arm64](T5B-GARDE-DC/otool.txt) · [Bilan par canal](T5B-GARDE-DC/bilan.tsv) · [Relevé hexadécimal complet du cas B](T5B-GARDE-DC/coupure-44100-Source-B.tsv.gz).

1. Aucun écart au verrou par `git diff --exit-code c76bf80 -- source/dsp/`. L’objet de `c76bf80` contient les instructions `fmadd` des deux canaux. La classe A compilée seule avec le même compilateur et les mêmes options contient `fmadd` à `004c`.
2. De 0 à 14 335, les **974 848** entrées des 68 canaux coïncident bit à bit entre moteur et témoin. Aucune divergence de `x1`. Les données de l’interface de la bibliothèque intacte et du moteur observé sont identiques.
3. États et sorties en double puis en float32 identiques pour A, B (`std::fma`) et le produit sur **974 848/974 848** positions. La forme C à opérations séparées reproduit le témoin initial à **974 848/974 848** positions.
4. Coupure de B à 44,1 kHz, deux canaux. Première divergence en **sortie double à 4**, `0x3dcc4d02164b65c5` contre `0x3dcc4d02164b65c4`. L’état `y1` diverge à 5. Le front n’arrive qu’à 1 024. Premier écart float32 à 8 488. En fournissant à B la seule entrée du témoin, on retrouve `0x363782e5` à 8 488 sur les deux canaux et l’identité entière avec le produit.

Les 34 fichiers stéréo compressés sont dans `outputs/T5b-20261216-151347-DC/`. Le [manifeste des SHA-256 individuels](T5B-GARDE-DC/SHA256SUMS), vérifié sur les 34 fichiers, a pour SHA-256 `0cfb81b759755f75722f64c1346b26ce381e81a9c589278d957d4f47e64a570c`. Celui du relevé complet de B est `65adfddc8b40f6455b27065723591cfbc8d9471bdc3670d8e8e0d49110505ddb`.

### Adaptation conditionnelle et vérification

Conformément à [l’étude, point 3](T5B-FONDU.md#proposition-de-remplacement-du-critère), reproduire « la garde DC native à 5 Hz avec son historique complet sur chaque canal ». Déclaration dans la copie locale de `docs/REMISE-EN-ORDRE-CI.md` avant l’adaptation. Dans `tests/t5b/Audio.cpp`, `transients`, lignes d’origine 327–328 et 377, l’appel `dc.process(expected)` de l’ancien témoin compilé sans fusion est remplacé par le calcul autonome `std::fma(r, y1, expected - x1)` et l’avancement des deux états, lignes 327–331 et 380–383. Même coefficient à 5 Hz. La référence est la classe A figée. Le polynôme du banc demeure sans contraction. Aucun changement de seuil, durée, fenêtres, retrait physique, options ni produit.

Le [rendu isolé du 16 décembre à 15 h 19 min 34 s](T5B-GARDE-DC/apres.tsv) donne le code 0. La bibliothèque du moteur est identique à celle de 14 h 53. Sur les 454 784 trames enregistrées, seule une trame stéréo du témoin change, à 8 488 sur B. Les sorties du produit, du retrait et du relâchement restent identiques. Les trois refus antérieurs sont conservés. [Tracé 1×](T5B-CAPTURES/7a241600-fb804c22-garde-1x.png) · [Tracé 2×](T5B-CAPTURES/7a241600-fb804c22-garde-2x.png).

La présente publication se limite aux documents de preuve, au programme de diagnostic externe et aux captures. Les six empreintes restent celles du passage `2f701b81-1`. L’alignement du banc et sa déclaration appartiennent à l’envoi 2 encore local. Le transitoire est conforme. Les autres contrôles et le passage Mac complet sont distincts et restent à valider avant publication du produit.

## Envoi 2 · 16 décembre vers 15 h 30 · Arrêt sur la préparation de UI04-DECO

Les quatre points de preuve et les 68 contrôles du fondu sont conformes. [Preuves de la garde DC publiées sous 0444c476](https://github.com/Labtechno/SUBDESTRUCKT/commit/0444c476f07f3dcd2c6a30929ba76935e8f487e2), [ARCH-G4 n° 509](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49819054379). Les contrôles de développement qui ont suivi font apparaître **un seul nouveau FAIL historique, UI04-DECO**. La fonction concernée est intacte. Aucune publication du produit ni lancement du passage complet de l’envoi 2.

### Contrôles de développement sur le Mac

| Exécution | Résultats | Comparaison au [relevé 2f701b81-1](PASSAGES-MAC/2f701b81-1/resultats.txt) |
|---|---:|---|
| Moteur | 246 dont 8 FAIL | 246 verdicts identiques |
| Wrapper | 340 dont 21 FAIL | 339 verdicts identiques. Seul UI04-DECO passe de PASS à FAIL |
| Hôte VST3 | 5 PASS | 5 verdicts identiques |
| Banc audio T5b | 5 PASS après correction de la chronologie attendue pour CC123 | Deux fois 100 000 bascules et 500 publications, zéro allocation ou libération. Retour et coupure conformes dans les deux fenêtres |
| Banc éditeur T5b | 8 PASS après correction de la durée du Gate d’essai | Deux VST3, états, refus, aides, affichage, annulations, accès clavier et repos OFF |

Les **13 PASS isolés sur 17** laissent DEFAULT, OFF, ON et CPU à vérifier ensemble avec les autres campagnes. Aucun verdict global, CPU ou RTSan du candidat. Les 29 FAIL des deux premières lignes comprennent les 28 de référence. Tous les refus antérieurs du fondu restent consignés. Lors d’une première tentative en environnement restreint, le processus du banc `subdestruckt_wrapper_tests` (70171) s’est terminé par SIGSEGV avant les résultats. Le rapport macOS du 16 décembre à 15 h 22 min 30 s situe l’erreur dans `PopupMenu::getParentArea` pendant `testR2FAsync`. Le journal signale une connexion invalide à `hiservices-xpcservice`. Le même binaire avec accès aux services graphiques est allé au bout. Ce constat concerne le processus de test. Aucune manipulation de Reason ni de l’installateur.

### Diagnostic et décision nécessaire

- `tests/wrapper/Ui04Tests.cpp`, `testUi04Operations`, lignes 1053 et 1107–1109. Le test exige à la fois l’identité, l’action et `button.getWantsKeyboardFocus()`. Les quatre pistes ont chacune leurs 64 identifiants. Le détail donne « 0 manquants, 12 non relies ». Le compteur général « non relies 0 » de la ligne RESULT est distinct du compteur TENSOR `tensorUnwired`. Le texte de la ligne reste identique hors verdict, avec 688 boutons, 28 entrées d’état et 149 listes dont 12 paramètres d’action. UI04-OPS reste PASS, ligne identique sur 214 octets.
- Le [§ 4](T5B-PLAN.md) prévoit « RUN, RESET et RESYNC sont grisés ». Sur OFF, `ui/TensorControls.cpp:131–135` désactive les trois commandes. Le contrôle neuf `tests/t5b/Editor.cpp:1073` le vérifie. JUCE 9.0.6, `juce_Component.cpp:2921–2924`, renvoie `flags.wantsKeyboardFocusFlag && ! flags.isDisabledFlag`. Trois boutons désactivés sur quatre pistes expliquent les 12 refus de focus. Les gestes de l’utilisateur et les contrôles du produit sur OFF doivent rester inchangés.
- La [décision de 14 h 16](CONSIGNE-CODEX-T5B.md) exige « un contrôle historique absent du § 7 ». Le § 7.4 cite explicitement UI04-DECO et UI04-OPS. Le § 7.2 ne prévoit aucune modification de `testUi04Operations`. La règle des bornes à 782 ne s’applique pas. Aucune modification ni tentative dans cette fonction.
- **Proposition soumise au propriétaire.** Ajouter uniquement `fx.p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.0f);` après la ligne 1012 de la copie de travail, avant tout geste du scénario. Conserver intégralement les assertions de focus et de présence. Vérifier les lignes complètes de UI04-DECO et UI04-OPS contre `2f701b81-1` et le retour à zéro du compteur TENSOR. Arrêt si l’ajout ne suffit pas. Aucun accord présumé.

### Corrections déclarées avant passage dans la copie de travail

La mise sur ON de `tests/wrapper/R2OTests.cpp:6840`, `probeTensorMatrix`, est conforme à la décision de 14 h 16 « Oui, et tout cas identique (Recommandé) ». Aucune autre ligne changée dans la fonction. L’alignement de la seule garde du témoin est déclaré aux lignes 594–598 de `docs/REMISE-EN-ORDRE-CI.md`. Les nouvelles déclarations figurent aux lignes 600–609.
- `tests/t5b/Audio.cpp`, `safety`, T5B-RUN-01. Ancienne ligne 1166 après CC123, `VERIFY(r.bridge.emitted() == 64 && Access::gate(r.e));`. Le § 2.3 exige « CC123 garde sa règle de réarmement ». T1 figé impose `static constexpr int minOffBatches = 2;` (`source/tensor/Sequencer.h:256`) et `if (!allowAttack || output_.gate != 0 || lowBatches_ < minOffBatches)` (`Sequencer.cpp:464`). En Legacy à 95 % sur 32 lots, il ne reste qu’un lot bas. Lignes 1161, 1167–1178, exiger `pitch.recorded == 64 && pitch.choice.reason == tensor::MutationReason::TemporalSuppression` à 2 048, aucune attaque jusqu’à 4 096, puis `r.bridge.emitted() == 68 && Access::gate(r.e) && Access::held(r.e, 68, true) && Access::retriggers(r.e) == beforeRelease + 1` et maintien de 68. CC120 reste vérifié 65 échantillons après cette attaque. Échec isolé conservé, puis 5/5. Aucun changement dans `transients` au titre de cette correction.
- `tests/t5b/Editor.cpp:61`, `playable`, T5B-HOST-01, T5B-STATE-01 et T5B-BAD-01. L’initialisation `{118, 100, false, 100}` échouait avant les exercices. T1 figé refuse `lengthPercent < 1 || lengthPercent > 99` (`source/tensor/Sequencer.cpp:89`). Utiliser `{118, 99, false, 100}`. Maintenir `REQUIRE(editTensorMemory(s.tensor, 0, a).changed());` et exiger en plus le décodage des 64 pas avec la note 54, le niveau 118, une durée de 99 %, aucune liaison de notes et une probabilité de 100 % (lignes 63–70). Trois échecs initiaux conservés, puis 8/8.
- Préparation déjà décrite au [rapport de 14 h 25](TENSOR/T5B-RAPPORT.md), `tests/t5b/Editor.cpp`. Pour « Vérifier les six préfixes du § 3 », remplacer la lecture continue de champs après en-têtes (314–315 et 323) par la lecture de chaque ligne de données sans ses commentaires et sans champ supplémentaire (316–331 avant les ajouts de `playable`). Aucun filtrage des octets pour les empreintes. Pour « état RUN et PLAY dans l’Inspector affichent “—” », remplacer l’attente `kTelNoData` sur OFF par `juce::String::fromUTF8("—")` (1120 puis 1132 avant ces ajouts). Distinguer OFF et ON sans mesure dans `ui/MainEditor.cpp:179–180`. Autres préparatifs avant essai au même rapport, dont la borne U01 `22 + 4 × 6 + 1` et les deux dossiers d’export v9.
- § 6.1 et § 8, « effet audible mesurable par différence binaire avec le témoin silencieux de TENSOR » et « Conserver entrées et détails hors du journal agrégé ». `tests/t5b/run.py`, lignes 69–126, 142, 150 et 182–210. Au lieu de perdre un refus complet avant synthèse, le transmettre et contrôler sa justification. Conserver les entrées et comparer aussi les rendus actifs au témoin silencieux aux trois fréquences. `tests/t5b/check-inventory.sh:22–24,61–128` et `tools/passage-mac/passage-mac.sh:307–360`, vérifier la multiplicité, les verdicts, la synthèse exacte et le code de sortie. Sur copies synthétiques, cas nominal accepté, seul double non-concluant concordant associé au code 2 et huit anomalies refusées. Ces essais ne mesurent pas la CPU. Le juge, les seuils et les listes historiques restent intacts.

Vérification de `probeTensorMatrix` en développement sur les lignes RESULT complètes de `2f701b81-1`, fin de ligne comprise. MO3-MSG-01, 257 octets identiques, SHA-256 `d83469ddb620f3479c57711b83da3cfc26d339824c5340d5dffefd9d286bb252`. T2-UI-01, 115 octets identiques, SHA-256 `b245fbbe622ba10c4506f6de9a1659b2dfae2c0888369a52b4ff2a265b629601`.

### Captures et conservation

Les vues brutes de développement sont désignées par leur base et leur arbre local. [OFF 1×](T5B-CAPTURES/0444c476-34875753-T5B-OFF-V1-1x.png) · [OFF 2×](T5B-CAPTURES/0444c476-34875753-T5B-OFF-V1-2x.png) · [ON 1×](T5B-CAPTURES/0444c476-34875753-T5B-ON-V1-1x.png) · [ON 2×](T5B-CAPTURES/0444c476-34875753-T5B-ON-V1-2x.png). Sur ON, zéro pixel différent hors touche, en V1 et CV-A aux deux échelles. Au repos OFF, 0 rafraîchissement sur 30 dans les quatre configurations, visible et masqué.

- Base `0444c476`, arbre local `34875753a752f6989d457e6ac785192dcbd2620d`. Sauvegarde `work/T5b-20261216-151347-DC/ui04-deco/envoi-2-inacheve.patch`, vérifiée par `git apply --check`, SHA-256 `cd3d6f8d88ebf95596c788d6246d7f57759a7c40bb92ef5bd4e12a355397d4ed`.
- Journaux et captures dans `outputs/T5b-20261216-151347-DC/controles/`. SHA-256 de leur manifeste `ee75c6922eaea3d27f1c144dcbfcc0f58bd70f204ec5012018b9102885425eba`. Les 34 relevés du diagnostic sont conservés dans le dossier parent.
- Seuls ce rapport et quatre captures sont versés. Les six empreintes restent celles du passage conforme `2f701b81-1`. Les 80 fichiers de l’envoi 2 restent locaux. Aucun changement de `source/tensor/`, `source/dsp/`, `tests/known_failures.txt`, `tools/check_results.sh` ou de la référence `c76bf80`. Envoi 3 en attente.

## Envoi 2 · 16 décembre · Interrupteur à 782 paramètres

**Passage Mac 3399766d-1 conforme.** Commit local mesuré `3399766dc8b7f131491104d6280d8250a23a9dfb`, lancé à 15 h 54 min 46 s, durée 1 101 s (18 min 21 s). Premier et seul passage de cet envoi. [Registre](PASSAGES-MAC/REGISTRE.md) · [Résultats et barrière](PASSAGES-MAC/3399766d-1/resultats.txt) · [Mesures CPU](PASSAGES-MAC/3399766d-1/cpu.txt) · [Mac](PASSAGES-MAC/3399766d-1/machine.txt) · [Empreintes](PASSAGES-MAC/3399766d-1/empreintes.txt).

- **682 résultats uniques, 654 PASS et 28 FAIL**, les 665 verdicts de l’envoi 1 sont reconduits exactement. La barrière brute conserve les 9 échecs documentés et les 19 refus individuels de référence. Ni nouvel échec ni résultat absent. L’inventaire INV-01, les vérifications sur copies de l’inventaire T5b, les 40 contrôles FM et les cinq essais sur le VST3 local sont conformes.
- T1 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et verrou 3/3. Le Mac reste le seul juge du passage. Les contrôles RTSan de GitHub se déclenchent avec la publication et seront signalés dans la clôture selon leur disponibilité.
- Archive conservée hors dépôt, `~/DEV/SUBDESTRUCKT-PASSAGES-MAC/3399766d-1.tar.gz`. SHA-256 recalculé `2dffbcae0be9a45570cced53e08322497951d7a9ca85d75c7d9b0c3ea19c4a7b`. Les quatre relevés correspondent à l’archive, avec l’empreinte de l’archive elle-même ajoutée après fermeture dans `empreintes.txt`. Les 63 empreintes de binaires y figurent. Le lanceur efface ses compilations temporaires après succès.
- Les [24 PNG](T5B-CAPTURES/) à 1× et 2× proviennent directement de cette archive. [OFF 1×](T5B-CAPTURES/3399766d-T5B-OFF-V1-1x.png) · [ON 1×](T5B-CAPTURES/3399766d-T5B-ON-V1-1x.png) · [OFF 2×](T5B-CAPTURES/3399766d-T5B-OFF-V1-2x.png) · [ON 2×](T5B-CAPTURES/3399766d-T5B-ON-V1-2x.png). Les vues CV A et les positions haute et basse à 960 × 640, zoom 150 %, portent le même préfixe `3399766d-`.

### Reprise du 16 décembre à 15 h 43

Le chef de projet a validé le [diagnostic de la garde DC](T5B-GARDE-DC/) après recalcul des 28 672 lignes du cas B. Le premier refus UI04-DECO et les trois refus du fondu restent au bilan ci-dessus. [Déclarations des adaptations](../REMISE-EN-ORDRE-CI.md), lignes 577–626 dans le commit mesuré. Les deux mises sur ON de cette reprise sont chacune une seule ligne avant les gestes. Les assertions sont conservées.

[Décision de 15 h 43](../DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et tout cas identique (Recommandé) » (« Même ajout sans arrêt pour un autre ancien test qui échouerait pour cette seule raison, avec un résultat identique à avant. Évite un nouvel arrêt pendant le passage complet. Je contrôle chaque cas après coup. »).

- `tests/wrapper/Ui04Tests.cpp:1013`, `testUi04Operations`. [Plan § 4](T5B-PLAN.md) « RUN, RESET et RESYNC sont grisés. » Sur OFF, JUCE refuse le focus de ces trois boutons désactivés sur les quatre pistes. Premier refus de UI04-DECO conservé dans la section précédente. Une seule ligne avant le premier geste pour rétablir l’état de lecture initial des contrôles du § 7.4, `fx.p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.0f);`. Assertions de focus et de présence intactes. Le banc T5B-UI-01 vérifie toujours la désactivation sur OFF.

Contrôles de développement sur le Mac, avant passage. Premier essai des 28 résultats T5, 25 PASS et 3 FAIL, dont les causes sont distinctes.

- `tests/t5/Grid.cpp:453`, `grid::rhythm`, T5-GATE-01, cité au [§ 7.4](T5B-PLAN.md) sans « activer ». [Décision de 15 h 43](../DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et tout cas identique (Recommandé) » (« Même ajout sans arrêt pour un autre ancien test qui échouerait pour cette seule raison, avec un résultat identique à avant. Évite un nouvel arrêt pendant le passage complet. Je contrôle chaque cas après coup. »). Le scénario chargeait une mémoire remplie et T5 rendait implicitement le lot. Le § 2.1 impose sur OFF « Aucun lot rendu, aucune découpe audio supplémentaire, aucun tirage de lecture. » La liste affiche Logical V1, mais le séquenceur reste en Legacy car `TensorBridge::renderBatch` applique la politique. Premier échec ligne 503. Unique ajout avant `load` et le premier bloc, `r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);`. Aucune assertion changée. La ligne RESULT attendue, fin de ligne comprise, fait 60 octets, SHA-256 `59002e77bb2f7c9c632227bad8dad71e7fcfbbb21bf4b075a66f57ecfbd06b20`.
- Règle 3 du [§ 10](T5B-PLAN.md), S10. T5-LIVE-01, `tests/t5/Memories.cpp:367,383`, premier bloc de 64 échantillons, projet vierge sur ON et transport arrêté. Trame valide indue. Le § 2.1 demande « Préserver le chemin initial ON de T5 et ses arrêts ordinaires. » Dans `source/engine/Engine.cpp:785–787,944–945,1004`, remplacer `tensorClocked_ = tensorEnabled_` par `tensorClocked_ = tensorEnabled_ && (tensorActive_ || mod_->usesTensor)`, activer aussi à la prise d’une MATRIX concernée sur ON et suivre uniquement l’horloge si aucun lot n’est rendu. Contrôle révélateur intact.
- Règle 3 du § 10, U02. T5-SCOPE-01, `tests/t5/Composition.cpp:546–548,688`, premier choix de composition refusé sur OFF après deux changements de paramètres. La cible épinglée restait la même et la vue gardait une révision périmée. Le § 2.3 maintient « Écrire, composer, RANDOM de TENSOR, ALTER, effacer, copier et coller restent disponibles sur OFF sans le rallumer. » Dans `ui/TensorView.cpp:221–226`, la branche OFF appelle `loadDocument()` avant affichage. Cette fonction vérifie la révision et la cible et évite le décodage et la synchronisation quand elles sont inchangées. Aucun accès direct au moteur ni à la télémétrie de lecture sur OFF. Test laissé sur OFF et inchangé.

Les deux contrôles révélateurs des défauts de S10 et U02 sont inchangés entre les deux essais. Le second donne **28/28**. Contrôle séparé des rendus après ces corrections, DEFAULT, OFF et ON conformes. Lors d’une vérification préalable des formats, une erreur de lancement de Codex a associé le pilote de lecture de T5 à la nouvelle organisation des fichiers v9. L’ancien pilote cherchait `timing.state` à la racine au lieu de `v9/timing.state` et s’est interrompu avant lecture. Après compilation des pilotes prévus sur les sources de référence, les 388 témoins, 16 projets v8, 16 v9 et 1 200 tirages ont passé leurs contrôles sans changement du dépôt. Les journaux de développement sont conservés dans `outputs/T5b-20261216-1543/`, manifeste SHA-256 `af01c70dacc9165bf05eb51774554d2e20ab4460841fb840222cb15cedf04c09`.
### Vérification des scénarios historiques

La décision de 14 h 16 couvre `probeTensorMatrix`, celle de 15 h 43 couvre `testUi04Operations` et un seul autre scénario, `grid::rhythm`. Les sept lignes RESULT suivantes coïncident octet par octet entre le [relevé de départ](PASSAGES-MAC/2f701b81-1/resultats.txt), le relevé mesuré et les journaux bruts correspondants de l’archive. Chaque empreinte inclut la fin de ligne LF.

| Résultat | Octets avant et après | SHA-256 commun |
|---|---:|---|
| UI04-DECO | 181 | `d3634a24e10537f56da0b4857f42de07c1017b81b8e60494921850bcff98564a` |
| UI04-OPS | 214 | `2cb3b40aea1c10928a05d1231c5c4686054801d50c611030d1d915f3e1545681` |
| MO3-MSG-01 | 257 | `d83469ddb620f3479c57711b83da3cfc26d339824c5340d5dffefd9d286bb252` |
| T2-UI-01 | 115 | `b245fbbe622ba10c4506f6de9a1659b2dfae2c0888369a52b4ff2a265b629601` |
| T5-GATE-01 | 60 | `59002e77bb2f7c9c632227bad8dad71e7fcfbbb21bf4b075a66f57ecfbd06b20` |
| T5-LIVE-01 | 71 | `a2487179c0b743e941c63f8a796bf95738e8dfa82abe6c22aa3f6a23875d0823` |
| T5-SCOPE-01 | 61 | `5f49e2ce639bfb93cbab4c12580888549e8fbdba8afb721e323dbcb1e6ce11e2` |

Le compteur interne UI04-DECO / OPS indique 4 pistes de 64 identifiants, zéro manquant et **0 commande non reliée** après les 12 refus. Décomptes du § 7.4 avant et après, sans retrait de cible.

| Contrôles | Envoi 1 | Envoi 2 |
|---|---|---|
| LOCK-ST-01 | 1 406 paramètres relus, 156 ajouts au défaut | 1 406 relus, 158 ajouts au défaut |
| ST-02 et G-21 | 40 v1, registre 781 | 40 v1, registre 782 |
| AUT-05 et AUT-07 | 781 paramètres, 684 v1/v2, une migration et deux cas Drone | 782 paramètres, 684 v1/v2 et mêmes cas |
| RI-TIP-01/02 | 563 bulles, 240 contextes dont 24 TENSOR, maximum 376 × 252, 5 positions | 566 bulles, mêmes contextes, maximum et positions, aucun débordement |
| RI-TIP-03, constat de l’ancien calcul | 391/563 | 392/566 |
| TRK-MAP | 36 pistes et 84 segments, trois zooms | Identique, aucun écart |
| UI04-DECO et UI04-OPS | 688 boutons, 28 entrées, 149 listes dont 12 paramètres d’action, zéro opération absente | Identique |
| UI04-CLIP | 20 484 historiques et 1 376 TENSOR | 20 484 historiques et 1 424 TENSOR. Les 646 troncatures, 68 sorties et 36 chevauchements sont historiques. Zéro onglet tronqué |

Les six contrôles T5-MICRO, GATE, SCOPE, COMPOSE, DIAG et BAR restent conformes. AUD-01 mesure 773 effets, dont les 47 de TENSOR, neuf exceptions justifiées et zéro paramètre sans effet. Les quatre suites de références n’ajoutent aucun échec. Aucun accès à Reason ni à l’installateur.

### Mesures du produit

- Transitoire à 5 ms, 32/32 coupures, 32/32 retours et 4/4 notes seules aux deux fenêtres, aucun dépassement. Rapport maximal au relâchement ordinaire 1,000000. Les deux séries de 32 bascules nettes sont bien discriminées. Les [68 lignes issues du produit](T5B-GARDE-DC/apres.tsv) et les 454 784 trames enregistrées sont identiques octet pour octet à celles du commit mesuré, dans `out/t5b/audio/` de l’archive. SHA-256 de `transitoires.tsv`, `dd443e0baa689d387f24617cc32c26e6624d465ac955561c7c34580607d0b16d`. SHA-256 de `echantillons.tsv`, `e6f2ec9de20526143eaaf0083e921b0c57df00936ecda57ac2939e45e2c9f8cb`.
- T5B-DEFAULT-01, 84 rendus identiques à `755d9a5`. T5B-OFF-01, trois séries de 84 rendus identiques au témoin sans TENSOR, notes et courbes discriminantes aux trois fréquences. T5B-ON-01, 84 scènes et trois lectures actives identiques à `c76bf80`, latences et événements compris. Altération volontaire d’un bit détectée dans les trois campagnes. Les sept presets, les six binaires actifs et leurs six traces sont archivés.
- T5B-NOTE-01, 64 positions × 23 cas. MATRIX, 576 cas. T5B-RT-01 sur Mac, 100 000 bascules et 500 publications concurrentes dans chacun des deux contextes, 64 liaisons, saturation, 10 Panic et 576 Gate par contexte. Zéro allocation ou libération. Le volet instrumenté RTSan relève du passage GitHub en arrière-plan.
- Anciennes lectures T2 et T3, 388 témoins par comparaison, 16 v8 croisés, 16 v9 et 1 200 tirages migrés avec leurs presets inchangés. Contrôle du refus atomique des 16 cas par version. Dans `out/t2/states-v9-sha256.txt`, 2 416 lignes.
- VST3 local chargé sans installation. La table de 781 paramètres reste le préfixe exact de celle à 782. Le dernier a l’indice 781, l’identifiant 1612275372, le nom « TENSOR On/Off » et le défaut 0. Huit automatisables sur 47 pour TENSOR. Le journal de dix blocs vérifie notamment 0,499 → OFF, 0,5 → ON, 1 puis 0 → OFF et 0 puis 1 → ON. Les paramètres propres à JUCE sont relevés à part.

### Coûts observés sur le Mac

Aucun cas invalide au premier essai, aucune reprise, aucun non-concluant. 32 configurations, huit remplacements et 114 688 prises vérifiées. Plus grands écarts mesurés en points de charge, les deux colonnes étant maximisées séparément.

| Série | Cas | Médiane | 95e centile |
|---|---:|---:|---:|
| T2 à vide | 8 | +0,031350 | +0,043650 |
| T2 en charge | 8 | +0,023438 | +0,012506 |
| T3 à vide | 8 | +0,068850 | +0,075000 |
| T3 en charge | 8 | +0,150000 | +0,168750 |
| T3 en remplacement | 8 | +0,100050 | +0,112500 |

Les deux ralentissements d’au moins 100 µs par bloc ont été refusés dès le premier essai. À vide, +7,490625 et +7,318800 points. En charge, +7,493700 et +7,331175. Coût additionnel total de la méthode 6,633 s, dont 6,047 s de témoin.

| T5-COST-01, 300 ticks après 30 de chauffe | Médiane (ms) | 95e centile (ms) | Maximum isolé (ms) |
|---|---:|---:|---:|
| 1 440, KEYS | 0,300 | 2,931 | 3,781 |
| 1 440, CV A | 1,084 | 4,646 | 23,036 |
| 960, KEYS | 0,209 | 1,666 | 3,512 |
| 960, CV A | 1,218 | 4,177 | 10,727 |

Les limites de 8 et 16 ms portent sur la médiane et le 95e centile. Le pic à 23,036 ms figure donc au bilan avec le PASS. Aucune repeinture globale. Au repos OFF, 0/30 invalidation dans les quatre cas, 0/30 masqué, zéro reconstruction. Hors touche, zéro pixel différent sur les vues ON calées en V1 et CV A aux deux densités.

### Écarts du produit par rapport au verrou

[Plan approuvé](T5B-PLAN.md), [décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) et [étude du fondu](T5B-FONDU.md). Les 17 fichiers autorisés totalisent 653 ajouts et 139 retraits de lignes dans le produit. Aucune différence dans `source/tensor/` ou `source/dsp/`. Les listes historiques, le juge CPU et `tools/check_results.sh` restent intacts.

| Repère | Fichier | Modification mesurée |
|---|---|---|
| S01 | `source/core/ParamTable.inc` | Ajout final du seul booléen `tensor.enabled`, version 10, OFF par défaut. Les 781 entrées antérieures sont conservées. |
| S02 | `source/core/StateCodec.h` | Lecture jusqu’à v10 et description de la section 2. Le bit reste dans la table des paramètres du projet. |
| S03 | `source/core/StateCodec.cpp` | v9 à 46 réglages, v10 à 47. Lecture stricte. Pour un ancien projet v8 ou v9, ON si une mémoire comporte des données AB ou CD ou si la MATRIX contient une liaison TENSOR en Source ou Via. Écriture v10 si le bit diffère du choix implicite ou si le contenu TENSOR l’exige. Sinon conserver les formats minimaux v6 à v8. Les presets restent sonores. |
| S04 | `source/core/PresetOps.cpp` | Conserver le refus d’une section de projet dans un preset et citer la version réellement lue. |
| S05 | `source/engine/ModRuntime.h` | Stocker la seconde vue de MATRIX, les indices de liaison et les dépendances des destinations dans des tableaux de taille fixe. |
| S06 | `source/engine/ModRuntime.cpp` | Compiler hors audio la vue ON et la vue OFF, après retrait complet des liaisons TENSOR, Via compris. Précalculer les correspondances par identifiant et la propagation par macros. |
| S07 | `source/engine/TensorBridge.h` | Séparer l’état actif et les nouvelles visites des pistes pour le direct et l’export. Avancer l’horloge seule et protéger la publication de lecture. |
| S08 | `source/engine/TensorBridge.cpp` | Sur OFF, suivre le transport sans jouer, arrêter une fois T1, abandonner le reliquat et purger les commandes. À la reprise, utiliser le repère courant et attendre une nouvelle visite par piste. |
| S09 | `source/engine/Engine.h` | Distinguer choix demandé et accepté. Garder les états de transfert et de fondu dans le moteur, avec progression quintique et inversions sans contraction flottante. |
| S10 | `source/engine/Engine.cpp` | Prendre le changement au premier échantillon du bloc cohérent. Relâcher seulement la tenue TENSOR, préserver clavier et pédale. Transférer les liaisons et leurs historiques. Le fondu de 5 ms porte sur leurs seules contributions. L’extension de 14 h 04 à `renderSegment` traite le gain en transition avant garde DC et limiteur. Maintenir le chemin normal hors transition. |
| P01 | `plugin/PluginProcessor.h` | Exposer le choix demandé à la vue. Refuser RUN, RESET et RESYNC sur OFF. |
| P02 | `plugin/PluginProcessor.cpp` | Lire la révision avant les valeurs pendant la préparation et la reprise. Sur OFF, Follow, édition et copie visent le Pattern demandé, sans déplacer une mémoire épinglée. |
| U01 | `ui/TensorControls.cpp` | Touche terminale et alias, valeur accessible et gestes. Désactivation des trois commandes de transport. |
| U02 | `ui/TensorView.cpp` | Position dans TRANSPORT, parcours Tab et état visuel. Sur OFF, masquer les mesures et maintenir l’édition. Sur ON, attendre une lecture directe fraîche. |
| U03 | `ui/MainEditor.cpp` | Actualiser l’alias dans l’Inspector et indiquer PLAY indisponible sur OFF. |
| U04 | `ui/r2/Labels.inc` | Une occurrence P2 de la commande de TRANSPORT, préfixes conservés. |
| U05 | `ui/r2/HelpTexts.inc` | Une entrée bilingue après les 1 074 précédentes, vérifiée sur quatre pistes et alias. |

## Envoi 3 · 16 décembre · Clôture documentaire

**Les trois envois sont couverts par deux passages conformes sur le Mac.** Le premier dispose de son propre relevé `2f701b81-1`. Les deux suivants partagent le relevé `3399766d-1`. Les empreintes ci-dessous sont identiques sur le commit mesuré, le code publié et la publication des preuves. La clôture ne complète que ce rapport. Les [24 captures de l’envoi 2](T5B-CAPTURES/) restent celles de la version mesurée, notamment [la vue OFF](T5B-CAPTURES/3399766d-T5B-OFF-V1-1x.png) et [la vue ON](T5B-CAPTURES/3399766d-T5B-ON-V1-1x.png).

### Concordance des envois et du passage

Git ne disposait pas d’identifiants HTTPS sur cette copie. Le connecteur GitHub a publié les deux commits ensemble, sans forcer la branche. Les identifiants de commit diffèrent car les métadonnées sont recréées. Comparaison des arbres entiers après récupération depuis GitHub, zéro différence dans les deux cas.

| Contenu | Commit local | Commit publié | Arbre Git identique |
|---|---|---|---|
| Interrupteur complet | `3399766d` | [d1f7f359](https://github.com/Labtechno/SUBDESTRUCKT/commit/d1f7f359bf415ade71debae4099a4f5a0cb0eb84) | `6b2b9676d509566506705ce9569b42fa2dbe6b98` |
| Relevés et captures | `a5a23945` | [d1256dae](https://github.com/Labtechno/SUBDESTRUCKT/commit/d1256daef803a4f717e364b2e0e9622fd91dbac4) | `4b372cf4fbeb5d497d03db22a486a59896a2edf0` |

| Périmètre du [relevé Mac](PASSAGES-MAC/3399766d-1/empreintes.txt) | Empreinte vérifiée |
|---|---|
| `source` | `6ccf720cbe47854663e5d57e7118642a1a1862bf` |
| `plugin` | `c2086c9fe2556532861b8a1a475095006c0ab23c` |
| `ui` | `6ee716cd63085e2dd2a9a09c955a4a46dc0de125` |
| `cmake` | `efd84cf14d71ac5caecf9695623f85e549f3f9bf` |
| `CMakeLists.txt` | `543b2ab0e20b790e81b1c5d5a29e1c2d9ed89b64` |
| `tests` | `175ec02c3646ddf79ad7105da45349fad68f8630` |

La comparaison avec `c76bf80` donne un seul commit de produit, `d1f7f359`. Dix fichiers de `source/` (594 ajouts, 120 retraits), deux de `plugin/` (15 et 9), cinq de `ui/` (44 et 10), décrits par repère ci-dessus. Cinquante fichiers de tests, les cinq outils, les deux fichiers de construction et les ajouts à ARCH-G4 couvrent les deux envois techniques. L’amendement antérieur du § 11 et les consignes associées datent de `9f5e8ec5`. Le verrou et son registre n’ont pas changé depuis le plan T5b.

Le [registre](PASSAGES-MAC/REGISTRE.md) et le relevé portent le même SHA-256 recalculé pour `3399766d-1.tar.gz`, `2dffbcae0be9a45570cced53e08322497951d7a9ca85d75c7d9b0c3ea19c4a7b`. Dans l’archive, vérification des 16 cas T2, des 24 cas T3 et des deux témoins négatifs, chacun avec 14 séries de 2 048 blocs au premier essai. Les 696 lignes du relevé de rendus, les empreintes des sept presets, les paires de traces actives, les tables du VST3 et les messages complets exigés ont été vérifiés. Aucune reprise CPU et aucun passage complet refusé pour T5b. Le présent relevé conserve les arrêts de développement et les premiers échecs au fil des sections précédentes.

### Contrôle instrumenté en arrière-plan

[ARCH-G4 n° 512](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49830853234) déclenché sur `d1256dae`. À 16 h 19, le [job RealtimeSanitizer](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49830853234/job/153538125428) était en file d’attente. Aucun verdict instrumenté disponible à ce relevé pour G-18rt, G-18rt-neg, T5-RT-01 ou T5B-RT-01 sur cet envoi. Les 5 PASS du banc audio T5b sur le Mac sont ceux de la compilation Release ordinaire. Le chef de projet pourra vérifier le contrôle instrumenté à sa conclusion.

### Proposition d’amendement du verrou · § 12 à soumettre au propriétaire

**Proposition uniquement.** Le [§ 11](../V1-DSP-FINAL-LOCK.md) et `c76bf80` restent en vigueur. Après relecture par le chef de projet et décision explicite du propriétaire, la référence proposée pour T5b serait le commit publié `d1f7f359bf415ade71debae4099a4f5a0cb0eb84`, dont les arbres `source/` et `plugin/` sont repris dans le tableau ci-dessus.

- Admettre uniquement S01–S10 et P01–P02, y compris le fondu quintique fixe de 5 ms sur les contributions des liaisons TENSOR, le retrait de toute liaison Via concernée et le traitement du gain de transition dans `Engine::renderSegment`. La tenue de note TENSOR est relâchée immédiatement selon son enveloppe normale. Le clavier et la pédale gardent leur fonctionnement. Garde DC, copie T1, DSP, composition native et options de calcul strictes préservées.
- 782 paramètres, 735 bases sonores inchangées et 47 valeurs de projet TENSOR, dont huit automatisables. 37 sources de modulation, aucune destination ni famille supplémentaire. Le nouvel interrupteur est sur OFF par défaut. Les anciens morceaux restent sur ON si une mémoire contient des données ou si une liaison TENSOR intervient en Source ou Via.
- Lecture des versions 1 à 10, écriture de la section 2 en v10 quand elle est nécessaire. Conservation des versions minimales et des presets limités au son. Rendus par défaut identiques à `755d9a5`, ON identique à `c76bf80` et OFF initial identique au témoin avec retrait des liaisons. Au front, appliquer les quatre exigences de l’[étude](T5B-FONDU.md). Preuves de la [garde native](T5B-GARDE-DC/) et du [passage du Mac](PASSAGES-MAC/3399766d-1/resultats.txt).
- Conserver les réserves du § 11, les refus antérieurs et la distinction entre verdict du Mac et contrôles GitHub. Les essais physiques dans Reason, les entrées CV et l’écoute du propriétaire restent à faire en T6, sur décision distincte. Aucune installation ni diffusion de binaire effectuée. Tout changement ultérieur du moteur ou du plugin conserve ses conditions d’autorisation.

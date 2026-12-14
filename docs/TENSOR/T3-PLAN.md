# TENSOR · T3 — réglages, morceau et composition

**Plan du 14 décembre 2026 · Phase 1 · À relire par Claude avant tout feu vert pour le code**

## En cinq lignes

1. Le morceau retrouvera ses 16 patterns, tous leurs pas, les réglages de lecture et le prochain tirage.
2. Le plan reprend les six automatisations du Rack et ajoute Pattern. En lecture, le choix prend effet à la prochaine mesure.
3. Charger un son ou le modifier avec RANDOM conservera TENSOR. RANDOM et ALTER de TENSOR préserveront le son.
4. Chaque édition de TENSOR pourra être annulée en une fois dans l’historique commun du son et de TENSOR. Le collage et les tirages seront testés avant la création de l’onglet.
5. Le son par défaut devra rester identique au bit près. Seul ce document est autorisé aujourd’hui.

## 1. Périmètre et choix à confirmer

[Consigne T3](CONSIGNE-CODEX-T3.md) · [Cadrage, § 3 à 8](CADRAGE-2026-12-14.md) · [Résultats T2](T2-RAPPORT.md) · [Verrou, § 9](../V1-DSP-FINAL-LOCK.md) · [Décisions](../DA-CYBERNETIC-DAY/DECISIONS.md).

Le 14 décembre vers 18 h 03, le propriétaire a répondu « Oui, plan d'abord (Recommandé) ». Départ de la branche `feature/arch-g4-full-development` à `77345360`. Le verrou reste l’arbre `source/` de `b1042494`, identique à celui de `1a049546` (R1), empreinte Git `1d77242111caf17e8240721bbccddec3f12068cb`. Ce plan propose une exception limitée, sans la mettre en vigueur. Aucune intervention sur `main`.

Les décisions A, B et C et les trois réponses de T2 restent acquises. La référence fonctionnelle est TENSOR RC 0.0.35d1 au commit `54d678654c256d96c20e219af7e7997e40a35c28`, sous `re/TENSOR/`. Les renvois ci-dessous désignent ce commit. Aucun SDK ni extrait du Rack à importer.

### Questionnaire du 14 décembre

**Q1.** Dans Reason, la version de référence permet d’automatiser la division, le Swing et les quatre sorties A–D. Pour SUBDESTRUCKT, quels réglages souhaitez-vous automatiser en plus du choix « Pattern » déjà décidé ? Les autres resteront enregistrés avec le morceau.

- Les 6 du Rack, soit 7 avec Pattern (Recommandé)
- Les 45 réglages de lecture, soit 46 avec Pattern

**Réponse Q1** — « Les 6 du Rack, soit 7 avec Pattern (Recommandé) »

**Q2.** Si vous modifiez le son puis utilisez RANDOM dans TENSOR, comment souhaitez-vous annuler ces actions dans SUBDESTRUCKT ?

- Une seule suite d’annulations, dans l’ordre inverse des actions (Recommandé)
- Deux historiques séparés, un pour le son et un pour TENSOR

**Réponse Q2** — « Une seule suite d’annulations, dans l’ordre inverse des actions (Recommandé) »

Ces deux choix sont intégrés au plan. Claude consignera les réponses dans `DECISIONS.md`. La phase 2 dépend d’une relecture et d’une autorisation explicite portant sur le périmètre ci-dessous.

### Ce qui reste pour la suite

Aucune nouvelle commande ni nouvel espace graphique. Maquette en T4, gestes, EDIT visible et contrôles en T5. En T6 seulement, essai physique R7 dans Reason et entrées CV de Reason. Aucun installateur, MIDI Learn supplémentaire, affectation CC automatique, envoi MIDI ou CV, déclenchement ou transposition au clavier, TENSION ou HARVEST. Les sorties A à D alimentent exclusivement les sources internes de la MATRIX déjà livrées en T2.

## 2. Contrat du registre

`motherboard_def.lua`, lignes 28–110 et 220–272, distingue **45 propriétés numériques de lecture portant un tag** et **six entrées d’automatisation**. La table `automated`, les groupes, Remote et les CC 20 à 25 désignent Rate, Swing et quatre sorties. Le tag identifie aussi des chaînes, des mémoires et des commandes sans automation. La décision B ajoute Pattern. Le plan conserve les 45 réglages et Pattern comme paramètres du registre, avec **7 automatisables et 39 non automatisables**. L’hôte peut énumérer les 46 paramètres. Seuls les sept marqués « oui » doivent pouvoir écrire une piste d’automatisation.

Préfixe de son immuable aux indices 0 à 734 inclus. Ajouter dans l’ordre ci-dessous les indices 735 à 780, soit **781 paramètres**. Les identifiants sont textuels et stables. Les indices servent au contrôle de l’ordre. Groupe `tensor`, version 9, portée `project`, `randomizable = false`, aucune famille, domaine discret, événements uniquement, bornes dures égales aux bornes affichées, aucun lissage, échelle et étage 0. Donner explicitement le drapeau d’automatisation à chaque type dans le générateur. Aucune destination MATRIX. Les noms anglais suivent `Resources/English/texts.lua`, avec la lettre ajoutée aux six noms génériques de chaque courbe pour les distinguer.

| N° | Tag Rack | StableID | Nom anglais | Type | Plage | Pas | Défaut | Auto | ID VST3 attendu |
|---:|---:|---|---|---|---|---:|---|---|---:|
| 735 | 140 | `tensor.timing_division` | Rate | Choice | 0–10 | 1 | 3 · 1/16 | oui | 1998544237 |
| 736 | 141 | `tensor.timing_swing` | Swing | Int | 0–100 % | 1 | 0 | oui | 409422398 |
| 737 | 280 | `tensor.curve_a_output` | CV A Output | Bool | 0–1 | 1 | 1 | oui | 1750037028 |
| 738 | 281 | `tensor.curve_b_output` | CV B Output | Bool | 0–1 | 1 | 1 | oui | 1345363715 |
| 739 | 282 | `tensor.curve_c_output` | CV C Output | Bool | 0–1 | 1 | 1 | oui | 940690402 |
| 740 | 283 | `tensor.curve_d_output` | CV D Output | Bool | 0–1 | 1 | 1 | oui | 536017089 |
| 741 | B | `tensor.pattern` | Pattern | Choice | 0–15 | 1 | 0 · A1 | oui | 283295483 |
| 742 | 190 | `tensor.musical_policy` | Gate Policy: Legacy / Logical V1 | Choice | 0–1 | 1 | 0 | non | 1796036982 |
| 743 | 160 | `tensor.mutation_enabled` | Pitch Mutation Enabled | Bool | 0–1 | 1 | 0 | non | 230219936 |
| 744 | 161 | `tensor.mutation_probability` | Pitch Mutation Probability | Int | 0–100 % | 1 | 0 | non | 1464149524 |
| 745 | 162 | `tensor.mutation_range` | Pitch Mutation Range in Degrees | Int | 0–12 | 1 | 2 | non | 1524718172 |
| 746 | 163 | `tensor.mutation_root` | Pitch Mutation Root | Choice | 0–11 | 1 | 0 · C | non | 1226850275 |
| 747 | 164 | `tensor.mutation_scale` | Pitch Mutation Scale | Choice | 0–14 | 1 | 0 · Ionian | non | 1525688937 |
| 748 | 150 | `tensor.master_seed_hi` | Master Seed High Word | Int | 0–65535 | 1 | 0 | non | 939138791 |
| 749 | 151 | `tensor.master_seed_lo` | Master Seed Low Word | Int | 0–65535 | 1 | 1 | non | 939138921 |
| 750 | 152 | `tensor.seed_mode` | Locked or Evolving | Choice | 0–1 | 1 | 0 | non | 174008156 |
| 751 | 142 | `tensor.swing_pitch` | Swing Pitch Gate | Bool | 0–1 | 1 | 1 | non | 194565290 |
| 752 | 143 | `tensor.swing_a` | Swing Curve A | Bool | 0–1 | 1 | 1 | non | 1417828043 |
| 753 | 144 | `tensor.swing_b` | Swing Curve B | Bool | 0–1 | 1 | 1 | non | 1417828044 |
| 754 | 147 | `tensor.swing_c` | Swing Curve C | Bool | 0–1 | 1 | 1 | non | 1417828045 |
| 755 | 148 | `tensor.swing_d` | Swing Curve D | Bool | 0–1 | 1 | 1 | non | 1417828046 |
| 756 | 145 | `tensor.resync_mode` | Resync Beat or Bar | Choice | 0–1 | 1 | 0 | non | 51683807 |
| 757 | 170 | `tensor.curve_a_enabled` | Curve A Variation Enabled | Bool | 0–1 | 1 | 0 | non | 60577406 |
| 758 | 171 | `tensor.curve_a_probability` | Curve A Excitation Probability | Int | 0–100 % | 1 | 0 | non | 547257586 |
| 759 | 172 | `tensor.curve_a_deviation` | Curve A Drift Deviation | Int | 0–100 % | 1 | 0 | non | 888300670 |
| 760 | 173 | `tensor.curve_a_speed` | Curve A Drift Half Life | Choice | 0–8 | 1 | 4 · 8 | non | 475625156 |
| 761 | 174 | `tensor.curve_a_polarity` | Curve A UNI or BI | Choice | 0–1 | 1 | 0 | non | 775660819 |
| 762 | 175 | `tensor.curve_a_level` | Curve A Output Level | Int | 0–100 % | 1 | 100 | non | 468849153 |
| 763 | 180 | `tensor.curve_b_enabled` | Curve B Variation Enabled | Bool | 0–1 | 1 | 0 | non | 400606591 |
| 764 | 181 | `tensor.curve_b_probability` | Curve B Excitation Probability | Int | 0–100 % | 1 | 0 | non | 253854579 |
| 765 | 182 | `tensor.curve_b_deviation` | Curve B Drift Deviation | Int | 0–100 % | 1 | 0 | non | 1238832959 |
| 766 | 183 | `tensor.curve_b_speed` | Curve B Drift Half Life | Choice | 0–8 | 1 | 4 · 8 | non | 1363128837 |
| 767 | 184 | `tensor.curve_b_polarity` | Curve B UNI or BI | Choice | 0–1 | 1 | 0 | non | 579147314 |
| 768 | 185 | `tensor.curve_b_level` | Curve B Output Level | Int | 0–100 % | 1 | 100 | non | 1356352834 |
| 769 | 240 | `tensor.curve_c_enabled` | Curve C Variation Enabled | Bool | 0–1 | 1 | 0 | non | 740635776 |
| 770 | 241 | `tensor.curve_c_probability` | Curve C Excitation Probability | Int | 0–100 % | 1 | 0 | non | 2107935220 |
| 771 | 242 | `tensor.curve_c_deviation` | Curve C Drift Deviation | Int | 0–100 % | 1 | 0 | non | 1589365248 |
| 772 | 243 | `tensor.curve_c_speed` | Curve C Drift Half Life | Choice | 0–8 | 1 | 4 · 8 | non | 103148870 |
| 773 | 244 | `tensor.curve_c_polarity` | Curve C UNI or BI | Choice | 0–1 | 1 | 0 | non | 382633809 |
| 774 | 245 | `tensor.curve_c_level` | Curve C Output Level | Int | 0–100 % | 1 | 100 | non | 96372867 |
| 775 | 250 | `tensor.curve_d_enabled` | Curve D Variation Enabled | Bool | 0–1 | 1 | 0 | non | 1080664961 |
| 776 | 251 | `tensor.curve_d_probability` | Curve D Excitation Probability | Int | 0–100 % | 1 | 0 | non | 1814532213 |
| 777 | 252 | `tensor.curve_d_deviation` | Curve D Drift Deviation | Int | 0–100 % | 1 | 0 | non | 1939897537 |
| 778 | 253 | `tensor.curve_d_speed` | Curve D Drift Half Life | Choice | 0–8 | 1 | 4 · 8 | non | 990652551 |
| 779 | 254 | `tensor.curve_d_polarity` | Curve D UNI or BI | Choice | 0–1 | 1 | 0 | non | 186120304 |
| 780 | 255 | `tensor.curve_d_level` | Curve D Output Level | Int | 0–100 % | 1 | 100 | non | 983876548 |

Les booléens affichent Off puis On. Les choix sont indexés à partir de zéro, dans l’ordre suivant.

| Sélecteur | Libellés ou valeurs |
|---|---|
| Rate | 1/2, 1/4, 1/8, 1/16, 1/32, 1/64, 1/4T, 1/8T, 1/16T, 1/32T, 1/64T |
| Pattern | A1, A2, A3, A4, A5, A6, A7, A8, B1, B2, B3, B4, B5, B6, B7, B8 |
| Gate Policy, mode de graine, Resync, polarité | Legacy / Logical V1, Locked / Evolving, Beat / Bar, UNI / BI |
| Root | C, C#, D, D#, E, F, F#, G, G#, A, A#, B |
| Scale | Ionian, Dorian, Phrygian, Lydian, Mixolydian, Aeolian, Locrian, Major Pentatonic, Minor Pentatonic, Minor Blues, Harmonic Minor, Melodic Minor Ascending, Whole Tone, Diminished Half-Whole, Diminished Whole-Half |
| Drift Half Life | 0.5, 1, 2, 4, 8, 16, 32, 64, 128 noires |

**Graine.** Deux mots entiers non signés de 16 bits, comme dans le Rack. Valeur exacte égale à 65 536 × High + Low, de 0 à 4 294 967 295, initialement 1. Chaque mot est représentable exactement comme entier dans un flottant simple. L’écart normalisé de 1/65 535 dépasse la tolérance de 0,000001 du pont. Un flottant unique perdrait des bits. Une édition de graine valide les deux mots ensemble. Aucun couplage avec la graine du son, le compteur de composition ou une conversion signée.

**Génération.** `tools/gen_params.py` et `docs/generated/PARAMETERS.md` s’arrêtent à 703. D’abord rétablir dans le générateur les cinq attaques à minimum 0 (MM‑2), les 15 courbures MM‑3, les 16 réglages LFO MM‑4 et `fm.volume`. Produire en zone temporaire et bloquer si les 742 lignes du préfixe de `ParamTable.inc` divergent, commentaires compris (objet Git `b24d3152ef31fea2cdf6d863f1c1399fdf973361`). Ensuite ajouter seulement le suffixe, conserver les 20 champs, les noms d’énumération alphanumériques, mettre à jour le catalogue généré et vérifier deux générations identiques. Protéger aussi les préfixes des deux listes témoins (§ 8). Les ID VST3 indiqués ci-dessus résultent du calcul indépendant à multiplicateur 31 sur 32 bits, masque `0x7fffffff`. Les 781 nombres sont distincts sur les listes proposées. Vérifier également l’énumération réelle du plugin.

## 3. Pattern, lecture et cible d’édition

Dans le Rack, les sélecteurs natifs fournissent un index et une origine à la lecture. `TENSOR.cpp` (172–286), `PanelUI.h` (535, 778–796, 1602–1608) et la copie `Sequencer.cpp` (188–204, 285–310, 675–806) distinguent la demande, le changement en attente et la mémoire effectivement jouée. Reprendre cette autorité du moteur en remplaçant le sélecteur Reason par le paramètre Pattern. Il fournit `patternIndex`, avec `hostPattern` actif et `patternStart` à zéro comme en T2. Aucune valeur « sans pattern », aucun clip, offset ou second sélecteur manuel de lecture.

| Situation | Résultat requis |
|---|---|
| Choix ou automation | Départ A1. Lire la dernière valeur valide au début d’un bloc JUCE non vide. La rendre disponible au prochain lot natif de 64 échantillons, sans couper le lot en cours. Plusieurs choix avant ce lot donnent le dernier. Aucune promesse de précision à l’échantillon pour JUCE. |
| Arrêt ou pause | Appliquer au premier lot traité. Sans rappel audio, la demande reste mémorisée, sans faire avancer l’horloge. |
| Lecture continue ou RUN local | Garder PLAY jusqu’à la prochaine frontière de mesure détectée par TENSOR, locale sous RUN. La dernière demande remplace la précédente. Revenir à PLAY annule l’attente. Respecter l’ancrage et la phase natifs, y compris si longueur du pattern et mesure diffèrent. |
| Démarrage, saut, boucle, reprise de la main par l’hôte | Application au lot du repositionnement, selon l’origine et les règles de continuité du moteur. À l’entrée en RUN local, frontière initiale locale. Reset seul ne force pas la sélection en attente. Aucun front de Gate doublé. |
| EDIT | Distinguer `playPattern`, `pendingMemory()` (−1 si aucune attente) et le choix enregistré. EDIT FOLLOWS PLAY suit PLAY réel. Couper le suivi fige la mémoire jouée, choisir une mémoire manuelle coupe le suivi, le rétablir revient à PLAY. Figer la cible effective au début d’une action jusqu’à sa fin, même si PLAY change. Aucune écriture du sélecteur Pattern par EDIT. |

Le modèle et la lecture de ces index par instance suffisent en T3. Les commandes RUN, Reset et Resync sont des événements transitoires. Conserver la parité des bascules RUN, une consommation unique de Reset et de Resync avec son mode, les règles de priorité, d’autorisation, de Panic et d’export T2. N’enregistrer ni ces événements ni les horloges, fronts, positions, changements en attente, dérives, compteurs de lecture, tampons, historique et presse-papiers. Seuls les choix documentaires doivent survivre.

## 4. Morceau et compatibilité (R5)

**Propriété unique.** Dans `PluginState`, les 46 valeurs résident une seule fois dans la fin de `ParamValues`. Un objet `TensorState` porte les champs suivants. Les deux parties forment une seule projection de projet. Le moteur reçoit des données décodées dérivées, jamais une deuxième source de sauvegarde. La comparaison au défaut porte sur tous les champs documentaires.

| Champs hors registre, non automatisables | Domaine, défaut et conservation |
|---|---|
| `pattern00` à `pattern15`, `curves_cd00` à `curves_cd15` | A1 à B8, deux chaînes vides par défaut. Longueur 1–64, défaut 16. Conserver les 64 pas, même masqués. Chaque pas garde hauteur MIDI 0–127 (60), Gate/Rest (Rest), niveau (100), longueur (50 %), Tie (off), probabilité (100 %). Quatre courbes de 64 valeurs 0–65535 (0), chacune Stepped (défaut) ou Linear. |
| `mutation_distribution` | Identifiant fixe `near`, tag 165, seule distribution reconnue. |
| `edit_memory`, `edit_follow` | Entier 0–15, défaut 0. Booléen 0–1, défaut 1. Conserver la sélection manuelle indépendamment de la lecture. |
| `random_generation_version`, `alter_generation_version` | Deux chiffres par version, par défaut `06` et `03`. Garder les anciennes versions telles quelles (§ 5). |
| `composition_state` | `010000000000000000`. Version 01 puis 16 chiffres hexadécimaux du compteur non signé sur 64 bits, partagé par RANDOM et ALTER, départ 0, sans rebouclage. |
| `random_v3_config` | `304800003C14`. Six octets en hexadécimal majuscule, dans l’ordre Low 48 et High 72 (0–127, Low ≤ High), Scale 0 (0–14), Root 0 (0–11), Density 60 et Tie 20 (0–100 %). Paramètres de composition indépendants de la mutation en lecture. |
| `random_scope`, `alter_scope` | Indices 0 à 6 dans l’ordre ALL, KEYS, GATE, CV A, CV B, CV C, CV D. Défauts 0 et 1. Pas entier pour tous les réglages discrets. |
| `alter_amount`, `alter_mode`, `curve_character` | 0–100 %, défaut 25. Musical 0 par défaut ou Free 1. Random 0 par défaut ou Smooth 1 pour les courbes. |

**Représentation à figer.** Une seule section texte `tensor_begin 1` … `tensor_end` après `instance` et avant `end`, uniquement dans le format 9 de portée `daw`. Ordre canonique d’écriture et de lecture proposé ci-dessous. Séparateur espace simple, fin de ligne LF, nombres décimaux non signés sans signe ni zéro superflu, sauf chaînes de taille fixe. Limiter cette section à 32 Kio avant allocation. Les lignes usuelles `param` et leur contrôle d’exhaustivité restent réservés au son, y compris en v9.

1. 46 lignes `tensor_param`, identifiant stable du § 2 puis valeur entière, chacune une fois dans l’ordre de la table.
2. 12 lignes `tensor_field`, clé puis valeur, dans l’ordre du tableau ci-dessus hors mémoires, de `mutation_distribution` à `curve_character`.
3. 16 lignes `tensor_memory`, index de 0 à 15 puis les deux chaînes de cette mémoire, dans l’ordre notes/A/B puis C/D. Un tiret représente une chaîne vide. Total des charges utiles maximum de 24 736 caractères.

Utiliser `decodePattern` et `decodeExtraCurves` sur un objet temporaire par mémoire. Accepter le vide natif ou les longueurs et signatures exactes B1 (132), B2 (646), B3 (902), B5 (1 030) et C1 (516), alphabet hexadécimal majuscule, modes et articulations valides. Garder les chaînes d’origine, y compris leur longueur. Convertir en B5 ou C1 seulement la partie réécrite lors d’une édition. Une chaîne vide et une chaîne B5 explicitement écrite avec les mêmes notes n’ont pas le même effet sur ALTER. Tester aussi C1 seul.

| Situation | Version et effet |
|---|---|
| Projet contenant au moins une différence TENSOR | v9 même pour un seul paramètre, un mot de graine, un compteur, EDIT, une configuration ou une chaîne brute non vide. La section complète est obligatoire. Une liaison seule n’est pas une donnée de cette section. |
| Retour aux valeurs et chaînes initiales, ou écriture d’un preset | Algorithme T2 exact. v8 s’il existe une liaison avec TENSOR en Source ou Via, même désactivée ou à 0 %. Sinon v7 si une route de topologie est OFF, sinon v6. Même ordre et mêmes octets à auteur égal. |
| Ouverture d’un ancien morceau v1–8 | Conserver les migrations et préférences historiques. Réinitialiser toute la projection TENSOR au défaut même sur une instance remplie. Ce choix dépend de l’action « restaurer un morceau », y compris en v1 sans `instance`. |
| Preset, Init, banque, import | N’écrire et n’appliquer que le son. Les liaisons de la MATRIX font partie du son. Un preset peut donc les remplacer. Garder l’intégralité de la projection TENSOR de destination, sans même réécrire les valeurs identiques. Refuser un projet v9 renommé en preset. |

**Refus atomique.** Valider d’abord l’ensemble, y compris version, portée, cardinalités, ordre, entiers et limites, octets, versions de génération, compteur et configuration. Contrôler explicitement que la version du compteur est 01 après décodage. Refuser les doublons, champs étrangers, valeurs hors plage, fractionnaires ou non finies, troncatures, excédents, section v9 sous v1–8, suffixe dans `param`, destination TENSOR, v9 en preset et version supérieure. Un échec ne change ni état courant, ni audio, ni historique, ni notifications. Le lecteur réel `1a049546` doit refuser v9 sans mutation. Une restauration valide remplace le projet en une fois, vide l’historique et le presse-papiers et réinitialise le transitoire.

## 5. Composition, copier-coller et annulation

**Composition hors audio.** Reprendre `TENSOR.cpp` (443–540 et 552–725), en particulier `performRandomV6`, `performAlterV3`, `changesWithinScope` et `saveComposition`, avec les fonctions de `source/tensor/` inchangées.

1. Figer EDIT, les chaînes d’origine, la graine complète, l’état de composition, la configuration et la portée. Relire la version à chaque action. Valider le bloc B historique et le bloc C1 si la portée touche C ou D. Aucun accès au générateur du synthé.
2. RANDOM V6 prépare l’opération par `prepareComposition` puis appelle `composeRandom` avec la graine dérivée, la configuration, la portée et le caractère. ALTER V3 appelle `composeAlter` avec le pattern, la **taille brute stockée du premier bloc**, la graine maître, le compteur courant, la configuration, la portée, le mode, le caractère et le montant. Garder le résultat et l’état suivant fournis par la copie. Ne pas redériver la graine d’ALTER ni tirer une seconde fois pour C/D.
3. Contrôler les 64 pas champ par champ. KEYS n’autorise que les sept bits de hauteur. GATE autorise le bit Gate, Level, Length, Tie et Probability. Une portée CV autorise uniquement les valeurs de sa courbe. ALL réunit les champs admis. Longueur, modes des quatre courbes, pas au-delà de la longueur et quinze autres mémoires restent identiques. Respecter les quotas natifs et les domaines indépendants.
4. Comparer les encodages canoniques avant et après, indépendamment pour B5 et C1. Redécoder les parties changées et le compteur réencodé. Écrire uniquement les parties changées et le compteur suivant en une transaction. Une réussite V6/V3 avance de un, même si deux blocs changent. Montant nul d’ALTER, absence de hauteur admissible lorsque la portée la requiert, résultat identique, portée interdite, version inconnue, entrée invalide, candidat hors portée ou compteur épuisé ne consomment rien. Aucun changement de document, de notification, d’historique, de reprise possible par Redo ou de publication audio en cas de refus.

Pour RANDOM, ALL et KEYS nécessitent une hauteur admissible. GATE et les courbes peuvent changer sans hauteur disponible. Pour ALTER, conserver aussi la possibilité native de modifier Gates ou courbes dans ALL.

**Compatibilité des tirages.** Le contrat de `CompositionDispatch.h` interprète `01` à `05` de RANDOM par V5, `06` par V6, `01` et `02` d’ALTER par V2, `03` par V3. Les valeurs anciennes restent inscrites. V5 et V2 n’acceptent que les cinq premières portées, leur ALL s’arrête à B. Refuser C/D sans repli. Conserver leur chemin historique `saveComposedPattern` pour une génération acceptée, y compris l’écriture de B5 et du compteur de RANDOM V5. Les vecteurs directs de chacune des versions RANDOM V1–V6 et ALTER V1–V3 restent contrôlés séparément par T1.

**Copier et coller en T3, commandes en T5.** Reprendre `TENSOR.cpp` (809–950). Capturer la mémoire EDIT effective complète au moment de la copie. Presse-papiers local à l’instance, transitoire, version 1, source, longueurs sur deux octets chacune, octets bruts, somme FNV‑1a 32 bits, entiers de poids fort en premier, maximum 1 556 octets. Vérifier format, intégrité, origine, destination et décodage. Une copie est sans effet sur Undo. Refuser une copie vide au sens « aucune capture », une capture corrompue, la mémoire source et deux contenus bruts identiques. Une mémoire vierge capturée peut effacer une autre mémoire. Coller uniquement les blocs différents, y compris les pas masqués, sans compteur ni transfert des réglages. Une action annulable.

**Historique commun.** Conserver la limite de 128 opérations et 64 Mio en comptant les nouvelles données. Chaque transaction porte son domaine et ses valeurs avant/après. Une seule entrée par édition complète de pas, de longueur, de mode, de tracé, de sélection explicite, de réglage, de graine à deux mots, de groupe de composition, de RANDOM, d’ALTER ou de collage. Préparer en T3 la transaction d’édition, sans implémenter les gestes. Annuler puis rétablir les seuls champs concernés, y compris les octets et le compteur, sans refaire un tirage ni rappeler les valeurs étrangères. Ne pas enregistrer suivi automatique de PLAY, automation de l’hôte, copie, RUN, Reset, Resync, Panic ou opération neutre. Seule une nouvelle action acceptée coupe la branche Redo. Préserver les règles existantes du son, y compris les limites de mémoire et le traitement des restaurations.

Les éditions TENSOR signalent la modification du morceau hors restauration, sans salir le preset sonore. Les écritures hôte ne déclenchent ni nouvelle transaction ni boucle de notification. Une annulation TENSOR ne repasse pas par l’application intégrale du son. Inversement, l’annulation du son ne rappelle aucun état TENSOR ancien.

## 6. Deux domaines et passage à l’audio (R2, R3, R8)

- **Son vers TENSOR.** Borner parcours, choix de destinations, mutations, décomptes, nettoyage et décalages d’Evolve aux 735 paramètres de son. Écarter le suffixe avant toute consommation de hasard. Un masque, une famille, « tout », un contexte ou un champ mal formé ne le réintroduisent jamais. Même graine et même son donnent les mêmes opérations qu’à `1a049546`. Appliquer le son seul sur toutes les voies, dont `setExact`, restauration partielle, banque, Init et commandes d’historique.
- **A et Q3.** Aucune création, suppression, fusion, modification ou réorganisation par le RANDOM sonore des liaisons partant de `tensor.a` à `tensor.d` en Source, Via ou les deux. Couvrir Via à 0 %, liaisons désactivées et verrouillées, budgets et statuts après compilation. Le graphe peut reconnaître une dépendance active sans autoriser son tirage. Ces quatre noms de source restent distincts des 46 paramètres.
- **TENSOR vers son.** Le contrôle de TENSOR n’a accès qu’à sa projection. Ne toucher ni aux 735 bases, ni aux liaisons, banque, identité et état modifié du preset, captures, courbes du son, préférences, autorisation, graine et flux du son. Aucune réapplication générale lors d’un Reset, changement de graine ou Undo TENSOR. La modulation et les notes jouées restent les effets musicaux normaux de T2.
- **Producteur unique.** Sérialiser les éditions côté contrôle. Valider, composer, encoder et préparer hors audio une image immuable des 16 mémoires décodées avec leurs indicateurs de Gate et un numéro de génération. Réutiliser `SpscExchange` de `TopologyExchange.h` sans modifier ce fichier. Préparer les deux contextes et les zones d’attente à l’avance. Les notifications JUCE restent hors mutex. Une transaction associant image et paramètres publie une génération complète après validation des deux.
- **Consommateur borné.** Une prise au début de `Engine::process` pour un bloc non vide, avant les découpages. Dès `processBlock`, encadrer la lecture typée `bridge_.values()` par les marqueurs atomiques de génération. Vérifier à nouveau la cohérence quand le moteur prend l’image. Si écriture en cours, incohérence ou indisponibilité, garder le dernier ensemble cohérent, reporter le nouvel ensemble, sans boucle d’attente. Associer l’image retenue à sa génération, ne jamais combiner deux transactions. N’acquérir que si `canRetire` le permet. Copier dans le stockage fixe puis retirer le pointeur acquis dans le même bloc. File de retrait de capacité 64, libération côté contrôle via `collectGarbage` dans `serviceMessageThread`. Une rafale d’éditions peut remplacer l’image en attente par la plus récente, sans perdre les événements transitoires. Aucun verrou, allocation, destruction de ressource, décodage de texte, accès disque ou rappel JUCE depuis ce passage audio.
- **Lot natif.** Finir les échantillons restants du lot précédent, sauf interruptions T2 traitées par `beginBlock` (dont Reset, arrêt ou saut). Au premier lot admissible, suivre l’ordre du Rack pour la graine et le mode, la politique, la mutation, les quatre réglages de génération, les mémoires, la resynchronisation, le transport et Pattern, le timing puis le rendu. Appliquer les interrupteurs de sortie après calcul. OFF met la sortie à zéro et laisse le séquenceur évoluer. Mettre à jour seuils d’activité, présence de notes et masque de polarités de l’instance. Préserver phase, phrase et état aléatoire sauf effet explicitement prévu par le moteur. Ne pas remplacer le séquenceur en cours par une copie initialisée.
- **Voix et cycle de vie.** Recalculer l’activité après édition, y compris sans note pour PLAY et les CV. Traiter le dernier relâchement TENSOR avant de quitter son chemin. Préserver les notes du clavier, sa priorité à égalité et sa pédale exclusive. Ne pas ajouter de découpage sonore à vide. Conserver les contextes direct/export distincts, appliquer l’image documentaire à chacun à la frontière appropriée, sans faire fuir la phase ou le RUN d’un contexte vers l’autre. En préparation complète, installer la dernière image et écarter les anciennes publications. Lors d’une reconstruction due au son seul, préserver le contexte TENSOR à fréquence inchangée et réconcilier la voix, sans ressusciter une note. Maintenir les chemins de banc T2 sur modèle initial, pont forcé et relecture précalculée.

## 7. Projet d’amendement du verrou, soumis à relecture

**Texte proposé.** À partir de `b1042494d8f2c6763294e4e77e2d378d13c84fb7`, limiter la levée T3 aux fonctions et usages du tableau. Conserver intégralement `source/tensor/`, les algorithmes DSP, la voix et les règles T2, le préfixe de paramètres et les formats historiques. Aucun autre fichier de production. Une extension exige un arrêt et une nouvelle décision. Après mesure seulement, présenter le diff réel, ses empreintes, les verdicts et les éventuels écarts dans un rapport distinct. La référence du verrou reste `b1042494` jusqu’à validation explicite.

**Point pour Claude.** Le tableau du § 5 du cadrage indique `source/core` et `plugin/`. Inclure explicitement les quatre fichiers S14–S17 de `source/engine/` dans la demande de levée. Le pont est privé, sa configuration dynamique est aujourd’hui réservée au banc et la présence de notes est calculée dans `prepare`. Sans ce raccord, les changements ne parviendraient pas correctement au son. U01 est le seul ajout de données d’interface demandé pour maintenir la couverture des textes.

**Périmètre chiffré** — 17 fichiers dans `source/` (dont quatre créations), deux dans `plugin/`, un dans `ui/`. Une ligne par fichier. Les noms de fonctions nouvelles sont proposés. Les codes de preuve abrégés renvoient à `T3-…-01` au § 9.

| Repère | Fichier | Fonctions et changement prévu | Motif et preuve |
|---|---|---|---|
| S01 | `source/core/ParamTable.inc` | Appendice généré des 46 lignes du § 2 uniquement | Contrat hôte, REG, HOST |
| S02 | `source/core/Parameters.h` | `ParamId`, `kNumParams`, ajouter borne sonore et prédicat de portée, conserver `kNumV1Params` | Séparer les domaines, REG, R2 |
| S03 | `source/core/Parameters.cpp` | `kSpecs`, attribution de `presetScope` selon la portée, formats et choix par les chemins typés existants | Persistance, noms et options, REG, SEED |
| S04 | `source/core/TensorState.h` (nouveau) | Déclarer mémoire brute, réglages hors registre, modèle documentaire, image de lecture et projection | Pas de doublon, STATE, RT |
| S05 | `source/core/TensorState.cpp` (nouveau) | Construire les défauts, comparer, valider, préparer les mémoires et la sélection effective, assembler les mots de graine | Format exact, STATE, SEED, PAT |
| S06 | `source/core/TensorComposition.h` (nouveau) | Contrats d’édition, résultats, capture, collage, ciblage et composition | Action bornée, EDIT, COPY, RNG |
| S07 | `source/core/TensorComposition.cpp` (nouveau) | Préparer et contrôler les changements, appeler le dispatch figé, vérifier portées, blocs, compteur et intégrité du collage | Identité des tirages, RNG, SCOPE, COPY |
| S08 | `source/core/StateCodec.h` | `kStateVersion` à 9, `PluginState` et égalité documentaire, distinguer les projections | R5, STATE, REF |
| S09 | `source/core/StateCodec.cpp` | `defaultState`, `validateState`, `encodeState`, `decodeState`, version minimale, section unique, validation atomique et migrations | STATE, BAD, REF, STORE |
| S10 | `source/core/PresetOps.h` | Typage et contenu de `Transaction`, contrat `UndoStack` et portée de restauration | Historique commun, UNDO |
| S11 | `source/core/PresetOps.cpp` | `eligible`, `paramInFamily`, `randomModLinks`, `retainUsefulLinks`, `randomOp`, `Evolver`, `UndoStack` (push, undo, redo, memoryEstimate), `PresetLibrary` (load, save, importPreset). Isoler le son, protéger les liaisons et refuser le projet v9 en preset | R2, R3, UNDO, STORE, REF |
| S12 | `source/core/RandomContext.cpp` | `computeRandomContext`, renseigner uniquement les cibles sonores dans les masques et garder Source/Via utiles | R2, T2-RND-02 |
| S13 | `source/core/ModMatrix.cpp` | `validateModMatrix` et garde `paramModulatable`, interdire les destinations du suffixe jusque dans les fichiers forgés | REG, BAD, R2 |
| S14 | `source/engine/Engine.h` | Déclarer échange, génération active, état préalloué, accès contrôle et index de lecture par instance | HOST, RT |
| S15 | `source/engine/Engine.cpp` | `prepare`, `setParameters`, `process`, `processChunk`, `mergeTensor`, `resetAfterRender`, collecte et publication. Actualiser le pont, l’activité, la fin de Gate et le retour du rendu en gardant les priorités existantes | PAT, RT, R1, CPU, HOST |
| S16 | `source/engine/TensorBridge.h` | `Context`, stockage fixe de la demande, des commandes et des générations, accès aux index, conservation de `initial` | PAT, HOST, RT |
| S17 | `source/engine/TensorBridge.cpp` | `Context::prepare`, `prepare`, `beginBlock`, `renderBatch`, `release`. Appliquer les données sans casser un lot, publier PLAY et attente, gérer les deux contextes | PAT, PLAY, HOST, R1 |
| P01 | `plugin/PluginProcessor.h` | Membres du processeur, API de contrôle de TENSOR, statut, historique, `GestureListener::parameterValueChanged` limité au son pour `paramTouched_` | R2, R3, UNDO |
| P02 | `plugin/PluginProcessor.cpp` | Paramètres typés et `ParameterBridge`, `MidiLearnMap::learnableParam`, `prepareToPlay`, `reprepareLocked`, `processBlock`, `serviceMessageThread`, `snapshotState`, `getStateInformation`, `setStateInformation`, `applyState`, `transact`, `record`, `parameterGestureChanged`, `undo/redo`, `loadPreset`, `applyPresetState`, `savePreset`, `dirty` et `rememberPresetParams`. Borner la référence du preset aux 735 bases. Avant désarmement, notification ou historique, refuser tout fichier projet v9 utilisé comme preset. Distinguer sa section présente du simple numéro de version par défaut en mémoire. Distinguer restauration projet, applications du son (preset, Init, banque, RANDOM et Evolve) et opérations TENSOR. Ajouter les entrées de contrôle des § 3–6 et leurs notifications | HOST, STORE, EDIT, R2, R3, UNDO, R1 |
| U01 | `ui/r2/HelpTexts.inc` | Ajouter exclusivement 46 entrées de données pour `help::find`, après validation des textes. Aucune commande, page, disposition ni interaction | AIDE, RP-TXT-01, RP-FIT-01 |

## 8. Inventaire des adaptations et des textes

**21 contrôles existants touchés**, comptés une fois par identifiant, y compris les deux listes de référence consommées par REG-ID, G-22w et G-22 et les deux contrôles d’infrastructure. Un test simplement rejoué sans adaptation est suivi séparément. Inscrire chaque changement, fichier, raison et preuve dans [REMISE-EN-ORDRE-CI.md](../REMISE-EN-ORDRE-CI.md) à l’envoi correspondant, avant mesure. Aucun critère retiré, aucune réduction de corpus ou de seuil, aucun changement de `tests/known_failures.txt`. Si une adaptation exige un retrait, s’arrêter et demander une décision datée avant toute inscription au registre des retraits.

| N° | Contrôles | Fichiers sous `tests/` et adaptation |
|---|---|---|
| 1–3 | REG-ID, G-22w, G-22 | Ajouter 46 lignes à `core/expected_param_ids.txt` (StableID, type, 9) et `host/expected_vst3_param_ids.txt` (nombres du § 2). Préfixes Git `1dfd83fc3fb45d20e78256c32e6e0b99d9a9ec08` et `f703af1955f3d732fd41e32da26831d992a02ecb` intacts. Conserver les comparaisons complètes de `core/test_g4.cpp`, `wrapper/WrapperTests.cpp` et `host/HostTests.cpp`. Renforcer G-22 sur le bundle avec le drapeau d’automatisation des 46 noms. |
| 4–6 | D2R-01, ZC-01, RT-FMVOL-01 | `core/test_g43_d2.cpp`, `core/test_g43_z.cpp`, `core/test_r2t.cpp`. Exiger préfixe 735, suffixe 46 et total exact 781. Maintenir les indices 695, 701, 702 et 734, les types, versions, valeurs et migrations. Corriger la mention de fin de liste pour FM Volume. |
| 7–8 | G-03a, ST-01 | `core/test_state.cpp`, `core/test_g4_features.cpp`. Conserver les 300 états historiques et les deux séries de 300 avec 33 puis 37 sources, en conservant le nombre et l’ordre des tirages sur 735 et les destinations modulo 735. Ajouter des séries parallèles v9 à 781 valeurs avec graines séparées et comparaison des presets à la projection sonore exacte. Garder les refus de G-03b et ST-03. |
| 9–11 | G-15, G-15c, G-18w | `core/test_engine.cpp`, `core/test_g4_features.cpp`, `wrapper/WrapperTests.cpp`. Garder la campagne historique de 735, tirages et modulos compris. Doubler chaque campagne concernée avec les 781 valeurs et activité TENSOR déterministe, mêmes fréquences, volumes, durées, blocs, protections et limites. G-15b reste sur les 22 paramètres v1. |
| 12 | AUD-01 | `core/test_g41_audit.cpp`. Rendus dédiés via le moteur de production pour chacun des 46. Patterns et notes contrastés, Tie et Gate Probability pour la politique, mutation et Drift actifs, Reset après plusieurs tirages pour Locked/Evolving, contretemps pour Swing, Resync en RUN local déphasé (division 1/2, commande avant le premier temps impair, comparer Beat et Bar, car la lecture hôte ancrée conserve sa phase), courbe reliée et non plate pour chaque CV. À réglage unique changé, exiger une différence audio effective pour chacun, aucune exception supplémentaire. Garder les 735 cas d’origine. |
| 13 | T2-STATE-01 | `core/test_tensor_state.cpp`. Garder le refus du v8 rebaptisé v9 sans section, ajouter v10 comme version future. Maintenir les refus antérieurs, toute la grille Source/Via et la redescente v8 → v7 → v6. |
| 14 | T2-FP-01 | `tensor-integration/compare.py`, fonction `floating_point`. Ajouter explicitement les seules unités S05 et S07 à mesure de leur arrivée. Options historiques des 17 unités et du pont inchangées. S05 suit le cœur. S07 et Sequencer seuls en calcul strict, ordre exact des options, trace native et produit identiques, aucun observateur H1B dans le produit. |
| 15–16 | ID-UNIQ, UI04-INV | `wrapper/R2B2Tests.cpp` et `wrapper/Ui04Tests.cpp`. Vérifier 781 identifiants uniques, ordre figé, syntaxe et absence de collision avec les 74 identifiants hors paramètres. |
| 17–19 | UI04-COV, UI04-BIND, AX-01 | `wrapper/Ui04Tests.cpp` et `wrapper/B205Tests.cpp`. Comparer les ensembles exacts. Garder les 735 commandes couvertes, liées et accessibles, les 84 OFF sans écriture, 36 contextes et 1 788 états d’exploration de couverture. Vérifier les effets annexes sur les 781 valeurs. En complément, exiger exactement les 46 du § 2 sans commande graphique, avec nom, type, valeur, accès et retour par l’hôte, et leurs statuts 7/39. Distinguer ces lignes dans `ui04_map.tsv`. Aucune exclusion générale par préfixe. |
| 20 | INV-01 | `tensor-integration/check-inventory.sh` et `.github/workflows/arch-g4.yml` à la racine. Reconnaître T2 et T3 dans le groupe `t2`, exiger l’inventaire exhaustif et conserver le témoin positif et les quatre refus. |
| 21 | G-18rt | Même workflow. Exiger aussi une ligne unique PASS de T3-RT-01 dans l’exécution instrumentée, en plus de T2-RT-01 et de la fin de suite. Conserver G-18rt-neg et son allocation volontaire détectée. |

**Contrôles rejoués sans adaptation de leurs critères.** LBL-TABLE conserve les 2 957 occurrences, 537 options et validations de la nomenclature graphique. Aucun ajout à `Labels.inc`, `ComponentIds.inc`, aux alias, à la navigation ou aux sélecteurs Source/Via. Surveiller UI04-NAV, UI04-INACT, UI04-ALIAS, UI04-UNDO, UI04-AUTO, UI-01w, WS-I09, WS-I08, P1-APPLY, B204-APPLY, G-21w et G-21 (état DAW complet), HR-01 (flottants seuls), ML-01w à ML-07w, ST-02/03, LOCK-*, ST-RND-01 à 11, PRE-01, PRE-DIRTY-01, UNDO-01, EVO-01, ROB-CONC et les 21 T2. En particulier, garder le motif de banc T2-STORE-01 hors document, même si son exécution est active. `manual/build.py` et `tests/manual/test_manual.py` doivent toujours reconnaître chaque ligne, 781 pour G4, 22 pour b5.

### Textes sans nouvelle commande

`wrapper/R2PTests.cpp` (RP-TXT-01) exige un texte pour chaque paramètre du registre. Compléter `tools/r2p_gen_texts.py` et `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv`, puis produire U01 via `tools/r2p_gen_help_inc.py` en zone temporaire. Ajouter exclusivement les 46 lignes, sans réécrire les lignes existantes. Conserver le défaut connu sur `ui.bar.presets` dans le relevé. Exiger zéro nouveau trou, traduction manquante ou identifiant interne affiché. RP-FIT-01 couvre les 3 732 variantes existantes et 184 nouvelles, soit 3 916. Les libellés de l’hôte restent anglais (EC-29).

**Propositions à valider avec le plan avant U01.** Le nom anglais est celui du § 2. Dans les lignes groupées, X prend successivement A, B, C et D. Les deux mots de graine ont chacun leur nom et la même phrase. Ces propositions ne constituent aucune validation du propriétaire.

| Indices | Nom français | Phrase française | Phrase anglaise |
|---|---|---|---|
| 735 | Division | Règle la durée d’un pas. | Sets the duration of a step. |
| 736 | Swing | Retarde les contretemps des pistes activées. | Delays offbeats on the enabled lanes. |
| 737–740 | Sortie CV X | Active la sortie X vers la matrice. | Enables output X to the matrix. |
| 741 | Pattern | En lecture, change de pattern à la prochaine mesure. | During playback, switches patterns at the next bar. |
| 742 | Politique de Gate | Choisit le comportement des Gates et des liaisons de notes. | Selects how gates and ties behave. |
| 743 | Mutation de hauteur | Active les variations de hauteur à la lecture. | Enables pitch changes during playback. |
| 744 | Probabilité de mutation | Règle la probabilité de modifier une hauteur. | Sets the chance of changing a pitch. |
| 745 | Étendue de mutation | Limite le déplacement en degrés de la gamme. | Limits pitch movement in scale degrees. |
| 746 | Fondamentale | Choisit la fondamentale de la gamme de mutation. | Sets the root of the mutation scale. |
| 747 | Gamme | Choisit les notes admises pour la mutation. | Selects the notes available for pitch mutation. |
| 748, 749 | Graine, poids fort / Graine, poids faible | Règle une moitié de la graine de TENSOR. | Sets one half of the TENSOR seed. |
| 750 | Mode de graine | Choisit entre tirages verrouillés et évolutifs. | Selects locked or evolving draws. |
| 751 | Swing des notes | Applique le Swing aux hauteurs et aux Gates. | Applies swing to pitch and gate. |
| 752–755 | Swing de la courbe X | Applique le Swing à la courbe X. | Applies swing to curve X. |
| 756 | Resynchronisation | Choisit le temps ou la mesure pour le recalage. | Selects beat or bar for resync. |
| 757, 763, 769, 775 | Variation X | Active les variations de la courbe X. | Enables variation on curve X. |
| 758, 764, 770, 776 | Probabilité X | Règle la probabilité d’exciter la dérive de X. | Sets the chance of exciting drift on curve X. |
| 759, 765, 771, 777 | Déviation X | Règle l’amplitude de la dérive de X. | Sets the drift deviation of curve X. |
| 760, 766, 772, 778 | Demi-vie X | Règle la demi-vie de la dérive de X en noires. | Sets the drift half-life of curve X in quarter notes. |
| 761, 767, 773, 779 | Polarité X | Choisit une sortie X unipolaire ou bipolaire. | Selects unipolar or bipolar output for curve X. |
| 762, 768, 774, 780 | Niveau X | Règle le niveau de sortie de X. | Sets the output level of curve X. |

## 9. Critères d’acceptation écrits avant mesure

**20 nouveaux résultats obligatoires** à ajouter, chacun dès son premier envoi de code, à `tests/expected_results.txt` sous la portée indiquée. Chaque ligne doit être présente une fois, avec résultat PASS et cas effectivement exercés. Un résultat manquant, dupliqué, interrompu ou sans témoin positif échoue. Une comparaison exacte désigne l’identité des octets ou des bits, sans tolérance. Ne jamais fabriquer le résultat attendu à partir de la sortie testée.

| Portée et identifiant | Envoi | Cas et condition de réussite |
|---|---:|---|
| `t2 T3-R1-01` | 1 | Compiler séparément la référence `1a049546e47d560751ff0504f35e9b098643ed10` et le candidat. Rejouer le corpus complet des 84 rendus T2 via le processeur, puis les 84 avec pont vide forcé, mêmes données, fréquences, blocs et queues. TENSOR vierge, aucune liaison TENSOR. Longueur, latence, deux canaux float32 finis et identiques bit à bit, Init joué non nul. Détecter un bit inversé sur copie. Archiver empreintes et premier écart. Maintenir T2-R1-01 contre `b4d73b8`. |
| `core T3-RNG-01` | 2 | R4. Comparer les transactions de production aux entrées natives indépendantes et aux vecteurs figés T1, mêmes octets B5/C1, mêmes graine dérivée, résultat et compteur. Croiser RANDOM V6 et ALTER V3 avec les sept portées, deux caractères, deux modes d’ALTER, montants 0, 1, 25, 100, longueurs 1, 16, 63, 64, graines 0, 1, 0x89ABCDEF et 0xFFFFFFFF. Refaire une suite alternée après restauration du compteur. Contrôler aussi les neuf versions par les suites natives macOS T1, 36 PASS et 17 empreintes conformes. |
| `core T3-SCOPE-01` | 2 | Pour chaque version stockée et chaque portée, contrôler la table de dispatch et les limites du § 5 avec sentinelles sur chaque champ, modes, pas masqués et quinze autres mémoires. V5/V2 refusent C/D. Contrôler V3 sur mémoire vierge, B1/B2/B3/B5 et C1 seul. Injecter une altération hors portée. Tester version inconnue, entrée invalide, note impossible, résultat neutre et compteur maximum −1 puis maximum. Refus ou neutralité V6/V3 sans écriture partielle ni incrément. |
| `core T3-COPY-01` | 2 | 16 × 16 paires. Collage brut exact depuis une capture figée malgré une modification ultérieure de l’original, y compris si une seule moitié change, destinations vierges, C1 seul, 64 pas et modes. Rejet de même source, identité, absence ou altération de capture, longueur, somme et index faux. Aucun autre champ touché. |
| `core T3-PAT-01` | 2 | Comparer lot par lot à un séquenceur natif indépendant les 16 index, demande, attente, PLAY, phase, pas, Gate, notes et quatre CV. Arrêt, pause, RUN, lecture 4/4 et 7/8, changements juste avant, sur et après frontière, demandes multiples et annulation, Reset, seek, boucle et reprise hôte. Zéro bascule anticipée ou doublon. |
| `core T3-PLAY-01` | 2 | Vérifier les 11 divisions, Swing 0 et 100 et ses cinq interrupteurs, politiques, mutation (12 racines, 15 gammes, bornes), deux modes de graine, Reset, Resync Beat/Bar et les quatre courbes aux neuf vitesses, deux polarités et niveaux extrêmes. Comparer les lots, décisions et observations au moteur T1. OFF puis ON doit retrouver le même lot que le témoin actif en continu. |
| `core T3-RT-01` | 2 | R8. Appels instrumentés d’`Engine::process` avec plus de 64 remplacements, retraite saturée puis collecte, rafale avant un seul bloc, publication concurrente, état vide, actif, retour au vide et effacement du dernier Gate. Exiger zéro violation RTSan, aucune attente, perte de ressource ou lecture mixte, activité et retraits prouvés, dernière génération entière appliquée après reprise. Compléter avec les paramètres réels dès l’envoi 3. |
| `t2 T3-CPU-01` | 2 | Mesure R8 selon le protocole ci-dessous, avant et après raccord complet. Budgets T2 tenus à vide et en charge, coût des remplacements publié séparément. |
| `core T3-REG-01` | 3 | Comparer les trois préfixes Git du plan et les 46 lignes du § 2 à une table attendue indépendante du générateur. Total 781, sept automatisables TENSOR exactement, 39 autres sans automatisation, tous les noms uniques. Vérifier options, unités, défauts, pas, bornes, drapeaux et portée. Aucune destination ni famille, même forcée. Régénération idempotente. |
| `core T3-SEED-01` | 3 | Tester toutes les valeurs 0–65535 de chaque moitié avec l’autre fixée successivement à 0 et 65535, reconstitution exacte et passage entre 65535 et 65536. Vecteurs complets 0, 1, 0x7FFFFFFF, 0x80000000, 0x89ABCDEF, 0xFFFFFFFF. Comparer Locked/Evolving et Reset au natif, sans changement du compteur de composition par la lecture. |
| `core T3-STATE-01` | 3 | R5. Pour chaque paramètre, champ et moitié de mémoire pris isolément puis tous ensemble, exiger v9 si différent, v6/v7/v8 après retour exact au défaut. 16 mémoires distinctes, 64 pas, contenus et modes extrêmes, données masquées, chaînes historiques et vides. 300 projets v9 déterministes supplémentaires, décodage, réencodage et prochain tirage exacts. Vérifier les presets ligne par ligne. |
| `core T3-BAD-01` | 3 | Toutes les classes de refus du § 4, notamment bloc dupliqué ou manquant, v9 tronquée à chaque limite, longueur et alphabet, index, mode, configuration, compteur, version, destination, portée, données non finies et dépassement des bornes. Récipient prérempli et diagnostic vérifié. État de destination strictement intact. |
| `t2 T3-REF-01` | 3 | Vérifier les 388 témoins historiques de tirages et d’état, les v6/v7 et les 16 combinaisons v8 (A–D × Source/Via × projet/preset) dans les deux sens avec `1a049546`. Même writer et mêmes octets. Refus atomique v9 par ce lecteur, au moins un cas par famille de données et un projet complet. Maintenir T2-REF-01 et ses 16 refus v8 par `b4d73b8`. |
| `wrapper T3-HOST-01` | 3 | Processeur réel. Contrôler les 46 paramètres typés, les sept automatisations, limites, pas, aller-retour normalisé de chaque mot de graine et absence d’apprentissage MIDI, y compris fichier forgé. Vérifier le son et les index avec blocs 0, 1, 17+47+1, 64, 257 au-delà du maximum annoncé et 512, commandes RUN paires et impaires, Resync, Panic, transport inconnu, export et retour, deux instances. Aucun bloc fictif, perte de note, note coincée ou propagation entre instances. |
| `wrapper T3-STORE-01` | 3 | Sauvegarder, rouvrir dans une autre instance et réenregistrer le même bloc DAW, son et prochain tirage exacts. Rouvrir v1 à v8 sur instance remplie. Tester preset usine, utilisateur, export, import, Init et banque. Aucune ligne de données TENSOR dans un preset, liaisons v8 admises. Projet v9 renommé ou invalide refusé sans mutation. Vérifier hors restauration et pendant restauration les notifications attendues. |
| `wrapper T3-R2-01` | 3 | Comparer la projection TENSOR brute, y compris graine, compteur, EDIT, configuration et 16 paires, avant/après chaque opération du son. Randomize, Mutate, Evolve (départ, pas, remise à zéro, validation), Random contextuel, tous profils et familles, masques, liaisons, banque, Init, preset et historique. Vérifier les liaisons protégées du § 6 octet pour octet pour les opérations de hasard, jusqu’au budget plein. Témoins où le son change réellement. Zéro écriture ou notification TENSOR. |
| `wrapper T3-AIDE-01` | 3 | Vérifier séparément les 46 entrées nouvelles, leurs quatre champs exacts validés, unicité, absence d’identifiant interne, 184 variantes sans coupe et largeur ≤ 360 px. Aucun changement dans le relevé des contrôles graphiques du produit. Le FAIL historique RP-TXT-01 ne peut masquer un écart sur T3. |
| `wrapper T3-EDIT-01` | 4 | Tester les 16 cibles avec suivi activé, désactivé et réactivé, pendant l’attente et le changement de PLAY. Actions d’édition, RANDOM, ALTER et collage terminées sur la cible initiale, sans toucher les autres. Une seule publication par modification, aucune pour refus et copie. Vérifier l’isolement des presse-papiers, la sauvegarde, le rappel et le prochain tirage par les entrées de production. |
| `wrapper T3-R3-01` | 4 | Pour RANDOM et ALTER aux sept portées, Reset, changement de graine, édition, collage et historique, comparer les 735 valeurs et l’état sonore du § 6, y compris banque intégrée, liaisons Source/Via, compteurs, identité et état modifié du preset. Zéro différence ou notification du son. Exiger des opérations réussies et des refus. Pour R2 et R3, contrôler aussi directement les champs et écouter les paramètres afin de détecter les réécritures à valeur égale. |
| `wrapper T3-UNDO-01` | 4 | Enchaîner édition sonore, RANDOM TENSOR, action sur la banque, ALTER, collage et édition groupée de graine. Remonter puis redescendre étape par étape dans l’ordre exact avec compteur, chaînes brutes et prochain tirage identiques. Intercaler une automation étrangère. Vérifier un seul geste par entrée, aucun doublon, neutralité et refus préservant Redo, nouvelle branche, 129 actions, limite 64 Mio, restauration valide ou refusée et notifications sans boucle. Vérifier aussi un son retouché puis remis à sa valeur, avec TENSOR seul différent et preset toujours propre. |

**Mesure R8.** Sur macOS arm64, même compilation Release, 48 et 96 kHz × blocs 64 et 512 × Init et Cross Metal × vide et charge. À vide comparer à `1a049546` avec les mêmes notes. En charge utiliser le témoin de relecture précalculée T2 sur les mêmes notes et quatre courbes reliées. Vérifier les octets audio avant chronométrage. Par série, 256 blocs de chauffe, sept paires alternées de 2 048 blocs mesurés, aucun retrait. Rapporter en µs et en pourcentage du temps de bloc la médiane des médianes, la médiane des 95ᵉ centiles et le maximum absolu. Pour les écarts appariés en points, médiane des sept différences, au plus 0,5 et 1 à vide, 2 et 5 en charge (médiane puis 95ᵉ centile). Mesurer séparément la prise d’une image complète de 16 mémoires plus paramètres, mêmes statistiques, nombre effectif de prises et maximum, hors temps du producteur. Toute anomalie est rapportée. Maintenir les limites et le témoin antérieurs de T2-CPU-01. Vérifier aussi zéro allocation et libération dans G-18w. RTSan sur le cœur et contrôle JUCE sont deux preuves distinctes.

**Fichiers de banc et CI à prévoir.** Dans `tests/core/`, créer `test_tensor_project.cpp` (REG, SEED, STATE, BAD), `test_tensor_composition.cpp` (RNG, SCOPE, COPY) et `test_tensor_playback.cpp` (PAT, PLAY, RT). Dans `tests/wrapper/`, créer `TensorProjectTests.cpp` pour les sept contrôles du processeur. Compléter `tests/support/TensorTestAccess.h` pour observer les générations, index et compteurs sans voie de production supplémentaire. Enregistrer les suites dans `tests/core/main.cpp` et `tests/wrapper/WrapperTests.cpp`, sans point d’entrée local. Compléter `CMakeLists.txt` et `cmake/Plugin.cmake` pour ces tests, S05 et S07. Appliquer à S07 le calcul strict de Sequencer, sans contraction ni calcul rapide, ou `/fp:strict` sous MSVC.

Dans `tests/tensor-integration/`, compléter `drivers.cmake`, `reference.cpp`, `render.cpp`, `cpu.cpp`, `compare.py` et `check-inventory.sh` pour les doubles références, les refus et mesures distincts, sans changer les pilotes historiques sur leurs cas d’origine. Dans `.github/workflows/arch-g4.yml` extraire les deux références par SHA complet dans des arbres indépendants, contrôler les empreintes, compiler avec le même outillage, archiver comparaisons, journaux et mesures. Vérifier qu’aucun nouveau contrôle ne peut manquer sans faire échouer la barrière.

## 10. Envois de phase 2 et conditions d’arrêt

Ces envois restent **à autoriser**. Chacun doit compiler, donner son propre verdict ARCH-G4 et conserver les preuves des envois précédents. Les adaptations du § 8 sont à livrer avec leur cause. Aucun test en attente, aucun substitut fictif pour franchir un envoi.

| Envoi | Contenu et limite | Preuves exigées avant la suite |
|---|---|---|
| 1 · Références | Banc à double référence, inventaire et garde du préfixe. Rétablir la fidélité du générateur sur 735 en zone temporaire. Aucun changement de production. | R1, contrôle du bit inversé, préfixes inchangés, deux générations identiques. **1/20** |
| 2 · Modèle et lecture | S04–S07 et S14–S17. Types natifs décodés, préparation et consommation des images, composition et presse-papiers hors audio. Piloter les nouvelles fonctions de production depuis le banc, sans paramètre exposé ni changement du format du morceau à ce stade. | RNG, SCOPE, COPY, PAT, PLAY, RT, CPU et R1. **8/20** |
| 3 · Registre et projet | S01–S03, conversion des paramètres S04–S05, S08–S13, raccord de S14–S17, P01–P02, U01. Exposer les 46 paramètres seulement en même temps que leur effet, la protection des presets et du RANDOM sonore, l’historique par domaine, la sauvegarde et les preuves de couverture. Intégrer les textes validés. | REG, SEED, STATE, BAD, REF, HOST, STORE, R2, AIDE, reprise de RT et CPU avec le registre, deux références et toutes les adaptations. **17/20** |
| 4 · Actions de l’instance | S06–S07, S10–S11 et P01–P02, seulement pour raccorder éditions, RANDOM, ALTER, copie, collage et historique à l’instance. Aucune commande visible. | EDIT, R3, UNDO. Refaire R1 à R5, R8, T1 et T2. **20/20** |
| 5 · Rapport | Documents seuls, `docs/TENSOR/T3-RAPPORT.md` distinct, diff par fichier et fonction contre le verrou, références, résultats, coûts, limites et projet d’amendement final. Ne pas déplacer le verrou de sa propre initiative. | Verdict du SHA de documentation et vérification intégrale des **20/20**, du périmètre et des échecs connus. |

**À chaque envoi.** Vérifier les messages et la branche suivant [AGENTS.md](../../AGENTS.md), la construction réellement partie sur le SHA envoyé et son verdict avant le suivant. Vérifier également R2-B2 si déclenché. Contrôler le diff cumulé contre `b1042494`, les 17 empreintes T1, les 36 PASS T1, les 21 PASS T2, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, les contrôles de temps réel et l’inventaire T3 cumulatif. Conserver les journaux, les nombres de cas et les témoins négatifs. Aucun envoi vers `main`.

**Référence pour les écarts.** Le [rapport T2](T2-RAPPORT.md) distingue les échecs déjà inscrits à la barrière des 19 échecs non attendus connus. Comparer les noms et le détail des écarts, même lorsque le total reste stable.

`RG-FLOW`, `UI04-CLIP`, `TRK-G`, `HUD-CTX`, `B204-APPLY`, `M1-APPLY`, `MICRO-COLON`, `ENG-TEXT`, `BAR-R1`, `RI-HOLD-02`, `RI-HOLD-05`, `MX-SYNC-01`, `MX-LAY-01`, `MX-COST-01`, `MO-RING-GAP-01`, `RP-TXT-01`, `RP-GEST-01`, `BL-COST-01`, `S-COST-01`.

Un verdict global rouge reste rouge. En cas d’écart nouveau ou aggravé, de mesure absente, de dépassement, d’empreinte divergente ou de demande hors tableau, suspendre l’envoi suivant, documenter et revenir à Claude et au propriétaire. Signaler à part chaque occurrence de BL-FLUID-01, même intermittente, sans modifier la liste ni les seuils.

### Risques à suivre pendant la relecture

- Une régénération naïve peut retirer 32 paramètres et changer cinq minima. Les empreintes et le contrôle de l’ordre doivent bloquer avant écriture.
- Un changement de version ou une copie de tout `PluginState` peut contaminer les presets, l’annulation ou la reprise d’un tirage. Vérifier les deux projections et les écritures, y compris si la valeur ne change pas.
- Un remplacement d’image en cours de lot peut couper une note ou mélanger deux générations. Les comparaisons par lot, la saturation de la file et le dernier relâchement sont bloquants.
- La CI vérifie les drapeaux et le son du VST3. Seul T6 établira la présentation réelle des sept automatisations, le transport et les entrées CV dans Reason.

**Suite proposée.** Claude vérifie le périmètre de l’amendement, notamment S14–S17 et les données U01, puis soumet le plan et ses textes au propriétaire pour feu vert explicite. Les deux questions fonctionnelles du § 1 ont reçu réponse. Aucun code T3 n’est autorisé par ce document.

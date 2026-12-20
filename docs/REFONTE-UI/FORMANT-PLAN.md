# Étape 4 · Formant dans PROCESS V5

Plan de codage du 20 décembre 2026, pour relecture. **Aucune autorisation de code à ce stade.**
[Consigne](CONSIGNE-CODEX-FORMANT-PLAN.md) · [Décisions du 19 et du 20 décembre, entrée de 17 h 41](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Verrou § 16](../V1-DSP-FINAL-LOCK.md#16-amendement-validé-le-20-décembre-2026-trajets-de-la-scène-fm).

Le propriétaire a répondu « Oui, ces réglages (Recommandé) », « Plus de voyelles » puis « Oui, cet ordre (Recommandé) ».
Dans WT, FM et GLOBAL, le menu FILTER ajoutera **Formant** après Modal. VOWEL balaiera **A, È, É, I, U, EU, O, OU**.
SHIFT déplacera les trois résonances ensemble. RES et KEY reprendront les commandes de chaque emplacement.
Le son d’un état existant doit rester identique au bit près. Ladder, Morph et Diode attendent leur propre décision.

**Décision préalable nécessaire.** Avec six paramètres ajoutés après TENSOR, le registre passe de 782 à 788.
Des assertions historiques imposent littéralement 782 dès la compilation, notamment dans
[test_state.cpp](../../tests/core/test_state.cpp), [test_tensor_project.cpp](../../tests/core/test_tensor_project.cpp)
et [Editor.cpp](../../tests/t5b/Editor.cpp). Une compilation du produit étendu avec ces assertions intactes est impossible.
Le § 5 distingue les fichiers prévus et les incompatibilités à faire arbitrer. Les tests historiques restent gelés
tant qu’un accord distinct ne désigne pas les adaptations. Aucun test n’a été exécuté pour ce plan.

## 1. Son proposé

### 1.1 Trois résonances en parallèle

Chaque canal reçoit trois passe-bandes du second ordre, tous alimentés par le même signal. L’addition donne
une enveloppe de voyelle sur une dent de scie, un bruit ou un son FM assez riche. Une sinusoïde isolée ne fournit
pas les harmoniques absentes. Le filtre ne produit ni voix enregistrée ni fondamentale supplémentaire.

Fréquences centrales en Hz. Je propose la série masculine de référence de CALLIOPE (1989) reproduite par
Frédérique Guitard, Université de Lorraine, 2014, [annexe, tableau 12, p. 72 du mémoire](https://docnum.univ-lorraine.fr/public/BUMED_MORT_2014_GUITARD_FREDERIQUE.pdf#page=74).
On reprend une seule colonne par formant, sans les lignes d’écart type. Les exemples, les largeurs et le mélange
sont des choix de conception. Les trois colonnes sont des résonances vocales, indépendantes des codes de filtres.

| VOWEL | Son | Exemple | API | Formant 1 | Formant 2 | Formant 3 |
|---:|---|---|---|---:|---:|---:|
| 0/7 | A | patte | /a/ | 684 | 1 256 | 2 503 |
| 1/7 | È | père | /ɛ/ | 530 | 1 718 | 2 558 |
| 2/7 | É | été | /e/ | 365 | 1 961 | 2 644 |
| 3/7 | I | lit | /i/ | 308 | 2 064 | 2 976 |
| 4/7 | U | lune | /y/ | 300 | 1 750 | 2 120 |
| 5/7 | EU | feu | /ø/ | 381 | 1 417 | 2 235 |
| 6/7 | O | dos | /o/ | 383 | 793 | 2 283 |
| 7/7 | OU | roue | /u/ | 315 | 764 | 2 027 |

### 1.2 Course et stabilité

- Sur la position effective bornée entre 0 et 1, multiplier par 7. Dans l’intervalle entre deux voyelles,
  la fraction parcourue est t. Interpoler chaque fréquence en octaves avec le poids **t²(3 − 2t)**.
  Les huit centres sont atteints, la pente rejoint zéro des deux côtés de chaque repère, sans cran, saut de section,
  retour OU → A ni remise à zéro. À 50 %, les trois fréquences sont les moyennes géométriques de I et U.
- À chaque échantillon moteur, appliquer en demi-tons le même déplacement aux trois centres.
  Il vaut **SHIFT + 12 × KEY × log₂(max(noteHz, 1) / 261,6255653005986) + écart stéréo**.
  KEY à 0 laisse les centres fixes. À 1, le passage du do central au do supérieur les double.
  Employer la note déjà reçue par FilterContext, y compris pendant le glissement de hauteur.
  En Linked, écart nul et états gauche/droite indépendants. En Dual Mono, ajouter 6 × SPREAD à gauche
  et soustraire autant à droite, comme dans le filtre actuel. Borner la transposition totale à ±24 demi-tons
  par canal pour préserver les rapports de fréquence. Les extrêmes de la table déplacée restent entre 75 et 11 904 Hz.
- Choix proposé pour chaque bande, filtre à variables d’état à intégration trapézoïdale (TPT) en double précision,
  deux états, fréquence précompensée par tan(π f / fréquence moteur), amortissement 1/Q, sortie passe-bande
  multipliée par 1/Q pour un gain unitaire au centre. **Q = 5 + 19 × RES**, soit 5 à 24, 8,8 au réglage initial.
  Somme pondérée **0,50 / 0,30 / 0,20**. Même pondération sur toute la course. Aucun gain automatique,
  écrêtage supplémentaire, retour entre bandes ou mode d’auto-oscillation. Contrôler aussi les extrêmes modulés au § 6.
- Base de VOWEL et SHIFT lissée sur 20 ms comme RES et KEY. Appliquer les modulations de la MATRIX après ce
  lissage. Pour les destinations audio, recalculer la cible à chaque échantillon sans quantifier en blocs.
  Limiter la vitesse de la position de voyelle **dans Formant seulement** à une course complète par 5 ms,
  dans les deux sens, y compris pour un saut de modulation. Initialiser sur la première cible au démarrage.
  Cette limite atténue les balayages extrêmes à fréquence audio. Elle ne modifie ni la valeur de base ni la liaison.
- Conserver le suréchantillonnage de [Engine::oversamplingFor](../../source/engine/Engine.cpp).
  Pour 44,1 / 48 / 88,2 / 96 kHz, facteurs respectifs 2 / 1 / 1 / 1 en Eco et Normal,
  4 / 2 / 2 / 2 en High. Aucune conversion ni latence ajoutée. Coefficients communs en Linked, calcul
  indépendant en Dual Mono quand l’écart l’exige. Réutiliser les coefficients inchangés. Aucun calcul de bande
  sur Off ou les quatre anciens types. Au plus 18 bandes actives et 36 états scalaires pour les trois emplacements stéréo.
- Dans [FilterSlot](../../source/dsp/Filters.cpp), conserver les branches 0 à 4 et leur ordre de calcul.
  Ajouter le cas 5 et la remise à zéro de ses seuls états. Changement de type par le fondu existant
  de 2 ms à la sortie puis à l’entrée. Réinitialiser lors de la préparation et des réinitialisations usuelles.
  États préalloués, traitement des valeurs infinitésimales selon le moteur, aucune mémoire dynamique au rendu.

### 1.3 Commandes

| Réglage | Plage et valeur initiale | Effet avec Formant |
|---|---|---|
| VOWEL | 0 à 100 %, A à 0 % | Position continue, 7 intervalles égaux |
| SHIFT | −12 à +12 demi-tons, 0 | Déplace les trois centres sans transposer l’entrée |
| RES | 0 à 100 %, 20 % | Resserre les bandes quand on monte |
| KEY | 0 à 100 %, 0 % | Part du suivi de note |
| POS | Pre par défaut, Post | Avant ou après les deux destructions de la chaîne |
| STEREO, SPREAD | Linked par défaut ou Dual Mono, 0 à 100 %, 0 % | Écart inactif en Linked, valeur conservée |
| EXCITE, EXC LEVEL | Off par défaut, Note, Manual, 0 à 100 %, 50 % | Impulsion commune aux deux canaux avant les trois bandes, niveau inactif sur Off |
| MIX, OUT | 0 à 100 %, 100 %, puis −24 à +24 dB, 0 dB | Mélange sec/filtré puis gain, y compris gain à MIX nul |
| ARM | OFF par défaut, ON | Conserver la politique commune des queues et l’autorisation existante |

Les défauts concernent Init. Changer de type conserve les réglages partagés. Réutiliser [Chain.cpp](../../source/engine/Chain.cpp)
pour le front de note et l’impulsion manuelle, sans tripler l’excitation. ARM ne crée aucune source sonore.
Seul le geste validé achevé de OFF à ON autorise les modules armés. Conserver PANIC, la garde des queues non armées
et la protection de sortie du § 15. Aucun effet de CUTOFF, DRIVE, FREEZE ou des anciens modèles sur les trois centres.

## 2. Registre, Reason et MATRIX

Les trois paramètres TYPE gardent StableID, indice, défaut Off et caractère non automatisable. Ajouter le choix
interne « F5 Formant » à l’indice 5, après Off 0, Multimode 1, Comb 2, Nonlinear 3 et Modal 4.
Les anciens indices ne changent pas. Le maximum passe de 4 à 5. **La position normalisée de TYPE change**,
par exemple Modal passe de 1 à 0,8. Vérifier la réouverture dans Reason par le choix réellement restitué.
Ne pas convertir aveuglément une ancienne valeur normalisée. Si Reason écrase un état restauré et change
le filtre, arrêter avant de livrer et soumettre le cas. Aucun remplacement silencieux d’un identifiant.

Après `tensor.enabled` (781), ajouter ces six flottants de son, automatisables, version d’introduction 11.
Numéros VST3 prévus par la règle de [l’inventaire hôte](../../tests/host/expected_vst3_param_ids.txt),
sans collision avec ses 782 lignes de paramètres. Ils restent à confirmer par lecture du VST3 compilé.

| Indice | StableID | Nom Reason | ParamID VST3 prévu | Étape du signal |
|---:|---|---|---:|---:|
| 782 | flt.wt.vowel | FLT WT Vowel | 1309096244 | 1 |
| 783 | flt.wt.shift | FLT WT Shift | 1306103729 | 1 |
| 784 | flt.fm.vowel | FLT FM Vowel | 1976016798 | 2 |
| 785 | flt.fm.shift | FLT FM Shift | 1973024283 | 2 |
| 786 | flt.gl.vowel | FLT GLOBAL Vowel | 683839804 | 4 |
| 787 | flt.gl.shift | FLT GLOBAL Shift | 680847289 | 4 |

VOWEL est linéaire de 0 à 1 en mémoire, profondeur unitaire de 1. SHIFT est en demi-tons, profondeur unitaire
de 24 demi-tons. Les deux acceptent contrôle et audio, comme RES. KEY reste au rythme de contrôle.
Mêmes groupes flt.wt, flt.fm, flt.gl et mêmes règles de causalité, Source, Via, profondeur, limitation et
protection TENSOR. Toute la course est modulable. Conserver les liaisons en quittant Formant. Ne pas les appliquer
aux autres filtres. Un LFO lent centré sur 50 % peut parcourir les huit voyelles, sans commande TALK ajoutée.

**Le son comporte désormais deux plages.** Garder le préfixe historique 0–734 et TENSOR 735–781
(47 paramètres dont 8 automatisables). Ajouter le son 782–787, soit **741 paramètres de son et 788 en tout**.
Borner explicitement TENSOR aux 47 lignes. Parcourir les deux plages son sans supposer que les 741 indices
se suivent. Dimensionner par le registre entier tout tableau indexé par ParamId. Préserver les trois blocs
de 27 réglages de filtre et leurs décalages FltOff. Relier séparément chaque base à sa paire VOWEL/SHIFT.

Appliquer cette séparation aux rampes, valeurs effectives, contrôles MIDI, restauration exacte, annulation commune,
état modifié, verrouillages, RESET, MATRIX, évolution et comparaisons. Ne jamais copier la fin du registre comme
si elle appartenait entièrement au projet TENSOR. Préserver les tirages historiques à graine égale, y compris les
destinations aléatoires de MATRIX. Proposition prudente pour ce lot, ne pas tirer le choix 5 ni les six valeurs
nouvelles au hasard. Conserver un Formant choisi lors d’un tirage de type et l’ordre des tirages préexistants.
RESET explicite rétablit les défauts dans sa portée.

## 3. État et compatibilité

- Conserver le choix actuel d’écriture v6/v7/v8/v10 lorsque les trois types restent dans 0–4, les six valeurs
  sont aux défauts exacts et aucune liaison, même désactivée, ne les désigne. Les anciens fichiers v1 à v10
  gardent leur migration, leurs numéros de type et les mêmes octets réécrits que le § 16 à métadonnées égales.
  Initialiser les six champs absents à zéro, y compris au chargement sur un son qui les utilisait.
- Sinon, proposer **SUBDESTRUCKT_STATE 11**, avec les 735 lignes son suivies des six nouvelles, chacune une fois,
  par StableID et bits flottants. Conserver les valeurs même si le filtre est désactivé. L’enveloppe PATHS 1
  éventuelle reste extérieure et inchangée. Un preset v11 contient les 741 valeurs son et aucune section projet.
  Un morceau v11 inclut la section TENSOR 2 complète, limitée aux 47 paramètres et aux mémoires existantes,
  même si elle est vide. Adapter les conditions actuelles qui imposent le projet à partir de v9.
- Aucun ancien fichier ne peut introduire le type 5, un identifiant nouveau ou sa destination. Refuser avant
  application une version future, un type invalide, une valeur non finie, un doublon, une absence, une troncature,
  une portée incohérente ou un trajet invalide. Conserver les limites de lecture. Un ancien lecteur refusera v11.
  Charger un preset conserve le projet TENSOR en cours. Les états internes des résonateurs ne sont pas sauvegardés.
  Les banques d’usine, LIMITER à l’Init et la politique de restauration d’ARM restent ceux du § 16.

## 4. Interface et aides proposées à Claude

PROCESS V5 conserve la rangée FILTER, ses dimensions et sa miniature de signal. Le menu montre
Off, Multimode, Comb, Nonlinear, Modal et **Formant**, avec la casse existante pour les choix antérieurs.
Nom sans code dans les trois menus et dans FULL CHAIN. Pas de nouvelle page, de source de démonstration
ou de courbe théorique à la place du son. Si le dessin doit changer, Claude fournit la maquette avant le code visuel.

- Au centre, dans l’ordre, VOWEL, SHIFT, RES, KEY. Puis la séparation et les huit réglages communs de V5,
  dans l’ordre de V5. Conserver ses légendes compactes EXC et EXC LVL, le bouton d’impulsion manuelle et les
  indications d’inactivité. Identifier les deux nouveaux paramètres avant le classement par décalage dans
  [Process.inc](../../ui/u1/Process.inc). Sinon ils seraient rangés avec ARM et recevraient la légende FB MODE.
- Proposition pour l’espace libre de l’en-tête à droite de TYPE, **A** sur le repère, **A → È 50 %**
  à mi-chemin du premier intervalle. Afficher la progression locale arrondie au pourcentage, sans arrondir le son.
  À 50 % de course totale, lire **I → U 50 %**. Position globale sous le bouton et pour la saisie.
  Lire la cible effective quand une modulation est publiée, sinon la base. Distinguer visuellement la valeur
  modulée de la valeur enregistrée. L’indication suit la commande avant la limite de vitesse interne, sans prétendre
  mesurer le spectre. Aucun nouveau relevé du moteur. Actualisation par le mécanisme existant au changement de texte.
- Garder rotation continue, saisie par Entrée, réglage fin, clavier, focus, annulation en un geste, anneaux,
  menu MATRIX dans FLT, inspection et accessibilité. Respecter les accents È et É. Les anciens raccourcis
  PERFORMANCE de CUTOFF restent inactifs sur Formant. RES reste actif. Aucun changement de dessin de PERFORMANCE.

| Cible | Aide FR | Aide EN |
|---|---|---|
| TYPE | Formant donne au son une couleur de voyelle. Essayez une dent de scie ou du bruit. | Formant gives the sound a vowel tone. Try a saw wave or noise. |
| VOWEL | Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son. | Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound. |
| SHIFT | Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée. | Move all three resonances together. At +12 their frequencies double while the played note stays the same. |
| RES | Montez RES pour resserrer les trois résonances et faire ressortir la voyelle. | Raise RES to narrow the three resonances and bring out the vowel. |
| KEY | À zéro, la voyelle garde ses fréquences. Au maximum, les résonances suivent la note à partir du do central. | At zero the vowel keeps its frequencies. At maximum the resonances track the note relative to middle C. |
| CUTOFF | Sans effet avec Formant. Utilisez SHIFT pour déplacer les résonances. | No effect with Formant. Use SHIFT to move the resonances. |

Conserver les explications antérieures dans leur contexte. Ajouter Formant à la liste de TYPE et corriger
la restriction « F1 et F3 seulement » de RES quand Formant est choisi. Pour les deux nouvelles commandes
hors Formant dans l’inspecteur, « Choisissez Formant pour entendre ce réglage. » / “Select Formant to hear this control.”
Réutiliser les aides communes, notamment celle d’ARM. Textes à relire avant intégration.

## 5. Liste fermée proposée pour le futur code

**Cette mission** se limite à ce plan et au [rapport TRAJETS T4](TRAJETS-T4-RAPPORT.md) déjà écrit.
La liste ci-dessous n’ouvre aucun fichier aujourd’hui. Les chemins d’une même ligne partagent le dossier indiqué.
Les fichiers neufs sont signalés. Aucun changement de dépendance, de lanceur officiel ou de barrière.

### 5.1 Produit et génération, après accord exprès sur source/ et plugin/

| Dossier | Fichiers | Seul objet |
|---|---|---|
| tools | `gen_params.py` | Trois choix prolongés et six ajouts. Vérifier la table § 16 après inversion de ces seules différences, puis le candidat entier. |
| docs/generated | `PARAMETERS.md` | Inventaire produit par le générateur. |
| source/core | `ParamTable.inc`, `Parameters.h`, `Parameters.cpp` | Table générée, deux plages de son, borne TENSOR, correspondances des trois paires, présentation des unités. |
| source/core | `StateCodec.h`, `StateCodec.cpp` | Version 11, lecture et écriture par portée, contrôles des versions antérieures. |
| source/core | `ModMatrix.cpp`, `RandomContext.cpp`, `PresetOps.cpp` | Destinations valides, contexte actif, maintien des tirages, reset et copies séparées. |
| source/dsp | `Formant.h` (neuf), `Filters.h`, `Filters.cpp` | Table, banque de trois bandes par canal, états et type 5. |
| source/engine | `Engine.cpp`, `ModRuntime.h`, `ModRuntime.cpp` | Rampes et valeurs des deux plages, extinction TENSOR, tableaux de destinations sans dépassement. |
| plugin | `PluginProcessor.h`, `PluginProcessor.cpp` | Pont hôte, gestes, MIDI, restauration exacte, publication, comparaison du preset, historique et isolation TENSOR. |
| ui | `TensorControls.cpp`, `TensorView.cpp`, `TensorView.h` | Limiter les contrôles TENSOR à 735–781. Aucun changement visuel de TENSOR. |
| ui | `SoundDesignView.cpp`, `FlowReader.cpp` | Paramètres visibles par type et lecture de VOWEL/SHIFT en priorité pour Formant dans le parcours du signal. |
| ui/u1 | `Process.inc` | Quatre commandes propres, affichage de la voyelle, interaction, rafraîchissement. |
| ui | `Components.cpp`, `HelpBubbles.cpp` | Affichage et saisie en pourcentage de VOWEL, sélection de l’aide contextuelle. |
| ui/r2 | `Labels.inc`, `HelpTexts.inc`, `HelpLines.inc` | Noms, choix supplémentaire, textes bilingues et conditions d’effet. |

[Chain.cpp](../../source/engine/Chain.cpp), les deux autres modules de destruction, la sécurité, PATHS, les banques
et le moteur TENSOR restent intacts. Le menu MATRIX parcourt déjà le registre et classe les groupes flt dans FLT.
Aucune extension implicite en cas de besoin imprévu.

### 5.2 Preuves et rapports futurs

- Fichiers neufs dans `tests/formant/` uniquement, `Bandes.cpp` (fréquences, glissement, stabilité),
  `Registre.cpp` (état, MATRIX, hôte), `Rendus.cpp` (identité et coût), `TempsReel.cpp` (interceptions),
  `Interface.cpp` (gestes et affichage), `drivers.cmake` et `run.py` (banc privé séparé contre deux exports).
  Aucun point d’entrée local dans les anciens bancs. Les preuves nouvelles s’ajoutent au passage officiel.
- Dans `docs/REFONTE-UI/`, `FORMANT-F1-RAPPORT.md` et `FORMANT-F2-RAPPORT.md` neufs, avec critères,
  résultats, premier échec éventuel et reprises. Pour chaque commit mesuré, conserver la sortie documentaire
  standard dans `docs/TENSOR/PASSAGES-MAC/<passage>/` uniquement pour `resultats.txt`, `cpu.txt`,
  `empreintes.txt` et `machine.txt`, identifiant attribué par le lanceur.
  Ne verser ni binaire, ni WAV, ni journal privé.

### 5.3 Incompatibilités historiques à arbitrer séparément

**Zéro adaptation autorisée par le présent plan.** Cette liste de lecture borne le complément proposé en Q1.
Avant le code d’intégration, recenser dans chaque fichier les assertions exactes, anciens et nouveaux effectifs,
empreintes et motifs. Présenter ce complément à Claude et au propriétaire. Conserver les anciens jeux d’essai,
limites, perturbations d’un bit et verdicts. Interdit de simuler un registre de 782 dans le candidat pour les tests.

| Dossier | Fichiers concernés à vérifier dans le complément | Preuve à préserver si adaptation autorisée |
|---|---|---|
| tests/core | `expected_param_ids.txt`, `test_state.cpp`, `test_tensor_project.cpp`, `test_g4_features.cpp`, `test_g43_d2.cpp`, `test_g43_z.cpp`, `test_r2t.cpp`, `test_g41_audit.cpp`, `test_engine.cpp` | Préfixes exacts et six ajouts séparés, même couverture audio et mêmes scénarios historiques, limites des versions 1 à 10. |
| tests/host | `expected_vst3_param_ids.txt`, `HostTests.cpp` | Les 782 associations à l’identique, six ajouts en fin et contrôle des six automatismes. |
| tests/t5 | `Controls.cpp`, `Editor.cpp`, `History.cpp`, `Main.cpp` | Isoler les 47 paramètres TENSOR, garder le parcours des 735 commandes initiales, vérifier à part les trois TYPE étendus. |
| tests/t5b | `Editor.cpp`, `Render.cpp` | Avant/après, empreintes des préfixes, table, aides, hôte et rendu. |
| tests/tensor-integration | `reference.cpp` | Distinguer compilation du témoin figé et du candidat. Aucune régénération du témoin. |
| tests/wrapper | `WrapperTests.cpp`, `Ui04Tests.cpp`, `TensorProjectTests.cpp`, `CoverageTests.cpp`, `U1Tests.h`, `R2B2Tests.cpp`, `R2KTests.cpp`, `R2PTests.cpp`, `B204Tests.cpp`, `B205Tests.cpp` | Ordre, choix, identifiants, passages visibles, noms, accessibilité et aides. Garder les anciennes occurrences et compter les nouvelles séparément. |
| tests/u1-moteur1, tests/surete, tests/trajets | respectivement `Render.cpp`, `Etat.cpp`, `Rendus.cpp` | Relever les limites des anciens pilotes privés. Les conserver sur la référence et faire les nouvelles comparaisons dans tests/formant. |

Toute adaptation acceptée sera d’abord déclarée fichier par fichier dans `docs/REMISE-EN-ORDRE-CI.md`.
Pour tout retrait, exiger la réponse datée et littérale dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`
avant mesure. Les deux inventaires d’identifiants resteraient strictement en ajout seul. Ne jamais modifier
`tests/known_failures.txt`, `tests/expected_results.txt`, le lanceur, la barrière, les témoins ou les seuils.
Un nom absent de la liste, un conflit non prévu ou une adaptation refusée impose arrêt et rapport.

## 6. Critères proposés avant toute mesure

Les limites suivantes sont des conditions d’acceptation à approuver. Aucun chiffre de cette section n’est
un résultat du candidat. Avant la première modification, exporter proprement le § 16 publié sous `145c2eef`,
vérifier les arbres ci-dessous, figer ses rendus, états, traces, inventaires hôte et conditions de compilation.
Mesurer sur le même Mac, avec les mêmes outils et données. Garder les références privées en lecture seule.

| Arbre du § 16 | Identifiant vérifié également sur 35789e15 |
|---|---|
| source/ | `51b3b0ef1c7dc941644695d57c31fd6a0377c073` |
| plugin/ | `7e71356ada17bbc4703234684ee377751c5c3ceb` |

### 6.1 Son et mesures des voyelles

**FO-SON.** Reprendre les [216 rendus et 188 rendus protégés de TRAJETS](TRAJETS-T3-RAPPORT.md),
y compris Ring Destroyer, TENSOR ON/OFF et les variantes PATHS. Ajouter séparément tous les presets d’usine
et les 125 triplets Off à Modal à 44,1 / 48 / 88,2 / 96 kHz, Eco, Normal et High, blocs 64 et 257, en direct
et en export. Entrées déterministes non silencieuses sur WT et FM, notes, changements de type, queues et silence.
Comparer **tous les mots stéréo, sans tolérance**, latence, événements et encodages historiques.
Vérifier aussi les quatre fichiers de sûreté et les 927 comparaisons historiques. Refaire en bougeant VOWEL et SHIFT
seuls avec les anciens types, à signal et routage égaux. Le son doit rester identique, l’état peut alors porter la version 11.
Sur copie, inverser un bit et décaler une latence, imposer deux refus localisés.

**FO-HZ.** Banc double précision et relevé en sortie du filtre avant les traitements suivants. Deux canaux,
trois emplacements, quatre fréquences hôte et trois qualités. Excitation impulsionnelle après stabilisation des
fondus, MIX 100 %, OUT 0 dB, SHIFT, KEY et SPREAD nuls. Pour chaque voyelle, mesurer la réponse des trois
bandes séparément par le banc, puis leur somme dans le module. Analyse sur au moins deux secondes et recherche
fine à 0,1 Hz ou mieux. Référence indépendante tirée du tableau du § 1, sans appeler l’interpolation du produit.

- À RES 0, 20 et 100 %, chaque bande isolée culmine à **±max(1 Hz, 0,25 % de la cible)**,
  gain de crête 0 dB à ±0,1 dB. Vérifier la largeur à −3 dB à ±3 % de la réponse théorique précompensée.
- À RES 100 %, exiger trois maxima de la somme, un dans chaque fenêtre de ±3 % des centres.
  Aux autres réglages, un recouvrement peut déplacer ou fusionner les pics. Comparer la somme complexe à celle
  de trois passe-bandes calculés indépendamment, erreur absolue ≤ 0,0001 sur 2 048 fréquences de 40 Hz à 16 kHz.
  Ne pas déclarer une voyelle reconnaissable sur ce seul résultat.
- Refaire les centres aux 7 milieux et pour SHIFT ±12, KEY 0/0,5/1 à trois hauteurs espacées d’une octave,
  Linked puis Dual Mono, SPREAD 0/0,5/1 et aux deux limites de transposition. Mêmes tolérances sur chaque bande.
  Linked sur entrée mono doit donner deux sorties identiques. En Dual Mono, vérifier le sens des écarts et l’absence
  de transfert entre canaux avec entrée unilatérale et EXCITE coupé.

**FO-GLISSE.** Balayer dans les deux sens en 7 s et 70 ms, puis sauts 0 ↔ 1 par automation, LFO et MATRIX,
à RES initial et maximal. Mesurer à chaque échantillon avant et après chaque repère, y compris à une frontière
de bloc. Sur une rampe sans autre modulation, position monotone, incrément ≤ 1/(0,005 × fréquence moteur) + 10⁻⁹,
erreur ≤ 10⁻⁶ de course sur la trajectoire théorique limitée. Exiger continuité des centres à 10⁻⁶ Hz aux raccords
par évaluation des deux segments au même point. Aucun état de bande effacé au changement de voyelle.
Sur sinus, bruit fixé et dent de scie à −18 dBFS, comparer la sortie isolée à une intégration indépendante
avec les mêmes cibles, écart maximal 10⁻⁵ en amplitude et 2 × 10⁻⁵ sur la différence entre échantillons successifs.
Une copie qui saute directement d’une voyelle à l’autre doit échouer. Écoute finale des sept transitions par le propriétaire.

**FO-STABLE.** Pendant 60 s par fréquence et qualité, trois Formant simultanés, RES maximal, notes extrêmes,
balayages rapides, changement de type, coupure par PANIC, 64 liaisons valides et excitations. Zéro NaN, infini,
instabilité entretenue ou dépassement de la borne de sortie du § 15. Après une impulsion unitaire isolée,
sans nouvelle excitation ni entrée, à fréquence fixe même au centre le plus bas et RES maximal, crête humide
inférieure à −100 dBFS sur la quatrième seconde, OUT 0 dB, ARM ON puis OFF. Vérifier séparément EXCITE Off,
Note, Manual, niveau 0 puis 1, MIX 0/50/100 %, OUT −24/0/+24, les deux POS, retour du sec et latence inchangée.

### 6.2 Registre, charge et usage

- **FO-REG.** Deux générations identiques. Contrôler les 782 anciens identifiants, noms, indices et domaines.
  Seules les listes, bornes et conversions associées aux trois TYPE s’étendent. Retirer sur copie les seuls ajouts
  et retrouver les empreintes exactes du § 16. Vérifier les 788 identifiants uniques dans le VST3, les six nouveaux
  ParamID, 257 positions par nouveau paramètre (erreur normalisée ≤ 10⁻⁶), les six choix des trois TYPE,
  les 47 paramètres TENSOR et les six automatismes supplémentaires. Aucun déplacement de numéro historique.
- **FO-ÉTAT.** Anciennes versions et portées, v11 preset et morceau, huit combinaisons de présence de Formant
  sur les trois chaînes, PATHS présent/absent, TENSOR actif/inactif, paramètres mémorisés hors type, route seule,
  retour aux défauts, réouverture et duplication de deux instances. Égalité des bits de chaque valeur restaurée,
  des liaisons et des octets réencodés à métadonnées égales. Refus de chaque cas invalide du § 3 sans mutation.
  Rejouer les tirages historiques à mêmes graines, vérifier mêmes résultats et compteurs. Tester Undo/Redo alternant
  son, trajet et TENSOR, état propre/modifié, Init, MIDI Learn et restauration de preset.
- **FO-MATRIX.** Tester les six destinations en contrôle et audio, valeurs minimale, médiane et maximale,
  signe, saturation, Source et Via, TENSOR ON/OFF, changement de type et retrait de la liaison. Vérifier le son
  et la cible calculée à 10⁻⁶ de course, base inchangée. Aucun accès hors limites, aucune nouvelle destination TENSOR.
- **FO-RT.** Au moins 22 056 blocs par version après préparation, deux instances, tailles 1/64/257/512
  et 4 097 pour 64 préparées, éditeur absent/ouvert/fermé, direct et export. Aucune allocation ou libération,
  attente, prise de verrou ou entrée-sortie sur le fil audio. Relever les limites des interceptions et prouver
  leur fonctionnement par témoins positifs sur copie. Pas de modification du produit pour mesurer.
- **FO-CPU.** [Méthode Mac](../TENSOR/T5-MESURE-CPU.md) sur processBlock complet. Comparer le § 16 au candidat
  aux réglages historiques identiques, puis le candidat avec un et trois Formant au même candidat filtres coupés.
  Distinguer coût ajouté et non-régression. Init et Cross Metal, flux vérifié sur les branches mesurées,
  48 et 96 kHz, 64 et 512 trames, repos et charge, réglage fixe puis VOWEL modulé, Linked et Dual Mono.
  Sept paires alternées, 256 blocs de chauffe, 2 048 mesurés, p95 au rang 1 946. Par cas, maxima de hausse
  médiane/p95 en points de temps de bloc **+0,5/+1 à vide et +2/+5 en charge**, y compris les trois filtres.
  Vérifier l’activité hors chronométrage. Témoin ralenti refusé, premier résultat valide définitif, seules les
  invalidités prévues permettent une reprise. Publier au rapport toutes les mesures, y compris un refus.
- **FO-UI.** Les trois chaînes et FULL CHAIN à 1 440 × 900, 1 920 × 1 200 et 2 560 × 1 600, zoom
  75/100/125/150 %, Inspector ouvert et fermé. Six choix dans l’ordre, douze réglages visibles avec Formant,
  aucune perte de focus, troncature, collision, confusion È/É ni légende FB MODE. Clics, clavier, saisie,
  course et annulation, zéro à trois anneaux et leurs prises, deux langues, état inactif, affichage des huit repères
  et sept milieux. Vérifier les non-déclenchements d’ARM et PANIC et zéro repeint supplémentaire au repos.
- **FO-MAC.** Passage officiel sur export du commit de chaque livraison, après les preuves privées. Comparer
  les 705 identifiants de [447d450e-1](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt), 686 PASS,
  aucun nouvel échec, aucune absence, aucune aggravation des 19 échecs historiques. Conserver tous les refus.
  Pour un défaut du code neuf, dans la liste autorisée seulement, consigner constat, cause, correction et
  mesure intégrale refaite. Tout autre écart impose arrêt et rapport.

## 7. Ordre proposé, durée et § 17

Les deux livraisons sont locales. F1 et F2 désignent ici les envois du lot Formant.

| Étape | Condition de fin | Estimation de travail |
|---|---|---:|
| Préparation documentaire | Arbitrage Q1, inventaire précis des incompatibilités, relecture des bulles et du dessin, accord sur les fichiers | 2 à 4 h |
| F1, banque isolée | Après feu vert, figer le § 16. Ajouter seulement Formant.h, banc de bandes et pilotes privés. Preuves des centres, glissement et stabilité sur banc. Le produit reste sans type 5. Commit, passage Mac conforme, rapport. | 4 à 6 h |
| F2, intégration complète | Après F1 conforme et décisions explicites sur les tests, registre, état, trois filtres, hôte, interface et aides ensemble. Refaire toutes les preuves sur le produit, commit, passage Mac conforme, rapport et commande d’essai du commit mesuré. | 10 à 16 h |

**Total estimé de 16 à 26 h**, hors attente de décisions, dessin de Claude, incident et écoute. Le coût réel dépend
surtout des contrôles figés à 782. Aucune moitié de registre ne doit arriver dans une version d’essai.

Dans Reason, préparer avant mise à jour des morceaux témoins avec les cinq anciens choix dans les trois emplacements.
Après F2, comparer les choix et les rendus à conditions reproductibles. Sur un morceau neuf, parcourir les huit
voyelles lentement dans les deux sens sur dent de scie, FM et bruit. Essayer SHIFT, KEY, EXCITE, un LFO sur VOWEL,
l’enregistrement et la relecture des six automatismes. Sauver, rouvrir, comparer le preset et le morceau.
Le propriétaire juge la reconnaissance des voyelles, les niveaux et les clics éventuels.

**§ 17 seulement après écoute, validation et adoption séparée.** Le § 16 reste en vigueur. Relever les arbres
source/ et plugin/ du commit mesuré, contrôler leur identité après toute publication par le propriétaire,
puis proposer l’amendement dans les deux documents du verrou et AGENTS.md avec réponses datées, passages,
écarts, coût et limites de lecture de v11. Aucun de ces trois documents ne change dans le lot de code.
Aucun autre filtre n’est engagé.

## 8. Questions à cocher

Ces choix portent sur le plan. Le code attend un feu vert distinct.

**Q1. Voulez-vous d’abord un complément écrit sur les anciens tests qui exigent 782 paramètres ?**
Exemple, conserver la vérification des 782 identifiants dans l’ordre et vérifier les six nouveaux à part.

- [ ] Oui, détailler avant de décider (Recommandé)
- [ ] Garder tous les tests intacts et suspendre l’intégration

**Q2. Quelle prononciation souhaitez-vous au repère EU ?** La table proposée reprend le son de « feu ».
Le son de « peur » demanderait une autre ligne de fréquences à documenter.

- [ ] Comme dans « feu »
- [ ] Comme dans « peur »

**Q3. Quelle course souhaitez-vous pour SHIFT ?** À +12, le premier centre de A monte de 684 à 1 368 Hz.
À +24, il atteint 2 736 Hz et laisse moins de marge au suivi de note.

- [ ] Une octave de chaque côté (Recommandé)
- [ ] Deux octaves de chaque côté

**Q4. RANDOM doit-il pouvoir choisir Formant ?** Exemple, garder le même résultat pour un ancien tirage
ou accepter de nouveaux sons lorsqu’on tire les filtres.

- [ ] Préserver les tirages existants (Recommandé)
- [ ] Inclure Formant et revoir les preuves de tirage avant le code

**Q5. Quel affichage préférez-vous entre deux voyelles ?** À mi-course entre I et U, le pourcentage
indique la progression de l’une vers l’autre. La position totale reste sous le bouton.

- [ ] I → U 50 %
- [ ] I → U sans pourcentage

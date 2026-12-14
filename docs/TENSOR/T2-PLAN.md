# TENSOR · T2 — Plan de raccordement au moteur

**14 décembre 2026 · Phase 1 · À relire par Claude, puis à soumettre au propriétaire**

## En cinq lignes

1. TENSOR suivra Reason ou son propre bouton RUN. Seuls les tests pourront le faire jouer pendant T2.
2. À attaque simultanée en mode Last, le clavier aura la priorité. La pédale de maintien prolongera uniquement les notes du clavier.
3. Le RANDOM du synthé protégera toute liaison de la MATRIX qui utilise TENSOR A, B, C ou D en Source ou en Via.
4. Presets et projets conserveront ces liaisons. Sans elles, les sauvegardes garderont leur format actuel.
5. Le son avec TENSOR vide devra rester identique au bit près. Seul ce plan est autorisé aujourd’hui.

[Décisions](#décisions-du-14-décembre-2026) · [Fichiers et verrou](#liste-limitative-pour-la-phase-2) · [Transport](#frontières-exactes) · [MATRIX](#quatre-courbes) · [Interface](#inventaire-des-adaptations-proposées) · [Tests](#tests-à-écrire-avant-la-mesure) · [Envois](#ordre-des-envois-après-relecture-et-feu-vert)

## Décisions du 14 décembre 2026

Le propriétaire a répondu aux trois questions du plan. Les réponses cochées sont reproduites mot pour mot.
Elles fixent les comportements attendus pour les tests. La phase de code reste soumise à une autorisation distincte.

**Q1. Pour le plan T2, en priorité « dernière note », quelle note doit-on entendre si le clavier et TENSOR jouent exactement en même temps ? Ce choix n’autorise pas le code.**

- [x] Celle du clavier (Recommandé)
- [ ] Celle de TENSOR

**Q2. Quelles notes la pédale de maintien doit-elle prolonger ?**

- [x] Le clavier seul, pour garder le rythme de TENSOR (Recommandé)
- [ ] Le clavier et TENSOR, avec libération des notes TENSOR à l’arrêt

**Q3. Quand TENSOR dose une autre modulation dans la case « Via », le RANDOM de SUBDESTRUCKT doit-il aussi protéger toute cette liaison ?**

- [x] Oui, protéger aussi ces liaisons (Recommandé)
- [ ] Non, protéger seulement celles qui partent de TENSOR

Q3 étend la [décision A](CADRAGE-2026-12-14.md#8-décisions-du-propriétaire-sur-les-questions-ouvertes) aux liaisons dont TENSOR dose l’intensité.
Si un LFO module la hauteur avec TENSOR A dans Via, le RANDOM préserve la liaison entière, y compris le LFO choisi, la destination et la profondeur.

## Périmètre et projet d’amendement du verrou

La réponse du 14 décembre vers 11 h 57, « Oui, plan d'abord (Recommandé) », autorise ce document seul.
Voir les [décisions](../DA-CYBERNETIC-DAY/DECISIONS.md), la [consigne T2](CONSIGNE-CODEX-T2.md) et le [rapport T1](T1-RAPPORT.md).
Le [verrou, § 8](../V1-DSP-FINAL-LOCK.md) reste en vigueur. **Aucune ligne du tableau n’est encore autorisée pour le code.**

Le plan initial (`759ed69e`) a été établi sur `3da4251b` de la branche `feature/arch-g4-full-development`.
Depuis [`b4d73b8`](https://github.com/Labtechno/SUBDESTRUCKT/commit/b4d73b8aa3be83ef252968a06aa6ab6418ee5b64), seuls des documents ont changé.
La référence du verrou reste `be4efd7e`, augmenté de la copie T1. Les 17 fichiers de
`source/tensor/` restent identiques à `54d678654c256d96c20e219af7e7997e40a35c28`. Aucun emprunt au SDK de Reason.

| Élément | Avant T2 | Après T2 proposé |
|---|---|---|
| Paramètres hôte et DSP | 735 identifiants, voix mono, latence déclarée | Même liste dans le même ordre, une voix, même latence. Aucun changement dans `source/dsp/` |
| MATRIX | 33 sources sélectionnables, 64 liaisons dont 16 au débit audio au maximum | 37 sources, mêmes limites. Les quatre nouvelles suivent Y2 GL2 |
| État | Lecture v1–v7, écriture v6 ou v7 | Lecture v1–v8, écriture v8 seulement en présence d’une référence TENSOR dans une liaison |
| TENSOR | Moteur compilé dans les tests natifs | Moteur lié au cœur, 16 mémoires de silences en production, aucun motif de démonstration livré |

Restent pour T3 les paramètres `tensor.*`, Pattern automatisable, la section de projet des mémoires et réglages, RANDOM et ALTER de TENSOR et son historique. Les noms de sources ne sont pas des paramètres.
L’onglet et sa maquette restent en T4/T5. Aucune sortie MIDI ou CV externe, transposition, publication de binaire ou installation.

### Liste limitative pour la phase 2

**14 changements dans `source/` dont deux fichiers neufs et 2 dans `plugin/`.** Le décompte est d’une ligne par fichier.
Les noms des fonctions nouvelles sont proposés. Les identifiants de preuve sont détaillés plus bas.
Ce tableau constitue le projet d’amendement sur le modèle des [amendements antérieurs](../V1-DSP-LOCK-AMENDEMENTS.md).

| N° | Fichier | Fonctions ou structures et changement | Raison | Tests |
|---|---|---|---|---|
| S01 | `source/engine/TensorBridge.h` (nouveau) | Déclarer `TensorBridge`, ses deux contextes fixes de lecture et de rendu, le reste du lot, les quatre sorties, le masque UNI/BI et l’identité de note émise | Isoler la copie T1 et préallouer par instance | T2-CLOCK-01, T2-OFF-01, T2-RT-01 |
| S02 | `source/engine/TensorBridge.cpp` (nouveau) | `prepare`, `beginBlock`, `renderBatch`, `advance`, `release`. Recaler le transport, appeler `Sequencer::render` et `applyOutputSwitches`, traduire les fronts et conserver le reliquat | Reproduire les sorties natives sur toute taille de bloc | T2-TR-01, T2-CLOCK-01, T2-NOTE-01, T2-TIE-01, T2-CV-01 |
| S03 | `source/engine/MidiEvent.h` | Ajouter en fin de `MidiEvent` l’origine clavier par défaut ou TENSOR. Étendre les fabriques de notes, garder les rangs de `eventRank` | Distinguer les relâchements sans changer les appels existants | T2-VOICE-01, MIDI-01 à MIDI-04 |
| S04 | `source/engine/Engine.h` | Compléter `TransportInfo` en fin de structure. Déclarer le pont, la pile typée, les maintiens et les helpers de sélection, de fusion et de purge. Accès ami au banc | Conserver les agrégats existants et borner la mémoire | T2-HOST-01, T2-VOICE-01, T2-RT-01 |
| S05 | `source/engine/Engine.cpp` | `prepare`, `process`, `processChunk` pour l’horloge et la fusion. `handleEvent`, `noteOn`, `noteOff`, `selectNote`, `releaseGateIfIdle`, `resetAfterRender` pour la voix. `updateSources`, `evaluateModulation`, `publishTelemetry` pour les quatre courbes | Brancher le pont avant le rendu et préserver le parcours historique à vide | T2-R1-01, T2-VOICE-01, T2-SAFE-01, T2-OFF-01, T2-MOD-01, T2-RT-01, T2-CPU-01 |
| S06 | `source/core/ModMatrix.h` | Ajouter `TensorA` à `TensorD` avant `ModSource::Count` et des prédicats communs pour reconnaître source, Via et liaison protégée | Une seule définition des quatre indices, sans renumérotation | T2-MOD-01, T2-STATE-01, T2-RND-01 |
| S07 | `source/core/ModMatrix.cpp` | Compléter `kSources`, donc `modSourceName/Label/FromName`, étage −1. Garder `modSourceBipolar` statique pour les anciennes sources et compléter la résolution avec le masque de l’instance | Noms persistants et polarité correcte par courbe | T2-MOD-01, T2-UI-01 |
| S08 | `source/engine/ModRuntime.h` | Dans `CompiledModRoute`, mémoriser les indices de courbe éventuels pour source et Via, avec sentinelle hors TENSOR | Éviter les recherches dans la boucle audio | T2-MOD-01, T2-CPU-01 |
| S09 | `source/engine/ModRuntime.cpp` | `compileModMatrix`, fonction locale `emit`. Calculer ces indices hors audio et conserver les indicateurs fixes des autres sources | Résoudre UNI/BI sans recompiler la matrice en lecture | T2-MOD-01, MOD-01 |
| S10 | `source/engine/Telemetry.h` | Ajouter à `Telemetry` un masque atomique de quatre bits pour les polarités effectives. Le tableau `sources` grandit déjà avec `kNumModSources` | Afficher la bonne étendue sans lire le moteur depuis l’éditeur | TEL-INV, T2-MOD-01, T2-UI-01 |
| S11 | `source/core/PresetOps.cpp` | `protectedMod`, `randomModLinks`, `modCandidateAllowed`, `retainUsefulLinks`, contrôle final de `randomOp`. Exclure les candidats TENSOR et préserver les liaisons entières avec TENSOR en Source ou Via, même lors d’une reconstruction | Appliquer A et Q3 avant chaque tirage et empêcher les changements indirects de statut | T2-RND-01, T2-RND-02, T2-OPS-01 |
| S12 | `source/core/RandomContext.cpp` | `Analysis`, `effectiveMod`, `computeRandomContext` et son parcours `sourceParameters`. Distinguer l’utilité d’une source de son droit à être tirée | Conserver les dépendances sonores sans rendre TENSOR éligible | T2-RND-02, ST-RND-01 à ST-RND-11 |
| S13 | `source/core/StateCodec.h` | Porter `kStateVersion` à 8 et documenter la règle de choix de version | Lire les nouvelles liaisons et refuser les formats futurs | T2-STATE-01, LOCK-ST-01 |
| S14 | `source/core/StateCodec.cpp` | `encodeState`, `decodeState`. Choisir la version minimale et contrôler les deux noms de la ligne `mod` avant validation et publication | Éviter de présenter un fichier incompatible comme v6 ou v7 | T2-STATE-01, T2-STORE-01, T2-REF-01, LOCK-ST-02, LOCK-OFF-01 |
| P01 | `plugin/PluginProcessor.h` | Déclarer dans le processeur un accès ami réservé au banc, sans champ persistant ni commande publique | Préparer des motifs d’essai hors audio dans le vrai processeur | T2-HOST-01, T2-STORE-01 |
| P02 | `plugin/PluginProcessor.cpp` | Dans `SubdestrucktProcessor::processBlock`, compléter la lecture de `PositionInfo` et renseigner les présences. Garder le décodage MIDI, l’appel unique au moteur et la latence | Remonter le transport disponible sans déduire un arrêt d’une donnée absente | T2-HOST-01, T2-R1-01, G-18w, TA-R13w |

Les définitions des accès amis et les motifs résident dans les tests uniquement. Les préparations existantes
`prepareToPlay` et `reprepareLocked` aboutissent déjà à `Engine::prepare`. Aucune deuxième horloge dans le plugin.
Après autorisation, un rapport distinct `docs/TENSOR/T2-RAPPORT.md` rapprochera chaque ligne de la décision datée et citée, du commit réel, du diff et des résultats. Toute extension du tableau revient en relecture avant modification.

## Horloge et transport · R7

### Ce qu’on sait de Reason

Le [contrat d’autonomie, R-26 et R-28](../V1-AUTONOMY-CONTRACT.md) documente les essais de lecture et d’export dans Reason 14.1d100. Il ne contient pas de relevé par bloc des six champs musicaux de T2.
Le [manuel de Reason 14](https://docs.reasonstudios.com/reason14/working-with-vst-plugins) confirme l’accueil des VST3.
Le [contrat VST3 de Steinberg](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/structSteinberg_1_1Vst_1_1ProcessContext.html) rend plusieurs champs facultatifs et permet un bloc qui chevauche une boucle.
Dans JUCE 9.0.6, `juce_audio_plugin_client_VST3.cpp`, `getProcessContextRequirements` les demande et `getPosition` les expose selon les indicateurs de validité.
**La présence effective du PPQ, du tempo, de la mesure, de la signature et du cycle dans chaque situation reste à relever dans Reason.**

| Information à l’entrée du bloc | Emploi par TENSOR et repli |
|---|---|
| Playhead, position JUCE, secondes, lecture, enregistrement | Garder le garde-fou ARCH-G4.3. Sans playhead, sans position ou avec secondes non finies, transmettre Inconnu à `AutonomyGate`. Aucune fausse transition, levée de panique ou permission. Si la lecture était établie, continuer l’horloge estimée. Sans état antérieur, aucune attaque hôte. Un RUN local déjà engagé garde son rythme. |
| Tempo et position en noires | Lire `getBpm` et `getPpqPosition` avec deux présences distinctes. Zéro PPQ est valable. Tempo absent, non fini ou non positif → dernier valide, sinon 120. PPQ absent → intégrer depuis le dernier repère, sinon partir de zéro au premier Play connu. Utiliser les échantillons projet si disponibles pour détecter les ruptures, sans prétendre reconstruire une carte de tempo. Le PPQ reçu reprend autorité dès son retour. |
| Mesure et signature | `getPpqPositionOfLastBarStart` et `getTimeSignature`. Sans signature valide, conserver la précédente, sinon 4/4. Sans début de mesure cohérent, prolonger le dernier début fiable par multiples de 4 × numérateur / dénominateur en noires, à défaut depuis zéro, avec arrondi inférieur aussi en prélecture négative. Recaler au prochain repère fiable. |
| Boucle | `getIsLooping` et `getLoopPoints` sont distincts. Replier la position dans l’intervalle gauche incluse, droite exclue seulement si cycle actif, bornes finies, ordonnées et franchissement réel. Ne pas replier une prélecture extérieure. Sans bornes, attendre le saut PPQ et le traiter comme un déplacement. Aucune invention de boucle. |
| Export | `isNonRealtime` indépendant des autres champs. Un export sans transport ne crée aucune permission. Appliquer le contrat R-28, y compris si l’hôte ne signale jamais son mode d’export. |

Le pont utilise ses propres valeurs de repli. Les entrées historiques de tempo, position, LFO et enveloppes des projets existants restent identiques. Contrôler les bornes avant tout calcul. Rejeter les valeurs qui donnent un pas nul, un dépassement ou un nombre de pas non borné par lot. Inclure les extrêmes du [transport de Reason](https://docs.reasonstudios.com/reason14/sequencer-functions) aux essais, de 1 à 999,999 BPM.
Chaque position musicale, y compris début de mesure et bornes, passe de noires à **15 360 unités par noire** pour `tensor::Transport`.
Utiliser `hostPattern` vrai et l’ancre fixe zéro du morceau, mémoire A1 en production. Le moteur calcule la phase en partant du milieu du morceau. Aucun faux clip, décalage, ordre de Combinator ou réglage Pattern. Le bouton RUN et les demandes Reset et Resync sont simulés par le banc uniquement.

### Frontières exactes

- Travailler à la fréquence **hôte**, avant suréchantillonnage. À l’origine de lecture et à chaque frontière de 64 échantillons, appeler une seule fois le moteur natif. Conserver ses sorties jusqu’à la frontière suivante. Un bloc vide ne consomme rien.
- Garder un compteur entier du nombre d’échantillons restant à consommer. Après 17 puis 48 échantillons, les seuls appels sont aux positions absolues 0 et 64, le second à l’offset 47 du deuxième bloc. Il reste 63 échantillons. Ne jamais arrondir en fin de bloc.
- Ancrer les calculs au début du bloc hôte. Dans un bloc découpé par `process`, compter chaque déplacement une seule fois. À tempo constant, avancer de BPM / (60 × fréquence hôte) noire par échantillon. Au changement de tempo, repartir du repère daté à cette frontière hôte. Maintenir le reliquat. Appliquer les changements musicaux au prochain lot.
- L’écart admis face à la **sortie native** est de **0 échantillon**. Sur une grille continue, la quantification ordinaire vaut de 0 à 63 échantillons, soit au plus 1,313 ms à 48 kHz. Les durées minimales de Gate, les pas que la référence écarte et les sauts d’hôte sont jugés sur la trace native. Aucune attente supplémentaire d’un bloc. Le MIDI clavier garde son offset exact.
- Play initial, arrêt explicite, Reset et déplacement discontinu hors boucle interrompent le reliquat à l’offset annoncé. Relâcher d’abord la note TENSOR en cours, traiter ce point une fois et repartir sur une grille de 64. Faire passer les déplacements par le placement natif, sans jouer les pas sautés. Lors d’une boucle reconnue, conserver la grille et présenter le retour au séquenceur pour préserver un Tie continu. Un événement absent des données hôte ne peut être antidaté.
- Une préparation hors audio à une nouvelle fréquence libère les notes de l’ancienne exécution, vide le reste, remet les deux horloges au départ et applique la nouvelle fréquence au séquenceur. Garder les données de motif indépendantes de la fréquence. Aucun lot moitié à une fréquence, moitié à l’autre. Les tailles de blocs variables seules n’entraînent aucune préparation.
- `AutonomyGate::beginBlock` reste appelé une seule fois par bloc hôte. Le pont respecte la suspension, le verrou Panic et l’autorisation temporaire de rendu, sans s’accorder de droit. Un arrêt hôte réel termine aussi RUN local, conformément au chemin natif. À l’arrêt connu, une nouvelle demande RUN démarre localement. Pas de départ local implicite.
- À l’entrée en rendu, isoler la séquence de rendu, son compteur, ses tirages et sa note de la lecture en direct. Préparer les deux contextes hors audio. En cas de fin ou d’annulation, retirer toute note du rendu avant le premier échantillon temps réel, restaurer le contexte direct et le recaler sans transférer ses droits. Ne jamais relâcher une touche clavier par un simple arrêt TENSOR. Le nettoyage global de sécurité de R-28 reste prioritaire.

## Clavier et TENSOR · R6

La version actuelle est **monophonique**. Le « vol » est un changement de la note sélectionnée parmi les notes tenues.
Il n’y a ni deuxième synthé ni suppression de la touche perdante.

| Cas | Règle proposée |
|---|---|
| Hauteur, niveau, durée | Lire les sorties du moteur, après probabilité et mutation. Sur front montant de Gate, arrondir Pitch × 127 à l’entier le plus proche dans 0–127 et Gate × 127 dans 1–127. Sur front descendant, relâcher la note réellement engagée. Gate nul, Rest et refus ne créent aucune attaque. La distance entre fronts donne la durée de Gate Length, même avec Swing et changement de tempo. |
| Tie | Tant que Gate reste haut, une hauteur identique continue sans attaque. Pour une nouvelle hauteur, engager la suivante **avant** de retirer l’ancienne, au même offset, sans fermeture intermédiaire. Garder le niveau effectivement émis. Le couple est traité d’un seul tenant, hors tri ordinaire des relâchements. En Mono, relance selon la note sélectionnée. En Legato, Gate reste ouvert. Garder les déclencheurs d’enveloppe Voice, Note et Gate. |
| Pile | Identifier chaque entrée par origine et hauteur. Capacité fixe de 128 hauteurs clavier et deux emplacements TENSOR, note et chevauchement. Un doublon de même origine reprend la règle actuelle. Un relâchement absent est sans effet. Mémoriser la vélocité pour un retour entre origines, sans réécrire la règle historique entre deux touches du clavier. |
| Priorité | `voice.priority` Last choisit la dernière attaque, Low la plus basse, High la plus haute. À hauteur égale, garder les deux propriétaires. Si l’un se retire, l’autre reste tenu. Retour à la note admissible sans relance supplémentaire. Le clavier ne transpose pas TENSOR. Le pitch bend garde son rôle global sur la voix. |
| Même échantillon (Q1) | Sécurité et transport, expression, relâchements, attaques. À offset égal, traiter l’attaque TENSOR avant les attaques clavier, dans leur ordre stable. Ainsi Last sélectionne la dernière touche du clavier. À un échantillon d’écart, l’ordre chronologique reprend. Low et High continuent à choisir selon la hauteur. |
| Pédale et Drone (Q2) | CC64 ne retient que les notes du clavier. Même pédale enfoncée, le front descendant du Gate de TENSOR libère sa note à l’offset prévu. Une touche de même hauteur reste tenue par la pédale. Le Drone autorisé garde sa fonction de maintien du Gate après la dernière note. Un arrêt TENSOR ne désarme pas le Drone. |
| All Notes Off (CC123) | Vider les deux origines et leurs tenues. Conserver la règle du Drone et la lecture. Bloquer la réémission du Gate déjà haut jusqu’à une nouvelle attaque nette. |
| All Sound Off (CC120) et Panic | Même chemin de sécurité prioritaire. Purger les deux origines et les relances en attente, couper RUN, neutraliser les sorties du pont, conserver rampe, purge des historiques, désarmement du Drone et verrou existants. Aucune réattaque TENSOR au même offset ou sous verrou. Un transport inconnu, une boucle ou un arrêt hors ligne ne lèvent pas ce verrou. |

Le flux TENSOR est fusionné à la volée dans la boucle des segments de `processChunk`. Il ne prend aucune place dans les 1 024 événements MIDI du clavier. À chaque frontière, le pont produit au maximum un couple de notes liées.
Ne pas segmenter le rendu à vide pour une horloge silencieuse. `renderSegment` applique notamment le gain de sortie par segment, et un découpage gratuit pourrait changer le son. Une voie de passage directe conserve les frontières d’origine quand TENSOR est au repos par défaut sans liaison. Tester aussi le passage forcé dans le pont avec des mémoires vides.

## MATRIX, RANDOM et sauvegarde

### Quatre courbes

| Nom stocké | Libellé | Indice après les 33 sources existantes |
|---|---|---|
| `tensor.a` | TENSOR A | 34 |
| `tensor.b` | TENSOR B | 35 |
| `tensor.c` | TENSOR C | 36 |
| `tensor.d` | TENSOR D | 37 |

L’indice 0 reste None. Utiliser les valeurs de `Output::curves` déjà calculées, avec Drift et Level, telles quelles pendant le lot.
Chaque courbe est UNI de 0 à 1 ou BI de −1 à 1. Le moteur fige la polarité au début de son segment de courbe.
Le pont mémorise donc le bit de configuration à la nouvelle visite observée pour **cette** courbe (`curveObservation`, compteur d’événements), sans le deviner au signe de la valeur. Tester les segments décalés par Swing et le premier segment après déplacement. En production T2, les quatre réglages restent UNI par défaut.

Le calcul et l’affichage lisent le même mode effectif, propre à l’instance. Les anciennes sources gardent leur constante de compilation.
Pour TENSOR, appliquer l’inversion UNI par complément et BI par changement de signe, puis la courbe, le décalage et la profondeur habituels.
Une source Via BI est convertie en 0–1 une seule fois. La polarité naturelle de la courbe et le réglage de la liaison restent distincts.
Le changement de mode ne réécrit ni la liaison ni le preset. Conserver l’interpolation Control, le traitement Audio et le lissage existants.

À l’arrêt, le Gate tombe et les courbes conservent leur dernière valeur comme dans `Sequencer::restart`, zéro avant la première visite.
Reset conserve la dernière valeur jusqu’à la prochaine visite. OUTPUT OFF impose exactement zéro en sortie après le calcul, sans arrêter la courbe, Drift ou les tirages. Zéro est la valeur brute de la source. Une inversion UNI peut donc donner 1 et une Via BI à zéro vaut 0,5 avant dosage. Désactiver la liaison reste la façon d’en supprimer l’effet.

### Décisions A et Q3 dès le premier envoi qui expose les sources

1. **Protéger la liaison entière.** Randomize, Mutate, Evolve et le Random contextuel préservent toute liaison dont la Source ou la Via est TENSOR A à D. Cette protection vaut aussi si la liaison est OFF, inactive, de profondeur nulle, sans verrou manuel ou avec une part Via de 0 %. Le verrou manuel reste tel quel. Aucun tirage ne crée une liaison avec TENSOR en Source ou en Via.
2. **Filtrer avant de tirer.** Dans `randomModLinks`, ignorer les routes protégées dans la sonde de profondeur, Depths et Rewire. Écarter les quatre sources de la liste des couples avant mélange pour préserver l’ordre et la consommation de hasard antérieurs. Dans Generate, garder les routes protégées, leurs identifiants et leur ordre relatif, même au-delà de la quantité demandée. Ne jamais recycler leur identifiant. Les nouvelles routes ordinaires utilisent `nextId`.
3. **Protéger les effets indirects.** Recalculer les statuts avant et après toute proposition, y compris l’effacement préalable de Generate. Une suppression en amont peut faire passer une liaison Audio hors budget à active. Refuser ce changement de statut, conserver le réseau de modulation antérieur si aucune proposition valable ne subsiste. Contrôler aussi les restaurations de `retainUsefulLinks` et l’ensemble protégé avant publication de `randomOp`. Ne pas comparer le remplissage mémoire des structures C++.
4. **Distinguer topologie et MATRIX.** `randomTopologyLinks` travaille sur `state.routes` (FM et CROSS), pas sur `state.mod.routes`. Vérifier ses appels à `randomConnectionRelevant`, les profondeurs de slots et la passe contextuelle commune. Aucun filtre d’indice TENSOR dans les tables de nœuds audio. Une destination sonore modulée reste éligible selon les règles normales du synthé.
5. **Conserver les dépendances.** Dans `RandomContext.cpp`, traiter A–D comme sources externes possibles même si la lecture est arrêtée. Propager leur utilité via `effectiveMod`, les macros, Via et `result.sources`. `possible` est indexé par source, `used` par paramètre. Aucune case TENSOR dans les 735 paramètres. Séparer le droit d’édition du calcul des routes utiles, y compris pour Variation et ResetInactive.
6. **Contrôler les autres entrées.** `Evolver::start/step/reset/commit` travaille sur les paramètres et les profondeurs de topologie éligibles. Vérifier également `randomize`, `mutate`, `evolveStart/Stop/Reset/Commit`, `transact` et le retour d’état du processeur. Aucun ajout de TENSOR aux familles, au générateur ou à la graine du synthé. Ces chemins restent inchangés si les invariants sont tenus.

### Liaisons sauvegardées dans les deux portées

| Contenu du preset ou du projet | Version écrite |
|---|---|
| Aucune référence TENSOR, toutes les routes de topologie actives | 6 |
| Aucune référence TENSOR, au moins une route de topologie OFF | 7 |
| Au moins une source **ou Via** TENSOR, quels que soient son état, sa part et les routes OFF | 8 |

Une simple liaison de modulation désactivée sans TENSOR ne déclenche pas la v7. Une référence TENSOR en Via suffit à déclencher la v8.
Utiliser les champs source et Via existants de `mod`, l’ordre des lignes, les identifiants, `modnext`, les flottants hexadécimaux et les points Custom. Ne pas sérialiser le masque, les motifs, le transport ni RUN.
Après retrait de la dernière référence, réécrire v6 ou v7. Refuser sans modification de l’état courant une référence TENSOR dans un fichier étiqueté v1–v7, un nom inconnu ou une version future.
La lecture d’un preset remplace la MATRIX du son, y compris ses liaisons TENSOR. La séquence du morceau n’en fait pas partie.
Le seuil de migration de `applyState` reste « antérieur à 6 ».

## Conséquences visibles et contrôles d’interface

Le seul ajout visible de T2 concerne ces quatre sources. Aucun nouvel onglet, bouton, geste ou changement de disposition.

- Dans `ui/MatrixPage.cpp`, compléter la liste fermée de `cellMenu` / `sourcesMenu` après Y2 pour Source et Via, y compris l’ajout. Vérifier cartes, table, éditeur avancé, recherche et libellés de liens. Les identifiants de menu ne se chevauchent pas.
- Dans `ui/r2/R2Network.h` et `.cpp`, porter `kSourceFamilies` de 7 à 8 et compléter `sourceFamily` et `sourceFamilyName`. Sans cette entrée, les quatre nœuds seraient classés Y2. Garder les vues détaillée et compacte, l’activité, la sélection et leur ordre.
- Dans `ui/Components.h/.cpp`, `ui/MainEditor.cpp` et `ui/MatrixPage.cpp`, transmettre le masque de l’instance aux seuls calculs TENSOR de `modCourse`, `modSpan` et `modWithSpan`. Actualiser les anneaux seulement au changement effectif. Utiliser la couleur de modulation existante. Les listes de l’Inspector et « Modulate by » parcourent déjà les sources. Aucune poignée supplémentaire ni réactivation de l’ancien outil d’ENGINEERING.
- Recenser chaque lecture effective du masque dans [B2-06-TELEMETRY-INVENTORY.csv](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv). Garder les noms anglais de `kSources` dans les menus, sans afficher les identifiants internes. Les libellés dynamiques ne créent aucune option de paramètre dans la nomenclature R1.
- La bulle `ui.mx.source` énumère actuellement les familles jusqu’à Y2. Proposition pour validation du texte avant intégration, en conservant les deux langues d’aide. En anglais, “Modulation sources include MIDI, envelopes, LFOs, random signals, chaos, macros, followers, Y2 envelopes and TENSOR A to D.” En français, « Les sources de modulation comprennent le MIDI, les enveloppes, les LFO, les signaux aléatoires, le chaos, les macros, les suiveurs, les enveloppes Y2 et TENSOR A à D. » Conserver les explications génériques de `ui.mx.via`, `ui.mx.add` et `ui.insp.source`. Vérifier les quatre choix sur ces chemins.
- Après accord sur le texte, limiter la mise à jour à cette entrée de `tools/r2p_gen_texts.py`, [R2P-TEXTES.csv](../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv) et `ui/r2/HelpTexts.inc`. Générer en copie de travail et comparer ligne à ligne. La divergence antérieure sur `ui.bar.presets` interdit de remplacer aveuglément tout le fichier. Ne lui attribuer aucune nouvelle validation.

### Inventaire des adaptations proposées

**16 contrôles existants concernés, plus un nouveau contrôle d’interface indépendant.** Conserver les jeux actuels, même si le nombre de sources change les tirages par modulo. Ajouter les cas TENSOR séparément. Chaque adaptation et sa raison seront déclarées dans [REMISE-EN-ORDRE-CI.md](../REMISE-EN-ORDRE-CI.md) dans l’envoi correspondant, sans retrait ni modification de seuil.

| N° | Résultat existant | Fichier sous `tests/wrapper/` | Complément ou mise à jour de la donnée contrôlée |
|---|---|---|---|
| 1 | MX-TAB-01 | R2OTests.cpp | Vérifier les quatre libellés dans Source et Via, ordre et contenu, en plus des séries 0, 1, 32 et 64 |
| 2 | MX-EDIT-01 | R2OTests.cpp | Ajouter, changer et retirer A–D par les deux menus, vérifier le retour exact par Undo de liaison |
| 3 | MX-SYNC-01 | R2OTests.cpp | Ajouter les quatre nœuds et la famille compacte, sélection dans les deux sens et rangée visible |
| 4 | MX-NAV-01 | R2OTests.cpp | Rejouer les destinations visibles et absentes avec une source TENSOR, même repérage aux deux tailles |
| 5 | MX-LAY-01 | R2OTests.cpp | Conserver les textes les plus longs et les 24 cas, ajouter la huitième famille et TENSOR D en Via, aucun texte coupé |
| 6 | MX-COST-01 | R2OTests.cpp | Reprendre les charges 1 et 64 et les deux échelles, plus les quatre sources au repos. Garder l’exigence de zéro invalidation au repos |
| 7 | MX-NET-01 | R2OTests.cpp | Conserver les 128 contrôles et ajouter A–D dans les deux vues, libellés entiers, sans recouvrement |
| 8 | MO-MENU-01 | R2OTests.cpp | Compter 37 sources uniques dans Modulate by, vérifier chaque libellé et l’absence de nom interne |
| 9 | MO-POL-01 | R2OTests.cpp | Ajouter UNI/BI de deux instances, inversion, mode coché, étendue dessinée et valeur effective |
| 10 | MO-DUP-01 | R2OTests.cpp | Rechoisir une paire TENSOR et destination déjà reliée, retrouver son identifiant sans doublon |
| 11 | MO-DUP-02 | R2OTests.cpp | Essayer un doublon en modifiant la source ou la destination d’une autre ligne, conserver la protection |
| 12 | MO3-MSG-01 | R2OTests.cpp | Étendre au chargement v8 preset et projet, sans fausse migration ni message après une simple édition |
| 13 | RP-TXT-01 | R2PTests.cpp | Comparer les quatre textes de la ligne approuvée au CSV et sonder les cellules en français et anglais. Aucun nouvel écart ni trou |
| 14 | RP-FIT-01 | R2PTests.cpp | Inclure la nouvelle phrase dans les deux langues, aucune coupure, largeur maximale 360 px |
| 15 | INS-INV | R2ETests.cpp | Compléter le relevé de l’Inspector avec les quatre entrées de source et vérifier leur accessibilité dans le nouveau contrôle |
| 16 | TEL-INV | B206Tests.cpp | Actualiser le CSV des lectures, conserver le contrôle automatique dans les deux sens et zéro orphelin |

**Surveillance sans adaptation** dans la suite complète. LBL-TABLE garde les 2 957 occurrences et 537 options. UI04-INV garde les 735 identifiants. Vérifier aussi ENG-INV, RG-INV, B204-APPLY, M1-APPLY, MICRO-COLON, ENG-TEXT, RI-TIP-01 à 03, RP-LANG-01, RP-GEST-01, RP-OFF-01, UI04-CLIP, MO-RING-01/02, MO-COL-01, MO-LIM-01 et le banc Random Tools. Aucun test retiré de l’ancien outil MODULATION ne sera réintroduit.
Les échecs déjà présents dans MX-SYNC-01, MX-LAY-01, MX-COST-01 et RP-TXT-01 resteront visibles. Comparer les sous-cas historiques et leurs diagnostics à la référence. Un nouveau défaut est bloquant même si le nom du test était déjà rouge.

## Tests à écrire avant la mesure

Les critères ci-dessous sont proposés avant tout code de T2. Ils ne constituent pas des résultats.
Les **21 résultats** en première colonne (13 core, 4 wrapper et 4 comparaisons t2) iront dans `tests/expected_results.txt` sous la portée indiquée, une seule fois chacun, dans le même envoi que le test.
Les [réponses du propriétaire](#décisions-du-14-décembre-2026) fixent les critères de priorité (Q1), de maintien (Q2) et de protection des liaisons (Q3).

### R1 · Comparaison indépendante

Compiler en Release arm64 dans le même job macOS deux arbres séparés, même JUCE 9.0.6, compilateur, SDK, options des fichiers historiques et pilote de rendu. Extraire par SHA complet `b4d73b8aa3be83ef252968a06aa6ab6418ee5b64` et le candidat.
Compiler le pilote contre les en-têtes et objets de chaque arbre, sans réutiliser le cœur candidat côté référence. Aucun changement dans les sources de référence. Fixer la graine du son à la valeur de chaque preset de référence, désactiver tout profil MIDI utilisateur, préparer une instance neuve par cas, sans éditeur. Utiliser les états d’usine produits par la référence, avec les mêmes octets en entrée des deux côtés.

**Les sept presets** sont Init (0.1.0-b5), Cross Metal, FM Bell Bank, Doom Fold Comb, Glitch Lab, Spectral Formants et Ring Destroyer.
Chacun passe les quatre scénarios et les trois configurations. Les 16 mémoires restent à leur valeur T1, sans liaison TENSOR, sans RUN local.

| Scénario de 2 secondes | Événements convenus, temps en échantillons hôte depuis le début |
|---|---|
| A · Repos | Aucun MIDI. Transport inconnu pendant une seconde puis arrêt réel |
| B · Clavier en lecture | 120 BPM, 4/4 depuis zéro. Note 60 (vélocité 100) à 17, note 67 (vélocité 90) à 4 095, fin 67 à 8 192, fin 60 à 12 289. CC64 à 127 à 9 000 puis 0 à 16 383. Bend +4 096 à 5 000 et retour à 0 à 7 000 |
| C · Transport et sécurité | Même clavier en Legato/High. Départ à 8 noires, 120 BPM puis 90 à une demi-seconde, boucle de 8 à 9,75 noires avec retour à une seconde, CC123 à 1,25 s et CC120 à 1,5 s. Arrêter au dernier quart de seconde |
| D · Export | Rejouer B en rendu hors temps réel, sans lecture préalable, puis revenir au temps réel arrêté pendant le dernier quart de seconde. Comparer aussi la reprise après une annulation dans T2-OFF-01 |

Configurations fixes, dans cet ordre. 44,1 kHz Normal par blocs de 512, 48 kHz Normal par répétition de 17, 48, 63, 1, 64, 65, 127, 257, puis 96 kHz High par blocs de 256. Couper un bloc aux changements de transport et à la fin exacte. Les événements MIDI restent décalés dans les blocs. Comparer à découpage identique sur chaque paire.

| Portée et résultat | Acceptation |
|---|---|
| `t2 T2-R1-01` | **84 paires** de rendus stéréo via le processeur, puis répétition côté candidat en imposant le passage à vide dans le pont. Longueur, latence, deux canaux float32 identiques bit par bit, sans tolérance, décalage, normalisation ou coupe des queues enregistrées. Toutes les valeurs finies. Exiger un signal non nul pour le témoin Init joué. Archiver les empreintes, le premier index et les bits en cas d’écart. Une différence volontaire d’un bit sur copie doit être détectée. |
| `t2 T2-REF-01` | En plus de R1, charger avec le lecteur de référence les sorties v6/v7 du candidat, puis faire l’inverse. À champ writer fixé, mêmes octets sans TENSOR. Le lecteur de référence doit refuser v8 proprement. Comparer aussi les tirages de liaisons historiques et les compteurs sans TENSOR. |
| `t2 T2-FP-01` | Vérifier les commandes de compilation du cœur et la trace de `test_beta05` contre l’objet de production, en plus de la suite native. Les 17 empreintes et 36 résultats T1 doivent passer. Aucun indicateur de calcul TENSOR ajouté aux anciennes unités. |

### Motifs fixes et lecture

Les motifs sont des données de banc dans `tests/support/`. Fixer la graine TENSOR à `0x12345678`, mode Locked, division 1/16, 120 BPM et Swing nul par défaut. Comparer sur une chronologie absolue à un séquenceur natif indépendant alimenté en lots réguliers de 64, avec transport de référence calculé depuis le scénario, sans réutiliser le pont. Conserver les traces de lot, pas, hauteur, Gate, vélocité, quatre valeurs, événements et pile. Ajouter un témoin calculable à la main.

- **Vide** reprend exactement les 16 mémoires par défaut.
- **Portes**, quatre pas. Do 60, niveau 1, longueur 1 %. Silence. Sol 67, niveau 64, longueur 50 %. Do 72, niveau 127, longueur 99 %. Dupliquer avec probabilités 0, 50 et 100 % et une seconde passe à graine identique.
- **Liaisons**, quatre pas. 60 lié à 64, 64 lié à 64, puis fin de Gate à 50 % et silence. Refaire en descendant, avec Tie vers un silence, puis sur la jonction dernier/premier pas.
- **Courbes**, quatre pas sans note. Valeurs brutes 0, 16 384, 49 151, 65 535, rotation d’un pas par courbe A à D. A/C en marches, B/D linéaires, A/B UNI, C/D BI. Refaire avec modes inversés, Level 0/50/100, Drift et coupure indépendante des sorties.
- **Charge**, 64 pas actifs alternant les notes 48 et 72, chaque quatrième pas lié, quatre courbes, Mutation et Drift actifs. Utiliser aussi une mémoire d’un seul pas et les deux politiques Legacy et Logical V1.

| Portée et résultat | Critère bloquant |
|---|---|
| `core T2-CLOCK-01` | Même trace absolue que par lots de 64 à 44,1, 48 et 96 kHz. Blocs 0, 1, 17, 63, 64, 65, 127, 128, 257, 512 et 2 049 pour un maximum préparé de 256, puis tailles mélangées. Aucun lot en double, manquant ou décalé sur 1 024 lots. Après 44,1 → 96 → 48 kHz, aucun reste ni note de l’ancienne préparation. |
| `core T2-TR-01` | Onze divisions, Swing 0 et 100 % avec groupes décalés, 60/120/180 BPM, 4/4, 3/4, 7/8, prélecture négative, départ en milieu de pas, sauts avant/arrière, boucle dans le bloc et à la frontière, Resync Beat/Bar et RUN local. Même pas, mêmes événements et tirages que la référence à chaque frontière. Tester chaque champ manquant séparément puis ensemble, et le retour des données. Aucun faux arrêt ni départ sur Inconnu. |
| `wrapper T2-HOST-01` | Faux playhead JUCE, y compris absence, temps non fini, PPQ zéro, tempo invalide, mesure absente et boucle inversée. Comparer les présences et les valeurs reçues par le moteur, les offsets et l’autorisation. Le clavier conserve les siens. Aucun message TENSOR vers l’hôte. Vérifier aussi les motifs vides du processeur de production. |
| `core T2-OFF-01` | Deux exports depuis le même état donnent les mêmes traces. Tester export, fin, annulation et retour direct en lecture, autorisation normale présente ou absente, Panic et transport inconnu. Zéro note de rendu résiduelle, aucun droit permanent acquis par export, aucun changement des données directes. TA et TA-R restent exigés. |
| `core T2-NOTE-01` | Hauteurs MIDI 0, 60, 127 et niveaux 1, 64, 127 exacts, durées natives aux trois longueurs, zéro événement fantôme lors des silences ou refus. Témoin à 48 kHz, 120 BPM, pas de 6 000 échantillons, premier départ à 0 et départ du troisième pas à 12 032 sans Swing. |
| `core T2-TIE-01` | Pas de Gate fermé entre deux hauteurs liées. Ordre nouvelle attaque puis ancien relâchement à l’offset natif. Aucun redéclenchement à hauteur identique, fin exacte sur Rest, Reset, arrêt et rupture de phrase. Vérifier attaques d’enveloppe selon mode et priorité. |
| `core T2-VOICE-01` | Tester les six combinaisons Mono/Legato × Last/Low/High, la même note dans les deux ordres d’attaque et de retrait, les intervalles et la pile de 128 touches. Pour Q1, faire attaquer le clavier sur 60 et TENSOR sur 67 au même échantillon. Exiger 60 en Last, 60 en Low et 67 en High. Inverser les hauteurs pour exclure une fausse priorité Low. Décaler chaque origine d’un échantillon à tour de rôle et exiger la dernière attaque en Last. Comparer note, vélocité, Gate et relances après chaque opération. Aucune note pendante après le dernier retrait hors maintien. |
| `core T2-SAFE-01` | Pour Q2, jouer la même hauteur aux deux origines avec CC64 à 63 puis à 64. À 64, seul le clavier reste tenu après les deux relâchements. À 63, aucune note retenue par la pédale. Le retrait TENSOR reste au même échantillon dans les deux cas. Tester le relâchement de la pédale pendant une note TENSOR, Drone actif ou suspendu, arrêt, Reset, CC123, CC120 et bouton Panic au même instant qu’une attaque et en milieu de lot. Aucun retrait injustifié de touche, aucune réattaque interdite, aucune note coincée. Saturer les 1 024 événements clavier acceptés sans perte de relâchement ni rejet supplémentaire. |

**Recette Reason à mener séparément sur le Mac autorisé.** Relever version, format VST3, fréquence, taille et mode. Avec une sonde de test hors produit à tampon préalloué, relever les valeurs et présences à l’arrêt, au départ décalé, à 120 puis 90 BPM, en 4/4 puis 7/8, sur deux tours de boucle, après déplacement et lors d’un export puis de son annulation. Lire les traces hors audio et confronter chaque frontière au scénario. Consigner ce qui manque et le repli réellement observé. Une sonde simulée en CI ne clôt pas la partie physique de R7. Aucun essai Reason engagé par ce plan.

### Modulation, décisions A et Q3, compatibilité

| Portée et résultat | Critère bloquant |
|---|---|
| `core T2-CV-01` | Pour A–D, sorties brutes identiques au séquenceur natif à chaque lot, y compris valeurs négatives, arrêt, Reset, redémarrage, Drift, Swing et modes croisés. À OUTPUT OFF, zéro exact pour la seule courbe coupée. En revenant sur ON, même valeur, mêmes tirages et mêmes autres sorties que le témoin resté actif. |
| `core T2-MOD-01` | Vérifier les 33 anciens couples indice/nom et les quatre ajouts aller-retour, source et Via, simultanément dans deux instances de polarités opposées. Sur destination linéaire non saturée, écart absolu maximal de 10⁻⁶ au calcul indépendant à chaque point testé, avec inversion, Centered/Free, offset, parts 0/25/100 %, contrôle et audio, lissage et changement de matrice. Zéro fuite d’une instance à l’autre. Limites 64/16 et refus de cycle inchangés. |
| `core T2-RND-01` | Tester A–D en Source seule, en Via seule et dans les deux champs. Pour chaque opération, comparer les lignes `mod` protégées octet pour octet, ordre relatif, identifiants, statuts et nombre avant/après. Aucune apparition d’une référence TENSOR nouvelle. Exercices sur matrice vide, mixte, protégée seule et pleine, dont 17 routes Audio, une route ordinaire avant la 17e et une TENSOR hors budget. IncludeLinks désactivé puis activé, Depths, Rewire, Generate, quantités 1 et 16. |
| `core T2-RND-02` | Vérifier le contexte sur profondeur zéro, désactivation, inversion, Via, macro en cascade, destination FM/CROSS, contrôles inactifs et protection de DELAY. Ni la sonde ni le nettoyage final ne changent une route protégée. Témoin positif, des routes ordinaires éligibles changent effectivement. Aucune consommation de hasard supplémentaire à matrice historique identique. |
| `wrapper T2-OPS-01` | Vérifier la même invariance par les commandes du processeur, y compris Evolve Anchored et Drift, aperçu, arrêt, reprise, Reset, Commit, Undo/Redo de l’opération sonore. Avec un LFO en Source et TENSOR uniquement en Via, exiger que la liaison entière reste identique pour chacune des quatre courbes, aux parts 0, 25 et 100 %, même sans verrou manuel (Q3). |
| `core T2-STATE-01` | Relire les jeux v1–v7. Pour Daw et Preset, vérifier les trois lignes du tableau des versions, les quatre courbes comme source et Via, même Via à 0 %, activation, verrou, Custom, OFF de topologie et retour v8 → v7 → v6. Après lecture et réécriture, état égal, lignes et bits identiques à writer constant. Rejet atomique des noms inconnus, versions maquillées, doublons d’identifiant et v9. |
| `wrapper T2-STORE-01` | Sauvegarder et rouvrir dans une autre instance par `getStateInformation/setStateInformation` et par fichier `.sdpreset` avec la bibliothèque. Vérifier les liaisons et leur ordre, l’absence de données de séquence et la conservation des champs propres au projet selon la portée. Le chargement v8 ne signale pas de migration. |
| `wrapper T2-UI-01` | Résultat indépendant des anciens échecs. Exiger quatre choix exacts et uniques sur chaque chemin Source/Via, ajout, Inspector et menu de bouton, huit familles au graphe, aucun nom interne, affichage cohérent du mode et bulles sans coupe en FR/EN. Relever séparément les nouveaux cas du tableau d’interface, y compris les quatre critères déjà rouges. Zéro défaut nouveau admissible. |

**Matrice des essais RANDOM**

- Randomize et Mutate, croiser les quatre profils Controlled, Industrial, Experimental, Custom avec chacune des huit familles isolées, toutes et aucune, contexte actif/inactif et les trois modes de liaisons.
- Compléter par les huit sélections FM/CROSS/MODULATION, les graines 0, 1, 42 et 65 535, les intensités 0 et 100 %, les verrous, le changement de banque d’usine et les deux positions de protection des délais.
- Repasser chaque profil et famille dans les deux modes d’Evolve. Vérifier les invariants à chaque opération, y compris si la transaction échoue.
- Conserver les anciens cas du générateur de `tests/core/test_g4_features.cpp` qui utilise le nombre de sources comme diviseur, puis ajouter les nouveaux. Déclarer cette adaptation du banc.

### Temps réel et compilation · R8

| Portée et résultat | Critère bloquant |
|---|---|
| `core T2-RT-01` | Sous RealtimeSanitizer, exécuter le pont **actif** depuis `Engine::process`, y compris frontières, ties, quatre courbes, file clavier pleine, changement de matrice précompilée, saut, arrêt, Panic et export. Exiger des compteurs positifs de lots, notes et modulations, aucun rejet imputable au pont, zéro allocation, libération, verrou ou entrée/sortie dans l’audio. Le test doit finir et passer. G-18rt et le contrôle négatif G-18rt-neg doivent passer tous deux. Contrôler aussi les allocations dans `processBlock` avec T2-HOST-01 et G-18w. |
| `t2 T2-CPU-01` | Budget proposé par instance sur le temps disponible par bloc. Surcoût médian ≤ 0,5 point à vide par rapport à `b4d73b8`, ≤ 2 points en charge face au témoin à jeu équivalent. Surcoût au 95e centile ≤ 1 point à vide et ≤ 5 points en charge. Publier aussi les durées absolues et maximums. Un dépassement impose une analyse, sans modification automatique du budget. |

**Protocole CPU**

1. Mesurer `process` de l’extérieur en Release sans instrumentation, même machine arm64 et même exécution, affichage fermé, qualité Normal, 48 et 96 kHz, blocs 64 et 512. Utiliser Init et Cross Metal.
2. À vide, comparer le même clavier sur les deux versions. En charge, comparer le motif Charge et quatre liaisons TENSOR à un témoin du même candidat sans séquenceur. Le banc lui injecte les mêmes notes et courbes précalculées, aux mêmes destinations et avec le même découpage. Vérifier l’équivalence du signal avant de chronométrer.
3. Par configuration, 256 blocs de chauffe, puis sept paires alternées de 2 048 blocs. Exprimer le coût en pourcentage de la durée audio du bloc. Prendre la médiane des sept différences appariées pour chaque statistique, sans éliminer de série. Conserver les mesures brutes, l’outil et la machine. Un passage incomplet reste sans verdict.

**Compilation et preuve.** Dans `CMakeLists.txt`, ajouter le pont et `source/tensor/Sequencer.cpp` à `subdestruckt_core`.
Appliquer au seul fichier `Sequencer.cpp` de ce cœur les options par source `-ffp-contract=off` et `-fno-fast-math` sous Clang/GCC, `/fp:strict` sous MSVC. Vérifier les commandes effectives, y compris l’absence d’option contraire ultérieure. Aucun changement global, aucune seconde définition liée au plugin, aucun observateur H1-B en production. Conserver les cibles natives T1 indépendantes.

**Placement des bancs en phase 2**

- Ajouter les suites du cœur dans `tests/core/test_tensor_*.cpp`, appelées par `tests/core/main.cpp`, et les tests JUCE dans `tests/wrapper/TensorTests.cpp` via `cmake/Plugin.cmake` et l’enregistrement dans la suite complète. Aucun point d’entrée local ou mode de filtrage versé dans `WrapperTests.cpp`.
- Les comparaisons de `tests/tensor-integration/` auront leur propre portée `t2` dans `.github/workflows/arch-g4.yml`, sans imposer un téléchargement de référence au banc local. Vérifier cette portée par `tools/check_results.sh` avec journal, synthèse et code de sortie. Rendre ce contrôle obligatoire avant les paquets.
- Étendre INV-01 à ses identifiants sans toucher aux 36 de portée `tensor`. Vérifier le refus en cas d’absence, doublon, échec et interruption. Les bancs core et wrapper restent vérifiés dans leurs circuits actuels. Aucune modification de `tests/known_failures.txt`.

## Ordre des envois après relecture et feu vert

| Envoi | Contenu et preuve propre à cet envoi |
|---|---|
| 1 · Référence | Installer le pilote et le contrôle comparatif dans ARCH-G4. Prouver d’abord R1 sur le produit inchangé, la lecture v6/v7 et la détection d’un bit altéré. Geler les entrées, la liste des cas et les seuils avant mesure. |
| 2 · Horloge | S01–S02, partie transport de S04–S05 et P01–P02. Lier la copie figée, vérifier compilation, fréquence, lecture, boucle, RUN, positions, sorties natives et replis dans le banc, sans encore jouer la voix. |
| 3 · Notes | S03 et parties voix de S04–S05. Ajouter coexistence, Tie, sécurité, retour de rendu et chemin actif sous RealtimeSanitizer. Refaire R1, y compris la traversée forcée du pont vide. |
| 4 · MATRIX | S06–S14 et parties modulation de S04–S05. Livrer ensemble les quatre sources, leur protection, la v8 conditionnelle, les listes et les contrôles d’interface. Aucun envoi intermédiaire avec sources non protégées ou illisibles. Vérifier aussi les coûts en charge. |
| 5 · Bilan | Rapporter les mesures, les limites et la comparaison au verrou, les adaptations et les essais physiques effectivement menés. Distinguer toute recette encore à faire. Soumettre séparément la suite au propriétaire. |

À chaque étape, inscrire et lancer les preuves correspondantes dès que le chemin existe, avec des sous-cas supplémentaires à l’étape qui les rend possibles. Aucune réussite fictive pour un cas non exécutable. Vérifier le message de commit, synchroniser puis envoyer uniquement sur la branche de développement. Relever le SHA et le numéro ARCH-G4, attendre le verdict et vérifier aussi R2-B2 lorsqu’il est déclenché. Ne jamais enchaîner sur un résultat absent ou une régression inexpliquée.

Comparer à chaque fois `git diff be4efd7e -- source/` et le diff depuis `b4d73b8` pour `source/` et `plugin/`. Contrôler les 17 empreintes, les 36 résultats T1, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, RealtimeSanitizer et son témoin négatif. Exiger les nouveaux contrôles au vert, aucune nouvelle anomalie et aucun critère affaibli. Rapporter le verdict global réel, même en présence des seuls [19 échecs d’interface de référence](T1-RAPPORT.md). Isoler et signaler toute occurrence de BL-FLUID-01, intermittente. Conserver les journaux et les différences de diagnostic.

## Risques à suivre en relecture

| Risque | Preuve exigée avant de conclure |
|---|---|
| Position incomplète dans Reason ou boucle non signalée | Tableau des champs réellement observés, cas de repli rejoués, statut physique R7 explicite |
| Perte d’une note identique ou Gate réactivé après un arrêt | Chronologie par origine, y compris Tie, pédale, Drone, export et panique |
| Changement audible à vide ou coût de découpage | R1 sur deux constructions séparées, compteurs de segments et mesures appariées |
| Liaison préservée en apparence mais devenue active à cause du budget | Comparaison des octets **et** des statuts avant/après dans les deux portées |
| Régression cachée dans un contrôle d’interface déjà en échec | Diagnostics comparés au cas historique et résultat T2-UI-01 autonome |

**Point d’arrêt.** Les trois choix fonctionnels sont arrêtés. Le verrou reste en vigueur. La phase 2 attend la relecture du plan par Claude puis le feu vert explicite du propriétaire pour le code.

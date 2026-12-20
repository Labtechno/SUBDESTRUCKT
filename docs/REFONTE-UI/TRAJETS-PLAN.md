# Trajets de la scène FM · plan de l’étape 3

Dessinez le mouvement d’un opérateur dans PLAY & MIX. Sa boule suivra la boucle et le son se déplacera avec elle.

**Plan du 20 décembre 2026, sans autorisation de coder.** Base documentaire `d95be8bb`, [consigne](CONSIGNE-CODEX-TRAJETS-PLAN.md),
[journal](../DA-CYBERNETIC-DAY/DECISIONS.md) des 19 décembre (18 h 19 à 18 h 45) et 20 décembre (10 h 32, y compris les vitesses lentes).
Le [verrou § 15](../V1-DSP-FINAL-LOCK.md) reste en vigueur. Les valeurs d’essai ci-dessous sont des attendus calculés, sans mesure du futur produit.

## 1. Périmètre décidé

- Une seule boule effective par OP1 à OP4. Gauche et droite règlent PAN. La proximité de YOU augmente LVL.
  Un tracé complet par opérateur, fermé automatiquement au relâchement. Le chemin est fixe. CLEAR le retire et rend la boule à la main.
- Une horloge invisible par instance, commune aux quatre tracés. Les quatre LFO, leurs courbes et toutes les places de MATRIX restent disponibles.
  L’ancienne piste du LFO Custom est abandonnée. START A avance entre les notes. START B repart à chaque note.
- Une bande PATHS sous la scène, dans MIX. Un SPEED, un SYNC et un START pour les quatre. Les choix lents du 20 décembre remplacent
  la limite de quatre mesures de la première démonstration. La maquette interactive fixe les principes. Les dimensions ci-dessous sont proposées.
- Sans trajet, conserver le son et la latence au bit près. La référence mesurée est `29cea2ad`, publiée dans `4545e59a`.
  Arbres vérifiés à la rédaction, `source/` = `609577dc1010653936b02a39bf0ddfc563efc1e6`, `plugin/` = `090959b807457a662eb0247ac22d3f239c0822c9`.

Les §§ 2 à 7 décrivent le scénario recommandé. Les six choix ouverts figurent au § 8. Une autre réponse demandera de mettre à jour les parties concernées avant de commencer.

## 2. Moteur proposé

### 2.1 Du crayon aux deux valeurs du mix

Utiliser la projection et son inverse existants dans [Stage](../../ui/u1/Fm.inc). PAN est l’angle signé divisé par 80°, borné à [−1, 1].
LVL vaut (1 − distance au centre / rayon) / 0,85, borné à [0, 1]. Le centre acoustique reste distinct du casque décalé.
Au centre exact, garder le dernier angle valide. Les décalages graphiques qui séparent deux boules ne changent jamais les coordonnées du son.

Pendant DRAW PATH, stocker une ébauche privée à l’éditeur. Convertir les positions dans le repère du mix, éliminer les doublons consécutifs,
projeter les sorties de zone sur les limites. Au relâchement, inclure le segment final vers le départ, puis rééchantillonner à **256 positions**
également espacées sur la longueur cumulée dans le plan (PAN ramené à [0, 1], LVL). Le temps passé à hésiter avec le crayon ne crée pas de pause.
En cas de saturation du tampon de 4 096 sommets, réduire de moitié les points intermédiaires en gardant les extrémités, puis poursuivre la collecte. Le premier point marque le départ. Le point 256 implicite est le point 0. Lire par interpolation linéaire entre voisins, y compris 255 → 0.
La ligne affichée repasse par les mêmes valeurs quantifiées et la même projection. Un trait trop court (moins de deux points distincts ou
moins de 4 px logiques parcourus avant fermeture) annule l’ébauche. Un aller-retour à deux points est valide.

### 2.2 Insertion dans le moteur

Dans [Engine::tick](../../source/engine/Engine.cpp), conserver les rampes de base et les sources. Lire la position du tour **avant**
l’évaluation de MATRIX, une fois par échantillon interne à la fréquence moteur, suréchantillonnage compris. Les quatre OP lisent la même
phase avant son unique incrément. Aucun avancement supplémentaire aux frontières de segment, de lot TENSOR ou de sous-bloc.

Pour chaque opérateur tracé, la paire du trajet devient la base de calcul de PAN et LVL. Conserver séparément les valeurs manuelles,
leur automation et leurs rampes. Dans `finalize`, ajouter à cette paire la somme déjà calculée par MATRIX, y compris Via, profondeur, lissage
et fondu TENSOR, puis appliquer une seule fois les bornes habituelles. Exemple avec PAN de trajet +0,50 et apport +0,20, résultat +0,70.
À +0,95 et +0,20, résultat +1. Ne jamais déduire l’apport d’une valeur déjà écrêtée. Si aucune liaison ne vise cet axe, installer directement
la coordonnée dans la valeur effective, y compris avec une matrice vide. Traiter les deux évaluations du fondu TENSOR sans avancer deux fois.
À la fin d’un CLEAR, restaurer explicitement la base courante de chaque axe sans liaison.

`evaluateNetwork` emploie déjà `Op1Level` à `Op4Level` et les PAN pour le mix stéréo. Conserver ses gains, MUTE, ENABLE et les niveaux
de modulation entre opérateurs. Un chemin ne réveille aucun OP, ne crée aucune note et ne donne aucune autorisation autonome.
Un LVL de trajet peut en revanche rendre audible un OP actif dont la base est à zéro. L’indiquer avant le dessin.

**Transitions.** La boucle parcourue normalement est continue. Pour un ajout à chaud, un remplacement, CLEAR, un saut de position ou un
redépart B en cours de son, raccorder les deux bases sur 5 ms, sans filtrer la modulation. Pondération en demi-cosinus, de 0 à 1 en
N intervalles, N = arrondi de 0,005 × fréquence moteur. Partir de la valeur instantanée si un second changement survient. La phase cible
repart à l’échantillon demandé et avance pendant le raccord. À froid, avant le premier son, lire d’emblée la bonne position. Une fois la
dernière transition terminée, sortir du calcul PATHS. Sans chemin depuis l’ouverture, aucune écriture PATHS dans les valeurs audio,
aucune modification de l’ordre des opérations, aucune latence supplémentaire.

### 2.3 SPEED et horloge

| Mode | Durée d’un tour, du plus rapide au plus lent |
|---|---|
| SYNC ON | 17 crans en mesures de Reason, 1/32, 1/16, 1/8, 1/4, 1/2, 1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64 |
| SYNC OFF | 60 ms à 5 min, continu. Sur la première moitié de la course, progression géométrique de 0,060 à 10 s. Sur la seconde, de 10 à 300 s. Maj divise par dix le déplacement utile. |

Proposition initiale pour un son neuf ou ancien sans données PATHS, A, SYNC ON, un tour par mesure, 2 s mémorisées pour OFF.
Un seul bouton physique avec rappel de la dernière valeur de chaque mode. Afficher l’unité et la durée, y compris en minutes.
En ON, multiplier la division par 4 × numérateur / dénominateur pour obtenir les noires par tour. En 4/4 à 120 BPM,
1/32 de mesure dure 62,5 ms et 64 mesures durent 128 s. En 3/4, une mesure dure 1,5 s. Aucune limite du mode libre ne s’applique au mode synchronisé.

Lire le `TransportInfo` déjà fourni par [processBlock](../../plugin/PluginProcessor.cpp). Utiliser une phase en double précision dans [0, 1[.
En OFF, avancer de l’inverse du nombre d’échantillons moteur par tour. En ON, diviser les noires écoulées par les noires par tour.
Le tempo change la pente à la date communiquée par l’hôte. Conserver les fractions et distinguer un PPQ nul d’une position absente.
Calculer les repères depuis le début du bloc hôte, même quand il dépasse le maximum préparé. Aucun minuteur de l’interface dans ce calcul.

| Situation | A · continu | B · chaque note |
|---|---|---|
| SYNC OFF | Avance tant que Reason traite des blocs, y compris à l’arrêt et entre notes. | Attend à 0, puis avance dès la première note, même transport arrêté. |
| SYNC ON en lecture | À la prise de lecture, ancrer le tour sur la position musicale depuis le début du morceau (fraction de PPQ / noires par tour à signature constante). Conserver la phase entre notes. | Avant la première note, attendre au point 0. La dernière attaque acceptée sert d’origine. Le tempo détermine la vitesse. |
| Arrêt connu en ON | Figer à la position d’arrêt. Recaler au Play suivant. | Finir le mouvement au dernier tempo entre les notes. Une note jouée à l’arrêt redémarre le tour. |
| Boucle de Reason, déplacement de tête | En ON, reprendre la phase de la destination PPQ au retour, avec raccord si nécessaire. En OFF, continuer. | Aucun redépart artificiel. Une note rejouée à la boucle déclenche B. |
| Changement de SPEED, SYNC ou signature | Préserver la phase instantanée, changer la pente et conserver le décalage jusqu’au prochain recalage explicite en ON. | Préserver la phase jusqu’à la note suivante. |
| Changement A/B | B → A rejoint le repère de lecture en ON, sinon garde la phase. | A → B garde le mouvement jusqu’à la prochaine attaque. |

En B, accrocher le redépart à `Engine::noteOn` après acceptation dans la pile, pour le clavier et TENSOR, y compris répétition, legato et nouvelle
hauteur liée. Une note tenue sans nouvelle attaque, une vélocité nulle traitée en relâchement, la pédale, un retour de priorité et un Note Off
ne relancent rien. Une seule remise à zéro des quatre chemins pour des attaques simultanées. Conserver les priorités existantes.

Sans position exploitable, intégrer les blocs au dernier tempo et à la dernière signature valides, initialement 120 BPM et 4/4. Un transport
inconnu avance librement. Si Reason fournit une position négative, prendre la fraction positive du tour. Si la boucle est connue, traiter son
franchissement à la première trame correspondante. Sinon se recaler au premier bloc qui signale le saut. Sans blocs, aucune horloge murale.
L’ajout d’un deuxième tracé rejoint le tour courant. Aucune bascule de MUTE ou d’ENABLE ne remet l’horloge à zéro.

PANIC conserve sa rampe et sa purge. À la purge, effacer le mouvement transitoire et la phase, garder les dessins. B attend la prochaine attaque.
A reprend selon sa règle de transport sans produire de note. En export, utiliser les mêmes dates musicales et les mêmes événements que le rendu
en direct. Pour un export préparé à froid, OFF commence à zéro, A synchronisé se cale au PPQ fourni même hors ligne, B attend une note.
Comparer les exports à départ et historique identiques. Un export sans les notes précédentes ne permet pas de reconstituer la phase B passée.

## 3. État, presets, Reason et annulation

### 3.1 Format proposé pour les quatre tracés

Conserver le format sonore existant et ajouter une **enveloppe de lecture PATHS version 1** autour de lui. Cette distinction permet
de conserver `kStateVersion = 10` pour le document interne, les assertions historiques de G-21w et de
`test_tensor_project.cpp` et le refus de `SUBDESTRUCKT_STATE 11`. La version de l’enveloppe est indépendante de la version interne.
Un ancien lecteur doit refuser explicitement un fichier avec trajet, sans charger seulement une partie du son.

| Élément | Représentation proposée |
|---|---|
| En-tête | Une ligne ASCII « SUBDESTRUCKT_PATHS 1 » terminée par LF, 21 octets. |
| Réglages | 8 octets. Un masque de présence sur les 4 bits bas, un octet de drapeaux (bit 0 SYNC, bit 1 START B), un indice de division 0 à 16, un octet réservé nul et une durée entière de 60 000 à 300 000 000 µs sur 32 bits. |
| Points | OP1 à OP4, 256 couples par opérateur, PAN puis LVL, deux entiers non signés de 16 bits par couple. Ordre des octets du plus significatif au moins significatif pour tous les entiers. Zones absentes remplies de zéros. |
| Résolution | Codes de 0 à 32 768 inclus. PAN = code / 16 384 − 1. LVL = code / 32 768. Arrondi au plus proche, demi vers le haut. Les extrêmes, le centre et les quarts sont exacts. |
| Corps | 4 096 octets de points + 8 de réglages, soit 4 104 octets, écrits en 8 208 chiffres hexadécimaux minuscules sur une ligne suivie de LF. Surcoût fixe total de 8 230 octets. Vient ensuite exactement un document historique complet. |

Sans dessin et aux réglages initiaux, écrire exactement les octets historiques, sans enveloppe. Si seul le tempo de trajet a été réglé,
le conserver aussi, même après le dernier CLEAR. Cela vaut également pour un changement isolé de SYNC ou START. Les anciens états v1 à v10 se lisent sans dessin et avec les réglages initiaux.
Le document interne continue de choisir la version minimale 6, 7, 8 ou 10 avec ses règles actuelles, y compris les migrations TENSOR.
Préserver la distinction preset/projet, les armements, les banques et les captures. La lecture PATHS est bornée, sans appel récursif.
Refuser une version inconnue, un masque ou un drapeau invalide, une zone absente non nulle, un tracé constant annoncé présent,
une durée ou un point hors limites, une enveloppe imbriquée, une troncature ou du contenu supplémentaire. Valider le tout en mémoire
temporaire avant tout remplacement. Conserver les limites de taille des fichiers. Ni phase, ni sélection d’OP, ni ébauche, ni état DRAW à sauver.

### 3.2 Cycle de vie

- Les tracés et les trois réglages communs appartiennent au **son**. Les sauver dans le preset et dans le projet Reason. Une duplication
  conserve la forme et les réglages, avec sa propre horloge. Charger un ancien preset ou Init vide les quatre chemins. RANDOMIZE,
  MUTATE et EVOLVE conservent les dessins et les durées, sans modifier la séquence des tirages. TENSOR conserve sa portée projet.
- Proposition à valider au § 8, aucune nouvelle piste d’automation hôte. Les 782 paramètres, identifiants VST3, conversions et droits
  d’automation sont inchangés. Les huit PAN/LVL existants restent automatisables comme aujourd’hui. Avec un chemin actif, la valeur de
  base continue d’être reçue et mémorisée. CLEAR retrouve la dernière base, avec les modulations actuelles. Si une nouvelle automation
  est demandée, compléter le plan et les contrôles d’identité avant tout code.
- Une édition de tracé, un remplacement, CLEAR ou une rotation entière de SPEED donne une entrée dans la suite Undo/Redo commune.
  Pour SPEED, écouter les aperçus pendant la rotation, puis valider une fois ou restaurer le départ en cas d’interruption.
  Un choix inchangé, un clic sans trait ou un abandon ne crée aucune entrée. Une restauration hôte ne marque pas le morceau modifié.
  Une édition validée avertit Reason par la notification de changement d’état non paramétrique. Conserver l’identité du preset.
- Utiliser la projection Sound de l’historique existant et une application ciblée pour une modification PATHS seule, y compris en annulation.
  Ne pas rappeler le reste du preset, réarmer une capture ni écraser une automation arrivée depuis. Les transactions TENSOR ignorent PATHS.
  Respecter 128 entrées et 64 Mio. Les points fixes représentent au plus 1 Mio pour 128 paires avant/après, hors réglages et alignement.
- Préparer hors audio une image immuable datée. Publier par l’échange SPSC existant, un seul producteur sous le verrou de contrôle.
  Prendre la dernière image complète au début du bloc hôte. Retirer l’ancienne hors audio. Si la file de retrait est pleine, différer
  la prise, sans perte de la dernière demande. Aucun partage d’objet modifiable avec l’éditeur. La révision effectivement lue est confirmée au contrôle après publication des valeurs du bloc. Ne recycler une image que lorsque le moteur ne la lit plus. Une restauration avant préparation
  doit être installée dès la première trame. Ne pas relancer l’horloge pour une édition étrangère au trajet.

## 4. PLAY & MIX

### 4.1 Place et gestes

La ligne d’aide actuelle ne fait que 18 px. Le contrôle historique fixe la scène à (46, 210), 466 × 284, à 1 440 × 900,
zoom 100 %, Inspector fermé. Garder ce rectangle, les onglets et le casque. Dans le seul sous-onglet PLAY & MIX, proposer
un cadre MIX haut de 376 px au lieu de 358. Consacrer les 40 px après la scène à PATHS. Récupérer 18 px sur les marges
verticales des cartes OP de la première rangée (370 → 352), sans réduire les cadrans, prises ni libellés. Décaler les
titres de section et leurs rangées ensemble. Préserver la hauteur minimale totale et la zone FM WAVE. En présentation empilée,
ajouter la place seulement à MIX et laisser les rangées de cartes suivantes à leur taille actuelle. Pour la première rangée, repères verticaux proposés dans chaque carte, titres à 36, 139 et 240 px, commandes à 54, 157 et 258 px, LVL et PAN à 270 px. Vérifier les marges réelles avant de les retenir. Refuser toute perte de commande ou de lisibilité.

Ordre de gauche à droite et ordre de tabulation, PATHS, OP1–OP4, DRAW PATH, CLEAR, SPEED avec durée, SYNC, START A/B.
Le titre est fixe. Prévoir respectivement 42, 116, 84, 52, 110, 58 et 86 px, six intervalles de 4 px, soit 572 px utiles.
À 600 px de page, le cadre en laisse 596 avant marges. Si la largeur réelle est inférieure à 572 px utiles, deux rangées
dans MIX avec hauteur recalculée. Cibles d’au moins 24 × 24 px. Ne pas déplacer les autres pages.

1. Sélectionner un OP même s’il est muet, désactivé ou en coulisses. Marquer chaque OP doté d’une boucle. Mettre son chemin
   en évidence à la sélection, les autres en retrait. Signaler le départ et le sens. Conserver une seule boule par opérateur.
2. DRAW PATH arme un seul trait pour l’OP choisi. La priorité du crayon s’applique uniquement à la scène. Un nouveau trait
   remplace le précédent au relâchement valide. L’ancien reste audible pendant l’esquisse. Échap, perte du geste, changement
   de page, fermeture, changement d’OP ou restauration concurrente annulent l’ébauche. Un relâchement capté hors cadre termine
   au dernier point valide. Une nouvelle pression sur DRAW PATH avant de tracer désarme le crayon.
3. En dehors du dessin, un OP avec trajet refuse le déplacement depuis la boule et les coulisses. Les autres gardent le geste
   historique, prise à la position peinte et une seule annulation. CLEAR vise uniquement l’OP choisi, indisponible sans trajet.
   Aucun déplacement automatique de LVL, MUTE, ENABLE ou PAN de base. Les cadrans montrent clairement que la base est mémorisée.
4. Afficher la position effective après MATRIX, y compris pour un trajet sans liaison. Conserver les coulisses au niveau effectif nul
   et la séparation graphique des boules. Pour les rôles et les aides de FM, tenir compte d’un LVL possible sur le trajet même si
   sa base est nulle. Garder MUTE, ENABLE et le routage prioritaires. Ne pas modifier le calcul des candidats de RANDOM.
5. Lire au rafraîchissement existant de l’éditeur. Réutiliser les huit cases `effective` de la télémétrie, alimentées par le moteur
   aussi pendant un trajet et son raccord. Conserver le sens du drapeau `modulated` réservé à MATRIX. Dans `FlowReader`, prévoir
   la lecture explicite pour la scène avec trajet, même si ce drapeau est nul. Attendre la première publication correspondante
   avant d’abandonner l’image précédente. Sans donnée, ne pas inventer d’animation. Respecter les préférences d’affichage, la page
   masquée et le repos. Aucun second calcul de phase dans la vue, aucun nouveau compteur de télémétrie.

### 4.2 Clavier et aides proposées

Tab et Maj+Tab parcourent les groupes. Flèches pour OP et A/B, Espace ou Entrée pour les boutons. SPEED garde le geste rotatif,
la liste au clic droit en SYNC, les flèches et la saisie par Entrée en libre, avec unités ms, s ou min. Maj affine le geste libre.
En dessin au clavier, partir de la position de l’OP, flèches pour déplacer le crayon de 1/64 de la plage, Maj pour 1/256,
Espace pour poser un sommet, Retour arrière pour le retirer, Entrée pour fermer, Échap pour abandonner. Annoncer OP, mode,
PAN, LVL et présence d’un chemin au lecteur d’écran. N’intercepter ces touches que dans le composant ayant le focus.

| Cible | Français | English |
|---|---|---|
| OP | Choisissez l’opérateur dont vous voulez dessiner ou effacer le trajet. | Choose the operator whose path you want to draw or clear. |
| DRAW PATH | Dessinez dans la scène. Relâchez pour fermer la boucle. Échap annule le dessin. | Draw on the stage. Release to close the loop. Escape cancels the drawing. |
| Crayon | Gauche et droite règlent PAN. Rapprochez le tracé de YOU pour monter LVL. | Move left or right to set PAN. Draw closer to YOU to raise LVL. |
| Boule avec trajet | Cette boule suit son trajet et les modulations. CLEAR rend la main. | This ball follows its path and modulation. Clear the path to move it by hand. |
| CLEAR | Effacez le trajet de cet opérateur. UNDO le rétablit. | Clear this operator’s path. UNDO restores it. |
| SPEED | Réglez la durée d’un tour pour les quatre opérateurs. En secondes, Maj affine le réglage. | Set the loop time for all four operators. In seconds mode, hold Shift for fine adjustment. |
| SYNC | Sur ON, un tour dure le nombre de mesures choisi. Sur OFF, réglez sa durée de 60 ms à 5 min. | When on, choose a loop length in bars. When off, choose a time from 60 ms to 5 min. |
| START | A continue entre les notes. B ramène les quatre trajets au départ à chaque note. | A keeps moving between notes. B restarts all four paths on each note. |
| PAN et LVL avec trajet | Le trajet règle la position. La valeur de base sera reprise après CLEAR. | The path sets the position. CLEAR restores the current base value. |

## 5. Liste fermée proposée pour le futur code

Cette liste correspond aux options recommandées du § 8. Chaque ligne désigne un fichier exact. Les nouveaux en-têtes sont inclus
par des unités déjà compilées. Les nouveaux bancs sont autonomes, sur exports privés, en complément du passage Mac inchangé.

| Envoi | Fichier | Motif exclusif |
|---|---|---|
| T1 | `source/core/ScenePaths.h` (nouveau) | Données fixes des quatre boucles, réglages, bornes, égalité et valeurs initiales. |
| T1 | `source/core/StateCodec.h` | Inclure PATHS dans PluginState et son égalité. Distinguer version de l’enveloppe et version du document interne. |
| T1 | `source/core/StateCodec.cpp` | Validation, lecture et écriture canonique de l’enveloppe dans les deux portées. Préserver le codec historique. |
| T1 | `source/engine/ScenePaths.h` (nouveau) | Image préparée, phase commune, interpolation, transport, changements de mode et raccords. |
| T1 | `source/engine/Engine.h` | État par instance, échange typé, accès de contrôle, accusé de prise de l’image, sans accès direct de l’interface au moteur audio. |
| T1 | `source/engine/Engine.cpp` | Préparation, prise en début de bloc, dates des notes, purge, calcul des huit axes et publication effective. |
| T1 | `plugin/PluginProcessor.h` | Copie de contrôle, révision, lecture pour l’éditeur, gestion d’une édition PATHS. |
| T1 | `plugin/PluginProcessor.cpp` | Initialisation, restauration, presets, notification à Reason, historique, publication et collecte des images. |
| T1 | `tests/trajets/drivers.cmake` (nouveau) | Construire les seuls bancs privés sur les deux versions sans changer la construction du produit. |
| T1 | `tests/trajets/run.py` (nouveau) | Vérifier les exports, entrées, empreintes, critères, comparaisons et résultats. Ajouter le lancement de l’éditeur en T2. |
| T1 | `tests/trajets/Etat.cpp` (nouveau) | Formats, limites, presets, notifications, historique et instances VST3. |
| T1 | `tests/trajets/Horloge.cpp` (nouveau) | Oracle temporel indépendant et couples effectifs, événements et raccords. |
| T1 | `tests/trajets/Rendus.cpp` (nouveau) | Corpus de 216 rendus, TENSOR, fichiers stéréo, latences et contrôles négatifs. |
| T1 | `tests/trajets/TempsReel.cpp` (nouveau) | Interceptions, échanges saturés, mesures CPU isolées et présence réelle des trajets. |
| T2 | `ui/u1/Fm.inc` | Bande, scène, rôles, aides contextuelles, publication au relâchement, focus et invalidation limitée. |
| T2 | `ui/u1/ScenePaths.inc` (nouveau) | Commandes de PATHS, outil de dessin, clavier, fermeture et rééchantillonnage commun. |
| T2 | `ui/FlowReader.h` | Déclarer la lecture effective propre à la scène. |
| T2 | `ui/FlowReader.cpp` | Réutiliser les lectures existantes en tenant compte de la révision active, sans inventer de liaison MATRIX. |
| T2 | `ui/HelpBubbles.cpp` | Résoudre les références locales PATHS dans le mécanisme bilingue existant. |
| T2 | `ui/u1/ScenePathsHelp.inc` (nouveau) | Catalogue FR/EN du § 4.2, vérifié ligne par ligne par le nouveau banc. |
| T2 | `tests/trajets/Interface.cpp` (nouveau) | Gestes réels JUCE, dessin, clavier, accessibilité, géométrie, aides, état et coût au repos. |

**Points de contrôle de la liste.** Les fonctions de projection de l’historique dans `PresetOps.cpp` copient déjà le son et comptent
la taille fixe des transactions. Les niveaux possibles compte tenu des tracés seront évalués dans FM sur une copie de présentation, sans écrire dans le son. Le pont de transport et `SpscExchange` existent. La hauteur de FM est déjà demandée à la page par
`SoundDesignV2.cpp`. Aucun changement prévu dans ces mécanismes. Les vérifications historiques de la table d’aide exigent son contenu
exact. Les neuf nouvelles références auront un espace de noms propre, une recherche commune via `help::find`, aucune redéfinition des
anciennes références et leurs propres preuves exhaustives. Conserver les anciennes bulles pour les cibles libres. Si le catalogue doit
être fusionné, si une assertion historique devient incompatible ou si un fichier manque, **arrêt et rapport avant toute extension**.

Pièces documentaires prévues avec le code, `docs/REFONTE-UI/TRAJETS-T1-RAPPORT.md`, `docs/REFONTE-UI/TRAJETS-T2-RAPPORT.md`,
`docs/TENSOR/PASSAGES-MAC/REGISTRE.md` et, pour chaque passage identifié par le lanceur, uniquement `resultats.txt`, `cpu.txt`,
`machine.txt` et `empreintes.txt` dans son dossier. Aucun changement de test préexistant, de témoin, de seuil, de
`tests/expected_results.txt`, de `tests/known_failures.txt`, du lanceur ou de la barrière. Aucun changement du verrou avec ces deux envois.

## 6. Critères fixés avant mesure

### 6.1 Compatibilité et preuve sonore

- **TR-PERIM.** Contrôler chaque diff contre le § 5 et les arbres de départ. Sur les 782 paramètres, comparer ordre, identifiants
  stables et VST3, types, crans, bornes, conversions, valeurs déclarées et droits d’automation. Conserver les 735 paramètres de son
  et 47 de TENSOR. Vérifier séparément LIMITER courant ON à la création et défaut déclaré OFF. Aucune nouvelle latence.
- **TR-SON.** Deux exports propres, référence § 15 et candidat, même compilation Release arm64, entrées, dates et graines identiques.
  Reprendre les [18 scènes U1M](../../tests/u1-moteur1/Render.cpp) × 44,1, 48 et 96 kHz × 64 et 256 trames × Normal et High,
  soit **216 rendus** par version, 108 TENSOR ON et 108 OFF. Conserver les événements, prises de télémétrie, charges, export et
  preuves d’activité. Les 216 cas sont des combinaisons de rendu, avec plusieurs conditions sur un même son. Le nouveau pilote
  vérifie le démarrage du § 15. L’ancien pilote fige l’ancien défaut, il reste intact.
- Comparer chaque mot stéréo, silences et queues inclus, latence, événements et état encodé historique. Zéro bit différent sans chemin.
  Refaire avec les contrôles de durée modifiés seuls, puis après CLEAR et fin du raccord, à état moteur de départ égal. Distinguer les
  queues d’effets déjà excitées en présence d’un trajet. Ajouter les blocs irréguliers et dépassant la préparation.
- **TR-TENSOR.** Rejouer les sept sons, scènes A à D et trois fréquences de [S2](SURETE-S2-RAPPORT.md), les 96 cas complémentaires
  et les huit rendus hébergés. Zéro bit différent sur les 188 rendus **après** protection face au § 15. Relever les quatre fichiers
  de sûreté du passage Mac et les 927 comparaisons historiques avec leurs latences, traces et contrôles négatifs. Même traitement de
  Ring Destroyer. Refuser une copie volontairement altérée d’un bit et une latence décalée, localiser le premier écart.
- **TR-ETAT.** Lire les versions 1 à 10 dans les portées licites, zéro chemin et aucun changement aux octets réécrits par le § 15.
  Comparer les 16 masques de présence, 17 divisions, A/B, SYNC ON/OFF, durées minimale, médiane et maximale, en projet et preset.
  Réouverture, duplication et isolation de deux instances. Sur chaque champ invalide décrit au § 3, chaque troncature d’une enveloppe
  témoin et un document futur, refus sans mutation partielle. Vérifier l’égalité après aller-retour et la conservation de TENSOR,
  de l’Init, de LIMITER et de la politique des armements. Pour chaque tirage aléatoire, formes inchangées et mêmes compteurs.

### 6.2 Horloge, trajectoire et raccord

**TR-POS.** Injecter directement un tracé canonique en losange. Les sommets, aux indices 0, 64, 128, 192, valent respectivement
(0, 1), (+1, 0,5), (0, 0), (−1, 0,5). Les points intermédiaires sont linéaires. À 48 kHz, une mesure de 4/4 à 120 BPM ou
2 secondes libres font 96 000 trames. La trame zéro est la première trame calculée, avant latence de sortie. Démarrage à froid sans MATRIX.

| Trame hôte | Phase | PAN | LVL |
|---:|---:|---:|---:|
| 0 | 0 | 0 | 1 |
| 12 000 | 1/8 | +0,5 | 0,75 |
| 24 000 | 1/4 | +1 | 0,5 |
| 48 000 | 1/2 | 0 | 0 |
| 72 000 | 3/4 | −1 | 0,5 |
| 95 999 | 1 − 1/96 000 | −1/24 000 | 1 − 1/48 000 |
| 96 000 | 0 | 0 | 1 |

Comparer à un oracle calculé indépendamment des lecteurs du produit. Inspecter le calcul de phase et les valeurs effectives en fin de
bloc sur les trames voulues, avec blocs d’une trame autour des événements. À facteur K, la dernière lecture correspond au sous-échantillon
K − 1. Exiger zéro décalage d’événement et un écart absolu maximal de 0,000001 sur chaque axe après décodage. Contrôler séparément
la quantification du dessin à un demi-pas près. Les comparaisons binaires sans trajet conservent une tolérance nulle.

- **TR-START.** Notes aux trames 0 et 36 000, puis observation à 48 000. A donne (0, 0), B donne (+0,5, 0,75).
  À la seconde attaque, vérifier séparément phase B nulle et continuité de la base audible. Éprouver les quatre chemins ensemble,
  première note tardive, répétitions, legato, clavier et TENSOR simultanés, maintien, relâchement et silence entre notes.
- **TR-SYNC.** À 48 kHz, 4/4 et 120 BPM, exiger 3 000 trames pour 1/32 et 6 144 000 pour 64 mesures. En 3/4 une mesure
  fait 72 000 trames. Passer de 120 à 60 BPM à la trame 24 000, atteindre la demi-boucle à 72 000. En OFF, tours de 2 880,
  480 000 et 14 400 000 trames aux positions 0, 50 et 100 %. Vérifier les 17 crans, les vitesses non entières, dix tours lents
  sans dérive d’une trame, 44,1/48/88,2/96 kHz, deux qualités, tailles 1/64/257/512, bloc de 4 097 pour 64 préparées,
  départ, arrêt, reprise, boucle, saut, PPQ absent ou négatif, tempo invalide, changement de signature, PANIC et export.
- **TR-MIX.** Contrôler les deux axes de chaque OP isolément puis ensemble, 0 et 64 liaisons, Source et Via TENSOR,
  OFF/ON pendant le fondu, contrôle et audio. Au huitième du tour, apports +0,20 et −0,25 donnent (+0,70, 0,50).
  Vérifier la saturation aux deux bornes, le chemin sans MATRIX et l’absence de changement des sorties de modulation entre OP.
  Sur une note stabilisée, à 48 kHz Normal, poids du raccord aux trames 0, 120, 240 égaux à 0, 0,5 et 1.
  Contrôler chaque valeur intermédiaire avec l’oracle, y compris si un second geste interrompt le premier. Aucune valeur non finie,
  aucune discontinuité de boucle hors mouvement attendu. Vérifier les clics à l’écoute dans Reason avant adoption.

### 6.3 Temps réel, coût, interface et passage Mac

- **TR-RT.** Après préparation, au moins 22 056 blocs par version, direct et export, éditeur absent, ouvert et fermé en cours de jeu,
  deux instances, 0/1/4 trajets, rafales de plus de 64 publications, saturation du retrait, blocs petits et surdimensionnés.
  Zéro allocation, libération, verrou, attente ou entrée-sortie détecté pendant le traitement. Vérifier les atomiques sans verrou,
  l’absence de mélange de révisions et la restitution de la dernière image complète. Consigner ce que les interceptions ne couvrent pas.
- **TR-CPU.** Mac du propriétaire, [méthode CPU validée](../TENSOR/T5-MESURE-CPU.md), juge et seuils existants. Mesurer
  `processBlock` entier. Face au § 15, utiliser Init et Cross Metal, 48 et 96 kHz, blocs 64 et 512, à vide puis en charge.
  Pour chaque cas, comparer sans trajet puis avec un et quatre trajets, en A synchronisé lent et B libre à 60 ms.
  Contrôler hors chronométrage les notes, le nombre de chemins et leur progression. Éditeur fermé, mêmes entrées. Mesurer aussi
  le coût marginal de quatre trajets face au candidat vide de trajets. Sept paires alternées, 256 blocs de chauffe et 2 048 mesurés,
  95e centile au rang 1 946. Limites médiane/95e en points de temps de bloc, +0,5/+1 à vide et +2/+5 en charge.
  Conserver toutes les paires et le témoin ralenti. Premier résultat valide définitif, seules les séries invalides suivent le protocole de reprise.
- **TR-UI.** Trois tailles 1 440 × 900, 1 920 × 1 200 et 2 560 × 1 600, zoom 75/100/125/150 %, Inspector ouvert et fermé.
  Vérifier les 24 configurations à 1× et 2×, sans chevauchement ni texte coupé, sans défilement à 1 440 × 900 à 100 % sans Inspector.
  Refaire le contrôle de scène sur 3 444 configurations. Tolérance de projection au plus un pixel physique avant séparation graphique.
  Quatre OP, tous les masques de présence, coulisses, positions extrêmes et confondues, MATRIX et mouvement réel au niveau nul.
  Zéro geste manuel sur boule verrouillée, aucune position fantôme, aucun effet sur les autres OP. Même résultat au clavier et à la souris.
  Zéro repeint de la scène stabilisée sur 60 rafraîchissements au repos sans mouvement et quand elle est cachée.
- **TR-HIST.** Dessiner, remplacer, annuler un trait, effacer, modifier SPEED, changer SYNC et START, intercaler un geste de son
  et une action TENSOR, puis défaire et refaire dans l’ordre exact. Une entrée par action achevée, zéro pour les abandons.
  Contrôler la modification du morceau dans Reason, la réouverture et l’absence de rappel d’automation étrangère. Vérifier les neuf
  aides en FR et EN, leur cible, leur texte complet, la navigation, le focus et la lisibilité. Les références et textes historiques restent intacts.
- **TR-MAC.** Pour chaque envoi, bancs privés concernés puis commit local identifié, passage Mac officiel sur son export et rapport.
  Comparer nominativement à [29cea2ad-1](../TENSOR/PASSAGES-MAC/29cea2ad-1/resultats.txt), 705 résultats dont 686 PASS et 19 FAIL
  historiques. Aucun nouvel échec, aucune absence, aucun détail dégradé. Signaler toute réussite retrouvée. Archiver les relevés,
  empreintes, pics, première divergence éventuelle et coûts complets. Un échec valide ou une extension de périmètre arrête l’envoi.

## 7. Envois, durée et adoption

T1 et T2 désignent ici les deux envois de TRAJETS, indépendants des anciens lots TENSOR. Ils exigent un accord explicite sur le plan
et sur les seuls fichiers protégés énumérés au § 5.

| Envoi futur | Travail et condition de sortie | Durée estimée |
|---|---|---:|
| TRAJETS T1 | Figer les rendus du § 15 avant tout changement. État, horloge, mix, raccords, processeur et preuves privées sans nouvelle interface. TR-PERIM à TR-CPU, historique par le processeur, passage Mac conforme et rapport. | 5 à 7 h |
| TRAJETS T2 | Après conformité de T1, dessiner la bande et les tracés, relier les gestes, les aides et l’affichage. TR-UI et TR-HIST complets, reprise de toutes les preuves T1 et identité audio à données égales face à T1, passage Mac conforme et rapport. | 4 à 6 h |

Total estimé **9 à 13 h**, deux passages compris, hors arbitrages, incident et essai du propriétaire. À l’issue du code, proposer la commande
d’essai sur le commit mesuré T2. Dans Reason, dessiner quatre parcours, écouter leurs déplacements, changer de vitesse, jouer A puis B,
boucler, arrêter, enregistrer, rouvrir, exporter et comparer. Vérifier CLEAR, UNDO, LIMITER et un morceau existant sans trajet.

**§ 16 éventuel.** Après relecture, essai concluant du propriétaire et décision séparée d’adoption, relever les empreintes des arbres
`source/` et `plugin/` du commit mesuré. En cas de publication, vérifier les arbres publiés. Seulement alors, inscrire l’amendement dans
`docs/V1-DSP-FINAL-LOCK.md` et `docs/V1-DSP-LOCK-AMENDEMENTS.md`, puis actualiser `AGENTS.md`. Citer les réponses datées, les deux commits,
les relevés, les contrôles d’identité, les coûts, les limites de lecture des fichiers et les réserves maintenues du § 15.
Aucune publication ni autorisation de code ne découle du présent plan.

## 8. Questions à cocher avant le code

Les exemples présentent les options recommandées. Une réponse à ces questions fixe un comportement, sans autoriser la mise en œuvre.

**Q1. Comment combiner un tracé et MATRIX ?** Exemple avec PAN à +0,50 sur le dessin et un apport de +0,20.

- [ ] Additionner et borner, donc +0,70 (Recommandé)
- [ ] Donner la priorité au trajet, donc +0,50

**Q2. En A synchronisé, que fait la boule à l’arrêt de Reason ?** Exemple avec un arrêt à la moitié d’une boucle de deux mesures.

- [ ] Elle s’immobilise et se recale à la reprise (Recommandé)
- [ ] Elle continue au dernier tempo et se recale à la reprise

**Q3. Faut-il écrire des courbes d’automation dans Reason ?** Exemple avec une accélération pendant le refrain.
Les deux dernières options nécessitent un complément sur le registre et les contrôles historiques avant tout code.

- [ ] Enregistrer les réglages avec le son, sans nouvelle automation (Recommandé)
- [ ] Prévoir l’automation de SPEED seul
- [ ] Prévoir l’automation de SPEED, SYNC et START

**Q4. Comment parcourir le trait ?** Exemple avec une seconde passée à gauche et trois secondes passées à droite sur deux portions de longueur égale.

- [ ] À vitesse régulière sur le dessin, moitié du tour de chaque côté (Recommandé)
- [ ] Au rythme du crayon, un quart du tour à gauche et trois quarts à droite

**Q5. Que mémoriser avec un preset ?** Exemple avec un preset de cloche portant le trajet d’OP2 chargé dans un autre morceau.

- [ ] Les trajets et réglages avec le preset et le morceau (Recommandé)
- [ ] Les trajets et réglages avec le morceau seul

**Q6. Que fait B sur une nouvelle note liée ?** Exemple avec une suite de deux hauteurs TENSOR sans silence entre elles.

- [ ] Repartir au début sur la deuxième hauteur (Recommandé)
- [ ] Continuer pendant la liaison et repartir à la prochaine attaque détachée

# U1 · Que peut-on montrer du son joué ?

18 décembre 2026 · Étude sur pièces demandée à 8 h 49 · [Plan publié](U1-PLAN.md) au `586b6184` · [Consigne](CONSIGNE-CODEX-U1-SUITE.md) · [Relecture](U1-PLAN-RELECTURE.md)

**Je recommande huit observations du jeu et cinq aperçus sur un son de démonstration.** Les courbes de PROCESS montreraient alors le son joué à la sortie de chaque module, y compris les gels. Compter **153 à 224 h pour U1, soit environ 10 à 28 jours** si les décisions suivent. Tout faire en aperçu prendrait 138 à 202 h, soit 9 à 26 jours. Dans les deux cas, garder les quatre courbes de PROCESS.

La dépense la plus risquée serait de faire jouer une deuxième version silencieuse du morceau pour comparer le son avec et sans une liaison. Deux vues en auraient besoin. Trois autres dessins supposent des sons intermédiaires qui n’existent pas séparément. Même la voie la plus coûteuse laisse ces limites.

Étude seule, sans exécution du produit, prototype, mesure nouvelle ni accord pour coder. La vérification Git porte sur les arbres `source/` et `plugin/` de `d1f7f359`. Les débits ci-dessous sont calculés, les heures sont des estimations. Les résultats des contrôles restent à établir.

## 1. Rapport court et choix comparables

Les numéros renvoient aux treize lignes c d’[AFFICHAGES](U1-PLAN/AFFICHAGES.md). Un prix couvre la famille entière, ses essais et sa part du passage Mac dans un envoi groupé. Les deux colonnes de temps sont alternatives. La dernière indique le travail d’illustration simple que j’estime déjà inclus dans A et que l’option choisie remplacerait.

| Cas | Ce que l’on verrait | Classe moteur | Moteur, h | Aperçu sans modifier le moteur, h | Déjà dans A, h |
|---|---|---|---:|---|---:|
| W6 | Position lue après CROSS et changement de banque | Léger | 3–5 | Oui, position avant CROSS · 1–2 | 1–2 |
| Z3 | Dose appliquée par chacun des deux traitements | Léger | 2–3 | Oui, hors apport audio · 1–2 | 1–2 |
| Z5 | Une onde pour chacune des cinq étapes de Z | Impossible | 9–14 partiel | Oui, étapes illustrées · 5–8 | 3–4 |
| T2 | Effet séparé de chacun des cinq réglages d’accord et de niveau | Impossible | 7–11 partiel | Oui, note témoin · 4–7 | 2–3 |
| X2 | Son avec et sans un sens de CROSS | Lourd | 22–34 | Oui, deux lectures témoins · 6–10 | 0 |
| X4 | Les quatre mélanges des mêmes signaux stéréo | Moyen | 5–8 | Oui, deux ondes fixes · 2–4 | 1–2 |
| P3 | Entrée et sortie de chaque module de la chaîne choisie | Moyen | 9–14 | Oui, trois modules indépendants · 7–11 | 0 |
| E4 | Part du son propre à chacune des cinq enveloppes | Impossible | 6–10 partiel | Oui, illustration de volume · 3–5 | 1–2 |
| L4 | Quatre secondes de LFO depuis la relance | Moyen | 4–7 | Oui, relance simulée · 2–4 | 1–2 |
| R2 | Tirages et cibles datés des deux générateurs | Léger | 3–5 | Oui, autres tirages · 1–2 | 1–2 |
| R4 | Traînée réelle sur le papillon | Moyen | 3–5 | Partiel, axe temporel seul avec la classe publique · 2–3 | 0 |
| R6 | Signal reçu et niveau détecté par les trois suiveurs | Moyen | 4–7 | Oui, signal témoin · 2–4 | 0 |
| M4 | Valeur d’une destination avec et sans une liaison | Lourd | 16–26 | Oui, deux lectures témoins · 5–8 | 1–2 |
| **Total** | **3 légers, 5 moyens, 2 lourds, 3 impossibles tels que dessinés** | | **93–149** | **41–70** | **12–21** |

« Léger » couvre un instant par bloc ou quelques événements datés. « Moyen » demande un enregistrement pendant l’affichage. « Lourd » suppose un second calcul à partir d’une origine commune. Pour les trois impossibilités, le prix couvre exclusivement les observations partielles décrites ci-dessous. Pour X2 et M4, il couvre une tentative soumise à une preuve de charge et de synchronisme. Aucun prix ne garantit la restitution du passé.

## 2. Contrat commun aux treize fiches

### Ce qui serait partagé

- Dans `source/engine/Engine.h` et `Engine.cpp`, réserver à `prepare`, lire la demande dans `process` au début du bloc comme pour `netScopeWanted`, dater dans `processChunk`, `renderSegment` et `tick`, publier les instantanés à `publishTelemetry`. Dans `source/engine/Telemetry.h`, isoler les nouvelles données. Les anneaux actuels de 4 096 valeurs simples permettent des pertes et ne garantissent pas la simultanéité des voies. Les conserver tels quels.
- **Zéro fichier dans `plugin/` pour chaque option**. L’accès mutable `SubdestrucktProcessor::telemetry()` existe dans `plugin/PluginProcessor.h`. Pour les deux calculs parallèles, intercepter les entrées déjà reçues par le moteur. Si une entrée indispensable manque, arrêter cette option et faire décider le propriétaire avant toute extension.
- Une seule page active et un seul lecteur. Demande bornée par la visibilité, annulée à la fermeture. À partir du bloc suivant, écran fermé, une lecture de commande par bloc et les tests de branchement aux points instrumentés subsistent. Aucune nouvelle donnée de signal écrite, aucun second rendu. Mémoire réservée conservée. Cette charge résiduelle est à mesurer. Les simulations d’interface n’ajoutent aucun travail au fil audio et s’arrêtent quand la vue disparaît.
- File préallouée à producteur et lecteur uniques. Aucun blocage, attente, copie d’objet vivant ou libération depuis le fil audio. Le producteur abandonne un paquet entier si la place manque. Le lecteur ne voit que des paquets terminés et rend la place après lecture. Index atomiques sans verrou, date en échantillons internes, fréquence, génération, validité et numéro de paquet. Trou, changement de banque, de cible, de mode incompatible ou de fréquence ⇒ interrompre la trace, écarter les anciennes valeurs et remplir à nouveau. Afficher une durée incomplète à l’ouverture. Aucun passé fabriqué.
- Les aperçus utilisent des instances privées préparées hors audio, un instantané cohérent des réglages et une origine connue. Calcul hors dessin, au changement de réglage, avec abandon des résultats périmés. Aucune commande au moteur joué. Identifier toute démonstration comme telle, avec texte et présentation à valider par le propriétaire sur dessin de Claude. Les gels, mémoires de délai, transitoires, notes, tirages et modulations en cours ne se transfèrent jamais implicitement.

### Budget de mémoire et d’écritures

Hypothèse dimensionnante par instance, à confirmer avant code. En `double`, une voie ajoute 8 octets par échantillon interne, soit 0,384 Mo/s à 48 kHz ou 1,536 Mo/s à 192 kHz. C’est la fréquence interne qui compte. Par exemple `Engine::oversamplingFor` porte 96 kHz en qualité haute à 192 kHz. Mo désigne ici un million d’octets.

| Réserve proposée | Taille utile | Travail supplémentaire quand la page est visible |
|---|---:|---|
| Instantanés W6 et Z3 | 64 entrées de 128 octets, 8 Kio | Au plus un enregistrement par bloc et par vue, plus mise à jour des repères spectraux de W6 |
| Événements R2 ou L4 | 1 024 × 32 octets, 32 Kio | Une entrée par événement, plusieurs possibles dans un bloc |
| Signaux sélectionnés | 256 paquets de 64 dates, 128 Kio par voie, 1 Mio pour huit voies, plus 16 Kio d’en-têtes de 64 octets | Une écriture par voie et par date, une validation par paquet, maximum 3,072 ou 12,288 Mo/s hors métadonnées |
| Historique du lecteur | Par voie sur quatre secondes, 1,536 ou 6,144 Mo | Côté interface uniquement. Conserver les couples datés pour le papillon, les extrema et l’ordre pour les tracés réduits |

La réserve de signaux est mutualisée entre pages. Elle couvre 341 ou 85 ms avant saturation aux deux fréquences citées. Un lecteur à 30 images/s doit vider tous les paquets disponibles, même s’il ne dessine qu’une image. Les changements à l’intérieur d’un paquet exigent de le clore ou de joindre un repère daté. Les mémoires des versions parallèles s’ajoutent à ce budget.

## 3. Fiches de décision et essais spécifiques

Chaque fiche inclut le contrat ci-dessus et tous les critères du § 4. Les fonctions sans autre chemin sont dans `source/engine/Engine.cpp`. Les quantités par échantillon se rapportent à l’échantillon interne.

### W6 · Position de la table — léger, 3–5 h

On suit la position effectivement demandée à la banque après l’action de FM sur X et Y, au dernier instant valide de chaque bloc.

**Prise.** Dans `evaluateNetwork`, relever X et Y après addition des ports, avant le changement de banque dans `tick`. Dans `readWt`, retenir indices et fractions après les règles de bord. Joindre génération de banque, sens du fondu et gain. En resynthèse, `spectralUpdate` conserve deux origines et `readWt` les mélange sur 128 échantillons. Mémoriser les couples de coordonnées à chaque renouvellement visible et publier leurs poids. Un seul point serait trompeur pendant ce mélange. Au réveil, attendre les deux origines connues. Un instantané par bloc, traînée des instants observés seulement.

**Essai.** Une seule case puis plusieurs, débordements dans les trois modes, X et Y modulés, fondu de banque et changement en plein bloc. Indices, poids et banque doivent être ceux de la lecture datée. **Aperçu, 1–2 h.** Cycle W4 de la banque sélectionnée, `source/dsp/WtBank.h`, `WtBank::read` et projection graphique des axes avant les ports. Ni déplacement audio ni banque transitoire.

### Z3 · Doses de Z — léger, 2–3 h

On lit la dose de A et celle de B réellement demandées après l’apport audio de CROSS.

**Prise.** `evaluateNetwork`, après limitation de la somme de `WtZ` et du port Z et application de chaque profondeur et courbe. Trois nombres par bloc, somme bornée et deux doses, plus ordre, types et validité. Replacer les doses dans les cases A et B quand l’ordre change. Signaler un traitement éteint même si sa profondeur est positive.

**Essai.** Ordres AB et BA, somme inférieure à zéro, nulle, supérieure à un, cases inactives. Vérifier les valeurs du dernier calcul, sans réutiliser le bloc précédent. **Aperçu, 1–2 h.** Balayage de Z de 0 à 1 et repère du réglage courant selon la loi Z2. Aucune onde nécessaire, l’apport du port audio manque.

### Z5 · Étapes de Z — impossible en cinq ondes, 9–14 h pour les prises partielles

On peut montrer la phase qui commande la lecture, puis le son lu et le résultat du traitement de forme.

**Limite et prise.** `spectralUpdate` prépare des tables, la déformation déplace une adresse et Mutation agit aussi sur la vitesse et l’amplitude. Il n’existe aucune onde sonore à la sortie de PHASE. Dans `evaluateNetwork` et `readWt`, quatre écritures par échantillon, phase, lecture principale, résultat après synchro et résultat après pliage et compensation, soit 512 Kio utiles. Marquer les changements de table. La première lecture inclut déjà Z. Une version entièrement sans Z exigerait un autre rendu et ne créerait toujours pas cinq étapes audio.

**Essai.** Z nul, déformation, Mutation, deux pliages, synchro et compensation. Vérifier chaque vraie prise à sa date et la distinction entre adresse et amplitude. **Aperçu, 5–8 h.** Reprendre Z4 sur un cycle fixe de 2 048 points et 1 024 coefficients, `source/dsp/ZSpectral.h`, `zspec::process`, bande fixée, puis illustrer l’adresse et la forme. Aucun état de pliage, énergie lissée ou fondu du jeu.

### T2 · Accord et niveau — impossible en cinq ondes, 7–11 h pour les prises partielles

On suit le départ et la vitesse de lecture puis le son avant et après le caractère et le niveau.

**Limite et prise.** `triggerVoice` et `evaluateNetwork` déterminent phase de départ, avance, synchro et ancienne trajectoire. La quantification de phase précède la lecture, le maintien vient après. Accord et départ ne fournissent aucune sortie sonore séparée. Cinq nombres par échantillon, avance, phase, onde lue après synchro, valeur après caractère et valeur `wtAudio` après niveau et gain de banque, soit 640 Kio. Repères de relance et de synchro. Le premier son inclut déjà les réglages amont.

**Essai.** Départs libre, fixe, aléatoire, inversion, synchro, quantification et maintien. Vérifier les instants et le gain sans normalisation indépendante. **Aperçu, 4–7 h.** T1 avec `WtBank::read`, note tenue à 220 Hz, 48 kHz, origine et graine fixes, seconde horloge connue pour la synchro. Le jeu et les phases précédentes restent inconnus.

### X2 · CROSS avec et sans un sens — lourd, 22–34 h

On verrait les deux ondes du même passage, avec le réglage de CROSS joué et avec le sens choisi coupé depuis le départ.

**Prise.** Comparer à la sortie du réseau dans `evaluateNetwork` et `tick`, avant AMP, FM stéréo sans WT→FM ou WT mono sans FM→WT. Les boucles et retards modifient déjà les phases suivantes. Préparer une instance indépendante à origine commune, à partir de `prepare`, de la même banque, graine, topologie, matrice et transport. Dupliquer dans l’ordre exact les commandes consommées, les événements intra-bloc et les changements de paramètres. Neutraliser uniquement le sens choisi dans cette version. Un rendu supplémentaire complet, plus deux ou quatre écritures par échantillon, 256 ou 512 Kio et la réserve du § 4. Les deux sens simultanés demanderaient deux rendus supplémentaires, hors prix.

Aucune copie brute d’un moteur actif, aucun redémarrage du son du propriétaire. À l’ouverture en cours de jeu, attendre une origine commune vérifiable, sinon déclarer la comparaison indisponible. Une note seule ne vide pas les mémoires. Changement de sens ou perte d’une commande ⇒ nouvelle origine obligatoire.

**Essai.** Comparer aux deux rendus hors ligne du même scénario, avec boucles, retards, changements de sens et transport. À profondeur nulle, identité des deux lectures dans le cas neutre. **Aperçu, 6–10 h.** Deux instances privées de `Engine`, même note 220 Hz, même durée et graine, `setTopologyImmediate`, `setBankImmediate`, `setParameters`, `setSeed` puis `process`. Activer `netScopeWanted` sur ces copies seulement. Comparer les échantillons communs des anneaux WT et FM à leur résolution mono. Aucune restitution des boucles antérieures du morceau.

### X4 · Les quatre mélanges — moyen, 5–8 h

Les quatre cartes montrent comment les deux mêmes sons se combineraient à l’entrée de GLOBAL, et laquelle correspond à la lecture actuelle.

**Prise.** Dans `tick` après les deux chaînes locales et leur alignement, avant `chainGl_.process`. Sept valeurs par échantillon, WT gauche/droite, FM gauche/droite, quantité et sortie stéréo choisie, soit 896 Kio, plus repères de mode et de sens. Calculer les trois alternatives hors audio. Par canal, avec w et f les deux entrées et a la quantité, MIX vaut w + f. CROSSFADE applique respectivement min(1, 2(1−a)) et min(1, 2a). RING vaut (1−a)(w+f) + 2awf. AM vaut w + f(1+2aw)/(1+a) ou la formule échangée. Garder l’ordre des opérations du moteur. Seul le mode actif est réellement passé dans GLOBAL.

**Essai.** Comparer les cartes à des rendus de référence sur entrées identiques, deux sens, quantités 0, ½ et 1, stéréo en opposition et latences différentes. La carte active doit rejoindre sa prise directe. **Aperçu, 2–4 h.** Même calcul graphique sur un cycle de banque W4 et un sinus de 330 Hz, niveaux fixes. Aucun effet des mémoires locales ou du jeu.

### P3 · Courbes par module de PROCESS — moyen, 9–14 h

Sur WT, FM ou GLOBAL, le petit écran et le grand montrent le son entrant en gris et ce qui sort de chaque module dans sa propre couleur.

**Prise recommandée.** `source/engine/Chain.h` et `Chain.cpp`, dans `ProcessingChain::process` appelé par `tick`. Prendre avant le premier traitement et directement après chacun des trois appels en place. En PRE, FILTER, DESTRUCT 1, DESTRUCT 2. En POST, DESTRUCT 1, DESTRUCT 2, FILTER. Attacher la couleur à l’identité, FILTER ciel `#5AA9FF`, DESTRUCT 1 ambre `#F2B33D`, DESTRUCT 2 rose `#FF6FA8`. Les chaînes locales reçoivent le son après AMP, vélocité, niveaux et balance, avant alignement. GLOBAL reçoit le mélange CROSS avant le complément de retard et les traitements de sortie.

Quatre couples gauche/droite pour la chaîne affichée, huit écritures par date, 1 Mio. Les deux tailles partagent les mêmes échantillons. Dater et compenser côté lecteur les retards cumulés de N1 et S2 avec `DestructionSlot::latency`. Attendre la fenêtre commune avant de superposer les courbes. Au changement d’ordre, de type ou de retard, repartir sans ancienne trace. Trois chaînes visibles simultanément nécessiteraient 24 voies, soit 3 Mio et 36,864 Mo/s à 192 kHz, hors hypothèse.

**Aperçu par module sans changer `source/`, 7–11 h.** Faisable en reproduisant l’ordre public des appels de `Chain.cpp` sur des objets neufs.

1. WT reçoit le cycle de la banque W4 à 220 Hz. FM reçoit un sinus de 330 Hz identifié, en cohérence avec X4. GLOBAL reçoit ces deux références après passage dans leurs chaînes privées, compensation des retards et mélange X4. Fixer la vélocité, appliquer les niveaux et la balance une fois. À réglages constants, réutiliser les sorties locales calculées.
2. Pour chaque chaîne, une instance `FilterSlot` de `source/dsp/Filters.h` et deux `DestructionSlot` distinctes de `source/dsp/Destruction.h`. Préparer par `configure` et `reset`, graines par emplacement, qualité et fréquence fixées. Appeler `process` sur une copie stéréo avec le tableau de paramètres privé et les indices de type WT, FM ou GL appropriés. Reproduire `FilterContext` et `DestructionContext`, hauteur, état de la voix, excitation seulement au front prévu, ordre PRE/POST et mode de réinjection. Conserver les quatre couples, la même échelle et les mêmes couleurs que pour les prises réelles.
3. Hypothèse de travail à 48 kHz, 16 384 dates de préparation puis 4 096 utiles, avec marge de retard, au plus deux calculs par seconde en édition. Les deux destructions peuvent chacune retarder de 4 096 dates. Le tampon stéréo D2 réserve à lui seul 8 × (plafond de 2,05 × fréquence + 8) octets par emplacement, soit 0,79 Mo à 48 kHz. Avec N2, S2 et le filtre, ordre de grandeur des grands tableaux seuls, 3,9 Mo par chaîne à 48 kHz ou 8,7 Mo à 192 kHz. Mesurer aussi les temporaires. Calculer en série pour limiter la mémoire.
4. Un tampon de plus de deux secondes, une queue longue, une capture D2/S2, un gel ou une excitation manuelle du morceau ne se déduisent pas d’une note témoin. En cas de gel sans matière connue, déclarer la trace indisponible. Ne jamais charger une capture du propriétaire dans cette démonstration.

**Essai.** Sur les trois chaînes, types éteints puis chaque famille, PRE/POST, impulsion stéréo, N1, S2 de 512 à 4 096, D2 et gel. Vérifier les quatre sorties contre les étapes du témoin indépendant, leur ordre, retard, couleur et identité entre tailles. Pour l’aperçu, comparer la dernière sortie à `ProcessingChain::process` sur la même entrée synthétique et les mêmes états initiaux. Pour la prise réelle, inclure une queue après relâchement et un gel du scénario de test.

### E4 · Son des enveloppes — impossible pour les cinq, 6–10 h pour AMP et les repères

On peut montrer ce que l’enveloppe AMP fait au volume avant les effets et où en sont les quatre autres enveloppes.

**Limite et prise.** `updateSources` avance les cinq enveloppes. Seule AMP multiplie directement les voix dans `tick` avec la vélocité. Les autres peuvent modifier la hauteur, plusieurs destinations ou aucune. Il n’existe pas de son propre à chacune. Pour AMP, prendre WT mono et FM stéréo avant et après le gain, enveloppe et facteur de vélocité, huit nombres par date, 1 Mio. Pour une autre enveloppe, relever sa valeur et dater les notes, avec indication des destinations, sans attribution de son.

**Essai.** Comparer les six signaux et le produit gain/vélocité avant les effets, tester relâchement avec queue, absence et pluralité de liaisons. **Aperçu, 3–5 h.** `Envelope` de `source/dsp/ModSources.h` sur note tenue puis relâchée et sinus de 220 Hz. L’illustration de volume n’explique ni une variation de hauteur ni une interaction de destinations.

### L4 · Départ du LFO — moyen, 4–7 h

La courbe de quatre secondes commence à la vraie relance du LFO et montre le délai puis la montée réellement appliqués.

**Prise.** Dater les déclenchements de `triggerVoice` et `processChunk`, puis relever la sortie de `Lfo::next` après application éventuelle de `LfoShaper::process` dans `updateSources`. Dans `source/dsp/ModSources.h`, rendre observable le gain de montée et l’état de maintien sans avancer la simulation. Deux nombres par date pour le LFO sélectionné, 256 Kio, plus événements. Conserver la date du dernier déclenchement dans la voix si déjà disponible, sinon attendre une relance observée. Le transport peut fixer la phase indépendamment du départ du profil.

**Essai.** NOTE, lecture du transport, legato sans relance, deux fronts dans un bloc, boucle, délai, montée, lissage et cycle unique. Vérifier la première date et les valeurs jusqu’au maintien. **Aperçu, 2–4 h.** `Lfo`, `LfoCurve` et `LfoShaper` privés, déclenchement à zéro et tempo fixe pendant quatre secondes. Aucune entrée audio, aucune connaissance de l’ancienne phase ni du dernier maintien.

### R2 · Tirages — léger, 3–5 h

On retrouve les changements de valeur des deux générateurs à leur vraie date, même entre deux images.

**Prise.** Dans `source/dsp/ModSources.h`, `RandomSource::init` et `next`, exposer sans tirer de nombre supplémentaire le couple courant et cible ainsi que le franchissement de période. `updateSources` date le changement après le calcul de la sortie courante. Deux états initiaux à la demande puis un événement par renouvellement ou remise à zéro. À 100 Hz par générateur, jusqu’à 800 renouvellements en quatre secondes, 25 600 octets à 32 octets l’unité, hors relances. Contrôle du franchissement par échantillon, écritures rares. Le flux donne les tirages, la courbe lissée exacte entre eux demanderait aussi l’avancement de phase.

**Essai.** Graines fixes, deux vitesses maximales, changements de vitesse, réinitialisation et saturation de file. Comparer les cibles et dates à la suite de référence, y compris les changements après le dernier échantillon du bloc. **Aperçu, 1–2 h.** Deux `RandomSource` privés, graines fixes, sans entrée audio. Valeurs tenues et lissées d’exemple, autres tirages que ceux du morceau.

### R4 · Papillon du chaos — moyen, 3–5 h

Le point suit les deux coordonnées réellement parcourues par le générateur pendant les quatre dernières secondes observées.

**Prise.** `Chaos::next` dans `source/dsp/ModSources.h` intègre Lorenz et ne renvoie que x divisé par 20 et borné. Prévoir un accès en lecture aux x et z internes après intégration et éventuelle remise à zéro dans `updateSources`. Deux écritures par date, 256 Kio. Ne jamais associer le x d’une date au z d’une autre.

**Essai.** Graine fixe, variation de vitesse, réinitialisation et réduction graphique de la trajectoire. Contrôler les couples bruts et leur ordre avant projection. **Aperçu, 2–3 h.** `Chaos::reset` puis `next` avec vitesse fixe, sans onde. Série temporelle possible. **Papillon impossible via la seule classe publique** car z reste privé. Réécrire les équations produirait un autre trajet, exclu de ce prix.

### R6 · Entrée des trois suiveurs — moyen, 4–7 h

Chaque courbe superpose le son que le suiveur reçoit et le niveau qu’il en tire.

**Prise.** Dans `tick`, conserver la demi-somme des deux canaux avant la valeur absolue de `Follower::process` et son niveau juste après. WT et FM se prennent après alignement local, GLOBAL après le retard complémentaire. Six écritures par date, 768 Kio. Distinguer le niveau calculé à cette date de son utilisation par `updateSources` au tour suivant.

**Essai.** Impulsion, canaux opposés puis identiques, attaque, relâchement et retards différents. En opposition exacte, l’entrée doit s’annuler même avec deux canaux forts. **Aperçu, 2–4 h.** Trois `Follower` privés de `source/dsp/ModSources.h` alimentés par salves de sinus à paliers connus ou par les références P3. Aucune information sur les crêtes, queues et oppositions de phase du morceau.

### M4 · Effet d’une liaison de MATRIX — lourd, 16–26 h

On compare pendant quatre secondes le même réglage avec toutes ses liaisons et avec la seule ligne choisie désactivée.

**Prise.** Dans `source/engine/ModRuntime.h` et `ModRuntime.cpp`, préparer hors audio par `compileModMatrix` une deuxième matrice neutralisant le seul identifiant choisi. La faire traiter dans une version indépendante comme pour X2. Relever les deux valeurs de destination après `evaluateModulation` et `finalize`, y compris rampes, macros, Via, limites et transition TENSOR. Deux nombres par date, 256 Kio, plus une instance et un rendu complet. Changement de ligne ou de destination ⇒ recommencer à une origine commune. Les quatre secondes précèdent l’image seulement une fois la comparaison réellement observée.

Soustraire la contribution après saturation perd l’excédent. Refaire la somme dans l’ordre des 64 lignes avec sources figées néglige les retours des suiveurs et les états de modulation futurs. Ces raccourcis ne prouvent pas le résultat demandé.

**Essai.** Même cible pour plusieurs lignes, saturation, macro, Via, lissage, TENSOR ON/OFF et interaction avec un suiveur. Comparer aux deux rendus indépendants depuis le même départ et exiger l’identité quand la ligne est sans effet. **Aperçu, 5–8 h.** Deux `Engine` privés et `setModMatrixImmediate`, même note et même transport de quatre secondes. Relever `effective` par bloc pour les indices valides, la base stabilisée si réellement non modulée. Ni état de jeu antérieur ni série continue exacte. La comparaison BASE/EFF de M1 retire toutes les modulations ensemble.

## 4. Barrières à écrire avant toute mesure

Ces conditions sont cumulatives pour chaque fiche et chaque envoi. Un écart interdit de déclarer l’option conforme.

1. **Son.** Rendre le même scénario avec `d1f7f359` et le candidat sur le Mac, mêmes réglages de compilation, fréquences, qualités, tailles et découpes de blocs, notes, automations, graines, banques, TENSOR et captures de test. Comparer chaque échantillon des deux canaux au bit près, demande éteinte, allumée, changement de page en lecture, fermeture et lecteur saturé, queues comprises. Conserver la première divergence. Même obligation pour les aperçus lancés à répétition.
2. **Compatibilité.** Comparer format d’état, réouverture et aller-retour des mêmes morceaux et préréglages, identité du registre des 782 paramètres, numéros, ordre, noms, valeurs par défaut, plages, automatisation et rappel. Aucune donnée d’affichage dans le morceau ou l’historique d’annulation. Le renommage N reste un envoi isolé avec sa double vérification propre.
3. **Temps réel.** Compter allocations, libérations et acquisitions de verrou sur le fil audio, résultat exigé zéro. Contrôler les atomiques, la durée de vie des références, la fermeture concurrente, les pertes et les réouvertures. Vérifier que les compteurs d’écriture et de second rendu cessent après la prise en compte de la fermeture. Mesurer mémoire réservée et pic réel par instance. Conserver les contrôles historiques et les preuves de lecture seule de A0.
4. **Justesse des vues.** Écrire les témoins indépendants de chaque fiche avant instrumentation. Comparer les valeurs brutes datées avant toute réduction en pixels, en vérifiant aussi le silence, les paquets incomplets, les états inconnus et le passage d’une instance à l’autre. Pour les démonstrations, confronter le résultat à la référence synthétique et vérifier l’absence de confusion avec le son joué. L’appréciation dans Reason revient au propriétaire.
5. **Charge.** Passage Mac complet selon [AGENTS.md](../../AGENTS.md) et [méthode TENSOR](../TENSOR/T5-MESURE-CPU.md) inchangée. Garder les campagnes historiques. Ajouter des comparaisons appariées à référence fixe, fermé, chaque demande active puis scénario de pointe, y compris en présence des aperçus. Sept paires alternées, 256 blocs de chauffe, 2 048 mesurés. Sur la médiane des écarts avant arrondi, limites médiane et 95e centile de +0,5 et +1 point à vide, +2 et +5 en charge. Conserver précision, premier essai valide définitif, six essais maximum pour imprécision, durée limite et témoin négatif. Aucun dépassement valide effacé, aucune mesure non concluante admise. Aucun changement de `tests/known_failures.txt`.

**Risque des comparaisons parallèles.** À 96 kHz et 64 échantillons, le bloc dure 666,67 µs. En charge, +2 points donnent 13,33 µs et +5 donnent 33,33 µs. Sur [le relevé T5b](../TENSOR/PASSAGES-MAC/3399766d-1/cpu.txt), T2-CPU-01, CrossMetal en charge, premier essai, la médiane des références vaut 3,675 points, soit 24,50 µs, et celle des 95es centiles 4,11885 points, soit 27,459 µs. Un second rendu du même ordre dépasserait à lui seul la marge médiane. C’est une alerte tirée d’une autre campagne. Seule une mesure U1 pourrait conclure.

Par moteur supplémentaire, les grands tableaux des trois chaînes et six tampons de capture représentent à eux seuls environ 16 à 17 Mo à 48 kHz et 45 Mo à 192 kHz. Prévoir de vérifier une enveloppe de 48 et 96 Mio respectivement, hors banques et captures externes, sans garantie de plafond. Une seule comparaison active à la fois. Pour les aperçus X2 et M4, exécuter les deux lectures successivement hors audio en réutilisant la mémoire après réinitialisation et en conservant la première trace. Si le calcul parallèle en jeu échoue aux contrôles, revenir pour décision avec le relevé. Un rendu différé sur une autre tâche exigerait un nouveau plan de transmission des commandes et une nouvelle preuve de synchronisme.

## 5. Envois isolés et coût complet

**Proposition avant A0, uniquement après autorisation explicite.** Conserver A0 à A7 dans l’ordre choisi. Les relevés du moteur seraient livrés avec leur banc propre, sans commande ni page nouvelle. L’intégration graphique et sa recette restent sur la page concernée. Le prix de la colonne moteur comprend la préparation des données pour le lecteur. Dans le calendrier, ce travail est imputé au lot moteur et la mise à l’écran à la page. Pour un choix à la carte, recalculer la part commune des bancs et des passages avant engagement.

- **Moteur 1, 33–54 h.** W6, Z3 et R2, 8–13 h, puis X4, P3, L4, R4 et R6, 25–41 h. Un seul envoi pour les huit observations. Risques principaux, visibilité, changement de banque, alignement des retards et pertes de données. Le premier essai à mener après accord serait P3, le plus gros flux et la demande explicite du propriétaire.
- **Moteur 2 facultatif, 60–95 h.** Z5, T2 et E4 partiels, 22–35 h, et X2 et M4 sous condition, 38–60 h. Établir la preuve de charge d’abord sur copie. Arrêt si l’origine commune ou la charge échoue. Aucun envoi partiel décidé d’office. L’historique non observé, les cinq ondes distinctes de Z ou d’accord et l’attribution d’un son unique à chaque enveloppe resteraient impossibles.
- **À chaque lot moteur**, accord préalable sur les fichiers et les critères, rapport distinct, comparaison avec `d1f7f359` et avec le lot précédent, passage Mac conforme, nouvelle référence soumise au propriétaire. Après validation, nouveau paragraphe du [verrou](../V1-DSP-FINAL-LOCK.md) (§ 13 puis § 14 si disponibles) et entrée dans les [amendements](../V1-DSP-LOCK-AMENDEMENTS.md). Aucune autorisation implicite pour le suivant. L’envoi N reste indépendant, avec le prochain numéro libre. Les variantes sans prises moteur conservent uniquement l’exception de noms prévue pour N.

**Calcul.** Le [plan A](U1-PLAN.md) ne ventilait pas les illustrations à l’heure. J’estime leur part remplaçable à 7–11 h en W, 1–2 en C, 0 en P, 3–6 en M et 1–2 en X. En associant scénario court à court et long à long, 109 − 12 = 97 h et 153 − 21 = 132 h de travail commun. Les économies supposent que le travail remplacé n’a pas commencé. Le lecteur, les écrans et leurs essais ne sont comptés qu’une fois.

| Variante | Calcul par bornes | Portée |
|---|---|---|
| A initial, repère historique | 109–153 h | Solutions simples du premier plan, insuffisantes pour les courbes P3 |
| Aperçus seuls | 97 + 41 à 132 + 70 = **138–202 h** | Douze démonstrations et une vue partielle de R4. P3 sur référence |
| **Huit mesures et cinq aperçus** | 97 + 33 + 23 à 132 + 54 + 38 = **153–224 h** | Moteur 1 et démonstrations Z5, T2, X2, E4, M4. P3 sur le son joué |
| Deux envois moteur | 97 + 93 à 132 + 149 = **190–281 h** | Huit observations, trois vues partielles, deux comparaisons sous condition. Aucune démonstration de remplacement comprise en cas d’échec |

## 6. Calendrier en jours

Les heures comptent mon travail de préparation, de réalisation et de contrôle, le passage complet sur le Mac avec relevé et rapport, et une séance courte dans Reason par étape de A. Hypothèse incluse par envoi de A, environ 30 à 60 min pour le passage et ses preuves, 30 à 60 min de recette avec le propriétaire, le reste pour réaliser et vérifier. Les lots moteur comprennent leurs passages et la comparaison de référence. Le propriétaire n’a pas à être présent pendant toutes ces heures. Les attentes supplémentaires de décision, d’installation, de dessin ou de diagnostic après refus peuvent prolonger le calendrier.

**Repères réels, heure de Paris.** Les horodatages Git bornent du temps écoulé, avec les pauses entre deux envois. Ils ne mesurent pas les heures travaillées.

- [T5](../TENSOR/T5-PLAN.md), 14–20 h prévues initialement avec CI. Du relevé `2a3b6b91` du 15 décembre à 23 h 28 au `96b36a4b` du 16 à 8 h 30, environ **9 h 02** pour sept envois, dont une longue interruption avant le sixième. Relevés intermédiaires à 23 h 51, 0 h 15, 0 h 40, 2 h 04, 2 h 31 et 8 h 10. Les vérifications avaient entre-temps basculé sur le Mac.
- [T5b](../TENSOR/T5B-PLAN.md), 8–12 h prévues. Du feu vert `6ec0d331` le 16 à 11 h au `e46967e5` à 16 h 20, environ **5 h 20**, dont le diagnostic du deuxième envoi. [Registre du Mac](../TENSOR/PASSAGES-MAC/REGISTRE.md), 13 passages de 733 à 1 101 s, dont trois refus, soit environ 12 à 18 min par exécution seule.
- T6, du `384a6aae` du 17 à 21 h 09 au `ea6b4810` à 21 h 44, environ **35 min** entre consigne et rapport de la recette Reason. Cette durée sert de repère pour les séances courtes.

**Conversion prudente.** À raison d’une plage comparable à T5 ou T5b par jour de calendrier, compter 8 à 16 heures de devis absorbées par jour, du bas de T5b à une valeur intérieure à T5. Je réduis la borne haute de 20 à 16 pour les dessins et les contrôles croisés de U1. Cette hypothèse suppose une disponibilité quotidienne et des envois qui peuvent se suivre le même jour. Diviser le bas par 16 et le haut par 8, arrondir au jour supérieur. Calculer le total sur les heures cumulées pour éviter de compter plusieurs fois la même journée. Deux précédents seulement, aucune date garantie.

| Envoi | A initial | Aperçus seuls | Huit mesures et cinq aperçus | Deux lots moteur |
|---|---:|---:|---:|---:|
| Moteur 1 | — | — | 33–54 h · 3–7 j | 33–54 h · 3–7 j |
| Moteur 2 | — | — | — | 60–95 h · 4–12 j |
| A0 · R · Preuves | 8–12 h · 1–2 j | 8–12 h · 1–2 j | 8–12 h · 1–2 j | 8–12 h · 1–2 j |
| A1 · N · Noms | 6–9 h · 1–2 j | 6–9 h · 1–2 j | 6–9 h · 1–2 j | 6–9 h · 1–2 j |
| A2 · W · WAVETABLE | 16–22 h · 1–3 j | 20–30 h · 2–4 j | 18–26 h · 2–4 j | 9–11 h · 1–2 j |
| A3 · F · FM | 15–21 h · 1–3 j | 15–21 h · 1–3 j | 15–21 h · 1–3 j | 15–21 h · 1–3 j |
| A4 · C · CROSS | 12–17 h · 1–3 j | 19–29 h · 2–4 j | 17–25 h · 2–4 j | 11–15 h · 1–2 j |
| A5 · P · PROCESS | 16–23 h · 1–3 j | 23–34 h · 2–5 j | 16–23 h · 1–3 j | 16–23 h · 1–3 j |
| A6 · M · MODULATION | 15–21 h · 1–3 j | 22–33 h · 2–5 j | 15–20 h · 1–3 j | 12–15 h · 1–2 j |
| A7 · X · MATRIX | 21–28 h · 2–4 j | 25–34 h · 2–5 j | 25–34 h · 2–5 j | 20–26 h · 2–4 j |
| **Total** | 109–153 h · 7–20 j | 138–202 h · 9–26 j | 153–224 h · 10–28 j | 190–281 h · 12–36 j |

## 7. Choix proposés après relecture

Ces questions portent sur la préparation du travail. Le feu vert pour coder reste distinct.

1. Pour W6, Z3, X4, P3, L4, R2, R4 et R6, retenir les huit observations du jeu, les seuls aperçus ou une sélection au cas par cas ? Je recommande les huit observations, dont les courbes réelles de PROCESS.
2. Pour Z5, T2 et E4, préférer des étapes illustrées sur une note témoin ou les seules prises réellement disponibles ? Je recommande les illustrations identifiées, afin de garder la lecture des dessins.
3. Pour X2 et M4, choisir des lectures de démonstration ou réserver une tentative de comparaison en jeu avec départ commun et contrôle de charge ? Je recommande les démonstrations.

Les questions closes, dont SUITE, les noms et le découpage A, restent closes. Les dessins manquants reviennent à Claude selon la [relecture](U1-PLAN-RELECTURE.md). Les choix propres aux pages restent réservés à leur étape. Ni les dessins ni les décisions n’ont été modifiés dans cette étude.

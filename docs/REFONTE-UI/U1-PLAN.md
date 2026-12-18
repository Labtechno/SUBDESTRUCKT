# U1 — Plan de codage de SOUND DESIGN
> 18 décembre 2026, 8 h 23 — Planches PROCESS validées, 20 références, « MORE · {type} », 868 éléments placés sur 878.<br>
> 8 h 49 — Découpage A retenu, page par page en huit envois.<br>
> 8 h 49 — [Étude chiffrée du moteur](U1-ETUDE-MOTEUR.md) demandée. Aucun feu vert pour coder.<br>
> 10 h 28 — Huit prises réelles dans le [lot moteur 1](U1-MOTEUR1-DOSSIER.md) avant A0, trois illustrations Z5/T2/E4 et deux démonstrations X2/M4. Les données de l’étude remplacent les replis proposés au § 2.<br>
> 11 h 36 — Neuf compléments décidés, [23 références, 870 unités placées et 8 touches ou bascules retirées](U1-PLAN/INVENTAIRE.md) sur 878. Aucun accès sans décision. Sept raccourcis supplémentaires retirés hors décompte. U1-INV-01 suit les 75 familles à jour.<br>
> 11 h 38 — [Périmètre révisé](U1-PLAN/FICHIERS.md), [contrôles](U1-PLAN/CONTROLES.md) et [textes](U1-PLAN/TEXTES.md) applicables aux pages. FULL CHAIN porte SOUND DESIGN à 85 contextes et le total à 103. Minimum de fenêtre 1 440 × 900 pour tout le plugin, maximum inchangé. Les anciennes propositions de fenêtre réduite sont caduques.<br>
> Ces lignes et les annexes actualisées priment sur le plan initial conservé ci-dessous, y compris les décomptes, les réserves sur les dessins et les questions. Seules les [19 questions par envoi](U1-PLAN/QUESTIONS.md) restent à présenter. Autorisation documentaire uniquement. Le code du lot moteur attend l’accord du propriétaire.

18 décembre 2026 · Branche `feature/arch-g4-full-development` · Base documentaire `62238a5f` (complément de `28bd2f09`) · **Plan soumis à relecture, aucun code autorisé à ce stade.**

## Rapport court

Les 18 dessins validés permettent de préparer les six pages. **Trois arbitrages conditionnent le début du code.** Il faut décider quoi montrer quand le signal exact est inaccessible, compléter les dessins qui ne contiennent pas toutes les commandes et valider les adaptations strictement nécessaires des contrôles. Je conseille des envois page par page, après une preuve de lecture seule puis un envoi isolé pour les noms des enveloppes.

| Relevé documentaire | Résultat et conséquence |
|---|---|
| Contenu | **679 sur 878 placés**, dont 607 avec témoin direct ou note et 72 par capacité de gabarit à confirmer. **199 introuvables**, dont quatre touches OPTIONS déjà écartées. Il reste 195 accès à résoudre. **69 éléments dessinés nouveaux** comptés séparément. |
| Signaux et données | Sur 46 familles, **13 accessibles**, dont une sous condition, **20 calculables dans l’interface**, **13 impossibles à reproduire exactement** avec les données actuelles. Aucun prélèvement supplémentaire accepté. |
| Produit envisagé | Deux fichiers dans `source/` pour les seuls noms, zéro dans `plugin/`, 26 dans `ui/` dont un conditionnel, 29 dans `tests/`, quatre outils et un workflow. Ces plafonds et leurs conditions sont détaillés au § 8. |
| Contrôles | 109 identifiants de disposition et un de registre, plus les témoins ciblés hors décompte. 14 des 19 échecs historiques touchent U1. 22 critères U1 proposés. Aucun verdict technique nouveau. |
| Envois | A, huit envois, 109 à 153 h. B, cinq envois, 102 à 143 h. Estimations de travail avec passages Mac et séances Reason, sous réserve des validations et dessins. |

### Lecture du dossier

Ce document et ses sept annexes constituent un seul plan. Les numéros reprennent la [consigne](CONSIGNE-CODEX-U1.md).

| Point | Document de travail |
|---|---|
| 1 | [Inventaire dans les deux sens, cotes PROCESS, écarts et gestes](U1-PLAN/INVENTAIRE.md) |
| 2 | [Origine, coût, cadence et limites de chaque affichage vivant](U1-PLAN/AFFICHAGES.md) |
| 3 et 9 | [Composants, gestes, automatisation, Undo, clavier et tailles par onglet](U1-PLAN/COMPOSANTS.md) |
| 4 | [Pointillés et règles réelles du produit](U1-PLAN/PERTINENCE.md) |
| 5 et 6 | [Textes d’écran, bulles FR/EN et formulations dépendant des valeurs](U1-PLAN/TEXTES.md) |
| 7 et 8 | [Renommage, doubles empreintes et liste fermée par fichier et fonction](U1-PLAN/FICHIERS.md) |
| 10 | [Ancienne et nouvelle attente de chaque contrôle, 19 échecs et fichiers de banc](U1-PLAN/CONTROLES.md) et critères ci-dessous |
| 11 et 12 | Découpage, recette et décisions en fin de ce document |

## 1 à 9 · Conditions de réalisation

### Ce qui reste fixe

Appliquer le [cadrage](CADRAGE-2026-12-17.md), les visions et versions répertoriées dans l’inventaire, le [lexique](U1-LEXIQUE-EN.md) et les [décisions](../DA-CYBERNETIC-DAY/DECISIONS.md) des 17 et 18 décembre. Les dessins fixent l’emplacement, le lexique les textes, le produit les valeurs et interactions. Les exemples n’initialisent ni banque, ni note, ni liaison. S’il manque une place, une règle ou une traduction, obtenir le complément avant de réaliser la partie en cause.

- Conserver les adresses de WAVETABLE, FM, CROSS, PROCESS, MODULATION et MATRIX. Les cinq premières ont chacune trois sous-onglets. Les filtres, la recherche, le compteur et + ADD LINK occupent ce rang sur MATRIX. Un seul écran dans la zone haute droite de chaque onglet, une seule vue à la fois. BASE et EFF restent distincts. Aucune trajectoire dessinée ni fonction de moteur supplémentaire.
- Palette CYBERNETIC DAY, WT cyan, FM orange, CROSS violet, modulation bleue. Dans les trois chaînes seulement, FILTER `#5AA9FF`, DESTRUCT 1 `#F2B33D`, DESTRUCT 2 `#FF6FA8`. Les couleurs suivent le module lors de PRE/POST, y compris dans les trois vues validées. Aucun autre ajout de couleur. Respecter les boutons Moog, les sélecteurs B et les listes à leurs seuls emplacements dessinés.
- Même moteur, son, format d’état et automatisation que `d1f7f359`. Préserver les presets et morceaux, les 782 paramètres, les réseaux et leurs mémoires, le clic droit d’assignation et le zoom manuel. Aucun ajout à PERFORMANCE, ENGINEERING, à la barre générale, à TENSOR ou à l’installateur. Un conflit de nom dans l’aide locale d’ENGINEERING reste soumis à Q9. Impossible de poursuivre une solution qui nécessiterait un autre changement de `source/` ou un changement de `plugin/`. Dans ce cas fournir séparément coût et justification et attendre l’accord du propriétaire.

### Les dessins à compléter par Claude

1. **PROCESS.** Le contrôle porte sur les emplacements et les choix propres à chaque type dans les trois chaînes. F1, F2, N1 et D1 tiennent. S1 et N2 sont compatibles en largeur sur le papier seulement. F3, F4 Modal, Y1, D2 avec FB MODE, Y2 et S2 ne tiennent pas selon les cotes. Il manque 33 paramètres de filtres et 156 de destructions dans les variantes difficiles, dont les 18 occurrences TILT, DRIFT et SHIFT des six S2. Les [deux planches complémentaires de Claude](U1-PLAN/INVENTAIRE.md#proposition-suite-à-valider) couvrent ces variantes au moyen d’un cadre « SUITE ». Le journal confirme la demande de dessin, la vision PROCESS attend la validation. Ces propositions n’entrent donc pas dans les 18 références. Elles pourraient résoudre les 189 absences de paramètres et confirmer les 72 placements par gabarit. Reste à préciser la poignée Y2 et la largeur réduite.
2. **SIGNAL FLOW et Z.** Les trois chaînes restituent le trajet local, CROSS AUDIO le mélange. L’ensemble ne rétablit pas la lecture globale, les raccourcis des neuf types ni tous les états (AMP, balance, activité, crête et HOLD, bloc courant, transport, exécution, latence). La note de resynthèse et les restrictions d’ordre de Z restent dans le texte et la description accessible du produit, avec une visibilité qui dépend de son habillage. Le dessin ne fixe aucun emplacement pour elles. Q2 et Q3.
3. **MATRIX.** Conserver la droite V1 et la gauche V2. Mesurer les deux états à 6 et 22 lignes. La somme des sept colonnes dépasse de 2 px l’enveloppe nominale. À familles réparties comme sur V2, 21 destinations demandent déjà 442 px pour 430, 64 en demanderaient 958. La liste défilante ne résout pas le manque de place du réseau. Attendre la vue dense, les prises partagées, CARDS, le parcours d’ajout et les accès avancés avant de figer ces gestes.
4. **Textes et commandes sans exemple.** Confirmer les variantes anglaises du point 6, les messages d’absence de données, la légende de CAPTURE, la distinction de l’onde réelle et d’un aperçu. Préciser les positions d’OP superposés, les cibles de la grille, la vue CARDS de MATRIX et les cas compacts. Aucun jugement de ressemblance à la place du propriétaire.

### La première preuve à obtenir

Après accord, commencer sur l’onglet visible, sans ajouter de travail audio. Vérifier la résolution et les bords de la banque, le point de jeu, la validité et la fraîcheur de la mémoire des signaux WT/FM, la phase du LFO et les valeurs de la destination MATRIX. Comparer les demandes d’anneau avant, pendant et après. **Activer `netScopeWanted` pour U1 ajouterait deux écritures par échantillon interne.** La lecture n’est admise que si le flux est déjà alimenté indépendamment de SOUND DESIGN et valable. Le dessin ne doit jamais provoquer cette alimentation.

| Cas c du § 2 | Ce que le produit ne livre pas exactement | Proposition à examiner, sans la mettre en service |
|---|---|---|
| W6, Z3 | XY et doses Z après CROSS | Reprendre les valeurs modulées disponibles avant CROSS avec portée explicite. |
| Z5, T2 | Ondes réelles intermédiaires de Z et de TUNE & LEVEL | Aperçus de réglage vérifiables ou schéma de l’étape selon le cas. |
| X2, X4 | Même son privé d’un sens de CROSS et quatre mélanges simultanés des chaînes actuelles | Afficher ce qui est mesuré et faire valider séparément une illustration ou une projection. |
| P3 | Entrées et sorties à chaque module des trois chaînes | Conserver seulement le trajet et les mesures réellement disponibles en attendant le dessin correspondant. |
| E4, L4 | Son dans le contour d’enveloppe et repères temporels exacts de relance, DELAY et RISE du LFO | Utiliser le contour et la sortie publiés avec leurs limites, sans fabriquer de synchronisation. |
| R2, R4, R6 | Tous les tirages, trajectoire complète du chaos, sons écoutés par les suiveurs | Historique des valeurs reçues, deux tirages indépendants, tracés de sortie sans reconstruction fictive. |
| M4 | Valeur de destination si l’on retirait cette seule liaison | Comparer, si accepté, base du réglage et résultat de toutes les liaisons. Une saturation, une autre liaison ou un lissage interdit de déduire la contribution par soustraction. |

Les propositions sont des alternatives soumises à choix. Si une représentation exacte reste requise, arrêter le volet concerné. Soumettre une étude séparée avant toute extension, y compris l’augmentation du travail audio par une demande déjà disponible.

## 10 · Critères à fixer avant le premier essai

### Contrôles nouveaux

Les six contrôles **U1-VIE-01 à U1-VIE-06** sont définis dans [AFFICHAGES](U1-PLAN/AFFICHAGES.md#critères-proposés-pour-les-futurs-contrôles). Ils font partie des 22, avec les seize suivants. Chaque contrôle s’étend aux pages livrées en conservant ses témoins précédents. Déclarer avant mesure les cas, effectifs et identifiants par envoi. Un contrôle n’entre dans l’inventaire qu’avec sa première exécution réelle.

| Identifiant | Vérification et critère de succès |
|---|---|
| U1-INV-01 | Parcourir les 878 unités de l’inventaire, toutes les valeurs discrètes et les 69 nouveautés dans l’autre sens. Au terme du lot, 874 unités conservées et quatre retraits OPTIONS justifiés, sous réserve d’une autre décision explicite chiffrée. Zéro accès orphelin et zéro fonction ajoutée. Retrouver les 710 paramètres SOUND DESIGN et les 782 globaux. |
| U1-GEO-01 | Capturer les 18 références, variantes validées et 85 contextes aux dimensions du § 9. Sur 1 440 × 900 à 100 %, aucune barre de page, coordonnées des cadres et ancrages conformes aux scripts à l’arrondi du pixel logique près. Ailleurs, zéro intersection involontaire, débordement, chevauchement de cible ou coupure. Aucune réduction d’un minimum historique. |
| U1-HIT-01 | Pour chaque zone, exercer centre, bords intérieurs, limites et espaces extérieurs, avec zoom et défilement. Une action sur l’ID visé, zéro sur un voisin. Vérifier les 16 cases FM, les 35 poussoirs, les quatre leviers d’aller et le levier de la sélection retour. Toucher, tourner et abandonner séparément. |
| U1-KEY-01 | Tab puis Maj+Tab sur chaque écran, groupes et grilles au clavier, focus visible et ordonné, équivalent de réglage par les contrôles liés. Entrée et sortie des menus, champs et éditeurs sans piège, aucun arrêt invisible. Changement de contexte, fermeture et perte de capture sans geste suspendu. |
| U1-LIS-01 | Mesurer chaque chaîne dans la police, la densité et l’état réellement peints, valeur la plus longue, gras actif, indicateur, tooltip et 64 liaisons. Aucune troncature ou collision. Vérifier contraste et repères de la DA aux tailles du § 9. Faire valider au propriétaire les captures comparées à chaque maquette, indépendamment du verdict métrique. |
| U1-AUTO-01 | Pour chaque composant et chaque ID lié, enregistrer début, valeurs, fin et rappels hôte. Un couple équilibré par ID effectivement édité, deux gestes imbriqués pour P2 si les deux dimensions changent. La dernière valeur relue égale le registre. Aucun signal sur lecture, vue, sélection ou refus. Aucun discret modulable. |
| U1-UNDO-01 | Rejouer chaque famille § 3, dont changement de page au milieu d’un geste, clavier, molette, carte XY, scène, liaison et pastille. Undo puis Redo retrouvent les états attendus sans entrée double ni réordonnancement avec TENSOR. Zéro transaction pour V. Vérifier les limites de H sur le produit de référence, signaler tout écart, ne pas fabriquer un succès. |
| U1-DOT-01 | Deux témoins opposés par règle § 4, puis cas modulé, réouverture et remise en service. État dessiné, ouverture, cause et possibilité d’action conformes séparément. Aucun faux NO LINK sur AMP ni changement des paramètres au rafraîchissement. |
| U1-EN-01 | Vérifier les chaînes visibles et accessibles de toutes les vues et valeurs contre le lexique, les listes du registre et les gabarits fermés du § 6. Zéro texte de maquette, mention d’exemple, aide grise hors carte, français résiduel ou traduction improvisée. Noms fournis par l’utilisateur exclus de la traduction. |
| U1-HELP-01 | Deux générations identiques, une référence par cible prévue, FR et EN conformes à la validation, gestes réellement disponibles, aucune aide OPTIONS ou DRAG ressuscitée. Rejouer les quatre variantes et la limite de 360 px du contrôle d’aide. |
| U1-NOM-01 | Les 52 noms et quatre sources du § 7, et eux seuls dans le cœur. Deux préfixes anciens et deux nouveaux, table complète, deux générations, 782 indices et identifiants stables, mêmes identifiants VST3. Vérifier les quatre familles dans Reason et AMP inchangé. |
| U1-ETAT-01 | Aller-retour de chaque format accepté, morceau et presets du § 7, nouvelles vues ouvertes et fermées. Même état canonique et même comportement de refus, aucun champ de vue ajouté ni réécriture au simple survol. |
| U1-SON-01 | Rendus comparés bit à bit à `d1f7f359` dans le même environnement. Corpus des verrous et témoins banque, Z, réseau bouclé, CROSS, trois chaînes, enveloppes, VIA et TENSOR ON/OFF. Même graine, même ordre d’événements, 44,1/48/96 kHz et blocs de 64/256, fenêtres fermées, ouvertes et manipulées à séquence audio égale. Zéro échantillon différent sur les deux canaux. |
| U1-RT-01 | Vérifier les chemins atteints depuis le fil audio avec le banc d’allocation existant, les signaux de demande de l’interface et la comparaison des arbres. Zéro allocation, verrou, copie ou travail supplémentaire imputable aux nouvelles vues. Aucun changement de seuil CPU. Un verdict RTSan éventuel est relevé distinctement. |
| U1-COUT-01 | Sur le Mac, mêmes données et protocole historique, 3 chauffes puis 30 dessins ×1 et ×2 à 1 et 64 liaisons, banque maximale, vues au repos puis animées. Zéro invalidation inutile sur 60 rafraîchissements stables. Médiane ≤ 2 ms pour le réseau seul et les surfaces déjà soumises à 2 ms, autres plafonds historiques inchangés. Pour l’animation U1 nouvelle, préparation et dessin visibles réunis au 95e centile sous 33,33 ms à 30 Hz, pas de calcul masqué ni de croissance après saturation des tampons. Publier médiane, 95e centile, maximum, RAM et cadence par vue. |
| U1-MX-01 | 0 à 64 liaisons, 37 sources, doublons de destination, trois suiveurs, sept courbes, huit familles de sources et sept de destinations, modes, filtres, rejet du 65e ajout et budget audio de 16. Rejouer liste, séparation, câble, pastille, carte, lien vers la commande et choix Custom. Même ID révélé et sélectionné partout, aucune cible masquée ni application en double. |

### Contrôles historiques et barrière

La [liste intégrale](U1-PLAN/CONTROLES.md) distingue les **109 contrôles de disposition** des 26 fichiers de parcours, le contrôle **T5B-REG-01** du seul registre et les bancs ciblés sans ligne de résultat dans le passage témoin. Les 19 échecs sont ventilés **un par un au § G**. Neuf directs, cinq transversaux et cinq extérieurs. ENG-TEXT lit aussi ModMatrix lors de N, sans que le défaut du processeur relève de ce lot. Aucune correction n’est comptée avant observation. Les six poignées Y2 et le compteur de MODULATION, repérés dans les bancs en plus des unités de l’inventaire, demandent aussi un emplacement confirmé.

Préparer les parcours pour 85 sélections SOUND DESIGN à terme (3 + 18 + 37 + 10 + 15 + 2), 103 contextes avec les 14 autres et les quatre TENSOR. Dénominateurs transitoires calculés avant le passage selon les pages livrées. Le même rattrapage de géométrie doit aussi fonctionner dans les contrôles principaux, pas seulement dans un banc isolé. Toute adaptation déclarée et tout retrait partiel expressément décidé suivent les registres du § 8. Zéro allègement des contrôles fonctionnels ou des seuils. `tests/known_failures.txt` reste intact.

**Critère de livraison.** Toutes les vérifications nouvelles ouvertes doivent réussir, les résultats historiques hors des écarts déjà reconnus ne doivent pas régresser et chaque défaut U1 doit être examiné, même s’il est masqué par un échec global antérieur. Avant chaque envoi du produit, exécuter le passage complet sur le Mac du propriétaire et verser le relevé. En cas de passage non conforme, ne rien envoyer du produit. Après envoi sur la seule branche de développement, vérifier le démarrage de la construction pour la tête sans attendre le verdict GitHub. Le présent plan documentaire ne déclenche aucun passage Mac.

## 11 · Deux découpages au choix

Estimation de charge de travail, hors attente des réponses, dessin par Claude, extension du moteur et correction d’un défaut indépendant. Les quatre derniers passages conformes du [registre Mac](../TENSOR/PASSAGES-MAC/REGISTRE.md) ont duré 907, 897, 936 et 1 101 s. Prévoir dans **chaque** fourchette 30 à 60 min pour un passage propre, sa préparation et son relevé, davantage en cas de reprise. Les séances indiquées incluent 30 à 60 min d’essai privé dans Reason, jusqu’à 90 min pour un groupe. Ce sont des budgets prévisionnels. Aucun essai U1 n’a eu lieu.

### A · Une page à la fois, recommandé

| Envoi | Contenu et premier point de vérification | Heures avec Mac | Essai Reason après passage conforme |
|---|---|---:|---|
| A0 · R | Prouver les accès W1, W4, F8, L3 et M1 du § 2 sur copie, comparer les chemins audio et lever les impossibilités. D’abord les bancs, aucune nouvelle vue publiée tant que les écarts ne sont pas tranchés. | 8–12 | Référence sur morceau témoin et contrôle d’absence de changement à l’ouverture. |
| A1 · N | Renommage seul, double génération, rapport distinct, verrou et signatures. | 6–9 | Liste d’automatisation et réouverture d’anciens morceaux sur copie. |
| A2 · W | Navigation locale, composants partagés nécessaires et WAVETABLE. Prouver le geste couplé et le dimensionnement avant de les réutiliser. | 16–22 | Trois onglets W, banque simple et dense, écoute et Undo. |
| A3 · F | FM après W. Réseau, accord puis scène. | 15–21 | Trois onglets F, automation simultanée et retours. |
| A4 · C | CROSS après F. Distinguer une sélection, une bascule et un dosage. | 12–17 | Deux sens, valeur conservée et quatre modes audio. |
| A5 · P | PROCESS après composition du trajet et validation des dessins complets. | 16–23 | Trois chaînes, types denses, PRE/POST, niveaux, actions. |
| A6 · M | MODULATION après validation N et des positions de lecture. | 15–21 | Cinq enveloppes, quatre LFO, trois sources aléatoires et trois suiveurs. |
| A7 · X | MATRIX et retour vers chacune des pages livrées. Recette croisée et rapport de fin. | 21–28 | 64 liaisons, contrôle d’intégration de toutes les pages et sauvegarde. |
| **Total** | **8 envois** | **109–153** | Une validation courte après chaque étape. |

### B · Par groupes de pages

| Envoi | Ordre interne, mêmes conditions de sortie | Heures avec Mac | Essai Reason |
|---|---|---:|---|
| B0 | R, lecture seule et preuve de coût | 8–12 | Même témoin que A0 |
| B1 | N, renommage et rapport à part | 6–9 | Même comparaison que A1 |
| B2 | W puis F, présentation des deux moteurs | 29–41 | Questionnaires W et F réunis |
| B3 | C puis P, liaisons et chaînes | 26–37 | Questionnaires C et P réunis |
| B4 | M puis X, sources et routage, reprise de toutes les destinations | 33–44 | Questionnaires M et X et recette finale |
| **Total** | **5 envois** | **102–143** | Trois groupes après les deux étapes communes. |

Le regroupement économise trois préparations et réduit les reprises d’intégration. Je conseille A pour attribuer plus facilement un défaut d’automatisation ou de charge à la page qui l’introduit et présenter des comparaisons plus courtes au propriétaire. L’ordre ne vaut pas autorisation d’enchaîner sans décision.

**Comptes des nouveaux contrôles.** R ouvre VIE-01, VIE-02, RT-01, SON-01 et ETAT-01 sur les lectures et témoins réels, soit 5. N ajoute NOM-01, soit 6. W ajoute les onze contrôles INV, GEO, HIT, KEY, LIS, AUTO, UNDO, DOT, EN, HELP, COUT et VIE-03 et 04, soit 19. F, C et P étendent la couverture sans ajouter d’identifiant. M ajoute VIE-05, soit 20. X ajoute VIE-06 et MX-01, soit 22. Tous portent le préfixe U1. À chaque étape, élargir explicitement les témoins déjà ouverts, figer les effectifs de la couverture et garder les témoins de référence. Dans B appliquer le cumul correspondant à la dernière page du groupe.

### Recette Reason envisagée

Essai sur Mac uniquement, avec une version d’essai privée identifiée par son commit lorsqu’elle est disponible. L’installateur est hors de ce lot. Préserver les morceaux personnels et travailler sur copies. Inspection visuelle au format de référence et au format compact, écoute de la même séquence avant/après, écriture et relecture d’automation, annulation et rétablissement, enregistrement et réouverture sur copie. Captures ciblées sans données privées. Les observations objectives sont consignées séparément des réponses mot pour mot du propriétaire.

Pour chaque ligne, poser **séparément** chaque question avec les cases « Oui », « Non », « À revoir ou réécouter ». Aucune réponse suggérée pour un jugement à l’œil ou à l’oreille. Un « Non » doit être localisé par réglage, état et étape de reproduction. Lors de toute future manipulation sur Mac AZERTY, préférer clics et menus, vérifier une touche en contexte neutre avant usage et distinguer incident de commande et défaut applicatif sur preuves.

| Séance | Questions à cocher |
|---|---|
| R | Le morceau témoin vous paraît-il inchangé à l’ouverture de SOUND DESIGN ? Le son reste-t-il identique quand vous changez de page ? |
| N | Reason présente-t-il ENV 1 à 4 et AMP comme prévu ? L’automation de l’ancien morceau agit-elle sur les mêmes enveloppes ? |
| W | Les yeux du poulpe suivent-ils précisément le réglage ? Le point joué et la traînée sont-ils lisibles ? L’ordre de Z est-il compréhensible ? |
| F | Voyez-vous quel opérateur agit sur quel autre ? La scène vous permet-elle de régler niveau et panoramique comme attendu ? L’annulation retrouve-t-elle les deux réglages ? |
| C | Distinguez-vous une liaison ouverte d’une liaison qui agit ? Le poussoir sépare-t-il ouverture et dosage ? Le son revient-il avec la profondeur mémorisée ? |
| P | Retrouvez-vous tous les réglages, y compris les sept de S2 ? L’ordre du filtre est-il lisible dans chaque chaîne ? Les niveaux et la sortie correspondent-ils à l’écoute de référence ? |
| M | Les sources sans liaison sont-elles claires ? Pouvez-vous éditer l’enveloppe et la forme Custom avec précision ? Voyez-vous les dix réglages du LFO ensemble ? |
| X | Retrouvez-vous la bonne ligne à partir d’un câble ? Les longues listes restent-elles lisibles ? La courbe et l’effet annoncé sont-ils clairs ? Après réouverture, retrouvez-vous le même son et les mêmes affectations ? |

En fin de chaque page ou groupe, présenter la comparaison avec la planche validée et demander « Validez-vous cet écran ? » avec « Valider », « Demander une retouche », « Revoir dans Reason ». L’avis visuel ne remplace ni les mesures ni la décision de clôture.

## 12 · Questions au propriétaire

Ces choix sont indépendants du feu vert pour le code. **À traiter en premier**, Q1 pour le rythme de travail, A1–A12 pour la fidélité des écrans, Q2, Q3, Q11 et Q12 pour les dessins manquants. Les autres peuvent être présentés par page. Enregistrer toute décision à sa date dans le journal dès que cette écriture sera autorisée. Aucune option ci-dessous n’est prévalidée.

| Question | A | B | C |
|---|---|---|---|
| Q1. Quand souhaitez-vous essayer les nouvelles pages dans Reason ? | Après chaque page, huit envois avec les deux préalables (Recommandé) | Après chaque paire de pages, cinq envois au total | — |
| Q2. Pour garder la lecture globale, les raccourcis et les mesures de SIGNAL FLOW, que demander à Claude ? | Un dessin complet préservant tous les accès actuels (Recommandé) | Deux propositions de répartition des mêmes accès entre les écrans, à comparer avant choix | — |
| Q2b. Les deux planches PROCESS de Claude placent la fin des réglages dans « SUITE », à droite, et resserrent la carte commune du filtre pour tous les types. Quel est votre choix ? | Valider ces deux planches et la règle SUITE | Demander une retouche de la carte commune | Revoir la répartition des réglages avec Claude |
| Q2c. Où retrouver les six poignées de liaison Y2 encore utilisées sur PROCESS ? | Faire préciser leur place sur chaque variante Y2 par Claude (Recommandé) | Attendre une comparaison de deux emplacements qui conservent le glissement actuel | — |
| Q3. Où souhaitez-vous lire l’ordre réel et la restriction de resynthèse de Z ? | Dans la chaîne de TRANSFORM | Dans la carte de l’ordre | Voir d’abord les deux dessins de Claude |
| Q4. Dans la grille FM→WT, comment choisir une liaison sans l’ouvrir ni la fermer ? | Choisir par le fond de la case, garder le bouton pour ouvrir et doser (Recommandé) | Garder la sélection au clavier et demander un autre dessin de la cible à Claude | — |
| Q5. Si un opérateur est coupé par MUTE ou ENABLE, que doit faire son glissement hors des coulisses ? | Conserver ces deux commandes et régler seulement LVL/PAN, entrée audible après réactivation (Recommandé) | Réserver la scène aux opérateurs actifs et demander un dessin distinct des opérateurs coupés | — |
| Q5b. Si deux opérateurs ont exactement la même position sur la scène, comment choisir lequel déplacer ? | Faire dessiner à Claude des cibles séparées au même point de référence (Recommandé) | Renvoyer le cas superposé à un dessin de sélection par la carte de l’opérateur | — |
| Q6. Que signifie « NO LINK » pour les vignettes de modulation ? | Aucune liaison enregistrée comme source ou VIA, même les lignes OFF restent comptées (Recommandé) | Aucune liaison active comme source ou VIA | Aucune liaison en source principale seulement |
| Q6b. Quand plusieurs liaisons utilisent une source, que mettre sous sa vignette ? | Le nombre de liaisons | La première destination et le nombre d’autres liaisons | Voir les deux versions de Claude |
| Q6c. Où vérifier combien de liaisons sont utilisées sur 64 dans MODULATION, en plus du compteur de MATRIX ? | Faire compléter le dessin du LFO avec son compteur actuel (Recommandé) | Demander un emplacement commun aux trois onglets de MODULATION | — |
| Q7. Comment montrer les étapes de TUNE et les rôles d’opérateur quand aucune indication actuelle n’est univoque ? | Afficher les seuls réglages et chemins prouvés, demander les légendes manquantes à Claude (Recommandé) | Attendre une planche complète des cas ambigus avant de figer ces indications | — |
| Q7b. En mode AM avec AMOUNT à zéro, AM DIR doit-il apparaître en pointillé ? | Seulement hors AM, comme sur le dessin, en gardant la commande utilisable (Recommandé) | Aussi en AM sans profondeur possible, conformément à la pertinence du tirage, en gardant la commande utilisable | — |
| Q7c. CAPTURE conserve des données de D2 et S2 sans changer FREEZE. Que faire du texte anglais qui annonce un gel ? | Faire corriger la légende par Claude pour décrire la capture (Recommandé) | Présenter d’abord une démonstration de la capture pour choisir les mots | — |
| Q8. Après relecture, quels textes d’aide FR et EN du § 5 soumettre ensemble ? | Valider par page après correction des légendes et limites de mesure (Recommandé) | Revoir une liste complète consolidée avant toute mise en service | — |
| Q8b. Les anciens noms d’enveloppes doivent-ils subsister dans l’aide de transition ? | Garder seulement les nouveaux noms à l’écran et dans l’aide, correspondance dans la documentation (Recommandé) | Demander à Claude une aide bilingue de correspondance à valider séparément | — |
| Q8c. Les deux lignes de plage des liaisons de MATRIX figurent au lexique et tout en bas de l’exemple. Où les souhaitez-vous ? | À l’écran dans la liste | Dans l’aide de la liste | — |
| Q9. Le texte de secours d’ENGINEERING cite encore les anciens noms d’enveloppes. Autorisez-vous la seule substitution de ces noms dans ce texte et son aide ? | Oui, noms seuls sans changer la page (Recommandé) | Réserver cette occurrence au lot ENGINEERING et documenter l’exception | — |
| Q9b. Pour vérifier le renommage, acceptez-vous la double vérification des empreintes dans le générateur, le banc T5b, le passage Mac et ARCH-G4 ? | Oui, contrôler les deux versions sans changer les identifiants ni les seuils (Recommandé) | Suspendre le renommage pour une autre méthode de contrôle | — |
| Q9c. Pour les 22 critères de vérification nouveaux, acceptez-vous l’ajout progressif des résultats aux 340 actuels du banc d’interface ? | Oui, vérifier séparément chaque effectif et chaque résultat (Recommandé) | Demander un banc U1 séparé avant de coder | — |
| Q10. Sur un rotatif à crans, comment préserver l’accès historique à la liste ? | Rotation sur le corps, liste par clic droit et clavier, libellés indicatifs (Recommandé) | Faire dessiner à Claude le choix direct sur libellé et conserver aussi l’accès historique | — |
| Q10b. Faut-il reprendre sur la nouvelle carte WT les commandes secondaires du pad de PERFORMANCE qui ne sont pas dessinées ? | Garder clic de case et glissement sur la carte, commandes fines et défaut sur les boutons X et Y (Recommandé) | Demander à Claude un complément de geste et de dessin avant toute reprise supplémentaire | — |
| Q11. Quel complément pour le réseau MATRIX à 21–64 destinations et les colonnes trop larges ? | Faire dessiner les cas extrêmes et la liste corrigée par Claude avant réalisation (Recommandé) | Demander deux variantes complètes à comparer avant réalisation | — |
| Q11b. Comment rendre la séparation réseau/liste accessible au clavier ? | Même déplacement que la poignée par flèches quand elle a le focus (Recommandé) | Demander un dessin d’une autre commande accessible avant de choisir | — |
| Q12. Pour les dimensions qui ne permettent plus les deux panneaux côte à côte, quelle disposition faut-il soumettre à votre validation ? | Une pile verticale gardant l’ordre de lecture | Une version compacte maintenant l’écran en haut à droite | Comparer les deux propositions de Claude |

Les questions détaillées suivantes complètent ce tableau. Chacune propose ses propres réponses à cocher.

- [A1 à A12](U1-PLAN/AFFICHAGES.md#questions-au-propriétaire) — position et doses, étapes et règle des ratios, sources absentes, CROSS, PROCESS, enveloppes, LFO, tirages, chaos et suiveurs, comparaison MATRIX.
- [I1 à I4](U1-PLAN/INVENTAIRE.md#6-questions-complémentaires-au-propriétaire) — présentation avancée, deux parcours d’ajout, pas de VIA AMT et SMOOTH, prises partagées.
- [C1 à C5](U1-PLAN/CONTROLES.md#h--questions-de-contrôle-au-propriétaire) — MM4-05, remplacement de composants, minimum de réseau, libellé sur câble et bouton EDITER. Répondre à C5 après I1. Un changement de disposition ne retire pas un contrôle à lui seul.

**Pour Claude, avant le code.** Compléter les dessins cités aux § 1 à 9, confirmer les traductions, y compris « SUITE · {type} » si retenu, et les exemples variables manquants dans TEXTES, préciser les légendes de remplacement après les choix A, puis faire valider les compléments au propriétaire. Revoir séparément les doubles empreintes et le relevé des tests. Aucune nouvelle fonction sonore ne fait partie de cette demande.

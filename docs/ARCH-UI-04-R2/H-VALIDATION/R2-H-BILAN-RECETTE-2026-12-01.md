# R2-H — Bilan de la recette physique du 2026-12-01 (partie H-P)

Recette faite le 2026-12-01 de 19 h à 22 h 20, sur le Mac Studio M4 Max du propriétaire, dans Reason 14. Code recetté :
`04b5123`, compilé en local (`--commit=04b5123`, licence JUCE déclarée : Starter, case cochée par le propriétaire) ;
barrière des tests PASS (433 PASS, 10 échecs connus), pluginval rigueur 10 PASS, installation de la 0.5.0 réussie.
Claude a piloté le Mac (Finder, installateur, Reason, Moniteur d'activité) ; le propriétaire a collé les commandes du
Terminal (que Claude ne peut pas taper), saisi son mot de passe, écouté et jugé. Captures : [`recette-2026-12-01/`](recette-2026-12-01/).

Rien n'est déclaré validé sans le retour du propriétaire. Les décisions ci-dessous sont les siennes, cochées pendant la
recette ; aucune n'a encore été appliquée au code.

## 1. Résultats de la fiche (R, A)

| # | Résultat | Qui a jugé |
|---|---|---|
| R-01 Ancien morceau | **OK** : même son, état restauré (ARMED 1, autonomie suspendue jusqu'à AUTHORIZE) | Propriétaire (oreille) |
| R-02 Deux instances | **OK** : réglages indépendants après sauvegarde et réouverture | Claude (écran) |
| R-03 PANIC | **OK** : silence immédiat, notes suivantes jouées | Propriétaire + écran |
| R-04 Gels D2, S2, F4 | **Partiel** : D2 restauré ARMED et suspendu ; S2 et F4 non exercés | Claude (écran) |
| R-05 Export | **À trancher** : pendant l'export, « AUTHORIZED · RENDER · ARMED 1 » (le critère NC-07 dit « RENDER, jamais AUTHORIZED ») ; retour normal ensuite | Claude (écran) |
| R-06 960 × 640 | Inspector fermé : **OK**, aucun défilement. Inspector ouvert : macros, BALANCE et OUT GAIN demandent un défilement (objectif WS-P03 **non tenu**) | Claude (écran) |
| R-07 Nom de macro | **OK** : « R2H TEST » conservé au rechargement | Claude (écran) |
| R-08 Zooms 75 / 100 / 150 % | **OK** : rien de superposé ; PANIC et crête toujours visibles (barre non zoomée, conforme) ; défilement à 150 % | Claude (écran) |
| R-09 VoiceOver | **Pas fait** | — |
| R-10 Temps de dessin du réseau | FM 0,74 ms max, CROSS 0,62 ms (cible 2 ms) ; la fin de la ligne (MODULATION) est **coupée** à l'écran | Claude (écran) |
| R-11 Flux réactif | **OK** : fluide ; s'arrête en mode OFF | Propriétaire + écran |
| R-12 CPU | Reason 84 à 110 % éditeur fermé, 127 à 133 % ouvert, ~110 % refermé (CPU du processus, faute de lecture chiffrée du DSP de Reason) | Claude (Moniteur d'activité) |
| R-13 Fluidité | MODULATION et redimensionnement fluides ; contour du cadre actif **en retard** (voir INC-13) | Propriétaire |
| R-14 Mémoire | 1,66 Go éditeur fermé, 1,68 Go ouvert | Claude (Moniteur d'activité) |
| A-01 Identité | « Cohérent mais pauvre » | Propriétaire |
| A-02 à A-09, A-11 | **OK** | Propriétaire |
| A-10 ENGINEERING | « Trop technique » | Propriétaire |
| M-01 Mesure GC-01 sur le Mac | **Faite** le 2026-12-01 (22 h 51, ~25 min, kit sur `2d5baf7`, code identique à `04b5123`) : voir §5 | Kit automatique |

## 2. Les 21 points relevés par le propriétaire, par catégorie (et la recette du moteur restante, catégorie G)

Nature : **Défaut** = le code ne fait pas ce que la spécification prévoit ; **Conception** = le code suit la
spécification, mais le résultat ne convient pas au propriétaire, qui a décidé du changement.

### Catégorie A — Défauts à corriger

| # | Constat | Correction |
|---|---|---|
| INC-04 | Étiquettes du réseau FM / CROSS illisibles (9 px, abrégées, recouvertes par les ronds) | Étiquettes lisibles et explicites (« OP2 → OP1 »), sans chevauchement |
| INC-11 (a) | Les bulles d'aide coupent leur texte | Bulle à la taille du texte |
| INC-16 (a) | Étiquettes de l'enveloppe qui se chevauchent ; point de départ caché par le titre | Étiquettes et points lisibles |
| R-10 | Ligne « Network view » coupée dans DIAGNOSTICS | Ligne entière ou sur deux lignes |
| R-06 | WS-P03 non tenu sur le Mac (Inspector ouvert à 960 × 640) | Réglé par INC-01 (Inspector fermé par défaut) et la nouvelle PERFORMANCE |
| R-05 | « AUTHORIZED · RENDER » pendant l'export | **Arbitrage du propriétaire** : écart à corriger, ou lecture du critère à préciser |

### Catégorie B — Doublons et place perdue dans PERFORMANCE

| # | Constat | Décision du propriétaire |
|---|---|---|
| INC-01 | Inspector : colonne entière, peu claire, lignes de développeur | **Fermé par défaut**, ouvert au besoin (bouton INSPECTOR) |
| INC-02 | Afficheur XY en double (WAVETABLE et MONITOR) | Onglet XY **retiré** du MONITOR |
| INC-03 | Réseau FM / CROSS en double (cadre FM et MONITOR) | Onglet NETWORK **retiré** du MONITOR |
| INC-06 | Cadre BALANCE presque vide | Place rendue pour **agrandir le réseau** (sur maquette) |
| INC-07 | Cadre MACROS trop grand, deux noms par macro | **Compacté**, un seul nom (sur maquette) |
| INC-08 | Gros boutons NEXUS XL ; texte technique sous FM INDEX | **NEXUS S** pour WT X, Y, Z et FM INDEX (nouvel arbitrage du Design System R1) ; texte technique **retiré** |
| INC-09 | AUTONOMOUS STATES fait doublon avec la barre | **Retiré** de PERFORMANCE (détail dans DIAGNOSTICS ; AUTHORIZE reste toujours visible dans la barre) |
| INC-12 | PEAK en double dans OUTPUT ; compteurs techniques | PEAK et compteurs **retirés** d'OUTPUT (OUT GAIN seul) |

### Catégorie C — Afficheurs qui ressemblent à des commandes, interaction manquante

| # | Constat | Décision du propriétaire |
|---|---|---|
| INC-02 | Le point XY et la jauge Z ne se manipulent pas | XY de WAVETABLE **pilotable** à la souris (même automation, même UNDO que les boutons) |
| INC-05 | Le réseau de PERFORMANCE ne réagit pas | Réseau **modifiable sur place** (sur maquette) |
| INC-15 | Le SIGNAL FLOW ne réagit pas | Clic sur FLT, DST1, DST2 = **menu du type** (même commande que le sélecteur) |
| INC-16 (b) | Enveloppe : axe non temporel, points non manipulables | **Axe en vrai temps** avec zoom, **points déplaçables**, courbe Linear / Exponential à la souris |
| INC-19 | Réseau d'ENGINEERING incompréhensible | **Tirer d'un opérateur à l'autre** pour relier, **profondeur sur la flèche**, **moins de jargon** |

### Catégorie D — Lisibilité, compréhension, stabilité

| # | Constat | Décision du propriétaire |
|---|---|---|
| INC-10 | Chiffres en dB illisibles (30 fois par seconde) | **Maintien de crête** (~1,5 s, clic pour remettre à zéro, mention HOLD) sur tous les afficheurs dB |
| INC-11 (b) | Bulles d'aide techniques (noms internes) | **Nom + phrase + gestes** ; langue des bulles **français ou anglais** (commandes en anglais), choisie dans **l'installateur** et modifiable dans ENGINEERING |
| INC-13 | Les colonnes de SOUND DESIGN bougent sous la souris, avec retard | Élargissement **au survol, immédiat, et seulement si le contenu en a besoin** ; jamais pendant un geste ; animation courte |
| INC-14 | Trop d'onglets pour peu de commandes | **Règle générale** : pas d'onglets tant que la place suffit (sections titrées) ; onglets seulement si les commandes remplissent tout (sur maquette) |
| A-10 | ENGINEERING fait « console de développeur » | Moins de jargon (INC-19, INC-20) ; règle des onglets (INC-14) |
| A-01 | Style « cohérent mais pauvre » | Richesse visuelle : ARCH-UI-05 et ARCH-UI-06 (références du 2026-12-01) |

### Catégorie E — Modulation et outils de création « à la Serum »

| # | Constat | Décision du propriétaire |
|---|---|---|
| INC-17 | LFO trop pauvres en apparence | **Aperçu de l'onde** (sur phase réelle publiée) ; **éditeur Custom toujours visible** (modifier une forme la rend Custom) |
| INC-18 | Assigner une modulation est caché (Inspector, ENGINEERING) | **Glisser-déposer** d'un LFO ou d'une enveloppe sur un bouton, **anneau de profondeur** coloré, **clic droit**, **page MATRIX** visible ; limite de 64 liaisons signalée |
| INC-20 | La matrice existe mais ne se comprend pas | Page MATRIX : **tableau façon Serum et réseau côte à côte**, synchronisés, sans noms internes |
| INC-21 | BANK LAB ressemble à Serum mais ne se comprend pas | **Vignettes** de toutes les formes avec opérations (déplacer, copier, coller, insérer, supprimer) ; **outils de dessin** sur grille |

### Catégorie F — Demandes qui touchent le moteur sonore (verrouillé)

Ces demandes exigent de modifier le moteur (DSP FINAL LOCK) et le registre des 703 paramètres. Décision du
propriétaire : **mission moteur à part**, avec son propre cahier des charges ; le verrou n'est levé que sur sa décision
explicite.

- Courbure progressive par segment d'enveloppe (attaque, décroissance, relâchement), comme Serum (le manuel de Serum 2
  confirme que ses enveloppes sont à étapes fixes avec courbure à la souris ; les points libres relèvent de ses LFO).
- Attaque à 0 ms (minimum actuel : 1 ms).
- LFO : délai, montée progressive, lissage, mode unipolaire, mode une fois.

### Catégorie G — Recette du moteur sonore non terminée (relevée par le propriétaire)

Le verrouillage du moteur (`../../V1-DSP-FINAL-LOCK.md` §2) repose sur une acceptation de risque, pas sur une réussite :

| Point | À faire | État |
|---|---|---|
| R-29 | Écoute des transformations Z : Tilt avec et sans compensation de gain, Shift | Non exécuté |
| R-30 | Écoute A/B des captures Freeze et Glitch restaurées à 44,1 / 48 / 88,2 / 96 kHz (`docs/r1-audio/`) | Non exécuté |
| B-03 | Confirmation des règles d'enveloppe (retrigger Voice / Note / Gate, boucle, synchro au tempo) | Provisoire |
| R-28 (reste) | PANIC et sauvegarde pendant un export | Couverts par tests automatiques seulement |
| R-26 (reste) | DRONE après réouverture collective d'un projet | Non consigné |

Décision du propriétaire (2026-12-01) : **séance d'écoute du moteur tout de suite après R2-H**, avant les corrections
d'interface ; elle est de toute façon préalable à toute levée du verrou pour la mission moteur.

**Séance d'écoute faite le 2026-12-01, de 22 h 20 à 23 h** (code `04b5123`, Reason 14, Mac Studio M4 Max) :

| Point | Résultat | Qui a jugé |
|---|---|---|
| R-30 (fichiers A/B) | **KO, gênant** : les trois groupes (référence 48 k ; 44,1 k et 88,2 k ; 96 k) sonnent différemment. Mesure : niveau identique à 0,07 dB près, centroïde identique, mais **grave principal déplacé** : 117 Hz (référence), 129 Hz (44,1 et 88,2 k), 94 Hz (96 k), pour une note à 110 Hz. Confirme la réserve R2-02R (a) (résolution du gel S2) : **défaut moteur, prioritaire dans la mission moteur** | Propriétaire (oreille) + mesure |
| R-30 (rechargement dans Reason à une autre fréquence) | Non fait (R-30 déjà KO) | — |
| R-29 | **OK** : transformations Z distinctes et utilisables ; Tilt sans saut de niveau ; Shift continu, sans clic ; D2 Regenerative fait entendre la réinjection (e33 / e34) | Propriétaire (oreille) |
| R-26 (reste) | **OK** : morceau rouvert, DRONE suspendu à l'ouverture, autorisé par PLAY, tient la note jouée, continue après STOP. Le DRONE ne joue qu'après une première note (il maintient la note jouée ; aucune note n'est enregistrée dans le morceau) | Propriétaire + écran |
| R-04 S2 | **OK** : rechargé ARMED 1, suspendu, autorisé par PLAY, le gel rejoue | Propriétaire + écran |
| R-04 F4 | **Non concluant** : F4 Modal et FREEZE ON reviennent après réouverture, mais aucune différence audible entre FREEZE ON et OFF dans cette configuration (entrée déjà figée par S2) ; à refaire sur un son qui bouge | Propriétaire (A/B) |
| R-28 (reste) | **Non réalisable dans Reason** : la fenêtre d'export bloque PANIC et la sauvegarde ; couvert par les tests automatiques (TA-R06, TA-R14) | — |
| B-03 | **Validé par le propriétaire** (23 h, après explication) : NOTE = relance à chaque nouvelle note ; GATE = relance seulement après relâchement de toutes les touches ; VOICE (défaut) = suit MONO (comme NOTE) ou LEGATO (comme GATE) ; LOOP et SYNC en noires. Règles définitives | Propriétaire |

**INC-22 (nouveau, à établir)** : à deux reprises, Reason a quitté **sans proposer d'enregistrer** après des réglages
faits dans l'éditeur de SUBDESTRUCKT (type de filtre, FREEZE) ; le réglage était perdu. Risque de perte de travail.
Cause à établir avant correction : SUBDESTRUCKT ne signale pas la modification à Reason, ou Reason se comporte ainsi
avec tout plugin VST3 (comparaison avec un autre plugin à faire). Fichiers de test : `~/Desktop/tests/R2H-MOTEUR-01.reason`.

## 3. Plan d'action proposé

Chaque étape suit la méthode du projet : critères enregistrés avant mesure, jamais abaissés ; maquette validée sur
capture quand la disposition change ; tests et barrière ; mesure de performance GC-01 ; **et désormais un essai en main
dans Reason par le propriétaire** avant de clore (voir la conclusion).

| Étape | Contenu | Maquette | Ordre de grandeur |
|---|---|---|---|
| 0. Clore R2-H | Arbitrer R-05 ; décider du sort de M-01 (mesure sur le Mac), R-09 (VoiceOver) et R-04 (S2, F4) ; clôture avec réserves proposée au propriétaire | — | Court |
| 0 bis. Recette du moteur | Séance d'écoute R-29, R-30, B-03, restes de R-28 et R-26 (catégorie G), préparée et pilotée par Claude, jugée par le propriétaire | — | ~1 h |
| 1. Corrections immédiates | Défauts (catégorie A), maintien de crête (INC-10), Inspector fermé par défaut (INC-01), élargissement à la demande (INC-13), bulles qui ne coupent plus (INC-11 a) | Non | Court |
| 2. Nouvelle PERFORMANCE | INC-02, 03, 05, 06, 07, 08, 09, 12 ; arbitrage du Design System R1 consigné (NEXUS S) | **Oui** | Moyen |
| 3. Nouveau SOUND DESIGN | Règle des onglets (INC-14), SIGNAL FLOW cliquable (INC-15), éditeur d'enveloppe (INC-16), LFO (INC-17) | **Oui** | Moyen |
| 4. Modulation à la Serum | INC-18, INC-19, INC-20, par étapes (glisser-déposer et anneau ; page MATRIX ; réseau) | Oui, par étape | Long |
| 5. Bulles d'aide | Échantillon français et anglais à valider, puis rédaction complète ; choix dans l'installateur (INC-11 b) | Échantillon | Moyen |
| 6. BANK LAB | Vignettes et opérations, outils de dessin (INC-21) | Oui | Moyen |
| 7. ENGINEERING | Règle des onglets et moins de jargon (A-10) | Oui | Moyen |
| 8. Mission moteur | Catégorie F, sur autorisation du propriétaire | Cahier des charges | Long |
| 9. ARCH-UI-05 et 06 | Richesse visuelle (CONCEPT-02-GLOBAL prioritaire) | Oui | Long |

Ordre retenu : 0, 0 bis (décision du propriétaire), 1, puis 2 et 3 (elles changent la disposition, à faire avant d'investir dans le détail), puis 4,
5, 6, 7 ; la mission moteur (8) peut avancer en parallèle si le propriétaire lève le verrou ; ARCH-UI-05 et 06 (9) après
la stabilisation de l'ergonomie, pour ne pas habiller une disposition qui va encore changer.

## 4. Conclusion

**Ce qui est solide.** Le socle technique tient sur la vraie machine : compilation et tests complets, pluginval à la
rigueur maximale, installation, restauration d'un morceau de la 0.4.1 au même son, deux instances indépendantes, PANIC,
export hors temps réel, flux réactif, zooms, coût de rendu des réseaux bien sous la cible de 2 ms.

**Ce qui ne va pas.** L'ergonomie n'est pas au niveau d'un instrument de production. Quatre causes reviennent :
les **doublons** qui mangent la place, les **afficheurs qui ressemblent à des commandes** sans en être, le **jargon de
développeur** (noms internes, filtres, abréviations), et des fonctions puissantes **cachées** (matrice de modulation,
éditeur Custom des LFO, réseau modifiable). Le moteur sait faire beaucoup plus que ce que l'interface laisse deviner.

**Leçon de méthode.** Les lots R2-C à R2-G ont été validés sur captures d'écran et par tests automatiques. Ces preuves
vérifient que l'interface fait ce que la spécification demande ; elles ne vérifient pas qu'un musicien la comprend.
Désormais, chaque lot qui touche l'interface se clôt aussi par **un essai en main dans Reason** par le propriétaire.

**Suite.** Proposer au propriétaire la clôture de R2-H avec réserves (étape 0), faire la séance d'écoute du moteur
(étape 0 bis), puis ouvrir le lot de corrections
immédiates (étape 1) et préparer les maquettes de PERFORMANCE et de SOUND DESIGN (étapes 2 et 3).

## 5. Mesure de vitesse sur le Mac (M-01)

Kit `tools/m3/run_m3_gc01.sh` lancé sous `caffeinate -d` ; Mac Studio M4 Max (Mac16,9), macOS 26.5.2, secteur, écran
1920 × 1080 ; cinq alternances référence 0.4.1 (`0517426`) / courant ; résultats : [`M-01-mac-studio-2026-12-01/`](M-01-mac-studio-2026-12-01/).
Portée : **complémentaire, non certifiante** (seul un M3 de base certifie, DB2-01).

**Valeurs absolues (le Mac tient les budgets) :**
- GS-01-ABS : **PASS**, rendu complet d'ENGINEERING entre 3,97 et 4,64 ms (limite 33 ms).
- GS-02 : **PASS**, 10,98 ms au p95 (limite 11,1 ms, marge faible).
- GS-06 glisser un NEXUS : **PASS**, 0,70 ms.
- Redimensionnement (information) : 16,7 ms à 1080 × 700, 16,9 ms à 1440 × 900, 37 ms à 1920 × 1200, 61 ms à
  2560 × 1440 : au-delà de 1440 × 900, un redimensionnement dépasse une image à 60 Hz.

**Comparaison à la 0.4.1 (dépassements reproductibles, tous déjà connus en réserve) :**
- GS-01 ENG-2 (MODULATION en vue réseau) : ×1,62 à ×1,67 (seuil ×1,5) — réserve ENG-2 confirmée sur le Mac.
- GS-06 à 1080 × 700 : ×1,61 — réserve GS-06 confirmée.
- GS-05 surcoût mémoire de l'éditeur : 94 → 128 Mo, ×1,35 (seuil ×1,25) — réserve EC-44 / GS-05 confirmée, plus marquée
  que sur la machine virtuelle (×1,22 à ×1,27).
- Tout le reste dans le seuil ; GS-04 et GS-07 non concluants (bruit).

**Conséquences pour la suite.** La réserve M-01 est levée (mesure faite). Les trois dépassements confirment des réserves
existantes, sans nouvelle régression. Ils pèsent sur le plan d'action : la nouvelle PERFORMANCE (réseau agrandi et
modifiable), la page MATRIX (INC-18, INC-20) et la richesse visuelle d'ARCH-UI-05 et 06 devront être conçues avec
ENG-2, GS-05 et le coût de redimensionnement en grand écran comme contraintes mesurées.

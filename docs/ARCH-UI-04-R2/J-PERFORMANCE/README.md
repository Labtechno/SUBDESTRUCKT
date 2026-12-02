# ARCH-UI-04-R2-J — Nouvelle PERFORMANCE (étape 2 du plan d'action de la recette)

Ouvert le 2026-12-02 à 8 h 00 sur la demande du propriétaire : « On verra les tests plus tard, passons à toutes les autre
modif il faut avancer ». Code de départ : `0908ac3` (lot R2-I). **Lot ouvert, non clos** : la clôture demande l'essai en
main du propriétaire dans Reason.

**État au 2026-12-02, 9 h 05** : code écrit, recette automatique passée sous Linux (293 critères, 292 PASS, 1 FAIL connu ;
sept critères RJ-* PASS). Détail, clauses remplacées et déclarations : [compte rendu](R2-J-REPORT.md).
**9 h 36** : recette macOS du code `b9d0f8e` en succès (compte rendu, section 8), avec un point à surveiller sur le coût
de dessin de PERFORMANCE en mouvement. Reste l'essai en main.

État du lot R2-I au moment de l'ouverture : essai en main fait (sept points « Ça me va ») ; deux changements décidés à
l'essai (maintien de 1 s, onglet NETWORK retiré du MONITOR) codés et envoyés (`0908ac3`) ; leur revérification en main et
le jugement d'ensemble (E-08) sont **reportés par le propriétaire** ; R2-I reste ouvert jusque-là.

## Méthode retenue pour aller vite (déclarée)

Le plan prévoyait une maquette validée sur capture avant la production. Ici la proposition est codée directement dans le
plugin et montrée par des captures du rendu réel ; le propriétaire valide sur ces captures, puis juge en main. Le risque
est de reprendre du code si la disposition est refusée ; il a été jugé acceptable parce que les décisions de la recette
fixent déjà presque tout.

## Périmètre (décisions du propriétaire à la recette du 2026-12-01, bilan R2-H)

| Point | Décision |
|---|---|
| INC-02 | Onglet XY retiré du MONITOR ; l'afficheur XY de WAVETABLE devient pilotable à la souris (même automation, même Undo que les boutons) |
| INC-03 | Onglet NETWORK retiré du MONITOR (fait dans R2-I) |
| INC-06 | Cadre BALANCE réduit ; place rendue pour agrandir le réseau |
| INC-07 | MACROS compactées, un seul nom par macro |
| INC-08 | NEXUS S pour WT X, Y, Z et FM INDEX (nouvel arbitrage du Design System R1) ; texte technique sous FM INDEX retiré |
| INC-09 | Cadre AUTONOMOUS STATES retiré de PERFORMANCE (détail dans DIAGNOSTICS ; AUTHORIZE reste visible dans la barre) |
| INC-12 | PEAK et compteurs retirés d'OUTPUT (OUT GAIN seul) |

Hors périmètre : INC-05 (réseau modifiable sur place), reporté à l'étape 4 avec le réseau d'ENGINEERING (décision
ci-dessous).

## Décisions du propriétaire dans ce lot

| Date | Question | Réponse |
|---|---|---|
| 2026-12-02, 8 h 00 | Suite à donner | « On verra les tests plus tard, passons à toutes les autre modif il faut avancer » |
| 2026-12-02, vers 8 h 20 | Disposition proposée (captures du rendu réel, 1440 × 900 et 960 × 640) | **« Oui, avec des retouches »** |
| 2026-12-02, vers 8 h 20 | INC-05, réseau modifiable dans PERFORMANCE : quand ? | **« Avec la modulation (Recommandé) »** : étape 4 |
| 2026-12-02, vers 8 h 22 | Retouches (cases cochées) | **« Afficheur XY trop étroit »** et **« Cadre BALANCE encore vide »** : XY plus large et plus carré ; BALANCE réduite à un bouton, sa place donnée aux macros |
| 2026-12-02, 8 h 58 | Demande nouvelle : SYMBIOTIC CORE réduit d'un tiers, pour préparer un graphique spectral 3D de la wavetable et un écran de la forme d'onde FM. Avis donné, quatre questions posées (quand, quelle mesure, usage de la place, date des écrans) | **« Finis ton lot en cours pour le moment, nous ferons un autre lot après car je n'ai pas fini de te donner des modifs »** ; les trois autres questions sont restées sans réponse : **rien n'est décidé**, elles seront reposées au lot suivant |
| 2026-12-02, 9 h 13 à 9 h 25 | Écran de la forme d'onde FM (pour le lot suivant). Première piste proposée (« orbite FM », onde enroulée en cercle) | **Refusée** : « ce type d'affichage reste gadget. Je veux une interprétation relativement réaliste en 2D, en lecture plus tournée vers l'oscilloscope, ce qui ne veut pas dire que je veux un oscilloscope » |
| 2026-12-02, vers 9 h 25 | Trois pistes 2D montrées (onde pliée, onde par opérateur, onde à rémanence), puis image de référence envoyée par le propriétaire (capture d'oscilloscope : une onde de repère nette, le signal modulé en nuage de traces superposées). Question : retenir ce style ? | **« Oui, ce style (Recommandé) »** : porteuse pure en trait net, son FM en nuage de traces. Source du nuage (calculé par l'interface, ou vraie mesure par le moteur) : **« À décider sur maquette »**. Précisions données : l'image montre une modulation d'amplitude, le rendu FM sera de la même famille mais pas identique ; le moteur ne publie pas le signal FM seul |
| 2026-12-02, 9 h 27 | Question du propriétaire : « en animation l'onde peut-elle tourner sur elle-même sur l'axe Y ? ». Réponse : faisable ; un tour complet en continu nuit à la lecture (onde vue par la tranche, puis à l'envers) ; un pivot partiel donne du relief au nuage si les traces anciennes sont rangées en profondeur ; toute animation permanente doit tenir le budget d'affichage et s'arrêter en REACTIVE OFF. Croquis animé montré (quatre comportements) | **« Pivot fixe + souris (Recommandé) »** : onde légèrement pivotée, tournée à la souris, double-clic pour revenir de face, aucune animation permanente. À maquetter au lot suivant |
| 2026-12-02, 9 h 31 | Demande : « j'aimerais aussi qu'elle tourne lentement en continu sur l'axe X ». Réponse : faisable ; si toute l'image tourne d'un bloc, elle est vue par la tranche puis tête en bas (onde inversée = information fausse) ; proposition du « tambour » : seul le nuage tourne, chaque trace naît de face, bascule vers l'arrière et s'efface, le repère reste fixe ; c'est une animation permanente (budget d'affichage, arrêt en REACTIVE OFF, à mesurer sur maquette). Croquis animés montrés | **« Tambour ok mais plus rapidement que l'exemple »**, puis, sur un second croquis à quatre vitesses (12 s, 6 s, 3 s, 1,5 s) : **« 2 s »** (temps qu'une trace met pour basculer et s'effacer). Cette demande remplace, pour le nuage, le « aucune animation permanente » coché à 9 h 27 ; le pivot fixe et la rotation à la souris restent |
| 2026-12-02, 9 h 38 à 9 h 48 | « Parlons du spectre 3D de la wavetable ». Erreur corrigée devant le propriétaire : l'écran ne demande aucun verrou à lever (l'interface lit déjà la banque et ses harmoniques). Montrés : pile de formes, pile d'harmoniques, puis, à sa demande (« que me proposes-tu d'original »), un « terrain » de la grille X-Y (hauteur = brillance) avec une « lame » d'harmoniques à la position courante | **« Autre chose »** : aucune de ces pistes n'est retenue ; le propriétaire doit expliquer ce qu'il attend. La question « remplacer ou non le carré XY » est restée sans réponse : **rien n'est décidé** |
| 2026-12-02, 9 h 51 à 09 h 58 | Consigne : « à toi d'être créatif, prends le temps de voir ce qui existe et/ou de trouver une nouvelle façon de faire ». Recherche faite (Serum, Vital, Waldorf Iridium, HALion, Ableton Wavetable : piles de formes, carte topographique, vue polaire, barres de spectre ; le « terrain » proposé plus tôt ressemblait à la carte de HALion). Proposition : le « prisme », l'onde décomposée en ses harmoniques rangés en profondeur (vraies sinusoïdes, amplitudes et phases de la banque) ; de face on lit l'onde, de profil le spectre ; rotation à la souris. Limites dites : 16 à 24 premiers harmoniques, WT Z absent, coût de dessin à mesurer. Croquis interactif montré | **« Oui, le prisme (Recommandé) »** : à maquetter au lot suivant avec de vraies banques. Le sort du carré XY : voir la ligne suivante |
| 2026-12-02, 10 h 01 à 10 h 06 | « Parlons du carré XY ». Première proposition : petite « carte de banque » en médaillon du prisme (cases réelles teintées selon la brillance) | **« Propose-moi autre chose »** : non retenue |
| 2026-12-02, vers 10 h 06 | Seconde proposition : faire du carré un « écran X-Y » d'oscilloscope : point = position réellement jouée (publiée par le moteur), trace rémanente du chemin parcouru sous modulation, réticule = réglage glissé à la souris, grille = cases réelles de la banque. Limites dites : position lue environ 30 fois par seconde (une modulation rapide donne un nuage de points, pas un tracé exact) ; animation tant que le son est modulé (budget d'affichage, arrêt en REACTIVE OFF). Croquis animé montré | **« Ok je valide »** : à maquetter au lot suivant. Non décidé : taille et place de cet écran par rapport au prisme |
| 2026-12-02, 10 h 18 à 10 h 22 | Demande : « ajouter plus de contrôles sur l'écran principal. Je trouve tous les potards beaucoup trop gros ». Réponse : le système graphique a déjà une taille Micro validée (64 × 74 px, 40 % de surface en moins que S 84 × 96) ; aucun composant nouveau ; précision de réglage inchangée (même course de souris) ; garde-fous dits : ne pas descendre sous Micro, libellés courts, 48 px à l'écran à 75 % de zoom, nouvel arbitrage du système graphique à juger à l'essai en main | **Taille : « Micro partout (Recommandé) »**. **Réglages à ajouter sur PERFORMANCE (quatre cases cochées) : filtres, enveloppe d'ampli, LFO, niveaux et accord.** Paramètres existants repérés : `flt.wt/fm/gl.cutoff` et `.res`, `amp.attack/decay/sustain/release`, `lfo1..4.rate`, `wt.level/coarse/fine` ; le FM n'a pas de niveau ni d'accord uniques, ils sont par opérateur (`op1..4.level/ratio/coarse/fine`) : à trancher sur maquette. Aucun paramètre nouveau, registre des 703 StableID inchangé |

## Composition

- **Grande fenêtre (WIDE, STANDARD)** : WAVETABLE (afficheur XY pilotable, X, Y, WT Z) | SYMBIOTIC CORE | colonne de droite
  sur toute la hauteur : FM (réseau agrandi, FM INDEX, FM FDBK) puis MONITOR (SCOPE, SPECTRE). Bandeau sous WAVETABLE et
  le Core : MACROS, BALANCE (un bouton), OUTPUT (OUT GAIN).
- **Petite fenêtre (COMPACT)** : WAVETABLE | Core | FM ; bandeau sur toute la largeur : MACROS, BALANCE, OUTPUT, MONITOR
  (sélecteur dans la ligne du titre).
- NEXUS S partout : WIDE et STANDARD ont désormais la même composition.

## Critères (enregistrés le 2026-12-02 à 8 h 19, avant leur mesure)

Généraux : **RJ-G01** verrou DSP (`git diff d2d08ac -- source/` vide, `plugin/` inchangé, registre intact) ; **RJ-G02**
barrière (aucun critère retiré sans clause de remplacement déclarée ici ; `known_failures` non modifié) ; **RJ-G03**
contrôle clang sans erreur ; **RJ-G04** campagne GC-01 à cinq alternances, aucun dépassement reproductible nouveau par
rapport au run 100 ; **RJ-G05** essai en main du propriétaire.

| ID | Critère | Preuve |
|---|---|---|
| RJ-LAY-01 | À 960 × 640, 1180 × 760, 1440 × 900 et 1920 × 1200 (Inspector fermé) : aucune plaque AUTONOMOUS STATES ; OUTPUT ne contient que OUT GAIN ; les plaques visibles ne se chevauchent pas et tiennent dans la vue ; aucun défilement | AUTO, éditeur réel |
| RJ-LAY-02 | WT X, WT Y, WT Z, FM INDEX et FM FDBK sont en NEXUS S à toutes les tailles ; aucun texte technique sous FM INDEX quand une route existe | AUTO |
| RJ-LAY-03 | Réseau FM de PERFORMANCE : à 1440 × 900, zone d'au moins 380 × 300 px (elle était de 256 × 250 px environ) ; à 1180 × 760 et au-delà, toutes les liaisons du patch initial et des dix topologies d'usine sont étiquetées | AUTO |
| RJ-MON-01 | MONITOR : deux modes, SCOPE et SPECTRE ; aucune vue XY ni réseau dedans ; présent aux quatre tailles | AUTO (reprend et étend RI-MON-01, qui reste produit dans la barrière) |
| RJ-XY-01 | Afficheur XY de WAVETABLE, événements souris réels : un glisser dans le plan règle WT X et WT Y en un seul geste hôte par paramètre ; un glisser sur la jauge règle WT Z ; Maj : dix fois plus fin ; double-clic : valeurs par défaut ; aucun geste laissé ouvert au masquage de la vue ni à la fermeture de l'éditeur ; le changement de disposition attend la fin du geste | AUTO |
| RJ-MAC-01 | Un seul nom par macro : le nom est affiché à la place du libellé de la commande, se renomme par double-clic, et le renommage est enregistré dans le préréglage ; aucun second libellé « M1 » à « M4 » | AUTO |
| RJ-STATE-01 | Rien n'est perdu : quand l'exécution autonome est suspendue, l'action d'autorisation est visible dans la barre à toutes les tailles ; ENGINEERING › DIAGNOSTICS donne Drone, armements et modules armés, exécution et sa source, transport, sortie, et les compteurs de sûreté (ELP, guard, limiteur) | AUTO |

Clauses d'anciens critères remplacées par les décisions ci-dessus : listées dans le compte rendu du lot au fur et à mesure
de l'adaptation des tests (chaque adaptation y est nommée, avec sa nature : clause remplacée ou mise en place).

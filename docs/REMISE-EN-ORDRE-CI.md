# Remise en ordre — phase 3 : retrouver une CI verte

Phase 3 conduite par Claude depuis le 13 décembre 2026, groupe par groupe (décisions dans
`DA-CYBERNETIC-DAY/DECISIONS.md`). Objectif de la consigne : workflow principal macOS vert de bout en bout, barrière des
résultats comprise, puis les workflows de preuves. Classement de chaque échec :

- **(a)** vraie régression du produit → correction et test ;
- **(b)** critère écrit pour l'ancienne organisation, rendu caduc par une décision citée du propriétaire → adaptation
  ou retrait déclaré ;
- **(c)** banc d'essai défaillant → correction du banc.

Aucun seuil n'est abaissé et `tests/known_failures.txt` reste intact. Chaque adaptation indique son fichier et sa raison ;
les retraits, même partiels, sont listés dans [REMISE-EN-ORDRE-RETIRED-CRITERIA.csv](REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

## Point de départ macOS

Passage R2-B2 n° 193 (`1158727`, preuves dans `ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run193-1158727/`) :
la suite wrapper ne s'arrête plus et rapporte ses 349 critères. La barrière relève **115 échecs non attendus** et un
résultat obligatoire absent (DAY-RINGS). Dernière barrière propre : passage n° 179 (`9445601`, 5–6 décembre).

| Groupe (fichier de test) | Échecs | État |
| --- | --- | --- |
| R2OTests.cpp (anneaux, MATRIX, enveloppes) | 24 | 19 corrigés, confirmés sur macOS ; 5 à établir |
| R2F03aTests.cpp (NEURAL, TABLE) | 18 | 2 corrigés (FA-COLS, FB-COLS) ; 16 retirés avec l'outil MODULATION d'ENGINEERING (choix n° 1 et réponse « Retire » à la question n° 9) |
| R2ETests.cpp (ENGINEERING) | 8 | 7 corrigés (ENG-NAV, WS-E03, WS-E07, WS-E08, SERUM-RESET ; ENG-VS et ENG-EMPTY selon les choix du 13 décembre) ; EC31-ROUTE retiré (choix n° 1 et question n° 9) |
| Ui04Tests.cpp | 6 | 5 corrigés (UI04-BIND, UI04-KEY, UI04-MULTI, UI04-UNDO ; UI04-OPS selon le choix n° 1) ; UI04-CLIP : interface, en attente (ci-dessous) |
| R2STests.cpp | 6 | 5 corrigés (S-TAB-01, S-PAINT-01, S-KEY-01 ; S-FIT-01 selon le choix n° 6 ; S-SAME-01) ; S-COST-01 : coût de dessin de l'interface, en attente (ci-dessous) |
| R2ITests.cpp | 6 | RI-NET-01 à 03 retirés (choix n° 3) ; RI-INSP-04 corrigé (choix n° 1) ; RI-HOLD-02 et RI-HOLD-05 (SIGNAL FLOW des maquettes, à établir) |
| GestureTests.cpp (bancs dynamiques ENV-11, PB-N1, PB-N2, RS-01, SD-FOCUS, SD-RESIZE ; reproductions PB-01 et PB-02 ; CORE-11, TRK-G) | 18 | 17 corrigés ; TRK-G à établir (même cause qu'UI04-CLIP) |
| R2TTests.cpp | 5 | 3 corrigés, confirmés sur macOS ; RT-MENU-01 corrigé avec le groupe R2E ; RT-SIZE-01 adapté (choix n° 4) |
| R2MTests.cpp, R2DTests.cpp | 3 chacun | corrigés, confirmés sur macOS |
| R2CTests.cpp | 3 | 2 corrigés (BAR-01, MOUNT-REL) ; BAR-R1 à établir |
| B205Tests.cpp | 3 | 1 corrigé (AX-03) ; MICRO-COLON et ENG-TEXT à arbitrer (textes français dans l'interface) |
| R2RTests.cpp | 2 | BL-GRID-01 corrigé ; BL-COST-01 à établir (coût de dessin) |
| R2PTests.cpp | 2 | RP-GEST-01 corrigé sauf un geste sur macOS (écran d'enveloppe, interface) ; RP-TXT-01 : interface, en attente |
| B206Tests.cpp | 2 | TEL-INV corrigé ; TEL-SRC adapté (choix n° 3) |
| B204Tests.cpp | 2 | à établir (B204-APPLY, M1-APPLY) |
| R2FTests.cpp | 1 | ROB-ASYNC corrigé (cas NEXUS) ; cas du menu de courbe de l'ancien outil MODULATION retiré (choix n° 1 et question n° 9) |
| R2GTests.cpp, HudTests.cpp, CoverageTests.cpp | 1 chacun | COV-R1 corrigé (dénominateurs republiés) ; RG-FLOW et HUD-CTX : interface, en attente |
| DAY-RINGS absent de la suite principale (réserve de la phase 1) | 1 | corrigé, confirmé sur macOS |

Suivi macOS (barrière d'ARCH-G4, même ensemble d'échecs que la suite R2-B2) :

| Passage | Code testé | Échecs non attendus | Constat |
| --- | --- | --- | --- |
| ARCH-G4 n° 404 | `40925f6` (groupe R2-O) | 96 | les 19 corrections R2-O passent ; étape CYBERNETIC DAY réussie |
| ARCH-G4 n° 409 et R2-B2 n° 197 | `a49af82` (R2-D, R2-M, R2-T) | 87 | les 9 corrections R2-D, R2-M et R2-T passent ; DAY-RINGS n'est plus signalé absent ; aucun échec nouveau |
| ARCH-G4 n° 410 | `d8fd409` (FA-COLS, FB-COLS) | 85 | les 2 corrections passent ; aucun échec nouveau |
| ARCH-G4 n° 411 | `b896c2d` (R2-E, RT-MENU-01) | 79 | les 6 corrections passent ; aucun échec nouveau |
| ARCH-G4 n° 412 | `7073355` (UI04) | 75 | les 4 corrections passent ; aucun échec nouveau |
| ARCH-G4 n° 413 | `3d1420d` (R2-S) | 73 | S-TAB-01, S-PAINT-01 et S-KEY-01 passent. BL-FLUID-01 apparaît : arrêts de l'interface pendant APPLY de 123, 131 et 94 ms (seuil 50 ms, trois mesures). Le même phénomène existait avant ce groupe : au n° 411, 122 puis 105 ms, rattrapé à la troisième mesure (22 ms) ; aux n° 409, 410 et 412, 23 à 30 ms. Intermittent, sans lien avec R2-S ; à suivre avec la famille des coûts de dessin (BL-COST-01) |
| ARCH-G4 n° 414 | `3a7aafc` (bancs dynamiques) | 55 | les 17 critères de GestureTests.cpp passent ; BL-FLUID-01 repasse (intermittent) ; aucun échec nouveau |
| ARCH-G4 n° 415 | `fbf4489` (R2-C) | 53 | BAR-01 et MOUNT-REL passent ; aucun échec nouveau |
| ARCH-G4 n° 416 | `fa78987` (B205) | 52 | AX-03 passe ; aucun échec nouveau |
| ARCH-G4 n° 417 | `25b2c93` (petits groupes) | 50 | BL-GRID-01 et TEL-INV passent ; ROB-ASYNC : le cas NEXUS passe, reste le menu de courbe de l'ancien outil (choix n° 1) ; RP-GEST-01 : 79 gestes sur 80, reste « écran d'enveloppe : Glisser un point : temps et niveau », non reproduit sous Linux (éditeur d'enveloppe, interface) ; aucun échec nouveau |
| ARCH-G4 n° 418 | `b98195f` (décisions, choix 2, 4 et 6) | 47 | ENG-VS, RT-SIZE-01 et S-FIT-01 passent ; aucun échec nouveau |
| ARCH-G4 n° 419 | `dd64fbd` (choix 3) | 43 | RI-NET-01 à 03 retirés, TEL-SRC passe ; nouvelle étape : FM-INTERACTIONS PASS, 40 contrôles, 0 échec ; aucun échec nouveau |
| ARCH-G4 n° 420 | `6f5c4e2` (S-SAME-01, COV-R1, partie commune du choix 1) | 38 | S-SAME-01, COV-R1, ENG-EMPTY, RI-INSP-04 et UI04-OPS passent ; FM-INTERACTIONS PASS ; aucun échec nouveau |
| ARCH-G4 n° 421 | `990f069` (retrait des tests de l'ancien outil MODULATION, rapport de phase 3) | 20 | les 17 identifiants retirés n'apparaissent plus et ROB-ASYNC passe ; inventaire cohérent (INV-01 et barrière) ; FM-INTERACTIONS PASS ; restent 19 échecs d'interface et MO3-MSG-01 ; aucun échec nouveau |
| ARCH-G4 n° 423 | `3ccaf84` (phase 4 : amendements au verrou du DSP, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01) | 20 | les trois critères de la phase 4 passent ; mêmes 20 échecs qu'au n° 421 ; aucun échec nouveau (le n° 422, documentaire, a été remplacé par le n° 423 avant de démarrer) |
| ARCH-G4 n° 424 | `6940892` (documents de la phase 4) | 20 | mêmes 20 échecs ; LOCK-ST-01, LOCK-ST-02 et LOCK-OFF-01 PASS ; aucun échec nouveau |
| ARCH-G4 n° 425 | `58d22ed` (MO3-MSG-01, amendement du verrou validé) | 19 | MO3-MSG-01 passe, AUT-07 inchangé (PASS) ; restent 19 échecs, tous d'interface ; aucun échec nouveau |
| ARCH-G4 n° 427 | `b9be9ff` (phase 5 : recette S0.1 servie depuis les fichiers du dépôt) | 19 | barrière inchangée ; job manual-playwright : les empreintes passent, le titre échoue dans 2 éditions sur 6 (campagne déjà chargée) |
| ARCH-G4 n° 428 | `14b9ee8` (titre de la recette relevé dès l'analyse de la page) | 19 | **job manual-playwright vert** (six éditions) ; barrière inchangée, aucun échec nouveau |
| ARCH-G4 n° 429 | `f5bbdbc` (documents de la phase 5) | 19 | mêmes 19 échecs qu'au n° 428 ; manual-playwright, local-build-script et RealtimeSanitizer verts ; FM-INTERACTIONS, LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 et MO3-MSG-01 PASS ; aucun échec nouveau |
| ARCH-G4 n° 430 | `c296737` (phase 6 : script d'essai, règle des preuves R2-B2, ménage, documents) | 19 | mêmes 19 échecs ; mêmes jobs verts ; aucun échec nouveau. R2-B2 n° 210, même commit : mêmes 19 échecs, MO3-MSG-01 passe ; le robot ne verse plus que 17 fichiers texte |

## Échecs traités

| Échec | Où | Classe | Cause | Traitement | Vérification |
| --- | --- | --- | --- | --- | --- |
| Arrêt de la suite wrapper sur MO-ALT-02 (code 139) | R2-B2, suite wrapper | (b) et (c) | WT X est OFF, donc verrouillé, avec la table Saw par défaut (décision du 2026-12-08 sur les potards OFF). Le test annulait sa préparation puis lisait une liste vide. | `tests/wrapper/R2OTests.cpp` (`1158727`) : table Basic, contrôle de la taille des listes, Undo seulement après un changement | macOS : PASS au passage R2-B2 n° 193, suite complète |
| DAY-WORKFLOW : « painted knob starts the host gesture » et « painted knob changes its bound parameter and closes the gesture » | ARCH-G4, étape CYBERNETIC DAY | (b) | Même cause : le geste visait WT X sous Saw, verrouillé par décision. | `tests/wrapper/DaWorkflowTests.h` (`bab6fd8`) : table Basic avant les gestes | Linux : 0 échec. macOS : étape CYBERNETIC DAY réussie (ARCH-G4 n° 404 et n° 409) |
| DAY-WORKFLOW : « new route form creates the configured route » | ARCH-G4, étape CYBERNETIC DAY | (c) | Conséquence des deux échecs précédents : l'Undo appelé après un geste sans effet défaisait une étape antérieure. | Même fichier : Undo seulement si le geste a changé la valeur | Linux : 0 échec. macOS : étape CYBERNETIC DAY réussie (ARCH-G4 n° 404 et n° 409) |
| INV-01 (inventaire des résultats) | ARCH-G4, local-build-script | (c) | Deux identifiants absents de l'inventaire | Phase 1 (`d11ec6b`) | macOS : vert au passage n° 401 |
| MX-TAB-01, MX-EDIT-01, MX-NAV-01, MX-NET-01, MO-DUP-01, MO-DUP-02, MO-LIM-01, MM3-04, MM4-05, ENV-EFF-01, ENV-PLAY-02 | R2OTests.cpp | (b) | Décision du 2026-12-07 (« Dans sound design , je veux un onglet pour la wavetable et un onglet pour la fm ») : les onglets sont WAVETABLE, FM, CROSS, PROCESS, MODULATION et MATRIX. Les tests visaient les pages par leur ancien rang et MX-TAB-01 attendait cinq onglets. | Pages retrouvées par leur nom (`SoundTabs.h`) ; MATRIX sixième onglet ; MX-NAV-01 vérifie WAVETABLE à la place d'ENGINES | Linux : PASS ; macOS : PASS (ARCH-G4 n° 404) |
| MO-RING-01, MO-RING-02, MO-ALT-01, MO-POL-01, GEST-FINE-01, MO-COL-01 | R2OTests.cpp | (b) | Décision du 2026-12-08 sur les potards OFF : avec Saw, WT X et WT Y sont OFF, donc verrouillés et sans anneaux. | Bancs R2-O sur la table Harmonic (axes X et Y disponibles) | Linux : PASS ; macOS : PASS (ARCH-G4 n° 404) |
| MO-RING-01 (b) « +1 » | R2OTests.cpp | (b) | Direction CYBERNETIC DAY validée (DA-03, DA-05) : sur les pages de travail, le peintre DAY place « +n » dans la ligne du nom de sa propre disposition. | Zone du « +n » lue dans la disposition DAY | Linux : PASS ; macOS : PASS (ARCH-G4 n° 404) |
| MO-DND-01 (a) | R2OTests.cpp | (b) | Décision du 2026-12-07 : poignées des enveloppes, LFO, Random, Chaos et Followers retirées de MODULATION. | Seules les poignées Y2 de PROCESS restent attendues ; dépôts et refus gardent les 21 sources (retrait partiel déclaré) | Linux : PASS ; macOS : PASS (ARCH-G4 n° 404) |
| PRE-DIRTY-01 (contrôle) | R2OTests.cpp | (b) | Décision du 2026-12-08 : avec le preset Init (Saw), WT X est OFF et verrouillé ; le contrôle ne pouvait plus le tourner. | Le contrôle tourne le premier bouton du produit resté manipulable, après rafraîchissement | Linux : PASS ; macOS : PASS (ARCH-G4 n° 404) |
| SD-SOLO-NAV, WS-S01, WS-S03 | R2DTests.cpp | (b) | Décision du 2026-12-07 : six pages ; elle remplace celle du 2026-12-02 (WT et FM ensemble sur ENGINES). Les tests comptaient cinq pages et visaient PROCESS et MODULATION par leur ancien rang. | Six pages ; WT vérifié sur WAVETABLE, FM sur FM, CROSS sur sa page ; pages retrouvées par leur nom | Linux : PASS ; macOS : PASS (ARCH-G4 n° 409, R2-B2 n° 197) |
| RM-TAB-01, RM-LFO-01 | R2MTests.cpp | (b) | Même décision : six pages ; le banc R2-M ouvrait PROCESS au lieu de MODULATION, où sont les aperçus des LFO. Les seize contextes de la page FM sont les liaisons de son éditeur d'interactions (maquette FM validée le 2026-12-07), sans rangée d'onglets. | Pages retrouvées par leur nom ; contextes FM exclus comme ceux de MODULATION ; la rangée d'onglets unique reste vérifiée | Linux : PASS ; macOS : PASS (ARCH-G4 n° 409, R2-B2 n° 197) |
| RM-CTL-01 | R2MTests.cpp | (b) | Décision du 2026-12-08 : 45 potards OFF sont verrouillés et ne répondent plus au geste ; l'Undo suivant défaisait une autre étape. | Un potard OFF est vérifié dans le sens de la décision (aucun geste, valeur inchangée, pas d'Undo) ; les autres gardent le critère complet | Linux : PASS ; macOS : PASS (ARCH-G4 n° 409, R2-B2 n° 197) |
| DAY-RINGS absent de la barrière | expected_results.txt, ModRingDayTests.h | (c) | Le banc ciblé SBD_DAY_MOD_RINGS_TEST n'émettait DAY-RINGS qu'en cas d'échec ; la suite principale ne l'émet jamais. L'ajout de la phase 1 suivait la consigne, mais créait un résultat obligatoire introuvable. | Le banc ciblé échoue par son code de sortie, sans identifiant ; `wrapper DAY-RINGS` retiré de l'inventaire (INV-01 reste cohérent) | Linux : banc 81 contrôles, 0 échec ; INV-01 local : cohérent ; macOS : plus signalé absent (n° 409, n° 197) |
| RT-CTL-01, RT-CTX-01 | R2TTests.cpp | (b) | Décision du 2026-12-08 : les potards et cases OFF sont verrouillés ; le test exigeait qu'ils prennent la valeur visée. | Un potard ou une case OFF est vérifié dans le sens de la décision (aucun geste, valeur inchangée, pas d'Undo) | Linux : PASS ; macOS : PASS (ARCH-G4 n° 409, R2-B2 n° 197) |
| RT-GRIP-01 | R2TTests.cpp | (b) | Décision du 2026-12-07 : les 15 poignées de MODULATION sont retirées. | Aucune poignée attendue dans SOUND DESIGN avec les types par défaut | Linux : PASS ; macOS : PASS (ARCH-G4 n° 409, R2-B2 n° 197) |
| FA-COLS, FB-COLS | R2F03aTests.cpp | (b) | Décision du 2026-12-08 (« Tous les potards off doivent être dans cette position avec impossibilité de tourner le potard ») ; règles OFF de CROSS du même jour. La profondeur d'une liaison absente (et, dans CROSS, d'une liaison vers un axe X / Y indisponible) est un potard OFF : flèches et Entrée ne la modifient plus. Le test l'exigeait pour les 16 et 39 rangées. | Une profondeur OFF est vérifiée dans le sens de la décision (liée, atteignable au clavier, aucune valeur changée, aucune saisie ouverte, état inchangé) ; critère complet pour les autres rangées | Linux : PASS (FM : 15 rangées OFF ; CROSS : 52) |
| ENG-NAV, WS-E03, WS-E07, WS-E08 | R2ETests.cpp | (b) | Décisions du 2026-12-07 : « je valide tous sauf Modulation , je me demande si il ne faudrait pas supprimer cet onglet ? c'est un doublon ave cmodulation dans sound design non ? » puis « oui ok je valide » (ENGINEERING passe à cinq onglets ; ses fonctions de modulation vont dans SOUND DESIGN › MATRIX). Depuis `c7d06a0`, la rangée a cinq pages et l'adresse d'outil 2 ouvre MATRIX ; les tests attendaient six pages. | Rangée de 5 pages ; défauts et mémoires par page relus dans la production (0, 1, 3, 4, 6 et 0, 1, 3, 9, 8) ; l'adresse 2 doit ouvrir SOUND DESIGN › MATRIX (WS-E03, WS-E07). Trajets et outils atteints par la rangée : les 9 adresses d'ENGINEERING (retrait partiel déclaré de l'adresse 2) | Linux : PASS |
| SERUM-RESET | R2ETests.cpp | (b) | Décision du 2026-12-08 : le retour au défaut est bloqué sur un potard OFF ; avec Saw, WT X, Y et Z sont OFF parmi les six premières commandes. | Critère complet sur les 6 premières commandes manipulables ; les commandes OFF rencontrées avant elles sont vérifiées dans le sens de la décision (Alt + clic, Cmd / Ctrl + clic et réglage sans effet, aucun geste ouvert) | Linux : PASS (11 potards OFF) |
| RT-MENU-01 | R2TTests.cpp | (c) | Depuis `c7d06a0` (décision du 2026-12-07 ci-dessus), l'adresse 2 d'ENGINEERING ouvre SOUND DESIGN › MATRIX ; le banc parcourait ensuite le SOUND DESIGN à la place des pages suivantes d'ENGINEERING, d'où « ENGINEERING 0 ». | Le banc revient dans l'espace parcouru ; MATRIX est parcourue avec le SOUND DESIGN | Linux : PASS (ENGINEERING 60 menus, comme avant `c7d06a0`) |
| UI04-KEY, UI04-MULTI, UI04-UNDO | Ui04Tests.cpp | (b) | Décision du 2026-12-08 (« Tous les potards off doivent être dans cette position avec impossibilité de tourner le potard ») : avec la table Saw par défaut, WT X et WT Y, visés par ces tests, sont OFF donc verrouillés. | Table Harmonic (axes X et Y disponibles) avant les gestes, comme les bancs R2-O ; critères inchangés | Linux : PASS |
| UI04-BIND | Ui04Tests.cpp | (b) | Même décision : 84 des 735 paramètres ont, dans le contexte trouvé par le test, un potard OFF (axes indisponibles avec Saw, liaisons absentes, etc.). | Un potard OFF est vérifié dans le sens de la décision (sa commande ne change ni sa valeur ni aucune autre ; alias et retour vérifiés) ; critère complet pour les autres | Linux : PASS (84 potards OFF ; UI04-ALIAS inchangé, 8 paramètres) |
| S-TAB-01, S-PAINT-01 | R2STests.cpp | (b) | Décisions du 2026-12-07 citées pour ENG-NAV : ENGINEERING passe à cinq onglets ; l'adresse 2 ouvre SOUND DESIGN › MATRIX. Les tests attendaient six onglets ; S-PAINT-01 ne trouvait plus la rangée sur la page MODULATION. Le bouton RANDOMIZE a reçu un identifiant de composant avec le Random des liaisons (décision du 2026-12-07, `8365124`), texte et action inchangés. | Rangée de 5 onglets ; l'adresse 2 doit ouvrir MATRIX ; RANDOMIZE repéré par son identifiant ; changements de page entre les 5 pages, 40 cas au lieu de 60 (retrait partiel déclaré de la page MODULATION) | Linux : PASS |
| S-KEY-01 | R2STests.cpp, `ui/EngineeringView.cpp` | (a) | Depuis l'alignement sur les maquettes (`658ad30`), la rangée PRESETS de SETUP commence plus haut que la plaque VOICE ; l'ordre de tabulation, trié par position, passait de PRESETS à VOICE puis revenait à PRESETS. | Correction du produit sans changement de disposition ni d'aspect : ordre de tabulation explicite, section par section (VOICE, TUNING, PRESETS, MIDI LEARN, CAPTURES), rangée des pages en premier | Linux : PASS |
| S-FIT-01 (aide de TUNING) | R2STests.cpp | (c) | Depuis `658ad30`, l'aide « CUSTOM uses the note offsets below. » est posée dans la plaque TUNING, entre ses commandes ; le banc comptait tout recouvrement de rectangles. | Un texte statique posé sur une plaque n'est compté que s'il couvre une commande montrée de cette plaque ; les autres paires gardent le critère | Linux : plus de chevauchement relevé ; reste le défilement de TOOLS (à arbitrer) |
| PB-01a, PB-01d, PB-01e, PB-01f, PB-01m, PB-02a à PB-02e, CORE-11, RS-01, PB-N1, PB-N2 | GestureTests.cpp | (b) | Décision du 2026-12-08 (« Tous les potards off doivent être dans cette position avec impossibilité de tourner le potard ») : les reproductions visent WT X, et l'édition de contrôle qui suit chaque coupure (une transaction Undo attendue) se fait aussi sur WT X ; avec Saw, WT X est OFF et verrouillé. | Table Harmonic (axes X et Y disponibles) posée à la préparation du banc, comme pour R2-O ; sa transaction « banque » est exclue du décompte des transactions Undo ; critères inchangés | Linux : PASS |
| ENV-11 | GestureTests.cpp | (b) | Décision du 2026-12-07 : « je ne veux de zoom auto je prefere controler le zoom manuellement pour chaque enveloppe », puis « je valide » (zoom manuel par enveloppe, « Tout voir » ponctuel). Avec la fenêtre de temps par défaut, 4 des 5 poignées du banc étaient hors de la vue (20 cas non reçus). | Le banc appuie sur « Tout voir », comme l'utilisateur, avant de saisir les poignées | Linux : PASS (25 cas) |
| SD-FOCUS, SD-RESIZE | GestureTests.cpp | (b) et (c) | Six pages (décision du 2026-12-07) ; potards OFF (décision du 2026-12-08) ; depuis l'alignement sur les maquettes (`658ad30`), les commandes rotatives ne sont plus carrées et le centre du composant tombe sur le libellé, où un appui ne règle rien. | Pages retrouvées par leur nom (WAVETABLE, FM, CROSS, PROCESS, MODULATION ; MATRIX n'a pas de commande rotative) ; première et dernière commande rotative manipulable et entièrement visible de chaque page ; appui au centre de la zone de manipulation ; SD-RESIZE ouvre PROCESS par son nom | Linux : PASS (10 commandes) |
| ENG-VS | R2ETests.cpp | (b) | Choix du propriétaire du 2026-12-13 à 14 h 23 (DECISIONS.md) : « A — Accepter le défilement sous 1440 × 900 (Recommandé) » pour FM NETWORK et CROSS NETWORK, dont la vue du réseau a grandi avec les maquettes validées le 2026-12-07 (12 cas) ; « B — Accepter le défilement de TOOLS » à 1440 × 900 (4 cas). | FM NETWORK et CROSS NETWORK suivent la règle de BANK LAB et de SETUP (défilement relevé sous 1440 × 900, critère 0 à 1440 × 900) ; défilement de TOOLS relevé à toutes les tailles (retraits partiels déclarés) | Linux : PASS (0 cas à 1440 × 900 pour les pages soumises au critère ; TOOLS : 4 cas relevés) |
| S-FIT-01 (TOOLS à 1440 × 900) | R2STests.cpp | (b) | Choix du propriétaire du 2026-12-13 à 14 h 23 : « B — Accepter le défilement de TOOLS ». TOOLS dépasse de 202 px à 1440 × 900 depuis le Random des liaisons et le Random contextuel (décisions des 2026-12-07 et 2026-12-08). | Défilement de TOOLS relevé à 1440 × 900 ; SETUP garde le critère (retrait partiel déclaré) | Linux : PASS |
| RT-SIZE-01 | R2TTests.cpp | (b) | Choix du propriétaire du 2026-12-13 à 14 h 23 : « A — Garder 240 px ». Depuis le bandeau compacté (`b962173`, 2026-12-07), PRISM et CARRIER font 240 px de haut à 1440 × 900 au lieu de 232. | Hauteur attendue 240 px, tolérance inchangée (± 2 px) | Linux : PASS (240 et 240 px) |
| RI-NET-01, RI-NET-02, RI-NET-03 | R2ITests.cpp, `tests/expected_results.txt`, ARCH-G4 | (b) | Choix du propriétaire du 2026-12-13 à 14 h 23 : « A — Retirer ces vérifications et faire lancer à leur place les tests du panneau FM (Recommandé) ». Ils mesuraient la petite vue réseau FM (`NetworkView`), qu'aucune page ne montre plus depuis le panneau FM validé le 2026-12-07. | Retrait déclaré (code et inventaire). Nouvelle étape d'ARCH-G4, « SOUND DESIGN · panneau d'interactions FM » : le banc `FmInteractionTests.h` (SBD_FM_INTERACTION_TEST) écrit une ligne RESULT FM-INTERACTIONS que la barrière juge avec les autres journaux du job | Linux : banc du panneau FM, 40 contrôles, 0 échec ; INV-01 cohérent |
| TEL-SRC | B206Tests.cpp | (b) | Même choix : le test exigeait un afficheur « network » (petite vue réseau FM). | Présence de ce type plus exigée ; sa source reste vérifiée s'il apparaît (retrait partiel déclaré) | Linux : PASS |
| S-SAME-01 | R2STests.cpp | (b) | Inventaire des commandes d'ENGINEERING figé avant R2-S. Écarts tous expliqués par des décisions datées : six commandes du Random gardent texte et action mais sont repérées par leur identifiant depuis le Random des liaisons (2026-12-07, « j'aimerais aussi avec une option qui permet du ramdom sur les liasons , que me propose tu ? » puis « je valide », `8365124`), qui remplace aussi la famille Topology ; filtres ALL / CONNECTED / FREE / LOOPS de FM NETWORK et CROSS NETWORK (maquettes ENGINEERING validées le 2026-12-07) ; protection des délais et diagnostics repliés (2026-12-07), Random contextuel et changement de table d'onde (demande validée du 2026-12-08, `RANDOM-CONTEXTUEL.md`) ; adresse 2 : SOUND DESIGN › MATRIX (choix n° 1 du 2026-12-13 : le filtre et l'ajout de liaison de l'ancien outil sont ceux de MATRIX ; cartes, TABLE, filtres et EDITER de MATRIX ajoutés, maquettes MATRIX validées le 2026-12-07). | Les 33 écarts sont déclarés un par un (8 clés changées, 1 commande retirée, 24 ajoutées) et doivent être observés exactement ; tout autre écart reste un échec | Linux : PASS (8 / 8, 1 / 1, 24 / 24 ; aucun écart non déclaré) |
| COV-R1 | CoverageTests.cpp, `REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv` | (c) | Les dénominateurs publiés à la clôture de R2-T ne suivaient plus l'intégration CYBERNETIC DAY des maquettes validées le 2026-12-07 (`c7d06a0`, `658ad30`) : SOUND DESIGN en six pages, 16 contextes de liaison de la page FM, MATRIX en cartes, ENGINEERING en cinq pages ; 432 contextes balayés au lieu de 240 (PANIC, un par contexte : 240 → 432). | Republication selon la règle de chaque lot (avant = valeur publiée par R2-T, justification par famille) ; mesures identiques sur macOS (n° 415) et Linux | Linux : PASS (écarts mesure / publication 0) |
| ENG-EMPTY (partie MODULATION) | R2ETests.cpp | (b) | Décisions du 2026-12-07 (onglet MODULATION d'ENGINEERING supprimé) et choix n° 1 du 2026-12-13. Le message de liste vide « NO MODULATION LINK YET » appartenait à l'ancien outil ; MATRIX n'a pas de message de liste vide (sa rangée « + Add link » reste montrée). | Partie MODULATION retirée (cas (a) de l'adresse 2 et cas (b)) ; la partie MIDI LEARN garde le critère (10 cas en (a), cas (c)) | Linux : PASS |
| RI-INSP-04 (bouton de destination d'une ligne) | R2ITests.cpp | (b) | Mêmes décisions : le bouton « › nom » des lignes de l'ancien outil ouvrait l'Inspector ; dans MATRIX, le nom d'une destination ouvre sa page. | Partie retirée, remplacée par MX-NAV-01 ; les demandes explicites (select, Inspect / modulate) gardent le critère | Linux : PASS |
| UI04-OPS (CURVE) | Ui04Tests.cpp | (b) | Mêmes décisions : « CURVE » était le bouton des rangées de l'ancien outil ; dans MATRIX, la courbe se règle dans l'éditeur avancé. | Opération retirée de la liste, remplacée par MX-EDIT-01 ; les autres opérations gardent le critère | Linux : PASS (0 manquante) |
| FC-SWITCH, FC-POS, FC-KEYS, FC-SYNC, FC-WRITE, FC-ID, FC-COLS, FC-FILTER, FC-BUNDLE, FC-LABELS, FC-FADE, FC-PAINT ; FD-ACT, FD-STATES-MOD, FD-REACH-MOD, FD-CREATE-MOD ; EC31-ROUTE ; ROB-ASYNC (menu de courbe) | R2F03aTests.cpp, R2ETests.cpp, R2FTests.cpp, `tests/expected_results.txt` | (b) | Ils vérifiaient l'outil MODULATION d'ENGINEERING, supprimé par les décisions du 2026-12-07 ; depuis `c7d06a0`, aucune page ne le montre. Choix n° 1 du 2026-12-13, puis réponse « Retire » à la question n° 9. | Retrait déclaré (code et inventaire ; 17 identifiants et un cas de ROB-ASYNC) ; FD-STATES-FM, FD-FILTER, EC31-BANK, EC31-KB, SERUM-RESET, SERUM-FLAT et les autres cas de ROB-ASYNC gardent le critère ; les critères MX-* de MATRIX restent en place | Linux : ROB-ASYNC, FD-STATES-FM, FD-FILTER et EC31-BANK PASS ; INV-01 cohérent |
| MO3-MSG-01 | R2OTests.cpp, `plugin/PluginProcessor.cpp` | (a) | Depuis le format d'état 7 (`be4efd7`), tout projet sans liaison OFF était relu avec « State v6 migrated and loaded » : le message comparait la version lue à 7, alors que la version 6 reste le format écrit pour tout état sans liaison OFF. | Correction d'une ligne dans `plugin/`, autorisée par le propriétaire le 2026-12-13 vers 18 h 48 (« Oui, corriger (Recommandé) ») : une migration n'est annoncée que pour une version lue antérieure à 6 | Linux et macOS (ARCH-G4 n° 425) : MO3-MSG-01 PASS ; AUT-07 (état v2 annoncé migré) PASS |
| BAR-01, BAR-R1 (rangées) | R2CTests.cpp | (b) | Demande du propriétaire du 2026-12-07 : « En 1 440 × 900 on est obligé de scroll sur beaucoup de fenetre , je pense que la taille du bandeau est vraiment trop large ». Depuis `658ad30` et `0fb430d`, à partir de 1280 px de large, la barre CYBERNETIC DAY a deux rangées de 44 et 32 px (76 px) ; les tests attendaient 82 px et une limite de rangée à 47 / 49 px. | 76 px et limite à 44 px à partir de 1280 px ; 82 px en dessous, comme avant ; canvas logique 1440 × 824 à 1440 × 900 | Linux : BAR-01 PASS ; BAR-R1 : plus aucune cellule à cheval (reste le gabarit R1, ci-dessous) |
| MOUNT-REL | R2CTests.cpp, `ui/MainEditor.cpp` | (a) | Avec le bandeau compacté (`0fb430d`), le changement d'espace remettait au nom du préréglage une police plus petite que celle posée par la barre : l'écran différait selon le chemin suivi (2 863 pixels au retour dans PERFORMANCE). | Correction du produit : à partir de 1280 px, le changement d'espace garde la police de la barre ; rien ne change en dessous | Linux : PASS (0 pixel) |
| AX-03 | B205Tests.cpp | (b) | Décision du 2026-12-08 (potards OFF verrouillés) : le premier NEXUS visible de PERFORMANCE est WT X, OFF avec Saw, qui ne répond plus au clavier. | Premier NEXUS manipulable ; critère inchangé | Linux : PASS |
| BL-GRID-01 | R2RTests.cpp | (b) | Demande du propriétaire du 2026-12-08 : « Je veux aussi plus de modele de table d'onde […] j'aierais en avoir une trentaine toute differentes » (`WT-CATALOGUE-30.md`) : 30 banques d'usine au lieu de 7 ; le test attendait 10 banques en tout. | Toutes les banques d'usine sont vérifiées (30, plus les 3 grilles du test) ; critère inchangé | Linux : PASS |
| RP-GEST-01 | R2PTests.cpp | (b) | Décision du 2026-12-08 (potards OFF) : les gestes du bouton rotatif visent WT X ; décision du 2026-12-07 (poignées de MODULATION retirées) : « poignée introuvable » ; zoom manuel des enveloppes (2026-12-07) : le segment de décroissance hors de la fenêtre par défaut. | Table Harmonic ; poignée mesurée sur une source Y2 de PROCESS (comme MO-DND-01) ; « Tout voir » avant de saisir le segment | Linux : PASS ; macOS (n° 417) : 79 gestes sur 80, reste « Glisser un point » de l'écran d'enveloppe (interface, en attente) |
| ROB-ASYNC (cas NEXUS) | R2FTests.cpp | (b) | Décision du 2026-12-08 : le premier NEXUS de PERFORMANCE, WT X, est OFF et n'ouvre plus de saisie. | Premier NEXUS manipulable ; le cas du menu de l'éditeur de courbe (outil MODULATION retiré) attend le choix du propriétaire | Linux : cas NEXUS PASS |
| TEL-INV | B2-06-TELEMETRY-INVENTORY.csv | (c) | Les fonctions de l'ancien ENGINEERING › MODULATION sont passées dans SOUND DESIGN › MATRIX (décision du 2026-12-07) : `MatrixPage.cpp` lit `modulated`, `effective` et `sources`, absents de l'inventaire. | Trois lignes ajoutées, mêmes données et classes que celles de l'ancien outil (T-11 et T-09, classe A) | Linux : PASS |
| Recette Playwright : test_s01_platform_unchanged et test_s01_platform_still_works, pour chaque édition du manuel | ARCH-G4, manual-playwright, `tests/manual/conftest.py`, `tests/manual/test_manual.py` | (c) | Le site GitHub Pages de la recette S0.1 n'existe plus : les deux tests lisaient son adresse publiée (404). | Phase 5 (accord du propriétaire du 2026-12-13, « Phase 5, recette (Recommandé) ») : la plateforme est extraite du commit de la branche gh-pages enregistré avec les empreintes (`3f79c91`) et servie en local par les tests, sans publication web ; mêmes vérifications (empreintes SHA-256 des 22 fichiers, page chargée sans erreur avec le titre attendu). Servie en local, la page charge sa campagne plus vite : relu après « load », le titre pouvait déjà être celui de la campagne (n° 427, 2 éditions sur 6) ; le titre est désormais relevé dès l'analyse de la page, avant que l'application ne le remplace | Linux : les 22 empreintes concordent, les deux tests PASS (6 répétitions) ; macOS (ARCH-G4 n° 428) : job manual-playwright vert, six éditions |

## Restent à établir dans R2OTests.cpp

| Échec | Constat | Piste |
| --- | --- | --- |
| MX-SYNC-01 | Une liaison choisie dans le réseau ne rend pas sa rangée visible (56 écarts sur 64). | MATRIX en cartes depuis le 2026-12-07 (« TABLE accessible ») : vérifier où la rangée doit apparaître. |
| MX-LAY-01 | En-têtes de colonnes coupés et hors plaque (168), 12 cas inatteignables. | Mise en page de MATRIX après DA-05 : défaut possible. |
| MX-COST-01 | 120 zones repeintes au repos dans MATRIX. | Coût au repos : défaut possible. |
| MO-RING-GAP-01 | Anneaux hors du bouton (93), noms sur le disque ou coupés (150), noms traversés (95). | Géométrie des potards DAY face aux demandes du 2026-12-04 : jugement visuel du propriétaire. |
| MO3-MSG-01 | À l'ouverture d'un projet, la barre d'état dit « State v6 migrated and loaded » au lieu de « State loaded ». | Corrigé en phase 4 avec l'autorisation du propriétaire du 2026-12-13 (voir Échecs traités). |

## Restent à établir (autres groupes)

| Échec | Constat | Piste |
| --- | --- | --- |
| S-COST-01 | Dessin de SETUP 5,1 ms et de TOOLS 7,5 ms (macOS : 5,1 et 7,8 ; seuil 2 ms) depuis `c7d06a0`. Le profil Linux montre le coût dans la peinture des plaques par la vue (3,6 ms pour SETUP, 5,7 ms pour TOOLS) et dans la plaque TUNING (3,4 ms). Même famille que BL-COST-01 et MX-COST-01. | Défaut probable de performance (classe a) : mettre en cache les plaques peintes, sans changer leur aspect. |
| TRK-G | Les 9 sélecteurs de type de PROCESS (FLT et DST) ont un texte coupé à 960 × 640 en 75 % et à 1920 × 1200 en 125 % (depuis `658ad30`) ; ce sont aussi des troncatures relevées par UI04-CLIP. | Même correction que UI04-CLIP. |
| BAR-R1 (gabarit R1) | Dans le bandeau compacté, à 1440 et 1920 px, PRESETS (88 px), SAVE… (78 px), ‹ et › (28 px) et AUTHORIZE (106 px) sont plus étroits que la zone de libellé de leur gabarit R1 : 54 cellules rendues sans gabarit. | Défaut probable de mise en page (classe a) : élargir ces cellules de quelques pixels, à montrer au propriétaire par des captures. |
| RG-FLOW, RI-HOLD-02, RI-HOLD-05 | Depuis `658ad30`, le SIGNAL FLOW de PROCESS utilise la présentation des maquettes (`workflowScene`) : panneau de 160 px au lieu de 124, sortie en une seule ligne « Sortie … dBFS HOLD », jamais rouge au-dessus de 0 dBFS, et plus de barre rapide de crête. | Rétablir le rouge et la barre dans la nouvelle présentation, ou constater qu'elle les retire (aspect : question au propriétaire). |
| HUD-CTX, COV-R1, B204-APPLY, M1-APPLY | Écarts de rendu des afficheurs (HUD-CTX), de couverture R1 publiée (COV-R1) et d'application de la microcopie validée (onglet ENGINES devenu WAVETABLE et FM, libellés de la maquette FM) depuis `c7d06a0` et `658ad30`. | À examiner un par un ; la plupart suivent les décisions du 7 décembre. |
| RP-TXT-01 | La bulle du bouton PRESETS (`ui.bar.presets`), validée le 2026-12-05 à 1 h 08 (« Ouvre la bibliothèque de presets, dans ENGINEERING › PRESETS / STATE. »), a été réécrite avec la bibliothèque de presets (`b5ac365`) sans nouvelle validation ; l'ancien texte ne décrit plus le bouton. | Faire valider le nouveau texte par le propriétaire (choix de mots). |
| UI04-CLIP | Depuis `c7d06a0` et l'alignement sur les maquettes (`658ad30`), 12 configurations : valeurs coupées sur les potards RATIO, FIXED et OFFSET de FM (à 960 × 640 en 75 et 150 %, 1920 × 1200 en 125 %), sur les profondeurs WT → OP de CROSS, RATE et PHASE des LFO et les types de PROCESS ; commandes de l'enveloppe FM et du suiveur 3 hors de leur cadre (960 × 640, 125 %) ; courbes ATTACK et DECAY des enveloppes qui se chevauchent dans MODULATION. | Défaut probable de mise en page (classe a). Correction dans `ui/`, à montrer au propriétaire par des captures avant et après. |

## Choix du propriétaire du 13 décembre

Réponses du 13 décembre 2026 à 14 h 23, puis précision de 14 h 26 (« Relis j ai demandé de ne pas passer de temps sur
l interface »), recopiées dans `DA-CYBERNETIC-DAY/DECISIONS.md`.

| N° | Échecs | Choix | Suite |
| --- | --- | --- | --- |
| 1 | FC-SWITCH, FC-POS, FC-KEYS, FC-SYNC, FC-WRITE, FC-ID, FC-COLS, FC-FILTER, FC-BUNDLE, FC-LABELS, FC-FADE, FC-PAINT, FD-ACT, FD-STATES-MOD, FD-REACH-MOD, FD-CREATE-MOD (R2F03aTests.cpp) ; ENG-EMPTY (partie MODULATION), EC31-ROUTE (R2ETests.cpp) ; UI04-OPS (CURVE) ; ROB-ASYNC (menu de l'éditeur de courbe) ; RI-INSP-04 ; part MODULATION / MATRIX de S-SAME-01 | « A — Reporter sur MATRIX ce qui y a un équivalent, et retirer le reste en citant votre décision du 7 décembre (Recommandé) » | Traité (voir Échecs traités). Parties sans équivalent dans MATRIX retirées : ENG-EMPTY, RI-INSP-04, UI04-OPS ; S-SAME-01 reporté sur MATRIX. Question n° 9 (posée vers 15 h : la réécriture sur MATRIX coûte plusieurs heures alors que le propriétaire prévoit de modifier l'interface) : réponse « Retire » vers 16 h 41 ; FC-*, FD-ACT, FD-STATES-MOD, FD-REACH-MOD, FD-CREATE-MOD, EC31-ROUTE et le menu de courbe de ROB-ASYNC sont retirés, les tests de MATRIX seront réécrits après les modifications de l'interface. Fonctions de l'ancien outil absentes de MATRIX, signalées au propriétaire : raison d'une liaison inactive dans les rangées, ouverture de l'Inspector depuis une rangée, saisie de la quantité par Entrée dans le réseau, message de liste vide. |
| 2 | ENG-VS (FM NETWORK et CROSS NETWORK sous 1440 × 900) | « A — Accepter le défilement sous 1440 × 900 (Recommandé) » | Traité (voir Échecs traités). |
| 3 | RI-NET-01 à 03 (R2ITests.cpp) ; TEL-SRC (B206Tests.cpp, type « network ») | « A — Retirer ces vérifications et faire lancer à leur place les tests du panneau FM (Recommandé) » | Traité (voir Échecs traités). |
| 4 | RT-SIZE-01 | « A — Garder 240 px » | Traité (voir Échecs traités). |
| 5 | MO3-MSG-01 | « A — Le traiter en phase 4, avec le reste du cœur du plugin (Recommandé) » | Traité en phase 4 : correction d'une ligne de `plugin/` autorisée le 13 décembre vers 18 h 48 (« Oui, corriger (Recommandé) »), voir Échecs traités. |
| 6 | S-FIT-01 et ENG-VS (TOOLS à 1440 × 900) | « B — Accepter le défilement de TOOLS », précision : « Ne perd pas trop de temps sur objet interface suite à mes récents tests j ai pa mal de modif a demander mais on verra plus tard » | Traité (voir Échecs traités). |
| 7 | RG-FLOW, RI-HOLD-02, RI-HOLD-05 | « A — Rétablir le rouge et la barre rapide dans la nouvelle présentation, avec captures pour votre accord (Recommandé) » | Non engagé : travail sur l'interface, reporté par la précision de 14 h 26. |
| 8 | MICRO-COLON, ENG-TEXT | « A — Tout traduire en anglais (Recommandé) » | Non engagé : travail sur l'interface, reporté par la précision de 14 h 26. |

## En attente des demandes du propriétaire sur l'interface

Ces échecs demandent une modification de l'interface (`ui/`). Selon la précision du 13 décembre à 14 h 26, ils
attendent les prochaines demandes du propriétaire et restent en échec en attendant : S-COST-01, BL-COST-01 et
MX-COST-01 (coût de dessin et repeints au repos), BL-FLUID-01 (intermittent), UI04-CLIP, TRK-G et BAR-R1 (textes coupés,
gabarits), RG-FLOW, RI-HOLD-02 et RI-HOLD-05 (choix n° 7), MICRO-COLON et ENG-TEXT (choix n° 8), MO-RING-GAP-01
(géométrie des potards), RP-TXT-01 (texte de bulle à valider), RP-GEST-01 (un geste sur l'écran d'enveloppe, sur macOS), HUD-CTX (rendu d'un afficheur de DIAGNOSTICS),
B204-APPLY et M1-APPLY (microcopie : onglet ENGINES devenu WAVETABLE et FM, CHAR M, textes français restants, liés au
choix n° 8), MX-SYNC-01 et MX-LAY-01 (rangée choisie amenée dans la vue en cartes, en-têtes et commandes hors plaque).

## Phase 6 : workflows et preuves

Le 13 décembre, phase 6 de la consigne ([REMISE-EN-ORDRE-PHASE-6.md](REMISE-EN-ORDRE-PHASE-6.md)) : le workflow R2-B2
ne verse plus que les résumés texte, barrière et verdict inchangés ; images, tableaux et captures restent dans
l'artefact du passage (30 jours). Les trois workflows DA-05 sont désactivés ; ARCH-G4, R2-B2, DA-04, ARCH-G3 et S0.1
restent actifs, la publication GitHub Pages n'est pas touchée. Component Lab (hors production) échouait à la
compilation depuis le 8 décembre (n° 157 à 166) : désactivé le 13 décembre vers 22 h 19 (« Le désactiver
(Recommandé) »), à réactiver avec le travail sur l'interface.

## Limites du banc Linux

Sous Linux avec xvfb, la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`) pendant les reproductions
PB-01 à PB-J. Les étapes ciblées (CYBERNETIC DAY, TOOLS) et les groupes de tests lancés seuls y tournent normalement ;
les reproductions de GestureTests.cpp aussi, quand le point d'entrée local rend les erreurs X11 non fatales.
La CI macOS fait foi.

## TENSOR T1 · 14 décembre 2026

Les 27 tests natifs et leur en-tête sont repris à l’identique. La sonde nécessaire à B8-A est réservée aux
tests, avec [accord du propriétaire](DA-CYBERNETIC-DAY/DECISIONS.md). Le harnais
`tools/local-build/test_build_local.sh` simule la nouvelle suite et complète LB-10 pour vérifier le refus
de livraison sur échec ou interruption de TENSOR. Le contrôle INV-01 de `.github/workflows/arch-g4.yml`
compare les 36 identifiants à l’inventaire. Aucun retrait, seuil ou échec connu modifié.
Voir le [rapport T1](TENSOR/T1-RAPPORT.md).

## TENSOR T2 · 14 décembre 2026

**Envoi 1** — Dans `.github/workflows/arch-g4.yml`, la portée `t2` passe par la même barrière avant les paquets.
`tests/expected_results.txt` déclare T2-R1-01 et T2-REF-01. Dans `tests/tensor-integration/`, `drivers.cmake`
compile séparément `render.cpp` et `reference.cpp` pour la référence `b4d73b8` et le candidat. `compare.py`
compare 84 paires de rendus, vérifie la détection d’un bit altéré, croise les lectures v6/v7 et compare les
octets et tirages historiques. INV-01 appelle `check-inventory.sh` pour vérifier la liste et le refus d’un
résultat absent, doublé, échoué ou d’une interruption. Aucun retrait ni changement des échecs connus.

**Envoi 2** — `tests/expected_results.txt` ajoute six résultats. Dans `tests/tensor-integration/`,
`drivers.cmake` et `compare.py` vérifient les commandes de compilation et la trace BETA-05 liée au cœur
(T2-FP-01). `.github/workflows/arch-g4.yml` désigne le candidat qui porte cette cible.
`CMakeLists.txt` et `tests/core/main.cpp` enregistrent `tests/core/test_tensor_clock.cpp` pour la grille de
64 échantillons, le transport et les quatre courbes face au séquenceur natif (T2-CLOCK-01, T2-TR-01, T2-CV-01)
et `tests/core/test_tensor_offline.cpp` pour l’isolation des rendus et autorisations (T2-OFF-01).
`cmake/Plugin.cmake` et `tests/wrapper/WrapperTests.cpp` enregistrent `tests/wrapper/TensorTests.cpp`
dans la suite complète pour le transport JUCE, les décalages clavier, le MIDI et les allocations (T2-HOST-01).
`tests/support/TensorPatterns.h` et `tests/support/TensorTestAccess.h` réservent les motifs et l’accès interne
aux bancs. Aucun changement de critère existant.

**Envoi 3** — `CMakeLists.txt`, `tests/core/main.cpp` et `tests/expected_results.txt` ajoutent les cinq
résultats de `tests/core/test_tensor_voice.cpp` (T2-NOTE-01, T2-TIE-01, T2-VOICE-01) et
`tests/core/test_tensor_safety.cpp` (T2-SAFE-01, T2-RT-01). Le premier compare les notes à la trace native,
les priorités et les relances. Le second contrôle la pédale, le Drone, les arrêts, la file pleine et le
chemin actif. `.github/workflows/arch-g4.yml` exige aussi un unique T2-RT-01 réussi sous RealtimeSanitizer.
`tests/support/TensorTestAccess.h` donne au banc la pile, les relances et le nombre de segments.
`tests/core/test_tensor_offline.cpp` complète T2-OFF-01 au retour de rendu pendant une note.
Dans `tests/tensor-integration/`, `drivers.cmake`, `render.cpp` et `compare.py` ajoutent à T2-R1-01
les 84 passages forcés à vide avec comptage des lots et des segments. Les 84 comparaisons initiales
et le contrôle négatif sur un bit restent obligatoires.

**Envoi 4** — Huit résultats dans `tests/expected_results.txt`. `CMakeLists.txt` et `tests/core/main.cpp`
enregistrent `tests/core/test_tensor_mod.cpp` (T2-MOD-01, deux instances et calcul indépendant),
`test_tensor_random.cpp` (T2-RND-01/02, protection de la liaison entière en Source ou Via) et
`test_tensor_state.cpp` (T2-STATE-01, écriture conditionnelle et refus atomiques). Dans le même dossier,
`test_g4_features.cpp` conserve les 300 états historiques de ST-01 avec le diviseur 33 et en ajoute 300
depuis la même graine avec 37 sources. `test_tensor_safety.cpp` vérifie en plus que la seconde matrice
de T2-RT-01 module réellement avec A–D. `tests/support/TensorTestAccess.h` donne accès aux bancs de mesure.

Dans `tests/tensor-integration/`, `reference.cpp` et `compare.py` complètent T2-REF-01 avec les refus
v8 de l’ancien lecteur. `cpu.cpp`, `drivers.cmake`, `compare.py` et `.github/workflows/arch-g4.yml`
ajoutent T2-CPU-01, comparaison après vérification des signaux, sept paires par configuration.
`tests/wrapper/TensorTests.cpp` ajoute T2-STORE-01 (projet et fichier), T2-OPS-01 (opérations réelles)
et T2-UI-01 (diagnostic indépendant des 16 compléments ci-dessous). Avec l’accord du 14 décembre vers
16 h 08, le format de T2-OPS-01 échappe le pourcentage littéral (`100 %% sans verrou`) pour empêcher
`vsnprintf` de lire un argument inexistant. Prédicat et arguments inchangés.

| Résultat | Fichier dans `tests/wrapper/` | Complément et raison |
|---|---|---|
| MX-TAB-01 | R2OTests.cpp | Vérifier ordre, libellés, ajout et recherche des quatre nouvelles sources en Source et Via. |
| MX-EDIT-01 | R2OTests.cpp | Exercer les deux menus et les retours exacts par Undo et Redo sur A–D. |
| MX-SYNC-01 | R2OTests.cpp | Vérifier la sélection croisée et la visibilité de la ligne des nouveaux nœuds. |
| MX-NAV-01 | R2OTests.cpp | Rejouer les deux tailles avec TENSOR B vers les destinations présentes et absentes. |
| MX-LAY-01 | R2OTests.cpp | Ajouter aux 24 cas la largeur des noms, TENSOR D en Via et la huitième famille. |
| MX-COST-01 | R2OTests.cpp | Conserver les charges 1 et 64 et exiger aussi zéro invalidation au repos avec A–D aux deux échelles. |
| MX-NET-01 | R2OTests.cpp | Ajouter aux 128 contrôles les noms et la géométrie des nœuds et liens dans les deux vues. |
| MO-MENU-01 | R2OTests.cpp | Vérifier les 37 choix uniques du menu de bouton et l’absence de noms internes. |
| MO-POL-01 | R2OTests.cpp | Confronter UNI/BI dans deux instances, inversion, coche, anneau et valeur effective. |
| MO-DUP-01 | R2OTests.cpp | Rechoisir une paire TENSOR et retrouver sa liaison sans créer de doublon. |
| MO-DUP-02 | R2OTests.cpp | Vérifier le refus du doublon en éditant l’une ou l’autre extrémité. |
| MO3-MSG-01 | R2OTests.cpp | Contrôler le chargement v8 du projet et du preset et l’absence de fausse migration après édition. |
| RP-TXT-01 | R2PTests.cpp | Comparer les quatre champs de `ui.mx.source` au CSV et sonder Source, Via et ajout dans les deux langues. |
| RP-FIT-01 | R2PTests.cpp | Exiger les quatre rendus de la nouvelle phrase en français et anglais, largeur de texte ≤ 360 px et aucune coupe. |
| INS-INV | R2ETests.cpp | Recenser A–D dans l’Inspector et vérifier leur accessibilité dans T2-UI-01. |
| TEL-INV | B206Tests.cpp | Vérifier la lecture du masque de polarité dans MainEditor et sa ligne unique dans le CSV, sans orphelin dans les deux sens. |

Les contrôles historiques restent en place, y compris les quatre déjà en échec. Aucun seuil abaissé,
aucun retrait, aucun changement de `tests/known_failures.txt`.

## TENSOR T3 · envoi 1 · 14 décembre 2026

Selon le [plan approuvé](TENSOR/T3-PLAN.md) (§ 8 à 10), avant mesure, ajouter `t2 T3-R1-01`
dans `tests/expected_results.txt`. Dans `tests/tensor-integration/compare.py`, appliquer au
couple `1a049546` et candidat les mêmes 84 comparaisons stéréo T2 puis les 84 à pont vide
forcé. Exiger les sept mêmes presets d’entrée, les durées, latences et bits identiques,
les valeurs finies, Init joué non muet et la détection du bit inversé. Conserver intégralement
la comparaison T2 contre `b4d73b8`. Archiver séparément les empreintes des deux campagnes.

Pour INV-01, `tests/tensor-integration/check-inventory.sh` inclut les identifiants T3 dans la
portée `t2` et maintient l’égalité des listes, l’unicité, le témoin positif et les quatre refus.
`.github/workflows/arch-g4.yml` construit les deux références dans des arbres indépendants
épinglés et vérifie avant compilation les trois empreintes du préfixe de 735 paramètres.
Deux générations temporaires de `tools/gen_params.py` doivent reproduire exactement la table
compilée et `docs/generated/PARAMETERS.md`. Le catalogue retrouve les minima MM-2 et les 32
ajouts MM-3, MM-4 et R2-T. Aucun changement de production ou de seuil.

## TENSOR T3 · envoi 2 · 14 décembre 2026

Critères avant mesure selon le [plan T3, § 8 à 10](TENSOR/T3-PLAN.md).

| Fichier | Motif et contrôle |
|---|---|
| `tests/core/test_tensor_composition.cpp` | T3-RNG-01, T3-SCOPE-01 et T3-COPY-01 comparent les tirages, les octets et compteurs, les refus et les 256 couples source/destination avec les règles natives, y compris les versions historiques. |
| `tests/core/test_tensor_playback.cpp`, `tests/support/TensorTestAccess.h` | T3-PAT-01 et T3-PLAY-01 confrontent la lecture au séquenceur indépendant par lots. T3-RT-01 vérifie la publication, la saturation de la file de retrait, la reprise et la dernière note. Observation privée par le banc. |
| `CMakeLists.txt`, `tests/core/main.cpp`, `tests/expected_results.txt` | Déclarer les deux unités du cœur, les deux bancs et les sept résultats supplémentaires. Isoler la précision stricte de la composition native et de son témoin. |
| `tests/tensor-integration/compare.py` | T2-FP-01 exige les 17 unités historiques intactes, le pont et TensorState aux options normales, Sequencer et TensorComposition en calcul strict. T3-CPU-01 garde les budgets de 0,5/1 point à vide et 2/5 en charge, les 16 cas et les sept paires complètes. |
| `tests/tensor-integration/cpu.cpp`, `tests/tensor-integration/drivers.cmake` | Mesurer le candidat contre 1a049546 à vide et le témoin précalculé en charge. Comparer les signaux avant mesure et chiffrer séparément les prises des 16 mémoires avec réglages, hors préparation. T2-CPU-01 reste indépendant. |
| `.github/workflows/arch-g4.yml` | G-18rt exige aussi exactement un PASS de T3-RT-01 sous RealtimeSanitizer. Garder le contrôle de fin, T2-RT-01 et le témoin négatif. |

Les nouveaux contrôles emploient le modèle natif de l’envoi 2. Le raccord des paramètres et
du morceau relève de l’envoi 3. Aucun changement de la copie T1 ni de la liste des exceptions.

## TENSOR T3 · envoi 3 · 14 décembre 2026

Critères avant mesure selon le [plan T3, § 2 à 10](TENSOR/T3-PLAN.md), les noms et textes approuvés dans [les décisions](DA-CYBERNETIC-DAY/DECISIONS.md). Aucun retrait ni assouplissement.

**Reprise de l’envoi 2.** Conserver le FAIL de T2-CPU-01 du [n° 455, tentative 4](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/job/152001826078). Seule la tâche en échec a été relancée, au même SHA `a2727f55`, sans modification. Les 19 échecs d’interface connus maintiennent le verdict global rouge. [Tentative 5](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49377251197/job/152046701397) avec T2 21/21, T1 36/36, T3 8/8 exigés et verrou conformes. Le n° 456 annulé n’apporte aucune mesure.

Cross Metal à vide, 96 kHz et 512 échantillons. Le 95ᵉ centile affiché pour chaque côté est la médiane de sept centiles. L’écart apparié est la médiane des sept différences ramenées au temps du bloc. Limite à vide de 1 point au 95ᵉ centile.

| Exécution et série | Référence | P95 réf. µs | P95 candidat µs | Écart apparié P95 en points | Verdict |
|---|---|---:|---:|---:|---|
| 454.2 T2 | b4d73b8 | 1 129,833 | 1 128,917 | −0,238275 | PASS |
| 455.4 T2 | b4d73b8 | 602,292 | 692,208 | +2,884369 | FAIL |
| 455.4 T3 | 1a049546 | 349,625 | 351,459 | +0,003131 | PASS |
| 455.5 T2 | b4d73b8 | 361,042 | 354,459 | −0,071888 | PASS |
| 455.5 T3 | 1a049546 | 308,292 | 311,458 | +0,008588 | PASS |

Le candidat à vide est le même exécutable dans les deux séries de chaque tentative. Les références diffèrent, les mesures sont successives. La variabilité du temps écoulé sur la machine de CI est une hypothèse. La cause du premier dépassement reste indéterminée. BL-FLUID-01 passe aux deux mesures du n° 455 et au n° 215.

### Registre et bancs du cœur

- S01 à S03, `tools/gen_params.py`, `docs/generated/PARAMETERS.md` — ajout des 46 lignes du § 2 à la suite des 735. Les noms anglais exposés portent le préfixe « TENSOR » décidé le 14 décembre. Bornage du son par `kNumSoundParams`, prédicat `isTensorParam`, portée projet, événements discrets et 7 automatisables sur 46. Les unités « % » figurent sur les plages du tableau qui les indiquent. Génération en deux répertoires temporaires avant copie du résultat, table et catalogue identiques. Préfixe de 742 lignes vérifié par le générateur.
- REG-ID, G-22w et G-22 — `tests/core/expected_param_ids.txt` et `tests/host/expected_vst3_param_ids.txt`, ajout des 46 lignes d'après le tableau approuvé du plan. Préfixes Git vérifiés avant écriture. Comparaisons complètes des StableID, types, versions et identifiants VST3 maintenues. `tests/host/HostTests.cpp` contrôle également les 46 noms TENSOR sans doublon et l'automatisation réelle sur le bundle, oui uniquement pour les indices 735–741.
- D2R-01, ZC-01 et RT-FMVOL-01 — `tests/core/test_g43_d2.cpp`, `tests/core/test_g43_z.cpp` et `tests/core/test_r2t.cpp`. Taille exacte du registre 735 + 46 = 781, positions des six D2, de ZA/ZB et de FM Volume conservées, contrats et migrations inchangés. Le diagnostic FM Volume indique la fin du préfixe sonore et le format réellement relu.
- G-15, G-15c — `tests/core/test_engine.cpp` et `tests/core/test_g4_features.cpp`. Garder 200 rendus de 2 s sur 735 et ajouter 200 rendus de 2 s sur 781 par campagne. Même graine au départ de la campagne supplémentaire, flux indépendant pour les 46 paramètres, mêmes tirages sonores initiaux, fréquences, blocs, topologies, événements et plafonds. Automatisation aléatoire G-15 modulo 735 puis 781. Publier un motif déterministe dans toutes les mémoires et constater un Gate positif de la génération 1 dans chacun des 200 nouveaux rendus. G-15b garde ses 200 rendus des 22 paramètres v1. Aucune protection ou limite retirée.
- AUD-01 — `tests/core/test_g41_audit.cpp`. Conserver les 735 essais sonores et leurs exceptions. Ajouter 46 paires de rendus du moteur avec une seule valeur changée, chacune exigeant du son fini, non nul et différent. A1 et B8 contrastés, Tie et Gate à 99 % avant une attaque probabiliste, Mutation et Drift, contretemps, action sur WT Level de la courbe visée ou de la courbe A pour les graines. Reset après 12 pas, Resync en RUN local à la blanche demandé avant le premier temps impair. Exiger aussi un préfixe audio identique avant l'échéance pour les deux modes différés. Aucune nouvelle exception.
- T3-REG-01 et T3-SEED-01 — `tests/core/test_tensor_project.cpp`, Table indépendante des 46 lignes d'après le § 2, unicité des 781 noms et identifiants, hachage VST3, métadonnées, options, pas, familles et destinations forcées. Les trois empreintes et l'idempotence sont vérifiées par la garde avant compilation d'ARCH-G4. Graine reconstituée sur 262 144 paires de mots aux bornes, transition 65 535/65 536, six vecteurs complets dans les deux modes. Sur 512 lots par cas, comparer le moteur au natif, y compris les domaines aléatoires et le Reset, et vérifier le compteur de composition.

### Morceau, refus et double référence

- S08 et S09, `source/core/StateCodec.h` et `.cpp` — `kStateVersion` 9, `PluginState::tensor`, égalité documentaire et `hasTensorData()`. `tensorSection` témoigne uniquement de la présence physique lue. `defaultState()` hérite des défauts de construction. `validateState` valide les données hors registre en plus de tous les paramètres. `encodeState` garde la projection du son et les versions 6/7/8 de T2. Seul un projet différent du défaut prend la v9. `decodeState` traite les lignes au fil de l’eau et borne la section à 32 Kio avant de copier ses champs. Après `instance`, lecture canonique des 46 valeurs, 12 champs et 16 paires. Validation sur un état temporaire, conservation des chaînes et migrations v1–8.
- `tests/core/test_state.cpp`, G-03a — conserver 300 états, graine 77 et 735 tirages par état, puis 300 autres à 781 avec graine distincte. Comparer les projets et les presets à la projection sonore. G-03b inchangé.
- `tests/core/test_g4_features.cpp`, ST-01 — conserver les deux séries de 300 avec 33 puis 37 sources, 735 tirages et destinations modulo 735, puis ajouter les deux séries parallèles v9 à 781 avec une autre graine. Comparer les presets sur la projection sonore entière. ST-03 garde son flux historique. G-15c traité séparément.
- `tests/core/test_tensor_state.cpp`, T2-STATE-01 — garder les refus des v8 renommés en v9 sans section et ajouter les v10 futures. Grille des 576 allers-retours v8 et retour à v7 puis v6 inchangés.
- `tests/core/test_tensor_project.cpp`, nouveau — T3-STATE-01, 267 différences isolées sur v6/7/8, tous les champs ensemble, chaînes historiques et défaut explicite, presets ligne par ligne et 300 projets supplémentaires avec prochain tirage. T3-BAD-01, contrôles positifs, troncatures aux bornes de chaque ligne, refus de structure et de sémantique, 46 destinations interdites, diagnostic et intégrité du récipient. Contient aussi T3-REG-01 et T3-SEED-01 (inventaire de rendus).
- `tests/tensor-integration/reference.cpp`, `drivers.cmake`, `compare.py`, T2-REF-01 et T3-REF-01 — pilote lié séparément dans les trois arbres. Conserver les 388 témoins dans les deux sens et les 16 refus v8 contre b4d73b8. Refaire les 388 et les 16 v8 en lecture et réécriture dans les deux sens avec 1a049546. Le candidat produit aussi 16 projets v9 distincts dont un complet, à refuser pour version future sans mutation par 1a049546. Inventaires, octets et empreintes des fichiers. Marqueur de compilation T3_CANDIDATE limité au pilote candidat pour l’émission v9.

### Lecture et bancs du processeur

- `tests/core/test_tensor_playback.cpp` complète T3-RT-01 avec 196 générations couplant image et paramètres. Forcer les deux fenêtres de concurrence, saturer les 64 retraits, puis vérifier les mots de graine, les mémoires et le sélecteur. Conserver toutes les épreuves du modèle natif.
- `tests/tensor-integration/cpu.cpp` prend les réglages du registre et les deux marqueurs de révision en T3. Les nombres de prises, séries, seuils et témoins sonores restent identiques. Les séries T2 conservent leurs entrées historiques.
- `tests/wrapper/TensorProjectTests.cpp`, T3-HOST-01 vérifie les 46 paramètres typés, les sept automatisations, les deux mots de graine exhaustifs, les refus d’apprentissage MIDI, les blocs nuls, découpés et trop grands, les événements transitoires, l’export et l’isolement de deux processeurs. T3-R2-01 compare directement le document, les octets, les écritures JUCE et la génération au cours des opérations sonores, avec liaisons protégées.
- `tools/r2p_gen_texts.py` reproduit le suffixe des 46 références. Titres anglais du § 2 sans préfixe, titres français et deux phrases conformes au § 8. Le contrôle des identifiants internes couvre aussi `tensor.`.
- `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv` et `ui/r2/HelpTexts.inc` conservent leurs 933 entrées précédentes, plus 46, soit 979 entrées. Les seuls ajouts sont les lignes TENSOR. Aucune commande, aucun nouveau libellé graphique.
- Le générateur historique de CSV ne restitue déjà pas 16 références hors TENSOR. Son résultat en zone temporaire n’a servi que pour les nouvelles lignes. Le CSV versionné augmenté a alimenté `tools/r2p_gen_help_inc.py` en zone temporaire. Sur les entrées précédentes, la seule divergence entre cette génération et la table versionnée reste `ui.bar.presets`. Elle est conservée.
- T3-AIDE-01, dans `tests/wrapper/TensorProjectTests.cpp`, compare les 46 références au témoin du plan et aux deux fichiers, avec unicité et absence d’identifiant interne. Chaque texte passe par le compositeur, la mesure et le dessin JUCE en français et en anglais, pour la famille et le pire cas. Il exige 184 variantes sans coupe et une largeur maximale de 360 px. RP-TXT-01 et RP-FIT-01 restent inchangés.
- `tests/wrapper/R2B2Tests.cpp`, ID-UNIQ, exige l’ordre du témoin figé, les 781 identifiants de paramètres et les 74 identifiants du registre, syntaxe et unicité conservées.
- `tests/wrapper/Ui04Tests.cpp`, UI04-INV, passe à 781 identifiants dans l’ordre figé. UI04-COV conserve les 735 commandes, 36 contextes et 1 788 états d’exploration. UI04-BIND garde les 84 OFF sans écriture et contrôle les effets annexes sur les 781 valeurs. Une table témoin explicite des 46 réglages complète les deux contrôles sur le processeur réel, avec nom anglais préfixé TENSOR, type JUCE, valeur, accès, retour, absence d’effet annexe et statuts 7/39. La cartographie indique HOTE SEUL.
- `tests/wrapper/B205Tests.cpp`, AX-01, compare les ensembles exacts vus et accessibles aux 735 commandes historiques et vérifie les 46 autres via le même témoin sur sa propre instance JUCE.
- `tests/wrapper/WrapperTests.cpp`, G-18w, garde les tirages historiques modulo 735. Une seconde campagne repart des mêmes graines avec modulo 781, charge un projet v9 par le chemin réel et vérifie l’émission effective d’une note dans chacune des huit configurations. Les deux campagnes conservent les fréquences, blocs, durées, événements, automatisations, changements de topologie, Panic, contrôles de latence et de finitude, zéro allocation et libération.
T3-STORE-01, dans `tests/wrapper/TensorProjectTests.cpp`, couvre la sauvegarde DAW, réouverture sur une autre instance, identité des octets, son stéréo, prochain RANDOM par `composeTensor`, v1 à v8 sur instance remplie, presets usine et utilisateur avec liaisons v8, export et import, Init et banque. Les refus d’un fichier v9 invalide ou utilisé comme preset vérifient l’état, l’historique, les notifications et la continuité audio pour le rappel DAW refusé.
- `CMakeLists.txt`, `cmake/Plugin.cmake`, `tests/core/main.cpp`, `tests/wrapper/WrapperTests.cpp`, `tests/expected_results.txt` enregistrent les deux nouvelles unités et les neuf résultats. `tests/tensor-integration/check-inventory.sh` exige aussi T3-REF, R1 et CPU. La garde des préfixes Git et les deux générations du registre restent obligatoires.

**Reprise du 14 décembre après le premier FAIL local de T3-HOST-01.** [Accords du propriétaire vers 23 h 37](DA-CYBERNETIC-DAY/DECISIONS.md). Aucun changement du séquenceur ni de seuil.

- `tests/wrapper/TensorProjectTests.cpp`, T3-HOST-01. Le banc initial demandait à tort la réattaque de la note 54 à +64. En accord avec H1-F02 et les deux lots minimaux à Gate fermé, vérifier le relâchement et le compteur d’attaques après chacun des deux lots de 64. Découper le troisième en 1 + 63 pour exiger une attaque unique au décalage 128 et aucune nouvelle attaque sur le reste du lot. Conserver le contrôle de Resync, le retour d’export et Panic.
- T3-HOST-01, même fichier. Comparer un geste JUCE sonore complet sur un fil secondaire puis sur le fil de messages. La valeur doit changer dans les deux cas. Seul le second geste crée une entrée et signale une modification. Vérifier par lecture de P02 que le garde de fil précède toute lecture des indicateurs de l’historique.
- T3-HOST-01 et `tests/support/TensorTestAccess.h`. Appeler la transaction de production de l’envoi 3 sur Rate après un geste sonore. Ramener Rate à la cible par automation avant Undo, puis avant Redo. Chaque franchissement doit déplacer exactement le curseur sans écriture de paramètre, rappel, modification signalée ou publication. Vérifier le retour au geste antérieur, son rétablissement et le témoin positif avec une publication pour un Undo utile. Reprendre par les commandes de l’instance dans T3-UNDO-01 à l’envoi 4.
- Les nouveaux diagnostics de structure et de portée du format v9 (S09, S11) emploient les fragments déjà traduits pour les états et les presets. Aucun changement de la table de traduction ni du contrôle ENG-TEXT.

## TENSOR T3 · envoi 4, actions de l’instance, 15 décembre 2026

Critères écrits avant exécution suivant le [plan approuvé](TENSOR/T3-PLAN.md), § 3 à 6 et 9. L’envoi 3 (`eef2e431`) a donné 17/17 sur ARCH-G4 n° 459, T1 36/36 et T2 21/21. T3-HOST-01 passe après correction du décalage 128 et vérification des deux cas d’historique. ARCH-G4 n° 459 et R2-B2 n° 216 restent rouges sur les 19 échecs connus. BL-FLUID-01 passe, avec sur le n° 216 un pic CREATE à 69,6 ms puis 41,8 ms à la seconde mesure du test. Aucun changement de seuil.

- `tests/support/TensorTestAccess.h` et `tests/wrapper/TensorProjectTests.cpp`. Le geste Rate du scénario T3-HOST-01 utilise maintenant l’entrée de contrôle publique de l’instance. Le relais d’essai privé disparaît, toutes les assertions restent. Vérifier également l’annulation des 44 paramètres séparés et la transaction groupée des deux mots, les limites, le refus d’un accès au son et le rejet d’une configuration invalide sans perte de Redo.
- T3-EDIT-01, même banc JUCE. Les 16 cibles avec suivi de PLAY, gel, sélection manuelle et retour au suivi. Changement de lecture après le début de l’édition, de RANDOM, d’ALTER et du collage. Vérifier la cible, la mémoire brute, les 15 autres mémoires, le compteur et la révision. Contrôler une seule publication par modification, aucune pour copie, refus et neutralité. Isolation entre instances, rappel et prochain tirage exacts.
- T3-R3-01. Vérifier la projection sonore brute et les champs directement, les 735 écritures surveillées, les compteurs, liaisons Source et Via, banque intégrée, état et identité du preset autour des actions TENSOR. RANDOM et ALTER aux sept portées, graine, Reset, édition, collage et historique. Exiger réussites et refus.
- T3-UNDO-01. Alternance geste sonore, RANDOM, banque, ALTER, collage et graine. Comparer les retours arrière et avant à chaque étape, prochain tirage inclus. Exiger une entrée par action, conservation des automations étrangères, absence de boucle de notification, neutralité et refus sans perte de Redo, nouvelle branche, 129 actions et plafond de 64 Mio, restauration valide ou refusée et état propre du preset.
- `tests/expected_results.txt` exige les trois identifiants supplémentaires dans le groupe wrapper. Maintenir les 17 précédents, les deux références, les campagnes CPU, le temps réel, le verrou et l’inventaire. Aucun retrait.

## TENSOR T5 · envoi 0, étape B · 15 décembre 2026

[Décisions du propriétaire](DA-CYBERNETIC-DAY/DECISIONS.md) du 15 décembre. À 13 h 49, « Oui, avant l'envoi 1 (Recommandé) ». Vers 19 h 54, « Oui, je valide (Recommandé) » pour la [méthode écrite au commit 95d88ca](TENSOR/T5-MESURE-CPU.md) et « Oui, une relance aussi (Recommandé) » pour le seul défaut de mesure non concluante du témoin. En cas de relance externe, même passage et même commit, conserver le premier échec. Aucun nouvel essai externe pour erreur technique ou témoin mal jugé.

- `tests/tensor-integration/compare.py` conserve T2-CPU-01 et T3-CPU-01, références, preuves audio, 16 cas chacun, 8 remplacements T3 et 114 688 prises. Sept paires alternées de 2 048 blocs après 256 de chauffe. Limites en points inchangées en médiane et au 95e centile, +0,5 et +1 à vide, +2 et +5 en charge. Pour distinguer une dispersion excessive d’un dépassement reproductible, exiger pour les deux statistiques une largeur des cinq valeurs centrales au plus égale à la limite sur la référence et au double sur les écarts. Conserver le premier essai valide même en échec. Six essais au plus par cas, échec explicite si aucun n’est valide. Durée ajoutée cumulée plafonnée à 12 minutes, dont 570 s de reprises, 120 s de témoin et 30 s de contrôle et clôture. Publier les séries, largeurs, motifs et durées par tentative. Même juge pour le budget audio T5.
- `tests/tensor-integration/cpu.cpp` ajoute au seul pilote candidat deux modes de contrôle. CPU-NEG-01 compare Cross Metal 48 kHz/64 à lui-même, à vide puis en relecture, avec et sans retard contrôlé d’au moins 100 µs par bloc, chauffe comprise. Exiger un dépassement valide des deux limites dans chacun des deux cas, avec identité audio. Échec si le ralenti passe, si la mesure reste incertaine ou en cas d’erreur.
- `tests/expected_results.txt` et `tests/tensor-integration/check-inventory.sh` ajoutent CPU-NEG-01 aux sept résultats obligatoires de portée t2. Exercer les refus de la barrière, y compris témoin absent, dupliqué ou en échec. Aucun retrait, aucune exception ajoutée. Ni produit, ni compilation, ni workflow modifiés.

## TENSOR T5 · envoi 0, étape C · 15 décembre 2026

[Décisions du propriétaire](DA-CYBERNETIC-DAY/DECISIONS.md) vers 22 h 46, « Sur votre Mac (Recommandé) » et « Oui, il enchaîne (Recommandé) ». Vers 23 h, « L idée c est de gagner du temps en le fesant sur le mac seulement. Je te rappelle que je ne compte pas distribuer ». La règle de 23 h 05 remplace celle de 22 h 52. Le Mac du propriétaire devient le seul juge des mesures et des tests de T5. GitHub continue à chaque publication pour information, sans attente de son verdict. RTSan et les tests du manuel restent sur GitHub.

Le [lanceur unique](../tools/passage-mac/README.md) exécute sur un export propre les étapes de la vérification des préfixes T3 à la barrière incluse, avec les références indépendantes, les mêmes options et le même juge CPU isolé. INV-01 est extrait sans modification. Les échecs de référence du Mac sont relevés séparément du refus brut de la barrière selon l’[étape C](TENSOR/CONSIGNE-CODEX-T5.md). La première référence exige le produit et les tests de `beead34`. Chaque lancement est [enregistré](TENSOR/PASSAGES-MAC/REGISTRE.md), y compris en cas d’interruption. Le relevé vaut à identité des six empreintes Git. Aucun test, seuil, inventaire, fichier d’exceptions ou workflow modifié pour cette étape.

## TENSOR T5 · envoi 1 · 15 décembre 2026

Déclaration préalable au passage Mac du [plan § 8](TENSOR/T5-PLAN.md). `CMakeLists.txt` et `tests/t5/CMakeLists.txt` ajoutent le banc sans JUCE de `Main.cpp`, `Support.h` et `Playback.cpp`. T5-CLOCK-01 compare l’horloge à un séquenceur indépendant, T5-OBS-01 les visites et deux tours par piste, T5-RT-01 la publication concurrente, les allocations, l’export, Panic et la suspension. Même banc à la construction instrumentée sur GitHub, avec les témoins existants. Aucun verdict RTSan déduit du Mac.

`tests/t5/render.py` ajoute T5-R1-01 contre le témoin indépendant `755d9a5`, deux fois 84 fichiers et bit inversé. `tests/t5/run.py`, `tests/t5/check-inventory.sh` et `tests/expected_results.txt` ajoutent les quatre résultats de portée t5, avec vérification des sorties, inventaire et essais de refus sur copies. Suivant la règle de 23 h 05, `tools/passage-mac/passage-mac.sh` porte la troisième compilation de référence, les exécutions, l’inventaire complémentaire et la transmission à la barrière. Aucun changement de workflow, de barrière, de liste d’exceptions ni des mesures T2-CPU-01 et T3-CPU-01 qui portent le budget audio de T5.

## TENSOR T5 · envoi 2 · 15 décembre 2026

Déclaration préalable au passage Mac du [plan § 8](TENSOR/T5-PLAN.md). `cmake/Plugin.cmake` ajoute TensorControls aux sources partagées et lie le banc JUCE aux objets de production. `tests/t5/CMakeLists.txt`, `Main.cpp` et `Support.h` séparent les deux exécutables et construisent le témoin graphique sur les objets de la référence T5. Préférences et fichiers de travail isolés. Aucune option nouvelle sur le produit ou les témoins audio.

- `tests/t5/Transactions.cpp` ajoute T5-TX-01 pour les éditions différées et les notifications à travers le processeur réel. `tests/t5/Controls.cpp` ajoute T5-BIND-01 et T5-MICRO-01 pour les contrôles de production, leurs alias, l’hôte et les gestes. Comparer les pixels des commandes historiques des 735 paramètres sonores au témoin `755d9a5`, et vérifier les résultats UI04. L’onglet reste absent de la barre.
- `tests/t5/run.py`, `check-inventory.sh`, `tests/expected_results.txt` et `tools/passage-mac/passage-mac.sh` ajoutent la production des pixels et les trois identifiants à l’inventaire et à la barrière, soit sept T5 obligatoires. La copie publique des relevés abrège le dossier personnel dans le seul message RP-LANG-01. Archive brute intégrale. Aucune modification du juge, des exceptions, des seuils ni des workflows.

## TENSOR T5 · envoi 3 · 16 décembre 2026

Déclaration préalable au passage Mac du [plan § 8 et § 9](TENSOR/T5-PLAN.md). `cmake/Plugin.cmake` ajoute la vue de production sans activer la barre. `tests/t5/Memories.cpp`, `Main.cpp`, `Support.h`, `check-inventory.sh` et `tests/expected_results.txt` ajoutent T5-MEM-01, T5-COPY-01 et T5-LIVE-01 aux sept résultats existants. Éprouver le sélecteur, les mémoires, la copie locale, le transport et la péremption sur les composants et le processeur réels.

Première lecture de la publication TENSOR dans `ui/TensorView.cpp`. Adapter `telemetryInventory`, son analyse des champs `telemetryFields` et `testB206Telemetry` dans `tests/wrapper/B206Tests.cpp` pour TEL-INV et TEL-SRC. Conserver les 89 couples et leurs sources. Ajouter le champ groupé `tensor` à l’analyse et au [CSV](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv), contrôler l’égalité dans les deux sens et le point de prélèvement du Gate. Aucune autre adaptation de contrôle historique à cette étape.

## TENSOR T5 · envoi 4 · 16 décembre 2026

Déclaration préalable au passage Mac du [plan § 8](TENSOR/T5-PLAN.md). `cmake/Plugin.cmake` ajoute TensorGrid et le banc `tests/t5/Grid.cpp`. `Main.cpp`, `Support.h`, `check-inventory.sh` et `tests/expected_results.txt` exigent désormais quatorze résultats, avec T5-PAGE-01, STROKE, GATE et CV. Contrôler les gestes réels sur deux pages et le contenu complet des mémoires, la sélection, la lecture et les visites. Conserver les temps bruts de dessin dans le journal du banc JUCE à titre informatif en prévision de T5-COST-01. Aucun seuil d’affichage de T5 appliqué avant E6.

Préciser dans le [CSV de télémétrie](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv) les champs de la trame commune consommés pour la tête et les observations par piste et par tour. Même prise de TensorView, aucun couple supplémentaire, aucun changement de contrôle historique.

## TENSOR T5 · envoi 4 · T5-CV-01 · 16 décembre 2026

Passage [7906079d-1](TENSOR/PASSAGES-MAC/7906079d-1/resultats.txt) refusé et conservé avec son archive. Dans `tests/t5/Grid.cpp` à la ligne 560 de `7906079d`, le témoin imposait une descente stricte même au centre bipolaire. Décisions du propriétaire vers 1 h 39, [journal](DA-CYBERNETIC-DAY/DECISIONS.md) et [consigne](TENSOR/CONSIGNE-CODEX-T5.md) :

- « Oui, corriger ce test (Recommandé) » (« Le refus reste inscrit au registre, aucun critère ne change, et je contrôle la correction à son prochain rapport. Codex reprend tout de suite. »)
- « Corriger et continuer (Recommandé) » (« Seulement si le test contredit le plan validé ou le moteur d'origine, texte cité à l'appui. Refus gardé au registre. Je contrôle après coup et j'annule si besoin. La nuit n'est pas perdue. »)

[Plan validé](TENSOR/T5-PLAN.md), § 5.3, ligne 148 : « Original sur 16 bits, 0…65 535. curveValueAt et curvePercent, centre 32 768. Accrochage UNI 1/256 et BI 3/215 de la hauteur utile. » § 8, T5-CV-01, ligne 322 : « Bornes, accrochage de part et d’autre du centre et zéro exact, interpolation, édition isolée de C/D avec B absent ou ancien. » Voir aussi `source/tensor/PatternStroke.h`, lignes 41 à 55 et 224 à 235.

Ancienne assertion :

```cpp
for (int n = 1; n < 32; ++n) T5_CHECK(lane.original[first + n] < lane.original[first + n - 1]);
```

Nouvelle vérification des 32 colonnes sur chacune des deux pages :

```cpp
// Diagonale de 32 colonnes : calcul rationnel indépendant du tracé natif.
// La valeur avant accrochage est 3/4 - n/62, soit (93 - 2n)/124.
T5_CHECK(tensor::curveZeroSnap == 1.f / 256 && tensor::curveBipolarZeroSnap == 3.f / 215);
const auto snapped = [bi](int n) {
  return std::abs(31 - 2 * n) * (bi ? 215 : 256) < 124 * (bi ? 3 : 1);
};
for (int n = 0; n < 32; ++n) {
  const int expected = snapped(n) ? 32768 : ((93 - 2 * n) * 65535 + 62) / 124;
  const int current = lane.original[first + n];
  T5_CHECK(current == expected);
  if (n == 0) continue;
  const int previous = lane.original[first + n - 1];
  if (bi && snapped(n - 1) && snapped(n))
    T5_CHECK(previous == 32768 && current == 32768);
  else
    T5_CHECK(current < previous);
}
```

L’écart au centre des colonnes 16 et 17 est 1/124. Elles valent 33 296 puis 32 239 en UNI et 32 768 puis 32 768 en BI. Ailleurs la décroissance stricte est exigée. Les vérifications du geste, des octets et des deux côtés du centre restent intactes. Aucun changement du produit ni du critère.

## TENSOR T5 · envoi 5 · 16 décembre 2026

Déclaration préalable au passage Mac du [plan § 5 et § 8](TENSOR/T5-PLAN.md). `cmake/Plugin.cmake` ajoute TensorCompose et TensorDiagnostic à la vue de production et les bancs `tests/t5/Composition.cpp`, `Diagnostic.cpp` et `History.cpp` à l’exécutable JUCE. `Main.cpp`, `Support.h`, `check-inventory.sh` et `tests/expected_results.txt` ajoutent T5-PITCH-01, DRIFT, SCOPE, COMPOSE, DIAG, UNDO et ISOL. Vingt et un critères exigés. Les quatorze précédents et les contrôles historiques restent intacts.

Vérifier la mutation, les demi-vies et l’avancement contre le séquenceur natif, les versions et portées de composition, l’écriture réelle du diagnostic sur des fichiers temporaires avec choix simulés, le prochain tirage, l’historique commun et la séparation du son et du morceau. Même lecture de télémétrie, mêmes limites CPU. Les temps de dessin de la grille restent informatifs jusqu’à E6.

## TENSOR T5 · envoi 6 · 16 décembre 2026

Déclaration préalable au passage Mac du [plan 08b4cb7, § 8 et § 9](TENSOR/T5-PLAN.md). La barre monte le quatrième espace. Les trois parcours antérieurs restent exigés. L’observation de TENSOR s’ajoute à chaque témoin concerné. Mesurer séparément la part historique des refus concernés et celle du nouvel espace. Les motifs de référence restent ceux du [relevé de l’envoi 5](TENSOR/PASSAGES-MAC/a933096f-1/resultats.txt).

### Contrôles historiques prévus au § 9

Les 20 fichiers suivants sont sous `tests/wrapper/`. Le tableau reprend les 60 identifiants et les raisons de leur adaptation dans le plan approuvé. Les 36 contextes et 1 788 états existants restent couverts. Les quatre sous-contextes de DRIFT ajoutent 296 états. Les 46 paramètres graphiques s’ajoutent aux 735 témoins sans se substituer à la vérification des 46 accès hôte. Aucun retrait ni nouvel échec admis.

| Fichier | Critères concernés | Adaptation et exigences conservées |
|---|---|---|
| `Ui04Tests.cpp` | UI04-COV, UI04-INACT, UI04-BIND, UI04-ALIAS, UI04-NAV, UI04-CLIP, UI04-PANIC, UI04-OPEN, UI04-RT, UI04-DSP, UI04-DECO, UI04-OPS | contexts, testUi04Coverage, Layout, Runtime et Operations. Décompte ci-dessous, vérification des alias et contrôles OFF. Navigation 24 × 40 sans écriture ni destruction, contrôle des coupes 12 × 40. Garder les 12 contrôles PANIC et ajouter ceux de TENSOR. 100 cycles d’ouverture, 300 × 256 stéréo, zéro allocation, bits identiques. Distinguer les nouvelles actions par identifiant exact. |
| `B204Tests.cpp` | P1-APPLY, B204-APPLY | testB204Application, visit, record et explore à profondeur 3. Exiger bijection des légendes et options pour 735 + 46 et des nouvelles occurrences, variantes et commandes hors registre. Conserver les listes fermées, les traces et les motifs antérieurs. |
| `B205Tests.cpp` | AX-01, AX-03 | testB205Accessibility et axCheck. Garder 735 témoins et 46 accès hôte, ajouter 46 graphiques sans compensation arithmétique. Titre du registre exact, rôle, valeur, cible clavier et nouveaux types contrôlés sur 12 configurations. |
| `B206Tests.cpp` | TEL-INV, TEL-SRC | telemetryInventory et testB206Telemetry. Conserver les 89 lectures et leur source. Ajouter les couples fichier/champ exacts du § 3, y compris les champs groupés, à l’analyse et au CSV. Exiger égalité dans les deux sens, classes A/B seules, aucun accès direct à engine(), point de prélèvement nommé et zéro donnée inventée. |
| `B207Tests.cpp` | ROB-CONC | testB207Robustness. Aux 30 cycles concurrents ajouter 10 cycles TENSOR. Même vérification de l’état, aucun blocage, rappel sur éditeur détruit ou instance résiduelle. |
| `CoverageTests.cpp` | COV-R1 | testCoverageR1, lotFor, spaceNames et classify. 432 passages historiques plus 48 nouveaux. Conserver les 9 dénominateurs et motifs historiques par famille, compter séparément toutes les occurrences T5 attendues, y compris les sélecteurs compacts. Aucune classification par défaut dans une famille vide. |
| `HudTests.cpp` | HUD-CTX | testHudIntegration. Ajouter le couple espace 3, onglet 0 aux deux couples actuels sur les trois zooms. Comparer les pixels opaques sur surfaces non vides. Zéro nouvel écart, recadrage ou transformation hors périmètre. |
| `R2B2Tests.cpp` | ID-UNIQ, LBL-TABLE | testR2B2Foundation. Conserver le préfixe 74 identifiants hors paramètres et 2 957 occurrences, dont 537 options. Exiger exactement les ajouts validés, 641 options au total. Ordre, unicité, familles, unités, validation et clés inchangés. |
| `R2CTests.cpp` | BAR-R1, BAR-AUTO, WS-P13, WS-P15 | testR2CBar. 18 → 24 cas taille/état/espace et 72 → 96 avec zoom. Garder les 48 cas BAR-01. PANIC ≥ 60 px, PEAK ≥ 180, UNDO et REDO ≥ 50, mêmes emprises à tous les zooms et libellés complets. Vérifier les 4 onglets et AUTHORIZE aux seuils. |
| `R2DTests.cpp` | MOUNT-TAB | testR2DMountTab. Ajouter l’espace 3 aux détours par 1 et 2. Garder 60 rafraîchissements, aucun cache de monture caché et zéro pixel d’écart à 2× au retour au même état. |
| `R2ETests.cpp` | T2-UI-01, INS-INV, INS-ORD, INS-FORM, INS-BAND, WS-I02, WS-I07, WS-I10, HUD-KEYS, HUD-TITLE | testTensorInspector, testR2EInventory, InspectorOrder, InspectorForm et HudKeys. Étendre 36 → 48 sélections, 9 → 12 configurations, 54 → 72 passages d’ordre, 45 → 60 de forme. Conserver les constats et seuils distincts, 300 px, bande basse, six actions visibles, 60 cas HUD avec 5 passages. T2-UI-01 reste émis une seule fois, avec tous ses témoins. |
| `R2FTests.cpp` | ROB-ASYNC | testR2FAsync. Conserver les 30 cycles et en ajouter 10 avec TENSOR, menus et dialogue différé. Zéro utilisation après destruction, aucune fuite de rappel, aucun blocage. |
| `R2GTests.cpp` | RG-INV, RG-OFF, RG-HIDE, RG-REST | testR2GInventory et testR2GProdA. Ajouter le 17e contexte en fin des deux tables, indices antérieurs fixes. Trois états × 30 lectures, témoins OFF/ON, repos ≤ 1/30, aucune reconstruction ou invalidation masquée. Garder collecte 1/1 et mesure au retour. |
| `R2ITests.cpp` | RI-TIP-01, RI-TIP-02, RI-TIP-03, RI-INSP-05 | testTooltips et testInspector. 6 × 40 contextes, plus de 20 bulles, largeur et bords, coins et centre à 960 × 640. Étendre le relevé Inspector à 4 × 2, médiane de 5. Conserver le statut de constat des mesures non jugées. |
| `WrapperTests.cpp` | UI-01w, AUT-08 | testUiCoherence et testAutonomyWrapper. Garder les vues, sélections et tailles historiques. Ajouter TENSOR réellement monté, titre et identifiant exacts, état et suspension inchangés. Aucun point d’entrée local dans ce fichier. |
| `GestureTests.cpp` | TRK-G, TRK-MAP, TRK-TABS | runTrackContract. Conserver les parcours existants puis inclure le 4e espace, sa géométrie, ses listes et le choix effectif de la quatrième touche. Événements réels aux zooms 75, 100 et 150, une ouverture et une fin par geste. |
| `NeuralCellTests.cpp` | NC-G | testNeuralCellIntegration. Parcourir 12 × 40 contextes. Ajouter les bascules et actions T5 avec leurs motifs fermés. Zéro nouvelle coupe ou commande bloquée sans justification. |
| `R2OTests.cpp` | MO-RING-01, MO-DND-01, MO-RING-GAP-01 | testR2ORings, testR2ODragDrop et testRingGap. Garder trois espaces de destinations valides, six poignées, 21 sources et 1,5 px. Dans le quatrième, vérifier le refus de toute destination TENSOR et l’absence d’anneau parasite. |
| `R2PTests.cpp` | RP-TXT-01, RP-OFF-01, RP-FIT-01 | scopeContexts, probesOf, testR2PText, testR2POff et checkBubbleFit. Quatrième onglet, chacune des zones, 781 paramètres, plus de 300 sondes, deux langues, 4 aides de sources préservées, 3 916 variantes antérieures plus toutes les nouvelles à ≤ 360 px. Afficher le compte réel au lieu du nombre 812 périmé. Préserver le désaccord ui.bar.presets. |
| `R2TTests.cpp` | RT-MENU-01 | testMenuT. Étendre perSpace à quatre, au moins un menu de commande continue contrôlé dans chacun, zéro identifiant interne affiché dans les titres. Conserver la redirection de l’ancien onglet 2 d’ENGINEERING vers SOUND DESIGN › MATRIX. |

### Ajustement hors tableau · RP-GEST-01

Décision du propriétaire du 16 décembre vers 6 h 50, [journal](DA-CYBERNETIC-DAY/DECISIONS.md) et [consigne](TENSOR/CONSIGNE-CODEX-T5.md) :

« Oui, et pour tout oubli du même genre (Recommandé) » (« Même ajustement minimal si un autre ancien contrôle oublié par le plan bute sur le quatrième onglet. Ses mesures et ses exigences restent identiques. Je contrôle chaque cas après coup. Évite un nouvel arrêt. »)

`tests/wrapper/R2PTests.cpp`, fonction `testR2PGestures`, ligne 1128 de `7be10546`, ligne 1199 de l’envoi 6. Le filtre à trois onglets ne trouverait plus la barre et remplacerait les deux gestes par « onglets de page introuvables ». Seul l’effectif du filtre passe de trois à quatre.

```diff
-    return t.count() == 3 && t.helpAt(t.tabBox(0).getCentre().toInt(), help::Lang::En, s) && s.ref == "ui.bar.tab.performance";
+    return t.count() == 4 && t.helpAt(t.tabBox(0).getCentre().toInt(), help::Lang::En, s) && s.ref == "ui.bar.tab.performance";
```

Conserver le premier onglet PERFORMANCE, le clic sur le deuxième (espace 1), la flèche droite (espace 2) et le retour par la flèche gauche. Attendu du Mac identique à la ligne 622 du relevé E5, FAIL, 80 gestes, 31 familles et un seul écart « ecran d'enveloppe : Glisser un point : temps et niveau ». Les gestes de TENSOR sont vérifiés dans T5-BAR-01. Aucun autre contrôle historique ajouté au tableau.

### Sept critères supplémentaires et preuves

- `cmake/Plugin.cmake`, `tests/t5/Main.cpp` et `Support.h` raccordent les sept contrôles à l’éditeur de production et à un hôte JUCE de test. `tests/t5/Editor.cpp` exerce BAR, LAY, STYLE, INS, KEY et HELP, avec captures 1× et 2×, historique commun, clavier, accessibilité et fermetures différées. BAR compare les textes à la largeur de l’étiquette réellement positionnée. Les onglets sont vérifiés aux deux bords de chaque touche. Les noms et les quatre références sont contrôlés ici.
- `tests/t5/Cost.cpp` exerce COST. Quatre séries à 30 Hz, 30 lectures de chauffe, 300 mesurées, 30 au repos et 30 masquées. Toute invalidation depuis le début du cycle est incluse, y compris pendant le service du processeur. Pour chaque série, médiane ≤ 8 ms et 95e centile ≤ 16 ms du rafraîchissement et du dessin. Conserver les contraintes sur les plaques et les surfaces du § 8.
- `tests/t5/run.py` conserve les captures et les journaux de coût dans l’archive. `check-inventory.sh` et `tests/expected_results.txt` exigent les 28 identifiants cumulés. Même barrière et mêmes listes d’exceptions.
- `tools/gen_ui_labels.py` et `docs/TENSOR/T5-LABEL-ADDITIONS.csv` complètent la nomenclature avec 69 identifiants hors registre et 230 occurrences dont 104 options. `tools/r2p_gen_texts.py`, `R2P-TEXTES.csv` et `R2P-LIGNES.csv` étendent les aides de 95 textes et cinq lignes selon le § 7. Les quatre préfixes des fichiers générés de `ui/r2/` restent entiers.
- `B2-06-TELEMETRY-INVENTORY.csv` déclare la lecture de `MainEditor.cpp` pour la valeur jouée de Pattern dans l’Inspector, y compris lorsqu’il reste épinglé hors de TENSOR. Le contrôle réciproque porte désormais sur 91 couples fichier/champ.

## TENSOR T5 · envoi 6 · après le refus 9c86db48-1 · 16 décembre 2026

Décision du propriétaire vers 7 h 30, [journal](DA-CYBERNETIC-DAY/DECISIONS.md) et [consigne](TENSOR/CONSIGNE-CODEX-T5.md) : « Corriger son code et continuer (Recommandé) » (« Les anciens contrôles et leurs seuils ne changent pas : c'est le code neuf qui s'y plie. Même règle ensuite : Codex ne s'arrête plus quand un contrôle trouve un défaut dans son code de l'envoi en cours. Je vérifie tout après coup. »).

**Préparation de T5-LAY-01.** [Plan 08b4cb7, § 4, ligne 110](TENSOR/T5-PLAN.md) : « 960 × 640, 1 440 × 900 et 1 920 × 1 200, chacun aux zooms 75, 100, 125 et 150 %, avec et sans Inspector, autorisé et suspendu, soit 48 configurations de base. » La ligne 265 de `tests/t5/Editor.cpp` distinguait seulement le dossier de travail. Le constructeur de `tests/t5/Support.h:104` prend par défaut la valeur false. Transmettre l’état réel dans les deux séries. L’assertion de la ligne 277 sur AUTHORIZE et la suspension reste entière.

```diff
-  Fixture f(suspended ? "sizes-paused" : "sizes");
+  Fixture f(suspended ? "sizes-paused" : "sizes", suspended);
```

**Corrections du produit.** WS-P13 (UNDO 47 px), T5-BAR-01 (message à 960 px) conduisent à réserver les actions et la navigation dans `ui/MainEditor.cpp` avant la répartition des textes. T5-LAY-01 (RATE 65 points) et TRK-MAP (12 écarts de géométrie) conduisent à conserver les 70 points de RATE dans `ui/TensorView.cpp`. Aucun changement d’assertion, de police, de seuil, de contrôle historique, du juge CPU ou de la barrière. Passage refusé conservé, nouveau commit soumis au lanceur Mac.

## TENSOR T5b · envoi 1 · 16 décembre 2026

[Plan 6a28fb1, §§ 3, 7, 8 et 9](TENSOR/T5B-PLAN.md), [feu vert du propriétaire vers 11 h](DA-CYBERNETIC-DAY/DECISIONS.md). Avant le passage, conserver le produit à 781 paramètres et vérifier sa capacité à servir de témoin indépendant quand le format changera.

- `tests/tensor-integration/drivers.cmake`, `sbd_add_comparison_drivers`. Réserver `T5B_REFERENCE` à la construction séparée de `c76bf80`. Refuser toute confusion avec le candidat.
- `tests/tensor-integration/reference.cpp`, `version9`. Ouvrir la production des 16 familles au témoin à 781 paramètres et format 9. Même contrôle de décodage et réécriture canonique.
- `tests/tensor-integration/compare.py`, `states` et `main`. Pour T3-REF-01, exiger un quatrième répertoire de référence Mac, des exécutables distincts et les mêmes 16 états v9 au caractère près entre témoin et candidat, avec les deux SHA-256 par fichier. Conserver les 388 témoins, échanges v8, 16 refus v9 de `1a049546`, T2-REF-01 et les huit résultats de la portée t2. Juge et limites CPU inchangés.
- `tools/passage-mac/passage-mac.sh` et son `README.md`. Garder les trois empreintes du préfixe 735 et ajouter les trois du préfixe 781. Vérifier les arbres source et plugin du nouveau témoin avant construction. Charger le bundle Release local sans l’installer, exiger la sortie normale de la suite hôte complète et cinq succès uniques G-20a, G-20, G-22, G-21, G-19h en annexe. Conserver les 658 critères de la barrière et les annexes antérieures.
- `.github/workflows/arch-g4.yml`. Mêmes trois préfixes supplémentaires et même écrivain v9 indépendant pour les échanges d’états. Conserver les jobs et le lancement automatique.

Aucun retrait, aucune exception ajoutée, aucune modification du moteur, des seuils, du juge des résultats ou de `tests/known_failures.txt`.

### 16 décembre 2026 · TENSOR T5b, envoi 2 · déclaration préalable

Autorisation de 11 h, plan [6a28fb1](TENSOR/T5B-PLAN.md), §§ 6 à 10. Les modifications ci-dessous décrivent le périmètre prévu avant passage. Un résultat n’est acquis qu’après contrôle sur le Mac. Les 91 identifiants historiques des 44 fichiers gardent leur portée et leurs limites. Pour retrouver les anciennes scènes jouées, activer explicitement le bouton avant le premier bloc. Les témoins v9 sont produits par le code de `c76bf80`. Les séries nouvelles s’ajoutent aux tirages antérieurs.

| Fichiers dans `tests/` | Identifiants | Adaptations prévues selon le § 7 |
|---|---|---|
| `core/expected_param_ids.txt` | REG-ID | Liste lue par `testRegistry` de test_g4.cpp inchangé. 781 → 782 dans le même ordre, ajout unique `tensor.enabled Bool 10`. Conserver les 22 v1. |
| `host/expected_vst3_param_ids.txt`, `host/HostTests.cpp` | G-22 | Table et `main`, 781 → 782, ajouter la paire § 3. Conserver la correspondance par nom, exiger aussi l’ordre hôte et 47 indicateurs au lieu de 46, 8 vrais aux seuls indices prévus et 39 faux. |
| `core/test_g43_d2.cpp` | D2R-01 | `testD2Regenerative`, 735 + 46 → 735 + 47. D2 aux indices 695–700 inchangés. |
| `core/test_g43_z.cpp` | ZC-01 | `testZ`, même extension du total, Z 701–702 et anciennes énumérations identiques. |
| `core/test_r2t.cpp` | RT-FMVOL-01 | `testFmVolumeRegistry`, même extension du total, FM Volume reste le dernier sonore à 734. |
| `core/test_state.cpp` | G-03a, G-03b | `testDefaultAndRoundTrip/testRefusals`, garder 300 historiques et 300 v9, ajouter 300 v10 à 782. Versions futures 10 → 11 en conservant le faux v10 incomplet, 16 → 17 refus sans effet. Presets limités à 735. |
| `core/test_g4_features.cpp` | ST-01, ST-03, G-15c | `randomState/testStateV2`, 300 par série 33/37 sources, 735/781 conservés, plus 782 avec bit indépendant. 23 → 24 refus dont faux v10 et futur 11. `testBoundsExtended`, garder les 200 sons et les 200 avec TENSOR actif de deux secondes, ajouter le nouveau domaine séparément, gains ≤ 0 dB et mêmes gardes. |
| `core/test_engine.cpp` | G-15 | `testBounds` et préparation `tensor_bounds`, idem 200 + 200 de deux secondes, suite aléatoire identique, activer les 200 TENSOR. Ajouter des bascules sans remplacer ces rendus. G-15b garde ses 22 v1. |
| `core/test_g41_audit.cpp` | AUD-01 | `runAuditTests/auditTensor`, 772 → 773 effets mesurés dont 46 → 47 TENSOR, 9 exceptions, zéro muet. Activer les 46, borner les 24 DRIFT à D Level, éviter un cinquième canal. Pour le dernier, même clavier non nul et séquence active, comparer les deux états avec le seuil historique. |
| `core/test_tensor_state.cpp` | T2-STATE-01 | `formats/roundTrip`, 576 allers-retours v8 conservés. Représenter le projet v8 avec liaison par ON, preset sans bit. Tester en plus OFF explicite v10, retrait du dernier lien ON puis OFF pour les retours v7/v6. Conserver les faux v9/v10 et ajouter futur 11. |
| `core/test_tensor_project.cpp` | T3-REG-01, T3-SEED-01, T3-STATE-01, T3-BAD-01 | `table/registry/run/playback`, 46 v9 + 1 v10, 781 → 782, 7/39 → 8/39. Activer les vecteurs, conserver 262 144 paires, retenue et 6 × 2 × 512 lots. `complete/clearProject/section/roundTrip/historicalStrings/stateTests/badTests`, conserver le corpus v9 indépendant, 267 différences isolées, 300 tirages, 2 070 refus dont 1 663 troncatures. Ajouter v10, 3 cas isolés du bit en plus des 267, 300 tirages, 16 mémoires, variantes des sections et tous les rejets v10. Distinguer v8 implicite et OFF explicite. |
| `core/test_tensor_voice.cpp` | T2-NOTE-01, T2-TIE-01, T2-VOICE-01 | `Voice::prepare`, activer. Préserver hauteurs extrêmes, durées et Gate, Tie et ruptures, enveloppes, 108 confrontations et 128 touches. |
| `core/test_tensor_offline.cpp` | T2-OFF-01 | `Run::Run`, activer. Deux exports de 384 lots et retour direct, mêmes notes et reliquats. |
| `core/test_tensor_safety.cpp` | T2-SAFE-01, T2-RT-01 | `Bench::Bench`, activer. Conserver les 1 024 événements, CC, pédale, Drone, Panic, 400 lots, masque 15 et zéro opération interdite. |
| `core/test_tensor_mod.cpp` | T2-MOD-01 | `Instance::Instance`, activer. Préserver les 73 728 points, 64/16, quatre interrupteurs individuels et écart ≤ 10⁻⁶. |
| `core/test_tensor_playback.cpp` | T3-PAT-01, T3-RT-01 | `Machine::Machine/pairedImages`, activer. 16 mémoires, 8 218 lots, 382 attaques, 196 générations et 640 publications conservés. |
| `tensor-integration/render.cpp` | T2-R1-01, T3-R1-01, T5-R1-01 | `render/EmptyPass::observe`, préserver pour chaque référence 84 cas normaux au défaut OFF et 84 à pont vide réellement forcé en ON, avec contrôles des lots et découpes. Témoins `b4d73b8`, `1a049546` et `755d9a5`, mêmes presets et bit corrompu détecté. |
| `tensor-integration/cpu.cpp` | T2-CPU-01, T3-CPU-01, CPU-NEG-01 | `runSeries/Images`, vide par défaut OFF, chemins actifs et témoins correspondants ON, y compris relecture, image, stable, remplacement et ralentissement. Choisir avant la boucle de mesure. Zéro changement du chronométrage, juge, ordre ou limites § 6.3. |
| `tensor-integration/reference.cpp`, `tensor-integration/compare.py`, `tensor-integration/drivers.cmake` | T2-REF-01, T3-REF-01 | `version8/version9`, `states` et appel principal, `sbd_add_comparison_drivers`. V8 projet à liaison côté candidat avec ON implicite, mêmes octets. Garder les 388 témoins, 16 refus v8 par `b4d73b8`, 16 v8 croisés avec `1a049546`. Les 16 v9 distincts viennent désormais de `c76bf80` et restent refusés atomiquement par `1a049546`. Les faire migrer par le candidat. Vérifier en plus les refus v10 par `c76bf80`. Isoler les définitions de compilation par version. |
| `wrapper/WrapperTests.cpp` | G-18w, G-06w, G-21w, G-22w, UI-01w | `realtimeCampaign/testRealtimeAndLatency`, conserver campagnes 735/781, 8/8 notes avec ON, ajouter 782, zéro allocation, latence inchangée sur quatre fréquences et deux blocs. `testState/testIdentity/testUiCoherence`, v10 et futur 11 en plus des anciens, 781 → 782, 46 → 47 titres et identifiants, 28 → 29 visibles, trois tailles et 112 sélections plus la nouvelle. |
| `wrapper/TensorTests.cpp` | T2-HOST-01, T2-STORE-01, T2-UI-01 | `checkTransport/checkKeyboard`, activer les parcours joués, garder le clavier seul, événements 17/143, découpe 17 + 47 et 16 vides. `testTensorStore`, activer avant RUN et conserver ON dans l’état témoin v8 à liaisons seules, masque 12, 8 liens et preset v8 intacts. Ajouter la variante projet OFF v10. `testTensorInterface`, activer les observations de polarité. |
| `wrapper/TensorProjectTests.cpp` | T3-HOST-01, T3-EDIT-01, T3-STORE-01, T3-AIDE-01, T3-R2-01, T3-R3-01, T3-UNDO-01 | `typed/Machine::prepare/playback/history/Bench/allTargets`, 44 → 45 paramètres isolés plus paire de graine, 54 à 128, 256 changements PLAY et 32 rappels actifs. `document/legacy/run/restore`, v9 lu et v10 écrit, v8 avec liaison ON, 47 notifications suivies, une par valeur changée. `testTensorProjectHelp`, 46 → 47, 184 → 188 variantes bilingues. `filled/Witness/combinations/tensor_project_r3::run/reset/chronology/checkTensor/budget`, 47 bases et 782 indices. Préserver 558 tirages, 160 Evolve, 12/63 liens, 129 actions et 64 Mio. |
| `wrapper/Ui04Tests.cpp` | UI04-INV, UI04-COV, UI04-INACT, UI04-BIND, UI04-ALIAS, UI04-NAV, UI04-CLIP | `tensor_host_access::expected/verify/testUi04Coverage`, 781 → 782, 46 → 47 hôte, 54 → 55 alias au total. Par piste 22 → 23 communes + 6, 11 → 12 booléens, 9 choix et 71 options. 74 → 75 états, 296 → 300 dans TENSOR, 2 084 → 2 088 sur 40 contextes. 80 → 84 retours supplémentaires, 84 verrous sonores inchangés. `testUi04Layout`, 960 vues, 261 sélections conservées, 1 376 → 1 424 cibles TENSOR sur 48 vues. Isoler l’ajout des 20 484 historiques et des 646/68/36 défauts connus. |
| `wrapper/B204Tests.cpp` | P1-APPLY, B204-APPLY | `testB204Application/visit/record/explore`, 296 → 300 états TENSOR, 46 → 47 commandes et alias, 52 → 53 libellés de paramètres avec variantes, 104 options et 64 actions/navigation inchangées. P1 reste à 424. Table 3 187 → 3 188, P2 +1. Préserver à part les 4 absences, 17 non appliqués et 46 hors table. |
| `wrapper/B205Tests.cpp` | AX-01, AX-03 | `testB205Accessibility/axCheck`, 781 → 782 titres, rôles et valeurs, 2 084 → 2 088 états, 46 → 47 hôte. 28 → 29 visibles sur 48 vues. Zéro écart TENSOR de focus ou d’accessibilité. |
| `wrapper/B206Tests.cpp` | TEL-INV, TEL-SRC | `telemetryInventory/testB206Telemetry/tapTensor`, activer pour les mesures. 89 historiques + 2 T5 = 91 lectures dans 13 fichiers, 55 champs inchangés. Vérifier RUN, Gate 112/127, NEXT, RESYNC, fraîcheur à 29 et péremption à 30. Aucune lecture audio ajoutée. |
| `wrapper/CoverageTests.cpp` | COV-R1 | `testCoverageR1`, DRIFT limité à 757–780, nouveau cas terminal. 46 → 47 identités, une touche de plus par vue. Conserver les 432 contextes historiques et les 48 de TENSOR, 288 menus et 48 Panic. |
| `wrapper/NeuralCellTests.cpp` | NC-G | `testNeuralCellIntegration`, 11 → 12 bascules par contexte et 43 → 44 identifiants distincts sur les 48 contextes TENSOR (15 + 12 + 17). Vérifier séparément les 48 cellules nouvelles, toutes visibles et lisibles. |
| `wrapper/R2B2Tests.cpp` | ID-UNIQ, LBL-TABLE | `testR2B2Foundation`, 781 → 782, registre 74 + 69 inchangé. Garder séparément les empreintes des 2 957 et des 230 lignes, vérifier les dix champs de l’unique ajout P2. Total 3 188 dont 47 commandes TENSOR, 6 variantes, 104 options, 74 autres. 641 options globales, P2/P3 2 763 → 2 764. |
| `wrapper/R2OTests.cpp` | MO-DND-01, MO-POL-01 | `testR2ODragDrop/tensorPolarity/testR2OPolarity`, 966 → 987 refus de dépôt (47 × 21), activer pour les deux masques, mêmes valeurs à 10⁻⁶ et anneau à 1 px. |
| `wrapper/R2PTests.cpp` | RP-TXT-01, RP-FIT-01 | `testR2PText/checkBubbleFit`, 1 074 → 1 075 textes, 781 → 782 paramètres, 8 sondes de plus sur quatre pistes et deux modes. Garder le conflit ui.bar.presets et les 44 absences historiques à part. 3 916 + 380 + 4 = 4 300 bulles au lieu de 4 296, plafond 360 px. |
| `t5/Playback.cpp` | T5-CLOCK-01, T5-OBS-01, T5-RT-01 | `Player::prepare/rt::exportAndStop`, activer les scènes jouées, conserver réattaque de 54 à 128, quatre observations et 2 × 100 000 blocs, Panic et suspension. |
| `t5/Transactions.cpp` | T5-TX-01 | `playAdvances/callbacks`, activer sans geste du banc, PLAY 2 → 5 reste vérifié sans ajouter d’Undo. |
| `t5/Controls.cpp`, `t5/Main.cpp` | T5-BIND-01 | `table/Pair::binding/committed/bindTest` et message du banc. 46 → 47 commandes et alias, 14 → 15 booléens, 17 entiers, 15 choix, 104 options, 7 → 8 gestes automatisables (début, valeur, fin pour 735–741 et 781, valeur seule pour les 39 autres), indices de graine 748/749 intacts. Comparaison pixel des 735 conservée. |
| `t5/Memories.cpp` | T5-MEM-01, T5-COPY-01, T5-LIVE-01 | `choices/boundary/copy/live`, activer la lecture des 16 mémoires et le suivi avant les prises, sans changer l’édition épinglée, les cibles ou la fraîcheur. |
| `t5/Grid.cpp` | T5-PAGE-01, T5-STROKE-01, T5-CV-01 | `follow/frozen/visits/drawings`, activer pour les visites et déplacements, deux pages, quatre courbes, deux tours, quatre calages temporels conservés. |
| `t5/Composition.cpp` | T5-PITCH-01, T5-DRIFT-01 | `Generation::init`, activer pour entendre et observer les séquences. Conserver tirages et les 24 seuls réglages de Drift. |
| `t5/History.cpp` | T5-UNDO-01, T5-ISOL-01 | `chronology/soundEdits/isolation`, 781 → 782 écouteurs, 46 → 47 bases comparées, v9 historique lu et v10 écrit, v7 et protections identiques. Activer les scénarios avec transport. |
| `t5/Support.h`, `t5/Editor.cpp` | T5-LAY-01, T5-STYLE-01, T5-INS-01, T5-COST-01, T5-KEY-01, T5-HELP-01 | `Fixture::scene` dans Support.h, `reference/targets/layTest/styleTest/insTest` dans Editor.cpp, activer le témoin V1 de lecture A3, NEXT A6, pas 13, sélection 07. 28 → 29 visibles dont 8 Micro, 46 → 47 alias, aucun canal E. Le coût reprend cette scène par Support.h sans modifier Cost.cpp. `keyTest`, accessibilité et parcours avec Tab supplémentaire. `Checks::corpus/registry/helpTest`, 46 + 1 commandes, 184 → 188 variantes, 1 075 entrées, garder les 56 patrons et cinq lignes. |

Les 17 critères du § 6 sont ajoutés dans `tests/expected_results.txt` avec leurs producteurs `tests/t5b/Audio.cpp`, `Render.cpp`, `Editor.cpp` et `run.py`. `check-inventory.sh` vérifie le décompte et les refus sur copie. Le diagnostic isolé `--transient` sert à comparer la descente OFF, le retrait physique et le relâchement ordinaire avant une éventuelle campagne complète. Aucun résultat de campagne ne peut en être déduit.

`CMakeLists.txt`, `cmake/Plugin.cmake`, `tools/passage-mac/passage-mac.sh` et son `README.md` ajoutent les cibles, journaux et annexes du § 8. `.github/workflows/arch-g4.yml` complète l’inventaire et le volet RTSan séparé. Les générateurs `tools/gen_params.py`, `tools/gen_ui_labels.py` et `tools/r2p_gen_texts.py` ne prévoient que les ajouts terminaux du § 8. Aucune modification du juge, des seuils ni des échecs connus.

### 16 décembre 2026 · TENSOR T5b · envoi 2 · déclaration préalable du fondu

Décisions du propriétaire du 16 décembre 2026 vers 12 h 26 « Étudier un fondu court (Recommandé) » puis vers 14 h 04 « Fondu de 5 ms » et « Oui, autoriser (Recommandé) » pour Engine::renderSegment (« Seule cette fonction s'ajoute. Si une autre devenait nécessaire, Codex s'arrête et demande. »). [Journal](DA-CYBERNETIC-DAY/DECISIONS.md) et [étude 16267371](TENSOR/T5B-FONDU.md). Seule l’identité immédiate au retrait physique au front est remplacée (registre CSV, ligne 19). Pour les critères NOTE et MATRIX de `tests/t5b/Audio.cpp`, conserver le retrait physique en contre-épreuve et appliquer les quatre points suivants dans les deux sens, durée fixe de 5 ms. Compléter TIME, RUN et RT pour les transitions, sans retrait.

1. **Avant et pendant.** Historique stéréo identique jusqu’à k = −1. Note, Gate, CC64, priorités et relâchement ordinaires inchangés à k = 0. Le banc calcule séparément la progression et les contributions, sans appeler l’aide du produit. Même ordre arithmétique en double, sans contraction flottante. Comparer à chaque échantillon les valeurs par identifiant de liaison et le résultat des sommes, y compris inversion, décalage, lissage, Via à 0 %, macros et destination partagée. Aucune tolérance ajoutée. Pas de valeur antérieure à la première visite au retour.
2. **À k = N.** À la descente, exiger +0 exact pour chaque contribution retirée et égalité au bit près des destinations avec le graphe sans ces lignes, nourri des mêmes sources courantes, mêmes bases et mêmes événements. Conserver en parallèle l’historique des liaisons survivantes et du graphe cible. Comparer aussi au témoin à retrait physique pour les destinations indépendantes de la mémoire sonore. À la montée, exiger la contribution ON complète correspondant au repère courant, sans réemploi d’une ancienne valeur ni rattrapage.
3. **Signal après N.** Exiger sur chaque canal l’identité float32 au bit près avec un témoin indépendant qui a parcouru toute la même transition. Pour le gain seul, identité avant la garde DC avec le retrait physique dès N, puis identité de la sortie avec la garde recalculée depuis l’origine sur la même histoire. Pour une destination qui influe sur le son futur, conserver le témoin de transition sur toute la queue. Dès que les états internes sont identiques, exiger aussi l’identité avec le témoin de régime permanent. Refaire une passe depuis une préparation commune. Aucun délai arbitraire d’oubli, aucune purge au front. La garde DC récursive, une phase ou une boucle peuvent conserver les effets des échantillons antérieurs, même sans contribution résiduelle de TENSOR.
4. **Transitoire.** Maintenir le maximum entre voisins sans aucun dépassement du témoin ordinaire sur la fenêtre historique. Vérifier en plus pendant toute la durée, la latence et la queue. Pour chaque sens, garder les extraits, l’instant du maximum et le premier écart éventuel. Tester les 64 décalages de lot, les blocs courts, les inversions avant N, le changement de MATRIX et le retour d’export.

**Exigences intégralement conservées.** T5B-DEFAULT-01, T5B-OFF-01 depuis OFF initial et T5B-ON-01 depuis ON initial, avec leurs références `755d9a5`, graphe sans liaison et `c76bf80`. Les trois campagnes restent au bit près. La note seule garde son identité au relâchement. L’édition d’une liaison reste en dehors de cette transition. Maintenir les limites CPU, l’absence d’allocation, libération, verrou et attente sur le fil audio, et le contrôle RTSan. Aucun résultat de l’étude ne constitue un PASS de l’envoi 2.

### 16 décembre 2026 · TENSOR T5b · témoins historiques ON hors § 7

Décision du propriétaire du 16 décembre vers 14 h 16, [texte du journal](DA-CYBERNETIC-DAY/DECISIONS.md) : « Oui, et tout cas identique (Recommandé) » (« Même ajout d'une ligne ON au départ pour tout ancien test oublié du même genre, avec résultat identique à avant. Je contrôle chaque cas après coup. Évite d'autres arrêts. »).

- `tests/wrapper/R2OTests.cpp`, `probeTensorMatrix`, après la ligne 6838 de `e1a56afa`, MO3-MSG-01 et T2-UI-01. Ajout unique `rig.set(ParamId::TensorEnabled, 1.0f);` à la préparation de cette instance avant le premier bloc. Les liaisons TENSOR du projet historique imposent ON pour conserver le format v8. Les assertions, les gestes et le format attendu restent inchangés. Résultats et messages à comparer intégralement avec `2f701b81-1`.

### 16 décembre 2026 · TENSOR T5b · garde historique du témoin

[Décision de 15 h 01](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, si c'est prouvé (Recommandé) » (« Codex continue seul si la preuve est complète. Sinon, il s'arrête. Le calcul neuf du fondu reste vérifié indépendamment ; je contrôle la preuve après coup. »). [Consigne et conditions](TENSOR/CONSIGNE-CODEX-T5B.md) et [preuves](TENSOR/T5B-GARDE-DC/).

- `tests/t5b/Audio.cpp`, `transients`, lignes d’origine 327–328 et 377. Pour reproduire exactement « la garde DC native à 5 Hz avec son historique complet sur chaque canal » de l’[étude](TENSOR/T5B-FONDU.md), remplacer uniquement la garde du témoin compilée sans fusion par `std::fma(r, y1, x - x1)`. Même coefficient et mêmes états initiaux. La garde A de `c76bf80` et la forme B donnent des états et sorties identiques aux 974 848 positions. La forme C reproduit les 974 848 sorties du témoin initial. Identité des 974 848 entrées depuis zéro. Aucun changement de la progression, du retrait, des fenêtres, de la durée, du produit, des options ni de l’exigence d’identité bit à bit. Aucun critère abaissé.

### 16 décembre 2026 · TENSOR T5b · envoi 2, bancs en développement

Application du [§ 10, règle 1 du plan](TENSOR/T5B-PLAN.md), reconduite vers 11 h. Déclaration avant le premier passage complet. Les premiers échecs restent au [rapport](TENSOR/T5B-RAPPORT.md). Les lignes se rapportent aux versions de développement.

- `tests/t5b/Audio.cpp`, `safety`, T5B-RUN-01. Ancienne ligne 1166 après CC123, `VERIFY(r.bridge.emitted() == 64 && Access::gate(r.e));`. Le § 2.3 exige « CC123 garde sa règle de réarmement ». T1 figé impose `static constexpr int minOffBatches = 2;` (`source/tensor/Sequencer.h:256`) et `if (!allowAttack || output_.gate != 0 || lowBatches_ < minOffBatches)` (`Sequencer.cpp:464`). En Legacy à 95 % sur 32 lots, il ne reste qu’un lot bas. Lignes 1161, 1167–1178, exiger `pitch.recorded == 64 && pitch.choice.reason == tensor::MutationReason::TemporalSuppression` à 2 048, aucune attaque jusqu’à 4 096, puis `r.bridge.emitted() == 68 && Access::gate(r.e) && Access::held(r.e, 68, true) && Access::retriggers(r.e) == beforeRelease + 1` et maintien de 68. CC120 reste vérifié 65 échantillons après cette attaque. Échec isolé conservé, puis 5/5. Aucun changement dans `transients` au titre de cette correction.
- `tests/t5b/Editor.cpp:61`, `playable`, T5B-HOST-01, T5B-STATE-01 et T5B-BAD-01. L’initialisation `{118, 100, false, 100}` échouait avant les exercices. T1 figé refuse `lengthPercent < 1 || lengthPercent > 99` (`source/tensor/Sequencer.cpp:89`). Utiliser `{118, 99, false, 100}`. Maintenir `REQUIRE(editTensorMemory(s.tensor, 0, a).changed());` et exiger en plus le décodage des 64 pas avec la note 54, le niveau 118, une durée de 99 %, aucune liaison de notes et une probabilité de 100 % (lignes 63–70). Trois échecs initiaux conservés, puis 8/8.
- Préparation déjà décrite au [rapport de 14 h 25](TENSOR/T5B-RAPPORT.md), `tests/t5b/Editor.cpp`. Pour « Vérifier les six préfixes du § 3 », remplacer la lecture continue de champs après en-têtes (314–315 et 323) par la lecture de chaque ligne de données sans ses commentaires et sans champ supplémentaire (316–331 avant les ajouts de `playable`). Aucun filtrage des octets pour les empreintes. Pour « état RUN et PLAY dans l’Inspector affichent “—” », remplacer l’attente `kTelNoData` sur OFF par `juce::String::fromUTF8("—")` (1120 puis 1132 avant ces ajouts). Distinguer OFF et ON sans mesure dans `ui/MainEditor.cpp:179–180`. Autres préparatifs avant essai au même rapport, dont la borne U01 `22 + 4 × 6 + 1` et les deux dossiers d’export v9.
- § 6.1 et § 8, « effet audible mesurable par différence binaire avec le témoin silencieux de TENSOR » et « Conserver entrées et détails hors du journal agrégé ». `tests/t5b/run.py`, lignes 69–126, 142, 150 et 182–210. Au lieu de perdre un refus complet avant synthèse, le transmettre et contrôler sa justification. Conserver les entrées et comparer aussi les rendus actifs au témoin silencieux aux trois fréquences. `tests/t5b/check-inventory.sh:22–24,61–128` et `tools/passage-mac/passage-mac.sh:307–360`, vérifier la multiplicité, les verdicts, la synthèse exacte et le code de sortie. Sur copies synthétiques, cas nominal accepté, seul double non-concluant concordant associé au code 2 et huit anomalies refusées. Ces essais ne mesurent pas la CPU. Le juge, les seuils et les listes historiques restent intacts.

Vérification de `probeTensorMatrix` en développement sur les lignes RESULT complètes de `2f701b81-1`, fin de ligne comprise. MO3-MSG-01, 257 octets identiques, SHA-256 `d83469ddb620f3479c57711b83da3cfc26d339824c5340d5dffefd9d286bb252`. T2-UI-01, 115 octets identiques, SHA-256 `b245fbbe622ba10c4506f6de9a1659b2dfae2c0888369a52b4ff2a265b629601`.

### 16 décembre 2026 · TENSOR T5b · UI04-DECO et UI04-OPS

[Décision de 15 h 43](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et tout cas identique (Recommandé) » (« Même ajout sans arrêt pour un autre ancien test qui échouerait pour cette seule raison, avec un résultat identique à avant. Évite un nouvel arrêt pendant le passage complet. Je contrôle chaque cas après coup. »).

- `tests/wrapper/Ui04Tests.cpp:1013`, `testUi04Operations`. [Plan § 4](TENSOR/T5B-PLAN.md) « RUN, RESET et RESYNC sont grisés. » Sur OFF, JUCE refuse le focus de ces trois boutons désactivés sur les quatre pistes. Premier refus de UI04-DECO conservé dans le [rapport](TENSOR/T5B-RAPPORT.md). Une seule ligne avant le premier geste pour rétablir l’état de lecture initial des contrôles du § 7.4, `fx.p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.0f);`. Assertions de focus et de présence intactes. Le banc T5B-UI-01 vérifie toujours la désactivation sur OFF.
- Développement, 4 pistes de 64 identifiants, 0 manquant, 12 puis 0 commande non reliée. Comparaison avec `2f701b81-1` des deux lignes RESULT complètes, fin de ligne comprise. UI04-DECO, 181 octets identiques, SHA-256 `d3634a24e10537f56da0b4857f42de07c1017b81b8e60494921850bcff98564a`. UI04-OPS, 214 octets identiques, SHA-256 `2cb3b40aea1c10928a05d1231c5c4686054801d50c611030d1d915f3e1545681`.

### 16 décembre 2026 · TENSOR T5b · contrôle de la politique et deux défauts du code neuf

Contrôles de développement sur le Mac, avant passage. Premier essai des 28 résultats T5, 25 PASS et 3 FAIL, dont les causes sont distinctes.

- `tests/t5/Grid.cpp:453`, `grid::rhythm`, T5-GATE-01, cité au [§ 7.4](TENSOR/T5B-PLAN.md) sans « activer ». [Décision de 15 h 43](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, et tout cas identique (Recommandé) » (« Même ajout sans arrêt pour un autre ancien test qui échouerait pour cette seule raison, avec un résultat identique à avant. Évite un nouvel arrêt pendant le passage complet. Je contrôle chaque cas après coup. »). Le scénario chargeait une mémoire remplie et T5 rendait implicitement le lot. Le § 2.1 impose sur OFF « Aucun lot rendu, aucune découpe audio supplémentaire, aucun tirage de lecture. » La liste affiche Logical V1, mais le séquenceur reste en Legacy car `TensorBridge::renderBatch` applique la politique. Premier échec ligne 503. Unique ajout avant `load` et le premier bloc, `r.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.f);`. Aucune assertion changée. La ligne RESULT attendue, fin de ligne comprise, fait 60 octets, SHA-256 `59002e77bb2f7c9c632227bad8dad71e7fcfbbb21bf4b075a66f57ecfbd06b20`.
- Règle 3 du [§ 10](TENSOR/T5B-PLAN.md), S10. T5-LIVE-01, `tests/t5/Memories.cpp:367,383`, premier bloc de 64 échantillons, projet vierge sur ON et transport arrêté. Trame valide indue. Le § 2.1 demande « Préserver le chemin initial ON de T5 et ses arrêts ordinaires. » Dans `source/engine/Engine.cpp:785–787,944–945,1004`, remplacer `tensorClocked_ = tensorEnabled_` par `tensorClocked_ = tensorEnabled_ && (tensorActive_ || mod_->usesTensor)`, activer aussi à la prise d’une MATRIX concernée sur ON et suivre uniquement l’horloge si aucun lot n’est rendu. Contrôle révélateur intact.
- Règle 3 du § 10, U02. T5-SCOPE-01, `tests/t5/Composition.cpp:546–548,688`, premier choix de composition refusé sur OFF après deux changements de paramètres. La cible épinglée restait la même et la vue gardait une révision périmée. Le § 2.3 maintient « Écrire, composer, RANDOM de TENSOR, ALTER, effacer, copier et coller restent disponibles sur OFF sans le rallumer. » Dans `ui/TensorView.cpp:221–226`, la branche OFF appelle `loadDocument()` avant affichage. Cette fonction vérifie la révision et la cible et évite le décodage et la synchronisation quand elles sont inchangées. Aucun accès direct au moteur ni à la télémétrie de lecture sur OFF. Test laissé sur OFF et inchangé.

Vérification après correction en développement. 28/28 pour T5. Lignes RESULT identiques à `2f701b81-1`, fin de ligne comprise, pour T5-GATE-01 (60 octets et empreinte ci-dessus), T5-LIVE-01 (71 octets, SHA-256 `a2487179c0b743e941c63f8a796bf95738e8dfa82abe6c22aa3f6a23875d0823`) et T5-SCOPE-01 (61 octets, SHA-256 `5f49e2ce639bfb93cbab4c12580888549e8fbdba8afb721e323dbcb1e6ce11e2`). Aucun autre cas ajouté au titre de la décision de 15 h 43. Le passage complet sur le commit mesuré reste le juge.

### 18 décembre 2026 · U1 A0 · critères avant mesure

[Consigne](REFONTE-UI/CONSIGNE-CODEX-U1-A0.md), § 10 et § 11 A du [plan](REFONTE-UI/U1-PLAN.md), [décision Q9c](DA-CYBERNETIC-DAY/DECISIONS.md) « Même bilan, comptés à part (Recommandé) ». Aucune vue livrée. Cinq résultats réels supplémentaires dans le wrapper. Aucun retrait.

- `tests/wrapper/U1Tests.h` contient les témoins suivants. `tests/wrapper/WrapperTests.cpp` les appelle dans la suite complète, sans option de lancement. Aucun ancien test adapté.
- `tests/expected_results.txt` reçoit en fin de fichier les seuls cinq identifiants wrapper de R autorisés par Q9c. Préfixe historique intégral conservé. `tools/passage-mac/passage-mac.sh` vérifie séparément les deux inventaires, la présence de chaque résultat et les cinq succès. 675 + 5 = 680 dont 340 + 5 pour le wrapper. Tout absent, inconnu, doublon ou nouvel échec bloque. Témoins négatifs sur copies des journaux, suppression d’un ancien malgré cinq succès, suppression d’un nouveau, faux succès en double, nouveau refus. Liste des échecs connus, juge et plafonds intacts.
- Dénominateurs A0, avant mesure et sans migration. PERFORMANCE 1, SOUND DESIGN 1 + 16 + 1 + 1 + 2 + 1 = 22, ENGINEERING 2 + 2 + 2 + 7 = 13, TENSOR 4. Donc 36 + 4 = 40, 432 + 48 = 480 visites sur 12 configurations et 960 sur 24. Aucun changement de pilote, variante, occurrence, texte ou identifiant. Les attentes UI04 restent 1 788 + 300 états, 20 484 + 1 424 commandes et 782 paramètres. Les adresses de référence sont indépendantes de la vue. La somme future du § 10 diffère du détail des [contrôles](REFONTE-UI/U1-PLAN/CONTROLES.md), sans effet sur A0.
- U1-VIE-01. Vérifier les 40 adresses et parcourir les 22 sélections SOUND DESIGN. Sans demande externe, compteurs WT/FM immobiles malgré la progression de la sortie. Avec PERFORMANCE indépendant, fenêtres communes fraîches uniquement, aucune prolongation ni interruption. Vérifier avant, pendant, après, masquage, arrêt, réouverture et réactivité coupée. W1, W4 (deux banques × trois bords × trois morphings × cinq positions, 193 points et 16 harmoniques), F8 conditionnel, L3 et M1 sur quatre secondes à 30 Hz. Pas de valeur inventée. Les 14 profils des huit observations du § 13 doivent fournir les bonnes dates et valeurs sans perte. Une demande par sélection et arrêt à la sortie.
- U1-VIE-02 et U1-SON-01. Deux scènes reproductibles, 44 100, 48 000 et 96 000 Hz, blocs de 64 et 256. Par scène comparer fermé, ouvert fixe et parcours automatisé avec lectures. 12 références, 24 comparaisons stéréo, délai et chaque bit identiques. Vérifier aussi les 12 témoins par compilation indépendante de d1f7f359 et 537aa8b4. Graine, notes, banque, Z, réseau bouclé, CROSS, trois chaînes, enveloppes, VIA et TENSOR ON/OFF/ON. Aucun changement de commande au simple rafraîchissement.
- U1-RT-01. Sur les 36 rendus, compteur d’allocations/libérations existant sur chaque bloc, zéro appel, aucune demande réseau induite. Comparer les arbres au § 13. Aucun nouveau chemin audio ni verrou. Seules les demandes explicites de la télémétrie déjà validée sont utilisées lors des changements de sélection. Conserver les contrôles historiques de charge.
- U1-ETAT-01. Dix versions relues, sept presets usine, quatre enveloppes en source, Via et destination, états vierge et TENSOR. Comparer les deux portées avant et après ouverture, parcours, fermeture et réouverture, y compris réécriture canonique, refus, état modifié et annulation. Aucun champ de vue ni écriture de paramètre à l’ouverture.

### 18 décembre 2026 · U1 A1 · critères avant mesure

[Consigne et complément de 15 h 51](REFONTE-UI/CONSIGNE-CODEX-U1-A1.md), [plan § 7](REFONTE-UI/U1-PLAN/FICHIERS.md), [décisions](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, feu vert A1 (Recommandé) » et « Oui, adapter (Recommandé) ». Aucune page migrée. Effectifs de parcours A0 inchangés, 22 sélections sur 40 contextes, 480 et 960 visites, 2 088 états et 21 908 commandes. Aucun retrait ni assouplissement.

- `tests/wrapper/U1Tests.h`, `tests/expected_results.txt`, `tools/passage-mac/passage-mac.sh`. Seul ajout U1-NOM-01. Vérifier les 52 couples identifiant et nom, noms longs et abrégés, quatre sources et AMP. Exiger 340 anciens résultats et six U1 distincts réussis dans le même bilan, 681 au total. Conserver U1-ETAT-01 et U1-SON-01, 23 états et 24 rendus stéréo avec latence identiques bit à bit. Aucun essai dédié sur d’anciens morceaux Reason.
- `tools/gen_params.py`, `tools/passage-mac/passage-mac.sh`, `.github/workflows/arch-g4.yml`, `tests/t5b/Editor.cpp` (T5B-REG-01, adaptation prévue au § 7). Les deux préfixes de noms changent. Vérifier les empreintes projetées à 742, 788 et 789 lignes et les anciennes à 742 et 788 après inversion des seuls 52 couples. Deux générations identiques. Préserver les quatre préfixes d’identifiants. Face à 537aa8b4, refuser tout autre octet différent dans source/ et plugin/ que ces 52 noms et les quatre libellés de sources. `tools/gen_ui_labels.py` conserve les empreintes historiques avant les substitutions d’affichage.
- `tests/t5b/Editor.cpp`, T5B-HELP-01, helpTest. Les anciens préfixes englobent 60 titres et une aide ENGINEERING. Exiger les nouvelles empreintes du CSV et de la table, reconstituer les originaux par référence et vérifier leurs empreintes. Seuls changent les titres FR/EN, le nom dans les cadres du CSV et les deux énumérations des délais. Garder le contrôle de tensor.enabled. Catalogue modifié en place, sans relancer le générateur historique.
- Même fichier, T5B-HOST-01, hosted et host. Le VST3 c76bf80 expose les anciens noms. Vérifier les 52 anciens et 52 nouveaux par identifiant, comparer après inversion les 781 lignes communes entières, ajouter le contrôle des entrées techniques JUCE et conserver tous les contrôles du 782e paramètre. Vérifier aussi les 782 identifiants VST3 du produit dans l’ordre avec G-22.

Complément de 15 h 55, [décision](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, l'autoriser (Recommandé) ». Premier essai de génération refusé à la ligne 47 avant écriture. ENVELOPES fournit 20 noms, la boucle de la ligne 103 d’origine les 32 autres. Seuls ses quatre libellés changent, clés et logique intactes. Deux générations conformes après cet ajout. Cinq copies altérées refusées (nom, doublon, AMP, dernier nom TENSOR, ligne manquante). Le VST3 de comparaison c76bf80 précède l’ajout de tensor.enabled. Les 2 081 entrées techniques y commencent donc à 781 au lieu de 782. Exiger leurs positions exactes de part et d’autre et toutes les autres colonnes identiques. Face à A0, positions incluses, exiger les 2 081 lignes identiques. Les essais ciblés avant passage ont donné 8/8 dans t5b_editor et 6/6 dans U1.

### 18 décembre 2026 · A1 · reprise après ebd23023-1 · critères avant mesure

[Complément de 16 h 29](REFONTE-UI/CONSIGNE-CODEX-U1-A1.md) et [décisions](DA-CYBERNETIC-DAY/DECISIONS.md) « Oui, adapter (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ». Premier passage conservé, REFUS en 1 131 s, 681 résultats, 28 échecs historiques et deux nouveaux. Le rebasage sur 4dfdda14 a repris le code ebd23023 sous fed92a87 à contenu inchangé. Aucun changement de produit pour cette reprise.

- `tests/wrapper/R2B2Tests.cpp`, LBL-TABLE. Le premier préfixe englobe les libellés renommés. Sur les 2 957 premières entrées, contrôler les dix champs dans l’ordre, l’empreinte brute A1 `aef60266b8784c69af4847d60c397da766ac19fc8b2808ba82f8a0b35e47e37f` et l’ancienne `ad4a1c55b6cdc0ac9aa98aa5488828ceaa4a911a5e31276eaf6a2abf7edbadfd` après inversion limitée à ENV 1…4 dans les seuls emplacements et noms complets. Exiger 265 emplacements, 131 noms et 313 lignes distinctes. Suffixe T5, dernière entrée T5b et tous les critères historiques conservés.
- `tests/t5/Main.cpp`, T5-BIND-01, legacyControls. Première différence sur env.wt.curve, zoom 0,75, ligne 5. Le banc fournit directement la légende complète au sélecteur. Vérifier par clé les anciens noms sur 755d9a5 et les nouveaux sur A1 pour Curve, Loop, Trigger et Tempo Sync des quatre familles. Garder les 735 paramètres et 5 880 dessins historiques, dont les 16 sélecteurs sous l’ancienne légende, puis comparer ces 16 mêmes sélecteurs sous la nouvelle, à chacun des quatre zooms. Total exigé 5 944 dessins. Vérifier les légendes réellement affichées, la visibilité, les octets ARGB de chaque ligne et la fin de fichier. Aucune exclusion de zone, zéro pixel d’écart. Aucune modification du nombre de résultats ni des seuils.

## U1 A2 · 18 décembre · contrôles déclarés avant mesure

- `tests/t5b/Editor.cpp`, uniquement `helpTest` (T5B-HELP-01). Décision de 18 h 48. Contrôler le fichier complet A2, séparer les ajouts validés, remettre uniquement W019 dans sa forme A1 et retrouver les deux empreintes A1 puis toutes les empreintes antérieures. Garder la fiche TENSOR en ligne 1 076 du CSV et ses contrôles bilingues. Vérifier les références WAVETABLE et les textes W019 séparément. Écart admis sur les anciennes aides après inversion de W019, zéro octet.
- Pour toute la suite de U1, seuls les ajouts d’aides validées peuvent justifier la même adaptation déclarée sans nouvel accord. Aucun retrait ni assouplissement.

### U1 A2 · 18 décembre · navigation, tailles et contrôles annoncés

Après le complément de 19 h 20, critères de [U1 § 10](REFONTE-UI/U1-PLAN.md) et [§§ I et J](REFONTE-UI/U1-PLAN/CONTROLES.md). Les cibles historiques sont conservées. Aucun nouvel identifiant en attente, aucun seuil sonore modifié.

- `U1Tests.h` — navigation 3 + 16 + 1 + 1 + 2 + 1, plus les 14 contextes hors SOUND DESIGN et les 4 TENSOR. Vérifier les profils 6 et 7 de la page visible, la stabilité de la demande, la restitution à la sortie et le témoin PERFORMANCE indépendant. Contrôler les bornes, les cadres, le focus, les gestes et l’historique de WAVETABLE selon le plan.
- `WrapperTests.cpp`, `Ui04Tests.cpp`, `B204Tests.cpp`, `B205Tests.cpp`, `CoverageTests.cpp`, `GestureTests.cpp`, `NeuralCellTests.cpp`, `R2ITests.cpp` — même nombre de tailles de production, de zooms et d’états Inspector selon J2. 38 contextes hors TENSOR au lieu de 36. Les 29 paramètres sont répartis en 8 + 12 + 9. Deux racines de plus, mêmes branches discrètes, soit 1 790 + 300 états. 456 + 48 visites sur 12 configurations, 1 008 sur 24, 252 sur six. Conserver les petites tailles des témoins isolés. Détailler les dénominateurs modifiés dans le CSV de couverture.
- `R2DTests.cpp`, `R2MTests.cpp`, `R2OTests.cpp`, `GestureTests.cpp` — plan J2, redimensionnement de 1 920 × 1 200 au minimum en plein geste, même identité et une seule fin. Parcours des anciennes cibles dans les trois sélections. Vérification de l’ordre de Z sur TRANSFORM.
- `R2PTests.cpp` — parcourir les trois sélections, contrôler les 1 109 aides validées et préserver la couverture de TENSOR. `B206Tests.cpp` — étendre le recensement au canal de télémétrie de la page sans soustraire les lectures historiques.
- `CrossLeverTests.h`, `WtAxisOffTests.h`, `OffKnobLockTests.h` — chercher les commandes sur leur sous-onglet, exercer BOUND au clic droit et les listes au clic simple, garder les contrôles d’état, les refus et les annulations. Tout écart hors des décisions reste soumis à arrêt.
- `DaWorkflowTests.h` et `CrossLeverTests.h` — conformément à U1, § I et J2, parcours aux tailles admises (quatrième taille de DAY-WORKFLOW à 2 560 × 1 600, zoom avec Inspector au plancher, deuxième taille de CROSS_LEVER à 1 920 × 1 200), trois sélections WAVETABLE et retour explicite sur TABLE & POSITION pour le geste de X. Aucun changement de geste, de limite ou de la vérification des menus. Conserver au bilan le premier échec de fermeture d’un menu dans CROSS_LEVER, puis les trois passages à 456/456.
- `ModRingDayTests.h` reste intact. X et Y à 100 px fixes, décision de 19 h 44.

### U1 A2 · R2-M page par page, 18 décembre 2026 à 20 h 01

Cette déclaration remplace le parcours anticipé à six pages pour les quatre critères de `tests/wrapper/R2MTests.cpp`. [Décision du propriétaire](DA-CYBERNETIC-DAY/DECISIONS.md) « Corrigés page par page (Recommandé) ». Aucune dérogation au bilan, aucune modification de seuil ni de `tests/known_failures.txt`.

- Pour les pages non migrées, garder le parcours de 65164c73-1, ses rangs, tailles injectées, cas dense et changement de type. Les rangs 1 à 3 actuels sont FM, CROSS et PROCESS. Les contrôles historiques propres à MODULATION et MATRIX restent en place. Ne pas étendre à ces pages les exigences des sélections WAVETABLE.
- `testR2MLayout` — RM-LAY-01, 14 cas. Par taille, trois sélections WAVETABLE, puis les quatre cas historiques des autres pages, dont le cas dense au rang 2. RM-LAY-02, 14 cas. Les trois sélections de WAVETABLE à 1 440 × 900 et 1 600 × 1 000, puis huit cas historiques dont le changement de type dans PROCESS aux deux tailles injectées de 65164c73-1. Les petites dimensions restent des témoins isolés des pages non migrées. Les contrôles de fenêtre du produit gardent le nouveau plancher. Exiger 9, 12 et 9 commandes pour les trois sélections, banque comprise. RM-TAB-01 conserve les six pages, leur ordre, une rangée générale, les exceptions FM et MODULATION et la dépendance à RM-LAY-01. Vérifier en plus les deux rangées locales de trois choix sur WAVETABLE exclusivement.
- `testR2MCost` — RM-COST-01, six parcours. Trois sélections WAVETABLE et les trois autres rangs A1. Zéro repeint au repos sur 60 rafraîchissements, trente dessins par vue. Aucune exclusion ajoutée.
- Hors verdict, comparer séparément les 56 relevés communs A1/A2. Toute aggravation impose l’arrêt. Appliquer le contrôle élargi à chaque page lors de sa migration, FM en A3, CROSS en A4, PROCESS en A5, MODULATION en A6 et MATRIX en A7. Résoudre alors les écarts correspondants avant envoi.

### U1 A2 · bulles WAVETABLE après contrôle ciblé

- `tests/wrapper/R2PTests.cpp`, `testR2PText` — application des décisions de 18 h 41 et 18 h 48. Les trois titres locaux validés sans phrase sont sondés dans chacune des trois sélections. Exiger neuf occurrences avec les bons titres dans les deux langues, aucune phrase et la ligne gest.tabs exacte dans chaque langue. Le test de traduction des phrases reste inchangé pour toutes les autres sondes. À la cible historique de 2 167 hors interrupteur s’ajoutent deux visites des 20 cibles communes (15 éléments de barre, quatre espaces et la légende de qualité) et des six pages, puis 3 × 6 choix locaux, soit +70. Même banque et mêmes 29 paramètres. L’écart historique de comptage n’est pas retranché.
- `checkBubbleFit` — conserver les 3 916 compositions historiques, 380 de TENSOR et quatre de son interrupteur. Ajouter les 34 références de WAVETABLE en français et anglais aux deux variantes, soit 136 cas et 4 436 au total, mêmes contrôles de rendu et de largeur. Avant adaptation, les 4 436 compositions tiennent mais le dénominateur de 4 300 refuse le supplément.
- `ui/u1/Wavetable.inc` — restaurer l’infobulle JUCE exacte du sélecteur de banque de 65164c73-1 pour l’aide désactivée, y compris sa légende enfant. RP-OFF-01 et ses exigences restent inchangés.

### U1 A2 · sources, lecture de la chaîne Z et avertissement

- `B206Tests.cpp`, `telemetryInventory` et `testB206Telemetry` — protéger les 89 premières lectures et l’intégralité des 91 lignes de 65164c73-1. Vérifier la déclaration d’ObservationChannel et les accès de Displays.inc et Wavetable.inc, soit 56 champs, 93 paires fichier/champ et 15 fichiers. Scanner les inclusions de ui/u1/ pour les interdits, y compris les lectures d’enveloppe. Inventaire B2-06 complété par deux lignes.
- Reprendre sur l’écran WAVETABLE la provenance du calcul d’ordre de l’ancien afficheur de Z. TEL-SRC conserve le seuil et les types requis. TEL-CD rejoint la sélection TRANSFORM, compare les phrases anglaises validées pour Fold/Warp et Warp/Mutation, teste chaque sens de ORDER et vérifie l’avertissement SPECTRAL complet et conditionnel. Les autres contrôles restent inchangés.

### U1 A2 · hébergement de TEL-CD · accord du 18 décembre à 20 h 21

Dans `tests/wrapper/B206Tests.cpp`, `testB206Telemetry` uniquement, monter l’éditeur dans le même type de fenêtre `TestHost` que TEL-AVAIL pendant CD-08, puis le détacher. Le banc précédent lisait la description sans fenêtre hôte. Garder les deux exigences de visibilité, les comparaisons, les assertions et les seuils inchangés. Refaire les six contrôles B2-06. Aucun changement de produit.

### U1 A2 · contrôle direct du minimum, J2

U1-GEO-01, préparation hors dépôt avant intégration dans `U1Tests.h`. Ouverture à 1 440 × 900. Tester les quatre espaces, Inspector fermé puis ouvert, 75, 100, 125 et 150 %, soit 32 configurations. Exiger les limites du redimensionneur 1 440–2 560 et 900–1 600. Pour chacune des 352 demandes, vérifier les deux axes indépendamment. Onze tailles demandées par configuration, dont 960 × 640, 1 180 × 760, un pixel sous chacune des deux bornes minimales, la borne, un pixel au-dessus, 1 920 × 1 200, le maximum, un pixel au-delà de chacun des maxima et 3 000 × 2 000. Vérifier également les 72 dispositions WAVETABLE (trois tailles, quatre zooms, deux états Inspector, trois sélections).

### U1 A2 · fenêtres de production, suite de J2

- `GestureTests.cpp`, `runSoundResizeV2` — compléter le témoin isolé 1 440 → 1 000, pile comprise, par un glissement de production de 1 920 × 1 200 à 1 440 × 900 et retour. Conserver un début, une fin, zéro ouvert, modification et une transaction pour chacun. Même objet et même parent exigés pour le parcours de production. Maintenir le verdict unique SD-RESIZE.
- `R2GTests.cpp`, `testR2GProdB` — troisième taille de production à 1 920 × 1 200, Inspector fermé. Garder la hauteur 124 et la largeur du parent. RG-MOCK isolé reste à 960.
- `R2OTests.cpp` — `matrixNavigation` et `testR2OMatrixNetWords` à 1 440 et 1 920, `testR2OMatrixLayout` et `testMM4Options` aux quatre tailles de J2, 1 440, 1 600, 1 920, 2 560 pour des hauteurs de 900, 1 000, 1 200, 1 600. Conserver 24 cas de disposition, les zooms, les dix réglages par LFO et les seuils. Les témoins de composant isolés ne changent pas.

### U1 A2 · correspondances de libellés, plan CONTROLES § I

- `tools/gen_ui_labels.py` et `U1-LABEL-ADDITIONS.csv` — garder l’intégralité des 3 188 entrées A1 et 143 identifiants. Ajouter les deux titres issus de la séparation ENGINES, les six titres locaux et leurs huit ID de navigation. Inclure les 29 légendes et les 63 choix des trois sous-onglets (59 valeurs de listes et quatre crans des deux booléens). Distinguer les listes et les rotatifs de la vieille famille SYNAPTIC dont plusieurs occurrences sont retirées. Les 100 variantes de la page sont contrôlées séparément des effectifs historiques.
- `R2B2Tests.cpp`, `testR2B2Foundation` — ID-UNIQ, conserver les empreintes des 74 + 69 et vérifier celle des huit ID. LBL-TABLE, conserver les empreintes de A1 et la fiche T5b exacte. Vérifier les dix champs des 100 ajouts, 3 288 entrées, 704 options dont 641 historiques et 63 locales. Aucune option absente, doublon de clé nouvelle ou écrasement de libellé historique.
- `B204Tests.cpp`, `testB204Application` — contrôler les 424 occurrences P1, le catalogue A1, les 100 ajouts réellement montés et TENSOR intact. Lier chaque ancienne MICRO CHOICE de la page au libellé exact de son emplacement. Conserver les anciens alias des options dans un témoin MicroChoice et vérifier en plus chaque choix exposé dans la page par indice, y compris OFF et ON des deux commandes booléennes dont choiceCount reste nul. Z-NAMES, les deux listes et les neuf noms par liste doivent correspondre à la fois aux alias historiques du témoin et à la casse exacte de choiceLabel sur TRANSFORM (Harmonic Tilt, Harmonic Fold, etc., comme la planche). Contrôler la place dans le composant réellement utilisé. Garder les 1 475 retraits et les contrôles d’absence. Relier ENGINES aux deux titres actuels, sans extrapolation aux autres absences. Tailles COMPACT et TENSOR isolées conservées, ajouter les extrêmes de production.

### U1 A2 · W022 · accord du 18 décembre à 21 h 01

- Seule occurrence de remplacement, `sound.wtz.order` (EFFECTIVE Z ORDER), [inventaire W022](REFONTE-UI/U1-PLAN/INVENTAIRE.md#L90). Dans `ui/u1/Wavetable.inc`, relever les deux chaînes effectivement passées au dessin de TRANSFORM via la trace de nomenclature existante. Ni changement d’intitulé à l’écran, ni ajout au catalogue.
- Dans `tests/wrapper/B204Tests.cpp`, `testB204Application`, isoler la trace de chaque rendu de TRANSFORM et exiger ensemble Z CHAIN et ACTUAL ENGINE ORDER dans le même rendu. Une visite au moins, aucune visite incomplète. Conserver les autres contrôles et les 424 occurrences P1 dont 240 retraits, zéro absence et zéro non-application. Refaire B204 (application et microcopie) et B2-06, dont TEL-CD.

### U1 A2 · hébergement du rendu W022 · règle du 18 décembre à 20 h 21

Premier relevé W022, trois visites sans dessin de la chaîne. Faute de fenêtre hôte, `Page::refresh` sort sur `!isShowing()` avant la résolution de la banque et `Page::paint` avant la chaîne. Dans `testB204Application` uniquement, monter l’éditeur dans le TestHost déjà utilisé par TEL-CD pendant chaque visite TRANSFORM, le détacher après son rendu. Les autres visites, la trace des deux titres par rendu, les assertions et le produit restent identiques. Refaire B204 et B2-06.

### U1 A2 · inventaire préalable des dénominateurs

Reconstituer, par famille, zone et sélection, les effectifs hors verdict avant de lancer COV-R1 et UI04-CLIP. Comparer les sources locales A1 et A2 aux mêmes dimensions et isoler le remplacement de 960 par 2 560 avec Inspector fermé. Retrouver la référence A1 des neuf familles, des 20 484 commandes et des 1 424 TENSOR. Justifier chaque variation par sa répartition, la migration des 29 commandes et la répétition des zones communes. Aucun alignement sur un taux de réussite. Conserver les assertions de géométrie, de texte, de comptage et les 48 visites TENSOR.

### U1 A2 · dénominateurs de la page WAVETABLE

- Le recensement des composants des deux versions retrouve exactement les neuf familles et les 20 484 + 1 424 commandes d’A1. Voir `REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv` pour le calcul de COV-R1. Aucune autre famille touchée hors de WAVETABLE que les variations d’ENGINEERING constatées sur A1 seule entre 960 et 2 560 px, Inspector fermé.
- Dans `Ui04Tests.cpp`, UI04-CLIP, total hors TENSOR exigé 20 484 + 2 × 8 = 20 500. Les 29 commandes de WAVETABLE sont réparties sur ses trois vues. Les deux visites de plus répètent une commande de l’Inspector dans les huit configurations où il est ouvert. Aucun changement de total TENSOR, de seuil ou de contrôle des textes, parents, intersections et onglets. Les tailles de production remplacées selon J2 sont documentées au registre des retraits.

### U1 A2 · préparation de FD-FILTER et NX-08 · règle du 18 décembre à 20 h 21

- `tests/wrapper/R2F03aTests.cpp`, FD-FILTER de `testR2F03d`. À 1 124 px de largeur utile, FM et CROSS montrent les quatre boutons ALL, CONNECTED, FREE, LOOPS. Le clic partait sur une rangée invisible, résiduellement dimensionnée à 241 × 28 en A1 et à 0 × 0 en A2. Relevés sur les deux versions, états 0,1,2,3 puis 0,0,0,0. Adresser le même clic au centre du bouton visible correspondant, y compris au retour ALL. Conserver la rangée quand elle est visible. Aucun accès en écriture à l’état du filtre. Mêmes ensembles de liaisons, comparaisons entre vues, saisie op2, non-écriture, tailles et seuils.
- `tests/wrapper/B205Tests.cpp`, NX-08 de `testB205Accessibility`. La recherche de la première piste SYNAPTIC s’arrête désormais sur WAVETABLE, dépourvue d’ARM. Ouvrir explicitement PROCESS avant les deux recherches pour retrouver la piste et le témoin ARM d’A1. Garder les 16 cas, les deux zooms et le contrôle de pixels. Les nouvelles commandes sont vérifiées séparément sur WAVETABLE.

### U1 A2 · PRE-DIRTY-01 et MO-POL-01

- Préparation de `testPresetNotDirtyAfterLoad` dans `tests/wrapper/R2OTests.cpp` (20 h 21). Sur le premier preset, X est visible et verrouillé. LEVEL et OP1 RATIO sont absents de TABLE & POSITION. Ouvrir la vue du candidat avant de le chercher, dans le même ordre X, LEVEL, OP1 RATIO. Rester sur le premier bouton éditable. Garder les sept presets, renvois, geste de 30 px et contrôles de modification.
- Comportement déjà validé (19 h 32) et recalage (19 h 12). Dans `ui/Components.cpp`, le fond du nom, calculé sur le cadran réduit, et les graduations recouvrent des extrémités d’anneau sur X et Y. Replacer le fond sous le vrai libellé et rendre les mêmes anneaux DAY au-dessus des graduations, même géométrie de 100 px, même prise et même espacement. Contrôle MO-POL-01 et limite de 1 px inchangés. Refaire DAY_MOD_RINGS.

### U1 A2 · MO-RING-GAP-01

Préparation de `testRingGap`, § I et décision de 20 h 21. Le balayage par onglet ne voyait que X et Y sur WAVETABLE (196 boutons contre 206). Visiter aussi TRANSFORM et TUNE & LEVEL pour retrouver les cinq autres rotatifs de chaque sélection. Garder les 18 visites précédentes, la déduplication, le plancher, la géométrie, les quatre mesures et DEC tels quels. Relever séparément les résultats des douze boutons WAVETABLE.

### U1 A2 · MO-RING-GAP-01 · accord du 18 décembre à 21 h 22

Décision « Oui, aux deux (Recommandé) » dans le [journal](DA-CYBERNETIC-DAY/DECISIONS.md). Avant mesure, `tests/wrapper/R2OTests.cpp`, `testRingGap`. Conserver (a), (b), DEC, TENSOR et le relevé historique complet de (c) et (d) en parallèle. Sur les 206 boutons, seuls les 12 rotatifs de la page WAVETABLE passent à la position du nom réellement peinte au-dessus. Exiger leurs douze identifiants, aucune troncature dans la police utilisée, aucun contact du nom ni de son fond avec disque, valeur ou enveloppe des trois anneaux, et 36 points visibles à midi (trois Macro, base normalisée 0,25 et profondeur +0,25, capture ×4, même couleur et tolérance que DAY_MOD_RINGS). Exiger le maintien des cadrans et valeurs avec et sans liaisons, X et Y à 100 px. Aucun changement de seuil, de test sur les autres pages ou de test de polarité. Refaire MO-POL-01, DAY_MOD_RINGS et les 36 prises avec glissement et annulation. Rappeler la position des noms dans chaque futur plan de page A3 à A7.

Complément de préparation avant reprise du témoin temporaire des prises (règle de 20 h 21). La recherche par identifiant seul retient parfois le doublon de l’Inspector, 120 × 96 ou 96 × 88, et déclenche 96 erreurs. Repérer le même identifiant sous le parent `u1.wavetable`, comme pour les douze commandes de MO-RING-GAP-01. Conserver les 96 cas, 144 prises, les points, le cadre, le centre et l’annulation. Le banc DAY_MOD_RINGS du dépôt ne change pas.

### U1 A2 · nouveaux contrôles en propre avant passage Mac

Dans `tests/wrapper/U1Tests.h`, `tests/expected_results.txt` et le décompte de `tools/passage-mac/passage-mac.sh`, 14 critères de plus pour les trois sélections WAVETABLE. Total de 340 anciens inchangés et 20 U1, dont les six déjà exercés. Les deux critères MATRIX restent à ouvrir en A7. Chaque verdict ouvert est exigé, sans succès d’attente.

- U1-GEO-01, U1-INV-01, U1-LIS-01 et U1-EN-01. 352 demandes de taille (§ J2), trois vues × 24 configurations, 8 + 12 + 9 commandes, banque, ordre et avertissement, 63 options, titres, libellés validés et identifiants. Contrôler les cadres et les textes réels, la visibilité, les voisins et les trois captures au minimum.
- U1-HIT-01, U1-KEY-01, U1-HELP-01. 32 rangées, 288 clics sur centres et bords, 128 essais hors rangée, 96 focus comparés, flèches et retour, 576 recherches bilingues. Atteindre les 34 aides validées de la page, y compris les cases voisines participant au fondu, avec deux langues. RP-FIT-01 conserve les quatre compositions et les 360 px.
- U1-AUTO-01 et U1-UNDO-01. 17 sélecteurs, 63 valeurs au clavier, 12 rotatifs. Pour la carte, clic de cellule, déplacement couplé et axe unique, geste interrompu au changement de page. Vérifier les identifiants, écritures et bornes hôte, le retour arrière et la restauration de l’état. Zéro écriture pour la navigation.
- U1-DOT-01. Tester les deux sens des règles pour les trois vues, les états modulés, la remise en service et la conservation des valeurs.
- U1-VIE-03, U1-VIE-04, U1-VIE-05 et U1-COUT-01. Profils 6, 7 et sans demande, bascule et arrêt, reprise, banque simple et dense, projections W4 (90 témoins), ordre des deux branches et états SPECTRAL. Banque 64 × 16, 1 et 64 liaisons, chaque sélection au repos et en mouvement, ×1 et ×2. 60 cycles stables sans invalidation inutile. Trois chauffes et 30 dessins par série, avec préparation, médiane, p95 strictement sous 33,33 ms pour la nouvelle vue animée, maximum, cadence et mémoire. Conserver les limites séparées des surfaces historiques et les comparaisons sonores.

Préparation de la mesure de géométrie U1-GEO-01 avant son intégration. Le premier prototype hors dépôt a lu les options d’activation des barres de JUCE (`isVerticalScrollBarShown` renvoie `showVScrollbar`, activé pour l’espace entier). Relever la visibilité effective des deux composants ScrollBar et les deux possibilités de défilement, comme RM-LAY, et exiger les quatre à zéro sur les trois pages à 1 440 × 900, 100 %, Inspector fermé. Aucun changement de contrôle historique, de critère ni de produit.

Recalage de 19 h 12 sur les légendes de comparaison du graphe WAVE. Sur la capture W3 de référence, le cadre des deux légendes commence à x = 1 122 tandis que les choix de vue finissent à 1 182. Utiliser la deuxième ligne déjà prévue en largeur réduite si la place manque aussi en largeur intermédiaire. Contrôler W2 et W3 sur les 24 configurations, sans déplacer un choix ni une zone de clic.

### U1 A2 — T5-HELP-01 après le refus 28ab0c57-1

Déclaration avant nouvelle mesure, règle du propriétaire du 18 décembre à 18 h 48 (« Oui, sans s'arrêter (Recommandé) »). Dans tests/t5/Editor.cpp, corpus() s’est arrêté ligne 606 sur le total de 1 075 fiches. Le tableau ajoute exactement 34 aides WAVETABLE validées après tensor.enabled. W019 remplace un texte en place, sans changer l’effectif.

Conserver les 95 références T5, le sous-total historique 979 + 95 + 1 et la position exacte de tensor.enabled. Exiger séparément les 34 références supplémentaires dans l’ordre prévu, leur résolution et leurs noms et phrases en français et anglais. Total strict de 1 109 fiches. Les empreintes et la restitution à l’octet près de T5B-HELP-01 restent en vigueur. Aucune autre comparaison ne change. Refaire t5_ui puis le passage Mac complet. Conserver le premier refus.

### U1 A3 · Contrôle préalable de la scène FM (PLAY & MIX)

Avant mesure, selon le § 9 de COMPOSANTS, les critères U1-GEO-01, U1-HIT-01 et U1-LIS-01, les décisions Q5, Q5b et la consigne A3 du 18 décembre. Première vérification ciblée sur la projection de ui/u1/Fm.inc, avec un témoin indépendant hors dépôt. Aucun remplacement du banc historique ni du passage Mac.

- Reprendre la géométrie de u1_fm3.py, à 1 440 × 900 et 100 %, scène (46, 210, 466, 284). Vérifier PAN de −1 à +1 et LVL de 0 à 1, coulisses à zéro et aller-retour sur la scène pour un opérateur isolé, erreur maximale 0,00001 hors des coulisses.
- Comparer les groupes de deux, trois et quatre opérateurs superposés à la position commune. Exiger l’ordre des numéros, un intervalle libre de 4 px, un centre de groupe inchangé, la prise séparée de chaque boule, l’absence de déplacement des valeurs et le retour des autres aux positions d’origine pendant le glissement.
- Vérifier les extrêmes, le centre et les positions intermédiaires. Aucun recouvrement involontaire des disques entre eux, du bord ou du repère de l’auditeur. Distinguer les disques des halos. Ne déplacer ni la projection, ni les prises, ni le dessin de référence hors des règles validées. La vérification des gestes hôte et de MUTE et ENABLE dans l’éditeur reste distincte.

### U1 A3 · Reprise du 18 décembre à 23 h 35

Accord du propriétaire « Oui, descendre YOU (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ». Sur la scène FM de ui/u1/Fm.inc, descendre le casque et le texte YOU de 18 px. Contrôler leur ancrage à y = 462 et 488 au lieu de 444 et 470. Le témoin temporaire garde les mêmes 3 444 configurations et exigences. Calculer à la fois l’écart au disque de référence et au disque déplacé pour les mêmes centres, avec contrôle des coordonnées réellement exposées par la scène. Zéro contact exigé, aucune modification de LVL, PAN, des boules ou des prises.

### U1 A3 · Contrôles de la page FM

Déclaration avant mesure. A3 ajoute 2 contextes FM aux 16 sélections du réseau. Les 3 vues et les 16 liaisons doivent rester accessibles. Les 100 unités de l’inventaire, les 90 paramètres sans doublon et les 109 lignes du document de bulles sont la référence. Règle de 23 h 35 pour les icônes et étiquettes, mesure avant et après. Les aides et les lectures restent locales à FM. Le verrou, les critères historiques, les seuils et known_failures ne changent pas.

- tests/wrapper/FmInteractionTests.h, testFmInteractions. Accord de 23 h 48 et correspondance F025–F026. Exiger le texte anglais entier « Linked · zero intensity » à la place du fragment « nulle ». Conserver présence et bouton actif, tous les autres contrôles et les trois largeurs isolées.
- tests/wrapper/U1Tests.h. Énumérer séparément les 18 contextes FM, 44 au total contre 42 en A2, maintenir les témoins d’A2. Vérifier 16 choix dont la diagonale sans écriture, rôles et légendes, clavier, retours de MATRIX, relevés FM frais et arrêt de la captation masquée. Pour la scène, vérifier le glissement couplé PAN/LVL et une seule annulation, aucune modification MUTE ou ENABLE, 3 444 configurations de géométrie. Vérifier la lisibilité et les prises aux quatre zooms avec et sans Inspector, sans barre au format de référence. Au repos, zéro invalidation inutile. Trois chauffes et 30 dessins par série ×1 et ×2, 1 et 64 liaisons, au repos puis en mouvement, p95 strictement sous 33,33 ms pour la nouvelle animation et limites historiques maintenues.
- tests/wrapper/R2MTests.cpp. Étendre RM-LAY-01, RM-LAY-02, RM-TAB-01 et RM-COST-01 à FM en conservant WAVETABLE et les parcours historiques des pages restantes. Les 56 mesures A1/A2 ne doivent pas empirer.
- tests/wrapper/R2OTests.cpp et ModRingDayTests.h. En FM, relever le vrai nom au-dessus du cadran pour (c) et (d) en conservant le relevé historique. Zéro contact, point masqué à midi ou troncature sur les commandes migrées. Même geste et mêmes seuils sur le ratio dans TUNING & SOURCE.

### U1 A3 · 18 décembre 23 h 59 · petits cadrans des opérateurs FM

Avant mesure. Décision « 32 px, le minimum utile (Recommandé) ». Vérifier sur le Mac les neuf petits cadrans des quatre opérateurs, dans des cellules DAY de 64 × 74. Fixer le diamètre à 32 px avec le même centre (32, 35,5), aucun changement de cadre ou de valeur. Corps 9,6 de la maquette car le corps 12,5 exige entre 9,094 et 9,357 px contre 8 disponibles. Domaine de repli autorisé de 31 à 27 px par ordre décroissant, sur échec mesuré seulement. Banc local puis tests/wrapper/R2OTests.cpp. Vérifier 0 à 3 anneaux, coordonnées, extrêmes, dégagement du nom, points à midi, prises, conservation de la base et annulation de chaque prise, sans changement de geste ou de seuil.

### U1 A3 · Contrôle de la demande F8 et largeur des choix MOD

Banc temporaire de diagnostic. Parcours ajusté aux 44 contextes dans tests/wrapper/U1Tests.h, assertions de captation de visibility et Audio::play conservées intactes. Relever séparément, sans autre demande, les deux compteurs pour un bloc de 1 600 échantillons, cadence interne de 48 000 Hz. Attendre 1 600 écritures par anneau pour chaque vue FM visible et réactive conformément à F8, zéro sur sortie ou masquage. Contrôler aussi le partage avec PERFORMANCE. Aucun changement de seuil. Relever la largeur de chacun des choix MOD en gras et la place disponible avant tout recalage du texte.

### U1 A3 · Repères des cartes et écran vide

Relevé de montage à 1 440 × 900. Le calcul de marge du panneau de gauche place la scène 16 px trop à gauche, x = 30 au lieu de 46, soit un centre d’écoute x = 263 au lieu de 279. Rétablir l’origine de la maquette et du témoin validé (46, 210), scène 466 × 284, sans aucune modification de sa géométrie interne ou du calcul des prises. Le tiret du signal absent doit être lu en UTF-8 comme celui de la grille.

### U1 A3 · 19 décembre 2026 à 0 h 26 · F8 et quatre libellés MOD

Avant toute mesure de reprise. Décision « Oui, appliquer ma décision (Recommandé) ». Dans tests/wrapper/U1Tests.h, fonction visibility de U1-VIE-01, le témoin de demande réseau devient la demande externe OU la présence de la vue FM affichée en mode réactif. Vérifier aussi la disparition et le retour de la demande en masquant et en réaffichant l’éditeur au sein des trois onglets. La demande propre de PERFORMANCE reste indépendante. Audio::play et Window::read inchangés. Conserver 1 600 écritures par anneau en demande, zéro autrement, 800 en sortie, la fraîcheur sur 512, les profils d’observation et toutes les autres attentes et limites.

Recalage règle 2 dans ui/Components.cpp pour les seuls choix MOD des quatre opérateurs. Mesurer THROUGH-ZERO FM en gras avant et après contre les mêmes 108 px, avec la police réellement peinte. Vérifier aussi les trois autres choix, les cadres et les prises inchangés. Refaire les trois captures pour la position de STAGE et le tiret.

Diagnostic du premier échec après adaptation. Sans PERFORMANCE, NETWORK visible donne 1 sur les trois premiers blocs. Après m.setVisible(false), la demande reste à 1 jusqu’au rafraîchissement suivant. Le changement de visibilité de l’ancêtre n’appelle pas visibilityChanged sur chaque descendant. Appliquer la décision F8 dès le masquage via ComponentMovementWatcher dans ui/u1/Fm.inc, sans attendre de rafraîchissement ni retarder la lecture du contrôle. Reprendre exactement les mêmes vérifications, notamment le premier bloc après masquage.

### U1 A3 · Dénominateurs et ajouts FM avant contrôle

- T5-HELP-01 et T5B-HELP-01. Les bornes de fin A2 (1 109 fiches) excluent les 136 références approuvées de FM. Règle 1. Conserver intégralement le contrôle des préfixes A2, vérifier en plus les 136 fiches bilingues et les empreintes des fichiers complets.
- TEL-INV. Fm.inc ajoute quatre couples fichier/champ (fmScope, wtScope, engineRate et noteHz). Attendre 97 lectures dans 16 fichiers et 56 champs, avec empreinte sur les 93 lectures précédentes. Aucun accès de production supplémentaire.
- UI04 et COV-R1. Comptage indépendant par composant, famille, vue et zone. Deux contextes de plus par configuration. Retirer les quinze répétitions des mêmes cartes de quatre opérateurs et du grain commun, conserver les seize liaisons et LOOP. Inclure les sélecteurs, la barre, les rangées locales et l’Inspector. Comparer les relevés aux contributions attendues avant de lancer les contrôles.

### U1 A3 · Détail des parcours avant exécution

UI04-COV attend 40 contextes hors TENSOR et 712 états (1 790 − 15 × 4 × 18 choix alternatifs + 2 racines), 44 et 1 012 avec TENSOR. UI04-CLIP attend 20 500 − 15 × 73 × 12 + 16 = 7 376 commandes hors TENSOR. UI04-NAV passe à 24 × 44. COV-R1 vérifie 480 visites hors TENSOR avec les décomptes par famille du CSV. Le relevé indépendant retrouve ces contributions. RM-LAY-01 et 02 passent à 18 cas chacun, FM ajoute deux vues à chaque taille. RM-TAB-01 exige deux paires locales et une rangée générale. RM-COST-01 conserve les six séries et ajoute les deux autres vues FM. DAY_MOD_RINGS suit RATIO dans le contexte 16. Aucun seuil modifié.

### U1 A3 · MO-RING-GAP-01, préparation et contrôles FM

Conserver la population de 206 boutons du parcours historique en visitant les trois vues FM (un INTENSITY, 28 cadrans et 13 cadrans). À part, activer successivement chacune des seize liaisons pour rendre INTENSITY utilisable. Étendre le relevé des noms en haut aux 57 identifiants continus FM, soit 171 prises et annulations supplémentaires en plus des 36 de WAVETABLE. Conserver les anciens rectangles à part, les valeurs, le test DEC, les 1,5 px, les seuils de couleur et les limites de chaque commande.

### U1 A3 · 19 décembre, 0 h 42 · correspondances FM et règle 6

Avant mesure. Accord « Oui, adapter (Recommandé) » et règle 6 « Oui, sans s'arrêter (Recommandé) ». Dans testB204Application, isoler uniquement les huit identifiants ENABLE et MUTE des opérateurs 1 à 4 sur la page FM. Exiger une occurrence de chacun au montage initial de PLAY & MIX, le nom exact, le type Bool, zéro entrée de liste dans le registre et deux positions OFF puis ON dans cet ordre. Conserver la comparaison générique pour les autres réglages, dont les vraies listes FM. Exiger dans U1Tests.h toutes les positions, le clavier et l’annulation de chaque commande à crans ou liste de FM. Vérifier également SOURCE et TRANSFORMS, sélections sans écriture.

Catalogue, LBL-TABLE et B204. Conserver les empreintes antérieures, ajouter et vérifier les 50 nouvelles occurrences de commande (33 sélecteurs, 16 intensités, GLOBAL GRAIN) et leurs 106 options (2 + 4 × 26). Les 40 autres commandes conservent leurs noms et leur famille. Contrôler séparément les noms montés et les alias de l’ancien composant. Attendre 3 444 occurrences en tout, dont les 424 de P1, 184 appliquées et 240 retraits, zéro absence P1. Ne retirer aucun échec historique. Comparer les trois compteurs B204-APPLY à 3, 17 et 44. Refaire également Z-NAMES et le contrôle de microcopie.

### U1 A3 · Diagnostic des anneaux après le premier parcours monté

Le premier parcours signale RATIO hors cadre et totalise 18 points masqués et 16 prises manquantes sur l’ensemble des commandes migrées. Le texte de synthèse regroupe les points des deux pages. Relever séparément, depuis une copie temporaire de R2OTests.cpp, identifiant, diamètre, centre, rayon du point extérieur, état, pixel, prise et annulation. Aucun changement de condition ou de valeur pour ce diagnostic.

### U1 A3 · RATIO à 103 px, points à midi et prises

Avant reprise. Accord « Oui, 103 px fixes (Recommandé) ». Dans Components.cpp, limiter le cadran utile de chacun des quatre RATIO de FM à 103 px en conservant le centre (63, 82,5), la cellule 126 × 169 et la valeur. Contrôler le troisième point et les prises de zéro à trois anneaux. Marge latérale attendue 63 − 51,5 − 10 − 1,25 = 0,25 px.

Règle 4 pour le banc MO-RING-GAP-01. Dans le parcours FM ajouté, une base normalisée de 0,25 et une profondeur de 0,25 ne placent pas forcément le point à midi. Les paramètres de fréquence emploient des échelles différentes. Préparer la profondeur par recherche de la valeur normalisée 0,5 via modReach et la conversion hôte, comme dans DAY_MOD_RINGS. Garder la base, toutes les comparaisons de pixel et de geste, le nombre de prises, les annulations et les seuils. Distinguer les compteurs des deux pages dans le journal.

### U1 A3 · Parcours des aides, commandes et sélecteurs de FM

Règles 1, 4, 5 et 6 avant mesure. R2PTests.cpp, inclure les 136 fiches FM en plus des 1 109, 544 compositions en plus des 4 436. Sonder les trois vues dans RP-TXT et RP-OFF. Deux visites communes supplémentaires de 26 cibles et 3 × 6 choix locaux, mêmes 75 paramètres sur les trois vues. Valider chaque titre FM et ses deux consignes de clavier comme en A2. Pour RP-GEST, retrouver l’aperçu modifié F001/F002 à sa référence validée. DaWorkflowTests.h, choisir TUNING & SOURCE pour OP1 RATIO. CrossLeverTests.h, visiter les trois vues FM et distinguer les huit Bool montés à deux crans sans option moteur. Garder les anciennes comparaisons ailleurs. U1Tests.h, vérification systématique des deux rangées et des 106 positions avec Undo/Redo, et du déplacement PAN/LVL pour chaque état MUTE/ENABLE. Aucun changement de geste, seuil ou registre.

### U1 A3 · Aperçu de structure F002 dans RP-TXT-01

Le composant d’aperçu est à présent lui-même porteur d’une aide en plus de la liste de structure. Il ajoute une cible sur NETWORK, en plus de 2 × 26 commandes communes et 3 × 6 choix locaux. Exiger explicitement la présence de cette cible étiquetée et la référence bilingue validée. Total théorique 2 221 + 52 + 18 + 1 = 2 292 sondes. Le premier relevé confirme les 2 292 sondes avec 44 manques historiques, comme en A2.

### U1 A3 · Parcours complets à 44 contextes et rendu historique

Le premier wrapper de préparation a signalé les anciens dénominateurs. Avant reprise, appliquer les parcours du plan. testUiCoherence (WrapperTests.cpp) attend désormais les 18 contextes FM et parcourt les deux vues ajoutées. TRK-G et TRK-MAP (GestureTests.cpp), NC-G (NeuralCellTests.cpp) exigent 12 × 40 visites non TENSOR au lieu de 12 × 38, TENSOR reste à 48. RI-TIP-01 (R2ITests.cpp) passe de 6 × 42 à 6 × 44 dont 24 TENSOR. AX-01 (B205Tests.cpp) reprend exactement les 1 012 états de UI04-COV, dont les 300 états TENSOR. Les 782 vérifications restent obligatoires.

Règle 4 pour UI04-RT et UI04-DSP. Le parcours de 44 vues interrompt la septième visite de TENSOR. Reconstituer pour ce rendu seulement les 42 contextes A2 en retirant de la séquence les deux nouvelles vues FM, couvertes dans les parcours à 44 vues. Maintenir les 16 liaisons et les 7 × 4 visites, 300 blocs, 153 600 valeurs, seuils et comparaisons inchangés. Aucun point d’entrée local de test dans WrapperTests.cpp.

### U1 A3 · Navigation de FM et coût du réseau

Avant reprise, règle 4. Quand les panneaux s’empilent, amener la rangée dans la zone visible du viewport avant le contrôle du composant touché. Premier relevé de diagnostic à 1 440 × 900, 15 centres hors fenêtre et 6 sous l’inspecteur. Aucun changement de cible ni de comparaison. Pour les listes de CROSS_LEVER ouvrir NETWORK explicitement après PLAY & MIX.

U1-COUT-01 conserve les huit séries du réseau FM seul et les 24 séries de la page, mêmes cadences et mêmes plafonds. Premier essai du réseau au-dessus de 2 ms dans les huit séries. Profil du cadre fixe ×1 et ×2 de 3,040 et 11,431 ms. Utiliser uniquement pour la monture fixe de FM le HudMountCache existant de paintHudMount. Contrôler les pixels avant et après à deux valeurs, le réseau et les données de FM restent redessinés en direct.

### U1 A3 · Recalage de la légende de sortie NETWORK

Règle 2. À 1 440 × 900 le bas du bandeau TO THE MIX est à 848 pour une limite de peinture à 837. L’étiquette du niveau 0.50 se termine à 805 et celle de la boucle OP1 commence à 799. Ancrer le bandeau dans la zone effectivement peinte du réseau et réserver 2 px de marge. Contrôler à nouveau les deux légendes, sans changer les réglages, les nœuds, les liaisons ni les prises.

### U1 A3 · Témoins FM de U1-DOT-01 et U1-HELP-01

Ajouter sur OP1 et OP2 les deux sens de TUNING, le timbre global, le panoramique, les liaisons entrantes et sortantes. Vérifier la profondeur de départ nulle, la même modulée, la liaison coupée et le retour, puis la réouverture et la conservation du morceau. Inclure les deux langues et les seize cellules déjà visées dans les contrôles du réseau.

### U1 A3 · Préparation des deux témoins de MOD

Règle 4. Le témoin à profondeur OP2 → OP1 nulle gardait une seconde entrée active, WT → OP1 à 0,50 dans defaultState(). Le premier essai contradictoire sur op1.mode est donc expliqué. Mettre la seule profondeur DepthWtOp1 à zéro dans les deux témoins pour isoler OP2 → OP1. Attentes et vérifications inchangées.

### U1 A3 · 19 décembre, 1 h 09 · Déclenchement du dessin de FM WAVE

Décision « Garder le test, corriger l'écran (Recommandé) ». Règle 3, rétablir le repos de l’écran dans ui/u1/Fm.inc, sans exception dans RM-COST-01. Conserver tests/wrapper/R2MTests.cpp à l’objet Git 84fd56e4e91ba85a9ccce7fb8a4e9fac252ce49a de la préparation précédente. Comparer les ordonnées projetées des deux courbes et les hauteurs des barres au dernier tracé retenu, seuil d’un pixel écran. Garder les transitions d’état, les changements de vue et de hauteur, les 512 échantillons et les 100 ms. Contre-épreuves hors dépôt sur le Mac, parcours complet du wrapper, puis passage officiel si conforme.

### U1 A3 · 19 décembre, 1 h 18 · FM WAVE figé sans note

Décision « Figé + « jouez une note » (Recommandé) ». Dans ui/u1/Fm.inc, conserver la dernière projection pendant le repos et afficher la consigne anglaise validée. À la première ouverture sans note, garder une zone vide avec la consigne. Lire la première fenêtre complète dès disponibilité, puis espacer les captures de 100 ms. Aucune modification du moteur, de la demande de captation ni de RM-COST-01. Vérifier hors dépôt les images et les demandes de dessin avant la note, pendant, après relâchement, à la reprise, au changement de vue et à la perte de données. Refaire le wrapper intégral et le passage officiel.

### U1 A3 · Bande du message au relâchement

Règle 2. Le premier cadre du message (y local 28 à 45 exclu) recouvrait de 7 px la zone possible des barres de HARMONICS (départ à 38). Deux comparaisons du bandeau entier différaient de l’ouverture, même si les lettres n’étaient pas sur la barre du premier rang. Limiter le bandeau à [27, 37[, une marge de 1 px, sans déplacer ni changer un point du tracé. Vérifier de nouveau les pixels du bandeau en entier et du graphe au relâchement dans les trois modes.

### U1 A4 · CROSS · Déclaration avant mesures

Décision du 19 décembre à 1 h 56 et plan U1, annexes CONTROLES et INVENTAIRE, C001–C093 et N29–N38. Les anciennes commandes restent accessibles sur trois vues. Sur FM→WT, on choisit une case par son fond avant de trouver son grand cadran. Le poussoir porte le même paramètre et le même slot. Aucune modification du son, des seuils ni des échecs connus.

- Règles 1 et 4. Dans tests/t5/Editor.cpp, tests/t5b/Editor.cpp et tests/wrapper/R2PTests.cpp, conserver les préfixes avant A4, contrôler les 17 ajouts bilingues et le geste du poussoir, visiter les trois onglets et leurs vues. Aides intégrées avant relecture selon le feu vert.
- Plan et règles 4 et 6. CrossLeverTests.h et CrossOffTests.h rejoignent le bon onglet et la bonne case avant chaque essai. Même état moteur, 4 leviers directs et 35 dans SELECTED LINK. Le gris du centre inactif reprend celui de WAVETABLE (règle 3). Tester aussi sélection sans écriture, pression, glissement sans bascule, verrou, clavier, annulation et quatre cartes synchronisées au sélecteur. Préserver niveaux, modulations et identité des routes.
- R2MTests.cpp. Ajouter les trois vues de CROSS aux six migrées. Vérifier 16, 44 et 7 commandes interactives, 37 sélections, deux rangées locales à trois choix, géométrie à 1 440, 1 600 et 1 920 et zéro repeint au repos sur 60 rafraîchissements pour chacune. Maintenir les anciennes visites de PROCESS et les témoins non migrés.
- Ui04Tests.cpp, CoverageTests.cpp et parcours associés. 36 contextes supplémentaires, soit 76 hors TENSOR et 80 avec TENSOR. Les choix de CROSS exposent 3 + 35 × 4 + 5 états contre 10. Les 4 contextes TENSOR restent séparés. Règle 4 pour l’accès aux commandes sur les trois onglets.
- B206Tests.cpp. Ajouter au relevé figé les accès des copies privées X2 dans Displays.inc et ceux de la prise X4 dans Cross.inc, commandes datées, pertes, fraîcheur et arrêt. Contrôler chaque couple fichier/champ et conserver les preuves antérieures.
- B204Tests.cpp et R2B2Tests.cpp. Distinguer les légendes de la carte, de la grille et des sélecteurs de la maquette des libellés historiques conservés ailleurs. Règles 5 et 6, toutes les positions, clavier et annulation. Aucun retrait. B204-APPLY doit rester à 3 absences, 0 non appliquée et 26 hors table au plus.
- U1Tests.h. Éprouver les deux sens sur une note témoin à origine commune, le témoin neutre, les sept voies alignées X4 en stéréo, MIX, CROSSFADE, RING et AM dans les deux sens, le gel du tracé au repos et la fin de la demande à la sortie. Conserver les contrôles historiques à part.

A4, après le premier parcours R2-M. RM-LAY-01 a réellement visité 26 cas, dont 6 défilent, et RM-TAB-01 dépend de cette vérification. Rectifier la préparation du total écrit à 22 par erreur. Les deux états de modules au rang 2 s’appliquent aux trois onglets à chacune des deux largeurs, soit 2 × (3 + 3 + 3 × 2 + 1). Les 26 visites sont maintenues. La vue de CROSS doit reprendre comme FM le pixel commun déjà décompté dans son cadre. Règle 2 également pour le titre WAVE › HARMONICS (88 à 110 px) et rappel du choix LIN FM, TZFM ou EXP FM dans la colonne FREQ. Zéro défilement, zéro recouvrement, zéro élément coupé.

A4, après COV-R1 et TEL-INV. Les 912 visites donnent les dénominateurs à publier selon le plan, ancien total A3 dans la colonne avant. Les 2 prises privées des anneaux X2 doivent nommer explicitement network output dans l’inventaire. Aucun changement de comparaison. Dans Ui04Tests.cpp, conserver exactement la séquence des 42 contextes du rendu audio de référence, comme en A3. Les 36 sélections supplémentaires sont parcourues dans l’inventaire et la navigation. UI04-CLIP ajoute 12 × (7 + 35 × 43 + 3 − 52) commandes et 36 × 8 accès Inspector. Dans R2PTests.cpp, compter aussi la substitution des 35 leviers par un seul levier visible selon C2. Bilan supplémentaire de 45 sondes (deux visites de 26 cibles communes, 18 segments, 8 accès des cartes, un cadran, 34 leviers de moins). Ancienne différence de 24 sondes conservée au bilan, aucun abaissement. Pour les légendes, 35 INTENSITY, 5 sélecteurs et 14 positions dans U1-LABEL-ADDITIONS.csv. Contrôle du préfixe et empreinte sur les 54 ajouts.

A4, après B204. Première lecture 54/54 ajouts mais le titre CROSS AUDIO de N38 ne passait plus par le registre. Le reprendre au dessin dans ui/u1/Cross.inc avec sa référence d’origine sans changement du contrôle P1. Pour les dix options historiques de DIR, FREQ MODE, BUS MODE et AM DIR remplacées sur la page, exiger chacune des deux légendes de la même position définies à l’inventaire et toutes les options de production dans B204Tests.cpp. Les autres contrôles sont conservés. Bilan initial 14 absences, 0 non appliquée, 26 hors table.

A4, parcours de préparation. WrapperTests.cpp (testUiCoherence uniquement), GestureTests.cpp, NeuralCellTests.cpp, R2ITests.cpp et U1Tests.h parcourent les 37 contextes CROSS, soit 80 au total dont quatre TENSOR. L’attente du profil 4 de X4 est limitée à AUDIO affiché. Les autres demandes et l’extinction restent contrôlées.

A4, après le premier parcours général. Décompte UI04-ALIAS selon CONTROLES. La première recette de paramètre voit le couple OP1→WT simultanément en poussoir et dans la carte, soit 56 au lieu de 55, dont toujours 47 TENSOR. En complément, vérifier les 35 couples séparément, deux affichages exacts par couple avant et après réglage et retour. AX-01 (B205Tests.cpp) retrouve les 782 identifiants sans écart. Actualiser son décompte à 1 150, mêmes 138 états ajoutés que UI04-COV. Aucun assouplissement.

U1Tests.h, ajouter à la navigation les 32 rangées CROSS, leurs 288 clics intérieurs, les limites, le focus et les deux langues. Exiger les 14 positions des cinq sélecteurs, une écriture hôte et son annulation, les 35 sélections neutres et les gestes de liaison. U1-COUT-01 ajoute 24 séries CROSS au protocole précédent, 30 mesures par série, plafond animé strict de 33,33 ms au 95e centile. R2OTests.cpp, MO-RING-GAP-01 suit les 47 paramètres continus et les 35 présentations de détail, conserve le relevé historique, vérifie les trois anneaux, leurs prises et l’annulation sans modifier les seuils.

A4, après U1-COUT-01 et MO-RING-GAP-01 ciblés. Règle 3 et CONTROLES, consommateur borné des huit mesures. La comparaison historique de la file après chaque rafraîchissement est inchangée depuis WAVETABLE. Échec à la troisième chauffe animée de C3. Diagnostic sur copie, commande 772 inchangée, banque identique, paquet de profil 4 de 64 dates encore en tête. Dans ui/u1/Cross.inc, rétablir comme sur WAVETABLE la lecture à chaque rafraîchissement visible (256 paquets au plus), garder les 100 ms pour l’affichage et le seuil d’un pixel. Conserver le test intégral et les 24 séries.

A4, règle 2 et solution des cadrans fixes. Cinq noms exigent 9,34 à 9,35 px sur une bande de 6 px. Reprendre 10 px entiers en fixant CROSS LVL à 35 px au lieu de 42 et les quatre poids à 34 au lieu de 41. Centres et valeurs d’origine, de zéro à trois anneaux. Vérifier la géométrie, les prises et le retour après annulation. Aucun changement de geste ni de seuil.

A4, règle 4, préparation du témoin X4 dans U1Tests.h. La première exécution de crossReadings sur le banc temporaire quick s’est arrêtée par SIGSEGV (rapport macOS de 6 h 59 min 31 s dans crossReadings). Le canal factice était construit sans la réservation hors traitement exigée par ObservationChannel. Appeler reserve() une fois avant le premier dépôt, comme pour le canal préparé du moteur. Aucune autre modification au témoin, aux mesures ou au produit pour ce point.

A4, complément de couverture U1Tests.h. Appliquer le parcours géométrique de FM à CROSS aux trois tailles, quatre zooms et deux états d’Inspector. Exiger les 52 identifiants liés, 53 présentations simultanées cumulées sur les trois onglets (7, 43 avec le double affichage, 3), 14 options et les deux langues. Le comptage R2-M séparé inclut aussi leviers et actions. Conserver intégralement le contrôle FM.

A4, après d03c955e-1 conforme. Règle 1. La ligne courte gest.u1_push ne reprend pas l’indication sur la couronne violette de cross.grid du plan TEXTES. Dans ui/HelpBubbles.cpp, sur le disque des 35 poussoirs conserver la fiche du paramètre et lui joindre la phrase entière de cross.grid au lieu de répéter le geste court. Sur le fond, montrer cross.cell. Garder la ligne courte sur la valeur. Aucune modification du catalogue ni des prises. Dans U1Tests.h, ajouter pour chaque case le contrôle des trois aides FR et EN sans retirer celui du paramètre au centre. Refaire le passage Mac.

### U1 A4 · 19 décembre 2026, décision de 8 h 35 · préparation de PANIC-SAFE

Règle 4, dans tests/wrapper/GestureTests.cpp, runPanicSafety uniquement. Le refus 6f522fb2-1 est conservé. Sur copie du banc Release, le geste reçu par le bouton de 100 × 34 px va de (50, 17) à (50, 97). JUCE 9.0.6 interroge aussi la position courante de la souris du Mac pendant le glissement. Avec chacune des deux versions de HelpBubbles.cpp, seul puis après runTrackContract, déplacer uniquement le pair de test invisible pour superposer le bouton au pointeur réel reproduit 0, 1, 2 dans 8 cas sur 8. Hors recouvrement, 16 cas sur 16 donnent 0, 0, 1. Le premier rappel parasite arrive après le glissement, avant le retour au centre.

Avant la première mesure du scénario, placer seulement cet hôte factice au-delà du bord droit de l’ensemble des écrans, sans déplacer le pointeur. Conserver le dispatch JUCE, les coordonnées locales, les pauses, les lectures et la comparaison exacte 0, 0, 1 avec identification R1. Refaire les mêmes 24 cas sur copie, vérifier les états, l’unique rappel et le vrai clic, puis le passage Mac sur le nouveau commit. Aucun changement de produit, de seuil ou de liste d’échecs.

### U1 A5 · PROCESS · avant mesure

Décisions du 19 décembre à 1 h 56 et 9 h 32, plan U1 et annexe CONTROLES. Dix contextes de PROCESS remplacent un contexte. 89 contextes dont 85 hors TENSOR. Aucun changement de seuil, de référence sonore ou de known_failures.

- Règles 1 et 6, tests/t5b/Editor.cpp, helpTest et tests/wrapper/R2PTests.cpp. Vérifier 14 fiches bilingues de PROCESS en plus, les neuf modifications ARM et reconstituer les octets A4 avant le contrôle des empreintes historiques. 56 rendus supplémentaires, conserver chacun des anciens décomptes.
- Règle 6, tests/wrapper/WrapperTests.cpp, TA-07w. Garder DRONE et l’armement réel dst.gl1.arm après restauration, avec désarmement sans autorisation et armement explicite. Compléter dans U1Tests.h pour les neuf ARM, OFF et ON par le clavier, la liste et la rotation, bloc audio pendant le geste, interruption, retour, répétition, PANIC, annulation et rétablissement. Seule la validation OFF vers ON par l’utilisateur autorise, une fois.
- Retraits partiels Y2, gabarit historique de 124 px, pile sous la taille minimale déclarés au registre avec les citations du plan. Tests de remplacement de l’annexe CONTROLES, mêmes seuils.

Complément A5 avant les parcours. Dans tests/wrapper, WrapperTests.cpp et U1Tests.h parcourent 3 + 18 + 37 + 10 + 2 + 1 sélections, U1-VIE exige les profils 1, 2 et 3 sur les chaînes et 0 sur FULL CHAIN. B206Tests.cpp et B2-06-TELEMETRY-INVENTORY.csv recensent observation et noteHz dans Process.inc. Ui04Tests.cpp, R2ITests.cpp, GestureTests.cpp, CoverageTests.cpp et NeuralCellTests.cpp comptent les neuf contextes supplémentaires à chaque taille. UI04-COV attend le parcours exhaustif des commandes discrètes de chaque module choisi. Calcul à partir des types et sous-choix, paramètres restitués après chaque exploration. Les trois chaînes exposent chacune quatre choix de filtre actifs et deux fois huit choix de destruction actifs, chacun essayé avec chacune des trois sélections. Les réglages communs et MORE apparaissent avec le module choisi.

R2MTests.cpp atteint les neuf sélecteurs sur leur chaîne avant les 18 clics FULL CHAIN. RM-LAY-01 garde les 26 parcours et étend PROCESS aux dix contextes à vide et en F4/Y1/D2, RM-LAY-02 aux dix contextes aux tailles du plan, RM-TAB-01 exige aussi les deux rangées de PROCESS, RM-COST-01 couvre les quatre onglets, zéro repeint au repos. R2OTests.cpp exige zéro poignée Y2 et conserve les dépôts des 21 sources, 105 minimum. Préparation et parcours uniquement en dehors des adaptations de présentation du plan.

A5, après premier ciblage R2-M. RM-CTL-01 retrouve les 239 et 296 identifiants mais manque 435 réglages sur les 69 changements de type à page cachée. Règle 3, rétablir la mise à jour dès le prochain rafraîchissement dans SoundDesignV2.cpp, contrôle inchangé. WS-S03, douze écarts sur les anciennes plaques. Selon CONTROLES B et J, R2DTests.cpp parcourt les trois onglets successifs dans l’ordre, vérifie les mentions de trajet, les deux commandes de sortie après GLOBAL, les mêmes PRE / POST, la description de FULL CHAIN et la chaîne Z. R2PTests.cpp, R2GTests.cpp et R2ITests.cpp atteignent le quatrième onglet pour le menu, les coûts, les témoins et HOLD. R2GTests.cpp garde à part les 124 px, vérifie en production les cotes de la page, les libellés complets FILTER et DESTRUCT 1 / 2 et les mêmes mesures aux trois tailles. Aucun changement de seuil.

A5, décompte vérifié avant reprise. La première estimation de 613 états pour PROCESS était fausse. Relevé indépendant de chaque commande discrète par écriture hôte sur une instance isolée. Avec les trois types sur OFF, une visite initiale, 4 + 8 + 8 alternatives de type. Les modes du filtre donnent 6 + 2 + 3 = 11 sous-choix, plus 4 × 5 réglages communs alternatifs et FREEZE de F4 quand le filtre est choisi. Chaque destruction donne 2 (D1) + 3 (S1) + 1 (N2) + 4 (S2, FFT et FREEZE) = 10 sous-choix dans le module. Ajouter 3 armements, FREEZE et FB MODE de D2, DETECT de Y2 quand elle est choisie. Donc 73, 58, 58 en WT et FM. En GLOBAL, une alternative LIMITER par sélection. FULL CHAIN donne une visite. Total 571 au lieu de 254 (1 + 3 × (20 + 32 + 16 + 16) + LIMITER). UI04-COV et AX-01 attendent 850 − 254 + 571 = 1 167, plus 300 TENSOR. UI04-CLIP ajoute 12 × (9 × 3 + 3 × 2 − 11) et 9 × 8 accès Inspector. Premier relevé préservé, 1 467 états et 26 980 commandes, zéro identifiant manquant. Ui04Tests.cpp conserve aussi la séquence des 42 contextes pour le seul rendu historique, 28 visites TENSOR. B205Tests.cpp, règle 6, ARM au clavier avec les deux flèches et mesure du cadre de focus sur l’authentique ARM à 100 et 150 %, en conservant la preuve Espace et Entrée des cellules encore présentes.

A5, après le premier parcours préparatoire, avant reprise. Règle 4 dans GestureTests.cpp, sélectionner le filtre WT actif dans SD-FOCUS, puis repérer son cadran réel et l’écran à droite ou en dessous dans SD-RESIZE. Les deux gestes sont conservés avec le même objet, le même parent, la même transaction et la même fin. La pile à 1 000 px reste observée à part du minimum de production. R2GTests.cpp remonte dans PROCESS le témoin isolé OpticalDisplay de G-02, hauteur historique 124, largeur mesurée du parent, pour RG-MOCK et RG-COST (18 planches, deux montages, 12 coûts). Le vrai FULL CHAIN reste mesuré dans G-03. TEL-INV, préciser le prélèvement P3 dans le CSV à la manière de W6, dernier bloc du canal, entrée et trois frontières. Le contrôle ne change pas.

Règles 5 et 6, R2KTests.cpp, RK-FLT-01. P001–P003 de l’inventaire impose OFF, F1, F2, F3, F4 dans PROCESS. Vérifier pour chaque indice ces noms exacts et les noms complets historiques dans PERFORMANCE. Conserver les trois filtres, les cinq choix, les 30 vérifications CUTOFF et RES et tous les autres critères. B204Tests.cpp et R2B2Tests.cpp, contrôler les formes PROCESS et les correspondances nominatives A5 dans U1-LABEL-ADDITIONS.csv, à part des anciens emplacements. Vérifier les booléens par leur type, zéro option moteur et les deux crans OFF puis ON. U1Tests.h contrôle les positions, le clavier et l’annulation. COV-R1, publier les dénominateurs calculés avec les neuf contextes supplémentaires par taille, les trois modules de chaque chaîne, la sortie sur les trois cartes GLOBAL et les deux rangées locales hors FULL CHAIN. Aucune modification du classement ni de la barrière.

A5, décision du 19 décembre à 10 h 07, « Oui, adapter (Recommandé) ». Dans tests/wrapper/GestureTests.cpp, SD-FOCUS, seul flt.wt.cutoff. Exiger 1 000 Hz au registre, vérifier que le défaut du paramètre et la position après double-clic sont bien la position normalisée de ce défaut. Exiger la valeur de son aller-retour JUCE à 0,000001 Hz près. Relever à part l’écart signé au nominal. Garder les dix cas, les autres valeurs de référence, la disposition et les gestes. Premier écart au nominal conservé, −0,000305176 Hz.

A5, contrôles complémentaires avant mesure. U1Tests.h, 69 états des neuf modules par configuration, 425 identifiants, 54 réglages dans MORE, 100 sélecteurs et 296 positions avec flèches et annulation. Vérifier les cadres, les prises et les deux langues. R2OTests.cpp, MO-DND-01 exactement 105 dépôts. MO-RING-GAP-01 conserve les mesures historiques à part et couvre les 316 cadrans modulables de PROCESS avec trois anneaux, en vérifiant le nom peint, les prises, la géométrie et les annulations. La commande CEILING de la page à trois colonnes est sur GLOBAL, la visiter explicitement. Les autres pages gardent leurs critères.

A5, règle 4, préparation du relevé ajouté à MO-RING-GAP-01 dans R2OTests.cpp. Première mesure, 948 points visibles, 912 prises validées, 36 écarts après Undo sur Y1 RELEASE et D2 SIZE. Le rappel JUCE lit la valeur de l’hôte pendant setExact, avant le rétablissement de la base exacte. Vérifier la base affichée et la base du processeur juste après le glisser, puis la base du processeur immédiatement après Undo. Exécuter le rafraîchissement normal du cadran avant de comparer l’affichage après Undo. Consigner les lectures intermédiaires. Exiger l’égalité exacte partout, sans arrondi ni tolérance. Ne rien modifier pour les autres pages.

A5, règle 2. Le cadre en pointillé de CEILING et EXC LVL passe à 1 px à l’intérieur du haut de la bande du nom. Le placer 2 px au-dessus, à cadre de commande et prise inchangés. Dans U1Tests.h, ajouter à U1-VIE-04 la preuve du lecteur P3 des trois chaînes, PRE et POST. Comparer les quatre frontières stéréo à un témoin daté, 512 points alignés, retard cumulé et continuité obligatoires. Contrôler le seuil d’un pixel, l’absence de données anciennes après changement de type et l’arrêt à la fermeture.

A5, règle 4, DaWorkflowTests.h. Aux trois tailles de DAY_WORKFLOW, le banc cherchait les neuf étapes sur la chaîne WT et n’y trouvait plus le panneau du flux. Parcourir d’abord chacune des neuf cartes avec les mêmes algorithmes et la même vérification de visibilité. Puis ouvrir FULL CHAIN pour contrôler les neuf cibles PRE et POST. Aller sur GLOBAL pour la capture des actions. U1Tests.h complète le parcours des quatre onglets, des trois vues de chaque chaîne et des trois retours « open tab › », sans écriture ni modification de l’historique.

A5, règle 1 après le refus officiel 031b89f2-1. Nouveau FAIL unique T5-HELP-01. Dans tests/t5/Editor.cpp, tips::Checks::corpus s’arrête ligne 609 à la taille gelée à la fin de CROSS. Garder les 95 clés de T5, les 1 075 entrées historiques et tensor.enabled à sa position, les 34 WAVETABLE, 136 FM et 17 CROSS. Exiger en plus les 14 clés PROCESS relues dans leur ordre exact, la résolution de chacune et ses noms et phrases en FR et EN. Total exigé 1 276. Conserver intégralement T5B-HELP-01 qui a vérifié les octets et les neuf changements d’ARM. Refaire t5_ui en entier avant un nouveau passage Mac. Aucun changement de produit.

### U1 A6 · MODULATION · déclaration avant mesure

Référence A5 f3c02ce1. Les 15 présentations remplacent les deux positions de la bascule OPTIONS. Les cinq enveloppes, les quatre LFO et les six sources de RANDOM & FOLLOWERS sont parcourus séparément. Les 13 réglages d'une enveloppe, les dix d'un LFO et les neuf de RANDOM & FOLLOWERS gardent leurs identifiants. Vérifier les 4 × 10 réglages ensemble par LFO, leur indépendance, leur accessibilité et les quatre tailles légales (C1). Compteur à 0, 5, 63 et 64 dans MATRIX, refus à 64 et ajout à 63 maintenus. Retraits limités au registre CSV.

1. Aides FR/EN, douze ajouts U1-A6-BULLES, reprise exacte des fichiers antérieurs et conservation sans cible des quatre anciennes aides OPTIONS. Contrôles de corpus R2-P, T5 et T5b.
2. Bande des noms et anneaux selon A2–A5. Les trois losanges de chaque enveloppe restent sur le tracé et dégagés. Géométrie et coût R2-M étendus à MODULATION. Aucun changement de tolérance.
3. Maintenir les gestes des éditeurs, le zoom de chacune des cinq enveloppes, les prises et le rappel depuis MATRIX.
4. Parcourir les vraies sélections dans les bancs du plan § D, le relevé des contextes, la couverture, les contrôles de visibilité, de télémétrie et les coûts. Garder les anciennes séries, les dénominateurs recensés et la comparaison A1 pour la page restante.
5. Textes M001–M143 selon l'inventaire, SHOW ALL et SHAPES. Garder le catalogue historique, compter les retraits séparément. Limites avant passage pour B204-APPLY, 3 absences, 0 non appliquée, 21 textes hors table.
6. Sélecteurs des enveloppes et des LFO, palette SHAPE de huit cases et liste DIV de quinze valeurs. Conserver tous les choix, vérifier clavier, annulation et ordre des valeurs. Le dessin Custom reste sur le chemin historique.

A6, avant reprise. La grille de quatre colonnes déborde sur ENVELOPES et laisse une case vide sur RANDOM et FOLLOWERS. Utiliser cinq, quatre et trois colonnes respectivement, titres des rangées sur la largeur disponible. Le relevé initial de P1 compte 229 comparaisons de taille de liste erronées. A6 reprend pour les 13 Bool SYNC et ONE SHOT le contrôle distinct de A5, type Bool, zéro option moteur, deux crans OFF puis ON. Les 39 commandes discrètes et leurs choix sont contrôlés par ID et indice. Les 4 anciennes touches OPTIONS deviennent les quatre titres OPTIONS peints de leurs cartes. ENVELOPES et RANDOM & FOLLOWERS sont relevés dans le sous-onglet. Contrôle séparé des anciens alias et du catalogue ajouté.

Parcours indépendant des 15 sélections, 5 + 4 × 6 + 4 × 25 + 6 = 135 états au lieu de 146 (deux fois les 24 écarts des enveloppes, 4 × 23 écarts des LFO, 4 écarts ONE SHOT, 2 états de départ). Soit 1 156 états sur 98 contextes historiques et 1 456 avec les 4 contextes TENSOR. U1-VIE-01 conserve les commandes inchangées à profil égal, contrôle les profils 8–11, 12 et 14 à la visibilité des écrans et le retour à zéro à la fermeture.

A6, ajustement de dénombrement avant reprise de UI04-CLIP. La première série ne trouvait plus ni commande coupée ni chevauchement mais conservait le total A5. Dans chacune des douze configurations, les mêmes 65 commandes d'enveloppe sont visitées une fois au lieu de deux. Les 40 commandes de LFO restent visitées une fois. Les neuf commandes du bas de RANDOM & FOLLOWERS sont visitées six fois au lieu de deux. Treize visites d'Inspector supplémentaires pour huit configurations. Attendu historique 25 556 + 12 × (−65 + 4 × 9) + 13 × 8 = 25 312. Les 1 424 TENSOR ne changent pas.

A6, avant reprise de ENV-11, TEL-INV, COV-R1 et MO-RING-GAP-01. ENV-11, 20 gestes hors fenêtre car fitWholeEnvelope ne trouvait plus « Tout voir ». Règles 4 et 5, sélectionner AMP et activer SHOW ALL pour le même cadrage. TEL-INV, la ligne historique de lfoPhase avait changé de fichier. Règle 3, rétablir sa lecture dans SoundDesignV2.cpp et la ligne initiale. Conserver intégralement les empreintes antérieures. Seules observation et sources sont ajoutées dans Modulation.inc. Dénominateurs R1 republiés après relevé des douze configurations. MO-RING-GAP-01, le premier parcours n'a vu que les sept boutons d'AMP, noms bas historiques. Parcourir les 15 sélections, garder le relevé historique, puis contrôler la position réellement peinte pour les 60 cadrans (31 + 20 + 9), 180 points et prises avec annulation. Aucun changement de geste ou de seuil.

A6, avant reprise du contour de DEC. Le parcours des quinze sélections finissait sur FOLLOWER GLOBAL, sans DEC accessible. Monter AMP avant la mesure. La consigne A4–A7 demande de suivre le nom peint et de conserver le relevé historique à part. Conserver celui de la bande basse, couleur historique et seuils compris. Mesurer aussi la bande de labelBox, graphite sur céramique, en inversant les trois canaux pour appliquer les mêmes seuils de luminosité 0,70 et saturation 0,20 aux lettres sombres. Pour le contour comparer au magenta day::modulation effectivement peint, sur l’image originale, tolérance 60 inchangée. Plus de vingt pixels de lettres et aucun pixel d'anneau à un pixel logique ou moins. Même capture ×3 et mêmes trois profondeurs.

A6, avant reprise UI04-RT et UI04-DSP. Première exécution à zéro allocation, zéro différence sur 153 600 échantillons, mais le parcours historique de 300 blocs ne rejoignait plus les 28 visites TENSOR exigées. Règle 4, conserver les deux passages MODULATION dans le parcours A2 existant, AMP et LFO1 où OPTIONS est visible. Les 15 sélections restent exercées dans UI04-NAV et U1. Aucun changement de comparaison, de notes ni de durée.

A6, avant reprise du nouveau relevé des historiques. Le témoin de HOLD calculait le canal auxiliaire avec la formule des suiveurs, ce qui donnait −5 au lieu de 1. Les deux canaux HOLD/SMOOTH sont 0 et 1. Corriger la préparation du numéro de canal, conserver la comparaison exacte à chaque date.

A6, premier CROSS_LEVER 418/420. Ligne 120, AMP SYNC est devenu un Bool à crans, que la comparaison générique traitait comme une liste de taille nulle. Règle 6, parcourir les 15 sélections et vérifier strictement les 13 Bool de MODULATION, crans OFF puis ON, moteur sans option. Couverture clavier et Undo par U1. Ligne 146, retour faux à la fermeture de menu comme en A2, échec conservé au bilan. Aucun changement de cette mesure. Vérification sur copie de l'ouverture et du maintien modal si nécessaire.

### U1 A7 · MATRIX · déclaration avant mesure

Référence A6 5b2abb09. Deux résultats U1 supplémentaires, U1-MX-01 et U1-VIE-06, soit 22 U1 et 340 historiques. WrapperTests et U1Tests, inventaire tests/expected_results.txt et liste explicite de passage-mac.sh. Les limites de la barrière restent inchangées. Éprouver 0 à 64 liaisons, 37 sources, huit familles vers sept, sept courbes, deux modes, 16 et 17 Audio, suiveurs, macros, Via, lissage et TENSOR, refus à 64, comparaisons de quatre secondes et bascule entre OVER TIME et CURVE. Palette, carte et pastilles sur les mêmes identifiants. Contrôler 0, 1, 6, 7, 22, 23, 25, 64, 40 et 64 destinations, priorités de prise et filtrage.

1. R2PTests et les corpus T5 et T5b. Quatorze aides bilingues A7 et deux corrections de ui.mx.table et ui.mx.more selon TEXTES. Reconstituer les octets A6 avant les contrôles historiques.
2. R2M étendu aux six pages, 616 px de colonnes dont 88 pour VIA. Réserver au réseau au moins 240 × 180 px selon C3, à la liste au moins six lignes au nominal. Conserver les 24 cas de MX-LAY-01, les deux fenêtres de MX-NAV et MX-NET et les seuils historiques.
3. MX-SYNC-01, MX-COST-01 et MX-LAY-01 sans dérogation. Même ID, défilement pour rendre la ligne entière visible, mise au repos. Conserver les 20, 64 et 192 mesures, les 60 rafraîchissements et la cible NN-25.
4. Deux sélections MATRIX selon le raccord transversal de la ligne 1 de FICHIERS. 85 sélections SOUND DESIGN, 99 contextes historiques et quatre TENSOR dans les bancs de navigation, de couverture, de télémétrie et d’accessibilité du § I. Conserver une visite MATRIX dans le parcours audio historique de 300 blocs et ses 28 visites TENSOR. Vérifier séparément les lectures M4 sur copies privées.
5. Textes X001–X068 et N60–N69, N73, N75 de l’inventaire et lexique § 8. P1-APPLY doit passer en entier. B204-APPLY au plus 3 absences, 0 non appliquée, 17 textes hors table.
6. R2O, R2P, R2S et DaWorkflow, seuls retraits du § J consignés au registre. S-SAME, dernière ligne, quatre filtres, recherche et SETTINGS. T2-UI, les quatre TENSOR et les 37 choix de la dernière ligne. DAY_WORKFLOW, neuvième liaison et Audio par la carte. MX-NET, 128 identités vérifiées via pastille, ligne et carte ensemble (C4). Tous les choix, clavier et retour par Undo. Maintenir les menus historiques des cellules et de création, 32 éditions, 97 lignes, contrôles des doublons et de l’Inspector.

A7, avant reprise du premier parcours. MX-TAB-01 retrouve les 97 lignes mais la préparation T2-UI cherche CARTES. Appliquer le § J annoncé sur checkTensorTable. MX-EDIT-01, premier glisser de LFO1 déjà au plafond à +20 px. Rétablir la largeur exacte 58 px du dessin u1_matrix2.py (au lieu de 48), au départ +6, et la règle historique de −1 à +1 sur cette largeur. Garder +20 puis +40, profondeur initiale 25 %, suivi strict, saisie et annulations du test. MX-NET-01 trouve les 128 textes mais place encore le libellé complet sur le câble, 42 conflits. Appliquer C4 au véritable rectangle de pastille et à l’identité de ligne et de carte. Replacer les textes MIDI, RANDOM et FOLLOWERS selon les noms courts de la planche. Plage visible arrondie aux lignes complètes, contre une septième ligne de 8 px initialement pour six entières.

MX-COST-01, 60 invalidations contre 120 avant A7. Le rafraîchissement appelait setScene pour la variation brute des sources alors que le dessin ne dépend que des lampes et des couronnes. Rétablir ces indications REACTIVE, dédupliquer leurs positions au pixel et les figer hors note. Continuer d’évaluer le filtre MODULATED. TEL-INV, mêmes trois champs et ajout de la hauteur déjà publiée noteHz pour la condition hors note, deux lectures M4 effectives sur copie dans Displays.inc. Total 109 lectures sur 19 fichiers. S-SAME-01, vingt identifiants mx.0 à mx.19 pour onze réglages, deux vues et sept courbes. R2M, 132 et 74 cas de disposition et 18 séries au repos, 24 boutons dans MATRIX. UI04, 1 157 états historiques et 300 TENSOR, 8 visites Inspector de plus.

A7, avant reprise MX-SYNC et COV-R1. La sélection des 64 lignes est exacte. Après quatre recherches TENSOR, le témoin compact perdait la famille TENSOR car chaque recherche laissait des emplacements vides permanents dans MatrixLayout. Utiliser une copie de la disposition pour le filtrage, garder la disposition de référence complète et le cadrage stable, sans toucher à checkTensorSync. COV-R1, 1 188 visites historiques et 48 TENSOR. Publier les neuf dénominateurs après décompte des deux vues.

A7, contrôle de la capture DAY. Le fond de l’écran recouvrait les deux boutons de 106 × 29 px et l’éditeur Custom en vue CURVE. Peindre le fond derrière ces composants, recouvrement visé 0 px sans déplacement. Dans les familles dépliées, garder une place pour la sélection et la prise commune dans les autres familles. Geler par identifiant le glissement interrompu. Valider visuellement les écrans et éprouver par les chemins de la page les bornes, le clavier et l’annulation des choix.

A7, préparation des deux témoins U1 neufs, avant reprise. La copie de diagnostic relève 3 liaisons dans le contexte contre 17 chargées après deux appels et aucune transaction à annuler au retour sur Linear. Le contexte de MainEditor est mis à jour tous les trois appels. Faire un cycle complet après chargement et annulation avant la prochaine action et contrôler l’égalité du contexte avec la matrice. Conserver les attentes et le produit.

A7, préparation du signal U1-VIE-06, règle 4, avant mesure. L’essai initial sur Velocity ne provoque aucune variation du réglage WT X. Sur copie, les deux moteurs privés jouent la note 57 aux blocs 0 et 374, Velocity = 0, Expression = 1 et Macro 1 = 0,75. La destination va de 0,474006 à 0,65 des deux côtés. L’initialisation historique laisse Expression à 1. Choisir Expression pour apporter une modulation non nulle au test de borne, avec exactement les mêmes exigences sur les courbes, le retrait, le lissage et les 17 routes Audio. Conserver Velocity dans le contrôle des 37 sources et des gestes et signaler cette observation indépendante. Aucune intervention sur les sources du moteur.

A7, préparation de la destination bornée de U1-VIE-06. Avec Expression, WT X donne 0,65 et 1,3625. Engine::finalize réserve aux deux axes X et Y une plage de −8 à +8 avant la lecture de table. Employer WT Level, linéaire et Audio, réellement borné à 1 à cet endroit. Même signal, mêmes nombres, même contrôle de borne et de retrait. Aucun ajustement du moteur ou de la tolérance.

A7, complément de couverture avant mesure de la V3 dense. Ouvrir la famille FM et parcourir ses 52 prises à la molette avec la première puis la dernière sélectionnée, sans en perdre aucune. Vérifier également 64 câbles sur 40 destinations avec prise commune côté destination, sélection conservée ou première ligne, état inchangé. Examiner le calage à la dernière position de défilement quand la sélection est en tête.

A7, recalage du libellé de la sélection dans la famille dépliée, règle 2. Avec la première liaison FM choisie, sa ligne restait sur la dernière case et masquait la 52e destination quand on descendait. 51/52 vues. Placer ce rappel dans la première case quand la sélection est au-dessus, dans la dernière quand elle est en dessous. Mêmes emplacements, prises, défilement, filtres, gestes et sélection. Exiger les 52 dans chaque sens avant le passage.

A7, RI-TIP-01, avant reprise du décompte prévu aux §§ I et J dans R2ITests.cpp, testTooltips. 560 textes, aucune sortie de bulle, 618 visites constatées mais l’attente était restée à 6 × 102. Exiger les 6 × 103 contextes du plan, garder les 24 TENSOR et chaque contrôle de rendu.

A7, RP-GEST-01, préparation seule selon la règle 4. Sur la piste de 58 px, un premier déplacement de +30 px depuis +30 % atteint +100 %. Il ne reste aucune course pour le second +30 px avec Maj. Partir de −30 % pour ce contrôle uniquement, soit +73,45 % au premier déplacement. Garder les deux +30 px, la comparaison stricte, la saisie et les flèches. Aucun changement de geste ni du dosage de création à +25 %. Premier relevé deux écarts dont la poignée historique absente en A6.

### U1 C1 · 19 décembre 2026 · point 1, avant mesure

Référence A7, 19 critères historiques en échec. U1Tests.h, tests/expected_results.txt et tools/passage-mac/passage-mac.sh, ajout de U1-DRAG-01 aux 22 U1 et maintien des 340 historiques. Reproduire sur la version A7 les trois glissements AMOUNT avec relecture à 10 Hz. Exiger une course de 250 px à pas strictement croissants entre −100 et +100 %, les valeurs de la ligne, de la carte et du réseau ensemble, Maj, retour à zéro, Entrée et une seule annulation. SMOOTH et VIA AMT, rotation sur toutes les valeurs existantes, clic, clavier, Undo, maintien des valeurs hors liste et inactivité sans VIA. Parcourir les autres pages avec leurs modules actifs et toutes les variantes, une seule prise par commande continue, contrôle de chaque pas, des extrémités et d’une annulation, relevé par identifiant.

Règle 6, MX-EDIT-01 (R2OTests.cpp) et RP-GEST-01 (R2PTests.cpp), le double-clic remet AMOUNT à zéro et Entrée reste la voie de saisie. Vérifier les deux, sans retirer le contrôle du champ, du dosage, du geste hôte ou de l’annulation. Adapter l’indication de geste correspondante et les empreintes des corpus d’aide en vérifiant les octets antérieurs. Aucun changement de source/, plugin/, known_failures ou des seuils.

### U1 C1 · reprise du point 1 après 8faa5473, avant mesure

Décision du 19 décembre 2026 à 21 h 03, « Laisser tel quel (Recommandé) ». U1-DRAG-01 dans tests/wrapper/U1Tests.h, hors MATRIX seulement. Retirer le contrôle supplémentaire à 0,00001 introduit hors consigne et l’ancienne croissance stricte des 220 pas. Mesurer chaque pixel du geste, y compris les répétitions. Position réellement relue sur le paramètre JUCE (getValue) jamais décroissante, hausse maximale 2/220 par pixel. Valeur en unité du paramètre jamais décroissante. Départ au minimum, fin au maximum, même état après une seule annulation. Recenser tous les écarts de la série avant le verdict pour fournir le bilan des cinq pages. Pas de modification des échelles, des paramètres, du plugin, de la course ou des trois contrôles stricts MATRIX de 250 pas. Vérifier également le réglage par Entrée et les flèches, les menus et l’annulation de MATRIX, conformément à la déclaration initiale.

### U1 C1 · affichage pendant le geste, avant mesure sur 63ec6d63

Décision du 19 décembre 2026 à 21 h 12 « L'aiguille suit la souris (Recommandé) ». U1-DRAG-01 dans tests/wrapper/U1Tests.h garde les 527 parcours de 220 px, la progression non décroissante et les extrémités de la position de l’hôte et de la valeur, et l’annulation exacte en une seule fois. La limite 2/220 par pixel s’applique désormais à l’aiguille pendant la prise et sa progression doit être strictement positive à chaque pixel. Au relâchement, comparer au même emplacement que la conversion du réglage enregistré. Consigner séparément les rattrapages de l’hôte et les pixels initiaux immobiles. Aucun changement de conversion ni des critères MATRIX.

C1 point 2, règle 1. R2P-LIGNES.csv et HelpLines.inc, une ligne bilingue fm.hear reprenant les deux phrases du propriétaire. Composer cette ligne uniquement sur l’état sans effet de l’opérateur dans les deux sens de CROSS et les cartes FM. U1Tests.h, vérifier les deux langues sur les quatre écrans, sans changer l’affichage ou la table des anciennes fiches.

### U1 C1 · FM WAVE, avant mesure

Le 19 décembre 2026 à 18 h 13, « FM WAVE seulement (Recommandé) ». Suppression de la seule vue 3D de FM, du bouton, du tracé et de la fiche ui.u1.fm.prism. U1Tests.h (U1-HIT, KEY, HELP, UNDO), R2MTests.cpp (RM-TAB-01), trois pages de FM avec WAVE et HARMONICS en deux moitiés, toutes les prises, flèches, aides, focus et sorties. Totaux FM 32 rangées, 216 clics, 432 points, 72 focus. R2PTests.cpp, tests/t5/Editor.cpp et tests/t5b/Editor.cpp, retirer cette seule fiche des décomptes actuels, figer les deux fichiers et reconstituer les octets antérieurs pour les contrôles historiques. WAVETABLE intacte. U1-VIE-03, contrôler la rémanence de 60 ms pendant le jeu à 200 BPM en trente-deuxièmes, les deux vues, l’atténuation, l’immobilité finale, la première note et la disponibilité. RM-COST-01 inchangé.

C1 point 3, règle 4, U1Tests.h. La première lecture à 33,33 ms tombe après le relâchement à 28,875 ms. Conserver cette lecture en contrôle séparé (hauteur nulle, enveloppe AMP encore présente, invitation effacée, sans inventer une hauteur), puis mesurer 30 rafraîchissements sur 30 par vue dès la première hauteur lue, au même tempo, même division et même durée. Contrôler le retour à l’immobilité et la reprise au clavier. Lecture d’enveloppe déjà inventoriée dans FlowReader, partagée avec FM.

C1 point 4. tests/wrapper/U1Tests.h, ajouter à U1-AUTO-01, U1-HIT-01 et U1-UNDO-01 les quatre opérateurs avec de vraies liaisons MATRIX vers PAN et LVL, lecture effective, prise sur l’image affichée, réglage des bases pendant la prise, reprise de la modulation au relâchement, une annulation. Garder les 16 gestes antérieurs et le contrôle de repos. Dans ui/FlowReader.cpp, partager la lecture existante de modulated et effective entre la chaîne et PLAY & MIX. Aucune nouvelle source de télémétrie, aucun critère TEL-INV modifié.

C1, après le refus 04527125-1. T5B-HELP-01, tests/t5b/Editor.cpp ligne 1559. Les empreintes actuelles et historiques passent. La boucle des 136 fiches historiques cherche encore ui.u1.fm.prism en production. Achever le retrait du 19 décembre à 18 h 13 déjà déclaré. Vérifier son absence et les quatre champs des 135 autres fiches dans la table courante. Garder les 136 lignes reconstituées et toutes les empreintes, y compris les témoins WAVETABLE. Aucun changement de produit.

### U1 C2 · PROCESS V5 avant mesure

Décision du 19 décembre 2026 à 19 h 59 « Oui, V5 validée (Recommandé) ». Référence U1-PROCESS-V5.png, remplissage maximal sans défilement à 1 440 × 900. Pas de changement du moteur, de la mesure P3 des quatre frontières, de l’ordre réel, des actions ou d’ARM.

- Retraits des vues de sortie, SELECTED MODULE et MORE. U1Tests.h, processNavigation garde quatre onglets, 48 clics, 96 flèches et les 24 retours FULL CHAIN. Les 54 réglages de MORE restent accessibles dans les rangées correspondantes. Vérifier 425 commandes, 296 positions, les 69 états aux 24 configurations, les modules repliés et le maximum 4,6,3 ensemble. processReadings garde les 12 288 points, les six ordres et le seuil d’un pixel. RM-TAB-01 dans R2MTests.cpp exige l’absence de la rangée de vues de sortie et les dix autres rangées intactes. SD-RESIZE dans GestureTests.cpp, au lieu de la rangée disparue, comparer la position de POS à CUTOFF, côte à côte puis en pile, en conservant le geste, les deux redimensionnements et une annulation. TEL-INV dans B206Tests.cpp retire uniquement Process.inc/noteHz, lecture propre au spectre disparu. 108 couples exacts et aucun orphelin.
- Règles 5 et 6. Inventaire U1-LABEL-ADDITIONS.csv et Labels.inc, ligne par ligne dans PROCESS. TYPE passe en liste de noms sans codes. MODEL de Modal et FB MODE de Glitch Buffer en liste. Libellés de la V5. LBL-TABLE dans R2B2Tests.cpp exige la nouvelle empreinte et la restitution de celle d’A5 pour ses 402 entrées. B204-APPLY doit toujours couvrir les 402 correspondances. Menus, toutes les positions, clavier, annulation et ordre des noms vérifiés dans U1Tests.h.
- Aides de PROCESS. Retirer les fiches selected, more, harmonics, layers et les seules phrases qui renvoient au panneau disparu ou à l’ancien emplacement des actions. Réemployer wave sur les petits écrans et conserver les bulles des deux actions. R2PTests.cpp, tests/t5/Editor.cpp et tests/t5b/Editor.cpp, vérifier les dix fiches restantes et rétablir les octets historiques pour les contrôles des versions antérieures. Aucun changement de la 3D de WAVETABLE ni des autres pages.

C2, complément de la règle 5, avant mesure. tools/gen_ui_labels.py épouse la même empreinte V5 que LBL-TABLE pour les 402 lignes de PROCESS. Les références et les emplacements du catalogue A5 ne bougent pas. Rétablir l’empreinte A5 dans LBL-TABLE en inversant les seules correspondances de noms et de listes. La vérification du générateur s’effectue en lecture seule.

C2, règle 2. Capture initiale de GLOBAL CHAIN à 1 440 × 900. ARM du filtre passe à la ligne suivante, du pixel 379 au bord 463 au lieu de rester avant 385. Débordement de 78 px. Répartir uniquement la largeur nécessaire entre les colonnes du filtre, sans changer le diamètre utile. U1Tests.h, ajouter un contrôle simultané des trois modules 4/6/3 et des trois modules repliés à toutes les tailles, contrôle des bords et des prises, avec mesure du recul d’ARM à 1 440 × 900.

C2, règle 5, tests/wrapper/B204Tests.cpp. Le premier relevé P1-APPLY a manqué 3 PLAYBACK et B204-APPLY a donné 6 absences, 21 non appliquées et 41 hors table. Les 402 variantes A5 passent. Les 27 correspondances des occurrences antérieures de PROCESS sont inscrites dans U1-C2-INVENTAIRE.csv. Exiger les anciens libellés dans le catalogue et les nouveaux libellés seuls pour les mêmes identifiants peints dans PROCESS. SPEED devient PLAYBACK, FB devient FEEDBACK, POS devient POSITION pour Glitch Buffer, TRANS. devient TRANSIENT pour Transient Destroyer et MODAL devient MODEL pour Modal. Les autres occurrences gardent leur comparaison. P1-APPLY reste à 424 occurrences sans absence et B204-APPLY doit revenir à 3 absences, 0 non appliquée, 17 hors table.

C2, premier parcours complet de préparation, avant adaptation et nouveau relevé. Conserver les échecs RG-FLOW, RK-FLT-01, UI04-COV, AX-01 et COV-R1.

- Règle 5 selon U1-LABEL-ADDITIONS.csv, dst.fm2.type option 5 et les cinq options des trois flt.*.type. Dans R2GTests.cpp, RG-FLOW exige « Feedback Waveshaper » au lieu de N2 au rafraîchissement suivant, aux trois tailles. Dans R2KTests.cpp, RK-FLT-01 exige en PROCESS exactement OFF, Multimode, Comb, Nonlinear et Modal, les noms de PERFORMANCE inchangés et les 30 cas CUTOFF et RES.
- Règle 6, menus TYPE à réglages réunis. Dans Ui04Tests.cpp et B205Tests.cpp, UI04-COV et AX-01 atteignent les 782 identifiants et les 47 accès hôte, mais ont trouvé 1 655 états au lieu des 1 457 de A7. Le calcul du relevé A5 ci-dessus donne désormais, à chaque sélection, 1 départ + 20 types alternatifs + 32 sous-choix du filtre + 2 × 16 sous-choix des destructions = 85. Ajouter un réglage LIMITER pour GLOBAL. Exiger dans chaque contrôle six fois 85, trois fois 86 et une fois 1 pour FULL CHAIN. PROCESS passe de 571 à 769, tout le reste reste identique, 1 355 + 300 états. Garder les contrôles clavier et annulation de toutes les positions dans U1Tests.h.
- Retrait V5 de la rangée de vues de sortie, déjà déclaré pour RM-TAB-01. Dans REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv, la seule famille Onglets perd 9 × 12 présences de cette rangée. Relevé initial COV-R1 à 4 172 au lieu de 4 280, huit autres familles conformes. Exiger exactement 4 172 sur les mêmes 1 188 visites. CoverageTests.cpp intact.

## Sûreté de sortie S1 · 19 décembre 2026 · avant tout relevé

Plan c269e514, rebasé à 70c42298 sans modification. À 23 h 41, le propriétaire a choisi « −0,10 dB (Recommandé) », « Protéger et signaler (Recommandé) » et « Oui, S1 puis S2 enchaînés (Recommandé) ». Référence produit 63bdc55e. Vérifier d’abord les rendus historiques hors produit neuf. Si un témoin obligatoire impose l’identité d’un mot que la loi modifie, conserver les deux valeurs et arrêter sans modifier le témoin. Relever son, scène, fréquence, canal, nombre de différences, premier écart et crêtes avant et après. Les calculs anticipés sont distingués des rendus effectifs.

Adaptations prévues dans tests/t5b/Editor.cpp seulement pour S1. T5B-REG-01 dans registry conserve le défaut déclaré 0 du LIMITER et les métadonnées des 782 paramètres, attend uniquement le paramètre courant out.limiter à 1 à la création. T5B-R2-01 dans campaign, appelé depuis randomProtection, compare l’Init restaurée intégralement, avec pour seul changement out.limiter à 1. Aucun changement de preset sauvegardé, de témoin audio ou de seuil.

Bancs autonomes de tests/surete/ avant chaque passage Mac, selon les § 4 à 6 de SURETE-PLAN.md. SUR-PERIM, SUR-INIT, SUR-ETAT, SUR-SON (7 × 4 × 3), SUR-GARDE, SUR-CHAINE, SUR-RT et SUR-CPU dès S1. SUR-RED et SUR-UI à S2. G-01 à G-19 et barrière inchangés. Borne −0,01 dBFS, sortie inchangée bit à bit jusqu’à −0,10 dBFS, aucune nouvelle latence et aucun nouvel échec admis.

### S1 · complément avant reprise et avant mesure

Journal 41f91a6c, décision du 19 décembre 2026 vers 23 h 53. « Ring Destroyer monte à +6,6 dB, et 6 anciens tests exigent un son de sortie identique. On adapte ces tests (son avant le garde-fou toujours identique au bit près, son après vérifié valeur par valeur contre la courbe) ? » — Réponse : « Oui, Claude valide cette nuit (Recommandé) ».

Sur cette délégation, Claude a validé vers 23 h 58 le complément fa20ab16 du plan c269e514, désormais 00575cdd. Il lève l’arrêt de la comparaison pour T2-R1-01, T3-R1-01, T5-R1-01, T5B-DEFAULT-01, T5B-ON-01, T5B-OFF-01 uniquement. Conserver les fichiers d’origine, les sept entrées, les identifiants, les latences et les traces. Aucun changement de lanceur, d’inventaire officiel ni de barrière.

Fichiers des bancs concernés par cette adaptation
- tests/tensor-integration/drivers.cmake
- tests/tensor-integration/render.cpp
- tests/t5b/Render.cpp
- tests/surete/ObservationSortie.h
- tests/tensor-integration/compare.py
- tests/t5b/run.py

Exiger les 927 comparaisons du tableau du § 1. Copie privée du processeur réservée aux deux pilotes observés, une inclusion et une prise stéréo après le moteur avant protection. Vérifier la restitution octet pour octet et les deux SHA-256. Aucune possibilité de désactiver la protection. Les mots avant protection doivent égaler le témoin. Les deux sorties protégées doivent être identiques entre elles et égales au calcul indépendant à partir du témoin, mot pour mot. Identité jusqu’au seuil inclus. Au-dessus, appliquer en double la loi du § 4, seuil −0,10 dBFS, borne −0,01 dBFS, arrondi final 32 bits. Aucun écart toléré. Garder les inversions à l’octet 4 et ajouter les refus ciblés du § 4, inventaires, latences, traces et blocs compris. Consigner séparément les crêtes de chaque scène, canal, mode et fréquence, le premier mot, le nombre de franchissements et de mots modifiés. Les nombres du diagnostic restent des projections jusqu’aux rendus.

### S1 · 20 décembre 2026 · T3-R2-01 avant reprise des mesures

Décision du propriétaire dans le [journal](DA-CYBERNETIC-DAY/DECISIONS.md) `25ca0cec` — « Oui, adapter et enchaîner (Recommandé) ». Premier FAIL du parcours préparatoire conservé. Dans `tests/wrapper/TensorProjectTests.cpp`, seule la comparaison d’Init de `historyAndPresets` change. Comparer les encodages de preset complets avec le même auteur « Init ». L’attendu reprend `defaultState()` avec le seul `ParamId::OutLimiter` à 1. Toutes les autres assertions, les tirages, les mémoires et les restaurations restent identiques. Aucun retrait d’identifiant.

### S1 · 20 décembre 2026 · T5-BIND-01 avant mesure

[Journal e53b7c1a](DA-CYBERNETIC-DAY/DECISIONS.md), réponse « Oui, adapter (Recommandé) ». Premier FAIL conservé. Seule préparation de legacyControls() dans tests/t5/Main.cpp. Vérifier OFF déclaré des deux côtés et la valeur courante neuve OFF en référence, ON en S1. Positionner le seul out.limiter du candidat sur OFF. Comparaison intégrale des 735 paramètres, 5 944 dessins et 79 787 040 pixels, tolérance nulle. Aucune autre adaptation couverte par cette ligne. La réponse « Oui, même règle (Recommandé) » impose une déclaration distincte par nouveau cas causé exclusivement par la valeur de création.

### S1 · 20 décembre 2026 vers 7 h 22 · SUR-INIT avant diagnostic et mesure

Décision du propriétaire « Oui, corriger et enchaîner (Recommandé) ». Premier échec conservé. Dans tests/surete/Etat.cpp uniquement, isoler d’abord le réglage de LIMITER et le témoin de modification sur la référence 63bdc55e. Création et Init d’usine propres. Après Ring Destroyer puis loadDefaultPreset() direct, exiger la base de comparaison conservée, le nom conservé, l’identité de fichier effacée et l’état modifié. Vérifier ce comportement des deux côtés avec OFF en référence et ON sur S1. Comparaison des encodages complets à réglage égal. Arrêt si le diagnostic est infirmé.

### S1 · 20 décembre 2026 vers 8 h 10 · diagnostic VST3 avant mesure

« Diagnostic, piste lecture d'abord (Recommandé) ». Dans le seul banc tests/surete/Etat.cpp, conserver le premier échec du VST3 historique à chaud. Relever avant assertion la crête et sa trame, les réglages, la latence et le transport. Sur 63bdc55e, comparer d’abord sans transport puis avec la lecture de B à 120 BPM. Même Ring Destroyer, LIMITER OFF, CEILING automatisé à −6 dB, note 60 de vélocité 100 à la trame 17, 15 360 trames à 48 kHz. Ensuite seulement si nécessaire, isoler la préparation puis les tailles des blocs. Si la cause est établie, maintenir le parcours à chaud (automation, isolation, réouverture) et vérifier séparément la surcharge dans les mêmes conditions des deux côtés. Exiger une crête > 1 en référence et l’identité mot à mot avec la courbe indépendante sur S1, borne exacte comprise. Sinon arrêt et rapport.

### S1 · 20 décembre 2026 vers 9 h 08 · correction déclarée avant reconstruction

Décision « Oui, corriger et enchaîner (Recommandé) » du propriétaire, journal 1d2cb479. Rétablir 64 à la seule ligne 272 de tests/surete/Etat.cpp dans la variante autonome. Produits 63bdc55e et 9ddc1955 exportés séparément, même banc corrigé pour chaque produit. Reconstruire sans réemploi, contrôler dates et SHA-256, refaire les preuves autonomes et hébergées. Aucun retrait de critère ni remplacement du passage 9ddc1955-1.

## Sûreté S2 · 20 décembre 2026 avant mesure

Feu vert du propriétaire « Oui, S1 puis S2 enchaînés (Recommandé) », plan SURETE-PLAN.md §§ 3 à 6. Après S1 9ddc1955 conforme, TEL-INV ajoute exclusivement le champ atomique limiterMinGain et le couple Process.inc / limiterMinGain de classe A. Exiger 57 champs, 109 lectures dans 19 fichiers, 110 lignes avec en-tête, ancienne table intégrale et anciennes empreintes conservées, zéro orphelin et vérification de la nouvelle ligne. Aucun retrait. Exiger SUR-RED, SUR-UI, tous les contrôles S1, les limites CPU inchangées et identité audio binaire S2 contre S1 même sur les crêtes protégées.

## Formant F1 et F2 · 20 décembre 2026 · déclaration avant mesure

« Oui, cette règle, Claude valide (Recommandé) » et « Oui, tout enchaîner (Recommandé) » à 18 h 37.
« Oui, avec preuves (Recommandé) » à 19 h 42. Claude valide par délégation à 19 h 57
([journal](DA-CYBERNETIC-DAY/DECISIONS.md), 44cd5265).
Le [plan § 6](REFONTE-UI/FORMANT-PLAN.md) fixe les critères FO-SON, FO-HZ, FO-GLISSE, FO-STABLE,
FO-REG, FO-ÉTAT, FO-MATRIX, FO-RT, FO-CPU, FO-UI et FO-MAC. Les lignes, effectifs et exigences
de [l’inventaire validé](REFONTE-UI/FORMANT-INVENTAIRE.md) (b10a985c, rebasé à l’identique en 55ce9fc3)
font partie de cette déclaration. Aucun retrait. Témoins originaux, empreintes, perturbations, seuils,
listes de résultats, lanceur et barrière intacts. Comparer les 705 contrôles à 447d450e-1 sans aggravation,
en particulier le détail de B204-APPLY et RP-TXT-01. Aucun échec des ajouts admis.

F1 ajoute seulement la banque isolée et ses preuves. Aucun changement de contrôle historique en F1.
Dans tests/formant, drivers.cmake et run.py séparent les exports et contrôlent les références privées.
Bandes.cpp éprouve les centres, les largeurs, la somme, les déplacements, les rampes et la stabilité.
Figement préalable des états, sons, traces et données hôte du § 16 avec les pilotes historiques intacts
et les nouveaux pilotes privés Registre.cpp et Rendus.cpp. En F2, compléter ces preuves et ajouter
TempsReel.cpp pour les interceptions et coûts, Interface.cpp pour les gestes et l’affichage.
Conserver les témoins Reason du § 16 avant installation et appliquer les trois preuves du § 7 de l’inventaire.

### F2 uniquement · changements prévus, chemins relatifs à tests/ sauf mention contraire

Le candidat réel contient S (735), T (47) et N (6), soit 788. Conserver intégralement les jeux historiques
et tester séparément chaque ajout. TYPE WT/FM/GLOBAL non automatisables conservent 0 à 4, leurs noms et
défauts, puis reçoivent le choix 5. Comparer les anciens numéros après restauration et leurs conversions.

| Fichiers | Objet exact, en complément des lignes de l’inventaire |
|---|---|
| tools/gen_params.py à la racine, core/expected_param_ids.txt, host/expected_vst3_param_ids.txt | Générer les six définitions et trois extensions TYPE après les préfixes inchangés. Ajouter six lignes à chacune des deux listes sans réécrire les anciennes. |
| core/test_state.cpp, core/test_g4_features.cpp, core/test_engine.cpp | Préserver les tirages, bornes TYPE, refus, versions et populations historiques. Ajouter à part les campagnes v11 et les domaines étendus. |
| core/test_tensor_project.cpp, core/test_g43_d2.cpp, core/test_g43_z.cpp, core/test_r2t.cpp | Distinguer les bornes T du total. Garder les 47 paramètres de projet, refus v9/v10 et les indices. Contrôler les six paramètres son supplémentaires et v11. |
| core/test_g41_audit.cpp | Six effets audibles indépendants de plus, neuf exceptions conservées. |
| tensor-integration/reference.cpp, t5b/Render.cpp | Bornes du candidat uniquement, conservation des migrations et tirages, signaux et latences historiques. |
| host/HostTests.cpp, wrapper/WrapperTests.cpp | Associations, gestes, allocations, deux allers-retours, contrôle séparé des six automatismes et trois TYPE. |
| t5b/Editor.cpp | Préfixes et fins de fichiers, hébergement, règles de version, refus, écoute, gestes, nouvelles lignes d’aide bilingue. |
| wrapper/TensorProjectTests.cpp, t5/History.cpp | Isoler T et les deux plages son, notifications, restauration et annulations complètes. |
| t5/Controls.cpp, t5/Editor.cpp | Conserver les effectifs T et étendre les vérifications globales à N. t5/Main.cpp conserve ses comparaisons de pixels. |
| wrapper/Ui04Tests.cpp, wrapper/B205Tests.cpp, wrapper/CoverageTests.cpp | Navigation, accessibilité, liaison et exploration des 54 états supplémentaires, collecte T bornée. |
| wrapper/R2KTests.cpp, wrapper/U1Tests.h | Sixième choix, disponibilités, noms, géométrie, parcours et annulation de six cadrans de plus. |
| wrapper/R2B2Tests.cpp, wrapper/B204Tests.cpp | Douze occurrences de plus dont six options, empreintes et groupes historiques intacts, application effective de chaque ajout. |
| wrapper/R2PTests.cpp | Six aides supplémentaires et 24 compositions, intégralité du CSV historique exigée. |

Les fichiers en lecture seule de l’inventaire restent intacts, notamment u1-moteur1/Render.cpp,
surete/Etat.cpp et trajets/Rendus.cpp. Toute extension impose arrêt et question.

### Formant F2 · complément HR-01 déclaré avant mesure le 20 décembre 2026

Claude, par délégation du propriétaire, a validé cette extension de l’inventaire à 20 h 40
([journal](DA-CYBERNETIC-DAY/DECISIONS.md), 299d2ce8). Dans tests/core/test_g41.cpp, lignes 114 à 137,
conserver les 50 configurations de HR-01 avec la graine 0x4801, 529 flottants tirés par son parmi
les 782 premières fiches, six ajouts aux défauts. Sur le même registre réel de 788 fiches, contrôler
à part 50 configurations incluant les six ajouts. Dans chaque série, mêmes notes, 24 000 trames par son,
mêmes gains plafonnés à 0 dB, zéro engagement ELP et crête strictement inférieure à 16. Aucun retrait.

Prévisions SHA-256 F2 établies à partir des préfixes et ajouts du § 1 avant génération.
Dans l’ordre ParamTable.inc, liste cœur et liste VST3, exiger les effectifs 798, 792 et 793 et les empreintes
`9c0b0cee4c54f29ac3adb243e2c26cf17a9d247cfc04a6a9054b5c7c2d47b3c7`,
`5e7e39d8933439040c75367640f1f4fd7a9c6546ebd02d58cbfad307e31a3f33`,
`4dfa31b3617165c99909202b1c4832b22a31f114c182c59f010fd5dfd71dda14`.

### Formant F2 · PERFORMANCE, extension déclarée avant mesure

Le 20 décembre 2026 à 21 h 28, le propriétaire a répondu « Oui, VOWEL et SHIFT (Recommandé) »
([journal](DA-CYBERNETIC-DAY/DECISIONS.md), 346c467c). Uniquement pour le filtre 5 des trois chaînes,
lier les deux cases contextuelles existantes de ui/PerformanceV2.cpp aux identifiants VOWEL et SHIFT
du registre étendu, sans déplacer de commande ni modifier les blocs FltOff. Dans tests/formant/Interface.cpp,
exiger pour WT, FM et GLOBAL les associations et légendes exactes, la conservation des deux emplacements,
CUTOFF inactif et RES actif, le réglage puis son annulation en un geste, MODE inchangé et le retour aux
associations et valeurs des types 0 à 4. Aucun changement de contrôle historique pour cette extension.

### Formant F2 · RT-CTX-01, déclaration avant mesure

Le 20 décembre 2026 à 22 h 08, Claude par délégation du propriétaire a validé
l’ajout de wantFilter et testCtxT de tests/wrapper/R2TTests.cpp
([journal](DA-CYBERNETIC-DAY/DECISIONS.md), c2d749b5). Conserver distinctement les 42 cas et
111 cases historiques, ajouter 3 cas et 6 cases Formant, exiger 45 cas et 117 cases au total.
Contrôler la paire exacte VOWEL puis SHIFT de chaque chaîne, sans intrus ni doublon.
Même contrôle des légendes, disponibilités, gestes et valeurs, mêmes tolérances, zéro écart.
Aucun autre changement dans ce fichier, aucun retrait ni remplacement de témoin.

### Formant F2 · annulation et parcours, déclaration avant mesure

Le 20 décembre 2026 à 23 h 13 ([journal](DA-CYBERNETIC-DAY/DECISIONS.md), b18598aa),
Claude a précisé par délégation le critère MODE du banc Interface. Zéro écriture au changement
de type et pendant le geste. Pour chacune des 30 annulations, au plus une notification par chaîne,
de valeur identique, zéro geste MODE et restauration intégrale. Mécanisme du § 16 inchangé.
UI04-COV et AX-01 doivent chacun conserver les 1 709 états prévus et vérifier séparément
les 3 choix Formant dans PERFORMANCE (un par chaîne), soit 1 712 états. Arrêt en cas d’écart.

### Formant F2 · U1-ETAT-01, déclaration avant mesure

Claude a validé par délégation l’adaptation de la seule fonction `canonical` de
`tests/wrapper/U1Tests.h` ([journal](DA-CYBERNETIC-DAY/DECISIONS.md), af105eb9).
Sur les 23 états et les deux portées, exiger les diagnostics exacts du double en-tête
et de la version future 12, avec état intact après chaque refus. Pour les 46 encodages
réels, reconstituer uniquement le diagnostic du § 16 dans la comparaison historique.
Empreinte exigée inchangée `cd529670abf193caa099dad805e1db21f5121ba3a4b5fd624c8649411f3ee556`.
Toute autre différence impose l’arrêt. Relever SETUP et TOOLS face au § 16 sur le passage
officiel, seuil de 2 ms inchangé. Revérifier les deux diagnostics anglais de StateCodec.cpp.

### Formant F2 · déclaration T5 avant mesure du 21 décembre

Accord de Claude à 0 h 39 (cfabe53b) et règle du propriétaire à 0 h 52
(9e7ac56d, « Oui, règle permanente (Recommandé) », [journal](DA-CYBERNETIC-DAY/DECISIONS.md)).

- T5-BIND-01, `tests/t5/Main.cpp`, `legacyControls`. Sur les 5 944 dessins et
  79 787 040 pixels historiques, 5 932 comparaisons directes inchangées. Pour les
  trois TYPE à quatre zooms, comparer toute l’image à cinq choix au flux d’origine,
  toute l’image à six choix à la commande réelle. Seul le compteur varie. Zéro masque,
  zéro tolérance, fin stricte du flux, mêmes 735 paramètres et 16 légendes.
- T5-HELP-01, `tests/t5/Editor.cpp`, `Checks::corpus`. Conserver les 1 297 fiches
  et 188 variantes TENSOR. Vérifier séparément les six clés, leur ordre, la famille
  et les textes FR/EN validés. Total exact de 1 303 et fin du tableau.

Le 21 décembre, banc privé Formant `run.py`, fonction `legacy`. Le premier calcul
des positions TYPE arrondissait 0,5 vers le haut alors que JUCE arrondit à l’entier
pair sur le Mac. Exiger exactement le numéro de chaque cran. Le deuxième essai
comparait aussi le relevé VST3 `host.txt` comme un rendu audio. Appliquer le décompte
de l’inventaire au relevé de ce banc neuf. Vérifier 782 lignes dont trois TYPE à
5 puis 6 choix, six ajouts exacts, 2 081 lignes techniques identiques au décalage
d’indice de six près, soit 2 863 puis 2 869. Rendus et états inchangés octet par octet.

### FO-CPU · 21 décembre, critères avant profil et reprise

Accord du [journal](DA-CYBERNETIC-DAY/DECISIONS.md) 114c5797 à 1 h 23. Le premier
bilan de 132 PASS et 12 FAIL valides reste au rapport. Profil sur copie, optimisation
dans `source/dsp/Formant.h` uniquement. Mémoriser les rapports constants et réutiliser
les facteurs identiques. Même calcul par échantillon, même ordre, identité binaire
avec F2 avant optimisation. Comparer les positions et les sorties lors des essais
de la banque et les échantillons des scénarios CPU des deux versions. Ne lancer la
nouvelle campagne de 144 cas qu’après contrôle d’identité. Protocole, seuils et
témoin ralenti inchangés. Aucun changement de dessin du filtre ni approximation.

### FO-CPU · 21 décembre 2026, reprise F2 après décision de 7 h 41

[Journal 0d9a4751](DA-CYBERNETIC-DAY/DECISIONS.md), propriétaire
« Accepter ce cas extrême (Recommandé) ». Garder les 144 premiers résultats valides
de la seconde campagne et leurs plafonds. Dans tests/formant/run.py, distinguer
l’acceptation du lot du verdict de chaque mesure. Seuls les huit FAIL valides
`96000-{64,512}-{0,1}-V-3{L,D}M` sont recevables, sans les requalifier, et seulement
si chaque hausse médiane reste ≤ 0,849216 point et chaque hausse p95 ≤ 1,093650 point.
Arrêt pour tout autre refus ou dépassement. Vérifier la garde sur le relevé original
et par contre-exemples sur copie. Pas de nouvelle tentative sur résultat valide.
Aucune modification de known_failures, du passage officiel, du produit ou des témoins.
Suite privée selon le § 6 du plan, mêmes critères dans Bandes.cpp, Registre.cpp,
Interface.cpp et montage privé drivers.cmake. Identité de l’audio historique exigée.

FO-ÉTAT, précision avant reprise du banc neuf Registre.cpp. Après les 18 Undo,
les encodages ont été intégralement rétablis. Le banc supposait à tort un retour
automatique à l’état propre. Au § 16, PluginProcessor.cpp, record et editPaths
marquent la transaction, applyHistory conserve ce drapeau. Exiger aussi ce comportement
pour une transaction historique puis pour les six ajouts. Propre à la création et au
chargement du preset, modifié après transaction et annulation, chaque état rétabli
à l’octet près. Aucune modification du produit ni d’un contrôle historique.

### Formant · compensation, déclaration avant mesure du 21 décembre 2026

Décision « Oui, compenser (Recommandé) » (397a63a4), validation de Claude par délégation
à 10 h 35 (425871b7). [Règle et grille](REFONTE-UI/FORMANT-COMPENSATION.md) de 6310dd15.
Avant toute mesure, figer le produit de 20be8e1f, arbre source 21b12fa3500c5198296a26a5c538a0eee950fd4f,
identique à 625f6c5d et 999f8cfd. Références § 16 et témoins conservés.

- Produit limité à source/dsp/Formant.h et source/dsp/Filters.cpp. Dans tests/formant/run.py,
  calcul hors ligne des 5 475 entrées et exécution privée. Dans tests/formant/Bandes.cpp,
  FO-HZ garde les bandes brutes à 0 ±0,1 dB, contributions compensées à G ±0,1 dB et somme
  multipliée par le seul gain indépendant déclaré. Mêmes bornes sur réponse, glissement et stabilité.
  Comparer chaque paire filtre coupé / candidat, conserver aussi F2 et Multimode. Trois secondes,
  RMS stéréo sur les deux dernières, crêtes sur les trois. Dent de scie et bruit blanc déterministe
  à −18 dBFS crête, dans cet ordre pour chaque configuration, WT puis FM puis GLOBAL.
  Seuils inclusifs ±3 dB et ±6 dB respectivement, sans écrêtage. Première série à 44 100 Hz Eco,
  A, MIDI 36, RES 0,20, Linked. Vérifier aussi les limites de gain et la concordance du modèle.
- Dans tests/formant/Rendus.cpp, prévoir Init WT + FM sur les trois emplacements, ±6 dB,
  zéro écrêtage, relevés, notes liées et doubles croches à 120 BPM (125 ms), sans clic.
  Exiger le respect de 1 dB/ms et du lissage de 20 ms, maintien de la dernière hauteur valide
  pour DRONE et sans note, aucune montée dans les silences. Garder FO-SON, FO-RT, les cinq
  témoins, FO-UI, FO-CPU et la garde 0d9a4751. Aucun retrait ni remplacement de témoin.
  Premier cas hors cible, arrêt et rapport avant toute suite ou changement de règle.

### Formant · correction de la borne basse avant reprise de la grille

Le 21 décembre 2026 à 12 h 27, Claude par délégation du propriétaire (journal
`892b4f3e`) remplace uniquement la référence basse de niveau pour le bruit blanc
et Init complet WT + FM. Dans `tests/formant/Bandes.cpp` (level) et pour Init dans
`tests/formant/Rendus.cpp`, exiger simultanément Formant − Multimode ≥ −6 dB,
Formant − filtre coupé ≤ +6 dB et zéro écrêtage. Multimode part de ses réglages
d’usine avec seulement le type et RES imposés, sur les mêmes échantillons, même note
et même fenêtre. Il conserve donc aussi son mode Linked par défaut quand Formant
est en Dual Mono. Consigner les deux écarts. Dent de scie toujours à ±3 dB du filtre coupé.
Même ordre de parcours, mêmes signaux et même candidat. Conserver le premier FAIL
du § 4 du rapport et reprendre la grille au début dans un répertoire distinct.
Aucun autre changement de critère. Arrêt au premier écart.

### Compensation Formant · grille groupée après de336750, avant mesure

21 décembre 2026. Décision « Les 3 règles (Recommandé) ». Même candidat, mêmes seuils
425871b7 et 892b4f3e. Dans tests/formant/Bandes.cpp et run.py, garder chaque comparaison
et chaque verdict, parcourir toutes les configurations même après un FAIL, retourner
un échec global dès qu'au moins un cas échoue. Toute mesure manquante invalide le bilan.
12 couples fréquence / qualité, 3 emplacements, 8 voyelles, 4 hauteurs (36 à 72),
3 RES, Linked et Dual Mono à 3 SPREAD, soit 13 824 cas par entrée. Préserver séparément
les deux campagnes interrompues. Inclure Init complet, changements de note et maintien
du gain conformément à 425871b7. Aucune modification du gain, des seuils ni des témoins.

Précision avant Init. Rendus.cpp, FO_INIT, relève la somme stéréo WT + FM du preset
d’usine par la télémétrie CROSS avant GLOBAL, sans normaliser, note tenue vélocité 100.
Vérifier à chaque trame les deux contributions, leur somme, le nombre de trames et
l’absence de perte. Rejouer la même entrée complète à travers chacun des trois
emplacements isolés. Même fenêtre et même grille que pour le bruit. Contrôle distinct
des changements de note et de l’absence de note dans le moteur.

FO-GLISSE et FO-HZ, précision avant mesure groupée. Dans Bandes.cpp, ajouter le
facteur de gain analytique indépendant à la référence brute, y compris le lissage aux
raccords. Conserver les épreuves brutes. Vérifier les changements liés et toutes
les 125 ms, la dernière hauteur sous DRONE et la tenue du gain au repos, sur les
12 couples fréquence / qualité. Comparer les échantillons et leurs différences
successives aux limites FO-GLISSE, ainsi que la pente à 1 dB/ms. Le constat auditif
reste réservé au propriétaire. Les crêtes internes ≥ 0 dBFS restent en échec
même sans preuve d’écrêtage au rendu final.

FO-STABLE, complément de diagnostic groupé. Les douze engineStress ont rencontré
la borne moteur de −0,01 dBFS avant la fin. Conserver ces FAIL. Dans Bandes.cpp,
compter tous les dépassements sur les 61 secondes avant de renvoyer le FAIL.
Examiner séparément une copie passée dans la fonction de sûreté du § 15, sans
substituer sa sortie à la mesure moteur. Exécuter indépendamment les épreuves module.

FO-CPU, avant campagne sur ce même candidat. Dans tests/formant/run.py, conserver
cpu_exception et son rejet au-delà des deux maxima sans arrondi. Pour grouper
la batterie, enregistrer tout rejet de la garde dans failed et le journal brut,
continuer les autres cas et rendre le verdict global en échec. Aucun essai valide
rejoué, aucune extension de la liste des exceptions ni changement du chronométrage.

Relevés complémentaires du § 2 sur le même produit. Bandes.cpp, essai distinct
des sept milieux à SHIFT et KEY nuls et des huit voyelles à SHIFT ±12 et KEY 0,5/1.
Dent de scie mono dupliquée, mêmes trois secondes, même fenêtre et niveau, RES 0,85,
Linked, quatre hauteurs et douze couples fréquence / qualité, chaque emplacement.
Consigner les sorties au-delà de ±3 dB et les crêtes séparément de la grille nominale.
Pour VOWEL, SHIFT et RES, variations isolées puis simultanées par changement de
paramètres et MATRIX, imposer mouvement réel, référence indépendante, pente et
bornes FO-GLISSE. Contre-épreuves en mémoire sur la copie des échantillons.

### Compensation Formant · décision 7fd2cfd0 avant reclassement

Décision de Claude par délégation le 21 décembre 2026 à 12 h 44, récupérée à 13 h 04
après la grille. Pour bruit blanc et Init complet, « la borne basse devient un relevé
sans arrêt ». Conserver les résultats initiaux. Reclasser chaque ligne de la campagne
déjà terminée sans réexécuter le produit. Dans Bandes.cpp et Rendus.cpp, garder les
écarts au filtre coupé et à Multimode, marquer les observations basses. Bloquants
inchangés pour la crête, le plafond +6 dB, le modèle et la dent de scie à ±3 dB.
Archiver les deux écarts pour tous les identifiants et leurs extrêmes. Aucune
modification du produit ni du verdict FO-STABLE ou FO-CPU.

### Formant · « Simple et sûre (Recommandé) », b315ce20, avant calibration

21 décembre 2026 à 13 h 13. Décision du propriétaire et mise en œuvre validée
par Claude. Les anciennes campagnes sont conservées. Nouvelle table de gain commun
en fonction de RES et VOWEL uniquement, interpolation continue, lissage de 20 ms,
aucune détection de signal ni de hauteur. Produit limité à Formant.h et Filters.cpp.

- Rendus.cpp et Bandes.cpp, calibration privée hors produit sur les arbres F2
  (source 21b12fa3500c5198296a26a5c538a0eee950fd4f). Maximiser par nœud en centièmes
  de dB entiers inférieurs au premier plafond rencontré. Vérifier les marges sur
  la dent de scie, les milieux, SHIFT et KEY, bruit, Init stéréo sans normalisation,
  changements de note et excitations. À RES 1, conserver la réponse F2 sans gain
  pour ne pas accroître la crête FO-STABLE. Ne jamais ajuster après un résultat
  valide pour faire passer une mesure CPU.
- Même grille de 41 472 comparaisons, 5 616 compléments, 72 parcours et 288 variations.
  Exiger crêtes strictement sous 0 dBFS au module, y compris les deux canaux des
  parcours et excitations (OUT 0, MIX 100 %). Conserver également les variations
  historiques de MIX et OUT, dont le cas de contrainte OUT +24, et relever
  séparément tout dépassement même sur le signal sec. Dent de scie au plus +1 dB
  du filtre coupé. Niveaux relevés sans autre borne et distribués avec médianes
  et extrêmes. Contrôler la somme par référence indépendante et conserver les
  critères de forme, continuité et pente. Comparer les douze FO-STABLE à F2,
  même scène, sans réduire les autres exigences.
- run.py, garde CPU 0d9a4751 et tous les témoins intacts. Verdict groupé de toute
  la batterie privée avant décision. Aucun changement de la barrière officielle.

FO-MATRIX du candidat simple, premier refus de sound==reference dans Registre.cpp
inchangé. Avant correction, isoler dans Rendus.cpp six démarrages à froid,
VOWEL à 0,25 et 0,75 directement ou par TENSOR, 2 048 trames de préparation
silencieuse puis note 60, comparer les 4 096 mots et la destination. Si le défaut
est confirmé, corriger la seule initialisation du gain et refaire les batteries
complètes. Ni le témoin ni une assertion de Registre.cpp ne changent.

### Formant · optimisation exacte, a6e9c620, déclaration avant diagnostic

21 décembre 2026 à 13 h 45. Décision de Claude par délégation du propriétaire.
Conserver le premier FAIL valide de 96000-512-1-A-3DF et les huit FAIL à vide.
Sur copie du candidat de 13 h 44, comparer temps écoulé et temps du fil pour
distinguer coût de calcul et interruptions, hors juge. Profiler gain et canaux.
Pour toute optimisation, exiger les mêmes mots audio que le candidat avant
optimisation, sans approximation ni changement de table, sur les deux canaux
et les parcours de modulation. Refaire grille, témoins et 144 cas FO-CPU
intégraux, mêmes seuils et garde 0d9a4751. OUT 0 dB reste la référence,
OUT +24 dB en relevé séparé. Aucun changement de protocole ou de témoin.

### Formant · T5-KEY-01 · déclaration avant le passage de diagnostic

Le 21 décembre 2026 à 15 h 16, décision du propriétaire « Oui, couper en 4 (Recommandé) »
(journal `2bba9213`). Dans `tests/t5/Editor.cpp`, fonction `gestures`, seule
la ligne 1525 de `6b6e1216` est décomposée. Sous le même identifiant T5-KEY-01,
quatre appels successifs à T5_CHECK distinguent la présence du menu, le traitement
d’Échap, le premier rappel et le second. Même ordre et arrêt au premier faux.
Aucun événement supplémentaire. Chaque rappel garde son délai de 2 000 ms.
La vérification suivante de la fermeture du menu, du focus et de l’état reste
intacte. Aucun retrait de critère. Le refus 6b6e1216-1 reste au registre.
Un seul passage officiel sur le commit de diagnostic.

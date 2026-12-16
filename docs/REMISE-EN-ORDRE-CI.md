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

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
| R2F03aTests.cpp (NEURAL, TABLE) | 18 | 2 corrigés (FA-COLS, FB-COLS) ; 16 à arbitrer (outil MODULATION retiré d'ENGINEERING, ci-dessous) |
| R2ETests.cpp (ENGINEERING) | 8 | 6 corrigés (ENG-NAV, WS-E03, WS-E07, WS-E08, SERUM-RESET ; ENG-VS selon les choix du 13 décembre) ; ENG-EMPTY et EC31-ROUTE : choix n° 1 (ci-dessous) |
| Ui04Tests.cpp | 6 | 4 corrigés (UI04-BIND, UI04-KEY, UI04-MULTI, UI04-UNDO) ; UI04-OPS à arbitrer (CURVE, outil MODULATION retiré) ; UI04-CLIP à établir (ci-dessous) |
| R2STests.cpp | 6 | 4 corrigés (S-TAB-01, S-PAINT-01, S-KEY-01 ; S-FIT-01 selon le choix n° 6) ; S-SAME-01 : choix n° 1 ; S-COST-01 : coût de dessin de l'interface, en attente (ci-dessous) |
| R2ITests.cpp | 6 | RI-NET-01 à 03 retirés (choix n° 3) ; RI-INSP-04 : choix n° 1 ; RI-HOLD-02 et RI-HOLD-05 (SIGNAL FLOW des maquettes, à établir) |
| GestureTests.cpp (bancs dynamiques ENV-11, PB-N1, PB-N2, RS-01, SD-FOCUS, SD-RESIZE ; reproductions PB-01 et PB-02 ; CORE-11, TRK-G) | 18 | 17 corrigés ; TRK-G à établir (même cause qu'UI04-CLIP) |
| R2TTests.cpp | 5 | 3 corrigés, confirmés sur macOS ; RT-MENU-01 corrigé avec le groupe R2E ; RT-SIZE-01 adapté (choix n° 4) |
| R2MTests.cpp, R2DTests.cpp | 3 chacun | corrigés, confirmés sur macOS |
| R2CTests.cpp | 3 | 2 corrigés (BAR-01, MOUNT-REL) ; BAR-R1 à établir |
| B205Tests.cpp | 3 | 1 corrigé (AX-03) ; MICRO-COLON et ENG-TEXT à arbitrer (textes français dans l'interface) |
| R2RTests.cpp | 2 | BL-GRID-01 corrigé ; BL-COST-01 à établir (coût de dessin) |
| R2PTests.cpp | 2 | RP-GEST-01 corrigé ; RP-TXT-01 à établir |
| B206Tests.cpp | 2 | TEL-INV corrigé ; TEL-SRC adapté (choix n° 3) |
| B204Tests.cpp | 2 | à établir (B204-APPLY, M1-APPLY) |
| R2FTests.cpp | 1 | ROB-ASYNC : cas NEXUS corrigé ; reste le menu de l'éditeur de courbe de l'outil MODULATION retiré (choix du propriétaire) |
| R2GTests.cpp, HudTests.cpp, CoverageTests.cpp | 1 chacun | à établir (RG-FLOW, HUD-CTX, COV-R1) |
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
| BAR-01, BAR-R1 (rangées) | R2CTests.cpp | (b) | Demande du propriétaire du 2026-12-07 : « En 1 440 × 900 on est obligé de scroll sur beaucoup de fenetre , je pense que la taille du bandeau est vraiment trop large ». Depuis `658ad30` et `0fb430d`, à partir de 1280 px de large, la barre CYBERNETIC DAY a deux rangées de 44 et 32 px (76 px) ; les tests attendaient 82 px et une limite de rangée à 47 / 49 px. | 76 px et limite à 44 px à partir de 1280 px ; 82 px en dessous, comme avant ; canvas logique 1440 × 824 à 1440 × 900 | Linux : BAR-01 PASS ; BAR-R1 : plus aucune cellule à cheval (reste le gabarit R1, ci-dessous) |
| MOUNT-REL | R2CTests.cpp, `ui/MainEditor.cpp` | (a) | Avec le bandeau compacté (`0fb430d`), le changement d'espace remettait au nom du préréglage une police plus petite que celle posée par la barre : l'écran différait selon le chemin suivi (2 863 pixels au retour dans PERFORMANCE). | Correction du produit : à partir de 1280 px, le changement d'espace garde la police de la barre ; rien ne change en dessous | Linux : PASS (0 pixel) |
| AX-03 | B205Tests.cpp | (b) | Décision du 2026-12-08 (potards OFF verrouillés) : le premier NEXUS visible de PERFORMANCE est WT X, OFF avec Saw, qui ne répond plus au clavier. | Premier NEXUS manipulable ; critère inchangé | Linux : PASS |
| BL-GRID-01 | R2RTests.cpp | (b) | Demande du propriétaire du 2026-12-08 : « Je veux aussi plus de modele de table d'onde […] j'aierais en avoir une trentaine toute differentes » (`WT-CATALOGUE-30.md`) : 30 banques d'usine au lieu de 7 ; le test attendait 10 banques en tout. | Toutes les banques d'usine sont vérifiées (30, plus les 3 grilles du test) ; critère inchangé | Linux : PASS |
| RP-GEST-01 | R2PTests.cpp | (b) | Décision du 2026-12-08 (potards OFF) : les gestes du bouton rotatif visent WT X ; décision du 2026-12-07 (poignées de MODULATION retirées) : « poignée introuvable » ; zoom manuel des enveloppes (2026-12-07) : le segment de décroissance hors de la fenêtre par défaut. | Table Harmonic ; poignée mesurée sur une source Y2 de PROCESS (comme MO-DND-01) ; « Tout voir » avant de saisir le segment | Linux : PASS |
| ROB-ASYNC (cas NEXUS) | R2FTests.cpp | (b) | Décision du 2026-12-08 : le premier NEXUS de PERFORMANCE, WT X, est OFF et n'ouvre plus de saisie. | Premier NEXUS manipulable ; le cas du menu de l'éditeur de courbe (outil MODULATION retiré) attend le choix du propriétaire | Linux : cas NEXUS PASS |
| TEL-INV | B2-06-TELEMETRY-INVENTORY.csv | (c) | Les fonctions de l'ancien ENGINEERING › MODULATION sont passées dans SOUND DESIGN › MATRIX (décision du 2026-12-07) : `MatrixPage.cpp` lit `modulated`, `effective` et `sources`, absents de l'inventaire. | Trois lignes ajoutées, mêmes données et classes que celles de l'ancien outil (T-11 et T-09, classe A) | Linux : PASS |
| Recette Playwright : 2 tests par version du manuel | ARCH-G4, manual-playwright | — | Le site GitHub Pages de la recette n'existe plus | Prévu en phase 5 de la consigne | — |

## Restent à établir dans R2OTests.cpp

| Échec | Constat | Piste |
| --- | --- | --- |
| MX-SYNC-01 | Une liaison choisie dans le réseau ne rend pas sa rangée visible (56 écarts sur 64). | MATRIX en cartes depuis le 2026-12-07 (« TABLE accessible ») : vérifier où la rangée doit apparaître. |
| MX-LAY-01 | En-têtes de colonnes coupés et hors plaque (168), 12 cas inatteignables. | Mise en page de MATRIX après DA-05 : défaut possible. |
| MX-COST-01 | 120 zones repeintes au repos dans MATRIX. | Coût au repos : défaut possible. |
| MO-RING-GAP-01 | Anneaux hors du bouton (93), noms sur le disque ou coupés (150), noms traversés (95). | Géométrie des potards DAY face aux demandes du 2026-12-04 : jugement visuel du propriétaire. |
| MO3-MSG-01 | À l'ouverture d'un projet, la barre d'état dit « State v6 migrated and loaded » au lieu de « State loaded ». | Format d'état v7 du 2026-12-09 (`be4efd7`) : lié au verrou du DSP (phase 4) et à `plugin/`, à arbitrer par le propriétaire. |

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
| 1 | FC-SWITCH, FC-POS, FC-KEYS, FC-SYNC, FC-WRITE, FC-ID, FC-COLS, FC-FILTER, FC-BUNDLE, FC-LABELS, FC-FADE, FC-PAINT, FD-ACT, FD-STATES-MOD, FD-REACH-MOD, FD-CREATE-MOD (R2F03aTests.cpp) ; ENG-EMPTY (partie MODULATION), EC31-ROUTE (R2ETests.cpp) ; UI04-OPS (CURVE) ; ROB-ASYNC (menu de l'éditeur de courbe) ; RI-INSP-04 ; part MODULATION / MATRIX de S-SAME-01 | « A — Reporter sur MATRIX ce qui y a un équivalent, et retirer le reste en citant votre décision du 7 décembre (Recommandé) » | En cours : ces tests visent l'outil MODULATION d'ENGINEERING, retiré le 2026-12-07 (« je valide tous sauf Modulation , je me demande si il ne faudrait pas supprimer cet onglet ? c'est un doublon ave cmodulation dans sound design non ? », puis « oui ok je valide ») ; report sur SOUND DESIGN › MATRIX quand MATRIX a l'équivalent, retrait déclaré sinon. |
| 2 | ENG-VS (FM NETWORK et CROSS NETWORK sous 1440 × 900) | « A — Accepter le défilement sous 1440 × 900 (Recommandé) » | Traité (voir Échecs traités). |
| 3 | RI-NET-01 à 03 (R2ITests.cpp) ; TEL-SRC (B206Tests.cpp, type « network ») | « A — Retirer ces vérifications et faire lancer à leur place les tests du panneau FM (Recommandé) » | Traité (voir Échecs traités). |
| 4 | RT-SIZE-01 | « A — Garder 240 px » | Traité (voir Échecs traités). |
| 5 | MO3-MSG-01 | « A — Le traiter en phase 4, avec le reste du cœur du plugin (Recommandé) » | Reste en échec jusqu'à la phase 4 (`plugin/`). |
| 6 | S-FIT-01 et ENG-VS (TOOLS à 1440 × 900) | « B — Accepter le défilement de TOOLS », précision : « Ne perd pas trop de temps sur objet interface suite à mes récents tests j ai pa mal de modif a demander mais on verra plus tard » | Traité (voir Échecs traités). |
| 7 | RG-FLOW, RI-HOLD-02, RI-HOLD-05 | « A — Rétablir le rouge et la barre rapide dans la nouvelle présentation, avec captures pour votre accord (Recommandé) » | Non engagé : travail sur l'interface, reporté par la précision de 14 h 26. |
| 8 | MICRO-COLON, ENG-TEXT | « A — Tout traduire en anglais (Recommandé) » | Non engagé : travail sur l'interface, reporté par la précision de 14 h 26. |

## En attente des demandes du propriétaire sur l'interface

Ces échecs demandent une modification de l'interface (`ui/`). Selon la précision du 13 décembre à 14 h 26, ils
attendent les prochaines demandes du propriétaire et restent en échec en attendant : S-COST-01, BL-COST-01 et
MX-COST-01 (coût de dessin et repeints au repos), BL-FLUID-01 (intermittent), UI04-CLIP, TRK-G et BAR-R1 (textes coupés,
gabarits), RG-FLOW, RI-HOLD-02 et RI-HOLD-05 (choix n° 7), MICRO-COLON et ENG-TEXT (choix n° 8), MO-RING-GAP-01
(géométrie des potards), RP-TXT-01 (texte de bulle à valider), et ceux des échecs HUD-CTX, COV-R1, B204-APPLY, M1-APPLY,
MX-SYNC-01 et MX-LAY-01 qui relèveraient d'un défaut du produit plutôt que du banc.

## Limites du banc Linux

Sous Linux avec xvfb, la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`) pendant les reproductions
PB-01 à PB-J. Les étapes ciblées (CYBERNETIC DAY, TOOLS) et les groupes de tests lancés seuls y tournent normalement ;
les reproductions de GestureTests.cpp aussi, quand le point d'entrée local rend les erreurs X11 non fatales.
La CI macOS fait foi.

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
| R2OTests.cpp (anneaux, MATRIX, enveloppes) | 24 | 19 corrigés (ci-dessous), 5 à établir |
| R2F03aTests.cpp (NEURAL, TABLE) | 18 | à classer |
| R2ETests.cpp (ENGINEERING) | 8 | à classer |
| Ui04Tests.cpp, R2STests.cpp, R2ITests.cpp | 6 chacun | à classer |
| Bancs dynamiques (ENV-11, PB-N1, PB-N2, RS-01, SD-FOCUS, SD-RESIZE) | 6 | à classer |
| R2TTests.cpp | 5 | 3 corrigés (ci-dessous) ; RT-MENU-01 avec ENGINEERING, RT-SIZE-01 à établir |
| R2MTests.cpp, R2DTests.cpp | 3 chacun | corrigés (ci-dessous) |
| R2CTests.cpp, B205Tests.cpp | 3 chacun | à classer |
| R2RTests.cpp, R2PTests.cpp, GestureTests.cpp, B206Tests.cpp, B204Tests.cpp | 2 chacun | à classer |
| R2GTests.cpp, R2FTests.cpp, HudTests.cpp, CoverageTests.cpp | 1 chacun | à classer |
| DAY-RINGS absent de la suite principale (réserve de la phase 1) | 1 | corrigé (ci-dessous) |

## Échecs traités

| Échec | Où | Classe | Cause | Traitement | Vérification |
| --- | --- | --- | --- | --- | --- |
| Arrêt de la suite wrapper sur MO-ALT-02 (code 139) | R2-B2, suite wrapper | (b) et (c) | WT X est OFF, donc verrouillé, avec la table Saw par défaut (décision du 2026-12-08 sur les potards OFF). Le test annulait sa préparation puis lisait une liste vide. | `tests/wrapper/R2OTests.cpp` (`1158727`) : table Basic, contrôle de la taille des listes, Undo seulement après un changement | macOS : PASS au passage R2-B2 n° 193, suite complète |
| DAY-WORKFLOW : « painted knob starts the host gesture » et « painted knob changes its bound parameter and closes the gesture » | ARCH-G4, étape CYBERNETIC DAY | (b) | Même cause : le geste visait WT X sous Saw, verrouillé par décision. | `tests/wrapper/DaWorkflowTests.h` (`bab6fd8`) : table Basic avant les gestes | Linux : 0 échec. macOS : à confirmer |
| DAY-WORKFLOW : « new route form creates the configured route » | ARCH-G4, étape CYBERNETIC DAY | (c) | Conséquence des deux échecs précédents : l'Undo appelé après un geste sans effet défaisait une étape antérieure. | Même fichier : Undo seulement si le geste a changé la valeur | Linux : 0 échec. macOS : à confirmer |
| INV-01 (inventaire des résultats) | ARCH-G4, local-build-script | (c) | Deux identifiants absents de l'inventaire | Phase 1 (`d11ec6b`) | macOS : vert au passage n° 401 |
| MX-TAB-01, MX-EDIT-01, MX-NAV-01, MX-NET-01, MO-DUP-01, MO-DUP-02, MO-LIM-01, MM3-04, MM4-05, ENV-EFF-01, ENV-PLAY-02 | R2OTests.cpp | (b) | Décision du 2026-12-07 (« Dans sound design , je veux un onglet pour la wavetable et un onglet pour la fm ») : les onglets sont WAVETABLE, FM, CROSS, PROCESS, MODULATION et MATRIX. Les tests visaient les pages par leur ancien rang et MX-TAB-01 attendait cinq onglets. | Pages retrouvées par leur nom (`SoundTabs.h`) ; MATRIX sixième onglet ; MX-NAV-01 vérifie WAVETABLE à la place d'ENGINES | Linux : PASS |
| MO-RING-01, MO-RING-02, MO-ALT-01, MO-POL-01, GEST-FINE-01, MO-COL-01 | R2OTests.cpp | (b) | Décision du 2026-12-08 sur les potards OFF : avec Saw, WT X et WT Y sont OFF, donc verrouillés et sans anneaux. | Bancs R2-O sur la table Harmonic (axes X et Y disponibles) | Linux : PASS |
| MO-RING-01 (b) « +1 » | R2OTests.cpp | (b) | Direction CYBERNETIC DAY validée (DA-03, DA-05) : sur les pages de travail, le peintre DAY place « +n » dans la ligne du nom de sa propre disposition. | Zone du « +n » lue dans la disposition DAY | Linux : PASS |
| MO-DND-01 (a) | R2OTests.cpp | (b) | Décision du 2026-12-07 : poignées des enveloppes, LFO, Random, Chaos et Followers retirées de MODULATION. | Seules les poignées Y2 de PROCESS restent attendues ; dépôts et refus gardent les 21 sources (retrait partiel déclaré) | Linux : PASS |
| PRE-DIRTY-01 (contrôle) | R2OTests.cpp | (b) | Décision du 2026-12-08 : avec le preset Init (Saw), WT X est OFF et verrouillé ; le contrôle ne pouvait plus le tourner. | Le contrôle tourne le premier bouton du produit resté manipulable, après rafraîchissement | Linux : PASS |
| SD-SOLO-NAV, WS-S01, WS-S03 | R2DTests.cpp | (b) | Décision du 2026-12-07 : six pages ; elle remplace celle du 2026-12-02 (WT et FM ensemble sur ENGINES). Les tests comptaient cinq pages et visaient PROCESS et MODULATION par leur ancien rang. | Six pages ; WT vérifié sur WAVETABLE, FM sur FM, CROSS sur sa page ; pages retrouvées par leur nom | Linux : PASS |
| RM-TAB-01, RM-LFO-01 | R2MTests.cpp | (b) | Même décision : six pages ; le banc R2-M ouvrait PROCESS au lieu de MODULATION, où sont les aperçus des LFO. Les seize contextes de la page FM sont les liaisons de son éditeur d'interactions (maquette FM validée le 2026-12-07), sans rangée d'onglets. | Pages retrouvées par leur nom ; contextes FM exclus comme ceux de MODULATION ; la rangée d'onglets unique reste vérifiée | Linux : PASS |
| RM-CTL-01 | R2MTests.cpp | (b) | Décision du 2026-12-08 : 45 potards OFF sont verrouillés et ne répondent plus au geste ; l'Undo suivant défaisait une autre étape. | Un potard OFF est vérifié dans le sens de la décision (aucun geste, valeur inchangée, pas d'Undo) ; les autres gardent le critère complet | Linux : PASS |
| DAY-RINGS absent de la barrière | expected_results.txt, ModRingDayTests.h | (c) | Le banc ciblé SBD_DAY_MOD_RINGS_TEST n'émettait DAY-RINGS qu'en cas d'échec ; la suite principale ne l'émet jamais. L'ajout de la phase 1 suivait la consigne, mais créait un résultat obligatoire introuvable. | Le banc ciblé échoue par son code de sortie, sans identifiant ; `wrapper DAY-RINGS` retiré de l'inventaire (INV-01 reste cohérent) | Linux : banc 81 contrôles, 0 échec ; INV-01 local : cohérent |
| RT-CTL-01, RT-CTX-01 | R2TTests.cpp | (b) | Décision du 2026-12-08 : les potards et cases OFF sont verrouillés ; le test exigeait qu'ils prennent la valeur visée. | Un potard ou une case OFF est vérifié dans le sens de la décision (aucun geste, valeur inchangée, pas d'Undo) | Linux : PASS |
| RT-GRIP-01 | R2TTests.cpp | (b) | Décision du 2026-12-07 : les 15 poignées de MODULATION sont retirées. | Aucune poignée attendue dans SOUND DESIGN avec les types par défaut | Linux : PASS |
| Recette Playwright : 2 tests par version du manuel | ARCH-G4, manual-playwright | — | Le site GitHub Pages de la recette n'existe plus | Prévu en phase 5 de la consigne | — |

## Restent à établir dans R2OTests.cpp

| Échec | Constat | Piste |
| --- | --- | --- |
| MX-SYNC-01 | Une liaison choisie dans le réseau ne rend pas sa rangée visible (56 écarts sur 64). | MATRIX en cartes depuis le 2026-12-07 (« TABLE accessible ») : vérifier où la rangée doit apparaître. |
| MX-LAY-01 | En-têtes de colonnes coupés et hors plaque (168), 12 cas inatteignables. | Mise en page de MATRIX après DA-05 : défaut possible. |
| MX-COST-01 | 120 zones repeintes au repos dans MATRIX. | Coût au repos : défaut possible. |
| MO-RING-GAP-01 | Anneaux hors du bouton (93), noms sur le disque ou coupés (150), noms traversés (95). | Géométrie des potards DAY face aux demandes du 2026-12-04 : jugement visuel du propriétaire. |
| MO3-MSG-01 | À l'ouverture d'un projet, la barre d'état dit « State v6 migrated and loaded » au lieu de « State loaded ». | Format d'état v7 du 2026-12-09 (`be4efd7`) : lié au verrou du DSP (phase 4) et à `plugin/`, à arbitrer par le propriétaire. |

## Limites du banc Linux

Sous Linux avec xvfb, la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`) pendant les reproductions
PB-01 à PB-J. Les étapes ciblées (CYBERNETIC DAY, TOOLS) et les groupes de tests lancés seuls y tournent normalement.
La CI macOS fait foi.

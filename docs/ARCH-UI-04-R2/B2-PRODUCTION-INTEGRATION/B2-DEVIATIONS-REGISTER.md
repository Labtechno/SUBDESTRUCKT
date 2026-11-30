# ARCH-UI-04-R2-B2 — registre des écarts

Écarts constatés pendant l'audit R2-B2-00 (2026-11-28, SHA `73b633b`) :

- entre le code de production et le référentiel R2 ;
- entre le laboratoire et la production ;
- entre les documents normatifs eux-mêmes.

Aucun n'est corrigé en R2-B2-00. Chaque écart a un traitement prévu et, lorsqu'il faut une décision, une référence au
§12 du dossier ([B2-00-DOSSIER.md](B2-00-DOSSIER.md)). Le registre sera tenu à jour pendant R2-B2.

**Nature** :

- **PRE** : défaut préexistant de 0.4.1 ;
- **NORM** : contradiction entre documents normatifs ;
- **LAB** : simplification du laboratoire à ne pas transposer ;
- **GEO** : géométrie.

| ID | Nature | Constat | Preuve | Traitement prévu | Étape | Décision |
|---|---|---|---|---|---|---|
| EC-01 | PRE | Point de prélèvement de l'oscilloscope **faux à l'écran** : l'afficheur indique « SCOPE sortie moteur (avant gain) » et l'en-tête de `ui/Monitors.h` dit « avant gain de sortie ». Le moteur prélève en **sortie finale** (après OUT GAIN, garde ELP, écrêtage de sécurité, limiteur et rampe PANIC). | `ui/Monitors.cpp:56`, `ui/Monitors.h:3-4` ; `source/engine/Engine.cpp:739` ; `R2-TELEMETRY-FEASIBILITY.md` T-18 | Correction du texte affiché et du commentaire (interface seulement, aucune modification DSP) ; source affichée en pied de HUD (CD-02, TEL-06) | B2-06 | — |
| EC-02 | PRE | Spectre sans mention INDICATIVE ; le repliement dans la bande affichée n'est pas signalé | `ui/Monitors.cpp:69` ; CD-06 ; RK-17 | Pastille INDICATIVE et source explicite (variante HUD validée) | B2-06 | — |
| EC-03 | PRE | Le PLASMA OUT GAIN dessine une **mesure audio réelle** (crête) dans le canal du paramètre, ce que PL-04 interdit ; PL-05 demande une crête distincte et adjacente | `ui/PerformanceView.cpp:243` (`setMeter`) ; PL-04, PL-05 | Mesure retirée du canal et affichée par un HUD PEAK (MEAS) dans la même plaque, à l'emplacement actuel de `outInfo_` (aucune réorganisation) | B2-03 (2) et (5) | — |
| EC-04 | NORM | NAM-07 cite encore « XAUDIO AMT ». LAB-A08 (normatif, postérieur) abandonne XAUDIO : AMOUNT et MODE sous l'en-tête CROSS AUDIO | `R2-ACCEPTANCE-MATRIX.md` NAM-07 ; `R2-DECISION-REGISTER.md` §3 ter | NAM-07 se lit avec les distinctions de LAB-A08 ; addendum consigné dans la matrice d'acceptation (conséquence directe d'un arbitrage, RK-15) | B2-00 (consigné) | — |
| EC-05 | NORM | **Gestes PLASMA** : PL-06 (« gestes identiques au NEXUS ») contredit le comportement 0.4.1 (clic = position absolue, glisser rapporté à la longueur du canal) et celui du laboratoire (glisser relatif sur 220 px) | `R2-ACCEPTANCE-MATRIX.md` PL-06 ; `ui/Components.cpp:399-436` ; `lab/r2/R2PlasmaChannel.cpp:139-163` | Décision du propriétaire | B2-03 (2) | **DB2-02** |
| EC-06 | PRE | `DiagnosticEditor` est compilé (`cmake/Plugin.cmake:29`) mais n'est jamais instancié (`createEditor` crée `MainEditor`) | `plugin/PluginProcessor.cpp:303` | Hors périmètre ; documenté, non modifié | — | — |
| EC-07 | NORM | **Matériel de référence** : la mission R2-B2 retient le M1 comme minimum. `docs/V1-PLATFORM-REQUIREMENTS.md` fixe l'**Apple M3 de base** depuis la révision validée du 2026-11-25 (M1 et M2 hors support officiel) | mission §7 R2-B2-07 ; `V1-PLATFORM-REQUIREMENTS.md` §1 et révision du 2026-11-25 | Décision du propriétaire. Le protocole GC-01 est comparatif et indépendant de la machine en attendant. | B2-07 | **DB2-01** |
| EC-08 | NORM | **Nomenclature et NAM-01** : NAM-01 exige qu'aucune chaîne française ne reste visible. Mais OD-02 ne valide que les 324 occurrences P1 ; 1 890 occurrences P2 et P3 restent proposées. Environ 180 littéraux français (infobulles, menus, messages, titres de plaque) ne figurent pas dans le CSV (relevé heuristique). | `R2-CONTROL-LABELS-R1.csv` (statuts) ; relevé sur `ui/*.cpp` | Décision du propriétaire | B2-04 | **DB2-03** |
| EC-09 | PRE | UI-01w parcourt `tab < 6` et ne visite pas les onglets ENGINEERING 6 à 9 | `tests/wrapper/WrapperTests.cpp:349-384` ; `B1-COMPONENT-LAB/INTERACTION-TEST-PLAN.md` §2 | Énumération par registre de navigation (OD-01). La couverture s'élargit, l'assertion reste inchangée. | B2-05 | — |
| EC-10 | LAB | Simplifications du laboratoire : NEXUS sans composante horizontale du glisser ; pas Int du laboratoire ; saisie numérique réduite à un drapeau ; aucun menu contextuel ; pas de menu de liste ; gestes PLASMA différents ; valeur accessible non formatée | `lab/r2/R2Nexus.cpp:180-286`, `R2PlasmaChannel.cpp`, `R2SynapticTrack.cpp` | Non transposées : la production conserve ses gestionnaires d'événements ; seul le rendu R1 est intégré (TB2-01) | B2-03 | — |
| EC-11 | PRE | Valeur accessible des NEXUS et PLASMA : nombre brut sans unité (`AccessibilityRangedNumericValueInterface`) | `ui/Components.cpp:160-172` | Valeur formatée avec unité exposée en plus de la plage numérique (AX-01) ; à vérifier sous VoiceOver (PHYS) | B2-05 | — |
| EC-12 | GEO | Les cellules PLASMA verticales de 0.4.1 ne correspondent à aucun gabarit validé : OUT GAIN 96 × 158 ; Z du Core 74 × hauteur variable | `ui/PerformanceView.cpp:65, 371, 422` | Gabarit COMPACT 48 × 150 centré dans la cellule (il tient sans déformation). STANDARD dès qu'un emplacement d'au moins 64 × 180 existe (R2-C). Règle de choix par largeur **et** hauteur (TB2-03). | B2-03 (2) | — |
| EC-13 | GEO | `Z · CROSS LVL` : marge de 1,0 px sous macOS et deux lignes sous Windows (budget 70 px), dans le Core (lot R2-C) | `B1-R1-FINAL-ARTISTIC-REFINEMENT/P1-NAMING-VALIDATION.md` | Réserve géométrique. Mesure dans la disposition de production. Si la marge est inférieure à 8 px (seuil d'alerte OK_MARGE de PT-02), la zone de libellé est adaptée localement sans déplacer d'autres commandes ; sinon, la réserve passe à R2-C. Jamais réduire le corps ni changer le vocabulaire. | B2-04 | — |
| EC-14 | PRE | PB-01 (gestes imbriqués au double-clic) : constat **statique** seulement (H-04) ; le même chemin existe pour les PLASMA (`ContinuousControl` commun) | `ui/Components.cpp:399-447` | Reproduction préalable obligatoire (OD-10) | B2-01 | — |
| EC-15 | NORM | Version : OD-17 (A) fixe 0.5.0 pour la première livraison intégrée R2-B. La mission R2-B2 interdit tout changement de version sans justification ni autorisation. | `R2-RISKS-AND-OPEN-DECISIONS.md` §2 bis | Confirmation demandée ; aucun changement de version avant la clôture de R2-B2 | B2-08 | **DB2-04** |
| EC-16 | NORM | Aucune variante HUD validée pour les éditeurs interactifs (enveloppe, courbe) ni pour les vues XY, réseau, ordre Z et flux | `B1-R1-FINAL-ARTISTIC-REFINEMENT/COMPONENT-DESIGN-FINAL.md` §5 | Décision du propriétaire | B2-03 (5) | **DB2-05** |

## Addendum B2-00 (2026-11-28, après GO)

État des écarts après arbitrage (§8 de l'addendum) : voir [B2-00-ADDENDUM.md](B2-00-ADDENDUM.md), qui prime sur ce document pour les points qu'il traite.

## Écarts constatés en B2-01 (2026-11-28, reproduction sur 0.4.1)

| ID | Nature | Constat | Preuve | Traitement | Étape | Décision |
|---|---|---|---|---|---|---|
| EC-14 (mise à jour) | PRE | PB-01 (double-clic) **NON REPRODUIT** : JUCE 9.0.6 émet `mouseDoubleClick` après le `mouseUp` du second clic ; l'ordre supposé par H-04 ne se produit pas | `PB/README.md` ; `juce_Component.cpp:2667-2676` | Aucune correction (OD-10) ; tests permanents | — | — |
| EC-17 | PRE | **Saut de valeur des PLASMA** au clic sur le libellé (PLASMA vertical et horizontal) ou sur la valeur (PLASMA horizontal), jusqu'à une borne (OUT GAIN 0 → +6 dB) | PB-J1, PB-J2, PB-J3, PB-01c | Soumis avant modification (DB2-02) | B2-03 (2) | **DB2-08** |
| EC-18 | PRE | **PB-02a et PB-02d REPRODUITS** : la destruction de l'éditeur pendant un glisser du Core ou d'une poignée d'enveloppe laisse 2 (Core) ou 1 (enveloppe) gestes hôte ouverts. Conséquence mesurée : **l'Undo de la session est bloqué** (0 transaction pour l'édition suivante), car le compteur de gestes du processeur ne revient jamais à 0. | PB-02a, PB-02d ; `plugin/PluginProcessor.cpp:452-461` | Correction réservée à **R2-C** (Core) et **R2-D** (enveloppe), selon OD-10 et la mission ; gravité transmise à ces lots | R2-C, R2-D | — |
| EC-19 | PRE | Un double-clic dans le canal d'un PLASMA passe d'abord par la position cliquée (2 transactions Undo, valeur transitoire) ; inhérent au clic absolu (DB2-02) | PB-01b | Information ; aucune modification proposée | — | — |
| EC-20 | PRE | **PB-01e REPRODUIT** : molette puis clic avant 450 ms : gestes hôte imbriqués (profondeur 2) sur un NEXUS ou un PLASMA | PB-01e | Correction autorisée (famille PB-01, gestes NEXUS et PLASMA) : refermer le geste molette au `mouseDown` ; test permanent en assertion BE | B2-03 (1) | — |

## Mise à jour du 2026-11-28 (instruction de reprise R2-B2)

| Écart | Nouvel état |
|---|---|
| EC-17 | **DB2-08 validé (option A)** : correction autorisée en B2-03 (2) ; contrat et tests dans `B2-DECISIONS-PENDING.md` |
| EC-18 | **Reclassé : défaut fonctionnel majeur** (PB-02a, Core : correction en R2-C ; PB-02d, éditeur d'enveloppe : correction en R2-D). Correction **obligatoire avant toute validation pré-BETA**. Aucune correction anticipée en R2-B2. Un `GestureGuard` générique ne vaut pas correction sans preuve spécifique sur ces deux scénarios. |
| EC-19 | Ouvert, distinct de DB2-08 : arbitrage **DB2-09** préparé (`B2-DECISIONS-PENDING.md`), décision exigée avant la clôture de R2-B2 ; aucun changement avant |
| EC-20 | PB-01e : correction autorisée pendant l'intégration NEXUS, contrôle de la classe commune et des PLASMA |

## Mise à jour B2-03 (2026-11-28)

| Écart | État |
|---|---|
| EC-19 | **DB2-09 validé (B)** : correction autorisée en B2-03 (2), critères amendés (`B2-00-ADDENDUM-B2-03.md` §4) |
| EC-21 | **Nouveau, mineur (CE-B2-08)** : l'indicateur MIDI Learn (CC) des NEXUS n'a pas de variante R1. Il est conservé en surimpression avec la typographie et les couleurs R1, à partir des données MIDI Learn de 0.4.1. B2-03 (1). |

## Mise à jour B2-03.1 NEXUS (2026-11-28)

| Écart | État |
|---|---|
| EC-21 | **Implanté sans recouvrement** : sérigraphie quand la place est libre (XL 457/501, S 68/501), infobulle toujours présente, Micro masqué comme en 0.4.1. NX-CC PASS. **Cas S soumis à DB2-10.** |
| Observation VIS-01 | La fenêtre de valeur des NEXUS de production garde le format 0.4.1 (unités `lin`, `pos`, `bip`, trois décimales). Les formats R1 relèvent de NAM-11 et de P3-01 (revue groupée B2-04). Ce n'est pas un écart d'intégration : la donnée n'est pas encore arbitrée. |
| PB-01e | **Corrigé** (B2-03.1) : profondeur 1, aucun geste résiduel, transactions cohérentes ; PB-01f ajouté |

## Mise à jour B2-03.2 PLASMA (2026-11-28)

| Écart | État |
|---|---|
| EC-17 | **Corrigé** (DB2-08) : zone active = zone de manipulation du rendu ; PB-J1 à J3 et PB-01c en assertions PASS ; PLAS-Z PASS |
| EC-19 | **Corrigé** (DB2-09 = B) : aucun retour au défaut par double-clic dans le canal ; PB-01b et EC19-FIX PASS |
| EC-03 | Inchangé jusqu'à B2-03.5 : OUT GAIN reste en rendu 0.4.1 (EC-22). La crête est déjà affichée à part, en texte, dans la plaque. |
| **EC-22** | **Nouveau (CE-B2-02, blocage documenté)** : OUT GAIN et BALANCE gardent le rendu 0.4.1, faute de place pour la valeur de production dans la fenêtre du gabarit R1 (COMPACT 44 px, horizontal 50 px). Levée : formats R1 des valeurs (B2-04, P3-01) ; pour OUT GAIN, éventuellement R2-C (cellule ≥ 180). Contrat d'interaction R1 déjà appliqué. |
| GC-01 | GS-01 en ÉCHEC sur le jalon NEXUS (run 8). Cause corrigée en B2-03.2 (mise en page précalculée), remesure en cours. |

## Mise à jour B2-03.3 NEURAL CELL (2026-11-28)

| Écart | État |
|---|---|
| **EC-23** | **Nouveau (blocage documenté, comme CE-B2-02)** : les cellules dont le libellé de production ne tient pas sur la ligne du gabarit R1, ou de moins de 24 px de haut, gardent le rendu 0.4.1. Couverture R1 : 240/540 NeuralCell, 1 000/4 128 ActionCell. Levée : libellés P1 (B2-04), DB2-11, R2-C. |
| Correctif B2-03.1 | Marqueur « INACTIVE » (P2 non validé) retiré de la production : « INACTIF » (0.4.1) jusqu'à B2-04 |

## Mise à jour B2-03.4 SYNAPTIC (2026-11-28)

| Écart | État |
|---|---|
| **EC-24** | **Nouveau (blocage documenté)** : liste DST dont l'option « N1 Asymmetric Wavefolder » dépasse le champ R1 (72 occurrences sur 12 configurations) : rendu 0.4.1 conservé. Levée : libellés P1 d'options (B2-04 ; LBL-TABLE : « N1 FOLD »). |
| GC-01 | Régression GS-01 du run 8 résorbée (run 9 : ENG-1 à 75 % ×1,15 ; pire vue ×1,37) |

## Mise à jour B2-03.5 HUD (2026-11-28)

| Écart | État |
|---|---|
| EC-01 | **Corrigé** : la source de l'oscilloscope nomme la sortie finale |
| EC-02 | **Corrigé** : spectre INDICATIVE, bande et repliement indiqués |
| EC-03 | **Corrigé** : canal OUT GAIN sans mesure ; afficheur PEAK (MEAS) adjacent |
| **EC-25** | **Nouveau (blocage documenté)** : la crête de la barre globale garde le texte 0.4.1 (le HUD compact R1 exige ≥ 44 px de haut, la barre en offre 24 ; aucune réorganisation) |

## Mise à jour B2-03.6 PANIC (2026-11-28)

| Point | État |
|---|---|
| PANIC | Touche de sûreté R1 (LAB-A07.1) en production ; contraste du libellé carbone 4,76:1 sur la surface rendue (≥ 4,5) ; variante blanche non réintroduite ; comportement et sûreté du moteur inchangés |

## Mise à jour DB2-10, DB2-11 et CE-B2-09 (2026-11-28)

| Écart | État |
|---|---|
| EC-21 | **DB2-10 = A** : repli validé (sérigraphie quand la place est libre, infobulle, menu contextuel, page MIDI Learn). Ce n'est pas une couverture graphique complète : nouvelle mesure XL / S / Micro après B2-04. Reste traçable (CE-B2-09). |
| EC-22 | Traçable (CE-B2-09). Géométrie PLASMA : non levé par le vocabulaire seul. |
| EC-23 | **DB2-11 = A** : icône d'impulsion conservée. Nouvelle mesure après B2-04 (libellé, hauteur, largeur, autres) ; blocages résiduels affectés aux lots de réorganisation. |
| EC-24 | Traçable. Levée attendue par les libellés P1 d'options (B2-04). |
| EC-25 | Traçable. Contrainte structurelle (hauteur de la barre). |
| Réserves GC-01 | Maintenues (CE-B2-10) : GS-01 et GS-06 réexaminés sur l'état final B2-03 ; GS-04 et GS-07 ouverts ; parties absolues sur M3 physique. |

Aucun de ces écarts n'est clos par simple transfert à un autre lot.

## Mise à jour consolidation B2-03 (2026-11-28)

| Écart | État |
|---|---|
| **EC-26** | **Nouveau (performance, GC-01)** : GS-01 en dépassement reproductible sur ENG-0, ENG-3 et ENG-8 depuis le jalon HUD (monture R1 pleine page) ; cause identifiée ; aucune optimisation au pixel près suffisante ; **soumis à DB2-12**. Ouvert. |
| GS-06 | Outil de verdict v2 (GP-06 et GP-07). Run 13 : PASS (v2) ; analyse d'appariement : redimensionnement 1080 × 700 non concluant. Pas de dépassement reproductible. |
| GS-05 | PASS (×1,22 pour une limite de ×1,25), en hausse de 18 à 20 Mo depuis le jalon HUD ; cause non établie (non reproduite sous Windows). À surveiller. |
| VIS-01 | Compteurs réconciliés par famille et par plateforme (B2-03-REPORT §9.4). Correction : la synthèse §8 annonçait « NEXUS 41 cas » ; il y a **42** cas NEXUS (3 identiques, 35 texte de valeur sous Windows et 36 sous macOS, 1 état du rendu sous Windows, 3 exclus pour données non équivalentes). |

## Mise à jour DB2-12 et validation B2-04 (2026-11-28, 21 h 49)

Texte normatif : [B2-00-ADDENDUM-B2-04-APPLICATION.md](B2-00-ADDENDUM-B2-04-APPLICATION.md).

| Écart | État |
|---|---|
| **EC-26** | **Arbitré (DB2-12 = A)** : réserve acceptée sur ENG-0, ENG-3 et ENG-8, rendu à froid seulement ; GS-01 reste ÉCHEC (risque accepté, pas un PASS). Borne GS-01-ABS ≤ 33 ms sur M3 (B2-07). Sortie à R2-E : surface des montures bornée ou GS-01 PASS, sinon nouvel arbitrage. Bascule sur B si la hausse mémoire est attribuée aux montures. Ouvert jusqu'à sa clôture en R2-E |
| GS-05 | Origine de la hausse de 18 à 20 Mo à établir sur macOS (clause A-4) |
| EC-21, EC-23, EC-24, EC-22 | Réévalués après l'application de B2-04 (nouvelle mesure CE-B2-09) |
| EC-25 | Inchangé : contrainte structurelle de la barre (R2-C) |

## Mise à jour B2-04 étape 1 (P1, 2026-11-28)

Rapport : [B2-04/B2-04-P1-APPLICATION-REPORT.md](B2-04/B2-04-P1-APPLICATION-REPORT.md).

| Écart | État |
|---|---|
| **EC-27** | **Nouveau (nomenclature)** : 7 occurrences P1 sans élément de production. Cinq groupes de navigation ENGINEERING (DA-A10 : `eng.group.network`, `.modulation`, `.banklab`, `.state`, `.tools`) et la bascule NEURAL / TABLE des réseaux (`eng.view.neural`, `.table`). La production a dix onglets et des vues tabulaires seules. Libellés validés en attente de leur élément : refonte R2-E. Liste fermée vérifiée par P1-APPLY. Ouvert. |
| EC-24 | Libellés P1 d'options appliqués (6 occurrences) ; réévaluation à la mesure CE-B2-09 |

## Mise à jour DB2-12 : bascule sur B (clause A-4, 2026-11-28)

Texte normatif : [B2-00-ADDENDUM-B2-04-APPLICATION.md](B2-00-ADDENDUM-B2-04-APPLICATION.md) §7 ; mesure :
[GC01/README.md](GC01/README.md) §13.2.

| Écart | État |
|---|---|
| **EC-26** | **Option B appliquée** : cadre 0.4.1 plat sur les panneaux pleine page d'ENG-0, ENG-3 et ENG-8 (exception temporaire à DB2-05, jusqu'à R2-E). Régression visuelle temporaire acceptée par la décision. GS-01 attendu dans le seuil et GS-05 en baisse : vérification par la campagne du commit de bascule. Ouvert jusqu'à cette vérification |
| GS-05 | Hausse attribuée aux trois vues à grande monture (run 17, ATTRIBUÉE) ; baisse attendue après la bascule |

## Mise à jour B2-04 étape 2 (P2/P3, 2026-11-28)

Rapport : [B2-04/B2-04-P2P3-APPLICATION-REPORT.md](B2-04/B2-04-P2P3-APPLICATION-REPORT.md).

| Écart | État |
|---|---|
| **EC-27** | Étendu à 10 occurrences : les 7 P1, plus trois P2 sans élément distinct (nom de macro saisi par l'utilisateur, jeton « self » des routes, état DENIED jamais atteint). Liste fermée vérifiée par B204-APPLY |
| **EC-28** | **Nouveau (arrêt ciblé Z-NAMES)** : SPECTRAL MUTATION (104,3 px) dépasse le champ R1 de 98 px des listes de type Z. Les 18 options gardent leur libellé de production et le gabarit R1. Soumis : DB2-13. Ouvert |
| EC-22 | La BALANCE (PLASMA H) passe en gabarit R1 sans l'unité « bip » ; OUT GAIN à mesurer. Réévaluation à la mesure CE-B2-09 |

## Mise à jour B2-04 étape 3 (M-1, 2026-11-28)

Rapport : [B2-04/B2-04-M1-APPLICATION-REPORT.md](B2-04/B2-04-M1-APPLICATION-REPORT.md).

| Écart | État |
|---|---|
| **EC-29** | **Nouveau (microcopie hors interface)** : textes produits par le moteur et le processeur, affichés en français (source d'autorisation, état des liaisons de modulation, messages d'état de la barre) ; `source/` et `plugin/` sous DSP FINAL LOCK. Options : table de traduction dans l'interface (recommandée, B2-05), traduction après levée du verrou, ou acceptation jusqu'à 0.5.x. Ouvert |
| Complément M-1 | 79 littéraux français classés en anglais par l'outil d'inventaire, traduits selon le glossaire validé ; **à confirmer par le propriétaire** (B2-04-MICROCOPY-COMPLEMENT.csv) |

## Mise à jour CE-B2-09, vérification de la bascule et correction de l'audit M-1 (2026-11-29)

Rapports : [B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md](B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md),
[GC01/README.md](GC01/README.md) §13.3, [B2-04/B2-04-M1-APPLICATION-REPORT.md](B2-04/B2-04-M1-APPLICATION-REPORT.md) §3.1.

| Écart | État |
|---|---|
| **EC-26** | **Vérification de la bascule : critère non atteint.** GS-01 reste en dépassement reproductible sur ENG-8 à 100 % (×1,83 à ×1,88, runs 21 et 22), et une fois sur ENG-0 à 150 % (×1,74). Cause : le HUD Diagnostic (contenu), pas la monture. **Dossier revenu au propriétaire : DB2-14.** Option B en place. Ouvert |
| GS-05 | Baisse confirmée : ×1,24 → ×1,01–1,06 (111 → 95–98 MiB). L'attribution aux grandes montures est confirmée pour la mémoire |
| EC-21 | Indicateur MIDI Learn sur NEXUS S : 195 / 501 (macOS ; 90 avant B2-04), XL 458. Repli DB2-10 maintenu. Ouvert |
| EC-22 | **Levé** : les trois PLASMA en R1 (36 / 36, Linux et macOS ; 12 / 36 avant) |
| EC-23 | NEURAL CELL 264 / 540 ; ActionCell 1 538 / 4 128 (Linux), 1 562 (macOS). Blocages restants au registre CE-B2-09 (§7) : barre (R2-C), hauteur 22 px et libellés (R2-E). Ouvert |
| EC-24 | **Levé** : option « N1 Asymmetric Wavefolder » en R1 (72 occurrences). Nouveau blocage, sous macOS seulement : segment PH QUANT (24 occurrences, R2-D) |
| EC-25 | Inchangé (barre, R2-C) |
| **EC-30** | **Nouveau (couverture, B2-04)** : des libellés anglais validés dépassent de peu leur zone R1, sans troncature. DEFAULT dans l'Inspector (44,7 px pour 43 ; 184 occurrences) ; CLEAR WT1, CLEAR WT2, COMMIT, FAVORITE et RESET dans ENGINEERING (60). Rendu 0.4.1 ; lot R2-E. Ouvert |
| Mesure NC-G | **Correction de mesure** : de `2717e32` à `098c4b9`, NC-G comptait PANIC parmi les actions « hors PANIC » (4 404 = 4 128 + 276). Exclusion par identité ; dénominateur 4 128 |
| Audit M-1 | **Correction** : l'audit de `098c4b9` avait manqué trois littéraux français affichés (« inactif », « entier exact » × 2). Ils sont traduits, la liste de mots est élargie, et le contrôle du contrôle est fait |
| Complément M-1 | 80 littéraux (79 + « entier exact »), **à confirmer par le propriétaire** |
| GS-02, GS-06 | **Point de vigilance** : rapports oscillant autour de ×1,5 sur la VM depuis B2-03. GS-02 : ×1,08 à ×1,61, ÉCHEC v3 aux runs 22 et 24. GS-06 : ×1,19 à ×1,95. Aucun dépassement reproductible dans les campagnes en cinq alternances (runs 19 et 24) ; l'A/B local ne montre aucun coût ajouté par B2-04. À trancher sur M3 physique (B2-07), relatif et absolu ; arbitrage soumis si le dépassement est confirmé |
| COV-R1 macOS | PASS (run 24) : 7 638 / 10 816, dénominateurs identiques à Linux |

## Mise à jour décisions du 2026-11-29 et clôture de B2-04

Texte normatif : [B2-00-ADDENDUM-B2-04-APPLICATION.md](B2-00-ADDENDUM-B2-04-APPLICATION.md) §8.

| Écart | État |
|---|---|
| **EC-28** | **Levé (DB2-13 = A)** : listes de type Z à 180 px ; les 18 options affichent leur nom validé en gabarit R1 (Z-NAMES). Clos |
| **EC-26** | **Arbitré (DB2-14 = A)** : option B maintenue, réserve GS-01 sur ENG-8 et ENG-0 (rendu à froid), borne GS-01-ABS sur M3, sortie à R2-E. Ouvert jusqu'à R2-E |
| **EC-29** | **Arbitré (A)** : table de traduction côté interface en B2-05. Ouvert jusqu'à B2-05 |
| Complément M-1 | **Confirmé** par le propriétaire (80 lignes) |
| EC-21, EC-23, EC-25, EC-27, EC-30 | Inchangés ; registre définitif des blocages résiduels : rapport CE-B2-09 §7 |

## Mise à jour B2-05 (2026-11-29)

Rapport : [B2-05/B2-05-REPORT.md](B2-05/B2-05-REPORT.md).

| Écart | État |
|---|---|
| **EC-11** | **Levé** : la valeur accessible des NEXUS et PLASMA est le texte de la fenêtre de valeur (format D-5, avec unité) ; AX-01 PASS (703 / 703). Lecture VoiceOver physique : recette |
| **EC-29** | **Appliqué (A)** : 164 fragments traduits à l'affichage (ENG-TEXT PASS) ; traductions **à confirmer par le propriétaire** ; `source/` et `plugin/` inchangés |
| **EC-31** | **Nouveau (accessibilité)** : l'éditeur de courbe à points (forme Custom des LFO, courbe des routes) et le dessin de l'éditeur de banque n'ont pas d'équivalent clavier ; les points et la forme ne sont pas des paramètres. Lots : R2-D (LFO), R2-E (routes, banque). Ouvert |

## Mise à jour clôture B2-05 (2026-11-29)

| Écart | État |
|---|---|
| **EC-29** | **Clos** : 164 traductions confirmées par le propriétaire ; ENG-TEXT PASS sous macOS |
| EC-31 | Ouvert (R2-D, R2-E) |
| B2-05 | **Clos : GO technique avec réserves** (VoiceOver en recette, EC-31) |

## Mise à jour B2-06 (2026-11-29)

Rapport : [B2-06/B2-06-REPORT.md](B2-06/B2-06-REPORT.md).

| Écart | État |
|---|---|
| **EC-01, EC-02** | Corrigés en B2-03 ; **revérifiés** (TEL-SRC, TEL-CD) ; le repli inventé de la bande du spectre (24 kHz quand la fréquence est inconnue) est supprimé |
| **EC-32** | **Nouveau (PRE), corrigé** : la crête de la barre devenait rouge dès qu'un engagement ELP avait eu lieu, même sous 0 dBFS, et le restait (compteur cumulé). Contraire à CD-05. La couleur ne dépend plus que de la crête ; le compteur ELP reste affiché. Clos |
| **EC-33** | **Nouveau (PRE), corrigé, à confirmer** : la source de l'ordre Z affichait « DSP engine 0.3.3 (locked) ». La donnée est calculée par l'interface à partir des paramètres (T-28, classe B) et le moteur est 0.4.1. Nouvelle source : « computed from parameters: engine composition order (Z-CONTRACT §3) ». Modifie une traduction M-1 validée ([B2-06-M1-SUPERSEDED.csv](B2-06/B2-06-M1-SUPERSEDED.csv)) : DB2-15 |
| **EC-34** | **Nouveau (PRE), corrigé** : sans bloc audio, la crête, l'oscilloscope, le spectre et la charge CPU restaient figés sur la dernière valeur, présentée comme courante ; avant tout bloc, l'Inspector affichait « not modulated » sans donnée. INT-10 : NO DATA explicite. Clos (libellés : DB2-15) |

## Mise à jour clôture B2-06 (2026-11-29)

| Écart | État |
|---|---|
| **EC-33** | **Clos** : correction confirmée par le propriétaire (DB2-15 = A) |
| **EC-34** | Clos ; libellés validés (DB2-15 = A) |
| B2-06 | **Clos : GO technique avec réserves** (GS-01 ENG-5@150 non reproductible, vigilance B2-07) |

## Mise à jour B2-07 (2026-11-29)

Rapport : [B2-07/B2-07-REPORT.md](B2-07/B2-07-REPORT.md).

| Écart | État |
|---|---|
| **EC-35** | **Nouveau (risque de validation)** : la machine minimale officielle (DB2-01 : M3 de base) ne sera pas mesurée ; décision du propriétaire (DB2-16). Les seuils absolus GS-01-ABS, GS-02 et GS-06 et la réserve DB2-14 (A-2) restent sans mesure physique. À reprendre en B2-08 (formulation du minimum) et avant toute distribution. Ouvert |
| EC-26 | Inchangé (DB2-14 = A) : GS-01-ABS non mesuré (EC-35) ; sortie de la réserve à R2-E inchangée |
| B2-07 | **Clos avec réserves** (DB2-16) |

## Mise à jour B2-08 (2026-11-29)

Rapport : [B2-08/B2-08-CLOSURE-REPORT.md](B2-08/B2-08-CLOSURE-REPORT.md).

| Écart | État |
|---|---|
| **EC-36** | **Nouveau (performance, GC-01)** : GS-06, glisser d'un NEXUS (traitement et rendu local) ×1,69 au run 31 (deux alternances, dispersion 0,01) ; ×1,30 NON CONCLUANT au run 30 (cinq alternances) ; historique ×0,90 à ×2,24. Absolu : 1,97 ms (objectif 16,7 ms). Campagne ciblée lancée (run 32). Ouvert |
| EC-26 | Run 31 : ENG-8 en dépassement reproductible (×1,68 à ×1,90), dans la portée de la réserve DB2-14 (clause A-1) |
| EC-09 | UI-01w inchangé ; tous les onglets sont parcourus par COV-R1 et AX-03 (énumération par le registre de navigation, 276 contextes). Clos |
| **EC-36** | **Non confirmé** : campagne ciblée run 32 (cinq alternances) : GS-06 NON CONCLUANT, aucun dépassement reproductible (glisser NEXUS ×1,11) ; pas d'arbitrage (clause A-1). Vigilance : mesure physique avant distribution. Ouvert (vigilance) |

## Mise à jour clôture R2-B2 (2026-11-29)

| Écart | État |
|---|---|
| **EC-15** | **Clos** : passage à 0.5.0 autorisé par le propriétaire et appliqué (`f4bd475`, DB2-04) |
| EC-18, EC-35, EC-36, INT-12, EC-26, EC-21, EC-23, EC-25, EC-27, EC-30, EC-13, EC-31 | Réserves acceptées par le propriétaire à la clôture, affectées aux lots (rapport B2-08 §7) |
| R2-B2 | **Clos : GO technique avec réserves** |

## R2-C — C-03 (2026-11-29)

| Écart | État |
|---|---|
| **EC-37** | **Nouveau (nomenclature)** : les trois occurrences « NEXUS S » du Core dans le référentiel R1 (`cross.fwd`, `cross.rev`, `cross.master`) sont portées par des VALUE FIELD (composant validé par le propriétaire, run 36), plus par des NEXUS S. Libellés validés inchangés ; le troisième champ affiche `CROSS LVL`. Référentiel non modifié. Ouvert (information) |
| **EC-38** | **Nouveau (géométrie), corrigé, à valider** : PT-01 réservait 110 px à la plaque des états en COMPACT ; l'afficheur R1 complet en demande davantage et dessinait ses lignes les unes sur les autres. Correction : lecture compacte du peintre (lignes seules, « +N », panneau complet en un clic, WS-P04). Extension du Design System **validée par le propriétaire le 2026-11-29** sur capture macOS (run 38). Clos |
| **EC-39** | **Nouveau (géométrie), corrigé, à valider** : dans la colonne HUD de 268 px, un libellé du sélecteur du moniteur (SPECTRUM) ne tient pas toujours dans un segment de largeur égale. Correction : segments proportionnels au libellé, puis liste R1 en COMPACT ; liste en petite fenêtre **validée par le propriétaire le 2026-11-29** (capture macOS, run 38) ; les segments proportionnels n'apparaissent pas sur macOS et n'ont pas été présentés (repli technique). Clos |
| Référentiel R1 | 2 occurrences **ajoutées** (BALANCE et OUT GAIN en NEXUS S, disposition COMPACT ; `C-PERFORMANCE/C-LABEL-ADDITIONS.csv`). R1 figé non modifié. Forme **validée par le propriétaire le 2026-11-29** (capture macOS, run 38) |

## R2-C — C-04 (2026-11-29)

| Écart | État |
|---|---|
| **EC-25** | **Clos** : la crête de la barre est un afficheur Cybernetic HUD Numeric compact de 44 px (barre sur deux rangées, décision du propriétaire) ; macOS PASS (runs 39 et 40) ; validé sur capture le 2026-11-29 |
| **EC-40** | **Nouveau (performance, GC-01), corrigé, en vigilance** : la barre en R1 a fait apparaître au run 39 des dépassements reproductibles (GS-02 × 2,10 ; GS-06 1 080 × 700 × 1,77 ; ENG-1@75 et ENG-2@75 × 1,6). Correction `c00144e` (rendu de la barre gardé en image, invalidation de la seule lecture de la crête). Campagne run 40 (cinq alternances) : aucun dépassement reproductible, plusieurs séries non concluantes (GS-02 médian × 1,75). Mesure physique requise avant distribution (EC-35) |
| OD-05 (PERFORMANCE) | Tiroir de l'Inspector **retiré** par le propriétaire (2026-11-29) : Inspector ancré (INS-DOCK) ; mini-Inspector pour les fenêtres de moins de 1 114 px : R2-E |
| **EC-23 (barre)** | **Levé (Linux et macOS)** : toutes les cellules de la barre sont en R1 (ActionCell 1 932 / 1 932, DRONE 276 / 276). Restent : ENGINEERING et Inspector (R2-E) |
| WS-P07 | Retiré par le propriétaire (barre sur deux rangées) |

## R2-C — C-05 (2026-11-29)

| Écart | État |
|---|---|
| **EC-40** (suite) | Cause principale trouvée en C-07 : les montures des afficheurs HUD, redessinées à chaque rafraîchissement. Correction `9df6968` (montures gardées en image, MOUNT-ID) et `0e18735` (mémoire rendue par l'espace masqué, MOUNT-REL). macOS : GS-02 à 0,98 (run 44, cinq alternances) puis 0,93 dans le seuil (run 45) ; GS-05 à 1,12. Reste en vigilance jusqu'à la mesure physique (EC-35) |
| **EC-13** | **Clos (Linux)** : `Z · CROSS LVL` tient le gabarit PLASMA V R1 sans troncature dans les trois dispositions de production ; macOS PASS (run 42) |
| **EC-41** | **Nouveau (lisibilité)** : en COMPACT, les libellés d'axe du Core sont dans la ligne numérique au corps de 11 px (8,25 px écran à 75 %), sous le corps critique de 12 px (OD-06). Décision du propriétaire sur l'emplacement ; corps à traiter avec INT-08 (C-07). Ouvert |
| **EC-41** (suite) | **Corrigé, à valider** (`3be7dbc`, C-07) : la mesure directe INT-08 a montré que l'écart dépassait le Core en COMPACT (23 mesures sur 51 à 8,25 px écran à 75 % : WT X/Y/Z en NEXUS S, Z · CROSS LVL, M1 à M4). Tous ces libellés sont au corps critique de 12 px ; INT-08 et INT-08-R PASS sous Linux et macOS (run 46). La réserve « par équivalence » d'INT-08 (clôture R2-B2) est levée par mesure directe. Reste : validation du rendu par le propriétaire ; marge de 1,1 px sur la ligne numérique au plus petit COMPACT (vigilance) |
| **EC-41** (clos) | Rendu des libellés critiques à 12 px validé par le propriétaire le 2026-11-29 sur capture macOS (run 46). Clos ; reste en vigilance la marge de 1,1 px de la ligne numérique au plus petit COMPACT |
| **EC-18** (suite) | **PB-02d corrigé en R2-D** (D-01, ENV-11) : gestes de l'éditeur d'enveloppe refermés à la destruction, au masquage, au changement de sous-onglet et d'enveloppe ; ENV-11 PASS (25 cas), PB-02d NON REPRODUIT sous Linux ; confirmation macOS attendue. Avec PB-02a (R2-C, CORE-11), les deux défauts majeurs d'EC-18 sont corrigés |
| **EC-18** (clos) | Confirmé sur macOS (run 47, `3b82ff2`) : ENV-11 PASS, PB-02d NON REPRODUIT. Les deux défauts majeurs (PB-02a, PB-02d) sont corrigés et tenus par des assertions. Clos |
| **EC-42** | **Nouveau (performance, GC-01), vigilance** : après la répartition adaptative de SOUND DESIGN (D-04, `1dcded5`), SD-2@150 est NON CONCLUANT à × 1,59 au run 50 (deux alternances ; × 1,24 dans le seuil au run 46) ; SD-2@100 et @75 dans le seuil. Aucun dépassement reproductible. Campagne de cinq alternances à faire au prochain commit de code de R2-D |
| **EC-42** (suite) | Campagne de cinq alternances (run 51, `c747b70`) : aucun dépassement reproductible ; SD-2@150 NON CONCLUANT à × 1,46 (garanti 1,36), SD-2@75 × 1,44 (garanti 0,96), SD-2@100 × 1,31 dans le seuil ; 17 séries sur 42 non concluantes. Allègement : largeurs NEED-T calculées pour le seul onglet affiché. Reste en vigilance ; mesure physique exigée avant distribution (EC-35) |
| **EC-42** (suite 2) | Run 52 (`b63474c`) : l'allègement ne corrige pas SD-2@150 (× 1,56, garanti 1,49, dispersion 0,07 ; trois runs concordants). Ralentissement très probablement réel à 150 %, non classé reproductible par le protocole. **Ouvert, à instruire en D-07** |
| **EC-43** | **Nouveau (fonctionnel, antérieur)** : les modifications de la courbe Custom d'un LFO (`setLfoCurve`, `plugin/PluginProcessor.cpp`) ne sont pas inscrites dans l'historique : pas d'Undo, à la souris comme au clavier ; l'infobulle annonçait le contraire (corrigée en R2-D). Trouvé par EC31-KB. Correction dans `plugin/` (verrouillé) ; décision du propriétaire du 2026-11-29 : verrou maintenu, défaut noté. **Ouvert**, à corriger à la réouverture de `plugin/` |
| **EC-42** (clos pour le rendu) | Cause : monture HUD de l'éditeur d'enveloppe et de l'éditeur de courbe repeinte à chaque rendu (`paintHudBezel` sans image gardée) ; défaut antérieur, rendu visible par D-04. Corrigé en D-07 (BEZEL-ID). macOS, campagnes de cinq alternances (runs 53 et 54) : les neuf séries SD dans le seuil, SD-2@150 à × 1,02 puis × 1,08 (× 1,56 au run 52). Clos ; contrepartie mémoire : EC-44 |
| **EC-44** | **Nouveau (mémoire, GC-01), vigilance** : depuis l'image gardée des éditeurs (D-07), le surcoût mémoire de l'éditeur (GS-05) est à × 1,19 (runs 53 et 54 ; × 1,08 à 1,13 avant ; seuil 1,25). Dans le seuil du protocole ; critère interne « sous 1,15 » non tenu. Arbitrage : gain de rendu gardé. Toute nouvelle image gardée devra être pesée ; mesure physique avant distribution (EC-35) |
| **EC-24** (clos) | Segment « PH QUANT » sous macOS : la piste passe en liste R1 quand un segment ne tient pas (D-07). macOS run 54 : TRK-G 753 / 753, COV-R1 SYNAPTIC TRACK 765 / 765, onglets 851 / 851. Clos |
| **EC-31** (suite) | Partie R2-D traitée : clavier de l'éditeur de courbe à points (EC31-KB PASS, Linux et macOS run 54). Restent à R2-E : courbe des routes (vérification) et dessin de l'éditeur de banque |
| **EC-31** (R2-E, E-06) | Dessin de l'éditeur de banque : clavier ajouté (EC31-BANK) ; courbe des routes : vérifiée au clavier, Undo effectif (EC31-ROUTE). Linux et macOS (run 64) PASS, validé par le propriétaire le 2026-11-30. Reste : recette VoiceOver et clavier physique (propriétaire) |
| **EC-45** | **Nouveau (rendu), à instruire** : PERFORMANCE à 1 180 × 760 avec l'Inspector ancré (vue de 880 px) : dans l'afficheur AUTONOMOUS STATES, clés tronquées et valeur chevauchant sa clé (« TRANSPOnever observed »). Trouvé à la lecture d'une capture de E-02c (Linux), non détecté par LAY-GEOM ni UI04-CLIP. Avec la bande basse, cette configuration ne sera plus atteinte à 1 180 px, mais la cause reste à trouver (largeur de plaque) |
| **EC-45** (R2-E, E-07) | Cause trouvée : colonne des clés fixée à 40 % de l'afficheur. Corrigé (colonne ajustée à la clé la plus longue, 60 % au plus) : HUD-KEYS, 20 clés coupées → 0 (Linux, macOS run 65) ; validé par le propriétaire le 2026-11-30. **Clos** |
| **EC-46** | **Nouveau (rendu), à instruire** : afficheur AUTONOMOUS STATES étroit (176 px) : titre de la monture coupé et collé à la pastille de nature. Trouvé à la lecture d'une capture de E-07 |
| **EC-46** (R2-E, E-07b) | Corrigé : le titre est limité à la place libre à gauche des pastilles (resserré, 80 % au plus bas). HUD-TITLE PASS (Linux, macOS run 66), validé par le propriétaire le 2026-11-30. **Clos** |

## Mise à jour R2-E (E-11, 2026-11-30)

| Écart | État |
|---|---|
| **EC-26** | **Clos par décision du propriétaire** : essai d'une monture R1 à surface bornée (E-11) ; campagne macOS run 70 : GS-01 ECHEC (ENG-8 ×3,5 à ×4,6 reproductible), GS-05 +7,9 MiB ; retour exact au cadre plat. Décision « Garder le cadre plat » : exception définitive au style R1 sur ENG-0, ENG-3 et ENG-8 |

## Revue des réserves du 2026-11-30

État consolidé de tous les écarts, avec une seule échelle d'états : [RESERVES-REVIEW-2026-11-30.md](../../RESERVES-REVIEW-2026-11-30.md).

| Écart | État |
|---|---|
| **EC-23**, **EC-30** | **Clos** : soldés par R2-E E-04 (ActionCell 4 104 / 4 104 au rendu R1, macOS run 62) |
| **EC-27** | Liste périmée : les cinq groupes d'ENGINEERING ont un élément depuis E-03 (libellés validés, écrits en dur) ; raccordement au référentiel et retrait de l'exemption du test à faire au début de R2-F. Ouvert |
| **PERF-ROB** | Réserve de B2-08 non reprise en R2-C, R2-D, R2-E. Ouverte, à instruire |

## Mise à jour R2-F (F-00, F-00b, 2026-11-30 ; macOS run 75)

| Écart | État |
|---|---|
| **PERF-ROB** | **Clos** : prouvé par ROB-ASYNC sous Linux et sous macOS (run 75, `6e50986` : 53 vérifications, 0 écart, file traitée par la boucle d'exécution du système) ; défaut trouvé et corrigé : menus laissés ouverts après la destruction de l'éditeur. Information : suite complète sous AddressSanitizer (Linux) sans erreur mémoire du produit ; une lecture après libération trouvée **dans un test** (AX-02, pointeur gardé sur un champ de saisie temporaire), corrigée |
| **EC-27** | Réduit : les cinq groupes lus dans le référentiel, P1-APPLY 324 / 326 sous Linux et sous macOS (run 75). Reste ouvert pour `eng.view.neural` et `eng.view.table` (bascule NEURAL / TABLE, à produire en R2-F) et pour les trois P2 déjà listés |

## Mise à jour R2-F (F-02, 2026-11-30 ; macOS runs 77.2 et 78.3)

| Écart | État |
|---|---|
| **DB2-14 (ENG-8)** | **Réserve active** : premier dépassement reproductible depuis la clôture de R2-E au run 78.3 (ENG-8@100, ×1,80, dispersion 0,08) ; aux runs 71 à 77.2 : ×1,27 à ×1,64, non concluant. Non causé par R2-F (DIAGNOSTICS non modifié depuis `bb44e23`). À remesurer par la campagne ciblée de F-03d |
| **NN-25 (PT-03)** | Non tenu sur la machine virtuelle macOS avec les liaisons redessinées à 30 Hz (5,3 à 23,6 ms à l'échelle 2 selon la vue et le run ; cache plus lent). Repli mesuré (NET-COST-R, run 79.4) : tenu pour 5 cas sur 6 (matrice au tiroir déplié : 3,44 ms). **Réserve acceptée par le propriétaire** (2026-11-30) : toutes les liaisons animées, même au-delà de 2 ms ; temps de dessin affiché dans DIAGNOSTICS ; à vérifier à la recette physique (Mac Studio M4 Max) |
| **DB2-14 (ENG-8), suite** | Run 79.4 : ×1,11, dans le seuil (dispersion 0,50) ; le signalement du run 78.3 relève de la variance. Reste réserve active jusqu'à la campagne ciblée de F-03d |

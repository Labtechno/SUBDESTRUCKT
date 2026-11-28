# ARCH-UI-04-R2-B2 — GC-01 : ligne de base 0.4.1 et mesures comparatives

Protocole : [`../B2-GRAPHICS-PERFORMANCE-PROTOCOL.md`](../B2-GRAPHICS-PERFORMANCE-PROTOCOL.md). Seuils définitifs
GS-01 à GS-07 et exigences de robustesse CE-B2-04 : [`../B2-00-ADDENDUM.md`](../B2-00-ADDENDUM.md) §3-4. Les seuils sont
enregistrés **avant** la première mesure de la version intégrée.

## 1. Banc

`tests/perf/Gc01Bench.cpp` (cible `subdestruckt_gc01_bench`). Il n'est pas exécuté par la CI de production ; il tourne
dans le workflow `r2b2-evidence.yml` sous macOS et localement sous Windows.

| Élément | Méthode |
|---|---|
| Éditeur | `MainEditor` réel, dans l'hôte de test commun (`tests/support/HeadlessPeer.h`), qui enregistre les zones réellement invalidées |
| Rendu | `paintEntireComponent` dans une image, échelle 2 (équivalent Retina), rendu forcé jusqu'au bout par la lecture d'un pixel. macOS : image native CoreGraphics (sur CPU, celle du plugin). Windows : moteur logiciel de JUCE, car l'image native Direct2D impose une relecture GPU → CPU qui dominait la mesure (×180, écartée après essai). |
| Données | Réelles : blocs audio du processeur à 48 kHz par blocs de 256, note tenue, LFO 1 routé vers les commandes continues visibles de PERFORMANCE. Aucune télémétrie simulée. |
| Robustesse | 5 rendus de chauffe, 30 répétitions (×6 pour le rafraîchissement), données brutes publiées (`gc01-raw-*.csv`), statistiques (n, médiane, p95, p99, MAD, min, max, valeurs > médiane + 5 MAD comptées et conservées), conditions (`gc01-conditions-*.txt`) |
| Alternance | Le workflow exécute référence, courant, référence, courant sur la même VM. La référence est l'arbre de la ligne de base, exporté par `git archive`, avec le même banc. |
| Limites | Un snapshot mesure un **coût de rendu**, pas la fluidité perçue dans Reason. La VM GitHub n'est pas une machine M3 : GS-02 (partie absolue, 11,1 ms) et GS-06 (16,7 ms) exigent la mesure physique M3 (DB2-01). Windows : plateforme secondaire, mesures publiées à part. |

## 1 bis. Révision du banc avant la référence (v2)

La première ligne de base macOS (run 2, `run2-ad180b9/`, conservée pour traçabilité) a révélé deux **artefacts du
banc**, corrigés avant que la référence ne soit fixée. Les seuils et le code mesuré n'ont pas changé.

| Mesure | Artefact du banc v1 | Correction (v2) |
|---|---|---|
| GP-04 | « Échéances manquées » d'environ 2 780 blocs sur 3 750, que l'éditeur soit actif ou fermé, pour un traitement médian de 0,25 ms : le compteur mesurait le retard de réveil d'un thread sans priorité temps réel sur une VM à 3 cœurs | Dépassement = **temps de traitement d'un bloc > période (5,33 ms)**. Le retard de réveil est publié à part (`-retard-reveil-info`), pour information seulement. |
| GP-05 | +118 MiB après 100 cycles sous macOS : sans boucle d'événements, les objets CoreGraphics et Objective-C ne sont libérés qu'à la vidange d'un *autorelease pool* | Pool de libération autour de chaque rendu et de chaque cycle (`JUCE_AUTORELEASEPOOL`) |

**Banc v3.** La ligne de base macOS v2 (run 3, `run3-44fc225/`) montre encore +119 MiB après 100 cycles, malgré les
pools de libération. Une mesure unique ne distingue pas une fuite d'une montée en charge des caches ou de l'allocateur.
Le banc v3 relève donc la mémoire résidente tous les 10 cycles sur 200 cycles, et publie séparément la croissance de la
**première** et de la **seconde** moitié. GS-05 (« aucune croissance persistante après stabilisation ») se juge sur la
seconde moitié, comparée à la référence.

La référence GC-01 est l'arbre du commit qui contient le banc v3, sans modification de `ui/`. Ce commit est consigné
dans `r2b2-evidence.yml` (`GC01_REF_SHA`) au début des modifications visuelles.

## 2. Ligne de base 0.4.1

Le code mesuré est `ui/` de 0.4.1, inchangé, avec le banc ajouté. Voir les dossiers par plateforme :

- [`windows/baseline/`](windows/baseline) : poste de développement, deux exécutions de la référence avec le banc v2
  (`baseline-v1/`, `baseline-v2/` : bancs remplacés, conservés) ;
- [`macos/`](macos) : VM GitHub, deux exécutions de la référence par run.

Observations de référence (valables sur les deux plateformes, à confirmer par les fichiers) :

- **Repos stabilisé (GS-03).** 0.4.1 produit **un repeint par rafraîchissement** : l'oscilloscope `ScopeView` (zone
  814 × 152) se redessine à chaque tick même sans signal. C'est donc un repeint périodique au repos dans la référence
  elle-même. GS-03 s'applique à la version intégrée : le HUD de l'oscilloscope ne devra se redessiner que si la donnée
  change (B2-03 (5)).
- **Mémoire (GS-05).** Aucune croissance persistante après 100 cycles d'ouverture et de fermeture.
- **Audio (GS-04).** Aucune échéance manquée, éditeur actif ou fermé.

### Valeurs de référence (banc v3, arbre `0517426`)

macOS : `macos/run4-0517426/`, VM GitHub macOS 15.8.2, « Apple M1 (Virtual) », 3 cœurs, **non certifiant**.
Windows : `windows/baseline/`, poste de développement.

| Mesure | Série | macOS VM (exécutions 1 / 2) | Windows (exécutions 1 / 2) |
|---|---|---|---|
| GP-01 | Rendu complet, médiane des médianes des 42 vues × zooms (ms) | 13.17 / 12.05 | 11.39 / 11.37 |
| GP-01 | p95 le plus élevé, toutes vues (ms) | 75.28 / 84.80 | 27.45 / 30.16 |
| GP-02 | Rafraîchissement dynamique, médiane (ms) | 17.71 / 14.28 | 10.45 / 9.33 |
| GP-02 | Rafraîchissement dynamique, p95 (ms) | 29.45 / 21.62 | 13.95 / 12.84 |
| GP-03 | Zones invalidées au repos par rafraîchissement | 1.00 / 1.00 | 1.00 / 1.00 |
| GP-07 | Interaction directe NEXUS, p95 (ms) | 2.57 / 2.30 | 0.76 / 0.81 |
| GP-08 | HUD oscilloscope, médiane (ms) | 4.22 / 3.53 | 2.00 / 1.98 |
| GP-08 | HUD spectre, médiane (ms) | 6.66 / 5.92 | 3.50 / 3.46 |
| GP-06 | Redimensionnement 1440 × 900, médiane (ms) | 41.30 / 37.12 | 27.66 / 27.49 |
| GP-04 | Bloc audio, éditeur actif, p99 (ms) | 0.53 / 0.57 | 0.24 / 0.24 |
| GP-04 | Dépassements de traitement, éditeur actif (blocs) | 0.00 / 2.00 | 0.00 / 0.00 |
| GP-04 | Dépassements de traitement, éditeur fermé (blocs) | 1.00 / 0.00 | 0.00 / 0.00 |
| GP-05 | Surcoût mémoire de l'éditeur (MiB) | 95.30 / 89.73 | 38.52 / 38.64 |
| GP-05 | Croissance, 100 premiers cycles (MiB) | 123.08 / 122.89 | 1.88 / 1.91 |
| GP-05 | Croissance, 100 cycles suivants (MiB) | 0.83 / 0.83 | 2.55 / 2.95 |

**Lecture** :

- La dispersion d'une exécution à l'autre (jusqu'à 25 % sur le rafraîchissement dynamique de la VM) justifie
  l'alternance et les deux paires de mesures.
- Mémoire macOS : la croissance des 100 premiers cycles a lieu **entièrement pendant les 10 premiers** (montée en charge
  des caches). La seconde moitié ne croît que de 0,8 MiB.
- Les dépassements de traitement de la VM (0 à 2 blocs sur 3 750, éditeur actif comme fermé) relèvent du bruit de la
  VM. Ils servent de plancher de comparaison et ne sont pas attribués à l'interface.

Les valeurs chiffrées complètes sont dans `gc01-summary-*.csv`. Le rapport de performances de B2-07 les comparera,
série par série, aux mesures de la version intégrée.

## 3. Statut des mesures

| Mesures | Statut |
|---|---|
| `macos/run2-ad180b9/`, `windows/baseline-v1/` (banc v1) | **Invalidées** (artefacts GP-04 et GP-05), conservées pour la traçabilité, **jamais utilisées en comparaison** |
| `macos/run3-44fc225/`, `windows/baseline-v2/` (banc v2) | **Remplacées** (mémoire non concluante sans série), conservées, jamais utilisées en comparaison |
| `macos/run4-0517426/`, `windows/baseline/` (banc v3, arbre `0517426`) | **Référence figée.** Elle n'est jamais recalculée pour faciliter une validation. |

Plateformes : Windows (développement), macOS VM (comparatif, non certifiant) et macOS physique M3 (certification,
recette du propriétaire) sont toujours publiés séparément.

## 4. Contrôle A/A et plancher de bruit de la VM (CE-B2-04)

**Run 5** (`macos/run5-0d576ed/`) : première alternance référence `0517426` / courant `0d576ed`. Le **rendu de production est
identique de part et d'autre** : le module `ui/r2` est compilé dans le plugin mais n'est pas encore utilisé. C'est donc un
contrôle A/A, qui mesure le bruit propre à la VM GitHub.

| Série | Écart A/A observé | Conséquence |
|---|---|---|
| GP-01, rendu complet (pire vue × zoom) | jusqu'à +23 % | Marge de GS-01 (50 %) au-dessus du bruit : jugeable sur VM |
| GP-02, rafraichissement (p95) | jusqu'à 26 % | Marge de GS-02 (50 %) au-dessus du bruit : jugeable sur VM (partie comparative) |
| GP-04, bloc audio, éditeur fermé (p99) | **+16 %** | Marge de GS-04 et GS-07 (5 %) **dans le bruit** : **NON CONCLUANT sur VM**, mesure physique M3 requise |
| GP-05, surcoût mémoire | 1,6 % | Jugeable |
| GP-07, interaction (p95) | 2,4 % | Jugeable |

**Outil.** `tools/gc01_compare.py <run> --aa=<run A/A>` confronte chaque run aux seuils GS définitifs. Un verdict est **NON
CONCLUANT** lorsque l'écart A/A de la même série atteint la marge du seuil : ni PASS ni ÉCHEC. Les parties absolues de
GS-02 (11,1 ms) et de GS-06 (16,7 ms) ne sont jamais jugées sur VM.

## 5. Dispersion interne et première mesure après fondation (run 7)

Le run 7 révèle une **dispersion bimodale du traitement audio sur la VM**. Le même binaire de référence donne une médiane
par bloc de 0,08 ms puis de 0,51 ms d'une exécution à l'autre. Un thread ordinaire est placé sur un cœur performance ou
sur un cœur efficacité de la VM Apple Silicon. L'outil intègre donc la **dispersion interne** des exécutions d'un même
binaire au plancher de bruit (CE-B2-04). GS-04 et GS-07 sont NON CONCLUANTS sur VM.

Verdicts du run 7 : [`macos/run7-42a605e/gc01-verdicts.txt`](macos/run7-42a605e/gc01-verdicts.txt) ; détail par série :
`gc01-compare.csv`.

## 6. B2-03.1 NEXUS (run 8, `f22bf8c`)

Verdicts : [`macos/run8-f22bf8c/gc01-verdicts.txt`](macos/run8-f22bf8c/gc01-verdicts.txt).

| Seuil | Verdict |
|---|---|
| **GS-01** | **ÉCHEC**, ×1,62 sur ENG-1 à 75 % |
| GS-02, GS-03, GS-05, GS-06 | PASS |
| GS-04, GS-07 | NON CONCLUANT |

GS-01 : les exécutions du courant et de la référence ne se recouvrent pas, la régression est réelle. Cause : mesures de
texte de la sérigraphie refaites à chaque peinture. Correction sans dérive : 270 → 99 µs par NEXUS (B2-03-REPORT §1.6).
GS-01 est remesuré avec B2-03.2. Les seuils ne sont pas modifiés.

## 7. Après correctif (run 9, `28024df`)

Régression GS-01 du run 8 résorbée : ENG-1 à 75 % ×1,15 (au lieu de ×1,62) ; aucune vue au-dessus de ×1,5. GS-01 reste
NON CONCLUANT au sens de l'outil, car le bruit interne de ce run (104 % sur le pire cas) dépasse la marge. Les seuils
GS sont inchangés. GS-03, GS-05 et GS-06 : PASS.

## 8. Runs 10 (`dce72ab`, NEURAL CELL) et 11 (`03ae5fd`, SYNAPTIC)

| Seuil | Run 10 | Run 11 |
|---|---|---|
| GS-01 | NON CONCLUANT (×1,63 ENG-1 à 100 %, bruit 0,57) | **PASS** (×1,39) |
| GS-02 (comparatif) | PASS (×1,11) | NON CONCLUANT (bruit 0,65) |
| GS-03 | PASS | PASS |
| GS-04, GS-07 | NON CONCLUANT | NON CONCLUANT |
| GS-05 | PASS | PASS |
| **GS-06 (comparatif)** | **ÉCHEC** : p95 du glisser NEXUS 2,75 → 4,65 ms (×1,69, bruit 0,15) | NON CONCLUANT (×1,31, bruit 1,41) |

**GS-06, réserve ouverte.** Médiane du glisser du NEXUS XL « X » de la vue PERFORMANCE, référence → courant :

- run 9 : 1,39 / 1,32 → 1,70 / 1,65 ms ;
- run 10 : 1,36 / 1,32 → 1,96 / 2,26 ms ;
- run 11 : 1,19 / 1,30 → 2,36 / 1,70 ms.

Le coût du rendu R1 du NEXUS XL est plus élevé (moletage de 56 stries, arcs lumineux en trois passes, bouton à dégradé
radial). En absolu, la mesure reste de l'ordre de 4,6 ms au p95, sous les 16,7 ms de l'objectif M3, qui reste à mesurer
sur machine physique. Le dépassement comparatif n'est pas établi comme persistant : PASS au run 9, ÉCHEC au run 10, NON
CONCLUANT au run 11. Piste d'optimisation sans dérive artistique : mise en cache des couches statiques du NEXUS
(piste, graduations, corps), à valider au pixel près par VIS-01. Si le dépassement se confirme, arbitrage du
propriétaire (dépassement persistant). Seuils inchangés.

Verdicts : `macos/run10-dce72ab/gc01-verdicts.txt`, `macos/run11-03ae5fd/gc01-verdicts.txt`.

## 9. CE-B2-10 (2026-11-28)

Les seuils relatifs et absolus sont indépendants ; statuts PASS, ÉCHEC, NON CONCLUANT, NON EXÉCUTÉ. Procédure de la
campagne ciblée : [protocole, addendum CE-B2-10](../B2-GRAPHICS-PERFORMANCE-PROTOCOL.md).

## 10. État final B2-03 : runs 12 (`1b77a3e`) et 13 (`2717e32`) ; outil de verdict v2

**Correction de l'outil** : `tools/gc01_compare.py` v1 ne jugeait GS-06 que sur GP-07 (glisser d'un NEXUS). Le protocole
(§5) range aussi GP-06 (redimensionnement) sous GS-06. La v2 juge les deux. Les fichiers `gc01-verdicts.txt` publiés
restent ceux de la v1 ; chaque run reçoit en plus `gc01-verdicts-v2.txt` et l'analyse d'appariement
`gc01-campagne.txt` (`tools/gc01_campaign.py`).

| Run | GS-01 | GS-02 | GS-03 | GS-04 | GS-05 | GS-06 (v2) | GS-07 |
|---|---|---|---|---|---|---|---|
| 7 (`42a605e`) | PASS | PASS | PASS | NON CONCLUANT | PASS | PASS | NON CONCLUANT |
| 8 (`f22bf8c`) | ÉCHEC | PASS | PASS | NON CONCLUANT | PASS | NON CONCLUANT | NON CONCLUANT |
| 9 (`28024df`) | NON CONCLUANT | NON CONCLUANT | PASS | NON CONCLUANT | PASS | NON CONCLUANT | NON CONCLUANT |
| 10 (`dce72ab`) | NON CONCLUANT | PASS | PASS | NON CONCLUANT | PASS | ÉCHEC | NON CONCLUANT |
| 11 (`03ae5fd`) | PASS | NON CONCLUANT | PASS | NON CONCLUANT | PASS | NON CONCLUANT | NON CONCLUANT |
| 12 (`1b77a3e`) | **ÉCHEC** | NON CONCLUANT | PASS | NON CONCLUANT | PASS | NON CONCLUANT | NON CONCLUANT |
| 13 (`2717e32`) | **ÉCHEC** | PASS | PASS | NON CONCLUANT | PASS (×1,22) | PASS | PASS |

**GS-01 : dépassement reproductible depuis le jalon HUD** (absent au run 11). Chaque exécution intégrée dépasse chaque
exécution de référence, aux trois zooms (run 13, rapport des médianes / rapport garanti) :

| Vue | 75 % | 100 % | 150 % |
|---|---|---|---|
| ENG-8 DIAGNOSTICS | ×6,29 / ×6,10 | ×8,08 / ×7,59 | ×6,12 / ×4,97 |
| ENG-3 BANK LAB | ×2,82 / ×2,71 | ×2,87 / ×2,77 | ×2,75 / ×2,38 |
| ENG-0 FM NETWORK | ×2,58 / ×2,54 | ×2,34 / ×2,18 | ×2,10 / ×1,76 |

En absolu sur la VM : ENG-8 passe de 6 à 11 ms (0.4.1) à environ 53 ms par rendu complet.

**Cause identifiée** (diagnostic local, [`windows/local-20261128-2717e32/`](windows/local-20261128-2717e32)) : la monture
HUD R1 (`draw::hudFrame`) peinte sur des panneaux pleine page (afficheur Diagnostic, éditeur de banque, NetworkView).
Son coût est proportionnel à la surface :

- dégradé radial du verre : environ 55 % du coût de la monture sur ENG-8 ;
- dégradé du chanfrein, corps et joint peints sous le verre.

Sans la monture : ENG-8 passe de 48 à 11 ms en local (référence 8,6 ms).

**Optimisations évaluées** :

| Piste | Effet local (ENG-8 à 100 %) | Décision |
|---|---|---|
| E1 : intérieur du verre exclu des remplissages masqués (exact par construction) | 48,0 → 41,2 ms (×5,6 → ×4,8) | **Non retenue** : sous Windows (Direct2D), elle modifie 1 pixel (écart 2) d'une autre commande de la planche 01 (effet d'historique du moteur) ; l'étape 1 passe à 14/15. Gain insuffisant. |
| Cache d'image des couches statiques | Rendu répété moins cher | **Non retenue comme solution** : le rendu à froid (changement d'espace ou de zoom, cas visé par GS-01) reste inchangé ; +10 à 17 Mo par grand panneau à l'échelle 2, alors que GS-05 est déjà à ×1,22 pour une limite de ×1,25 |
| B : verre uni sur les grandes montures (diagnostic seulement) | 48,0 → 15,8 ms (×1,84) | Simplification artistique : arbitrage. Reste au-dessus de ×1,5. |

Le dépassement est persistant et sa résolution exige un arbitrage (seuil, simplification artistique ou exception
DB2-05). Il est soumis au propriétaire : **DB2-12**.

**GS-05** : PASS (×1,22), mais le surcoût de l'éditeur ouvert a augmenté de 18 à 20 Mo depuis le jalon HUD (runs 12 et
13). Le poste Windows ne le reproduit pas (rendu logiciel) ; cause non établie. À surveiller.

**Campagne ciblée CE-B2-10** : déclenchée par le commit qui publie cette section (marqueur `[gc01-campagne]`, cinq
alternances). Les résultats arrivent dans `macos/run<N>-<SHA>/` (`gc01-campagne.txt`).

## 11. Campagne ciblée CE-B2-10 (run 14, `4fcde66` = code de `2717e32`) et outil v3

**Campagne** : 5 alternances référence / intégré, même banc (blob `0909165` des deux côtés), mode complet ; bruit A/A
du run 5. Fichiers : `macos/run14-4fcde66/` (`campaign.txt`, `gc01-campagne.txt` et `.csv` avec les mesures
individuelles, `gc01-verdicts.txt` calculé dans la CI, `gc01-verdicts-v3.txt`).

| Seuil | Verdict (v3) | Analyse d'appariement (5 + 5 exécutions) |
|---|---|---|
| **GS-01** | **ÉCHEC** | **Dépassement reproductible** sur 8 séries. ENG-8 aux trois zooms : ×6,7 à ×7,5, garanti ×4,0 à ×6,0. ENG-3 aux trois zooms : ×3,1 à ×3,4, garanti ×2,0 à ×2,4. ENG-0 à 75 et 100 % : ×2,4 à ×2,6, garanti ×1,8 à ×2,0. 25 séries non concluantes, 9 dans le seuil. Scénarios responsables : ENG-0, ENG-3, ENG-8 (EC-26, DB2-12). |
| GS-02 (comparatif) | NON CONCLUANT | PERFORMANCE dynamique p95 ×1,47 ; appariements de ×0,84 à ×1,86 |
| GS-03 | PASS | Aucune zone invalidée au repos |
| GS-04 | NON CONCLUANT | VM |
| GS-05 | PASS (×1,22) | Hausse reproductible : intégré 111 Mo à chaque exécution, référence de 89 à 94 Mo ; limite ×1,25 |
| **GS-06** (comparatif) | **NON CONCLUANT** | Glisser NEXUS p95 : médianes ×1,86 ; référence 1,30 à 3,84 ms, intégré 2,11 à 4,05 ms (dispersion ×2,95). Aucun dépassement reproductible. Les exécutions intégrées sont toutes dans le haut de la plage : hausse probable, non établie sur VM. En absolu, environ 4 ms pour 16,7 ms (M3 physique en B2-07). Redimensionnement 1080 × 700 : ×1,49, non concluant. |
| GS-07 | NON CONCLUANT | VM |

**Outil v3** : GS-07 est désormais jugé sur le temps par bloc éditeur fermé. Les versions 1 et 2 retenaient la série
d'information `...-retard-reveil-info` ; leurs « PASS » GS-07 ne sont pas valables (relevé de la session de passation,
vérifié). Avec la v3, GS-07 est NON CONCLUANT aux runs 7 à 14 (`gc01-verdicts-v3.txt`, publiés à côté des fichiers v1 et
v2, conservés).

**Barrière du run 14 : REFUS**, sans régression du produit. PB-01a lisait la forme du composant après la destruction de
l'éditeur (comportement indéfini). Les journaux d'événements des runs 13 et 14 sont identiques : double-clic, NEXUS
remis au défaut, une écriture, une transaction. Seule la branche d'assertion, lue dans une mémoire libérée, différait.
Correctif du test : `b5552a5`.

**Gestion GS-05** : la hausse de 20 Mo depuis le jalon HUD est reproductible, mais reste dans le seuil. Sa cause n'est
pas établie. L'hypothèse des tampons CoreGraphics des grands dégradés n'est pas mesurée : elle sera examinée avec DB2-12.

## 12. Runs 15 (`11c4a0a`) et 16 (`b5552a5`, code final)

| Seuil | Run 15 (outil v2, calculé dans la CI) | Run 16 (outil v3) |
|---|---|---|
| GS-01 | ÉCHEC (×7,65, ENG-8 à 100 %) | ÉCHEC (×6,25, ENG-8 à 100 %) |
| GS-02 (comparatif) | PASS (×1,41) | PASS (×1,33) |
| GS-03 | PASS | PASS |
| GS-04, GS-07 | NON CONCLUANT | NON CONCLUANT |
| **GS-05** | PASS (×1,20) | **PASS (×1,245, limite ×1,25)** |
| GS-06 (comparatif) | NON CONCLUANT | NON CONCLUANT (redimensionnement 1080 × 700 ×1,51, bruit 0,62) |

**GS-05 : marge de 0,4 % au run 16**, intégré 111 Mo pour une référence de 89 Mo. La hausse de 20 Mo date du jalon HUD
et sa cause n'est pas établie : risque de bascule en ÉCHEC sur une prochaine mesure. Hypothèse, non mesurée : tampons
CoreGraphics des grands dégradés. Elle sera traitée avec DB2-12 : un essai de diagnostic sur macOS, sans la monture des
panneaux pleine page, départagera.

## 13. DB2-12 (2026-11-28, 21 h 49)

Option A retenue avec quatre clauses ([addendum](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §2) : réserve GS-01 limitée à
ENG-0, ENG-3 et ENG-8 (rendu à froid), GS-01 restant ÉCHEC ; borne **GS-01-ABS ≤ 33 ms** sur M3 physique, enregistrée
avant mesure (B2-07) ; sortie à R2-E. La série de redimensionnement GP-06 (×1,49 à ×1,51 aux runs 13, 14 et 16, non
concluante) entre dans la mesure M3. **Clause A-4** : l'origine de la hausse de 18 à 20 Mo du surcoût mémoire est à
établir sur macOS ; si elle est attribuée aux grandes montures, DB2-12 bascule sur l'option B.

### 13.1 Diagnostic mémoire de la clause A-4 (critère enregistré avant mesure)

Méthode : banc v3 avec un mode diagnostique optionnel (`SBD_GC01_DIAG_SKIP`), sans effet sur les séries par défaut. Il
est déclenché par le marqueur de commit `[gc01-diag-memoire]` dans `r2b2-evidence.yml`. Trois variantes du **même
binaire**, alternées trois fois sur la même VM, s'arrêtent après le relevé mémoire de l'éditeur ouvert :

- **témoin complet** : toutes les vues ;
- **sans ENG-0, ENG-3 et ENG-8** : les grandes montures ne sont jamais peintes ;
- **contrôle** : sans ENG-4, ENG-5 et ENG-6, trois autres vues ENGINEERING sans grande monture.

Écart = médiane du témoin − médiane de la variante (surcoût mémoire de l'éditeur, MiB). Outil :
`tools/gc01_diag_memoire.py`.

| Verdict | Condition | Effet |
|---|---|---|
| **ATTRIBUÉE** | écart sans 0/3/8 ≥ 10 MiB **et** (écart sans 0/3/8 − écart du contrôle) ≥ 8 MiB | DB2-12 bascule sur l'option B (approuvée d'avance) |
| **NON ATTRIBUÉE** | écart sans 0/3/8 < 5 MiB | DB2-12 = A maintenu ; cause recherchée ailleurs, GS-05 suivi |
| **PARTIELLE** | autres cas | A maintenu provisoirement ; rapport au propriétaire |

La hausse à expliquer est de 18 à 20 Mo. Le seuil de 10 MiB en représente plus de la moitié. Le contrôle écarte l'effet
du simple fait de peindre trois vues de moins.

### 13.2 Résultat du diagnostic (run 17, `83447d0`) et bascule sur B

Preuves : [macos/run17-83447d0/gc01-diag-memoire.txt](macos/run17-83447d0/gc01-diag-memoire.txt) et les résumés
`gc01-summary-diag-*.csv` du même dossier (GP-05, surcoût mémoire de l'éditeur, MiB).

| Variante (trois alternances) | Surcoût mémoire de l'éditeur (MiB) | Médiane |
|---|---|---|
| Témoin complet | 115,80 ; 110,61 ; 111,48 | 111,48 |
| Sans ENG-0, ENG-3 et ENG-8 | 68,02 ; 70,89 ; 64,36 | 68,02 |
| Contrôle : sans ENG-4, ENG-5 et ENG-6 | 108,33 ; 110,89 ; 112,36 | 110,89 |

Écart sans 0/3/8 : **43,47 MiB** ; écart du contrôle : 0,59 MiB. Verdict du critère enregistré : **ATTRIBUÉE**.
DB2-12 bascule sur l'option B, approuvée d'avance (clause A-4).

Limites de lecture :

- Le diagnostic mesure la mémoire retenue après le rendu de ces trois vues dans le code intégré. Il n'isole pas la
  monture du contenu des vues. L'écart (43 MiB) dépasse la hausse à expliquer (18 à 20 Mo par rapport à la référence) :
  ces vues coûtaient déjà de la mémoire en 0.4.1.
- Le mécanisme (par exemple une image intermédiaire des dégradés radiaux sur une grande surface) n'est pas établi.

Vérification de la bascule (commit de bascule, marqueur `[gc01-campagne]`, cinq alternances) : GS-01 dans le seuil sur
ENG-0, ENG-3 et ENG-8, et baisse du surcoût mémoire GS-05. Sinon, l'attribution est réfutée et le dossier revient au
propriétaire.

### 13.3 Vérification de la bascule : critère non atteint, dossier au propriétaire (2026-11-29)

Mesures : campagne du commit de bascule (run 19, `9b635eb`, cinq alternances), puis runs 21 (`c52b97b`) et 22
(`098c4b9`), deux alternances chacun. Comparaison avec l'option A : runs 16 (`b5552a5`) et 18 (`aac1d8a`). Rapport des
médianes ; DR = dépassement reproductible, NC = non concluant, S = dans le seuil.

| Série | Option A (runs 16 et 18) | Run 19 | Run 21 | Run 22 |
|---|---|---|---|---|
| ENG-8 à 100 % | ×6,25 et ×7,34 DR (49 à 53 ms) | ×1,74 NC (12,8 ms) | **×1,88 DR** (12,6 ms) | **×1,83 DR** (12,6 ms) |
| ENG-8 à 75 et 150 % | ×5,5 à ×6,5 DR | ×1,45 et ×1,46 NC | ×1,43 et ×1,50 NC | ×1,43 et ×1,64 NC |
| ENG-3, trois zooms | ×2,1 à ×3,2 DR | ×1,06 à ×1,26 NC | ×0,95 à ×1,39, S ou NC | ×0,97 à ×1,34 S |
| ENG-0, trois zooms | ×1,4 à ×2,3, DR à 75 et 100 % | ×1,38 à ×1,40 NC | ×1,01 à ×1,58, S ou NC | ×1,16 à ×1,74, **DR à 150 %** |
| GS-05, surcoût de l'éditeur | ×1,19 et ×1,24 (111 MiB) | ×1,06 (98,4 MiB) | ×1,05 (97,3 MiB) | ×1,01 (95,1 MiB) |
| Verdict GS-01 | ÉCHEC | NON CONCLUANT | ÉCHEC (une série) | ÉCHEC (deux séries) |

**Verdict du critère enregistré : non atteint.**

- La condition mémoire est remplie : GS-05 passe de ×1,24 à ×1,01–1,06.
- La condition GS-01 ne l'est pas : ENG-8 à 100 % reste en dépassement reproductible (×1,83 à ×1,88, runs 21 et 22) ;
  ENG-0 à 150 % l'est au run 22 (×1,74).

**Conséquence appliquée** : le dossier revient au propriétaire ([DB2-14](../B2-DECISIONS-PENDING.md)). Le critère n'est pas
requalifié après coup. Il ne prévoyait pas un résultat mixte, et sa formule « l'attribution est réfutée » ne décrit pas
la partie mémoire, où la baisse est nette. L'option B reste en place jusqu'à la décision : c'est l'état approuvé, et le
retour à A dégraderait les deux mesures.

**Origine du résidu ENG-8** (sondage local sous Linux, mode complet, 30 répétitions, code non versé) :

- En 0.4.1, ENG-8 affichait un simple texte (`juce::Label`), sans panneau. En intégré, c'est le HUD Diagnostic pleine page.
- Retirer le cadre plat seul ne change rien (10,1 et 10,6 ms à 100 %). Retirer les lignes fait gagner 1 à 3 ms. Retirer
  cadre, en-tête et lignes ramène ENG-8 à 7,5–7,8 ms, le niveau d'ENG-2.
- Le résidu vient donc du contenu du HUD Diagnostic dans son ensemble, sans primitive dominante, et non de la monture.
- L'hypothèse de l'option B (« PASS attendu, état du run 11 pour ces vues ») ne valait pas pour ENG-8 : au run 11, avant
  le jalon HUD, ENG-8 était encore le texte 0.4.1.

ENG-0 à 150 % est intermittent (×1,10 au run 21, ×1,38 au run 19, ×1,74 au run 22). Sa cause n'est pas isolée.

**Autres seuils du run 22.** Ce sont des seuils comparatifs :

- GS-02 : ÉCHEC selon l'outil v3 (×1,61) ; la campagne le classe NON CONCLUANT (garanti ×1,45).
- GS-06 : ÉCHEC, redimensionnement 1080 × 700 à ×1,95, reproductible sur 2 + 2 exécutions.

Les valeurs intégrées restent dans la plage des runs 16 à 21 : 32,4 ms pour le rafraîchissement dynamique (27 à 36 ms) et
40,1 ms pour le redimensionnement (30,6 à 41,9 ms). Les références du run 22 sont au bas de leur plage : 20,1 ms (20 à
23 ms) et 20,5 ms (21 à 29 ms).

**Coût propre de B2-04 (mesure locale).** Banc v3, mode complet, trois alternances sous Linux (rendu logiciel). Code final
de B2-03 (`b5552a5`) contre code de B2-04 (étapes 1 à 3, correction de l'audit) ; dossier
[linux-ab-b2-04/](linux-ab-b2-04/) :

| Série | Rapport des médianes | Classe |
|---|---|---|
| Rafraîchissement dynamique de PERFORMANCE (p95) | ×0,81 | Dans le seuil |
| Redimensionnements 1080 × 700 à 2560 × 1440 (p95) | ×0,90 à ×0,99 | Dans le seuil ou non concluant |
| Glisser d'un NEXUS (p95) | ×1,23 (1,3 → 1,6 ms) | Non concluant |
| Rendu complet, 42 vues × zooms | Aucun dépassement reproductible ; 37 dans le seuil | — |

B2-04 n'ajoute donc pas de coût mesurable au rafraîchissement ni au redimensionnement. Le glisser d'un NEXUS coûte
environ 0,3 ms de plus au p95, sans cause isolée, ce qui reste loin du seuil. Cette mesure ne remplace pas la VM macOS : les ÉCHEC GS-02 et GS-06 du
run 22 restent publiés tels quels. La campagne en cinq alternances du commit de mesure CE-B2-09 (marqueur
`[gc01-campagne]`) les réexamine sur le code final de B2-04.

### 13.4 Campagne sur le code final de B2-04 (run 24, cinq alternances) et suivi des runs 19 à 24

Campagne du commit de mesure CE-B2-09 (`7fc7d6d`, marqueur `[gc01-campagne]`) ; même code de production que `880df7b`.
Fichiers : `macos/run24-7fc7d6d/`.

| Seuil | Outil v3 (CI) | Analyse d'appariement (5 + 5 exécutions) |
|---|---|---|
| GS-01 | ÉCHEC (ENG-8 à 100 % ×1,83) | NON CONCLUANT : aucun dépassement reproductible ; ENG-8 à 100 % ×1,83, garanti ×1,44 |
| GS-02 (comparatif) | ÉCHEC (×1,52) | NON CONCLUANT (garanti ×1,18) |
| GS-05 | PASS (×1,04) | Dans le seuil |
| GS-06 (comparatif) | NON CONCLUANT (redimensionnement 1080 × 700 ×1,87) | NON CONCLUANT : aucun dépassement reproductible |
| GS-03 | PASS | — |
| GS-04, GS-07 | NON CONCLUANT (VM) | — |

Suivi sous l'option B (outil v3 ; rapport des médianes) :

| Run | Code | GS-01 (ENG-8 à 100 %) | GS-02 | GS-05 | GS-06 |
|---|---|---|---|---|---|
| 19 (5 alt.) | `9b635eb`, bascule | NC (×1,74) | NC ×1,54 | PASS ×1,06 | NC ×1,83 |
| 21 | `c52b97b`, D-5 | **ÉCHEC** (×1,88) | PASS ×1,36 | PASS ×1,05 | NC ×1,47 |
| 22 | `098c4b9`, M-1 | **ÉCHEC** (×1,83) | **ÉCHEC** ×1,61 | PASS ×1,01 | **ÉCHEC** ×1,95 |
| 23 | `880df7b`, correction de l'audit | NC (×1,10) | NC ×1,08 | PASS ×1,03 | **ÉCHEC** ×1,63 (glisser NEXUS) |
| 24 (5 alt.) | `7fc7d6d`, même code | **ÉCHEC** (×1,83) | **ÉCHEC** ×1,52 | PASS ×1,04 | NC ×1,87 |

Sous l'option A (runs 14 à 18), pour comparaison : GS-01 ×6,2 à ×7,7 ; GS-02 ×1,29 à ×1,47 ; GS-05 ×1,19 à ×1,245 ;
GS-06 ×1,43 à ×1,86.

Lecture :

- **GS-01** : le résidu d'ENG-8 se confirme, ×1,74 à ×1,88 dans quatre runs sur cinq (×1,10 au run 23, aux références
  lentes), soit 10,7 à 12,8 ms contre environ 6 à 7 ms en 0.4.1. Il est reproductible dans deux runs sur cinq. DB2-14 est
  maintenue.
- **GS-02** (rafraîchissement dynamique de PERFORMANCE) oscille autour de la limite, de ×1,08 à ×1,61. Il est en ÉCHEC v3
  aux runs 22 et 24, sans dépassement reproductible dans aucune campagne. Il était déjà de ×1,29 à ×1,47 sous B2-03.
  L'A/B local ne montre aucun coût ajouté par B2-04 (×0,81). Point de vigilance : la mesure sur M3 physique (B2-07),
  relative et absolue (CE-B2-10 : exigences indépendantes), tranchera. Si elle confirme le dépassement relatif, un
  arbitrage sera soumis.
- **GS-06** : redimensionnement 1080 × 700 de ×1,19 à ×1,95, glisser NEXUS de ×1,16 à ×1,83. Un seul dépassement
  reproductible (run 22, deux alternances). Même traitement que GS-02.
- **GS-05** reste bas : ×1,01 à ×1,06.

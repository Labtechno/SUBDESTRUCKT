# ARCH-UI-04-R2-B2 — critères d'acceptation (enregistrés avant mesure)

Les critères sont enregistrés **avant toute mesure** ; ils ne pourront pas être abaissés après mesure (règle du tracker
§3, INV-09). Un critère non exécuté reste NON EXÉCUTÉ, jamais PASS.

**Compatibilité des identifiants.** Le préfixe `INT-` n'existe nulle part dans le dépôt : vérifié sur `docs/`, `tests/`
et `lab/` au SHA `73b633b`. Chaque critère INT regroupe des critères de la matrice R2
([`../R2-ACCEPTANCE-MATRIX.md`](../R2-ACCEPTANCE-MATRIX.md)) ou des tests existants, qui restent la référence de mesure.
INT-19 à INT-21 complètent la liste proposée par la mission (§9).

**Nature** :

- **O** : obligatoire ;
- **SC** : seuil candidat, à confirmer par le propriétaire avant la mesure (DB2-07) ;
- **F** : mesure et conclusion.

**Vérification** :

- **AUTO** : automatique ;
- **PHYS** : recette physique ;
- **SUBJ** : validation du propriétaire ;
- **AUDIT** : contrôle documentaire.

| ID | Critère | Critères et tests rattachés | Nature | Vérif. | Plateforme de preuve |
|---|---|---|---|---|---|
| INT-01 | DSP FINAL LOCK intact | INV-01 (`git diff d2d08ac -- source/` vide, REG-01 et goldens identiques), INV-13 | O | AUTO | CI macOS |
| INT-02 | Design System R1 intégré sans dérive artistique | DS-01, DS-02, DS-05 ; **VIS-01** : rendu d'un composant de production et rendu du peintre partagé identiques au pixel près, à taille et état égaux ; non-régression du laboratoire contre les captures R1 publiées ; planches de production comparées aux planches R1 (SUBJ) | O + SUBJ | AUTO + SUBJ | macOS (référence), Windows (comparatif) |
| INT-03 | Identifiants stables et contrats de paramètres préservés | INV-02 (`expected_param_ids.txt`, noms hôtes), INV-07 (UI04-COV 703/703), NAM-10 (537 options), `tests/host/expected_vst3_param_ids.txt` inchangé | O | AUTO | CI macOS |
| INT-04 | Interactions et gestes hôte conformes | NX-05, NX-06, PL-06 (selon DB2-02), INV-06 ; BE-01 à BE-05 pour chaque famille modifiée ; UI04-KEY, UI04-BIND | O | AUTO | CI macOS + Windows local |
| INT-05 | PB-01 reproduit et traité selon OD-10 | Preuve de reproduction sur 0.4.1 publiée **avant** la correction ; puis BE-01 à BE-04 PASS (profondeur maximale 1) et valeur finale égale au défaut | O | AUTO | CI macOS |
| INT-06 | PB-02 reproduit ou état documenté, traitement rattaché au bon lot | Résultats PB-02a à PB-02e sur 0.4.1 : REPRODUIT, NON REPRODUIT ou BLOCKED, avec justification ; aucune correction du Core (R2-C) ni des éditeurs d'enveloppe (R2-D) en B2 ; ED-01 sans crash | O | AUTO + AUDIT | CI macOS |
| INT-07 | Nomenclature R1 appliquée dans le périmètre | NAM-02, NAM-03 (table ↔ composants, bijection), NAM-05, NAM-06, NAM-07 (lu selon LAB-A08), NAM-09, NAM-11, NAM-12, NAM-13 ; NAM-01 selon DB2-03 | O | AUTO | macOS |
| INT-08 | Repères critiques conformes à OD-06 | NX-11, ZM-01 : 26 repères ≥ 9 px écran à 75 %, mesurés dans la disposition de production ; NAM-08 ; aucune occurrence à gabarit inconnu déclarée PASS ; `Z · CROSS LVL` traité selon EC-13 | O | AUTO | macOS (référence), Windows |
| INT-09 | Accessibilité AX-01 vérifiée | AX-01 : nom complet et valeur formatée exposés pour 703/703 ; AX-03 ; NX-08 ; contrôle par l'API d'accessibilité de JUCE (AUTO) puis lecture VoiceOver (PHYS) | O | AUTO + PHYS | macOS |
| INT-10 | Télémétrie fidèle aux données disponibles | INV-11, CD-01 à CD-08, TEL-05, TEL-06 ; EC-01 et EC-02 corrigés ; aucune donnée de classe C ou D (TEL-03) ; état d'indisponibilité explicite quand la donnée manque | O | AUTO + AUDIT | macOS |
| INT-11 | PANIC conforme visuellement et fonctionnellement | NC-03, UI04-PANIC ; contraste du libellé carbone ≥ 4,5:1 sur la surface rendue en production (4 états, 3 zooms) ; isolement et visibilité inchangés | O | AUTO + PHYS | macOS |
| INT-12 | Performances graphiques mesurées | GC-01 selon [B2-GRAPHICS-PERFORMANCE-PROTOCOL.md](B2-GRAPHICS-PERFORMANCE-PROTOCOL.md) ; comparaison avec 0.4.1 ; seuils candidats confirmés avant mesure (DB2-07) | F + SC | AUTO (+ PHYS) | macOS VM (non certifiant) ; machine physique selon DB2-01 |
| INT-13 | Sauvegarde, restauration et automation sans régression démontrée | SV-01, INV-03, UI04-STATE, UI04-AUTO, NX-12, UR-01 | O | AUTO + PHYS | macOS |
| INT-14 | Tests historiques et nouveaux tests conformes | INV-04 (suite TA), INV-09 (`known_failures.txt` inchangé) ; barrière `tools/check_results.sh` ; migrations OD-01 sans affaiblissement (règles ID-06 et ID-07) | O | AUTO + AUDIT | CI macOS |
| INT-15 | CI de production verte | `arch-g4.yml` SUCCESS sur le SHA final (build, cœur, wrapper, hôte, pluginval rigueur 10, RTSan, paquets) | O | AUTO | CI macOS |
| INT-16 | Périmètre des travaux respecté | Aucun fichier de `source/` modifié ; aucun travail R2-C, D, E, ARCH-UI-05 ou 06 ; aucune réorganisation spatiale ; liste des fichiers modifiés comparée à la liste prévue (dossier §10) | O | AUDIT | — |
| INT-17 | Preuves et documentation publiées | Livrables du §10 de la mission, SHA distant vérifié, dépôt propre | O | AUDIT | — |
| INT-18 | Réserves de recette physique conservées | Recette physique (Reason 14, Mac de recette) NON EXÉCUTÉE tant qu'elle n'est pas faite ; VM ≠ machine physique ; Windows ≠ cible | O | AUDIT | — |
| INT-19 | Zooms et redimensionnement | ZM-01 (75, 100 et 150 % dans les trois espaces) ; UI04-CLIP ; RS-01 pour les familles modifiées (geste conservé ou proprement refermé) | O | AUTO | macOS |
| INT-20 | Laboratoire opérationnel | LAB-G01 à LAB-G15 PASS ; NEXUS et PLASMA identiques aux captures B1 ; planches R1 identiques au pixel près aux captures R1 publiées (si TB2-02 est retenu) ; outils de nomenclature `--check` | O | AUTO | macOS (CI du laboratoire) |
| INT-21 | Undo/Redo et instances multiples | UR-01, UI04-UNDO (une édition = une transaction, y compris le défaut au double-clic après PB-01), MI-01, UI04-MULTI ; aucun cache statique mutable dans les peintres | O | AUTO | macOS |

## Seuils de non-régression typographique

- **NAM-08** : largeur mesurée ≤ budget, sinon deux lignes admises ; corps ≥ 9,5 px.
- **Marge d'alerte** : moins de 8 px (`OK_MARGE<8` de PT-02). Une marge sous ce seuil est une réserve documentée, pas un
  PASS sans commentaire.
- **Budget inconnu** : une occurrence sans budget connu dans la disposition finale reste INDÉTERMINÉE, rattachée à son lot.

## Addendum B2-00 (2026-11-28, après GO)

Critères amendés (INT-02, INT-04 à INT-07, INT-10, INT-12, INT-18) et nouveau critère PLAS-G : voir [B2-00-ADDENDUM.md](B2-00-ADDENDUM.md), qui prime sur ce document pour les points qu'il traite.

Les seuils SC du protocole GC-01 sont désormais **définitifs** (GS-01 à GS-07, addendum §4).

## Addendum DB2-08 (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| PLAS-Z | Contrat de zone active des PLASMA (DB2-08) : PB-J1 (OUT GAIN reste à 0 dB), PB-J2 et PB-J3 (BALANCE reste à 0,5), PB-01c (saisie sans saut) en **assertions** ; frontières de zone, glisser commencé hors canal (aucune écriture, aucun geste hôte), glisser commencé dans le canal (historique), clic absolu aux extrémités, prise en main sans saut, focus, aucune écriture, aucun geste ni transaction Undo parasites ; PLASMA vertical et horizontal, STANDARD et COMPACT dans le périmètre ; zooms 75, 100 et 150 % ; aucune régression NEXUS | O | AUTO |
| PB01E-FIX | PB-01e en assertion après correction : profondeur max 1, appariement, aucun résidu, transactions Undo cohérentes, automation préservée, aucune régression des autres interactions (NEXUS et PLASMA) | O | AUTO |
| EC19-DEC | DB2-09 tranché avant la clôture de R2-B2 | O | AUDIT |

## Addendum B2-03 (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| EC19-FIX | PLASMA : double-clic dans le canal = position absolue sans retour au défaut ; assertions et scénarios de `B2-00-ADDENDUM-B2-03.md` §4 | O | AUTO |
| MIDI-CC | Indicateur MIDI Learn conservé sur les NEXUS (CE-B2-08), sans masquer BASE, EFF, les marques ni les états ; XL, S et Micro ; trois zooms | O | AUTO + SUBJ |
| AUDIO-UI | CE-B2-06 : aucun timer d'interface actif éditeur fermé ; aucune croissance après réouvertures répétées ; instances multiples ; destruction de l'éditeur sans geste résiduel | O | AUTO |

EC19-DEC est **satisfait** par DB2-09 = B.

## Addendum B2-03.1 NEXUS (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| PB01E-FIX | PB-01e et PB-01f : profondeur maximale 1, aucun geste ouvert après relâchement ou destruction, 2 transactions Undo | O | AUTO |
| NX-CC | Indicateur MIDI Learn : aucun pixel modifié hors de sa zone, aucun pixel déjà dessiné recouvert, Micro masqué, infobulle toujours renseignée, contraste ≥ 4,5:1 (MIDI-CC) | O | AUTO |
| NX-ROUTES | Marques de route issues de la configuration publiée (révision), sans lecture du fil audio | O | AUTO |
| NX-GEOM | Géométrie du composant = géométrie du peintre ; saisie sur la fenêtre de valeur sans écriture préalable ; double-clic sur le bouton = défaut | O | AUTO |
| VIS-01 | Étape 2 de CE-B2-03 : contrôles hors substitution identiques ; aucun cas DIFFERENTE (statuts §Étape 2 de `VIS/README.md`) | O | AUTO (Windows, macOS) |

## Addendum B2-03.2 et B2-03.3 (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| PLAS-G | Gabarit PLASMA par surface utile, invariants R1 ; blocages avec raison publiée (CE-B2-02) | O | AUTO |
| NC-G | NEURAL CELL en R1 si le libellé tient sur la ligne du gabarit et la hauteur ≥ 24 ; sinon rendu 0.4.1 avec raison publiée ; aucun libellé tronqué | O | AUTO |
| NC-STATES | États de production distincts au rendu R1 et portés par le texte | O | AUTO |

## Addendum B2-03.4 SYNAPTIC (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| TRK-G | SYNAPTIC TRACK et onglets en R1 dans leur mode historique si aucun texte n'est tronqué ; sinon rendu 0.4.1 avec raison publiée | O | AUTO |
| TRK-MAP | Segment cliqué (dispatch réel) = index hôte = index affiché, pour tous les segments, extrémités comprises, aux zooms 75, 100 et 150 % ; Origine et Fin ; gestes appariés | O | AUTO |
| TRK-TABS | Onglet cliqué = onglet activé | O | AUTO |

## Addendum B2-03.5 HUD (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| HUD-SRC | Afficheurs HUD de production : données publiées (jamais DEMO DATA), titre et source présents, nature par variante | O | AUTO |
| EC01-EC02-FIX | Source de l'oscilloscope = sortie finale ; spectre INDICATIVE avec bande indiquée | O | AUTO |
| EC03-FIX | Canal OUT GAIN sans mesure ; PEAK (MEAS) dans la même plaque, égal à la télémétrie | O | AUTO |
| HUD-DATA | PEAK, Autonomy et Diagnostic conformes à la télémétrie publiée | O | AUTO |
| HUD-REPAINT | Aucune invalidation sans changement de données | O | AUTO |
| MON-SEL | Sélecteur du moniteur en segments, sans écriture | O | AUTO |

## Addendum B2-03.6 PANIC (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| PANIC-CON | Contraste du libellé carbone ≥ 4,5:1 sur la surface rendue de la touche de production : états normal, survol, pression et focus ; échelles 0,75 à 2 | O | AUTO |
| PANIC-SAFE | Un clic = un Panic ; aucune activation par survol, molette ou appui relâché hors de la touche ; touche identifiable | O | AUTO |

## Addendum consolidation B2-03 et préparation B2-04 (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| COV-R1 | Couverture R1 mesurée selon les six dimensions de CE-B2-09, avant / après B2-04, par famille, espace, zoom et configuration ; dénominateurs inchangés sauf justification (mesure : `tests/wrapper/CoverageTests.cpp` ; dénominateurs publiés : `B2-04/B2-04-COVERAGE-DENOMINATORS.csv`) | O | AUTO + DOC |
| MIDI-COV | Couverture MIDI Learn XL / S / Micro après B2-04 : paramètres compatibles, associés, occurrences affichables, chemins secondaires seuls | O | AUTO |
| NC-COV | Couverture NeuralCell et ActionCell après B2-04, blocages par libellé, hauteur, largeur et autres contraintes | O | AUTO |
| HUD-STRUCT | Conformité structurelle de chaque variante HUD intégrée aux références R1 (CE-B2-11), quatre dimensions rapportées séparément | O | AUTO + DOC |
| EVID-RUN | Un dossier par campagne, identification complète ; aucun workflow ne réécrit un dossier existant | O | AUTO (workflows) |
| GC-STAT | Statuts PASS, ÉCHEC, NON CONCLUANT, NON EXÉCUTÉ ; parties relative et absolue évaluées indépendamment | O | DOC |
| CL-01 à CL-09 | Critères de clôture B2-03 ([B2-00-ADDENDUM-B2-04.md](B2-00-ADDENDUM-B2-04.md) §8) | O | DOC |

NX-CC, NC-G et NC-STATES sont des tests permanents (DB2-10, DB2-11).

## Addendum CE-B2-11 : preuves structurelles HUD (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| HUD-STRUCT | VIS-01, planches historiques 05a et 05b : chaque variante HUD intégrée (Numeric, Scope, Spectrum, Meter, Autonomy, Diagnostic), rendue par le composant de production avec les mêmes données de démonstration (banc isolé), est identique au pixel près à la référence R1 hors de la seule rangée de pastilles de l'en-tête (DEMO DATA, jamais affichée en production) | O | AUTO |
| HUD-CTX | Chaque afficheur HUD de production visible, rendu dans l'éditeur réel aux zooms 75, 100 et 150 %, est identique pixel pour pixel à son rendu propre sur toute sa surface opaque, et entièrement dans la fenêtre | O | AUTO |

## Addendum DB2-12 et application B2-04 (2026-11-28, enregistré avant mesure)

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| GS-01-ABS | Sur M3 physique : rendu complet de ENG-0, ENG-3 et ENG-8 à 75, 100 et 150 %, méthode GP-01 (banc v3, échelle 2), médiane ≤ 33 ms (DB2-12, clause A-2) | O | PHYS (B2-07) |
| P1-APPLY | Chaque occurrence P1 (324) affiche son libellé validé ; aucune occurrence P2/P3 ne change à cette étape ; noms hôtes, StableID, valeurs et indices d'options inchangés | O | AUTO |
| B204-APPLY | Après application : chaque occurrence affiche le libellé validé par D-1 à D-8, avec les amendements de l'addendum (§4) ; table générée ↔ composants en bijection (NAM-03) ; aucun libellé tronqué (UI04-CLIP, NAM-08) | O | AUTO |
| Z-NAMES | Les 16 options de type Z affichent leur nom complet (HARMONIC FOLD… PHASE SCATTER), mesuré dans le gabarit de production ; sinon arrêt ciblé, sans abréviation ni réduction | O | AUTO |
| M1-APPLY | Les 211 littéraux de M-1 sont remplacés par leur proposition validée, avec les deux harmonisations ; aucun littéral français affiché hors exceptions documentées ; les tests qui vérifient une chaîne sont mis à jour sans changement de critère | O | AUTO + AUDIT |

## Addendum B2-05 : interactions, accessibilité et textes du moteur (2026-11-29, enregistré avant mesure)

Périmètre : [B2-00-DOSSIER.md](B2-00-DOSSIER.md) (B2-05 : AX-01, AX-03, focus, clavier, menus, automation, fermeture et
redimensionnement pendant un geste), EC-11, EC-29 = A (addendum B2-04-APPLICATION §8), harmonisation des deux-points
(rapport M-1 §3.1). Hors périmètre : PB-02a (Core, R2-C) et PB-02d (enveloppe, R2-D), réorganisation des écrans, AX-02
(lots C et E).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| AX-01 | Pour 703 / 703 StableID, une commande liée visible (exploration d'UI04-COV) expose un gestionnaire d'accessibilité non ignoré : titre = nom du registre ; rôle slider (continu), comboBox (liste) ou toggleButton (booléen) ; valeur : continu et liste → `getCurrentValueAsString()` égale au texte affiché (format D-5 avec unité, ou libellé d'option peint), non vide ; booléen → état cochable conforme à la valeur Base | O | AUTO (+ PHYS : VoiceOver, recette) |
| AX-03 | Équivalent clavier pour les actions des familles intégrées : chaque occurrence visible de NEXUS, PLASMA, SYNAPTIC, NEURAL CELL, ActionCell, PANIC, onglets et sélecteur du moniteur accepte le focus clavier, et l'effet de sa touche est vérifié sur chaque famille (flèches, Début / Fin, Suppr = défaut, Entrée = saisie ou liste, Espace / Entrée = action). Surfaces au pointeur seul (Core, éditeurs d'enveloppe et de courbe, réseaux, éditeur de banque) : alternative clavier recensée, ou blocage publié avec son lot | O | AUTO + DOC |
| AX-MENU | Le menu contextuel des NEXUS, PLASMA et SYNAPTIC s'ouvre au clavier (Maj + F10), avec les mêmes entrées qu'au clic droit | O | AUTO |
| NX-08 | Focus clavier visible : pour chaque famille focalisable, le rendu avec focus diffère du rendu sans focus (zooms 100 et 150 %) | O | AUTO + SUBJ |
| RS-01 | Fermeture de l'éditeur et redimensionnement pendant un glisser NEXUS et PLASMA : gestes hôte appariés (aucun geste ouvert), édition suivante = une transaction Undo, aucun plantage | O | AUTO |
| ENG-TEXT | EC-29 = A : chaque littéral des fichiers du moteur et du processeur qui alimentent l'interface (messages d'état, erreurs, sources d'autorisation, journal TA, états des liaisons) est inventorié (`B2-05-ENGINE-TEXT.csv`) ; affiché par l'interface, il est traduit (aucun mot français selon l'audit M1-APPLY) ; aucun fichier de `source/` ni de `plugin/` modifié | O | AUTO |
| MICRO-COLON | Aucun littéral anglais de `ui/` ne garde l'espace française avant le deux-points (hors clés de recherche et `DiagnosticEditor`) | O | AUTO |
| UI04-AUTO, UI04-KEY, UI04-BIND, INT-13 | Sans régression | O | AUTO |

## Addendum B2-06 : intégrité de la télémétrie (2026-11-29, enregistré avant mesure)

Périmètre : [B2-00-DOSSIER.md](B2-00-DOSSIER.md) (B2-06 : EC-01, EC-02, inventaire INV-11, TEL-05), INT-10, CD-01 à
CD-08, TEL-01, TEL-03, TEL-05, TEL-06 ([R2-TELEMETRY-FEASIBILITY.md](../R2-TELEMETRY-FEASIBILITY.md)). Aucune
modification de `source/` ni de `plugin/` : toute dérivation est faite côté interface (classe B). Hors périmètre :
Reactive Signal Flow et modes OFF / REACTIVE / IMMERSIVE (R2-G, OD-07), TEL-04 et TEL-07 à TEL-09 (R2-G), éditeur de
diagnostic hors produit (`DiagnosticEditor`, jamais créé par le plugin).

Distinction retenue : une **mesure** (crête, oscilloscope, spectre, charge CPU) décrit le signal du dernier bloc ; un
**état** (valeurs Effective, autorisation, transport, compteurs cumulés) décrit le moteur. Quand aucun bloc audio n'est
traité, une mesure n'est plus courante et n'est pas montrée comme telle ; un état reste la dernière valeur publiée,
qui est l'état réel du moteur.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| TEL-INV | INV-11, CD-01, TEL-01, TEL-03 : chaque lecture d'un champ de `Telemetry` dans `ui/` (relevé automatique des fichiers de production) figure dans `B2-06/B2-06-TELEMETRY-INVENTORY.csv` avec sa donnée T-xx, sa classe, son afficheur et la source affichée ; aucune ligne de l'inventaire sans lecture (aucune entrée orpheline dans les deux sens) ; classes A ou B seulement ; aucun accès de l'interface à une donnée C ou D (`testEnvStage`, phase des LFO, `autonomousActive`, `frozen`, accesseurs `test*` du moteur) | O | AUTO + AUDIT |
| TEL-SRC | CD-01, CD-02, TEL-06 : chaque afficheur de production qui montre une donnée du moteur (HUD PEAK, Autonomy, Diagnostic, oscilloscope, spectre, XY, réseau, ordre Z, barre) affiche une source non vide ; l'oscilloscope, le spectre, l'afficheur PEAK et la crête de la barre nomment le point de prélèvement (sortie finale) ; la source correspond à l'inventaire | O | AUTO |
| TEL-AVAIL | INT-10 : avant tout bloc audio, et après au moins 1 s sans bloc traité (30 lectures à 30 Hz), la crête (barre et PEAK), l'oscilloscope, le spectre et la charge CPU affichent un état d'indisponibilité explicite, sans valeur numérique, sans trace et sans fréquence d'échantillonnage inventée ; l'Inspector n'affiche pas « non modulé » quand aucun bloc n'a été publié ; dès qu'un bloc est traité, les valeurs reviennent égales à la télémétrie | O | AUTO |
| TEL-STATES | TEL-05 : transport arrêté, autonomie suspendue et silence en sortie sont affichés sur trois lignes distinctes de l'afficheur Autonomy ; pour les 8 combinaisons (transport arrêté ou non, exécution autorisée ou non, crête nulle ou non), chaque ligne ne dépend que de sa propre donnée (transport : `transportState` ; exécution : autorisation ; sortie : crête mesurée) ; un signal transport arrêté est affiché comme signal | O | AUTO + SUBJ |
| TEL-PEAK | CD-05 : maintien de crête calculé par l'interface ; la lecture de crête (barre et PEAK) n'est rouge qu'au-delà de 0 dBFS, quel que soit l'état des compteurs de sûreté (ELP compris) | O | AUTO |
| TEL-CD | CD-03 : aucune primitive de trame, balayage, grain ou rémanence dans les peintres HUD (audit du code ; jugement visuel : propriétaire) ; CD-04 : le Core porte la mention STATIC PREVIEW et l'inventaire ne contient aucune donnée B approximative (aucune mention ESTIMATE requise en B2) ; CD-06 : spectre INDICATIVE avec sa bande, aucune bande affichée quand la fréquence hôte est inconnue ; CD-07 : aucun curseur ni niveau d'étape d'enveloppe dans l'interface ; CD-08 : l'ordre Z signale la restriction inter-domaines non arbitrée quand A et B sont de domaines différents | O | AUTO + AUDIT (+ SUBJ CD-03) |
| HUD-SRC, HUD-DATA, HUD-REPAINT, EC01-EC02-FIX, EC03-FIX, GC-01 | Sans régression ; aucune invalidation périodique ajoutée par les états d'indisponibilité (repeint seulement au changement d'état) | O | AUTO |

Libellés nouveaux (états d'indisponibilité et de sortie) : hors du référentiel validé ; proposés en B2-06 et soumis à la
validation du propriétaire, sans être présentés comme validés.

## Addendum B2-07 : performances (2026-11-29, enregistré avant mesure)

Périmètre : [B2-00-DOSSIER.md](B2-00-DOSSIER.md) (B2-07 : mesures GC-01 au point 4 du protocole, rapport de
performances), seuils définitifs GS-01 à GS-07 ([B2-00-ADDENDUM.md](B2-00-ADDENDUM.md) §4), CE-B2-06, CE-B2-07,
CE-B2-10, clause A-2 de DB2-12 (GS-01-ABS), DB2-14, INT-11 et INT-13 (partie physique). Seuils inchangés. Le banc reste
la version v3 (`tests/perf/Gc01Bench.cpp`) et la référence logicielle `0517426` reste figée : CE-B2-07 autorise un
thread audio temps réel, mais tout changement de banc impose une nouvelle méthodologie complète ; il n'est pas fait en
B2-07 (la VM ne certifie pas, la mesure qui certifie est celle du M3).

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| PERF-FINAL | Campagne VM de l'état final (code de B2-06, banc v3) en cinq alternances (CE-B2-10) : statuts GS-01 à GS-07 publiés, verdicts v3 et appariement ; aucun dépassement **reproductible** de GS-01 hors réserve DB2-14 (ENG-0, ENG-3, ENG-8), ni de GS-06 ; sinon analyse par famille et décision du propriétaire. Les statuts VM restent comparatifs (aucun reclassement en PASS au motif de la VM) | O | AUTO (VM) |
| PERF-KIT | Kit M3 fourni (`tools/m3/`) : un script reproduit sur la machine du propriétaire la méthode de la CI (même banc, référence `0517426`, contrôle A/A sur la machine, cinq alternances, outils v3) et évalue les parties absolues : GS-01-ABS (ENG-0, ENG-3, ENG-8 à 75, 100 et 150 %, médiane ≤ 33 ms), GS-02 (p95 ≤ 11,1 ms), GS-06 (p95 ≤ 16,7 ms) ; il produit une archive unique ; essai à blanc réussi sous Linux | O | AUTO (essai) |
| PERF-M3 | Exécution du kit sur un M3 de base physique (DB2-01) : GS-01 à GS-07 relatifs et parties absolues | O | PHYS (NON EXÉCUTÉ tant que l'archive n'est pas fournie) |
| PERF-ROB | CE-B2-06 : chaque point (contention entre threads, timers résiduels, rappels asynchrones, ressources graphiques persistantes, synchronisations, allocations, destruction de l'éditeur, instances multiples, réouvertures répétées) est relié à une preuve automatique existante ou nouvelle ; un point sans preuve est déclaré NON CONCLUANT | O | AUTO + AUDIT |
| RECETTE-PHYS | Liste de recette physique fournie (Reason 14 : charge CPU éditeur ouvert puis fermé, fluidité perçue, Retina 75 / 100 / 150 %, PANIC et sauvegarde / restauration pour INT-11 et INT-13, VoiceOver pour EC-11) | O | PHYS |

## Addendum B2-08 : validation finale et clôture de R2-B2 (2026-11-29, enregistré avant mesure)

Périmètre : [B2-00-DOSSIER.md](B2-00-DOSSIER.md) (B2-08 : validation finale, captures de production, non-régression,
clôture ; version selon DB2-04), critères INT-01 à INT-21 (tableau ci-dessus), DB2-16 (mesure M3 abandonnée). Point de
départ de R2-B2 : `73b633b` (audit R2-B2-00). Aucun changement de code prévu ; tout écart trouvé est enregistré.

| ID | Critère | Nature | Vérif. |
|---|---|---|---|
| FIN-INT | Chaque critère INT-01 à INT-21 a un statut (PASS, PASS avec réserve, NON EXÉCUTÉ, réserve acceptée) et une preuve datée sur l'état final (runs de CI cités) ; aucun ÉCHEC sans décision du propriétaire | O | AUDIT |
| FIN-CAP | Captures de production de l'état final versées par la CI macOS (MainEditor réel : PERFORMANCE, SOUND DESIGN, outils ENGINEERING) | O | AUTO |
| FIN-NR | Sur l'état final : CI de production SUCCESS (build, cœur sous RTSan, wrapper, hôte, pluginval rigueur 10, paquets) ; barrière de preuves macOS PASS ; `tests/known_failures.txt` inchangé depuis `73b633b` ; `tests/expected_results.txt` : ajouts seulement | O | AUTO |
| FIN-SCOPE | INT-16 : liste complète des fichiers modifiés depuis `73b633b` publiée ; aucun dans `source/`, `plugin/`, `tests/core/`, listes d'identifiants, `packaging/`, `manual/`, `arch-g4.yml`, `arch-g3.yml` | O | AUTO + AUDIT |
| FIN-RES | Registre consolidé des réserves ouvertes, chacune affectée à un lot (R2-C à R2-H, ARCH-UI-05) ou à « avant toute distribution » | O | DOC |
| FIN-VER | DB2-04 : passage à 0.5.0 préparé (fichiers concernés et effets listés), **non appliqué** ; autorisation demandée au propriétaire | O | DOC |

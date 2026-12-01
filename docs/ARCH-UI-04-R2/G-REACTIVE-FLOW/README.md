# ARCH-UI-04-R2-G — Reactive Signal Flow (DA-A15)

Lot ouvert le 2026-12-01 sur l'ordre du propriétaire (« Go »), après la clôture de R2-F et sa revue courte des
réserves (`../F-NEURAL-NETWORK/R2-F-CLOSURE-REPORT.md`). Spécification : [R2-TELEMETRY-FEASIBILITY.md](../R2-TELEMETRY-FEASIBILITY.md)
(classes A à D, TEL-01 à TEL-09, modes §5) ; matrice d'acceptation : TEL-01 à TEL-09 et CD-04 (lot G) ; prototype PT-04
(coût de la réactivité, TEL-08) ; direction artistique : « lueurs proportionnelles aux seules données publiées »
(`../ART-DIRECTION/README.md`). Règles de méthode inchangées : protocole et critères enregistrés **avant** mesure ; état
« avant » publié ; rendus nouveaux « proposés » jusqu'à validation du propriétaire sur capture macOS ; erreurs de
méthode déclarées ; **campagne GC-01 lue à chaque run macOS** ; `source/` et `plugin/` inchangés (DSP FINAL LOCK) ;
aucune donnée de classe C ou D (TEL-03).

Ce que le flux peut montrer sans toucher au moteur (spécification §6) : activité des sources de modulation, valeurs
Effective, profondeur effective des routes, transitions de topologie, états d'autorisation et sortie mesurée. Ce qu'il
ne peut pas montrer : niveau de signal par route, par opérateur ou par chaîne, étapes d'enveloppe, phase des LFO. Ces
lacunes ne sont pas comblées par simulation.

## Décisions du propriétaire

| Date | Question | Réponse (case cochée) |
|---|---|---|
| 2026-12-01 (ouverture) | OD-07 : réglage de la réactivité du flux | **« OFF et REACTIVE »** (recommandation de R2-A) : pas de mode IMMERSIVE, donc aucune estimation affichée (ESTIMATE sans objet dans le flux) |
| 2026-12-01 (ouverture) | OD-07 : mode au premier lancement | **« REACTIVE »** |
| 2026-12-01 (ouverture) | OD-07 : mémoire du choix (jamais dans le preset) | **« Préférence de l'ordinateur »** : même choix pour toutes les instances et tous les projets, comme le profil MIDI Learn |
| 2026-12-01 (G-02, captures macOS du run 91) | Forme du nouveau SIGNAL FLOW (124 px au lieu de 64, colonnes 60 px plus courtes) | **« Oui, je valide »** |
| 2026-12-01 (G-02) | Périmètre du mode OFF | **« Flux, réseaux et repères Effective »** : groupes 1 et 2 arrêtés ; mesures et états toujours vivants (groupe 3) |
| 2026-12-01 (G-02) | Emplacement de l'interrupteur REACTIVE / OFF | **« ENGINEERING › DIAGNOSTICS »** : la barre du haut reste inchangée |
| 2026-12-01 (G-03, captures macOS du run 94) | SIGNAL FLOW de production, mode OFF et interrupteur de DIAGNOSTICS | **« Oui, je valide »** |
| 2026-12-01 (G-03, GC-01 des runs 92 à 94) | Réserve ENG-2 de R2-F (outil MODULATION, vue NEURAL, ×1,5 à ×1,75 la référence) | **« Le corriger dans R2-G »** : vue NEURAL gardée en image tant qu'elle ne change pas, mesurée avant et après (G-03c) |
| 2026-12-01 (G-03c, résultats macOS du run 95) | Suite de la réserve ENG-2 après l'échec de RG-ENG2 (gain de 13 à 19 % au lieu de 25 %, mémoire ×1,73) | **« Garder ENG-2 en réserve »** : image retirée (mémoire revenue), lenteur de la page MODULATION notée en réserve, à vérifier sur le Mac du propriétaire à la recette |
| 2026-12-01 (G-04, après la campagne finale du run 97) | Clôture de R2-G, réserves nommées (MODULATION, 2 ms par image du réseau, mémoire ×1,27, 1080 × 700, DIAGNOSTICS, aucune mesure physique) | **« Oui, on clôt »** : lot clos ([rapport](R2-G-CLOSURE-REPORT.md)) |

## Plan

| Étape | Objet | État |
|---|---|---|
| G-01 | État des lieux mesuré de la réactivité actuelle : ce qui se redessine quand le son joue, au repos, éditeur masqué ; coût d'un rafraîchissement (protocole ci-dessous) | Fait (protocole `22ad531`, test `bd4749b` ; Linux ; macOS run 90) |
| G-02 | Maquettes du flux réactif (le SIGNAL FLOW de SOUND DESIGN › PROCESS, aujourd'hui un texte) et périmètre exact des modes OFF / REACTIVE ; PT-04, coût de la réactivité (TEL-08) ; validation du propriétaire sur captures macOS | Fait (protocole `304cf75`, test `a3e086c` ; Linux ; macOS run 91 ; validé par le propriétaire le 2026-12-01) |
| G-03 | Production : préférence OFF / REACTIVE (ordinateur, REACTIVE par défaut, hors preset), arrêt des animations éditeur masqué (TEL-04), flux réactif, point de prélèvement affiché (TEL-06) ; G-03c : correction de la réserve ENG-2 (décision du propriétaire) | G-03a et G-03b faits et validés par le propriétaire (runs 92 à 94) ; G-03c : RG-ENG2 en échec sous macOS (run 95), image retirée, ENG-2 gardée en réserve (décision du propriétaire) |
| G-04 | Recette TEL-01 à TEL-09 et CD-04 ; AddressSanitizer d'un seul tenant ; campagne GC-01 finale ; revue courte des réserves ; clôture | Fait : recette PASS, AddressSanitizer 0 erreur, campagne finale du run 97 sans dépassement reproductible, réserves revues ; **lot clos par le propriétaire le 2026-12-01** ([rapport](R2-G-CLOSURE-REPORT.md)) |

## G-01 — état des lieux mesuré de la réactivité (protocole enregistré avant mesure)

### Objet

Mesurer, avant toute production, ce qui réagit aujourd'hui à l'activité publiée par le moteur : quels éléments se
redessinent quand le son joue, ce qui reste immobile au repos (GS-03), ce qui continue de travailler quand l'éditeur est
masqué (TEL-04), et ce que coûte un rafraîchissement. Ces constats fixent le périmètre des modes OFF / REACTIVE et le
point de départ de PT-04.

### Mesure (test `testR2GInventory`, résultat RG-INV)

- Éditeur 1440 × 900, Inspector ouvert, posé sur le pair de test commun (`tests/support/HeadlessPeer.h`), qui
  enregistre les zones invalidées. Ajout déclaré au pair de test : la liste brute des zones de chaque appel de `repaint`
  (la liste fusionnée existante perd les bornes des composants). Aucun code de production n'en dépend.
- Contextes (17) : PERFORMANCE avec le moniteur sur SCOPE, SPECTRUM, XY et NETWORK ; SOUND DESIGN ENGINES, PROCESS,
  MODULATION ; ENGINEERING, les dix outils dans leur sous-contexte par défaut.
- États, 30 rafraîchissements chacun (`refreshNow`, la tâche du timer de l'éditeur à 30 Hz) :
  - (R) **repos** : télémétrie publiée, puis aucun bloc audio ;
  - (J) **jeu** : note tenue, sources libres, 6 blocs de 256 échantillons entre deux rafraîchissements ;
  - (M) **masqué** : comme (J), hôte de l'éditeur masqué (`setVisible(false)`, comme une fenêtre réduite).
- Relevés par contexte et par état : rafraîchissements avec au moins une zone invalidée ; aire invalidée médiane par
  rafraîchissement ; composants à l'origine des invalidations (le plus petit composant visible dont les bornes
  contiennent la zone, par type, avec son identifiant ou son titre) ; durée médiane d'un rafraîchissement ; en (J),
  durée du rendu des zones invalidées (échelle 1) ; en (M), reconstructions de scène des outils réseau.
- Sortie : `g01-reactivite.csv` dans le dossier des preuves, et une ligne de synthèse. La correspondance entre les
  composants et les données (champ de télémétrie, classe) se lit dans l'inventaire de télémétrie
  (`B2-06-TELEMETRY-INVENTORY.csv`, relevé documentaire).

### Critère (enregistré avant mesure)

| ID | Critère |
|---|---|
| RG-INV | Relevé complet : 17 contextes × 3 états mesurés, CSV écrit. Aucun jugement du produit (état « avant ») ; les constats alimentent G-02 |

### G-01 — résultats Linux (compilation locale)

Barrière PASS : 251 critères (250 + RG-INV), seul AUT-02 (connu) en échec. Relevé `g01-reactivite.csv` (une ligne par
contexte et par état, composants à l'origine des invalidations). Synthèse (rafraîchissements avec au moins une zone
invalidée, sur 30) :

| Contexte | Jeu | Repos | Éditeur masqué |
|---|---|---|---|
| PERFORMANCE (moniteur SCOPE, SPECTRUM, XY, NETWORK) | 30 : oscilloscope (SCOPE, SPECTRUM, 244 × 270), crête de la section OUTPUT (134 × 90), crête de la barre (13 sur 30) ; rendu des zones 2,3 à 2,5 ms avec l'oscilloscope, 0,1 à 0,2 ms sans | 1 (passage au repos : AUTONOMOUS STATES, crêtes) | 0 zone |
| SOUND DESIGN ENGINES | 13 (crête de la barre seule) | 1 | 0 |
| SOUND DESIGN PROCESS | 15 : crête de la barre et **panneau SIGNAL FLOW redessiné une fois sur six sans changement** (5 Hz) | **6** (même panneau) | 0 |
| SOUND DESIGN MODULATION | 30 : **éditeur d'enveloppe redessiné à chaque rafraîchissement sans donnée qui change** (70 800 px) | **30** | 0 |
| ENGINEERING FM et CROSS (patch initial : aucune profondeur effective ne bouge), outils 3 à 7 et 9 | 13 (crête de la barre) | 1 | 0 |
| ENGINEERING MODULATION | 30 : vue NEURAL et **carte de focus entières** (779 800 px), activité des sources ; rendu 3,6 ms | 1 | 0 zone, mais **30 reconstructions de scène** |
| ENGINEERING DIAGNOSTICS | 23 (panneau de diagnostic, valeurs vivantes) | 1 | 0 |

Durée d'un rafraîchissement hors rendu : 0,03 à 0,24 ms, du même ordre éditeur masqué (0,03 à 0,14 ms).

Constats (état « avant », pour G-02 et G-03) :

1. **Deux afficheurs se redessinent sans que rien change, au repos compris** (GS-03, mesuré jusqu'ici dans d'autres
   contextes) : l'éditeur d'enveloppe de SOUND DESIGN › MODULATION à chaque rafraîchissement (`EnvelopeEditor::refresh`
   appelle `repaint` sans condition) et le panneau SIGNAL FLOW de PROCESS une fois sur six (texte recalculé et redessiné
   sans comparaison).
2. **Éditeur masqué** : aucune zone n'atteint l'écran, mais l'outil MODULATION reconstruit sa scène à chaque
   rafraîchissement pendant le jeu : le travail continue (TEL-04). Les afficheurs testent leur visibilité dans
   l'éditeur, pas l'affichage de l'éditeur lui-même ; l'arrêt éditeur masqué reste à faire (G-03).
3. **Activité de la matrice** : la vue et la carte de focus entières sont redessinées à chaque changement des sources
   (779 800 px par image, 3,6 ms de rendu sous Linux) ; la carte ne montre rien de vivant et n'a pas à l'être. Piste
   pour PT-04.
4. **Ce qui réagit au son aujourd'hui** (classe A) : oscilloscope et spectre (T-18, T-19), crêtes (T-17), états
   (T-05, T-17 : AUTONOMOUS STATES, DIAGNOSTICS), activité de la matrice (T-09, T-11), anneaux Effective des commandes
   (T-11, destinations modulées) et réseaux FM / CROSS (T-13, T-15, quand la profondeur effective bouge). Le SIGNAL
   FLOW est un texte fixe.

Mises au point de l'instrument avant publication (déclarées) : un rafraîchissement compte comme invalidé s'il porte au
moins une zone non vide (aucun appel vide n'a été relevé) ; colonnes ajoutées : aire médiane des seuls rafraîchissements
invalidés, appels vides ; les afficheurs sans identifiant sont repérés par leur place dans l'éditeur.

### G-01 — résultats macOS (CI, run 90, `bd4749b`) et lecture de GC-01

Barrière PASS : 251 critères, seul AUT-02 (connu) ; RG-INV PASS (17 contextes × 3 états, `PB/runs/macos/run90-bd4749b/g01-reactivite.csv`).
Mêmes constats que sous Linux, contexte par contexte : éditeur d'enveloppe redessiné 30 fois sur 30 au repos ; panneau
SIGNAL FLOW 5 fois sur 30 au repos ; outil MODULATION : 30 reconstructions de scène éditeur masqué. Rendu des zones
invalidées pendant le jeu (échelle 1, machine virtuelle) : oscilloscope et spectre 5,8 à 5,9 ms, MODULATION 4,0 ms,
éditeur d'enveloppe 0,9 ms, DIAGNOSTICS 0,45 ms, crête de la barre seule moins de 0,1 ms.

GC-01 du run 90 : aucun dépassement reproductible. GS-01 NON CONCLUANT (ENG-2 à 75 % médian ×2,04, garanti ×1,41 ; ENG-8
×1,62 et ×1,43) ; GS-06 NON CONCLUANT (1080 × 700 ×1,30, garanti ×0,95) ; GS-05 ×1,21 (extrême ×1,30). Réserves
inchangées depuis la clôture de R2-F.

ARCH-G4 du commit de clôture de R2-F (`af17c1f`) : échec d'infrastructure, l'archive de pluginval téléchargée était
illisible (« FAILED open or read »), avant toute validation ; même code que `e031102` (vert) ; ARCH-G4 vert sur
`bd4749b` (pluginval passé).

## G-02 — maquettes du flux réactif, périmètre du mode OFF, PT-04 (protocole enregistré avant mesure)

### Objet

Proposer au propriétaire, sur captures macOS, le flux du signal réactif qui remplace le texte du panneau SIGNAL FLOW de
SOUND DESIGN › PROCESS, et le périmètre exact du mode OFF ; mesurer le coût de cette réactivité (PT-04, TEL-08). Le
peintre de maquette (`ui/r2/R2Flow`) n'est pas branché dans l'éditeur à cette étape ; ses planches sont rendues par le
test `testR2GMock`, à partir du modèle réel (paramètres) et de la télémétrie réellement publiée.

### Forme proposée

Une chaîne horizontale, deux voies jusqu'à CROSS AUDIO, une seule ensuite, dans l'ordre réel du moteur :
VOICE → WT et FM → BALANCE → WT CHAIN et FM CHAIN (FILTER, DESTRUCT 1, DESTRUCT 2) → CROSS AUDIO → GLOBAL CHAIN
(FILTER, DESTRUCT 1, DESTRUCT 2) → OUTPUT (OUT GAIN, LIMITER, crête). Sous la chaîne : les trois états distincts
TRANSPORT, EXECUTION, OUTPUT (TEL-05), puis la ligne SRC (point de prélèvement, TEL-06).

| Élément | Donnée (classe) | REACTIVE | OFF |
|---|---|---|---|
| VOICE | note et gate (T-03, A), niveau de l'enveloppe AMP (T-06, A) | voyant de gate, barre du niveau d'enveloppe ; lueur des liaisons vers WT et FM ∝ ce niveau (gain de l'enveloppe, pas niveau du signal) | libellé seul |
| WT | positions Effective X, Y, Z (T-12, A) | trois barres | libellé seul |
| FM | profondeur effective des routes FM (T-13, A ; maximum, classe B exacte) | barre | libellé seul |
| BALANCE, étages des chaînes, CROSS AUDIO, OUT GAIN | paramètres (type, mode, valeur de base) ; Effective du paramètre principal s'il est modulé (T-11, A) | anneau Effective (étages modulés) ; CROSS : barre de la profondeur effective des routes CROSS (T-13) et fondu (T-15) | types, modes et valeurs de base |
| OUTPUT | crête de sortie (T-17, A), compteurs du limiteur, de l'ELP et de l'écrêtage (T-20, variation entre deux lectures, B exacte) | barre et valeur en dBFS ; témoins LIM, ELP, CLIP allumés à l'engagement ; lueur de la dernière liaison ∝ crête | OUT GAIN, LIMITER |
| États | transport, exécution (T-05, A), sortie SIGNAL / SILENCE (T-17) | trois lignes, comme AUTONOMOUS STATES | identiques (états logiques, mis à jour au changement) |

Aucun niveau par étage, par opérateur ou par chaîne (classe D) : la ligne SRC le dit. Aucune estimation (OD-07 : pas
d'IMMERSIVE). Sans donnée publiée : aucune couche d'activité, mention NO DATA.

### Périmètre du mode OFF (proposition soumise au propriétaire)

| Groupe | Contenu | OFF |
|---|---|---|
| 1. Flux et réseaux | flux du signal, activité des réseaux FM / CROSS (trait Effective, fondus) et de la matrice (sources, anneaux) | arrêtés |
| 2. Repères Effective des commandes | anneaux EFF des NEXUS, marqueurs PLASMA, point Effective du XY de WAVETABLE | arrêtés (valeur de base seule) |
| 3. Instruments de mesure | crêtes (barre, OUTPUT), oscilloscope et spectre, CPU, états STOP / SUSPENDED / SILENCE, DIAGNOSTICS | **toujours vivants** : figer une mesure pourrait masquer un signal ou un silence réel (TEL-05) |

### Planches (test `testR2GMock`, critère RG-MOCK)

Largeurs du panneau mesurées dans l'éditeur (1440 × 900 avec et sans Inspector, 960 × 640), hauteur proposée 124 px
(au lieu de 64). États : (1) éditeur ouvert sans bloc audio (NO DATA) ; (2) REACTIVE, note tenue, un LFO module la
coupure du filtre de la chaîne WT et WT X, une route CROSS active ; (3) même instant en OFF ; (4) exécution suspendue
(SUSPENDED) ; (5) transport arrêté avec une traîne (STOPPED, SIGNAL) ; (6) silence (SILENCE). Plus un montage de la
page PROCESS avec le panneau à sa nouvelle hauteur (maquette, déclarée comme telle).

| ID | Critère (enregistré avant mesure) |
|---|---|
| RG-MOCK | 6 états × 3 largeurs rendus ; état (1) : aucune couche d'activité et mention NO DATA ; état (3) OFF : aucune couche d'activité et les trois états présents ; états (4), (5), (6) : les trois lignes d'état distinctes et conformes à leur seule source (TEL-05) ; chaque valeur affichée provient d'un champ publié listé dans le tableau ci-dessus (lecture par la fonction du peintre) ; libellés de 12 px logiques au moins et sans chevauchement ; ligne SRC présente ; aucune écriture dans le processeur (état identique octet pour octet) |

### PT-04 — coût de la réactivité (TEL-08, critère RG-COST)

Durée du dessin du panneau (monture et flux) aux trois largeurs, échelles 1 et 2, en REACTIVE (toutes les couches) et en
OFF, 3 + 30 dessins, médiane et maximum, Linux (information) et macOS (CI) ; aire à redessiner par rafraîchissement au
jeu (zones des seules couches qui changent). Critère RG-COST : relevé complet (TEL-08 est une étude de faisabilité,
livrable = mesure et conclusion ; aucun seuil candidat n'a été fixé pour ce lot).

### Questions au propriétaire (après les captures macOS)

Direction du flux ; périmètre du mode OFF (groupes 1 et 2, ou 1 seul) ; emplacement de l'interrupteur OFF / REACTIVE
(barre du haut, près du zoom ; ou ENGINEERING › DIAGNOSTICS).

### G-02 — écarts au tableau du protocole (déclarés)

Décidés en écrivant le peintre, avant le premier passage, mais **non enregistrés à part avant lui** (déclaré). Les
critères RG-MOCK et RG-COST ne changent pas ; les écarts rendent le dessin plus fidèle au moteur.

1. **AMP** : le moteur applique le gain de l'enveloppe AMP juste après les deux moteurs, avant la balance (`Engine.cpp`).
   La lueur ∝ niveau de l'enveloppe (T-06) est donc portée par les liaisons WT → BALANCE et FM → BALANCE ; les liaisons
   VOICE → WT / FM suivent le gate (T-03). Le bloc VOICE garde le voyant de gate, la note et la barre AMP.
2. **CROSS** : les routes CROSS modulent un moteur par l'autre, en amont de l'AMP ; elles n'agissent pas sur Cross Audio
   (le mélange après les chaînes). Leur profondeur effective (T-13) et leurs fondus (T-15) sont dessinés sur la ligne
   CROSS du bloc des moteurs, entre WT et FM. Le bloc CROSS AUDIO montre son mode, son montant de base et l'Effective du
   montant (T-11).
3. Fondus (T-15) montrés aussi pour les routes FM (même source exacte : gain de transition publié par emplacement).
4. Paramètre principal d'un étage : FILTER → Cutoff, DESTRUCT → Mix ; s'il n'est pas modulé, le premier paramètre modulé
   de l'étage (ordre des paramètres). L'anneau paraît dès qu'un paramètre de l'étage est modulé ; le paramètre lu est
   inscrit dans la scène (contrôle RG-MOCK).
5. Ordre des étages : celui que lit le moteur, filtre avant (Pre) ou après (Post) les deux destructions (`Chain.cpp`).
6. Couches d'activité seulement sur mesure courante (TelemetryWatch) : moteur publié mais traitement audio arrêté → aucune
   couche d'activité, OUTPUT affiche NO DATA avec la raison (B2-06).
7. Deux montages au lieu d'un (1440 × 900 avec Inspector, 960 × 640), faits par le test : panneau porté à 124 px,
   colonnes descendues d'autant (leur disposition interne réagit) ; aucun changement du code de production.
8. PT-04 relève aussi la durée de construction de la scène, à part du dessin. Planches rendues à l'échelle 2.

Corrections après le premier passage Linux (rendu seulement, critères inchangés, mesures refaites) : ligne SRC décalée
de 12 px (le repère d'angle bas gauche de la monture couvrait le « S ») ; le patch n'ajoute plus une route CROSS déjà
présente (le refus de transaction s'affichait dans la barre du montage) ; l'éditeur est rafraîchi au même instant que le
flux avant le montage (crête de la barre et du flux identiques).

### G-02 — résultats Linux (compilation locale, information)

Largeurs du panneau mesurées dans l'éditeur : **856 px** (1440 × 900, Inspector ouvert), **1156 px** (Inspector fermé),
**676 px** (960 × 640). RG-MOCK PASS : 18 / 18 planches conformes, 2 / 2 montages, état du processeur inchangé 6 / 6.
RG-COST PASS : 12 / 12 cas. Barrière PASS (253 critères, seul AUT-02, connu) ; vérification clang : 0 erreur.

PT-04 (rendu logiciel, médianes de 30 dessins) :

| Panneau | Échelle | Dessin REACTIVE | Dessin OFF | Construction de la scène | Aire qui change au jeu |
|---|---|---|---|---|---|
| 856 × 124 | 1 | 2,75 ms | 3,08 ms | 1,3 à 1,6 ms | 5 610 px (5,3 %) |
| 856 × 124 | 2 | 6,07 ms | 5,76 ms | 1,1 à 1,2 ms | 5 610 px |
| 1156 × 124 | 1 | 2,80 ms | 2,55 ms | 1,1 à 1,2 ms | 6 086 px (4,2 %) |
| 1156 × 124 | 2 | 7,92 ms | 7,52 ms | 1,2 à 1,3 ms | 6 086 px |
| 676 × 124 | 1 | 2,13 ms | 1,80 ms | 1,0 à 1,2 ms | 5 327 px (6,4 %) |
| 676 × 124 | 2 | 5,11 ms | 4,84 ms | 1,1 à 1,2 ms | 5 327 px |

Lecture : le dessin complet coûte presque autant en OFF qu'en REACTIVE ; la monture et la structure dominent, les
couches d'activité pèsent peu. Pendant le jeu, seuls 4 à 6 % du panneau changent : la production (G-03) peut garder la
structure en image et ne redessiner que ces zones. La construction de la scène (environ 1 ms, surtout la mesure des
textes) est aujourd'hui refaite à chaque dessin ; en production elle peut n'être refaite qu'au changement de structure
(G-03). Verdict de faisabilité : sous macOS (CI).

Observation hors lot : la prise « actual engine order » de la monture est en partie couverte par le repère d'angle haut
droit ; même rendu en production (monture partagée), non modifié en G-02.

ARCH-G4 du commit de documentation de G-02 (`304cf75`) : même échec d'infrastructure qu'en `af17c1f` (archive de
pluginval non téléchargée, « FAILED open or read », avant toute validation) ; aucun code changé depuis `bd4749b` (vert).

### G-02 — résultats macOS (CI, run 91, `a3e086c`) et lecture de GC-01

Barrière PASS : 253 critères, seul AUT-02 (connu). **RG-MOCK PASS** : 18 / 18 planches conformes (aucun chevauchement,
aucun débordement, provenance conforme), 2 / 2 montages, état du processeur inchangé 6 / 6
(`PB/runs/macos/run91-a3e086c/g02-rg-mock.csv`, planches `g02-flow-*.png`, montages `g02-montage-*.png`).
**RG-COST PASS** : 12 / 12 cas (`g02-pt04.csv`). ARCH-G4 vert (pluginval passé).

PT-04 sous macOS (machine virtuelle, médianes de 30 dessins ; maximum entre parenthèses) :

| Panneau | Échelle | Dessin REACTIVE | Dessin OFF | Construction de la scène | Aire qui change au jeu |
|---|---|---|---|---|---|
| 856 × 124 | 1 | 2,76 ms (11,7) | 2,38 ms (5,9) | 1,1 à 1,3 ms | 5 399 px (5,1 %) |
| 856 × 124 | 2 | 11,21 ms (20,9) | 8,97 ms (18,5) | 1,4 à 1,8 ms | 5 399 px |
| 1156 × 124 | 1 | 3,30 ms (6,0) | 4,71 ms (8,2) | 1,2 à 1,9 ms | 5 854 px (4,1 %) |
| 1156 × 124 | 2 | 13,68 ms (22,5) | 11,46 ms (24,2) | 1,4 ms | 5 854 px |
| 676 × 124 | 1 | 2,37 ms (5,3) | 1,96 ms (5,6) | 1,0 à 1,1 ms | 5 144 px (6,1 %) |
| 676 × 124 | 2 | 7,49 ms (16,4) | 6,48 ms (15,5) | 1,4 à 1,7 ms | 5 144 px |

Conclusion de PT-04 (TEL-08, étude de faisabilité) : redessiner tout le panneau à chaque rafraîchissement n'est pas
raisonnable à l'échelle 2 (jusqu'à 13,7 ms médians sur la machine virtuelle, soit environ 40 % d'une image à 30 Hz). Le
flux réactif est faisable à condition, en production (G-03), de garder la structure (monture, blocs, textes) en image,
de ne redessiner que les zones qui changent (4 à 6 % du panneau) et de tout arrêter quand l'éditeur est masqué
(TEL-04) ; le coût d'un rafraîchissement au jeu sera mesuré en G-03 avec un critère enregistré avant mesure.

GC-01 du run 91 (aucun code de production modifié depuis le run 90 : le prototype n'est pas branché) : aucun dépassement
reproductible. GS-01 NON CONCLUANT (ENG-2 à 75 % médian ×2,44, garanti ×1,41 : réserve connue ; SD-0, SD-1, SD-2 à
75 % entre ×1,32 et ×1,44 avec garanti sous 1, comme au run 90) ; GS-06 NON CONCLUANT (1080 × 700 ×0,98) ; GS-05 ×1,18
(extrême ×1,21).

### G-02 — validation du propriétaire (2026-12-01)

Captures montrées : planche de synthèse des 6 états (panneau 856 px, macOS run 91) et montages de la page PROCESS en
960 × 640 et 1440 × 900. Réponses cochées : forme validée (« Oui, je valide ») ; mode OFF : flux, réseaux et repères
Effective des commandes arrêtés, mesures et états toujours vivants ; interrupteur dans ENGINEERING › DIAGNOSTICS. G-02
est fait ; le rendu du flux passe de « proposé » à « validé » pour la forme ; la production (G-03) sera de nouveau
montrée sur capture macOS.

## G-03 — production (protocole enregistré avant mesure)

Deux parties, chacune passée sous Linux puis sous macOS (CI), GC-01 lue à chaque run. G-03a : préférence, mode OFF,
éditeur masqué, repeints au repos. G-03b : SIGNAL FLOW de production. `source/` et `plugin/` inchangés.

### G-03a — préférence REACTIVE / OFF, mode OFF, éditeur masqué (TEL-04), repeints au repos

1. **Préférence de l'ordinateur** (`ui/DisplayPrefs`) : fichier `display.txt` dans le même dossier que le profil MIDI
   Learn (données de l'utilisateur, `Labtechno/SUBDESTRUCKT`), jamais dans le preset ni le projet ; REACTIVE sans fichier
   ou si le fichier est illisible ou invalide ; même valeur pour toutes les instances d'un même processus (une instance
   ouverte suit au rafraîchissement suivant) ; relue à l'ouverture de chaque éditeur (une autre application hôte la
   voit à sa prochaine ouverture d'éditeur).
2. **Interrupteur** dans ENGINEERING › DIAGNOSTICS (décision du propriétaire) : NEURAL CELL « REACTIVE DISPLAY »
   (allumée = REACTIVE), au-dessus du HUD ; nom accessible, identifiant `action:eng.diag.reactive`.
3. **Mode OFF** (périmètre validé en G-02) — groupe 1 : flux (G-03b), outils FM NETWORK et CROSS NETWORK (trait
   Effective, fondus), outil MODULATION (activité des sources, anneaux des destinations), graphe FM et vue NETWORK de
   PERFORMANCE : structure et profondeurs configurées seulement. Groupe 2 : repère EFF des NEXUS et marqueurs PLASMA,
   point Effective des XY (position WT, plan CROSS du Core) : valeur de base seule. Groupe 3 inchangé : crêtes,
   oscilloscope, spectre, CPU, états, DIAGNOSTICS ; la ligne « Effective » de l'Inspector (lecture textuelle du paramètre
   inspecté, demandée par l'utilisateur, pas un repère animé) reste vivante (déclaré).
4. **Éditeur masqué** (TEL-04 : « toute animation cesse quand l'éditeur est masqué » ; fenêtre fermée, réduite ou
   cachée, `isShowing()` faux) : le rafraîchissement ne fait plus que la lecture de disponibilité de la télémétrie et
   les tâches non visuelles (collecte des captures demandées, sortie des vues dans une tâche de fond appelée pour chaque
   espace) ; aucune vue, aucune commande, ni la barre, ni l'Inspector ne sont rafraîchis ; au retour, tout est rafraîchi
   au premier rafraîchissement.
5. **Repeints au repos** : l'éditeur d'enveloppe ne se redessine qu'au changement de ses six valeurs ; le texte du
   SIGNAL FLOW actuel seulement quand il change (remplacé en G-03b).

| ID | Critère (enregistré avant mesure) |
|---|---|
| RG-PREF | (a) sans fichier : REACTIVE ; fichier illisible ou invalide : REACTIVE ; (b) OFF choisi par un clic sur l'interrupteur : fichier écrit, OFF relu par un éditeur neuf et suivi par un second éditeur ouvert au rafraîchissement suivant ; (c) état du processeur identique octet pour octet en REACTIVE et en OFF ; (d) interrupteur dans DIAGNOSTICS, nom accessible non vide, état affiché conforme à la préférence |
| RG-OFF | en OFF, note tenue, LFO sur deux destinations et une route CROSS, dans les 17 contextes de G-01 : aucun repère Effective sur les commandes liées, aucun point Effective sur les XY, aucune activité dans les scènes des outils réseau (liaisons sans Effective et au gain 1, nœuds sans activité ni anneau), ni dans la vue NETWORK et le graphe FM de PERFORMANCE ; groupe 3 vivant (crête de la barre, oscilloscope et spectre avec données, trois états) ; contrôle positif : en REACTIVE, mêmes contrôles avec activité présente |
| RG-HIDE | éditeur masqué, note tenue, 6 blocs par rafraîchissement, 17 contextes × 30 rafraîchissements : 0 zone invalidée, 0 reconstruction d'outil réseau, 0 rafraîchissement de commande ; une capture demandée avant le masquage est collectée pendant le masquage ; au retour, la crête affichée par la barre est la crête publiée dès le premier rafraîchissement |
| RG-REST | au repos (aucun bloc après le jeu), 17 contextes × 30 rafraîchissements : au plus 1 rafraîchissement invalidé par contexte (passage réel des mesures à NO DATA) |

### G-03b — SIGNAL FLOW de production

Composant du flux dans SOUND DESIGN › PROCESS (panneau de 124 px, peintre de G-02) ; lecteur de production du modèle et
de la télémétrie (`ui/`), lectures inscrites à l'inventaire B2-06 ; structure (monture, blocs, textes, états, SRC)
gardée en image, redessinée au changement de structure, d'état, de mode ou de taille ; au jeu, seules les zones des
éléments d'activité qui changent sont invalidées ; rien quand l'éditeur est masqué (G-03a).

| ID | Critère (enregistré avant mesure) |
|---|---|
| RG-FLOW | (a) panneau de 124 px aux trois tailles, mêmes largeurs qu'en G-02 ; (b) la scène de production passe les contrôles de RG-MOCK en REACTIVE et en OFF ; (c) au jeu, chaque zone invalidée par le flux est contenue dans les zones d'activité de la scène (marge 2 px) ; au repos et en OFF, aucune invalidation hors changement d'état ou de structure ; (d) un changement de structure (type d'un étage, position Pre / Post, mode Cross Audio) est dessiné au rafraîchissement suivant ; (e) TEL-INV reste PASS (inventaire à jour) |
| RG-COST-P | PT-04 en production : coût d'un rafraîchissement au jeu (zones invalidées, structure gardée en image) aux trois largeurs, échelles 1 et 2 : **médiane ≤ 2 ms à l'échelle 2 sous macOS** (machine virtuelle) ; Linux : information ; coût d'un dessin complet (structure refaite) relevé |

Validation du propriétaire sur captures macOS : page PROCESS aux trois tailles avec le flux de production, et
DIAGNOSTICS avec l'interrupteur.

### G-03a — résultats Linux (compilation locale)

RG-PREF, RG-OFF, RG-HIDE et RG-REST PASS ; barrière PASS (257 critères, seul AUT-02, connu) ; vérification clang :
0 erreur (avertissements préexistants seulement).

- **RG-PREF** : REACTIVE sans fichier, avec un fichier invalide ou illisible ; OFF choisi depuis l'interrupteur de
  DIAGNOSTICS : fichier écrit (`reactive 0`), second éditeur ouvert suivi au rafraîchissement suivant, éditeur neuf relu
  OFF ; état du processeur identique octet pour octet ; retour à REACTIVE écrit.
- **RG-OFF** : 17 / 17 contextes sans repère Effective (0 sur 110 commandes affichées), sans point Effective (XY 0 / 5,
  Core 0 / 4), sans activité réseau (vue NETWORK 0 / 5, scènes NEURAL 0 / 3) ; groupe 3 vivant partout (crête de la
  barre = crête publiée, oscilloscope ou spectre avec données, ligne Output des états). Contrôle positif en REACTIVE :
  23 repères, XY 5 / 5, Core 4 / 4, NETWORK 5 / 5, scène de la matrice active.
- **RG-HIDE** : 17 / 17 contextes sans invalidation, sans reconstruction, Effective des commandes figé pendant le
  masquage puis repris au retour ; capture demandée avant le masquage collectée pendant le masquage (1 / 1) ; durée
  médiane d'un rafraîchissement masqué 0,0002 ms (G-01 : 0,03 ms et 30 reconstructions de scène dans ENG-2).
- **RG-REST** : 17 / 17 contextes invalidés au plus une fois en 30 rafraîchissements de repos (le passage réel des
  mesures à NO DATA) ; G-01 : SD-MODULATION 30 / 30, SD-PROCESS 6 / 30.

Relevé « après » (RG-INV, même instrument que G-01) : SD-MODULATION au jeu 13 / 30 (crête de la barre seule ; G-01 :
30 / 30), au repos 1 / 30 ; SD-PROCESS au repos 1 / 30 ; éditeur masqué : 0 reconstruction dans les 17 contextes.

Points déclarés :

1. **Définition de « masqué »** précisée à l'écriture : éditeur attaché à une fenêtre et non affiché (fenêtre réduite
   ou cachée). Un éditeur encore sans fenêtre (avant que l'hôte ne l'attache, ou dans les bancs de test qui ne
   l'affichent pas) est rafraîchi comme avant : rien n'y est dessiné. Le premier passage appliquait `isShowing()` seul
   et arrêtait aussi les éditeurs des bancs de test sans fenêtre (15 critères en échec : barre, états, couverture) ;
   corrigé avant tout commit.
2. **Retour d'affichage** : la disposition contextuelle de l'espace courant est relue au premier rafraîchissement
   (sinon jusqu'à 6 rafraîchissements d'attente) ; ajouté après le premier passage pour tenir « tout est rafraîchi au
   premier rafraîchissement ».
3. **Instrument** (premier passage) : l'Effective de référence de RG-HIDE était relevé avant les 12 blocs de la mise en
   place de la capture (SD-PROCESS) ; il est relevé juste avant le masquage. La capture a son propre éditeur, après les
   17 contextes : le changement de type (D2) rattrapé au retour tombait dans la fenêtre de repos de SD-PROCESS.
4. **Couverture** : dénominateurs republiés dans `G-COVERAGE-DENOMINATORS.csv` (NEURAL CELL 520 → 532 : l'interrupteur
   de DIAGNOSTICS, un par configuration) ; COV-R1 lit ce fichier.
5. La collecte des captures demandées se fait désormais à chaque rafraîchissement, quel que soit l'espace affiché
   (auparavant seulement dans l'espace qui l'avait demandée).

### G-03a — résultats macOS (CI, run 92, `cae5fd7`) et lecture de GC-01

Barrière PASS (257 critères, seul AUT-02, connu) ; **RG-PREF, RG-OFF, RG-HIDE et RG-REST PASS** sous macOS
(`PB/runs/macos/run92-cae5fd7/wrapper-results.txt`) ; relevé « après » de RG-INV : éditeur masqué sans reconstruction,
rafraîchissement masqué 0,00 ms.

**GC-01 du run 92 : GS-01 ÉCHEC**, premier dépassement reproductible depuis R2-F : ENG-2 (outil MODULATION, vue
NEURAL) à 75 % médian ×1,75, garanti ×1,63, et à 100 % ×1,74, garanti ×1,65, dispersion faible (0,11 et 0,09). Ce
n'est pas un effet de G-03a : le coût de rendu courant d'ENG-2 est le même depuis R2-F (11 à 13 ms à 75 % dans les
runs 88 à 92 ; références 6 à 9 ms) ; la réserve ENG-2 de la clôture de R2-F était « non concluante » faute de
dispersion faible, elle est désormais établie. ENG-8 à 100 % ×1,51 (garanti ×1,41) : non concluant. GS-06 non
concluant (2560 × 1440) ; GS-05 ×1,23 (information). Décision demandée au propriétaire (corriger maintenant ou garder
en réserve).

### G-03b — résultats Linux (compilation locale)

RG-FLOW PASS et RG-COST-P PASS (information sous Linux, verdict sous macOS) ; barrière PASS (259 critères, seul
AUT-02, connu) ; TEL-INV PASS (77 lectures, 77 lignes d'inventaire : 20 nouvelles pour `FlowReader.cpp`) ;
vérification clang : 0 erreur ; Component Lab compilé.

- **RG-FLOW** : panneau de 124 px aux trois tailles (856, 1156 et 676 px de large, comme en G-02) ; scène de production
  conforme aux contrôles de RG-MOCK en REACTIVE et en OFF ; au jeu, 128 zones invalidées en 30 rafraichissements (environ
  4 par rafraîchissement), toutes dans les zones d'activité, aucune reconstruction complète ; au repos, une seule
  invalidation (passage réel à NO DATA) ; en OFF au jeu, aucune ; type d'étage, position Pre / Post et mode Cross Audio
  dessinés au rafraîchissement suivant.
- **RG-COST-P** (rendu logiciel, médianes de 30 rafraîchissements) : rafraîchissement au jeu 0,15 à 0,17 ms à
  l'échelle 1 et 0,40 à 0,43 ms à l'échelle 2 (aire redessinée environ 2 100 à 2 500 px) ; dessin complet (structure
  refaite, au changement seulement) 3,5 à 4,8 ms à l'échelle 1 et 7,7 à 12,0 ms à l'échelle 2 (`g03-pt04-production.csv`).

Points déclarés :

1. **Sonde de disposition** : `soundColumnsTop()` (accès de test de SOUND DESIGN) gardait 64 px pour la rangée du flux ;
   elle suit désormais la rangée de 124 px (écart relevé par SD-LAY, corrigé dans le code de production).
2. **Audit de CD-07** (TEL-CD) : il comptait toute lecture de l'enveloppe dans `ui/` comme un curseur d'étape. CD-07
   interdit le curseur et le niveau d'**étape** (T-08, classe C, non publié) ; le flux lit le **niveau** de l'enveloppe
   AMP (T-06, classe A, publié), prévu par le protocole de G-02 enregistré avant mesure et validé par le propriétaire,
   sans montrer d'étape. L'audit admet désormais cette seule lecture, dans `FlowReader.cpp` (inventoriée T-06,
   « gain de l'enveloppe, pas niveau du signal ») ; toute autre lecture de l'enveloppe dans `ui/` reste comptée, et le
   niveau de l'afficheur d'enveloppe (`envLevel`) ne doit toujours jamais être renseigné.
3. Le lecteur du test de G-02 (planches) reste indépendant du lecteur de production (renommé `MockReader`) : les planches
   de RG-MOCK continuent de contrôler la production par un second chemin.
4. Les lueurs sont dessinées par-dessus l'image de la structure, rognées hors des blocs (même ordre visuel qu'en G-02).
5. **Méthode** : le commit de G-03a a été poussé alors que la CI du commit de protocole tournait encore (règle « pousser
   seulement CI au repos » non respectée) ; aucune preuve n'en a souffert (le run du protocole ne publie pas de preuves).

### G-03b — résultats macOS (CI, run 93, `8349838`) et lecture de GC-01

Barrière PASS (259 critères, seul AUT-02, connu). **RG-FLOW PASS**. **RG-COST-P PASS** (verdict sous macOS) : un
rafraîchissement au jeu coûte, en médiane à l'échelle 2, **0,20 ms (856 px), 0,32 ms (1156 px) et 0,31 ms (676 px)**,
maximum 1,21 ms, pour le seuil de 2 ms ; à l'échelle 1 : 0,15 à 0,24 ms ; dessin complet (structure refaite, au
changement seulement) 3,4 à 3,6 ms à l'échelle 1, 7,5 à 16,6 ms à l'échelle 2 (`g03-pt04-production.csv`). TEL-INV,
TEL-CD et SD-LAY PASS. Au jeu, le flux de production coûte de 24 à 56 fois moins que le redessin complet mesuré
en G-02 à l'échelle 2 (7,5 à 13,7 ms).

GC-01 du run 93 : aucun dépassement reproductible (GS-01 NON CONCLUANT : ENG-2 à 100 % ×2,01, garanti ×1,50, dispersion
0,43). Plusieurs pages sans code nouveau sont plus lentes que dans le run 92 (PERFORMANCE ×1,20, SOUND DESIGN ENGINES
×1,32), comme SOUND DESIGN MODULATION (×1,47, garanti ×1,36), qui ne dessine pas le flux : variabilité de la machine
virtuelle pendant ce run, à vérifier par la campagne finale de G-04 (cinq alternances). GS-05 (mémoire de l'éditeur,
information) ×1,26.

### G-03b — validation du propriétaire (2026-12-01)

Captures montrées (macOS, run 94) : page PROCESS au jeu (1440 × 900 avec Inspector, 960 × 640), la même page en mode
OFF, DIAGNOSTICS avec l'interrupteur éteint. Réponse cochée : « Oui, je valide ». Le SIGNAL FLOW de production, le mode
OFF et l'interrupteur passent de « proposés » à « validés ».

### G-03c — réserve ENG-2 corrigée dans R2-G (décision du propriétaire ; protocole enregistré avant mesure)

Constat (GC-01, runs 88 à 94) : la page ENG-2 (outil MODULATION, vue NEURAL de la matrice) coûte 11 à 13 ms par rendu
complet à l'échelle 2 contre 6 à 9 ms pour la référence ; dépassement reproductible établi au run 92. Sonde locale
(Linux, non commitée, comme celle de R2-F) : sur 8,7 à 13 ms de rendu complet, la vue NEURAL en coûte 2,5 à 4,3 ms
(scène de 33 nœuds sans liaison : 1,6 ms, dont 1,4 ms pour les nœuds et leurs textes ; le reste pour la monture plate
de 814 × 700 px) ; la carte de focus 0,6 ms ; la barre d'outils 0,5 ms.

Correction : la vue NEURAL (classe partagée par FM, CROSS et la matrice) garde son dessin complet (monture, scène,
anneau de focus) en image tant que la scène ne change pas : une scène nouvelle est dessinée directement (aucun surcoût
au jeu, quand l'activité change à chaque rafraîchissement) ; dès qu'une même scène est redessinée (fenêtre exposée,
retour d'onglet, rendu complet), l'image est faite une fois puis posée pixel pour pixel (échelle entière seulement,
comme les montures). L'image est rendue dès que la vue est masquée (une seule à la fois, environ 9 Mo à l'échelle 2 pour
la matrice).

| ID | Critère (enregistré avant mesure) |
|---|---|
| RG-ENG2 | page ENG-2 à 1440 × 900 avec Inspector, état du banc GC-01 (patch par défaut) : rendu complet répété sans changement, 3 + 20 rendus à l'échelle 2, image activée puis désactivée dans le même run : **médiane avec image ≤ 0,75 × médiane sans image** (verdict sous macOS ; Linux : information) ; rendus identiques pixel pour pixel avec et sans image, aux échelles 1 et 2 ; scène changée à chaque rafraîchissement : aucune image faite, coût d'une image de la vue ≤ 1,10 × le dessin direct ; image rendue quand la vue est masquée |
| GC-01 | campagne finale de G-04 : ENG-2 à 75, 100 et 150 % DANS LE SEUIL (aucun dépassement reproductible) |

Précisions de G-03c (enregistrées avant mesure, aucun seuil changé) :

- **Zone de l'image** : l'intérieur du verre (monture plate : verre opaque ; encadrement de 2,1 px et coins de 5 px exclus)
  réduit de 3 px à gauche et à droite et de 8 px en haut et en bas, bords posés sur des pixels physiques entiers. L'image y
  est recopiée sans mélange (mode « source » de JUCE : verre opaque, donc même résultat qu'un mélange) ; l'encadrement et
  les coins sont dessinés directement autour d'elle, sur le fond. L'origine de la vue en pixels physiques est lue par
  rapport à la fenêtre, zoom de l'éditeur compris : à 75 % sur écran Retina (échelle 1,5), l'image est faite pour la même
  phase sous-pixel que le dessin direct et posée sur des pixels entiers. Sans monture plate, ou si la zone est trop
  petite : dessin direct.
- **Masquage** : l'image est rendue aussitôt quand la vue passe en TABLE ou quand l'outil est quitté (ENGINEERING), et
  par les mécanismes existants (espace masqué, éditeur masqué, balayage d'une seconde des afficheurs non affichés).
- **RG-ENG2, mesures** : les deux clauses de temps (0,75 et 1,10) sont jugées sous macOS ; sous Linux : information.
  « Coût d'une image de la vue » se lit comme le coût de chaque rafraîchissement de la vue quand la scène change à chaque
  fois (aucune image faite) : rendu de la zone de la vue à l'échelle 2, image autorisée et image désactivée en alternance,
  3 + 20 rendus chacun. Le coût du dessin qui fait l'image (dessin dans l'image puis copie), comparé au dessin direct, est
  relevé pour information. Identité : vues NEURAL de FM, CROSS et MODULATION, rendu complet de l'éditeur aux échelles 1 et
  2, rendu posé depuis l'image et rendu qui la fait, contre le dessin direct ; zoom 75 % (échelle 1,5) : écart relevé
  pour information. Masquage : TABLE, autre outil, autre espace ; au plus une image gardée parmi les trois vues.
- **NN-25** : les dessins posés depuis l'image ne sont pas comptés dans le temps de dessin affiché par DIAGNOSTICS (le
  dessin direct et celui qui fait l'image le sont) ; les relevés non jugés (d) de FA-PAINT, FB-PAINT et FC-PAINT sont pris
  image désactivée, pour rester le coût du dessin du réseau.

### G-03c — implémentation et résultats Linux (compilation locale)

Production (`ui/NeuralViews`) : la vue NEURAL dessine directement toute scène nouvelle ; au deuxième dessin d'une même
scène (même génération de scène, de monture et de taille, même focus, même échelle et même origine physique), elle fait
l'image puis la pose ; ensuite elle la pose seulement. Le bord (encadrement et coins) est toujours dessiné directement,
l'intérieur du verre est recopié sans mélange. L'image est rendue en TABLE, à l'outil suivant (ENGINEERING), à l'espace
suivant et éditeur masqué. Cadre seul de la monture : `paintHudMountFrame` (`ui/r2/R2Hud`), mêmes opérations qu'avant
dans `paintHudMount`. Aucun changement de `source/` ni de `plugin/`.

Écarts et constats déclarés :

- **Identité et ancrage de l'image** (constat de mise au point, avant le run de verdict) : le moteur de rendu logiciel de
  JUCE ne donne pas exactement les mêmes pixels quand on décale un dessin d'un nombre entier de pixels (sonde locale non
  commitée : la même vue dessinée décalée de 200 px diffère sur 21 à 43 pixels, écart de 11 à 13 niveaux au plus). Une
  première version, qui dessinait l'image à l'origine de la zone recopiée, différait du dessin direct sur 8 à 83 pixels
  par vue et par échelle. Correction : l'image commence à l'origine des pixels physiques et a la hauteur de la fenêtre, et
  elle est dessinée avec la transformation exacte du contexte (mêmes coordonnées physiques que le dessin direct, y compris
  pour le retournement vertical de CoreGraphics) ; seule la zone recopiée est dessinée.
- **Échelle 1,5** : le texte du protocole disait « échelle entière seulement » ; les précisions enregistrées avant mesure
  étendent l'image au zoom 75 % sur écran Retina (échelle 1,5), posée sur des pixels entiers. Mesuré : identique au
  dessin direct sous Linux (0 pixel différent, 3 images faites et 3 posées).
- **Mémoire** : zone recopiée de 1 616 × 1 368 px à l'échelle 2 pour la matrice (8,4 Mo) ; image allouée de 1 638 ×
  1 800 px (11,2 Mo d'adresses, dont seules les lignes de la zone sont écrites). Sous macOS, JUCE fait une copie de l'image
  pour CoreGraphics au premier dessin posé (environ 11 Mo de plus), le temps que la vue reste affichée. Lecture de GS-05 à
  la campagne finale (G-04), réserve mémoire comprise.
- **Mise au point** : une sonde locale et un filtre temporaire (exécuter RG-ENG2 seul) ont servi à la mise au point ; ni
  l'un ni l'autre n'est commité.

Résultats (Linux, rendu logiciel) : **barrière PASS** (260 critères, seul échec AUT-02, connu) ; **RG-ENG2 PASS** pour
les clauses jugées sous Linux : identité, 18 comparaisons (FM, CROSS et MODULATION, échelles 1 et 2, premier rendu, rendu
qui fait l'image et rendu posé) et **0 pixel différent** ; scène changée à chaque rafraîchissement : aucune image faite ;
masquage : image rendue en TABLE, à l'outil suivant et à l'espace suivant, jamais plus d'une image parmi les trois vues.
Temps (information, machine bruitée ; la copie du moteur logiciel se fait pixel par pixel, environ 2 ms pour la zone) :
rendu complet d'ENG-2 à l'échelle 2, rapport avec / sans image de 0,69 à 0,96 sur trois exécutions ; scène changée à
chaque rafraîchissement, 0,995 à 1,012 ; dessin qui fait l'image, 1,26 à 1,39 fois le dessin direct. FA-PAINT, FB-PAINT,
FC-PAINT, MOUNT-TAB et MOUNT-REL PASS. Vérification clang : 0 erreur. Le verdict des temps est celui de macOS (CI).

### G-03c — résultats macOS (CI, run 95, code `9a36a19`) : **RG-ENG2 ÉCHEC**, régression mémoire GS-05

Deux machines virtuelles macOS ont mesuré le même code (job de production ARCH-G4 et job des preuves R2-B2) :

| Clause de RG-ENG2 | ARCH-G4 | Preuves R2-B2 | Seuil | Verdict |
|---|---|---|---|---|
| (a) rendu complet d'ENG-2, avec / sans image | 10,89 / 12,57 ms, **0,866** | 16,56 / 20,41 ms, **0,811** | ≤ 0,75 | **ÉCHEC** (les deux) |
| (c) scène changée à chaque rafraîchissement | 4,39 / 4,28 ms, 1,027 | 11,86 / 9,10 ms, **1,303** | ≤ 1,10 | PASS / **ÉCHEC** |
| dessin qui fait l'image (information) | 1,58 × le dessin direct | 2,14 × | — | — |
| (b) identité, 18 comparaisons ; zoom 75 % | 0 pixel différent ; 0 | 0 ; 0 | 0 | PASS |
| (d) masquage, une image à la fois | conforme | conforme | — | PASS |

**Verdict : RG-ENG2 ÉCHEC sous macOS.** Le gain est de 13 à 19 % du rendu complet, pas de 25 %. Lecture : sous macOS,
poser l'image (environ 2,2 millions de pixels à l'échelle 2) coûte environ 2,4 ms, à peine moins que de redessiner la vue
(environ 4,1 ms) ; c'est le constat déjà fait en R2-F (PT-03) pour les images de la taille de la vue. L'écart de la clause
(c) sur la machine des preuves (1,303) vient d'une machine très lente et dispersée (rendu complet de 16 à 20 ms au lieu
de 11 à 13 ms) : la même clause passe à 1,027 sur l'autre machine ; il est déclaré tel quel.

Barrière macOS : **REFUS** (RG-ENG2, en plus d'AUT-02 connu). Autres critères du lot : PASS (RG-FLOW, RG-COST-P à
0,20 à 0,31 ms, MOUNT-ID, MOUNT-REL, MOUNT-TAB, FA/FB/FC-PAINT). ARCH-G4 : RealtimeSanitizer, script de construction
locale et tests manuels verts ; build-test-package en échec par la seule barrière.

Campagne GC-01 du run 95 lue (`gc01-campagne.txt`) : GS-01 sans dépassement reproductible (ENG-2 à 75, 100 et 150 %
non concluant, une exécution très lente à 19,3 ms) ; GS-06 sans dépassement reproductible ; **GS-05 (surcoût mémoire de
l'éditeur) : DÉPASSEMENT REPRODUCTIBLE, ×1,73** (166 Mio contre 94 Mio à la référence ; ×1,26 au run 94). Cause : les
images de la vue NEURAL (image allouée et copie faite par JUCE pour CoreGraphics, environ 22 Mo par image, une par outil
et par zoom pendant le parcours du banc) ; la mémoire rendue n'est pas reprise par le système pendant la mesure.
**Régression causée par G-03c**, déclarée.

AddressSanitizer (Linux, même code, suite complète d'un seul tenant, options de R2-F) : 260 critères, barrière PASS
(seul AUT-02 connu), **0 erreur mémoire** (mesure de G-04, à refaire sur le code final).

Conséquence : la correction par image ne tient ni le critère de temps ni la mémoire. Décision du propriétaire demandée
(suite de la réserve ENG-2).

### G-03c — décision du propriétaire et retrait (2026-12-01)

Question posée par case à cocher, avec les chiffres du run 95 (gain de 13 à 19 %, mémoire ×1,73, rendu identique).
Réponse cochée : **« Garder ENG-2 en réserve »**. Conséquences appliquées :

- **Code retiré** : la vue NEURAL dessine de nouveau directement à chaque fois (`ui/NeuralViews`, `ui/EngineeringView`,
  `ui/r2/R2Hud` revenus à leur état d'avant G-03c ; aucune différence avec cet état). La régression mémoire disparaît
  avec lui (à constater au run suivant et à la campagne finale).
- **RG-ENG2 retiré de la barrière et des sources** avec la correction qu'il mesurait (déclaré, comme les tests du
  prototype de R2-F). Son verdict reste celui du run 95 (**ÉCHEC**) ; preuves : `PB/runs/macos/run95-9a36a19/` et
  `GC01/macos/run95-9a36a19/` ; code dans l'historique (`9a36a19`). Les relevés (d) de FA-PAINT, FB-PAINT et FC-PAINT
  reprennent leur forme d'avant G-03c.
- **Réserve ENG-2** : acceptée par le propriétaire. Rendu complet de l'onglet MODULATION de ×1,25 à ×2,44 la référence
  sur la machine virtuelle selon le zoom et le run (rapports médians, runs 88 à 95 ; 150 % le plus souvent dans le
  seuil), dépassement reproductible au run 92 seulement (75 et 100 %) ; à lire sur le Mac du propriétaire à la recette
  physique (R2-H).
- Ce que G-03c a appris, pour une suite éventuelle : sous macOS, poser une image de la taille de la vue coûte environ
  2,4 ms contre environ 4,1 ms pour la redessiner, et chaque image coûte environ 22 Mo (image et copie de JUCE pour
  CoreGraphics) ; le moteur de rendu logiciel de JUCE n'est pas invariant par translation entière (identité obtenue en
  dessinant l'image aux mêmes coordonnées physiques que l'écran).

## G-04 — recette, AddressSanitizer, campagne GC-01 finale, revue des réserves, clôture (protocole enregistré avant mesure)

| ID | Exigence | Preuve (critères déjà enregistrés) | Verdict attendu |
|---|---|---|---|
| TEL-01 | Données de classe A ou B seulement | TEL-INV (classes A / B, 20 lectures de `FlowReader.cpp`) ; RG-MOCK et RG-FLOW (provenance de chaque élément d'activité) | PASS sous Linux et macOS |
| TEL-02 | ESTIMATE pour les dérivations approximatives | aucune donnée B approximative dans le lot (maximum des profondeurs et variation des compteurs : exacts) ; TEL-CD (ESTIMATE 0) | sans objet, constaté |
| TEL-03 | Aucune donnée C ou D | TEL-INV (accès C / D dans `ui/` : 0) ; TEL-CD ; `git diff d2d08ac -- source/` vide | PASS |
| TEL-04 | Cadences distinctes ; animations arrêtées éditeur masqué | RG-HIDE, RG-REST, RG-FLOW (c) | PASS |
| TEL-05 | STOP, SUSPENDED et silence distincts | TEL-STATES, RG-MOCK (états 4 à 6), RG-FLOW (b) ; SUBJ : planches validées en G-02 | PASS |
| TEL-06 | Point de prélèvement indiqué | TEL-SRC ; ligne SRC du flux (RG-MOCK, RG-FLOW) | PASS |
| TEL-07 | Rien d'ajouté sur le thread audio | `source/` et `plugin/` inchangés ; job RealtimeSanitizer d'ARCH-G4 vert | PASS |
| TEL-08 | Coût de la réactivité mesuré | RG-COST (G-02), RG-COST-P (G-03b, seuil 2 ms tenu) ; PHYS : recette physique de R2-H | PASS (PHYS en R2-H) |
| TEL-09 | Modes OFF / REACTIVE (OD-07) | RG-PREF, RG-OFF, RG-FLOW (b, c) ; validation du propriétaire | PASS |
| CD-04 | STATIC PREVIEW et ESTIMATE là où ils s'appliquent | TEL-CD | PASS |

Mesures de G-04, dans cet ordre : (1) suite complète sous AddressSanitizer d'un seul tenant (options du lot R2-F,
critère : 0 erreur) ; (2) campagne GC-01 finale à cinq alternances (marqueur de campagne dans le commit de tête,
lancement manuel du workflow) : aucun dépassement reproductible attendu, **hors réserve ENG-2** (seconde décision du
propriétaire du 2026-12-01, après l'échec de G-03c : « Garder ENG-2 en réserve » ; le critère GC-01 de G-03c tombe avec
la correction retirée) ; GS-05 (mémoire) relevé et comparé au run 94 (×1,26) : la régression de G-03c (×1,73) doit avoir
disparu ; (3) revue courte des réserves de R2-F et de R2-G (NN-25, NN-10, ENG-2, GS-06 à 1080 × 700, EC-44 et GS-05
pour la mémoire, DB2-14, EC-35) ; (4) rapport de clôture soumis au propriétaire (case à cocher). Mises à jour
enregistrées avant la campagne finale : la première décision sur ENG-2 avait remplacé la mention « hors réserve ENG-2 »,
la seconde la rétablit.

### G-04 (1) — AddressSanitizer d'un seul tenant (Linux, compilation locale `RelWithDebInfo`, code `04b5123`)

Suite complète du wrapper d'un seul tenant, options du lot R2-F (`detect_leaks=0`, `alloc_dealloc_mismatch=0`,
`quarantine_size_mb=64`, `allocator_release_to_os_interval_ms=500`) : **259 critères, barrière PASS (seul AUT-02,
connu), 0 erreur mémoire** (aucun rapport AddressSanitizer). Critère tenu. La même suite sur le code de G-03c
(`9a36a19`, image comprise) avait aussi donné 0 erreur (260 critères).

Run macOS 96 (code `04b5123`) : les trois workflows ont d'abord été annulés sans exécuter une seule étape (aucune machine
macOS attribuée en 15 minutes ; infrastructure, pas le code, comme en R2-F) ; relancés tels quels (run 96.2).

### Run 96.2 (macOS, code `04b5123`, image retirée) — barrière et lecture de GC-01

Barrière macOS **PASS** (259 critères, seul AUT-02 connu). Campagne GC-01 du run lue (`gc01-campagne.txt`, deux
alternances) : GS-01 sans dépassement reproductible (ENG-2 ×1,62 à 75 %, ×1,45 à 100 %, non concluants ; ×1,16 à 150 %,
dans le seuil) ; GS-06 PASS (5 séries dans le seuil, 1080 × 700 ×0,92) ; **GS-05 ×1,22, dans le seuil** : la régression
de G-03c (×1,73) a disparu avec l'image, la mémoire de l'éditeur est même un peu plus basse qu'au run 94 (×1,26).

### G-04 — recette TEL-01 à TEL-09 et CD-04 (code `04b5123`)

Preuves : suite Linux (barrière PASS, 259 critères), run macOS 96.2 (barrière PASS, 259 critères ; tous les critères
cités ci-dessous PASS), ARCH-G4 du même code vert (compilation, tests, paquets, pluginval, RealtimeSanitizer).

| ID | Preuve | Verdict |
|---|---|---|
| TEL-01 | TEL-INV (77 lectures inventoriées, classe hors A / B : 0), RG-MOCK et RG-FLOW (provenance de chaque élément d'activité) | **PASS** (Linux, macOS) |
| TEL-02 | Aucune donnée B approximative dans le lot ; TEL-CD : ESTIMATE 0 | **sans objet, constaté** |
| TEL-03 | TEL-INV (données C / D : 0, accès C / D dans `ui/` : 0) ; TEL-CD ; `git diff d2d08ac -- source/` vide | **PASS** |
| TEL-04 | RG-HIDE (17 / 17 contextes sans invalidation éditeur masqué), RG-REST, RG-FLOW (c) | **PASS** |
| TEL-05 | TEL-STATES (8 / 8 combinaisons), RG-MOCK (états 4 à 6), RG-FLOW (b) ; planches validées en G-02 | **PASS** |
| TEL-06 | TEL-SRC (point de prélèvement : PEAK, oscilloscope, spectre, barre), ligne SRC du flux | **PASS** |
| TEL-07 | `source/` et `plugin/` inchangés ; RealtimeSanitizer d'ARCH-G4 vert | **PASS** |
| TEL-08 | RG-COST (G-02) ; RG-COST-P : 0,24 à 0,25 ms à l'échelle 2 sous macOS (run 96.2, seuil 2 ms) ; PHYS à la recette de R2-H | **PASS** (PHYS en R2-H) |
| TEL-09 | RG-PREF, RG-OFF, RG-FLOW (b, c) ; validation du propriétaire (G-03) | **PASS** |
| CD-04 | TEL-CD (STATIC PREVIEW du Core 1, ESTIMATE 0) | **PASS** |

### G-04 (2) — campagne GC-01 finale (run 97, cinq alternances, code `04b5123`)

Déclenchée à la main sur le commit de documentation `5d5e7e5` (marqueur de campagne ; même code que `04b5123`) ;
`GC01/macos/run97-5d5e7e5/gc01-campagne.txt`. Barrière du run **PASS** (259 critères, seul AUT-02). Elle fait foi.

| Seuil | Résultat |
|---|---|
| GS-01 | NON CONCLUANT, **0 dépassement reproductible** (42 séries : 18 non concluantes, 24 dans le seuil). ENG-2 (réserve) ×1,84 à 100 %, ×1,78 à 75 %, ×1,32 à 150 %, garanti ×0,97 à ×1,21. ENG-8 (DB2-14) ×1,41 à ×1,63, garanti ×1,14 à ×1,26. ENG-4 à 100 % ×1,42 |
| GS-06 | NON CONCLUANT, 0 dépassement reproductible ; 1080 × 700 ×1,35, garanti ×0,76 ; les trois autres tailles dans le seuil |
| GS-05 (mémoire, information) | médian **×1,27**, garanti ×1,19, extrême ×1,36 : non concluant pour la campagne ; le fichier des verdicts du run, qui juge la médiane seule, marque ÉCHEC (×1,269 contre 1,25). Au-dessus de la campagne finale de R2-F (×1,21) |
| GS-02 (information) | ×1,09, dans le seuil |

Critère de G-04 tenu : aucun dépassement reproductible, réserve ENG-2 comprise. Mémoire : la régression de G-03c n'est
plus là (×1,73 au run 95), mais la médiane dépasse de peu le seuil d'information ; contribution probable de l'image de la
structure du SIGNAL FLOW (G-03b : environ 2,3 Mo à l'échelle 2, plus la copie faite par JUCE pour CoreGraphics),
estimation non mesurée à part. Portée par la réserve EC-44.

### G-04 (3) — revue courte des réserves (R2-F et R2-G)

| Réf. | État à la fin de R2-G | Suite |
|---|---|---|
| NN-25 | 2 ms par image non tenues sur la machine virtuelle (liaisons animées) ; inchangé par R2-G (G-03c retirée) | Lecture sur le Mac du propriétaire (DIAGNOSTICS, ligne « Network view ») à la recette physique |
| NN-10 (matrice) | Destination nouvelle en fin de son groupe ; acceptée (2026-12-01) | Aucune |
| ENG-2 | Correction par image tentée (G-03c) et en échec sous macOS ; **réserve acceptée par le propriétaire** (2026-12-01). Campagne finale : ×1,32 à ×1,84, garanti ×0,97 à ×1,21, aucun dépassement reproductible | Mesure physique (R2-H) |
| GS-06 | 1080 × 700 : ×1,35, garanti ×0,76, sans dépassement reproductible (×1,55 à la clôture de R2-F) | Vigilance ; mesure physique |
| EC-44 / GS-05 | Mémoire de l'éditeur : ×1,22 à ×1,27 selon les runs (×1,26 au run 94, ×1,22 au run 96.2, ×1,27 à la campagne finale ; ×1,73 au run 95 avec l'image de G-03c, retirée) | Vigilance ; mesure physique ; image du SIGNAL FLOW à mesurer à part si la mémoire devient un sujet |
| DB2-14 | ENG-8 (DIAGNOSTICS) : ×1,41 à ×1,63, garanti ×1,14 à ×1,26 ; R2-G y a ajouté l'interrupteur REACTIVE / OFF (une rangée de 40 px et une ligne du HUD) | Vigilance |
| EC-35 | Aucune mesure sur machine physique | Avant distribution |
| TEL-08 (PHYS) | Coût de la réactivité mesuré sur la machine virtuelle (0,20 à 0,32 ms par rafraîchissement du flux selon les runs, seuil 2 ms) | Recette physique de R2-H |

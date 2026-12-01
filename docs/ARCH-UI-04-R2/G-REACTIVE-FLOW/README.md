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

## Plan

| Étape | Objet | État |
|---|---|---|
| G-01 | État des lieux mesuré de la réactivité actuelle : ce qui se redessine quand le son joue, au repos, éditeur masqué ; coût d'un rafraîchissement (protocole ci-dessous) | En cours |
| G-02 | Maquettes du flux réactif (le SIGNAL FLOW de SOUND DESIGN › PROCESS, aujourd'hui un texte) et périmètre exact des modes OFF / REACTIVE ; PT-04, coût de la réactivité (TEL-08) ; validation du propriétaire sur captures macOS | À faire |
| G-03 | Production : préférence OFF / REACTIVE (ordinateur, REACTIVE par défaut, hors preset), arrêt des animations éditeur masqué (TEL-04), flux réactif, point de prélèvement affiché (TEL-06) | À faire |
| G-04 | Recette TEL-01 à TEL-09 et CD-04 ; AddressSanitizer d'un seul tenant ; campagne GC-01 finale ; revue courte des réserves ; clôture | À faire |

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

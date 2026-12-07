# CYBERNETIC DAY — intégration des parcours, 7 décembre 2026

> **Mise à jour après reprise de fidélité :** le « go » du propriétaire a autorisé les corrections de présentation. Le nouvel état `658ad306d9f7e65749045ca736bea26f3d856faa`, ses captures et ses résultats sont décrits dans [DA-05-REPRISE-FIDELITE-MAQUETTES.md](DA-05-REPRISE-FIDELITE-MAQUETTES.md). Les onze pages ont été reprises ; leur validation artistique finale reste à recueillir et le coût BANK LAB reste en échec. Le présent document conserve l’état de la première intégration et ses preuves, sans les remplacer.

> **Rectification après comparaison visuelle du 7 décembre :** les pages décrites ici intègrent des regroupements et des fonctions, mais leur apparence n’est pas suffisamment fidèle aux maquettes. Le propriétaire désigne désormais les onze images comme « la reference ultime ». Lire [COMPARAISON-MAQUETTES-INTEGRATION.md](COMPARAISON-MAQUETTES-INTEGRATION.md) avant toute reprise. Les captures ci-dessous restent les preuves de l’état livré, pas une preuve de conformité artistique.

Le propriétaire autorise la réalisation globale : « go pour toutes les modifs , au boulot :) ». Les maquettes approuvées deviennent des pages du véritable éditeur JUCE. Cette livraison concerne l’interface ; aucun fichier du moteur DSP, identifiant de paramètre, format de preset ou règle de routage n’est modifié.

## Pages intégrées

- **WAVETABLE** : banque et lecture X/Y ; transformations Z et ordre effectif ; accord, phase, caractère et niveau.
- **FM** : réseau et matrice communs au-dessus de quatre opérateurs organisés en accord, source, interactions, départ et mix.
- **CROSS** : contrôle général, envoi WT→FM et composition du bus, matrice de retour FM→WT, CROSS AUDIO séparé.
- **PROCESS** : trois chaînes, neuf emplacements, paramètres contextuels, ordre PRE/POST, protections et actions. Les types OFF restent compacts. Les poignées Y2 de cette page sont conservées.
- **MODULATION** : cinq enveloppes, quatre LFO, Random/Chaos/Followers. Suppression des poignées d’assignation de cette page ; l’assignation par clic droit et l’édition des courbes restent disponibles. Chaque enveloppe conserve son échelle manuelle (secondes et temps synchronisé indépendants). −, + et molette règlent le zoom ; Tout voir/double-clic effectue un cadrage ponctuel, sans réactiver d’automatisme.
- **MATRIX** : cartes ou table, recherche et filtres, réseau toujours accessible, panneau avancé repliable. Courbe Custom, Control/Audio, lissage, verrouillage, état, suppression, VIA et quantité restent reliés au modèle existant et à Undo. Création avec source, destination, Inspector, profondeur et cadence. Les marqueurs d’activité/Effective et le filtre MODULATED utilisent la télémétrie publiée. La sélection suit les identités de liaison.
- **Réseau MATRIX** : réduction automatique de l’échelle si les destinations débordent, sans regrouper ni supprimer les 64 connexions. Les coordonnées des clics sont converties dans l’échelle du graphe ; le cadre reste fixe. L’échelle ne remonte pas lors d’un changement de sélection et reste stable pendant un geste. Un redimensionnement recalcule le cadrage. Aucun lien avec le zoom des enveloppes.
- **ENGINEERING** : cinq onglets visibles, FM NETWORK, CROSS NETWORK, BANK LAB, SETUP, TOOLS. Les anciennes adresses d’outils restent compatibles ; l’adresse MODULATION ouvre SOUND DESIGN → MATRIX. Les vues GRAPH/LIST des réseaux sont conservées. BANK LAB sépare préparation, formes/dessin, brouillon/bibliothèque ; APPLY/REVERT conservent leurs transactions. SETUP conserve ses cinq sections et limite les notes d’accordage à six par rangée. TOOLS sépare périmètre, variation et évolution, puis diagnostics.

Les plaques, gravures de matière, bordures et montures reprennent les peintres CYBERNETIC DAY existants. La texture décodée est partagée ; aucun nouveau fichier d’image générée ne remplace un contrôle fonctionnel. Pas de câbles ni de bandeaux décoratifs ajoutés.

## Contrôles

Le banc `SBD_DAY_WORKFLOW_TEST` ouvre le véritable éditeur à 1440 × 1000 et 960 × 760, capture les onze pages, vérifie la conservation des valeurs et les limites des panneaux, puis exerce le zoom à 150 % avec Inspector, les échelles d’enveloppe, la redirection de navigation, la courbe Custom et RATE avec Undo, la création depuis Inspector et un réseau de 64 liaisons. Il est ajouté à la CI macOS, avant la suite historique.

Les adaptations des tests existants correspondent aux changements demandés : le double-clic d’enveloppe reste manuel ; le test des 64 vignettes de BANK LAB fait défiler la nouvelle zone centrale pour examiner chaque forme. Le test clavier exige une fenêtre native mappée et active. Aucun seuil ni fichier `known_failures` n’est assoupli.

Les résultats et captures de cette révision sont archivés dans `preuves-workflow/`. La qualification technique DA-05 et la recette Reason sur Mac Studio restent ouvertes. Une compilation ou une capture Linux ne constitue pas un essai du plugin dans Reason ni une mesure de performance sur Mac physique.

## Résultats locaux

| Vérification | Résultat |
|---|---|
| Compilation Release du wrapper | Réussie |
| Parcours des onze pages, zooms, création/édition de liaisons et Undo, réseau dense | 0 échec (`workflow.log`) |
| Partage/libération de texture | PASS |
| Opacité | 1 920 images, aucun pixel non opaque ; 14 protections, 0 échec |
| Réseaux FM et CROSS, F03a/F03b | 24 critères rapportés, 0 échec |
| BANK LAB | 10 critères PASS sur 11, dont 25 vérifications clavier ; BL-COST-01 FAIL |
| Coût de dessin BANK LAB Linux | Médiane 22,88 ms, seuil inchangé 2 ms ; grille seule 0,49 ms |
| Aide générée | 919 références et 49 lignes à jour |
| Suite cœur Linux, moteur non modifié | 10 061 contrôles, 19 échecs d’assertion/résultat, 205 critères ; qualification non acquise |

Le journal du cœur conserve les échecs historiques ELP-01, D2-04/D2-04c, R2-02, ZC-05/13/15 et TA-15. **ST-02 échoue également à 39 migrations bit à bit sur 40 ; ZC-03 manque de références pour Linux.** Ces deux derniers résultats ne sont pas ajoutés aux exceptions. Aucun changement de DSP n’est inclus dans cette livraison.

La suite historique de gestes RPG ne fournit pas de verdict sous cet environnement Linux (erreur de fenêtre avec le pair simulé, puis interruption sans DISPLAY). La suite exhaustive du wrapper n’est donc pas annoncée PASS. Certaines attentes historiques restent à migrer explicitement vers les décisions approuvées : cinq onglets au lieu de six, index de pages et regroupement WT/FM, poignées DRAG de MODULATION et présentation TABLE par défaut. Le nouveau banc vérifie la nouvelle organisation ; il ne désactive aucun ancien test. La CI macOS conserve sa barrière complète, sans contournement. Les réserves précédentes ROB-ASYNC et GC-01 restent également ouvertes.

## Captures du produit

Ces captures proviennent du binaire JUCE compilé, et non des maquettes générées.

| SOUND DESIGN | ENGINEERING |
|---|---|
| [WAVETABLE](preuves-workflow/01-wavetable.png) | [FM NETWORK](preuves-workflow/07-fm-network.png) |
| [FM](preuves-workflow/02-fm.png) | [CROSS NETWORK](preuves-workflow/08-cross-network.png) |
| [CROSS](preuves-workflow/03-cross.png) | [BANK LAB](preuves-workflow/09-bank-lab.png) |
| [PROCESS, modules actifs](preuves-workflow/04-process.png) | [SETUP](preuves-workflow/10-setup.png) |
| [MODULATION](preuves-workflow/05-modulation.png) | [TOOLS](preuves-workflow/11-tools.png) |
| [MATRIX](preuves-workflow/06-matrix.png) | |

[MATRIX : réglages avancés](preuves-workflow/12-matrix-advanced.png) · [Réseau de 64 liaisons](preuves-workflow/13-matrix-64.png) · [Environnement et journaux](preuves-workflow/ENVIRONNEMENT.md).

## Essai sur le Mac Studio

Après récupération de la branche, le chemin de compilation locale reste `tools/local-build/build_local_macos.sh` (les contrôles et conditions de ce script sont conservés). Le code source est livré sur la branche privée de développement ; ce compte rendu ne déclare pas de nouveau binaire installé sur le Mac du propriétaire.

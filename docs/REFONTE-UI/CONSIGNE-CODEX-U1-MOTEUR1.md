# Refonte de l'interface — lot U1 : dossier du lot moteur 1 et mise à jour du plan, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 11 h 38. Décisions du propriétaire recopiées mot pour mot
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

**Documents seulement : aucun code, aucune modification de `source/`, `plugin/`, `ui/`, `tests/` ou des outils.**

## Où on en est

- Les dessins complémentaires demandés par ton plan sont faits et décidés (« Dessins d'abord », vers 10 h 28). Tri et
  état : [relecture du plan](U1-PLAN-RELECTURE.md), section « Dessins complémentaires ».
- **23 images de référence** : liste dans la [consigne U1](CONSIGNE-CODEX-U1.md). Nouvelles : `U1-PROCESS-FOURNIS-FILTRES-V1`,
  `U1-PROCESS-FOURNIS-DESTRUCTIONS-V1`, `U1-PROCESS-ONGLET4-V1` (FULL CHAIN), `U1-MATRIX-V3-DENSE`, `U1-LEGENDES-V1`.
  `U1-PROCESS-COMPLEMENTS-V1` : seule sa partie 2 (légende de CAPTURE) fait référence.

| Sujet du plan | Décision du propriétaire (18 décembre) | Où lire |
|---|---|---|
| Q2b, types les plus fournis de PROCESS | Règle SUITE validée, « MORE · {type} » | [PROCESS](U1-PROCESS-VISION.md) |
| Q2, SIGNAL FLOW | 4e onglet de PROCESS, **FULL CHAIN**, maquette validée ; geste « open tab › » validé | [PROCESS](U1-PROCESS-VISION.md) |
| Q11 et C3, réseau MATRIX dense | « + N autres » par famille (2 par famille à pleine charge), planche validée ; VIA à 88 px | [MATRIX](U1-MATRIX-VISION.md) |
| I1, I2, C5, accès MATRIX | **Retirés** : bouton « + ADD LINK » du haut, vue CARTES et bascule EDITER / REPLIER ; **gardée** : dernière ligne « + Add link » de la liste | [MATRIX](U1-MATRIX-VISION.md) |
| Q2c, poignées Y2 de PROCESS | **Retirées** (Y2 reste au clic droit et dans MATRIX) | [PROCESS](U1-PROCESS-VISION.md) |
| Q7c, légende de CAPTURE | Corrigée : « garde une copie de D2 / S2 · sauvée avec le preset » | [PROCESS](U1-PROCESS-VISION.md) |
| Q6c, compteur de liaisons de LFO | **Retiré** (le compte reste en haut de MATRIX) | [MODULATION](U1-MODULATION-VISION.md) |
| Q3, ordre et avertissement de Z | Ligne « modulation très rapide adoucie » dans la case SPECTRAL | [WAVETABLE](U1-WAVETABLE-VISION.md) |
| Q5b, opérateurs superposés | Les boules s'écartent, règle écrite | [FM](U1-FM-VISION.md) |
| Légendes des cinq affichages non réels | Pastilles ILLUSTRATION (Z5, T2, E4) et DÉMO (X2, M4) | `U1-LEGENDES-V1` |
| Q12, fenêtres réduites | **Taille minimale du plugin portée à 1440 × 900** (maximum inchangé), pour tout le plugin | journal, 11 h 36 |

Textes anglais nouveaux : [lexique](U1-LEXIQUE-EN.md). Les maquettes V1 et V2 de MATRIX montrent encore « + ADD LINK » et
« CARTES · TABLE » : à ignorer. Le titre « SIGNAL FLOW » de `U1-PROCESS-ONGLET4-V1` devient FULL CHAIN.

## Travail demandé

### 1. Dossier du lot moteur 1 : `docs/REFONTE-UI/U1-MOTEUR1-DOSSIER.md`

Pour les huit observations décidées (« Son réel pour les 8 (Recommandé) » : W6, Z3, X4, P3, L4, R2, R4, R6), à partir de
ton [étude](U1-ETUDE-MOTEUR.md), § 2 à 5. Le propriétaire donnera ou non son feu vert sur ce dossier précis.

1. **Liste fermée** des fichiers et fonctions de `source/` touchés, avec ce que chaque prise publie. `plugin/` : zéro ;
   s'il en fallait un, arrête-toi et dis-le.
2. **Critères écrits avant la mesure**, identifiants et seuils, repris du § 4 de l'étude : son identique au bit près à
   `d1f7f359` (écran fermé, ouvert, demande active, fermeture), format d'état et 782 paramètres inchangés, ni allocation
   ni verrou sur le fil audio, coût résiduel écran fermé mesuré, charge selon la méthode TENSOR inchangée.
3. **Tests et bancs** prévus (fichiers), **passage Mac**, **rapport distinct** et **proposition** d'amendement du verrou
   (prochain paragraphe libre) : proposition seulement, aucun déplacement du verrou.
4. **Ordre de travail** : P3 en premier (demande explicite du propriétaire), puis les autres ; points d'arrêt.
5. **Durée** recalculée, en heures et en jours, comme dans l'étude.

### 2. Mise à jour du plan

Sans le réécrire : complète les lignes d'état en tête de `U1-PLAN.md`, et dans les annexes :

- INVENTAIRE : bilan recalculé avec les 23 références et les retraits décidés (bouton « + ADD LINK » du haut, vue CARTES
  et EDITER / REPLIER, six poignées Y2, compteur de liaisons de LFO). Chaque retrait : la réponse du propriétaire à citer.
- CONTROLES : contrôles touchés par ces retraits et par la nouvelle taille minimale (ancienne attente, nouvelle
  attente). Pour un critère devenu sans objet : **proposition** de ligne pour `REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`
  citant la décision, **sans modifier le fichier** ; l'écriture se fera avec le code.
- FICHIERS : ajoute ce que demandent les décisions (taille minimale dans `ui/MainEditor.cpp`, FULL CHAIN, etc.) ;
  liste fermée.
- TEXTES : légende de CAPTURE, pastilles et bulles, FULL CHAIN, « + N autres », avertissement SPECTRAL.

### 3. Questions restantes

Liste des questions du plan **encore ouvertes**, sans celles qui sont closes (voir la [relecture](U1-PLAN-RELECTURE.md)).
Chacune fermée, 2 à 4 options, l'option conseillée en premier avec « (Recommandé) » sauf choix de goût, **en français
simple avec un exemple concret** : le propriétaire n'est pas développeur et a dû redemander plusieurs fois une
explication. Range-les par envoi (A0 à A7) : elles seront posées juste avant l'envoi concerné.

## Règles

Celles d'[AGENTS.md](../../AGENTS.md), sans les assouplir. Aucun code, aucun prototype ; `source/` et `plugin/` intacts ;
`tests/known_failures.txt` intouché ; aucun critère abaissé ; aucune validation inventée ; pas de marqueur de saut de CI ;
pas d'envoi forcé ; rien vers `main`. Envoi des documents sur la branche `feature/arch-g4-full-development` seulement si
le propriétaire l'autorise dans le message qui te transmet cette consigne (même identité de commit que `586b6184`), puis
vérification qu'une construction a démarré pour la tête.

## Rapport attendu

Bloc « RAPPORT POUR CLAUDE » : SHA envoyé ; dossier du lot moteur 1 (fichiers de `source/`, nombre de critères, durée) ;
bilan de l'inventaire recalculé ; contrôles touchés et propositions de retrait ; nombre de questions restantes par
envoi ; ce qui bloque, s'il y a lieu.

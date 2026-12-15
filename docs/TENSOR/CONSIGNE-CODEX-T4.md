# Consigne Codex — lot T4 du chantier TENSOR : la maquette de l'onglet

**15 décembre 2026. Rédigée par Claude, chef de projet.** Autorisation du propriétaire vers 3 h 16 : « Oui, par Codex
(Recommandé) » (« Il connaît le code de T3 et l'onglet se branchera dessus. »), recopiée dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md). Cadrage : [CADRAGE-2026-12-14.md](CADRAGE-2026-12-14.md). Lot T3
terminé : [rapport](T3-RAPPORT.md). Référence du verrou : arbre `source/` de `1d6adf52` (§ 10).

## Message à coller dans Codex

```text
Lot T4 du chantier TENSOR : la maquette de l'onglet, autorisée par moi le
15 décembre vers 3 h 16. Dépôt Labtechno/SUBDESTRUCKT, branche
feature/arch-g4-full-development (jamais main).

Fais git pull, puis lis AGENTS.md (référence du verrou : 1d6adf52),
docs/TENSOR/CONSIGNE-CODEX-T4.md et les documents CYBERNETIC DAY qu'elle cite.

Produis la maquette de l'onglet TENSOR : images et documents seulement, aucun
code, aucune modification de source/, plugin/, ui/ ou tests/. Je validerai la
maquette avant qu'on la code. Termine par le bloc « RAPPORT POUR CLAUDE ».
```

## 1. Périmètre

- **Autorisé** : images de maquette et documents sous `docs/TENSOR/T4-MAQUETTE/`, script de dessin sous le même
  dossier s'il en faut un (sur le modèle de `docs/DA-CYBERNETIC-DAY/da03-performance.py`), rapport
  `docs/TENSOR/T4-RAPPORT.md`.
- **Interdit** : tout code du produit ; toute modification de `source/`, `plugin/`, `ui/`, `tests/`, `CMakeLists.txt`,
  `cmake/` ou des workflows ; toute fonction qui n'existe pas dans TENSOR ou que les décisions excluent.
- Les jugements à l'œil appartiennent au propriétaire : tu proposes, il décide. Ses retours sont recopiés mot pour mot
  dans la maquette suivante et dans le rapport ; Claude les porte dans `DECISIONS.md`.

## 2. Références à respecter

- **Style** : CYBERNETIC DAY, mode jour exclusivement (céramique claire, titane, verre fumé, pas de noir ni de
  contraste dur). Documents de référence : `docs/DA-CYBERNETIC-DAY/CAHIER-DES-CHARGES.md`, `DA-01-REFERENTIEL.md`,
  `DA-02-DESIGN-SYSTEM.md` et sa planche, `DA-03-MAQUETTE-PERFORMANCE.md` et l'image validée
  `DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png` (1440 × 900, rendu Retina 2880 × 1800), `COMMANDES-MECANIQUES.md`, et les
  décisions CYBERNETIC DAY du 6 décembre dans `DECISIONS.md` (repères graphite, titres en Exo 2, paramètre sans effet
  signalé par capuchon et « OFF » sans rouge, onglet actif sans couleur de moteur, écrans en verre fumé).
- **Place** : TENSOR est le quatrième espace de la barre du haut, après PERFORMANCE, SOUND DESIGN et ENGINEERING
  (décision du 14 décembre). La maquette montre la barre complète avec TENSOR actif.
- **Fonctions, à partir du code de T3 et de la référence TENSOR** : la façade Essential et Advanced de TENSOR
  (`re/TENSOR/hdgui_2D.lua`, `PanelUI.h`, `docs/BETA-05.md` de la référence `54d6786`) décrit toutes les commandes ;
  `docs/TENSOR/T3-PLAN.md` et `T3-RAPPORT.md` décrivent ce que SUBDESTRUCKT expose. Tout doit y être, sans ajout :
  - grille des pas (1 à 64, longueur du pattern) avec, par pas, hauteur, Gate ou Rest, Tie, Gate Level, Gate Length,
    Gate Probability ; courbes A à D, Stepped ou Linear, édition à la souris ;
  - 16 mémoires A1 à B8, PLAY et EDIT distincts, EDIT FOLLOWS PLAY, Copier/Coller, OCT, noms de notes, HELP ;
  - temps : Rate (division), Swing et ses interrupteurs, Resync Beat ou Bar, RUN local, Reset ; indicateur de lecture
    (suit l'hôte ou RUN) ;
  - hasard : Master Seed, Locked ou Evolving, Gate Policy, Mutation Pitch (gamme, fondamentale, Near, Range,
    Probability), Drift de chaque courbe (Generation, Probability, Deviation, Speed, UNI/BI, Level), OUTPUT ON/OFF ;
  - composition : RANDOM V6 et ALTER V3 avec leurs portées (ALL, KEYS, GATE, CV A à D) et réglages ; aucun lien avec
    le RANDOM du son ;
  - libellés en anglais (EC-29), les 46 noms de réglages de T3 (sans le préfixe « TENSOR » à l'intérieur de l'onglet,
    qui le porte déjà) ; textes d'aide du § 8 du plan T3, validés.
- **Disposition** : tout tient en largeur, sans défilement gauche-droite (décision SOUND DESIGN du 29 novembre), dans
  la fenêtre de référence 1440 × 900 ; proposer aussi le comportement en petite fenêtre, comme pour SOUND DESIGN.
  Potards à la taille Micro, arc de valeur épais dans la couleur de la zone (décisions du 2 décembre) ; raccourcis et
  gestes inspirés de Xfer Serum quand c'est possible (demande du 30 novembre).

## 3. Livrables

1. `docs/TENSOR/T4-MAQUETTE/T4-MAQUETTE-V1.png` (1440 × 900, rendu Retina) et, si utile, une variante B ; chaque
   variante en une image, avec une légende numérotée des zones dans `T4-MAQUETTE.md`.
2. `docs/TENSOR/T4-MAQUETTE/T4-MAQUETTE.md` : correspondance commande par commande entre TENSOR (référence) et la
   maquette, avec les réglages automatisables (7) distingués ; comportement en petite fenêtre ; gestes et raccourcis ;
   ce qui est volontairement absent (sorties CV, piste de patterns, Combinator) et pourquoi.
3. `docs/TENSOR/T4-RAPPORT.md` : court ; questions au propriétaire sous forme de questionnaires fermés (2 à 4
   options, la conseillée en premier avec « (Recommandé) », jamais sur ses goûts), **une ou deux questions à la fois**,
   pour qu'il juge l'image avant les détails.
4. Après chaque retour du propriétaire : nouvelle version numérotée (V2, V3…), l'ancienne conservée, le retour recopié
   mot pour mot. Le lot se termine quand il écrit que la maquette est validée.

## 4. Envoi et rapport

- Documents seuls, selon AGENTS.md (message de commit contrôlé, `git pull --rebase`, envoi). Un passage de CI se
  déclenche ; il ne doit montrer que les 19 échecs connus.
- Termine chaque réponse par ce bloc, que le propriétaire recopiera à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : maquette T4 version <n> (<fichiers>), aucun code
Commits : <sha court> <titre>
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 connus), nouveaux : <liste ou aucun>
Retours du propriétaire reçus : <citations exactes et datées, ou aucun>
Questions posées au propriétaire : <une ligne chacune>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

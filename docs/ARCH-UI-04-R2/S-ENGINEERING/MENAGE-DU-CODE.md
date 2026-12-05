# Ménage du code : ancienne ENGINEERING et ancien BANK LAB retirés (2026-12-05)

## Décision

Choix du propriétaire après la clôture de l'étape 7 : **« Ménage du code »** (« Retirer l'ancienne ENGINEERING et
l'ancien BANK LAB du code ; rien ne change à l'écran. »), réponse lue le 2026-12-05 vers 18 h 00.

Depuis les mises en service du 2026-12-05 (nouvelle page BANK LAB à 8 h 54, nouvelle ENGINEERING à 15 h 53), l'ancien
code n'était plus affiché mais restait compilé derrière deux interrupteurs (`UiContext::bankLab`, `UiContext::eng7`).

## Ce qui est retiré

| Fichier | Avant → après | Retiré |
|---|---|---|
| `ui/EngineeringView.cpp` | 2346 → 1826 lignes | ancien outil BANK LAB (éditeur de forme, recettes, bibliothèque, liste BANKS) ; rangée des 5 groupes et rangée des outils ; branches « interrupteur éteint » de la mise en page, de DIAGNOSTICS et des outils VOICE / TUNING, PRESETS / STATE, RANDOMIZE, MIDI LEARN, CAPTURES / ASSETS ; sélecteur de fichier devenu inutile |
| `ui/MainEditor.cpp` | − 14 lignes | anciennes lignes de l'Inspector (EFFECTIVE, RATES, chemin, STABLE ID) et réglage des deux interrupteurs |
| `ui/Components.h` | − 19 lignes | champs `bankLab` et `eng7` de `UiContext`, `eng7ForTests`, `kEng7InService`, `eng7Enabled` |

Restent, volontairement :

- `ui/r2/ComponentIds.inc` : registre en ajout seul (OD-01) ; `action:eng.bank.generate`, `action:eng.bank.save` et
  `action:eng.bank.load` y restent enregistrés, sans composant (un identifiant n'est jamais réattribué).
- `ui/r2/Labels.inc` : table générée depuis le référentiel validé ; les occurrences qui n'ont plus de commande sont
  déclarées retirées (ci-dessous).

## Preuve : rien ne change à l'écran

Photographie de toutes les vues avant et après (`SBD_SNAP_ALL=<dossier>`, aucun test) : 19 vues (ENGINEERING : 10
adresses d'outil et 3 vues TABLE ; PERFORMANCE ; SOUND DESIGN : 5 onglets) × 3 tailles (1440 × 900, 1180 × 760,
960 × 640) × Inspector ouvert ou fermé = **114 images**. Rendu déterministe : affichage OFF, aucun bloc audio, coûts de
dessin des réseaux remis à zéro avant chaque image ; deux séries « avant » identiques entre elles.

Résultat : **0 image différente sur 114, au pixel près** (conteneur Linux, même construction des bancs).

## Bancs : adaptations déclarées

Aucun critère abaissé. Lignes ajoutées à [S-REPRISES-DES-BANCS.csv](S-REPRISES-DES-BANCS.csv) :

- **S-SAME-01** : l'inventaire « avant » (88 commandes des 10 outils) est figé dans
  [S-INVENTAIRE-AVANT.txt](S-INVENTAIRE-AVANT.txt), relevé sur l'ancien code juste avant son retrait ; le banc le relit.
- **UI04-OPS** : les opérations de l'ancien outil BANK LAB sont exigées sous la forme de la nouvelle page, repérées par
  leur identifiant de composant : APPLY (`action:eng.bank.apply`), SAVE TO LIBRARY (`action:eng.bank.save_library`),
  OPEN (`action:eng.bank.open`, en plus de LOAD, toujours exigé), CREATE (`action:eng.bank.create`).
- **P1-APPLY, B204-APPLY** : 9 occurrences déclarées retirées dans
  [S-RETIRED-OCCURRENCES.csv](S-RETIRED-OCCURRENCES.csv) : les 5 groupes NETWORK, MODULATION, BANK LAB, STATE, TOOLS
  (remplacés par la rangée de 6 pages) et APPLY WAVE, GENERATE, SAVE .SDWT, LOAD (remplacés par APPLY, CREATE, SAVE TO
  LIBRARY, OPEN). Liste fermée : chacune doit être réellement absente.
- **M1-APPLY** : 49 textes validés des anciens écrans déclarés retirés dans [S-M1-RETIRED.csv](S-M1-RETIRED.csv) (47
  de `EngineeringView.cpp`, 2 de l'ancien Inspector), même règle que la liste de R2-J (fermée, chaque ligne sert).
- Modes de mise au point retirés : `SBD_ENG7_ON`, `SBD_S7_OFF`, `SBD_S7_INVENTORY`. Les bancs de R2-R et de R2-S
  n'allument plus rien ; les reprises de [S-REPRISES-DES-BANCS.csv](S-REPRISES-DES-BANCS.csv) s'appliquent toujours.

## Résultats

- Suite complète (conteneur Linux) sur le code final : 342 critères, seul échec AUT-02 (connu) ; barrière
  `tools/check_results.sh` : PASS. Une passe précédente avait mesuré BL-COST-01 à 2,25 ms pour un seuil de 2 ms, sous
  la charge de la suite complète sur ce conteneur à 2 cœurs ; seul, le banc passe (1,87 ms puis 1,21 ms), et il
  dépassait déjà avant le ménage dans le même conteneur (2,10 ms). La CI macOS fait foi.
- Captures refaites sur le code final : 0 image différente sur 114.
- CI macOS verte au commit f753f55a : ARCH-G4 (barrière PASS ; wrapper : seul AUT-02, échec connu ; BL-COST-01 à
  0,81 ms ; S-SAME-01, UI04-OPS, P1-APPLY, B204-APPLY, M1-APPLY réussis), R2-B2 (preuves macOS) et R2-B1 réussis.

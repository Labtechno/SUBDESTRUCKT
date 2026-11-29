# B2-05 — Interactions, accessibilité et textes du moteur : rapport

Date : 2026-11-29. Périmètre : [B2-00-DOSSIER.md](../B2-00-DOSSIER.md) (B2-05), EC-11, EC-29 = A
([addendum B2-04-APPLICATION](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §8), harmonisation des deux-points. Critères
enregistrés avant mesure : [B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md), addendum B2-05 (commit `e4369df`).
Tests : `tests/wrapper/B205Tests.cpp` ; RS-01 dans `tests/wrapper/GestureTests.cpp`.

## 1. Résultats (Linux, Xvfb ; identiques sous macOS : CI de production 89, `1566faa`)

| Critère | Résultat local | Mesure |
|---|---|---|
| **AX-01** | PASS | 703 / 703 StableID : gestionnaire d'accessibilité non ignoré, titre = nom du registre, rôle (slider, comboBox, toggleButton), valeur = texte affiché ; exploration d'UI04-COV (662 états) |
| **AX-03** | PASS | 10 384 occurrences visibles des familles (12 configurations, tous contextes) : 0 non focalisable, 552 désactivées (hors dénominateur) ; touches vérifiées sur les huit familles |
| **AX-MENU** | PASS | Maj + F10 et clic droit ouvrent le menu des NEXUS, PLASMA et SYNAPTIC |
| **NX-08** | PASS | Rendu avec focus différent du rendu sans focus pour les huit familles (432 à 3 118 pixels d'écart à l'échelle 2) |
| **RS-01** | PASS | Fermeture et redimensionnement pendant un glisser NEXUS (`wt.x`) et PLASMA (`out.gain`) : gestes appariés, édition suivante = 1 transaction Undo |
| **ENG-TEXT** | PASS | 164 fragments traduits (7 lignes non affichées) ; 630 littéraux de 10 fichiers du moteur et du processeur sans mot français après traduction ; 4 messages réels affichés en anglais |
| **MICRO-COLON** | PASS | 1 152 littéraux de `ui/`, aucun espace avant le deux-points |
| UI04-AUTO, UI04-KEY, UI04-BIND, UI04-STATE | PASS | Sans régression |

Barrière locale : 112 critères, seul échec AUT-02 (connu), PASS. `git diff d2d08ac -- source/` vide, `plugin/` inchangé.

## 2. Changements de production

| Changement | Fichier | Raison |
|---|---|---|
| Valeur accessible des NEXUS et PLASMA = texte de la fenêtre de valeur (format D-5, avec unité) ; saisie textuelle acceptée ; plage numérique conservée | `ui/Components.cpp` (`NexusAccessibleValue`) | **EC-11** : VoiceOver lisait le nombre brut (« 0.005 » pour 5 ms) |
| Valeur accessible des SYNAPTIC = option peinte (libellé validé) | `ui/Components.cpp` | La valeur lue doit être celle affichée (AX-01) |
| Maj + F10 : menu contextuel (NEXUS, PLASMA) et liste (SYNAPTIC) | `ui/Components.cpp` | AX-MENU : les entrées MIDI Learn et Inspect n'étaient accessibles qu'au clic droit |
| Espace et Entrée activent les NEURAL CELL, actions et PANIC, de façon synchrone (même chemin qu'un clic) | `ui/Components.h/.cpp` | AX-03 : JUCE n'activait un bouton qu'à Entrée, en différé |
| Textes du moteur traduits à l'affichage : barre d'état, infobulles Undo / Redo, diagnostics, autonomie, états des liaisons | `ui/EngineText.h/.cpp`, `ui/r2/EngineText.inc` | **EC-29 = A** ; table générée depuis [B2-05-ENGINE-TEXT.csv](B2-05-ENGINE-TEXT.csv) |
| « Undo: », « Redo: », « Inspector: », « MIDI Learn: CC », « Symbiotic Core: » | `ui/` | Typographie anglaise (MICRO-COLON) |

Contrôles du contrôle :

- AX-01 rejoué avec l'ancienne valeur accessible : 607 écarts, par exemple « 0.005 » contre « 5 ms ». Le critère détecte
  bien EC-11.
- ENG-TEXT a trouvé lui-même deux fragments oubliés (« parametre », « parametre duplique »), ajoutés ensuite.
- Une contre-vérification par fréquences lexicales ne laisse que des faux positifs (MIDI, AUX, formant).

## 3. Textes du moteur (EC-29 = A)

- **Mécanisme.** Le moteur et le processeur restent inchangés (DSP FINAL LOCK). L'interface traduit chaque message en une
  passe, en remplaçant d'abord le fragment connu le plus long, entre limites de mot. Les parties variables (nombres,
  StableID, chemins, noms de preset) passent telles quelles.
- **Exemple.** « Etat refuse : etat ecrit par une version plus recente (format 99) : refuse, aucune lecture des formats
  futurs » devient « State rejected: state written by a newer version (format 99): rejected, future formats are never
  read ».
- **Statut.** Les 164 traductions sont **confirmées par le propriétaire** (2026-11-29). Chaque ligne reste réversible
  séparément.
- **Limite.** Un nom saisi par l'utilisateur qui contiendrait un fragment français connu (par exemple un preset nommé
  « banque ») serait traduit à l'affichage. La donnée elle-même n'est jamais modifiée.

## 4. Surfaces au pointeur seul (AX-03, partie DOC)

| Surface | Interaction au pointeur | Équivalent clavier | État |
|---|---|---|---|
| SYMBIOTIC CORE (PERFORMANCE) | Glisser X / Y | Flèches (Maj : fin) ; commandes numériques X, Y, Z (UI04-CORE) | Équivalent |
| Éditeur d'enveloppe (SOUND DESIGN) | Glisser des poignées | Les paramètres de l'enveloppe sont des NEXUS du même onglet (UI04-COV, AX-03) | Équivalent par les commandes ; éditeur non focalisable (R2-D) |
| Éditeur de courbe à points (forme Custom des LFO, courbe des routes) | Ajout et déplacement de points | **Aucun** : les points ne sont pas des paramètres | **Blocage EC-31** : R2-D (LFO), R2-E (routes) |
| Éditeur de banque (ENGINEERING, BANK LAB) | Dessin de la forme | Partiel : GENERATE, LOAD, IMPORT WAV ; pas de dessin au clavier | **Blocage EC-31** : R2-E |
| Vues réseau, XY, oscilloscope | Aucune (affichage) ; routes éditées par la table | Table des routes (boutons, listes) | Équivalent |

## 5. Limites et réserves

- **VoiceOver physique non exécuté** (partie PHYS d'AX-01 et d'INT-09). JUCE expose sous macOS la valeur par
  `getCurrentValueAsString()` (lu dans le code de JUCE 9.0.6). La lecture réelle reste à vérifier en recette.
- NX-08 compare le rendu propre du composant. Le zoom de l'éditeur est une transformation, donc les écarts sont
  identiques à 100 et 150 %. Le contraste de l'anneau de focus n'est pas mesuré (jugement visuel, SUBJ).
- AX-02 (ordre de tabulation) reste hors périmètre (lots C et E).
- RS-01 couvre NEXUS et PLASMA. Pour le Core et l'enveloppe, PB-02a et PB-02d restent des défauts majeurs, corrigés en
  R2-C et R2-D.

## 6. Verdict (2026-11-29, « go » du propriétaire)

**B2-05 clos : GO technique avec réserves.** La CI macOS confirme tous les critères (production 89, preuves 27, laboratoire 28). Réserves :

- recette VoiceOver ;
- EC-31 (éditeurs de courbe et de banque sans équivalent clavier) ;
- (levée) traductions du moteur : confirmées par le propriétaire.

# B2-04 — Étape 1 : application des 324 occurrences P1

Date : 2026-11-28. Norme : [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §4.3 (ordre
P1, P2/P3, M-1 ; un commit atomique par étape ; contrôles à chaque étape). Critère : **P1-APPLY**
([B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md), enregistré avant mesure). Plan de départ :
[B2-04-P1-APPLICATION.csv](B2-04-P1-APPLICATION.csv).

## 1. Périmètre et mécanisme

- Seules les 324 occurrences P1 (lexique validé LAB-A08) changent. Aucune occurrence P2/P3 ne change. Aucun littéral M-1
  ne change, sauf les recouvrements du §4, qui sont des occurrences P1.
- Un libellé est un **alias d'affichage**. Les noms hôtes, les StableID, les valeurs, les indices d'options,
  l'automation et l'état sauvegardé sont inchangés.
- Source unique : la table générée `ui/r2/Labels.inc` (`tools/gen_ui_labels.py`, contrôle `--check`).
- Commandes liées : `nomenclatureCaption` résout la référence (StableID), la famille graphique du référentiel (NEXUS S,
  NEXUS Micro, NEXUS XL, PLASMA V, PLASMA H, NEURAL, SYNAPTIC, SYNAPTIC TRACK pour les options), l'indice d'option et le
  libellé actuel.
- Textes hors registre (barre, titres, champs, états, unités) : `nomenclatureText`.
- Appariement : exact sur le libellé actuel ; à défaut, entrée unique de la référence dans sa famille et pour cette option.
  À clé égale, la variante d'emplacement prime sur l'entrée canonique. Le générateur encode désormais le rang des variantes
  (colonne « Occurrence ») : la priorité ne dépend plus de l'ordre de la table.

## 2. Résultat

Mesure locale (Linux, Xvfb), suite complète du wrapper : 101 critères, seul échec AUT-02 (connu), barrière PASS. La CI
macOS du commit d'application fait foi pour la plateforme officielle.

| Mesure P1-APPLY | Valeur |
|---|---|
| Occurrences P1 appliquées | **317 / 324** : 279 libellés de commandes (dont 1 par sa variante d'emplacement), 6 options, 32 textes hors registre |
| Sans élément de production (§3) | 7, liste fermée vérifiée par le test |
| Absentes, non appliquées | 0, 0 |
| Propositions P2/P3 affichées | 0 |
| Noms hôtes ou StableID modifiés, nombre d'options modifié | 0 / 703, 0 |
| Boutons hors registre renommés hors gabarit | 0 / 26 relevés |
| Exploration | 23 contextes, 662 états (algorithmes, modes, types, comme UI04-COV), 75 rendus réels |
| États du moteur parcourus | initial ; projet restauré avec armement et Drone (exécution suspendue) ; autorisé ; Panic ; rendu hors temps réel |

Contrôles de l'étape : `gen_ui_labels.py --check` identique ; UI04-CLIP PASS (4 804 commandes, 0 troncature) ; NC-G PASS
(0 libellé tronqué) ; UI04-OPS, AUT-08, TA-07w et HUD-DATA PASS. VIS-01 : CI du laboratoire.

Statut **P1-APPLY : PASS** sur les 317 occurrences qui ont un élément de production. Les 7 autres font l'objet de
l'écart EC-27. Ce n'est pas un PASS des 324.

## 3. Occurrences P1 sans élément de production (EC-27)

| Occurrences | Élément attendu | Production actuelle | Lot |
|---|---|---|---|
| `eng.group.network`, `eng.group.modulation`, `eng.group.banklab`, `eng.group.state`, `eng.group.tools` | Cinq groupes de navigation de l'ENGINEERING (DA-A10) | Dix onglets (FM NETWORK… CAPTURES / ASSETS). Renommer des onglets en groupes changerait la navigation | R2-E |
| `eng.view.neural`, `eng.view.table` | Bascule de vue NEURAL / TABLE des réseaux | Aucune bascule : vues tabulaires seules | R2-E |

`sound.cross.section.audio` (CROSS AUDIO) n'est pas reporté. Le référentiel le notait « — », mais l'onglet BUS / AUDIO
porte bien ce titre de section (« Cross Audio (post-chaînes) »), qui reçoit le libellé validé.

## 4. Recouvrements P1 / M-1

M-1 porte sur la microcopie **hors référentiel**. Quand un littéral de l'inventaire M-1 est une occurrence d'une entrée P1
(même texte, même fonction), le libellé P1 s'applique. La ligne M-1 est marquée « couverte par P1 » et ne sera pas
appliquée à l'étape M-1.

| Ligne M-1 (fichier, ligne de l'inventaire) | Texte | Libellé P1 appliqué |
|---|---|---|
| PerformanceView.cpp 266 | Note de balance | PRE-CHAIN (`perf.balance.note`) ; nom complet validé en infobulle |
| PerformanceView.cpp 356, 373 | autorisée | AUTHORIZED (`state.authorized`) |
| EngineeringView.cpp 839, 867 | accordée | AUTHORIZED (`state.authorized`, libellé actuel « autorisée / accordée ») |
| PerformanceView.cpp 359, 376 ; EngineeringView.cpp 841, 870 | hors temps réel (transport) | RENDER (`state.render`) |
| SoundDesignView.cpp 594 | Cross Audio (post-chaînes) | CROSS AUDIO (`sound.cross.section.audio`) |
| MainEditor.cpp 129 | Effective = Base (non modulé) | Champs EFFECTIVE et BASE (`inspector.*`). « (non modulé) » reste à M-1 |

« retirée » (diagnostics) reste à M-1 (« withdrawn »). Sa casse sera relue avec AUTHORIZED à l'étape M-1, dans le rendu réel
(règle de relecture des messages composés).

## 5. Précisions d'application

Ce sont des choix de mise en œuvre, réversibles. Ils restent dans le périmètre des occurrences validées.

| Sujet | Choix | Motif |
|---|---|---|
| `eng.matrix.port` | Le format validé (« › WT.FREQ » → « WT FREQ ») s'applique à toute la rangée d'en-têtes des ports de CROSS NETWORK (WT, WT FREQ, WT X…) | L'entrée désigne l'en-tête de colonne ; un seul en-tête au format R1 rendrait la rangée incohérente. Les autres en-têtes ne figurent ni en P2/P3 ni dans M-1 |
| `bar.authorize` | Le bouton Autoriser de la plaque Autonomy (Performance) reçoit aussi AUTHORIZE | Même action, même libellé, sans entrée propre ; l'inventaire M-1 le renvoyait au référentiel |
| `perf.core.status` | Le texte entier devient STATIC PREVIEW | Le libellé actuel du référentiel est la chaîne entière |
| Emplacement DRONE de la barre | Largeur = libellé au corps nominal + 75 px (au moins 96 px, comme avant) | La barre reste hors gabarit R1 (hauteur 22 px, gabarit futur). Avec 96 px fixes, DRONE se tronquait (NC-G : 276 cas) |
| Noms accessibles | Nom complet validé pour DRONE, les deux CAPTURE et RESTORE DRONE ; infobulle de PRE-CHAIN | Le libellé R1 est plus court que l'ancien texte, qui servait aussi de nom accessible |
| Identifiants de composants (OD-01) | `action:bar.drone`, `action:bar.authorize`, `action:sound.chain.capture`, `action:eng.captures.now`, `action:eng.state.drone` | Les deux captures partagent le libellé CAPTURE : les tests les distinguent par identifiant, indépendant du texte (ID-01) |

## 6. Tests mis à jour (chaîne affichée seulement, critère inchangé)

| Critère | Mise à jour |
|---|---|
| UI04-OPS | DRONE, AUTHORIZE, RESTORE DRONE ; les deux captures par identifiant de composant |
| AUT-08 | Bouton AUTHORIZE |
| TA-07w | Cellule DRONE |
| HUD-DATA | Ligne AUTONOMY, valeur AUTHORIZED |

Nouveau critère : **P1-APPLY** (`tests/wrapper/B204Tests.cpp`), ajouté à l'inventaire `tests/expected_results.txt`.

## 7. Suite

Étape 2 : P2/P3 par catégorie, avec les noms Z complets (Z-NAMES), `WT→FM` / `FM→WT` pour `cross.audio.am_dir`, les choix
D-7 et la mise à jour de LBL-TABLE. Étape 3 : M-1, sans les lignes couvertes par P1 (§4). Puis mesure CE-B2-09.

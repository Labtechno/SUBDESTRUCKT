# B2-04 — Étape 2 : application des occurrences P2/P3 (validation groupée)

Date : 2026-11-28. Norme : [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §4 (D-1 à D-8,
trois amendements, noms Z) et §4.3 (règles d'application). Critères : **B204-APPLY** et **Z-NAMES**
([B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md)). Étape précédente :
[B2-04-P1-APPLICATION-REPORT.md](B2-04-P1-APPLICATION-REPORT.md).

## 1. Table générée

- Les 1 890 propositions P2/P3 sont validées en bloc : DB2-03, décision du 2026-11-28. Le générateur
  `tools/gen_ui_labels.py` les marque validées, sans modifier le référentiel figé `R2-CONTROL-LABELS-R1.csv`.
- Les 23 amendements de l'addendum sont versionnés dans [B2-04-AMENDMENTS.csv](B2-04-AMENDMENTS.csv) et remplacent le
  libellé proposé de leurs références :
  - 16 noms Z complets ;
  - `cross.audio.am_dir` #0 et #1 : WT→FM, FM→WT ;
  - MODULATION conservé ;
  - STABLE ID ;
  - `pos`, `lin`, `bip` sans unité.
- Le générateur vérifie que chaque amendement désigne au moins une occurrence.
- Les arrêts ciblés sont versionnés dans [B2-04-HOLDS.csv](B2-04-HOLDS.csv). Leurs occurrences ne sont pas appliquées
  (validé = 0 dans la table) jusqu'à l'arbitrage (§4).
- Bilan : 2 214 occurrences, dont 2 196 validées et appliquées (324 P1, 1 872 P2/P3) et 18 en arrêt ciblé.
- **Appariement des commandes liées : exact seulement.** Le repli sur l'entrée unique d'une référence aurait remplacé des
  légendes contextuelles. Exemple : FM INDEX, posée sur une commande de route, deviendrait le libellé générique de son
  paramètre. Les textes hors registre gardent le repli, car leurs appels passent le libellé actuel du référentiel.
  P1-APPLY reste PASS avec l'appariement exact.

## 2. Résultat

Mesure locale (Linux, Xvfb) : 102 critères, seul échec AUT-02 (connu), barrière PASS. La CI macOS fait foi.

| Mesure B204-APPLY | Valeur |
|---|---|
| Occurrences validées appliquées | **2 186** : 1 554 libellés de commandes, 519 options, 113 textes hors registre |
| Sans élément de production (liste fermée) | 10 : les 7 de EC-27, plus `perf.macro.name`, `eng.matrix.self` et `state.refused` (§3) |
| Absentes, non appliquées, libellés peints hors table | 0, 0, 0 |
| Arrêt ciblé Z-NAMES | 18 options de type Z au libellé de production ; listes Z en gabarit R1 : 186 / 186 relevés ; troncatures 0 |
| P1-APPLY | PASS (317 / 324, inchangé) |
| UI04-CLIP, NC-G, NX-*, PLAS-*, UI04-OPS, PB-01c | PASS |

Statut : **B204-APPLY PASS** sur le périmètre appliqué. Le critère n'est **pas clos** tant que l'arrêt ciblé Z-NAMES n'est
pas arbitré (§4). **Z-NAMES : NON EXÉCUTÉ (arrêt ciblé)**. Il n'est pas inscrit à l'inventaire des résultats tant que les
noms ne sont pas appliqués.

## 3. Occurrences P2 sans élément distinct en production

| Occurrence | Constat |
|---|---|
| `perf.macro.name` | Nom de macro saisi par l'utilisateur et sauvegardé avec le preset. La proposition « (nom utilisateur) » décrit un contenu, pas un libellé |
| `eng.matrix.self` | Le jeton « self » n'est jamais affiché seul. Les légendes de route qui le contenaient reçoivent leurs propres libellés validés (DEPTH dans l'ENGINEERING, OPk FB dans le SOUND DESIGN) |
| `state.refused` | État DENIED : vocabulaire validé (texte d'état et peintre R1), mais aucune commande de production n'atteint l'état refusé |

Ces trois occurrences complètent l'écart EC-27.

## 4. Arrêt ciblé Z-NAMES (§4.1 de l'addendum) : DB2-13 soumise

Mesure dans le gabarit de production. Le champ R1 d'une liste SYNAPTIC TRACK de 168 px laisse **98 px** au nom de
l'option. Largeurs au corps des libellés, sous Linux (Xvfb) :

| Nom | px |
|---|---|
| SPECTRAL MUTATION | **104,3**, dépasse |
| HARMONIC FOCUS | 90,8 |
| HARMONIC SHIFT | 84,8 |
| HARMONIC MASK | 84,2 |
| HARMONIC FOLD | 82,6 |
| PHASE SCATTER | 81,3 |
| HARMONIC TILT | 75,7 |
| PHASE WARP | 65,3 |
| OFF | 19,7 |

- Un seul nom ne tient pas. Appliquer les noms ferait passer les deux listes au rendu 0.4.1, sans troncature mais hors
  gabarit R1.
- La règle de l'addendum s'applique : **arrêt ciblé**, sans abréviation implicite ni réduction typographique. Les 18
  options des deux listes gardent leur libellé de production (Off, Harmonic Fold…), qui tient dans le gabarit R1. La liste
  ne mêle pas deux casses.
- Les polices macOS diffèrent légèrement. La CI rapporte les mêmes relevés.

Décision demandée au propriétaire (DB2-13, [B2-DECISIONS-PENDING.md](../B2-DECISIONS-PENDING.md)) : élargir les deux
listes de type Z de l'onglet Z à 180 px (recommandé), ou les rendre en 0.4.1 avec les noms complets, ou choisir un autre
nom pour l'indice 3.

## 5. Précisions d'application (textes hors registre et valeurs)

| Sujet | Choix |
|---|---|
| `bar.quality` | QUALITY suivi de la valeur (« QUALITY Normal ») ; le nom de qualité n'est pas un libellé du référentiel |
| `bar.zoom` | Format « 100% » appliqué aux quatre crans de la même liste |
| `inspector.range` | RANGE, UNIT et DEFAULT, un champ par ligne du texte de l'Inspector. DEFAULT est conservé : la largeur le permet (D-7) |
| `inspector.cadence` | « RATES: » suivi d'un mot par cadence du paramètre (EVENT, CONTROL, AUDIO), forme validée « RATES: CONTROL, AUDIO » |
| `sound.chain.dst` | DESTRUCT 1 et DESTRUCT 2 (le libellé validé « DESTRUCT 1 / 2 » désigne les deux emplacements) |
| `eng.captures.clear` | CLEAR suivi de l'emplacement (CLEAR WT1 … CLEAR GL2) |
| `eng.matrix.preview` | OFF · ADD: D ou OFF · ADD: I selon la classe causale calculée |
| `perf.monitor.*` | Segments du sélecteur et titres des afficheurs correspondants (SCOPE, SPECTRUM, XY) |
| Unités `pos`, `lin`, `bip` | Valeurs affichées sans unité (fenêtres NEXUS et PLASMA, Inspector, valeur accessible) par une couche d'affichage (`displayValue`) ; `formatValue` du registre est inchangé (DSP FINAL LOCK). Champ UNIT de l'Inspector : « - » |
| Rendu 0.4.1 des NEURAL CELL | Même vocabulaire d'état que le rendu R1. Correction d'un résidu P1 : ce rendu affichait encore « ARMÉ » et « ACTIF » (§6) |

Effet constaté : sans l'unité « bip », la valeur de la BALANCE tient dans la fenêtre du gabarit R1. Le PLASMA horizontal
passe en R1. Mesure de EC-22 à la clôture (CE-B2-09).

## 6. Résidu P1 corrigé et limite du test

Le test P1-APPLY prouve que le texte validé est demandé par l'affichage (trace) ; il ne prouve pas l'absence d'un ancien
littéral sur un autre chemin de rendu. Le rendu 0.4.1 des NEURAL CELL gardait « ARMÉ » et « ACTIF » : corrigé ici. L'audit
des littéraux prévu par M1-APPLY (AUTO + AUDIT) couvrira aussi les libellés du référentiel.

## 7. Tests mis à jour (chaîne affichée ou géométrie, critère inchangé)

| Critère | Mise à jour |
|---|---|
| UI04-OPS | Libellés validés des opérations (PRESETS, SAVE…, UNDO…) ; titres accessibles inchangés jusqu'à M-1 |
| PB-01c | Double-clic au centre de la fenêtre de valeur réellement peinte (la fenêtre du gabarit R1 n'est plus au tiers droit) |
| LBL-TABLE | État de validation après la décision : 2 196 validées (324 P1, 1 872 P2/P3), 18 en arrêt ciblé, unités sans affichage. Changement de critère imposé par la décision DB2-03 du 2026-11-28 |

Nouveau critère : **B204-APPLY** (`tests/wrapper/B204Tests.cpp`), inscrit à l'inventaire.

## 8. Étape 2 bis : formats de valeur D-5 (nomenclature §6)

Les valeurs des paramètres affichées (fenêtres NEXUS et PLASMA, Inspector, menu de la commande, valeur accessible)
suivent les formats validés de [R2-CONTROL-NAMING-SPEC.md](../../R2-CONTROL-NAMING-SPEC.md) §6. Ces formats sont appliqués
par une couche d'affichage (`displayValue`). La valeur transmise à l'hôte, `formatValue` du registre (DSP FINAL LOCK) et
le texte de départ de la saisie numérique sont inchangés.

| Grandeur | Format appliqué | Exemples relevés |
|---|---|---|
| dB | 1 décimale, signe moins typographique, « −inf dB » sous −120 | 0.0 dB, −6.0 dB |
| Hz / kHz | 3 chiffres significatifs, kHz à partir de 1 000 Hz | 1.00 kHz |
| ms / s | entier en ms sous 1 s, 2 décimales en s au-delà | 250 ms, 5 ms, 1.00 s |
| rad | 2 décimales | 1.00 rad |
| st / ct | entier signé | +7 st, −12 ct |
| `lin`, `pos` | 2 décimales, sans unité | 0.00, 0.50 |
| `bip` | 2 décimales signées, sans unité | −0.25, 0.00 |
| ratio `:1` | 2 décimales et « : 1 » | 4.00 : 1 |
| Autres unités (`x`, `x f0`, `bit`, `cyc`, `dB/oct`) | texte du registre, inchangé (§6 ne les fixe pas) | 1.00 x |

- L'Inspector garde le domaine dans le champ UNIT (pos, lin, bip), comme le prévoit NAM-11 : « le domaine et la plage
  sont dans l'Inspector ».
- Les mesures (crête dBFS de la barre et de l'afficheur PEAK) gardent leur format. Elles relèvent de §6 « dBFS
  (mesure) » et seront traitées avec la microcopie (signe moins typographique), avec mise à jour de HUD-DATA.
- Effet constaté : les valeurs de la BALANCE (0.00) et d'OUT GAIN (−6.0 dB) tiennent dans les fenêtres des gabarits R1.
  Les deux PLASMA de la PERFORMANCE passent en R1. EC-22 est probablement levé, à confirmer par la mesure CE-B2-09.
- Contrôles : UI04-CLIP (valeurs extrêmes comprises), NC-G, NX-*, PLAS-*, B204-APPLY et P1-APPLY PASS ; barrière PASS.

## 9. Suite

- Étape 3 : microcopie M-1, sans les lignes couvertes par P1 (rapport P1 §4) ni par P2/P3, avec les mesures dBFS. Audit
  des littéraux.
- Clôture : mesure CE-B2-09 et arbitrage DB2-13.

## Mise à jour du 2026-11-29 : DB2-13 = A

L'arrêt ciblé Z-NAMES est levé : listes de type Z élargies à 180 px (champ R1 de 110 px), 18 options au nom validé
(critère Z-NAMES). Total appliqué : 2 204 occurrences sur 2 214, 10 sans élément de production (EC-27). Voir le
[rapport de clôture](B2-04-CLOSURE-REPORT.md).

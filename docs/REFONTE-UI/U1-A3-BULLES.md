# FM · Bulles d’aide FR et EN

**A3 · Temps 1 · À relire par le propriétaire**

Les aides des trois onglets expliquent comment relier les opérateurs, lire leur hauteur et les placer dans le mix.

Pour une première lecture, commencer par [la scène et les coulisses](#scene), puis [les liaisons](#liaisons) et [les hauteurs](#hauteurs). Les deux colonnes donnent les textes proposés. Les codes et les statuts restent dans ce document.

- **Repris** signifie que les deux titres et les deux phrases viennent sans changement du [catalogue](../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv) ou que la ligne de geste vient des [lignes validées](../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv).
- **Modifié** signale un changement même limité à un mot dans une langue. La proposition est locale à FM. Les autres pages gardent leurs aides.
- **Nouveau** désigne une aide ajoutée à FM, y compris les quatre propositions issues de l’[annexe TEXTES](U1-PLAN/TEXTES.md). Les mots visibles sur la page restent en anglais dans les deux langues, selon le [lexique](U1-LEXIQUE-EN.md).

Le document suit les [100 éléments F001 à F100 et les ajouts N20 à N28](U1-PLAN/INVENTAIRE.md). Pour les quatre opérateurs, remplacer `{n}` par 1, 2, 3 ou 4. Ainsi, sur OP3, « opérateur {n} » donne « opérateur 3 ». Chaque bulle vise l’opérateur survolé. Les exemples de valeurs des [maquettes](U1-FM-VISION.md) ne sont pas figés dans les textes.

## Navigation et gestes

| Élément et statut | Français | English |
|---|---|---|
| Accès FM <br> `ui.sd.tab.fm` · repris | **onglet FM** — Organise les quatre opérateurs, leur accord, leurs sources et leur matrice de modulation FM. | **FM tab** — Configure the four operators, their tuning, sources and FM modulation matrix. |
| Onglet 1 · **nouveau** | **NETWORK** | **NETWORK** |
| Onglet 2 · **nouveau** | **TUNING & SOURCE** | **TUNING & SOURCE** |
| Onglet 3 · **nouveau** | **PLAY & MIX** | **PLAY & MIX** |

Les sous-onglets ont seulement leur titre et le geste des onglets. La bulle couvre toute la part de la rangée attribuée au choix. Les intitulés de groupe reprennent l’aide de leur zone. Les traits de cadre et les chiffres d’échelle n’ajoutent aucune commande.

### Pied de la bulle selon la commande

| Élément et statut | Français | English |
|---|---|---|
| Onglets <br> `gest.tabs` · repris | Clic : ouvrir · Flèches gauche / droite : onglet voisin | Click: open · Left / Right arrows: next tab |
| STARTING STRUCTURE et WAVE des opérateurs <br> `gest.list` · repris | Clic : liste · Flèches : précédent / suivant | Click: list · Arrows: previous / next |
| Sélecteurs à crans <br> `gest.u1_detent` · repris | Tournez pour choisir un cran. Clic droit pour ouvrir la liste. Utilisez les flèches pour changer de cran et Suppr pour revenir au réglage par défaut. | Turn to select a step. Right-click to open the list. Use the arrow keys to change steps and Delete to restore the default. |
| Boutons continus et valeurs <br> `gest.knob` · repris | Glisser · Maj+glisser : fin · Molette · Double-clic : valeur par défaut · Double-clic sur la valeur : la saisir · Clic droit : menu | Drag · Shift+drag: fine · Wheel · Double-click: default · Double-click the value: type it · Right-click: menu |
| Anneaux, si disponibles <br> `gest.knob_mod` · repris | Alt+glisser : profondeur de la modulation · Maj+Alt+clic : Bipolar / Unipolar | Alt+drag: modulation depth · Shift+Alt+click: Bipolar / Unipolar |
| APPLY, LINK et REMOVE <br> `gest.action` · repris | Clic (gauche ou droit) : lancer · Entrée ou Espace : lancer | Click (left or right): run · Return or Space: run |

Les crans concernent SOURCE, TRANSFORMS, LOOP START et, par opérateur, TUNING, MOD, COUPL., PH MODE, SYNC, ENABLE et MUTE. Les cartes et les tracés ont leurs propres gestes ci-dessous. Le nom au-dessus du cadran donne la même aide que le cadran. La bande réservée au nom laisse les trois anneaux et leurs points accessibles.

## 1 · NETWORK

### Structure de départ

| Élément et statut | Français | English |
|---|---|---|
| F001 · STARTING STRUCTURE <br> F002 · PREVIEW <br> `ui.sd.fm.structure_preview` · **modifié** | **aperçu de structure FM** — Choisissez une des dix structures pour voir son schéma sans changer le son. APPLY remplace les liaisons FM. | **FM structure preview** — Choosing one of the ten structures shows its diagram without changing the sound. APPLY replaces the FM connections with that structure. |
| F003 · APPLY <br> `ui.sd.fm.structure_apply` · repris | **appliquer la structure FM** — Remplace uniquement les connexions entre les opérateurs FM par la structure affichée, en un pas d'UNDO. Les quantités et niveaux sont conservés ; une liaison à intensité nulle reste sans effet. | **apply FM structure** — Replaces only the connections between FM operators with the displayed structure, in one UNDO step. Amounts and levels are preserved; a connection with zero amount still has no effect. |

Dans l’aperçu, l’aide française raccourcie reprend le nom anglais du bouton APPLY. La phrase anglaise est inchangée. La liste et le dessin partagent cette aide. Seule la liste reçoit le geste de choix. Les dix noms restent Cascade, Dual Pair, Triple Stack, Fan Out, Diamond, Parallel, Dual Cross, Ring Network, Recursive Stack et Hybrid Mesh. L’ancienne aide `ui.sd.topology` suggère une application immédiate et ne convient pas à l’aperçu.

<a id="liaisons"></a>

### WHO TRANSFORMS WHOM? · réseau, flèches et valeurs

| Élément et statut | Français | English |
|---|---|---|
| F004 · N20 · `fm.network` · **nouveau** | **Réseau FM** — Glissez d’un opérateur à l’autre pour les relier. Plus la flèche est épaisse, plus la liaison est forte. | **FM network** — Drag from one operator to another to link them. A thicker arrow means a stronger link. |
| F004 · N20 · OP{n} · **nouveau** | **Opérateur {n}** — Le dessin montre l’onde de départ. Le nombre indique le rapport de fréquence. Cliquez pour choisir la source. | **Operator {n}** — The shape shows its starting wave. The number gives its frequency ratio. Click to select the source. |
| F005 · flèche OP{i} → OP{j} · **nouveau** | **Sens de la liaison** — La flèche va d’OP{i} vers OP{j}. Cliquez sur la flèche pour choisir la liaison. | **Link direction** — The arrow runs from OP{i} to OP{j}. Click the arrow to select the link. |
| F005 · flèche en boucle · **nouveau** | **Boucle sur OP{n}** — OP{n} peut transformer son propre son. Cliquez sur la boucle pour la choisir. | **OP{n} feedback** — OP{n} can shape its own sound. Click the loop to select it. |
| F005 · chiffre sur la flèche · **nouveau** | **Intensité de la liaison** — Glissez le nombre vers le haut ou le bas. Maintenez Maj pour affiner. Double-cliquez pour saisir une valeur. | **Link intensity** — Drag the number up or down. Hold Shift for finer changes. Double-click to enter a value. |
| F005 · menu de la flèche et du chiffre · **nouveau** | Clic droit pour saisir l’intensité ou retirer la liaison. | Right-click to enter the intensity or remove the link. |
| F005 · double-clic sur la flèche · **nouveau** | Double-cliquez pour créer la liaison proposée ou saisir l’intensité d’une liaison existante. | Double-click to create the suggested link or enter the intensity of an existing link. |
| F006 · glissement depuis OP{n} · **nouveau** | **Créer une liaison** — Glissez jusqu’à un autre opérateur ou revenez sur OP{n} pour créer une boucle. Relâchez dans le vide pour annuler. | **Create a link** — Drag to another operator or back to OP{n} to create a loop. Release over empty space to cancel. |
| N21 · TO THE MIX · **nouveau** | **Vers le mix** — Un trait vers le bas indique que le son de cet opérateur rejoint directement le mix. | **To the mix** — A line down means this operator feeds the mix directly. |
| Réseau · clavier · **nouveau** | Flèches pour changer d’opérateur. Tab et Maj+Tab pour parcourir ses liaisons. Entrée pour relier ou saisir l’intensité. | Use the arrows to move between operators. Tab and Shift+Tab cycle through their links. Press Return to link or enter the intensity. |

Sur une flèche sans effet, utiliser l’état correspondant ci-dessous. Le survol conserve la valeur de la liaison. Seul le chiffre sur la flèche reçoit le geste de réglage vertical.

### SELECTED LINK et ALL LINKS

| Élément et statut | Français | English |
|---|---|---|
| F007 · SOURCE <br> `ui.sd.fm.source` · **modifié** | **opérateur qui transforme** — Opérateur dont le signal transforme la destination. Le choisir ne modifie pas le réseau. LINK crée la liaison. | **modulating operator** — Operator whose signal transforms the destination. Selecting it leaves the network unchanged. LINK creates the link. |
| F008 · TRANSFORMS <br> `ui.sd.fm.destination` · **modifié** | **opérateur transformé** — Opérateur transformé par la source. Le choisir ne modifie pas le réseau. LINK crée la liaison. | **modulated operator** — Operator transformed by the source. Selecting it leaves the network unchanged. LINK creates the link. |
| F009–F024 · INTENSITY · 12 paires distinctes <br> `fm.op{i}_op{j}.depth` · repris | **modulation de OP{j} par OP{i}** — Force avec laquelle OP{i} module OP{j}, de 0 à 8 rad : plus haut, plus d'harmoniques et un son plus brillant ; sans effet tant que la liaison n'existe pas dans le réseau. | **OP{i} → OP{j} modulation** — How strongly OP{i} modulates OP{j}, from 0 to 8 rad: higher gives more harmonics and a brighter sound; no effect until the link exists in the network. |
| F009–F024 · INTENSITY · 4 boucles <br> `fm.op{n}_op{n}.depth` · repris | **rétroaction de OP{n}** — Force avec laquelle OP{n} se module lui-même, de 0 à 8 rad : un peu ajoute des harmoniques, beaucoup rend le son bruité ; sans effet tant que la liaison n'existe pas dans le réseau. | **OP{n} feedback** — How strongly OP{n} modulates itself, from 0 to 8 rad: a little adds harmonics, a lot makes the sound noisy; no effect until the link exists in the network. |
| F025 · LINK <br> `ui.eng.net.connect` · repris | **relier** — Fait cette liaison, en un pas d'UNDO. | **connect** — Makes this link, in one UNDO step. |
| F026 · REMOVE <br> `ui.eng.net.remove` · repris | **défaire la liaison** — Défait cette liaison, en un pas d'UNDO ; sa profondeur reste réglée pour la prochaine fois. | **remove the link** — Removes this link, in one UNDO step; its depth stays set for next time. |
| N22 · ALL LINKS · `fm.grid` · **nouveau** | **Toutes les liaisons** — Lisez la source en ligne et l’opérateur transformé en colonne. Les boucles sont sur la diagonale. | **All links** — Rows show sources. Columns show the operators they affect. Loops run down the diagonal. |
| N22 · case OP{i} → OP{j} · **nouveau** | **OP{i} → OP{j}** — Cliquez pour choisir cette paire. Réglez sa force avec INTENSITY. | **OP{i} → OP{j}** — Click to select this pair. Use INTENSITY to set its strength. |
| N22 · case diagonale · **nouveau** | **Boucle sur OP{n}** — Cliquez pour choisir la boucle de cet opérateur. Réglez sa force avec INTENSITY. | **OP{n} feedback** — Click to select this operator’s loop. Use INTENSITY to set its strength. |

Les deux sélecteurs reprennent les propositions de l’annexe TEXTES avec LINK. Dans les 16 cases, `{i}` désigne la source et `{j}` la destination. La sélection seule conserve le son. La case, la flèche et le bouton INTENSITY désignent la même paire. Le geste du bouton reste réservé au bouton.

| Source ↓ / destination → | OP1 | OP2 | OP3 | OP4 |
|---|---|---|---|---|
| OP1 | `fm.op1_op1.depth` | `fm.op1_op2.depth` | `fm.op1_op3.depth` | `fm.op1_op4.depth` |
| OP2 | `fm.op2_op1.depth` | `fm.op2_op2.depth` | `fm.op2_op3.depth` | `fm.op2_op4.depth` |
| OP3 | `fm.op3_op1.depth` | `fm.op3_op2.depth` | `fm.op3_op3.depth` | `fm.op3_op4.depth` |
| OP4 | `fm.op4_op1.depth` | `fm.op4_op2.depth` | `fm.op4_op3.depth` | `fm.op4_op4.depth` |

### État de la paire et départ des boucles

| Élément et statut | Français | English |
|---|---|---|
| Paire absente · LINK · **nouveau** | **Opérateurs non reliés** — L’intensité est mémorisée. Cliquez sur LINK pour créer la liaison. | **Not linked** — The intensity is stored. Click LINK to create the link. |
| INTENSITY sans liaison <br> `reason.no_route` · repris | pas de liaison : profondeur gardée, sans effet | no route: depth kept, no effect |
| Liaison présente, désactivée · **nouveau** | **Liaison coupée** — La liaison existe. Son intensité est conservée. | **Link off** — The link is still there. Its intensity is stored. |
| Liaison présente, réglage à zéro · **nouveau** | **Intensité à zéro** — La liaison existe. Son intensité de départ est nulle. | **Zero intensity** — The link exists. Its starting intensity is zero. |
| Liaison active et effet établi · **nouveau** | **Opérateurs reliés** — La source transforme le son de la destination. | **Linked** — The source shapes the destination’s sound. |
| F004 · N22 · pointillé · **nouveau** | **Sans effet ici** — Cette liaison ou cet opérateur ne change pas le son avec les réglages actuels. | **No effect here** — This link or operator has no effect on the sound with the current settings. |
| F027 · LOOPS · LOOP START <br> `fm.fb_mode` · repris | **départ des boucles FM** — CONTINUOUS conserve l'historique des boucles ; NOTE RESET le remet à zéro à chaque note, pour des attaques plus reproductibles. Utile lorsqu'une boucle de rétroaction existe. | **FM feedback loop start** — CONTINUOUS preserves the loop history; NOTE RESET clears it at each note for more reproducible attacks. Useful when a feedback loop is present. |
| LOOPS · légende · **nouveau** | **Boucles du réseau** — Ce réglage agit sur les boucles du réseau. | **Network loops** — This setting affects the loops in the network. |
| LOOPS · exemple local · **nouveau** | Ici, OP{i} → OP{j}. | Here, OP{i} → OP{j}. |

Le pointillé exige une absence d’effet établie. Une intensité de départ nulle peut être modulée. Dans le doute, conserver la paire et sa valeur seules. Pour LOOPS, citer une paire uniquement si une seule liaison FM retardée utile est identifiée. Aucun exemple fixe.

### WAVE · écran commun aux trois onglets

| Élément et statut | Français | English |
|---|---|---|
| N23 · FM WAVE · WAVE · **nouveau** | **Onde FM** — Comparez le son du réseau au sinus de la note jouée. | **FM wave** — Compare the network’s output with a sine wave at the played pitch. |
| N23 · SINE · **nouveau** | **Sinus de référence** — La courbe grise suit la hauteur de la note. Elle sert de repère. | **Reference sine** — The grey curve follows the pitch of the note. Use it as a guide. |
| N23 · FM OUTPUT · **nouveau** | **Sortie FM** — La courbe orange montre le signal FM. Elle combine les côtés gauche et droit. | **FM output** — The orange curve shows the FM signal. It combines the left and right channels. |
| N23 · sans hauteur de référence · **nouveau** | Jouez une note pour voir le sinus de référence. | Play a note to see the reference sine wave. |
| N23 · signal indisponible · **nouveau** | Le signal FM n’est pas disponible pour le moment. | The FM signal is currently unavailable. |
| N05 · choix de vue <br> `ui.u1.wt.views` · repris | **Vue de l’onde** — Choisissez WAVE, HARMONICS ou 3D. Une seule vue s’affiche à la fois. | **Wave view** — Choose WAVE, HARMONICS or 3D. One view is shown at a time. |
| N05 · HARMONICS <br> `ui.u1.wt.harmonics` · **modifié** | **Harmoniques** — Comparez les harmoniques du son FM au sinus de référence. | **Harmonics** — Compare the harmonics in the FM sound with the reference sine wave. |
| N05 · 3D <br> `ui.u1.wt.prism` · **modifié** | **Vue 3D** — Retrouvez l’onde FM et le sinus de référence en profondeur. | **3D view** — See the FM wave and the reference sine wave in depth. |
| WAVE, HARMONICS et 3D <br> `gest.u1_view` · repris | Cliquez sur une vue ou choisissez-la avec les flèches. | Click a view or use the arrow keys to select it. |
| BASE et EFF · réseau, hauteurs et scène <br> `ui.u1.wt.values` · repris | **Valeurs** — BASE indique votre réglage. EFF indique la valeur après modulation quand elle est disponible. | **Values** — BASE shows your setting. EFF shows the value after modulation when available. |
| N23 · EFF sur FM WAVE · **nouveau** | L’écran suit la sortie réelle du réseau FM. | The display follows the actual output of the FM network. |

Chaque bouton de vue occupe un tiers de la rangée de choix. Les références WAVETABLE des deux aides modifiées indiquent leur origine. Leur version FM décrit la même comparaison dans les trois vues. L’absence de hauteur de référence et l’indisponibilité du signal sont deux états distincts. Changer de vue laisse le son inchangé.

<a id="hauteurs"></a>

## 2 · TUNING & SOURCE

### PITCHES · RATIOS · RELATIVE TO THE PLAYED NOTE

| Élément et statut | Français | English |
|---|---|---|
| N24 · règle · `fm.ratio` · **nouveau** | **Hauteur des opérateurs** — Sur une ligne, le son tend à être harmonique. Entre les lignes, il peut être métallique. | **Operator pitches** — On a line, the sound tends to be harmonic. Between lines, it can sound metallic. |
| N24 · NOTE et échelle · **nouveau** | **Note jouée** — ×1 correspond à la note jouée. Chaque fois que le nombre double, le son monte d’une octave. | **Played note** — ×1 is the pitch of the note you play. Each doubling raises the pitch by one octave. |
| N24 · onde et position · **nouveau** | **Hauteur d’OP{n}** — Le dessin montre l’onde choisie. La position indique la hauteur d’OP{n} avant modulation. | **OP{n} pitch** — The shape shows the selected wave. The position shows OP{n}’s pitch before modulation. |
| N24 · hauteur de référence manquante · **nouveau** | Jouez une note pour situer cet opérateur sur la règle. | Play a note to place this operator on the scale. |
| N24 · hors échelle · **nouveau** | La hauteur de cet opérateur est hors de la plage de ×0,25 à ×16. | This operator’s pitch is outside the ×0.25 to ×16 range. |
| N24 · pointillé · **nouveau** | Cet opérateur ne change pas le son avec les réglages actuels. | This operator has no effect on the sound with the current settings. |

Les lignes harmoniques correspondent aux multiples entiers de la note. Les repères ×0,25 et ×0,5 indiquent les octaves inférieures. Ne pas demander une note si le rapport reste calculable, par exemple en mode RATIO avec OFFSET à zéro. En mode FIXED, éviter de présenter le réglage RATIO comme la hauteur jouée.

### N25 · rôle d’OP{n} dans les deux onglets à quatre cartes

| Élément et statut | Français | English |
|---|---|---|
| heard in the mix · **nouveau** | **Dans le mix** — Le son d’OP{n} rejoint directement le mix. | **Heard in the mix** — OP{n} feeds the mix directly. |
| transforms OP{j} · **nouveau** | **Transforme OP{j}** — OP{n} modifie le son d’OP{j}. Suivez la flèche dans NETWORK. | **Transforms OP{j}** — OP{n} shapes the sound of OP{j}. Follow the arrow in NETWORK. |
| transforms OP{j} and OP{k} · exemple · **nouveau** | **Plusieurs destinations** — OP{n} transforme les opérateurs indiqués. Suivez les flèches dans NETWORK. | **Multiple destinations** — OP{n} shapes the sound of the operators shown. Follow the arrows in NETWORK. |
| Deux rôles établis · **nouveau** | **Dans le mix et dans le réseau** — Vous entendez OP{n} dans le mix. Il transforme aussi le son des opérateurs indiqués. | **In the mix and in the network** — You hear OP{n} in the mix. It also shapes the sound of the operators shown. |
| no effect here (see NETWORK) · **nouveau** | **Sans effet ici** — OP{n} ne change pas le son pour le moment. Vérifiez ses liaisons dans NETWORK. | **No effect here** — OP{n} has no effect on the sound right now. Check its links in NETWORK. |
| Rôle indirect · aide générale · **nouveau** | **Rôle d’OP{n}** — Consultez NETWORK pour voir les liaisons d’OP{n}. | **OP{n}’s role** — See NETWORK for OP{n}’s links. |

Nommer les destinations confirmées dans l’ordre des numéros, une seule fois chacune. Une sortie directe silencieuse peut toujours transformer le son ailleurs. Un rôle incertain ne reçoit aucune conclusion sur le son. Ces aides n’ajoutent aucun sous-titre à la maquette.

### TUNING · F028–F051

Six réglages par carte. OP1 couvre F028–F033, OP2 F034–F039, OP3 F040–F045 et OP4 F046–F051.

| Élément et statut | Français | English |
|---|---|---|
| TUNING <br> `op{n}.tune` · repris | **mode d'accord de l'opérateur {n}** — RATIO : l'opérateur {n} suit la note jouée, multipliée par RATIO ; FIXED : il garde la fréquence FIXED, quelle que soit la note. | **operator {n} tuning mode** — RATIO: operator {n} follows the played note, multiplied by RATIO; FIXED: it keeps the FIXED frequency whatever the note. |
| RATIO <br> `op{n}.ratio` · repris | **rapport de fréquence de l'opérateur {n}** — Fréquence de l'opérateur {n} par rapport à la note jouée, quand TUNING est sur RATIO : 1.00 = même hauteur, 2.00 = une octave au-dessus. | **operator {n} frequency ratio** — Frequency of operator {n} relative to the played note when TUNING is RATIO: 1.00 = same pitch, 2.00 = one octave up. |
| FIXED <br> `op{n}.fixed` · repris | **fréquence fixe de l'opérateur {n}** — Fréquence de l'opérateur {n} quand TUNING est sur FIXED, de 0,01 Hz à 20 kHz : très basse, il agit comme un LFO sur ce qu'il module. | **operator {n} fixed frequency** — Frequency of operator {n} when TUNING is FIXED, from 0.01 Hz to 20 kHz: very low, it acts like an LFO on what it modulates. |
| COARSE <br> `op{n}.coarse` · repris | **accord de l'opérateur {n}** — Transpose l'opérateur {n} de -48 à +48 demi-tons, en RATIO comme en FIXED. | **operator {n} tuning** — Transposes operator {n} from -48 to +48 semitones, in RATIO as in FIXED. |
| FINE <br> `op{n}.fine` · repris | **accord fin de l'opérateur {n}** — Désaccorde finement l'opérateur {n}, de -100 à +100 cents. | **operator {n} fine tuning** — Fine-tunes operator {n} from -100 to +100 cents. |
| OFFSET <br> `op{n}.offset` · repris | **décalage en hertz de l'opérateur {n}** — Ajoute de -2000 à +2000 Hz à la fréquence de l'opérateur {n}, le même écart sur tout le clavier : battements et sons inharmoniques. | **operator {n} frequency offset** — Adds -2000 to +2000 Hz to the frequency of operator {n}, the same shift across the whole keyboard: beating and inharmonic tones. |

### SOURCE · F052–F063

Trois réglages par carte. OP1 couvre F052–F054, OP2 F055–F057, OP3 F058–F060 et OP4 F061–F063.

| Élément et statut | Français | English |
|---|---|---|
| WAVE <br> `op{n}.wave` · **modifié** | **forme d'onde de l'opérateur {n}** — Choisissez une des neuf formes d’onde. Avec Wavetable, WT X et WT Y placent l’opérateur {n} dans la banque. | **operator {n} waveform** — Choose one of nine waveforms. With Wavetable, WT X and WT Y set operator {n}’s position in the bank. |
| WT X <br> `op{n}.wt_x` · repris | **position X de l'opérateur {n} dans la table d'ondes** — Position X dans la banque de la table d'ondes quand WAVE est sur WT, sans les transformations Z ; sans effet avec les autres formes. | **operator {n} wavetable position X** — X position in the wavetable bank when WAVE is WT, without the Z transforms; no effect with the other waveforms. |
| WT Y <br> `op{n}.wt_y` · repris | **position Y de l'opérateur {n} dans la table d'ondes** — Position Y dans la banque de la table d'ondes quand WAVE est sur WT, sans les transformations Z ; sans effet avec les autres formes ni sur une banque d'une seule rangée. | **operator {n} wavetable position Y** — Y position in the wavetable bank when WAVE is WT, without the Z transforms; no effect with the other waveforms or on a single-row bank. |

La liste WAVE garde les neuf choix du registre, Sine, Triangle, Saw, Pulse, Folded Sine, Asymmetric, Phase Distorted, Harmonic et Wavetable. L’aide proposée remplace les abréviations de l’ancienne énumération. WT désigne Wavetable dans les deux aides reprises. Chaque opérateur garde ses coordonnées.

### Raisons du pointillé dans TUNING & SOURCE

| Élément et statut | Français | English |
|---|---|---|
| RATIO · **nouveau** | TUNING est sur FIXED. La fréquence fixe détermine la hauteur de départ. | TUNING is set to FIXED. The fixed frequency sets the starting pitch. |
| FIXED · **nouveau** | TUNING est sur RATIO. La hauteur suit la note jouée. | TUNING is set to RATIO. The pitch follows the note you play. |
| WT X et WT Y · autre onde · **nouveau** | Choisissez Wavetable dans WAVE pour utiliser ce réglage. | Choose Wavetable under WAVE to use this control. |
| WT X · banque à une colonne · **nouveau** | La banque n’a qu’une colonne. WT X reste sans effet. | The bank has only one column. WT X has no effect. |
| WT Y · banque à une rangée · **nouveau** | La banque n’a qu’une rangée. WT Y reste sans effet. | The bank has only one row. WT Y has no effect. |
| WT X ou WT Y · axe sans variation confirmée · **nouveau** | Les ondes de la banque ne changent pas sur cet axe. | The waves in this bank do not change along this axis. |

<a id="scene"></a>

## 3 · PLAY & MIX

### MIX · STAGE · BACKSTAGE

| Élément et statut | Français | English |
|---|---|---|
| N26 · STAGE · `fm.stage` · **nouveau** | **Scène** — Glissez une boule vers vous pour monter le niveau. Éloignez-la pour le baisser. Déplacez-la à gauche ou à droite pour placer le son. | **Stage** — Drag a ball closer to raise the level or farther away to lower it. Move it left or right to pan the sound. |
| N26 · YOU · **nouveau** | **Votre place** — Vous êtes ici. Plus une boule est proche de vous, plus son niveau est élevé. | **Your position** — You are here. The closer a ball is to you, the higher its level. |
| N27 · boule OP{n} · **nouveau** | **Placer OP{n}** — Glissez la boule pour régler LVL et PAN ensemble. Les deux boutons permettent de les régler séparément. | **Place OP{n}** — Drag the ball to set LVL and PAN together. Use the two knobs to adjust them separately. |
| N28 · BACKSTAGE · **nouveau** | **Coulisses** — Ces opérateurs ont un niveau à zéro. Ils peuvent encore transformer le son des autres. | **Backstage** — These operators have their level set to zero. They can still shape the sound of other operators. |
| N28 · boule en coulisses · **nouveau** | **Faire entrer OP{n}** — Glissez OP{n} sur la scène pour choisir son niveau et sa place. S’il est coupé, il reste coupé. | **Bring OP{n} on stage** — Drag OP{n} onto the stage to set its level and position. If it’s off or muted, it stays that way. |
| N27 · boules écartées · **nouveau** | **Boules côte à côte** — Les boules proches s’écartent pour que vous puissiez les saisir séparément. Leurs réglages restent les mêmes. | **Balls side by side** — Nearby balls move apart so you can grab each one separately. Their settings stay the same. |
| N27 · pendant le glissement · **nouveau** | La boule saisie suit le pointeur. Les autres reprennent leur place. | The ball you drag follows the pointer. The others return to their positions. |
| Q5 · MUTE sur ON, ENABLE sur ON · **nouveau** | **OP{n} en sourdine** — MUTE coupe le son direct d’OP{n}. Son niveau et sa place restent mémorisés. Il peut encore transformer les autres. | **OP{n} muted** — The level and position are saved. MUTE silences OP{n} in the mix. It can still shape the other operators. |
| Q5 · ENABLE sur OFF · **nouveau** | **OP{n} désactivé** — Le niveau et la place restent mémorisés. OP{n} reste désactivé, sans son ni modulation. | **OP{n} off** — The level and position are saved. OP{n} stays off, with no sound or modulation. |
| Q5 · les deux coupures · **nouveau** | Pour lever les deux coupures, activez ENABLE et désactivez MUTE. | Turn ENABLE on and MUTE off to let OP{n} play again. |
| N04 · pointillé · **nouveau** | Le réglage est conservé. Il reste sans effet ici. | Your setting is saved. It has no effect here. |

**Q5 et Q5b.** L’appartenance aux coulisses dépend uniquement de LVL à zéro. Une boule déplacée garde l’état de MUTE et d’ENABLE. Si les deux coupures s’appliquent, retenir l’aide ENABLE sur OFF et la ligne des deux coupures. La scène indique les réglages, sans mesurer le volume sonore. Une boule coupée porte l’indication existante.

Quand des boules se recouvrent, elles gardent leur numéro et s’écartent horizontalement dans l’ordre des opérateurs. L’espacement visuel d’un diamètre plus 4 px ne modifie ni LVL ni PAN. L’aide sur l’écartement s’ajoute à celle de la boule concernée. Elle ne s’applique pas aux coulisses.

### INTERACTIONS · F064–F075

OP1 couvre F064–F066, OP2 F067–F069, OP3 F070–F072 et OP4 F073–F075.

| Élément et statut | Français | English |
|---|---|---|
| MOD <br> `op{n}.mode` · **modifié** | **type de modulation de l'opérateur {n}** — PM garde la hauteur. LINEAR FM peut désaccorder l’opérateur {n}. THROUGH-ZERO FM laisse sa fréquence passer par zéro. EXPONENTIAL FM la fait varier par octaves. | **operator {n} modulation type** — PM keeps the pitch steady. LINEAR FM can detune operator {n}. THROUGH-ZERO FM lets its frequency cross zero. EXPONENTIAL FM varies it in octaves. |
| COUPL. <br> `op{n}.ac` · repris | **couplage de la modulation de l'opérateur {n}** — Modulation que l'opérateur {n} envoie aux autres : DC telle quelle ; AC sans sa part continue ni très lente (sous 5 Hz), pour ne pas désaccorder ceux qu'il module. | **operator {n} modulation coupling** — Modulation that operator {n} sends to the others: DC as is; AC without its constant or very slow part (below 5 Hz), so it does not detune the ones it modulates. |
| CHAR <br> `op{n}.char` · **modifié** | **grain numérique de l'opérateur {n}** — Ajoute du grain à l’onde de l’opérateur {n}. Montez GLOBAL GRAIN pour accentuer ce grain sur l’ensemble des opérateurs. | **operator {n} digital grit** — Adds grit to operator {n}’s wave. Raise GLOBAL GRAIN to bring out the grit across all operators. |

### START · F076–F087

OP1 couvre F076–F078, OP2 F079–F081, OP3 F082–F084 et OP4 F085–F087.

| Élément et statut | Français | English |
|---|---|---|
| PH MODE <br> `op{n}.phase_mode` · **modifié** | **départ de l'opérateur {n} à chaque note** — À chaque note, FREE laisse l’onde continuer. RETRIGGER la fait repartir du début. RANDOM choisit un point de départ au hasard. | **operator {n} phase start** — On each note, FREE lets the wave continue. RETRIGGER restarts it from the beginning. RANDOM picks a starting point at random. |
| SYNC <br> `op{n}.sync` · repris | **synchro de l'opérateur {n}** — WT : l'opérateur {n} repart du début de son cycle à chaque cycle de la table d'ondes, le son « déchiré » de la synchro dure ; OFF : libre. | **operator {n} sync** — WT: operator {n} restarts its cycle at each wavetable cycle, the torn sound of hard sync; OFF: free-running. |
| ENABLE <br> `op{n}.enable` · repris | **mise en service de l'opérateur {n}** — OFF : l'opérateur {n} s'arrête complètement, sans son ni modulation. | **operator {n} on/off** — OFF: operator {n} stops completely, with no sound and no modulation. |

### TO THE MIX · F088–F099

OP1 couvre F088–F090, OP2 F091–F093, OP3 F094–F096 et OP4 F097–F099.

| Élément et statut | Français | English |
|---|---|---|
| LVL <br> `op{n}.level` · repris | **volume de l'opérateur {n}** — Ce qu'on entend de l'opérateur {n}, de 0 à 1, sans changer la force avec laquelle il module les autres. | **operator {n} level** — How much of operator {n} you hear, from 0 to 1, without changing how strongly it modulates the others. |
| PAN <br> `op{n}.pan` · repris | **panoramique de l'opérateur {n}** — Place l'opérateur {n} dans l'image stéréo, de -1 (gauche) à +1 (droite), sans changer sa modulation. | **operator {n} pan** — Places operator {n} in the stereo image, from -1 (left) to +1 (right), without changing its modulation. |
| MUTE <br> `op{n}.mute` · repris | **silence de l'opérateur {n}** — ON : l'opérateur {n} ne s'entend plus, mais il continue de moduler les autres. | **operator {n} mute** — ON: operator {n} is no longer heard, but it keeps modulating the others. |

### CHARACTER et raisons du pointillé

| Élément et statut | Français | English |
|---|---|---|
| F100 · GLOBAL GRAIN <br> `fm.char_master` · repris | **grain numérique global du FM** — Dose le grain réglé par CHAR sur chaque opérateur ; sans effet si tous les CHAR sont à 0. À 0, supprime ce grain. | **FM digital grit master** — Scales the digital grit set by each operator's CHAR; no effect if all four CHAR controls are at 0. At 0, removes this grit. |
| Légende de GLOBAL GRAIN · repris | Dose les CHAR des opérateurs. Tous à 0 : aucun grain ajouté. | Scales the operators' CHAR. All at 0: no grain added. |
| MOD · aucune entrée active · **nouveau** | OP{n} ne reçoit aucune modulation. | OP{n} receives no modulation. |
| COUPL. · aucune sortie utile · **nouveau** | La modulation envoyée par OP{n} ne change pas le son ici. | The modulation sent by OP{n} has no effect on the sound here. |
| LVL · sortie FM absente du mix · **nouveau** | La sortie FM ne rejoint pas le mix pour le moment. | The FM output is currently out of the mix. |
| PAN · niveau nul sans modulation utile · **nouveau** | Montez LVL pour entendre où se place OP{n}. | Raise LVL to hear where OP{n} sits in the mix. |
| GLOBAL GRAIN · aucun CHAR utile · **nouveau** | Pour entendre le grain, montez CHAR sur un opérateur qui agit sur le son. | To hear the grit, raise CHAR on an operator that affects the sound. |

La légende de GLOBAL GRAIN reprend le [§ 4 du lexique](U1-LEXIQUE-EN.md) et la maquette. La bulle F100 reste celle du catalogue. Le nom GLOBAL GRAIN remplace l’ancien renvoi à CHAR M dans les quatre aides CHAR. MOD et PH MODE reprennent les noms complets de leurs crans. Le volume général `fm.volume` n’appartient pas à cette page.

## Lignes communes d’état

| Élément et statut | Français | English |
|---|---|---|
| État seul <br> `state.inactive` · repris | INACTIF | INACTIVE |
| État et raison établie <br> `state.inactive_why` · repris | INACTIF : {} | INACTIVE: {} |
| Affectation MIDI <br> `state.learn` · repris | MIDI Learn : CC{} | MIDI Learn: CC{} |
| Modification en cours <br> `state.change` · repris | Modification : {} | Change: {} |

Les accolades vides reçoivent la raison, le numéro ou la valeur déjà fournis par le produit. N’afficher que la raison qui s’applique. Si l’effet reste incertain, garder la valeur seule. Un opérateur muet dans le mix peut encore moduler. Ne pas déduire qu’il est sans effet du seul fait qu’il se trouve en coulisses.

## Portée de la relecture

Les formulations à relire portent sur les trois onglets, les écrans, les gestes du réseau, les indications de rôle, la scène et ses états, ainsi que les changements locaux de STARTING STRUCTURE et PREVIEW, SOURCE, TRANSFORMS, HARMONICS, 3D, WAVE, MOD, CHAR et PH MODE. Les titres anglais et les choix existants sont conservés.

Références de contrôle · [consigne A3 et Q5](CONSIGNE-CODEX-U1-A3.md) · [affichages F1 à F8](U1-PLAN/AFFICHAGES.md) · [conditions d’effet](U1-PLAN/PERTINENCE.md) · [NETWORK](maquettes/U1-FM-ONGLET1-V1.png) · [TUNING & SOURCE](maquettes/U1-FM-ONGLET2-V1.png) · [PLAY & MIX](maquettes/U1-FM-ONGLET3-V2.png).

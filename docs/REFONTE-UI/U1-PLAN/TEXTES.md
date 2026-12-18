# U1 · 5 et 6 — Textes soumis à validation

[Plan](../U1-PLAN.md) · Propositions de lecture. **Aucune de ces aides n’est en service.** Le propriétaire valide les deux langues. Claude complète le lexique s’il manque un mot d’écran. Les propositions de ce document ne valent pas traduction approuvée.

## 5.1 · Dictionnaire de l’écran

Utiliser la **colonne Produit entière** du [lexique](../U1-LEXIQUE-EN.md), sans synonymes ni abréviation supplémentaire. Le § 1 donne les seize intitulés d’onglets et les deux flèches sans espaces. Le § 2 s’applique aux six pages. Les §§ 3 à 8 constituent respectivement les listes exhaustives des deux titres de panneaux, écrans, étapes, cartes, états et légendes de WAVETABLE, FM, CROSS, PROCESS, MODULATION et MATRIX. Rattacher chaque entrée à l’onglet et au cadre indiqués. Les intitulés déjà anglais des 23 références s’appliquent après les corrections ci-dessous, y compris les quatre filtres et `Filter source / dest...`. La mention de planche, les exemples figés et les bas de panneaux ne sont jamais peints.

Ordre de résolution d’un texte variable — libellé validé du contrôle à cet emplacement, registre et `choiceLabel` pour sa valeur, puis composition bornée du § 6. BASE / EFF restent ceux des contrôles. Dans la légende de MATRIX le mot du lexique est EFFECT. Garder NOTE ON, NOTE OFF, DELAY, RISE et les légendes internes, dont les consignes dans les cartes CROSS, PROCESS et CUSTOM. Les aides FR ne changent jamais l’anglais de la face avant. Ni traduction à la volée, ni nouveau message de remplacement. Faire remonter à Claude toute autre chaîne manquante.

### Corrections du 18 décembre · Référence d’écran et aides

Appliquer le [lexique](../U1-LEXIQUE-EN.md) et [la planche des légendes](../maquettes/U1-LEGENDES-V1.png). Pour les cinq comparaisons ci-dessous, la pastille jaune va dans l’en-tête de l’écran concerné et l’explication dans sa bulle, y compris dans les variantes. Aucune pastille sur W6, Z3, X4, P3, L4, R2, R4 ou R6. La présence d’une illustration voisine ne change pas la portée des mesures réelles.

| Emplacement | Français de référence ou aide FR | Anglais à l’écran ou aide EN |
|---|---|---|
| Z5, T2, E4 | ILLUSTRATION | ILLUSTRATION |
| Bulle associée | l’effet des réglages sur une onde type, pas le son du moment | effect of the settings on a reference wave, not the current sound |
| X2, M4 | DÉMO | DEMO |
| Bulle associée | calculée à part sur une note type | computed separately on a reference note |
| Case SPECTRAL | modulation très rapide adoucie | very fast modulation smoothed |
| Suite du module choisi | SUITE · {type} | MORE · {type} |
| GLOBAL CHAIN, CAPTURE | garde une copie de D2 / S2 · sauvée avec le preset | keeps a copy of D2 / S2 · saved with the preset |
| PROCESS, onglet 4 et titre | FULL CHAIN | FULL CHAIN |
| Sous-titre après le nom | le chemin complet du son, de la note à la sortie, dans l’ordre réel | the complete path of the sound, from the note to the output, in the real order |
| Partie 1 | 1 · DE LA NOTE À CROSS AUDIO | 1 · FROM THE NOTE TO CROSS AUDIO |
| Départ | VOIX · note {C2} | VOICE · note {C2} |
| Volume | AMP : volume des deux moteurs | AMP: volume of both engines |
| FM | réseau 4 OP | 4-OP network |
| Balance | BALANCE · après AMP | BALANCE · after AMP |
| Chaque chaîne | ouvrir l’onglet › | open tab › |
| Module éteint | OFF · le son le traverse | OFF · the sound passes through |
| Partie 2 | 2 · DE CROSS AUDIO À LA SORTIE | 2 · FROM CROSS AUDIO TO THE OUTPUT |
| Sortie | GAIN · gain de sortie | GAIN · output gain |
| Limiteur | LIMITER · plafond de sortie | LIMITER · output ceiling |
| Crête | SORTIE · crête de sortie, mesurée | OUTPUT · output peak, measured |
| Pied | ÉTAT · TRANSPORT · AUTONOMIE · SORTIE | STATUS · TRANSPORT · AUTONOMY · OUTPUT |
| Latence | LATENCE ANNONCÉE À L’HÔTE · {0} échantillon | LATENCY REPORTED TO THE HOST · {0} samples |
| Prise collective | + {N} autres | + {N} more |
| Retour de la famille ouverte | replier | collapse |
| En-tête de famille | {n} RÉGLAGES · {m} LIAISONS | {n} SETTINGS · {m} LINKS |

**Règles de lecture.** N compte les destinations distinctes masquées, n les réglages et m les liaisons. Une ligne masquée par un filtre ne doit pas fausser la portée annoncée. Le total de MATRIX reste `LINKS {total} / 64` sans copie sur le LFO. Supprimer le bouton supérieur, le choix CARTES/TABLE et EDITER / REPLIER, conserver `+ Add link` en dernière ligne. `collapse` ne s’applique qu’à une famille du réseau. Les valeurs d’exemple de note et de latence sont remplacées par les valeurs réelles. Préserver les mesures et la description accessible du flux.

Dans TRANSFORM, la ligne courte s’affiche sous `SPECTRAL — acts on the harmonics` seulement si A ou B est dans cette étape. Conserver intégralement dans la bulle et la description accessible « Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated). ». La légende de CAPTURE remplace celle de GLOBAL CHAIN, partie 2 seule de la planche complémentaire. Aucun message ne promet de changer FREEZE.

## 5.2 · Bulles à créer

Noms de travail des références, préfixés par `ui.u1.`. Chaque entrée donne le nom court puis le corps FR et EN. Une même surface peut réutiliser sa bulle à plusieurs endroits. On traite les légendes grises par **position hors cadre** et non par couleur. La ligne des ratios et celle de la scène, à mi-hauteur sous le dessin, suivent aussi cette règle. Les conseils sur les vues ou mesures conditionnelles ne sont applicables que si la donnée indiquée est prouvée et sa représentation validée.

| Référence et ancrage | Français | English |
|---|---|---|
| `map`, carte et case | **Carte des ondes** — Cliquez sur une case ou glissez le poulpe. X et Y se lisent entre ses yeux. Le point cyan suit le jeu, la traînée suit la modulation et les flèches indiquent BOUND. | **Wave map** — Click a cell or drag the octopus. X and Y lie between its eyes. The cyan dot shows playback, the trail follows modulation and the arrow tips show BOUND. |
| `screen`, choix d’une vue d’onde | **Vue de l’onde** — Choisissez WAVE, HARMONICS ou 3D. Une seule vue s’affiche à la fois. | **Wave view** — Choose WAVE, HARMONICS or 3D. One view is shown at a time. |
| `z.chain`, étapes | **Chaîne de Z** — Suivez l’onde dans l’ordre du moteur. Le TYPE de A et de B détermine leur étape. | **Z chain** — Follow the wave in engine order. The TYPE of A and B determines their stage. |
| `z.meter`, jauge et courbe | **Dosage par Z** — La jauge indique la dose de A ou de B. Le graphe suit CURVE et le point indique Z. | **Amount by Z** — The meter shows the amount of A or B. The plot follows CURVE and the dot shows Z. |
| `z.order`, ordre et préservation | **Ordre** — Le pointillé indique ce qui reste sans effet. ORDER agit dans une même étape et SHAPE dépend du TYPE. | **Order** — A dotted outline means no effect here. ORDER works within one stage and SHAPE depends on TYPE. |
| `tune.stages`, étapes | **Du jeu au mix** — Les étapes suivent l’ordre du moteur. Les étapes éclairées modifient le son. | **From play to mix** — The stages follow engine order. Lit stages change the sound. |
| `tune.conditions`, cartes | **Réglages en pointillé** — PHASE agit en mode FIXED, SRC avec SYNC actif et PROFILE quand CHAR agit. | **Dotted controls** — PHASE works in FIXED mode, SRC with SYNC on and PROFILE when CHAR has an effect. |
| `fm.network`, opérateurs et flèches | **Réseau FM** — Glissez d’un opérateur à l’autre pour les relier. L’épaisseur indique l’intensité. Un trait vers le bas indique l’envoi au mix. | **FM network** — Drag from one operator to another to link them. Thickness shows intensity. A line down shows the feed to the mix. |
| `fm.grid`, grille | **Toutes les liaisons** — Cliquez sur une flèche ou une case pour la choisir. Le pointillé indique une dose sans effet ou un opérateur sans chemin audible. | **All links** — Click an arrow or cell to select it. Dots mark an amount with no effect or an operator with no audible path. |
| `fm.ratio`, règle | **Ratios** — Sur une ligne, le son tend à être harmonique. Entre les lignes, il peut être métallique. Le pointillé indique ce qui reste sans effet. | **Ratios** — On a line the sound tends to be harmonic. Between lines it can sound metallic. Dots mark what has no effect here. |
| `fm.stage`, scène | **Scène** — Glissez un opérateur vers vous pour le monter, à gauche ou à droite pour le placer. Faites entrer un opérateur depuis les coulisses. Le pointillé indique ce qui reste sans effet. | **Stage** — Drag an operator closer to raise its level, left or right to pan it. Drag it in from backstage. Dots show what has no effect here. |
| `cross.map`, carte WT→FM | **Modulation croisée** — Table en cyan, opérateurs en orange et liaisons en violet. L’épaisseur indique la profondeur. Cliquez sur un levier pour l’ouvrir ou le fermer. | **Cross modulation** — Cyan shows the wavetable, orange the operators and violet the links. Thickness shows depth. Click a lever to open or close it. |
| `cross.forward`, sens WT→FM | **Liaison en pointillé** — Le levier est fermé, DIR coupe ce sens ou l’opérateur n’a pas d’effet audible. | **Dotted link** — The lever is closed, DIR blocks this direction or the operator has no audible effect. |
| `cross.grid`, poussoir FM→WT | **Liaison FM vers table** — Cliquez pour ouvrir ou fermer la liaison. Tournez pour la doser. La couronne violette indique une liaison ouverte. | **FM to wavetable link** — Click to open or close the link. Turn to set its depth. A violet ring means the link is open. |
| `cross.bus`, ligne BUS | **Bus des opérateurs** — Les poids composent le BUS. À zéro, le BUS est vide. FREQ MODE concerne la colonne FREQ. | **Operator bus** — The weights mix the BUS. With all weights at zero the BUS is empty. FREQ MODE applies to the FREQ column. |
| `cross.reverse`, sens FM→WT | **Liaison en pointillé** — Vérifiez le levier, la profondeur, les poids du BUS et le sens choisi par DIR. | **Dotted link** — Check the lever, depth, BUS weights and direction set by DIR. |
| `audio.mode`, quatre cartes | **Mélange des deux chaînes** — Chaque carte montre l’effet du mode sur les deux chaînes. Cliquez sur une carte pour choisir ce mode. | **Mixing the two chains** — Each card shows how the mode affects the two chains. Click a card to select its mode. |
| `audio.amount`, carte MIXING | **Dosage** — AMOUNT règle le fondu en CROSSFADE, la part de multiplication en RING et la profondeur en AM. Aucun effet en MIX. AM DIR agit en AM. | **Amount** — AMOUNT sets the fade in CROSSFADE, the share of multiplication in RING and the depth in AM. It has no effect in MIX. AM DIR works in AM. |
| `process.module`, module | **Module** — Les réglages du type choisi sont ici. Cliquez sur le module pour voir ses réglages communs à droite. Sur OFF, le son le traverse et la courbe disparaît. | **Module** — Settings for the chosen type are here. Click the module for its shared settings on the right. When off, sound passes through and the curve disappears. |
| `process.colours`, chaîne | **Modules** — FILTER en bleu ciel, DESTRUCT 1 en ambre, DESTRUCT 2 en rose. Le pointillé indique un module sur OFF ou EXC LVL sans excitation. | **Modules** — FILTER is sky blue, DESTRUCT 1 amber and DESTRUCT 2 pink. Dots mark an off module or EXC LVL with excitation off. |
| `process.wt`, entrée WT | **Chaîne WT** — Le son de la table traverse les modules dans l’ordre. Chaque module actif montre l’onde à sa sortie. | **WT chain** — The wavetable sound passes through the modules in order. Each active module shows its output wave. |
| `process.fm`, entrée FM | **Chaîne FM** — Même disposition que la chaîne WT. Le son de la FM entre dans cette chaîne. | **FM chain** — The layout matches the WT chain. The FM sound enters this chain. |
| `process.global`, entrée globale | **Chaîne globale** — Cette chaîne reçoit la sortie de CROSS AUDIO. La sortie et les actions sont en bas à droite. | **Global chain** — This chain receives the CROSS AUDIO output. Output and actions are at the bottom right. |
| `process.actions`, sortie | **Sortie et actions** — CEILING agit avec LIMITER sur ON. EXCITE demande un filtre en excitation MANUAL. Le pointillé indique ce qui reste sans effet. | **Output and actions** — CEILING works with LIMITER on. EXCITE needs a filter set to MANUAL excitation. Dots mark what has no effect here. |
| `env.tiles`, cinq vignettes | **Enveloppes** — Cliquez pour choisir la forme à éditer. La vignette indique sa destination. Une enveloppe sans liaison apparaît en pointillé. LOOP ne s’applique pas à AMP. | **Envelopes** — Click to select a shape to edit. Its tile shows the destination. An unlinked envelope is dotted. LOOP does not apply to AMP. |
| `env.zoom`, agrandissement | **Éditeur d’enveloppe** — Glissez les points et les losanges. Le point lumineux indique la position jouée. Réglez le zoom avec −, + et SHOW ALL. | **Envelope editor** — Drag the points and diamonds. The bright dot shows playback position. Adjust zoom with −, + and SHOW ALL. |
| `lfo.tiles`, quatre vignettes | **LFO** — Cliquez pour choisir le LFO. Un LFO sans liaison apparaît en pointillé. SYNC sur ON utilise DIV, sur OFF utilise RATE. | **LFO** — Click to select the LFO. An unlinked LFO is dotted. SYNC on uses DIV and SYNC off uses RATE. |
| `lfo.shapes`, huit cases | **Formes** — Cliquez pour choisir une forme. Dessiner dans l’éditeur crée la forme Custom. | **Shapes** — Click to select a shape. Drawing in the editor creates the Custom shape. |
| `lfo.motion`, écran | **Sortie du LFO** — L’écran montre le mouvement après DELAY et RISE. Les six réglages et les quatre options sont visibles ensemble. | **LFO output** — The display shows motion after DELAY and RISE. All six controls and four options are visible together. |
| `random.tiles`, six vignettes | **Hasard et suiveurs** — Cliquez sur la forme pour choisir la source. La vignette indique sa destination ou passe en pointillé sans liaison. Tous les réglages restent visibles. | **Random and followers** — Click a shape to select a source. The tile shows its destination or turns dotted when unlinked. All settings stay visible. |
| `random.motion`, cadre | **Source choisie** — Le papillon montre le chaos. Le hasard montre les tirages. Le suiveur montre le son et sa courbe. Glissez ATK ou REL pour les régler. | **Selected source** — The butterfly shows chaos. Random shows the draws. The follower shows the sound and its curve. Drag ATK or REL to adjust them. |
| `mx.network`, réseau | **Réseau** — Cliquez sur un câble ou une prise pour retrouver la liaison dans la liste. Tirez un câble pour créer une liaison. | **Network** — Click a cable or socket to find the link in the list. Drag a cable to create a link. |
| `mx.badge`, pastille | **Dose de la liaison** — Glissez la pastille pour régler AMOUNT. Le pointillé signale une liaison inactive. Sa raison figure sous la liste. | **Link amount** — Drag the badge to set AMOUNT. Dots mark an inactive link. The reason is shown below the list. |
| `mx.split`, séparation | **Réseau et liste** — Tirez vers le haut pour agrandir la liste ou vers le bas pour retrouver le réseau. Faites défiler avec la molette ou la barre. | **Network and list** — Drag up to enlarge the list or down to bring the network back. Scroll with the wheel or the scroll bar. |
| `mx.effect`, écran | **Effet de la liaison** — Comparez le réglage sans cette liaison et avec elle. En vue CURVE, glissez les points de Custom. | **Link effect** — Compare the setting without and with this link. In CURVE view, drag the Custom points. |
| `mx.via`, dose | **Dose de VIA** — VIA AMT agit quand vous choisissez une source VIA. Sur None, il passe en pointillé. | **VIA amount** — VIA AMT works when you choose a VIA source. With None it turns dotted. |
| `mx.smooth`, carte | **Lissage** — SMOOTH lisse les changements de la liaison. À 0 ms, le lissage est coupé. | **Smoothing** — SMOOTH smooths changes in the link. At 0 ms smoothing is off. |
| `mx.rate`, carte | **Rythme** — Choisissez CONTROL ou AUDIO si la destination le permet. | **Rate** — Choose CONTROL or AUDIO when the destination allows it. |
| `mx.lock`, carte | **Verrou** — LOCK protège la liaison de RANDOMIZE et MUTATE. | **Lock** — LOCK protects the link from RANDOMIZE and MUTATE. |
| `mx.remove`, carte | **Retrait** — REMOVE supprime la liaison choisie. | **Removal** — REMOVE deletes the selected link. |

Ne pas faire croire qu’une courbe approximative est une mesure. Les entrées touchées par les cas (c) de [l’étude](AFFICHAGES.md) attendent le choix de représentation puis la validation de la formulation exacte. La correspondance avec les anciens noms d’enveloppes reste documentée ici, à concilier avec le renommage partout (Q8).

### Lignes communes de geste proposées dans R2P-LIGNES

| Clé proposée | Français | English |
|---|---|---|
| `gest.u1_detent` | Tourner pour choisir un cran · Flèches pour changer de choix · Suppr pour la valeur par défaut | Turn to select a step · Arrows to change the choice · Delete for default |
| `gest.u1_tile` | Cliquer pour choisir · Entrée ou Espace au clavier | Click to select · Return or Space on the keyboard |
| `gest.u1_push` | Cliquer pour ouvrir ou fermer · Tourner pour doser | Click to open or close · Turn to set depth |
| `gest.u1_map` | Cliquer sur une case ou glisser le poulpe pour placer X et Y | Click a cell or drag the octopus to set X and Y |

`gest.choice` reste sur les listes. Ne pas annoncer une liste pour un rotatif, le geste du pad de PERFORMANCE sur une case, ou un double-clic de réglage sur une simple vignette. Les gestes déjà expliqués dans le corps ne sont pas répétés en pied. Les lignes actuelles de modulation et d’état s’appliquent aux contrôles réellement compatibles.

## 5.3 · Bulles à modifier ou retirer

Dans [R2P-TEXTES.csv](../../ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv), conserver la référence quand l’objet existe. Titres et phrases non mentionnés inchangés. Pour les quatre enveloppes, appliquer chacune de ces quinze lignes à `{clé}` = wt, fm, aux1, aux2 et `{n}` = 1, 2, 3, 4 respectivement. **60 titres**, définition et plage de chaque phrase courante conservées. Même substitution du nom dans le cadre. Aucune substitution globale des moteurs WT et FM. Les quatre `ui.sd.grip.env_…` sont des titres de catalogue seulement. Ne rétablir aucune poignée DRAG ni invitation à glisser une source sur les vignettes.

| Référence | Titre FR proposé | Proposed EN title |
|---|---|---|
| `env.{clé}.delay` | délai d’ENV {n} | ENV {n} delay |
| `env.{clé}.attack` | attaque d’ENV {n} | ENV {n} attack |
| `env.{clé}.hold` | maintien d’ENV {n} | ENV {n} hold |
| `env.{clé}.decay` | déclin d’ENV {n} | ENV {n} decay |
| `env.{clé}.sustain` | niveau tenu d’ENV {n} | ENV {n} sustain |
| `env.{clé}.release` | relâchement d’ENV {n} | ENV {n} release |
| `env.{clé}.curve` | courbe d’ENV {n} | ENV {n} curve |
| `env.{clé}.loop` | boucle d’ENV {n} | ENV {n} loop |
| `env.{clé}.trigger` | déclenchement d’ENV {n} | ENV {n} trigger |
| `env.{clé}.sync` | synchro au tempo d’ENV {n} | ENV {n} tempo sync |
| `env.{clé}.attack.curve` | courbure de l'attaque d’ENV {n} | ENV {n} attack curve |
| `env.{clé}.decay.curve` | courbure du déclin d’ENV {n} | ENV {n} decay curve |
| `env.{clé}.release.curve` | courbure du relâchement d’ENV {n} | ENV {n} release curve |
| `ui.sd.env_screen.{clé}` | écran d’ENV {n} | ENV {n} display |
| `ui.sd.grip.env_{clé}` | poignée d’ENV {n} | ENV {n} handle |

| Référence | Français proposé | Proposed English |
|---|---|---|
| `ui.eng.random.envelope_delays`, noms seuls, décision « Partout (Recommandé) » | RANDOMIZE, MUTATE et EVOLVE gardent leur aide. Remplacer uniquement « AMP, WT, FM, AUX1 et AUX2 » par « AMP, ENV 1, ENV 2, ENV 3 et ENV 4 ». | Replace only “AMP, WT, FM, AUX1 and AUX2” with “AMP, ENV 1, ENV 2, ENV 3 and ENV 4”. |
| `ui.sd.fm.source` | Opérateur dont le signal transforme la destination. Le choisir ne modifie pas le réseau. LINK crée la liaison. | Operator whose signal transforms the destination. Selecting it leaves the network unchanged. LINK creates the link. |
| `ui.sd.fm.destination` | Opérateur transformé par la source. Le choisir ne modifie pas le réseau. LINK crée la liaison. | Operator transformed by the source. Selecting it leaves the network unchanged. LINK creates the link. |
| `ui.mx.table` | La liste et le réseau montrent les mêmes liaisons. Sélectionnez une ligne pour éclairer son câble. Les filtres et la recherche sont en haut. | The list and network show the same links. Select a row to highlight its cable. Filters and search are at the top. |
| `ui.mx.more` uniquement si le menu est conservé | SMOOTH règle le lissage, RATE le rythme, LOCK protège la liaison de RANDOMIZE et MUTATE et REMOVE la supprime. | SMOOTH sets smoothing, RATE sets the rate, LOCK protects the link from RANDOMIZE and MUTATE and REMOVE deletes it. |

- Retrait proposé, seulement après décision consignée, des quatre `ui.sd.lfo_options.1` à `.4`, noms « options du LFO 1…4 » / “LFO 1…4 options”. Plus de bouton ni d’aide invitant à masquer les six commandes. Conserver les aides de DELAY, RISE, SMOOTH et ONE SHOT. Conserver `ui.sd.flow` et `gest.flow` sur les modules de FULL CHAIN. Pour `ui.mx.more`, conserver l’aide des réglages dans SETTINGS et le menu historique s’il reste utilisé. Les entrées encore utilisées par les vues historiques restent dans le catalogue.
- Réutiliser les aides des autres paramètres, banques, leviers, éditeurs, actions, vues et cellules de la liste à l’identique. Affecter `ui.sd.fm.structure_preview` au choix des dix structures et `ui.sd.fm.structure_apply` à APPLY. Ne pas faire annoncer une application immédiate par `ui.sd.topology`. Sur les nouveaux sous-onglets, titre anglais validé du § 1 et geste `gest.tabs` existant, sans ajouter de description. Réutiliser les textes de choix des LFO pour les valeurs et la bulle `lfo.shapes` pour le geste, sans changer l’aide de PERFORMANCE. La mention locale F4 d’EXCITE doit prendre l’aide générale actuelle `ui.sd.excite`.
- Ne pas recopier le pied de planche, les titres de comparaison ni l’élément exclu de la carte. Pour les indicateurs internes de MATRIX, « Links {1} to {6} … » et « Links {1} to {22} … » figurent explicitement au lexique. Si la règle de bas de panneau l’emporte, texte proposé pour `ui.u1.mx.range` sur la liste, FR « Liaisons {i} à {j} sur {n}. Faites défiler pour voir la suite. » / EN “Links {i} to {j} of {n}. Scroll for the rest.” Sans suite, ne garder que la première phrase. Voir Q8c.

## 6 · Table fermée des textes variables

Les accolades sont des substitutions. Les ensembles de choix et les chaînes validées du produit sont pris par indice, sans traduction libre. Une absence de texte sûr déclenche une question avant réalisation, jamais un texte improvisé. Les propositions en anglais ci-dessous sont soumises à Claude et au propriétaire.

| Émetteur, donnée | Règle et variantes possibles |
|---|---|
| Tous les paramètres | Titre et unité de `paramSpec`, énumération entière de `choiceLabel` dans l’ordre du registre ou valeur via le formateur en vigueur, même précision, signe et bornes, sans analyser le rendu. Valeur réglée BASE, valeur publiée fraîche EFF. Aucun chiffre d’exemple comme valeur de secours. Banque, structure et destination sont des noms provenant des listes existantes, y compris les noms d’utilisateur. |
| Carte | Dimensions réelles `{nx} × {ny}`, axes X et Y et crans BOUND, MORPH, INTERP et RENDER issus de leurs listes respectives. Les règles et repères ne changent pas le libellé. |
| Z | Branches A, B, puis noms du TYPE et du domaine parmi SPECTRAL, PHASE, READ, SHAPE. Placement et tri comme `SoundDesignView.cpp::ZOrderDisplay::refresh`. Aucun type placé dans READ. Dans un domaine commun l’ordre prend A>B ou B>A. Conserver la liste fermée de `note()`, à savoir les phrases actuelles commençant par “A and B in different domains”, “Same domain” avec l’un des deux ordres, ou “Only one active slot”, suivies de “Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated).” Conserver “Restriction NOT arbitrated” dans le cas concerné. Deux Off tombent aussi dans le dernier cas actuel, à revoir avec Claude. |
| TUNING | `{coarse} st · {fine} ct`, unités et valeurs du registre. Ajouter “a fifth above” uniquement au couple exact +7 et 0, aucune épithète pour les autres couples. Ne pas déduire une quinte de la seule valeur arrondie, ni créer un dictionnaire d’intervalles. |
| START, SYNC, CHARACTER, LEVEL | `Free / Retrigger / Fixed / Random`, valeur de phase en Fixed et “restarts at the same point” uniquement en Fixed. SYNC Off donne les possibilités “Hard · Soft” et “source: Internal, OP1 to OP4”. Sinon mode et source réels parmi Internal et OP1…OP4. Profil selon `WtCharMode`, dose de CHAR puis `LVL · {valeur}`. Autres indications d’activation absentes du lexique en attente de Claude. |
| FM structure et liaison | `fmTopologyName` pour chacun des dix index. `OP{i} → OP{j}` pour les 16 couples, même en diagonale. Absence, présence à dose nulle, présence avec dose selon `FmInteractionPanel::updateSelection` (valeur absolue de base < 0,00001 pour le message actuel). Propositions “Not linked · intensity stored”, “Linked · zero intensity, no effect”, “Linked · the source transforms the destination”. Action LINK si absente, REMOVE sinon. Suffixe diagonal “feedback” à confirmer. Ne pas confondre le message de base avec le trajet modulé réel. |
| FM boucles | “acts on the loops of the network”. Si une seule arête retardée utile, suffixe proposé “here OP{i} → OP{j}” pour une paire FM. Si plusieurs, aucune ou arête CROSS, pas d’exemple fixé. |
| Rôle OP, FM et CROSS | Graphe utile du [§ 4](PERTINENCE.md). Chemin direct seul “heard in the mix” (CROSS “heard”). Cibles FM utiles directes, dédoublonnées et triées par numéro, “transforms OP{i}” ou “transforms OP{i}, … and OP{j}”, de 1 à 4, sans virgule à deux. Aucun chemin utile “no effect here (see NETWORK)” (CROSS “no effect”). Cas simultané entendu et transformant, ou chemin seulement indirect par WT, BUS ou SYNC sans cible FM, aucun libellé unique validé. Voir Q7. |
| Grille FM→WT | Sources OP1…OP4 et BUS, sept colonnes réelles. Couronne selon ouverture, OFF si fermée. “Lever open: {source} transforms the sound of the table” seulement si la liaison agit. Proposition si fermée “Lever closed: OFF, value kept in memory.” Sinon raison existante de U. “empty” si BUS vide. “here empty: weights at 0” uniquement si les quatre poids sont nuls, jamais à cause du seul silence. |
| AUDIO et PROCESS | Quatre descriptions AUDIO du § 5 du lexique selon `CrossAudioMode`. Nom de chaîne parmi WT CHAIN, FM CHAIN, GLOBAL CHAIN, FULL CHAIN. SELECTED MODULE · FILTER / DESTRUCT 1 / DESTRUCT 2. OFF: signal passes through pour TYPE Off. PRE ou POST réel. “no filter in MANUAL” quand aucun filtre actif en Manual. Pour CAPTURE, utiliser la ligne corrigée du § 5.1. Compteur de capture réel entre parenthèses s’il est positif, comme `background`. |
| MODULATION, vignettes | AMP donne “→ VOLUME · HARD-WIRED”. Autres titres parmi ENV 1…4, LFO1…4 et six noms de source du registre. Destination unique “→ {destination}” selon le nom court actuel, par exemple “→ FM OP2>OP1”. Aucune donne “NO LINK”. Plusieurs, proposition “→ {n} LINKS” avec n de 2 à 64 après choix Q6. Ne pas confondre nombre de lignes et nombre de destinations différentes. |
| MODULATION, éditeurs | ENVELOPE {AMP ou ENV 1…4}, SETTINGS · {nom}, {nom} › SOUND ou {nom} › OVER TIME, {nom} OUTPUT selon le cadre du lexique. Les trois descriptions de suiveur du § 7 dépendent du point fixe WT, FM ou sortie. Formes par les huit valeurs du registre, Custom lors de la conversion effective. |
| MATRIX, comptage | `LINKS {total} / 64` pour l’ensemble. LIST · {n} LINK si n = 1, LINKS sinon, après filtre et recherche. Même flexion pour famille. Bornes visibles i et j en base 1, limitées à n, sans intervalle vide ni pastille si n = 0. “Links {i} to {j} of {n}” avec la suite du § 8 si j < n. “{n} cables: the selected link stays bright, the others fade” seulement en contexte dense avec sélection. “drag up: the list grows” ou “drag down: the network comes back” aux deux positions dessinées. Appliquer la règle du réseau dense V3 au § 5.1 et réserver l’emplacement de l’indication de plage à Q8c. |
| MATRIX, liaison | SETTINGS · LINK {rang} par rang complet avant filtre, 1…64. L’identité de sélection est l’ID de route. Familles et noms de source depuis le registre, sept types de courbe selon le produit. Signe et valeur AMOUNT selon l’affichage courant. Si liaison inactive, proposition “Link {rang} inactive: {reason}”. Pas de diagnostic inventé pour une liaison à zéro. |

**Raisons fermées de MATRIX.** `source/core/ModMatrix.cpp::modInactiveText` fournit les clés, [EngineText.inc](../../../ui/r2/EngineText.inc) fournit déjà les six chaînes EN. Active ne produit aucun avertissement. Disabled → “disabled”, NoSource → “no source”, DestinationNotModulatable → “destination not modulatable”, AudioRateUnsupported → “audio rate not supported by the destination”, AudioRateBudget → “audio-rate budget (16) reached”, FollowerCycle → “follower: destination upstream of the measured point (audio cycle)”. Conserver l’ordre du produit. Le filtre MODULATED teste la publication du réglage. Ne pas attribuer ce résultat à une liaison particulière. Les rejets d’ajout utilisent les messages propres à la transaction, dont “matrix: more than 64 connections” et “matrix: cycle between macros rejected”. Ne pas inventer un septième motif pour TENSOR OFF, ni appeler la transaction pour tester un menu.

**À fournir par Claude avant traduction finale.** Équivalents manquants de la liaison FM absente ou nulle et de la rétroaction, des rôles mixtes, du BUS ouvert sans effet, des cas pluriels et sans sélection, de l’ordre Z à deux Off, des textes d’activation de TUNE, des diagnostics sans message anglais et des commandes historiques non dessinées. Confirmer les propositions du § 6 hors noms des enveloppes déjà décidés. Aucune entrée supplémentaire ne sera utilisée de façon implicite.

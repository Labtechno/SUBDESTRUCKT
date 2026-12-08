# Potards OFF : position et verrouillage

Demande du propriétaire du 2026-12-08 : « Tous les potards off doivent être dans cette position avec impossibilité de tourner le potard », avec une capture montrant l'index en bas à gauche.

## Comportement

- Tout potentiomètre rotatif marqué inactif conserve le capuchon OFF, affiche `OFF` et présente son index en bas à gauche, à −135°. Cette position est uniquement visuelle : la valeur du paramètre n'est pas remise au minimum.
- Glisser, molette, clavier, double-clic, retour au défaut, saisie numérique et écriture par l'accessibilité ne peuvent pas modifier sa valeur tant qu'il est OFF. Les actions de saisie et de retour au défaut du menu contextuel sont désactivées.
- Les anneaux et le repère effectif sont masqués pendant OFF ; leurs modulations sont conservées. Le glisser direct des anneaux est également bloqué. Le menu contextuel conserve la configuration des liaisons, MIDI Learn et l'inspection.
- Un geste commencé avant le passage OFF est fermé une seule fois. Une saisie ouverte est annulée sans valider le texte, y compris si un ancien callback arrive ensuite.
- L'automation de l'hôte continue à mettre à jour le paramètre. L'index reste fixe pendant OFF ; la dernière valeur réelle et sa manipulation redeviennent disponibles à la réactivation.
- Les sélecteurs et les commandes linéaires gardent leur fonctionnement. Un potard actif réglé à zéro reste manipulable.

La règle est commune aux pages, notamment aux filtres inactifs, aux axes X/Y/Z indisponibles et aux commandes CROSS sans effet. Les règles de disponibilité WT/CROSS restent celles des rapports [Axes wavetable](AXES-WAVETABLE-OFF.md) et [CROSS](CROSS-OFF.md). Les valeurs des presets, les liaisons et le moteur audio ne sont pas modifiés par un changement d'état OFF.

## Implémentation

`ContinuousControl::isValueEditable()` centralise le verrouillage des entrées manuelles sans désactiver le paramètre hôte. Les peintres DAY et R2 utilisent une position d'affichage fixe pour l'état inactif ; ils ne changent pas la valeur liée au processeur. Le peintre DAY de démonstration applique le même angle.

Cette demande remplace explicitement la règle précédente qui laissait les potards OFF éditables. Les tests de disponibilité WT/CROSS et l'ancien test de lecture `RK-OFF-01` sont actualisés en conséquence.

## Vérification

Banc ciblé : `SBD_OFF_KNOB_LOCK_TEST=<dossier>` avec `subdestruckt_wrapper_tests`. Régressions contextuelles : `SBD_WT_AXIS_OFF_TEST=<dossier>` et `SBD_CROSS_OFF_TEST=<dossier>`.

Compilation Release Linux/GCC 14.2/JUCE 9.0.6 réussie. **565 contrôles, 0 échec** : 136 pour le verrouillage (dont `RK-OFF-01`), 163 pour les axes WT, 185 pour CROSS et 81 pour les anneaux néon actifs. Le banc des anneaux choisit explicitement Basic pour son axe X actif ; Saw ne permet pas de manipuler cet axe.

Les contrôles utilisent de véritables composants de l'éditeur et vérifient les gestes, l'Undo, la conservation de l'état, les callbacks tardifs, l'accessibilité et des pixels du capuchon. La capture complète est prise à 1440 × 900. Les agrandissements ×3 proviennent du rendu natif avec son fond parent.

- [PERFORMANCE avec les potards OFF](validation-potards-off-linux/performance-off-1440x900.png)
- [Cutoff OFF](validation-potards-off-linux/performance-cutoff-off-x3.png) et [réactivé](validation-potards-off-linux/performance-cutoff-active-x3.png)
- [Tests de verrouillage](validation-potards-off-linux/off-tests.log), [WT](validation-potards-off-linux/wt-tests.log), [CROSS](validation-potards-off-linux/cross-tests.log) et [anneaux néon](validation-potards-off-linux/rings-tests.log)

Les mesures Linux vérifient l'interface et ne constituent pas une installation ou un essai du VST3 sur le Mac Studio. Le chemin d'essai Mac compile et valide le plugin localement avant d'ouvrir l'installateur.

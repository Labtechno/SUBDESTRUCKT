# CROSS — commandes sans effet en apparence OFF

Demande du propriétaire du 2026-12-08 : appliquer à CROSS la logique OFF des axes wavetable lorsqu'elle est pertinente.

Les potentiomètres concernés reprennent le capuchon graphite et la lecture OFF existants dans SOUND DESIGN → CROSS, PERFORMANCE et les détails du réseau CROSS d'ENGINEERING. Les valeurs sont conservées et restent éditables ; l'apparence active revient quand le contexte le permet. Les sélecteurs restent utilisables pour configurer ou rétablir les liaisons.

## Règles structurelles

| Commande | Apparence OFF |
|---|---|
| Profondeur WT→OP / OP ou BUS→WT | Liaison absente, direction exclue, opérateur concerné sur ENABLE OFF, destination X/Y/Z indisponible, Master ou facteur de direction nul sans modulation capable de le relever. |
| CROSS Master | Aucune liaison structurellement utilisable dans une direction autorisée. |
| WT→FM / FM→WT | Aucune liaison utilisable dans cette direction, direction exclue, ou Master nul sans modulation capable de le relever. |
| Poids OP1–4 du BUS | Aucune liaison BUS→WT utilisable, direction inverse exclue, Master ou facteur FM→WT nul sans modulation possible. En Raw, poids d'un opérateur sur ENABLE OFF. |
| CROSS AUDIO Amount | Mode Mix. Il reste actif en Crossfade, Ring et AM. |

La propre valeur zéro d'une profondeur ou d'un facteur ne suffit pas à le marquer OFF. Le Master reste disponible lorsque les facteurs ou profondeurs en aval sont à zéro ; les poids du BUS et les profondeurs de ses liaisons ne se rendent pas mutuellement inactifs à cause de leurs propres zéros. Cette hiérarchie garde accessibles les commandes permettant de rétablir le signal.

Les sources du réseau CROSS sont prises **avant** WT Level, OP Level, OP Mute, FM Volume et le mix : ces réglages ne déterminent donc pas l'apparence OFF. ENABLE OFF coupe effectivement un opérateur. Si tous les opérateurs sont désactivés, le BUS ne peut plus fournir de modulation.

En mode **Normalized**, même le poids d'un opérateur désactivé entre dans le dénominateur de normalisation : il reste disponible lorsqu'une liaison BUS utilisable existe. CROSS AUDIO est indépendant du Master et des directions du réseau CROSS ; son Amount reste utile même si une seule branche audio est alimentée.

Les destinations X/Y utilisent les capacités du contenu préparé de la banque. Z reprend les règles ZA/ZB et profondeurs déjà appliquées au potentiomètre principal. Les modulations sont évaluées selon leur plage possible, pas selon leur valeur instantanée : aucun clignotement OFF au passage d'un LFO par zéro. Les bulles expliquent l'inactivité en français et en anglais.

## Vérification

Banc ciblé : `SBD_CROSS_OFF_TEST=<dossier>` avec `subdestruckt_wrapper_tests`. Régression des axes : `SBD_WT_AXIS_OFF_TEST=<dossier>`. Captures natives à 1440 × 900 et journaux dans `validation-cross-off-linux/`.

Changement exclusivement visuel : aucun paramètre, preset, routage ou algorithme audio n'est modifié par cette mise à jour d'apparence.

Validation Linux/JUCE 9.0.6 : **186 contrôles CROSS, 0 échec**, **164 contrôles de régression des axes WT, 0 échec**. Deux codes de sortie 0 ; build final sans travail restant. Vérification des pixels du capuchon, de la conservation des valeurs, des gestes éditables et d'Undo, ainsi que de la cohérence avec PERFORMANCE et le détail ENGINEERING. Cette preuve ne constitue pas un essai d'installation sur le Mac Studio.

- [CROSS avec Saw : destinations X/Y/Z indisponibles](validation-cross-off-linux/cross-saw.png)
- [CROSS avec Basic : liaison OP1→X disponible](validation-cross-off-linux/cross-basic.png)
- [Résultats CROSS](validation-cross-off-linux/cross-tests.log) et [régression WT](validation-cross-off-linux/wt-axis-tests.log)

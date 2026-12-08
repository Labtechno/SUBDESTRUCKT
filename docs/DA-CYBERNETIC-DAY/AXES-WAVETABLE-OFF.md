# X / Y / Z — apparence OFF contextuelle

Demande du propriétaire du 2026-12-08 : afficher la couleur OFF existante lorsqu'une table ne permet pas d'utiliser X, Y ou Z.

Les trois potentiomètres principaux reprennent le capuchon graphite et la lecture OFF existants dans PERFORMANCE et SOUND DESIGN → WAVETABLE. À la demande suivante du propriétaire, leur index reste en bas à gauche et leur manipulation est verrouillée tant qu'ils sont OFF. Leurs valeurs sont conservées ; le changement d'état n'écrit aucun paramètre et ne crée aucune étape d'Undo. Leur réglage et leur manipulation reviennent automatiquement lorsque le contexte le permet. Voir [Potards OFF : position et verrouillage](POTARDS-OFF-VERROUILLES.md).

## Règles

- **X/Y** : comparaison des formes réellement préparées dans chaque direction. Plusieurs cases identiques ne rendent pas un axe actif. Le retrait du DC et la normalisation sont déjà appliqués avant cette comparaison.
- **Saw (b5)** : X et Y sont OFF. **Basic / PWM / Fold** : X disponible, Y OFF. **Harmonic / Metal / Formant et les 23 nouvelles banques** : les deux axes sont disponibles.
- **Z** n'est pas une troisième dimension stockée. Une banque à une seule forme peut être transformée. Z est OFF lorsque ZA et ZB sont OFF, ou lorsque leurs profondeurs sont nulles sans modulation valide capable de les relever.
- Z à zéro reste éditable et apparaît actif si une transformation peut fonctionner. Une profondeur modulée est considérée sur la plage de sa source, sans clignotement selon la phase du LFO ou de l'enveloppe.
- Le volume, le mix et l'absence de note ne modifient pas cette disponibilité. L'état décrit les possibilités structurelles de la banque, pas une différence audible garantie à chaque position : certaines zones locales peuvent être identiques.

Les banques utilisateur sont prises en compte, y compris les éditions de forme et leur annulation. Les bulles d'aide expliquent l'état OFF en français et en anglais.

## Implémentation et vérification

`wavetableAxisCapabilities` extrait sans changer son algorithme la comparaison déjà utilisée par Random. L'éditeur l'appelle seulement au changement d'identifiant de banque ; aucune analyse de formes pendant le dessin ou sur le fil audio. Les capacités des profondeurs modulées sont recalculées au changement de la matrice. Le moteur audio et les règles Random restent identiques.

Banc ciblé : `SBD_WT_AXIS_OFF_TEST=<dossier>` avec `subdestruckt_wrapper_tests`. Régression du calcul partagé : `SBD_ONLY=randomcontext` avec `subdestruckt_core_tests`. Résultats et captures dans `validation-wt-axes-off-linux/`.

Validation initiale de l'apparence Linux/JUCE 9.0.6 : **164 contrôles UI, 0 échec**, et **220 contrôles Random contextuel, 0 échec** (ST-RND-06/07). Les deux exécutables sortent avec le code 0 ; build final sans travail restant. Les captures ci-dessous précèdent le verrouillage. La validation actuelle figure dans le rapport [Potards OFF](POTARDS-OFF-VERROUILLES.md). Aucun essai d'installation sur le Mac Studio n'est déclaré par ces tests.

- [Basic : X actif, Y OFF](validation-wt-axes-off-linux/basic-x-actif-y-off.png)
- [Saw : X/Y/Z OFF avec ZA/ZB désactivés](validation-wt-axes-off-linux/saw-axes-off.png)
- [Z actif sur Saw avec une transformation](validation-wt-axes-off-linux/z-actif-saw.png)
- [Résultats UI](validation-wt-axes-off-linux/ui-tests.log) et [régression Random](validation-wt-axes-off-linux/random-context.log)

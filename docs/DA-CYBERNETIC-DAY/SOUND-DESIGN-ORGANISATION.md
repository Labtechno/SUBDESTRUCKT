# SOUND DESIGN — organisation validée le 7 décembre 2026

Le propriétaire valide les deux propositions par « ok je valide ». Ces images générées sont des **maquettes d’organisation**, non des captures du produit ni une validation technique. Leur inventaire est fondé sur `ui/SoundDesignV2.cpp::buildEngines` et les relations décrites dans `ui/r2/HelpTexts.inc`.

## Navigation

Remplacer ENGINES par **WAVETABLE** et **FM**, puis conserver CROSS, PROCESS, MODULATION, MATRIX. Le propriétaire autorise explicitement cette exception à sa consigne de limiter les onglets et la réorganisation de ces deux pages. Thor est un exemple de lisibilité du parcours, pas un modèle à reproduire ni une architecture DSP à importer.

La barre supérieure, le logo et les composants doivent reprendre la finition déjà validée du produit. Les différences de typographie, couleurs de sélection, jauge PEAK et formes de boutons des images ne constituent pas une nouvelle spécification. Préserver les identifiants, valeurs, unités, automatisations, gestes, presets et traitements sonores. Les intitulés et états exacts viennent du produit, non du texte rasterisé des images.

## WAVETABLE

![Organisation WAVETABLE validée](maquettes-sound-design/WAVETABLE-ORGANISATION-VALIDEE.png)

- À gauche : banque ; X/Y avec leurs bornes et morphings respectifs ; INTERP et RENDER.
- Au centre : Z partagé, ZA et ZB (TYPE, DEPTH, CURVE, SHAPE), ORDER, KEEP F0, GAIN CMP et affichage de l’ordre effectif actuellement placé sous les opérateurs FM.
- À droite : accord, phase et synchro ; caractère ; niveau dans le mix.
- Inventaire : **29 paramètres et un sélecteur de banque**, conservés ; l’affichage d’ordre est déplacé.
- Les trois colonnes sont des groupes de travail : elles ne prétendent pas que l’accord se produit après les transformations. L’ordre moteur spectral → phase → lecture → forme reste exact ; A/B n’agit qu’entre transformations du même domaine. Z dose les deux transformations ; LVL ne règle pas leur modulation vers FM.

## FM

![Organisation FM validée](maquettes-sound-design/FM-ORGANISATION-VALIDEE.png)

- En haut : réseau FM/CROSS en lecture, sélection de topologie, réglages communs CHAR M / FB RESET et matrice 4 × 4 source → destination.
- En dessous : quatre cartes OP1 à OP4 simultanément visibles, contrôles alignés, mêmes regroupements : accord, source, interactions, départ, niveau audible.
- Inventaire : **18 paramètres par opérateur**, 16 profondeurs matricielles, deux paramètres communs et un sélecteur de topologie. Réutiliser le réseau existant ; aucune nouvelle interaction de routage n’est créée par la maquette.
- Les opérateurs ne constituent pas une chaîne fixe. Une profondeur n’agit que si la connexion correspondante existe. LVL/PAN/MUTE affectent l’écoute sans couper la modulation ; ENABLE OFF arrête l’opérateur. Les états sans effet sont expliqués à partir du fonctionnement réel.

## Portée et suite

La validation permet de retenir cette organisation comme référence de réalisation. Elle ne clôt ni DA-05 ni les réserves ROB-ASYNC/GC-01 et ne vaut pas preuve de bon fonctionnement d’un écran encore non intégré. Vérifier les tailles, zooms et le mode Inspector lors de la réalisation : le repli adaptatif doit conserver toutes les commandes accessibles. Le propriétaire demande ensuite une proposition CROSS ; elle demeure distincte des deux maquettes validées.

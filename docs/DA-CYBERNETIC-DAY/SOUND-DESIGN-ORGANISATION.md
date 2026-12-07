# SOUND DESIGN — organisation validée le 7 décembre 2026

Le propriétaire valide WAVETABLE et FM par « ok je valide », puis CROSS par « je valide ». Ces images générées sont des **maquettes d’organisation**, non des captures du produit ni une validation technique. Leur inventaire est fondé sur `ui/SoundDesignV2.cpp::buildEngines`, `buildCross` et les relations décrites dans `ui/r2/HelpTexts.inc`.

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

## CROSS

![Organisation CROSS validée](maquettes-sound-design/CROSS-ORGANISATION-VALIDEE.png)

- En haut : CROSS LVL et DIR, schéma des deux sens de modulation et action CROSS RESET. Le reset efface la mémoire des liaisons sans toucher aux réglages ni aux phases.
- À gauche : WT→FM et les quatre profondeurs WT→OP1 à WT→OP4 ; en dessous, les quatre poids OP1 W à OP4 W et BUS MODE composent le bus de modulation.
- À droite : FM→WT et une matrice **5 sources × 7 destinations**. Sources : OP1, OP2, OP3, OP4, BUS. Destinations : WT (audio), FREQ, X, Y, Z, LEVEL, CHAR. FREQ MODE est rattaché à la seule colonne FREQ ; le bus pondéré correspond à la ligne BUS.
- En bas : CROSS AUDIO, après les chaînes WT/FM et avant la chaîne globale. MODE, AMOUNT et AM DIR sont conservés. En MIX, AMOUNT et AM DIR sont sans effet. Ne pas faire dépendre ce mélange audio des commandes générales de modulation.
- Inventaire : **52 paramètres et une action CROSS RESET** : quatre paramètres directs, quatre profondeurs WT→OP, cinq paramètres du bus, 35 cellules, FREQ MODE et trois paramètres CROSS AUDIO.
- Les flèches sont explicatives, non des câbles interactifs. Le dessin final doit relier le dosage WT→FM aux quatre destinations et le bus à sa ligne sans ambiguïté. Les profondeurs ne créent pas de connexion ; elles agissent sur les liaisons existantes. Aucun paramètre ni traitement ajouté.

## Portée et suite

Les trois organisations WAVETABLE, FM et CROSS sont validées comme références de réalisation. Cette validation ne clôt ni DA-05 ni les réserves ROB-ASYNC/GC-01 et ne vaut pas preuve de bon fonctionnement d’écrans encore non intégrés. Vérifier les tailles, zooms et le mode Inspector lors de la réalisation : le repli adaptatif doit conserver toutes les commandes accessibles. PROCESS, MODULATION et MATRIX n’ont pas reçu de nouvelle maquette validée dans cette série.

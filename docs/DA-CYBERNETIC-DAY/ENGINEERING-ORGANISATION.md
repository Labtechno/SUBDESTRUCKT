# ENGINEERING — organisation validée le 7 décembre 2026

> Mise en œuvre autorisée le 7 décembre (« go pour toutes les modifs »). Pour l’état du code, les captures réelles et les réserves, voir [le compte rendu d’intégration](DA-05-INTEGRATION-WORKFLOW.md). Les statuts de proposition ci-dessous sont conservés comme historique des décisions.

Après présentation de six maquettes, le propriétaire dit : « je valide tous sauf Modulation , je me demande si il ne faudrait pas supprimer cet onglet ? c'est un doublon ave cmodulation dans sound design non ? ». FM NETWORK, CROSS NETWORK, BANK LAB, SETUP et TOOLS sont donc validés ; la maquette ENGINEERING MODULATION ne l’est pas.

Il approuve ensuite le regroupement des fonctions de modulation avancée dans SOUND DESIGN → MATRIX (« oui ok je valide »), puis valide la maquette MATRIX enrichie par « je valide ». Voir [la spécification MATRIX](SOUND-DESIGN-ORGANISATION.md). ENGINEERING aura **cinq onglets** : FM NETWORK, CROSS NETWORK, BANK LAB, SETUP, TOOLS. Les six onglets encore dessinés dans les images ci-dessous constituent un état intermédiaire : enlever MODULATION de la navigation finale, après transfert complet de ses fonctions.

Ces images sont des références d’organisation, non des captures du produit ni une validation technique. Les données illustrées ne constituent pas des mesures. Les composants, couleurs sémantiques, noms, unités et comportements réels priment sur les détails rasterisés. La finition commune et la barre supérieure restent celles déjà validées. Inspector est fermé dans ces propositions, pas supprimé. Toutes les commandes doivent rester accessibles aux petites tailles et aux différents zooms.

## FM NETWORK

![FM NETWORK validé](maquettes-engineering/FM-NETWORK-ORGANISATION-VALIDEE.png)

- À gauche : topologie, choix GRAPH / LIST, filtres ALL / CONNECTED / FREE / LOOPS, SHOW FREE, recherche et compteur.
- Au centre : graphe des quatre opérateurs. L’exemple OP2 → OP1 n’impose aucune topologie fixe. Conserver connexion par geste, feedback, dosage et suppression, ainsi que l’autre vue LIST.
- À droite : focus sur la liaison sélectionnée, profondeur, édition numérique, état et classe causale en lecture, action de connexion/retrait selon l’état. Le calcul de classe et le caractère sticky restent ceux du moteur ; aucun contrôle de délai ajouté.

## CROSS NETWORK

![CROSS NETWORK validé](maquettes-engineering/CROSS-NETWORK-ORGANISATION-VALIDEE.png)

- Même organisation outils à gauche, graphe au centre, focus à droite.
- Conserver les entrées WT PHASE / FREQ / X / Y / Z / LVL / CHAR, la sortie WT, les opérateurs et BUS ; la profondeur et la classe dépendent de la route réelle.
- Les deux connexions illustrent un échange WT/OP1, pas un preset imposé. Préserver les gestes réseau et les vues/filtres existants ; les routes absentes gardent leurs profondeurs sans effet.

## BANK LAB

![BANK LAB validé](maquettes-engineering/BANK-LAB-ORGANISATION-VALIDEE.png)

- Bande de commandes : banque, import WAV, longueur de cycle, export WAV.
- À gauche, préparer : recette, taille, seed, intensité, CREATE. Au centre, sélectionner/organiser les formes puis dessiner : grille, COPY / PASTE / INSERT / DELETE, navigation entre formes, PENCIL / LINE, GRID, SNAP, SINE / CLEAR / INVERT / REVERSE.
- À droite, appliquer le brouillon (DRAFT, REVERT, APPLY), puis conserver dans la bibliothèque (nom, SAVE TO LIBRARY, sélection, OPEN). Maintenir les frontières transactionnelles réelles ; la navigation n’applique rien.
- Les cellules vides de l’image ne prescrivent ni une taille de banque ni des formes supplémentaires. La grille représente les dimensions réelles et conserve déplacement/copie. L’état DRAFT et le tracé précédent doivent être cohérents avec les modifications effectives, même si l’illustration ne l’est pas entièrement.

## SETUP

![SETUP validé](maquettes-engineering/SETUP-ORGANISATION-VALIDEE.png)

- À gauche, jeu et accordage : VOICE conserve MODE, PRIORITY, BEND UP/DOWN ; TUNING conserve A4, SCALE et les douze décalages chromatiques. Aucun contrôle de polyphonie ou d’unisson ajouté.
- À droite : PRESETS (charger, favori, nom/tags, sauvegarde, restauration de configuration Drone), MIDI LEARN (cible, apprentissage, annulation et liste des assignations), CAPTURES (capture et six effacements WT1/WT2/FM1/FM2/GL1/GL2).
- Conserver les scopes existants : les assignations MIDI sont locales à l’ordinateur ; restaurer la configuration Drone ne le démarre pas. Une capture ne joue qu’une fois le freeze armé et autorisé. Les états vides montrés sont illustratifs.

## TOOLS

![TOOLS validé](maquettes-engineering/TOOLS-ORGANISATION-VALIDEE.png)

- En haut, trois groupes : périmètre (profil, intensité, huit familles, verrous), variation (RANDOMIZE / MUTATE), évolution (mode, cadence, EVOLVE / STOP / BACK TO START / KEEP et état). Ce regroupement n’ajoute ni enchaînement automatique ni nouvelle action au changement de page.
- En bas : DIAGNOSTICS conserve REACTIVE DISPLAY, langue d’aide et ses cinq afficheurs ENGINE, SAFETY COUNTERS, STATE, PRESET DETAILS, SOUND FILES. Les valeurs sont celles de la télémétrie réelle ; aucun résultat de performance n’est déduit de l’image.

## Réalisation

Inventaire vérifié dans `ui/EngineeringView.cpp`, `ui/NeuralViews.cpp`, `ui/BankLab.cpp` et les captures macOS run172. Conserver les fonctionnalités, les états, la navigation clavier, les adresses stables redirigées si nécessaire, les transactions, presets et automatisations. La maquette ENGINEERING MODULATION est écartée au profit de MATRIX avancée. Aucune modification du produit ni clôture DA-05 n’est effectuée par cet enregistrement documentaire.

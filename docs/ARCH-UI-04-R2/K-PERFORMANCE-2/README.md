# ARCH-UI-04-R2-K — PERFORMANCE, deuxième passe (écrans et réglages)

Ouvert le 2026-12-02 vers 10 h 22 sur la case cochée par le propriétaire (« Ouvrir le lot (Recommandé) »), suivie de sa
demande « je veux une maquette ». Code de départ : `b9d0f8e` (lot R2-J, recetté sous macOS, essai en main non fait).
**Lot ouvert. Aucun code écrit. La disposition n'est pas encore validée.**

Le lot R2-J reste ouvert : son essai en main est reporté par le propriétaire (« Je continue mes modifs »).

## Méthode

1. Maquette de disposition **dessinée hors du plugin**, à l'échelle 1440 × 900 (script Python, dossier `maquettes/`). Elle
   montre les zones, les tailles et le nombre de réglages. Ce n'est pas un rendu du plugin et elle porte cette mention.
2. Une fois la disposition validée : critères du lot enregistrés avant mesure, puis réalisation dans le plugin, captures
   du rendu réel, recette automatique, recette macOS, essai en main.
3. **Mesure ciblée du coût de dessin de PERFORMANCE avant de coder les écrans** (point à surveiller du lot R2-J : GS-02
   PERF-dynamique-total à 1,30, non concluant, cause non mesurée).

Écart déclaré : la mesure ciblée devait venir en premier ; la maquette est passée devant sur la demande du propriétaire.
Aucun code n'étant écrit, l'ordre « mesure avant le code » reste tenu.

## Décisions du propriétaire reprises par ce lot (prises le 2026-12-02, détail au README de R2-J)

| Sujet | Décision |
|---|---|
| SYMBIOTIC CORE | Réduit d'un tiers pour faire de la place. Mesure exacte non décidée ; les maquettes prennent le côté : 554 → 370 px à 1440 × 900 (hypothèse de travail, à confirmer) |
| Boutons | NEXUS Micro (64 × 74) partout dans PERFORMANCE (nouvel arbitrage du Design System R1, registre des décisions) |
| Réglages ajoutés | Filtres, enveloppe d'ampli, LFO, niveaux et accord ; puis accord des opérateurs FM, enveloppe complète, LFO complets |
| Écran de la wavetable | Le « prisme » : onde décomposée en harmoniques rangés en profondeur ; de face l'onde, de profil le spectre ; rotation à la souris |
| Carré XY | « Écran X-Y » d'oscilloscope : point de la position jouée, trace rémanente, réticule de réglage, grille aux cases de la banque |
| Écran FM | Onde de repère nette et son FM en nuage de traces ; pivot fixe et rotation à la souris ; « tambour » à 2 s par trace ; source du nuage (calculée ou mesurée) à décider sur maquette |

## Maquettes et réponses

| Date | Maquette | Réponse du propriétaire |
|---|---|---|
| 2026-12-02, vers 10 h 27 | [n° 1](maquettes/maquette-1-1440x900.png) : prisme et écran FM en grand (464 × 382), Core 370 px, MONITOR sous le Core, 32 réglages | **« Oui, avec des retouches »** : « Pas besoin que l'onde soit si grande, je propose de diminuer de moitié. Le réseau peut rester petit comme sur la maquette, ce qui nous donne de la place pour d'autres contrôles. » Cases cochées ensuite : prisme **« Moitié aussi (Recommandé) »** ; réglages à ajouter : **accord des opérateurs FM, enveloppe complète, LFO complets** |
| 2026-12-02, vers 10 h 33 | [n° 2](maquettes/maquette-2-1440x900.png) : écrans à mi-hauteur, troisième rangée (LFO 1 à 4 complets à gauche, opérateurs FM 1 à 4 à droite), enveloppe complète dans le bandeau, 52 réglages et 3 emplacements libres | **« Encore des retouches »** : « monitor est trop grand, je pense qu'on peut diminuer la hauteur de 1/3 » |
| 2026-12-02, vers 10 h 35 | [n° 3](maquettes/maquette-3-1440x900.png) : MONITOR de 212 à 141 px de haut ; bande libérée de 448 × 63 px, trop basse pour une rangée de boutons Micro (112 px avec le cadre). Trois usages proposés | **« Types de filtre (Recommandé) »** : trois sélecteurs à plat (type des filtres WT, FM, global) |
| 2026-12-02, vers 10 h 36 | [n° 4](maquettes/maquette-4-1440x900.png) : les trois sélecteurs de type de filtre sous le MONITOR (`flt.wt.type`, `flt.fm.type`, `flt.gl.type`) | en attente |

Choix faits par moi dans la maquette n° 2 et signalés au propriétaire, **non confirmés** : accord fin de chaque opérateur
ajouté à côté du rapport ; bouton CHAR (`fm.char_master`) dans la plaque du réseau ; forme de LFO en sélecteur (paramètre
à choix). Mises en garde données : à 52 réglages la page est dense et ne tiendra pas entière à 960 × 640 (repli ou
défilement à étudier dans le plugin) ; PERFORMANCE reprend des réglages de SOUND DESIGN (mêmes paramètres, affichés deux
fois).

## Faits vérifiés dans le code avant de proposer

- Tailles validées du Design System : XL 132 × 150, S 84 × 96, Micro 64 × 74 (`ui/DesignTokens.h`).
- Tous les réglages des maquettes sont des paramètres existants (`flt.wt/fm/gl.cutoff` et `.res`, `amp.delay/attack/hold/
  decay/sustain/release/curve`, `lfo1..4.rate/shape/phase`, `wt.level/coarse/fine`, `op1..4.ratio/fine/level`,
  `fm.char_master`). Aucun paramètre nouveau ; registre des 703 StableID inchangé.
- Le FM n'a pas de niveau ni d'accord uniques : ils sont par opérateur.
- La banque active et ses harmoniques sont déjà lisibles par l'interface (`resolveBank`, `specMag`) : le prisme ne demande
  aucune ouverture de `plugin/` ni de `source/`.
- Le moteur ne publie pas le signal FM seul : un nuage FM mesuré demanderait la mission moteur.

## Critères

À enregistrer **avant toute mesure**, une fois la disposition validée par le propriétaire.

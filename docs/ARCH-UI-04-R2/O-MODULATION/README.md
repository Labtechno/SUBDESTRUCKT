# R2-O, O-1 — glisser-déposer, anneaux de profondeur, clic droit, limite de 64

Étape 4 du plan d'action de la recette du 2026-12-01. Cahier des charges validé par le propriétaire le 2026-12-03 à
13 h 20 ([CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md)) avec ses quatre choix : un anneau par source (trois au plus,
puis « +n »), profondeur de 25 % au dépôt, profondeur réglée en tirant l'anneau, anneau fin aussi sur les boutons
Micro. Critères MO-DND-01, MO-RING-01, MO-RING-02, MO-MENU-01, MO-LIM-01 et MO-COST-01 enregistrés à cette date.
Maquette validée : [r2o-maquette-anneaux.png](r2o-maquette-anneaux.png), variante A.

**Statut : O-1 fait et mis en service le 2026-12-03 (réponses du propriétaire lues à 16 h 02 : textes validés, profondeur en direct avec le verrou de `plugin/` levé pour ce seul geste, mise en service pour l'essai du lendemain). MO-RING-01, MO-RING-02, MO-DND-01, MO-MENU-01, MO-LIM-01 et MO-COST-01 PASS (c compris, recette macOS de `808edb47`). Gestes de Serum ajoutés le soir même à la demande du propriétaire (O-1i : Alt + glisser, Maj + Alt + clic, Unipolar / Bipolar ; MO-ALT-01 et MO-POL-01 PASS sous Linux) ; défaut préexistant corrigé (O-1j : Maj pris en cours de glisser faisait sauter la valeur ; GEST-FINE-01 PASS). Essai en main dans Reason à faire.**

## Plan de réalisation (écrit le 2026-12-03 à 14 h 30, avant tout code)

### Contraintes et conséquence déclarée

- `source/` et `plugin/` ne sont pas touchés (cahier). Le moteur et le processeur savent déjà ajouter, modifier et
  retirer une liaison (`modAdd`, `modUpdate`, `modRemove`), chacun en une transaction Undo.
- La matrice n'a pas de geste : chaque `modUpdate` est une transaction. Pour tenir MO-RING-02 (« une transaction par
  geste »), l'anneau tiré suit la souris **en aperçu**, et la nouvelle profondeur part au moteur **au relâchement**.
  Entendre la profondeur changer pendant le glisser (comme Serum) demanderait un geste de matrice dans `plugin/` :
  **question pour le propriétaire**, posée à la fin du lot.
- Les nouveaux textes (poignée, menu, noms des sources, compteur, messages de refus) sont listés pour validation par
  le propriétaire avant la mise en service, comme en R2-M. D'ici là, tout le lot est derrière un interrupteur de
  l'éditeur, éteint dans le plugin et allumé par les bancs (même méthode que `useSoundDesignV2()` avant M-6).

### Étapes

| # | Contenu | Critère |
|---|---|---|
| O-1a | **Anneaux** dans le peintre partagé des NEXUS : un anneau par liaison, de la valeur de base à la valeur atteinte, couleur de la famille de la source, point à l'extrémité ; trois au plus, puis « +n » ; tailles S, XL et Micro (anneau fin). Ils remplacent les quatre petits traits actuels. L'anneau et le losange Effective ne changent pas. | MO-RING-01 |
| O-1b | **Tirer un anneau** : prise sur l'anneau ou son point ; aperçu pendant le glisser ; `modUpdate` au relâchement ; aucun geste hôte sur la valeur de base. | MO-RING-02 |
| O-1c | **Poignées et dépôt** : poignée sur chaque source visible (MODULATION : enveloppes, LFO, aléatoires, chaos, suiveurs ; PERFORMANCE : macros ; PROCESS : modules Y2 en service) ; pendant le glisser, les boutons modulables s'allument, les autres réglages montrent le refus ; dépôt = `modAdd` à 25 %. | MO-DND-01 |
| O-1d | **Clic droit** : « Modulate by ▸ » (toutes les sources, noms lisibles) ; pour chaque liaison du bouton : profondeur, inversion, suppression ; même menu au clavier (Maj + F10). | MO-MENU-01 |
| O-1e | **Compteur et limite** : « Links n / 64 » sur la page MODULATION ; à 64, dépôt et menu refusés avec un message qui nomme la limite. | MO-LIM-01 |
| O-1f | **Coût** : aucun repeint au repos ; coût de dessin publié ; ENG-2, GS-05, GS-06 relus (GC-01). | MO-COST-01 |

Puis : liste des nouveaux textes et questions au propriétaire (textes, profondeur en direct, mise en service), mise en
service, recette macOS et essai en main dans Reason.

### Mesure de MO-RING-01, enregistrée le 2026-12-03 à 14 h 35, avant toute mesure

Interrupteur du lot allumé, mode REACTIVE éteint pendant le rendu (sinon le losange Effective, dessiné par-dessus,
masque l'extrémité de l'anneau quand la source est au maximum). Liaisons depuis Macro 1, réglée à 1 : la valeur
Effective publiée par le moteur pour chaque destination est alors la valeur atteinte, **calculée par le moteur** (et
non par l'interface). Destinations choisies pour couvrir les domaines (linéaire, octaves, temps), le signe (profondeur
négative), un paramètre bipolaire, les trois tailles présentes (S, XL, Micro) et un bouton à quatre liaisons.

- (a) Pour chaque bouton affiché d'une destination à une seule liaison : extrémité de l'anneau relevée sur l'image
  (dernier pixel de la couleur de la source le long du cercle de l'anneau, moins le rayon du point) ; écart à la
  position de la valeur Effective publiée ≤ 1 px.
- (b) Bouton à quatre liaisons : trois anneaux dessinés, aux rayons de la géométrie partagée, et « +1 ».
- (c) Aucun anneau (aucun pixel des couleurs de source sur les cercles des anneaux) sur un bouton non modulé.
- (d) Interrupteur éteint : le peintre ignore les anneaux ; image de chaque bouton mesuré (trois tailles, avec et sans
  liaison) identique pixel pour pixel à celle d'une vue sans anneaux, marques de route R1 comprises.

## O-1a : anneaux (2026-12-03, de 14 h 35 à 14 h 55)

- Peintre partagé des NEXUS (`ui/r2/R2Painters`) : champs `rings`, `modRings` et `heldRing` de la vue, géométrie
  `nexusRingGeo` (rendu et prise à la souris). Anneau k à arcR + 2 + 2,6 k (Micro, comme la maquette), trait de 1,8 px,
  point de 4,4 px ; S et XL à la même échelle. Sans l'interrupteur, rien ne change (marques de route R1).
- Commandes (`ui/Components`) : un anneau par liaison active, dans l'ordre de la matrice, jusqu'à la valeur atteinte
  selon la règle du moteur : multiplicative en octaves et en temps, additive ailleurs, bornée à la plage ; l'inversion
  d'une source unipolaire garde la même étendue (le moteur prend 1 − s), celle d'une source bipolaire la retourne ; en
  polarité libre, le décalage s'ajoute.
- Interrupteur `UiContext::modRings`, éteint dans le plugin.

| Critère | Résultat (Linux) |
|---|---|
| **MO-RING-01** | **PASS** : (a) 24 boutons : 9 du produit et 15 boutons autonomes (5 destinations aux tailles XL, S et Micro), extrémité à la valeur Effective publiée par le moteur, pire écart 0,57 px (≤ 1) ; (b) quatre liaisons : 5 boutons, trois anneaux, aucun quatrième, « +1 » ; (c) 283 boutons non modulés, aucun anneau ; (d) interrupteur éteint : 6 images identiques au pixel près |

**Première mesure en échec, déclarée** (banc, pas produit) : la couleur des anneaux était reconnue avec une tolérance
de 40 par composante et sans condition de couverture. Le banc prenait alors pour des anneaux le texte gris clair, les
hachures INACTIVE, le halo des arcs violets de CROSS et les bords presque transparents du point. Il arrondissait aussi
les coordonnées au pixel le plus proche au lieu de prendre le pixel qui contient le point (écart d'un demi-pixel).
Corrigé : tolérance de 20, pixel couvert à plus de moitié, pixel qui contient le point. Seuil de 1 px inchangé.

Captures (interrupteur allumé) : SOUND DESIGN › ENGINES et PERFORMANCE, avec des agrandissements ×3 :
[o1a/](o1a/).

## O-1b : tirer un anneau

### Mesure de MO-RING-02, enregistrée le 2026-12-03 à 14 h 54, avant toute mesure

Interrupteur allumé ; une liaison Macro 1 → WT X (profondeur 0,25) ; bouton du produit (SOUND DESIGN › ENGINES, Micro)
et boutons autonomes S et XL. Événements souris réels sur le bouton : prise sur le point de l'anneau, glisser de 88 px
vers le haut, relâchement ; puis le même geste avec Maj (réglage fin).

- (a) Une transaction par geste : après le geste, la profondeur vaut 0,25 + 88 / 220 = 0,65 (fin : 0,25 + 0,04) à 1e-3
  près ; un seul Undo rend exactement la matrice d'avant le geste.
- (b) Aucun geste hôte sur WT X pendant le geste (écouteur du paramètre hôte), valeur de base inchangée.
- (c) Pendant le glisser, la matrice du moteur ne change pas (conséquence déclarée : aperçu, envoi au relâchement) et
  l'anneau tiré suit la souris (aperçu dessiné).
- (d) Un clic hors des anneaux reste un geste sur la valeur de base (comportement d'avant le lot).

### Réalisation et mesure (2026-12-03, de 14 h 54 à 15 h 00)

- `ContinuousControl::ringAt` (même géométrie que le peintre) ; un appui sur un anneau ou son point tient l'anneau :
  le glisser vertical règle la profondeur de la liaison (220 px pour une profondeur de 1, Maj pour le réglage fin,
  comme la valeur de base) ; l'anneau tiré est dessiné plus épais et suit la souris ; au relâchement, une seule
  transaction `modUpdate`.

| Critère | Résultat (Linux) |
|---|---|
| **MO-RING-02** | **PASS** : bouton du produit (ENGINES, Micro) et boutons XL et S, 6 gestes (normal et fin) : profondeur exacte après le geste (écart 0), un Undo rend exactement la matrice d'avant ; aucun geste hôte sur WT X, valeur de base inchangée ; matrice du moteur inchangée pendant le glisser ; un clic hors des anneaux reste un geste sur la valeur de base |

**Première mesure en échec, déclarée : défaut du produit trouvé par le banc et corrigé.** Après un geste, la commande
gardait sa propre copie de la profondeur jusqu'au rafraîchissement suivant de la matrice (10 Hz). Si un Undo arrivait
avant ce rafraîchissement, la copie de l'éditeur ne changeait pas et l'anneau restait sur la profondeur annulée ; le
geste suivant partait de là (0,69 au lieu de 0,29). Corrigé : après la transaction, la copie de la matrice de l'éditeur
est relue tout de suite ; plus de copie locale.

## O-1c : poignées et dépôt

### Mesure de MO-DND-01, enregistrée le 2026-12-03 à 15 h 02, avant tout code et toute mesure

Interrupteur allumé. Poignées attendues : MODULATION (AMP, WT, FM, AUX1, AUX2, LFO1 à LFO4, Random Hold, Random
Smooth, Chaos, Follower 1 à 3), PERFORMANCE (Macro 1 à 4), PROCESS (chaque module Y2 en service ; un Y2 est mis en
service dans chaque emplacement pour la mesure).

- (a) **Poignées** : chaque poignée attendue est affichée dans son espace ; un glisser réel sur elle (événements souris)
  ouvre une opération de glisser de l'éditeur qui décrit sa source, et aucune autre.
- (b) **Dépôt** : pour chaque source, dépôt sur un bouton modulable de chaque taille présente dans chaque espace
  (PERFORMANCE, SOUND DESIGN, ENGINEERING) : exactement une liaison de plus (bonne source, bon paramètre, profondeur
  0,25) et une transaction (un Undo rend la matrice d'avant).
- (c) **Refus** : dépôt sur un réglage non modulable (sélecteur, interrupteur, bouton d'un paramètre non modulable) :
  aucune liaison ; refus visible (message qui dit « not modulatable », réglage marqué pendant le survol).
- (d) **Surbrillance** : pendant le glisser, chaque bouton modulable visible est marqué, et lui seul ; plus rien après
  la fin du glisser.

### Réalisation et mesure (2026-12-03, de 15 h 02 à 15 h 17)

- Poignée `ModGrip` (« ✥ drag » dans un cadre de la couleur de la source, comme la maquette ; signe seul dans les
  plaques serrées : aléatoires, chaos, suiveurs, macros), visible seulement avec l'interrupteur du lot : 5 enveloppes
  et 4 LFO (MODULATION, à droite de l'étiquette de la rangée), Random Hold, Random Smooth, Chaos, Follower 1 à 3
  (intitulés des sections), Macro 1 à 4 (PERFORMANCE, coin du bouton), Y2 WT1 à GL2 (PROCESS, en-tête d'un DESTRUCT
  réglé en Y2).
- L'éditeur est conteneur et cible du glisser : un calque au-dessus de tout, transparent aux clics, marque les boutons
  modulables visibles (cadre de la couleur de la source, plein sous la souris) et, sur un réglage non modulable, un
  voile gris avec « not modulatable » ; dépôt = `modAdd` à 25 % (une transaction) ; refus = message dans la barre
  (« not modulatable »), aucune liaison.
- Le glisser du système ne peut pas être simulé sans écran : le banc envoie de vrais événements souris à la poignée,
  qui doit demander à l'éditeur l'opération de sa source ; le survol, le dépôt, le début et la fin sont les appels que le
  conteneur de JUCE fait à l'éditeur. Le glisser réel sera vu à l'essai en main dans Reason.

| Critère | Résultat (Linux) |
|---|---|
| **MO-DND-01** | **PASS** : (a) 25 poignées sur 25, chacune demande l'opération de sa source ; (b) 4 boutons cibles (espace × taille, les 3 espaces), 100 dépôts : une liaison exacte chaque fois (source, paramètre, 25 %), un Undo rend la matrice d'avant ; (c) 6 refus : réglage marqué au survol, aucune liaison, message « not modulatable » ; (d) surbrillance exacte dans 18 contextes, plus rien après la fin |

**Première mesure en échec, déclarée (banc)** : pour le refus, le banc prenait aussi une cellule d'action sans paramètre
(DRONE de la barre), qui n'est pas un réglage et que l'éditeur ne connaît pas comme tel. Corrigé : le refus est mesuré
sur des réglages de paramètre (commandes du registre de l'éditeur). Critère inchangé.

Captures : [o1c/](o1c/) (poignées de MODULATION, Y2 de PROCESS, glisser de LFO1 sur ENGINES avec la surbrillance).

## O-1d : clic droit

### Mesure de MO-MENU-01, enregistrée le 2026-12-03 à 15 h 24, avant tout code et toute mesure

Interrupteur allumé ; bouton du produit (ENGINES, Micro) et boutons autonomes XL et S d'un paramètre modulable.

- (a) **Sources** : le menu d'un bouton modulable contient « Modulate by » avec toutes les sources (33), chacune sous son
  libellé d'interface (`modSourceLabel`, celui de l'Inspector) ; aucun nom interne (`modSourceName` : « lfo1 »,
  « env.amp »…) n'apparaît dans le menu.
- (b) **Transactions** : choisir une source ajoute exactement une liaison (25 %) ; pour une liaison du bouton, choisir une
  profondeur, l'inversion puis la suppression donnent chacune exactement une transaction (un Undo rend la matrice
  d'avant ce choix) et l'effet attendu (profondeur, inversion basculée, liaison retirée).
- (c) **Clavier** : Maj + F10 sur le bouton qui a le focus ouvre le même menu.
- (d) Un bouton non modulable n'a pas « Modulate by ».

### Réalisation et mesure (2026-12-03, de 15 h 24 à 15 h 29)

- Menu d'un bouton modulable (interrupteur allumé) : sous-menu « Modulate by » (les 33 sources, libellés de
  l'Inspector), puis un sous-menu par liaison du bouton (« LFO2  +25 % ») avec six profondeurs (−100 %, −50 %, −25 %,
  +25 %, +50 %, +100 %), « Invert » et « Remove ». Maj + F10 ouvre le menu. Chaque choix = une transaction ; la copie de
  la matrice de l'éditeur est relue tout de suite.

| Critère | Résultat (Linux) |
|---|---|
| **MO-MENU-01** | **PASS** (première mesure) : produit (ENGINES, Micro), XL et S ; toutes les sources, aucun nom interne ; 12 choix (ajouter, profondeur, inverser, supprimer), chacun une transaction et son effet ; Maj + F10 ouvre le menu ; 3 boutons non modulables sans « Modulate by » |

CI du commit `2fbde204` (O-1a, O-1b) : le job principal a été annulé sans machine (file d'attente macOS, aucun test
exécuté) ; preuves R2-B2 (run 124) : barrière PASS, GC-01 lu (aucun dépassement reproductible ; ENG-2 1,47 à 1,60, page
ENGINES 1,13 à 1,35, GS-05 1,31, GS-06 non concluant : dans les plages des runs précédents). Le run suivant (O-1c) couvre
le tout.

## O-1e : compteur et limite

### Mesure de MO-LIM-01, enregistrée le 2026-12-03 à 15 h 34, avant tout code et toute mesure

Interrupteur allumé ; page MODULATION affichée.

- (a) **Compteur exact** : avec 0, 5, 63 puis 64 liaisons dans la matrice, le compteur de la page MODULATION, visible,
  affiche « Links n / 64 » avec n = nombre de liaisons de la matrice du processeur.
- (b) **Limite** : à 64 liaisons, un dépôt sur un bouton modulable et un choix « Modulate by » n'ajoutent rien (64
  liaisons, matrice inchangée) et la barre affiche un message qui nomme la limite (« 64 »). À 63, un dépôt ajoute la
  64e liaison.

### Réalisation et mesure de MO-LIM-01 (2026-12-03, de 15 h 34 à 15 h 38)

- Compteur `ModLinksCounter` dans l'en-tête de la plaque LFO (page MODULATION), visible avec l'interrupteur ; couleur
  d'alerte à 64 (le texte dit le nombre). La limite est celle du moteur : à 64, `modAdd` refuse et la barre affiche
  « Modulation rejected: matrix: more than 64 connections » (texte déjà validé, table des messages du moteur).

| Critère | Résultat (Linux) |
|---|---|
| **MO-LIM-01** | **PASS** (première mesure) : compteur exact à 0, 5, 63 et 64 liaisons ; à 64, dépôt et menu refusés, message qui dit « 64 » ; à 63, le dépôt ajoute la 64e |

## O-1f : coût

### Mesure de MO-COST-01, enregistrée le 2026-12-03 à 15 h 38, avant toute mesure

- (a) **Aucun repeint au repos** : interrupteur allumé, liaisons depuis les macros (sources immobiles sans geste) sur des
  boutons visibles des quatre pages du SOUND DESIGN et de la PERFORMANCE, blocs audio traités sans note, 60
  rafraîchissements par page : aucun repeint de la vue, hors bandes de repère des aperçus de LFO (règle de RM-COST-01).
- (b) **Coût de dessin publié** : pour chacune de ces pages, médiane de 30 dessins de la page entière avec les anneaux
  et sans (interrupteur éteint), mêmes liaisons ; publié, sans seuil.
- (c) **ENG-2, GS-05 et GS-06 pas pires qu'avant le lot** (GC-01, mêmes bancs, même machine) : mesurables seulement
  quand le plugin dessine les anneaux, c'est-à-dire à la mise en service ; d'ici là l'interrupteur est éteint et le
  produit mesuré par GC-01 est celui d'avant le lot. Résultat attendu à la mise en service.

### Réalisation et mesure de MO-COST-01 (2026-12-03, de 15 h 38 à 15 h 46)

| Critère | Résultat (Linux) |
|---|---|
| **MO-COST-01** | **(a) et (b) PASS** : aucun repeint au repos sur ENGINES, CROSS, PROCESS, MODULATION et PERFORMANCE (hors écrans animés : bandes de repère des LFO, oscilloscope du MONITOR) ; coût de dessin publié, médiane avec / sans anneaux : ENGINES 9,9 / 9,9 ms, CROSS 7,5 / 6,8, PROCESS 5,4 / 5,4, MODULATION 10,5 / 9,2, PERFORMANCE 10,5 / 15,9 (mesures de la machine de travail, bruitées). **(c) à la mise en service** (GC-01 sur Mac, anneaux dessinés). |

**Première mesure en échec, déclarée (banc)** : la clause (a) écrite à 15 h 38 citait la règle de RM-COST-01 (« hors écrans
animés ») mais n'en nommait que les bandes des LFO ; l'oscilloscope du MONITOR de la PERFORMANCE, qui trace le signal de
sortie à chaque bloc (silence compris), comptait donc 60 repeints. Il est exclu comme écran animé ; aucun repeint d'un
bouton, d'un anneau, d'une poignée ou du compteur.

Recette macOS d'O-1a à O-1c (CI du commit `66e34118`) : barrière **PASS** ; MO-RING-01, MO-RING-02 et MO-DND-01 PASS ;
RealtimeSanitizer 0 violation ; pluginval PASS. GC-01 (run 125), lu : GS-01 en échec sur la seule série ENG-2 à 75 %
(rapport 1,77, réserve connue, dans la plage des runs 115 à 124) ; page ENGINES 1,48 et 1,12 (non concluant, dans le
seuil) ; GS-05 1,30 ; GS-06 non concluant. Le plugin mesuré n'a pas encore les anneaux (interrupteur éteint).

Recette macOS d'O-1d à O-1f (CI du commit `28826f79`, lue le 2026-12-03 à 16 h 19) : barrière **PASS** (282 critères,
AUT-02 seul échec connu) ; MO-MENU-01, MO-LIM-01 et MO-COST-01 (a, b) PASS, MO-RING-01, MO-RING-02 et MO-DND-01
toujours PASS ; RealtimeSanitizer 0 violation (contrôle négatif détecté) ; pluginval PASS (rigueur 10). Le Component Lab
n'a pas tourné : aucune machine macOS attribuée en 15 minutes (« The job was not acquired by Runner of type hosted even
after multiple attempts », capacité de GitHub), aucun test exécuté ; le run suivant le couvre. GC-01 (run 126, deux
alternances), lu : GS-01 en échec sur la seule série **ENG-8 à 150 %** (DIAGNOSTICS, rendu de l'éditeur entier ;
rapport 1,70, dépassement reproductible ; 13,5 à 13,7 ms contre 7,7 à 8,4 ms pour la référence), au-dessus de sa plage
de vigilance (×1,2 à ×1,6, revue des réserves du 2026-11-30 ; 1,75 non concluant au run 125) ; ENG-2 à 100 % 1,59 et
page ENGINES 1,44 à 1,51 non concluants ; GS-05 1,30 ; GS-06 PASS. Aucun fichier du lot ne touche le panneau
DIAGNOSTICS (texte du HUD) ; la surcouche du dépôt n'est créée qu'au premier glisser. Constat consigné sans
conclusion : à relire dans la campagne à cinq alternances de la mise en service.

## Nouveaux textes, à valider par le propriétaire avant la mise en service

[O-NOUVEAUX-TEXTES.csv](O-NOUVEAUX-TEXTES.csv) : « drag » des poignées, infobulle des poignées, « not modulatable »,
« Modulate by », profondeurs signées (+25 %, −40 %), « Invert », « Remove », « (inverted) », « Links n / 64 ». Textes
repris sans changement : libellés des sources (ceux de l'Inspector) et message de limite du moteur
(« Modulation rejected: matrix: more than 64 connections », table déjà validée).

## Questions au propriétaire et réponses (cases cochées le 2026-12-03, réponses lues à 16 h 02)

| Question | Réponse |
|---|---|
| Valider les nouveaux textes (« drag », « not modulatable », « Modulate by », « +25 % » et « −40 % », « Invert », « Remove », « Links 12 / 64 ») ? | **« Oui, tout valider (Recommandé) »** |
| Entendre la profondeur changer pendant qu'on tire l'anneau, comme dans Serum (toucher `plugin/` pour garder un seul Undo par geste) ? | **« Oui, lever le verrou pour ça seul (Recommandé) »** |
| Mettre l'étape 4 en service dans le plugin ? | **« Oui, pour l'essai de demain (Recommandé) »** |

Conséquences : [O-NOUVEAUX-TEXTES.csv](O-NOUVEAUX-TEXTES.csv) passe au statut « validé » ; le verrou de `plugin/` est
levé pour le seul geste de la matrice (O-1g ci-dessous) ; l'interrupteur du lot s'allume dans le plugin (O-1h). La clause
(c) de la mesure de MO-RING-02 (« pendant le glisser, la matrice du moteur ne change pas ») n'était que la conséquence
déclarée du verrou ; elle est remplacée par décision du propriétaire : **pendant le glisser, la profondeur de la
liaison dans la matrice du processeur suit la souris, sans transaction intermédiaire** (le reste du critère est
inchangé : une transaction par geste, aucun geste hôte, valeur de base inchangée).

## O-1g : geste de la matrice (verrou de `plugin/` levé pour ce seul geste)

- `plugin/PluginProcessor` (31 lignes ajoutées) : `modGestureBegin()` garde l'état d'avant ; `modUpdateLive()` applique
  la liaison au moteur sans transaction ; `modGestureEnd()` enregistre une seule transaction Undo (« matrice :
  modification ») si la matrice a changé, et signale à l'hôte l'état modifié (INC-22).
- Anneau tiré : début du geste à l'appui, la profondeur part au moteur à chaque mouvement (le son suit la souris), fin
  du geste au relâchement ; un geste interrompu (commande détruite) est fermé.
- **MO-RING-02 PASS** avec la clause (c) remplacée par décision du propriétaire : pendant le glisser, la profondeur de
  la matrice du processeur suit la souris (deux relevés par geste, 6 gestes), sans transaction intermédiaire (un seul
  Undo rend la matrice d'avant le geste).

## O-1h : mise en service (2026-12-03, après les réponses de 16 h 02)

- L'interrupteur du lot est allumé dans le plugin (`MainEditor`, une ligne) : anneaux, poignées, glisser-déposer, clic
  droit et compteur sont en service.
- Suite du wrapper, lot en service : **282 critères, AUT-02 seul échec connu, barrière PASS** (aucun autre banc touché :
  UI04-CLIP, P1-APPLY, B204-APPLY, TEL-SRC, RK-COST-01, RM-LAY-01, RM-COST-01 PASS) ; contrôle clang 0 erreur, 0
  avertissement ; laboratoire et toutes les cibles construits. `source/` inchangé.
- Reste : recette macOS de la compilation, **MO-COST-01 (c)** (GC-01 sur Mac, anneaux dessinés), nouvelle référence du
  verrou de `plugin/`, essai en main dans Reason.

### Recette macOS de la mise en service (CI du commit `808edb47`, lue le 2026-12-03 à 16 h 50)

- Preuves R2-B2 (run 127) : barrière **PASS** (282 critères, AUT-02 seul échec connu) ; MO-RING-01, MO-RING-02,
  MO-DND-01, MO-MENU-01, MO-LIM-01 et MO-COST-01 (a, b) PASS sur Mac, lot en service. Component Lab : succès (il couvre
  aussi le run manqué de `28826f79`).
- Job principal (compilation, tests du cœur, pluginval, paquet) et RealtimeSanitizer : **non exécutés**, aucune machine
  macOS attribuée en 15 minutes (« The job was not acquired by Runner of type hosted even after multiple attempts »,
  capacité de GitHub). Le run du commit suivant (O-1i) les couvre.
- **MO-COST-01 (c) PASS**, campagne GC-01 à cinq alternances, anneaux dessinés, lue avec la règle déjà appliquée au run 125
  (chaque série dans la plage des runs d'avant le lot, 115 à 123, et aucun dépassement reproductible) : ENG-2 1,67 / 1,87 /
  1,26 à 75 / 100 / 150 % (non concluants ; plage d'avant le lot 1,13–2,09 / 1,11–1,90 / 0,88–1,37) ; GS-06 non
  concluant, 0 dépassement reproductible (comme 6 des 8 runs d'avant le lot) ; GS-05 1,39 (plage d'avant le lot
  1,30–1,52 ; 1,47 en R2-K, jugé sans gêne par le propriétaire). **Point signalé** : GS-05 est plus haut qu'aux runs 124 à
  126 du lot, interrupteur éteint (1,30–1,31 ; environ 8 Mo de plus à l'ouverture de l'éditeur) ; cause non isolée, à
  suivre aux runs suivants.
- GS-01 non concluant, **0 dépassement reproductible** sur 42 séries : ENG-8 à 150 % revient à 1,26 (le 1,70 du run 126,
  sur deux alternances, ne se reproduit pas) ; page ENGINES 1,31 et 1,68, non concluants (tendance déjà signalée).
- Nouvelle référence du verrou de `plugin/` : **`808edb47`** (`git diff 808edb47 -- plugin/` vide ; MM-2 à MM-4 demandent
  chacun leur propre levée).

### Essai en main dans Reason (avec celui du SOUND DESIGN)

1. **Glisser** la poignée « drag » d'un LFO (SOUND DESIGN › MODULATION) sur un bouton : les boutons modulables
   s'allument ; au dépôt, un anneau apparaît (25 %) ; Undo l'enlève. Déposer sur un sélecteur : « not modulatable ».
2. **Tirer l'anneau** vers le haut ou le bas : le son suit la souris ; au relâchement, un seul Undo rend la profondeur
   d'avant.
3. **Clic droit** sur un bouton : « Modulate by » (toutes les sources) ; pour une liaison : profondeur, Invert, Remove.
4. **Compteur** « Links n / 64 » en haut de la plaque LFO.
5. Les **macros** (PERFORMANCE) et les **Y2** (PROCESS, DESTRUCT en Y2) ont aussi leur poignée.
6. **Alt + glisser** sur un bouton modulé (hors anneau) : la profondeur de la première liaison suit la souris, comme
   dans Serum ; un seul Undo. Sur un bouton sans modulation, Alt + clic remet toujours la valeur par défaut. (O-1i)
7. **Maj + Alt + clic** sur un bouton modulé : la liaison passe de Bipolar (anneau des deux côtés) à Unipolar (anneau
   d'un seul côté) et retour ; le clic droit propose aussi « Unipolar » et « Bipolar ». (O-1i)
8. **Maj en cours de glisser** (bouton, curseur, case de valeur, anneau) : le réglage devient fin sans que la valeur
   saute ; lâcher Maj revient au rythme normal sans saut. (O-1j)

### Couleurs des familles de sources (proposition, visible sur les captures avant validation)

Enveloppes, LFO, aléatoires et chaos, macros, suiveurs, Y2, MIDI : une teinte par famille, prise dans la palette du
Design System ; la forme (anneau, point, « +n ») porte l'information, la couleur n'est jamais seule (règle R1).

## O-1i : gestes de Serum (demande du 2026-12-03 à 16 h 20)

Question du propriétaire : « Est ce que avec ces nouvelles fonctionnalités inspirer de serum, les raccourcis clavier
sérum ont il également été repris ? » Constat : en partie. Repris : glisser la poignée d'une source sur un bouton,
tirer l'anneau, clic droit pour choisir une source, Maj pour le réglage fin, molette, Cmd / Ctrl + clic pour la valeur
par défaut (SERUM-RESET, R2-E). Manquaient : Alt + glisser sur un bouton modulé (profondeur), Maj + Alt + clic
(unipolaire / bipolaire, écarté en R2-E) et le double-clic de Serum 2 (saisie d'une valeur).

### Réponses du propriétaire (cases cochées, lues à 16 h 28 et 16 h 29)

| Question | Réponse |
|---|---|
| Serum règle la profondeur avec Alt + glisser sur le bouton ; ici Alt + clic remet le défaut. Reprendre ? | **« Oui, boutons modulés (Recommandé) »** : Alt + glisser règle la profondeur ; sur un bouton sans modulation, Alt + clic remet encore le défaut |
| Maj + Alt + clic bascule unipolaire / bipolaire ; le reprendre, et l'ajouter au clic droit ? | **« Oui, geste et clic droit (Recommandé) »** |
| Double-clic = saisir une valeur (Serum 2) au lieu du retour au défaut ? | **« Garder comme aujourd'hui (Recommandé) »** |
| Quand ? | **« Ce soir, pour l'essai de demain (Recommandé) »** |
| Textes « Unipolar » et « Bipolar » au clic droit (en bipolaire, l'anneau s'étend des deux côtés du bouton, comme dans Serum) | **« Oui, valider (Recommandé) »** |

Conséquence : la clause de SERUM-RESET (R2-E) « Alt + clic (existant) inchangé » est remplacée par décision du
propriétaire : Alt + clic remet le défaut sur un bouton sans modulation ; sur un bouton modulé, Alt + glisser règle la
profondeur. Cmd / Ctrl + clic remet toujours le défaut, partout. `source/` et `plugin/` ne sont pas touchés : le moteur
a déjà les réglages nécessaires et le geste de la matrice existe (O-1g).

### Définitions (écrites le 2026-12-03 à 16 h 31, avant tout code)

- **Course d'une liaison** : valeurs prises par la destination quand la source parcourt toute sa plage (source
  bipolaire : −1 à 1 ; unipolaire : 0 à 1), selon la règle du moteur (inversion, courbe, polarité, décalage), à
  profondeur donnée. Sources bipolaires du moteur : Note (keytrack), Pitch Bend, LFO1 à LFO4, Random Hold, Random
  Smooth, Chaos ; les autres sont unipolaires.
- **Bipolar** : la course est centrée sur la valeur de base. **Unipolar** : elle part de la valeur de base, d'un seul
  côté. Une liaison neuve garde le mode naturel de sa source (bipolaire ou unipolaire).
- **Codage, avec les réglages existants du moteur** : mode naturel = polarité « Centered » (décalage 0) ; source
  bipolaire en Unipolar = polarité « Free », décalage +1 ; source unipolaire en Bipolar = « Free », décalage −0,5.
  Profondeur, courbe, inversion, via et rythme inchangés : l'étendue de la course ne change pas, elle glisse de la
  moitié de son étendue. Avec une courbe non linéaire, la règle du moteur s'applique telle quelle (en « Free », la
  courbe porte sur toute la course).
- **Anneau** : il couvre toute la course (de la plus petite à la plus grande valeur atteinte, courbe comprise) ; le
  point marque la valeur atteinte quand la source est à son maximum (règle de MO-RING-01, inchangée). Conséquences
  déclarées : l'anneau d'une liaison bipolaire s'étend des deux côtés du bouton (annoncé au propriétaire avec les
  textes) ; celui d'une source unipolaire inversée a son point sur la base (la source au maximum ramène le bouton à la
  base).
- **Alt + glisser** : sur un bouton modulé, hors anneau, règle la profondeur de la première liaison (anneau
  intérieur) avec le geste de l'anneau tiré (O-1g : le son suit la souris, une transaction au relâchement ; Maj pendant
  le glisser = réglage fin). Alt + clic sans mouvement sur un bouton modulé : rien. Bouton sans modulation : Alt + clic
  remet le défaut (inchangé).
- **Maj + Alt + clic** sur un bouton modulé : bascule la liaison sous la souris (sinon la première) entre Bipolar et
  Unipolar (une liaison ni l'un ni l'autre, réglée ailleurs avec un autre décalage, passe en Bipolar) ; une
  transaction. **Clic droit** : « Unipolar » et « Bipolar » pour chaque liaison, le mode actuel coché ; une
  transaction par choix.

### Critères (enregistrés le 2026-12-03 à 16 h 31, avant tout code et toute mesure)

- **MO-ALT-01** : sur un bouton modulé de chaque taille (Micro du produit, page ENGINES ; S et XL autonomes), geste
  normal et geste fin : (a) Alt + glisser change la profondeur de la première liaison dans la matrice du processeur
  pendant le geste (deux relevés par geste, valeur attendue à 1e-3), sans transaction intermédiaire ; au relâchement,
  une transaction, et un Undo rend la matrice d'avant ; (b) aucun geste hôte sur la valeur de base, valeur de base
  inchangée ; (c) Maj tenu : variation divisée par le facteur fin ; (d) Alt + clic sans mouvement sur un bouton
  modulé : matrice et valeur inchangées, aucune transaction ; (e) sur un bouton sans modulation, Alt + clic remet la
  valeur par défaut.
- **MO-POL-01** : (a) Maj + Alt + clic sur un bouton modulé fait passer sa liaison de Bipolar à Unipolar puis retour
  (source bipolaire et source unipolaire) : une transaction par clic, un Undo rend la liaison d'avant ; valeur de
  base, profondeur, courbe, inversion et via inchangées ; au clic droit, « Unipolar » et « Bipolar » pour chaque
  liaison, le mode actuel coché, chaque choix faisant le même changement en une transaction ; (b) effet dans le
  moteur, courbe linéaire, Macro 1 (à 0 puis à 1) et Pitch Bend (aux deux butées) : valeurs Effective publiées aux
  deux extrêmes de la source = course définie ci-dessus, calculée à partir de la valeur de la source publiée par le
  moteur (écart ≤ 1e-3 de la plage normalisée), dans les deux modes ; (c) anneau : ses deux bouts aux positions des
  valeurs atteintes aux deux extrêmes, ±1 px, point au bout de la source au maximum ; en Bipolar, anneau des deux
  côtés de la valeur de base.
- Repassés sans changement : MO-RING-01, MO-RING-02, MO-DND-01, MO-MENU-01, MO-LIM-01, MO-COST-01 et le banc de
  SERUM-RESET (clause Alt remplacée ci-dessus) ; barrière.

### Réalisation (2026-12-03, de 16 h 31 à 16 h 46)

- `ui/Components` : `modCourse` (course d'une liaison, règle du moteur, 257 points pour les courbes non monotones),
  `modSpan` et `modWithSpan` (Unipolar / Bipolar, codage déclaré ci-dessus) ; l'anneau couvre la course et son point
  reste à la valeur atteinte source au maximum ; prise à la souris sur toute la course. Alt + glisser hors anneau sur un
  bouton modulé = geste de l'anneau intérieur ; Maj + Alt + clic = bascule de la liaison sous la souris (sinon la
  première) ; Maj pris ou lâché pendant un geste d'anneau : la profondeur repart de la position (pas de saut). Clic
  droit : « Unipolar » et « Bipolar », mode coché ; un choix déjà coché ne fait aucune transaction.
- `ui/r2/R2Painters` : l'anneau reçoit sa course (bouts bas et haut) ; sans course, rendu d'O-1 inchangé.
- `source/` et `plugin/` inchangés (`git diff 27974a80 -- source/` et `git diff 808edb47 -- plugin/` vides).

### Mesures (Linux, 2026-12-03 : première mesure à 16 h 42, en échec ; seconde à 16 h 46)

| Critère | Résultat (Linux) |
|---|---|
| **MO-ALT-01** | **PASS** : bouton du produit (ENGINES, Micro), XL et S ; 6 gestes Alt + glisser (normal et fin, Maj pris pendant le glisser) : la profondeur de la première liaison suit la souris pendant le geste, une transaction (un Undo rend la matrice d'avant), aucun geste hôte, base inchangée ; Alt + clic sans mouvement sur un bouton modulé : rien (3 / 3) ; sans modulation : retour au défaut (3 / 3) |
| **MO-POL-01** | **PASS** : (a) Maj + Alt + clic, Macro 1 et Pitch Bend, aller et retour : 4 clics, codage exact, une transaction, reste de la liaison et base inchangés ; clic droit : 4 menus, mode coché juste, l'autre choix = une transaction, le choix coché = aucune ; (b) Effective aux deux extrêmes, deux modes : 8 mesures, pire écart 6e-8 ; (c) anneau : 16 images, bouts à 0,51 px au pire, Bipolar des deux côtés de la base |

**Première mesure en échec, déclarée (banc)** : MO-ALT-01 et MO-POL-01 ont d'abord échoué (profondeur lue 0, codage
« faux ») : l'aide du banc gardait un pointeur vers la matrice rendue par `currentMod()`, un objet temporaire détruit
aussitôt ; la lecture tombait dans une mémoire libérée. Le banc garde maintenant une copie. Le produit n'a pas changé
entre les deux mesures.

Suite du wrapper : **284 critères, AUT-02 seul échec connu, barrière PASS** ; MO-RING-01 (pire 0,57 px), MO-RING-02,
MO-DND-01, MO-MENU-01, MO-LIM-01, MO-COST-01, SERUM-RESET et les autres bancs SERUM PASS. Contrôle clang des fichiers
modifiés : 0 erreur ; 7 avertissements, tous préexistants (obsolescence de `createEditorIfNeeded` dans
`WrapperTests.cpp`, lignes non touchées). INV-01 local : 0 manquant. Laboratoire et toutes les cibles construits.

Captures (anneau de LFO1 sur WT X, ×3) : [Bipolar](o1i/r2o-o1i-wt-x-lfo1-bipolar-x3.png),
[Unipolar](o1i/r2o-o1i-wt-x-lfo1-unipolar-x3.png).

Reste : recette macOS (CI du commit), essai en main dans Reason (points 6 à 8 de la liste ci-dessus).

Recette macOS d'O-1i (CI du commit `83d87334`, lue le 2026-12-03 à 17 h 25) : job principal **PASS** (cœur 189 critères
et wrapper 284, échecs tous connus, barrière PASS ; RealtimeSanitizer 0 violation, contrôle négatif détecté ; pluginval
PASS, rigueur 10 ; paquet construit) ; preuves R2-B2 (run 128) : barrière **PASS**, **MO-ALT-01 et MO-POL-01 PASS sur
Mac**, captures versées ; Component Lab : succès. GC-01, cinq alternances : GS-01 non concluant, 0 dépassement
reproductible sur 42 séries (ENG-2 1,38 à 1,65 ; ENG-8 à 150 % 1,49 ; page ENGINES 1,34 et 1,63, tous non concluants) ;
GS-06 non concluant, 0 dépassement reproductible ; GS-05 1,35 (plage d'avant le lot 1,30–1,52 ; 1,39 au run 127).

## O-1j : Maj pris en cours de geste (défaut préexistant trouvé pendant O-1i)

Constat du 2026-12-03 vers 16 h 55, en relisant le code des gestes : sur les boutons NEXUS et les curseurs PLASMA, la
règle écrite dans le code (« changement de mode fin en cours de geste : repartir de la position ») ne s'applique jamais
(la condition compare Maj à elle-même) ; la case de valeur n'a pas cette règle. Conséquence : prendre Maj **pendant** un
glisser recalcule tout le déplacement au rythme fin et la valeur **saute** vers son point de départ (Maj tenu dès l'appui
marche). L'anneau tiré d'O-1i (premier code de 16 h 46) avait le même saut au moment du changement. Or Serum, et ce
qu'on a dit au propriétaire (« Maj pour le réglage fin »), supposent qu'on peut prendre Maj en cours de route. Correction
sans choix de conception (la règle écrite dans le code est rétablie), déclarée ici.

### Critère (enregistré le 2026-12-03 à 16 h 59, avant tout code et toute mesure)

- **GEST-FINE-01** : pendant un glisser sur un bouton NEXUS (produit), un curseur PLASMA, une case de valeur et un
  anneau (profondeur, Alt + glisser), prendre puis lâcher Maj ne fait pas sauter la valeur : à l'événement où Maj
  change, la valeur prolonge le mode d'avant (écart ≤ 1e-4, plage normalisée) ; ensuite la variation suit le nouveau
  rythme (fin : facteur fin, à 1 % près). Maj tenu dès l'appui : bancs existants inchangés (MO-RING-02, MO-ALT-01 et les
  bancs de glisser des commandes).

### Correction et mesures (2026-12-03, de 16 h 59 à 17 h 11)

- `ui/Components` : bouton NEXUS, curseur PLASMA, case de valeur et anneau gardent le mode fin en vigueur dans le
  geste ; le déplacement jusqu'à l'événement où Maj change compte au rythme d'avant, puis le geste repart de cette
  position au nouveau rythme. Maj tenu dès l'appui : inchangé.
- Banc de MO-ALT-01 précisé (clause (c) inchangée) : le geste fin prend Maj **en cours** de glisser, comme un
  musicien, au lieu de l'avoir à l'événement suivant l'appui ; il vérifie aussi l'absence de saut.

| Critère | Résultat (Linux) |
|---|---|
| **GEST-FINE-01** | **PASS** (17 h 05, revu à 17 h 11) : bouton du produit, PLASMA, case de valeur et anneau (Alt + glisser) : aucun saut quand Maj est pris puis lâché, rythme fin ×0,1 entre les deux ; pire écart 4,4e-8 |
| MO-ALT-01 (banc précisé) | PASS |

**Preuve du défaut** : le même banc, sur le code d'avant la correction (commit `83d87334`), est en **échec** :
« bouton (produit) : événement 2, 0,218 au lieu de 0,382 » (la valeur retombait de 16 % de la plage quand Maj était pris
après 30 px) ; MO-ALT-01, banc précisé, en échec aussi (anneau). Sur le code corrigé : PASS.

Suite du wrapper : **285 critères, AUT-02 seul échec connu, barrière PASS** ; contrôle clang des fichiers modifiés 0
erreur, 0 avertissement ; INV-01 local 0 manquant ; laboratoire et toutes les cibles construits ; `source/` et `plugin/`
inchangés.

Recette macOS d'O-1j (CI du commit `49b12a2b`, version de l'essai du lendemain, lue le 2026-12-03 à 17 h 56) : job
principal **PASS** (cœur 189 critères et wrapper 285, échecs tous connus, barrière PASS ; RealtimeSanitizer 0 violation ;
pluginval PASS, rigueur 10 ; paquet construit) ; preuves R2-B2 (run 129) : barrière **PASS**, **GEST-FINE-01,
MO-ALT-01 et MO-POL-01 PASS sur Mac** ; Component Lab : succès. GC-01, cinq alternances : GS-01 non concluant, 0
dépassement reproductible (ENG-2 1,43 à 1,75 ; ENG-8 à 150 % 1,55 ; page ENGINES 1,39 et 1,72) ; GS-06 non concluant,
0 dépassement reproductible ; GS-05 1,40 (plage d'avant le lot 1,30–1,52). Commande d'installation envoyée au
propriétaire avec la liste d'essai (version `49b12a2b`).

# R2-O, O-2 — page MATRIX

Cahier des charges validé le 2026-12-03 (réponses lues à 17 h 46, [CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md) §8) :
cinquième onglet du SOUND DESIGN, tableau à gauche et réseau à droite, l'essentiel visible et le reste sous « … », clic
sur une destination = sa page et son bouton. Critères MX-TAB-01, MX-EDIT-01, MX-SYNC-01, MX-LAY-01, MX-COST-01 et
MX-NAV-01 enregistrés à 17 h 46.

## Plan de réalisation (écrit le 2026-12-03 à 17 h 52, avant tout code)

- `source/` et `plugin/` ne sont pas touchés : la matrice a déjà ses transactions (`modAdd`, `modUpdate`, `modRemove`)
  et le geste de la quantité tirée existe (O-1g : `modGestureBegin`, `modUpdateLive`, `modGestureEnd`).
- Tout le lot est derrière un **interrupteur de l'éditeur** (`UiContext::matrixPage`), éteint dans le plugin, allumé par
  les bancs ; éteint, le SOUND DESIGN garde ses quatre onglets (aucun changement des bancs et de GC-01).
- Le réseau réutilise ce qui existe : vue `NeuralView` et scène `sbd::r2::net::matrixScene` (outil MODULATION
  d'ENGINEERING), avec un hôte propre à la page ; le tableau est nouveau (rangées façon Serum).

| # | Contenu | Critères |
|---|---|---|
| O-2a | Interrupteur, cinquième onglet MATRIX, deux plaques ; tableau en lecture (une rangée par liaison : marche, source, quantité, destination, mode, courbe, via, « … ») ; compteur « Links n / 64 » ; réseau à droite | MX-TAB-01, MX-LAY-01 (première partie) |
| O-2b | Réglages dans les rangées (marche, source, quantité tirée avec le geste de la matrice, saisie, destination, mode, courbe, via et sa part ; sous « … » : lissage, rythme audio, verrou, retrait) ; « + Add link » | MX-EDIT-01 |
| O-2c | Synchronisation : rangée choisie ⇄ liaison allumée dans le réseau ; changements faits ailleurs | MX-SYNC-01 |
| O-2d | Clic sur une destination : sa page s'ouvre, le bouton est montré | MX-NAV-01 |
| O-2e | Coût, mise en page complète (petites fenêtres, zooms), nouveaux textes à valider, questions de mise en service | MX-COST-01, MX-LAY-01 |

## O-2a : page, tableau en lecture, réseau (2026-12-03, de 17 h 58 à 18 h 12)

- `ui/MatrixPage` (nouveau) : deux plaques (MATRIX à gauche, NETWORK à droite) ; une rangée par liaison, dans l'ordre de
  la matrice publiée : marche (interrupteur), source (pastille de sa famille et nom), quantité (barre centrée sur zéro,
  « +25 % »), destination (page de sa commande et nom hôte, « ENGINES › WT X » ; nom hôte seul si aucune commande ne la
  montre), mode (Unipolar / Bipolar, définitions d'O-1i), courbe (vignette de la courbe du moteur), via (« Mod Wheel ·
  100 % » ou « — »), « … » (réglages en O-2b) ; compteur « Links n / 64 ». Réseau : vue NEURAL et scène de l'outil
  MODULATION d'ENGINEERING, hôte propre à la page ; choisir une rangée allume sa liaison.
- `ui/SoundDesignV2` : cinquième onglet MATRIX quand l'interrupteur `UiContext::matrixPage` est allumé (éteint dans le
  plugin) ; éteint, quatre onglets comme avant. Nom lisible des destinations cherché dans les quatre pages.
- Listes de compilation : `cmake/Plugin.cmake` et `lab/CMakeLists.txt`.

| Critère | Résultat (Linux, première mesure, 18 h 06) |
|---|---|
| **MX-TAB-01** | **PASS** : cinq onglets avec l'interrupteur ; matrices de 0, 1, 32 et 64 liaisons (aucun ajout refusé) : 97 rangées vérifiées, ordre et nombre exacts, cellules exactes (marche, source, quantité signée, destination, mode, courbe, via), aucun nom interne |

Constats déclarés :
- Défaut vu sur la première capture, avant toute mesure : le séparateur « › » des destinations s'affichait en caractères
  faux (un texte UTF-8 réencodé lors de l'écriture du code) ; corrigé avant la mesure. Le banc aurait refusé la
  destination.
- Le laboratoire ne se liait plus (liste de sources sans la nouvelle page) ; corrigé.
- À 1440 × 900, 6 destinations sur 97 sont coupées dans leur colonne (par exemple « MODULATION › ENV AUX1 Sustain ») :
  constat consigné, à corriger avec MX-LAY-01 (O-2e).
- Le libellé de la liaison choisie dans le réseau garde les mots d'ENGINEERING (« control », « #3 ») et peut chevaucher
  un nom de destination : à revoir en O-2e (et O-3).

Suite du wrapper : **286 critères, AUT-02 seul échec connu, barrière PASS** (interrupteur éteint : aucun autre banc
touché) ; contrôle clang 0 erreur, 0 avertissement ; INV-01 0 manquant ; laboratoire et toutes les cibles construits ;
`source/` et `plugin/` inchangés. Capture de la page réelle (mêmes liaisons que la maquette) :
[r2o-o2a-matrix-1440x900.png](o2/r2o-o2a-matrix-1440x900.png).

## O-2b : réglages dans les rangées

### Précisions de MX-EDIT-01, écrites le 2026-12-03 à 18 h 13, avant tout code (le critère, enregistré à 17 h 46, ne change pas)

- **Souris**, une transaction par choix : marche (clic sur l'interrupteur) ; source (liste des sources par famille ; le
  mode Unipolar / Bipolar de la liaison est gardé) ; quantité (glisser horizontal avec le geste de la matrice : le son
  suit, une transaction au relâchement, Maj fin sans saut ; double-clic : saisie en pourcentage) ; destination (le
  « ▾ » ouvre la liste des destinations modulables par page ; un clic sur le nom relève d'O-2d) ; mode (clic : Unipolar
  ⇄ Bipolar) ; courbe (liste des courbes) ; via (liste des sources avec « None », puis part : 25, 50, 75 ou 100 %) ;
  « … » : lissage (0, 5, 20, 50, 200 ms), rythme audio (marche / arrêt), verrou contre Randomize (marche / arrêt),
  retrait. « + Add link » : source puis destination, liaison ajoutée à 25 % (comme le dépôt d'O-1).
- **Clavier**, la page ayant le focus : flèches haut / bas = rangée ; gauche / droite = quantité (Maj : fin), une
  transaction par appui ; Espace = marche ; Entrée = liste de la cellule courante ; Tab / Maj + Tab = cellule suivante
  / précédente ; Suppr = retrait de la liaison.
- Mesure : chaque réglage fait sur une liaison de chaque mode, effet relu dans la matrice du processeur, un Undo rend la
  matrice d'avant ; quantité tirée : la matrice suit pendant le geste, une seule transaction ; aucun geste hôte sur une
  valeur de base.

### Réalisation et mesures (2026-12-03, de 18 h 13 à 18 h 27)

- `ui/MatrixPage` : clic sur une cellule = son réglage (interrupteur, listes des sources par famille, des destinations
  par page, des courbes et des via avec leur part, menu « … » : Smooth, Audio rate, Lock (Randomize), Remove) ;
  quantité tirée à l'horizontale dans le geste de la matrice (règle sans saut d'O-1j pour Maj), double-clic : saisie
  en pourcentage (vrai signe moins accepté) ; clavier (flèches, Tab, Entrée, Espace, Suppr) ; « + Add link » (source
  puis destination, 25 %) ; un choix déjà en place ne fait aucune transaction ; « ▾ » dessiné sur les cellules source
  et destination (listes).
- Colonnes rééquilibrées (quantité, via et source un peu plus étroites, tableau à 59 % de la page) : à 1440 × 900, plus
  aucun texte coupé (22 coupés après l'ajout des « ▾ », 6 en O-2a).

| Critère | Résultat (Linux) |
|---|---|
| **MX-EDIT-01** | **PASS** (seconde mesure, 18 h 19, revue à 18 h 25) : deux liaisons, une par mode ; 32 réglages (marche, source avec mode gardé, quantité tirée, saisie, destination, mode, courbe, via et sa part, lissage, rythme audio, verrou, retrait, ajout, clavier) : chaque effet relu dans la matrice du processeur, un Undo rend la matrice d'avant ; la quantité suit la souris pendant le geste, une seule transaction ; aucun geste hôte ; choix déjà en place sans transaction |
| MX-TAB-01 | PASS (inchangé) |

**Première mesure en échec, déclarée (banc)** : à 18 h 17, MX-EDIT-01 refusait le changement de mode de la liaison Macro 1
(Bipolar ⇄ Unipolar) : l'expression du banc qui lit le mode d'une liaison codée était fausse pour une source
unipolaire (le banc confondait « Free » et le mode naturel) ; le produit donnait bien Unipolar. Le banc lit
maintenant le mode avec la règle du codage déclaré (O-1i). Le produit n'a pas changé entre les deux mesures.

Suite du wrapper : **287 critères, AUT-02 seul échec connu, barrière PASS** ; contrôle clang 0 erreur, 0 avertissement ;
INV-01 0 manquant ; laboratoire et toutes les cibles construits ; `source/` et `plugin/` inchangés. Capture :
[r2o-o2b-matrix-1440x900.png](o2/r2o-o2b-matrix-1440x900.png).

## O-2c : synchronisation du tableau et du réseau

### Précisions de MX-SYNC-01, écrites le 2026-12-03 à 18 h 29, avant tout code (le critère, enregistré à 17 h 46, ne change pas)

- Rangée choisie (clic, flèches) → sa liaison seule est allumée dans le réseau (liaison au focus de la scène).
- Réseau → tableau : un clic sur une liaison choisit sa rangée et la fait défiler dans la vue si elle est cachée ; un
  clic sur une source marque les rangées de cette source (cahier : « la ou les lignes ») ; un clic dans le vide efface
  le choix.
- Changement fait ailleurs (anneau, dépôt, clic droit, Undo, autre page) : rangées et réseau le montrent au
  rafraîchissement suivant ; le choix est gardé si la liaison existe encore, effacé sinon.
- Mesure : (a) chaque rangée choisie, liaison au focus = la sienne et une seule liaison de la scène porte cet
  identifiant ; (b) chaque liaison du réseau choisie, rangée choisie = la sienne et visible dans la vue du tableau
  (64 liaisons, défilement) ; (c) source choisie dans le réseau : rangées marquées = celles de cette source ; (d) ajout,
  réglage, retrait et Undo faits par le processeur : après le rafraîchissement, rangées et liaisons de la scène
  (identifiants) = matrice, choix gardé ou effacé selon le cas.

### Réalisation et mesure (2026-12-03, de 18 h 29 à 18 h 33)

- `ui/MatrixPage` : une rangée choisie est amenée dans la vue du tableau (défilement) ; une source choisie dans le
  réseau marque ses rangées (fond et filet plus légers que la rangée choisie) ; le reste existait depuis O-2a (rangée →
  liaison au focus, liaison → rangée, relecture de la matrice à chaque changement).

| Critère | Résultat (Linux, première mesure, 18 h 31) |
|---|---|
| **MX-SYNC-01** | **PASS** : (a) 20 rangées choisies, chacune avec sa seule liaison au focus ; (b) 38 liaisons choisies dans le réseau (64 liaisons), chacune avec sa rangée choisie et visible, dont 25 hors de la première vue ; (c) trois sources choisies, 192 contrôles de marque, aucun écart ; (d) ajout, réglage, retrait et Undo faits par le processeur : rangées et réseau à jour, choix gardé puis effacé au retrait |

Suite du wrapper : **288 critères, AUT-02 seul échec connu, barrière PASS** ; contrôle clang 0 erreur, 0 avertissement ;
INV-01 0 manquant ; laboratoire et toutes les cibles construits ; `source/` et `plugin/` inchangés.

CI du commit `2b7fd4a0` (O-2a) : preuves R2-B2 réussies (compilation et suite du wrapper sur Mac) ; job principal et
Component Lab **non exécutés**, aucune machine macOS attribuée (« The job was not acquired by Runner of type hosted
even after multiple attempts », comme le commit de documents `0f369213`) ; le run suivant les couvre.

## O-2d : clic sur une destination

### Précisions de MX-NAV-01, écrites le 2026-12-03 à 18 h 35, avant tout code (le critère, enregistré à 17 h 46, ne change pas)

- Un clic sur le **nom** de la destination (le « ▾ » ouvre la liste, O-2b) ouvre la page du SOUND DESIGN où sa commande
  est montrée, fait défiler la vue jusqu'à elle en petite fenêtre, et la signale par un cadre de la couleur de
  modulation qui s'efface en 1,5 s (signal de repérage).
- Une commande cachée (module d'un autre type, par exemple) ne compte pas : nom et clic suivent les commandes visibles.
- Destination sans commande visible dans les pages : rien ne bouge, et la rangée le dit pendant 3 s à la place du nom
  (« not shown on a page », texte à valider en O-2e).
- Mesure : destinations d'ENGINES, de MODULATION et de PROCESS, en grande fenêtre (1440 × 900) et en petite (960 × 640,
  pages en pile) : onglet ouvert = page de la commande, commande visible dans la fenêtre, cadre visible autour d'elle ;
  destination sans commande : onglet MATRIX gardé, rangée qui le dit.

### Réalisation et mesure (2026-12-03, de 18 h 35 à 18 h 40)

- `ui/SoundDesignV2` : recherche des commandes **visibles** seulement (le nom des destinations et le clic suivent la
  même règle) ; `revealParam` ouvre la page de la commande (navigation de l'éditeur), fait défiler la vue jusqu'à elle
  et pose un cadre de repérage de la couleur de modulation qui s'efface en 1,5 s.
- `ui/MatrixPage` : clic sur le nom de la destination = sa page ; sans commande visible, la rangée dit « not shown on a
  page » pendant 3 s à la place du nom (texte à valider en O-2e).

| Critère | Résultat (Linux, première mesure, 18 h 38) |
|---|---|
| **MX-NAV-01** | **PASS** : en 1440 × 900 et en 960 × 640 (pages en pile), une destination d'ENGINES, de MODULATION et de PROCESS : 6 clics, onglet de la commande ouvert, commande visible dans la fenêtre, cadre de repérage autour d'elle ; destination sans commande visible : 2 clics, onglet MATRIX gardé, rangée qui le dit |

Suite du wrapper : **289 critères, AUT-02 seul échec connu, barrière PASS** ; contrôle clang 0 erreur, 0 avertissement ;
INV-01 0 manquant ; laboratoire et toutes les cibles construits ; `source/` et `plugin/` inchangés.

Complément (18 h 43) : la page MATRIX n'est plus créée qu'à l'allumage de son interrupteur (éteint dans le plugin :
aucune commande, aucune mémoire, aucun coût de plus, donc rien de changé pour GC-01 tant qu'elle est éteinte). Suite du
wrapper repassée : 289 critères, AUT-02 seul échec connu, barrière PASS ; MX-TAB-01, MX-EDIT-01, MX-SYNC-01 et
MX-NAV-01 PASS ; contrôle clang 0 erreur ; laboratoire et toutes les cibles construits.

Reste d'O-2 (O-2e) : mise en page à toutes les tailles et à tous les zooms (MX-LAY-01 ; sous 760 px de large, rangées
sur deux lignes envisagées pour ne couper aucun texte), coût (MX-COST-01, GC-01 sur Mac à la mise en service), mots du
réseau (« control », « #3 »), liste des nouveaux textes (« MATRIX », « NETWORK », en-têtes de colonnes, « + Add link »,
« not shown on a page », ligne de source du réseau, menus « Smooth », « Audio rate », « Lock (Randomize) »), puis
questions de mise en service au propriétaire, après son essai d'O-1.

### Recette macOS d'O-2a à O-2d (CI du commit `1d14198`, lue le 2026-12-03 à 19 h 44)

- Job principal **PASS** : cœur 189 critères et wrapper 289, échecs tous connus, barrière PASS ; RealtimeSanitizer 0
  violation ; pluginval PASS, rigueur 10. Component Lab : succès. Les runs d'`ae432c41` (O-2b, O-2c) n'avaient pas
  tourné (aucune machine macOS attribuée) : celui-ci les couvre.
- Preuves R2-B2 (run 133) : barrière **PASS** ; **MX-TAB-01, MX-EDIT-01, MX-SYNC-01 et MX-NAV-01 PASS sur Mac**
  (interrupteur allumé par les bancs) ; MO-ALT-01, MO-POL-01 et GEST-FINE-01 toujours PASS.
- GC-01 (run 133, **deux** alternances), lu : **GS-01 en échec sur trois séries**, page ENGINES du SOUND DESIGN à 75 %
  (SD-0, rapport 1,99, garanti 1,59), DIAGNOSTICS à 100 % (ENG-8, 1,88, garanti 1,60) et ENG-2 à 75 % (1,83, garanti
  1,60) ; GS-06 non concluant (0 dépassement reproductible) ; GS-05 1,32 (non concluant). Le produit mesuré a la page
  MATRIX éteinte et **non créée** : rien de ce lot n'entre dans ces rendus (GP-01 rend l'éditeur sans aucune liaison ;
  les liaisons du banc ne sont ajoutées qu'après). Sur les runs 124 à 133, SD-0 à 75 % va de 1,35 à 1,99, ENG-8 à 100 %
  de 1,17 à 1,88, ENG-2 à 75 % de 1,10 à 2,28 : séries connues pour bouger d'un run à l'autre, et deux alternances ont
  déjà donné des dépassements que la campagne suivante n'a pas confirmés (ENG-8 à 150 % : 1,70 au run 126, 1,26 au
  run 127). **Constat consigné sans conclusion** : campagne à cinq alternances lancée sur le même code (commit de ce
  constat, marqué pour la campagne) ; si SD-0 reste au-dessus du seuil, la mesure ciblée de la page ENGINES déjà prévue
  sera proposée au propriétaire.

## Essai dans Reason fait par Claude à la demande du propriétaire (2026-12-03, 20 h 30 – 20 h 38)

À 20 h 30 le propriétaire a écrit « tu peux faire les tests ». Claude a fait l'essai sur le Mac du propriétaire (Reason 14, Apple M4 Max, macOS 26.5.2), par commande de l'écran, sur la version installée par le propriétaire : ENGINEERING › DIAGNOSTICS affiche `0.5.0-b263371856 commit 49b12a2bda10`. Ce n'est **pas** l'essai en main du propriétaire : les jugements de confort, de lisibilité et d'écoute lui restent, et la clôture d'O-1 attend toujours sa main.

| Point | Fait | Constat |
|---|---|---|
| 1 Quatre pages | ENGINES, CROSS, PROCESS, MODULATION ouvertes | Affichées. Fenêtre petite et défilement vertical non essayés (Claude n'a pas redimensionné la fenêtre de Reason). |
| 2 PROCESS › SIGNAL FLOW | clic sur FLT, DST1, DST2 de la voie WT | La liste du type s'ouvre à chaque fois, type en place coché (F3 DRIVE, N1 FOLD, OFF). |
| 3 MODULATION | point de l'enveloppe WT déplacé ; LFO2 dessiné | DEC 300 → 635 ms ; UNDO puis REDO puis UNDO en un pas chacun. LFO2 passe à CUSTOM (aussi en PERFORMANCE). Les lignes de phase des LFO avancent (LFO libres). La note du clavier à l'écran de Reason n'est pas arrivée au plugin (crête à −inf) : relance de phase sur note non vue. |
| 4 Gestes, automation, ancien preset | UNDO/REDO seulement | Automation et « ancien preset, même son » non faits (écoute). |
| 5 Glisser la poignée LFO1 | poignée « drag » de LFO1 déposée sur Chaos RATE | Cibles éclairées pendant le glisser ; « Modulation added », compteur Links 1 / 64. Glisser l'anneau non fait (anneau trop fin pour être visé sûrement à distance). |
| 6 Clic droit | menu du bouton modulé | « LFO1 +25 % » : Depth −100…+100 %, Unipolar, Bipolar (coché), Invert, Remove. Unipolar puis Invert cochés et repris dans le libellé « (inverted) » ; Depth +50 % ; « Modulate by » liste toutes les sources ; Remove → « Modulation removed », Links 0 / 64. UNDO défait chaque pas jusqu'à retirer le lien, REDO le remet. |
| 7 Raccourcis | Maj+Alt+clic | Bascule Unipolar → Bipolar (« Modulation edited »). Alt+glisser et Maj en cours de geste **non faits** : l'outil de Claude ne sait pas tenir une touche pendant un glisser. Couverts par MO-ALT-01 et GEST-FINE-01 au banc, restent à la main du propriétaire. |
| 8 Proposition d'enregistrement | type du filtre WT changé, puis Reason › Quitter | Reason demande « Souhaitez-vous enregistrer les modifications… « Sans titre » ? » ; Claude a choisi **Annuler**, Reason reste ouvert. Réserve : le morceau sans titre contenait déjà d'autres réglages, la preuve que ce seul changement suffit demande un morceau enregistré puis rouvert. |
| 9 Filtre WT OFF | PERFORMANCE › WT FILTER TYPE › OFF | CUTOFF et RES affichent « OFF ». |
| 10 Gel S2 à une autre fréquence | non fait | Écoute : au propriétaire. |

État laissé dans le morceau ouvert du propriétaire : filtre WT sur OFF, LFO2 dessiné, aucun lien. Rien n'a été enregistré.

## Campagne GC-01 à cinq alternances de 07bb89c : n'a pas tourné (lecture du 2026-12-03, 20 h 43)

La campagne attendue sur 07bb89c n'a pas eu lieu. Le flux « R2-B2 preuves macOS » ne part sur un push que si celui-ci touche `tests/wrapper/`, `tests/perf/`, `tests/support/`, `ui/` ou son propre fichier ; 07bb89c ne touchait que ce README. Le marqueur `[gc01-campagne]` était donc sans effet. Erreur de Claude, déclarée ici. La question de SD-0 (ENGINES à 75 %, 1.99 au run 133) reste ouverte : aucune nouvelle mesure.

Reprise : un commit porteur du marqueur, puis un lancement manuel du flux sur ce commit (`workflow_dispatch`, le flux lit le message du commit de tête), poussé et lancé seulement CI au repos.

Même commit 07bb89c, flux ARCH-G4 : `build-test-package`, `manual-playwright` et `local-build-script` réussis ; le travail `RealtimeSanitizer (Engine::process)` est annulé au bout de 15 minutes exactement (18 h 45 → 19 h 00 UTC), comme à 17 h 35 ; même motif que les annulations de capacité déjà relevées (machines macOS non attribuées), sans lien avec ce commit qui ne touche que la documentation. Le run suivant (d469940) le rejoue.

## Essai en main du propriétaire (2026-12-03, message de 20 h 59) et O-1k

Constats du propriétaire, dans Reason, sur 49b12a2bda10 :

| Geste | Constat |
|---|---|
| Alt + glisser sur un bouton modulé par une enveloppe | fonctionne |
| Alt + glisser sur un bouton modulé par un LFO | **ne fonctionne pas** : la profondeur ne bouge pas |
| Un seul UNDO après Alt + glisser | OK |
| Alt + clic sans modulation : défaut | OK |
| Maj pris en cours de geste (plus fin, sans saut, retour sans saut) | OK |
| Glisser l'anneau (ENV et LFO), « Modulation edited », un seul UNDO | OK |

Défauts ajoutés par le propriétaire : le carré blanc de sélection autour d'un bouton cliqué encombre le réglage de modulation ; l'anneau de modulation a le même bleu que l'arc de la valeur.

Diagnostic (Claude, 21 h 04, sans changer le code) : le bouton essayé, Amp Attack, porte trois liaisons (ENGINEERING › MODULATION › TABLE : #2 ENV Amp, #3 LFO1, #4 LFO1). Alt + glisser règle par construction la **première** liaison (O-1i), ici l'enveloppe : les anneaux des LFO ne bougent pas. Au banc, MO-ALT-01 rejoué avec LFO1 seul comme source passe (essai local, non poussé). Le code suit la règle écrite ; c'est la règle qui ne convient pas sur un bouton à plusieurs liaisons. Le doublon LFO1 → Amp Attack montre aussi qu'une même source peut être reliée deux fois au même bouton.

Décisions du propriétaire (réponses cochées, 21 h 04) :

1. Alt + glisser règle la liaison dont l'anneau est **le plus proche du pointeur** au clic.
2. Glisser (ou choisir au menu) une source **déjà reliée** au même bouton : pas de deuxième liaison, **l'existante est reprise**.
3. Le carré de sélection n'apparaît **qu'au clavier** (Tab), jamais après un clic souris.
4. Anneaux de modulation en **magenta**, une seule couleur pour toutes les sources ; captures envoyées au propriétaire avant de figer.

Critères enregistrés avant tout code (21 h 04), jamais abaissés :

- **MO-ALT-02** : sur un bouton à trois liaisons, pour chacune k, un Alt + clic hors de toute tolérance d'anneau mais au plus près (distance radiale) de l'anneau k, puis un glisser vertical, change la profondeur de la liaison k selon la règle de MO-ALT-01 et laisse les deux autres inchangées à 1e-6 ; centre du bouton : anneau intérieur ; un seul Undo rend la matrice d'avant ; aucun geste hôte ; vérifié sur le bouton du produit et les tailles XL et S. MO-ALT-01 reste PASS.
- **MO-DUP-01** : pour chaque chemin d'ajout (dépôt de la poignée, « Modulate by », page MATRIX « + Add link », Inspector « + LINK », vue TABLE « + LINK »), ajouter une source déjà reliée à la même destination ne crée aucune liaison (nombre inchangé, matrice identique, aucune entrée d'Undo) ; dans « Modulate by » les sources déjà reliées sont cochées ; une source non reliée s'ajoute toujours (contrôle). Le moteur (`source/`, verrouillé) n'est pas touché.
- **UI-FOCUS-01** : pour chaque contrôle qui dessine un cadre de sélection (bouton rotatif, glissière, champ de valeur, liste), après un clic souris aucun pixel du cadre de sélection (couleur `tok::focus`) n'est peint ; après un passage au clavier (Tab), le cadre est peint ; le focus clavier lui-même (flèches, Entrée) reste disponible après le clic.
- **MO-COL-01** : tous les anneaux de modulation et leur « +n » sont peints d'une seule couleur magenta ; écart de teinte d'au moins 60° avec l'arc de valeur de chaque domaine (WT, FM, CROSS, MOD, ENGINEERING) et contraste d'au moins 3:1 avec le fond des plaques ; mesuré sur les pixels d'une capture.

Clôture : essai en main du propriétaire dans Reason ; la couleur est figée seulement après son accord sur captures.

### O-1k : réalisation (2026-12-03, de 21 h 05 à 21 h 32)

Précision déclarée de MO-ALT-02 (avant toute mesure) : « au plus près (distance radiale) » est remplacé par « au plus près du **tracé** de l'anneau (course et point) », lecture fidèle de la décision « l'anneau le plus près de la souris » ; elle coïncide avec la distance radiale là où le pointeur fait face à la course de l'anneau. Au centre du bouton, l'anneau intérieur (inchangé).

Ce qui change :

- **Alt + glisser** (et Maj + Alt + clic) hors d'un anneau prend l'anneau dont le tracé est le plus proche du pointeur (`ContinuousControl::nearestRing`), au lieu de la première liaison. Sur un anneau, inchangé.
- **Doublons** : `modLinkedId` (UI seule, `source/` intact) ; le dépôt d'une source déjà reliée n'ajoute rien et affiche « already linked » (nouveau texte, proposé dans O-NOUVEAUX-TEXTES.csv) ; « Modulate by » coche les sources déjà reliées et n'ajoute rien si l'on en choisit une ; Inspector et TABLE n'ajoutent rien ; page MATRIX « + Add link » sélectionne la liaison existante. Reste possible, non couvert par MO-DUP-01 : changer la source ou la destination d'une liaison existante (menus des cellules) vers un couple déjà relié.
- **Cadre de sélection** : `ui/FocusVisible.h` ; toutes les commandes peignent le cadre par `focusShown` au lieu de `hasKeyboardFocus` ; un clic souris (écoute globale) le cache, Tab arrivé à l'éditeur ou une navigation dans le tableau de la page MATRIX le montre ; le focus clavier lui-même reste donné au clic. Aussi appliqué à MICRO CHOICE, ActionCell, onglets, moniteurs, éditeurs de courbe et vues réseau, par cohérence.
- **Couleur** : `tok::modRing` = #F050B8, tous les anneaux et leur « +n ». Capture `o1k-anneaux-magenta.png` (rendu réel agrandi ×3) envoyée au propriétaire ; **figée par le propriétaire** pendant la réalisation (réponse cochée « Oui, figer (Recommandé) »).

Bancs existants adaptés (critères inchangés), déclarés : NX-08 et EC31-KB mesurent le « focus clavier visible » ; le banc donne désormais le focus comme au clavier (`focusNoteKeyboard`) puis rend l'état. MO-RING-01 et MO-POL-01 repéraient les anneaux par la couleur de leur source ; ils les repèrent par `tok::modRing`. Premier passage : NX-08, EC31-KB, MO-RING-01, MO-POL-01 en FAIL pour ces raisons, puis PASS.

Défauts du banc trouvés pendant la mesure, déclarés : MO-DUP-01 comptait aussi les boutons REMOVE des rangées de la TABLE comme boutons d'ajout (11 chemins au lieu de 5, un REMOVE retirait la liaison) ; corrigé en ne prenant que les deux boutons d'ajout par leur texte. MO-ALT-02 visait d'abord des points là où les trois courses se superposent (l'anneau intérieur y est réellement le plus proche) puis des points trop près du centre ; corrigé : liaisons aux courses distinctes (Macro1 +0,2, Macro2 −0,2, LFO1 ±0,45), point juste à l'intérieur de l'anneau intérieur, hors tolérance, face à la course visée (bout de course pour l'anneau 2, seul à cet endroit).

Mesures (suite complète, Linux, `/tmp/k62`) : barrière **PASS**, 293 critères, seul échec connu AUT-02. MO-ALT-02 PASS (12 cas, 0 erreur) ; MO-DUP-01 PASS (5 chemins, 0 ajout, contrôle LFO2 ajouté) ; UI-FOCUS-01 PASS (4 commandes, 0 cadre après clic, 0 absence après Tab, branchement 1) ; MO-COL-01 PASS (683 pixels francs d'anneau, 679 magenta, écart de teinte minimal 66°, contraste 5,06:1, saturation 0,67 contre 0,06) ; MO-ALT-01, MO-POL-01, MO-RING-01, NX-08, EC31-KB PASS. Contrôle clang 0 erreur, aucun avertissement hors obsolescences connues ; INV-01 local PASS ; laboratoire et toutes les cibles construits ; `source/` et `plugin/` inchangés (27974a80, 808edb47).

Limite du banc : l'écoute globale de la souris par le Desktop JUCE n'est pas déclenchée par les événements simulés ; le banc appelle l'objet branché directement. La preuve en vrai est l'essai en main.

À l'essai du propriétaire : Alt + glisser sur Amp Attack (trois liaisons) en visant chaque anneau ; déposer LFO1 une deuxième fois (« already linked », rien d'ajouté) ; clic sur un bouton (pas de carré), puis Tab (carré) ; couleur magenta.

Campagne GC-01 : la reprise prévue pour 07bb89c (lancement manuel) est remplacée par ce commit, qui touche `ui/` (le flux R2-B2 part donc sur le push) et porte le marqueur `[gc01-campagne]` : cinq alternances sur le code d'O-1k, comparées à la référence 0517426a. La question de SD-0 (ENGINES à 75 %) y est lue sur le code courant, qui change le dessin des boutons.

## Essais restants faits par Claude à la demande du propriétaire (2026-12-03, de 21 h 37 à 21 h 44)

Sur la version installée (49b12a2bda10, pas encore O-1k), dans le morceau ouvert du propriétaire, fenêtre du plugin réduite par lui (environ 920 × 590).

| Essai | Constat |
|---|---|
| Petite fenêtre | SOUND DESIGN › PROCESS et MODULATION : barre de défilement verticale ; tout est atteint en faisant défiler, avec et sans Inspector ouvert, jusqu'à OUTPUT SAFETY et CAPTURE ; rien de coupé. Il faut beaucoup de crans de molette. La molette au-dessus d'un bouton règle ce bouton : Claude a vérifié qu'aucune valeur n'a changé pendant ses défilements. |
| Phase d'un LFO sur une note | Piste SUBDESTRUCKT 1 sélectionnée, clavier à l'écran de Reason en mode Souris : la note arrive (crête −2,9 dBFS). RETRIG FREE : le trait avance en continu. RETRIG NOTE : le trait repart au début à chaque note puis avance. RETRIG remis sur FREE. |
| Automation | Enregistrement (bouton rouge de Reason) d'un geste sur LFO1 RATE : Reason inscrit « Enregistrement de la piste ». À la lecture le bouton du plugin bouge seul (1,00 → 5,16 Hz). Mais la courbe rejouée ne suit pas le geste : elle reste vers 5,2 Hz au lieu de redescendre ; un deuxième geste plus lent (montée puis descente jusqu'à 0,37 Hz) n'a pas été vu à la lecture. Les gestes de Claude sont des déplacements synthétiques très rapides et la piste d'automation n'a pas pu être regardée (séquenceur trop petit) : **non conclu**, à refaire à la main par le propriétaire en regardant la piste. Les deux enregistrements et un changement de paramètre fait entre eux ont été annulés dans Reason (Édition › Annuler, libellés vérifiés) ; LFO1 RATE remis à 1,00 Hz. |
| Ancien preset | **Non fait** : charger un preset aurait remplacé le patch en cours du propriétaire, non enregistré (9 liaisons). |
| Gel S2, son qui suit l'automation, même son de l'ancien preset | Écoute : au propriétaire. |

### Suite des essais, à la demande du propriétaire (« tu peux faire ce qu'il reste », 21 h 45 ; « recommencer à partir d'un nouveau projet », 21 h 51) — de 21 h 46 à 21 h 56

- **Automation : OK.** Les premiers essais n'étaient pas valables : le premier clic dans la fenêtre du plugin ne faisait que l'activer, et le geste tombait dans le décompte d'une mesure (« Pre ») de Reason. Refait au calme, séquenceur seul affiché : une piste « LFO1 Rate » apparaît sous SUBDESTRUCKT 1, avec un seul tracé lisse qui monte puis descend comme le geste, sans marche visible. À la lecture, le bouton du plugin bouge seul en suivant la courbe (11,4 → 48 → 110 → 27 → 2,4 → 0,59 Hz). Hors du clip, Reason revient à la valeur d'avant l'enregistrement (comportement de Reason). Nettoyage dans le morceau du propriétaire : enregistrements et réglages de Claude annulés (Édition › Annuler, libellés lus un par un), LFO1 RATE à 1,00 Hz, affichage remis (mixeur et rack), fenêtre du plugin remise à sa place puis fermée.
- **Ancien preset : non fait, faute de matière.** Une deuxième instance avait été créée dans le morceau du propriétaire puis retirée par Annuler, jusqu'à « Création de SUBDESTRUCKT ». La liste des presets ne contient que les presets d'usine (dossier /Users/subd/Library/Labtechno/SUBDESTRUCKT/Presets) : aucun preset enregistré avec une version précédente. Le chargement d'un preset d'usine se fait sans erreur (« State loaded »). **Constat** : juste après le chargement, le nom du preset est déjà marqué modifié (« Doom Fold Comb * », « Init (0.1.0-b5) * », « (modified) » dans PRESETS / STATE). À examiner.
- **Gel S2 : OK (mesure visuelle).** Fait dans un **nouveau projet Reason** (« Sans titre 2 »), patch Init, WT DESTRUCT 1 = S2 SPECTRAL, FFT 2048, DECAY 1,00, DRONE, note B2. Spectre du plugin (moniteur SPECTRUM), positions des pics relevées sur les captures : à 44,1 kHz, son gelé = son vivant (pics 260, 277, 290, 301, 310, 318, 325, 331, 337 px, deux gels identiques) ; à 48 kHz, son gelé = son vivant (274, 287, 298, 307, 314, 321, 328, 333, 338 px). Le gel garde donc la hauteur aux deux fréquences. Entre 44,1 et 48 kHz, les harmoniques aigus du **son vivant** aussi se décalent de 3 à 4 px (le fondamental de 1 px) : décalage non uniforme sur l'échelle logarithmique, donc de l'affichage « INDICATIVE », pas de la hauteur ; à confirmer à l'oreille. Au changement de fréquence le son gelé s'arrête (l'emplacement n'était pas armé : persistance seulement si armé, comportement prévu). Fréquence de Reason remise à 44 100 Hz (interface AF16Rig, horloge ARTURIA inchangée). Projet d'essai laissé ouvert, DRONE éteint, non enregistré.

### Écoutes du propriétaire (2026-12-03, réponse cochée à 21 h 58)

Le propriétaire a fait les trois écoutes demandées, dans le projet d'essai : même hauteur d'un si (B2) à 44,1 et 48 kHz, gel S2 (hauteur de la note jouée, sans artefact), automation du CUTOFF du filtre WT (le son suit en douceur). Réponse cochée : « Faites, les 3 sont OK ». Le décalage des aigus vu sur le spectre entre 44,1 et 48 kHz est donc un défaut d'affichage du moniteur SPECTRUM (« INDICATIVE »), pas de hauteur : noté pour un lot ultérieur. Ancien preset : **sans objet**, le propriétaire n'a ni ancien morceau ni ancien preset (message de 21 h 57) ; la compatibilité des anciens états reste couverte par les bancs.

Restent ouverts : défaut « preset marqué modifié dès le chargement » ; décalage d'affichage du SPECTRUM selon la fréquence ; essai en main d'O-1k (version 32a7783, à recompiler et installer par le propriétaire).

### CI macOS de 32a7783 (O-1k, marqueur `[gc01-campagne]`), lue le 2026-12-03 à 22 h 37

- **R2-B2 preuves macOS** (run 47197039308) : barrière wrapper **PASS** (293 critères, AUT-02 connu) ; MO-ALT-02, MO-DUP-01,
  UI-FOCUS-01 et MO-COL-01 **PASS sur macOS** (MO-COL-01 : 712 pixels francs, 701 magenta).
- **Campagne GC-01 à cinq alternances** (référence 0517426a) : GS-01 ECHEC par **une** série, **ENG-2@100**
  (ENGINEERING › MODULATION en vue réseau) : médiane ×2,07, garanti ×1,56, dépassement reproductible — réserve ENG-2
  connue (×1,62 à ×1,67 sur le Mac le 2026-12-01), à traiter avec O-3 (réseaux). **SD-0@75 : non concluant** (médiane
  ×1,67, garanti ×1,21) : pas de dépassement reproductible de la page ENGINES, **aucune mesure ciblée nécessaire**. Autres
  séries : 30 non concluantes, 11 dans le seuil. GS-06 non concluant. GS-05 (info) ×1,31 reproductible, réserve connue.
- **ARCH-G4** (run 47197039292) : `build-test-package` et `RealtimeSanitizer` **annulés au bout de 15 minutes** (machines
  macOS non attribuées, même motif que plus tôt) : pas de verdict de barrière macOS pour 32a7783 ; le run suivant le
  donnera. `d469940` (même code d'interface que 32a7783 moins O-1k) : ARCH-G4 réussi.

## O-2e : mise en page, coût, textes (mission « passer tout au vert », nuit du 3 au 4 déc.)

### Précisions de MX-LAY-01, écrites le 2026-12-03 à 23 h 27, avant toute mesure et tout code (le critère, enregistré à 17 h 46, ne change pas)

- Cas : fenêtres 1920 × 1200, 1440 × 900, 1180 × 760 et 960 × 640 (les tailles de RM-LAY), zooms 75, 100 et 150 %,
  Inspector fermé, page MATRIX du SOUND DESIGN (interrupteur allumé) ; deux matrices : 64 liaisons aux textes les plus
  longs (destinations aux noms les plus longs de chaque page, sources, via et quantités à trois chiffres) et 1 liaison.
- (a) aucun texte coupé : chaque cellule de chaque rangée (`cellFits`, à la police dessinée), les en-têtes de colonnes,
  le compteur « Links n / 64 » et « + Add link » ;
- (b) aucun chevauchement de commandes et aucune commande hors de sa plaque (règle `layoutOf` des bancs R2-M) ;
- (c) aucun défilement horizontal (décision R2-D du 29 nov.) ; toute rangée et le réseau atteignables par défilement
  vertical ;
- (d) le réseau garde une surface utile d'au moins 240 × 180 px (coordonnées logiques).
- Pour tenir sous 760 px de large, rangées sur deux lignes admises (déjà envisagé) ; aucune police sous le plancher du
  produit.

### Mesure avant code (entre 23 h 28 et 23 h 30)

MX-LAY-01 **FAIL** : 24 cas, **698 cellules coupées** ; en-têtes, compteur, « + Add link », chevauchements, plaques,
défilement horizontal, accès aux rangées et taille du réseau : 0 écart. Relevé par colonne : VIA coupée dans tous les
cas (43 rangées sur 64 ; colonne fixe de 116 px pour « Random Smooth · 100 % ») ; à 1180 × 760 en 150 % (tableau de
744 px) 18 destinations ; à 960 × 640 en 150 % (598 px) 64 sources, 64 destinations, 64 via.

### Réalisation (de 23 h 30 à 23 h 33)

- `ui/MatrixPage.cpp` : largeurs de colonnes calculées sur le contenu des rangées (source, destination et via au plus
  long texte présent, mode au plus long de ses deux mots) au lieu de largeurs fixes ; la quantité cède de 150 à 104 px ;
  si une ligne ne suffit toujours pas, **chaque rangée passe sur deux lignes** (marche, source, quantité, mode, courbe,
  « … » en haut ; destination et via en bas ; en-têtes sur deux lignes aussi). Même police partout.
- En pile, la hauteur de la page suit les rangées : la page demande la remise en page du parent quand elle change (même
  règle que PROCESS) ; auparavant, ajouter une liaison en pile n'agrandissait la page qu'à la remise en page suivante.
- Instrumentation de mesure : `headerFits`, `addLinkFits`.

### Mesure après code (23 h 33)

| Critère | Résultat (Linux) |
|---|---|
| **MX-LAY-01** | **PASS** : 24 cas, cellules coupées 0, en-têtes 0, compteur et « + Add link » 0, chevauchements 0, hors plaque 0, défilement horizontal 0, inatteignable 0, réseau sous 240 × 180 0 |
| MX-TAB-01, MX-EDIT-01, MX-SYNC-01, MX-NAV-01, MO-DUP-01, MO-DUP-02 | PASS (inchangés) |

Suite du wrapper : 298 critères, AUT-02 seul échec connu ; clang 0 erreur ; INV-01 PASS ; laboratoire construit.
Captures : [une ligne, 1440 × 900 à 100 %](o2/r2o-o2e-matrix-1440x900-100.png) ;
[deux lignes, 960 × 640 à 150 %](o2/r2o-o2e-matrix-960x640-150.png). Interrupteur toujours éteint dans le plugin.

### Précisions de MX-COST-01, écrites le 2026-12-03 à 23 h 35, avant tout banc (le critère, enregistré à 17 h 46, ne change pas)

Même règle que MO-COST-01 (O-1) et RG-COST-P :
- (a) aucun repeint au repos : page MATRIX affichée à 1440 × 900, 64 liaisons, blocs audio traités sans note,
  60 rafraîchissements de l'éditeur après 40 de mise en route : 0 zone invalidée dans la page (relevé du pair de test) ;
- (b) coût de dessin publié : médiane de 30 dessins de la page entière à 1440 × 900, échelles 1 et 2, 1 et 64 liaisons ;
- (c) réseau sous sa cible : médiane de 30 dessins de la vue du réseau (64 liaisons, échelle 2) ≤ 2 ms — **verdict sous
  macOS** (CI), information sous Linux ;
- (d) ENG-2, GS-05 et GS-06 pas pires qu'avant le lot : mesurés par GC-01 sur Mac **à la mise en service**
  (interrupteur éteint et page non créée d'ici là : rien de ce lot n'entre dans les rendus de GC-01).

Mesure (Linux, 23 h 36) : **MX-COST-01 (a) PASS** — 0 zone invalidée au repos ; (b) publié, page entière : 1 liaison
3,52 ms (×1) et 8,43 ms (×2), 64 liaisons 7,12 ms (×1) et 14,44 ms (×2) ; (c) réseau 64 liaisons à l'échelle 2 :
5,55 ms sous Linux (rendu logiciel, information) — **verdict à lire sur macOS** ; (d) à la mise en service.

### Mots du réseau de la page MATRIX — critère MX-NET-01, écrit le 2026-12-03 à 23 h 38, avant le code

Constat d'O-2a : le libellé de la liaison choisie (ou survolée) dans le réseau garde les mots d'ENGINEERING
(« control », « #3 ») et peut chevaucher un nom de destination.

**MX-NET-01** : page MATRIX, 64 liaisons, 1440 × 900 et 960 × 640, chaque liaison choisie à tour de rôle :
- (a) libellé = « source → destination · quantité · courbe » avec la quantité écrite comme dans le tableau
  (« −25 % ») ; aucun mot ni signe d'ENGINEERING (« control », « audio », « # » suivi de l'identifiant) ;
- (b) le libellé ne chevauche aucun nœud ni aucun en-tête de domaine du réseau, et reste dans la vue ;
- (c) ENGINEERING inchangé : le libellé de l'outil MODULATION d'ENGINEERING garde son texte d'origine (identifiant et
  rythme compris).
Choix de Claude (réversible, au résumé du matin) : la page MATRIX parle comme le tableau ; ENGINEERING garde ses mots
d'expert jusqu'à O-3.

Mesure avant code (libellés d'origine, 23 h 40) : MX-NET-01 **FAIL** — 128 cas : **86 liaisons choisies absentes du
réseau** (au-delà de 24 liaisons, regroupées en faisceaux ; choisir une rangée ne les dépliait pas) ; (a) 42 ;
(b) 42 ; (c) 0. Défaut de banc déclaré : la première version de la valeur attendue oubliait le suffixe des liaisons
inactives (rythme audio refusé par la destination) ; corrigé avant la mesure finale.

Réalisation (de 23 h 39 à 23 h 43) : `ViewState::plainWords` (page MATRIX seule) — libellé « source → destination ·
quantité · courbe » écrit comme le tableau (« off » ou « inactive » si la liaison ne joue pas) ; la liaison choisie est
dépliée hors de son faisceau ; le libellé se place le long du tracé hors des nœuds et des en-têtes, sinon dans un
bandeau de 26 px réservé en bas du réseau (`linkChipRect`, partagé avec le dessin). ENGINEERING : rien ne change.

Mesure après code (23 h 43) : **MX-NET-01 PASS** — 128 libellés, absents 0, mots ou format 0, chevauchements 0,
ENGINEERING changés 0. Suite du wrapper : 300 critères, AUT-02 seul échec connu ; clang 0 ; laboratoire construit.
Capture : [près du tracé, puis dans le bandeau](o2/r2o-o2e-libelle-reseau.png). Reste noté pour O-3 : le tiroir du
réseau écrit la quantité « −1.00 » (ENGINEERING) au lieu de « −100 % ».

### CI macOS de 46cf722 (O-2e, Q-1 à Q-3), lue le 2026-12-04 à 00 h 27

- Job principal : **barrière REFUS** sur un seul critère, **MX-COST-01** : (a) 0 zone invalidée au repos ; (b) publié
  (page entière 1 liaison 6,82 / 25,75 ms, 64 liaisons 11,07 / 34,13 ms, échelles 1 / 2) ; **(c) réseau 64 liaisons à
  l'échelle 2 : 9,27 ms pour une cible de 2 ms**. Tout le reste conforme : MX-LAY-01, MX-NET-01, SPEC-AX-01,
  PRE-DIRTY-01, MO-DUP-02, MM2-01 à 04, MX-TAB/EDIT/SYNC/NAV PASS sur Mac ; RealtimeSanitizer **PASS** (le correctif
  `<cstdlib>` du banc MM-2 est bon) ; échecs connus seulement par ailleurs.
- R2-B2 : même refus (MX-COST-01). Component Lab : planches 01, 05a et 05b différentes des références R1 (voir Q-3).

**Correction déclarée de la précision de MX-COST-01 (c), le 2026-12-04 à 00 h 37** : la cible de 2 ms du réseau est
celle de **NN-25**, pour laquelle le propriétaire a accepté le 2026-11-30 qu'elle ne soit pas tenue sur la machine
virtuelle de la CI et soit vérifiée à la recette physique (réserve nommée à la clôture de R2-F). Ma précision du
2026-12-03 à 23 h 35 demandait par erreur le verdict sur la CI. Le banc publie désormais la mesure de la CI sans
verdict (« NON TENU sur la VM de la CI ; verdict à la recette physique ») ; le seuil ne change pas. **MX-COST-01 (c)
reste ouvert** : à mesurer sur le Mac du propriétaire (lecture du temps de dessin du réseau dans DIAGNOSTICS) avant la
mise en service de la page MATRIX ; s'il dépasse 2 ms, une optimisation du dessin du réseau sera nécessaire.

### CI macOS de 7d81f7e, lue le 2026-12-04 à 01 h 02 (heure corrigée : d'abord écrite 01 h 03, en avance sur l'horloge)

Les trois chaînes sont **vertes** : job principal barrière **PASS** (MX-COST-01 PASS : 0 repeint au repos ; réseau
publié, non tenu sur la VM, verdict à la recette physique) ; R2-B2 **PASS** ; Component Lab **PASS** (15 / 15 planches
identiques aux références R1). Reste ouvert avant la mise en service de MATRIX : MX-COST-01 (c) sur le Mac du
propriétaire, textes à valider, décision de mise en service, essai.

## Mise en service de la page MATRIX (décision du propriétaire du 2026-12-04, 15 h 57)

Case cochée : **« Mettre MATRIX en service (Recommandé) »** — la page apparaît dans la version locale ; le coût du
réseau (MX-COST-01 (c), cible 2 ms, NN-25) est mesuré ensuite sur le Mac du propriétaire, avec correction si besoin
avant de valider. Débloque les lignes 28 et 53 du tableau de suivi.

- `ui/MainEditor.cpp` : `ctx_.matrixPage = true` (interrupteur du lot allumé dans le plugin, comme `modRings` en O-1h).
- Suite du wrapper, lot en service (16 h 10) : 4 critères à adapter, tous parce que le SOUND DESIGN a désormais cinq
  pages. **Adaptations déclarées** :
  - RM-TAB-01 : cinq pages attendues (au lieu de quatre) ; toujours une seule rangée d'onglets, aucun sous-onglet ;
  - SD-SOLO-NAV : chaque page, MATRIX comprise, atteinte au clic et au clavier (10 clics, 16 touches au lieu de 8 et 12) ;
  - WS-S01 : la rangée des pages est cherchée à cinq onglets ; la page MATRIX est relevée aussi (8 cas au lieu de 7) ;
  - COV-R1 : dénominateurs republiés dans `o2/O2-COVERAGE-DENOMINATORS.csv` (240 contextes au lieu de 228), chaque
    écart justifié composant par composant (`cov-r1-composants.csv` avant / après).
- Suite du wrapper après adaptations (16 h 18) : 307 critères, seul AUT-02 (connu) ; RM-TAB-01, SD-SOLO-NAV, WS-S01,
  COV-R1 PASS ; MX-COST-01 (a) et (b) PASS. Cœur non touché (interface seule). clang 0 nouvel avertissement ; INV-01
  PASS ; banc de comparaison (lab) compilé.
- Reste : CI macOS ; compilation et installation par le propriétaire ; **MX-COST-01 (c)** mesuré sur son Mac (temps de
  dessin du réseau, cible 2 ms) ; essai de la page et du cas du tableau de la ligne 53 (changer la source ou la
  destination d'une rangée sans créer de liaison en double).

### Essai et mesure dans Reason (version 3e19896, installée le 2026-12-04 à 17 h 09)

Essai fait par Claude sur délégation (mission « passer tout au vert ») de 17 h 13 à 17 h 20, dans Reason sur le Mac du
propriétaire, morceau de test non enregistré :

- **Page MATRIX** : cinquième onglet du SOUND DESIGN ; 21 liaisons ajoutées par « + Add link » (source, puis
  destination), compteur « Links 21 / 64 », réseau à droite avec les sources reliées en surbrillance et les
  destinations à droite.
- **Cas du tableau (ligne 53)** : source de la rangée LFO2 → WT Y changée en LFO1 alors que LFO1 → WT Y existe déjà,
  puis destination de la rangée LFO1 → WT Y changée en WT X alors que LFO1 → WT X existe déjà → dans les deux cas,
  aucune liaison en double (toujours 21), la rangée reste inchangée et la liaison existante est sélectionnée
  (comportement Q-2, MO-DUP-02).
- **MX-COST-01 (c), mesure physique** (ENGINEERING > TOOLS > DIAGNOSTICS, ligne « Network MOD », éditeur rouvert pour
  remettre les compteurs à zéro) : 21 liaisons, échelle x1.0 (écran du propriétaire), **moyenne 1,24 ms, dernier
  1,08 ms, maximum 2,06 ms** (premier affichage de la page), 25 images. Au repos, aucun redessin : 2 images seulement
  en 15 s DRONE allumé ; le réseau se redessine au survol, au choix d'une liaison et quand une liaison change
  (cohérent avec MX-COST-01 (a), 0 zone invalidée au repos).
- Banc de la compilation locale du même jour (Mac du propriétaire, hors écran) : 64 liaisons, échelle 2 : 3,52 ms.

**Décision du propriétaire (case cochée, réponse lue le 2026-12-04 à 17 h 22)** : **« Accepter tel quel
(Recommandé) »**, comme pour les autres réseaux (réserve NN-25). **Écart déclaré** à ma phrase du 2026-12-04 à
00 h 37 (« s'il dépasse 2 ms, une optimisation du dessin du réseau sera nécessaire ») : le maximum mesuré (2,06 ms, au
premier affichage) et le pire cas du banc (3,52 ms à 64 liaisons sur Retina) dépassent la cible ; le propriétaire a
choisi de ne pas optimiser, en connaissant ces deux chiffres (ils figuraient dans la question). Les autres options
proposées étaient : mesurer d'abord à 64 liaisons dans Reason, ou optimiser le dessin. MX-COST-01 (c) est clos par
cette décision ; lignes 28 et 53 du tableau de suivi : « Fait – validé ».

## O-3 — réseaux modifiables sur place (réalisation du 2026-12-04, derrière l'interrupteur)

Cahier : `CAHIER-DES-CHARGES.md` §9 (validé par le propriétaire, réponses lues à 17 h 58 ; critères MO3-* enregistrés
avant tout code). Tout le lot est derrière **`UiContext::netEdit`**, éteint dans le plugin jusqu'à la mise en service ;
les bancs l'allument. `source/` et `plugin/` ne sont pas touchés.

### Ce qui est fait

- **Relier en tirant** (`NeuralView` d'ENGINEERING, `NetworkView` de PERFORMANCE et d'ENGINES) : appuyer sur un rond,
  tirer (au-delà de 4 px), lâcher sur un rond permis → `netConnect` : route et profondeur de départ dans **une seule
  transaction** (`transact`, une annulation). Même opérateur : rétroaction. Paire déjà reliée : rien n'est créé, la liaison
  existante est choisie. ENGINEERING › CROSS : on peut aussi tirer d'une entrée de WT vers un opérateur (la paire n'existe
  que dans l'autre sens). PERFORMANCE : lâcher sur WT ouvre la liste des 7 entrées, cochées si déjà reliées.
- **Profondeur à la création** (décision du 2026-12-04) : valeur du paramètre de profondeur si elle n'est pas nulle,
  sinon **25 % de la plage positive** (FM et CROSS avant/phase : 2,00 rad sur 0..8 ; entrées X, Y, Z, LEVEL, CHAR, FREQ :
  +0,25 sur −1..+1). Précision déclarée : « 25 % de sa plage » est lu comme 25 % de l'écart entre 0 et le maximum, comme
  le 25 % du dépôt d'O-1 (profondeur 0,25 sur −1..+1).
- **Profondeur sur la flèche** : ENGINEERING, pastille « valeur ↕ » au milieu de chaque liaison présente
  (`net::placeValueChips` : au plus près du milieu, jamais sur un nœud, un en-tête ou une autre pastille ; une liaison
  sans place libre n'a pas de pastille, sa valeur reste dans la carte et dans le libellé). PERFORMANCE : l'étiquette
  survolée montre « nom · valeur ↕ ». Tirer : `ParamLink` (un geste hôte, une annulation), course de
  `tok::dragPixelsFull`, Maj ×0,1 ; double-clic : saisie.
- **Clic droit** sur une liaison : « Set depth… », « Remove » (PERFORMANCE : en plus « Open in ENGINEERING »). Suppr et
  Entrée restent.
- **Mots simplifiés** (les trois réseaux seulement) : liste complète dans `o3/O3-NOUVEAUX-TEXTES.csv`, **à valider**.
  Carte FOCUS étroite (petite fenêtre, grand zoom) : la valeur passe sous le nom pour qu'aucun texte ne soit coupé.

Fichiers : `ui/Components.h` (interrupteur), `ui/r2/R2Network.*` (pastilles, marque « ↺ »), `ui/NeuralViews.*`
(gestes, hôte, mots, `netConnect`), `ui/Monitors.*` (réseau de PERFORMANCE et d'ENGINES), `ui/PerformanceV2.cpp`,
`ui/SoundDesignV2.cpp` (contexte passé au réseau), bancs dans `tests/wrapper/R2OTests.cpp`.

Captures du produit réel (interrupteur allumé) : [FM, tirage en cours](o3/r2o3-produit-eng-fm.png),
[CROSS](o3/r2o3-produit-eng-cross.png), [PERFORMANCE, étiquette survolée](o3/r2o3-produit-performance-x2.png).

### Bancs (Linux, 2026-12-04)

MO3-DRAG-01, MO3-SELF-01, MO3-PORT-01, MO3-DEPTH-01, MO3-NEW-01, MO3-MENU-01, MO3-WORDS-01, MO3-LAY-01 et MO3-COST-01 :
**PASS** (55 emplacements dans ENGINEERING et 55 paires dans PERFORMANCE, classe donnée par le moteur, Undo rendant
l'état d'avant ; 4 rétroactions ; 35 lâchers sur WT ; course normale 0,2000 et fine 0,0200 pour 44 px ; 1149 textes
lus sans mot de développeur ; 12 cas de mise en page sans pastille sur un nœud ni texte coupé ; aucun repeint au repos,
tirage confiné au réseau). Coût publié (Linux) : FM 16 liaisons avec pastilles ×1 ≈ 2,5 ms ; PERFORMANCE ×1 ≈ 0,8 ms.

Défaut trouvé par la suite complète et corrigé : la cause de la transaction était un mot français (« liaison ») ; M1-APPLY
(aucun français affiché dans l'interface) l'a refusé ; elle est en anglais (« connection »).

### Reste

Validation des textes (`o3/O3-NOUVEAUX-TEXTES.csv`) ; mise en service (interrupteur allumé dans l'éditeur, adaptations
déclarées des bancs qui lisent les anciens mots) ; CI macOS ; compilation et installation par le propriétaire ; essai en
main dans Reason ; GC-01 (ENG-2, GS-05, GS-06).

### Mise en service (décision du propriétaire du 2026-12-04, réponses lues à 18 h 38)

Cases cochées : **« Oui, tout valider (Recommandé) »** pour les textes (`o3/O3-NOUVEAUX-TEXTES.csv`, statut « validé ») et
**« Oui, mettre en service (Recommandé) »**. `ui/MainEditor.cpp` : `ctx_.netEdit = true` après `ctx_.matrixPage`.

Suite du wrapper, lot en service (18 h 45) : 9 critères à adapter, tous parce que les réseaux parlent maintenant avec
les mots validés (aucun comportement ne change). **Adaptations déclarées** (mêmes vérifications, mots en service) :

- FA-KEYS, FB-KEYS, FA-GHOST, FB-GHOST : « classe annoncée = classe obtenue » ; un emplacement libre annonce
  maintenant directement son type (« direct » ou « loop ↺ ») au lieu de « ADD: I » ou « ADD: D (T2) ».
- FA-ID, FB-ID : plus d'identifiant de route ni de StableID dans la carte et la liste (décision : « plus de
  numéros ») ; on vérifie leur absence, puis que le type et l'état sont identiques dans la carte et la rangée, que le
  type est la classe du moteur, et que l'Inspector montre la bonne profondeur avec son StableID (inchangé).
- FA-COLS (en-têtes de la liste) : en-têtes montrés par la production (CONNECTION, DEPTH, TYPE, STATE) ; le banc lisait
  la forme fixe, sans lien avec l'écran.
- FB-STATES, FD-STATES-FM : mêmes six (cinq) états et mêmes styles du peintre ; jetons « free », « on · depth 0 », « on »,
  « loop ↺ », « fading » au lieu de « OFF · ADD: D », « ON · 0 », « ON », « D (T2) », « FADE ».
- B204-APPLY : trois textes validés retirés par la décision du 2026-12-04 — « + ROUTE », « − ROUTE », « OFF · ADD: D »
  (eng.matrix.add, .remove, .preview) — inscrits dans la liste fermée `o3/O3-RETIRED-OCCURRENCES.csv` (même règle que
  R2-J, R2-K et R2-M : chaque ligne doit être réellement absente de la production). Défaut trouvé par ce banc et corrigé :
  l'outil réseau et sa carte demandaient encore « + ROUTE » au référentiel à leur construction (puis le remplaçaient) ;
  avec l'interrupteur allumé, il n'est plus demandé. Les titres « NEURAL » et « TABLE » ne sont pas retirés : l'onglet
  MODULATION d'ENGINEERING (hors O-3, étape 7) les montre toujours (premier essai de liste corrigé, P1-APPLY l'a refusé).
- UI04-OPS (opérations présentes dans la production) : l'opération d'ajout de route se lit « CONNECT » au lieu de
  « + ROUTE ».

### Compilation, installation et essai dans Reason (version 3188552, 2026-12-04)

- **Compilation locale du propriétaire** (3188552) : barrière PASS ; cœur 203 critères (8 échecs connus) ; wrapper 316
  (AUT-02 seul, connu) ; pluginval PASS ; MO3-* PASS sur macOS. **Installation vérifiée à 19 h 22**
  (0.5.0-b263381914).
- **CI de 3188552e** : R2-B1 et R2-B2 réussis ; ARCH-G4 : compilation, tests et paquet réussis ; le job
  RealtimeSanitizer avait été annulé sans machine (aucune étape lancée) ; relancé, réussi à 22 h 22 (0 violation,
  contrôle négatif détecté).
- **Essai par Claude sur délégation**, Reason 14, après l'installation, ENGINEERING :
  - FM NETWORK : tirer OP3 → OP1 crée la liaison à **2,00 rad** (25 % de la plage, profondeur à zéro), compteur
    « 2 connections · 14 free », carte TYPE direct, STATE on, ENGINE PLAYS 2.00 rad ; tirer la pastille vers le haut :
    **3,74 rad**, la carte et ENGINE PLAYS suivent ; UNDO : retour à 2,00 rad (un geste, une annulation), UNDO : liaison
    retirée (« 1 connection · 15 free ») ; REDO deux fois : liaison puis 3,74 rad rétablies.
  - CROSS NETWORK : OP3 → entrée FREQ : liaison à **2.00 x** (25 % de 0..8) ; à rebours, entrée Y → OP4 : liaison
    OP4 → WT Y à **0.25** ; pastille tirée : 0.25 → 0.54.
- **Deux défauts trouvés par l'essai, corrigés** (`ui/` seulement, version aa60f63 ; à compiler et installer avec la
  correction du message ci-dessous) :
  1. **Lâcher sur le point d'une entrée de WT ne reliait pas toujours** : ce point est posé sur le bord droit de la
     rangée et en dépasse de moitié ; un lâcher sur sa moitié droite tombait hors de la rangée (premier essai perdu dans
     Reason, deuxième réussi en visant le milieu de la rangée). Le point compte maintenant pour sa rangée (rayon de prise
     de 9 px, `net::kPortDotHit`), au lâcher comme au départ d'un tirage. MO3-DRAG-01 complété : 16 tirages sur la
     moitié du point hors du cadre (7 entrées et la sortie de WT, avec OP2, dans les deux sens) : **16 fautes avant la
     correction, 0 après**.
  2. **Le libellé de la liaison choisie touchait sa pastille de valeur** (« OP3 → OP1 · 3.74 rad » juste au-dessus de
     « 3.74 rad ↕ », 3,5 px de chevauchement). Il ne touche plus sa pastille (3 px d'écart au moins,
     `net::kLabelChipGap`) ni un nœud ou un en-tête ; il évite aussi les autres pastilles quand la place le permet.
     MO3-LAY-01 complété : libellé de chaque liaison choisie (FM et CROSS, 1440 × 900 et 960 × 640, zooms 75 / 100 /
     150 %, hors vue minuscule) : avant la correction, **112 sur sa pastille et 27 sur un nœud** ; après, **0 et 0**. Vue minuscule (960 × 640 à 150 %, réseau de 348 × 178 px) :
     un libellé de 120 à 200 px n'a nulle part où se poser à l'écart ; la place la moins chargée est prise (relevé sans
     échec : 31 libellés, 17 touchant encore leur pastille ou un nœud). Même scène avant et après :
     [avant](o3/r2o3-essai-fm-libelle-avant-x2.png), [après](o3/r2o3-essai-fm-libelle-apres-x2.png) (seule la place du
     libellé change). Les autres captures du produit sont identiques octet pour octet.
- Suite complète du wrapper après les trois corrections (Linux) : **317 critères** (MO3-MSG-01 en plus), AUT-02 seul
  (connu, inchangé), **barrière PASS** ; verdicts identiques à ceux d'avant la correction du message, sauf MO3-MSG-01 ;
  contrôle clang sans avertissement nouveau ; INV-01 PASS ; libellés identiques ; laboratoire compilé.
- **Message « State loaded » après une modification** : après chaque transaction (relier, retirer…), Annuler ou
  Rétablir, la barre d'état affichait « State loaded », comme si un preset avait été rechargé : `transact` et
  l'historique appliquent l'état complet (`applyState`), qui pose ce message (avant O-3, « + ROUTE » passait par
  `applyTopology` et affichait « Transaction applied »). **Décision du propriétaire** (réponse lue à 22 h 43 :
  « Corriger, même version (Recommandé) », verrou `plugin/` levé pour cette seule correction) :
  `SubdestrucktProcessor::quietStateLoaded()` efface « Etat charge » après une transaction, Annuler ou Rétablir ; la barre
  reste vide ; le chargement d'un preset ou d'un projet l'annonce toujours ; un avertissement de l'état (banque absente)
  est gardé tel quel. Critère **MO3-MSG-01** (barre lue après chaque pas : preset, relier en tirant, Annuler, Rétablir,
  projet relu) : avant la correction, **3 fautes** (« State loaded » après relier, Annuler, Rétablir) ; après, **0**.
- **Reste à essayer**, écran du Mac déverrouillé (vers 22 h 15 il était verrouillé ; les menus de JUCE ne s'ouvrent pas en
  arrière-plan) : clic droit sur une liaison (Set depth…, Remove) ; PERFORMANCE : lâcher sur WT et choisir une entrée
  dans la liste, valeur à l'étiquette survolée, étiquette tirée, clic droit et « Open in ENGINEERING ». Ces gestes sont
  couverts par MO3-PORT-01, MO3-DEPTH-01 et MO3-MENU-01 (PASS sur Linux et macOS), pas encore vus dans Reason.

### Essai complet dans Reason (version d920e98, 2026-12-04, 23 h 21 à 23 h 25)

- **Compilation locale du propriétaire** (d920e98) : barrière PASS ; cœur 203 (8 échecs connus) ; wrapper **317**
  (AUT-02 seul) ; pluginval PASS ; les 10 critères MO3-* PASS sur macOS (dont MO3-MSG-01, MO3-DRAG-01 et MO3-LAY-01
  complétés). **Installation vérifiée à 23 h 21** (0.5.0-b263382315). CI de d920e983 : ARCH-G4 et R2-B2 réussis.
- **Essai par Claude sur délégation** (Reason 14, nouveau morceau, SUBDESTRUCKT ajouté ; prise de l'écran acceptée par le
  propriétaire pour les menus de JUCE) :
  - PERFORMANCE : tirer OP3 sur WT ouvre la liste « Connect OP3 to WT › » (PHASE, FREQ, X, Y, Z, LVL, CHAR) ; X choisi :
    liaison OP3 → WT X à **0.25** ; au survol, l'étiquette montre « OP3 → WT X · 0.25 ↕ » ; tirée vers le haut :
    **0.60** ; clic droit : en-tête « OP3 → WT X · 0.60 », « Set depth… », « Remove », « Open in ENGINEERING » ;
    « Set depth… » : saisie, 0.4 tapé : **0.40** ; « Open in ENGINEERING » ouvre ENGINEERING › CROSS NETWORK.
  - ENGINEERING › CROSS : clic droit sur la liaison : en-tête, « Set depth… », « Remove » ; « Remove » : liaison retirée
    (« 2 connections · 37 free ») ; UNDO : rétablie (« 3 connections · 36 free », 0.40) ; libellé de la liaison choisie
    au-dessus de sa pastille, **écart visible** ; tirage OP4 lâché sur la moitié droite du point de l'entrée Z (hors du
    cadre de la rangée) : **liaison créée** (OP4 → WT Z, 0.25).
  - Barre d'état : **vide** après relier, retirer par la liste, Annuler (plus de « State loaded ») ; le retrait par le
    menu passe par `applyTopology` et affiche « Transaction applied » (message de toujours de cette opération).
- **Observations** (sans défaut fonctionnel) : dans le petit réseau de PERFORMANCE, l'étiquette survolée s'élargit
  (« nom · valeur ↕ ») et couvre le rond voisin le temps du survol (exemple : « OP1 → WT · 0.50 rad ↕ » sur OP2) ; la place
  manque des deux côtés (WT à gauche, colonne des opérateurs à droite). « Open in ENGINEERING » ouvre le bon onglet sans
  choisir la liaison (le cahier ne demande que l'ouverture).
- **Décision du propriétaire** (réponse lue à 23 h 28) sur l'étiquette survolée de PERFORMANCE : **« Laisser tel quel
  (Recommandé) »** (le rond n'est couvert que pendant le survol, comme par une bulle d'aide ; texte validé inchangé).
  Lot O-3 : essais faits, lignes 22 et 29 du tracker « Fait – validé ».

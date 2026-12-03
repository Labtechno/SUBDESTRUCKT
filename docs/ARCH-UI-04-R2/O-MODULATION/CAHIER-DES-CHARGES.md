# R2-O — Modulation à la Serum : cahier des charges (projet, à valider par le propriétaire)

Rédigé le 2026-12-03 vers midi, étape 4 du plan d'action de la recette du 2026-12-01, pendant que le nouveau SOUND
DESIGN (R2-M) attend les décisions de mise en service. Rien n'est codé : ce document est à valider avant toute
maquette.

**Statut : validé par le propriétaire le 2026-12-03 à 13 h 20 (cases cochées, voir §7) ; critères MO-* enregistrés à
cette date, avant toute mesure.** `source/` et `plugin/` ne sont pas touchés par ce lot. Le moteur sait déjà tout faire :
64 liaisons au plus, dont 16 au rythme audio. Les transactions de la matrice (`modAdd`, `modUpdate`, `modRemove`)
passent par l'Undo. Le lot ne change que la façon de s'en servir.

## 1. Sources

- Recette du 2026-12-01 (`H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md`) :
  - **INC-18** : « Assigner une modulation est caché (Inspector, ENGINEERING) ». Demandé : glisser-déposer d'un LFO ou
    d'une enveloppe sur un bouton, anneau de profondeur coloré, clic droit, page MATRIX visible, limite de 64
    liaisons signalée.
  - **INC-20** : « La matrice existe mais ne se comprend pas ». Demandé : page MATRIX, tableau façon Serum et réseau
    côte à côte, synchronisés, sans noms internes.
  - **INC-19** : « Réseau d'ENGINEERING incompréhensible ». Demandé : tirer d'un opérateur à l'autre pour relier,
    profondeur sur la flèche, moins de jargon.
  - **INC-05** : « Le réseau de PERFORMANCE ne réagit pas ». Demandé : réseau modifiable sur place.
- Contraintes de vitesse mesurées sur le Mac Studio (M-01) : ENG-2, GS-05, GS-06 et le coût du redimensionnement en
  grand écran. Décision du 2026-12-02 (« Dans chaque étape ») : aucun sous-lot ne les aggrave.

## 2. Ce qui existe aujourd'hui

| Où | Ce qu'on peut faire | Problème |
|---|---|---|
| Inspector (fermé par défaut) | Choisir une source dans une liste, une profondeur, AJOUTER ; une ligne par liaison avec REMOVE | Caché, technique (« #12 lfo1 0.250 Linear control ») |
| Clic droit sur un bouton | « Inspect / modulate » ouvre l'Inspector | Un détour de plus |
| ENGINEERING, onglet MODULATION | Liste des liaisons et réseau NEURAL | Vocabulaire de développeur |
| Boutons NEXUS S et XL | Petits traits au bout de chaque profondeur (4 au plus, puis « +n ») | Rien sur les NEXUS Micro, donc rien dans le nouveau SOUND DESIGN |

## 3. Sous-lots proposés, dans l'ordre

| # | Contenu | Demandes | Maquette |
|---|---|---|---|
| **O-1** | Glisser-déposer, anneaux de profondeur, clic droit, limite de 64 | INC-18 (sauf la page) | Oui |
| O-2 | Page MATRIX : tableau et réseau côte à côte, synchronisés | INC-20, et « page MATRIX visible » d'INC-18 | Oui |
| O-3 | Réseaux modifiables sur place : relier deux opérateurs en tirant, profondeur sur la flèche (ENGINEERING et PERFORMANCE) | INC-19, INC-05 | Oui |

Chaque sous-lot suit la méthode du projet : critères écrits avant la mesure et jamais abaissés ; maquette validée ;
tests et barrière ; GC-01 ; essai en main dans Reason pour le clore.

## 4. O-1 en détail

### Ce que fait le musicien

1. **Prendre une source.** Chaque source visible a une petite poignée à côté de son nom :
   - page MODULATION : AMP, WT, FM, AUX1, AUX2, LFO1 à LFO4, Random S&H, Random Smooth, Chaos, Follower 1 à 3 ;
   - PERFORMANCE : Macro 1 à 4 ;
   - PROCESS : chaque module Y2 en service.
   Les sources MIDI (vélocité, molette, pression, etc.) n'ont pas de panneau : elles passent par le clic droit (et par
   la page MATRIX en O-2).
2. **La déposer sur un bouton.** Pendant le glisser, les boutons modulables s'allument. Un réglage qui ne peut pas
   être modulé (un choix, un interrupteur) montre « not modulatable ». Le dépôt crée une liaison (une transaction,
   donc un Undo).
3. **Voir et régler la profondeur.** Le bouton porte un anneau de la couleur de la source, de la valeur de base
   jusqu'à la valeur atteinte. Tirer sur l'anneau change la profondeur, sans toucher la valeur de base ni
   l'automation de l'hôte.
4. **Clic droit sur un bouton** : « Modulate by ▸ » (toutes les sources, en noms lisibles) et, pour chaque liaison du
   bouton, profondeur, inversion et suppression. Le même menu s'ouvre au clavier (Maj + F10).
5. **Limite de 64.** Un compteur « Links 12 / 64 » est visible sur la page MODULATION. À 64, le dépôt et le menu
   refusent avec un message qui nomme la limite.

Maquette (vrais boutons NEXUS Micro du produit, anneaux et poignée dessinés par-dessus) :

![Maquette des anneaux et du glisser-déposer](r2o-maquette-anneaux.png)

### Choix à faire (cases à cocher, recommandation en premier)

| Question | Options |
|---|---|
| Profondeur au dépôt | **25 % (comme l'Inspector) (Recommandé)** ; 0, puis on tire ; 50 % |
| Régler la profondeur | **Tirer sur l'anneau lui-même (Recommandé)** ; Alt + glisser sur le bouton ; menu seulement |
| Plusieurs sources sur un bouton | **Un anneau par source, trois au plus puis « +n » (Recommandé)** ; un seul anneau pour l'étendue totale |
| Boutons Micro (nouveau SOUND DESIGN) | **Anneau fin aussi sur les Micro (Recommandé)** ; marque seulement au survol |

### Critères (enregistrés à la validation de ce cahier, avant toute mesure)

- **MO-DND-01** : depuis chaque source à poignée, sur un bouton de chaque taille de NEXUS présente (S, XL, Micro) qui
  montre un paramètre modulable, dans chaque espace : une liaison exactement (bonne source, bon paramètre, profondeur
  choisie), une transaction Undo. Sur un réglage non modulable : aucune liaison, refus visible.
- **MO-RING-01** : tout bouton qui montre un paramètre modulé porte ses anneaux, Micro compris ; extrémité de chaque
  anneau à la profondeur × échelle de modulation du paramètre, à ±1 px ; aucun anneau sur un bouton non modulé.
- **MO-RING-02** : tirer un anneau donne une transaction par geste (l'Undo rend la profondeur), aucun geste hôte sur
  la valeur de base, valeur de base inchangée.
- **MO-MENU-01** : le menu propose toutes les sources en noms lisibles (aucun nom interne) ; ajouter, régler, inverser
  et supprimer donnent chacun une transaction ; menu ouvert aussi au clavier.
- **MO-LIM-01** : compteur exact ; à 64 liaisons, dépôt et menu refusés avec un message qui nomme la limite.
- **MO-COST-01** : aucun repeint au repos ; coût de dessin publié pour les pages avec anneaux ; ENG-2, GS-05 et GS-06
  pas pires qu'avant le lot (mêmes bancs, même machine).

## 5. O-2 et O-3 (détaillés à la fin d'O-1)

- **O-2, page MATRIX.** Choix à faire plus tard : place de la page (cinquième page du SOUND DESIGN, à côté de
  MODULATION, ou ENGINEERING) ; colonnes du tableau (source, profondeur, destination, courbe, via, rythme) ; le réseau à
  côté, synchronisé (choisir une ligne allume la liaison, et inversement).
- **O-3, réseaux modifiables.** Relier deux opérateurs en tirant, profondeur sur la flèche, dans ENGINEERING et dans le
  réseau de PERFORMANCE (INC-05) ; même vocabulaire que la page MATRIX.

## 6. Décisions à prendre par le propriétaire

1. Valider ce cahier des charges (ou le corriger), puis les quatre choix d'O-1 (tableau du §4).
2. Ordre : O-1 après la mise en service du nouveau SOUND DESIGN (recommandé, les anneaux Micro en dépendent), ou en
   parallèle.

## 7. Décisions du propriétaire (2026-12-03, cases cochées vers 13 h 20)

| Question | Réponse |
|---|---|
| Valider ce cahier des charges ? | **« Oui, valider (Recommandé) »** |
| Plusieurs sources sur un bouton | **« Un anneau par source (Recommandé) »** : trois au plus, puis « +n » |
| Profondeur au dépôt | **« 25 % (Recommandé) »** |
| Régler la profondeur | **« Tirer sur l'anneau (Recommandé) »** |
| Boutons Micro | **« Oui, anneau fin (Recommandé) »** |

Ordre : O-1 après la mise en service du nouveau SOUND DESIGN (faite le 2026-12-03), puis O-2 et O-3.

## 8. O-2, page MATRIX : détail (rédigé le 2026-12-03 à 17 h 17 ; validé par le propriétaire, réponses lues à 17 h 46)

Rien n'est codé dans le produit. Maquette de la disposition recommandée (2026-12-03, 17 h 30), faite avec les vrais
éléments du produit (barre, onglets, plaques, réseau NEURAL de la matrice avec la liaison choisie allumée, couleurs des
sources, courbes du moteur) ; le tableau est dessiné pour la maquette et les textes de destination sont écrits à la main.
Le réseau est celui d'ENGINEERING tel quel : ses mots (« control », « #3 ») seront revus avec ce lot et O-3.

![Maquette de la page MATRIX](o2/r2o-o2-maquette-matrix-1440x900.png)

### Ce qui existe

ENGINEERING › MODULATION montre déjà la matrice, en deux vues à basculer (NEURAL : le réseau ; TABLE : le tableau),
avec un vocabulaire de développeur (« SOURCE → DEST », « RATE Control / Audio », « (none) », « #12 active »,
« STATUS »). La recette du 2026-12-01 demande une page MATRIX visible, un tableau façon Serum et le réseau côte à côte,
synchronisés, sans noms internes (INC-18, INC-20).

### Ce que fait le musicien

1. **Ouvrir MATRIX** : toutes les liaisons, une ligne chacune, dans l'ordre de la matrice, avec le compteur
   « Links n / 64 ».
2. **Lire et régler une ligne**, comme dans Serum : marche / arrêt ; **source** (pastille de la couleur de sa famille,
   nom lisible, liste pour en changer) ; **quantité** (barre centrée sur zéro, « +25 % », à tirer avec le geste de
   l'anneau : le son suit, un seul Undo ; Maj fin ; double-clic pour taper) ; **destination** (page › module ›
   commande, liste rangée par page) ; **Unipolar / Bipolar** (icône à basculer) ; **courbe** (vignette ; clic :
   éditeur de courbe existant) ; **via** (source qui dose la quantité, avec sa part, « — » sinon). Le reste (lissage,
   rythme audio, verrou contre Randomize, suppression) sous « ⋯ ».
3. **Ajouter** : ligne « + Add link » en bas (source puis destination) ; à 64, refus avec le message de la limite.
4. **Retrouver un bouton** : cliquer la destination ouvre sa page et fait clignoter le bouton.
5. **Réseau à côté** : sources à gauche, destinations à droite ; choisir une ligne allume sa liaison ; cliquer une
   liaison ou une source dans le réseau choisit la ou les lignes ; tout changement fait ailleurs (anneau, dépôt, clic
   droit, Undo) apparaît aussitôt dans les deux.
6. **Mots** : aucun nom interne ; un état n'apparaît que si une liaison ne marche pas, en mots simples (par exemple
   « off », « source not running », « not modulatable », « audio-rate limit (16) »), textes à valider avant la mise en
   service.

### Choix à faire (cases à cocher, recommandation en premier)

| Question | Options |
|---|---|
| Place de la page | **Cinquième onglet du SOUND DESIGN, après MODULATION (Recommandé)** ; onglet d'ENGINEERING ; les deux |
| Disposition | **Tableau à gauche, réseau à droite (Recommandé)** ; tableau seul, réseau sur un bouton ; réseau en haut, tableau en dessous |
| Colonnes | **L'essentiel visible, le reste sous « ⋯ » (Recommandé)** ; tout visible, comme la vue TABLE d'aujourd'hui |
| Cliquer une destination | **Ouvre sa page et montre le bouton (Recommandé)** ; rien |

L'onglet MODULATION d'ENGINEERING reste en place jusqu'à l'étape 7 (ENGINEERING : moins de jargon), qui décidera de son
sort.

### Décisions du propriétaire (2026-12-03, cases cochées, réponses lues à 17 h 46)

| Question | Réponse |
|---|---|
| Place de la page MATRIX | **« 5e onglet du SOUND DESIGN (Recommandé) »** |
| Disposition | **« Tableau à gauche, réseau à droite (Recommandé) »** |
| Colonnes | **« L'essentiel, le reste sous « … » (Recommandé) »** |
| Clic sur une destination | **« Ouvre sa page, montre le bouton (Recommandé) »** |

### Critères (enregistrés le 2026-12-03 à 17 h 46, à la validation, avant tout code et toute mesure)

- **MX-TAB-01** : une ligne par liaison de la matrice du processeur, dans son ordre, à 0, 1, 32 et 64 liaisons ; source,
  quantité signée, destination, mode, courbe et via exacts ; aucun nom interne.
- **MX-EDIT-01** : chaque réglage d'une ligne (marche, source, quantité, destination, mode, courbe, via et sa part,
  lissage, rythme audio, verrou, suppression, ajout) = une transaction et son effet ; quantité tirée : le son suit, un
  Undo ; clavier complet (Tab, flèches, Entrée, Suppr).
- **MX-SYNC-01** : ligne choisie ⇄ liaison allumée dans le réseau (et elle seule) ; un changement fait ailleurs
  apparaît au rafraîchissement suivant dans le tableau et le réseau.
- **MX-LAY-01** : règles de mise en page du produit (aucun texte coupé, petites fenêtres, zooms 75 / 100 / 150 %).
- **MX-COST-01** : aucun repeint au repos ; coût de dessin publié ; réseau sous sa cible de 2 ms ; ENG-2, GS-05 et
  GS-06 pas pires qu'avant le lot.
- **MX-NAV-01** : un clic sur la destination d'une ligne ouvre la page de son bouton (espace et onglet) et le montre
  (bouton visible dans la fenêtre, signal de repérage) ; destination sans bouton visible dans le produit : rien ne
  bouge et la ligne le dit.

Comme pour O-1 : nouveaux textes listés pour validation avant la mise en service ; tout le lot derrière l'interrupteur
de l'éditeur, éteint dans le plugin jusqu'à la mise en service ; essai en main dans Reason pour le clore.

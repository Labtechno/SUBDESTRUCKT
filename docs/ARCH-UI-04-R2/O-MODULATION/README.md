# R2-O, O-1 — glisser-déposer, anneaux de profondeur, clic droit, limite de 64

Étape 4 du plan d'action de la recette du 2026-12-01. Cahier des charges validé par le propriétaire le 2026-12-03 à
13 h 20 ([CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md)) avec ses quatre choix : un anneau par source (trois au plus,
puis « +n »), profondeur de 25 % au dépôt, profondeur réglée en tirant l'anneau, anneau fin aussi sur les boutons
Micro. Critères MO-DND-01, MO-RING-01, MO-RING-02, MO-MENU-01, MO-LIM-01 et MO-COST-01 enregistrés à cette date.
Maquette validée : [r2o-maquette-anneaux.png](r2o-maquette-anneaux.png), variante A.

**Statut : plan écrit, réalisation en cours. Rien n'est en service.**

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

### Couleurs des familles de sources (proposition, visible sur les captures avant validation)

Enveloppes, LFO, aléatoires et chaos, macros, suiveurs, Y2, MIDI : une teinte par famille, prise dans la palette du
Design System ; la forme (anneau, point, « +n ») porte l'information, la couleur n'est jamais seule (règle R1).

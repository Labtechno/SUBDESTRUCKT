# Défauts trouvés le 2026-12-03 (essais dans Reason) et reste d'O-1k

Ouvert le 2026-12-03 à 22 h 57, dans la mission « passer tout au vert » donnée par le propriétaire à 22 h 07 (lignes
rouges du tableau de suivi). Chaque défaut : critère écrit avant la correction, jamais abaissé ; correction ; mesure.

## Q-1 : preset marqué « modifié » dès son chargement

Constat (Claude, Reason, 2026-12-03 vers 21 h 49) : après chargement d'un preset d'usine (Doom Fold Comb, Init), le nom
porte « * » et PRESETS / STATE affiche « (modified) » sans aucun réglage. Mécanisme vu dans le code : le chargement
remet l'indicateur à faux, mais tout changement de paramètre signalé ensuite le remet à vrai.

Critère **PRE-DIRTY-01** (écrit avant la correction) : pour chacun des presets d'usine, après chargement par le
processeur, éditeur ouvert, 20 blocs audio et 10 rafraîchissements de l'éditeur, le preset n'est **pas** marqué
modifié ; contrôle : un réglage de l'utilisateur ensuite (un bouton tourné) le marque modifié ; le marquage du morceau
pour l'hôte (INC-22, L-04) reste inchangé. La correction touche `plugin/` si la cause y est : déclaré ici, dans la
mission confiée par le propriétaire.

Premier passage (vers 23 h 00) : PRE-DIRTY-01 tel qu'écrit **passe** au banc (7 presets, 0 marqué) : le défaut ne se
reproduit pas sans hôte. Cause la plus probable, à confirmer dans Reason : un hôte VST3 renvoie au plugin la valeur de
chaque paramètre après le chargement ; chaque renvoi, même à l'identique, passait pour un réglage. **Clauses ajoutées
avant la correction (23 h 01)** : (b) l'hôte renvoie à l'identique la valeur de chaque paramètre après le chargement : le
preset n'est pas marqué modifié ; (c) l'hôte renvoie une valeur différente pour un paramètre : le preset est marqué
modifié. Correction retenue : le chargement et l'enregistrement d'un preset gardent les valeurs des paramètres ; un
changement de paramètre ne marque le preset modifié que si une valeur diffère de celles-là (les transactions de
l'utilisateur le marquent toujours).

Mesure (23 h 03) : PRE-DIRTY-01 **PASS** au banc (0 marqué sans réglage ; (b) 0 ; (c) 0 non marqué ; contrôle oui).
Reste à voir dans Reason (le banc imite le renvoi de l'hôte, il ne le prouve pas).

## Q-2 : doublon par changement de source ou de destination dans un tableau (reste d'O-1k)

Critère **MO-DUP-02** (écrit avant le code, 23 h 04) : changer la source ou la destination d'une liaison existante
vers un couple source → destination **déjà relié** ne crée pas de doublon — page MATRIX (menus des cellules Source et
Destination) et ENGINEERING › MODULATION › TABLE (liste de source, bouton de destination) : matrice identique, aucune
transaction (un Redo en attente reste possible) ; vers un couple libre, le changement est fait (contrôle, sur chaque
chemin).

Précision déclarée avant le code (23 h 05) : dans la TABLE d'ENGINEERING, le bouton de destination d'une rangée ne change
pas la destination (il ouvre l'Inspector sur elle) ; ce chemin est sans objet. Chemins mesurés : MATRIX Source, MATRIX
Destination, TABLE Source.

Correctif : page MATRIX (`cellMenuChosen`) — si la nouvelle source ou destination donne un couple déjà relié par une
autre liaison, rien n'est appliqué et la liaison existante est sélectionnée ; ENGINEERING › TABLE (`ModRow::push`) —
même garde, la liste Source revient à l'ancienne source sans notification.

Mesure (23 h 06) : MO-DUP-02 **PASS** au banc — 3 chemins vers un couple déjà relié : doublon ou transaction 0 ;
contrôles vers un couple libre refusés 0. Reste à voir dans Reason (essai délégué).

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

## Q-3 : moniteur SPECTRUM décalé selon la fréquence d'échantillonnage

Cause (lecture du code, 23 h 19) : l'axe des fréquences va de 20 Hz à fs/4 (limite de la capture décimée) ; l'échelle
change donc avec la fréquence de l'hôte (11,0 kHz à 44,1 kHz, 12,0 kHz à 48 kHz, 24,0 kHz à 96 kHz) et une même
fréquence est dessinée ailleurs, d'autant plus loin qu'elle est aiguë — ce qui a été vu le 3 déc. (aigus 3 à 4 px,
fondamental 1 px). Second écart, mineur : la fréquence d'un bin est comptée sur n − 1 au lieu de n (0,1 %).

Décision de Claude (propriétaire absent, réversible, signalée dans le résumé du matin) : axe **fixe 20 Hz – 20 kHz** à
toutes les fréquences ; au-delà de la limite mesurée (fs/4), aucune trace, zone grisée et limite indiquée. La capture
moteur n'est pas touchée (`source/` hors MM-2 à MM-5).

Critère **SPEC-AX-01** (écrit avant le code, 23 h 20) : `ScopeView` réel en mode SPECTRUM, 640 × 220 px, capture
alimentée par un sinus pur à 44,1 / 48 / 88,2 / 96 kHz :
- (a) pour 1 kHz, 5 kHz et 10 kHz, la colonne du sommet de la trace est à ±2 px de l'abscisse de cette fréquence sur
  l'axe fixe (repère : traits de graduation 1k et 10k relevés sur l'image ; 5 kHz : entre les deux, au prorata
  logarithmique) ;
- (b) pour chacune de ces fréquences, les colonnes du sommet aux 4 fréquences d'hôte sont à ±2 px les unes des autres ;
- (c) la grille (traits 100, 1k, 10k et bords) est aux mêmes colonnes aux 4 fréquences d'hôte ;
- (d) au-delà de fs/4, aucun pixel de trace (44,1 et 48 kHz, seules concernées sous 20 kHz).

Précision déclarée avant le code : sous 1 kHz, la résolution de l'analyse (bins de 10,8 à 23,4 Hz selon la fréquence)
dépasse 2 px sur l'échelle logarithmique ; ce n'est pas mesuré ici et n'est pas corrigé (affichage « INDICATIVE »).

Mesure avant correctif (entre 23 h 20 et 23 h 23) : SPEC-AX-01 **FAIL** — (a) 1,0 px ; (b) **63,0 px** (sommet du 1 kHz en 401,5 / 396,5 /
365,0 / 363,0 px aux 4 fréquences) ; (c) grille différente ; (d) 0. Le défaut vu dans Reason est reproduit.

Correctif (`ui/r2/R2Hud.cpp`, `r1Spectrum`) : axe fixe 20 Hz – 20 kHz, zone grisée au-delà de fs/4, fréquence du bin
k = fData · k / n ; graduation « 20k » au bord droit. `ui/Monitors.cpp` : la ligne SRC annonce la bande affichée,
plafonnée à 20 kHz (« 20 Hz – 20.0 kHz » à 88,2 et 96 kHz au lieu de 22,1 et 24,0).

Mesure après correctif (entre 23 h 23 et 23 h 25 ; heures corrigées, d'abord écrites en avance sur l'horloge) : SPEC-AX-01 **PASS** — (a) 1,5 px ; (b) 1,5 px (1 kHz : 370,5 / 370,0 / 369,5 / 371,0 px ;
10 kHz : 564,5 px aux 4) ; (c) grille identique ; (d) 0 pixel de trace au-delà de fs/4. Porte locale : mêmes écarts de
base Linux que précédemment, interface 297 critères, seul AUT-02 (connu). Clang 0 erreur, INV-01 PASS.
Capture : `q3-spectre-44k-96k.png` (1 kHz à 44,1 puis 96 kHz, bruit à 44,1 kHz avec zone grisée). Reste l'essai dans
Reason (délégué).

Effet de bord trouvé par la CI de 46cf722 (lu le 2026-12-04 à 00 h 27) : le peintre R1 du spectre est aussi celui des
planches du Component Lab, comparées pixel à pixel aux références R1 historiques ; les planches 01, 05a et 05b
différaient (12 / 15 identiques au lieu de 15 / 15). Correction (00 h 30) : l'axe fixe devient une option des données
d'afficheur (`fixedFreqAxis`), demandée par le seul moniteur du produit (`ScopeView`) ; tout autre appelant garde le
dessin R1 d'origine, vérifié identique au texte près. SPEC-AX-01 mesure le moniteur du produit : inchangé.

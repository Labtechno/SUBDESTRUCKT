# MM-3 — courbure par segment d'enveloppe, comme Serum

Demande de la recette (1er déc.), cahier des charges validé le 2 déc. (§3), ajout de paramètres accepté (« Oui,
ajouter (Recommandé) », 2 déc.), verrou de `source/` levé pour MM-2 à MM-5 (3 déc., 22 h 08). Travail de nuit
(« J'avance cette nuit ») : code et tests automatiques seulement, rien de publié.

## 1. Conception (écrite le 2026-12-03 à 23 h 49, avant tout code)

Choix de Claude, réversibles tant que rien n'est publié, présentés au propriétaire dans le résumé du matin :

- **15 nouveaux paramètres**, ajoutés **après les 703** (indices 703 à 717), version 5 : pour chacune des cinq
  enveloppes (AMP, ENV WT, ENV FM, ENV AUX1, ENV AUX2), courbure de l'attaque, de la décroissance et du relâchement.
  StableID `amp.attack.curve`, `amp.decay.curve`, `amp.release.curve`, `env.wt.attack.curve`, … ,
  `env.aux2.release.curve` ; noms « Amp Attack Curve », « ENV WT Decay Curve », etc. Plage −1 à +1 (affichée
  −100 % à +100 %), défaut 0, lissage 20 ms, automatisables, modulables (rythme de contrôle).
  **Non touchés par Randomize / Mutate** (pour que ces fonctions donnent, sur un preset, exactement le même résultat
  qu'avant MM-3) ; à revoir avec le propriétaire.
- **Courbure 0 = l'enveloppe actuelle au bit près** (LIN ou EXP selon CURVE) : le code actuel est gardé tel quel pour
  un segment de courbure nulle.
- **Courbure non nulle** : le segment suit `niveau = départ + (arrivée − départ) × f(p)`, où `p` est l'avancement du
  segment (0 → 1, à la même vitesse que l'enveloppe actuelle : **la durée du segment ne change pas**), et
  `f(p) = base(w(p))` : `base` est la forme actuelle normalisée (droite en LIN ; exponentielle en EXP, mêmes constantes
  que le moteur), `w(p) = (e^{a·p} − 1) / (e^{a} − 1)` avec `a = ±8 × courbure` (signe choisi pour que **une courbure
  positive bombe toujours le segment vers le haut** et une courbure négative vers le bas, comme on tire le milieu du
  segment à la souris dans Serum). L'arrivée de la décroissance est le sustain lu à chaque échantillon (un sustain
  modulé déplace la fin du segment sans saut).
- Attaques de moins d'1 ms (fondu anti-clic de MM-2) : la courbure d'attaque n'y joue pas. Retrigger : le segment
  repart du niveau courant, comme aujourd'hui.
- Interface : un bouton par courbure dans le SOUND DESIGN (plaque de chaque enveloppe), et dans l'éditeur d'enveloppe
  de R2-M, tirer verticalement le milieu d'un segment règle sa courbure (même geste que Serum).

## 2. Critères (écrits le 2026-12-03 à 23 h 49, avant tout code ; ceux du cahier, précisés)

- **MM3-01** (cahier) : courbure 0 = son actuel à l'échantillon près. Mesure : copie figée de l'enveloppe d'avant MM-3
  dans le banc ; 10 000 configurations tirées (comme MM2-02) : sorties identiques au bit ; et suite du cœur : mêmes
  statuts que la base (rendus figés, ST-02, REG-ID aux seuls ajouts déclarés).
- **MM3-02** (cahier) : monotonie et continuité de chaque segment. Mesure : courbures −1, −0,5, −0,1, +0,1, +0,5, +1 ;
  LIN et EXP ; 44,1 / 48 / 96 kHz ; attaque, décroissance, relâchement, relances depuis un niveau non nul :
  (a) chaque segment monotone (montée sans descente, descente sans remontée) ; (b) aucun pas entre deux échantillons
  plus grand que 9 fois le pas d'une droite de même durée et même amplitude (pente maximale de `w` pour |a| = 8 :
  8,003), ni aux jonctions ; (c) durée du segment égale à celle de la courbure 0 à ±1 échantillon ; (d) au milieu du
  segment, niveau au-dessus de la droite pour une courbure positive, au-dessous pour une négative (en LIN).
- **MM3-03** (cahier) : modulable et automatisable. Mesure : les 15 paramètres sont automatisables (vus par l'hôte),
  modulables (destination de la matrice) ; une modulation (LFO → courbure) et une automation d'hôte changent la sortie
  de l'enveloppe ; à courbure modulée nulle, rien ne change.
- **MM3-04** (interface) : chaque courbure a un bouton visible (UI04-COV à 718 / 718) ; dans l'éditeur d'enveloppe,
  tirer le milieu d'un segment vers le haut augmente sa courbure, vers le bas la diminue, en une transaction Undo ;
  dessin de la courbe = sortie du moteur (même règle que l'éditeur de R2-M).
- **MM3-05** : écoute (déléguée ; le jugement d'oreille reste signalé comme tel).

Bancs dont la valeur attendue « 703 » change (ajout accepté le 2 déc.) : déclarés au journal ci-dessous, un par un.

## 3. Journal

- **Correction de MM3-02 (b), avant tout code (23 h 50)** : la borne « 9 fois le pas d'une droite » est fausse en EXP,
  où la forme actuelle (courbure 0) a déjà des pas jusqu'à environ 11,5 fois ceux d'une droite (début d'une
  décroissance exponentielle). Formulation retenue, qui garde le sens du critère : **aucun pas plus grand que 9 fois le
  plus grand pas du même segment à courbure 0** (même départ, même arrivée, mêmes temps) ; en LIN c'est la droite,
  donc la borne d'origine.
- **Moteur (de 23 h 52 à 00 h 05)** : `source/dsp/ModSources.h` (segment courbé à part, code d'avant gardé pour une
  courbure nulle), 15 paramètres en fin de `ParamTable.inc` (version 5), lecture par `Engine::applyEnvelopeParameters`.
- **Format d'état 5 (00 h 05)** : le codec refusait un paramètre plus récent que le format de l'état (sept allers-retours
  du cœur en échec : G-03a, ST-01, PRE-01, WTA-01, CAP-01, WT-ED-01, TA-18). Même mécanisme qu'au format 4 : un état de
  format ≤ 4 charge les courbures à 0 (même son) ; un état de format 5 est refusé par une version plus ancienne.
- **Valeurs attendues changées, déclarées (00 h 08)** : `tests/core/expected_param_ids.txt` et
  `tests/host/expected_vst3_param_ids.txt` (15 lignes ajoutées en fin, identifiants VST3 calculés par la formule du
  fichier, vérifiée sur deux entrées existantes) ; D2R-01 et ZC-01 (703 → 718) ; D2R-02 : le preset de format 3 fabriqué
  par le banc retire aussi les courbures (un vrai format 3 n'en a pas). Côté interface (pas encore fait) : UI04-INV et
  ID-UNIQ (703 → 718).
- **Défaut existant trouvé par MM3-03 (00 h 12)** : le moteur réglait les enveloppes avec les valeurs de **Base**, jamais
  avec les valeurs modulées. Une liaison vers un réglage d'enveloppe (par exemple LFO → Amp Attack) montrait son anneau
  mais **ne changeait pas le son**. Correction (00 h 15) : un réglage d'enveloppe modulé est relu au rythme de contrôle ;
  sans liaison vers une enveloppe, rien ne change au bit près. **Effet : un projet ou un preset qui module déjà un temps
  d'enveloppe sonnera autrement (la modulation agit enfin)** — décision du propriétaire demandée.
- **Mesure (00 h 12 à 00 h 19)** : MM3-01 **PASS** (10 000 configurations, 40 960 000 échantillons, 0 écart) ;
  MM3-02 **PASS** (180 cas, 0 écart sur les quatre clauses) ; MM3-03 **PASS** après la correction (FAIL avant : la
  modulation ne changeait pas la sortie). Suite du cœur : tous les statuts identiques à la base, plus MM3-01 à 03
  (195 critères).
- **Interface : arrêt sur décision (00 h 25)**. Suite du wrapper : UI04-COV, UI04-BIND et AX-01 en échec (15 courbures
  sans réglage visible) ; UI04-INV et ID-UNIQ (703). La page MODULATION du SOUND DESIGN (maquette validée) n'a pas la
  place pour 15 réglages de plus sans défiler à 1440 × 900 (RM-LAY-01) : où les mettre est une décision de disposition
  du propriétaire. Travail gardé sur une branche locale `mm3-moteur-local`, **non publiée** (la CI resterait rouge).
- **Décisions du propriétaire (lues le 2026-12-04 à 06 h 59)** : courbures **dans l'éditeur, comme Serum** ; correction
  de la modulation des réglages d'enveloppe **acceptée** (voir le cahier des charges).

### Précisions de MM3-04, écrites le 2026-12-04 à 07 h 00, avant le code de l'interface

Réalisation retenue (décision du propriétaire) : dans chaque éditeur d'enveloppe (`TimeEnvelopeEditor`), trois poignées
de courbure, une au milieu (en temps) de l'attaque, de la décroissance et du relâchement, posées sur le tracé ; tirer
vers le haut augmente la courbure, vers le bas la diminue (Maj : réglage fin) ; double-clic : courbure 0 ; une
transaction Undo par geste. Chaque poignée est une commande liée accessible (rôle « slider », titre = nom du registre,
valeur affichée « +25 % »). Rien d'autre ne change dans la page (gestes existants de l'éditeur compris).

- (a) **couverture** : UI04-COV, UI04-BIND et AX-01 à 718 / 718 (la nouvelle classe de poignée y est reconnue avec les
  mêmes exigences qu'un réglage continu : rôle, titre, valeur affichée, plage valide — adaptation déclarée des bancs) ;
  UI04-INV et ID-UNIQ à 718 (ajout accepté le 2 déc.) ;
- (b) **geste** : pour les 5 éditeurs × 3 poignées, depuis 0 : tirer de 20 px vers le haut donne une courbure > 0, vers
  le bas < 0 ; une seule transaction Undo par geste (Undo remet 0) ; double-clic remet 0 en une transaction ;
- (c) **poignée sur le tracé** : centre de la poignée à ±2 px du tracé dessiné à son abscisse, courbures −1, 0 et +1,
  LIN et EXP ;
- (d) **dessin = moteur** : niveaux dessinés (`traceLevels`) égaux à ceux de la classe `Envelope` du moteur avec les
  mêmes courbures (règle existante de l'éditeur), courbures ±0,5 et ±1 ;
- (e) **rien d'autre ne change** : bancs de disposition et de l'éditeur (RM-LAY-01/02, RM-ENV-*) inchangés.

### Interface (2026-12-04, de 07 h 01 à 07 h 23)

- `ui/ModEditors` : classe `CurveHandle` (commande liée accessible, losange de 16 px, tirer vers le haut ou le bas,
  Maj fin, double-clic = 0, une transaction Undo par geste) ; trois poignées par `TimeEnvelopeEditor`, posées sur le
  tracé au milieu (en temps) de chaque segment ; le tracé passe les courbures à la classe `Envelope` du moteur (dessin
  = moteur). Les gestes existants de l'éditeur restent (points de temps et de niveau ; segment tiré = LIN / EXP).
- **Défaut vu sur la première capture, corrigé avant la mesure finale** : avec une attaque courte (AMP, 5 ms), le
  losange se posait sur les points de temps et les aurait rendus insaisissables. Correction : un point de temps ou de
  niveau sous la souris garde la priorité (la poignée laisse passer le clic). Mesure ajoutée à MM3-04 (e) en même temps
  que la correction (aucune mesure d'avant).
- **Première mesure de MM3-04 en échec (c), 07 h 12** : 20 poignées sur 90 jusqu'à 15 px du tracé : sur un segment
  raide, la position arrondie au pixel après coup s'écartait du tracé. Correction : colonne de pixels choisie d'abord,
  niveau du tracé à cette colonne ensuite.
- Bancs adaptés (déclaré) : AX-01 reconnaît `CurveHandle` avec les exigences d'un réglage continu (rôle slider, titre =
  nom du registre, valeur affichée identique, plage valide) ; UI04-INV et ID-UNIQ à 718.

| Critère | Résultat (Linux, 07 h 22) |
|---|---|
| **MM3-04** | **PASS** : 5 éditeurs, 15 poignées ; (b) vers le haut > 0, vers le bas < 0, Undo remet 0, double-clic 0 en une transaction : 0 écart ; (c) 90 poignées, pire écart 0,50 px ; (d) dessin = moteur, 0 écart ; (e) 25 points saisissables, 0 couvert |
| UI04-COV, UI04-BIND, AX-01 | **PASS à 718 / 718** |
| UI04-INV, ID-UNIQ | PASS à 718 |
| RM-LAY-01, RM-LAY-02 | PASS (disposition inchangée) |
| MM3-01 à 03 | PASS ; suite du cœur : statuts de la base, plus MM3-01 à 03 (195 critères) |

Suite du wrapper : 301 critères, AUT-02 seul échec connu ; clang 0 erreur (seul avertissement : `tailEnergy_`,
antérieur) ; INV-01 PASS ; laboratoire construit. Capture : [courbures +0,6 / −0,6 / +0,4](mm3-courbures-modulation.png).
Reste : CI macOS, puis l'écoute (MM3-05) et l'essai en main dans Reason.

### CI macOS de `dfd10083` (lue le 2026-12-04)

Trois chaînes en succès :
- ARCH-G4 build, tests, paquets (run 47281428203) ;
- R2-B2 preuves macOS (run 47281428291) ;
- R2-B1 Component Lab (run 47281428199).

Version compilée sur le Mac du propriétaire (barrière PASS, pluginval PASS), installée et confirmée par le journal
d'installation (0.5.0-b263380817, `dfd10083`) et par DIAGNOSTICS dans Reason.

### Essai délégué dans Reason (2026-12-04, 08 h 52 à 09 h 03)

- Losange au milieu de chaque segment ; tirer vers le haut ou le bas courbe le segment ; double-clic = droit.
- Anciens presets droits (courbure 0).
- Morceau enregistré avec l'état 4, relu et mis à jour (« State v4 migrated and loaded »).
- **Défaut trouvé (Q-4)** : après un point déplacé à la souris, les losanges restaient à leur ancienne place, jusqu'à
  40 px du tracé. Corrigé : tout changement de la forme replace les poignées, et la fin d'un geste aussi. Le critère
  MM3-04 reçoit un point (f), vérifié en échec sans la correction (11 poignées sur 30 hors du tracé), PASS avec
  (pire écart 0,48 px). Détail : [Q-DEFAUTS-4-DEC](../../Q-DEFAUTS-4-DEC/README.md).
- Reste l'écoute (MM3-05), par le propriétaire.

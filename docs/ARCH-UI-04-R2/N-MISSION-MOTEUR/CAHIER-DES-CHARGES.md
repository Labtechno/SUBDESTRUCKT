# Mission moteur — cahier des charges (projet, à valider par le propriétaire)

Rédigé le 2026-12-02 vers 23 h 20, sur le choix coché par le propriétaire : « Cahier des charges d'abord (Recommandé) :
j'écris la mission moteur (R-30 en premier) ; vous validez avant tout code. Verrou maintenu d'ici là. »

**Statut : validé par le propriétaire le 2026-12-02 vers 23 h 12 (cases cochées, voir §5). Verrou levé pour MM-1 seul. MM-1 réalisé le 2026-12-03 (`mm1/README.md`) : MM1-01 à MM1-04 PASS, écoute MM1-05 à faire ; le verrou de `source/` est remis avec pour référence le commit de MM-1. Verrou levé ensuite pour la seule publication de la phase des LFO (§6), faite le 2026-12-03 (R2-M, étape M-7) ; il est remis, référence `27974a80`.**
Pour tout le reste, le verrou reste en place (`git diff 14392b2 -- source/` vide hors MM-1 et M-7, `plugin/` identique à
`04b5123`, registre des 703 StableID et plages figés).

## 1. Sources

- Recette du 2026-12-01, catégorie F (demandes qui touchent le moteur) et séance d'écoute (R-30 KO, R-04 F4 non
  concluant) : `H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md`.
- Réserve technique R2-02R (a) : `docs/V1-ARCH-G4.3-R1-REPORT.md` §8.
- Verrou : `docs/V1-DSP-FINAL-LOCK.md` ; dérogation précédente M-K5 (publication de signaux, son inchangé).

## 2. Règles communes à toute la mission

1. Le verrou n'est levé que **pour un sous-lot nommé**, sur une case cochée par le propriétaire ; il est remis à la
   fin du sous-lot avec une nouvelle référence `source/` consignée.
2. **Un ancien morceau sonne pareil** : tout projet ou preset enregistré avant la mission se recharge au même son,
   sauf pour le défaut corrigé par MM-1, qui change volontairement le son des captures restituées à une autre
   fréquence (décision à prendre, §4).
3. Tout nouveau réglage est un **nouveau paramètre ajouté à la fin du registre** (nouveaux StableID) ; aucun StableID
   existant ne change de sens ni de plage. Le passage de 703 à plus de 703 paramètres est en soi une décision du
   propriétaire (§4).
4. Critères écrits **avant** la mesure, jamais abaissés ; tests du cœur et du wrapper, RTSan, pluginval ; campagne
   GC-01 ; **séance d'écoute** du propriétaire dans Reason pour clore chaque sous-lot.

## 3. Sous-lots proposés, dans l'ordre

| # | Contenu | Pourquoi | Ce qui change | Critères (avant mesure) |
|---|---|---|---|---|
| **MM-1** | **R-30 : gel S2 (Spectral Freeze) restitué à une autre fréquence d'échantillonnage** | Défaut réel entendu le 2026-12-01 : pour une note à 110 Hz, le grave principal est à 117 Hz (référence 48 kHz), 129 Hz (44,1 et 88,2 kHz), 94 Hz (96 kHz) ; même niveau, même centroïde. Réserve R2-02R (a) : grille d'analyse trop grossière (43 à 47 Hz par case) pour les graves | Ré-échantillonnage du spectre figé lors de la restitution (position fréquentielle exacte des pics), et/ou analyse plus fine des graves ; aucune nouvelle commande | MM1-01 : grave principal à ±1 % de la note jouée aux quatre fréquences (44,1 / 48 / 88,2 / 96 kHz), scie et Metal ; MM1-02 : R2-02R (a) PASS sans abaisser le seuil ; MM1-03 : niveau à ±0,5 dB ; MM1-04 : coût CPU du gel ≤ +10 % ; MM1-05 : écoute A/B du propriétaire OK |
| MM-2 | Attaque à 0 ms (minimum actuel 1 ms) | Demande de la recette | Plage basse des attaques élargie… **mais la plage d'un StableID est figée** : soit un nouveau paramètre, soit une décision explicite de changer la plage (§4) | MM2-01 : attaque 0 ms sans clic audible (crête de discontinuité ≤ −60 dBFS sur sinus, départ à phase nulle et aléatoire) ; MM2-02 : anciens projets identiques à l'échantillon près |
| MM-3 | Courbure progressive par segment d'enveloppe (attaque, décroissance, relâchement), comme Serum | Demande de la recette ; aujourd'hui CURVE = LIN ou EXP pour toute l'enveloppe | 3 nouveaux paramètres par enveloppe (15 au total), réglés aussi à la souris dans l'éditeur d'enveloppe de R2-M | MM3-01 : courbure 0 = son actuel à l'échantillon près ; MM3-02 : monotonie et continuité de chaque segment ; MM3-03 : modulable et automatisable |
| MM-4 | LFO : délai, montée progressive, lissage, mode unipolaire, mode une fois | Demande de la recette | 5 nouveaux paramètres par LFO (20 au total) | MM4-01 : réglages à 0 / OFF = son actuel à l'échantillon près ; MM4-02 : une fois = un seul cycle puis valeur tenue ; MM4-03 : lissage sans dépassement |
| MM-5 | R-04 F4 (FREEZE du filtre modal) à réécouter | Non concluant le 2026-12-01 (entrée déjà figée par S2) | Rien a priori : séance d'écoute sur un son qui bouge ; correction seulement si un défaut est entendu | MM5-01 : différence audible FREEZE ON / OFF sur un son qui bouge, jugée par le propriétaire |

## 4. Décisions à prendre par le propriétaire avant tout code

1. Valider ce cahier des charges (ou le corriger).
2. Lever le verrou **pour MM-1 seul** d'abord (recommandé) ou pour plusieurs sous-lots.
3. MM-1 : un ancien morceau qui contient une capture S2 restituée à une autre fréquence **sonnera différemment** (le
   défaut disparaît). Accepter ce changement, ou garder l'ancien comportement pour les anciens morceaux.
4. MM-2 à MM-4 : accepter que le registre dépasse 703 paramètres (environ 35 à 40 nouveaux), ce qui change aussi le
   nombre de paramètres vus par Reason pour l'automation.
5. Ordre de la mission par rapport à l'interface (R2-M SOUND DESIGN, étape 4 modulation) : en parallèle ou après.

## 5. Décisions du propriétaire (2026-12-02, cases cochées entre 23 h 10 et 23 h 12)

| Question | Réponse |
|---|---|
| Verrou : lever pour quoi ? | **« MM-1 (R-30) seul (Recommandé) »** |
| R-30 corrigé : les anciens morceaux changent de son ? | **« Oui, corriger partout (Recommandé) »** |
| Plus de 703 paramètres pour MM-2 à MM-4 ? | **« Oui, ajouter (Recommandé) »** (ajoutés à la fin ; les sous-lots MM-2 à MM-4 attendent leur propre levée du verrou) |
| Cahier des charges | **« Oui, validé (Recommandé) »** |

## 6. Décisions du propriétaire du 2026-12-03 (cases cochées vers 13 h 20)

| Question | Réponse |
|---|---|
| Phase des LFO (aperçu du nouveau SOUND DESIGN, critère RM-LFO-01) : lever le verrou de `source/` pour la publier en lecture seule (son inchangé) ? | **« Oui, pour ça seul (Recommandé) »** : verrou levé pour cette publication seulement |
| R2-02R passe depuis MM-1 : le retirer de `tests/known_failures.txt` ? | **« Oui, retirer (Recommandé) »** |
| Rendre automatisables dans Reason les menus de type de filtre et de distorsion (9 réglages ; il faudrait figer la liste des types pour toujours) ? | **« Non, laisser comme ça »** : ces réglages restent non automatisables (décision DT-01 inchangée) |

Phase des LFO, réalisée le 2026-12-03 de 13 h 47 à 14 h 15 (`M-SOUND-DESIGN/README.md`, étape M-7) : trois fichiers de
`source/` (le LFO garde la phase de lecture de son dernier échantillon ; champ `lfoPhase[4]` de la télémétrie, écrit en
fin de bloc). Son inchangé : 12 rendus où les quatre LFO modulent le son, identiques bit à bit avant et après ; suite du
cœur : mêmes statuts pour les 188 critères. RM-LFO-01 PASS sous Linux et sous macOS (CI du commit `2ff43f83`, run
47115510760 : barrière PASS, RealtimeSanitizer 0 violation). Verrou remis : **nouvelle référence de `source/` :
`27974a80`**.

## MM-2 : décisions du propriétaire (2026-12-03, cases cochées à 22 h 00)

Question du propriétaire à 21 h 59 : « qu'en est-il du paramétrage 0 pour l'attack des enveloppes ? ». Réponses cochées :

1. Méthode : **« Élargir les 5 boutons (Recommandé) »** — les attaques existantes AMP, ENV WT, ENV FM, ENV AUX1, ENV AUX2 (`amp.attack`, `env.wt.attack`, `env.fm.attack`, `env.aux1.attack`, `env.aux2.attack`) descendent à 0 ms. Dérogation explicite du propriétaire à la règle 3 du §2 (« aucun StableID ne change de plage ») pour ces cinq réglages seulement, prise en sachant que les presets gardent leurs valeurs (état enregistré en valeurs réelles) et que seules d'anciennes automations d'hôte (valeurs normalisées) bougeraient ; le propriétaire n'a ni ancien morceau ni produit publié.
2. Anti-clic : **« Oui, sans clic (Recommandé) »** — à 0 ms, fondu d'entrée de moins d'1 ms, inaudible comme attaque, qui satisfait MM2-01.
3. Quand : **« Demain »** — le verrou de `source/` reste en place ce soir (référence `27974a80`) ; MM-2 commencera par l'écriture des critères avant tout code, puis la levée du verrou pour MM-2 seul.

## Levée du verrou pour MM-2 à MM-5 (2026-12-03, case cochée à 22 h 08)

« Une fois, MM-2 à MM-5 (Recommandé) » : le verrou de `source/` est levé pour les sous-lots MM-2 (attaque à 0 ms), MM-3
(courbure par segment), MM-4 (options des LFO) et MM-5 (réécoute du F4), enchaînés sans nouvelle question ; chacun garde
ses critères écrits avant le code et se clôt sur une écoute (déléguée à Claude le même soir pour les essais en main ; le
jugement d'oreille reste signalé comme tel). Référence de départ de `source/` : `27974a80`. MM-2 commence le soir même,
sur l'ordre « ce qui débloque vos essais » (la décision « Demain » de 22 h 00 est remplacée).

## Décisions du propriétaire du 2026-12-04 (cases cochées, réponses lues à 06 h 59)

Questions posées à 01 h 04 dans le résumé de la nuit :

| Question | Réponse |
|---|---|
| MM-3 : où régler les 15 courbures (la page MODULATION n'a pas la place pour 15 boutons sans défiler à 1440 × 900) ? | **« Dans l'éditeur, comme Serum (Recommandé) »** : une poignée au milieu de chaque segment de l'éditeur d'enveloppe ; tirer vers le haut ou le bas, double-clic pour revenir droit ; rien d'autre ne change |
| Défaut trouvé par MM3-03 : une liaison vers un réglage d'enveloppe montre son anneau mais ne change pas le son. Corriger ? | **« Oui, corriger (Recommandé) »** : la modulation agit enfin ; un projet qui en contient déjà sonnera autrement |
| MM-4 : ajouter aussi un mode unipolaire au LFO (il existe déjà par liaison) ? | **« Non, garder celui des liaisons (Recommandé) »** : 4 options par LFO (délai, montée progressive, lissage, une fois), soit 16 nouveaux paramètres au lieu de 20 |

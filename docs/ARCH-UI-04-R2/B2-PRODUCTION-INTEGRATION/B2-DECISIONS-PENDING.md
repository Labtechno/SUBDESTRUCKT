# ARCH-UI-04-R2-B2 — décisions soumises au propriétaire (STOP ciblés)

Chaque point bloque seulement l'étape indiquée. Les travaux indépendants continuent (mission R2-B2 §8).

## DB2-08 — Saut de valeur des PLASMA hors canal (EC-17) : **VALIDÉ, option A** (2026-11-28)

Constat : B2-01, PB-J1 à J3 et PB-01c ([PB/README.md](PB/README.md)). Les options et l'analyse soumises sont
conservées à l'annexe A.

**Contrat définitif**, appliqué aux PLASMA verticaux et horizontaux, en STANDARD comme en COMPACT :

| Zone | Interaction | Comportement attendu |
|---|---|---|
| Canal | Clic simple | Position absolue (DB2-02) |
| Canal | Glisser | Comportement historique 0.4.1 |
| Libellé | Clic simple | Sélection et focus seulement |
| Libellé | Glisser | Aucune modification du paramètre |
| Valeur | Clic simple | Aucune écriture du paramètre |
| Valeur | Double-clic | Saisie numérique, sans modification préalable |
| Hors canal | Clic | Aucune écriture involontaire |

Les autres contrats sont conservés : clavier, molette, menu contextuel, saisie numérique, automation, retour au défaut
(sous réserve d'EC-19), Undo et Redo. **Mise en œuvre** : B2-03 (2). La zone active est la zone de manipulation
utilisée par le rendu. Un geste commencé hors du canal ne devient jamais un geste de modification. Aucun glisser
relatif n'est ajouté. Les NEXUS ne sont pas modifiés. **Tests permanents** : PB-J1, J2, J3 et PB-01c deviennent des
assertions (OUT GAIN reste à 0 dB, BALANCE reste à 0,5, la saisie s'ouvre sans saut). Ils sont complétés par les
frontières de zone, les glissers commencés hors canal et dans le canal, le clic absolu aux extrémités, la prise en main,
le focus, et l'absence d'écriture, de geste et de transaction parasites, aux trois zooms.

## DB2-09 — Double-clic dans le canal d'un PLASMA (EC-19) : **VALIDÉ, option B** (2026-11-28)

La réinitialisation par double-clic dans le canal est supprimée, pour les PLASMA verticaux et horizontaux, en STANDARD
comme en COMPACT. Cette décision complète DB2-02 et DB2-08. Contrat définitif : `B2-00-ADDENDUM-B2-03.md` §2. L'analyse
soumise est conservée ci-dessous.

Ce point ne bloque ni la fondation R1 ni la correction d'EC-17. Aucun comportement ne change avant l'arbitrage.

### 1. Comportement actuel et preuves

PB-01b (`PB/windows/pb-events.csv`, séquences 723 à 735 ; macOS identique), OUT GAIN au départ à 0 dB, double-clic au
centre du canal :

| Événement JUCE | Effet hôte |
|---|---|
| `mouseDown` (1 clic) | begin, **écriture 0,545 (≈ −18,6 dB : position cliquée)** |
| `mouseUp` | end : **transaction 1** |
| `mouseDown` (2 clics) | begin (même position : aucune écriture) |
| `mouseUp` | end |
| `mouseDoubleClick` | begin, écriture 0,778 (−6 dB, défaut), end : **transaction 2** |

### 2. Conséquences sur le signal audio

Le paramètre prend la valeur de la position cliquée pendant tout l'intervalle du double-clic : de l'ordre de 100 à
400 ms selon l'utilisateur, avec un délai maximal de 400 ms dans JUCE. Le lissage du moteur (20 ms) ne masque pas un
palier de cette durée. Sur OUT GAIN, partant de 0 dB, le niveau tombe à −18,6 dB, puis remonte à −6 dB. Ce creux est
audible. Sur BALANCE, on entend un basculement temporaire.

### 3. Conséquences sur l'Undo

Il y a **deux transactions**, la position cliquée puis le défaut. Un seul Undo ramène à la valeur transitoire, pas à la
valeur d'origine.

### 4. Conséquences sur l'automation

Deux gestes hôte complets sont émis. En écriture d'automation, l'hôte enregistre le creux transitoire puis le retour au
défaut. La piste d'automation garde donc une marche non voulue.

### 5. Alternatives

| Option | Description | Faisabilité | Réactivité | Compatibilité DB2-02 / DB2-08 | Évaluation |
|---|---|---|---|---|---|
| (A) Comportement historique | Inchangé, documenté | — | Inchangée | Oui | Le creux audible, la double transaction et la marche d'automation demeurent |
| **(B) Pas de retour au défaut par double-clic dans le canal** | Dans le canal, un double-clic équivaut à deux clics au même point : position absolue stable, une transaction. Le retour au défaut reste possible par Alt+clic, Suppr et le menu contextuel, chemins existants testés par PB-01d. | Simple : retirer l'appel de réinitialisation sur le double-clic dans le canal du PLASMA | Inchangée, aucune temporisation | Oui : le clic reste absolu et le double-clic sur la valeur ouvre toujours la saisie | Supprime la double transaction. Il reste le saut volontaire du clic absolu, qui est le contrat DB2-02. Perte d'un raccourci de réinitialisation sur les PLASMA ; les NEXUS gardent le double-clic. |
| (C) Option B + double-clic sur le **libellé** = retour au défaut | Réinitialisation hors canal, donc sans valeur transitoire | Simple | Inchangée | Oui : le libellé n'écrit jamais au clic simple (DB2-08) | Nouveau geste, moins découvrable : à documenter dans l'infobulle |
| (D) Clic simple temporisé | Le clic absolu n'est appliqué qu'après le délai du double-clic, ou dès qu'un glisser commence | Possible | **Dégradée** : jusqu'à 400 ms de retard pour chaque clic | Contraire à l'esprit de DB2-02 (clic immédiat) | Écartée, comme la mission le pressentait |
| (E) Fusion des deux transactions Undo | Le défaut annule et remplace la transaction du premier clic | Possible côté interface | Inchangée | Oui | Ne corrige ni le creux audible ni la marche d'automation |
| (F) Retour au défaut annulant d'abord le premier clic | Restaure la valeur d'origine dans le même geste que le double-clic | Possible | Inchangée | Oui | Le creux a déjà été joué : ni le signal ni l'automation ne sont corrigés |

### 6. Recommandation

**(B)** : retirer le retour au défaut par double-clic dans le canal des PLASMA.

- C'est la seule option qui supprime à la fois la valeur transitoire non voulue, la double transaction et la marche
  d'automation, sans temporisation et sans geste nouveau.
- Le retour au défaut reste disponible par trois chemins existants (Alt+clic, Suppr, menu).
- L'infobulle du PLASMA serait mise à jour.
- **(C)** est une variante acceptable si le propriétaire tient à conserver un retour au défaut par double-clic sur les
  PLASMA.

## Annexe A — DB2-08 tel que soumis (pour la traçabilité)

Options soumises :

- **(A)**, retenue : limiter le clic absolu et le début de geste à la zone de manipulation ;
- **(B)** : conserver le comportement historique ;
- **(C)** : option A plus un glisser relatif sur le libellé ou la valeur.

Recommandation : (A). Analyse complète dans l'historique de ce fichier (commit `b1502c8`).

## DB2-10 — Indicateur MIDI Learn sur les NEXUS S (CE-B2-08, EC-21) : **VALIDÉ, option A** (2026-11-28)

Contrat définitif : [B2-00-ADDENDUM-B2-04.md](B2-00-ADDENDUM-B2-04.md) §2. Le texte soumis est conservé ci-dessous.

CE-B2-08 autorise la conservation de l'indicateur CC, sans masquer de valeur ni d'indicateur, et demande un arbitrage
ciblé si aucune implantation satisfaisante n'est possible sans modifier significativement le composant R1.

**Mesure** (`NX-CC-PLACE`, `VIS/b2-03/windows/nexus-cc/nx-cc-placements.csv`) : union des pixels dessinés par le peintre
R1 sur 1 056 états, pour l'indicateur « CC127 » au corps des marqueurs R1 (8,5 gras, 27 px) :

| Emplacement | XL | S |
|---|---|---|
| Coins de la zone du bouton | 143 à 237 px recouverts (arc, graduations, anneau de focus, Effective) | 268 à 440 px recouverts |
| Sérigraphie, à gauche ou à droite du libellé | **libre** | recouvre le libellé (28 à 110 px) |

En S, le cadran occupe toute la largeur utile : aucune place n'est libre sans recouvrement.

**Implantation provisoire, en place** :

- dans la sérigraphie, à gauche du libellé, quand la place est libre ;
- sinon, pas d'indicateur dessiné ;
- Micro masqué, comme en 0.4.1 ;
- infobulle « MIDI Learn : CC n » toujours présente ;
- liste MIDI Learn de l'espace ENGINEERING inchangée.

Couverture : XL 457 et **S 68** sur 501 paramètres continus. NX-CC prouve qu'aucun pixel déjà dessiné n'est recouvert.

| Option | Description | Effet |
|---|---|---|
| **(A) Implantation provisoire** | Sérigraphie quand la place est libre ; infobulle et page MIDI Learn sinon | Aucun recouvrement, aucune modification R1. Indicateur absent de la plupart des NEXUS S. |
| (B) Infobulle et page MIDI Learn seulement | Aucun indicateur sur le composant | Homogène, mais perte de la lecture directe en XL, où la place existe |
| (C) Indicateur sur la lueur du cadran | Coin haut gauche du bouton | Recouvre l'arc, les graduations ou l'anneau de focus selon l'état : contraire à CE-B2-08 |
| (D) Emplacement réservé dans la sérigraphie des S | Le libellé se décale ou se réduit quand un CC est appris | Modifie la mise en page R1 du libellé (sérigraphie gelée) |
| (E) Indicateur dans la fenêtre de valeur | Suffixe dans la fenêtre | Modifie l'affichage numérique R1 ; place insuffisante avec les formats actuels |

**Recommandation : (A)**. C'est la seule option sans recouvrement et sans modification du Design System gelé. Elle garde
la lecture directe partout où la place existe. L'information reste disponible ailleurs dans tous les cas : infobulle,
page MIDI Learn, menu contextuel.

## DB2-11 — Couverture R1 des actions NEURAL CELL : **VALIDÉ, option A** (2026-11-28)

Contrat définitif : [B2-00-ADDENDUM-B2-04.md](B2-00-ADDENDUM-B2-04.md) §3. Le texte soumis est conservé ci-dessous.

Le peintre R1 place le libellé d'une action sur une ligne, après l'**icône d'impulsion**, repère R1 du geste momentané
(défaut du laboratoire, LAB-A02). Mesure NC-G, 12 configurations : **1 000 actions sur 4 128** tiennent en R1 ; 2 456
tiendraient sans l'icône. Les autres gardent le rendu 0.4.1 (titane 0.4.1).

| Option | Effet |
|---|---|
| **(A) État actuel** | Icône toujours présente ; R1 seulement si le libellé tient ; couverture élargie par les libellés P1 courts de B2-04 |
| (B) Icône d'impulsion omise quand la place manque | Couverture ×2,5 ; mais une touche Action sans repère momentané perd la distinction avec une bascule (écart au design LAB-A02) |
| (C) Report à R2-C | Largeurs revues avec l'organisation spatiale |

**Recommandation : (A)**, réexaminée après B2-04. L'option B affaiblit une distinction de fonction (action ou bascule)
pour un gain esthétique.

## DB2-12 — Coût des montures HUD pleine page et seuil GS-01 : **VALIDÉ, option A avec quatre clauses** (2026-11-28), **basculé sur l'option B par la clause A-4** (run 17, même jour) ; vérification de la bascule : **critère non atteint**, dossier revenu au propriétaire (**DB2-14**, 2026-11-29)

Décision du propriétaire (« GO pour toutes les recommandations » de la contre-expertise) : réserve acceptée sur ENG-0,
ENG-3 et ENG-8, rendu à froid seulement ; borne GS-01-ABS ≤ 33 ms sur M3 (B2-07) ; sortie à R2-E ; bascule sur B
approuvée d'avance si la hausse mémoire est attribuée aux grandes montures. Texte normatif :
[B2-00-ADDENDUM-B2-04-APPLICATION.md](B2-00-ADDENDUM-B2-04-APPLICATION.md) §2. Le dossier soumis est conservé ci-dessous.

**Constat.** Depuis le jalon HUD (`1b77a3e`), GS-01 est en **dépassement reproductible** sur trois vues ENGINEERING,
aux trois zooms. Chaque exécution intégrée dépasse chaque exécution de référence (runs 12 et 13 ; campagne ciblée :
[GC01/README.md](GC01/README.md) §10 et §11).

| Vue | Rapport des médianes (run 13, 100 %) | Rendu complet sur VM : 0.4.1 → intégré |
|---|---|---|
| ENG-8 DIAGNOSTICS | ×8,1 | 6,4–7,0 → 53–55 ms |
| ENG-3 BANK LAB | ×2,9 | 10,2–10,6 → 29–30 ms |
| ENG-0 FM NETWORK | ×2,3 | 13,8–15,6 → 34–35 ms |

Cause identifiée : la monture HUD R1 (verre à dégradé radial, chanfrein, rails) peinte sur des panneaux pleine page.
Son coût croît avec la surface ; sans la monture, ENG-8 revient de 48 à 11 ms en local. Aucune optimisation au pixel
près ne suffit (§10 de GC01/README) :

- l'exclusion exacte des remplissages masqués gagne 14 % et dérange l'étape 1 sous Windows ;
- un cache d'image ne réduit pas le rendu à froid, cas visé par GS-01, et coûte 10 à 17 Mo par panneau.

**Enjeu.**

- Musicien : un à deux images perdues sur la VM au changement d'onglet ou de zoom, dans trois vues techniques
  d'ENGINEERING. Sous Windows, le rendu passe par Direct2D (GPU) et le coût est probablement imperceptible. Sur M3
  physique : à mesurer (B2-07).
- Produit : cohérence R1 de l'espace ENGINEERING.
- Développement : GS-01 est une exigence relative, indépendante de l'absolu (CE-B2-10) ; sans arbitrage, B2-03 ne peut
  pas clore et P1 attend.

| Option | Description | Effet sur GS-01 | Effet visuel et couverture | Réversibilité |
|---|---|---|---|---|
| **A. Réserve acceptée, affectée à R2-E** | Montures R1 conservées. Dépassement GS-01 accepté pour ENG-0, ENG-3 et ENG-8 seulement, jusqu'à R2-E (poste ENGINEERING), qui dimensionne ces panneaux selon les gabarits HUD. Mesure absolue sur M3 en B2-07. | Reste ÉCHEC (réserve acceptée, pas un PASS) | R1 intégral | Totale |
| **B. Repli 0.4.1 des montures pleine page jusqu'à R2-E** | Exception à DB2-05 pour ces trois panneaux : cadre 0.4.1 plat au-delà d'une surface plafond, contenu inchangé | PASS attendu (état du run 11 pour ces vues) | Trois panneaux techniques reviennent au style 0.4.1 ; couverture HUD réduite | Totale |
| C. Verre simplifié sur les grandes montures | Verre uni, sans cœur radial (et sans reflet si nécessaire) | Insuffisant seul : ENG-8 ×1,84 en local avec un verre uni | Simplification artistique du Design System gelé | Totale |

**Analyse.**

- A respecte le principe validé : le Design System R1 reste stable, les espaces s'y adaptent. Il ne coûte rien
  aujourd'hui et confie le problème au lot qui possède la disposition d'ENGINEERING. Limite : un seuil reste en échec
  accepté jusqu'à R2-E.
- B garde GS-01 vert immédiatement, au prix d'une régression visuelle temporaire, contraire à DB2-05, sur trois
  panneaux.
- C modifie le Design System gelé sans atteindre le seuil.

Le cache d'image est écarté (§10 de GC01/README).

**Recommandation : A.** Le dépassement est structurel (la surface des panneaux), pas un défaut de primitive. Il se
concentre sur trois vues techniques peu fréquentées. R2-E le traite à sa source. B reste une alternative si le
propriétaire préfère un GS-01 vert dès B2-03.

**Décision attendue.** Accepter la réserve GS-01 sur ENG-0, ENG-3 et ENG-8 jusqu'à R2-E (A), ou imposer le repli
0.4.1 de ces trois panneaux jusqu'à R2-E (B) ?

## DB2-13 — Noms Z complets : SPECTRAL MUTATION ne tient pas dans la liste R1 (arrêt ciblé Z-NAMES) : **VALIDÉ, option A** (2026-11-29)

Décision du propriétaire (« go » sur les quatre recommandations, 2026-11-29, 01 h 08) : les deux listes de type Z sont
élargies à 180 px ; l'arrêt ciblé est levé et les 18 options affichent leur nom validé. Critère Z-NAMES. Le dossier soumis
est conservé ci-dessous.

**Constat.** Mesure à l'application (addendum B2-04 §4.1, NAM-08) : le champ R1 d'une liste SYNAPTIC TRACK de 168 px
laisse 98 px au nom. SPECTRAL MUTATION mesure 104,3 px (Linux). Les sept autres noms complets et OFF tiennent ; le plus
large, HARMONIC FOCUS, mesure 90,8 px. Mesures : [B2-04/B2-04-P2P3-APPLICATION-REPORT.md](B2-04/B2-04-P2P3-APPLICATION-REPORT.md)
§4.

**Mesure prise.** Arrêt ciblé, comme le prévoit l'addendum : les 18 options des listes `wt.za.type` et `wt.zb.type`
gardent leur libellé de production (Off, Harmonic Fold…) et le gabarit R1 ; aucune abréviation, aucune réduction de corps.
Le reste de B2-04 continue.

**Enjeu.**

- Musicien : nom complet du domaine de la transformation, pour lire l'ordre fixe inter-domaines (motif 2 de §4.1).
- Produit : listes Z en R1, cohérence de casse avec les autres listes, déjà en capitales.
- Développement : B204-APPLY et Z-NAMES ne peuvent pas clore tant que l'arrêt n'est pas levé.

| Option | Description | Effet | Réversibilité |
|---|---|---|---|
| **A. Élargir les deux listes de type Z à 180 px** (onglet Z) | Ajustement local de disposition : champ R1 de 110 px, soit 5,7 px de marge pour SPECTRAL MUTATION sous Linux ; à vérifier sous macOS par la CI | Noms complets en gabarit R1 ; Z-NAMES mesurable | Totale |
| B. Rendu 0.4.1 des deux listes avec les noms complets | Le repli 0.4.1 affiche les noms sans troncature, au corps nominal | Noms complets, mais deux listes hors gabarit R1 (couverture SYNAPTIC en baisse) jusqu'à un gabarit plus large | Totale |
| C. Autre nom pour l'indice 3 | Par exemple SPECTRAL MUTATE | Contraire au motif « nom complet » de §4.1 ; nouvelle validation lexicale | Totale |

**Recommandation : A.** C'est le seul choix qui garde à la fois le nom complet et le gabarit R1. La largeur suffit avec
marge sous Linux ; la CI macOS confirme avant clôture. Une cellule de liste de 180 px reste dans la grille de l'onglet Z,
qui a de la place à 1 440 × 900.

**Décision attendue.** Élargir les deux listes de type Z à 180 px (A), les rendre en 0.4.1 avec les noms complets (B), ou
choisir un autre nom pour l'indice 3 (C) ?

## DB2-14 — Résidu GS-01 après la bascule sur B (ENG-8, ENG-0 intermittent) : **VALIDÉ, option A** (2026-11-29)

Décision du propriétaire (même « go ») : option B maintenue ; réserve GS-01 acceptée sur ENG-8 et ENG-0, rendu à froid
seulement, aux termes de DB2-12 A (borne GS-01-ABS ≤ 33 ms sur M3 en B2-07, sortie à R2-E). ENG-3 sort de la réserve.
GS-01 reste ÉCHEC : risque accepté, pas un PASS. Le dossier soumis est conservé ci-dessous.

**Constat.** Le critère de vérification de la bascule, enregistré avant mesure, n'est pas atteint
([GC01/README.md](GC01/README.md) §13.3) :

- La condition mémoire est remplie : GS-05 passe de ×1,24 à ×1,01–1,06 (95 à 98 MiB au lieu de 111).
- La condition GS-01 ne l'est pas. Le dépassement a beaucoup baissé, mais il reste reproductible sur ENG-8 à 100 %.

| Vue | Option A (runs 16 et 18) | Option B (runs 19, 21 et 22) |
|---|---|---|
| ENG-8 DIAGNOSTICS, 100 % | ×6,25 à ×7,34 (49 à 53 ms) | ×1,74 à ×1,88 dans quatre runs sur cinq (runs 19 à 24 ; 10,7 à 12,8 ms), reproductible aux runs 21 et 22 ; campagne du run 24 : ×1,83, garanti ×1,44 |
| ENG-3 BANK LAB | ×2,1 à ×3,2 | ×0,95 à ×1,39 : dans le seuil ou non concluant |
| ENG-0 FM NETWORK | ×1,4 à ×2,3 | ×1,01 à ×1,74 : reproductible à 150 % au run 22 seulement |

Cause du résidu ENG-8 (sondage local) : ce n'est pas la monture, c'est le HUD Diagnostic lui-même. En 0.4.1, ENG-8
affichait un texte simple. Le HUD (cadre, en-tête, lignes à témoins) coûte environ 3 ms de plus, sans primitive dominante.
L'option B attendait « PASS, état du run 11 » ; au run 11, ENG-8 était encore le texte 0.4.1.

**Enjeu.**

- Musicien : vue de diagnostic d'ENGINEERING, environ 12,6 ms de rendu à froid sur la VM, au changement d'onglet ou de
  zoom (6,7 ms en 0.4.1). Une image dure 16,7 ms à 60 Hz. Sur M3 physique : à mesurer (B2-07).
- Produit : le HUD Diagnostic est un livrable de B2-03.5 (HUD-DATA).
- Développement : GS-01, exigence relative, reste en ÉCHEC ; B2-04 ne peut pas clore sans arbitrage.

| Option | Description | Effet sur GS-01 | Effet visuel et couverture | Réversibilité |
|---|---|---|---|---|
| **A. Option B maintenue, réserve GS-01 sur ENG-8 et ENG-0** | Mêmes termes que DB2-12 A : rendu à froid seulement ; borne GS-01-ABS ≤ 33 ms sur M3 (B2-07) ; sortie à R2-E. ENG-3 sort de la réserve. | Reste ÉCHEC (réserve acceptée, pas un PASS) ; GS-05 au plus bas | Inchangé (cadres plats de DB2-12 B) | Totale |
| B. Texte 0.4.1 pour ENG-8 jusqu'à R2-E | Le HUD Diagnostic disparaît d'ENG-8 ; le texte d'accessibilité devient l'affichage | ENG-8 attendu dans le seuil (×1,15 au run 11) ; ENG-0 inchangé | Régression de B2-03.5 ; HUD-DATA à réviser | Totale |
| C. Allègement du HUD Diagnostic | Témoins sans dégradé, une seule police… | Incertain : pas de primitive dominante | Modifie le Design System gelé | Totale |
| D. Retour à DB2-12 A | Montures R1 pleine page | ×6 à ×7 sur ENG-8 ; GS-05 ×1,24 | R1 intégral | Totale |

**Analyse.**

- A garde le gain de B et traite le résidu comme DB2-12 A traitait le dépassement : un risque accepté, borné en absolu
  et confié à R2-E, qui dimensionne ces panneaux.
- B obtient probablement un GS-01 vert pour ENG-8 en retirant un livrable validé. ENG-0, intermittent, n'est pas réglé.
- C touche au Design System sans gain démontré.
- D est dominée sur les deux mesures.

**Recommandation : A.** Le résidu est faible en absolu (environ 6 ms de plus sur la VM), localisé dans une vue technique,
et la borne absolue de B2-07 le contrôle.

**Décision attendue.** Maintenir l'option B avec une réserve GS-01 sur ENG-8 et ENG-0 jusqu'à R2-E (A), rendre ENG-8 en
texte 0.4.1 (B), ou alléger le HUD Diagnostic (C) ?

## DB2-15 — Libellés des états de télémétrie et correction de la source de l'ordre Z (B2-06) : **VALIDÉ, option A** (2026-11-29)

Décision du propriétaire (« go », 2026-11-29, 07 h 25) : les textes proposés, le seuil de 1 s et la correction EC-33 sont
validés ; les captures du run 28 sont acceptées (CD-03, TEL-05). B2-06 est clos. Les textes restent définis dans le code
(`ui/TelemetryWatch.h`, ligne Output de `ui/PerformanceView.cpp`), hors table générée du référentiel. Le dossier soumis
est conservé ci-dessous.

**Constat.** B2-06 affiche des états qui n'existaient pas : une mesure indisponible et l'état de la sortie (TEL-05).
Leurs textes ne sont pas dans le référentiel validé. Ils sont appliqués comme propositions, sans être présentés comme
validés. Rapport : [B2-06/B2-06-REPORT.md](B2-06/B2-06-REPORT.md) §3 et §6.

| Élément | Texte proposé | Où |
|---|---|---|
| Mesure indisponible | `NO DATA` | Barre (`PEAK NO DATA`), PEAK, oscilloscope, spectre, Inspector, CPU (Diagnostics), ligne Output |
| Motif : aucun bloc depuis l'ouverture | `no audio block processed` | Oscilloscope, spectre, infobulle de la barre, Inspector, CPU |
| Motif : traitement arrêté depuis 1 s | `audio processing stopped` | idem |
| Ligne de sortie (Autonomy) | clé `Output`, valeurs `SIGNAL` et `SILENCE` | PERFORMANCE › AUTONOMOUS STATES |
| Seuil d'arrêt | 1 s sans bloc (30 lectures à 30 Hz) | Toutes les mesures |
| Source de l'ordre Z (EC-33) | `computed from parameters: engine composition order (Z-CONTRACT §3)` au lieu de `DSP engine 0.3.3 (locked)` (traduction M-1 validée, contenu faux) | SOUND DESIGN › WT › Z |

**Enjeu.**

- Musicien : savoir si l'écran montre le son du moment, un son passé ou rien ; ne pas confondre transport arrêté et
  silence.
- Produit : vocabulaire des états cohérent avec les états P1 (ACTIVE, SUSPENDED…), en capitales.
- Développement : les textes sont en un seul endroit (`ui/TelemetryWatch.h`, ligne Output de `PerformanceView.cpp`) ;
  un changement de mot est local.

| Option | Description | Effet | Réversibilité |
|---|---|---|---|
| **A. Valider les textes proposés et la correction EC-33** | Entrée au référentiel (états) | Aucun changement de rendu | Totale |
| B. Autres mots | Par exemple `NO SIGNAL DATA`, `IDLE`, `OUT` au lieu de `Output` | Mise à jour des textes et des tests TEL-* | Totale |
| C. Garder `DSP engine 0.3.3 (locked)` pour l'ordre Z | Retour au texte M-1 | INV-11 : la source affichée resterait inexacte (EC-33 rouvert) | Totale |

**Recommandation : A.** Les mots sont courts (aucune troncature mesurée), déjà en anglais comme le reste de l'interface,
et distinguent les trois cas sans ambiguïté. La correction de l'ordre Z rend la source exacte : la donnée est calculée par
l'interface à partir des paramètres (T-28, classe B), et le moteur est 0.4.1.

**Décision attendue.** Valider les textes et la correction de l'ordre Z (A), proposer d'autres mots (B), ou revenir au texte
M-1 pour l'ordre Z (C) ?

## DB2-16 — Mesure M3 physique et suite de B2-07 : **TRANCHÉ : mesure M3 abandonnée, B2-08 avec réserves** (2026-11-29)

Décision du propriétaire (2026-11-29, 08 h 57) : « Je n'aurai pas la possibilité de faire des tests sur un M3, donc
by-pass. » Machine disponible : Mac Studio M4 Max. Conséquences consignées :

- PERF-M3 : **NON EXÉCUTÉ, levé par décision du propriétaire** (aucun M3 accessible). Ce n'est pas un PASS : GS-01,
  GS-04, GS-06 et GS-07 restent aux statuts de la VM, et les limites absolues (GS-01-ABS, GS-02, GS-06) ne sont pas
  mesurées sur la machine minimale ;
- DB2-01 (« M3 de base : minimum officiel ») n'est plus vérifiable par mesure : ce minimum est un engagement non mesuré,
  à reprendre dans la validation finale (B2-08) ;
- le kit `tools/m3/` reste disponible : sur le Mac Studio, il donnerait une mesure physique complémentaire (relative
  fiable ; un dépassement absolu y serait un vrai problème, un passage ne prouverait rien pour un M3) ;
- RECETTE-PHYS : réserve de recette conservée (INT-18), réalisable sur le Mac Studio dans Reason 14 ;
- B2-07 est clos avec ces réserves ; B2-08 peut commencer.

Le dossier soumis est conservé ci-dessous.

**Constat.** La partie automatique de B2-07 est faite ([B2-07/B2-07-REPORT.md](B2-07/B2-07-REPORT.md)) : campagne finale
VM en cinq alternances sans dépassement reproductible (GS-01, GS-06), robustesse face au thread audio (ROB-CONC), kit M3
prêt et essayé. Sur VM, GS-01 reste en ÉCHEC v3 et GS-04, GS-06, GS-07 NON CONCLUANTS ; les limites absolues
(GS-01-ABS ≤ 33 ms, GS-02 ≤ 11,1 ms, GS-06 ≤ 16,7 ms) ne se mesurent que sur un M3 de base physique (DB2-01).

| Option | Description | Effet |
|---|---|---|
| **A. Mesure M3 et recette maintenant** | Le propriétaire lance `tools/m3/run_m3_gc01.sh` (environ une heure) et remplit [B2-07-RECETTE-PHYSIQUE.md](B2-07/B2-07-RECETTE-PHYSIQUE.md) | B2-07 se clôt sur des chiffres certifiants ; un dépassement éventuel est analysé avant B2-08 |
| B. Passer à B2-08 avec réserves | PERF-M3 et RECETTE-PHYS restent des réserves ouvertes, à lever avant toute distribution | B2-08 avance ; le risque de performance reste non mesuré sur la machine cible |
| C. Mesure sur un autre Mac | Le kit tourne sur n'importe quel Mac Apple Silicon ; résultat publié comme complémentaire (DB2-01) | Information utile, sans certification |

**Recommandation : A** si un M3 de base est accessible ; sinon **B**, complétée par C si un autre Mac Apple Silicon est
disponible.

**Décision attendue.** Mesure M3 maintenant (A), B2-08 avec réserves (B), ou mesure complémentaire sur un autre Mac (C) ?

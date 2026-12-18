# Refonte de l'interface — lot U1 : relecture du plan de Codex

Par Claude, chef de projet, le 18 décembre 2026 vers 8 h 45. Rapport de Codex relayé par le propriétaire à 8 h 41.

## Ce qui a été relu

- Le plan `docs/REFONTE-UI/U1-PLAN.md` et ses sept annexes (`U1-PLAN/INVENTAIRE.md`, `AFFICHAGES.md`, `COMPOSANTS.md`,
  `PERTINENCE.md`, `TEXTES.md`, `FICHIERS.md`, `CONTROLES.md`), lus sur le Mac du propriétaire, en lecture seule : commit
  local `63055a6c` de Codex. **Ce commit n'est pas sur la branche** : l'envoi de Codex attend l'accord du propriétaire.
- Lus en entier : le plan, AFFICHAGES, FICHIERS. Lus pour leurs bilans, écarts et questions : INVENTAIRE, CONTROLES.
  Parcourus : PERTINENCE, TEXTES, COMPOSANTS. Les textes d'aide seront relus page par page avant chaque envoi.

## Verdict

**Plan conforme à la consigne, aucun code.** Les douze points demandés sont traités, le bloc de rapport est présent.

| Contrôle | Résultat |
|---|---|
| Contenu du commit `63055a6c` | 8 documents sous `docs/REFONTE-UI/`, 1 323 lignes ; aucun fichier hors `docs/` |
| `source/` et `plugin/` face à `d1f7f359` | inchangés |
| `tests/known_failures.txt` | jamais une cible, écrit dans le plan |
| Critères et seuils | aucun abaissé ; adaptations déclarées, retraits seulement sur décision citée |
| `source/` prévu | 2 fichiers, champs de nom seulement (52 noms de paramètres, 4 noms de sources) : portée autorisée |
| `plugin/` prévu | 0 fichier |
| Contenus privés dans le plan | aucun trouvé (chemins personnels, adresses, identifiants) |
| Sommes du rapport | 679 + 199 = 878 ; 13 + 20 + 13 = 46 ; A : 109 à 153 h ; B : 102 à 143 h : exactes |
| Compte des planches PROCESS | 189 réglages sans place sur les 18 premières références, 54 accès dans SUITE : exact |

Le relevé du moteur a été recoupé sur deux points (lecture seule) : `source/engine/Telemetry.h` ne publie que la sortie
du plugin et, sur demande, les sorties WT et FM du réseau ; `ProcessingChain::process` traite ses deux canaux en place,
sans signal intermédiaire. Le constat de Codex sur les affichages vivants est donc fondé.

## Ce qui a changé depuis le plan

- Les deux planches PROCESS sont **validées** (18 décembre, vers 8 h 23, « Oui, valider ») : 20 images de référence,
  règle SUITE pour les trois chaînes, libellé « MORE · {type} » au lexique. Le bilan devient 868 éléments placés sur 878.
  Restent 10 : les 4 touches OPTIONS (absentes de la maquette validée du LFO), la note de resynthèse de Z, les 4 éléments
  de SIGNAL FLOW, la bascule avancée de MATRIX. La question Q2b est donc close.

## Le point principal : 13 affichages dessinés sans donnée exacte

Le moteur publie des positions et des valeurs, très peu de sons. Treize affichages des maquettes validées demandent un
son que l'interface ne reçoit pas (cas « c » de l'annexe AFFICHAGES) : position et doses après CROSS (W6, Z3), ondes des
étapes de Z et d'accord (Z5, T2), comparaisons CROSS (X2, X4), courbe après chaque module de PROCESS (P3), son dans
l'enveloppe (E4), calage du LFO sur la note (L4), tirages, papillon du chaos, son écouté par les suiveurs (R2, R4, R6),
effet d'une seule liaison de MATRIX (M4).

**Désaccord du chef de projet sur une recommandation.** Pour P3, Codex conseille de ne garder que le trajet et la sortie
finale. Or les courbes par module, à la couleur du module, sont une demande écrite du propriétaire (18 décembre, 0 h 46)
et figurent sur quatre images validées. Une troisième voie n'est pas chiffrée dans le plan : **un aperçu calculé par
l'interface**, sur des copies privées des classes publiques de filtre et de destruction, comme le plan le prévoit déjà
pour Z (Z4) et pour l'accord (T1). Ce n'est pas le son du moment ; c'est l'effet des réglages sur une onde de référence.
À faire évaluer par Codex, cas par cas, avant toute décision de détail : faisabilité sans toucher `source/`, coût, onde
d'entrée de chaque chaîne, ce que l'aperçu ne peut pas montrer (gels, tampons, transitoires).

## Tri des questions du plan

Le plan pose une quarantaine de questions. Toutes ne vont pas au propriétaire maintenant.

| Suite | Questions |
|---|---|
| Déjà tranché par le propriétaire | Q2b (SUITE validée). Q8b et Q9 : « Partout (Recommandé) » vaut pour tous les noms affichés, texte d'aide d'ENGINEERING compris, noms seuls |
| Au propriétaire, maintenant | envoi du plan sur la branche ; principe pour les 13 affichages (A1 à A12) ; rythme des envois (Q1) |
| Dessins à compléter par Claude, puis validation du propriétaire | SIGNAL FLOW et ses mesures (Q2) ; poignées de liaison Y2 (Q2c) ; ordre et note de Z (Q3) ; opérateurs superposés sur la scène FM (Q5b) ; compteur de liaisons du LFO (Q6c) ; réseau MATRIX dense et largeur des colonnes (Q11, C3) ; accès avancés et ajout de liaison de MATRIX (I1, I2) ; fenêtres réduites (Q12) ; légende de CAPTURE (Q7c) |
| Au propriétaire, page par page, avant l'envoi concerné | Q4, Q5, Q6, Q6b, Q7, Q7b, Q8, Q8c, Q10, Q10b, Q11b, I3, I4, C1, C2, C4, C5 |
| Technique, à instruire entre Codex et Claude, puis présenté simplement | Q9b (double contrôle des empreintes pour le renommage), Q9c (22 critères ajoutés aux 340) |

## Erreurs de dessin relevées par Codex, à corriger par Claude

- MATRIX : les sept colonnes de la liste font 618 px pour 616 ; le réseau ne loge pas plus de 20 destinations distinctes.
- PROCESS : les poignées de liaison des modules Y2 ne sont pas dessinées.
- MODULATION : le compteur de liaisons de la plaque LFO n'est pas dessiné.
- GLOBAL CHAIN : la légende de CAPTURE (« gèle D2 / S2 actifs ») ne décrit pas ce que fait le produit.

## Suite

1. Décisions du propriétaire sur les trois questions du moment.
2. Complément de consigne à Codex : évaluer l'aperçu calculé pour les cas « c », convertir les heures en calendrier.
3. Dessins complémentaires de Claude, validés un par un.
4. Aucun code avant l'accord du propriétaire sur le plan.

## Relecture de l'étude du moteur (18 décembre, vers 10 h 10)

Étude `docs/REFONTE-UI/U1-ETUDE-MOTEUR.md`, lue sur le Mac en lecture seule (commit local `1d062909` : l'étude et trois
lignes d'état en tête du plan, aucun code). Sommes recomptées : colonne moteur 93–149 h, aperçus 41–70 h, part déjà
comptée dans A 12–21 h ; solution recommandée 97 + 33 + 23 = 153 h à 132 + 54 + 38 = 224 h ; jours 153 ÷ 16 → 10 et
224 ÷ 8 = 28 ; ventilation par page conforme. La somme des lignes en jours dépasse le total parce que le total est
calculé sur les heures cumulées, comme l'étude l'indique. Avis du chef de projet : recommandation de Codex approuvée
(huit mesures du son joué, illustrations pour Z5, T2 et E4, démonstrations pour X2 et M4) ; elle respecte la demande du
propriétaire sur les courbes de PROCESS. Points à tenir pour le futur dossier du lot moteur 1 : liste fermée des fichiers
de `source/` (Engine, Telemetry, Chain, ModSources), coût résiduel écran fermé mesuré, son identique au bit près,
identité de commit sans adresse locale.

Dessins à compléter par Claude, ajoutés par les décisions de 10 h 28 : légendes « illustration » (Z5, T2, E4) et
« démonstration » (X2, M4).

## Dessins complémentaires

- SIGNAL FLOW (Q2 du plan) : **clos**. 4e onglet de PROCESS, FULL CHAIN, maquette `U1-PROCESS-ONGLET4-V1` validée le
  18 décembre vers 10 h 48 ; geste « open tab › » validé.
- MATRIX dense et largeur de la liste (Q11, C3 en partie) : **clos**. Planche `U1-MATRIX-V3-DENSE` validée vers 10 h 56 ;
  VIA à 88 px.
- MATRIX, accès avancés et ajout de liaison (I1, I2, C5) : **clos** vers 11 h 07. Bouton « + ADD LINK » du haut et vue
  CARTES retirés ; dernière ligne « + Add link » gardée, comme aujourd'hui ; carte RÉGLAGES de V1 inchangée.
- PROCESS, poignées Y2 (Q2c) et légende de CAPTURE (Q7c) : **clos** vers 11 h 16. Poignées retirées ; légende corrigée.
- MODULATION, compteur de liaisons de l'onglet LFO (Q6c) : **clos** vers 11 h 18, retiré.
- WAVETABLE, ordre et avertissement de Z (Q3) : **clos** vers 11 h 21 ; ligne dans la case SPECTRAL.
- FM, opérateurs au même endroit sur la scène (Q5b) : **clos** vers 11 h 29 ; les boules s'écartent (règle écrite dans les notes de FM).
- Légendes ILLUSTRATION et DÉMO : **closes** vers 11 h 33, planche `U1-LEGENDES-V1` validée.
- Fenêtres réduites (Q12) : **clos** vers 11 h 36 ; taille minimale du plugin portée à 1440 × 900.

**Les neuf compléments sont traités (18 décembre, 11 h 36).**

## Relecture du dossier du lot moteur 1 (18 décembre, vers 11 h 58)

Dossier `U1-MOTEUR1-DOSSIER.md` et questions `U1-PLAN/QUESTIONS.md`, commit `6d5b96cc` (documents seulement). Avis du chef
de projet : **conforme à la consigne**. Liste fermée de six fichiers de `source/`, zéro dans `plugin/` et `ui/` ; seize
critères écrits avant la mesure, dont son identique au bit près à `d1f7f359` dans tous les états de l'écran, état et 782
paramètres inchangés, zéro allocation ni verrou sur le fil audio, coût mesuré écran fermé, charge selon la méthode TENSOR
avec les limites inchangées ; bancs nouveaux isolés sous `tests/u1-moteur1/`, bancs historiques, `expected_results.txt`,
`known_failures.txt`, outils et workflow intacts ; P3 en premier ; arrêt sur tout écart ; § 13 du verrou en proposition
seulement. Les 19 questions restantes sont rédigées simplement, avec un exemple, et rangées par envoi. Point à suivre :
C3 (vue MATRIX à 22 lignes, réseau réduit à 62 px pour un minimum de 180 px), à dessiner avant l'envoi A7.

# ARCH-UI-04-R2-B2 — addendum normatif : consolidation B2-03 et préparation B2-04

Date : 2026-11-28. Complète [B2-00-ADDENDUM.md](B2-00-ADDENDUM.md) et [B2-00-ADDENDUM-B2-03.md](B2-00-ADDENDUM-B2-03.md),
qui restent normatifs, et remplace l'instruction intermédiaire de contre-expertise B2-03.

## 1. Décisions du propriétaire

| Élément | État |
|---|---|
| DB2-10 | **Option A validée** : implantation actuelle de l'indicateur MIDI Learn (§2) |
| DB2-11 | **Option A validée** : icône d'impulsion conservée (§3) |
| CE-B2-09 à CE-B2-12 | Validés (§4 à §7) |
| AR-15 | PASS |
| B1-R1 | GO FINAL |
| Design System R1 | GELÉ |
| B2-00 | GO |
| B2-01 | GO technique |
| B2-02 | GO technique avec réserves GC-01 |
| **B2-03** | Intégration des six familles réalisée ; **clôture technique sous conditions** (§8) |
| **B2-04** | **Préparation documentaire autorisée** ; application P1 après la barrière B2-03 (§9) |

Les onze arbitrages DB2-01 à DB2-11 et les douze amendements CE-B2-01 à CE-B2-12 sont validés.

## 2. DB2-10 — contrat MIDI Learn définitif

- Indicateur CC dans la sérigraphie quand la surface utile le permet, sans recouvrir aucune information existante.
- Aucun indicateur direct quand la place manque.
- Infobulle MIDI Learn renseignée dans tous les cas applicables ; menu contextuel et page MIDI Learn d'ENGINEERING
  préservés ; comportement Micro historique conservé.
- Inchangés : géométrie du cadran, arcs de modulation, graduations, valeurs BASE et EFF, anneaux de focus, fenêtre
  numérique, typographie normative R1. Aucun libellé n'est réduit pour faire apparaître l'indicateur.
- **NX-CC** est un test permanent.
- Après B2-04, nouvelle mesure de couverture pour XL, S et Micro, en distinguant :
  1. les paramètres compatibles ;
  2. les paramètres effectivement associés à un CC ;
  3. les occurrences où l'indicateur peut être affiché ;
  4. les occurrences accessibles seulement par les chemins secondaires.

DB2-10 valide le comportement de repli. Il ne garantit pas une couverture graphique complète.

## 3. DB2-11 — contrat NEURAL CELL définitif

- L'icône d'impulsion des actions momentanées est conservée : c'est le repère fonctionnel qui distingue une action d'une
  bascule persistante. Elle n'est jamais supprimée pour augmenter le taux de couverture R1.
- Rendu R1 quand le gabarit et le libellé tiennent ; sinon rendu 0.4.1, avec un blocage justifié. Aucune déformation,
  aucune réduction typographique non autorisée, aucun redessin.
- **NC-G** et **NC-STATES** sont des tests permanents.
- Après B2-04, nouvelle mesure : couverture des NeuralCell et des ActionCell ; actions bloquées par le libellé, par la
  hauteur, par la largeur ; autres contraintes fonctionnelles. Les blocages résiduels sont affectés aux lots de
  réorganisation spatiale concernés, sans anticiper leur correction.

## 4. CE-B2-09 — couverture réelle du Design System R1

La couverture est un indicateur distinct de la présence technique des familles. Elle est suivie selon six dimensions :

1. famille intégrée dans le code ;
2. composant éligible au rendu R1 ;
3. occurrence effectivement rendue en R1 ;
4. occurrence conservant le rendu 0.4.1 ;
5. motif du blocage ;
6. lot prévu pour sa résolution.

Référence initiale (B2-03) :

| Famille | Couverture initiale |
|---|---|
| NEXUS | Toutes les instances |
| PLASMA | Z du Core seulement |
| NEURAL CELL | 240 / 540 occurrences |
| ActionCell | 1 000 / 4 128 occurrences |
| SYNAPTIC TRACK | 936 / 1 008 occurrences |
| Onglets | 876 / 876 occurrences |
| Cybernetic HUD | Couverture partielle documentée |
| PANIC | Intégré |

Ces occurrences proviennent de plusieurs configurations de test (espaces, zooms, fenêtres) : ce ne sont pas des
commandes uniques.

Règles :

- Mesure exhaustive après B2-04, présentée avant / après par famille, espace, zoom et configuration.
- Aucun dénominateur n'est modifié sans justification publiée.
- EC-21 à EC-25 restent traçables jusqu'à leur résolution ou jusqu'à l'acceptation explicite de leur comportement de
  repli. Aucun écart non résolu n'est clos au seul motif que son traitement est transféré à un autre lot.

## 5. CE-B2-10 — indépendance des seuils GC-01

- Les seuils relatifs et absolus sont des exigences indépendantes. Un p95 inférieur à 16,7 ms ne neutralise pas un
  dépassement relatif de GS-06.
- Statuts autorisés : **PASS**, **ÉCHEC**, **NON CONCLUANT**, **NON EXÉCUTÉ**. Un dépassement observé sur VM n'est
  jamais reclassé en PASS au motif de la VM.
- GS-01 et GS-06 sont réexaminés sur l'état final B2-03. Si les dernières mesures restent insuffisantes, une
  **campagne comparative ciblée** est exécutée :
  1. alternance répétée de la référence et de la version intégrée ;
  2. publication des mesures individuelles et de leur dispersion ;
  3. comparaison au bruit A/A ;
  4. identification des scénarios responsables ;
  5. distinction entre régression reproductible et mesure non concluante.
- Aucune optimisation sans cause identifiée. Seuils inchangés.
- GS-04 et GS-07 restent ouverts. Les exigences physiques M3 restent applicables (DB2-01, CE-B2-06, CE-B2-07).

## 6. CE-B2-11 — preuves structurelles du Cybernetic HUD

Les données de démonstration du laboratoire ne sont pas équivalentes aux données réelles : une comparaison intégrale au
pixel ne peut pas être imposée sans normalisation. La conformité structurelle reste démontrable.

Pour chaque variante HUD réellement intégrée, comparer aux références R1 historiques (source indépendante) :
encadrement, verre optique, rails, marges, zones de données, typographie, couleurs fonctionnelles, titres, pastilles de
qualification, positions des sources, géométrie générale.

Méthodes acceptables : comparaison des zones graphiques indépendantes des données ; masquage documenté et limité aux
zones dynamiques ; mesures géométriques ; captures normalisées ; analyse des écarts légitimes. **Aucun masque n'exclut un
élément structurel au seul motif qu'il diffère.**

Aucune donnée fictive en production ; les données synthétiques restent limitées aux bancs de test isolés.

Quatre dimensions distinctes :

1. conformité du peintre partagé ;
2. conformité du composant de production ;
3. conformité en contexte réel ;
4. intégrité de la donnée affichée.

La conformité du peintre ne valide pas les trois autres.

## 7. CE-B2-12 — intégrité des preuves

- Un dossier par campagne : `run<N>-<SHA>/` pour la CI ; `local-<AAAAMMJJ>-<SHA>/` pour une campagne locale.
- Identification de chaque campagne : workflow ; numéro et identifiant du run ; SHA réellement testé ; plateforme ;
  version du banc ; configuration ; date d'exécution ; résultat ; références utilisées.
- Les preuves historiques ne sont jamais écrasées. Aucun résultat n'est attribué à un SHA différent de celui réellement
  testé.
- Un commit automatique de preuves peut être postérieur au SHA de production. Il faut alors démontrer que les
  changements intermédiaires sont exclusivement documentaires ou concernent les preuves
  (`git diff <SHA testé> <SHA publié> -- . ':!docs'` vide).
- Les journaux des campagnes invalidées sont conservés.
- Les workflows ne peuvent pas réécrire silencieusement les reproductions PB historiques, les captures R1, les mesures
  GC-01 de référence ou les résultats d'un autre run.

## 8. Critères de clôture B2-03 (GO technique)

| ID | Critère |
|---|---|
| CL-01 | CI de production finale verte |
| CL-02 | Preuves macOS applicables disponibles |
| CL-03 | Six familles techniquement intégrées |
| CL-04 | Corrections fonctionnelles autorisées démontrées (PB-01e, PB-01f, EC-17, EC-19, EC-01, EC-02, EC-03, PANIC-CON, PANIC-SAFE) |
| CL-05 | Preuves visuelles applicables complètes (trois étapes CE-B2-03 ; HUD selon CE-B2-11) |
| CL-06 | Blocages de couverture documentés |
| CL-07 | Critères INT applicables satisfaits |
| CL-08 | Aucun dépassement reproductible non arbitré |
| CL-09 | DSP FINAL LOCK intact |

Les réserves physiques déjà acceptées peuvent rester ouvertes, avec affectation explicite à B2-07 ou à la recette
physique. Un GO technique B2-03 ne constitue ni une validation artistique globale, ni une certification des performances
M3, ni une couverture R1 intégrale, ni une clôture des défauts PB-02, ni une autorisation de release. Si un critère
bloquant reste ouvert, le verdict provisoire est maintenu et seuls les travaux indépendants autorisés se poursuivent.

PB-02a et PB-02d restent des défauts fonctionnels majeurs affectés à R2-C et R2-D ; leur correction est obligatoire
avant la pré-BETA. AUT-02 conserve son statut historique ; `known_failures` n'est pas modifié.

## 9. B2-04 — nomenclature et typographie

**Objectif** : finaliser la nomenclature anglaise (DB2-03) et exploiter les libellés validés pour augmenter la couverture
naturelle du Design System R1. B2-04 n'est pas un chantier de réorganisation spatiale.

**Préparation** (autorisée immédiatement, en parallèle de la consolidation B2-03) : les 324 occurrences P1 validées ; les
1 890 autres occurrences du référentiel ; options de listes ; microcopie hors CSV ; libellés d'états ; formats
numériques ; unités ; infobulles ; messages contextuels ; titres et sources des HUD ; libellés d'accessibilité.
L'exhaustivité réelle du périmètre est vérifiée ; les chaînes hors P1 ne sont pas supposées indépendantes.

**Application P1** (après la barrière B2-03) : décisions LAB-A08 et contextes d'utilisation respectés ; StableID, valeurs
et indices d'options, automation, sauvegarde et restauration préservés ; générateur et mode `--check` exécutés ; tests
typographiques exécutés ; couverture R1 intermédiaire mesurée. La mesure intermédiaire ne remplace pas la mesure
exhaustive finale CE-B2-09.

**Revue groupée P2/P3** : pour chaque famille sémantique, terme actuel, terme anglais proposé, version courte, version
longue si nécessaire, contexte fonctionnel, nombre d'occurrences, ambiguïtés, contraintes de largeur, recommandation.
Sept catégories : traductions évidentes ; harmonisations terminologiques ; formats numériques ; abréviations ; termes
propres à l'architecture ; décisions fonctionnelles ; exceptions. Un nombre raisonnable de décisions groupées, avec
traçabilité exhaustive en annexe. **Aucune proposition P2/P3 n'est appliquée avant validation explicite.**

**Écarts** : EC-21, EC-23 et EC-24 sont réévalués après les libellés. Les blocages que le vocabulaire ne peut pas lever
sont identifiés : EC-22 (géométrie PLASMA), EC-25 (hauteur de la barre), ActionCell de hauteur insuffisante, autres
contraintes structurelles. Aucune information indispensable n'est raccourcie pour augmenter la couverture.

**Typographie** : OD-06, seuils de lisibilité, zooms, gabarits R1, règles de coupure, accessibilité. Les 37 largeurs P1
indéterminées sont réexaminées ; `Z · CROSS LVL` est traité selon EC-13. Une traduction correcte se distingue d'un
libellé exploitable dans sa géométrie de production. Aucune réduction arbitraire de la typographie.

**Blocages résiduels** (après B2-04) : registre avec identifiant (StableID ou composant), famille, espace,
configuration (zoom, dimensions, état), motif (largeur, hauteur, texte, interaction), rendu courant, lot cible, critère
de clôture vérifiable. L'affectation à R2-C, R2-D, R2-E ou R2-F suit leurs responsabilités architecturales : R2-C n'est
pas une destination automatique. Ces lots ne sont pas engagés. Principe : **le Design System R1 reste stable ; les espaces
de production s'y adaptent progressivement.**

## 10. Prochain arrêt

Validation groupée P2/P3 et microcopie. Arrêt anticipé seulement en cas de régression bloquante, de violation
d'invariant, de dépassement persistant des seuils nécessitant arbitrage, de contradiction normative ou de modification
fonctionnelle ou artistique non autorisée.

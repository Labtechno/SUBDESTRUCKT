# B2-04 — Rapport de clôture : application de la nomenclature R1

Date : 2026-11-29. Norme : [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md).

**État : application terminée. Clôture suspendue à quatre décisions du propriétaire (§5).** Aucune n'est présentée comme
acquise.

## 1. Étapes livrées

| Étape | Commit | Contenu | Critère |
|---|---|---|---|
| 1. P1 | `aac1d8a` | 317 occurrences P1 sur 324 ; 7 sans élément de production (EC-27) | P1-APPLY |
| DB2-12 → B | `9b635eb` | Cadre 0.4.1 plat sur les panneaux pleine page d'ENG-0, ENG-3 et ENG-8 (clause A-4) | Campagne GC-01 (run 19) |
| 2. P2/P3 | `38f1c76` | Validation groupée : 2 186 occurrences appliquées sur 2 214 ; 18 options Z en arrêt ciblé (DB2-13) ; 10 sans élément de production (EC-27) | B204-APPLY, LBL-TABLE |
| 2 bis. Formats D-5 | `c52b97b` | Formats de valeur de la nomenclature §6 (couche d'affichage, `formatValue` inchangé) | Tests de chaîne mis à jour |
| 3. M-1 | `098c4b9` | 211 lignes de microcopie ; complément d'inventaire de 79 littéraux, à confirmer | M1-APPLY |
| Correction de l'audit M-1 | commit précédent | Trois littéraux français manqués, traduits ; liste de mots élargie ; complément porté à 80 | M1-APPLY |
| Mesure CE-B2-09 | ce commit | Instrument COV-R1, NC-G hors PANIC, PLAS-Z sur le rendu observé ; dossier DB2-14 | COV-R1 |

## 2. Critères

| Critère | macOS (run 22, `098c4b9`) | Linux (code de ce commit) |
|---|---|---|
| P1-APPLY, B204-APPLY, LBL-TABLE | PASS | PASS |
| M1-APPLY | PASS (79 / 79 ; audit incomplet, corrigé ensuite) | PASS (80 / 80 ; 1 147 littéraux, 0 français affiché) |
| COV-R1 | Versé par la CI de ce commit | PASS (dénominateurs publiés, 0 occurrence sans motif) |
| UI04-CLIP, NC-G, TRK-G, PLAS-G, HUD-* | PASS | PASS |
| Barrière | PASS (103 critères, AUT-02 connu) | PASS (104 critères, AUT-02 connu) |

GC-01 sur la VM macOS, comparatif et non certifiant ([GC01/README.md](../GC01/README.md) §13.3) :

- GS-05 : PASS (×1,01 au run 22) ;
- GS-01 : ÉCHEC sur ENG-8 (DB2-14) ;
- GS-03 : PASS ;
- GS-02 et GS-06 : ÉCHEC au run 22 seulement. La mesure locale A/B ne montre aucun coût ajouté par B2-04 ; la campagne
  en cinq alternances de ce commit les réexamine (§13.3) ;
- GS-04 et GS-07 : NON CONCLUANTS (VM).

Verrous respectés : `git diff d2d08ac -- source/` vide, `plugin/` inchangé, `tests/known_failures.txt` inchangé.

## 3. Couverture R1 (CE-B2-09)

Rapport : [B2-04-CE-B2-09-COVERAGE-REPORT.md](B2-04-CE-B2-09-COVERAGE-REPORT.md).

- **Total** : 7 136 → **7 638** occurrences R1 sur 10 816 (Linux). Dénominateurs inchangés.
- **Levés** : EC-22 (PLASMA 36 / 36) et EC-24 (option N1).
- **Améliorés** : NEURAL CELL +24, ActionCell +418, SYNAPTIC +72, indicateur MIDI Learn S de 90 à 195 (macOS).
- **Pertes, sans troncature** : 280 occurrences. DEFAULT (184) et cinq boutons d'ENGINEERING (60) : nouvel écart EC-30 ;
  montures repliées par DB2-12 B (36).

## 4. Registre définitif des blocages résiduels

Voir le rapport de couverture, §7. Il compte 3 178 occurrences non R1 sous Linux, toutes avec un motif et un lot :

| Lot | Occurrences |
|---|---|
| R2-C (barre) | 2 208 |
| R2-E (ENGINEERING) | 750 |
| R2-E (Inspector) | 184 |
| R2-E (DB2-12 B) | 36 |

S'y ajoute, sous macOS seulement, le segment PH QUANT (24 occurrences, R2-D). Restent aussi ouverts :

- en nomenclature : EC-27 (R2-E) et EC-28 (DB2-13) ;
- en microcopie : EC-29 (textes du moteur).

## 5. Décisions attendues du propriétaire

| Décision | Objet | Recommandation |
|---|---|---|
| **DB2-13** | Noms Z complets : SPECTRAL MUTATION dépasse le champ R1 de 98 px | A : listes de type Z élargies à 180 px |
| **DB2-14** | Résidu GS-01 après la bascule sur B (ENG-8 ; ENG-0 intermittent) | A : option B maintenue, réserve GS-01 sur ENG-8 et ENG-0 jusqu'à R2-E, borne GS-01-ABS sur M3 |
| **Complément M-1** | 80 traductions appliquées hors liste M-1 validée ([B2-04-MICROCOPY-COMPLEMENT.csv](B2-04-MICROCOPY-COMPLEMENT.csv)) | Confirmer la liste, ou désigner les lignes à revoir (chacune est réversible séparément) |
| **EC-29** | Textes du moteur affichés en français (verrou DSP) | A : table de traduction dans l'interface, en B2-05 |

Après ces décisions, B2-04 peut clore. DB2-13 = A demande un ajustement de disposition puis la mesure Z-NAMES sous macOS.

Hors du périmètre de Claude (rappel) : sessions d'écoute R-29 et R-30 ; accès à un M3 physique pour B2-07.

## 6. Limites

- La couverture est mesurée sous Linux. Les comptes R1 macOS diffèrent de ±24 occurrences selon la famille (métriques de
  police) ; COV-R1 sous macOS est versé par la CI.
- Les seuils GC-01 sont comparatifs sur une VM. Le jugement absolu revient à B2-07, sur M3 physique.

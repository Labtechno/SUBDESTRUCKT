# B2-04 — Rapport de clôture : application de la nomenclature R1

Date : 2026-11-29. Norme : [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md).

**Verdict (2026-11-29) : B2-04 clos, GO technique avec réserves** (§7). Les quatre décisions ont été prises par le
propriétaire (§5). La mesure Z-NAMES sous macOS est vérifiée par la CI du commit d'application de DB2-13.

## 1. Étapes livrées

| Étape | Commit | Contenu | Critère |
|---|---|---|---|
| 1. P1 | `aac1d8a` | 317 occurrences P1 sur 324 ; 7 sans élément de production (EC-27) | P1-APPLY |
| DB2-12 → B | `9b635eb` | Cadre 0.4.1 plat sur les panneaux pleine page d'ENG-0, ENG-3 et ENG-8 (clause A-4) | Campagne GC-01 (run 19) |
| 2. P2/P3 | `38f1c76` | Validation groupée : 2 186 occurrences appliquées sur 2 214 ; 18 options Z en arrêt ciblé (DB2-13) ; 10 sans élément de production (EC-27) | B204-APPLY, LBL-TABLE |
| 2 bis. Formats D-5 | `c52b97b` | Formats de valeur de la nomenclature §6 (couche d'affichage, `formatValue` inchangé) | Tests de chaîne mis à jour |
| 3. M-1 | `098c4b9` | 211 lignes de microcopie ; complément d'inventaire de 79 littéraux, à confirmer | M1-APPLY |
| Correction de l'audit M-1 | `880df7b` | Trois littéraux français manqués, traduits ; liste de mots élargie ; complément porté à 80 | M1-APPLY |
| Mesure CE-B2-09 | `7fc7d6d` | Instrument COV-R1, NC-G hors PANIC, PLAS-Z sur le rendu observé ; dossier DB2-14 ; campagne GC-01 en cinq alternances (run 24) | COV-R1 |
| DB2-13 = A et clôture | commit de clôture | Listes de type Z à 180 px ; arrêt ciblé levé : 2 204 occurrences appliquées sur 2 214, 10 sans élément de production (EC-27) ; décisions consignées | Z-NAMES, B204-APPLY, LBL-TABLE |

## 2. Critères

| Critère | macOS (run 24, `7fc7d6d`) | Linux (même code) |
|---|---|---|
| P1-APPLY, B204-APPLY, LBL-TABLE | PASS | PASS |
| M1-APPLY | PASS (80 / 80 ; 1 147 littéraux, 0 français affiché) | PASS (idem) |
| COV-R1 | PASS : 7 638 / 10 816, dénominateurs identiques à Linux | PASS : 7 638 / 10 816 |
| UI04-CLIP, NC-G, TRK-G, PLAS-G, HUD-* | PASS | PASS |
| Barrière | PASS (104 critères, AUT-02 connu) | PASS (104 critères, AUT-02 connu) |
| VIS-01 (laboratoire, run 23, `880df7b`) | 84 cas : 59 identiques (27 au run 18), 10 écarts de texte de valeur (formats D-5), 12 structures identiques (HUD), 3 données non équivalentes, **0 différente** | — |

CI : production 80 à 82, preuves 22 à 24 et laboratoire 22 et 23, tous SUCCESS.

GC-01 sur la VM macOS, comparatif et non certifiant ([GC01/README.md](../GC01/README.md) §13.3 et §13.4 ; campagne en
cinq alternances du run 24) :

- GS-05 : PASS (×1,04).
- GS-01 : ÉCHEC selon l'outil v3, sur ENG-8 à 100 % (×1,83 ; garanti ×1,44 à l'appariement). Arbitrage : DB2-14.
- GS-02 : ÉCHEC v3 (×1,52), NON CONCLUANT à l'appariement. La limite est frôlée depuis B2-03 (×1,29 à ×1,61) et l'A/B
  local ne montre aucun coût ajouté par B2-04. Point de vigilance pour B2-07.
- GS-06 : NON CONCLUANT (×1,87 sur le redimensionnement 1080 × 700). Même vigilance.
- GS-03 : PASS. GS-04 et GS-07 : NON CONCLUANTS (VM).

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

- en nomenclature : EC-27 (R2-E) ; EC-28 est levé par DB2-13 = A ;
- en microcopie : EC-29 (textes du moteur).

## 5. Décisions du propriétaire (2026-11-29, « go » sur les quatre recommandations)

| Décision | Objet | Décision : recommandation retenue |
|---|---|---|
| **DB2-13** | Noms Z complets : SPECTRAL MUTATION dépasse le champ R1 de 98 px | A : listes de type Z élargies à 180 px |
| **DB2-14** | Résidu GS-01 après la bascule sur B (ENG-8 ; ENG-0 intermittent) | A : option B maintenue, réserve GS-01 sur ENG-8 et ENG-0 jusqu'à R2-E, borne GS-01-ABS sur M3 |
| **Complément M-1** | 80 traductions appliquées hors liste M-1 validée ([B2-04-MICROCOPY-COMPLEMENT.csv](B2-04-MICROCOPY-COMPLEMENT.csv)) | Confirmer la liste, ou désigner les lignes à revoir (chacune est réversible séparément) |
| **EC-29** | Textes du moteur affichés en français (verrou DSP) | A : table de traduction dans l'interface, en B2-05 |

Application : DB2-13 dans le commit de clôture (Linux local : Z-NAMES PASS, 18 options, 186 listes relevées en R1, aucune
troncature ; COV-R1 et UI04-CLIP inchangés) ; DB2-14, complément et EC-29 consignés (addendum §8).

Hors du périmètre de Claude (rappel) : sessions d'écoute R-29 et R-30 ; accès à un M3 physique pour B2-07.

## 6. Limites

- La couverture avant B2-04 n'est mesurée que sous Linux. Après, Linux et macOS donnent le même total ; la répartition
  diffère de ±24 occurrences selon la famille (métriques de police).
- Les seuils GC-01 sont comparatifs sur une VM. Le jugement absolu revient à B2-07, sur M3 physique.

## 7. Verdict

**B2-04 : GO technique avec réserves.**

Satisfait : les 2 214 occurrences de la nomenclature sont validées et appliquées, sauf 10 sans élément de production
(liste fermée, EC-27) ; microcopie M-1 et complément confirmé ; formats D-5 ; mesure CE-B2-09 avec registre définitif ; aucun
critère de la barrière en échec hors AUT-02 connu ; verrous DSP respectés.

Réserves, toutes tracées :

- **GS-01** : réserve acceptée sur ENG-8 et ENG-0 (DB2-14 = A) ; borne absolue sur M3 en B2-07 ; sortie à R2-E.
- **GS-02 et GS-06** : point de vigilance sur la VM (limite frôlée depuis B2-03, sans dépassement reproductible) ; à
  trancher sur M3 en B2-07.
- **Couverture** : 3 178 occurrences restent en 0.4.1, avec motif et lot (R2-C, R2-D, R2-E) ; EC-30 (libellés anglais un
  peu trop larges).
- **EC-29** : textes du moteur en français jusqu'à B2-05.
- Inchangées : réserves majeures PB-02a et PB-02d (R2-C, R2-D), recette humaine, R-29 et R-30, M3 non certifié.

Lot suivant : **B2-05** (accessibilité ; table de traduction d'EC-29 ; harmonisation « Undo : » → « Undo: »).

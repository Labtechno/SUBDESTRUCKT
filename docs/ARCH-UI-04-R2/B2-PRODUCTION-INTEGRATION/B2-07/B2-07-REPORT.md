# B2-07 — Performances : rapport

Date : 2026-11-29. Périmètre : [B2-00-DOSSIER.md](../B2-00-DOSSIER.md) (B2-07), protocole
[B2-GRAPHICS-PERFORMANCE-PROTOCOL.md](../B2-GRAPHICS-PERFORMANCE-PROTOCOL.md) §4 point 4, seuils définitifs
([B2-00-ADDENDUM.md](../B2-00-ADDENDUM.md) §4), CE-B2-06, CE-B2-07, CE-B2-10, DB2-12 clause A-2, DB2-14. Critères
enregistrés avant mesure : [B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md), addendum B2-07 (commit
`f17ef69`).

## 1. En bref

B2-07 a deux moitiés :

- **ce que la CI peut mesurer** : la campagne finale sur machine virtuelle (comparative, jamais certifiante) et la
  robustesse de l'interface face au thread audio. C'est fait ;
- **ce qui demande une vraie machine** : la mesure sur un M3 de base (seule mesure qui certifie, DB2-01) et la recette
  dans Reason 14. Le kit et la liste sont prêts ; l'exécution revient au propriétaire.

Sur VM, la version intégrée est plus lente que 0.4.1 pour le rendu complet de certaines vues (jusqu'à ×1,25 garanti,
×1,66 en médiane sur ENG-1 à 75 %), mais **aucun dépassement du seuil ×1,5 n'est reproductible** : la dispersion de la VM
empêche de conclure dans un sens ou dans l'autre. La mémoire (GS-05), le repos (GS-03) et le rafraîchissement (GS-02,
×1,49) sont dans les seuils relatifs. Le M3 tranchera, y compris les limites absolues.

## 2. Campagne finale sur VM (PERF-FINAL)

Run 30 (`5cc24fc`, code de l'état final de B2-06), cinq alternances référence `0517426` / courant, banc v3, plancher A/A
du run 5, VM GitHub macOS 15 arm64 (comparatif, non certifiant). Données :
[GC01/macos/run30-5cc24fc](../GC01/macos/run30-5cc24fc).

| Seuil | Verdict v3 (médianes) | Appariement (CE-B2-10) | Pire série |
|---|---|---|---|
| GS-01 | ÉCHEC (×1,66) | **NON CONCLUANT** : 0 dépassement reproductible sur 42 séries (36 non concluantes, 6 dans le seuil) | ENG-1@75 : chaque passage courant est plus lent que chaque passage de référence (×1,25 garanti), sans dépasser ×1,5 de façon garantie ; puis PERF-0@75 (×1,58, garanti ×1,11) |
| GS-02 (relatif) | PASS (×1,49) | NON CONCLUANT (information) | PERF-dynamique-total p95 ; partie absolue (11,1 ms) : M3 |
| GS-03 | PASS (0 zone invalidée au repos) | — | — |
| GS-04 | NON CONCLUANT (VM) | — | GP-04 p99 ×1,02, bruit A/A 0,16 |
| GS-05 | PASS (×1,03) | Dans le seuil | Surcoût mémoire de l'éditeur |
| GS-06 | NON CONCLUANT (×1,51, bruit A/A 0,73) | **NON CONCLUANT** : 0 dépassement reproductible sur 5 séries | GP-06 1080 × 700 ; partie absolue (16,7 ms) : M3 |
| GS-07 | NON CONCLUANT (VM) | — | Éditeur fermé, p99 ×1,02 |

**PERF-FINAL : PASS** au sens du critère enregistré (statuts publiés ; aucun dépassement reproductible de GS-01 ni de
GS-06). Les statuts restent ceux de la VM : GS-01 reste en ÉCHEC v3 et GS-04, GS-06, GS-07 NON CONCLUANTS, sans
reclassement. La réserve DB2-14 (ENG-0, ENG-3, ENG-8) n'est pas sollicitée : ENG-8@150 ×1,51, garanti ×1,13.

Historique des runs à deux alternances depuis B2-04 : la pire vue de GS-01 change d'un run à l'autre (ENG-1@75 au run 26,
ENG-8@100 au run 27, ENG-5@150 au run 28, ENG-8@150 au run 29), signe d'un bruit de VM plutôt que d'une régression
localisée.

Le même run donne la suite du wrapper sous macOS : 119 critères, seul échec AUT-02 (connu), barrière PASS ; ROB-CONC
PASS ; CI de production 97 SUCCESS.

## 3. Kit M3 (PERF-KIT)

| Élément | Fichier |
|---|---|
| Script unique | [tools/m3/run_m3_gc01.sh](../../../../tools/m3/run_m3_gc01.sh) |
| Parties absolues | [tools/m3/gc01_absolute.py](../../../../tools/m3/gc01_absolute.py) |
| Mode d'emploi | [tools/m3/README.md](../../../../tools/m3/README.md) |
| Essai à blanc (Linux, mode rapide) | [kit-essai-linux/](kit-essai-linux/) |

Le script compile le banc v3 de l'arbre courant et celui de la référence figée `0517426` (son propre arbre, comme la
CI), mesure un contrôle A/A (référence contre elle-même) qui sert de plancher de bruit sur la machine, puis cinq
alternances référence / courant. Il produit les verdicts relatifs avec les outils v3 de la CI et les parties absolues :

| Seuil absolu | Séries | Limite |
|---|---|---|
| GS-01-ABS (DB2-12, A-2) | GP-01 ENG-0, ENG-3, ENG-8 à 75, 100 et 150 %, médiane | 33 ms |
| GS-02 | GP-02 PERF-dynamique-total, p95 | 11,1 ms |
| GS-06 | GP-07 glisser d'un NEXUS (traitement et rendu local), p95 ; GP-06 rapporté pour information | 16,7 ms |

La portée est écrite dans les résultats : CERTIFIANT sur un M3 de base, COMPLÉMENTAIRE sur un autre Mac, ESSAI ailleurs.
L'essai à blanc sous Linux (mode rapide, une alternance) a parcouru toutes les étapes et produit l'archive (84 Ko, sans
les arbres de compilation) ; ses chiffres ne valent pas mesure.

Le banc n'est pas modifié (CE-B2-07 autorise un thread audio temps réel, mais un nouveau banc impose une méthodologie
complète, référence rejouée et nouveau contrôle A/A ; sans machine physique, cela ne rendrait pas GS-04 et GS-07
concluants).

## 4. Robustesse face au thread audio (PERF-ROB, CE-B2-06)

| Point de CE-B2-06 | Preuve | Statut |
|---|---|---|
| Contention entre threads | **ROB-CONC** (nouveau) : 30 cycles d'éditeur (ouverture, rafraîchissement, navigation, restauration d'état par le chemin hôte, destruction) pendant qu'un thread audio traite des blocs sans arrêt : le traitement avance à chaque cycle, aucun plantage ; GP-04 (VM) | PASS (automatique) ; effet temporel : GS-04 NON CONCLUANT sur VM |
| Timers résiduels | Un seul timer d'éditeur (`MainEditor`, arrêté au destructeur) et le timer de fin de geste molette des NEXUS (arrêté à la fin du geste, et par le destructeur de `juce::Timer`) ; GS-07 / GP-09 (temps par bloc éditeur fermé) ; UI04-OPEN (aucun éditeur résiduel) | Audit + UI04-OPEN PASS ; GS-07 NON CONCLUANT sur VM |
| Rappels asynchrones | Deux `callAsync` dans `ui/`, tous deux gardés par un `SafePointer` ; l'écouteur d'état du processeur est retiré au destructeur, sous verrou | Audit seulement : **NON CONCLUANT** (aucune preuve expérimentale de la file de messages dans les tests) |
| Ressources graphiques persistantes | GS-05 (mémoire après ouverture / fermeture) ; UI04-OPEN (100 cycles) | PASS (VM, comparatif) |
| Synchronisations | L'interface ne lit que des atomiques publiés en fin de bloc ; aucun verrou ajouté côté audio (`source/` et `plugin/` inchangés) ; UI04-RT | Audit + UI04-RT PASS |
| Allocations | UI04-RT : 0 allocation dans `processBlock` éditeur ouvert ; G-18w | PASS |
| Destruction de l'éditeur | ROB-CONC ; RS-01 (fermeture pendant un geste) ; UI04-OPEN | PASS |
| Instances multiples | UI04-MULTI (4 instances, éditeurs ouverts, indépendance) | PASS |
| Réouvertures répétées | UI04-OPEN (100 cycles avec audio entre les cycles) ; GS-05 | PASS |

Observation : le timer de l'éditeur continue à 30 Hz quand la fenêtre est masquée sans être détruite ; seules les
commandes visibles sont rafraîchies. L'arrêt complet quand l'éditeur est masqué relève de TEL-04 (R2-G).

## 5. Recette physique (RECETTE-PHYS, PERF-M3)

Liste : [B2-07-RECETTE-PHYSIQUE.md](B2-07-RECETTE-PHYSIQUE.md). Statut : **NON EXÉCUTÉ**. PERF-M3 : **NON EXÉCUTÉ, levé
par décision du propriétaire** (DB2-16 : aucun M3 accessible). La recette dans Reason 14 reste une réserve (INT-18),
faisable sur le Mac Studio M4 Max du propriétaire ; la section 1 de la liste (kit) y donnerait une mesure complémentaire.

## 6. Verdict (2026-11-29, décision du propriétaire DB2-16)

**B2-07 clos avec réserves.** Partie automatique faite : PERF-FINAL PASS (aucun dépassement reproductible sur VM),
PERF-KIT PASS (essai à blanc), PERF-ROB PASS (un point non concluant : rappels asynchrones, audit seulement). Partie
physique non exécutée : pas de M3 accessible (DB2-16). Réserves :

- GS-01 en ÉCHEC v3 sur VM (non reproductible) ; GS-04, GS-06, GS-07 NON CONCLUANTS sur VM ;
- limites absolues GS-01-ABS, GS-02 et GS-06 non mesurées sur la machine minimale ; DB2-01 (minimum M3) non vérifié ;
- recette physique dans Reason 14 non faite (INT-18).

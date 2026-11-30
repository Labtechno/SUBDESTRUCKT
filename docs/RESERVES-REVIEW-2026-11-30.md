# SUBDESTRUCKT — revue courte des réserves (2026-11-30, après la clôture de R2-E)

Décidée par le propriétaire le 2026-11-30 : revue de **mise en ordre** maintenant, revue complète (revérification) en
R2-H. Ce document est une liste unique et un état des lieux documentaire : **aucun code modifié, aucune mesure refaite**.
Les états viennent des registres et rapports cités ; pour les écarts anciens de type « norme », l'état est déduit de la
décision DB2 correspondante (registre des décisions), sans nouvelle vérification.

Sources lues : `B2-DEVIATIONS-REGISTER.md` (EC-01 à EC-46), rapports de clôture B2-08, R2-C, R2-D, R2-E,
`B2-DECISIONS-PENDING.md`, `R2-DECISION-REGISTER.md`, `R2-RISKS-AND-OPEN-DECISIONS.md`, `tests/known_failures.txt`,
rapports ARCH-G4.3-R1 (§17) et ARCH-UI-04-R1 (§11). Non relus en détail : rapports G3, G4, G4.1, G4.2 (leurs échecs
conservés figurent dans `known_failures.txt`).

## 1. Ouvertes — un travail reste à faire

| Réf. | Réserve | Quand |
|---|---|---|
| EC-43 | La courbe Custom d'un LFO n'entre pas dans l'historique (pas d'Undo) | Réouverture de `plugin/` (verrou) |
| EC-35, INT-12 | Aucune mesure sur machine physique ; seuils absolus GS-01-ABS, GS-02, GS-06 jamais mesurés ; minimum annoncé (M3 de base) non vérifié | Avant toute distribution |
| **PERF-ROB** | Rappels asynchrones de l'éditeur : audit seulement. Affectée au « prochain lot qui touche l'éditeur » à la clôture de R2-B2 ; **n'a été reprise ni en R2-C, ni en R2-D, ni en R2-E** (réserve orpheline trouvée par cette revue) | À instruire : R2-F ou R2-H |
| EC-27 | Liste des « occurrences sans élément » périmée : les cinq groupes d'ENGINEERING existent depuis E-03, avec exactement les libellés validés (NETWORK, MODULATION, BANK LAB, STATE, TOOLS), mais écrits en dur et encore exemptés par le test. **Le README de E-03 les disait à tort « nouveaux, hors référentiel »** | Raccordement au référentiel : début de R2-F (code et test) |
| WS-E04 | PRESETS : sélection et validation rapprochées (objectif) | Sur demande |
| Inspector en bande | Cinquième lien de modulation non affiché ; bloc technique non atteignable au clavier seul | Sur demande / recette |
| ENG, zoom 150 % | Défilement vertical dans 8 cas sur 80 | Sur demande |
| Inspector | Colonnes de texte (EFFECTIVE) non alignées | Sur demande |
| EC-06 | `DiagnosticEditor` compilé, jamais créé (code mort) | ARCH-UI-06 (finitions) |
| Core | Moteur 3D du Core (rendu actuel : statique provisoire, « STATIC PREVIEW ») | ARCH-UI-05 |
| G4.3-R1 §17 | Cadence de resynthèse spectrale : limitation non arbitrée ; coût des modulations de Tilt (+54 %) | Hors R2 (moteur verrouillé) |

## 2. Vigilance — rien à faire, à remesurer

| Réf. | Sujet | Dernier état |
|---|---|---|
| EC-44 | Mémoire de l'éditeur (GS-05, seuil ×1,25) | ×1,19 à ×1,26 selon les runs ; ×1,22 à la campagne finale de R2-E |
| ENG-1 (CROSS) | Vitesse de rendu | ×1,1 avant R2-E, ×1,4 à ×1,7 depuis ; 0 dépassement reproductible en 5 alternances ; cause non isolée. **R2-F travaille sur cet écran** |
| ENG-8 (DB2-14) | Vitesse de rendu de DIAGNOSTICS | ×1,2 à ×1,6, non concluant |
| EC-36 | Glisser d'un NEXUS | Non confirmé en campagne |
| EC-40 | Barre en R1 | Corrigé, dans le seuil |
| EC-41 | Marge de 1,1 px, ligne numérique du Core au plus petit COMPACT | Tenue par LAY-GEOM |

## 3. Acceptées définitivement (décisions du propriétaire)

| Réf. | Exception |
|---|---|
| EC-26 (DB2-12) | Cadre plat sur les trois panneaux pleine page d'ENGINEERING (2026-11-30) |
| EC-21 (DB2-10) | Indicateur MIDI Learn des NEXUS S en surimpression, sans variante R1 |
| EC-37 | Occurrences « NEXUS S » du Core portées par des VALUE FIELD |
| WS-S04 | Paramètres conditionnels de SOUND DESIGN laissés masqués |
| WS-I03, I04, I06 | Mode tiroir de l'Inspector remplacé par la bande basse, avec exception PERFORMANCE |
| WS-E05 | RANDOMIZE et VOICE / TUNING laissés courts |
| WS-E08 | Deux clics au lieu d'un dans 73 % des trajets d'ENGINEERING |

## 4. À la charge du propriétaire (recette physique, jamais exécutée)

Reason 14 sur le Mac Studio : charge, fluidité, Retina, PANIC, sauvegarde, automation (INT-11, INT-13) ; PANIC et
sauvegarde **pendant un export** (non exécutés en ARCH-UI-04-R1, dialogue modal de Reason) ; VoiceOver (EC-11, EC-31,
messages d'aide, bloc technique de l'Inspector) ; clavier et souris réels (touches des éditeurs, menu du clic droit,
Cmd / Ctrl + clic, Alt et Maj + glisser) ; écoute R-30 (gel S2, G4.3-R1). Prévu : R2-H.

## 5. Décisions ouvertes (`R2-RISKS-AND-OPEN-DECISIONS.md`)

| ID | Question | Quand |
|---|---|---|
| OD-19 | R2-F en un lot ou deux sous-lots (F1 réseaux FM et CROSS, F2 matrice) | Ouverture de R2-F |
| OD-14 | Consignation du remplacement DV-01 (vue réseau éditable) | R2-F |
| OD-07 | Modes OFF / REACTIVE / IMMERSIVE du flux réactif | R2-G |
| OD-16 | Restriction d'ordre inter-domaines des transformations Z (ouverte depuis ARCH-G4.3) | Non planifiée |
| OD-08 | Libellés contextuels FM INDEX / FM FDBK en PERFORMANCE | Était prévue en R2-C ; **non tranchée** |
| OD-12 | Technologie de rendu d'ARCH-UI-05 | Ouverture d'ARCH-UI-05 |
| OD-03 | Langue du manuel | ARCH-UI-06 |
| OD-09, OD-15 | Indicateur d'automation ; extension de télémétrie | Aucune action recommandée |
| OD-05, OD-13 | Modes de l'Inspector ; ordre D / E | **Soldées de fait** (décision E-02c ; lots faits dans l'ordre D puis E) |

## 6. Échecs connus conservés (`tests/known_failures.txt`, non modifié)

Dix entrées, toutes antérieures à R2, toutes dans le moteur verrouillé sauf une : ELP-01, D2-04, D2-04c, R2-02, ZC-05,
ZC-13, R2-02R (échecs documentés, critères non assouplis) ; ZC-15 et TA-15 (critères remplacés) ; AUT-02 (wrapper,
clause mal posée pour S2). Ils restent FAIL dans les résultats. À reprendre à la réouverture du moteur, ou à arbitrer
en R2-H.

## 7. Closes (pour mémoire)

EC-01, 02, 03, 04, 05, 07, 08, 09, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 22, 23, 24, 25, 28, 29, 30, 32, 33, 34,
38, 39, 42, 45, 46 ; INT-08 ; DB2-01 à DB2-16 tranchées. EC-23 et EC-30 sont soldées par E-04 (ActionCell 4 104 /
4 104) sans que le registre l'ait dit : inscrit par cette revue. EC-31 : partie code close, reste la recette (§4).

## 8. Documents périmés relevés

| Document | Défaut | Traitement |
|---|---|---|
| `V1-ARCH-G4-TRACKER.md` | Ligne « R2-C, R2-D, R2-E, R2-F, ARCH-UI-05, ARCH-UI-06 : Non autorisés » ; paragraphe DB2-12 annonçant le retour de la monture R1 en R2-E | Corrigé par cette revue |
| `R2-WORKSPACE-SPEC.md` §5 | WS-I03, I04, I06 décrivent encore le tiroir | Note d'amendement ajoutée (décision E-02c) |
| `R2-RISKS-AND-OPEN-DECISIONS.md` | OD-05 et OD-13 listées ouvertes | Note ajoutée |
| `B2-DEVIATIONS-REGISTER.md` | États écrits de cinq façons ; EC-23, EC-27, EC-30 non mis à jour | Renvoi vers ce document ajouté |
| `E-ENGINEERING/README.md` (E-03) | Groupes dits « nouveaux, hors référentiel » : faux | Correction ajoutée |

## 9. Erreur de cette revue, déclarée

En proposant la revue, j'ai annoncé au propriétaire « deux réserves en attente de sa validation depuis PERFORMANCE »
(EC-38, EC-39). **C'est faux** : leur ligne commence par « corrigé, à valider » mais se termine par « validée par le
propriétaire le 2026-11-29. Clos ». J'avais lu le début des lignes, pas la fin.

## 10. Décisions du propriétaire à l'issue de la revue (2026-11-30, cases à cocher)

- PERF-ROB (rappels asynchrones de l'éditeur) : **« Au début du prochain lot »** — première étape de R2-F, avant tout
  nouveau code dans l'éditeur ; avec le raccordement des libellés de groupes (EC-27).
- Hiérarchie de l'Inspector (R2-E, E-02), jamais validée séparément : **« Oui, je valide »**.
- Rythme : **« Oui, à chaque clôture »** — cette liste unique est mise à jour à la clôture de chaque lot ; la revue
  complète (revérification) reste en R2-H.

# Refonte de l'interface — lot U1, envoi A3 : page FM, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 à 23 h 16. Décisions du propriétaire recopiées mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Avant tout : publier A2

Publication autorisée à 22 h 35 (« Oui, publier (Recommandé) ») : commits `28ab0c57`, `59f7a9c7` et `41e93439` sur
`feature/arch-g4-full-development` seulement, sans binaire, main intouchée. Vérifier que les arbres publiés sont
identiques au commit mesuré `59f7a9c7`. Essai du propriétaire dans Reason : « Tout fonctionne bien ».

## Décisions du propriétaire

| Question | Réponse | Conséquence |
|---|---|---|
| Feu vert A3 | « Feu vert A3 ce soir (Recommandé) » | Envoi A3 seulement : plan § 11 A (ligne A3 · F), page FM |
| Q5, opérateur coupé déplacé depuis les coulisses | « verifie toi meme » | Vérifié par Claude (ci-dessous) : réponse A du plan |
| Mêmes solutions que WAVETABLE | « Oui, comme WAVETABLE (Recommandé) » | Appliquées d'emblée, sans arrêt (ci-dessous) |

**Q5, vérification de Claude.** Dans `source/core/ParamTable.inc`, LVL, PAN, MUTE et ENABLE de chaque opérateur sont des
paramètres indépendants. La scène validée (`U1-FM-ONGLET3-V2`, notes de FM) ne règle que LVL et PAN ; les coulisses
sont les opérateurs à LVL nul. Donc, sans rien inventer : un opérateur coupé (MUTE ou ENABLE) déplacé sur la scène voit
sa position et son niveau mémorisés (LVL, PAN) et **reste coupé** jusqu'à sa réactivation ; MUTE et ENABLE ne changent
pas. Sur la scène, il porte l'indication de coupure déjà validée ailleurs (règle des comportements validés). Pas de
dessin séparé des opérateurs coupés.

**Comme WAVETABLE, sans arrêt.** Sous-onglets et boutons de vue de FM étalés comme sur les maquettes (parts égales,
mêmes rectangles pour dessin, focus, clics et bulles). Noms placés au-dessus des cadrans : bande haute réservée pour que
les trois anneaux de modulation et leurs points restent visibles, cadrans, prises, cadres et valeurs inchangés ; si le
dégagement exige de modifier le dessin ou les prises : arrêt. MO-RING-GAP-01 (c) et (d) suivent le nom réellement peint
pour les commandes migrées, relevé historique conservé à part. Tout déclaré avant mesure.

## Deux temps

### Temps 1 — bulles d'aide de FM, puis arrêt

Document `docs/REFONTE-UI/U1-A3-BULLES.md` : pour chaque élément de la page, bulle FR et bulle EN, à partir des textes
validés (`R2P-TEXTES.csv`, annexe [TEXTES](U1-PLAN/TEXTES.md), lexique) ; marquer **nouveau** ou **modifié** tout texte
non repris tel quel (scène, coulisses, boules écartées, légendes). Phrases courtes, sans jargon. **Arrête-toi** : le
propriétaire relit, puis donne son accord.

### Temps 2 — code de la page, après l'accord sur les bulles

- Page FM selon les images de référence `U1-FM-ONGLET1-V1`, `U1-FM-ONGLET2-V1`, `U1-FM-ONGLET3-V2` et les
  [notes de FM](U1-FM-VISION.md) (scène, coulisses, boules écartées de 11 h 29).
- Contrôles R2-M élargis (RM-LAY-01, RM-LAY-02, RM-TAB-01, RM-COST-01) appliqués à FM en plus de WAVETABLE (décision de
  20 h 01) ; pages non migrées : ancien parcours et 56 mesures de référence, aucune ne doit empirer.
- Passage Mac conforme, rapport `U1-A3-RAPPORT.md` avec une phrase simple en tête.
- **Commande d'essai pour le propriétaire** : `cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh
  --juce-licence=starter --commit=<sha complet mesuré>` (pas build_local_macos.sh, qui applique la barrière de livraison).
- Publication : demander l'autorisation dans le rapport final.

## Règles en vigueur pour toute la suite de U1 (sans arrêt, déclaré avant mesure, listé au rapport)

1. Bulles validées ajoutées (18 h 48) : adapter l'ancien contrôle qui échoue uniquement pour cette raison.
2. Recalage (19 h 12) : un texte ou un cadre qui dépasse ou en chevauche un autre se recale pour retrouver la maquette,
   dans `ui/`, mesure avant et après.
3. Comportements validés (19 h 32) : un comportement déjà vérifié par un ancien contrôle, perdu sur la page migrée, se
   rétablit à l'identique, contrôle et seuils inchangés.
4. Préparation des bancs (20 h 21) : hébergement, parcours, mise en état ; assertions, comparaisons et seuils intouchés.
5. Textes renommés (21 h 01) : un ancien contrôle cherche le nouveau texte d'un renommage inscrit à l'inventaire.

Tout le reste arrête le travail : changement de dessin, de son, de geste ou de zone de clic hors des cas ci-dessus,
modification d'une assertion ou d'un seuil, `source/` ou `plugin/`.

## Limites

`git diff 1676f801 -- source/ plugin/` vide ; s'il fallait y toucher, arrête-toi. Règles d'[AGENTS.md](../../AGENTS.md),
sans les assouplir ; `tests/known_failures.txt` intouché ; aucun FAIL nouveau accepté ; premier échec de CROSS_LEVER
toujours signalé s'il réapparaît.

## Rapport attendu

Après le temps 1 : bloc « RAPPORT POUR CLAUDE » avec le lien du document des bulles. Après le temps 2 : SHA, fichiers,
contrôles (anciens et U1 comptés à part), passage Mac, adaptations sans arrêt listées, commande d'essai, demande de
publication.

## Complément du 18 décembre 2026, 23 h 29 · bulles validées, temps 2 autorisé

Réponse du propriétaire : « Oui, valider (Recommandé) ».

- Bulles de `U1-A3-BULLES.md` validées telles que proposées ; verse le document au dépôt avec le code.
- **Publication A2** : le propriétaire envoie lui-même les commits A2 (`git push`). Ne republie pas A2 ; après son envoi,
  `git pull --rebase` et vérifie que la branche distante contient c336e1a2, dd25c61d et f5678455.
- Temps 2 : code de la page FM selon la consigne ci-dessus, jusqu'au passage Mac conforme, rapport, commande d'essai
  (try_workflow_macos.sh) et demande de publication.

## Complément du 18 décembre 2026, 23 h 35 · casque YOU et extension du recalage

Réponses du propriétaire : « Oui, descendre YOU (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- Scène : descendre le casque et YOU de 18 px ; boules, prises, LVL et PAN inchangés ; refaire les 3 444 configurations.
- Règle 2 étendue : un petit élément de décor (icône, étiquette) se décale **sans arrêt** pour qu'un réglage reste
  visible ; réglages et prises intouchés ; mesure avant et après ; déclaré et listé au rapport.
- Publication A2 : le propriétaire envoie lui-même (`git push`). Ne la republie pas ; vérifie-la ensuite.
- Poursuis le temps 2 jusqu'au passage Mac conforme.

## Complément du 18 décembre 2026, 23 h 59 · petits cadrans à 32 px fixes

Réponse du propriétaire : « 32 px, le minimum utile (Recommandé) ».

- Petits cadrans FM (neuf par opérateur) : diamètre utile **fixe de 32 px**, de 0 à 3 anneaux, centre et corps de nom
  inchangés sauf nécessité mesurée. Calcul de Claude : hauteur libre 35,5 − (16 + 10) − 1,30 = 8,2 px, bande de 8 px.
- Si 32 px ne passe pas sur le Mac : la **plus grande** taille qui passe (pas moins de 27), signalée au rapport avec la mesure.
- Cadres, valeurs, espacement des anneaux et gestes inchangés ; dessin et prises suivent le même rayon. Vérifier de zéro
  à trois anneaux, extrêmes, points à midi, prise de chacun, valeur inchangée et annulation.
- Poursuis le temps 2 jusqu'au passage Mac conforme.

## Complément du 19 décembre 2026, 0 h 26 · U1-VIE-01 et décision F8

Réponse du propriétaire : « Oui, appliquer ma décision (Recommandé) ».

- U1-VIE-01 : attendre la demande de captation quand une vue FM est visible, zéro dès qu'elle est masquée (hors demande
  indépendante de PERFORMANCE), conformément à la décision F8 du 18 décembre vers 15 h 47. Autres attentes et seuils
  inchangés. Déclarer avant mesure.
- Les quatre dépassements de texte MOD relèvent de la règle 2 (recalage sans arrêt).
- Poursuis jusqu'au passage Mac conforme.

## Complément du 19 décembre 2026, 0 h 42 · ENABLE et MUTE, règle 6, B204

Réponses du propriétaire : « Oui, adapter (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- **P1-APPLY** : proposition du rapport autorisée (huit ENABLE et MUTE vérifiés à part : une fois chacun, nom exact,
  Bool, zéro option de liste dans le registre, deux crans OFF puis ON ; comparaison générique ailleurs ; 424
  occurrences, 240 retraits, zéro absence). Refaire B204 en entier.
- **Règle 6, pour toute la suite de U1** : un réglage dont la forme change selon une maquette validée (interrupteur →
  crans, liste → bouton…) voit son ancien contrôle adapté **sans arrêt** ; toutes les positions, le clavier et
  l'annulation vérifiés ; aucun critère abaissé ; déclaré avant mesure et listé au rapport.
- **B204-APPLY** : achever les correspondances FM. Le détail ne doit pas être plus dégradé qu'en A2 (absences ≤ 3, non
  appliquées ≤ 17, textes hors table ≤ 44, sauf écart expliqué au rapport et soumis à Claude).
- Poursuis jusqu'au passage Mac conforme.

## Complément du 19 décembre 2026, 1 h 09 · FM WAVE sans repeint invisible

Réponse du propriétaire : « Garder le test, corriger l'écran (Recommandé) ».

- **RM-COST-01 inchangé** (aucune exception ajoutée).
- Dans `ui/u1/Fm.inc` : `Capture::update` ne demande un repeint que si le tracé changerait d'au moins **un pixel** à
  l'écran (comparaison sur les points dessinés, pas sur les valeurs brutes), ou si la hauteur de référence, la vue ou
  l'état (signal indisponible, note absente) changent. Son, captation et cadence de capture inchangés.
- Contre-épreuves : note jouée, l'onde s'anime toujours ; changement de vue ; signal indisponible. Refaire RM-COST-01
  dans le wrapper complet, puis le passage Mac officiel.

## Complément du 19 décembre 2026, 1 h 18 · FM WAVE figé sans note

Réponse du propriétaire : « Figé + « jouez une note » (Recommandé) ».

- Sans note (hauteur de référence nulle) : FM WAVE reste **figé** sur la dernière image dessinée (aucun repeint) et
  affiche le texte validé « Play a note to see the reference sine wave. ». Dès qu'une note donne une hauteur, l'onde
  s'anime avec le seuil d'un pixel. Avant toute note depuis l'ouverture : état « jouez une note », sans tracé mouvant.
- Amorçage : lire la première fenêtre complète dès sa disponibilité, puis espacer de 100 ms (piste du rapport, autorisée).
- RM-COST-01 inchangé. Son, captation et seuil d'un pixel inchangés. Contre-épreuves : note jouée, relâchée, rejouée ;
  changement de vue ; signal indisponible. Refaire le wrapper complet, puis le passage Mac officiel.

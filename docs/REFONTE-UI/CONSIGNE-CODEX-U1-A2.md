# Refonte de l'interface — lot U1, envoi A2 : page WAVETABLE, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 18 h 33. Décisions du propriétaire recopiées mot pour mot
dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Décisions du propriétaire (vers 18 h 32)

| Question | Réponse | Conséquence |
|---|---|---|
| Feu vert A2 | « Oui, feu vert A2 (Recommandé) » | Envoi A2 seulement : plan § 11 A (ligne A2 · W), page WAVETABLE et composants partagés nécessaires |
| Q10, sélecteurs à crans | « Tourner, ou liste au clic droit (Recommandé) » | Rotation, liste au clic droit et clavier ; pas de clic direct sur chaque nom |
| Q10b, réglage fin de la position | « Sur les boutons X et Y (Recommandé) » | Réglage fin et retour à la valeur de départ sur les boutons X et Y ; sur la carte : clic et glissement validés, rien de plus |
| Q7, réglage aux rôles incertains | « Ce qui est sûr + petite légende (Recommandé) » | Montrer seulement ce qui est certain ; légende courte (ex. « aucune source ») ; si une légende manque aux maquettes, demande-la à Claude, qui la dessine |

Décisions antérieures qui s'appliquent ici : écrans d'onde autorisés à allumer la captation existante quand ils sont
visibles (F8, 15 h 47) ; taille minimale du plugin portée à 1440 × 900 (11 h 36) ; bulles relues avec chaque page (Q8) ;
pastille ILLUSTRATION pour Z5 et T2 (`U1-LEGENDES-V1`) ; avertissement SPECTRAL ; tout en anglais (lexique).

## Deux temps

### Temps 1 — bulles d'aide de WAVETABLE, puis arrêt

Document `docs/REFONTE-UI/U1-A2-BULLES.md` : pour chaque élément de la page, la bulle FR et la bulle EN, en partant des
textes validés de `R2P-TEXTES.csv` et de l'annexe [TEXTES](U1-PLAN/TEXTES.md) ; marquer **nouveau** ou **modifié** tout
texte qui n'est pas repris tel quel (lignes grises des maquettes passées en bulles, pastilles, avertissement SPECTRAL,
légendes de Q7). Phrases courtes, sans jargon. **Arrête-toi** : le propriétaire relit, puis donne son accord.

### Temps 2 — code de la page, après l'accord sur les bulles

- Page WAVETABLE selon les images de référence (`U1-WAVETABLE-ONGLET1-V3`, `-ONGLET2-V1`, `-ONGLET3-V1`) et les
  [notes de WAVETABLE](U1-WAVETABLE-VISION.md) ; navigation locale TABLE & POSITION · TRANSFORM · TUNE & LEVEL.
- Contrôles dont la forme change (ex. X BOUND en sélecteur à crans) : adaptation **déclarée** des contrôles existants ;
  toutes les valeurs, le clavier et l'annulation testés sur la nouvelle commande ; aucun critère abaissé.
- Passage Mac conforme, rapport `U1-A2-RAPPORT.md` avec une phrase simple en tête, puis essai du propriétaire dans
  Reason (30 à 60 min) : prépare-lui la commande de Terminal prête à coller pour installer la version.

## Limites

`source/` : rien (`git diff 1676f801 -- source/ plugin/` vide). `plugin/` : rien. S'il fallait y toucher, arrête-toi.
Règles d'[AGENTS.md](../../AGENTS.md), sans les assouplir ; `tests/known_failures.txt` intouché ; envoi sur la branche
après passage Mac conforme, identité de `586b6184` ; si le contrôle automatique bloque l'envoi, rapporte-le.

## Rapport attendu

Après le temps 1 : bloc « RAPPORT POUR CLAUDE » avec le lien du document des bulles. Après le temps 2 : SHA, fichiers,
contrôles (anciens et U1 comptés à part), passage Mac, commande d'installation, questions.

## Complément du 18 décembre vers 18 h 41 : bulles validées, temps 2 autorisé

Réponses du propriétaire : « Oui, valider » ; « Nouvelle phrase (Recommandé) » ; « Oui, simplifier (Recommandé) » ;
« Oui, comme ça (Recommandé) ».

- Bulles de `U1-A2-BULLES.md` validées telles que proposées, avec la nouvelle phrase de W019.
- Les quatre notes anglaises de l'ordre de Z (« A and B in different domains… Restriction NOT arbitrated… », « Same
  domain: … », « Only one active slot… ») sont remplacées par l'équivalent simple des phrases françaises, par exemple
  « A and B act at different stages: the order is fixed, ORDER has no effect. » ; « In this stage, A comes before B. » ;
  « Only one transform is selected: ORDER has no effect. ». À verser au lexique.
- Légendes en petit texte gris, style des pointillés : « NO SOURCE » (SYNC réglée, absence de source établie) et
  « A AND B OFF » (chaîne de Z, A et B sur OFF ; bulle « Both transforms are off. ORDER has no effect. »). Effet
  incertain : la valeur seule, sans légende ; la ligne « Setting — effect unknown » est écartée.
- **Temps 2 autorisé** : code de la page selon la consigne. Verse aussi `U1-A2-BULLES.md` avec l'envoi.

## Complément du 18 décembre vers 18 h 48 : T5B-HELP-01 et règle des bulles

Réponses du propriétaire : « Oui, adapter (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- `tests/t5b/Editor.cpp`, `helpTest` seulement : adaptation proposée dans ton rapport d'étape (fiche TENSOR à sa
  position exacte, fichiers A1 retrouvés octet pour octet après séparation des ajouts validés et de W019, empreintes
  historiques et assertions bilingues conservées, nouvelles références vérifiées à part).
- **Règle pour toute la suite de U1** : un ancien contrôle qui échoue **uniquement** à cause de l'ajout de bulles validées
  par le propriétaire s'adapte de la même façon, sans arrêt, déclaré et listé au rapport. Tout autre écart : arrêt.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 19 h 05 · trois défauts d'affichage

Réponse du propriétaire : « Oui, corriger (Recommandé) ».

- **TABLE & POSITION** : redonner la largeur nécessaire aux sélecteurs BOUND et MORPH (X et Y) pour que chaque intitulé tienne en entier, sans changer le dessin validé.
- **TRANSFORM** : KEEP F0 et GAIN CMP affichent leurs deux crans OFF et ON, dans la seule variante WAVETABLE. Éprouver les deux valeurs, le clavier et l'annulation. `source/` reste intact.
- **TUNE & LEVEL** : réserver séparément le cartouche ILLUSTRATION, le bouton EFF et leur intervalle ; aucun chevauchement.
- Ces corrections restent dans `ui/`. Tout autre écart : arrêt. Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 19 h 12 · quatrième défaut et règle de recalage

Réponses du propriétaire : « Oui, corriger (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- **TRANSFORM, ORDER AND PRESERVATION** : correction proposée au rapport autorisée. Réserver la largeur mesurée du titre en gras et un intervalle, puis répartir ORDER, KEEP F0 et GAIN CMP dans l'espace restant. Vérifier la séparation, pointillés visibles ou non, de 75 à 150 %.
- **Règle pour toute la suite de U1** : un texte ou un cadre qui dépasse ou en chevauche un autre se recale **sans arrêt** pour retrouver la maquette validée, dans `ui/` seulement, déclaré et listé au rapport avec sa mesure avant et après. Tout changement de dessin, de son, de geste, de `source/` ou de `plugin/` : arrêt.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 19 h 20 · onglets et vues étalés

Réponse du propriétaire : « Oui, comme la maquette (Recommandé) ».

- WAVETABLE seulement : la rangée des trois sous-onglets et la rangée WAVE, HARMONICS, 3D utilisent chacune trois rectangles de largeur égale, comme la maquette, pour le dessin, le focus, les clics et les bulles.
- Commandes, flèches, actions et navigation générale inchangées. Contrôler centres, bords, intervalles, clavier, bulles, état et historique à chaque zoom, avec et sans Inspector.
- La règle de recalage de 19 h 12 reste valable. Tout autre changement de zone de clic ou de geste : arrêt.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 19 h 32 · grisé des axes inactifs et règle des comportements validés

Réponses du propriétaire : « Oui, griser (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- **WT-AXIS-OFF** : correction proposée au rapport autorisée. X, Y et Z de WAVETABLE sur OFF seulement : assombrir le dégradé du centre selon la teinte inactive existante. Rendu actif, zones, gestes, valeurs, PERFORMANCE et seuils inchangés. Refaire intégralement WT-AXIS-OFF et comparer les captures actives à l'identique.
- **Règle pour toute la suite de U1** : un comportement déjà validé et vérifié par un ancien contrôle (grisé, verrou, aide, etc.), perdu sur une page migrée, se rétablit **à l'identique, sans arrêt**, dans `ui/` seulement. Le contrôle et ses seuils ne changent pas. Déclarer et lister au rapport. Toute nouveauté, ou tout écart qui demanderait de modifier un contrôle ou un seuil : arrêt.
- Les règles des bulles (18 h 48) et du recalage (19 h 12) restent valables.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 19 h 44 · X et Y à 100 px fixes

Réponse du propriétaire : « Toujours 100 px (Recommandé) ».

- WAVETABLE, TABLE & POSITION : diamètre utile de X et Y **fixe à 100 px**, avec 0, 1, 2 ou 3 anneaux (pas de taille variable). Centre et cadre extérieur inchangés. Tracé, point et prise des anneaux suivent la même géométrie.
- Aucun changement de geste, d'espacement des anneaux, de valeur, de son, de seuil ou de test. Refaire DAY_MOD_RINGS en entier et vérifier les prises sur les anneaux.
- Si Z (TRANSFORM) présente le même débordement : arrêt et rapport (non décidé).
- CROSS_LEVER : garder le premier échec au bilan et le signaler au passage Mac complet.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 20 h 01 · contrôles stricts page par page

Réponse du propriétaire : « Corrigés page par page (Recommandé) ».

- **Pas de FAIL accepté au bilan.** Les exigences élargies de RM-LAY-01, RM-LAY-02, RM-TAB-01 et RM-COST-01 (annexe CONTROLES) s'appliquent aux **pages migrées seulement** : WAVETABLE pour A2, puis chaque page à son envoi (dénominateurs transitoires du plan, § 101).
- Pages non migrées (FM, CROSS, PROCESS, MODULATION, MATRIX) : ancien parcours de contrôle conservé, qui doit rester PASS comme au passage 65164c73-1. Les 56 mesures communes A1/A2 deviennent une **référence de non-régression** : aucune ne doit empirer. Ce n'est pas un verdict.
- Résolution complète exigée à la migration : PROCESS en A5, MODULATION en A6, MATRIX en A7. Les ajouter aux critères avant mesure de ces envois.
- Seuils, assertions et `tests/known_failures.txt` inchangés. Déclarer ce découpage dans REMISE-EN-ORDRE-CI.md avant mesure.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 20 h 21 · TEL-CD et règle des bancs

Réponses du propriétaire : « Oui, corriger (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- **TEL-CD** : correction proposée au rapport autorisée. Dans `testB206Telemetry` seulement, héberger l'éditeur pendant CD-08 dans le `TestHost` de TEL-AVAIL, puis le détacher. Exigences de visibilité, comparaisons, produit et seuils inchangés. Déclarer avant mesure, refaire B2-06 en entier.
- **Règle pour toute la suite de U1** : une correction limitée à la **préparation** d'un banc (hébergement, parcours, mise en état) se fait **sans arrêt**, déclarée dans REMISE-EN-ORDRE-CI.md avant mesure et listée au rapport. Assertions, comparaisons, seuils, produit, `source/`, `plugin/` et `tests/known_failures.txt` : intouchés. Tout autre cas : arrêt.
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 21 h 01 · W022 et règle des textes renommés

Réponses du propriétaire : « Oui, adapter (Recommandé) » et « Oui, sans s'arrêter (Recommandé) ».

- **P1-APPLY** : correction proposée au rapport autorisée. Correspondance limitée à W022 dans `testB204Application` : pour la seule occurrence `sound.wtz.order`, exiger ensemble Z CHAIN et ACTUAL ENGINE ORDER, relevés au dessin de TRANSFORM. Catalogue A1, 424 occurrences, 240 retraits, zéro absence, zéro non-application maintenus. Refaire B204 en entier et revérifier TEL-CD.
- **Règle pour toute la suite de U1** : un ancien contrôle qui échoue **uniquement** parce qu'un texte a été renommé selon une maquette validée (correspondance inscrite à l'inventaire du plan) cherche le nouveau texte, **sans arrêt**, déclaré avant mesure et listé au rapport. Effectifs, seuils et autres vérifications inchangés. Tout autre cas : arrêt.
- Règles en vigueur : bulles (18 h 48), recalage (19 h 12), comportements validés (19 h 32), préparation des bancs (20 h 21), textes renommés (ci-dessus).
- Reprends le temps 2 jusqu'au passage Mac conforme et à la commande d'installation.

## Complément du 18 décembre 2026, 21 h 22 · anneaux et noms (MO-RING-GAP-01)

Réponse du propriétaire : « Oui, aux deux (Recommandé) ».

- **Produit** (`ui/`) : réserver une bande haute au nom et à son fond pour que les trois anneaux et leurs points restent visibles sur les 12 commandes WAVETABLE. Cadrans, prises, cadres, valeurs et X/Y à 100 px inchangés. Arrêt si le dégagement exige de modifier le dessin ou les prises.
- **Contrôle** : pour ces 12 commandes seulement, (c) et (d) suivent la position réellement peinte du nom au-dessus ; relevé historique conservé à part. Exiger zéro collision, zéro point masqué à midi, aucune troncature. 206 boutons, témoins non migrés, DEC, espacements et seuils conservés. Déclarer avant mesure.
- Refaire MO-RING-GAP-01, MO-POL-01, DAY_MOD_RINGS, les prises, puis le passage Mac complet. Signaler le premier échec de CROSS_LEVER.
- Pour A3 à A7 : signaler dès le plan de chaque page si ses noms sont au-dessus des cadrans, pour appliquer la même solution sans arrêt.

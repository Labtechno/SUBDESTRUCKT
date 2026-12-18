# U1 A2 · WAVETABLE · 18 décembre 2026

WAVETABLE a passé les contrôles du Mac et peut être essayée dans Reason.

Le [passage complet de 59f7a9c7](../TENSOR/PASSAGES-MAC/59f7a9c7-1/resultats.txt) est **CONFORME** à la référence Mac. Le contrôle brut affiche **REFUS**. Ses 28 échecs sont exactement ceux de 65164c73 en A1. Les huit du cœur et les vingt de l’interface historique restent des échecs. Aucun échec nouveau, aucun résultat manquant. Aucune page après WAVETABLE n’est engagée.

| Contrôles | Résultat du dernier passage |
|---|---|
| Inventaire | 695 résultats attendus, 667 PASS et 28 FAIL. Sept autres lignes RESULT réussies, dont INV-01. Aucun doublon. |
| Interface historique | 320/340. AUT-02 et les 19 autres échecs historiques restent signalés. |
| Interface U1 | 20/20 dont les 14 ajouts A2. 72 configurations, 288 clics, 128 points extérieurs, 576 points d’aide, 63 valeurs et 12 rotatifs. |
| Son et temps réel U1 | 24/24 pour le son et la latence. 22 056 blocs sans allocation ni libération. |
| Hôte VST3 et verrou | 5/5 et 3/3 |
| TENSOR | T1 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 |
| CPU | T2 et T3 PASS sur 32 cas et 8 remplacements, signaux identiques. Deux refus attendus du témoin CPU-NEG-01. Aucune reprise ni série non concluante. |

[Registre des deux passages](../TENSOR/PASSAGES-MAC/REGISTRE.md) · [CPU](../TENSOR/PASSAGES-MAC/59f7a9c7-1/cpu.txt) · [Empreintes du commit mesuré](../TENSOR/PASSAGES-MAC/59f7a9c7-1/empreintes.txt)

- 21 h 35 min 36 s, 28ab0c57-1, REFUS, 1 146 s. SHA-256 de l’archive locale `46e6b9ac2a8474e92a191849ac06350def36d73571535c38bf5b3e8df8cb3931`.
- 22 h 11 min 37 s, 59f7a9c7-1, CONFORME, 1 156 s. SHA-256 de l’archive locale `2318feb5f2d2220651411f85d88121a826e09754c11ae3c9bf649606a0c3c748`.

Archives brutes conservées sur le Mac. Dans les deux copies destinées au dépôt, le chemin personnel de RP-LANG-01 est masqué et les espaces de fin de ligne sont retirés comme en A1.

## Décision de 21 h 22 · noms et anneaux

[Accord du propriétaire](CONSIGNE-CODEX-U1-A2.md#L146), déclaré avant mesure dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Les douze commandes WAVETABLE réservent au nom et à son fond une bande calculée d’après le troisième anneau, dès le premier anneau. Aucun changement de cadre, centre, cadran, prise, espacement ou valeur. X et Y gardent 100 px. Les noms au-dessus des cadrans seront signalés au plan de chaque page A3 à A7. Aucune de ces pages n’est commencée.

| Mesure à 1 440 × 900 | Avant | Après |
|---|---|---|
| Bas de la zone du nom X et Y | 26 px | 17 px, troisième point centré à 19 px |
| Z, COARSE, FINE, LVL | 26 px | 14 px, point à 16 px |
| DEPTH et SHAPE de A et B, PHASE, CHAR | 22 px | 10 px, point à 12 px |
| Centres de points masqués ou altérés à midi, ×4 | 31 sur 36 | 0 sur 36 |
| Croisements, troncatures et déplacements sur les douze commandes | Défauts illustrés dans la reprise précédente | 0, 0 et 0 |

- **MO-RING-GAP-01** garde le verdict global FAIL. Pour les douze commandes migrées, (c) et (d) lisent la vraie bande haute. Le relevé parallèle avec la formule historique sous les boutons conserve 150 anomalies de nom et 95 traversées sur 206 boutons. Avec la bande réelle, 138 et 90 subsistent hors WAVETABLE, ainsi que 88 débordements. Premier cas OP1 LEVEL. Espacement minimal 2,40 px, DEC 2 247 pixels de texte et aucun contact. Les 36 prises à midi, glissements et annulations sont vérifiés dans le banc.
- **MO-POL-01 PASS** sur 16 images, pire erreur 0,64 px pour 1 px admis. **DAY_MOD_RINGS PASS** sur 81 contrôles. Témoin complémentaire X/Y/Z, 96 cas, 144 prises, 1 154 contrôles réussis. Son premier essai temporaire a signalé 96 erreurs en retenant le doublon de l’Inspector. Après déclaration, ciblage par parent WAVETABLE, journal identique à celui de 19 h 44.
- **Recalage de légendes, règle de 19 h 12.** Sur TUNE & LEVEL, BEFORE et AFTER commençaient à x = 1 122, sous le sélecteur finissant à 1 182. Le recouvrement passe de 60 à 0 px en réutilisant la seconde ligne 24 px plus bas quand la place manque. 48 paires vérifiées sur les images de TRANSFORM et TUNE & LEVEL. Aucune zone de clic déplacée. L’aide validée « Fondu » est reliée aux cellules participant au mélange, hors repères BASE et EFF.
- **Préparation de U1-GEO-01.** Le premier prototype hors dépôt lisait l’autorisation des barres de défilement dans JUCE. Vérification finale sur les deux composants effectivement visibles et les deux possibilités de défilement, quatre réponses négatives aux trois vues de référence. Les 352 demandes de taille et les 72 dispositions passent.

## Traçabilité de l’envoi

- [47 fichiers du candidat](https://github.com/Labtechno/SUBDESTRUCKT/commit/28ab0c5754af096b3eb94b80aa76c79e172ecd16). Produit limité à `ui/`, pages et affichages dans `ui/u1/`, raccord dans `SoundDesignV2.cpp`, minimum dans `MainEditor.cpp`, composants partagés, aides et tables. [Bulles validées](U1-A2-BULLES.md), [lexique](U1-LEXIQUE-EN.md), [ajouts](U1-LABEL-ADDITIONS.csv), registres, témoins, générateur de libellés et décompte du passage Mac. `source/` et `plugin/` identiques à `1676f801`. Aucun changement de `tests/known_failures.txt` ou de seuil.
- Le détail chronologique ci-dessous conserve les corrections et premiers échecs. Aides de TENSOR conservées à l’octet près, 4 436 compositions, 34 références de WAVETABLE atteintes en français et anglais. Une seule substitution de texte après 21 h 01, W022. P1-APPLY exige ensemble Z CHAIN et ACTUAL ENGINE ORDER au dessin de TRANSFORM, 184 applications et 240 retraits sur 424, zéro absence et zéro non-application. Les quatre indicateurs CD-08 de TEL-CD passent.
- Préparations historiques déclarées de TEL-CD et W022 (hébergement), FD-FILTER (boutons visibles), NX-08 (PROCESS), PRE-DIRTY-01 (premier réglage éditable dans sa vue), MO-RING-GAP-01 (trois vues). Comportements rétablis dans l’interface, grisé des axes OFF, aide de banque désactivée et extrémités des anneaux. Les quatre contrôles R2-M élargis portent sur WAVETABLE et les anciens parcours restent exigés ailleurs. Les 56 comparaisons communes A1/A2 sont conservées séparément.
- **CROSS_LEVER** a d’abord échoué à la fermeture d’un menu, un contrôle sur 456. Ce premier FAIL reste au bilan malgré les trois exécutions suivantes à 456/456. Ce banc ciblé est distinct du lanceur Mac.


## T5-HELP-01 · correction après le premier passage

L’[essai de 28ab0c57](../TENSOR/PASSAGES-MAC/28ab0c57-1/resultats.txt) reste refusé. T5 réussissait 27 contrôles sur 28 et U1 20 sur 20. La seule différence défavorable avec A1 était le total des fiches dans `tests/t5/Editor.cpp`, ligne 606. La ligne 773 remontait le même échec de `corpus()`. Le contrôle attendait `help::texts().size() == 979 + all.size() + 1`. Les 34 fiches nouvelles, toutes après `tensor.enabled`, portent le total de 1 075 à 1 109. Dans les 1 075 premières, seule la ligne 104 du fichier de textes, W019, change en place. Elle ne modifie pas le compte.

Application de la règle de 18 h 48, déclarée avant mesure dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Le contrôle exige toujours 95 références T5, un premier groupe de 1 075 fiches et l’interrupteur TENSOR à sa place. Il vérifie séparément les 34 références ordonnées, leur résolution, les noms et phrases FR et EN et la fin exacte du tableau. La restitution des anciens fichiers et les empreintes des deux versions restent vérifiées par T5B-HELP-01. Le banc ciblé t5_ui réussit ses 24 contrôles. Seuls ce test et sa déclaration diffèrent du candidat 28ab0c57 dans le commit mesuré 59f7a9c7.

## Temps de dessin de WAVETABLE

Le 95e centile le plus élevé en mouvement est de 19,824 ms sur TUNE & LEVEL avec 64 liaisons à ×2. Limite stricte de 33,33 ms. Six séries de 60 rafraîchissements stables sans invalidation inutile. Trois dessins de chauffe puis 30 mesures par série sur banque 64 × 16. La capacité est calculée sur la médiane. La cadence réelle dans Reason reste à observer. Le tampon de dessin occupe 4 414 400 octets à ×1 et 17 657 600 à ×2, hors autres allocations du processus.

| Vue | Liaisons | Échelle | État | Médiane (ms) | p95 (ms) | Max (ms) | Capacité (Hz) |
|---|---:|---:|---|---:|---:|---:|---:|
| W1 | 1 | ×1 | repos | 7,683 | 7,907 | 8,038 | 130,2 |
| W1 | 1 | ×1 | animé | 7,764 | 8,346 | 8,385 | 128,8 |
| W1 | 1 | ×2 | repos | 18,592 | 18,879 | 18,940 | 53,8 |
| W1 | 1 | ×2 | animé | 18,027 | 18,595 | 18,623 | 55,5 |
| W2 | 1 | ×1 | repos | 8,446 | 8,531 | 8,539 | 118,4 |
| W2 | 1 | ×1 | animé | 8,566 | 8,682 | 8,752 | 116,7 |
| W2 | 1 | ×2 | repos | 17,976 | 18,174 | 18,214 | 55,6 |
| W2 | 1 | ×2 | animé | 18,208 | 18,578 | 18,674 | 54,9 |
| W3 | 1 | ×1 | repos | 8,511 | 8,943 | 8,977 | 117,5 |
| W3 | 1 | ×1 | animé | 8,411 | 9,829 | 9,837 | 118,9 |
| W3 | 1 | ×2 | repos | 15,457 | 15,642 | 15,897 | 64,7 |
| W3 | 1 | ×2 | animé | 17,958 | 19,798 | 19,848 | 55,7 |
| W1 | 64 | ×1 | repos | 7,839 | 7,966 | 7,986 | 127,6 |
| W1 | 64 | ×1 | animé | 7,817 | 8,314 | 8,333 | 127,9 |
| W1 | 64 | ×2 | repos | 18,642 | 18,930 | 19,002 | 53,6 |
| W1 | 64 | ×2 | animé | 18,302 | 18,849 | 18,875 | 54,6 |
| W2 | 64 | ×1 | repos | 8,487 | 8,650 | 8,689 | 117,8 |
| W2 | 64 | ×1 | animé | 8,541 | 8,647 | 8,828 | 117,1 |
| W2 | 64 | ×2 | repos | 18,144 | 19,471 | 19,673 | 55,1 |
| W2 | 64 | ×2 | animé | 18,216 | 19,670 | 20,460 | 54,9 |
| W3 | 64 | ×1 | repos | 6,567 | 6,824 | 7,028 | 152,3 |
| W3 | 64 | ×1 | animé | 8,461 | 9,679 | 9,707 | 118,2 |
| W3 | 64 | ×2 | repos | 15,828 | 16,432 | 16,515 | 63,2 |
| W3 | 64 | ×2 | animé | 18,055 | 19,824 | 19,882 | 55,4 |

<details>
<summary>48 fichiers des deux commits avant le rapport et les relevés</summary>

```text
docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv
docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv
docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv
docs/REFONTE-UI/U1-A2-BULLES.md
docs/REFONTE-UI/U1-LABEL-ADDITIONS.csv
docs/REFONTE-UI/U1-LEXIQUE-EN.md
docs/REMISE-EN-ORDRE-CI.md
docs/REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv
docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv
tests/expected_results.txt
tests/t5/Editor.cpp
tests/t5b/Editor.cpp
tests/wrapper/B204Tests.cpp
tests/wrapper/B205Tests.cpp
tests/wrapper/B206Tests.cpp
tests/wrapper/CoverageTests.cpp
tests/wrapper/CrossLeverTests.h
tests/wrapper/DaWorkflowTests.h
tests/wrapper/GestureTests.cpp
tests/wrapper/NeuralCellTests.cpp
tests/wrapper/OffKnobLockTests.h
tests/wrapper/R2B2Tests.cpp
tests/wrapper/R2DTests.cpp
tests/wrapper/R2F03aTests.cpp
tests/wrapper/R2GTests.cpp
tests/wrapper/R2ITests.cpp
tests/wrapper/R2MTests.cpp
tests/wrapper/R2OTests.cpp
tests/wrapper/R2PTests.cpp
tests/wrapper/U1Tests.h
tests/wrapper/Ui04Tests.cpp
tests/wrapper/WrapperTests.cpp
tests/wrapper/WtAxisOffTests.h
tools/gen_ui_labels.py
tools/passage-mac/passage-mac.sh
ui/Components.cpp
ui/Components.h
ui/HelpBubbles.cpp
ui/HelpBubbles.h
ui/MainEditor.cpp
ui/SoundDesignV2.cpp
ui/r2/ComponentIds.inc
ui/r2/HelpLines.inc
ui/r2/HelpTexts.inc
ui/r2/Labels.inc
ui/u1/Components.inc
ui/u1/Displays.inc
ui/u1/Wavetable.inc
```

</details>

## Essai à faire par le propriétaire dans Reason

Après publication, fermer Reason et coller cette commande dans Terminal.

```sh
cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && unset SBD_ONLY && tools/local-build/build_local_macos.sh --juce-licence=starter --commit=59f7a9c73c6a594323f631d50c170adbd2a4da0f
```

Prévoir 30 à 60 minutes sur une copie. Parcourir TABLE & POSITION, TRANSFORM et TUNE & LEVEL avec une banque simple puis dense. Vérifier les positions à la souris, le réglage fin sur X et Y et les trois modes d’affichage. Écouter la même séquence avant et après, enregistrer puis relire une automation, annuler, rétablir et rouvrir la copie.

Aucune réponse recueillie à ce stade. En cas de « Non », noter le réglage, son état et le geste pour reproduire l’écart.

| Question W du plan | Oui | Non | À revoir ou réécouter |
|---|---|---|---|
| Les yeux du poulpe suivent-ils précisément le réglage ? | ☐ | ☐ | ☐ |
| Le point joué et la traînée sont-ils lisibles ? | ☐ | ☐ | ☐ |
| L’ordre de Z est-il compréhensible ? | ☐ | ☐ | ☐ |

<details>
<summary>Historique des étapes précédentes, avec les mesures avant correction et les arrêts successifs</summary>

Les demandes et statuts ci-dessous correspondent aux dates de chaque étape. Le bilan en tête fait foi.

# A2 · WAVETABLE · Rapport d’étape du 18 décembre 2026

**P1-APPLY et TEL-CD passent. L’envoi A2 reste arrêté car les noms de WAVETABLE masquent des points de modulation et le contrôle historique cherche ces noms du mauvais côté des boutons.**

Branche `feature/arch-g4-full-development`. `git pull --rebase --autostash` de `460d26b8` à `208da3e45843945d8b4b2f7339658bd3d9bc91dd`. Consigne et journal intégrés, travail local réappliqué. Aucun commit A2, aucun envoi, aucune installation. Arbres `source/` et `plugin/` identiques à `1676f801`. Seuils et `tests/known_failures.txt` intacts. Le contrôle des différences Git passe.

## Décision de 21 h 01 · W022

Déclarations préalables dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Une seule correspondance de texte adaptée sur cette reprise, [W022](U1-PLAN/INVENTAIRE.md#L90). Dans [Wavetable.inc](../../ui/u1/Wavetable.inc#L646), le peintre signale les deux textes au moment du dessin, sans modifier leur rendu. Dans [testB204Application](../../tests/wrapper/B204Tests.cpp#L320), une trace distincte par rendu impose ensemble `Z CHAIN` et `ACTUAL ENGINE ORDER` pour la seule occurrence historique `sound.wtz.order`. Le catalogue A1 est conservé. Un titre vu dans une autre image ne peut pas compléter la paire.

Premier contrôle, trois titres incomplets sur trois. Sans hôte, la banque n’était pas disponible pour ce dessin. Préparation déclarée selon l’accord de 20 h 21, montage temporaire dans TestHost pour chaque visite de TRANSFORM, puis détachement. Deuxième contrôle, **3 paires complètes sur 3**. Même relevé dans les deux parcours du wrapper.

| B204 refait en entier | Verdict | Détail |
|---|---|---|
| P1-APPLY | PASS | 424 occurrences, 184 appliquées et 240 retirées. Zéro absence, zéro non-application, zéro retrait réapparu. Aucun nom hôte ou identifiant modifié sur 782. |
| Z-NAMES | PASS | 18 noms, 52 relevés, zéro troncature. |
| B204-APPLY | FAIL historique | Sur les 3 288 entrées, 3 absences contre 4 en A1, 17 non appliquées comme en A1, 44 hors table contre 46. Premiers cas ENVELOPES, CHAR M et CURVE. |
| M1-APPLY | FAIL historique | Même proposition manquante sur Preset library. 166 littéraux français signalés contre 171 en A1. |

**B2-06 refait en entier, 6 PASS sur 6.** TEL-INV, TEL-AVAIL, TEL-SRC, TEL-STATES, TEL-PEAK et TEL-CD. Les quatre indicateurs CD-08 valent 1, ordre fixe, même domaine dans les deux sens, provenance de l’ordre par les paramètres et avertissement SPECTRAL.

## Parcours locaux sur le Mac

Ces deux exécutions du wrapper précèdent la dernière correction du parcours de MO-RING-GAP-01. Elles ne constituent pas le passage Mac de livraison.

| Exécution | Interface historique sur 340 | U1 à part |
|---|---|---|
| [A1, 65164c73-1](../TENSOR/PASSAGES-MAC/65164c73-1/resultats.txt) | 320 PASS, 20 FAIL | 6 PASS |
| Premier parcours A2 | 316 PASS, 24 FAIL | 6 PASS |
| Deuxième parcours A2 | 320 PASS, 20 FAIL, mêmes identifiants qu’en A1 | 6 PASS |

Les 20 FAIL du wrapper incluent AUT-02 et les 19 du § G. Les autres sont B204-APPLY, BAR-R1, BL-COST-01, ENG-TEXT, HUD-CTX, M1-APPLY, MICRO-COLON, MO-RING-GAP-01, MX-COST-01, MX-LAY-01, MX-SYNC-01, RG-FLOW, RI-HOLD-02, RI-HOLD-05, RP-GEST-01, RP-TXT-01, S-COST-01, TRK-G et UI04-CLIP. Les deux sorties brutes du wrapper sont en échec. Aucun échec reclassé.

- **U1-NOM-01, ETAT-01, VIE-01, VIE-02, SON-01 et RT-01** passent. 23 états, 12 parcours, 24 comparaisons stéréo et latence identiques, 22 056 blocs sans allocation ni libération. Empreinte `a2a0e6ea56c573e84b3d0b919bd8e4a1dda89d37f157b990f7e6b9773b1f3d5a`. Les contrôles spécifiques A2 restent à terminer.
- **Couverture.** Recensement A1/A2 et neuf familles déclarées dans le [registre des dénominateurs](../REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv). Tailles J2 consignées au [registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv). Dans `Ui04Tests.cpp`, 20 484 + 2 visites × 8 commandes Inspector = 20 500, plus 1 424 TENSOR. COV-R1 PASS. Avec UI04, 8 PASS et 1 FAIL. 782 paramètres atteints puis édités, 2 090 états, 1 008 visites sans écriture. UI04-CLIP relève 237 troncatures, 0 sortie et 26 chevauchements contre 646, 68 et 36. Premiers cas LFO 1 et AMP.
- **Gestes.** 28 PASS sur 29. TRK-G signale 9 textes tronqués contre 18, 108 hauteurs de 8 px pour 18 demandés et 36 cas hors gabarit R1 pour CLAMP et HARD. Le contrôle des textes de la nouvelle page passe sur les 72 configurations déjà relevées. Aucun motif absent. Le premier échec de CROSS_LEVER reste au bilan, une fermeture de menu sur 456, puis trois passages à 456/456. Le signaler au passage complet.

## Quatre écarts du premier parcours résolus

Préparations déclarées avant nouvelle mesure, règle de 20 h 21. Les trois contrôles suivants gardent leurs comparaisons et leurs seuils.

- `R2F03aTests.cpp`, FD-FILTER. La rangée masquée gardait 241 × 28 en A1 et mesurait 0 × 0 en A2. Cliquer sur les boutons visibles ALL, CONNECTED, FREE, LOOPS quand la rangée est masquée. PASS, 16 emplacements FM et 39 CROSS, aucune écriture.
- `B205Tests.cpp`, NX-08. Ouvrir PROCESS avant la recherche de la piste et d’ARM, car la première piste se trouve maintenant sur WAVETABLE. PASS, 16 cas aux deux zooms, zéro écart.
- `R2OTests.cpp`, PRE-DIRTY-01. Le premier preset verrouille X. Présenter chaque candidat dans sa vue, X, LEVEL, puis OP1 RATIO si nécessaire, et rester sur le premier éditable. PASS, sept presets, renvois identiques ou différents et modification au geste de 30 px.

**Rétablissement dans `ui/Components.cpp` selon les décisions de 19 h 12 et 19 h 32.** Sur X et Y, le fond du nom se terminait à y = 28 px sur le cadran réduit, contre 25 px sur la zone du nom. Replacer ce fond et tracer les anneaux par-dessus les graduations avec la géométrie des prises. Diamètre fixe 100 px, centre et cadre inchangés. MO-POL-01 intact, 2 images sur 16 hors tolérance avant, zéro après. Pire écart de 10,29 à 0,64 px pour 1 px admis. Quatre clics, quatre menus et huit mesures Effective passent. DAY_MOD_RINGS entier, 81 contrôles, zéro échec. Ces essais ne couvrent pas les trois points superposés à midi sur chaque commande.

## Arrêt · MO-RING-GAP-01

Le parcours par onglet ne retrouvait que 196 boutons. Après déclaration, [testRingGap](../../tests/wrapper/R2OTests.cpp#L4736) visite aussi TRANSFORM et TUNE & LEVEL. Le contrôle ciblé retrouve les 206 boutons, dont 12 WAVETABLE. Seul le parcours a changé.

| Mesure brute | A1 | A2 avec les trois vues |
|---|---|---|
| Espacement sous 1,5 px | 0 | 0, minimum 2,40 px |
| Débordements du cadre | 93 | 88, dont 0 sur WAVETABLE |
| Anomalies de nom (c) | 150 | 150, dont 12 sur WAVETABLE |
| Traversées signalées (d) | 91 | 95, dont 5 sur WAVETABLE |
| Pixels DEC au contact | 0 | 0 sur 2 247 |

**Deux problèmes distincts.** Le contrôle (c) impose un nom sous le cadran, avec `nexusLabelArea(..., true)`, et (d) réutilise ce rectangle. Pour DEPTH, il examine y = 56 à 73 et la valeur commence à 64. La vraie zone du nom est à y = 3 à 22. Pour X, y = 124 à 145 contre 3 à 26 en réalité. Les cinq traversées calculées concernent DEPTH et SHAPE de A et B et PHASE, contre COARSE seul en A1. Le nombre de traversées est informatif. Le contrôle (c) participe au verdict. Ni la préparation ni une correspondance de texte ne peuvent corriger cette comparaison.

**Le défaut visible est réel.** Copie de diagnostic séparée, 1 440 × 900, rendu ×4, trois sources Macro, base normalisée 0,25 et profondeur +0,25. Les trois points arrivent à midi. Sur 36 centres examinés, 5 ont la couleur de modulation attendue et 31 une autre couleur. La lettre Y recouvre le troisième point à y = 19. Sur X, le trait touche le nom. Sur Z actif, les trois points à y = 24, 20 et 16 sont masqués. La marge latérale minimale de Z est positive, +0,25 px, celle de X et Y vaut +0,75 px. Les anneaux restent dans le cadre. Sur les petits boutons DEPTH, SHAPE, PHASE et CHAR, le troisième point à y = 12 tombe dans le fond du nom. Les captures des douze commandes et le relevé pixel par pixel sont conservés localement. Aucun de ces relevés ne remplace le verdict du banc.

**Proposition à relire.** Pour les douze commandes WAVETABLE seulement, garder le relevé historique séparément et adapter (c) et (d) à la position réellement peinte du nom au-dessus, avec sa police et le tracé des trois anneaux. Exiger zéro collision, zéro point masqué à midi et aucune troncature. Conserver les 206 boutons, tous les témoins non migrés, DEC, les espacements et les seuils. Dans `ui/`, réserver une bande haute au texte et à son fond pour dégager les trois points, sans déplacer les cadrans, prises, cadres ni valeurs. Garder X/Y à 100 px. Arrêt si le dégagement exige une modification du dessin ou des prises. Refaire MO-RING-GAP-01, MO-POL-01, DAY_MOD_RINGS, les prises et le parcours complet. Cette adaptation de comparaison attend l’accord du propriétaire.

Preuves privées dans `outputs/A2-2101/` du dossier de travail, notamment `control-W022host.log`, `control-full2101.log`, `control-full2101b.log`, `day-pol.log`, `gap.log`, `gapActive.log` et `active-wt.*.png`. Aucun passage Mac officiel lancé, aucune commande d’installation A2 à ce stade.

## Archive · situation avant l’accord de 21 h 01

**Les six contrôles B2-06 passent. P1-APPLY s’arrête sur l’ancien titre de la chaîne de Z, que la maquette W022 a remplacé par deux textes.**

Branche `feature/arch-g4-full-development`, synchronisée de `6ce6b543` à `460d26b8afd0eb6d6e0c5d9a6623255056c8cd23` par `git pull --rebase --autostash`. Les deux documents de Claude ont été intégrés et les travaux locaux réappliqués. Aucun commit A2, envoi ni installation. Arbres `source/` et `plugin/` identiques à `1676f801`. Aucun changement de `tests/known_failures.txt` ni de seuil. `git diff --check` propre.

## Décision de 20 h 21 · préparation du banc

Déclaration préalable dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Seule correction d’hébergement de cette reprise, dans [testB206Telemetry](../../tests/wrapper/B206Tests.cpp#L779). Sept lignes ajoutées pendant CD-08. Créer le même type de TestHost que TEL-AVAIL, le dimensionner, le rendre visible, le monter et y attacher l’éditeur. Détacher l’éditeur et retirer l’hôte à la fin. Les deux vérifications de visibilité, les comparaisons, les assertions et le produit restent tels quels pour cette correction.

B2-06 refait en entier sur le Mac. **6 PASS sur 6**. TEL-INV, TEL-AVAIL, TEL-SRC, TEL-STATES, TEL-PEAK et TEL-CD. Les quatre indicateurs de CD-08 passent chacun de 0 à 1, ordre fixe, même domaine dans les deux sens, provenance par les paramètres et avertissement SPECTRAL conditionnel. Le premier FAIL est archivé ci-dessous.

## Autres contrôles ciblés du plan

Au total sur cette reprise, **19 verdicts historiques, 14 PASS et 5 FAIL**. Quatre identifiants déjà en échec au passage [65164c73-1](../TENSOR/PASSAGES-MAC/65164c73-1/resultats.txt), un échec nouveau. Le détail de B204-APPLY change aussi. Ces mesures ont été faites par groupes au fil des travaux, avant tout passage complet.

- `GestureTests.cpp` — SD-RESIZE PASS. Ancien essai isolé en pile conservé. Ajout du glissement de 1 920 × 1 200 à 1 440 × 900 et retour sur le même objet et le même parent. Un début, une fin, zéro geste ouvert, valeur modifiée et une annulation dans chacun des deux essais.
- `R2OTests.cpp` — tailles J2. MX-NAV-01 PASS, six clics, MX-NET-01 PASS, 128 libellés, MM4-05 PASS. MX-LAY-01 FAIL, 24 cas, mêmes 168 en-têtes coupés, 168 sorties de plaque et 12 cas inatteignables qu’en A1. Aucun réseau sous 240 × 180. La refonte MATRIX relève d’A7.
- `R2GTests.cpp` — troisième taille de production à 1 920 × 1 200, maquette étroite isolée conservée. RG-COST-P PASS sur six mesures. RG-FLOW FAIL, 18 écarts comme en A1, premier panneau de 1 114 × 160 au lieu de 1 114 × 124. PROCESS relève d’A5.
- `U1-LABEL-ADDITIONS.csv`, `tools/gen_ui_labels.py`, `ui/r2/Labels.inc`, `ui/r2/ComponentIds.inc`, `ui/Components.h`, `ui/SoundDesignV2.cpp` et `ui/u1/Components.inc` — titres des deux pages issues d’ENGINES et des six choix locaux, distinction des commandes à crans et des listes. Ajout seul. Génération reproduite à l’octet près.
- `R2B2Tests.cpp` — ID-UNIQ et LBL-TABLE PASS. 782 paramètres, 143 + 8 identifiants, 3 188 + 100 occurrences, 641 + 63 options. Empreintes historiques conservées, ajouts vérifiés séparément.
- `B204Tests.cpp`, `testB204Application` — adaptations de correspondances du § I déclarées avant mesure. L’ancien sélecteur MicroChoice vérifie séparément les alias d’origine. La page montée vérifie **100/100** ajouts, 29 commandes, 63 choix, huit titres. Z-NAMES PASS, 18 noms, 52 relevés de sélecteurs, zéro troncature. 735 paramètres son, 47 TENSOR, 300 états TENSOR, zéro écart TENSOR. M1-APPLY FAIL historique, même proposition absente et 166 littéraux français signalés contre 171. B204-APPLY FAIL, quatre absences, 17 non appliqués et 44 hors table contre 46. L’absence ENGINES est résolue par WAVETABLE et FM, celle de W022 apparaît. Les trois autres absences sont ENVELOPES, CURVE et ON.

**U1 à part.** Précontrôle de U1-GEO-01 hors dépôt, 352 demandes de redimensionnement conformes sur les quatre espaces, quatre zooms et deux états d’Inspector. Les 72 configurations WAVETABLE passent `textFits()`. Aucun nouveau verdict U1 définitif compté. Journaux privés dans `outputs/A2-2021/`, dont `control-B206host.log`, `control-B20421.log` et `page1-100.png`. Conserver au passage complet le premier FAIL de CROSS_LEVER, fermeture du menu, 1 sur 456, même après les passages à 456/456.

## Arrêt · P1-APPLY · W022

Le [catalogue](../../ui/r2/Labels.inc#L2136) contient toujours `sound.wtz.order` et **EFFECTIVE Z ORDER**. Le [contrôle](../../tests/wrapper/B204Tests.cpp#L500) recherche cette paire exacte dans les libellés demandés ou montés. A1 donnait 184 appliquées et 240 retirées. A2 donne 183 appliquées, 240 retirées et une absente sur 424. Aucun autre écart P1.

La correspondance [W022 de l’inventaire](U1-PLAN/INVENTAIRE.md#L90) donne **Z CHAIN** et **ACTUAL ENGINE ORDER**. Le [dessin de TRANSFORM](../../ui/u1/Wavetable.inc#L646) peint ces deux chaînes directement, aux lignes 646 et 650. La capture à 100 % les montre. J’ai omis de relier cette occurrence historique à ses deux successeurs dans le contrôle. Un changement d’hôte ou de parcours ne suffirait pas. Rétablir le titre visible d’A1 contredirait la maquette.

**Décision demandée.** Déclarer avant mesure une correspondance limitée à W022. Faire relever les deux textes au moment où TRANSFORM les dessine, avec deux références distinctes. Dans `testB204Application`, exiger les deux textes exacts ensemble pour la seule occurrence historique `sound.wtz.order`. Maintenir le catalogue A1, les 424 occurrences P1, les 240 retraits, zéro absence et zéro non-application. Aucun changement de rendu, geste, son ou seuil. Refaire B204 en entier et vérifier TEL-CD. Cette correction n’est pas appliquée.

Passage Mac complet non lancé. Aucun SHA A2 installable. Le rapport antérieur reste ci-dessous pour la traçabilité.

## Archive · situation avant l’accord de 20 h 21

**Les quatre contrôles R2-M passent et les 56 mesures restent identiques. TEL-CD échoue car mon banc lit l’ordre de Z sans avoir affiché l’éditeur.**

Branche `feature/arch-g4-full-development`, synchronisée de `011a11e7` à `6ce6b543fa31c90415e11b4311aa22fb836382b6` par `git pull --rebase --autostash`. Modifications A2 locales, aucun commit A2, aucun envoi, aucune installation. Les deux arbres `source/` et `plugin/` sont identiques à `1676f801`. Aucun changement de `tests/known_failures.txt` ni de seuil.

## Décision de 20 h 01 · contrôles page par page

Découpage inscrit dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) avant mesure. Dans `tests/wrapper/R2MTests.cpp`, les trois sélections WAVETABLE passent les contrôles élargis. Pour les autres pages, maintien du parcours exact d’A1, y compris les petites tailles de RM-LAY-02, sans retirer le critère correspondant. Aucun FAIL admis. Le fichier des retraits a été rectifié en conséquence.

| Contrôles historiques ciblés sur Mac | Résultat |
|---|---|
| R2-M et parcours associés | 14 PASS sur 14 verdicts RESULT. RM-LAY-01 et RM-LAY-02 passent chacun 14 cas. RM-TAB-01 retrouve les six pages, une rangée générale et deux locales. RM-COST-01 donne zéro repeint au repos sur chacun des six parcours en 60 rafraîchissements. |
| Référence séparée, hors verdict | 56 relevés sur 56 identiques à A1, aucune aggravation. Les défauts de PROCESS, MODULATION et MATRIX décrits dans l’archive restent à résoudre aux envois A5, A6 et A7. Ajouter les contrôles stricts de chaque page avant sa mesure, dès A3 pour FM et A4 pour CROSS. |
| R2-P | 4 PASS sur 6. RP-FIT-01, RP-LANG-01, RP-TOPO-01 et RP-OFF-01 passent. RP-TXT-01 et RP-GEST-01 reproduisent deux FAIL historiques d’A1. Détail ci-dessous. |
| B2-06 | 5 PASS sur 6. TEL-INV, TEL-SRC, TEL-AVAIL, TEL-STATES et TEL-PEAK passent. TEL-CD en échec, diagnostic ci-dessous. |

**U1 compté à part.** Aucun verdict U1 supplémentaire sur cette reprise. Les mesures comparatives ne sont pas ajoutées au bilan U1. Passage Mac complet en attente. Conserver au bilan du passage le premier échec de CROSS_LEVER (fermeture du menu, 1 sur 456) même après les exécutions réussies à 456/456.

## Aides · application des règles de 18 h 48 et 19 h 32

- `tests/wrapper/R2PTests.cpp` — premier RP-FIT-01 en échec sur l’effectif. Les 4 300 compositions précédentes sont toujours exigées, les 34 références validées donnent 136 compositions de plus. Après déclaration et adaptation, 4 436 sur 4 436, zéro texte hors bulle, zéro largeur au-delà de 360 px. RP-TXT-01 vérifie séparément les neuf occurrences des trois titres seuls, leur absence de phrase et les gestes FR/EN exacts. Zéro sonde non traduite après cette vérification.
- `ui/u1/Wavetable.inc` — rétablissement de l’infobulle de banque d’A1 quand les aides sont désactivées, y compris sur le libellé enfant. RP-OFF-01 inchangé.
- RP-TXT-01 conserve l’écart de table `ui.bar.presets`, les 44 commandes sans bulle et l’écart d’effectif de 24. Les 70 sondes supplémentaires portent le total de 2 151 à 2 221. RP-GEST-01 conserve l’écart du glissement d’un point d’enveloppe. Aucune exclusion de ces écarts.

## Arrêt · TEL-CD, accès à l’ordre de Z

L’adaptation prévue de `tests/wrapper/B206Tests.cpp` rejoint TRANSFORM et vérifie les phrases approuvées, les deux sens de ORDER, la provenance et l’avertissement SPECTRAL. `ui/u1/Wavetable.inc` expose la provenance et la description de l’afficheur. L’inventaire B2-06 ajoute deux lectures aux 91 historiques, protégées. TEL-INV relève 93 paires dans 15 fichiers, zéro orpheline. TEL-SRC relève 91 occurrences et aucune source vide.

Le premier TEL-CD passe CD-03, 04, 06 et 07. Les quatre indicateurs de CD-08 valent zéro. Dans une copie de diagnostic hors dépôt, j’ai seulement tracé les données du banc. Pour les trois couples essayés (1/2, 2/3, 4/2), le composant est trouvé et sa provenance est renseignée. Les trois traces donnent `visible=1 editor=1 showing=0 root=0 peer=0` et une description vide.

Le [banc](../../tests/wrapper/B206Tests.cpp#L106) crée l’éditeur sans hôte. Ma lecture aux lignes 791 et 804 exige `isShowing()`. JUCE 9.0.6 renvoie faux quand la racine n’a pas de fenêtre hôte. Le [rafraîchissement](../../ui/u1/Wavetable.inc#L141) s’arrête alors avant la description de la ligne 209. L’échec établit un défaut de préparation du banc. L’ordre affiché reste à éprouver.

**Décision demandée selon la règle de 19 h 32.** Dans `testB206Telemetry` uniquement, héberger l’éditeur pendant CD-08 dans le `TestHost` déjà employé par TEL-AVAIL, puis le détacher. Garder les deux exigences de visibilité, toutes les comparaisons, le produit et les seuils inchangés. Déclarer avant mesure et refaire B2-06 en entier. Cette correction n’est pas appliquée.

Journaux privés dans le dossier de travail `outputs/A2-2001/`, dont `s01-R2M.log`, `m5-page-cost.csv`, `mesures-56.txt`, les deux passages R2-P, `control-B206.log` et `control-B206diag.log`. Aucun SHA A2 installable à ce stade.

## Archive · situation avant la décision de 20 h 01

**X et Y sont conformes à 100 px fixes. Z ne déborde pas. Quatre contrôles R2-M échouent sur des cas également reproduits sur A1, hors WAVETABLE.**

Branche `feature/arch-g4-full-development`, synchronisée de `fdc0a192` à `011a11e75f4c4726de4a60d0c1bb109b01d29bc7` par `git pull --rebase --autostash`. Les travaux A2 sont locaux. Aucun commit A2, envoi ni installation.

## Décision de 19 h 44 · axes de WAVETABLE

- [Géométrie commune](../../ui/Components.cpp#L475) dans `ui/Components.cpp`, déclaration dans `ui/Components.h`. X et Y de TABLE & POSITION gardent 100 px avec 0, 1, 2 et 3 anneaux. Le dessin et les prises utilisent la même boîte. Cadre, centre, valeur, focus, gestes et espacement conservés. Le changement de diamètre voulu remplace l’objectif précédent d’identité des captures actives de X et Y.
- **DAY_MOD_RINGS passe intégralement, 81/81**. À 1 440 × 900 et 100 %, cadre 124 × 162 et centre (62, 79) inchangés. La boîte passe de (9, 26, 106, 106) à (12, 29, 100, 100). La marge latérale mesurée de l’arc passe de −1,80 à +1,20 px. Écarts entre coque et point de 1,55 px et entre points de 1,50 px. `ModRingDayTests.h` et ses seuils sont inchangés.
- **Mesures complémentaires hors dépôt** à 1 440 × 900, quatre zooms, Inspector ouvert et fermé. Trois axes × quatre nombres d’anneaux × huit configurations donnent 96 cas. 144 prises, glissements et annulations, points vérifiés en couleur à 4×. 1 154 vérifications, zéro échec. La marge latérale minimale de l’arc tenu est de +0,70 px sur X/Y et de +0,20 px sur Z. Z garde ses dimensions d’origine. Les 4 captures de Z et les 16 de PERFORMANCE sont identiques octet pour octet à celles de 19 h 32. Le premier relevé temporaire sélectionnait aussi la copie des commandes dans l’Inspector, d’où 96 erreurs de géométrie. Le relevé final cible les enfants de la vue SOUND DESIGN. Aucun changement de produit ni de banc historique pour ce ciblage.
- **Autres bancs historiques ciblés** — WT-AXIS-OFF 163/163, OFF-KNOB-LOCK 136/136, CROSS_OFF 185/185, PRESET_BROWSER 129/129, RANDOM_TOOLS 42/42, FM_INTERACTION et DAY_WORKFLOW zéro échec. DAY_WORKFLOW compte 210 vérifications positives. Les parcours des fenêtres et des trois sélections WAVETABLE dans `DaWorkflowTests.h` et `CrossLeverTests.h` sont déclarés dans [le registre CI](../REMISE-EN-ORDRE-CI.md).
- **CROSS_LEVER, à reporter au passage Mac complet** — premier FAIL de fermeture du menu, 1 échec sur 456, conservé. Lors des essais précédents, une tentative d’activation du banc avait échoué côté automatisation, puis trois exécutions ordinaires avaient réussi. Nouvelle exécution ciblée après le passage à 100 px et le parcours de taille J2, 456/456. La cause exacte du premier échec reste incertaine. Assertion de fermeture et délais conservés.

## Point pour Claude · quatre FAIL sur 14 verdicts ciblés

J’ai appliqué dès A2 le parcours à six pages de l’annexe [CONTROLES](U1-PLAN/CONTROLES.md) pour la disposition et le repos. Cette extension met en jeu des pages dont la refonte est prévue aux envois A5, A6 et A7. Les dix autres verdicts ciblés passent. Le mode ciblé `SBD_R2M_TESTS` rend 0 même en cas d’assertion en échec. Le bilan ci-dessous repose sur les lignes RESULT.

| Contrôle | Constat |
|---|---|
| RM-LAY-01 · FAIL | 20 cas. Sur PROCESS dense à 1 440 × 900, le contenu atteint 1 012 px pour une hauteur disponible de 824 px, soit 188 px de défilement. Dans MODULATION, quatre paires de poignées Attack Curve et Decay Curve de ENV 1 à 4 se recouvrent de 4 × 13 px. |
| RM-LAY-02 · FAIL | 18 cas. Après changement de type dans PROCESS à 1 440 × 900, 30 commandes dépassent leur parent, dix pour chacun des modules WT2, FM2 et GL2. À 1 600 × 1 000, zéro commande hors cadre. Dans MODULATION, les quatre recouvrements précédents à 1 440 et un recouvrement Amp de 11 × 12 px à 1 600. |
| RM-TAB-01 · FAIL | Échec par dépendance à RM-LAY-01. Six pages dans le bon ordre, une rangée générale et les deux rangées locales de trois, toutes retrouvées. |
| RM-COST-01 · FAIL | MATRIX reçoit 106 demandes de repeint sur 60 rafraîchissements. Aucun repeint au repos sur les trois sélections WAVETABLE, FM, CROSS, PROCESS ou MODULATION hors de l’exclusion historique des bandes LFO. |

**Comparaison avec A1.** Les [résultats officiels de 65164c73](../TENSOR/PASSAGES-MAC/65164c73-1/resultats.txt#L602) indiquaient PASS sur ces quatre identifiants. Le parcours de disposition s’arrêtait à quatre pages, le cas dense au rang 2 visait en réalité CROSS, et RM-LAY-02 mesurait 1 180 × 760 et 960 × 640. Le parcours de coût n’atteignait pas MATRIX. Le FAIL historique MX-COST-01 à 64 liens relève d’un autre protocole.

Pour isoler la cause, j’ai compilé la même copie de diagnostic hors dépôt avec la bibliothèque A1 du passage `ebd23023` puis avec A2. Les arbres Git de `ui/`, `source/` et `plugin/` sont identiques entre `ebd23023`, `65164c73` et `011a11e7`. Les 159 fichiers de produit de la copie A1 ont été comparés aux objets de la référence, zéro différence. **Les 56 lignes de mesures portant sur PROCESS, MODULATION et MATRIX sont identiques** entre A1 et A2, coordonnées des dépassements et nombre de repeints compris. Cette comparaison porte sur les mesures communes. A1 ne possède pas les trois sous-onglets A2.

**WAVETABLE.** Les commandes interactives recensées par RM-LAY correspondent aux 9, 12 et 9 attendues, banque incluse. Aucune coupe, aucun chevauchement ni défilement sur les parcours mesurés. Pour 30 dessins à 1 440 × 900, les médianes et 95es centiles sont de 3,250 / 3,272 ms, 4,170 / 4,211 ms et 4,223 / 4,424 ms. Ce relevé de RM-COST ne remplace pas U1-COUT-01.

**Autres verdicts R2-M et R2-D.** RM-ENV-01, RM-LFO-01, RM-FLOW-01, RM-CTL-01, WS-S07, WS-S08, WS-S05, SD-SOLO-NAV, WS-S01 et WS-S03 passent. Les 296 commandes conservent leur identité et leur parent. 192 parcours de largeur, 729 vérifications de contexte dont 698 automations, 25 vérifications d’ordre. Les adaptations de tailles, d’inventaire et d’accès à TRANSFORM de `R2MTests.cpp` et `R2DTests.cpp` sont locales. Les dimensions retirées sont consignées dans [le registre des retraits](../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

**Décision demandée.** Je propose de conserver toutes les mesures et les FAIL détaillés des pages en attente, et de rendre le bilan bloquant page par page selon le § 11 A. Garder les critères historiques sur leur périmètre, vérifier WAVETABLE intégralement dès A2, vérifier en plus la non-régression exacte des écarts constatés sur A1, puis exiger leur résolution sur PROCESS en A5, MODULATION en A6 et MATRIX en A7. Aucun changement de verdict ni de contrôle de ce type n’a été appliqué. Les règles de 19 h 12 et 19 h 32 ne couvrent pas les corrections de ces pages non migrées.

## État de livraison

Pas de passage Mac complet A2 ni de décompte U1 officiel. Aucun assouplissement de seuil, aucune modification de `tests/known_failures.txt`. `git diff --check` conforme. `source/` et `plugin/` identiques à `1676f801`. Les journaux, captures et comparaisons locaux figurent sous `outputs/A2-1944` dans le dossier de travail Codex. Pas de commande d’installation A2 avant passage conforme et publication.

## Archive · situation avant l’accord de 19 h 44

**Les axes sur OFF sont conformes. Le troisième anneau de modulation de X est coupé à gauche. Sa correction déplacerait sa zone de clic.**

Branche `feature/arch-g4-full-development`. Synchronisation par `git pull --rebase --autostash` de `a54848ea` à `fdc0a192634b0f4f044b5aab801b1053d7bf9a92`. Depuis cette synchronisation, les seules retouches du produit sont dans [ContinuousControl::paint](../../ui/Components.cpp#L898). Aucun changement des contrôles ni des seuils pendant cette reprise. Les adaptations locales antérieures restent décrites plus bas.

## Point pour Claude · DAY_MOD_RINGS

**FAIL · 1 échec sur 81 contrôles.** Le [banc historique](../../tests/wrapper/ModRingDayTests.h#L102) impose `edgeMargin >= -0.01f`. Sur le Mac à 1 440 × 900, banque Basic, TABLE & POSITION, trois macros reliées à X à +0,25 chacune, la marge minimale est de −1,80 px. Les écarts coque/point de 1,55 px et point/point de 1,50 px respectent la limite de 1,49 px. Les prises sur les points, le glissement de profondeur et la conservation de la valeur de base passent. La capture à 4× montre la coupure de l’arc extérieur gauche. Les autres cas du banc passent, dont PERFORMANCE et FM.

Le cadre de X mesure 124 × 162 px. La boîte du bouton mesure 106 × 106 px et son centre est à 62 px du bord gauche. Le [troisième anneau](../../ui/r2/R2Painters.cpp#L32) a un rayon de 63 px. Avec 0,80 px de demi-épaisseur, la marge vaut 62 − 63 − 0,80 = −1,80 px. Le [dessin](../../ui/day/DayStyle.cpp#L196) et [la détection à la souris](../../ui/Components.cpp#L1302) dépendent de la même géométrie. Réduire le diamètre déplacerait aussi les prises sur les anneaux. L’ancien emplacement ne tient pas dans la nouvelle disposition. La règle de 19 h 20 impose un arrêt avant tout autre changement de zone de clic. Aucune correction des anneaux appliquée.

**Proposition à relire.** Sur WAVETABLE uniquement, réserver la marge manquante en gardant fixe le centre et le rectangle extérieur. Quand trois anneaux sont visibles et dépassent, limiter le diamètre utile au strict nécessaire pour que le tracé, le point et la prise restent ensemble. Pour X dans ce cas, passer de 106 à 100 px donnerait une marge calculée de +1,20 px sur l’arc au repos, +0,70 px sur l’arc tenu et +0,75 px au point extrême. Ce sont des prévisions. Aucun changement de geste, d’espacement des anneaux, de valeur, de son, de seuil ou de test. Vérifier les trois anneaux, les prises et le glissement aux quatre zooms, avec et sans Inspector, puis refaire DAY_MOD_RINGS, WT-AXIS-OFF et OFF-KNOB-LOCK. Conserver les captures sans anneau à l’identique.

## Corrections autorisées à 19 h 32

- **WT-AXIS-OFF** — 16 échecs sur 163 avant, zéro après le grisé, puis zéro sur les 163 après la correction du repère. Dégradé inactif existant de [Paint::dialShell](../../ui/day/CeramicPainters.cpp#L267), de `#6a7b89` à `#55656f`, au centre de X, Y et Z sur OFF dans WAVETABLE seulement. Sur les captures Saw à 3×, la moyenne des neuf échantillons passe de 0,881 à 0,486 pour chaque axe, sous la limite stricte de 0,65. Les quatre captures actives (Basic X, Metal X et Y, onde seule Z) et les seize captures PERFORMANCE sont identiques octet pour octet à celles de 19 h 20 après les deux corrections. Aucune modification du banc pendant cette reprise.
- **OFF-KNOB-LOCK** — 6 échecs sur 136 avant, zéro sur 136 après. Le nouveau capuchon recouvrait le repère historique et suivait la valeur mémorisée sur OFF. Rétablissement du trait clair à 7 h 30 de [Paint::dial](../../ui/day/CeramicPainters.cpp#L306), sur les trois axes inactifs de WAVETABLE seulement, en application de la règle des comportements validés. Les deux positions envoyées par l’hôte à 65 % et 83 % donnent le même cadran inactif. La réactivation retrouve 83 %. Verrou des gestes, accessibilité et annulation vérifiés. RK-OFF-01 passe également.
- **CROSS_LEVER** — conserver le premier résultat, 1 échec sur 456, lors de la fermeture des menus [ligne 127](../../tests/wrapper/CrossLeverTests.h#L127). Une copie de diagnostic hors dépôt a observé l’ouverture des deux menus. Le menu X BOUND quitte le mode modal pendant le traitement des événements avec le banc en arrière-plan. JUCE peut fermer ce menu après perte de premier plan. La cause exacte du premier échec reste incertaine. Une tentative de mise au premier plan a échoué côté automatisation, le banc lui-même a terminé à 456/456. Puis une série fixée à trois exécutions ordinaires du même binaire sans activation externe donne trois fois 456/456. Aucun changement de contrôle, de délai ou de produit pour ce résultat.

## Bilan actuel

Contrôles historiques ciblés ci-dessus. U1 reste au stade des contrôles ciblés précédents, sans décompte officiel A2. Le passage Mac complet reste à faire. `git diff --check` conforme. `source/` et `plugin/` identiques à `1676f801`. `tests/known_failures.txt` et `tests/wrapper/ModRingDayTests.h` intacts. Preuves locales sous `outputs/A2-1932` dans le dossier de travail Codex. Aucun commit A2, aucun envoi, aucune version A2 installable.

## Archive · situation avant l’accord de 19 h 32

**Les deux rangées de navigation passent les contrôles ciblés. WT-AXIS-OFF bloque la suite sur la luminosité des boutons inactifs.**

Branche `feature/arch-g4-full-development`. Synchronisation par `git pull --rebase --autostash` de `fb38ee82` à `a54848ea799e0f701b0d4247b9a8010631a7d6f7`. Travail A2 local, aucun commit ni envoi. Réponse du propriétaire après le contrôle — « Attendre la relecture de Claude (Recommandé) ». Aucune correction de teinte effectuée.

## Point pour Claude · WT-AXIS-OFF

Exécution du [banc historique](../../tests/wrapper/WtAxisOffTests.h#L40) dans une cible locale JUCE Release arm64 sur le Mac. Éditeur de 1 440 × 900, zoom 100 %, Inspector fermé. Seule adaptation du banc — rejoindre TABLE & POSITION pour X et Y, TRANSFORM pour Z et revenir à la première sélection. Les captures des deux sélections sont conservées. Les mesures et limites sont inchangées.

**FAIL · 163 contrôles, 16 échecs**, tous sur l’assertion `colours` [ligne 75](../../tests/wrapper/WtAxisOffTests.h#L75). Le banc mesure la luminosité moyenne de neuf points au centre du bouton. Il exige strictement moins de 0,65 sur OFF et strictement plus de 0,70 sur ON. Chacun des 16 scénarios WAVETABLE comporte au moins un centre inactif trop clair. Les 16 scénarios PERFORMANCE passent. Les indicateurs d’inactivité, le verrouillage de l’édition et les explications passent dans les deux espaces.

| Axe inactif WAVETABLE | Relevés hors limite | Luminosité mesurée |
|---|---:|---|
| X | 10 | 0,881 |
| Y | 14 | 0,881 |
| Z | 11 | 0,807 ou 0,881 |

Les 35 relevés sont regroupés par scénario dans les 16 assertions en échec. Aucun relevé actif hors limite. Pour reproduire le cas simple, choisir la banque Saw avec les deux transformations sur OFF. X, Y et Z indiquent OFF, mais les trois centres sont à 0,881.

**Cause.** [Le peintre commun](../../ui/day/DayStyle.cpp#L184) tient déjà compte de l’inactivité. Dans [le nouveau dessin de WAVETABLE](../../ui/Components.cpp#L885), le dégradé aluminium peint ensuite par-dessus ce centre est identique sur ON et OFF. Le cadre et le texte OFF restent visibles. Il s’agit d’une teinte, hors du recalage de textes et de cadres autorisé le 18 décembre à 19 h 12.

**Proposition soumise à relecture.** Dans `ContinuousControl::paint`, pour les seuls X, Y et Z de WAVETABLE sur OFF, assombrir le dégradé du centre selon la teinte inactive existante. Garder la forme, le rendu actif, les zones, les gestes, les valeurs, PERFORMANCE et les seuils. Refaire intégralement WT-AXIS-OFF et comparer les captures actives à l’identique avant toute suite.

Pièces locales de la session Codex dans `outputs/A2-1920` — `wt1920.log` et dossier `axis1920`. Comparer `saw-off-wavetable-x-x3.png`, `metal-xy-wavetable-x-x3.png` et `saw-off-performance-x-x3.png`. Aucune pièce publiée.

## Correction de 19 h 20 · deux rangées WAVETABLE

La [géométrie privée](../../ui/Components.h#L622) de TabStrip peut être spécialisée. Seul [LocalTabs](../../ui/u1/Components.inc#L44) de WAVETABLE la redéfinit. Même rectangle pour le dessin, le focus, les clics et les bulles. Les autres barres conservent leur calcul. Aucun changement de geste, d’action ou de navigation générale.

| Rangée à 1 440 × 900 et 100 % | Largeurs actives avant, en pixels logiques | Après |
|---|---|---|
| TABLE & POSITION, TRANSFORM, TUNE & LEVEL | 113,61 / 84,25 / 91,83 | 1 420 divisés en trois tiers de 473,33 environ |
| WAVE, HARMONICS, 3D | 51,45 / 83,04 / 37,57 | 96 / 96 / 96 |

Les six centres de référence sont passés de **1/6 à 6/6**. Contrôle de la rangée de pages et de la rangée des vues dans chacune des trois pages, aux zooms 75, 100, 125 et 150 %, Inspector ouvert et fermé. Au total, 32 rangées exercées, 288 clics sur centres et bords intérieurs, 128 essais hors rangée, 576 contrôles de bulles FR et EN et 96 contrôles du focus par différence de pixels. Les flèches droite et gauche conservent leur cycle. Aucun écart d’état sonore ou d’historique. Nouveau passage de la mesure de largeur sur les 72 configurations précédentes, zéro erreur. Les six captures des vues sont dans `outputs/A2-1920`.

## État du temps 2

- Historiques — T5B-HELP-01 réussi en exécution ciblée antérieure. WT-AXIS-OFF échoue comme détaillé ci-dessus. Les autres adaptations de parcours, d’effectifs et de tailles sont en cours, déclarées dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md). Les décomptes de la suite complète ne sont pas encore validés.
- U1 — vérifications ciblées hors dépôt. Aucun verdict officiel du passage Mac A2. Ne pas déduire une conformité générale de ces résultats.
- Cette reprise modifie la déclaration de `tabRect` dans `ui/Components.h`, la spécialisation dans `ui/u1/Components.inc`, le journal des adaptations, le présent rapport et les bancs dans `tests/wrapper` — B205Tests, CoverageTests, CrossLeverTests, GestureTests, NeuralCellTests, OffKnobLockTests, R2ITests, R2PTests, U1Tests, Ui04Tests, WrapperTests et WtAxisOffTests.
- `git diff --check` conforme. Aucun écart de `source/` et `plugin/` par rapport à `1676f801`. `tests/known_failures.txt` intact. Aucun installateur A2 disponible avant passage Mac conforme et publication.

## Archive · situation avant l’accord de 19 h 20

**ORDER est corrigé. Les clics de navigation demandent une relecture de Claude avant de poursuivre.**

Branche `feature/arch-g4-full-development`. Le `git pull --rebase --autostash` a intégré les deux documents de Claude, de `ef008aa7` à `fb38ee824c75357908563d56d1ed1565c875e5fb`. Les travaux A2 sont locaux. Aucun commit A2, aucun envoi, aucune installation.

### Arrêt sur la navigation

Réponse du propriétaire le 18 décembre après le contrôle — « Attendre la relecture de Claude (Recommandé) ». Aucune modification des zones de clic après le constat.

**Reproduction.** Éditeur JUCE sur le Mac, 1 440 × 900, 100 %, Inspector fermé, WAVETABLE. Le banc sélectionne d’abord un autre choix, vérifie que le composant reçoit bien la position testée puis lui envoie un appui et un relâchement. Il relit le choix actif après rafraîchissement. Les six centres actuels répondent. Au centre de chacun des trois tiers de chaque rangée, **1/6** sélectionne le bon choix. L’état sonore complet reste identique.

| Rangée et position dans l’éditeur | Attendu | Observé |
|---|---|---|
| Onglets, (246,67 · 136) | TABLE & POSITION | TUNE & LEVEL |
| Onglets, (720 · 136) | TRANSFORM | TUNE & LEVEL reste actif, hors cible |
| Onglets, (1 193,33 · 136) | TUNE & LEVEL | TABLE & POSITION reste actif, hors cible |
| Vues, (942 · 227) | WAVE | WAVE |
| Vues, (1 038 · 227) | HARMONICS | Position dans 3D, qui reste actif |
| Vues, (1 134 · 227) | 3D | WAVE reste actif, hors cible |

La [maquette](maquettes/u1_onglet1.py#L259) partage les 1 420 pixels en trois parties égales. À l’exécution, la barre part bien de (10, 121) et mesure 1 420 × 30, mais les largeurs actives sont de 113,61, 84,25 et 91,83 pixels. Pour les [trois vues](maquettes/u1_onglet1.py#L226), le pas prévu est de 96 pixels. La barre réelle de 288 × 24 part de (894, 215) et les largeurs actives sont de 51,45, 83,04 et 37,57 pixels. Les positions du tableau sont les centres des tiers des barres mesurées. Les centres des vues dans le script sont décalés de 3 pixels vers la gauche, dans les mêmes zones.

**Cause.** Les [deux rangées locales](../../ui/u1/Components.inc#L44) héritent de [TabStrip::tabRect](../../ui/Components.cpp#L2461). Le partage en largeurs égales de cette fonction demande une hauteur d’au moins 32 pixels dans le mode concerné. Les rangées de 30 et 24 pixels suivent le placement selon les noms. [Le clic](../../ui/Components.cpp#L2555) et les bulles suivent ces rectangles. Déplacer le texte seul laisserait des cibles incorrectes.

**Proposition soumise à relecture.** Pour WAVETABLE uniquement, utiliser les mêmes trois rectangles de largeur égale pour le dessin, le focus, les clics et les bulles de chaque rangée. Conserver les commandes, les flèches et les actions. Aucun changement de la navigation générale. Contrôler à nouveau centres, bords, intervalles, clavier, bulles, état et historique à chaque zoom, avec et sans Inspector.

### Recalage autorisé de TRANSFORM

Un seul recalage dans cette reprise. [Wavetable.inc](../../ui/u1/Wavetable.inc#L359) mesure ORDER AND PRESERVATION dans sa police en gras et réserve son emplacement avant la distribution des trois sélecteurs. Le placement de référence est conservé quand il dégage déjà le titre. Chaque cible reste de 104 × 80 pixels.

| 1 440 × 900, Inspector fermé | Avant | Après |
|---|---|---|
| 150 % | Dernier pixel foncé du titre à x = 595, bord d’ORDER à x = 577, chevauchement de 19 pixels | Titre inchangé, bord à x = 606, **10 pixels libres** |
| 100 % | Fin à x = 917, bord à x = 927, 9 pixels libres | Mêmes positions, **9 pixels libres** |

Sur le premier essai, la réserve déplaçait aussi ORDER de 30 pixels à 100 %. La version finale conserve l’ancrage à x = 927. **48/48 configurations** séparées, sans intersection des trois commandes, pointillés visibles et absents. Trois tailles de fenêtre (1 440 × 900, 1 920 × 1 200, 2 560 × 1 600), quatre zooms (75, 100, 125, 150 %), Inspector ouvert et fermé, deux états. Le minimum mesuré sur la largeur typographique entière est de 7 pixels, distinct de la mesure sur les pixels d’encre. Les captures locales sont dans `outputs/A2-1912`, les précédentes dans `outputs/A2-1905`.

### Contrôles et périmètre

- Historiques — T5B-HELP-01 réussi en exécution ciblée antérieure. Aucune autre adaptation d’un test historique depuis. Le passage Mac complet reste à faire.
- U1 — bancs préparatoires locaux, sans verdict officiel de la suite. Compilation Release arm64 réussie. Largeur des commandes visibles, 0 erreur sur 72 configurations. KEEP F0 et GAIN CMP, 4/4 essais dans les deux sens.
- 63 valeurs des 15 sélecteurs et deux listes vérifiées au clavier. Un début, une valeur et une fin sur le bon paramètre à chaque essai. Valeur affichée et valeur hôte conformes, état complet retrouvé après annulation puis rétablissement.
- Carte XY — clic de case et glissement sur Metal Spectra, ouverture X puis Y et fermeture Y puis X. Sur Basic, glissement de X seul, Y conservé à 0,4. Une annulation et un rétablissement restituent les deux états dans chacun des trois essais.
- Fichiers de cette reprise — `ui/u1/Wavetable.inc`, [lexique](U1-LEXIQUE-EN.md#L83) pour les quatre notes de Z et les deux légendes validées, présent rapport. Bancs provisoires hors dépôt. `git diff --check` conforme. Aucun écart de `source/` et `plugin/` par rapport à `1676f801`. `tests/known_failures.txt` intact.
- Aucune commande d’installation A2 avant passage Mac conforme et publication.

### Archive · situation avant l’accord de 19 h 12

**Les trois corrections autorisées à 19 h 05 passent leurs contrôles ciblés. Un chevauchement distinct sur TRANSFORM suspend A2 avant le passage Mac complet.**

Branche `feature/arch-g4-full-development`. Synchronisation par `git pull --rebase --autostash` de `b1e0d248` à `ef008aa769f7defab427723ea9f13f06a7ece78f`. Les travaux A2 sont locaux. Aucun commit A2, envoi ou installateur.

### Point pour Claude

À 1 440 × 900, zoom 150 %, Inspector fermé, ouvrir TRANSFORM avec Harmonic Tilt et Harmonic Fold. Les domaines diffèrent et ORDER est pointillé. Dans la vue logique de 950 × 1 099, en bas à droite, le titre **ORDER AND PRESERVATION** entre dans la zone pointillée de la commande **ORDER**. Le second libellé reste lisible.

- [Placement de la rangée](../../ui/u1/Wavetable.inc#L358) — le retrait fixe de 162 pixels ne réserve pas la largeur du [titre en gras](../../ui/u1/Wavetable.inc#L709). La carte commence à x = 408 et mesure 518 pixels. La première des trois zones commence à x = 570 et mesure 118 pixels. La commande de 104 pixels centrée dans cette zone commence à x = 577.
- Dans la capture, les pixels foncés du titre vont de x = 419 à 595 inclus, soit **19 colonnes** dans la zone de la commande. Même mesure sur la capture antérieure à 19 h 05. À 100 %, le titre finit à x = 917 et la commande commence à x = 927. L’écart apparaît à 150 % dans les deux séries.
- Le contrôle de largeur des options ne mesure pas les titres de carte peints par le parent. Le chevauchement relève de [U1-GEO-01](U1-PLAN.md#L81) et de la règle d’arrêt du [§ J2](U1-PLAN/CONTROLES.md#L222).

Proposition à relire — réserver la largeur mesurée du titre en gras avec un intervalle avant la première commande, puis répartir les trois sélecteurs dans l’espace restant. Conserver les cibles, le texte, la police et la position de référence à 100 %. Vérifier la séparation du titre et de la cible ORDER, pointillés visibles ou non.

Réponse du propriétaire le 18 décembre — « Attendre la relecture de Claude (Recommandé) ». Aucune correction de ce quatrième défaut.

### Trois corrections et preuves locales

Les seules corrections du produit depuis la décision de 19 h 05 se trouvent dans `ui/Components.cpp` et `ui/u1/Wavetable.inc`. Banc provisoire hors dépôt dans l’éditeur JUCE du Mac, compilation Release arm64. Aucun essai dans Reason.

1. **BOUND et MORPH.** Le premier essai à 98 pixels pour BOUND laissait 48 refus de largeur, deux axes dans 24 configurations TABLE & POSITION. Le [placement final](../../ui/u1/Wavetable.inc#L312) mesure toutes les options en gras avant de disposer les commandes. À 1 440 × 900 et 100 %, BOUND occupe 100 pixels, MORPH 116 et les boutons X et Y gardent chacun 124 pixels. Aucun changement de police. Verdict final de `textFits()` sur les commandes visibles — **0 erreur sur 72 configurations**. Trois sous-onglets × trois tailles (1 440 × 900, 1 920 × 1 200, 2 560 × 1 600) × quatre zooms (75, 100, 125, 150 %) × Inspector ouvert ou fermé.
2. **KEEP F0 et GAIN CMP.** [Variante WAVETABLE uniquement](../../ui/Components.cpp#L1801). Les deux positions OFF et ON sont affichées. **4/4 essais réussis**. Pour chaque sélecteur, flèche droite de 0 à 1 puis, sur un état préparé séparément, flèche gauche de 1 à 0. Contrôle du libellé, de la valeur affichée, du paramètre hôte et de l’état du processeur. Une annulation restaure à chaque fois l’état complet initial et le bon cran.
3. **ILLUSTRATION et EFF.** [Emplacements distincts](../../ui/u1/Wavetable.inc#L301) de 106 et 44 pixels, séparés par 8 pixels. Sur la ligne y = 151 des captures TUNE & LEVEL, l’intervalle est uniforme de x = 1 350 à 1 357 à 100 % et de x = 860 à 867 à 150 %. Aucun chevauchement entre ces deux cadres.

Six captures locales dans `outputs/A2-1905` de la session Codex. Voir en particulier `page1-150.png` et `page1-100.png`. Les anciennes captures dans `outputs/A2` sont conservées.

### Bilan des contrôles

- Historiques — T5B-HELP-01 réussi en exécution ciblée lors de la reprise précédente. Aucun autre contrôle historique adapté ou exécuté depuis la décision de 19 h 05.
- U1 — contrôles préparatoires ci-dessus. Aucune épreuve officielle U1 exécutée pour A2. Les 72 configurations ne remplacent ni le contrôle complet de géométrie ni le passage Mac.
- `git diff --check` conforme. `git diff 1676f801 -- source/ plugin/` vide. `tests/known_failures.txt` intact.
- Suite en attente de relecture — terminer la page et ses contrôles, puis obtenir un passage Mac conforme avant publication et commande d’installation.

### Archive · état avant l’autorisation des trois corrections de 19 h 05

**Les aides ont passé leur contrôle ciblé. Trois défauts d’affichage arrêtent A2 avant le passage Mac complet.**

Après le complément de 18 h 48, `git pull --rebase --autostash` sur `feature/arch-g4-full-development` de `35ebe0da` à `b1e0d2487de7ab7904b2551ac66363a92dcf778a`. Travail local restauré. Aucun commit A2, aucun envoi, aucune installation. Le propriétaire a choisi « Attendre la relecture de Claude (Recommandé) » pour ces trois défauts. Aucune correction effectuée après le constat.

### Contrôles et aides

- Historique — **T5B-HELP-01 PASS** en exécution ciblée de `helpTest` sur le Mac, avant la fin du raccordement de la page. Seule fonction adaptée dans `tests/t5b/Editor.cpp`. [Déclaration avant mesure](../REMISE-EN-ORDRE-CI.md). Aucun autre test adapté. Le reste de la suite historique n’a pas été exécuté.
- Les 34 nouvelles références portent le total à 1 109. Huit lignes d’aide aux gestes ajoutées. Les 1 110 lignes du CSV et 1 111 lignes de la table sont vérifiées par empreintes intégrales, puis les ajouts sont isolés et la seule phrase W019 inversée en mémoire. Les deux fichiers A1 retrouvent leurs empreintes exactes, fiche TENSOR en ligne 1 076 du CSV et assertions bilingues conservées. Les écarts historiques du générateur sur A1 n’ont pas été répercutés dans les anciennes lignes.
- U1 — aucune épreuve officielle exécutée pour A2. Compilation Release arm64 réussie. Le contrôle préparatoire sur six captures détecte six cas où `textFits()` renvoie faux. Il ne constitue pas un verdict de la suite U1-GEO-01.
- `git diff 1676f801 -- source/ plugin/` vide. `tests/known_failures.txt` intact. `git diff --check` conforme.

### Arrêt selon le [§ J2](U1-PLAN/CONTROLES.md#L222)

Banc graphique JUCE local sur Mac, éditeur du processeur, fenêtre 1 440 × 900, sans Inspector. Banque Metal Spectra 16 × 4, transformations Harmonic Tilt et Harmonic Fold. Captures des vues logiques complètes, hors barre globale. À 150 %, la zone visible est de 950 × 549 sur une vue de 950 × 1 099. Ces images ne proviennent pas de Reason.

| Zoom | Vue logique | TABLE & POSITION, contrôles refusés par textFits | Taille de chaque commande |
|---|---|---|---|
| 100 % | 1 440 × 824 | X BOUND, Y BOUND, X MORPH et Y MORPH | BOUND 94 × 88, MORPH 111 × 88 |
| 150 % | 950 × 1 099 | X BOUND et Y BOUND | 94 × 88 |

1. **TABLE & POSITION.** [Placement](../../ui/u1/Wavetable.inc#L312) et [mesure](../../ui/Components.cpp#L1912). Les intitulés des options doivent tenir en gras à 11,5 dans la largeur réservée après déduction de 52 pixels. Il reste 42 pixels pour BOUND et 59 pour MORPH à 100 %. La mesure porte sur toutes les options, même inactives. Elle ne prouve pas que chaque mot soit coupé sur la capture. Proposition à relire — répartir l’espace selon l’option la plus large de chaque sélecteur, en conservant les cibles, les polices et le minimum.
2. **TRANSFORM.** KEEP F0 et GAIN CMP apparaissent sans les deux choix aux deux zooms. [La page](../../ui/u1/Wavetable.inc#L70) traite les booléens comme des listes. [choiceCount et choiceLabel](../../source/core/Parameters.cpp#L36) ne fournissent pas deux noms pour ces paramètres. Proposition — gérer les deux crans OFF et ON dans la seule variante WAVETABLE et éprouver les deux valeurs, le clavier et l’annulation.
3. **TUNE & LEVEL.** Aux deux zooms, le [cartouche ILLUSTRATION](../../ui/u1/Wavetable.inc#L297) de largeur 106 finit 40 pixels avant le bord intérieur droit. [EFF](../../ui/u1/Wavetable.inc#L496) en réserve 44. Les cadres se recouvrent de 4 pixels. Proposition — réserver séparément les deux cadres et leur intervalle.

Les six PNG locaux sont dans le sous-dossier `outputs/A2` de la session Codex. Les noms `page0`, `page1`, `page2` désignent respectivement TABLE & POSITION, TRANSFORM et TUNE & LEVEL. Les suffixes `-100.png` et `-150.png` indiquent le zoom. Aucun PNG publié.

### Fichiers et suites en attente

- Interface en cours — `ui/Components.h`, `ui/Components.cpp`, `ui/HelpBubbles.h`, `ui/HelpBubbles.cpp`, `ui/MainEditor.cpp`, `ui/SoundDesignV2.cpp` et les trois fichiers `ui/u1/{Components,Displays,Wavetable}.inc`.
- Aides — [bulles FR et EN](U1-A2-BULLES.md), `R2P-LIGNES.csv` et `R2P-TEXTES.csv` dans `docs/ARCH-UI-04-R2/P-BULLES-AIDE/`, `ui/r2/HelpLines.inc` et `ui/r2/HelpTexts.inc`. Contrôle, déclaration et présent rapport complètent les 17 fichiers locaux.
- Restent la relecture, les corrections soumises à accord, la finition des raccordements, le lexique, les contrôles historiques et U1 sur les 42 contextes prévus, les essais de tailles et de gestes et le passage Mac complet. Aucune commande d’installation A2 avant validation et publication du commit.

### Reprise après accord de 18 h 48 · critères avant mesure

Les limites du § 10 et les cas du § J2 du plan restent applicables. A2 porte sur 32 éléments, dont la banque, les 29 paramètres et deux informations sur Z. Trois sélections WAVETABLE, 24 sélections SOUND DESIGN, 42 contextes au total. Trois vues par sous-onglet. Contrôler les cadres de référence à un pixel logique près et les textes des commandes sans coupure à chaque taille, Inspector ouvert et fermé, de 75 à 150 %. Aucun chevauchement ni réduction des cibles. Au moindre conflit de taille, appliquer l’arrêt du § J2. Les captures n’emportent aucune validation visuelle du propriétaire.

Les changements d’onglet et de vue doivent laisser l’état intact. Chaque choix des 15 sélecteurs et des deux listes doit retrouver sa valeur hôte, son clavier et son annulation. X et Y se règlent ensemble en un geste annulable, sauf axe sans effet. Aucune captation cachée. Les aides doivent retrouver les textes validés et les deux états gris. Les six épreuves U1 déjà ouvertes et tous les critères historiques restent exigés. La liste des autres épreuves sera figée avant le passage complet.


### Archive du premier arrêt, avant l’accord de 18 h 48

Les constats ci-dessous décrivent uniquement l’état antérieur à la reprise. La question sur les aides a été tranchée depuis.

Branche `feature/arch-g4-full-development`, après `git pull --rebase` de `2207700b` à `35ebe0da`. Aucun envoi A2.

### Point à relire

Le [complément A2](CONSIGNE-CODEX-U1-A2.md) valide les [bulles](U1-A2-BULLES.md), la nouvelle phrase W019, les notes simplifiées de Z, les légendes NO SOURCE et A AND B OFF et la valeur seule en cas d’incertitude. Le [périmètre des bancs](U1-PLAN/FICHIERS.md) cite uniquement `registry` dans `tests/t5b/Editor.cpp`.

Or [helpTest](../../tests/t5b/Editor.cpp#L1469), contrôle T5B-HELP-01, vérifie les empreintes des fichiers validés en A1, puis celles des versions antérieures reconstituées. Les deux fichiers actuels ont bien les longueurs et empreintes attendues aux lignes 1520–1521.

| Fichier | Lignes | SHA-256 mesuré |
|---|---:|---|
| R2P-TEXTES.csv | 1 076 | `3ea3a3e6abe052aa1b469600611650a9c7d3e01977dd65a83eb9858fa608b41a` |
| HelpTexts.inc | 1 077 | `1243aaa9008c2c5683abe946b0e8b504919a972f7bb198909be64d10ead708ca` |

La [ligne 1527](../../tests/t5b/Editor.cpp#L1527) exige aussi que ces préfixes constituent **la totalité** des fichiers.

```cpp
REQUIRE(prefix(csv, 1076) == csv && prefix(table, 1077) == table);
```

La ligne suivante lit la fin du CSV à partir de la ligne 1 076 comme une seule fiche TENSOR. Même un ajout en fin de fichier, sans modification des anciennes lignes, contredirait donc ce contrôle. Constat par lecture du test et mesure des fichiers actuels. Aucun échec d’exécution revendiqué.

**Adaptation proposée, en attente.** Limiter le changement à `helpTest`. Isoler la fiche de TENSOR à sa position exacte. Retrouver les fichiers A1 octet pour octet après séparation des ajouts validés et inversion de la seule phrase W019 si elle est modifiée en place. Conserver toutes les empreintes historiques, les assertions bilingues et les contrôles de fonctionnement. Vérifier séparément les nouvelles références, leur nombre, les deux textes W019 et les empreintes intégrales A2. Déclarer cette adaptation avant mesure si elle est autorisée.

### État local

- `ui/Components.h` et `ui/Components.cpp` — première version des variantes de sélecteur et du geste de rotation. Raccord à la page encore à faire.
- `ui/HelpBubbles.h` et `ui/HelpBubbles.cpp` — préparation des gestes de carte, de vue et de sélection à crans. Catalogues encore inchangés.
- `ui/MainEditor.cpp` — minimum de fenêtre porté à 1 440 × 900. Maximum inchangé.
- Compilation locale de la bibliothèque partagée du projet en Release arm64 et liaison d’une cible de compilation vide réussies. Aucun essai fonctionnel de la page. Contrôle Git des espaces conforme.
- Aucun changement dans `source/` et `plugin/` par rapport à `1676f801`. Aucun changement dans les tests, les tables générées ou les CSV d’aide.

Contrôles historiques et U1 non exécutés pour A2. Passage Mac complet en attente. Aucun commit A2, aucune version d’essai à installer. À la reprise, terminer la page et ses aides, les contrôles et le passage Mac avant tout envoi.

</details>

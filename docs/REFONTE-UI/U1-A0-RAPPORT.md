# U1 · A0 · 18 décembre 2026

Les cinq nouveaux contrôles réussissent sans changer le son, le morceau ni l’interface.

[Consigne](CONSIGNE-CODEX-U1-A0.md) · [Critères et dénominateurs avant mesure](../REMISE-EN-ORDRE-CI.md) · [Passage Mac](../TENSOR/PASSAGES-MAC/f3276631-1/resultats.txt)

## Preuves sur copies

- W1 et M1. X passe de 0,75 à 1,25 avec deux contributions, sans écrêtage. Après déplacement et suppression, X revient à sa base et Y suit la nouvelle cible. L3 restitue les quatre LFO. Quatre secondes à 30 Hz par page testée.
- W4. Les 90 cas couvrent deux banques, trois bords, trois modes et cinq positions, avec 193 points et 16 harmoniques avant Z.
- F8 reste conditionnel. Les deux anneaux WT et FM fournissent une fenêtre commune fraîche quand PERFORMANCE capte déjà. Sinon, signal indisponible. Aucune activation, prolongation ou interruption par A0.
- P3, X4, R6, W6, Z3, L4, R2 et R4. Les 14 profils se lisent par la télémétrie du § 13 sans perte. Seuls les changements de sélection du banc demandent un profil, avec arrêt en sortie.
- Morceau témoin généré par `song()` dans le banc JUCE. Les 23 états restent identiques aux cinq étapes d’ouverture, de parcours, de fermeture et de réouverture, dans les deux portées. Aucun geste de paramètre. Aucune séance Reason ni installation.
- Exports indépendants de `d1f7f359` et `537aa8b4` identiques pour les 23 états et les 12 rendus de référence. Deux scènes × trois fréquences × deux tailles de bloc. Éditeur fixe puis parcours sous automation contre éditeur fermé, dont six cas TENSOR ON/OFF/ON. Stéréo et latence identiques bit à bit, 24/24. Zéro allocation ou libération détectée sur 22 056 blocs. Arbres `source/`, `plugin/` et `ui/` identiques au § 13, aucun nouveau chemin audio. Pas de verdict RTSan local.

## Bilan unique

Passage `f3276631-1` conforme au premier essai en 1 119 s. La barrière brute reste en REFUS. Les 28 échecs sont exactement ceux de `ef325900-1`, dont neuf documentés et 19 refus individuels. Aucun absent. CPU et verrou conformes, hôte VST3 5/5, panneau FM 40/40.

| Inventaire | Présents | Succès | Échecs |
| --- | ---: | ---: | ---: |
| Interface historique | 340/340 | 320 | 20 |
| Interface U1 | 5/5 | 5 | 0 |
| Autres suites de l’inventaire | 335/335 | 327 | 8 |
| Total | 680/680 | 652 | 28 |

UI04-COV retrouve 782/782 paramètres et 2 088 états. UI04-CLIP vérifie 21 908 commandes et conserve son échec historique. Les parcours restent à 22 sélections SOUND DESIGN sur 40 contextes, soit 480 visites sur 12 configurations et 960 sur 24. Sur copies des journaux, retirer UI04-COV produit un refus à 339/340 malgré 5/5 nouveaux. Absence U1, doublon, échec U1 et identifiant inconnu également refusés.

## Périmètre et suite

Commit mesuré `f3276631045e692cac2323e851fad8ae325b22bf`. Commit GitHub `e133656d8ba2ec4c5c341d3c0b5b4d184306ed0a`. L’envoi via le connecteur GitHub conserve le parent, le message, l’identité et le même arbre complet `89309c16b6f51c9b0309a0c5dd557544088c6ad1`. Archive privée vérifiée au [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md). Seuls le chemin personnel de RP-LANG-01 et les espaces de fin de ligne sont retirés de la copie publique des résultats.

Banc et appel dans `tests/wrapper/U1Tests.h` et `tests/wrapper/WrapperTests.cpp`. Q9c ajoute seulement cinq lignes de résultats attendus à `tests/expected_results.txt`, après les 692 lignes historiques intactes. Bilan séparé dans `tools/passage-mac/passage-mac.sh`. Documentation dans `docs/REMISE-EN-ORDRE-CI.md`, ce rapport, le registre Mac et ses quatre relevés. Aucun retrait, changement de seuil ou modification de la liste des échecs connus.

À clarifier avec Claude avant les pages. Le [plan § 10](U1-PLAN.md) annonce 84 sélections et 102 contextes à terme. Le [détail](U1-PLAN/CONTROLES.md) donne 3 + 18 + 37 + 10 + 15 + 2 = 85, soit 103 avec les autres espaces. Aucun effet sur A0. Les bulles FR et EN seront soumises avec chaque page. A1 reste en attente d’une autorisation distincte.

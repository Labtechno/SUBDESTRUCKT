# U1 · A1 · Noms des enveloppes · 18 décembre 2026

Les quatre enveloppes s’appellent désormais ENV 1 à ENV 4, avec les mêmes identifiants et le même son.

[Consigne](CONSIGNE-CODEX-U1-A1.md) · [Décisions du 18 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Critères et adaptations déclarés avant mesure](../REMISE-EN-ORDRE-CI.md) · [Passage Mac de la reprise](../TENSOR/PASSAGES-MAC/65164c73-1/resultats.txt) · [Premier refus](../TENSOR/PASSAGES-MAC/ebd23023-1/resultats.txt)

## Preuve du périmètre et proposition de § 14

La référence en vigueur reste le § 13, `537aa8b4`. La proposition de § 14 porte sur le commit local `65164c73a3551dbe7f33f124b2e693e9ad08c98e`, arbre complet `1a9655a9044496207fe1fec52b641415ec5dd37f`.

| Arbre | § 13 | Candidat A1 |
| --- | --- | --- |
| source/ | `54b55c093025aecf7c56c5eb17682e9c9fcbb6f7` | `33870d8b92718abfaa776f80e85f50178d0959ec` |
| plugin/ | `c2086c9fe2556532861b8a1a475095006c0ab23c` | `c2086c9fe2556532861b8a1a475095006c0ab23c` |

En appliquant uniquement les substitutions du tableau ci-dessous aux octets du § 13, on retrouve exactement les deux fichiers de `source/core/` et le catalogue `docs/generated/PARAMETERS.md`. Aucune autre différence dans `source/` et `plugin/`. Dans `ParamTable.inc`, seul le troisième champ de 52 entrées change. Dans `ModMatrix.cpp`, seul le deuxième champ de quatre entrées de `kSources` change. `modSourceName` conserve la clé de sauvegarde et `modSourceLabel` fournit le nom affiché. AMP reste inchangé. Aucun changement de calcul, de format d’état, de plage, de valeur par défaut ou d’automatisation.

## Contrôles

**Passage Mac 65164c73-1 conforme en 1 117 s.** Les 681 résultats sont présents. Les 28 échecs sont exactement ceux d’A0, neuf documentés et 19 refus individuels. La barrière brute reste en REFUS. Aucun nouvel échec. CPU et LOCK conformes, T5 28/28 et T5b 17/17.

| Groupe | Présents | Succès | Échecs |
| --- | ---: | ---: | ---: |
| Interface historique | 340/340 | 320 | 20 |
| Interface U1 | 6/6 | 6 | 0 |
| Autres suites de l’inventaire | 335/335 | 327 | 8 |
| Ensemble | 681/681 | 653 | 28 |

- **Registre.** 782 paramètres dans le même ordre, 735 du son et 47 TENSOR. U1-NOM-01 vérifie les couples ordonnés clé/nom des paramètres et des 38 entrées de sources, entrée None comprise. Les 52 noms sont lus en entier et à sept longueurs réduites dans JUCE. Les deux fichiers d’identifiants attendus restent inchangés. T5B-REG-01 retrouve les deux anciennes empreintes après inversion stricte des 52 couples et les deux nouvelles sur les octets bruts. Deux générations identiques. SHA-256 de la table complète `505741d015e3f0dc384ee52b9a8326f0ccc1880d049296fdb82f615991b72633`.
- **VST3.** T5B-HOST-01 vérifie les 52 anciens noms sur c76bf80, les nouveaux sur A1 et les 781 lignes communes après inversion. La position des 2 081 entrées JUCE tient compte de l’ajout antérieur de tensor.enabled. Face au relevé A0 à 782 paramètres, seules les 52 cellules du nom changent. Les 2 081 lignes techniques sont identiques, positions comprises. Contrôle dans l’hôte de test, sans installation ni vérification dans Reason. Aucun ancien morceau personnel ouvert. Les relectures historiques du banc sont conservées.
- **Aides.** T5B-HELP-01 vérifie les deux nouvelles empreintes et reconstitue exactement le CSV et la table antérieurs. 60 titres bilingues et cadres associés, une aide ENGINEERING. Ligne tensor.enabled et critères existants conservés. Les deux fichiers ont été modifiés en place, sans relancer le générateur historique. Les 16 entrées qu’il omet et les deux textes FM divergents sont préservés.
- **Son.** U1-SON-01 compare 24 rendus stéréo et leurs latences au bit près, éditeur fermé, fixe et parcouru, à 44,1, 48 et 96 kHz, blocs de 64 et 256. Empreinte commune aux témoins d1f7f359, 537aa8b4 et A1 `a2a0e6ea56c573e84b3d0b919bd8e4a1dda89d37f157b990f7e6b9773b1f3d5a`. U1-ETAT-01 retrouve les 23 états. U1-RT-01 ne détecte aucune allocation ni libération sur 22 056 blocs.

## Premier refus et corrections

Le [premier passage](../TENSOR/PASSAGES-MAC/ebd23023-1/resultats.txt), `ebd23023-1`, a été refusé en 1 131 s avec 651 succès sur 681. Les six U1 réussissaient. Deux échecs s’ajoutaient aux 28 historiques. Le produit est resté identique entre ce premier essai et la reprise, fichiers `source/`, `plugin/` et `ui/` comparés octet par octet. Après rebasage sur `4dfdda14`, j’ai intégré les deux adaptations autorisées à 16 h 29 et leur déclaration au commit à mesurer.

- **LBL-TABLE**, `tests/wrapper/R2B2Tests.cpp`. Le premier préfixe de 2 957 entrées conservait l’empreinte des anciens noms. Le banc vérifie désormais les dix champs dans l’ordre avant et après inversion des seuls noms ENV dans 265 emplacements et 131 noms complets, sur 313 lignes distinctes. Les deux empreintes concordent avec les prévisions. Le suffixe de 230 entrées et la ligne finale sont intacts. 3 188 entrées vérifiées.
- **T5-BIND-01**, `tests/t5/Main.cpp`. Premier écart historique sur env.wt.curve, zoom 0,75, ligne 5. Le banc fournissait deux légendes différentes au même dessin. Il contrôle maintenant les noms propres aux deux versions et compare les dessins avec la même ancienne légende, puis avec la même nouvelle, pour les 16 sélecteurs Curve, Loop, Trigger et Tempo Sync. L’essai ciblé confirme que les 317 520 000 premiers octets du témoin sont ceux de l’ancien banc (SHA-256 `2d2d9213ffded6ebb3252f2ed87b2430f4c6b3dab1f58853377b7c1451040272`). 5 880 dessins historiques plus 64 nouveaux, 735 paramètres et quatre zooms. Aucun pixel différent sur 79 787 040 pixels. Aucune zone ignorée.
- Aucune autre adaptation après la décision de 16 h 29.

## Fichiers et décisions

- `tools/gen_params.py` produit 20 noms à partir d’ENVELOPES et 32 à partir de la seconde liste. Premier essai refusé à la ligne 47 avant écriture. Après accord de 15 h 55, seuls les quatre libellés de cette seconde liste changent. Cinq copies volontairement altérées sont refusées. `tools/gen_ui_labels.py` vérifie les anciens préfixes avant substitution des noms et emplacements puis l’empreinte du catalogue renommé.
- Dans `ui/`, seuls les libellés et leur affichage changent dans `SoundDesignV2.cpp`, `Components.cpp`, `ModEditors.cpp`, `CurveEditors.cpp`, `SoundDesignView.cpp`, `EngineeringView.cpp`, `r2/Labels.inc` et `r2/HelpTexts.inc`. Catalogue des aides dans `docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv`. Dans `EngineeringView.cpp`, seule la ligne 1218 de l’aide locale des délais change. Aucune page, taille de fenêtre ou activation de captation F8 ajoutée.
- Bancs dans `tests/t5b/Editor.cpp`, `tests/wrapper/U1Tests.h`, `tests/expected_results.txt`. Contrôles des empreintes dans `tools/passage-mac/passage-mac.sh` et `.github/workflows/arch-g4.yml`. Aucun critère retiré, aucune limite modifiée. Déclaration dans `docs/REMISE-EN-ORDRE-CI.md`.
- [Plan § 10](U1-PLAN.md) corrigé aux deux endroits. À terme 3 + 18 + 37 + 10 + 15 + 2 = **85 sélections** et 85 + 14 + 4 = **103 contextes**. A1 reste à 22 sur 40. Propositions dans les deux documents du verrou, rapport et relevés au [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md). Les archives brutes restent privées. Seuls le chemin personnel de RP-LANG-01 et les espaces de fin de ligne sont retirés des copies des résultats.

## Liste des 56 noms

Indices à partir de zéro, séparément pour les paramètres et les sources.

| Nature | Index | Clé stable | Avant | Après |
| --- | ---: | --- | --- | --- |
| Paramètre | 43 | `env.wt.delay` | ENV WT Delay | ENV 1 Delay |
| Paramètre | 44 | `env.wt.attack` | ENV WT Attack | ENV 1 Attack |
| Paramètre | 45 | `env.wt.hold` | ENV WT Hold | ENV 1 Hold |
| Paramètre | 46 | `env.wt.decay` | ENV WT Decay | ENV 1 Decay |
| Paramètre | 47 | `env.wt.sustain` | ENV WT Sustain | ENV 1 Sustain |
| Paramètre | 48 | `env.wt.release` | ENV WT Release | ENV 1 Release |
| Paramètre | 49 | `env.wt.curve` | ENV WT Curve | ENV 1 Curve |
| Paramètre | 50 | `env.wt.loop` | ENV WT Loop | ENV 1 Loop |
| Paramètre | 51 | `env.fm.delay` | ENV FM Delay | ENV 2 Delay |
| Paramètre | 52 | `env.fm.attack` | ENV FM Attack | ENV 2 Attack |
| Paramètre | 53 | `env.fm.hold` | ENV FM Hold | ENV 2 Hold |
| Paramètre | 54 | `env.fm.decay` | ENV FM Decay | ENV 2 Decay |
| Paramètre | 55 | `env.fm.sustain` | ENV FM Sustain | ENV 2 Sustain |
| Paramètre | 56 | `env.fm.release` | ENV FM Release | ENV 2 Release |
| Paramètre | 57 | `env.fm.curve` | ENV FM Curve | ENV 2 Curve |
| Paramètre | 58 | `env.fm.loop` | ENV FM Loop | ENV 2 Loop |
| Paramètre | 59 | `env.aux1.delay` | ENV AUX1 Delay | ENV 3 Delay |
| Paramètre | 60 | `env.aux1.attack` | ENV AUX1 Attack | ENV 3 Attack |
| Paramètre | 61 | `env.aux1.hold` | ENV AUX1 Hold | ENV 3 Hold |
| Paramètre | 62 | `env.aux1.decay` | ENV AUX1 Decay | ENV 3 Decay |
| Paramètre | 63 | `env.aux1.sustain` | ENV AUX1 Sustain | ENV 3 Sustain |
| Paramètre | 64 | `env.aux1.release` | ENV AUX1 Release | ENV 3 Release |
| Paramètre | 65 | `env.aux1.curve` | ENV AUX1 Curve | ENV 3 Curve |
| Paramètre | 66 | `env.aux1.loop` | ENV AUX1 Loop | ENV 3 Loop |
| Paramètre | 67 | `env.aux2.delay` | ENV AUX2 Delay | ENV 4 Delay |
| Paramètre | 68 | `env.aux2.attack` | ENV AUX2 Attack | ENV 4 Attack |
| Paramètre | 69 | `env.aux2.hold` | ENV AUX2 Hold | ENV 4 Hold |
| Paramètre | 70 | `env.aux2.decay` | ENV AUX2 Decay | ENV 4 Decay |
| Paramètre | 71 | `env.aux2.sustain` | ENV AUX2 Sustain | ENV 4 Sustain |
| Paramètre | 72 | `env.aux2.release` | ENV AUX2 Release | ENV 4 Release |
| Paramètre | 73 | `env.aux2.curve` | ENV AUX2 Curve | ENV 4 Curve |
| Paramètre | 74 | `env.aux2.loop` | ENV AUX2 Loop | ENV 4 Loop |
| Paramètre | 687 | `env.wt.trigger` | ENV WT Trigger | ENV 1 Trigger |
| Paramètre | 688 | `env.wt.sync` | ENV WT Tempo Sync | ENV 1 Tempo Sync |
| Paramètre | 689 | `env.fm.trigger` | ENV FM Trigger | ENV 2 Trigger |
| Paramètre | 690 | `env.fm.sync` | ENV FM Tempo Sync | ENV 2 Tempo Sync |
| Paramètre | 691 | `env.aux1.trigger` | ENV AUX1 Trigger | ENV 3 Trigger |
| Paramètre | 692 | `env.aux1.sync` | ENV AUX1 Tempo Sync | ENV 3 Tempo Sync |
| Paramètre | 693 | `env.aux2.trigger` | ENV AUX2 Trigger | ENV 4 Trigger |
| Paramètre | 694 | `env.aux2.sync` | ENV AUX2 Tempo Sync | ENV 4 Tempo Sync |
| Paramètre | 706 | `env.wt.attack.curve` | ENV WT Attack Curve | ENV 1 Attack Curve |
| Paramètre | 707 | `env.wt.decay.curve` | ENV WT Decay Curve | ENV 1 Decay Curve |
| Paramètre | 708 | `env.wt.release.curve` | ENV WT Release Curve | ENV 1 Release Curve |
| Paramètre | 709 | `env.fm.attack.curve` | ENV FM Attack Curve | ENV 2 Attack Curve |
| Paramètre | 710 | `env.fm.decay.curve` | ENV FM Decay Curve | ENV 2 Decay Curve |
| Paramètre | 711 | `env.fm.release.curve` | ENV FM Release Curve | ENV 2 Release Curve |
| Paramètre | 712 | `env.aux1.attack.curve` | ENV AUX1 Attack Curve | ENV 3 Attack Curve |
| Paramètre | 713 | `env.aux1.decay.curve` | ENV AUX1 Decay Curve | ENV 3 Decay Curve |
| Paramètre | 714 | `env.aux1.release.curve` | ENV AUX1 Release Curve | ENV 3 Release Curve |
| Paramètre | 715 | `env.aux2.attack.curve` | ENV AUX2 Attack Curve | ENV 4 Attack Curve |
| Paramètre | 716 | `env.aux2.decay.curve` | ENV AUX2 Decay Curve | ENV 4 Decay Curve |
| Paramètre | 717 | `env.aux2.release.curve` | ENV AUX2 Release Curve | ENV 4 Release Curve |
| Source | 10 | `env.wt` | ENV WT | ENV 1 |
| Source | 11 | `env.fm` | ENV FM | ENV 2 |
| Source | 12 | `env.aux1` | ENV AUX1 | ENV 3 |
| Source | 13 | `env.aux2` | ENV AUX2 | ENV 4 |

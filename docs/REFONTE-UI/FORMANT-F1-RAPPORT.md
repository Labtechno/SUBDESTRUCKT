# Formant F1 · RAPPORT POUR CLAUDE

20 décembre 2026 · commit local mesuré `7bd4cb262f204253a453a95bb317a5f67d7a128e`.

## Résultat

[Passage Mac 7bd4cb26-1](../TENSOR/PASSAGES-MAC/7bd4cb26-1/resultats.txt) **CONFORME** en 1 275 s, un seul passage.
Les 705 identifiants et verdicts correspondent un par un à [447d450e-1](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt).
686 PASS, les mêmes 19 FAIL historiques, aucun absent. Les huit contrôles T2/T3 et du témoin sont PASS.
HR-01 est PASS sur les 50 configurations historiques, zéro engagement ELP, crête 0,07.

Sur les 19 échecs, 17 ont le même détail. B204-APPLY conserve 3 absences, 0 non appliquée et 17 textes
hors table. RP-TXT-01 conserve 1 259 lignes validées pour 1 261 exigées, un écart, 17 commandes sans bulle.
Les deux autres échecs concernent les durées de dessin sur des pages inchangées. BL-COST-01 passe de
2,92 à 2,95 ms pour BANK LAB (+0,03 ms). S-COST-01 passe de 2,92 à 2,91 ms pour SETUP et de 4,25 à
4,22 ms pour TOOLS. Ces trois médianes dépassent toujours 2 ms. Aucun seuil modifié.

Les quatre relevés de sûreté de F1 correspondent octet par octet au § 16, soit 168 + 168 + 168 + 423
comparaisons. SHA-256 de l’archive privée vérifiée
`7f2e8385c7f01f34fb0b0b6623c28acbb217bf2965f3ff4f6f785b818346e62c`.
La copie documentaire des résultats retire les chemins personnels et les espaces en fin de ligne.
L’original reste dans l’archive privée. Le manifeste privé et l’empreinte du VST3 installé ont été
revérifiés après le passage.

La banque de trois résonances est isolée. `source/dsp/Formant.h` est le seul ajout au moteur.
Aucune inclusion dans le produit. Le filtre reste à cinq choix et le registre à 782 paramètres.
Les fichiers du plugin, de l’interface et des tests historiques sont inchangés depuis le § 16.
L’arbre source de F1 est `4ad55845f8b988345155017b49035990ddb9db59`, celui du plugin
`7e71356ada17bbc4703234684ee377751c5c3ceb`. Le verrou reste au § 16. Aucune installation ni publication.

Le [journal](../DA-CYBERNETIC-DAY/DECISIONS.md) au commit `44cd5265` confirme la validation de
[l’inventaire](FORMANT-INVENTAIRE.md) par Claude à 19 h 57. Le rebasage de `b10a985c` en `55ce9fc3` conserve
son contenu. [Déclaration avant mesure](../REMISE-EN-ORDRE-CI.md) selon le [plan, § 6 et 7](FORMANT-PLAN.md).
Aucun retrait. Les cinq fichiers dans `tests/formant/` servent aux preuves privées indépendantes du lanceur.

## Référence avant modification du produit

Export propre de `145c2eef`, mêmes arbres source et plugin que `447d450e`. Compilation Release arm64
sur le Mac M4 Max du propriétaire, macOS 26.5.2, Apple clang 21, CMake 4.5.1, JUCE 9.0.6.
Les pilotes du § 16 ont produit 216 rendus et états, quatre variantes de 216 avec les contrôles de trajets,
104 rendus de sûreté et 84 du corpus. Les 216 rendus initiaux et les 188 protégés correspondent aux
sorties privées de TRAJETS T3. Les 216 états correspondent aussi à métadonnées d’écriture égales.
Les quatre relevés de sûreté du passage 447d450e-1 ont les empreintes attendues et 927 lignes SHA-256.

Le nouveau pilote a enregistré 6 336 scènes, soit les sept presets d’usine et les 125 triplets,
aux quatre fréquences, trois qualités et deux tailles de bloc, en direct et en export.
Il conserve les mots audio, la latence, les événements et l’état initial. Le codec du § 16
a relu les 500 fichiers (125 triplets, deux portées, avec et sans trajet). L’hôte JUCE a chargé le VST3
de l’export, vérifié les trois TYPE non automatisables et enregistré les 125 blocs d’état et leurs presets.
Chaque bloc a été contrôlé par décodage du composant VST3 et lecture des libellés de l’hôte à 48 kHz, bloc 64.
Les relectures croisées avec F2 restent à faire.

Le manifeste privé couvre 3 140 fichiers mis en lecture seule. SHA-256
`341af53a53751b1c281d5e97fe008bf20e38270ac0eee6b1fcc8ef5614a81566`.
Le contrôle de ce manifeste précède les séries isolées. Les fichiers restent sur le Mac.

## Épreuves de la banque isolée

Les douze séries couvrent 44,1, 48, 88,2 et 96 kHz en Eco, Normal et High. Les fréquences moteur
vont de 48 à 192 kHz. La banque travaille en double précision. Le banc utilise sa propre table et
un autre calcul d’intégration trapézoïdale. Première compilation du banc interrompue, accolade manquante
à la fin de l’espace de noms anonyme de Bandes.cpp. Fermeture ajoutée avant main, puis compilation
et mesure des douze séries intégrales. Aucun résultat de mesure à écarter.

| Contrôle isolé | Limite | Pire valeur observée |
|---|---|---|
| FO-HZ, 236 520 bandes sur deux canaux | ±max(1 Hz, 0,25 % de la cible) | 0,011313 Hz |
| Gain de crête | ±0,1 dB | 0,00006032 dB |
| Largeur à demi-puissance | ±3 % | 0,094 % |
| Somme complexe, 1 105 920 points | 0,0001 | 2,44 × 10⁻¹³ |
| FO-GLISSE, 108 812 664 positions | erreur ≤ 10⁻⁶ de course | 0 |
| Raccord des segments | 10⁻⁶ Hz | 4,55 × 10⁻¹³ Hz |
| Amplitude et différence successive | 10⁻⁵ et 2 × 10⁻⁵ | 4,03 × 10⁻¹⁶ et 2,43 × 10⁻¹⁷ |
| FO-STABLE, crête de la quatrième seconde à 75 Hz | inférieure à 10⁻⁵ | 3,30 × 10⁻¹⁷ |

Chaque impulsion est observée deux secondes. Recherche du pic à moins de 0,05 Hz et des bords
à moins de 0,01 Hz. La somme des amplitudes absolues omises lors du calcul de Fourier reste sous 10⁻¹³.
En Linked les réponses identiques des deux canaux sont comparées échantillon par échantillon avant
une transformée commune. En Dual Mono les deux réponses sont mesurées séparément. Zéro transfert
sur le canal non excité. Les trois pics locaux de la somme se trouvent dans leurs fenêtres de ±3 %
à RES maximal. Les sept milieux, SHIFT ±12, KEY 0/0,5/1, SPREAD 0/0,5/1 et les butées ±24 sont couverts.

Rampes aller-retour sur 7 s et 70 ms, puis sauts aux limites de course, RES 20 et 100 %, sinus, bruit
déterministe et dent de scie à −18 dBFS. La trajectoire reste monotone par sens, avec vitesse bornée
à une course par 5 ms. Un saut direct est détecté. Sur 60 secondes par série, les trois banques stéréo
à RES maximal ont produit des valeurs finies pendant 76 896 000 trames moteur, notes extrêmes,
balayages rapides et impulsions. Les mesures d’intégration dans les trois emplacements, les événements
d’hôte, les modulations, ARM, PANIC, la sortie protégée et l’écoute appartiennent à F2.

## Témoins Reason à préparer sur le § 16

Procédure communiquée pour Claude. Le VST3 installé a pour empreinte SHA-256
`ec6b78d4d568fb8fed1a4248fbd137676108c0f3208d092c2a24fe6fa1f7cfcd`.
Avant toute installation Formant, préparer un dossier privé Formant-Reason-447d450e avec cinq sous-dossiers.
L’ordre des chiffres est WT, FM, GLOBAL. 0 Off, 1 Multimode, 2 Comb, 3 Nonlinear, 4 Modal.

| Dossier | WT | FM | GLOBAL |
|---|---|---|---|
| 012 | Off | Multimode | Comb |
| 123 | Multimode | Comb | Nonlinear |
| 234 | Comb | Nonlinear | Modal |
| 340 | Nonlinear | Modal | Off |
| 401 | Modal | Off | Multimode |

Pour chacun, morceau vide, instance neuve Init, TENSOR OFF, 120 BPM en 4/4 sans boucle.
Noter fréquence et tampon, identiques pour les cinq. Placer la note MIDI 60, vélocité 100,
de 2.1.1.0 à 3.1.1.0. À l’arrêt en 1.1.1.0, capturer les trois choix et l’absence des trois TYPE
dans les paramètres automatisables. Sauver le preset interne et le morceau au nom du triplet.
Lire de 1.1.1.0 à 5.1.1.0, arrêter, capturer les choix puis exporter cet intervalle en WAV stéréo
sans normalisation ni dithering. Revenir au début, fermer, rouvrir le morceau et contrôler le preset
sur une instance neuve. Conserver les originaux et signaler tout écart. La recette de Claude dans Reason
reste distincte des contrôles du banc VST3.

## Arrêt avant F2 · HR-01

Décision du propriétaire pendant le passage F1, « Attendre la relecture de Claude (Recommandé) ».
Aucune modification de HR-01 ni du registre, aucune mesure F2.

Dans [test_g41.cpp, lignes 114 à 137](../../tests/core/test_g41.cpp#L114-L137), HR-01 initialise
un seul générateur de nombres pseudo-aléatoires, graine 0x4801, avant sa boucle de 50 sons.
À chaque son, il parcourt tout le registre et tire une valeur pour chaque paramètre flottant.
Le § 16 en contient 529. F2 en aurait 535. Dès le deuxième son, le premier réglage prendrait
le tirage 536 au lieu du 530. Le décalage atteindrait 294 tirages au début du dernier son.
Le test pourrait donc rester vert tout en perdant 49 configurations historiques. C’est une conséquence
de la boucle de préparation, indépendante de la fonction RANDOM du produit.

Proposition soumise à Claude, ajouter ce seul bloc à la liste fermée après décision et déclaration
préalable. Conserver intégralement les 50 configurations historiques sur le vrai registre, en tirant
les 529 flottants des indices 0 à 781 avec le flux actuel, et en laissant les six ajouts à leur défaut.
Contrôler séparément 50 configurations étendues incluant les six nouvelles valeurs. Même durée de
24 000 trames par son, mêmes notes, mêmes plafonds de gain et mêmes exigences dans les deux séries,
zéro engagement ELP et crête strictement inférieure à 16. Aucun changement de témoin ou de seuil.

# CROSS · Rapport A4 du 19 décembre 2026

Le Mac a refusé la dernière version de CROSS parce que le compteur PANIC a augmenté après un relâchement prévu hors du bouton.

## RAPPORT POUR CLAUDE

**Arrêt A4.** A5 PROCESS, A6 MODULATION et A7 MATRIX ne sont pas commencés. Aucun envoi distant. Aucun changement de source/, plugin/, tests/known_failures.txt ou des seuils. Les deux passages restent inscrits au [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md).

| Commit mesuré | Passage | Anciens contrôles du wrapper | U1 | Bilan sur 702 résultats |
|---|---|---|---|---|
| d03c955eaabfe4486a934d723c340424d3f9279d | [d03c955e-1](../TENSOR/PASSAGES-MAC/d03c955e-1/resultats.txt) CONFORME en 1 165 s | 320/340 | 20/20 | 674 PASS, 28 FAIL historiques |
| 6f522fb2018dc5ce8f71f37c1c566fca734ff519 | [6f522fb2-1](../TENSOR/PASSAGES-MAC/6f522fb2-1/resultats.txt) REFUS en 1 164 s | 319/340 | 20/20 | 673 PASS, 29 FAIL dont PANIC-SAFE nouveau |

La dernière version est celle à examiner. La première n’incluait pas toute l’aide du poussoir. Le second passage porte sur un nouveau commit. Aucune relance du refus.

### PANIC-SAFE · décision à prendre

Le [contrôle](../../tests/wrapper/GestureTests.cpp#L1777) relève le nombre cumulé de PANIC depuis le départ, chaque fois après un bloc de 256 échantillons à 48 kHz. Le bouton porte toujours le bon nom et son rendu de sûreté R1.

| Action envoyée au pair de test JUCE | Attendu et constaté sur d03c955e | Constaté sur 6f522fb2 |
|---|---|---|
| Survol puis molette au centre | 0 | 0 |
| Appui au centre, glissement et relâchement 80 px plus bas | 0 | 1 |
| Retour au centre et clic | 1 | 2 |

Le dernier clic a ajouté une seule activation. L’activation de trop est déjà présente à la mesure précédente. Le test ne lit pas le compteur entre appui, mouvement et relâchement. Il ne prouve donc pas à quel instant exact elle s’est produite. Les 21 relevés officiels précédents contenant PANIC-SAFE et les deux parcours préparatoires A4 indiquent tous 0, 0, 1.

Entre les deux passages, les seuls fichiers de produit ou de test modifiés sont [HelpBubbles.cpp](../../ui/HelpBubbles.cpp) pour les composants marqués u1Push de la grille, et [U1Tests.h](../../tests/wrapper/U1Tests.h) pour vérifier les trois zones dans les deux langues. Les contrôles U1 se déroulent après PANIC-SAFE. La seule modification A4 de GestureTests.cpp, antérieure au premier passage, porte sur le nombre de contextes dans TRK-G. Le bouton PANIC, son branchement et runPanicSafety sont inchangés.

Le [bouton](../../ui/MainEditor.cpp#L491) transmet onClick à requestPanic. Le [processeur](../../plugin/PluginProcessor.cpp#L299) consomme cette demande au bloc suivant et injecte AllSoundOff. Le [compteur](../../source/engine/Engine.cpp#L2402) est incrémenté au traitement de cet événement. Dans JUCE 9.0.6, juce_Button.cpp lignes 484 à 519, mouseUp tient compte des états précédents isDown et isOver. Pour une souris, isMouseSourceOver interroge isMouseOver(). Le banc injecte des positions converties en coordonnées du pair. Sa pause avance seulement l’horodatage synthétique. Le journal ne donne pas les coordonnées effectivement reçues, les états au glissement ni l’instant du rappel. Une divergence du survol est une hypothèse. La préparation du banc comme cause unique reste à démontrer. Aucune conclusion sur un geste réel dans Reason.

**Proposition pour la relecture.** Autoriser un diagnostic sur copie du seul parcours PANIC-SAFE et de son contexte immédiat, hors passage officiel. Relever les positions injectées et reçues, la cible, la position du pointeur vue par JUCE, les états survol et appui, les rappels et le compteur de chaque bloc. Comparer les deux commits à séquence identique. Conserver les attentes 0, 0, 1. Si la préparation seule est prouvée fautive, déclarer la correction de préparation avant mesure selon la règle 4. Dans tout autre cas, soumettre les faits avant modification. Aucun changement ni nouvel essai du contrôle depuis le refus.

### Autres résultats

Sur les deux passages, cœur 238/246, TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17, verrou 3/3, hôte VST3 5/5, FM-INTERACTIONS et INV-01 réussis. Aucun résultat absent. Les 28 échecs déjà présents en A3 restent visibles. Seul PANIC-SAFE s’y ajoute. Le dernier wrapper a effectué 12 939 835 vérifications élémentaires avec 39 échecs regroupés en 21 critères en échec. Son 24/24 identique, latence comprise. Temps réel 22 056 blocs, aucune allocation ou libération. Navigation 1 920 vues et 261 sélections Inspector sans écriture. Les 782 identifiants sont vérifiés.

RM-LAY-01 passe 26 cas et RM-LAY-02 en passe 22. RM-TAB-01 et RM-COST-01 passent, CROSS à zéro repeint sur les trois onglets au repos. UI04-CLIP reste historique avec 29 troncatures, zéro hors parent et 26 chevauchements contre 45, 0 et 26 en A3. MO-RING-GAP-01 conserve les défauts historiques, 9 sorties, 49 noms et 80 croisements contre 48, 96 et 88 en A3. Les résultats propres à CROSS figurent ci-dessous. DAY_MOD_RINGS passe 81/81 et DAY_WORKFLOW termine à zéro erreur.

## A4 sur la branche de développement

Le 19 décembre, le dépôt local a été actualisé par git pull --rebase --autostash jusqu’à 0dc28bb0. Branche feature/arch-g4-full-development. Aucun envoi distant, binaire ou installateur. Le propriétaire garde la main sur la publication.

[Les bulles bilingues de CROSS](U1-A4-BULLES.md) sont à relire par Claude. 53 fiches reprises, deux adaptées et quinze nouvelles. Les contrôles portent aussi sur la nouvelle ligne de geste du poussoir. La table commune contient 1 262 fiches. Le catalogue des noms passe de 3 444 à 3 498 entrées. Les 54 ajouts correspondent aux 35 commandes INTENSITY, cinq sélecteurs et quatorze choix.

### Utilisation et témoins

- WT → FM conserve quatre leviers en double présentation. FM → WT propose 35 couples. Le clic sur le fond sélectionne la liaison sans changer le son ou l’historique. Une pression sur le bouton ouvre ou ferme la liaison. Un glissement dose sans basculer. Espace bascule aussi la liaison. Le grand cadran et la case suivent le même paramètre. Vérifications sur les 35 couples, 105 annulations et quatre cartes AUDIO.
- X2 porte la mention DEMO. Les deux rendus privés commencent sur le même état, la même graine et la même note 57 à 48 kHz. La copie sans le sens choisi garde l’ordre et les retards. Sur les deux sens, comparaison avec un moteur témoin commandé par la table de routage, 2 048 points identiques et deux cas neutres.
- X4 ne demande le profil 4 que pour AUDIO visible en mode réactif. Les deux entrées stéréo, le dosage et les deux sorties viennent des sept voies avant GLOBAL. Les cartes appliquent chaque loi à gauche et à droite avant la moyenne. Le signal choisi vient directement du moteur. Comparaison sur 24 fenêtres de 512 points, quatre modes, deux sens et trois dosages, côtés opposés. Absence de hauteur et fin de demande éprouvées.
- 32 rangées locales à quatre zooms, Inspector ouvert et fermé, 288 clics intérieurs, 128 extérieurs, 96 focus et 576 lectures bilingues. Les 14 positions des cinq sélecteurs ont été parcourues au clavier avec vérification hôte, annulation et rétablissement.

### Adaptations déclarées et premiers résultats conservés

Détail et fichiers dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md), sous U1 A4.

1. Bulles. T5, T5b et R2P gardent les préfixes historiques et contrôlent les ajouts. Intégration autorisée avant relecture. Le générateur des aides n’a pas remplacé les anciens textes.
2. Recalages. La première vue laissait 1 px de trop en hauteur. À 1 440 × 900 le contenu passe de 1 414 × 776 à 1 424 × 775, de six défilements à zéro. Le titre WAVE › HARMONICS dispose de 110 px au lieu de 88, le badge DEMO est à côté. La colonne FREQ rappelle le mode sélectionné. Les noms de CROSS LVL et des quatre poids du BUS prenaient 9,35 et 9,34 px sur 6. Ils ont désormais 10 px. Les diamètres fixes passent de 42 à 35 px et de 41 à 34 px. Centres locaux (46, 39) et (52, 38,5) inchangés. Sur 82 présentations, 246 points à midi, aucun masqué, 246 prises annulées, zéro contact, troncature ou déplacement. Le relevé historique des noms est conservé séparément.
3. Comportements rétablis. Le centre grisé et le verrou suivent WAVETABLE. La première série animée AUDIO a bloqué à la troisième chauffe de U1-COUT-01. Une copie de diagnostic a constaté la commande 772 intacte, la même banque et un paquet de 64 dates non lu. Comme sur WAVETABLE, la file est lue à chaque rafraîchissement visible, au plus 256 paquets. L’intervalle de 100 ms et le changement minimal d’un pixel régissent le dessin. Les 24 séries ciblées passent sans invalidation au repos sur 6 × 60 rafraîchissements.
4. Préparation. Accès aux 37 contextes CROSS, 76 hors TENSOR et 80 avec TENSOR. Les premières attentes de RM-LAY-01, UI04-ALIAS et AX-01 omettaient des présentations. Les décomptes prennent les 26 visites, 56 alias dont 47 TENSOR et 1 150 états sans changer les comparaisons. COV-R1 couvre 912 visites hors TENSOR et 48 dans TENSOR. TEL-INV compte 102 lectures dans 17 fichiers. Le premier témoin isolé X4 a rencontré un accès nul dans crossReadings, confirmé par le rapport macOS du banc quick. La file factice est désormais réservée avant le premier dépôt. Le banc ciblé de navigation, gestes et signaux termine avec 119 443 contrôles réussis.
5. Textes. Au premier B204, 14 absences, zéro non appliquée et 26 hors table. La carte N38 reprend le titre CROSS AUDIO au registre et les dix correspondances de positions de l’inventaire sont vérifiées. P1 retrouve les 424 occurrences, 184 appliquées et 240 retraits antérieurs, zéro absence. B204-APPLY revient au détail A3 de 3 / 0 / 26.
6. Formes. Les anciens contrôles rejoignent le levier de la liaison sélectionnée. Les 35 poussoirs et les cinq sélecteurs conservent leurs identifiants. Le premier CROSS_LEVER passe 488/488. CROSS_OFF passe 185/185. Le contrôle de polarité passe.


### Dernier complément d’aide

La vérification du catalogue après le premier passage a montré que la phrase sur la couronne violette n’était pas utilisée sur le disque. Règle 1, intervention déclarée. Le poussoir conserve la fiche du paramètre et reçoit la phrase complète du plan. Le fond explique la sélection et la valeur conserve le geste court. Les 35 triplets en français et anglais passent U1-HELP-01. Le banc ciblé élargi termine à 153 665 vérifications réussies, dont les 72 configurations de taille, zoom et Inspector. RP-TXT-01 et RP-GEST-01 gardent leurs résultats historiques.

### Coût du tracé CROSS sur le dernier passage

C1 désigne WT → FM, C2 FM → WT et C3 AUDIO. Trois chauffes et 30 dessins par ligne. Le tampon est celui du dessin en octets. La cadence est la capacité calculée à partir de la médiane. Le pire 95e centile animé est de 23,249 ms pour C2 à 64 liaisons et ×2, sous 33,33 ms. Il était de 24,577 ms au premier passage.

| Vue | Liaisons | Échelle | État | Tampon | Médiane ms | P95 ms | Maximum ms | Hz |
|---|---:|---:|---|---:|---:|---:|---:|---:|
| C1 | 1 | ×1 | repos | 4414400 | 3,969 | 4,089 | 4,160 | 251,9 |
| C1 | 1 | ×1 | animé | 4414400 | 5,355 | 5,482 | 5,580 | 186,7 |
| C1 | 1 | ×2 | repos | 17657600 | 9,848 | 9,991 | 10,050 | 101,5 |
| C1 | 1 | ×2 | animé | 17657600 | 11,329 | 11,461 | 11,475 | 88,3 |
| C2 | 1 | ×1 | repos | 4414400 | 11,461 | 11,735 | 11,867 | 87,3 |
| C2 | 1 | ×1 | animé | 4414400 | 12,865 | 13,045 | 13,064 | 77,7 |
| C2 | 1 | ×2 | repos | 17657600 | 20,091 | 20,407 | 20,433 | 49,8 |
| C2 | 1 | ×2 | animé | 17657600 | 21,482 | 21,693 | 21,819 | 46,6 |
| C3 | 1 | ×1 | repos | 4414400 | 1,764 | 1,840 | 1,865 | 567,0 |
| C3 | 1 | ×1 | animé | 4414400 | 1,909 | 1,999 | 2,019 | 523,9 |
| C3 | 1 | ×2 | repos | 17657600 | 5,875 | 5,976 | 5,994 | 170,2 |
| C3 | 1 | ×2 | animé | 17657600 | 6,035 | 6,296 | 7,635 | 165,7 |
| C1 | 64 | ×1 | repos | 4414400 | 6,065 | 6,163 | 6,569 | 164,9 |
| C1 | 64 | ×1 | animé | 4414400 | 7,674 | 8,009 | 8,146 | 130,3 |
| C1 | 64 | ×2 | repos | 17657600 | 12,439 | 12,803 | 13,076 | 80,4 |
| C1 | 64 | ×2 | animé | 17657600 | 14,050 | 14,615 | 14,662 | 71,2 |
| C2 | 64 | ×1 | repos | 4414400 | 12,337 | 12,533 | 12,680 | 81,1 |
| C2 | 64 | ×1 | animé | 4414400 | 14,079 | 14,289 | 14,356 | 71,0 |
| C2 | 64 | ×2 | repos | 17657600 | 21,067 | 21,616 | 22,003 | 47,5 |
| C2 | 64 | ×2 | animé | 17657600 | 22,892 | 23,249 | 23,576 | 43,7 |
| C3 | 64 | ×1 | repos | 4414400 | 1,766 | 1,876 | 1,942 | 566,3 |
| C3 | 64 | ×1 | animé | 4414400 | 1,920 | 2,042 | 2,055 | 520,8 |
| C3 | 64 | ×2 | repos | 17657600 | 5,925 | 6,123 | 6,162 | 168,8 |
| C3 | 64 | ×2 | animé | 17657600 | 6,097 | 7,037 | 7,066 | 164,0 |

Les empreintes SHA-256 recalculées correspondent au registre. Les deux archives brutes restent sur le Mac. Dans chacun des deux relevés de dépôt, un chemin personnel et un préfixe temporaire ont été masqués, sept fins de ligne nettoyées. Les résultats sont inchangés.

Aucune demande de publication pour cette version refusée. La commande d’essai de fin de chantier reste différée jusqu’à la conformité des pages.

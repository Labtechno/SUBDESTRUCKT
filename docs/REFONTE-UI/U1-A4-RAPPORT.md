# CROSS · Rapport A4 du 19 décembre 2026

CROSS passe les contrôles du Mac après isolation de la souris réelle dans le banc de PANIC.

## RAPPORT POUR CLAUDE

**A4 conforme sur 3c3287b8-1.** PANIC-SAFE donne 0, 0, 1. Aucun nouvel échec. Aucun envoi distant. Aucun changement de source/, plugin/, tests/known_failures.txt ou des seuils. Les trois passages, dont le refus, restent inscrits au [registre](../TENSOR/PASSAGES-MAC/REGISTRE.md).

| Commit mesuré | Passage | Anciens contrôles du wrapper | U1 | Bilan sur 702 résultats |
|---|---|---|---|---|
| d03c955eaabfe4486a934d723c340424d3f9279d | [d03c955e-1](../TENSOR/PASSAGES-MAC/d03c955e-1/resultats.txt) CONFORME en 1 165 s | 320/340 | 20/20 | 674 PASS, 28 FAIL historiques |
| 6f522fb2018dc5ce8f71f37c1c566fca734ff519 | [6f522fb2-1](../TENSOR/PASSAGES-MAC/6f522fb2-1/resultats.txt) REFUS en 1 164 s | 319/340 | 20/20 | 673 PASS, 29 FAIL dont PANIC-SAFE nouveau |
| 3c3287b8e1ff9bd1a4dd4570d17cc19a6e8a7f95 | [3c3287b8-1](../TENSOR/PASSAGES-MAC/3c3287b8-1/resultats.txt) CONFORME en 1 165 s | 320/340 | 20/20 | 674 PASS, 28 FAIL historiques |

### PANIC-SAFE · cause reproduite sur copie puis correction du banc

Décision du 19 décembre à 8 h 35. Les [bulles CROSS](U1-A4-BULLES.md) sont conformes après relecture de Claude. La mise à jour par git pull --rebase --autostash a replacé les trois commits locaux sur 124ba422. Les arbres du produit et des tests de 81591113, bd4c9894 et 5b7c950b sont respectivement ceux de d03c955e, 6f522fb2 et e4b21b01.

Le banc envoie les mouvements à une fenêtre virtuelle. Sur Mac, JUCE consulte aussi le vrai pointeur au moment de décider si la souris survole encore le bouton. Quand PANIC tombe sous ce pointeur, un geste simulé hors de la touche peut déclencher son action.

J’ai repris les objets Release du passage refusé hors du dépôt. Un observateur sur copie a relevé les positions reçues, le survol, l’état enfoncé, les appels de onClick et les compteurs d’origine. J’ai comparé les deux versions de HelpBubbles.cpp, chacune sur le scénario seul puis après runTrackContract. Dans chaque série, j’ai placé le pair factice à son emplacement initial puis décalé son origine pour obtenir les positions relatives +80, 0, −80, 0 et +80 px du pointeur par rapport au centre. Aucun déplacement de la souris du propriétaire.

| Préparation sur copie | Cas | Glissement reçu | Survol et bouton enfoncé après glissement | Compteurs cumulés |
|---|---:|---|---|---|
| Origine initiale ou pointeur décalé hors touche | 16 | (50, 97) | non et non | 0, 0, 1 |
| Bouton centré sous le pointeur physique | 8 | (50, 97) | oui et oui | 0, 1, 2 |
| Même série après isolation du pair | 24 | (50, 97) | non et non | 0, 0, 1 |

La cible de 100 × 34 px reçoit toujours l’appui en (50, 17), le glissement puis le relâchement en (50, 97). Les huit échecs reproduisent le premier rappel au relâchement hors touche, avant le second appui. L’ancien échec TRK-G reste visible dans les séries avec runTrackContract. La position physique exacte lors du passage refusé n’avait pas été enregistrée. La reproduction indépendante des aides et la lecture du code établissent la dépendance du banc.

Dans JUCE 9.0.6, juce_Button.cpp lignes 484 à 519, mouseDrag met à jour l’état avec isMouseSourceOver. Pour la souris, Component::isMouseOver (juce_Component.cpp ligne 3229) appelle getScreenPosition. juce_MouseInputSourceImpl.h lignes 90 à 101 et juce_Windowing_mac.mm ligne 246 conduisent à la position courante donnée par NSEvent. mouseUp utilise les états antérieurs à sa propre mise à jour.

Règle 4 déclarée dans [REMISE-EN-ORDRE-CI](../REMISE-EN-ORDRE-CI.md) avant contre-épreuve. Seul [runPanicSafety](../../tests/wrapper/GestureTests.cpp#L1777) décale son hôte invisible juste à droite de tous les écrans avant la première lecture.

```cpp
r.host->setTopLeftPosition(juce::Desktop::getInstance().getDisplays().getTotalBounds(false).getRight() + 1, r.host->getY());
```

Le pair reçoit les mêmes actions JUCE aux mêmes coordonnées locales. Le bouton, les bulles, le son, les mesures et la condition de réussite restent identiques. Les 24 cas corrigés ont chacun un seul rappel au clic franc. Aucune modification du produit. Le refus reste au bilan, sans relance du SHA refusé.

### Autres résultats

Sur les trois passages, cœur 238/246, TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17, verrou 3/3, hôte VST3 5/5, FM-INTERACTIONS et INV-01 réussis. Aucun résultat absent. Les 28 échecs déjà présents en A3 restent visibles. Seul le second passage ajoute PANIC-SAFE. Le dernier wrapper a effectué 12 939 835 vérifications élémentaires avec 38 échecs regroupés en 20 critères en échec. Son 24/24 identique, latence comprise. Temps réel 22 056 blocs, aucune allocation ou libération. Navigation 1 920 vues et 261 sélections Inspector sans écriture. Les 782 identifiants sont vérifiés.

RM-LAY-01 passe 26 cas et RM-LAY-02 en passe 22. RM-TAB-01 et RM-COST-01 passent, CROSS à zéro repeint sur les trois onglets au repos. UI04-CLIP reste historique avec 29 troncatures, zéro hors parent et 26 chevauchements contre 45, 0 et 26 en A3. MO-RING-GAP-01 conserve les défauts historiques, 9 sorties, 49 noms et 80 croisements contre 48, 96 et 88 en A3. Les résultats propres à CROSS figurent ci-dessous. DAY_MOD_RINGS passe 81/81 et DAY_WORKFLOW termine à zéro erreur.

## A4 sur la branche de développement

Le 19 décembre, le dépôt local a été actualisé par git pull --rebase --autostash jusqu’à 0dc28bb0. Branche feature/arch-g4-full-development. Aucun envoi distant, binaire ou installateur. Le propriétaire garde la main sur la publication.

[Les bulles bilingues de CROSS](U1-A4-BULLES.md) sont validées par Claude. 53 fiches reprises, deux adaptées et quinze nouvelles. Les contrôles portent aussi sur la nouvelle ligne de geste du poussoir. La table commune contient 1 262 fiches. Le catalogue des noms passe de 3 444 à 3 498 entrées. Les 54 ajouts correspondent aux 35 commandes INTENSITY, cinq sélecteurs et quatorze choix.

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

C1 désigne WT → FM, C2 FM → WT et C3 AUDIO. Trois chauffes et 30 dessins par ligne. Le tampon est celui du dessin en octets. La cadence est la capacité calculée à partir de la médiane. Le pire 95e centile animé est de 23,268 ms pour C2 à 64 liaisons et ×2, sous 33,33 ms. Il était de 24,577 ms au premier passage.

| Vue | Liaisons | Échelle | État | Tampon | Médiane ms | P95 ms | Maximum ms | Hz |
|---|---:|---:|---|---:|---:|---:|---:|---:|
| C1 | 1 | ×1 | repos | 4414400 | 3,975 | 4,127 | 4,205 | 251,6 |
| C1 | 1 | ×1 | animé | 4414400 | 5,363 | 5,540 | 5,605 | 186,5 |
| C1 | 1 | ×2 | repos | 17657600 | 9,878 | 10,024 | 10,143 | 101,2 |
| C1 | 1 | ×2 | animé | 17657600 | 11,301 | 11,433 | 11,567 | 88,5 |
| C2 | 1 | ×1 | repos | 4414400 | 11,315 | 11,600 | 11,602 | 88,4 |
| C2 | 1 | ×1 | animé | 4414400 | 12,787 | 12,859 | 12,951 | 78,2 |
| C2 | 1 | ×2 | repos | 17657600 | 20,087 | 23,527 | 24,399 | 49,8 |
| C2 | 1 | ×2 | animé | 17657600 | 21,714 | 21,941 | 22,077 | 46,1 |
| C3 | 1 | ×1 | repos | 4414400 | 1,778 | 1,867 | 1,940 | 562,5 |
| C3 | 1 | ×1 | animé | 4414400 | 1,902 | 2,014 | 2,036 | 525,7 |
| C3 | 1 | ×2 | repos | 17657600 | 5,890 | 6,037 | 6,108 | 169,8 |
| C3 | 1 | ×2 | animé | 17657600 | 6,059 | 6,250 | 7,581 | 165,0 |
| C1 | 64 | ×1 | repos | 4414400 | 6,053 | 6,219 | 6,259 | 165,2 |
| C1 | 64 | ×1 | animé | 4414400 | 7,615 | 8,033 | 8,081 | 131,3 |
| C1 | 64 | ×2 | repos | 17657600 | 12,329 | 12,522 | 12,707 | 81,1 |
| C1 | 64 | ×2 | animé | 17657600 | 13,915 | 14,334 | 14,386 | 71,9 |
| C2 | 64 | ×1 | repos | 4414400 | 12,331 | 12,602 | 13,033 | 81,1 |
| C2 | 64 | ×1 | animé | 4414400 | 14,008 | 14,242 | 14,257 | 71,4 |
| C2 | 64 | ×2 | repos | 17657600 | 21,169 | 21,527 | 21,651 | 47,2 |
| C2 | 64 | ×2 | animé | 17657600 | 22,961 | 23,268 | 23,290 | 43,6 |
| C3 | 64 | ×1 | repos | 4414400 | 1,771 | 1,910 | 1,947 | 564,5 |
| C3 | 64 | ×1 | animé | 4414400 | 1,911 | 1,961 | 2,043 | 523,2 |
| C3 | 64 | ×2 | repos | 17657600 | 5,855 | 5,994 | 5,995 | 170,8 |
| C3 | 64 | ×2 | animé | 17657600 | 6,027 | 6,156 | 7,156 | 165,9 |

Les trois empreintes SHA-256 recalculées correspondent au registre. L’empreinte de 3c3287b8-1.tar.gz est 37e65e0bd093e6e98a3cdb2199620e0175fa31774290c6b44e17be894cb6953e. Chaque relevé du dépôt masque un chemin personnel et un préfixe temporaire et nettoie sept fins de ligne. Les archives brutes restent sur le Mac. Aucun binaire publié.

# TENSOR · T5b · Choix du fondu à la coupure et au retour

16 décembre 2026 · [Décision de 12 h 26](../DA-CYBERNETIC-DAY/DECISIONS.md) · [Consigne](CONSIGNE-CODEX-T5B.md) · [Mesure initiale](T5B-RAPPORT.md) · [Plan autorisé](T5B-PLAN.md)

**5 et 12 ms respectent le seuil sur les 32 comparaisons de coupure et les 32 comparaisons complémentaires de retour.** 5 ms est la plus courte des deux durées essayées. La coupure nette dépasse le seuil 32 fois dans chaque sens sur la scène de mesure. Ce sont des simulations hors ligne. Le produit reste inchangé depuis l’arrêt.

## Écoute sur téléphone

Choisissez un volume confortable et gardez-le pendant les comparaisons. Chaque lien ouvre un WAV de 1,28 s. Comparez les versions d’une même colonne. [Les huit fichiers](T5B-FONDU/) pèsent ensemble 2 949 472 octets.

| Version | Note de mesure | Volume puis timbre |
|---|---|---|
| Relâchement ordinaire | [Mesure A](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/01-mesure-a-relachement-ordinaire.wav) | [Cross Metal A](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/02-cross-metal-volume-puis-timbre-a-relachement-ordinaire.wav) |
| Coupure nette | [Mesure B](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/01-mesure-b-coupure-nette.wav) | [Cross Metal B](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/02-cross-metal-volume-puis-timbre-b-coupure-nette.wav) |
| Fondu de 5 ms | [Mesure C](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/01-mesure-c-fondu-05-ms.wav) | [Cross Metal C](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/02-cross-metal-volume-puis-timbre-c-fondu-05-ms.wav) |
| Fondu de 12 ms | [Mesure D](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/01-mesure-d-fondu-12-ms.wav) | [Cross Metal D](https://raw.githubusercontent.com/Labtechno/SUBDESTRUCKT/refs/heads/feature/arch-g4-full-development/docs/TENSOR/T5B-FONDU/02-cross-metal-volume-puis-timbre-d-fondu-12-ms.wav) |

- **Mesure.** Deux notes brèves pour la coupure, puis deux notes tenues pour le retour. Les instants à comparer sont 0,043 et 0,363 s, puis 0,683 et 1,003 s. Le témoin A relâche simplement les deux premières notes et laisse les deux suivantes au clavier sans modulation.
- **Cross Metal.** Vous entendez deux fois le même motif. La courbe D agit sur le volume dans la première moitié, puis sur la position Y de la table d’ondes, qui change le timbre, à partir de 0,640 s. Les bascules interviennent à 0,128 et 0,256 s, puis à 0,768 et 0,896 s. Dans A, la liaison reste en place pendant le relâchement et la deuxième note.
- Chaque version garde le niveau du moteur. Le changement de volume fait partie de la comparaison. Les fichiers sont en stéréo PCM 48 kHz, 24 bits, sans normalisation, limiteur ajouté, compression ni écrêtage. Les crêtes les plus hautes sont à −14,14 dBFS pour la mesure et −8,86 dBFS pour Cross Metal.

**Quel passage préférez-vous à l’écoute, à la coupure comme au retour ?**

- [ ] Coupure nette
- [ ] Fondu de 5 ms
- [ ] Fondu de 12 ms

La référence A aide à entendre le relâchement. Le choix reste ouvert. Garder la coupure nette demanderait une décision distincte sur le dépassement constaté. Le seuil actuel la refuse. Dans tous les cas, attendre la relecture du chef de projet avant de reprendre le code.

## Ce qui changerait pendant la bascule

La note de TENSOR reçoit son relâchement ordinaire dès le premier échantillon. Le clavier, la pédale, les autres liaisons, les gestes manuels de câblage et la lecture entre les bascules gardent leurs règles. Seule la **contribution finale de chaque liaison qui cite A, B, C ou D en Source ou en Via** passe progressivement d’un état à l’autre. Une ligne portant les deux est traitée une seule fois. La source et le masque de lecture passent immédiatement à zéro sur OFF. Aucun fondu global du son, aucun retard du Note Off, aucun nouveau réglage.

**Durée unique dans les deux sens.** Pour la durée choisie `d` en millisecondes et la fréquence hôte `F`, prendre `N = max(1, floor(F × d / 1000 + 0,5))` intervalles. Arrondir les demi-entiers vers le haut. À 44,1 kHz, 5 et 12 ms donnent 221 et 529 intervalles. À 48 kHz, 240 et 576. À 96 kHz, 480 et 1 152. Le premier échantillon du bloc accepté porte l’indice 0. La cible est exacte à N. Aucun redémarrage aux limites de bloc. Pour une destination suréchantillonnée d’un facteur K, parcourir N × K intervalles sur la même durée.

**Forme proposée.** Pour `u = min(1, k/N)`, prendre `s = u³ × (10 + u × (6u − 15))`. Cette courbe a une pente et une courbure nulles aux deux extrémités. Elle évite un angle au départ et à l’arrivée. Son calcul en double est commun aux liaisons d’un même instant. Fixer explicitement les extrémités pour garantir un silence à +0 exact.

- **ON vers OFF.** Mémoriser la dernière contribution réellement appliquée à chaque liaison, après polarité, inversion, courbe, Via, interpolation et lissage propres à la liaison. À k, appliquer cette valeur multipliée par `1 − s`, puis +0 exact à N. Les lectures TENSOR, visites, notes et tirages s’arrêtent immédiatement. Seule cette valeur de départ décroît.
- **OFF vers ON.** Partir de +0 et multiplier par `s` la contribution courante de la liaison calculée selon le transport et les nouvelles visites. À N, reprendre le calcul ON ordinaire directement. Aucune réutilisation d’un ancien point de courbe. Lors d’une visite tardive, l’horloge du fondu ne repart pas.
- **Bascule inverse avant la fin.** Repartir de la contribution effectivement atteinte et aller vers la nouvelle cible sur N intervalles complets avec la même forme. Un état répété, une écriture sans changement ou un bloc vide ne relancent rien. Les deux contextes direct et export gardent des compteurs séparés. Une préparation complète repart de l’état demandé, sans fondu inventé. Un arrêt de sécurité reste prioritaire.
- **MATRIX.** La vue cible et son budget audio prennent effet immédiatement, y compris pour la 17e liaison. Les contributions transitoires s’ajoutent dans des emplacements fixes, sans consommer de place dans le graphe cible. Préserver les compteurs des liaisons indépendantes. Suivre en parallèle les états dépendants des macros dans le graphe cible, y compris le lissage, pour éviter de reporter un ancien point à N. Une suppression manuelle retire immédiatement la ligne et son éventuelle contribution transitoire. Aucun fondu sur les autres lignes en réponse à ce geste.

## Méthode de l’étude

**Provenance.** Base locale `65c7f069`, arbre de l’envoi 2 non publié `fe088b54b90bc72f419e5c517bf6d9064af50bbe`, sous-arbre `source/` `d2d988b794a6b81719c8fa98ed0ea7ec962c324d`. Bibliothèque Release arm64 conservée à l’arrêt, SHA-256 `6457f2fecf7f1373d0fc64d6390418ca562a06570d69c0837056911dccb5b930`. Contrôle du contenu local des sources et bancs après synchronisation à `ede92569`. Les seuls écarts avec cet arbre de travail concernent les documents et tracés intervenus depuis. Le banc temporaire extérieur au dépôt se lie à la bibliothèque sans la modifier. Aucun fichier de produit, test, outil ou registre de retrait changé pour cette étude.

**Gain.** Reprise des scènes de `tests/t5b/Audio.cpp`. Pour chaque bloc de 64 échantillons, le banc relève les deux sorties après décimation et la contribution native en dB. Il recalcule hors ligne le multiplicateur de la liaison, puis applique la garde DC native à 5 Hz avec son historique complet sur chaque canal. Le gain de base reste inchangé. Les versions sans fondu reproduisent les sorties float32 des moteurs témoins. Les extraits de mesure avec liaison reproduisent aussi les 9 728 lignes stéréo de la coupure et du relâchement archivées à 11 h 34. Aucun mélange de deux WAV.

**Coupure de mesure.** Note TENSOR 60, OP1 sinusoïdal à 0,5, WT coupé, gain de base −6 dB, relâchement 5 ms. Première valeur A à D de 44 000, 47 200, 50 400 ou 53 600 sur 65 535. Une ligne vers OutGain à −0,125 de profondeur, en Source ou en Via sur Expression. À l’échantillon 1 024, comparer la coupure au Note Off de même origine avec liaison conservée. Le WAV reprend D en Source à 48 kHz. Les mesures couvrent les quatre pistes et les deux fréquences.

**Retour de mesure.** Même timbre, note 60 tenue au clavier, image de courbes sans Gate TENSOR. Après 1 024 échantillons sur OFF, départ du transport au début du pas. Le témoin garde OFF avec la même note. La première visite produit bien une modulation non nulle sur ON. Les deux sorties ont le même historique jusqu’au front. Ce contrôle supplémentaire évite de confondre une attaque de note avec le retour de la courbe.

**Scène musicale.** Preset 01 Cross Metal du corpus T5, encodé avec l’écrivain `T2-R1-01` avant ajout de la liaison. SHA-256 `9e6aa09bd79be132a7636263d9075458c69d28d9505cc3699a33cb5b6b9ecffd`, identique au relevé du corpus. Banque metal et liaisons LFO1 et Macro1 conservées. Note TENSOR 60, puis 67 au clavier. Courbe D constante à 53 600, vers OutGain à −0,25 puis WtY à +0,60. Dans la seconde moitié, le banc injecte uniquement la contribution calculée dans une liaison d’essai linéaire unitaire à débit audio, avant la synthèse. La table d’ondes et les interactions WT/FM évoluent réellement. Ce montage reproduit bit à bit les deux témoins natifs, relâchement et bascule nette, avant l’essai des durées. Le retour est comparé en plus à une version qui garde OFF après la même descente.

**Contrôle des fichiers.** 61 440 trames par fichier. Conversion directe en PCM signé par arrondi au plus proche sur 24 bits, sans ajustement de niveau. Relecture des octets et contrôle des en-têtes. Toutes les mesures ci-dessous portent sur les float32 du moteur ou de la simulation avant quantification. L’écoute finale appartient au propriétaire.

## Mesures du saut, sans tolérance ajoutée

Pour chaque canal, maximum de la valeur absolue de la différence entre voisins, sur les 127 paires des échantillons 960 à 1 087 inclus. Unité d’amplitude numérique, 1 pour la pleine échelle. Le critère reste `maximum testé ≤ maximum du témoin` sur les valeurs non arrondies. Les tableaux arrondissent à douze décimales. G et D désignent les canaux gauche et droit.

| Sens | Nette | 5 ms | 12 ms |
|---|---:|---:|---:|
| Coupure | 0/32 | 32/32 | 32/32 |
| Retour | 0/32 | 32/32 | 32/32 |

**Pourquoi les deux colonnes de fondu sont égales.** Avec les deux durées, le plus grand écart de la fenêtre a déjà eu lieu avant la bascule, à 1 009 à 48 kHz ou à 961 à 44,1 kHz. Aucune des deux transitions ne le dépasse. Pour la bascule nette, le maximum tombe toujours à 1 024. La montée et la descente ne produisent pas pour autant les mêmes échantillons à 5 et à 12 ms.

**Contrôle prolongé.** Même conclusion en étendant la comparaison jusqu’à 12 ms arrondies au supérieur, plus 64 échantillons et la latence, soit jusqu’à 1 664 à 48 kHz et 1 650 à 44,1 kHz inclus. En isolant les différences à partir du front, le pire rapport au maximum ordinaire initial est de 99,81 % à 5 ms et de 99,52 % à 12 ms à la coupure. Au retour, il vaut respectivement 99,25 % et 99,46 %. La marge est faible. Le banc du produit devra à nouveau tout mesurer sans arrondi.

### Coupure · 32 comparaisons

| kHz | Ligne | Canal | Témoin | Nette | 5 ms | 12 ms |
|---:|---|:---:|---:|---:|---:|---:|
| 48 | Source A | G | 0,003753690165 | 0,039536695927 | 0,003753690165 | 0,003753690165 |
| 48 | Source A | D | 0,003753690165 | 0,039536695927 | 0,003753690165 | 0,003753690165 |
| 48 | Source B | G | 0,003613921348 | 0,041408583522 | 0,003613921348 | 0,003613921348 |
| 48 | Source B | D | 0,003613921348 | 0,041408583522 | 0,003613921348 | 0,003613921348 |
| 48 | Source C | G | 0,003479356645 | 0,043210778385 | 0,003479356645 | 0,003479356645 |
| 48 | Source C | D | 0,003479356645 | 0,043210778385 | 0,003479356645 | 0,003479356645 |
| 48 | Source D | G | 0,003349802457 | 0,044945862144 | 0,003349802457 | 0,003349802457 |
| 48 | Source D | D | 0,003349802457 | 0,044945862144 | 0,003349802457 | 0,003349802457 |
| 48 | Via A | G | 0,003753690165 | 0,039536695927 | 0,003753690165 | 0,003753690165 |
| 48 | Via A | D | 0,003753690165 | 0,039536695927 | 0,003753690165 | 0,003753690165 |
| 48 | Via B | G | 0,003613921348 | 0,041408583522 | 0,003613921348 | 0,003613921348 |
| 48 | Via B | D | 0,003613921348 | 0,041408583522 | 0,003613921348 | 0,003613921348 |
| 48 | Via C | G | 0,003479356645 | 0,043210778385 | 0,003479356645 | 0,003479356645 |
| 48 | Via C | D | 0,003479356645 | 0,043210778385 | 0,003479356645 | 0,003479356645 |
| 48 | Via D | G | 0,003349802457 | 0,044945862144 | 0,003349802457 | 0,003349802457 |
| 48 | Via D | D | 0,003349802457 | 0,044945862144 | 0,003349802457 | 0,003349802457 |
| 44,1 | Source A | G | 0,004073857330 | 0,046244226396 | 0,004073857330 | 0,004073857330 |
| 44,1 | Source A | D | 0,004073857330 | 0,046244226396 | 0,004073857330 | 0,004073857330 |
| 44,1 | Source B | G | 0,003922166768 | 0,049037881196 | 0,003922166768 | 0,003922166768 |
| 44,1 | Source B | D | 0,003922166768 | 0,049037881196 | 0,003922166768 | 0,003922166768 |
| 44,1 | Source C | G | 0,003776125144 | 0,051727510989 | 0,003776125144 | 0,003776125144 |
| 44,1 | Source C | D | 0,003776125144 | 0,051727510989 | 0,003776125144 | 0,003776125144 |
| 44,1 | Source D | G | 0,003635521047 | 0,054316997528 | 0,003635521047 | 0,003635521047 |
| 44,1 | Source D | D | 0,003635521047 | 0,054316997528 | 0,003635521047 | 0,003635521047 |
| 44,1 | Via A | G | 0,004073857330 | 0,046244226396 | 0,004073857330 | 0,004073857330 |
| 44,1 | Via A | D | 0,004073857330 | 0,046244226396 | 0,004073857330 | 0,004073857330 |
| 44,1 | Via B | G | 0,003922166768 | 0,049037881196 | 0,003922166768 | 0,003922166768 |
| 44,1 | Via B | D | 0,003922166768 | 0,049037881196 | 0,003922166768 | 0,003922166768 |
| 44,1 | Via C | G | 0,003776125144 | 0,051727510989 | 0,003776125144 | 0,003776125144 |
| 44,1 | Via C | D | 0,003776125144 | 0,051727510989 | 0,003776125144 | 0,003776125144 |
| 44,1 | Via D | G | 0,003635520115 | 0,054316997528 | 0,003635520115 | 0,003635520115 |
| 44,1 | Via D | D | 0,003635520115 | 0,054316997528 | 0,003635520115 | 0,003635520115 |

### Retour · 32 comparaisons complémentaires

| kHz | Ligne | Canal | Témoin | Nette | 5 ms | 12 ms |
|---:|---|:---:|---:|---:|---:|---:|
| 48 | Source A | G | 0,006324918009 | 0,031174652278 | 0,006324918009 | 0,006324918009 |
| 48 | Source A | D | 0,006324918009 | 0,031174652278 | 0,006324918009 | 0,006324918009 |
| 48 | Source B | G | 0,006324918009 | 0,033167969435 | 0,006324918009 | 0,006324918009 |
| 48 | Source B | D | 0,006324918009 | 0,033167969435 | 0,006324918009 | 0,006324918009 |
| 48 | Source C | G | 0,006324918009 | 0,035087067634 | 0,006324918009 | 0,006324918009 |
| 48 | Source C | D | 0,006324918009 | 0,035087067634 | 0,006324918009 | 0,006324918009 |
| 48 | Source D | G | 0,006324918009 | 0,036934707314 | 0,006324918009 | 0,006324918009 |
| 48 | Source D | D | 0,006324918009 | 0,036934707314 | 0,006324918009 | 0,006324918009 |
| 48 | Via A | G | 0,006324918009 | 0,031174652278 | 0,006324918009 | 0,006324918009 |
| 48 | Via A | D | 0,006324918009 | 0,031174652278 | 0,006324918009 | 0,006324918009 |
| 48 | Via B | G | 0,006324918009 | 0,033167969435 | 0,006324918009 | 0,006324918009 |
| 48 | Via B | D | 0,006324918009 | 0,033167969435 | 0,006324918009 | 0,006324918009 |
| 48 | Via C | G | 0,006324918009 | 0,035087067634 | 0,006324918009 | 0,006324918009 |
| 48 | Via C | D | 0,006324918009 | 0,035087067634 | 0,006324918009 | 0,006324918009 |
| 48 | Via D | G | 0,006324918009 | 0,036934711039 | 0,006324918009 | 0,006324918009 |
| 48 | Via D | D | 0,006324918009 | 0,036934711039 | 0,006324918009 | 0,006324918009 |
| 44,1 | Source A | G | 0,006864395924 | 0,054448463023 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source A | D | 0,006864395924 | 0,054448463023 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source B | G | 0,006864395924 | 0,057128340006 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source B | D | 0,006864395924 | 0,057128340006 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source C | G | 0,006864395924 | 0,059708438814 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source C | D | 0,006864395924 | 0,059708438814 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source D | G | 0,006864395924 | 0,062192462385 | 0,006864395924 | 0,006864395924 |
| 44,1 | Source D | D | 0,006864395924 | 0,062192462385 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via A | G | 0,006864395924 | 0,054448463023 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via A | D | 0,006864395924 | 0,054448463023 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via B | G | 0,006864395924 | 0,057128340006 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via B | D | 0,006864395924 | 0,057128340006 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via C | G | 0,006864395924 | 0,059708438814 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via C | D | 0,006864395924 | 0,059708438814 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via D | G | 0,006864395924 | 0,062192462385 | 0,006864395924 | 0,006864395924 |
| 44,1 | Via D | D | 0,006864395924 | 0,062192462385 | 0,006864395924 | 0,006864395924 |

### Cross Metal · points de contrôle à 48 kHz

Mêmes fenêtres de 64 échantillons de chaque côté, autour des fronts 6 144 et 12 288 de chaque moitié. Valeurs ci-dessous pour le canal gauche. Le témoin de coupure relâche la note sans enlever la liaison. Pour isoler le retour, le témoin conserve OFF après la même coupure. La mémoire du son diffère légèrement selon la descente, d’où les trois valeurs de témoin au retour.

| Destination et sens | Nette | 5 ms | 12 ms |
|---|---:|---:|---:|
| Volume, témoin de coupure | 0,029304659 | 0,029304659 | 0,029304659 |
| Volume, coupure | 0,153379574 | 0,029304659 | 0,029304659 |
| Volume, témoin de retour | 0,097375710 | 0,097375728 | 0,097375713 |
| Volume, retour | 0,205868959 | 0,097362950 | 0,097374778 |
| Timbre, témoin de coupure | 0,151112027 | 0,151112027 | 0,151112027 |
| Timbre, coupure | 0,151112027 | 0,151112027 | 0,151112027 |
| Timbre, témoin de retour | 0,097375769 | 0,097375710 | 0,097375702 |
| Timbre, retour | 0,097375486 | 0,097375710 | 0,097375702 |

Le maximum seul ne classe pas la qualité du timbre. L’état des oscillateurs et des interactions WT/FM peut rester différent après une transition. Les deux versions musicales sont donc à écouter.

## Proposition de remplacement du critère

La seule attente à remplacer est l’égalité immédiate au bit près avec le retrait physique lors d’une bascule en cours de son. Garder ce témoin, les états avant le front et la contre-épreuve de coupure nette. Ce remplacement est soumis à décision.

1. **Avant et pendant.** Historique stéréo identique jusqu’à k = −1. Note, Gate, CC64, priorités et relâchement ordinaires inchangés à k = 0. Le banc calcule séparément la progression et les contributions, sans appeler l’aide du produit. Même ordre arithmétique en double, sans contraction flottante. Comparer à chaque échantillon les valeurs par identifiant de liaison et le résultat des sommes, y compris inversion, décalage, lissage, Via à 0 %, macros et destination partagée. Aucune tolérance ajoutée. Pas de valeur antérieure à la première visite au retour.
2. **À k = N.** À la descente, exiger +0 exact pour chaque contribution retirée et égalité au bit près des destinations avec le graphe sans ces lignes, nourri des mêmes sources courantes, mêmes bases et mêmes événements. Conserver en parallèle l’historique des liaisons survivantes et du graphe cible. Comparer aussi au témoin à retrait physique pour les destinations indépendantes de la mémoire sonore. À la montée, exiger la contribution ON complète correspondant au repère courant, sans réemploi d’une ancienne valeur ni rattrapage.
3. **Signal après N.** Exiger sur chaque canal l’identité float32 au bit près avec un témoin indépendant qui a parcouru toute la même transition. Pour le gain seul, identité avant la garde DC avec le retrait physique dès N, puis identité de la sortie avec la garde recalculée depuis l’origine sur la même histoire. Pour une destination qui influe sur le son futur, conserver le témoin de transition sur toute la queue. Dès que les états internes sont identiques, exiger aussi l’identité avec le témoin de régime permanent. Refaire une passe depuis une préparation commune. Aucun délai arbitraire d’oubli, aucune purge au front. La garde DC récursive, une phase ou une boucle peuvent conserver les effets des échantillons antérieurs, même sans contribution résiduelle de TENSOR.
   **Note du 16 décembre 2026, décision de 15 h 01.** La [vérification sur copie](T5B-GARDE-DC/) satisfait les quatre conditions de la section [« Garde DC historique »](CONSIGNE-CODEX-T5B.md#garde-dc-historique--diagnostic-puis-alignement-du-témoin-décision-du-16-décembre-vers-15-h-01). La seule garde du témoin emploie la forme fusionnée de la référence figée `c76bf80`, `std::fma(r, y1, x - x1)`. Le fondu du témoin reste calculé indépendamment sans contraction. Aucun changement de durée, de fenêtre, de seuil ou d’exigence d’identité.
4. **Transitoire.** Maintenir le maximum entre voisins sans aucun dépassement du témoin ordinaire sur la fenêtre historique. Vérifier en plus pendant toute la durée, la latence et la queue. Pour chaque sens, garder les extraits, l’instant du maximum et le premier écart éventuel. Tester les 64 décalages de lot, les blocs courts, les inversions avant N, le changement de MATRIX et le retour d’export.

**Exigences intégralement conservées.** T5B-DEFAULT-01, T5B-OFF-01 depuis OFF initial et T5B-ON-01 depuis ON initial, avec leurs références `755d9a5`, graphe sans liaison et `c76bf80`. Les trois campagnes restent au bit près. La note seule garde son identité au relâchement. L’édition d’une liaison reste en dehors de cette transition. Maintenir les limites CPU, l’absence d’allocation, libération, verrou et attente sur le fil audio, et le contrôle RTSan. Aucun résultat de l’étude ne constitue un PASS de l’envoi 2.

Après le choix du propriétaire et la relecture, consigner le texte exact de la décision, l’attente antérieure et sa remplaçante dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` et `docs/REMISE-EN-ORDRE-CI.md` avant toute adaptation. Les deux registres restent inchangés par cet envoi.

## Périmètre à confirmer avant code

| Repères du plan | Fichiers sous `source/engine/` | Intervention proposée |
|---|---|---|
| S05–S06 | `ModRuntime.h` et `ModRuntime.cpp` | Préparer les index fixes, destinations, correspondances et dépendances des deux vues hors du fil audio. Une seule entrée de transition par identifiant de route. |
| S07–S08 | `TensorBridge.h` et `TensorBridge.cpp` | Conserver la coupure native, la séparation direct/export, le suivi du temps et les nouvelles visites. Garder par contexte les informations de front nécessaires. Aucune rampe sur les sorties de T1. |
| S09–S10 | `Engine.h` et `Engine.cpp` | Réserver la mémoire fixe des départs et des deux historiques. Initialiser uniquement sur un changement accepté, suivre les nouvelles publications et combiner les contributions dans `evaluateModulation` avant de finaliser les destinations. Conserver le chemin historique hors transition. |

**Autorisation complémentaire à demander pour une fonction.** Le [calcul de sortie](https://github.com/Labtechno/SUBDESTRUCKT/blob/c76bf801a9046b4a28a27444a31414039852d0a4/source/engine/Engine.cpp#L829-L850) lit le gain et le plafond une fois par segment. Changer seulement la matrice donnerait encore des marches. La proposition nécessite, dans `Engine.cpp`, de traiter aussi `Engine::renderSegment`, fonction absente de la liste fermée S10. Lui fournir une suite à la fréquence hôte pour la seule part en transition, avant la garde DC et le limiteur. Conserver le calcul par segment des autres modulations et le parcours ordinaire lorsqu’aucune liaison ne bascule. Aucun fichier de produit supplémentaire envisagé. Cette fonction doit être autorisée explicitement avant intervention. Si une autre fonction hors liste devient nécessaire, arrêt et rapport.

Le banc de l’envoi 2 étendrait `tests/t5b/Audio.cpp` dans les critères NOTE, MATRIX, TIME et RT. Le contrôle doit notamment distinguer le zéro instantané des sources de la contribution en fin de transition, et vérifier les chaînes par macros et le retour d’une 17e liaison. Aucun changement de `source/tensor/`, `source/dsp/`, `plugin/` ou `ui/` pour le fondu.

## Coût estimé et reprise

À 48 kHz, la version 12 ms occupe 576 intervalles au lieu de 240, soit 2,4 fois la durée de travail supplémentaire par bascule. Pour 64 liaisons, au plus 15 360 ou 36 864 pondérations à cette fréquence avant prise en compte du suréchantillonnage. La progression est partagée. Le gain peut demander une conversion dB vers amplitude par échantillon hôte pendant la transition.

**Ordre de grandeur arithmétique sur le Mac M4 Max.** Calcul séparé du produit, neuf paires alternées de 1 048 576 itérations après chauffe, médiane des écarts. Comparaison d’une somme de contributions à la même somme pondérée avec courbe quintique et une conversion de gain. Estimations à 48 kHz pendant un front, sans coût des graphes, de la copie d’état, du suréchantillonnage, du plafond ou des caches du plugin.

| Liaisons | 5 ms, µs par bascule | 12 ms, µs par bascule | Part de temps audio durant le fondu, 5 / 12 ms |
|---:|---:|---:|---:|
| 1 | 0,62 | 1,10 | 0,012 / 0,009 % |
| 16 | 0,88 | 2,12 | 0,018 / 0,018 % |
| 64 | 1,77 | 4,28 | 0,035 / 0,036 % |

Ce calcul isolé ne prédit pas le coût total du plugin. La simulation hors ligne n’est pas chronométrée comme le produit. À la reprise, exiger de nouveau les limites du § 6.3, médiane et 95e centile à vide +0,5 et +1 point, en charge +2 et +5 points, les deux témoins ralentis et l’ensemble des contrôles temps réel. Prévoir aussi des fronts rapprochés sur une MATRIX pleine.

**Délai estimatif après autorisation.** Environ 1 h 30 à 2 h 30 pour les témoins, le fondu et ses contrôles ciblés. Environ 5 à 8 h supplémentaires pour terminer l’envoi 2, le passage Mac complet et la clôture documentaire de l’envoi 3, hors blocage ou décision nouvelle. Cette estimation n’engage aucune reprise.

**Publication de l’étude.** Un seul document et huit WAV. Les six empreintes de `source/`, `plugin/`, `ui/`, `cmake/`, `CMakeLists.txt` et `tests/` de cette publication restent celles de l’envoi 1. Aucun passage Mac de validation pour cette étude. Aucun code de l’envoi 2 publié. La référence du verrou reste `c76bf80`.

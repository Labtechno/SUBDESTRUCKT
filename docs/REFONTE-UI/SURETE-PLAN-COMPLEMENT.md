# Sûreté de sortie · complément de plan pour les six comparaisons historiques

Le signal juste avant la protection doit rester identique au témoin. Après la protection, chaque échantillon doit avoir exactement les bits attendus.

**Statut — document soumis à validation.** Aucun code, aucun changement de test ni nouvelle mesure à ce stade. Le [plan initial](SURETE-PLAN.md) de `c269e514` a été rebasé en `00575cdd` sans changement de contenu. Ce complément précise ses § 2, 4 et 5 pour les six contrôles ci-dessous. Le propriétaire demande d’attendre sa validation avant de reprendre S1, puis S2.

## 1. Décision et périmètre

Le [journal du 19 décembre 2026](../DA-CYBERNETIC-DAY/DECISIONS.md), entrée « S1 arrêté avant le code », commit `41f91a6c`, consigne la question et la réponse relayée vers 23 h 53.

> « Ring Destroyer monte à +6,6 dB, et 6 anciens tests exigent un son de sortie identique. On adapte ces tests (son avant le garde-fou toujours identique au bit près, son après vérifié valeur par valeur contre la courbe) ? » — Réponse : « Oui, Claude valide cette nuit (Recommandé) ».

L’accord porte sur la comparaison en deux points. Les fichiers témoins d’origine, les entrées, les graines, les scénarios, les modes, les latences, les traces et les épreuves d’inversion d’un bit sont conservés. Une nouvelle sortie du candidat ne devient jamais un témoin. Aucune exception pour Ring Destroyer.

| Contrôle | Témoin inchangé | Passes du candidat à vérifier aux deux points |
|---|---|---|
| T2-R1-01 | `b4d73b8a` | 84 rendus ordinaires et 84 à pont vide forcé |
| T3-R1-01 | `1a049546` | 84 + 84 nouveaux rendus, avec les sept entrées contrôlées contre T2 |
| T5-R1-01 | `755d9a57` | 84 + 84 nouveaux rendus, avec les sept entrées vérifiées entre T2, T3 et T5 |
| T5B-DEFAULT-01 | `755d9a57`, série T5 | 84 rendus au défaut, pilote `t2_render` |
| T5B-ON-01 | `c76bf801`, séries plain-ref et active-ref | 84 rendus plain et 3 lectures active avec leurs traces |
| T5B-OFF-01 | `c76bf801`, série clean-ref | 84 rendus dans chacun des modes clean, source et via |

Les écoutes discriminantes déjà automatisées entre muted, notes, curves et les lectures actives restent exigées telles quelles. Elles ne servent pas à remplacer une comparaison exacte. Les constructions de référence utilisent toujours leurs propres objets. Pas de réutilisation d’un rendu d’une suite pour en valider une autre.

## 2. Liste fermée des fichiers de tests supplémentaires

Cinq fichiers existants et un nouvel en-tête, tous sous `tests/`. Ils s’ajoutent aux bancs déjà nommés au § 4 du plan initial.

| Chemin exact | Seule intervention prévue |
|---|---|
| `tests/tensor-integration/drivers.cmake` | Construire deux exécutables d’observation privés du candidat et préparer la copie de compilation décrite au § 3. Conserver les cibles ordinaires et les constructions de référence. |
| `tests/tensor-integration/render.cpp` | Dans la seule variante d’observation, préparer la destination stéréo, rattacher chaque bloc à sa scène et enregistrer le relevé avant protection à part. Conserver les passes ordinaires et forcées. |
| `tests/t5b/Render.cpp` | Même collecte dans la variante d’observation des rendus T5b. Préserver le fichier audio livré, les événements et les traces actives. |
| `tests/surete/ObservationSortie.h` (nouveau) | Collecteur privé commun aux deux pilotes. Copier les mots en lecture seule vers un tampon préalloué et vérifier la couverture exacte de chaque bloc. |
| `tests/tensor-integration/compare.py` | Dans le parcours de rendu uniquement, lancer les deux variantes, contrôler les deux points, ajouter le calcul indépendant, les contre-épreuves et les relevés. Garder la comparaison binaire générique et son diagnostic, les états, la mesure CPU et le juge inchangés. |
| `tests/t5b/run.py` | Réutiliser la vérification commune pour les trois contrôles de rendu T5b. Garder les inventaires, les vérifications de traces, les tests discriminants et les refus sur bit inversé. |

`tests/t5/render.py` importe déjà la fonction de rendu de `compare.py`. Il reste intact, tout comme `tests/t5/run.py`. Le pilote T5b au défaut appelle le pilote T2. Aucun autre fichier de test, modification supplémentaire du produit, option du VST3, changement de lanceur, de barrière, de `tests/expected_results.txt` ou de `tests/known_failures.txt` n’est prévu par ce complément.

## 3. Obtenir le signal avant protection, sans moyen de la désactiver

Pour chaque scène et chaque mode, conserver la passe habituelle du candidat avec les objets de production, puis rejouer les mêmes entrées dans un exécutable d’observation distinct. **La passe habituelle est celle qui fait foi pour la sortie livrée.** Aucun des deux exécutables ne peut désactiver la protection.

1. Uniquement dans la construction des bancs du candidat, préparer dans le répertoire de compilation une copie privée de l’unité `plugin/PluginProcessor.cpp` de ce même commit. Le dépôt et les arbres de référence restent intacts. Insérer l’inclusion du collecteur et un seul relevé, immédiatement après le retour de `engine_.process`, avant la première opération du garde-fou dans `processBlock`. Aucun remplacement de l’appel au garde-fou. Vérifier l’unicité et l’ordre des deux appels et du relevé. En retirant strictement ces deux insertions, la copie doit restituer l’original octet pour octet.
2. Les deux pilotes privés, `t2_render_observe` et `t5b_render_observe`, lient cette unité à la place de l’unité ordinaire du processeur, avec les mêmes sources, options de calcul, moteur, JUCE et paramètres de construction. Exiger une seule définition du processeur dans chaque exécutable. Vérifier que ni la copie ni le collecteur n’entrent dans la bibliothèque de production, le VST3, les pilotes ordinaires, les références ou les mesures CPU. Aucune sonde dans les fichiers du produit, même sous condition de compilation.
3. Avant de traiter la scène, réserver la place des deux canaux. À chaque bloc, observer les deux tableaux de flottants 32 bits par accès constant, **avant tout écrasement en place**. Copier les bits, sans calcul, allocation, verrou, écriture disque ni rappel vers le moteur. La copie ne fournit aucune valeur au traitement. Le même bloc continue obligatoirement dans le garde-fou, puis rejoint la sortie ordinaire du pilote.
4. Hors traitement, exiger un relevé par appel attendu, dans l’ordre, avec les mêmes tailles de bloc, sans trou, doublon, dépassement ou reste. Écrire les mots entrelacés gauche puis droite dans un répertoire temporaire séparé, associés au fichier, à la fréquence, à la scène, au mode et à la latence. Conserver l’inventaire et le format des fichiers historiques. Aucun fichier manquant ne peut être reconstitué à partir du témoin.
5. Comparer intégralement les **sorties après protection** des deux exécutables, ainsi que latences et traces. Tout écart invalide la passe observée. La sortie ordinaire reste comparée directement au calcul indépendant. Le signal avant protection n’est ni déduit par inversion de la courbe, ni fourni par un rendu du moteur isolé.

Une insertion ambiguë, une différence de compilation inexpliquée ou la nécessité de modifier un autre fichier imposent l’arrêt. Cette observation appartient uniquement aux bancs. Aucun commutateur, paramètre, variable d’environnement ou état enregistré ne donne accès à un signal non protégé dans le produit.

## 4. Comparaison exacte et contrôles ajoutés

Les six contrôles conservent leurs identifiants. Le tableau du § 1 donne 927 comparaisons de rendu, avec les répétitions prévues par les bancs. Pour chacune, la réussite exige toutes les conditions suivantes.

**Intégrité.** Conserver les sept presets originaux, leur provenance et leurs empreintes, les quatre scènes, les trois fréquences, les lectures actives, les durées, les tailles variables, les transports et les modes forcés. Contrôler à nouveau les entrées après chaque passe. Exécuter les vérifications existantes de finitude, d’audibilité, du nombre de lots et de l’indépendance des références. Refuser un inventaire incomplet ou inattendu. Comparer les en-têtes de latence séparément, sans transformation, et les traces actives non vides à l’octet près.

**Avant protection.** Comparer tous les mots du relevé privé au témoin original avec le comparateur binaire historique, sans tolérance, y compris les silences, les queues, les zéros signés et les crêtes dépassant le seuil. Exiger cette identité même si deux mots distincts produisaient la même sortie arrondie.

**Après protection.** Construire l’attendu en mémoire à partir des seuls octets du témoin original. Le calcul du banc Python n’importe aucune fonction, constante, table ou sortie calculée par le produit. Il conserve l’ordre d’arrondi du § 2 du plan, avec opérations séparées en double précision, sans fusion, puis arrondi final au flottant 32 bits le plus proche, égalités vers le pair.

- Le seuil T vaut 10^(−0,10/20), soit environ 0,9885530946569389. La borne C est le plus grand flottant 32 bits inférieur ou égal à 10^(−0,01/20), soit le mot `3f7fb497`. Vérifier indépendamment que le flottant suivant dépasse la borne demandée.
- Pour chaque mot fini du témoin, prendre son amplitude absolue a. Si a ≤ T, garder directement les quatre octets d’origine. Aucune conversion de retour dans cette branche.
- Si a > T, calculer H = C − T et d = a − T, puis le produit H × d, le diviser par (H + d) et ajouter T au quotient. Borner à C, restaurer le signe et arrondir une fois en 32 bits. Une valeur au-dessus du seuil peut garder les mêmes bits par arrondi. Le nombre de franchissements et le nombre de différences sont relevés séparément.
- Exiger l’égalité exacte du mot attendu avec le mot livré par la passe ordinaire, puis avec la passe observée. Zéro bit d’écart, y compris au-dessus du seuil. La marge d’un dernier rang évoquée pour un autre essai du plan initial ne s’applique jamais à ces six contrôles. Refuser tout mot non fini ou toute amplitude supérieure à C. Ne jamais modifier les fichiers de référence ni traiter les octets de latence comme de l’audio.

**Contre-épreuves.** Garder intégralement les inversions historiques du bit à l’octet 4 et leur localisation. Sur des copies en mémoire uniquement, introduire séparément un défaut d’un bit dans le signal avant protection, dans la sortie sous le seuil et dans une pointe protégée. Vérifier également le refus d’une pointe livrée brute, d’une divergence entre les deux sorties, d’une latence modifiée, d’une trace altérée ou manquante et d’un bloc absent ou dupliqué. Vérifier les deux signes, les deux voisins flottants du seuil, ±0 et les valeurs au voisinage de C. Chaque défaut doit échouer à la comparaison correspondante. Une contre-épreuve acceptée fait échouer le contrôle.

**Diagnostic.** Conserver les empreintes des témoins, entrées, relevés avant, sorties réelles, sorties observées et attendus calculés, séparément. Distinguer une adaptation attendue au-dessus du seuil d’un écart avec la loi. Pour chaque série, mode, son, scène, fréquence et canal concernés, relever les nombres de franchissements et de mots modifiés, la première trame et ses deux valeurs, les crêtes avant et après. Au premier défaut de comparaison, indiquer en plus le point de contrôle, le mot attendu et le mot lu en hexadécimal. Garder les journaux d’échec.

Repères de relecture issus du [diagnostic S1](SURETE-S1-RAPPORT.md), à confirmer sur le produit. Pour une série principale de 84 rendus, les neuf cas B, C et D de Ring Destroyer donnent 5 490 mots modifiés. Pour une série T5b OFF de 84, 5 988 franchissements donnent 5 982 mots modifiés. Les six autres mots retrouvent leur valeur après arrondi. Ces nombres ne remplacent jamais la comparaison de chaque mot.

## 5. Déclarations prévues avant toute nouvelle mesure

Les deux documents de déclaration conservent leurs modifications locales antérieures concernant l’Init. **Ce complément ne les modifie pas.** Après validation du propriétaire et avant la première mesure de reprise, inscrire les éléments suivants.

1. Dans `docs/REMISE-EN-ORDRE-CI.md`, ajouter une entrée S1 citant la question et la réponse du § 1, le commit `41f91a6c`, la validation de ce complément et son commit. Nommer les six fichiers du § 2 et les six contrôles du § 1. Décrire le prélèvement privé, la double exécution, la courbe indépendante, les deux égalités binaires, les contre-épreuves, les latences, les traces et le relevé des crêtes. Rappeler les versions d’origine inchangées.
2. Dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`, inscrire **six lignes**, une par identifiant du § 1. Pour T2-R1-01, T3-R1-01 et T5-R1-01, indiquer `tests/tensor-integration/compare.py`, appelé aussi par `tests/t5/render.py` pour T5. Pour les trois contrôles T5b, indiquer `tests/t5b/run.py` et le comparateur commun. Motif daté à reprendre sur chaque ligne, décision du propriétaire du 19 décembre 2026 vers 23 h 53 « Oui, Claude valide cette nuit (Recommandé) », journal `41f91a6c`, question reproduite au § 1.
3. **Seule exigence remplacée dans ces lignes** — au-dessus du seuil, la sortie finale devait rester égale au témoin brut même quand la loi prescrit un autre mot. Inscrire en remplacement l’identité intégrale avant protection et l’identité mot à mot après protection avec le résultat indépendant. L’identité sous le seuil et au seuil, les preuves par inversion, les latences et les traces demeurent obligatoires. Aucun retrait d’identifiant.

## 6. Reprise soumise à accord

Attendre la validation explicite du propriétaire. Ensuite seulement, déclarer, mettre en œuvre et vérifier S1 selon le plan complété. Exiger les six verdicts PASS et un passage Mac conforme, conserver le rapport d’arrêt initial dans l’historique du rapport S1, puis enchaîner S2 selon le plan initial. Toute autre adaptation, extension de fichier, impossibilité de prouver les deux points ou nouvelle incompatibilité impose un arrêt avec rapport. Aucun changement de la référence du verrou, aucune publication.

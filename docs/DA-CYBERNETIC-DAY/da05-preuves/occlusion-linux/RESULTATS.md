# DA-05 — éviter les fonds recouverts par les écrans

Contrat avant intégration : exclure uniquement le centre opaque, avec marge de 12 unités, des classes exactes PRISM, CARRIER, CORE, XY et SCOPE/SPECTRUM. Repli complet si transparence, transformation, effet, masquage ou type non reconnu ; intersection avec les limites de la plaque et du parent MonitorPanel. Aucun cache, minuterie ou changement de géométrie n'est ajouté. Le code DSP est inchangé.

## Vérification

Le wrapper Release recompilé passe le nouveau contrôle d'opacité : 1 920 rendus, 1 104 323 992 pixels vérifiés, zéro non opaque. Couverture : trois tailles (960×640, 1440×900, 2560×1600), quatre zooms (75/100/125/150), densités 1×/2×, cache froid/chaud, avec/sans données, Scope/Spectrum et moniteur normal/agrandi. Les régions proposées par le helper sont contrôlées comme incluses dans ces centres testés. Les 14 cas négatifs du helper passent (transparence, visibilité, transformation, effet, mode JOUR et débordement ; composant et parent moniteur). Ce contrôle est ajouté comme étape obligatoire de la CI macOS.

HUD-CTX : 30 écrans, trois zooms, 2 301 478 pixels opaques comparés, zéro différence. Suite HUD 8/8 ; R2-T 10/10 ; partage/libération de la texture avec deux éditeurs PASS.

Les horloges de CORE sont maintenant injectées dans les deux fonctions de capture, comme celles de CARRIER : seule adaptation du générateur de captures, pas d'un oracle. Cela évite de confondre l'évolution temporelle de la courbe avec un effet graphique. Sur 18 captures avant/après utilisant cette même horloge (deux densités nominales, douze couples taille/zoom et quatre états du moniteur/paramètres), écart maximal 1 niveau RVB sur 255. Le relevé des éléments est identique en octets. L'identité stricte de tous les pixels n'est pas revendiquée.

## Temps de dessin Linux (diagnostic, pas qualification)

Deux alternances avant/après, mode complet du banc diagnostique (GP-01, arrêt après mémoire ouverte), mêmes objets sauf Components.cpp. SD-3/SD-4 sont également mesurés par le filtre utilisé. Les trois zooms PERFORMANCE sont mesurés sans autre banc ni compilation concurrents.

| Zoom | Avant 1 ms | Après 1 ms | Avant 2 ms | Après 2 ms |
|---|---:|---:|---:|---:|
| 75 % | 94,42 | 83,65 | 91,29 | 63,45 |
| 100 % | 86,29 | 72,90 | 87,13 | 74,67 |
| 150 % | 84,32 | 53,78 | 80,01 | 53,25 |

Gain de 14–16 % à 100 % et de 33–37 % à 150 % ; forte dispersion à 75 %. La mémoire résidente est indisponible sur ce banc Linux ; aucun gain mémoire n'est annoncé. À confirmer sur CoreGraphics avec les seuils GC-01 inchangés. Cette amélioration partielle ne clôt pas DA-05.

## Vérification de la forme finale (`9263817`)

Après extraction du helper et ajout des tests : deux alternances avec les mêmes objets courants, sauf Components.cpp du témoin qui dessine tout le fond. GP-01 PERFORMANCE seul, répétitions complètes ; aucune autre compilation ou mesure locale concurrente. Le témoin et le courant portent le SHA de l'arbre de comparaison dans leurs conditions ; le témoin est explicitement une variante de cet arbre utilisant l'ancien peintre de plaque, pas un ancien exécutable complet.

| Zoom | Témoin 1 | Courant 1 | Témoin 2 | Courant 2 |
|---|---:|---:|---:|---:|
| 75 % | 93,99 | 66,97 | 97,29 | 67,73 |
| 100 % | 86,90 | 71,53 | 88,52 | 73,90 |
| 150 % | 81,09 | 52,70 | 84,03 | 50,40 |

Le gain de cette forme finale est de 29–30 % à 75 %, 17–18 % à 100 %, 35–40 % à 150 %. Ce sont toujours des mesures Linux de rendu complet, pas une validation GC-01 macOS ni mémoire. Séries brutes dans `forme-finale/`.

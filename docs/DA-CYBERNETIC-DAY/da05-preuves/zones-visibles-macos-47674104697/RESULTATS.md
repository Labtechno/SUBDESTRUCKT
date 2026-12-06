# Zones visibles sans cache — mesure native

Campagne [47674104697](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47674104697), source `18a5801`, macos-15 Apple Silicon, JUCE 9.0.6. Prototype isolé, même binaire avec sélection par processus. Trois séries complètes avec témoins avant/après, aucune omission de vue, 30 répétitions par scénario après cinq échauffements. Aucune modification du produit ni verdict de qualification GC-01.

**Gain de rendu cohérent dans cette campagne :** la médiane PERFORMANCE du prototype est inférieure aux deux témoins pour les neuf couples série/zoom. À 100 %, gain de 6,2 à 25,2 % face au témoin le plus rapide. Cela justifie un contrôle de fidélité natif, pas encore une intégration.

| Série | Zoom | Témoin avant ms | Zones visibles ms | Témoin après ms | Gain face au meilleur témoin |
|---|---:|---:|---:|---:|---:|
| 1 | 75 % | 186.500 | 139.732 | 173.417 | 19.4 % |
| 1 | 100 % | 154.798 | 145.269 | 157.440 | 6.2 % |
| 1 | 150 % | 150.654 | 99.625 | 128.467 | 22.5 % |
| 2 | 75 % | 196.202 | 142.448 | 192.785 | 26.1 % |
| 2 | 100 % | 150.376 | 113.565 | 157.174 | 24.5 % |
| 2 | 150 % | 145.972 | 97.469 | 132.959 | 26.7 % |
| 3 | 75 % | 197.105 | 134.044 | 146.223 | 8.3 % |
| 3 | 100 % | 155.885 | 116.627 | 157.197 | 25.2 % |
| 3 | 150 % | 146.255 | 98.503 | 123.932 | 20.5 % |

## Mémoire

Surcoût RSS après toutes les vues, en Mio. Aucune baisse reproductible : le prototype dépasse les deux témoins en série 1 et se place entre eux en séries 2 et 3. Pas de cache ajouté ; cela ne prouve pas une conformité GS-05.

| Série | Témoin avant | Zones visibles | Témoin après |
|---|---:|---:|---:|
| 1 | 224.734 | 233.016 | 218.422 |
| 2 | 221.656 | 222.656 | 240.734 |
| 3 | 235.250 | 203.391 | 176.000 |

## Premiers rendus

Le prototype est plus rapide que les deux témoins dans six des neuf cas. Les trois autres résultats se placent entre eux. Pas de pénalité systématique de construction de cache ; aucune garantie de temps d’ouverture de l’hôte déduite.

```text
DA05-COLD baseline-1 zoom=75 first=356.038 ms
DA05-COLD baseline-1 zoom=100 first=289.481 ms
DA05-COLD baseline-1 zoom=150 first=192.777 ms
DA05-COLD regions-1 zoom=75 first=271.444 ms
DA05-COLD regions-1 zoom=100 first=247.821 ms
DA05-COLD regions-1 zoom=150 first=165.413 ms
DA05-COLD baseline-end-1 zoom=75 first=297.724 ms
DA05-COLD baseline-end-1 zoom=100 first=195.555 ms
DA05-COLD baseline-end-1 zoom=150 first=238.947 ms
DA05-COLD baseline-2 zoom=75 first=417.397 ms
DA05-COLD baseline-2 zoom=100 first=219.301 ms
DA05-COLD baseline-2 zoom=150 first=230.686 ms
DA05-COLD regions-2 zoom=75 first=245.237 ms
DA05-COLD regions-2 zoom=100 first=183.886 ms
DA05-COLD regions-2 zoom=150 first=144.782 ms
DA05-COLD baseline-end-2 zoom=75 first=285.850 ms
DA05-COLD baseline-end-2 zoom=100 first=175.967 ms
DA05-COLD baseline-end-2 zoom=150 first=198.834 ms
DA05-COLD baseline-3 zoom=75 first=309.436 ms
DA05-COLD baseline-3 zoom=100 first=209.327 ms
DA05-COLD baseline-3 zoom=150 first=188.000 ms
DA05-COLD regions-3 zoom=75 first=284.072 ms
DA05-COLD regions-3 zoom=100 first=198.235 ms
DA05-COLD regions-3 zoom=150 first=151.485 ms
DA05-COLD baseline-end-3 zoom=75 first=283.156 ms
DA05-COLD baseline-end-3 zoom=100 first=263.901 ms
DA05-COLD baseline-end-3 zoom=150 first=165.361 ms
```

## Suite bornée

Vérifier sur CoreGraphics les 18 captures, le JSON, HUD et R2T. La phase physique déduite de la racine reste à qualifier dans les hôtes ; aucune livraison de ce prototype avant cette vérification. La mémoire et les seuils de redimensionnement ne sont pas résolus par cette campagne. DA-05 reste ouvert, sans nouvelle piste expérimentale dans cette passe.

Les CSV de synthèse sont reconstruits à trois décimales depuis le journal ; les CSV bruts à quatre décimales restent dans l’artefact GitHub. Les différences de VM avec les autres campagnes ne sont pas interprétées comme gains.

## Décision après contrôle natif

La [fidélité native](../zones-visibles-fidelite-macos-47675637375/RESULTATS.md) révèle des écarts non résolus aux zooms fractionnaires. Intégration refusée en l’état, malgré le gain de temps. La passe est terminée ; aucun gain de ce prototype n’est livré.

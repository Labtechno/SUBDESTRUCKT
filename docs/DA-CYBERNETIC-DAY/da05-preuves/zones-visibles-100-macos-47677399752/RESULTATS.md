# Mesure native de la correction limitée à 100 %

[Campagne 47677399752](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47677399752), source `3e7a34d`, macos-15 Apple Silicon, JUCE 9.0.6. Trois séries complètes avec témoins avant/après, toutes les vues, 30 répétitions après cinq échauffements. Même binaire instrumenté ; seule la branche de dessin diffère. Aucun verdict GC-01.

À 100 %, deux séries montrent un gain face aux deux témoins (10,4 % et 11,9 % face au plus rapide). Dans la seconde, le prototype se situe entre les témoins (+3,5 % face au premier, −2,5 % face au dernier) : **pas de gain démontré dans cette série**. Ne pas reprendre comme garantie le gain de 6–25 % de la campagne antérieure. La mémoire ne présente pas de réduction reproductible.

| Série | Témoin avant, ms | Correction, ms | Témoin après, ms | RSS avant, Mio | RSS correction, Mio | RSS après, Mio |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 102.520 | 91.854 | 150.559 | 218.094 | 237.609 | 219.906 |
| 2 | 111.390 | 115.286 | 118.222 | 228.656 | 221.891 | 230.453 |
| 3 | 145.957 | 128.581 | 151.931 | 229.141 | 229.812 | 137.953 |

Les temps aux autres zooms et des autres vues restent dans le CSV ; le chemin de dessin optimisé est désactivé aux zooms fractionnaires. Leur variation entre processus ne doit pas être présentée comme un bénéfice de cette correction. Les CSV publiés sont reconstruits à trois décimales depuis le journal ; les données brutes à quatre décimales sont dans l’artefact GitHub.

## Premiers rendus

```text
DA05-COLD baseline-1 zoom=75 first=236.816 ms
DA05-COLD baseline-1 zoom=100 first=138.510 ms
DA05-COLD baseline-1 zoom=150 first=138.404 ms
DA05-COLD regions-1 zoom=75 first=218.295 ms
DA05-COLD regions-1 zoom=100 first=140.171 ms
DA05-COLD regions-1 zoom=150 first=166.147 ms
DA05-COLD baseline-end-1 zoom=75 first=353.905 ms
DA05-COLD baseline-end-1 zoom=100 first=298.781 ms
DA05-COLD baseline-end-1 zoom=150 first=189.030 ms
DA05-COLD baseline-2 zoom=75 first=261.120 ms
DA05-COLD baseline-2 zoom=100 first=174.685 ms
DA05-COLD baseline-2 zoom=150 first=172.853 ms
DA05-COLD regions-2 zoom=75 first=348.172 ms
DA05-COLD regions-2 zoom=100 first=146.350 ms
DA05-COLD regions-2 zoom=150 first=270.069 ms
DA05-COLD baseline-end-2 zoom=75 first=260.977 ms
DA05-COLD baseline-end-2 zoom=100 first=197.863 ms
DA05-COLD baseline-end-2 zoom=150 first=161.382 ms
DA05-COLD baseline-3 zoom=75 first=248.392 ms
DA05-COLD baseline-3 zoom=100 first=198.343 ms
DA05-COLD baseline-3 zoom=150 first=227.169 ms
DA05-COLD regions-3 zoom=75 first=358.210 ms
DA05-COLD regions-3 zoom=100 first=171.255 ms
DA05-COLD regions-3 zoom=150 first=209.727 ms
DA05-COLD baseline-end-3 zoom=75 first=283.235 ms
DA05-COLD baseline-end-3 zoom=100 first=203.372 ms
DA05-COLD baseline-end-3 zoom=150 first=181.792 ms
```

La [fidélité native](../zones-visibles-100-fidelite-macos-47677399695/RESULTATS.md) permet une intégration limitée sur la branche de développement, sous réserve de la CI complète et de la recette physique. L’objectif est une réduction locale du coût de dessin ; mémoire, redimensionnement et audio restent à qualifier. Aucun critère du protocole n’est abaissé.

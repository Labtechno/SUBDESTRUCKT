# Fonds opaques macOS : variante écartée

Campagne [47671098486](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47671098486), source `e380919`, macos-15 Apple Silicon, JUCE 9.0.6. Trois séries complètes, témoins avant/après, ordre ARGB/RGB inversé au milieu. Binaire instrumenté isolé ; aucune modification du produit. Aucun verdict GC-01.

Les deux caches augmentent le surcoût RSS au-dessus des deux témoins dans chacune des trois séries. Les gains chauds varient et le premier affichage reste coûteux. **ARGB et RGB écartés ; aucun cache à intégrer.** RGB ne garantit pas trois octets par pixel dans CoreGraphics.

| Processus | PERFORMANCE 100 %, médiane ms | Surcoût RSS après toutes vues, Mio |
|---|---:|---:|
| baseline-1 | 174.861 | 229.906 |
| background-1 | 155.951 | 270.781 |
| background-rgb-1 | 173.663 | 291.125 |
| baseline-end-1 | 151.849 | 219.812 |
| baseline-2 | 211.339 | 237.109 |
| background-rgb-2 | 107.441 | 279.203 |
| background-2 | 144.282 | 280.375 |
| baseline-end-2 | 128.438 | 160.625 |
| baseline-3 | 116.286 | 220.656 |
| background-3 | 97.403 | 279.906 |
| background-rgb-3 | 101.462 | 280.594 |
| baseline-end-3 | 117.205 | 231.688 |

## Premiers rendus

Valeurs avant échauffement, hors médianes précédentes.

```text
DA05-COLD baseline-1 zoom=75 first=389.462 ms
DA05-COLD baseline-1 zoom=100 first=307.823 ms
DA05-COLD baseline-1 zoom=150 first=227.861 ms
DA05-COLD background-1 zoom=75 first=596.898 ms
DA05-COLD background-1 zoom=100 first=282.204 ms
DA05-COLD background-1 zoom=150 first=280.618 ms
DA05-COLD background-rgb-1 zoom=75 first=418.293 ms
DA05-COLD background-rgb-1 zoom=100 first=368.041 ms
DA05-COLD background-rgb-1 zoom=150 first=392.949 ms
DA05-COLD baseline-end-1 zoom=75 first=324.264 ms
DA05-COLD baseline-end-1 zoom=100 first=214.310 ms
DA05-COLD baseline-end-1 zoom=150 first=234.647 ms
DA05-COLD baseline-2 zoom=75 first=262.268 ms
DA05-COLD baseline-2 zoom=100 first=214.981 ms
DA05-COLD baseline-2 zoom=150 first=168.747 ms
DA05-COLD background-rgb-2 zoom=75 first=328.397 ms
DA05-COLD background-rgb-2 zoom=100 first=243.257 ms
DA05-COLD background-rgb-2 zoom=150 first=287.441 ms
DA05-COLD background-2 zoom=75 first=396.723 ms
DA05-COLD background-2 zoom=100 first=352.023 ms
DA05-COLD background-2 zoom=150 first=278.868 ms
DA05-COLD baseline-end-2 zoom=75 first=244.195 ms
DA05-COLD baseline-end-2 zoom=100 first=175.928 ms
DA05-COLD baseline-end-2 zoom=150 first=167.162 ms
DA05-COLD baseline-3 zoom=75 first=267.147 ms
DA05-COLD baseline-3 zoom=100 first=160.596 ms
DA05-COLD baseline-3 zoom=150 first=166.830 ms
DA05-COLD background-3 zoom=75 first=295.271 ms
DA05-COLD background-3 zoom=100 first=225.408 ms
DA05-COLD background-3 zoom=150 first=243.962 ms
DA05-COLD background-rgb-3 zoom=75 first=336.190 ms
DA05-COLD background-rgb-3 zoom=100 first=226.897 ms
DA05-COLD background-rgb-3 zoom=150 first=234.389 ms
DA05-COLD baseline-end-3 zoom=75 first=215.542 ms
DA05-COLD baseline-end-3 zoom=100 first=158.516 ms
DA05-COLD baseline-end-3 zoom=150 first=147.474 ms
```

## Profilage natif séparé

Deux processus supplémentaires, échantillonnage de cinq secondes près du début de PERFORMANCE à 75 %. Leurs temps ne participent pas aux comparaisons. Extraits du journal conservés dans `profils-extraits.log` (début et fin du rapport, pas l'intégralité des piles).

Témoin : 2 163 des 3 431 échantillons du thread principal sous `Plate::paint`, dont 1 374 sous le peintre de plaque. RGB : 2 185 des 3 505 sous `Plate::paint`, dont 1 418 sous le peintre. Les gradients axiaux de CoreGraphics, le grain et les ombres restent présents : le dessin direct des bordures garde un coût important. Ce constat motive une étude de clips rectangulaires disjoints sans cache ; il ne constitue pas un pourcentage certifié du coût de l'éditeur.

Le « physical footprint » du profilage est une autre métrique, à un autre instant, que le RSS après toutes les vues : il ne remplace pas GS-05. Les CSV publiés ici sont reconstruits à trois décimales depuis le journal ; les CSV bruts à quatre décimales sont dans l'artefact GitHub. Les liens de téléchargement temporaires ne sont pas conservés.

# Fonds statiques ARGB — non retenus après mesure macOS

[Campagne 47669019981](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47669019981), arbre `3f37841`, neuf processus terminés. Prototype non livrable avec registre temporaire, hors produit. Trois séries témoin / cache / témoin ; relevés du journal à trois décimales, CSV bruts dans l’artefact GitHub.

| Mesure | Série | Témoin avant | Cache | Témoin après |
|---|---:|---:|---:|---:|
| 75 % (ms) | 1 | 199.806 | 200.597 | 223.741 |
| 75 % (ms) | 2 | 206.221 | 214.704 | 177.552 |
| 75 % (ms) | 3 | 155.577 | 132.919 | 133.315 |
| 100 % (ms) | 1 | 170.182 | 163.037 | 188.817 |
| 100 % (ms) | 2 | 181.172 | 143.813 | 146.244 |
| 100 % (ms) | 3 | 146.242 | 101.903 | 102.002 |
| 150 % (ms) | 1 | 153.741 | 150.514 | 160.224 |
| 150 % (ms) | 2 | 152.101 | 101.706 | 134.464 |
| 150 % (ms) | 3 | 150.067 | 103.181 | 99.120 |
| Mémoire (Mio) | 1 | 232.547 | 288.594 | 228.797 |
| Mémoire (Mio) | 2 | 218.500 | 266.672 | 220.094 |
| Mémoire (Mio) | 3 | 242.453 | 210.781 | 249.953 |

Le gain chaud à 100 % est beaucoup plus faible que sous Linux lorsqu’on tient compte des deux témoins. Dans la troisième série, le cache (101,903 ms) est presque égal au dernier témoin (102,002 ms). La mémoire augmente par rapport aux deux témoins dans les deux premières séries (288,594 et 266,672 Mio), puis baisse dans la troisième : aucun gain mémoire reproductible.

## Premiers rendus (un échantillon par cas)

- `DA05-COLD baseline-1 zoom=75 first=338.717 ms`
- `DA05-COLD baseline-1 zoom=100 first=207.340 ms`
- `DA05-COLD baseline-1 zoom=150 first=219.097 ms`
- `DA05-COLD background-1 zoom=75 first=495.789 ms`
- `DA05-COLD background-1 zoom=100 first=333.458 ms`
- `DA05-COLD background-1 zoom=150 first=355.724 ms`
- `DA05-COLD baseline-end-1 zoom=75 first=364.965 ms`
- `DA05-COLD baseline-end-1 zoom=100 first=248.654 ms`
- `DA05-COLD baseline-end-1 zoom=150 first=258.447 ms`
- `DA05-COLD baseline-2 zoom=75 first=383.400 ms`
- `DA05-COLD baseline-2 zoom=100 first=213.514 ms`
- `DA05-COLD baseline-2 zoom=150 first=216.599 ms`
- `DA05-COLD background-2 zoom=75 first=554.336 ms`
- `DA05-COLD background-2 zoom=100 first=365.654 ms`
- `DA05-COLD background-2 zoom=150 first=304.460 ms`
- `DA05-COLD baseline-end-2 zoom=75 first=272.071 ms`
- `DA05-COLD baseline-end-2 zoom=100 first=187.237 ms`
- `DA05-COLD baseline-end-2 zoom=150 first=173.500 ms`
- `DA05-COLD baseline-3 zoom=75 first=277.543 ms`
- `DA05-COLD baseline-3 zoom=100 first=342.587 ms`
- `DA05-COLD baseline-3 zoom=150 first=264.968 ms`
- `DA05-COLD background-3 zoom=75 first=394.315 ms`
- `DA05-COLD background-3 zoom=100 first=276.351 ms`
- `DA05-COLD background-3 zoom=150 first=328.766 ms`
- `DA05-COLD baseline-end-3 zoom=75 first=227.303 ms`
- `DA05-COLD baseline-end-3 zoom=100 first=137.109 ms`
- `DA05-COLD baseline-end-3 zoom=150 first=134.954 ms`

Les premiers rendus du cache sont plus lents que les deux témoins dans huit cas sur neuf ; le neuvième est entre eux. À 75 %, ils prennent 394–554 ms. Cette mesure n’est pas un percentile, mais elle confirme le risque identifié sous Linux. **Cache ARGB non intégré.** La variante du coin direct corrige les écarts visuels locaux, mais ne résout pas la durée de vie du registre temporaire ni ces coûts.

Une dernière variante d’étude compare une image opaque RGB à l’ARGB, avec le coin dessiné directement dans les deux cas. Elle exploite uniquement les régions intérieures opaques. Le format RGB peut rester stocké sur quatre octets par pixel dans le moteur natif ; aucune économie mémoire n’est présumée. Deux profils natifs séparés sont aussi demandés, hors des mesures comparatives : leurs temps seront exclus des conclusions. Les seuils GC-01 restent inchangés.

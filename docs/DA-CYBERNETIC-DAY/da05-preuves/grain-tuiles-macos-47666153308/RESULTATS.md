# Répétition explicite du grain — mesures macOS

[Campagne 47666153308](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47666153308), arbre `49988bf`. Trois séries terminées, chacune témoin / tuiles / témoin. Variante instrumentée hors produit. Chiffres extraits du journal, à trois décimales ; CSV bruts dans l’artefact GitHub. Pas de verdict GC-01.

| Mesure | Série | Témoin avant | Tuiles | Témoin après |
|---|---:|---:|---:|---:|
| 75 % (ms) | 1 | 239.763 | 178.687 | 226.465 |
| 75 % (ms) | 2 | 189.394 | 175.097 | 252.579 |
| 75 % (ms) | 3 | 250.039 | 155.075 | 163.944 |
| 100 % (ms) | 1 | 169.096 | 136.457 | 176.781 |
| 100 % (ms) | 2 | 151.169 | 125.267 | 155.057 |
| 100 % (ms) | 3 | 173.090 | 148.515 | 115.984 |
| 150 % (ms) | 1 | 136.011 | 113.962 | 156.113 |
| 150 % (ms) | 2 | 147.074 | 144.385 | 160.356 |
| 150 % (ms) | 3 | 133.853 | 118.158 | 110.811 |
| Mémoire (Mio) | 1 | 235.750 | 235.125 | 219.750 |
| Mémoire (Mio) | 2 | 220.062 | 236.953 | 237.828 |
| Mémoire (Mio) | 3 | 219.531 | 218.734 | 206.688 |

À 75 %, le prototype est sous les deux témoins dans les trois séries. À 100 % et 150 %, cela se vérifie dans les deux premières, mais le dernier témoin de la troisième série est plus rapide que le prototype. La forte variation des témoins ne permet pas de publier un pourcentage global de gain.

Pas de baisse mémoire reproductible : le prototype se situe entre les témoins des trois séries. Le contrôle Linux élargi montre jusqu’à 3/255 aux origines fractionnaires ; la fidélité CoreGraphics n’a pas encore été comparée pixel à pixel. **Piste conservée, non intégrée à ce stade.** Aucun grain n’est supprimé. La correction produit retenue reste l’occlusion `9263817`. L’étude suivante porte sur les fonds statiques complets, avec propriété et libération des caches à qualifier avant intégration.

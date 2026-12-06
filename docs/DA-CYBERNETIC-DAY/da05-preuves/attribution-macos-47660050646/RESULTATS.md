# Attribution sur macOS — run 47660050646

[Exécution](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47660050646), code `5caef4c`, avant la correction d'occlusion. Trois séries en ordre direct/inversé/direct, avec un témoin avant et après chacune, 21 processus complets. Copie exportée instrumentée, jamais binaire livré. Mode diagnostic GP-01 toutes vues et RSS éditeur ouvert, pas GC-01 complet ni verdict de qualification.

Les 21 journaux de mesures ont été lus. Le téléchargement de l'artefact brut répond HTTP 403 dans cet environnement ; il reste attaché à l'exécution GitHub. Les nombres ci-dessous sont transcrits des journaux (arrondis à trois décimales), pas présentés comme une copie des CSV bruts. `mesures.log` conserve les lignes de l'étape et `synthese-journal.csv` leur extraction.

| Couche omise | Rendu 100 % : séries 1 / 2 / 3, ms | Surcoût mémoire : séries 1 / 2 / 3, Mio |
|---|---|---|
| Aucune, témoin avant | 183,193 / 164,089 / 120,221 | 231,641 / 223,062 / 239,281 |
| Aucune, témoin après | 160,304 / 130,432 / 128,745 | 217,625 / 250,594 / 236,594 |
| Gravure | 117,942 / 100,436 / 98,228 | 192,484 / 199,969 / 217,500 |
| Grain | 120,820 / 101,801 / 109,208 | 224,266 / 243,625 / 244,516 |
| Textes DAY | 158,917 / 123,102 / 117,668 | 215,500 / 245,828 / 228,125 |
| NEXUS DAY | 138,958 / 124,427 / 112,231 | 225,656 / 229,812 / 240,469 |
| Ombres des plaques | 149,884 / 110,438 / 116,387 | 250,797 / 233,797 / 234,875 |

Le témoin varie fortement : ne pas soustraire la seule première exécution pour annoncer un pourcentage. À 100 %, retirer la gravure ou le grain donne néanmoins des temps inférieurs aux deux témoins de chaque série. Sans gravure, le surcoût mémoire est aussi inférieur aux deux témoins de chaque série, mais reste important (192–218 Mio). Les autres différences mémoire chevauchent la dispersion des témoins : pas de causalité mémoire établie pour elles. Les effets ne sont pas additifs et ne justifient aucune suppression artistique.

Suite : qualifier l'occlusion déjà testée, puis comparer un recadrage de la gravure avant son redimensionnement, sans image en cache supplémentaire. Le diagnostic de recadrage conserve une marge de huit pixels source pour le filtre ; son prototype Linux passe HUD-CTX et diffère au plus de 1/255 sur les deux captures nominales. Il reste hors du produit jusqu'à mesure macOS et vérifications visuelles complémentaires.

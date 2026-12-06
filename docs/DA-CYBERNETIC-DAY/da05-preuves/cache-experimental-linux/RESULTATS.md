# Cache de matière — diagnostic Linux non probant

Prototype isolé, aucun fichier produit modifié. Sources : `DayStyle.cpp` (premier cache), `DayStyle-selective.cpp` (admission sélective), `DayStyle-gated.cpp` (sélectif limité aux échelles physiques entières >= 2). LRU de quatre images au plus, limite arithmétique 12 Mio pour pixels ARGB ; `thread_local` volontairement provisoire, inacceptable comme solution livrée car rétention après fermeture.

## Origine de la lenteur à 150 %

Sur série ciblée 10 rendus (mode `SBD_GC01_DIAG_SKIP`) : 239 hits, 32 misses, 28 évictions. Les tailles 1398² (7 817 616 octets) et 1302² (6 780 816 octets) ne rentrent pas ensemble dans 12 Mio. Chacune a raté 10 fois et a été évincée 10 fois. La politique sélective garde la plus grande et dessine directement la plus petite, évitant la réallocation répétée, sans augmenter le plafond.

## Banc GC-01 rapide Linux : direct / cache / direct / cache

| Mesure | direct 1 | cache 1 | direct 2 | cache 2 |
|---|---:|---:|---:|---:|
| GP-01 PERFORMANCE 75 % médiane ms | 96,25 | 110,95 | 117,70 | 95,15 |
| GP-01 PERFORMANCE 100 % médiane ms | 93,14 | 67,99 | 106,73 | 74,43 |
| GP-01 PERFORMANCE 150 % médiane ms | 85,94 | 76,31 | 87,56 | 85,25 |
| GP-02 dynamique p95 ms | 41,39 | 29,88 | 45,26 | 29,44 |
| GP-06 1440 × 900 p95 ms | 107,45 | 72,22 | 111,75 | 68,83 |
| GP-06 2560 × 1440 p95 ms | 311,80 | 285,28 | 305,09 | 330,97 |
| GP-07 geste NEXUS p95 ms | 1,16 | 0,98 | 1,51 | 0,99 |

Variabilité notable. À 75 % Retina (échelle physique 1,5), le cache est volontairement désactivé : pas de causalité possible entre la différence observée et le cache. À 2560 × 1440, pas de gain établi. GP‑05 RSS Linux indisponible (-1) ; pas de conclusion mémoire ni Mac. Comparaison non certifiante à H directe, pas à référence historique. Conditions et séries brutes dans `bench/gc01-*full-*`.

## Visuel et limites

- Premier cache sans restriction : à 75 % densité 1×, double rééchantillonnage provoque un lissage visible de l'usinage (voir `sample-75.png`) ; non acceptable tel quel.
- Cache sélectif/gaté : fallback direct si échelle physique < 2 ou non entière ; capture 1440×900 Retina aux zooms 75, 100, 125, 150 : différence maximale respective 0, 1, 0, 1 niveau RVB sur 255, 99e percentile nul. 12 captures à densité 1× présentent un 99e percentile nul, leurs différences ponctuelles max provenant de la courbe CORE dynamique et restant à distinguer d'autres sources avant généralisation.
- Relevé JSON nominal identique en octets, dix critères R2-T réussis (`gated-r2t.txt`).
- Testée uniquement sous Linux, pas sur Mac. Le type image natif macOS peut conserver une copie CGImage de pixels ; le plafond comptable 12 Mio ne garantit pas 12 Mio de RSS. GPU/CPU, les zooms Retina macOS, multi-instance, destruction du dernier éditeur et budget GS‑05 nécessitent tests.

## Portage éventuel

Faire de la surface partagée actuelle un objet possédant image source et LRU, tenu par les plaques via `shared_ptr` et par le registre global via `weak_ptr`, afin de libérer les images avec la dernière plaque. `Components.h/.cpp` et `DayStyle.h/.cpp` changent ; cache à accès message-thread explicite et clé dimension/échelle ; tests ouverture/fermeture de deux éditeurs, pas de rétention après dernier éditeur, limite effective native + source. Ne pas modifier sans campagne de qualification et comparaison visuelle macOS.

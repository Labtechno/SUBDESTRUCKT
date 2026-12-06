# DA-04 · Qualification technique de CYBERNETIC DAY

## Critères fixés avant les mesures

- Reprendre le relevé PERFORMANCE R2-T et la variante A de DA-03. Comparer à 1440 × 900 en 2× les mêmes rectangles de panneau, NEXUS, sélecteur, liste, touche, PANIC, onglet, valeur et verre. Publier les recadrages côte à côte et leur erreur moyenne RVB (0–255). Le jugement visuel appartient au propriétaire.
- Dessiner en JUCE logiciel avec Inter et Exo 2, conserver les dimensions des cellules et distinguer les états par le relief, le texte ou la forme. Un écran sans données audio doit rester sans courbe.
- Mesurer à 960 × 640, 1440 × 900 et 2560 × 1600, aux zooms 75, 100, 125 et 150 %, en 1× et 2×. La fenêtre est exprimée en points. Compter les octets du cache à partir du pas de ligne réel et comptabiliser la surface de destination à part.
- Après cinq passages de chauffe, chronométrer 30 passages par série et publier médiane et p95. Mesurer la construction du cache à part, le dessin complet à chaud, les ticks sans changement et la mise à jour locale de WT X avec son repère XY, à cadence cible de 30 Hz. Vérifier zéro repeint stabilisé et l'absence de reconstruction du cache pendant les changements de valeur.
- Ajouter une série à 30 Hz avec WT X, XY et le MONITOR simultanés. Rejouer le WAV mono INIT du manuel dans le moniteur, un échantillon sur deux, et présenter séparément sa capture. Les moteurs WT et FM restent sans télémétrie dans ce banc.
- Conserver les seuils définitifs de GC-01, notamment p95 du rafraîchissement ≤ 11,1 ms sur M3 physique de base et objectif p95 de 16,7 ms en interaction directe. Les ratios avec la version 0.4.1 requièrent des passages alternés du véritable éditeur. Une mesure de dessin isolée ne prononce aucun verdict pour ces ratios, l'audio, l'hôte ou le Mac physique.

[Protocole GC-01](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-GRAPHICS-PERFORMANCE-PROTOCOL.md) · [Seuils définitifs, § 4](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM.md)

## Première campagne et correction de la reconstruction du cache

Les deux campagnes initiales ont été exécutées sur le commit `a341cdc62ffb8d4e4bd78a2dd74364073b6f8352`, avec JUCE 9.0.6 (`654bdbc7a9db0dae90849b44abe91f339e9f0768`), en Release. Le moteur de rendu est JUCE logiciel. Le Mac virtuel M1 est celui de [GitHub Actions](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47634351362), macOS 15.8.2 arm64. La machine Linux est une VM KVM AMD EPYC 9V74 avec deux CPU alloués.

Les 24 configurations par plateforme ont abouti. Au format nominal 1440 × 900, zoom 100 %, densité 2×, le p95 de l'interaction avec le moniteur atteint 3,52 ms sous Linux et 3,46 ms sous macOS. Les cas extrêmes de reconstruction du cache atteignent 5,52 s et 8,29 s respectivement, ce qui est incompatible avec une reconstruction à chaque redimensionnement.

Un profilage ponctuel sur Linux, à 1440 × 900 en 2×, attribue une part importante de ce coût aux ombres de JUCE dans un contexte de dessin transformé. Le coût cumulé des 56 potentiomètres descend de 991 à 19 ms avec une restriction du découpage à l'étendue complète des ombres. Le dessin nominal et la planche d'états restent identiques pixel par pixel lors de cet essai A/B. À 960 × 640, zoom 75 %, l'écart maximal est d'un niveau RVB sur 255, avec une erreur moyenne par canal inférieure à 0,0002 niveau.

La correction se limite au banc isolé. Une seconde campagne conserve le même protocole, les mêmes tailles, les mêmes mesures et les mêmes références visuelles. Les preuves initiales sont conservées dans [Linux](da04-preuves/linux-initial/) et [macOS](da04-preuves/macos-initial/).

## Résultats après optimisation

Commit mesuré `3ad26c0b0be605e450c68d97f97a3de1b7c6d6f4`, [campagne macOS réussie](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47635558534). Les deux plateformes ont chacune produit 24 configurations et 2 880 échantillons chronométrés (quatre séries de 30 par configuration). Le p95 est le 29ᵉ résultat sur 30 après tri. Le temps d'attente entre les ticks de 30 Hz est exclu du chronométrage.

### Temps de dessin

| Mesure | Linux initial | Linux optimisé | macOS initial | macOS optimisé |
|---|---:|---:|---:|---:|
| Construction du cache à 1440 × 900, 100 %, 2× | 2 040 ms | **158 ms** | 2 849 ms | **160 ms** |
| Construction maximale sur les 24 configurations | 5 518 ms | **330 ms** | 8 290 ms | **347 ms** |
| Dessin complet nominal à chaud, p95 | 6,95 ms | 5,94 ms | 12,88 ms | 4,80 ms |
| Interaction WT X et XY nominale, p95 | 2,01 ms | 0,99 ms | 1,71 ms | 1,89 ms |
| Interaction et MONITOR nominale, p95 | 3,52 ms | 2,87 ms | 3,46 ms | 3,62 ms |
| Interaction WT X et XY, pire p95 | 11,58 ms | 5,93 ms | 7,81 ms | 4,02 ms |
| Interaction et MONITOR, pire p95 | 10,34 ms | 8,64 ms | 23,60 ms | 21,54 ms |
| Repeints périodiques sur scène stabilisée | 0 | 0 | 0 | 0 |

Après optimisation, le coût nominal de reconstruction est réduit d'environ 13 fois sous Linux et 18 fois sous macOS. La reconstruction des grandes surfaces reste suffisamment coûteuse pour justifier une invalidation locale des ressources et une reconstruction différée lorsque le redimensionnement continu se termine.

Le tableau suivant donne le p95 de l'interaction avec le MONITOR pour les quatre zooms du banc optimisé, en millisecondes. Chaque cellule correspond à une série distincte.

| Fenêtre | Densité | Linux 75 % | 100 % | 125 % | 150 % | macOS 75 % | 100 % | 125 % | 150 % |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 960 × 640 | 1× | 1,63 | 1,67 | 0,87 | 0,62 | 2,31 | 4,73 | 1,72 | 1,07 |
| 960 × 640 | 2× | 8,64 | 1,50 | 2,04 | 0,97 | 2,60 | 5,03 | 3,76 | 1,67 |
| 1440 × 900 | 1× | 1,14 | 0,89 | 1,28 | 4,95 | 2,30 | 1,60 | 2,06 | 2,27 |
| 1440 × 900 | 2× | 1,18 | 2,87 | 5,89 | 8,44 | 2,90 | 3,62 | 5,74 | 2,09 |
| 2560 × 1600 | 1× | 1,21 | 1,84 | 1,17 | 1,24 | 2,11 | 2,85 | 3,21 | 1,66 |
| 2560 × 1600 | 2× | 1,73 | 1,98 | 2,60 | 4,74 | 4,63 | 3,85 | **21,54** | 7,70 |

Sur macOS virtuel, la série 2560 × 1600 à 125 % Retina compte deux mesures élevées, 21,54 et 34,28 ms, les 28 autres étant comprises entre 1,54 et 4,53 ms (médiane 2,12 ms). Le p95 dépasse donc le repère de 11,1 ms de GC-01, et une mesure dépasse le cycle de 33,3 ms. La cause de ces deux valeurs reste indéterminée. La recette sur Mac Studio physique, présentée ci-dessous, complète ce résultat. Le p95 maximal du dessin complet à chaud atteint 23,30 ms sous Linux et 32,16 ms sous macOS. Ce dessin intervient à l'ouverture ou lors d'un changement de vue, contrairement aux mises à jour locales à 30 Hz.

Chaque configuration vérifie que les 30 gestes et les 30 rafraîchissements mesurés déclenchent un repeint local. La dernière image après repeint local est comparée pixel par pixel à un dessin complet de même état. Le contrôle a réussi dans les 96 configurations des quatre campagnes.

### Mémoire des ressources graphiques

| Fenêtre | Cache 1× | Cache 2× | Destination 2× |
|---|---:|---:|---:|
| 960 × 640 | 2,36 Mio | 9,39 Mio | 9,38 Mio |
| 1440 × 900 | 4,96 Mio | 19,79 Mio | 19,78 Mio |
| 2560 × 1600 | 15,64 Mio | 62,52 Mio | 62,50 Mio |

Mesures identiques sur les deux plateformes et les quatre zooms. Le cache comprend l'image ARGB de la fenêtre et une tuile de grain de 64 × 64 pixels. Le zoom modifie le dessin dans la surface visible. Les valeurs sont calculées à partir du pas de ligne effectif. À la taille maximale Retina, cache et destination représentent ensemble 125,02 Mio. L'image supplémentaire de vérification, allouée après les mesures, représente 62,50 Mio. Le décodage audio, les polices, les allocations transitoires et la mémoire résidente du processus complet sont hors de ce comptage. GS-05 nécessitera la mesure du véritable éditeur avec son ouverture et sa fermeture répétées.

**À implémenter lors de l'intégration, après validation** : caches locaux mutualisés pour les fonds de panneau, les états statiques NEXUS et les cadres d'écran, bornés aux dimensions visibles. Redessiner les ombres et textures lors d'un changement effectif de taille ou de densité, avec une stratégie différée pendant le redimensionnement continu. Mesurer la mémoire réelle de cette architecture.

## Évaluation visuelle et périmètre du banc

![Comparaison des composants DA-03 et DA-04](da04-preuves/macos/comparaison.png)

La comparaison prend les mêmes coordonnées du relevé DA-03, à 2× natif, pour onze recadrages. Le rendu macOS optimisé présente une erreur moyenne RVB comprise entre 3,64 niveaux sur 255 pour « sans effet » et 12,34 pour l'afficheur de valeur. Les écarts proviennent notamment du relief, des gradients, des marges optiques et du rendu des textes. L'erreur est fournie à titre descriptif, sans seuil d'acceptation visuelle inventé.

Les captures nominales et les planches d'états produites avant et après optimisation sont identiques pixel par pixel dans les deux environnements. À 75 % et 960 × 640, les variations du lissage au bord des ombres se limitent à un niveau RVB sur 255.

![États des composants](da04-preuves/macos/etats-2x.png)

- La céramique claire, le titane, les inserts ardoise, les afficheurs en verre clair et les accents normatifs sont rendus avec JUCE. Inter et Exo 2 sont chargées à partir des fichiers locaux. Les licences OFL sont présentes dans [fonts](fonts/).
- Le banc reprend le relevé à 1440 × 900 et fait varier le zoom de la scène. À 960 × 640, la fenêtre coupe une partie du relevé fixe. L'implantation adaptative, le défilement et les gestes complets relèvent de l'éditeur de production à DA-05.
- Les états visuels (survol, pression, sans effet, indisponible, modulation, bipolaire, focus) sont dessinés dans la planche isolée. Le déplacement simulé de WT X et les repères XY servent au chronométrage.
- Les écrans PRISM, CROSS et FM WAVE affichent « NO DATA ». Le MONITOR dessine le WAV INIT mono 48 kHz réellement exporté par le synthétiseur pour son manuel 0.3.3, décimé comme dans ScopeView. La télémétrie temps réel, les axes détaillés, les interactions des écrans, l'oscilloscope et le spectre définitifs seront ceux du produit.
- Le traitement de la marque reprend celui du relevé. Le logo fait l'objet de son arbitrage séparé.

[Prototype nominal Retina](da04-preuves/macos/prototype-2x.png) · [Taille minimale à 75 %](da04-preuves/macos/minimum-75.png)

## Preuves reproductibles

- Linux optimisé : [conditions](da04-preuves/linux/machine.txt), [résumé des 24 configurations](da04-preuves/linux/mesures.csv), [2 880 mesures](da04-preuves/linux/echantillons.csv), [comparaison](da04-preuves/linux/comparaison.png), [écarts RVB](da04-preuves/linux/ecarts.csv).
- macOS optimisé : [conditions](da04-preuves/macos/machine.txt), [résumé des 24 configurations](da04-preuves/macos/mesures.csv), [2 880 mesures](da04-preuves/macos/echantillons.csv), [comparaison](da04-preuves/macos/comparaison.png), [écarts RVB](da04-preuves/macos/ecarts.csv).
- Archives des campagnes GitHub : [initiale](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47634351362) et [optimisée](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47635558534). Les archives ont été vérifiées par SHA-256.

Pour exécuter le même banc sur la machine physique du propriétaire, depuis son dépôt Mac, après récupération de la branche :

```bash
cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && bash tools/da04/run.sh
```

La commande compile uniquement l'exécutable de qualification et affiche à la fin le dossier de sortie horodaté. Le script utilise CMake, JUCE 9.0.6 épinglé et Python/Pillow pour la planche comparative si disponibles.

## Recette physique sur le Mac Studio du propriétaire

Campagne effectuée le 6 décembre 2026 sur **Mac Studio Apple M4 Max (Mac16,9)**, macOS 26.5.2 (25F84), JUCE 9.0.6, CMake 4.5.1, commit `4fdf82c702eb7d60139731cb702c3994588cc9af`. Le code du banc est identique à celui du commit optimisé `3ad26c0`. L'archive transmise par le propriétaire a pour SHA-256 `ab4f660434b6c6806a53d2c2809efc1c04cea42834ef97bcad8a3a1e1cb55dbb`.

Le journal du Terminal confirme la réussite de la compilation et des 24 configurations, ainsi que la vérification pixel par pixel des repeints locaux. Les 2 880 échantillons bruts sont complets (30 par série, quatre séries par configuration). Les médianes et p95 ont été recalculés et correspondent à ceux du résumé, à la précision d'enregistrement près.

| Mesure | Mac Studio M4 Max |
|---|---:|
| Construction du cache à 1440 × 900, 100 %, 2× | **88,73 ms** |
| Reconstruction maximale du cache | 137,21 ms |
| Dessin complet nominal à chaud, p95 | 1,65 ms |
| Dessin complet à chaud, pire p95 | 4,80 ms |
| Interaction WT X et XY nominale, p95 | 1,96 ms |
| Interaction WT X et XY, pire p95 | 2,82 ms |
| Interaction et MONITOR nominale, p95 | **2,95 ms** |
| Interaction et MONITOR, pire p95 | **4,74 ms** |
| Temps maximal individuel interaction et MONITOR | 4,88 ms |
| Repeints périodiques sur scène stabilisée | 0 |

Le tableau donne le p95 de l'interaction avec le MONITOR sur Mac Studio en millisecondes.

| Fenêtre | Densité | 75 % | 100 % | 125 % | 150 % |
|---|---|---:|---:|---:|---:|
| 960 × 640 | 1× | 1,51 | 1,50 | 1,38 | 0,89 |
| 960 × 640 | 2× | 2,41 | 2,68 | 2,50 | 1,46 |
| 1440 × 900 | 1× | 1,90 | 1,89 | 1,94 | 1,90 |
| 1440 × 900 | 2× | 2,74 | 2,95 | 4,16 | 4,09 |
| 2560 × 1600 | 1× | 1,76 | 2,13 | 2,08 | 2,26 |
| 2560 × 1600 | 2× | 2,89 | 3,45 | 4,09 | 4,74 |

Les 720 échantillons de la série interaction et MONITOR, les 720 de geste seul et les 720 de dessin complet à chaud restent chacun sous 11,1 ms. Le cas à 2560 × 1600, 125 %, 2× qui présentait deux pointes sur la VM macOS atteint un p95 de 4,09 ms sur le Mac Studio. Les valeurs élevées de la VM ne se reproduisent donc pas sur cette machine physique. La mémoire graphique mesurée est identique aux campagnes virtuelles, avec 19,79 Mio au nominal Retina et 62,52 Mio au maximum pour le cache.

Les trois PNG (prototype nominal, planche d'états, taille minimale) sont identiques octet par octet à leurs équivalents macOS virtuels optimisés. La comparaison avec DA-03 a été générée à partir des PNG transmis, avec des écarts RVB identiques à ceux de macOS virtuel.

[Conditions](da04-preuves/mac-studio/machine.txt) · [24 configurations](da04-preuves/mac-studio/mesures.csv) · [2 880 échantillons](da04-preuves/mac-studio/echantillons.csv) · [Comparaison](da04-preuves/mac-studio/comparaison.png) · [Écarts RVB](da04-preuves/mac-studio/ecarts.csv)

La recette physique du **banc isolé** sur le Mac Studio choisi est réussie. Le cache peut être construit en moins de 138 ms sur cette machine, ce qui confirme l'intérêt de l'optimisation et de la reconstruction locale et différée en production. La mesure sur Mac M4 Max complète les deux plateformes virtuelles. La qualification GC-01 du véritable éditeur, avec la ligne de base comparative et le seuil absolu sur machine M3 de base, reste à réaliser à l'intégration.

## Tests du produit et état de la branche

Le plugin, ses sources DSP, ses fichiers d'interface et les exceptions des tests ont conservé leur contenu à l'identique depuis le commit de reprise `328985c`.

- [CI de production macOS sur 328985c](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47632140319) : **SUCCESS**, quatre jobs réussis.
- [Campagne de preuves GC-01 héritée, run 170](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47632140335) : **FAIL**. AUT-02 (exception documentée), ainsi que BL-COST-01 (2,20 ms pour BANK LAB, seuil 2 ms) et S-COST-01 (2,48 ms pour TOOLS, seuil 2 ms) figurent au journal. La CI de production du même commit étant verte, ces dépassements restent à surveiller sans modification des seuils.
- Linux local : compilation cœur et wrapper réussie. La [barrière du produit](da04-preuves/linux-initial/barriere-produit.txt) est refusée. ST-02 (39 migrations audio bit à bit sur 40), empreintes ZC-03 indisponibles sur Linux et absence du résultat D2R-03 sont rapportés côté cœur. Côté wrapper, ROB-ASYNC et AUT-02 sont signalés avant interruption X11 (BadWindow). Les [journaux cœur](da04-preuves/linux-initial/core-produit.txt) et [wrapper](da04-preuves/linux-initial/wrapper-produit.txt) sont conservés. La recette macOS fait foi selon les consignes du chantier.
- [CI de production du commit optimisé 3ad26c0](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47635558537) : lancée.

## Verdict et arbitrages

| Critère | Verdict |
|---|---|
| Dessin JUCE de la bibliothèque et planche d'états | Prototype réalisé, mesuré et validé visuellement par le propriétaire le 2026-12-06, avec réserves |
| Matrice 3 tailles × 4 zooms × 2 densités | Mesures complètes sur Linux, macOS virtuel et Mac Studio physique |
| Repeints inutiles à l'arrêt et intégrité du dessin partiel | Vérifiés sur les 120 configurations des cinq campagnes |
| Reconstruction du cache | Amélioration mesurée, architecture de cache de production à qualifier |
| GC-01 comparatif complet, GS-01 à GS-07 | À exécuter lors de l'intégration avec l'éditeur réel et les seuils existants |
| Recette du banc isolé sur Apple Silicon physique | RÉUSSIE sur Mac Studio M4 Max. Référence GC-01 sur M3 de base à qualifier à l'intégration |
| DA-04 | VALIDÉ et clôturé le 2026-12-06. Passage à DA-05 autorisé. |

Le rendu de CYBERNETIC DAY est techniquement réalisable en JUCE. Les résultats sur Mac Studio confirment la faisabilité du dessin et des interactions mesurées. La taille des caches, la reconstruction lors du redimensionnement, la télémétrie réelle et les critères GC-01 restent à traiter à l'intégration.

**Décisions du propriétaire du 2026-12-06**

1. Rendu et planche de composants : « Valider le rendu avec les réserves (Recommandé) ».
2. Machine physique pour le banc : « Mon Mac Studio (Recommandé) ». Les mesures du banc sur cette machine ont réussi. La cible GC-01 reste le M3 de base.
3. Clôture de DA-04 et passage à DA-05 : « Valider DA-04 et passer à DA-05 (Recommandé) ».

[Registre DECISIONS.md](DECISIONS.md).

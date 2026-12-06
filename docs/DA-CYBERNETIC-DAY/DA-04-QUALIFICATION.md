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

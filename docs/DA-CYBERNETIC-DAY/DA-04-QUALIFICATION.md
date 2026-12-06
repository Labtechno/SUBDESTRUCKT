# DA-04 · Qualification technique de CYBERNETIC DAY

## Critères fixés avant les mesures

- Reprendre le relevé PERFORMANCE R2-T et la variante A de DA-03. Comparer à 1440 × 900 en 2× les mêmes rectangles de panneau, NEXUS, sélecteur, liste, touche, PANIC, onglet, valeur et verre. Publier les recadrages côte à côte et leur erreur moyenne RVB (0–255). Le jugement visuel appartient au propriétaire.
- Dessiner en JUCE logiciel avec Inter et Exo 2, conserver les dimensions des cellules et distinguer les états par le relief, le texte ou la forme. Un écran sans données audio doit rester sans courbe.
- Mesurer à 960 × 640, 1440 × 900 et 2560 × 1600, aux zooms 75, 100, 125 et 150 %, en 1× et 2×. La fenêtre est exprimée en points. Compter les octets du cache à partir du pas de ligne réel et comptabiliser la surface de destination à part.
- Après cinq passages de chauffe, chronométrer 30 passages par série et publier médiane et p95. Mesurer la construction du cache à part, le dessin complet à chaud, les ticks sans changement et la mise à jour locale de WT X avec son repère XY, à cadence cible de 30 Hz. Vérifier zéro repeint stabilisé et l'absence de reconstruction du cache pendant les changements de valeur.
- Ajouter une série à 30 Hz avec WT X, XY et le MONITOR simultanés. Rejouer le WAV mono INIT du manuel dans le moniteur, un échantillon sur deux, et présenter séparément sa capture. Les moteurs WT et FM restent sans télémétrie dans ce banc.
- Conserver les seuils définitifs de GC-01, notamment p95 du rafraîchissement ≤ 11,1 ms sur M3 physique de base et objectif p95 de 16,7 ms en interaction directe. Les ratios avec la version 0.4.1 requièrent des passages alternés du véritable éditeur. Une mesure de dessin isolée ne prononce aucun verdict pour ces ratios, l'audio, l'hôte ou le Mac physique.

[Protocole GC-01](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-GRAPHICS-PERFORMANCE-PROTOCOL.md) · [Seuils définitifs, § 4](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM.md)

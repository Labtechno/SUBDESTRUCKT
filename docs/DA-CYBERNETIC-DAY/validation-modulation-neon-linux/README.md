# Indicateurs de modulation — 2026-12-08

Retouche demandée par le propriétaire : éloigner le premier anneau du potard, séparer les points alignés et remplacer le graphite par une couleur néon vive.

- Couleur DAY : magenta `#FF00D4`, identique pour les arcs, les points et le compteur de liaisons supplémentaires.
- Géométrie partagée entre peinture et prise à la souris ; points de rayon fixe pendant le glisser.
- Espace libre minimal : **1,55 px** entre la coque DAY et le premier point, **1,50 px** entre deux points alignés.
- Le point extérieur à midi reste entier. Les commandes horizontales modulées réservent leur empreinte et séparent leur libellé/valeur ; sans liaison, leur disposition initiale revient.
- Aucun changement du moteur audio, des profondeurs ou de la gestion des liaisons.

Validation Linux/JUCE 9.0.6 : cible `subdestruckt_wrapper_tests`, mode `SBD_DAY_MOD_RINGS_TEST=<dossier>`, **80 contrôles, 0 échec**, code de sortie 0. Build incrémental terminé sans travail restant. Le banc couvre les trois tailles, deux/trois points alignés, les points à midi, leur couleur réellement peinte, les commandes compactes, la sélection de l'anneau, le glisser sans changement de Base, Undo et le recalcul de disposition après ajout/suppression de liaisons.

Captures natives du véritable éditeur à 1440 × 900, recadrages rendus en ×4 :

- [FM INDEX, trois liaisons](fm-index.png)
- [FM INDEX, points à midi](fm-index-midi.png)
- [FM RATIO compact](fm-ratio-compact.png)
- [Journal du banc](geometry.log)

Cette validation ne constitue pas un essai d'installation sur le Mac Studio.

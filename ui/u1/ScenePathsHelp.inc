// Catalogue local du § 4.2 et aide de scène de TRAJETS T3.
constexpr Text pathTexts[] = {
  {"ui.paths.op", "PATHS", "OP", "Choisissez l’opérateur dont vous voulez dessiner ou effacer le trajet.", "OP", "Choose the operator whose path you want to draw or clear."},
  {"ui.paths.draw", "PATHS", "DRAW PATH", "Dessinez dans la scène. Relâchez pour fermer la boucle. Échap annule le dessin.", "DRAW PATH", "Draw on the stage. Release to close the loop. Escape cancels the drawing."},
  {"ui.paths.pen", "PATHS", "Crayon", "Gauche et droite règlent PAN. Rapprochez le tracé de YOU pour monter LVL.", "Pencil", "Move left or right to set PAN. Draw closer to YOU to raise LVL."},
  {"ui.paths.stage", "PATHS", "Scène", "La boule de l’opérateur sélectionné suit son trajet. Utilisez CLEAR pour la déplacer à la main.", "Stage", "The selected operator’s ball follows its path. Use CLEAR to move it by hand."},
  {"ui.paths.lock", "PATHS", "Trajet", "Cette boule suit son trajet et les modulations. CLEAR rend la main.", "Path", "This ball follows its path and modulation. Clear the path to move it by hand."},
  {"ui.paths.clear", "PATHS", "CLEAR", "Effacez le trajet de cet opérateur. UNDO le rétablit.", "CLEAR", "Clear this operator’s path. UNDO restores it."},
  {"ui.paths.speed", "PATHS", "SPEED", "Réglez la durée d’un tour pour les quatre opérateurs. En secondes, Maj affine le réglage.", "SPEED", "Set the loop time for all four operators. In seconds mode, hold Shift for fine adjustment."},
  {"ui.paths.sync", "PATHS", "SYNC", "Sur ON, un tour dure le nombre de mesures choisi. Sur OFF, réglez sa durée de 60 ms à 5 min.", "SYNC", "When on, choose a loop length in bars. When off, choose a time from 60 ms to 5 min."},
  {"ui.paths.start", "PATHS", "START", "A continue entre les notes. B ramène les quatre trajets au départ à chaque note.", "START", "A keeps moving between notes. B restarts all four paths on each note."},
  {"ui.paths.base", "PATHS", "PAN / LVL", "Le trajet règle la position. La valeur de base sera reprise après CLEAR.", "PAN / LVL", "The path sets the position. CLEAR restores the current base value."},
};

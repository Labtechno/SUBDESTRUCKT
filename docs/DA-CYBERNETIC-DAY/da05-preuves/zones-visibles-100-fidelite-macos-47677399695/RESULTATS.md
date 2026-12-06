# Fidélité native — correction limitée au zoom 100 %

Source `3e7a34d`, macos-15 Apple Silicon, JUCE 9.0.6. [Campagne 47677399695](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47677399695), trois jeux de 18 images : témoin initial, prototype et témoin final. HUD 8/8, R2T 10/10 et JSON PERFORMANCE identique. HUD-CTX : 30 afficheurs, 2 301 430 pixels opaques comparés, zéro écart.

Les neuf captures aux zooms 75, 125 et 150 % sont strictement identiques aux témoins. À 100 % et dans les deux captures nominales, les écarts de dessin sont de 2–3/255. Une capture 1920×1200 présente aussi un écart de texte de barre supérieure, jusqu’à 151/255 : **la même variation apparaît entre les deux témoins**, sans optimisation.

L’[audit 47678363702](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47678363702) réanalyse les images déjà produites sur GitHub, sans compilation ni nouvelle capture. Face au témoin final, le maximum candidat est de 3/255 sur cette image comme sur les autres. Aucun pixel candidat dépassant 3/255 face au témoin initial n’est situé hors des pixels qui changent entre témoins. La zone variable est x=1700–1725, y=19–31, dans la barre supérieure, hors des plaques modifiées. Les trois comparaisons complètes sont conservées ; la variation n’est ni masquée dans l’oracle ni supprimée des données.

La variante ciblée évite donc les erreurs de raccord de l’ancienne découpe fractionnaire. Elle peut entrer en qualification de production à 100 % sur Mac. Ce constat ne vaut ni validation GC-01 ni recette Reason. Les images originales restent dans l’artefact de la campagne ; le téléchargement direct depuis cet environnement étant refusé par le service de stockage, l’audit les a analysées sur GitHub.

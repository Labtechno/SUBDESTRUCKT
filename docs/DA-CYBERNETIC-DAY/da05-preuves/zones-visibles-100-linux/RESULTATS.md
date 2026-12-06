# Correction ciblée : découpe à 100 % uniquement

Reprise autorisée par le propriétaire le 6 décembre : « ok, qu’est ce qu’on attend ? ». La discussion suivante distingue explicitement conformité GC-01 et utilisabilité sur son Mac Studio ; aucune modification des seuils ni validation physique implicite.

La variante conserve le dessin actuel dès qu’un ancêtre possède une échelle, une rotation, une translation fractionnaire, un effet ou une transparence, ou que l’échelle physique n’est pas entière. À 100 % sur une surface standard 1×/2×, elle découpe les zones visibles en rectangles logiques entiers, sans reconstruction de l’origine physique ni modification de la transformation du Graphics. Aucun cache, DSP ou placement modifié. Prototype isolé tant que les contrôles natifs ne sont pas terminés.

Résultats Linux : 18 captures. Les neuf captures aux zooms 75, 125 et 150 % sont strictement identiques au témoin. Les neuf autres présentent au maximum 2/255, avec 60 à 127 pixels différents. JSON PERFORMANCE identique. HUD 8/8 ; HUD-CTX : 30 afficheurs, 2 301 478 pixels opaques comparés, zéro écart. Compilation Release du prototype réussie.

La campagne native inclut désormais un second témoin de capture pour distinguer l’effet du prototype d’une variation du banc. Le comparateur reste descriptif : le succès du workflow n’est pas une approbation visuelle automatique. Le rendement doit être confirmé à 100 % ; aucun gain nouveau n’est revendiqué ici.

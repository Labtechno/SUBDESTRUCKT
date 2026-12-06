# Recadrage avant redimensionnement — variante rejetée

[Exécution](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47662443675), arbre `8832219`, incluant l'occlusion. Trois séries : témoin / recadrage / témoin. Les neuf séries sont terminées. Chiffres extraits du journal de l'étape, arrondis à trois décimales ; l'artefact brut reste sur GitHub.

À 100 %, le recadrage est **plus lent que les deux témoins de chaque série** : 223,079 contre 139,569 / 158,540 ms ; 172,455 contre 137,800 / 164,864 ms ; 163,757 contre 156,284 / 112,617 ms. À 75 %, deux séries sont également au-dessus des deux témoins. Aucun gain stable à 150 % ni en mémoire : les surcoûts du recadrage sont 254,297 / 259,578 / 194,828 Mio, face à des témoins de 226,609 à 251,781 Mio. Les variations interdisent de retenir le seul chiffre favorable de la dernière série.

**Recadrage non intégré au produit.** Le prototype Linux différait au maximum de 1/255 sur deux captures nominales et passait HUD-CTX ; cela ne prédisait pas son coût CoreGraphics. La forme d'optimisation conservée demeure l'occlusion avec garde-fous (`9263817`). Aucun seuil n'est modifié.

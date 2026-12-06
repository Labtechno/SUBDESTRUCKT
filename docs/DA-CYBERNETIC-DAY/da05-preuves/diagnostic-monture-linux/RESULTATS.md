# Suppression du dessin masqué dans la monture — étude non intégrée

Deux alternances rapides Linux, même ensemble d'objets produit du wrapper, seule variation R2Style.cpp. Les modules et objets UI communs du wrapper ont été réutilisés pour la liaison du banc ; les anciens objets UI du banc n'ont pas servi à ces mesures. Toutes les mesures sont diagnostiques, non certifiantes. Aucun changement de source produit retenu.

| Mesure (ms) | Avant 1 | Variante 1 | Avant 2 | Variante 2 |
|---|---:|---:|---:|---:|
| Rendu 100 % médiane | 88,06 | 88,57 | 92,15 | 85,72 |
| Rafraîchissement p95 | 41,44 | 39,66 | 43,29 | 41,97 |
| Redimensionnement 1440 × 900 p95 | 94,38 | 93,74 | 108,16 | 99,04 |

Gain faible et variable, insuffisant pour retenir le changement. Les captures nominales dev-1x et dev-2x sont identiques pixel pour pixel. Les captures avec note tenue et zooms contiennent des différences non attribuées (courbe dynamique entre autres), donc aucune identité générale n'est revendiquée. HUD 8/8 et R2-T 10/10 passent dans les deux variantes. Ne pas utiliser les valeurs audio de cette étude comme qualification (les captures ont commencé en fin de dernière exécution).

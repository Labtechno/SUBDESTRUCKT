# DA-05 · Intégration PERFORMANCE

Ouverture autorisée par le propriétaire le 6 décembre 2026 après la clôture DA-04. Référence visuelle : DA-03 validée en verre fumé, avec les décisions de DA-01 à DA-04.

## Critères avant l'intégration et les mesures

- Appliquer la finition CYBERNETIC DAY à PERFORMANCE et à la barre qui l'accompagne. Préserver les bornes des composants, leurs libellés, valeurs, unités, états, sources, données, comportement et interactions. Conserver les dispositions existantes aux quatre zooms et aux différentes tailles de fenêtre.
- Réutiliser les matières et couleurs validées et les polices Inter/Exo 2 sous licence OFL. Le rouge reste réservé aux fonctions critiques et la modulation est représentée en graphite. Maintenir les repères de traçage et d'accessibilité fonctionnels.
- Comparer les captures du véritable éditeur à la DA-03, en distinguant écarts graphiques et fonctionnels. Vérifier les états et les fenêtres à 75, 100, 125 et 150 %.
- Exécuter le cœur et le wrapper avec leur barrière, préserver les critères et la liste des exceptions. Documenter chaque adaptation d'un oracle de couleur devenu obsolète et vérifier le nouveau contrat sans assouplissement.
- Exécuter GC-01 sur l'éditeur réel avec son protocole et sa référence historique, publier les résultats y compris les réserves. Les seuils restent ceux de l'addendum B2-00. La cible physique GC-01 est le M3 de base.
- Qualifier la construction et l'usage dans Reason 14 sur le Mac du propriétaire, après la CI et la comparaison visuelle. Clôture sur décision du propriétaire.

[Rapport DA-04](DA-04-QUALIFICATION.md) · [Décisions](DECISIONS.md) · [Protocole GC-01](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-GRAPHICS-PERFORMANCE-PROTOCOL.md)

## Première intégration (en cours de qualification)

Le peintre de matières DA-04 est déplacé dans `ui/day/CeramicPainters` et partagé par le banc et le produit. Les fontes sont embarquées par JUCE BinaryData. La racine PERFORMANCE et sa barre activent localement le rendu CYBERNETIC DAY. Les autres pages continuent d'utiliser les peintres historiques en attendant leurs lots de déclinaison.

Les panneaux, la barre, les rotatifs, les choix, les listes, les onglets, les touches et les montures sont dessinés à partir des géométries et données du véritable éditeur. Les anneaux de modulation utilisent un graphite ardoise, en conservant les rayons et les positions de prise à la souris. Les contrôles de couleur MO-RING-01 et de course O-1i sélectionnent la couleur attendue selon la page. Leurs critères géométriques et leurs seuils sont inchangés. Les peintres R1 et les oracles historiques indépendants restent disponibles pour les autres pages.

### Première vérification Linux

Compilation du wrapper en Release avec JUCE 9.0.6 réussie. Le mode SBD_R2U_DUMP a fourni les captures à densité 1× et 2× du véritable éditeur. Les **120 éléments du relevé JSON sont strictement identiques** au relevé DA-03, y compris leurs bornes, libellés, valeurs et états.

![Comparaison PERFORMANCE](da05-preuves/linux-premiere-integration/comparaison-performance.png)

Les dix critères de la suite ciblée SBD_R2T_TESTS passent, dont le nombre de commandes, les changements de types contextuels, les dispositions nominales et compactes, l'agrandissement de MONITOR, les gestes du prisme, la stabilité de CARRIER et les menus. L'image Linux nominale montre les signaux réels PRISM, FM WAVE et SCOPE. Dans cette première capture, la courbe CROSS est absente à l'instant du relevé. Les 12 captures complémentaires aux différents zooms confirment la présence de la courbe CROSS mesurée en violet.

[Capture native Retina](da05-preuves/linux-premiere-integration/dev-2x.png) · [Relevé JSON](da05-preuves/linux-premiere-integration/perf.json) · [Tests R2-T](da05-preuves/linux-premiere-integration/r2t-tests.txt) · [MONITOR agrandi](da05-preuves/linux-premiere-integration/t-perf-1440x900-monitor.png)

### Captures des tailles et zooms pris en charge

L'option de capture `SBD_DA05_ZOOMS=1` du banc R2-T produit les douze images (trois tailles et quatre zooms), avec le signal issu du véritable processeur. Les zones qui dépassent la fenêtre utilisent le défilement existant, dont l'accessibilité a été contrôlée par RT-LAY-03. Le moniteur est également capturé agrandi.

![Douze configurations](da05-preuves/linux-zooms/planche.png)

[Captures natives](da05-preuves/linux-zooms/) · [Barrière Linux](da05-preuves/linux-premiere-integration/barriere.txt) · [Journal wrapper](da05-preuves/linux-premiere-integration/wrapper-complet.txt)

La tentative de suite Linux complète reprend le journal du cœur de DA-04, dont les sources, la configuration et les tests sont inchangés. Le wrapper s'interrompt au même événement X11 BadWindow (PB) qu'avant l'intégration. La barrière reste refusée sur cet environnement. La suite macOS complète fait foi.

### Suite du lot

La première intégration est proposée pour qualification. CI macOS complète, campagne GC-01, contrôle des oracles de couleur, lisibilité de la télémétrie et recette Reason 14 restent à vérifier. Les critères de clôture demeurent ceux définis en tête de ce rapport. DA-05 est ouvert.

### Premier diagnostic de performances sur l'éditeur réel

Le banc GC-01 a terminé 71 séries sous Linux en mode rapide (commit d'intégration `4c12b77`, 8 passages + 2 chauffes pour GP-01). Les journaux de cette mesure non probante sont disponibles [ici](da05-preuves/linux-gc01-rapide/). Aucun repeint périodique au repos. Le p95 du geste NEXUS est de 3,03 ms. Le p95 de la série PERFORMANCE dynamique (tick et rendu forcé) est de 59,30 ms et le rendu complet à 100 % a une médiane de 130,85 ms. Le coût d'ouverture au zoom et de redimensionnement doit être examiné avec la comparaison sur la même machine. Le banc rapide Linux ne valide aucun seuil comparatif GC-01 ni le seuil physique M3.

Les campagnes de qualification du commit `4c12b77` sont lancées sur GitHub : [production](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521296), [preuves GC-01](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521142), [bibliothèque](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521318) et [banc isolé DA-04](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47638521126).

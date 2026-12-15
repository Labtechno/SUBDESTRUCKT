# Passage Mac de SUBDESTRUCKT

Depuis la racine du dépôt complet, sur `feature/arch-g4-full-development`, lancer une seule commande dans Terminal.

```sh
tools/passage-mac/passage-mac.sh
```

Utiliser le Mac Apple Silicon sur secteur, session graphique ouverte, avec les outils de compilation Xcode, CMake, Ninja, Git et Python 3. JUCE 9.0.6 est lu dans `~/DEV/SUBDESTRUCKT/local-build/JUCE-9.0.6` ou à l’emplacement indiqué par `SUBDESTRUCKT_JUCE_DIR`. Garder le Mac disponible pendant le passage. Éviter toute autre activité pendant la ligne « Mesure isolée ».

La commande prend le dernier commit local, ignore les modifications non enregistrées et compile des exports propres du produit et de ses références. Elle ne publie et n’installe rien. Elle ouvre les fenêtres des essais JUCE. Les journaux complets et les séries restent dans `~/DEV/SUBDESTRUCKT-PASSAGES-MAC/`. Le [registre et les relevés](../../docs/TENSOR/PASSAGES-MAC/REGISTRE.md) conservent aussi les échecs et interruptions.

Le code 0 indique un passage conforme aux [règles de l’étape C](../../docs/TENSOR/CONSIGNE-CODEX-T5.md), même si la barrière brute retrouve les défauts de référence. Le code 2 accompagné de « NON CONCLUANT » autorise une nouvelle mesure après vérification de la charge, dans la limite de trois passages par commit. Tout autre échec exige un arrêt et un diagnostic. Ne jamais effacer d’entrée ou d’archive.

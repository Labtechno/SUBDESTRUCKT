# Passage Mac de SUBDESTRUCKT

Depuis la racine du dépôt complet, sur `feature/arch-g4-full-development`, lancer une seule commande dans Terminal.

```sh
tools/passage-mac/passage-mac.sh
```

Utiliser le Mac Apple Silicon sur secteur, session graphique ouverte, avec les outils de compilation Xcode, CMake, Ninja, Git et Python 3. JUCE 9.0.6 est lu dans `~/DEV/SUBDESTRUCKT/local-build/JUCE-9.0.6` ou à l’emplacement indiqué par `SUBDESTRUCKT_JUCE_DIR`. Garder le Mac disponible pendant le passage. Éviter toute autre activité pendant la ligne « Mesure isolée ».

La commande prend le dernier commit local, ignore les modifications non enregistrées et compile des exports propres du produit et de ses références. Elle ne publie et n’installe rien. Elle ouvre les fenêtres des essais JUCE. Les journaux complets et les séries restent dans `~/DEV/SUBDESTRUCKT-PASSAGES-MAC/`. Le [registre et les relevés](../../docs/TENSOR/PASSAGES-MAC/REGISTRE.md) conservent aussi les échecs et interruptions.

Le [lot T5b](../../docs/TENSOR/T5B-PLAN.md) ajoute la référence `c76bf80` aux trois témoins T2, T3 et T5. Le lanceur contrôle les arbres `source/` et `plugin/` de cette version, les six préfixes des registres à 735 et 781 paramètres et deux générations identiques. Il construit séparément les pilotes et le VST3 du témoin. Les 16 états v9, comparés à ceux du candidat de l’envoi 1, servent désormais au contrôle de migration et de réécriture. Les empreintes SHA-256 couvrent les exécutables des quatre références et du candidat.

Avant la barrière, le banc d’hôte charge le VST3 Release du candidat dans le répertoire temporaire. Le passage exige cinq succès distincts (G-20a, G-20, G-22, G-21, G-19h), une synthèse complète et un code de sortie nul. Ces cinq résultats s’ajoutent aux 675 critères de la barrière et aux annexes FM-INTERACTIONS et INV-01. L’archive contient `out/host.log`, `out/host_exit.txt` et les captures de T5 dans `out/t5/preuves/`. Les 17 résultats de T5b sont obligatoires. Les journaux, les empreintes des rendus, les mesures du transitoire et les vues du nouvel interrupteur se trouvent sous `out/t5b/`. T5B-CPU-01 contrôle les séries T2/T3 et le coût T5. Il conserve le statut non concluant seulement si le motif correspond exactement à la décision du juge, sans autre défaut.

Le code 0 indique un passage conforme aux [règles de l’étape C](../../docs/TENSOR/CONSIGNE-CODEX-T5.md), même si la barrière brute retrouve les défauts de référence. Le code 2 accompagné de « NON CONCLUANT » autorise une nouvelle mesure après vérification de la charge, dans la limite de trois passages par commit. Tout autre échec exige un arrêt et un diagnostic. Ne jamais effacer d’entrée ou d’archive.

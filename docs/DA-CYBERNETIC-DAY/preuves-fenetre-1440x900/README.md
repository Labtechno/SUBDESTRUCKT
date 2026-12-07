# Fenêtre par défaut : bandeau compact — 7 décembre 2026

Sources : `0fb430d2689193af894a308f55ca31a3573ced87`. Fenêtre inchangée : **1440 × 900, zoom 100 %**.

Le propriétaire signale : « En 1 440 × 900 on est obligé de scroll sur beaucoup de fenetre , je pense que la taille du bandeau est vraiment trop large ».

Le bandeau global passe de 112 à **76 px**, avec la crête PEAK conservée à 44 px, PANIC visible et les commandes globales présentes. La rangée des onglets SOUND DESIGN/ENGINEERING passe de 40 à **36 px**. Le gain cumulé est **40 px de hauteur**, sans diminuer le zoom ni agrandir la fenêtre d'ouverture. Le logo et les marges du bandeau sont réduits ; le rendu clair, les accents et l'organisation des pages sont conservés.

Les hauteurs minimales des pages sont adaptées avec leurs dispositions réelles : marges FM/PROCESS resserrées, rangées d'enveloppe légèrement compactées, espaces SETUP/TOOLS réduits. Les grandes fenêtres conservent davantage d'espace. Aucune commande ni fonction sonore n'est retirée. Le zoom manuel des enveloppes et le dézoom automatique du seul réseau MATRIX restent actifs.

## Vérification

Compilation Release Linux réussie, **159 contrôles du banc workflow PASS, 0 échec**. Le banc couvre 1536 × 1024, 1440 × 1000, **1440 × 900**, 960 × 760 et le zoom 150 % avec Inspector. Il vérifie la fenêtre par défaut, l'absence de chevauchement des commandes visibles du bandeau, la hauteur du PEAK, la visibilité de PANIC, les limites des contrôles et les gestes/Undo précédents.

Les **onze pages SOUND DESIGN/ENGINEERING ne déclenchent plus de défilement externe** à 1440 × 900, 100 %, dans leur configuration de départ. Le réglage PROCESS de la maquette tient également. Les listes locales (routes MATRIX, banques, MIDI) peuvent toujours défiler ; une configuration PROCESS cumulant des modules très chargés, un zoom supérieur à 100 % ou l'ouverture d'Inspector peut nécessiter du défilement. Ce résultat ne signifie donc pas « aucun défilement pour tout preset ».

Les captures PNG proviennent du véritable éditeur JUCE sous Linux/Xvfb, sans retouche. Chaque fichier mesure 1440 × 900, se termine au marqueur IEND et possède son SHA-256 dans `manifest.json`. La capture PROCESS reprend les algorithmes de référence ; MATRIX contient huit routes avec le panneau avancé ouvert ; les réseaux Engineering ont une connexion sélectionnée. PERFORMANCE montre aussi le bandeau commun.

Environnement : GCC 14.2.0, JUCE 9.0.6, rendu logiciel, Xvfb 1920 × 1200/24 bits. La version b0/commit unknown affichée par le banc est une configuration de test ; le commit source est donné en tête. Aucun essai de cette révision sur le Mac du propriétaire n'est présumé. Les réserves de performance et de qualification précédentes restent distinctes et ouvertes.

Le script d'essai privé est épinglé à cette révision. La commande de mise à jour et de compilation locale reste identique ; il conserve pluginval et la sauvegarde avant l'ouverture de l'installateur.

## Captures

- [PERFORMANCE](00-performance.png)
- [WAVETABLE](01-wavetable.png)
- [FM](02-fm.png)
- [CROSS](03-cross.png)
- [PROCESS](04-process.png)
- [MODULATION](05-modulation.png)
- [MATRIX](06-matrix.png)
- [FM NETWORK](07-fm-network.png)
- [CROSS NETWORK](08-cross-network.png)
- [BANK LAB](09-bank-lab.png)
- [SETUP](10-setup.png)
- [TOOLS](11-tools.png)

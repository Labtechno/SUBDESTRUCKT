# R2-H — Recette physique, ergonomique et artistique (partie H-P, à faire par le propriétaire)

Sur le Mac Studio M4 Max, avec Reason 14. Ces vérifications demandent une vraie machine, un vrai hôte, des oreilles et
des yeux : la machine de test ne peut pas les faire. Tout le reste est déjà vérifié automatiquement sur le code recetté
`04b5123` (voir `R2-H-ACCEPTANCE-STATUS.csv` : 139 critères acquis sur 171).

Chaque ligne se note **OK**, **KO** ou **pas fait**, avec un mot si besoin. Une capture d'écran vaut mieux qu'une longue
phrase. Rien n'est déclaré validé sans votre retour. Durée : environ une heure de mesure sans toucher la machine, puis
environ une heure de vérifications. Les deux parties peuvent se faire deux soirs différents.

## 0. Préparer (5 minutes)

Mac sur secteur, Reason et les autres applications fermés. Dans le Terminal :

```sh
cd ~/DEV/SUBDESTRUCKT
git fetch origin
git checkout feature/arch-g4-full-development
git pull
git diff --quiet 04b5123 -- source plugin ui tests && echo "CODE OK"
```

La dernière commande doit afficher `CODE OK` : c'est bien le code recetté.

## 1. Mesure de vitesse sur votre Mac (environ une heure, sans toucher la machine)

```sh
tools/m3/run_m3_gc01.sh
```

Le kit compile, puis compare la version actuelle à la référence 0.4.1, cinq fois en alternance, comme la machine de
test. Écran allumé, ne pas utiliser le Mac pendant la mesure. À la fin, un fichier `subdestruckt-m3-….tar.gz` apparaît à
côté du dossier SUBDESTRUCKT : **envoyez-le dans la conversation**. Sur un M4 Max, la mesure est publiée comme
complémentaire (seul un M3 de base certifie).

| # | Vérification | Attendu | Résultat |
|---|---|---|---|
| M-01 | Le kit va jusqu'au bout | Une archive `.tar.gz` | |

## 2. Compiler et installer la version recettée (environ 20 minutes)

Même procédure que pour la 0.4.1 (`docs/V1-LOCAL-BUILD.md`), avec la même option de licence JUCE que la dernière fois
(c'est vous qui la déclarez, le script ne choisit rien à votre place) :

```sh
tools/local-build/build_local_macos.sh --juce-licence=<votre choix>
```

Le script refait tous les tests, contrôle le plugin, puis prépare l'installateur dans `local-build/`. Rien n'est publié.
Ouvrir `SUBDESTRUCKT_Installer.pkg` (si macOS bloque : Réglages Système, Confidentialité et sécurité, « Ouvrir quand
même ») et installer.

| # | Vérification | Attendu | Résultat |
|---|---|---|---|
| I-01 | Compilation et installation | Le script finit sans erreur ; le plugin s'installe | |

## 3. Dans Reason 14 (environ 45 minutes)

| # | Critère | Action | Attendu | Résultat |
|---|---|---|---|---|
| R-01 | SV-01 | Ouvrir un morceau existant fait avec une version précédente | Même son, mêmes réglages, aucun message d'erreur | |
| R-02 | MI-01 | Deux pistes SUBDESTRUCKT, réglages différents, éditeurs ouverts ; sauver, fermer Reason, rouvrir | Les deux restent indépendantes et reviennent à l'identique | |
| R-03 | NC-03 | Jouer une note tenue, cliquer PANIC | Silence immédiat ; état PANIC affiché ; les notes suivantes jouent | |
| R-04 | NC-05 | Armer un gel (Freeze) en D2, S2 et F4 ; sauver, fermer, rouvrir | FREEZE, ARM, AUTHORIZE et CAPTURE se distinguent ; au rechargement, l'exécution attend AUTHORIZE ; après AUTHORIZE, le gel rejoue | |
| R-05 | NC-07 | Exporter le morceau (bounce) | Pendant l'export : RENDER, jamais AUTHORIZED ; retour normal après | |
| R-06 | WS-P02, WS-P03 | Réduire la fenêtre du plugin à 960 × 640 (coin en bas à droite) : PERFORMANCE Inspector fermé, puis ouvert | Fermé : aucun défilement ; ouvert : rangs 1 à 9 visibles sans défilement | |
| R-07 | WS-P11 | Double-cliquer un nom de macro en PERFORMANCE, taper un nom ; sauver, rouvrir | Le nom se modifie et revient au rechargement (**seul critère obligatoire sans preuve automatique**) | |
| R-08 | ZM-01, Retina | Zoom 75, 100 et 150 % dans les trois espaces | Textes nets, rien de coupé ni de superposé ; PANIC et crête toujours visibles | |
| R-09 | AX-01 | VoiceOver (Cmd + F5), Tab dans PERFORMANCE ; flèches sur un NEXUS ; Maj + F10 | Nom et valeur avec l'unité annoncés ; la valeur annoncée change ; le menu s'ouvre et se lit | |
| R-10 | NN-25 | Jouer avec modulation, ouvrir FM NETWORK, CROSS NETWORK, puis MODULATION ; aller dans ENGINEERING › DIAGNOSTICS | Capture de la ligne « Network view » (temps de dessin du réseau, cible 2 ms) | |
| R-11 | TEL-08 | SOUND DESIGN › PROCESS en jouant | Le flux s'anime sans à-coup ; en mode OFF (DIAGNOSTICS) il s'arrête | |
| R-12 | GC-01 (CPU) | Un morceau qui joue : relever le DSP de Reason 30 s éditeur fermé, puis ouvert sur PERFORMANCE, puis refermé | Ouvert proche de fermé ; retour à la valeur de départ | |
| R-13 | Réserves | Tourner des NEXUS, changer d'espace et d'onglet ; ouvrir MODULATION et DIAGNOSTICS ; redimensionner vers 1080 × 700 | Aucune saccade gênante ; noter si MODULATION, DIAGNOSTICS ou le redimensionnement vous paraissent lents (réserves ENG-2, DB2-14, GS-06) | |
| R-14 | EC-44 (facultatif) | Moniteur d'activité : mémoire de Reason éditeur fermé, puis ouvert | Relever les deux valeurs | |

## 4. Regard artistique et ergonomique (environ 15 minutes)

| # | Critère | Question | Résultat |
|---|---|---|---|
| A-01 | VAL-01 | L'ensemble (PERFORMANCE, SOUND DESIGN, ENGINEERING) évoque-t-il SYMBIOTIC INDUSTRIAL, de façon cohérente ? | |
| A-02 | NAM-14, NAM-07 | La sérigraphie anglaise compacte se lit-elle bien ? Les noms critiques (WT Z, CROSS LVL, WT→FM, FM→WT, BALANCE, OUT GAIN, PEAK) sont-ils clairs et sans doublon ? | |
| A-03 | DS-03 | Les boutons d'action, les bascules et les sélections se distinguent-ils au premier coup d'œil ? | |
| A-04 | DS-05 | Aucun effet rétro, écran cathodique, balayage, néon excessif, ni animation sans son ? | |
| A-05 | INV-12 | Le rouge est-il réservé aux alertes et à PANIC ? Chaque état a-t-il une forme et un texte ? | |
| A-06 | NX-01, NX-08 | Sur les NEXUS, l'index de la valeur de base reste-t-il visible (modulé, inactif, à 75 %) ? L'anneau de focus se voit-il au clavier ? | |
| A-07 | NC-01 | Les six types de cellules (action instantanée, bascule, armement, sélection exclusive, sûreté, indisponible) se distinguent-ils ? | |
| A-08 | PL-05 | La crête (PEAK) se distingue-t-elle d'OUT GAIN, juste à côté ? | |
| A-09 | CORE-03 | Les libellés d'axe du Core sont-ils visibles et jamais recouverts ? | |
| A-10 | WS-E09 | ENGINEERING ressemble-t-il à un espace de programmation, pas à une console de développeur ? | |
| A-11 | WS-E04 (non traité) | La navigation des presets vous gêne-t-elle ? (objectif laissé de côté en R2-E) | |

## 5. Retour

Envoyez dans la conversation : l'archive du kit (§1), ce tableau rempli (ou seulement les KO, avec une capture) et la
capture de DIAGNOSTICS (R-10). Les KO deviennent des écarts du registre ; je publie les résultats dans le rapport de
recette, puis je vous propose la clôture de R2-H.

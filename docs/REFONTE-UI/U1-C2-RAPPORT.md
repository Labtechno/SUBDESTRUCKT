# RAPPORT POUR CLAUDE

C2 est conforme sur le Mac. Les trois modules actifs et la sortie tiennent ensemble à 1 440 × 900.

## C2 · 19 décembre 2026 · essai privé

Commande à coller dans le Terminal pour essayer C2, qui contient aussi C1

cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=eb719aa54637921850304cbf306a2fa2aa273274

Branche feature/arch-g4-full-development, après 0e83f636. Le lanceur officiel travaille sur un commit local identifié. Le code est donc figé avant la mesure et le bilan est enregistré séparément après vérification. Ni publication, ni installation, ni modification de main.

## Passage officiel eb719aa5-1

- CONFORME en 1 175 s, dès le premier passage officiel. 705 résultats comparés un à un à e7daa27d-1, tous les verdicts sont identiques. 686 PASS, les 19 FAIL historiques, aucun nouveau, aucun absent. Les 23 U1 passent. TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17 et verrou 3/3.
- Les 8 FAIL du cœur restent ELP-01, D2-04, D2-04c, TA-15, R2-02, ZC-05, ZC-13, ZC-15. Les 11 de l’interface restent AUT-02, HUD-CTX, B204-APPLY, M1-APPLY, MICRO-COLON, ENG-TEXT, BAR-R1, RP-TXT-01, RP-GEST-01, BL-COST-01 et S-COST-01. Le parcours de préparation, après adaptations, donnait déjà les 363 mêmes verdicts d’interface que C1.
- CPU T2 et T3, aucune mesure invalide ou non concluante, aucune reprise. Deux ralentissements témoins bien refusés. U1-SON-01, 24/24 pour la stéréo et la latence. U1-RT-01, 22 056 blocs sans allocation ni libération. Aucune différence avec 1676f801 dans source/, plugin/ et tests/known_failures.txt. Aucune ligne retirée de tests/expected_results.txt.
- Quatre relevés dans docs/TENSOR/PASSAGES-MAC/eb719aa5-1. Dans la copie de resultats.txt, deux chemins personnels ou temporaires masqués et sept blancs de fin de ligne retirés. Archive privée intacte, SHA-256 vérifié dans REGISTRE.md, d12cdbb8ba83c08c88ba6d97193ca20840c632fa9e512cab46f6613724318390.

## PROCESS V5

- WT CHAIN, FM CHAIN et GLOBAL CHAIN ont les trois modules en colonne. L’ordre PRE ou POST suit le signal. Le filtre et les deux DESTRUCT ont chacun leur cadre et tous leurs réglages. Un module sur OFF occupe une seule ligne de 62 px. À largeur réduite, les commandes passent à la ligne dans leur propre cadre.
- Le menu TYPE montre les noms entiers sans code. MODEL et FB MODE sont aussi des listes. FULL CHAIN garde ses dimensions et ses actions, seuls les noms changent. Les compteurs de position dans les listes indiquent le rang du choix.
- À droite de chaque module actif, l’écran de 156 × 104 px est centré verticalement. Le signal d’entrée est en gris, trait de 1,4 px, et la sortie en couleur, trait de 2,8 px. Les données viennent des quatre points de mesure P3 existants. Un changement d’au moins un pixel déclenche le rafraîchissement du tracé. Les valeurs et courbes dépendent du son joué.
- OUTPUT & ACTIONS termine GLOBAL CHAIN. Les explications d’EXCITE et CAPTURE restent dans les bulles. Retrait de SELECTED MODULE, MORE, de l’écran GLOBAL de sortie, de ses vues et des deux bandeaux. Les 54 réglages auparavant dans MORE sont dans les cadres. La vue 3D de WAVETABLE reste disponible.
- Détail visuel à relire dans Reason. Les noms des petits cadrans restent au-dessus, conformément à la consigne U1 A4–A7 sur les anneaux. Le dessin V5 les place en dessous. Les boutons conservent le diamètre utile de 32 px et la prise de A5.

## Vérifications et corrections déclarées

Le journal de préparation est dans docs/REMISE-EN-ORDRE-CI.md. Les retraits liés à V5 figurent dans docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv. Les premiers échecs de préparation sont conservés dans le présent bilan.

- Recalage du filtre. La première capture montrait ARM sur la ligne suivante, du pixel 379 à 463 pour un bas du cadre à 385, soit 78 px de trop. Répartition de la largeur manquante sur les colonnes des cadrans. Il reste 22 px en bas et 6 px avant l’écran, diamètre et gestes conservés.
- U1Tests.h vérifie les 69 états dans 24 configurations, 425 commandes dont 423 dans les modules, 100 sélecteurs et 296 positions au clavier avec annulation. Pour les neuf TYPE, trois MODEL et six FB MODE, les 93 choix sont aussi éprouvés par la liste avec le texte exact et l’annulation. Contrôle supplémentaire des trois chaînes, ouvertes au maximum et entièrement repliées, dans les 24 configurations. Les 43 réglages de GLOBAL avec Modal, Glitch Buffer et Transient Destroyer tiennent à 1 440 × 900 à 100 % sans Inspector ni défilement. Les 17 du filtre sont dans le même cadre.
- Navigation PROCESS, 48 clics, 96 flèches et 24 retours par FULL CHAIN sans écriture. Ordres PRE et POST des trois chaînes, 12 288 points P3 alignés. MO-RING-GAP-01 couvre 316 cadrans, 948 points à midi, aucun masqué et 948 prises annulées. Les 527 courses de C1 repassent.
- R2MTests.cpp et GestureTests.cpp suivent la suppression des vues de sortie. RM-TAB-01 exige leur absence et les dix autres rangées. SD-RESIZE suit POS et CUTOFF aux deux redimensionnements et garde l’annulation. RM-COST-01, zéro repeint au repos sur les quatre onglets PROCESS. COV-R1 trouvait 4 172 présences d’onglets pour 4 280 publiées. La rangée retirée comptait pour 9 contextes × 12 configurations. Le tableau des dénominateurs impose 4 172, les huit autres familles et les 1 188 visites restent identiques. CoverageTests.cpp intact.
- Ui04Tests.cpp et B205Tests.cpp. UI04-COV et AX-01 trouvaient 1 655 états au lieu de 1 457. Les menus TYPE exposent désormais tous les réglages ensemble. Une visite initiale, 20 autres types, 32 sous-choix du filtre et deux fois 16 sous-choix des destructions donnent 85 états. GLOBAL ajoute LIMITER. Chaque banc impose six parcours de 85, trois de 86 et un de 1 pour FULL CHAIN. PROCESS passe de 571 à 769. Les 1 355 états du son et les 300 de TENSOR donnent 1 655 au total, avec 782 identifiants et 47 accès hôte.
- R2B2Tests.cpp et tools/gen_ui_labels.py vérifient le catalogue V5. LBL-TABLE rétablit aussi la signature A5 des 402 lignes. B204Tests.cpp vérifie les 27 correspondances exactes de U1-C2-INVENTAIRE.csv. Le premier P1-APPLY manquait trois PLAYBACK et B204-APPLY comptait 6 absences, 21 non appliquées et 41 hors table. Après prise en compte des renommages, P1-APPLY a 184 applications, 240 retraits, zéro absence sur 424. B204-APPLY retrouve 3 absences, 0 non appliquée et 17 hors table.
- RG-FLOW cherchait encore N2 aux trois tailles. R2GTests.cpp exige Feedback Waveshaper au rafraîchissement suivant. RK-FLT-01 cherchait encore les codes des trois filtres. R2KTests.cpp exige OFF, Multimode, Comb, Nonlinear et Modal dans PROCESS. Les noms de PERFORMANCE et les 30 contrôles de CUTOFF et RES sont inchangés.
- B206Tests.cpp et TEL-INV retirent le seul couple Process.inc et noteHz du spectre disparu. Les 108 lectures restantes correspondent à l’inventaire sans orpheline. R2PTests.cpp, tests/t5/Editor.cpp et tests/t5b/Editor.cpp vérifient les dix aides de PROCESS conservées et les empreintes antérieures reconstituées. Suppression des quatre fiches devenues sans objet et des renvois aux anciens emplacements en français et en anglais.

## Essai à votre main

Reason fermé, lancez la commande de cet essai. Après installation, ouvrez Reason et comparez la lecture des trois écrans, l’ordre PRE et POST, l’ouverture des menus et le repli sur OFF. La validation à l’œil et à l’oreille vous appartient.

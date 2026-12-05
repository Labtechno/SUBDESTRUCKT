# R-BANK-LAB — R2-R : BANK LAB (étape 6 du plan d'action, INC-21)

Vignettes de toutes les formes d'une banque avec opérations (déplacer, copier, coller, insérer, supprimer) et outils de
dessin sur grille.

| Document | Contenu |
|---|---|
| [CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md) | Relevé de l'existant, défauts D-1 à D-4, gestes, critères BL-*, sous-lots R-1 à R-4, décisions demandées |
| [maquettes/bank-lab-1-1440x900.png](maquettes/bank-lab-1-1440x900.png) | Maquette n° 1 : la page entière (banque usine Metal Spectra, formes réelles) |
| [maquettes/bank-lab-2-1440x900.png](maquettes/bank-lab-2-1440x900.png) | Maquette n° 2 : planche des gestes (avant → après) |

Maquettes dessinées hors du plugin (scripts Python du dossier `maquettes/`, mêmes jetons de couleur que le plugin).
La maquette n° 1 lit les formes réelles extraites par `maquettes/dump_banks.cpp` :
`python3 bank-lab-1.py metal.f32 bank-lab-1-1440x900.png`.

Statut : cahier des charges et maquettes validés par le propriétaire le 2026-12-05 à 7 h 55 ; code fait (R-1 à R-4) ; textes validés et mise en service décidée à 8 h 54 ; page en service dans le plugin depuis la CI macOS verte du commit 3887c783 (ARCH-G4 et R2-B2 : succès) ; essai délégué dans Reason fait le 2026-12-05 de 10 h 11 à 10 h 15 sur la build 0.5.0-b263391004 (commit 78729a3) : 13 contrôles PASS, 3 défauts (D-BL-1 texte de SNAP, D-BL-2 molette au-dessus des vignettes, D-BL-3 message d'APPLY resté après UNDO) corrigés ensuite, rapport [essai-reason/RAPPORT.md](essai-reason/RAPPORT.md) ; essai en main du propriétaire : « Validé » (réponse lue le 2026-12-05 à 11 h 56), niveau après APPLY gardé (« On garde (Recommandé) »).

Textes : [R-NOUVEAUX-TEXTES.csv](R-NOUVEAUX-TEXTES.csv) (page), [R-LIGNES-PROPOSEES.csv](R-LIGNES-PROPOSEES.csv) (gestes, ajoutés à `P-BULLES-AIDE/R2P-LIGNES.csv`), bulles dans `P-BULLES-AIDE/R2P-TEXTES.csv` ; couverture : [R-COVERAGE-DENOMINATORS.csv](R-COVERAGE-DENOMINATORS.csv). Captures : `captures/`.

Après la clôture (2026-12-05, après-midi) : la CI macOS (ARCH-G4) mesurait des arrêts de 56 à 127 ms pendant APPLY
(BL-FLUID-01, trois mesures au-dessus du seuil de 50 ms, aux runs 47515800875 et 47519882495 ; déjà 97,9 ms au run
47512424942). Cause probable : la mémoire d'une banque 64 × 16 laissée (96 Mio) était rendue sur le fil de l'interface.
Elle l'est désormais sur le fil de fabrication de la page (`releaseAbandoned`, même règle, même registre) ; le banc
rapporte les durées de chaque étape de la livraison (`lastFinishTimes`). Seuil et méthode inchangés.

Ménage du code (choix du propriétaire, réponse lue le 2026-12-05 vers 18 h 00) : l'ancienne page (éditeur de forme,
recettes, bibliothèque, liste BANKS) et l'interrupteur `UiContext::bankLab` sont retirés du code ; rien ne change à
l'écran (0 image différente sur 114) : [../S-ENGINEERING/MENAGE-DU-CODE.md](../S-ENGINEERING/MENAGE-DU-CODE.md).

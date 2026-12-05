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

Statut : cahier des charges et maquettes validés par le propriétaire le 2026-12-05 à 7 h 55 ; code fait (R-1 à R-4) ; textes validés et mise en service décidée à 8 h 54 ; page en service dans le plugin depuis la CI macOS verte du commit 3887c783 (ARCH-G4 et R2-B2 : succès) ; essai dans Reason à faire.

Textes : [R-NOUVEAUX-TEXTES.csv](R-NOUVEAUX-TEXTES.csv) (page), [R-LIGNES-PROPOSEES.csv](R-LIGNES-PROPOSEES.csv) (gestes, ajoutés à `P-BULLES-AIDE/R2P-LIGNES.csv`), bulles dans `P-BULLES-AIDE/R2P-TEXTES.csv` ; couverture : [R-COVERAGE-DENOMINATORS.csv](R-COVERAGE-DENOMINATORS.csv). Captures : `captures/`.

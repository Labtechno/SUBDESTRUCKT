# Kit de mesure sur Mac physique (B2-07)

Ce kit mesure les performances graphiques de SUBDESTRUCKT sur votre Mac, avec exactement la méthode de la CI
(GC-01) : la version actuelle est comparée à la référence 0.4.1 figée (`0517426`), en alternance. La CI tourne sur une
machine virtuelle qui ne certifie rien ; seule une mesure sur un **M3 de base** physique certifie (DB2-01). Sur un
autre Mac, la mesure est publiée comme complémentaire.

## Avant de lancer

- Outils : Xcode Command Line Tools (`xcode-select --install`), CMake, Git et Python 3. Ninja est conseillé
  (`brew install cmake ninja`).
- Le dépôt SUBDESTRUCKT à jour sur la branche `feature/arch-g4-full-development`.
- Mac sur secteur, autres applications fermées (Reason compris), écran allumé. Ne pas toucher la machine pendant la
  mesure : environ une heure (compilation comprise).

## Lancer

```sh
cd SUBDESTRUCKT
tools/m3/run_m3_gc01.sh
```

Options : `--juce <dossier>` pour réutiliser un JUCE 9.0.6 déjà cloné ; `--rapide` pour un essai à blanc de quelques
minutes (résultat non valable).

## Ce qui est produit

Un dossier `subdestruckt-m3-<commit>-<date>` à côté du dépôt, et son archive `.tar.gz`. **Remettez l'archive** (glissez
le fichier dans la conversation) : elle contient la description de la machine, le contrôle A/A, les mesures brutes des
deux versions et les verdicts :

- `gc01-verdicts.txt` et `gc01-campagne.txt` : seuils relatifs GS-01 à GS-07 (mêmes outils que la CI) ;
- `gc01-absolu.txt` : parties absolues (GS-01-ABS ≤ 33 ms sur ENG-0, ENG-3 et ENG-8 ; GS-02 ≤ 11,1 ms ; GS-06
  ≤ 16,7 ms).

Rien n'est modifié dans le dépôt.

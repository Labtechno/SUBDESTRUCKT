# CYBERNETIC DAY — DA-03 — Maquette PERFORMANCE (1440 × 900)

État : **validé par le propriétaire le 2026-12-06 (version 2, variante A)** : écrans **« A – verre fumé »** ; reste de la
maquette : **« Validé »**. Image de référence (2880 × 1800, définition Retina) : `DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png`.
Script : `da03-performance.py releve <sortie.png> --ecrans fume` (la variante B, `--ecrans clair`, n'a pas été retenue).

## Retouche du 2026-12-06 (version 1 : « À retoucher »)

Demande du propriétaire, mot pour mot : **« Écrans à retravailler »** et **« Eviter les contrastes fond noir / fond
céramique. Il faut éviter le noir et trouver une solution pus douce concernant les ecrans mais aussi le fond des petit
indicateur de valeur de potard . Et tous ce qui est trop noir et qui choque d'un point de vue contraste »**.

Corrections (la bibliothèque DA-02 et sa planche sont mises à jour en conséquence) :

| Élément | Version 1 | Version 2 |
|---|---|---|
| Afficheurs de valeur des potentiomètres, nom du préréglage | verre noir, chiffres clairs | verre clair encastré, chiffres graphite |
| Gorge des potentiomètres, fentes, voyants, marqueurs de titre | verre noir | verre fumé (ardoise) : cyan 4,8 : 1, orange 3,7 : 1, violet 3,2 : 1 |
| Onglet actif, mode du MONITOR | pièce de graphite | pièce de céramique claire en relief, soulignée de graphite |
| Capuchon « sans effet » | graphite | ardoise |
| Écrans | verre noir (13,8 : 1 contre la céramique) | A : verre fumé (6,6 : 1), tracés lumineux ; B : verre clair, tracés foncés |

Le cahier (§ 5) donne « Verre optique #081820 » pour les écrans : la version 2 s'en écarte à la demande du propriétaire ;
amendement de la palette : voir `DECISIONS.md`.

## Fidélité fonctionnelle

La maquette n'est pas dessinée à la main : elle est construite sur un relevé du plugin réel (PERFORMANCE R2-T,
1440 × 900). Chaque commande y a sa place, sa taille de cellule, son libellé, sa valeur, son unité et son état réels :
11 plaques, 56 boutons rotatifs, 16 sélecteurs à touche, 3 listes, onglets, barre globale. Les contenus des écrans
(PRISM, XY, Core, MONITOR, FM WAVE, crête, autonomie) sont les images du plugin, posées dans leur monture.

## Application du design system (DA-02)

- Panneaux : cadre de titane, plaque de céramique, marqueur de titre à la couleur de la section.
- Couleurs : Wavetable cyan, FM orange, Core et MIX violet ; GLOBAL, MACROS, MONITOR, OUTPUT et barre en neutre.
- Paramètre sans effet (RES des filtres ici) : capuchon ardoise et « OFF ». FM FDBK indisponible : forme désactivée.
- Onglet actif et mode du MONITOR : pièce de céramique claire en relief.

## Limites connues de cette maquette

1. Les écrans sont les images du plugin reteintées automatiquement : les teintes exactes des tracés (surtout en verre
   clair) seront réglées couleur par couleur en DA-05.
2. Le nom du produit est en traitement neutre : le logo fera l'objet d'une proposition séparée (cahier § 11).
3. Les états survolé, pressé, modulé et le focus ne sont pas visibles sur une image fixe : voir la planche DA-02.
4. Les détails structurels (joints, nervures, microgravures) sont volontairement discrets ; ils pourront être
   enrichis si vous le souhaitez, sans prendre de place aux commandes.

## Critères de validation

Disposition identique à l'existant (comparaison) ; lisibilité des libellés et des valeurs ; identification des
moteurs ; caractère lumineux et cohérent. Après validation : DA-04 (prototype isolé et mesures de performance).

# Garde DC de TENSOR · Preuve du 16 décembre 2026

Le premier écart de la coupure de la source B à 44,1 kHz apparaît à **4**, dans la sortie double de la garde. Son historique `y1` diverge à 5. La coupure a lieu à 1 024. La seule différence en float32 intervient à 8 488. Les 974 848 entrées sont identiques et le calcul figé reproduit l’intégralité des sorties du produit.

## Vérification des quatre conditions de 15 h 01

| Condition | Constat sur copie avant alignement |
|---|---|
| a · Référence | `git diff --exit-code c76bf80 -- source/dsp/` et comparaison de `c76bf80` à l’arbre `fb804c22` sans différence. SHA-256 de `Envelope.h` dans les deux copies `6f29b2d4dba2d27b45e4fe448f3810a906467a9702af4116f25ddf9c3f1bfc42`. |
| b · Entrées de la garde | [68 lignes de résultats](bilan.tsv), 34 scènes × 14 336 trames × 2 canaux. 974 848 égalités bit à bit à partir de zéro, sans décalage. |
| c · A, B et produit | La classe A de `c76bf80` compilée seule et la forme B `std::fma(r, y1, x - x1)` égalent exactement les états et les sorties double et float32 du moteur à 974 848 positions. [Instructions](otool.txt). |
| d · C et ancien témoin | La forme séparée C `(x - x1) + (r * y1)` reproduit exactement les 974 848 positions du témoin avant correction. En appliquant B aux entrées du témoin, 974 848 égalités avec le produit, dont `0x363782e5` à 8 488 sur G et D. [Relevé de la scène en échec](coupure-44100-Source-B.tsv.gz). |

Le coefficient de chaque passe part de `DcGuard::setup` ou de son expression exacte à 5 Hz. Les gardes A, B et C ont chacune leur propre historique, alimenté par l’entrée du produit. Une quatrième garde B reçoit uniquement l’entrée du témoin. Le diagnostic utilise la garde originale du témoin, sans alignement et sans changer ses arguments.

## Lecture et traçabilité

- Le [programme des sondes](sondes.py) construit deux unités d’observation dans un répertoire extérieur. Les lignes du moteur et du banc sont conservées dans l’ordre d’origine. Des lectures sont ajoutées autour des appels. Aucun fichier de la copie source n’est écrit. Les empreintes d’entrée sont vérifiées avant génération. Les objets des gardes sont lus par copie binaire, avec vérification de leur structure, du coefficient, des états avant et après chaque appel, de la continuité et de la conversion en float32.
- Le diagnostic relie le même observateur du banc d’abord à la bibliothèque intacte de 14 h 53 puis au moteur observé. Les tampons avant garde accessibles par l’interface et les sorties gauche et droite des quatre instances coïncident octet pour octet. SHA-256 commun `49ad90a8af64b43388239a296f63ec3eddc05c79f30ecedde3169f75234e50a9`. Les deux passages reproduisent aussi tous les échantillons et tous les verdicts de l’archive de 14 h 53, y compris les deux différences attendues.
- Le banc duplique un calcul mono. La sonde observe les deux gardes réelles du produit. Elle vérifie séparément les deux canaux bruts à gain unitaire, recalcule l’entrée du témoin pour chacun et contrôle les deux historiques indépendants de C. Aucune sortie du produit n’alimente le calcul du témoin.
- Le TSV compressé donne un mot hexadécimal IEEE 754 par valeur. `n` est l’indice à partir de zéro, `x` l’entrée courante, `x1` et `y1` les états **avant** calcul. Les états après calcul valent `x` et `double`, exigence vérifiée à chaque ligne. `float32` est la sortie convertie. Les quatre indicateurs terminaux valent 1 en cas d’égalité intégrale. Dans le [bilan](bilan.tsv), −1 signifie aucune divergence. Le [manifeste](SHA256SUMS) couvre les 34 relevés compressés conservés sur le Mac.
- [Options exactes](compilation.txt), [instructions arm64](otool.txt), [résumé avant et après](diagnostic.txt) et [68 mesures après alignement](apres.tsv). Les lignes de compilation initiales utilisent les variables de chemin COPIE et BUILD. Les lignes suivantes sont les commandes de compilation du diagnostic. La classe A reprend les options du moteur, y compris l’absence d’option globale de contraction. La garde C conserve les options du banc. Les désignations `ref`, `original`, `native`, `observe`, `witness`, `analyse` et `apres` renvoient respectivement au moteur de référence, au moteur du candidat intact, à A, au moteur observé, à l’ancien témoin observé, aux calculs de contrôle et au témoin après alignement.

## Reproduction sur le Mac

Lancer depuis une zone de diagnostic isolée. L’arbre non publié `fb804c2253643d72699d34438eacee9790822d10` est conservé dans le dépôt de travail et par le fichier de reprise de 14 h 53. Le [rapport](../T5B-RAPPORT.md) en donne les empreintes. Cet arbre précède l’alignement du témoin. Utiliser les artefacts correspondants conservés sur le Mac.

1. Déposer les six fichiers du programme dans `programme/`, l’arbre avant alignement sous `copie/` et le fichier de `c76bf80` sous `verrou/source/dsp/Envelope.h`.
2. Préparer `build/` avec `generated/`, `libsubdestruckt_core.a`, `original.o` (objet moteur du candidat), `ref.o` (objet moteur de `c76bf80`), `echantillons.tsv` et `transitoires.tsv` de 14 h 53. Vérifier les SHA-256 du rapport. Le [lanceur](diagnostic.sh) et le [programme de contrôle](bilan.py) exigent des dossiers de résultats neufs.
3. Exécuter `bash programme/diagnostic.sh`. Les deux exécutions du banc d’origine doivent produire le code 1 et les fichiers d’origine à l’identique. Le diagnostic séparé exige le code 0 après les comparaisons A, B, C et la vérification des deux canaux à 8 488. Il écrit dans `build/resultats/`. L’alignement et son contrôle sont postérieurs à ce diagnostic.

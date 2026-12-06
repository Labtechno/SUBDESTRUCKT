# Optimisation expérimentale sans cache : cadre annulaire

État testé : `8a6dccb`. Le remplissage du cadre de plaque, dont le centre est intégralement recouvert par une plaque opaque, est remplacé par un chemin annulaire à règle paire-impaire ; une marge de 2 px logiques évite de changer le lissage à la jonction. La variante s'active seulement lorsque les tuiles d'ombre produit ont été préparées. Pas de cache ni de ressource persistante ; aucune modification produit effectuée par cette expérience.

## Banc rapide Linux séquentiel (direct, anneau, direct, anneau)

| Mesure | direct 1 | anneau 1 | direct 2 | anneau 2 |
|---|---:|---:|---:|---:|
| GP-01 75 % médiane ms | 95,10 | 91,68 | 89,71 | 89,98 |
| GP-01 100 % médiane ms | 92,28 | 83,32 | 90,47 | 86,19 |
| GP-01 150 % médiane ms | 86,50 | 80,77 | 88,90 | 81,10 |
| GP-02 dynamique p95 ms | 44,51 | 39,50 | 40,08 | 37,55 |
| GP-06 1440 × 900 p95 ms | 97,32 | 98,32 | 97,72 | 94,45 |
| GP-06 2560 × 1440 p95 ms | 288,99 | 305,05 | 311,38 | 286,81 |
| GP-07 geste NEXUS p95 ms | 1,60 | 1,32 | 1,13 | 1,10 |

Huit rendus GP-01, 48 rafraîchissements GP-02, quatre changements GP-06 : mode rapide, forte variabilité et absence de référence historique. Pas un verdict GC-01 ni une garantie Mac. Le gain est indicatif, incertain à 75 % et au redimensionnement maximum. Les échantillons, conditions et résultats sont dans `bench/`.

## Vérification graphique et fonctionnelle Linux

- 12 captures à densité 1× (960×640, 1440×900, 2560×1600 ; zooms 75, 100, 125, 150 %) identiques pixel pour pixel.
- 4 captures Retina 1440×900 aux mêmes zooms identiques pixel pour pixel.
- SBD_R2U_DUMP : relevé JSON de 120 éléments identique en octets ; `dev-2x` identique en zones statiques vérifiées, 0,04 % de pixels différents sur la courbe CORE dynamique.
- R2-T : 10 critères PASS.
- Banc DA‑04 autonome compilé avec peintres original et anneau : les trois captures `prototype-2x`, `minimum-75`, `etats-2x` identiques en octets.
- Aucun essai macOS, aspect Retina macOS, ni mesure GP-05 réelle ; l'identité Linux ne garantit pas l'identité CoreGraphics. Ne pas assouplir les seuils.

## Fichiers

- Patch à contrôler, non appliqué : `anneau.patch`.
- Source expérimentale : `CeramicPainters.cpp`.
- Binaires expérimentaux : `gc01-{direct,ring}` et `wrapper-ring`.
- Captures : `{direct,ring}-{zooms,retina}/`, `{direct,ring}/dev-2x.png`.
- Preuves DA04 : `da04-{orig,out}/`; logs tests : `r2t.txt`.

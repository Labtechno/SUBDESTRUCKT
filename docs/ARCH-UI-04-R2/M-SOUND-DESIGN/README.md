# R2-M — Nouveau SOUND DESIGN (étape 3 du plan d'action de la recette du 2026-12-01)

Préparé le 2026-12-02 à partir de 22 h 50, sur l'ordre du propriétaire (« reprend le travail », puis « INC-22 puis SOUND
DESIGN (Recommandé) »). Statut : **maquettes n° 1 validées par le propriétaire le 2026-12-02 vers 23 h 12 (« OK, on code ça », case cochée) ; CROSS sur sa propre page (« Oui, page à part (Recommandé) ») ; code à venir.**
`source/` et `plugin/` inchangés.

Périmètre (décisions du propriétaire, bilan R2-H) : INC-14 (pas d'onglets tant que la place suffit ; onglets seulement
si les commandes remplissent tout), INC-15 (SIGNAL FLOW cliquable : FLT, DST1, DST2 ouvrent le menu du type), INC-16 b
(éditeur d'enveloppe en vrai temps avec zoom, points déplaçables, courbe à la souris), INC-17 (aperçu de l'onde des LFO
sur la phase réelle publiée, éditeur Custom toujours visible). Contrainte décidée le 2026-12-02 (« Dans chaque étape ») :
la nouvelle page ne doit pas aggraver les lenteurs mesurées (ENG-2, GS-05, GS-06).

Méthode : maquettes dessinées hors du plugin à l'échelle 1440 × 900 (scripts Python, dossier `maquettes/`), validées
par le propriétaire avant tout code ; critères RM-* enregistrés avant mesure.

## Maquettes et réponses

| Date | Maquette | Réponse du propriétaire |
|---|---|---|
| 2026-12-02, 23 h | [MODULATION n° 1](maquettes/sd-modulation-1-1440x900.png) : sous-onglets AMP / WT / FM / AUX1 / AUX2 et LFO1 à LFO4 supprimés ; les cinq enveloppes en rangées (éditeur en vrai temps 250 × 84 + 7 boutons + 4 sélecteurs) ; les quatre LFO en rangées (aperçu sur la phase réelle, Custom par glisser) ; RANDOM · CHAOS · FOLLOW sur une rangée ; place laissée à l'accès MATRIX (étape 4) | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [ENGINES n° 1](maquettes/sd-engines-1-1440x900.png) : WAVETABLE (29 commandes en sept sections) et FM / PM (quatre opérateurs côte à côte, 18 commandes chacun, matrice 4 × 4, réglages communs) sans sous-onglets ; place libre sous les opérateurs pour le réseau modifiable (étape 4) | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [CROSS n° 1](maquettes/sd-cross-1-1440x900.png) : le CROSS (52 commandes) passe sur sa propre page ; tableau « source → destination » (OP1 à OP4 et BUS vers WT, FREQ, X, Y, Z, LEVEL, CHAR) ; direct, WT → opérateurs, bus et CROSS AUDIO à gauche | « OK, on code ça » (2026-12-02, 23 h 12) |
| 2026-12-02, 23 h 15 | [PROCESS n° 1](maquettes/sd-process-1-1440x900.png) : SIGNAL FLOW cliquable (menu du type ouvert sur DST1 de la chaîne WT) ; chaque module montre les réglages de son type actif | « OK, on code ça » (2026-12-02, 23 h 12) |

Lecture de la règle INC-14 retenue pour ces maquettes, à juger par le propriétaire : ENGINES (WAVETABLE + FM + CROSS =
171 commandes) ne tient pas sur une page avec des boutons lisibles ; plutôt que des sous-onglets dans chaque cadre, le
CROSS devient une quatrième page de SOUND DESIGN (ENGINES, CROSS, PROCESS, MODULATION). Les valeurs affichées sur les
maquettes sont des exemples.

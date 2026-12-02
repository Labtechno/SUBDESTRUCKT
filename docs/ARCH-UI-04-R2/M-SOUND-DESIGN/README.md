# R2-M — Nouveau SOUND DESIGN (étape 3 du plan d'action de la recette du 2026-12-01)

Préparé le 2026-12-02 à partir de 22 h 50, sur l'ordre du propriétaire (« reprend le travail », puis « INC-22 puis SOUND
DESIGN (Recommandé) »). Statut : **maquettes de disposition en cours ; aucune validée ; aucun code écrit.**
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
| 2026-12-02, 23 h | [MODULATION n° 1](maquettes/sd-modulation-1-1440x900.png) : sous-onglets AMP / WT / FM / AUX1 / AUX2 et LFO1 à LFO4 supprimés ; les cinq enveloppes en rangées (éditeur en vrai temps 250 × 84 + 7 boutons + 4 sélecteurs) ; les quatre LFO en rangées (aperçu sur la phase réelle, Custom par glisser) ; RANDOM · CHAOS · FOLLOW sur une rangée ; place laissée à l'accès MATRIX (étape 4) | En attente |

Restent à dessiner : ENGINES (INC-14) et PROCESS (INC-15).

# SUBDESTRUCKT — références artistiques complémentaires

> **Statut : référence d'ambiance, non normative.** Les images de ce dossier montrent l'ambition visuelle visée pour la
> version définitive. Elles ne sont ni une spécification fonctionnelle ni une interface à reproduire au pixel. Leurs
> paramètres, valeurs, indicateurs et textes sont en partie fictifs et n'autorisent aucune fonctionnalité. En cas de
> conflit, elles cèdent devant tous les rangs de la hiérarchie des sources ([R2-A-MASTER-SPEC.md](../R2-A-MASTER-SPEC.md)
> §2), le Design System R1 gelé ([B1-R1-FINAL-ARTISTIC-REFINEMENT](../B1-R1-FINAL-ARTISTIC-REFINEMENT/README.md)), le DSP
> FINAL LOCK, les contrats fonctionnels, la télémétrie réelle ([R2-TELEMETRY-FEASIBILITY.md](../R2-TELEMETRY-FEASIBILITY.md))
> et les seuils de performance (GC-01).

## SUBDESTRUCKT-ARTISTIC-CONCEPT-01

![Concept 01](SUBDESTRUCKT-ARTISTIC-CONCEPT-01.png)

Maquette conceptuelle de PERFORMANCE (ChatGPT, 1672 × 941), transmise par le propriétaire le 2026-11-29 comme référence
de direction artistique complémentaire.

### À retenir (compatible avec DA-A02 et R1)

- Les trois registres de l'identité SYMBIOTIC INDUSTRIAL Hybrid (master §4) : titane usiné et carbone pour ce qui se
  manipule, verre et graduations pour ce qui informe, matière vivante au centre.
- Profondeur des plaques, relief mécanique, visserie, cadres usinés : une seule machine cohérente.
- Composition bilatérale : WT à gauche (turquoise), FM à droite (orange), CROSS au centre (violet), sous le Core. Elle
  suit le flux réel du signal.
- SYMBIOTIC CORE au centre et dominant ; CROSS qui en sort organiquement.
- Bandeau de macros nommées en bas, PANIC isolé en bas à droite, HUD en colonne à droite.

### Incompatible ou à corriger

| Élément de la maquette | Règle en jeu | Traitement |
|---|---|---|
| Violet partout (logo, onglets, macros, OUT GAIN, plasma du Core) ; enveloppes en turquoise | Palette fonctionnelle : violet = CROSS, turquoise = WT, orange = FM | Couleur de domaine réservée au domaine ; décor et commandes globales en titane et blanc de mesure |
| WT ENERGY, FM ENERGY, CORE ENERGY, CROSS FLOW, SPECTRAL DENSITY, CHAOS INDEX, centroïde du spectre | Données de classe D ou inventées (TEL-01, TEL-03, DS-05 : « faux instruments de mesure ») | Exclus. Seules les données publiées (classes A, B) ; B approximatif marqué ESTIMATE |
| Oscilloscope turquoise | La sortie finale est neutre (MEAS), pas un domaine | Couleur de mesure, source affichée |
| Couches A à D, LAYER MIX, CORE DRIVE, DRIVE maître, modes FM / PM, réseau à 2 opérateurs, NEURAL CELL DRIFT, FRACTURE… | Aucun paramètre correspondant (registre de 703 StableID figé) | Aucune fonctionnalité ajoutée ; le réseau FM montre les 4 opérateurs réels |
| Matière organique en bas à gauche et dans les marges | Matière vivante réservée au Core (master §4) ; « textures envahissantes » interdites | Organique au Core seulement ; ailleurs, matériaux mécaniques |
| Sculpture du Core qui occupe un quart de l'écran | Le Core est d'abord le pad X / Y de CROSS (contrat Core) | La sculpture encadre le pad, sans réduire sa zone utile ni masquer les repères Base et Effective |
| Textes de 7 à 9 px sur fonds texturés, lueurs fortes | OD-06 (9 px à 75 %), contrastes UI04-CON, `glow` ≤ 0,35 | Fonds calmes sous le texte ; lueur seulement pour un état ou une donnée |
| Densité pensée pour un grand écran | Taille minimale 960 × 640, dispositions par seuils (R2-C, WS-P*) | Composition déclinée en COMPACT, STANDARD et LARGE |

### Contraintes de réalisation (JUCE)

- **Décor statique mis en cache** : métal, visserie et carbone rendus une fois par taille et par zoom, puis réutilisés
  (aucun repeint à 30 Hz, GS-03). Pas de flou ni d'ombre portée recalculés à chaque image.
- **Mémoire** : une image plein écran 2 560 × 1 600 en Retina pèse environ 16 Mo par couche ; GS-05 (×1,25) interdit
  d'empiler des bitmaps. Préférer des matériaux procéduraux ou des textures en tuiles.
- **Animation** : seulement sur donnée réelle et seulement dans les zones qui changent (GS-02, TEL-04), arrêtée éditeur
  masqué ; le Core vivant relève d'ARCH-UI-05, avec repli 2D.
- **Rendu à froid** : chaque cadre ajouté pèse sur GS-01 ; les panneaux pleine page d'ENGINEERING sont déjà sous réserve
  (DB2-14).

### Usage dans les lots

| Lot | Ce que la référence apporte |
|---|---|
| R2-C PERFORMANCE | Composition bilatérale WT / Core / FM, CROSS sous le Core, macros en bandeau, HUD en colonne, PANIC isolé ; **maquette globale de PERFORMANCE à proposer avant l'exécution** (PT-06, [R2-EXECUTION-PLAN.md](../R2-EXECUTION-PLAN.md)) |
| R2-D SOUND DESIGN | Surface de wavetable en perspective (variante HUD Wavetable), schéma d'opérateurs réel, enveloppes en PLASMA |
| R2-E ENGINEERING | Même châssis et mêmes plaques, sans alourdir le rendu à froid (DB2-14) |
| R2-F Neural Network | Vocabulaire de liaisons organiques pour les routes, sans signal inventé |
| R2-G Reactive Signal Flow | Lueurs proportionnelles aux seules données publiées (modes OD-07) |
| ARCH-UI-05 Core volumétrique | Sculpture biomécanique, plasma central, câbles : la cible du Core vivant |
| ARCH-UI-06 Finitions | Usinage, visserie, éclairage, cohérence de la finition premium |

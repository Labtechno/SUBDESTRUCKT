# SUBDESTRUCKT — références artistiques complémentaires

> **Statut : référence d'ambiance, non normative.** Les images de ce dossier, y compris celles
> d'[ADDITIONAL-MOCKUPS/](ADDITIONAL-MOCKUPS/README.md), montrent l'ambition visuelle visée pour la version définitive.
> Elles ne sont ni une spécification fonctionnelle ni une interface à reproduire au pixel. Leurs paramètres, valeurs,
> indicateurs et textes sont en partie fictifs et n'autorisent aucune fonctionnalité. En cas de conflit, elles cèdent
> devant tous les rangs de la hiérarchie des sources ([R2-A-MASTER-SPEC.md](../R2-A-MASTER-SPEC.md) §2), le Design
> System R1 gelé ([B1-R1-FINAL-ARTISTIC-REFINEMENT](../B1-R1-FINAL-ARTISTIC-REFINEMENT/README.md)), le DSP FINAL LOCK,
> les contrats fonctionnels, la télémétrie réelle ([R2-TELEMETRY-FEASIBILITY.md](../R2-TELEMETRY-FEASIBILITY.md)) et
> les seuils de performance (GC-01).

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
| R2-C PERFORMANCE | Composition bilatérale WT / Core / FM, CROSS sous le Core, macros en bandeau, HUD en colonne ; PANIC dans la barre ; **maquette PT-06 validée** ([PT-06-PERFORMANCE/](PT-06-PERFORMANCE/README.md)) |
| R2-D SOUND DESIGN | Surface de wavetable en perspective (variante HUD Wavetable), schéma d'opérateurs réel, enveloppes en PLASMA |
| R2-E ENGINEERING | Même châssis et mêmes plaques, sans alourdir le rendu à froid (DB2-14) |
| R2-F Neural Network | Vocabulaire de liaisons organiques pour les routes, sans signal inventé |
| R2-G Reactive Signal Flow | Lueurs proportionnelles aux seules données publiées (modes OD-07) |
| ARCH-UI-05 Core volumétrique | **D'abord CONCEPT-02-GLOBAL** (référence prioritaire du propriétaire, 2026-12-01), puis CONCEPT-03 pour le Core expressif ; concept 01 : sculpture biomécanique, plasma central, câbles (section ci-dessous) |
| ARCH-UI-06 Finitions | **D'abord CONCEPT-02-GLOBAL**, puis les concepts 03 à 06 pour le niveau de richesse des autres vues ; concept 01 : usinage, visserie, éclairage, cohérence de la finition premium (section ci-dessous) |

## Références complémentaires du 2026-12-01 (ADDITIONAL-MOCKUPS)

Archive `SUBDESTRUCKT-maquettes-artistiques-2026-12-01.zip`, transmise par le propriétaire le 2026-12-01 et intégrée
telle quelle dans [ADDITIONAL-MOCKUPS/](ADDITIONAL-MOCKUPS/README.md) : six images (ChatGPT) et leur README, sans
retouche. Les sept fichiers sont identiques à l'archive, octet par octet, et les six empreintes SHA-256 correspondent à
celles du README du dossier.

**Directive du propriétaire (2026-12-01)** : « CONCEPT-02-GLOBAL constitue ma référence artistique prioritaire. Les
concepts 03 à 06 illustrent le niveau de richesse visuelle que je souhaite atteindre dans les autres vues. Conserve ces
références pour ARCH-UI-05 et ARCH-UI-06, sans interrompre le lot actuel ni modifier prématurément l'interface de
production. »

**Précision du propriétaire (2026-12-01, 14 h 21)** : « Nous travaillerons longuement pour trouver une solution, car je
tiens beaucoup à la direction artistique que ces maquettes nous montrent en exemple. »

| Image | Rôle | Lot |
|---|---|---|
| [CONCEPT-02-GLOBAL](ADDITIONAL-MOCKUPS/CONCEPT-02-GLOBAL.png) | **Référence artistique prioritaire** : matière, contraste, hiérarchie, identité du Core | ARCH-UI-05 et ARCH-UI-06 |
| [CONCEPT-03-PERFORMANCE](ADDITIONAL-MOCKUPS/CONCEPT-03-PERFORMANCE.png) | Richesse visée : Core expressif, cadrage des moteurs, relief des commandes | ARCH-UI-05 (Core), ARCH-UI-06 (habillage) |
| [CONCEPT-04-SOUND-DESIGN-ENGINES](ADDITIONAL-MOCKUPS/CONCEPT-04-SOUND-DESIGN-ENGINES.png) | Richesse visée : identités distinctes de WT, CROSS et FM, panneaux | ARCH-UI-06 |
| [CONCEPT-05-SOUND-DESIGN-PROCESS](ADDITIONAL-MOCKUPS/CONCEPT-05-SOUND-DESIGN-PROCESS.png) | Richesse visée : hiérarchie des chaînes et du flux du signal | ARCH-UI-06, sur le chemin réel du moteur |
| [CONCEPT-06-SOUND-DESIGN-MODULATION](ADDITIONAL-MOCKUPS/CONCEPT-06-SOUND-DESIGN-MODULATION.png) | Richesse visée : éditeurs de courbes, contraste des familles de modulation | ARCH-UI-06, sans télémétrie fictive |
| [COMPARISON-FOUR-VIEWS-SOBER](ADDITIONAL-MOCKUPS/COMPARISON-FOUR-VIEWS-SOBER.png) | Comparaison seulement : première planche, jugée trop sobre | — |

Règles d'usage :

- **Priorité entre les images** : en cas de désaccord entre références artistiques, CONCEPT-02-GLOBAL l'emporte ; les
  concepts 03 à 06 fixent le niveau de richesse des autres vues. Le concept 01 reste une référence complémentaire.
- **Même statut que le concept 01** (encadré en tête de ce fichier) : non normatives. Les décisions déjà prises restent
  en vigueur, notamment le Design System R1 gelé (AR-15), la maquette PT-06 validée, OD-04, OD-05, OD-07 et le cadre
  plat définitif des panneaux pleine page d'ENGINEERING (DB2-12). S'en écarter demandera un nouvel arbitrage du
  propriétaire.
- **Éléments fictifs à ne pas imiter** : ceux listés dans le README du dossier (§ Statut et limites), dont le clavier,
  la polyphonie, le morphing A/B, les effets, les modes d'autonomie inventés, l'ordre simplifié du signal, les mesures
  non publiées et les chiffres de diagnostic.
- **Aucun effet sur le lot en cours ni sur la production** : aucun code, test ou critère modifié ; R2-H continue sur le
  code recetté `04b5123`.
- **À l'ouverture d'ARCH-UI-05 ou d'ARCH-UI-06** : analyse détaillée (à garder, à corriger, à écarter) sur le modèle du
  tableau du concept 01, puis choix soumis au propriétaire avant tout code. Pour ARCH-UI-05, la technologie de rendu
  (OD-12) et le repli 2D se décident à ce moment.
- **Coût de rendu déjà mesuré** : garder la vue NEURAL en image n'a fait gagner que 13 à 19 % du temps de dessin sous
  macOS, pour une mémoire ×1,73 (G-03c, run 95, retiré). Garder des vues entières en image ne suffit donc pas.
- **Obstacle de performance** : il appelle d'autres solutions techniques, essayées une à une et mesurées sous GC-01
  (seuils inchangés) : par exemple le rendu par la carte graphique (voir OD-12), des matériaux procéduraux ou des
  textures en tuiles (contraintes JUCE ci-dessus), une animation limitée aux zones qui changent. Toute réduction de
  l'ambition artistique reste une décision du propriétaire.

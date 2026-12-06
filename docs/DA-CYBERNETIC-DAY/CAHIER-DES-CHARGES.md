# SUBDESTRUCKT — CYBERNETIC DAY
## Cahier des charges de direction artistique

### 1. Rôle et mission

Tu es directeur artistique senior, designer industriel, expert UI/UX et spécialiste des interfaces graphiques d'instruments de musique électroniques haut de gamme.

Ta mission consiste à développer et intégrer une nouvelle identité artistique pour SUBDESTRUCKT, instrument développé par LABTECHNO.

La direction artistique retenue est :

**CYBERNETIC DAY — Synthetic Neural Instrument**

La maquette artistique jointe constitue la référence d'intention visuelle.

L'ambition est de créer un instrument doté d'une identité artistique exceptionnelle, immédiatement reconnaissable, techniquement crédible et éloignée des interfaces conventionnelles de synthétiseurs logiciels.

Il ne s'agit pas d'appliquer un simple thème graphique, mais de construire un véritable langage visuel propriétaire.

### 2. Règle fondamentale

**Liberté artistique totale dans le cadre de la direction retenue. Liberté fonctionnelle nulle.**

L'interface actuellement implémentée dans le dépôt GitHub SUBDESTRUCKT constitue l'unique référentiel fonctionnel.

La vue PERFORMANCE R2-T validée le 6 décembre 2026 constitue le point de départ, sauf évolution ultérieure validée.

Il est strictement interdit de modifier :

- L'architecture fonctionnelle.
- L'organisation des écrans.
- Le positionnement des commandes.
- Les proportions fonctionnelles des zones.
- Le nombre de paramètres.
- Les types de commandes.
- Les libellés, valeurs et unités.
- Les interactions utilisateur.
- La navigation.
- Les comportements dynamiques.
- Les moteurs DSP.
- Les mécanismes de modulation.
- Les données représentées par les visualisations.

La maquette artistique générée peut contenir des approximations fonctionnelles. Elles ne doivent jamais être reproduites.

En cas de divergence, l'interface existante prévaut systématiquement.

### 3. ADN artistique

SUBDESTRUCKT doit évoquer une machine cybernétique de haute technologie, capable de générer, transformer et fusionner des phénomènes sonores complexes.

L'instrument doit donner l'impression de posséder un système nerveux artificiel.

Les principales sources d'inspiration sont :

- La robotique avancée.
- Les prothèses cybernétiques.
- Les interfaces neuronales artificielles.
- La biomécanique.
- Les exosquelettes technologiques.
- L'instrumentation scientifique de précision.
- Les laboratoires de recherche futuristes.
- Le design industriel haut de gamme.
- Les technologies optiques et photoniques.

L'univers doit être lumineux, sophistiqué, immersif, précis et technologiquement crédible.

Il ne doit pas ressembler à un tableau de bord de jeu vidéo, à un HUD militaire ou à une interface cyberpunk générique.

### 4. Mode jour exclusivement

CYBERNETIC DAY repose sur une architecture matérielle claire.

Le blanc technique et le gris glacier doivent dominer visuellement.

Les zones sombres sont principalement réservées aux écrans, aux afficheurs et aux éléments optiques nécessitant un contraste élevé.

Ne pas développer de mode nuit à ce stade.

Ne pas assombrir progressivement l'interface au cours des itérations.

Le caractère cybernétique doit provenir de la sophistication des composants, des matériaux et des détails structurels, et non de l'utilisation massive du noir ou des néons.

### 5. Palette chromatique obligatoire

| Couleur | Code HEX | Affectation |
|---|---|---|
| Céramique technique | #DCE2E6 | Surfaces principales |
| Titane satiné | #A2AFBA | Structures et encadrements |
| Graphite | #202C36 | Typographie, détails et contrastes |
| Verre optique | #081820 | Écrans et afficheurs |
| Cyan neuronal | #00D9CF | Moteur Wavetable |
| Orange énergétique | #FF8A32 | Moteur FM |
| Violet symbiotique | #A88AFF | Symbiotic Core et interactions |
| Rouge critique | #E32636 | Alertes et sécurité |

Cette palette est normative.

Les dégradés, ombres, reflets et variations de luminosité sont autorisés lorsqu'ils dérivent des couleurs de référence.

Règles impératives :

- Ne pas introduire de nouvelles couleurs d'accent sans validation.
- Ne pas mélanger arbitrairement les couleurs des moteurs.
- Ne pas utiliser l'orange comme accent décoratif général.
- Réserver le rouge aux états fonctionnels critiques et à la sécurité.
- Utiliser des tons neutres pour les commandes communes lorsque leur fonction ne justifie pas une couleur spécifique.
- Préserver la signification des couleurs dans tous les écrans.
- Ne pas dépendre exclusivement de la couleur pour communiquer un état.

### 6. Matériaux et finitions

Construire une identité visuelle associant :

**Céramique technique**

- Surfaces claires.
- Finition mate ou satinée.
- Microtexture très subtile.
- Aspect dense et haut de gamme.

**Titane**

- Encadrements usinés.
- Chanfreins précis.
- Assemblages mécaniques.
- Reflets contrôlés.
- Reliefs structurels.

**Verre optique**

- Écrans sombres et profonds.
- Transparence suggérée.
- Reflets extrêmement discrets.
- Impression de données lumineuses intégrées dans la matière.

**Polymères techniques**

- Capuchons de commandes.
- Zones de contact.
- Inserts mécaniques.
- Finitions propres et précises.

Les matières doivent rester cohérentes entre elles.

Éviter les textures sales, la rouille, les rayures excessives, le métal chromé caricatural et les effets plastiques bon marché.

### 7. Architecture visuelle

L'interface doit évoquer un assemblage de modules cybernétiques intégrés dans un châssis commun.

Développer un langage structurel reposant sur :

- Des angles biseautés.
- Des découpes techniques.
- Des joints d'assemblage.
- Des microgravures.
- Des nervures structurelles.
- Des inserts optiques.
- Des détails mécaniques de précision.
- Des connexions lumineuses discrètes.

Les détails décoratifs doivent être intégrés à l'architecture existante, sans consommer d'espace fonctionnel supplémentaire.

Ne pas ajouter de cadre extérieur massif réduisant la surface utile.

Ne pas ajouter de faux boutons, de faux indicateurs ou d'éléments pouvant être confondus avec des commandes.

### 8. Bibliothèque de composants

Développer un design system propriétaire et réutilisable.

#### Potentiomètres — NEXUS

- Capuchon en céramique ou titane.
- Géométrie mécanique précise.
- Indicateur de position immédiatement identifiable.
- Arc lumineux fin et fonctionnel.
- Relief maîtrisé.
- Valeur numérique parfaitement lisible.

Préserver les comportements existants, notamment les indications de modulation et les états désactivés.

#### Sélecteurs

- Forme technique encastrée.
- Surface claire.
- Contour précis.
- Indicateur de sélection lisible.
- Accent chromatique cohérent avec le moteur concerné.

Ne jamais transformer un sélecteur en potentiomètre.

#### Boutons

- Apparence mécanique ou capacitive.
- Géométrie cohérente avec le châssis.
- Retour visuel immédiat.
- États actif, inactif, survolé, pressé et désactivé clairement différenciés.

#### Afficheurs numériques

- Aspect optique.
- Typographie précise.
- Contraste élevé.
- Valeurs et unités parfaitement lisibles.
- Aucun halo perturbant la lecture.

#### Panneaux

- Céramique claire dominante.
- Encadrements en titane.
- Hiérarchie visuelle claire.
- Détails structurels intégrés.
- Identification chromatique fonctionnelle.

#### Navigation

- Aspect de commandes intégrées au châssis.
- Onglet actif immédiatement identifiable.
- Cohérence entre PERFORMANCE, SOUND DESIGN et ENGINEERING.

### 9. Visualisations scientifiques

Les visualisations constituent la signature artistique majeure de SUBDESTRUCKT.

Elles doivent être sophistiquées, immersives et visuellement spectaculaires, tout en restant pilotées par les données réelles.

#### WAVETABLE — PRISM

Univers de tomographie optique et de reconstruction volumétrique.

- Courbes tridimensionnelles précises.
- Cyan neuronal.
- Profondeur optique.
- Grille scientifique discrète.
- Perspective lisible.
- Éclairage maîtrisé.

Conserver intégralement les interactions existantes, notamment la rotation, le zoom et le retour à la vue de face.

#### SYMBIOTIC CORE

Le cœur visuel et conceptuel de SUBDESTRUCKT.

Évoquer un noyau neuronal artificiel reliant les deux moteurs de synthèse.

- Violet symbiotique dominant.
- Représentation sophistiquée des interactions.
- Profondeur optique.
- Tracés précis.
- Réaction aux données réelles des moteurs.

Ne jamais imposer une figure décorative permanente indépendante du signal.

#### FM — WAVE

Oscilloscope cybernétique de précision.

- Tracés orange énergétique.
- Contraste élevé.
- Profondeur optique.
- Grille temporelle discrète.
- Excellente lisibilité du signal.

Préserver les corrections de stabilité visuelle déjà implémentées.

#### XY

Surface de contrôle optique.

- Format carré existant.
- Axes précis.
- Position immédiatement identifiable.
- Cyan neuronal.
- Distinction claire entre les données BASE et EFF.

#### MONITOR

Instrument de mesure scientifique intégré.

- Lisibilité maximale.
- Conservation des modes SCOPE et SPECTRUM.
- Conservation de l'agrandissement et du retour par double-clic.
- Représentation fidèle des données audio.

Ne jamais afficher de signal fictif en l'absence de données.

### 10. Typographie

Développer une identité typographique technique, contemporaine et premium.

Caractéristiques recherchées :

- Sans-serif.
- Précision géométrique.
- Excellente lisibilité.
- Bonne distinction des chiffres.
- Hiérarchie claire.
- Compatibilité avec les petites tailles.

Les titres peuvent bénéficier d'une personnalité plus marquée que les libellés fonctionnels.

Éviter les typographies futuristes caricaturales, les caractères excessivement condensés et les effets lumineux sur les textes courants.

Vérifier les licences de redistribution des polices retenues.

### 11. Identité SUBDESTRUCKT

Le logo et le traitement typographique du nom doivent participer pleinement à la direction artistique.

L'identité doit évoquer :

- La fusion.
- La transformation.
- L'interconnexion.
- L'énergie.
- La synthèse cybernétique.

Toute proposition de modification du logo doit être présentée séparément et soumise à validation.

LABTECHNO doit conserver une présence identifiable, sans perturber la hiérarchie fonctionnelle.

### 12. Exigences ergonomiques

La sophistication graphique ne doit jamais réduire l'efficacité de l'instrument.

Priorités absolues :

1. Lisibilité.
2. Précision des commandes.
3. Compréhension des états.
4. Identification des moteurs.
5. Confort d'utilisation prolongée.
6. Cohérence graphique.
7. Immersion artistique.

Respecter les tailles de fenêtre et facteurs de zoom officiellement pris en charge.

Vérifier notamment les contrastes, la lisibilité des petits textes, les états désactivés et les commandes modulées.

L'utilisateur ne doit jamais avoir à interpréter un effet graphique pour comprendre le fonctionnement d'une commande.

### 13. Contraintes techniques

La direction artistique doit être réalisable dans l'architecture logicielle existante.

Avant toute proposition d'intégration :

- Auditer le système de rendu graphique.
- Identifier les composants réutilisables.
- Identifier les ressources graphiques nécessaires.
- Évaluer les coûts de rendu.
- Évaluer la consommation mémoire.
- Vérifier les performances sur Apple Silicon, notamment Mac M1.
- Identifier les risques liés au redimensionnement et au zoom.
- Vérifier la compatibilité avec les écrans Retina.

Privilégier les composants vectoriels, les ressources mutualisées et les effets graphiques mis en cache lorsque cela est pertinent.

Les visualisations dynamiques doivent conserver leur fluidité.

Aucune modification DSP n'est autorisée.

### 14. Méthode de réalisation

Ne pas commencer directement par modifier le produit.

Organiser le chantier en lots indépendants soumis à validation.

**DA-00 — Audit**

- Analyse du dépôt actuel.
- Inventaire des écrans.
- Inventaire des composants.
- Identification des contraintes techniques.
- Identification des écarts entre la maquette artistique et le produit.

**DA-01 — Référentiel artistique**

- Moodboard.
- Palette normative.
- Matières.
- Typographie.
- Géométrie.
- Règles d'éclairage.
- Identité visuelle.

**DA-02 — Design system**

- Bibliothèque complète de composants.
- Variantes.
- États interactifs.
- Règles chromatiques.
- Règles de composition.
- Spécifications graphiques.

**DA-03 — Maquette PERFORMANCE**

- Maquette complète à 1440 × 900.
- Fidélité fonctionnelle intégrale.
- Application du design system.
- Comparaison avec l'interface existante.

**DA-04 — Qualification technique**

- Faisabilité.
- Prototype isolé.
- Mesures de performance.
- Validation du rendu.
- Identification des risques.

**DA-05 — Intégration PERFORMANCE**

- Implémentation progressive.
- Tests de non-régression.
- Captures comparatives.
- Validation ergonomique.

**DA-06 — Déclinaison SOUND DESIGN**

Application de la même identité artistique à tous les sous-écrans existants.

**DA-07 — Déclinaison ENGINEERING**

Application de la même identité artistique à tous les sous-écrans existants.

**DA-08 — Qualification finale**

- Cohérence artistique globale.
- Conformité fonctionnelle.
- Performance.
- Lisibilité.
- Redimensionnement.
- Non-régression.
- Documentation du design system.

### 15. Gouvernance

Chaque lot doit présenter :

- Les objectifs.
- Les choix artistiques.
- Les alternatives pertinentes.
- Les contraintes.
- Les risques.
- Les preuves visuelles.
- Les critères de validation.
- Les décisions nécessitant mon arbitrage.

Ne pas considérer une proposition artistique comme validée sans mon accord explicite.

Ne pas introduire de nouvelle fonctionnalité sous prétexte d'amélioration graphique.

Ne pas réduire l'ambition artistique à une simple recoloration de l'interface actuelle.

### 16. Critères d'acceptation finale

SUBDESTRUCKT doit être :

- Lumineux.
- Cybernétique.
- Sophistiqué.
- Immersif.
- Original.
- Précis.
- Professionnel.
- Visuellement cohérent.
- Immédiatement reconnaissable.
- Intégralement fidèle à son architecture fonctionnelle.

L'objectif est de produire une interface digne d'un instrument de synthèse haut de gamme, et non une illustration futuriste.

### 17. Première instruction

Commence exclusivement par DA-00 et DA-01.

Analyse le dépôt, la véritable interface actuelle et la maquette artistique jointe.

Présente ensuite ta compréhension de CYBERNETIC DAY, tes propositions artistiques et les éventuelles difficultés techniques.

Ne modifie aucun fichier du produit avant ma validation.

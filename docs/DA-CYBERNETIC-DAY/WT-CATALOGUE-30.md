# Bibliothèque WAVETABLE : 30 banques

Demande du 8 décembre 2026 : « Je veux aussi plus de modele de table d'onde […] j'aierais en avoir une trentaine toute differentes. »

La bibliothèque passe de **7 à 30 banques usine**. Les 23 nouvelles banques contiennent chacune **8 positions X × 4 variantes Y**, soit 32 formes et 736 formes supplémentaires. Les deux axes transforment le contenu harmonique ; Y ne se limite pas à déplacer la phase ou à augmenter le volume.

Les sept banques historiques conservent leurs identifiants, leur ordre, leurs données brutes et leurs niveaux de lecture : Saw (b5), Basic Shapes, Pulse Width, Harmonic Series, Metal Spectra, Folded Sine et Formants. Les anciens presets restent attachés à leur banque d’origine. Saw (b5) reste donc une référence à une seule forme ; les nouveaux parcours ne sont pas substitués silencieusement aux sons déjà enregistrés.

## Les 23 nouveaux parcours

| Banque | Axe X | Axe Y |
|---|---|---|
| Analog Saw XY | Ouverture du spectre, de sombre à brillant | Balance des harmoniques paires et impaires |
| Pulse Matrix | Largeur d’impulsion | Assombrissement et renforcement de la deuxième harmonique |
| Triangle Prism | Triangle doux vers un spectre plus dense | Ajout progressif des harmoniques paires |
| Sub Octaves | Poids de l’octave supérieure | Double octave et grain des harmoniques impaires |
| Organ Registers | Déplacement du groupe de tirettes dominant | Étalement des registres et couleur grave/aiguë |
| Reed Column | Position de la résonance de l’anche | Largeur de résonance et contenu pair |
| Brass Cone | Déplacement de l’accent spectral du pavillon | Brillance et largeur de l’accent |
| Bowed Air | Espacement des creux et position du renfort médium | Pente spectrale, du sombre au frotté brillant |
| Vowel Corridor | Parcours entre cinq configurations de formants | Largeur des formants et renforcement aigu |
| Throat Cluster | Déplacement des trois groupes de résonances | Élargissement et ouverture des groupes |
| Glass Halo | Déplacement des trois halos spectraux | Diffusion et poids des groupes aigus |
| Bell Partials | Écartement des pics du spectre | Densité et importance des pics supérieurs |
| Steel Comb | Espacement du peigne spectral | Netteté du peigne et amortissement aigu |
| Membrane Modes | Déplacement des groupes de modes | Largeur des groupes et poids des modes supérieurs |
| Wood Cavity | Accord des deux résonances de cavité | Ouverture et importance de la deuxième cavité |
| Phase Mod Ribbon | Profondeur de la modulation de phase principale | Profondeur d’une seconde modulation à un autre rapport |
| Sync Teeth | Rapport de synchronisation de l’oscillateur esclave | Déformation de son cycle et de son rapport cyclique |
| Fold Lattice | Nombre de replis | Asymétrie et contenu pair avant le pliage |
| Chebyshev Stack | Ordres harmoniques mis en avant | Largeur du groupe et balance pair/impair |
| Digital Staircase | Résolution de quantification d’amplitude | Passage de la rampe asymétrique au triangle |
| Bit Planes | Sélection des plans binaires et pente harmonique | Croisement de deux motifs de sélection harmonique |
| Fractal Resonance | Échelle des ondulations spectrales | Granularité fine et amortissement |
| Noise Constellation | Position de la zone spectrale dominante | Densité et étalement des partiels |

Ces noms décrivent des **couleurs de synthèse**. Une table est un cycle périodique : Bell Partials et Membrane Modes ne sont pas des enregistrements acoustiques ni des résonateurs véritablement inharmoniques. Les pics sont représentés sur les harmoniques du cycle. Noise Constellation est une texture périodique à spectre complexe, pas un générateur de bruit blanc indépendant.

## Construction et compatibilité

Les définitions sont dans `source/dsp/FactoryWaves.h`, intégrées à `FactoryBanks` dans `WtBank.cpp`. Construction déterministe, hors du thread audio, lors du premier usage ; la banque immuable est ensuite partagée par le cache existant. Les métadonnées `FactoryBanks::dimensions()` donnent la taille d’une banque sans construire ses formes ni ses niveaux de lecture.

Les nouvelles formes brutes sont centrées et normalisées en crête. Elles passent ensuite par la construction habituelle des onze niveaux mip et des spectres. La normalisation en crête ne cherche pas à imposer une puissance perçue identique à des spectres très différents ; les niveaux mip peuvent présenter le dépassement transitoire normal d’une limitation de bande.

Aucun paramètre, format de preset ni traitement de synthèse n’est ajouté. Les réglages INTERP, RENDER, les transformations Z et les anciennes banques gardent leur fonctionnement. Le nouveau catalogue donne de nouveaux matériaux à parcourir ; il ne constitue pas une refonte de ces traitements.

## Vérification

Les critères natifs `WT-CAT-01` à `WT-CAT-05` couvrent : catalogue et métadonnées ; comparaison exacte des sept banques historiques ; données finies, centrage et normalisation des nouvelles banques ; variation spectrale sur X dans chaque ligne et sur Y dans chaque colonne ; contenus et spectres distincts, cache et aller-retour du codec de preset pour les nouveaux identifiants.

Les critères de variation portent sur les amplitudes harmoniques normalisées : une simple variation de gain ou de phase ne suffit pas à les réussir. La première mesure des 23 banques donne un écart spectral minimal de 0,1446 sur X et de 0,1246 sur Y, pour un seuil fixé à 0,1. Les empreintes avant/après des données brutes et de tous les niveaux mip des sept banques historiques sont identiques sur la même plateforme.

Ces mesures vérifient le contenu et sa diversité. Elles ne remplacent pas un choix musical à l’écoute ni une recette sur le Mac physique du propriétaire.

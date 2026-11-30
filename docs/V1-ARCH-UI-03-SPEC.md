# SUBDESTRUCKT — ARCH-UI-03 : contrat de conception et préparation technique

Date : 2026-11-27. Statut : direction artistique et organisation générale VALIDÉES par le propriétaire; dispositions détaillées et critères chiffrés CANDIDATS; aucun GO de développement, test ou certification. Référence DSP observée : `90e12f982688cd9513b8dd50e5457cd05b259591`, branche feature/arch-g4-full-development, version 0.3.0. Ce document actualise le contrat UI/UX uniquement, sans clôturer ARCH-G4.1 ni autoriser un nouveau DSP. Contrats causal, state, sécurité, licence, plateforme et packaging restent applicables.

## 1. Décisions et portée
- SYMBIOTIC INDUSTRIAL : industriel/laboratoire/hardware futuriste + symbiote organique, graphite sombre texturé, titane noir, verre optique, néon subtil. Pas de rétro, scanlines CRT, faux vieillissement ni néons dominants.
- Première des trois maquettes initiales retenue pour la direction artistique; planche ultérieure des trois espaces approuvée pour l'organisation. Variantes éclaircies écartées. Images de consultation volontairement non commises. Elles ne définissent ni paramètres, unités, topologie, ni états effectifs.
- NEXUS S/XL/Micro, NEURAL CELL, SYNAPTIC TRACK, PLASMA CHANNEL, OPTICAL DISPLAYS, courbes graphiques, arcs Base/Effective; boutons/faders initiaux remplacés.
- Trois espaces sur un seul état; fenêtre redimensionnable, volets contextuels, onglets, Inspector rétractable/épinglable; exhaustivité musicale prioritaire sur la place de l'animation. Aucun budget de commandes hardware.
- SYMBIOTIC CORE / METAMORPHOSIS : hybride liquide/biomécanique/chaos, véritable 3D dynamique, manipulation multiparamétrique assignable. Choix musical avant graphisme; quatre configurations de morphing à explorer, non exigence DSP validée. Aucune commande accessible uniquement via 3D.
- M3 minimum cible non certifiée, M4+ recommandé sous recette, M4 Max machine de recette physique. VST3 arm64 macOS uniquement.

## 2. Design tokens et composants
Palette candidate de conception (pas prélèvement pixel exact de la maquette) : châssis #161A1D, carbone #0A0D10, titane #343C43, texte #DCE4E9, WT #5CE2CB, FM #F2A05E, CROSS #B095FF, modulation #7FA9E8. Rouge réservé à alerte/Panic. Contraste mesuré sur fond réel, cible 4.5:1 texte courant, 3:1 commandes essentielles; texte/icône en plus de couleur. Typographie sans-serif technique, chiffres tabulaires; polices/textures originales ou licences compatibles vérifiées avant distribution.
| Composant | Contrat |
|---|---|
| NEXUS | Trois densités; arc Base, indicateur Effective distinct, valeur/unité, drag fin, saisie clavier, reset explicite |
| NEURAL CELL | Cellule encastrée, contour partiellement lumineux, états textuels; action momentanée distincte du toggle; OFF/ARMED/ACTIVE distincts, refus lisible |
| SYNAPTIC TRACK | Sélection discrète, choix explicites, navigation clavier; ne pas interpoler les enums |
| PLASMA CHANNEL | Niveau continu, membrane Base distincte de valeur Effective et du meter mesuré; échelle adaptée à unité/domaine |
| OPTICAL DISPLAY | Verre sombre, données modernes lisibles, unités/échelles, graphiques réels et point de prélèvement nommé |
| Editor | Points et courbes éditables si supportés par contrat; édition numérique, undo/redo par geste, état invalide explicite |
Ne pas reproduire les contrôles inventés dans les images. Densités et tailles exactes après test Retina et zoom; 1440x900 logique référence, 960x640 candidat minimum, 75–150% candidat. Aucune garantie de toutes les combinaisons. Scroll local, reflow, accès clavier et focus visible; ne pas écraser les raccourcis DAW.

## 3. Architecture des espaces
Barre globale : preset, dirty, précédents/suivants, open/save, Undo/Redo, Quality, navigation, zoom, Panic permanent, état Drone/Freeze/autonomie; bandeau macros M1–M4 (noms et affectations), balance, sortie et mètres. Les autres contrôles permanents se réorganisent si fenêtre réduite; Panic jamais caché.
Performance : X/Y/Z WT, deux contrôles FM contextuels existants (libellés à prouver), CROSS master/directions, Core, quatre macros, balance et output; moniteur commutable. Accès rapide aux chaînes, enveloppes, sources et fonctions créatives; aucun nouveau paramètre implicite. Ne pas confondre balance pré-chaînes et Cross Audio post-chaînes.
Sound Design : WT/FM de poids comparable et CROSS central. WT banque, XYZ, level, character; volets pitch/phase, morph/sync, Z et character. Les quatre opérateurs sont identifiables même si un seul est édité; waveform, ratio/fixed, level, mute/enable, modes et réglages détaillés. Cross master/fwd/rev, réseau, bus, cross audio, sync/reset. Traitements : WT local, FM local, Cross Audio, global, filtre Pre/Post dans chacun des trois emplacements et deux slots Destruction chacun; aucune représentation de chaîne WT→FM série. Panneau de traitement conditionnel à l'algo, valeurs inactives conservées; 5 enveloppes, 4 LFO, random hold/smooth, chaos, 3 followers. Inspector sélectionnable, rétractable, épinglable; ouverture sans voler focus par automation.
Engineering : FM Network 16 profondeurs internes, Cross Network 39 profondeurs, Global Modulation 64 liens dont macros, overview filtrable en lecture/navigation, édition List/Inspector; courbes, Bank Laboratory, voice/tuning, state/assets, Randomizer/Evolve, diagnostics. Pas de patcher libre. Les 55 routes spécialisées potentielles ne se confondent pas avec les 64 liens globaux. Présenter classe causale sticky B-T2 en lecture seule; création/retrait via transaction validée.

> **Remplacement partiel consigné le 2026-11-30 (ARCH-UI-04-R2-F, DV-01, OD-14)** : pour l'Engineering, « overview
> filtrable en lecture/navigation, édition List/Inspector » est **remplacé en partie** : la vue réseau NEURAL devient
> **éditable** pour les emplacements contractuels seulement (profondeurs, ajout et retrait par transaction validée),
> avec une vue TABLE de référence (`ARCH-UI-04-R2/R2-A-MASTER-SPEC.md` §7, `R2-NEURAL-NETWORK-SPEC.md`).
> « Pas de patcher libre » est **maintenu**. Le reste de la phrase reste en vigueur.
Préférences UI (zoom, vue, panneau, focus) séparées des valeurs sonores. Focus, recherche, favoris de paramètres, redimensionnement/rétraction du Core sont candidats à éprouver, sans système arbitraire de docking. Menus contextuels pour actions occasionnelles, non pour contrôles de timbre courants.

## 4. Couverture fonctionnelle
[Cartographie StableID](V1-ARCH-UI-03-STABLEID-MAP.md) : 695 identifiants uniques de la table compilée, destination UI candidate par ID. Répartition : WT 27; FM 90 (72 opérateurs +16 matrix +2 communs); Cross 52 (39 profondeurs +13 autres); filtres 81; destruction 336; enveloppes 50; LFO 24; random/chaos/followers 9; voix/tuning 18; macro/balance/out 8. Total 695. Les 336 paramètres Destruction = 6 x (4 communs +52 spécifiques); présentation contextuelle d'un algo parmi 8. Les 81 filtres = 3 x 27. Un paramètre inactif doit être accessible dans le contexte compatible, sans effacement de ses valeurs. Trois transformations Z existent dans le registre; les cinq restantes demeurent bloquées par arbitrage historique, ne rien inventer.
Inventorier aussi les opérations non comptées : preset/bank load/save, import/export WAV et SDWT, dessin/génération, topologies et édition/validation des routes, courbes, MIDI Learn, Quality, captures, excitation, Drone, Panic, Cross Reset, Undo/Redo, Randomize/Mutate/Evolve scope/locks/seed/Reset/Commit, gestion assets et diagnostics. Distinguer action, état persisté, autorisation locale et valeur DSP. Aucune action autonome déclenchée par navigation, animation ou chargement non autorisé.
Test de couverture : générer à chaque build la liste des IDs, joindre le mapping et un test de navigation/édition (lecture seule explicitée le cas échéant); échec si ID manquant, alias divergent ou commande musicale sans chemin. Une cartographie seule ne prouve ni édition ni audibilité. Ne pas exposer les flags d'armement comme modulations ordinaires.

## 5. Symbiotic Core : spike de faisabilité, pas un nouveau moteur
Comparer rendu natif Metal (candidat privilégié macOS) et autre backend compatible JUCE uniquement si justifié; aucune dépendance nouvelle ou licence payante sans validation. Ne pas choisir un backend obsolète pour sa seule facilité. Réutiliser L0 UI/JUCE, couche renderer isolée, interface de télémétrie bornée; pas de web runtime obligatoire. Morphing volumique/surfaces implicites, veines, membranes, ramifications, flux directionnels et attracteurs comme langage visuel; séparation/fusion continues, aucune coupure sonore liée à une forme.
Distinguer (a) position de contrôle Base, (b) Effective agrégé/mesuré, (c) animation procédurale illustrative. Ne pas simuler une mesure non disponible. Première configuration de référence : X = cross.fwd, Y = cross.rev, Z = cross.master, indépendants; Z par commande numérique et geste explicite à tester. Tous ces IDs existent. Master à zéro annule les contributions continues, pas nécessairement sync/cross audio ni tails. L'activité réelle des routes ne peut pas être déduite des seules intensités; si aucune télémétrie réelle, nommer la représentation comme illustrative.
Étudier deux mappings séparés : accès direct existant et axes assignables à plusieurs paramètres continus CROSS. Paramètres compatibles, courbe, polarité, bornes, unité et conflits; aucune création de route par mouvement. Ne pas consommer des macros ou routes globales en secret. Arbitrer avant implémentation la source de vérité, ID d'axes éventuels append-only, limites de mapping, persistance preset/DAW, automation et interaction avec automation des destinations. Pas de nouvel ID ni changement du format d'état sans accord. Prototype direct en premier, tester auditif et UX; mapping multi-destinations et quatre points morph uniquement après validation musicale et contrat de state. Interpoler les domaines compatibles, pas enums/armements/topologies/routage, préserver B-T2 et sécurité. Geste intentionnel = transaction, begin/end host cohérents, valeurs de base seulement; pas de boucle automation. Animations libres n'écrivent jamais au DSP.
Alternative numérique complète permanente. Modes graphique actif/réduit/statique/off, sans différence sonore. Pause si Core masqué, éditeur fermé, contexte GPU perdu; reprise sans reset sonore. Aucun accès UI/GPU depuis callback audio, aucune attente, allocation ou libération lourde RT. Ressources et destruction GPU hors audio, fermeture/réouverture et multi-instances testées. Ne pas imposer un budget GPU au détriment de la stabilité audio.

## 6. Architecture et ordre de réalisation
Conserver L0/L1/L2/L3 et registry StableID; composants UI réutilisables, look-and-feel/tokens centralisés, binding UI/host commun, événements de gesture, snapshot UI/telemetry décimé sans écriture sur valeurs effectives. UI ne détient pas l'état DSP. Séparer préférences de présentation, état sonore, creative state et autorisation locale. Les changements structurels passent par prepare/validate/publish/retire hors RT selon contrat existant.
Séquence unique, aucun sous-agent/worktree parallèle, aucune fusion automatique main :
A. clôturer les points DSP/sécurité ouverts d'ARCH-G4.2 (Z catalogue non arbitré, armement autonome DAW, ELP, D2 feedback, recette locale sûre; ne pas modifier leur verdict).
B. prototype fonctionnel du layout/bindings/Inspector et contrôle de couverture, tâches UX mesurées; en parallèle conceptuel seulement, pas d'implémentation concurrente.
C. spike isolé renderer 3D avec télémétrie simulée étiquetée puis réelle et mapping direct; benchmark Mac physique; rapport GO/NO-GO. Le choix technique et mapping étendu sont des gates, pas une approbation automatique.
D. intégration graphique finale après revue des résultats et corrections, puis recette hôte, manuel illustré par captures réelles, packaging interne. Pas de nouveau binaire public ni release automatique. Chaque build installable : ZIP versionné, installer.pkg, uninstaller.pkg, README_FR, CHANGELOG, SHA256SUMS; tests PKG et arrêt sur échec. Aucun coût/licence/certificat sans accord; choix licence JUCE non résolu.

## 7. Recette et critères candidats
Préserver UX01–18 du contrat précédent, ajouter :
| ID | Critère |
|---|---|
| UI03-01 | 695/695 IDs de la base mappés; 100% IDs du build final accessibles selon contexte, test de lecture/édition et alias, actions hors registre couvertes |
| UI03-02 | Preset modifié en <=30s; accès aux réglages FM/Cross en <=2 actions et source/profondeur en <=3; mesurer sur tâches réelles, novices/avancés |
| UI03-03 | Vérifier les 8 algos x 6 slots et 4 filtres x 3 emplacements; valeurs conservées et accès aux réglages compatibles |
| UI03-04 | Base/effective, automation, geste multiparamétrique Undo/Redo et état DAW cohérents; tests invalides/annulation/conflits |
| UI03-05 | Navigation/zoom/Inspector/moniteurs/3D off/on sans changement de config ni rendu audio déterministe à événements identiques; vérifier RTSan et régressions |
| UI03-06 | 3D direct : quatre coins, centre, Master=0, limites, saisie numérique; aucune écriture sans action; morph visuel non équivalent à activité réelle |
| UI03-07 | Profil M4 Max puis M3 physique avant Beta publique; 1/4/8 instances candidats, 44.1/48/88.2/96 kHz et blocs représentatifs 32/64/128/512; éditeurs fermés/ouvert/masqué/resize; mesurer frame time, CPU audio thread P50/P95/P99/max, GPU, mémoire, xruns et stabilité |
| UI03-08 | Cible initiale 30 FPS (P95 frame <=33.3ms) en Normal, 60 FPS optionnel seulement si marge; comparer au renderer désactivé; budget incrémental candidat <=2 points de période callback en P99, zéro xrun attribuable à UI, aucun nouveau lock/allocation RT; seuils à valider avant test final |
| UI03-09 | Contexte GPU perdu, fallback statique, éditeur fermé, 100 cycles ouverture/fermeture candidats; pas de crash/fuite croissante, pas de changement sonore |
| UI03-10 | Panic en une action, états autonomes explicites, aucune activation implicite; échec d'armement/restauration bloquant |
| UI03-11 | Taille/zoom/DPI/Retina, navigation clavier, contraste, focus, aucune donnée exclusivement chromatique; test hôte Reason sur Mac réel |
| UI03-12 | Régression DSP/états/latence, compatibilité anciens projets, manuel et packages conformes; pas de certification basée sur VM ou capture générée |
Les budgets sont des propositions de départ et non des résultats; le M3 n'est pas encore certifié. Mesurer CPU thread et temps mur distinctement, échauffement, répétitions, échantillons bruts et comparaison paired; aucun seuil assoupli rétroactivement pour déclarer PASS. L'interface est refusée si elle rend la synthèse moins accessible ou compromet l'audio. Aucune image générée n'est une preuve de test.

## 8. Points restant à arbitrer
Mapping multiparamétrique/automation et état, sens musical du morph 4 points, backend renderer, profils de perf, tailles finales, deux commandes FM contextuelles exactes, choix licence, catalogue Z manquant. Les maquettes sont validées artistiquement, non pixel-perfect ni fonctionnellement. Aucun développement ou test lancé par ce commit documentaire.

# Reprise du chantier — point d’entrée actualisé le 13 décembre 2026

Les consignes courantes sont dans [AGENTS.md](../../AGENTS.md) et la [consigne du 13 décembre](../CONSIGNE-CODEX-2026-12-13.md). Lire le [README actuel](../../README.md), l’[audit du 13 décembre](../AUDIT-DEPOT-2026-12-13.md) et le [rapport de phase 1](../REMISE-EN-ORDRE-PHASE-1.md) pour les références de code et les verdicts de CI. Les [décisions du propriétaire](DECISIONS.md) et le [verrou du DSP](../V1-DSP-FINAL-LOCK.md) restent les références à consulter.

Le retour aux menus de SOUND DESIGN est intégré ; les leviers CROSS antérieurs sont conservés. La phase 1 de remise en ordre est autorisée, sans changement produit ; les phases suivantes nécessitent un nouvel accord. Installation reportée. La qualification complète du code actuel reste ouverte. Visibilité constatée par l’API le 13 décembre : **publique**, sans changement effectué par l’agent.

## Archive intégrale — anciennes notes de reprise

Le texte ci-dessous est conservé sans suppression pour la traçabilité. Ses instructions, priorités, références de version, constats de visibilité et propositions d’installation décrivent leurs dates de rédaction ; ils ne constituent pas la consigne actuelle. Les réserves et résultats historiques restent conservés.

---

# Reprise du chantier CYBERNETIC DAY par Codex

> **Retour arrière demandé le 13 décembre** : toutes les demandes à partir du remplacement des menus SOUND DESIGN du mercredi 9 décembre à 07:55 sont annulées, y compris les variantes à cinq/sept positions et les choix toujours visibles. Les menus et leur disposition antérieure sont rétablis. Les 39 leviers CROSS, décidés avant cette demande, restent intégrés, ainsi que le travail antérieur. Lire [RETOUR-MENUS-2026-12-13.md](RETOUR-MENUS-2026-12-13.md). Les documents et captures des sélecteurs remplacés sont historiques, pas des références à réimplémenter.

> **Correction du format par défaut (7 décembre)** : après le retour du propriétaire sur le bandeau trop haut et le défilement à 1440 × 900, bandeau 76 px et sous-onglets 36 px ; onze pages sans défilement externe en configuration initiale. Voir [captures et 159 contrôles](preuves-fenetre-1440x900/README.md). La taille d’ouverture et le zoom restent inchangés.

> **Reprise de fidélité réalisée après le « go » du 7 décembre :** lire d’abord [DA-05-REPRISE-FIDELITE-MAQUETTES.md](DA-05-REPRISE-FIDELITE-MAQUETTES.md). Révision `658ad306d9f7e65749045ca736bea26f3d856faa` : onze onglets repris, nouvelles captures aux formats 1536 × 1024 et 1440 × 1000, 101 vérifications workflow et 34 critères réseaux réussis sans échec. BANK LAB : 10/11 critères réussis ; coût de dessin 5,12 ms pour un seuil de 2 ms, toujours ouvert. Les maquettes restent la référence ultime ; le propriétaire n’a pas encore validé ces nouvelles captures. Aucun succès macOS/Reason ni clôture DA-05 déduit. Les états ci-dessous sont historiques.

> **Priorité visuelle précisée le 7 décembre, après examen des captures :** le propriétaire demande « ces maquettes doivent etre la reference ultime . Maintenant compare avec ton travail et les captures qui en résultes ». Les onze maquettes originales font foi pour la composition, les proportions, la hiérarchie et le rendu de SOUND DESIGN et ENGINEERING. L’intégration `c7d06a0` ne peut pas être déclarée visuellement conforme : voir [la comparaison des onze onglets](COMPARAISON-MAQUETTES-INTEGRATION.md). Les regroupements fonctionnels décrits ci-dessous ne constituent pas une validation de fidélité. Corriger les écarts à ces références, sans inventer une autre direction artistique ni perdre les décisions fonctionnelles ultérieures. Aucun changement produit effectué pendant cet audit.

> **Intégration du 7 décembre :** le propriétaire a autorisé toutes les modifications par « go pour toutes les modifs , au boulot :) ». WAVETABLE et FM sont séparés ; CROSS, PROCESS, MODULATION, MATRIX et les cinq pages ENGINEERING reprennent les parcours approuvés et les matières CYBERNETIC DAY. Les enveloppes ont un zoom manuel indépendant. MATRIX regroupe les réglages avancés, conserve 64 liaisons et adapte l’échelle de son réseau en cas de débordement. L’ancienne adresse ENGINEERING → MODULATION redirige vers MATRIX.

> Lire maintenant [DA-05-INTEGRATION-WORKFLOW.md](DA-05-INTEGRATION-WORKFLOW.md) : périmètre, captures du véritable éditeur, contrôles et réserves. Cette intégration ne clôt pas DA-05 ; les résultats de performance et la recette Reason/Mac physique restent distincts. Les mentions « non intégré » dans les notes historiques ci-dessous décrivent leur date de rédaction.

> **État actualisé le 6 décembre 2026.** Le texte initial ci-dessous décrit le
> départ de DA-04 et reste conservé pour historique. Le propriétaire a depuis
> clôturé DA-04 et autorisé DA-05 : voir les citations dans `DECISIONS.md`.
> La variante décorative H est intégrée à PERFORMANCE (matière usinée, montures F,
> sans câbles ni bandeaux). **DA-05 reste ouvert pour performances et recette Reason.**
> Lire d’abord `DA-05-INTEGRATION-PERFORMANCE.md` et ses preuves récentes.
> Une correction ciblée est intégrée dans `Plate::paint` : découpe des zones visibles
> à 100 % sur Mac, avec repli vers le dessin précédent aux autres zooms et hors Mac.
> Captures du prototype natives vérifiées ; contrôles Linux du produit intégré PASS.
> **Résultats désormais reçus pour f2ebe47 : CI production et barrière wrapper
> refusées sur ROB-ASYNC (témoin après fermeture du menu NEXUS).** GC-01 run 180 :
> GS-01/02/05/06 en échec, GS-03 PASS, audio non concluant. Fidélité native ciblée
> et Component Lab réussis. Le gain de rendu reste variable ; ne pas annoncer un
> gain général ni une baisse mémoire. Les caches et la découpe
> fractionnaire précédente restent écartés. Aucun DSP ou fonctionnement modifié.
> La discussion avec le propriétaire distingue les seuils de qualification de
> l’utilisabilité sur son Mac Studio : voir `DA-05-ESSAI-USAGE-MAC-STUDIO.md`.
> Le banc ne démontre pas une impossibilité d’usage ; Reason n’a pas encore été testé.
> Ne pas modifier les seuils ni `known_failures`, ni clore DA-05 ou ouvrir DA-06.
> Le Mac Studio M4 Max ne remplace pas la cible physique M3 de base.

## Archive — point de reprise avant l’intégration du 7 décembre

Décision supplémentaire du 7 décembre : retirer les poignées d’assignation « DRAG » et les petites icônes équivalentes de MODULATION (enveloppes, LFO, Random, Chaos, Followers), conserver l’assignation par clic droit et l’édition des courbes. Cette simplification est validée, non encore intégrée. Une maquette MODULATION a ensuite été présentée, sans validation globale à ce stade. Le propriétaire demande un **zoom manuel indépendant pour chacune des cinq enveloppes, sans cadrage automatique**. Prévoir dans la prochaine proposition − / +, une durée visible et un cadrage « Tout voir » ponctuel ; la molette existe déjà, mais le double-clic réactive actuellement l’automatisme. Le propriétaire valide ensuite les commandes proposées par « je valide » : zoom indépendant, − / +, molette, durée visible et Tout voir ponctuel, sans retour automatique au double-clic. Fonctionnement validé, produit et image pas encore modifiés. Voir [organisation SOUND DESIGN](SOUND-DESIGN-ORGANISATION.md).

1. Lire l’[audit GitHub du 6 décembre](AUDIT-GITHUB-2026-12-06.md), qui distingue le dernier code `f2ebe47`, les preuves automatiques `75bb80c` / `a5f5ad8` et la livraison physique `18a5801`.
2. Le dépôt est **privé**, confirmé par l’API ; accès du connecteur en lecture/écriture vérifié. Branche de travail inchangée : `feature/arch-g4-full-development`. `main` diverge et n’a pas été mis à jour ni fusionné.
3. La compilation sur le Mac Studio du propriétaire est **terminée** pour `18a5801`, version `0.5.0-b263401846` : barrière PASS avec les neuf échecs connus, pluginval rigueur 10 PASS, installateur prêt. **Ne pas lui demander de reconstruire cette version.** Installation et essai Reason non confirmés ; commande disponible dans le [guide d’essai](DA-05-ESSAI-USAGE-MAC-STUDIO.md).
4. Prochaine correction technique à diagnostiquer : `ROB-ASYNC`, un écart sur 46 vérifications, `(b) menu NEXUS : pompe`. Même type d’écart observé dans l’historique ; cause non établie. Ne pas le déclarer aléatoire, augmenter le délai ou l’ajouter aux exceptions sans diagnostic.
5. Les contrôles natifs ciblés de f2ebe47 donnent 18 images avec écart maximal 3/255, neuf zooms fractionnaires identiques, témoins répétés identiques, HUD 8/8 et R2-T 10/10 PASS. Cela ne remplace pas la CI complète refusée ni la recette physique.

L’audit a mis à jour la documentation et les preuves, sans modifier le produit ni relancer une campagne identique. Les règles du propriétaire ci-dessous restent applicables ; les consignes « DA-04 seulement » décrivent le départ historique, désormais dépassé par sa validation explicite de DA-05.

## Archive — consigne initiale au départ de DA-04

Tu reprends le chantier de direction artistique **CYBERNETIC DAY** du synthétiseur **SUBDESTRUCKT** (LABTECHNO),
dépôt `Labtechno/SUBDESTRUCKT`, branche `feature/arch-g4-full-development`. Le propriétaire n'est pas développeur :
tu conduis le travail, tu vérifies, tu lui présentes des résultats et des choix simples.

## 1. À lire d'abord (dossier `docs/DA-CYBERNETIC-DAY/`)

1. `CAHIER-DES-CHARGES.md` — la mission ; il fait foi, sauf amendements du point 2.
2. `DECISIONS.md` — toutes les décisions du propriétaire, mot pour mot, et les amendements à la palette.
3. `DA-00-AUDIT.md`, `DA-01-REFERENTIEL.md`, `DA-02-DESIGN-SYSTEM.md`, `DA-03-MAQUETTE-PERFORMANCE.md`.
4. Images : `DA-02-PLANCHE-COMPOSANTS.png` (composants et états) et `DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png`
   (cible visuelle validée de la page PERFORMANCE). `MAQUETTE-INTENTION-CYBERNETIC-DAY.png` n'est qu'une intention :
   ses approximations fonctionnelles ne doivent jamais être reproduites.
5. Scripts `da01-planche.py`, `da02-composants.py`, `da03-performance.py` : ils dessinent les planches et donnent les
   cotes, couleurs et constructions exactes de chaque composant (Python, skia-python, numpy, pillow ; polices dans
   `fonts/` ; relevé du plugin dans `releve/`).

## 2. État du chantier

| Lot | État |
|---|---|
| DA-00 Audit | présenté |
| DA-01 Référentiel | validé le 2026-12-06 |
| DA-02 Design system | validé le 2026-12-06, puis adouci (plus aucun noir) |
| DA-03 Maquette PERFORMANCE | validée le 2026-12-06 (version 2, écrans en verre fumé) |
| **DA-04 Qualification technique** | **à faire maintenant** |
| DA-05 à DA-08 | après validation de DA-04, un lot à la fois |

Aucun fichier du produit n'a encore été modifié pour ce chantier.

## 3. Ta mission immédiate : DA-04 seulement

1. Prototype **isolé** (hors des écrans du produit ; par exemple une page de laboratoire ou un exécutable d'essai) qui
   dessine en JUCE les composants de DA-02 : panneau, potentiomètre NEXUS et ses états, sélecteur à touche, liste,
   touches, PANIC, onglets, afficheur de valeur, écran en verre fumé.
2. Mesures : coût de dessin au repos et en interaction (critère GC-01 du projet, éditeur à 30 Hz), mémoire des images
   en cache, aux zooms 75, 100, 125 et 150 % et en définition Retina ; fenêtre de 960 × 640 à 2560 × 1600.
3. Comparaison d'image entre le prototype et `DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png` pour les composants communs.
4. Rapport `DA-04-QUALIFICATION.md` : faisabilité, mesures, risques, décisions à arbitrer. Puis **arrêt** et demande de
   validation au propriétaire. Ne commence pas DA-05 sans son accord explicite.

Constats utiles (détail dans `DA-00-AUDIT.md`) : JUCE 9, C++17, rendu logiciel sans OpenGL ; tout est dessiné en code
(`ui/r2/R2Painters`, `ui/SymbioticLook`, `ui/PerfScreens`, `ui/Monitors`, `ui/Components`) ; couleurs dans
`ui/DesignTokens.h` et `ui/r2/R2Style.h` (constantes globales, fond sombre supposé partout : lueurs additives, texte
clair) ; police du système aujourd'hui, donc Inter et Exo 2 à embarquer (OFL). Les ombres douces et microtextures
doivent être rendues une fois dans des images en cache, refaites seulement au changement de taille ou de zoom.
Le mode d'essai `SBD_R2U_DUMP=<dossier>` des tests du wrapper écrit le relevé de PERFORMANCE (`perf.json`, captures).

## 4. Règles du propriétaire (impératives)

- « Liberté artistique totale dans le cadre de la direction retenue. Liberté fonctionnelle nulle. » Disposition,
  commandes, libellés, valeurs, unités, interactions, navigation, DSP : intouchables.
- « Ne pas effectuer de merge automatique vers main. Ne pas effectuer de force-push non autorisé. »
- « Ne jamais utiliser un marqueur de saut de CI pour masquer une modification de production. Attention : mentionner
  le marqueur reconnu par GitHub dans un message de commit peut suffire à désactiver la CI »
- « Ne pas modifier known_failures »
- « Ne pas acheter de licence. Ne pas publier de binaire sans autorisation. »
- « N'invente jamais une validation du propriétaire. »
- « Communiquer en français. »
- Aucun noir en aplat ; pas de néon ni de lueur sur les surfaces claires ; pas de faux bouton ni de faux voyant ; pas
  de cadre extérieur ; rouge réservé à PANIC et aux alertes ; aucune couleur d'accent nouvelle sans validation.
- Le logo ne se modifie pas dans un lot : proposition séparée, soumise à validation.
- Les jugements à l'oreille et à l'œil sont ceux du propriétaire : tu proposes, il décide.

## 5. Méthode de travail attendue

- Réponses courtes, en français, vouvoiement, résultat d'abord, lisibles sur téléphone, sans jargon.
- Pour chaque choix : une question fermée avec 2 à 4 options courtes (A, B, C…), l'option conseillée en premier et
  marquée « (Recommandé) ». Une question doit se comprendre seule.
- Chaque décision du propriétaire est recopiée mot pour mot dans `DECISIONS.md`, datée.
- Critères écrits avant la mesure ; toute adaptation de test est déclarée ; aucun critère n'est abaissé.
- Un lot = un rapport dans ce dossier + preuves visuelles + demande de validation. Un seul lot à la fois.
- Commits sur `feature/arch-g4-full-development` uniquement ; vérifier que la CI GitHub passe après chaque poussée.
- Barrière des tests : `bash tools/check_results.sh tests/expected_results.txt tests/known_failures.txt
  core=<journal>:<code> wrapper=<journal>:<code>` (cibles CMake `subdestruckt_core_tests` et
  `subdestruckt_wrapper_tests`, lancées depuis la racine du dépôt). Sous Linux, deux échecs propres à Linux sont
  connus : ZC-03 (core) et AUT-02 (wrapper) ; la CI macOS fait foi.
- Construction locale sur le Mac du propriétaire (JUCE en licence Starter, jamais publiée) :
  `cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && unset SBD_ONLY && tools/local-build/build_local_macos.sh
  --juce-licence=starter --commit=<sha complet>` ; c'est le propriétaire qui lance l'installateur. Il préfère recevoir
  la commande de terminal prête à coller. Ne jamais saisir de mot de passe à sa place.
- À l'intégration (DA-05 et suivants) : chaque lot d'interface se clôt par un essai dans Reason 14, d'abord par toi si
  tu le peux, puis par le propriétaire.

## 6. Première réponse attendue de ta part

Confirme en quelques lignes ce que tu as compris (état, cible, règles), annonce le plan de DA-04 en cinq étapes au
plus, puis commence. Ne modifie aucun écran du produit pendant DA-04.

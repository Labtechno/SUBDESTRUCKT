# Reprise du chantier CYBERNETIC DAY par Codex — consigne à coller telle quelle

> **État actualisé le 6 décembre 2026.** Le texte initial ci-dessous décrit le
> départ de DA-04 et reste conservé pour historique. Le propriétaire a depuis
> clôturé DA-04 et autorisé DA-05 : voir les citations dans `DECISIONS.md`.
> La variante décorative H est intégrée à PERFORMANCE (matière usinée, montures F,
> sans câbles ni bandeaux). **DA-05 reste ouvert pour performances et recette Reason.**
> Lire d'abord `DA-05-INTEGRATION-PERFORMANCE.md` et ses preuves les plus récentes.
> La mesure physique du Mac Studio M4 Max sur `83edaa9` échoue aux seuils de rendu,
> rafraîchissement, mémoire et redimensionnement. La correction d'occlusion
> `9263817` passe la CI fonctionnelle macOS, mais pas GC-01 (run 178).
> Les variantes de recadrage, de retour anticipé sur clip vide et de cache de fonds
> ARGB/RGB ont été écartées (surcoût mémoire des caches confirmé). Le grain tuilé
> n’est pas intégré, faute de gain général reproductible. La piste suivante, issue
> du profilage CoreGraphics, découpe les zones visibles sans cache. Elle gagne
> 6,2–25,2 % à 100 % dans le banc Mac mais sa fidélité native échoue aux zooms
> fractionnaires : intégration refusée en l’état, aucun gain livré. La passe
> de diagnostic est terminée ; consulter les preuves de fidélité 47675637375.
> Poursuivre les optimisations avec le rendu validé, sans changer seuils,
> `known_failures`, DSP ou fonctions. Aucune clôture de DA-05 ni ouverture de DA-06
> ne découle de ces essais ; le Mac Studio ne remplace pas la cible M3 de base.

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

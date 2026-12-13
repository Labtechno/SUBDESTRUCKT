# Audit GitHub du 6 décembre — archive

Pour l’état courant, consulter le [README](../../README.md), l’[audit du 13 décembre](../AUDIT-DEPOT-2026-12-13.md) et le [rapport de phase 1](../REMISE-EN-ORDRE-PHASE-1.md). Les règles applicables sont dans [AGENTS.md](../../AGENTS.md), la [consigne adoptée du 13 décembre](../CONSIGNE-CODEX-2026-12-13.md), les [décisions du propriétaire](DECISIONS.md) et le [verrou du DSP](../V1-DSP-FINAL-LOCK.md).

Le code `f2ebe47` et la livraison `18a5801` étudiés ci-dessous sont historiques. Le dernier changement produit relevé le 13 décembre est `fd260ed9` ; sa qualification complète reste ouverte. La visibilité vérifiée par l’API le 13 décembre est **publique**, sans modification par l’agent : la mention « private » ci-dessous est le constat historique du 6 décembre. L’installation est reportée et les anciennes pratiques d’envoi ne doivent pas être reprises ; toute nouvelle poussée doit déclencher la CI et son verdict doit être observé.

## Archive intégrale — constat du 6 décembre 2026

Le contenu original est conservé ci-dessous, avec ses résultats et ses limites ; il ne remplace pas l’état courant.

---

# Audit GitHub et actualisation — 6 décembre 2026

Audit de synchronisation, de traçabilité et des validations disponibles du dépôt `Labtechno/SUBDESTRUCKT`. Ce bilan ne constitue ni un audit exhaustif de sécurité ni une qualification du produit dans un DAW. Aucun test n’a été rejoué pour cette mise à jour documentaire.

## Dépôt et branches

- Visibilité **private**, confirmée par l’API GitHub après le changement effectué par le propriétaire. Accès de lecture et d’écriture du connecteur confirmé.
- Branche de travail : `feature/arch-g4-full-development`. Dernier changement du produit : `f2ebe4746b5374207f1e0a39583e6a31edde97cb` ; tête distante auditée : `a5f5ad8a414b35d657a959bfdf6232fb1da0edb6`.
- Deux commits de preuves étaient présents sur GitHub mais pas encore dans la copie de travail : `75bb80c` (Component Lab 152), `a5f5ad8` (wrapper/GC-01 180). Ils ont été récupérés par avance rapide. Aucun changement local non publié trouvé au début de l’audit.
- La branche par défaut demeure `main` (`9a07d7654cfce951900cda9e8bec7303b8007a15`). La comparaison GitHub compte 935 commits propres à la branche de développement et un commit propre à `main`, consacré au contrat ARCH-UI-03. Les deux branches divergent : ne pas les présenter comme synchronisées. Aucune fusion, réécriture d’historique ou modification de branche par défaut effectuée.
- Aucune pull request ouverte ni release GitHub trouvée. Les branches sont signalées `protected: false` par l’API ; les éventuelles règles globales n’ont pas été auditées.
- Une branche historique `gh-pages` existe. La configuration et la visibilité effective du site Pages, ainsi que les réglages administratifs Actions, sont **non vérifiés** : l’API répond 403 au connecteur. La confidentialité du dépôt n’est pas une preuve de confidentialité d’un site déjà publié.
- Les workflows de diagnostic déclarent des permissions de lecture. Les workflows de preuves Component Lab et R2-B2 disposent de `contents: write` pour leurs commits de résultats ; le workflow historique ARCH-G3 déclare également cette permission. Pas de déclencheur `pull_request_target` ou `workflow_run` trouvé dans les fichiers examinés. Les anciens commentaires parlant de runners « gratuits (dépôt public) » ne décrivent plus la visibilité actuelle ; quota et facturation privés non vérifiés.

## Résultats du dernier code produit

Tous ces résultats portent sur **f2ebe47**, pas sur la version construite par le propriétaire.

| Contrôle | Campagne | Résultat observé |
|---|---|---|
| Production macOS | [383 / 47679310267](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310267) | **Échec de la barrière** : `ROB-ASYNC`. Compilation, tests du script local, manuel et RealtimeSanitizer réussis ; la chaîne complète n’est pas validée. |
| Wrapper et GC-01 | [180 / 47679310299](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310299) | **Échec** : barrière wrapper refusée et dépassements GC-01. Preuves commitées. |
| Fidélité native ciblée | [3 / 47679310433](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310433) | Workflow réussi ; comparaison de 18 images, relevé JSON identique, HUD 8/8 et R2-T 10/10 PASS. |
| Component Lab historique | [152 / 47679310268](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310268) | Réussi ; portée distincte du produit complet. |
| Diagnostic de rendu | [9 / 47679310225](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47679310225) | Exécution réussie ; gain variable, aucun verdict GC-01 fourni par ce diagnostic. |

### Blocage ROB-ASYNC

Le [journal de production extrait](da05-preuves/audit-github-20261206/production-extrait.txt) indique **un écart sur 46 vérifications** : `(b) menu NEXUS : pompe`. Le témoin général initial passe, quatre menus ont été ouverts puis fermés sans écriture et les contrôles de destruction/concurrence n’ajoutent pas d’écart. Le témoin posté après fermeture du menu NEXUS n’est pas traité dans les 2 secondes attendues par `pumpUntilSentinel` (`tests/wrapper/R2FTests.cpp`).

Le même type d’écart était déjà consigné au run 171. Cela ne démontre ni une régression causée par la dernière optimisation ni un simple aléa à ignorer. **Cause à reproduire et à isoler sur macOS avant correction.** Aucun délai, seuil, oracle ou fichier `known_failures` modifié ; aucune relance destinée à effacer le résultat.

### GC-01 du code intégré

[Verdicts bruts du run 180](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/macos/run180-f2ebe47/gc01-verdicts.txt) et [barrière wrapper](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/run180-f2ebe47/barrier.txt).

| Critère | Résultat |
|---|---|
| GS-01, rendu complet | Échec, ×3,874 |
| GS-02, rafraîchissement comparatif | Échec, ×2,366 |
| GS-03, invalidations au repos | PASS, aucune invalidation |
| GS-04 / GS-07, audio | Non concluants |
| GS-05, surcoût mémoire | Échec, 232,344 Mio contre 92,922 Mio, ×2,500 |
| GS-06, interactions comparatives | Échec, ×2,975 |

Il s’agit d’une VM comparative, non de la cible M3 physique. Les écarts entre campagnes sur des VM différentes ne mesurent pas causalement l’effet de la correction. Ces seuils refusés ne démontrent pas à eux seuls une impossibilité d’utilisation sur le Mac Studio.

### Fidélité et diagnostic ciblés

Les [18 comparaisons](da05-preuves/audit-github-20261206/fidelite-comparaison.csv) donnent un écart maximal de 3/255, avec neuf images aux zooms 75/125/150 % strictement identiques. Les [18 témoins répétés](da05-preuves/audit-github-20261206/fidelite-temoins.csv) sont strictement identiques. Les [tests ciblés](da05-preuves/audit-github-20261206/fidelite-tests.txt) confirment 30 afficheurs HUD comparés, 2 301 430 pixels opaques, zéro écart. Le comparateur produit des mesures descriptives ; son succès ne remplace pas une validation artistique du propriétaire ni la barrière complète.

Le diagnostic du code intégré reprend trois séries avec témoins avant/après, même binaire instrumenté et branche graphique activée/désactivée. Médianes de rendu PERFORMANCE à 100 % :

| Série | Témoin avant, ms | Correction, ms | Témoin après, ms | Surcoût RSS avant / correction / après, Mio |
|---|---:|---:|---:|---|
| 1 | 137,160 | 96,817 | 119,321 | 212,109 / 233,000 / 246,500 |
| 2 | 113,880 | 108,877 | 106,520 | 228,656 / 232,531 / 225,203 |
| 3 | 108,330 | 105,955 | 111,479 | 237,969 / 233,016 / 223,062 |

La correction est plus rapide que les deux témoins dans les séries 1 et 3 (18,9 % et 2,2 % face au meilleur témoin), entre les témoins dans la série 2. La faible différence de la troisième série ne permet pas de promettre un gain reproductible. Les premiers rendus à 100 % ne sont meilleurs que dans la première série. Aucun gain mémoire reproductible. [Extrait des mesures](da05-preuves/audit-github-20261206/diagnostic-extrait.txt) et [459 lignes de synthèse](da05-preuves/audit-github-20261206/diagnostic-synthese.csv), reconstituées à trois décimales depuis le journal ; les mesures brutes restent dans l’artefact GitHub. Ne pas généraliser les gains du prototype précédent au produit actuel.

## Mac Studio : livraison réellement disponible

Le journal transmis par le propriétaire confirme la construction privée de **18a580166c5168360a562af922ae0f00b7f0dd3e**, version **0.5.0-b263401846**, le 6 décembre 2026 sur M4 Max / macOS 26.5.2 : **barrière PASS (546 critères PASS, 9 échecs connus), pluginval 1.0.4 rigueur 10 PASS**, charge utile de l’installateur identique au bundle validé. Ce résultat porte sur la version avant l’optimisation f2ebe47. Aucun binaire ajouté au dépôt.

L’installateur est prêt sur le Mac ; son installation et l’essai dans Reason ne sont pas encore confirmés. Voir la [procédure d’essai actualisée](DA-05-ESSAI-USAGE-MAC-STUDIO.md). Il n’est pas nécessaire de reconstruire cette livraison pour un premier essai.

## Mise à jour et suite

Cette livraison documentaire ajoute un point d’entrée à la racine de la branche de développement, actualise le rapport DA-05, les instructions de reprise et la procédure Mac Studio, et conserve les derniers résultats avec leur provenance. Les anciennes études restent identifiées comme historiques. Deux liens du suivi général pointaient vers des fichiers ART-DIRECTION absents de l’arbre : leurs chemins sont conservés comme références historiques, avec un renvoi vers la direction actuelle, sans inventer ni recréer les documents manquants. Le produit, les tests et les workflows ne sont pas modifiés par cet audit ; les échecs de f2ebe47 demeurent visibles et ouverts. Le commit documentaire utilise le marqueur de saut de CI pour éviter une compilation identique : il ne qualifie pas le code et ne remplace aucune campagne en échec.

Priorités : isoler ROB-ASYNC sur macOS ; recueillir l’essai d’usage de la livraison déjà construite ; poursuivre la qualification des performances et la recette physique requise. **DA-05 reste ouvert, DA-06 non engagé.** Aucune décision artistique ou technique supplémentaire n’est attribuée au propriétaire.

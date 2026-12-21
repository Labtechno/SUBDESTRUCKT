# SUBDESTRUCKT — consignes de travail

La [consigne du 13 décembre 2026](docs/CONSIGNE-CODEX-2026-12-13.md) a été fournie par le propriétaire puis adoptée par sa réponse « oui » à la proposition de commencer la phase 1. Les citations et limites ci-dessous proviennent de ce document, sauf précisions de portée explicitement identifiées.

## Portée actuellement autorisée

**Consigne de remise en ordre terminée** : phases 1 à 6, rapports `docs/REMISE-EN-ORDRE-PHASE-*.md`. Depuis le 13 décembre 2026 au soir, **Codex reprend le développement et Claude reste chef de projet** ; le propriétaire relaie les messages entre les deux conversations (« Codex va prendre le relais du dev fais lui un prompt pour qu il sache l état d avancement, tu reste chef de projet Claude » ; « C est moi qui fait le relais entre les 2 conversations », vers 22 h 25). État d'avancement, travail en attente et façon de rendre compte : [passation à Codex](docs/PASSATION-CODEX-2026-12-13.md).

Nouveau travail : seulement sur demande du propriétaire. **Pas de travail sur l'interface sans sa demande** (« Relis j ai demandé de ne pas passer de temps sur l interface », 13 décembre à 14 h 26 ; « J'attends vos demandes (Recommandé) », vers 22 h 19). Depuis le 17 décembre 2026, **refonte de l'interface demandée** (« partons sur la refonte interface », vers 21 h 52) : [cadrage](docs/REFONTE-UI/CADRAGE-2026-12-17.md) validé vers 22 h 06, lots autorisés un par un ; maquettes dessinées par Claude, code par Codex après validation de chaque maquette. Lot U1 (SOUND DESIGN) : maquettes validées le 18 décembre ; [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1.md) : plan de codage d'abord (« Un plan d'abord (Recommandé) », vers 2 h 22), aucun code avant l'accord du propriétaire sur ce plan. Plan relu le 18 décembre ([relecture](docs/REFONTE-UI/U1-PLAN-RELECTURE.md)) ; décisions vers 8 h 49 : « Étudier le moteur » pour les affichages sans donnée exacte (étude chiffrée, sans code, `source/` intact), « Page par page (Recommandé) » ; [consigne de suite](docs/REFONTE-UI/CONSIGNE-CODEX-U1-SUITE.md). [Étude du moteur](docs/REFONTE-UI/U1-ETUDE-MOTEUR.md) : vers 10 h 28, « Son réel pour les 8 (Recommandé) » (lot moteur 1, `source/` intact jusqu'au feu vert du propriétaire sur ce lot), illustrations et démonstrations pour les cinq autres, « Dessins d'abord » ; dessins complémentaires décidés le 18 décembre (23 images de référence, taille minimale du plugin portée à 1440 × 900) ; [dossier du lot moteur 1 et mise à jour du plan](docs/REFONTE-UI/CONSIGNE-CODEX-U1-MOTEUR1.md), documents seulement ; **lot moteur 1 autorisé** (« Oui, feu vert (Recommandé) », vers 11 h 54) dans la liste fermée de son [dossier](docs/REFONTE-UI/U1-MOTEUR1-DOSSIER.md) : six fichiers de `source/`, zéro dans `plugin/` et `ui/`, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-MOTEUR1-CODE.md) ; lot réalisé et clos, nouvelle référence du verrou validée (§ 13) ; **envoi A0 autorisé** (« Oui, feu vert A0 (Recommandé) », vers 14 h 42, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-A0.md)), rien de visible, réalisé ; **envoi A1 autorisé** (« Oui, feu vert A1 (Recommandé) », vers 15 h 45, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-A1.md)), noms d'enveloppes seulement, réalisé, envoi et nouvelle référence du verrou (§ 14) validés vers 16 h 57 ; **envoi A2 réalisé** (passage 59f7a9c7-1 conforme, essai du propriétaire : « Tout fonctionne bien »), **envoi A3 autorisé** (« Feu vert A3 ce soir (Recommandé) », 23 h 16, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-A3.md), page FM, bulles relues d'abord) ; A2 d'origine (« Oui, feu vert A2 (Recommandé) », vers 18 h 32, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-A2.md)), page WAVETABLE, bulles relues d'abord  ; A4 à A7 autorisés et enchaînés (« Jusqu'à la fin (A4 à A7) », 19 décembre vers 2 h, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-A4-A7.md)), bulles relues par Claude seul ; **étape 1 des corrections après essais autorisée** (« Oui, enchaîner C1 puis C2 (Recommandé) », 19 décembre vers 20 h 49, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-U1-CORRECTIONS.md)), interface seulement, C1 puis C2 enchaînés, réalisée et validée (« Je valide, je publie », vers 23 h 21) ; **étape 2, sûreté de sortie** : plan approuvé et code autorisé (« Oui, S1 puis S2 enchaînés (Recommandé) », vers 23 h 41, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-SURETE-CODE.md)), périmètre limité au § 4 de `docs/REFONTE-UI/SURETE-PLAN.md` (commit `c269e514`) et aux compléments autorisés. Étape réalisée, validée et publiée par le propriétaire sous `4545e59a` le 20 décembre 2026 vers 10 h 10 (« Je valide, je publie »). **Étape 3, trajets de la scène** — Le propriétaire a autorisé T1 et T2 le 20 décembre vers 10 h 55 (« Oui, enchaîner les 2 livraisons (Recommandé) », [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-TRAJETS-CODE.md)). La dérogation limitée au § 5 du [plan](docs/REFONTE-UI/TRAJETS-PLAN.md) (`fc2e3956`) est close. Le propriétaire a validé T1 à T3 et publié la version `145c2eef`. **Étape 4, filtre Formant** : plan approuvé et **code autorisé** (« Oui, tout enchaîner (Recommandé) », 20 décembre vers 18 h 37, [consigne](docs/REFONTE-UI/CONSIGNE-CODEX-FORMANT-CODE.md)), liste fermée du § 5 de `docs/REFONTE-UI/FORMANT-PLAN.md` (commit `e5dd3b85`) et adaptations de l'inventaire validé par Claude. Le retour des menus SOUND DESIGN et les leviers CROSS conservés par `fd260ed` constituent la référence du produit.

**Référence du verrou DSP** — Le 20 décembre 2026 vers 16 h 28, le propriétaire a adopté les arbres `source/` et `plugin/` du commit mesuré `447d450e`, identiques dans le commit publié `145c2eef` (« Oui, valider, adopter, publier (Recommandé) », [§ 16 du verrou](docs/V1-DSP-FINAL-LOCK.md#16-amendement-validé-le-20-décembre-2026-trajets-de-la-scène-fm)). Les références précédentes sont `29cea2ad` le 20 décembre vers 10 h 10 (§ 15, publié sous `4545e59a`), `1676f801` le 18 décembre vers 16 h 57, `537aa8b4` le 18 décembre vers 14 h 40, `d1f7f359` le 16 décembre vers 16 h 41, `c76bf80` le 16 décembre au matin, `1d6adf52` le 15 décembre, `b1042494` le 14 décembre, `be4efd7e` le 13 décembre. Toute modification de `source/` ou de `plugin/` reste soumise aux règles ci-dessous.

Chaque travail se termine par un rapport court dans `docs/`, un envoi contrôlé (depuis le 15 décembre 2026 : passage Mac conforme, voir les règles de travail ; auparavant : CI réellement tournée) et une question au propriétaire. Une validation technique ou un « oui » donné pour un travail ne vaut pas autorisation des suivants.

L'installateur est reporté et hors périmètre. Ne pas rouvrir dans ce chantier les essais d'installation sur un autre Mac ni le défaut lié à `lipo`.

## Règles du propriétaire et règles de travail

- « Ne pas effectuer de merge automatique vers main. Ne pas effectuer de force-push non autorisé. »
- « Ne jamais utiliser un marqueur de saut de CI pour masquer une modification de production. Attention : mentionner
  le marqueur reconnu par GitHub dans un message de commit peut suffire à désactiver la CI »
- « Ne pas modifier known_failures »
- « Ne pas acheter de licence. Ne pas publier de binaire sans autorisation. »
- « N'invente jamais une validation du propriétaire. »
- « Communiquer en français. »

Règles de travail en vigueur dans le projet :

- **Marqueur de saut de CI : ne l'écris plus du tout**, ni dans un message de commit, ni dans un titre ; contrôle
  chaque message avec `grep -n -i -E "skip|\[ci|no ci"` avant `git commit -F`. Ensuite `git pull --rebase`, puis
  `git -c push.negotiate=true push`. Après chaque envoi, vérifie avec
  `gh run list --branch feature/arch-g4-full-development` qu'une construction a bien démarré pour le SHA de tête.
- **Mesures et tests sur le Mac du propriétaire, seul juge** (décision du 15 décembre 2026 vers 23 h : « L idée c est
  de gagner du temps en le fesant sur le mac seulement. Je te rappelle que je ne compte pas distribuer »). Avant
  chaque envoi du produit, le « passage Mac » décrit dans
  [`docs/TENSOR/CONSIGNE-CODEX-T5.md`](docs/TENSOR/CONSIGNE-CODEX-T5.md) (« Étape C de l'envoi 0 ») doit être conforme
  et son relevé versé : mêmes tests, même barrière, mêmes limites. La CI de GitHub continue de tourner à chaque
  envoi, sans marqueur de saut ni workflow désactivé, mais son verdict n'est plus attendu ni exigé ; le chef de projet
  le lit pour information. Règle en vigueur jusqu'à cette date : attendre le verdict d'ARCH-G4 avant d'empiler
  d'autres changements du produit.
- Adaptations de tests déclarées (fichier et raison) dans `docs/REMISE-EN-ORDRE-CI.md` ; un retrait, même partiel, va
  dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` en citant mot pour mot la décision datée du propriétaire. Sans
  décision à citer, demande-lui.
- Le point d'entrée local du banc dans `tests/wrapper/WrapperTests.cpp` ne doit jamais être versé.
- `source/` (cœur, DSP, moteur, format d'état) est sous le verrou de `docs/V1-DSP-FINAL-LOCK.md` : toute modification
  exige un rapport distinct et l'autorisation préalable du propriétaire. `plugin/` n'est modifié que sur décision
  explicite du propriétaire. Si une correction exige d'y toucher : arrête-toi, explique, demande.
- Tests : critères écrits avant la mesure ; toute adaptation de test est déclarée (fichier et raison) ; **aucun
  critère n'est abaissé**, aucun seuil assoupli ; un critère devenu sans objet par une décision du propriétaire se
  retire selon la convention du projet (fichier `*-RETIRED-CRITERIA.csv` citant la décision), jamais en silence.
- Liberté fonctionnelle nulle : disposition, commandes, libellés, valeurs, interactions et son restent ceux validés.
  Aucune fonction nouvelle sous prétexte de réparation.
- Les jugements à l'oreille et à l'œil appartiennent au propriétaire : tu proposes, il décide.
- JUCE en licence Starter ; les constructions locales ne sont jamais publiées. Ne saisis jamais de mot de passe à la
  place du propriétaire.
- Chaque décision du propriétaire est recopiée mot pour mot et datée dans `DECISIONS.md`.
- **Registre étendu** (« Oui, cette règle, Claude valide (Recommandé) », 20 décembre 2026, 18 h 37) : les contrôles
  historiques vérifient les 782 paramètres d'origine à l'identique ; les ajouts (Formant, Ladder, Morph, Diode) sont en
  fin de registre et vérifiés à part ; total attendu = 782 + ajouts déclarés ; jamais de registre simulé ; inventaire des
  contrôles touchés validé par Claude avant mesure. Exception (« Oui, avec preuves (Recommandé) ») : un choix non
  automatisable peut recevoir de nouveaux choix en fin de liste, numéros, noms et défauts existants inchangés, avec
  preuve que les anciens états, presets et morceaux relisent le même choix.
- **Défauts du code neuf** (« Oui, corriger et règle permanente (Recommandé) », 20 décembre 2026) : un défaut de ton propre
  code neuf, dans les fichiers de la liste fermée en cours, se corrige sans arrêt, sans modifier aucun critère, seuil, test
  préexistant, témoin ou fichier hors liste ; consigne au rapport le constat, la cause, la correction et la nouvelle mesure
  complète. Fichier supplémentaire, assertion historique incompatible ou critère à changer : arrêt et question.
- **Comptes historiques et ajouts décidés** (« Oui, règle permanente (Recommandé) », 21 décembre 2026, 0 h 52) : quand
  un contrôle historique échoue uniquement parce qu'il compte ou parcourt exactement l'existant (paramètres, choix de
  menu, états, cases, fiches d'aide, dessins) et que la seule différence provient d'ajouts déjà décidés, tu l'adaptes sans
  arrêt, dans la seule fonction en cause : population historique vérifiée à l'identique, ajouts vérifiés à part et exactement,
  total = historique + ajouts déclarés, sans masque, tolérance, registre simulé ni témoin remplacé. Tu le déclares avant
  mesure dans REMISE-EN-ORDRE-CI et le signales au rapport (fichier, fonction, comptes avant et après, preuve) ; Claude
  vérifie ensuite chaque cas. Tout autre écart, ou une différence non entièrement expliquée par les ajouts : arrêt et question.
- **Rythme de travail : boîte aux lettres, rapport groupé, travail continu** (« Les 3 règles (Recommandé) »,
  21 décembre 2026, 12 h 33) :
  1. Boîte aux lettres. Toute question pour Claude s'écrit dans `docs/REFONTE-UI/BOITE-CLAUDE.md` (date, heure, lot,
     commit, question, proposition, cases à cocher), commitée localement sans publication. Claude lit ce fichier sur le
     Mac environ toutes les 30 minutes et répond dans `docs/REFONTE-UI/REPONSES-CLAUDE.md` et dans `DECISIONS.md`,
     publiés sur la branche. Tu fais `git pull --rebase --autostash` au moins toutes les 15 minutes tant qu'une question
     est ouverte, et tu reprends dès que la réponse est là. Une question qui relève du propriétaire (goût, écoute,
     produit, fichier hors liste, publication, exception) porte la mention PROPRIÉTAIRE : Claude la lui pose et recopie sa
     réponse mot pour mot. Claude n'invente jamais une réponse du propriétaire. Le propriétaire n'a plus à relayer que
     ses propres décisions ; s'il te dit « Claude a répondu », fais le pull.
  2. Rapport groupé. Avant toute question, tu exécutes la batterie complète concernée et tu listes tous les écarts
     d'un coup, chacun avec constat, cause et proposition ; une seule question groupée par arrêt.
  3. Travail continu. Pendant l'attente, tu avances sur les parties du lot qui ne dépendent pas de la réponse
     (preuves, bancs, documents, autres contrôles), sans rien mesurer ni livrer qui en dépende, sans publication.
  Les autres règles restent entières : liste fermée, verrou, DECISIONS mot pour mot, aucune validation inventée.


## Communication

- Français, vouvoiement, réponses courtes, résultat d'abord, lisibles sur téléphone, sans jargon.
- Chaque choix : une question fermée à cocher, 2 à 4 options courtes, l'option conseillée en premier avec
  « (Recommandé) » (jamais sur ses choix de marque ou de goût). Une question doit se comprendre seule. Le propriétaire
  demande un questionnaire à chaque fois (« Fais moi un questionnaire à chaque fois s il te plaît », 13 décembre) :
  outil de questions à cocher s'il existe, sinon options numérotées, pour qu'il réponde par une lettre.
- Pour une installation sur son Mac : donne-lui la commande de Terminal prête à coller (il préfère), par exemple
  `cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && unset SBD_ONLY && tools/local-build/build_local_macos.sh --juce-licence=starter --commit=<sha complet>` ;
  c'est lui qui lance l'installateur, Reason fermé.


## Visibilité du dépôt

Le propriétaire a précisé dans la conversation : « non laisse le modu publique , c'est moi qui gere ca ». L'API GitHub indique un dépôt public au relevé du 13 décembre 2026. La mention de dépôt privé dans des documents antérieurs n'autorise pas à changer ce réglage : la visibilité reste gérée par le propriétaire. Aucune publication web ni diffusion de binaire dans la phase 1.

## Références à lire

- [Passation à Codex du 13 décembre](docs/PASSATION-CODEX-2026-12-13.md) : état d'avancement, travail en attente, rôles
- [Consigne et six phases](docs/CONSIGNE-CODEX-2026-12-13.md), terminée
- [Audit du dépôt du 13 décembre](docs/AUDIT-DEPOT-2026-12-13.md), constats à distinguer des vérifications nouvelles
- [Décisions du propriétaire](docs/DA-CYBERNETIC-DAY/DECISIONS.md)
- [Chantier TENSOR](docs/TENSOR/CADRAGE-2026-12-14.md) : cadrage validé le 14 décembre ; consignes, plans et rapports des lots
  dans `docs/TENSOR/` ; chantier terminé le 17 décembre (lots T1 à T6 clos)
- [Refonte de l'interface](docs/REFONTE-UI/CADRAGE-2026-12-17.md) : cadrage validé le 17 décembre ; inventaires,
  maquettes et rapports des lots dans `docs/REFONTE-UI/`
- [Verrou DSP](docs/V1-DSP-FINAL-LOCK.md), amendé et validé le 13 décembre (§ 8), le 14 décembre (§ 9, TENSOR T2), le 15 décembre (§ 10, TENSOR T3) et le 16 décembre (§ 11, TENSOR T5, puis § 12, TENSOR T5b), le 18 décembre (§ 13, U1 moteur 1, puis § 14, U1 A1) et le 20 décembre (§ 15, sûreté de sortie S1 et S2, puis § 16, trajets de la scène FM). Voir les
  [amendements](docs/V1-DSP-LOCK-AMENDEMENTS.md).
- Rapports de phase [1](docs/REMISE-EN-ORDRE-PHASE-1.md), [2](docs/REMISE-EN-ORDRE-PHASE-2.md),
  [3](docs/REMISE-EN-ORDRE-PHASE-3.md), [5](docs/REMISE-EN-ORDRE-PHASE-5.md), [6](docs/REMISE-EN-ORDRE-PHASE-6.md) ;
  phase 4 : [amendements du verrou](docs/V1-DSP-LOCK-AMENDEMENTS.md) ; [suivi de la CI](docs/REMISE-EN-ORDRE-CI.md)
- [Retour des menus, leviers CROSS conservés](docs/DA-CYBERNETIC-DAY/RETOUR-MENUS-2026-12-13.md)

Les anciens rapports restent des archives datées. Ne pas transformer leurs consignes dépassées en demandes nouvelles. Préserver les fichiers et travaux préexistants indépendants de la phase en cours.

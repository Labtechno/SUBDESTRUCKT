# SUBDESTRUCKT — consignes de travail

La [consigne du 13 décembre 2026](docs/CONSIGNE-CODEX-2026-12-13.md) a été fournie par le propriétaire puis adoptée par sa réponse « oui » à la proposition de commencer la phase 1. Les citations et limites ci-dessous proviennent de ce document, sauf précisions de portée explicitement identifiées.

## Portée actuellement autorisée

**Phase 3 en cours, conduite par Claude** (décisions du 13 décembre dans `DECISIONS.md`) : retrouver une CI verte. Les phases 1 et 2 sont terminées ([rapport de phase 1](docs/REMISE-EN-ORDRE-PHASE-1.md), [rapport de phase 2](docs/REMISE-EN-ORDRE-PHASE-2.md)). Le retour des menus SOUND DESIGN et les leviers CROSS conservés par `fd260ed` constituent la référence du produit. Toute modification de `source/` ou de `plugin/` reste soumise aux règles ci-dessous.

Chaque phase se termine par un rapport court dans `docs/`, un envoi dont la CI a réellement tourné et une question au propriétaire. **Ne passe pas à la phase suivante sans son accord.** Une validation technique ou un « oui » donné pour une phase ne vaut pas autorisation des suivantes.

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

- **Marqueur de saut de CI : ne l'écris plus du tout**, ni dans un message de commit, ni dans un titre. Après chaque
  envoi, vérifie avec `gh run list --branch feature/arch-g4-full-development` qu'une construction a bien démarré pour
  le SHA de tête, et attends son verdict avant d'empiler d'autres changements du produit.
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


## Communication

- Français, vouvoiement, réponses courtes, résultat d'abord, lisibles sur téléphone, sans jargon.
- Chaque choix : une question fermée à cocher, 2 à 4 options courtes, l'option conseillée en premier avec
  « (Recommandé) » (jamais sur ses choix de marque ou de goût). Une question doit se comprendre seule.
- Pour une installation sur son Mac : donne-lui la commande de Terminal prête à coller (il préfère), par exemple
  `cd ~/DEV/SUBDESTRUCKT && git pull -q --ff-only && unset SBD_ONLY && tools/local-build/build_local_macos.sh --juce-licence=starter --commit=<sha complet>` ;
  c'est lui qui lance l'installateur, Reason fermé.


## Visibilité du dépôt

Le propriétaire a précisé dans la conversation : « non laisse le modu publique , c'est moi qui gere ca ». L'API GitHub indique un dépôt public au relevé du 13 décembre 2026. La mention de dépôt privé dans des documents antérieurs n'autorise pas à changer ce réglage : la visibilité reste gérée par le propriétaire. Aucune publication web ni diffusion de binaire dans la phase 1.

## Références à lire

- [Consigne et six phases](docs/CONSIGNE-CODEX-2026-12-13.md)
- [Audit du dépôt du 13 décembre](docs/AUDIT-DEPOT-2026-12-13.md), constats à distinguer des vérifications nouvelles
- [Décisions du propriétaire](docs/DA-CYBERNETIC-DAY/DECISIONS.md)
- [Verrou DSP](docs/V1-DSP-FINAL-LOCK.md), non amendé par cette remise en ordre documentaire
- [Rapport de phase 1](docs/REMISE-EN-ORDRE-PHASE-1.md) et [rapport de phase 2](docs/REMISE-EN-ORDRE-PHASE-2.md)
- [Retour des menus, leviers CROSS conservés](docs/DA-CYBERNETIC-DAY/RETOUR-MENUS-2026-12-13.md)

Les anciens rapports restent des archives datées. Ne pas transformer leurs consignes dépassées en demandes nouvelles. Préserver les fichiers et travaux préexistants indépendants de la phase en cours.

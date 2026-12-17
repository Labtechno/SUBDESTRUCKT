# Consigne pour Codex — TENSOR, lot T6 : recette dans Reason

*Rédigée par le chef de projet le 17 décembre 2026 vers 21 h 10.*

## Situation

- Essai privé du commit `d1f7f359` (référence du verrou, § 12), construit le 16 décembre : dossier
  `~/DEV/SUBDESTRUCKT/local-build/essai-d1f7f35-65cswH`, version 0.5.0-b263501646, binaire VST3
  `a421b519244da54a11e5ab30cad5417dee7164856a026d266e489ef49b6713ca`. Le propriétaire l'a installé.
- Le propriétaire a fait ses propres essais dans Reason et les juge bons. Il demande que Codex fasse la recette de
  [T6-RECETTE.md](T6-RECETTE.md) et répondra à un questionnaire pour les contrôles à l'oreille. Message recopié mot
  pour mot dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) (17 décembre vers 21 h 06).

## Message à coller dans Codex

```text
Demande du propriétaire du 17 décembre vers 21 h 06 : fais la recette T6 dans
Reason (docs/TENSOR/T6-RECETTE.md, points 1 à 10). Pour les contrôles à
l'oreille, pose-lui un questionnaire à cocher. Aucune modification du produit.

Fais git pull, puis lis docs/TENSOR/CONSIGNE-CODEX-T6.md et la fin de
docs/DA-CYBERNETIC-DAY/DECISIONS.md. Applique-les à la lettre et termine par
le bloc « RAPPORT POUR CLAUDE ».
```

## Règles

1. **Moyens.** Utilise seulement un moyen dont tu disposes déjà pour voir et manipuler l'interface de Reason. Aucun
   logiciel installé, aucune autorisation système ni réglage de sécurité modifiés, aucun mot de passe saisi. Si tu
   n'as pas de tel moyen : arrêt immédiat et rapport (points faisables, points impossibles), sans contournement.
2. **Version.** Avant tout geste, vérifie que le VST3 installé dans `/Library/Audio/Plug-Ins/VST3/` a le SHA-256
   ci-dessus. Sinon : arrêt et rapport.
3. **Morceau d'essai.** Un seul morceau neuf, enregistré dans `~/DEV/SUBDESTRUCKT-T6/`, hors du dépôt. N'ouvre,
   ne modifie et n'enregistre aucun morceau ni réglage du propriétaire, préférences de Reason comprises. À la fin,
   ferme Reason sans rien enregistrer d'autre.
4. **Arrêts de sécurité.** Si Reason demande une connexion, un mot de passe, une autorisation, une mise à jour ou un
   achat : arrêt, rien saisi ni accepté. Ne clique sur aucun lien.
5. **Son.** Préviens le propriétaire avant toute lecture audible et garde un volume modéré. Les contrôles à l'oreille
   (points 5 et 6, et tout autre jugement du son) passent par un questionnaire à cocher posé au propriétaire :
   2 à 4 options courtes, une question qui se comprend seule, aucune option « (Recommandé) » sur un jugement d'écoute.
   S'il n'est pas devant l'ordinateur, exporte depuis Reason un court extrait WAV de chaque situation et fournis-le
   avec la question. Recopie ses réponses mot pour mot et datées dans le rapport.
6. **Preuves.** Pour chaque point : geste fait, résultat observé, verdict (conforme, non conforme, ou non fait et
   pourquoi), et une capture ciblée de la seule zone vérifiée, sans autre contenu privé. Captures dans
   `docs/TENSOR/T6-CAPTURES/`. Ne présente jamais un résultat obtenu hors de Reason comme un résultat de Reason.
7. **Aucune modification** de `source/`, `plugin/`, `ui/`, des tests ou des outils. Un défaut constaté se décrit
   précisément (étapes, attendu, observé, capture), sans correction : la suite revient au propriétaire (verrou
   `d1f7f359`).
8. **Rapport.** Remplis la section « Journal » de `T6-RECETTE.md`, en y reprenant les essais du propriétaire, écris
   `docs/TENSOR/T6-RAPPORT.md`, publie seulement ces documents et les captures (message de commit contrôlé, sans
   marqueur de saut), puis termine par le bloc « RAPPORT POUR CLAUDE ».

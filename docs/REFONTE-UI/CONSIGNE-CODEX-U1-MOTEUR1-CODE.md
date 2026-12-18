# Refonte de l'interface — lot U1 : réalisation du lot moteur 1, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 11 h 54. Décision du propriétaire recopiée mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md) : « Oui, feu vert (Recommandé) ».

## Ce qui est autorisé

- **Le seul lot moteur 1**, tel que décrit dans ton [dossier](U1-MOTEUR1-DOSSIER.md) (`6d5b96cc`) : les huit observations
  W6, Z3, X4, P3, L4, R2, R4, R6, dans la **liste fermée** du § 1 (six fichiers de `source/`), zéro fichier dans `plugin/`
  et `ui/`, les bancs nouveaux du § 4 sous `tests/u1-moteur1/`.
- L'ordre du § 5 : **P3 d'abord**, puis X4 et R6, W6 et Z3, L4, R2 et R4.
- L'envoi du produit sur `feature/arch-g4-full-development`, **seulement après les deux preuves** du dossier sur le même
  SHA (banc autonome à seize résultats conformes, puis passage Mac complet conforme), avec le rapport distinct
  `U1-MOTEUR1-RAPPORT.md` et ses preuves textuelles.

## Ce qui ne l'est pas

- Aucune page de U1 (envois A0 à A7), aucun écran, aucun changement de `ui/`.
- Aucun déplacement du verrou : le § 13 reste une **proposition** dans le rapport ; le propriétaire le validera à part.
- Aucun autre fichier ou fonction que la liste fermée ; aucun critère, seuil ou budget de reprise modifié ;
  `tests/expected_results.txt`, `tests/known_failures.txt`, outils, workflow et bancs historiques intacts.

## Arrêts (ceux du dossier, § 5)

Écris les seize critères et les témoins **avant** la première prise. Arrête-toi et fais un rapport court, sans contourner,
sur : un seul bit différent face à `d1f7f359` ; un besoin de toucher un autre fichier, `plugin/` ou une limite ; une
mesure de charge non conforme ou non concluante après la procédure prévue ; une preuve non démontrée. Ne quitte pas P3
sans preuve de son identité, de ses retards et de sa charge.

## Rendre compte

- Après P3 : rapport d'étape court (bloc « RAPPORT POUR CLAUDE »), même si tout va bien, avant de continuer.
- À la fin : SHA, seize verdicts avec dénominateurs, charge par scénario (médiane et 95e centile), mémoire, registre du
  passage Mac, ce qui reste à décider. Le propriétaire ne lit pas le jargon : une phrase simple en tête du rapport.

Règles d'[AGENTS.md](../../AGENTS.md), sans les assouplir : contrôle du message de commit (`grep -n -i -E "skip|\[ci|no ci"`),
pas de marqueur de saut de CI, pas d'envoi forcé, rien vers `main`, identité de commit de `586b6184`, aucune validation
inventée.

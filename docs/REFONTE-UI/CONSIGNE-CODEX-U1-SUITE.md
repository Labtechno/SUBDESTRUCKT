# Refonte de l'interface — lot U1 : suite du plan, consigne pour Codex

Rédigée par Claude, chef de projet, le 18 décembre 2026 vers 8 h 50, après [relecture du plan](U1-PLAN-RELECTURE.md).
Décisions du propriétaire recopiées mot pour mot dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Décisions du propriétaire du 18 décembre

| Sujet | Réponse du propriétaire | Conséquence |
|---|---|---|
| Planches des modules les plus fournis de PROCESS | « Oui, valider » (vers 8 h 23) | 20 images de référence, règle SUITE pour les trois chaînes, « MORE · {type} » à l'écran ; Q2b close |
| Envoi du plan sur la branche | « Oui, il l'envoie (Recommandé) » (vers 8 h 49) | Envoi autorisé pour le plan et ses sept annexes, documents seulement |
| 13 affichages sans donnée exacte | « Étudier le moteur » (vers 8 h 49) | Étude chiffrée, sans code ; aucune autorisation de modifier `source/` à ce stade |
| Rythme des envois | « Page par page (Recommandé) » (vers 8 h 49) | Découpage A du plan, huit envois ; ce choix ne vaut pas feu vert pour coder |

L'option choisie pour les affichages était décrite ainsi au propriétaire : « Son réel à l'écran, mais chantier à part
sur le moteur : Codex chiffre d'abord, c'est plus long. »

## Travail demandé : documents seulement, aucun code

### 1. Envoyer le plan

`git pull --rebase` (la branche a reçu des documents de Claude depuis `62238a5f`), puis envoi de `63055a6c` rebasé, sur
`feature/arch-g4-full-development`. Rien d'autre dans cet envoi. Règles habituelles : contrôle du message de commit, pas
d'envoi forcé, vérification qu'une construction a démarré pour la tête. L'accord du propriétaire porte sur ce plan et ses
annexes ; pour tout autre envoi, redemande-lui.

### 2. Étude du moteur : `docs/REFONTE-UI/U1-ETUDE-MOTEUR.md`

Objet : dire ce qu'il faudrait changer dans le moteur pour que les treize affichages « c » de
[AFFICHAGES](U1-PLAN/AFFICHAGES.md) montrent la donnée exacte, et ce que cela coûte. **C'est une étude : aucun code,
aucun prototype versé, `source/` et `plugin/` intacts.** Le propriétaire décidera ensuite, cas par cas ou par groupe.

Pour chacun des treize cas (W6, Z3, Z5, T2, X2, X4, P3, E4, L4, R2, R4, R6, M4) :

1. **Ce que l'écran montrerait exactement**, en une phrase sans jargon, et le point de mesure dans le trajet du son.
2. **Ce que le moteur devrait publier** : valeurs par bloc, anneaux de signal, ou second calcul du son. Fichiers et
   fonctions de `source/` concernés ; `plugin/` touché ou non.
3. **Ce qui s'ajoute sur le fil audio** : écritures par bloc ou par échantillon, mémoire préallouée, à la demande
   (onglet visible seulement) ou en permanence ; coût quand l'écran est fermé.
4. **Garanties et preuves** : son identique au bit près à `d1f7f359`, format d'état et 782 paramètres inchangés, ni
   allocation ni verrou sur le fil audio, seuils de charge inchangés ; contrôles à écrire avant la mesure.
5. **Classe** : léger (quelques valeurs publiées par bloc), moyen (prises de signal à la demande), lourd (second calcul
   du son, par exemple une version « sans » pour X2 ou M4), ou impossible. Dire pourquoi.
6. **Durée** en heures, passages Mac compris.
7. **En regard, l'aperçu calculé par l'interface** pour ce même cas : copies privées des classes publiques du moteur,
   côté interface, comme le plan le prévoit pour Z4 et T1. Faisable ou non sans toucher `source/`, durée, onde d'entrée
   retenue, et ce que l'aperçu ne peut pas montrer (gels, tampons, transitoires, état du jeu). Le propriétaire doit
   pouvoir comparer les deux voies, chiffres en main. Pour P3, étudier l'aperçu par module avec des instances séparées
   de filtre et de destruction : les courbes par module sont une demande écrite du propriétaire (18 décembre, 0 h 46).

Puis, pour l'ensemble :

- **Regroupement** des changements du moteur en un ou deux envois isolés, placés avant l'envoi A0 ou à côté de l'envoi
  N, avec rapport distinct et amendement du verrou ([V1-DSP-FINAL-LOCK.md](../V1-DSP-FINAL-LOCK.md), nouveau paragraphe).
- **Total** : heures, risques, ce qui resterait impossible même en modifiant le moteur.
- **Effet sur le découpage A** : nouvelle fourchette d'heures avec et sans le chantier moteur.

### 3. Calendrier

Le propriétaire ne peut rien faire de « 109 à 153 heures ». Dis ce que ces heures comptent (ton travail, les passages
Mac, les séances dans Reason) et traduis chaque envoi du découpage A en jours de calendrier, à partir des durées réelles
des lots TENSOR relevées dans le dépôt. Donne une fourchette, sans promesse.

### 4. État du plan

Ne réécris pas le plan. Ajoute en tête de `U1-PLAN.md` trois lignes d'état : planches PROCESS validées (868 éléments
placés sur 878), découpage A retenu, étude du moteur demandée. Les questions sont triées dans la
[relecture](U1-PLAN-RELECTURE.md) : ne repose pas celles qui sont tranchées ; les dessins manquants sont à la charge de
Claude.

## Règles

Celles d'[AGENTS.md](../../AGENTS.md), sans les assouplir : aucun code, `source/` et `plugin/` intacts, aucune
validation inventée, `tests/known_failures.txt` intouché, pas de marqueur de saut de CI, pas d'envoi forcé, rien vers
`main`. Si l'étude demande d'exécuter le produit, lecture seule et aucun essai versé.

## Rapport attendu

Termine par le bloc « RAPPORT POUR CLAUDE » : envoi du plan fait ou non (SHA, construction démarrée), fichier de
l'étude, tableau des treize cas (classe, heures, aperçu possible ou non), total, calendrier en jours, questions fermées
pour le propriétaire.

## Décisions du propriétaire après l'étude (18 décembre, vers 10 h 28)

Recopiées mot pour mot dans [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

| Sujet | Réponse | Conséquence |
|---|---|---|
| W6, Z3, X4, P3, L4, R2, R4, R6 | « Son réel pour les 8 (Recommandé) » | Lot moteur 1 de l'[étude](U1-ETUDE-MOTEUR.md), envoi isolé ; `source/` intact jusqu'au feu vert du propriétaire sur ce lot précis |
| Z5, T2, E4 | « Illustrations signalées (Recommandé) » | Aperçus de l'étude, avec légende « illustration » dessinée par Claude et validée |
| X2, M4 | « Démonstration (Recommandé) » | Aperçus de l'étude ; aucun second calcul du son en jeu |
| Envoi de l'étude | « Oui, il l'envoie (Recommandé) » | Envoi autorisé de `1d062909`, documents seulement |
| Suite | « Dessins d'abord » | Claude dessine les compléments ; le dossier du lot moteur 1 attend leur validation |

**Travail demandé maintenant, documents seulement :** `git pull --rebase`, puis envoi de l'étude et des trois lignes
d'état du plan, avec la même identité de commit que `586b6184`. Vérifie qu'une construction démarre pour la tête. Puis
**arrête-toi** : pas de dossier du lot moteur, pas de code. Rapport court dans le bloc « RAPPORT POUR CLAUDE ».

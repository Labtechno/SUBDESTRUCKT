# Sûreté de sortie · plan de l’étape 2

Un son neuf démarre avec LIMITER sur ON. Un fichier existant garde son réglage. La protection de dernière sortie reste active dans les deux cas.

**Plan du 19 décembre 2026, sans autorisation de coder.** La seule livraison actuelle est ce document. Aucun essai du futur produit n’a été exécuté. Les chiffres ci-dessous sont des critères, des calculs ou des constats sur la référence.

Le plan suit la [consigne](CONSIGNE-CODEX-SURETE-PLAN.md), les [décisions du 19 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) vers 20 h 11–14, 20 h 47 et 23 h 27, la [page validée](maquettes/SURETE-V1.png) et ses [trois états](maquettes/SURETE-V1-ETATS.png). La base de travail est `d4bcfe29`, identique à la version publiée `63bdc55e` dans les quatre répertoires du produit et des tests. La référence du verrou reste le [§ 14](../V1-DSP-FINAL-LOCK.md) à `1676f801`.

## 1. Distinguer une création d’une restauration

Le paramètre `out.limiter` est le booléen d’indice 682, identifiant VST3 414312200, introduit en v2. Le registre et le défaut déclaré à l’hôte restent à 0. Seule la **valeur courante à la création** passe à 1. Cela évite de changer le décodage, les six autres sons d’usine, les anciens témoins et la valeur de réinitialisation d’un paramètre isolé.

| Entrée | Valeur et preuve attendues |
|---|---|
| Instance neuve, son vierge | Installer ON une fois dans le paramètre JUCE à la construction, avant branchement des écouteurs, sans geste, notification à l’hôte, historique ni état modifié. Le pont, la première sauvegarde et le premier bloc voient 1. |
| Action Init explicite | Pour `loadDefaultPreset()`, reprendre son état actuel. Pour `loadPreset()`, reconnaître uniquement l’identité d’usine `factory:Init (0.1.0-b5)` après chargement réussi. Dans chaque cas, partir de la copie propre à ce chemin et modifier le seul paramètre LIMITER. Conserver notamment les six modes D2 Legacy de l’Init d’usine. Garder la gestion existante de l’annulation, des mémoires TENSOR et du témoin de modification. |
| Preset, duplication ou projet déjà enregistré | Lire la valeur sauvée, y compris OFF, même si le nom contient « Init » ou si toutes les autres valeurs sont celles d’un son neuf. Un ancien Init sauvegardé est un fichier. Ne rien forcer dans `applyPresetState`, `applyState` ou `setStateInformation`. |
| Clé absente | En v1, conserver la valeur historique OFF. Dès la v2, le décodeur exige cette clé. Conserver le refus d’un fichier incomplet, sans écriture partielle. Un bloc vide de restauration reste sans effet. |
| Reprise de lecture, préparation, changement de fréquence, réouverture de la fenêtre, Undo/Redo, RANDOM, mutation | Aucune réapplication de la valeur de création. Le choix courant, les masques et les règles historiques continuent de s’appliquer. |

Format d’état et versions d’écriture actuelles conservés, lecture v1 à v10. Les 782 identifiants, ordre, crans, métadonnées et conversions restent identiques. Dans Reason, LIMITER reste non automatisable et CEILING automatisable de −24 à 0 dB, défaut −0,3 dB. Ne pas imposer ON au premier bloc, qui pourrait déjà suivre une restauration. Vérifier la valeur réellement observée dans le VST3 neuf et dans Reason.

## 2. Dernière protection de sortie

**Emplacement proposé.** Dans `SubdestrucktProcessor::processBlock`, immédiatement après `engine_.process`, sur les deux canaux remis à l’hôte, avant la fin du chronométrage. Même trajet en direct et en export. Le moteur a déjà effectué la décimation, le gain, la garde DC, le traitement des non-finis, la protection extrême ELP, la borne numérique, le limiteur musical avec CEILING et le fondu PANIC. Aucun nouvel état audio, délai, suréchantillonnage ou changement de compensation. PANIC reste exclusivement manuel.

Ce choix conserve les points de mesure du moteur. Les témoins de crête et l’oscilloscope existants restent en amont du garde-fou et peuvent donc signaler une surcharge. Les essais ELP-04 et ELP-05 doivent encore observer des valeurs supérieures à 1, voire à 16, à cet endroit. La borne finale se vérifie **sur le tampon du plugin et dans le VST3 hébergé**. Elle porte sur les échantillons, sans garantie sur les crêtes entre échantillons ou le mixage ultérieur de Reason.

**Courbe proposée, sous réserve du choix au § 7.** Appliquer la même fonction sans mémoire indépendamment à gauche et à droite. Seuil T = 10^(−0,10/20) ≈ 0,9885530947, donc au-dessus du CEILING initial de −0,3 dB. Borne C = 0,9988493323326111, plus grand flottant 32 bits ne dépassant pas 10^(−0,01/20). Marge H = C − T.

- Pour une amplitude finie a = |x| ≤ T, laisser le mot de sortie intact. Aucun recalcul, y compris pour −0 et les très petites valeurs.
- Pour a > T, poser d = a − T. L’amplitude de sortie est T + H × d / (H + d), avec le signe d’origine. Calcul en double, borne finale C et un arrondi en flottant. La pente H²/(H + d)² vaut 1 au raccord et tend vers 0. La courbe rejoint donc la droite sans cassure et reste sous C en arithmétique réelle. L’arrondi peut produire un plateau à C, toujours sous 0 dBFS.
- Sur OFF, seul ce dernier étage atténue les crêtes qui lui parviennent au-dessus de T. Sur ON, il reçoit le signal déjà limité. Un plafond à −0,3 dB ne le sollicite normalement pas. Un plafond à 0 dB peut le solliciter. L’audio sous le seuil reste identique **à réglages égaux**.
- Conserver G-16 en amont, sa mise au silence du reste du bloc, son compteur et sa purge. Si un NaN ou ±∞ atteint néanmoins la toute dernière frontière, produire zéro sur la paire concernée, sans appliquer la courbe ni déclencher PANIC. Aucun changement de la récupération du moteur.

**Vérification numérique sur papier, sans rendu du produit.** Pour un signal dont le maximum est −0,3 dBFS, 0,96605086 < T. Sur les deux canaux, chaque mot passe sans écriture. Un mot −0 reste `80000000`, +0,5 reste `3f000000`, −0,75 reste `bf400000` et la crête positive à −0,3 dB reste `3f774f1c`. Sur 48 000 trames stéréo, cela implique 96 000 mots inchangés sur 96 000. Avec le seuil proposé, +1 donne environ +0,99397367 et +2 donne +0,99874556. La vérification binaire sur le Mac reste à faire.

**Limite de la promesse.** Une crête dépassant 0 dBFS ne peut rester identique et rentrer sous le plafond. La sauvegarde et le signal avant le garde-fou doivent rester identiques dans tous les cas de restauration. Pour la sortie, comparer séparément chaque échantillon inchangé et chaque dépassement à la loi ci-dessus. Ne jamais présenter comme identique un rendu modifié. Si un contrôle historique impose une égalité incompatible, arrêt systématique et relevé du premier écart, même si la protection s’est comportée comme prévu.

## 3. Indicateur REDUCTION

Le compteur `limiterHits` compte des attaques. Il ne donne ni l’atténuation en dB ni le gain pendant le relâchement. Utiliser le gain stéréo commun `limGain_` effectivement multiplié sur L et R dans `Engine::renderSegment`. Conserver l’attaque instantanée, le relâchement de 100 ms et le calcul actuel de CEILING, modulation comprise. Aucune contribution du garde-fou, de la garde DC, d’ELP ou de PANIC à la valeur affichée.

- Relever le minimum du gain appliqué, après son calcul, sans le réécrire. Garder deux minima de mesure, celui de la fenêtre courante et celui de la précédente, sur des fenêtres de durée 1/30 s comptées en échantillons hôte. Conserver les fenêtres entre segments et entre blocs. Pour un grand bloc couvrant plusieurs fenêtres, inclure aussi son minimum intégral dans la publication de ce bloc.
- Publier à la fin de chaque bloc hôte, y compris si le moteur le découpe, dans un seul champ atomique sans verrou de la télémétrie. Rendre 1 pour l’absence de réduction. Vider la mesure sur OFF, préparation, purge ou réinitialisation. Ne jamais toucher au gain audio pour vider le témoin. Aucune lecture de l’interface par le moteur.
- Lire exclusivement dans PROCESS › GLOBAL CHAIN visible, au rythme existant de 30 Hz. Calculer côté interface 20 log₁₀(gain), arrondi au dixième sans zéro négatif. Quand `TelemetryWatch` signale l’absence de bloc frais, revenir une fois à la position neutre si ON. Éviter la réapparition d’un ancien maximum lors d’une bascule. Comparer les pixels de remplissage, le texte et l’état avant de demander un repeint limité à la zone utile. Aucun minuteur supplémentaire.
- Reprendre les trois états approuvés. Sur ON à gain unité, fond sombre vide et « 0.0 dB ». À −3,2 dB, orange `#F08A3C` de gauche à droite sur 50,67 px sur 190 et « −3.2 dB ». Au-delà de −12 dB, seule la barre sature, le chiffre garde la réduction réelle. Sur OFF, gris et « OFF », même si la protection finale agit. Zéro prise, écriture, focus, automation ou geste. Aucun paramètre supplémentaire.
- À 1 440 × 900, coordonnées relatives à OUTPUT & ACTIONS. Conserver LIMITER et CEILING. Départ du groupe à (+420, +22), barre 190 × 12, repères 0, −3, −6 et −12, case 64 × 20 après 12 px. EXCITE et CAPTURE passent à +760 et +930, dimensions 150 × 30. Dessin, clics et aides des deux actions suivent les mêmes cadres. Si la largeur utile ne permet plus 1 080 px plus marges, passer les actions à la ligne. Si le groupe ne tient plus après CEILING, le placer sur une ligne dédiée avant les actions. Adapter la hauteur réservée, conserver l’ordre clavier et les aides validées.

## 4. Liste fermée pour le futur code

| Fichier | Modification permise |
|---|---|
| `plugin/PluginProcessor.cpp` | Valeur de création dans le constructeur, Init d’usine dans `loadPreset`, définition de `loadDefaultPreset`, application de la protection à la sortie du bloc. |
| `plugin/PluginProcessor.h` | Déplacer le corps de `loadDefaultPreset` dans le fichier de réalisation, signature inchangée. |
| `plugin/OutputSafety.h` (nouveau) | Fonction pure de transfert et parcours stéréo sans mémoire, partagés entre le processeur et les essais de frontière. |
| `source/engine/Engine.h` | Minima et compteurs de fenêtre privés, par instance, sans mémoire dynamique. |
| `source/engine/Engine.cpp` | Observer le gain aux points indiqués, remettre les seules mesures à zéro et publier en fin de bloc. Ordre des calculs audio inchangé. |
| `source/engine/Telemetry.h` | Ajouter un seul champ de lecture `limiterMinGain`, initialisé à 1. |
| `ui/u1/Process.inc` | Lecture, dessin, dimensions, invalidation de REDUCTION et déplacement des deux actions. |
| `tests/t5b/Editor.cpp` | Dans `registry`, exiger 1 courant uniquement pour le LIMITER neuf, 0 déclaré et les 781 autres valeurs initiales exactes. Dans `campaign`, appelé par `randomProtection`, comparer après Init à l’état historique complet avec ce seul booléen sur ON. |
| `tests/wrapper/B206Tests.cpp` | TEL-INV exige 57 champs au lieu de 56 et 109 couples de lecture au lieu de 108, toujours 19 fichiers. Vérifier précisément le nouveau couple et conserver les anciens contrôles, signatures et zéro orphelin. |
| `tests/surete/drivers.cmake` (nouveau) | Construire les bancs autonomes sur deux exports privés, sans modifier les cibles de livraison. |
| `tests/surete/run.py` (nouveau) | Contrôler périmètre, références, entrées, inventaire, comparaisons binaires, chronométrage et verdicts. |
| `tests/surete/Etat.cpp` (nouveau) | Création, restauration, métadonnées, commandes et hébergement VST3. |
| `tests/surete/Audio.cpp` (nouveau) | Rendus comparés, frontière, non-finis, latence, mesure indépendante du gain. |
| `tests/surete/TempsReel.cpp` (nouveau) | Allocations, libérations et coût du traitement complet avant et après. |
| `tests/surete/Affichage.cpp` (nouveau) | Trois états, échelle, mises à jour, accès et géométrie des actions. |

Les bancs autonomes sont obligatoires en plus du passage officiel, comme pour le lot moteur 1. Le pilote historique `tests/u1-moteur1/Render.cpp` impose le défaut du registre sur une instance neuve de son ancienne campagne. Il reste figé avec sa référence. Le nouveau banc vérifie séparément défaut déclaré et valeur courante. Aucun changement de `source/core/`, de `source/dsp/`, des générateurs, de la bibliothèque, du registre de paramètres ou de la barrière.

Documents d’accompagnement prévus une fois le code autorisé, avec déclaration **avant** mesure dans `docs/REMISE-EN-ORDRE-CI.md`. Consigner les deux anciennes attentes d’Init remplacées dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`, avec la décision datée mot pour mot. Ajouter la mesure de classe A dans `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv` avec son point de prélèvement et sa fenêtre. Les autres pièces sont le rapport `docs/REFONTE-UI/SURETE-RAPPORT.md`, le registre et les quatre relevés habituels par passage sous `docs/TENSOR/PASSAGES-MAC/`, puis les deux documents du verrou après validation. Tout autre fichier ou changement de critère exige un nouvel accord.

## 5. Critères à figer avant toute mesure

Référence de comparaison complète `63bdc55eb94fc5fdaa8e1db4b3a09ae9a5ad2cca`. Deux exports propres, Release arm64, mêmes outils, paramètres, banques, graines, événements, transports et tailles. Donner aux deux versions les mêmes octets sauvegardés par la référence. Garder les mesures brutes et les premiers échecs. Un contrôle absent, un cas muet censé sonner ou une série non concluante ne vaut jamais PASS.

| Contrôle indépendant | Condition de réussite |
|---|---|
| SUR-PERIM | Diff limité à la liste de l’envoi. Aucun identifiant, ordre, type, défaut déclaré, plage ou droit d’automation modifié sur 782. Aucun changement de format, routage ou autorisation autonome. |
| SUR-INIT | Comparer chaque mode de création à son équivalent antérieur avec le seul booléen changé. Égalité des 781 autres paramètres, banques, modes, routes, captures, graine et sections applicables. Comparer les états encodés à version et champ auteur identiques. Vérifier état propre, absence de geste parasite, préparation répétée, ON puis OFF, annulation et rétablissement quand disponibles. |
| SUR-ETAT | Couvrir v1 à v10 pour les portées licites, OFF et ON explicites dès v2, absence de clé en v1 puis refus atomique dès v2, clé dupliquée ou invalide, preset utilisateur homonyme d’Init, copie d’instance et réouverture. Même résultat que la référence avant et après sauvegarde. Deux VST3 isolés, automation de CEILING et réouverture sans éditeur. |
| SUR-SON | Les sept états historiques de la liste ci-dessous, 84 rendus obligatoires, stéréo, événements et latence. Sur chaque son sous le seuil, zéro bit différent, silence et queues compris. Pour l’Init neuf, rendre aussi face à l’ancienne version avec ON explicitement réglé, puis face à l’ancien Init avec OFF restauré. |
| SUR-GARDE | Tester la fonction pure et la sortie réellement livrée. Exactitude sous le seuil, borne, symétrie et monotonie sur les deux signes. Vérifier les deux flottants voisins du seuil, ±0, ±1, ±2, ±16, ±32, le maximum fini et un million de valeurs réparties sous et au-dessus. Vérifier la branche active contre un calcul indépendant, écart maximal d’une unité du dernier rang du flottant, aucune tolérance sur la borne ni sous le seuil. Au moins une réduction stricte par signe et par canal à ±1 et au-delà. |
| SUR-CHAINE | LIMITER OFF et ON, CEILING à −24, −6, −0,3 et 0 dB et en modulation. Essais de surcharge dissymétrique, impulsions, silence après une pointe, blocs irréguliers et hors ligne. Canal sous le seuil intact, aucune mémoire du garde-fou, garde active même sur OFF. Vérifier les non-finis et la reprise selon G-16, le fondu manuel PANIC et zéro déclenchement automatique. Même latence annoncée et mesurée qu’avant, notamment 32 échantillons à 44,1 kHz et 0 à 48, 88,2 et 96 kHz dans le cas G-06. |
| SUR-RED | Reconstituer indépendamment le gain commun à partir du signal avant LIMITER obtenu à réglages identiques sur OFF dans le moteur, du plafond et de la loi de relâchement. À plafond fixe, la cible vaut 1 ou le plafond divisé par la plus forte amplitude stéréo si elle le dépasse. L’attaque adopte la cible immédiatement, le retour conserve le coefficient exp(−1/(0,1 × fréquence hôte)). Inclure l’incertitude d’arrondi des deux signaux flottants dans le banc de lecture, sans tolérance sur le texte aux valeurs étalons. Entrées connues aux deux canaux, attaque brève, maintien, retour à 1, bascule OFF/ON, fenêtres à cheval sur deux blocs et bloc plus long que le maximum préparé. Comparer au dixième de dB et vérifier que les crêtes touchées uniquement par le garde-fou ne remplissent pas la barre. |
| SUR-UI | Trois captures conformes aux maquettes, plus −3, −6, −12 et −18 dB. Barre à 0, 25, 50, 100 et 100 % aux valeurs 0, −3, −6, −12 et −18. Écart de dessin au plus un pixel physique. Refaire les 24 configurations de C2, les deux échelles de rendu, le remplissage maximal sans défilement à 1 440 × 900 à 100 % sans Inspector, les cibles et l’annulation des actions qui en disposent. Zéro chevauchement, troncature ou nouveau focus. À état stabilisé, zéro repeint du témoin sur 60 rafraîchissements au repos, sur OFF et à page masquée. Aucun changement audio à l’ouverture, à la fermeture ou pendant la lecture. |
| SUR-RT | Après préparation, zéro allocation, libération, verrou, attente ou entrée-sortie dans le traitement. Contrôler au moins 22 056 blocs en direct et export, éditeur absent ou présent, surcharge, bascules, plusieurs instances, taille 1 et bloc dépassant le maximum préparé. Vérifier le caractère sans verrou du champ atomique sur les architectures ciblées. |
| SUR-CPU | Respecter le protocole ci-dessous et les contrôles historiques sans hausse de limite. |

**Corpus fermé.** Init (0.1.0-b5) tel qu’enregistré auparavant, Cross Metal, FM Bell Bank, Doom Fold Comb, Glitch Lab, Spectral Formants, Ring Destroyer. Comparer aussi les sept états de bibliothèque avant d’appliquer l’action de création. Reprendre les quatre scènes A à D de `tests/tensor-integration/render.cpp` pendant deux secondes, à 44,1 kHz Normal par 512, 48 kHz Normal en blocs irréguliers jusqu’à 257 et 96 kHz High par 256. Soit 7 × 4 × 3 = 84 rendus et 21 067 200 valeurs de canal. Contrôle négatif par inversion volontaire d’un seul bit sur une copie. Restituer, par scène, crêtes avant/après, nombre de dépassements et de différences par canal, premier écart, empreintes et latence. Ne substituer aucun son et ne pas baisser le volume des témoins pour les faire passer.

**CPU avant et après.** Mesurer le `processBlock` complet, protection finale comprise. Reprendre la [méthode Mac](../TENSOR/T5-MESURE-CPU.md) et le juge de `tests/tensor-integration/compare.py`. Init historique et Cross Metal, 48 et 96 kHz, blocs 64 et 512, à vide et en charge, soit 16 cas par série. Comparer à réglages égaux sur OFF puis ON, puis sur surcharge imposée en charge. Prouver l’activité hors chronométrage. Distinguer à part le coût du nouveau démarrage ON par rapport à l’ancien OFF.

Sept paires alternées, 256 blocs de chauffe et 2 048 mesurés. Médiane des écarts appariés, 95e centile au rang 1 946, décision avant arrondi. Limites respectives +0,5 et +1 point à vide, +2 et +5 en charge. Un point vaut 1 % du temps d’un bloc. Dispersion des cinq valeurs centrales au plus égale à la limite sur la référence et au double sur les écarts. Conserver les sept paires. Premier résultat valide définitif, seules les mesures invalides suivent le protocole de reprise. Aucun dépassement valide accepté.

**Passage Mac officiel à chaque envoi.** Conserver les contrôles historiques G-01 à G-19, variantes, ELP, TENSOR, T2, T3, T5, T5b, verrou et U1. Conserver `tests/expected_results.txt`, `tests/known_failures.txt`, le lanceur et la barrière sans modification. Comparaison nominative aux 705 verdicts de `eb719aa5-1` dont 686 PASS et 19 FAIL historiques. Aucun nouvel échec, aucune absence, aucune dégradation dissimulée. Un succès retrouvé est signalé. Toute contradiction avec une empreinte imposée par un contrôle historique entraîne un arrêt et un rapport, sans remplacer le témoin.

## 6. Ordre, durée et verrou

Deux envois locaux proposés, après autorisation écrite de la liste fermée. Chaque envoi aura ses critères déclarés, ses bancs ciblés, un commit identifié pour l’export, un passage Mac conforme et son bilan avant de poursuivre.

1. **S1, création et sortie** — les trois fichiers de `plugin/`, les bancs autonomes hors affichage et les deux attentes d’Init dans `tests/t5b/Editor.cpp`. Geler d’abord les références et leurs crêtes. Avant tout changement du produit, relever les pointes des scènes comparées bit à bit par les bancs TENSOR et T5b et traiter tout conflit selon le § 7. Prouver création, compatibilité, protection, temps réel et CPU avant de toucher à la télémétrie. Estimation de 3 à 5 h.
2. **S2, mesure et affichage** — les trois fichiers de `source/engine/`, `ui/u1/Process.inc`, le banc d’affichage, TEL-INV et son inventaire. Compléter les bancs autonomes. Rejouer S1 intégralement et comparer en plus S2 à S1, zéro bit audio différent même en surcharge. Estimation de 2 à 3 h.

**Total estimé de 5 à 8 h**, dont deux passages officiels d’environ 20 minutes chacun d’après C1 et C2, hors arbitrage, correction imprévue et essai dans Reason. Aucun installateur, changement du verrou ou envoi sur GitHub dans cette phase.

**Amendement proposé.** Avant S1, faire consigner le feu vert explicite pour les fichiers protégés et les adaptations décrites. Jusqu’à la validation finale, le § 14 reste applicable. Arbres de départ vérifiés pour `source/` et `plugin/`, respectivement `33870d8b92718abfaa776f80e85f50178d0959ec` et `c2086c9fe2556532861b8a1a475095006c0ab23c`. Après les deux passages conformes, relecture de Claude et essai du propriétaire dans Reason, demander séparément l’adoption de la nouvelle référence. Alors seulement, inscrire le § 15 dans `docs/V1-DSP-FINAL-LOCK.md` et l’entrée correspondante dans `docs/V1-DSP-LOCK-AMENDEMENTS.md`. Citer les réponses datées, les commits mesurés, les empreintes des arbres, les relevés, les écarts de crête et les réserves restantes. Si la publication est faite ultérieurement, vérifier l’identité des arbres publiés et mesurés avant toute référence au commit publié.

## 7. Choix proposés au propriétaire

Ces choix concernent le plan seulement. Les cases restent à valider et ne valent pas autorisation de coder.

**À quel niveau commencer à adoucir les crêtes, pour une borne finale de −0,01 dBFS ?**

- [ ] −0,10 dBFS, pour préserver davantage le son (recommandé, hypothèse des calculs du § 2).
- [ ] −0,20 dBFS, pour une transition plus progressive. Recalculer les exemples avant le code.

**Si un ancien son franchit le seuil, quelle règle retenir pour son rendu ?**

- [ ] Protéger la sortie et signaler chaque crête modifiée (recommandé). Exiger la loi exacte au-dessus du seuil, l’identité ailleurs et tous les contrôles historiques.
- [ ] Arrêter au premier dépassement relevé sur les références et soumettre le cas au propriétaire avant de poursuivre.

Dans les deux cas, aucune exception par nom de preset, aucun contournement du garde-fou et aucun changement des témoins historiques.

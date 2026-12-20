# Formant · inventaire soumis à Claude

20 décembre 2026 · base de lecture **3134bc6c** sur `feature/arch-g4-full-development`.
[Consigne](CONSIGNE-CODEX-FORMANT-CODE.md) · [Plan approuvé](FORMANT-PLAN.md) (e5dd3b85, mêmes octets après rebasage)
· [Règles](../../AGENTS.md#L57-L62) · [Décisions du 20 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md)
· [Dernier passage du § 16](../TENSOR/PASSAGES-MAC/447d450e-1/resultats.txt).

**Pour validation documentaire uniquement.** Les lignes ci-dessous désignent la base avant toute modification.
Les effectifs de droite sont des exigences pour F2. Aucun résultat de F1 ou F2 n’est annoncé. F1, banque isolée,
garde intégralement le registre, les menus et les tests du § 16. Aucun travail de code avant retour de Claude relayé par le propriétaire.

## 1. Contrat à vérifier sur le vrai produit

À 18 h 37, « Oui, cette règle, Claude valide (Recommandé) ». Le total doit être **782 + ajouts déclarés**.
À 19 h 42 dans le journal, décision relayée vers 19 h 45, « Oui, avec preuves (Recommandé) ».
La règle et son exception valent pour Formant, puis Ladder, Morph et Diode, chacun dans son propre lot.
Le présent inventaire ne compte que Formant.

| Population | § 16 | Candidat F2 | Contrôle indépendant |
|---|---:|---:|---|
| Son initial S, indices 0–734 | 735 | 735 | Ordre et métadonnées conservés, exception TYPE limitée ci-dessous |
| Projet TENSOR T, indices 735–781 | 47 | 47 | 46 + interrupteur, 8 automatisables et 39 non automatisables |
| Nouvelles valeurs de son N, indices 782–787 | 0 | 6 | Six flottants v11, six automatismes, six destinations MATRIX |
| Son S et N | 735 | 741 | Deux intervalles disjoints, jamais les 741 premiers indices |
| Total exposé R | 782 | 788 | 788 clés, noms et identifiants VST3 uniques, aucun élément de plus |

S, T, N et R désignent ces ensembles dans les tableaux. Garder la borne historique `kNumSoundParams` à 735 pour
les contrôles du préfixe. Identifier T avec ses **deux** bornes. Un tableau adressé par indice absolu couvre R.
Toute comparaison de S et N vérifie séparément les deux plages. Toute comparaison de T s’arrête avant N.
Le registre du candidat reste entier y compris pendant une campagne historique. Seuls les jeux de données, les
préfixes comparés et leurs compteurs sont délimités. Jamais de compilation réduite, de façade à 782 ou de témoin régénéré.

### 1.1 Trois menus, aucune renumérotation

| StableID | Indice | ParamTable.inc | Liste cœur | Liste VST3 | ParamID VST3 |
|---|---:|---:|---:|---:|---:|
| flt.wt.type | 257 | 265 | 264 | 265 | 457820715 |
| flt.fm.type | 284 | 292 | 291 | 292 | 202239617 |
| flt.gl.type | 311 | 319 | 318 | 319 | 1061114147 |

Les lignes des trois fichiers sont comptées depuis 1, les indices produit depuis 0. Les trois TYPE restent
Choice v2, structurels, **non automatisables**, minimum et défaut 0. Comparer les cinq premières entrées
une à une avant d’examiner l’ajout. Seuls maximum et borne haute de 4 à 5, nombre de positions de 5 à 6,
libellé ajouté et normalisation qui en découle changent. Les 779 autres fiches restent intégralement identiques.
Vérifier également les défauts de l’instance, notamment LIMITER déclaré OFF et créé ON.

| Numéro | Nom du registre | PROCESS | PERFORMANCE | Normalisé § 16 → F2 |
|---:|---|---|---|---|
| 0 | Off | OFF | OFF | 0 → 0 |
| 1 | F1 Multimode | Multimode | F1 MULTI | 0,25 → 0,2 |
| 2 | F2 Comb | Comb | F2 COMB | 0,5 → 0,4 |
| 3 | F3 Nonlinear | Nonlinear | F3 DRIVE | 0,75 → 0,6 |
| 4 | F4 Modal | Modal | F4 MODAL | 1 → 0,8 |
| 5, ajout | F5 Formant | Formant | F5 FORMANT | absent → 1 |

La preuve porte sur la restitution du **numéro exact** et du texte. Envoyer directement l’ancienne position 1 au nouveau
menu demanderait Formant. Cela ne constitue jamais une preuve de réouverture de Modal.

### 1.2 Six lignes nouvelles à confronter à une liste indépendante

| Indice | StableID | Nom | ParamID VST3 | Ligne cœur / VST3 après ajout |
|---:|---|---|---:|---|
| 782 | flt.wt.vowel | FLT WT Vowel | 1309096244 | 787 / 788 |
| 783 | flt.wt.shift | FLT WT Shift | 1306103729 | 788 / 789 |
| 784 | flt.fm.vowel | FLT FM Vowel | 1976016798 | 789 / 790 |
| 785 | flt.fm.shift | FLT FM Shift | 1973024283 | 790 / 791 |
| 786 | flt.gl.vowel | FLT GLOBAL Vowel | 683839804 | 791 / 792 |
| 787 | flt.gl.shift | FLT GLOBAL Shift | 680847289 | 792 / 793 |

Pour chaque paire, groupe flt.wt, flt.fm ou flt.gl, étape 1, 2 ou 4 respectivement. Portée preset, défaut 0,
lissage 20 ms, contrôle et audio, automatisable, sans tirage RANDOM. VOWEL linéaire 0–1, échelle MATRIX 1.
SHIFT −12 à +12 demi-tons, échelle 24. Vérifier 257 positions par paramètre, les deux extrémités, l’absence
de collision avec les identifiants techniques et la conservation des valeurs hors Formant.

## 2. Génération et empreintes

**Contrainte du passage Mac.** Les lignes TYPE 265, 292 et 319 se trouvent dans deux préfixes dont le lanceur
vérifie les octets bruts. Une réécriture sur place ferait échouer le contrôle avant compilation.
La proposition suivante applique l’exception par ajout seul, dans les fichiers du § 5 du plan.

| Fichier et lignes | Avant → après | Adaptation ou maintien |
|---|---|---|
| `tools/passage-mac/passage-mac.sh` 143–161 | 6 préfixes → 6, 2 générations → 2 | **Intact**. Conserver 742 et 788 lignes pour la table, 739 et 785 pour la liste cœur, 740 et 786 pour la liste VST3. Même comparaison des deux sorties à chaque génération. |
| `source/core/ParamTable.inc` 1–789, dont 265, 292, 319 | 789 → 798 lignes proposées | Garder les 789 lignes brutes, ajouter les six définitions SBD_PARAM aux lignes 790–795 puis trois déclarations d’extension de choix 796–798, une par clé TYPE, indice 5. Ces trois déclarations ne créent aucun ParamId. |
| `source/core/Parameters.h` 37–46, `source/core/Parameters.cpp` 16–25 et 36–40 | 782 → 788 définitions effectives | Construire à la compilation un seul registre complet à partir des définitions et extensions. Vérifier clé, ancien dernier indice, option unique, bornes et nombre de crans. Consommateurs, hôte, rendu et tests voient les mêmes fiches. Aucun mode de compatibilité dans le produit. |
| `tools/gen_params.py` 229, 425–456, 458–471, 489–506, 509–520 | 789 → 789 + 6 + 3 lignes, 782 → 788 fiches documentées | Générer les trois extensions après les six ajouts. Garder les contrôles des 52 renommages et les deux doubles empreintes. Appliquer le SHA-256 historique 505741d0… aux 789 premières lignes exactes. Exiger en plus le contenu et l’ordre des neuf lignes, leur fin de fichier et l’empreinte candidate annoncée avant mesure. Le document généré décrit les choix effectifs 0–5. |
| `tests/core/expected_param_ids.txt` 1–786 et `tests/host/expected_vst3_param_ids.txt` 1–787 | 786 → 792 et 787 → 793 lignes | Ajouter les six entrées du § 1.2 dans l’ordre. Conserver chaque octet antérieur, y compris les trois Choice v2 et tensor.enabled. Aucun recalcul des anciens témoins. |
| `tests/core/test_g4.cpp` 34–51, 57–81 | 782 → 788, v1 22 → 22 | Lecture dynamique REG-ID déjà complète. Ne pas modifier. Vérifier séparément les deux segments dans T5B-REG-01. |

Dans les tableaux suivants, les chemins partent de `tests/`. Une ligne portant « intact » documente une
dépendance vérifiée, sans ouvrir de droit d’écriture. Les bornes d’une boucle sont indiquées avec les assertions
qu’elles alimentent, y compris lorsque la condition finale reste littéralement la même.

## 3. Cœur et état

| Fichier et lignes | Avant → après | Adaptation exacte |
|---|---|---|
| `core/test_state.cpp` 45, 47–54, 70–77, 85–86 | G-03a 782 → 788, 3 × 300 conservés | Exiger S, T et N. Conserver les campagnes de 735, 781 et 782 tirages par état et la plage 0–4 pour les trois TYPE historiques. Remettre T seul aux défauts du preset. Ajouter à part les états N, comparer l’encodage complet. Le refus futur calculé passe de 11 à 12. Garder aussi la tentative de v11 sans N. |
| `core/test_g4_features.cpp` 31–36, 54, 98–141 | ST-01 782 → 788, 38 sources inchangées | Garder les 1 800 états, 300 × 2 jeux de sources × 3 longueurs, destinations historiques modulo 735, 47 défauts projet. Tirages TYPE historiques 0–4. Isoler la nouvelle série à 788, même aller-retour et zéro écart. Maintenir v10 sans section et le refus futur v12. |
| `core/test_engine.cpp` 470–480, 508–521 et `core/test_g4_features.cpp` 810–835 | G-15 600 → 600, G-15b 200 → 200, G-15c 600 → 600, plus campagne étendue | Figer le dernier lot historique à 782 entrées de données et conserver la bascule à 781. Ne pas laisser le total 788 déplacer les flux pseudo-aléatoires. Garder l’ancien intervalle des TYPE et les mêmes graines. Rejouer séparément les 200 derniers cas avec N et choix 5, mêmes gardes, bornes et durée. |
| `core/test_g43_d2.cpp` 118, `core/test_g43_z.cpp` 115, `core/test_r2t.cpp` 23, 32, 55 | 735 + 47 = 782 → 735 + 47 + 6 = 788 | À chaque assertion, remplacer la soustraction du préfixe au total par le compte T borné. Exiger les six clés distinctes N. Conserver les indices D2, Z, FM Volume et la relecture v6. |
| `core/test_g41_audit.cpp` 126–145, 420–472 | AUD-01 773 + 9 → 773 + 6 + 9 | Conserver les cas de S, les 47 preuves audio T, les 9 exceptions et zéro silencieux. Isoler six paires de rendus Formant alimenté, MIX à fond, en changeant une seule commande par paire. Exiger une différence finie, mesurable, deux rendus actifs pour chacune. Total 779 avec effet, aucune nouvelle exception. |
| `core/test_tensor_project.cpp` 21–22, 90–108, 143–147, 248, 277, 432, 484–492 | 782/v10 → 788/v11, interrupteur 781 → 781 | Changer l’assertion du maximum accepté. Garder les boucles historiques 46/47, 735 lignes preset et 46/47 lignes de projet v9/v10. Conserver les 2 070 refus v9 et 2 077 refus v10 dont 1 663 et 1 665 troncatures. À part, 741 lignes preset v11, 741 + 47 pour le morceau v11. |
| `core/test_tensor_project.cpp` 580–598, 601–634, 714 | T3-REG-01, 782 → 788 noms, clés et nombres VST3 | Conserver v1 22, index invalides refusés, les 47 fiches attendues et leurs comparaisons exhaustives, 8/39, interdiction MATRIX et familles sur T uniquement. N relève de preset, domaine continu et MATRIX. Vérifier N par le § 1.2, puis les trois ensembles d’unicité sur R. |
| `tensor-integration/reference.cpp` 97–110, 125–150, 156–161, 252–257, 272–285, 308–328 | Lecteur candidat 782/v10 → 788/v11, témoins 781/v9 inchangés | Seulement côté candidat. Conserver dossiers v10 et draws-v10 et version relue **10** pour la migration sans Formant, même si le lecteur accepte 11. Remise à zéro de T seulement. Pour les deux tirages uniformes, garder les bornes TYPE de la référence et les 781 tirages. Maintenir 388 témoins, 16 v8, 16 v9 et 1 200 tirages, mêmes presets, mêmes refus. Aucun changement de compare.py ou d’un écrivain témoin. |
| `t5b/Render.cpp` 28–30 | 781 et 782 → 781 et 788 | Ne changer que la garde de compilation du candidat. Exiger 782 + 6 et l’indice 781. Même VST3 historique, mêmes rendus, latences et perturbations d’un bit. |
| `core/test_tensor_state.cpp` 143–147, `wrapper/U1Tests.h` 227–230 | v11 invalide → toujours refusée | Le premier fichier reste intact. Une v8 réétiquetée v11 manque des six champs. Le second refuse toujours un double en-tête et préserve l’état. Ajouter à part le vrai refus v12 dans le banc neuf. |

Le bornage des données historiques s’applique aux tirages de ces campagnes exclusivement. Le candidat doit
aussi accepter et jouer 5 sur chaque emplacement. RANDOM, Mutate et Evolve conservent leurs tirages
historiques, sans sélection de Formant ni tirage des six champs. « Pas encore, les 4 filtres ensemble plus tard (Recommandé) ».

## 4. Hôte, identifiants, versions et historique

| Fichier et lignes | Avant → après | Adaptation exacte |
|---|---|---|
| `host/HostTests.cpp` 184–218, 223–232 | G-22 782 → 788, T 47 → 47 | Vérifier le fichier complet, l’ordre produit et chaque correspondance par nom et numéro. Réserver la comparaison 8/39 à T. Recueillir à part 6/6 automatisables N et 0/3 pour TYPE. Refuser toute clé doublée ou absente. |
| `host/HostTests.cpp` 225–255 | G-21, 782 → 782 + 6 | Conserver le scénario d’origine sur les 782 indices, avec les trois TYPE convertis par leur ancien numéro et N aux défauts. Refaire sur les 788 réglages. Dans les deux cas, traiter un bloc avant la sauvegarde, exiger un état réécrit identique et comparer les 72 000 trames des deux instances rechargées à l’identique, crête > 0,0001. |
| `wrapper/WrapperTests.cpp` 93–101, 127–139, 169–177 | G-18w 3 × 8 → 3 × 8 + 8 | Conserver les tirages modulo 735, 781, 782, leurs transactions et la preuve d’activité T sur les deux dernières. Si un TYPE est tiré, conserver son numéro historique. Ajouter 788 sur les quatre fréquences et deux tailles avec T actif 8/8. Zéro allocation ou libération dans chaque groupe. |
| `wrapper/WrapperTests.cpp` 183–230 | G-21w maximum 10 → 11 | Séparer deux vrais allers-retours. D’abord les 782 anciens réglages, N aux défauts et TYPE par numéro, pour maintenir l’en-tête 10. Puis R avec N non nul pour l’en-tête 11. Mêmes routes, blob, audio et refus sans mutation. Garder la topologie invalide, v10 et v11 incomplets, ajouter v12 future. |
| `wrapper/WrapperTests.cpp` 235–259, 430–456, 478–481 | G-22w 782 → 788, UI-01w T 47 → 47 | Conserver 1612275372 à l’indice 781. Comparer les 782 associations JUCE puis N, unicité globale. Borner à T le balayage des quatre pistes, garder 29 visibles par piste, 112 sélections historiques et l’interrupteur. |
| `t5b/Editor.cpp` 43, 53, 327–357 | T5B-REG-01, 3 fichiers de 789/786/787 → 798/792/793 lignes | Accepter uniquement ces longueurs et les ajouts des § 1 et 2. Garder toutes les empreintes des préfixes avant/après les 52 noms ENV, les 789 lignes figées, les deux générations et leurs comparaisons intégrales. Tester les trois extensions sur le registre effectif. |
| `t5b/Editor.cpp` 360–398, 1759 | 782 → 788 fiches | Dans la boucle garder les contrôles de nom, domaine, pas, automatisation, défaut JUCE et valeur créée. Le dernier nombre lu ne désigne plus tensor.enabled. Capturer son nombre à 781, conserver toute sa fiche et exiger le dernier à 787 égal à 680847289. Fin simultanée des deux fichiers. |
| `t5b/Editor.cpp` 178, 197–225, 249–264, 447–470 | T5B-HOST-01, deux VST3 781/782 → 781/788 | Conserver le vrai VST3 d’origine. Candidat complet, TENSOR ON/OFF à 781 et six paramètres supplémentaires vérifiés. Comparer les 781 lignes communes avec les 52 renommages A1 déjà autorisés. Pour les trois TYPE vérifier explicitement 5 pas avant et 6 après, tous les autres champs identiques. Vérifier les choix par § 7. Les 2 081 lignes techniques gardent tous leurs champs et leur ordre, début 781 côté ancien et 788 côté candidat au lieu de 782. Deux fins de fichier exigées. |
| `t5b/Editor.cpp` 662–700, notamment 689 | T5B-BAD-01, 1 refus futur → 1 incomplet + 1 futur | Garder le vrai v10 renommé 11, refuser pour données manquantes sans mutation. Exiger séparément « format 12 » sur la prochaine version. Garder toutes les troncatures v9/v10 et les limites de 32 Kio. |
| `t5b/Editor.cpp` 100–115, 846–864, 900, 1053–1078 | T5B-R2-01 et gestes, écoute T 47 → 47 | Là où l’écoute commence à 735 pour surveiller T, la finir à 781 inclus, avec inscription et retrait symétriques. Surveiller N indépendamment. Conserver les écoutes globales sans borne artificielle, la vérification des 47 flottants, 12/63 liaisons, 558 tirages et 160 évolutions par état. Comparer S et N au rechargement du son. |
| `wrapper/TensorProjectTests.cpp` 32–41, 217–235, 251–254 | Hôte 782 → 788, T 47 → 47 | Corriger l’assertion **et** le retour anticipé. Conserver les 47 noms et drapeaux T, l’exhaustivité des deux mots de graine et les deux instances. Classer les notifications par S/T/N. Préparation de projet bornée à T. |
| `wrapper/TensorProjectTests.cpp` 378, 423, 448–449, 554–571, 675, 707–728 | T 47 → 47, 45 éditions simples + graine | Comparer les seules 47 bases projet lors du chargement d’un son et leurs écritures nulles. Laisser v10 pour les scénarios sans Formant. Ne pas traiter N comme les trois paires d’un projet TENSOR. Les 47 textes T restent identiques. |
| `wrapper/TensorProjectTests.cpp` 753, 845–851, 874, 913, 970, 1435–1463, 1472–1473, 1620, 1656, 1706–1708 | T3-R3-01, 735 → 735 + 6 bases son | Conserver les contrôles explicitement bornés à T. Étendre le témoin du son à N pour comparaison binaire, valeur normalisée, écoute, gestes, annulation et retrait des écouteurs. Un changement de T ne doit écrire ni S ni N. Garder le preset, les liaisons et les notifications exactes. |
| `t5/History.cpp` 27, 286, 302–311, 332–349, 391–393, 436, 488–509 | 782 → 788, 735 → 741, 47 → 47 | À la restauration globale, une écriture pour chacun des 788. Geste de son et témoin normalisé sur S et N, zéro écriture projet pendant l’action son. Distinguer les deux plages d’écritures attendues après remplacement. Conserver la reconstruction v9 depuis v10 dans l’essai historique. |
| `t5/Controls.cpp` 196, 217, 419–439, 447 | T5-BIND-01, hôte 782 → 788 | Seul le total global change. Les 47 commandes restent 17 entiers, 15 booléens, 15 listes, 104 options et 8 automatismes. Conserver le point intermédiaire à 780 et les contrôles de micro-réglage. |
| `t5/Main.cpp` 28–37, 41–77, 92–134 | 735 → 735, 5 944 dessins → 5 944 | Garder le témoin LIMITER et les 79 787 040 pixels historiques, le second passage des 16 légendes et la fin stricte du flux. Aucun changement de comparaison prévu. Contrôler les six nouveaux cadrans à part, sans concaténer leurs dessins au témoin. |
| `t5/Editor.cpp` 544, 568–590, 705–719, 1174–1199, 1312–1330 | 47 × 4 = 188 → 188 | La borne de fin exclusive de T reste 782, distinct du total 788. Borner à T l’édition des pistes, zooms et rôles accessibles. Garder 29 visibles par piste. La recherche d’identifiants internes dans les aides parcourt R entier. |

## 5. Parcours, noms, commandes et rendu

Les ajouts aux inventaires visuels sont ici chiffrés pour relecture. Le programme conserve les mêmes vues.
Dans PROCESS, les trois chaînes ont chacune trois sous-contextes historiques. Un passage supplémentaire par
Formant dans chacun ajoute **6 états** à l’exploration récursive, l’entrée dans le type puis un changement
de POS, un de STEREO, deux d’EXCITE et un d’ARM. Les quatre réglages propres sont continus.
D’où 9 × 6 = 54 états supplémentaires, sans nouveau contexte de navigation.

| Fichier et lignes | Avant → après | Adaptation exacte |
|---|---|---|
| `wrapper/Ui04Tests.cpp` 214–226, 249–263 | UI04-INV 782 → 788 | Comparer l’ordre lu jusqu’à la fin, puis les six lignes déclarées. Conserver le tableau T de 47 entrées avec borne stricte avant indexation et la preuve hôte T distincte. |
| `wrapper/Ui04Tests.cpp` 278–304, 310–354, 365–382 | UI04-COV, 782 → 788, 1 655 → 1 709 états | 99 contextes son, 1 355 → 1 409 états, 4 contextes T, 300 états. PROCESS 6 × 85 + 3 × 86 + 1 = 769 → 6 × 91 + 3 × 92 + 1 = 823. Exiger 10 visites, dont FULL CHAIN inchangée. N doit être trouvé dans le son. UI04-INACT conserve les 84 contrôles T et zéro écriture latérale. |
| `wrapper/Ui04Tests.cpp` 389–493, 523 | UI04-BIND 782 → 788 | Même vérification de la cible, de l’absence d’écriture annexe et du retour pour N. Garder 47 T, 84 verrouillages et 56 alias dont 47 T. Zéro échec. |
| `wrapper/Ui04Tests.cpp` 563, 592–605, 671–673 | UI04-NAV 261 → 263 | Pas de 3 sur R, ajouter 783 et 786. Garder les 2 472 vues, 96 visites de T, absence d’écriture et d’annulation parasite. UI04-CLIP au contexte initial reste à 26 744 contrôles, dont 1 424 T. Mesurer Formant séparément. |
| `wrapper/B205Tests.cpp` 438–480, 484–501 | AX-01 782 → 788, 1 655 → 1 709 états | Reprendre les 91/92/1 états ci-dessus. Ensemble vu égal à l’ensemble validé, S 735, N 6, T 47, 47 accès hôte T. Chaque nouvelle commande exige titre, rôle et valeur accessibles, zéro écart. |
| `wrapper/CoverageTests.cpp` 303–315, 415–417 | 47 → 47 | Borner uniquement la collecte T. Garder 12 configurations, 1 188 contextes, 48 contextes T, 288 menus, 48 interrupteurs et les contrôles PANIC. |
| `wrapper/R2KTests.cpp` 657, 693–721 | RK-FLT-01, 15 → 18 sélections, 30 → 36 disponibilités | Comparer les deux listes du § 1.1 en deux parties pour les trois emplacements. Conserver les cinq anciens textes et états. Exiger sur 5 CUTOFF inactif et RES actif, texte lisible, prise et numéro corrects. |
| `wrapper/U1Tests.h` 159–177, 227–230, 756–777, 2975 | U1-ETAT-01 23 → 23, U1-NOM 782 → 788 | Garder les 735 lignes des anciens sons. Vérifier les 788 liaisons réelles. Conserver l’empreinte clé/nom 0d171a6c… sur les 782 premières, puis six paires exactes dans l’ordre. Garder 4 × 13 noms, AMP et sources. |
| `wrapper/U1Tests.h` 2282–2286, 2325–2355, 2364, 2410–2414 | PROCESS 24 × 69 → 24 × 72, soit 1 656 → 1 728 | Ajouter le sixième cas à chaque filtre, avec 12 commandes hors TYPE. Ancienne série de tailles 0/12/13/15/17 intacte. 425 → 431 commandes dont 423 → 429 dans les modules, 100 sélecteurs inchangés, 296 → 299 positions clavier, liste et Undo. Garder le pire cas historique à 38 réglages et ses dimensions. |
| `wrapper/U1Tests.h` 2539–2546, 2840–2843, 2858–2908 | U1-DRAG-01 316 → 322 dans PROCESS, 527 → 533 au total | Explorer types actifs 1–5. Vérifier séparément les six nouveaux parcours de 220 px, aiguille, valeur, borne, relâchement et annulation. Garder 12/57/82/316/60 et les trois prises MATRIX. Dans la construction de la scène MATRIX historique, conserver les mêmes destinations initiales avant de tester N à part. |

### 5.1 Libellés et aides

Proposition de comptage pour `ui/r2/Labels.inc`, lignes 1–4104 intactes. Ajouter 12 occurrences P2
en fin de fichier, lignes 4105–4116. Six légendes de cadran VOWEL et SHIFT dans l’ordre du § 1.2,
trois options PROCESS « Formant » et trois options PERFORMANCE « F5 FORMANT » à l’indice 5 dans l’ordre
WT, FM, GLOBAL. Pour les anciennes options, conserver les lignes 1849–1853, 1875–1879 et 1901–1905
et les variantes V5 3506–3510, 3545–3549 et 3584–3588. Ne pas confondre les 12 occurrences avec les 6 paramètres.

| Fichier et lignes | Avant → après | Adaptation exacte |
|---|---|---|
| `wrapper/R2B2Tests.cpp` 31–39, 54–62 | ID-UNIQ 782 → 788 + 151 non paramétriques inchangés | Comparer chaque ligne de l’inventaire à la clé dans l’ordre. Conserver les empreintes des trois groupes non paramétriques, zéro mal formé ou doublon. |
| `wrapper/R2B2Tests.cpp` 68–100, 120–161, 184–196, 209–224 | LBL-TABLE 4 098 → 4 110, P1 424, P2/P3 3 674 → 3 686, options 1 279 → 1 285 | Arrêter le groupe MODULATION à 4 098. Conserver **toutes** les empreintes antérieures, notamment 106 + 296 pour PROCESS, 39 + 159 pour MODULATION et les deux états A5/V5. Vérifier les dix champs de chaque ajout, ordre, famille, occurrence, unicité, résolution de l’alias et validation. 6 commandes et 6 options nouvelles, zéro invalide. |
| `wrapper/B204Tests.cpp` 225–251, 303–323, 427–447, 553–586 | PROCESS 402 → 411 applications, 106 → 112 légendes, 296 → 299 options, 425 → 431 commandes montrées | Conserver les 402 lignes A5 puis exiger 6 commandes et 3 options effectivement affichées dans PROCESS. Conserver les 27 correspondances V5 et leur empreinte, les 31 booléens et leurs deux positions. Compter les 3 options PERFORMANCE dans leur propre famille. Borner les alias T à 47. |
| `wrapper/B204Tests.cpp` 715–764, 855–877, 889–895 | P1-APPLY 424 → 424, B204-APPLY 4 098 → 4 110 | Exiger S 735 + N 6 et les 788 noms et clés hôte. Zéro défaut de nombre d’options. P1 conserve 240 retraits, zéro absence et zéro non appliquée. Les 12 ajouts sont exigés appliqués individuellement, sans retrait ni texte hors table ajouté. Garder les conditions de réussite historiques intégrales. |
| `t5b/Editor.cpp` 1451–1469, 1477–1489, 1490–1527, 1543–1678 | T5B-HELP-01, 1 299 → 1 305 lignes physiques dans HelpTexts.inc | Garder le CSV entier à 1 298 lignes, le SHA-256 b876d2f3… des 1 299 premières lignes de la table et toutes les reconstructions C2 → A1. Isoler exactement six dernières lignes du fichier complet, comparer clés, familles et quatre champs FR/EN du § 6, puis exiger la fin. Exécuter les contrôles historiques sur le préfixe et les contrôles de composition sur les textes réels. |
| `wrapper/R2PTests.cpp` 658–686, 778–793 | RP-TXT-01, 1 297 → 1 303 textes compilés, 782 → 788 clés | Garder mot pour mot l’exigence CSV de 1 261 validées sur le bloc historique, les égalités, les sondes, les 8 sondes de l’interrupteur et les refus existants. Vérifier séparément les six textes de l’inventaire, sans créditer le CSV de six lignes fictives. Garder zéro clé sans aide sur R. |
| `wrapper/R2PTests.cpp` 815–843, 868–874 | RP-FIT-01, 5 188 → 5 212 compositions | Isoler 6 × 2 langues × 2 variantes, conserver les effectifs de chaque ancien groupe et 4 pour la seule source MATRIX. Zéro écart de boîte, coupure ou dépassement des 360 px. Vérifier aussi les lignes contextuelles dans le banc neuf. |

Le relevé 447d450e-1, lignes 494 et 648, contient **deux FAIL historiques** à surveiller ici.
B204-APPLY relève 3 absences, 0 non appliquée et 17 textes hors table. RP-TXT-01 relève 1 259 lignes validées
pour 1 261 exigées, un écart de texte et 17 commandes sans bulle. Ces constats ne deviennent jamais
des tolérances. Ne rien soustraire pour rendre le résultat vert. Exiger zéro défaut sur les ajouts,
conserver les critères historiques, rejeter toute aggravation et faire apparaître les deux détails au rapport.

### 5.2 Contrôles conservés hors des adaptations

| Lecture seule, lignes | Effectif et traitement |
|---|---|
| `wrapper/R2MTests.cpp` 1112–1129, 1194 | RM-CTL-01 suit le nombre réel de choix, 69 → 72 états. Conserver zéro commande de type manquante. Aucun changement de fichier. |
| `wrapper/R2OTests.cpp` 5059–5074, 5100–5102 | MO-RING-GAP-01 conserve 316 cadrans, 948 points et 948 prises. Le nouveau banc Interface.cpp vérifiera séparément les six cadrans, 18 points à midi et 18 prises avec annulation, zéro collision ou masque. Pas d’extension de ce fichier. |
| `t5/Support.h` 104–117 | Dans la préparation suspendue, la valeur normalisée 1 signifie le dernier choix. Ce banc conserve son exigence de suspension. Ajouter séparément dans le banc neuf la restauration explicite de Modal n° 4 et celle de Formant n° 5, sans modifier ce fichier. |
| `u1-moteur1/Render.cpp` 29–45, 60, `trajets/Rendus.cpp` 31–47, 62, `surete/Etat.cpp` 206, 234–236 | Pilotes privés du § 16 laissés à 782 sur la référence. Comparer les mêmes données dans les nouveaux pilotes Formant qui lisent les 788 fiches du candidat. Garder les 216 rendus, les 188 rendus protégés, les latences et le refus d’une altération d’un bit. |
| `manual/test_manual.py` 140–148 | Contrôle indépendant du manuel G4, 782 → 788 entrées attendues du registre si cette édition est reconstruite. Ne pas changer le manuel ni ce test dans ce lot. Ce contrôle ne fait pas partie du passage Mac du produit. |

## 6. Bulles à relire

EU correspond à **feu**. SHIFT a une octave de chaque côté. Le titre au milieu de I et U affiche **I → U**,
sans pourcentage. Le bouton conserve sa position globale. Pas d’ajout de commande TALK ou RANDOM.

### Six fiches de commande

Ajouter dans `ui/r2/HelpTexts.inc` six fiches NEXUS Micro, dans l’ordre du § 1.2. Les deux champs de nom
de chaque ligne ci-dessous sont suivis de la phrase de la commande correspondante dans sa langue.

| Ligne future | Clé | Nom FR | Name EN |
|---:|---|---|---|
| 1300 | flt.wt.vowel | Voyelle du filtre WT | WT filter vowel |
| 1301 | flt.wt.shift | Décalage des formants WT | WT formant shift |
| 1302 | flt.fm.vowel | Voyelle du filtre FM | FM filter vowel |
| 1303 | flt.fm.shift | Décalage des formants FM | FM formant shift |
| 1304 | flt.gl.vowel | Voyelle du filtre GLOBAL | GLOBAL filter vowel |
| 1305 | flt.gl.shift | Décalage des formants GLOBAL | GLOBAL formant shift |

| Commande | Phrase FR | Phrase EN |
|---|---|---|
| VOWEL | Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son. | Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound. |
| SHIFT | Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée. | Move all three resonances together. At +12 their frequencies double while the played note stays the same. |

### Cinq phrases contextuelles

Proposition en ajout seul dans `ui/r2/HelpLines.inc`, après la ligne 129. Sélection dans `ui/HelpBubbles.cpp`
pour l’emplacement visé. Garder les titres, gestes et les règles d’inactivité existantes.
Les lignes 10–12, 37–39, 80–82, 234, 258 et 282 de HelpTexts.inc restent physiquement intactes.

| Contexte | Texte FR | Texte EN |
|---|---|---|
| TYPE, compléter le choix des filtres | Formant donne au son une couleur de voyelle. Essayez une dent de scie ou du bruit. | Formant gives the sound a vowel tone. Try a saw wave or noise. |
| RES quand Formant est choisi | Montez RES pour resserrer les trois résonances et faire ressortir la voyelle. | Raise RES to narrow the three resonances and bring out the vowel. |
| KEY quand Formant est choisi | À zéro, la voyelle garde ses fréquences. Au maximum, les résonances suivent la note à partir du do central. | At zero the vowel keeps its frequencies. At maximum the resonances track the note relative to middle C. |
| CUTOFF quand Formant est choisi | Sans effet avec Formant. Utilisez SHIFT pour déplacer les résonances. | No effect with Formant. Use SHIFT to move the resonances. |
| VOWEL ou SHIFT hors Formant dans l’Inspector | Choisissez Formant pour entendre ce réglage. | Select Formant to hear this control. |

La phrase de RES spécifique remplace dans ce contexte la restriction aux seuls F1 et F3. Ne pas juxtaposer
deux explications contradictoires. Pour TYPE conserver l’énumération des cinq choix initiaux. Pour les autres
types, garder les aides historiques des commandes partagées. Aucune modification du geste ARM ni de son aide.
Vérifier sur les trois chaînes les deux langues, la lecture de la base et de la valeur modulée, la composition
avec les lignes d’état et le retour aux aides antérieures. Le texte entre les voyelles ne doit annoncer
aucun pourcentage local ni imposer de cran supplémentaire.

## 7. Preuves obligatoires de l’exception TYPE

Avant toute modification du produit, constituer sur le § 16 mesuré `447d450e`, publié `145c2eef`, les témoins
privés ci-dessous. Consigner version réellement chargée, empreinte du VST3, fréquence, taille de bloc et nom du témoin.
Garder les originaux en lecture seule et travailler sur copies. Les trois étages de preuve sont nécessaires.

| Support | Préparation sous le § 16 | Relecture exigée sur F2 |
|---|---|---|
| Codec | Produire toutes les combinaisons des 5 anciens choix sur WT, FM, GLOBAL, soit 125 triplets par portée. Archiver presets et états de morceau, avec et sans trajet. Conserver en plus les anciennes versions déjà couvertes. | Pour chacun des 500 fichiers, confronter les 3 numéros au relevé initial, les libellés, les défauts des six absents et la réécriture historique à métadonnées égales. Tester aussi le chargement depuis Formant déjà actif. Aucun numéro 5 issu de l’ancien corpus. |
| Hôte VST3 | Charger réellement le VST3 du § 16, régler les 125 triplets et sauver via l’hôte les 125 blocs d’état. Relever noms, identifiants, choix textuels, défauts et absence d’automatisation. Conserver les presets correspondants. | Dans un processus neuf, VST3 candidat identifié, restaurer chaque bloc par l’hôte et chaque preset via le produit. Lire les trois numéros par l’état décodé, puis vérifier les trois textes et valeurs hôte après traitement, avec et sans éditeur. Réenregistrer et rouvrir. Zéro substitution, zéro automatisation TYPE, six automatismes N. |
| Reason | Avant remplacement, préparer cinq morceaux témoins neufs et leurs cinq presets. Triplets WT/FM/GLOBAL dans l’ordre **0/1/2, 1/2/3, 2/3/4, 3/4/0, 4/0/1**. Capturer les trois choix et le rendu de référence, note et transport reproductibles. Chaque emplacement parcourt 0 à 4 une fois. | Dans Reason relancé sur la version d’essai, ouvrir chaque copie sans toucher aux sélecteurs. Contrôler 15 choix de morceau et 15 choix de preset, à l’arrêt et après lecture. Noter le numéro par correspondance avec le texte exact du § 1.1. Sauver une copie, relancer et répéter. Vérifier la liste d’automation de Reason, les trois TYPE indisponibles et les six réglages N accessibles. Joindre les preuves à la recette. |

Contrôle positif distinct sur le candidat, choisir 5 dans chaque emplacement isolément puis dans les trois à la fois.
Recharger son preset et son morceau v11, conserver VOWEL, SHIFT, RES, KEY, les liaisons et le numéro 5.
Contrôle négatif sur copie, une substitution de Modal par Formant doit faire échouer la comparaison.
Les preuves de rendu du § 6 du plan restent exigées, dont l’identité bit à bit des sons existants.
Un relevé VST3 ne vaut pas essai dans Reason. Si la recette Reason reste à faire à l’issue du passage Mac,
l’indiquer explicitement. Aucune adoption du § 17 avant la recette et la décision séparée du propriétaire.

## 8. Périmètre de la validation demandée

Claude est invité à valider les lignes, décomptes, textes et preuves ci-dessus, notamment le maintien des préfixes
bruts du lanceur, le découpage des 47 contrôles T et les trois extensions TYPE. Les adaptations concernent seulement
les fichiers déjà cités au § 5 du plan. Les fichiers mentionnés en lecture seule restent hors modification.
Si un autre fichier ou une autre assertion devient nécessaire, arrêt et question.

Après validation relayée, déclarer les adaptations avant mesure dans `docs/REMISE-EN-ORDRE-CI.md`.
Aucun retrait prévu. Si un retrait s’avère nécessaire, arrêt et décision explicite avant inscription datée
dans `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv`. Les témoins, seuils, `known_failures`, `expected_results`,
le lanceur et la barrière restent inchangés. Pour chacun des deux envois futurs, conserver les 705 contrôles
du passage de référence, aucun nouveau FAIL, aucune absence ni aggravation et rapport sur le commit mesuré.

**Arrêt documentaire.** L’inventaire attend la validation de Claude. Aucune déclaration de mesure ni livraison commencée.

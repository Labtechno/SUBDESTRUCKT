# U1 · Contrôles existants de SOUND DESIGN

Annexe au [plan](../U1-PLAN.md), point 10. Lecture du dépôt au 28bd2f09. Ce relevé prépare la décision. Aucun essai U1, aucun nouveau verdict, aucune suppression.

## Méthode de décompte

La première colonne des tableaux A à F recense **109 identifiants distincts** du [passage Mac de référence](../../TENSOR/PASSAGES-MAC/3399766d-1/resultats.txt). Compter les identifiants séparés par des espaces dans cette seule colonne, une fois chacun. Le périmètre comprend les contrôles qui lisent un élément refondu, traversent ses contextes pour le juger, ou dépendent de son accès. Il inclut les relevés sans seuil et les contrôles conservés tels quels. L’ouverture fortuite de l’éditeur, les calculs du moteur, les autres espaces et les comparaisons de référence communes ne suffisent pas à faire entrer un identifiant. Les bancs à la demande sans ligne RESULT sont traités à part. Les 19 échecs sont recoupés en G, sans double compte.

Les attentes à droite s’ajoutent aux clauses conservées. Même geste réel quand il existe, mêmes valeurs, transactions, signaux, cas négatifs, limites et tolérances. Seuls peuvent bouger le chemin vers la cible, le dénombrement justifié et les attentes de présentation explicitement remplacées. Aucun remplacement fonctionnel implicite. Si une cible disparaît, le test ne réussit pas par absence de cas. Garder la preuve du défaut et demander la décision correspondante en H ou dans le plan.

**Base indépendante de l’interface.** Aujourd’hui `SoundDesignView2::numSubContexts` expose 22 contextes (1 + 16 + 1 + 1 + 2 + 1). U1 en prévoit 84. WAVETABLE en a 3, FM 16 + 1 + 1, CROSS 1 + 35 + 1, PROCESS 3 × 3, MODULATION 5 + 4 + 6, MATRIX 2. Un contexte signifie une sélection de vue, sans écrire une valeur. Préparer séparément les données qui rendent une commande applicable. Tester aussi les combinaisons de vues, types, pointillés, tailles de liste et positions du séparateur hors de ce total.

Les 14 autres contextes historiques et les 4 pistes TENSOR restent fixes. Ainsi 36 passe à 98 sans TENSOR et 40 à 102 avec TENSOR. Sur 12 configurations, 432 passe à 1 176 hors TENSOR, plus les 48 existantes. Sur 24, 960 devient 2 448 au total. Pour un envoi intermédiaire, substituer seulement les pages migrées à leur terme initial. Avant chaque mesure, figer un tableau attendu par contexte, identifiant stable, famille, occurrence, variante visible, liste de valeurs discrètes et état du pilote. En déduire par addition les états explorés, alias, cibles bloquées, textes et occurrences. Joindre l’ancien total, le nouveau et la justification de chaque différence, indépendamment du parcours du produit. Aucun étalonnage sur la sortie du banc, aucun passage d’une égalité à un minimum, aucun changement de `tests/known_failures.txt`.

## A · Registre, accès, écriture et sécurité

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| UI-01w | Parcours 3 espaces × 6 adresses, 3 tailles, Inspector, titres et 47 paramètres TENSOR | Conserver ces visites et contrôler les 84 contextes dans le même éditeur, titres du registre dont ENV 1 à 4, aucun état écrit. |
| TA-07w | Clic DRONE et armement dst.gl1.arm via parcours des pages | Atteindre GLOBAL CHAIN et DESTRUCT 1. Même autorisation explicite, désarmer ne l’accorde jamais. |
| UI04-COV | 782 identifiants, 40 contextes, 2 088 états dont 300 TENSOR | 782 sur 782, 102 contextes, tous les états des pilotes recomptés, 300 TENSOR, 47 via hôte inchangés. |
| UI04-INACT | Changer chaque pilote ne réécrit aucun réglage masqué, 84 manipulations TENSOR | Même preuve à chaque bascule de type et de sélection. Inclure les commandes qui restent visibles en pointillé. |
| UI04-BIND | 782 éditions ramenées à l’état initial, 84 cas verrouillés, zéro écriture parasite | Même oracle par paramètre et chaque geste du nouveau support. Relever séparément les commandes en lecture seule et vérifier chaque refus. |
| UI04-ALIAS | 55 identifiants visibles plusieurs fois dont 47 TENSOR, lectures concordantes | Garder les 47 et recompter les autres par contexte, notamment carte X/Y, scène, grille et commande détaillée. Toutes les lectures d’une valeur doivent concorder. |
| UI04-NAV | 960 vues, 261 sélections Inspector sans écriture | 2 448 vues, mêmes sélections sans modification du document ni notification de changement de valeur. |
| UI04-CLIP | 12 configurations, 20 484 commandes hors TENSOR + 1 424, textes, parents, intersections et onglets | 1 224 visites, total hors TENSOR tiré des occurrences prévues. Zéro coupe, débordement, chevauchement ni onglet tronqué. Mesurer aussi la zone utile après défilement. |
| UI04-PANIC | PANIC visible, entier, cliquable sur les douze configurations dont 48 vues TENSOR | Identique pendant chaque changement de vue, sans retoucher la barre. |
| UI04-DECO UI04-OPS | Boutons réellement câblés, listes et actions hors registre accessibles, quatre pistes | Reprendre tous les opérateurs, banques, listes, éditions de liaison et commandes contextuelles réelles. Aucun bouton factice, aucune opération perdue. |
| UI04-RT UI04-DSP | 300 blocs de 256 échantillons, 153 600 valeurs stéréo, zéro allocation audio et différence nulle | Conserver le rendu historique et les 28 visites de piste. Faire aussi passer toutes les vues actives dans les contrôles U1 du plan sans changer ce rendu. |
| COV-R1 | Dénominateurs publiés par famille, R1 et dérogations motivées, 432 + 48 visites | 1 176 + 48. Publier chaque variation dans `docs/REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv`. Identifier les familles nouvelles et les supports remplacés. Aucune commande omise ni classée R1 par défaut. |
| ID-UNIQ LBL-TABLE | 782 identifiants de paramètres et 143 autres, ordre et unicité. 3 188 occurrences de libellés validées dont 641 options | Conserver les identifiants stables. Compter explicitement les ajouts de références d’interface et correspondances de libellés validés. Unicité, ordre et justification de chaque ancienne occurrence. |
| AX-01 | Titres du registre, rôle et valeur accessibles dans 2 088 états, 782 sur 782 | Même preuve dans les états recomptés. Les quatre noms changent partout sans toucher aux identifiants. |
| AX-03 NX-08 | Commandes actives focalisables, touches de chaque famille, cadre de focus vérifié par différence de pixels à 100 et 150 % | Conserver les cas historiques dont SYNAPTIC et ARM de PROCESS. Vérifier également tous les nouveaux supports au même niveau. |
| NC-G | Cellules et actions dans 432 + 48 visites, géométrie R1 et dérogations justifiées | 1 176 + 48. Relever les armements des neuf modules dans leurs chaînes, les actions de pages et les mêmes cas TENSOR. |
| ROB-ASYNC | Menus différés dont la liste de type de PROCESS. Destruction de la cible et de l’éditeur | Atteindre la vraie liste dans la chaîne, conserver le traitement de la file de messages, les témoins positifs et l’absence de rappel invalide. |

## B · Navigation et disposition

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| TRK-G | 12 configurations, pistes et barres entières. Pas de piste de 8 px pour un minimum de 18 px | Recompter les 1 176 + 48 visites. Mêmes dimensions minimales et exemptions justifiées, aucun texte coupé sur les deux rangées ni sur MATRIX. |
| TRK-MAP TRK-TABS | Segments réellement cliqués, valeur hôte et affichage concordants, bon onglet à 75, 100 et 150 % | Même résultat sur chaque piste maintenue, six pages, sous-onglets et vues. Maintenir le clic distinct sur TENSOR. |
| WS-S07 WS-S08 | À 1 440 avec Inspector ancré puis sur 24 configurations de largeur logique ≥ 640 px, aucun défilement horizontal interne ni externe | Chaque vue tient en largeur aux mêmes seuils. Tester les deux panneaux, les modules chargés et le séparateur. Consigner séparément les largeurs inférieures. |
| WS-S05 | Identité et parent de chaque commande stables au passage en pile puis retour | Mêmes objets avant et après redimensionnement, changement d’onglet et retour. Ne jamais substituer le seul contrôle encore visible à tout le relevé. |
| SD-SOLO-NAV WS-S01 | Six pages accessibles en mode étroit. Page, rangée et défilement conservés lors des allers-retours | Même accès aux six pages avec mémorisation locale de la sous-vue, de la sélection, du focus et du défilement interne. Aucune édition. |
| WS-S03 | Trois plaques WT, FM et GLOBAL et ordre avant ou après CROSS AUDIO | Contrôler successivement les trois chaînes et leur ordre réel avec PRE et POST. Vérifier aussi OUTPUT SAFETY, le texte du flux et l’ordre Z. Les mentions et la vue d’ensemble restent à arbitrer. |
| SD-COND SD-TYPE | Relevés sans seuil de 22 contextes et 618 choix ou interrupteurs, cartographie des paramètres conditionnels | Publier les relevés sur les 84 contextes et tous les pilotes, distinguer caché, visible inactif et modifiable. |
| SD-TYPE-K | Neuf sélecteurs de type, focus et position conservés, commandes communes non recréées | Tester les neuf dans leur onglet, y compris les modules denses. Même conservation du focus, de la commande et de sa position. |
| MOUNT-TAB | Visite des onglets puis 60 rafraîchissements, aucune image de monture conservée hors vue | Même critère sur chaque page, sous-onglet, vue et éditeur visible. |
| RM-TAB-01 | Six pages, une seule rangée, exceptions de contexte FM et OPTIONS | Six pages dans le même ordre. Deux niveaux pour les cinq premières et filtres sans sous-onglets pour MATRIX. Ne pas confondre 84 sélections techniques et 16 présentations principales. |
| RM-LAY-01 | Quatre pages à 1 440 × 900 et 1 920 × 1 200, PROCESS en F4 + Y1 + D2, 14 commandes au minimum observées, seuil codé strictement positif, sans défilement ni coupe | Vérifier les six pages, chaque onglet et tous les types denses, sans défilement de page, collisions ni coupe. Seule la liste de MATRIX défile au nominal. Conserver le seuil et vérifier en plus le recensement exact de chaque présentation. |
| RM-LAY-02 | 1 180 × 760 et 960 × 640, changement de type, vertical seul, tout atteignable | Même exigence pour chaque sous-vue et type, y compris pendant la redistribution. |
| RM-CTL-01 | Inclusion des 239 paramètres du témoin historique, 296 atteints dans la vue en place, 69 états des neuf modules, écriture et Undo | Conserver les deux ensembles complets par identifiant et les 69 états. Tester chaque paramètre sur la vraie cible, une paire début/fin et retour exact. |
| SD-FOCUS | Première et dernière commandes rotatives de cinq pages par événements JUCE | Préserver ces dix cas et couvrir toutes les sous-vues à boutons, y compris AMOUNT de MATRIX. |
| SD-RESIZE | En plein glisser dans PROCESS, 1 440 × 900 vers 1 000 × 700 et passage de colonnes à pile | Même geste pendant le passage du module à sa disposition étroite. Continuité et fin unique même sans ancienne pile. |
| SD-TYPE-GEST PB-N3 | Pendant un glisser, automatisation du filtre WT 1 → 2 ou disparition de dst.wt1.d2.speed | Dans WT CHAIN, même identité pour le paramètre qui reste et fin exacte du geste disparu. Aucun geste orphelin. |
| WS-E07 ENG-NAV WS-E03 S-TAB-01 | Ancienne adresse 2 d’ENGINEERING redirigée vers SOUND DESIGN › MATRIX | Même redirection et mêmes commandes. Ne recréer ni outil ni page dupliquée. |
| S-SAME-01 | L’inventaire d’ENGINEERING inclut les clés de MATRIX, dont CARTES, EDITER, recherche et + Add link | Cartographier les clés anglaises et l’accès à l’édition. Aucune commande disparue ou ajoutée sans justification. Voir C5. |
| S-TXT-01 | Recherche d’identifiants internes dans les textes de neuf visites, y compris l’adresse 2 | Même interdiction dans les libellés renvoyés par MATRIX et dans les vues d’ENGINEERING. |

## C · Écrans, télémétrie et coût

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| TEL-INV | 55 champs, 91 lectures dans 13 fichiers réconciliées avec l’inventaire | Même émission du moteur. Documenter chaque lecture déplacée ou ajoutée dans [l’inventaire](../../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv) et figer les nouveaux totaux. Zéro lecture orpheline. Le préfixe de 89 lignes est scellé par SHA-256 et suivi de deux lectures protégées. Garder ces accès ou demander un accord distinct avant de déplacer un accès scellé. |
| TEL-SRC | 85 occurrences, dix types, sources présentes et bons prélèvements | Parcourir les 84 contextes dans le même contrôle. Chaque lecture a une origine vérifiable, les calculs locaux ne passent jamais pour des mesures. |
| TEL-CD | CD-03 à 08, aucune lecture interdite de niveau ou d’étape d’enveloppe. Ordre Z calculé, distinction « NOT arbitrated » et « Same domain » | Ouvrir TRANSFORM au lieu de l’adresse 1/0/3. Conserver les couples Fold/Warp et de même domaine, la distinction, la provenance et les autres interdits. Décision sur le texte de Z avant migration. |
| RG-INV | 17 contextes nommés × jeu, repos, masqué. Relevé sans seuil | Corriger les anciennes adresses ENGINES, PROCESS et MODULATION en visant les bonnes pages et les 84 contextes. Même cadence, coûts, régions et reconstructions relevés. |
| RG-OFF | En mode OFF, pas d’activité réseau ni de repère effectif, barre et états utiles toujours actifs | Même séparation sur tous les nouveaux écrans. Ne pas confondre OFF de réactivité et OFF de TENSOR. |
| RG-HIDE RG-REST | 30 rafraîchissements, aucune invalidation ou reconstruction si masqué, au plus une invalidation au repos | Même mesure sur toutes les pages et vues, avec les sélections inactives réellement masquées. |
| RG-FLOW | Panneau SIGNAL FLOW à 124 px de haut, largeurs 1 114, 1 424, 934. Conformité, activité locale, repos, OFF, PRE/POST, mode et type dès le prochain rafraîchissement | Mesurer la vue de production validée aux trois tailles, maintenir toutes les clauses fonctionnelles. Les dimensions nécessitent la réponse sur la vue d’ensemble. |
| RG-COST-P | Coût de réactivité du panneau, trois largeurs × deux densités, 30 mesures après trois de chauffe. Verdict Mac à 2 ms | Même protocole et même seuil sur la vue validée. N’utiliser ni une image inerte ni le témoin de dessin isolé. |
| RI-HOLD-02 RI-HOLD-05 | Chiffre tenu avec HOLD commun à la barre, à l’Inspector et au flux. Barre rapide du flux à la crête du dernier bloc | Même maintien de 1 000 ms, même expiration et même indépendance de la barre rapide, même règle de rouge. Le panneau manque au dessin. |
| RI-INSP-05 | Médiane de cinq rendus à 1 440, Inspector ouvert puis fermé, quatre espaces. Relevé | Relever la nouvelle page WAVETABLE dans les deux conditions, sans déduire un verdict de ce relevé. |
| RM-COST-01 | Ancien parcours de quatre pages, 60 rafraîchissements au repos, zéro repeint hors animation autorisée et coûts publiés | Tous les sous-onglets, aucun repeint ajouté au repos. Conserver les exclusions précises, dont les repères LFO limités à 5 px, et publier les médianes. |
| MO-COST-01 | Anneaux actifs, zéro repeint inutile en 60 rafraîchissements, mesures de dessin | Répéter sur les vrais boutons et les vues qui les exposent. Mêmes témoins et mêmes limites. |

## D · FM, PROCESS et MODULATION

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| FM-INTERACTIONS | 40 contrôles, seize profondeurs, dix structures, sélection sans effet sonore, glisser, annulation et retour depuis MATRIX | Cibler NETWORK et sa liaison choisie. Même preuve pour les seize emplacements, y compris les boucles et l’abandon d’un glisser. |
| RP-TOPO-01 | Flèches sur les deux listes FM, aperçu neutre puis application exacte et un Undo dans SOUND DESIGN, choix direct dans ENGINEERING | Conserver ces deux parcours séparés. Si un support de choix manque, demander sa place avant tout remplacement. |
| RM-FLOW-01 | 18 clics sur neuf étages en PRE puis POST, ouverture de la bonne liste, type et réglages, gestes appariés | Tester chaque accès historique sur la vue à valider et les mêmes neuf sélecteurs dans les trois chaînes. Un changement de vue seul ne choisit pas un type. |
| PB-02d ENV-11 | Destruction en cours de geste, puis cinq poignées × cinq interruptions, geste fermé et prochaine opération annulable | Sélectionner la bonne vignette avant chaque opération. Garder les 25 cas et la destruction réelle, aucune fin manquante ou en trop. |
| RI-ENV-01 | Cinq enveloppes × trois tailles, 2 910 cas, corps 9,5 px, titres, texte et poignées | Même matrice sur les cinq sélections successives. Les vignettes ne remplacent pas l’éditeur actif pour cette mesure. |
| RM-ENV-01 | 65 graduations, temps LIN et EXP, 50 points tirés, tolérance de 1 px, pentes, hôte, Undo | Rejouer sur AMP puis ENV 1 à 4 avec les mêmes identifiants. Même zoom manuel par enveloppe, aucun débordement. |
| MM3-04 | Cinq éditeurs, quinze poignées de courbure, sens du déplacement et retour Undo | Trois poignées par sélection sur cinq sélections, mêmes signes et valeurs restaurées. |
| ENV-EFF-01 | Courbe jouée absente sans modulation, conforme au moteur sinon, courbe de base et poignées fixes | Même contrôle pour les cinq éditeurs successifs. Le son intérieur ne déplace ni le contour ni les points. |
| ENV-PLAY-02 | Trente points sur six étapes des cinq enveloppes, aucun au repos, trace à 1,5 px et position à 1 px au plus | Mêmes limites et mêmes instants pour chaque sélection. Ne pas substituer une animation estimée à une position connue. |
| EC31-KB | 25 vérifications au clavier, composant isolé puis éditeur Custom réel, focus, ordre de Tab et application au processeur | Sélectionner LFO 1 et sa forme Custom. Conserver les mêmes assertions et le relevé EC-43 sur le nombre de transactions Undo, sans transformer un relevé en garantie. |
| RM-LFO-01 | Formes 0 à 4 comparées au moteur, Custom visible seulement si choisi, dessin à huit points, phase et valeur publiées | Sélectionner chaque LFO et ses cases de forme. Conserver les 16 cas de visibilité, les essais de dessin et toutes les séries numériques, dont 1 440 mesures à la phase publiée. |
| MM4-05 | Quatre boutons OPTIONS, bascule indépendante sans écriture, accessibilité et géométrie à quatre tailles | Six réglages et quatre options ensemble pour chacun des quatre LFO, aucune bascule. Conserver toutes les commandes et clauses géométriques. C1 pour les seules assertions devenues sans objet. |

## E · Liaisons et MATRIX

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| MO-RING-01 MO-RING-02 | Extrémité effective à 1 px au plus. Profondeur normale et fine à 0,001 près, un Undo, base inchangée | Repérer WT X et tous les formats réels avec leur nouvelle géométrie. Conserver aussi les témoins XL et S et les quatre liaisons. |
| MO-RING-GAP-01 | Boutons à trois liaisons, espace ≥ 1,5 px, limites de commande, nom et contour de DEC | Mesurer toutes les présentations, y compris DEC après sélection de l’enveloppe. Même plancher de population, aucune collision, conserver le relevé des traversées. |
| MO-ALT-01 MO-ALT-02 | Alt et Maj en cours de geste, première liaison ou anneau le plus proche, douze cas de proximité | Même sélection physique sur le bouton refondu, sans saut, autre liaison et base inchangées. |
| MO-POL-01 GEST-FINE-01 | Maj + Alt et menu de polarité. Maj pris et relâché sur bouton produit, PLASMA, champ et anneau | Mêmes parcours, précision et polarité sans modifier la base de l’anneau ni introduire de saut. |
| MO-DND-01 | Six sources Y2 dans PROCESS, cinq cibles et 105 dépôts, vérification des routes et de leur annulation | Rechercher les deux Y2 dans chacune des trois chaînes puis répéter tous les dépôts. Ne pas réintroduire de poignées de MODULATION. |
| MO-MENU-01 MO-LIM-01 | Menu complet. Compteur de MODULATION à 0, 5, 63, 64. Refus explicite à 64 et ajout de la dernière à 63 | Même menu et mêmes refus. Préserver la preuve du compteur dans MODULATION tant que son emplacement n’a pas été arbitré. |
| MO-DUP-01 MO-DUP-02 | Cinq chemins de création et trois chemins d’édition, doublons refusés sans transaction, témoins libres acceptés | Mêmes chemins par les nouvelles cellules, sélecteurs et + ADD LINK. Garder le menu, le dépôt, l’Inspector et les témoins de table. |
| RT-MENU-01 RT-GRIP-01 | Menus des quatre espaces sans identifiant interne, une redirection, aucune poignée de source par défaut sur PERFORMANCE et SOUND DESIGN | Inspecter chaque sélection. Conserver les menus TENSOR inchangés et l’absence de poignées par défaut. Les prises de MATRIX ne sont pas les anciennes poignées de MODULATION. |
| MX-TAB-01 | Six pages et MATRIX au sixième rang. Jeux de 0, 1, 32, 64 liens, 97 lignes dans l’ordre et sept cellules exactes | Mêmes jeux et mêmes sept données en liste, contrôlées jusqu’en bas, dans les présentations prévues. Aucun nom interne. |
| MX-EDIT-01 | Deux modes, 32 opérations réelles dont quantité saisie et tirée, VIA et part, mode, courbe, lissage, rythme, verrou, suppression, ajout et clavier | Répartir uniquement leur accès entre liste, SETTINGS et éditeur de courbe. Conserver les chemins existants, les menus complets et le retour exact par Undo. |
| MX-SYNC-01 | Ligne → focus, câble → ligne visible, sélection de source, changements externes et Undo | 20 sélections depuis la liste, 64 depuis les câbles, 192 vérifications par source. Toujours amener la ligne entière en vue à chaque position de séparation, garder ou effacer exactement la sélection. |
| MX-NAV-01 | À 1 440 et 960, clic vers WT, MODULATION ou PROCESS, commande visible encadrée. Destination sans commande signalée sur place | Atteindre la bonne sous-vue et sa bonne sélection avant le défilement et l’encadrement. Garder les deux témoins négatifs. |
| MX-LAY-01 | 4 fenêtres × 3 zooms × 1 ou 64 liens, textes longs, sept en-têtes et cellules entiers, réseau ≥ 240 × 180, aucun défilement latéral | Rejouer les 24 cas et chaque position du séparateur. Toute ligne atteignable, en-têtes et compteur entiers, conserver le minimum réseau. C3 si incompatible avec la vue réduite. |
| MX-NET-01 | 128 libellés de liens sélectionnés sur deux tailles, format et vocabulaire, aucune collision, ENGINEERING identique | Garder une identification exacte des 64 sélections sur chacune des deux tailles. Vérifier la pastille et l’identification complète. C4 si le câble ne porte plus le libellé complet. |
| MX-COST-01 | 64 liens, 60 rafraîchissements au repos, zéro invalidation. Médiane de 30 dessins pour 1 et 64 liens en ×1 et ×2, réseau seul à 2 ms | Même protocole aux deux densités. Publier page et réseau séparément, ne pas confondre cible physique NN-25 et verdict sur le repos. |
| T2-UI-01 | 37 sources en huit familles, TENSOR A–D dans MATRIX, anneaux, bulles, Inspector et télémétrie | Maintenir le témoin explicitement sur ON et toutes les vérifications, notamment la navigation depuis les quatre sources et leurs emplois en VIA. |

## F · Langue et aide

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| P1-APPLY B204-APPLY | Table des 3 188 occurrences, sous-ensemble P1, application réelle de chaque libellé et aucun texte hors table | Relier chaque ancienne occurrence au lexique validé, identifier les ajouts et les éventuels retraits documentés. Vérifier les 735 paramètres son et le bloc TENSOR intact. |
| Z-NAMES | 18 options de Z, noms exacts et entiers dans leurs sélecteurs | Même liste en TRANSFORM, textes complets et choix exacts sur le composant validé. |
| M1-APPLY MICRO-COLON | 211 propositions M-1 et audit des littéraux, aucun français résiduel à l’écran ni espace française avant deux-points | Mêmes contrôles, textes visibles U1 anglais, aides françaises exclusivement dans le circuit prévu. Garder les constats extérieurs au lot. |
| RI-TIP-01 RI-TIP-02 RI-TIP-03 | 240 contextes, composition et mesure, plus grande bulle aux quatre coins et au centre à 960 × 640, relevé de l’ancien calcul | 612 contextes dont 24 TENSOR. Aucune dernière ligne coupée, aucune sortie de fenêtre, même relevé comparatif. |
| RP-TXT-01 | 1 075 entrées validées et compilées, 782 paramètres, aide bilingue de chaque cible, total attendu de sondes hors interrupteur 2 167 | Figer le nouveau total après validation du CSV et décompter indépendamment les surfaces, sous-zones et variantes. Zéro absence, différence, texte non traduit ou identifiant interne. |
| RP-FIT-01 | 4 300 compositions, quatre variantes par texte, plafond de 360 px, état complet du bouton modulé | Quatre variantes par entrée du nouveau corpus, mêmes limites, mêmes vérifications TENSOR et sources. |
| RP-GEST-01 | Dispatch JUCE de 80 gestes sur 31 familles avec aide, dont FM, SIGNAL FLOW, enveloppes, LFO et MATRIX | Ouvrir les bons onglets, viser les points et cellules réels. Tous les gestes et toutes les familles restent requis, aucune validation par clic direct sur une fonction. |
| RP-OFF-01 | Aide désactivée sur 1 543 cibles, 452 sondes locales, pas de bulle composée intempestive | Recompter les vrais supports et comparer chaque cas à sa propre infobulle, conserver les vérifications de HELP local et global. |

## G · Les 19 échecs historiques

[Historique de la barrière](../../REMISE-EN-ORDRE-CI.md) recoupé avec les lignes RESULT du passage cité en tête. **14 contrôles concernent la disposition ou les textes de SOUND DESIGN**, dont neuf directement et cinq à l’échelle de l’interface. Pour ces cinq, la présence de SOUND DESIGN dans l’échantillon ne prouve pas l’origine de chaque défaut. Les cinq autres échecs n’ont pas de correction de disposition attendue dans U1. BL-FLUID-01, intermittent dans le journal, passe sur cette référence et ne s’ajoute pas aux 19.

| Identifiant | Constat antérieur | Ce qu’U1 peut corriger ou décision nécessaire |
|---|---|---|
| UI04-CLIP | 646 troncatures, 68 sorties du parent, 36 chevauchements. Premiers cas sur LFO 1, ENV FM et AMP | Direct. L’éditeur unique et les réglages redistribués doivent éliminer ces collisions. Vérifier les autres vues séparément. |
| RG-FLOW | 18 écarts, dont 1 114 × 160 au lieu de 1 114 × 124 | Direct. Décision sur le panneau manquant, puis remplacement des cotes par le dessin validé, sans supprimer les mesures d’activité. |
| RI-HOLD-02 | Deux écarts de texte et de HOLD dans SIGNAL FLOW | Direct. Décision sur l’emplacement. Rétablir l’affichage tenu commun, sans retirer le témoin. |
| RI-HOLD-05 | Un écart sur la barre rapide non rouge attendue pour le bloc courant | Direct. Même décision. La mesure doit suivre le bloc même quand le chiffre reste tenu. |
| B204-APPLY | Quatre absences dont sound.tab.engines, 17 libellés non appliqués dont CHAR M, 46 hors table dont CURVE | Direct. Raccorder les deux pages issues d’ENGINES et chaque occurrence au lexique. Décider tout manque, sans blanchir le reste. |
| RP-GEST-01 | Un écart au glisser temps/niveau sur l’écran d’enveloppe | Direct. Rejouer le geste sur l’éditeur agrandi. S’il persiste, distinguer ciblage et défaut du geste par les événements reçus. Aucun retrait. |
| MX-SYNC-01 | 56 écarts sur 64 liens choisis, dont 46 initialement hors de la première vue | Direct. La mise en vue automatique décidée le 18 décembre vise ce défaut. Vérifier aussi après filtrage et déplacement du séparateur. |
| MX-LAY-01 | 168 en-têtes coupés, 168 sorties de plaque, 12 cas inatteignables | Direct. La liste à défilement et la séparation doivent les corriger. Décision C3 si le minimum réseau ne tient pas. |
| MX-COST-01 | 120 zones invalidées en 60 cycles, réseau ×2 à 18,28 ms | Direct. Limiter les repeints et mesurer. La disposition seule ne garantit ni repos ni coût. Si la limite résiste, présenter le profil et demander la suite. |
| TRK-G | 18 textes coupés et 108 motifs de gabarit à 8 px pour 18 demandés | Transversal. Corriger les pistes et rangées U1. Ventiler les autres cas et demander un lot distinct si besoin. |
| MO-RING-GAP-01 | 206 boutons, 93 débordements, 150 problèmes de nom, 91 traversées signalées | Transversal. Donner aux anneaux et au nom leur propre place sur les boutons U1. Conserver les résultats des autres espaces. |
| M1-APPLY | Proposition absente sur la bibliothèque de presets, audit français résiduel | Transversal. Appliquer le lexique sur les six pages. Bibliothèque hors U1, autre décision si correction souhaitée. |
| MICRO-COLON | 21 espaces françaises avant deux-points, premier cas dans PresetLibraryPanel | Transversal. Zéro nouvel écart dans les libellés anglais. Ne pas modifier le navigateur de presets. |
| RP-TXT-01 | Écart ui.bar.presets, 44 cibles sans bulle sur 2 151, premier exemple dans ENGINEERING | Transversal. Raccorder toutes les cibles U1 au CSV validé. Barre et ENGINEERING exigent un accord distinct. |
| ENG-TEXT | 26 littéraux français résiduels, premier dans le processeur | Hors disposition. Ce banc lit aussi ModMatrix.cpp. Le relancer au renommage en conservant la traduction existante, sans corriger le processeur. |
| BAR-R1 | 80 éléments de barre hors gabarit | Hors lot. L’affichage de la barre au-dessus de SOUND DESIGN ne change pas sa responsabilité. |
| HUD-CTX | 693 727 pixels différents, exemple dans DIAGNOSTICS | Hors lot. Les vues vérifiées sont PERFORMANCE, ENGINEERING et TENSOR. |
| BL-COST-01 | BANK LAB à 2,88 ms | Hors lot. Garder les 2 ms et le relevé propre à BANK LAB. |
| S-COST-01 | SETUP à 2,85 ms et TOOLS à 4,16 ms | Hors lot. Garder les 2 ms et les deux mesures. |

Pour chaque futur passage, présenter les écarts par vue et les verdicts bruts, même si le juge Mac reconnaît le défaut historique. Un ancien FAIL global peut cacher une régression locale. Exiger zéro nouveau défaut U1 et vérifier chaque correction revendiquée sur les cas nommés avant de l’annoncer.

## H · Questions de contrôle au propriétaire

Le [registre des retraits](../../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv) reste inchangé. Pour toute clause devenue sans objet, y noter après réponse seulement le critère et sa partie, le lot, le fichier, la date et la citation exacte de la décision, puis le contrôle de remplacement. Garder le reste du critère sous son identifiant et le témoin historique quand il reste applicable. Un refus ou un conflit fonctionnel suspend la migration concernée. Les questions du plan sur SIGNAL FLOW, l’ordre Z et le compteur de liaisons conditionnent aussi RG-FLOW, RM-FLOW-01, RI-HOLD-02/05, RP-GEST-01, WS-S03, TEL-CD et MO-LIM-01. Aucune de leurs fonctions ne se retire par simple changement de dessin.

| Question fermée | Choix A | Choix B |
|---|---|---|
| C1. MM4-05, peut-on retirer uniquement la bascule et l’état coché des quatre boutons OPTIONS que vous avez supprimés ? | Oui, contrôler à la place les dix réglages visibles par LFO et conserver l’indépendance, l’accessibilité et la géométrie (Recommandé) | Suspendre cette adaptation pour relecture |
| C2. Quand un dessin remplace une liste ou une cellule par un sélecteur, comment traiter les essais de l’ancien composant, notamment X BOUND, ARM et FILTER TYPE ? | Garder les essais du composant isolé et exiger les mêmes valeurs, accès clavier et annulations sur le vrai sélecteur. Remplacer uniquement la recherche de l’ancien support après validation (Recommandé) | Suspendre la migration de ces supports pour relecture |
| C3. Si la position haute de la séparation ne laisse pas 240 × 180 au réseau, quelle suite retenir pour MX-LAY-01 ? | Faire redessiner cette position avec le minimum conservé (Recommandé) | Reporter cette position et son codage jusqu’à un dessin validé |
| C4. La pastille AMOUNT remplace le grand texte de chaque liaison. Où vérifier les données complètes de MX-NET-01 ? | Contrôler ensemble la pastille, la ligne et la carte choisies, avec source, destination, quantité, courbe et état identiques (Recommandé) | Demander un dessin conservant le libellé complet sur le câble |
| C5. Si les réglages de MATRIX sont accessibles directement, peut-on retirer uniquement l’attente d’un bouton EDITER distinct dans S-SAME-01 et le parcours associé ? | Oui, exiger l’accès direct à toutes les mêmes opérations et l’inventaire intégral (Recommandé) | Demander un dessin avec l’accès EDITER distinct |

## I · Liste fermée des bancs à adapter après accord

**26 fichiers sous `tests/wrapper/`**, dont 18 fichiers .cpp et huit en-têtes. Limiter chaque modification au repérage, à l’inventaire ou à la disposition précisés ci-dessus. Dans les fonctions mixtes, laisser les assertions fonctionnelles intactes. Les bancs génériques qui suivent automatiquement les sélections ou la redirection, en particulier `R2ETests.cpp`, restent inchangés.

| Fichier | Fonctions concernées et limite de l’intervention |
|---|---|
| SoundTabs.h | `soundTab`, `soundTabOld` et correspondance de sous-vue par nom. Conserver la lecture des anciens témoins et refuser une cible de production absente. |
| WrapperTests.cpp | `testUiCoherence` et `testTransportWrapper`, parcours et accès au véritable ARM global. |
| Ui04Tests.cpp | `testUi04Coverage`, `testUi04Layout`, `testUi04Runtime`, `testUi04Operations` et leurs parcours de contextes. |
| CoverageTests.cpp | `testCoverageR1`, classement et dénombrement des familles. |
| B204Tests.cpp | `testB204Application`, `testB204Microcopy`, correspondances des occurrences et variantes. |
| B205Tests.cpp | `testB205Accessibility`, décompte AX-01 et recherche des cibles AX-03/NX-08. Garder les analyses lexicales. |
| B206Tests.cpp | `telemetryInventory`, `testB206Telemetry`, inventaire et accès à Z. Conserver les empreintes des lectures protégées. |
| R2B2Tests.cpp | `testR2B2Foundation`, décompte exact des nouvelles occurrences approuvées. |
| GestureTests.cpp | `runTrackContract`, `runEnvelope`, `runEnvelopeClose`, `runSoundFocusV2`, `runSoundResizeV2`, `runSoundTypeGesture`, `runNexusCut`. |
| NeuralCellTests.cpp | `testNeuralCellIntegration`, dénominateurs et identification des cellules maintenues. |
| R2DTests.cpp | `wsLayoutV2`, `soloNavV2`, `wsContextOrderV2`, `testR2DTypeChange`, `testR2DConditional`, `testR2DCurveKeyboard`, `testR2DMountTab`. |
| R2FTests.cpp | `testR2FAsync`, sélection de la liste de type de destruction avant ouverture différée. |
| R2GTests.cpp | `testR2GInventory`, `testR2GProdA`, `testR2GProdB`, répertoire des contextes et limites du panneau à valider. |
| R2ITests.cpp | `testTooltips`, `testEnvelopeV2`, `testPeakHold`, `testInspector` pour les relevés. |
| R2MTests.cpp | `testR2MEnvelope`, `testR2MLfo`, `testR2MFlow`, `testR2MLayout`, `testR2MControls`, `testR2MCost`. |
| R2OTests.cpp | `testR2ORings`, `testR2ORingDrag`, `testR2ODragDrop`, `testR2OMenu`, `testR2OLimit`, `testR2OCost`, `testR2OAlt`, `testR2OPolarity`, `testGestFine`, `testR2OAltNearest`, `testR2ONoDuplicate`, `testNoDuplicateByEdit`, `testRingGap`, `testMM3Handles`, `testEnvEffectiveTrace`, `testEnvPlayhead`, `testMM4Options`. Pour MATRIX, `testR2OMatrixTable`, `testR2OMatrixEdit`, `testR2OMatrixSync`, `matrixNavigation`, `testR2OMatrixLayout`, `testR2OMatrixNetWords`, `testR2OMatrixCost`, `probeTensorMatrix` et les accès de `RigO`. |
| R2PTests.cpp | `scopeContexts`, `testR2PText`, `checkBubbleFit`, `testR2PGestures`, `testR2PTopology`, `testR2POff`. |
| R2STests.cpp | `testS7Same01`, uniquement les clés de MATRIX renvoyées à l’adresse 2. |
| R2TTests.cpp | `testMenuT`, `testGripT`, parcourir les sélections de SOUND DESIGN. |
| FmInteractionTests.h | `testFmInteractions`, vue NETWORK et retour par les seize profondeurs. |
| CrossLeverTests.h | `testCrossLevers`, 39 leviers vérifiés successivement, quatre directs et 35 par la carte. Garder les essais de choix, banque et aperçu FM. |
| CrossOffTests.h | `testCrossOff`, viser chaque direction, chaque liaison et AUDIO dans le même état. |
| DaWorkflowTests.h | `testDayWorkflow`, parcours de toutes les pages. Garder banques, processus, cinq zooms manuels indépendants, 64 liens, stabilité du cadrage et navigation clavier des familles. |
| ModRingDayTests.h | `testDayModRings`, viser X dans TABLE & POSITION et le ratio dans TUNING & SOURCE, trois liaisons. |
| OffKnobLockTests.h | `testOffKnobLock`, répartir les cibles X/Y, Z et profondeur WT→FM, mêmes refus, maintien des valeurs et réactivation. |
| WtAxisOffTests.h | `testWtAxisOff`, viser la bonne commande de chaque axe en conservant les témoins PERFORMANCE. |

Les six derniers sont des bancs ciblés à la demande sans identifiant RESULT dans le passage de référence. Ajouter à la vérification, sans modifier leurs fichiers, `testPresetBrowser` (retour au contexte après fermeture), `testRandomTools` (navigation sans écriture), `tests/perf/Gc01Bench.cpp` (coûts des vues), les témoins isolés SD-PT01-INV, BEZEL-ID, RG-MOCK et RG-COST, et les vérifications de la langue, des menus et des noms. Leurs fonctions restent en place. Conserver aussi la barrière complète, les contrôles d’état, les vérifications du fil audio et le contrôle de l’inventaire des identifiants.

**Renommage seul, hors des 109.** `tests/t5b/Editor.cpp`, fonction `registry` de T5B-REG-01, vérifie les empreintes SHA-256 des préfixes à 735 et 781 paramètres. Les deux préfixes de `ParamTable.inc` changent matériellement. Vérifier les octets contre les originaux après inversion strictement limitée aux noms autorisés, puis les nouvelles empreintes indépendantes et les deux générations. Préserver les quatre autres empreintes et les deux fichiers d’identifiants. Le même contrôle d’origine se retrouve dans `tools/gen_params.py`, `tools/passage-mac/passage-mac.sh` et `.github/workflows/arch-g4.yml` avec les objets Git des 742 et 788 premières lignes. Aucun changement de juge, limite, historique ou référence par simple réenregistrement du résultat. Appliquer les conditions du sous-lot de renommage avant toute adaptation.

# U1 · Contrôles existants de SOUND DESIGN

Annexe au [plan](../U1-PLAN.md), point 10. Lecture initiale au 28bd2f09, actualisée au aa91fddf. Le § J précise les anciennes attentes et les remplacements soumis à validation. Ce relevé prépare la décision. Aucun essai U1, aucun nouveau verdict, aucune suppression.

## Méthode de décompte

La première colonne des tableaux A à F recense **109 identifiants distincts** du [passage Mac de référence](../../TENSOR/PASSAGES-MAC/3399766d-1/resultats.txt). Compter les identifiants séparés par des espaces dans cette seule colonne, une fois chacun. Le périmètre comprend les contrôles qui lisent un élément refondu, traversent ses contextes pour le juger, ou dépendent de son accès. Il inclut les relevés sans seuil et les contrôles conservés tels quels. L’ouverture fortuite de l’éditeur, les calculs du moteur, les autres espaces et les comparaisons de référence communes ne suffisent pas à faire entrer un identifiant. Les bancs à la demande sans ligne RESULT sont traités à part. Les 19 échecs sont recoupés en G, sans double compte.

Les attentes à droite s’ajoutent aux clauses conservées. Même geste réel quand il existe, mêmes valeurs, transactions, signaux, cas négatifs, limites et tolérances. Seuls peuvent bouger le chemin vers la cible, le dénombrement justifié et les attentes de présentation explicitement remplacées. Aucun remplacement fonctionnel implicite. Si une cible disparaît, le test ne réussit pas par absence de cas. Garder la preuve du défaut et demander la décision correspondante en H ou dans le plan.

**Base indépendante de l’interface.** Aujourd’hui `SoundDesignView2::numSubContexts` expose 22 contextes (1 + 16 + 1 + 1 + 2 + 1). U1 en prévoit 85. WAVETABLE en a 3, FM 16 + 1 + 1, CROSS 1 + 35 + 1, PROCESS 3 × 3 + FULL CHAIN, MODULATION 5 + 4 + 6, MATRIX 2 (OVER TIME et CURVE, indépendamment de la présentation unique TABLE). Un contexte signifie une sélection de vue, sans écrire une valeur. Préparer séparément les données qui rendent une commande applicable. Tester aussi les combinaisons de vues, types, pointillés, tailles de liste et positions du séparateur hors de ce total.

Les 14 autres contextes historiques et les 4 pistes TENSOR restent fixes. Ainsi 36 passe à 99 sans TENSOR et 40 à 103 avec TENSOR. Sur 12 configurations, 432 passe à 1 188 hors TENSOR, plus les 48 existantes. Sur 24, 960 devient 2 472 au total. Pour un envoi intermédiaire, substituer seulement les pages migrées à leur terme initial. Avant chaque mesure, figer un tableau attendu par contexte, identifiant stable, famille, occurrence, variante visible, liste de valeurs discrètes et état du pilote. En déduire par addition les états explorés, alias, cibles bloquées, textes et occurrences. Joindre l’ancien total, le nouveau et la justification de chaque différence, indépendamment du parcours du produit. Aucun étalonnage sur la sortie du banc, aucun passage d’une égalité à un minimum, aucun changement de `tests/known_failures.txt`.

## A · Registre, accès, écriture et sécurité

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| UI-01w | Parcours 3 espaces × 6 adresses, 3 tailles, Inspector, titres et 47 paramètres TENSOR | Conserver ces visites et contrôler les 85 contextes dans le même éditeur, titres du registre dont ENV 1 à 4, aucun état écrit. |
| TA-07w | Clic DRONE et armement dst.gl1.arm via parcours des pages | Atteindre GLOBAL CHAIN et DESTRUCT 1. Même autorisation explicite, désarmer ne l’accorde jamais. |
| UI04-COV | 782 identifiants, 40 contextes, 2 088 états dont 300 TENSOR | 782 sur 782, 103 contextes, tous les états des pilotes recomptés, 300 TENSOR, 47 via hôte inchangés. |
| UI04-INACT | Changer chaque pilote ne réécrit aucun réglage masqué, 84 manipulations TENSOR | Même preuve à chaque bascule de type et de sélection. Inclure les commandes qui restent visibles en pointillé. |
| UI04-BIND | 782 éditions ramenées à l’état initial, 84 cas verrouillés, zéro écriture parasite | Même oracle par paramètre et chaque geste du nouveau support. Relever séparément les commandes en lecture seule et vérifier chaque refus. |
| UI04-ALIAS | 55 identifiants visibles plusieurs fois dont 47 TENSOR, lectures concordantes | Garder les 47 et recompter les autres par contexte, notamment carte X/Y, scène, grille et commande détaillée. Toutes les lectures d’une valeur doivent concorder. |
| UI04-NAV | 960 vues, 261 sélections Inspector sans écriture | 2 472 vues, mêmes sélections sans modification du document ni notification de changement de valeur. |
| UI04-CLIP | 12 configurations, 20 484 commandes hors TENSOR + 1 424, textes, parents, intersections et onglets | 1 236 visites, total hors TENSOR tiré des occurrences prévues. Zéro coupe, débordement, chevauchement ni onglet tronqué. Mesurer aussi la zone utile après défilement. |
| UI04-PANIC | PANIC visible, entier, cliquable sur les douze configurations dont 48 vues TENSOR | Identique pendant chaque changement de vue, sans retoucher la barre. |
| UI04-DECO UI04-OPS | Boutons réellement câblés, listes et actions hors registre accessibles, quatre pistes | Reprendre tous les opérateurs, banques, listes, éditions de liaison et commandes contextuelles réelles. Aucun bouton factice, aucune opération perdue. |
| UI04-RT UI04-DSP | 300 blocs de 256 échantillons, 153 600 valeurs stéréo, zéro allocation audio et différence nulle | Conserver le rendu historique et les 28 visites de piste. Faire aussi passer toutes les vues actives dans les contrôles U1 du plan sans changer ce rendu. |
| COV-R1 | Dénominateurs publiés par famille, R1 et dérogations motivées, 432 + 48 visites | 1 188 + 48. Publier chaque variation dans `docs/REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv`. Identifier les familles nouvelles et les supports remplacés. Aucune commande omise ni classée R1 par défaut. |
| ID-UNIQ LBL-TABLE | 782 identifiants de paramètres et 143 autres, ordre et unicité. 3 188 occurrences de libellés validées dont 641 options | Conserver les identifiants stables. Compter explicitement les ajouts de références d’interface et correspondances de libellés validés. Unicité, ordre et justification de chaque ancienne occurrence. |
| AX-01 | Titres du registre, rôle et valeur accessibles dans 2 088 états, 782 sur 782 | Même preuve dans les états recomptés. Les quatre noms changent partout sans toucher aux identifiants. |
| AX-03 NX-08 | Commandes actives focalisables, touches de chaque famille, cadre de focus vérifié par différence de pixels à 100 et 150 % | Conserver les cas historiques dont SYNAPTIC et ARM de PROCESS. Vérifier également tous les nouveaux supports au même niveau. |
| NC-G | Cellules et actions dans 432 + 48 visites, géométrie R1 et dérogations justifiées | 1 188 + 48. Relever les armements des neuf modules dans leurs chaînes, les actions de pages et les mêmes cas TENSOR. |
| ROB-ASYNC | Menus différés dont la liste de type de PROCESS. Destruction de la cible et de l’éditeur | Atteindre la vraie liste dans la chaîne, conserver le traitement de la file de messages, les témoins positifs et l’absence de rappel invalide. |

## B · Navigation et disposition

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| TRK-G | 12 configurations, pistes et barres entières. Pas de piste de 8 px pour un minimum de 18 px | Recompter les 1 188 + 48 visites. Mêmes dimensions minimales et exemptions justifiées, aucun texte coupé sur les deux rangées ni sur MATRIX. |
| TRK-MAP TRK-TABS | Segments réellement cliqués, valeur hôte et affichage concordants, bon onglet à 75, 100 et 150 % | Même résultat sur chaque piste maintenue, six pages, sous-onglets et vues. Maintenir le clic distinct sur TENSOR. |
| WS-S07 WS-S08 | À 1 440 avec Inspector ancré puis sur 24 configurations de largeur logique ≥ 640 px, aucun défilement horizontal interne ni externe | Chaque vue tient en largeur aux mêmes seuils. Tester les deux panneaux, les modules chargés et le séparateur. Consigner séparément les largeurs inférieures. |
| WS-S05 | Identité et parent de chaque commande stables au passage en pile puis retour | Mêmes objets avant et après redimensionnement, changement d’onglet et retour. Ne jamais substituer le seul contrôle encore visible à tout le relevé. |
| SD-SOLO-NAV WS-S01 | Six pages accessibles en mode étroit. Page, rangée et défilement conservés lors des allers-retours | Même accès aux six pages avec mémorisation locale de la sous-vue, de la sélection, du focus et du défilement interne. Aucune édition. |
| WS-S03 | Trois plaques WT, FM et GLOBAL et ordre avant ou après CROSS AUDIO | Contrôler successivement les trois chaînes et leur ordre réel avec PRE et POST. Vérifier aussi OUTPUT SAFETY, le texte du flux et l’ordre Z. FULL CHAIN et la ligne SPECTRAL font référence. |
| SD-COND SD-TYPE | Relevés sans seuil de 22 contextes et 618 choix ou interrupteurs, cartographie des paramètres conditionnels | Publier les relevés sur les 85 contextes et tous les pilotes, distinguer caché, visible inactif et modifiable. |
| SD-TYPE-K | Neuf sélecteurs de type, focus et position conservés, commandes communes non recréées | Tester les neuf dans leur onglet, y compris les modules denses. Même conservation du focus, de la commande et de sa position. |
| MOUNT-TAB | Visite des onglets puis 60 rafraîchissements, aucune image de monture conservée hors vue | Même critère sur chaque page, sous-onglet, vue et éditeur visible. |
| RM-TAB-01 | Six pages, une seule rangée, exceptions de contexte FM et OPTIONS | Six pages dans le même ordre. Deux niveaux pour les cinq premières et filtres sans sous-onglets pour MATRIX. Ne pas confondre 85 sélections techniques et 17 présentations principales. |
| RM-LAY-01 | Quatre pages à 1 440 × 900 et 1 920 × 1 200, PROCESS en F4 + Y1 + D2, 14 commandes au minimum observées, seuil codé strictement positif, sans défilement ni coupe | Vérifier les six pages, chaque onglet et tous les types denses, sans défilement de page, collisions ni coupe. Seule la liste de MATRIX défile au nominal. Conserver le seuil et vérifier en plus le recensement exact de chaque présentation. |
| RM-LAY-02 | 1 180 × 760 et 960 × 640, changement de type, vertical seul, tout atteignable | Même exigence pour chaque sous-vue et type, y compris pendant la redistribution. |
| RM-CTL-01 | Inclusion des 239 paramètres du témoin historique, 296 atteints dans la vue en place, 69 états des neuf modules, écriture et Undo | Conserver les deux ensembles complets par identifiant et les 69 états. Tester chaque paramètre sur la vraie cible, une paire début/fin et retour exact. |
| SD-FOCUS | Première et dernière commandes rotatives de cinq pages par événements JUCE | Préserver ces dix cas et couvrir toutes les sous-vues à boutons, y compris AMOUNT de MATRIX. |
| SD-RESIZE | En plein glisser dans PROCESS, 1 440 × 900 vers 1 000 × 700 et passage de colonnes à pile | Même geste pendant la réduction au nouveau minimum. Continuité et fin unique même sans ancienne pile. |
| SD-TYPE-GEST PB-N3 | Pendant un glisser, automatisation du filtre WT 1 → 2 ou disparition de dst.wt1.d2.speed | Dans WT CHAIN, même identité pour le paramètre qui reste et fin exacte du geste disparu. Aucun geste orphelin. |
| WS-E07 ENG-NAV WS-E03 S-TAB-01 | Ancienne adresse 2 d’ENGINEERING redirigée vers SOUND DESIGN › MATRIX | Même redirection et mêmes commandes. Ne recréer ni outil ni page dupliquée. |
| S-SAME-01 | L’inventaire d’ENGINEERING inclut les clés de MATRIX, dont CARTES, EDITER, recherche et + Add link | Cartographier les clés anglaises et l’accès à l’édition. Aucune commande disparue ou ajoutée sans justification. Voir § J. |
| S-TXT-01 | Recherche d’identifiants internes dans les textes de neuf visites, y compris l’adresse 2 | Même interdiction dans les libellés renvoyés par MATRIX et dans les vues d’ENGINEERING. |

## C · Écrans, télémétrie et coût

| Identifiants | Attente actuelle | Attente avec U1 |
|---|---|---|
| TEL-INV | 55 champs, 91 lectures dans 13 fichiers réconciliées avec l’inventaire | Préserver les émissions historiques et recenser à part le canal du lot moteur 1. Documenter chaque lecture déplacée ou ajoutée dans [l’inventaire](../../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv) et figer les nouveaux totaux. Zéro lecture orpheline. Le préfixe de 89 lignes est scellé par SHA-256 et suivi de deux lectures protégées. Garder ces accès ou demander un accord distinct avant de déplacer un accès scellé. |
| TEL-SRC | 85 occurrences, dix types, sources présentes et bons prélèvements | Parcourir les 85 contextes dans le même contrôle. Chaque lecture a une origine vérifiable, les calculs locaux ne passent jamais pour des mesures. |
| TEL-CD | CD-03 à 08, aucune lecture interdite de niveau ou d’étape d’enveloppe. Ordre Z calculé, distinction « NOT arbitrated » et « Same domain » | Ouvrir TRANSFORM au lieu de l’adresse 1/0/3. Conserver les couples Fold/Warp et de même domaine, la distinction, la provenance et les autres interdits. Décision sur le texte de Z avant migration. |
| RG-INV | 17 contextes nommés × jeu, repos, masqué. Relevé sans seuil | Corriger les anciennes adresses ENGINES, PROCESS et MODULATION en visant les bonnes pages et les 85 contextes. Même cadence, coûts, régions et reconstructions relevés. |
| RG-OFF | En mode OFF, pas d’activité réseau ni de repère effectif, barre et états utiles toujours actifs | Même séparation sur tous les nouveaux écrans. Ne pas confondre OFF de réactivité et OFF de TENSOR. |
| RG-HIDE RG-REST | 30 rafraîchissements, aucune invalidation ou reconstruction si masqué, au plus une invalidation au repos | Même mesure sur toutes les pages et vues, avec les sélections inactives réellement masquées. |
| RG-FLOW | Panneau SIGNAL FLOW à 124 px de haut, largeurs 1 114, 1 424, 934. Conformité, activité locale, repos, OFF, PRE/POST, mode et type dès le prochain rafraîchissement | Mesurer la vue de production validée aux trois tailles, maintenir toutes les clauses fonctionnelles. Cotes de FULL CHAIN et témoin historique au § J. |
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
| RM-FLOW-01 | 18 clics sur neuf étages en PRE puis POST, ouverture de la bonne liste, type et réglages, gestes appariés | Tester chaque accès historique sur FULL CHAIN et les mêmes neuf sélecteurs dans les trois chaînes. Un changement de vue seul ne choisit pas un type. |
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
| MO-DND-01 | Six sources Y2 dans PROCESS, cinq cibles et 105 dépôts, vérification des routes et de leur annulation | Vérifier l’absence des six poignées. Conserver les 105 dépôts et les six Y2 au menu et dans MATRIX. Ne pas réintroduire de poignées de MODULATION. |
| MO-MENU-01 MO-LIM-01 | Menu complet. Compteur de MODULATION à 0, 5, 63, 64. Refus explicite à 64 et ajout de la dernière à 63 | Même menu et mêmes refus. Transférer les quatre mesures au compteur MATRIX. |
| MO-DUP-01 MO-DUP-02 | Cinq chemins de création et trois chemins d’édition, doublons refusés sans transaction, témoins libres acceptés | Mêmes chemins par les nouvelles cellules, sélecteurs et dernière ligne + Add link. Garder le menu, le dépôt, l’Inspector et les témoins de table. |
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
| RI-TIP-01 RI-TIP-02 RI-TIP-03 | 240 contextes, composition et mesure, plus grande bulle aux quatre coins et au centre à 960 × 640, relevé de l’ancien calcul | 618 contextes dont 24 TENSOR. Aucune dernière ligne coupée, aucune sortie de fenêtre, même relevé comparatif. |
| RP-TXT-01 | 1 075 entrées validées et compilées, 782 paramètres, aide bilingue de chaque cible, total attendu de sondes hors interrupteur 2 167 | Figer le nouveau total après validation du CSV et décompter indépendamment les surfaces, sous-zones et variantes. Zéro absence, différence, texte non traduit ou identifiant interne. |
| RP-FIT-01 | 4 300 compositions, quatre variantes par texte, plafond de 360 px, état complet du bouton modulé | Quatre variantes par entrée du nouveau corpus, mêmes limites, mêmes vérifications TENSOR et sources. |
| RP-GEST-01 | Dispatch JUCE de 80 gestes sur 31 familles avec aide, dont FM, SIGNAL FLOW, enveloppes, LFO et MATRIX | Ouvrir les bons onglets, viser les points et cellules réels. Tous les gestes et toutes les familles restent requis, aucune validation par clic direct sur une fonction. |
| RP-OFF-01 | Aide désactivée sur 1 543 cibles, 452 sondes locales, pas de bulle composée intempestive | Recompter les vrais supports et comparer chaque cas à sa propre infobulle, conserver les vérifications de HELP local et global. |

## G · Les 19 échecs historiques

[Historique de la barrière](../../REMISE-EN-ORDRE-CI.md) recoupé avec les lignes RESULT du passage cité en tête. **14 contrôles concernent la disposition ou les textes de SOUND DESIGN**, dont neuf directement et cinq à l’échelle de l’interface. Pour ces cinq, la présence de SOUND DESIGN dans l’échantillon ne prouve pas l’origine de chaque défaut. Les cinq autres échecs n’ont pas de correction de disposition attendue dans U1. BL-FLUID-01, intermittent dans le journal, passe sur cette référence et ne s’ajoute pas aux 19.

| Identifiant | Constat antérieur | Ce qu’U1 peut corriger ou décision nécessaire |
|---|---|---|
| UI04-CLIP | 646 troncatures, 68 sorties du parent, 36 chevauchements. Premiers cas sur LFO 1, ENV FM et AMP | Direct. L’éditeur unique et les réglages redistribués doivent éliminer ces collisions. Vérifier les autres vues séparément. |
| RG-FLOW | 18 écarts, dont 1 114 × 160 au lieu de 1 114 × 124 | Direct. FULL CHAIN validé, remplacement des cotes par le dessin validé, sans supprimer les mesures d’activité. |
| RI-HOLD-02 | Deux écarts de texte et de HOLD dans SIGNAL FLOW | Direct. FULL CHAIN. Rétablir l’affichage tenu commun, sans retirer le témoin. |
| RI-HOLD-05 | Un écart sur la barre rapide non rouge attendue pour le bloc courant | Direct. FULL CHAIN. La mesure doit suivre le bloc même quand le chiffre reste tenu. |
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

## H · Questions de contrôle

Seules C1, C2, la hauteur restante de C3 et C4 sont encore à présenter, selon [l’échéancier](QUESTIONS.md). Les retraits ci-dessous ne valent aucune modification du registre ou des sources de tests. Tout refus ou conflit suspend la migration concernée.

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
| R2OTests.cpp | `testR2ORings`, `testR2ORingDrag`, `testR2ODragDrop`, `testR2OMenu`, `testR2OLimit`, `testR2OCost`, `testR2OAlt`, `testR2OPolarity`, `testGestFine`, `testR2OAltNearest`, `testR2ONoDuplicate`, `testNoDuplicateByEdit`, `testRingGap`, `testMM3Handles`, `testEnvEffectiveTrace`, `testEnvPlayhead`, `testMM4Options`. Pour MATRIX, `testR2OMatrixTable`, `testR2OMatrixEdit`, `testR2OMatrixSync`, `matrixNavigation`, `testR2OMatrixLayout`, `testR2OMatrixNetWords`, `testR2OMatrixCost`, `probeTensorMatrix`, `checkTensorTable`, `matrixButton` et les accès de `RigO`. |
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

## J · Décisions du 18 décembre

Ces précisions priment sur les colonnes prévisionnelles des tableaux A à F. Les 109 identifiants historiques restent suivis, y compris les 19 échecs du § G. Les seize preuves moteur ont leur propre banc. Aucune suppression d’identifiant, aucune modification du CSV, aucun changement de verdict ni de seuil ici.

### J1 · Du dessin au contrôle

| Critère et fichier sous tests/wrapper/ | Ancienne attente | Nouvelle attente vérifiable |
|---|---|---|
| MO-DND-01 (a), MO-MENU-01, RT-GRIP-01 · R2OTests.cpp et R2TTests.cpp | Six poignées glissables dans PROCESS quand les deux emplacements de chaque chaîne sont sur Y2. | A5, zéro poignée sur les six emplacements Y2. Toutes les sources Y2 restent assignables au clic droit et dans MATRIX. Conserver (b), 21 sources × 5 cibles = 105 dépôts, création exacte et annulation. Aucun glissement fantôme réintroduit. |
| MO-LIM-01 (a) et (b) · R2OTests.cpp | Compteur sous LFO à 0, 5, 63, 64. | A6, aucun compteur LFO. Lire ces quatre valeurs dans MATRIX, y compris après filtrage. À 64 refus explicite du dépôt et du menu, à 63 ajout de la 64e, inchangés. |
| MM4-05, RM-TAB-01 · R2OTests.cpp, R2MTests.cpp | Quatre boutons OPTIONS avec titre, rôle et état coché, deux présentations. | A6 sous C1, 4 × 10 réglages présents simultanément pour le LFO choisi, accessibles et indépendants, quatre sélections sans écriture. Conserver géométrie, UI04-COV, UI04-BIND et AX-01. |
| S-SAME-01 · R2STests.cpp | Le rapprochement de `action:eng.view.link` attend `button:+ Add link`. Trois clés ajoutées attendent CARTES, TABLE, EDITER. | A7, distinguer la ligne peinte du bouton. Déclarer les trois clés de bascule retirées de la liste des 24 ajouts et le remplacement du bouton par la ligne. Conserver les sept autres correspondances sur huit et les 21 autres ajouts sur 24, faire l’inventaire indépendant des nouveaux accès SETTINGS avant mesure. Zéro différence inexpliquée sur les dix outils, recherche et filtres compris. |
| T2-UI-01 · R2OTests.cpp, `checkTensorTable` | Parcours CARTES puis TABLE, ouverture du formulaire supérieur, liste de 37 sources, EDITER puis REPLIER. | TABLE et SETTINGS, vérifier les quatre sources et leurs VIA dans les deux présentations de la donnée. Ouvrir le menu de la dernière ligne. Exiger les 37 choix dans le bon ordre, filtres A à D, destination visible, retour aux quatre lignes, huit familles, bulles, anneaux et Inspector. Aucun allègement du témoin TENSOR sur ON. |
| Banc ciblé `testDayWorkflow` · DaWorkflowTests.h | Nouveau lien depuis la barre, « = Inspector », choix de la cadence, CREATE LINK dans le formulaire. | Ajouter le neuvième lien par la dernière ligne en choisissant la même destination et LFO 4, puis cadence Audio dans SETTINGS. Contrôler identité, valeur, rythme et annulations étape par étape. Conserver séparément le véritable Inspector, Custom, les 64 liens et la navigation. |
| MX-TAB-01, MX-EDIT-01, MX-SYNC-01, MO-DUP-01/02 · R2OTests.cpp, RP-GEST-01 · R2PTests.cpp | La ligne d’ajout ouvre deux menus. Édition de cellule, commandes additionnelles et clavier. | Conserver ce parcours, y compris le dosage initial à 25 %, les 97 lignes contrôlées, les 32 éditions, les cinq chemins d’ajout et trois d’édition face aux doublons. Sept colonnes et carte de droite, clavier jusqu’à la dernière ligne. Le retrait du bouton du haut n’autorise pas le retrait de ces gestes. |
| MX-LAY-01, MX-NET-01, MX-SYNC-01 · R2OTests.cpp | Sept en-têtes, réseau ≥ 240 × 180, 128 libellés, sélection par ligne et câble. | VIA 88 px, total 616. Cas 0, 1, 6, 22, 23, 25, 64 liens, dont 40 puis 64 destinations. Deux réglages par famille à pleine charge, prise commune et dépliage réversible. Bonne cible visible, même ID et défilement dans la famille. Garder les 24 configurations et la hauteur minimale. Le [dessin V2](../maquettes/u1_matrix2.py) donne 628 × 62 en haut contre 628 × 430 en bas. Arrêt avant ce cas tant que C3 n’est pas résolue. C4 concerne le libellé complet. |
| RG-FLOW, RG-COST-P, RM-FLOW-01, RI-HOLD-02/05, WS-S03, RP-GEST-01 · R2GTests.cpp, R2MTests.cpp, R2ITests.cpp, R2DTests.cpp, R2PTests.cpp | Panneau de 124 px, trois largeurs, neuf raccourcis et HOLD. | A5, isoler l’ancien témoin aux cotes historiques. En production, utiliser les cotes P4 de [la planche](../maquettes/u1_process4.py), nom FULL CHAIN. Conserver les 18 clics PRE/POST, limites de coût et invalidation, indicateurs, gain et latence. Ajouter trois « open tab › » sans écriture. |
| TEL-INV, TEL-SRC, TEL-CD, U1-VIE-01/02, U1-RT-01 · B206Tests.cpp et U1Tests.h | Aucune demande supplémentaire depuis le rafraîchissement. Ordre et avertissement de Z historiques. | Aucun accès audio direct par le dessin. Après validation moteur uniquement, une demande au changement de visibilité, arrêt à la sortie, consommateur borné pour les huit mesures, zéro commande de capture, aucun détournement des anneaux. Mesurer les écritures prévues selon U1M-FERME/CPU. Conserver les lectures protégées et tester la phrase complète accessible ainsi que la ligne conditionnelle de SPECTRAL. |
| U1-INV-01, U1-GEO-01, U1-EN-01, U1-HELP-01, U1-HIT-01, U1-MX-01 · U1Tests.h | 18 dessins, 69 nouveautés, 874 conservés envisagés. | 23 références plus CAPTURE partie 2, 75 familles, 870 unités retenues et 8 retraits dans les 878. Vérifier les sept retraits hors compte à part, les 54 accès MORE, les cinq pastilles avec aides, aucune sur les huit observations. Sur la scène FM, toucher chaque boule décalée, vérifier le retour des autres pendant le geste et zéro changement de son par le seul déplacement visuel. |

### J2 · Fenêtre de tout le plugin

La décision concerne la fenêtre réellement redimensionnable. `ui/MainEditor.cpp`, constructeur, ligne 600 à la référence, fixe aujourd’hui 960 × 640. Son commentaire mentionne UI04-SIZE, absent de `tests/expected_results.txt` et des résultats de référence. Aucun retrait d’un résultat fictif. Les bancs qui imposent une surface par `setSize` n’attestent pas à eux seuls la limite imposée à l’hôte.

- A2, dans U1-GEO-01, contrôler directement les limites du redimensionneur. Ouverture 1 440 × 900. Essayer 960 × 640, 1 180 × 760, un pixel sous chacune des deux bornes minimales, la borne, un pixel au-dessus, 1 920 × 1 200, 2 560 × 1 600 et au-delà. Exiger le bornage indépendant des axes dans [1 440, 2 560] et [900, 1 600] sur les quatre espaces, avec et sans Inspector, aux zooms 75, 100, 125 et 150 %. Aucune pile ou version réduite de SOUND DESIGN. Le zoom à 150 % réduit encore la largeur utile à 960 avant Inspector au minimum physique. Si les cibles ou textes ne tiennent pas, arrêter et documenter la configuration. Aucune réduction de police ou de minimum pour passer.
- Pour chaque série de fenêtres de production, conserver le nombre de points distincts, l’ordre fonctionnel, les zooms et les états de l’Inspector. Exemple à quatre tailles, remplacer 960 × 640 et 1 180 × 760 par 1 600 × 1 000 et 2 560 × 1 600, conserver 1 440 × 900 et 1 920 × 1 200. Pour une paire avec 1 440 × 900 conserver cette borne et prendre 1 920 × 1 200. Pour le couple de petites tailles seul, vérifier 1 440 × 900 et 1 600 × 1 000. Ajouter les demandes sous minimum au contrôle de bornage, ne pas compter plusieurs fois la même taille obtenue.
- Garder les contraintes de composant testables isolément, y compris les bulles RI-TIP-02 à 960 × 640, les cas étroits de BAR-01, BAR-R1, BAR-AUTO, PT-01, EC-25, WS-I05, RI-MON-01, BL-FIT-01, S-FIT-01, S-PAINT-01, S-DIAG-01, RT-LAY-03, les panneaux TENSOR T5/T5b et les tailles internes de grille. Les 960 dénombrés dans RM-LFO-01 sont des observations, sans rapport avec le minimum de la fenêtre. Leurs petits cadres peuvent être injectés hors contrainte de fenêtre. Ne pas supprimer leurs seuils ni convertir les 960 visites de UI04-NAV en une dimension. Aucun changement de fichier requis pour un tel témoin isolé.

| Banc de production | Avant | Après, sans perte de couverture |
|---|---|---|
| Ui04Tests.cpp, CoverageTests.cpp, GestureTests.cpp, NeuralCellTests.cpp, B204Tests.cpp, B205Tests.cpp | UI04-NAV/CLIP/PANIC, COV-R1, TRK-G, NC-G, application et accessibilité sur trois tailles dont 960. | Trois tailles effectives dont le minimum et le maximum. À terme 103 × 24 = 2 472 visites de navigation, 103 × 12 = 1 236 visites dont 48 TENSOR. Vérifier chaque occurrence, zéro écriture et zéro recouvrement. |
| R2DTests.cpp, GestureTests.cpp | WS-S05/07/08, WS-S01/03, SD-SOLO-NAV et SD-RESIZE, écrans étroits et pile, dont glisser jusqu’à 1 000 × 700. | Même navigation et même nombre de configurations. Redimensionner de 1 920 × 1 200 jusqu’au plancher pendant le geste puis revenir. Même objet et parent, une fin, zéro geste ouvert. Largeurs logiques ≥ 640 toujours sans défilement horizontal. |
| R2MTests.cpp, R2OTests.cpp | RM-LAY-02, MM4-05, MX-NAV-01, MX-LAY-01, MX-NET-01 incluent 960 ou 1 180 dans les anciens jeux. | Refaire les mêmes parcours aux tailles effectives, y compris changements de type, zoom et visibilité des cibles. Maintenir les dix cas de RM-LAY-02, les quatre tailles de MM4-05, les deux tailles de navigation et de libellés, les 24 cas de disposition MATRIX. |
| R2GTests.cpp, R2ITests.cpp, CrossLeverTests.h, DaWorkflowTests.h | Petite fenêtre de flux, relevés, bulles, leviers ou parcours imposé sous le nouveau minimum. | Refaire les parcours de production aux dimensions admises, maintenir séparément les contraintes isolées. Les 618 visites de bulles sur six configurations incluent 24 TENSOR. Vérifier les 39 leviers et les cinq zooms de réseau du banc ciblé. |

### J3 · Propositions pour le registre des retraits, sans écriture

Seize propositions au format de [REMISE-EN-ORDRE-RETIRED-CRITERIA.csv](../../REMISE-EN-ORDRE-RETIRED-CRITERIA.csv), avec les réponses du [journal](../../DA-CYBERNETIC-DAY/DECISIONS.md). Le lot indique la première page ou le parcours visé. Dès le changement global du minimum en A2, vérifier tous les espaces et chaque cas sous le minimum. Ne pas différer une mise en conformité nécessaire. Reporter une ligne uniquement si l’assertion disparaît réellement à l’envoi correspondant. Un changement de coordonnées à critère intact relève de [REMISE-EN-ORDRE-CI.md](../../REMISE-EN-ORDRE-CI.md). Ne jamais retirer les parties encore testables ni les contrôles d’un composant isolé.

```csv
critere;lot;fichier_de_test;raison_du_retrait;remplacant
MO-DND-01 (a), six poignées Y2;U1 A5;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 16 : « La retirer »;Aucune poignée, six Y2 au menu et dans MATRIX, MO-DND-01 (b) 105 dépôts et Undo
MO-LIM-01 (a), compteur dans la plaque LFO;U1 A6;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 18 : « Le retirer »;Compteur MATRIX aux quatre totaux et MO-LIM-01 (b) inchangé
S-SAME-01, clé du bouton supérieur + Add link;U1 A7;R2STests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 07 : « Retirer le bouton »;Dernière ligne maintenue selon « Non, la garder », deux menus et ajout réel
S-SAME-01, touches CARTES, TABLE et EDITER;U1 A7;R2STests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 07 : « Retirer CARTES (Recommandé) »;TABLE unique, accès direct à SETTINGS, inventaire exhaustif et navigation
T2-UI-01, bascules CARTES / TABLE et EDITER / REPLIER;U1 A7;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 07 : « Retirer CARTES (Recommandé) »;Quatre lignes TENSOR dans TABLE et SETTINGS, VIA, sélection, filtres et retour
T2-UI-01, liste New link source du formulaire supérieur;U1 A7;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 07 : « Retirer le bouton »;37 choix possibles à la dernière ligne et contrôle des quatre sources TENSOR
testDayWorkflow, formulaire supérieur, = Inspector et CREATE LINK;U1 A7;DaWorkflowTests.h;décision du propriétaire du 2026-12-18 vers 11 h 07 : « Retirer le bouton »;Créer par la dernière ligne puis régler Audio dans SETTINGS, conserver la destination et le contrôle de l’Inspector
RG-FLOW (a), panneau de production de 124 px dans PROCESS;U1 A5;R2GTests.cpp;décision du propriétaire du 2026-12-18 vers 10 h 48 : « Oui, valider »;Planche U1-PROCESS-ONGLET4-V1, nom « FULL CHAIN », ancien gabarit isolé, trois tailles et toutes les mesures
WS-S05, passage obligé en pile à 960 et 1 180;U1 A2;R2DTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Retour au minimum autorisé et agrandissement, mêmes objets et parents
WS-S01, scénarios obligatoirement en pile sous le minimum;U1 A2;R2DTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Même nombre de parcours, zoom, Inspector, défilement et retour aux contextes sans perte
SD-RESIZE, pile obligatoire à 1 000 × 700;U1 A5;GestureTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Glissement continu en redimensionnant jusqu’au plancher, un début et une fin
RM-LAY-02, deux petites fenêtres de production;U1 A2;R2MTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Dix parcours au minimum et à 1 600 × 1 000, navigation complète et même changement de type
SD-SOLO-NAV et WS-S03, dimensions sous le minimum uniquement;U1 A2;R2DTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Six pages, souris et clavier, mêmes ordres et retours sur fenêtres admises
MX-NAV-01, MX-NET-01 et MX-LAY-01, tailles de production sous le minimum;U1 A7;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Deux tailles de navigation et de libellés, quatre tailles de disposition, mêmes zooms et seuil 240 × 180
MM4-05 (c), deux formats de fenêtre sous le minimum;U1 A6;R2OTests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Quatre tailles légales distinctes, géométrie des dix réglages par LFO
UI04-CLIP, UI04-NAV et UI04-PANIC, 960 × 640 comme fenêtre du produit;U1 A2;Ui04Tests.cpp;décision du propriétaire du 2026-12-18 vers 11 h 36 : « C · Taille mini 1440 × 900 (Recommandé) »;Borne basse contrôlée, trois tailles réelles, quatre zooms, visibilité, PANIC et zéro écriture
```

**En attente, hors des seize lignes.** MM4-05 (b) et (d) sur le bouton OPTIONS exigent la réponse à C1 avant de pouvoir citer une décision de retrait de ces clauses. Pour C2, C3 et C4, aucune anticipation de retrait de support, de hauteur ou de libellé. Le volet dense de C3 est déjà décidé. Conserver intégralement les témoins historiques de gestes et les limites tant qu’aucune décision explicite ne les remplace.

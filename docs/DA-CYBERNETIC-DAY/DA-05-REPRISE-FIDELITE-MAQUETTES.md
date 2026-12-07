# Reprise de fidélité aux maquettes — 7 décembre 2026

La reprise corrige les écarts de présentation constatés dans l’intégration `c7d06a0` : proportions, taille des commandes, cartes, parcours et visibilité des sections. Le propriétaire l’a autorisée par « go », après avoir désigné les onze maquettes comme « la reference ultime ». Cette autorisation ne valide pas les nouvelles captures et ne clôt pas DA-05.

**Révision des sources : `658ad306d9f7e65749045ca736bea26f3d856faa`.** Les maquettes originales restent la référence prioritaire. L’[audit précédent](COMPARAISON-MAQUETTES-INTEGRATION.md) et les anciennes images de `preuves-workflow/` sont conservés pour permettre la comparaison.

## Changements réalisés

Le header retrouve un logo et une navigation plus grands. Les pages SOUND DESIGN et ENGINEERING utilisent des surfaces claires plus calmes, des titres renforcés et des contrôles dimensionnés selon leur rôle. Les potentiomètres disposent de géométries partagées entre dessin, sélection et manipulation ; les commandes compactes peuvent associer le bouton et sa valeur sur une même ligne.

| Onglet | Reprise principale | Captures du véritable éditeur |
|---|---|---|
| WAVETABLE | Trois colonnes, X/Y/Z mis en avant, transformations ZA/ZB parallèles, cartes d’accord, de caractère et de niveau. | [1536](preuves-fidelite-maquettes/01-wavetable-1536.png) · [1440](preuves-fidelite-maquettes/01-wavetable-1440.png) |
| FM | Réseau, commandes communes et matrice rééquilibrés ; quatre cartes opérateurs complètes avec leur section de mix. | [1536](preuves-fidelite-maquettes/02-fm-1536.png) · [1440](preuves-fidelite-maquettes/02-fm-1440.png) |
| CROSS | Envoi et bus à gauche, matrice de retour à droite, CROSS AUDIO en bas ; lecture simultanée des directions. | [1536](preuves-fidelite-maquettes/03-cross-1536.png) · [1440](preuves-fidelite-maquettes/03-cross-1440.png) |
| PROCESS | Parcours WT/FM → CROSS AUDIO → chaîne globale lisible, trois chaînes et sortie/actions, repères PRE/POST. | [1536](preuves-fidelite-maquettes/04-process-1536.png) · [1440](preuves-fidelite-maquettes/04-process-1440.png) |
| MODULATION | Cinq enveloppes compactes, quatre cartes LFO, sources secondaires visibles et zoom manuel accessible. | [1536](preuves-fidelite-maquettes/05-modulation-1536.png) · [1440](preuves-fidelite-maquettes/05-modulation-1440.png) |
| MATRIX | Filtres directs, cartes identifiées et orientées source→destination, panneau avancé et axes explicites, domaines lisibles dans le réseau. | [1536](preuves-fidelite-maquettes/06-matrix-1536.png) · [1440](preuves-fidelite-maquettes/06-matrix-1440.png) |
| FM NETWORK | Outils regroupés, nœuds et profondeurs agrandis, carte FOCUS claire avec commande de profondeur. | [1536](preuves-fidelite-maquettes/07-fm-network-1536.png) · [1440](preuves-fidelite-maquettes/07-fm-network-1440.png) |
| CROSS NETWORK | Ports WT et opérateurs plus lisibles, outils structurés et carte FOCUS claire. | [1536](preuves-fidelite-maquettes/08-cross-network-1536.png) · [1440](preuves-fidelite-maquettes/08-cross-network-1440.png) |
| BANK LAB | Bandeau banque/import/export, étapes PRÉPARER/ÉDITER/APPLIQUER/CONSERVER, dessin gradué et coordonnées de manipulation adaptées. | [1536](preuves-fidelite-maquettes/09-bank-lab-1536.png) · [1440](preuves-fidelite-maquettes/09-bank-lab-1440.png) |
| SETUP | Meilleure utilisation de la hauteur, sections jeu/accordage, presets, MIDI Learn et captures clairement séparées. | [1536](preuves-fidelite-maquettes/10-setup-1536.png) · [1440](preuves-fidelite-maquettes/10-setup-1440.png) |
| TOOLS | Trois étapes de randomisation identifiées, commandes hiérarchisées et diagnostics plus lisibles. | [1536](preuves-fidelite-maquettes/11-tools-1536.png) · [1440](preuves-fidelite-maquettes/11-tools-1440.png) |

Les dimensions indiquées sont 1536 × 1024 et 1440 × 1000. Ces captures sont produites sous Linux par l’éditeur JUCE réel ; elles ne sont ni des images générées ni des captures du Mac Studio dans Reason. Les références servent à juger la composition ; les données et connexions affichées restent celles du produit.

## Fonctions conservées et vérifications

Les changements portent sur l’interface et ses bancs. Les paramètres et leur identité, les transactions, Undo, les formats de preset et les règles du moteur sonore sont conservés. Les enveloppes gardent leur zoom manuel indépendant. MATRIX conserve les 64 routes, l’édition avancée, le clavier et l’adaptation automatique de son seul réseau en cas de débordement. L’assignation par clic droit et la redirection de l’ancien onglet ENGINEERING → MODULATION sont maintenues.

| Vérification locale | Résultat et portée |
|---|---|
| Compilation | Réussie. |
| Workflow | **101 vérifications réussies, 0 échec.** Trois formats, dont 960 × 760 ; visibilité réelle des commandes au format cible, navigation sans modification des valeurs, gestes et Undo, zoom manuel des enveloppes, réseau dense et interactions de ses domaines. |
| Réseaux FM/CROSS et gestes O3 | **34 critères réussis, 0 échec.** Gestes, édition des profondeurs, menus, synchronisation, clavier et disposition. |
| BANK LAB | **10 critères réussis sur 11.** `BL-COST-01` échoue : dessin de la page 64 × 16 à **5,12 ms** de médiane pour un seuil de **2 ms**. Le rapport compte cet unique critère deux fois, comme assertion et comme résultat. |

Les premiers passages ont révélé des repères de banc devenus obsolètes : réseau SOUND DESIGN recherché dans l’ancien onglet ENGINES, et gestes BANK LAB calculés depuis le bord extérieur alors que le dessin possède désormais des marges d’axes. Les bancs ciblent maintenant l’onglet FM et la zone de tracé réelle. Aucun seuil ni résultat attendu fonctionnel n’a été assoupli.

L’ancienne suite FC de l’onglet ENGINEERING → MODULATION ne qualifie pas la nouvelle page MATRIX : l’onglet a été supprimé à la demande du propriétaire. Ses anciens échecs ne deviennent pas des réussites par exclusion ; les vérifications MATRIX décrites ci-dessus constituent une couverture ciblée, pas le remplacement déclaré de toute cette suite historique.

Les journaux et la provenance sont détaillés dans [ENVIRONNEMENT.md](preuves-fidelite-maquettes/ENVIRONNEMENT.md).

## Limites et état de validation

- Les captures doivent encore être examinées par le propriétaire. Une fidélité parfaite aux maquettes n’est pas déclarée acquise.
- PROCESS tient au format cible avec les algorithmes de référence ; une configuration comportant davantage de commandes contextuelles peut nécessiter un défilement.
- Le réseau MATRIX de 64 routes tient dans son cadre grâce au dézoom ; les textes deviennent petits dans ce cas dense.
- Le coût BANK LAB reste ouvert. Les résultats Linux ne valent pas qualification des performances sur Mac.
- La qualification macOS complète, l’essai de cette révision dans Reason sur le Mac Studio et une qualification DSP complète n’ont pas été effectués pendant cette reprise. DA-05 reste ouvert.

Le script d’essai privé `tools/local-build/try_workflow_macos.sh` pointe sur cette révision précise. Il conserve la compilation locale, pluginval, la sauvegarde et l’ouverture de l’installateur. Il n’a pas été exécuté sur le Mac du propriétaire pendant cette reprise.

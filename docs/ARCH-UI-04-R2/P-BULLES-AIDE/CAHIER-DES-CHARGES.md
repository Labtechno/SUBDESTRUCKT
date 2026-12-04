# R2-P — Bulles d'aide : cahier des charges et échantillon (projet, à valider par le propriétaire)

Rédigé le 2026-12-03 en début d'après-midi, étape 5 du plan d'action de la recette du 2026-12-01 : « échantillon
français et anglais à valider, puis rédaction complète ; choix dans l'installateur ». Rien n'est codé dans le produit :
l'échantillon est une maquette dessinée avec les polices, couleurs et marges de la vraie bulle.

**Statut : forme de la bulle validée par le propriétaire le 2026-12-03 vers 13 h 20 (voir §6) ; page PERFORMANCE rédigée
et validée le 2026-12-04 à 23 h 42 (§7) ; autres pages et code à faire.** `source/` et `plugin/` ne sont pas touchés.

## 1. Demande

Recette du 2026-12-01, **INC-11 (b)** : « Bulles d'aide techniques (noms internes) ». Demandé : **nom + phrase +
gestes** ; langue des bulles **français ou anglais** (les noms des commandes restent en anglais), **choisie dans
l'installateur** et modifiable dans ENGINEERING. La partie (a) (bulles qui coupaient leur texte) est faite (R2-I).

Aujourd'hui, une bulle montre le nom de l'hôte et l'identifiant interne (« WT X », « wt.x ») : c'est la plainte.

## 2. Proposition

![Échantillon](r2p-bulles-echantillon.png)

Une bulle a trois lignes :

1. **Le nom**, en gras : le libellé de la commande, puis son nom complet (« WT X — position X dans la table d'ondes »).
2. **Une phrase** : ce que fait le réglage pour le son, avec sa plage quand elle aide (« de 1 ms à 5 s »). Aucun nom
   interne, aucun identifiant.
3. **Les gestes**, en texte secondaire : ceux de la famille de la commande (bouton, sélecteur compact, cellule),
   vérifiés dans le code.

Même fond, même bord, mêmes marges et même largeur maximale (360 px de texte) que la bulle d'aujourd'hui.

Langue :

- français ou anglais, pour les bulles seulement ; les noms des commandes restent en anglais dans les deux langues ;
- choisie à l'installation : une page de l'installateur macOS propose « Français » ou « English » et écrit la
  préférence dans le dossier de l'utilisateur, comme la préférence d'affichage REACTIVE / OFF (jamais dans un preset ni
  dans un projet) ;
- modifiable dans ENGINEERING par un sélecteur « Help language » ; les éditeurs ouverts suivent au rafraîchissement.

## 3. Rédaction complète (après validation de l'échantillon)

- Une bulle par réglage du registre (703) et par bouton d'action, en français et en anglais, rangées dans un fichier
  versionné (une ligne par référence : nom, phrase, gestes de la famille), relu par le propriétaire par lots (une page à
  la fois).
- Règles d'écriture : une seule phrase, mots de musicien, plage seulement si elle aide, aucun nom interne ; une phrase
  dit ce qu'on entend ou ce qui change, jamais comment c'est codé.
- Le texte de chaque bulle est vérifié contre le moteur (plages et unités du registre, comportements lus dans le code),
  comme pour l'échantillon (par exemple : avec SYNC, la vitesse d'un LFO vient de DIV et du tempo de l'hôte).

## 4. Critères (enregistrés à la validation, avant toute mesure)

- **RP-TXT-01** : chaque commande visible a sa bulle dans les deux langues ; aucune bulle ne contient d'identifiant
  interne (StableID) ni de nom de l'hôte non traduit.
- **RP-FIT-01** : aucune bulle coupée (bornes = mise en page, comme R2-I) ; largeur maximale tenue.
- **RP-LANG-01** : la langue choisie (installateur ou ENGINEERING) s'applique à toutes les bulles des éditeurs ouverts ;
  sans préférence, anglais ; un preset ou un projet ne la change jamais.
- **RP-GEST-01** : la ligne des gestes de chaque famille correspond au comportement réel (mesuré : glisser, Maj,
  molette, double-clic, clic droit, clavier).

## 5. Décisions à prendre par le propriétaire

1. Valider la forme de la bulle (trois lignes) et le ton des phrases, sur l'échantillon.
2. Langue par défaut sans préférence : anglais (recommandé, comme les commandes) ou français.
3. Ordre : rédaction complète après la mise en service du nouveau SOUND DESIGN (recommandé : les libellés y changent).

## 6. Décisions du propriétaire (2026-12-03, cases cochées vers 13 h 20)

| Question | Réponse |
|---|---|
| Forme de la bulle (nom, une phrase, gestes) | **« Oui, cette forme (Recommandé) »** |
| Langue sans préférence | **« Anglais (Recommandé) »** |

Critères RP-* enregistrés à cette date, avant toute mesure.

## 7. Rédaction, page 1 : PERFORMANCE (2026-12-04, à relire)

Lot lancé par le propriétaire le 2026-12-04 vers 23 h 30 (« Bulles d'aide (Recommandé) », première page : PERFORMANCE).
Textes dans `R2P-TEXTES.csv` (une ligne par référence : nom et phrase en français et en anglais ; écrit par
`tools/r2p_gen_perf_texts.py`) : les 71 réglages de PERFORMANCE, les 16 profondeurs FM (FM INDEX et FM FEEDBACK suivent
la topologie : liaison principale vers la porteuse et boucle de celle-ci), le pavé XY, la case FM FDBK, les noms et les
poignées des macros. Chaque texte est vérifié contre le moteur : plages et unités du registre, comportement lu dans le
code (exemples : LEVEL et OPn LVL ne changent que le son entendu, pas la modulation ; RES n'agit que sur F1 et F3 ; Y est
sans effet sur une banque d'une seule rangée ; ATTACK descend à 0 ms depuis MM-2). Gestes : lignes de l'échantillon validé,
revérifiées dans le code ; nouvelles lignes proposées pour le bouton modulé (Alt+glisser, Maj+Alt+clic), le pavé XY, le
nom et la poignée de macro. Relecture par le propriétaire : document « Bulles d'aide — page PERFORMANCE (à relire) ».
Rien n'est codé dans le produit à ce stade.

**Décisions du propriétaire (2026-12-04, cases cochées, réponses lues à 23 h 42)** : textes de la page PERFORMANCE :
**« Oui, tout valider (Recommandé) »** (statut « validé » dans `R2P-TEXTES.csv`) ; gestes : **« Oui, les ajouter
(Recommandé) »** : sur un bouton modulé, en plus « Alt+glisser : profondeur de la modulation · Maj+Alt+clic : Bipolar /
Unipolar » (EN « Alt+drag: modulation depth · Shift+Alt+click: Bipolar / Unipolar ») ; pavé XY « Clic ou glisser : placer ·
Maj+glisser : fin · Double-clic : X et Y par défaut » ; nom de macro « Double-clic : renommer » ; poignée de macro
« Glisser sur un bouton : le relier ».

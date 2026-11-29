# B2-04 — Étape 3 : microcopie M-1

Date : 2026-11-28. Norme : [B2-00-ADDENDUM-B2-04-APPLICATION.md](../B2-00-ADDENDUM-B2-04-APPLICATION.md) §4 (M-1 validée
en bloc), §4.2 (deux harmonisations) et §4.3 (règles). Critère : **M1-APPLY** (AUTO + AUDIT,
[B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md)). Étapes précédentes :
[P1](B2-04-P1-APPLICATION-REPORT.md), [P2/P3 et D-5](B2-04-P2P3-APPLICATION-REPORT.md).

## 1. Application des 211 lignes M-1

Source : [B2-04-MICROCOPY.csv](B2-04-MICROCOPY.csv), lignes hors groupe « Référentiel ». Chaque littéral est remplacé dans
son fichier par la proposition validée.

| Résultat | Lignes |
|---|---|
| Appliquées | 183 |
| Identiques (proposition = texte actuel, par exemple CAPTURES / ASSETS) | 8 |
| Couvertes par P1/P2/P3 : le libellé validé du référentiel prime ([B2-04-MICROCOPY-COVERED.csv](B2-04-MICROCOPY-COVERED.csv)) | 20 |
| **Total** | **211** |

Harmonisations (§4.2) :

- « 1 éch. sur 2 » et « une valeur sur deux » deviennent **every 2nd sample** (source et infobulle de l'oscilloscope) ;
- « Événements perdus » devient **Dropped events** (ligne et compteur des diagnostics).

Les formes écartées (« every second sample », « 1 of 2 samples », « Lost events ») n'apparaissent plus dans les sources de
l'interface.

Recouvrements :

- Le script de remplacement avait aussi touché quatre clés de recherche de `nomenclatureText`, qui doivent rester le
  libellé actuel du référentiel : « autorisée », « accordée », « Cross Audio (post-chaînes) » et « Courbe ».
- Ces clés ont été rétablies. Le contrôle vérifie désormais chaque clé contre la table.
- Le fragment « (non modulé) » de l'Inspector, isolé par P1, devient « (not modulated) ».

## 2. Complément d'inventaire (à confirmer par le propriétaire)

L'outil d'inventaire avait classé en anglais **79 littéraux français affichés**, surtout des chaînes courtes ou sans
accent : « cellule », « Hauteur », « Forme », « Commun », « LECTURE », « Preset suivant », « MONITEUR »… Ils n'étaient donc
pas dans la liste M-1 validée. Un 80ᵉ (« entier exact ») a été relevé après `098c4b9` (§3.1).

- Le critère M1-APPLY exige qu'aucun littéral français ne reste affiché.
- Les 79 littéraux sont traduits, en cohérence avec le glossaire validé, par exemple :
  - « Panic latch », « PM bound », « Limiter », « authorizations » ;
  - PLAYING, en paire avec STOPPED déjà validé ;
  - « Next preset », en paire avec « Previous preset ».
- La liste complète est versionnée dans [B2-04-MICROCOPY-COMPLEMENT.csv](B2-04-MICROCOPY-COMPLEMENT.csv). Chaque ligne a le
  statut « appliqué, à confirmer ». Ces traductions ne sont pas présentées comme validées.
- Chaque ligne est réversible séparément.
- **Confirmé par le propriétaire le 2026-11-29** (80 lignes, statut mis à jour dans le fichier).

Cas notable : l'état de transport « LECTURE » avait été rangé dans le groupe « Référentiel », parce que le même mot
désigne l'onglet LECTURE (READ). M-1 avait donc traduit « ARRÊT » en STOPPED mais laissé « LECTURE ». Il devient PLAYING.

## 3. Audit (partie AUDIT du critère)

Mesure intégrée au test M1-APPLY. Elle porte sur les littéraux de `ui/` et `ui/r2/`, hors commentaires, hors clés de
recherche de `nomenclatureText` et hors constantes de famille.

- Un littéral est signalé s'il contient une lettre française (é, è, à, ç, « »…) ou un mot français courant.
- Les symboles employés en anglais (→, ›, ·, …, “ ”, −, ±, ≤, ≠, —) ne sont pas signalés.
- Résultat publié avec `098c4b9` : 1 146 littéraux examinés, 0 littéral français affiché restant. **Ce résultat était
  faux** (correction ci-dessous).

Exception documentée : `DiagnosticEditor` (éditeur de diagnostic hors produit, jamais créé par le plugin).

### 3.1 Correction de l'audit (commit suivant `098c4b9`)

Une contre-vérification indépendante a comparé, pour chaque mot des littéraux de `ui/`, sa fréquence en français et en
anglais (bibliothèque `wordfreq`, hors dépôt, une seule fois). Elle a trouvé **trois littéraux français affichés** que la
liste de mots de l'audit ne contenait pas :

| Fichier | Littéral | Affichage | Correction |
|---|---|---|---|
| `ui/EngineeringView.cpp` (MIDI LEARN) | « inactif » | ligne « Learning: » de l'onglet MIDI LEARN | libellé du référentiel `state.inactive` par `nomenclatureText` : **INACTIVE** (P2 validé). La ligne de l'inventaire était classée « identifiant ou comparaison (non affiché) », groupe « Référentiel » : elle n'était donc ni dans M-1 ni tracée. |
| `ui/EngineeringView.cpp` (DIAGNOSTICS, deux occurrences : HUD et texte d'accessibilité) | « entier exact » | ligne T2 (D) | **exact integer**, ajouté au complément (« appliqué, à confirmer ») : l'inventaire l'avait classé en anglais |

Les autres signalements de la contre-vérification sont des clés de recherche de `nomenclatureText` (jamais affichées),
les constantes de famille et `DiagnosticEditor`.

Mesures prises :

- la liste de mots de l'audit est élargie (mots relevés par la contre-vérification, et mots d'interface courants) ;
- contrôle du contrôle : sur le code de `098c4b9`, l'audit élargi signale exactement les trois littéraux (M1-APPLY ÉCHEC,
  « français affichés restants 3 ») ; après correction, il n'en signale aucun ;
- résultat corrigé : **1 147 littéraux examinés, 0 français affiché restant** ; complément **80 / 80** appliqué (à
  confirmer).

Limite : l'audit reste une liste de mots. Un mot français absent de la liste et sans accent peut encore lui échapper.
La contre-vérification par fréquences lexicales ne laisse pas d'autre cas dans le code actuel.

Observation hors critère : une dizaine de chaînes anglaises gardent l'espace française avant le deux-points (« Undo : »,
« Inspector : », « MIDI Learn : CC »…). Ce ne sont pas des littéraux français. Harmonisation proposée en B2-05, avec la
microcopie.

**EC-29 (nouveau).** Les textes produits par le moteur et le processeur restent en français, parce que `source/` et
`plugin/` sont sous le verrou DSP FINAL LOCK. Ce ne sont pas des littéraux de l'interface, mais ils s'affichent :

- source d'autorisation : « instance neuve », « explicite », « enregistrement », « rendu hors temps reel » ;
- état des liaisons de modulation : « desactivee », « aucune source »… ;
- messages d'état de la barre : « Modulation ajoutee », « Preset sauvegarde : », « … refuse : … ».

Options pour une étape ultérieure :

- (A) table de traduction dans l'interface pour les messages connus, à valider ;
- (B) traduction dans le processeur après levée du verrou ;
- (C) messages techniques en français acceptés jusqu'à 0.5.x.

Recommandation : (A), dans B2-05. Ces messages sont aussi ceux de l'accessibilité.

## 4. Mesures dBFS

La crête de la barre (PEAK), l'afficheur PEAK et la ligne de mesure de l'Inspector suivent le format §6 « dBFS (mesure) » :

- une décimale ;
- signe moins typographique ;
- « −inf » sous −119 dBFS.

La saisie numérique accepte ce signe.

## 5. Tests mis à jour (chaîne affichée seulement, critère inchangé)

| Critère | Mise à jour |
|---|---|
| UI04-OPS | Titres accessibles traduits : Evolve rate (Hz), Preset FM topology, Envelope editor, LFO CUSTOM SHAPE, ROUTE CUSTOM CURVE, Wavetable bank, Profile |
| EC01-EC02-FIX | « final output », aucune mention « before gain » ni « avant gain » ; « INDICATIVE » |
| EC19-FIX | Infobulle PLASMA : « Alt+click, Delete or menu: default », jamais « double-click: default » |
| HUD-DATA | Ligne « Limiter » des diagnostics ; valeur PEAK au format §6 |

Nouveau critère : **M1-APPLY** (`tests/wrapper/B204Tests.cpp`), inscrit à l'inventaire.

## 6. Résultat

Mesure locale (Linux, Xvfb) : 103 critères, seul échec AUT-02 (connu), barrière PASS (même résultat après la correction
de §3.1).

- M1-APPLY : PASS.
- B204-APPLY, P1-APPLY, UI04-*, NC-G et HUD-* : PASS.
- `git diff d2d08ac -- source/` vide, `plugin/` inchangé.

Clôture de B2-04 : mesure CE-B2-09, arbitrage DB2-13 (noms Z), confirmation du complément d'inventaire, EC-29.

# R2-S — ENGINEERING : moins d'onglets, moins de jargon (étape 7 du plan d'action, A-10)

Étape 7 du plan d'action de la recette du 2026-12-01 (`H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md` §3) :
« ENGINEERING fait console de développeur » (A-10) ; remèdes retenus : règle des onglets (INC-14) et moins de jargon.
Méthode du projet : relevé, puis cahier des charges et maquettes **validés par le propriétaire avant tout code** ; critères
enregistrés avant mesure ; tests, barrière, CI macOS ; essai dans Reason par Claude puis en main par le propriétaire.

Rédigé le 2026-12-05, après la validation de BANK LAB (étape 6, 11 h 56).

## 1. Relevé (build 0.5.0-b263391004, 1440 × 900)

Captures du Mac (`local-build/out-78729a32357b-263391004/ui_ui04_eng_*.png`) et relevé des textes visibles par le banc
(`SBD_S7_RELEVE=1`, fonction `releveS7` de `tests/wrapper/R2RTests.cpp`).

Navigation actuelle : deux rangées d'onglets, 5 groupes (NETWORK, MODULATION, BANK LAB, STATE, TOOLS) et 10 outils.

| Outil (groupe) | Contenu | Place occupée | Jargon relevé |
|---|---|---|---|
| FM NETWORK (NETWORK) | réseau, GRAPH / LIST, filtres | toute la page | déjà simplifié en O-3 |
| CROSS NETWORK (NETWORK) | réseau, GRAPH / LIST, filtres | toute la page | déjà simplifié en O-3 |
| MODULATION (MODULATION) | matrice NEURAL / TABLE | toute la page | « global matrix (StableModRouteID) · mode activity = published sources (engine) », « (validated, Undo) », « the view choice is not saved in the preset » |
| MIDI LEARN (MODULATION) | 2 boutons, un message | un quart de page | « GLOBAL per-user mapping », « reserved CCs excluded », « autonomous armings cannot be learned », « WT X (wt.x) », « Learning: INACTIVE », « 0 assignment(s) » |
| BANK LAB | refait à l'étape 6 | toute la page | — |
| VOICE / TUNING (STATE) | 18 commandes | moitié haute | « A4 REF », « BEND DN », « Micro-tuning (pitch classes, ct) » |
| PRESETS / STATE (STATE) | liste, 3 boutons, 2 champs, 1 interrupteur | un quart de page | « seed 5b0d5eed », « Randomize/Mutate/Evolve counters », « State format: version 4 (unchanged) », dossier complet, « [factory] #init » |
| CAPTURES / ASSETS (STATE) | 7 boutons, un message | un dixième de page | « R2 CAPTURES », « slot is armed AND authorized », « factory:saw », « .sdwt library », « user banks » |
| RANDOMIZE (TOOLS) | 2 listes, 2 valeurs, 7 boutons, 8 cases | un tiers de page | « COMMIT », « locks: 0 parameter(s) (Inspector › Randomize lock) » |
| DIAGNOSTICS (TOOLS) | 23 rangées, 2 préférences | toute la page | « T2 (D) », « Thiran a= », « host / engine Fs », « Non-finite », « Guard », « PM bound », « ELP », « TA log », « event 0x… » |
| INSPECTOR (tous les espaces) | réglage choisi | colonne de droite | « EFFECTIVE (engine, decimated sample) », « RATES: CONTROL, AUDIO », « path wt », « STABLE ID wt.x » |

Quatre outils sont presque vides (MIDI LEARN, PRESETS / STATE, CAPTURES / ASSETS, RANDOMIZE) et un l'est à moitié
(VOICE / TUNING) : la règle INC-14 (« pas d'onglets tant que la place suffit ») demande de les réunir.

## 2. Proposition

### 2.1 Onglets (maquettes n° 1 et n° 2)

Une seule rangée de 6 onglets, sans second niveau : **FM NETWORK · CROSS NETWORK · MODULATION · BANK LAB · SETUP ·
TOOLS**.

- **SETUP** réunit, en sections titrées : VOICE, TUNING, PRESETS, MIDI LEARN, CAPTURES (maquette n° 1).
- **TOOLS** réunit RANDOMIZE et DIAGNOSTICS (maquette n° 2).
- Les 10 adresses d'outil restent les adresses internes stables (navigation de l'Inspector, liens « reveal », bancs) :
  ouvrir l'adresse de PRESETS ouvre SETUP sur sa section.

### 2.2 Mots (A-10)

Liste complète, ancien texte et texte proposé : [S-NOUVEAUX-TEXTES.csv](S-NOUVEAUX-TEXTES.csv) (40 lignes). Règles :
plus de noms internes (identifiants, chemins de code, formats), plus d'abréviations de développeur, des phrases courtes
de musicien. Les détails techniques utiles à un rapport de bug (graine, compteurs, format d'état, dossier des presets,
banques) **ne disparaissent pas** : ils passent dans DIAGNOSTICS.

### 2.3 INSPECTOR (option)

Même règle pour quatre lignes de l'Inspector (« EFFECTIVE … (engine, decimated sample) », « RATES », « path »,
« STABLE ID ») : proposition à part, parce que l'Inspector sert dans les trois espaces.

## 3. Ce qui ne change pas

Commandes, comportement, paramètres et identifiants d'automation (StableID), format du preset et de l'état, sons ;
FM NETWORK, CROSS NETWORK, MODULATION (hors deux lignes de texte) et BANK LAB gardent leur page.

## 4. Critères (enregistrés avant toute mesure)

| Critère | Exigence | Mesure |
|---|---|---|
| S-TAB-01 | Une rangée de 6 onglets ; les 10 adresses d'outil ouvrent la bonne page et la bonne section | Banc |
| S-SAME-01 | Chaque commande des 10 outils existe toujours, même identifiant, même action (inventaire avant / après identique) | Banc |
| S-FIT-01 | SETUP et TOOLS : ni chevauchement ni débordement ; à 1440 × 900 aux zooms 75 et 100 %, ni défilement (ENG-VS) ; en dessous, défilement selon la règle de R2-K | Banc, puis Mac |
| S-TXT-01 | Aucun nom interne ni mot de la liste de jargon (§1) dans les textes visibles d'ENGINEERING (libellés, boutons, listes, champs, titres, afficheurs ; les infobulles, qui n'étaient pas dans le relevé, sont remplacées par les bulles d'aide en S-4) | Banc |
| S-KEY-01 | Ordre de tabulation dans SETUP et TOOLS : de haut en bas, section par section ; focus visible | Banc |
| S-COST-01 | Dessin de SETUP et de TOOLS ≤ 2 ms (médiane de 31), comme BL-COST-01 | Banc, puis Mac |
| S-PAINT-01 | *Ajouté le 2026-12-05 après l'essai dans Reason (défaut D-S-1), avant la mesure de la correction* : changement de page par l'onglet (30 passages, 2 tailles) : aucun pixel ne change hors des zones invalidées | Banc (pair de test, zones invalidées) |
| S-DIAG-01 | *Ajouté le 2026-12-05 après l'essai dans Reason (défaut D-S-2), avant la mesure de la correction* : DIAGNOSTICS aux tailles de référence (1440 × 900 et 1180 × 760, Inspector fermé ou ouvert, 960 × 640) : aucune valeur coupée, valeurs affichées puis les plus longues (construction réelle, 192 kHz, 100 %, 999,99 ms, compteurs à 7 chiffres) ; chemin, message et modules relevés | Banc |

Bancs existants touchés : ENG-VS, ENG-LAY, COV-R1 (dénominateurs republiés), B204-APPLY et M1-APPLY (occurrences
retirées déclarées), EC-27, WS-E01 à WS-E07 (table groupe → outils) : chaque reprise est déclarée, jamais abaissée.

## 5. Phases

1. S-1 : rangée d'onglets et page SETUP ; S-2 : page TOOLS ; derrière un interrupteur éteint dans le plugin.
2. S-3 : mots de la liste validée ; « A4 REFERENCE » et « BEND DOWN » (libellés de la table, seul emplacement : SETUP) changés
   à la mise en service ; retrait du code de l'ancienne page BANK LAB et des occurrences retirées.
3. S-4 : textes des bulles d'aide d'ENGINEERING (reste de R2-P), à faire valider.
4. Mise en service sur décision du propriétaire, construction sur le Mac, essai dans Reason par Claude, puis en main.

## 6. Questions au propriétaire

1. La disposition : une rangée de 6 onglets, SETUP et TOOLS comme sur les maquettes ?
2. Les mots de `S-NOUVEAUX-TEXTES.csv` (sauf l'Inspector) ?
3. L'Inspector : appliquer aussi la règle à ses quatre lignes techniques ?

## 7. Avancement

- 2026-12-05, 12 h 15 : disposition, 37 textes et lignes de l'Inspector validés par le propriétaire.
- S-1 et S-2 faits derrière l'interrupteur `UiContext::eng7` (éteint dans le plugin ; les bancs l'allument avant de
  construire l'éditeur, `eng7ForTests`) : rangée de 6 onglets, SETUP et TOOLS en sections, textes validés, quatre lignes
  de l'Inspector. Bancs `tests/wrapper/R2STests.cpp` : S-TAB-01, S-SAME-01 (88 commandes avant et après), S-FIT-01,
  S-TXT-01, S-KEY-01, S-COST-01 (commandes de SETUP et de TOOLS gardées en image, comme BANK LAB).
- Bancs existants avec l'interrupteur allumé (simulation de mise en service : `SBD_ENG7_ON=1`, ou `SBD_S7_FIX=<bancs>`
  pour une partie) : 30 critères touchés au premier passage. Corrections du code : DIAGNOSTICS dispose ses cinq tables
  par rangées selon leur largeur utile (aucune clé ni valeur courante coupée : HUD-KEYS, RI-DIAG-01 ; 1440 × 900 :
  trois colonnes puis deux tables, comme la maquette n° 2) ; les tables gardent leur image dans l'afficheur lui-même
  (`HudDisplay::setKeepImage`) au lieu d'une image de composant, même rendu dans la fenêtre et seul (HUD-CTX) ; touches
  CLEAR de CAPTURES à leur largeur R1 (COV-R1). Reprises déclarées des bancs, chacune fondée sur un mot ou une
  disposition validés, aucune exigence abaissée : [S-REPRISES-DES-BANCS.csv](S-REPRISES-DES-BANCS.csv) (aide commune
  `tests/wrapper/S7Compat.h`, active seulement interrupteur allumé) ; occurrences retirées
  [S-RETIRED-OCCURRENCES.csv](S-RETIRED-OCCURRENCES.csv) ; dénominateurs republiés
  [S-COVERAGE-DENOMINATORS.csv](S-COVERAGE-DENOMINATORS.csv). Interrupteur de service : `kEng7InService`
  (`ui/Components.h`), éteint.
- Mise en service simulée avant la question (interrupteur de service allumé et deux amendements de libellés appliqués,
  essai local non poussé) : suite complète du wrapper passée hors AUT-02 (échec connu). CI macOS verte au commit
  41fcb645 (ARCH-G4, R2-B2, R2-B1), après correction d'un arrêt de BANK LAB pendant APPLY vu par la CI
  (mémoire des banques laissées rendue hors du fil de l'interface : voir `R-BANK-LAB/README.md`).
- 2026-12-05, réponse lue à 15 h 53 : mise en service décidée par le propriétaire (« Oui, mettre en service
  (Recommandé) ») ; licence JUCE déclarée pour la construction locale : « Starter, comme avant ». Interrupteur
  `kEng7InService` allumé ; « A4 REFERENCE » et « BEND DOWN » appliqués ([S-AMENDMENTS.csv](S-AMENDMENTS.csv)).
- Essai dans Reason par Claude (2026-12-05, version ba4ab76, build 263391629 installé par le propriétaire) :
  [essai-reason/RAPPORT.md](essai-reason/RAPPORT.md). Défaut D-S-1 (plaques de TOOLS restées à l'écran sous SETUP) :
  la vue est repeinte quand la page change ; critère S-PAINT-01 ajouté avant la mesure, en échec sans la correction
  (4 passages sur 60, jusqu'à 25 961 pixels non invalidés), réussi avec. Observation O-1 : « Last message » vide → « — ».
- Suite de l'essai (16 h 57 à 17 h 01, écran déverrouillé) : Inspector, MIDI LEARN, bouton PRESETS, corrections D-BL-1 et
  D-BL-3 de BANK LAB, RANDOMIZE puis UNDO conformes ; défaut D-S-2 (ligne Version coupée, Inspector ouvert) corrigé,
  critère S-DIAG-01 ajouté avant la mesure (en échec avec l'ancien format, réussi avec le nouveau).
- Version corrigée b218e42 (CI verte), construite et installée par le propriétaire ; son essai en main : « Validé »
  (réponse lue le 2026-12-05 à 17 h 57). Étape 7 close.
- Ménage du code (choix du propriétaire, réponse lue le 2026-12-05 vers 18 h 00) : l'ancienne ENGINEERING et les deux
  interrupteurs (`UiContext::eng7`, `UiContext::bankLab`) sont retirés ; S-SAME-01 relit l'inventaire figé avant le
  retrait ([S-INVENTAIRE-AVANT.txt](S-INVENTAIRE-AVANT.txt)) ; 0 image différente sur 114 :
  [MENAGE-DU-CODE.md](MENAGE-DU-CODE.md).
- Phase S-4 (choix du propriétaire, réponse lue le 2026-12-05 à 18 h 55 : « Bulles d'ENGINEERING (Recommandé) ») :
  relevé des commandes d'ENGINEERING et de l'INSPECTOR sans bulle (`SBD_R2P_PROBE_ENG=<fichier>`, une affectation MIDI,
  une liaison de modulation, vues TABLE et cartes comprises) ; 71 textes rédigés en français et en anglais (comportements
  lus dans le code), à valider : `R2P-TEXTES.csv`, pages « ENGINEERING / … » et « INSPECTOR » ; 4 textes validés repris
  tels quels (TOPOLOGY…, SOURCE, CURVE, ON). Commandes raccordées à leur référence ; rien n'entre dans le plugin avant
  validation (un onglet sans texte validé garde son infobulle). Essai local avec les textes compilés : RP-TXT-01 étendu à
  ENGINEERING et à l'INSPECTOR (960 commandes, toutes avec bulle FR et EN, hors réseaux et défilement), RP-FIT-01 réussi.
- Défaut D-S-3 (trouvé pendant ce relevé) : MODULATION › TABLE montrait l'identifiant interne dans la liste des
  destinations (« WT X  (wt.x) ») et « the view choice is not saved in the preset » dans l'aide clavier. Relevé de S-TXT-01
  renforcé avant la correction (une liaison de modulation, vues TABLE des trois outils réseau) : en échec, puis réussi
  après correction (nom seul, les 734 noms étant uniques ; membre de phrase retiré).
- 2026-12-05, réponses lues à 19 h 50 : 71 textes validés (« Oui, tout valider (Recommandé) ») et bulles d'aide mises
  en service (« Oui, en service (Recommandé) ») ; RP-TXT-01 étendu à ENGINEERING et à l'INSPECTOR (960 commandes) ;
  S-SAME-01 : HELP LANGUAGE, montré avec les bulles, attendu en plus (ajout déclaré). Phase S-4 faite ; essai dans
  Reason à la prochaine version.

# B2-06 — Intégrité de la télémétrie : rapport

Date : 2026-11-29. Périmètre : [B2-00-DOSSIER.md](../B2-00-DOSSIER.md) (B2-06), INT-10, CD-01 à CD-08, TEL-01, TEL-03,
TEL-05, TEL-06 ([R2-TELEMETRY-FEASIBILITY.md](../../R2-TELEMETRY-FEASIBILITY.md)). Critères enregistrés avant mesure :
[B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md), addendum B2-06 (commit `819c042`). Tests :
`tests/wrapper/B206Tests.cpp`. Inventaire : [B2-06-TELEMETRY-INVENTORY.csv](B2-06-TELEMETRY-INVENTORY.csv).

## 1. En bref

Les afficheurs montraient déjà des données réelles (EC-01 et EC-02 corrigés en B2-03). Il manquait trois choses :

- **dire quand il n'y a pas de donnée** : avant le premier bloc audio, ou quand l'hôte cesse de faire traiter l'audio,
  la crête, l'oscilloscope, le spectre et la charge CPU restaient figés sur leur dernière valeur, présentée comme
  courante. Ils affichent maintenant **NO DATA** ;
- **séparer « transport arrêté », « autonomie suspendue » et « silence »** (TEL-05) : la sortie a sa propre ligne
  (SIGNAL / SILENCE), déduite de la seule crête mesurée ;
- **un inventaire vérifié automatiquement** de chaque donnée du moteur lue par l'interface (INV-11).

Trois écarts enregistrés et corrigés : EC-32 (crête de la barre rouge sous 0 dBFS à cause du compteur ELP), EC-33
(source de l'ordre Z qui citait « DSP engine 0.3.3 » au lieu d'un calcul de l'interface) et EC-34 (mesures figées
présentées comme courantes).

## 2. Résultats (Linux, Xvfb ; identiques sous macOS : CI de production 93, preuves 28, `50176d8`)

| Critère | Résultat local | Mesure |
|---|---|---|
| **TEL-INV** | PASS | 45 champs publiés par `Telemetry` ; 52 lectures relevées dans 6 fichiers de production = 52 lignes d'inventaire ; aucune entrée orpheline (dans les deux sens) ; classes A (51) et B (1) ; aucune donnée C ou D ; aucun accès de `ui/` à un accesseur de test ou interne du moteur |
| **TEL-AVAIL** | PASS | NO DATA avant le premier bloc et après 1 s sans bloc, pour la barre, PEAK, l'oscilloscope, le spectre, la ligne Output, l'Inspector et le CPU ; valeurs égales à la télémétrie dès qu'un bloc est traité ; processeur non préparé : aucune bande de spectre ni fréquence inventée (« not prepared ») ; aucune invalidation périodique en NO DATA |
| **TEL-SRC** | PASS | Parcours de tous les contextes : 9 afficheurs de données du moteur (8 types), aucune source vide ; point de prélèvement « final output » nommé par PEAK, l'oscilloscope, le spectre et la barre (infobulle) |
| **TEL-STATES** | PASS | 8 / 8 combinaisons (transport arrêté ou en lecture × exécution autorisée ou suspendue × crête nulle ou non) : chaque ligne suit sa seule donnée ; scénario réel (hôte arrêté, note jouée) : Transport STOPPED et Output SIGNAL |
| **TEL-PEAK** | PASS | −6 dBFS avec 3 engagements ELP : barre et PEAK non rouges ; +3,5 dBFS : rouges ; maintien de crête calculé par l'interface |
| **TEL-CD** | PASS | CD-03 : aucune primitive de trame, bruit ou rémanence dans les peintres ; CD-04 : Core STATIC PREVIEW, aucune donnée ESTIMATE ; CD-06 : INDICATIVE et bande ; CD-07 : aucune lecture d'étape ou de niveau d'enveloppe ; CD-08 : restriction Z non arbitrée signalée (et absente quand A et B sont du même domaine) |
| HUD-SRC, HUD-DATA, HUD-REPAINT, HUD-REPAINT-PANELS, EC01-EC02-FIX, EC03-FIX, COV-R1, M1-APPLY | PASS | Sans régression (M1-APPLY : 1 proposition remplacée par la correction EC-33, comptée à part) |

Barrière locale et macOS : 118 critères, seul échec AUT-02 (connu), PASS. CI de production 93 SUCCESS ; preuves macOS 28
SUCCESS ; laboratoire 29 SUCCESS. `git diff d2d08ac -- source/` vide, `plugin/` inchangé.

**GC-01 (run 28, deux alternances, VM).** GS-02 PASS (×1,30), GS-03 PASS (0 zone invalidée au repos), GS-05 PASS
(×1,08), GS-06 PASS (×1,24) ; GS-04 et GS-07 NON CONCLUANTS (VM). GS-01 : ÉCHEC v3 sur ENG-5@150 (médiane ×1,53),
**NON CONCLUANT** à l'appariement (aucun dépassement reproductible sur 42 séries ; ENG-5 est une vue de contrôle sans
grande monture, que B2-06 ne modifie pas ; son ratio varie de ×0,94 à ×1,53 entre les runs 21 et 28). Le résidu ENG-8
de DB2-14 est à ×1,49 (non reproductible). Vigilance reportée à B2-07 (M3). Dans le banc, sans audio, l'oscilloscope
affiche NO DATA au lieu d'une trace plate : rendu plus léger, aucune invalidation ajoutée.

## 3. Mesure et état

Distinction enregistrée avec les critères :

- une **mesure** (crête, oscilloscope, spectre, charge CPU) décrit le signal du dernier bloc. Sans bloc traité, elle n'est
  plus courante : NO DATA ;
- un **état** (valeurs Effective, autorisation, transport, compteurs cumulés) décrit le moteur. Sans bloc, le moteur ne
  change pas : la dernière valeur publiée reste l'état réel et reste affichée.

La disponibilité est déduite par l'interface (classe B) : l'anneau de l'oscilloscope avance à chaque bloc traité. Trois
états : jamais publié (aucun bloc depuis l'ouverture), courant (bloc reçu depuis moins de 30 lectures, soit 1 s à
30 Hz), arrêté (plus de 30 lectures sans bloc). Aucune lecture ni écriture sur le thread audio n'est ajoutée.

## 4. Changements de production

| Changement | Fichier | Raison |
|---|---|---|
| `TelemetryWatch` : disponibilité des mesures, une lecture par tick de l'éditeur | `ui/TelemetryWatch.h` (nouveau), `ui/Components.h`, `ui/MainEditor.cpp` | INT-10 |
| Barre : `PEAK NO DATA` sans bloc ; infobulle avec le point de prélèvement, la cadence de lecture et le motif | `ui/MainEditor.cpp` | INT-10, CD-02 |
| Barre : rouge seulement au-delà de 0 dBFS ; le compteur ELP reste affiché sans colorer la crête | `ui/MainEditor.cpp` | **EC-32**, CD-05 |
| Inspector : Effective et mesure de crête NO DATA tant qu'aucun bloc n'est publié (plus de « not modulated » déduit sans donnée) | `ui/MainEditor.cpp` | INT-10 |
| PEAK : NO DATA, sans barres ni maintien ; maintien remis à zéro | `ui/PerformanceView.cpp`, `ui/r2/R2Hud.cpp` | INT-10 |
| Autonomy : ligne **Output** (SIGNAL, SILENCE, NO DATA), de la seule crête | `ui/PerformanceView.cpp` | TEL-05 |
| Oscilloscope et spectre : NO DATA à la place de la trace ; repeint au seul changement d'état ; fréquence inconnue = aucune bande (le repli inventé à 24 kHz est supprimé) | `ui/Monitors.cpp/.h`, `ui/r2/R2Hud.cpp/.h` | INT-10, CD-06 |
| Diagnostics : Fs « not prepared » si inconnue ; CPU NO DATA sans bloc | `ui/EngineeringView.cpp` | INT-10 |
| Ordre Z : source « computed from parameters: engine composition order (Z-CONTRACT §3) » ; ordre et restriction exposés à l'accessibilité | `ui/SoundDesignView.cpp` | **EC-33**, CD-08 |
| `HudDisplay` : l'état d'indisponibilité compte dans la comparaison (repeint au changement) | `ui/Components.cpp` | HUD-REPAINT |

Tests modifiés sans changer leur critère : COV-R1 identifie la crête de la barre par l'objet (le texte « dB » disparaît en
NO DATA) ; la capture de l'éditeur traite un bloc avant chaque lecture ; M1-APPLY compte à part une proposition M-1
remplacée par une correction enregistrée ([B2-06-M1-SUPERSEDED.csv](B2-06-M1-SUPERSEDED.csv)).

## 5. Inventaire (INV-11)

52 lignes, une par lecture d'un champ de `Telemetry` dans un fichier de production. Colonnes : fichier, champ, donnée
(T-xx du document de faisabilité), classe, afficheur, source affichée, nature (mesure ou état), remarque. L'éditeur de
diagnostic hors produit (`DiagnosticEditor`, jamais créé par le plugin) est exclu de l'inventaire mais inclus dans
l'audit TEL-03. Les afficheurs qui ne lisent que le registre ou l'état du processeur (Drone, armements, ordre Z) ne
figurent pas dans l'inventaire de télémétrie ; leur source est vérifiée par TEL-SRC.

## 6. Libellés nouveaux (proposés, non validés)

`NO DATA`, `SIGNAL`, `SILENCE`, la clé `Output` et les motifs `no audio block processed` / `audio processing stopped`
ne figuraient pas dans le référentiel. **Validés par le propriétaire le 2026-11-29** ([DB2-15](../B2-DECISIONS-PENDING.md) = A),
avec le seuil de 1 s et la correction EC-33.

## 7. Limites et réserves

- **Crête échantillonnée** : la crête publiée est le maximum du dernier bloc, lu 30 fois par seconde ; la crête d'un bloc
  tombé entre deux lectures n'est pas vue (limite du moteur 0.4.1, classe A). L'infobulle de PEAK le dit.
- **Seuil de 1 s** : un hôte qui enverrait des blocs à moins de 1 par seconde serait vu comme arrêté. Aucun cas connu ;
  seuil validé (DB2-15 = A).
- **Jugement visuel** : CD-03 (aucun effet CRT) et la lisibilité des trois états (TEL-05), jugés par le propriétaire sur
  les captures `tel-1-before-first-block.png`, `tel-2-live.png` et `tel-3-processing-stopped.png` du run 28 : acceptés.
- **EC-33** : le texte de source de l'ordre Z modifie une traduction M-1 validée ; la correction porte sur le contenu (la
  donnée est calculée par l'interface, le moteur est 0.4.1), pas sur la traduction. Confirmée (DB2-15 = A).

## 8. Verdict (2026-11-29, « go » du propriétaire)

**B2-06 clos : GO technique avec réserves.**

- DB2-15 = A : libellés des états, seuil de 1 s et correction EC-33 validés ;
- captures du run 28 acceptées ([PB/runs/macos/run28-50176d8](../PB/runs/macos/run28-50176d8)) : CD-03 et lisibilité
  des trois états (TEL-05) ;
- réserve : GS-01 (ENG-5@150, non reproductible sur VM), vigilance en B2-07 sur M3 ; limite de la crête échantillonnée
  (§7), propre au moteur 0.4.1.

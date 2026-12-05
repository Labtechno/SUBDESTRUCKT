# R2-S (étape 7, ENGINEERING) — essai délégué dans Reason, 2026-12-05

Essai fait par Claude, par Computer Use (en arrière-plan), sur le Mac du propriétaire (Mac Studio M4 Max), dans
Reason 14, le 2026-12-05 à partir de 16 h 36 (heure de Paris). Morceau de test neuf « Sans titre », jamais enregistré ;
une instance SUBDESTRUCKT créée par le menu Créer › Modules instrumentaux. Aucune note jouée.

## Version essayée

| Élément | Valeur | Preuve |
|---|---|---|
| Commit | ba4ab76eb78022c721c9bff03d6f10601b5967c0 (nouvelle ENGINEERING mise en service) | `03-version-diagnostics.jpg` |
| Build | 0.5.0-b263391629 | ligne Version de DIAGNOSTICS › ENGINE, dans le plugin chargé par Reason |
| Construction | locale sur le Mac, commande Terminal lancée par le propriétaire ; licence JUCE déclarée par lui : starter (réponse cochée, lue à 15 h 53) | `local-build/out-ba4ab76eb780-263391629/machine.txt` |
| Barrière locale | PASS ; échecs du cœur tous connus et documentés ; seul échec du wrapper : AUT-02 (connu) ; 339 critères du wrapper réussis sur 340 | `gate.log`, `wrapper_tests.log` |
| Installation | par le propriétaire (Installer.pkg) ; bundle installé : CFBundleVersion 263391629 | `Info.plist` du bundle installé |
| CI macOS du commit | ARCH-G4, R2-B2 et R2-B1 : succès | GitHub Actions |

## Contrôles

| # | Contrôle | État | Preuve |
|---|---|---|---|
| 1 | Version chargée par Reason = version installée (commit ba4ab76eb780, build 263391629) | PASS | `03-version-diagnostics.jpg` |
| 2 | ENGINEERING : une seule rangée de 6 onglets (FM NETWORK, CROSS NETWORK, MODULATION, BANK LAB, SETUP, TOOLS), plus de second niveau | PASS | `01-six-onglets.jpg` |
| 3 | TOOLS : RANDOMIZE puis DIAGNOSTICS ; à 1440 × 900, ENGINE, SAFETY COUNTERS et STATE en trois colonnes, PRESET DETAILS et SOUND FILES dessous ; mots validés (Version, Sample rate, Quality (×2), Feedback delay, Soft clip (+24 dBFS), Authorizations…) ; aucune valeur coupée | PASS | `02-tools.jpg` |
| 4 | SETUP : VOICE, TUNING (« A4 REFERENCE », 12 réglages de notes), PRESETS (« RESTORE DRONE WITH THE PROJECT », ligne d'état simple), MIDI LEARN (LEARN, CANCEL, message vide en mots simples), CAPTURES (CAPTURE NOW, six CLEAR) ; « BEND DOWN » | PASS | `05-setup-apres-repeint.jpg` |
| 5 | Passage de TOOLS à SETUP par l'onglet : l'écran suit | **ÉCHEC → D-S-1** | `04-setup-defaut-D-S-1.jpg` |
| 6 | Inspector : « BASE », « NOW = BASE (not modulated) », « RANGE », « UNIT », « DEFAULT » ; bloc technique réduit à « automation yes » (plus de RATES, path ni STABLE ID) | PASS | `06-inspector.jpg` |
| 7 | MIDI LEARN : LEARN donne « Target: WT X · Move a knob on your MIDI controller… » ; CANCEL revient à « Target: WT X » | PASS | `07-learn.jpg`, `08-learn-cancel.jpg` |
| 8 | Bouton PRESETS de la barre : ouvre ENGINEERING › SETUP (section PRESETS) | PASS | `09-bouton-presets-vers-setup.jpg` |
| 9 | BANK LAB, correction D-BL-1 : SNAP affiche ON puis OFF | PASS | `10-bank-lab-snap-on.jpg` |
| 10 | BANK LAB, correction D-BL-3 : INVERT puis APPLY (« Applied: UNDO goes back to the bank before »), UNDO : banque d'avant, « No change waiting » | PASS | `11-bank-lab-apply.jpg`, `12-bank-lab-undo.jpg` |
| 11 | RANDOMIZE (WT X passe à 0.24) puis UNDO (0.00, REDO possible) | PASS | `14-randomize.jpg`, `15-randomize-undo.jpg` |
| 12 | TOOLS, Inspector ouvert à 1440 × 900 : aucune valeur coupée dans DIAGNOSTICS | **ÉCHEC → D-S-2** | `13-tools-inspector-defaut-D-S-2.jpg` |

Pause de 16 h 44 à 16 h 57 : écran du Mac verrouillé (les clics demandent l'écran déverrouillé). Pendant la pause, le son
de l'instance avait été modifié (étoile après le nom du preset) ; chaque action de l'essai a été annulée (CANCEL, UNDO,
SNAP remis à OFF). La correction D-BL-2 (molette au-dessus des vignettes en petite fenêtre) demande de rétrécir la fenêtre :
elle reste vérifiée par le banc BL-FIT-01 (réussi sur ce Mac, `wrapper_tests.log`).

## Défaut

**D-S-1** — En passant de TOOLS à SETUP, deux cadres vides restaient sous les sections de SETUP : le fond de la plaque
DIAGNOSTICS de TOOLS n'était pas redessiné ; seules les zones des tableaux masqués l'étaient (d'où deux « cadres »).
Les plaques des sections sont peintes par la vue elle-même ; en changeant de page, rien ne demandait de les redessiner.
Un aller-retour par SOUND DESIGN effaçait le défaut (`05-setup-apres-repeint.jpg`). Les captures des bancs redessinent
tout et ne le montraient pas.
Correction : la vue est repeinte quand la page change (`EngineeringView::showTab`). Critère ajouté avant la mesure de la
correction, **S-PAINT-01** (pair de test, zones invalidées) : sans la correction, 4 passages sur 60 en échec (SETUP ↔
TOOLS, jusqu'à 25 961 pixels changés hors des zones invalidées) ; avec, 0.

**D-S-2** — Inspector ouvert à 1440 × 900, la ligne Version d'ENGINE était coupée (« 0.5.0-b263391629 · commit
ba4ab76eb… ») : une vraie construction a un numéro de 9 chiffres et un commit, plus longs que ceux des bancs locaux
(« b0 », « unknown »), avec lesquels la largeur utile des tableaux avait été mesurée. Correction : la ligne suit le format
de la maquette n° 2 validée (commit court de 7 caractères) et les séparateurs « · » sont simples (Version, Sample rate,
Authorizations). Critère ajouté avant la mesure de la correction, **S-DIAG-01** : DIAGNOSTICS aux tailles de référence,
valeurs affichées puis les plus longues, la ligne Version étant produite par la même fonction que le plugin avec une
construction réelle ; avec l'ancien format, échec à 1440 × 900 Inspector ouvert (ENGINE 400 px), comme sur le Mac ; avec
le nouveau, aucune valeur coupée.

## Observation

**O-1** — STATE › « Last message » restait vide avant le premier message ; il montre désormais « — », comme les autres
lignes sans valeur.

## Suite

Version corrigée b218e4288650b302e97e1b5f566ac9d6e817d718 (D-S-1, D-S-2, O-1) : CI macOS verte (ARCH-G4, R2-B2) ;
construite sur le Mac par le propriétaire (build 263391747, licence déclarée : starter ; barrière PASS ; S-PAINT-01 et
S-DIAG-01 réussis sur ce Mac ; BL-FLUID-01 : arrêt de 14,2 ms pendant APPLY), installée par lui (bundle 263391747,
commit b218e428). Essai en main du propriétaire : **« Validé »** (réponse lue le 2026-12-05 à 17 h 57).

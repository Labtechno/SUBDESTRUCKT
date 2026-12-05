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

Contrôles restants (écran du Mac verrouillé vers 16 h 44 pendant l'essai : les clics demandent l'écran déverrouillé) :
Inspector (ligne NOW, plus de RATES, path ni STABLE ID), LEARN puis CANCEL, RANDOMIZE puis UNDO, bouton PRESETS de la
barre vers SETUP, les 3 corrections de BANK LAB (texte de SNAP, molette, message après UNDO).

## Défaut

**D-S-1** — En passant de TOOLS à SETUP, deux cadres vides restaient sous les sections de SETUP : le fond de la plaque
DIAGNOSTICS de TOOLS n'était pas redessiné ; seules les zones des tableaux masqués l'étaient (d'où deux « cadres »).
Les plaques des sections sont peintes par la vue elle-même ; en changeant de page, rien ne demandait de les redessiner.
Un aller-retour par SOUND DESIGN effaçait le défaut (`05-setup-apres-repeint.jpg`). Les captures des bancs redessinent
tout et ne le montraient pas.
Correction : la vue est repeinte quand la page change (`EngineeringView::showTab`). Critère ajouté avant la mesure de la
correction, **S-PAINT-01** (pair de test, zones invalidées) : sans la correction, 4 passages sur 60 en échec (SETUP ↔
TOOLS, jusqu'à 25 961 pixels changés hors des zones invalidées) ; avec, 0.

## Observation

**O-1** — STATE › « Last message » restait vide avant le premier message ; il montre désormais « — », comme les autres
lignes sans valeur.

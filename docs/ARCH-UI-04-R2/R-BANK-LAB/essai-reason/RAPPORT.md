# R2-R (BANK LAB) — essai délégué dans Reason, 2026-12-05

Essai fait par Claude, par Computer Use, sur le Mac du propriétaire (Mac Studio M4 Max, macOS 26.5.2), dans Reason 14,
le 2026-12-05 de 10 h 11 à 10 h 15 (heure de Paris). Morceau de test neuf « Sans titre », jamais enregistré ; aucun
morceau existant ouvert. Aucune note jouée : l'écoute après APPLY revient au propriétaire.

## Version essayée

| Élément | Valeur | Preuve |
|---|---|---|
| Commit | 78729a32357b8fbfe3653469d308ce0a9178e3fd (nouvelle page en service) | `01-diagnostics-version.jpg` |
| Build | 0.5.0-b263391004 | DIAGNOSTICS du plugin chargé par Reason (ligne Build) |
| Construction | locale sur le Mac, commande lancée par le propriétaire à 10 h 04 ; licence JUCE déclarée par lui : starter (réponse cochée) | `local-build/out-78729a32357b-263391004/machine.txt` |
| Barrière locale | PASS ; pluginval 1.0.4 rigueur 10 PASS ; BL-* 12 sur 12 PASS sur ce Mac ; seul échec connu du wrapper : AUT-02 | `gate.log`, `wrapper_tests.log`, `core_tests.log` |
| Installation | par le propriétaire (Installer.pkg, son mot de passe) ; bundle installé : commit 78729a3, build 263391004 | `Info.plist` du bundle installé |
| CI macOS du commit | ARCH-G4, R2-B2 et R2-B1 : succès | GitHub Actions, runs du 2026-12-05 à 9 h 17 |

Mesures du banc sur ce Mac (pour information) : BL-FLUID-01 opération la plus lente 19,2 ms, plus long arrêt de
l'interface pendant APPLY 7,9 ms ; BL-COST-01 0,61 ms (seuil 2 ms).

## Contrôles

| # | Contrôle | État | Preuve |
|---|---|---|---|
| 1 | Version chargée par Reason = version installée | PASS | `01-diagnostics-version.jpg` |
| 2 | La page BANK LAB remplace l'ancienne et tient sans défiler à 1440 × 900 | PASS | `02-page-a-l-ouverture.jpg` |
| 3 | CREATE (Harmonic Tilt, 16 × 4) : 64 vignettes en 4 tables, numérotées à partir de 1, forme jouée marquée | PASS | `03-create-16x4.jpg` |
| 4 | COPY puis PASTE sur une autre forme : point jaune, bandeau DRAFT « 1 change not heard yet », gris = forme d'avant | PASS | `04-copy-paste.jpg` |
| 5 | Glisser une forme dans sa table (2 vers 6) : décalage des suivantes, points jaunes | PASS | `05-glisser.jpg` |
| 6 | INSERT : copie de la colonne après elle (16 → 17 par table) | PASS | `06-insert.jpg` |
| 7 | DELETE : retour à 16 par table, points jaunes effacés là où rien n'a changé | PASS | `07-delete.jpg` |
| 8 | Crayon : le trait suit la souris, la vignette suit | PASS | `08-crayon.jpg` |
| 9 | LINE + GRID 16 × 8 + SNAP : extrémités sur les croisements | PASS | `09-ligne-snap.jpg` |
| 10 | Texte d'état de SNAP allumé | FAIL (défaut D-BL-1) | `09b-snap-texte-off.jpg` |
| 11 | APPLY : banque « Harmonic Tilt 0 * » jouée, brouillon vide, points jaunes effacés, REVERT et APPLY grisés | PASS | `10-apply.jpg` |
| 12 | UNDO revient à la banque d'avant, REDO la remet | PASS | `11-undo.jpg`, `12-redo.jpg` |
| 13 | Petite fenêtre (1200 × 831) : la page se replie et défile (décision du 2026-12-05, 9 h 10) | PASS | `13-petite-fenetre.jpg`, `14-petite-fenetre-defilee.jpg` |
| 14 | Petite fenêtre : molette au-dessus des vignettes | FAIL (défaut D-BL-2) | `15-molette-sur-vignettes-sans-effet.jpg` (identique à la 14 : rien n'a bougé) |
| 15 | Écoute après APPLY | NON EXÉCUTÉ (jugement d'écoute du propriétaire) | — |
| 16 | IMPORT WAV, EXPORT WAV, SAVE TO LIBRARY, OPEN, menu du clic droit, Alt-glisser, clavier | NON EXÉCUTÉ (fenêtres de fichiers, menus et modificateurs hors de portée du pilotage en arrière-plan ; couverts par BL-OPS-01, BL-KEY-01 et BL-APPLY-01) | — |
| 17 | Liste BANK (banques d'usine) | NON EXÉCUTÉ (liste déroulante non ouvrable en arrière-plan) | — |

Essais : 1 session, 16 captures, 0 plantage, 0 erreur de pilotage. Incidents : 3 défauts (2 relevés par les contrôles 10
et 14, 1 vu sur les captures 11 et 12).

## Défauts

- **D-BL-1** : SNAP allumé affiche toujours « OFF » (le voyant s'allume, l'accroche marche). Cause : l'état hors
  registre de la commande n'était pas reporté sur son texte. Corrigé dans `ui/BankLab.cpp` ; BL-DRAW-01 vérifie
  désormais le texte ON / OFF par le chemin d'un clic (échoue sans la correction, réussit avec).
- **D-BL-2** : en petite fenêtre, la molette au-dessus des vignettes ne fait pas défiler la page quand la grille n'a rien à
  faire défiler (ailleurs, la page défile). Cause : la grille gardait la molette. Corrigé : la grille rend la molette à
  la page quand elle ne peut pas défiler. BL-FIT-01 le vérifie à 1180 × 760 (échoue sans la correction, réussit avec).

- **D-BL-3** : après UNDO ou REDO, le bandeau DRAFT gardait « Applied: UNDO goes back to the bank before ». Corrigé :
  une banque changée ailleurs sans brouillon en cours remet le bandeau à « No change waiting » (texte déjà validé).
  BL-APPLY-01 le vérifie après UNDO (échoue sans la correction, réussit avec).

## Observations (sans correction, à soumettre au propriétaire)

- Après APPLY, une forme dessinée est remise à pleine échelle (la banque normalise chaque forme) : le dessin grandit.
- Le bandeau DRAFT compte les opérations : INSERT puis DELETE de la même colonne comptent 2, même si rien n'a changé.

## Limites

- Essai en arrière-plan (clics et glissers envoyés à la fenêtre du plugin) : ni clavier, ni menus, ni modificateurs.
- La fenêtre du plugin est restée à 1200 × 831 après l'essai (un glisser en arrière-plan ne peut pas sortir de la
  fenêtre pour l'agrandir).

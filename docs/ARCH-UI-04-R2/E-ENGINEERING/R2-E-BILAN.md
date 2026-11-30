# ARCH-UI-04-R2-E — bilan d'étape (2026-11-30)

Ce document est un **bilan d'étape**, remplacé par [R2-E-CLOSURE-REPORT.md](R2-E-CLOSURE-REPORT.md) (lot clos le 2026-11-30). La clôture du lot est une décision du propriétaire ; elle
n'est pas inscrite ici. Détail des protocoles, critères, résultats et validations : [README.md](README.md).

## 1. Fait et validé par le propriétaire (sur captures macOS, cases à cocher)

| Étape | Objet | Critères (macOS) | Run |
|---|---|---|---|
| E-02 | Hiérarchie de l'Inspector | INS-ORD, WS-I02, I07, I09 PASS | 57 (rendu non validé séparément) |
| E-02c | Inspector en bande basse ; exception PERFORMANCE | INS-FORM, INS-BAND, WS-I05, I08, I10 | 59 |
| E-03 | ENGINEERING en largeur ; cinq groupes, dix outils | ENG-LAY, ENG-NAV, WS-E03, E07, E08 | 60 |
| E-04 (1) | Boutons au rendu R1 ; hauteur selon la largeur | COV-R1 (ActionCell 4 104 / 4 104), ENG-VS | 62 |
| E-05 | Listes vides de MODULATION et MIDI LEARN | ENG-EMPTY | 63 |
| E-06 | Clavier de BANK LAB, courbe des routes ; Cmd / Ctrl + clic, Maj + glisser | EC31-BANK, EC31-ROUTE, SERUM-RESET, SERUM-FLAT | 64 |
| E-07, E-07b | Afficheur AUTONOMOUS STATES (EC-45, EC-46 clos) | HUD-KEYS, HUD-TITLE | 65, 66 |
| E-08 | Éditeur de courbe : grille, retournements, plusieurs points | SERUM-GRID, SERUM-FLIP, SERUM-MULTI | 67 |
| E-09 | Régression de vitesse de E-05 corrigée (cadre en contour seul) | GS-01 campagne 5 alternances : 0 dépassement reproductible | 68 |

Barrière macOS au run 67 : PASS, 205 critères, seul échec connu AUT-02. `git diff d2d08ac -- source/` vide, `plugin/`
inchangé (vérifié à chaque envoi).

## 2. Non fait, ou fait en partie

| Sujet | État |
|---|---|
| **Performance et mémoire (GC-01)** | **Correction du 2026-11-30** : la ligne précédente disait « non mesurées depuis R2-D » ; c'était faux. Chaque run macOS mesure GC-01 en deux alternances ; je ne lisais pas ces résultats. Ils montrent une **régression de vitesse d'affichage depuis E-05** (ENG-2, ENG-7, rapport ≈ 2 à 2,5). **Corrigée en E-09** (contour seul) : campagne à cinq alternances au run 68, GS-01 **0 dépassement reproductible** ; validé par le propriétaire. Relevé : ENG-1 (CROSS) non concluant à médian 1,53. Mémoire (GS-05) : médian 1,19, extrême 1,27 (non concluant par l'extrême, EC-44) |
| 36 afficheurs à cadre plat (DB2-12 B) | **Traités en E-11** : monture R1 bornée essayée, critère non tenu (run 70), retour exact au cadre plat ; **cadre plat définitif par décision du propriétaire**, EC-26 clos |
| WS-E04 (PRESETS : sélection et validation rapprochées) | Non traité (objectif) |
| WS-E05 (outils courts) | Traité pour MODULATION et MIDI LEARN ; RANDOMIZE et VOICE / TUNING laissés par décision ; DIAGNOSTICS non concerné (plein) |
| WS-E06 (contenu de DIAGNOSTICS, sans valeur inventée) | **Traité en E-10** : 12 écarts trouvés (dont une autorisation affichée accordée alors que retirée), corrigés ; DIAG-NOINV PASS (run 69), validé par le propriétaire |
| WS-E09 (ENGINEERING lisible, pas une console interne) | Non jugé (validation subjective du propriétaire) |
| WS-I03, I04, I06 (mode tiroir de l'Inspector) | Remplacés par la décision du propriétaire (bande basse, exception PERFORMANCE) ; la spécification n'est pas encore amendée |
| Inspector en bande | Cinquième lien de modulation non affiché ; bloc technique non atteignable au clavier seul |
| Défilement vertical d'ENGINEERING au zoom de 150 % | 8 cas sur 80, pire 244 px |
| Colonnes de texte de l'Inspector (EFFECTIVE) non alignées | Constaté, non traité |
| Montures des éditeurs d'enveloppe et de courbe | Même code que EC-46, non mesurées |

## 3. Réserves qui restent ouvertes

- EC-43 : la courbe des LFO n'entre pas dans l'historique (verrou sur `plugin/`).
- EC-44 : mémoire GS-05 en vigilance.
- EC-35 : mesure de performance physique (propriétaire).
- Recette physique du propriétaire : Reason 14, VoiceOver, clavier et souris réels (menu du clic droit, touches des
  éditeurs), lecture des messages d'aide.

## 4. Méthode : écarts déclarés pendant le lot

Information incomplète donnée au propriétaire puis corrigée (E-02c) ; critère non tenu sur macOS au premier passage
(E-04, 0,6 px) ; deux erreurs de test corrigées avant envoi (E-05, E-08) ; ajouts hors décisions soumis après coup et
acceptés (touches de E-08) ; interprétations déclarées de WS-E03 et WS-E07 ; tests sur composants, pas sur le matériel.

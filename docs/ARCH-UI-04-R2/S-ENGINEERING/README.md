# R2-S — ENGINEERING : moins d'onglets, moins de jargon (étape 7, A-10)

- [CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md) : relevé, proposition, critères S-*, phases, questions.
- [S-NOUVEAUX-TEXTES.csv](S-NOUVEAUX-TEXTES.csv) : ancien texte et texte proposé (40 lignes, dont 3 pour l'Inspector).
- `maquettes/` : maquette n° 1 (SETUP) et n° 2 (TOOLS), dessinées hors du plugin (`python3 s7-1-setup.py`,
  `python3 s7-2-tools.py`), mêmes fonctions que les maquettes de BANK LAB.
- Relevé des textes visibles : `SBD_S7_RELEVE=1` sur le banc wrapper (aucun test).
- [MENAGE-DU-CODE.md](MENAGE-DU-CODE.md) : retrait de l'ancienne ENGINEERING et de l'ancien BANK LAB (2026-12-05).

Statut : relevé, cahier des charges, maquettes n° 1 et n° 2 et textes validés par le propriétaire le 2026-12-05 à 12 h 15
(disposition « Oui, on code ça (Recommandé) », textes « Oui, tout valider (Recommandé) », Inspector « Oui (Recommandé) ») ;
code fait (S-1, S-2, S-3) ; bancs existants passés interrupteur allumé (reprises déclarées :
[S-REPRISES-DES-BANCS.csv](S-REPRISES-DES-BANCS.csv)) ; **mise en service décidée par le propriétaire le 2026-12-05**
(« Oui, mettre en service (Recommandé) », réponse lue à 15 h 53 ; licence JUCE déclarée pour la construction locale :
Starter, comme avant) ; « A4 REFERENCE » et « BEND DOWN » appliqués à la table ([S-AMENDMENTS.csv](S-AMENDMENTS.csv)).
Essai dans Reason par Claude le même jour (16 h 36 à 17 h 01) : 10 contrôles réussis, 2 défauts corrigés avec 2 critères
ajoutés (S-PAINT-01, S-DIAG-01) : [essai-reason/RAPPORT.md](essai-reason/RAPPORT.md). Version corrigée b218e42 (CI
verte), construite et installée par le propriétaire (licence Starter). **Essai en main du propriétaire : « Validé »**
(réponse lue le 2026-12-05 à 17 h 57). Étape 7 close. Reste : bulles d'ENGINEERING (S-4, textes à faire valider, avec
la ligne R2-P du suivi).

Ménage du code (choix du propriétaire « Ménage du code », réponse lue le 2026-12-05 vers 18 h 00) : ancienne
ENGINEERING, ancien outil BANK LAB et anciennes lignes de l'Inspector retirés du code, interrupteurs supprimés ;
114 vues photographiées avant et après : 0 image différente ([MENAGE-DU-CODE.md](MENAGE-DU-CODE.md)).

Phase S-4 (bulles d'aide d'ENGINEERING et de l'INSPECTOR), lancée le 2026-12-05 à 18 h 55 sur choix du propriétaire :
71 textes rédigés puis validés par le propriétaire (réponse lue à 19 h 50), bulles d'aide mises en service le même
jour ; défaut D-S-3 corrigé (identifiant interne dans la liste des destinations de MODULATION › TABLE) avec S-TXT-01
renforcé. Détail : [CAHIER-DES-CHARGES.md](CAHIER-DES-CHARGES.md) §7. Version 54b4ffc essayée dans Reason par Claude
(11 contrôles réussis), puis par le propriétaire : « Validé » (réponse lue à 20 h 44). Phase S-4 close.

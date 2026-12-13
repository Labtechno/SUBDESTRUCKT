# Remise en ordre — phase 3, 13 décembre 2026 : retrouver une CI verte

## Décision et portée

Claude a conduit la phase 3 à la demande du propriétaire (« Abandonne codex reprend tout toi même . »), groupe par
groupe (« Groupe par groupe (Recommandé) »), un envoi vérifié par la CI par groupe. Décisions datées et recopiées mot
pour mot dans [DECISIONS.md](DA-CYBERNETIC-DAY/DECISIONS.md). Règles tenues : aucun seuil abaissé,
`tests/known_failures.txt` intact, aucune modification de `source/` ni de `plugin/`, aucun envoi vers `main`. Chaque
adaptation est déclarée dans [REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md) ; chaque retrait, même partiel, cite la
décision du propriétaire dans [REMISE-EN-ORDRE-RETIRED-CRITERIA.csv](REMISE-EN-ORDRE-RETIRED-CRITERIA.csv).

Le 13 décembre à 14 h 23, le propriétaire a tranché huit choix dans un questionnaire à cocher ; à 14 h 26, il a précisé :
« Relis j ai demandé de ne pas passer de temps sur l interface ». La phase 3 s'est donc limitée aux tests et aux
corrections déjà prêtes.

## Résultat

**La barrière d'ARCH-G4 est passée de 115 échecs non attendus à 38 au passage n° 420, sans aucun échec nouveau à aucun
envoi.** L'envoi de ce rapport retire 18 tests de l'ancien outil MODULATION : 20 échecs attendus au passage suivant
(n° 421). Suivi passage par passage : tableau « Suivi macOS » de [REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md).

- **Tests adaptés aux décisions du propriétaire** (anciennes organisations, potards OFF verrouillés, six pages de SOUND
  DESIGN, cinq pages d'ENGINEERING, zoom manuel des enveloppes, bandeau compacté, trente tables d'ondes, Random) :
  R2-O, R2-D, R2-M, R2-T, R2-E, UI04, R2-S, bancs dynamiques, R2-C, B205, R2-R, R2-P, R2-F, B2-06, couverture R1.
- **Deux défauts du produit corrigés dans `ui/`, sans changement d'aspect** : ordre du clavier de SETUP (S-KEY-01) et
  police du nom de préréglage au changement d'espace (MOUNT-REL).
- **Choix du propriétaire appliqués** : défilement admis pour FM NETWORK et CROSS NETWORK sous 1440 × 900 (n° 2) et pour
  TOOLS (n° 6) ; PRISM et CARRIER à 240 px (n° 4) ; petite vue réseau FM retirée, et banc du panneau FM désormais lancé
  par la CI : 40 contrôles, 0 échec sur macOS (n° 3) ; tests de l'ancien outil MODULATION d'ENGINEERING retirés (n° 1,
  puis réponse « Retire » à la question n° 9 : FC-*, FD-ACT, FD-STATES-MOD, FD-REACH-MOD, FD-CREATE-MOD, EC31-ROUTE,
  parties d'ENG-EMPTY, RI-INSP-04, UI04-OPS et ROB-ASYNC) ; S-SAME-01 reporté sur MATRIX. Les tests de MATRIX seront
  réécrits après les modifications de l'interface.
- **Banc d'essai** : arrêt de la suite wrapper (phase 2), DAY-RINGS, inventaire S-SAME-01, dénominateurs de couverture
  republiés (COV-R1).

## Ce qui restera (20 échecs) et pourquoi

| Reste | Échecs | Raison | Ce qu'il faut |
| --- | --- | --- | --- |
| Interface, en attente des demandes du propriétaire | S-COST-01, BL-COST-01, MX-COST-01, UI04-CLIP, TRK-G, BAR-R1, RG-FLOW, RI-HOLD-02, RI-HOLD-05, MICRO-COLON, ENG-TEXT, B204-APPLY, M1-APPLY, HUD-CTX, MX-SYNC-01, MX-LAY-01, MO-RING-GAP-01, RP-TXT-01, RP-GEST-01 (19) | Chaque correction modifie l'interface ; choix n° 7 et n° 8 non engagés (précision de 14 h 26) | Les prochaines demandes du propriétaire sur l'interface |
| Phase 4 | MO3-MSG-01 (1) | Message « State v6 migrated and loaded » : touche `plugin/` (choix n° 5) | Accord pour la phase 4 |

BL-FLUID-01 est intermittent : arrêts de l'interface pendant APPLY au-dessus de 50 ms certaines fois (n° 411, n° 413).
Pour information du propriétaire, quatre fonctions de l'ancien outil MODULATION ne sont pas dans MATRIX : la raison
d'une liaison inactive dans les rangées, l'ouverture de l'Inspector depuis une rangée, la saisie de la quantité par
Entrée dans le réseau, le message de liste vide.

La CI ne peut donc pas être entièrement verte à la fin de la phase 3 : les 20 échecs restants attendent des demandes
sur l'interface ou la phase 4. La phase 4 ne commence pas sans l'accord du propriétaire.

## Preuves

| Preuve | Où |
| --- | --- |
| Barrière de chaque passage | Journaux du job `build-test-package` d'ARCH-G4, n° 404 à 420 (et n° 421 pour cet envoi) ; tableau « Suivi macOS » de `REMISE-EN-ORDRE-CI.md` |
| Banc du panneau FM sur macOS | ARCH-G4 n° 419 : `RESULT FM-INTERACTIONS PASS banc du panneau FM de SOUND DESIGN : 40 controles, 0 echec` |
| Adaptations et retraits | `REMISE-EN-ORDRE-CI.md` (Échecs traités) et `REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` |
| Décisions du propriétaire | `DA-CYBERNETIC-DAY/DECISIONS.md`, sections des 13 décembre |

# TENSOR, lot T6 — recette dans Reason

*Liste rédigée par le chef de projet le 16 décembre 2026 vers 17 h, après la décision du propriétaire de 16 h 54
(« Vous, avec ma liste (Recommandé) », voir [DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md)).*

- **Version essayée** : essai privé du commit `d1f7f359` (référence du verrou, § 12), construit par Codex avec
  `tools/local-build/try_workflow_macos.sh`. Rien n'est publié ni diffusé. Rapport de Codex relayé à 17 h 14 :
  dossier `~/DEV/SUBDESTRUCKT/local-build/essai-d1f7f35-65cswH`, version 0.5.0-b263501646 (`d1f7f35`), arm64,
  pluginval rigueur 10 PASS. Vérifié par le chef de projet sur le Mac : SHA-256 du binaire VST3 signé, dans le dossier
  préparé comme dans le paquet, `a421b519244da54a11e5ab30cad5417dee7164856a026d266e489ef49b6713ca` ; journal de
  pluginval « pluginval rigueur 10 : PASS » ; installateur `packages/SUBDESTRUCKT_Installer.pkg` ; version
  précédemment installée sauvegardée dans `sauvegarde/` (binaire `a30383412007c8e6…`).
- **Qui fait quoi** : le propriétaire installe l'essai (Reason fermé, son mot de passe), manipule Reason et juge à
  l'oreille et à l'œil ; le chef de projet tient le journal ci-dessous. Toute correction éventuelle du produit passe
  par une nouvelle autorisation (verrou).
- **Couverture** : recette R7 (transport réellement transmis par Reason), entrées CV de Reason, automatisation et
  conservation dans un morceau (réserves du § 12 du verrou), écoute du propriétaire.

## Liste

| N° | Geste dans Reason | Résultat attendu |
|---|---|---|
| 1 | Morceau vide, ajouter SUBDESTRUCKT, ouvrir l'onglet TENSOR. | Le plugin s'ouvre ; dans TRANSPORT, le bouton TENSOR est sur OFF, à gauche de HELP. |
| 2 | Sur OFF : jouer au clavier, puis lancer la lecture de Reason. | Le son de SUBDESTRUCKT comme d'habitude ; TENSOR ne joue rien ; RUN, RESET et RESYNC sont grisés. |
| 3 | Remplir une mémoire (quelques notes dans SEQUENCER, ou COMPOSE), passer TENSOR sur ON, lancer la lecture. | TENSOR joue en rythme avec Reason ; l'affichage indique HOST et le pas en cours. |
| 4 | Arrêt et reprise, changement de tempo, boucle, déplacement de la tête de lecture ; puis Reason arrêté : RUN, puis RESET. | TENSOR suit chaque fois ; Reason arrêté, RUN le fait jouer seul et RESET le ramène au début. |
| 5 | En pleine lecture, passer TENSOR sur OFF puis sur ON, plusieurs fois, en jouant aussi au clavier. | Aucun clic ; sur OFF, la note de TENSOR s'éteint normalement et le clavier continue. |
| 6 | SOUND DESIGN, MATRIX : relier TENSOR A à un réglage du son (par exemple le filtre). | Sur ON, le son suit la courbe A ; sur OFF, il revient à son réglage en douceur. |
| 7 | Automatiser « TENSOR On/Off » dans le séquenceur de Reason (OFF puis ON). | Le bouton suit l'automatisation, sous le nom « TENSOR On/Off ». |
| 8 | Au dos du rack, brancher un LFO (par exemple Pulsar) sur « Modulation CV In 1 » de SUBDESTRUCKT ; dans le CV Programmer, affecter l'entrée 1 à « TENSOR Swing », puis à « TENSOR On/Off ». | Le Swing bouge avec le LFO ; TENSOR passe de OFF à ON au rythme du LFO. |
| 9 | Cliquer le RANDOM de SUBDESTRUCKT (RANDOMIZE, MUTATE ou EVOLVE). | Le son change ; mémoires et réglages de TENSOR restent identiques. |
| 10 | Enregistrer le morceau, fermer Reason, rouvrir le morceau. | Mémoires, bouton On/Off, automatisation et affectation CV sont retrouvés. |
| 11 | Écoute générale et lecture de l'onglet. | Avis libre du propriétaire. |

## Journal

À remplir après l'essai : date, point par point conforme ou non, constats et captures éventuelles.

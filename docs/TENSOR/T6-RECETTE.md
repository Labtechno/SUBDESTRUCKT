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

Le 17 décembre 2026 à 21 h 06 environ, le propriétaire a confié à Codex les points 1 à 10. Les jugements à l’oreille restent au propriétaire. Ce partage remplace celui prévu au début de la fiche. Voir [la décision du 17 décembre](../DA-CYBERNETIC-DAY/DECISIONS.md) et le [rapport avec les gestes et captures](T6-RAPPORT.md).

**Point 11 · Essais personnels du propriétaire, le 17 décembre vers 21 h 06**

> « j'ai fais des tests c'est ok pour moi. Apres j'ai pas fais les test que tu souhaitais je pense. Peux tu demander a codex de les faire ? et je repondrais au questionaire codex si jamais il y a des control niveau son que tu voulais faire »

Cet avis général favorable ne précise pas les résultats des contrôles individuels.

**Recette dans Reason 14 du 17 décembre 2026, de 21 h 14 à 21 h 35, heure de Paris**

Le SHA-256 installé correspond à l’essai privé de `d1f7f359`. Un seul morceau d’essai, hors du dépôt. Les dix points sont conformes. Les neuf réponses du propriétaire reçues le 17 décembre vers 21 h 41 sont reproduites mot pour mot dans le [questionnaire du rapport](T6-RAPPORT.md#écoute-du-propriétaire).

| Point | Verdict | Constat et capture |
|---|---|---|
| 1 · Ouverture | Conforme | TENSOR s’ouvre sur OFF à gauche de HELP. [Capture](T6-CAPTURES/01-defaut.png) |
| 2 · Clavier et OFF | Conforme | Clavier normal, puis silence en lecture sans notes. RUN, RESET et RESYNC sont désactivés. [Capture](T6-CAPTURES/02-clavier.png) |
| 3 · Lecture synchronisée | Conforme | A1 sur ON avec quatre notes. HOST et STEP progressent. Le propriétaire confirme le rythme. [Capture](T6-CAPTURES/03-motif.png) |
| 4 · Transport et RUN | Conforme | Reprise, passage de 120 à 90 BPM, boucle et saut. RUN local et RESET audibles, retour au pas 01. [Capture](T6-CAPTURES/04-arret.png) |
| 5 · Bascules avec clavier | Conforme | Trois allers-retours pendant les notes de clavier. Le propriétaire confirme l’absence de clic et le maintien du clavier. [Capture](T6-CAPTURES/05-prise.png) |
| 6 · Courbe A | Conforme | TENSOR A vers WT Coarse à +25 %. Le propriétaire confirme la variation et le retour en douceur sur OFF. [Capture](T6-CAPTURES/06-courbe.png) |
| 7 · Automatisation | Conforme | La piste TENSOR On/Off commande le bouton sur OFF puis ON à la relecture. [Capture](T6-CAPTURES/07-piste.png) |
| 8 · CV de Reason | Conforme | Pulsar fait varier Swing, puis alterner OFF et ON par la même entrée CV 1. [Capture](T6-CAPTURES/08-cable.png) |
| 9 · RANDOMIZE | Conforme | Le propriétaire entend le changement de son. Les 16 empreintes et 47 valeurs TENSOR sont conservées. [Capture](T6-CAPTURES/09-randomize.png) |
| 10 · Fermeture et réouverture | Conforme | Mémoires, bouton sur ON, automatisation et CV 1 retrouvés après avoir quitté puis relancé Reason. [Capture](T6-CAPTURES/10-memoire-avant.png) |

Le morceau, les deux extraits WAV et les diagnostics sont privés. Reason a été quitté. Aucun changement du produit. Le verrou du § 12 reste en vigueur.

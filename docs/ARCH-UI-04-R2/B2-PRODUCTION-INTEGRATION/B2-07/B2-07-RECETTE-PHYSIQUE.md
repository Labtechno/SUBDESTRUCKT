# B2-07 — Recette physique (à faire par le propriétaire)

Critères : RECETTE-PHYS et PERF-M3 ([B2-ACCEPTANCE-CRITERIA.md](../B2-ACCEPTANCE-CRITERIA.md), addendum B2-07). Ces
vérifications demandent une vraie machine, un vrai hôte et des yeux : la CI ne peut pas les faire. Chaque ligne se note
OK, KO ou « pas fait », avec un mot de commentaire si besoin. Une capture d'écran vaut mieux qu'une longue phrase.

## 1. Mesure automatique (environ une heure, sans intervention)

| # | Étape | Résultat attendu |
|---|---|---|
| 1.1 | Lancer `tools/m3/run_m3_gc01.sh` sur le Mac (mode d'emploi : [tools/m3/README.md](../../../../tools/m3/README.md)) | Une archive `subdestruckt-m3-….tar.gz` |
| 1.2 | Remettre l'archive dans la conversation | Je publie les résultats (GS-01 à GS-07, GS-01-ABS, parties absolues) |

Le kit indique si la machine est un M3 de base (mesure certifiante, DB2-01) ou un autre Mac (mesure complémentaire).

## 2. Dans Reason 14 (plugin VST3 de la branche, build Release)

| # | Vérification | Comment | Attendu |
|---|---|---|---|
| 2.1 | Charge CPU, éditeur fermé | Un patch qui joue (note tenue ou séquence), éditeur fermé ; relever le DSP meter de Reason sur 30 s | Valeur de référence |
| 2.2 | Charge CPU, éditeur ouvert | Même patch, éditeur ouvert sur PERFORMANCE | Proche de 2.1 (l'interface ne doit pas peser sur l'audio) |
| 2.3 | Charge CPU, éditeur refermé | Refermer l'éditeur | Retour à la valeur de 2.1 |
| 2.4 | Fluidité perçue | Tourner des NEXUS, glisser un PLASMA, changer d'espace et d'onglet, à 75, 100 et 150 % | Aucune saccade gênante |
| 2.5 | Retina | Zoom 75, 100 et 150 % sur l'écran Retina : textes nets, rien de coupé | OK |
| 2.6 | PANIC (INT-11) | Jouer, appuyer sur PANIC | Silence immédiat, état PANIC affiché, reprise normale après |
| 2.7 | Sauvegarde et restauration (INT-13) | Régler quelques paramètres, sauvegarder le morceau, fermer Reason, rouvrir | Mêmes réglages, même son |
| 2.8 | Télémétrie (B2-06) | Arrêter le transport en laissant une note sonner, puis tout couper | Transport STOPPED et Output SIGNAL, puis SILENCE ; NO DATA si Reason cesse de faire traiter l'audio |

## 3. VoiceOver (EC-11, AX-01)

| # | Vérification | Attendu |
|---|---|---|
| 3.1 | Activer VoiceOver (Cmd + F5), parcourir PERFORMANCE au clavier (Tab) | Chaque commande annonce son nom et sa valeur avec l'unité (par exemple « 5 ms »), pas un nombre brut |
| 3.2 | Sur un NEXUS, flèches haut et bas | La valeur annoncée change |
| 3.3 | Maj + F10 sur un NEXUS | Le menu contextuel s'ouvre et se lit |

## 4. Retour

Renvoyer ce tableau rempli (ou simplement les KO, avec une capture). Les KO deviennent des écarts du registre ; rien
n'est déclaré validé sans votre retour.

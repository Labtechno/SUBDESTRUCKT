# DA-05 — essai d’usage sur le Mac Studio

But : répondre à « puis-je faire de la musique confortablement avec ce rendu dans Reason ? ». Cet essai pratique complète GC-01 ; il ne transforme pas ses échecs en PASS et ne certifie pas le minimum matériel M3. Les résultats disponibles ne démontrent pas une inutilisabilité sur le Mac Studio M4 Max 36 Go.

## Ce que les mesures disent réellement

L’archive physique du 6 décembre porte sur `83edaa9`, avant le correctif d’occlusion `9263817`. Elle mesure un rafraîchissement graphique p95 de 32,535 ms dans le scénario de stress (budget de qualification 11,1 ms), et 245,453 Mio de surcoût mémoire d’éditeur contre 95,312 Mio pour l’ancienne interface. Les 245 Mio ne sont pas un dépassement de capacité des 36 Go du Mac Studio ; le seuil refusé est comparatif (×1,25). Le glisser NEXUS passe son objectif absolu, à 0,867 ms. Aucun repeint inutile au repos n’est relevé.

Le temps graphique n’est pas une latence audio. L’essai audio est non concluant : ni des coupures ni leur absence dans Reason ne sont établies. La dernière correction intégrée n’a pas encore été remesurée sur le Mac physique.

## Version à essayer

Employer le VST3 Release privé, jamais le binaire instrumenté d’une étude. Noter le commit de construction et les réglages audio de Reason. Le commit `18a580166c5168360a562af922ae0f00b7f0dd3e` contient le produit actuel (correctif graphique `9263817`) et a passé la CI complète macOS [47674104795](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47674104795). Les commits suivants jusqu’à `9a444fb` ne modifient pas le produit.

Si cette version n’est pas déjà installée, construction privée avec le choix JUCE Starter consigné dans REPRISE-CODEX ; le script complet de livraison reste inchangé :

```sh
cd ~/DEV/SUBDESTRUCKT &&
git pull --ff-only &&
unset SBD_ONLY &&
bash tools/local-build/build_local_macos.sh --juce-licence=starter --commit=18a580166c5168360a562af922ae0f00b7f0dd3e
```

La compilation et ses tests sont distincts des 5–10 minutes d’essai ci-dessous. Le script produit une livraison locale et son installateur ; il n’installe rien automatiquement. Fermer Reason puis installer le paquet privé selon les instructions de la livraison. Ne pas lancer un nouveau banc GC-01 complet pour ce simple essai d’usage.

## Essai pratique, 5–10 minutes une fois installé

Utiliser une copie d’un projet habituel et les réglages audio habituels. Garder le même passage musical pendant les comparaisons.

| Action | À relever |
|---|---|
| Laisser jouer 30 secondes avec l’éditeur fermé, puis 30 secondes ouvert à 100 %, puis refermé | Coupures ou craquements audibles ; changement durable du DSP meter de Reason ; retour à la situation initiale après fermeture |
| Tourner les commandes, parcourir les presets et changer d’espace pendant la lecture | Retard sensible de réponse, gestes saccadés, perturbation audible |
| Redimensionner la fenêtre et passer aux zooms 75, 125 et 150 % | Saccade ponctuelle acceptable ou gêne réelle ; défaut visuel éventuel |
| Reprendre le nombre d’instances utilisé dans le projet habituel | Le projet reste-t-il confortable, avec les fenêtres ouvertes puis fermées ? |
| Fermer/rouvrir l’éditeur, sauvegarder puis rouvrir le projet de test | Réglages et son retrouvés ; interface utilisable |

Retour utile : **version/commit, fréquence et buffer audio, nombre d’instances, audio OK/KO, commandes fluides oui/non, redimensionnement acceptable oui/non**, avec le geste et le zoom d’un éventuel problème. Il n’est pas nécessaire de fournir une nouvelle archive de mesures pour ce premier constat d’usage.

Aucun résultat n’est prérempli : cet essai demande le Mac et Reason du propriétaire. La [recette complète](../ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-07/B2-07-RECETTE-PHYSIQUE.md) demeure la référence pour la clôture technique.

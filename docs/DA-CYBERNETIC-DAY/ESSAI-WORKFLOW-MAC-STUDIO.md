# Installer les nouveaux parcours sur le Mac Studio

## Mise à jour du 13 décembre 2026 : choisir le commit à essayer

Décision du propriétaire, cochée dans le questionnaire de la phase 6 (voir [DECISIONS.md](DECISIONS.md)) : « Commit en argument (Recommandé) ». Le script ne contient plus de commit écrit en dur : plus besoin de verser un commit « pin trial » avant un essai.

Sans option, le script compile le commit de votre copie de travail, c'est-à-dire le dernier récupéré par `git pull` :

```sh
cd "$HOME/DEV/SUBDESTRUCKT" &&
git switch feature/arch-g4-full-development &&
git pull --ff-only origin feature/arch-g4-full-development &&
bash tools/local-build/try_workflow_macos.sh --juce-licence=starter
```

Pour essayer un commit précis, ajoutez son empreinte (7 à 40 caractères). Exemple avec la révision de l'essai précédent :

```sh
bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=fd260ed
```

Avant de compiler, le Terminal affiche le commit essayé (empreinte, titre, date). Le dossier d'essai porte ses 7 premiers caractères : `local-build/essai-<commit>-XXXXXX/`. Les modifications locales non versées ne sont jamais compilées (export exact du commit). Le reste ne change pas : licence JUCE déclarée obligatoire, Mac Apple Silicon, pluginval rigueur 10, sauvegarde de l'installation avant l'ouverture de l'installateur, aucun binaire publié.

Vérifié sur Linux le 13 décembre : syntaxe, refus des arguments invalides, refus d'une autre plateforme que le Mac, puis, avec des outils macOS simulés, commit par défaut et commit choisi, refus d'un commit absent ou trop ancien, export complet des sources. La compilation réelle sur le Mac reste à observer.

La suite décrit l'essai du 7 décembre (commit `b5ac365`).

## Essai du 7 décembre 2026

Le 7 décembre, le propriétaire précise : « non je parlais d'installer la version sur mon mac avec les modif ». La qualification supplémentaire est mise de côté pour préparer cet essai privé.

La version à essayer est **b5ac36594b7b63eff8e1b50f20c809857560f6a2** : bibliothèque CYBERNETIC DAY depuis PRESETS, avec recherche, tags, collections, favoris usine/utilisateur, récents et import sans chargement automatique. Elle conserve les potards OFF fixes et verrouillés, la disponibilité contextuelle de CROSS et des axes wavetable X/Y/Z, les arcs de modulation espacés et magenta néon, les améliorations du Random et les 30 tables d’ondes. La compilation Linux et 345 contrôles ciblés sont réussis ; la qualification globale reste ouverte. Voir [le rapport de la bibliothèque](BIBLIOTHEQUE-PRESETS.md). La compilation macOS et pluginval seront exécutés sur le Mac avant l’ouverture de l’installateur.

Quitter complètement Reason (⌘Q) et les autres hôtes audio : l’ancien échec d’installation venait du plugin encore chargé. Exécuter dans le Terminal du Mac :

```sh
cd "$HOME/DEV/SUBDESTRUCKT" &&
git switch feature/arch-g4-full-development &&
git pull --ff-only origin feature/arch-g4-full-development &&
bash tools/local-build/try_workflow_macos.sh --juce-licence=starter
```

Le choix Starter reprend celui déjà consigné pour la compilation locale précédente. Le script ne souscrit aucune licence. Les modifications locales éventuelles ne sont pas effacées ; les sources du plugin sont exportées du commit exact. Le propriétaire précise « non laisse le modu publique , c'est moi qui gere ca » : la visibilité du dépôt est laissée sous son contrôle. Seules les sources sont transférées ; le binaire d’essai est construit sur son Mac.

Le script compile uniquement le VST3 Release arm64, le signe ad hoc, vérifie pluginval 1.0.4 rigueur 10 avec son empreinte épinglée, puis construit et ouvre le paquet local. En cas d'échec de compilation, de signature ou de pluginval, l'installateur n'est pas ouvert. Les suites cœur/wrapper et GC-01 ne sont pas exécutées par ce chemin d'essai et ne sont jamais déclarées réussies. Le script de livraison qualifiée `build_local_macos.sh` reste inchangé.

Suivre ensuite l'installateur (mot de passe administrateur macOS), puis rouvrir Reason. Ouvrir PRESETS : un clic sélectionne, double-clic ou Entrée charge, les étoiles règlent les favoris et Échap ferme le panneau. Tester la recherche et l'import de fichiers `.sdpreset` ; l'import seul ne remplace pas le son en cours. Les potards OFF restent fixes et verrouillés. Le numéro de build, le commit `b5ac365` et le dossier de journaux sont affichés dans le Terminal.

Une sauvegarde persistante du plugin système précédent et de son manifeste est conservée dans `local-build/essai-b5ac365-XXXXXX/sauvegarde/`, indépendamment de la sauvegarde temporaire de l'installateur. Une copie utilisateur existante provoque un arrêt avant ouverture du paquet pour éviter deux versions concurrentes. Presets et projets ne sont pas modifiés par l'installation.

Pour revenir à la livraison précédente connue, fermer Reason et rouvrir son installateur conservé sur le Mac :

```sh
open "$HOME/DEV/SUBDESTRUCKT/local-build/delivery-18a580166c51-263401846/SUBDESTRUCKT_v0.5.0-b263401846_macOS_arm64/SUBDESTRUCKT_Installer.pkg"
```

Vérifications du nouveau script : syntaxe Bash, refus de plateforme Linux, simulation des outils macOS vérifiant qu'un échec pluginval interdit l'ouverture de l'installateur et qu'une réussite ouvre le paquet uniquement en fin de parcours. La compilation et l'installation réelles sur le Mac du propriétaire restent à observer ; aucun binaire n'est publié sur GitHub.

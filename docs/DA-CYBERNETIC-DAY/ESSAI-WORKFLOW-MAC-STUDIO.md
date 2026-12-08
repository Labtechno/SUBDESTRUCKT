# Installer les nouveaux parcours sur le Mac Studio

Le 7 décembre, le propriétaire précise : « non je parlais d'installer la version sur mon mac avec les modif ». La qualification supplémentaire est mise de côté pour préparer cet essai privé.

La version à essayer est **3d3537c0f09ffe400b5bdd046c4882515c7dc86c** : apparence OFF contextuelle pour CROSS et les axes wavetable X/Y/Z, arcs de modulation espacés et magenta néon, en conservant les dernières améliorations du Random et les 30 tables d’ondes. La compilation Linux et les vérifications ciblées sont réussies ; la qualification globale reste ouverte. Voir [le rapport CROSS OFF](CROSS-OFF.md) et [celui des axes WT](AXES-WAVETABLE-OFF.md). La compilation macOS et pluginval seront exécutés sur le Mac avant l’ouverture de l’installateur.

Quitter complètement Reason (⌘Q) et les autres hôtes audio : l’ancien échec d’installation venait du plugin encore chargé. Exécuter dans le Terminal du Mac :

```sh
cd "$HOME/DEV/SUBDESTRUCKT" &&
git switch feature/arch-g4-full-development &&
git pull --ff-only origin feature/arch-g4-full-development &&
bash tools/local-build/try_workflow_macos.sh --juce-licence=starter
```

Le choix Starter reprend celui déjà consigné pour la compilation locale précédente. Le script ne souscrit aucune licence. Les modifications locales éventuelles ne sont pas effacées ; les sources du plugin sont exportées du commit exact. Le propriétaire précise « non laisse le modu publique , c'est moi qui gere ca » : la visibilité du dépôt est laissée sous son contrôle. Seules les sources sont transférées ; le binaire d’essai est construit sur son Mac.

Le script compile uniquement le VST3 Release arm64, le signe ad hoc, vérifie pluginval 1.0.4 rigueur 10 avec son empreinte épinglée, puis construit et ouvre le paquet local. En cas d'échec de compilation, de signature ou de pluginval, l'installateur n'est pas ouvert. Les suites cœur/wrapper et GC-01 ne sont pas exécutées par ce chemin d'essai et ne sont jamais déclarées réussies. Le script de livraison qualifiée `build_local_macos.sh` reste inchangé.

Suivre ensuite l'installateur (mot de passe administrateur macOS), puis rouvrir Reason. Vérifier le réseau interactif dans SOUND DESIGN → FM et les options de délais et de liaisons dans ENGINEERING → TOOLS. Le numéro de build, le commit `3d3537c` et le dossier de journaux sont affichés dans le Terminal.

Une sauvegarde persistante du plugin système précédent et de son manifeste est conservée dans `local-build/essai-3d3537c-XXXXXX/sauvegarde/`, indépendamment de la sauvegarde temporaire de l'installateur. Une copie utilisateur existante provoque un arrêt avant ouverture du paquet pour éviter deux versions concurrentes. Presets et projets ne sont pas modifiés.

Pour revenir à la livraison précédente connue, fermer Reason et rouvrir son installateur conservé sur le Mac :

```sh
open "$HOME/DEV/SUBDESTRUCKT/local-build/delivery-18a580166c51-263401846/SUBDESTRUCKT_v0.5.0-b263401846_macOS_arm64/SUBDESTRUCKT_Installer.pkg"
```

Vérifications du nouveau script : syntaxe Bash, refus de plateforme Linux, simulation des outils macOS vérifiant qu'un échec pluginval interdit l'ouverture de l'installateur et qu'une réussite ouvre le paquet uniquement en fin de parcours. La compilation et l'installation réelles sur le Mac du propriétaire restent à observer ; aucun binaire n'est publié sur GitHub.

# Installer les nouveaux parcours sur le Mac Studio

Le 7 décembre, le propriétaire précise : « non je parlais d'installer la version sur mon mac avec les modif ». La qualification supplémentaire est mise de côté pour préparer cet essai privé.

La version à essayer est **c7d06a0** : WAVETABLE/FM séparés, nouveaux parcours SOUND DESIGN et ENGINEERING, matières CYBERNETIC DAY, zoom manuel des enveloppes et cadrage du réseau MATRIX. Son plugin VST3 et son nouveau banc de parcours ont compilé et réussi sur macOS dans [ARCH-G4 384](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47877181724). **La barrière exhaustive de ce run a échoué ; ce n'est pas une livraison qualifiée.**

Fermer Reason. Dans le Terminal du Mac :

```sh
cd "$HOME/DEV/SUBDESTRUCKT" &&
git switch feature/arch-g4-full-development &&
git pull --ff-only &&
bash tools/local-build/try_workflow_macos.sh --juce-licence=starter
```

Le choix Starter reprend celui déjà consigné pour la compilation locale précédente. Le script ne souscrit aucune licence. Les modifications locales éventuelles ne sont pas effacées ; les sources du plugin sont exportées du commit exact.

Le script compile uniquement le VST3 Release arm64, le signe ad hoc, vérifie pluginval 1.0.4 rigueur 10 avec son empreinte épinglée, puis construit et ouvre le paquet local. En cas d'échec de compilation, de signature ou de pluginval, l'installateur n'est pas ouvert. Les suites cœur/wrapper et GC-01 ne sont pas exécutées par ce chemin d'essai et ne sont jamais déclarées réussies. Le script de livraison qualifiée `build_local_macos.sh` reste inchangé.

Suivre ensuite l'installateur (mot de passe administrateur macOS), puis rouvrir Reason. Vérifier la présence de **WAVETABLE** et **FM** dans SOUND DESIGN. Le numéro de build et le dossier de journaux sont affichés dans le Terminal.

Une sauvegarde persistante du plugin système précédent et de son manifeste est conservée dans `local-build/essai-c7d06a0-XXXXXX/sauvegarde/`, indépendamment de la sauvegarde temporaire de l'installateur. Une copie utilisateur existante provoque un arrêt avant ouverture du paquet pour éviter deux versions concurrentes. Presets et projets ne sont pas modifiés.

Pour revenir à la livraison précédente connue, fermer Reason et rouvrir son installateur conservé sur le Mac :

```sh
open "$HOME/DEV/SUBDESTRUCKT/local-build/delivery-18a580166c51-263401846/SUBDESTRUCKT_v0.5.0-b263401846_macOS_arm64/SUBDESTRUCKT_Installer.pkg"
```

Vérifications du nouveau script : syntaxe Bash, refus de plateforme Linux, simulation des outils macOS vérifiant qu'un échec pluginval interdit l'ouverture de l'installateur et qu'une réussite ouvre le paquet uniquement en fin de parcours. La compilation et l'installation réelles sur le Mac du propriétaire restent à observer ; aucun binaire n'est publié sur GitHub.

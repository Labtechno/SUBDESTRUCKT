# Essai dans Reason des bulles d'aide en service (Claude, 2026-12-05)

Version essayée : 0.5.0 build 263392026, commit 54b4ffc (bulles en service, 71 textes d'ENGINEERING et de l'INSPECTOR,
ménage du code), construite sur le Mac par le propriétaire (licence JUCE déclarée : Starter ; barrière PASS, pluginval
rigueur 10 PASS) et installée par lui (bulles en français cochées dans l'installateur). Reason 14, Mac Studio M4 Max,
morceau neuf « Sans titre », instances SUBDESTRUCKT 1 et 2. Essai de 20 h 36 à 20 h 40.

## Contrôles

| # | Contrôle | Résultat | Preuve |
|---|---|---|---|
| 1 | Version montrée dans TOOLS › DIAGNOSTICS : 0.5.0-b263392026 · commit 54b4ffc | Réussi | 12 |
| 2 | Bulle en français sur un bouton de PERFORMANCE (X) : nom, phrase, ligne des gestes | Réussi | 01 |
| 3 | Bulle d'un onglet d'ENGINEERING (CROSS NETWORK) | Réussi | 02 |
| 4 | FM NETWORK : bulles de SHOW FREE et de LOOPS | Réussi | 03, 04 |
| 5 | MODULATION › TABLE (défaut D-S-3) : liste des destinations sans identifiant (« WT X »), sa bulle, aide clavier sans jargon | Réussi | 05, 06, 07 |
| 6 | Liaison ajoutée (+ LINK) puis retirée par UNDO : bulles de REMOVE et de CURVE sur la rangée | Réussi | 08, 09 |
| 7 | SETUP : bulles de RESTORE DRONE WITH THE PROJECT et de CAPTURE NOW | Réussi | 10, 11 |
| 8 | TOOLS : HELP LANGUAGE visible (Français), sa bulle ; bulle de Topology | Réussi | 12, 13, 14 |
| 9 | HELP LANGUAGE sur English : bulle de RANDOMIZE en anglais ; remis sur Français ensuite | Réussi | 15 |
| 10 | INSPECTOR : bulles de LOCK et de + MOD | Réussi | 16, 17 |
| 11 | Ménage du code : BANK LAB, SOUND DESIGN et PERFORMANCE comme avant | Réussi | 18, 19 |

Toutes les bulles vues sont entières et lisibles ; certaines s'ouvrent à gauche du pointeur.

## Observation

O-1 : l'instance 1 s'est marquée modifiée (« Init (0.1.0-b5) * ») juste après l'ouverture de sa fenêtre, sans
réglage changé (UNDO restait vide). Sa fenêtre avait été ouverte par un double-clic simulé en arrière-plan. Pas
reproduit sur l'instance 2, ouverte par un double-clic normal : aucune étoile après 30 s, même en survolant les
boutons (20, 21). Cause probable : le second clic simulé a touché la fenêtre qui venait de s'ouvrir. À surveiller
pendant l'essai en main du propriétaire.

## Suite

Essai en main du propriétaire, sur le morceau d'essai « Sans titre » (non enregistré) : **« Validé »** (réponse lue le
2026-12-05 à 20 h 44).

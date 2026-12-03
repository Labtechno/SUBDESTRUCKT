# INC-22 — Reason quitte sans proposer d'enregistrer (diagnostic)

Ouvert le 2026-12-02 à 22 h 35 sur la case cochée par le propriétaire (« INC-22 puis SOUND DESIGN (Recommandé) »).
Réserve portée depuis la clôture de R2-H. Statut : **diagnostic fait sur le code ; cause à confirmer dans Reason ;
aucune correction écrite.** `source/` et `plugin/` inchangés.

## Constat du propriétaire (recette du 2026-12-01)

À deux reprises, Reason a quitté **sans proposer d'enregistrer** après des réglages faits dans l'éditeur de
SUBDESTRUCKT (type de filtre, FREEZE) ; le réglage était perdu. Fichier de test : `~/Desktop/tests/R2H-MOTEUR-01.reason`.

## Ce que montre le code (2026-12-02, 22 h 35 à 22 h 50)

1. Les deux réglages perdus sont des paramètres **non automatisables** : `flt.wt.type` et `flt.wt.freeze` portent
   `automatable = false` dans le registre (`source/core/ParamTable.inc`). Le registre en compte **176 sur 703** (133 choix,
   34 interrupteurs, 9 entiers) : 96 dans les filtres et destructions (types, FREEZE…), 45 dans la wavetable et le FM
   (opérateurs compris), 24 dans les enveloppes et LFO (formes, modes, synchro), 11 dans la voix, l'ampli, le CROSS et la sortie.
2. L'éditeur écrit tous les paramètres de la même façon, par un geste JUCE standard (`juce::ParameterAttachment` :
   `beginGesture`, valeur, `endGesture`). Côté VST3, c'est `beginEdit` / `performEdit` / `endEdit`. Un paramètre non
   automatisable est déclaré à l'hôte **sans le drapeau d'automation**.
3. Le plugin **n'envoie jamais** à l'hôte le signal « le projet a changé » prévu par VST3 (`setDirty`, que JUCE envoie
   par `updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true))`) : aucun appel dans `plugin/` ni `ui/`.
   Les réglages qui ne sont pas des paramètres (noms des macros, courbes Custom des LFO, banque, réseau FM / CROSS,
   matrice de modulation) ne sont donc **signalés d'aucune façon**.

**Hypothèse (à confirmer, rien n'est établi sans essai)** : Reason marque le morceau « modifié » quand un paramètre
automatisable change, mais pas pour un paramètre non automatisable ni pour un état sans paramètre. D'autres hôtes ont
ce comportement (forums JUCE : Reaper, Cantabile). Si c'est le cas, la perte touche les 176 paramètres non
automatisables et tous les états sans paramètre, pas seulement le filtre et FREEZE.

## Essai de confirmation dans Reason (environ 5 minutes, à faire avec le propriétaire)

Critères écrits avant l'essai :

| # | Geste, puis « Quitter » | Attendu si l'hypothèse est juste |
|---|---|---|
| L-01 | Morceau neuf enregistré, SUBDESTRUCKT chargé ; tourner WT X (automatisable) | Reason **propose** d'enregistrer |
| L-02 | Même morceau rouvert ; changer le type de filtre WT (non automatisable) | Reason **ne propose pas** |
| L-03 | Même morceau rouvert ; renommer une macro (état sans paramètre) | Reason **ne propose pas** |

Si L-01 ne propose pas non plus, l'hypothèse est fausse : la cause est ailleurs (comportement général de Reason avec
les VST3) et l'essai continue avec un autre plugin VST3 installé, pour comparer.

## Correction envisagée (non écrite ; à décider par le propriétaire après l'essai)

Envoyer `setDirty` à l'hôte après **chaque transaction de l'utilisateur** (fin de geste, choix d'une option, nom de macro,
courbe, banque, réseau, matrice, Undo / Redo, chargement d'un preset), et **jamais** pendant la restauration d'un projet
par l'hôte (sinon le morceau serait marqué modifié à chaque ouverture).

| Option | Où | Couvre | Verrou |
|---|---|---|---|
| A (recommandée) | Un appel dans la fonction commune des transactions Undo du processeur (`record`) | Toutes les transactions de l'utilisateur, d'où qu'elles viennent | Touche `plugin/` : **décision du propriétaire** |
| B | Dans l'éditeur seulement (`ui/`) | Les réglages faits à la souris dans l'éditeur | `plugin/` inchangé |

Critères de la correction (enregistrés ici avant tout code) : **L-04** un test du wrapper vérifie qu'un changement fait
dans l'éditeur sur un paramètre non automatisable, un nom de macro et une courbe Custom produit le signal « projet
modifié » ; **L-05** la restauration d'un état par l'hôte (`setStateInformation`) ne le produit pas ; **L-06** dans
Reason, après la correction, L-02 et L-03 proposent d'enregistrer, et un morceau rouvert sans geste n'est pas marqué
modifié.

## Essai de confirmation (2026-12-03, 7 h 50 à 8 h 05, fait par Claude dans Reason 14 sur le Mac du propriétaire, à sa demande : « fais le toi-même », écran confié par case cochée)

Copie du morceau de test enregistrée sous `~/Desktop/tests/INC22.reason` (l'original `R2H-MOTEUR-01.reason` n'a pas
été modifié ; ses changements n'ont pas été enregistrés).

| # | Geste, puis « Quitter Reason » | Résultat |
|---|---|---|
| Témoin | INC22 rouvert, aucun geste | **Ne propose pas** d'enregistrer (le morceau n'est pas marqué modifié à l'ouverture) |
| **L-02** | INC22 rouvert, interface ouverte, **type du filtre WT : OFF → F1 MULTI** | **Ne propose pas** : Reason quitte, le réglage est perdu. **Défaut reproduit.** |
| L-01 | Bouton WT X tourné | Non fait : une fenêtre système du Mac a bloqué l'écran au relancement de Reason ; le propriétaire a choisi d'arrêter l'essai là |
| L-03 | Nom de macro | Non fait (même raison) |

Observation annexe : le morceau `R2H-MOTEUR-01.reason`, enregistré avec une version précédente du plugin, est marqué
modifié **dès son ouverture**, sans aucun geste (Reason propose d'enregistrer en quittant). À examiner avec la correction
(critère L-05 : la restauration par l'hôte ne doit pas marquer le morceau modifié).

**Conclusion** : la perte du réglage est reproduite sur un paramètre non automatisable, comme le décrivait l'hypothèse.
La correction (option A ou B ci-dessus) peut être décidée.

## Correction (2026-12-03, vers 8 h 30)

Décision du propriétaire (case cochée) : **« Partout, touche plugin/ (Recommandé) »** : le verrou de `plugin/` est levé
pour cette correction seule. Réalisation (`plugin/PluginProcessor.{h,cpp}`, 15 lignes) : `markHostDirty()` envoie à l'hôte
le signal « état modifié » (`updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true))`, `setDirty` en VST3)
à chaque transaction de l'utilisateur enregistrée dans l'historique (gestes sur tous les paramètres, presets, réseau,
matrice, banque, nom de macro) et à chaque changement d'état hors hôte (courbes, qualité, Drone, autorisation, Undo /
Redo) ; jamais pendant `setStateInformation` (drapeau `restoringFromHost_`).

- **L-04 PASS** : geste sur `flt.wt.type` (non automatisable) 1 signal, nom de macro 2, courbe Custom LFO1 1.
- **L-05 PASS** : restauration par l'hôte, 0 signal.
- Suite du wrapper : 282 critères, AUT-02 seul échec connu, BARRIÈRE PASS ; clang 0 erreur. `source/` inchangé.
- Limite déclarée : une capture D2 / S2 qui arrive du moteur (thread audio puis message) n'envoie pas encore le signal ;
  à traiter si le propriétaire le souhaite.
- **Nouvelle référence du verrou de `plugin/`** : `9efb24e5` (commit de cette correction ; remplace `04b5123`).
- Reste **L-06** dans Reason : refaire L-02 (type de filtre puis quitter : Reason doit proposer d'enregistrer) et le
  témoin (rouvrir sans geste puis quitter : pas de proposition).

# Remise en ordre — phase 2, 13 décembre 2026 : arrêt de la suite wrapper sur MO-ALT-02

## Décision et portée

Codex a commencé la phase 2 après l'accord du propriétaire du 13 décembre (vers 10 h 15), transmis par Claude. Le filtre de
cybersécurité d'OpenAI l'a bloqué deux fois (modèles Astra puis Sol), et sa conversation s'est retrouvée en erreur.
Question posée par Claude : « Le filtre de cybersécurité d'OpenAI a bloqué Codex deux fois, sur Astra puis sur Sol,
pendant la phase 2 (diagnostic du plantage MO-ALT-02). Sa conversation est maintenant en erreur. Comment voulez-vous
continuer ? » Réponse du propriétaire : « Je la fais moi-même (Recommandé) ». Claude a donc conduit la phase 2. Rien
n'a été envoyé sur GitHub pendant le diagnostic. Aucun fichier de `source/` ni de `plugin/` n'est concerné.

## Résultat

**L'arrêt vient du banc d'essai, pas du plugin.** Le test MO-ALT-02 lit une liste vide et s'arrête sur une erreur de
segmentation, code 139. Le plugin se comporte comme le propriétaire l'a demandé le 2026-12-08 : « Tous les potards off
doivent être dans cette position avec impossibilité de tourner le potard ».

Avec la table Saw par défaut, l'axe X du wavetable est OFF, donc le potard WT X est verrouillé
(`AXES-WAVETABLE-OFF.md`, `POTARDS-OFF-VERROUILLES.md`). Le test, écrit avant cette décision, vise toujours WT X sous
Saw. Le geste Alt + glisser n'a donc aucun effet. Le test appelle pourtant un Undo après chaque geste : chaque Undo
retire l'une des trois liaisons qu'il avait préparées. Au bouton suivant, la liste des profondeurs est vide et
`d0[ring]` lit hors de la liste.

La version d'essai construite sur le Mac Studio (`3d3537c`, 8 décembre) n'est pas concernée. L'arrêt se produit dans
le programme de test, pas dans le plugin. De plus, `3d3537c` ne contient pas le verrouillage (`135871b`).

## Preuves

| Preuve | Résultat |
| --- | --- |
| Journaux R2-B2 versés dans le dépôt (`docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/runs/macos/`) | Passage 190 (`10faed9`) : MO-ALT-02 PASS. Passage 191 (`135871b`, « fix(ui): lock inactive rotary controls at OFF position ») : « ligne de synthese absente (suite interrompue, crash ou timeout ; code 139) ». C'est le seul changement du produit entre les deux passages. |
| Reproduction Linux sur `2f59156` (RelWithDebInfo, GCC 13.3, JUCE 9.0.6 `654bdbc7`, xvfb) | SIGSEGV dans `testR2OAltNearest()`, `tests/wrapper/R2OTests.cpp:2923`, avec `d0` de longueur 0. Le bouton du produit ne prend aucun anneau (« anneau 0 vise, -1 pris »). |
| Même test, table Basic (axe X disponible) | MO-ALT-02 PASS : 12 cas, 0 erreur. |
| Même test, table Saw, contrôle de la taille des listes ajouté | MO-ALT-02 FAIL sans arrêt (9 mauvais anneaux, 9 profondeurs fausses). La suite peut continuer. |

## Correction du banc (adaptation déclarée, versée avec ce rapport)

Fichier : `tests/wrapper/R2OTests.cpp`, fonction `testR2OAltNearest()`.

1. Le test choisit une table dont l'axe X est disponible (`factory:basic`), comme le banc DAY-RINGS depuis le
   9 décembre. Raison : la décision du 2026-12-08 citée ci-dessus. Le critère est inchangé.
2. Avant toute lecture, le test vérifie que les listes de profondeurs ont bien 3 éléments. Il n'annule que ce que le
   geste a réellement changé. Une erreur future donnera un échec net au lieu d'arrêter toute la suite. Aucun seuil
   ni critère n'est assoupli.

Avec ces deux changements : MO-ALT-02 PASS sous Linux. La CI macOS fera foi.

## Autres constats, à classer en phase 3

- MO-RING-02, MO-ALT-01, MO-POL-01 et GEST-FINE-01 échouent depuis le même commit `135871b` (PASS au passage 190,
  FAIL au passage 191). Ces tests ne s'arrêtent pas. En exécution isolée sous Linux, la table Basic seule ne les fait
  pas repasser : leur cause reste à établir.
- Sous Linux avec xvfb, la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`, `X_ChangeWindowAttributes`)
  pendant les reproductions PB-01 à PB-J, bien avant MO-ALT-02. C'est une limite du banc Linux, sans rapport avec ce plantage.

## Méthode et limites

Pour exécuter les cinq tests concernés seuls, Claude a ajouté localement un point d'entrée de diagnostic dans
`tests/wrapper/WrapperTests.cpp`. Ce point d'entrée n'est pas versé. La CI macOS reste la référence.
`tests/known_failures.txt` est intact. Aucun seuil n'a été modifié. Aucun envoi n'a été fait sur la branche pendant
le diagnostic.

## Suite décidée

Le propriétaire a autorisé la phase 3 (retrouver une CI verte) puis a demandé à Claude de reprendre toute la remise
en ordre (citations datées dans `DECISIONS.md`). La phase 3 commence par ce rapport et la correction du banc ; la CI
macOS doit confirmer que la suite wrapper ne s'arrête plus sur MO-ALT-02.

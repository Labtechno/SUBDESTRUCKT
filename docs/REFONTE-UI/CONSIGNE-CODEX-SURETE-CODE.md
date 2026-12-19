# Étape 2 — sûreté de sortie : code autorisé (S1 puis S2)

Rédigée par Claude, chef de projet, le 19 décembre 2026 vers 23 h 41. Décisions du propriétaire recopiées mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Feu vert

« Oui, S1 puis S2 enchaînés (Recommandé) » pour le plan `docs/REFONTE-UI/SURETE-PLAN.md` au commit `c269e514`.
Réponses au § 7 : « −0,10 dB (Recommandé) » ; « Protéger et signaler (Recommandé) ».

**Verrou levé pour les seuls fichiers de la liste fermée du § 4 du plan** et ses documents d'accompagnement. Toute autre
modification de `source/`, `plugin/`, `ui/` ou des tests, tout critère changé hors du plan ou toute extension :
**vrai arrêt**, rapport, question au propriétaire. La référence du verrou reste le § 14 (`1676f801`) jusqu'à
l'adoption séparée de la nouvelle référence, après l'essai du propriétaire dans Reason.

## Déroulement

1. Commence par `git pull --rebase` (ton commit local du plan passe au-dessus des notes de Claude).
2. Déclare les adaptations **avant** mesure (`docs/REMISE-EN-ORDRE-CI.md`, registre des retraits avec la décision datée).
3. **S1** (création et sortie), puis **S2** (mesure et affichage), dans l'ordre du § 6 : bancs ciblés, commit local,
   passage Mac officiel conforme, rapport `SURETE-S<n>-RAPPORT.md` avec une phrase simple en tête. Enchaîne S2 sans
   attendre.
4. Après S2 : commande d'essai du propriétaire (`try_workflow_macos.sh --juce-licence=starter --commit=<sha S2>`).

## Règles de la nuit

- Seuil −0,10 dBFS et borne −0,01 dBFS, aucune autre valeur. Ancien son au-dessus du seuil : protégé, chaque crête
  modifiée relevée (son, scène, canal, nombre, premier écart, crêtes avant et après).
- Si un contrôle historique impose une identité incompatible avec le garde-fou : arrêt et rapport (§ 2 du plan), sans
  remplacer aucun témoin.
- Aucun FAIL nouveau ; `tests/expected_results.txt`, `tests/known_failures.txt`, le lanceur et la barrière inchangés ;
  aucun marqueur de saut de CI ; aucune publication, aucun installateur, aucun changement du verrou.

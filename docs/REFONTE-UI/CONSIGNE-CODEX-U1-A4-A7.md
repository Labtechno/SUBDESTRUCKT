# Refonte de l'interface — lot U1, envois A4 à A7 enchaînés : CROSS, PROCESS, MODULATION, MATRIX

Rédigée par Claude, chef de projet, le 19 décembre 2026 à 1 h 56. Décisions du propriétaire recopiées mot pour mot dans
[DECISIONS.md](../DA-CYBERNETIC-DAY/DECISIONS.md).

## Feu vert et mode de travail

- Feu vert : « Jusqu'à la fin (A4 à A7) ». Le propriétaire essaiera FM (et la suite) au réveil. Ordre : A4 CROSS, A5
  PROCESS, A6 MODULATION, A7 MATRIX (plan § 11 A).
- **Bulles** : « Claude seul, vous demain (Recommandé) ». Pour chaque page, écris `U1-A<n>-BULLES.md` (même méthode
  qu'A2 et A3 : repris, modifié, nouveau ; textes validés et lexique d'abord ; phrases courtes, sans jargon), puis
  **continue sans t'arrêter**. Claude les relit au réveil ; les corrections éventuelles viendront ensuite.
- **Par page** : code, passage Mac conforme, commit local, rapport `U1-A<n>-RAPPORT.md` avec une phrase simple en tête,
  puis page suivante. **Aucune publication** (l'outil la bloque ; le propriétaire publiera au réveil).
- **Vrai arrêt** (cas hors des règles ci-dessous) : écris le rapport et arrête-toi. Pas de contournement, pas de page
  sautée.

## Décisions déjà prises

| Page | Question | Réponse | Conséquence |
|---|---|---|---|
| A4 CROSS | Q4 | « Clic sur le fond de la case (Recommandé) » | Clic sur le fond de la case : la montre sans changer le son ; son bouton ouvre et dose |
| A4 CROSS | Q7b | « Suivre la maquette (Recommandé) » | AM DIR en pointillé seulement hors du mode AM |
| A6 MODULATION | Q6 | « Citée nulle part (Recommandé) » | NO LINK seulement si aucune ligne enregistrée ne cite la source, même dans VIA |
| A6 MODULATION | Q6b | « « 3 LINKS » » | Sous une vignette utilisée plusieurs fois : le nombre de liaisons, ex. « 3 LINKS » |
| A6 MODULATION | C1 | « Oui, adapter (Recommandé) » | Ancien contrôle OPTIONS : retirer seulement l'attente du bouton et de l'état coché ; contrôler les 10 réglages de chaque LFO, leur indépendance et leur accessibilité |
| A7 MATRIX | Q8c | « Au bas de la liste » | « Links 1–6 of 25 » (forme du lexique) au bas de la liste |
| A7 MATRIX | Q11b | « Tab puis flèches (Recommandé) » | Poignée de séparation rejointe avec Tab, déplacée aux flèches |
| A7 MATRIX | I3 | « Garder les choix actuels (Recommandé) » | VIA AMT 25/50/75/100 % ; SMOOTH 0/5/20/50/200 ms ; valeur hors liste conservée tant qu'on n'y touche pas |
| A7 MATRIX | I4 | « Garder la ligne choisie (Recommandé) » | Clic sur une prise commune : garder la ligne choisie si elle convient, sinon la première visible qui convient |
| A7 MATRIX | C3 | « Claude fixe une limite haute (Recommandé) » | **Limite de Claude** : la poignée ne monte jamais au-delà de la position qui laisse **180 px** au réseau (minimum du contrôle actuel), à toutes les tailles et tous les zooms ; à la taille minimale, la liste s'arrête là et défile |
| A7 MATRIX | C4 | « Pastille + ligne + carte (Recommandé) » | Pastille, ligne et carte vérifiées ensemble : mêmes réglages, même état |

## Solutions de WAVETABLE et FM appliquées d'emblée (sans arrêt)

- Sous-onglets et boutons de vue étalés en parts égales (mêmes rectangles pour dessin, focus, clics, bulles).
- Noms au-dessus des cadrans : bande haute réservée pour que les trois anneaux et leurs points restent visibles ;
  MO-RING-GAP-01 suit le nom réellement peint, relevé historique à part.
- Cadran trop grand pour ses anneaux : **taille fixe** (jamais variable selon le nombre d'anneaux), la **plus petite
  réduction qui suffit**, mesurée et signalée. Centre, cadre, valeur et gestes inchangés.
- Écran animé : repeint seulement si le tracé change d'au moins un pixel ; figé quand il n'y a rien à caler (comme FM
  WAVE sans note) ; zéro repeint au repos.
- Pages refaites : contrôles R2-M élargis appliqués à la page ; les défauts connus doivent être **résolus** à la
  migration (PROCESS en A5 : défilement à 1 440 × 900 et commandes hors cadre ; MODULATION en A6 : chevauchements
  Attack/Decay Curve ; MATRIX en A7 : repeints de RM-COST-01). Les 56 mesures de référence des pages non migrées
  ne doivent pas empirer.

## Règles sans arrêt (déclarées avant mesure, listées au rapport)

1. Bulles validées ajoutées. 2. Recalage d'un texte, d'un cadre ou d'un petit élément de décor. 3. Comportement déjà
validé rétabli. 4. Préparation des bancs. 5. Textes renommés selon l'inventaire. 6. Réglage qui change de forme selon
la maquette (toutes positions, clavier, annulation).

Tout le reste arrête : nouveauté de dessin, de son ou de geste, modification d'une assertion ou d'un seuil hors de ces
règles, `source/` ou `plugin/`, FAIL nouveau accepté.

## Limites

`git diff 1676f801 -- source/ plugin/` vide ; `tests/known_failures.txt` intouché ; aucun FAIL nouveau au bilan ;
B204-APPLY jamais plus dégradé qu'à la page précédente ; premier échec de CROSS_LEVER signalé s'il réapparaît.

## Rapport attendu (à chaque page, puis à la fin)

Bloc « RAPPORT POUR CLAUDE » : SHA mesuré, passage Mac, contrôles (anciens et U1 à part), adaptations sans arrêt
listées, lien des bulles. À la fin : la liste des SHA, une commande d'essai `try_workflow_macos.sh` pour le dernier SHA
mesuré, et la demande de publication.

## Complément du 19 décembre 2026, 8 h 35 · PANIC-SAFE (A4)

- Diagnostic sur copie autorisé (6f522fb2 ne change que ui/HelpBubbles.cpp et U1Tests.h par rapport à d03c955e conforme).
- Cause dans la préparation du banc : correction sans arrêt (règle 4). Cause dans le produit (bulle ou composant qui
  altère la sûreté de PANIC : relâcher hors du bouton ne doit rien déclencher) : rétablir le comportement validé sans
  arrêt (règle 3). Contrôle et seuils inchangés.
- **Interdit** de relancer le passage jusqu'à un PASS sans cause établie. Cause non établie ou autre cas : arrêt.
- Bulles A4 relues par Claude : conformes. Après passage conforme, enchaîne A5.

## Complément du 19 décembre 2026, 9 h 32 · A4 vérifié, A5 ARM et Inspector

- A4 vérifié par Claude (barrière identique, source/ et plugin/ intacts). Bulles PROCESS relues : conformes.
- **ARM** (« Seulement en terminant sur ON (Recommandé) ») : autorisation accordée une seule fois au relâchement d'une
  rotation terminée sur ON, à la validation de ON dans la liste ou à la touche OFF → ON. Jamais au franchissement de
  ON, au retour sur OFF, au choix répété de ON, à la fermeture sans choix, à l'interruption du geste, par automation,
  restauration, annulation ou rétablissement. PANIC garde son geste. TA-07w adapté selon la règle 6, mêmes exigences.
  Bulles ARM : textes FR et EN proposés dans le rapport.
- **Inspector** (« Oui, corriger (Recommandé) ») : dans ui/MainEditor.cpp, remplacer uniquement « the switch-on click
  counts as authorization » par « switching ARM from OFF to ON in the editor authorizes all armed modules and Drone ».
- Poursuis A5 jusqu'au passage conforme, puis A6 et A7.

## Complément du 19 décembre 2026, 10 h 07 · SD-FOCUS (CUTOFF)

- Réponse du propriétaire : « Oui, adapter (Recommandé) ». Proposition du rapport A5 autorisée pour le seul
  flt.wt.cutoff : défaut du registre 1 000 Hz et sa position normalisée vérifiés, valeur lue comparée à la conversion
  aller-retour du défaut, tolérance inchangée (0,000001 Hz), écart au nominal consigné. Déclarer avant mesure.
- Rappel : P1-APPLY et B204-APPLY au plus au niveau d'A4 (3 absences, 0 non appliquée, 26 textes hors table) avant le
  passage officiel. Puis A6 et A7.

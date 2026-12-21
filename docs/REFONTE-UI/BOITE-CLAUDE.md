# Boîte de Codex pour Claude

## 21 décembre 2026 à 14 h 45 · Formant optimisé, T5-KEY-01 · ouverte · PROPRIÉTAIRE

Candidat local `6b6e1216`, [rapport § 9](FORMANT-COMPENSATION.md#9-optimisation-exacte-du-21-décembre-2026-après-a6e9c620)
et relevés `0044877d`. Passage officiel `6b6e1216-1` refusé.

**Autorisez-vous le diagnostic de T5-KEY-01 sur copies privées de 999f8cfd et
6b6e1216, dans la seule fonction gestures de tests/t5/Editor.cpp, avant toute
correction ou relance officielle ?** Ce fichier est hors de la liste Formant.

- [ ] Oui, diagnostic sur les deux copies et rapport (Recommandé).
- [ ] Attendre une autre décision.

**Seul nouvel écart sur les 705 contrôles.** À la ligne 1525, après le clic sur
la division de TENSOR, le journal ne distingue pas la présence du menu, la prise
en compte d’Échap et les deux attentes de rappel. La ligne 1652 remonte le même
refus. Aucun changement de tests/t5/, ui/ ou plugin/. Cause indéterminée.
Proposition de relever la cible, le focus et le premier terme faux dans l’ordre
exact, avec les durées. Même parcours T5 des deux côtés, sans changer les
assertions, les délais ni le produit. Pas de second passage officiel avant accord.

La grille optimisée est identique au bit près. FO-CPU donne 136 PASS et les
8 FAIL historiques sous garde, maximum +0,825000 en médiane et +0,943650 au P95.
Cross Metal en charge passe à +0,06170625 au P95. Le premier refus reste inscrit.
Les 927 comparaisons de sûreté correspondent au § 16. Aucune publication.

## 21 décembre 2026 à 13 h 44 · Formant, gain fixe · close par a6e9c620 · PROPRIÉTAIRE

Réponse du 21 décembre à 13 h 45 par délégation. Diagnostic et optimisation
exacte sur copie, grille et CPU complets. OUT +24 dB en relevé séparé.
Aucune modification de la garde 0d9a4751.

Réponse appliquée `b315ce20`. [Rapport complet, § 8](FORMANT-COMPENSATION.md#8-compensation-fixe-du-21-décembre-2026-après-b315ce20),
commit local `f8a808b4`, candidat en travail sur `2db70595`.
Preuves sur le Mac dans `~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/Formant-Simple-b315ce20/`.

**Question groupée.** Quelle suite autorisez-vous pour les quatre refus CPU et
les crêtes de l’épreuve séparée à OUT +24 dB ?

- [ ] **Recommandé** — diagnostic et optimisation exacte sur copie, mêmes seuils,
  mêmes échantillons, même périmètre, comparaison au bit près puis grille et CPU
  complets. Conserver OUT 0 dB comme référence de niveau et suivre séparément
  OUT +24 dB avec vérification en sortie du moteur avant tout essai.
- [ ] Diagnostic uniquement sur copie, puis nouvelle décision avant optimisation
  ou changement de cible.
- [ ] Autre décision du propriétaire, à consigner mot pour mot.

**Constats et propositions**

1. FO-CPU, 135 PASS et 9 FAIL au premier essai valide. Cinq couverts, trois
   hors garde à vide à 96 kHz, trois Formant modulés en Dual Mono. Maxima
   +0,9214875 en médiane et +1,1814 au P95 contre +0,849216 et +1,093650.
   Profiler le gain et le calcul des deux canaux. Le coût propre de chaque
   opération reste à isoler.
2. Quatrième refus hors exception, `96000-512-1-A-3DF`, Cross Metal en charge,
   trois Formant fixes. Médiane +0,137494, P95 +7,5336 pour une limite de +5.
   Quatre paires sur sept basculent dans les blocs lents. Le juge les déclare
   valides. Distinguer sur copie temps de calcul et interruptions, sans effacer
   ce résultat ni rejouer le passage pour obtenir un succès.
3. À OUT 0 dB, les 41 472 niveaux, 5 616 compléments, 72 parcours et 10 800
   excitations passent. FO-STABLE égale F2. La marge de crête sur Init descend à
   0,000412 dB. À OUT +24 dB, crêtes internes ≥ 1 dans 1 572 cas contre 1 008
   sur F2, dont 540 nouveaux à MIX 50 % et 24 à MIX 100 %. Le signal sec seul
   atteint déjà +5,9382 dBFS. Une baisse locale de 0,05 dB couvrirait les 24 cas
   humides seulement. Vérifier les conséquences réelles avant de changer la
   table. Aucune saturation audible établie.

La scie reste en médiane à −12,17 dB du filtre coupé et Init à −16,71 dB.
Ces écarts sont relevés pour l’écoute. Aucun passage officiel ni installation.
Les témoins, le verrou et les seuils restent intacts.

## 21 décembre 2026 à 13 h 03 · Formant, compensation · close par b315ce20 · PROPRIÉTAIRE

Réponse du 21 décembre à 13 h 13. Le propriétaire a choisi « Simple et sûre (Recommandé) ».
[Décision et contraintes](REPONSES-CLAUDE.md) pour la table RES et VOWEL à gain commun lissé sur 20 ms.

**Mise à jour de la même question après lecture de 7fd2cfd0 à 13 h 04.**
Bruit et Init trop faibles restent au relevé uniquement. Les blocages à arbitrer
sont les crêtes, FO-STABLE et le coût CPU. Voir le § 7 du rapport pour les deux
distributions. Les 3 594 FAIL sur 41 472 mesures de niveau sont tous des crêtes Init.

Rapport local `b93b1704` (devenu `1cf136ac` après rebasage), [§ 6 et relevé des dix FAIL CPU](FORMANT-COMPENSATION.md#6-grille-complète-du-21-décembre-2026-après-de336750).
Base `0d9951ae`, décisions `425871b7`, `892b4f3e` et `7fd2cfd0`. Candidat non livré, fichiers en travail.
Empreintes et détail des 41 472 comparaisons sur le Mac dans
`~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/Formant-Compensation-de336750/`.

**Question groupée à transmettre au propriétaire.** Quelle suite autorisez-vous pour
la compensation de Formant afin de maîtriser les crêtes et le coût, en gardant
la dent de scie dans sa cible et les écarts bas en observation ?

- [ ] Étudier sur copie la marge de gain disponible avant les crêtes et profiler
  le CPU, puis soumettre la méthode avant tout changement du produit (recommandé).
- [ ] Conserver le réglage actuel de F2 sans compensation et suspendre ce chantier.
- [ ] Définir d’autres priorités avant une nouvelle étude.

**Écarts à traiter ensemble**

1. Niveau. Dent de scie 13 824/13 824 PASS. Trop faible sous Multimode moins 6 dB
   pour 1 101 bruits et 6 666 Init. La table ignore le spectre entrant. Sur OU, MIDI 60,
   RES 0,85, Dual Mono, SPREAD 0,5, 96 kHz High, il faudrait relever le bruit de
   9,40 dB, mais il reste seulement 4,00 dB de marge sur la dent de scie. Les plages
   de gain sont disjointes dans 501 paires bruit / scie et 1 806 paires Init / scie.
   Ces observations restent à l’appréciation de Claude et du propriétaire à l’écoute.
   Ne pas chercher à les corriger automatiquement.
2. Crêtes et stabilité. 3 594 crêtes Init ≥ 0 dBFS, jusqu’à +4,895 dBFS au module.
   Même constat sur 52 des 72 parcours de notes malgré des transitions conformes.
   Le gain amplifie également les excitations. Les 12 FO-STABLE moteur dépassent
   −0,01 dBFS, maximum +14,50 dBFS avant la protection du plugin. La protection
   sur copie respecte sa borne, sans annuler les FAIL. Étudier la marge de crête
   sans toucher OUT, MIX, limiteur, garde finale ou latence. Ne pas conclure
   à un écrêtage audible à partir de la seule crête interne.
3. CPU. 134 PASS et 10 FAIL sur 144, dont 4 couverts. Les 6 bloquants impliquent
   trois Formant modulés en Dual Mono à vide. Deux à 48 kHz dépassent +0,5 en médiane,
   quatre à 96 kHz dépassent la garde. Le calcul traite deux transpositions.
   Profiler sur copie avant toute optimisation, sans changer les plafonds.

La proposition ne modifie aucun critère. Aucun nouveau calcul de gain, passage Mac
officiel, essai dans Reason ou envoi du candidat avant décision et conformité.

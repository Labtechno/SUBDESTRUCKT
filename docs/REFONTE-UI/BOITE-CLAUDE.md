# Boîte de Codex pour Claude

## 21 décembre 2026 à 13 h 03 · Formant, compensation · ouverte · PROPRIÉTAIRE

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

# Boîte de Codex pour Claude

## 21 décembre 2026 à 13 h 03 · Formant, compensation · ouverte · PROPRIÉTAIRE

Rapport local `b93b1704`, [§ 6 et relevé des dix FAIL CPU](FORMANT-COMPENSATION.md#6-grille-complète-du-21-décembre-2026-après-de336750).
Base `0d9951ae`, décisions `425871b7` et `892b4f3e`. Candidat non livré, fichiers en travail.
Empreintes et détail des 41 472 comparaisons sur le Mac dans
`~/DEV/SUBDESTRUCKT-PREUVES-PRIVEES/Formant-Compensation-de336750/`.

**Question groupée à transmettre au propriétaire.** Quelle suite autorisez-vous pour
la compensation de Formant, sachant que le même gain ne peut satisfaire les trois
entrées et que les crêtes et le coût doivent aussi être corrigés ?

- [ ] Étudier sur copie une compensation tenant compte du signal et des crêtes,
  avec profilage CPU, puis soumettre la méthode avant tout changement du produit (recommandé).
- [ ] Conserver le réglage actuel de F2 sans compensation et suspendre ce chantier.
- [ ] Définir d’autres priorités avant une nouvelle étude.

**Écarts à traiter ensemble**

1. Niveau. Dent de scie 13 824/13 824 PASS. Trop faible sous Multimode moins 6 dB
   pour 1 101 bruits et 6 666 Init. La table ignore le spectre entrant. Sur OU, MIDI 60,
   RES 0,85, Dual Mono, SPREAD 0,5, 96 kHz High, il faudrait relever le bruit de
   9,40 dB, mais il reste seulement 4,00 dB de marge sur la dent de scie. Les plages
   de gain sont disjointes dans 501 paires bruit / scie et 1 806 paires Init / scie.
   Étudier un facteur commun aux deux canaux qui tienne compte de l’entrée réelle,
   en vérifiant le timbre, les silences, la pente et les attaques.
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

# ARCH-UI-04-R2-C — PERFORMANCE — rapport de clôture

Date : 2026-11-29. Branche : `feature/arch-g4-full-development`. Code du lot arrêté à `3be7dbc` (macOS : run 46).
Statut : **LOT CLOS par le propriétaire le 2026-11-29** (réponses par cases à cocher, §4). Les validations sont
datées et listées aux §3 et §4. Le détail des critères et des mesures est dans `README.md` (même dossier).

## 1. Ce que le lot a livré

| Étape | Contenu | Preuve |
|---|---|---|
| C-01 | Gestes du Core toujours refermés (PB-02a, défaut majeur EC-18, partie Core) | CORE-11 PASS ; PB-02a non reproduit |
| C-02 | Prototype géométrique des dispositions ; seuils décidés par le propriétaire | PT-01 |
| C-03 | Écran PERFORMANCE en miroir (WT, Core, FM), quatre dispositions selon la taille, changement différé pendant un geste | LAY-GEOM, WS-P01 à P06, P08, P09, CORE-04, 05, 07 |
| C-04 | Barre sur deux rangées : marque, crête en afficheur, état d'autonomie, cellules R1 | BAR-01, BAR-R1, BAR-AUTO, WS-P13, P15 ; EC-25 clos |
| C-04b | Inspector ancré à droite en PERFORMANCE (tiroir retiré) | INS-DOCK |
| C-05 | Core : rendu rogné au plan, réticule à 8 px du bord, Base et Effective, automation, clavier | CORE-03, 06, 09, 12, 13 ; EC-13 clos |
| C-06 | Ordre de tabulation de la barre et de l'écran | AX-02 |
| C-07 | Coût de rendu (montures HUD gardées en image, rendues quand l'espace est masqué) ; repères critiques à 12 px | MOUNT-ID, MOUNT-REL, INT-08, INT-08-R |

## 2. État des vérifications (macOS 15, run 46, `3be7dbc`)

- Barrière : **PASS**, 154 critères ; seul échec : AUT-02 (connu, documenté, hors du lot ; `known_failures` non modifié).
- DSP FINAL LOCK : `git diff d2d08ac -- source/` vide ; `plugin/` inchangé.
- Component Lab : comparaison aux références R1 macOS, succès (run 42). Design System R1 gelé : peintres inchangés par
  défaut ; les ajouts du lot (VALUE FIELD, lignes compactes et afficheur de barre du HUD, segments ajustés, corps
  critique optionnel) restent « proposés » hors des points validés au §3.
- GC-01 (VM, comparatif, **non certifiant**) : aucun dépassement reproductible au run 46 ; GS-06 PASS ; GS-02 0,87 ;
  GS-05 1,09 (seuil 1,25).
- Captures de référence : `reference/macos/` (10 captures, `SHA256SUMS`).

## 3. Validations du propriétaire déjà données (2026-11-29, sur captures macOS)

Écran entier C-03 (dont boutons ronds BALANCE et OUT GAIN en petite fenêtre, liste d'états raccourcie avec « +3 » et
liste complète au clic, choix du moniteur en liste déroulante en petite fenêtre) ; barre sur deux rangées C-04 (dont
AUTHORIZE à la place de l'indicateur AUTONOMY à 960 px quand l'autonomie est suspendue) ; Inspector laissé à droite,
mini-Inspector reporté à R2-E ; rendu du Core rogné et réticule à 8 px du bord (C-05).

## 4. Décisions du propriétaire à la clôture (2026-11-29, sur captures macOS run 46)

Réponses : libellés critiques à 12 px — « Oui, je valide » ; WS-P16 — « Oui, ça me plaît » ; clôture — « Oui, on clôt ».

| Point | Nature |
|---|---|
| Libellés critiques à 12 px (WT X/Y/Z petits boutons, Z · CROSS LVL, M1 à M4, ligne numérique du Core en petite fenêtre) | Rendu proposé, à valider sur capture macOS (EC-41) |
| WS-P16 : façade cohérente et musicale dans toutes les dispositions | Validation subjective, propriétaire seul |
| Clôture du lot R2-C | Décision |

Points mineurs non montrés un par un (signalés, sans blocage) : segments proportionnels du sélecteur de moniteur (ne se
produit pas sur macOS) ; compteur ELP placé devant le message d'état et dans l'infobulle de la crête ; rendu atténué de
NO DATA.

## 5. Réserves portées après la clôture

| Réf. | Réserve | Lot |
|---|---|---|
| EC-35 | Aucune mesure de performance sur machine physique (M3 de base non mesuré) ; à faire avant toute distribution | Avant distribution |
| DB2-14 | ENG-8 : rendu × 1,45 à × 1,71 selon le zoom, non concluant au run 46, reproductible au run 45 ; ENG-1@75 en vigilance | R2-E |
| EC-36, EC-40 | Vigilance performance (glisser NEXUS ; barre R1) : non confirmés, à remesurer sur machine physique | Avant distribution |
| EC-41 | Marge de 1,1 px sur la ligne numérique du Core au plus petit COMPACT (macOS) | Vigilance (LAY-GEOM) |
| EC-18 | PB-02d : geste de l'éditeur d'enveloppe non refermé à la destruction (défaut majeur) | R2-D |
| EC-37 | Occurrences « NEXUS S » du Core portées par des VALUE FIELD (information de nomenclature) | Information |
| — | Mini-Inspector en petite fenêtre | R2-E |
| — | Recette physique dans Reason 14 et VoiceOver sur le Mac Studio | Propriétaire |
| — | Moteur 3D du Core (rendu actuel : statique provisoire) | ARCH-UI-05 |

## 6. Erreurs de méthode du lot, consignées

- INT-08 avait été levé « par équivalence » à la clôture de R2-B2 ; la mesure directe a montré 23 mesures sur 51 sous
  le plancher. Une équivalence de laboratoire ne vaut pas mesure en production.
- L'annonce faite au propriétaire d'un Inspector passant au-dessus du moniteur en fenêtre moyenne était fausse ; les
  mesures ont montré que l'Inspector ancré est meilleur. Corrigé explicitement auprès du propriétaire (C-04b).
- EC-38 (lignes d'état superposées en COMPACT) a été trouvé en lisant les captures, pas par les tests ; LAY-GEOM a été
  étendu depuis.

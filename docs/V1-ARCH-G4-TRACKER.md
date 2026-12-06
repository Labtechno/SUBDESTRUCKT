# SUBDESTRUCKT — ARCH-G4 / ARCH-G4.1 / ARCH-G4.2 / ARCH-G4.3 / G4.3-R1 / ARCH-UI-04 / ARCH-UI-04-R1 — Suivi d'avancement (fichier central de reprise)

> **Actualisation du 6 décembre 2026 — CYBERNETIC DAY :** dépôt privé, DA-04 clôturé et DA-05 ouvert. Dernier produit `f2ebe47` : contrôles visuels ciblés réussis, CI complète refusée sur ROB-ASYNC et seuils GC-01 encore dépassés. Livraison privée `18a5801` construite sur le Mac Studio, barrière et pluginval PASS avec les exceptions documentées ; essai Reason non confirmé. Lire l’[audit GitHub actuel](DA-CYBERNETIC-DAY/AUDIT-GITHUB-2026-12-06.md) et la [reprise DA-05](DA-CYBERNETIC-DAY/REPRISE-CODEX.md) avant les états historiques ci-dessous.

Branche : `feature/arch-g4-full-development`, créée depuis `feature/arch-g3-vertical-slice` @ `8d23342` + docs `main` @ `58a8022`.
Mission : `docs/V1-ARCH-G4-FULL-MISSION.md` + instruction « développement séquentiel accéléré » du 2026-11-26.
Statuts : TODO · IN PROGRESS · IMPLEMENTED (code présent, critères non encore exécutés en CI) · PASS (critère exécuté et
réussi) · FAIL · BLOCKED (décision produit manquante). Un PASS local (MSVC Windows, vérification de développement) n'est
jamais rapporté comme résultat : la CI macOS arm64 fait foi (colonne « CI »).

## 1. Reprise rapide
- Constitution stratégique (vision, rôles, autonomie, arbitrages, validation, proportionnalité, invariants, hiérarchie
  des sources, règles de reprise) : [`PROJECT-GOVERNANCE.md`](PROJECT-GOVERNANCE.md). Elle prime sur ce suivi pour la
  gouvernance ; ce suivi reste la synthèse opérationnelle.
- Dernier lot : voir §5 (journal). État courant et prochaine action concrète : §6 (seule synthèse opérationnelle à jour ;
  les §2 à §5 sont historiques).
- Build local (dev) : `cmake -S . -B build-local -G Ninja -DSUBDESTRUCKT_BUILD_PLUGIN=OFF` (MSVC 14.38) puis
  `build-local/subdestruckt_core_tests.exe` depuis la racine. JUCE 9.0.6 épinglé cloné hors dépôt pour la compilation
  locale du wrapper.
- Registre : `python tools/gen_params.py` régénère `source/core/ParamTable.inc` et `docs/generated/PARAMETERS.md`.
  Append-only ; `tests/core/expected_param_ids.txt` et `tests/host/expected_vst3_param_ids.txt` à compléter en fin.
  **Instruction historique (ARCH-G4), suspendue par le DSP FINAL LOCK 0.4.1** : ne pas exécuter le générateur, qui
  réécrit `source/core/ParamTable.inc` (périmètre verrouillé) ; la liste des 703 StableID et les deux fichiers
  `expected_*_ids.txt` sont figés (`docs/V1-DSP-FINAL-LOCK.md` §1, §5 et §7). Toute extension du registre exige une
  autorisation distincte.

## 2. Décisions techniques (réversibles, consignées)
| ID | Décision | Justification |
|---|---|---|
| DT-01 | Registre généré (X-macro) ; 684 paramètres ; 22 v1 inchangés en tête ; discrets structurels non automatisables | StableID explicites, append-only vérifié (REG-ID) ; listes de choix extensibles sans casser l'automation hôte |
| DT-02 | Oracle figé `tests/regression/b5` (copie de 8d23342, namespace `sbd_b5`) compilé dans les tests | Non-régression bit à bit indépendante de la plateforme |
| DT-03 | Banque `factory:saw` en double, construite par l'algorithme b5 ; autres banques en float | Le réseau récursif est chaotique : un écart d'arrondi 1e-8 devient audible (mesuré −16 dB NMSE) ; l'identité exige des tables identiques |
| DT-04 | Graphe causal : 6 nœuds (WT, OP1–4, BUS), 11 ports ; BUS a des entrées implicites Immediate OPk→BUS | Les 55 routes du référentiel ; classification B sticky inchangée ; slots 0–7 = b5 |
| DT-05 | Sync : drapeaux de cycle de l'échantillon moteur précédent | Causal, indépendant de l'ordre d'évaluation, sans cycle |
| DT-06 | Panoramique à puissance constante normalisé au centre (gain 1 par canal au centre) | Non-régression b5 (mono dupliqué) |
| DT-07 | Quality : Normal = politique K b5 ; Eco = Normal pour K (K≥2 permanent à 44,1 kHz) et réduit l'oversampling des algorithmes ; High = 2×K | Pas de changement sonore/latence du défaut b5 ; distinct de Clean/Raw |
| DT-08 | Matrice : control-rate ≈1 kHz (période = round(Fs_moteur/1000)) avec interpolation linéaire ; audio-rate par échantillon ; macros évaluées d'abord, chaîne macro→macro avec 1 échantillon de retard | Candidat du référentiel, déterministe |
| DT-09 | Z : Phase Warp = distorsion de phase à coude (période conservée) ; Harmonic Fold = repli triangulaire du signal lu (gain 1+7z, neutre à 0) ; Spectral Mutation = marches aléatoires par cycle (adaptation DSWS RD-04) | Candidats R&D, neutres à Z=0 (chemin court-circuité), à valider à l'écoute |
| DT-10 | Character WT : profils Phase Quantize / Bit Reduce / Sample Hold ; Character OP = quantification de phase × Master | Candidats ; « profils » non spécifiés au référentiel |
| DT-11 | Morph « Spectral » retiré des choix tant qu'il n'est pas implémenté | Ne jamais présenter une commande inactive |
| DT-12 | Chaîne locale : toute la mémoire préallouée pire cas ; changement d'algorithme = fondu/réinitialisation sans allocation | RT sans allocation |

## 3. Critères préenregistrés (avant mesure ; jamais abaissés)
| ID | Critère et seuil |
|---|---|
| G-01…G-24 | Critères ARCH-G3 conservés (docs/V1-ARCH-G3-PLAN.md §7), étendus aux 55 routes |
| G-15b | (enregistré après l'échec de G-15 étendu, avant mesure) protocole G-15 (200 configurations, 2 s, topologies, notes, automation) restreint aux 22 paramètres v1, autres au défaut : 0 NaN, garde jamais déclenchée, borne PM respectée |
| G-15c | (idem) tous les paramètres aléatoires, gains de sortie des filtres/destruction ≤ 0 dB, makeup Y1 = 0 dB, out.gain ≤ 0 dB : 0 NaN, garde jamais déclenchée |
| REG-ID | Liste des StableID figée identique (ordre, type, version) ; 22 v1 identiques à l'oracle ; métadonnées C26 cohérentes |
| REG-01 | Moteur G4, état b5 migré : NMSE ≤ −100 dB et écart ≤ 1e-5 vs oracle b5 (5 scénarios × 4 Fs), L==R, latence identique ; identité bit à bit rapportée |
| ST-01 | 300 états v2 aléatoires valides (matrice, courbes, noms, seeds, instance) : aller-retour exact 100 % |
| ST-02 | Textes v1 produits par le codec b5 figé : migration acceptée, paramètres v1 exacts, autres au défaut, rendu bit à bit = oracle |
| ST-03 | ≥ 20 états v2 invalides refusés sans effet |
| MIDI-01 | Bend : rapport de fréquence 2^(±n/12) à 1e-9 près, Up/Down indépendants, défaut ±2 |
| MIDI-02 | Priorités Last/Low/High et Mono/Legato conformes sur séquences scriptées |
| MIDI-03 | Sustain CC64 : note tenue jusqu'au relâchement de la pédale |
| MIDI-04 | Même échantillon : expression appliquée avant note-on |
| ENV-01 | DAHDSR : delay/hold exacts à 1 échantillon ; attaque linéaire atteint 1 à round(A·Fs) ± 1 ; relâchement exp < −100 dB en ≤ 2× le temps ; Loop cyclique |
| LFO-01 | Fréquence libre à ±0,1 % ; sync tempo : période = beats·60/bpm ± 1 échantillon ; verrouillage de phase ppq |
| MOD-01 | Domaine Oct exact (×2^(d·s·x), 1e-9) ; Via V=(1−a)+a·v ; audio-rate exact ; raisons d'inactivité (audio non supporté, budget 16, suiveur) ; cycle macro refusé ; 64 max ; fusion : doublon ignoré |
| WT-01 | XY : aux points de grille = forme seule (bit à bit) ; Wrap continu dernier→premier ; Mirror ; Stepped sans fondu |
| WT-02 | Z=0 : bit à bit identique au chemin sans Z ; chaque Z actif : écart NMSE ≥ −20 dB ; Phase Warp/Fold : période conservée (énergie inharmonique ≤ −40 dB) |
| WT-03 | Raw vs Clean, note haute : énergie repliée Raw ≥ Clean + 10 dB |
| FM-01 | Opérateurs 3/4 en PM : bandes latérales |J_k(1)| à ±0,5 dB |
| FM-02 | LinFM/ExpFM : fréquence instantanée sous modulation DC conforme à 0,1 % ; TZFM traverse zéro ; LinFM bloque < 0 |
| FM-03 | Fixed/Offset/Coarse/Fine : fréquence à 0,1 cent |
| FM-04 | Mute : audio nul, modulation inchangée (bit à bit) ; Disable : aucune modulation |
| FM-05 | AC : composante continue de la sortie de modulation < 1e-3 après 1 s |
| CR-02 | Bus Raw/Normalized : formule exacte |
| CR-03 | Cross Audio : Mix = somme ; Crossfade extrémités = moteur seul ; Ring = produit ; AM = formule |
| CR-04 | Cross Reset : phases conservées ; historiques CROSS purgés |
| SYNC-01 | Hard sync interne : période WT = période maître (±1 échantillon) |
| DRN-01 | Drone maintient le gate après note-off ; Panic désarme |
| Q-01 | High : K doublé, latence déclarée = pic impulsionnel ; Eco/Normal = politique b5 |
| RT-G4 | 0 allocation pendant process sur tous les scénarios G4 |
| RNG-01 | PCG32 : vecteurs de référence (seed 42, seq 54) ; χ² uniformité 1e6 tirages p ∈ [0,001 ; 0,999] pour PCG32 et xoshiro128** ; choix : PCG32 si les deux passent et vitesse ≤ 2× |
| CHAOS-01 | Lorenz, Rössler, logistique : 1e7 pas à 100 Hz et 0,01 Hz sans NaN, bornés [−1,1], déterministes ; modèle retenu = premier qui passe tout, dans l'ordre Lorenz, Rössler, logistique |
| FLT-01 | F1 (res 0) : LP12/HP12 à fc = −3,01 ± 0,5 dB ; pente entre 4fc et 8fc : 12 ± 1,5 dB/oct (12 dB), 24 ± 3 (24 dB) ; BP : pic à fc ± 2 % ; Notch : ≤ −30 dB à fc (fc = 1 kHz, 48 kHz) |
| FLT-02 | F1/F2/F3/F4, 300 configurations aléatoires dont cutoff audio-rate 20 Hz–20 kHz et résonance max, entrée bruit ±1 : 0 NaN/Inf, |y| < 16 |
| FLT-03 | F2 : pic de résonance (feedback +0,9, damping 0) à fc ± 5 cents pour fc ∈ {40, 110, 440, 1000, 4000} Hz à 48 et 96 kHz |
| FLT-04 | F4 : fréquences des modes = modèle ± 1 cent (harmonique, f0 = 220 Hz) ; T60 du mode 1 = Decay ± 10 % (Decay = 1 s, damping 0) ; Freeze non armé : aucune persistance après le garde-fou ; armé : énergie conservée |
| FLT-05 | F3 : drive 0 dB, bias 0, niveau −40 dBFS : réponse = F1 de même mode ± 0,5 dB à fc et 4fc ; THD croissante avec le drive (0, 12, 24 dB) |
| FLT-06 | Excitation Note : réponse non nulle sans signal d'entrée ; Dual Mono + spread : L ≠ R ; Linked : L == R bit à bit ; Pre/Post : ordre effectif différent mesurable avec un processeur non linéaire |
| FLT-07 | Changement de type en cours de note : 0 NaN ; 0 allocation |
| DST-01 | N1 : fold 0, drive 0 dB, bias 0, sym 0 : NMSE ≤ −40 dB vs entrée (−20 dBFS) retardée d'un demi-échantillon (délai de groupe inhérent à l'ADAA1 ; amendement consigné avant toute mesure) ; THD croissante drive 0/12/24 dB. Comparaison anti-repliement (sinus 3 kHz, 48 kHz, drive 24 dB, fold 1) : naïf, ADAA1, ADAA1 + K×2 ; règle : candidat le moins coûteux avec énergie repliée ≤ −40 dB, sinon le plus bas ; rapporté |
| DST-02 | D1 : 16 bits, ratio 1, jitter 0 : NMSE ≤ −80 dB ; 4 bits sur sinus pleine échelle : SNR = 25,8 ± 3 dB ; ratio R, Step, Raw : sortie constante par paliers de R échantillons |
| DST-03 | Y1 : sinus −6 dBFS, seuil −20, ratio 4, knee 0 : sortie −16,5 ± 0,5 dBFS ; gate (−30 dB) sur −50 dBFS : atténuation ≥ 40 dB ; transient +1 : rapport crête attaque/sustain > transient 0 |
| DST-04 | S1 Ring 100 Hz sur 1 kHz : raies 900/1100, porteuse ≤ −40 dB ; Shift +100 Hz : raie 1100, image 900 ≤ −30 dB |
| DST-05 | N2 : 200 configurations, fb max, non armé : bornée, finie ; auto-oscillation seulement armée |
| DST-06 | D2 : Freeze armé : sortie périodique de période = taille ± 1 échantillon ; vitesse −1 : corrélation ≥ 0,9 avec le segment inversé |
| DST-07 | Y2 : profondeur +1 augmente le rapport attaque/sustain ; source Y2 dans [0,1] |
| DST-08 | S2 : latence = taille FFT, dry/wet alignés (impulsion, mix 0 : pic à L exactement ; mix 1 : pic du chemin traité ≈ L) ; latence de la chaîne déclarée à l'hôte ; Freeze armé : RMS stable ± 3 dB sur 2 s sans entrée |
| DST-09 | 6 emplacements, algorithmes et paramètres aléatoires, 4 Fs, 2 s, notes : 0 NaN, garde jamais déclenchée, 0 allocation |
| DST-10 | Mix 0 (algorithmes sans latence) : sortie identique bit à bit au contournement |
| ST-RND-01 | Randomize : même seed + compteur -> résultat identique ; compteur différent -> différent ; paramètres verrouillés inchangés ; intensité 0 -> état inchangé (bit à bit, compteur inchangé) ; résultat valide ; familles respectées (paramètres hors famille inchangés) |
| ST-RND-02 | Mutate : écart normalisé ≤ intensité × échelle du profil × 0,15 pour chaque paramètre continu ; déterministe ; verrous |
| ST-RND-03 | Transaction refusée (état invalide) : état et compteurs inchangés |
| UNDO-01 | 128 transactions max ; undo/redo restaurent exactement l'état (compteurs RNG compris) ; redo sans tirage ; nouvelle transaction après undo efface le redo ; doublon ignoré |
| EVO-01 | Evolve : décalages bornés (≤ intensité × échelle × 0,25) en Anchored et Drift ; Anchored : moyenne quadratique < Drift sur 60 s ; Reset -> décalages nuls ; Commit -> Base = Base + décalage, état valide ; hors liste blanche : inchangé |
| PRE-01 | Bibliothèque : presets usine valides et chargeables ; sauvegarde/rechargement exact (scope preset) ; favori persistant ; fichier corrompu refusé |
| WTA-01 | SHA-256 : vecteurs FIPS (« abc », chaîne vide) ; WAV float32 écrit puis relu : identique ; import de cycles 2048 : contenu brut exact ; cycle 1024 sinus : forme rééchantillonnée = sinus 2048 à 1e-5 près ; identifiant déterministe ; état avec banque intégrée : aller-retour exact, données altérées refusées (intégrité) |
| DST-09b | (enregistré après l'échec de DST-09, avant sa mesure) mêmes 48 configurations mais gains de sortie des emplacements ≤ 0 dB et makeup Y1 = 0 dB : 0 NaN, garde jamais déclenchée, 0 allocation. DST-09 reste rapporté tel quel |

### 3bis. Critères ARCH-G4.1 (enregistrés le 2026-11-27, avant toute mesure)
| ID | Critère et seuil |
|---|---|
| BAL-01 | Balance WT/FM au centre : sortie bit à bit identique à l'absence de balance ; à −1 : contribution FM nulle (sortie = WT seule, bit à bit) ; à +1 : WT nulle ; profondeurs de modulation, topologie et phases inchangées (rendu CROSS du moteur non audible identique) ; aucun gain > 1 |
| ENV-02 | Déclenchement Voice (défaut) = comportement 0.2.0 bit à bit ; Note : relance à chaque note-on même en Legato ; Gate : relance seulement à l'ouverture du gate même en Mono ; relance sans saut de niveau (|Δ| ≤ pas d'attaque) ; Sync : durées en temps (noires) — attaque de 1 noire à 120 bpm = 0,5 s ± 1 échantillon, à 90 bpm = 0,667 s ± 1 ; changement de BPM pris en compte au bloc suivant |
| SPEC-HR-01 | (spécification proposée, à arbitrer) Protection d'extrême niveau ELP : au-delà de +24 dBFS (|y| > 16) en sortie, saturation douce asymptotique vers +30 dBFS ; inactive en dessous (bit à bit) ; engagements comptés et signalés (télémétrie, mètre). Garde numérique +30 dBFS conservée |
| HR-01 | Sous +24 dBFS : sortie bit à bit identique au moteur sans ELP (REG-01 + 50 configurations aléatoires à gains ≤ 0 dB) |
| HR-02 | Protocoles G-15 et DST-09 inchangés, sous SPEC-HR-01 : 0 NaN, garde +30 dBFS jamais déclenchée, engagements ELP rapportés. Les FAIL historiques de G-15/DST-09 (commit c741fb8) restent consignés |
| N1-02 | N1 hybride ADAA1 + suréchantillonnage interne (Eco : ×1, Normal : ×2, High : ×4) : énergie repliée (3,1 kHz, drive 24, fold 1, 48 kHz) Normal ≥ 3 dB et High ≥ 6 dB meilleure que ADAA1 seul ; latence déclarée = latence mesurée (impulsion) ; dry/wet aligné (mix 0,5 sur impulsion : un seul pic) ; cas modéré (1 kHz, drive 12, fold 0,5) rapporté |
| WT-SM-01 | Morph spectral : aux points de grille = forme (NMSE ≤ −60 dB) ; deux formes de même spectre d'amplitude en opposition de phase : milieu spectral RMS ≥ 0,7 × RMS des extrémités (morph linéaire : ≤ 0,05) ; aucune allocation ; aucune FFT par échantillon |
| CAP-01 | Captures R2 : capture D2 (segment) et S2 (spectre) sans allocation RT ; aller-retour d'état exact (SHA-256 vérifié, altération refusée) ; restauration : contenu identique ; un preset ne rétablit jamais Arm/Freeze armé ni Drone ; état DAW : armements restaurés seulement avec l'autorisation d'instance |
| AUD-01 | Audit des commandes : chaque paramètre continu ou discret modifie la sortie dans au moins un contexte d'activation documenté, sinon il figure dans une liste d'exceptions justifiées |
| MT-01 | Microtuning : Custom, +50 cents sur La : fréquence × 2^(50/1200) ± 0,1 cent ; Equal : offsets ignorés ; A4 = 432 Hz respecté |
| FOL-01 | Suiveurs : source dans [0, ~1] proportionnelle au niveau de la chaîne mesurée ; route suiveur WT -> cutoff global active et efficace |
| ENV-03 | (clause BPM d'ENV-02, tolérance fixée à l'écriture du test, avant exécution) attaque synchronisée d'une noire, BPM 120 -> 60 à mi-attaque : fin à 36000 ± 128 échantillons, aucun pas > pente à 60 bpm |
| WT-ED-01/02w | Banques utilisateur : générateurs déterministes bornés 64×16 ; forme dessinée (DC nul, crête 1) ; remplacement par copie ; .sdwt aller-retour (même identifiant), altération refusée ; banque intégrée à l'état ; côté processeur : génération, édition, Undo/Redo |
| CHR-01, TOPO-01, MACRO-01, UI-01w, CAP-02w, PERF-03 | §9/§10 : Character neutre à 0 et déterministe ; 10 topologies valides/distinctes, CROSS conservé ; cycles de macros refusés, suiveur en amont inactif ; navigation/tailles/Inspector sans modification d'état, titres accessibles ; sauvegarde DAW d'un gel ; mesures Eco/Normal/High sans seuil |

Résultats ARCH-G4.1 (local MSVC, puis CI macOS arm64 — colonne CI de la matrice) : tous PASS sauf la clause DAW de CAP-01 (**non conforme** : la restauration DAW est fidèle, armements compris, car le critère antérieur G-21w exige un état DAW identique après rechargement ; arbitrage A-G41-03). G-15 et DST-09 : FAIL historiques au commit c741fb8 (consignés) ; PASS au commit courant **uniquement sous SPEC-HR-01 proposée** (si refusée : retour à FAIL).

### 3ter. Critères ARCH-G4.2 (enregistrés le 2026-11-27, avant toute mesure)
Texte intégral : `docs/V1-ARCH-G4.2-SPEC.md` (commits 87d1ed6 et 1ef1c67, antérieurs aux mesures) : ELP-01..07,
AUT-01..08, D2-01..05, ML-01w..07w, LB-01..07. Additifs consignés pendant l'exécution (§7 du document) : D2-04c et
AUT-02c, **complémentaires, définis après diagnostic**, qui ne remplacent pas les critères en échec ; CAP-02w : étape
« Autoriser » insérée (résultat G4.1 conservé). Échecs documentés (`tests/known_failures.txt`) : ELP-01 (plateau
numérique de tanh), D2-04 (moteur historique, fluctuation bornée), D2-04c (une fenêtre après coupure), AUT-02
clause (c) (S2 décroît par contrat). Résultats : rapport `docs/V1-ARCH-G4.2-REPORT.md`.

### 3quater. Critères ARCH-G4.3 (enregistrés le 2026-11-27, avant toute mesure)
Texte intégral : `docs/V1-ARCH-G4.3-SPEC.md` (commit 2a228d4) : TA-01..25 (+ TA-xxw), ELP-01R, D2R-01..11, R2-01..05,
ZC-01..18, LB-08..13, MIG-01..04 ; arbitrages et révisions fonctionnelles RF-01..04 (§1) ; additifs d'exécution (§11).
Échecs documentés ajoutés (`tests/known_failures.txt`, désormais bornés à leur portée `core:` / `wrapper:`) : R2-02,
ZC-05, ZC-13. Arbitrages ouverts : A-G43-01 (niveau de Harmonic Tilt), A-G43-02 (progressivité de Harmonic Shift).
Contrats : `docs/V1-AUTONOMY-CONTRACT.md`, `docs/V1-Z-TRANSFORMS-CONTRACT.md` ; procédure : `docs/V1-LOCAL-BUILD.md`.
Résultats : `docs/V1-ARCH-G4.3-REPORT.md`. Point de reprise MSVC : le suivi des dépendances d'en-têtes fonctionne dans
un répertoire de build recréé (`ninja -t deps` VALID) ; l'ancien `build-local` hérité de G4.2 produisait des objets
périmés. Tests : `tests/expected_results.txt` (inventaire) à compléter pour tout nouveau critère (INV-01 en CI).

### 3quinquies. Critères ARCH-G4.3-R1 (enregistrés le 2026-11-27, commit 58bf858, avant toute mesure)
Texte : `docs/V1-ARCH-G4.3-R1-SPEC.md` : HT-01..08 (Harmonic Tilt à énergie constante, A-G43-01), ZC-05R (Shift,
A-G43-02), ZC-13R (Scatter, A-G43-03), R2-02R (A-G43-04), ZA-01/02 (audit). Critère remplacé : ZC-15 (clause Tilt) par
HT-02/03. Nouvel échec documenté : R2-02R (a) (source Metal, résolution du gel S2). Défauts réels corrigés : Tilt
(niveau), Shift (continuité aux bornes et phase). Version 0.3.3. Rapport : `docs/V1-ARCH-G4.3-R1-REPORT.md`.

### 3sexies. DSP FINAL LOCK (2026-11-27) et ARCH-UI-04
DSP FINAL LOCK prononcé par le propriétaire avec acceptation des risques résiduels : `docs/V1-DSP-FINAL-LOCK.md`
(référence 0.3.3, SHA 0469c4d, build 263311915). R-26 Reason 14 : GO déclaré (14 critères, 7 instances, réserve D2
Repeat levée) ; Drone après réouverture collective : non consigné. R-27 Ableton Live : RETIRÉ (compatibilité non
certifiée). R-28, R-29, R-30 : NON EXÉCUTÉS jusqu'à leur terme, risques acceptés — aucun n'est PASS. Chemins du journal
TA corrigés (`~/Library/Labtechno/SUBDESTRUCKT/`). ARCH-UI-04 (interface SYMBIOTIC INDUSTRIAL) autorisée ; mission UI
seule, `source/` verrouillé.

### 3septies. Critères ARCH-UI-04 (enregistrés avant mesure, en-tête de `tests/wrapper/Ui04Tests.cpp`)
UI04-INV, COV, BIND, ALIAS, INACT, NAV, CLIP, PANIC, UNDO, AUTO, STATE, KEY, CORE, CON, OPEN, MULTI, RT, DSP, DECO, OPS
(inventaire `tests/expected_results.txt`). Additif d'exécution, défini après le diagnostic d'un crash et ajouté au
critère UI04-NAV sans en retirer de clause : aucune destruction de composant par la navigation ou la sélection.
Résultats : `docs/V1-ARCH-UI-04-REPORT.md` (20/20 PASS en local et en CI run 48). Version 0.4.0.

### 3octies. ARCH-UI-04-R1 (TRANSPORT AUTHORIZATION, anomalie R-28 ; critères enregistrés avant correction)
Audit physique Codex (0.4.0-b263320407) : NO GO sur R-28 (export sans PLAY puis annulation : signal à l'arrêt, D2 à
−11,8 dBFS). Critères : `tests/core/test_ui04r1_ta.cpp` (TA-R01..R13, R15, R16) et `tests/wrapper/TaR1Tests.cpp`
(TA-R01w, R13w, R14, R15w), commit `7d57d94` avant toute modification du code : 15 reproductions en ÉCHEC sur 0.4.0, 4
non-régressions PASS. Correction 0.4.1 : toutes PASS ; TA-15 clause (e) = critère remplacé (`tests/known_failures.txt`).
Contrat : `docs/V1-AUTONOMY-CONTRACT.md` §2 bis ; dérogation au DSP FINAL LOCK : `docs/V1-DSP-FINAL-LOCK.md` §6 ; rapport :
`docs/V1-ARCH-UI-04-R1-REPORT.md`. H-04 : cause établie par Codex (⌘Q déclenché par le raccourci Computer Use sur AZERTY,
fermeture normale, 0 crash) ; plus un blocage ; aucun correctif UI.
**Clôture (2026-11-28)** : contre-audit physique Codex sur 0.4.1 (build 263320802, Reason 14.1d100) — R-28 PASS dans le
périmètre exécuté ; PANIC pendant un export et sauvegarde pendant un export NON EXÉCUTÉS physiquement (dialogue modal),
couverts par TA-R06/TA-R14 ; ARCH-UI-04-R1 : GO technique avec réserves ; DSP FINAL LOCK révisé en 0.4.1. Rapport
indépendant et archive de preuves conservés localement par le propriétaire.

### 3nonies. ARCH-UI-04-R2-A (référentiel Design & Ergonomics, documentaire, 2026-11-28)
Entrées : revue artistique et ergonomique Codex (`docs/ARCH-UI-04-DA/`, commit `dbc21c8`, 6,7/10 descriptif) et 15
arbitrages du propriétaire DA-A01…DA-A15 (non rouverts). Livrable : `docs/ARCH-UI-04-R2/` (14 fichiers). Contenu :
invariants INV-01…12 ; nomenclature anglaise compacte, 2 213 occurrences, largeurs **estimées** à confirmer par mesure
JUCE (PT-02) ; contrats NEXUS, NEURAL CELL, Cybernetic Display, Plasma ; espaces adaptatifs avec étude géométrique
calculée sur le code 0.4.1 (PERFORMANCE sans défilement au nominal, défilement au minimum en 0.4.1) ; réseaux
NEURAL/TABLE ; enveloppe du Core ; inventaire de télémétrie (30 données, classes A/B/C/D) ; matrice d'acceptation
enregistrée **avant mesure** (`docs/ARCH-UI-04-R2/R2-ACCEPTANCE-MATRIX.md`) ; 19 décisions ouvertes. Aucun lot de
développement autorisé : R2-B attend la contre-expertise de l'architecte et la validation du propriétaire.
`git diff d2d08ac -- source/` vide.

### 3decies. ARCH-UI-04-R2-B1 (Component Lab, 2026-11-28)
Arbitrages du propriétaire : OD-01 B, OD-02 B, OD-06 B, OD-10 B (jamais sans reproduction préalable), OD-11 B, OD-17 A
(le Component Lab n'est pas une version ; première livraison intégrée R2-B en 0.5.0), OD-18 A. Corrections C01 à C06 de
la contre-expertise intégrées au référentiel (`docs/ARCH-UI-04-R2/R2-DECISION-REGISTER.md` §3 bis). **C06** :
`tests/known_failures.txt` compte dix entrées, soit huit échecs documentés et deux critères remplacés (ZC-15, TA-15),
et non neuf (erratum en `docs/V1-DSP-FINAL-LOCK.md` §7). Livrable : laboratoire isolé `lab/` (projet CMake séparé,
aucun fichier de production modifié), workflow `component-lab.yml` (macOS 15 VM, résultats versés par commit
[skip ci]), `docs/ARCH-UI-04-R2/B1-COMPONENT-LAB/`. Résultats : PT-02 mesuré sur 2 213 occurrences × 2 plateformes,
0 dépassement ; PT-05 macOS 16/16 glyphes natifs, Windows 14/16 (→ substitué dans Verdana) ; plancher critique de 9 px
à 75 % atteint 26/26 ; contrastes 27/28 (libellé PANIC 0.4.1 blanc sur rouge 3,84:1 < 4,5:1, variante carbone
5,08:1 soumise) ; auto-tests du laboratoire LAB-G01..G13 13/13 PASS (composants R2 seulement). PB-01 et PB-02 ne sont
pas corrigés en production (protocoles de reproduction prêts). Validation artistique du propriétaire en attente.

### 3undecies. ARCH-UI-04-R2-B1-R1 (raffinement artistique final, 2026-11-28)
Arbitrages normatifs du propriétaire : LAB-A01 A (NEXUS conservés), LAB-A02 B (NEURAL CELL Machined Titanium),
LAB-A03 B (SYNAPTIC Machined Track), LAB-A04 C (Cybernetic HUD), LAB-A05 A (PLASMA conservé), LAB-A06 C (Symbiotic
Industrial Hybrid), LAB-A07.1 B (PANIC carbone sur rouge), LAB-A07.2 C (PLASMA vertical STANDARD 64 x 180 et COMPACT
48 x 150), LAB-A08 B (nomenclature P1 optimisée : AMOUNT et MODE sous CROSS AUDIO, KEEP FUND, OUT GAIN ; XAUDIO
abandonné). Livrable : `docs/ARCH-UI-04-R2/B1-R1-FINAL-ARTISTIC-REFINEMENT/`, nomenclature révisée
`docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv` (la révision R2-A reste reproductible à l'identique). Critères AR-01 à
AR-15 ; AR-15 (validation artistique) est exclusivement humain.

### 3terdecies. R2-B2-00 GO et seuils GC-01 définitifs (2026-11-28, avant toute mesure)
Seuils **GS-01 à GS-07 définitifs** (DB2-07) et critères INT amendés, enregistrés avant toute mesure :
`B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM.md` §4 et §7. Matériel de référence : M3 de base (DB2-01).

### 3duodecies. AR-15 et ARCH-UI-04-R2-B2-00 (2026-11-28)
Décision humaine du propriétaire : **AR-15 PASS** (option A, validation artistique complète), **B1-R1 GO FINAL**, gel du
Design System R1, LAB-A01 à LAB-A08 validés, R2-B2 autorisé (`B1-R1-FINAL-ARTISTIC-REFINEMENT/OWNER-DECISION-AR15.md`).
La validation artistique ne vaut ni validation fonctionnelle du plugin intégré ni recette physique.
R2-B2-00 : critères **INT-01 à INT-21** enregistrés avant mesure (`B2-PRODUCTION-INTEGRATION/B2-ACCEPTANCE-CRITERIA.md`),
protocole GC-01 et seuils candidats GS-01 à GS-07 (à confirmer avant mesure, DB2-07), écarts EC-01 à EC-16, décisions
DB2-01 à DB2-07. Contradiction normative relevée et soumise (non tranchée) : matériel minimum M1 (mission) / M3 de base
(`V1-PLATFORM-REQUIREMENTS.md`, révision validée du 2026-11-25). *Tranchée depuis : DB2-01 = C, M3 de base minimum
officiel (§3terdecies, `R2-DECISION-REGISTER.md` §3 quinquies).*

### 3quattuordecies. R2-B2-03 et R2-B2-04 (2026-11-28, avant toute mesure)
Critères des jalons B2-03 (PLAS-Z, NX-CC, NC-G, TRK-*, HUD-*, PANIC-*), de clôture (CL-01 à CL-09) et de l'application
B2-04 (P1-APPLY, B204-APPLY, Z-NAMES, M1-APPLY), ainsi que la borne **GS-01-ABS ≤ 33 ms** sur M3 (DB2-12) : addenda de
`B2-PRODUCTION-INTEGRATION/B2-ACCEPTANCE-CRITERIA.md`. Seuils GS-01 à GS-07 inchangés.

## 4. Matrice d'exigences P0/P1
Pondération ARCH-G4.1 (§14) : PASS = 1, IMPLEMENTED = 0,5, TODO/FAIL/BLOCKED = 0, sur les **50** exigences (BLOCKED compris). L'ancienne pondération ARCH-G4 (sur les lignes non bloquées) est conservée au rapport ARCH-G4.
| # | Exigence | Lot | Statut | CI |
|---|---|---|---|---|
| R01 | Registre stable extensible (C23–C27) | F | PASS (CI run 3) | — |
| R02 | État versionné v2 + migration 0.1.0-b5 | F | PASS (CI run 9) | — |
| R03 | Transactions/ownership hors RT (topologie, matrice, banque, courbes) | F | PASS (CI run 9) | — |
| R04 | Timeline MIDI sample-accurate, ordre C11 étendu (bend/CC/pression) | F | PASS (CI run 9) | — |
| R05 | Mono/Legato, priorités Last/Low/High, sustain | F | PASS (CI run 9) | — |
| R06 | Expressivité : bend Up/Down, pression, CC1/2/11/64, vélocité | F | PASS (CI run 9) | — |
| R07 | Accordage A4, microtuning 12 classes | F | PASS (G4.1 : MT-01) | run 33 |
| R08 | 5 enveloppes DAHDSR lin/exp, loop | F | PASS (G4.1 : ENV-01/02/03 (Trigger Voice/Note/Gate, Sync tempo)) | run 33 |
| R09 | 4 LFO (8 formes dont Custom), libre/tempo/phase ppq, retrigger | F | PASS (CI run 9) | — |
| R10 | Tail/Drone/Panic | F | PASS (G4.3 : Panic révoque systématiquement, purge des lignes d'alignement ; TA-09..12, TA-21/22 ; ARCH-UI-04-R1 : autorisation de rendu temporaire, état d'exécution remis à zéro au retour temps réel, TA-R01..R16 ; R-28 PASS physique dans le périmètre Reason 14 exécuté, Panic et sauvegarde pendant un export non exécutés physiquement) | UI-04-R1 |
| R11 | WT banques immuables XY 64×16, Clamp/Wrap/Mirror, Linear/Stepped | WT | PASS (CI run 9) | — |
| R12 | WT morph Spectral | WT | PASS (G4.1 : WT-SM-01) | run 33 |
| R13 | WT interpolation Linear/Cubic, Clean/Raw | WT | PASS (CI run 9) | — |
| R14 | WT phase free/retrigger/fixed/random, sync hard/soft (interne/OP) | WT | PASS (CI run 9) | — |
| R15 | WT Character | WT | PASS (G4.1 : CHR-01) | run 33 |
| R16 | Génération procédurale, import/export WAV, format portable, édition COW | WT | PASS (G4.1 : WTA-01, WT-ED-01, WT-ED-02w (générateur, éditeur, .sdwt, UI Banques)) | run 33 |
| R17 | Z deux slots A→B/B→A, Z Master, profondeurs/courbes, fondamentale, gain | WT | PASS (CI run 9) | — |
| R18 | Z : 3 transformations attestées | WT | PASS (CI run 9) | — |
| R19 | Z : 5 transformations du catalogue validé | WT | IMPLEMENTED (G4.3-R1 : Tilt corrigé HT-01..08, Shift ZC-05R, Scatter ZC-13R ; restriction d'ordre inter-domaines non acceptée ; écoute R-29) | G4.3-R1 |
| R20 | FM 4 opérateurs, PM/LinFM/TZFM/ExpFM par destinataire | FM | PASS (CI run 9) | — |
| R21 | 9 formes, ratio/fixed/offset/coarse/fine | FM | PASS (CI run 9) | — |
| R22 | Niveau audio/pan ≠ modulation, mute ≠ disable, AC/DC, Character + Master | FM | PASS (CI run 9) | — |
| R23 | Matrice 4×4 + 10 topologies préréglées | FM | PASS (G4.1 : TOPO-01) | run 33 |
| R24 | ExpFM benchmark | FM | PASS (PERF-02 : ExpFM = coût PM/Lin/TZ) | — |
| R25 | CROSS 55 routes B-T2 sticky, bus Raw/Normalized, directions | CR | PASS (CI run 9) | — |
| R26 | Sync bidirectionnel, Cross Audio Mix/Crossfade/Ring/AM, Cross Reset | CR | PASS (CI run 9) | — |
| R27 | Destruction N1/D1/Y1/S1 | DST | PASS (CI run 9) | — |
| R28 | Destruction N2/D2/Y2/S2 | DST | PASS (CI run 9) | — |
| R29 | 6 slots, chaînes locales/globale, dry/wet aligné, latence | DST | PASS (CI run 9) | — |
| R30 | Filtres F1/F2 | FLT | PASS (CI run 9) | — |
| R31 | Filtres F3/F4 | FLT | PASS (CI run 9) | — |
| R32 | Pre/Post, excitation, stéréo linked/dual | FLT | PASS (CI run 9) | — |
| R33 | Matrice globale 64, Via, courbes, rates, inactivité, macros | MOD | PASS (CI run 9) | — |
| R34 | RNG PCG32/xoshiro benchmark, chaos 3 modèles | MOD | PASS (CI run 9) | — |
| R35 | Suiveurs ×3, Y2 sources | MOD | PASS (G4.1 : FOL-01 (correctif setup), DST-07 (Y2)) | run 33 |
| R36 | Presets : bibliothèque, tags/favoris, import/export | STATE | PASS (CI run 9) | — |
| R37 | Randomize/Mutate/Evolve (verrous, intensité, seed, profils) | STATE | PASS (CI run 9) | — |
| R38 | Undo/Redo transactionnel (128, RNG) | STATE | PASS (CI run 9) | — |
| R39 | Quality Eco/Normal/High, transition contrôlée, latence | Q | PASS (CI run 9) | — |
| R40 | Limiteur musical optionnel, garde numérique | Q | PASS (G4.3 : SPEC-HR-01 adoptée, ELP-01R PASS ; ELP-01 FAIL historique conservé) | G4.3 |
| R41 | Benchmark CPU reproductible | Q | PASS (PERF-01 rapporté, sans seuil normatif) | — |
| R42 | UI Performance | UI | PASS (ARCH-UI-04 : UI04-COV/BIND/CORE/PANIC ; recette humaine H-01..H-09 à faire ; tâches UX01..18 non mesurées) | UI-04 |
| R43 | UI Sound Design (WT/FM/CROSS central/Process/Mod) | UI | PASS (ARCH-UI-04 : UI04-COV/BIND/INACT ; ordre Z effectif affiché) | UI-04 |
| R44 | UI Engineering (réseaux, matrice, banques, état, diagnostics) | UI | PASS (ARCH-UI-04 : UI04-OPS/DECO/BIND) | UI-04 |
| R45 | Inspector, moniteurs (scope/spectre/XY/FM), zoom/accessibilité | UI | IMPLEMENTED (G4.1 : UI-01w PASS ; ARCH-UI-04 : UI04-CLIP/CON/NAV/KEY PASS (zoom 75-150 %, 960x640) ; Retina réel non mesuré) | UI-04 |
| R46 | Wrapper VST3 : 684 paramètres, état v2, MIDI étendu, latence dynamique | PLG | PASS (G4.3 : 703 paramètres, format d'état 4, G-21w, G-22w, TA-xxw) | G4.3 |
| R47 | MIDI Learn global séparé des presets | PLG | PASS (G4.2 : ML-01w..07w (affectation, remplacement, profil isolé, presets, multi-instance, conflits, RT) ; recette physique R-11 à faire) | run 37 |
| R48 | Packaging 0.2.0 testé (sans diffusion publique) | PKG | PASS (G4.3 : paquets 0.3.2 en CI, NON publiés ; compilation locale LB-01..13, barrière exhaustive) | G4.3 |
| R49 | Manuel HTML édition G4 + assistant de recette | DOC | PASS (G4.3 : manuel 0.3.2, 29 tests de recette dont R-26..R-29, contrôles bloquants + Playwright) | G4.3 |
| R50 | Captures créatives Freeze/Glitch (R2) | STATE | IMPLEMENTED (G4.3-R1 : R2-02R (b)(c)(e) PASS, (a) FAIL documenté (Metal, résolution S2) ; WAV A/B ; écoute R-30 et recette physique à faire) | G4.3-R1 |

## 5. Journal
| Date | Lot | Commit | Résultat |
|---|---|---|---|
| 2026-11-26 | F1 registre/état/moteur généralisé | 079e94e | Local : REG-01 bit à bit 20/20 |
| 2026-11-26 | Tests fonctions + fold ADAA / sync | ec77650 | Local 41/41 |
| 2026-11-26 | Wrapper v2 + CI arch-g4 | bad063a | CI run 1 (45892274793) : FAIL G-21 hôte (intermittent) ; RTSan PASS |
| 2026-11-26 | Filtres F1–F4 | 110c490 | CI run 2 (45892837859) : SUCCESS complet (cœur, wrapper, hôte, pluginval 10, paquets, recette VM) |
| 2026-11-26 | Pont tolérant à l'écho hôte | d31a80c | CI run 3 (45893236546) : SUCCESS complet |
| 2026-11-26 | Destruction N1..S2, alignement latence, barrière CI | (voir git) | Local : DST 11/12 PASS, DST-09 FAIL documenté |
| 2026-11-26 | State : Randomize/Mutate/Evolve, Undo, presets ; G-15b/c | (voir git) | Local : 6/6 State PASS ; G-15 étendu FAIL documenté, G-15b/c PASS |

| 2026-11-26 | UI fonctionnelle | 764ce4f | CI run 7 : build-test-package SUCCESS (UI compilée macOS) ; RTSan FAIL (règle corrigée en 172a0d6) |
| 2026-11-26 | PERF, banques utilisateur, textes 0.2.0 | f640c5c..775bfdf | Local PASS ; CI en cours |
| 2026-11-26 | Fusion outillage du manuel (feature/arch-g3-user-manual) | 3a81d8a | — |
| 2026-11-26 | Manuel 0.2.0 + publication gh-pages (manual/0.2.0) | 573b60a / gh-pages 1631944 | build OK ; CI run 9 (f640c5c) SUCCESS complet (63/65, 2 FAIL documentés) |
| 2026-11-26 | Rapport final | (ce commit) | docs/V1-ARCH-G4-REPORT.md ; avancement 85,7 % |

| 2026-11-27 | G4.1 : balance, Trigger/Sync, SPEC-HR-01, état v3 | efeee24 | Local PASS ; CI : barrière en échec (liste d'échecs connus vide sous pipefail), corrigée en f1183b2 |
| 2026-11-27 | N1 hybride OS ; morph spectral ; captures R2 | c116aa4, 83f5d39, 22297e1 | Local PASS |
| 2026-11-27 | AUD-01 + correctifs suiveurs / modulation de sortie | 7a82590 | Local PASS (686 effectifs, 9 exceptions) |
| 2026-11-27 | UI ; banques utilisateur ; perf ; licence ; manuel 0.3.0 ; §9 | e9d6919..feafcb6 | voir rapport ARCH-G4.1 |

| 2026-11-27 | G4.2 : critères avant mesure | 87d1ed6, 1ef1c67 | — |
| 2026-11-27 | G4.2 : ELP, autorisation autonome, étude D2, MIDI Learn | 4912ea6 | Local : cœur sans régression (seuls ELP-01, D2-04, D2-04c documentés) ; wrapper : AUT-02 (c) documenté |
| 2026-11-27 | G4.2 : compilation locale sécurisée, harnais LB, version 0.3.1 | 49bfa0c | Local : LB-01..07 PASS ; CI : voir rapport G4.2 |
| 2026-11-27 | G4.2 : manuel 0.3.1, propositions Z, rapport | 0ab245e, 9d604e4 | Playwright 0.3.1 local : 46 PASS, 4 ignorés (b5) ; CI runs 35/36 : job macOS en échec à l'étape wrapper (code de sortie avant la barrière) |
| 2026-11-27 | G4.2 : verdict du wrapper à la barrière | 6ac4b83 | **CI run 37 (45951352395) SUCCESS complet** (pluginval 10, paquets, RTSan, LB, manuel) ; FAIL documentés seuls |
| 2026-11-27 | G4.3 : critères avant mesure, empreintes 0.3.1 (msvc-x64, clang-arm64) | 2a228d4 | CI run 39 SUCCESS (empreintes publiées en annotation) |
| 2026-11-27 | G4.3 : TRANSPORT AUTHORIZATION, purge Panic | 528a000 | Local : TA 24/24, TA-xxw 9/9 |
| 2026-11-27 | G4.3 : D2 Legacy/Regenerative, Z, R2, topologie par défaut, barrière exhaustive, LB-08..13, 0.3.2 | d7dcc22 | CI run 40 SUCCESS |
| 2026-11-27 | G4.3-R1 : spécification corrective avant mesure | 58bf858 | — |
| 2026-11-27 | G4.3-R1 : Tilt à énergie constante, continuité Shift, tests HT/ZC-05R/ZC-13R/R2-02R/ZA, 0.3.3 | 2985901 | — |
| 2026-11-27 | G4.3-R1 : manuel 0.3.3, campagne G431, documentationSha ; SHA livré 0469c4da6181eaa000bfc402b70b97e1dfef989b | 937ac6d, f1793ee, 0469c4d | run 44 SUCCESS |
| 2026-11-27 | G4.3 : manuel 0.3.2, contrats, rapport ; documentationSha | c7b8573, 97100b0 | run 41 : job manuel en échec (documentationSha vide ; titre S0.1 dynamique) ; **run 42 (45992835990) SUCCESS complet, SHA livré 97100b0** |
| 2026-11-27 | DSP FINAL LOCK : consignation, chemins du journal TA corrigés, contrat ARCH-UI-03 importé de main (9a07d76, sélectif) | (ce commit) | documentaire, aucun changement de code |
| 2026-11-27 | ARCH-UI-04 : Design System et trois espaces | 603abf8 | CI : build-test-package FAIL (suite wrapper interrompue : composants détruits pendant la navigation, corrigé en dafa6be) ; RTSan, LB, manuel SUCCESS |
| 2026-11-27 | ARCH-UI-04 : suite UI04 (20 critères), correctifs | 16e4559 | Local : 20/20 PASS |
| 2026-11-27 | ARCH-UI-04 : cycle de vie des composants (diagnostic ASan) | dafa6be | Local : wrapper 53 critères (AUT-02 seul, documenté), ASan 0 erreur |
| 2026-11-27 | ARCH-UI-04 : version 0.4.0, livraison, cartographie, captures, rapport | 8a61b12 | Local : barrière PASS (cœur 8 FAIL + wrapper 1 FAIL documentés, identiques à 0.3.3) |
| 2026-11-28 | ARCH-UI-04 : CI | dafa6be, 8a61b12 | run 47 SUCCESS ; **run 48 (46078289226) SUCCESS complet, SHA livré 8a61b124abc45449174dbd1f07e4b4f95f47a38e, 0.4.0-b48** (pluginval 10 avec UI, RTSan, paquets, LB, manuel) |
| 2026-11-28 | ARCH-UI-04-R1 : tests de reproduction R-28 avant correction | 7d57d94 | Local : 15 reproductions FAIL sur 0.4.0, non-régressions PASS ; CI : échec attendu de la barrière |
| 2026-11-28 | ARCH-UI-04-R1 : correction TRANSPORT AUTHORIZATION, 0.4.1, contrat, rapport | d2d08ac | Local : cœur 184 critères (9 FAIL documentés dont TA-15 remplacé), wrapper 57 (AUT-02 seul), barrière PASS, ASan 0 erreur |
| 2026-11-28 | ARCH-UI-04-R1 : CI | 7d57d94, d2d08ac | run 49 ÉCHEC attendu (reproductions sur macOS) ; **run 50 (46105804592) SUCCESS complet, SHA livré d2d08ac1bb6ed09ee3ea1b5e5d5d409c41b586af, 0.4.1-b50** (pluginval 10 avec UI, RTSan 0 violation, paquets, LB, manuel) |
| 2026-11-28 | ARCH-UI-04-R1 : clôture documentaire (contre-audit physique Codex) | 6286b49 | R-28 PASS physique (périmètre Reason 14 exécuté) ; GO technique avec réserves ; aucun changement de code ni de version |
| 2026-11-28 | ARCH-UI-04-DA : revue artistique et ergonomique indépendante (Codex) | dbc21c8 | documentaire ; 6,7/10 descriptif ; aucune modification de code |
| 2026-11-28 | ARCH-UI-04-R2-A : référentiel Design & Ergonomics (`docs/ARCH-UI-04-R2/`) | 04dd7cf | documentaire ; `git diff d2d08ac -- source/` vide ; aucun build, aucun test modifié ; GO documentaire, R2-B non autorisé |
| 2026-11-28 | ARCH-UI-04-R2-B1 : Component Lab isolé, captures et mesures Windows | a8a172b | aucun fichier de production modifié ; component-lab run 1 SUCCESS (macOS, résultats versés en 3aab1bd) |
| 2026-11-28 | ARCH-UI-04-R2-B1 : identifiants OD-01, variante PANIC, revue P1 | ab06b8c | component-lab run 2 (macOS) |
| 2026-11-28 | ARCH-UI-04-R2-B1 : documentation, arbitrages OD, corrections C01–C06 | 1530687 | documentaire ; `git diff d2d08ac -- source/` vide |
| 2026-11-28 | ARCH-UI-04-R2-B1 : résultats macOS (component-lab run 3) | 786c6ad | SHA des preuves finales B1 ; CI de production 51 et 53 SUCCESS |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : raffinement artistique final (LAB-A01..A08), rendus et mesures Windows | e896dba | aucun fichier de production modifié |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : résultats macOS (component-lab run 4) | 7c68a27 | commit du workflow |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : planche 07 sans chevauchement ; planche-contact Windows (erratum B1) | 50cc8aa | laboratoire seulement |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : documentation, validation P1, référentiel, tracker, rendus Windows | 7cbfa43 | CI de production 54 et 55 SUCCESS |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : résultats macOS finals (component-lab run 5) | 17da3e6 | commit du workflow |
| 2026-11-28 | ARCH-UI-04-R2-B1-R1 : résultats CI consignés | 73b633b | documentaire, `[skip ci]` |
| 2026-11-28 | Décision du propriétaire : AR-15 PASS (option A), B1-R1 GO FINAL, Design System R1 gelé | e45ba7d | décision humaine consignée sans réécriture des preuves |
| 2026-11-28 | ARCH-UI-04-R2-B2-00 : audit préalable et contractualisation (dossier pour contre-expertise) | e45ba7d | documentaire ; aucune intégration de production ; `git diff d2d08ac -- source/` vide |
| 2026-11-28 | ARCH-UI-04-R2-B2-00 GO : addendum (DB2-01 à DB2-07, CE-B2-01 à CE-B2-05, GS définitifs, PL-06 amendé) | 9e0d5a9 | documentaire, `[skip ci]` ; R2-B2 exécution autorisée |
| 2026-11-28 | ARCH-UI-04-R2-B2-01 : banc de reproduction (18 scénarios permanents), workflow de preuves macOS, preuves Windows | b1502c8 | aucun fichier `source/`, `plugin/`, `ui/` modifié ; barrière PASS (75 critères, AUT-02 connu) ; CI de production 56 SUCCESS |
| 2026-11-28 | ARCH-UI-04-R2-B2-01 : preuves macOS (r2b2-evidence run 1) | 43ed70e | statuts identiques à Windows ; barrière PASS |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 : banc GC-01, pair de test commun, ligne de base 0.4.1 (Windows), workflow GC-01 macOS | ad180b9 | aucun fichier `ui/` modifié ; CI de production 57 SUCCESS ; macOS run 2 (banc v1) versé en f2bb83e |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 : banc GC-01 v2 (dépassement de traitement, autorelease pools), ligne de base Windows v2 | 44fc225 | aucun fichier `ui/` modifié ; macOS run 3 versé en d97e633 |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 : banc GC-01 v3 (série mémoire sur 200 cycles), ligne de base Windows v3 | 0517426 | aucun fichier `ui/` modifié : **arbre de référence GC-01** ; ligne de base macOS run 4 versée en 0ddff52 |
| 2026-11-28 | CI de production 59 sur 0517426 : FAILURE du seul job manual-playwright (`test_s01_platform_unchanged` : `URLError [Errno 104] Connection reset by peer` en téléchargeant une page externe) ; build, tests, pluginval, RTSan, script local : SUCCESS ; aucun lien avec le commit (manual/ non modifié) | — | incident réseau consigné, non masqué |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 : valeurs de référence GC-01 consignées (GC01/README) | 3f1c1f1 | documentaire ; **aucune CI déclenchée** : le message de commit citait le jeton de saut de CI, détecté par GitHub même dans une phrase (erreur de l'agent) |
| 2026-11-28 | Relance de la CI de production sur le code de référence inchangé (correction de l'erreur précédente) | c74745d | CI de production 60 **SUCCESS** (4 jobs, manual-playwright compris) : l'échec de la 59 était une défaillance externe |
| 2026-11-28 | DB2-08 validé (option A) ; PB-02a/d reclassés défauts fonctionnels majeurs (R2-C / R2-D, avant pré-BETA) ; DB2-09 préparé | 1ceb2d1 | documentaire |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 (a) : module partagé `ui/r2/` (R2Style, R2Painters, R2Hud), laboratoire recâblé sur les peintres partagés, comparaison aux références R1 historiques (Windows 15/15 identiques, images entières), `component-lab.yml` ne réécrit plus les références | (ce commit) | `ui/` de production inchangé hors `ui/r2/` (compilé, non encore utilisé) ; `source/`, `plugin/` intacts |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 (b) : registre d'identifiants (OD-01, ID-UNIQ), table des libellés générée (LBL-TABLE), habillage R1 des widgets JUCE génériques (DB2-06), captures de production | 25702f5 | barrière PASS (77 critères, AUT-02 connu) ; CI de production 63 SUCCESS |
| 2026-11-28 | ARCH-UI-04-R2-B2-02 : versement des preuves robuste ; GC-01 après fondation (run 7) ; **verdict B2-02 : GO technique** (GS-04 / GS-07 non concluants sur VM, physique M3) | 42a605e, 3a61d56 | CI de production 64 SUCCESS |
| 2026-11-28 | DB2-09 = B, CE-B2-06 à 08 validés ; B2-02 GO technique avec réserves GC-01 ; **GO B2-03** | dd5b086 | `B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM-B2-03.md` |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.1 : **NEXUS R1 intégrés** en production (peintre et géométrie partagés), correction PB-01e (+ PB-01f), indicateur MIDI Learn sans recouvrement (CE-B2-08, DB2-10 soumis), VIS-01 étape 2 (Windows : 0 DIFFÉRENTE / 42, contrôles 6/6), captures de production | f22bf8c | barrière PASS (82 critères, AUT-02 connu) ; CI de production 65 SUCCESS ; preuves 8 : macOS PASS, GC-01 **GS-01 ÉCHEC** (corrigé en B2-03.2) |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.2 : **PLASMA** : contrat DB2-08 / DB2-09 sur les trois PLASMA (EC-17, EC-19 corrigés), Z du Core en R1 STANDARD, OUT GAIN et BALANCE bloqués (CE-B2-02, EC-22) ; mise en page NEXUS précalculée (GS-01) ; preuves macOS historiques restaurées | 28024df | barrière PASS (85 critères) ; PLAS-Z, EC19-FIX, PLAS-G PASS ; VIS-01 0 DIFFÉRENTE / 48 |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.3 : **NEURAL CELL** (Toggle, Arm, Action avec icône d'impulsion, bascules) ; couverture R1 limitée par les libellés de production (EC-23, DB2-11 proposé) ; « INACTIF » rétabli sur les NEXUS (P2 non validé) | dce72ab, 435e6d5 | barrière PASS (87 critères) ; NC-G, NC-STATES PASS ; VIS-01 0 DIFFÉRENTE / 60 |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.4 : **SYNAPTIC TRACK** (segments, liste, onglets ; mode historique conservé ; survol R1) ; TRK-G, TRK-MAP (342 segments), TRK-TABS ; GC-01 run 9 : régression GS-01 résorbée ; versement du laboratoire par run | 82c92b8, 03ae5fd | barrière PASS (90 critères) ; VIS-01 0 DIFFÉRENTE / 69 |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.5 : **Cybernetic HUD** (Scope MEAS, Spectre INDICATIVE, PEAK MEAS, Autonomy, Diagnostic ; montures DB2-05 ; sélecteur M21) ; **EC-01, EC-02, EC-03 corrigés** ; repeint conditionnel | 1b77a3e | barrière PASS (96 critères) ; HUD-SRC, HUD-DATA, HUD-REPAINT, MON-SEL PASS |
| 2026-11-28 | ARCH-UI-04-R2-B2-03.6 : **PANIC** en touche de sûreté R1 (contraste 4,76:1 sur la surface rendue) ; PANIC-CON, PANIC-SAFE ; synthèse B2-03 | 2717e32 | barrière PASS (98 critères) ; VIS-01 0 DIFFÉRENTE / 72 |
| 2026-11-28 | ARCH-UI-04-R2-B2 : consignation **DB2-10 = A**, **DB2-11 = A**, **CE-B2-09 à CE-B2-12** ; critères de clôture B2-03 ; cadre B2-04 | (ce commit) | documentaire |
| 2026-11-28 | Passation stratégique (rôle de ChatGPT repris par Claude) : constitution [`PROJECT-GOVERNANCE.md`](PROJECT-GOVERNANCE.md) ; résumés de reprise corrigés (§1, §6, backlog, B-05), registre des décisions §5, index B2 | (ce commit) | documentaire ; `git diff d2d08ac -- source/` vide et `plugin/` inchangé au HEAD `269c045` |
| 2026-11-28 | Session d'exécution : intégrité des preuves (CE-B2-12), campagne GC-01 ciblée (CE-B2-10), verdicts runs 12 et 13 | 4fcde66 | CI de production 72 SUCCESS ; GS-01 en dépassement reproductible depuis le jalon HUD (EC-26) |
| 2026-11-28 | Session d'exécution : preuves structurelles HUD (CE-B2-11), HUD-STRUCT et HUD-CTX | 11c4a0a | CI de production 73 SUCCESS |
| 2026-11-28 | Session d'exécution : repeint conditionnel des panneaux HUD pleine page, PB-01a déterministe, GC-01 v3 (GS-07 sur le temps par bloc) ; commit non atomique, il contient aussi la préparation B2-04 et la consolidation B2-03 | b5552a5 | **Code final B2-03** : CI de production 74, preuves 16, laboratoire 17 SUCCESS ; barrière 100 critères |
| 2026-11-28 | Session d'exécution : campagne ciblée (run 14), verdicts v3, index des preuves ; CI finale, HUD macOS, GC-01 runs 15 et 16 | b01723c, 080364b | documentaire ; dossier DB2-12 soumis |
| 2026-11-28 | Décisions du propriétaire : écrivain unique, **DB2-12 = A** (quatre clauses), **B2-03 GO technique avec réserves**, validation groupée B2-04 avec trois amendements ; critères GS-01-ABS, P1-APPLY, B204-APPLY, Z-NAMES, M1-APPLY enregistrés avant mesure | 9943da0 | documentaire, `B2-00-ADDENDUM-B2-04-APPLICATION.md` |
| 2026-11-28 | Workflow de preuves : verdict de barrière après versement (échec du job si refus) ; diagnostic mémoire de la clause A-4 (banc `SBD_GC01_DIAG_SKIP`, `tools/gc01_diag_memoire.py`, critère GC01 §13.1). Run 17 : **ATTRIBUÉE** (écart 43,5 MiB sans ENG-0/3/8, contrôle 0,6 MiB) | 83447d0, preuves c9c2483 | CI de production 75 SUCCESS, preuves 17 SUCCESS ; bascule DB2-12 sur B au commit suivant P1 |
| 2026-11-28 | **B2-04 étape 1 (P1)** : 317 occurrences P1 appliquées sur 324, 7 sans élément de production (EC-27) ; critère P1-APPLY ; recouvrements P1 / M-1 et précisions d'application (`B2-04-P1-APPLICATION-REPORT.md`) | aac1d8a | CI de production 76 SUCCESS ; preuves 18 : P1-APPLY PASS sous macOS, barrière PASS ; laboratoire 18 : VIS-01 27 identiques (24 avant), 0 différente |
| 2026-11-28 | **DB2-12 basculé sur B** (clause A-4, approuvée d'avance) : cadre 0.4.1 plat des panneaux pleine page ENG-0, ENG-3 et ENG-8 jusqu'à R2-E ; résultat du diagnostic consigné (GC01 §13.2, addendum §7) | 9b635eb | Linux local : barrière PASS, HUD-CTX et HUD-REPAINT-PANELS PASS ; laboratoire 19 SUCCESS ; campagne GC-01 macOS de vérification (run 19) |
| 2026-11-28 | **B2-04 étape 2 (P2/P3)** : validation groupée dans le générateur (23 amendements, arrêts ciblés), 1 872 occurrences P2/P3 appliquées, textes hors registre, valeurs sans `pos`/`lin`/`bip` ; arrêt ciblé Z-NAMES (DB2-13 soumise, EC-28) ; critère B204-APPLY | 38f1c76 | Linux local : B204-APPLY et P1-APPLY PASS, barrière PASS (AUT-02 connu) |
| 2026-11-28 | **B2-04 étape 2 bis (D-5)** : formats de valeur de la nomenclature §6 par une couche d'affichage (dB, Hz/kHz, ms/s, rad, st/ct, lin/pos/bip, ratio) ; domaine conservé dans l'Inspector (NAM-11) | c52b97b | Linux local : barrière PASS ; BALANCE et OUT GAIN en gabarit R1 |
| 2026-11-28 | **B2-04 étape 3 (M-1)** : 211 lignes (183 appliquées, 8 identiques, 20 couvertes par P1/P2/P3), harmonisations « every 2nd sample » et « Dropped events », complément d'inventaire de 79 littéraux (à confirmer), mesures dBFS au format §6 ; critère M1-APPLY ; EC-29 | 098c4b9 | CI de production 80 SUCCESS ; preuves 22 : M1-APPLY PASS sous macOS (audit incomplet, corrigé par 880df7b), barrière PASS ; laboratoire 22 SUCCESS ; GC-01 run 22 : GS-01 ÉCHEC (ENG-8 ×1,83 ; ENG-0 à 150 % ×1,74), GS-05 ×1,01 |
| 2026-11-29 | **Correction de l'audit M-1** : trois littéraux français affichés que l'audit avait manqués (« inactif » → INACTIVE du référentiel ; « entier exact » → exact integer, complément porté à 80) ; liste de mots élargie, contrôle du contrôle sur le code de 098c4b9 | 880df7b | CI de production 81 SUCCESS ; preuves 23 : M1-APPLY PASS sous macOS (80 / 80, 0 français affiché), barrière PASS ; laboratoire 23 : VIS-01 59 identiques, 0 différente ; GC-01 run 23 : GS-01 NON CONCLUANT, GS-05 ×1,03 |
| 2026-11-29 | **Mesure CE-B2-09** : critère COV-R1 (couverture R1 par famille, espace, zone, zoom et configuration ; dénominateurs publiés), avant `b5552a5` / après B2-04 : 7 136 → 7 638 occurrences R1 sur 10 816 (Linux) ; EC-22 et EC-24 levés, EC-30 ouvert ; NC-G hors PANIC par identité ; PLAS-Z sur le rendu observé. **Vérification de la bascule DB2-12 B : critère non atteint** (GS-01 ENG-8 ×1,83–1,88 reproductible ; GS-05 ×1,01–1,06) → **DB2-14 soumise**. A/B local B2-03 / B2-04 : aucun coût ajouté (rafraîchissement ×0,81). Rapport de clôture B2-04 (quatre décisions attendues). Campagne GC-01 en cinq alternances | 7fc7d6d | CI de production 82 SUCCESS ; preuves 24 : COV-R1 PASS sous macOS (7 638 / 10 816, dénominateurs identiques à Linux), barrière PASS (104 critères) ; campagne : GS-01 ÉCHEC v3 (ENG-8 ×1,83, garanti ×1,44), GS-02 ÉCHEC v3 ×1,52 (appariement non concluant), GS-05 ×1,04 |
| 2026-11-29 | Consignation : COV-R1 macOS (rapport de couverture §6), campagne du run 24 et suivi des runs 19 à 24 (GC01 §13.4 ; GS-02 et GS-06 en point de vigilance), VIS-01, rapport de clôture et dossier DB2-14 complétés | 3517df9 | documentaire ; CI de production 83 |
| 2026-11-29 | Décisions du propriétaire (« go » sur les quatre recommandations) : **DB2-13 = A**, **DB2-14 = A**, complément M-1 confirmé, **EC-29 = A** (B2-05) ; configuration des rôles confirmée (`PROJECT-GOVERNANCE.md` §1). Application de DB2-13 : listes de type Z à 180 px, arrêt ciblé levé (2 204 / 2 214 appliquées, 10 sans élément), critère Z-NAMES. **B2-04 clos : GO technique avec réserves** | b084116 | Linux local : Z-NAMES PASS (18 options, 186 listes en R1, 0 troncature), B204-APPLY et LBL-TABLE PASS, COV-R1 inchangé, 105 critères, barrière PASS ; CI de production 84 SUCCESS, preuves 25 : Z-NAMES PASS sous macOS |
| 2026-11-29 | B2-05 : critères enregistrés avant mesure (AX-01, AX-03, AX-MENU, NX-08, RS-01, ENG-TEXT, MICRO-COLON) | e4369df | documentaire |
| 2026-11-29 | **B2-05 étape 1** : textes du moteur traduits côté interface (EC-29 = A, 164 fragments, `ui/EngineText`), deux-points | accd493 | CI de production 86 SUCCESS ; preuves 26 SUCCESS |
| 2026-11-29 | **B2-05 étape 2** : valeurs accessibles formatées (EC-11), Maj + F10, Espace / Entrée sur les cellules ; critères AX-01 (703 / 703), AX-03, AX-MENU, NX-08, RS-01 ; rapport B2-05, EC-31 | 14ea274, 593eba9, 1566faa | CI de production 89 SUCCESS (macOS : AX-01, AX-03, AX-MENU, NX-08, RS-01, ENG-TEXT, MICRO-COLON PASS ; 112 critères, barrière PASS) ; preuves 27 SUCCESS ; laboratoire 28 SUCCESS (le run 26 échouait à l'édition de liens : `ui/EngineText.cpp` absent de `lab/CMakeLists.txt`, corrigé par 593eba9 ; fins de ligne CRLF rétablies par 1566faa) |
| 2026-11-29 | **B2-05 clos : GO technique avec réserves** (« go » du propriétaire) ; 164 traductions du moteur confirmées (EC-29 clos) | 7786a26 | documentaire |
| 2026-11-29 | B2-06 : critères d'acceptation enregistrés avant mesure (TEL-INV, TEL-AVAIL, TEL-SRC, TEL-STATES, TEL-PEAK, TEL-CD) | 819c042 | CI de production 92 SUCCESS |
| 2026-11-29 | **B2-06** : NO DATA explicite pour les mesures sans bloc audio (`TelemetryWatch`), ligne Output (TEL-05), crête de la barre rouge seulement au-delà de 0 dBFS (EC-32), source de l'ordre Z (EC-33), inventaire de 52 lectures (INV-11) | 50176d8 | CI de production 93 SUCCESS ; preuves 28 SUCCESS (118 critères, TEL-* PASS) ; laboratoire 29 SUCCESS |
| 2026-11-29 | B2-06 : rapport, registre (EC-32 à EC-34), DB2-15 soumise ; GO technique avec réserves proposé | 44544f1 | CI de production 94 SUCCESS |
| 2026-11-29 | **B2-06 clos : GO technique avec réserves** (« go » du propriétaire) ; DB2-15 = A (libellés NO DATA, SIGNAL, SILENCE, Output ; seuil 1 s ; EC-33) | cd14e35 | CI de production 95 ; preuves 29 SUCCESS |
| 2026-11-29 | B2-07 : critères enregistrés avant mesure (PERF-FINAL, PERF-KIT, PERF-M3, PERF-ROB, RECETTE-PHYS) | f17ef69 | documentaire |
| 2026-11-29 | **B2-07** : kit M3 (`tools/m3/`, essai à blanc Linux), ROB-CONC, liste de recette physique ; campagne finale VM en cinq alternances (run 30 : 0 dépassement reproductible GS-01 et GS-06 ; GS-02 ×1,49, GS-05 ×1,03) | 5cc24fc | CI de production 97 SUCCESS ; preuves 30 SUCCESS (119 critères) |
| 2026-11-29 | B2-07 : rapport (partie automatique faite), DB2-16 soumise (mesure M3) | 7295faf | documentaire |
| 2026-11-29 | **B2-07 clos avec réserves** : DB2-16 (pas de M3 accessible, mesure abandonnée par le propriétaire) ; EC-35 (minimum M3 non mesuré) | 7f89bb7 | CI de production 99 SUCCESS |
| 2026-11-29 | B2-08 : critères de la validation finale enregistrés avant mesure ; captures de production finales | 43800e4 | CI de production 100 SUCCESS (pluginval 10, RTSan) ; preuves 31 SUCCESS (28 captures) |
| 2026-11-29 | **B2-08** : rapport de clôture de R2-B2 (INT-01 à INT-21, réserves consolidées, 0.5.0 préparée non appliquée) ; EC-36 (GS-06, glisser NEXUS) | 3c8c9ae | preuves 32 SUCCESS : campagne ciblée, GS-01 et GS-06 sans dépassement reproductible (EC-36 non confirmé) |
| 2026-11-29 | Référence artistique complémentaire non normative (concept 01, `ART-DIRECTION/`) ; PT-06 (maquette globale de PERFORMANCE) avant R2-C | f14a307 | documentaire |
| 2026-11-29 | **Version 0.5.0** (DB2-04, autorisée par le propriétaire) : `CMakeLists.txt`, `arch-g4.yml` | f4bd475 | CI de production 105 SUCCESS (paquet v0.5.0-b105 non publié, G-20a, pluginval 10, barrière PASS) |
| 2026-11-29 | **R2-B2 clos : GO technique avec réserves** (« go » du propriétaire, réserves acceptées) | 6fbb470 | documentaire |
| 2026-11-29 | Maquette PT-06 de PERFORMANCE validée par le propriétaire (composition en miroir, PANIC dans la barre, HUD à droite) | 2aedacf | documentaire |
| 2026-11-29 | **R2-C ouvert** (« go » du propriétaire) : plan, critères CORE-11 et PT-01 enregistrés avant mesure | 6fc8468 | documentaire |
| 2026-11-29 | **R2-C C-01** : PB-02a corrigé (gestes du Core refermés à la destruction et au masquage, CORE-11) | 03a4cc3 | preuves 34 : CORE-11 PASS, PB-02a NON REPRODUIT |
| 2026-11-29 | **R2-C C-02** : PT-01, prototype géométrique des dispositions (non câblé) ; 960 × 640 : COMPACT sans défilement, pad 306 px | ffedce2 | preuves 34 : PT-01 PASS, mesures macOS = Linux ; barrière PASS (121 critères) |
| 2026-11-29 | Décisions du propriétaire : **OD-04** (seuils PT-01), libellés d'axe en COMPACT, **OD-05** en PERFORMANCE (tiroir), CORE-04, WS-P07, WS-P13, CORE-09 ; critères de C-03 enregistrés | 24c74dc | documentaire |
| 2026-11-29 | Campagne GC-01 en cinq alternances (ENG-1) : GS-01 et GS-06 NON CONCLUANTS, aucun dépassement reproductible | 3e065c0 | preuves 35 SUCCESS |
| 2026-11-29 | **R2-C C-03a** : VALUE FIELD proposé (case de valeur pour la ligne numérique du Core), composant seul, non intégré ; décision du propriétaire : le créer et le montrer sur capture | 2f5bbc7 | local : FIELD-01, FIELD-AX, FIELD-FIT, FIELD-CAP PASS |

## 6. État de reprise et prochaine action
Seule synthèse opérationnelle à jour (2026-11-29, B2-05 clos ; B2-06 en cours). Les paragraphes antérieurs de ce suivi sont
historiques. Gouvernance : [`PROJECT-GOVERNANCE.md`](PROJECT-GOVERNANCE.md). Norme du lot en cours :
[`B2-00-ADDENDUM-B2-04-APPLICATION.md`](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-00-ADDENDUM-B2-04-APPLICATION.md),
qui complète les addenda B2-00, B2-03 et B2-04.

**Écrivain unique** (décision du propriétaire, 2026-11-28, 21 h 49) : la session de passation. La session d'exécution
s'est arrêtée à `080364b`, dépôt propre. Avant chaque écriture : HEAD distant et workflows en cours vérifiés.

| Lot | État |
|---|---|
| DSP FINAL LOCK 0.4.1 (`d2d08ac`) | Validé ; `git diff d2d08ac -- source/` vide, `plugin/` inchangé (vérifié à l'étape 3 de B2-04) |
| ARCH-UI-04-R1 | GO technique avec réserves |
| R2-A | Référentiel documentaire validé |
| R2-B1 / R2-B1-R1 | GO technique / **GO FINAL** (AR-15 PASS) ; Design System R1 gelé |
| R2-B2-00 / B2-01 / B2-02 | GO / GO technique / GO technique avec réserves GC-01 |
| **R2-B2-03** | **GO technique avec réserves** (2026-11-28). Code final `b5552a5` : CI de production 74 SUCCESS ; barrière macOS PASS, 100 critères, AUT-02 connu ; VIS-01 macOS 0 DIFFÉRENTE sur 84 cas, dont 12 HUD « structure identique ». CL-01 à CL-09 satisfaits, CL-08 par DB2-12 |
| **R2-B2-04** | **Clos : GO technique avec réserves** (2026-11-29 ; [rapport de clôture](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/B2-04-CLOSURE-REPORT.md)). Étapes : P1 (`aac1d8a`), P2/P3 (`38f1c76`), formats D-5 (`c52b97b`), M-1 (`098c4b9`, corrigé par `880df7b`, complément de 80 littéraux confirmé), mesure CE-B2-09 (`7fc7d6d`), DB2-13 = A (listes Z à 180 px). 2 204 occurrences appliquées sur 2 214 (10 sans élément, EC-27) ; couverture R1 7 638 / 10 816 ([rapport](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/B2-04-CE-B2-09-COVERAGE-REPORT.md)). Réserves : GS-01 (DB2-14 = A), GS-02 et GS-06 (vigilance, M3), EC-29 (B2-05), EC-30 et blocages résiduels (R2-C à R2-E) |
| **R2-B2-05** | **Clos : GO technique avec réserves** (2026-11-29 ; [rapport](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-05/B2-05-REPORT.md)) : AX-01 (703 / 703), AX-03, AX-MENU, NX-08, RS-01, ENG-TEXT, MICRO-COLON PASS sous macOS ; réserves : VoiceOver en recette, EC-31 |
| **R2-B2-06** | **Clos : GO technique avec réserves** (2026-11-29 ; DB2-15 = A ; [rapport](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-REPORT.md)) : TEL-INV, TEL-AVAIL, TEL-SRC, TEL-STATES, TEL-PEAK, TEL-CD PASS sous macOS ; réserve : GS-01 ENG-5@150 (non reproductible, vigilance B2-07) |
| **R2-B2-07** | **Clos avec réserves** (DB2-16 ; [rapport](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-07/B2-07-REPORT.md)) : PERF-FINAL, PERF-KIT, PERF-ROB ; mesure M3 abandonnée (EC-35), recette physique non faite (INT-18) |
| **R2-B2-08** | **R2-B2 clos : GO technique avec réserves** (2026-11-29 ; version 0.5.0, `f4bd475` ; [rapport](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-08/B2-08-CLOSURE-REPORT.md)) |
| R2-C, R2-D, R2-E | **Clos par le propriétaire** (2026-11-29, 2026-11-30, 2026-11-30 ; rapports de clôture dans chaque dossier). Ligne corrigée par la revue des réserves du 2026-11-30 (elle disait « Non autorisés ») |
| **R2-F** | **Clos le 2026-12-01 par le propriétaire** (« Oui, on clôt », cinq réserves nommées ; ouvert le 2026-11-30, OD-19 = un seul bloc ; [README du lot](ARCH-UI-04-R2/F-NEURAL-NETWORK/README.md)). F-00 fait (PERF-ROB clos, ROB-ASYNC PASS sous Linux et macOS, `6e50986`) ; F-00b fait (EC-27 réduit) ; F-01 fait (état des lieux NET-INV, `517ef5c`, macOS run 76) ; F-02a fait : maquettes NEURAL validées par le propriétaire (tracé organique, TABLE de FM et CROSS en liste à colonnes, seuils 25 % / 24 / 2 ms gardés ; NET-MOCK, macOS run 77.2) ; F-02b fait : PT-03, NN-25 non tenu sur la machine virtuelle, liaisons animées au-delà de 2 ms par décision du propriétaire (réserve à vérifier à la recette physique) ; F-03-0 fait (inventaire et règles de migration) ; F-03a fait : FM NETWORK en production (vues NEURAL et TABLE, carte de focus, clavier, synchronisation, temps de dessin dans DIAGNOSTICS ; FA-* PASS sous Linux et macOS run 80 ; rendu validé par le propriétaire) ; F-03b fait : CROSS NETWORK en production (FB-* PASS sous Linux, AddressSanitizer et macOS run 82 ; rendu validé par le propriétaire) ; F-03c fait : MODULATION en production (vue NEURAL de la matrice, TABLE complétée de LOCK et de la profondeur au clavier ; FC-* PASS sous Linux, AddressSanitizer et macOS run 86 ; rendu validé par le propriétaire le 2026-12-01, réserve NN-10 de la matrice acceptée) ; F-03d fait : activité publiée de la matrice ajoutée (lacune NN-02 trouvée à la recette, validée par le propriétaire), recette d'ensemble FD-* 6 / 6 (Linux, macOS run 88), AddressSanitizer d'un seul tenant 0 erreur, campagne GC-01 finale à cinq alternances sans dépassement reproductible (run 89) ; [rapport de clôture](ARCH-UI-04-R2/F-NEURAL-NETWORK/R2-F-CLOSURE-REPORT.md) ; réserves : NN-25 à lire sur le Mac, ENG-2, GS-06 1080 × 700, mémoire (EC-44), NN-10 de la matrice (acceptée), aucune mesure physique (EC-35) |
| **R2-G** | **Clos par le propriétaire le 2026-12-01** (ouvert le 2026-12-01 ; [README du lot](ARCH-UI-04-R2/G-REACTIVE-FLOW/README.md)). OD-07 tranchée par le propriétaire : modes OFF et REACTIVE, REACTIVE au premier lancement, préférence de l'ordinateur hors preset. G-01 (état des lieux mesuré de la réactivité) fait (Linux, macOS run 90) ; G-02 (maquettes du flux réactif, périmètre du mode OFF, PT-04) fait et validé par le propriétaire (forme du flux ; OFF : flux, réseaux et repères Effective ; interrupteur dans ENGINEERING › DIAGNOSTICS) ; G-03 (production : préférence et mode OFF, éditeur masqué, SIGNAL FLOW réactif) fait et validé par le propriétaire (captures macOS du run 94) ; G-03c (réserve ENG-2 : vue NEURAL gardée en image) en échec sous macOS (run 95 : gain 13 à 19 % au lieu de 25 %, mémoire ×1,73), retirée ; ENG-2 gardée en réserve (décision du propriétaire) ; G-04 fait (recette TEL-01 à TEL-09 et CD-04 PASS, AddressSanitizer 0 erreur, campagne GC-01 finale du run 97 sans dépassement reproductible, réserves revues) ; clôture validée par le propriétaire (« Oui, on clôt ») ; réserves portées : ENG-2, NN-25, EC-44 / GS-05, GS-06, DB2-14, NN-10, TEL-08 (PHYS), EC-35 ([rapport](ARCH-UI-04-R2/G-REACTIVE-FLOW/R2-G-CLOSURE-REPORT.md)) |
| **R2-H** | **Clos par le propriétaire le 2026-12-01 avec réserves** ([rapport](ARCH-UI-04-R2/H-VALIDATION/R2-H-CLOSURE-REPORT.md) : R-05 OK par critère précisé, M-01 et R-09 en réserve, R-04 S2/F4 à la séance d'écoute du moteur ; ouvert le 2026-12-01 ; [README du lot](ARCH-UI-04-R2/H-VALIDATION/README.md)). Partie automatique (H-A) sans le propriétaire, sur décision du propriétaire (« Partie automatique de R2-H ») ; partie physique, ergonomique et artistique (H-P) avec lui, sur le Mac Studio M4 Max. Code recetté : `04b5123`. H-A fait (HA-01 à HA-06 PASS) : barrières et AddressSanitizer verts, 171 critères tracés (139 acquis, 23 à faire sur le Mac, WS-P11 sans preuve automatique, aucun échec), zooms et accessibilité PASS, GC-01 publié, planches de captures et fiche de recette physique remises. H-P faite le 2026-12-01 (Reason 14, Mac Studio M4 Max) : socle technique OK ; 21 points d'ergonomie relevés et décidés par le propriétaire, plan d'action et mission moteur à part ([bilan](ARCH-UI-04-R2/H-VALIDATION/R2-H-BILAN-RECETTE-2026-12-01.md)) ; restent à trancher R-05, M-01 (mesure GC-01 sur le Mac), R-09, R-04 (S2, F4) ; clôture à proposer |
| **R2-I** | **Ouvert le 2026-12-01 à 23 h 17 sur l'ordre du propriétaire (« go »)** : corrections immédiates de l'interface, étape 1 du plan d'action de la recette ([README du lot](ARCH-UI-04-R2/I-CORRECTIONS/README.md), critères RI-* enregistrés avant mesure). Périmètre : bulles d'aide entières (INC-11 a), étiquettes du réseau FM / CROSS (INC-04), étiquettes de l'enveloppe (INC-16 a), lignes « Network » de DIAGNOSTICS (R-10), maintien de crête (INC-10), Inspector toujours fermé à l'ouverture (INC-01, case cochée à 23 h 35), colonnes de SOUND DESIGN élargies au survol seulement si nécessaire (INC-13). `source/` et `plugin/` inchangés. **État au 2026-12-02 : code des sept points écrit, recette automatique passée sous Linux** (suite du wrapper : 285 critères, 284 PASS, 1 FAIL connu AUT-02 ; 26 lignes RI-* PASS, dont RI-COL-08 ajouté à la relecture ; contrôle clang sans erreur ; planches du laboratoire identiques octet par octet avant et après) ; [compte rendu](ARCH-UI-04-R2/I-CORRECTIONS/R2-I-REPORT.md) avec les tests adaptés, les déclarations de méthode et les limites (réseau sans étiquette à 960 × 640, accordéon quand plusieurs colonnes défilent, crête lue par bloc). **Recette macOS : premier envoi `d8ad83b` refusé par la barrière (RI-COL-05 et RI-COL-06 : durée et coût de la transition des colonnes ; mesures faussées par la durée réelle des temporisations de la VM, erreurs de méthode déclarées) ; code final `a09558b` : succès (CI ARCH-G4 run 223, preuves run 100, laboratoire run 83 ; 26 lignes RI-* PASS ; campagne GC-01 à cinq alternances lue, aucun dépassement reproductible ; échéance de 160 ms ajoutée à la transition).** **Reste : l'essai en main.** Clôture : seulement après l'essai en main du propriétaire dans Reason |
| **R2-J** | **Ouvert le 2026-12-02 à 8 h 00 sur la demande du propriétaire (« passons à toutes les autre modif il faut avancer »)** : nouvelle PERFORMANCE, étape 2 du plan d'action de la recette ([README du lot](ARCH-UI-04-R2/J-PERFORMANCE/README.md), critères RJ-* enregistrés à 8 h 19 avant mesure). Périmètre : INC-02 (XY retiré du MONITOR, afficheur XY de WAVETABLE pilotable), INC-06 (BALANCE réduite à un bouton), INC-07 (un seul nom par macro), INC-08 (NEXUS S partout), INC-09 (états autonomes dans DIAGNOSTICS), INC-12 (OUTPUT = OUT GAIN seul) ; INC-05 reporté à l'étape 4 (case cochée). Disposition validée par le propriétaire sur captures du rendu réel (« Oui, avec des retouches » : XY élargi, BALANCE réduite), sans maquette préalable (écart de méthode déclaré). `source/` et `plugin/` inchangés. **État au 2026-12-02, 9 h 05 : code écrit, recette automatique passée sous Linux** (suite du wrapper : 293 critères, 292 PASS, 1 FAIL connu AUT-02 ; sept lignes RJ-* PASS à leur première mesure ; barrière PASS ; contrôle clang sans erreur) ; [compte rendu](ARCH-UI-04-R2/J-PERFORMANCE/R2-J-REPORT.md) avec les clauses remplacées, les listes fermées de retraits (occurrences de nomenclature, textes M-1), les dénominateurs republiés et les déclarations de méthode (seuils de disposition recalculés : STANDARD 940 × 564, COMPACT 814 × 530). **Recette macOS du code `b9d0f8e` : succès (CI ARCH-G4 run 228, preuves run 102, laboratoire run 85 ; barrière PASS, sept lignes RJ-* PASS ; campagne GC-01 à cinq alternances lue : aucun dépassement reproductible, exécution bruitée, 19 séries non concluantes ; point à surveiller déclaré : GS-02 PERF-dynamique-total 1,30 non concluant, coût de dessin de PERFORMANCE en mouvement probablement en hausse d'un quart, cause non mesurée).** **Reste : l'essai en main.** Demande reçue à 8 h 58, non traitée dans ce lot et non décidée : réduire le SYMBIOTIC CORE d'un tiers, graphique spectral 3D de la wavetable, écran de la forme d'onde FM (lot suivant ; pour l'écran FM, décisions du matin consignées au README du lot : repère net et nuage de traces, pivot fixe et rotation à la souris, tambour à 2 s par trace, source du nuage à décider sur maquette ; pour l'écran de la wavetable : le « prisme », onde décomposée en harmoniques rangés en profondeur, de face l'onde, de profil le spectre ; aucun verrou à lever, l'interface lit déjà la banque ; le carré XY devient un « écran X-Y » d'oscilloscope : point de la position jouée, trace rémanente, réticule de réglage, grille aux cases de la banque ; boutons de PERFORMANCE en NEXUS Micro partout et réglages ajoutés : filtres, enveloppe d'ampli, LFO, niveaux et accord). Clôture : seulement après l'essai en main du propriétaire dans Reason |
| **R2-K** | **Ouvert le 2026-12-02 vers 10 h 22 sur la case cochée par le propriétaire** : PERFORMANCE, deuxième passe ([README du lot](ARCH-UI-04-R2/K-PERFORMANCE-2/README.md)). Périmètre décidé le matin même : SYMBIOTIC CORE réduit d'un tiers, boutons NEXUS Micro partout, réglages ajoutés (filtres, enveloppe complète, LFO complets, niveaux et accord, opérateurs FM), écran de la wavetable en « prisme », carré XY en « écran X-Y » d'oscilloscope, écran de l'onde FM (repère et nuage, pivot, tambour). Méthode : maquettes de disposition dessinées hors du plugin, puis réalisation ; mesure ciblée du coût de dessin avant de coder les écrans. **État au 2026-12-02, 10 h 52 : huit maquettes montrées ; disposition validée sur la maquette n° 8 (« Oui, on code ça ») : 72 commandes, SYMBIOTIC CORE en figure croisée, arc de valeur des boutons dans la couleur de la zone ; critères RK-* enregistrés avant mesure ; réalisation en sept étapes (K-1 mesure ciblée du coût de dessin, K-2 ossature, K-3 à K-6 écrans, K-7 petites fenêtres, tests, recette) ; aucun code écrit.** **État au 2026-12-02, 16 h 20 : K-1 à K-7 réalisées sous Linux ; nouvelle PERFORMANCE en service dans le plugin (prisme, écran X-Y, onde FM et figure croisée mesurées, 72 commandes NEXUS Micro, sélecteurs compacts) ; mission moteur M-K5 close (publication des signaux FM et WT, son inchangé, RK-ENG-01 à 03 PASS) ; 25 critères de l'ancienne disposition retirés avec remplaçant déclaré ; décisions du propriétaire « Défilement » et « Ceux de la nouvelle page » appliquées ; barrière PASS (279 critères, AUT-02 seul échec connu) ; restent la recette macOS (GC-01 à cinq alternances) et l'essai en main dans Reason.** `plugin/` inchangé ; nouvelle référence du verrou de `source/` : `14392b2` (mission M-K5) |
| ARCH-UI-05, ARCH-UI-06 | Non commencés ; revue courte des réserves à chaque clôture de lot. Références artistiques reçues du propriétaire le 2026-12-01 (anciens chemins `ART-DIRECTION/ADDITIONAL-MOCKUPS/README.md` et `ART-DIRECTION/README.md`, absents de l’arbre audité le 2026-12-06 ; références actuelles dans [CYBERNETIC DAY](DA-CYBERNETIC-DAY/REPRISE-CODEX.md)) : CONCEPT-02-GLOBAL est sa référence artistique prioritaire, les concepts 03 à 06 fixent le niveau de richesse visuelle des autres vues. Non normatives ; analyse et choix soumis au propriétaire à l'ouverture de ces lots, avant tout code ; aucun effet sur R2-H ni sur la production. Le propriétaire tient beaucoup à cette direction artistique : on prendra le temps de trouver une solution technique, et toute réduction de l'ambition reste sa décision (précision du 2026-12-01) |

*(Paragraphe historique ; sortie de DB2-12 : cadre plat **définitif**, décision du propriétaire du 2026-11-30, E-11.
Revue des réserves : [RESERVES-REVIEW-2026-11-30.md](RESERVES-REVIEW-2026-11-30.md).)*

**DB2-12 : option B** depuis la clause A-4 (diagnostic mémoire du run 17 : ATTRIBUÉE). Les panneaux pleine page
d'ENG-0, ENG-3 et ENG-8 ont le cadre 0.4.1 plat jusqu'à R2-E (exception temporaire à DB2-05), contenu inchangé. R2-E
rétablit la monture R1 avec une surface bornée. Vérification : critère non atteint (GC01 §13.3, addendum §7.1) : GS-05
baisse (×1,24 → ×1,01–1,06), mais GS-01 reste au-dessus du seuil sur ENG-8 à 100 % (×1,74–1,88). La cause est le HUD
Diagnostic, pas la monture. **DB2-14 = A** (2026-11-29) : option B maintenue, réserve GS-01 sur ENG-8 et ENG-0 jusqu'à
R2-E, borne GS-01-ABS ≤ 33 ms sur M3.

Depuis `b5552a5`, ces panneaux ne sont plus repeints à 30 Hz sans changement (HUD-REPAINT-PANELS).

**GC-01** (outil v3 ; [`GC01/README.md`](ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/GC01/README.md) §10 à §13) :

- GS-01 : ÉCHEC. Sous l'option B, il reste sur ENG-8 à 100 % (×1,83–1,88, runs 21 et 22) et, une fois, sur ENG-0 à 150 %
  (×1,74, run 22) ; sous A, c'était ×6 à ×7 sur ENG-8 (DB2-14).
- GS-05 : PASS, ×1,01–1,06 depuis la bascule (95 à 98 MiB contre 111).
- GS-03 : PASS.
- GS-02 et GS-06 (comparatifs) : **point de vigilance**. Les rapports oscillent autour de ×1,5 sur la VM depuis B2-03 :
  GS-02 de ×1,08 à ×1,61, en ÉCHEC v3 aux runs 22 et 24 ; GS-06 de ×1,19 à ×1,95. Aucun dépassement reproductible dans
  les campagnes en cinq alternances (runs 19 et 24), et l'A/B local ne montre aucun coût ajouté par B2-04. À trancher sur
  M3 physique (B2-07), en relatif et en absolu (GC01 §13.4).
- GS-04 et GS-07 : NON CONCLUANTS sur VM. Les verdicts GS-07 des outils v1 et v2 ne sont pas valables (v3 corrige).

**Prochaines actions**, dans l'ordre :

1. Fait : B2-04, B2-05 et B2-06 clos (GO technique avec réserves).
2. Fait : B2-07, partie automatique (campagne finale VM, kit M3, ROB-CONC).
3. Fait : B2-07 clos avec réserves (DB2-16 : pas de M3).
4. Fait : B2-08 ; **R2-B2 clos** (GO technique avec réserves) ; version 0.5.0.
5. **R2-C (PERFORMANCE) en cours** ([plan](ARCH-UI-04-R2/C-PERFORMANCE/README.md)) : C-01 (PB-02a) et C-02 (PT-01) faits,
   décisions du propriétaire prises (OD-04, OD-05 en PERFORMANCE), VALUE FIELD validé sur capture macOS (run 36).
   **C-03 fait (Linux et macOS, run 38, `ea0e354`)** : composition en miroir câblée dans `PerformanceView`, 10 critères PASS
   (LAY-GEOM, WS-P01, WS-P02, CORE-04, WS-P05, CORE-07, WS-P06, WS-P04, WS-P09, CORE-10), barrière PASS (135 critères) ; le
   run 37 (`21014e5`) avait été refusé sur macOS (libellé d'axe trop large de quelques pixels en COMPACT), corrigé. **Validé par le propriétaire le
   2026-11-29 sur captures macOS (run 38)** : écran entier, BALANCE et OUT GAIN en NEXUS S en COMPACT (2 occurrences ajoutées
   au référentiel), lecture compacte des états avec « +N » et panneau complet (EC-38), sélecteur du moniteur en liste en
   petite fenêtre (EC-39). **C-03 clos.** **C-04 (barre) fait sous Linux** : décision du propriétaire « deux rangées » (WS-P07 retiré), barre
   entièrement en R1, crête en HUD compact (EC-25), état d'autonomie (rang 3) ; BAR-01, BAR-R1, EC-25, WS-P13, WS-P15,
   BAR-AUTO PASS ; macOS PASS (runs 39 et 40) ; **validé par le propriétaire sur captures** ; EC-40 (coût de rendu de la
   barre) corrigé, en vigilance. **C-04b** : tiroir de l'Inspector retiré par le propriétaire, Inspector ancré vérifié
   (INS-DOCK), mini-Inspector en R2-E. **C-05 fait sous Linux** (rendu du Core rogné au plan, libellés d'axe au corps critique, clavier, Effective,
   automation ; EC-13 clos, EC-41 ouvert) ; barrière : 149 critères ; macOS PASS (run 42) ; GS-02 toujours au-dessus du seuil comparatif (déjà avant R2-C),
   à traiter en C-07. **C-06 fait sous Linux** (AX-02 : ordre de tabulation de la barre et de PERFORMANCE ; barrière :
   150 critères ; macOS PASS, run 43). **C-07, première partie faite** : montures HUD gardées en image (GS-02 revenu à
   0,93 sur macOS, run 45 ; GS-05 à 1,12) ; barrière : 152 critères. **C-07 terminé** : INT-08 mesuré en production (23 mesures sur 51 étaient à 8,25 px écran à 75 % ; libellés
   critiques passés à 12 px ; INT-08 PASS, macOS run 46, barrière : 154 critères) ; captures de référence et rapport
   `C-PERFORMANCE/R2-C-CLOSURE-REPORT.md` ; **R2-C CLOS par le propriétaire le 2026-11-29** (libellés critiques validés, WS-P16 validé). **R2-D ouvert le 2026-11-29** (`D-SOUND-DESIGN/README.md`) :
   D-01 fait (PB-02d corrigé, ENV-11 PASS, macOS run 47 ; EC-18 clos) ; D-02 fait sous Linux (constat SD-INV : WS-S08 et
   WS-S10 non tenus par l'écran hérité ; barrière : 156 critères) ; décisions du propriétaire prises ; **D-03 fait** (prototype SD-PT01 : règle NEED en trois colonnes, SOLO en petite
   fenêtre ; macOS run 49 ; maquettes validées par le propriétaire ; barrière : 159 critères) ; **D-04 fait sous Linux** (seuil 1 080 px décidé par le propriétaire ; NEED-T en
   trois colonnes, SOLO en dessous ; SD-LAY, WS-S05, S07, S08, SD-FOCUS, SD-SOLO-NAV, SD-RESIZE PASS ; barrière : 168
   critères) ; macOS PASS (run 50), **validé par le propriétaire sur captures macOS** ; EC-42 en vigilance (SD-2@150).
   **D-05 fait sous Linux** (changements de type : commandes conservées, focus clavier gardé, aucune recomposition
   pendant un geste ; SD-TYPE-K et SD-TYPE-GEST PASS ; barrière : 171 critères). **D-06 fait** (constat SD-COND : 440 paramètres conditionnels masqués ;
   WS-S04 et DA-A09 amendés par le propriétaire : « laisser caché »). D-05 confirmé sur macOS (run 51). **D-07 fait sous Linux** : EC-42 corrigé (monture
   des éditeurs gardée en image ; macOS run 53 : SD-2@150 à 1,02), mémoire à relire (GS-05 à 1,19 au run 53, correction
   faite) ; WS-S01 et WS-S03 PASS ; onglets locaux et piste PH QUANT en R1 (SD-R1, EC-24 à confirmer sur macOS) ; clavier
   de l'éditeur de courbe (EC31-KB) ; EC-43 inscrit (courbe LFO hors Undo, verrou plugin/ maintenu par le propriétaire) ;
   barrière : 177 critères. macOS confirmé (runs 53 à 55 ; EC-24 et EC-42 clos, EC-44 mémoire en vigilance, place en trop
   partagée 2 : 1 : 1). **R2-D CLOS par le propriétaire le 2026-11-30** (`D-SOUND-DESIGN/R2-D-CLOSURE-REPORT.md`).
   **R2-E ouvert le 2026-11-30** (`E-ENGINEERING/README.md`) : E-01 fait sous Linux (constats ENG-INV et INS-INV : vue
   plus large que la fenêtre en petite taille, quatre outils presque vides, Inspector à 31 % de la largeur à 960 px et
   ordre contraire à WS-I01 ; barrière : 180 critères). Décisions du propriétaire prises (largeur tenue dans ENGINEERING ; deux maquettes d'Inspector). **E-02
   fait sous Linux** (hiérarchie de l'Inspector : INS-ORD, WS-I02, WS-I07, WS-I09 PASS ; barrière : 184 critères). E-02 confirmé sur
   macOS (run 57). **E-02b fait** : maquettes de l'Inspector (macOS run 58), le propriétaire retient la bande basse.
   **E-02c fait sous Linux** : Inspector en bande basse en production (règle commune à SOUND DESIGN et ENGINEERING,
   exception du propriétaire pour PERFORMANCE ; INS-FORM, INS-BAND, WS-I05, I08, I10 PASS ; barrière : 189 critères ; EC-45
   inscrit). macOS run 59 PASS, **validé par le propriétaire le 2026-11-30**. **E-03 fait sous Linux** : ENGINEERING tient en largeur dès 640 px (ENG-LAY, 240 cas) et se navigue en cinq
   groupes (ENG-NAV, WS-E03, E07, E08 PASS ; barrière : 194 critères). macOS run 60 PASS, **validé par le propriétaire le 2026-11-30** (noms d'outils actuels conservés).
   **E-04 (1re partie) clos** : tous les ActionCell au rendu R1 (4 104 sur 4 104, macOS run 62), aucun défilement
   vertical d'ENGINEERING aux zooms 75 et 100 % (ENG-VS) ; validé par le propriétaire le 2026-11-30.
   **E-05 clos** : message d'aide et cadre dans les listes vides de MODULATION et MIDI LEARN (ENG-EMPTY, macOS run 63),
   validé par le propriétaire le 2026-11-30 ; RANDOMIZE et VOICE / TUNING laissés tels quels (décision du propriétaire).
   **E-06 clos** : dessin de BANK LAB au clavier, courbe des routes vérifiée (EC31-BANK, EC31-ROUTE), conventions Serum
   Cmd / Ctrl + clic et Maj + glisser (SERUM-RESET, SERUM-FLAT) ; macOS run 64, validé par le propriétaire le 2026-11-30.
   **E-07 et E-07b clos** : libellés et titre de l'afficheur AUTONOMOUS STATES (EC-45, EC-46 clos ; HUD-KEYS, HUD-TITLE ;
   macOS runs 65 et 66), validés par le propriétaire le 2026-11-30.
   **E-08 clos** : éditeur de courbe (grille avec Alt, retournements, plusieurs points ; SERUM-GRID, FLIP, MULTI ; macOS
   run 67), validé par le propriétaire le 2026-11-30. Bilan d'étape : `E-ENGINEERING/R2-E-BILAN.md` (lot **non clos** :
   WS-E06 non vérifié, cadres plats).
   **E-09 clos** : régression GS-01 introduite par E-05 (fond translucide des listes vides, non vue faute de lecture des
   campagnes GC-01 des runs 63 à 67 : erreur de méthode déclarée) corrigée ; campagne 5 alternances run 68 : 0 dépassement
   reproductible ; validé par le propriétaire le 2026-11-30.
   **E-10 clos** (WS-E06) : DIAGNOSTICS sans valeur initiale présentée comme réelle, autorisation lue sur le moteur
   (DIAG-NOINV 12 écarts → 0 ; macOS run 69) ; validé par le propriétaire le 2026-11-30.
   **E-11 clos** : monture R1 bornée essayée sur les trois panneaux pleine page, critère non tenu (run 70 : GS-01 ENG-8 ×4,3,
   GS-05 +7,9 MiB), retour exact ; **cadre plat définitif** par décision du propriétaire (EC-26 clos).
   **LOT R2-E CLOS par le propriétaire le 2026-11-30** (code `bb44e23` ; campagne finale run 74.2 : GS-01 0 dépassement
   reproductible, GS-05 ×1,22) : `E-ENGINEERING/R2-E-CLOSURE-REPORT.md`. Réserves : EC-43, EC-44, ENG-1, WS-E04, WS-E09,
   bande de l'Inspector, recette physique. Anciennement : C-06 (ordre de
   tabulation, afficheurs). Rappel du cadrage : En ouverture : PT-06 (maquette globale de
   PERFORMANCE, référence `ART-DIRECTION/` concept 01, à valider avant tout code) et PT-01 (prototype COMPACT 960 × 640) ;
   corrections obligatoires de R2-C : PB-02a (Core, EC-18).

**Actions du propriétaire** (suggestions, sans urgence) :

- sessions d'écoute R-29 et R-30, avec confirmation des règles d'enveloppe (B-03) ;
- pas de M3 accessible (DB2-16) : avant toute distribution, mesure sur M3 ou révision du minimum annoncé (EC-35) ;
- recette physique dans Reason 14 et VoiceOver sur le Mac Studio (`B2-07/B2-07-RECETTE-PHYSIQUE.md`).

**Réserves majeures** :

- PB-02a (SYMBIOTIC CORE) et PB-02d (éditeur d'enveloppe) : défauts fonctionnels majeurs reproduits (geste hôte resté
  ouvert, Undo de la session bloqué). Corrections obligatoires en R2-C et R2-D avant la pré-BETA. Un mécanisme générique
  de gestion des gestes ne vaut pas correction.
- EC-26 (GS-01 : option B en place, réserve DB2-14 = A sur ENG-8 et ENG-0) ouvert jusqu'à R2-E.
- Recette humaine ARCH-UI-04 ouverte (`docs/V1-ARCH-UI-04-RECETTE.md`, H-09).
- R-29 et R-30 non exécutés, risques acceptés, aucun PASS. PANIC et sauvegarde pendant un export non exécutés
  physiquement. INT-11 et INT-13 : partie physique en B2-07.
- M3 non certifié, Ableton Live non certifié. Une VM n'est pas un M3 physique ; le M4 Max n'est pas le minimum M3.
- OD-16 ouverte. Licence JUCE (B-04) non résolue. Échecs historiques inchangés (`tests/known_failures.txt`, dix
  entrées).

### Indicateurs d'avancement (dimensions distinctes, aucun pourcentage global)
| Dimension | État au 2026-11-28 |
|---|---|
| Exigences P0/P1 couvertes automatiquement | 50 exigences : 47 PASS, 3 IMPLEMENTED (R19, R45, R50), 0 FAIL / BLOCKED (pondération §4 : 48,5/50). Mesure la couverture automatique du moteur et du plugin, pas l'avancement du produit |
| Validation physique | Mac Studio M4 Max, Reason 14 : R-26 GO (0.3.3) ; R-28 PASS dans le périmètre exécuté (0.4.1) ; contrôles d'interface partiels (automation WT X, isolation de deux instances, éditeur pendant l'enregistrement, PANIC en lecture). Non exécutés : R-29, R-30, PANIC et sauvegarde pendant un export, recette humaine ARCH-UI-04 |
| Validation artistique | Component Lab R1 : AR-15 PASS. Intégration en production : non validée artistiquement |
| Couverture graphique R1 | Mesure CE-B2-09 (COV-R1, Linux) : 7 638 occurrences R1 sur 10 816 après B2-04 (7 136 au code final de B2-03). NEXUS 3 508/3 508 ; PLASMA 36/36 ; NEURAL CELL 264/540 ; ActionCell 1 538/4 128 (macOS 1 562) ; PANIC 276/276 ; SYNAPTIC 1 020/1 020 (macOS : 24 segments PH QUANT bloqués) ; onglets 876/876 ; HUD 120/432 (156 éligibles ; −36 par DB2-12 B). Occurrences comptées sur 12 configurations × 23 contextes, pas des commandes uniques |
| Performances | GC-01 sur VM : comparatif non certifiant (ci-dessus). M3 physique : non mesuré |
| Livraison | 0.5.0 (R2-B2 clos, `f4bd475`) ; aucune diffusion, aucun tag (B-04) |

### Backlog pré-BETA
- **PB-02a / PB-02d (EC-18) : défauts fonctionnels majeurs** — fermeture de l'éditeur pendant un glisser du Core ou d'une poignée d'enveloppe : geste hôte laissé ouvert, Undo de la session bloqué. Correction obligatoire en R2-C (Core) et R2-D (enveloppe) avant toute validation pré-BETA ; preuves `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/`.

| ID | Observation | Origine | État |
|---|---|---|---|
| PB-01 | Double-clic sur un NEXUS : deux gestes hôte imbriqués possibles (début, début, fin, fin) | audit statique H-04 (ARCH-UI-04-R1 §8) ; banc B2-01 | Scénario initial **NON REPRODUIT** (B2-01), non corrigé faute de preuve. Variantes PB-01e (molette puis clic) et PB-01f (molette puis touche) reproduites puis **corrigées** en B2-03.1 (`f22bf8c`, tests permanents) |
| PB-02 | SYMBIOTIC CORE et éditeur d'enveloppe : geste non refermé si l'éditeur est détruit pendant un glisser | audit statique H-04 ; **reproduit en B2-01** (PB-02a, PB-02d) | **PB-02a et PB-02d : défauts fonctionnels majeurs** (Undo de la session bloqué), corrections obligatoires en R2-C et R2-D avant la pré-BETA. PB-02b, c, e : non reproduits (PB-02c : perte de capture par l'OS à vérifier en recette physique) ; détail : `ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/PB/README.md` |

## 7. Blocages et arbitrages à grouper
| ID | Décision manquante | Effet |
|---|---|---|
| B-01 | Catalogue Z | LEVÉ (G4.3) : catalogue de huit transformations validé par le propriétaire, cinq implémentées ; arbitrages A-G43-01 (niveau de Tilt) et A-G43-02 (progressivité de Shift) |
| B-02 | Sémantique WT/FM balance (AUD-A05) | Levé par ARCH-G4.1 : balance audio post-Amp, centre = 0.2.0 (BAL-01) ; conflit éventuel avec Cross Audio Crossfade documenté |
| B-03 | Règles de retrigger/loop/sync tempo des enveloppes | **LEVÉ le 2026-12-01** : règles Voice/Note/Gate, Loop, Sync en noires validées par le propriétaire (séance d'écoute du moteur, bilan R2-H) |
| B-05 | (proposition SPEC-HR-01, adoptée en ARCH-G4.3) Plages de gain des étages (Out filtres/destruction jusqu'à +24 dB, makeup Y1 +36 dB) : en cumul extrême, la garde +30 dBFS se déclenche (G-15 étendu, DST-09 FAIL, rapportés) | LEVÉ (ARCH-G4.3) : SPEC-HR-01 adoptée (`docs/V1-ARCH-G4.3-SPEC.md` §1 et §4) ; G-15 et DST-09 PASS non conditionnels ; FAIL historiques (c741fb8) conservés |
| B-04 | Licence JUCE 9 (AGPLv3/commerciale), canal de diffusion conforme, Developer ID/notarisation | Aucune publication binaire ; paquets construits et testés en CI sans publication |

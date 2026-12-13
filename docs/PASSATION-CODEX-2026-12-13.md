# Passation à Codex — état d'avancement au 13 décembre 2026, 22 h 30

Demande du propriétaire : « Codex va prendre le relais du dev fais lui un prompt pour qu il sache l état d avancement,
tu reste chef de projet Claude », puis « C est moi qui fait le relais entre les 2 conversations » (13 décembre, vers
22 h 25, recopiées dans [DECISIONS.md](DA-CYBERNETIC-DAY/DECISIONS.md)). Document rédigé par Claude, chef de projet.

## Message à coller dans Codex

```text
Tu reprends le développement de SUBDESTRUCKT : dépôt Labtechno/SUBDESTRUCKT,
branche feature/arch-g4-full-development. Claude reste chef de projet ; je fais
le relais entre ta conversation et la sienne.

Fais d'abord git pull, puis lis dans cet ordre :
1. AGENTS.md (règles, elles priment) ;
2. docs/PASSATION-CODEX-2026-12-13.md (état d'avancement, travail en attente,
   façon de rendre compte) ;
3. la fin de docs/DA-CYBERNETIC-DAY/DECISIONS.md (mes décisions du 13 décembre).

Ne modifie aucun fichier avant ma première demande. Première réponse, en
quelques lignes : ce que tu as compris, puis une question fermée sur la suite,
comme indiqué dans la passation.
```

## 1. Rôles et relais

- **Le propriétaire décide.** Il n'est pas développeur. Il relaie les messages entre la conversation Codex et la
  conversation Claude.
- **Codex développe** : code, tests, CI, documents de travail.
- **Claude est chef de projet** : priorités, relecture des envois et de la CI, cohérence des règles et des décisions.
  Claude ne modifie plus le code ni les tests. Il peut encore verser des documents (décisions reçues dans sa
  conversation, relectures), toujours après `git pull --rebase` : faites de même avant chaque envoi.
- **À la fin de chaque séance**, termine ta réponse par un bloc que le propriétaire recopiera tel quel à Claude :

```text
RAPPORT POUR CLAUDE (chef de projet) — <date et heure>
Fait : <une ligne par changement>
Commits : <sha court> <titre>, …
CI : ARCH-G4 n° <N> <verdict>, <nombre> échecs non attendus (19 au départ), nouveaux : <liste ou aucun> ; R2-B2 n° <N> si lancé
Décisions du propriétaire reçues : <citations exactes et datées, recopiées dans DECISIONS.md>
Écarts ou adaptations déclarés : <fichier et raison, ou aucun>
Questions pour le chef de projet : <ou aucune>
Prochaine étape proposée : <une ligne>
```

Claude répond par une relecture courte (accord, réserves, priorités), que le propriétaire te transmet.

## 2. État du projet

**Produit.** SUBDESTRUCKT, synthétiseur VST3 de LABTECHNO : C++17, JUCE 9.0.6 (licence Starter), hôte Reason 14,
Mac Apple Silicon. Direction artistique CYBERNETIC DAY. Le retour des menus SOUND DESIGN et les leviers CROSS
conservés par `fd260ed` constituent la référence du produit.

**Consigne de remise en ordre : terminée**, phases 1 à 6 ([consigne](CONSIGNE-CODEX-2026-12-13.md)). Codex a commencé
la phase 2 ; le filtre de cybersécurité d'OpenAI l'a bloqué deux fois et Claude l'a terminée (rapport de phase 2).
Claude a conduit les phases 3 à 6. Si un tel blocage revient, dis-le au propriétaire : Claude peut reprendre la tâche.

| Phase | Résultat | Rapport |
| --- | --- | --- |
| 1. Règles et documentation | `AGENTS.md`, inventaire des résultats | [phase 1](REMISE-EN-ORDRE-PHASE-1.md) |
| 2. Plantage du wrapper | MO-ALT-02 : l'arrêt venait du banc d'essai, pas du plugin ; banc corrigé | [phase 2](REMISE-EN-ORDRE-PHASE-2.md) |
| 3. CI | de 115 échecs non attendus à 19, tous liés à l'interface ; adaptations déclarées, retraits cités | [phase 3](REMISE-EN-ORDRE-PHASE-3.md), [suivi de la CI](REMISE-EN-ORDRE-CI.md) |
| 4. Verrou du DSP | amendement validé par le propriétaire ; MO3-MSG-01 corrigé dans `plugin/` avec son accord | [amendements](V1-DSP-LOCK-AMENDEMENTS.md), § 8 de [V1-DSP-FINAL-LOCK.md](V1-DSP-FINAL-LOCK.md) |
| 5. Recette | tests Playwright du manuel verts sur les six éditions, recette S0.1 servie depuis le dépôt | [phase 5](REMISE-EN-ORDRE-PHASE-5.md) |
| 6. Hygiène | script d'essai Mac avec `--commit=<sha>` ; R2-B2 ne verse plus que des résumés texte ; ménage des preuves ; workflows désactivés | [phase 6](REMISE-EN-ORDRE-PHASE-6.md) |

**Verrou du DSP.** Référence : `source/` au commit `be4efd7e`. Le contrôle `git diff be4efd7e -- source/` doit rester
vide sauf autorisation préalable du propriétaire. 735 paramètres. Format d'état écrit : v6 sans liaison OFF, v7 avec une
liaison OFF. Tests : LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01 (`tests/core/test_dsp_lock.cpp`).

**CI (ARCH-G4, `.github/workflows/arch-g4.yml`, macOS 15 arm64).** Passage n° 430 sur `c296737` : barrière en échec
avec **19 échecs non attendus, tous liés à l'interface**, les mêmes depuis le n° 425, aucun nouveau. Jobs
manual-playwright, local-build-script et RealtimeSanitizer verts. FM-INTERACTIONS (40 contrôles), LOCK-ST-01,
LOCK-ST-02, LOCK-OFF-01, MO3-MSG-01 et INV-01 PASS. Le verdict « échec » est attendu tant que ces 19 restent ouverts.

Les 19 : B204-APPLY, BAR-R1, BL-COST-01, ENG-TEXT, HUD-CTX, M1-APPLY, MICRO-COLON, MO-RING-GAP-01, MX-COST-01, MX-LAY-01,
MX-SYNC-01, RG-FLOW, RI-HOLD-02, RI-HOLD-05, RP-GEST-01, RP-TXT-01, S-COST-01, TRK-G, UI04-CLIP. Constats et pistes :
sections « Restent à établir » et « En attente des demandes du propriétaire sur l'interface » de
[REMISE-EN-ORDRE-CI.md](REMISE-EN-ORDRE-CI.md). BL-FLUID-01 est intermittent (il passe aujourd'hui).

**Workflows.** Actifs : ARCH-G4, R2-B2 (`r2b2-evidence.yml`, résumés texte seuls), DA-04, ARCH-G3 et S0.1 (anciennes
branches, ne se lancent plus), publication GitHub Pages (gérée par le propriétaire). Désactivés le 13 décembre : les
trois DA-05 et Component Lab (en échec de compilation depuis le n° 157 du 8 décembre ; à réactiver avec le travail sur
l'interface). Inventaire : [phase 6](REMISE-EN-ORDRE-PHASE-6.md), § 3.

**Preuves.** R2-B2 verse seulement des `.txt` dans `docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/{PB/runs,GC01}/macos/`
(barrière, résultats du wrapper, verdicts GC-01) ; images, tableaux et captures sont dans l'artefact
`r2b2-evidence-macos-<N>` (30 jours). Les 60 passages cités par un rapport gardent leurs images
([liste](REMISE-EN-ORDRE-PHASE-6-PREUVES-GARDEES.csv)).

## 3. Règles à respecter (AGENTS.md fait foi)

- **Envoi** : n'écris jamais le marqueur de saut de CI, ni dans un message de commit ni dans un titre ; contrôle chaque
  message avec `grep -n -i -E "skip|\[ci|no ci"` avant `git commit -F`. Puis `git pull --rebase`, puis
  `git -c push.negotiate=true push`. Vérifie qu'un passage a démarré pour le SHA de tête et attends son verdict avant
  d'empiler d'autres changements du produit.
- **Tests** : ne modifie pas `tests/known_failures.txt` ; aucun critère abaissé, aucun seuil assoupli. Toute adaptation
  est déclarée (fichier et raison) dans `docs/REMISE-EN-ORDRE-CI.md` ; un retrait, même partiel, va dans
  `docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv` en citant mot pour mot la décision datée du propriétaire. Sans décision à
  citer, demande-lui.
- **`source/` et `plugin/`** : aucune modification sans son autorisation préalable ; si une correction l'exige,
  arrête-toi, explique, demande.
- **Interface** : aucun travail sur l'interface sans sa demande (« Relis j ai demandé de ne pas passer de temps sur
  l interface », 13 décembre à 14 h 26 ; puis « J'attends vos demandes (Recommandé) », vers 22 h 19). Il a des
  modifications à demander : « j ai pa mal de modif a demander mais on verra plus tard ».
- Pas de merge vers main, pas de force-push, pas de publication de binaire, pas d'achat de licence ; ne change jamais
  la visibilité du dépôt ; ne saisis jamais de mot de passe à sa place. N'invente jamais une validation : recopie
  chacune de ses décisions mot pour mot et datée dans `DECISIONS.md`.
- Le point d'entrée local du banc dans `tests/wrapper/WrapperTests.cpp` ne doit jamais être versé.
- Les jugements à l'oreille et à l'œil lui appartiennent : tu proposes, il décide. Installateur : hors périmètre.
- **Communication** : français, vouvoiement, court, résultat d'abord, lisible sur téléphone, sans jargon. Il demande
  un questionnaire à chaque fois (« Fais moi un questionnaire à chaque fois s il te plaît ») : questions fermées de 2 à
  4 options, la conseillée en premier avec « (Recommandé) », jamais sur ses goûts ; sans outil à cocher, numérote les
  options pour qu'il réponde par une lettre.

## 4. Travail en attente

Ordre conseillé par le chef de projet. **Rien ne démarre sans la demande du propriétaire.**

1. **Ses demandes sur l'interface.** À recueillir en premier ; elles priment sur la suite.
2. **Choix n° 7 et n° 8**, cochés le 13 décembre à 14 h 23 puis reportés à 14 h 26 : SIGNAL FLOW (rouge et barre
   rapide dans la nouvelle présentation, avec captures pour son accord : RG-FLOW, RI-HOLD-02, RI-HOLD-05) ; traduction
   des textes en anglais (MICRO-COLON, ENG-TEXT ; B204-APPLY et M1-APPLY y sont liés).
3. **Les autres échecs d'interface** : coût de dessin (S-COST-01, BL-COST-01, MX-COST-01 : NeuralView se repeint à
   chaque rafraîchissement quand l'activité des LFO réactifs change), textes coupés (UI04-CLIP, TRK-G, BAR-R1),
   MATRIX (MX-SYNC-01, MX-LAY-01 ; quatre fonctions de l'ancien outil MODULATION manquent dans MATRIX),
   MO-RING-GAP-01 (jugement visuel), RP-TXT-01, RP-GEST-01, HUD-CTX.
4. **Component Lab** : réparer la compilation pendant le travail sur l'interface, puis le réactiver.
5. **Nettoyage du dossier `~/DEV` du Mac**, demandé le 13 décembre vers 22 h 20 puis reporté (« Je ne suis pas devant
   mon Mac on verra une autre fois ») ; à faire quand il est devant son Mac et le redemande. Dossiers vus :
   `SUBDESTRUCKT`, `subdestruckt-m3-2d5baf7-20261201T215135Z` (sortie du kit M3 du 1er décembre ; ses résultats sont
   versés dans `docs/ARCH-UI-04-R2/H-VALIDATION/M-01-mac-studio-2026-12-01/`), `DA05-mesure.H2mJ5I` (dossier de mesure
   temporaire, cité nulle part dans le dépôt) et `PROJECT-UNKNOWN` (n'y touche pas sans sa demande). Mesure d'abord,
   propose un questionnaire dossier par dossier, ne supprime rien sans son accord. Garde l'installateur de retour
   arrière cité dans `ESSAI-WORKFLOW-MAC-STUDIO.md` (`local-build/delivery-18a580166c51-263401846/`) et la sauvegarde du
   dernier essai ; demande avant de retirer toute autre livraison. Un simple `git pull` libère déjà environ 5,5 Go
   (images des anciennes preuves).
6. **Essai de la dernière version sur son Mac**, quand il le souhaite : commandes prêtes dans
   [ESSAI-WORKFLOW-MAC-STUDIO.md](DA-CYBERNETIC-DAY/ESSAI-WORKFLOW-MAC-STUDIO.md) ; c'est lui qui lance
   l'installateur, Reason fermé.

**Première réponse attendue** : en quelques lignes, ce que tu as compris (état, règles, rôles), puis une question
fermée sur ce qu'il veut en premier, par exemple : A) mes demandes sur l'interface (Recommandé) ; B) les choix n° 7 et
n° 8 ; C) le nettoyage du dossier DEV, devant le Mac ; D) l'essai de la dernière version sur le Mac.

## 5. Banc d'essai et lecture de la CI

- La CI macOS fait foi. Sous Linux (xvfb), la suite wrapper complète s'arrête tôt sur une erreur X11 (`BadWindow`)
  pendant les reproductions PB ; les groupes de tests lancés seuls tournent normalement. Le cœur montre sous Linux une
  dizaine d'échecs propres à Linux, déjà présents (ST-02, ELP-01, D2-04, D2-04c, ZC-03, ZC-05, ZC-13, ZC-15, TA-15,
  R2-02). Détails : [passation de Claude](PASSATION-CLAUDE-2026-12-13-PHASE3.md), « Banc Linux ».
- Barrière : `tools/check_results.sh tests/expected_results.txt tests/known_failures.txt`. Un nouvel identifiant de
  résultat doit figurer dans `tests/expected_results.txt` (INV-01).
- Échecs d'un passage : journal du job build-test-package, lignes « BARRIERE : ECHEC NON ATTENDU ». Sans connexion :
  `PB/runs/macos/run<N>-<sha>/barrier.txt`, versé par R2-B2.

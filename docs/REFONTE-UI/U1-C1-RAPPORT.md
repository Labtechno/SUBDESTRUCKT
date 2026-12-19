# RAPPORT POUR CLAUDE

C1 est conforme sur le Mac. Les 527 aiguilles suivent la souris et les trois prises de dose de MATRIX parcourent toute leur course.

## C1 · 19 décembre 2026 · essai privé

Commande à coller dans le Terminal pour essayer C1 dans Reason

cd ~/DEV/SUBDESTRUCKT && bash tools/local-build/try_workflow_macos.sh --juce-licence=starter --commit=e7daa27d25c69289af7d6c9cd5f2b3f8188f31ed

Après git pull --rebase --autostash, base 63ec6d63 sur feature/arch-g4-full-development. Travail local conservé. Aucune publication, installation ou modification de main.

- Premier passage 04527125-1, REFUS en 1 167 s. Un échec nouveau, T5B-HELP-01 à la ligne 1559. Après restitution des octets de la fiche 3D de FM pour vérifier les empreintes historiques, le banc demandait encore cette fiche à l’interface actuelle. Le retrait autorisé et déjà déclaré était incomplet. Le témoin impose désormais son absence dans la table courante et les quatre champs des 135 autres fiches. Le banc T5b de l’éditeur a repassé sur les deux VST3 privés. Aucun changement de produit entre les deux passages.
- Passage e7daa27d-1, CONFORME en 1 177 s. 705 résultats, 686 PASS, les mêmes 19 FAIL qu’en A7, aucun absent. Les 23 U1 passent, dont U1-DRAG-01 ajouté à tests/expected_results.txt et au lanceur Mac sans retirer de ligne. RM-COST-01 inchangé, zéro repeint au repos sur les trois onglets FM. P1-APPLY passe. B204-APPLY garde 3 absences, 0 non appliquée, 17 textes hors table. TEL-INV, 109 lectures sans orpheline. Son et latence 24/24, 22 056 blocs sans allocation ni libération. TENSOR 36/36, T2 21/21, T3 20/20, T5 28/28, T5b 17/17, verrou 3/3.
- Les 8 FAIL du cœur sont ELP-01, D2-04, D2-04c, TA-15, R2-02, ZC-05, ZC-13, ZC-15. Les 11 de l’interface sont AUT-02, HUD-CTX, B204-APPLY, M1-APPLY, MICRO-COLON, ENG-TEXT, BAR-R1, RP-TXT-01, RP-GEST-01, BL-COST-01 et S-COST-01.
- Relevés sous docs/TENSOR/PASSAGES-MAC/04527125-1 et e7daa27d-1. Deux chemins personnels ou temporaires masqués et sept blancs de fin de ligne retirés de chaque resultats.txt. Archives privées vérifiées contre REGISTRE.md. Déclarations dans docs/REMISE-EN-ORDRE-CI.md et docs/REMISE-EN-ORDRE-RETIRED-CRITERIA.csv. Aucun écart contre 1676f801 dans source/, plugin/ et tests/known_failures.txt.

Un essai ciblé supplémentaire sur copie relâche les 527 rotatifs après un pixel. Les 61 valeurs hôte encore à zéro reviennent exactement à zéro à l’écran après avoir affiché 1/220 pendant le geste. Les autres rejoignent aussi la position enregistrée. Le fichier local U1-C1-COURSES.tsv détaille les 527 courses complètes.

## Geste et position de l’aiguille

Le 19 décembre, les deux premiers bilans de mise au point avaient trouvé 61 départs lents. Le seuil de 0,00001 ajouté hors consigne a été retiré et déclaré. Le contrôle intermédiaire de 2/220 appliqué à l’hôte échouait sur 61 réglages. La décision « L'aiguille suit la souris (Recommandé) » du 19 décembre, vers 21 h 12 dans le journal, a remplacé cette condition pour l’affichage. La limite et la progression stricte portent sur l’aiguille. Aucun plafond pour l’hôte.

Cinq pages et 527 courses en un geste, soit 115 940 déplacements d’un pixel. Chaque position d’aiguille progresse sans dépasser 2/220. La position hôte et la valeur ne reculent jamais. Les extrémités sont atteintes. Au relâchement, l’aiguille montre la position de la valeur enregistrée. Chaque geste s’annule en une seule fois. La course de 220 px, la conversion JUCE et la précision de la valeur stockée restent les mêmes. Aucune échelle locale.

Les 61 rattrapages de l’hôte sont regroupés ci-dessous par nombre de pixels initiaux restés à zéro, rang du pixel suivant et amplitude normalisée du pas. Ils concernent 4 paramètres FM, 36 PROCESS et 21 MODULATION. Sur les quatre FIXED, l’hôte reste à zéro dix pixels puis rattrape au onzième. L’aiguille avance dès le premier.

- FM · 10 px à zéro, rattrapage au pixel 11 · pas 0,05324336886 · op1.fixed, op2.fixed, op3.fixed, op4.fixed
- PROCESS · 1 px à zéro, rattrapage au pixel 2 · pas 0,01016367879 · flt.wt.cutoff, flt.fm.cutoff, flt.gl.cutoff
- PROCESS · 2 px à zéro, rattrapage au pixel 3 · pas 0,01338279713 · flt.wt.decay, flt.fm.decay, flt.gl.decay
- PROCESS · 1 px à zéro, rattrapage au pixel 2 · pas 0,009676702321 · dst.wt1.y1.attack, dst.wt2.y1.attack, dst.fm1.y1.attack, dst.fm2.y1.attack, dst.gl1.y1.attack, dst.gl2.y1.attack
- PROCESS · 6 px à zéro, rattrapage au pixel 7 · pas 0,0333907418 · dst.wt1.s1.freq, dst.wt2.s1.freq, dst.fm1.s1.freq, dst.fm2.s1.freq, dst.gl1.s1.freq, dst.gl2.s1.freq
- PROCESS · 1 px à zéro, rattrapage au pixel 2 · pas 0,009354075417 · dst.wt1.n2.delay, dst.wt2.n2.delay, dst.fm1.n2.delay, dst.fm2.n2.delay, dst.gl1.n2.delay, dst.gl2.n2.delay
- PROCESS · 2 px à zéro, rattrapage au pixel 3 · pas 0,01285210252 · dst.wt1.y2.attack, dst.wt2.y2.attack, dst.fm1.y2.attack, dst.fm2.y2.attack, dst.gl1.y2.attack, dst.gl2.y2.attack
- PROCESS · 1 px à zéro, rattrapage au pixel 2 · pas 0,009302268736 · dst.wt1.y2.release, dst.wt2.y2.release, dst.fm1.y2.release, dst.fm2.y2.release, dst.gl1.y2.release, dst.gl2.y2.release
- MODULATION · 5 px à zéro, rattrapage au pixel 6 · pas 0,02688777633 · env.wt.decay, env.wt.release, env.fm.decay, env.fm.release, env.aux1.decay, env.aux1.release, env.aux2.decay, env.aux2.release
- MODULATION · 7 px à zéro, rattrapage au pixel 8 · pas 0,03565578535 · lfo1.rate, lfo2.rate, lfo3.rate, lfo4.rate
- MODULATION · 4 px à zéro, rattrapage au pixel 5 · pas 0,02204297855 · rnd.hold.rate, rnd.smooth.rate, chaos.rate
- MODULATION · 2 px à zéro, rattrapage au pixel 3 · pas 0,01393540576 · fol1.attack, fol2.attack, fol3.attack
- MODULATION · 1 px à zéro, rattrapage au pixel 2 · pas 0,01011584513 · fol1.release, fol2.release, fol3.release

## MATRIX et contrôles historiques

- A7, avant correction, les trois gestes démarrés à −100 % passaient à −82,7586 % au déplacement de 5 px, puis restaient figés jusqu’à 250 px. La piste de 58 px imposait la sensibilité de la réglette aux trois prises. La relecture du contexte à 10 Hz prenait le premier changement direct pour une modification extérieure et fermait le geste avant le relâchement.
- C1, le grand rotatif mesure le mouvement vertical. La réglette et la pastille mesurent le mouvement horizontal. Les trois prises gardent 250 pas strictement croissants entre −100 % et +100 %. La révision du contexte suit la modification acceptée. La ligne, la description de la carte, l’identifiant sélectionné et la présence de la pastille sont contrôlés pendant la course. Le banc ne compare pas les pixels du cadran et de la pastille. Aucun refus de modUpdateLive observé. En cas de refus, le code affiche la raison et garde la prise pour le déplacement suivant. Ce chemin n’a pas été provoqué.
- Les trois prises passent Maj, double-clic à 0 % et annulation. Entrée ouvre la saisie depuis la réglette et le grand cadran. Le banc saisit 37 %, valide, annule et vérifie aussi la flèche droite. SMOOTH et VIA AMT gardent les valeurs hors liste 17 ms et 17 % avant action. Rotation dans les deux sens, menu au clic, positions au clavier et annulations passés. VIA AMT est inactif sans VIA. Les deux fonctions de contrôle MATRIX ont terminé leurs 4 163 vérifications ciblées.
- MX-EDIT-01 PASS, 34 réglages dont le double-clic à zéro et la saisie par Entrée. RP-GEST-01 reste FAIL, 81 gestes et le seul écart historique « poignee : introuvable » déjà présent en A7. Aucun écart MATRIX relevé par ce contrôle. La ligne gest.mx_amount FR et EN de R2P-LIGNES.csv et HelpLines.inc indique le double-clic à zéro et Entrée pour saisir. Vérification de cette ligne contre le générateur, sans réécriture des autres lignes.

## Aides et FM

- Règle 1. Phrase FR et EN « no effect » reprise dans les deux sens de CROSS et les deux pages de cartes FM. Les 24 contrôles ciblés passent.
- WAVE et HARMONICS utilisent le rafraîchissement de 30 Hz de l’éditeur. Calage de la fenêtre sur le passage ascendant du signal par zéro. Fondu exponentiel permanent de constante 60 ms sur le dessin, y compris les barres. En fin de note, extinction sur cinq constantes, puis arrêt des invalidations.
- Première mesure à 200 BPM, division 1/32, porte de 77 %. La première note se termine à 28,875 ms. Au premier relevé, à 33,33 ms, elle n’avait déjà plus de hauteur. L’invitation restait présente et le relevé ne comptait que 29 images sur 30. L’interface lit aussi l’enveloppe AMP existante pour retirer l’invitation en phase de relâchement. Règle 4 pour le banc. Ce premier intervalle est contrôlé à part avec l’invitation effacée, sans créer de hauteur de référence fictive. Puis 30/30 demandes de dessin par vue, 24 lectures de hauteur par série, aucun retour de l’invitation. Note MIDI, relâchement, 60 rafraîchissements stables, signal indisponible et reprise vérifiés. Ce sont des contrôles JUCE sur le Mac. La fluidité perçue dans Reason reste à votre appréciation.
- Retrait décidé le 19 décembre à 18 h 13. 3D de FM seulement. Trois onglets, WAVE et HARMONICS en deux moitiés, 216 clics, 432 vérifications d’aide, 72 focus pour FM. Fiche ui.u1.fm.prism retirée. 135 fiches FM conservées et vérification des empreintes antérieures par réinsertion de la seule fiche retirée. R2MTests.cpp, U1Tests.h, R2PTests.cpp et les deux Editor.cpp de T5 et T5b. La 3D de WAVETABLE reste en place.
- Scène PLAY & MIX. Les quatre boules suivent les lectures effectives PAN et LVL déjà disponibles par FlowReader. Prise sur la dernière géométrie peinte, réglage des bases pendant le geste, modulation au relâchement, une annulation. Les quatre déplacements de la seule source de modulation mesurent 58,25 px chacun. Seize gestes antérieurs conservés. Règle des hauteurs et carte CROSS inchangées.

## Inventaire des commandes testées

492 identifiants distincts. Les 35 doses de CROSS également accessibles dans le détail sont parcourues aux deux endroits. Le suffixe @detail indique la seconde prise.

### WAVETABLE · 12 PASS

- wt.x, wt.y, wt.z, wt.za.depth, wt.za.shape, wt.zb.depth, wt.zb.shape, wt.coarse
- wt.fine, wt.phase, wt.char, wt.level

### FM · 57 PASS

- fm.op1_op1.depth, fm.op1_op2.depth, fm.op1_op3.depth, fm.op1_op4.depth, fm.op2_op1.depth, fm.op2_op2.depth, fm.op2_op3.depth, fm.op2_op4.depth
- fm.op3_op1.depth, fm.op3_op2.depth, fm.op3_op3.depth, fm.op3_op4.depth, fm.op4_op1.depth, fm.op4_op2.depth, fm.op4_op3.depth, fm.op4_op4.depth
- op1.ratio, op1.fixed, op1.coarse, op1.fine, op1.offset, op1.wt_x, op1.wt_y, op2.ratio
- op2.fixed, op2.coarse, op2.fine, op2.offset, op2.wt_x, op2.wt_y, op3.ratio, op3.fixed
- op3.coarse, op3.fine, op3.offset, op3.wt_x, op3.wt_y, op4.ratio, op4.fixed, op4.coarse
- op4.fine, op4.offset, op4.wt_x, op4.wt_y, fm.char_master, op1.char, op1.level, op1.pan
- op2.char, op2.level, op2.pan, op3.char, op3.level, op3.pan, op4.char, op4.level
- op4.pan

### CROSS · 82 PASS

- cross.master, cross.fwd, cross.wt_op1.depth, cross.wt_op2.depth, cross.wt_op3.depth, cross.wt_op4.depth, cross.op1_wt.depth, cross.op1_wt.depth@detail
- cross.op1_wt_freq.depth, cross.op1_wt_x.depth, cross.op1_wt_y.depth, cross.op1_wt_z.depth, cross.op1_wt_level.depth, cross.op1_wt_char.depth, cross.op2_wt.depth, cross.op2_wt_freq.depth
- cross.op2_wt_x.depth, cross.op2_wt_y.depth, cross.op2_wt_z.depth, cross.op2_wt_level.depth, cross.op2_wt_char.depth, cross.op3_wt.depth, cross.op3_wt_freq.depth, cross.op3_wt_x.depth
- cross.op3_wt_y.depth, cross.op3_wt_z.depth, cross.op3_wt_level.depth, cross.op3_wt_char.depth, cross.op4_wt.depth, cross.op4_wt_freq.depth, cross.op4_wt_x.depth, cross.op4_wt_y.depth
- cross.op4_wt_z.depth, cross.op4_wt_level.depth, cross.op4_wt_char.depth, cross.bus_wt.depth, cross.bus_wt_freq.depth, cross.bus_wt_x.depth, cross.bus_wt_y.depth, cross.bus_wt_z.depth
- cross.bus_wt_level.depth, cross.bus_wt_char.depth, cross.rev, cross.bus.w1, cross.bus.w2, cross.bus.w3, cross.bus.w4, cross.op1_wt_freq.depth@detail
- cross.op1_wt_x.depth@detail, cross.op1_wt_y.depth@detail, cross.op1_wt_z.depth@detail, cross.op1_wt_level.depth@detail, cross.op1_wt_char.depth@detail, cross.op2_wt.depth@detail, cross.op2_wt_freq.depth@detail, cross.op2_wt_x.depth@detail
- cross.op2_wt_y.depth@detail, cross.op2_wt_z.depth@detail, cross.op2_wt_level.depth@detail, cross.op2_wt_char.depth@detail, cross.op3_wt.depth@detail, cross.op3_wt_freq.depth@detail, cross.op3_wt_x.depth@detail, cross.op3_wt_y.depth@detail
- cross.op3_wt_z.depth@detail, cross.op3_wt_level.depth@detail, cross.op3_wt_char.depth@detail, cross.op4_wt.depth@detail, cross.op4_wt_freq.depth@detail, cross.op4_wt_x.depth@detail, cross.op4_wt_y.depth@detail, cross.op4_wt_z.depth@detail
- cross.op4_wt_level.depth@detail, cross.op4_wt_char.depth@detail, cross.bus_wt.depth@detail, cross.bus_wt_freq.depth@detail, cross.bus_wt_x.depth@detail, cross.bus_wt_y.depth@detail, cross.bus_wt_z.depth@detail, cross.bus_wt_level.depth@detail
- cross.bus_wt_char.depth@detail, cross.audio.amount

### PROCESS · 316 PASS

- dst.wt1.n1.drive, dst.wt1.n1.fold, dst.wt1.n1.bias, dst.wt1.n1.sym, dst.wt1.n1.tone, flt.wt.cutoff, flt.wt.res, flt.wt.key
- flt.wt.spread, flt.wt.exc_level, flt.wt.mix, flt.wt.out, dst.wt2.n1.drive, dst.wt2.n1.fold, dst.wt2.n1.bias, dst.wt2.n1.sym
- dst.wt2.n1.tone, flt.wt.comb_fb, flt.wt.comb_damp, flt.wt.detune, flt.wt.drive, flt.wt.bias, flt.wt.char, flt.wt.decay
- flt.wt.damp, flt.wt.bright, flt.wt.inharm, dst.wt1.mix, dst.wt1.out, dst.wt1.d1.bits, dst.wt1.d1.rate, dst.wt1.d1.jitter
- dst.wt1.y1.thresh, dst.wt1.y1.ratio, dst.wt1.y1.attack, dst.wt1.y1.release, dst.wt1.y1.knee, dst.wt1.y1.gate, dst.wt1.y1.transient, dst.wt1.y1.makeup
- dst.wt1.s1.freq, dst.wt1.s1.shift, dst.wt1.s1.phase, dst.wt1.s1.stereo, dst.wt1.n2.fb, dst.wt1.n2.delay, dst.wt1.n2.damp, dst.wt1.n2.bias
- dst.wt1.n2.res, dst.wt1.d2.size, dst.wt1.d2.speed, dst.wt1.d2.repeat, dst.wt1.d2.pos, dst.wt1.d2.fb, dst.wt1.d2.xfade, dst.wt1.y2.attack
- dst.wt1.y2.release, dst.wt1.y2.sens, dst.wt1.y2.curve, dst.wt1.y2.depth, dst.wt1.y2.hold, dst.wt1.s2.decay, dst.wt1.s2.blur, dst.wt1.s2.tilt
- dst.wt1.s2.drift, dst.wt1.s2.shift, dst.wt2.mix, dst.wt2.out, dst.wt2.d1.bits, dst.wt2.d1.rate, dst.wt2.d1.jitter, dst.wt2.y1.thresh
- dst.wt2.y1.ratio, dst.wt2.y1.attack, dst.wt2.y1.release, dst.wt2.y1.knee, dst.wt2.y1.gate, dst.wt2.y1.transient, dst.wt2.y1.makeup, dst.wt2.s1.freq
- dst.wt2.s1.shift, dst.wt2.s1.phase, dst.wt2.s1.stereo, dst.wt2.n2.fb, dst.wt2.n2.delay, dst.wt2.n2.damp, dst.wt2.n2.bias, dst.wt2.n2.res
- dst.wt2.d2.size, dst.wt2.d2.speed, dst.wt2.d2.repeat, dst.wt2.d2.pos, dst.wt2.d2.fb, dst.wt2.d2.xfade, dst.wt2.y2.attack, dst.wt2.y2.release
- dst.wt2.y2.sens, dst.wt2.y2.curve, dst.wt2.y2.depth, dst.wt2.y2.hold, dst.wt2.s2.decay, dst.wt2.s2.blur, dst.wt2.s2.tilt, dst.wt2.s2.drift
- dst.wt2.s2.shift, dst.fm1.n1.drive, dst.fm1.n1.fold, dst.fm1.n1.bias, dst.fm1.n1.sym, dst.fm1.n1.tone, flt.fm.cutoff, flt.fm.res
- flt.fm.key, flt.fm.spread, flt.fm.exc_level, flt.fm.mix, flt.fm.out, dst.fm2.n1.drive, dst.fm2.n1.fold, dst.fm2.n1.bias
- dst.fm2.n1.sym, dst.fm2.n1.tone, flt.fm.comb_fb, flt.fm.comb_damp, flt.fm.detune, flt.fm.drive, flt.fm.bias, flt.fm.char
- flt.fm.decay, flt.fm.damp, flt.fm.bright, flt.fm.inharm, dst.fm1.mix, dst.fm1.out, dst.fm1.d1.bits, dst.fm1.d1.rate
- dst.fm1.d1.jitter, dst.fm1.y1.thresh, dst.fm1.y1.ratio, dst.fm1.y1.attack, dst.fm1.y1.release, dst.fm1.y1.knee, dst.fm1.y1.gate, dst.fm1.y1.transient
- dst.fm1.y1.makeup, dst.fm1.s1.freq, dst.fm1.s1.shift, dst.fm1.s1.phase, dst.fm1.s1.stereo, dst.fm1.n2.fb, dst.fm1.n2.delay, dst.fm1.n2.damp
- dst.fm1.n2.bias, dst.fm1.n2.res, dst.fm1.d2.size, dst.fm1.d2.speed, dst.fm1.d2.repeat, dst.fm1.d2.pos, dst.fm1.d2.fb, dst.fm1.d2.xfade
- dst.fm1.y2.attack, dst.fm1.y2.release, dst.fm1.y2.sens, dst.fm1.y2.curve, dst.fm1.y2.depth, dst.fm1.y2.hold, dst.fm1.s2.decay, dst.fm1.s2.blur
- dst.fm1.s2.tilt, dst.fm1.s2.drift, dst.fm1.s2.shift, dst.fm2.mix, dst.fm2.out, dst.fm2.d1.bits, dst.fm2.d1.rate, dst.fm2.d1.jitter
- dst.fm2.y1.thresh, dst.fm2.y1.ratio, dst.fm2.y1.attack, dst.fm2.y1.release, dst.fm2.y1.knee, dst.fm2.y1.gate, dst.fm2.y1.transient, dst.fm2.y1.makeup
- dst.fm2.s1.freq, dst.fm2.s1.shift, dst.fm2.s1.phase, dst.fm2.s1.stereo, dst.fm2.n2.fb, dst.fm2.n2.delay, dst.fm2.n2.damp, dst.fm2.n2.bias
- dst.fm2.n2.res, dst.fm2.d2.size, dst.fm2.d2.speed, dst.fm2.d2.repeat, dst.fm2.d2.pos, dst.fm2.d2.fb, dst.fm2.d2.xfade, dst.fm2.y2.attack
- dst.fm2.y2.release, dst.fm2.y2.sens, dst.fm2.y2.curve, dst.fm2.y2.depth, dst.fm2.y2.hold, dst.fm2.s2.decay, dst.fm2.s2.blur, dst.fm2.s2.tilt
- dst.fm2.s2.drift, dst.fm2.s2.shift, out.ceiling, dst.gl1.n1.drive, dst.gl1.n1.fold, dst.gl1.n1.bias, dst.gl1.n1.sym, dst.gl1.n1.tone
- flt.gl.cutoff, flt.gl.res, flt.gl.key, flt.gl.spread, flt.gl.exc_level, flt.gl.mix, flt.gl.out, dst.gl2.n1.drive
- dst.gl2.n1.fold, dst.gl2.n1.bias, dst.gl2.n1.sym, dst.gl2.n1.tone, flt.gl.comb_fb, flt.gl.comb_damp, flt.gl.detune, flt.gl.drive
- flt.gl.bias, flt.gl.char, flt.gl.decay, flt.gl.damp, flt.gl.bright, flt.gl.inharm, dst.gl1.mix, dst.gl1.out
- dst.gl1.d1.bits, dst.gl1.d1.rate, dst.gl1.d1.jitter, dst.gl1.y1.thresh, dst.gl1.y1.ratio, dst.gl1.y1.attack, dst.gl1.y1.release, dst.gl1.y1.knee
- dst.gl1.y1.gate, dst.gl1.y1.transient, dst.gl1.y1.makeup, dst.gl1.s1.freq, dst.gl1.s1.shift, dst.gl1.s1.phase, dst.gl1.s1.stereo, dst.gl1.n2.fb
- dst.gl1.n2.delay, dst.gl1.n2.damp, dst.gl1.n2.bias, dst.gl1.n2.res, dst.gl1.d2.size, dst.gl1.d2.speed, dst.gl1.d2.repeat, dst.gl1.d2.pos
- dst.gl1.d2.fb, dst.gl1.d2.xfade, dst.gl1.y2.attack, dst.gl1.y2.release, dst.gl1.y2.sens, dst.gl1.y2.curve, dst.gl1.y2.depth, dst.gl1.y2.hold
- dst.gl1.s2.decay, dst.gl1.s2.blur, dst.gl1.s2.tilt, dst.gl1.s2.drift, dst.gl1.s2.shift, dst.gl2.mix, dst.gl2.out, dst.gl2.d1.bits
- dst.gl2.d1.rate, dst.gl2.d1.jitter, dst.gl2.y1.thresh, dst.gl2.y1.ratio, dst.gl2.y1.attack, dst.gl2.y1.release, dst.gl2.y1.knee, dst.gl2.y1.gate
- dst.gl2.y1.transient, dst.gl2.y1.makeup, dst.gl2.s1.freq, dst.gl2.s1.shift, dst.gl2.s1.phase, dst.gl2.s1.stereo, dst.gl2.n2.fb, dst.gl2.n2.delay
- dst.gl2.n2.damp, dst.gl2.n2.bias, dst.gl2.n2.res, dst.gl2.d2.size, dst.gl2.d2.speed, dst.gl2.d2.repeat, dst.gl2.d2.pos, dst.gl2.d2.fb
- dst.gl2.d2.xfade, dst.gl2.y2.attack, dst.gl2.y2.release, dst.gl2.y2.sens, dst.gl2.y2.curve, dst.gl2.y2.depth, dst.gl2.y2.hold, dst.gl2.s2.decay
- dst.gl2.s2.blur, dst.gl2.s2.tilt, dst.gl2.s2.drift, dst.gl2.s2.shift

### MODULATION · 60 PASS

- amp.delay, amp.attack, amp.hold, amp.decay, amp.sustain, amp.release, amp.velocity, env.wt.delay
- env.wt.attack, env.wt.hold, env.wt.decay, env.wt.sustain, env.wt.release, env.fm.delay, env.fm.attack, env.fm.hold
- env.fm.decay, env.fm.sustain, env.fm.release, env.aux1.delay, env.aux1.attack, env.aux1.hold, env.aux1.decay, env.aux1.sustain
- env.aux1.release, env.aux2.delay, env.aux2.attack, env.aux2.hold, env.aux2.decay, env.aux2.sustain, env.aux2.release, lfo1.rate
- lfo1.phase, lfo1.delay, lfo1.rise, lfo1.smooth, lfo2.rate, lfo2.phase, lfo2.delay, lfo2.rise
- lfo2.smooth, lfo3.rate, lfo3.phase, lfo3.delay, lfo3.rise, lfo3.smooth, lfo4.rate, lfo4.phase
- lfo4.delay, lfo4.rise, lfo4.smooth, rnd.hold.rate, rnd.smooth.rate, chaos.rate, fol1.attack, fol1.release
- fol2.attack, fol2.release, fol3.attack, fol3.release

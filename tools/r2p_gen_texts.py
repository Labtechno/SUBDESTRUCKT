# -*- coding: utf-8 -*-
# R2-P (étape 5, bulles d'aide) : écrit docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv, textes des bulles en français et
# en anglais (nom complet, phrase), page par page : PERFORMANCE, SOUND DESIGN › ENGINES, SOUND DESIGN › CROSS (validées). Une
# bulle par réglage : un réglage déjà rédigé sur une page précédente garde son texte (seul le libellé, lu sur la commande,
# change). Les textes sont vérifiés contre le moteur (plages et unités du registre, comportement lu dans le code) ; le CSV
# fait foi, ce script garde la trace des motifs (OPn, Ln, chaînes, ZA / ZB).
# Usage : python3 tools/r2p_gen_texts.py docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv
import csv, sys
NX = ("NEXUS Micro")
MC = ("MICRO CHOICE")
rows = []
PAGE = "PERFORMANCE"
STATUT = {
    "PERFORMANCE": "validé par le propriétaire le 2026-12-04 à 23 h 42 (R2-P, page PERFORMANCE : « Oui, tout valider (Recommandé) »)",
    "SOUND DESIGN / ENGINES": "validé par le propriétaire le 2026-12-05 à 00 h 04 (R2-P, page SOUND DESIGN › ENGINES : « Oui, tout valider (Recommandé) »)",
    "SOUND DESIGN / CROSS": "validé par le propriétaire le 2026-12-05 à 00 h 10 (R2-P, page SOUND DESIGN › CROSS : « Oui, tout valider (Recommandé) »)",
}
# statut propre à une référence (texte validé puis complété sur décision du propriétaire)
STATUT_REF = {}
# 16 profondeurs FM : fin de phrase ajoutée sur décision du propriétaire (2026-12-05, 00 h 04, « Oui, compléter
# (Recommandé) ») : la matrice d'ENGINES montre les 16 profondeurs, liaison ou pas, et une profondeur sans liaison n'agit pas
SANS_FR = " ; sans effet tant que la liaison n'existe pas dans le réseau"
SANS_EN = "; no effect until the link exists in the network"
for a in range(1, 5):
    for b in range(1, 5):
        STATUT_REF[f"fm.op{a}_op{b}.depth"] = (
            "validé par le propriétaire le 2026-12-04 à 23 h 42 (R2-P, page PERFORMANCE : « Oui, tout valider (Recommandé) ») ; "
            "fin de phrase « sans effet tant que la liaison n'existe pas dans le réseau » ajoutée sur sa décision du 2026-12-05 à "
            "00 h 04 (« Oui, compléter (Recommandé) »)")
def add(ref, cadre, lib, fam, nfr, pfr, nen, pen):
    rows.append([ref, PAGE, cadre, lib, fam, nfr, pfr, nen, pen])

C1 = "WAVETABLE // POSITION · TONE"
add("wt.x", C1, "X", NX, "position X dans la table d'ondes",
    "Fait défiler les formes d'onde de la banque sur l'axe X : la principale source de mouvement du timbre.",
    "wavetable position X",
    "Moves through the waveforms of the bank along the X axis: the main source of timbre motion.")
add("wt.y", C1, "Y", NX, "position Y dans la table d'ondes",
    "Se déplace dans la banque sur l'axe Y ; avec X, choisit la forme d'onde lue dans la grille (sans effet si la banque n'a qu'une rangée).",
    "wavetable position Y",
    "Moves through the bank along the Y axis; with X, picks the waveform read in the grid (no effect if the bank has a single row).")
add("wt.z", C1, "WT Z", NX, "intensité des transformations Z",
    "Dose les deux transformations de la table d'ondes choisies dans SOUND DESIGN (ZA et ZB : repli harmonique, déformation de phase…) ; à 0, aucune transformation.",
    "Z transform amount",
    "Sets how much of the two wavetable transforms chosen in SOUND DESIGN is applied (ZA and ZB: harmonic fold, phase warp…); at 0, no transform.")
add("wt.level", C1, "LEVEL", NX, "volume de la table d'ondes",
    "Règle sa place dans le mélange, de 0 à 1, sans changer la force avec laquelle elle module le FM.",
    "wavetable level",
    "Sets its place in the mix, from 0 to 1, without changing how strongly it modulates the FM.")
add("wt.coarse", C1, "COARSE", NX, "accord de la table d'ondes",
    "Transpose la table d'ondes de -48 à +48 demi-tons par rapport à la note jouée.",
    "wavetable tuning",
    "Transposes the wavetable from -48 to +48 semitones relative to the played note.")
add("wt.fine", C1, "FINE", NX, "accord fin de la table d'ondes",
    "Désaccorde finement la table d'ondes, de -100 à +100 cents.",
    "wavetable fine tuning",
    "Fine-tunes the wavetable from -100 to +100 cents.")
add("wt.char", C1, "WT CHAR", NX, "grain numérique de la table d'ondes",
    "Ajoute un grain numérique, selon le profil choisi dans SOUND DESIGN (quantification de phase, réduction de bits ou échantillonnage-blocage).",
    "wavetable digital grit",
    "Adds digital grit, using the profile chosen in SOUND DESIGN (phase quantize, bit reduce or sample hold).")

CH = {"wt": ("chaîne WT", "WT chain", C1), "fm": ("chaîne FM", "FM chain", "FM // NETWORK · TONE"),
      "gl": ("chaîne globale", "global chain", None)}
def filt(ch, cadre_cut, cadre_type, typelab):
    fr, en, _ = CH[ch]
    add(f"flt.{ch}.cutoff", cadre_cut, "CUTOFF", NX, f"fréquence du filtre de la {fr}",
        "Se règle de 20 Hz à 20 kHz : c'est la coupure pour F1 et F3, l'accord pour F2 et F4 ; sans effet sur OFF.",
        f"{en} filter frequency",
        "Set from 20 Hz to 20 kHz: the cutoff for F1 and F3, the tuning for F2 and F4; no effect when OFF.")
    add(f"flt.{ch}.res", cadre_cut, "RES", NX, f"résonance du filtre de la {fr}",
        "Accentue les fréquences autour de la coupure, jusqu'à un sifflement maîtrisé ; agit sur F1 et F3 seulement.",
        f"{en} filter resonance",
        "Emphasizes the frequencies around the cutoff, up to a controlled whistle; acts on F1 and F3 only.")
    lead_fr = "Placé après le mélange de la table d'ondes et du FM ; au choix : " if ch == "gl" else "Au choix : "
    lead_en = "Placed after the wavetable and FM are mixed; choose " if ch == "gl" else "Choose "
    add(f"flt.{ch}.type", cadre_type, typelab, MC, f"filtre de la {fr}",
        f"{lead_fr}F1 MULTI (multimode), F2 COMB (peigne résonant), F3 DRIVE (filtre saturé), F4 MODAL (résonateurs) ; OFF le coupe.",
        f"{en} filter",
        f"{lead_en}F1 MULTI (multimode), F2 COMB (resonant comb), F3 DRIVE (saturated filter), F4 MODAL (resonators); OFF bypasses it.")
def dst(slot, ch, cadre):
    fr, en, _ = CH[ch]
    lead_fr = "Placée après le mélange ; au choix : " if ch == "gl" else "Au choix : "
    lead_en = "Placed after the mix; choose a " if ch == "gl" else "Choose a "
    add(f"dst.{slot}.type", cadre, "DST TYPE", MC, f"destruction de la {fr}",
        f"{lead_fr}repli d'onde, réduction d'échantillonnage, destruction des transitoires, modulation en anneau… ; OFF la coupe.",
        f"{en} destruction",
        f"{lead_en}wavefolder, crusher, transient destroyer, ring modulator…; OFF bypasses it.")
    add(f"dst.{slot}.mix", cadre, "DST MIX", NX, f"dosage de la destruction de la {fr}",
        "Mélange le son direct et le son détruit : 0 = son direct, 1 = effet seul.",
        f"{en} destruction mix",
        "Blends the dry and the destroyed sound: 0 = dry, 1 = effect only.")
    add(f"dst.{slot}.out", cadre, "DST GAIN", NX, f"volume après la destruction de la {fr}",
        "Rattrape le niveau, de -24 à +24 dB, pour comparer à volume égal.",
        f"{en} destruction output",
        "Makes up the level, from -24 to +24 dB, to compare at equal volume.")

FILT_ROW = "Rangée des filtres (sous le MONITOR)"
filt("wt", C1, FILT_ROW, "WT FILTER TYPE")
dst("wt1", "wt", C1)

C2 = "SYMBIOTIC CORE"
add("cross.fwd", C2, "WT→FM", NX, "modulation de la table d'ondes vers le FM",
    "Force des liaisons directes de la table d'ondes vers les opérateurs (WT → OP), multipliée par CROSS LVL.",
    "wavetable-to-FM modulation",
    "Strength of the direct links from the wavetable to the operators (WT → OP), multiplied by CROSS LVL.")
add("cross.rev", C2, "FM→WT", NX, "modulation du FM vers la table d'ondes",
    "Force des liaisons directes des opérateurs vers la table d'ondes (OP → WT), multipliée par CROSS LVL.",
    "FM-to-wavetable modulation",
    "Strength of the direct links from the operators to the wavetable (OP → WT), multiplied by CROSS LVL.")
add("cross.master", C2, "CROSS LVL", NX, "niveau général du CROSS",
    "Niveau général des liaisons directes WT → FM et FM → WT ; à 0, elles sont coupées.",
    "cross-modulation master",
    "Overall level of the direct WT → FM and FM → WT links; at 0 they are off.")

C3 = "FM // NETWORK · TONE"
# FM INDEX et FM FEEDBACK de PERFORMANCE : la route interne principale vers une porteuse et son auto-boucle (choisies
# selon la topologie) ; une bulle par profondeur FM (12 liaisons et 4 rétroactions), même texte partout
for a in range(1, 5):
    for b in range(1, 5):
        if a == b:
            add(f"fm.op{a}_op{a}.depth", C3, "FM FEEDBACK", NX, f"rétroaction de OP{a}",
                f"Force avec laquelle OP{a} se module lui-même, de 0 à 8 rad : un peu ajoute des harmoniques, beaucoup rend le son bruité{SANS_FR}.",
                f"OP{a} feedback",
                f"How strongly OP{a} modulates itself, from 0 to 8 rad: a little adds harmonics, a lot makes the sound noisy{SANS_EN}.")
        else:
            add(f"fm.op{a}_op{b}.depth", C3, "FM INDEX", NX, f"modulation de OP{b} par OP{a}",
                f"Force avec laquelle OP{a} module OP{b}, de 0 à 8 rad : plus haut, plus d'harmoniques et un son plus brillant{SANS_FR}.",
                f"OP{a} → OP{b} modulation",
                f"How strongly OP{a} modulates OP{b}, from 0 to 8 rad: higher gives more harmonics and a brighter sound{SANS_EN}.")
add("fm.char_master", C3, "FM CHAR", NX, "grain numérique général du FM",
    "Dose le grain numérique de chaque opérateur (son CHAR, réglé dans SOUND DESIGN) ; à 0, les opérateurs restent purs.",
    "FM digital grit master",
    "Scales each operator's digital grit (its CHAR, set in SOUND DESIGN); at 0 the operators stay clean.")
add("fm.fb_mode", C3, "FB RESET", MC, "départ de la rétroaction FM",
    "CONTINUOUS : la rétroaction FM continue d'une note à l'autre ; NOTE RESET : elle repart de zéro à chaque note, pour des attaques identiques.",
    "FM feedback start",
    "CONTINUOUS: FM feedback carries on from one note to the next; NOTE RESET: it restarts from zero at each note, for identical attacks.")
filt("fm", C3, FILT_ROW, "FM FILTER TYPE")
dst("fm1", "fm", C3)

C4 = "FM // OPERATORS 1-4"
for n in range(1, 5):
    add(f"op{n}.ratio", C4, f"OP{n} RATIO", NX, f"rapport de fréquence de l'opérateur {n}",
        f"Fréquence de l'opérateur {n} par rapport à la note jouée, quand TUNING est sur RATIO : 1.00 = même hauteur, 2.00 = une octave au-dessus.",
        f"operator {n} frequency ratio",
        f"Frequency of operator {n} relative to the played note when TUNING is RATIO: 1.00 = same pitch, 2.00 = one octave up.")
    add(f"op{n}.fine", C4, f"OP{n} FINE", NX, f"accord fin de l'opérateur {n}",
        f"Désaccorde finement l'opérateur {n}, de -100 à +100 cents.",
        f"operator {n} fine tuning",
        f"Fine-tunes operator {n} from -100 to +100 cents.")
    add(f"op{n}.level", C4, f"OP{n} LVL", NX, f"volume de l'opérateur {n}",
        f"Ce qu'on entend de l'opérateur {n}, de 0 à 1, sans changer la force avec laquelle il module les autres.",
        f"operator {n} level",
        f"How much of operator {n} you hear, from 0 to 1, without changing how strongly it modulates the others.")

C5 = "LFO 1-4"
for n in range(1, 5):
    add(f"lfo{n}.shape", C5, f"L{n} SHAPE", MC, f"forme du LFO {n}",
        "Au choix : sinus, triangle, rampes, carré, aléatoire tenu ou lissé, ou forme dessinée (CUSTOM, dans SOUND DESIGN).",
        f"LFO {n} shape",
        "Choose sine, triangle, ramps, square, held or smooth random, or a drawn shape (CUSTOM, in SOUND DESIGN).")
    add(f"lfo{n}.rate", C5, f"L{n} RATE", NX, f"vitesse du LFO {n}",
        f"Vitesse du cycle du LFO {n}, de 0,01 Hz à 1 kHz. Avec SYNC, c'est DIV qui la règle, en valeurs de note au tempo de l'hôte.",
        f"LFO {n} speed",
        f"Speed of the LFO {n} cycle, from 0.01 Hz to 1 kHz. With SYNC on, DIV sets the speed in note values at the host tempo.")
    add(f"lfo{n}.phase", C5, f"L{n} PHASE", NX, f"décalage du LFO {n}",
        f"Décale le cycle du LFO {n}, de 0 à 1 cycle (0.25 = un quart) ; avec RETRIG sur NOTE, chaque note part de ce point.",
        f"LFO {n} phase offset",
        f"Shifts the LFO {n} cycle, from 0 to 1 cycle (0.25 = a quarter); with RETRIG on NOTE, each note starts from this point.")

C6 = "MOVEMENT · GLOBAL DISTORTION 1"
add("rnd.hold.rate", C6, "S&H RATE", NX, "vitesse de l'aléatoire tenu",
    "Nombre de nouvelles valeurs tirées au hasard par seconde, de 0,01 à 100 Hz ; n'agit que sur les réglages reliés à cette source.",
    "held random rate",
    "How many new random values are drawn per second, from 0.01 to 100 Hz; only affects controls linked to this source.")
add("rnd.smooth.rate", C6, "SMOOTH", NX, "vitesse de l'aléatoire lissé",
    "Vitesse à laquelle la source aléatoire glisse d'une valeur à la suivante, de 0,01 à 100 Hz ; n'agit que sur les réglages reliés à cette source.",
    "smooth random rate",
    "How fast the random source glides from one value to the next, from 0.01 to 100 Hz; only affects controls linked to this source.")
add("chaos.rate", C6, "CHAOS", NX, "vitesse de la source chaotique",
    "Vitesse d'un mouvement chaotique, imprévisible sans être un bruit, de 0,01 à 100 Hz ; n'agit que sur les réglages reliés à cette source.",
    "chaos source speed",
    "Speed of a chaotic motion, unpredictable but not noise, from 0.01 to 100 Hz; only affects controls linked to this source.")
dst("gl1", "gl", C6)

C7 = "AMP ENVELOPE"
add("amp.delay", C7, "DELAY", NX, "délai de l'enveloppe de volume",
    "Attente avant que le son ne monte, de 0 à 5 s après le début de la note.",
    "amp envelope delay",
    "Wait before the sound starts rising, from 0 to 5 s after the note starts.")
add("amp.attack", C7, "ATTACK", NX, "attaque de l'enveloppe de volume",
    "Temps de montée du volume au début de chaque note, de 0 à 5 s.",
    "amp envelope attack",
    "How long the volume takes to rise at the start of each note, from 0 to 5 s.")
add("amp.hold", C7, "HOLD", NX, "maintien de l'enveloppe de volume",
    "Temps pendant lequel le volume reste au maximum après l'attaque, de 0 à 5 s.",
    "amp envelope hold",
    "How long the volume stays at its peak after the attack, from 0 to 5 s.")
add("amp.decay", C7, "DECAY", NX, "déclin de l'enveloppe de volume",
    "Temps de descente du maximum vers le niveau SUSTAIN, de 1 ms à 5 s.",
    "amp envelope decay",
    "Time to fall from the peak to the SUSTAIN level, from 1 ms to 5 s.")
add("amp.sustain", C7, "SUSTAIN", NX, "niveau tenu de l'enveloppe de volume",
    "Volume gardé tant que la note est tenue, de 0 à 1.",
    "amp envelope sustain",
    "Volume kept while the note is held, from 0 to 1.")
add("amp.release", C7, "RELEASE", NX, "relâchement de l'enveloppe de volume",
    "Temps d'extinction du son après le relâchement de la note, de 1 ms à 10 s.",
    "amp envelope release",
    "How long the sound takes to fade after the note is released, from 1 ms to 10 s.")
add("amp.curve", C7, "CURVE", MC, "courbe de l'enveloppe de volume",
    "LIN : montées et descentes en ligne droite ; EXP : courbes exponentielles, plus naturelles à l'oreille.",
    "amp envelope curve",
    "LIN: straight rises and falls; EXP: exponential curves, more natural to the ear.")

C8 = "GLOBAL FILTER"
filt("gl", C8, FILT_ROW, "GLOBAL FILTER TYPE")

C9 = "MACROS"
for n in range(1, 5):
    add(f"macro{n}", C9, f"Macro {n}", NX, "bouton de macro",
        "Pilote tous les réglages qui lui sont reliés ; pour en relier un, glisser la poignée de la macro sur ce bouton.",
        "macro knob",
        "Drives every control linked to it; to link one, drag the macro's handle onto that knob.")

add("perf.balance", "BALANCE", "BALANCE", NX, "équilibre table d'ondes / FM",
    "Au centre, le mélange réglé ; à gauche, la table d'ondes seule ; à droite, le FM seul ; ne touche ni la modulation ni les liaisons.",
    "wavetable / FM balance",
    "Centre keeps the set mix; left, wavetable only; right, FM only; does not affect modulation or links.")
add("out.gain", "OUTPUT", "OUT GAIN", NX, "volume de sortie",
    "Niveau final du plugin, de -48 à +6 dB.",
    "output volume",
    "Final plugin level, from -48 to +6 dB.")

# éléments sans paramètre (références de l'interface)
add("ui.perf.xy", C1, "XY", "PAVÉ XY", "position X et Y dans la table d'ondes",
    "Cliquer ou tirer pour placer X et Y d'un seul geste ; le cercle montre le réglage, le point la position jouée.",
    "wavetable position X and Y",
    "Click or drag to set X and Y in one gesture; the circle shows the setting, the dot the position being played.")
add("ui.perf.fdbk_ghost", C3, "FM FDBK", "CASE INACTIVE", "rétroaction de la porteuse",
    "La porteuse n'a pas de boucle de rétroaction : relier cet opérateur à lui-même dans le réseau pour en créer une.",
    "carrier feedback",
    "The carrier has no feedback loop: link that operator to itself in the network to create one.")
add("ui.perf.macro_name", C9, "Macro 1…4 (nom)", "NOM DE MACRO", "nom de la macro",
    "Double-cliquer pour la renommer ; le nom est enregistré avec le preset.",
    "macro name",
    "Double-click to rename it; the name is saved with the preset.")
add("ui.perf.macro_grip", C9, "poignée de la macro", "POIGNÉE", "poignée de la macro",
    "À glisser sur un bouton pour que la macro le pilote.",
    "macro handle",
    "Drag it onto a knob so the macro drives it.")


# ======================================================================================== SOUND DESIGN › ENGINES
# Nouveaux réglages de la page seulement : X, Y, Z, LVL, COARSE, FINE, CHAR de la table d'ondes, LVL, RATIO et FINE des
# opérateurs, les 16 profondeurs de la matrice (« 1→2 »…), CHAR M et FB RESET gardent leur texte de PERFORMANCE.
# Comportements lus dans le moteur (source/engine/Engine.cpp, source/dsp/WtBank.cpp, source/dsp/ZSpectral.h) :
#   bords : CLAMP borne la position, WRAP reprend à l'autre bout (fondu dernière -> première), MIRROR réfléchit ;
#   morphing : STEP = forme la plus proche sans fondu, SPECTRAL = amplitudes interpolées, phases moyennées ;
#   CLEAN = lecture limitée en bande selon la hauteur (niveaux), RAW = niveau plein (repliement) ; CUBIC = Hermite ;
#   PH MODE : RETRIG repart de 0, FIXED de PHASE, RAND au hasard, à chaque note déclenchée (pas en note liée) ;
#   SYNC HARD : phase relancée à chaque cycle de la source (fondu court) ; SOFT : sens de lecture inversé ; INT = note ;
#   profils CHAR : phase en 2048 -> 8 marches, 16 -> 2 bits, maintien de 1 à 64 échantillons ;
#   Z : profondeur effective = DEPTH x courbe(Z) ; courbes x, x², 1-(1-x)², lissage S ; ordre A>B / B>A appliqué entre
#   transformations d'un même stade seulement (harmoniques, lecture, repli : écran EFFECTIVE Z ORDER) ;
#   SHAPE : pente (TILT, neutre vers -0,33), période 2 à 8 rangs (MASK), centre du rang 1 au rang 128 (FOCUS), décalage
#   de -8 à +16 rangs (SHIFT), motif (SCATTER) ; sans effet sur FOLD, WARP, MUTATION ;
#   KEEP F0 : fondamentale restituée après les transformations d'harmoniques ; MUTATION sans dérive de hauteur ;
#   GAIN CMP : rapport des énergies (50 ms), gain borné de x0,25 à x4 (±12 dB) ;
#   opérateurs : fréquence = (FIXED ou note x RATIO) x transposition (COARSE, FINE) + OFFSET ; ENABLE OFF : ni son ni
#   modulation ; MUTE : sortie audio seule ; PAN : sortie audio seule ; AC : passe-haut 5 Hz sur la sortie de modulation ;
#   MOD : PM, LIN FM (fréquence bornée à 0), TZFM (traverse 0), EXP FM (octaves) ; SYNC WT : phase relancée au cycle WT ;
#   CHAR : phase en marches, x CHAR M ; WAVE WT : banque commune, XY lent, sans Z.
PAGE = "SOUND DESIGN / ENGINES"
W = "WAVETABLE"
EB = "Sélecteur compact (banque)"

W2 = f"{W} › Pitch and playback"
add("wt.interp", W2, "INTERP", MC, "interpolation de la table d'ondes",
    "Façon de lire la forme d'onde entre deux points mémorisés : LIN en ligne droite, CUBIC en courbe, un peu plus lisse.",
    "wavetable interpolation",
    "How the waveform is read between two stored points: LIN in a straight line, CUBIC along a curve, slightly smoother.")
add("wt.render", W2, "RENDER", MC, "rendu de la table d'ondes",
    "CLEAN limite les harmoniques à ce que la note jouée permet, sans repliement ; RAW lit la forme entière, plus brute, avec du repliement (aliasing) dans l'aigu.",
    "wavetable rendering",
    "CLEAN limits the harmonics to what the played note allows, with no aliasing; RAW reads the full waveform, rawer, with aliasing in the high range.")

W3 = f"{W} › Bounds and morphing"
for ax in ("x", "y"):
    AX = ax.upper()
    rang_fr = " ; sans effet si la banque n'a qu'une rangée" if ax == "y" else ""
    rang_en = "; no effect if the bank has a single row" if ax == "y" else ""
    add(f"wt.{ax}_bound", W3, f"{AX} BOUND", MC, f"bord {AX} de la table d'ondes",
        f"Ce qui se passe quand {AX}, avec sa modulation, dépasse le bout de la banque : CLAMP reste sur la dernière forme, WRAP repart de l'autre bout, MIRROR revient en arrière{rang_fr}.",
        f"wavetable {AX} edge",
        f"What happens when {AX}, with its modulation, goes past the end of the bank: CLAMP stays on the last waveform, WRAP starts again from the other end, MIRROR comes back{rang_en}.")
for ax in ("x", "y"):
    AX = ax.upper()
    rang_fr = " ; sans effet si la banque n'a qu'une rangée" if ax == "y" else ""
    rang_en = "; no effect if the bank has a single row" if ax == "y" else ""
    add(f"wt.{ax}_morph", W3, f"{AX} MORPH", MC, f"morphing {AX} de la table d'ondes",
        f"Passage d'une forme d'onde à la voisine quand {AX} avance : LIN les fond, STEP saute sans fondu, SPECTRAL mélange leurs harmoniques plutôt que leurs formes{rang_fr}.",
        f"wavetable {AX} morphing",
        f"How one waveform turns into the next as {AX} moves: LIN crossfades them, STEP jumps with no fade, SPECTRAL blends their harmonics rather than their shapes{rang_en}.")

W4 = f"{W} › Phase and sync"
add("wt.phase_mode", W4, "PH MODE", MC, "départ de la table d'ondes à chaque note",
    "Où la table d'ondes reprend son cycle à chaque note déclenchée : FREE continue sans repartir, RETRIG repart du début (attaques identiques), FIXED repart du point PHASE, RAND d'un point au hasard.",
    "wavetable phase start",
    "Where the wavetable picks up its cycle at each triggered note: FREE carries on, RETRIG restarts from the beginning (identical attacks), FIXED restarts from the PHASE point, RAND from a random point.")
add("wt.phase", W4, "PHASE", NX, "point de départ de la table d'ondes",
    "Point du cycle d'où la table d'ondes repart à chaque note quand PH MODE est sur FIXED, de 0 à 1 cycle (0.25 = un quart) ; sans effet dans les autres modes.",
    "wavetable start point",
    "Point of the cycle the wavetable restarts from at each note when PH MODE is FIXED, from 0 to 1 cycle (0.25 = a quarter); no effect in the other modes.")
add("wt.sync", W4, "SYNC", MC, "synchro de la table d'ondes",
    "HARD relance le cycle de la table d'ondes à chaque cycle de la source choisie par SRC, le son « déchiré » typique quand elle est accordée plus haut ; SOFT inverse seulement son sens de lecture, plus doux ; OFF : libre.",
    "wavetable sync",
    "HARD restarts the wavetable cycle at each cycle of the source chosen with SRC, the classic torn sound when it is tuned higher; SOFT only reverses its reading direction, gentler; OFF: free-running.")
add("wt.sync_src", W4, "SRC", MC, "source de la synchro",
    "Oscillation qui commande SYNC : INT suit la note jouée, OP1 à OP4 le cycle de l'opérateur choisi ; sans effet quand SYNC est sur OFF.",
    "sync source",
    "Oscillation that drives SYNC: INT follows the played note, OP1 to OP4 the cycle of the chosen operator; no effect when SYNC is OFF.")

W5 = f"{W} › Character and Z"
add("wt.char_mode", W5, "PROFILE", MC, "type de grain de la table d'ondes",
    "Grain dosé par CHAR (WT CHAR sur PERFORMANCE) : PH QUANT lit l'onde en marches d'escalier, BIT RED réduit le nombre de bits (son granuleux), S&H baisse la fréquence d'échantillonnage (son métallique, repliement).",
    "wavetable grit type",
    "Grit set by CHAR (WT CHAR on PERFORMANCE): PH QUANT reads the wave in stair steps, BIT RED lowers the bit depth (grainy sound), S&H lowers the sample rate (metallic sound, aliasing).")
add("wt.z_order", W5, "ORDER", MC, "ordre des transformations Z",
    "A>B applique ZA puis ZB, B>A l'inverse, mais seulement quand les deux agissent au même stade (harmoniques, lecture ou repli) ; sinon l'ordre est fixe, comme le montre l'écran EFFECTIVE Z ORDER sous les opérateurs.",
    "Z transform order",
    "A>B applies ZA then ZB, B>A the reverse, but only when both act at the same stage (harmonics, reading or folding); otherwise the order is fixed, as the EFFECTIVE Z ORDER display under the operators shows.")
add("wt.z_fund", W5, "KEEP F0", MC, "fondamentale préservée",
    "ON : TILT, MASK, FOCUS, SHIFT et SCATTER laissent la fondamentale intacte, et SPECTRAL MUTATION garde la hauteur ; OFF : la fondamentale peut faiblir ou changer, et la hauteur dériver avec SPECTRAL MUTATION.",
    "keep fundamental",
    "ON: TILT, MASK, FOCUS, SHIFT and SCATTER leave the fundamental untouched, and SPECTRAL MUTATION keeps the pitch; OFF: the fundamental can weaken or change, and the pitch can drift with SPECTRAL MUTATION.")
add("wt.z_gain", W5, "GAIN CMP", MC, "compensation de volume des transformations Z",
    "ON : corrige le volume quand les transformations Z le font monter ou baisser (correction limitée à ±12 dB) ; OFF : le volume suit la transformation.",
    "Z gain compensation",
    "ON: corrects the volume when the Z transforms raise or lower it (correction limited to ±12 dB); OFF: the volume follows the transform.")

for z in ("a", "b"):
    Z = z.upper()
    WZ = f"{W} › Z{Z} transform"
    add(f"wt.z{z}.type", WZ, "TYPE", MC, f"transformation Z{Z}",
        "Dosée par Z et DEPTH : FOLD replie l'onde, WARP tord sa lecture, MUTATION la fait errer, SCATTER brouille ses phases ; TILT, MASK, FOCUS et SHIFT inclinent, creusent, concentrent ou décalent son spectre.",
        f"Z{Z} transform",
        "Set by Z and DEPTH: FOLD folds the wave, WARP bends how it is read, MUTATION makes it wander, SCATTER scrambles its phases; TILT, MASK, FOCUS and SHIFT tilt, hollow out, focus or shift its spectrum.")
    add(f"wt.z{z}.depth", WZ, "DEPTH", NX, f"profondeur de la transformation Z{Z}",
        f"Part de la transformation Z{Z} atteinte quand Z est au maximum, de 0 à 1 ; CURVE règle comment elle monte avec Z.",
        f"Z{Z} transform depth",
        f"How much of the Z{Z} transform is reached when Z is at maximum, from 0 to 1; CURVE sets how it builds up with Z.")
    add(f"wt.z{z}.curve", WZ, "CURVE", MC, f"courbe de la transformation Z{Z}",
        f"Comment Z{Z} monte quand Z avance : LIN régulièrement, EXP lentement puis vite, LOG vite puis lentement, S-CURVE en douceur aux deux bouts.",
        f"Z{Z} transform curve",
        f"How Z{Z} builds up as Z rises: LIN evenly, EXP slowly then fast, LOG fast then slowly, S-CURVE gently at both ends.")
    add(f"wt.z{z}.shape", WZ, "SHAPE", NX, f"nuance de la transformation Z{Z}",
        "De -1 à +1 : pente de TILT (à gauche plus sombre), écart des creux de MASK, harmonique mise en avant par FOCUS, sens et taille du décalage de SHIFT, motif de SCATTER ; sans effet sur les autres types.",
        f"Z{Z} transform shape",
        "From -1 to +1: slope of TILT (left is darker), spacing of the MASK notches, harmonic highlighted by FOCUS, direction and size of the SHIFT, SCATTER pattern; no effect on the other types.")

F = "FM / PM"
for n in range(1, 5):
    FO = f"{F} › OP{n}"
    add(f"op{n}.tune", FO, "TUNING", MC, f"mode d'accord de l'opérateur {n}",
        f"RATIO : l'opérateur {n} suit la note jouée, multipliée par RATIO ; FIXED : il garde la fréquence FIXED, quelle que soit la note.",
        f"operator {n} tuning mode",
        f"RATIO: operator {n} follows the played note, multiplied by RATIO; FIXED: it keeps the FIXED frequency whatever the note.")
    add(f"op{n}.coarse", FO, "COARSE", NX, f"accord de l'opérateur {n}",
        f"Transpose l'opérateur {n} de -48 à +48 demi-tons, en RATIO comme en FIXED.",
        f"operator {n} tuning",
        f"Transposes operator {n} from -48 to +48 semitones, in RATIO as in FIXED.")
    add(f"op{n}.fixed", FO, "FIXED", NX, f"fréquence fixe de l'opérateur {n}",
        f"Fréquence de l'opérateur {n} quand TUNING est sur FIXED, de 0,01 Hz à 20 kHz : très basse, il agit comme un LFO sur ce qu'il module.",
        f"operator {n} fixed frequency",
        f"Frequency of operator {n} when TUNING is FIXED, from 0.01 Hz to 20 kHz: very low, it acts like an LFO on what it modulates.")
    add(f"op{n}.offset", FO, "OFFSET", NX, f"décalage en hertz de l'opérateur {n}",
        f"Ajoute de -2000 à +2000 Hz à la fréquence de l'opérateur {n}, le même écart sur tout le clavier : battements et sons inharmoniques.",
        f"operator {n} frequency offset",
        f"Adds -2000 to +2000 Hz to the frequency of operator {n}, the same shift across the whole keyboard: beating and inharmonic tones.")
    add(f"op{n}.wave", FO, "WAVE", MC, f"forme d'onde de l'opérateur {n}",
        "SINE pour le FM classique ; TRI, SAW, PULSE, FOLD SINE, ASYM, PHASE DIST et HARM, plus riches en harmoniques ; WT lit la banque de la table d'ondes, à la position WT X et WT Y.",
        f"operator {n} waveform",
        "SINE for classic FM; TRI, SAW, PULSE, FOLD SINE, ASYM, PHASE DIST and HARM, richer in harmonics; WT reads the wavetable bank at the WT X and WT Y position.")
    add(f"op{n}.char", FO, "CHAR", NX, f"grain numérique de l'opérateur {n}",
        f"Lit l'onde de l'opérateur {n} en marches d'escalier, de plus en plus grossières ; multiplié par CHAR M (FM CHAR sur PERFORMANCE).",
        f"operator {n} digital grit",
        f"Reads the wave of operator {n} in stair steps that get coarser; scaled by CHAR M (FM CHAR on PERFORMANCE).")
    add(f"op{n}.wt_x", FO, "WT X", NX, f"position X de l'opérateur {n} dans la table d'ondes",
        "Position X dans la banque de la table d'ondes quand WAVE est sur WT, sans les transformations Z ; sans effet avec les autres formes.",
        f"operator {n} wavetable position X",
        "X position in the wavetable bank when WAVE is WT, without the Z transforms; no effect with the other waveforms.")
    add(f"op{n}.wt_y", FO, "WT Y", NX, f"position Y de l'opérateur {n} dans la table d'ondes",
        "Position Y dans la banque de la table d'ondes quand WAVE est sur WT, sans les transformations Z ; sans effet avec les autres formes ni sur une banque d'une seule rangée.",
        f"operator {n} wavetable position Y",
        "Y position in the wavetable bank when WAVE is WT, without the Z transforms; no effect with the other waveforms or on a single-row bank.")
    add(f"op{n}.pan", FO, "PAN", NX, f"panoramique de l'opérateur {n}",
        f"Place l'opérateur {n} dans l'image stéréo, de -1 (gauche) à +1 (droite), sans changer sa modulation.",
        f"operator {n} pan",
        f"Places operator {n} in the stereo image, from -1 (left) to +1 (right), without changing its modulation.")
    add(f"op{n}.mode", FO, "MOD", MC, f"type de modulation de l'opérateur {n}",
        f"Effet de la modulation reçue par l'opérateur {n} : PM, le FM classique, garde la hauteur ; LIN FM pousse la fréquence et peut désaccorder ; TZFM passe par zéro, plus stable ; EXP FM agit en octaves, comme un vibrato.",
        f"operator {n} modulation type",
        f"How the incoming modulation acts on operator {n}: PM, classic FM, keeps the pitch; LIN FM pushes the frequency and can detune; TZFM goes through zero, steadier; EXP FM works in octaves, like a vibrato.")
    add(f"op{n}.ac", FO, "COUPL.", MC, f"couplage de la modulation de l'opérateur {n}",
        f"Modulation que l'opérateur {n} envoie aux autres : DC telle quelle ; AC sans sa part continue ni très lente (sous 5 Hz), pour ne pas désaccorder ceux qu'il module.",
        f"operator {n} modulation coupling",
        f"Modulation that operator {n} sends to the others: DC as is; AC without its constant or very slow part (below 5 Hz), so it does not detune the ones it modulates.")
    add(f"op{n}.phase_mode", FO, "PH MODE", MC, f"départ de l'opérateur {n} à chaque note",
        f"Où l'opérateur {n} reprend son cycle à chaque note déclenchée : FREE continue sans repartir, RETRIG repart du début (attaques identiques), RAND d'un point au hasard.",
        f"operator {n} phase start",
        f"Where operator {n} picks up its cycle at each triggered note: FREE carries on, RETRIG restarts from the beginning (identical attacks), RAND from a random point.")
    add(f"op{n}.sync", FO, "SYNC", MC, f"synchro de l'opérateur {n}",
        f"WT : l'opérateur {n} repart du début de son cycle à chaque cycle de la table d'ondes, le son « déchiré » de la synchro dure ; OFF : libre.",
        f"operator {n} sync",
        f"WT: operator {n} restarts its cycle at each wavetable cycle, the torn sound of hard sync; OFF: free-running.")
    add(f"op{n}.mute", FO, "MUTE", MC, f"silence de l'opérateur {n}",
        f"ON : l'opérateur {n} ne s'entend plus, mais il continue de moduler les autres.",
        f"operator {n} mute",
        f"ON: operator {n} is no longer heard, but it keeps modulating the others.")
    add(f"op{n}.enable", FO, "ENABLE", MC, f"mise en service de l'opérateur {n}",
        f"OFF : l'opérateur {n} s'arrête complètement, sans son ni modulation.",
        f"operator {n} on/off",
        f"OFF: operator {n} stops completely, with no sound and no modulation.")

# éléments sans paramètre de la page (listes de JUCE : clic = liste, flèches = élément précédent / suivant appliqué)
add("ui.sd.bank", f"{W} (en haut)", "(nom de la banque)", "LISTE", "banque de la table d'ondes",
    "Choisit la banque de formes d'onde lue par la table d'ondes et par les opérateurs dont WAVE est sur WT ; elle est enregistrée avec le preset, et les banques d'usine ne se modifient pas.",
    "wavetable bank",
    "Picks the bank of waveforms read by the wavetable and by the operators whose WAVE is WT; it is saved with the preset, and factory banks cannot be edited.")
add("ui.sd.topology", f"{F} (en haut)", "TOPOLOGY…", "LISTE (action)", "topologie FM toute faite",
    "Remplace les liaisons entre opérateurs par un schéma tout fait (Cascade, Diamond, Parallel…) ; les liaisons avec la table d'ondes restent, et UNDO revient en arrière.",
    "FM topology preset",
    "Replaces the links between operators with a ready-made layout (Cascade, Diamond, Parallel…); links with the wavetable stay, and UNDO reverts it.")


# ======================================================================================== SOUND DESIGN › CROSS
# Nouveaux réglages de la page ; CROSS LVL, WT→FM et FM→WT gardent leur texte de PERFORMANCE. Lu dans le moteur
# (source/engine/Engine.cpp, source/core/Topology.cpp) : WT → OPn = liaisons « avant » (x WT→FM x CROSS LVL, coupées
# par DIR = REV) ; OPn et BUS → ports de la table d'ondes (phase, FREQ, X, Y, Z, LEVEL, CHAR) = liaisons « arrière »
# (x FM→WT x CROSS LVL, coupées par DIR = FWD) ; une profondeur n'agit que si sa liaison existe (arête du réseau) ;
# X, Y, Z, LEVEL, CHAR : la modulation s'ajoute au réglage (bornée) ; FREQ : LIN FM (bornée à 0), TZFM, EXP FM (octaves,
# bornée à ±4) ; bus = somme des sorties de modulation des opérateurs pondérées par OPn W, NORM divise par la somme des
# |poids| quand elle dépasse 1 ; CROSS AUDIO après les chaînes WT et FM, avant la chaîne globale : MIX = somme, XFADE
# (0 = WT seule, 0.5 = les deux, 1 = FM seul), RING = mélange vers produit x2, AM = volume de l'un modulé par l'autre
# (AMOUNT 0 = simple somme) ; CROSS RESET purge les historiques des liaisons CROSS, phases, rétroaction FM interne,
# effets et Drone gardés.
PAGE = "SOUND DESIGN / CROSS"
SANS_FR2 = " ; sans effet tant que la liaison n'existe pas dans le réseau"
CR = "CROSS"
CD = f"{CR} › Direct"
add("cross.dir", CD, "DIR", MC, "sens du CROSS",
    "BOTH : les liaisons CROSS agissent dans les deux sens ; FWD : seulement de la table d'ondes vers le FM ; REV : seulement du FM vers la table d'ondes.",
    "cross-modulation direction",
    "BOTH: CROSS links act both ways; FWD: only from the wavetable to the FM; REV: only from the FM to the wavetable.")
CF = f"{CR} › WT → FM operators"
for n in range(1, 5):
    add(f"cross.wt_op{n}.depth", CF, f"WT→OP{n}", NX, f"modulation de l'opérateur {n} par la table d'ondes",
        f"Force avec laquelle la table d'ondes module l'opérateur {n}, de 0 à 8 rad, selon son MOD ; dosée par WT→FM et CROSS LVL{SANS_FR2}.",
        f"wavetable-to-operator {n} modulation",
        f"How strongly the wavetable modulates operator {n}, from 0 to 8 rad, according to its MOD; scaled by WT→FM and CROSS LVL{SANS_EN}.")
CB = f"{CR} › Operator bus to WT"
for n in range(1, 5):
    add(f"cross.bus.w{n}", CB, f"OP{n} W", NX, f"part de l'opérateur {n} dans le bus",
        f"Part de l'opérateur {n} dans le bus des opérateurs, de -1 à +1 (négatif : inversée) ; le bus module la table d'ondes par la rangée BUS du tableau.",
        f"operator {n} bus weight",
        f"Share of operator {n} in the operator bus, from -1 to +1 (negative: inverted); the bus modulates the wavetable through the BUS row of the table.")
add("cross.bus.mode", CB, "BUS MODE", MC, "mode du bus des opérateurs",
    "RAW additionne les opérateurs selon OP1 W à OP4 W ; NORM réduit la somme pour qu'elle ne dépasse jamais un opérateur seul.",
    "operator bus mode",
    "RAW adds the operators according to OP1 W to OP4 W; NORM scales the sum down so it never exceeds a single operator.")
CA = f"{CR} › CROSS AUDIO"
add("cross.audio.mode", CA, "MODE", MC, "mélange audio de la table d'ondes et du FM",
    "Réunit les deux sons avant la chaîne globale : MIX les additionne, XFADE passe de l'un à l'autre, RING les multiplie (son de cloche), AM fait moduler le volume de l'un par l'autre.",
    "wavetable and FM audio blend",
    "Joins the two sounds before the global chain: MIX adds them, XFADE fades from one to the other, RING multiplies them (bell-like tones), AM lets one modulate the other's volume.")
add("cross.audio.amount", CA, "AMOUNT", NX, "dosage du mélange audio",
    "XFADE : 0 = table d'ondes seule, 0.5 = les deux, 1 = FM seul ; RING et AM : de 0 (simple mélange) à 1 (effet entier) ; sans effet en MIX.",
    "audio blend amount",
    "XFADE: 0 = wavetable only, 0.5 = both, 1 = FM only; RING and AM: from 0 (plain mix) to 1 (full effect); no effect in MIX.")
add("cross.audio.am_dir", CA, "AM DIR", MC, "sens de la modulation d'amplitude",
    "En mode AM : WT→FM, la table d'ondes module le volume du FM ; FM→WT, l'inverse ; sans effet dans les autres modes.",
    "AM direction",
    "In AM mode: WT→FM, the wavetable modulates the FM's volume; FM→WT, the reverse; no effect in the other modes.")
CT = f"{CR} › tableau FM → WT (rangée : source, colonne : destination)"
SRC = [(f"op{n}", f"OP{n}", f"l'opérateur {n}", f"L'opérateur {n}", f"operator {n}", f"Operator {n}") for n in range(1, 5)]
SRC.append(("bus", "BUS", "le bus", "Le bus", "the bus", "The bus"))
for key, lab, fr, Fr, en, En in SRC:
    add(f"cross.{key}_wt.depth", CT, f"{lab}→WT", NX, f"modulation de phase de la table d'ondes par {fr}",
        f"Force avec laquelle {fr} module la phase de la table d'ondes, de 0 à 8 rad : plus haut, plus d'harmoniques ; dosée par FM→WT et CROSS LVL{SANS_FR2}.",
        f"wavetable phase modulation by {en}",
        f"How strongly {en} modulates the phase of the wavetable, from 0 to 8 rad: higher gives more harmonics; scaled by FM→WT and CROSS LVL{SANS_EN}.")
    add(f"cross.{key}_wt_freq.depth", CT, f"{lab}→FREQ", NX, f"modulation de fréquence de la table d'ondes par {fr}",
        f"Force avec laquelle {fr} fait varier la fréquence de la table d'ondes, de 0 à 8, de la façon choisie par FREQ MODE ; dosée par FM→WT et CROSS LVL{SANS_FR2}.",
        f"wavetable frequency modulation by {en}",
        f"How strongly {en} varies the wavetable frequency, from 0 to 8, in the way set by FREQ MODE; scaled by FM→WT and CROSS LVL{SANS_EN}.")
    for port, PORT, quoi_fr, quoi_en in (("x", "X", "la position X de la table d'ondes", "the wavetable X position"),
                                         ("y", "Y", "la position Y de la table d'ondes", "the wavetable Y position"),
                                         ("z", "Z", "l'intensité des transformations Z", "the amount of the Z transforms"),
                                         ("level", "LEVEL", "le volume de la table d'ondes", "the wavetable volume"),
                                         ("char", "CHAR", "le grain numérique de la table d'ondes", "the wavetable digital grit")):
        nom_fr = {"x": "de la position X", "y": "de la position Y", "z": "des transformations Z", "level": "du volume de la table d'ondes",
                  "char": "du grain de la table d'ondes"}[port]
        nom_en = {"x": "X position", "y": "Y position", "z": "Z transform", "level": "wavetable volume", "char": "wavetable grit"}[port]
        bout_fr = " (1 = toute la banque)" if port in ("x", "y") else ""
        bout_en = " (1 = the whole bank)" if port in ("x", "y") else ""
        add(f"cross.{key}_wt_{port}.depth", CT, f"{lab}→{PORT}", NX, f"modulation {nom_fr} par {fr}",
            f"Ampleur avec laquelle {fr} fait varier {quoi_fr}, au rythme de son onde, de -1 à +1{bout_fr} ; dosée par FM→WT et CROSS LVL{SANS_FR2}.",
            f"{nom_en} modulation by {en}",
            f"How much {en} varies {quoi_en}, at the rate of its wave, from -1 to +1{bout_en}; scaled by FM→WT and CROSS LVL{SANS_EN}.")
add("cross.wt_fmode", CT, "FREQ MODE", MC, "type de modulation de fréquence de la table d'ondes",
    "Pour la colonne FREQ : LIN FM pousse la fréquence sans descendre sous zéro, TZFM passe par zéro (hauteur plus stable), EXP FM agit en octaves, comme un vibrato.",
    "wavetable frequency modulation type",
    "For the FREQ column: LIN FM pushes the frequency without going below zero, TZFM goes through zero (steadier pitch), EXP FM works in octaves, like a vibrato.")
add("ui.sd.cross_reset", f"{CR} (en haut à gauche)", "CROSS RESET", "BOUTON D'ACTION", "remise à zéro du CROSS",
    "Efface la mémoire des liaisons CROSS : les boucles entre table d'ondes et FM repartent de zéro, sans toucher aux réglages, aux phases ni aux effets.",
    "cross reset",
    "Clears the memory of the CROSS links: loops between the wavetable and the FM start again from zero, without touching settings, phases or effects.")

# contrôles : une bulle par référence ; aucun identifiant interne (StableID) dans un nom ou une phrase (RP-TXT-01)
import re
refs = [r[0] for r in rows]
assert len(refs) == len(set(refs)), [x for x in refs if refs.count(x) > 1]
for r in rows:
    for t in (r[5], r[6], r[7], r[8]):
        assert not re.search(r"\b(wt|op[1-4]|fm|amp|lfo[1-4]|flt|dst|cross|perf|out|macro[1-4])\.[a-z_]", t), (r[0], t)

out = sys.argv[1]
with open(out, "w", encoding="utf-8", newline="") as f:
    w = csv.writer(f, delimiter=";", lineterminator="\n")
    w.writerow(["ref", "page", "cadre", "libellé", "famille", "nom (fr)", "phrase (fr)", "nom (en)", "phrase (en)", "statut"])
    for r in rows:
        w.writerow(r + [STATUT_REF.get(r[0], STATUT[r[1]])])
print(len(rows), "lignes :", ", ".join(f"{p} {sum(1 for r in rows if r[1] == p)}" for p in STATUT))

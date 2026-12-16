# -*- coding: utf-8 -*-
# R2-P (étape 5, bulles d'aide) : écrit docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv, textes des bulles en français et
# en anglais (nom complet, phrase), page par page : PERFORMANCE, SOUND DESIGN › ENGINES, CROSS, PROCESS, MODULATION et
# MATRIX, ENGINEERING › VOICE / TUNING, barre du haut, écrans de PERFORMANCE et ENGINEERING › BANK LAB (toutes validées). Une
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
    "SOUND DESIGN / PROCESS": "validé par le propriétaire le 2026-12-05 à 00 h 50 (R2-P, page SOUND DESIGN › PROCESS : « Oui, tout valider (Recommandé) »)",
    "SOUND DESIGN / MODULATION": "validé par le propriétaire le 2026-12-05 à 00 h 56 (R2-P, page SOUND DESIGN › MODULATION : « Oui, tout valider (Recommandé) »)",
    "SOUND DESIGN / MATRIX": "validé par le propriétaire le 2026-12-05 à 00 h 59 (R2-P, page SOUND DESIGN › MATRIX : « Oui, tout valider (Recommandé) »)",
    "ENGINEERING / VOICE / TUNING": "validé par le propriétaire le 2026-12-05 à 01 h 08 (R2-P, ENGINEERING › VOICE / TUNING : « Oui, tout valider (Recommandé) »)",
    "BARRE DU HAUT": "validé par le propriétaire le 2026-12-05 à 01 h 08 (R2-P, barre du haut et onglets : « Oui, tout valider (Recommandé) »)",
    "PERFORMANCE / ÉCRANS": "validé par le propriétaire le 2026-12-05 à 01 h 40 (R2-P, phase de code, écrans de PERFORMANCE : « Oui, tout valider (Recommandé) »)",
    "ENGINEERING / BANK LAB": "validé par le propriétaire le 2026-12-05 à 08 h 54 (R2-R, page BANK LAB : « Oui, tout valider (Recommandé) »)",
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


# ======================================================================================== SOUND DESIGN › PROCESS
# Trois chaînes (WT, FM, globale) : FILTER, DESTRUCT 1, DESTRUCT 2 ; OUTPUT SAFETY ; EXCITE, CAPTURE ; schéma SIGNAL FLOW.
# Déjà rédigés pour PERFORMANCE : CUTOFF, RES et TYPE des filtres, TYPE, MIX et OUT de DESTRUCT 1. Lu dans le moteur
# (source/engine/Chain.cpp, source/dsp/Filters.cpp, source/dsp/Destruction.cpp, source/engine/Engine.cpp) :
#   chaîne : POS = PRE (filtre, DST1, DST2) ou POST (DST1, DST2, filtre) ; EXC : impulsion d'EXC LVL ajoutée à l'entrée
#   du filtre à chaque note déclenchée (NOTE) ou au bouton EXCITE (MANUAL) ; KEY : coupure x (note / do central)^KEY ;
#   DUAL : SPREAD écarte gauche et droite (±1/2 octave), DETUNE (F2) ±25 cents ; F4 n'utilise qu'une fréquence ;
#   F3 : DRIVE 0..36 dB (compensé), BIAS asymétrie, CHAR saturation de l'état de résonance ; F2 : FB ±0,999, négatif =
#   série impaire une octave plus bas, DAMP passe-bas dans la boucle ; F4 : modèles harmonique, barre, membrane, série
#   étirée (k^1,37), 1..16 modes, DECAY = T60 du premier mode, DAMP raccourcit les modes hauts (jusqu'à /9), BRIGHT
#   amplitude 1/k² (0) à égale (1), INHARM sqrt(1+Bk²), FREEZE (avec ARM) : modes sans perte et sans entrée ;
#   ARM : valeur effective = réglage x autorisation (clic sur ARM, lecture ou enregistrement de l'hôte ; PANIC retire) ;
#   sans ARM, la queue d'un module est effacée 10 s après la fin de la voix ;
#   N1 : gain -24..+36 dB, courbe tanh (0) à sinus (1), BIAS et SYM asymétrie, 1..4 étages, TONE passe-bas 200 Hz..25 kHz ;
#   D1 : maintien de 1 à 128 échantillons, 2..16 bits, JITTER ±50 % de la période, CTRL = préfiltre, SMOOTH = interpolé ;
#   Y1 : compresseur (seuil, taux, genou, attaque, relâchement), porte (-90 dB = coupée), transitoires ±, makeup ;
#   S1 : RING (sinus, triangle, carré, 0,1 Hz..8 kHz) ou SHIFT (Hilbert, ±5000 Hz) ; PHASE décalage, STEREO décalage
#   du canal droit ; N2 : boucle de 0,1 à 50 ms (hauteur 1000 / ms Hz), FB jusqu'à 0,95 (1,3 en SELF OSC armé), DAMP,
#   BIAS, RES passe-bande à la fréquence de boucle ; D2 : segments de 10 ms à 2 s, vitesse ±4, REPEAT = probabilité de
#   boucler à chaque segment, POS recul dans l'enregistrement, FB, XFADE 0..50 ms, FREEZE (enregistrement arrêté),
#   REGEN = l'entrée s'ajoute à la boucle lue ; Y2 : détecteur crête ou RMS (10 ms), gain 1 + 2 x DEPTH x enveloppe
#   (0 à x3), CURVE exposant 2^(-2 c), HOLD, enveloppe exposée comme source ; S2 : STFT 512..4096 (latence), FREEZE,
#   DECAY (traînée ; gelé : demi-vie 0,1..30 s, infinie à 1), BLUR (8 passes au plus), TILT autour de 1 kHz, DRIFT
#   phases aléatoires, SHIFT ±24 demi-tons ; LIMITER : attaque immédiate, relâchement 100 ms, plafond CEILING.
PAGE = "SOUND DESIGN / PROCESS"
PR = "PROCESS"
ARM_FR = "une fois autorisé par ce clic ou la lecture ; OFF : il s'éteint 10 s après la dernière note."
ARM_EN = "once allowed by this click or host playback; OFF: it fades out 10 s after the last note."
for ch, (fr, en, _) in CH.items():
    CF = f"{PR} › {en.upper()} › FILTER"
    def f(key, lab, fam, nfr, pfr, nen, pen):
        add(f"flt.{ch}.{key}", CF, lab, fam, nfr, pfr, nen, pen)
    f("pos", "POS", MC, f"place du filtre de la {fr}",
      "PRE : le filtre passe avant les deux destructions de la chaîne ; POST : après elles.",
      f"{en} filter position",
      "PRE: the filter comes before the chain's two destructions; POST: after them.")
    f("stereo", "STEREO", MC, f"stéréo du filtre de la {fr}",
      "LINK : les deux canaux sont filtrés pareil ; DUAL : chaque canal a son réglage, écarté par SPREAD (et par DETUNE pour F2 COMB).",
      f"{en} filter stereo",
      "LINK: both channels are filtered the same; DUAL: each channel has its own setting, set apart by SPREAD (and by DETUNE for F2 COMB).")
    f("f1_mode", "MODE", MC, f"forme du filtre multimode de la {fr}",
      "Forme de F1 MULTI : passe-bas (LP), passe-bande (BP) ou passe-haut (HP), en pente douce (12 dB/oct) ou raide (24), ou NOTCH, qui creuse autour de CUTOFF.",
      f"{en} multimode filter shape",
      "Shape of F1 MULTI: low-pass (LP), band-pass (BP) or high-pass (HP), with a gentle (12 dB/oct) or steep (24) slope, or NOTCH, which cuts around CUTOFF.")
    f("key", "KEY", NX, f"suivi de clavier du filtre de la {fr}",
      "Fait suivre la note jouée à CUTOFF, de 0 (fixe) à 1 (une octave plus haut, une fréquence deux fois plus haute), autour du do central.",
      f"{en} filter key tracking",
      "Makes CUTOFF follow the played note, from 0 (fixed) to 1 (one octave up, twice the frequency), around middle C.")
    f("drive", "DRIVE", NX, f"saturation d'entrée du filtre de la {fr}",
      "Pousse le son dans F3 DRIVE, de 0 à 36 dB : plus haut, plus de saturation ; le volume est en partie compensé.",
      f"{en} filter drive",
      "Drives the sound into F3 DRIVE, from 0 to 36 dB: higher gives more saturation; the volume is partly compensated.")
    f("bias", "BIAS", NX, f"asymétrie du filtre de la {fr}",
      "Rend la saturation de F3 DRIVE asymétrique, de -1 à +1 : des harmoniques paires, un son plus chaud.",
      f"{en} filter bias",
      "Makes the F3 DRIVE saturation asymmetric, from -1 to +1: even harmonics, a warmer sound.")
    f("char", "CHAR", NX, f"saturation interne du filtre de la {fr}",
      "Sature la résonance à l'intérieur de F3 DRIVE, de 0 à 1 : elle s'arrondit et s'épaissit au lieu de siffler.",
      f"{en} filter character",
      "Saturates the resonance inside F3 DRIVE, from 0 to 1: it rounds off and thickens instead of whistling.")
    f("f3_mode", "MODE", MC, f"forme du filtre saturé de la {fr}",
      "Forme de F3 DRIVE : passe-bas (LP), passe-bande (BP) ou passe-haut (HP).",
      f"{en} saturated filter shape",
      "Shape of F3 DRIVE: low-pass (LP), band-pass (BP) or high-pass (HP).")
    f("comb_fb", "FB", NX, f"réinjection du peigne de la {fr}",
      "Réinjection de F2 COMB, de -1 à +1 : plus forte, une résonance accordée sur CUTOFF qui tient ; négative, un son creux une octave plus bas.",
      f"{en} comb feedback",
      "F2 COMB feedback, from -1 to +1: stronger gives a resonance tuned to CUTOFF that rings on; negative gives a hollow sound an octave lower.")
    f("comb_damp", "DAMP", NX, f"amortissement du peigne de la {fr}",
      "Assombrit la résonance de F2 COMB à chaque passage, de 0 à 1 : plus haut, un son plus doux dont les aigus s'éteignent plus vite.",
      f"{en} comb damping",
      "Darkens the F2 COMB resonance on each pass, from 0 to 1: higher gives a softer sound whose highs die away faster.")
    f("detune", "DETUNE", NX, f"désaccord stéréo du peigne de la {fr}",
      "Désaccorde les deux canaux de F2 COMB l'un par rapport à l'autre, de 0 à 50 cents, en STEREO DUAL seulement : un son plus large.",
      f"{en} comb stereo detune",
      "Detunes the two F2 COMB channels from each other, from 0 to 50 cents, in STEREO DUAL only: a wider sound.")
    f("spread", "SPREAD", NX, f"écart stéréo du filtre de la {fr}",
      "Écarte la fréquence du filtre entre gauche et droite, jusqu'à une octave, en STEREO DUAL seulement ; sans effet sur F4 MODAL.",
      f"{en} filter stereo spread",
      "Spreads the filter frequency between left and right, up to one octave, in STEREO DUAL only; no effect on F4 MODAL.")
    f("modal", "MODAL", MC, f"modèle des résonateurs de la {fr}",
      "Matière imitée par F4 MODAL : HARM (corde, harmonique), METAL (barre de métal), MEMBRANE (peau de tambour), INHARM (série étirée).",
      f"{en} resonator model",
      "Material imitated by F4 MODAL: HARM (string, harmonic), METAL (metal bar), MEMBRANE (drum skin), INHARM (stretched series).")
    f("modes", "MODES", NX, f"nombre de résonateurs de la {fr}",
      "Nombre de résonateurs de F4 MODAL, de 1 à 16 : plus il y en a, plus le timbre est riche.",
      f"{en} number of resonators",
      "Number of F4 MODAL resonators, from 1 to 16: more gives a richer tone.")
    f("decay", "DECAY", NX, f"durée de résonance de la {fr}",
      "Temps pendant lequel F4 MODAL résonne, de 0,01 à 20 s.",
      f"{en} resonator decay",
      "How long F4 MODAL rings, from 0.01 to 20 s.")
    f("damp", "DAMP", NX, f"amortissement des résonateurs aigus de la {fr}",
      "Raccourcit la résonance des résonateurs aigus de F4 MODAL, de 0 à 1 : plus haut, un son plus mat, comme du bois.",
      f"{en} high resonator damping",
      "Shortens the ringing of the higher F4 MODAL resonators, from 0 to 1: higher gives a duller, wood-like sound.")
    f("bright", "BRIGHT", NX, f"brillance des résonateurs de la {fr}",
      "Équilibre des résonateurs de F4 MODAL, de 0 (les graves dominent, son sombre) à 1 (tous au même niveau, son brillant).",
      f"{en} resonator brightness",
      "Balance of the F4 MODAL resonators, from 0 (the low ones dominate, dark sound) to 1 (all at the same level, bright sound).")
    f("inharm", "INHARM", NX, f"inharmonicité des résonateurs de la {fr}",
      "Étire les résonateurs aigus de F4 MODAL vers le haut, de 0 à 1, comme une corde de piano raide.",
      f"{en} resonator inharmonicity",
      "Stretches the higher F4 MODAL resonators upward, from 0 to 1, like a stiff piano string.")
    f("freeze", "FREEZE", MC, f"gel des résonateurs de la {fr}",
      "ON, avec ARM : les résonateurs de F4 MODAL sonnent sans fin et n'écoutent plus le son entrant ; sans ARM, sans effet.",
      f"{en} resonator freeze",
      "ON, with ARM: the F4 MODAL resonators ring forever and ignore the incoming sound; without ARM, no effect.")
    f("exc", "EXC", MC, f"excitation du filtre de la {fr}",
      "Envoie une impulsion dans le filtre pour le faire tinter : NOTE à chaque note déclenchée, MANUAL au bouton EXCITE, OFF jamais.",
      f"{en} filter excitation",
      "Sends an impulse into the filter to make it ring: NOTE at each triggered note, MANUAL with the EXCITE button, OFF never.")
    f("exc_level", "EXC LVL", NX, f"force de l'excitation de la {fr}",
      "Force de l'impulsion envoyée par EXC, de 0 à 1.",
      f"{en} excitation level",
      "Strength of the impulse sent by EXC, from 0 to 1.")
    f("mix", "MIX", NX, f"dosage du filtre de la {fr}",
      "Mélange le son direct et le son filtré : 0 = son direct, 1 = filtre seul.",
      f"{en} filter mix",
      "Blends the dry and the filtered sound: 0 = dry, 1 = filter only.")
    f("out", "OUT", NX, f"volume après le filtre de la {fr}",
      "Rattrape le niveau après le filtre, de -24 à +24 dB.",
      f"{en} filter output",
      "Makes up the level after the filter, from -24 to +24 dB.")
    f("arm", "ARM", "INTERRUPTEUR", f"armement du filtre de la {fr}",
      f"ON : le filtre peut sonner seul après les notes (auto-oscillation, FREEZE), {ARM_FR}",
      f"{en} filter arming",
      f"ON: the filter can keep sounding on its own after the notes (self-oscillation, FREEZE), {ARM_EN}")

SLOTS = {"1": ("première", "first"), "2": ("deuxième", "second")}
for ch, (fr, en, _) in CH.items():
    for sl, (sfr, sen) in SLOTS.items():
        key = f"{ch}{sl}"
        CD = f"{PR} › {en.upper()} › DESTRUCT {sl}"
        if sl == "2":
            add(f"dst.{key}.type", CD, "TYPE", "SÉLECTEUR", f"deuxième destruction de la {fr}",
                "Placée après DESTRUCT 1 ; au choix : repli d'onde, réduction d'échantillonnage, destruction des transitoires, modulation en anneau… ; OFF la coupe.",
                f"{en} second destruction",
                "Placed after DESTRUCT 1; choose a wavefolder, crusher, transient destroyer, ring modulator…; OFF bypasses it.")
            add(f"dst.{key}.mix", CD, "MIX", NX, f"dosage de la deuxième destruction de la {fr}",
                "Mélange le son direct et le son détruit : 0 = son direct, 1 = effet seul.",
                f"{en} second destruction mix",
                "Blends the dry and the destroyed sound: 0 = dry, 1 = effect only.")
            add(f"dst.{key}.out", CD, "OUT", NX, f"volume après la deuxième destruction de la {fr}",
                "Rattrape le niveau, de -24 à +24 dB, pour comparer à volume égal.",
                f"{en} second destruction output",
                "Makes up the level, from -24 to +24 dB, to compare at equal volume.")
        add(f"dst.{key}.arm", CD, "ARM", "INTERRUPTEUR", f"armement de la {sfr} destruction de la {fr}",
            f"ON : le module peut sonner seul après les notes (SELF OSC de N2, FREEZE de D2 et S2), {ARM_FR}",
            f"{en} {sen} destruction arming",
            f"ON: the module can keep sounding on its own after the notes (N2 SELF OSC, D2 and S2 FREEZE), {ARM_EN}")
        T = [  # (suffixe, libellé, famille, nom fr, phrase fr, nom en, phrase en)
            ("n1.drive", "DRIVE", NX, "gain d'entrée du repli", "Pousse le son dans le repli, de -24 à +36 dB : plus haut, plus de replis et d'harmoniques.",
             "fold drive", "Drives the sound into the folder, from -24 to +36 dB: higher gives more folds and harmonics."),
            ("n1.fold", "FOLD", NX, "caractère du repli", "Courbe du repli, de 0 (saturation douce) à 1 (repli en sinus, plus métallique).",
             "fold character", "Shape of the folding curve, from 0 (soft saturation) to 1 (sine folding, more metallic)."),
            ("n1.bias", "BIAS", NX, "décalage avant le repli", "Décale l'onde avant le repli, de -1 à +1 : des harmoniques paires, un son plus asymétrique.",
             "fold bias", "Offsets the wave before folding, from -1 to +1: even harmonics, a more lopsided sound."),
            ("n1.sym", "SYM", NX, "asymétrie du repli", "Rend le repli différent entre le haut et le bas de l'onde, de -1 à +1 : des harmoniques paires.",
             "fold symmetry", "Makes the folding differ between the top and bottom of the wave, from -1 to +1: even harmonics."),
            ("n1.stages", "STAGES", NX, "nombre d'étages de repli", "Nombre de replis en série, de 1 à 4 : plus d'étages, un son plus dense.",
             "fold stages", "Number of folders in series, from 1 to 4: more stages give a denser sound."),
            ("n1.tone", "TONE", NX, "tonalité après le repli", "Adoucit les aigus après le repli, de 0 (coupure à 200 Hz) à 1 (ouvert).",
             "fold tone", "Softens the highs after folding, from 0 (cut at 200 Hz) to 1 (open)."),
            ("d1.bits", "BITS", NX, "résolution du broyeur", "Nombre de bits gardés, de 16 (propre) à 2 (très granuleux).",
             "crusher bit depth", "Number of bits kept, from 16 (clean) to 2 (very grainy)."),
            ("d1.rate", "RATE", NX, "réduction d'échantillonnage", "Divise la fréquence d'échantillonnage, de 1 à 128 fois : plus haut, un son plus métallique et plus sale.",
             "crusher rate reduction", "Divides the sample rate, from 1 to 128 times: higher gives a more metallic, dirtier sound."),
            ("d1.jitter", "JITTER", NX, "irrégularité de l'échantillonnage", "Fait varier au hasard la durée de chaque échantillon tenu, de 0 à 1 (jusqu'à ±50 %) : un grain moins régulier.",
             "crusher jitter", "Randomly varies how long each held sample lasts, from 0 to 1 (up to ±50%): a less regular grit."),
            ("d1.mode", "MODE", MC, "mode du broyeur", "RAW : repliement libre, plus agressif ; CTRL : filtré avant la réduction, plus propre.",
             "crusher mode", "RAW: free aliasing, harsher; CTRL: filtered before the reduction, cleaner."),
            ("d1.hold", "HOLD", MC, "maintien des échantillons", "STEP : chaque échantillon est tenu en marche d'escalier ; SMOOTH : glisse d'un échantillon au suivant, plus doux.",
             "crusher hold", "STEP: each sample is held as a stair step; SMOOTH: glides from one sample to the next, softer."),
            ("y1.thresh", "THRESH", NX, "seuil du compresseur", "Niveau au-dessus duquel le son est compressé, de -60 à 0 dB.",
             "compressor threshold", "Level above which the sound is compressed, from -60 to 0 dB."),
            ("y1.ratio", "RATIO", NX, "taux de compression", "Force de la compression au-dessus de THRESH, de 1:1 (aucune) à 20:1 (écrasé).",
             "compression ratio", "Strength of the compression above THRESH, from 1:1 (none) to 20:1 (squashed)."),
            ("y1.attack", "ATTACK", NX, "attaque du compresseur", "Vitesse de réaction du compresseur, de 0,1 à 100 ms : courte, elle écrase les attaques ; longue, elle les laisse passer.",
             "compressor attack", "How fast the compressor reacts, from 0.1 to 100 ms: short squashes the attacks; long lets them through."),
            ("y1.release", "RELEASE", NX, "relâchement du compresseur", "Temps de retour du compresseur après un pic, de 5 à 1000 ms.",
             "compressor release", "How long the compressor takes to let go after a peak, from 5 to 1000 ms."),
            ("y1.knee", "KNEE", NX, "genou du compresseur", "Entrée en compression autour de THRESH, de 0 dB (franche) à 24 dB (progressive).",
             "compressor knee", "How compression starts around THRESH, from 0 dB (abrupt) to 24 dB (gradual)."),
            ("y1.gate", "GATE", NX, "seuil de la porte", "Coupe le son sous ce niveau, de -90 dB (porte inactive) à -20 dB.",
             "gate threshold", "Mutes the sound below this level, from -90 dB (gate off) to -20 dB."),
            ("y1.transient", "TRANS.", NX, "accentuation des attaques", "Accentue (vers +1) ou adoucit (vers -1) les attaques ; 0 : sans effet.",
             "transient emphasis", "Emphasizes (toward +1) or softens (toward -1) the attacks; 0: no effect."),
            ("y1.makeup", "MAKEUP", NX, "gain de rattrapage", "Gain après la compression, de 0 à 36 dB, pour retrouver le volume.",
             "makeup gain", "Gain after compression, from 0 to 36 dB, to bring the volume back."),
            ("s1.mode", "MODE", MC, "mode anneau ou décalage", "RING multiplie le son par une onde (FREQ, CARRIER) : son de cloche ; SHIFT décale toutes ses fréquences de SHIFT hertz : son inharmonique.",
             "ring or shift mode", "RING multiplies the sound by a wave (FREQ, CARRIER): bell-like tones; SHIFT moves all its frequencies by SHIFT hertz: inharmonic tones."),
            ("s1.freq", "FREQ", NX, "fréquence de l'anneau", "Fréquence de l'onde de RING, de 0,1 Hz à 8 kHz : très basse, un trémolo ; plus haute, un son de cloche.",
             "ring frequency", "Frequency of the RING wave, from 0.1 Hz to 8 kHz: very low gives a tremolo; higher gives bell-like tones."),
            ("s1.shift", "SHIFT", NX, "décalage de fréquence", "Décalage de toutes les fréquences en SHIFT, de -5000 à +5000 Hz : quelques hertz mêlés au son direct (MIX) font un phasing ; davantage, un son inharmonique.",
             "frequency shift", "Shift of all frequencies in SHIFT mode, from -5000 to +5000 Hz: a few hertz blended with the dry sound (MIX) give phasing; more gives inharmonic tones."),
            ("s1.carrier", "CARRIER", MC, "onde de l'anneau", "Forme de l'onde de RING : SINE, la plus douce, TRI, ou SQR, plus dure et plus riche.",
             "ring carrier", "Shape of the RING wave: SINE, the softest, TRI, or SQR, harder and richer."),
            ("s1.phase", "PHASE", NX, "phase de l'onde", "Décale l'onde de RING ou de SHIFT, de 0 à 1 cycle : utile surtout modulé ou à très basse fréquence.",
             "carrier phase", "Shifts the RING or SHIFT wave, from 0 to 1 cycle: useful mainly when modulated or at very low frequency."),
            ("s1.stereo", "STEREO", NX, "décalage stéréo de l'onde", "Décale l'onde du canal droit par rapport au gauche, de 0 à 1 cycle : un son plus large, qui bouge entre les côtés.",
             "carrier stereo offset", "Offsets the right channel's wave from the left one, from 0 to 1 cycle: a wider sound that moves between the sides."),
            ("n2.fb", "FB", NX, "réinjection de la boucle", "Quantité de son renvoyée dans la boucle saturée, de 0 à 1 : plus haut, une résonance métallique qui tient.",
             "loop feedback", "How much sound goes back into the saturated loop, from 0 to 1: higher gives a metallic resonance that rings on."),
            ("n2.delay", "DELAY", NX, "longueur de la boucle", "Longueur de la boucle, de 0,1 à 50 ms : elle fixe la hauteur de la résonance (1 ms = 1000 Hz).",
             "loop length", "Length of the loop, from 0.1 to 50 ms: it sets the pitch of the resonance (1 ms = 1000 Hz)."),
            ("n2.damp", "DAMP", NX, "amortissement de la boucle", "Assombrit la boucle à chaque passage, de 0 à 1 : une résonance plus sourde et plus courte.",
             "loop damping", "Darkens the loop on each pass, from 0 to 1: a duller, shorter resonance."),
            ("n2.bias", "BIAS", NX, "asymétrie de la boucle", "Rend la saturation de la boucle asymétrique, de -1 à +1 : des harmoniques paires.",
             "loop bias", "Makes the loop saturation asymmetric, from -1 to +1: even harmonics."),
            ("n2.res", "RES", NX, "résonance de la boucle", "Accentue la hauteur de la boucle, de 0 à 1 : un son plus résonant, plus accordé.",
             "loop resonance", "Emphasizes the loop pitch, from 0 to 1: a more resonant, more tuned sound."),
            ("n2.selfosc", "SELF OSC", MC, "auto-oscillation de la boucle", "ON, avec ARM : la boucle peut s'entretenir seule et sonner sans son entrant ; sans ARM, sans effet.",
             "loop self-oscillation", "ON, with ARM: the loop can sustain itself and sound with no input; without ARM, no effect."),
            ("d2.size", "SIZE", NX, "taille des segments", "Durée des segments enregistrés puis rejoués, de 10 à 2000 ms.",
             "segment size", "Length of the recorded and replayed segments, from 10 to 2000 ms."),
            ("d2.speed", "SPEED", NX, "vitesse de lecture", "Vitesse de lecture des segments, de -4 à +4 : négative, à l'envers ; 2 = une octave plus haut.",
             "playback speed", "Playback speed of the segments, from -4 to +4: negative plays backwards; 2 = one octave up."),
            ("d2.repeat", "REPEAT", NX, "probabilité de répétition", "Chance, à chaque segment, que le module se mette à boucler ou continue, de 0 à 1 : plus haut, plus de bégaiements.",
             "repeat chance", "Chance, at each segment, that the module starts or keeps looping, from 0 to 1: higher gives more stutters."),
            ("d2.pos", "POS", NX, "point de départ des boucles", "Jusqu'où remonter dans l'enregistrement pour la boucle, de 0 (le plus récent) à 1 (le plus ancien).",
             "loop start point", "How far back in the recording the loop starts, from 0 (most recent) to 1 (oldest)."),
            ("d2.fb", "FB", NX, "réinjection du glitch", "Renvoie la boucle dans l'enregistrement, de 0 à 1 : les répétitions s'accumulent et se dégradent.",
             "glitch feedback", "Feeds the loop back into the recording, from 0 to 1: repeats pile up and degrade."),
            ("d2.xfade", "XFADE", NX, "fondu des segments", "Fondu au début et à la fin de chaque boucle, de 0 à 50 ms : court, des clics francs ; long, des raccords doux.",
             "segment crossfade", "Fade at the start and end of each loop, from 0 to 50 ms: short gives hard clicks; long gives smooth joins."),
            ("d2.freeze", "FREEZE", MC, "gel du glitch", "ON : l'enregistrement s'arrête et la boucle en cours tourne sans fin ; elle continue après les notes seulement avec ARM.",
             "glitch freeze", "ON: recording stops and the current loop plays on endlessly; it continues after the notes only with ARM."),
            ("d2.fb_mode", "FB MODE", MC, "mode de réinjection du glitch", "LEGACY : la boucle repasse dans l'enregistrement avec le son entrant ; REGEN : le son entrant s'ajoute aussi à la boucle en cours, qui évolue à chaque passage.",
             "glitch feedback mode", "LEGACY: the loop goes back into the recording with the incoming sound; REGEN: the incoming sound is also layered into the loop being played, which evolves on each pass."),
            ("y2.attack", "ATTACK", NX, "attaque du détecteur", "Vitesse à laquelle le détecteur saisit une attaque, de 0,1 à 200 ms.",
             "detector attack", "How fast the detector catches an attack, from 0.1 to 200 ms."),
            ("y2.release", "RELEASE", NX, "relâchement du détecteur", "Vitesse à laquelle le détecteur retombe après une attaque, de 5 à 2000 ms.",
             "detector release", "How fast the detector falls back after an attack, from 5 to 2000 ms."),
            ("y2.sens", "SENS", NX, "sensibilité du détecteur", "Sensibilité aux attaques, de 0 à 1 : plus haut, même les attaques faibles comptent.",
             "detector sensitivity", "Sensitivity to attacks, from 0 to 1: higher makes even weak attacks count."),
            ("y2.curve", "CURVE", NX, "courbe du détecteur", "Réponse du détecteur, de -1 (seules les attaques fortes comptent) à +1 (réagit vite aux plus petites).",
             "detector curve", "Detector response, from -1 (only strong attacks count) to +1 (reacts readily to small ones)."),
            ("y2.depth", "DEPTH", NX, "profondeur du façonnage", "Effet sur les attaques, de -1 (les efface) à +1 (les triple) ; 0 : sans effet.",
             "shaping depth", "Effect on the attacks, from -1 (removes them) to +1 (triples them); 0: no effect."),
            ("y2.hold", "HOLD", NX, "maintien du détecteur", "Garde le détecteur au maximum après une attaque, de 0 à 500 ms.",
             "detector hold", "Holds the detector at its peak after an attack, from 0 to 500 ms."),
            ("y2.detect", "DETECT", MC, "type de détection", "PEAK suit chaque crête, réactif ; RMS suit le niveau moyen (10 ms), plus doux.",
             "detection type", "PEAK follows every peak, responsive; RMS follows the average level (10 ms), smoother."),
            ("s2.fft", "FFT", MC, "finesse de l'analyse spectrale", "De 512 à 4096 : plus grand, des fréquences plus précises mais des attaques plus floues et plus de latence.",
             "spectral analysis size", "From 512 to 4096: larger gives finer frequencies but blurrier attacks and more latency."),
            ("s2.freeze", "FREEZE", MC, "gel du spectre", "ON : fige le spectre du moment et le fait sonner en continu ; il continue après les notes seulement avec ARM.",
             "spectral freeze", "ON: freezes the current spectrum and keeps it sounding; it continues after the notes only with ARM."),
            ("s2.decay", "DECAY", NX, "traînée du spectre", "Sans FREEZE, fait traîner le spectre ; avec FREEZE, règle la tenue du son gelé, d'une demi-vie de 0,1 s à 30 s, sans fin à 1.",
             "spectral decay", "Without FREEZE, makes the spectrum linger; with FREEZE, sets how long the frozen sound lasts, from a 0.1 s to 30 s half-life, endless at 1."),
            ("s2.blur", "BLUR", NX, "flou spectral", "Étale chaque fréquence sur ses voisines, de 0 à 1 : un son plus diffus, plus soufflé.",
             "spectral blur", "Smears each frequency onto its neighbours, from 0 to 1: a more diffuse, breathier sound."),
            ("s2.tilt", "TILT", NX, "pente du spectre", "Incline le spectre autour de 1 kHz, de -6 dB/oct (plus sombre) à +6 dB/oct (plus brillant).",
             "spectral tilt", "Tilts the spectrum around 1 kHz, from -6 dB/oct (darker) to +6 dB/oct (brighter)."),
            ("s2.drift", "DRIFT", NX, "dérive des phases", "Fait bouger les phases au hasard, de 0 à 1 : le son scintille au lieu de rester figé, surtout gelé.",
             "phase drift", "Moves the phases randomly, from 0 to 1: the sound shimmers instead of staying static, especially when frozen."),
            ("s2.shift", "SHIFT", NX, "transposition du spectre", "Transpose le spectre de -24 à +24 demi-tons, sans changer la durée.",
             "spectral shift", "Transposes the spectrum from -24 to +24 semitones, without changing the timing."),
        ]
        for suf, lab, fam, nfr, pfr, nen, pen in T:
            add(f"dst.{key}.{suf}", CD, lab, fam, nfr, pfr, nen, pen)

PO = f"{PR} › OUTPUT SAFETY"
add("out.limiter", PO, "LIMITER", MC, "limiteur de sortie",
    "ON : un limiteur empêche la sortie de dépasser CEILING (attaque immédiate, relâchement de 100 ms) ; OFF : pas de limiteur.",
    "output limiter",
    "ON: a limiter keeps the output below CEILING (instant attack, 100 ms release); OFF: no limiter.")
add("out.ceiling", PO, "CEILING", NX, "plafond du limiteur",
    "Niveau que la sortie ne dépasse pas quand LIMITER est sur ON, de -24 à 0 dB.",
    "limiter ceiling",
    "Level the output never exceeds when LIMITER is ON, from -24 to 0 dB.")
add("ui.sd.excite", f"{PR} (à droite)", "EXCITE", "BOUTON D'ACTION", "excitation manuelle",
    "Envoie une impulsion dans les filtres dont EXC est sur MANUAL, pour les faire tinter.",
    "manual excitation",
    "Sends an impulse into the filters whose EXC is MANUAL, to make them ring.")
add("ui.sd.capture", f"{PR} (à droite)", "CAPTURE", "BOUTON D'ACTION", "capture des glitchs et des spectres",
    "Capture le contenu des modules D2 GLITCH et le spectre des modules S2 SPECTRAL actifs ; la capture est enregistrée avec le preset et le projet.",
    "glitch and spectrum capture",
    "Captures the content of the active D2 GLITCH modules and the spectrum of the active S2 SPECTRAL modules; the capture is saved with the preset and project.")
add("ui.sd.y2_grip", f"{PR} › DESTRUCT (type Y2)", "poignée Y2", "POIGNÉE", "poignée de l'enveloppe Y2",
    "À glisser sur un bouton pour qu'il suive l'enveloppe des attaques de ce module.",
    "Y2 envelope handle",
    "Drag it onto a knob to make it follow this module's attack envelope.")
add("ui.sd.flow", f"{PR} (en haut)", "SIGNAL FLOW", "SCHÉMA", "flux du signal",
    "Montre l'ordre réel du moteur, de la voix à la sortie ; un clic sur FLT, DST1 ou DST2 ouvre la liste des types de ce module.",
    "signal flow",
    "Shows the engine's actual order, from the voice to the output; click FLT, DST1 or DST2 to open that module's type list.")


# ======================================================================================== SOUND DESIGN › MODULATION
# Enveloppes AMP, WT, FM, AUX1, AUX2 (réglages, écran, poignées de courbure), LFO 1 à 4 (réglages, options, écran),
# aléatoires, chaos, suiveurs, poignées des sources. Déjà rédigés pour PERFORMANCE : DLY..REL et CURVE de l'enveloppe
# de volume, SHAPE, RATE et PHASE des LFO, vitesses des aléatoires et du chaos. Lu dans le moteur (source/dsp/ModSources.h,
# source/engine/Engine.cpp) : enveloppe DAHDSR, LIN ou EXP ; LOOP = attaque-maintien-déclin repris tant que la note est
# tenue ; courbure par segment -1..+1 (positive : bombée vers le haut), durée inchangée, 0 = forme de CURVE ; TRIG : VOICE
# = règle de la voix (MONO : chaque note ; LEGATO : pas une note liée), NOTE = toute nouvelle note, GATE = première
# touche après relâchement de toutes ; SYNC : durées x (60 / tempo) ; VEL : gain 1 - v + v x vélocité / 127 ; LFO : SYNC
# -> DIV (8/1 = 32 temps .. 1/32, triolets, pointés) ; RETRIG NOTE relance phase, délai, montée et cycle unique, FREE :
# la lecture de l'hôte les relance ; options : cycle unique puis dernière valeur, délai (sortie 0), montée linéaire,
# lissage un pôle ; suiveurs : 1 = son WT après sa chaîne, 2 = son FM après sa chaîne, 3 = son après la chaîne globale.
PAGE = "SOUND DESIGN / MODULATION"
MD = "MODULATION"
ENVS = [("amp", "AMP", "l'enveloppe de volume", "amp envelope"), ("wt", "WT", "l'enveloppe WT", "WT envelope"),
        ("fm", "FM", "l'enveloppe FM", "FM envelope"), ("aux1", "AUX1", "l'enveloppe AUX1", "AUX1 envelope"),
        ("aux2", "AUX2", "l'enveloppe AUX2", "AUX2 envelope")]
def de(fr):  # « de l'enveloppe … »
    return "de " + fr
for key, lab, fr, en in ENVS:
    CE = f"{MD} › ENVELOPES › {lab}"
    pre = "amp" if key == "amp" else f"env.{key}"
    if key != "amp":
        add(f"{pre}.delay", CE, "DLY", NX, f"délai {de(fr)}", "Attente avant que l'enveloppe ne monte, de 0 à 10 s après le début de la note.",
            f"{en} delay", "Wait before the envelope starts rising, from 0 to 10 s after the note starts.")
        add(f"{pre}.attack", CE, "ATK", NX, f"attaque {de(fr)}", "Temps de montée de l'enveloppe à chaque note, de 0 à 20 s.",
            f"{en} attack", "How long the envelope takes to rise at each note, from 0 to 20 s.")
        add(f"{pre}.hold", CE, "HOLD", NX, f"maintien {de(fr)}", "Temps pendant lequel l'enveloppe reste au maximum après l'attaque, de 0 à 10 s.",
            f"{en} hold", "How long the envelope stays at its peak after the attack, from 0 to 10 s.")
        add(f"{pre}.decay", CE, "DEC", NX, f"déclin {de(fr)}", "Temps de descente du maximum vers le niveau SUS, de 1 ms à 20 s.",
            f"{en} decay", "Time to fall from the peak to the SUS level, from 1 ms to 20 s.")
        add(f"{pre}.sustain", CE, "SUS", NX, f"niveau tenu {de(fr)}", "Niveau gardé tant que la note est tenue, de 0 à 1.",
            f"{en} sustain", "Level kept while the note is held, from 0 to 1.")
        add(f"{pre}.release", CE, "REL", NX, f"relâchement {de(fr)}", "Temps de retour à zéro après le relâchement de la note, de 1 ms à 20 s.",
            f"{en} release", "How long the envelope takes to return to zero after the note is released, from 1 ms to 20 s.")
        add(f"{pre}.curve", CE, "CURVE", MC, f"courbe {de(fr)}", "LIN : montées et descentes en ligne droite ; EXP : courbes exponentielles, plus naturelles à l'oreille.",
            f"{en} curve", "LIN: straight rises and falls; EXP: exponential curves, more natural to the ear.")
        add(f"{pre}.loop", CE, "LOOP", MC, f"boucle {de(fr)}",
            "LOOP : tant que la note est tenue, l'enveloppe reprend attaque, maintien et déclin en boucle, comme un LFO ; OFF : elle se pose sur SUS.",
            f"{en} loop", "LOOP: while the note is held, the envelope repeats attack, hold and decay in a loop, like an LFO; OFF: it settles on SUS.")
    else:
        add("amp.velocity", CE, "VEL", NX, "sensibilité du volume à la vélocité",
            "Part de la vélocité dans le volume, de 0 (toutes les notes au même volume) à 1 (le volume suit la force de frappe).",
            "amp velocity sensitivity", "How much velocity affects the volume, from 0 (all notes at the same volume) to 1 (the volume follows how hard you play).")
    add(f"{pre}.trigger", CE, "TRIG", MC, f"déclenchement {de(fr)}",
        "Quand l'enveloppe repart : VOICE selon le mode de voix (MONO à chaque note, LEGATO pas sur une note liée), NOTE à chaque nouvelle note, GATE à la première touche après avoir tout relâché.",
        f"{en} trigger", "When the envelope restarts: VOICE follows the voice mode (MONO at each note, LEGATO not on a tied note), NOTE at each new note, GATE on the first key after all were released.")
    add(f"{pre}.sync", CE, "SYNC", MC, f"synchro au tempo {de(fr)}",
        "ON : DLY, ATK, HOLD, DEC et REL se comptent en temps au tempo de l'hôte (1 = une noire) au lieu de secondes.",
        f"{en} tempo sync", "ON: DLY, ATK, HOLD, DEC and REL count in beats at the host tempo (1 = one quarter note) instead of seconds.")
    for seg, sfr, sen in (("attack", "l'attaque", "attack"), ("decay", "le déclin", "decay"), ("release", "le relâchement", "release")):
        add(f"{pre}.{seg}.curve", CE, "poignée de courbure (" + {"attack": "attaque", "decay": "déclin", "release": "relâchement"}[seg] + ")", "POIGNÉE DE COURBE", f"courbure {de(sfr)} {de(fr)}".replace("de le ", "du "),
            f"Bombe {sfr} vers le haut (vers +1) ou le creuse (vers -1), sans changer sa durée ; 0 : forme de CURVE.".replace("Bombe l'attaque vers le haut (vers +1) ou le creuse", "Bombe l'attaque vers le haut (vers +1) ou la creuse"),
            f"{en} {sen} curve", f"Bows the {sen} upward (toward +1) or sags it (toward -1), without changing its length; 0: the CURVE shape.")
    quoi_fr = "elle règle le volume de chaque note" if key == "amp" else "elle n'agit que sur les réglages qui lui sont reliés"
    quoi_en = "it sets the volume of each note" if key == "amp" else "it only acts on the controls linked to it"
    add(f"ui.sd.env_screen.{key}", CE, "écran", "ÉCRAN D'ENVELOPPE", f"écran {de(fr)}",
        f"Montre l'enveloppe telle que le moteur la joue et permet de la dessiner : ses points règlent temps et niveaux ; {quoi_fr}.",
        f"{en} display", f"Shows the envelope as the engine plays it and lets you draw it: its points set times and levels; {quoi_en}.")
    add(f"ui.sd.grip.env_{key}", CE, "poignée", "POIGNÉE", f"poignée {de(fr)}",
        "À glisser sur un bouton pour que cette enveloppe le module à chaque note.",
        f"{en} handle", "Drag it onto a knob so this envelope modulates it at each note.")

for n in range(1, 5):
    CL = f"{MD} › LFO › LFO{n}"
    add(f"lfo{n}.sync", CL, "SYNC", MC, f"synchro du LFO {n} au tempo",
        "ON : la vitesse vient de DIV, en valeurs de note au tempo de l'hôte, et RATE n'agit plus.",
        f"LFO {n} tempo sync", "ON: the speed comes from DIV, in note values at the host tempo, and RATE no longer acts.")
    add(f"lfo{n}.div", CL, "DIV", MC, f"division du LFO {n}",
        "Durée d'un cycle quand SYNC est sur ON, de 8/1 (huit rondes) à 1/32 ; T : triolet, D : pointé.",
        f"LFO {n} division", "Length of one cycle when SYNC is ON, from 8/1 (eight whole notes) to 1/32; T: triplet, D: dotted.")
    add(f"lfo{n}.retrig", CL, "RETRIG", MC, f"relance du LFO {n}",
        "NOTE : chaque note déclenchée relance le LFO depuis PHASE, avec ses options ; FREE : il tourne sans repartir (la lecture de l'hôte le relance).",
        f"LFO {n} retrigger", "NOTE: each triggered note restarts the LFO from PHASE, with its options; FREE: it runs on without restarting (host playback restarts it).")
    add(f"lfo{n}.delay", CL, "DELAY", NX, f"délai du LFO {n}",
        "Silence du LFO au départ, de 0 à 10 s, avant qu'il ne commence à moduler.",
        f"LFO {n} delay", "How long the LFO stays silent at the start, from 0 to 10 s, before it begins to modulate.")
    add(f"lfo{n}.rise", CL, "RISE", NX, f"montée du LFO {n}",
        "Temps pour que le LFO atteigne toute son ampleur après DELAY, de 0 à 10 s.",
        f"LFO {n} rise", "Time for the LFO to reach its full depth after DELAY, from 0 to 10 s.")
    add(f"lfo{n}.smooth", CL, "SMOOTH", NX, f"lissage du LFO {n}",
        "Arrondit les angles de la forme, de 0 à 1 s : un carré ou un aléatoire tenu glissent au lieu de sauter.",
        f"LFO {n} smoothing", "Rounds off the shape's corners, from 0 to 1 s: a square or held random glides instead of jumping.")
    add(f"lfo{n}.oneshot", CL, "ONE SHOT", MC, f"cycle unique du LFO {n}",
        "ON : après chaque relance, le LFO fait un seul cycle puis garde sa dernière valeur, comme une enveloppe.",
        f"LFO {n} one shot", "ON: after each restart, the LFO runs a single cycle then holds its last value, like an envelope.")
    add(f"ui.sd.lfo_options.{n}", CL, "OPTIONS", "INTERRUPTEUR", f"options du LFO {n}",
        "Montre DELAY, RISE, SMOOTH et ONE SHOT à la place des réglages principaux du LFO ; un second clic revient.",
        f"LFO {n} options", "Shows DELAY, RISE, SMOOTH and ONE SHOT in place of the LFO's main controls; click again to go back.")
    add(f"ui.sd.lfo_screen.{n}", CL, "écran", "ÉCRAN DE LFO", f"écran du LFO {n}",
        "Montre la forme du LFO et sa position ; tirer l'onde la change en forme dessinée (CUSTOM), dont on déplace les points.",
        f"LFO {n} display", "Shows the LFO shape and its position; dragging the wave turns it into a drawn shape (CUSTOM) whose points you can move.")
    add(f"ui.sd.grip.lfo{n}", CL, "poignée", "POIGNÉE", f"poignée du LFO {n}",
        "À glisser sur un bouton pour que ce LFO le module.",
        f"LFO {n} handle", "Drag it onto a knob so this LFO modulates it.")

CRN = f"{MD} › RANDOM · CHAOS · FOLLOW"
add("ui.sd.grip.rnd_hold", CRN, "poignée", "POIGNÉE", "poignée de l'aléatoire tenu",
    "À glisser sur un bouton pour qu'il saute d'une valeur au hasard à l'autre, au rythme de S&H RATE.",
    "held random handle", "Drag it onto a knob to make it jump between random values, at the S&H RATE pace.")
add("ui.sd.grip.rnd_smooth", CRN, "poignée", "POIGNÉE", "poignée de l'aléatoire lissé",
    "À glisser sur un bouton pour qu'il glisse d'une valeur au hasard à l'autre, au rythme de SMOOTH.",
    "smooth random handle", "Drag it onto a knob to make it glide between random values, at the SMOOTH pace.")
add("ui.sd.grip.chaos", CRN, "poignée", "POIGNÉE", "poignée de la source chaotique",
    "À glisser sur un bouton pour qu'il suive un mouvement chaotique, imprévisible sans être un bruit.",
    "chaos source handle", "Drag it onto a knob to make it follow a chaotic motion, unpredictable but not noise.")
FOL = {1: ("le son de la table d'ondes", "the wavetable sound"), 2: ("le son du FM", "the FM sound"),
       3: ("le son mélangé, après la chaîne globale", "the mixed sound, after the global chain")}
for n, (sfr, sen) in FOL.items():
    add(f"fol{n}.attack", CRN, "ATK", NX, f"attaque du suiveur {n}",
        f"Vitesse à laquelle le suiveur {n} réagit quand {sfr} monte, de 0,5 ms à 1 s.",
        f"follower {n} attack", f"How fast follower {n} reacts when {sen} rises, from 0.5 ms to 1 s.")
    add(f"fol{n}.release", CRN, "REL", NX, f"relâchement du suiveur {n}",
        f"Vitesse à laquelle le suiveur {n} redescend quand {sfr} baisse, de 5 ms à 5 s.",
        f"follower {n} release", f"How fast follower {n} falls back when {sen} drops, from 5 ms to 5 s.")
    add(f"ui.sd.grip.fol{n}", CRN, "poignée", "POIGNÉE", f"poignée du suiveur {n}",
        "À glisser sur un bouton pour qu'il suive le volume " + ("du " + sfr[3:]) + ".",
        f"follower {n} handle", f"Drag it onto a knob to make it follow the level of {sen}.")


# ======================================================================================== SOUND DESIGN › MATRIX
# Tableau des liaisons (une rangée par liaison) et réseau de la matrice ; les cellules n'ont pas de bulle aujourd'hui (un
# seul composant dessiné) : le code des bulles en donnera une par colonne. Lu dans ui/MatrixPage.cpp,
# ui/Components.cpp (modSpan, modWithSpan), source/engine/Engine.cpp (évaluation) : quantité -100..+100 %, glisser
# horizontal (Maj : fin), double-clic : saisie, flèches : ±1 % ; MODE : Bipolar = de part et d'autre de la valeur,
# Unipolar = d'un côté ; CURVE : Linear, Exponential, Logarithmic, S-Curve, Stepped, Fold, Custom ; VIA : modulation
# x ((1 - part) + part x source) avec part 25, 50, 75 ou 100 % ; « … » : Smooth 0, 5, 20, 50, 200 ms, Audio rate,
# Lock (Randomize) = protégée de RANDOMIZE et MUTATE, Remove ; « + Add link » : source puis destination.
PAGE = "SOUND DESIGN / MATRIX"
MX = "MATRIX › tableau des liaisons"
FAM = "CELLULE DE MATRICE"
add("ui.mx.table", MX, "en-têtes du tableau", FAM, "tableau des liaisons",
    "Une rangée par liaison, dans l'ordre de la matrice ; choisir une rangée allume sa liaison dans le réseau, à droite.",
    "link table", "One row per link, in matrix order; choosing a row lights up its link in the network on the right.")
add("ui.mx.on", MX, "ON", FAM, "marche de la liaison",
    "Coupe la liaison ou la rétablit, sans la supprimer.",
    "link on/off", "Switches the link off or back on, without deleting it.")
add("ui.mx.source", MX, "SOURCE", FAM, "source de la liaison",
    "Les sources de modulation comprennent le MIDI, les enveloppes, les LFO, les signaux aléatoires, le chaos, les macros, les suiveurs, les enveloppes Y2 et TENSOR A à D.",
    "link source", "Modulation sources include MIDI, envelopes, LFOs, random signals, chaos, macros, followers, Y2 envelopes and TENSOR A to D.")
STATUT_REF["ui.mx.source"] = "validé par le propriétaire le 2026-12-14 (TENSOR T2 : « Oui, le valider (Recommandé) »)"
add("ui.mx.amount", MX, "AMOUNT", FAM, "quantité de la liaison",
    "Force et sens de la modulation, de -100 % à +100 %.",
    "link amount", "Strength and direction of the modulation, from -100% to +100%.")
add("ui.mx.dest", MX, "DESTINATION", FAM, "destination de la liaison",
    "Réglage modulé ; un clic sur son nom ouvre sa page et le montre, la flèche ▾ ouvre la liste des destinations.",
    "link destination", "The modulated control; click its name to open its page and show it, the ▾ arrow opens the list of destinations.")
add("ui.mx.mode", MX, "MODE", FAM, "sens de la liaison",
    "Bipolar : la modulation va de part et d'autre de la valeur du bouton ; Unipolar : d'un seul côté.",
    "link mode", "Bipolar: the modulation swings both ways around the knob's value; Unipolar: to one side only.")
add("ui.mx.curve", MX, "CURVE", FAM, "courbe de la liaison",
    "Façonne la réponse de la source : linéaire, exponentielle, logarithmique, en S, en marches, repliée ou dessinée (Custom).",
    "link curve", "Shapes how the source responds: linear, exponential, logarithmic, S-shaped, stepped, folded or drawn (Custom).")
add("ui.mx.via", MX, "VIA", FAM, "source qui dose la liaison",
    "Une seconde source fait varier la quantité : à 100 %, elle l'ouvre et la ferme en entier ; à 25 %, un peu ; None : aucune.",
    "link via source", "A second source varies the amount: at 100% it opens and closes it fully; at 25%, slightly; None: no via.")
add("ui.mx.more", MX, "…", FAM, "autres réglages de la liaison",
    "Smooth (lissage de 5 à 200 ms), Audio rate (modulation au rythme audio), Lock (protégée de RANDOMIZE) et Remove (supprimer).",
    "more link settings", "Smooth (5 to 200 ms smoothing), Audio rate (modulation at audio rate), Lock (protected from RANDOMIZE) and Remove (delete).")
add("ui.mx.add", MX, "+ Add link", FAM, "nouvelle liaison",
    "Crée une liaison : choisir sa source, puis sa destination.",
    "new link", "Creates a link: choose its source, then its destination.")


# ======================================================================================== ENGINEERING › VOICE / TUNING
# Les 18 réglages du registre rangés sous ENGINEERING ; textes par réglage, valables quelle que soit la mise en page de
# l'étape 7. Lu dans source/engine/Engine.cpp (noteOn, noteOff, updateF0) : MONO relance quand la note jouée change,
# LEGATO seulement sans note tenue ; priorité LAST, LOW, HIGH, retour sans relance au relâchement ; pitch bend 0..48
# demi-tons vers le haut et vers le bas ; la 4 de 400 à 480 Hz ; CUSTOM : désaccord par nom de note, en cents.
PAGE = "ENGINEERING / VOICE / TUNING"
VT = "ENGINEERING › VOICE / TUNING"
add("voice.mode", VT, "MODE", MC, "mode de voix",
    "MONO : chaque nouvelle note relance les enveloppes ; LEGATO : une note jouée pendant qu'une autre est tenue change la hauteur sans relancer.",
    "voice mode", "MONO: each new note restarts the envelopes; LEGATO: a note played while another is held changes the pitch without restarting.")
add("voice.priority", VT, "PRIORITY", MC, "priorité de note",
    "Note jouée quand plusieurs touches sont tenues : LAST la dernière, LOW la plus grave, HIGH la plus aiguë ; au relâchement, le son revient à une note encore tenue.",
    "note priority", "Which note plays when several keys are held: LAST the most recent, LOW the lowest, HIGH the highest; on release, the sound returns to a note still held.")
add("voice.bend_up", VT, "BEND UP", NX, "pitch bend vers le haut",
    "Écart obtenu en poussant la molette de pitch bend vers le haut, de 0 à 48 demi-tons.",
    "pitch bend up range", "How far the pitch bend wheel goes up, from 0 to 48 semitones.")
add("voice.bend_down", VT, "BEND DN", NX, "pitch bend vers le bas",
    "Écart obtenu en tirant la molette de pitch bend vers le bas, de 0 à 48 demi-tons.",
    "pitch bend down range", "How far the pitch bend wheel goes down, from 0 to 48 semitones.")
add("tune.a4", VT, "A4 REF", NX, "diapason",
    "Fréquence du la 4 (A4), de 400 à 480 Hz, 440 par défaut : tout l'instrument suit.",
    "A4 reference", "Frequency of A4, from 400 to 480 Hz, 440 by default: the whole instrument follows.")
add("tune.scale", VT, "SCALE", MC, "gamme",
    "EQUAL : tempérament égal ; CUSTOM : chaque nom de note, de C à B, prend son propre désaccord, pour les gammes non tempérées.",
    "scale", "EQUAL: equal temperament; CUSTOM: each note name, from C to B, takes its own detune, for non-tempered scales.")
for k, note in enumerate(["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]):
    add(f"tune.pc{k}", VT, note, NX, f"accord des notes {note}",
        f"Désaccorde toutes les notes {note}, de -100 à +100 cents, quand SCALE est sur CUSTOM.",
        f"{note} tuning", f"Detunes every {note}, from -100 to +100 cents, when SCALE is CUSTOM.")

# ======================================================================================== BARRE DU HAUT
# Commune à toutes les pages (ui/MainEditor.cpp) : presets, UNDO / REDO, message, crête, autonomie, QUALITY, DRONE,
# taille, INSPECTOR, PANIC ; onglets des espaces et de SOUND DESIGN. Les éléments qui montrent un état (UNDO, REDO,
# message, crête, autonomie) gardent leur donnée du moment sur une ligne d'état ajoutée par le code des bulles.
PAGE = "BARRE DU HAUT"
BH = "barre du haut"
ACT, SEL, SW, LST, AFF, TAB = "BOUTON D'ACTION", "LISTE", "INTERRUPTEUR", "LISTE", "AFFICHEUR", "ONGLET"
add("ui.bar.prev", BH, "‹", ACT, "preset précédent", "Charge le preset précédent de la liste.",
    "previous preset", "Loads the previous preset in the list.")
add("ui.bar.next", BH, "›", ACT, "preset suivant", "Charge le preset suivant de la liste.",
    "next preset", "Loads the next preset in the list.")
add("ui.bar.preset", BH, "(nom du preset)", AFF, "preset chargé", "Nom du preset chargé ; une étoile (*) signale une modification non enregistrée.",
    "current preset", "Name of the loaded preset; a star (*) marks unsaved changes.")
add("ui.bar.presets", BH, "PRESETS", ACT, "bibliothèque de presets", "Ouvre la bibliothèque de presets, dans ENGINEERING › PRESETS / STATE.",
    "preset library", "Opens the preset library, in ENGINEERING › PRESETS / STATE.")
add("ui.bar.save", BH, "SAVE…", ACT, "enregistrer un preset", "Enregistre le son comme preset : ouvre ENGINEERING › PRESETS / STATE, prêt pour le nom.",
    "save a preset", "Saves the sound as a preset: opens ENGINEERING › PRESETS / STATE, ready for the name.")
add("ui.bar.undo", BH, "UNDO", ACT, "annuler", "Annule la dernière modification ; son nom est donné en dessous.",
    "undo", "Undoes the last change; its name is shown below.")
add("ui.bar.redo", BH, "REDO", ACT, "rétablir", "Refait la dernière modification annulée ; son nom est donné en dessous.",
    "redo", "Redoes the last undone change; its name is shown below.")
add("ui.bar.status", BH, "(message)", AFF, "message du plugin", "Dernier message du plugin (preset chargé, liaison ajoutée…) ; le texte entier est donné en dessous.",
    "plugin message", "The plugin's latest message (preset loaded, link added…); the full text is shown below.")
add("ui.bar.peak", BH, "PEAK HOLD", AFF, "crête de sortie",
    "Crête la plus haute de la dernière seconde, en dBFS, à la sortie du plugin (après OUT GAIN, le limiteur et PANIC) ; un clic la remet à zéro.",
    "output peak", "Highest peak of the last second, in dBFS, at the plugin output (after OUT GAIN, the limiter and PANIC); click to reset.")
add("ui.bar.autonomy", BH, "AUTONOMY", AFF, "état des sons autonomes",
    "AUTHORIZED : les modules armés et DRONE peuvent sonner seuls ; SUSPENDED : ils attendent la lecture ou un clic ; REVOKED : coupés par PANIC ; ARMED : modules armés.",
    "autonomous sound status", "AUTHORIZED: armed modules and DRONE can sound on their own; SUSPENDED: they wait for playback or a click; REVOKED: cut by PANIC; ARMED: armed modules.")
add("ui.bar.authorize", BH, "AUTHORIZE", ACT, "autoriser les sons autonomes",
    "Les sons autonomes attendent (projet, preset ou PANIC) : un clic les autorise dans cette instance.",
    "authorize autonomous sounds", "Autonomous sounds are waiting (project, preset or PANIC): click to allow them in this instance.")
add("ui.bar.quality", BH, "QUALITY", LST, "qualité de calcul",
    "Eco, Normal ou High : plus haut, moins de repliement mais plus de calcul ; réglage de l'instance, enregistré avec le projet, pas avec les presets.",
    "processing quality", "Eco, Normal or High: higher gives less aliasing but more CPU; an instance setting, saved with the project, not with presets.")
add("ui.bar.drone", BH, "DRONE", SW, "drone",
    "ON : la note reste tenue sans clavier et le son continue ; ce clic autorise aussi les sons autonomes ; PANIC l'éteint.",
    "drone", "ON: the note stays held without the keyboard and the sound goes on; this click also allows autonomous sounds; PANIC switches it off.")
add("ui.bar.zoom", BH, "100%", LST, "taille de l'interface", "Agrandit ou réduit toute l'interface : 75, 100, 125 ou 150 %.",
    "interface size", "Enlarges or shrinks the whole interface: 75, 100, 125 or 150%.")
add("ui.bar.inspector", BH, "INSPECTOR", SW, "inspecteur",
    "Ouvre en bas le détail du réglage choisi : valeur réglée et valeur jouée, modulations, MIDI Learn, retour à la valeur par défaut.",
    "inspector", "Opens, at the bottom, the details of the selected control: set and played values, modulations, MIDI Learn, reset to default.")
add("ui.bar.panic", BH, "PANIC", ACT, "panique",
    "Coupe tout le son en un fondu rapide, éteint DRONE et retire l'autorisation des sons autonomes.",
    "panic", "Cuts all sound with a quick fade, switches DRONE off and withdraws the permission for autonomous sounds.")
add("ui.bar.tab.performance", BH, "PERFORMANCE", TAB, "page de jeu", "Les réglages pour jouer et sculpter le son en direct.",
    "performance page", "The controls for playing and shaping the sound live.")
add("ui.bar.tab.sound", BH, "SOUND DESIGN", TAB, "page de fabrication du son",
    "La fabrication du son en détail : moteurs, CROSS, chaînes de traitement, modulation et matrice.",
    "sound design page", "Sound making in detail: engines, CROSS, processing chains, modulation and matrix.")
add("ui.bar.tab.engineering", BH, "ENGINEERING", TAB, "page des outils",
    "Réseaux, banques, voix et accord, presets, MIDI et outils de contrôle.",
    "engineering page", "Networks, banks, voice and tuning, presets, MIDI and diagnostic tools.")
for key, lab, fr, en in (("engines", "ENGINES", "Tous les réglages de la table d'ondes et des quatre opérateurs FM, et leur matrice.",
                          "All the settings of the wavetable and the four FM operators, and their matrix."),
                         ("cross", "CROSS", "Les liaisons entre la table d'ondes et le FM, et leur mélange audio.",
                          "The links between the wavetable and the FM, and their audio blend."),
                         ("process", "PROCESS", "Les filtres et les destructions des chaînes WT, FM et globale, et la sortie.",
                          "The filters and destructions of the WT, FM and global chains, and the output."),
                         ("modulation", "MODULATION", "Enveloppes, LFO, sources aléatoires, chaos et suiveurs.",
                          "Envelopes, LFOs, random sources, chaos and followers."),
                         ("matrix", "MATRIX", "Toutes les liaisons de modulation dans un tableau, avec leur réseau.",
                          "All the modulation links in a table, with their network.")):
    add(f"ui.sd.tab.{key}", "SOUND DESIGN (onglets)", lab, TAB, f"onglet {lab}", fr, f"{lab} tab", en)

# ======================================================================================== PERFORMANCE (écrans)
# Phase de code (2026-12-05) : le relevé de couverture (SBD_R2P_PROBE) trouve cinq éléments de PERFORMANCE qui ont une
# infobulle ou prennent le focus et n'avaient pas de texte : le prisme, l'onde FM, la figure CROSS, le moniteur et son
# sélecteur. Lus dans le code : ui/PerfScreens.cpp (PrismScreen, FmWaveScreen, CrossFigure), ui/Monitors.cpp (ScopeView,
# ModeSelector) ; libellés lus sur l'écran (titres des cadres, titre du HUD de la figure).
PAGE = "PERFORMANCE / ÉCRANS"
# R2-T : texte revu pour la vue 3D (validé par le propriétaire le 2026-12-05 à 23 h 00)
add("ui.perf.prism", "WAVETABLE // PRISM", "PRISM", "ÉCRAN TOURNANT", "prisme de la table d'ondes",
    "La forme d'onde à la position jouée et ses 16 premiers harmoniques, tels que la banque les contient, en 3D : la forme devant, les harmoniques en profondeur, le plan marque la position X ; WT Z n'y figure pas.",
    "wavetable prism",
    "The waveform at the played position and its first 16 harmonics, as stored in the bank, in 3D: the shape in front, the harmonics in depth, the plane marks the X position; WT Z is not shown.")
STATUT_REF["ui.perf.prism"] = ("validé par le propriétaire le 2026-12-05 à 01 h 40 (R2-P, écrans de PERFORMANCE) ; texte revu pour la vue 3D, "
                               "validé le 2026-12-05 à 23 h 00 (R2-T : « Oui, tout valider (Recommandé) »)")
add("ui.perf.fm_wave", "FM // WAVE", "FM WAVE", "ÉCRAN TOURNANT", "onde du FM",
    "Le son du moteur FM à la sortie du réseau (avant enveloppe, filtres et distorsion), sur deux périodes de la note jouée ; trait fin : une sinusoïde à sa hauteur.",
    "FM wave",
    "The FM engine sound at the network output (before envelope, filters and distortion), over two periods of the played note; thin line: a sine at its pitch.")
add("ui.perf.cross_figure", "SYMBIOTIC CORE", "WT × FM", "PAVÉ CROSS", "figure CROSS",
    "Le moteur WT en largeur face au moteur FM en hauteur, mesurés à la sortie du réseau sur deux périodes de la note ; le pavé règle WT>FM en largeur et FM>WT en hauteur.",
    "CROSS figure",
    "The WT engine across against the FM engine up, measured at the network output over two periods of the note; the pad sets WT>FM across and FM>WT up.")
add("ui.perf.monitor", "MONITOR", "MONITOR", "ÉCRAN", "moniteur de sortie",
    "Le son final du plugin (après OUT GAIN, le limiteur et PANIC), en mono : sa forme en SCOPE, son spectre en SPECTRUM, à titre indicatif.",
    "output monitor",
    "The plugin's final sound (after OUT GAIN, the limiter and PANIC), in mono: its waveform in SCOPE, its spectrum in SPECTRUM, as a guide.")
add("ui.perf.monitor_mode", "MONITOR", "SCOPE / SPECTRUM", "SÉLECTEUR À SEGMENTS", "affichage du moniteur",
    "Choisit ce que montre le moniteur : SCOPE, la forme du son de sortie ; SPECTRUM, son spectre.",
    "monitor view",
    "Chooses what the monitor shows: SCOPE, the output sound's waveform; SPECTRUM, its spectrum.")

# ======================================================================================== ENGINEERING / BANK LAB
# R2-R (étape 6, INC-21) : nouvelle page BANK LAB (ui/BankLab.cpp ; maquettes validées le 2026-12-05 à 7 h 55). Textes lus
# dans le code : APPLY = une banque « nom * » en un pas d'UNDO (BankLabPage::apply, setBank) ; INSERT = copie, 64 places,
# 16 tables (BankDraft::insert) ; DELETE garde au moins une colonne et une table ; IMPORT = bankFromCycles (cycles de
# CYCLE échantillons, jusqu'à 64 x 16) ; EXPORT = formes brutes de la banque active ; SEED n'agit que sur Random Spectra
# (generateProcedural) ; chaque forme est jouée à plein niveau (WtBank::build, normalisation par forme).
PAGE = "ENGINEERING / BANK LAB"
CB, CS, CD, CN, CL = "BANK LAB // BANK", "BANK LAB // SHAPES", "BANK LAB // DRAW", "BANK LAB // NEW BANK", "BANK LAB // LIBRARY"
add("ui.eng.bank.bank", CB, "BANK", "LISTE", "banque active",
    "Choisit la banque de formes que joue la table d'ondes (la même liste que dans SOUND DESIGN) ; un changement compte comme un pas d'UNDO.",
    "active bank",
    "Chooses the bank of shapes the wavetable plays (the same list as in SOUND DESIGN); a change counts as one UNDO step.")
add("ui.eng.bank.import", CB, "IMPORT WAV…", "ACTION", "importer un fichier WAV",
    "Découpe un fichier WAV en formes de la longueur choisie dans CYCLE (jusqu'à 64 × 16) et en fait la banque active, en un pas d'UNDO.",
    "import a WAV file",
    "Cuts a WAV file into shapes of the length set in CYCLE (up to 64 × 16) and makes them the active bank, in one UNDO step.")
add("ui.eng.bank.cycle", CB, "CYCLE", "LISTE", "longueur d'une forme à l'import",
    "Nombre d'échantillons d'une forme dans le fichier à importer (2048 pour la plupart des tables d'ondes).",
    "shape length on import",
    "Number of samples in one shape of the file to import (2048 for most wavetables).")
add("ui.eng.bank.export", CB, "EXPORT WAV…", "ACTION", "exporter la banque en WAV",
    "Enregistre les formes de la banque active dans un fichier WAV, telles quelles ; les changements pas encore appliqués n'y sont pas.",
    "export the bank as WAV",
    "Saves the shapes of the active bank to a WAV file, as they are; changes not applied yet are not included.")
add("ui.eng.bank.revert", CB, "REVERT", "ACTION", "abandonner le brouillon",
    "Oublie les changements pas encore appliqués et revient aux formes de la banque active.",
    "drop the draft",
    "Forgets the changes not applied yet and goes back to the shapes of the active bank.")
add("ui.eng.bank.apply", CB, "APPLY", "ACTION", "appliquer le brouillon",
    "Fait entendre tous les changements : ils deviennent une nouvelle banque « nom * », en un seul pas d'UNDO.",
    "apply the draft",
    "Makes all the changes heard: they become a new bank \"name *\", in a single UNDO step.")
add("ui.eng.bank.shape", CS, "SHAPES", "VIGNETTES", "forme de la banque",
    "Une vignette par forme : rangée = table (WT Y), colonne = place dans la table (WT X) ; point jaune : changée, pas encore appliquée ; ▶ : forme lue aux valeurs de base de WT X et WT Y.",
    "bank shape",
    "One thumbnail per shape: row = table (WT Y), column = place in the table (WT X); yellow dot: changed, not applied yet; ▶: shape played at the base values of WT X and WT Y.")
add("ui.eng.bank.column", CS, "1, 2, 3…", "VIGNETTES", "colonne de formes",
    "La même place dans toutes les tables : un clic la choisit, un glisser la déplace.",
    "column of shapes",
    "The same place in every table: a click chooses it, a drag moves it.")
add("ui.eng.bank.table", CS, "TABLE 1, 2…", "VIGNETTES", "table de formes",
    "Une rangée de la banque (WT Y) : un clic la choisit, un glisser la déplace.",
    "table of shapes",
    "One row of the bank (WT Y): a click chooses it, a drag moves it.")
add("ui.eng.bank.copy", CS, "COPY", "ACTION", "copier les formes",
    "Garde les formes choisies pour PASTE.",
    "copy shapes",
    "Keeps the chosen shapes for PASTE.")
add("ui.eng.bank.paste", CS, "PASTE", "ACTION", "coller les formes",
    "Remplace les formes, à partir de celle choisie, par les formes copiées ; la banque garde sa taille.",
    "paste shapes",
    "Replaces the shapes, from the chosen one onward, with the copied shapes; the bank keeps its size.")
add("ui.eng.bank.insert", CS, "INSERT", "ACTION", "insérer une copie",
    "Ajoute juste après une copie des colonnes choisies, dans toutes les tables (64 formes par table au plus), ou des tables choisies (16 au plus).",
    "insert a copy",
    "Adds right after a copy of the chosen columns, in every table (64 shapes per table at most), or of the chosen tables (16 at most).")
add("ui.eng.bank.delete", CS, "DELETE", "ACTION", "supprimer",
    "Retire les colonnes choisies dans toutes les tables, ou les tables choisies ; il reste toujours au moins une colonne et une table.",
    "delete",
    "Removes the chosen columns from every table, or the chosen tables; at least one column and one table always remain.")
add("ui.eng.bank.draw", CD, "DRAW", "ÉCRAN DE DESSIN", "dessin de la forme",
    "La forme choisie en grand : le trait ne change que ce qu'il touche ; en gris, la forme d'avant vos changements. Chaque forme est jouée à plein niveau.",
    "shape drawing",
    "The chosen shape, large: a stroke only changes what it touches; in grey, the shape before your changes. Every shape plays at full level.")
add("ui.eng.bank.previous", CD, "‹", "ACTION", "forme précédente",
    "Montre dans DRAW la forme d'avant (les tables lues dans l'ordre).",
    "previous shape",
    "Shows the previous shape in DRAW (tables read in order).")
add("ui.eng.bank.next", CD, "›", "ACTION", "forme suivante",
    "Montre dans DRAW la forme d'après.",
    "next shape",
    "Shows the next shape in DRAW.")
add("ui.eng.bank.tool.pencil", CD, "PENCIL", "SÉLECTEUR À SEGMENTS", "crayon",
    "Dessine à main levée ; avec Maj, une ligne plate à la hauteur du premier point.",
    "pencil",
    "Draws freehand; with Shift, a flat line at the height of the first point.")
add("ui.eng.bank.tool.line", CD, "LINE", "SÉLECTEUR À SEGMENTS", "ligne",
    "Appuyer, tirer, lâcher : un segment droit.",
    "line",
    "Press, drag, release: a straight segment.")
add("ui.eng.bank.grid", CD, "GRID", "LISTE", "grille de dessin",
    "Cases en largeur × niveaux en hauteur, tracées sur la forme ; avec SNAP, le dessin s'y accroche.",
    "drawing grid",
    "Columns across × levels up, drawn over the shape; with SNAP, drawing locks onto it.")
add("ui.eng.bank.snap", CD, "SNAP", "INTERRUPTEUR", "accroche à la grille",
    "Le crayon pose des marches sur la grille ; la ligne part et arrive sur ses croisements.",
    "snap to grid",
    "The pencil lays steps on the grid; the line starts and ends on its crossings.")
add("ui.eng.bank.sine", CD, "SINE", "ACTION", "sinusoïde",
    "Remplace la forme choisie par une sinusoïde.",
    "sine",
    "Replaces the chosen shape with a sine.")
add("ui.eng.bank.clear", CD, "CLEAR", "ACTION", "effacer",
    "Remplace la forme choisie par une ligne plate : une forme muette.",
    "clear",
    "Replaces the chosen shape with a flat line: a silent shape.")
add("ui.eng.bank.invert", CD, "INVERT", "ACTION", "inverser",
    "Retourne la forme choisie de haut en bas.",
    "invert",
    "Flips the chosen shape upside down.")
add("ui.eng.bank.reverse", CD, "REVERSE", "ACTION", "à l'envers",
    "Fait lire la forme choisie de la fin vers le début.",
    "reverse",
    "Makes the chosen shape play from end to start.")
add("ui.eng.bank.recipe", CN, "Harmonic Tilt…", "LISTE", "recette",
    "Façon de calculer la nouvelle banque : Harmonic Tilt (harmoniques de plus en plus nombreux), Pulse Width (impulsions de plus en plus étroites), Random Spectra (spectres tirés au hasard), Formant (voyelles), Fold (sinusoïde repliée). Les formes changent d'une colonne à l'autre et d'une table à l'autre.",
    "recipe",
    "How the new bank is computed: Harmonic Tilt (more and more harmonics), Pulse Width (narrower and narrower pulses), Random Spectra (random spectra), Formant (vowels), Fold (folded sine). Shapes change from column to column and from table to table.")
add("ui.eng.bank.recipe_size", CN, "16 × 4", "LISTE", "taille de la nouvelle banque",
    "Formes par table × tables : 16 × 1, 16 × 4 ou 64 × 16.",
    "size of the new bank",
    "Shapes per table × tables: 16 × 1, 16 × 4 or 64 × 16.")
add("ui.eng.bank.seed", CN, "SEED", "CURSEUR", "graine",
    "Numéro du tirage de Random Spectra : la même graine redonne la même banque ; sans effet sur les autres recettes.",
    "seed",
    "Draw number for Random Spectra: the same seed gives the same bank again; no effect on the other recipes.")
add("ui.eng.bank.intensity", CN, "INTENSITY", "CURSEUR", "intensité",
    "Force de la recette, de 0 à 1.",
    "intensity",
    "Strength of the recipe, from 0 to 1.")
add("ui.eng.bank.create", CN, "CREATE", "ACTION", "créer la banque",
    "Calcule une nouvelle banque avec la recette, la taille, la graine et l'intensité, et la rend active, en un pas d'UNDO.",
    "create the bank",
    "Computes a new bank from the recipe, size, seed and intensity, and makes it active, in one UNDO step.")
add("ui.eng.bank.library_name", CL, "bank name", "CHAMP DE TEXTE", "nom dans la bibliothèque",
    "Nom sous lequel SAVE TO LIBRARY range la banque active ; vide : son nom actuel.",
    "name in the library",
    "Name under which SAVE TO LIBRARY stores the active bank; empty: its current name.")
add("ui.eng.bank.save_library", CL, "SAVE TO LIBRARY", "ACTION", "ranger dans la bibliothèque",
    "Range la banque active sur cet ordinateur, pour la rouvrir dans d'autres projets ; les changements pas encore appliqués n'y sont pas.",
    "save to the library",
    "Stores the active bank on this computer, to open it again in other projects; changes not applied yet are not included.")
add("ui.eng.bank.library_list", CL, "LIBRARY", "LISTE", "banques de la bibliothèque",
    "Les banques rangées sur cet ordinateur ; OPEN rend active celle choisie.",
    "banks in the library",
    "The banks stored on this computer; OPEN makes the chosen one active.")
add("ui.eng.bank.open", CL, "OPEN", "ACTION", "ouvrir",
    "Rend active la banque choisie dans la bibliothèque, en un pas d'UNDO.",
    "open",
    "Makes the bank chosen in the library active, in one UNDO step.")

# R2-S (étape 7, phase S-4) : bulles du reste d'ENGINEERING et de l'INSPECTOR, rédigées le 2026-12-05 sur décision du
# propriétaire (« Bulles d'ENGINEERING (Recommandé) », réponse lue à 18 h 55). Comportements lus dans le code
# (EngineeringView.cpp, NeuralViews.cpp, MainEditor.cpp, PresetOps.cpp, PluginProcessor.cpp). À relire : rien n'entre
# dans le plugin avant validation. Textes déjà validés repris tels quels (même commande, même effet) : TOPOLOGY… de
# FM NETWORK (ui.sd.topology) ; SOURCE, CURVE et ON des liaisons de MODULATION (ui.mx.source, ui.mx.curve, ui.mx.on).
S4_STATUT = ("validé par le propriétaire le 2026-12-05 à 19 h 50 (R2-S, phase S-4, ENGINEERING et INSPECTOR : "
             "« Oui, tout valider (Recommandé) »)")
for _p in ("ENGINEERING / ONGLETS", "ENGINEERING / FM NETWORK · CROSS NETWORK", "ENGINEERING / MODULATION", "ENGINEERING / SETUP",
           "ENGINEERING / TOOLS", "INSPECTOR"):
    STATUT[_p] = S4_STATUT

PAGE = "ENGINEERING / ONGLETS"
C = "ENGINEERING // ONGLETS"
add("ui.eng.tab.fm", C, "FM NETWORK", "ONGLET", "onglet FM NETWORK",
    "Le réseau des quatre opérateurs FM et de la table d'ondes : tirer d'un point à un autre pour les relier, régler la profondeur de chaque liaison.",
    "FM NETWORK tab",
    "The network of the four FM operators and the wavetable: drag from one point to another to link them, set the depth of each link.")
add("ui.eng.tab.cross", C, "CROSS NETWORK", "ONGLET", "onglet CROSS NETWORK",
    "Les liaisons croisées entre la table d'ondes et les opérateurs FM, en réseau ou en liste.",
    "CROSS NETWORK tab",
    "The cross links between the wavetable and the FM operators, as a network or a list.")
add("ui.eng.tab.modulation", C, "MODULATION", "ONGLET", "onglet MODULATION",
    "Toutes les liaisons de modulation, en réseau ou en tableau ; + LINK en ajoute une.",
    "MODULATION tab",
    "All modulation links, as a network or a table; + LINK adds one.")
add("ui.eng.tab.banklab", C, "BANK LAB", "ONGLET", "onglet BANK LAB",
    "Les formes de la banque en vignettes : les déplacer, les copier, les redessiner, puis APPLY pour les entendre.",
    "BANK LAB tab",
    "The bank's shapes as thumbnails: move, copy or redraw them, then APPLY to hear them.")
add("ui.eng.tab.setup", C, "SETUP", "ONGLET", "onglet SETUP",
    "Jeu des notes, accordage, presets, MIDI Learn et captures.",
    "SETUP tab",
    "Note playing, tuning, presets, MIDI Learn and captures.")
add("ui.eng.tab.tools", C, "TOOLS", "ONGLET", "onglet TOOLS",
    "RANDOMIZE pour tirer de nouveaux sons, DIAGNOSTICS pour voir ce que fait le plugin.",
    "TOOLS tab",
    "RANDOMIZE to draw new sounds, DIAGNOSTICS to see what the plugin is doing.")

PAGE = "ENGINEERING / FM NETWORK · CROSS NETWORK"
C = "FM NETWORK · CROSS NETWORK"
add("ui.eng.net.view.graph", C, "GRAPH", "ONGLET", "vue en réseau",
    "Les sources du son en points, les liaisons en flèches ; tirer d'un point à un autre pour relier.",
    "network view",
    "Sound sources as points, links as arrows; drag from one point to another to link.")
add("ui.eng.net.view.list", C, "LIST", "ONGLET", "vue en liste",
    "Une rangée par liaison possible, avec sa profondeur et CONNECT ou REMOVE.",
    "list view",
    "One row per possible link, with its depth and CONNECT or REMOVE.")
add("ui.eng.net.state.all", C, "ALL", "ONGLET", "toutes les liaisons",
    "Montre toutes les liaisons ; dans le réseau, les liaisons libres n'apparaissent qu'avec SHOW FREE.",
    "all links",
    "Shows all links; in the network, free links appear only with SHOW FREE.")
add("ui.eng.net.state.connected", C, "CONNECTED", "ONGLET", "liaisons faites",
    "Ne montre que les liaisons qui existent.",
    "connected links",
    "Shows only the links that exist.")
add("ui.eng.net.state.free", C, "FREE", "ONGLET", "liaisons libres",
    "Ne montre que les liaisons possibles pas encore faites.",
    "free links",
    "Shows only the possible links not made yet.")
add("ui.eng.net.state.loops", C, "LOOPS", "ONGLET", "boucles",
    "Ne montre que les liaisons qui reviennent en arrière dans le réseau ; elles jouent avec un très léger retard (Feedback delay, dans DIAGNOSTICS).",
    "loops",
    "Shows only the links that go back in the network; they play with a very slight delay (Feedback delay, in DIAGNOSTICS).")
add("ui.eng.net.show_free", C, "SHOW FREE", "INTERRUPTEUR", "montrer les liaisons libres",
    "Allumé : le réseau montre aussi les liaisons possibles pas encore faites.",
    "show free links",
    "On: the network also shows the possible links not made yet.")
add("ui.eng.net.filter", C + " · MODULATION", "Filter source / dest…", "CHAMP DE TEXTE", "filtre par nom",
    "Ne garde que les liaisons dont la source ou la destination contient ce texte ; vide : toutes.",
    "name filter",
    "Keeps only the links whose source or destination contains this text; empty: all of them.")
add("ui.eng.net.connect", C, "CONNECT", "BOUTON D'ACTION", "relier",
    "Fait cette liaison, en un pas d'UNDO.",
    "connect",
    "Makes this link, in one UNDO step.")
add("ui.eng.net.remove", C, "REMOVE", "BOUTON D'ACTION", "défaire la liaison",
    "Défait cette liaison, en un pas d'UNDO ; sa profondeur reste réglée pour la prochaine fois.",
    "remove the link",
    "Removes this link, in one UNDO step; its depth stays set for next time.")
add("ui.eng.net.edit_depth", C + " · MODULATION", "EDIT DEPTH (Enter)", "BOUTON D'ACTION", "taper la profondeur",
    "Ouvre la saisie de la profondeur de la liaison choisie (touche Entrée).",
    "type the depth",
    "Opens the entry of the selected link's depth (Return key).")

PAGE = "ENGINEERING / MODULATION"
C = "MODULATION"
add("ui.eng.mod.view.neural", C, "NEURAL", "ONGLET", "vue en réseau",
    "Les sources de modulation et les réglages modulés en points, reliés par les liaisons.",
    "network view",
    "Modulation sources and modulated controls as points, joined by the links.")
add("ui.eng.mod.view.table", C, "TABLE", "ONGLET", "vue en tableau",
    "Une rangée par liaison avec tous ses réglages ; en haut, le choix d'une nouvelle liaison.",
    "table view",
    "One row per link with all its settings; at the top, the choice of a new link.")
add("ui.eng.mod.state.all", C, "ALL", "ONGLET", "toutes les liaisons",
    "Montre toutes les liaisons de modulation.",
    "all links",
    "Shows all modulation links.")
add("ui.eng.mod.state.active", C, "ACTIVE", "ONGLET", "liaisons qui agissent",
    "Ne montre que les liaisons qui modulent vraiment leur réglage.",
    "working links",
    "Shows only the links that really modulate their control.")
add("ui.eng.mod.state.inactive", C, "INACTIVE", "ONGLET", "liaisons sans effet",
    "Ne montre que les liaisons coupées ou impossibles (sans source, réglage qui ne se module pas…).",
    "links without effect",
    "Shows only the links switched off or not possible (no source, control that cannot be modulated…).")
add("ui.eng.mod.state.modulated", C, "MODULATED", "ONGLET", "réglages en mouvement",
    "Ne montre que les liaisons dont le réglage est modulé en ce moment.",
    "moving controls",
    "Shows only the links whose control is being modulated right now.")
add("ui.eng.mod.link", C, "+ LINK", "BOUTON D'ACTION", "nouvelle liaison",
    "Ouvre la vue TABLE sur le choix d'une nouvelle liaison : source, destination, puis + LINK.",
    "new link",
    "Opens the TABLE view on the choice of a new link: source, destination, then + LINK.")
add("ui.eng.mod.new.dest", C + " // TABLE", "(destination)", "LISTE", "destination de la nouvelle liaison",
    "Réglage à moduler ; ← INSPECTOR y met celui que montre l'Inspector.",
    "destination of the new link",
    "Control to modulate; ← INSPECTOR puts in the one shown in the Inspector.")
add("ui.eng.mod.from_inspector", C + " // TABLE", "← INSPECTOR", "BOUTON D'ACTION", "réglage de l'Inspector",
    "Prend comme destination le réglage montré dans l'Inspector.",
    "control from the Inspector",
    "Takes the control shown in the Inspector as the destination.")
add("ui.eng.mod.rate", C + " · INSPECTOR", "Control / Audio", "LISTE", "cadence de la modulation",
    "Control : calculée par petits blocs ; Audio : à chaque échantillon, plus fine mais plus coûteuse en calcul.",
    "modulation rate",
    "Control: computed in small blocks; Audio: at every sample, finer but more costly to compute.")
add("ui.eng.mod.new.depth", C + " // TABLE", "(quantité)", "CURSEUR", "quantité de départ",
    "Force et sens de la nouvelle liaison, de -1 à +1.",
    "starting amount",
    "Strength and direction of the new link, from -1 to +1.")
add("ui.eng.mod.add", C + " // TABLE", "+ LINK", "BOUTON D'ACTION", "créer la liaison",
    "Crée la liaison choisie sur cette rangée, en un pas d'UNDO ; rien ne se passe si cette source module déjà ce réglage.",
    "create the link",
    "Creates the link chosen on this row, in one UNDO step; nothing happens if this source already modulates this control.")
add("ui.eng.mod.row.dest", C + " // TABLE", "› (destination)", "BOUTON D'ACTION", "destination de la liaison",
    "Réglage modulé par cette liaison ; un clic l'ouvre dans l'Inspector.",
    "link destination",
    "Control modulated by this link; a click opens it in the Inspector.")
add("ui.eng.mod.depth", C, "Depth", "CURSEUR", "quantité de la liaison",
    "Force et sens de la modulation, de -1 à +1 ; double-clic : 0.",
    "link amount",
    "Strength and direction of the modulation, from -1 to +1; double-click: 0.")
add("ui.eng.mod.via", C + " // TABLE", "Via", "LISTE", "source qui dose la liaison",
    "Une seconde source fait varier la quantité de la liaison ; (none) : aucune.",
    "link via source",
    "A second source varies the amount of the link; (none): none.")
add("ui.eng.mod.lock", C, "LOCK", "INTERRUPTEUR", "protéger la liaison",
    "Allumé : RANDOMIZE et MUTATE ne changent pas cette liaison.",
    "protect the link",
    "On: RANDOMIZE and MUTATE leave this link alone.")
add("ui.eng.mod.remove", C, "REMOVE", "BOUTON D'ACTION", "supprimer la liaison",
    "Supprime cette liaison et ses réglages, en un pas d'UNDO.",
    "delete the link",
    "Deletes this link and its settings, in one UNDO step.")
add("ui.eng.mod.curve_edit", C + " // TABLE", "CURVE", "BOUTON D'ACTION", "dessiner la courbe",
    "Ouvre l'éditeur pour dessiner la courbe de cette liaison ; elle passe alors en Custom.",
    "draw the curve",
    "Opens the editor to draw this link's curve; it then becomes Custom.")

PAGE = "ENGINEERING / SETUP"
C = "SETUP // PRESETS"
add("ui.eng.presets.list", C, "Presets", "LISTE", "presets",
    "Les presets d'usine (factory) et les vôtres ; une étoile marque un favori. En choisir un, puis LOAD.",
    "presets",
    "Factory presets and your own; a star marks a favorite. Pick one, then LOAD.")
add("ui.eng.presets.load", C, "LOAD", "BOUTON D'ACTION", "charger",
    "Charge le preset choisi dans la liste, en un pas d'UNDO.",
    "load",
    "Loads the preset chosen in the list, in one UNDO step.")
add("ui.eng.presets.favorite", C, "FAVORITE", "BOUTON D'ACTION", "favori",
    "Marque le preset choisi comme favori, ou retire la marque.",
    "favorite",
    "Marks the chosen preset as a favorite, or removes the mark.")
add("ui.eng.presets.name", C, "preset name", "CHAMP DE TEXTE", "nom du preset",
    "Nom sous lequel SAVE enregistre le son actuel.",
    "preset name",
    "Name under which SAVE stores the current sound.")
add("ui.eng.presets.tags", C, "Tags, comma separated", "CHAMP DE TEXTE", "étiquettes",
    "Mots pour retrouver le preset, séparés par des virgules (par exemple : bass, metal).",
    "tags",
    "Words to find the preset again, separated by commas (for example: bass, metal).")
add("ui.eng.presets.save", C, "SAVE", "BOUTON D'ACTION", "enregistrer",
    "Enregistre le son actuel dans vos presets, sur cet ordinateur, avec ce nom et ces étiquettes.",
    "save",
    "Stores the current sound in your presets, on this computer, with this name and these tags.")
add("ui.eng.presets.restore_drone", C, "RESTORE DRONE WITH THE PROJECT", "INTERRUPTEUR", "rétablir le drone avec le projet",
    "Allumé : à l'ouverture du projet, le réglage du drone revient tel qu'il était ; le drone ne rejoue qu'une fois autorisé.",
    "restore the drone with the project",
    "On: when the project opens, the drone setup comes back as it was; the drone plays again only once authorized.")
C = "SETUP // MIDI LEARN"
add("ui.eng.midi.learn", C, "LEARN", "BOUTON D'ACTION", "apprendre un bouton MIDI",
    "Attend un bouton ou un fader de votre contrôleur MIDI pour le réglage montré dans l'Inspector ; il suffit de le bouger.",
    "learn a MIDI control",
    "Waits for a knob or a fader of your MIDI controller for the control shown in the Inspector; just move it.")
add("ui.eng.midi.cancel", C, "CANCEL", "BOUTON D'ACTION", "annuler l'apprentissage",
    "Arrête d'attendre ; rien n'est affecté.",
    "cancel learning",
    "Stops waiting; nothing is assigned.")
add("ui.eng.midi.row", C, "CC… › réglage — remove", "BOUTON D'ACTION", "affectation MIDI",
    "Ce bouton de votre contrôleur MIDI commande ce réglage, dans tous vos projets ; un clic retire l'affectation.",
    "MIDI assignment",
    "This knob of your MIDI controller moves this control, in all your projects; a click removes the assignment.")
C = "SETUP // CAPTURES"
add("ui.eng.captures.now", C, "CAPTURE NOW", "BOUTON D'ACTION", "capturer maintenant",
    "Garde le son retenu par D2 et S2 dans les six destructions (WT1 à GL2), avec le preset et le projet ; il rejoue une fois leur armement autorisé.",
    "capture now",
    "Keeps the sound held by D2 and S2 in the six destructions (WT1 to GL2), with the preset and the project; it plays again once their arming is authorized.")
add("ui.eng.captures.clear", C, "CLEAR WT1 … GL2", "BOUTON D'ACTION", "effacer la capture",
    "Efface la capture gardée pour cet emplacement de destruction.",
    "clear the capture",
    "Erases the capture kept for this destruction slot.")

PAGE = "ENGINEERING / TOOLS"
C = "TOOLS // RANDOMIZE"
add("ui.eng.random.profile", C, "Profile", "LISTE", "caractère des tirages",
    "Controlled reste près des réglages d'usine, Industrial va plus loin (par défaut), Experimental et Custom utilisent toute la course des réglages.",
    "draw character",
    "Controlled stays near the factory settings, Industrial goes further (default), Experimental and Custom use the full range of the controls.")
add("ui.eng.random.intensity", C, "Intensity", "CURSEUR", "ampleur",
    "Ampleur des changements de RANDOMIZE, MUTATE et EVOLVE : à 0, rien ne bouge ; à 1, l'ampleur entière.",
    "amount",
    "Amount of change for RANDOMIZE, MUTATE and EVOLVE: at 0 nothing moves; at 1 the full amount.")
add("ui.eng.random.randomize", C, "RANDOMIZE", "BOUTON D'ACTION", "tirer un nouveau son",
    "Tire au hasard de nouveaux réglages dans les familles cochées, sauf les réglages verrouillés ; UNDO revient au son d'avant.",
    "draw a new sound",
    "Draws new settings at random in the checked families, except locked controls; UNDO goes back to the previous sound.")
add("ui.eng.random.mutate", C, "MUTATE", "BOUTON D'ACTION", "varier le son",
    "Fait de petits changements autour du son actuel, dans les familles cochées, sauf les réglages verrouillés ; UNDO revient en arrière.",
    "vary the sound",
    "Makes small changes around the current sound, in the checked families, except locked controls; UNDO goes back.")
add("ui.eng.random.family", C, "Wavetable, FM, CROSS…", "INTERRUPTEUR", "famille de réglages",
    "Cochée : RANDOMIZE, MUTATE et EVOLVE peuvent changer les réglages de cette famille ; décochée : ils n'y touchent pas.",
    "family of controls",
    "Checked: RANDOMIZE, MUTATE and EVOLVE may change the controls of this family; unchecked: they leave them alone.")
add("ui.eng.random.topology", C, "Topology", "INTERRUPTEUR", "liaisons des réseaux",
    "Cochée : RANDOMIZE et MUTATE peuvent aussi changer les liaisons des réseaux ; décochée par défaut.",
    "network links",
    "Checked: RANDOMIZE and MUTATE may also change the network links; unchecked by default.")
add("ui.eng.random.evolve_mode", C, "Anchored / Drift", "LISTE", "façon d'évoluer",
    "Anchored : le son revient sans cesse vers son point de départ ; Drift : il s'en éloigne librement, dans des limites.",
    "way of evolving",
    "Anchored: the sound keeps coming back toward its starting point; Drift: it wanders away freely, within limits.")
add("ui.eng.random.evolve_rate", C, "Evolve rate (Hz)", "CURSEUR", "vitesse d'EVOLVE",
    "Vitesse des changements d'EVOLVE, de 0,01 à 2 Hz.",
    "EVOLVE speed",
    "Speed of EVOLVE's changes, from 0.01 to 2 Hz.")
add("ui.eng.random.evolve", C, "EVOLVE", "BOUTON D'ACTION", "faire évoluer le son",
    "Fait bouger le son lentement et sans fin, par-dessus ses réglages, sans les changer ; KEEP garde le son atteint.",
    "evolve the sound",
    "Moves the sound slowly and endlessly, on top of its settings, without changing them; KEEP keeps the sound reached.")
add("ui.eng.random.stop", C, "STOP", "BOUTON D'ACTION", "arrêter EVOLVE",
    "Arrête EVOLVE : le son revient à ses réglages ; KEEP peut encore garder le dernier son atteint.",
    "stop EVOLVE",
    "Stops EVOLVE: the sound goes back to its settings; KEEP can still keep the last sound reached.")
add("ui.eng.random.back", C, "BACK TO START", "BOUTON D'ACTION", "revenir au départ",
    "Efface les écarts d'EVOLVE : le son repart de ses réglages.",
    "back to start",
    "Clears EVOLVE's offsets: the sound starts again from its settings.")
add("ui.eng.random.keep", C, "KEEP", "BOUTON D'ACTION", "garder",
    "Écrit dans les réglages le son atteint par EVOLVE, en un pas d'UNDO.",
    "keep",
    "Writes the sound reached by EVOLVE into the settings, in one UNDO step.")
add("ui.eng.random.clear_locks", C, "CLEAR LOCKS", "BOUTON D'ACTION", "retirer les verrous",
    "Retire tous les verrous posés dans l'Inspector : RANDOMIZE, MUTATE et EVOLVE peuvent de nouveau tout changer dans les familles cochées.",
    "clear locks",
    "Removes all locks set in the Inspector: RANDOMIZE, MUTATE and EVOLVE may again change everything in the checked families.")
C = "TOOLS // DIAGNOSTICS"
add("ui.eng.diag.reactive", C, "REACTIVE DISPLAY", "INTERRUPTEUR", "affichage animé",
    "Réglage de cet ordinateur, jamais dans un preset ni un projet ; éteint, le schéma, les réseaux et les repères de ce que joue le moteur ne bougent plus, et les niveaux, le scope, le spectre et la charge restent en direct.",
    "animated display",
    "Setting of this computer, never in a preset or a project; off, the signal flow, the networks and the markers of what the engine plays stop moving, while levels, scope, spectrum and load stay live.")
add("ui.eng.diag.help_language", C, "HELP LANGUAGE", "LISTE", "langue des bulles",
    "Anglais ou français, pour cet ordinateur ; aussi choisie à l'installation.",
    "help language",
    "English or French, for this computer; also chosen when installing.")

PAGE = "INSPECTOR"
C = "INSPECTOR"
add("ui.insp.pin", C, "PIN", "INTERRUPTEUR", "épingler",
    "Allumé : l'Inspector garde ce réglage quand on en choisit un autre.",
    "pin",
    "On: the Inspector keeps this control when you pick another one.")
add("ui.insp.lock", C, "LOCK", "INTERRUPTEUR", "verrouiller",
    "Allumé : RANDOMIZE, MUTATE et EVOLVE ne changent pas ce réglage ; TOOLS › CLEAR LOCKS retire tous les verrous.",
    "lock",
    "On: RANDOMIZE, MUTATE and EVOLVE leave this control alone; TOOLS › CLEAR LOCKS removes all locks.")
add("ui.insp.default", C, "DEFAULT", "BOUTON D'ACTION", "valeur d'usine",
    "Remet ce réglage à sa valeur d'usine, en un pas d'UNDO.",
    "factory value",
    "Sets this control back to its factory value, in one UNDO step.")
add("ui.insp.learn", C, "LEARN", "BOUTON D'ACTION", "apprendre un bouton MIDI",
    "Attend un bouton ou un fader de votre contrôleur MIDI pour ce réglage ; il suffit de le bouger. La liste est dans SETUP › MIDI LEARN.",
    "learn a MIDI control",
    "Waits for a knob or a fader of your MIDI controller for this control; just move it. The list is in SETUP › MIDI LEARN.")
add("ui.insp.enter", C, "ENTER", "BOUTON D'ACTION", "taper une valeur",
    "Ouvre la saisie de la valeur exacte de ce réglage.",
    "type a value",
    "Opens the entry of this control's exact value.")
add("ui.insp.add_mod", C, "+ MOD", "BOUTON D'ACTION", "ajouter une modulation",
    "Relie la source choisie à ce réglage, avec la cadence et la quantité choisies, en un pas d'UNDO ; rien ne se passe si elle le module déjà.",
    "add a modulation",
    "Links the chosen source to this control, with the chosen rate and amount, in one UNDO step; nothing happens if it already modulates it.")
add("ui.insp.source", C, "Modulation source", "LISTE", "source de la modulation",
    "Ce qui modulera ce réglage avec + MOD : LFO, enveloppes, sources aléatoires, macros…",
    "modulation source",
    "What will modulate this control with + MOD: LFOs, envelopes, random sources, macros…")
add("ui.insp.depth", C, "Depth", "CURSEUR", "quantité de la modulation",
    "Force et sens de la modulation ajoutée par + MOD, de -1 à +1.",
    "modulation amount",
    "Strength and direction of the modulation added by + MOD, from -1 to +1.")
add("ui.insp.remove", C, "REMOVE #…", "BOUTON D'ACTION", "supprimer cette modulation",
    "Supprime la liaison de ce numéro qui module ce réglage, en un pas d'UNDO.",
    "delete this modulation",
    "Deletes the link with this number that modulates this control, in one UNDO step.")

# ---------------------------------------------------------------- R2-T : FM VOLUME (réglage nouveau du moteur)
PAGE = "PERFORMANCE"
add("fm.volume", "FM // TONE", "FM VOLUME", NX, "volume du moteur FM",
    "Règle le volume du moteur FM avant BALANCE, son filtre et sa distorsion, sans toucher à la modulation ; 0 dB : volume d'origine.",
    "FM engine volume",
    "Sets the FM engine's volume before BALANCE, its filter and its distortion, without touching the modulation; 0 dB: original volume.")
STATUT_REF["fm.volume"] = "validé par le propriétaire le 2026-12-05 à 23 h 00 (R2-T, FM VOLUME : « Oui, tout valider (Recommandé) »)"

# TENSOR T3, plan §§ 2 et 8. Données seules, sans commande graphique.
PAGE = "TENSOR"
STATUT[PAGE] = "validé par le propriétaire le 2026-12-14 (TENSOR T3, plan § 8)"

def tensor_text(key, family, nfr, pfr, nen, pen):
    add("tensor." + key, "HÔTE", nen, family, nfr, pfr, nen, pen)

tensor_text("timing_division", MC, "Division", "Règle la durée d’un pas.",
            "Rate", "Sets the duration of a step.")
tensor_text("timing_swing", NX, "Swing", "Retarde les contretemps des pistes activées.",
            "Swing", "Delays offbeats on the enabled lanes.")
for x in "ABCD":
    tensor_text(f"curve_{x.lower()}_output", "INTERRUPTEUR", f"Sortie CV {x}", f"Active la sortie {x} vers la matrice.",
                f"CV {x} Output", f"Enables output {x} to the matrix.")
tensor_text("pattern", MC, "Pattern", "En lecture, change de pattern à la prochaine mesure.",
            "Pattern", "During playback, switches patterns at the next bar.")
tensor_text("musical_policy", MC, "Politique de Gate", "Choisit le comportement des Gates et des liaisons de notes.",
            "Gate Policy: Legacy / Logical V1", "Selects how gates and ties behave.")
tensor_text("mutation_enabled", "INTERRUPTEUR", "Mutation de hauteur", "Active les variations de hauteur à la lecture.",
            "Pitch Mutation Enabled", "Enables pitch changes during playback.")
tensor_text("mutation_probability", NX, "Probabilité de mutation", "Règle la probabilité de modifier une hauteur.",
            "Pitch Mutation Probability", "Sets the chance of changing a pitch.")
tensor_text("mutation_range", NX, "Étendue de mutation", "Limite le déplacement en degrés de la gamme.",
            "Pitch Mutation Range in Degrees", "Limits pitch movement in scale degrees.")
tensor_text("mutation_root", MC, "Fondamentale", "Choisit la fondamentale de la gamme de mutation.",
            "Pitch Mutation Root", "Sets the root of the mutation scale.")
tensor_text("mutation_scale", MC, "Gamme", "Choisit les notes admises pour la mutation.",
            "Pitch Mutation Scale", "Selects the notes available for pitch mutation.")
tensor_text("master_seed_hi", NX, "Graine, poids fort", "Règle une moitié de la graine de TENSOR.",
            "Master Seed High Word", "Sets one half of the TENSOR seed.")
tensor_text("master_seed_lo", NX, "Graine, poids faible", "Règle une moitié de la graine de TENSOR.",
            "Master Seed Low Word", "Sets one half of the TENSOR seed.")
tensor_text("seed_mode", MC, "Mode de graine", "Choisit entre tirages verrouillés et évolutifs.",
            "Locked or Evolving", "Selects locked or evolving draws.")
tensor_text("swing_pitch", "INTERRUPTEUR", "Swing des notes", "Applique le Swing aux hauteurs et aux Gates.",
            "Swing Pitch Gate", "Applies swing to pitch and gate.")
for x in "ABCD":
    tensor_text(f"swing_{x.lower()}", "INTERRUPTEUR", f"Swing de la courbe {x}", f"Applique le Swing à la courbe {x}.",
                f"Swing Curve {x}", f"Applies swing to curve {x}.")
tensor_text("resync_mode", MC, "Resynchronisation", "Choisit le temps ou la mesure pour le recalage.",
            "Resync Beat or Bar", "Selects beat or bar for resync.")
for x in "ABCD":
    tensor_text(f"curve_{x.lower()}_enabled", "INTERRUPTEUR", f"Variation {x}", f"Active les variations de la courbe {x}.",
                f"Curve {x} Variation Enabled", f"Enables variation on curve {x}.")
    tensor_text(f"curve_{x.lower()}_probability", NX, f"Probabilité {x}", f"Règle la probabilité d’exciter la dérive de {x}.",
                f"Curve {x} Excitation Probability", f"Sets the chance of exciting drift on curve {x}.")
    tensor_text(f"curve_{x.lower()}_deviation", NX, f"Déviation {x}", f"Règle l’amplitude de la dérive de {x}.",
                f"Curve {x} Drift Deviation", f"Sets the drift deviation of curve {x}.")
    tensor_text(f"curve_{x.lower()}_speed", MC, f"Demi-vie {x}", f"Règle la demi-vie de la dérive de {x} en noires.",
                f"Curve {x} Drift Half Life", f"Sets the drift half-life of curve {x} in quarter notes.")
    tensor_text(f"curve_{x.lower()}_polarity", MC, f"Polarité {x}", f"Choisit une sortie {x} unipolaire ou bipolaire.",
                f"Curve {x} UNI or BI", f"Selects unipolar or bipolar output for curve {x}.")
    tensor_text(f"curve_{x.lower()}_level", NX, f"Niveau {x}", f"Règle le niveau de sortie de {x}.",
                f"Curve {x} Output Level", f"Sets the output level of curve {x}.")


# T5-PLAN § 7. Les titres sont les libellés de la façade dans les deux langues.
# Les variantes sont développées ici, sans substitution partielle à l'affichage.
def tensor_view(key, panel, name, family, fr, en):
    options = ["AB"[i // 8] + str(i % 8 + 1) for i in range(16)] if "{A3}" in name else (
        "ABCD" if "{A–D}" in name else [""])
    for value in options:
        ref = "ui.bar.tab.tensor" if key == "tab" else "ui.t5." + key
        if value:
            ref += "." + value.lower()
        label = name.replace("{A–D}", value).replace("{A3}", value)
        add(ref, panel, label, family, label, fr.replace("{A}", value).replace("{A3}", value),
            label, en.replace("{A}", value).replace("{A3}", value))
        STATUT_REF[ref] = "validé par le propriétaire le 2026-12-15 (TENSOR T5, plan § 7)"

tensor_view("tab", "BARRE DU HAUT", "TENSOR", "ONGLET",
            "Ouvre le séquenceur du morceau.",
            "Opens the song’s sequencer.")
tensor_view("bank", "PATTERN", "A / B", "TENSOR ACTION",
            "Affiche les huit mémoires de la banque choisie.",
            "Shows the eight memories in the selected bank.")
tensor_view("edit", "PATTERN", "EDIT", "TENSOR ACTION",
            "Cliquez pour choisir la mémoire à modifier. Un clic droit propose Copier et Coller.",
            "Click to choose the memory to edit. Right-click for Copy and Paste.")
tensor_view("play", "PATTERN", "PLAY", "ÉCRAN",
            "Indique la mémoire en cours de lecture.",
            "Shows which memory is playing.")
tensor_view("next", "PATTERN", "NEXT", "ÉCRAN",
            "Indique la mémoire en attente de lecture.",
            "Shows which memory will play next.")
tensor_view("follow", "PATTERN", "EDIT FOLLOWS PLAY", "TENSOR ACTION",
            "Affiche la mémoire jouée dès qu’elle prend le relais.",
            "Switches editing to the new memory when it starts playing.")
tensor_view("copy", "PATTERN", "COPY", "TENSOR ACTION",
            "Copie la mémoire éditée dans cette instance de TENSOR.",
            "Copies the edited memory within this instance of TENSOR.")
tensor_view("paste", "PATTERN", "PASTE", "TENSOR ACTION",
            "Remplace toute la mémoire éditée, même si la copie est vide.",
            "Replaces the entire edited memory, even with a blank copy.")
tensor_view("length", "PATTERN", "LENGTH", "TENSOR ACTION",
            "Règle le nombre de pas joués. Les autres pas restent en mémoire.",
            "Sets how many steps play. Hidden steps are kept.")
tensor_view("origin", "TRANSPORT", "HOST / RUN", "ÉCRAN",
            "Indique si l’hôte ou TENSOR dirige la lecture.",
            "Shows whether the host or TENSOR controls playback.")
tensor_view("step", "TRANSPORT", "STEP", "ÉCRAN",
            "Indique le pas en cours de lecture.",
            "Shows the step currently playing.")
tensor_view("gate_out", "TRANSPORT", "GATE OUT", "ÉCRAN",
            "Affiche le niveau du Gate de TENSOR.",
            "Shows TENSOR’s current gate level.")
tensor_view("run", "TRANSPORT", "RUN", "TENSOR ACTION",
            "Lance ou arrête la lecture locale. Si l’hôte joue, suspend ou reprend TENSOR.",
            "Starts or stops local playback. While the host plays, pauses or resumes TENSOR.")
tensor_view("reset", "TRANSPORT", "RESET", "TENSOR ACTION",
            "Relance la séquence au début en local ou à la position de l’hôte. La demande en attente est conservée.",
            "Restarts locally from the beginning or at the host position. Keeps the queued memory change.")
tensor_view("resync", "TRANSPORT", "RESYNC", "TENSOR ACTION",
            "Demande un recalage sur le prochain temps ou la prochaine mesure.",
            "Requests alignment to the next beat or bar.")
tensor_view("status", "TRANSPORT", "STATUS", "ÉCRAN",
            "Indique si le recalage est en attente, appliqué, indisponible ou au repos.",
            "Shows whether resync is pending, applied, unavailable or idle.")
tensor_view("help", "TRANSPORT", "HELP", "TENSOR ACTION",
            "Affiche les explications au survol dans TENSOR.",
            "Shows tips when you point at controls in TENSOR.")
tensor_view("keys", "SEQUENCER", "KEYS", "TENSOR ACTION",
            "Dessinez les hauteurs sans changer les silences ni les articulations.",
            "Draw pitches while keeping rests and articulations.")
tensor_view("cv", "SEQUENCER", "CV {A–D}", "TENSOR ACTION",
            "Cliquez ou glissez pour dessiner la courbe {A}.",
            "Click or drag to draw curve {A}.")
tensor_view("oct", "SEQUENCER", "OCT − / +", "TENSOR ACTION",
            "Décale la vue d’une octave sans transposer les notes.",
            "Moves the view by one octave without transposing the notes.")
tensor_view("page", "SEQUENCER", "01–32 / 33–64", "TENSOR ACTION",
            "Affiche cette page et quitte le suivi de page.",
            "Shows this page and turns off page following.")
tensor_view("page_follow", "SEQUENCER", "FOLLOW", "TENSOR ACTION",
            "Suit la page jouée quand EDIT et PLAY coïncident.",
            "Follows the playing page when EDIT and PLAY match.")
tensor_view("step_number", "SEQUENCER", "STEP", "TENSOR ACTION",
            "Cliquez sur un numéro pour modifier les valeurs de ce pas.",
            "Click a step number to edit its values.")
tensor_view("note", "SEQUENCER", "NOTE − / +", "TENSOR ACTION",
            "Déplace la note choisie d’un demi-ton.",
            "Moves the selected note by one semitone.")
tensor_view("gate", "SEQUENCER", "GATE", "TENSOR ACTION",
            "Choisissez le niveau, la durée ou la probabilité, puis dessinez sur les barres.",
            "Choose level, length or probability, then draw across the bars.")
tensor_view("level", "SEQUENCER", "LEVEL", "TENSOR ACTION",
            "Règle la vélocité du pas choisi.",
            "Sets the velocity of the selected step.")
tensor_view("step_length", "SEQUENCER", "LENGTH", "TENSOR ACTION",
            "Règle la durée du Gate en pourcentage du pas.",
            "Sets gate length as a percentage of the step.")
tensor_view("probability", "SEQUENCER", "PROBABILITY", "TENSOR ACTION",
            "Règle la probabilité de jouer le pas choisi.",
            "Sets the chance of playing the selected step.")
tensor_view("rest", "SEQUENCER", "REST", "TENSOR TRAIT",
            "Cliquez ou glissez pour couper ou rétablir les notes sans effacer leur hauteur.",
            "Click or drag to mute or restore notes while keeping their pitches.")
tensor_view("tie", "SEQUENCER", "TIE", "TENSOR TRAIT",
            "Relie deux notes actives consécutives, y compris de la dernière à la première.",
            "Ties adjacent active notes, including the last and first.")
tensor_view("curves", "CURVES", "CURVES", "ÉCRAN",
            "Affiche les valeurs enregistrées au pas choisi, avant variation.",
            "Shows stored values at the selected step before variation.")
tensor_view("observed", "SEQUENCER", "OBSERVED STEP", "ÉCRAN",
            "Indique le dernier pas visité par cette courbe.",
            "Shows the last step visited by this curve.")
tensor_view("values", "SEQUENCER", "ORIGINAL / GENERATED", "ÉCRAN",
            "Compare la valeur d’origine à la valeur après variation, avant la sortie.",
            "Compares the original value with the varied value before output.")
tensor_view("drift", "DRIFT", "A / B / C / D", "TENSOR ACTION",
            "Choisit la courbe à régler sans changer la vue de la grille.",
            "Selects the curve to adjust while keeping the grid view.")
tensor_view("mode", "DRIFT", "STEPPED / LINEAR", "TENSOR ACTION",
            "Maintient chaque valeur ou relie les points de cette mémoire.",
            "Holds each value or joins the points in this memory.")
tensor_view("seed", "MASTER SEED", "MASTER SEED", "ÉCRAN",
            "Réunit les deux moitiés de la graine en une valeur hexadécimale.",
            "Shows both halves of the seed as one hexadecimal value.")
tensor_view("action", "COMPOSE", "RANDOM / ALTER", "TENSOR ACTION",
            "Affiche les réglages de l’action sans la lancer.",
            "Shows settings for the action without running it.")
tensor_view("random", "COMPOSE", "RANDOM {A3}", "TENSOR ACTION",
            "Génère de nouvelles données dans la portée choisie de {A3}.",
            "Generates new data in the selected scope of {A3}.")
tensor_view("alter", "COMPOSE", "ALTER {A3}", "TENSOR ACTION",
            "Modifie une partie des données dans la portée choisie de {A3}.",
            "Changes some of the data in the selected scope of {A3}.")
tensor_view("random.all", "COMPOSE", "RANDOM · ALL", "TENSOR ACTION",
            "Génère les notes, les Gates et toutes les courbes prises en charge.",
            "Generates notes, gates and all supported curves.")
tensor_view("random.keys", "COMPOSE", "RANDOM · KEYS", "TENSOR ACTION",
            "Génère uniquement les hauteurs.",
            "Generates pitches only.")
tensor_view("random.gate", "COMPOSE", "RANDOM · GATE", "TENSOR ACTION",
            "Génère uniquement le rythme et les articulations.",
            "Generates rhythm and articulations only.")
tensor_view("random.cv", "COMPOSE", "RANDOM · CV {A–D}", "TENSOR ACTION",
            "Génère uniquement les valeurs de la courbe {A}.",
            "Generates values for curve {A} only.")
tensor_view("alter.all", "COMPOSE", "ALTER · ALL", "TENSOR ACTION",
            "Modifie une partie des notes, Gates et courbes prises en charge.",
            "Changes some notes, gates and supported curve values.")
tensor_view("alter.keys", "COMPOSE", "ALTER · KEYS", "TENSOR ACTION",
            "Modifie uniquement certaines hauteurs.",
            "Changes some pitches only.")
tensor_view("alter.gate", "COMPOSE", "ALTER · GATE", "TENSOR ACTION",
            "Modifie uniquement certains rythmes et articulations.",
            "Changes some rhythms and articulations only.")
tensor_view("alter.cv", "COMPOSE", "ALTER · CV {A–D}", "TENSOR ACTION",
            "Modifie certaines valeurs de la seule courbe {A}.",
            "Changes some values on curve {A} only.")
tensor_view("pitch_mode", "COMPOSE", "MUSICAL / FREE", "TENSOR ACTION",
            "En mode libre, seules les limites de hauteur restent imposées aux notes.",
            "In Free mode, only the pitch limits constrain notes.")
tensor_view("amount", "COMPOSE", "AMOUNT", "TENSOR MICRO",
            "Dose l’altération dans la portée choisie.",
            "Sets the amount of change in the selected scope.")
tensor_view("curve", "COMPOSE", "CURVE", "TENSOR ACTION",
            "Choisit des valeurs aléatoires ou adoucies pour les courbes composées.",
            "Chooses random or smoothed values for generated curves.")
tensor_view("range", "COMPOSE", "MIDI RANGE · LOW / HIGH", "TENSOR ACTION",
            "Fixe les notes extrêmes. Les touches − et + avancent d’un demi-ton, ou d’une octave avec Maj.",
            "Sets the note limits. Use − and + for semitones or hold Shift for octaves.")
tensor_view("root", "COMPOSE", "ROOT", "TENSOR ACTION",
            "Choisit la fondamentale du filtre de composition.",
            "Sets the root of the composition scale filter.")
tensor_view("scale", "COMPOSE", "SCALE FILTER", "TENSOR ACTION",
            "Limite les notes composées à la gamme choisie.",
            "Limits generated notes to the selected scale.")
tensor_view("density", "COMPOSE", "DENSITY", "TENSOR MICRO",
            "Règle la proportion de pas joués.",
            "Sets the proportion of active steps.")
tensor_view("composition_tie", "COMPOSE", "TIE", "TENSOR MICRO",
            "Règle la probabilité de lier des notes voisines.",
            "Sets the chance of tying adjacent notes.")
tensor_view("diagnostic", "COMPOSE", "DIAG EXPORT", "TENSOR ACTION",
            "Enregistre un diagnostic local sans notes ni données personnelles.",
            "Saves a local diagnostic report without notes or personal data.")

tensor_text("enabled", "INTERRUPTEUR", "TENSOR On/Off",
            "Active les notes et les quatre courbes de TENSOR. Sur OFF, le clavier reste actif et les mémoires restent modifiables.",
            "TENSOR On/Off",
            "Turns on TENSOR notes and all four curves. When off, you can still play the keyboard and edit the patterns.")
STATUT_REF["tensor.enabled"] = "validé par le propriétaire le 2026-12-16 (TENSOR T5b, plan § 4)"

# contrôles : une bulle par référence ; aucun identifiant interne (StableID) dans un nom ou une phrase (RP-TXT-01)
import re
refs = [r[0] for r in rows]
assert len(refs) == len(set(refs)), [x for x in refs if refs.count(x) > 1]
for r in rows:
    for t in (r[5], r[6], r[7], r[8]):
        assert not re.search(r"\b(wt|op[1-4]|fm|amp|lfo[1-4]|flt|dst|cross|perf|out|macro[1-4]|tensor)\.[a-z_]", t), (r[0], t)

out = sys.argv[1]
with open(out, "w", encoding="utf-8", newline="") as f:
    w = csv.writer(f, delimiter=";", lineterminator="\n")
    w.writerow(["ref", "page", "cadre", "libellé", "famille", "nom (fr)", "phrase (fr)", "nom (en)", "phrase (en)", "statut"])
    for r in rows:
        w.writerow(r + [STATUT_REF.get(r[0], STATUT[r[1]])])
print(len(rows), "lignes :", ", ".join(f"{p} {sum(1 for r in rows if r[1] == p)}" for p in STATUT))

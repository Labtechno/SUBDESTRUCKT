# -*- coding: utf-8 -*-
# R2-P (étape 5, bulles d'aide) : écrit docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv, textes des bulles de la page
# PERFORMANCE en français et en anglais (nom complet, phrase). Les textes sont vérifiés contre le moteur (plages et unités
# du registre, comportement lu dans le code) ; le CSV fait foi, ce script garde la trace des motifs (OPn, Ln, chaînes).
# Usage : python3 tools/r2p_gen_perf_texts.py docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv
import csv, sys
NX = ("NEXUS Micro")
MC = ("MICRO CHOICE")
rows = []
def add(ref, cadre, lib, fam, nfr, pfr, nen, pen):
    rows.append([ref, "PERFORMANCE", cadre, lib, fam, nfr, pfr, nen, pen])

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
                f"Force avec laquelle OP{a} se module lui-même, de 0 à 8 rad : un peu ajoute des harmoniques, beaucoup rend le son bruité.",
                f"OP{a} feedback",
                f"How strongly OP{a} modulates itself, from 0 to 8 rad: a little adds harmonics, a lot makes the sound noisy.")
        else:
            add(f"fm.op{a}_op{b}.depth", C3, "FM INDEX", NX, f"modulation de OP{b} par OP{a}",
                f"Force avec laquelle OP{a} module OP{b}, de 0 à 8 rad : plus haut, plus d'harmoniques et un son plus brillant.",
                f"OP{a} → OP{b} modulation",
                f"How strongly OP{a} modulates OP{b}, from 0 to 8 rad: higher gives more harmonics and a brighter sound.")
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

out = sys.argv[1]
with open(out, "w", encoding="utf-8", newline="") as f:
    w = csv.writer(f, delimiter=";", lineterminator="\n")
    w.writerow(["ref", "page", "cadre", "libellé", "famille", "nom (fr)", "phrase (fr)", "nom (en)", "phrase (en)", "statut"])
    for r in rows:
        w.writerow(r + ["validé par le propriétaire le 2026-12-04 à 23 h 42 (R2-P, page PERFORMANCE : « Oui, tout valider (Recommandé) »)"])
print(len(rows), "lignes")

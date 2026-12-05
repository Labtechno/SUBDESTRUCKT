# Maquette n° 1 de l'étape 7 (R2-S, ENGINEERING) : la nouvelle page SETUP, 1440 x 900, Inspector fermé.
# Réunit VOICE / TUNING, PRESETS / STATE, CAPTURES / ASSETS et MIDI LEARN en sections titrées (règle des onglets, INC-14).
# Usage : python3 s7-1-setup.py [sortie.png]
import sys
from _base import *

img, d = new_canvas()
out = sys.argv[1] if len(sys.argv) > 1 else "s7-1-setup-1440x900.png"

top_bar(2)
eng_tabs1("SETUP")

# ---------------------------------------------------------------- colonne de gauche : VOICE, TUNING
LX, LW = 10, 700
# VOICE
y = 124
plate(LX, y, LW, 118, "VOICE", WT, "how notes are played")
note(LX + 18, y + 40, "MODE", font(8.5, True))
segmented(LX + 18, y + 52, ["MONO", "LEGATO"], 0, w=74)
note(LX + 190, y + 40, "NOTE PRIORITY", font(8.5, True))
segmented(LX + 190, y + 52, ["LAST", "LOW", "HIGH"], 0, w=64)
knob(LX + 470, y + 66, 17, "BEND UP", "+2 st", accent=WT, frac=0.55)
knob(LX + 570, y + 66, 17, "BEND DOWN", "+2 st", accent=WT, frac=0.55)

# TUNING
y = 252
plate(LX, y, LW, 250, "TUNING", WT, "reference pitch, scale and note offsets")
knob(LX + 56, y + 76, 20, "A4 REFERENCE", "440.0 Hz", accent=WT, frac=0.5)
note(LX + 150, y + 48, "SCALE", font(8.5, True))
segmented(LX + 150, y + 60, ["EQUAL", "CUSTOM"], 0, w=80)
note(LX + 330, y + 66, "CUSTOM uses the note offsets below.", font(9), DIM, "lm")
note(LX + 18, y + 130, "NOTE OFFSETS (cents)", font(8.5, True))
names = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
for k, n in enumerate(names):
    knob(LX + 40 + k * 56, y + 180, 14, n, "0 ct", accent=WT, frac=0.5)

# ---------------------------------------------------------------- colonne de droite : PRESETS, MIDI LEARN, CAPTURES
RX, RW = 720, 710
y = 124
plate(RX, y, RW, 170, "PRESETS", MOD, "load, save, favorites")
chooser(RX + 18, y + 36, 380, "Init (0.1.0-b5)      factory")
button(RX + 410, y + 36, 90, "LOAD", accent=MOD)
button(RX + 508, y + 36, 110, "FAVORITE", accent=MOD)
field(RX + 18, y + 72, 240, "preset name")
field(RX + 266, y + 72, 232, "tags, comma separated")
button(RX + 508, y + 72, 110, "SAVE", accent=MOD)
toggle(RX + 18, y + 108, 330, "RESTORE DRONE WITH THE PROJECT", "OFF")
note(RX + 18, y + 150, "Init (0.1.0-b5), modified    ·    Undo: add link    ·    Redo: —", font(9.5), DIM, "lm")

y = 304
plate(RX, y, RW, 196, "MIDI LEARN", MOD, "control the plugin from your MIDI knobs")
button(RX + 18, y + 36, 130, "LEARN", accent=MOD)
button(RX + 156, y + 36, 100, "CANCEL", accent=DIM, dim=True)
note(RX + 272, y + 48, "Target: WT X", font(9.5, True), TXT, "lm")
rect(RX + 18, y + 72, RW - 36, 82, fill=SCREEN, outline=SCREEN_EDGE, r=3)
note(RX + 30, y + 88, "No MIDI assignment yet.", font(9.5, True), TXT, "lm")
note(RX + 30, y + 106, "1. Select a control: it shows in the Inspector.", font(9.5), DIM, "lm")
note(RX + 30, y + 122, "2. Press LEARN, then move a knob or a fader on your MIDI controller.", font(9.5), DIM, "lm")
note(RX + 30, y + 138, "3. Click an assignment to remove it.", font(9.5), DIM, "lm")
note(RX + 18, y + 176, "Kept on this computer for all your projects, never in a preset.", font(9.5), DIM, "lm")

y = 510
plate(RX, y, RW, 150, "CAPTURES", WARN, "the frozen sound, kept with the preset and the project")
button(RX + 18, y + 36, 150, "CAPTURE NOW", accent=WARN)
note(RX + 180, y + 48, "No capture yet.", font(9.5), DIM, "lm")
bx = RX + 18
for s in ["WT1", "WT2", "FM1", "FM2", "GL1", "GL2"]:
    button(bx, y + 76, 104, "CLEAR " + s, accent=DIM, dim=True)
    bx += 112
note(RX + 18, y + 124, "A capture plays back only once its freeze is armed and authorized.", font(9.5), DIM, "lm")

# ---------------------------------------------------------------- notes de la maquette (hors plugin)
ny = 690
rect(10, ny, 1420, 196, fill=(26, 28, 24), outline=(70, 66, 44), r=5)
text(24, ny + 16, "MAQUETTE N° 1 — ENGINEERING › SETUP (proposition)", font(10, True), WARN, "lm")
items = [
    "Une seule rangée d'onglets : FM NETWORK · CROSS NETWORK · MODULATION · BANK LAB · SETUP · TOOLS (aujourd'hui : 5 groupes et 10 outils sur deux rangées).",
    "SETUP réunit 4 outils presque vides : VOICE / TUNING, PRESETS / STATE, CAPTURES / ASSETS et MIDI LEARN, en sections titrées.",
    "Mêmes commandes, même comportement, mêmes noms d'automation ; rien n'est retiré du son ni du preset.",
    "Mots simples : plus de « seed », « counters », « State format », « R2 CAPTURES », « factory:saw », « .sdwt », « wt.x », « reserved CCs ».",
    "Les détails techniques des presets (graine, compteurs, format, dossier) passent dans TOOLS › DIAGNOSTICS (maquette n° 2).",
    "Inspector ouvert (1140 px) : les 12 décalages de notes passent sur deux rangées de 6 ; à 1440 x 900, la page ne défile pas.",
]
for k, s in enumerate(items):
    number_badge(36, ny + 46 + k * 25, k + 1)
    text(54, ny + 46 + k * 25, s, font(9.5), TXT, "lm")

save(out)

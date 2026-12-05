# Maquette n° 2 de l'étape 7 (R2-S, ENGINEERING) : la nouvelle page TOOLS, 1440 x 900, Inspector fermé.
# Réunit RANDOMIZE et DIAGNOSTICS (règle des onglets, INC-14) ; mots simples (A-10) ; valeurs relevées dans Reason le
# 2026-12-05 (build 0.5.0-b263391004).
# Usage : python3 s7-2-tools.py [sortie.png]
import sys
from _base import *

img, d = new_canvas()
out = sys.argv[1] if len(sys.argv) > 1 else "s7-2-tools-1440x900.png"

top_bar(2)
eng_tabs1("TOOLS")

# ---------------------------------------------------------------- RANDOMIZE
X, Wd = 10, 1420
y = 124
plate(X, y, Wd, 156, "RANDOMIZE", CROSS, "new sounds from the current one")
note(X + 18, y + 40, "PROFILE", font(8.5, True))
chooser(X + 18, y + 52, 150, "Industrial")
note(X + 186, y + 40, "INTENSITY", font(8.5, True))
rect(X + 186, y + 62, 150, 4, fill=LINE, r=2)
rect(X + 186, y + 62, 75, 4, fill=CROSS, r=2)
d.ellipse(R(X + 255, y + 57, 13, 13), fill=TXT)
field(X + 346, y + 52, 52, "0.50")
button(X + 412, y + 52, 120, "RANDOMIZE", accent=CROSS)
button(X + 540, y + 52, 100, "MUTATE", accent=CROSS)
button(X + 648, y + 52, 130, "CLEAR LOCKS", accent=DIM, dim=True)
note(X + 800, y + 64, "Locked controls: 0  (lock them in the Inspector)", font(9.5), DIM, "lm")
tx = X + 18
for lab, on in [("Wavetable", True), ("FM", True), ("CROSS", True), ("Filters", True), ("Destruction", True), ("Modulation", True),
                ("Envelopes", True), ("Topology", False)]:
    d.ellipse(R(tx, y + 96, 9, 9), fill=CROSS if on else (60, 68, 74))
    text(tx + 15, y + 100.5, lab, font(9.5), TXT, "lm")
    tx += 30 + tw(lab, font(9.5)) + 26
note(X + 18, y + 128, "EVOLVE", font(8.5, True), DIM, "lm")
chooser(X + 78, y + 116, 130, "Anchored")
field(X + 218, y + 116, 52, "0.20")
note(X + 276, y + 128, "Hz", font(9), DIM, "lm")
button(X + 304, y + 116, 96, "EVOLVE", accent=CROSS)
button(X + 408, y + 116, 80, "STOP", accent=DIM)
button(X + 496, y + 116, 130, "BACK TO START", accent=DIM)
button(X + 634, y + 116, 80, "KEEP", accent=CROSS)
note(X + 730, y + 128, "Evolve: stopped", font(9.5), DIM, "lm")

# ---------------------------------------------------------------- DIAGNOSTICS
y = 290
plate(X, y, Wd, 392, "DIAGNOSTICS", MOD, "what the plugin is doing, for checks and bug reports")
toggle(X + 1010, y + 6, 190, "REACTIVE DISPLAY", "ON", on=True, accent=MOD, h=22)
note(X + 1214, y + 17, "HELP LANGUAGE", font(8.5, True), DIM, "lm")
chooser(X + 1306, y + 6, 104, "English", h=22)


def rows(x, y0, title, items, wl=200):
    text(x, y0, title, font(9, True), MOD, "lm")
    line([(x, y0 + 10), (x + 440, y0 + 10)], LINE, 1)
    for k, (a, b, warn) in enumerate(items):
        yy = y0 + 28 + k * 22
        text(x, yy, a, font(9.5), DIM, "lm")
        text(x + wl, yy, b, font(9.5, True), WARN if warn else TXT, "lm")


rows(X + 18, y + 44, "ENGINE", [
    ("Version", "0.5.0-b263391004   ·   commit 78729a3", False),
    ("Sample rate", "44,100 Hz (host)   ·   88,200 Hz (engine, ×2)", False),
    ("Feedback delay", "1.84 engine samples", False),
    ("Host latency", "32 samples", False),
    ("CPU", "2.6 % of a block (this computer)", False),
    ("Display", "REACTIVE (computer preference)", False),
    ("Network drawing", "0.67 ms  (mean 0.60, max 0.72)", False),
])
rows(X + 486, y + 44, "SAFETY COUNTERS", [
    ("Invalid values reset", "0", False),
    ("Output guard (+30 dBFS)", "0", False),
    ("FM depth limit", "0", False),
    ("Limiter", "0", False),
    ("Soft clip (+24 dBFS)", "0", False),
    ("Dropped events", "0", False),
    ("Panic", "0", False),
])
rows(X + 954, y + 44, "STATE", [
    ("Drone", "OFF", False),
    ("Armed", "0", False),
    ("Authorization", "AUTHORIZED (new instance)", True),
    ("Transport", "STOPPED", False),
    ("Output", "SILENCE", False),
    ("Authorizations", "0 given · 0 withdrawn", False),
    ("Last message", "—", False),
])
rows(X + 18, y + 236, "PRESET DETAILS  (moved from PRESETS)", [
    ("Seed", "5b0d5eed", False),
    ("Randomize · Mutate · Evolve", "0 · 0 · 0", False),
    ("State format", "version 4", False),
    ("Preset folder", "~/Library/Labtechno/SUBDESTRUCKT/Presets", False),
], wl=200)
rows(X + 486, y + 236, "SOUND FILES  (moved from CAPTURES / ASSETS)", [
    ("Bank playing", "Saw (factory)", False),
    ("Banks made in BANK LAB", "0", False),
    ("Banks saved in the library", "0", False),
], wl=200)

# ---------------------------------------------------------------- notes de la maquette (hors plugin)
ny = 692
rect(10, ny, 1420, 194, fill=(26, 28, 24), outline=(70, 66, 44), r=5)
text(24, ny + 16, "MAQUETTE N° 2 — ENGINEERING › TOOLS (proposition)", font(10, True), WARN, "lm")
items = [
    "TOOLS réunit RANDOMIZE (un tiers de page aujourd'hui) et DIAGNOSTICS sur une seule page, sans second onglet.",
    "Mots simples : « COMMIT » devient KEEP, « RESET » devient BACK TO START, « locks: 0 parameter(s) (Inspector › Randomize lock) » devient une phrase.",
    "DIAGNOSTICS en trois colonnes nommées ; « T2 (D) », « Non-finite », « Guard », « PM bound », « ELP », « TA log », « event 0x… » deviennent des mots.",
    "Les détails techniques retirés de SETUP (graine, compteurs, format, dossier, banques) restent visibles ici, pour un rapport de bug.",
    "Mêmes commandes, même comportement ; les valeurs affichées sont celles relevées dans Reason le 5 déc. (build 0.5.0-b263391004).",
    "À 1440 x 900, la page ne défile pas ; Inspector ouvert, les trois colonnes passent sur deux rangées (défilement sous 1440 x 900, règle de R2-K).",
]
for k, s in enumerate(items):
    number_badge(36, ny + 46 + k * 25, k + 1)
    text(54, ny + 46 + k * 25, s, font(9.5), TXT, "lm")

save(out)

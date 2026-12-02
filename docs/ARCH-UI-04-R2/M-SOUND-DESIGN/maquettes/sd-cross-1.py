# Maquette de SOUND DESIGN > CROSS n° 1 (R2-M, INC-14) : les 52 réglages du CROSS sur une page à eux, sans sous-onglets
# (aujourd'hui DIRECT, WT→FM, FM→WT, BUS / CROSS AUDIO). Dessin hors plugin, échelle 1440 x 900.
from _base import *

top_bar()
sub_nav(["ENGINES", "CROSS", "PROCESS", "MODULATION"], 1, PURPLE)

# ---- colonne de gauche : direct, WT → FM, bus
lx, ly, lw, lh = 10, 120, 340, 772
plate(lx, ly, lw, lh, "CROSS  //  direct", PURPLE)
rect(lx + 10, ly + 30, lw - 20, 26, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
text(lx + lw / 2, ly + 43, "CROSS RESET", font(9.5, True), TXT, "mm")
section(lx + 12, ly + 66, lw, "Direct")
for k, (lab, val) in enumerate([("CROSS LVL", "1.00"), ("WT→FM", "1.00"), ("FM→WT", "1.00")]):
    knob(lx + 8 + k * 78, ly + 82, lab, val, PURPLE)
chooser2(lx + 8 + 3 * 78 + 2, ly + 82, "DIR", "BOTH")
section(lx + 12, ly + 170, lw, "WT → opérateurs FM")
for k in range(4):
    knob(lx + 8 + k * 78, ly + 186, f"WT→OP{k + 1}", "0.00", PURPLE)
section(lx + 12, ly + 274, lw, "Bus des opérateurs vers WT")
for k in range(4):
    knob(lx + 8 + k * 78, ly + 290, f"OP{k + 1} W", "0.25", PURPLE)
chooser2(lx + 10, ly + 372, "BUS MODE", "SUM")
section(lx + 12, ly + 460, lw, "CROSS AUDIO")
chooser2(lx + 10, ly + 476, "MODE", "AM")
knob(lx + 8 + 78, ly + 476, "AMOUNT", "0.00", PURPLE)
chooser2(lx + 10 + 156, ly + 476, "AM DIR", "WT→FM")
rect(lx + 10, ly + 570, lw - 20, lh - 580, outline=(70, 76, 86), r=4)
text(lx + lw / 2, ly + 570 + (lh - 580) / 2, "libre", font(10), DIM, "mm")

# ---- FM → WT : tableau source x destination (5 x 7 = 35 profondeurs) + mode de fréquence
gx, gy, gw, gh = 358, 120, 1072, 772
plate(gx, gy, gw, gh, "FM → WT  //  quelle source module quoi", PURPLE)
dests = ["WT (audio)", "FREQ", "X", "Y", "Z", "LEVEL", "CHAR"]
srcs = ["OP1", "OP2", "OP3", "OP4", "BUS"]
x0, y0, cw, rh = gx + 96, gy + 72, 132, 108
for c, dn in enumerate(dests):
    text(x0 + c * cw + 32, gy + 50, dn, font(10, True), TXT, "mm")
for r, sn in enumerate(srcs):
    yy = y0 + r * rh
    rect(gx + 10, yy + 6, 70, rh - 20, fill=(30, 33, 39), r=3)
    rect(gx + 16, yy + 12, 3, 12, fill=ORANGE if sn != "BUS" else PURPLE)
    text(gx + 24, yy + 18, sn, font(10.5, True), TXT, "lm")
    for c in range(len(dests)):
        knob(x0 + c * cw, yy + 6, f"{sn}→{dests[c].split()[0]}", "0.00", PURPLE)
    if r < len(srcs) - 1:
        line([(gx + 10, yy + rh - 6), (gx + gw - 10, yy + rh - 6)], (40, 45, 52), 1)
chooser2(x0 + 1 * cw + 2, y0 + 5 * rh + 6, "FREQ MODE", "EXP")
text(x0 + 2 * cw, y0 + 5 * rh + 36, "s'applique à la colonne FREQ", font(9), DIM, "lm")
save(sys.argv[1] if len(sys.argv) > 1 else "sd-cross-1-1440x900.png")

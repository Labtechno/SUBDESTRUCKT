# Maquette de SOUND DESIGN > PROCESS n° 1 (R2-M, INC-14, INC-15) : SIGNAL FLOW cliquable (un clic sur FLT, DST1 ou DST2
# ouvre le menu du type, même commande que le sélecteur) ; chaque module montre les réglages de son type actif.
# Dessin hors plugin, échelle 1440 x 900.
from _base import *

top_bar()
sub_nav(["ENGINES", "CROSS", "PROCESS", "MODULATION"], 2, TEAL)

# ---- SIGNAL FLOW (cliquable)
sx, sy, sw, sh = 10, 120, 1420, 112
rect(sx, sy, sw, sh, fill=SCREEN, outline=(70, 80, 90), r=4)
text(sx + 10, sy + 12, "SIGNAL FLOW", font(9.5, True), TXT, "lm")
text(sx + sw - 10, sy + 12, "clic sur un module = choisir son type", font(8.5), DIM, "rm")


def node(x, y, w, h, l1, l2, accent, on=True, hot=False):
    rect(x, y, w, h, fill=(30, 34, 40) if on else (20, 23, 27), outline=(255, 255, 255) if hot else (accent if on else LINE),
         width=1.5 if hot else 1, r=3)
    text(x + 6, y + 10, l1, font(8.5, True), accent if on else DIM, "lm")
    text(x + 6, y + 22, l2, font(8.5), TXT if on else DIM, "lm")


node(sx + 12, sy + 30, 70, 64, "VOICE", "", TXT)
node(sx + 100, sy + 30, 70, 30, "WT", "", TEAL)
node(sx + 100, sy + 64, 70, 30, "FM", "", ORANGE)
chain = [("WT", TEAL, sy + 30, ["F1 MULTI", "N1 FOLD", "D2 GLITCH"], [1, 1, 1]),
         ("FM", ORANGE, sy + 64, ["F4 MODAL", "S1 RING", "OFF"], [1, 1, 0])]
for name, acc, yy, mods, on in chain:
    for k, m in enumerate(mods):
        lab = ["FLT", "DST1", "DST2"][k]
        node(sx + 196 + k * 96, yy, 88, 30, lab, m, acc, on[k], hot=(name == "WT" and k == 1))
        line([(sx + 188 + k * 96, yy + 15), (sx + 196 + k * 96, yy + 15)], DIM, 1)
node(sx + 500, sy + 30, 90, 64, "CROSS", "AUDIO MIX", PURPLE)
for k, (lab, m, on) in enumerate([("FLT", "OFF", 0), ("DST1", "Y1 TRANS.", 1), ("DST2", "OFF", 0)]):
    node(sx + 608 + k * 96, sy + 47, 88, 30, lab, m, TXT, on)
node(sx + 906, sy + 30, 90, 64, "GAIN", "−6.0 dB", TXT)
node(sx + 1012, sy + 30, 110, 64, "OUTPUT", "LIM OFF", TXT)
# ---- trois chaînes ; chaque module montre son type actif et ses réglages
cols = [("WT CHAIN", "avant Cross Audio", TEAL,
         [("FILTER", "F1 Multimode", [("POS", "PRE", "c"), ("STEREO", "LINK", "c"), ("MODE", "LP24", "c"), ("CUTOFF", "1.2 kHz"),
                                       ("RES", "0.30"), ("KEY", "0.50"), ("DRIVE", "0.00"), ("BIAS", "0.00"), ("CHAR", "0.00"),
                                       ("MIX", "1.00"), ("OUT", "0.0 dB")]),
          ("DESTRUCT 1", "N1 Wavefolder", [("DRIVE", "0.40"), ("FOLD", "0.30"), ("BIAS", "0.00"), ("SYM", "0.00"),
                                           ("STAGES", "2"), ("TONE", "0.50"), ("MIX", "1.00"), ("OUT", "0.0 dB")]),
          ("DESTRUCT 2", "D2 Glitch Buffer", [("SIZE", "120 ms"), ("SPEED", "1.00"), ("REPEAT", "0.50"), ("POS", "0.00"),
                                              ("FB", "0.20"), ("XFADE", "5 ms"), ("FB MODE", "CLEAN", "c"), ("FREEZE", "OFF", "c"),
                                              ("MIX", "0.50"), ("OUT", "0.0 dB")])]),
        ("FM CHAIN", "avant Cross Audio", ORANGE,
         [("FILTER", "F4 Modal", [("MODAL", "BAR", "c"), ("MODES", "16"), ("DECAY", "1.2 s"), ("DAMP", "0.40"),
                                  ("BRIGHT", "0.60"), ("INHARM", "0.10"), ("FREEZE", "OFF", "c"), ("EXC", "NOISE", "c"),
                                  ("EXC LVL", "0.50"), ("MIX", "0.70"), ("OUT", "0.0 dB")]),
          ("DESTRUCT 1", "S1 Ring / Shifter", [("MODE", "RING", "c"), ("FREQ", "220 Hz"), ("SHIFT", "0 Hz"),
                                               ("CARRIER", "SINE", "c"), ("PHASE", "0.00"), ("STEREO", "0.00"), ("MIX", "0.50"),
                                               ("OUT", "0.0 dB")]),
          ("DESTRUCT 2", "Off", [])]),
        ("GLOBAL CHAIN", "après Cross Audio", TXT,
         [("FILTER", "Off", []),
          ("DESTRUCT 1", "Y1 Transient Destroyer", [("THRESH", "−18 dB"), ("RATIO", "4.0"), ("ATTACK", "5 ms"),
                                                    ("RELEASE", "80 ms"), ("KNEE", "3 dB"), ("GATE", "−60 dB"), ("TRANS.", "0.00"),
                                                    ("MAKEUP", "0.0 dB"), ("MIX", "1.00"), ("OUT", "0.0 dB")]),
          ("DESTRUCT 2", "Off", []),
          ("OUTPUT SAFETY", None, [("LIMITER", "OFF", "c"), ("CEILING", "−0.3 dB")])])]
cw = (1420 - 16) / 3
for c, (title, where, acc, mods) in enumerate(cols):
    x0 = 10 + c * (cw + 8)
    y0 = 240
    plate(x0, y0, cw, 892 - y0, title, acc)
    text(x0 + cw - 10, y0 + 13, where, font(8.5), DIM, "rm")
    yy = y0 + 30
    for name, typ, ctr in mods:
        rows = (len(ctr) + 6) // 7
        hh = 30 + rows * 78 + (6 if rows else 0)
        rect(x0 + 8, yy, cw - 16, hh, fill=(28, 31, 37), outline=(44, 49, 56), r=4)
        text(x0 + 18, yy + 15, name, font(9.5, True), TXT, "lm")
        if typ is not None:
            rect(x0 + 120, yy + 5, 190, 20, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
            text(x0 + 128, yy + 15, typ, font(9, True), TXT if typ != "Off" else DIM, "lm")
            drop(x0 + 300, yy + 15)
            if typ != "Off":
                rect(x0 + cw - 70, yy + 5, 54, 20, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
                text(x0 + cw - 43, yy + 15, "ARM", font(8.5, True), TXT, "mm")
        for k, it in enumerate(ctr):
            xx, yk = x0 + 12 + (k % 7) * 64, yy + 30 + (k // 7) * 78
            if len(it) == 3:
                chooser2(xx + 2, yk, it[0], it[1])
            else:
                knob(xx, yk, it[0], it[1], acc if acc != TXT else BLUE)
        yy += hh + 8
# menu ouvert par le clic sur DST1 de la chaîne WT
mx, my = sx + 292, sy + 64
items = ["Off", "N1 Asymmetric Wavefolder", "D1 Variable Rate Crusher", "Y1 Transient Destroyer", "S1 Ring/Frequency Shifter",
         "N2 Feedback Waveshaper", "D2 Glitch Buffer", "Y2 Envelope Shaper", "S2 Spectral Freeze"]
rect(mx, my, 210, 20 * len(items) + 8, fill=(38, 42, 49), outline=(120, 128, 138), r=4)
for k, it in enumerate(items):
    if k == 1:
        rect(mx + 4, my + 4 + k * 20, 202, 20, fill=(60, 90, 82), r=2)
    text(mx + 12, my + 14 + k * 20, it, font(9), TXT, "lm")

save(sys.argv[1] if len(sys.argv) > 1 else "sd-process-1-1440x900.png")

# Maquette de disposition de PERFORMANCE (lot suivant R2-J) : dessin à l'échelle 1440 x 900, hors plugin.
# Ce n'est PAS un rendu du plugin : zones, tailles et nombre de commandes seulement.
import math
import sys
from PIL import Image, ImageDraw, ImageFont

S = 2  # suréchantillonnage
W, H = 1440, 900
BG = (14, 16, 19)
PLATE = (24, 27, 32)
SCREEN = (10, 12, 14)
LINE = (52, 58, 66)
TXT = (214, 218, 224)
DIM = (128, 136, 146)
TEAL = (93, 202, 165)
ORANGE = (239, 159, 39)
PURPLE = (160, 140, 240)
GREEN = (29, 158, 117)
RED = (200, 60, 60)

img = Image.new("RGB", (W * S, H * S), BG)
d = ImageDraw.Draw(img, "RGBA")


def font(px, bold=False):
    name = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf" if bold else "/usr/share/fonts/opentype/inter/Inter-Regular.otf"
    try:
        return ImageFont.truetype(name, int(px * S))
    except OSError:
        return ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", int(px * S))


def mono(px):
    return ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", int(px * S))


def R(x, y, w, h):
    return [x * S, y * S, (x + w) * S, (y + h) * S]


def rect(x, y, w, h, fill=None, outline=None, width=1, r=0):
    d.rounded_rectangle(R(x, y, w, h), radius=r * S, fill=fill, outline=outline, width=int(width * S))


def text(x, y, s, f, fill=TXT, anchor="la"):
    d.text((x * S, y * S), s, font=f, fill=fill, anchor=anchor)


def line(pts, fill, width=1.0):
    d.line([(px * S, py * S) for px, py in pts], fill=fill, width=max(1, int(width * S)), joint="curve")


def plate(x, y, w, h, title, accent):
    rect(x, y, w, h, fill=PLATE, outline=LINE, r=5)
    rect(x + 8, y + 7, 3, 12, fill=accent)
    text(x + 16, y + 13, title, font(11.5, True), TXT, "lm")
    return (x + 8, y + 26, w - 16, h - 34)  # zone de contenu


def knob(x, y, label, value="0.00", accent=TEAL):
    # cellule NEXUS Micro : 64 x 74 ; niveau B choisi par le propriétaire : arc de valeur épais dans la couleur de la zone
    text(x + 32, y + 8, label, font(9.5), TXT, "mm")
    cx, cy, r = x + 32, y + 36, 14
    frac = (sum(ord(ch) for ch in label) % 70 + 15) / 100.0
    box = R(cx - r - 5, cy - r - 5, 2 * r + 10, 2 * r + 10)
    d.arc(box, 135, 405, fill=(48, 53, 60), width=int(3.2 * S))
    d.arc(box, 135, 135 + 270 * frac, fill=accent, width=int(3.2 * S))
    d.ellipse(R(cx - r, cy - r, 2 * r, 2 * r), fill=(40, 44, 50), outline=(96, 104, 116), width=S)
    a = math.radians(135 + 270 * frac)
    line([(cx + 4 * math.cos(a), cy + 4 * math.sin(a)), (cx + (r - 3) * math.cos(a), cy + (r - 3) * math.sin(a))], (255, 255, 255), 2)
    rect(x + 8, y + 58, 48, 14, fill=SCREEN, outline=LINE)
    text(x + 32, y + 65, value, mono(8.5), TXT, "mm")


def chooser(x, y, label, value):
    text(x + 32, y + 8, label, font(9.5), TXT, "mm")
    rect(x + 4, y + 24, 56, 24, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
    text(x + 32, y + 36, value, font(9, True), TXT, "mm")
    d.polygon([((x + 28) * S, (y + 58) * S), ((x + 36) * S, (y + 58) * S), ((x + 32) * S, (y + 63) * S)], fill=DIM)


def free(x, y):
    d.rounded_rectangle(R(x + 4, y + 6, 56, 62), radius=4 * S, outline=(70, 76, 86), width=S)
    text(x + 32, y + 37, "libre", font(9), DIM, "mm")


def knobs(x, y, items, accent, cols=4, gap=0):
    for k, it in enumerate(items):
        xx = x + (k % cols) * 72 + ((k % cols) // 3) * gap
        yy = y + (k // cols) * 82
        if it is None:
            free(xx, yy)
        elif isinstance(it, tuple) and len(it) == 3:
            chooser(xx, yy, it[0], it[1])
        else:
            lab, val = it if isinstance(it, tuple) else (it, "0.00")
            knob(xx, yy, lab, val, accent)


def screen(x, y, w, h, title, tags=()):
    rect(x, y, w, h, fill=SCREEN, outline=(70, 80, 90), r=3)
    text(x + 10, y + 12, title, font(9.5, True), TXT, "lm")
    tx = x + w - 8
    for t in reversed(tags):
        tw = d.textlength(t, font=font(8)) / S + 10
        rect(tx - tw, y + 5, tw, 14, outline=(70, 110, 100), r=2)
        text(tx - tw / 2, y + 12, t, font(8), TEAL, "mm")
        tx -= tw + 4
    return (x + 8, y + 24, w - 16, h - 32)


# ---------------------------------------------------------------- barre du haut (inchangée, esquissée)
text(10, 18, "SUBDESTRUCKT", font(12, True), PURPLE, "lm")
text(10, 32, "SYMBIOTIC HYBRID SYNTHESIZER", font(7), DIM, "lm")
for k, (lab, wd) in enumerate([("‹", 24), ("Init (0.1.0-b5)", 170), ("›", 24), ("PRESETS", 84), ("SAVE…", 84), ("UNDO", 70), ("REDO", 70)]):
    pass
bx = 216
for lab, wd in [("‹", 26), ("Init (0.1.0-b5)", 180), ("›", 26), ("PRESETS", 84), ("SAVE…", 80), ("UNDO", 72), ("REDO", 72)]:
    rect(bx, 12, wd, 26, fill=(34, 38, 44), outline=LINE, r=3)
    text(bx + wd / 2, 25, lab, font(9.5, True), TXT, "mm")
    bx += wd + 8
rect(1106, 6, 224, 38, outline=(120, 128, 138), r=3)
text(1120, 19, "PEAK", font(8, True), DIM, "lm")
text(1120, 31, "HOLD", font(8, True), DIM, "lm")
text(1262, 25, "−10.3", mono(15), TXT, "rm")
text(1266, 26, "dBFS", font(7.5), DIM, "lm")
rect(1342, 10, 88, 30, fill=RED, r=3)
text(1386, 25, "PANIC", font(11, True), (255, 255, 255), "mm")
for k, lab in enumerate(["PERFORMANCE", "SOUND DESIGN", "ENGINEERING"]):
    text(19 + k * 110, 63, lab, font(10, True), TXT if k == 0 else DIM, "lm")
line([(12, 76), (102, 76)], PURPLE, 2)
rect(730, 50, 218, 26, outline=(120, 128, 138), r=3)
text(752, 63, "AUTONOMY  AUTHORIZED · ARMED 0", font(8, True), TXT, "lm")
text(970, 64, "QUALITY Normal", font(9.5), TXT, "lm")
for lab, x0, wd in [("DRONE   OFF", 1096, 112), ("100%", 1220, 70), ("INSPECTOR   OFF", 1306, 124)]:
    rect(x0, 52, wd, 24, fill=(34, 38, 44), outline=LINE, r=3)
    text(x0 + wd / 2, 64, lab, font(9, True), TXT, "mm")
line([(0, 82), (W, 82)], LINE, 1)

# ---------------------------------------------------------------- géométrie
G = 8
Y0 = 90
STRIP_H = 112
STRIP_Y = H - G - STRIP_H
COL = 480
XC = G + COL + G
CW = W - 2 * (COL + 2 * G)
XR = XC + CW + G
TOP_H = 210
LOW_Y = Y0 + TOP_H + G
LOW_H = 272
BOT_Y = LOW_Y + LOW_H + G
BOT_H = STRIP_Y - G - BOT_Y

# ---------------------------------------------------------------- WAVETABLE : prisme
cx, cy, cw, ch = plate(G, Y0, COL, TOP_H, "WAVETABLE  //  PRISM", TEAL)
sx, sy, sw, sh = screen(cx, cy, cw, ch, "WAVE  ›  HARMONICS", ("BASE", "EFF"))
HN, DZ, A = 12, 23.0, 56.0
th = math.radians(30)
ct, st = math.cos(th), math.sin(th)
HWp = 165.0
D = (HN - 1) * DZ
pcx, pcy = sx + sw / 2 - 6, sy + sh / 2 + 6


def amp(h):
    return (1.0 / h) * math.exp(-((h / 6.0) ** 2) * 0.45) * (0.55 if h % 2 == 0 else 1.0)


def PX(xx, z):
    return pcx + xx * ct + (z - D / 2) * st


N = 160
line([(PX(-HWp, -DZ * 1.6), pcy), (PX(HWp, -DZ * 1.6), pcy)], (60, 66, 74), 1)
for h in range(HN, 0, -1):
    z = (h - 1) * DZ
    al = int(255 * (0.35 + 0.5 * (1 - (h - 1) / (HN - 1))))
    pts = [(PX(-HWp + 2 * HWp * i / N, z), pcy - A * amp(h) * math.sin(2 * math.pi * h * 1.5 * i / N)) for i in range(N + 1)]
    line(pts, ORANGE + (al,), 1.4)
sm = [sum(amp(h) * math.sin(2 * math.pi * h * 1.5 * i / N) for h in range(1, HN + 1)) for i in range(N + 1)]
mx = max(abs(v) for v in sm)
line([(PX(-HWp + 2 * HWp * i / N, -DZ * 1.6), pcy - A * 0.95 * sm[i] / mx) for i in range(N + 1)], TEAL, 2.6)
text(sx + 4, sy + sh - 8, "SRC   bank 16×4 · stored harmonics 1–12 · drag to rotate, double-click: front", font(8), DIM, "lm")

# ---------------------------------------------------------------- WAVETABLE : écran X-Y et commandes
cx, cy, cw, ch = plate(G, LOW_Y, COL, LOW_H, "WAVETABLE  //  POSITION  ·  TONE", TEAL)
XYW = 172
sx, sy, sw, sh = screen(cx, cy, XYW, ch, "X-Y", ())
gx0, gy0, gw, gh = sx, sy, sw, sh - 14
for i in range(17):
    line([(gx0 + gw * i / 16, gy0), (gx0 + gw * i / 16, gy0 + gh)], (40, 46, 52), 1)
for j in range(5):
    line([(gx0, gy0 + gh * j / 4), (gx0 + gw, gy0 + gh * j / 4)], (40, 46, 52), 1)
bxp, byp = 0.45, 0.5
tr = []
for k in range(110):
    s_ = k / 30.0
    tr.append((bxp + 0.24 * math.sin(2 * math.pi * 0.4 * s_), byp + 0.3 * math.sin(2 * math.pi * 0.6 * s_ + 0.6)))
for k in range(1, len(tr)):
    a = int(255 * 0.6 * (k / len(tr)) ** 2)
    line([(gx0 + tr[k - 1][0] * gw, gy0 + (1 - tr[k - 1][1]) * gh), (gx0 + tr[k][0] * gw, gy0 + (1 - tr[k][1]) * gh)], ORANGE + (a,), 1.6)
rx, ry = gx0 + bxp * gw, gy0 + (1 - byp) * gh
d.ellipse(R(rx - 7, ry - 7, 14, 14), outline=TEAL, width=int(1.5 * S))
ex, ey = gx0 + tr[-1][0] * gw, gy0 + (1 - tr[-1][1]) * gh
d.ellipse(R(ex - 3, ey - 3, 6, 6), fill=(250, 199, 117))
text(sx + 2, sy + sh - 5, "X 16 shapes · Y 4 tables", font(8), DIM, "lm")
kx = cx + XYW + 12
knobs(kx, cy, ["X", "Y", "WT Z", "LEVEL", "COARSE", "FINE", ("CUTOFF", "1.2 k"), ("RES", "0.20"), "WT CHAR", ("DST TYPE", "OFF", "c"), ("DST MIX", "0.50"), ("DST GAIN", "0.0 dB")], TEAL)

# ---------------------------------------------------------------- FM : écran de l'onde
cx, cy, cw, ch = plate(XR, Y0, COL, TOP_H, "FM  //  WAVE", ORANGE)
sx, sy, sw, sh = screen(cx, cy, cw, ch, "CARRIER  ›  FM", ("REF", "CALC"))
fcx, fcy, FHW, FA = sx + sw / 2, sy + sh / 2 + 2, 190.0, 56.0
ya = math.radians(25)
cY, sY = math.cos(ya), math.sin(ya)
F = 900.0


def FP(x, y, z):
    xr = x * cY + z * sY
    zr = -x * sY + z * cY
    s_ = F / (F + zr)
    return (fcx + xr * s_, fcy + y * s_)


line([FP(-FHW - 16, 0, 0), FP(FHW + 16, 0, 0)], (60, 66, 74), 1)
M = 22
for j in range(M - 1, -1, -1):
    q = j / M
    phi = q * math.pi / 2
    al = int(255 * 0.62 * (1 - q) ** 1.6)
    ph = 2 * math.pi * ((j * 7) % M) / M
    pts = []
    for k in range(N + 1):
        u = k / N
        y0_ = -FA * 0.9 * math.sin(4 * math.pi * u + 1.3 * math.sin(8 * math.pi * u + ph))
        pts.append(FP(-FHW + 2 * FHW * u, y0_ * math.cos(phi), y0_ * math.sin(phi)))
    line(pts, ORANGE + (al,), 1.4)
line([FP(-FHW + 2 * FHW * k / N, -FA * 0.9 * math.sin(4 * math.pi * k / N), 0) for k in range(N + 1)], GREEN, 2.8)
text(sx + 4, sy + sh - 8, "SRC   computed from settings (not a measurement) · drum 2 s · drag to rotate", font(8), DIM, "lm")

# ---------------------------------------------------------------- FM : réseau et commandes
cx, cy, cw, ch = plate(XR, LOW_Y, COL, LOW_H, "FM  //  NETWORK  ·  TONE", ORANGE)
sx, sy, sw, sh = screen(cx, cy, XYW, ch, "NETWORK", ())
nodes = {"OP1": (0.55, 0.14), "OP2": (0.55, 0.40), "OP3": (0.55, 0.66), "OP4": (0.55, 0.92), "WT": (0.12, 0.53), "BUS": (0.92, 0.53)}


def NP(n):
    return (sx + nodes[n][0] * sw, sy + nodes[n][1] * (sh - 6))


line([NP("WT"), NP("OP1")], PURPLE, 1.4)
line([NP("OP2"), (NP("OP2")[0] + 16, (NP("OP1")[1] + NP("OP2")[1]) / 2), NP("OP1")], ORANGE, 1.4)
for n, col in [("OP1", ORANGE), ("OP2", ORANGE), ("OP3", ORANGE), ("OP4", ORANGE), ("WT", TEAL), ("BUS", PURPLE)]:
    px_, py_ = NP(n)
    d.ellipse(R(px_ - 10, py_ - 10, 20, 20), fill=col)
    text(px_, py_, n, font(6.5, True), (20, 20, 20), "mm")
knobs(cx + XYW + 12, cy, [("FM INDEX", "1.00 rad"), "FM FDBK", ("CUTOFF", "1.2 k"), ("RES", "0.20"), "FM CHAR", ("FB RESET", "NOTE", "c"), None, None, None, ("DST TYPE", "OFF", "c"), ("DST MIX", "0.50"), ("DST GAIN", "0.0 dB")], ORANGE)

# ---------------------------------------------------------------- troisième rangée : LFO complets (gauche), opérateurs FM (droite)
cx, cy, cw, ch = plate(G, BOT_Y, COL, BOT_H, "LFO  1 – 4", PURPLE)
lf = []
for n in range(1, 5):
    lf += [("L%d RATE" % n, "1.0 Hz"), ("L%d SHAPE" % n, "SINE", "c"), ("L%d PHASE" % n, "0°")]
knobs(cx + (cw - (6 * 72 - 8 + 16)) / 2, cy + 2, lf, PURPLE, cols=6, gap=16)
cx, cy, cw, ch = plate(XR, BOT_Y, COL, BOT_H, "FM  //  OPERATORS  1 – 4", ORANGE)
op = []
for n in range(1, 5):
    op += [("OP%d RATIO" % n, "1.00"), ("OP%d FINE" % n, "0 ct"), ("OP%d LVL" % n, "0.00")]
knobs(cx + (cw - (6 * 72 - 8 + 16)) / 2, cy + 2, op, ORANGE, cols=6, gap=16)

# ---------------------------------------------------------------- SYMBIOTIC CORE : « figure croisée » (écran X-Y des deux moteurs) + 3 boutons
SCR = 308
CORE_H = 26 + SCR + 8
cx, cy, cw, ch = plate(XC, Y0, CW, CORE_H, "SYMBIOTIC CORE", PURPLE)
grp = SCR + 16 + 64
gx = cx + (cw - grp) / 2
sx, sy, sw, sh = screen(gx, cy, SCR, SCR, "WT  ×  FM", ("CALC",))
ox, oy, RR = sx + sw / 2, sy + (sh - 12) / 2, min(sw, sh - 12) / 2 - 10
line([(sx, oy), (sx + sw, oy)], (50, 56, 62), 1)
line([(ox, sy), (ox, sy + sh - 12)], (50, 56, 62), 1)
ref = [(ox + RR * math.sin(2 * math.pi * k / 300), oy - RR * math.sin(4 * math.pi * k / 300)) for k in range(301)]
for k in range(0, 300, 6):
    line(ref[k:k + 4], (150, 150, 150), 1)
xa, ya_, za = 0.7, 0.3, 1.0
fig = []
for k in range(601):
    u = 2 * math.pi * k / 600
    fig.append((ox + RR * math.sin(u + 1.6 * za * ya_ * math.sin(2 * u)), oy - RR * math.sin(2 * u + 1.6 * za * xa * math.sin(u))))
line(fig, (250, 199, 117), 2.2)
text(sx + 2, sy + sh - 4, "SRC   computed from settings · horizontal: wavetable · vertical: FM", font(8), DIM, "lm")
kx = gx + SCR + 16
ky = cy + (SCR - (3 * 74 + 2 * 8)) / 2
for k, lab in enumerate(["WT→FM", "FM→WT", "CROSS LVL"]):
    knob(kx, ky + k * 82, lab, "1.00", PURPLE)

# ---------------------------------------------------------------- MONITOR
MON_Y = Y0 + CORE_H + G
MON_H = 141
cx, cy, cw, ch = plate(XC, MON_Y, CW, MON_H, "MONITOR", (200, 200, 210))
rect(XC + CW - 196, MON_Y + 4, 188, 18, fill=(34, 38, 44), outline=LINE, r=2)
text(XC + CW - 149, MON_Y + 13, "SCOPE", font(8.5, True), TXT, "mm")
text(XC + CW - 55, MON_Y + 13, "SPECTRUM", font(8.5), DIM, "mm")
sx, sy, sw, sh = screen(cx, cy, cw, ch, "SCOPE", ("MEAS",))
pts = []
for k in range(201):
    u = k / 200
    v = 0.55 * math.sin(2 * math.pi * 6 * u) + 0.25 * math.sin(2 * math.pi * 12 * u + 0.8) + 0.12 * math.sin(2 * math.pi * 18 * u)
    pts.append((sx + sw * u, sy + (sh - 12) / 2 - v * (sh - 24) / 2))
line([(sx, sy + (sh - 12) / 2), (sx + sw, sy + (sh - 12) / 2)], (50, 56, 62), 1)
line(pts, TXT, 1.3)
text(sx + 2, sy + sh - 4, "SRC   final output, mono (L+R)/2", font(8), DIM, "lm")

# zone libérée sous le MONITOR (un tiers de sa hauteur)
FZ_Y = MON_Y + MON_H + G
FZ_H = 63
FR_Y = FZ_Y + FZ_H + G
FR_H = STRIP_Y - G - FR_Y
rect(XC, FZ_Y, CW, FZ_H, fill=PLATE, outline=LINE, r=5)
cwd = (CW - 16 - 2 * 8) / 3
for k, (lab, acc) in enumerate([("WT FILTER TYPE", TEAL), ("FM FILTER TYPE", ORANGE), ("GLOBAL FILTER TYPE", (200, 200, 210))]):
    fx = XC + 8 + k * (cwd + 8)
    rect(fx, FZ_Y + 8, 3, 10, fill=acc)
    text(fx + 8, FZ_Y + 13, lab, font(9, True), TXT, "lm")
    rect(fx, FZ_Y + 24, cwd, 30, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
    text(fx + 10, FZ_Y + 39, "OFF", font(10, True), TXT, "lm")
    d.polygon([((fx + cwd - 18) * S, (FZ_Y + 36) * S), ((fx + cwd - 8) * S, (FZ_Y + 36) * S), ((fx + cwd - 13) * S, (FZ_Y + 43) * S)], fill=DIM)

# rangée libérée par la réduction du Core
cx, cy, cw, ch = plate(XC, FR_Y, CW, FR_H, "MOVEMENT   ·   GLOBAL DISTORTION 1", (200, 200, 210))
knobs(cx + (cw - (6 * 72 - 8 + 16)) / 2, cy + (ch - 74) / 2, [("S&H RATE", "2.0 Hz"), ("SMOOTH", "1.0 Hz"), ("CHAOS", "0.5 Hz"), ("DST TYPE", "OFF", "c"), ("DST MIX", "0.50"), ("DST GAIN", "0.0 dB")], PURPLE, cols=6, gap=16)

# ---------------------------------------------------------------- bandeau du bas
groups = [("AMP ENVELOPE", ["DELAY", "ATTACK", "HOLD", "DECAY", "SUSTAIN", "RELEASE", "CURVE"], (200, 200, 210)),
          ("GLOBAL FILTER", [("CUTOFF", "1.2 k"), ("RES", "0.20")], (200, 200, 210)),
          ("MACROS", ["Macro 1", "Macro 2", "Macro 3", "Macro 4"], PURPLE),
          ("BALANCE", ["BALANCE"], PURPLE),
          ("OUTPUT", [("OUT GAIN", "−6.0 dB")], (200, 200, 210))]
need = sum(len(g[1]) * 64 + (len(g[1]) - 1) * 8 + 16 for g in groups) + G * (len(groups) - 1)
extra = (W - 2 * G - need) / len(groups)
x = G
for title, items, acc in groups:
    wd = len(items) * 64 + (len(items) - 1) * 8 + 16 + extra
    cx, cy, cw, ch = plate(x, STRIP_Y, wd, STRIP_H, title, acc)
    inner = len(items) * 64 + (len(items) - 1) * 8
    knobs(cx + (cw - inner) / 2, cy + 2, items, acc, cols=len(items))
    x += wd + G

out = img.resize((W, H), Image.LANCZOS)
# bandeau d'avertissement au-dessus de la maquette
final = Image.new("RGB", (W, H + 34), (60, 44, 10))
fd = ImageDraw.Draw(final)
fd.text((12, 17), "MAQUETTE DE DISPOSITION n° 8, dessinée hors du plugin, à l'échelle 1440 × 900. Ce n'est pas le rendu final : zones, tailles et nombre de boutons seulement.",
        font=ImageFont.truetype("/usr/share/fonts/opentype/inter/Inter-SemiBold.otf", 15), fill=(250, 225, 170), anchor="lm")
final.paste(out, (0, 34))
final.save(sys.argv[1])
print("ok", sys.argv[1], final.size, "colonnes", COL, "centre", CW, "rangee 3", BOT_H, "moniteur", MON_H, "rangee libre", FR_H, "bandeau: besoin", need)

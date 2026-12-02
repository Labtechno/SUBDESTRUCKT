# Maquette de disposition de SOUND DESIGN > MODULATION (étape 3 du plan, INC-14, INC-16 b, INC-17) : dessin à l'échelle
# 1440 x 900, hors plugin. Ce n'est PAS un rendu du plugin : zones, tailles et nombre de commandes seulement.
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
    text(19 + k * 110, 63, lab, font(10, True), TXT if k == 1 else DIM, "lm")
line([(112, 76), (206, 76)], PURPLE, 2)
rect(730, 50, 218, 26, outline=(120, 128, 138), r=3)
text(752, 63, "AUTONOMY  AUTHORIZED · ARMED 0", font(8, True), TXT, "lm")
text(970, 64, "QUALITY Normal", font(9.5), TXT, "lm")
for lab, x0, wd in [("DRONE   OFF", 1096, 112), ("100%", 1220, 70), ("INSPECTOR   OFF", 1306, 124)]:
    rect(x0, 52, wd, 24, fill=(34, 38, 44), outline=LINE, r=3)
    text(x0 + wd / 2, 64, lab, font(9, True), TXT, "mm")
line([(0, 82), (W, 82)], LINE, 1)

# ---------------------------------------------------------------- page SOUND DESIGN > MODULATION, sans sous-onglets
BLUE = (96, 150, 235)
for k, lab in enumerate(["ENGINES", "PROCESS", "MODULATION"]):
    text(21 + k * 82, 101, lab, font(9.5, True), TXT if k == 2 else DIM, "lm")
line([(184, 112), (262, 112)], BLUE, 2)


def chooser2(x, y, label, value):  # sélecteur compact (cellule 60 x 74)
    text(x + 30, y + 8, label, font(9.5), TXT, "mm")
    rect(x + 3, y + 24, 54, 24, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
    text(x + 30, y + 36, value, font(8.5, True), TXT, "mm")


def env_graph(x, y, w, h, pts, ms_max, accent):
    rect(x, y, w, h, fill=SCREEN, outline=(70, 80, 90), r=3)
    # axe du temps réel (graduations en ms / s) ; zoom à la molette, glisser = déplacer un point
    for k in range(5):
        tx = x + 6 + (w - 12) * k / 4
        line([(tx, y + h - 14), (tx, y + h - 10)], DIM, 1)
        v = ms_max * k / 4
        lab = f"{v / 1000:.2g} s" if v >= 1000 else f"{v:.0f} ms"
        text(tx, y + h - 5, lab if k else "0", font(7), DIM, "mm")
    X = lambda t: x + 6 + (w - 12) * t / ms_max
    Y = lambda v: y + 8 + (h - 30) * (1 - v)
    poly = [(X(t), Y(v)) for t, v in pts]
    # segments courbés (courbe réglée à la souris)
    curve = []
    for (t0, v0), (t1, v1) in zip(pts, pts[1:]):
        for i in range(17):
            u = i / 16
            e = u ** 0.45 if v1 > v0 else 1 - (1 - u) ** 2.2
            curve.append((X(t0 + (t1 - t0) * u), Y(v0 + (v1 - v0) * e)))
    d.polygon([(px * S, py * S) for px, py in curve + [(curve[-1][0], Y(0)), (curve[0][0], Y(0))]], fill=accent + (40,))
    line(curve, accent, 1.6)
    for px, py in poly[1:]:
        d.ellipse(R(px - 3.5, py - 3.5, 7, 7), fill=(255, 255, 255), outline=accent, width=S)
    text(x + w - 6, y + 10, "zoom ↔", font(7), DIM, "rm")


# ---- ENVELOPES : les cinq enveloppes visibles ensemble, une rangée chacune
ex, ey, ew, eh = 10, 120, 992, 620
plate(ex, ey, ew, eh, "ENVELOPES", BLUE)
envs = [
    ("AMP", [(0, 0), (5, 1), (5, 1), (255, .8), (900, .8), (1200, 0)], 1600,
     [("DLY", "0 ms"), ("ATK", "5 ms"), ("HOLD", "0 ms"), ("DEC", "250 ms"), ("SUS", "0.80"), ("REL", "300 ms"), ("VEL", "1.00")],
     [("CURVE", "LIN"), ("TRIG", "VOICE"), ("LOOP", "—"), ("SYNC", "OFF")]),
    ("WT", [(0, 0), (40, 1), (40, 1), (440, .5), (1100, .5), (1500, 0)], 1600,
     [("DLY", "0 ms"), ("ATK", "40 ms"), ("HOLD", "0 ms"), ("DEC", "400 ms"), ("SUS", "0.50"), ("REL", "400 ms"), None],
     [("CURVE", "EXP"), ("TRIG", "VOICE"), ("LOOP", "OFF"), ("SYNC", "OFF")]),
    ("FM", [(0, 0), (2, 1), (2, 1), (180, .2), (1100, .2), (1300, 0)], 1600,
     [("DLY", "0 ms"), ("ATK", "2 ms"), ("HOLD", "0 ms"), ("DEC", "180 ms"), ("SUS", "0.20"), ("REL", "200 ms"), None],
     [("CURVE", "EXP"), ("TRIG", "NOTE"), ("LOOP", "OFF"), ("SYNC", "OFF")]),
    ("AUX1", [(0, 0), (100, 0), (600, 1), (600, 1), (900, .6), (1100, .6), (1500, 0)], 1600,
     [("DLY", "100 ms"), ("ATK", "500 ms"), ("HOLD", "0 ms"), ("DEC", "300 ms"), ("SUS", "0.60"), ("REL", "400 ms"), None],
     [("CURVE", "LIN"), ("TRIG", "GATE"), ("LOOP", "ON"), ("SYNC", "1/4")]),
    ("AUX2", [(0, 0), (10, 1), (10, 1), (60, 0), (1600, 0)], 1600,
     [("DLY", "0 ms"), ("ATK", "10 ms"), ("HOLD", "0 ms"), ("DEC", "50 ms"), ("SUS", "0.00"), ("REL", "100 ms"), None],
     [("CURVE", "LIN"), ("TRIG", "VOICE"), ("LOOP", "OFF"), ("SYNC", "OFF")]),
]
for r, (name, pts, mx, kn, ch) in enumerate(envs):
    y0 = ey + 28 + r * 118
    if r:
        line([(ex + 10, y0 - 4), (ex + ew - 10, y0 - 4)], (40, 45, 52), 1)
    rect(ex + 10, y0 + 6, 3, 14, fill=BLUE)
    text(ex + 18, y0 + 13, name, font(10.5, True), TXT, "lm")
    env_graph(ex + 10, y0 + 26, 250, 84, pts, mx, BLUE)
    for k, it in enumerate(kn):
        if it is None:
            continue
        knob(ex + 270 + k * 62, y0 + 18, it[0], it[1], BLUE)
    for k, (lab, val) in enumerate(ch):
        if val == "—":
            continue
        chooser2(ex + 270 + 7 * 62 + 6 + k * 60, y0 + 18, lab, val)

# ---- LFO : quatre LFO visibles ensemble ; aperçu de l'onde sur la phase réelle et éditeur Custom toujours visible
lx, ly, lw, lh = 1010, 120, 420, 620
plate(lx, ly, lw, lh, "LFO", BLUE)
waves = ["sine", "tri", "custom", "saw"]
for r in range(4):
    y0 = ly + 28 + r * 148
    if r:
        line([(lx + 10, y0 - 4), (lx + lw - 10, y0 - 4)], (40, 45, 52), 1)
    rect(lx + 10, y0 + 6, 3, 14, fill=BLUE)
    text(lx + 18, y0 + 13, f"LFO{r + 1}", font(10.5, True), TXT, "lm")
    gx, gy, gw, gh = lx + 10, y0 + 26, 184, 108
    rect(gx, gy, gw, gh, fill=SCREEN, outline=(70, 80, 90), r=3)
    for k in range(1, 4):
        line([(gx + gw * k / 4, gy + 4), (gx + gw * k / 4, gy + gh - 4)], (30, 36, 42), 1)
    line([(gx + 4, gy + gh / 2), (gx + gw - 4, gy + gh / 2)], (40, 46, 54), 1)
    pts = []
    w = waves[r]
    cps = [(0, .5), (.15, .95), (.35, .3), (.55, .8), (.8, .1), (1, .5)]
    for i in range(121):
        u = i / 120
        if w == "sine":
            v = .5 + .42 * math.sin(2 * math.pi * u)
        elif w == "tri":
            v = .5 + .42 * (1 - 4 * abs(u - .5)) * -1 if False else .08 + .84 * (1 - abs(2 * u - 1))
        elif w == "saw":
            v = .92 - .84 * u
        else:
            for (u0, v0), (u1, v1) in zip(cps, cps[1:]):
                if u0 <= u <= u1:
                    t = (u - u0) / (u1 - u0)
                    v = v0 + (v1 - v0) * (3 * t * t - 2 * t ** 3)
                    break
        pts.append((gx + 6 + (gw - 12) * u, gy + 8 + (gh - 16) * (1 - v)))
    line(pts, BLUE, 1.6)
    ph = [.30, .62, .15, .80][r]
    px = gx + 6 + (gw - 12) * ph
    line([(px, gy + 4), (px, gy + gh - 4)], (255, 255, 255, 140), 1)  # phase réelle publiée
    if w == "custom":
        for u, v in cps:
            cx, cy = gx + 6 + (gw - 12) * u, gy + 8 + (gh - 16) * (1 - v)
            d.ellipse(R(cx - 3.5, cy - 3.5, 7, 7), fill=(255, 255, 255), outline=BLUE, width=S)
        text(gx + gw - 6, gy + 10, "CUSTOM", font(7.5, True), BLUE, "rm")
    else:
        text(gx + gw - 6, gy + 10, "glisser = Custom", font(7), DIM, "rm")
    cx0 = lx + 204
    chooser2(cx0, y0 + 2, "SHAPE", ["SINE", "TRI", "CUSTOM", "SAW"][r])
    knob(cx0 + 64, y0 + 2, "RATE", ["1.00 Hz", "0.25 Hz", "1/8", "4.0 Hz"][r], BLUE)
    chooser2(cx0 + 132, y0 + 2, "SYNC", ["OFF", "OFF", "ON", "OFF"][r])
    knob(cx0, y0 + 74, "PHASE", "0.000", BLUE)
    chooser2(cx0 + 66, y0 + 74, "DIV", "1/8")
    chooser2(cx0 + 132, y0 + 74, "RETRIG", ["FREE", "NOTE", "FREE", "NOTE"][r])

# ---- RANDOM · CHAOS · FOLLOW : neuf commandes sur une rangée, plus la place réservée à la page MATRIX (étape 4)
bx0, by0, bw, bh = 10, 748, 1420, 144
plate(bx0, by0, bw, bh, "RANDOM · CHAOS · FOLLOW", BLUE)
groups = [("Random", [("S&H RATE", "2.00 Hz"), ("SMOOTH", "1.00 Hz")]), ("Chaos", [("RATE", "0.500 Hz")]),
          ("Follower 1", [("ATK", "10 ms"), ("REL", "200 ms")]), ("Follower 2", [("ATK", "10 ms"), ("REL", "200 ms")]),
          ("Follower 3", [("ATK", "10 ms"), ("REL", "200 ms")])]
gx = bx0 + 12
for name, items in groups:
    text(gx, by0 + 42, name, font(9, True), DIM, "lm")
    for k, (lab, val) in enumerate(items):
        knob(gx + k * 66, by0 + 54, lab, val, BLUE)
    gx += len(items) * 66 + 26
rect(gx + 20, by0 + 36, bx0 + bw - gx - 32, bh - 48, outline=(70, 76, 86), r=4)
text(gx + 20 + (bx0 + bw - gx - 32) / 2, by0 + 36 + (bh - 48) / 2 - 8, "libre : accès à la page MATRIX (étape 4, INC-20)",
     font(10), DIM, "mm")
text(gx + 20 + (bx0 + bw - gx - 32) / 2, by0 + 36 + (bh - 48) / 2 + 10, "glisser un LFO ou une enveloppe sur un bouton : étape 4 (INC-18)",
     font(9), DIM, "mm")

out = sys.argv[1] if len(sys.argv) > 1 else "sd-modulation-1-1440x900.png"
img.resize((W, H), Image.LANCZOS).save(out)
print(out)

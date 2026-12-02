# Fonctions communes des maquettes de SOUND DESIGN (R2-M) : dessin hors plugin, échelle 1440 x 900.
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


BLUE = (96, 150, 235)


def top_bar():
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



def sub_nav(items, active, accent):
    x = 21
    for k, lab in enumerate(items):
        w = d.textlength(lab, font=font(9.5, True)) / S
        text(x, 101, lab, font(9.5, True), TXT if k == active else DIM, "lm")
        if k == active:
            line([(x - 2, 112), (x + w + 2, 112)], accent, 2)
        x += w + 28


def chooser2(x, y, label, value):  # sélecteur compact (cellule 60 x 74)
    text(x + 30, y + 8, label, font(9.5), TXT, "mm")
    rect(x + 3, y + 24, 54, 24, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
    text(x + 30, y + 36, value, font(8.5, True), TXT, "mm")


def section(x, y, w, title):
    text(x, y + 6, "— " + title, font(9, True), DIM, "lm")


def save(name):
    img.resize((W, H), Image.LANCZOS).save(name)
    print(name)


def drop(x, y):  # flèche de liste déroulante
    d.polygon([((x - 4) * S, (y - 2) * S), ((x + 4) * S, (y - 2) * S), (x * S, (y + 3) * S)], fill=DIM)

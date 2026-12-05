# Fonctions communes des maquettes d'ENGINEERING (R2-S, étape 7) : copie de celles de BANK LAB (R2-R), dessin hors
# plugin, échelle 1440 x 900 ; ajouts : onglets sur une rangée, bouton rotatif, choix segmenté, interrupteur.
# Reprend les fonctions des maquettes de SOUND DESIGN (R2-M) ; couleurs des jetons du plugin (ui/DesignTokens.h).
import math
import struct
from PIL import Image, ImageDraw, ImageFont

S = 2  # suréchantillonnage
W, H = 1440, 900
BG = (22, 26, 29)          # chassis
PLATE = (28, 33, 37)       # panel
EDGE = (42, 49, 55)        # panelEdge
SCREEN = (13, 18, 21)      # glass
SCREEN_EDGE = (38, 48, 58)
LINE = (52, 60, 67)        # titanium
TXT = (220, 228, 233)      # text
DIM = (152, 165, 174)      # textDim
MUTE = (125, 138, 147)     # textMute
WT = (92, 226, 203)        # wt
FM = (242, 160, 94)        # fm
CROSS = (176, 149, 255)    # cross
MOD = (127, 169, 232)      # mod
WARN = (230, 195, 90)      # warn
RED = (224, 82, 74)        # alert
BTN = (34, 40, 45)

img = None
d = None


def new_canvas():
    global img, d
    img = Image.new("RGB", (W * S, H * S), BG)
    d = ImageDraw.Draw(img, "RGBA")
    return img, d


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
    d.rounded_rectangle(R(x, y, w, h), radius=r * S, fill=fill, outline=outline, width=max(1, int(width * S)))


def text(x, y, s, f, fill=TXT, anchor="la"):
    d.text((x * S, y * S), s, font=f, fill=fill, anchor=anchor)


def tw(s, f):
    return d.textlength(s, font=f) / S


def line(pts, fill, width=1.0):
    d.line([(px * S, py * S) for px, py in pts], fill=fill, width=max(1, int(width * S)), joint="curve")


def dashed_h(x0, x1, y, fill, dash=4, gap=4, width=1.0):
    x = x0
    while x < x1:
        line([(x, y), (min(x + dash, x1), y)], fill, width)
        x += dash + gap


def dashed_v(x, y0, y1, fill, dash=4, gap=4, width=1.0):
    y = y0
    while y < y1:
        line([(x, y), (x, min(y + dash, y1))], fill, width)
        y += dash + gap


def plate(x, y, w, h, title, accent, sub=None):
    rect(x, y, w, h, fill=PLATE, outline=EDGE, r=5)
    rect(x + 8, y + 9, 3, 12, fill=accent)
    text(x + 16, y + 15, title, font(11.5, True), TXT, "lm")
    if sub:
        text(x + 22 + tw(title, font(11.5, True)), y + 15, sub, font(9.5), DIM, "lm")


def button(x, y, w, label, h=24, accent=None, active=False, dim=False, filled=False):
    if filled and accent:
        rect(x, y, w, h, fill=accent, r=3)
        text(x + w / 2, y + h / 2, label, font(9.5, True), (12, 16, 18), "mm")
        return
    rect(x, y, w, h, fill=(44, 52, 58) if active else BTN, outline=(accent if active and accent else LINE), width=1.4 if active else 1, r=3)
    if accent and not active:
        rect(x + 6, y + h / 2 - 5, 2, 10, fill=accent)
    text(x + w / 2 + (3 if accent and not active else 0), y + h / 2, label, font(9.5, True), MUTE if dim else TXT, "mm")


def drop(x, y):  # flèche de liste déroulante
    d.polygon([((x - 4) * S, (y - 2) * S), ((x + 4) * S, (y - 2) * S), (x * S, (y + 3) * S)], fill=DIM)


def chooser(x, y, w, label, h=24):
    rect(x, y, w, h, fill=BTN, outline=LINE, r=3)
    rect(x + 6, y + h / 2 - 5, 2, 10, fill=DIM)
    text(x + 14, y + h / 2, label, font(9.5), TXT, "lm")
    drop(x + w - 12, y + h / 2)


def field(x, y, w, label, h=24, mono_font=False):
    rect(x, y, w, h, fill=SCREEN, outline=LINE, r=3)
    text(x + 8, y + h / 2, label, mono(9) if mono_font else font(9.5), TXT, "lm")


def top_bar(active=2):
    text(10, 18, "SUBDESTRUCKT", font(12, True), CROSS, "lm")
    text(10, 32, "SYMBIOTIC HYBRID SYNTHESIZER", font(7), DIM, "lm")
    bx = 216
    for lab, wd in [("‹", 26), ("Init (0.1.0-b5)", 180), ("›", 26), ("PRESETS", 84), ("SAVE…", 80), ("UNDO", 72), ("REDO", 72)]:
        rect(bx, 12, wd, 26, fill=BTN, outline=LINE, r=3)
        text(bx + wd / 2, 25, lab, font(9.5, True), TXT, "mm")
        bx += wd + 8
    rect(1106, 6, 224, 38, outline=(120, 128, 138), r=3)
    text(1120, 19, "PEAK", font(8, True), DIM, "lm")
    text(1120, 31, "HOLD", font(8, True), DIM, "lm")
    text(1262, 25, "−10.3", mono(15), TXT, "rm")
    text(1266, 26, "dBFS", font(7.5), DIM, "lm")
    rect(1342, 10, 88, 30, fill=RED, r=3)
    text(1386, 25, "PANIC", font(11, True), (255, 255, 255), "mm")
    xs = [19, 119, 229]
    for k, lab in enumerate(["PERFORMANCE", "SOUND DESIGN", "ENGINEERING"]):
        text(xs[k], 63, lab, font(10, True), TXT if k == active else DIM, "lm")
    a = xs[active]
    line([(a - 2, 76), (a + tw(["PERFORMANCE", "SOUND DESIGN", "ENGINEERING"][active], font(10, True)) + 2, 76)], CROSS, 2)
    rect(730, 50, 218, 26, outline=(120, 128, 138), r=3)
    text(752, 63, "AUTONOMY  AUTHORIZED · ARMED 0", font(8, True), TXT, "lm")
    text(970, 64, "QUALITY Normal", font(9.5), TXT, "lm")
    for lab, x0, wd in [("DRONE   OFF", 1096, 112), ("100%", 1220, 70), ("INSPECTOR   OFF", 1306, 124)]:
        rect(x0, 52, wd, 24, fill=BTN, outline=LINE, r=3)
        text(x0 + wd / 2, 64, lab, font(9, True), TXT, "mm")
    line([(0, 82), (W, 82)], LINE, 1)


def eng_tabs(active_group=2, tool="BANK LAB"):
    x = 21
    for k, lab in enumerate(["NETWORK", "MODULATION", "BANK LAB", "STATE", "TOOLS"]):
        w = tw(lab, font(9.5, True))
        text(x, 101, lab, font(9.5, True), TXT if k == active_group else DIM, "lm")
        if k == active_group:
            line([(x - 6, 114), (x + w + 6, 114)], CROSS, 2)
        x += w + 26
    x += 18
    w = tw(tool, font(9.5, True))
    text(x, 101, tool, font(9.5, True), TXT, "lm")
    line([(x - 6, 114), (x + w + 6, 114)], CROSS, 2)


def load_bank(path, nx, ny):
    with open(path, "rb") as f:
        data = f.read()
    n = len(data) // 4
    vals = struct.unpack("<%df" % n, data)
    assert n == nx * ny * 2048, (n, nx, ny)
    return [list(vals[k * 2048:(k + 1) * 2048]) for k in range(nx * ny)]


def norm(wave):
    m = max(1e-9, max(abs(v) for v in wave))
    return [v / m for v in wave]


def wave_path(x, y, w, h, wave, pts=96, amp=0.42):
    wv = norm(wave)
    cy = y + h / 2
    out = []
    for i in range(pts + 1):
        k = min(2047, int(i * 2048 / pts))
        out.append((x + w * i / pts, cy - amp * h * wv[k]))
    return out


def vignette(x, y, w, h, wave, state="", label=None):
    # state : "" ; "sel" (sélection) ; "edit" (forme dessinée) ; "drop" ; "ghost"
    fill = SCREEN
    if state in ("sel", "edit"):
        fill = (16, 40, 38)
    rect(x, y, w, h, fill=fill, outline=SCREEN_EDGE, r=3)
    line([(x + 3, y + h / 2), (x + w - 3, y + h / 2)], (40, 50, 58), 1)
    col = WT if state != "ghost" else (92, 226, 203, 110)
    line(wave_path(x + 3, y + 3, w - 6, h - 6, wave, pts=max(24, int(w))), col, 1.2)
    if state == "sel":
        rect(x - 1, y - 1, w + 2, h + 2, outline=WT, width=1.6, r=4)
    if state == "edit":
        rect(x - 2, y - 2, w + 4, h + 4, outline=TXT, width=2.0, r=4)
    if label:
        text(x + 4, y + 4, label, font(7.5, True), DIM, "la")


def callout(x, y, s, anchor_pt=None, fill=WARN, f=None):
    f = f or font(9.5, True)
    w = tw(s, f) + 16
    rect(x, y, w, 22, fill=(30, 30, 22), outline=fill, r=4)
    text(x + 8, y + 11, s, f, fill, "lm")
    if anchor_pt:
        ax, ay = anchor_pt
        line([(x + (w if ax > x + w else 0), y + 11), (ax, ay)], fill, 1.2)
        d.ellipse(R(ax - 2.5, ay - 2.5, 5, 5), fill=fill)
    return w


def number_badge(x, y, n, fill=WARN):
    d.ellipse(R(x - 9, y - 9, 18, 18), fill=fill)
    text(x, y, str(n), font(10, True), (20, 20, 16), "mm")


def save(name):
    img.resize((W, H), Image.LANCZOS).save(name)
    print(name)


def eng_tabs1(active="SETUP"):
    # R2-S : une seule rangée d'onglets, sans second niveau
    x = 21
    for lab in ["FM NETWORK", "CROSS NETWORK", "MODULATION", "BANK LAB", "SETUP", "TOOLS"]:
        w = tw(lab, font(9.5, True))
        text(x, 101, lab, font(9.5, True), TXT if lab == active else DIM, "lm")
        if lab == active:
            line([(x - 6, 114), (x + w + 6, 114)], CROSS, 2)
        x += w + 30


def knob(cx, cy, r, label, value, accent=WT, frac=0.5, label_font=None):
    f = label_font or font(8.5, True)
    text(cx, cy - r - 9, label, f, DIM, "mm")
    d.ellipse(R(cx - r, cy - r, 2 * r, 2 * r), fill=(30, 36, 40), outline=LINE, width=int(1.2 * S))
    a0, a1 = 135, 405
    d.arc(R(cx - r - 3, cy - r - 3, 2 * r + 6, 2 * r + 6), a0, a0 + (a1 - a0) * frac, fill=accent, width=int(2.2 * S))
    ang = math.radians(a0 + (a1 - a0) * frac)
    line([(cx, cy), (cx + (r - 3) * math.cos(ang), cy + (r - 3) * math.sin(ang))], TXT, 1.6)
    rect(cx - 24, cy + r + 5, 48, 15, fill=SCREEN, outline=LINE, r=2)
    text(cx, cy + r + 12.5, value, font(8.5), TXT, "mm")


def segmented(x, y, labels, active, w=64, h=22, accent=WT):
    for k, lab in enumerate(labels):
        on = k == active
        rect(x + k * w, y, w - 2, h, fill=(30, 58, 54) if on else BTN, outline=accent if on else LINE, width=1.4 if on else 1, r=3)
        text(x + k * w + (w - 2) / 2, y + h / 2, lab, font(9, True), TXT if on else DIM, "mm")


def toggle(x, y, w, label, state="OFF", on=False, accent=WT, h=24):
    rect(x, y, w, h, fill=BTN, outline=LINE, r=3)
    d.ellipse(R(x + 9, y + h / 2 - 4, 8, 8), fill=accent if on else (60, 68, 74))
    text(x + 24, y + h / 2, label, font(9, True), TXT, "lm")
    text(x + w - 8, y + h / 2, state, font(8.5, True), accent if on else MUTE, "rm")


def note(x, y, s, f=None, fill=DIM, anchor="la"):
    text(x, y, s, f or font(9.5), fill, anchor)

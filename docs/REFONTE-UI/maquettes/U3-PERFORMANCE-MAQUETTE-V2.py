# U3 PERFORMANCE · maquette v2 (21 décembre 2026, demande du propriétaire de 17 h 53) : organisation repensée selon le
# trajet du son, symétrie gauche/droite, menus de taille unique, noms d'effets sans préfixe, pas de case de valeur sous les
# boutons (vignette volante au clic maintenu). Boutons et barre du haut recopiés de la capture réelle. Usage : python3 perf_u3_v2.py
from PIL import Image, ImageDraw, ImageFont, ImageFilter

SRC = Image.open("src-perf.png").convert("RGB")
W, H = 1440, 900
LEG = 150
BG = (212, 219, 223)
PANEL = (226, 231, 234)
HEAD = (233, 237, 240)
EDGE = (186, 195, 202)
EDGE2 = (246, 248, 249)
INK = (52, 60, 67)
INK2 = (104, 114, 122)
WT, FM, CR, GL, NEW = (92, 226, 203), (242, 160, 94), (176, 149, 255), (150, 160, 168), (226, 176, 40)
FB = "/usr/share/fonts/opentype/inter/Inter-Bold.otf"
FS = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"


def font(px, f=FB):
    return ImageFont.truetype(f, px)


out = Image.new("RGB", (W, H + LEG), BG)
d = ImageDraw.Draw(out, "RGBA")
out.paste(SRC.crop((0, 0, W, 79)), (0, 0))


def tw(s, f, track=0.0):
    return sum(d.textlength(c, font=f) + track for c in s) - track


def tracked(x, y, s, f, fill, track=1.8):
    for ch in s:
        d.text((x, y), ch, font=f, fill=fill)
        x += d.textlength(ch, font=f) + track


def ctext(cx, y, s, f, fill, track=0.0):
    if track:
        tracked(cx - tw(s, f, track) / 2, y, s, f, fill, track)
    else:
        d.text((cx - d.textlength(s, font=f) / 2, y), s, font=f, fill=fill)


def hatch(x, y, w, h):
    tile = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    td = ImageDraw.Draw(tile)
    for k in range(-h, w, 7):
        td.line([(k, h), (k + h, 0)], fill=(255, 255, 255, 38), width=1)
    out.paste(tile, (x, y), tile)


def frame(x, y, w, h, title, accent):
    d.rounded_rectangle([x, y, x + w, y + h], 6, fill=PANEL, outline=EDGE, width=2)
    d.line([(x + 3, y + 3), (x + w - 3, y + 3)], fill=EDGE2, width=1)
    d.rectangle([x + 3, y + 4, x + w - 3, y + 30], fill=HEAD)
    d.line([(x + 10, y + 31), (x + w - 10, y + 31)], fill=EDGE, width=1)
    hatch(x + 4, y + 33, w - 8, h - 37)
    d.line([(x + 2, y + 18), (x + 12, y + 8), (x + 34, y + 8)], fill=(170, 180, 188), width=1)
    d.line([(x + w - 34, y + 8), (x + w - 12, y + 8), (x + w - 2, y + 18)], fill=(170, 180, 188), width=1)
    # titre centré : symétrie de chaque cadre
    f = font(14, FS)
    t = tw(title, f, 1.8)
    cx = x + w / 2
    d.polygon([(cx - t / 2 - 22, y + 11), (cx - t / 2 - 8, y + 11), (cx - t / 2 - 11, y + 23), (cx - t / 2 - 25, y + 23)], fill=accent)
    tracked(cx - t / 2, y + 9, title, f, INK, 1.8)


KNOB = {"wt": (208, 632), "grey": (207, 713), "wtmix": (128, 713), "fm": (1071, 548), "cr": (873, 170), "macro": (82, 833)}
CELL_LABEL_DY = 24


def knob(cx, cy, kind, label, dim=False):
    sx, sy = KNOB[kind]
    r = 19
    k = SRC.crop((sx - r, sy - r - 1, sx + r, sy + r - 1)).convert("RGBA")
    m = Image.new("L", k.size, 0)
    ImageDraw.Draw(m).ellipse([1, 1, 2 * r - 2, 2 * r - 2], fill=255)
    if dim:
        k = Image.blend(k, Image.new("RGBA", k.size, PANEL + (255,)), 0.55)
    out.paste(k, (int(cx - r), int(cy - r)), m)
    ctext(cx, cy + CELL_LABEL_DY, label, font(11), INK2 if dim else INK)


def button(cx, cy, label, top, accent, w=76):
    d.rounded_rectangle([cx - w / 2, cy - 13, cx + w / 2, cy + 13], 4, fill=(245, 247, 248), outline=(196, 204, 210))
    ctext(cx, cy - 8, label, font(11), INK)
    d.line([(cx - w / 2 + 8, cy + 9), (cx + w / 2 - 8, cy + 9)], fill=accent, width=3)
    ctext(cx, cy + CELL_LABEL_DY, top, font(11), INK)


MENU_W, MENU_H = 120, 24


def menu(cx, y, label, accent):
    x = cx - MENU_W / 2
    d.rounded_rectangle([x, y, x + MENU_W, y + MENU_H], 4, fill=(250, 251, 252), outline=(206, 213, 218))
    d.rectangle([x + 5, y + 5, x + 7, y + MENU_H - 5], fill=accent)
    d.text((x + 14, y + 5), label, font=font(11), fill=INK)
    d.text((x + MENU_W - 18, y + 3), "\u2304", font=font(12, FS), fill=INK2)


def badge(x, y, s="NOUVEAU"):
    f = font(9)
    w = d.textlength(s, font=f)
    d.rounded_rectangle([x, y, x + w + 10, y + 14], 7, fill=NEW)
    d.text((x + 5, y + 1), s, font=f, fill=(40, 34, 10))


def bubble(cx, cy, label, value):  # vignette volante au clic maintenu
    f1, f2 = font(10, FS), font(14)
    w = max(d.textlength(label, font=f1), d.textlength(value, font=f2)) + 20
    x0, y1 = cx - w / 2, cy - 26
    y0 = y1 - 40
    sh = Image.new("RGBA", (int(w) + 20, 60), (0, 0, 0, 0))
    ImageDraw.Draw(sh).rounded_rectangle([10, 10, w + 10, 50], 6, fill=(0, 0, 0, 70))
    sh = sh.filter(ImageFilter.GaussianBlur(5))
    out.paste(sh, (int(x0 - 10), int(y0 - 6)), sh)
    d.rounded_rectangle([x0, y0, x0 + w, y1], 6, fill=(36, 43, 49))
    d.polygon([(cx - 6, y1), (cx + 6, y1), (cx, y1 + 7)], fill=(36, 43, 49))
    ctext(cx, y0 + 4, label, f1, (170, 180, 188))
    ctext(cx, y0 + 17, value, f2, (244, 246, 247))


# ------------------------------------------------------------------ géométrie
SW, GAP = 440, 10
XL, XR = 10, W - 10 - SW
XC, CW = XL + SW + GAP, XR - GAP - (XL + SW + GAP)
TOP = 86
ENG_H = 186
CH_Y = TOP + ENG_H + GAP
CH_H = 404
BOT_Y = CH_Y + CH_H + GAP
BOT_H = H - 10 - BOT_Y
COLS = 5


def col_x(x0, w, i, n=COLS):
    return x0 + w / n * (i + 0.5)


def engine(x, title, accent, kind, row1, row2):
    frame(x, TOP, SW, ENG_H, title, accent)
    for i, (lab, k, dim) in enumerate(row1):
        if lab:
            knob(col_x(x, SW, i), TOP + 70, k, lab, dim)
    for i, item in enumerate(row2):
        if item is None:
            continue
        if item[0] == "b":
            button(col_x(x, SW, i), TOP + 140, item[1], item[2], accent)
        else:
            knob(col_x(x, SW, i), TOP + 140, item[1], item[2])


def module(x, y, w, name, typ, accent, kind, labels, new=False, dims=(), held=None):
    cx = x + w / 2
    ctext(cx, y + 4, name, font(10), INK2, 1.4)
    if new:
        badge(cx + tw(name, font(10), 1.4) / 2 + 6, y + 3)
    menu(cx, y + 20, typ, accent)
    for i, lab in enumerate(labels):
        kx = col_x(x, w, i)
        if lab.startswith("b:"):
            top, val = lab[2:].split("=")
            button(kx, y + 78, val, top, accent, w=70)
            continue
        knob(kx, y + 78, kind if i == 0 else "grey", lab, dim=i in dims)
        if held == i:
            bubble(kx, y + 78, lab, held_value)


held_value = ""


def chain_v(x, title, accent, kind, mods):
    frame(x, CH_Y, SW, CH_H, title, accent)
    mh = (CH_H - 34) / 3
    for i, m in enumerate(mods):
        my = CH_Y + 36 + i * mh
        if i:
            d.line([(x + 14, my - 2), (x + SW - 14, my - 2)], fill=(200, 208, 214), width=1)
        module(x, my + 4, SW, *m[:2], accent, kind, *m[2:])


# ------------------------------------------------------------------ haut gauche / haut droit : les deux moteurs (miroir)
engine(XL, "WAVETABLE", WT, "wt",
       [("X", "wt", False), ("Y", "wt", False), ("WT Z", "grey", False), ("LEVEL", "wt", False), ("WT CHAR", "grey", False)],
       [("k", "grey", "COARSE"), ("k", "grey", "FINE"), None, ("b", "OFF", "SYNC"), ("b", "PH QUANT", "CHAR MODE")])
engine(XR, "FM", FM, "fm",
       [("FM VOLUME", "fm", False), ("FM INDEX", "fm", False), ("FM FDBK", "grey", False), ("FM CHAR", "grey", False), None and None or ("", "grey", False)],
       [None, None, None, ("b", "CONTINUOUS", "FB RESET"), ("b", "FM", "MOD TYPE")])

# ------------------------------------------------------------------ chaînes WT et FM (même ordre, mêmes places)
held_value = "0.85"
chain_v(XL, "WAVETABLE // CHAIN", WT, "wtmix", [
    ("FILTER", "Formant", ["CUTOFF", "RES", "VOWEL", "SHIFT", "FLT MIX"], False, (0,), 1),
    ("DESTRUCT 1", "Fold", ["DST MIX", "DST GAIN", "DRIVE", "FOLD", "SYM"]),
    ("DESTRUCT 2", "Spectral", ["DST MIX", "DST GAIN", "BLUR", "SHIFT", "b:FREEZE=OFF"], True),
])
chain_v(XR, "FM // CHAIN", FM, "fm", [
    ("FILTER", "Multi", ["CUTOFF", "RES", "DRIVE", "b:MODE=LP12", "FLT MIX"]),
    ("DESTRUCT 1", "Glitch", ["DST MIX", "DST GAIN", "RATE", "DEPTH", "JITTER"]),
    ("DESTRUCT 2", "Fold", ["DST MIX", "DST GAIN", "DRIVE", "FOLD", "SYM"], True),
])

# ------------------------------------------------------------------ centre : SYMBIOTIC CORE (sans cadre) puis MIX
cx = XC + CW / 2
ctext(cx, TOP + 4, "SYMBIOTIC CORE", font(12, FS), INK2, 1.8)
MS = 372
mx, my = int(cx - MS / 2), TOP + 22
proto = Image.open("/home/claude/shots/4-both.png").convert("RGB").resize((440, 440), Image.LANCZOS).crop((34, 34, 34 + MS, 34 + MS))
px = proto.load()
layer = Image.new("RGBA", proto.size)
lp = layer.load()
for yy in range(MS):
    for xx in range(MS):
        r, g, b = px[xx, yy]
        m = max(r, g, b)
        a = min(1.0, m / 255.0 * 2.2)
        if a < 0.02:
            lp[xx, yy] = (0, 0, 0, 0)
            continue
        s = 255.0 / max(1, m)
        lp[xx, yy] = tuple(int(min(255, max(0, (v * s - 128) * 1.25 + 128) * 0.86)) for v in (r, g, b)) + (int(255 * a),)
fade = Image.new("L", proto.size, 0)
ImageDraw.Draw(fade).ellipse([10, 10, MS - 10, MS - 10], fill=255)
fade = fade.filter(ImageFilter.GaussianBlur(18))
layer.putalpha(Image.composite(layer.getchannel("A"), Image.new("L", proto.size, 0), fade))
out.paste(layer, (mx, my), layer)
for xx in range(mx, mx + MS, 12):   # repère de maquette (invisible dans le plugin)
    d.line([(xx, my), (xx + 5, my)], fill=NEW)
    d.line([(xx, my + MS), (xx + 5, my + MS)], fill=NEW)
for yy in range(my, my + MS, 12):
    d.line([(mx, yy), (mx, yy + 5)], fill=NEW)
    d.line([(mx + MS, yy), (mx + MS, yy + 5)], fill=NEW)
ky = my + MS + 30
knob(cx - 150, ky, "cr", "WT > FM")
knob(cx, ky, "cr", "CROSS LVL")
knob(cx + 150, ky, "cr", "FM > WT")

MIX_Y = CH_Y + CH_H - 118
frame(XC, MIX_Y, CW, 118, "MIX", CR)
knob(cx - 150, MIX_Y + 66, "cr", "BALANCE")
button(cx, MIX_Y + 66, "MIX", "MODE", CR, w=70)
knob(cx + 150, MIX_Y + 66, "grey", "AMOUNT")

# ------------------------------------------------------------------ bas : MACROS | GLOBAL // CHAIN | OUTPUT (miroir)
SIDE_B = 220
frame(XL, BOT_Y, SIDE_B, BOT_H, "MACROS", GL)
for i in range(4):
    knob(col_x(XL, SIDE_B, i % 2, 2), BOT_Y + 74 + (i // 2) * 74, "macro", "Macro %d" % (i + 1))
GX, GW = XL + SIDE_B + GAP, W - 2 * (XL + SIDE_B + GAP)
frame(GX, BOT_Y, GW, BOT_H, "GLOBAL // CHAIN", GL)
mw = GW / 3
for i, m in enumerate([
    ("FILTER", "Modal", ["CUTOFF", "RES", "DECAY", "BRIGHT", "FLT MIX"]),
    ("DESTRUCT 1", "Spectral", ["DST MIX", "DST GAIN", "BLUR", "SHIFT", "b:FREEZE=OFF"]),
    ("DESTRUCT 2", "Off", ["DST MIX", "DST GAIN", "\u2014", "\u2014", "\u2014"], True, (0, 1, 2, 3, 4)),
]):
    x0 = GX + i * mw
    if i:
        d.line([(x0, BOT_Y + 44), (x0, BOT_Y + BOT_H - 14)], fill=(200, 208, 214), width=1)
    module(x0, BOT_Y + 44, mw, m[0], m[1], GL, "grey", *m[2:])
OX = W - 10 - SIDE_B
frame(OX, BOT_Y, SIDE_B, BOT_H, "OUTPUT", GL)
scr = SRC.crop((508, 456, 932, 556)).resize((SIDE_B - 28, 62), Image.LANCZOS)
out.paste(scr, (OX + 14, BOT_Y + 42))
button(col_x(OX, SIDE_B, 0, 2), BOT_Y + 144, "OFF", "LIMITER", GL, w=70)
knob(col_x(OX, SIDE_B, 1, 2), BOT_Y + 144, "grey", "OUT GAIN")

# ------------------------------------------------------------------ légende (hors produit)
d.rectangle([0, H, W, H + LEG], fill=(28, 33, 38))
d.text((20, H + 14), "U3 PERFORMANCE · maquette v2 · 1440 × 900 · organisée selon le trajet du son", font=font(15), fill=(240, 243, 245))
lines = [
    "Haut : les deux moteurs en miroir (WT à gauche, FM à droite) et, entre eux, SYMBIOTIC CORE qui montre leur relation (sans cadre, fond du plugin).",
    "Milieu : la chaîne de chaque moteur sous lui (FILTER, DESTRUCT 1, DESTRUCT 2), puis MIX au centre, là où WT et FM se rejoignent.",
    "Bas : la chaîne GLOBAL, après le mélange, entre MACROS et OUTPUT. Menus tous de la même taille, noms sans préfixe, titres centrés, colonnes alignées.",
    "Pas de case de valeur : la valeur apparaît dans une vignette volante tant qu'on tient le bouton (exemple sur RES). Pointillés jaunes = repère de maquette.",
]
for i, s in enumerate(lines):
    d.text((20, H + 42 + i * 24), s, font=font(14, FS), fill=(200, 208, 214))

out.save("/mnt/user-data/outputs/U3-PERFORMANCE-MAQUETTE-V2.png")
print("ok", XC, CW, CH_Y, BOT_Y, BOT_H)

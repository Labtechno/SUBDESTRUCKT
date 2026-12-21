# U3 PERFORMANCE · maquette v1 (21 décembre 2026) : retouches 1 à 3 du propriétaire et place du motif SYMBIOTIC CORE.
# Composée à partir de la capture réelle ui_ui04_performance.png (passage 59f7a9c7-1) : barre du haut et boutons recopiés,
# cadres redessinés dans le même style. Usage : python3 perf_u3.py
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
INK2 = (96, 106, 114)
WT, FM, CR, NEW = (92, 226, 203), (242, 160, 94), (176, 149, 255), (226, 176, 40)
FB = "/usr/share/fonts/opentype/inter/Inter-Bold.otf"
FS = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
FR = "/usr/share/fonts/opentype/inter/Inter-Regular.otf"


def font(px, f=FB):
    return ImageFont.truetype(f, px)


out = Image.new("RGB", (W, H + LEG), BG)
d = ImageDraw.Draw(out, "RGBA")
out.paste(SRC.crop((0, 0, W, 79)), (0, 0))


def tracked(x, y, s, f, fill, track=1.6):
    for ch in s:
        d.text((x, y), ch, font=f, fill=fill)
        x += d.textlength(ch, font=f) + track
    return x


def ctext(cx, y, s, f, fill):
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
    # encoches du style (coins)
    d.line([(x + 2, y + 18), (x + 12, y + 8), (x + 34, y + 8)], fill=(170, 180, 188), width=1)
    d.line([(x + w - 40, y + h - 3), (x + w - 10, y + h - 3), (x + w - 3, y + h - 10)], fill=(170, 180, 188), width=2)
    d.polygon([(x + 14, y + 11), (x + 30, y + 11), (x + 27, y + 23), (x + 11, y + 23)], fill=accent)
    tracked(x + 40, y + 9, title, font(14, FS), INK, 1.8)


KNOB = {  # boutons recopiés de la capture (centre, rayon)
    "wt": (208, 632), "grey": (207, 713), "wtmix": (128, 713), "fm": (1071, 548), "cr": (873, 170), "macro": (82, 833)}


def knob(cx, cy, kind, label, value, dim=False):
    sx, sy = KNOB[kind]
    r = 19
    k = SRC.crop((sx - r, sy - r - 1, sx + r, sy + r - 1)).convert("RGBA")
    m = Image.new("L", k.size, 0)
    ImageDraw.Draw(m).ellipse([1, 1, 2 * r - 2, 2 * r - 2], fill=255)
    if dim:
        k = Image.blend(k, Image.new("RGBA", k.size, PANEL + (255,)), 0.55)
    out.paste(k, (int(cx - r), int(cy - r)), m)
    ctext(cx, cy + 23, label, font(11), INK2 if dim else INK)
    bw = 58
    d.rounded_rectangle([cx - bw / 2, cy + 38, cx + bw / 2, cy + 56], 3, fill=(250, 251, 252), outline=(214, 220, 224))
    ctext(cx, cy + 40, value, font(11), INK2 if dim else INK)


def button(cx, cy, label, top, accent, w=66):
    ctext(cx, cy - 26, top, font(10), INK2)
    d.rounded_rectangle([cx - w / 2, cy - 12, cx + w / 2, cy + 14], 4, fill=(245, 247, 248), outline=(196, 204, 210))
    ctext(cx, cy - 7, label, font(11), INK)
    d.line([(cx - w / 2 + 6, cy + 10), (cx + w / 2 - 6, cy + 10)], fill=accent, width=3)


def menu(x, y, w, label, count, accent):
    d.rounded_rectangle([x, y, x + w, y + 28], 4, fill=(250, 251, 252), outline=(214, 220, 224))
    d.rectangle([x + 5, y + 5, x + 7, y + 23], fill=accent)
    d.text((x + 14, y + 7), label, font=font(11), fill=INK)
    t = count + " \u2304"
    d.text((x + w - 10 - d.textlength(t, font=font(11, FS)), y + 6), t, font=font(11, FS), fill=INK2)


def badge(x, y, s="NOUVEAU"):
    f = font(10)
    tw = d.textlength(s, font=f)
    d.rounded_rectangle([x, y, x + tw + 12, y + 16], 8, fill=NEW)
    d.text((x + 6, y + 2), s, font=f, fill=(40, 34, 10))


def module(x, y, w, h, name, typ, count, accent, kinds, labels, values, new=False, dims=()):
    d.text((x + 12, y + 8), name, font=font(11), fill=INK2)
    if new:
        badge(x + 14 + d.textlength(name, font=font(11)), y + 7)
    menu(x + 10, y + 28, 136, typ, count, accent)
    n = len(labels)
    cw = (w - 156) / n
    for i in range(n):
        cx = x + 152 + cw * (i + 0.5)
        knob(cx, y + 50, kinds[i], labels[i], values[i], dim=i in dims)


def chain(x, y, w, h, title, accent, kind, mods):
    frame(x, y, w, h, title, accent)
    mh = (h - 36) / 3
    for i, m in enumerate(mods):
        my = y + 34 + i * mh
        if i:
            d.line([(x + 12, my), (x + w - 12, my)], fill=(200, 208, 214), width=1)
        name, typ, cnt, labels, values, new, dims = m
        kinds = [kind if j == 0 else "grey" for j in range(len(labels))]
        module(x, my + 4, w, mh, name, typ, cnt, accent, kinds, labels, values, new, dims)


# ---------------------------------------------------------------- colonne gauche : WT
frame(10, 86, 476, 200, "WAVETABLE // POSITION \u00b7 TONE", WT)
for i, (lab, val, kd) in enumerate([("X", "OFF", "wt"), ("Y", "OFF", "wt"), ("WT Z", "0.00", "grey"), ("LEVEL", "0.50", "wt"), ("COARSE", "0 st", "grey")]):
    knob(10 + 476 / 5 * (i + 0.5), 148, kd, lab, val)
for i, (lab, val, kd) in enumerate([("FINE", "0 ct", "grey"), ("WT CHAR", "0.00", "grey")]):
    knob(10 + 476 / 5 * (i + 0.5), 236, kd, lab, val)
button(10 + 476 / 5 * 2.5, 236, "OFF", "SYNC", WT)
button(10 + 476 / 5 * 3.5, 236, "PH QUANT", "CHAR MODE", WT, w=76)

chain(10, 294, 476, 420, "WAVETABLE // CHAIN", WT, "wtmix", [
    ("FILTER", "F5 FORMANT", "6/6", ["CUTOFF", "RES", "VOWEL", "SHIFT", "FLT MIX"], ["OFF", "0.85", "0.0 %", "0 st", "1.00"], False, (0,)),
    ("DESTRUCT 1", "N1 FOLD", "1/9", ["DST MIX", "DST GAIN", "DRIVE", "FOLD", "SYM"], ["1.00", "0.0 dB", "0.0 dB", "0.50", "0.00"], False, ()),
    ("DESTRUCT 2", "S2 SPECTRAL", "8/9", ["DST MIX", "DST GAIN", "BLUR", "SHIFT", "FREEZE"], ["1.00", "0.0 dB", "0.00", "0 st", "OFF"], True, ()),
])

frame(10, 722, 290, 168, "MACROS", (120, 130, 138))
for i in range(4):
    knob(10 + 290 / 4 * (i + 0.5), 790, "macro", "Macro %d" % (i + 1), "0.00")
frame(308, 722, 178, 168, "MIX", CR)
knob(308 + 178 / 3 * 0.5, 790, "cr", "BALANCE", "0.00")
button(308 + 178 / 3 * 1.5, 784, "MIX", "MODE", CR, w=50)
knob(308 + 178 / 3 * 2.5, 790, "grey", "AMOUNT", "OFF")

# ---------------------------------------------------------------- colonne centrale : SYMBIOTIC CORE et GLOBAL
# zone du motif : aucun cadre, fond du plugin
tracked(510, 92, "SYMBIOTIC CORE", font(12, FS), INK2, 1.8)
proto = Image.open("/home/claude/shots/4-both.png").convert("RGB").resize((420, 420), Image.LANCZOS).crop((34, 34, 386, 386))
px = proto.load()
layer = Image.new("RGBA", proto.size)
lp = layer.load()
for yy in range(proto.size[1]):
    for xx in range(proto.size[0]):
        r, g, b = px[xx, yy]
        a = max(r, g, b) / 255.0
        a = min(1.0, a * 2.2)
        if a < 0.02:
            lp[xx, yy] = (0, 0, 0, 0)
            continue
        s = 1.0 / max(1e-3, max(r, g, b) / 255.0)
        c = tuple(int(min(255, max(0, (v * s - 128) * 1.25 + 128) * 0.86)) for v in (r, g, b))
        lp[xx, yy] = c + (int(255 * a),)
# bord fondu : la matière se perd dans le fond, sans bord visible
fade = Image.new("L", proto.size, 0)
ImageDraw.Draw(fade).ellipse([10, 10, 342, 342], fill=255)
fade = fade.filter(ImageFilter.GaussianBlur(18))
alpha = Image.composite(layer.getchannel("A"), Image.new("L", proto.size, 0), fade)
layer.putalpha(alpha)
out.paste(layer, (506, 106), layer)
# repère d'annotation (hors produit)
d.rectangle([506, 106, 858, 458], outline=NEW + (200,), width=1)
for xx in range(506, 858, 12):
    d.line([(xx, 106), (xx + 5, 106)], fill=BG)
    d.line([(xx, 458), (xx + 5, 458)], fill=BG)
for yy in range(106, 458, 12):
    d.line([(506, yy), (506, yy + 5)], fill=BG)
    d.line([(858, yy), (858, yy + 5)], fill=BG)
for i, (lab, val) in enumerate([("WT>FM", "0.85"), ("FM>WT", "0.85"), ("CROSS LVL", "1.00")]):
    knob(900, 150 + i * 104, "cr", lab, val)

chain(496, 470, 448, 420, "GLOBAL // CHAIN", (150, 160, 168), "grey", [
    ("FILTER", "F4 MODAL", "5/6", ["CUTOFF", "RES", "DECAY", "BRIGHT", "FLT MIX"], ["1.00 kHz", "OFF", "1.00 s", "0.50", "1.00"], False, ()),
    ("DESTRUCT 1", "S2 SPECTRAL", "8/9", ["DST MIX", "DST GAIN", "BLUR", "SHIFT", "FREEZE"], ["1.00", "0.0 dB", "0.00", "0 st", "OFF"], False, ()),
    ("DESTRUCT 2", "OFF", "0/9", ["DST MIX", "DST GAIN", "—", "—", "—"], ["OFF", "OFF", "", "", ""], True, (0, 1, 2, 3, 4)),
])

# ---------------------------------------------------------------- colonne droite : FM
frame(954, 86, 476, 200, "FM // TONE", FM)
for i, (lab, val, kd) in enumerate([("FM VOLUME", "0.0 dB", "fm"), ("FM INDEX", "1.00 rad", "fm"), ("FM FDBK", "OFF", "grey"), ("FM CHAR", "1.00", "grey")]):
    knob(954 + 476 / 4 * (i + 0.5), 148, kd, lab, val)
button(954 + 476 / 4 * 1.0, 240, "CONTINUOUS", "FB RESET", FM, w=96)
button(954 + 476 / 4 * 3.0, 240, "FM", "MOD TYPE", FM, w=60)

chain(954, 294, 476, 420, "FM // CHAIN", FM, "fm", [
    ("FILTER", "OFF", "1/6", ["CUTOFF", "RES", "DRIVE", "FOLD", "FLT MIX"], ["OFF", "OFF", "OFF", "OFF", "OFF"], False, (0, 1, 2, 3, 4)),
    ("DESTRUCT 1", "D2 GLITCH", "6/9", ["DST MIX", "DST GAIN", "RATE", "DEPTH", "JITTER"], ["1.00", "0.0 dB", "4.0 Hz", "0.50", "0.00"], False, ()),
    ("DESTRUCT 2", "N1 FOLD", "1/9", ["DST MIX", "DST GAIN", "DRIVE", "FOLD", "SYM"], ["1.00", "0.0 dB", "0.0 dB", "0.50", "0.00"], True, ()),
])

frame(954, 722, 290, 168, "MONITOR", (120, 130, 138))
scr = SRC.crop((508, 456, 932, 556)).resize((262, 96), Image.LANCZOS)
out.paste(scr, (968, 768))
frame(1252, 722, 178, 168, "OUTPUT", (120, 130, 138))
button(1252 + 178 / 4, 790, "OFF", "LIMITER", (150, 160, 168), w=56)
knob(1252 + 178 * 0.7, 790, "grey", "OUT GAIN", "-6.0 dB")

# ---------------------------------------------------------------- légende (hors produit)
d.rectangle([0, H, W, H + LEG], fill=(28, 33, 38))
L = font(14, FS)
Lb = font(15)
d.text((20, H + 14), "U3 PERFORMANCE · maquette v1 · 1440 × 900 (taille par défaut)", font=Lb, fill=(240, 243, 245))
lines = [
    "1  Retirés : WAVE › HARMONICS, CARRIER › FM, pavé XY (boutons X et Y gardés).        3  Retiré : FM // OPERATORS 1 – 4 (restent dans SOUND DESIGN).",
    "2  Les 9 effets en live : FILTER, DESTRUCT 1 et DESTRUCT 2 (NOUVEAU) pour WT, GLOBAL et FM ; type + MIX, GAIN et 3 réglages du type.",
    "SYMBIOTIC CORE : zone du motif vivant (pointillés jaunes = repère de la maquette, invisibles dans le plugin), sans cadre, sur le fond du plugin ; 3 boutons à droite.",
    "Image du motif : prototype vivant posé sur le fond clair. Les types d'effet affichés sont des exemples ; l'habillage définitif viendra à l'étape suivante.",
]
for i, s in enumerate(lines):
    d.text((20, H + 42 + i * 24), s, font=L, fill=(200, 208, 214))

out.save("/mnt/user-data/outputs/U3-PERFORMANCE-MAQUETTE-V1.png")
print("ok")

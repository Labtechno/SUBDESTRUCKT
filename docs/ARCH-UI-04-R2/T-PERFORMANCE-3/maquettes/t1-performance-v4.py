# R2-T : maquette n° 1, version 4 (réponse du propriétaire du 2026-12-05, lue vers 22 h 07 : « oui [aux réglages du type],
# mais agrandis le cadre XY dans WAVETABLE, je veux que ce soit un carré ; le fait d'agrandir ce cadre permettra de
# réorganiser les potards de ce cadre pour qu'il n'y ait plus d'espace libre »). Même méthode que les versions 1 à 3.
# À 1440 x 900 (taille minimale), un pavé XY carré de 238 px et tous les réglages demandent une cinquième rangée dans
# WAVETABLE : PRISM grandit de 20 % au lieu d'un tiers (CARRIER pareil, par symétrie) ; la rangée gagnée à droite reçoit
# la forme d'onde de chaque opérateur. Usage : python3 t1-performance-v4.py  (écrit t1-performance-v4-1440x900.png)
from PIL import Image, ImageDraw, ImageFont

SRC = Image.open("perf-avant-1440x900.png").convert("RGB")
W, H = SRC.size
BG = (22, 26, 29)
EDGE = (46, 53, 59)
TXT = (220, 228, 233)
VAL = (205, 213, 219)
WT, FM, CROSS, MOD, NEW = (92, 226, 203), (242, 160, 94), (176, 149, 255), (127, 169, 232), (230, 195, 90)
F = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
FR = "/usr/share/fonts/opentype/inter/Inter-Regular.otf"
FMONO = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"


def font(px, bold=True):
    return ImageFont.truetype(F if bold else FR, px)


out = Image.new("RGB", (W, H), BG)
d = ImageDraw.Draw(out, "RGBA")
out.paste(SRC.crop((0, 0, W, 86)), (0, 0))  # barre du haut inchangée


def put(box, at):  # recopie telle quelle (cadres entiers)
    out.paste(SRC.crop(box), at)


def putc(box, at, tol=5):
    """recopie une cellule dans un cadre dessiné ici : le fond de la capture est remplacé, rangée par rangée, par le fond
    du cadre d'arrivée (dégradé vertical), pour que la cellule ne laisse pas de rectangle visible"""
    c = SRC.crop(box)
    w, h = c.size
    px = c.load()
    for y in range(h):
        edge = [px[x, y] for x in (0, 1, w - 2, w - 1)]
        sbg = max(set(edge), key=edge.count)  # fond relevé aux bords de la rangée
        if not (18 <= sbg[0] <= 46 and 22 <= sbg[1] <= 52 and 24 <= sbg[2] <= 56):
            continue  # bord qui n'est pas un fond de cadre : rangée laissée telle quelle
        dbg = out.getpixel((at[0] + 1, min(H - 1, at[1] + y)))
        for x in range(w):
            p = px[x, y]
            if max(abs(p[i] - sbg[i]) for i in range(3)) <= tol:
                px[x, y] = tuple(max(0, min(255, p[i] + dbg[i] - sbg[i])) for i in range(3))
    out.paste(c, at)


def stretch3(box, at, new_h, top, bottom):
    """recopie un cadre en gardant intactes ses `top` premières et `bottom` dernières lignes ; le milieu est étiré"""
    x0, y0, x1, y1 = box
    w = x1 - x0
    out.paste(SRC.crop((x0, y0, x1, y0 + top)), (at[0], at[1]))
    mid = SRC.crop((x0, y0 + top, x1, y1 - bottom)).resize((w, new_h - top - bottom), Image.LANCZOS)
    out.paste(mid, (at[0], at[1] + top))
    out.paste(SRC.crop((x0, y1 - bottom, x1, y1)), (at[0], at[1] + new_h - bottom))


def plate(x, y, w, h, title, accent):
    d.rounded_rectangle([x, y, x + w, y + h], radius=6, fill=(34, 39, 43), outline=EDGE)
    for k in range(2, h - 1):  # dégradé vertical des cadres du plugin (relevé : 34,39,43 en haut, 27,32,36 plus bas)
        t = min(1.0, k / 230.0)
        c = tuple(int(round(a0 + (a1 - a0) * t)) for a0, a1 in zip((34, 39, 43), (27, 32, 36)))
        d.line([x + 2, y + k, x + w - 2, y + k], fill=c)
    d.rectangle([x + 10, y + 7, x + 12, y + 19], fill=accent)
    d.text((x + 19, y + 13), title, font=font(12), fill=TXT, anchor="lm")


LATER = []  # repères dessinés à la fin, par-dessus les cellules recopiées (le fond d'arrivée est relevé avant eux)


def note(x, y, s, col=NEW):  # repère de la maquette (n'existe pas dans le plugin)
    LATER.append(lambda: _note(x, y, s, col))


def _note(x, y, s, col):
    f = font(10)
    tw = d.textlength(s, font=f)
    d.rounded_rectangle([x, y, x + tw + 12, y + 18], radius=9, fill=(col[0], col[1], col[2], 235))
    d.text((x + 6, y + 9), s, font=f, fill=(18, 20, 22), anchor="lm")


def mark(x, y):  # « + » jaune : commande ajoutée
    LATER.append(lambda: _mark(x, y))


def _mark(x, y, s="+"):
    d.ellipse([x - 7, y - 7, x + 7, y + 7], fill=NEW + (255,))
    d.text((x, y + (0 if s == "+" else 0.5)), s, font=font(12 if s == "+" else 9), fill=(18, 20, 22), anchor="mm")


def ctx(x, y):  # « ◆ » : réglage qui suit le TYPE choisi
    LATER.append(lambda: _mark(x, y, "◆"))


def bg_at(x, y):
    return out.getpixel((int(x), int(y)))


def recaption(x, y, w, cy, s):  # renomme le libellé d'une cellule recopiée (x, y : coin de la cellule ; cy : hauteur relative)
    c = bg_at(x + 1, y + cy)
    d.rectangle([x + 1, y + cy - 7, x + w - 1, y + cy + 7], fill=c)
    d.text((x + w / 2, y + cy), s, font=font(10, False), fill=TXT, anchor="mm")


def revalue(x, y, w, cy, s):  # remplace la valeur affichée dans la case sombre d'une cellule recopiée
    c = bg_at(x + 12, y + cy)
    d.rectangle([x + 12, y + cy - 5, x + w - 12, y + cy + 5], fill=c)
    d.text((x + w / 2, y + cy), s, font=ImageFont.truetype(FMONO, 10), fill=VAL, anchor="mm")


def rebox(x, y, w, cy, s):  # remplace le texte d'un menu court (case DST TYPE)
    c = bg_at(x + 10, y + cy)
    d.rectangle([x + 9, y + cy - 7, x + w - 9, y + cy + 7], fill=c)
    d.text((x + w / 2, y + cy), s, font=font(10), fill=(235, 240, 243), anchor="mm")


# cellules réelles servant de modèles (capture d'avant)
KNOB_WT_RED = (340, 410, 412, 482)    # CUTOFF du filtre WT (filtre OFF : capuchon rouge, valeur OFF) ; libellé +41, valeur +61
CHOICE_WT = (268, 490, 340, 562)      # DST TYPE de la WT (menu court, bord turquoise) ; libellé +6, texte +34
KNOB_GL_RED = (614, 818, 684, 886)    # CUTOFF du filtre global (capuchon rouge) ; libellé +37, valeur +57
CHOICE_GL = (732, 690, 804, 762)      # DST TYPE global (menu court, bord clair) ; libellé +8, texte +37, flèche +59
KNOB_FM_RED = (1212, 410, 1283, 481)  # CUTOFF du filtre FM (capuchon rouge) ; libellé +41, valeur +61
KNOB_FM_CHAR = (1357, 330, 1429, 399)  # FM CHAR (arc orange) ; libellé +40, valeur +59
CHOICE_FM = (1209, 486, 1287, 562)    # DST TYPE du FM (menu court, bord orange) ; libellé +10, texte +38



def nine(box, at, nw, nh, l, r, t, b):
    """recopie un cadre en le redimensionnant par neuf morceaux : coins intacts, bords et centre étirés"""
    x0, y0, x1, y1 = box
    src = SRC.crop(box)
    w, h = src.size
    xs, ys = [0, l, w - r, w], [0, t, h - b, h]
    nxs, nys = [0, l, nw - r, nw], [0, t, nh - b, nh]
    for i in range(3):
        for j in range(3):
            piece = src.crop((xs[i], ys[j], xs[i + 1], ys[j + 1]))
            size = (nxs[i + 1] - nxs[i], nys[j + 1] - nys[j])
            if size[0] > 0 and size[1] > 0:
                out.paste(piece.resize(size, Image.LANCZOS), (at[0] + nxs[i], at[1] + nys[j]))


def hstretch(box, at, nw, side):  # recopie une cellule en l'élargissant (bords gauche et droit intacts)
    src = SRC.crop(box)
    w, h = src.size
    c = Image.new("RGB", (nw, h))
    c.paste(src.crop((0, 0, side, h)), (0, 0))
    c.paste(src.crop((side, 0, w - side, h)).resize((nw - 2 * side, h), Image.LANCZOS), (side, 0))
    c.paste(src.crop((w - side, 0, w, h)), (nw - side, 0))
    out.paste(c, at)


# ---------------------------------------------------------------- colonne WAVETABLE (gauche)
stretch3((10, 92, 488, 286), (10, 92), 232, 48, 30)  # PRISM : 20 % plus haut à cette taille, 3D (maquette n° 2)
note(262, 280, "+20 % ici (un tiers demandé) · 3D (maquette n° 2)")
plate(10, 332, 477, 440, "WAVETABLE  //  POSITION · TONE", WT)
# pavé XY : cadre carré de 238 px (trois rangées), pavé carré à l'intérieur
nine((18, 325, 188, 560), (18, 365), 238, 238, 60, 60, 48, 40)
# intérieur repeint : pavé carré, ligne et texte du pied redessinés (le neuf-morceaux étire le pied)
inner = bg_at(18 + 120, 365 + 120)
d.rectangle([18 + 9, 365 + 36, 18 + 238 - 10, 365 + 238 - 9], fill=inner)
LINE = (96, 110, 116)
d.line([18 + 12, 365 + 238 - 30, 18 + 238 - 13, 365 + 238 - 30], fill=(52, 64, 68), width=1)
d.text((18 + 16, 365 + 238 - 18), "SRC", font=ImageFont.truetype(FMONO, 8), fill=(120, 136, 142), anchor="lm")
d.text((18 + 52, 365 + 238 - 18), "bank 1x1  \u25cb set \u00b7 OFF", font=font(9, False), fill=(120, 136, 142), anchor="lm")
P = 152  # côté du pavé carré
px0, py0 = 18 + (238 - P) // 2, 365 + 36 + (238 - 36 - 30 - P) // 2
d.rectangle([px0, py0, px0 + P, py0 + P], outline=LINE, width=1)
d.line([px0 + P // 2, py0, px0 + P // 2, py0 + P], fill=LINE, width=1)
d.line([px0, py0 + P // 2, px0 + P, py0 + P // 2], fill=LINE, width=1)
d.ellipse([px0 - 9, py0 + P - 9, px0 + 9, py0 + P + 9], outline=WT + (255,), width=2)
d.line([px0 - 14, py0 + P, px0 + 14, py0 + P], fill=WT + (255,), width=2)
d.line([px0, py0 + P - 14, px0, py0 + P + 14], fill=WT + (255,), width=2)
gx3 = [268, 340, 412]  # trois colonnes à droite du pavé
cells = {"X": (195, 325, 268, 401), "Y": (268, 325, 340, 401), "WT Z": (340, 325, 412, 401), "LEVEL": (412, 325, 484, 401),
         "COARSE": (195, 405, 268, 483), "FINE": (268, 405, 340, 483)}
for k, name in enumerate(["X", "Y", "WT Z"]):  # rangée 1
    putc(cells[name], (gx3[k], 360))
for k, name in enumerate(["LEVEL", "COARSE", "FINE"]):  # rangée 2
    putc(cells[name], (gx3[k], 442))
putc(CHOICE_WT, (gx3[0], 529))  # rangée 3 : SYNC, WT CHAR, + CHAR MODE
recaption(gx3[0], 529, 72, 6, "SYNC")
putc((196, 490, 268, 562), (gx3[1], 529))
putc(CHOICE_WT, (gx3[2], 529))
recaption(gx3[2], 529, 72, 6, "CHAR MODE")
rebox(gx3[2], 529, 72, 34, "QUANTIZE")
mark(gx3[2] + 66, 551)
wx = [37, 109, 181, 253, 325, 397]  # rangées 4 et 5 : six colonnes sous le pavé
putc((503, 596, 646, 643), (wx[0] + 2, 619))  # WT FILTER TYPE (deux colonnes)
putc((340, 410, 412, 482), (wx[2], 611))  # CUTOFF
putc((412, 410, 484, 482), (wx[3], 611))  # RES
putc(CHOICE_WT, (wx[4], 611))  # ◆ MODE
recaption(wx[4], 611, 72, 6, "MODE")
rebox(wx[4], 611, 72, 34, "LP12")
ctx(wx[4] + 68, 633)
putc(KNOB_WT_RED, (wx[5], 611))  # ◆ FLT MIX
recaption(wx[5], 611, 72, 41, "FLT MIX")
ctx(wx[5] + 62, 614)
putc(CHOICE_WT, (wx[0], 693))  # DST TYPE
putc((340, 490, 412, 562), (wx[1], 693))  # DST MIX
putc((412, 490, 484, 562), (wx[2], 693))  # DST GAIN
for k, lab in enumerate(["DRIVE", "FOLD", "SYM"]):  # ◆ réglages du type de distorsion (N1)
    putc(KNOB_WT_RED, (wx[3 + k], 696))
    recaption(wx[3 + k], 696, 72, 41, lab)
    ctx(wx[3 + k] + 62, 699)
note(300, 338, "XY carré · + CHAR MODE")
plate(10, 782, 477, 113, "MACROS", MOD)
src_m = SRC.copy()
dm = ImageDraw.Draw(src_m)
for c0 in (888, 960, 1032, 1104):  # poignées « + » retirées (remontée n° 10)
    dm.rectangle([c0 - 10, 807, c0 + 10, 828], fill=(34, 38, 42))
for i, (a, b) in enumerate([(822, 897), (894, 969), (966, 1041), (1038, 1113)]):
    out.paste(src_m.crop((a, 812, b, 887)), (40 + i * 110, 812))

# ---------------------------------------------------------------- colonne du centre (comme la version 3)
put((498, 92, 943, 433), (498, 92))  # SYMBIOTIC CORE inchangé
put((498, 442, 943, 581), (498, 442))  # MONITOR
note(660, 556, "double-clic : agrandi par-dessus SYMBIOTIC CORE")
plate(498, 590, 444, 182, "GLOBAL  //  FILTER · DISTORTION 1", CROSS)
gx = [506, 578, 650, 722, 794, 866]
putc((795, 596, 938, 643), (gx[0] + 2, 622))
putc((614, 818, 684, 886), (gx[2], 618))
putc((686, 818, 756, 886), (gx[3], 618))
putc(CHOICE_GL, (gx[4], 610))
recaption(gx[4], 610, 72, 8, "MODE")
rebox(gx[4], 610, 72, 37, "LP12")
ctx(gx[4] + 68, 634)
putc(KNOB_GL_RED, (gx[5], 618))
recaption(gx[5], 618, 70, 37, "FLT MIX")
ctx(gx[5] + 62, 621)
putc((732, 688, 804, 766), (gx[0], 692))
putc((805, 692, 875, 766), (gx[1], 692))
putc((876, 692, 939, 766), (gx[2], 692))
for k, lab in enumerate(["DRIVE", "FOLD", "SYM"]):
    putc(KNOB_GL_RED, (gx[3 + k], 702))
    recaption(gx[3 + k], 702, 70, 37, lab)
    ctx(gx[3 + k] + 62, 705)
plate(498, 782, 250, 113, "MIX", CROSS)
putc((1185, 810, 1257, 888), (508, 810))
putc(CHOICE_GL, (590, 806))
recaption(590, 806, 72, 8, "MODE")
rebox(590, 806, 72, 37, "MIX")
putc(KNOB_GL_RED, (670, 812))
recaption(670, 812, 70, 37, "AMOUNT")
revalue(670, 812, 70, 57, "0.50")
plate(758, 782, 184, 113, "OUTPUT", TXT)
putc(CHOICE_GL, (776, 806))
recaption(776, 806, 72, 8, "LIMITER")
rebox(776, 806, 72, 37, "OFF")
d.rectangle([776 + 26, 806 + 53, 776 + 46, 806 + 65], fill=bg_at(776 + 20, 806 + 59))
putc((1330, 810, 1402, 888), (860, 810))

# ---------------------------------------------------------------- colonne FM (droite)
stretch3((953, 92, 1431, 286), (953, 92), 232, 48, 30)  # CARRIER : 20 % plus haut ici, comme PRISM
note(1110, 280, "+20 % ici, comme PRISM · sans clignotement")
plate(953, 332, 477, 276, "FM  //  TONE", FM)
fx = [975, 1047, 1119, 1191, 1263, 1335]
putc(KNOB_FM_CHAR, (fx[0], 365))  # FM VOLUME
recaption(fx[0], 365, 72, 40, "FM VOLUME")
revalue(fx[0], 365, 72, 59, "0.0 dB")
putc((1212, 330, 1283, 399), (fx[1], 365))  # FM INDEX
putc((1285, 325, 1356, 399), (fx[2], 360))  # FM FDBK
putc((1357, 404, 1429, 476), (fx[3], 365))  # FB RESET
putc(KNOB_FM_CHAR, (fx[4], 365))  # FM CHAR
putc(CHOICE_FM, (fx[5] - 3, 361))  # MOD TYPE de la porteuse (remplace CAR WAVE)
recaption(fx[5] - 3, 361, 78, 10, "MOD TYPE")
rebox(fx[5] - 3, 361, 78, 38, "PM")
mark(fx[5] + 66, 386)
putc((649, 596, 792, 643), (fx[0] + 2, 459))  # FM FILTER TYPE
putc((1212, 410, 1283, 481), (fx[2], 451))
putc((1285, 410, 1356, 481), (fx[3], 451))
putc(CHOICE_FM, (fx[4] - 3, 447))
recaption(fx[4] - 3, 447, 78, 10, "MODE")
rebox(fx[4] - 3, 447, 78, 38, "LP12")
ctx(fx[4] + 66, 472)
putc(KNOB_FM_RED, (fx[5], 451))
recaption(fx[5], 451, 71, 41, "FLT MIX")
ctx(fx[5] + 63, 454)
putc((1209, 486, 1287, 562), (fx[0] - 3, 533))
putc((1286, 490, 1356, 563), (fx[1], 537))
putc((1357, 490, 1429, 563), (fx[2], 537))
for k, lab in enumerate(["DRIVE", "FOLD", "SYM"]):
    putc(KNOB_FM_RED, (fx[3 + k], 541))
    recaption(fx[3 + k], 541, 71, 41, lab)
    ctx(fx[3 + k] + 63, 544)
plate(953, 616, 477, 279, "FM  //  OPERATORS  1 – 4", FM)
putc((960, 606, 1424, 768), (960, 644))  # rangées 1 et 2 inchangées (RATIO, FINE, LVL)
ox = [968, 1082, 1196, 1310]  # rangée 3 : forme d'onde de chaque opérateur (menus larges)
for k in range(4):
    hstretch(CHOICE_FM, (ox[k], 806), 104, 14)
    recaption(ox[k], 806, 104, 10, "OP%d WAVE" % (k + 1))
    rebox(ox[k], 806, 104, 38, "SINE")
    mark(ox[k] + 96, 828)
note(1236, 620, "+ OP1 à OP4 WAVE, MOD TYPE")

for f_ in LATER:
    f_()
out.save("t1-performance-v4-1440x900.png")
print("t1-performance-v4-1440x900.png")

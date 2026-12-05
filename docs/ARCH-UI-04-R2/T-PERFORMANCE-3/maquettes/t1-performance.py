# R2-T (remontées PERFORMANCE du propriétaire, 2026-12-05) : maquette n° 1, nouvelle disposition de PERFORMANCE à
# 1440 x 900, composée à partir de la capture réelle de la page (perf-avant-1440x900.png, rendu du plugin) : les cadres
# gardés sont recopiés tels quels, déplacés ou agrandis ; les cadres nouveaux sont dessinés avec les couleurs du plugin.
# Usage : python3 t1-performance.py  (écrit t1-performance-1440x900.png)
from PIL import Image, ImageDraw, ImageFont

SRC = Image.open("perf-avant-1440x900.png").convert("RGB")
W, H = SRC.size
BG = (22, 26, 29)
PLATE = (34, 39, 43)
EDGE = (46, 53, 59)
TXT = (220, 228, 233)
DIM = (152, 165, 174)
WT, FM, CROSS, MOD, NEW = (92, 226, 203), (242, 160, 94), (176, 149, 255), (127, 169, 232), (230, 195, 90)
F = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
FR = "/usr/share/fonts/opentype/inter/Inter-Regular.otf"


def font(px, bold=True):
    return ImageFont.truetype(F if bold else FR, px)


out = Image.new("RGB", (W, H), BG)
d = ImageDraw.Draw(out, "RGBA")
out.paste(SRC.crop((0, 0, W, 86)), (0, 0))  # barre du haut inchangée


def crop(box):
    return SRC.crop(box)


def put(box, at):
    out.paste(crop(box), at)


def stretch3(box, at, new_h, top, bottom):
    """recopie un cadre en gardant intactes ses `top` premières et `bottom` dernières lignes ; le milieu est étiré"""
    x0, y0, x1, y1 = box
    w = x1 - x0
    out.paste(SRC.crop((x0, y0, x1, y0 + top)), (at[0], at[1]))
    mid = SRC.crop((x0, y0 + top, x1, y1 - bottom)).resize((w, new_h - top - bottom), Image.LANCZOS)
    out.paste(mid, (at[0], at[1] + top))
    out.paste(SRC.crop((x0, y1 - bottom, x1, y1)), (at[0], at[1] + new_h - bottom))


def plate(x, y, w, h, title, accent):
    d.rounded_rectangle([x, y, x + w, y + h], radius=6, fill=PLATE, outline=EDGE)
    for k in range(2, h - 1):  # dégradé vertical des cadres du plugin (relevé : 34,39,43 en haut, 27,32,36 plus bas)
        t = min(1.0, k / 230.0)
        c = tuple(int(round(a0 + (a1 - a0) * t)) for a0, a1 in zip((34, 39, 43), (27, 32, 36)))
        d.line([x + 2, y + k, x + w - 2, y + k], fill=c)
    d.rectangle([x + 10, y + 7, x + 12, y + 19], fill=accent)
    d.text((x + 19, y + 13), title, font=font(12), fill=TXT, anchor="lm")


def note(x, y, s, col=NEW):  # repère de la maquette (n'existe pas dans le plugin)
    f = font(10)
    tw = d.textlength(s, font=f)
    d.rounded_rectangle([x, y, x + tw + 12, y + 18], radius=9, fill=(col[0], col[1], col[2], 235))
    d.text((x + 6, y + 9), s, font=f, fill=(18, 20, 22), anchor="lm")


def relabel(x0, y0, x1, y1, s, col=TXT):  # remplace un libellé (fond du cadre, texte du plugin)
    d.rectangle([x0, y0, x1, y1], fill=PLATE)
    d.text(((x0 + x1) / 2, (y0 + y1) / 2), s, font=font(10, False), fill=col, anchor="mm")


# ---------------------------------------------------------------- colonne WAVETABLE (gauche)
stretch3((10, 92, 488, 286), (10, 92), 257, 48, 30)  # PRISM : un tiers plus haut (remontée n° 8)
note(300, 300, "un tiers plus haut · molette : zoom")
plate(10, 359, 477, 413, "WAVETABLE  //  POSITION · TONE", WT)
put((18, 325, 188, 560), (18, 392))   # pavé XY inchangé
put((195, 325, 481, 566), (199, 392))  # réglages inchangés
put((503, 596, 646, 643), (205, 650))  # WT FILTER TYPE rejoint son filtre (remontée n° 6)
note(355, 662, "type de filtre WT")
plate(10, 782, 477, 113, "MACROS", MOD)
src_m = SRC.copy()
dm = ImageDraw.Draw(src_m)
for cx in (888, 960, 1032, 1104):  # poignées « + » retirées (remontée n° 10)
    dm.rectangle([cx - 10, 807, cx + 10, 828], fill=(34, 38, 42))
for i, (a, b) in enumerate([(822, 897), (894, 969), (966, 1041), (1038, 1113)]):
    out.paste(src_m.crop((a, 812, b, 887)), (40 + i * 110, 812))
note(290, 787, "sans poignées : clic droit › Modulate by")

# ---------------------------------------------------------------- colonne du centre
put((498, 92, 943, 433), (498, 92))   # SYMBIOTIC CORE inchangé
put((498, 442, 943, 581), (498, 442))  # MONITOR (double-clic : 4 fois plus haut, remontée n° 7)
note(735, 556, "double-clic : x4 en hauteur")
plate(498, 590, 444, 182, "GLOBAL  //  FILTER · DISTORTION 1", CROSS)
put((795, 596, 938, 643), (510, 622))   # GLOBAL FILTER TYPE (remontée n° 6)
put((614, 818, 684, 886), (680, 618))   # CUTOFF du filtre global
put((686, 818, 756, 886), (760, 618))   # RES
put((732, 688, 804, 766), (510, 692))   # DST TYPE (gardé, remontée n° 3)
put((805, 692, 875, 766), (600, 692))   # DST MIX
put((876, 692, 947, 766), (680, 692))   # DST GAIN
note(780, 700, "sans S&H, SMOOTH, CHAOS")
put((1157, 782, 1288, 896), (498, 782))   # BALANCE
put((1298, 782, 1431, 896), (809, 782))   # OUTPUT

# ---------------------------------------------------------------- colonne FM (droite)
stretch3((953, 92, 1431, 286), (953, 92), 257, 48, 30)  # CARRIER : un tiers plus haut, sans stroboscope (n° 9)
note(1110, 300, "un tiers plus haut · calé sur le cycle")
plate(953, 359, 477, 301, "FM  //  TONE", FM)
cells = {  # cellules réelles : bouton, libellé, valeur
    "index": (1212, 330, 1283, 399), "fdbk": (1285, 325, 1356, 399), "char": (1357, 330, 1429, 399),
    "cut": (1212, 410, 1283, 481), "res": (1285, 410, 1356, 481), "fbreset": (1357, 404, 1429, 476),
    "dtype": (1209, 486, 1287, 562), "dmix": (1286, 490, 1356, 563), "dgain": (1357, 490, 1429, 563)}
x = 975
for k in ["vol", "index", "fdbk", "char"]:
    if k == "vol":  # FM VOLUME : réglage nouveau du moteur (remontée n° 5), dessiné d'après FM CHAR
        put(cells["char"], (x, 392))
        relabel(x + 2, 392 + 33, x + 70, 392 + 47, "FM VOLUME", NEW)
        relabel(x + 10, 392 + 53, x + 62, 392 + 67, "0.0 dB")
    else:
        put(cells[k], (x, 392 if k != "fdbk" else 387))
    x += 110
note(1300, 368, "nouveau : FM VOLUME")
put((649, 596, 792, 643), (975, 486))  # FM FILTER TYPE (remontée n° 6)
put(cells["cut"], (1195, 478))
put(cells["res"], (1305, 478))
x = 975
for k in ["fbreset", "dtype", "dmix", "dgain"]:
    put(cells[k], (x, 566 if k == "fbreset" else (560 if k == "dtype" else 566)))
    x += 110
put((953, 580, 1431, 771), (953, 670))  # OPERATORS 1-4 inchangé, plus bas
d.rectangle([953, 862, 1431, 895], fill=BG)
d.rounded_rectangle([953, 670, 1430, 895], radius=6, outline=EDGE)

out.save("t1-performance-1440x900.png")
print("t1-performance-1440x900.png")

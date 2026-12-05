# R2-T : maquette n° 1, version 2 (réponse du propriétaire du 2026-12-05 : « beaucoup trop d'espace libre, propose-moi
# d'ajouter des potards pertinents pour cette vue »). Même méthode que la version 1 (t1-performance.py) : composée à partir
# de la capture réelle de la page (perf-avant-1440x900.png). Les commandes ajoutées sont des réglages qui existent déjà
# dans le moteur (aucun son par défaut changé), sauf FM VOLUME (réglage nouveau, accord du propriétaire demandé).
# Une commande ajoutée est recopiée d'une cellule réelle du même genre (bouton, menu court) puis renommée ; un « + » jaune
# la signale. Usage : python3 t1-performance-v2.py  (écrit t1-performance-v2-1440x900.png)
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


def _mark(x, y):
    d.ellipse([x - 7, y - 7, x + 7, y + 7], fill=NEW + (255,))
    d.text((x, y), "+", font=font(12), fill=(18, 20, 22), anchor="mm")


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

# ---------------------------------------------------------------- colonne WAVETABLE (gauche)
stretch3((10, 92, 488, 286), (10, 92), 257, 48, 30)  # PRISM : un tiers plus haut (remontée n° 8), 3D (maquette n° 2)
note(300, 300, "un tiers plus haut · molette : zoom")
plate(10, 359, 477, 413, "WAVETABLE  //  POSITION · TONE", WT)
putc((18, 325, 188, 560), (18, 392))  # pavé XY inchangé
cx = [199, 272, 344, 417]  # colonnes de la grille (pas de 72,5 px, comme le plugin)
putc((195, 325, 481, 401), (199, 392))  # rangée 1 : X, Y, WT Z, LEVEL (inchangée)
putc((195, 405, 340, 483), (199, 472))  # rangée 2 : COARSE, FINE
putc(CHOICE_WT, (cx[2], 477))  # SYNC (ajouté) : Off, Hard, Soft
recaption(cx[2], 477, 72, 6, "SYNC")
mark(cx[2] + 68, 499)
putc((196, 490, 268, 562), (cx[3], 477))  # WT CHAR, remonté en rangée 2
putc((268, 486, 484, 566), (cx[0], 553))  # rangée 3 : DST TYPE, DST MIX, DST GAIN
putc((503, 596, 646, 643), (31, 645))  # rangée 4 : WT FILTER TYPE sous le pavé XY (remontée n° 6)
putc((340, 405, 484, 483), (cx[0], 632))  # CUTOFF, RES
putc(KNOB_WT_RED, (cx[2], 637))  # DRIVE du filtre WT (ajouté)
recaption(cx[2], 637, 72, 41, "DRIVE")
mark(cx[2] + 64, 640)
note(196, 735, "ajoutés : SYNC, DRIVE")
plate(10, 782, 477, 113, "MACROS", MOD)
src_m = SRC.copy()
dm = ImageDraw.Draw(src_m)
for c0 in (888, 960, 1032, 1104):  # poignées « + » retirées (remontée n° 10)
    dm.rectangle([c0 - 10, 807, c0 + 10, 828], fill=(34, 38, 42))
for i, (a, b) in enumerate([(822, 897), (894, 969), (966, 1041), (1038, 1113)]):
    out.paste(src_m.crop((a, 812, b, 887)), (40 + i * 110, 812))  # (cadre MACROS : même fond que la capture)
note(290, 787, "sans poignées : clic droit › Modulate by")

# ---------------------------------------------------------------- colonne du centre
put((498, 92, 943, 433), (498, 92))  # SYMBIOTIC CORE inchangé
put((498, 442, 943, 581), (498, 442))  # MONITOR
note(660, 556, "double-clic : agrandi par-dessus SYMBIOTIC CORE")
plate(498, 590, 444, 182, "GLOBAL  //  FILTER · DISTORTION 1", CROSS)
putc((795, 596, 938, 643), (510, 622))  # GLOBAL FILTER TYPE (remontée n° 6)
putc((614, 818, 684, 886), (672, 618))  # CUTOFF du filtre global
putc((686, 818, 756, 886), (752, 618))  # RES
putc(KNOB_GL_RED, (832, 618))  # DRIVE du filtre global (ajouté)
recaption(832, 618, 70, 37, "DRIVE")
mark(832 + 62, 621)
putc((732, 688, 804, 766), (510, 692))  # DST TYPE (gardé, remontée n° 3)
putc((805, 692, 875, 766), (592, 692))  # DST MIX
putc((876, 692, 939, 766), (672, 692))  # DST GAIN
note(752, 712, "ajouté : DRIVE")
note(752, 734, "sans S&H, SMOOTH, CHAOS")
plate(498, 782, 250, 113, "MIX", CROSS)
putc((1185, 810, 1257, 888), (508, 810))  # BALANCE (inchangé)
putc(CHOICE_GL, (590, 806))  # CROSS AUDIO MODE (ajouté) : Mix, Crossfade, Ring, AM
recaption(590, 806, 72, 8, "MODE")
rebox(590, 806, 72, 37, "MIX")
mark(590 + 68, 828)
putc(KNOB_GL_RED, (670, 812))  # CROSS AUDIO AMOUNT (ajouté ; sans effet en mode MIX : capuchon rouge)
recaption(670, 812, 70, 37, "AMOUNT")
revalue(670, 812, 70, 57, "0.50")
mark(670 + 62, 815)
note(606, 783, "ajoutés : MODE, AMOUNT")
plate(758, 782, 184, 113, "OUTPUT", TXT)
putc(CHOICE_GL, (776, 806))  # LIMITER (ajouté) : interrupteur
recaption(776, 806, 72, 8, "LIMITER")
rebox(776, 806, 72, 37, "OFF")
d.rectangle([776 + 26, 806 + 53, 776 + 46, 806 + 65], fill=bg_at(776 + 20, 806 + 59))  # pas de flèche : interrupteur
mark(776 + 68, 828)
putc((1330, 810, 1402, 888), (860, 810))  # OUT GAIN (inchangé)
note(842, 783, "ajouté : LIMITER")

# ---------------------------------------------------------------- colonne FM (droite)
stretch3((953, 92, 1431, 286), (953, 92), 257, 48, 30)  # CARRIER : un tiers plus haut (remontée n° 9)
note(1090, 300, "un tiers plus haut · sans clignotement")
plate(953, 359, 477, 301, "FM  //  TONE", FM)
fx = [968, 1058, 1148, 1238, 1328]  # cinq colonnes
putc(KNOB_FM_CHAR, (fx[0], 392))  # FM VOLUME (réglage nouveau du moteur, remontée n° 5)
recaption(fx[0], 392, 72, 40, "FM VOLUME")
revalue(fx[0], 392, 72, 59, "0.0 dB")
mark(fx[0] + 64, 395)
putc((1212, 330, 1283, 399), (fx[1], 392))  # FM INDEX
putc((1285, 325, 1356, 399), (fx[2], 387))  # FM FDBK (case contextuelle)
putc((1357, 404, 1429, 476), (fx[3], 392))  # FB RESET, à côté de FM FDBK
putc(KNOB_FM_CHAR, (fx[4], 392))  # FM CHAR
putc((649, 596, 792, 643), (fx[0] + 2, 486))  # FM FILTER TYPE (remontée n° 6)
putc((1212, 410, 1283, 481), (fx[2], 478))  # CUTOFF
putc((1285, 410, 1356, 481), (fx[3], 478))  # RES
putc(KNOB_FM_RED, (fx[4], 478))  # DRIVE du filtre FM (ajouté)
recaption(fx[4], 478, 71, 41, "DRIVE")
mark(fx[4] + 63, 481)
putc((1209, 486, 1287, 562), (fx[0] - 3, 560))  # DST TYPE
putc((1286, 490, 1356, 563), (fx[1], 564))  # DST MIX
putc((1357, 490, 1429, 563), (fx[2], 564))  # DST GAIN
note(1180, 366, "nouveau : FM VOLUME (si vous autorisez)")
note(1300, 572, "ajouté : DRIVE")
put((953, 580, 1431, 771), (953, 670))  # OPERATORS 1-4 inchangé, plus bas
d.rectangle([953, 862, 1431, 895], fill=BG)
d.rounded_rectangle([953, 670, 1430, 895], radius=6, outline=EDGE)

for f_ in LATER:
    f_()
out.save("t1-performance-v2-1440x900.png")
print("t1-performance-v2-1440x900.png")

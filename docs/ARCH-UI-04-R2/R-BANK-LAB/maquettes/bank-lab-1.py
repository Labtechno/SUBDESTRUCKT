# Maquette n° 1 de BANK LAB (R2-R, étape 6, INC-21) : la page entière, banque usine Metal Spectra (16 x 4).
# Usage : python3 bank-lab-1.py <metal.f32> [sortie.png]
# Le fichier .f32 contient les formes brutes de la banque (64 x 2048 float32), extraites par dump_banks.cpp.
import sys
from _base import *

img, d = new_canvas()
NX, NY = 16, 4
bank = load_bank(sys.argv[1], NX, NY)
out = sys.argv[2] if len(sys.argv) > 2 else "bank-lab-1-1440x900.png"

top_bar(2)
eng_tabs(2)

# ---------------------------------------------------------------- rangée 1 : banque active, fichiers, brouillon
y1 = 122
text(12, y1 + 12, "BANK", font(9.5, True), DIM, "lm")
chooser(52, y1, 270, "Metal Spectra   ·   16 × 4")
button(334, y1, 116, "IMPORT WAV…", accent=WT)
chooser(456, y1, 124, "CYCLE 2048")
button(592, y1, 116, "EXPORT WAV…", accent=WT)
# brouillon (toujours présent : rien ne bouge quand il change)
rect(842, y1, 382, 24, fill=(36, 33, 22), outline=WARN, r=3)
text(852, y1 + 12, "DRAFT", font(9, True), WARN, "lm")
text(900, y1 + 12, "3 changes not heard yet: APPLY to hear them", font(9.5), TXT, "lm")
button(1232, y1, 90, "REVERT", accent=DIM)
button(1330, y1, 100, "APPLY", accent=WT, filled=True)

# ---------------------------------------------------------------- SHAPES : vignettes
px, py, pw, ph = 10, 154, 1420, 292
plate(px, py, pw, ph, "SHAPES", WT, "16 per table × 4 tables")
# lecture (valeurs de base de WT X et WT Y)
mx = px + 22 + tw("SHAPES", font(11.5, True)) + tw("16 per table × 4 tables", font(9.5)) + 30
d.polygon([((mx) * S, (py + 10) * S), ((mx + 9) * S, (py + 15) * S), ((mx) * S, (py + 20) * S)], fill=MOD)
text(mx + 14, py + 15, "PLAYING  table 1 · shape 7   (WT X 0.40 · WT Y 0.00)", font(9.5), MOD, "lm")
# outils
text(1010, py + 15, "Drag: move  ·  Alt-drag: copy", font(9), DIM, "rm")
d.ellipse(R(800, py + 12, 6, 6), fill=WARN)
text(810, py + 15, "changed", font(9), DIM, "lm")
bx = 1022
for lab in ["COPY", "PASTE", "INSERT", "DELETE"]:
    button(bx, py + 3, 96, lab, accent=WT)
    bx += 102
# en-têtes de colonnes
gx, gy, vw, vh, gap = 92, py + 50, 76, 50, 6
SEL_COL = 4          # colonne 5 sélectionnée (les quatre tables)
EDIT = (1, 4)        # table 2, forme 5 : dans DRAW
PLAY = (0, 6)        # table 1, forme 7 : position de lecture
for c in range(NX):
    cx = gx + c * (vw + gap)
    if c == SEL_COL:
        rect(cx, py + 32, vw, 14, fill=(16, 52, 48), outline=WT, r=2)
    text(cx + vw / 2, py + 39, str(c + 1), font(9, True), WT if c == SEL_COL else DIM, "mm")
# brouillon : forme 5 de la table 2 redessinée sur la grille (6 dernières cases), formes 8 et 9 de la table 3 déplacées,
# forme 12 de la table 4 collée (copie de la forme 3 de la table 4)
GX, GY = 16, 8
levels = [0.5, 0.75, 0.25, -0.25, -0.75, -0.5]
draft = list(norm(bank[EDIT[0] * NX + EDIT[1]]))
for k in range(6):
    for i in range(int((10 + k) * 2048 / GX), int((11 + k) * 2048 / GX)):
        draft[i] = levels[k]
shapes = list(bank)
shapes[EDIT[0] * NX + EDIT[1]] = draft
shapes[2 * NX + 7], shapes[2 * NX + 8] = bank[2 * NX + 8], bank[2 * NX + 7]
shapes[3 * NX + 11] = bank[3 * NX + 2]
CHANGED = {(1, 4), (2, 7), (2, 8), (3, 11)}
for r in range(NY):
    ry = gy + r * (vh + 8)
    text(22, ry + vh / 2, "TABLE %d" % (r + 1), font(9, True), DIM, "lm")
    for c in range(NX):
        cx = gx + c * (vw + gap)
        st = "edit" if (r, c) == EDIT else ("sel" if c == SEL_COL else "")
        vignette(cx, ry, vw, vh, shapes[r * NX + c], st)
        if (r, c) in CHANGED:
            d.ellipse(R(cx + vw - 10, ry + 4, 6, 6), fill=WARN)
        if (r, c) == PLAY:
            rect(cx - 1, ry - 1, vw + 2, vh + 2, outline=MOD, width=1.4, r=4)
            d.polygon([((cx + 4) * S, (ry + 4) * S), ((cx + 12) * S, (ry + 8.5) * S), ((cx + 4) * S, (ry + 13) * S)], fill=MOD)
        if (r, c) == EDIT:
            text(cx + vw - 4, ry + vh - 3, "DRAW", font(7, True), TXT, "rd")

# ---------------------------------------------------------------- DRAW : éditeur de la forme
px2, py2, pw2, ph2 = 10, 454, 1420, 370
plate(px2, py2, pw2, ph2, "DRAW", WT, "table 2 · shape 5")
bx = 214
button(bx, py2 + 3, 30, "‹")
button(bx + 34, py2 + 3, 30, "›")
bx = 312
text(bx, py2 + 15, "TOOL", font(9, True), DIM, "lm")
button(bx + 38, py2 + 3, 84, "PENCIL", accent=WT, active=True)
button(bx + 126, py2 + 3, 84, "LINE", accent=WT)
bx = 562
text(bx, py2 + 15, "GRID", font(9, True), DIM, "lm")
chooser(bx + 36, py2 + 3, 96, "16 × 8")
button(bx + 138, py2 + 3, 84, "SNAP  ON", accent=WT, active=True)
bx = 852
text(bx, py2 + 15, "SHAPE", font(9, True), DIM, "lm")
for k, lab in enumerate(["SINE", "CLEAR", "INVERT", "REVERSE"]):
    button(bx + 48 + k * 92, py2 + 3, 86, lab, accent=WT)
# zone de dessin
ax, ay, aw, ah = 22, py2 + 36, 1396, 322
rect(ax, ay, aw, ah, fill=SCREEN, outline=SCREEN_EDGE, r=4)
for i in range(1, GX):
    xx = ax + aw * i / GX
    dashed_v(xx, ay + 4, ay + ah - 4, (52, 64, 74), 3, 4, 1)
for j in range(1, GY):
    yy = ay + ah * j / GY
    if j == GY // 2:
        line([(ax + 2, yy), (ax + aw - 2, yy)], (70, 82, 92), 1)
    else:
        dashed_h(ax + 4, ax + aw - 4, yy, (52, 64, 74), 3, 4, 1)
orig = norm(bank[EDIT[0] * NX + EDIT[1]])
amp = 0.45 * ah
cy = ay + ah / 2
# forme d'origine (gris) et brouillon (couleur WT) : les 6 dernières cases redessinées sur la grille (SNAP)
pts_o = [(ax + aw * i / 1024, cy - amp * orig[i * 2]) for i in range(1025) if i * 2 < 2048]
line(pts_o, (125, 138, 147), 1.0)
pts_d = [(ax + aw * i / 1024, cy - amp * draft[min(2047, i * 2)]) for i in range(1025)]
line(pts_d, WT, 2.0)
# points de grille atteints
for k in range(6):
    xx = ax + aw * (10 + k) / GX
    d.ellipse(R(xx - 3, cy - amp * levels[k] - 3, 6, 6), fill=WT)
text(ax + 10, ay + 12, "draw with the mouse  ·  Shift: flat line  ·  grey: shape before your changes", font(9.5), DIM, "lm")
text(ax + 10, ay + ah - 12, "keyboard: arrows select and change · Shift: larger step · Delete: zero", font(9), MUTE, "lm")

# ---------------------------------------------------------------- recettes et bibliothèque
y3 = 832
text(12, y3 + 12, "NEW BANK FROM A RECIPE", font(9.5, True), DIM, "lm")
chooser(190, y3, 150, "Harmonic Tilt")
chooser(346, y3, 96, "16 × 4")
text(456, y3 + 12, "SEED", font(9, True), DIM, "lm")
field(492, y3, 60, "0", mono_font=True)
text(566, y3 + 12, "INTENSITY", font(9, True), DIM, "lm")
rect(636, y3 + 10, 110, 4, fill=(40, 48, 54), r=2)
rect(636, y3 + 10, 66, 4, fill=WT, r=2)
field(754, y3, 52, "0.60", mono_font=True)
button(814, y3, 96, "CREATE", accent=WT)
y4 = 866
text(12, y4 + 12, "LIBRARY", font(9.5, True), DIM, "lm")
field(190, y4, 250, "My metal edit")
button(446, y4, 150, "SAVE TO LIBRARY", accent=WT)
chooser(610, y4, 300, "Glass Bells   ·   16 × 4")
button(916, y4, 96, "OPEN", accent=WT)

# ---------------------------------------------------------------- repères numérotés (expliqués dans le cahier des charges)
number_badge(330, y1 - 4, 1)
number_badge(838, y1 - 4, 2)
number_badge(70, py + 40, 3)
number_badge(1016, py + 4, 4)
number_badge(295, py2 + 15, 5)
number_badge(182, y3 - 2, 6)
save(out)

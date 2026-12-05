# Maquette n° 2 de BANK LAB (R2-R) : planche des gestes sur les vignettes (avant → après), une lettre par forme.
# Usage : python3 bank-lab-2.py [sortie.png]
import sys
from _base import *

img, d = new_canvas()
out = sys.argv[1] if len(sys.argv) > 1 else "bank-lab-2-1440x900.png"

text(20, 26, "BANK LAB — CE QUE FAIT CHAQUE GESTE SUR LES FORMES", font(15, True), TXT, "lm")
text(20, 50, "Une lettre = une forme.  Rangées = tables (WT Y), colonnes = places dans une table (WT X).  "
     "Chaque changement reste un brouillon (point jaune) jusqu'à APPLY : un seul UNDO pour le tout.", font(10), DIM, "lm")

TW, TH, TG = 30, 24, 4


def tile(x, y, ch, state=""):
    fill = SCREEN
    col = TXT
    if state == "sel":
        fill = (16, 52, 48)
        col = WT
    elif state == "new":
        fill = (44, 40, 20)
        col = WARN
    elif state == "del":
        fill = (52, 22, 22)
        col = RED
    elif state == "ghost":
        fill = (20, 24, 27)
        col = MUTE
    rect(x, y, TW, TH, fill=fill, outline=(WT if state == "sel" else (WARN if state == "new" else (RED if state == "del" else SCREEN_EDGE))),
         width=1.4 if state else 1, r=3)
    text(x + TW / 2, y + TH / 2, ch, font(10.5, True), col, "mm")


def grid(x, y, rows, states=None, labels=True):
    states = states or {}
    for r, row in enumerate(rows):
        if labels:
            text(x, y + r * (TH + TG) + TH / 2, "T%d" % (r + 1), font(8.5, True), MUTE, "lm")
        for c, ch in enumerate(row):
            if ch == " ":
                continue
            tile(x + 22 + c * (TW + TG), y + r * (TH + TG), ch, states.get((r, c), ""))
    return x + 22 + len(rows[0]) * (TW + TG), y + len(rows) * (TH + TG)


def arrow_right(x, y):
    line([(x, y), (x + 26, y)], DIM, 1.6)
    d.polygon([((x + 26) * S, (y - 5) * S), ((x + 34) * S, y * S), ((x + 26) * S, (y + 5) * S)], fill=DIM)


def panel(k, title, lines_):
    col, row = k % 4, k // 4
    x, y = 12 + col * 357, 72 + row * 412
    rect(x, y, 347, 402, fill=PLATE, outline=EDGE, r=6)
    number_badge(x + 18, y + 18, k + 1, WT)
    text(x + 34, y + 18, title, font(11.5, True), TXT, "lm")
    for i, s in enumerate(lines_):
        text(x + 14, y + 300 + i * 17, s, font(9.6), DIM, "lm")
    return x, y


def drag_arrow(x0, y0, x1, y1, col=WT):
    mx, my = (x0 + x1) / 2, min(y0, y1) - 26
    pts = []
    for i in range(21):
        t = i / 20
        pts.append(((1 - t) ** 2 * x0 + 2 * (1 - t) * t * mx + t * t * x1, (1 - t) ** 2 * y0 + 2 * (1 - t) * t * my + t * t * y1))
    line(pts, col, 1.6)
    ex, ey = pts[-1]
    px_, py_ = pts[-3]
    import math
    a = math.atan2(ey - py_, ex - px_)
    d.polygon([(ex * S, ey * S), ((ex - 9 * math.cos(a - 0.45)) * S, (ey - 9 * math.sin(a - 0.45)) * S),
               ((ex - 9 * math.cos(a + 0.45)) * S, (ey - 9 * math.sin(a + 0.45)) * S)], fill=col)


def cell(x, y, r, c):
    return x + 22 + c * (TW + TG) + TW / 2, y + r * (TH + TG) + TH / 2


# 1. sélection
x, y = panel(0, "SÉLECTIONNER", ["Clic sur une forme : elle est choisie et s'affiche dans DRAW.",
                             "Maj + clic : un bloc de formes.",
                             "Clic sur un numéro de colonne : la colonne, dans toutes les tables.",
                             "Clic sur TABLE n : la table entière.  (Deux exemples ci-dessus.)"])
gx, gy = x + 24, y + 70
for c in range(6):
    text(gx + 22 + c * (TW + TG) + TW / 2, gy - 12, str(c + 1), font(8.5, True), WT if c == 3 else MUTE, "mm")
grid(gx, gy, ["ABCDEF", "GHIJKL", "MNOPQR", "STUVWX"], {(1, 1): "sel", (1, 2): "sel", (2, 1): "sel", (2, 2): "sel", (0, 3): "sel", (1, 3): "sel", (2, 3): "sel", (3, 3): "sel"})
text(gx + 250, gy + 40, "bloc", font(9, True), WT, "lm")
text(gx + 250, gy + 56, "(Maj + clic)", font(8.5), MUTE, "lm")
text(gx + 250, gy + 92, "colonne 4", font(9, True), WT, "lm")
text(gx + 250, gy + 108, "(clic sur 4)", font(8.5), MUTE, "lm")

# 2. déplacer dans une table
x, y = panel(1, "DÉPLACER  (glisser dans sa table)", ["La forme va là où on la lâche ;",
                                                "les formes entre les deux se décalent d'une place.",
                                                "Les autres tables ne changent pas.",
                                                "Pareil en tirant un numéro de colonne ou un nom",
                                                "de TABLE : toute la colonne ou la table bouge."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDEF", "GHIJKL"], {(0, 1): "sel"})
x0, y0 = cell(gx, gy, 0, 1)
x1, y1 = cell(gx, gy, 0, 4)
drag_arrow(x0, y0 - 12, x1 + 17, y1 - 12)
text(gx, gy + 76, "après", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["ACDEBF", "GHIJKL"], {(0, 1): "new", (0, 2): "new", (0, 3): "new", (0, 4): "new"})

# 3. échanger entre deux tables
x, y = panel(2, "ÉCHANGER  (lâcher sur une autre table)", ["Lâchée sur une forme d'une autre table,",
                                                  "les deux formes échangent leur place :",
                                                  "chaque table garde sa longueur."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDEF", "GHIJKL"], {(0, 1): "sel"})
x0, y0 = cell(gx, gy, 0, 1)
x1, y1 = cell(gx, gy, 1, 3)
line([(x0, y0 + 10), (x1, y1 - 10)], WT, 1.6)
d.polygon([((x1 - 5) * S, (y1 - 17) * S), ((x1 + 5) * S, (y1 - 17) * S), (x1 * S, (y1 - 9) * S)], fill=WT)
text(gx, gy + 76, "après", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["AJCDEF", "GHIBKL"], {(0, 1): "new", (1, 3): "new"})

# 4. copier par Alt-glisser
x, y = panel(3, "COPIER SUR  (Alt + glisser)", ["Avec Alt, la forme sur laquelle on lâche",
                                            "est remplacée par une copie ; l'original reste.",
                                            "Marche aussi d'une table à l'autre."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDEF", "GHIJKL"], {(0, 0): "sel"})
x0, y0 = cell(gx, gy, 0, 0)
x1, y1 = cell(gx, gy, 0, 4)
drag_arrow(x0, y0 - 12, x1, y1 - 12)
text((x0 + x1) / 2, y0 - 46, "Alt", font(9, True), WT, "mm")
text(gx, gy + 76, "après", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["ABCDAF", "GHIJKL"], {(0, 4): "new"})

# 5. COPY / PASTE
x, y = panel(4, "COPY · PASTE", ["COPY garde les formes choisies.",
                                 "On choisit où coller, puis PASTE : le bloc copié",
                                 "remplace les formes à partir de là.",
                                 "La banque garde sa taille (le bloc est coupé",
                                 "au bord). Clic droit : le même menu."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDEF", "GHIJKL"], {(0, 0): "sel", (0, 1): "sel", (1, 0): "sel", (1, 1): "sel"})
text(gx + 250, gy + 26, "COPY", font(9, True), WT, "lm")
text(gx, gy + 76, "forme 5 de T1 choisie, PASTE", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["ABCDAB", "GHIJGH"], {(0, 4): "new", (0, 5): "new", (1, 4): "new", (1, 5): "new"})

# 6. INSERT
x, y = panel(5, "INSERT", ["Ajoute une copie de la ou des colonnes choisies",
                           "juste après, dans toutes les tables (64 par table au plus).",
                           "TABLE choisie : ajoute une copie de la table",
                           "(16 tables au plus).",
                           "En pointant INSERT, ce qui va changer est entouré."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDE", "GHIJK"], {(0, 2): "sel", (1, 2): "sel"})
text(gx + 210, gy + 26, "colonne 3", font(9, True), WT, "lm")
text(gx, gy + 76, "après INSERT", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["ABCCDE", "GHIIJK"], {(0, 3): "new", (1, 3): "new"})

# 7. DELETE
x, y = panel(6, "DELETE", ["Retire la ou les colonnes choisies dans toutes",
                           "les tables, ou la ou les tables choisies.",
                           "Il reste toujours au moins une colonne et une table.",
                           "En pointant DELETE, ce qui va partir est entouré.",
                           "Banque à une seule table : comme les formes de Serum."])
gx, gy = x + 24, y + 72
grid(gx, gy, ["ABCDEF", "GHIJKL"], {(0, 1): "del", (1, 1): "del"})
text(gx + 250, gy + 26, "colonne 2", font(9, True), RED, "lm")
text(gx, gy + 76, "après DELETE", font(9, True), MUTE, "lm")
grid(gx, gy + 92, ["ACDEF", "GIJKL"])

# 8. grandes banques
x, y = panel(7, "GRANDES BANQUES  (jusqu'à 64 × 16)", ["Vignettes plus petites, la grille défile",
                                               "(molette ; Maj + molette : de côté).",
                                               "▶ montre la forme lue à la valeur de base",
                                               "de WT X et WT Y (sans la modulation)."])
gx, gy = x + 22, y + 60
rect(gx, gy, 300, 196, fill=SCREEN, outline=SCREEN_EDGE, r=3)
for r in range(9):
    for c in range(13):
        rect(gx + 6 + c * 22, gy + 6 + r * 20, 19, 16, fill=(18, 26, 30), outline=(40, 52, 60), r=2)
        if (r * 13 + c) % 3 == 0:
            line([(gx + 8 + c * 22, gy + 14 + r * 20), (gx + 14 + c * 22, gy + 9 + r * 20), (gx + 23 + c * 22, gy + 18 + r * 20)], (92, 226, 203, 160), 1)
rect(gx + 6 + 4 * 22 - 1, gy + 6 + 2 * 20 - 1, 21, 18, outline=MOD, width=1.4, r=2)
d.polygon([((gx + 6 + 4 * 22 + 2) * S, (gy + 6 + 2 * 20 + 2) * S), ((gx + 6 + 4 * 22 + 8) * S, (gy + 6 + 2 * 20 + 5) * S),
           ((gx + 6 + 4 * 22 + 2) * S, (gy + 6 + 2 * 20 + 8) * S)], fill=MOD)
rect(gx + 292, gy + 4, 5, 70, fill=(80, 92, 102), r=2)
rect(gx + 4, gy + 190, 120, 4, fill=(80, 92, 102), r=2)
save(out)

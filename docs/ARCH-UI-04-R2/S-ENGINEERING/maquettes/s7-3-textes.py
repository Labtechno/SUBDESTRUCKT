# Planche n° 3 de l'étape 7 (R2-S) : les textes proposés (S-NOUVEAUX-TEXTES.csv), ancien texte et texte proposé, pour
# lecture sur téléphone. Usage : python3 s7-3-textes.py [sortie.png]
import csv
import sys
import _base as b
from PIL import Image, ImageDraw

out = sys.argv[1] if len(sys.argv) > 1 else "s7-3-textes.png"
rows = list(csv.reader(open("../S-NOUVEAUX-TEXTES.csv", encoding="utf-8"), delimiter=";"))[1:]
S = b.S
W = 1440
f_head, f_txt, f_small = b.font(10, True), b.font(9.5), b.font(8.5, True)
cols = [(16, 150), (176, 590), (786, 620)]  # page ; ancien ; proposé
probe = ImageDraw.Draw(Image.new("RGB", (10, 10)))


def wrap(s, f, width):
    words, lines, cur = s.split(" "), [], ""
    for w in words:
        t = (cur + " " + w).strip()
        if probe.textlength(t, font=f) / S <= width:
            cur = t
        else:
            if cur:
                lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines or [""]


heights = []
for r in rows:
    a = wrap(r[2], f_txt, cols[1][1] - 10)
    p = wrap(r[3], f_txt, cols[2][1] - 10)
    heights.append(max(len(a), len(p), 1) * 15 + 12)
H = 70 + sum(heights) + 20
img = Image.new("RGB", (W * S, H * S), b.BG)
b.img, b.d = img, ImageDraw.Draw(img, "RGBA")
b.text(16, 22, "R2-S — ENGINEERING : textes proposés (planche n° 3)", b.font(12, True), b.WARN, "lm")
b.text(16, 48, "PAGE", f_small, b.DIM, "lm")
b.text(cols[1][0], 48, "AUJOURD'HUI", f_small, b.DIM, "lm")
b.text(cols[2][0], 48, "PROPOSÉ", f_small, b.WT, "lm")
y = 62
for r, h in zip(rows, heights):
    b.rect(8, y, W - 16, h - 4, fill=b.PLATE, outline=b.EDGE, r=3)
    b.text(cols[0][0], y + 9, r[1], f_small, b.MOD if "INSPECTOR" not in r[1] else b.WARN, "lm")
    for k, s in enumerate(wrap(r[2], f_txt, cols[1][1] - 10)):
        b.text(cols[1][0], y + 9 + k * 15, s, f_txt, b.DIM, "lm")
    for k, s in enumerate(wrap(r[3], f_txt, cols[2][1] - 10)):
        b.text(cols[2][0], y + 9 + k * 15, s, f_txt, b.TXT, "lm")
    y += h
img.resize((W, H), Image.LANCZOS).save(out)
print(out, H)

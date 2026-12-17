#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : planche d'exemples de sélecteurs rotatifs à libellés (WAVETABLE).
# Style CYBERNETIC DAY : primitives de docs/DA-CYBERNETIC-DAY (da01, da02). Deux dispositions de libellés proposées.
# Usage : u1_selecteurs.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
col, P, text, bevel, shadow = d2.col, d2.P, d2.text, d2.bevel, d2.shadow
lin, rad, rr, cap_h = d2.lin, d2.rad, d2.rr, d2.cap_h
CER, TIT, GRA, CYA = d2.CER, d2.TIT, d2.GRA, d2.CYA
TF_M, TF_SB, TF_B = d2.TF_M, d2.TF_SB, d2.TF_B
W, H, S = 1040, 410, 2.0


def cap(c, cx, cy, rc, ang):
    c.drawCircle(cx, cy + 2.2, rc + 0.6, P(color=col(GRA, 0.30), blur=2.2))
    c.drawCircle(cx, cy, rc, P(shader=lin(cx - rc, cy - rc, cx + rc * 0.4, cy + rc, [col('#C9D1D8'), col(TIT), col('#8794A0')], [0, 0.5, 1])))
    ri = rc - 1.6
    c.drawCircle(cx, cy, ri, P(shader=rad(cx - ri * 0.35, cy - ri * 0.45, ri * 1.7, [col('#F4F6F8'), col(CER), col('#C3CCD3')], [0, 0.6, 1])))
    c.drawCircle(cx, cy, ri, P(stroke=0.6, color=col(GRA, 0.35)))
    c.drawCircle(cx, cy, rc, P(stroke=0.6, color=col(GRA, 0.45)))
    a = math.radians(ang)
    p = P(stroke=2.2, color=col(GRA)); p.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(cx + math.cos(a) * 2.5, cy + math.sin(a) * 2.5, cx + math.cos(a) * (ri - 1.2), cy + math.sin(a) * (ri - 1.2), p)


def arc_sel(c, x, y, label, opts, cur, acc=CYA, w=150):
    """A : libellés en arc au-dessus du bouton, comme un commutateur de façade."""
    text(c, label, x + w / 2, y + 12, TF_SB, 10, col(GRA), align='center', sp=0.4)
    cx, cy, rc = x + w / 2, y + 74, 15
    n = len(opts)
    spread = {2: 70, 3: 100, 4: 120, 5: 140}[n]
    angs = [-90 - spread / 2 + spread * i / (n - 1) for i in range(n)]
    for i, (a, o) in enumerate(zip(angs, opts)):
        r = math.radians(a)
        on = i == cur
        tp = P(stroke=2.4 if on else 1.4, color=col(acc if on else GRA, 1 if on else 0.45)); tp.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawLine(cx + math.cos(r) * (rc + 3), cy + math.sin(r) * (rc + 3), cx + math.cos(r) * (rc + 8), cy + math.sin(r) * (rc + 8), tp)
        lx, ly = cx + math.cos(r) * (rc + 22), cy + math.sin(r) * (rc + 18)
        al = 'center' if abs(math.cos(r)) < 0.35 else ('left' if math.cos(r) > 0 else 'right')
        text(c, o, lx, ly + 3, TF_B if on else TF_M, 9.4, col(GRA, 1 if on else 0.5), align=al, sp=0.3)
    cap(c, cx, cy, rc, angs[cur])


def list_sel(c, x, y, label, opts, cur, acc=CYA, w=150):
    """B : libellés en colonne à droite du bouton, chacun face à son cran."""
    text(c, label, x + w / 2, y + 12, TF_SB, 10, col(GRA), align='center', sp=0.4)
    n = len(opts)
    cx, cy, rc = x + 34, y + 62, 15
    rows = [cy + (i - (n - 1) / 2) * 15 for i in range(n)]
    R = 34
    for i, o in enumerate(opts):
        off = rows[i] - cy
        a = math.degrees(math.asin(max(-0.95, min(0.95, off / R))))
        r = math.radians(a)
        on = i == cur
        tp = P(stroke=2.4 if on else 1.4, color=col(acc if on else GRA, 1 if on else 0.45)); tp.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawLine(cx + math.cos(r) * (rc + 3), cy + math.sin(r) * (rc + 3), cx + math.cos(r) * (rc + 8), cy + math.sin(r) * (rc + 8), tp)
        text(c, o, cx + rc + 14, rows[i] + 3.4, TF_B if on else TF_M, 9.4, col(GRA, 1 if on else 0.5), sp=0.3)
        if on:
            ang = a
    cap(c, cx, cy, rc, ang)


def plate(c, x, y, w, h, title):
    p = bevel(x, y, w, h, 10)
    shadow(c, p, 2, 4, 0.18)
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#F1F3F4'), col('#E9ECEE')])))
    c.drawPath(p, P(stroke=1, color=col('#A5ACB3')))
    c.drawRRect(rr(x + 14, y + 13, 4, 17, 2), P(color=col(CYA)))
    text(c, title, x + 26, y + 27, TF_B, 15, col(GRA), sp=0.4)
    c.drawLine(x + 12, y + 40, x + w - 12, y + 40, P(stroke=1, color=col(GRA, 0.18)))


SELS = [('X BOUND', ['CLAMP', 'WRAP', 'MIRROR'], 0), ('X MORPH', ['LINEAR', 'STEPPED', 'SPECTRAL'], 2),
        ('Y BOUND', ['CLAMP', 'WRAP', 'MIRROR'], 1), ('Y MORPH', ['LINEAR', 'STEPPED', 'SPECTRAL'], 0),
        ('INTERP', ['LINEAR', 'CUBIC'], 1), ('RENDER', ['CLEAN', 'RAW'], 0)]

surf = skia.Surface(int(W * S), int(H * S))
c = surf.getCanvas(); c.scale(S, S)
c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
plate(c, 20, 16, W - 40, 178, 'A — LIBELLÉS EN ARC')
for i, (l, o, k) in enumerate(SELS):
    arc_sel(c, 42 + i * 162, 62, l, o, k)
text(c, 'Le cran choisi est en cyan, son libellé en gras ; les autres restent lisibles autour du bouton.', 40, 180, TF_M, 10, col(GRA, 0.6))
plate(c, 20, 210, W - 40, 180, 'B — LIBELLÉS EN COLONNE')
for i, (l, o, k) in enumerate(SELS):
    list_sel(c, 42 + i * 162, 258, l, o, k)
text(c, 'Même principe, libellés alignés à droite : plus étroit en hauteur, plus large en largeur.', 40, 374, TF_M, 10, col(GRA, 0.6))
img = surf.makeImageSnapshot()
img.save(sys.argv[1], skia.kPNG)

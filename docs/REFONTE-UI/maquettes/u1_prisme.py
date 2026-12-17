#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : trois propositions pour un écran WAVE › HARMONICS plus lisible.
# Contenu identique à l'écran actuel (onde à la position jouée, harmoniques 1 à 16, EFF) ; seule la lecture change.
# Usage : u1_prisme.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
col, P, text, bevel, shadow, lin, rr = d2.col, d2.P, d2.text, d2.bevel, d2.shadow, d2.lin, d2.rr
CER, TIT, GRA, CYA = d2.CER, d2.TIT, d2.GRA, d2.CYA
TF_M, TF_SB, TF_B, TF_R = d2.TF_M, d2.TF_SB, d2.TF_B, d2.TF_R
W, H, S = 1040, 320, 2.0
NH = 16
MAG = [(1.0 / h) * (1.0 if h % 2 else 0.55) for h in range(1, NH + 1)]   # onde d'exemple, entre dent de scie et carré
PHS = [0.0] * NH


def wave_val(t):
    return sum(MAG[h - 1] * math.sin(2 * math.pi * h * t + PHS[h - 1]) for h in range(1, NH + 1))


PEAK = max(abs(wave_val(k / 400)) for k in range(400))


def plate(c, x, y, w, h, title, sub):
    p = bevel(x, y, w, h, 10)
    shadow(c, p, 2, 4, 0.18)
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#F1F3F4'), col('#E9ECEE')])))
    c.drawPath(p, P(stroke=1, color=col('#A5ACB3')))
    c.drawRRect(rr(x + 14, y + 13, 4, 17, 2), P(color=col(CYA)))
    text(c, title, x + 26, y + 27, TF_B, 14, col(GRA), sp=0.4)
    yy = y + h - 34
    for line in sub:
        text(c, line, x + 16, yy, TF_M, 9.6, col(GRA, 0.62)); yy += 14


def screen(c, x, y, w, h, title):
    f = skia.Path(); f.addRRect(rr(x - 4, y - 4, w + 8, h + 8, 10))
    c.drawPath(f, P(shader=lin(0, y - 4, 0, y + h + 4, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    g = skia.Path(); g.addRRect(rr(x, y, w, h, 7))
    d2.smoke(c, g, (x, y, w, h))
    text(c, title, x + 10, y + 16, TF_SB, 8.5, col(CER, 0.85), sp=1)
    c.drawRRect(rr(x + w - 44, y + 6, 36, 13, 2), P(stroke=0.9, color=col(CER, 0.6)))
    text(c, 'EFF', x + w - 26, y + 15.6, TF_SB, 7.6, col(CER, 0.7), align='center', sp=0.6)
    return g


def scope(c, x, y, w, h, cycles=1.5, stroke=2.2):
    c.drawLine(x, y + h / 2, x + w, y + h / 2, P(stroke=0.7, color=col('#8FB3C2', 0.25)))
    p = skia.Path()
    for k in range(int(w) + 1):
        t = k / w * cycles
        v = wave_val(t) / PEAK
        px, py = x + k, y + h / 2 - v * h * 0.42
        p.moveTo(px, py) if k == 0 else p.lineTo(px, py)
    c.drawPath(p, P(stroke=stroke + 3, color=col(CYA, 0.15)))
    c.drawPath(p, P(stroke=stroke, color=col(CYA)))


def bars(c, x, y, w, h, labels=True):
    bw = w / NH
    for i in range(NH):
        m = MAG[i] / MAG[0]
        bh = (h - 16) * m
        bx = x + i * bw + bw * 0.18
        c.drawRRect(rr(bx, y + h - 14 - bh, bw * 0.64, bh, 1.5), P(color=col(CYA, 0.35 + 0.65 * m)))
        if labels and (i + 1 in (1, 2, 4, 8, 16)):
            text(c, str(i + 1), bx + bw * 0.32, y + h - 3, TF_SB, 8, col(CER, 0.85), align='center')
    c.drawLine(x, y + h - 14, x + w, y + h - 14, P(stroke=0.7, color=col('#8FB3C2', 0.35)))


def prop_a(c, x, y):
    w, h = 290, 170
    screen(c, x, y, w, h, 'WAVE › HARMONICS')
    scope(c, x + 10, y + 26, 150, h - 40)
    c.drawLine(x + 168, y + 28, x + 168, y + h - 10, P(stroke=0.7, color=col('#8FB3C2', 0.25)))
    text(c, 'ONDE', x + 12, y + h - 8, TF_SB, 7.6, col(CER, 0.6), sp=0.8)
    bars(c, x + 174, y + 30, 108, h - 40)
    text(c, 'HARMONIQUES', x + 228, y + 30, TF_SB, 7.6, col(CER, 0.6), align='center', sp=0.8)


def prop_b(c, x, y):
    w, h = 290, 170
    g = screen(c, x, y, w, h, 'WAVE › HARMONICS')
    c.save(); c.clipPath(g, skia.ClipOp.kIntersect, True)
    ox, oy = x + 46, y + 118
    dx, dy = 9.0, -6.5
    for i in reversed(range(NH)):
        m = MAG[i] / MAG[0]
        if m < 0.12:
            continue
        a = 0.18 + 0.8 * (1 - i / NH)
        p = skia.Path()
        for k in range(121):
            t = k / 120 * 1.5
            v = MAG[i] * math.sin(2 * math.pi * (i + 1) * t) / PEAK
            px, py = ox + i * dx + k * 1.15, oy + i * dy - v * 26
            p.moveTo(px, py) if k == 0 else p.lineTo(px, py)
        c.drawPath(p, P(stroke=1.3, color=col('#9FE7E2', a)))
        if i + 1 in (1, 2, 4, 8, 16):
            text(c, f'H{i + 1}', ox + i * dx - 6, oy + i * dy + 3, TF_SB, 8.2, col(CER, 0.9), align='right')
    p = skia.Path()
    for k in range(121):
        t = k / 120 * 1.5
        px, py = ox - 8 + k * 1.15, oy + 30 - wave_val(t) / PEAK * 16
        p.moveTo(px, py) if k == 0 else p.lineTo(px, py)
    c.drawPath(p, P(stroke=2.4, color=col(CYA)))
    text(c, 'ONDE', ox + 150, oy + 40, TF_SB, 7.6, col(CYA), sp=0.8)
    c.restore()


def prop_c(c, x, y):
    w, h = 290, 170
    screen(c, x, y, w, h, 'WAVE › HARMONICS')
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 10 + i * 66
        c.drawRRect(rr(bx, y + 24, 62, 15, 2), P(color=col(CYA, 0.22) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 24, 62, 15, 2), P(stroke=0.9, color=col(CYA if on else CER, 0.9 if on else 0.5)))
        text(c, t, bx + 31, y + 34.6, TF_SB, 7.4, col(CYA if on else CER, 0.95 if on else 0.7), align='center', sp=0.5)
    scope(c, x + 10, y + 46, w - 20, h - 56, cycles=2.0, stroke=2.6)


surf = skia.Surface(int(W * S), int(H * S))
c = surf.getCanvas(); c.scale(S, S)
c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
cards = [('A — DEUX VUES À PLAT', ['Onde à gauche, harmoniques en barres à droite.', 'Tout se lit d’un coup d’œil, sans tourner la vue.'], prop_a),
         ('B — 3D ÉPURÉE', ['Moins de courbes (seules celles qui comptent),', 'onde de face en gras, libellés plus grands.'], prop_b),
         ('C — UNE VUE À LA FOIS', ['ONDE, HARMONIQUES ou 3D, au choix ; chaque vue', 'prend tout l’écran (passage animé).'], prop_c)]
for k, (t, s, f) in enumerate(cards):
    x = 20 + k * 338
    plate(c, x, 16, 322, 290, t, s)
    f(c, x + 16, 72)
surf.makeImageSnapshot().save(sys.argv[1], skia.kPNG)

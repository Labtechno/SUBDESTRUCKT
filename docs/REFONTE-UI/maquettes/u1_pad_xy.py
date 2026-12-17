#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : trois propositions de pad X / Y plus ludiques (onglet 1 de WAVETABLE).
# Fonctions inchangées : glisser = position réglée (set), point lumineux = position jouée (modulation comprise),
# commutateur BASE / EFF conservé. Style CYBERNETIC DAY (primitives de docs/DA-CYBERNETIC-DAY).
# Usage : u1_pad_xy.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
col, P, text, bevel, shadow, lin, rad, rr = d2.col, d2.P, d2.text, d2.bevel, d2.shadow, d2.lin, d2.rad, d2.rr
CER, TIT, GRA, CYA = d2.CER, d2.TIT, d2.GRA, d2.CYA
TF_M, TF_SB, TF_B, TF_R = d2.TF_M, d2.TF_SB, d2.TF_B, d2.TF_R
SM = '#3E4E5B'
W, H, S = 1040, 362, 2.0
SET, PLAY = (0.42, 0.38), (0.63, 0.55)
TRAIL = [(0.42 + 0.21 * math.sin(t * 0.25) * (t / 24), 0.38 + 0.17 * math.sin(t * 0.33 + 0.6) * (t / 24)) for t in range(25)]


def plate(c, x, y, w, h, title, sub):
    p = bevel(x, y, w, h, 10)
    shadow(c, p, 2, 4, 0.18)
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#F1F3F4'), col('#E9ECEE')])))
    c.drawPath(p, P(stroke=1, color=col('#A5ACB3')))
    c.drawRRect(rr(x + 14, y + 13, 4, 17, 2), P(color=col(CYA)))
    text(c, title, x + 26, y + 27, TF_B, 14, col(GRA), sp=0.4)
    text(c, sub, x + 16, y + h - 16, TF_M, 9.6, col(GRA, 0.62))


def mount(c, x, y, w, h, r=8):
    f = skia.Path(); f.addRRect(rr(x - 4, y - 4, w + 8, h + 8, r + 3))
    c.drawPath(f, P(shader=lin(0, y - 4, 0, y + h + 4, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    g = skia.Path(); g.addRRect(rr(x, y, w, h, r))
    return g


def badges(c, x, y, w):
    for i, (t, on) in enumerate((('BASE', True), ('EFF', False))):
        bx = x + w - 92 + i * 46
        c.drawRRect(rr(bx, y + 8, 40, 14, 2), P(stroke=0.9, color=col(CYA if on else CER, 0.9 if on else 0.6)))
        text(c, t, bx + 20, y + 18.2, TF_SB, 7.8, col(CYA if on else CER, 0.95 if on else 0.7), align='center', sp=0.6)


def dot(c, x, y, r=4.2):
    c.drawCircle(x, y, r + 5, P(color=col(CYA, 0.18)))
    c.drawCircle(x, y, r + 2, P(color=col(CYA, 0.35)))
    c.drawCircle(x, y, r, P(color=col('#BFFBF7')))


def trail(c, pts, ox, oy, w, h):
    for i in range(1, len(pts)):
        a, b = pts[i - 1], pts[i]
        c.drawLine(ox + a[0] * w, oy + a[1] * h, ox + b[0] * w, oy + b[1] * h, P(stroke=1.6, color=col(CYA, 0.08 + 0.5 * i / len(pts))))


def reticle(c, x, y):
    p = P(stroke=1.3, color=col(CER, 0.9))
    c.drawCircle(x, y, 9, p)
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        c.drawLine(x + dx * 12, y + dy * 12, x + dx * 17, y + dy * 17, p)


def wave(c, x, y, w, h, i, j, nx, ny, lit):
    u, v = i / (nx - 1), j / (ny - 1)
    pth = skia.Path()
    for k in range(41):
        t = k / 40
        ph = t * 2 * math.pi
        saw = (t * 2 % 1) * 2 - 1
        sq = 1 if math.sin(ph * 2) >= 0 else -1
        sn = math.sin(ph * 2)
        base = (1 - u) * sn + u * saw
        val = (1 - v) * base + v * (0.6 * sq + 0.4 * base)
        px, py = x + 4 + t * (w - 8), y + h / 2 - val * (h * 0.32)
        pth.moveTo(px, py) if k == 0 else pth.lineTo(px, py)
    c.drawPath(pth, P(stroke=1.5 if lit else 1.0, color=col(CYA if lit else '#9FB3C2', 1 if lit else 0.55)))


def prop_cells(c, x, y):
    """1 — Carte des ondes : chaque case montre l'onde qu'elle contient ; on voit où l'on va avant d'y aller."""
    w = h = 236
    g = mount(c, x, y, w, h)
    d2.smoke(c, g, (x, y, w, h))
    badges(c, x, y, w)
    text(c, 'ONDES', x + 12, y + 19, TF_SB, 8.5, col(CER, 0.85), sp=1)
    ox, oy, gw, gh, nx, ny = x + 10, y + 30, w - 20, h - 40, 4, 4
    cw, ch = gw / nx, gh / ny
    pi, pj = min(int(PLAY[0] * nx), nx - 1), min(int(PLAY[1] * ny), ny - 1)
    for j in range(ny):
        for i in range(nx):
            lit = (i, j) == (pi, pj)
            cx, cy = ox + i * cw, oy + j * ch
            c.drawRRect(rr(cx + 1.5, cy + 1.5, cw - 3, ch - 3, 3), P(color=col('#4C5D6A' if not lit else '#40626A')))
            if lit:
                c.drawRRect(rr(cx + 1.5, cy + 1.5, cw - 3, ch - 3, 3), P(stroke=1.2, color=col(CYA)))
            wave(c, cx, cy, cw, ch, i, j, nx, ny, lit)
    trail(c, TRAIL, ox, oy, gw, gh)
    reticle(c, ox + SET[0] * gw, oy + SET[1] * gh)
    dot(c, ox + PLAY[0] * gw, oy + PLAY[1] * gh)


def prop_radar(c, x, y):
    """2 — Radar : balayage tournant, écho lumineux et traînée rémanente comme un écran de sonar."""
    w = h = 236
    g = mount(c, x, y, w, h)
    d2.smoke(c, g, (x, y, w, h))
    badges(c, x, y, w)
    text(c, 'RADAR', x + 12, y + 19, TF_SB, 8.5, col(CER, 0.85), sp=1)
    cx, cy, R = x + w / 2, y + h / 2 + 8, 100
    c.save(); c.clipPath(g, skia.ClipOp.kIntersect, True)
    for k in range(1, 5):
        c.drawCircle(cx, cy, R * k / 4, P(stroke=0.8, color=col('#8FB3C2', 0.22)))
    c.drawLine(cx - R, cy, cx + R, cy, P(stroke=0.6, color=col('#8FB3C2', 0.2)))
    c.drawLine(cx, cy - R, cx, cy + R, P(stroke=0.6, color=col('#8FB3C2', 0.2)))
    sw = skia.GradientShader.MakeSweep(cx, cy, [col(CYA, 0.0), col(CYA, 0.0), col(CYA, 0.32)], [0, 0.78, 1])
    c.save(); c.rotate(-40, cx, cy)
    wedge = skia.Path(); wedge.addCircle(cx, cy, R)
    c.drawPath(wedge, P(shader=sw)); c.restore()
    c.restore()
    ox, oy, gw, gh = cx - R * 0.72, cy - R * 0.72, R * 1.44, R * 1.44
    c.drawRect(skia.Rect.MakeXYWH(ox, oy, gw, gh), P(stroke=0.7, color=col(CER, 0.25)))
    trail(c, TRAIL, ox, oy, gw, gh)
    reticle(c, ox + SET[0] * gw, oy + SET[1] * gh)
    dot(c, ox + PLAY[0] * gw, oy + PLAY[1] * gh)


def prop_puck(c, x, y):
    """3 — Palet : un palet de céramique que l'on fait glisser ; un fil élastique le relie au point joué."""
    w = h = 236
    p = skia.Path(); p.addRRect(rr(x - 4, y - 4, w + 8, h + 8, 11))
    c.drawPath(p, P(shader=lin(0, y - 4, 0, y + h + 4, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    s = skia.Path(); s.addRRect(rr(x, y, w, h, 8))
    c.drawPath(s, P(shader=lin(0, y, 0, y + h, [col('#E4E9EC'), col('#D3DADF')])))
    d2.inset(c, s, 0.35, 2.4, 2.0)
    text(c, 'PALET', x + 12, y + 19, TF_SB, 8.5, col(GRA, 0.8), sp=1)
    for i, (t, on) in enumerate((('BASE', True), ('EFF', False))):
        bx = x + w - 92 + i * 46
        c.drawRRect(rr(bx, y + 8, 40, 14, 2), P(stroke=0.9, color=col(GRA, 0.8 if on else 0.35)))
        text(c, t, bx + 20, y + 18.2, TF_SB, 7.8, col(GRA, 0.9 if on else 0.45), align='center', sp=0.6)
    ox, oy, gw, gh = x + 14, y + 32, w - 28, h - 46
    for k in range(5):
        c.drawLine(ox + gw * k / 4, oy, ox + gw * k / 4, oy + gh, P(stroke=0.9, color=col('#FFFFFF', 0.8)))
        c.drawLine(ox + gw * k / 4 - 0.8, oy, ox + gw * k / 4 - 0.8, oy + gh, P(stroke=0.6, color=col(GRA, 0.18)))
        c.drawLine(ox, oy + gh * k / 4, ox + gw, oy + gh * k / 4, P(stroke=0.9, color=col('#FFFFFF', 0.8)))
        c.drawLine(ox, oy + gh * k / 4 - 0.8, ox + gw, oy + gh * k / 4 - 0.8, P(stroke=0.6, color=col(GRA, 0.18)))
    sx, sy = ox + SET[0] * gw, oy + SET[1] * gh
    px, py = ox + PLAY[0] * gw, oy + PLAY[1] * gh
    el = skia.Path(); el.moveTo(sx, sy); el.quadTo((sx + px) / 2, (sy + py) / 2 + 14, px, py)
    c.drawPath(el, P(stroke=1.4, color=col('#0FA9A2', 0.9)))
    c.drawCircle(px, py, 6, P(color=col(CYA, 0.25)))
    c.drawCircle(px, py, 3.6, P(color=col('#0FB8B0')))
    c.drawCircle(sx, sy + 3, 17, P(color=col(GRA, 0.30), blur=3))
    c.drawCircle(sx, sy, 16, P(shader=lin(sx - 16, sy - 16, sx + 8, sy + 16, [col('#C9D1D8'), col(TIT), col('#8794A0')], [0, 0.5, 1])))
    c.drawCircle(sx, sy, 13.5, P(shader=rad(sx - 5, sy - 6, 22, [col('#FFFFFF'), col(CER), col('#C3CCD3')], [0, 0.6, 1])))
    c.drawCircle(sx, sy, 13.5, P(stroke=2.2, color=col(CYA)))
    c.drawCircle(sx, sy, 2.2, P(color=col(GRA, 0.6)))


surf = skia.Surface(int(W * S), int(H * S))
c = surf.getCanvas(); c.scale(S, S)
c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
cards = [('1 — CARTE DES ONDES', 'Chaque case montre son onde.', prop_cells),
         ('2 — RADAR', 'Balayage et écho, comme un sonar.', prop_radar),
         ('3 — PALET', 'Palet à glisser, fil vers le point joué.', prop_puck)]
for k, (t, s, f) in enumerate(cards):
    x = 20 + k * 338
    plate(c, x, 16, 322, 322, t, s)
    f(c, x + 43, 68)
text(c, 'Réticule ou palet : position réglée (glisser).  Point cyan : position jouée, modulation comprise.  BASE / EFF conservés.',
     520, 354, TF_R, 9, col(GRA, 0.6), align='center')
surf.makeImageSnapshot().save(sys.argv[1], skia.kPNG)

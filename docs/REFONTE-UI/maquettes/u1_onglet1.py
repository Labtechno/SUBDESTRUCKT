#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 1 de WAVETABLE (CHOISIR & PARCOURIR, nom
# provisoire), 1440 x 900. Contenu : décisions du propriétaire du 17 décembre 2026 (docs/REFONTE-UI/U1-WAVETABLE-VISION.md).
# Barre du haut et onglets de SOUND DESIGN : image réelle du plugin (capture du 13 décembre), hors de cette maquette.
# Usage : u1_onglet1.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
ROOT = Path(__file__).resolve().parents[3]
DA = ROOT / 'docs/DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
sp2 = importlib.util.spec_from_file_location('poulpe', str(Path(__file__).with_name('u1_poulpe.py')))
pl = importlib.util.module_from_spec(sp2); sp2.loader.exec_module(pl)
octopus = pl.octopus
col, P, text, bevel, shadow, lin, rad, rr = d2.col, d2.P, d2.text, d2.bevel, d2.shadow, d2.lin, d2.rad, d2.rr
CER, TIT, GRA, CYA, VIO = d2.CER, d2.TIT, d2.GRA, d2.CYA, d2.VIO
TF_R, TF_M, TF_SB, TF_B = d2.TF_R, d2.TF_M, d2.TF_SB, d2.TF_B
W, H, S = 1440, 900, 2.0
SM = '#3E4E5B'
NX, NY = 4, 4
SET, PLAY = (0.40, 0.36), (0.62, 0.57)
TRAIL = [(0.62 + 0.18 * math.cos(2.4 + t * 0.12) - 0.18 * math.cos(2.4 + 29 * 0.12), 0.57 + 0.14 * math.sin(2.4 + t * 0.12) - 0.14 * math.sin(2.4 + 29 * 0.12)) for t in range(30)]


# ------------------------------------------------------------------------------------------------ pièces
def plate(c, x, y, w, h, title, sub=None):
    p = skia.Path(); p.addRRect(rr(x, y, w, h, 8))
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#EFF1F2'), col('#EBEEEF')])))
    c.drawPath(p, P(stroke=1, color=col('#A5ACB3')))
    q = skia.Path(); q.addRRect(rr(x + 1.5, y + 1.5, w - 3, h - 3, 7))
    c.drawPath(q, P(stroke=1.2, color=col('#F6F7F8')))
    c.drawRRect(rr(x + 13, y + 12, 4, 18, 2), P(color=col(CYA)))
    tw = text(c, title, x + 25, y + 27, TF_B, 16, col(GRA), sp=0.3)
    if sub:
        text(c, sub, x + 33 + tw, y + 27, TF_M, 10.5, col(GRA, 0.55), sp=0.2)
    c.drawLine(x + 12, y + 40, x + w - 12, y + 40, P(stroke=1, color=col(GRA, 0.16)))
    c.drawLine(x + 12, y + 41, x + w - 12, y + 41, P(stroke=1, color=col('#FFFFFF', 0.9)))


def subcard(c, x, y, w, h, title):
    p = skia.Path(); p.addRRect(rr(x, y, w, h, 6))
    c.drawPath(p, P(color=col('#E6EAEC')))
    c.drawPath(p, P(stroke=1, color=col('#B9C1C7')))
    text(c, title, x + 10, y + 18, TF_B, 11.5, col(GRA), sp=0.3)
    c.drawLine(x + 8, y + 26, x + w - 8, y + 26, P(stroke=1, color=col(GRA, 0.14)))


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


def selector(c, x, y, label, opts, cur, w=128, step=15):
    """Sélecteur rotatif, libellés en colonne (disposition B validée)."""
    text(c, label, x + w / 2, y + 12, TF_SB, 10, col(GRA), align='center', sp=0.4)
    n = len(opts)
    cx, cy, rc = x + 30, y + 50, 15
    rows = [cy + (i - (n - 1) / 2) * step for i in range(n)]
    for i, o in enumerate(opts):
        a = math.degrees(math.asin(max(-0.95, min(0.95, (rows[i] - cy) / 34))))
        r = math.radians(a)
        on = i == cur
        tp = P(stroke=2.4 if on else 1.4, color=col(CYA if on else GRA, 1 if on else 0.45)); tp.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawLine(cx + math.cos(r) * (rc + 3), cy + math.sin(r) * (rc + 3), cx + math.cos(r) * (rc + 8), cy + math.sin(r) * (rc + 8), tp)
        text(c, o, cx + rc + 14, rows[i] + 3.4, TF_B if on else TF_M, 9.4, col(GRA, 1 if on else 0.5), sp=0.3)
        if on:
            ang = a
    cap(c, cx, cy, rc, ang)


def mount(c, x, y, w, h, r=8):
    f = skia.Path(); f.addRRect(rr(x - 4, y - 4, w + 8, h + 8, r + 3))
    c.drawPath(f, P(shader=lin(0, y - 4, 0, y + h + 4, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    c.drawPath(f, P(stroke=0.7, color=col(GRA, 0.45)))
    g = skia.Path(); g.addRRect(rr(x, y, w, h, r))
    d2.smoke(c, g, (x, y, w, h))
    return g


def badge(c, x, y, t, on, w=44, dashed=False):
    p = P(stroke=0.9, color=col(CYA if on else CER, 0.95 if on else 0.6))
    if dashed:
        p.setPathEffect(skia.DashPathEffect.Make([3, 2], 0))
    c.drawRRect(rr(x, y, w, 15, 2), p)
    text(c, t, x + w / 2, y + 11, TF_SB, 8, col(CYA if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)



def moog(c, cx, cy, label, val, v, R=30, nums=None):
    """Bouton façon Moog : jupe noire, corps cannelé, capuchon alu, trait blanc ; graduation 0-10 sur la plaque."""
    a0, sw = 135, 270
    for k in range(11):
        a = math.radians(a0 + sw * k / 10)
        r1, r2 = R + 9, R + (15 if k % 5 == 0 else 12)
        c.drawLine(cx + math.cos(a) * r1, cy + math.sin(a) * r1, cx + math.cos(a) * r2, cy + math.sin(a) * r2,
                   P(stroke=1.4 if k % 5 == 0 else 1, color=col(GRA, 0.75 if k % 5 == 0 else 0.45)))
        lab = (str(k) if k % 2 == 0 else None) if nums is None else nums.get(k)
        if lab:
            text(c, lab, cx + math.cos(a) * (R + 23), cy + math.sin(a) * (R + 23) + 3, TF_SB, 8, col(GRA, 0.6), align='center')
    c.drawCircle(cx, cy + 4, R + 6, P(color=col('#000000', 0.35), blur=4))
    c.drawCircle(cx, cy, R + 6, P(shader=lin(cx, cy - R, cx, cy + R, [col('#3A4046'), col('#16191C')])))
    c.drawCircle(cx, cy, R + 6, P(stroke=0.8, color=col('#000000', 0.6)))
    fl = skia.Path()
    for k in range(361):
        t = math.radians(k)
        r = R - 1.6 * (0.5 + 0.5 * math.cos(24 * t))
        x, y = cx + math.cos(t) * r, cy + math.sin(t) * r
        fl.moveTo(x, y) if k == 0 else fl.lineTo(x, y)
    fl.close()
    c.drawPath(fl, P(shader=lin(cx - R, cy - R, cx + R, cy + R, [col('#4A5157'), col('#24282C'), col('#0F1113')], [0, 0.45, 1])))
    for k in range(24):
        t = math.radians(k * 15 + 7.5)
        lit = 0.10 + 0.22 * max(0, -math.sin(t + 0.8))
        c.drawLine(cx + math.cos(t) * R * 0.66, cy + math.sin(t) * R * 0.66, cx + math.cos(t) * (R - 2), cy + math.sin(t) * (R - 2),
                   P(stroke=1, color=col('#FFFFFF', lit)))
    rc = R * 0.60
    c.drawCircle(cx, cy, rc + 1.2, P(color=col('#0B0D0F')))
    c.drawCircle(cx, cy, rc, P(shader=skia.GradientShader.MakeSweep(cx, cy,
                 [col('#E9EDF0'), col('#9AA3AA'), col('#F4F6F7'), col('#8D969E'), col('#E9EDF0'), col('#A3ACB3'), col('#E9EDF0')])))
    c.drawCircle(cx, cy, rc, P(shader=rad(cx - rc * 0.3, cy - rc * 0.4, rc * 1.6, [col('#FFFFFF', 0.35), col('#FFFFFF', 0)])))
    c.drawCircle(cx, cy, rc, P(stroke=0.7, color=col('#000000', 0.5)))
    a = math.radians(a0 + sw * v)
    ip = P(stroke=2.6, color=col('#FFFFFF')); ip.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(cx + math.cos(a) * (R + 0.5), cy + math.sin(a) * (R + 0.5), cx + math.cos(a) * (R + 5), cy + math.sin(a) * (R + 5), ip)
    c.drawLine(cx + math.cos(a) * (rc * 0.35), cy + math.sin(a) * (rc * 0.35), cx + math.cos(a) * (rc - 2), cy + math.sin(a) * (rc - 2),
               P(stroke=2, color=col('#1B1F23')))
    text(c, label, cx, cy + R + 32, TF_B, 12, col(GRA), align='center')
    c.drawRRect(rr(cx - 26, cy + R + 38, 52, 18, 3), P(color=col('#F7F8F9')))
    c.drawRRect(rr(cx - 26, cy + R + 38, 52, 18, 3), P(stroke=0.8, color=col('#A5ACB3')))
    text(c, val, cx, cy + R + 51, TF_SB, 11, col(GRA), align='center')

# ------------------------------------------------------------------------------------------------ carte des ondes
def wave(c, x, y, w, h, i, j, lit):
    u, v = i / (NX - 1), j / (NY - 1)
    pth = skia.Path()
    for k in range(61):
        t = k / 60
        sn = math.sin(t * 4 * math.pi)
        saw = (t * 2 % 1) * 2 - 1
        sq = 1 if sn >= 0 else -1
        base = (1 - u) * sn + u * saw
        val = (1 - v) * base + v * (0.6 * sq + 0.4 * base)
        px, py = x + 8 + t * (w - 16), y + h / 2 - val * h * 0.30
        pth.moveTo(px, py) if k == 0 else pth.lineTo(px, py)
    c.drawPath(pth, P(stroke=2.0 if lit else 1.2, color=col(CYA if lit else '#9FB3C2', 1 if lit else 0.55)))


def edge_marker(c, x, y, kind, vertical=False):
    p = P(stroke=1.6, color=col(CYA)); p.setStrokeCap(skia.Paint.kRound_Cap)
    c.save(); c.translate(x, y)
    if vertical:
        c.rotate(90)
    if kind == 'clamp':
        c.drawLine(0, -7, 0, 7, p); c.drawLine(3, -7, 3, 7, P(stroke=1, color=col(CYA, 0.5)))
    elif kind == 'wrap':
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(-6, -6, 12, 12), 200, 290); c.drawPath(a, p)
        c.drawLine(-5.5, -3, -6.5, 1.5, p)
    else:
        q = skia.Path(); q.moveTo(-6, 5); q.quadTo(0, -9, 6, 5); c.drawPath(q, p)
        c.drawLine(6, 5, 7.5, 0.5, p); c.drawLine(-6, 5, -7.5, 0.5, p)
    c.restore()


def wave_map(c, x, y, w, h):
    g = mount(c, x, y, w, h)
    text(c, 'CARTE DES ONDES', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    badge(c, x + w - 196, y + 9, 'TRACER', False, 54, dashed=True)
    badge(c, x + w - 136, y + 9, 'BASE', True)
    badge(c, x + w - 86, y + 9, 'EFF', False)
    text(c, '·  TABLE 4 × 4', x + 146, y + 20, TF_SB, 9, col(CER, 0.6), sp=0.8)
    ox, oy, gw, gh = x + 14, y + 36, w - 28, h - 50
    cw, ch = gw / NX, gh / NY
    pi, pj = min(int(PLAY[0] * NX), NX - 1), min(int(PLAY[1] * NY), NY - 1)
    for j in range(NY):
        for i in range(NX):
            lit = (i, j) == (pi, pj)
            cx, cy = ox + i * cw, oy + j * ch
            c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), P(color=col('#40626A' if lit else '#4A5B68')))
            if lit:
                c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), P(stroke=1.4, color=col(CYA)))
            wave(c, cx, cy, cw, ch, i, j, lit)
    for k in range(1, len(TRAIL)):
        a, b = TRAIL[k - 1], TRAIL[k]
        c.drawLine(ox + a[0] * gw, oy + a[1] * gh, ox + b[0] * gw, oy + b[1] * gh, P(stroke=2.0, color=col(CYA, 0.05 + 0.55 * k / len(TRAIL))))
    sx, sy = ox + SET[0] * gw, oy + SET[1] * gh
    octopus(c, sx, sy, 58, 'ligne')
    px, py = ox + PLAY[0] * gw, oy + PLAY[1] * gh
    c.drawCircle(px, py, 11, P(color=col(CYA, 0.16)))
    c.drawCircle(px, py, 7, P(color=col(CYA, 0.35)))
    c.drawCircle(px, py, 4.6, P(color=col('#BFFBF7')))
    # flèches X (dessous) et Y (gauche), avec repères de bord
    ax = y + h + 16
    c.drawLine(x + 10, ax, x + w - 18, ax, P(stroke=1.6, color=col('#11B9B1')))
    tri = skia.Path(); tri.moveTo(x + w - 18, ax - 4); tri.lineTo(x + w - 10, ax); tri.lineTo(x + w - 18, ax + 4); tri.close()
    c.drawPath(tri, P(color=col('#11B9B1')))
    edge_marker(c, x + 2, ax, 'mirror'); edge_marker(c, x + w + 4, ax, 'mirror')
    text(c, 'X', x + w / 2, ax + 16, TF_B, 11, col('#0E9C95'), align='center')
    ay = x - 16
    c.drawLine(ay, y + 10, ay, y + h - 18, P(stroke=1.6, color=col('#11B9B1')))
    tri = skia.Path(); tri.moveTo(ay - 4, y + h - 18); tri.lineTo(ay, y + h - 10); tri.lineTo(ay + 4, y + h - 18); tri.close()
    c.drawPath(tri, P(color=col('#11B9B1')))
    edge_marker(c, ay, y + 2, 'clamp', True); edge_marker(c, ay, y + h + 4, 'clamp', True)
    text(c, 'Y', ay - 12, y + h / 2 + 4, TF_B, 11, col('#0E9C95'), align='center')


# ------------------------------------------------------------------------------------------------ écran des harmoniques
NH = 16
MAG = [(1.0 / h) * (1.0 if h % 2 else 0.55) for h in range(1, NH + 1)]


def wv(t):
    return sum(MAG[h - 1] * math.sin(2 * math.pi * h * t) for h in range(1, NH + 1))


PEAK = max(abs(wv(k / 400)) for k in range(400))


def harmonics(c, x, y, w, h):
    mount(c, x, y, w, h)
    text(c, 'WAVE › HARMONICS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(CYA, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(CYA if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(CYA if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    pth = skia.Path()
    for k in range(int(gw) + 1):
        t = k / gw * 2.0
        px, py = ox + k, oy + gh / 2 - wv(t) / PEAK * gh * 0.42
        pth.moveTo(px, py) if k == 0 else pth.lineTo(px, py)
    c.drawPath(pth, P(stroke=6, color=col(CYA, 0.13)))
    c.drawPath(pth, P(stroke=2.4, color=col(CYA)))


# ------------------------------------------------------------------------------------------------ page
def page_base(active, names=None, capture='1440x900-sound-design-0.png'):
    """Fond, barre du haut (capture réelle de la page) et troisième niveau d'onglets ; active : 0, 1 ou 2."""
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    top = skia.Image.open(str(DA / 'retour-menus-2026-12-13' / capture))
    c.drawImageRect(top, skia.Rect.MakeXYWH(0, 0, 1440, 116), skia.Rect.MakeXYWH(0, 0, 1440, 116), skia.SamplingOptions(skia.FilterMode.kLinear))

    # troisième niveau d'onglets (nouveau)
    names = names or ['CHOISIR & PARCOURIR', 'TRANSFORMER', 'ACCORDER & DOSER']
    slot = skia.Path(); slot.addRRect(rr(10, 121, 1420, 30, 5))
    c.drawPath(slot, P(color=col('#CDD4D9')))
    d2.inset(c, slot, 0.30, 1.6, 1.2)
    seg = 1420 / 3
    for i, n in enumerate(names):
        sx = 10 + i * seg
        if i == active:
            c.drawRRect(rr(sx + 3, 123, seg - 6, 26, 4), P(color=col(SM)))
            c.drawRRect(rr(sx + 14, 145, seg - 28, 2.5, 1.2), P(color=col(VIO)))
            text(c, n, sx + seg / 2, 141, TF_B, 12, col('#FFFFFF'), align='center', sp=0.6)
        else:
            text(c, n, sx + seg / 2, 141, TF_SB, 12, col(GRA, 0.8), align='center', sp=0.6)
    return surf, c


def main(out):
    surf, c = page_base(0)
    # panneau gauche : table et carte des ondes
    plate(c, 10, 158, 700, 734, 'TABLE', 'choisir la table, se placer dedans')
    d2.field(c, 46, 210, 628, 34, 'Metal Spectra', '7 / 30', CYA)
    wave_map(c, 80, 262, 594, 534)

    # panneau droit : onde, axes, lecture
    plate(c, 716, 158, 714, 734, 'ONDE', 'ce que l’on entend à cette position')
    harmonics(c, 734, 210, 678, 296)
    subcard(c, 730, 524, 342, 196, 'AXE X')
    moog(c, 790, 620, 'X', '0.40', 0.40)
    selector(c, 846, 574, 'BOUND', ['CLAMP', 'WRAP', 'MIRROR'], 2)
    selector(c, 950, 574, 'MORPH', ['LINEAR', 'STEPPED', 'SPECTRAL'], 0)
    subcard(c, 1080, 524, 336, 196, 'AXE Y')
    moog(c, 1140, 620, 'Y', '0.36', 0.36)
    selector(c, 1194, 574, 'BOUND', ['CLAMP', 'WRAP', 'MIRROR'], 0)
    selector(c, 1298, 574, 'MORPH', ['LINEAR', 'STEPPED', 'SPECTRAL'], 2)
    subcard(c, 730, 730, 686, 92, 'LECTURE DE LA TABLE')
    selector(c, 960, 738, 'INTERP', ['LINEAR', 'CUBIC'], 1)
    selector(c, 1110, 738, 'RENDER', ['CLEAN', 'RAW'], 0)
    text(c, 'TRACER (pointillé) : trajectoire dessinée, nouvelle modulation — chantier moteur à autoriser à part.', 730, 842, TF_M, 10, col(GRA, 0.62))
    text(c, 'Clic sur une case : X et Y vont à cette onde.  Traînée : chemin de la modulation.  Repères au bout des flèches : réglage BOUND.', 730, 858, TF_M, 10, col(GRA, 0.62))
    text(c, 'Maquette U1 · onglet 1 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 878, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

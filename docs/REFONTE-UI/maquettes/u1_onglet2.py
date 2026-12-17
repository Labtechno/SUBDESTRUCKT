#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 2 de WAVETABLE (TRANSFORMER), 1440 x 900, dans la
# logique de l'onglet 1 validé (demande du propriétaire du 17 décembre 2026 vers 23 h 25). Pièces communes : u1_onglet1.py.
# Exemple : Z 0.55 ; A Harmonic Tilt (étape spectrale), DEPTH 0.80, LINEAR, SHAPE -0.30 ; B Harmonic Fold (étape forme),
# DEPTH 0.60, S-CURVE, SHAPE sans effet pour ce type ; ORDER sans effet (A et B dans deux étapes différentes).
# Contenu et règles de pertinence : ui/SoundDesignV2.cpp, ui/ZOrderDisplay.h, source/core/RandomContext.cpp (lecture seule).
# Usage : u1_onglet2.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
spec = importlib.util.spec_from_file_location('onglet1', str(Path(__file__).with_name('u1_onglet1.py')))
o1 = importlib.util.module_from_spec(spec); spec.loader.exec_module(o1)
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, TIT, GRA, CYA = o1.CER, o1.TIT, o1.GRA, o1.CYA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FLOW = '#11B9B1'


def zcurve(k, x):
    """Courbes de réponse à Z, recopiées du moteur (zCurve) pour le dessin : LINEAR, EXPONENTIAL, LOGARITHMIC, S-CURVE."""
    return (x, x * x, 1 - (1 - x) ** 2, x * x * (3 - 2 * x))[k]


Z = 0.55
A = dict(letter='A', name='HARMONIC TILT', type='Harmonic Tilt', stage='SPECTRAL', depth=0.80, curve=0, shape=-0.30, uses_shape=True)
B = dict(letter='B', name='HARMONIC FOLD', type='Harmonic Fold', stage='FORME', depth=0.60, curve=3, shape=0.0, uses_shape=False)
for s in (A, B):
    s['dose'] = s['depth'] * zcurve(s['curve'], Z)


# ------------------------------------------------------------------------------------------------ ondes d'exemple
def synth(mag, t):
    return sum(m * math.sin(2 * math.pi * h * t) for h, m in enumerate(mag, 1))


def normalised(f):
    pk = max(abs(f(k / 800)) for k in range(800))
    return lambda t: f(t) / pk


MAG1 = [m if h == 1 else m * h ** (-1.6 * A['dose']) for h, m in enumerate(o1.MAG, 1)]  # A : harmoniques aiguës baissées
W0 = normalised(lambda t: synth(o1.MAG, t))      # départ : même onde que l'écran de l'onglet 1
W1 = normalised(lambda t: synth(MAG1, t))        # après l'étape spectrale
GAIN = 1 + 2.6 * B['dose']
W4 = lambda t: (2 / math.pi) * math.asin(max(-1.0, min(1.0, math.sin(math.pi / 2 * GAIN * W1(t)))))  # B : pliage


def trace(c, f, x, y, w, h, amp, color, width, alpha=1.0, cycles=2.0):
    n = int(w)
    p = skia.Path()
    for k in range(n + 1):
        px, py = x + k / n * w, y + h / 2 - f(k / n * cycles) * h * amp
        p.moveTo(px, py) if k == 0 else p.lineTo(px, py)
    c.drawPath(p, P(stroke=width, color=col(color, alpha)))


# ------------------------------------------------------------------------------------------------ pièces
def letter(c, x, y, s, r=9.5):
    c.drawCircle(x, y, r, P(color=col(CYA)))
    text(c, s, x, y + 4.2, TF_B, 12, col('#12333A'), align='center')


def chip(c, x, y, w, h, s):
    """Étiquette d'une transformation : lettre, type, jauge de la dose actuelle (DEPTH × courbe de Z)."""
    c.drawRRect(rr(x, y, w, h, 5), P(color=col('#2F434D', 0.92)))
    c.drawRRect(rr(x, y, w, h, 5), P(stroke=1.2, color=col(CYA)))
    letter(c, x + 18, y + h / 2, s['letter'])
    text(c, s['name'], x + 34, y + h / 2 - 2, TF_SB, 9.2, col('#FFFFFF'), sp=0.5)
    bx, by, bw = x + 34, y + h / 2 + 7, w - 46
    c.drawRRect(rr(bx, by, bw, 3.4, 1.7), P(color=col('#FFFFFF', 0.16)))
    c.drawRRect(rr(bx, by, bw * s['dose'], 3.4, 1.7), P(color=col(CYA)))


def dotted_box(c, x, y, w, h):
    p = P(stroke=1.0, color=col(GRA, 0.45))
    p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
    c.drawRRect(rr(x, y, w, h, 5), p)


def selector_off(c, x, y, label, opts, cur, w=128, step=15):
    """Sélecteur rotatif sans effet ici : libellés éteints, capuchon gris de la DA, cadre en pointillé."""
    text(c, label, x + w / 2, y + 12, TF_SB, 10, col(GRA, 0.45), align='center', sp=0.4)
    n = len(opts)
    cx, cy, rc = x + 30, y + 50, 15
    rows = [cy + (i - (n - 1) / 2) * step for i in range(n)]
    for i, o in enumerate(opts):
        a = math.degrees(math.asin(max(-0.95, min(0.95, (rows[i] - cy) / 34))))
        r = math.radians(a)
        tp = P(stroke=1.4, color=col(GRA, 0.30)); tp.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawLine(cx + math.cos(r) * (rc + 3), cy + math.sin(r) * (rc + 3), cx + math.cos(r) * (rc + 8), cy + math.sin(r) * (rc + 8), tp)
        text(c, o, cx + rc + 14, rows[i] + 3.4, TF_M, 9.4, col(GRA, 0.35), sp=0.3)
        if i == cur:
            ang = a
    c.drawCircle(cx, cy, rc, P(shader=lin(cx - rc, cy - rc, cx + rc * 0.4, cy + rc, [col('#C9D1D8'), col(TIT), col('#8794A0')], [0, 0.5, 1])))
    ri = rc - 1.6
    c.drawCircle(cx, cy, ri, P(shader=lin(0, cy - ri, 0, cy + ri, [col('#6A7B89'), col('#55656F')])))
    c.drawCircle(cx, cy, rc, P(stroke=0.6, color=col(GRA, 0.45)))
    a = math.radians(ang)
    p = P(stroke=2.0, color=col(CER, 0.8)); p.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(cx + math.cos(a) * 2.5, cy + math.sin(a) * 2.5, cx + math.cos(a) * (ri - 1.2), cy + math.sin(a) * (ri - 1.2), p)
    if n <= 3:
        dotted_box(c, x + 4, y + 22, w - 10, 56)
    else:
        half = (n - 1) / 2 * step + 8
        dotted_box(c, x + 4, cy - half, w - 10, 2 * half)


def mini_curve(c, x, y, w, h, k, z):
    """Petit graphe : effet de Z selon CURVE ; le point marque Z actuel."""
    c.drawRRect(rr(x, y, w, h, 4), P(color=col('#DCE2E6')))
    c.drawRRect(rr(x, y, w, h, 4), P(stroke=0.8, color=col('#B9C1C7')))
    px, py, pw, ph = x + 7, y + 6, w - 14, h - 12
    c.drawLine(px, py + ph, px + pw, py + ph, P(stroke=0.7, color=col(GRA, 0.28)))
    c.drawLine(px, py, px, py + ph, P(stroke=0.7, color=col(GRA, 0.28)))
    p = skia.Path()
    for i in range(41):
        t = i / 40
        q = (px + t * pw, py + ph - zcurve(k, t) * ph)
        p.moveTo(*q) if i == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=1.7, color=col('#0E9C95')))
    dx, dy = px + z * pw, py + ph - zcurve(k, z) * ph
    g = P(stroke=0.8, color=col(GRA, 0.35)); g.setPathEffect(skia.DashPathEffect.Make([2, 2], 0))
    c.drawLine(dx, dy, dx, py + ph, g)
    c.drawCircle(dx, dy, 3.4, P(color=col(CYA)))
    c.drawCircle(dx, dy, 3.4, P(stroke=0.8, color=col('#FFFFFF')))


def type_field(c, x, y, w, h, s):
    d2.field(c, x, y, w, h, '', s['stage'], CYA)
    letter(c, x + 22, y + h / 2, s['letter'], 9)
    text(c, s['type'], x + 38, y + h / 2 + d2.cap_h(TF_SB, 11) / 2, TF_SB, 11, col(GRA), sp=0.3)


# ------------------------------------------------------------------------------------------------ chaîne de Z
STAGES = [
    ('DÉPART', 'l’onde à la position X, Y', None, W0, None),
    ('SPECTRAL', 'agit sur les harmoniques', A, W1, W0),
    ('PHASE', 'agit sur la phase de l’onde', ('Phase Warp', 'Spectral Mutation'), W1, None),
    ('LECTURE', 'INTERP et RENDER (onglet 1)', None, W1, None),
    ('FORME', 'agit sur la forme (pliage)', B, W4, W1),
]


def chain_map(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'CHAÎNE DE Z', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, '·  ORDRE RÉEL DU MOTEUR', x + 100, y + 20, TF_SB, 9, col(CER, 0.6), sp=0.8)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    n, gap, top = len(STAGES), 14, y + 40
    rh = (h - 40 - 14 - gap * (n - 1)) / n
    fx = x + 26
    centres = [top + i * (rh + gap) + rh / 2 for i in range(n)]
    for i in range(n - 1):  # le signal descend d'une étape à la suivante
        y0, y1 = centres[i] + 8, centres[i + 1] - 8
        c.drawLine(fx, y0, fx, y1 - 5, P(stroke=1.6, color=col(FLOW)))
        tri = skia.Path(); tri.moveTo(fx - 4, y1 - 7); tri.lineTo(fx, y1 - 1); tri.lineTo(fx + 4, y1 - 7); tri.close()
        c.drawPath(tri, P(color=col(FLOW)))
    for i, (name, desc, slot, wave, ghost) in enumerate(STAGES):
        ry, rx, rw = top + i * (rh + gap), x + 46, w - 60
        lit = isinstance(slot, dict)
        c.drawRRect(rr(rx, ry, rw, rh, 5), P(color=col('#40626A' if lit else '#4A5B68')))
        if lit:
            c.drawRRect(rr(rx, ry, rw, rh, 5), P(stroke=1.4, color=col(CYA)))
            c.drawCircle(fx, centres[i], 10, P(color=col(CYA, 0.18)))
            c.drawCircle(fx, centres[i], 5.5, P(color=col(CYA)))
        else:
            c.drawCircle(fx, centres[i], 4.5, P(stroke=1.4, color=col(CER, 0.6)))
        text(c, name, rx + 16, centres[i] - 3, TF_B, 12.5, col('#FFFFFF' if lit else CER, 1 if lit else 0.85), sp=0.8)
        text(c, desc, rx + 16, centres[i] + 15, TF_M, 9.5, col(CER, 0.62), sp=0.2)
        wx, wy, ww, wh = rx + 176, ry + 12, 220, rh - 24
        c.drawLine(wx, wy + wh / 2, wx + ww, wy + wh / 2, P(stroke=0.6, color=col('#8FB3C2', 0.22)))
        if lit:
            trace(c, ghost, wx, wy, ww, wh, 0.42, CER, 1.2, 0.30)
            trace(c, wave, wx, wy, ww, wh, 0.42, CYA, 2.0)
        elif i == 0:
            trace(c, wave, wx, wy, ww, wh, 0.42, '#C9D6DE', 1.5, 0.85)
        else:
            trace(c, wave, wx, wy, ww, wh, 0.42, '#9FB3C2', 1.2, 0.55)
        cx0, cw = rx + 412, 146
        if lit:
            chip(c, cx0, centres[i] - 21, cw, 42, slot)
        elif slot:  # étape libre : types possibles, en pointillé
            p = P(stroke=1.0, color=col(CER, 0.45)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
            c.drawRRect(rr(cx0, centres[i] - 21, cw, 42, 5), p)
            text(c, slot[0], cx0 + cw / 2, centres[i] - 3, TF_M, 8.6, col(CER, 0.55), align='center', sp=0.3)
            text(c, slot[1], cx0 + cw / 2, centres[i] + 11, TF_M, 8.6, col(CER, 0.55), align='center', sp=0.3)


# ------------------------------------------------------------------------------------------------ écran du résultat
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'WAVE › HARMONICS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(CYA, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(CYA if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(CYA if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('AVANT Z', CER, 0.55), ('APRÈS Z', CYA, 1.0))):
        lx = x + 470 + k * 74
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.5)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    trace(c, W0, ox, oy, gw, gh, 0.42, CER, 1.6, 0.35)
    trace(c, W4, ox, oy, gw, gh, 0.42, CYA, 6.0, 0.13)
    trace(c, W4, ox, oy, gw, gh, 0.42, CYA, 2.4)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(1)

    # panneau gauche : choisir A et B, voir où elles agissent
    o1.plate(c, 10, 158, 700, 734, 'TRANSFORMATIONS', 'choisir A et B, voir où elles agissent')
    type_field(c, 46, 210, 306, 34, A)
    type_field(c, 368, 210, 306, 34, B)
    chain_map(c, 46, 262, 628, 612)

    # panneau droit : le résultat, le dosage par Z, l'ordre et la préservation
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que l’on entend après Z')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 212, 'DOSAGE PAR Z')
    o1.moog(c, 800, 635, 'Z', f'{Z:.2f}', Z)
    ya, yb = 591, 679
    fp = P(stroke=2.0, color=col(FLOW)); fp.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(862, 635, 874, 635, fp)
    c.drawLine(874, ya, 874, yb, fp)
    for yy in (ya, yb):
        c.drawLine(874, yy, 880, yy, fp)
        tri = skia.Path(); tri.moveTo(879, yy - 4); tri.lineTo(885, yy); tri.lineTo(879, yy + 4); tri.close()
        c.drawPath(tri, P(color=col(FLOW)))
    for s, yc in ((A, ya), (B, yb)):
        chip(c, 888, yc - 20, 126, 40, s)
        d2.nexus(c, 1022, yc - 37, 'DEPTH', f"{s['depth']:.2f}", s['depth'], CYA)
        o1.selector(c, 1094, yc - 46, 'CURVE', ['LINEAR', 'EXPONENTIAL', 'LOGARITHMIC', 'S-CURVE'], s['curve'])
        mini_curve(c, 1234, yc - 22, 58, 44, s['curve'], Z)
        if s['uses_shape']:
            d2.nexus(c, 1306, yc - 37, 'SHAPE', f"{s['shape']:+.2f}", (s['shape'] + 1) / 2, CYA, bipolar=True)
        else:
            d2.nexus(c, 1306, yc - 37, 'SHAPE', '', 0.5, CYA, state='inactive', bipolar=True)
            dotted_box(c, 1304, yc - 39, 68, 78)
    o1.subcard(c, 730, 738, 686, 88, 'ORDRE ET PRÉSERVATION')
    selector_off(c, 930, 746, 'ORDER', ['A > B', 'B > A'], 0)
    o1.selector(c, 1070, 746, 'KEEP F0', ['OFF', 'ON'], 1)
    o1.selector(c, 1210, 746, 'GAIN CMP', ['OFF', 'ON'], 1)
    note = lambda t, y: text(c, t, 730, y, TF_M, 10, col(GRA, 0.62))
    note('Chaîne : l’onde étape par étape, dans l’ordre réel du moteur ; A et B se placent dans l’étape de leur TYPE.', 842)
    note('Jauge : dose actuelle de A ou de B.  Petit graphe : effet de Z selon CURVE (point : Z actuel).', 856)
    note('Pointillé : sans effet ici (ORDER : seulement si A et B sont dans la même étape ; SHAPE : selon le TYPE).', 870)
    text(c, 'Maquette U1 · onglet 2 · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

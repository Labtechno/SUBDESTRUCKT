#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de la page MATRIX, 1440 x 900, « MATRIX : proposez »
# (18 décembre 2026), dans la logique des pages validées (à gauche les choix et une grande carte, à droite l'écran et les
# réglages). Faits lus en lecture seule :
#   source/core/ModMatrix.h et .cpp : 64 liaisons au plus ; une liaison = SOURCE, DESTINATION, AMOUNT (-100 à +100 %),
#   CURVE (Linear, Exponential, Logarithmic, S-Curve, Stepped, Fold, Custom de 2 à 8 points), MODE (Unipolar / Bipolar :
#   polarité et décalage), VIA (source) et sa part, SMOOTH (0 à 1000 ms), RATE (Control / Audio, 16 liaisons Audio au
#   plus), ON, LOCK (Randomize / Mutate) ; liaison gardée inactive, avec sa raison, si la destination refuse le rythme
#   Audio ; suiveurs et Y2 : destination en aval du son écouté, sinon refusée ;
#   ui/MatrixPage.cpp : filtres ALL / ACTIVE / INACTIVE / MODULATED, recherche « Filter source / dest... », CARTES /
#   TABLE, + Add link, colonnes ON, SOURCE, AMOUNT, DESTINATION, MODE, CURVE, VIA ; réseau des 37 sources ; couleurs des
#   familles de sources : ui/Components.cpp (modSourceColour).
# Exemple : les liaisons des onglets MODULATION (ENV 1 → FM OP2>OP1, LFO1 → WT X, CHAOS → FLT WT CUTOFF, FOLLOWER FM →
# FLT GLOBAL CUTOFF), plus VELOCITY → FLT WT CUTOFF et MACRO 1 → ENV 1 ATTACK en Audio (inactive). CHAOS choisi.
# Usage : u1_matrix.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


m1 = load('mod1', 'u1_mod1.py')
m3 = load('mod3', 'u1_mod3.py')
o1, o2, d2 = m1.o1, m1.o2, m1.d2
MODC = m1.MODC
o1.CYA = MODC
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

FAM = {'MIDI': '#B8C4D6', 'ENV': '#9FD0FF', 'LFO': '#7FA9E8', 'HASARD': '#5B7FD0', 'MACRO': '#C6B4FF',
       'SUIVEURS': '#86C5E0', 'Y2': '#B0A0E8', 'TENSOR': '#7FA9E8'}         # couleurs du produit (modSourceColour)
SRC = [('MIDI', ['VELOCITY', 'NOTE', 'BEND', 'MOD WHEEL']), ('MIDI', ['BREATH', 'EXPRESSION', 'PRESSURE', 'SUSTAIN']),
       ('ENV', ['AMP', '1', '2', '3', '4']), ('LFO', ['1', '2', '3', '4']), ('HASARD', ['HOLD', 'SMOOTH', 'CHAOS']),
       ('MACRO', ['1', '2', '3', '4']), ('SUIVEURS', ['WT', 'FM', 'GLOBAL']), ('Y2', ['WT1', 'WT2', 'FM1', 'FM2', 'GL1', 'GL2']),
       ('TENSOR', ['A', 'B', 'C', 'D'])]
DST = [('WT', '#00D9CF', ['X']), ('FM', '#F2A05E', ['OP2>OP1']), ('CROSS', '#B095FF', []), ('DST', '#F2B33D', []),
       ('FLT', '#5AA9FF', ['WT CUTOFF', 'GL CUTOFF']), ('ENV/LFO', '#7FA9E8', ['ENV 1 ATK']), ('OUT', '#A2AFBA', [])]
# n°, (famille, prise) de la source, nom, (famille, prise) de la destination, nom, AMOUNT, MODE, CURVE, VIA, active
LINKS = [
    (1, ('MIDI', 'VELOCITY'), 'VELOCITY', ('FLT', 'WT CUTOFF'), 'FLT WT CUTOFF', 0.30, 'UNIPOLAR', 'LINEAR', None, True),
    (2, ('LFO', '1'), 'LFO1', ('WT', 'X'), 'WT X', 0.35, 'BIPOLAR', 'LINEAR', 'MOD WHEEL · 100 %', True),
    (3, ('ENV', '1'), 'ENV 1', ('FM', 'OP2>OP1'), 'FM OP2>OP1', 0.60, 'UNIPOLAR', 'EXPONENTIAL', None, True),
    (4, ('HASARD', 'CHAOS'), 'CHAOS', ('FLT', 'WT CUTOFF'), 'FLT WT CUTOFF', 0.25, 'BIPOLAR', 'LINEAR', None, True),
    (5, ('SUIVEURS', 'FM'), 'FOLLOWER FM', ('FLT', 'GL CUTOFF'), 'FLT GLOBAL CUTOFF', -0.40, 'UNIPOLAR', 'S-CURVE', None, True),
    (6, ('MACRO', '1'), 'MACRO 1', ('ENV/LFO', 'ENV 1 ATK'), 'ENV 1 ATTACK', 0.50, 'UNIPOLAR', 'LINEAR', None, False),
]
SEL = 4
CURVES = ['LINEAR', 'EXPONENTIAL', 'LOGARITHMIC', 'S-CURVE', 'STEPPED', 'FOLD', 'CUSTOM']
CUSTOM = [(0.0, 0.0), (0.25, 0.55), (0.5, 0.35), (0.8, 0.9), (1.0, 1.0)]


def curve(name, x):
    if name == 'EXPONENTIAL': return x * x
    if name == 'LOGARITHMIC': return 1 - (1 - x) ** 2
    if name == 'S-CURVE': return x * x * (3 - 2 * x)
    if name == 'STEPPED': return math.floor(x * 8) / 8
    if name == 'FOLD': return 2 * x if x <= 0.5 else 2 - 2 * x
    if name == 'CUSTOM':
        for (x0, y0), (x1, y1) in zip(CUSTOM, CUSTOM[1:]):
            if x <= x1:
                return y0 + (x - x0) / (x1 - x0) * (y1 - y0)
        return 1.0
    return x


pct = lambda v: f'{v * 100:+.0f} %'.replace('-', '−')
fam_of = lambda link: FAM[link[1][0]]


# ------------------------------------------------------------------------------------------------ base et barre d'outils
def base():
    surf = skia.Surface(int(o1.W * o1.S), int(o1.H * o1.S))
    c = surf.getCanvas(); c.scale(o1.S, o1.S)
    c.drawRect(skia.Rect.MakeWH(o1.W, o1.H), P(color=col('#D7DDE1')))
    top = skia.Image.open(str(o1.DA / 'retour-menus-2026-12-13' / '1440x900-sound-design-5.png'))
    c.drawImageRect(top, skia.Rect.MakeXYWH(0, 0, 1440, 116), skia.Rect.MakeXYWH(0, 0, 1440, 116), skia.SamplingOptions(skia.FilterMode.kLinear))
    slot = skia.Path(); slot.addRRect(rr(10, 121, 1420, 30, 5))
    c.drawPath(slot, P(color=col('#CDD4D9')))
    d2.inset(c, slot, 0.30, 1.6, 1.2)
    for i, n in enumerate(['ALL', 'ACTIVE', 'INACTIVE', 'MODULATED']):
        sx = 14 + i * 112
        if i == 0:
            c.drawRRect(rr(sx, 124, 106, 24, 4), P(color=col(o1.SM)))
            c.drawRRect(rr(sx + 12, 144, 82, 2.5, 1.2), P(color=col(o1.VIO)))
            text(c, n, sx + 53, 140.5, TF_B, 11, col('#FFFFFF'), align='center', sp=0.6)
        else:
            text(c, n, sx + 53, 140.5, TF_SB, 11, col(GRA, 0.8), align='center', sp=0.6)
    sp = skia.Path(); sp.addRRect(rr(476, 125, 430, 22, 4))
    c.drawPath(sp, P(color=col('#F5F7F9')))
    d2.inset(c, sp, 0.28, 1.4, 1.2)
    c.drawCircle(490, 135, 4.2, P(stroke=1.3, color=col(GRA, 0.55)))
    c.drawLine(493, 138, 497, 142, P(stroke=1.4, color=col(GRA, 0.55)))
    text(c, 'Filter source / dest...', 504, 140, TF_M, 10.5, col(GRA, 0.5))
    text(c, 'LINKS', 1170, 140, TF_SB, 10, col(GRA, 0.7), sp=0.8)
    text(c, f'{len(LINKS)} / 64', 1214, 140, TF_B, 11.5, col(GRA), sp=0.4)
    d2.key(c, 1290, 124, 136, 24, '+ ADD LINK', size=10.5)
    return surf, c


# ------------------------------------------------------------------------------------------------ réseau
def jack(c, x, y, colr=None, ghost=False):
    if ghost:
        g = P(stroke=1.0, color=col(CER, 0.5)); g.setPathEffect(skia.DashPathEffect.Make([2, 2], 0))
        c.drawCircle(x, y, 6.5, g)
        text(c, '+', x, y + 3.2, TF_B, 9, col(CER, 0.6), align='center')
        return
    c.drawCircle(x, y, 6.8, P(color=col('#141B21')))
    c.drawCircle(x, y, 6.8, P(stroke=1.1, color=col('#8FA3B0', 0.8)))
    c.drawCircle(x, y, 3.0, P(color=col('#05080A')))
    if colr:                                           # fiche branchée
        c.drawCircle(x, y, 5.4, P(color=col(colr)))
        c.drawCircle(x - 1.4, y - 1.6, 1.6, P(color=col('#FFFFFF', 0.55)))


def bez(p, t):
    (x0, y0), (x1, y1), (x2, y2), (x3, y3) = p
    u = 1 - t
    return (u ** 3 * x0 + 3 * u * u * t * x1 + 3 * u * t * t * x2 + t ** 3 * x3,
            u ** 3 * y0 + 3 * u * u * t * y1 + 3 * u * t * t * y2 + t ** 3 * y3)


def network(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'RÉSEAU', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, 'les sources à gauche, les réglages à droite', x + w - 14, y + 20, TF_SB, 8, col(CER, 0.65), align='right', sp=0.6)
    pos, labels = {}, []                               # textes posés après les câbles, pour rester lisibles
    sx0, top, sh = x + 14, y + 40, 38
    for i, (fam, jacks) in enumerate(SRC):
        sy = top + i * sh
        c.drawRRect(rr(sx0, sy, 252, sh - 6, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(sx0, sy, 252, sh - 6, 5), P(stroke=0.8, color=col(FAM[fam], 0.35)))
        if i == 0 or SRC[i - 1][0] != fam:
            labels.append((fam, sx0 + 8, sy + 19, TF_B, 8, col(FAM[fam], 0.95), 'left', 0.6))
        step = 46 if fam == 'MIDI' else 31
        for k, lab in enumerate(jacks):
            jx, jy = sx0 + 84 + k * step, sy + 11
            pos[(fam, lab)] = (jx, jy)
            labels.append((lab, jx, sy + 29, TF_SB, 6.2, col(CER, 0.75), 'center', 0.2))
    dx0, dh = x + w - 14 - 200, 48
    count = {}
    for l in LINKS:
        count[l[3][0]] = count.get(l[3][0], 0) + 1
    for i, (fam, colr, jacks) in enumerate(DST):
        dy = top + i * dh
        c.drawRRect(rr(dx0, dy, 200, dh - 8, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(dx0, dy, 200, dh - 8, 5), P(stroke=0.9, color=col(colr, 0.55)))
        c.drawRRect(rr(dx0 + 3, dy + 6, 3, dh - 20, 1.5), P(color=col(colr)))
        labels.append((fam, dx0 + 12, dy + 18, TF_B, 8.4, col(colr), 'left', 0.6))
        nb = count.get(fam, 0)
        labels.append((f'{nb} LIAISON' + ('S' if nb > 1 else '') if nb else '—', dx0 + 12, dy + 32, TF_SB, 6.4, col(CER, 0.6), 'left', 0.3))
        for k, lab in enumerate(jacks):
            jx, jy = dx0 + 84 + k * 52, dy + 13
            pos[('D', fam, lab)] = (jx, jy)
            labels.append((lab, jx, dy + 33, TF_SB, 6.2, col(CER, 0.8), 'center', 0.2))
        jack(c, dx0 + 84 + len(jacks) * 52, dy + 13, ghost=True)
    # câbles (le choisi en dernier, par-dessus)
    order = [l for l in LINKS if l[0] != SEL] + [l for l in LINKS if l[0] == SEL]
    ends = {}
    for l in order:
        a, b = pos[l[1]], pos[('D',) + l[3]]
        span = b[0] - a[0]
        pts = (a, (a[0] + 0.42 * span, a[1] + 48), (b[0] - 0.42 * span, b[1] + 48), b)
        p = skia.Path(); p.moveTo(*a); p.cubicTo(*pts[1], *pts[2], *b)
        on, sel, colr = l[9], l[0] == SEL, fam_of(l)
        if sel:
            c.drawPath(p, P(stroke=10, color=col(colr, 0.20)))
        pa = P(stroke=3.4 if sel else 2.2, color=col(colr, 1 if sel else (0.85 if on else 0.6)))
        pa.setStrokeCap(skia.Paint.kRound_Cap)
        if not on:
            pa.setPathEffect(skia.DashPathEffect.Make([5, 4], 0))
        c.drawPath(p, pa)
        ends[l[0]] = (pts, colr, on, sel)
    for (fam, lab), (jx, jy) in [(k, v) for k, v in pos.items() if k[0] != 'D']:
        used = [e for n, e in ends.items() if LINKS[n - 1][1] == (fam, lab)]
        jack(c, jx, jy, used[0][1] if used else None)
    for k, (jx, jy) in [(k, v) for k, v in pos.items() if k[0] == 'D']:
        used = [e for n, e in ends.items() if ('D',) + LINKS[n - 1][3] == k]
        jack(c, jx, jy, used[-1][1] if used else None)
    for t, lx, ly, face, size, colr, al, sp in labels:
        text(c, t, lx, ly, face, size, colr, align=al, sp=sp)
    for n, (pts, colr, on, sel) in sorted(ends.items(), key=lambda e: e[1][3]):
        mx, my = bez(pts, {1: 0.62, 2: 0.74, 3: 0.64, 4: 0.5, 5: 0.62, 6: 0.58}[n])
        lab = pct(LINKS[n - 1][5]) if on else '!'
        cw = 44 if on else 20
        c.drawRRect(rr(mx - cw / 2, my - 9, cw, 18, 9), P(color=col(colr) if sel else col('#16202A')))
        if on:
            c.drawRRect(rr(mx - cw / 2, my - 9, cw, 18, 9), P(stroke=1.1, color=col(colr)))
        else:
            g = P(stroke=1.1, color=col(CER, 0.7)); g.setPathEffect(skia.DashPathEffect.Make([2.5, 2], 0))
            c.drawRRect(rr(mx - cw / 2, my - 9, cw, 18, 9), g)
        text(c, lab, mx, my + 3.4, TF_B, 8.4, col('#0E151B') if sel else col('#FFFFFF' if on else CER, 0.95), align='center', sp=0.2)
    text(c, 'câble : une liaison · pastille : sa dose · pointillé : liaison inactive', x + 12, y + h - 12, TF_SB, 7.8, col(CER, 0.6), sp=0.4)


# ------------------------------------------------------------------------------------------------ liste
COLS = [('ON', 28), ('SOURCE', 104), ('AMOUNT', 112), ('DESTINATION', 134), ('MODE', 76), ('CURVE', 84), ('VIA', 90)]


def link_list(c, x, y, w):
    text(c, 'LISTE', x, y, TF_SB, 8.4, col(GRA, 0.7), sp=1.1)
    tx = x + w - 140
    c.drawRRect(rr(tx, y - 13, 140, 18, 4), P(color=col('#CDD4D9')))
    for k, t in enumerate(('CARTES', 'TABLE')):
        on = k == 1
        if on:
            c.drawRRect(rr(tx + 2 + k * 70, y - 11, 66, 14, 3), P(color=col(o1.SM)))
        text(c, t, tx + 35 + k * 70, y - 1, TF_SB, 7.8, col('#FFFFFF' if on else GRA, 1 if on else 0.75), align='center', sp=0.6)
    cx = [x]
    for _, cw in COLS:
        cx.append(cx[-1] + cw)
    for (t, _), px in zip(COLS, cx):
        text(c, t, px + 6, y + 20, TF_SB, 7.2, col(GRA, 0.6), sp=0.6)
    for r, l in enumerate(LINKS):
        ry = y + 28 + r * 24
        n, sel, on, colr = l[0], l[0] == SEL, l[9], fam_of(l)
        if sel:
            c.drawRRect(rr(x - 4, ry, w + 8, 22, 4), P(color=col(MODC, 0.16)))
            c.drawRRect(rr(x - 4, ry, w + 8, 22, 4), P(stroke=1.2, color=col(MODC)))
        elif not on:
            o2.dotted_box(c, x - 4, ry, w + 8, 22)
        else:
            c.drawLine(x, ry + 22.5, x + w, ry + 22.5, P(stroke=0.8, color=col(GRA, 0.12)))
        a = 1 if on else 0.5
        if on:
            c.drawCircle(cx[0] + 13, ry + 11, 4.6, P(color=col(colr)))
        c.drawCircle(cx[0] + 13, ry + 11, 4.6, P(stroke=1.0, color=col(GRA, 0.55)))
        text(c, l[2], cx[1] + 6, ry + 15, TF_B, 8.4, col(GRA, a), sp=0.3)
        bx, bw = cx[2] + 6, 58                         # AMOUNT : barre centrée sur zéro
        c.drawRRect(rr(bx, ry + 9, bw, 4, 2), P(color=col(GRA, 0.15)))
        mid = bx + bw / 2
        c.drawRect(skia.Rect.MakeLTRB(min(mid, mid + l[5] * bw / 2), ry + 9, max(mid, mid + l[5] * bw / 2), ry + 13), P(color=col(colr, a)))
        c.drawLine(mid, ry + 7, mid, ry + 15, P(stroke=1, color=col(GRA, 0.5)))
        text(c, pct(l[5]), bx + bw + 8, ry + 15, TF_SB, 8.2, col(GRA, a))
        text(c, '→ ' + l[4], cx[3] + 6, ry + 15, TF_SB, 8.2, col(GRA, a), sp=0.2)
        text(c, l[6], cx[4] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.3)
        text(c, l[7], cx[5] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.3)
        text(c, l[8] or '—', cx[6] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.2)
    sy = y + 28 + len(LINKS) * 24 + 20
    o2.dotted_box(c, x, sy - 11, 14, 14)
    text(c, 'Liaison 6 inactive : ENV 1 ATTACK n’accepte pas le rythme AUDIO (CONTROL seulement).', x + 22, sy, TF_M, 9.4, col(GRA, 0.75))


# ------------------------------------------------------------------------------------------------ droite
def result(c, x, y, w, h):
    l = LINKS[SEL - 1]
    colr = fam_of(l)
    o1.mount(c, x, y, w, h)
    text(c, f'{l[2]} → {l[4]}', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('DANS LE TEMPS', True), ('COURBE', False))):
        bx = x + 214 + i * 108
        c.drawRRect(rr(bx, y + 8, 102, 17, 3), P(color=col(colr, 0.22) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 102, 17, 3), P(stroke=0.9, color=col(colr if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 51, y + 20, TF_SB, 8.4, col('#DCEBFF' if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    g = P(stroke=1.6, color=col('#C9D6DE', 0.8)); g.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    lx = x + 450
    c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, g)
    text(c, 'BASE', lx + 18, y + 20, TF_SB, 8, col('#C9D6DE', 0.9), sp=0.4)
    c.drawLine(lx + 62, y + 16.5, lx + 76, y + 16.5, P(stroke=2.2, color=col('#8FB0F0')))
    text(c, 'EFFET', lx + 80, y + 20, TF_SB, 8, col('#8FB0F0'), sp=0.4)
    ox, oy, gw, gh = x + 46, y + 40, w - 62, h - 62
    fy = lambda hz: oy + gh - (math.log10(hz) - 2.0) / 2.0 * gh      # 100 Hz à 10 kHz
    for hz, lab in ((100, '100 Hz'), (300, None), (1000, '1 kHz'), (3000, None), (10000, '10 kHz')):
        c.drawLine(ox, fy(hz), ox + gw, fy(hz), P(stroke=0.5, color=col('#8FB3C2', 0.22 if lab else 0.1)))
        if lab:
            text(c, lab, ox - 6, fy(hz) + 3, TF_SB, 7.4, col(CER, 0.55), align='right')
    for k in range(5):
        gx = ox + gw * k / 4
        c.drawLine(gx, oy, gx, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
        text(c, ('−4 s', '−3 s', '−2 s', '−1 s', 'maintenant')[k], gx, oy + gh + 14, TF_SB, 7.6, col(CER, 0.55),
             align='center' if 0 < k < 4 else ('left' if k == 0 else 'right'))
    c.drawLine(ox, fy(1000), ox + gw, fy(1000), g)
    text(c, 'BASE 1 kHz', ox + 6, fy(1000) - 6, TF_SB, 7.6, col('#C9D6DE', 0.8), sp=0.4)
    octs = l[5] * 9.965784284662087                    # AMOUNT × étendue de la destination (octaves)
    hz = lambda u: min(20000.0, max(20.0, 1000.0 * 2 ** (octs * m3.chaos_at(u))))
    p = skia.Path()
    for k in range(int(gw) * 2 + 1):
        u = k / (gw * 2)
        q = (ox + u * gw, fy(hz(u)))
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=6, color=col(colr, 0.16)))
    c.drawPath(p, P(stroke=2.2, color=col('#8FB0F0')))
    ex, ey = ox + gw, fy(hz(1.0))
    c.drawCircle(ex, ey, 9, P(color=col(colr, 0.3)))
    c.drawCircle(ex, ey, 4.5, P(color=col('#DCEBFF')))
    text(c, f'{hz(1.0) / 1000:.1f} kHz'.replace('.', ','), ex - 12, ey - 10, TF_B, 8.6, col('#DCEBFF', 0.95), align='right')


def settings(c):
    l = LINKS[SEL - 1]
    o1.subcard(c, 730, 518, 686, 212, f'RÉGLAGES · LIAISON {SEL}')
    text(c, 'SOURCE', 744, 556, TF_SB, 8, col(GRA, 0.6), sp=0.8)
    d2.field(c, 744, 562, 150, 28, l[2], '20 / 37')
    text(c, '→', 909, 582, TF_B, 14, col(GRA, 0.7), align='center')
    text(c, 'DESTINATION', 924, 556, TF_SB, 8, col(GRA, 0.6), sp=0.8)
    d2.field(c, 924, 562, 214, 28, l[4], 'FLT')
    d2.key(c, 1156, 562, 70, 28, 'ON', led=True, acc=fam_of(l), size=10)
    d2.key(c, 1232, 562, 76, 28, 'LOCK', led=False, size=10)
    d2.key(c, 1314, 562, 92, 28, 'REMOVE', size=10)
    o1.moog(c, 800, 648, 'AMOUNT', pct(l[5]), (l[5] + 1) / 2, R=26, nums={0: '−100', 5: '0', 10: '+100'})
    o1.selector(c, 868, 612, 'MODE', ['UNIPOLAR', 'BIPOLAR'], 1, w=118)
    text(c, 'VIA', 992, 622, TF_SB, 8, col(GRA, 0.6), sp=0.8)
    d2.field(c, 992, 628, 106, 28, 'None', None)
    o2.dotted_box(c, 1104, 602, 76, 100)
    d2.nexus(c, 1110, 608, 'VIA AMT', '100 %', 1.0, MODC)
    d2.nexus(c, 1188, 608, 'SMOOTH', '20 ms', 0.25, MODC)
    o1.selector(c, 1268, 612, 'RATE', ['CONTROL', 'AUDIO'], 0, w=118)
    text(c, 'VIA AMT : seulement avec une source VIA', 1142, 716, TF_M, 8.2, col(GRA, 0.6), align='center')


def curves(c):
    o1.subcard(c, 730, 738, 686, 88, 'COURBE')
    text(c, 'CUSTOM : points à glisser dans l’écran (vue COURBE)', 1404, 756, TF_M, 8.6, col(GRA, 0.6), align='right')
    cur = LINKS[SEL - 1][7]
    for i, nm in enumerate(CURVES):
        bx, by, bw, bh = 742 + i * 94, 766, 86, 54
        on = nm == cur
        c.drawRRect(rr(bx, by, bw, bh, 5), P(color=col(MODC, 0.16) if on else col('#1E2A33', 0.82)))
        c.drawRRect(rr(bx, by, bw, bh, 5), P(stroke=1.5 if on else 0.8, color=col(MODC if on else CER, 1 if on else 0.3)))
        text(c, nm, bx + 6, by + 12, TF_SB, 6.6, col(GRA if on else CER, 1 if on else 0.8), sp=0.4)
        p = skia.Path()
        for k in range(61):
            u = k / 60
            q = (bx + 8 + u * (bw - 16), by + bh - 6 - curve(nm, u) * (bh - 24))
            p.moveTo(*q) if k == 0 else p.lineTo(*q)
        c.drawPath(p, P(stroke=1.8 if on else 1.2, color=col(MODC if on else '#9FB3C2', 1 if on else 0.7)))
        if nm == 'CUSTOM':
            for (u, v) in CUSTOM:
                c.drawCircle(bx + 8 + u * (bw - 16), by + bh - 6 - v * (bh - 24), 2.2, P(color=col('#DCEBFF', 0.85)))


def main(out):
    surf, c = base()
    o1.plate(c, 10, 158, 700, 734, 'LIAISONS', 'qui fait bouger quoi')
    network(c, 46, 206, 628, 430)
    link_list(c, 46, 666, 628)
    o1.plate(c, 716, 158, 714, 734, 'EFFET', 'ce que la liaison fait au réglage')
    result(c, 734, 210, 678, 296)
    settings(c)
    curves(c)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Réseau : clic sur un câble pour choisir la liaison.  Proposé : tirer un câble pour en créer une ; pastille : la dose.', 842)
    note('Liste : les mêmes liaisons, filtres et recherche en haut.  Écran : le réglage sans la liaison (BASE) et avec (EFFET).', 856)
    note('Pointillé : sans effet ici (liaison inactive, avec sa raison ; VIA AMT quand VIA est sur None).', 870)
    text(c, 'Maquette U1 · MATRIX · 1440 × 900 · valeurs d’exemple : les liaisons des onglets de MODULATION', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

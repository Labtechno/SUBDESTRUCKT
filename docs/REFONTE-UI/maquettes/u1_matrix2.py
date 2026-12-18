#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : planche V2 de la page MATRIX, partie gauche (LIAISONS) avec 25 liaisons,
# 1440 x 900. Question du propriétaire (18 décembre 2026, vers 1 h 44) : « Image 25 liasons . Comment accède au liasons en
# bas de la liste ? Je pourrais scroll ? » ; choix vers 1 h 56 : « Défiler + séparation (Recommandé) ».
# 1 : séparation en bas, réseau en grand, la liste défile (barre de défilement). 2 : séparation tirée vers le haut, liste en
# grand, réseau réduit à la liaison choisie. Avec beaucoup de câbles : celui de la liaison choisie reste vif, les autres
# s'estompent ; seule la liaison choisie garde sa pastille. Réglages en colonne dans chaque famille de destinations.
# Liaisons d'exemple toutes permises par le moteur (suiveurs et Y2 en aval du son écouté). La partie droite (EFFET) ne
# change pas (V1). Usage : u1_matrix2.py <sortie.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


mx = load('matrix', 'u1_matrix.py')
o1, o2, d2 = mx.o1, mx.o2, mx.d2
MODC = mx.MODC
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FAM, SRC, bez, pct = mx.FAM, mx.SRC, mx.bez, mx.pct

DCOL = {'WT': '#00D9CF', 'FM': '#F2A05E', 'CROSS': '#B095FF', 'DST': '#F2B33D', 'FLT': '#5AA9FF', 'ENV/LFO': '#7FA9E8',
        'OUT': '#A2AFBA'}
DJ = {'WT': ['X', 'Y'], 'FM': ['OP2>OP1', 'OP1 RATIO', 'OP2 RATIO'], 'CROSS': ['WT>FM', 'MASTER'],
      'DST': ['WT1 N1 DRIVE', 'GL1 DRY/WET'], 'FLT': ['WT CUTOFF', 'FM CUTOFF', 'GL CUTOFF', 'GL RESONANCE', 'GL DRIVE'],
      'ENV/LFO': ['ENV 1 ATTACK', 'LFO1 RATE'], 'OUT': ['OUTPUT GAIN']}
U, B = 'UNIPOLAR', 'BIPOLAR'
L = [
    (1, ('MIDI', 'VELOCITY'), 'VELOCITY', ('FLT', 'WT CUTOFF'), 'FLT WT CUTOFF', 0.30, U, 'LINEAR', None, True),
    (2, ('LFO', '1'), 'LFO1', ('WT', 'X'), 'WT X', 0.35, B, 'LINEAR', 'MOD WHEEL · 100 %', True),
    (3, ('ENV', '1'), 'ENV 1', ('FM', 'OP2>OP1'), 'FM OP2>OP1', 0.60, U, 'EXPONENTIAL', None, True),
    (4, ('HASARD', 'CHAOS'), 'CHAOS', ('FLT', 'WT CUTOFF'), 'FLT WT CUTOFF', 0.25, B, 'LINEAR', None, True),
    (5, ('SUIVEURS', 'FM'), 'FOLLOWER FM', ('FLT', 'GL CUTOFF'), 'FLT GLOBAL CUTOFF', -0.40, U, 'S-CURVE', None, True),
    (6, ('MACRO', '1'), 'MACRO 1', ('ENV/LFO', 'ENV 1 ATTACK'), 'ENV 1 ATTACK', 0.50, U, 'LINEAR', None, False),
    (7, ('MIDI', 'MOD WHEEL'), 'MOD WHEEL', ('WT', 'Y'), 'WT Y', 0.50, U, 'LINEAR', None, True),
    (8, ('MIDI', 'NOTE'), 'NOTE', ('FLT', 'FM CUTOFF'), 'FLT FM CUTOFF', 0.20, B, 'LINEAR', None, True),
    (9, ('MIDI', 'PRESSURE'), 'PRESSURE', ('DST', 'WT1 N1 DRIVE'), 'DST WT1 N1 DRIVE', 0.40, U, 'LOGARITHMIC', None, True),
    (10, ('LFO', '2'), 'LFO2', ('CROSS', 'WT>FM'), 'CROSS WT>FM', 0.30, B, 'LINEAR', None, True),
    (11, ('LFO', '3'), 'LFO3', ('FM', 'OP1 RATIO'), 'OP1 RATIO', 0.10, B, 'STEPPED', None, True),
    (12, ('ENV', '2'), 'ENV 2', ('FLT', 'FM CUTOFF'), 'FLT FM CUTOFF', 0.45, U, 'EXPONENTIAL', None, True),
    (13, ('ENV', '3'), 'ENV 3', ('WT', 'X'), 'WT X', 0.25, U, 'LINEAR', None, True),
    (14, ('ENV', '4'), 'ENV 4', ('OUT', 'OUTPUT GAIN'), 'OUTPUT GAIN', -0.20, U, 'LINEAR', None, True),
    (15, ('HASARD', 'HOLD'), 'RANDOM HOLD', ('FM', 'OP2 RATIO'), 'OP2 RATIO', 0.15, B, 'STEPPED', None, True),
    (16, ('HASARD', 'SMOOTH'), 'RANDOM SMOOTH', ('WT', 'Y'), 'WT Y', 0.20, B, 'LINEAR', None, True),
    (17, ('MACRO', '2'), 'MACRO 2', ('DST', 'GL1 DRY/WET'), 'DST GL1 DRY/WET', 0.60, U, 'LINEAR', None, True),
    (18, ('MACRO', '3'), 'MACRO 3', ('FLT', 'GL RESONANCE'), 'FLT GLOBAL RESONANCE', 0.35, U, 'S-CURVE', None, True),
    (19, ('MACRO', '4'), 'MACRO 4', ('CROSS', 'MASTER'), 'CROSS MASTER', 0.50, U, 'LINEAR', None, True),
    (20, ('SUIVEURS', 'WT'), 'FOLLOWER WT', ('FLT', 'FM CUTOFF'), 'FLT FM CUTOFF', 0.30, U, 'LINEAR', None, True),
    (21, ('SUIVEURS', 'GLOBAL'), 'FOLLOWER GLOBAL', ('OUT', 'OUTPUT GAIN'), 'OUTPUT GAIN', -0.25, U, 'LINEAR', None, True),
    (22, ('Y2', 'WT1'), 'Y2 WT1', ('FLT', 'GL DRIVE'), 'FLT GLOBAL DRIVE', 0.20, U, 'LINEAR', None, True),
    (23, ('TENSOR', 'A'), 'TENSOR A', ('WT', 'X'), 'WT X', 0.40, U, 'LINEAR', None, True),
    (24, ('TENSOR', 'B'), 'TENSOR B', ('FM', 'OP2>OP1'), 'FM OP2>OP1', 0.30, U, 'LINEAR', None, True),
    (25, ('MIDI', 'BREATH'), 'BREATH', ('ENV/LFO', 'LFO1 RATE'), 'LFO1 RATE', 0.20, U, 'LINEAR', None, True),
]
SEL = 4
COLS = [('ON', 28), ('SOURCE', 100), ('AMOUNT', 112), ('DESTINATION', 132), ('MODE', 76), ('CURVE', 80), ('VIA', 90)]
fam_of = lambda l: FAM[l[1][0]]


def small_jack(c, x, y, colr=None):
    c.drawCircle(x, y, 4.8, P(color=col('#141B21')))
    c.drawCircle(x, y, 4.8, P(stroke=1.0, color=col('#8FA3B0', 0.8)))
    c.drawCircle(x, y, 2.0, P(color=col('#05080A')))
    if colr:
        c.drawCircle(x, y, 3.8, P(color=col(colr)))
        c.drawCircle(x - 1.0, y - 1.1, 1.1, P(color=col('#FFFFFF', 0.55)))


def chip(c, mx_, my_, lab, colr):
    c.drawRRect(rr(mx_ - 22, my_ - 9, 44, 18, 9), P(color=col(colr)))
    text(c, lab, mx_, my_ + 3.4, TF_B, 8.4, col('#0E151B'), align='center', sp=0.2)


# ------------------------------------------------------------------------------------------------ réseau à 25 câbles
def network(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'RÉSEAU', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, 'les sources à gauche, les réglages à droite', x + w - 14, y + 20, TF_SB, 8, col(CER, 0.65), align='right', sp=0.6)
    pos, labels = {}, []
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
    dx0, dw, dy = x + w - 14 - 196, 196, top
    for fam in DCOL:
        n = len(DJ[fam])
        hh = 18 + 12 * n
        c.drawRRect(rr(dx0, dy, dw, hh, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(dx0, dy, dw, hh, 5), P(stroke=0.9, color=col(DCOL[fam], 0.55)))
        c.drawRRect(rr(dx0 + 3, dy + 4, 3, hh - 8, 1.5), P(color=col(DCOL[fam])))
        nb = sum(1 for l in L if l[3][0] == fam)
        labels.append((fam, dx0 + 12, dy + 12, TF_B, 7.8, col(DCOL[fam]), 'left', 0.6))
        labels.append((f'{nb} LIAISON' + ('S' if nb > 1 else ''), dx0 + dw - 24, dy + 12, TF_SB, 6.2, col(CER, 0.6), 'right', 0.3))
        g = P(stroke=0.9, color=col(CER, 0.5)); g.setPathEffect(skia.DashPathEffect.Make([2, 2], 0))
        c.drawCircle(dx0 + dw - 12, dy + 9, 4.6, g)
        labels.append(('+', dx0 + dw - 12, dy + 11.6, TF_B, 7, col(CER, 0.6), 'center', 0))
        for k, lab in enumerate(DJ[fam]):
            jx, jy = dx0 + 66, dy + 22 + k * 12
            pos[('D', fam, lab)] = (jx, jy)
            labels.append((lab, jx + 9, jy + 2.4, TF_SB, 6.3, col(CER, 0.85), 'left', 0.2))
        dy += hh + 4
    curves = {}
    for l in sorted(L, key=lambda l: l[0] == SEL):
        a, b = pos[l[1]], pos[('D',) + l[3]]
        span = b[0] - a[0]
        pts = (a, (a[0] + 0.40 * span, a[1] + 36), (b[0] - 0.45 * span, b[1] + 10), b)
        p = skia.Path(); p.moveTo(*a); p.cubicTo(*pts[1], *pts[2], *b)
        sel, colr = l[0] == SEL, fam_of(l)
        if sel:
            c.drawPath(p, P(stroke=10, color=col(colr, 0.22)))
        pa = P(stroke=3.4 if sel else 1.5, color=col(colr, 1 if sel else (0.5 if l[9] else 0.4)))
        pa.setStrokeCap(skia.Paint.kRound_Cap)
        if not l[9]:
            pa.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
        c.drawPath(p, pa)
        curves[l[0]] = pts
    for key, (jx, jy) in pos.items():
        users = [l for l in L if (l[1] == key if key[0] != 'D' else ('D',) + l[3] == key)]
        sel = [l for l in users if l[0] == SEL]
        colr = fam_of((sel or users)[0]) if users else None
        if key[0] == 'D':
            small_jack(c, jx, jy, colr)
        else:
            mx.jack(c, jx, jy, colr)
    for t, lx, ly, face, size, colr, al, sp in labels:
        text(c, t, lx, ly, face, size, colr, align=al, sp=sp)
    l = L[SEL - 1]
    chip(c, *bez(curves[SEL], 0.5), pct(l[5]), fam_of(l))
    text(c, f'{len(L)} câbles : la liaison choisie reste vive, les autres s’estompent', x + 12, y + h - 12, TF_SB, 7.8,
         col(CER, 0.6), sp=0.4)


def reduced(c, x, y, w, h):
    """Réseau réduit à la liaison choisie, quand la liste est en grand."""
    o1.mount(c, x, y, w, h)
    text(c, 'RÉSEAU · RÉDUIT', x + 12, y + 18, TF_SB, 8.4, col(CER, 0.85), sp=1.1)
    text(c, f'{len(L)} câbles', x + w - 14, y + 18, TF_SB, 8, col(CER, 0.6), align='right', sp=0.6)
    l = L[SEL - 1]
    colr = fam_of(l)
    a, b = (x + 200, y + 40), (x + 430, y + 40)
    p = skia.Path(); p.moveTo(*a); p.cubicTo(a[0] + 80, a[1] + 14, b[0] - 80, b[1] + 14, *b)
    c.drawPath(p, P(stroke=10, color=col(colr, 0.22)))
    c.drawPath(p, P(stroke=3.4, color=col(colr)))
    mx.jack(c, *a, colr)
    small_jack(c, *b, colr)
    text(c, l[2], a[0] - 14, a[1] + 3.5, TF_B, 9, col(colr), align='right', sp=0.5)
    text(c, l[4], b[0] + 12, b[1] + 3.5, TF_B, 9, col(DCOL[l[3][0]]), sp=0.5)
    chip(c, (a[0] + b[0]) / 2, a[1] + 10, pct(l[5]), colr)


def handle(c, x, y, w, caption):
    c.drawLine(x, y, x + w, y, P(stroke=1.0, color=col(GRA, 0.22)))
    c.drawRRect(rr(x + w / 2 - 34, y - 6, 68, 12, 6), P(color=col('#DDE2E5')))
    c.drawRRect(rr(x + w / 2 - 34, y - 6, 68, 12, 6), P(stroke=0.9, color=col(GRA, 0.45)))
    for k in (-8, 0, 8):
        c.drawLine(x + w / 2 + k, y - 3, x + w / 2 + k, y + 3, P(stroke=1.2, color=col(GRA, 0.6)))
    ax = x + w / 2 - 50                                # double flèche haut et bas
    ar = skia.Path()
    ar.moveTo(ax, y - 8); ar.lineTo(ax - 4, y - 3.5); ar.lineTo(ax + 4, y - 3.5); ar.close()
    ar.moveTo(ax, y + 8); ar.lineTo(ax - 4, y + 3.5); ar.lineTo(ax + 4, y + 3.5); ar.close()
    c.drawPath(ar, P(color=col(GRA, 0.65)))
    text(c, caption, x + w / 2 + 46, y + 3.5, TF_M, 9, col(GRA, 0.7))


def link_list(c, x, y, w, nrows, first=0):
    text(c, f'LISTE · {len(L)} LIAISONS', x, y, TF_SB, 8.4, col(GRA, 0.7), sp=1.1)
    tx = x + w - 140
    c.drawRRect(rr(tx, y - 13, 140, 18, 4), P(color=col('#CDD4D9')))
    for k, t in enumerate(('CARTES', 'TABLE')):
        if k == 1:
            c.drawRRect(rr(tx + 72, y - 11, 66, 14, 3), P(color=col(o1.SM)))
        text(c, t, tx + 35 + k * 70, y - 1, TF_SB, 7.8, col('#FFFFFF' if k else GRA, 1 if k else 0.75), align='center', sp=0.6)
    cx = [x]
    for _, cw in COLS:
        cx.append(cx[-1] + cw)
    for (t, _), px in zip(COLS, cx):
        text(c, t, px + 6, y + 20, TF_SB, 7.2, col(GRA, 0.6), sp=0.6)
    for r in range(nrows):
        l = L[first + r]
        ry = y + 28 + r * 24
        sel, on, colr = l[0] == SEL, l[9], fam_of(l)
        if sel:
            c.drawRRect(rr(x - 4, ry, w + 2, 22, 4), P(color=col(MODC, 0.16)))
            c.drawRRect(rr(x - 4, ry, w + 2, 22, 4), P(stroke=1.2, color=col(MODC)))
        elif not on:
            o2.dotted_box(c, x - 4, ry, w + 2, 22)
        else:
            c.drawLine(x, ry + 22.5, x + w - 6, ry + 22.5, P(stroke=0.8, color=col(GRA, 0.12)))
        a = 1 if on else 0.5
        if on:
            c.drawCircle(cx[0] + 13, ry + 11, 4.6, P(color=col(colr)))
        c.drawCircle(cx[0] + 13, ry + 11, 4.6, P(stroke=1.0, color=col(GRA, 0.55)))
        text(c, l[2], cx[1] + 6, ry + 15, TF_B, 8.4, col(GRA, a), sp=0.3)
        bx, bw = cx[2] + 6, 58
        c.drawRRect(rr(bx, ry + 9, bw, 4, 2), P(color=col(GRA, 0.15)))
        mid = bx + bw / 2
        c.drawRect(skia.Rect.MakeLTRB(min(mid, mid + l[5] * bw / 2), ry + 9, max(mid, mid + l[5] * bw / 2), ry + 13), P(color=col(colr, a)))
        c.drawLine(mid, ry + 7, mid, ry + 15, P(stroke=1, color=col(GRA, 0.5)))
        text(c, pct(l[5]), bx + bw + 8, ry + 15, TF_SB, 8.2, col(GRA, a))
        text(c, '→ ' + l[4], cx[3] + 6, ry + 15, TF_SB, 8.0, col(GRA, a), sp=0.15)
        text(c, l[6], cx[4] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.3)
        text(c, l[7], cx[5] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.3)
        text(c, l[8] or '—', cx[6] + 6, ry + 15, TF_SB, 7.8, col(GRA, 0.8 * a), sp=0.2)
    ty, th = y + 28, nrows * 24 - 2                    # barre de défilement
    c.drawRRect(rr(x + w + 6, ty, 6, th, 3), P(color=col(GRA, 0.12)))
    c.drawRRect(rr(x + w + 6, ty + th * first / len(L), 6, th * nrows / len(L), 3), P(color=col(GRA, 0.5)))


def main(out):
    surf = skia.Surface(int(1440 * o1.S), int(900 * o1.S))
    c = surf.getCanvas(); c.scale(o1.S, o1.S)
    c.drawRect(skia.Rect.MakeWH(1440, 900), P(color=col('#D7DDE1')))
    text(c, 'MATRIX · AVEC 25 LIAISONS', 24, 48, TF_B, 19, col(GRA), sp=0.4)
    text(c, 'La liste défile (molette ou barre) ; la séparation entre le réseau et la liste se tire.', 24, 74, TF_M, 12, col(GRA, 0.65))
    text(c, 'Maquette U1 · MATRIX · V2, partie gauche · la partie droite (EFFET) ne change pas', 1416, 48, TF_R, 9.5, col(GRA, 0.5), align='right')
    text(c, 'Clic sur un câble ou une prise : la liste se place sur la liaison.  Recherche et filtres : en haut de la page.', 1416, 74, TF_R, 9.5, col(GRA, 0.5), align='right')
    for px, cap in ((10, '1 · SÉPARATION EN BAS : le réseau en grand, la liste défile'),
                    (730, '2 · SÉPARATION TIRÉE VERS LE HAUT : la liste en grand')):
        c.drawCircle(px + 10, 129, 3.5, P(color=col(MODC)))
        text(c, cap, px + 20, 133, TF_B, 11, col(GRA, 0.85), sp=0.4)
    o1.plate(c, 10, 150, 700, 734, 'LIAISONS', 'qui fait bouger quoi')
    network(c, 46, 198, 628, 430)
    handle(c, 46, 643, 628, 'tirer vers le haut : la liste s’agrandit')
    link_list(c, 46, 674, 616, 6, 0)
    text(c, 'Liaisons 1 à 6 sur 25 : la suite en faisant défiler.', 46, 866, TF_M, 9.4, col(GRA, 0.7))
    o1.plate(c, 730, 150, 700, 734, 'LIAISONS', 'qui fait bouger quoi')
    reduced(c, 766, 198, 628, 62)
    handle(c, 766, 275, 628, 'tirer vers le bas : le réseau revient')
    link_list(c, 766, 306, 616, 22, 0)
    text(c, 'Liaisons 1 à 22 sur 25.', 766, 876, TF_M, 9.4, col(GRA, 0.7))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

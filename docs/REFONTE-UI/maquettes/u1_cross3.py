#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 3 de la page CROSS (AUDIO, nom provisoire),
# 1440 x 900, dans la logique des onglets validés. CROSS AUDIO mélange la chaîne WT et la chaîne FM avant la chaîne
# globale (source/engine/Engine.cpp, lecture seule) : MIX (somme), CROSSFADE (fondu, AMOUNT = position), RING (AMOUNT =
# part de multiplication), AM (AMOUNT = profondeur, AM DIR = qui module qui). Pertinence : AMOUNT sans effet en MIX ;
# AM DIR seulement en AM. Exemple : RING, AMOUNT 0.70 (AM DIR sans effet). Usage : u1_cross3.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
o2 = load('onglet2', 'u1_onglet2.py')
fm1 = load('fm1', 'u1_fm1.py')
cr1 = load('cross1', 'u1_cross1.py')
CRC, FMC, WTC = cr1.CRC, cr1.FMC, cr1.WTC
o1.CYA = CRC
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

MODES = ['MIX', 'CROSSFADE', 'RING', 'AM']
MODE, AMT, AM_DIR = 2, 0.70, 0
DESC = {'MIX': 'les deux s’additionnent', 'CROSSFADE': 'fondu de la table vers la FM', 'RING': 'les deux se multiplient',
        'AM': 'l’une module le volume de l’autre'}
SYMB = {'MIX': '+', 'RING': '×'}


def w(t):
    return 0.8 * o2.W0(t)


def f(t):
    return 0.8 * fm1.fm_out(t)


def out(mode, t, a=AMT):        # formules du moteur, sur une voie
    x, y = w(t), f(t)
    if mode == 1:
        return min(1, 2 * (1 - a)) * x + min(1, 2 * a) * y
    if mode == 2:
        return (1 - a) * (x + y) + a * 2 * x * y
    if mode == 3:
        return x + y * (1 + a * 2 * x) / (1 + a) if AM_DIR == 0 else y + x * (1 + a * 2 * y) / (1 + a)
    return x + y


def normalised(fn):
    pk = max(abs(fn(k / 600)) for k in range(1201)) or 1
    return lambda t: fn(t) / pk


# ------------------------------------------------------------------------------------------------ carte des mélanges
def source(c, x, y, ww, hh, title, fn, colr):
    c.drawRRect(rr(x, y, ww, hh, 6), P(color=col('#1E2A33', 0.45)))
    c.drawRRect(rr(x, y, ww, hh, 6), P(stroke=1.2, color=col(colr)))
    text(c, title, x + 10, y + 17, TF_SB, 8.6, col(colr), sp=1.0)
    fm1.trace(c, normalised(fn), x + 10, y + 24, ww - 20, hh - 30, 0.42, colr, 1.6)


def mode_card(c, x, y, ww, hh, k):
    m = MODES[k]
    on = k == MODE
    c.drawRRect(rr(x, y, ww, hh, 7), P(color=col(CRC, 0.14) if on else col('#1E2A33', 0.42)))
    if on:
        c.drawRRect(rr(x - 2, y - 2, ww + 4, hh + 4, 9), P(stroke=6, color=col(CRC, 0.12)))
        c.drawRRect(rr(x, y, ww, hh, 7), P(stroke=1.6, color=col(CRC)))
    else:
        c.drawRRect(rr(x, y, ww, hh, 7), P(stroke=0.8, color=col(CER, 0.25)))
    c.drawCircle(x + 24, y + 24, 13, P(color=col(CRC if on else '#2F434D')))
    gc = col('#1E1636' if on else CER, 1 if on else 0.8)
    gx, gy = x + 24, y + 24
    if m in ('MIX', 'RING'):
        text(c, SYMB[m], gx, gy + 5.5, TF_B, 15, gc, align='center')
    elif m == 'CROSSFADE':                               # curseur de fondu
        c.drawLine(gx - 8, gy, gx + 8, gy, P(stroke=1.6, color=gc))
        c.drawRRect(rr(gx - 3, gy - 5, 6, 10, 2), P(color=gc))
    else:                                                # onde dont le volume ondule
        p = skia.Path()
        for i in range(33):
            t = i / 32
            q = (gx - 8 + 16 * t, gy - math.sin(2 * math.pi * 4 * t) * 6 * (0.35 + 0.65 * math.sin(math.pi * t)))
            p.moveTo(*q) if i == 0 else p.lineTo(*q)
        c.drawPath(p, P(stroke=1.4, color=gc))
    text(c, m, x + 46, y + 22, TF_B, 12.5, col('#FFFFFF' if on else CER, 1 if on else 0.85), sp=0.8)
    text(c, DESC[m], x + 46, y + 38, TF_M, 9, col(CER, 0.7 if on else 0.55))
    if on:
        text(c, 'ACTIF', x + ww - 12, y + 22, TF_SB, 8, col(CRC), align='right', sp=1.2)
    fm1.trace(c, normalised(lambda t: out(k, t)), x + 12, y + 52, ww - 24, hh - 62, 0.42, CRC if on else '#9FB3C2', 2.0 if on else 1.2, 1 if on else 0.6)


def mix_map(c, x, y, ww, hh):
    o1.mount(c, x, y, ww, hh)
    text(c, 'MÉLANGE DES DEUX CHAÎNES', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + ww - 136, y + 9, 'BASE', True)
    o1.badge(c, x + ww - 86, y + 9, 'EFF', False)
    sw = (ww - 44) / 2
    source(c, x + 16, y + 40, sw, 92, 'CHAÎNE WT', w, WTC)
    source(c, x + 28 + sw, y + 40, sw, 92, 'CHAÎNE FM', f, FMC)
    for sx in (x + 16 + sw / 2, x + 28 + sw * 1.5):
        c.drawLine(sx, y + 136, sx, y + 152, P(stroke=1.6, color=col(CER, 0.5)))
        fm1.arrow_head(c, (sx, y + 146), (sx, y + 156), col(CER, 0.6), 7)
    cw, ch = sw, (hh - 160 - 82 - 12) / 2
    for k in range(4):
        mode_card(c, x + 16 + (k % 2) * (cw + 12), y + 160 + (k // 2) * (ch + 12), cw, ch, k)
    oy = y + hh - 70
    c.drawLine(x + ww / 2, oy, x + ww / 2, oy + 20, P(stroke=2.0, color=col(CRC)))
    fm1.arrow_head(c, (x + ww / 2, oy + 10), (x + ww / 2, oy + 22), col(CRC), 9)
    c.drawRRect(rr(x + 70, oy + 26, ww - 140, 28, 6), P(color=col('#1E2A33', 0.75)))
    c.drawRRect(rr(x + 70, oy + 26, ww - 140, 28, 6), P(stroke=0.9, color=col(CER, 0.45)))
    text(c, 'VERS LA CHAÎNE GLOBALE', x + ww / 2, oy + 44, TF_SB, 9, col(CER, 0.85), align='center', sp=1.0)


# ------------------------------------------------------------------------------------------------ écran
def result(c, x, y, ww, hh):
    o1.mount(c, x, y, ww, hh)
    text(c, 'CROSS › SORTIE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + ww - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(CRC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(CRC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(CRC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('MIX SIMPLE', CER, 0.55), (MODES[MODE], CRC, 1.0))):
        lx = x + 456 + k * 92
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.4)
    ox, oy, gw, gh = x + 16, y + 36, ww - 32, hh - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    ghost, cur = normalised(lambda t: out(0, t)), normalised(lambda t: out(MODE, t))
    fm1.trace(c, ghost, ox, oy, gw, gh, 0.42, CER, 1.4, 0.35)
    fm1.trace(c, cur, ox, oy, gw, gh, 0.42, CRC, 6.0, 0.13)
    fm1.trace(c, cur, ox, oy, gw, gh, 0.42, CRC, 2.4)


def flow(c, x, y):
    """Place de CROSS AUDIO dans le signal."""
    boxes = [('CHAÎNE WT', WTC, 0), ('CHAÎNE FM', FMC, 1), (f'CROSS AUDIO · {MODES[MODE]}', CRC, 2), ('CHAÎNE GLOBALE', CER, 3)]
    pos = {0: (x, y - 14, 112), 1: (x, y + 14, 112), 2: (x + 160, y, 176), 3: (x + 382, y, 132)}
    for t, colr, k in boxes:
        bx, by, bw = pos[k]
        c.drawRRect(rr(bx, by - 11, bw, 22, 5), P(color=col('#2F434D')))
        c.drawRRect(rr(bx, by - 11, bw, 22, 5), P(stroke=1.1, color=col(colr)))
        text(c, t, bx + bw / 2, by + 4, TF_SB, 8.6, col('#FFFFFF'), align='center', sp=0.6)
    for sy in (y - 14, y + 14):
        c.drawLine(x + 114, sy, x + 140, sy, P(stroke=1.2, color=col(GRA, 0.6)))
        c.drawLine(x + 140, sy, x + 156, y, P(stroke=1.2, color=col(GRA, 0.6)))
    fm1.arrow_head(c, (x + 150, y), (x + 158, y), col(GRA, 0.7), 6)
    c.drawLine(x + 338, y, x + 378, y, P(stroke=1.2, color=col(GRA, 0.6)))
    fm1.arrow_head(c, (x + 370, y), (x + 380, y), col(GRA, 0.7), 6)


# ------------------------------------------------------------------------------------------------ page
def main(out_path):
    surf, c = o1.page_base(2, ['WT → FM', 'FM → WT', 'AUDIO'], '1440x900-cross-levers.png')
    o1.plate(c, 10, 158, 700, 734, 'AUDIO', 'comment la table et la FM se mélangent')
    mix_map(c, 46, 210, 628, 664)
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce qui part vers la chaîne globale')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 212, 'MÉLANGE')
    o1.selector(c, 752, 572, 'MODE', MODES, MODE, w=140)
    o1.moog(c, 1000, 630, 'AMOUNT', f'{AMT:.2f}', AMT)
    o2.selector_off(c, 1170, 580, 'AM DIR', ['WT > FM', 'FM > WT'], AM_DIR, w=140)
    text(c, 'seulement en AM', 1240, 690, TF_M, 8.8, col(GRA, 0.6), align='center')
    o1.subcard(c, 730, 738, 686, 88, 'PLACE DANS LE SIGNAL')
    flow(c, 900, 788)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Carte : chaque mode montre ce qu’il ferait des deux chaînes ; clic sur un mode pour le choisir.', 842)
    note('AMOUNT : position du fondu (CROSSFADE), part de multiplication (RING), profondeur (AM).', 856)
    note('Pointillé : sans effet ici (AMOUNT en MIX ; AM DIR hors du mode AM).', 870)
    text(c, 'Maquette U1 · CROSS, onglet 3 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out_path, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

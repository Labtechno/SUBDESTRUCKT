#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 2 de la page FM (ACCORD & SOURCE, nom
# provisoire), 1440 x 900, dans la logique de WAVETABLE et de l'onglet RÉSEAU validés (« 3 onglets par étape », les
# quatre opérateurs côte à côte). Exemple cohérent avec l'onglet RÉSEAU : ratios 1, 2, 3, 4 (TUNING sur RATIO, donc
# FIXED sans effet) ; OP4 lit la table d'ondes (WT X 0.40, WT Y 0.36), les autres une sinusoïde (WT X et WT Y sans
# effet) ; OP3 sans effet audible (voir RÉSEAU). Règles de pertinence : source/core/RandomContext.cpp (lecture seule).
# Usage : u1_fm2.py <sortie.png>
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
FMC = fm1.FMC
o1.CYA = FMC
d2 = o1.d2
col, P, text, lin, rr = o1.col, o1.P, o1.text, o1.lin, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

OPS = {
    1: dict(ratio=1.0, wave='Sine', sub='entendu dans le mix'),
    2: dict(ratio=2.0, wave='Sine', sub='transforme OP1'),
    3: dict(ratio=3.0, wave='Sine', sub='sans effet ici (voir RÉSEAU)'),
    4: dict(ratio=4.0, wave='Wavetable', sub='transforme OP2 et OP3', wt=(0.40, 0.36)),
}
USELESS = fm1.USELESS


def rpos(r):                      # échelle des ratios : de ×0.25 à ×16, par octaves
    return (math.log2(r) + 2) / 6


def glyph(c, x, y, w, h, wave, color, alpha=1.0):
    p = skia.Path()
    for k in range(41):
        t = k / 40
        if wave == 'Wavetable':
            v = 0.7 * math.sin(2 * math.pi * t) + 0.3 * math.sin(6 * math.pi * t) + 0.15 * math.copysign(1, math.sin(2 * math.pi * t))
            v /= 1.05
        else:
            v = math.sin(2 * math.pi * t)
        q = (x + t * w, y + h / 2 - v * h / 2)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=1.5, color=col(color, alpha)))


# ------------------------------------------------------------------------------------------------ carte des hauteurs
def ratio_map(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'RATIOS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, '·  PAR RAPPORT À LA NOTE JOUÉE', x + 70, y + 20, TF_SB, 9, col(CER, 0.6), sp=0.8)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    ax, aw = x + 132, w - 156
    top, bottom = y + 50, y + h - 12
    for r in range(1, 17):                                  # lignes des harmoniques de la note
        gx = ax + rpos(r) * aw
        c.drawLine(gx, top, gx, bottom, P(stroke=0.6, color=col('#8FB3C2', 0.16)))
    for r, lab in ((0.25, '×0.25'), (0.5, '×0.5'), (1, '×1'), (2, '×2'), (4, '×4'), (8, '×8'), (16, '×16')):
        gx = ax + rpos(r) * aw
        c.drawLine(gx, top, gx, bottom, P(stroke=1.0 if r != 1 else 1.4, color=col('#8FB3C2' if r != 1 else CER, 0.32 if r != 1 else 0.6)))
        text(c, lab, gx, top - 4, TF_SB, 8, col(CER, 0.85 if r == 1 else 0.6), align='center')
    text(c, 'NOTE', ax + rpos(1) * aw + 4, bottom - 4, TF_SB, 7.5, col(CER, 0.7), sp=0.8)
    n, gap = 4, 8
    lh = (bottom - top - 6 - gap * (n - 1)) / n
    for i in range(n):
        k = i + 1
        o = OPS[k]
        ly = top + 6 + i * (lh + gap)
        off = k in USELESS
        c.drawRRect(rr(x + 12, ly, w - 24, lh, 5), P(color=col('#1E2A33', 0.30 if off else 0.45)))
        if off:
            p = P(stroke=1.0, color=col(CER, 0.45)); p.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
            c.drawRRect(rr(x + 12, ly, w - 24, lh, 5), p)
        else:
            c.drawRRect(rr(x + 12, ly + 6, 3, lh - 12, 1.5), P(color=col(FMC)))
        text(c, f'OP{k}', x + 24, ly + lh / 2 + 4.5, TF_B, 12, col('#FFFFFF', 0.55 if off else 1), sp=0.6)
        glyph(c, x + 66, ly + lh / 2 - 7, 46, 14, o['wave'], CER if off else FMC, 0.5 if off else 0.9)
        mx, my = ax + rpos(o['ratio']) * aw, ly + lh / 2
        if not off:
            c.drawCircle(mx, my, 11, P(color=col(FMC, 0.16)))
        c.drawCircle(mx, my, 5.5, P(color=col(CER if off else FMC, 0.55 if off else 1)))
        text(c, f'×{o["ratio"]:.2f}', mx + 12, my + 3.5, TF_SB, 9, col(CER if off else FMC, 0.6 if off else 1))


# ------------------------------------------------------------------------------------------------ carte d'un opérateur
def section(c, x, y, t):
    text(c, t, x, y, TF_SB, 9.5, col(GRA, 0.85), sp=0.8)
    tw = d2.d1_text_w(t, TF_SB, 9.5, 0.8)
    c.drawLine(x + tw + 8, y - 3.5, x + 320, y - 3.5, P(stroke=0.8, color=col(GRA, 0.16)))


def inactive(c, x, y, label):
    d2.nexus(c, x, y, label, '', 0.0, FMC, state='inactive')
    o2.dotted_box(c, x - 2, y - 2, 68, 78)


def operator(c, k, x, y, w, h):
    o = OPS[k]
    o1.plate(c, x, y, w, h, f'OP{k}', o['sub'])
    section(c, x + 16, y + 60, 'ACCORD')
    o1.moog(c, x + 72, y + 126, 'RATIO', f'×{o["ratio"]:.2f}', rpos(o['ratio']), nums={0: '0.25', 5: '2', 10: '16'})
    o1.selector(c, x + 140, y + 68, 'TUNING', ['RATIO', 'FIXED'], 0, w=118)
    inactive(c, x + 272, y + 82, 'FIXED')
    for j, (lab, val) in enumerate((('COARSE', '0 st'), ('FINE', '0 ct'), ('OFFSET', '0.00 Hz'))):
        d2.nexus(c, x + 140 + j * 66, y + 156, lab, val, 0.5, FMC, bipolar=True)
    section(c, x + 16, y + 252, 'SOURCE')
    d2.field(c, x + 16, y + 276, 170, 32, o['wave'], None, FMC)
    text(c, 'WAVE', x + 16, y + 324, TF_SB, 8.6, col(GRA, 0.7), sp=0.5)
    if 'wt' in o:
        d2.nexus(c, x + 200, y + 266, 'WT X', f'{o["wt"][0]:.2f}', o['wt'][0], FMC)
        d2.nexus(c, x + 272, y + 266, 'WT Y', f'{o["wt"][1]:.2f}', o['wt'][1], FMC)
    else:
        inactive(c, x + 200, y + 266, 'WT X')
        inactive(c, x + 272, y + 266, 'WT Y')


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(1, ['RÉSEAU', 'ACCORD & SOURCE', 'JEU & MIX'], '1440x900-sound-design-1.png')
    o1.plate(c, 10, 158, 700, 358, 'HAUTEURS', 'où sonne chaque opérateur')
    ratio_map(c, 46, 210, 628, 284)
    text(c, 'Sur une ligne : son harmonique ; entre deux lignes : son métallique.  Pointillé : sans effet ici.', 46, 508, TF_M, 9.5, col(GRA, 0.62))
    o1.plate(c, 716, 158, 714, 358, 'ONDE', 'ce que le réseau fait au son')
    fm1.result(c, 734, 210, 678, 284)
    text(c, 'Maquette U1 · FM, onglet 2 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 734, 508, TF_R, 9, col(GRA, 0.45))
    for i in range(4):
        operator(c, i + 1, 10 + i * 356, 522, 352, 370)
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

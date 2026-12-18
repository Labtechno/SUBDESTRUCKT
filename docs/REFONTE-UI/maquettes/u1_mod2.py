#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 2 de la page MODULATION (LFO, nom provisoire),
# 1440 x 900, sur le modèle de l'onglet ENVELOPPES validé le 18 décembre 2026. Exemple : LFO1 choisi, Sine, RATE 1.00 Hz,
# SYNC Off (DIV sans effet), PHASE 0, RETRIG Free ; OPTIONS DELAY 0.25 s, RISE 1.00 s, SMOOTH 0, ONE SHOT Off. Les six
# réglages et les quatre OPTIONS sont visibles ensemble (le bouton OPTIONS ne sert plus qu'à rien : il disparaît, aucune
# fonction perdue). Usage : u1_mod2.py <sortie.png>
import importlib.util, math, random, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


m1 = load('mod1', 'u1_mod1.py')
o1, o2, d2 = m1.o1, m1.o2, m1.d2
MODC = m1.MODC
o1.CYA = MODC
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

SHAPES = ['Sine', 'Triangle', 'Saw Up', 'Saw Down', 'Square', 'Random Hold', 'Random Smooth', 'Custom']
_rng = random.Random(7)
_RND = [_rng.uniform(-1, 1) for _ in range(64)]


def shape(name, ph):
    ph %= 1.0
    if name == 'Sine':
        return math.sin(2 * math.pi * ph)
    if name == 'Triangle':
        return 1 - 4 * abs(ph - 0.5) if True else 0
    if name == 'Saw Up':
        return 2 * ph - 1
    if name == 'Saw Down':
        return 1 - 2 * ph
    if name == 'Square':
        return 1 if ph < 0.5 else -1
    if name == 'Random Hold':
        return _RND[int(ph * 8) % 64]
    if name == 'Random Smooth':
        i = ph * 8
        a, b = _RND[int(i) % 64], _RND[(int(i) + 1) % 64]
        f = i - int(i)
        return a + (b - a) * (0.5 - 0.5 * math.cos(math.pi * f))
    # Custom : forme dessinée
    return 0.8 * math.sin(2 * math.pi * ph) * (1 - ph) + 0.4 * math.sin(6 * math.pi * ph) * ph


LFOS = {'LFO1': ('Sine', 1.0), 'LFO2': ('Triangle', 0.5), 'LFO3': ('Random Hold', 4.0), 'LFO4': ('Custom', 2.0)}
LINKED = {'LFO1': 'WT X'}   # exemple : seul LFO1 est relié (MATRIX) ; les autres n'agissent pas
SEL = 'LFO1'
DELAY, RISE = 0.25, 1.0


def trace(c, f, x, y, w, h, colr, width, alpha=1.0, n=None):
    n = n or int(w)
    p = skia.Path()
    for k in range(n + 1):
        q = (x + k / n * w, y + h / 2 - f(k / n) * h * 0.42)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=width, color=col(colr, alpha)))


# ------------------------------------------------------------------------------------------------ gauche
def thumbs(c, x, y, w):
    n = len(LFOS)
    cw = (w - 10 * (n - 1)) / n
    for i, (name, (sh, rate)) in enumerate(LFOS.items()):
        cx = x + i * (cw + 10)
        on = name == SEL
        g = skia.Path(); g.addRRect(rr(cx, y, cw, 70, 6))
        d2.smoke(c, g, (cx, y, cw, 70))
        linked = name in LINKED
        if linked or on:
            c.drawRRect(rr(cx, y, cw, 70, 6), P(stroke=1.6 if on else 0.8, color=col(MODC if on else CER, 1 if on else 0.35)))
        if not linked:
            o2.dotted_box(c, cx, y, cw, 70)
        text(c, name, cx + 10, y + 17, TF_B, 10.5, col('#FFFFFF' if on else CER, 1 if on else (0.8 if linked else 0.55)), sp=0.6)
        text(c, ('→ ' + LINKED[name]) if linked else 'AUCUNE LIAISON', cx + cw - 8, y + 16, TF_SB, 7.2,
             col(MODC if linked else CER, 0.95 if linked else 0.55), align='right', sp=0.4)
        trace(c, lambda u: shape(sh, u * 2), cx + 8, y + 24, cw - 16, 40, MODC if on else '#9FB3C2', 1.8 if on else 1.2, 1 if on else (0.6 if linked else 0.35))


def editor(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    sh = LFOS[SEL][0]
    text(c, f'{SEL} · FORME', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, 'dessiner ici : forme Custom', x + w - 14, y + 20, TF_SB, 8, col(CER, 0.65), align='right', sp=0.6)
    ox, oy, gw, gh = x + 24, y + 40, w - 48, 236
    for k in range(5):
        gx = ox + gw * k / 4
        c.drawLine(gx, oy, gx, oy + gh, P(stroke=0.6, color=col('#8FB3C2', 0.14)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.3)))
    p = skia.Path()
    for k in range(int(gw) + 1):
        q = (ox + k, oy + gh / 2 - shape(sh, k / gw) * gh * 0.42)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=6, color=col(MODC, 0.14)))
    c.drawPath(p, P(stroke=2.4, color=col(MODC)))
    ph = 0.30                                          # position jouée en direct
    px, py = ox + gw * ph, oy + gh / 2 - shape(sh, ph) * gh * 0.42
    c.drawLine(px, oy, px, oy + gh, P(stroke=1.0, color=col(MODC, 0.35)))
    c.drawCircle(px, py, 9, P(color=col(MODC, 0.25)))
    c.drawCircle(px, py, 4.5, P(color=col('#DCEBFF')))
    text(c, 'PHASE 0', ox + 4, oy + gh + 14, TF_SB, 7.6, col(CER, 0.6), sp=0.6)
    text(c, '1 cycle', ox + gw, oy + gh + 14, TF_SB, 7.6, col(CER, 0.6), align='right', sp=0.6)
    # carte des formes : clic sur une case pour choisir
    text(c, 'FORMES', x + 24, y + 316, TF_SB, 8.4, col(CER, 0.75), sp=1.1)
    cw, ch = (w - 48 - 30) / 4, 104
    for i, s in enumerate(SHAPES):
        cx, cy = x + 24 + (i % 4) * (cw + 10), y + 326 + (i // 4) * (ch + 10)
        on = s == sh
        c.drawRRect(rr(cx, cy, cw, ch, 6), P(color=col(MODC, 0.14) if on else col('#1E2A33', 0.42)))
        c.drawRRect(rr(cx, cy, cw, ch, 6), P(stroke=1.6 if on else 0.8, color=col(MODC if on else CER, 1 if on else 0.28)))
        text(c, s.upper(), cx + 10, cy + 18, TF_SB, 8.4, col('#FFFFFF' if on else CER, 1 if on else 0.8), sp=0.6)
        trace(c, lambda u, s=s: shape(s, u), cx + 10, cy + 28, cw - 20, ch - 38, MODC if on else '#9FB3C2', 2.0 if on else 1.2, 1 if on else 0.65)


# ------------------------------------------------------------------------------------------------ droite
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, f'{SEL} › DANS LE TEMPS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for k, (t, colr) in enumerate((('SORTIE DU LFO', MODC), ('DELAY · RISE', '#C9D6DE'))):
        lx = x + 300 + k * 130
        c.drawLine(lx, y + 16.5, lx + 12, y + 16.5, P(stroke=2.0, color=col(colr)))
        text(c, t, lx + 16, y + 20, TF_SB, 8, col(colr, 0.9), sp=0.4)
    sh, rate = LFOS[SEL]
    span = 4.0
    ox, oy, gw, gh = x + 16, y + 40, w - 32, h - 62
    mid = oy + gh / 2
    for k in range(5):
        gx = ox + gw * k / 4
        c.drawLine(gx, oy, gx, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
        text(c, f'{k} s', gx, oy + gh + 14, TF_SB, 7.6, col(CER, 0.55), align='center')
    c.drawLine(ox, mid, ox + gw, mid, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    amp = lambda t: 0.0 if t < DELAY else min(1.0, (t - DELAY) / RISE) if RISE else 1.0
    q = skia.Path()
    for k in range(int(gw) + 1):
        t = k / gw * span
        pt = (ox + k, mid - amp(t) * gh * 0.42)
        q.moveTo(*pt) if k == 0 else q.lineTo(*pt)
    g = P(stroke=1.2, color=col('#C9D6DE', 0.6)); g.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    c.drawPath(q, g)
    p = skia.Path()
    for k in range(int(gw) * 2 + 1):
        t = k / (gw * 2) * span
        pt = (ox + k / 2, mid - amp(t) * shape(sh, t * rate) * gh * 0.42)
        p.moveTo(*pt) if k == 0 else p.lineTo(*pt)
    c.drawPath(p, P(stroke=6, color=col(MODC, 0.13)))
    c.drawPath(p, P(stroke=2.2, color=col(MODC)))
    gn = P(stroke=1.0, color=col(CER, 0.55)); gn.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    c.drawLine(ox, oy, ox, oy + gh, gn)
    text(c, 'NOTE ON', ox + 4, oy + 12, TF_SB, 7.6, col(CER, 0.7), sp=0.8)


def main(out):
    surf, c = o1.page_base(1, ['ENVELOPPES', 'LFO', 'HASARD & SUIVEURS'], '1440x900-sound-design-4.png')
    o1.plate(c, 10, 158, 700, 734, 'LFO', 'des mouvements qui se répètent')
    thumbs(c, 46, 206, 628)
    editor(c, 46, 290, 628, 584)
    o1.plate(c, 716, 158, 714, 734, 'MOUVEMENT', 'ce que le LFO fait dans le temps')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 212, f'RÉGLAGES · {SEL}')
    o1.moog(c, 800, 626, 'RATE', '1.00 Hz', 0.33)
    o1.selector(c, 872, 572, 'SYNC', ['OFF', 'ON'], 0, w=100)
    d2.field(c, 984, 610, 104, 30, '1/4', '6 / 15', None, state='rest')
    o2.dotted_box(c, 978, 586, 116, 60)
    text(c, 'DIV', 1036, 602, TF_SB, 9.6, col(GRA, 0.45), align='center', sp=0.35)
    text(c, 'seulement si SYNC est sur ON', 1036, 664, TF_M, 8.4, col(GRA, 0.6), align='center')
    d2.nexus(c, 1110, 586, 'PHASE', '0.000', 0.0, MODC)
    o1.selector(c, 1190, 572, 'RETRIG', ['FREE', 'NOTE'], 0, w=110)
    o1.subcard(c, 730, 738, 686, 88, 'OPTIONS')
    for j, (lab, val, v) in enumerate((('DELAY', '0.25 s', 0.12), ('RISE', '1.00 s', 0.3), ('SMOOTH', '0.00 s', 0.0))):
        d2.nexus(c, 900 + j * 80, 748, lab, val, v, MODC)
    o1.selector(c, 1150, 746, 'ONE SHOT', ['OFF', 'ON'], 0, w=110)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Vignettes : clic pour choisir un LFO.  Formes : clic sur une case ; dessiner dans l’éditeur crée la forme Custom.', 842)
    note('Écran : la sortie du LFO après DELAY et RISE.  Les six réglages et les OPTIONS sont visibles ensemble.', 856)
    note('Pointillé : sans effet ici (LFO relié à rien ; DIV quand SYNC est sur OFF ; RATE quand SYNC est sur ON).', 870)
    text(c, 'Maquette U1 · MODULATION, onglet 2 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 1 de la page MODULATION (ENVELOPPES, nom
# provisoire), 1440 x 900, dans la logique des pages validées (« MODULATION : proposez », 18 décembre 2026). Découpage
# proposé : ENVELOPPES · LFO · HASARD & SUIVEURS. Accent de la modulation (tok::mod). Exemple : AMP choisie (DLY 0,
# ATK 5 ms, HOLD 0, DEC 250 ms, SUS 0.80, REL 300 ms, VEL 1.00, CURVE Linear, TRIG Voice, SYNC Off ; LOOP absent pour AMP) ;
# autres enveloppes à des valeurs d'exemple variées. V2 (18 décembre 2026) : enveloppes renommées ENV 1 à 4 (décision du
# propriétaire : « ENV 1 · 2 · 3 · 4 », « Partout ») ; chaque vignette dit où va l'enveloppe ; reliée à rien = pointillé et
# « AUCUNE LIAISON » (« Oui, partout »). Exemple : ENV 1 reliée à FM OP2>OP1, ENV 2 à 4 reliées à rien.
# Usage : u1_mod1.py <sortie.png>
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
MODC = '#7FA9E8'
o1.CYA = MODC
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

ENVS = {   # nom : (DLY, ATK, HOLD, DEC, SUS, REL, LOOP)
    'AMP': (0.0, 0.005, 0.0, 0.25, 0.80, 0.30, False),
    'ENV 1': (0.0, 0.40, 0.0, 0.30, 0.50, 0.60, False),
    'ENV 2': (0.0, 0.01, 0.0, 0.80, 0.20, 0.30, False),
    'ENV 3': (0.0, 0.10, 0.05, 0.20, 0.30, 0.20, True),
    'ENV 4': (0.0, 0.01, 0.0, 0.30, 0.50, 0.30, False),
}
LINKED = {'AMP': 'VOLUME · EN DUR', 'ENV 1': 'FM OP2>OP1'}   # les autres : reliées à rien (état initial)
TH = 80
SEL = 'AMP'
NOTE_OFF = 1.0


def env_value(e, t):
    dly, atk, hold, dec, sus, rel, loop = e
    def held(t):
        if t < dly:
            return 0.0
        t -= dly
        if t < atk:
            return t / atk if atk else 1.0
        t -= atk
        if t < hold:
            return 1.0
        t -= hold
        if t < dec:
            return 1.0 - (1.0 - sus) * (t / dec)
        if loop:
            return held(dly + ((t - dec) % (atk + hold + dec)))
        return sus
    if t <= NOTE_OFF:
        return held(t)
    v0 = held(NOTE_OFF)
    r = (t - NOTE_OFF) / rel if rel else 1.0
    return max(0.0, v0 * (1 - r))


def env_path(e, x, y, w, h, span=2.0, n=400):
    p = skia.Path()
    for k in range(n + 1):
        t = k / n * span
        q = (x + k / n * w, y + h - env_value(e, t) * h)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    return p


# ------------------------------------------------------------------------------------------------ vignettes et éditeur
def thumbs(c, x, y, w):
    n = len(ENVS)
    cw = (w - 10 * (n - 1)) / n
    for i, (name, e) in enumerate(ENVS.items()):
        cx = x + i * (cw + 10)
        on = name == SEL
        linked = name in LINKED
        g = skia.Path(); g.addRRect(rr(cx, y, cw, TH, 6))
        d2.smoke(c, g, (cx, y, cw, TH))
        if linked or on:
            c.drawRRect(rr(cx, y, cw, TH, 6), P(stroke=1.6 if on else 0.8, color=col(MODC if on else CER, 1 if on else 0.35)))
        if not linked:
            o2.dotted_box(c, cx, y, cw, TH)
        text(c, name, cx + 10, y + 17, TF_B, 10.5, col('#FFFFFF' if on else CER, 1 if on else (0.8 if linked else 0.55)), sp=0.6)
        if e[6]:
            text(c, 'LOOP', cx + cw - 8, y + 16, TF_SB, 7, col(MODC, 0.9 if linked else 0.5), align='right', sp=0.8)
        p = env_path(e, cx + 8, y + 24, cw - 16, 34)
        c.drawPath(p, P(stroke=1.8 if on else 1.2, color=col(MODC if on else '#9FB3C2', 1 if on else (0.6 if linked else 0.35))))
        text(c, ('→ ' + LINKED[name]) if linked else 'AUCUNE LIAISON', cx + 10, y + TH - 8, TF_SB, 7.2,
             col(MODC if linked else CER, 0.95 if linked else 0.55), sp=0.4)


def editor(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, f'ENVELOPPE {SEL}', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    for k, t in enumerate(('−', '+', 'TOUT VOIR')):
        bw = 26 if k < 2 else 74
        bx = x + w - 196 + (0 if k == 0 else (32 if k == 1 else 64))
        c.drawRRect(rr(bx, y + 8, bw, 17, 3), P(stroke=0.9, color=col(CER, 0.6)))
        text(c, t, bx + bw / 2, y + 20, TF_SB, 8.6, col(CER, 0.85), align='center', sp=0.4)
    e = ENVS[SEL]
    ox, oy, gw, gh = x + 46, y + 56, w - 70, h - 120
    for k in range(5):
        gx = ox + gw * k / 4
        c.drawLine(gx, oy, gx, oy + gh, P(stroke=0.6, color=col('#8FB3C2', 0.16)))
        text(c, ('0', '500 ms', '1 s', '1,5 s', '2 s')[k], gx, oy + gh + 16, TF_SB, 8, col(CER, 0.6), align='center')
    for k in range(5):
        gy = oy + gh * k / 4
        c.drawLine(ox, gy, ox + gw, gy, P(stroke=0.6, color=col('#8FB3C2', 0.12)))
    text(c, '1', ox - 10, oy + 4, TF_SB, 8, col(CER, 0.55), align='right')
    text(c, '0', ox - 10, oy + gh + 3, TF_SB, 8, col(CER, 0.55), align='right')
    nx = ox + gw * NOTE_OFF / 2
    g = P(stroke=1.0, color=col(CER, 0.55)); g.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    c.drawLine(ox, oy - 8, ox, oy + gh, g)
    c.drawLine(nx, oy - 8, nx, oy + gh, g)
    text(c, 'NOTE ON', ox + 4, oy - 12, TF_SB, 7.6, col(CER, 0.7), sp=0.8)
    text(c, 'NOTE OFF', nx + 4, oy - 12, TF_SB, 7.6, col(CER, 0.7), sp=0.8)
    p = env_path(e, ox, oy, gw, gh)
    fill = skia.Path(p); fill.lineTo(ox + gw, oy + gh); fill.lineTo(ox, oy + gh); fill.close()
    c.drawPath(fill, P(color=col(MODC, 0.14)))
    c.drawPath(p, P(stroke=2.4, color=col(MODC)))
    dly, atk, hold, dec, sus, rel, _ = e
    pts = [(0, 0), (dly + atk, 1), (dly + atk + hold + dec, sus), (NOTE_OFF, sus), (NOTE_OFF + rel, 0)]
    for t, v in pts:                                   # poignées des segments
        px, py = ox + gw * t / 2, oy + gh - v * gh
        c.drawCircle(px, py, 6, P(color=col('#1E2A33')))
        c.drawCircle(px, py, 6, P(stroke=1.8, color=col('#FFFFFF')))
    for (t0, v0), (t1, v1) in zip(pts[1:], pts[2:]):  # poignées de courbe, au milieu des segments
        tm = (t0 + t1) / 2
        px, py = ox + gw * tm / 2, oy + gh - env_value(e, tm) * gh
        d = skia.Path(); d.moveTo(px, py - 5); d.lineTo(px + 5, py); d.lineTo(px, py + 5); d.lineTo(px - 5, py); d.close()
        c.drawPath(d, P(color=col(MODC, 0.9)))
    tl = 0.62                                          # position jouée en direct
    px, py = ox + gw * tl / 2, oy + gh - env_value(e, tl) * gh
    c.drawLine(px, oy, px, oy + gh, P(stroke=1.0, color=col(MODC, 0.35)))
    c.drawCircle(px, py, 9, P(color=col(MODC, 0.25)))
    c.drawCircle(px, py, 4.5, P(color=col('#DCEBFF')))
    for t, lab in ((0.12, 'ATK 5 ms'), (0.26, 'DEC 250 ms'), (0.66, 'SUS 0.80'), (1.15, 'REL 300 ms')):
        text(c, lab, ox + gw * t / 2, oy + gh - 0.95 * gh + (0 if t < 0.2 else 26), TF_SB, 8.2, col(CER, 0.75), align='center', sp=0.4)


# ------------------------------------------------------------------------------------------------ écran
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, f'{SEL} › SON', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 150 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(MODC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(MODC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(MODC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr) in enumerate((('ENVELOPPE', MODC), ('SON', '#C9D6DE'))):
        lx = x + 454 + k * 90
        c.drawLine(lx, y + 16.5, lx + 12, y + 16.5, P(stroke=2.0, color=col(colr)))
        text(c, t, lx + 16, y + 20, TF_SB, 8, col(colr, 0.9), sp=0.4)
    e = ENVS[SEL]
    ox, oy, gw, gh = x + 16, y + 40, w - 32, h - 56
    mid = oy + gh / 2
    c.drawLine(ox, mid, ox + gw, mid, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    p = skia.Path()
    n = int(gw * 2)
    for k in range(n + 1):
        t = k / n * 2.0
        a = env_value(e, t)
        v = math.sin(2 * math.pi * 55 * t) * (0.75 + 0.25 * math.sin(2 * math.pi * 167 * t))
        q = (ox + k / n * gw, mid - a * v * gh * 0.45)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=1.0, color=col('#C9D6DE', 0.8)))
    for sgn in (1, -1):
        q = skia.Path()
        for k in range(401):
            t = k / 400 * 2.0
            pt = (ox + k / 400 * gw, mid - sgn * env_value(e, t) * gh * 0.45)
            q.moveTo(*pt) if k == 0 else q.lineTo(*pt)
        c.drawPath(q, P(stroke=2.2, color=col(MODC)))


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(0, ['ENVELOPPES', 'LFO', 'HASARD & SUIVEURS'], '1440x900-sound-design-4.png')
    o1.plate(c, 10, 158, 700, 734, 'ENVELOPPES', 'comment un réglage évolue pendant une note')
    thumbs(c, 46, 206, 628)
    editor(c, 46, 296, 628, 578)
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que l’enveloppe fait au son')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 212, f'RÉGLAGES · {SEL}')
    vals = (('DLY', '0 ms', 0.0), ('ATK', '5 ms', 0.05), ('HOLD', '0 ms', 0.0), ('DEC', '250 ms', 0.35), ('SUS', '0.80', 0.8),
            ('REL', '300 ms', 0.38), ('VEL', '1.00', 1.0))
    for j, (lab, val, v) in enumerate(vals):
        d2.nexus(c, 744 + j * 94, 550, lab, val, v, MODC)
    o1.selector(c, 744, 632, 'CURVE', ['LINEAR', 'EXPONENTIAL'], 0, w=150)
    o1.selector(c, 904, 632, 'TRIG', ['VOICE', 'NOTE', 'GATE'], 0, w=110)
    o2.selector_off(c, 1024, 632, 'LOOP', ['OFF', 'LOOP'], 0, w=100)
    o1.selector(c, 1134, 632, 'SYNC', ['OFF', 'ON'], 0, w=100)
    text(c, 'LOOP : pas pour AMP', 1074, 724, TF_M, 8.6, col(GRA, 0.6), align='center')
    o1.subcard(c, 730, 738, 686, 88, 'OÙ VA CETTE ENVELOPPE')
    for k, (t, colr) in enumerate((('VOLUME DU SON', MODC),)):
        c.drawRRect(rr(940, 772, 150, 24, 12), P(color=col('#2F434D')))
        c.drawRRect(rr(940, 772, 150, 24, 12), P(stroke=1.1, color=col(colr)))
        text(c, t, 1015, 788, TF_SB, 8.8, col('#FFFFFF'), align='center', sp=0.6)
    text(c, 'AMP règle toujours le volume.', 1106, 782, TF_M, 9, col(GRA, 0.62))
    text(c, 'ENV 1 à 4 vont où vous les reliez (page MATRIX).', 1106, 797, TF_M, 9, col(GRA, 0.62))
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Vignettes : la forme de chaque enveloppe et où elle va ; clic pour la choisir.  Éditeur : glisser points et losanges.', 842)
    note('Point lumineux : où en est l’enveloppe en ce moment.  − / + / TOUT VOIR : zoom de l’éditeur.', 856)
    note('Pointillé : sans effet ici (LOOP pour AMP ; enveloppe reliée à rien).  ENV 1 à 4 : ex-ENV WT, FM, AUX1, AUX2.', 870)
    text(c, 'Maquette U1 · MODULATION, onglet 1 (nom provisoire) · V2 · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

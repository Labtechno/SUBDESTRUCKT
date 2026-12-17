#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 1 de la page CROSS (WT → FM, nom provisoire),
# 1440 x 900, dans la logique de WAVETABLE et de FM (choix du propriétaire du 18 décembre 2026 : « Proposez, même
# logique » ; « WT→FM · FM→WT · AUDIO », CROSS LVL, DIR et RESET en tête du premier onglet). Accent CROSS (tok::cross).
# Exemple (capture du 13 décembre) : DIR Both, CROSS LVL 1.00, WT→FM 1.00 ; WT→OP1 0.50 rad, levier ouvert ; WT→OP2 à
# WT→OP4 leviers fermés (sans effet). Leviers : composant conservé (retour des menus du 13 décembre).
# Usage : u1_cross1.py <sortie.png>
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
CRC, FMC, WTC = '#B095FF', fm1.FMC, '#00D9CF'
o1.CYA = CRC
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, GRA, TIT = o1.CER, o1.GRA, o1.TIT
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

WT_FM, CROSS_LVL = 1.00, 1.00
DEPTH = {1: 0.50, 2: 0.50, 3: 0.50, 4: 0.50}
LEVER = {1: True, 2: False, 3: False, 4: False}
ROLE = {1: 'entendu', 2: 'transforme OP1', 3: 'sans effet', 4: 'transforme OP2, OP3'}


def wt_wave(t):
    return o2.W0(t)


def fm_cross(t):                 # sortie FM avec la table d'ondes qui module OP1
    m4 = math.sin(2 * math.pi * 4 * t + 0.30 * math.sin(2 * math.pi * 4 * t))
    m2 = math.sin(2 * math.pi * 2 * t + 0.80 * m4)
    return math.sin(2 * math.pi * t + 1.20 * m2 + DEPTH[1] * CROSS_LVL * WT_FM * 1.6 * wt_wave(t))


# ------------------------------------------------------------------------------------------------ pièces
def lever(c, x, y, on, s=1.0):
    """Levier CROSS (composant conservé) : cadre, voyant, bague et manette (haut : ouvert ; bas : fermé)."""
    w, h = 24 * s, 34 * s
    c.drawRRect(rr(x, y, w, h, 5 * s), P(color=col('#E9EDF0')))
    c.drawRRect(rr(x, y, w, h, 5 * s), P(stroke=1.2, color=col(CRC)))
    c.drawCircle(x + w / 2, y + 6 * s, 2.6 * s, P(color=col(CRC if on else '#9AA3AA')))
    cx, cy = x + w / 2, y + 21 * s
    c.drawCircle(cx, cy, 8 * s, P(shader=rad(cx - 2, cy - 2, 10 * s, [col('#F4F6F8'), col('#B8C1C8'), col('#7D8790')], [0, 0.6, 1])))
    c.drawCircle(cx, cy, 4.2 * s, P(color=col('#3E4E5B')))
    ty = cy - 9 * s if on else cy + 9 * s
    c.drawLine(cx, cy, cx + 2 * s, ty, P(stroke=3.2 * s, color=col('#C9D1D8')))
    c.drawCircle(cx + 2 * s, ty, 3.4 * s, P(shader=rad(cx, ty - 1, 4 * s, [col('#FFFFFF'), col('#AEB8C0')])))


def node(c, cx, cy, n, w=118, h=58):
    x, y = cx - w / 2, cy - h / 2
    off = n in fm1.USELESS
    c.drawRRect(rr(x, y, w, h, 8), P(color=col('#2F434D', 0.95)))
    p = P(stroke=1.3, color=col(CER if off else FMC, 0.55 if off else 1))
    if off:
        p.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    c.drawRRect(rr(x, y, w, h, 8), p)
    text(c, f'OP{n}', x + 12, y + 21, TF_B, 12.5, col('#FFFFFF', 0.55 if off else 1), sp=0.6)
    text(c, f'×{fm1.RATIO[n]:.2f}', x + w - 10, y + 21, TF_SB, 9.5, col(CER, 0.5 if off else 0.85), align='right')
    text(c, ROLE[n], x + 12, y + 42, TF_M, 8.8, col(CER, 0.5 if off else 0.75), sp=0.2)


def wt_block(c, cx, cy, w=150, h=104):
    x, y = cx - w / 2, cy - h / 2
    c.drawRRect(rr(x, y, w, h, 8), P(color=col('#2F434D', 0.95)))
    c.drawRRect(rr(x, y, w, h, 8), P(stroke=1.4, color=col(WTC)))
    text(c, 'TABLE', x + 12, y + 21, TF_B, 12.5, col('#FFFFFF'), sp=0.6)
    text(c, 'Metal Spectra', x + 12, y + 37, TF_M, 8.8, col(CER, 0.75))
    fm1.trace(c, wt_wave, x + 12, y + 46, w - 24, h - 56, 0.42, WTC, 1.6, 1.0, cycles=2.0)


def cross_map(c, x, y, w, h):
    g = o1.mount(c, x, y, w, h)
    text(c, 'LA TABLE TRANSFORME LA FM', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    wx, wy = x + 104, y + h / 2 + 10
    nx = x + w - 92
    ys = [y + 92 + i * (h - 130) / 3 for i in range(4)]
    for i, n in enumerate((1, 2, 3, 4)):
        on = LEVER[n]
        sx, sy = wx + 75 + 6, wy
        ex, ey = nx - 59 - 8, ys[i]
        p = skia.Path(); p.moveTo(sx, sy); p.cubicTo(sx + 120, sy, ex - 120, ey, ex, ey)
        if on:
            wdt = 1.6 + 1.6 * min(DEPTH[n] * CROSS_LVL * WT_FM, 2.0)
            c.drawPath(p, P(stroke=wdt + 7, color=col(CRC, 0.15)))
            c.drawPath(p, P(stroke=wdt, color=col(CRC)))
            fm1.arrow_head(c, (ex - 12, ey), (ex, ey), col(CRC), 10 + wdt)
        else:
            q = P(stroke=1.4, color=col(CER, 0.45)); q.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
            c.drawPath(p, q)
            fm1.arrow_head(c, (ex - 12, ey), (ex, ey), col(CER, 0.45), 7)
        mx, my = (sx + ex) / 2 + 30, (sy + ey) / 2
        lever(c, mx - 50, my - 15, on, 0.88)
        c.drawRRect(rr(mx - 20, my - 8, 44, 16, 8), P(color=col('#1E2A33', 0.92)))
        c.drawRRect(rr(mx - 20, my - 8, 44, 16, 8), P(stroke=0.9 if on else 0.7, color=col(CRC if on else CER, 1 if on else 0.5)))
        text(c, f'{DEPTH[n]:.2f}' if on else 'OFF', mx + 2, my + 3.4, TF_SB, 9, col(CRC if on else CER, 1 if on else 0.7), align='center')
        node(c, nx, ys[i], n)
    wt_block(c, wx, wy)


def wt_fm_glyph(c, x, y, mode):
    """WT ⇄ FM : les sens ouverts par DIR (Both, Forward, Reverse)."""
    for t, bx, colr in (('WT', x, WTC), ('FM', x + 104, FMC)):
        c.drawRRect(rr(bx, y, 44, 28, 6), P(color=col('#2F434D')))
        c.drawRRect(rr(bx, y, 44, 28, 6), P(stroke=1.2, color=col(colr)))
        text(c, t, bx + 22, y + 18.5, TF_B, 11, col('#FFFFFF'), align='center', sp=0.5)
    fwd, rev = mode in (0, 1), mode in (0, 2)
    for k, (on, yy, a, b) in enumerate(((fwd, y + 9, x + 50, x + 98), (rev, y + 19, x + 98, x + 50))):
        p = P(stroke=2.0, color=col(CRC if on else GRA, 1 if on else 0.35))
        if not on:
            p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
        c.drawLine(a, yy, b, yy, p)
        fm1.arrow_head(c, (a, yy), (b, yy), col(CRC if on else GRA, 1 if on else 0.35), 7)


def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'FM WAVE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(FMC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(FMC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(FMC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('SANS CROSS', CER, 0.55), ('AVEC CROSS', FMC, 1.0))):
        lx = x + 452 + k * 86
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.4)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    fm1.trace(c, fm1.fm_out, ox, oy, gw, gh, 0.42, CER, 1.4, 0.35)
    fm1.trace(c, fm_cross, ox, oy, gw, gh, 0.42, FMC, 6.0, 0.13)
    fm1.trace(c, fm_cross, ox, oy, gw, gh, 0.42, FMC, 2.4)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(0, ['WT → FM', 'FM → WT', 'AUDIO'], '1440x900-cross-levers.png')

    # panneau gauche : réglages communs en tête, puis la carte des liens
    o1.plate(c, 10, 158, 700, 734, 'WT → FM', 'la table d’ondes transforme la FM')
    o1.subcard(c, 26, 206, 668, 104, 'MODULATION CROISÉE')
    d2.nexus(c, 40, 234, 'CROSS LVL', f'{CROSS_LVL:.2f}', CROSS_LVL, CRC)
    o1.selector(c, 214, 214, 'DIR', ['BOTH', 'FORWARD', 'REVERSE'], 0, w=118)
    wt_fm_glyph(c, 370, 252, 0)
    d2.key(c, 538, 252, 144, 30, 'CROSS RESET', acc=CRC)
    cross_map(c, 46, 322, 628, 552)

    # panneau droit : l'onde, puis le dosage par sens
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que la table fait à la FM')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 308, 'DOSAGE WT → FM')
    o1.moog(c, 800, 662, 'WT→FM', f'{WT_FM:.2f}', WT_FM)
    for i, n in enumerate((1, 2, 3, 4)):
        x0 = 878 + i * 134
        off = n in fm1.USELESS
        text(c, f'OP{n}', x0 + 58, 590, TF_B, 12, col(GRA, 0.55 if off else 1), align='center', sp=0.5)
        text(c, ROLE[n], x0 + 58, 606, TF_M, 8.8, col(GRA, 0.5 if off else 0.7), align='center')
        lever(c, x0 + 6, 638, LEVER[n])
        if LEVER[n]:
            d2.nexus(c, x0 + 40, 628, f'WT→OP{n}', f'{DEPTH[n]:.2f} rad', min(DEPTH[n] / 8, 1), CRC)
        else:
            d2.nexus(c, x0 + 40, 628, f'WT→OP{n}', '', 0.0, CRC, state='inactive')
            o2.dotted_box(c, x0 + 38, 626, 68, 78)
    text(c, 'Levier ouvert : la liaison agit.  Levier fermé : OFF, valeur gardée en mémoire.', 878, 776, TF_M, 9.4, col(GRA, 0.62))
    text(c, 'DIR sur REVERSE : tout ce sens passe en pointillé.', 878, 792, TF_M, 9.4, col(GRA, 0.62))
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Carte : épaisseur de la flèche = profondeur ; clic sur un levier pour l’ouvrir ou le fermer.', 842)
    note('Couleurs des moteurs : table d’ondes en cyan, opérateurs FM en orange, liens CROSS en violet.', 856)
    note('Pointillé : sans effet ici (levier fermé, sens coupé par DIR, opérateur sans effet audible).', 870)
    text(c, 'Maquette U1 · CROSS, onglet 1 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

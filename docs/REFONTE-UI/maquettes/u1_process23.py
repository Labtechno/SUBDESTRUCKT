#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquettes des onglets 2 et 3 de la page PROCESS (CHAÎNE FM et CHAÎNE
# GLOBALE, noms provisoires), sur le modèle de CHAÎNE WT validé le 18 décembre 2026 (une couleur par module : FILTER ciel,
# DESTRUCT 1 ambre, DESTRUCT 2 rose ; une courbe par module dans l'écran). CHAÎNE GLOBALE porte en plus SORTIE & ACTIONS
# (LIMITER, CEILING, EXCITE, CAPTURE). Exemples : chaîne FM avec FILTER F2 Comb, D1 et D2 sur OFF ; chaîne globale avec
# FILTER et D1 sur OFF, D2 S2 Spectral Freeze (donc CAPTURE utile), aucun filtre en excitation manuelle (EXCITE sans
# effet), LIMITER ON, CEILING -0.3 dB. Usage : u1_process23.py <sortie-fm.png> <sortie-globale.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


pr1 = load('process1', 'u1_process1.py')
o1, o2, fm1, d2 = pr1.o1, pr1.o2, pr1.fm1, pr1.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FC, D1C, D2C, WTC, FMC, CRC = pr1.FC, pr1.D1C, pr1.D2C, pr1.WTC, '#F2A05E', '#B095FF'
FTYPES = pr1.FTYPES
NEUTRAL = '#A2AFBA'


def normalised(f):
    pk = max(abs(f(k / 800)) for k in range(800)) or 1
    return lambda t: f(t) / pk


FM_IN = fm1.fm_out
COMB = normalised(lambda t: FM_IN(t) + 0.7 * FM_IN(t - 0.23) + 0.49 * FM_IN(t - 0.46))       # F2 Comb : échos serrés
GL_IN = lambda t: 0.5 * (pr1.IN(t) + FM_IN(t))                                               # sortie de CROSS AUDIO
FROZEN = normalised(lambda t: 0.6 * math.sin(2 * math.pi * t) + 0.3 * math.sin(6 * math.pi * t + 0.8) + 0.18 * math.sin(10 * math.pi * t + 2.1))


def off_station(c, x, y, title, field_label):
    pr1.station(c, x, y, 668, 160, False)
    text(c, title, x + 22, y + 27, TF_B, 15, col(GRA, 0.6), sp=0.4)
    d2.field(c, x + 130, y + 10, 290, 26, field_label, '0 / 8' if 'DESTRUCT' in title else '0 / 4', None)
    text(c, 'OFF : signal traversant', x + 334, y + 96, TF_M, 11, col(GRA, 0.6), align='center')


def filter_off(c, x, y):
    pr1.station(c, x, y, 668, 160, False)
    text(c, 'FILTER', x + 22, y + 27, TF_B, 15, col(GRA, 0.6), sp=0.4)
    o1.CYA = FC
    o1.selector(c, x + 14, y + 38, 'TYPE', FTYPES, 0, w=150, step=13)
    o1.CYA = WTC
    text(c, 'OFF : signal traversant', x + 400, y + 96, TF_M, 11, col(GRA, 0.6), align='center')


def chain_fm(c, x, y):
    cx = x + 334
    pr1.pill(c, cx - 110, y, 220, 'ENTRÉE · SON DE LA FM', FMC)
    pr1.down_arrow(c, cx, y + 24, y + 38)
    fy = y + 40
    pr1.station(c, x, fy, 668, 160, True, sel=True, acc=FC)
    text(c, 'FILTER', x + 22, fy + 27, TF_B, 15, col(GRA), sp=0.4)
    text(c, 'F2 Comb  ·  PRE', x + 92, fy + 27, TF_M, 10.5, col(GRA, 0.65))
    text(c, 'CHOISI', x + 652, fy + 25, TF_SB, 8, col('#2F7FD8'), align='right', sp=1.2)
    o1.CYA = FC
    o1.selector(c, x + 14, fy + 38, 'TYPE', FTYPES, 2, w=150, step=13)
    o1.CYA = WTC
    for j, (lab, val, v, bip) in enumerate((('CUTOFF', '440 Hz', 0.46, False), ('FB', '+0.70', 0.85, True), ('DAMP', '0.20', 0.2, False),
                                            ('KEY', '0.00', 0.0, False), ('DETUNE', '0 ct', 0.0, False))):
        d2.nexus(c, x + 196 + j * 66, fy + 74, lab, val, v, FC, bipolar=bip)
    pr1.mini_screen(c, x + 532, fy + 44, 120, 100, COMB, FM_IN, acc=FC)
    pr1.down_arrow(c, cx, fy + 162, fy + 176)
    off_station(c, x, fy + 178, 'DESTRUCT 1', 'Off')
    pr1.down_arrow(c, cx, fy + 340, fy + 354)
    off_station(c, x, fy + 356, 'DESTRUCT 2', 'Off')
    pr1.down_arrow(c, cx, fy + 518, fy + 532)
    pr1.pill(c, cx - 90, fy + 534, 180, 'VERS CROSS AUDIO', CRC)


def chain_global(c, x, y):
    cx = x + 334
    pr1.pill(c, cx - 110, y, 220, 'ENTRÉE · SORTIE DE CROSS AUDIO', CRC)
    pr1.down_arrow(c, cx, y + 24, y + 38)
    fy = y + 40
    filter_off(c, x, fy)
    pr1.down_arrow(c, cx, fy + 162, fy + 176)
    off_station(c, x, fy + 178, 'DESTRUCT 1', 'Off')
    pr1.down_arrow(c, cx, fy + 340, fy + 354)
    ey = fy + 356
    pr1.station(c, x, ey, 668, 160, True, sel=True, acc=D2C)
    text(c, 'DESTRUCT 2', x + 22, ey + 27, TF_B, 15, col(GRA), sp=0.4)
    d2.field(c, x + 130, ey + 10, 290, 26, 'S2 Spectral Freeze', '8 / 8', D2C)
    text(c, 'CHOISI', x + 652, ey + 25, TF_SB, 8, col('#D8487F'), align='right', sp=1.2)
    o1.CYA = D2C
    o1.selector(c, x + 14, ey + 56, 'FFT', ['512', '1024', '2048', '4096'], 2, w=96)
    o1.selector(c, x + 116, ey + 62, 'FREEZE', ['OFF', 'ON'], 1, w=100)
    o1.CYA = WTC
    for j, (lab, val, v) in enumerate((('DECAY', '0.50', 0.5), ('BLUR', '0.20', 0.2))):
        d2.nexus(c, x + 236 + j * 72, ey + 70, lab, val, v, D2C)
    pr1.mini_screen(c, x + 532, ey + 44, 120, 100, FROZEN, GL_IN, acc=D2C)
    pr1.down_arrow(c, cx, ey + 162, ey + 176)
    pr1.pill(c, cx - 90, ey + 178, 180, 'VERS LA SORTIE', NEUTRAL)


def screen(c, x, y, w, h, title, inp, curves):
    o1.mount(c, x, y, w, h)
    text(c, title, x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 150 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(CER, 0.18) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(CER, 0.85 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, on) in enumerate((('ENTRÉE', CER, True), ('FILTER', FC, 'FILTER' in curves), ('D1', D1C, 'D1' in curves), ('D2', D2C, 'D2' in curves))):
        lx = x + (444, 494, 542, 572)[k]
        p = P(stroke=2.0, color=col(colr, 0.55 if k == 0 else (1 if on else 0.4)))
        if not on:
            p.setPathEffect(skia.DashPathEffect.Make([2, 2], 0))
        c.drawLine(lx, y + 16.5, lx + 8, y + 16.5, p)
        text(c, t, lx + 11, y + 20, TF_SB, 7.6, col(colr, (0.75 if k == 0 else 0.95) if on else 0.4), sp=0.3)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    o2.trace(c, inp, ox, oy, gw, gh, 0.42, CER, 1.6, 0.35)
    items = list(curves.items())
    for i, (name, f) in enumerate(items):
        colr = {'FILTER': FC, 'D1': D1C, 'D2': D2C}[name]
        if i == len(items) - 1:
            o2.trace(c, f, ox, oy, gw, gh, 0.42, colr, 6.0, 0.14)
            o2.trace(c, f, ox, oy, gw, gh, 0.42, colr, 2.4)
        else:
            o2.trace(c, f, ox, oy, gw, gh, 0.42, colr, 1.6, 0.85)


def common_filter(c):
    o1.subcard(c, 730, 518, 686, 212, 'MODULE CHOISI · FILTER')
    c.drawRRect(rr(732, 521, 4, 18, 2), P(color=col(FC)))
    o1.CYA = FC
    o1.selector(c, 742, 548, 'POS', ['PRE', 'POST'], 0, w=100)
    o1.selector(c, 852, 548, 'STEREO', ['LINKED', 'DUAL MONO'], 0, w=130)
    o1.selector(c, 992, 548, 'EXC', ['OFF', 'NOTE', 'MANUAL'], 0, w=120)
    o1.selector(c, 1122, 548, 'ARM', ['OFF', 'ON'], 0, w=100)
    for j, (lab, val, v, bip) in enumerate((('SPREAD', '0.00', 0.0, False), ('MIX', '1.00', 1.0, False), ('OUT', '0.0 dB', 0.5, True))):
        d2.nexus(c, 760 + j * 84, 642, lab, val, v, FC, bipolar=bip)
    d2.nexus(c, 1012, 642, 'EXC LVL', '', 0.5, FC, state='inactive')
    o2.dotted_box(c, 1010, 640, 68, 78)
    o1.CYA = WTC
    text(c, 'EXC LVL : seulement si EXC n’est pas sur OFF', 1096, 690, TF_M, 8.8, col(GRA, 0.6))


def common_d2(c):
    o1.subcard(c, 730, 518, 686, 212, 'MODULE CHOISI · DESTRUCT 2')
    c.drawRRect(rr(732, 521, 4, 18, 2), P(color=col(D2C)))
    for j, (lab, val, v, bip) in enumerate((('MIX', '1.00', 1.0, False), ('OUT', '0.0 dB', 0.5, True))):
        d2.nexus(c, 760 + j * 84, 590, lab, val, v, D2C, bipolar=bip)
    o1.CYA = D2C
    o1.selector(c, 940, 576, 'ARM', ['OFF', 'ON'], 0, w=100)
    o1.CYA = WTC
    text(c, 'ARM : états autonomes possibles pour ce type.', 1060, 630, TF_M, 9, col(GRA, 0.62))


def outputs(c):
    """SORTIE & ACTIONS (chaîne globale)."""
    o1.subcard(c, 730, 738, 686, 88, 'SORTIE & ACTIONS')
    o1.CYA = NEUTRAL
    o1.selector(c, 900, 746, 'LIMITER', ['OFF', 'ON'], 1, w=100)
    o1.CYA = WTC
    d2.nexus(c, 1004, 748, 'CEILING', '-0.3 dB', 0.99, NEUTRAL)
    d2.key(c, 1090, 770, 120, 28, 'EXCITE', state='disabled')
    o2.dotted_box(c, 1086, 766, 128, 36)
    d2.key(c, 1236, 770, 120, 28, 'CAPTURE', acc=D2C)
    text(c, 'aucun filtre en MANUAL', 1150, 818, TF_M, 8, col(GRA, 0.6), align='center')
    text(c, 'gèle D2 / S2 actifs', 1296, 818, TF_M, 8, col(GRA, 0.6), align='center')


def page(out, active, title, sub, chainfn, scrtitle, inp, curves, right_title, right_sub, common, bottom, notes, plate_acc):
    surf, c = o1.page_base(active, ['CHAÎNE WT', 'CHAÎNE FM', 'CHAÎNE GLOBALE'], '1440x900-sound-design-3.png')
    o1.CYA = plate_acc
    o1.plate(c, 10, 158, 700, 734, title, sub)
    o1.CYA = WTC
    chainfn(c, 26, 206)
    text(c, 'Clic sur un module : ses autres réglages à droite.  Type sur OFF : module en pointillé, le son le traverse.', 46, 866, TF_M, 9.2, col(GRA, 0.62))
    o1.CYA = plate_acc
    o1.plate(c, 716, 158, 714, 734, right_title, right_sub)
    o1.CYA = WTC
    screen(c, 734, 210, 678, 296, scrtitle, inp, curves)
    common(c)
    bottom(c)
    for k, t in enumerate(notes):
        text(c, t, 730, 842 + k * 14, TF_M, 10, col(GRA, 0.62))
    text(c, f'Maquette U1 · PROCESS, onglet {active + 1} (nom provisoire) · sur le modèle de CHAÎNE WT · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


def order_card(c):
    o1.subcard(c, 730, 738, 686, 88, 'ORDRE DANS LA CHAÎNE')
    pr1.order(c, 750, 778)


def main(out_fm, out_gl):
    page(out_fm, 1, 'CHAÎNE FM', 'filtrer et détruire le son de la FM, dans l’ordre', chain_fm, 'CHAÎNE FM › SORTIE', FM_IN,
         {'FILTER': COMB}, 'ONDE', 'ce qui sort de la chaîne FM', common_filter, order_card,
         ['Même disposition que CHAÎNE WT ; l’entrée est le son de la FM.',
          'Couleurs : FILTER ciel, DESTRUCT 1 ambre, DESTRUCT 2 rose ; un module sur OFF ne trace pas de courbe.',
          'Pointillé : sans effet ici (modules sur OFF ; EXC LVL quand EXC est sur OFF).'], FMC)
    page(out_gl, 2, 'CHAÎNE GLOBALE', 'après CROSS AUDIO, jusqu’à la sortie', chain_global, 'GLOBALE › SORTIE', GL_IN,
         {'D2': FROZEN}, 'ONDE', 'ce qui sort du plugin', common_d2, outputs,
         ['Même disposition ; l’entrée est la sortie de CROSS AUDIO ; SORTIE & ACTIONS en bas à droite.',
          'CEILING ne sert que LIMITER sur ON ; EXCITE ne sert que si un filtre est en excitation MANUAL.',
          'Pointillé : sans effet ici (modules sur OFF ; EXCITE sans filtre en MANUAL).'], NEUTRAL)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])

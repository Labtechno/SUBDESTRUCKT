#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 1 de la page PROCESS (CHAÎNE WT, nom provisoire),
# 1440 x 900, dans la logique des pages validées (choix du propriétaire du 18 décembre 2026 : « Proposez, même logique » ;
# « Un onglet par chaîne »). Réglages affichés selon le type, comme aujourd'hui (ui/SoundDesignView.cpp, filterParamsFor et
# destructionParamsFor, lecture seule). Exemple : FILTER F1 Multimode LP24, 1000 Hz, RES 0.20, PRE ; DESTRUCT 1 N1
# Asymmetric Wavefolder ; DESTRUCT 2 Off (signal traversant) ; EXC sur OFF, donc EXC LVL sans effet.
# V2 (choix du propriétaire du 18 décembre 2026, « A — Ciel, ambre, rose ») : une couleur par module (FILTER ciel,
# DESTRUCT 1 ambre, DESTRUCT 2 rose) ; l'écran montre l'onde après chaque module à sa couleur ; DESTRUCT 2 actif dans
# l'exemple (D1 Variable Rate Crusher) pour montrer sa couleur.
# Usage : u1_process1.py <sortie.png>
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
WTC, DIMC = '#00D9CF', '#9FB3C2'
FC, D1C, D2C = '#5AA9FF', '#F2B33D', '#FF6FA8'   # couleurs des modules (amendement validé le 18 décembre)
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FTYPES = ['OFF', 'F1 MULTIMODE', 'F2 COMB', 'F3 NONLINEAR', 'F4 MODAL']


# ------------------------------------------------------------------------------------------------ ondes d'exemple
def lp(mag, fc_h=4.5):            # F1 LP24 : les harmoniques au-dessus de la coupure s'effacent
    return [m / (1 + (h / fc_h) ** 4) for h, m in enumerate(mag, 1)]


def synth(mag, t):
    return sum(m * math.sin(2 * math.pi * h * t) for h, m in enumerate(mag, 1))


def normalised(f):
    pk = max(abs(f(k / 800)) for k in range(800)) or 1
    return lambda t: f(t) / pk


IN = o2.W0
FLT = normalised(lambda t: synth(lp(o1.MAG), t))
N1 = normalised(lambda t: math.sin(math.pi / 2 * 1.9 * FLT(t)) * 0.7 + 0.3 * math.sin(math.pi * 2.6 * FLT(t)))
CR = lambda t: round(N1(math.floor(t * 40) / 40) * 4) / 4     # D1 Variable Rate Crusher : marches et échantillons tenus


# ------------------------------------------------------------------------------------------------ pièces
def station(c, x, y, w, h, lit, sel=False, acc=WTC):
    c.drawRRect(rr(x, y, w, h, 8), P(color=col('#E6EAEC')))
    if lit:
        c.drawRRect(rr(x, y, w, h, 8), P(stroke=1.2 if not sel else 2.0, color=col(acc if sel else '#B9C1C7')))
        c.drawRRect(rr(x + 10, y + 12, 4, 18, 2), P(color=col(acc)))
    else:
        o2.dotted_box(c, x, y, w, h)


def mini_screen(c, x, y, w, h, f, ghost=None, on=True, acc=WTC):
    g = skia.Path(); g.addRRect(rr(x, y, w, h, 6))
    d2.smoke(c, g, (x, y, w, h))
    c.drawLine(x + 6, y + h / 2, x + w - 6, y + h / 2, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    if ghost:
        fm1.trace(c, ghost, x + 8, y + 6, w - 16, h - 12, 0.42, CER, 1.1, 0.30)
    fm1.trace(c, f, x + 8, y + 6, w - 16, h - 12, 0.42, acc if on else DIMC, 1.8 if on else 1.1, 1 if on else 0.6)


def pill(c, x, y, w, t, colr):
    c.drawRRect(rr(x, y, w, 22, 11), P(color=col('#2F434D')))
    c.drawRRect(rr(x, y, w, 22, 11), P(stroke=1.1, color=col(colr)))
    text(c, t, x + w / 2, y + 15, TF_SB, 8.8, col('#FFFFFF'), align='center', sp=0.8)


def down_arrow(c, x, y0, y1):
    c.drawLine(x, y0, x, y1 - 6, P(stroke=1.6, color=col(GRA, 0.55)))
    fm1.arrow_head(c, (x, y1 - 10), (x, y1), col(GRA, 0.65), 7)


def chain(c, x, y):
    cx = x + 334
    pill(c, cx - 110, y, 220, 'ENTRÉE · SON DE LA TABLE', WTC)
    down_arrow(c, cx, y + 24, y + 38)
    # FILTER (choisi) — ciel
    fy = y + 40
    station(c, x, fy, 668, 160, True, sel=True, acc=FC)
    text(c, 'FILTER', x + 22, fy + 27, TF_B, 15, col(GRA), sp=0.4)
    text(c, 'F1 Multimode  ·  PRE', x + 92, fy + 27, TF_M, 10.5, col(GRA, 0.65))
    text(c, 'CHOISI', x + 652, fy + 25, TF_SB, 8, col('#2F7FD8'), align='right', sp=1.2)
    o1.CYA = FC
    o1.selector(c, x + 14, fy + 38, 'TYPE', FTYPES, 1, w=150, step=13)
    d2.field(c, x + 196, fy + 94, 118, 30, 'LP24', '2 / 7', FC)
    text(c, 'F1 MODE', x + 255, fy + 86, TF_SB, 9.6, col(GRA), align='center', sp=0.35)
    for j, (lab, val, v) in enumerate((('CUTOFF', '1.00 kHz', 0.57), ('RES', '0.20', 0.2), ('KEY', '0.00', 0.0))):
        d2.nexus(c, x + 326 + j * 66, fy + 74, lab, val, v, FC)
    mini_screen(c, x + 532, fy + 44, 120, 100, FLT, IN, acc=FC)
    down_arrow(c, cx, fy + 162, fy + 176)
    # DESTRUCT 1 — ambre
    dy = fy + 178
    station(c, x, dy, 668, 160, True, acc=D1C)
    text(c, 'DESTRUCT 1', x + 22, dy + 27, TF_B, 15, col(GRA), sp=0.4)
    d2.field(c, x + 130, dy + 10, 290, 26, 'N1 Asymmetric Wavefolder', '1 / 8', D1C)
    for j, (lab, val, v, bip) in enumerate((('DRIVE', '+6.0 dB', 0.5, False), ('FOLD', '0.50', 0.5, False), ('BIAS', '0.00', 0.5, True),
                                            ('SYM', '0.00', 0.5, True), ('STAGES', '1', 0.0, False), ('TONE', '0.50', 0.5, False))):
        d2.nexus(c, x + 22 + j * 72, dy + 70, lab, val, v, D1C, bipolar=bip)
    mini_screen(c, x + 532, dy + 44, 120, 100, N1, FLT, acc=D1C)
    down_arrow(c, cx, dy + 162, dy + 176)
    # DESTRUCT 2 — rose
    ey = dy + 178
    station(c, x, ey, 668, 160, True, acc=D2C)
    text(c, 'DESTRUCT 2', x + 22, ey + 27, TF_B, 15, col(GRA), sp=0.4)
    d2.field(c, x + 130, ey + 10, 290, 26, 'D1 Variable Rate Crusher', '2 / 8', D2C)
    for j, (lab, val, v) in enumerate((('BITS', '6.0', 0.29), ('RATE', '× 4.0', 0.02), ('JITTER', '0.00', 0.0))):
        d2.nexus(c, x + 22 + j * 72, ey + 70, lab, val, v, D2C)
    o1.CYA = D2C
    o1.selector(c, x + 236, ey + 62, 'MODE', ['RAW', 'CONTROLLED'], 1, w=120)
    o1.selector(c, x + 360, ey + 62, 'HOLD', ['STEP', 'SMOOTH'], 0, w=110)
    o1.CYA = WTC
    mini_screen(c, x + 532, ey + 44, 120, 100, CR, N1, acc=D2C)
    down_arrow(c, cx, ey + 162, ey + 176)
    pill(c, cx - 90, ey + 178, 180, 'VERS CROSS AUDIO', '#B095FF')


# ------------------------------------------------------------------------------------------------ écran
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'CHAÎNE WT › SORTIE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 150 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(WTC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(WTC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(WTC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('ENTRÉE', CER, 0.55), ('FILTER', FC, 1.0), ('D1', D1C, 1.0), ('D2', D2C, 1.0))):
        lx = x + (444, 494, 542, 572)[k]
        c.drawLine(lx, y + 16.5, lx + 8, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 11, y + 20, TF_SB, 7.6, col(colr, 0.95 if k else 0.75), sp=0.3)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    o2.trace(c, IN, ox, oy, gw, gh, 0.42, CER, 1.6, 0.35)
    o2.trace(c, FLT, ox, oy, gw, gh, 0.42, FC, 1.6, 0.85)
    o2.trace(c, N1, ox, oy, gw, gh, 0.42, D1C, 1.6, 0.85)
    o2.trace(c, CR, ox, oy, gw, gh, 0.42, D2C, 6.0, 0.14)
    o2.trace(c, CR, ox, oy, gw, gh, 0.42, D2C, 2.4)


def order(c, x, y):
    for k, (lab, seq, on) in enumerate((('PRE', ['FILTER', 'D1', 'D2'], True), ('POST', ['D1', 'D2', 'FILTER'], False))):
        yy = y + k * 26
        text(c, lab, x, yy + 4, TF_B, 10, col(GRA, 1 if on else 0.45), sp=0.6)
        bx = x + 52
        for i, s in enumerate(seq):
            bw = 64 if s == 'FILTER' else 40
            c.drawRRect(rr(bx, yy - 9, bw, 18, 4), P(color=col('#2F434D' if on else '#C9D1D7')))
            mc = FC if s == 'FILTER' else (D1C if s == 'D1' else D2C)
            c.drawRRect(rr(bx, yy - 9, bw, 18, 4), P(stroke=1.0, color=col(mc if on else GRA, 1 if on else 0.4)))
            text(c, s, bx + bw / 2, yy + 3.5, TF_SB, 8.4, col('#FFFFFF' if on else GRA, 1 if on else 0.5), align='center', sp=0.4)
            bx += bw
            if i < 2:
                fm1.arrow_head(c, (bx + 2, yy), (bx + 12, yy), col(GRA, 0.8 if on else 0.35), 6)
                bx += 16
    text(c, 'POS du filtre : PRE, avant D1 et D2 ; POST, après.', x + 330, y + 17, TF_M, 9, col(GRA, 0.62))


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(0, ['CHAÎNE WT', 'CHAÎNE FM', 'CHAÎNE GLOBALE'], '1440x900-sound-design-3.png')
    o1.plate(c, 10, 158, 700, 734, 'CHAÎNE WT', 'filtrer et détruire le son de la table, dans l’ordre')
    chain(c, 26, 206)
    text(c, 'Clic sur un module : ses autres réglages à droite.  Type sur OFF : module en pointillé, le son le traverse.', 46, 866, TF_M, 9.2, col(GRA, 0.62))
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce qui sort de la chaîne WT')
    result(c, 734, 210, 678, 296)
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
    o1.CYA = WTC
    o2.dotted_box(c, 1010, 640, 68, 78)
    text(c, 'EXC LVL : seulement si EXC n’est pas sur OFF', 1096, 690, TF_M, 8.8, col(GRA, 0.6))
    o1.subcard(c, 730, 738, 686, 88, 'ORDRE DANS LA CHAÎNE')
    order(c, 750, 778)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Chaîne : le son de la table traverse les modules dans l’ordre ; chaque module montre l’onde après lui.', 842)
    note('Réglages du type choisi dans chaque module ; les réglages communs du module choisi sont à droite.', 856)
    note('Couleurs : FILTER ciel, DESTRUCT 1 ambre, DESTRUCT 2 rose.  Pointillé : sans effet ici (module sur OFF ; EXC LVL).', 870)
    text(c, 'Maquette U1 · PROCESS, onglet 1 (nom provisoire) · V2, couleurs des modules · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

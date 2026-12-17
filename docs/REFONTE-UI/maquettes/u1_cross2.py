#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 2 de la page CROSS (FM → WT, nom provisoire),
# 1440 x 900, dans la logique des onglets validés. Exemple (capture du 13 décembre) : FM→WT 1.00 ; OP1 → WT audio
# 0.50 rad, levier ouvert, liaison choisie ; OP2 → X levier ouvert mais profondeur nulle (sans effet) ; autres leviers
# fermés ; poids du bus tous à 0, donc la ligne BUS est sans effet ; FREQ MODE Linear FM (colonne FREQ seulement).
# V2 : commutateur « bouton-poussoir » dans la grille (choix du propriétaire du 18 décembre 2026, « 1 — Bouton-poussoir »).
# Usage : u1_cross2.py <sortie.png>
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
sw2 = load('switches2', 'u1_cross_switches2.py')
CRC, FMC, WTC = cr1.CRC, cr1.FMC, cr1.WTC
o1.CYA = CRC
d2 = o1.d2
col, P, text, lin, rad, rr = o1.col, o1.P, o1.text, o1.lin, o1.rad, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

SOURCES = ['OP1', 'OP2', 'OP3', 'OP4', 'BUS']
TARGETS = ['WT audio', 'FREQ', 'X', 'Y', 'Z', 'LEVEL', 'CHAR']
UNITS = {'WT audio': 'rad', 'FREQ': '×', 'X': '', 'Y': '', 'Z': '', 'LEVEL': '', 'CHAR': ''}
LINKS = {('OP1', 'WT audio'): (True, 0.50), ('OP2', 'X'): (True, 0.00)}   # (levier ouvert, profondeur)
SEL = ('OP1', 'WT audio')
FM_WT = 1.00
BUS_EMPTY = True                  # poids OP1 W à OP4 W tous à 0


def wt_after(t):                  # table d'ondes dont le son est transformé par OP1 (modulation de phase)
    return o2.W0(t + 0.10 * math.sin(2 * math.pi * 2 * t))


# ------------------------------------------------------------------------------------------------ grille des liaisons
def grid(c, x, y, w, h):
    g = o1.mount(c, x, y, w, h)
    text(c, 'LA FM TRANSFORME LA TABLE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    lx, gx, gy = x + 14, x + 88, y + 84
    cw, ch = (x + w - 14 - gx) / len(TARGETS), (y + h - 16 - gy) / len(SOURCES)
    text(c, 'CIBLE DANS LA TABLE →', gx, y + 46, TF_SB, 8, col(CER, 0.6), sp=0.9)
    text(c, 'SOURCE ↓', lx, y + 46, TF_SB, 8, col(CER, 0.6), sp=0.9)
    for j, t in enumerate(TARGETS):
        tx = gx + j * cw + cw / 2
        text(c, t, tx, y + 68, TF_SB, 9.4, col(WTC), align='center', sp=0.4)
        if t == 'FREQ':
            c.drawRRect(rr(tx - 26, y + 73, 52, 12, 6), P(stroke=0.8, color=col(CRC, 0.8)))
            text(c, 'LIN FM', tx, y + 82, TF_SB, 7, col(CRC), align='center', sp=0.6)
    for i, src in enumerate(SOURCES):
        ry = gy + i * ch
        empty = src == 'BUS' and BUS_EMPTY
        text(c, src, lx + 4, ry + ch / 2 + 2, TF_B, 12, col('#FFFFFF' if not empty else CER, 1 if not empty else 0.55), sp=0.5)
        if empty:
            text(c, 'vide', lx + 4, ry + ch / 2 + 17, TF_M, 8.6, col(CER, 0.55))
        for j, t in enumerate(TARGETS):
            cx0, cy0 = gx + j * cw, ry
            on, v = LINKS.get((src, t), (False, None))
            live = on and v and not empty
            c.drawRRect(rr(cx0 + 3, cy0 + 3, cw - 6, ch - 6, 5), P(color=col(CRC, 0.10 + 0.35 * min(v, 2) / 2) if live else col('#1E2A33', 0.35)))
            if not live:
                p = P(stroke=0.9, color=col(CER, 0.32)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
                c.drawRRect(rr(cx0 + 3, cy0 + 3, cw - 6, ch - 6, 5), p)
            sw2.push_knob(c, cx0 + 3, cy0 + 3, cw - 6, ch - 6, v if on and not empty else (None if not on else v))
            if (src, t) == SEL:
                c.drawRRect(rr(cx0 + 1, cy0 + 1, cw - 2, ch - 2, 6), P(stroke=2.0, color=col(CRC)))


# ------------------------------------------------------------------------------------------------ écran
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'WAVE › HARMONICS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(WTC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(WTC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(WTC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('SANS CROSS', CER, 0.55), ('AVEC CROSS', WTC, 1.0))):
        lx = x + 452 + k * 86
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.4)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    o2.trace(c, o2.W0, ox, oy, gw, gh, 0.42, CER, 1.6, 0.35)
    o2.trace(c, wt_after, ox, oy, gw, gh, 0.42, WTC, 6.0, 0.13)
    o2.trace(c, wt_after, ox, oy, gw, gh, 0.42, WTC, 2.4)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(1, ['WT → FM', 'FM → WT', 'AUDIO'], '1440x900-cross-levers.png')

    # panneau gauche : la grille des 35 liaisons
    o1.plate(c, 10, 158, 700, 734, 'FM → WT', 'la FM transforme la table d’ondes')
    grid(c, 46, 210, 628, 664)

    # panneau droit : l'onde, la liaison choisie, le dosage, le bus
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que la FM fait à la table')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 340, 212, 'LIAISON CHOISIE')
    text(c, 'OP1  →  WT audio', 746, 568, TF_B, 13, col(GRA), sp=0.4)
    text(c, 'Levier ouvert : OP1 transforme le son de la table', 746, 586, TF_M, 9, col(GRA, 0.7))
    cr1.lever(c, 760, 612, True, 1.3)
    o1.moog(c, 952, 634, 'INTENSITÉ', '0.50 rad', 0.50 / 8, nums={0: '0', 5: '4', 10: '8'})
    o1.subcard(c, 1078, 518, 338, 212, 'DOSAGE FM → WT')
    o1.moog(c, 1148, 626, 'FM→WT', f'{FM_WT:.2f}', FM_WT)
    o1.selector(c, 1214, 576, 'FREQ MODE', ['LINEAR FM', 'THROUGH-ZERO FM', 'EXPONENTIAL FM'], 0, w=150)
    text(c, 'pour la colonne FREQ', 1290, 690, TF_M, 8.8, col(GRA, 0.62), align='center')
    o1.subcard(c, 730, 738, 686, 88, 'BUS DES OPÉRATEURS')
    for k in range(4):
        d2.nexus(c, 930 + k * 70, 748, f'OP{k + 1} W', '', 0.0, CRC, state='inactive')
    o1.selector(c, 1226, 746, 'BUS MODE', ['RAW', 'NORMALIZED'], 1, w=150)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Grille : une case par liaison ; toucher son bouton l’ouvre ou la ferme, le tourner dose (couronne violette : ouverte).', 842)
    note('BUS : le mélange des opérateurs, composé en bas (ici vide : poids à 0).  FREQ MODE : colonne FREQ.', 856)
    note('Pointillé : sans effet ici (levier fermé, profondeur nulle, BUS vide, sens coupé par DIR).', 870)
    text(c, 'Maquette U1 · CROSS, onglet 2 (nom provisoire) · V2, bouton-poussoir · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

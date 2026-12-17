#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 3 de la page FM (JEU & MIX, nom provisoire),
# 1440 x 900, dans la logique des onglets validés. Exemple cohérent avec l'onglet RÉSEAU : seul OP1 va au mix (LVL 0.50,
# PAN centre) ; OP2 à OP4 silencieux (PAN sans effet) ; MOD sert à l'opérateur transformé, COUPL. à l'opérateur qui
# transforme ; OP4 a du grain (CHAR 0.20), donc GRAIN GLOBAL agit ; OP3 sans effet audible (voir RÉSEAU).
# V2 : cadran « scène » choisi par le propriétaire le 18 décembre 2026 (« 1 — Scène »).
# Règles de pertinence : source/core/RandomContext.cpp (lecture seule). Usage : u1_fm3.py <sortie.png>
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
mix = load('fm_mix', 'u1_fm_mix.py')
FMC = fm1.FMC
o1.CYA = FMC
d2 = o1.d2
col, P, text, lin, rr = o1.col, o1.P, o1.text, o1.lin, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

MODES = ['PM', 'LINEAR FM', 'THROUGH-ZERO FM', 'EXPONENTIAL FM']
OPS = {
    1: dict(sub='entendu dans le mix', lvl=0.50, pan=0.0, char=0.0, incoming=True, outgoing=False),
    2: dict(sub='transforme OP1', lvl=0.0, pan=0.0, char=0.0, incoming=True, outgoing=True),
    3: dict(sub='sans effet ici (voir RÉSEAU)', lvl=0.0, pan=0.0, char=0.0, incoming=False, outgoing=False),
    4: dict(sub='transforme OP2 et OP3', lvl=0.0, pan=0.0, char=0.20, incoming=True, outgoing=True),
}
USELESS = fm1.USELESS


def inactive_knob(c, x, y, label, bipolar=False):
    d2.nexus(c, x, y, label, '', 0.5 if bipolar else 0.0, FMC, state='inactive', bipolar=bipolar)
    o2.dotted_box(c, x - 2, y - 2, 68, 78)


def section(c, x, y, t):
    text(c, t, x, y, TF_SB, 9.5, col(GRA, 0.85), sp=0.8)
    tw = d2.d1_text_w(t, TF_SB, 9.5, 0.8)
    c.drawLine(x + tw + 8, y - 3.5, x + 320, y - 3.5, P(stroke=0.8, color=col(GRA, 0.16)))


# ------------------------------------------------------------------------------------------------ scène (choix « 1 — Scène »)
def stage_map(c, x, y, w, h):
    g = o1.mount(c, x, y, w, h)
    text(c, 'SCÈNE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, '·  PLUS PRÈS DE VOUS, PLUS FORT', x + 64, y + 20, TF_SB, 9, col(CER, 0.6), sp=0.8)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    c.save(); c.clipPath(g, doAntiAlias=True)
    cx, cy, R = x + w / 2, y + h - 58, 178
    for k in (1, 2, 3):
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(cx - R * k / 3, cy - R * k / 3, 2 * R * k / 3, 2 * R * k / 3), 180, 180)
        c.drawPath(a, P(stroke=0.8, color=col('#8FB3C2', 0.22 if k < 3 else 0.4)))
    c.drawLine(cx - R, cy, cx + R, cy, P(stroke=0.8, color=col('#8FB3C2', 0.3)))
    for k in (-2, -1, 1, 2):                             # repères de panoramique
        th = math.radians(90 - 40 * k)
        c.drawLine(cx + R * 0.36 * math.cos(th), cy - R * 0.36 * math.sin(th), cx + R * math.cos(th), cy - R * math.sin(th),
                   P(stroke=0.6, color=col('#8FB3C2', 0.12)))
    text(c, 'G', cx - R + 6, cy + 15, TF_SB, 9, col(CER, 0.7), align='center')
    text(c, 'D', cx + R - 6, cy + 15, TF_SB, 9, col(CER, 0.7), align='center')
    for k, o in OPS.items():
        if o['lvl'] > 0:                                 # distance à l'auditeur : niveau ; angle : panoramique
            d = R * (1 - 0.85 * o['lvl'])
            th = math.radians(90 - 80 * o['pan'])
            ox, oy = cx + d * math.cos(th), cy - d * math.sin(th)
            for m in (1, 2, 3):
                a = skia.Path()
                ang = math.degrees(math.atan2(cy - oy, cx - ox))
                a.addArc(skia.Rect.MakeXYWH(ox - 10 - 8 * m, oy - 10 - 8 * m, 20 + 16 * m, 20 + 16 * m), ang - 26, 52)
                c.drawPath(a, P(stroke=1.4, color=col(FMC, 0.6 - 0.16 * m)))
            mix.orb(c, ox, oy, 9 + 8 * o['lvl'], k)
    c.drawCircle(cx, cy + 8, 11, P(color=col('#C9D3DA')))
    for sgn in (-1, 1):
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(cx + sgn * 11 - 5, cy + 1, 10, 14), 90 - sgn * 90 - 60, 120)
        c.drawPath(a, P(stroke=1.6, color=col('#C9D3DA')))
    text(c, 'VOUS', cx, cy + 34, TF_SB, 8, col(CER, 0.7), align='center', sp=1)
    text(c, 'COULISSES', x + 14, y + h - 34, TF_SB, 7.6, col(CER, 0.6), sp=0.8)
    silent = [k for k, o in OPS.items() if o['lvl'] == 0]
    for i, k in enumerate(silent[:2]):
        mix.chip(c, x + 14 + i * 46, y + h - 28, k)
    for i, k in enumerate(silent[2:]):
        mix.chip(c, x + w - 54 - i * 46, y + h - 28, k)
    c.restore()


# ------------------------------------------------------------------------------------------------ carte d'un opérateur
def operator(c, k, x, y, w, h):
    o = OPS[k]
    o1.plate(c, x, y, w, h, f'OP{k}', o['sub'])
    section(c, x + 16, y + 60, 'INTERACTIONS')
    if o['incoming']:
        o1.selector(c, x + 8, y + 64, 'MOD', MODES, 0, w=164)
    else:
        o2.selector_off(c, x + 8, y + 64, 'MOD', MODES, 0, w=164)
    if o['outgoing']:
        o1.selector(c, x + 168, y + 64, 'COUPL.', ['DC', 'AC'], 0, w=100)
    else:
        o2.selector_off(c, x + 168, y + 64, 'COUPL.', ['DC', 'AC'], 0, w=100)
    d2.nexus(c, x + 276, y + 78, 'CHAR', f'{o["char"]:.2f}', o['char'], FMC)
    section(c, x + 16, y + 162, 'DÉPART')
    o1.selector(c, x + 8, y + 168, 'PH MODE', ['FREE', 'RETRIGGER', 'RANDOM'], 0, w=122)
    o1.selector(c, x + 132, y + 168, 'SYNC', ['OFF', 'WT'], 0, w=96)
    o1.selector(c, x + 236, y + 168, 'ENABLE', ['OFF', 'ON'], 1, w=100)
    section(c, x + 16, y + 262, 'VERS LE MIX')
    d2.nexus(c, x + 16, y + 280, 'LVL', f'{o["lvl"]:.2f}', o['lvl'], FMC)
    if o['lvl'] > 0:
        d2.nexus(c, x + 96, y + 280, 'PAN', f'{o["pan"]:+.2f}', (o['pan'] + 1) / 2, FMC, bipolar=True)
    else:
        inactive_knob(c, x + 96, y + 280, 'PAN', bipolar=True)
    o1.selector(c, x + 182, y + 268, 'MUTE', ['OFF', 'ON'], 0, w=100)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(2, ['RÉSEAU', 'ACCORD & SOURCE', 'JEU & MIX'], '1440x900-sound-design-1.png')
    o1.plate(c, 10, 158, 700, 358, 'MIX', 'qui s’entend, où, avec quel grain')
    stage_map(c, 46, 210, 466, 284)
    o1.subcard(c, 524, 210, 170, 284, 'CARACTÈRE')
    o1.moog(c, 609, 300, 'GRAIN GLOBAL', '1.00', 1.0)
    text(c, 'Dose les CHAR des opérateurs.', 609, 418, TF_M, 9.2, col(GRA, 0.7), align='center')
    text(c, 'Tous à 0 : aucun grain ajouté.', 609, 432, TF_M, 9.2, col(GRA, 0.7), align='center')
    text(c, 'Glisser un opérateur : plus près de vous, plus fort ; à gauche ou à droite, panoramique ; des coulisses, il entre.  Pointillé : sans effet ici.', 46, 508, TF_M, 9.2, col(GRA, 0.62))
    o1.plate(c, 716, 158, 714, 358, 'ONDE', 'ce que le réseau fait au son')
    fm1.result(c, 734, 210, 678, 284)
    text(c, 'Maquette U1 · FM, onglet 3 (nom provisoire) · V2, cadran « scène » · valeurs d’exemple', 734, 508, TF_R, 9, col(GRA, 0.45))
    for i in range(4):
        operator(c, i + 1, 10 + i * 356, 522, 352, 370)
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

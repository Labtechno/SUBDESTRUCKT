#!/usr/bin/env python3
# SUBDESTRUCKT — étape 2 « sûreté de sortie » (décisions du propriétaire du 19 décembre 2026, 20 h 11 à 20 h 14) :
# maquette de l'indicateur de réduction du limiter, barre et valeur en dB à côté de CEILING, dans OUTPUT & ACTIONS.
# Base : U1-PROCESS-V5 (u1_process_v5.py), page inchangée hors du cadre OUTPUT & ACTIONS. LIMITER sur ON (nouveau défaut
# pour les nouveaux sons). Aucun autre réglage ajouté. Valeurs d'exemple.
# Usage : u1_surete_v1.py <page.png> <etats.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


v5 = load('process_v5', 'u1_process_v5.py')
o1, d2 = v5.o1, v5.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
GRA = o1.GRA
TF_R, TF_SB, TF_B = o1.TF_R, o1.TF_SB, o1.TF_B
OC = '#7FA9E8'
GR_COL = '#F08A3C'           # orange : le limiter travaille
RANGE = 12.0                 # échelle de la barre : 0 à −12 dB


def reduction(c, x, y, db, on):
    """Indicateur : libellé, barre de 0 à −12 dB (remplie de gauche à droite), graduations, valeur en dB."""
    text(c, 'REDUCTION', x, y + 10, TF_SB, 7.5, col(GRA, 0.55 if on else 0.35), sp=0.8)
    bw, bh, by = 190, 12, y + 18
    c.drawRRect(rr(x, by, bw, bh, 3), P(color=col('#2F434D' if on else '#C9CFD3')))
    if on and db > 0:
        fw = bw * min(db, RANGE) / RANGE
        c.drawRRect(rr(x, by, fw, bh, 3), P(color=col(GR_COL)))
    c.drawRRect(rr(x, by, bw, bh, 3), P(stroke=0.9, color=col('#A5ACB3')))
    for t in (0, 3, 6, 12):
        tx = x + bw * t / RANGE
        c.drawLine(tx, by + bh + 2, tx, by + bh + 6, P(stroke=0.8, color=col(GRA, 0.45)))
        lab = '0' if t == 0 else f'−{t}'
        text(c, lab, tx, by + bh + 16, TF_R, 8, col(GRA, 0.5), align='center' if 0 < t < 12 else ('left' if t == 0 else 'right'))
    val = (f'−{db:.1f} dB' if db > 0 else '0.0 dB') if on else 'OFF'
    c.drawRRect(rr(x + bw + 12, by - 4, 64, 20, 3), P(color=col('#F3F5F6')))
    c.drawRRect(rr(x + bw + 12, by - 4, 64, 20, 3), P(stroke=0.9, color=col('#A5ACB3')))
    text(c, val, x + bw + 44, by + 10, TF_SB, 10, col(GR_COL if (on and db > 0) else GRA, 1 if on else 0.45), align='center')


def output_card(c, x, oy, w, db, on):
    c.drawRRect(rr(x, oy, w, 84, 8), P(color=col('#E6EAEC')))
    c.drawRRect(rr(x, oy, w, 84, 8), P(stroke=1.4, color=col(OC)))
    c.drawRRect(rr(x + 10, oy + 32, 4, 18, 2), P(color=col(OC)))
    text(c, 'OUTPUT & ACTIONS', x + 22, oy + 47, TF_B, 15, col(GRA), sp=0.4)
    v5.sel(c, x + 230, oy + 4, 'LIMITER', ['OFF', 'ON'], 1 if on else 0, OC, w=84)
    d2.nexus(c, x + 330, oy + 6, 'CEILING', '-0.3 dB', 0.9, OC)
    reduction(c, x + 420, oy + 22, db, on)
    v5.button(c, x + 760, oy + 27, 150, 30, 'EXCITE')
    v5.button(c, x + 930, oy + 27, 150, 30, 'CAPTURE')


def page(out):
    surf, c = o1.page_base(-1, ['', '', ''], '1440x900-sound-design-3.png')
    v5.p4.tabs4(c, ['WT CHAIN', 'FM CHAIN', 'GLOBAL CHAIN', 'FULL CHAIN'], 2)
    o1.plate(c, 10, 158, 1420, 734, 'GLOBAL CHAIN', 'after CROSS AUDIO, up to the output')
    v5.chain(c, 24, 208, 1392)
    output_card(c, 24, 208 + 3 * 194, 1392, 3.2, True)
    text(c, 'Maquette étape 2 · sûreté de sortie · indicateur de réduction · valeurs d’exemple',
         1416, 884, TF_R, 9, col(GRA, 0.45), align='right')
    surf.makeImageSnapshot().save(out, skia.kPNG)


def states(out):
    W, H = 1180, 3 * 118 + 20
    surf = skia.Surface(W, H); c = surf.getCanvas()
    c.clear(col('#D5DADD'))
    cases = [(0.0, True, 'LIMITER ON, son normal : rien à réduire'),
             (3.2, True, 'LIMITER ON, son trop fort : le limiter retient 3,2 dB'),
             (0.0, False, 'LIMITER OFF : indicateur éteint')]
    for i, (db, on, lab) in enumerate(cases):
        y = 10 + i * 118
        text(c, lab, 14, y + 14, TF_SB, 11, col(GRA))
        output_card(c, 10, y + 24, 1160, db, on)
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    page(sys.argv[1])
    states(sys.argv[2])

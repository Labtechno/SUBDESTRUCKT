#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : trois propositions de commutateur pour la grille des liaisons de la page
# CROSS (demande du propriétaire du 18 décembre 2026 : « c'est bien sauf pour les petits commutator ils ont l'air
# ridicule dans ce cadran , propose moi autre chose comme commutator »). Fonction inchangée : ouvrir ou fermer une
# liaison ; fermée, elle affiche OFF et garde sa valeur. Extrait de la grille : OP1 → WT audio ouvert (0.50 rad, choisi),
# OP2 → X ouvert à profondeur nulle (sans effet), le reste fermé. Usage : u1_cross_switches.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
spec = importlib.util.spec_from_file_location('fm_mix', str(Path(__file__).with_name('u1_fm_mix.py')))
mix = importlib.util.module_from_spec(spec); spec.loader.exec_module(mix)
col, P, text, rad, rr = d2.col, d2.P, d2.text, d2.rad, d2.rr
CER, GRA = d2.CER, d2.GRA
TF_M, TF_SB, TF_B = d2.TF_M, d2.TF_SB, d2.TF_B
CRC, WTC = '#B095FF', '#00D9CF'
mix.FMC = CRC                     # les cadres de la planche prennent l'accent CROSS
W, H, S = 1040, 362, 2.0
ROWS, COLS = ['OP1', 'OP2', 'OP3'], ['WT audio', 'FREQ', 'X', 'Y']
LINKS = {('OP1', 'WT audio'): 0.50, ('OP2', 'X'): 0.00}
SEL = ('OP1', 'WT audio')


def cells(c, x, y, w, h, draw):
    gx, gy = x + 38, y + 50
    cw, ch = (x + w - 8 - gx) / len(COLS), (y + h - 10 - gy) / len(ROWS)
    for j, t in enumerate(COLS):
        text(c, t, gx + j * cw + cw / 2, y + 44, TF_SB, 8, col(WTC), align='center', sp=0.3)
    for i, r in enumerate(ROWS):
        text(c, r, x + 10, gy + i * ch + ch / 2 + 3.5, TF_B, 9.6, col('#FFFFFF'), sp=0.4)
        for j, t in enumerate(COLS):
            v = LINKS.get((r, t))
            draw(c, gx + j * cw + 2, gy + i * ch + 2, cw - 4, ch - 4, v, (r, t) == SEL)


def dotted(c, x, y, w, h, alpha=0.35):
    p = P(stroke=0.9, color=col(CER, alpha)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
    c.drawRRect(rr(x, y, w, h, 5), p)


def value(c, x, y, v, on):
    text(c, 'OFF' if v is None else f'{v:.2f}', x, y, TF_SB, 8.6, col(CRC if on else CER, 1 if on else 0.55), align='center')


# 1 — pads lumineux : toute la case s'allume ; toucher la case l'ouvre ou la ferme
def pad(c, x, y, w, h, v, sel):
    live = v is not None and v > 0
    if live:
        c.drawRRect(rr(x - 2, y - 2, w + 4, h + 4, 7), P(color=col(CRC, 0.18)))
        c.drawRRect(rr(x, y, w, h, 5), P(color=col(CRC, 0.55)))
        c.drawRRect(rr(x + 3, y + 3, w - 6, (h - 6) * 0.45, 3), P(color=col('#FFFFFF', 0.10)))
        text(c, f'{v:.2f}', x + w / 2, y + h / 2 + 3.5, TF_B, 9.6, col('#FFFFFF'), align='center')
    elif v is not None:
        c.drawRRect(rr(x, y, w, h, 5), P(color=col('#1E2A33', 0.5)))
        p = P(stroke=1.0, color=col(CRC, 0.8)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
        c.drawRRect(rr(x, y, w, h, 5), p)
        value(c, x + w / 2, y + h / 2 + 3.5, v, False)
    else:
        c.drawRRect(rr(x, y, w, h, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(x, y, w, h, 5), P(stroke=0.6, color=col(CER, 0.18)))
        value(c, x + w / 2, y + h / 2 + 3.5, None, False)
    if sel:
        c.drawRRect(rr(x - 1, y - 1, w + 2, h + 2, 6), P(stroke=1.8, color=col('#FFFFFF', 0.9)))


# 2 — matrice à fiches (comme sur les synthés modulaires) : fiche enfoncée = liaison ouverte
def pin(c, x, y, w, h, v, sel):
    c.drawRRect(rr(x, y, w, h, 5), P(color=col('#1E2A33', 0.45)))
    cx, cy = x + w / 2, y + h / 2 - 5
    c.drawCircle(cx, cy, 8, P(color=col('#0E151A')))
    c.drawCircle(cx, cy, 8, P(stroke=1.2, color=col('#8FA0AC', 0.8)))
    if v is not None:
        live = v > 0
        c.drawCircle(cx, cy + 1.5, 6.5, P(color=col('#000000', 0.35), blur=1.5))
        c.drawCircle(cx, cy, 6.2, P(shader=rad(cx - 2, cy - 2.5, 8, [col('#F1E9FF'), col(CRC if live else '#8D96A0'), col('#6E58B8' if live else '#5E666E')], [0, 0.55, 1])))
        c.drawCircle(cx - 1.8, cy - 2, 1.4, P(color=col('#FFFFFF', 0.8)))
    value(c, cx, y + h - 6, v, v is not None and v > 0)
    if v is not None and v == 0:
        dotted(c, x, y, w, h, 0.55)
    if sel:
        c.drawRRect(rr(x - 1, y - 1, w + 2, h + 2, 6), P(stroke=1.8, color=col(CRC)))


# 3 — voyants : un petit voyant dans le coin de la case ; toucher le voyant l'ouvre ou le ferme
def led(c, x, y, w, h, v, sel):
    live = v is not None and v > 0
    c.drawRRect(rr(x, y, w, h, 5), P(color=col(CRC, 0.16) if live else col('#1E2A33', 0.45)))
    if not live:
        dotted(c, x, y, w, h, 0.35 if v is None else 0.6)
    lx, ly = x + 9, y + 9
    if v is not None:
        c.drawCircle(lx, ly, 6.5, P(color=col(CRC, 0.25)))
        c.drawCircle(lx, ly, 3.6, P(color=col(CRC)))
    else:
        c.drawCircle(lx, ly, 3.6, P(color=col('#5E6A74')))
        c.drawCircle(lx, ly, 3.6, P(stroke=0.6, color=col(CER, 0.4)))
    value(c, x + w / 2, y + h / 2 + 7, v, live)
    if sel:
        c.drawRRect(rr(x - 1, y - 1, w + 2, h + 2, 6), P(stroke=1.8, color=col(CRC)))


def main(out):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    for i, (title, sub, mount_title, fn) in enumerate((
            ('1 — PADS LUMINEUX', 'Toute la case s’allume ; la toucher l’ouvre ou la ferme.', 'PADS', pad),
            ('2 — MATRICE À FICHES', 'Fiche enfoncée : liaison ouverte, comme sur un modulaire.', 'FICHES', pin),
            ('3 — VOYANTS', 'Un voyant dans le coin ; le toucher ouvre ou ferme.', 'VOYANTS', led))):
        px = 20 + i * 338
        mix.plate(c, px, 16, 322, 322, title, sub)
        mix.mount(c, px + 40, 62, 242, 236, mount_title)
        cells(c, px + 40, 62, 242, 236, fn)
        c.restore()
    text(c, 'Même fonction qu’aujourd’hui : ouvrir ou fermer une liaison ; fermée, elle affiche OFF et garde sa valeur.  Extrait de la grille FM → WT.',
         W / 2, 354, TF_M, 9, col(GRA, 0.6), align='center')
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

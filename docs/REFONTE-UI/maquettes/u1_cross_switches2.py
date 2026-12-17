#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : deuxième série de commutateurs pour la grille des liaisons de la page
# CROSS (réponse du propriétaire du 18 décembre 2026 : « les 3 propositions sont moches »). Cases à la taille réelle de la
# grille. Fonction inchangée : ouvrir ou fermer une liaison ; fermée, elle affiche OFF et garde sa valeur. Extrait : OP1 →
# WT audio ouvert (0.50 rad, choisi), OP2 → X ouvert à profondeur nulle, le reste fermé.
# Usage : u1_cross_switches2.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
spec = importlib.util.spec_from_file_location('fm_mix', str(Path(__file__).with_name('u1_fm_mix.py')))
mix = importlib.util.module_from_spec(spec); spec.loader.exec_module(mix)
col, P, text, lin, rad, rr = d2.col, d2.P, d2.text, d2.lin, d2.rad, d2.rr
CER, GRA, TIT = d2.CER, d2.GRA, d2.TIT
TF_M, TF_SB, TF_B = d2.TF_M, d2.TF_SB, d2.TF_B
CRC, WTC = '#B095FF', '#00D9CF'
mix.FMC = CRC
W, H, S = 1040, 362, 2.0
ROWS, COLS = ['OP1', 'OP2'], ['WT audio', 'FREQ', 'X']
LINKS = {('OP1', 'WT audio'): 0.50, ('OP2', 'X'): 0.00}
SEL = ('OP1', 'WT audio')


def cells(c, x, y, w, h, draw):
    gx, gy = x + 40, y + 52
    cw, ch = (x + w - 8 - gx) / len(COLS), (y + h - 10 - gy) / len(ROWS)
    for j, t in enumerate(COLS):
        text(c, t, gx + j * cw + cw / 2, y + 44, TF_SB, 8.4, col(WTC), align='center', sp=0.3)
    for i, r in enumerate(ROWS):
        text(c, r, x + 10, gy + i * ch + ch / 2 + 3.5, TF_B, 10, col('#FFFFFF'), sp=0.4)
        for j, t in enumerate(COLS):
            v = LINKS.get((r, t))
            cx, cy, cw2, ch2 = gx + j * cw + 3, gy + i * ch + 3, cw - 6, ch - 6
            live = v is not None and v > 0
            c.drawRRect(rr(cx, cy, cw2, ch2, 6), P(color=col(CRC, 0.12) if live else col('#1E2A33', 0.42)))
            if v is not None and v == 0:
                p = P(stroke=1.0, color=col(CER, 0.55)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
                c.drawRRect(rr(cx, cy, cw2, ch2, 6), p)
            draw(c, cx, cy, cw2, ch2, v)
            if (r, t) == SEL:
                c.drawRRect(rr(cx - 1, cy - 1, cw2 + 2, ch2 + 2, 7), P(stroke=1.8, color=col(CRC)))


def value(c, x, y, v):
    live = v is not None and v > 0
    text(c, 'OFF' if v is None else f'{v:.2f}', x, y, TF_SB, 9, col(CRC if live else CER, 1 if live else 0.6), align='center')


# 1 — bouton-poussoir façon Moog : le bouton de la case est aussi le commutateur (toucher : ouvrir ou fermer ; tourner :
# profondeur) ; ouvert, une couronne violette s'allume autour
def push_knob(c, x, y, w, h, v):
    cx, cy, R = x + w / 2, y + h / 2 - 8, 15
    on = v is not None
    if on:
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(cx - R - 7, cy - R - 7, 2 * R + 14, 2 * R + 14), 135, 270)
        c.drawPath(a, P(stroke=5, color=col(CRC, 0.18)))
        b = skia.Path(); b.addArc(skia.Rect.MakeXYWH(cx - R - 7, cy - R - 7, 2 * R + 14, 2 * R + 14), 135, max(6, 270 * min(v / 2, 1)))
        p = P(stroke=2.4, color=col(CRC)); p.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawPath(b, p)
    c.drawCircle(cx, cy + 2, R + 3, P(color=col('#000000', 0.35), blur=2.5))
    c.drawCircle(cx, cy, R + 3, P(shader=lin(cx, cy - R, cx, cy + R, [col('#3A4046'), col('#16191C')])))
    fl = skia.Path()
    for k in range(181):
        t = math.radians(k * 2)
        r = R - 1.1 * (0.5 + 0.5 * math.cos(18 * t))
        q = (cx + math.cos(t) * r, cy + math.sin(t) * r)
        fl.moveTo(*q) if k == 0 else fl.lineTo(*q)
    fl.close()
    c.drawPath(fl, P(shader=lin(cx - R, cy - R, cx + R, cy + R, [col('#4A5157'), col('#24282C'), col('#0F1113')], [0, 0.45, 1])))
    rc = R * 0.58
    c.drawCircle(cx, cy, rc, P(shader=skia.GradientShader.MakeSweep(cx, cy, [col('#E9EDF0'), col('#9AA3AA'), col('#F4F6F7'), col('#8D969E'), col('#E9EDF0')])))
    if not on:
        c.drawCircle(cx, cy, R + 3, P(color=col('#1E2A33', 0.35)))
    ang = math.radians(135 + 270 * (min((v or 0) / 2, 1)))
    ip = P(stroke=2.2, color=col('#FFFFFF', 1 if on else 0.6)); ip.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(cx + math.cos(ang) * (R - 1), cy + math.sin(ang) * (R - 1), cx + math.cos(ang) * (R + 3), cy + math.sin(ang) * (R + 3), ip)
    value(c, cx, y + h - 10, v)


# 2 — interrupteur à bascule façon Moog (comme sur le Minimoog) : haut = ouvert, bandeau violet allumé
def rocker(c, x, y, w, h, v):
    on = v is not None
    bw, bh = 26, 40
    bx, by = x + w / 2 - bw / 2, y + 10
    c.drawRRect(rr(bx - 3, by - 3, bw + 6, bh + 6, 5), P(color=col('#0E151A')))
    c.drawRRect(rr(bx - 3, by - 3, bw + 6, bh + 6, 5), P(stroke=0.8, color=col('#8FA0AC', 0.6)))
    top_up = on
    for half in (0, 1):
        hy = by + half * bh / 2
        raised = (half == 0) == top_up
        c.drawRRect(rr(bx, hy, bw, bh / 2, 3), P(shader=lin(0, hy, 0, hy + bh / 2,
                    [col('#F4F6F8' if raised else '#8C969E'), col('#C3CCD3' if raised else '#6E7880')])))
    c.drawLine(bx, by + bh / 2, bx + bw, by + bh / 2, P(stroke=1.0, color=col('#3E4E5B', 0.7)))
    c.drawRRect(rr(bx + 4, by + 4, bw - 8, 4, 2), P(color=col(CRC if on else '#5E6A74')))
    if on:
        c.drawRRect(rr(bx + 2, by + 2, bw - 4, 8, 3), P(color=col(CRC, 0.25)))
    value(c, x + w / 2, y + h - 10, v)


# 3 — touche à voyant de la direction artistique : voyant violet allumé quand la liaison est ouverte
def led_key(c, x, y, w, h, v):
    on = v is not None
    value(c, x + w / 2, y + 26, v)
    d2.key(c, x + w / 2 - 28, y + h - 36, 56, 24, 'ON' if on else 'OFF', led=on, acc=CRC, size=9.5)


def main(out):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    for i, (title, sub, mount_title, fn) in enumerate((
            ('1 — BOUTON-POUSSOIR', 'Le bouton de la case : toucher ouvre ou ferme, tourner dose.', 'BOUTONS', push_knob),
            ('2 — BASCULE FAÇON MOOG', 'Comme sur le Minimoog : haut, ouvert ; bas, fermé.', 'BASCULES', rocker),
            ('3 — TOUCHE À VOYANT', 'La touche de la direction artistique, voyant violet.', 'TOUCHES', led_key))):
        px = 20 + i * 338
        mix.plate(c, px, 16, 322, 322, title, sub)
        mix.mount(c, px + 40, 62, 242, 236, mount_title)
        cells(c, px + 40, 62, 242, 236, fn)
        c.restore()
    text(c, 'Cases à la taille réelle de la grille.  Fermée, une liaison affiche OFF et garde sa valeur.  Pointillé : ouverte mais à zéro.',
         W / 2, 354, TF_M, 9, col(GRA, 0.6), align='center')
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

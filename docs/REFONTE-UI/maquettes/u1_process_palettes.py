#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : trois jeux de couleurs pour les modules de PROCESS (FILTER, DESTRUCT 1,
# DESTRUCT 2), demande du propriétaire du 18 décembre 2026, 0 h 46. Le cahier de la direction artistique interdit
# d'introduire de nouvelles couleurs d'accent sans validation : A en ajoute trois ; B et C n'en ajoutent pas.
# Dans chaque écran : l'onde d'entrée en gris, puis l'onde après chaque module, à la couleur du module.
# Usage : u1_process_palettes.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


mix = load('fm_mix', 'u1_fm_mix.py')
pr1 = load('process1', 'u1_process1.py')
fm1 = pr1.fm1
d2 = mix.d2
col, P, text, rr = d2.col, d2.P, d2.text, d2.rr
CER, GRA = d2.CER, d2.GRA
TF_M, TF_SB, TF_B = d2.TF_M, d2.TF_SB, d2.TF_B
W, H, S = 1040, 362, 2.0
PALETTES = [
    ('A — CIEL · AMBRE · ROSE', 'Trois nouvelles couleurs, bien distinctes.', ('#5AA9FF', '#F2B33D', '#FF6FA8')),
    ('B — NUANCES DU MOTEUR', 'Trois nuances du cyan de la chaîne WT.', ('#00D9CF', '#8AF3EC', '#2E9C96')),
    ('C — MOTEUR · CÉRAMIQUE · TITANE', 'Le cyan, puis deux neutres de la palette.', ('#00D9CF', '#F2F5F7', '#A2AFBA')),
]


def crush(f):                     # D1 Variable Rate Crusher : marches d'amplitude et échantillons tenus
    return lambda t: round(f(math.floor(t * 40) / 40) * 4) / 4


CR = crush(pr1.N1)


def main(out):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    for i, (title, sub, (cf, c1, c2)) in enumerate(PALETTES):
        px = 20 + i * 338
        mix.FMC = cf
        mix.plate(c, px, 16, 322, 322, title, sub)
        x, y, w, h = px + 40, 62, 242, 150
        mix.mount(c, x, y, w, h, 'ONDE')
        ox, oy, gw, gh = x + 10, y + 30, w - 20, h - 40
        c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
        for f, colr, a, wd in ((pr1.IN, CER, 0.35, 1.2), (pr1.FLT, cf, 0.9, 1.5), (pr1.N1, c1, 0.9, 1.5), (CR, c2, 1.0, 1.9)):
            fm1.trace(c, f, ox, oy, gw, gh, 0.42, colr, wd, a, cycles=2.0)
        c.restore()
        for k, (lab, colr) in enumerate((('FILTER', cf), ('DESTRUCT 1', c1), ('DESTRUCT 2', c2))):
            cy = 226 + k * 22
            c.drawRRect(rr(px + 40, cy, 242, 18, 5), P(color=col('#E6EAEC')))
            c.drawRRect(rr(px + 40, cy, 242, 18, 5), P(stroke=0.8, color=col('#B9C1C7')))
            c.drawRRect(rr(px + 46, cy + 3, 4, 12, 2), P(color=col(colr)))
            c.drawLine(px + 210, cy + 9, px + 270, cy + 9, P(stroke=2.4, color=col(colr)))
            text(c, lab, px + 58, cy + 13, TF_SB, 9, col(GRA), sp=0.6)
    text(c, 'Écran : gris = entrée ; puis l’onde après FILTER, après DESTRUCT 1 et après DESTRUCT 2, chacune à la couleur de son module.',
         W / 2, 354, TF_M, 9, col(GRA, 0.6), align='center')
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

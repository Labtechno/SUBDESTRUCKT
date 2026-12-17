#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : vues HARMONIQUES et 3D de l'écran de PROCESS (chaîne WT, exemple de la
# maquette V2), avec les effets des modules à leurs couleurs (question du propriétaire du 18 décembre 2026, vers 1 h 00).
# HARMONIQUES : barres grises = harmoniques de l'entrée ; une ligne par module = harmoniques après ce module.
# 3D : l'onde à chaque étape, de l'entrée (au fond) à la sortie (devant), chaque étape à la couleur de son module.
# Usage : u1_process_vues.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


pr1 = load('process1', 'u1_process1.py')
o1, d2 = pr1.o1, pr1.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_M, TF_SB, TF_B = o1.TF_M, o1.TF_SB, o1.TF_B
STAGES = [('ENTRÉE', pr1.IN, CER), ('FILTER', pr1.FLT, pr1.FC), ('D1', pr1.N1, pr1.D1C), ('D2', pr1.CR, pr1.D2C)]
W, H, S = 720, 680, 2.0


def harmonics(f, n=16, N=512):
    out = []
    for h in range(1, n + 1):
        re = sum(f(k / N) * math.cos(2 * math.pi * h * k / N) for k in range(N)) * 2 / N
        im = sum(f(k / N) * math.sin(2 * math.pi * h * k / N) for k in range(N)) * 2 / N
        out.append(math.hypot(re, im))
    return out


def header(c, x, y, w, active):
    text(c, 'CHAÎNE WT › SORTIE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    for i, t in enumerate(('ONDE', 'HARMONIQUES', '3D')):
        on = t == active
        bx = x + 150 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(pr1.WTC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(pr1.WTC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(pr1.WTC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, _, colr) in enumerate(STAGES):
        lx = x + (444, 494, 542, 572)[k]
        c.drawLine(lx, y + 16.5, lx + 8, y + 16.5, P(stroke=2.0, color=col(colr, 0.55 if k == 0 else 1)))
        text(c, t, lx + 11, y + 20, TF_SB, 7.6, col(colr, 0.75 if k == 0 else 0.95), sp=0.3)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)


def view_harm(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    header(c, x, y, w, 'HARMONIQUES')
    ox, oy, gw, gh = x + 28, y + 40, w - 44, h - 70
    spec = [harmonics(f) for _, f, _ in STAGES]
    top = max(max(s) for s in spec)
    to_y = lambda v: oy + gh - (math.log10(max(v / top, 1e-3)) + 3) / 3 * gh   # échelle en décibels, 60 dB
    for db in (0, 1, 2):
        yy = oy + gh * db / 3
        c.drawLine(ox, yy, ox + gw, yy, P(stroke=0.5, color=col('#8FB3C2', 0.15)))
    bw = gw / 16
    for i, v in enumerate(spec[0]):                    # entrée : barres grises
        bx = ox + i * bw
        c.drawRRect(rr(bx + bw * 0.2, to_y(v), bw * 0.6, oy + gh - to_y(v), 2), P(color=col(CER, 0.22)))
        text(c, str(i + 1), bx + bw / 2, oy + gh + 14, TF_SB, 7.4, col(CER, 0.55), align='center')
    for k in range(1, 4):                              # une ligne par module, à sa couleur
        _, _, colr = STAGES[k]
        p = skia.Path()
        for i, v in enumerate(spec[k]):
            q = (ox + i * bw + bw / 2, to_y(v))
            p.moveTo(*q) if i == 0 else p.lineTo(*q)
        c.drawPath(p, P(stroke=2.0 if k == 3 else 1.6, color=col(colr, 1 if k == 3 else 0.9)))
        for i, v in enumerate(spec[k]):
            c.drawCircle(ox + i * bw + bw / 2, to_y(v), 2.6 if k == 3 else 2.0, P(color=col(colr)))


def view_3d(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    header(c, x, y, w, '3D')
    n = len(STAGES)
    ends = []
    for k, (name, f, colr) in enumerate(STAGES):      # du fond (entrée) vers l'avant (sortie)
        depth = (n - 1 - k) / (n - 1)
        sc = 1 - 0.30 * depth
        ww, hh = (w - 150) * sc, (h - 90) * 0.30 * sc
        bx = x + 44 + depth * 96
        by = y + 80 + (1 - depth) * 150
        ends.append(((bx, by), (bx + ww, by)))
        c.drawLine(bx, by, bx + ww, by, P(stroke=0.7, color=col('#8FB3C2', 0.22)))
        p = skia.Path()
        for i in range(int(ww) + 1):
            t = i / ww * 2
            q = (bx + i, by - f(t) * hh * 0.5)
            p.moveTo(*q) if i == 0 else p.lineTo(*q)
        a = 0.45 + 0.55 * (1 - depth)
        if k == n - 1:
            c.drawPath(p, P(stroke=6, color=col(colr, 0.14)))
        c.drawPath(p, P(stroke=1.2 + 1.2 * (1 - depth), color=col(colr, a if k else 0.45)))
        text(c, name, bx + ww + 10, by + 3, TF_SB, 8, col(colr, a if k else 0.6), sp=0.4)
    for a_, b_ in zip(ends, ends[1:]):                 # rails de perspective
        for e in (0, 1):
            c.drawLine(*a_[e], *b_[e], P(stroke=0.6, color=col('#8FB3C2', 0.18)))


def main(out):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#EBEEEF')))
    view_harm(c, 21, 16, 678, 296)
    view_3d(c, 21, 340, 678, 296)
    text(c, 'Mêmes couleurs dans les trois vues : gris = entrée, ciel = après FILTER, ambre = après DESTRUCT 1, rose = après DESTRUCT 2.',
         W / 2, 664, TF_M, 9, col(GRA, 0.65), align='center')
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

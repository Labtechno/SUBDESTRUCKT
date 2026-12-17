#!/usr/bin/env python3
# SUBDESTRUCKT — refonte U1 : symbole poulpe pour la position réglée de la carte des ondes (remplace le réticule).
# Fonction octopus() réutilisée par u1_onglet1.py. Usage seul : u1_poulpe.py <sortie.png> (planche de 3 styles).
import importlib.util, math, sys
from pathlib import Path
import skia
ROOT = Path(__file__).resolve().parents[3]
spec = importlib.util.spec_from_file_location('da02', str(ROOT / 'docs/DA-CYBERNETIC-DAY/da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
col, P, text, rr = d2.col, d2.P, d2.text, d2.rr


def octopus(c, x, y, s, style='ligne', color='#E4EAEE'):
    """Poulpe centré sur (x, y) = position exacte (entre les yeux). s = hauteur totale approximative."""
    lw = max(1.3, s * 0.055)
    hy = y - s * 0.10
    head = skia.Path()
    head.moveTo(x - s * 0.22, hy + s * 0.14)
    head.cubicTo(x - s * 0.30, hy - s * 0.30, x + s * 0.30, hy - s * 0.30, x + s * 0.22, hy + s * 0.14)
    head.quadTo(x, hy + s * 0.22, x - s * 0.22, hy + s * 0.14); head.close()
    tent = skia.Path()
    for i in range(8):
        sp = (i - 3.5) / 3.5
        if style == 'geo':
            a = math.radians(90 - sp * 80)
            bx, by = x + sp * s * 0.17, hy + s * 0.16
            ex, ey = bx + math.cos(a) * s * 0.30 * (1 if abs(sp) < 0.5 else 1.1), by + math.sin(a) * s * 0.30
            tent.moveTo(bx, by); tent.quadTo((bx + ex) / 2 + sp * s * 0.10, (by + ey) / 2 + s * 0.05, ex, ey)
            continue
        bx, by = x + sp * s * 0.17, hy + s * 0.15
        sg = 1 if sp >= 0 else -1
        k = abs(sp)
        tent.moveTo(bx, by)
        tent.cubicTo(bx + sp * s * 0.10, by + s * 0.26, bx + sp * s * 0.36 + sg * s * 0.04, by + s * (0.36 - 0.08 * k),
                     bx + sp * s * 0.36 + sg * s * 0.14 * (0.4 + k), by + s * (0.22 - 0.10 * k))
    pt = P(stroke=lw, color=col(color)); pt.setStrokeCap(skia.Paint.kRound_Cap); pt.setStrokeJoin(skia.Paint.kRound_Join)
    halo = P(stroke=lw + 2.4, color=col('#1E2A33', 0.55)); halo.setStrokeCap(skia.Paint.kRound_Cap)
    if style == 'plein':
        halo.setStrokeWidth(lw * 1.7 + 2.4)
    c.drawPath(tent, halo)
    if style == 'plein':
        c.drawPath(head, P(stroke=2.4, color=col('#1E2A33', 0.55)))
        c.drawPath(tent, P(stroke=lw * 1.7, color=col(color)))
        c.drawPath(head, P(color=col(color)))
        ec = col('#22303A')
    else:
        c.drawPath(head, halo)
        c.drawPath(tent, pt)
        c.drawPath(head, P(color=col('#3C4D59', 0.85)))
        c.drawPath(head, pt)
        ec = col(color)
    for e in (-1, 1):
        c.drawCircle(x + e * s * 0.075, y, max(1.4, s * 0.042), P(color=ec))


if __name__ == '__main__':
    W, H, S = 960, 420, 2.0
    surf = skia.Surface(int(W * S), int(H * S)); c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#EBEEEF')))
    for i, (st, name) in enumerate((('ligne', 'A — TRAIT'), ('plein', 'B — PLEIN'), ('geo', 'C — ÉPURÉ'))):
        ox = 20 + i * 315
        c.drawRRect(rr(ox, 20, 295, 380, 8), P(color=col('#4A5B68')))
        text(c, name, ox + 147, 50, d2.TF_B, 14, col('#FFFFFF'), align='center', sp=0.6)
        octopus(c, ox + 147, 175, 150, st)
        text(c, 'taille réelle', ox + 147, 300, d2.TF_M, 10, col('#C9D3DA'), align='center')
        c.drawRRect(rr(ox + 97, 315, 100, 70, 4), P(color=col('#4A5B68')))
        c.drawRRect(rr(ox + 97, 315, 100, 70, 4), P(stroke=1, color=col('#6E808D')))
        octopus(c, ox + 147, 352, 34, st)
    surf.makeImageSnapshot().save(sys.argv[1], skia.kPNG)

#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : trois propositions de cadran niveau et panoramique plus ludiques
# (onglet JEU & MIX de la page FM ; demande du propriétaire du 18 décembre 2026, 0 h 06). Réglages inchangés : LVL et PAN
# de chaque opérateur ; les opérateurs silencieux restent à part, prêts à entrer. Exemple d'illustration : OP1 (LVL 0.50,
# centre) et OP2 (LVL 0.30, à droite) entendus ; OP3 (sans effet) et OP4 silencieux. Accent du moteur FM.
# Usage : u1_fm_mix.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia
DA = Path(__file__).resolve().parents[2] / 'DA-CYBERNETIC-DAY'
spec = importlib.util.spec_from_file_location('da02', str(DA / 'da02-composants.py'))
d2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(d2)
col, P, text, bevel, shadow, lin, rad, rr = d2.col, d2.P, d2.text, d2.bevel, d2.shadow, d2.lin, d2.rad, d2.rr
CER, TIT, GRA = d2.CER, d2.TIT, d2.GRA
TF_M, TF_SB, TF_B, TF_R = d2.TF_M, d2.TF_SB, d2.TF_B, d2.TF_R
FMC = '#F2A05E'
W, H, S = 1040, 362, 2.0
HEARD = {1: (0.50, 0.0), 2: (0.30, 0.75)}        # opérateur : (LVL, PAN)
SILENT = [3, 4]
USELESS = {3}


def plate(c, x, y, w, h, title, sub):
    p = bevel(x, y, w, h, 10)
    shadow(c, p, 2, 4, 0.18)
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#F1F3F4'), col('#E9ECEE')])))
    c.drawPath(p, P(stroke=1, color=col('#A5ACB3')))
    c.drawRRect(rr(x + 14, y + 13, 4, 17, 2), P(color=col(FMC)))
    text(c, title, x + 26, y + 27, TF_B, 14, col(GRA), sp=0.4)
    text(c, sub, x + 16, y + h - 16, TF_M, 9.6, col(GRA, 0.62))


def mount(c, x, y, w, h, title, r=8):
    f = skia.Path(); f.addRRect(rr(x - 4, y - 4, w + 8, h + 8, r + 3))
    c.drawPath(f, P(shader=lin(0, y - 4, 0, y + h + 4, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    g = skia.Path(); g.addRRect(rr(x, y, w, h, r))
    d2.smoke(c, g, (x, y, w, h))
    text(c, title, x + 12, y + 19, TF_SB, 8.6, col(CER, 0.9), sp=1.1)
    for i, (t, on) in enumerate((('BASE', True), ('EFF', False))):
        bx = x + w - 92 + i * 46
        c.drawRRect(rr(bx, y + 8, 40, 14, 2), P(stroke=0.9, color=col(FMC if on else CER, 0.95 if on else 0.6)))
        text(c, t, bx + 20, y + 18, TF_SB, 7.6, col(FMC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    c.save(); c.clipPath(g, doAntiAlias=True)
    return g


def chip(c, x, y, n, w=40):
    off = n in USELESS
    c.drawRRect(rr(x, y, w, 18, 9), P(color=col('#2F434D', 0.9)))
    p = P(stroke=1.0, color=col(CER if off else FMC, 0.5 if off else 0.7))
    if off:
        p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
    c.drawRRect(rr(x, y, w, 18, 9), p)
    text(c, f'OP{n}', x + w / 2, y + 12.6, TF_SB, 8.6, col('#FFFFFF', 0.55 if off else 0.9), align='center', sp=0.4)


def orb(c, x, y, r, n):
    c.drawCircle(x, y, r * 2.0, P(color=col(FMC, 0.10)))
    c.drawCircle(x, y, r * 1.4, P(color=col(FMC, 0.18)))
    c.drawCircle(x, y, r, P(shader=rad(x - r * 0.35, y - r * 0.4, r * 1.6, [col('#FFE2C4'), col(FMC), col('#C9783A')], [0, 0.55, 1])))
    text(c, f'OP{n}', x + r + 6, y + 4, TF_B, 9.6, col('#FFFFFF'), sp=0.4)


# ------------------------------------------------------------------------------------------------ 1 — scène
def stage(c, x, y, w, h):
    mount(c, x, y, w, h, 'SCÈNE')
    cx, cy, R = x + w / 2, y + h - 54, 100
    for k in (1, 2, 3):
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(cx - R * k / 3, cy - R * k / 3, 2 * R * k / 3, 2 * R * k / 3), 180, 180)
        c.drawPath(a, P(stroke=0.8, color=col('#8FB3C2', 0.22 if k < 3 else 0.4)))
    c.drawLine(cx - R, cy, cx + R, cy, P(stroke=0.8, color=col('#8FB3C2', 0.3)))
    text(c, 'G', cx - R + 4, cy + 14, TF_SB, 8.5, col(CER, 0.7), align='center')
    text(c, 'D', cx + R - 4, cy + 14, TF_SB, 8.5, col(CER, 0.7), align='center')
    for n, (lvl, pan) in HEARD.items():                  # plus près de l'auditeur = plus fort
        d = R * (1 - 0.85 * lvl)
        th = math.radians(90 - 80 * pan)
        ox, oy = cx + d * math.cos(th), cy - d * math.sin(th)
        for k in (1, 2, 3):                              # ondes qui partent vers vous
            a = skia.Path()
            ang = math.degrees(math.atan2(cy - oy, cx - ox))
            a.addArc(skia.Rect.MakeXYWH(ox - 8 - 6 * k, oy - 8 - 6 * k, 16 + 12 * k, 16 + 12 * k), ang - 28, 56)
            c.drawPath(a, P(stroke=1.2, color=col(FMC, 0.55 - 0.15 * k)))
        orb(c, ox, oy, 7 + 6 * lvl, n)
    c.drawCircle(cx, cy + 4, 9, P(color=col('#C9D3DA')))     # vous : l'auditeur
    for s in (-1, 1):
        a = skia.Path(); a.addArc(skia.Rect.MakeXYWH(cx + s * 9 - 4, cy - 2, 8, 12), 90 - s * 90 - 60, 120)
        c.drawPath(a, P(stroke=1.4, color=col('#C9D3DA')))
    text(c, 'VOUS', cx, cy + 26, TF_SB, 7.6, col(CER, 0.7), align='center', sp=1)
    text(c, 'COULISSES', x + 10, y + h - 30, TF_SB, 7, col(CER, 0.6), sp=0.8)
    chip(c, x + 10, y + h - 24, 3)
    chip(c, x + w - 50, y + h - 24, 4)
    c.restore()


# ------------------------------------------------------------------------------------------------ 2 — console
def console(c, x, y, w, h):
    mount(c, x, y, w, h, 'CONSOLE')
    sw = (w - 20) / 4
    for i, n in enumerate((1, 2, 3, 4)):
        lvl, pan = HEARD.get(n, (0.0, 0.0))
        off = n in USELESS
        x0 = x + 10 + i * sw
        if off:
            p = P(stroke=1.0, color=col(CER, 0.45)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
            c.drawRRect(rr(x0 + 2, y + 30, sw - 4, h - 38, 5), p)
        kx, ky = x0 + sw / 2, y + 46                      # panoramique
        c.drawCircle(kx, ky, 9, P(shader=rad(kx - 3, ky - 3, 14, [col('#F4F6F8'), col(CER), col('#AEB8C0')], [0, 0.6, 1])))
        a = math.radians(270 + 135 * pan)
        c.drawLine(kx + math.cos(a) * 2, ky + math.sin(a) * 2, kx + math.cos(a) * 7.5, ky + math.sin(a) * 7.5, P(stroke=1.6, color=col(GRA)))
        top, bot = y + 66, y + 184
        segs = 12
        for k in range(segs):                            # LED : le niveau du son, en direct
            sy = bot - (k + 1) * (bot - top) / segs
            on = (k + 0.5) / segs <= lvl * 1.25
            colr = FMC if k < 9 else '#FF6B4A'
            c.drawRRect(rr(x0 + 8, sy + 1, 8, (bot - top) / segs - 2, 1.5), P(color=col(colr, 0.95 if on else 0.12)))
        gx = x0 + sw / 2 + 8
        c.drawRRect(rr(gx - 2, top, 4, bot - top, 2), P(color=col('#0E151A', 0.8)))
        fy = bot - lvl * (bot - top)
        c.drawRRect(rr(gx - 11, fy - 7, 22, 14, 3), P(shader=lin(0, fy - 7, 0, fy + 7, [col('#E9EDF0'), col('#9AA3AA')])))
        c.drawLine(gx - 8, fy, gx + 8, fy, P(stroke=1.2, color=col(GRA)))
        text(c, f'OP{n}', x0 + sw / 2, y + 202, TF_SB, 8.8, col('#FFFFFF', 0.5 if off else 0.9), align='center', sp=0.4)
        c.drawRRect(rr(x0 + sw / 2 - 9, y + 210, 18, 11, 2), P(color=col('#2F434D')))
        c.drawRRect(rr(x0 + sw / 2 - 9, y + 210, 18, 11, 2), P(stroke=0.8, color=col(CER, 0.5)))
        text(c, 'M', x0 + sw / 2, y + 218.5, TF_SB, 7, col(CER, 0.7), align='center')
    c.restore()


# ------------------------------------------------------------------------------------------------ 3 — bulles
def bubbles(c, x, y, w, h):
    mount(c, x, y, w, h, 'BULLES')
    ly, lx0, lx1 = y + h - 48, x + 26, x + w - 26
    c.drawLine(lx0, ly, lx1, ly, P(stroke=1.0, color=col('#8FB3C2', 0.45)))
    c.drawLine((lx0 + lx1) / 2, ly - 4, (lx0 + lx1) / 2, ly + 4, P(stroke=1.0, color=col('#8FB3C2', 0.45)))
    text(c, 'G', lx0 - 10, ly + 4, TF_SB, 8.5, col(CER, 0.7), align='center')
    text(c, 'D', lx1 + 10, ly + 4, TF_SB, 8.5, col(CER, 0.7), align='center')
    for n, (lvl, pan) in HEARD.items():                  # taille de la bulle = niveau ; place = panoramique
        r = 10 + 48 * lvl
        bx, by = lx0 + (pan + 1) / 2 * (lx1 - lx0), ly - 6 - r
        c.drawCircle(bx, by, r, P(color=col(FMC, 0.16)))
        c.drawCircle(bx, by, r, P(stroke=1.6, color=col(FMC, 0.9)))
        c.drawCircle(bx - r * 0.42, by - r * 0.45, r * 0.13, P(color=col('#FFFFFF', 0.35)))
        c.drawLine(bx, by + r, bx, ly, P(stroke=0.8, color=col(FMC, 0.35)))
        text(c, f'OP{n}', bx, by + 4, TF_B, 9.6 if r > 20 else 8, col('#FFFFFF'), align='center', sp=0.4)
    text(c, 'DÉGONFLÉES', x + 10, y + h - 30, TF_SB, 7, col(CER, 0.6), sp=0.8)
    chip(c, x + 10, y + h - 24, 3)
    chip(c, x + 54, y + h - 24, 4)
    c.restore()


def main(out):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    for i, (title, sub, fn) in enumerate((
            ('1 — SCÈNE', 'Plus près de vous : plus fort ; gauche, droite : panoramique.', stage),
            ('2 — CONSOLE', 'Un fader par opérateur ; LED au rythme du son.', console),
            ('3 — BULLES', 'Glisser vers le haut gonfle la bulle ; sur les côtés, la déplace.', bubbles))):
        px = 20 + i * 338
        plate(c, px, 16, 322, 322, title, sub)
        fn(c, px + 40, 62, 242, 236)
    text(c, 'Mêmes réglages qu’aujourd’hui (LVL et PAN de chaque opérateur) ; les silencieux restent à part, prêts à entrer.  Exemple : OP1 et OP2 entendus.',
         W / 2, 354, TF_M, 9, col(GRA, 0.6), align='center')
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

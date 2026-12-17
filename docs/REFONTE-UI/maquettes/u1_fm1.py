#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 1 de la page FM (RÉSEAU, nom provisoire),
# 1440 x 900, dans la logique de WAVETABLE (choix du propriétaire du 17 décembre 2026 : « Proposez, même logique » ;
# « 3 onglets par étape »). Accent du moteur FM (tok::fm, #F2A05E) à la place du cyan de la WT.
# Exemple : structure Diamond (OP4 > OP2 0.80, OP4 > OP3 0.40, OP2 > OP1 1.20 choisie, OP3 > OP1 0.00) et boucle
# OP4 > OP4 0.30 ; ratios 1, 2, 3, 4 ; seul OP1 va au mix (LVL 0.50) ; OP3 n'a donc aucun effet audible.
# Contenu : ui/FmInteractionPanel.cpp, source/core/Topology.cpp, source/core/ParamTable.inc (lecture seule).
# Usage : u1_fm1.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
FMC = '#F2A05E'
o1.CYA = FMC                     # les pièces communes prennent l'accent du moteur FM
d2 = o1.d2
col, P, text, lin, rr = o1.col, o1.P, o1.text, o1.lin, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

RATIO = {1: 1.0, 2: 2.0, 3: 3.0, 4: 4.0}
LVL = {1: 0.50, 2: 0.0, 3: 0.0, 4: 0.0}
LINKS = {(4, 2): 0.80, (4, 3): 0.40, (2, 1): 1.20, (3, 1): 0.00, (4, 4): 0.30}
SEL = (2, 1)
USELESS = {3}                    # OP3 : sa seule flèche est à zéro et il ne va pas au mix


# ------------------------------------------------------------------------------------------------ onde FM d'exemple
def fm_out(t):
    m4 = math.sin(2 * math.pi * 4 * t + 0.30 * math.sin(2 * math.pi * 4 * t))
    m2 = math.sin(2 * math.pi * 2 * t + LINKS[(4, 2)] * m4)
    m3 = math.sin(2 * math.pi * 3 * t + LINKS[(4, 3)] * m4)
    return math.sin(2 * math.pi * t + LINKS[(2, 1)] * m2 + LINKS[(3, 1)] * m3)


def trace(c, f, x, y, w, h, amp, color, width, alpha=1.0, cycles=2.0):
    n = int(w)
    p = skia.Path()
    for k in range(n + 1):
        q = (x + k / n * w, y + h / 2 - f(k / n * cycles) * h * amp)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=width, color=col(color, alpha)))


# ------------------------------------------------------------------------------------------------ réseau
NODE_W, NODE_H = 112, 64


def node_pos(x, y, w, h):
    cx = x + w / 2
    return {4: (cx, y + 120), 2: (x + 150, y + 300), 3: (x + w - 150, y + 300), 1: (cx, y + 470)}


def clip(c1, c2, pad=6):
    """Segment entre deux modules, coupé à leurs bords."""
    dx, dy = c2[0] - c1[0], c2[1] - c1[1]
    hw, hh = NODE_W / 2 + pad, NODE_H / 2 + pad
    t = min(hw / abs(dx) if dx else 1e9, hh / abs(dy) if dy else 1e9)
    return (c1[0] + dx * t, c1[1] + dy * t), (c2[0] - dx * t, c2[1] - dy * t)


def arrow_head(c, p0, p1, color, size=8):
    a = math.atan2(p1[1] - p0[1], p1[0] - p0[0])
    tri = skia.Path()
    tri.moveTo(*p1)
    tri.lineTo(p1[0] - size * math.cos(a - 0.42), p1[1] - size * math.sin(a - 0.42))
    tri.lineTo(p1[0] - size * math.cos(a + 0.42), p1[1] - size * math.sin(a + 0.42))
    tri.close()
    c.drawPath(tri, P(color=color))


def pill(c, x, y, t, strong=False, dim=False):
    w = 40
    c.drawRRect(rr(x - w / 2, y - 8, w, 16, 8), P(color=col('#1E2A33', 0.92)))
    c.drawRRect(rr(x - w / 2, y - 8, w, 16, 8), P(stroke=1.0 if strong else 0.7, color=col(CER if dim else FMC, 0.5 if dim else (1 if strong else 0.7))))
    text(c, t, x, y + 3.4, TF_SB, 9, col(CER if dim else FMC, 0.7 if dim else 1), align='center')


def link(c, a, b, v, sel, pos):
    p0, p1 = clip(pos[a], pos[b])
    zero = v == 0
    if zero:
        p = P(stroke=1.4, color=col(CER, 0.5)); p.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
        c.drawLine(*p0, *p1, p)
        arrow_head(c, p0, p1, col(CER, 0.5), 7)
    else:
        wdt = 1.6 + 1.6 * min(v, 2.0)
        if sel:
            c.drawLine(*p0, *p1, P(stroke=wdt + 7, color=col(FMC, 0.16)))
        c.drawLine(*p0, *p1, P(stroke=wdt, color=col(FMC, 1.0 if sel else 0.72)))
        arrow_head(c, p0, p1, col(FMC, 1.0 if sel else 0.8), 9 + wdt)
    mx, my = (p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2
    pill(c, mx, my, f'{v:.2f}', strong=sel, dim=zero)


def loop(c, n, v, pos):
    cx, cy = pos[n]
    ox, oy = cx + NODE_W / 2 - 8, cy - NODE_H / 2 + 4
    p = skia.Path(); p.addArc(skia.Rect.MakeXYWH(ox - 4, oy - 30, 36, 36), 160, 270)
    wdt = 1.6 + 1.6 * min(v, 2.0)
    c.drawPath(p, P(stroke=wdt, color=col(FMC, 0.8)))
    end = (ox - 4 + 18 + 18 * math.cos(math.radians(70)), oy - 30 + 18 + 18 * math.sin(math.radians(70)))
    arrow_head(c, (end[0] + 6, end[1] - 9), end, col(FMC, 0.85), 9)
    pill(c, ox + 44, oy - 24, f'{v:.2f}')


def module(c, n, pos):
    cx, cy = pos[n]
    x, y = cx - NODE_W / 2, cy - NODE_H / 2
    off = n in USELESS
    c.drawRRect(rr(x, y, NODE_W, NODE_H, 8), P(color=col('#2F434D', 0.95)))
    if off:
        p = P(stroke=1.3, color=col(CER, 0.55)); p.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
        c.drawRRect(rr(x, y, NODE_W, NODE_H, 8), p)
    else:
        c.drawRRect(rr(x, y, NODE_W, NODE_H, 8), P(stroke=1.4, color=col(FMC)))
    text(c, f'OP{n}', x + 12, y + 22, TF_B, 13, col('#FFFFFF', 0.55 if off else 1), sp=0.6)
    text(c, f'×{RATIO[n]:.2f}', x + NODE_W - 12, y + 22, TF_SB, 10, col(CER, 0.5 if off else 0.85), align='right')
    g = skia.Path()
    for k in range(41):
        t = k / 40
        q = (x + 14 + t * (NODE_W - 28), y + 44 - math.sin(2 * math.pi * t) * 8)
        g.moveTo(*q) if k == 0 else g.lineTo(*q)
    c.drawPath(g, P(stroke=1.6, color=col(CER if off else FMC, 0.45 if off else 0.9)))


def network(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'QUI TRANSFORME QUI ?', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    pos = node_pos(x, y, w, h)
    # vers le mix : barre en bas, trait depuis chaque opérateur entendu
    by = y + h - 52
    c.drawRRect(rr(x + 70, by, w - 140, 26, 6), P(color=col('#1E2A33', 0.75)))
    c.drawRRect(rr(x + 70, by, w - 140, 26, 6), P(stroke=0.9, color=col(CER, 0.45)))
    text(c, 'VERS LE MIX', x + 86, by + 17, TF_SB, 9, col(CER, 0.85), sp=1.0)
    for n, l in LVL.items():
        if l > 0:
            cx, cy = pos[n]
            c.drawLine(cx, cy + NODE_H / 2 + 4, cx, by - 2, P(stroke=2.2, color=col(FMC, 0.9)))
            arrow_head(c, (cx, by - 20), (cx, by - 1), col(FMC), 9)
            pill(c, cx + 34, (cy + NODE_H / 2 + by) / 2, f'{l:.2f}')
    for (a, b), v in LINKS.items():
        if a != b:
            link(c, a, b, v, (a, b) == SEL, pos)
    for n in (4, 2, 3, 1):
        module(c, n, pos)
    for (a, b), v in LINKS.items():
        if a == b:
            loop(c, a, v, pos)


def preview(c, x, y, w, h):
    """Aperçu de la structure choisie dans la liste (sans changer le son)."""
    g = skia.Path(); g.addRRect(rr(x, y, w, h, 5))
    d2.smoke(c, g, (x, y, w, h))
    text(c, 'APERÇU', x + 8, y + 12, TF_SB, 7, col(CER, 0.7), sp=0.8)
    pts = {4: (x + w / 2, y + 12), 2: (x + w / 2 - 32, y + h / 2 + 2), 3: (x + w / 2 + 32, y + h / 2 + 2), 1: (x + w / 2, y + h - 9)}
    for a, b in ((4, 2), (4, 3), (2, 1), (3, 1)):
        c.drawLine(*pts[a], *pts[b], P(stroke=1.2, color=col(FMC, 0.75)))
    for n, q in pts.items():
        c.drawCircle(*q, 5, P(color=col('#2F434D')))
        c.drawCircle(*q, 5, P(stroke=1.0, color=col(FMC)))


# ------------------------------------------------------------------------------------------------ toutes les liaisons
def matrix(c, x, y):
    text(c, 'lignes : source  ·  colonnes : transformé', x + 10, y + 40, TF_M, 8.4, col(GRA, 0.6))
    gx, gy, cw, ch = x + 42, y + 64, 44, 34
    for k in range(4):
        text(c, f'OP{k + 1}', gx + k * cw + cw / 2, gy - 6, TF_SB, 9, col(GRA, 0.8), align='center')
        text(c, f'OP{k + 1}', x + 24, gy + k * ch + ch / 2 + 3.4, TF_SB, 9, col(GRA, 0.8), align='center')
    for r in range(1, 5):
        for d in range(1, 5):
            cx, cy = gx + (d - 1) * cw, gy + (r - 1) * ch
            v = LINKS.get((r, d))
            c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), P(color=col('#DCE2E6')))
            if v is None:
                c.drawCircle(cx + cw / 2, cy + ch / 2, 1.6, P(color=col(GRA, 0.3)))
            elif v == 0:
                p = P(stroke=1.0, color=col(GRA, 0.5)); p.setPathEffect(skia.DashPathEffect.Make([3, 2], 0))
                c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), p)
                text(c, '0.00', cx + cw / 2, cy + ch / 2 + 3.4, TF_SB, 8.6, col(GRA, 0.5), align='center')
            else:
                c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), P(color=col(FMC, 0.18 + 0.5 * min(v, 2) / 2)))
                text(c, f'{v:.2f}', cx + cw / 2, cy + ch / 2 + 3.4, TF_SB, 8.6, col(GRA), align='center')
            if r == d:
                c.drawRRect(rr(cx + 2, cy + 2, cw - 4, ch - 4, 4), P(stroke=0.6, color=col(GRA, 0.35)))
            if (r, d) == SEL:
                c.drawRRect(rr(cx + 0.5, cy + 0.5, cw - 1, ch - 1, 5), P(stroke=2.0, color=col(FMC)))


# ------------------------------------------------------------------------------------------------ écran
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'FM WAVE', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(FMC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(FMC if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(FMC if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('SINUS', CER, 0.55), ('SORTIE FM', FMC, 1.0))):
        lx = x + 458 + k * 62
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.4)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    trace(c, lambda t: math.sin(2 * math.pi * t), ox, oy, gw, gh, 0.42, CER, 1.4, 0.35)
    trace(c, fm_out, ox, oy, gw, gh, 0.42, FMC, 6.0, 0.13)
    trace(c, fm_out, ox, oy, gw, gh, 0.42, FMC, 2.4)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(0, ['RÉSEAU', 'ACCORD & SOURCE', 'JEU & MIX'], '1440x900-sound-design-1.png')

    # panneau gauche : structure de départ et réseau
    o1.plate(c, 10, 158, 700, 734, 'RÉSEAU', 'qui transforme qui')
    d2.field(c, 46, 210, 300, 34, 'Diamond', '5 / 10', FMC)
    preview(c, 356, 205, 150, 44)
    d2.key(c, 516, 210, 158, 34, 'APPLIQUER', acc=FMC)
    network(c, 46, 262, 628, 612)

    # panneau droit : l'onde, la liaison choisie, toutes les liaisons, les boucles
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que le réseau fait au son')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 450, 212, 'LIAISON CHOISIE')
    o1.selector(c, 742, 548, 'SOURCE', ['OP1', 'OP2', 'OP3', 'OP4'], 1, w=110)
    o1.selector(c, 862, 548, 'TRANSFORME', ['OP1', 'OP2', 'OP3', 'OP4'], 0, w=110)
    o1.moog(c, 1090, 612, 'INTENSITÉ', '1.20', LINKS[SEL] / 8, nums={0: '0', 5: '4', 10: '8'})
    d2.key(c, 746, 652, 220, 30, 'RETIRER', acc=FMC)
    text(c, 'Reliés · la source transforme la destination', 746, 708, TF_M, 9.5, col(GRA, 0.7))
    o1.subcard(c, 1188, 518, 228, 212, 'TOUTES LES LIAISONS')
    matrix(c, 1188, 518)
    o1.subcard(c, 730, 738, 686, 88, 'BOUCLES')
    o1.selector(c, 930, 746, 'DÉPART DES BOUCLES', ['CONTINUOUS', 'NOTE RESET'], 0, w=150)
    text(c, 'agit sur les boucles du réseau ; ici OP4 → OP4', 1110, 800, TF_M, 9.5, col(GRA, 0.6))
    note = lambda t, y: text(c, t, 730, y, TF_M, 10, col(GRA, 0.62))
    note('Réseau : glisser d’un opérateur à l’autre pour relier ; clic sur une flèche ou une case pour la choisir.', 842)
    note('Épaisseur d’une flèche : intensité.  Trait vers le bas : opérateur entendu dans le mix.', 856)
    note('Pointillé : sans effet ici (flèche à zéro ; OP3, qui ne transforme rien d’audible et ne va pas au mix).', 870)
    text(c, 'Maquette U1 · FM, onglet 1 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 3 de WAVETABLE (ACCORDER & DOSER), 1440 x 900, dans
# la logique des onglets 1 et 2 validés (réponse du propriétaire du 17 décembre 2026 : « Proposez, même logique »).
# Exemple : COARSE +7 st (une quinte), FINE 0 ct ; PH MODE Fixed, PHASE 0.25 ; SYNC Off (SRC sans effet) ;
# CHAR 0.30, PROFILE Bit Reduce ; LVL 0.50. Ordre des étapes : celui du moteur pour ces réglages (hauteur, départ à la
# note, synchro, caractère, niveau ; source/engine/Engine.cpp, lecture seule). Pièces communes : u1_onglet1.py et
# u1_onglet2.py. Usage : u1_onglet3.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
o2 = load('onglet2', 'u1_onglet2.py')
d2 = o1.d2
col, P, text, lin, rr = o1.col, o1.P, o1.text, o1.lin, o1.rr
CER, GRA, CYA = o1.CER, o1.GRA, o1.CYA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FLOW = o2.FLOW

COARSE, FINE, PHASE, CHAR, LVL = 7, 0, 0.25, 0.30, 0.50
RATIO = 2 ** ((COARSE + FINE / 100) / 12)
BASE = o2.W4                     # l'onde qui sort de l'onglet 2


# ------------------------------------------------------------------------------------------------ ondes d'exemple
def bits(y, levels=3):           # Bit Reduce : amplitude en marches
    return round(y * levels) / levels


NOTES = (0.0, 0.55)              # deux notes jouées dans la fenêtre


def started(u, cyc):             # PH MODE Fixed : à chaque note, l'onde repart de PHASE
    n0 = max(n for n in NOTES if n <= u)
    return PHASE + (u - n0) * cyc


CYC0 = 2.0
CYC1 = CYC0 * RATIO
S0 = lambda u: BASE(u * CYC0)                       # avant : hauteur de départ
S1 = lambda u: BASE(u * CYC1 + 0.6)                 # accordée, libre
S2 = lambda u: BASE(started(u, CYC1))               # accordée, repart à PHASE à chaque note
S4 = lambda u: bits(S2(u))                          # caractère : Bit Reduce
S5 = lambda u: LVL * S4(u)                          # niveau


def trace_u(c, f, x, y, w, h, amp, color, width, alpha=1.0):
    """Trace f(u), u de 0 à 1 sur la largeur (fenêtre de temps)."""
    n = int(w)
    p = skia.Path()
    prev = None
    for k in range(n + 1):
        u = k / n
        q = (x + u * w, y + h / 2 - f(u) * h * amp)
        p.moveTo(*q) if prev is None else p.lineTo(*q)
        prev = q
    c.drawPath(p, P(stroke=width, color=col(color, alpha)))


# ------------------------------------------------------------------------------------------------ pièces
def chip3(c, x, y, w, h, title, sub=None, gauge=None):
    c.drawRRect(rr(x, y, w, h, 5), P(color=col('#2F434D', 0.92)))
    c.drawRRect(rr(x, y, w, h, 5), P(stroke=1.2, color=col(CYA)))
    text(c, title, x + 14, y + h / 2 - 2, TF_SB, 9.6, col('#FFFFFF'), sp=0.5)
    if sub:
        text(c, sub, x + 14, y + h / 2 + 12, TF_M, 8.8, col(CER, 0.75), sp=0.2)
    if gauge is not None:
        bx, by, bw = x + 14, y + h / 2 + 7, w - 28
        c.drawRRect(rr(bx, by, bw, 3.4, 1.7), P(color=col('#FFFFFF', 0.16)))
        c.drawRRect(rr(bx, by, bw * gauge, 3.4, 1.7), P(color=col(CYA)))


STAGES = [
    ('ACCORD', 'la hauteur : COARSE et FINE', True, S1, S0, ('+7 st  ·  0 ct', 'une quinte au-dessus', None)),
    ('DÉPART', 'où l’onde repart à chaque note', True, S2, S1, ('FIXED  ·  0.25', 'repart au même point', None)),
    ('SYNCHRO', 'recalée sur une autre onde', False, S2, None, ('Hard · Soft', 'source : Internal, OP1 à OP4')),
    ('CARACTÈRE', 'le grain : CHAR et PROFILE', True, S4, S2, ('BIT REDUCE', None, CHAR)),
    ('NIVEAU', 'la dose envoyée dans le mix', True, S5, S4, ('LVL  ·  0.50', None, LVL)),
]


def steps_map(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'ÉTAPES', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, '·  ORDRE DU MOTEUR', x + 68, y + 20, TF_SB, 9, col(CER, 0.6), sp=0.8)
    o1.badge(c, x + w - 136, y + 9, 'BASE', True)
    o1.badge(c, x + w - 86, y + 9, 'EFF', False)
    n, gap, top = len(STAGES), 14, y + 40
    rh = (h - 40 - 14 - gap * (n - 1)) / n
    fx = x + 26
    centres = [top + i * (rh + gap) + rh / 2 for i in range(n)]
    for i in range(n - 1):
        y0, y1 = centres[i] + 8, centres[i + 1] - 8
        c.drawLine(fx, y0, fx, y1 - 5, P(stroke=1.6, color=col(FLOW)))
        tri = skia.Path(); tri.moveTo(fx - 4, y1 - 7); tri.lineTo(fx, y1 - 1); tri.lineTo(fx + 4, y1 - 7); tri.close()
        c.drawPath(tri, P(color=col(FLOW)))
    for i, (name, desc, lit, wave, ghost, info) in enumerate(STAGES):
        ry, rx, rw = top + i * (rh + gap), x + 46, w - 60
        c.drawRRect(rr(rx, ry, rw, rh, 5), P(color=col('#40626A' if lit else '#4A5B68')))
        if lit:
            c.drawRRect(rr(rx, ry, rw, rh, 5), P(stroke=1.4, color=col(CYA)))
            c.drawCircle(fx, centres[i], 10, P(color=col(CYA, 0.18)))
            c.drawCircle(fx, centres[i], 5.5, P(color=col(CYA)))
        else:
            c.drawCircle(fx, centres[i], 4.5, P(stroke=1.4, color=col(CER, 0.6)))
        text(c, name, rx + 16, centres[i] - 3, TF_B, 12.5, col('#FFFFFF' if lit else CER, 1 if lit else 0.85), sp=0.8)
        text(c, desc, rx + 16, centres[i] + 15, TF_M, 9.5, col(CER, 0.62), sp=0.2)
        wx, wy, ww, wh = rx + 176, ry + 12, 220, rh - 24
        c.drawLine(wx, wy + wh / 2, wx + ww, wy + wh / 2, P(stroke=0.6, color=col('#8FB3C2', 0.22)))
        if name == 'DÉPART':  # repères des notes jouées
            for u in NOTES:
                nx = wx + u * ww
                g = P(stroke=1.0, color=col(CER, 0.55)); g.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
                c.drawLine(nx, wy - 2, nx, wy + wh + 2, g)
                tri = skia.Path(); tri.moveTo(nx - 4, wy - 7); tri.lineTo(nx + 4, wy - 7); tri.lineTo(nx, wy - 1); tri.close()
                c.drawPath(tri, P(color=col(CER, 0.8)))
        if lit:
            trace_u(c, ghost, wx, wy, ww, wh, 0.42, CER, 1.2, 0.30)
            trace_u(c, wave, wx, wy, ww, wh, 0.42, CYA, 2.0)
        else:
            trace_u(c, wave, wx, wy, ww, wh, 0.42, '#9FB3C2', 1.2, 0.55)
        cx0, cw = rx + 412, 146
        if lit:
            t, sub, gauge = info
            chip3(c, cx0, centres[i] - 21, cw, 42, t, sub, gauge)
        else:
            p = P(stroke=1.0, color=col(CER, 0.45)); p.setPathEffect(skia.DashPathEffect.Make([3, 2.5], 0))
            c.drawRRect(rr(cx0, centres[i] - 21, cw, 42, 5), p)
            text(c, info[0], cx0 + cw / 2, centres[i] - 3, TF_M, 8.6, col(CER, 0.55), align='center', sp=0.3)
            text(c, info[1], cx0 + cw / 2, centres[i] + 11, TF_M, 8.6, col(CER, 0.55), align='center', sp=0.3)


# ------------------------------------------------------------------------------------------------ écran du résultat
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'WAVE › HARMONICS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    for i, (t, on) in enumerate((('ONDE', True), ('HARMONIQUES', False), ('3D', False))):
        bx = x + 160 + i * 96
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(color=col(CYA, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 90, 17, 3), P(stroke=0.9, color=col(CYA if on else CER, 0.95 if on else 0.5)))
        text(c, t, bx + 45, y + 20, TF_SB, 8.4, col(CYA if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for k, (t, colr, a) in enumerate((('AVANT', CER, 0.55), ('APRÈS', CYA, 1.0))):
        lx = x + 470 + k * 74
        c.drawLine(lx, y + 16.5, lx + 14, y + 16.5, P(stroke=2.0, color=col(colr, a)))
        text(c, t, lx + 19, y + 20, TF_SB, 8, col(colr, 0.9 if k else 0.75), sp=0.5)
    ox, oy, gw, gh = x + 16, y + 36, w - 32, h - 50
    for k in range(1, 8):
        c.drawLine(ox + gw * k / 8, oy, ox + gw * k / 8, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
    c.drawLine(ox, oy + gh / 2, ox + gw, oy + gh / 2, P(stroke=0.7, color=col('#8FB3C2', 0.28)))
    after = lambda t: LVL * bits(BASE(t))           # écran par cycles : la hauteur et le départ ne changent pas la forme
    o2.trace(c, BASE, ox, oy, gw, gh, 0.42, CER, 1.6, 0.35)
    o2.trace(c, after, ox, oy, gw, gh, 0.42, CYA, 6.0, 0.13)
    o2.trace(c, after, ox, oy, gw, gh, 0.42, CYA, 2.4)


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(2)

    # panneau gauche : l'effet de chaque groupe de réglages, du jeu au mix
    o1.plate(c, 10, 158, 700, 734, 'DU JEU AU MIX', 'ce que fait chaque groupe de réglages')
    steps_map(c, 46, 210, 628, 664)

    # panneau droit : le résultat, puis les réglages dans l'ordre des étapes
    o1.plate(c, 716, 158, 714, 734, 'ONDE', 'ce que l’on entend, accordé et dosé')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 220, 312, 'ACCORD')
    o1.moog(c, 840, 600, 'COARSE', '+7 st', (COARSE + 48) / 96, nums={0: '-48', 10: '+48'})
    o1.moog(c, 840, 740, 'FINE', '0 ct', (FINE + 100) / 200, nums={0: '-100', 10: '+100'})
    o1.subcard(c, 958, 518, 226, 312, 'DÉPART ET SYNCHRO')
    o1.selector(c, 964, 560, 'PH MODE', ['FREE', 'RETRIGGER', 'FIXED', 'RANDOM'], 2)
    d2.nexus(c, 1112, 574, 'PHASE', f'{PHASE:.2f}', PHASE, CYA)
    o1.selector(c, 962, 700, 'SYNC', ['OFF', 'HARD', 'SOFT'], 0)
    o2.selector_off(c, 1066, 700, 'SRC', ['INTERNAL', 'OP1', 'OP2', 'OP3', 'OP4'], 0, w=120, step=13)
    o1.subcard(c, 1192, 518, 224, 312, 'CARACTÈRE ET NIVEAU')
    d2.nexus(c, 1198, 574, 'CHAR', f'{CHAR:.2f}', CHAR, CYA)
    o1.selector(c, 1262, 560, 'PROFILE', ['PHASE QUANTIZE', 'BIT REDUCE', 'SAMPLE HOLD'], 1, w=140)
    o1.moog(c, 1304, 740, 'LVL', f'{LVL:.2f}', LVL)
    note = lambda t, y: text(c, t, 730, y, TF_M, 10, col(GRA, 0.62))
    note('Du jeu au mix : l’effet de chaque groupe de réglages, dans l’ordre du moteur ; une étape allumée change le son.', 852)
    note('Pointillé : sans effet ici (PHASE : seulement en FIXED ; SRC : seulement si SYNC est actif ; PROFILE : si CHAR > 0).', 866)
    text(c, 'Maquette U1 · onglet 3 · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

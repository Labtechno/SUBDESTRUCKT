#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette de l'onglet 3 de la page MODULATION (HASARD & SUIVEURS, nom
# provisoire), 1440 x 900, sur le modèle des onglets ENVELOPPES (V2) et LFO validés le 18 décembre 2026.
# Six sources, lues dans le moteur (source/dsp/ModSources.h, source/engine/Engine.cpp, en lecture seule) :
#   RANDOM HOLD : un tirage au hasard par période, en paliers, bipolaire (RATE 0.01 à 100 Hz) ;
#   RANDOM SMOOTH : mêmes tirages reliés en douceur (cosinus), bipolaire (RATE 0.01 à 100 Hz) ;
#   CHAOS : attracteur de Lorenz (sigma 10, rho 28, bêta 8/3), sortie = x / 20 bornée à ±1 ; RATE règle la vitesse
#           (temps de Lorenz = RATE × 0,5 par seconde) ;
#   FOLLOWER WT / FM / GLOBAL : suiveurs d'enveloppe (ATK 0,5 ms à 1 s, REL 5 ms à 5 s) qui écoutent le son WT après sa
#           chaîne, le son FM après sa chaîne, la sortie après la chaîne globale.
# Règle validée « Oui, partout » : une source reliée à rien est en pointillé, « AUCUNE LIAISON ». Exemple : CHAOS choisi
# (RATE 1.50 Hz) et relié à FLT WT CUTOFF ; FOLLOWER FM relié à FLT GLOBAL CUTOFF ; les quatre autres reliés à rien.
# Correction du 18 décembre (Claude) : l'exemple d'abord dessiné, FOLLOWER FM → WT X, est refusé par le moteur (un suiveur
# n'agit qu'en aval du son qu'il écoute : source/core/ModMatrix.cpp, followerAllowed).
# Usage : u1_mod3.py <sortie.png>
import importlib.util, math, random, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


m1 = load('mod1', 'u1_mod1.py')
o1, o2, d2 = m1.o1, m1.o2, m1.d2
MODC = m1.MODC
o1.CYA = MODC
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B

HASARD = ['RANDOM HOLD', 'RANDOM SMOOTH', 'CHAOS']
SUIVEURS = ['FOLLOWER WT', 'FOLLOWER FM', 'FOLLOWER GLOBAL']
LINKED = {'CHAOS': 'FLT WT CUTOFF', 'FOLLOWER FM': 'FLT GLOBAL CUTOFF'}   # exemple ; les autres : reliées à rien
SEL = 'CHAOS'
RATE = {'RANDOM HOLD': 2.0, 'RANDOM SMOOTH': 1.0, 'CHAOS': 1.5}
FOL = {'FOLLOWER WT': (0.010, 0.200), 'FOLLOWER FM': (0.005, 0.120), 'FOLLOWER GLOBAL': (0.010, 0.200)}
SPAN = 4.0                                             # secondes affichées dans les vignettes et l'écran


# ------------------------------------------------------------------------------------------------ calculs
def lorenz(n, h=0.005, warm=6000):
    x, y, z = 1.0, 1.0, 1.0
    out = []
    for i in range(warm + n):
        dx, dy, dz = 10.0 * (y - x), x * (28.0 - z) - y, x * y - (8.0 / 3.0) * z
        xe, ye, ze = x + h * dx, y + h * dy, z + h * dz
        dx2, dy2, dz2 = 10.0 * (ye - xe), xe * (28.0 - ze) - ye, xe * ye - (8.0 / 3.0) * ze
        x += 0.5 * h * (dx + dx2); y += 0.5 * h * (dy + dy2); z += 0.5 * h * (dz + dz2)
        if i >= warm:
            out.append((x, y, z))
    return out


ATT = lorenz(8060)                                     # fin choisie : point sur l'aile droite, valeur +0.63
TRAIL_N = int(RATE['CHAOS'] * 0.5 * SPAN / 0.005)    # 4 s de parcours au RATE choisi
TRAIL = ATT[-TRAIL_N:]
clamp1 = lambda v: max(-1.0, min(1.0, v))


def chaos_at(u):                                       # u de 0 (il y a 4 s) à 1 (maintenant)
    i = min(len(TRAIL) - 1, int(u * (len(TRAIL) - 1)))
    return clamp1(TRAIL[i][0] / 20.0)


_rng = random.Random(11)
DRAWS = [_rng.uniform(-1, 1) for _ in range(64)]


def rnd_at(name, u):
    t = u * SPAN * RATE[name]
    k, f = int(t), t - int(t)
    if name == 'RANDOM HOLD':
        return DRAWS[k % 64]
    a, b = DRAWS[(k + 20) % 64], DRAWS[(k + 21) % 64]
    return a + (0.5 - 0.5 * math.cos(math.pi * f)) * (b - a)


FS = 4000


def sound(name):
    """Amplitude d'un son d'exemple (WT : nappe ; FM : notes pincées ; GLOBAL : mélange) et son suiveur."""
    n = int(SPAN * FS)
    def wt(t):
        a = 0.0
        for t0, t1 in ((0.25, 2.2), (2.6, 3.6)):
            if t0 <= t < t1:
                a = min(1.0, (t - t0) / 0.3)
            elif t >= t1:
                a = max(a, min(1.0, (t1 - t0) / 0.3) * math.exp(-(t - t1) / 0.15))
        return 0.85 * a
    def fm(t):
        a = 0.0
        for t0 in (0.2, 0.9, 1.6, 2.3, 3.0, 3.45):
            if t >= t0:
                a = max(a, math.exp(-(t - t0) / 0.13))
        return 0.9 * a
    env = {'FOLLOWER WT': wt, 'FOLLOWER FM': fm, 'FOLLOWER GLOBAL': lambda t: 0.62 * wt(t) + 0.55 * fm(t)}[name]
    atk, rel = FOL[name]
    ka, kr = 1.0 - math.exp(-1.0 / (atk * FS)), 1.0 - math.exp(-1.0 / (rel * FS))
    amp, fol, y = [], [], 0.0
    for i in range(n):
        t = i / FS
        a = env(t)
        v = abs(a * math.sin(2 * math.pi * 55 * t))
        y += (ka if v > y else kr) * (v - y)
        amp.append(a); fol.append(y)
    return amp, fol


SOUNDS = {s: sound(s) for s in SUIVEURS}


def path_of(f, x, y, w, h, n=None):
    n = n or int(w)
    p = skia.Path()
    for k in range(n + 1):
        q = (x + k / n * w, y + h / 2 - f(k / n) * h * 0.42)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    return p


def band(c, amp, x, y, w, h, alpha):
    """Le son écouté, en bande symétrique (crêtes par pixel)."""
    n, mid = len(amp), y + h / 2
    top, bot = skia.Path(), []
    for k in range(int(w) + 1):
        i0, i1 = int(k / w * (n - 1)), int(min(n - 1, (k + 1) / w * (n - 1)))
        a = max(amp[i0:i1 + 1])
        q = (x + k, mid - a * h * 0.42)
        top.moveTo(*q) if k == 0 else top.lineTo(*q)
        bot.append((x + k, mid + a * h * 0.42))
    for q in reversed(bot):
        top.lineTo(*q)
    top.close()
    c.drawPath(top, P(color=col('#C9D6DE', 0.16 * alpha / 0.6)))


def follower_path(fol, x, y, w, h):
    n, mid = len(fol), y + h / 2
    p = skia.Path()
    for k in range(int(w) + 1):
        i = int(k / w * (n - 1))
        q = (x + k, mid - fol[i] * h * 0.42 / 0.85)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    return p


# ------------------------------------------------------------------------------------------------ gauche
def thumbs(c, names, x, y, w):
    cw = (w - 10 * (len(names) - 1)) / len(names)
    for i, name in enumerate(names):
        cx = x + i * (cw + 10)
        on, linked = name == SEL, name in LINKED
        g = skia.Path(); g.addRRect(rr(cx, y, cw, 70, 6))
        d2.smoke(c, g, (cx, y, cw, 70))
        if linked or on:
            c.drawRRect(rr(cx, y, cw, 70, 6), P(stroke=1.6 if on else 0.8, color=col(MODC if on else CER, 1 if on else 0.35)))
        if not linked:
            o2.dotted_box(c, cx, y, cw, 70)
        text(c, name, cx + 10, y + 17, TF_B, 10.5, col('#FFFFFF' if on else CER, 1 if on else (0.8 if linked else 0.55)), sp=0.6)
        text(c, ('→ ' + LINKED[name]) if linked else 'AUCUNE LIAISON', cx + cw - 8, y + 16, TF_SB, 7.2,
             col(MODC if linked else CER, 0.95 if linked else 0.55), align='right', sp=0.4)
        a = 1 if on else (0.6 if linked else 0.35)
        colr, sw = (MODC if on else '#9FB3C2'), (1.8 if on else 1.2)
        bx, by, bw, bh = cx + 8, y + 24, cw - 16, 40
        if name in SOUNDS:
            amp, fol = SOUNDS[name]
            band(c, amp, bx, by, bw, bh, a)
            c.drawPath(follower_path(fol, bx, by, bw, bh), P(stroke=sw, color=col(MODC if linked or on else '#9FB3C2', a)))
        else:
            f = chaos_at if name == 'CHAOS' else (lambda u, nm=name: rnd_at(nm, u))
            c.drawPath(path_of(f, bx, by, bw, bh), P(stroke=sw, color=col(colr, a)))


def chaos_view(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, 'CHAOS · PAPILLON DE LORENZ', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, 'plus de RATE : le point va plus vite', x + w - 14, y + 20, TF_SB, 8, col(CER, 0.65), align='right', sp=0.6)
    cx0, top, sx, sz = x + w / 2, y + 46, 11.0, 7.4
    M = lambda px, pz: (cx0 + px * sx, top + (50.0 - pz) * sz)
    p = skia.Path()
    for i, (px, _, pz) in enumerate(ATT):
        q = M(px, pz)
        p.moveTo(*q) if i == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=0.8, color=col('#9FB3C2', 0.26)))
    n = len(TRAIL)
    for i in range(1, n):
        a = (i / n) ** 1.6
        q0, q1 = M(TRAIL[i - 1][0], TRAIL[i - 1][2]), M(TRAIL[i][0], TRAIL[i][2])
        c.drawLine(*q0, *q1, P(stroke=1.0 + 1.8 * a, color=col(MODC, 0.12 + 0.88 * a)))
    px, _, pz = TRAIL[-1]
    q = M(px, pz)
    c.drawCircle(*q, 12, P(color=col(MODC, 0.25)))
    c.drawCircle(*q, 5, P(color=col('#DCEBFF')))
    v = clamp1(px / 20.0)
    sy = y + h - 40
    xl, xr = M(-20, 0)[0], M(20, 0)[0]
    c.drawLine(xl, sy, xr, sy, P(stroke=1.2, color=col(CER, 0.55)))
    for t, lab in ((-1, '−1'), (-0.5, None), (0, '0'), (0.5, None), (1, '+1')):
        tx = M(20 * t, 0)[0]
        c.drawLine(tx, sy - (5 if lab else 3), tx, sy + (5 if lab else 3), P(stroke=1.0, color=col(CER, 0.6)))
        if lab:
            text(c, lab, tx, sy + 18, TF_SB, 8.4, col(CER, 0.7), align='center')
    text(c, 'VALEUR JOUÉE', xl, sy - 12, TF_SB, 8, col(CER, 0.7), sp=0.8)
    mx = M(px, 0)[0]
    g = P(stroke=1.0, color=col(MODC, 0.6)); g.setPathEffect(skia.DashPathEffect.Make([4, 3], 0))
    c.drawLine(q[0], q[1] + 8, mx, sy - 8, g)
    tri = skia.Path(); tri.moveTo(mx, sy - 2); tri.lineTo(mx - 6, sy - 11); tri.lineTo(mx + 6, sy - 11); tri.close()
    c.drawPath(tri, P(color=col(MODC)))
    text(c, f'{v:+.2f}'.replace('-', '−'), mx + 10, sy - 6, TF_B, 9.5, col('#DCEBFF', 0.95))
    text(c, 'trait vif : les 4 dernières secondes ; point : maintenant', x + 12, y + h - 12, TF_SB, 7.8, col(CER, 0.6), sp=0.4)


# ------------------------------------------------------------------------------------------------ droite
def result(c, x, y, w, h):
    o1.mount(c, x, y, w, h)
    text(c, f'{SEL} › DANS LE TEMPS', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    o1.badge(c, x + w - 54, y + 9, 'EFF', False)
    lx = x + 380
    c.drawLine(lx, y + 16.5, lx + 12, y + 16.5, P(stroke=2.0, color=col(MODC)))
    text(c, 'SORTIE DU CHAOS', lx + 16, y + 20, TF_SB, 8, col(MODC, 0.9), sp=0.4)
    ox, oy, gw, gh = x + 16, y + 40, w - 32, h - 62
    mid = oy + gh / 2
    for k in range(5):
        gx = ox + gw * k / 4
        c.drawLine(gx, oy, gx, oy + gh, P(stroke=0.5, color=col('#8FB3C2', 0.12)))
        text(c, ('−4 s', '−3 s', '−2 s', '−1 s', 'maintenant')[k], gx, oy + gh + 14, TF_SB, 7.6, col(CER, 0.55),
             align='center' if 0 < k < 4 else ('left' if k == 0 else 'right'))
    c.drawLine(ox, mid, ox + gw, mid, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    for t, lab in ((1, '+1'), (-1, '−1')):
        text(c, lab, ox + 4, mid - t * gh * 0.45 + (10 if t > 0 else -4), TF_SB, 7.4, col(CER, 0.5))
    p = skia.Path()
    for k in range(int(gw) * 2 + 1):
        u = k / (gw * 2)
        q = (ox + u * gw, mid - chaos_at(u) * gh * 0.45)
        p.moveTo(*q) if k == 0 else p.lineTo(*q)
    c.drawPath(p, P(stroke=6, color=col(MODC, 0.13)))
    c.drawPath(p, P(stroke=2.2, color=col(MODC)))
    ex, ey = ox + gw, mid - chaos_at(1.0) * gh * 0.45
    c.drawCircle(ex, ey, 9, P(color=col(MODC, 0.25)))
    c.drawCircle(ex, ey, 4.5, P(color=col('#DCEBFF')))


def log_norm(v, lo, hi):
    return math.log(v / lo) / math.log(hi / lo)


def main(out):
    surf, c = o1.page_base(2, ['ENVELOPPES', 'LFO', 'HASARD & SUIVEURS'], '1440x900-sound-design-4.png')
    o1.plate(c, 10, 158, 700, 734, 'HASARD & SUIVEURS', 'des mouvements imprévus, ou qui suivent le son')
    text(c, 'HASARD', 46, 214, TF_SB, 8.4, col(GRA, 0.7), sp=1.1)
    thumbs(c, HASARD, 46, 222, 628)
    text(c, 'SUIVEURS · ils écoutent le son', 46, 310, TF_SB, 8.4, col(GRA, 0.7), sp=1.1)
    thumbs(c, SUIVEURS, 46, 318, 628)
    chaos_view(c, 46, 400, 628, 474)
    o1.plate(c, 716, 158, 714, 734, 'MOUVEMENT', 'ce que la source fait dans le temps')
    result(c, 734, 210, 678, 296)
    o1.subcard(c, 730, 518, 686, 172, 'RÉGLAGES · HASARD')
    for k, (name, lab) in enumerate((('RANDOM HOLD', 'HOLD · RATE'), ('RANDOM SMOOTH', 'SMOOTH · RATE'), ('CHAOS', 'CHAOS · RATE'))):
        cx = 730 + 686 * (2 * k + 1) / 6
        if name not in LINKED:
            o2.dotted_box(c, cx - 92, 540, 184, 144)
        o1.moog(c, cx, 594, lab, f'{RATE[name]:.2f} Hz', log_norm(RATE[name], 0.01, 100.0))
    o1.subcard(c, 730, 698, 686, 132, 'RÉGLAGES · SUIVEURS')
    for k, (name, short, l1, l2) in enumerate((('FOLLOWER WT', 'WT', 'le son WT', 'après sa chaîne'),
                                               ('FOLLOWER FM', 'FM', 'le son FM', 'après sa chaîne'),
                                               ('FOLLOWER GLOBAL', 'GLOBAL', 'la sortie, après', 'la chaîne globale'))):
        gx = 744 + k * 226
        linked = name in LINKED
        if not linked:
            o2.dotted_box(c, gx - 6, 728, 220, 96)
        text(c, short, gx, 752, TF_B, 11, col(MODC if linked else GRA, 1 if linked else 0.55), sp=0.6)
        text(c, 'écoute', gx, 770, TF_M, 8.4, col(GRA, 0.6))
        text(c, l1, gx, 783, TF_M, 8.4, col(GRA, 0.6))
        text(c, l2, gx, 796, TF_M, 8.4, col(GRA, 0.6))
        atk, rel = FOL[name]
        d2.nexus(c, gx + 76, 736, 'ATK', f'{atk * 1000:.0f} ms', log_norm(atk, 0.0005, 1.0), MODC)
        d2.nexus(c, gx + 146, 736, 'REL', f'{rel * 1000:.0f} ms', log_norm(rel, 0.005, 5.0), MODC)
    note = lambda t, yy: text(c, t, 730, yy, TF_M, 10, col(GRA, 0.62))
    note('Vignettes : la forme de chaque source et où elle va ; clic pour la choisir.  Tous les réglages sont visibles ensemble.', 842)
    note('Grand cadre, la source choisie : CHAOS, son papillon ; HASARD, ses tirages ; SUIVEUR, le son et sa courbe (ATK, REL).', 856)
    note('Pointillé : sans effet ici (source reliée à rien).', 870)
    text(c, 'Maquette U1 · MODULATION, onglet 3 (nom provisoire) · 1440 × 900 · valeurs d’exemple', 730, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

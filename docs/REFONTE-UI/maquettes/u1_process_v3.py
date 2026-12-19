#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1, retours d'essai du 19 décembre 2026 (problème 4) : maquette de la page
# PROCESS, onglet GLOBAL CHAIN, au remplissage maximal (demande du propriétaire : « les 3 effet activé dans la chaine avec
# les effet qui ont le plus de control/paramètres »).
# Décisions du propriétaire du 19 décembre 2026 : un module = un seul rectangle avec tous ses réglages ; type en menu
# déroulant avec les noms ; panneau SELECTED MODULE supprimé ; module sur OFF replié (non montré ici, tout est actif) ;
# écran d'onde réduit environ de moitié ; tracés des modules plus épais ; place libre laissée aérée.
# Réglages par type : ui/SoundDesignView.cpp, filterParamsFor et destructionParamsFor (lecture seule).
# Exemple : FILTER F4 Modal (17 réglages, le maximum des filtres) ; DESTRUCT 1 D2 Glitch Buffer (11 réglages, le maximum
# des destructions) ; DESTRUCT 2 Y1 Transient Destroyer (10 réglages, 8 boutons). Valeurs d'exemple.
# Usage : u1_process_v3.py <sortie.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
o2 = load('onglet2', 'u1_onglet2.py')
fm1 = load('fm1', 'u1_fm1.py')
p4 = load('process4', 'u1_process4.py')
d2 = o1.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FC, D1C, D2C, CRC = '#5AA9FF', '#F2B33D', '#FF6FA8', '#B095FF'
KW = 68                      # pas des boutons NEXUS


# ------------------------------------------------------------------------------------------------ ondes d'exemple
def base(t):
    return math.sin(2 * math.pi * t) + 0.45 * math.sin(4 * math.pi * t + 0.6) + 0.25 * math.sin(6 * math.pi * t + 1.1)


def norm(f):
    pk = max(abs(f(k / 800)) for k in range(800)) or 1
    return lambda t: f(t) / pk


IN = norm(base)
FLT = norm(lambda t: 0.8 * math.sin(2 * math.pi * t) + 0.5 * math.sin(10 * math.pi * t) * math.exp(-((t % 0.5) * 4)))
GLI = norm(lambda t: FLT((t * 2.0) % 1.0 if (t % 0.25) < 0.17 else t))
TRS = norm(lambda t: math.tanh(2.2 * GLI(t)) * (0.55 + 0.45 * math.exp(-((t % 0.5) * 6))))


# ------------------------------------------------------------------------------------------------ pièces
def card(c, x, y, w, h, acc, title, type_name, counter, extra=None):
    c.drawRRect(rr(x, y, w, h, 8), P(color=col('#E6EAEC')))
    c.drawRRect(rr(x, y, w, h, 8), P(stroke=1.4, color=col(acc)))
    c.drawRRect(rr(x + 10, y + 12, 4, 18, 2), P(color=col(acc)))
    text(c, title, x + 22, y + 27, TF_B, 15, col(GRA), sp=0.4)
    d2.field(c, x + 130, y + 9, 210, 26, type_name, counter, acc)
    text(c, 'TYPE', x + 128, y + 6, TF_SB, 7.5, col(GRA, 0.55), sp=0.8)
    if extra:
        lab, val, cnt, w2 = extra
        text(c, lab, x + 356, y + 6, TF_SB, 7.5, col(GRA, 0.55), sp=0.8)
        d2.field(c, x + 358, y + 9, w2, 26, val, cnt, acc)


def mini(c, x, y, w, h, f, ghost, acc):
    g = skia.Path(); g.addRRect(rr(x, y, w, h, 6))
    d2.smoke(c, g, (x, y, w, h))
    c.drawLine(x + 6, y + h / 2, x + w - 6, y + h / 2, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    fm1.trace(c, ghost, x + 8, y + 6, w - 16, h - 12, 0.42, CER, 1.4, 0.30)
    fm1.trace(c, f, x + 8, y + 6, w - 16, h - 12, 0.42, acc, 2.8, 1)


def sel(c, x, y, label, opts, cur, acc, w=104, step=13):
    o1.CYA = acc
    o1.selector(c, x, y, label, opts, cur, w=w, step=step)


def knobs(c, x, y, items, acc):
    for j, it in enumerate(items):
        lab, val, v = it[:3]
        st = it[3] if len(it) > 3 else 'normal'
        bip = it[4] if len(it) > 4 else False
        d2.nexus(c, x + j * KW, y, lab, val, v, acc, state=st, bipolar=bip)
        if st == 'inactive':
            o2.dotted_box(c, x + j * KW - 2, y - 2, 68, 78)


def group_label(c, x, y, t):
    text(c, t, x, y, TF_SB, 8, col(GRA, 0.5), sp=1.0)


def down_arrow(c, x, y0, y1):
    c.drawLine(x, y0, x, y1 - 6, P(stroke=1.6, color=col(GRA, 0.55)))
    fm1.arrow_head(c, (x, y1 - 10), (x, y1), col(GRA, 0.65), 7)


def button(c, x, y, w, h, t):
    c.drawRRect(rr(x, y, w, h, 4), P(shader=o1.lin(0, y, 0, y + h, [col('#F7F8F9'), col('#DDE2E6')])))
    c.drawRRect(rr(x, y, w, h, 4), P(stroke=0.9, color=col('#A5ACB3')))
    text(c, t, x + w / 2, y + h / 2 + 4, TF_SB, 10, col(GRA), align='center', sp=0.6)


# ------------------------------------------------------------------------------------------------ colonne des modules
def chain(c, x, y, w):
    cx = x + w / 2
    p4.pill = None
    pill = lambda px, py, pw, t, colr: (c.drawRRect(rr(px, py, pw, 22, 11), P(color=col('#2F434D'))),
                                        c.drawRRect(rr(px, py, pw, 22, 11), P(stroke=1.1, color=col(colr))),
                                        text(c, t, px + pw / 2, py + 15, TF_SB, 8.8, col('#FFFFFF'), align='center', sp=0.8))
    pill(cx - 130, y, 260, 'INPUT · CROSS AUDIO OUTPUT', CRC)
    down_arrow(c, cx, y + 24, y + 38)

    # FILTER · F4 Modal (17 réglages)
    fy = y + 40
    card(c, x, fy, w, 222, FC, 'FILTER', 'Modal', '4 / 4', ('MODEL', 'Metal', '2 / 4', 150))
    knobs(c, x + 18, fy + 58, [('CUTOFF', '1.20 kHz', 0.58), ('KEY', '0.50', 0.5), ('MODES', '12', 0.4), ('DECAY', '1.8 s', 0.55),
                               ('DAMP', '0.30', 0.3), ('BRIGHT', '0.65', 0.65), ('INHARM', '0.20', 0.2)], FC)
    sel(c, x + 18 + 7 * KW + 6, fy + 52, 'FREEZE', ['OFF', 'ON'], 0, FC, w=92)
    c.drawLine(x + 16, fy + 140, x + w - 160, fy + 140, P(stroke=1, color=col(GRA, 0.14)))
    sel(c, x + 14, fy + 148, 'POS', ['PRE', 'POST'], 0, FC, w=86)
    sel(c, x + 100, fy + 148, 'STEREO', ['LINKED', 'DUAL MONO'], 0, FC, w=118)
    sel(c, x + 222, fy + 148, 'EXC', ['OFF', 'NOTE', 'MANUAL'], 1, FC, w=104)
    knobs(c, x + 334, fy + 152, [('EXC LVL', '0.50', 0.5), ('SPREAD', '0.20', 0.2), ('MIX', '1.00', 1.0), ('OUT', '0.0 dB', 0.5, 'normal', True)], FC)
    sel(c, x + 334 + 4 * KW + 4, fy + 148, 'ARM', ['OFF', 'ON'], 0, FC, w=80)
    mini(c, x + w - 146, fy + 50, 132, 160, FLT, IN, FC)
    down_arrow(c, cx, fy + 224, fy + 238)

    # DESTRUCT 1 · D2 Glitch Buffer (11 réglages)
    dy = fy + 240
    card(c, x, dy, w, 138, D1C, 'DESTRUCT 1', 'Glitch Buffer', '6 / 8', ('FB MODE', 'Regenerative', '2 / 2', 150))
    knobs(c, x + 18, dy + 54, [('SIZE', '120 ms', 0.4), ('PLAYBACK', '× 1.00', 0.5, 'normal', True), ('REPEAT', '0.60', 0.6),
                               ('POSITION', '0.25', 0.25), ('FEEDBACK', '0.40', 0.4), ('XFADE', '0.15', 0.15)], D1C)
    sel(c, x + 18 + 6 * KW + 4, dy + 48, 'FREEZE', ['OFF', 'ON'], 0, D1C, w=86)
    c.drawLine(x + 18 + 6 * KW + 92, dy + 52, x + 18 + 6 * KW + 92, dy + 128, P(stroke=1, color=col(GRA, 0.18)))
    knobs(c, x + 18 + 6 * KW + 98, dy + 54, [('MIX', '0.70', 0.7), ('OUT', '0.0 dB', 0.5, 'normal', True)], D1C)
    sel(c, x + 18 + 8 * KW + 100, dy + 48, 'ARM', ['OFF', 'ON'], 0, D1C, w=80)
    mini(c, x + w - 146, dy + 44, 132, 84, GLI, FLT, D1C)
    down_arrow(c, cx, dy + 140, dy + 154)

    # DESTRUCT 2 · Y1 Transient Destroyer (10 réglages)
    ey = dy + 156
    card(c, x, ey, w, 138, D2C, 'DESTRUCT 2', 'Transient Destroyer', '3 / 8')
    knobs(c, x + 18, ey + 54, [('THRESH', '-18 dB', 0.4), ('RATIO', '4.0', 0.45), ('ATTACK', '5 ms', 0.2), ('RELEASE', '80 ms', 0.35),
                               ('KNEE', '0.30', 0.3), ('GATE', '0.10', 0.1), ('TRANSIENT', '+0.40', 0.7, 'normal', True), ('MAKEUP', '+3 dB', 0.55)], D2C)
    c.drawLine(x + 18 + 8 * KW + 2, ey + 52, x + 18 + 8 * KW + 2, ey + 128, P(stroke=1, color=col(GRA, 0.18)))
    knobs(c, x + 18 + 8 * KW + 8, ey + 54, [('MIX', '1.00', 1.0), ('OUT', '-1.5 dB', 0.45, 'normal', True)], D2C)
    mini(c, x + w - 146, ey + 44, 132, 84, TRS, GLI, D2C)
    down_arrow(c, cx, ey + 140, ey + 154)
    pill(cx - 90, ey + 156, 180, 'TO THE OUTPUT', '#7FA9E8')


# ------------------------------------------------------------------------------------------------ colonne de droite
def output(c, x, y, w):
    h = 150                                       # environ la moitié de l'écran actuel (296 px)
    o1.mount(c, x, y, w, h)
    text(c, 'GLOBAL › OUTPUT', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    for i, (t, on) in enumerate((('WAVE', True), ('HARMONICS', False), ('3D', False))):
        bx = x + w - 236 + i * 78
        c.drawRRect(rr(bx, y + 8, 72, 17, 3), P(color=col(FC, 0.20) if on else col('#000000', 0)))
        c.drawRRect(rr(bx, y + 8, 72, 17, 3), P(stroke=0.9, color=col(FC if on else CER, 0.9 if on else 0.6)))
        text(c, t, bx + 36, y + 20, TF_SB, 8, col('#FFFFFF' if on else CER, 0.95 if on else 0.75), align='center', sp=0.6)
    for i, (t, cc) in enumerate((('INPUT', CER), ('FILTER', FC), ('DESTRUCT 1', D1C), ('DESTRUCT 2', D2C))):
        text(c, t, x + 12 + i * 96, y + 40, TF_SB, 8, col(cc), sp=0.8)
    c.drawLine(x + 8, y + 96, x + w - 8, y + 96, P(stroke=0.6, color=col('#8FB3C2', 0.25)))
    fm1.trace(c, IN, x + 10, y + 48, w - 20, h - 58, 0.44, CER, 2.0, 0.45)
    fm1.trace(c, FLT, x + 10, y + 48, w - 20, h - 58, 0.44, FC, 3.0, 0.9)
    fm1.trace(c, GLI, x + 10, y + 48, w - 20, h - 58, 0.44, D1C, 3.0, 0.9)
    fm1.trace(c, TRS, x + 10, y + 48, w - 20, h - 58, 0.44, D2C, 3.2, 1)


def actions(c, x, y, w):
    o1.subcard(c, x, y, w, 158, 'OUTPUT & ACTIONS')
    sel(c, x + 10, y + 34, 'LIMITER', ['OFF', 'ON'], 1, '#7FA9E8', w=96)
    d2.nexus(c, x + 112, y + 40, 'CEILING', '-0.3 dB', 0.9, '#7FA9E8')
    button(c, x + w - 168, y + 40, 156, 30, 'EXCITE')
    button(c, x + w - 168, y + 82, 156, 30, 'CAPTURE')
    text(c, 'EXCITE : filter in MANUAL excitation', x + 12, y + 136, TF_M, 8.6, col(GRA, 0.6))
    text(c, 'CAPTURE keeps a copy of D2 / S2 · saved with the preset', x + 12, y + 150, TF_M, 8.6, col(GRA, 0.6))


def main(out):
    surf, c = o1.page_base(-1, ['', '', ''], '1440x900-sound-design-3.png')
    p4.tabs4(c, ['WT CHAIN', 'FM CHAIN', 'GLOBAL CHAIN', 'FULL CHAIN'], 2)
    o1.plate(c, 10, 158, 946, 734, 'GLOBAL CHAIN', 'after CROSS AUDIO, up to the output')
    chain(c, 24, 206, 918)
    o1.plate(c, 962, 158, 468, 734, 'OUTPUT', 'what leaves the global chain')
    output(c, 976, 210, 440)
    actions(c, 972, 374, 448)
    note = lambda t, yy: text(c, t, 976, yy, TF_M, 9.4, col(GRA, 0.6))
    note('Each module holds all its settings in one rectangle.', 556)
    note('A module set to Off folds into a single line.', 572)
    note('Colours: FILTER sky, DESTRUCT 1 amber, DESTRUCT 2 pink.', 588)
    note('Dotted: no effect here.', 604)
    text(c, 'Maquette U1 · PROCESS V3 · retours d’essai du 19 décembre · remplissage maximal · valeurs d’exemple',
         976, 884, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

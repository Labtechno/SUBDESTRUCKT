#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : modules les plus fournis de PROCESS, à l'échelle réelle des maquettes
# validées (module 668 × 160, carte du module choisi 686 × 212). Demande du propriétaire du 18 décembre 2026 (« Oui,
# dessinez-les (Recommandé) »). Réglages, ordre, plages et valeurs par défaut : source/core/ParamTable.inc et
# ui/SoundDesignView.cpp (filterParamsFor, destructionParamsFor), lecture seule.
# Règle validée par le propriétaire le 18 décembre 2026 vers 8 h 23 (« Oui, valider ») : les réglages du type se rangent dans le module, dans l'ordre du produit, au pas des
# maquettes validées ; ceux qui ne tiennent pas vont à droite, dans la carte du module choisi, dans un cadre « SUITE ».
# Pour faire place à ce cadre, les réglages communs du filtre se resserrent à gauche de la carte (ARM passe en bas).
# Usage : u1_process_fournis.py <sortie-filtres.png> <sortie-destructions.png>
import importlib.util, math, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


pr1 = load('process1', 'u1_process1.py')
o1, o2, fm1, d2 = pr1.o1, pr1.o2, pr1.fm1, pr1.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FC, D1C, D2C, WTC = pr1.FC, pr1.D1C, pr1.D2C, pr1.WTC
FTYPES = pr1.FTYPES
W, S = 1440, 2.0
SX, CX = 26, 730                 # abscisses réelles du module (panneau gauche) et de la carte (panneau droit)


def normalised(f):
    pk = max(abs(f(k / 800)) for k in range(800)) or 1
    return lambda t: f(t) / pk


# ondes d'exemple (illustration seulement)
IN, FLT, N1 = pr1.IN, pr1.FLT, pr1.N1
W_F3 = normalised(lambda t: math.tanh(2.4 * FLT(t)))
W_F4 = normalised(lambda t: 0.62 * math.sin(2 * math.pi * 3 * t) * math.exp(-1.6 * (t % 1)) + 0.38 * math.sin(2 * math.pi * 7.1 * t) * math.exp(-2.6 * (t % 1)))
W_Y1 = normalised(lambda t: math.copysign(abs(N1(t)) ** 0.45, N1(t)))
W_S1 = normalised(lambda t: FLT(t) * math.sin(2 * math.pi * 6 * t))
W_N2 = normalised(lambda t: math.sin(math.pi * (0.9 * FLT(t) + 0.5 * FLT(t - 0.07))))
W_D2 = normalised(lambda t: N1(math.floor(t * 2) / 2 + ((t - math.floor(t * 2) / 2) % 0.125)))   # bégaiement : un grain répété
W_Y2 = normalised(lambda t: FLT(t) * (0.35 + 0.65 * abs(math.sin(math.pi * t))))
W_S2 = normalised(lambda t: 0.6 * math.sin(2 * math.pi * t) + 0.3 * math.sin(6 * math.pi * t + 0.8) + 0.18 * math.sin(10 * math.pi * t + 2.1))


def sel(c, x, y, label, opts, cur, acc, w, step=15):
    o1.CYA = acc
    o1.selector(c, x, y, label, opts, cur, w=w, step=step)
    o1.CYA = WTC


def knobs(c, x, y, items, acc, pitch):
    for j, it in enumerate(items):
        lab, val, v = it[:3]
        d2.nexus(c, x + j * pitch, y, lab, val, v, acc, bipolar=len(it) > 3 and it[3])


def suite(c, x, y, w, h, title, acc):
    """Cadre « SUITE » : réglages du type qui ne tiennent pas dans le module."""
    c.drawRRect(rr(x, y, w, h, 6), P(color=col('#DCE2E6')))
    c.drawRRect(rr(x, y, w, h, 6), P(stroke=1, color=col('#B9C1C7')))
    c.drawRRect(rr(x + 8, y + 8, 3.5, 13, 1.7), P(color=col(acc)))
    text(c, f'SUITE · {title}', x + 17, y + 19, TF_B, 10, col(GRA), sp=0.4)


# ------------------------------------------------------------------------------------------------ FILTER
def filter_station(c, y, tindex, typename, wave):
    x = SX
    pr1.station(c, x, y, 668, 160, True, sel=True, acc=FC)
    text(c, 'FILTER', x + 22, y + 27, TF_B, 15, col(GRA), sp=0.4)
    text(c, f'{typename}  ·  PRE', x + 92, y + 27, TF_M, 10.5, col(GRA, 0.65))
    text(c, 'CHOISI', x + 652, y + 25, TF_SB, 8, col('#2F7FD8'), align='right', sp=1.2)
    sel(c, x + 14, y + 38, 'TYPE', FTYPES, tindex, FC, 150, step=13)
    pr1.mini_screen(c, x + 532, y + 44, 120, 100, wave, IN, acc=FC)
    return x


def filter_card(c, y, suite_title=None):
    """Carte du module choisi, filtre : réglages communs resserrés à gauche, cadre SUITE à droite."""
    x = CX
    o1.subcard(c, x, y, 686, 212, 'MODULE CHOISI · FILTER')
    c.drawRRect(rr(x + 2, y + 3, 4, 18, 2), P(color=col(FC)))
    text(c, 'EXC LVL : seulement si EXC n’est pas sur OFF', x + 672, y + 18, TF_M, 8.6, col(GRA, 0.6), align='right')
    sel(c, x + 12, y + 30, 'POS', ['PRE', 'POST'], 0, FC, 100)
    sel(c, x + 116, y + 30, 'STEREO', ['LINKED', 'DUAL MONO'], 0, FC, 130)
    sel(c, x + 250, y + 30, 'EXC', ['OFF', 'NOTE', 'MANUAL'], 0, FC, 116)
    knobs(c, x + 18, y + 124, (('SPREAD', '0.00', 0.0), ('MIX', '1.00', 1.0), ('OUT', '0.0 dB', 0.5, True)), FC, 66)
    d2.nexus(c, x + 216, y + 124, 'EXC LVL', '', 0.5, FC, state='inactive')
    o2.dotted_box(c, x + 214, y + 122, 68, 78)
    sel(c, x + 286, y + 116, 'ARM', ['OFF', 'ON'], 0, FC, 88)
    if suite_title:
        suite(c, x + 382, y + 36, 294, 168, suite_title, FC)
    return x + 382, y + 36


def page_filters(out):
    H = 664
    surf = skia.Surface(int(W * S), int(H * S)); c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    text(c, 'PROCESS · FILTRES LES PLUS FOURNIS', 26, 40, TF_B, 18, col(GRA), sp=0.4)
    text(c, 'À l’échelle réelle.  Règle proposée : les réglages du type se rangent dans le module, dans l’ordre du produit ; ceux qui ne tiennent pas vont à droite, dans « SUITE ».',
         26, 62, TF_M, 10.5, col(GRA, 0.7))
    text(c, 'Pour faire place à « SUITE », les réglages communs du filtre se resserrent à gauche de la carte (ARM passe en bas) : petite retouche de la carte validée.',
         26, 78, TF_M, 10.5, col(GRA, 0.7))
    # F3 Nonlinear : F3 MODE, CUTOFF, RES, KEY | DRIVE, BIAS, CHAR
    y = 128
    text(c, 'F3 NONLINEAR · 7 réglages : 4 dans le module, 3 dans SUITE', 26, y - 12, TF_SB, 10.5, col(GRA), sp=0.4)
    x = filter_station(c, y + 26, 3, 'F3 Nonlinear', W_F3)
    sel(c, x + 186, y + 26 + 62, 'F3 MODE', ['LP', 'BP', 'HP'], 0, FC, 84)
    knobs(c, x + 272, y + 26 + 74, (('CUTOFF', '1.00 kHz', 0.57), ('RES', '0.20', 0.2), ('KEY', '0.00', 0.0)), FC, 66)
    bx, by = filter_card(c, y, 'F3 NONLINEAR')
    knobs(c, bx + 12, by + 88, (('DRIVE', '0.0 dB', 0.0), ('BIAS', '0.00', 0.5, True), ('CHAR', '0.50', 0.5)), FC, 70)
    # F4 Modal : CUTOFF, KEY, MODAL, MODES | DECAY, DAMP, BRIGHT, INHARM, FREEZE
    y = 392
    text(c, 'F4 MODAL · 9 réglages : 4 dans le module, 5 dans SUITE', 26, y - 12, TF_SB, 10.5, col(GRA), sp=0.4)
    x = filter_station(c, y + 26, 4, 'F4 Modal', W_F4)
    knobs(c, x + 196, y + 26 + 74, (('CUTOFF', '1.00 kHz', 0.57), ('KEY', '0.00', 0.0)), FC, 66)
    sel(c, x + 328, y + 26 + 46, 'MODAL', ['HARMONIC', 'METAL', 'MEMBRANE', 'INHARMONIC'], 0, FC, 128)
    knobs(c, x + 458, y + 26 + 74, (('MODES', '8', 0.47),), FC, 66)
    bx, by = filter_card(c, y, 'F4 MODAL')
    sel(c, bx + 178, by + 14, 'FREEZE', ['OFF', 'ON'], 0, FC, 100)
    knobs(c, bx + 12, by + 88, (('DECAY', '1.00 s', 0.6), ('DAMP', '0.30', 0.3), ('BRIGHT', '0.50', 0.5), ('INHARM', '0.00', 0.0)), FC, 70)
    text(c, 'F1 et F2 : rien dans SUITE, comme sur la maquette validée.  Valeurs par défaut du produit.  Les réglages gardent leur ordre, leurs noms et leurs plages.',
         26, H - 22, TF_M, 10, col(GRA, 0.62))
    surf.makeImageSnapshot().save(out, skia.kPNG)


# ------------------------------------------------------------------------------------------------ DESTRUCT
def destruct_station(c, x, y, slot, acc, typename, counter, wave, ghost, chosen=True):
    pr1.station(c, x, y, 668, 160, True, sel=chosen, acc=acc)
    text(c, slot, x + 22, y + 27, TF_B, 15, col(GRA), sp=0.4)
    d2.field(c, x + 130, y + 10, 290, 26, typename, counter, acc)
    if chosen:
        text(c, 'CHOISI', x + 652, y + 25, TF_SB, 8, col('#B9861F' if acc == D1C else '#D8487F'), align='right', sp=1.2)
    pr1.mini_screen(c, x + 532, y + 44, 120, 100, wave, ghost, acc=acc)


def destruct_card(c, y, slot, acc, arm, suite_title=None):
    x = CX
    o1.subcard(c, x, y, 686, 212, f'MODULE CHOISI · {slot}')
    c.drawRRect(rr(x + 2, y + 3, 4, 18, 2), P(color=col(acc)))
    knobs(c, x + 30, y + 72, (('MIX', '1.00', 1.0), ('OUT', '0.0 dB', 0.5, True)), acc, 84)
    if arm:
        sel(c, x + 210, y + 58, 'ARM', ['OFF', 'ON'], 0, acc, 100)
        text(c, 'ARM : états autonomes possibles pour ce type.', x + 30, y + 190, TF_M, 9, col(GRA, 0.62))
    if suite_title:
        suite(c, x + 382, y + 36, 294, 168, suite_title, acc)
    return x + 382, y + 36


def page_destructs(out):
    H = 1376
    surf = skia.Surface(int(W * S), int(H * S)); c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    text(c, 'PROCESS · DESTRUCTIONS LES PLUS FOURNIES', 26, 40, TF_B, 18, col(GRA), sp=0.4)
    text(c, 'À l’échelle réelle.  Même règle : dans le module tant que ça tient, au pas des maquettes validées ; la suite à droite, dans « SUITE », avec MIX, OUT et ARM.',
         26, 62, TF_M, 10.5, col(GRA, 0.7))
    rows = [128, 392, 656, 920]
    lab = lambda t, y: text(c, t, 26, y - 12, TF_SB, 10.5, col(GRA), sp=0.4)
    # Y1 Transient Destroyer : 8 boutons
    y = rows[0]
    lab('Y1 TRANSIENT DESTROYER · 8 réglages : 7 dans le module, 1 dans SUITE', y)
    destruct_station(c, SX, y + 26, 'DESTRUCT 1', D1C, 'Y1 Transient Destroyer', '3 / 8', W_Y1, N1)
    knobs(c, SX + 22, y + 96, (('THRESH', '-20.0 dB', 0.67), ('RATIO', '4.0 : 1', 0.16), ('ATTACK', '5.0 ms', 0.3), ('RELEASE', '100 ms', 0.45),
                               ('KNEE', '6.0 dB', 0.25), ('GATE', '-90 dB', 0.0), ('TRANS.', '0.00', 0.5, True)), D1C, 72)
    bx, by = destruct_card(c, y, 'DESTRUCT 1', D1C, False, 'Y1 TRANSIENT DESTROYER')
    knobs(c, bx + 12, by + 60, (('MAKEUP', '0.0 dB', 0.0),), D1C, 70)
    # D2 Glitch Buffer : 6 boutons, FREEZE, FB MODE
    y = rows[1]
    lab('D2 GLITCH BUFFER · 8 réglages : 6 dans le module, 2 dans SUITE', y)
    destruct_station(c, SX, y + 26, 'DESTRUCT 2', D2C, 'D2 Glitch Buffer', '6 / 8', W_D2, N1)
    knobs(c, SX + 22, y + 96, (('SIZE', '250 ms', 0.45), ('SPEED', '× 1.00', 0.625, True), ('REPEAT', '0.50', 0.5), ('POS', '0.00', 0.0),
                               ('FB', '0.00', 0.0), ('XFADE', '5.0 ms', 0.1)), D2C, 72)
    bx, by = destruct_card(c, y, 'DESTRUCT 2', D2C, True, 'D2 GLITCH BUFFER')
    sel(c, bx + 12, by + 50, 'FREEZE', ['OFF', 'ON'], 0, D2C, 100)
    sel(c, bx + 124, by + 50, 'FB MODE', ['LEGACY', 'REGENERATIVE'], 1, D2C, 150)
    # Y2 Envelope Shaper : 6 boutons, DETECT
    y = rows[2]
    lab('Y2 ENVELOPE SHAPER · 7 réglages : 6 dans le module, 1 dans SUITE', y)
    destruct_station(c, SX, y + 26, 'DESTRUCT 1', D1C, 'Y2 Envelope Shaper', '7 / 8', W_Y2, FLT)
    knobs(c, SX + 22, y + 96, (('ATTACK', '5.0 ms', 0.2), ('RELEASE', '200 ms', 0.4), ('SENS', '0.50', 0.5), ('CURVE', '0.00', 0.5, True),
                               ('DEPTH', '+0.50', 0.75, True), ('HOLD', '0 ms', 0.0)), D1C, 72)
    bx, by = destruct_card(c, y, 'DESTRUCT 1', D1C, False, 'Y2 ENVELOPE SHAPER')
    sel(c, bx + 12, by + 50, 'DETECT', ['PEAK', 'RMS'], 0, D1C, 100)
    # S2 Spectral Freeze : FFT, FREEZE, 5 boutons
    y = rows[3]
    lab('S2 SPECTRAL FREEZE · 7 réglages : 6 dans le module, 1 dans SUITE (corrige l’exemple de CHAÎNE GLOBALE, qui n’en montrait que 4)', y)
    destruct_station(c, SX, y + 26, 'DESTRUCT 2', D2C, 'S2 Spectral Freeze', '8 / 8', W_S2, FLT)
    sel(c, SX + 14, y + 26 + 56, 'FFT', ['512', '1024', '2048', '4096'], 2, D2C, 96)
    sel(c, SX + 116, y + 26 + 62, 'FREEZE', ['OFF', 'ON'], 1, D2C, 100)
    knobs(c, SX + 236, y + 96, (('DECAY', '0.50', 0.5), ('BLUR', '0.00', 0.0)), D2C, 68)
    d2.nexus(c, SX + 372, y + 96, 'TILT', '0.0 dB/oct', 0.5, D2C, bipolar=True, w=76)   # valeur longue : cellule élargie
    d2.nexus(c, SX + 452, y + 96, 'DRIFT', '0.00', 0.0, D2C)
    bx, by = destruct_card(c, y, 'DESTRUCT 2', D2C, True, 'S2 SPECTRAL FREEZE')
    knobs(c, bx + 12, by + 60, (('SHIFT', '0 st', 0.5, True),), D2C, 70)
    # S1 et N2 : tout tient dans le module
    y = 1184
    text(c, 'S1 RING/FREQUENCY SHIFTER · 6 réglages : tout tient dans le module', 26, y - 12, TF_SB, 10.5, col(GRA), sp=0.4)
    destruct_station(c, SX, y, 'DESTRUCT 1', D1C, 'S1 Ring/Frequency Shifter', '4 / 8', W_S1, FLT, chosen=False)
    sel(c, SX + 14, y + 62, 'MODE', ['RING', 'SHIFT'], 0, D1C, 96)
    knobs(c, SX + 110, y + 70, (('FREQ', '100 Hz', 0.6), ('SHIFT', '0 Hz', 0.5, True)), D1C, 68)
    sel(c, SX + 246, y + 56, 'CARRIER', ['SINE', 'TRIANGLE', 'SQUARE'], 0, D1C, 116)
    d2.nexus(c, SX + 368, y + 70, 'PHASE', '0.000 cyc', 0.0, D1C, w=76)      # valeurs longues : cellule élargie
    d2.nexus(c, SX + 448, y + 70, 'STEREO', '0.000 cyc', 0.0, D1C, w=76)
    x2 = 746
    text(c, 'N2 FEEDBACK WAVESHAPER · 6 réglages : tout tient dans le module', x2, y - 12, TF_SB, 10.5, col(GRA), sp=0.4)
    destruct_station(c, x2, y, 'DESTRUCT 2', D2C, 'N2 Feedback Waveshaper', '5 / 8', W_N2, FLT, chosen=False)
    knobs(c, x2 + 22, y + 70, (('FB', '0.50', 0.5), ('DELAY', '5.0 ms', 0.3), ('DAMP', '0.30', 0.3), ('BIAS', '0.00', 0.5, True), ('RES', '0.30', 0.3)), D2C, 72)
    sel(c, x2 + 388, y + 62, 'SELF OSC', ['OFF', 'ON'], 0, D2C, 100)
    text(c, 'N1 et D1 : déjà sur la maquette validée de CHAÎNE WT.  Valeurs par défaut du produit.  Les réglages gardent leur ordre, leurs noms et leurs plages.',
         26, H - 22, TF_M, 10, col(GRA, 0.62))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    page_filters(sys.argv[1])
    page_destructs(sys.argv[2])

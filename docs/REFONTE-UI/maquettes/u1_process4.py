#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : maquette V1 du 4e onglet de PROCESS, SIGNAL FLOW (vue d'ensemble du
# chemin du son), 1440 x 900. Choix du propriétaire du 18 décembre 2026 (« B », 4e onglet dans PROCESS, pages validées
# inchangées). Contenu repris du SIGNAL FLOW actuel (ui/FlowPanel.cpp, ui/FlowReader.cpp, ui/SoundDesignV2.cpp, lecture
# seule) : voix et AMP, WT et FM en parallèle, BALANCE, chaînes WT et FM, CROSS AUDIO et son mode, chaîne GLOBAL, gain de
# sortie, limiteur, crête de sortie avec HOLD et indicateurs, transport, autonomie, latence annoncée à l'hôte ; clic sur
# un module : liste de son type (raccourci actuel). Exemples repris des maquettes validées : chaîne WT (F1 Multimode, N1,
# D1 Crusher), chaîne FM (F2 Comb, Off, Off), CROSS AUDIO RING 0.70, chaîne globale (Off, Off, S2 Spectral Freeze),
# LIMITER ON -0.3 dB. Barre sous un module : réglage effectif publié (comme aujourd'hui), pas un niveau sonore.
# Usage : u1_process4.py <sortie.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
o2 = load('onglet2', 'u1_onglet2.py')
fm1 = load('fm1', 'u1_fm1.py')
d2 = o1.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA, VIO = o1.CER, o1.GRA, o1.VIO
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
WTC, FMC, CRC = '#00D9CF', '#F2A05E', '#B095FF'
FC, D1C, D2C = '#5AA9FF', '#F2B33D', '#FF6FA8'
DARK = '#2F434D'
WIRE = col(GRA, 0.55)


# ------------------------------------------------------------------------------------------------ onglets à quatre places
def tabs4(c, names, active):
    slot = skia.Path(); slot.addRRect(rr(10, 121, 1420, 30, 5))
    c.drawPath(slot, P(color=col('#CDD4D9')))
    d2.inset(c, slot, 0.30, 1.6, 1.2)
    seg = 1420 / len(names)
    for i, n in enumerate(names):
        sx = 10 + i * seg
        if i == active:
            c.drawRRect(rr(sx + 3, 123, seg - 6, 26, 4), P(color=col(o1.SM)))
            c.drawRRect(rr(sx + 14, 145, seg - 28, 2.5, 1.2), P(color=col(VIO)))
            text(c, n, sx + seg / 2, 141, TF_B, 12, col('#FFFFFF'), align='center', sp=0.6)
        else:
            text(c, n, sx + seg / 2, 141, TF_SB, 12, col(GRA, 0.8), align='center', sp=0.6)
    for i in range(1, len(names)):          # repère du nouvel onglet : fin trait entre la 3e et la 4e place
        if i == len(names) - 1:
            c.drawLine(10 + i * seg, 127, 10 + i * seg, 145, P(stroke=1.0, color=col(GRA, 0.35)))


# ------------------------------------------------------------------------------------------------ pièces
def card(c, x, y, w, h, acc, title, lines, lit=True):
    if lit:
        c.drawRRect(rr(x, y, w, h, 8), P(color=col('#E6EAEC')))
        c.drawRRect(rr(x, y, w, h, 8), P(stroke=1.4, color=col(acc)))
        c.drawRRect(rr(x + 9, y + 11, 4, 16, 2), P(color=col(acc)))
        tc = col(GRA)
    else:
        o2.dotted_box(c, x, y, w, h)
        tc = col(GRA, 0.55)
    text(c, title, x + 21, y + 24, TF_B, 12, tc, sp=0.5)
    for k, (t, size, font, a) in enumerate(lines):
        text(c, t, x + 21, y + 46 + k * 19, font, size, col(GRA, a if lit else min(a, 0.55)))


def module(c, x, y, slot, acc, kind, eff=None):
    """Module d'une chaîne : nom de l'emplacement, type ; OFF en pointillé ; barre = réglage effectif publié."""
    w, h = 150, 78
    lit = kind != 'Off'
    card(c, x, y, w, h, acc, slot, [(kind if lit else 'OFF', 10.5, TF_SB, 0.85)] +
         ([] if lit else [('le son le traverse', 9, TF_M, 0.6)]), lit)
    if lit:
        c.drawRRect(rr(x + 21, y + h - 14, w - 42, 4, 2), P(color=col('#C9D1D7')))
        c.drawRRect(rr(x + 21, y + h - 14, (w - 42) * eff, 4, 2), P(color=col(acc)))
    # repère du raccourci : un clic ouvre la liste du type
    c.drawPath(chevron(x + w - 20, y + 18), P(stroke=1.3, color=col(GRA, 0.55 if lit else 0.4)))
    return x + w


def chevron(x, y):
    p = skia.Path(); p.moveTo(x - 4, y - 2); p.lineTo(x, y + 2); p.lineTo(x + 4, y - 2)
    return p


def wire(c, pts, colr=None):
    p = skia.Path(); p.moveTo(*pts[0])
    for q in pts[1:]:
        p.lineTo(*q)
    c.drawPath(p, P(stroke=1.8, color=colr or WIRE))
    fm1.arrow_head(c, pts[-2], pts[-1], colr or WIRE, 8)


def chain_row(c, x, yc, title, acc, order, mods):
    text(c, title, x, yc - 52, TF_B, 11.5, col(acc if acc != '#FFFFFF' else GRA), sp=0.6)
    pillx = x + skia.Font(TF_B, 11.5).measureText(title) * 1.07 + 12
    c.drawRRect(rr(pillx, yc - 64, 40, 17, 8), P(color=col(DARK)))
    text(c, order, pillx + 20, yc - 52, TF_SB, 8.6, col('#FFFFFF'), align='center', sp=0.6)
    text(c, 'ouvrir l’onglet ›', x + 494, yc - 52, TF_SB, 9.5, col(GRA, 0.7), align='right', sp=0.3)
    px = None
    for k, (slot, kind, eff) in enumerate(mods):
        mx = x + k * 172
        acc_k = (FC, D1C, D2C)[('FILTER', 'DESTRUCT 1', 'DESTRUCT 2').index(slot)]
        if px is not None:
            wire(c, [(px + 3, yc), (mx - 3, yc)])
        px = module(c, mx, yc - 39, slot, acc_k, kind, eff)
    return x, px


# ------------------------------------------------------------------------------------------------ page
def main(out):
    surf, c = o1.page_base(-1, ['', '', ''], '1440x900-sound-design-3.png')
    tabs4(c, ['CHAÎNE WT', 'CHAÎNE FM', 'CHAÎNE GLOBALE', 'SIGNAL FLOW'], 3)
    o1.plate(c, 10, 158, 1420, 734, 'SIGNAL FLOW', 'le chemin complet du son, de la note à la sortie, dans l’ordre réel')

    # ---- 1 · de la note à CROSS AUDIO
    text(c, '1 · DE LA NOTE À CROSS AUDIO', 34, 218, TF_SB, 10, col(GRA, 0.75), sp=1.0)
    yW, yF = 300, 452
    card(c, 34, 330, 132, 96, '#7FA9E8', 'VOIX', [('note  C2', 11, TF_SB, 0.9), ('AMP : volume', 9.2, TF_M, 0.7),
                                                 ('des deux moteurs', 9.2, TF_M, 0.7)])
    wire(c, [(166, 378), (182, 378), (182, yW), (204, yW)], col(WTC, 0.8))
    wire(c, [(166, 378), (182, 378), (182, yF), (204, yF)], col(FMC, 0.8))
    card(c, 206, yW - 39, 140, 78, WTC, 'WAVETABLE', [('Metal Spectra', 10.5, TF_SB, 0.85)])
    card(c, 206, yF - 39, 140, 78, FMC, 'FM', [('réseau 4 OP', 10.5, TF_SB, 0.85)])
    # BALANCE : une seule commande, sur les deux voies, après AMP
    c.drawRRect(rr(372, 246, 104, 262, 10), P(color=col('#E6EAEC')))
    c.drawRRect(rr(372, 246, 104, 262, 10), P(stroke=1.4, color=col(GRA, 0.6)))
    text(c, 'BALANCE', 424, 372, TF_B, 11.5, col(GRA), align='center', sp=0.5)
    text(c, '0.60', 424, 392, TF_SB, 12, col(GRA, 0.85), align='center')
    text(c, 'après AMP', 424, 410, TF_M, 9, col(GRA, 0.6), align='center')
    wire(c, [(346, yW), (370, yW)], col(WTC, 0.8)); wire(c, [(346, yF), (370, yF)], col(FMC, 0.8))
    wire(c, [(476, yW), (512, yW)], col(WTC, 0.8)); wire(c, [(476, yF), (512, yF)], col(FMC, 0.8))
    _, endW = chain_row(c, 514, yW, 'CHAÎNE WT', WTC, 'PRE', [('FILTER', 'F1 Multimode', 0.55), ('DESTRUCT 1', 'N1 Wavefolder', 0.5),
                                                              ('DESTRUCT 2', 'D1 Crusher', 0.35)])
    _, endF = chain_row(c, 514, yF, 'CHAÎNE FM', FMC, 'PRE', [('FILTER', 'F2 Comb', 0.46), ('DESTRUCT 1', 'Off', 0),
                                                              ('DESTRUCT 2', 'Off', 0)])
    cx0, cy = 1086, 376
    wire(c, [(endW + 3, yW), (1050, yW), (1050, cy - 12), (cx0 - 3, cy - 12)], col(WTC, 0.8))
    wire(c, [(endF + 3, yF), (1050, yF), (1050, cy + 12), (cx0 - 3, cy + 12)], col(FMC, 0.8))
    card(c, cx0, cy - 48, 190, 96, CRC, 'CROSS AUDIO', [('RING · 0.70', 11, TF_SB, 0.9), ('les deux se multiplient', 9.2, TF_M, 0.7)])

    # ---- 2 · de CROSS AUDIO à la sortie
    wire(c, [(cx0 + 95, cy + 48), (cx0 + 95, 540), (60, 540), (60, 660), (76, 660)], col(CRC, 0.85))
    text(c, '2 · DE CROSS AUDIO À LA SORTIE', 80, 568, TF_SB, 10, col(GRA, 0.75), sp=1.0)
    yG = 660
    _, endG = chain_row(c, 80, yG + 0, 'CHAÎNE GLOBALE', GRA, 'PRE', [('FILTER', 'Off', 0), ('DESTRUCT 1', 'Off', 0),
                                                                      ('DESTRUCT 2', 'S2 Spectral Freeze', 0.6)])
    wire(c, [(endG + 3, yG), (620, yG)])
    card(c, 622, yG - 39, 150, 78, GRA, 'GAIN', [('−6.0 dB', 11, TF_SB, 0.9), ('gain de sortie', 9.2, TF_M, 0.7)])
    wire(c, [(772, yG), (800, yG)])
    card(c, 802, yG - 39, 150, 78, GRA, 'LIMITER', [('ON · −0.3 dB', 11, TF_SB, 0.9), ('plafond de sortie', 9.2, TF_M, 0.7)])
    wire(c, [(952, yG), (980, yG)])
    # SORTIE : crête mesurée, HOLD, indicateurs de protection
    sx, sy, sw, sh = 982, yG - 56, 432, 112
    o1.mount(c, sx, sy, sw, sh)
    text(c, 'SORTIE', sx + 14, sy + 22, TF_SB, 9.5, col(CER, 0.95), sp=1.1)
    text(c, '−27.7 dBFS', sx + 14, sy + 58, TF_B, 22, col('#FFFFFF'))
    o1.badge(c, sx + 166, sy + 44, 'HOLD', True)
    for i in range(40):
        on = i < 19
        cc = WTC if i < 30 else ('#F2B33D' if i < 36 else '#FF6F6F')
        c.drawRRect(rr(sx + 14 + i * 10, sy + 70, 8, 12, 1.5), P(color=col(cc, 0.9 if on else 0.16)))
    for k, t in enumerate(('LIM', 'ELP', 'CLIP')):
        o1.badge(c, sx + 14 + k * 54, sy + 89, t, False, w=48)
    text(c, 'crête de sortie, mesurée', sx + sw - 14, sy + 22, TF_M, 8.8, col(CER, 0.7), align='right')

    # ---- état
    o1.subcard(c, 26, 726, 1388, 64, 'ÉTAT')
    for k, (lab, val) in enumerate((('TRANSPORT', 'PLAYING'), ('AUTONOMIE', 'AUTHORIZED'), ('SORTIE', 'SIGNAL'),
                                    ('LATENCE ANNONCÉE À L’HÔTE', '0 échantillon'))):
        x = 48 + k * 330
        text(c, lab, x, 772, TF_SB, 9.5, col(GRA, 0.7), sp=0.8)
        text(c, val, x + skia.Font(TF_SB, 9.5).measureText(lab) * 1.08 + 12, 772, TF_B, 11.5, col(GRA))

    note = lambda t, yy: text(c, t, 34, yy, TF_M, 10, col(GRA, 0.62))
    note('Clic sur FILTER, DESTRUCT 1 ou DESTRUCT 2 : la liste de son type s’ouvre sous le module (comme aujourd’hui).  '
         'Clic sur « ouvrir l’onglet » : l’onglet de cette chaîne.', 812)
    note('Pointillé : module sur OFF, le son le traverse.  Barre sous un module : son réglage effectif (comme aujourd’hui), '
         'pas un niveau sonore.  Seule la sortie est mesurée.', 828)
    note('Couleurs : WT cyan, FM orange, CROSS violet ; FILTER ciel, DESTRUCT 1 ambre, DESTRUCT 2 rose.  '
         'Ordre des modules selon POS du filtre : PRE ou POST.', 844)
    text(c, 'Maquette U1 · PROCESS, onglet 4 SIGNAL FLOW (nom à décider) · V1, proposition · valeurs d’exemple', 34, 870,
         TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

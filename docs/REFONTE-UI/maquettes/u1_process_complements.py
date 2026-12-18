#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : deux compléments de PROCESS relevés par Codex (plan U1, Q2c et Q7c),
# à l'échelle réelle des maquettes validées.
# 1. Poignée de la source Y2 : quand un emplacement DESTRUCT est sur Y2 Envelope Shaper, le produit montre une poignée
#    (ui/SoundDesignV2.cpp, ModGrip, lecture seule) qu'on glisse sur un bouton pour créer une liaison depuis cette source
#    (Y2 WT1, WT2, FM1, FM2, GL1 ou GL2). Elle se place dans la ligne du titre du module, entre le type et « CHOISI ».
# 2. Légende de CAPTURE : la maquette validée disait « gèle D2 / S2 actifs » ; le produit ne gèle rien : il garde une copie
#    du contenu de D2 Glitch Buffer et du spectre de S2 Spectral Freeze des emplacements actifs, sauvée avec le preset ou
#    le morceau (aide actuelle du produit). Nouvelle légende.
# Usage : u1_process_complements.py <sortie.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


pf = load('fournis', 'u1_process_fournis.py')
fm1 = load('fm1', 'u1_fm1.py')
o1, d2 = pf.o1, pf.d2
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
GRA, CER = o1.GRA, o1.CER
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
D1C, D2C = pf.D1C, pf.D2C
W, H, S = 1440, 640, 2.0


def grip(c, x, y, label, acc):
    """Poignée d'une source de modulation : pastille à glisser."""
    c.drawRRect(rr(x, y, 104, 22, 11), P(color=col('#2F434D')))
    c.drawRRect(rr(x, y, 104, 22, 11), P(stroke=1.2, color=col(acc)))
    for i in range(3):                      # six points de prise
        for j in range(2):
            c.drawCircle(x + 11 + j * 5, y + 6 + i * 5, 1.3, P(color=col('#FFFFFF', 0.85)))
    c.drawCircle(x + 90, y + 11, 5.0, P(color=col('#141B21')))
    c.drawCircle(x + 90, y + 11, 5.0, P(stroke=1.0, color=col('#8FA3B0', 0.8)))
    c.drawCircle(x + 90, y + 11, 3.8, P(color=col(acc)))
    text(c, label, x + 48, y + 15, TF_B, 8.6, col('#FFFFFF'), align='center', sp=0.5)


def main(out):
    surf = skia.Surface(int(W * S), int(H * S)); c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    text(c, 'PROCESS · DEUX COMPLÉMENTS', 26, 40, TF_B, 18, col(GRA), sp=0.4)
    text(c, 'À l’échelle réelle des maquettes validées.  Relevés par Codex dans son plan.', 26, 62, TF_M, 10.5, col(GRA, 0.7))

    # ---- 1 · poignée Y2
    text(c, '1 · POIGNÉE DE LA SOURCE Y2 : quand un module DESTRUCT est sur Y2, sa poignée se glisse sur un bouton',
         26, 112, TF_SB, 10.5, col(GRA), sp=0.4)
    x, y = 26, 128
    pf.destruct_station(c, x, y, 'DESTRUCT 1', D1C, 'Y2 Envelope Shaper', '7 / 8', pf.W_Y2, pf.FLT)
    pf.knobs(c, x + 22, y + 70, (('ATTACK', '5.0 ms', 0.2), ('RELEASE', '200 ms', 0.4), ('SENS', '0.50', 0.5),
                                 ('CURVE', '0.00', 0.5, True), ('DEPTH', '+0.50', 0.75, True), ('HOLD', '0 ms', 0.0)), D1C, 72)
    grip(c, x + 436, y + 12, 'Y2 WT1', D1C)
    # geste : glisser la poignée sur un bouton d'une autre page
    p = skia.Path(); p.moveTo(x + 526, y + 23); p.cubicTo(x + 700, y - 10, x + 820, y + 40, x + 880, y + 96)
    dash = P(stroke=2.0, color=col(D1C, 0.9)); dash.setPathEffect(skia.DashPathEffect.Make([6, 4], 0))
    c.drawPath(p, dash)
    fm1.arrow_head(c, (x + 862, y + 76), (x + 880, y + 96), col(D1C), 9)
    d2.nexus(c, x + 852, y + 100, 'CUTOFF', '1.00 kHz', 0.57, '#5AA9FF')
    text(c, 'bouton d’une autre page', x + 884, y + 196, TF_M, 9, col(GRA, 0.6), align='center')
    notes1 = ('La poignée existe aujourd’hui ; elle n’était pas sur les maquettes validées.',
              'Elle n’apparaît que si le module est sur Y2 ; une par emplacement (Y2 WT1 à GL2).',
              'Glisser sur un bouton : liaison créée depuis cette source (comme aujourd’hui).')
    for k, t in enumerate(notes1):
        text(c, t, 1010, y + 40 + k * 22, TF_M, 10, col(GRA, 0.75))

    # ---- 2 · légende de CAPTURE
    text(c, '2 · LÉGENDE DE CAPTURE (onglet GLOBAL CHAIN, cadre SORTIE & ACTIONS)', 26, 382, TF_SB, 10.5, col(GRA), sp=0.4)
    for k, (title, legend, ok) in enumerate((('AVANT, maquette validée', 'gèle D2 / S2 actifs', False),
                                             ('APRÈS, proposé', 'garde une copie de D2 / S2', True))):
        bx = 26 + k * 520
        o1.subcard(c, bx, 400, 480, 170, title)
        d2.key(c, bx + 40, 470, 120, 28, 'EXCITE', state='disabled')
        d2.key(c, bx + 200, 470, 120, 28, 'CAPTURE', acc=D2C)
        text(c, legend, bx + 260, 518, TF_M, 8.6 if ok else 8, col(GRA, 0.8 if ok else 0.6), align='center')
        if ok:
            text(c, 'sauvée avec le preset', bx + 260, 532, TF_M, 8.6, col(GRA, 0.8), align='center')
        else:
            c.drawLine(bx + 208, 515, bx + 312, 515, P(stroke=1.6, color=col('#E0533D', 0.85)))
    notes2 = ('CAPTURE ne gèle rien : il garde une copie du contenu de D2 Glitch Buffer et',
              'du spectre de S2 Spectral Freeze, sauvée avec le preset ou le morceau.',
              'FREEZE (dans le module) gèle ; CAPTURE (ici) mémorise.',
              'Anglais : « keeps a copy of D2 / S2 » · « saved with the preset ».')
    for k, t in enumerate(notes2):
        text(c, t, 1060, 440 + k * 22, TF_M, 10, col(GRA, 0.75))
    text(c, 'Maquette U1 · PROCESS · compléments V1 (poignée Y2, légende de CAPTURE) · valeurs d’exemple', 26, 620, TF_R, 9,
         col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

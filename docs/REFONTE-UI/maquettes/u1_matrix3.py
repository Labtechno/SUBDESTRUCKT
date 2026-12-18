#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : planche V3 de la page MATRIX, réseau avec beaucoup de réglages modulés,
# à l'échelle réelle du réseau validé (628 x 430). Problème relevé par Codex (plan U1, Q11) : au-delà d'environ 20 réglages
# distincts, la colonne des réglages dépasse son cadre. Choix du propriétaire (18 décembre 2026, vers 10 h 53) :
# « A · « + N autres » ». Règle dessinée : chaque famille montre ses premiers réglages, autant que la hauteur en permet
# (ici 2 par famille avec 64 liaisons vers 40 réglages) ; le reste est derrière « + N autres », dépliable au clic ; le
# réglage de la liaison choisie reste toujours visible ; les câbles vers des réglages repliés aboutissent à la prise de
# « + N autres ». Famille dépliée : les autres familles se replient sur leur en-tête. Exemple de 64 liaisons fictif, sources
# et réglages du produit. Usage : u1_matrix3.py <sortie.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


v2 = load('matrix2', 'u1_matrix2.py')
mx, o1 = v2.mx, v2.o1
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
CER, GRA = o1.CER, o1.GRA
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
FAM, SRC, DCOL, MODC = mx.FAM, mx.SRC, v2.DCOL, v2.MODC
YE = '#F2B33D'

DJ = {'WT': ['X', 'Y', 'Z', 'ZA DEPTH', 'ZB DEPTH'],
      'FM': ['OP2>OP1', 'OP1 RATIO', 'OP2 RATIO', 'OP3>OP2', 'OP4>OP3', 'OP1 LEVEL', 'OP2 LEVEL', 'OP3 FINE', 'OP4 RATIO'],
      'CROSS': ['WT>FM', 'MASTER', 'FM>WT', 'AUDIO AMOUNT'],
      'DST': ['WT1 N1 DRIVE', 'GL1 DRY/WET', 'WT2 BITS', 'FM1 FOLD', 'GL2 DECAY', 'WT1 N1 FOLD'],
      'FLT': ['WT CUTOFF', 'FM CUTOFF', 'GL CUTOFF', 'GL RESONANCE', 'GL DRIVE', 'WT RES', 'FM RES', 'WT KEY', 'FM DAMP',
              'GL MIX', 'WT MIX', 'FM FB'],
      'ENV/LFO': ['ENV 1 ATTACK', 'LFO1 RATE', 'LFO2 RATE'], 'OUT': ['OUTPUT GAIN']}
SOURCES = [(fam, j) for fam, jacks in SRC for j in jacks]
DESTS = [(fam, d) for fam in DCOL for d in DJ[fam]]
# 64 liaisons : chaque réglage au moins une fois, puis 24 de plus ; sources réparties (exemple fictif)
LINKS = [(SOURCES[(i * 7) % len(SOURCES)], DESTS[i % len(DESTS)] if i < 40 else DESTS[(i * 11) % len(DESTS)])
         for i in range(64)]
SEL = 44                                   # liaison choisie, vers FLT GL DRIVE (repliée sans la règle)
LINKS[SEL] = (('HASARD', 'CHAOS'), ('FLT', 'GL DRIVE'))
HEAD, PITCH, GAP = 16, 12, 3


def visible(fam, unfolded):
    """Réglages montrés dans une famille ; le réglage de la liaison choisie y reste toujours."""
    ds = DJ[fam]
    if unfolded is not None:
        if fam == unfolded:
            return ds, 0
        return (ds if len(ds) == 1 else []), (0 if len(ds) == 1 else len(ds))
    k = 2
    if len(ds) <= k:
        return ds, 0
    shown = ds[:k]
    sel_d = LINKS[SEL][1]
    if sel_d[0] == fam and sel_d[1] not in shown:
        shown = shown[:k - 1] + [sel_d[1]]
    return shown, len(ds) - len(shown)


def more_chip(c, x, y, n, colr, unfold=False):
    t = 'replier' if unfold else f'+ {n} autres'
    w = 64 if unfold else 70
    c.drawRRect(rr(x, y - 6, w, 12, 6), P(color=col('#3A4A56')))
    c.drawRRect(rr(x, y - 6, w, 12, 6), P(stroke=0.8, color=col(colr, 0.8)))
    text(c, t, x + w / 2 - 5, y + 2.6, TF_B, 6.6, col(YE if not unfold else CER), align='center', sp=0.2)
    tx, ty = x + w - 11, y                       # petit triangle : vers le bas pour déplier, vers le haut pour replier
    tri = skia.Path()
    if unfold:
        tri.moveTo(tx - 3, ty + 1.8); tri.lineTo(tx + 3, ty + 1.8); tri.lineTo(tx, ty - 2)
    else:
        tri.moveTo(tx - 3, ty - 1.8); tri.lineTo(tx + 3, ty - 1.8); tri.lineTo(tx, ty + 2)
    tri.close()
    c.drawPath(tri, P(color=col(YE if not unfold else CER)))


def network(c, x, y, w, h, unfolded=None):
    o1.mount(c, x, y, w, h)
    text(c, 'RÉSEAU', x + 12, y + 20, TF_SB, 9, col(CER, 0.9), sp=1.1)
    text(c, 'les sources à gauche, les réglages à droite', x + w - 14, y + 20, TF_SB, 8, col(CER, 0.65), align='right', sp=0.6)
    pos, labels = {}, []
    sx0, top, sh = x + 14, y + 40, 38
    for i, (fam, jacks) in enumerate(SRC):
        sy = top + i * sh
        c.drawRRect(rr(sx0, sy, 252, sh - 6, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(sx0, sy, 252, sh - 6, 5), P(stroke=0.8, color=col(FAM[fam], 0.35)))
        if i == 0 or SRC[i - 1][0] != fam:
            labels.append((fam, sx0 + 8, sy + 19, TF_B, 8, col(FAM[fam], 0.95), 'left', 0.6))
        step = 46 if fam == 'MIDI' else 31
        for k, lab in enumerate(jacks):
            jx, jy = sx0 + 84 + k * step, sy + 11
            pos[(fam, lab)] = (jx, jy)
            labels.append((lab, jx + (0 if True else 0), sy + 29, TF_SB, 6.2, col(CER, 0.75), 'center', 0.2))
    dx0, dw, dy = x + w - 14 - 196, 196, top
    target = {}
    chips = []
    for fam in DCOL:
        shown, hidden = visible(fam, unfolded)
        lines = len(shown) + (1 if hidden or fam == unfolded else 0)
        hh = HEAD + PITCH * lines + 2
        c.drawRRect(rr(dx0, dy, dw, hh, 5), P(color=col('#1E2A33', 0.55)))
        c.drawRRect(rr(dx0, dy, dw, hh, 5), P(stroke=0.9, color=col(DCOL[fam], 0.55)))
        c.drawRRect(rr(dx0 + 3, dy + 4, 3, hh - 8, 1.5), P(color=col(DCOL[fam])))
        nb = sum(1 for l in LINKS if l[1][0] == fam)
        labels.append((fam, dx0 + 12, dy + 11, TF_B, 7.8, col(DCOL[fam]), 'left', 0.6))
        labels.append((f'{len(DJ[fam])} RÉGLAGE' + ('S' if len(DJ[fam]) > 1 else '') + f' · {nb} LIAISON' + ('S' if nb > 1 else ''), dx0 + dw - 8, dy + 11, TF_SB, 6.0, col(CER, 0.6), 'right', 0.3))
        for k, lab in enumerate(shown):
            jx, jy = dx0 + 66, dy + HEAD + 4 + k * PITCH
            pos[('D', fam, lab)] = (jx, jy)
            labels.append((lab, jx + 9, jy + 2.4, TF_SB, 6.3, col(CER, 0.85), 'left', 0.2))
            target[(fam, lab)] = ('D', fam, lab)
        cy = dy + HEAD + 4 + len(shown) * PITCH
        if hidden:
            jx = dx0 + 66
            pos[('M', fam)] = (jx, cy)
            chips.append((jx + 8, cy, hidden, DCOL[fam], False))
            for lab in DJ[fam]:
                target.setdefault((fam, lab), ('M', fam))
        elif fam == unfolded:
            chips.append((dx0 + 74, cy, 0, DCOL[fam], True))
        dy += hh + GAP
    curves = {}
    order = sorted(range(len(LINKS)), key=lambda i: i == SEL)
    for i in order:
        s, d = LINKS[i]
        a, b = pos[s], pos[target[d]]
        span = b[0] - a[0]
        pts = (a, (a[0] + 0.40 * span, a[1] + 36), (b[0] - 0.45 * span, b[1] + 10), b)
        p = skia.Path(); p.moveTo(*a); p.cubicTo(*pts[1], *pts[2], *b)
        sel, colr = i == SEL, FAM[s[0]]
        if sel:
            c.drawPath(p, P(stroke=10, color=col(colr, 0.22)))
        pa = P(stroke=3.4 if sel else 1.1, color=col(colr, 1 if sel else 0.32))
        pa.setStrokeCap(skia.Paint.kRound_Cap)
        c.drawPath(p, pa)
        curves[i] = pts
    for key, (jx, jy) in pos.items():
        if key[0] in ('D', 'M'):
            users = [i for i, l in enumerate(LINKS) if target[l[1]] == key]
            colr = FAM[LINKS[SEL if SEL in users else users[0]][0][0]] if users else None
            v2.small_jack(c, jx, jy, colr)
        else:
            users = [i for i, l in enumerate(LINKS) if l[0] == key]
            colr = FAM[key[0]] if users else None
            mx.jack(c, jx, jy, colr)
    for t, lx, ly, face, size, colr, al, sp in labels:
        text(c, t, lx, ly, face, size, colr, align=al, sp=sp)
    for chx, chy, n, colr, unf in chips:
        more_chip(c, chx, chy, n, colr, unf)
    v2.chip(c, *v2.bez(curves[SEL], 0.5), '+25 %', FAM['HASARD'])
    text(c, '64 câbles vers 40 réglages : la liaison choisie reste vive, les autres s’estompent', x + 12, y + h - 12,
         TF_SB, 7.8, col(CER, 0.6), sp=0.4)


def main(out):
    surf = skia.Surface(int(1440 * o1.S), int(900 * o1.S))
    c = surf.getCanvas(); c.scale(o1.S, o1.S)
    c.drawRect(skia.Rect.MakeWH(1440, 900), P(color=col('#D7DDE1')))
    text(c, 'MATRIX · RÉSEAU AVEC 64 LIAISONS VERS 40 RÉGLAGES', 24, 48, TF_B, 19, col(GRA), sp=0.4)
    text(c, 'Choix « A · + N autres » : chaque famille montre ses premiers réglages, autant que la hauteur le permet ; '
            'le reste se déplie au clic.', 24, 74, TF_M, 12, col(GRA, 0.65))
    text(c, 'Maquette U1 · MATRIX · V3, réseau dense · même cadre que V2 (628 × 430) · exemple fictif', 1416, 48, TF_R, 9.5,
         col(GRA, 0.5), align='right')
    for px, cap in ((10, '1 · TOUT REPLIÉ : 2 réglages par famille, le reste derrière « + N autres »'),
                    (730, '2 · CLIC SUR « + 10 autres » DE FLT : FLT se déplie, les autres se replient')):
        c.drawCircle(px + 10, 129, 3.5, P(color=col(MODC)))
        text(c, cap, px + 20, 133, TF_B, 11, col(GRA, 0.85), sp=0.4)
    for k, unf in enumerate((None, 'FLT')):
        px = 10 + k * 720
        o1.plate(c, px, 150, 700, 734, 'LIAISONS', 'qui fait bouger quoi')
        network(c, px + 36, 198, 628, 430, unf)
    notes = (
        'Le réglage de la liaison choisie reste toujours visible (ici GL DRIVE, avec CHAOS).',
        'Un câble vers un réglage replié aboutit à la prise de « + N autres » de sa famille.',
        'Clic sur « + N autres » : la famille se déplie ; « replier » la referme.',
        'Une famille dépliée trop longue pour le cadre défile à l’intérieur de son encadré.',
        'La liste du bas ne change pas : chaque liaison y garde sa ligne (V2 validée).',
    )
    for k, t in enumerate(notes):
        text(c, t, 46, 670 + k * 20, TF_M, 10.5, col(GRA, 0.75))
    notes2 = (
        'Correction relevée par Codex, sans effet visible : les colonnes de la liste font 618 px pour 616 ;',
        'la colonne VIA passe de 90 à 88 px.',
        'En-têtes des familles : nombre de réglages et nombre de liaisons.',
    )
    for k, t in enumerate(notes2):
        text(c, t, 766, 670 + k * 20, TF_M, 10.5, col(GRA, 0.75))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

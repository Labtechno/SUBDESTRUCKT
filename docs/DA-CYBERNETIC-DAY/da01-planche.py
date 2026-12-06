#!/usr/bin/env python3
# SUBDESTRUCKT — CYBERNETIC DAY — DA-01 : planche du référentiel artistique (palette, contrastes, matières, géométrie,
# typographie, lumière). Ce n'est PAS une maquette d'écran : aucun composant définitif (DA-02), aucune page (DA-03).
# Usage : da01-planche.py <sortie.png>
import math, sys
from pathlib import Path
import numpy as np
import skia

S = 2.0
W, H = 1440, 1010
F = str(Path(__file__).with_name('fonts')) + '/'
TF_R = skia.Typeface.MakeFromFile(F + 'Inter-Regular.ttf')
TF_M = skia.Typeface.MakeFromFile(F + 'Inter-Medium.ttf')
TF_SB = skia.Typeface.MakeFromFile(F + 'Inter-SemiBold.ttf')
TF_B = skia.Typeface.MakeFromFile(F + 'Inter-Bold.ttf')
TF_EXO = skia.Typeface.MakeFromFile(F + 'Exo2-wght.ttf')
TF_MICH = TF_EXO  # le logo n'est pas traité ici (proposition séparée, cahier § 11)
PAL = [('Céramique technique', '#DCE2E6', 'Surfaces principales'), ('Titane satiné', '#A2AFBA', 'Structures, encadrements'),
       ('Graphite', '#202C36', 'Typographie, détails'), ('Verre optique', '#081820', 'Écrans, afficheurs'),
       ('Cyan neuronal', '#00D9CF', 'Moteur Wavetable'), ('Orange énergétique', '#FF8A32', 'Moteur FM'),
       ('Violet symbiotique', '#A88AFF', 'Symbiotic Core'), ('Rouge critique', '#E32636', 'Alertes, sécurité')]
C = {n: h for n, h, _ in PAL}
CER, TIT, GRA, VER, CYA, ORA, VIO, ROU = [h for _, h, _ in PAL]


def col(h, a=1.0):
    h = h.lstrip('#')
    return skia.Color(int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16), int(round(a * 255)))


def P(**kw):
    p = skia.Paint(AntiAlias=True)
    for k, v in kw.items():
        if k == 'color': p.setColor(v)
        elif k == 'stroke': p.setStyle(skia.Paint.kStroke_Style); p.setStrokeWidth(v)
        elif k == 'shader': p.setShader(v)
        elif k == 'blur': p.setMaskFilter(skia.MaskFilter.MakeBlur(skia.kNormal_BlurStyle, v))
        elif k == 'cap': p.setStrokeCap(skia.Paint.kRound_Cap)
    return p


def lin(x0, y0, x1, y1, cols, pos=None):
    return skia.GradientShader.MakeLinear([skia.Point(x0, y0), skia.Point(x1, y1)], cols, pos)


def text(c, s, x, y, face, size, color, align='left', sp=0.0):
    f = skia.Font(face, size); f.setSubpixel(True)
    ws = [f.measureText(ch) for ch in s]
    tot = sum(ws) + sp * (len(s) - 1)
    if align == 'center': x -= tot / 2
    elif align == 'right': x -= tot
    for ch, w in zip(s, ws):
        c.drawString(ch, x, y, f, P(color=color)); x += w + sp
    return tot


def lum(h):
    h = h.lstrip('#'); v = [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
    v = [x / 12.92 if x <= 0.03928 else ((x + 0.055) / 1.055) ** 2.4 for x in v]
    return 0.2126 * v[0] + 0.7152 * v[1] + 0.0722 * v[2]


def cr(a, b):
    la, lb = sorted([lum(a), lum(b)], reverse=True)
    return (la + 0.05) / (lb + 0.05)


def bevel(x, y, w, h, k):
    p = skia.Path()
    p.moveTo(x + k, y); p.lineTo(x + w, y); p.lineTo(x + w, y + h - k); p.lineTo(x + w - k, y + h); p.lineTo(x, y + h); p.lineTo(x, y + k); p.close()
    return p


def noise_shader(seed, amp):
    rng = np.random.default_rng(seed)
    a = np.clip(128 + rng.normal(0, amp, (256, 256)), 0, 255).astype(np.uint8)
    img = skia.Image.fromarray(np.dstack([a, a, a, np.full_like(a, 255)]), colorType=skia.kRGBA_8888_ColorType)
    return img.makeShader(skia.TileMode.kRepeat, skia.TileMode.kRepeat, skia.SamplingOptions(), skia.Matrix.Scale(1 / S, 1 / S))


def grain(c, path, seed, amp):
    p = P(shader=noise_shader(seed, amp)); p.setBlendMode(skia.BlendMode.kSoftLight)
    c.drawPath(path, p)


def ceramic(c, path, b):
    x, y, w, h = b
    c.drawPath(path, P(shader=lin(x, y, x, y + h, [col('#E9EDF0'), col(CER), col('#D2D9DE')], [0, 0.5, 1])))
    grain(c, path, 1, 5)


def titanium(c, path, b):
    x, y, w, h = b
    c.drawPath(path, P(shader=lin(x, y, x + w * 0.3, y + h, [col('#C3CCD4'), col(TIT), col('#8B98A4'), col('#B4BEC7')], [0, 0.45, 0.8, 1])))
    grain(c, path, 2, 9)


def glass(c, path, b):
    x, y, w, h = b
    c.drawPath(path, P(shader=lin(x, y, x, y + h, [col('#0C222C'), col(VER), col('#06131A')], [0, 0.5, 1])))
    c.save(); c.clipPath(path, skia.ClipOp.kIntersect, True)
    c.drawRect(skia.Rect.MakeXYWH(x, y, w, h * 0.45), P(shader=lin(x, y, x + w * 0.6, y + h * 0.45, [col('#ffffff', 0.07), col('#ffffff', 0.0)])))
    c.restore()


def polymer(c, path, b):
    x, y, w, h = b
    c.drawPath(path, P(shader=lin(x, y, x, y + h, [col('#2C3944'), col(GRA), col('#18222A')], [0, 0.5, 1])))
    grain(c, path, 3, 4)


def shadow(c, path, dy=2.0, blur=4.0, a=0.22):
    sp = skia.Path(path); sp.offset(0, dy)
    c.drawPath(sp, P(color=col(GRA, a), blur=blur))


def section(c, n, title, x, y):
    m = skia.Path(); m.moveTo(x, y + 2); m.lineTo(x + 4.5, y - 11); m.lineTo(x + 9, y - 11); m.lineTo(x + 4.5, y + 2); m.close()
    c.drawPath(m, P(color=col(GRA)))
    text(c, f'{n}', x + 15, y, TF_B, 12, col(GRA), sp=0.5)
    text(c, title.upper(), x + 32, y, TF_SB, 12, col(GRA), sp=1.6)


def main():
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#EEF1F3')))
    text(c, 'SUBDESTRUCKT — CYBERNETIC DAY', 40, 44, TF_B, 20, col(GRA), sp=1.2)
    text(c, 'DA-01 · Planche du référentiel artistique (proposition, non validée). Ce n\'est pas une maquette d\'écran.', 40, 66, TF_R, 12.5, col('#55626D'))

    # 1 — palette
    section(c, 1, 'Palette normative', 40, 104)
    for i, (n, h, role) in enumerate(PAL):
        x = 40 + i * 170
        r = bevel(x, 118, 156, 64, 8)
        shadow(c, r)
        c.drawPath(r, P(color=col(h)))
        c.drawPath(r, P(stroke=1, color=col(GRA, 0.18)))
        text(c, n, x, 200, TF_SB, 12, col(GRA))
        text(c, h, x, 216, TF_M, 11.5, col('#55626D'))
        text(c, role, x, 231, TF_R, 11, col('#55626D'))

    # 2 — contrastes
    section(c, 2, 'Contraste des accents : pourquoi une gorge optique sombre', 40, 272)
    for j, (bg, bgname) in enumerate([(CER, 'sur céramique'), (VER, 'dans le verre optique')]):
        bx = 40 + j * 330
        r = bevel(bx, 286, 310, 118, 8)
        shadow(c, r)
        (ceramic if j == 0 else glass)(c, r, (bx, 286, 310, 118))
        c.drawPath(r, P(stroke=1, color=col(GRA, 0.2)))
        for i, (n, h) in enumerate([('Cyan', CYA), ('Orange', ORA), ('Violet', VIO)]):
            cx = bx + 56 + i * 100
            oval = skia.Rect.MakeXYWH(cx - 22, 304, 44, 44)
            ap = skia.Path(); ap.addArc(oval, 135, 200)
            c.drawPath(ap, P(stroke=3.0, color=col(h), cap=True))
            ratio = cr(h, bg)
            tc = col(GRA) if j == 0 else col(CER)
            text(c, f'{ratio:.1f} : 1', cx, 372, TF_SB, 13, tc, align='center')
            text(c, 'illisible' if ratio < 3 else 'lisible', cx, 388, TF_R, 11, col(ROU) if ratio < 3 else col(CYA), align='center')
        text(c, bgname, bx, 420, TF_R, 11.5, col('#55626D'))
    text(c, 'Proposition : sur les surfaces claires, la couleur d\'un moteur vit', 720, 310, TF_R, 12.5, col(GRA))
    text(c, 'toujours dans un insert de verre optique (arc de bouton, voyant,', 720, 328, TF_R, 12.5, col(GRA))
    text(c, 'marqueur de titre). Le texte reste graphite : 10,9 : 1 sur céramique.', 720, 346, TF_R, 12.5, col(GRA))
    text(c, 'Aucune lueur sur le clair : la lumière n\'existe que dans le verre.', 720, 364, TF_R, 12.5, col(GRA))
    # exemple : arc dans sa gorge, sur céramique
    for i, h in enumerate([CYA, ORA, VIO, TIT]):
        cx = 760 + i * 92
        tile = bevel(cx - 38, 378, 76, 62, 6)
        shadow(c, tile, 1.5, 3, 0.18); ceramic(c, tile, (cx - 38, 378, 76, 62))
        oval = skia.Rect.MakeXYWH(cx - 20, 389, 40, 40)
        g = skia.Path(); g.addArc(oval, 135, 270)
        c.drawPath(g, P(stroke=6.0, color=col(VER), cap=True))
        v = skia.Path(); v.addArc(oval, 135, 170)
        c.drawPath(v, P(stroke=2.6, color=col(h), cap=True))
    text(c, 'WT', 760, 454, TF_M, 10.5, col('#55626D'), align='center'); text(c, 'FM', 852, 454, TF_M, 10.5, col('#55626D'), align='center')
    text(c, 'CORE', 944, 454, TF_M, 10.5, col('#55626D'), align='center'); text(c, 'commun (neutre)', 1036, 454, TF_M, 10.5, col('#55626D'), align='center')

    # 3 — matières
    section(c, 3, 'Matières', 40, 496)
    mats = [('Céramique technique', 'mate, microtexture très fine', ceramic), ('Titane satiné', 'usiné, reflet contrôlé', titanium),
            ('Verre optique', 'sombre, profond, reflet discret', glass), ('Polymère technique', 'capuchons, zones de contact', polymer)]
    for i, (n, d, fn) in enumerate(mats):
        x = 40 + i * 170
        r = bevel(x, 510, 156, 96, 10)
        shadow(c, r)
        fn(c, r, (x, 510, 156, 96))
        c.drawPath(r, P(stroke=1, color=col(GRA, 0.2)))
        c.drawLine(x + 11, 511, x + 155, 511, P(stroke=1, color=col('#ffffff', 0.55 if fn in (ceramic, titanium) else 0.10)))
        text(c, n, x, 624, TF_SB, 12, col(GRA)); text(c, d, x, 640, TF_R, 11, col('#55626D'))

    # 4 — géométrie
    section(c, 4, 'Géométrie : biseau, joint, nervure, microgravure', 740, 496)
    px, py, pw, ph = 740, 510, 420, 130
    frame = bevel(px, py, pw, ph, 14)
    shadow(c, frame, 3, 6, 0.25); titanium(c, frame, (px, py, pw, ph))
    c.drawPath(frame, P(stroke=1, color=col(GRA, 0.35)))
    inner = bevel(px + 5, py + 5, pw - 10, ph - 10, 11)
    ceramic(c, inner, (px + 5, py + 5, pw - 10, ph - 10))
    c.drawPath(inner, P(stroke=1, color=col(GRA, 0.28)))
    c.drawPath(bevel(px + 6, py + 6, pw - 12, ph - 12, 10.5), P(stroke=1, color=col('#ffffff', 0.7)))
    # marqueur de titre : insert optique incliné à la couleur du moteur
    m = skia.Path(); m.moveTo(px + 22, py + 30); m.lineTo(px + 28, py + 16); m.lineTo(px + 42, py + 16); m.lineTo(px + 36, py + 30); m.close()
    c.drawPath(m, P(color=col(VER)));
    m2 = skia.Path(); m2.moveTo(px + 25.5, py + 28); m2.lineTo(px + 29.8, py + 18); m2.lineTo(px + 38.5, py + 18); m2.lineTo(px + 34.2, py + 28); m2.close()
    c.drawPath(m2, P(color=col(CYA)))
    text(c, 'WAVETABLE', px + 50, py + 29, TF_EXO, 15, col(GRA), sp=1.2)
    text(c, '//', px + 152, py + 29, TF_EXO, 15, col('#7C8A96'), sp=1.0)
    text(c, 'PRISM', px + 174, py + 29, TF_EXO, 15, col(GRA), sp=1.2)
    c.drawLine(px + 18, py + 40, px + pw - 18, py + 40, P(stroke=1, color=col(GRA, 0.22)))
    c.drawLine(px + 18, py + 41, px + pw - 18, py + 41, P(stroke=1, color=col('#ffffff', 0.8)))
    # nervures
    for i in range(5):
        xx = px + pw - 70 + i * 9
        c.drawLine(xx, py + 16, xx - 6, py + 30, P(stroke=2.2, color=col(GRA, 0.20), cap=True))
        c.drawLine(xx + 1, py + 16.8, xx - 5, py + 30.8, P(stroke=1.0, color=col('#ffffff', 0.7), cap=True))
    # joint d'assemblage + microgravure
    c.drawLine(px + 210, py + 41, px + 210, py + ph - 5, P(stroke=1, color=col(GRA, 0.25)))
    c.drawLine(px + 211, py + 41, px + 211, py + ph - 5, P(stroke=1, color=col('#ffffff', 0.8)))
    text(c, 'SBD · WT-01', px + 20, py + ph - 16, TF_M, 8, col(GRA, 0.45), sp=1.4)
    text(c, 'SBD · WT-02', px + 222, py + ph - 16, TF_M, 8, col(GRA, 0.45), sp=1.4)
    win = bevel(px + 20, py + 52, 176, 46, 6)
    glass(c, win, (px + 20, py + 52, 176, 46)); c.drawPath(win, P(stroke=1.2, shader=lin(0, py + 52, 0, py + 98, [col(GRA, 0.6), col('#ffffff', 0.9)])))
    text(c, 'insert de verre optique', px + 30, py + 79, TF_M, 10.5, col(CER, 0.85))
    text(c, 'joint · nervures · gravure', px + 224, py + 79, TF_R, 11, col('#55626D'))
    text(c, 'Les détails vivent dans les marges existantes : aucun cadre extérieur, aucun faux bouton.', 740, 660, TF_R, 11.5, col('#55626D'))

    # 5 — typographie
    section(c, 5, 'Typographie (licences libres OFL, à embarquer)', 40, 700)
    text(c, 'Libellés et valeurs : Inter', 40, 726, TF_SB, 12, col(GRA))
    text(c, 'CUTOFF   RES   FM INDEX   DST GAIN   OP1 RATIO', 40, 750, TF_SB, 11, col(GRA), sp=0.6)
    text(c, '1.00 kHz   0.50   −6.0 dB   8.00 bit   250 ms   1.00 x f0', 40, 772, TF_M, 12, col(GRA))
    text(c, 'Chiffres tabulaires, 0 et O distincts, lisible à 9 px (zoom 75 %).', 40, 792, TF_R, 11, col('#55626D'))
    text(c, 'Titres — option A : Exo 2', 40, 826, TF_SB, 12, col(GRA))
    text(c, 'SYMBIOTIC CORE   FM // TONE', 40, 852, TF_EXO, 17, col(GRA), sp=1.4)
    text(c, 'Titres — option B : Inter gras espacé', 40, 886, TF_SB, 12, col(GRA))
    text(c, 'SYMBIOTIC CORE   FM // TONE', 40, 912, TF_B, 15.5, col(GRA), sp=1.8)
    text(c, 'Nom du produit — piste de travail seulement : le logo sera présenté à part, pour validation', 40, 946, TF_SB, 12, col(GRA))
    text(c, 'SUBDESTRUCKT', 40, 976, TF_MICH, 20, col(GRA), sp=1.5)

    # 6 — lumière
    section(c, 6, 'Lumière et relief', 740, 700)
    rules = ['Lumière du jour, diffuse, venue du haut à gauche ; une seule direction partout.',
             'Relief par ombres douces et arêtes claires ; jamais par des lueurs.',
             'Les seules sources lumineuses sont dans le verre : tracés, arcs, voyants.',
             'Verre : reflet très discret en haut, jamais sur une donnée.',
             'Trois niveaux de relief : châssis, plaque (+1), commande (+2).',
             'Pas de noir hors du verre ; pas de néon ; pas d\'assombrissement au fil des versions.']
    for i, r in enumerate(rules):
        c.drawCircle(746, 722 + i * 22, 2.2, P(color=col(GRA)))
        text(c, r, 758, 726 + i * 22, TF_R, 12.5, col(GRA))
    # trois niveaux
    for i, (lbl, dy, bl) in enumerate([('châssis', 0, 0), ('plaque', 2, 4), ('commande', 3.5, 6)]):
        x = 740 + i * 150
        r = bevel(x, 880, 130, 60, 8)
        if bl: shadow(c, r, dy, bl, 0.26)
        ceramic(c, r, (x, 880, 130, 60))
        c.drawPath(r, P(stroke=1, color=col(GRA, 0.16 + 0.06 * i)))
        if i: c.drawLine(x + 9, 881, x + 129, 881, P(stroke=1, color=col('#ffffff', 0.9)))
        text(c, lbl, x + 65, 915, TF_M, 11.5, col(GRA), align='center')
    surf.makeImageSnapshot().save(sys.argv[1], skia.kPNG)


if __name__ == '__main__':
    main()

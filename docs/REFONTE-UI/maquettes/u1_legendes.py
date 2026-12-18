#!/usr/bin/env python3
# SUBDESTRUCKT — refonte de l'interface, lot U1 : légendes des affichages sans son réel (décisions du propriétaire du
# 18 décembre 2026 vers 10 h 28 : « Illustrations signalées (Recommandé) » pour Z5, T2, E4 ; « Démonstration
# (Recommandé) » pour X2, M4). Une pastille en pointillé dans l'en-tête de l'écran concerné, à côté de BASE et EFF :
# ILLUSTRATION ou DÉMO ; la phrase d'explication va dans la bulle d'aide (décision « Dans les bulles d'aide »).
# Exemples posés sur deux maquettes validées : chaîne de Z (TRANSFORM) et écran EFFET de MATRIX. Usage :
# u1_legendes.py <sortie.png>
import importlib.util, sys
from pathlib import Path
import skia


def load(name, file):
    spec = importlib.util.spec_from_file_location(name, str(Path(__file__).with_name(file)))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


o1 = load('onglet1', 'u1_onglet1.py')
col, P, text, rr = o1.col, o1.P, o1.text, o1.rr
GRA, CER = o1.GRA, o1.CER
TF_R, TF_M, TF_SB, TF_B = o1.TF_R, o1.TF_M, o1.TF_SB, o1.TF_B
HERE = Path(__file__).parent
W, H, S = 1440, 760, 2.0
YE = '#F2B33D'


def tag(c, x, y, t, w):
    """Pastille en pointillé : ce que montre l'écran n'est pas le son du moment."""
    p = P(stroke=1.0, color=col(YE)); p.setPathEffect(skia.DashPathEffect.Make([3, 2], 0))
    c.drawRRect(rr(x, y, w, 15, 2), P(color=col('#3A3320')))
    c.drawRRect(rr(x, y, w, 15, 2), p)
    text(c, t, x + w / 2, y + 11, TF_SB, 8, col(YE), align='center', sp=0.6)


def crop(c, png, src, dst):
    img = skia.Image.open(str(HERE / png))
    sx, sy, sw, sh = src
    c.drawImageRect(img, skia.Rect.MakeXYWH(sx * 2, sy * 2, sw * 2, sh * 2), skia.Rect.MakeXYWH(*dst),
                    skia.SamplingOptions(skia.FilterMode.kLinear))


def main(out):
    surf = skia.Surface(int(W * S), int(H * S)); c = surf.getCanvas(); c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#D7DDE1')))
    text(c, 'LÉGENDES « ILLUSTRATION » ET « DÉMO »', 26, 40, TF_B, 18, col(GRA), sp=0.4)
    text(c, 'Une pastille en pointillé dans l’en-tête de l’écran, à côté de BASE et EFF ; l’explication est dans la bulle '
            'd’aide.  À l’échelle réelle, sur deux maquettes validées.', 26, 62, TF_M, 10.5, col(GRA, 0.7))
    # 1 : chaîne de Z, onglet TRANSFORM (illustration)
    text(c, '1 · WAVETABLE › TRANSFORM, CHAÎNE DE Z : ILLUSTRATION', 26, 104, TF_SB, 10.5, col(GRA), sp=0.4)
    crop(c, 'U1-WAVETABLE-ONGLET2-V1.png', (42, 258, 638, 270), (26, 118, 638, 270))
    tag(c, 26 + 408, 118 + 13, 'ILLUSTRATION', 76)
    # 2 : écran EFFET de MATRIX (démo)
    text(c, '2 · MATRIX, ÉCRAN EFFET : DÉMO', 720, 104, TF_SB, 10.5, col(GRA), sp=0.4)
    crop(c, 'U1-MATRIX-V1.png', (730, 205, 686, 300), (720, 118, 686, 300))
    tag(c, 720 + 560, 118 + 36, 'DÉMO', 46)
    rows = (
        ('ILLUSTRATION', 'WAVETABLE › TRANSFORM', 'chaîne de Z (étapes)', 'l’effet des réglages sur une onde type, pas le son du moment'),
        ('ILLUSTRATION', 'WAVETABLE › TUNE & LEVEL', 'écran avant / après', 'l’effet des réglages sur une note type'),
        ('ILLUSTRATION', 'MODULATION › ENVELOPES', 'son dans le contour', 'le volume d’une note type, pas le son du moment'),
        ('DÉMO', 'CROSS › WT→FM et FM→WT', 'avec / sans le sens choisi', 'calculée à part sur une note type'),
        ('DÉMO', 'MATRIX › EFFET', 'avec / sans la liaison choisie', 'calculée à part sur une note type'),
    )
    y = 470
    for k, h in enumerate(('PASTILLE', 'PAGE', 'ÉCRAN', 'BULLE D’AIDE')):
        text(c, h, (26, 170, 420, 680)[k], y, TF_SB, 9, col(GRA, 0.6), sp=0.8)
    for i, (t, page, scr, bulle) in enumerate(rows):
        yy = y + 28 + i * 30
        tag(c, 26, yy - 11, t, 76 if t == 'ILLUSTRATION' else 46)
        text(c, page, 170, yy, TF_SB, 10.5, col(GRA))
        text(c, scr, 420, yy, TF_M, 10.5, col(GRA, 0.85))
        text(c, bulle, 680, yy, TF_M, 10.5, col(GRA, 0.85))
    text(c, 'Anglais : ILLUSTRATION · DEMO ; bulles : « effect of the settings on a reference wave, not the current sound » ; '
            '« computed separately on a reference note ».', 26, 660, TF_M, 10, col(GRA, 0.7))
    text(c, 'Les huit affichages en son réel (lot moteur 1) n’ont pas de pastille.', 26, 682, TF_M, 10, col(GRA, 0.7))
    text(c, 'Maquette U1 · légendes ILLUSTRATION et DÉMO · V1', 26, 740, TF_R, 9, col(GRA, 0.45))
    surf.makeImageSnapshot().save(out, skia.kPNG)


if __name__ == '__main__':
    main(sys.argv[1])

#!/usr/bin/env python3
# SUBDESTRUCKT — CYBERNETIC DAY — DA-02 : planche de la bibliothèque de composants (proposition, pour validation).
# Chaque composant est dessiné dans la cellule réelle du produit (tailles de ui/DesignTokens.h : NEXUS Micro 64 x 74,
# liste 144 x 46, touche de barre 34 de haut, onglets 29 de haut…), agrandi 2 fois pour la lecture. Aucune page ici
# (DA-03). Référentiel : DA-01 validé le 2026-12-06 (gorge optique, graphite pour la modulation, titres en Exo 2).
# Usage : da02-composants.py <sortie.png>
import importlib.util
import math
import sys
from pathlib import Path

import skia

spec = importlib.util.spec_from_file_location('da01', str(Path(__file__).with_name('da01-planche.py')))
d1 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(d1)
col, P, lin, text, bevel, shadow, grain = d1.col, d1.P, d1.lin, d1.text, d1.bevel, d1.shadow, d1.grain
ceramic, titanium, glass, polymer = d1.ceramic, d1.titanium, d1.glass, d1.polymer
CER, TIT, GRA, VER, CYA, ORA, VIO, ROU = d1.CER, d1.TIT, d1.GRA, d1.VER, d1.CYA, d1.ORA, d1.VIO, d1.ROU
TF_R, TF_M, TF_SB, TF_B = d1.TF_R, d1.TF_M, d1.TF_SB, d1.TF_B
DIM = '#55626D'
# Retouche du 2026-12-06 (DA-03, demande du propriétaire : « éviter le noir, solution plus douce » pour les écrans, les
# afficheurs de valeur et tout ce qui est trop noir) : plus aucun noir. Inserts en verre fumé (ardoise), afficheurs de
# valeur en verre clair à chiffres graphite, onglet actif en céramique claire en relief, capuchon « sans effet » ardoise.
SMOKE_T, SMOKE, SMOKE_B = '#4A5B69', '#3E4E5B', '#35444F'
VER = SMOKE  # tous les inserts de couleur (gorge des boutons, fentes, voyants, marqueurs) passent au verre fumé


def smoke(c, path, b):
    x, y, w, h = b
    c.drawPath(path, P(shader=lin(x, y, x, y + h, [col(SMOKE_T), col(SMOKE), col(SMOKE_B)], [0, 0.5, 1])))
    c.save()
    c.clipPath(path, skia.ClipOp.kIntersect, True)
    c.drawRect(skia.Rect.MakeXYWH(x, y, w, h * 0.45), P(shader=lin(x, y, x + w * 0.6, y + h * 0.45, [col('#ffffff', 0.08), col('#ffffff', 0.0)])))
    c.restore()



def exo(w):
    a = skia.FontArguments()
    a.setVariationDesignPosition(skia.FontArguments.VariationPosition(skia.FontArguments.VariationPosition.Coordinates(
        [skia.FontArguments.VariationPosition.Coordinate(0x77676874, float(w))])))
    return d1.TF_EXO.makeClone(a)


TF_T = exo(600)
S = 2.0
W, H = 1440, 1180


def rad(cx, cy, r, cols, pos=None):
    return skia.GradientShader.MakeRadial(skia.Point(cx, cy), r, cols, pos)


def rr(x, y, w, h, r):
    return skia.RRect.MakeRectXY(skia.Rect.MakeXYWH(x, y, w, h), r, r)


def rpath(x, y, w, h, r):
    p = skia.Path()
    p.addRRect(rr(x, y, w, h, r))
    return p


def cap_h(face, size):
    return skia.Font(face, size).getMetrics().fCapHeight


def inset(c, path, a=0.35, blur=1.6, dy=1.2):
    """Ombre intérieure haute (pièce encastrée)."""
    c.save()
    c.clipPath(path, skia.ClipOp.kIntersect, True)
    sp = skia.Path(path)
    sp.offset(0, dy)
    ring = skia.Op(path, sp, skia.PathOp.kDifference_PathOp)
    c.drawPath(ring, P(color=col(GRA, a), blur=blur))
    c.restore()


# ------------------------------------------------------------------------------------------------ afficheur de valeur
def value_window(c, x, y, w, h, s, dim=False, alert=False):
    """Afficheur numérique : verre clair encastré dans la céramique, chiffres graphite, aucun halo."""
    p = rpath(x, y, w, h, 3)
    c.drawRRect(rr(x - 0.6, y - 0.5, w + 1.2, h + 1.5, 3.5), P(shader=lin(0, y, 0, y + h + 1, [col(GRA, 0.38), col('#ffffff', 0.95)])))
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#E9EEF1'), col('#F6F8FA')])))
    inset(c, p, 0.22, 1.2, 1.0)
    tc = col(GRA, 0.40) if dim else (col(ROU) if alert else col(GRA))
    text(c, s, x + w / 2, y + h / 2 + cap_h(TF_SB, 10.5) / 2, TF_SB, 10.5, tc, align='center', sp=0.2)


# ------------------------------------------------------------------------------------------------ NEXUS
def nexus(c, x, y, label, value, norm, acc, state='normal', bipolar=False, mod=None, w=64, h=74):
    """Bouton rotatif NEXUS Micro (cellule 64 x 74) : gorge de verre optique (270°), arc fin à la couleur du moteur,
    capuchon de céramique à bague de titane, index graphite, libellé graphite, afficheur de valeur en verre.
    états : normal, hover, pressed, disabled (grisé), inactive (paramètre sans effet : « OFF »), mod (repère graphite)."""
    cx, cy = x + w / 2, y + 22.0
    R = 15.5                       # rayon moyen de la gorge
    dis = state == 'disabled'
    off = state == 'inactive'
    oval = skia.Rect.MakeXYWH(cx - R, cy - R, 2 * R, 2 * R)
    # gorge : lèvre claire en bas (encastrement), verre sombre
    g = skia.Path()
    g.addArc(oval, 135, 270)
    lp = P(stroke=6.4, shader=lin(0, cy - R - 3, 0, cy + R + 3, [col(GRA, 0.35), col('#ffffff', 0.95)]))
    lp.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawPath(g, lp)
    gp = P(stroke=4.6, color=col(VER) if not dis else col('#7E8A94'))
    gp.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawPath(g, gp)
    if not dis and not off:
        a0, sw = (270.0, (norm - 0.5) * 270.0) if bipolar else (135.0, norm * 270.0)
        if abs(sw) > 0.5:
            v = skia.Path()
            v.addArc(oval, a0, sw)
            vp = P(stroke=2.2, color=col(acc))
            vp.setStrokeCap(skia.Paint.kRound_Cap)
            c.drawPath(v, vp)
    # repère de modulation (graphite, hors de la gorge) : plage en trait fin, valeur effective en point clair dans la gorge
    if mod and not dis and not off:
        lo, hi, eff = mod
        mo = skia.Rect.MakeXYWH(cx - R - 5.2, cy - R - 5.2, 2 * R + 10.4, 2 * R + 10.4)
        m = skia.Path()
        m.addArc(mo, 135 + 270 * lo, 270 * (hi - lo))
        c.drawPath(m, P(stroke=1.6, color=col(GRA)))
        for e in (lo, hi):
            a = math.radians(135 + 270 * e)
            c.drawLine(cx + math.cos(a) * (R + 3.6), cy + math.sin(a) * (R + 3.6), cx + math.cos(a) * (R + 6.8), cy + math.sin(a) * (R + 6.8), P(stroke=1.6, color=col(GRA)))
        a = math.radians(135 + 270 * eff)
        c.drawCircle(cx + math.cos(a) * R, cy + math.sin(a) * R, 1.9, P(color=col('#F2F5F7')))
    # capuchon
    rc = 10.6
    lift = {'hover': 1.0, 'pressed': -0.6}.get(state, 0.0)
    if not dis:
        c.drawCircle(cx, cy + 2.2 + lift, rc + 0.6, P(color=col(GRA, 0.30 if state != 'pressed' else 0.16), blur=2.2 + lift))
    c.drawCircle(cx, cy, rc, P(shader=lin(cx - rc, cy - rc, cx + rc * 0.4, cy + rc, [col('#C9D1D8'), col(TIT), col('#8794A0')], [0, 0.5, 1])))
    ri = rc - 1.5
    if off:
        c.drawCircle(cx, cy, ri, P(shader=lin(0, cy - ri, 0, cy + ri, [col('#6A7B89'), col('#55656F')])))
    else:
        top = '#FFFFFF' if state == 'hover' else '#F4F6F8'
        c.drawCircle(cx, cy, ri, P(shader=rad(cx - ri * 0.35, cy - ri * 0.45, ri * 1.7, [col(top), col(CER), col('#C3CCD3')], [0, 0.6, 1])))
        if state == 'pressed':
            c.drawCircle(cx, cy, ri, P(color=col(GRA, 0.10)))
    c.drawCircle(cx, cy, ri, P(stroke=0.6, color=col(GRA, 0.35)))
    c.drawCircle(cx, cy, rc, P(stroke=0.6, color=col(GRA, 0.45)))
    ang = math.radians(135 + 270 * norm)
    ic = col(GRA, 0.35) if dis else (col(CER, 0.8) if off else col(GRA))
    ip = P(stroke=1.8, color=ic)
    ip.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawLine(cx + math.cos(ang) * 3.4, cy + math.sin(ang) * 3.4, cx + math.cos(ang) * (ri - 1.4), cy + math.sin(ang) * (ri - 1.4), ip)
    if state == 'focus':
        c.drawRRect(rr(x + 1, y + 1, w - 2, h - 2, 4), P(stroke=1.4, color=col(GRA)))
    text(c, label, cx, y + 51.5, TF_SB, 9.6, col(GRA, 0.45 if dis else 1.0), align='center', sp=0.35)
    value_window(c, x + 7, y + 56.5, w - 14, 14.5, 'OFF' if off else value, dim=dis)


# ------------------------------------------------------------------------------------------------ touches
def key(c, x, y, w, h, label, state='rest', acc=None, size=10.5, led=None, right=None, k=3.0):
    """Touche (action ou choix) : pièce de céramique à pans coupés posée sur le châssis.
    rest, hover, pressed, disabled ; acc : la touche porte un choix (insert de verre et trait à la couleur du moteur) ;
    led : voyant d'état (None, False = éteint, True = allumé) ; right : texte d'état à droite (ON / OFF)."""
    p = bevel(x, y, w, h, k)
    dis = state == 'disabled'
    if state == 'pressed':
        c.drawPath(p, P(color=col('#C9D1D7')))
        inset(c, p, 0.45, 1.8, 1.6)
    else:
        if not dis:
            shadow(c, p, 1.6 if state == 'rest' else 2.4, 2.2 if state == 'rest' else 3.4, 0.26)
        c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#FFFFFF' if state == 'hover' else '#F1F4F6'), col(CER if not dis else '#D5DBDF'), col('#CDD5DA' if not dis else '#D0D6DA')], [0, 0.55, 1])))
        if not dis:
            c.drawLine(x + k + 1, y + 0.9, x + w - 1, y + 0.9, P(stroke=0.9, color=col('#ffffff', 0.95)))
    c.drawPath(p, P(stroke=0.8, color=col(GRA, 0.22 if dis else (0.55 if state == 'hover' else 0.38))))
    tx = x + w / 2
    if led is not None:
        lx = x + 11
        c.drawCircle(lx, y + h / 2, 3.6, P(shader=lin(0, y + h / 2 - 4, 0, y + h / 2 + 4, [col(GRA, 0.5), col('#ffffff', 0.9)])))
        c.drawCircle(lx, y + h / 2, 2.7, P(color=col(VER)))
        if led:
            c.drawCircle(lx, y + h / 2, 1.7, P(color=col(acc or '#F2F5F7')))
        text(c, label, x + 20, y + h / 2 + cap_h(TF_SB, size) / 2, TF_SB, size, col(GRA, 0.4 if dis else 1), sp=0.5)
        if right:
            text(c, right, x + w - 8, y + h / 2 + cap_h(TF_M, size - 1.5) / 2, TF_M, size - 1.5, col(GRA if led else DIM), align='right', sp=0.4)
        return
    if acc:  # insert optique : trait de couleur dans une fente de verre, en bas de la touche
        c.drawRRect(rr(x + 6, y + h - 5.4, w - 12, 3.0, 1.5), P(color=col(VER)))
        c.drawRRect(rr(x + 7.2, y + h - 4.6, w - 14.4, 1.4, 0.7), P(color=col(acc)))
        text(c, label, tx, y + (h - 4) / 2 + cap_h(TF_SB, size) / 2 + 0.3, TF_SB, size, col(GRA), align='center', sp=0.4)
    else:
        text(c, label, tx, y + h / 2 + cap_h(TF_SB, size) / 2, TF_SB, size, col(GRA, 0.38 if dis else 1), align='center', sp=0.6)
    if state == 'focus':
        c.drawPath(bevel(x - 2, y - 2, w + 4, h + 4, k + 1.5), P(stroke=1.4, color=col(GRA)))


def chevron(c, x, y, colr, s=3.0):
    p = skia.Path()
    p.moveTo(x - s, y - s * 0.45)
    p.lineTo(x, y + s * 0.55)
    p.lineTo(x + s, y - s * 0.45)
    cp = P(stroke=1.3, color=colr)
    cp.setStrokeCap(skia.Paint.kRound_Cap)
    c.drawPath(p, cp)


def choice(c, x, y, label, option, acc, state='rest', w=64, h=74):
    """Sélecteur à touche (cellule 64 x 74) : libellé, touche portant le choix, chevron (ouvre la liste des choix)."""
    text(c, label, x + w / 2, y + 12, TF_SB, 9.6, col(GRA), align='center', sp=0.35)
    size = 10.0
    while d1_text_w(option, TF_SB, size, 0.4) > w - 10 and size > 7.5:
        size -= 0.5
    key(c, x + 1, y + 24, w - 2, 26, option, state=state, acc=acc, size=size)
    chevron(c, x + w / 2, y + 60, col(GRA, 0.7))


def d1_text_w(s, face, size, sp):
    f = skia.Font(face, size)
    f.setSubpixel(True)
    return sum(f.measureText(ch) for ch in s) + sp * max(0, len(s) - 1)


def field(c, x, y, w, h, label, counter=None, acc=None, state='rest'):
    """Liste déroulante : champ encastré dans la céramique (plus clair que le châssis), compteur, chevron."""
    p = rpath(x, y, w, h, 3)
    c.drawRRect(rr(x - 0.6, y - 0.5, w + 1.2, h + 1.5, 3.5), P(shader=lin(0, y, 0, y + h + 1, [col(GRA, 0.40), col('#ffffff', 0.95)])))
    c.drawPath(p, P(color=col('#F5F7F9' if state != 'hover' else '#FFFFFF')))
    inset(c, p, 0.28, 1.4, 1.2)
    text(c, label, x + 9, y + h / 2 + cap_h(TF_SB, 11) / 2, TF_SB, 11, col(GRA), sp=0.3)
    if counter:
        text(c, counter, x + w - 22, y + h / 2 + cap_h(TF_M, 9.5) / 2, TF_M, 9.5, col(DIM), align='right')
    chevron(c, x + w - 11, y + h / 2, col(GRA))
    if acc:
        c.drawRRect(rr(x + 3, y + 4, 3.0, h - 8, 1.5), P(color=col(VER)))
        c.drawRRect(rr(x + 3.8, y + 5, 1.4, h - 10, 0.7), P(color=col(acc)))
    if state == 'focus':
        c.drawRRect(rr(x - 2, y - 2, w + 4, h + 4, 5), P(stroke=1.4, color=col(GRA)))


def track(c, x, y, label, option, counter, acc, w=144, h=46):
    text(c, label, x + 1, y + 10, TF_SB, 9.6, col(GRA), sp=0.35)
    field(c, x, y + 16, w, h - 16, option, counter, acc)


def panic(c, x, y, w, h, state='rest'):
    p = bevel(x, y, w, h, 5)
    if state != 'pressed':
        shadow(c, p, 1.8, 2.6, 0.3)
    c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#EE3B4A' if state != 'pressed' else '#C91F2E'), col(ROU), col('#C81F2E')], [0, 0.5, 1])))
    if state != 'pressed':
        c.drawLine(x + 6, y + 1, x + w - 1, y + 1, P(stroke=1, color=col('#ffffff', 0.45)))
    else:
        inset(c, p, 0.5, 1.8, 1.6)
    c.drawPath(p, P(stroke=0.8, color=col('#7E0F1A')))
    text(c, 'PANIC', x + w / 2, y + h / 2 + cap_h(TF_B, 13) / 2, TF_B, 13, col('#ffffff'), align='center', sp=1.4)


def tabs(c, x, y, w, h, names, cur, size=10.5, sp=0.7):
    """Navigation : onglets encastrés dans une glissière du châssis ; l'onglet actif est une pièce de céramique claire en
    relief, soulignée d'un trait graphite (aucune couleur de moteur pour la navigation, aucun aplat sombre)."""
    slot = rpath(x, y, w, h, 4)
    c.drawRRect(rr(x - 0.6, y - 0.5, w + 1.2, h + 1.5, 4.5), P(shader=lin(0, y, 0, y + h + 1, [col(GRA, 0.40), col('#ffffff', 0.95)])))
    c.drawPath(slot, P(color=col('#C5CDD3')))
    inset(c, slot, 0.35, 1.8, 1.4)
    seg = w / len(names)
    for i, n in enumerate(names):
        sx = x + i * seg + 2
        sw = seg - 4
        if i == cur:
            p = bevel(sx, y + 2, sw, h - 4, 3)
            shadow(c, p, 1.4, 2.0, 0.32)
            c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#FFFFFF'), col('#F1F4F6'), col('#E3E8EC')], [0, 0.5, 1])))
            c.drawPath(p, P(stroke=0.8, color=col(GRA, 0.45)))
            c.drawRRect(rr(sx + 8, y + h - 6.2, sw - 16, 2.4, 1.2), P(color=col(GRA)))
            text(c, n, sx + sw / 2, y + (h - 3) / 2 + cap_h(TF_B, size) / 2, TF_B, size, col(GRA), align='center', sp=sp)
        else:
            text(c, n, sx + sw / 2, y + h / 2 + cap_h(TF_SB, size) / 2, TF_SB, size, col(GRA, 0.78), align='center', sp=sp)


def hud(c, x, y, w, h):
    """Afficheur de crête (PEAK HOLD) : verre optique dans une monture de titane."""
    f = bevel(x, y, w, h, 5)
    shadow(c, f, 1.5, 2.4, 0.25)
    titanium(c, f, (x, y, w, h))
    c.drawPath(f, P(stroke=0.8, color=col(GRA, 0.45)))
    g = bevel(x + 3, y + 3, w - 6, h - 6, 3.5)
    smoke(c, g, (x + 3, y + 3, w - 6, h - 6))
    text(c, 'PEAK', x + 14, y + 19, TF_SB, 8.5, col(CER, 0.7), sp=1.0)
    text(c, 'HOLD', x + 14, y + 31, TF_SB, 8.5, col(CER, 0.7), sp=1.0)
    text(c, '−16.9', x + w - 86, y + 29, TF_M, 17, col('#F2F5F7'), align='right')
    text(c, 'dBFS', x + w - 82, y + 29, TF_M, 9, col(CER, 0.7))
    c.drawRRect(rr(x + w - 52, y + 15, 40, 14, 2), P(stroke=0.9, color=col(CER, 0.75)))
    text(c, 'MEAS', x + w - 32, y + 25.3, TF_SB, 8, col(CER, 0.9), align='center', sp=0.8)


def panel(c, x, y, w, h, title, acc, sub=None):
    """Panneau : cadre de titane biseauté, plaque de céramique, marqueur de titre (insert optique), filet."""
    f = bevel(x, y, w, h, 12)
    shadow(c, f, 2.5, 5, 0.22)
    titanium(c, f, (x, y, w, h))
    c.drawPath(f, P(stroke=0.8, color=col(GRA, 0.4)))
    inner = bevel(x + 4, y + 4, w - 8, h - 8, 9.5)
    ceramic(c, inner, (x + 4, y + 4, w - 8, h - 8))
    c.drawPath(inner, P(stroke=0.8, color=col(GRA, 0.3)))
    c.drawPath(bevel(x + 5, y + 5, w - 10, h - 10, 9), P(stroke=0.9, color=col('#ffffff', 0.75)))
    m = skia.Path()
    m.moveTo(x + 14, y + 23); m.lineTo(x + 19, y + 11); m.lineTo(x + 31, y + 11); m.lineTo(x + 26, y + 23); m.close()
    c.drawPath(m, P(color=col(VER)))
    m2 = skia.Path()
    m2.moveTo(x + 17.2, y + 21.2); m2.lineTo(x + 20.6, y + 12.8); m2.lineTo(x + 27.8, y + 12.8); m2.lineTo(x + 24.4, y + 21.2); m2.close()
    c.drawPath(m2, P(color=col(acc)))
    tx = x + 38
    tx += text(c, title, tx, y + 22.5, TF_T, 13.5, col(GRA), sp=1.3)
    if sub:
        tx += 7
        tx += text(c, '//', tx, y + 22.5, TF_T, 13.5, col('#7C8A96'), sp=0.6) + 7
        text(c, sub, tx, y + 22.5, TF_T, 13.5, col(GRA), sp=1.3)
    c.drawLine(x + 12, y + 30, x + w - 12, y + 30, P(stroke=1, color=col(GRA, 0.20)))
    c.drawLine(x + 12, y + 31, x + w - 12, y + 31, P(stroke=1, color=col('#ffffff', 0.85)))


def screen(c, x, y, w, h, acc, kind, badge=True):
    """Écran : verre optique profond dans une monture de titane ; tracé fin et net, grille discrète."""
    f = rpath(x - 3, y - 3, w + 6, h + 6, 6)
    c.drawPath(f, P(shader=lin(0, y - 3, 0, y + h + 3, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    c.drawPath(f, P(stroke=0.7, color=col(GRA, 0.45)))
    g = rpath(x, y, w, h, 4)
    smoke(c, g, (x, y, w, h))
    c.save()
    c.clipPath(g, skia.ClipOp.kIntersect, True)
    for i in range(1, 8):
        c.drawLine(x + w * i / 8, y, x + w * i / 8, y + h, P(stroke=0.5, color=col('#8FB3C2', 0.10)))
    for i in range(1, 4):
        c.drawLine(x, y + h * i / 4, x + w, y + h * i / 4, P(stroke=0.5, color=col('#8FB3C2', 0.10 if i != 2 else 0.22)))
    p = skia.Path()
    for i in range(0, int(w) * 2 + 1):
        u = i / (w * 2)
        if kind == 'fm':
            v = math.sin(u * 4 * math.pi + 2.2 * math.sin(u * 8 * math.pi))
        else:
            v = 0.7 * math.sin(u * 4 * math.pi) + 0.3 * math.sin(u * 12 * math.pi + 1)
        px, py = x + u * w, y + h * 0.58 - v * h * 0.30
        p.moveTo(px, py) if i == 0 else p.lineTo(px, py)
    c.drawPath(p, P(stroke=3.2, color=col(acc, 0.22)))
    c.drawPath(p, P(stroke=1.3, color=col(acc)))
    c.restore()
    c.drawPath(g, P(stroke=0.8, color=col(GRA, 0.6)))
    if not badge:
        return
    c.drawRRect(rr(x + w - 40, y + 6, 34, 12, 2), P(stroke=0.9, color=col(CER, 0.75)))
    text(c, 'MEAS', x + w - 23, y + 15.4, TF_SB, 7.5, col(CER, 0.9), align='center', sp=0.8)


def cap(c, s, x, y):
    text(c, s, x, y, TF_R, 5.6, col(DIM), align='center')


def main():
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas()
    c.scale(S, S)
    c.drawRect(skia.Rect.MakeWH(W, H), P(color=col('#EEF1F3')))
    text(c, 'SUBDESTRUCKT — CYBERNETIC DAY', 40, 44, TF_B, 20, col(GRA), sp=1.2)
    text(c, 'DA-02 · Bibliothèque de composants (proposition, non validée). Tailles réelles du produit, agrandies 2 fois.', 40, 66, TF_R, 12.5, col(DIM))

    def zone(n, title, x, y, w, h):
        d1.section(c, n, title, x, y)
        r = bevel(x, y + 12, w, h, 10)
        c.drawPath(r, P(color=col(CER)))
        grain(c, r, 1, 5)
        c.drawPath(r, P(stroke=1, color=col(GRA, 0.14)))
        c.save()
        c.translate(x, y + 12)
        c.scale(2, 2)

    def end():
        c.restore()

    # 1 — NEXUS : couleurs
    zone(1, 'Potentiomètre NEXUS — identification', 40, 104, 660, 188)
    for i, (lb, v, n, acc) in enumerate([('CUTOFF', '1.00 kHz', 0.62, CYA), ('FM INDEX', '1.00 rad', 0.45, ORA), ('CROSS LVL', '1.00', 1.0, VIO), ('OUT GAIN', '−6.0 dB', 0.7, TIT), ('FINE', '+12 ct', 0.62, CYA)]):
        nexus(c, 12 + i * 64, 6, lb, v, n, acc, bipolar=(lb == 'FINE'))
        cap(c, ['Wavetable', 'FM', 'Core', 'commun (neutre)', 'bipolaire'][i], 44 + i * 64, 88)
    end()
    # 2 — NEXUS : états
    zone(2, 'Potentiomètre NEXUS — états', 720, 104, 680, 188)
    for i, (st, lb2) in enumerate([('normal', 'repos'), ('hover', 'survolé'), ('pressed', 'pressé'), ('mod', 'modulé'), ('inactive', 'sans effet'), ('disabled', 'désactivé')]):
        nexus(c, 6 + i * 55, 6, 'RES' if st != 'mod' else 'CUTOFF', '0.20' if st != 'mod' else '0.50', 0.3 if st != 'mod' else 0.5, CYA, state=st if st != 'mod' else 'normal',
              mod=(0.3, 0.8, 0.68) if st == 'mod' else None, w=54)
        cap(c, lb2, 33 + i * 55, 88)
    end()

    # 3 — sélecteurs
    zone(3, 'Sélecteurs à touche et listes', 40, 330, 660, 188)
    for i, (lb, op, acc) in enumerate([('SYNC', 'OFF', CYA), ('MOD TYPE', 'PM', ORA), ('MODE', 'MIX', VIO)]):
        choice(c, 6 + i * 60, 6, lb, op, acc, w=58)
    cap(c, 'Wavetable · FM · Core', 94, 88)
    track(c, 192, 2, 'WT FILTER TYPE', 'F2 COMB', '3/5', CYA, w=130)
    field(c, 192, 56, 100, 22, 'Normal', None, None)
    cap(c, 'listes (avec compteur, sans compteur)', 257, 88)
    end()

    # 4 — touches
    zone(4, 'Touches — états', 720, 330, 680, 188)
    for i, (st, lb2) in enumerate([('rest', 'repos'), ('hover', 'survolée'), ('pressed', 'pressée'), ('disabled', 'désactivée')]):
        key(c, 10 + i * 66, 10, 58, 26, 'SAVE…' if st != 'disabled' else 'UNDO', state=st, size=10.5)
        cap(c, lb2, 39 + i * 66, 48)
    key(c, 10, 56, 88, 24, 'DRONE', led=False, right='OFF')
    key(c, 106, 56, 88, 24, 'DRONE', led=True, right='ON')
    cap(c, 'touche à état : voyant et texte', 102, 90)
    panic(c, 276, 10, 54, 28)
    panic(c, 276, 52, 54, 28, 'pressed')
    cap(c, 'PANIC', 303, 46)
    cap(c, 'pressé', 303, 90)
    end()

    # 5 — navigation, afficheurs
    zone(5, 'Navigation et afficheurs', 40, 556, 660, 188)
    tabs(c, 8, 6, 297, 29, ['PERFORMANCE', 'SOUND DESIGN', 'ENGINEERING'], 0, size=9.8, sp=0.5)
    hud(c, 8, 44, 230, 44)
    for i, (s_, kw) in enumerate([('1.00 kHz', {}), ('OFF', {}), ('0.20', {'dim': True})]):
        value_window(c, 250, 44 + i * 15.5, 56, 13, s_, **kw)
    end()

    # 6 — panneau et écrans
    zone(6, 'Panneau et écrans', 720, 556, 680, 188)
    panel(c, 8, 4, 324, 86, 'MONITOR', TIT)
    tabs(c, 150, 11, 170, 18, ['SCOPE', 'SPECTRUM'], 0, size=8.5, sp=0.8)
    screen(c, 20, 42, 300, 38, '#F2F5F7', 'wt')
    end()

    # 7 — assemblage témoin à 100 %
    d1.section(c, 7, 'Témoin à taille réelle (100 %) — fragment FM // TONE, commandes réelles', 40, 782)
    c.save()
    c.translate(40, 794)
    panel(c, 0, 0, 480, 276, 'FM', ORA, 'TONE')
    row = [('FM VOLUME', '0.0 dB', 0.75), ('FM INDEX', '1.00 rad', 0.2)]
    for i, (lb, v, n) in enumerate(row):
        nexus(c, 8 + i * 80, 30, lb, v, n, ORA)
    choice(c, 248, 30, 'FB RESET', 'CONTINUOUS', ORA)
    nexus(c, 328, 30, 'FM CHAR', '1.00', 1.0, ORA)
    choice(c, 408, 30, 'MOD TYPE', 'PM', ORA)
    track(c, 8, 112, 'FM FILTER TYPE', 'F4 MODAL', '5/5', ORA)
    for i, (lb, v, n, st) in enumerate([('CUTOFF', '1.00 kHz', 0.62, 'normal'), ('RES', '', 0.2, 'inactive'), ('DECAY', '1.00 s', 0.5, 'normal'), ('BRIGHT', '0.50', 0.5, 'normal')]):
        nexus(c, 168 + i * 80, 112, lb, v, n, ORA, state=st)
    choice(c, 8, 194, 'DST TYPE', 'D2 GLITCH', ORA)
    for i, (lb, v, n) in enumerate([('DST MIX', '1.00', 1.0), ('DST GAIN', '0.0 dB', 0.5), ('SIZE', '250 ms', 0.45), ('SPEED', '1.00 x', 0.5)]):
        nexus(c, 88 + i * 80, 194, lb, v, n, ORA, mod=(0.2, 0.7, 0.55) if lb == 'SIZE' else None)
    choice(c, 408, 194, 'FREEZE', 'OFF', ORA)
    c.restore()
    notes = ['Chaque commande garde sa cellule, son libellé, sa valeur et son geste : seul le dessin change.',
             'Couleur : toujours dans un insert de verre fumé (arc, trait de touche, marqueur de titre) ; aucun noir.',
             'Modulation : plage en trait graphite autour du bouton, valeur effective en point clair dans la gorge.',
             'Paramètre sans effet (capuchon rouge aujourd\'hui) : capuchon ardoise et « OFF » ; le rouge reste à la sécurité.',
             'Désactivé : même forme, sans relief ni couleur, texte atténué.',
             'Touche à état : voyant dans un insert de verre et texte ON / OFF (jamais la couleur seule).',
             'Navigation : onglet actif en céramique claire en relief, souligné de graphite ; aucune couleur de moteur.',
             'Focus clavier : contour graphite. Survol : pièce plus claire et ombre plus longue. Pression : pièce enfoncée.']
    for i, s in enumerate(notes):
        c.drawCircle(566, 812 + i * 24, 2.2, P(color=col(GRA)))
        text(c, s, 578, 816 + i * 24, TF_R, 12.5, col(GRA))
    text(c, 'Le fragment FM // TONE reprend les positions du produit (cellules de 64 x 74 au pas de 80) ; la page complète vient en DA-03.', 566, 1030, TF_R, 11.5, col(DIM))
    surf.makeImageSnapshot().save(sys.argv[1], skia.kPNG)


if __name__ == '__main__':
    main()

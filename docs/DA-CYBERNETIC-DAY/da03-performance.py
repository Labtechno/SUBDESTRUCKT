#!/usr/bin/env python3
# SUBDESTRUCKT — CYBERNETIC DAY — DA-03 : maquette de la page PERFORMANCE à 1440 x 900 (proposition, pour validation).
# Fidélité fonctionnelle : la disposition vient d'un relevé du plugin réel (mode d'essai SBD_R2U_DUMP : perf.json donne
# la place, le libellé, la valeur et l'état de chaque commande de PERFORMANCE R2-T ; dev-2x.png est la capture du plugin
# au même instant). Chaque commande est redessinée à sa place exacte avec la bibliothèque DA-02 (validée le 2026-12-06).
# Les contenus des écrans (PRISM, XY, Core, MONITOR, FM WAVE, crête, autonomie) sont les images réelles du plugin,
# posées dans leur monture : leurs tracés gardent donc les teintes actuelles, proches de la palette (réglage en DA-05).
# Retouche du 2026-12-06 (demande du propriétaire : éviter le noir, contraste plus doux pour les écrans, les afficheurs
# de valeur et tout ce qui est trop noir) : les images des écrans sont reteintées, sans changer leur contenu.
#   --ecrans fume  : verre fumé (ardoise), tracés lumineux        --ecrans clair : verre clair, tracés foncés
# Usage : da03-performance.py releve <sortie.png> [--ecrans fume|clair]   (releve/ : relevé du plugin joint au dossier)
# Dépendances : python3, skia-python, numpy, pillow ; polices dans fonts/ (Inter et Exo 2, licence OFL).
import importlib.util
import json
import sys
from pathlib import Path

import numpy as np
import skia
from PIL import Image as PImage

spec = importlib.util.spec_from_file_location('da02', str(Path(__file__).with_name('da02-composants.py')))
d2 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(d2)
d1 = d2.d1
col, P, lin, text, bevel, shadow, grain = d2.col, d2.P, d2.lin, d2.text, d2.bevel, d2.shadow, d2.grain
ceramic, titanium, glass = d2.ceramic, d2.titanium, d2.glass
CER, TIT, GRA, VER, CYA, ORA, VIO, ROU = d2.CER, d2.TIT, d2.GRA, d2.VER, d2.CYA, d2.ORA, d2.VIO, d2.ROU
TF_R, TF_M, TF_SB, TF_B, TF_T = d2.TF_R, d2.TF_M, d2.TF_SB, d2.TF_B, d2.TF_T
DIM = d2.DIM
W, H, S = 1440, 900, 2.0
BIPOLAR = {'COARSE', 'FINE', 'FDBK', 'BALANCE', 'SHIFT', 'OP1 FINE', 'OP2 FINE', 'OP3 FINE', 'OP4 FINE'}
PLATE_ACC = [('WAVETABLE', CYA), ('FM', ORA), ('SYMBIOTIC CORE', VIO), ('MIX', VIO), ('MACROS', TIT), ('MONITOR', TIT), ('GLOBAL', TIT), ('OUTPUT', TIT)]


def plate_acc(title):
    return next((a for k, a in PLATE_ACC if title.startswith(k)), TIT)


def panel(c, b, title):
    x, y, w, h = b
    acc = plate_acc(title)
    f = bevel(x, y, w, h, 11)
    shadow(c, f, 2.0, 4.0, 0.20)
    titanium(c, f, (x, y, w, h))
    c.drawPath(f, P(stroke=0.8, color=col(GRA, 0.4)))
    inner = bevel(x + 3.5, y + 3.5, w - 7, h - 7, 8.8)
    ceramic(c, inner, (x + 3.5, y + 3.5, w - 7, h - 7))
    c.drawPath(inner, P(stroke=0.8, color=col(GRA, 0.3)))
    c.drawPath(bevel(x + 4.5, y + 4.5, w - 9, h - 9, 8.3), P(stroke=0.9, color=col('#ffffff', 0.75)))
    m = skia.Path()
    m.moveTo(x + 12, y + 21); m.lineTo(x + 16.6, y + 10); m.lineTo(x + 28, y + 10); m.lineTo(x + 23.4, y + 21); m.close()
    c.drawPath(m, P(color=col(VER)))
    m2 = skia.Path()
    m2.moveTo(x + 15, y + 19.3); m2.lineTo(x + 18.1, y + 11.7); m2.lineTo(x + 25, y + 11.7); m2.lineTo(x + 21.9, y + 19.3); m2.close()
    c.drawPath(m2, P(color=col(acc)))
    parts = [p.strip() for p in title.split('//')]
    tx = x + 35
    for i, part in enumerate(parts):
        if i:
            tx += 6
            tx += text(c, '//', tx, y + 20.2, TF_T, 12.5, col('#7C8A96'), sp=0.5) + 6
        tx += text(c, ' '.join(part.split()), tx, y + 20.2, TF_T, 12.5, col(GRA), sp=1.2)
    c.drawLine(x + 11, y + 26, x + w - 11, y + 26, P(stroke=1, color=col(GRA, 0.18)))
    c.drawLine(x + 11, y + 27, x + w - 11, y + 27, P(stroke=1, color=col('#ffffff', 0.85)))


def retint(path, mode):
    """Reteinte la capture du plugin : le fond sombre des écrans devient verre fumé ou verre clair ; les tracés gardent
    leur forme et leur teinte (éclaircie sur le fumé, foncée sur le clair). Contenu inchangé."""
    a = np.asarray(PImage.open(path).convert('RGB')).astype(np.float32) / 255.0
    mx = a.max(axis=2)
    mn = a.min(axis=2)
    cov = np.clip((mx - 0.085) / 0.62, 0, 1)[..., None]          # présence d'un tracé ou d'un texte
    sat0 = np.where(mx > 1e-3, (mx - mn) / np.maximum(mx, 1e-3), 0)
    sat = np.clip((sat0 - 0.12) * 2.6, 0, 1)[..., None]            # tracés colorés : pleine teinte ; textes gris : neutres
    full = (a - mn[..., None]) / np.maximum((mx - mn)[..., None], 1e-3)   # teinte pure (saturation maximale)
    hue = 0.25 + 0.75 * full
    h, w = mx.shape
    yy = np.linspace(0, 1, h, dtype=np.float32)[:, None, None]
    if mode == 'fume':
        bg = np.array([0x45, 0x56, 0x64], np.float32) / 255 * (1 - 0.0 * yy) + np.zeros((h, w, 3), np.float32)
        ink = hue * sat + (1 - sat) * np.array([0.93, 0.95, 0.96], np.float32)
        ink = np.clip(ink, 0, 1)
        out = bg * (1 - cov) + ink * cov
    else:
        bg = np.array([0xEC, 0xF0, 0xF3], np.float32) / 255 + np.zeros((h, w, 3), np.float32)
        dark = np.clip(full * 0.72 - 0.02, 0, 1) * np.array([0.92, 0.80, 0.95], np.float32)                    # teinte foncée dérivée de la couleur de référence
        ink = dark * sat + (1 - sat) * np.array([0x20, 0x2C, 0x36], np.float32) / 255
        out = bg * (1 - cov ** 0.8) + ink * cov ** 0.8
    rgba = np.dstack([(np.clip(out, 0, 1) * 255).astype(np.uint8), np.full((h, w), 255, np.uint8)])
    return skia.Image.fromarray(np.ascontiguousarray(rgba), colorType=skia.kRGBA_8888_ColorType)


def paste(c, dev, b, r=4, mount=3):
    """Écran réel du plugin dans une monture de titane (verre encastré)."""
    x, y, w, h = b
    f = d2.rpath(x - mount, y - mount, w + 2 * mount, h + 2 * mount, r + mount)
    c.drawPath(f, P(shader=lin(0, y - mount, 0, y + h + mount, [col('#8B98A4'), col(TIT), col('#D5DCE1')], [0, 0.5, 1])))
    c.drawPath(f, P(stroke=0.7, color=col(GRA, 0.45)))
    c.save()
    c.clipRRect(d2.rr(x, y, w, h, r), skia.ClipOp.kIntersect, True)
    c.drawImageRect(dev, skia.Rect.MakeXYWH(x * S, y * S, w * S, h * S), skia.Rect.MakeXYWH(x, y, w, h), skia.SamplingOptions(skia.FilterMode.kLinear), None)
    c.drawRect(skia.Rect.MakeXYWH(x, y, w, h * 0.4), P(shader=lin(x, y, x + w * 0.6, y + h * 0.4, [col('#ffffff', 0.05), col('#ffffff', 0.0)])))
    c.restore()
    d2.inset(c, d2.rpath(x, y, w, h, r), 0.35, 2.0, 1.6)
    c.drawRRect(d2.rr(x, y, w, h, r), P(stroke=0.8, color=col(GRA, 0.55)))


def topbar(c, dump, dev):
    # nom du produit : traitement neutre ; le logo sera présenté à part (cahier § 11)
    text(c, 'SUBDESTRUCKT', 14, 27, d2.exo(700), 19, col(GRA), sp=2.2)
    text(c, 'SYMBIOTIC HYBRID SYNTHESIZER', 15, 39, TF_SB, 6.8, col(DIM), sp=1.75)
    for d in dump:
        x, y, w, h = d['b']
        if y > 82:
            continue
        k = d['kind']
        if k == 'button':
            t = d.get('text', '')
            if t == 'PANIC':
                d2.panic(c, x, y + 2, w, h - 4)
            elif t in ('DRONE', 'INSPECTOR'):
                d2.key(c, x + 1, y + 3, w - 2, h - 6, t, led=bool(d.get('on')), right='ON' if d.get('on') else 'OFF', size=10.5)
            elif t in ('‹', '›'):
                d2.key(c, x + 1, y + 3, w - 2, h - 6, '')
                p = skia.Path()
                sg = -1 if t == '‹' else 1
                mx, my = x + w / 2, y + h / 2
                p.moveTo(mx - sg * 2.5, my - 5); p.lineTo(mx + sg * 2.5, my); p.lineTo(mx - sg * 2.5, my + 5)
                cp = P(stroke=1.7, color=col(GRA)); cp.setStrokeCap(skia.Paint.kRound_Cap)
                c.drawPath(p, cp)
            else:
                d2.key(c, x + 1, y + 3, w - 2, h - 6, t, state='disabled' if t in ('UNDO', 'REDO') else 'rest', size=11)
        elif k == 'combo':
            v = d['text']
            if v.startswith('QUALITY'):
                d2.field(c, x, y, w, h, '', None, None)
                tw = text(c, 'QUALITY', x + 8, y + h / 2 + d2.cap_h(TF_SB, 8.5) / 2, TF_SB, 8.5, col(DIM), sp=0.8)
                text(c, v.replace('QUALITY', '').strip(), x + 14 + tw, y + h / 2 + d2.cap_h(TF_SB, 11) / 2, TF_SB, 11, col(GRA), sp=0.3)
            else:
                d2.field(c, x, y, w, h, v, None, None)
        elif k == 'label' and d.get('text'):
            # nom du préréglage : afficheur de verre clair (lecture seule, comme aujourd'hui)
            p = d2.rpath(x, y + 3, w, h - 6, 3)
            c.drawRRect(d2.rr(x - 0.6, y + 2.5, w + 1.2, h - 4.5, 3.5), P(shader=lin(0, y, 0, y + h, [col(GRA, 0.38), col('#ffffff', 0.95)])))
            c.drawPath(p, P(shader=lin(0, y, 0, y + h, [col('#E9EEF1'), col('#F6F8FA')])))
            d2.inset(c, p, 0.22, 1.4, 1.2)
            text(c, d['text'], x + 10, y + h / 2 + d2.cap_h(TF_SB, 12.5) / 2, TF_SB, 12.5, col(GRA), sp=0.2)
        elif k == 'tabs':
            d2.tabs(c, x, y, w, h, d['names'], d['current'], size=9.8, sp=0.5)
        elif k == 'comp' and 'HudDisplay' in d['cls']:
            f = bevel(x, y + 1, w, h - 2, 5)
            shadow(c, f, 1.5, 2.4, 0.22)
            titanium(c, f, (x, y + 1, w, h - 2))
            c.drawPath(f, P(stroke=0.8, color=col(GRA, 0.45)))
            paste(c, dev, (x + 4, y + 5, w - 8, h - 10), r=3, mount=0)


def build(dump, dev):
    surf = skia.Surface(int(W * S), int(H * S))
    c = surf.getCanvas()
    c.scale(S, S)
    # châssis : céramique un ton sous les plaques ; barre : même matière, joint fin dessous
    c.drawRect(skia.Rect.MakeWH(W, H), P(shader=lin(0, 0, 0, H, [col('#D9DFE3'), col('#CBD3D9')])))
    full = skia.Path(); full.addRect(skia.Rect.MakeWH(W, H))
    grain(c, full, 4, 5)
    c.drawLine(0, 82.5, W, 82.5, P(stroke=1, color=col(GRA, 0.22)))
    c.drawLine(0, 83.5, W, 83.5, P(stroke=1, color=col('#ffffff', 0.8)))
    topbar(c, dump, dev)
    plates = [d for d in dump if d['kind'] == 'plate']
    for p in plates:
        panel(c, p['b'], p['title'])

    def acc_at(d):
        dom = d.get('domain', 4)
        if dom == 0:
            return CYA
        if dom == 1:
            return ORA
        if dom == 2:
            return VIO
        if dom == 3:
            return TIT
        x, y, w, h = d['b']
        for p in plates:
            bx, by, bw, bh = p['b']
            if bx <= x + w / 2 <= bx + bw and by <= y + h / 2 <= by + bh:
                return plate_acc(p['title'])
        return TIT

    for d in dump:
        k = d['kind']
        x, y, w, h = d['b']
        if y < 82:
            continue
        if k == 'knob':
            macro = d['label'].startswith('Macro ')
            d2.nexus(c, x, y, '' if macro else d['label'], d['value'], max(0.0, min(1.0, d['norm'])), acc_at(d),
                     state='inactive' if d['inactive'] else 'normal', bipolar=d['label'] in BIPOLAR, w=w, h=h)
        elif k == 'choice':
            d2.choice(c, x, y, d['label'], d['option'], acc_at(d), w=w, h=h)
        elif k == 'track':
            d2.track(c, x, y, d['label'], d['option'], f"{d['index'] + 1}/{d['count']}", acc_at(d), w=w, h=h)
        elif k in ('prism', 'carrier', 'xy', 'core'):
            paste(c, dev, d['b'])
        elif k == 'comp' and 'ScopeView' in d['cls']:
            paste(c, dev, d['b'])
        elif k == 'comp' and 'GhostCell' in d['cls']:
            d2.nexus(c, x, y, 'FM FDBK', '—', 0.0, ORA, state='disabled', w=w, h=h)
        elif k == 'modesel':
            d2.tabs(c, x, y + 1, w, h - 2, ['SCOPE', 'SPECTRUM'], d['index'], size=9.2, sp=0.9)
        elif k == 'label' and d['title'].startswith('Macro name'):
            text(c, d['text'], x + w / 2, y + h / 2 + d2.cap_h(TF_SB, 9.6) / 2, TF_SB, 9.6, col(GRA), align='center', sp=0.35)
    return surf.makeImageSnapshot()


def main():
    src = Path(sys.argv[1])
    mode = sys.argv[sys.argv.index('--ecrans') + 1] if '--ecrans' in sys.argv else 'fume'
    dump = json.load(open(src / 'perf.json'))
    dev = retint(src / 'dev-2x.png', mode)
    build(dump, dev).save(sys.argv[2], skia.kPNG)


if __name__ == '__main__':
    main()

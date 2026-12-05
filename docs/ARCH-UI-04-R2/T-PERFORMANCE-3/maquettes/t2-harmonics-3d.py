# R2-T : maquette n° 2, WAVE › HARMONICS dans un esprit de modélisation 3D (remontée n° 8). Dessin hors plugin, au
# format du cadre agrandi d'un tiers (452 x 205 à 1440 x 900, rendu ici en x2). Données de démonstration : la forme
# jouée d'une banque en dent de scie et ses harmoniques 1 à 16 (amplitude 1/k), comme dans le cadre actuel.
# Usage : python3 t2-harmonics-3d.py  (écrit t2-harmonics-3d.png)
import math
from PIL import Image, ImageDraw, ImageFilter, ImageFont

S = 2
W, H = 452 * S, 205 * S
BG_TOP, BG_BOT = (16, 22, 26), (9, 12, 15)
WT = (92, 226, 203)
F = "/usr/share/fonts/opentype/inter/Inter-SemiBold.otf"
FM_ = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"

img = Image.new("RGB", (W, H))
d = ImageDraw.Draw(img, "RGBA")
for y in range(H):  # fond : verre sombre, léger dégradé
    t = y / H
    d.line([0, y, W, y], fill=tuple(int(a + (b - a) * t) for a, b in zip(BG_TOP, BG_BOT)))

# caméra : vue de 3/4, perspective ; x = phase (0..1), y = amplitude, z = rang de l'harmonique
yaw, pitch, dist, fov = math.radians(30), math.radians(20), 5.6, 2.4


def proj(x, y, z):
    x, y, z = (x - 0.5) * 2.4, y * 0.46, (z - 0.45) * 1.9
    cx, sx = math.cos(yaw), math.sin(yaw)
    x, z = x * cx - z * sx, x * sx + z * cx
    cp, sp = math.cos(pitch), math.sin(pitch)
    y, z = y * cp - z * sp, y * sp + z * cp
    z += dist
    f = fov / z
    return W * 0.47 + x * f * W * 0.37, H * 0.53 - y * f * W * 0.37, z


# sol quadrillé en perspective (plan y = -1), lignes plus pâles au loin
for i in range(0, 21):
    u = i / 20
    a = proj(u, -1.05, 0.0), proj(u, -1.05, 1.05)
    d.line([a[0][:2], a[1][:2]], fill=(70, 96, 104, 70 if i % 5 else 120), width=S)
for j in range(0, 17):
    v = j / 16 * 1.05
    a = proj(0, -1.05, v), proj(1, -1.05, v)
    d.line([a[0][:2], a[1][:2]], fill=(70, 96, 104, 70 if j % 4 else 120), width=S)


def curve(k, n=220):
    pts = []
    for i in range(n + 1):
        ph = i / n
        if k == 0:  # forme jouée (dent de scie limitée à 16 harmoniques)
            y = sum(math.sin(2 * math.pi * m * ph) / m for m in range(1, 17)) * 0.46
        else:
            y = math.sin(2 * math.pi * k * ph) / k * 1.1
        pts.append((ph, y))
    return pts


layers = []
for k in range(16, -1, -1):  # du fond vers l'avant : peintre
    z = 0.06 + k / 16 * 0.95 if k else 0.0
    layers.append((k, z))

glow = Image.new("RGBA", (W, H), (0, 0, 0, 0))
gd = ImageDraw.Draw(glow, "RGBA")
for k, z in layers:
    pts3 = curve(k)
    p2 = [proj(x, y, z) for x, y in pts3]
    depth = sum(p[2] for p in p2) / len(p2)
    near = max(0.0, min(1.0, (6.2 - depth) / 2.4))  # 1 devant, 0 au fond
    # reflet sur le sol (courbe écrasée, très pâle)
    refl = [proj(x, -1.05 - 0.25 * (y + 1.0) * 0.0 - 0.0, z) for x, y in pts3]
    sh = [proj(x, -1.05, z) for x, y in pts3]
    d.line([p[:2] for p in sh], fill=(92, 226, 203, int(18 + 22 * near)), width=S)
    # tube : trait large sombre (ombre), trait coloré, liseré clair (reflet spéculaire)
    w_main = (4.2 if k == 0 else 1.2 + 2.2 * near) * S
    col = tuple(int(c * (0.35 + 0.65 * near)) for c in WT)
    if k == 0:
        col = (150, 255, 236)
    d.line([p[:2] for p in p2], fill=(4, 8, 10, 200), width=int(w_main + 2 * S))
    d.line([p[:2] for p in p2], fill=col + (255,), width=int(w_main))
    hl = [(p[0], p[1] - w_main * 0.28) for p in p2]
    d.line(hl, fill=(235, 255, 250, int(60 + 120 * near)), width=max(1, int(w_main * 0.25)))
    if k == 0:
        gd.line([p[:2] for p in p2], fill=(92, 226, 203, 150), width=int(10 * S))

img = Image.alpha_composite(img.convert("RGBA"), glow.filter(ImageFilter.GaussianBlur(6 * S))).convert("RGB")
d = ImageDraw.Draw(img, "RGBA")  # image RGB : les couleurs RGBA se mélangent

# plan lumineux de la position jouée (X), qui traverse les couches
px = 0.62
q = [proj(px, -1.05, -0.05), proj(px, 1.25, -0.05), proj(px, 1.25, 1.05), proj(px, -1.05, 1.05)]
d.polygon([p[:2] for p in q], fill=(92, 226, 203, 26), outline=(150, 255, 236, 110))
d.text((q[1][0] + 4 * S, q[1][1]), "X 0.62", font=ImageFont.truetype(FM_, 9 * S), fill=(170, 255, 240, 220), anchor="ls")

# numéros des couches (1, 4, 8, 16) au bord gauche
for k in (1, 4, 8, 16):
    z = 0.06 + k / 16 * 0.95
    p = proj(-0.02, 0.0, z)
    d.text((p[0] - 3 * S, p[1]), "H%d" % k, font=ImageFont.truetype(FM_, 8 * S), fill=(120, 170, 175, 200), anchor="rm")

# repère d'axes (coin bas gauche) et indication de caméra
ox, oy = 26 * S, H - 26 * S
for (dx, dy, c, t) in [(18, 0, (230, 90, 80), "X"), (0, -18, (120, 210, 110), "Y"), (-11, 9, (100, 150, 240), "Z")]:
    d.line([ox, oy, ox + dx * S, oy + dy * S], fill=c + (255,), width=2 * S)
    d.text((ox + dx * S * 1.3, oy + dy * S * 1.3), t, font=ImageFont.truetype(F, 8 * S), fill=c + (255,), anchor="mm")
f = ImageFont.truetype(F, 8 * S)
d.text((W - 8 * S, H - 9 * S), "glisser : tourner · molette : zoom · double-clic : vue de face", font=f, fill=(140, 160, 168, 220), anchor="rs")
d.text((10 * S, 12 * S), "WAVE  ›  HARMONICS", font=ImageFont.truetype(F, 10 * S), fill=(220, 228, 233), anchor="lm")
img = img.resize((W // S, H // S), Image.LANCZOS)
big = img.resize((W, H), Image.LANCZOS)  # agrandie pour la lecture sur téléphone
big.save("t2-harmonics-3d.png")
print("t2-harmonics-3d.png")

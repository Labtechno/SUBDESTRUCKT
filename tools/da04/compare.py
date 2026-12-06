"""Comparer deux rendus indépendants aux coordonnées DA-03, en pixels Retina natifs."""
import argparse
import csv
import json
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFont, ImageStat


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("references", type=Path)
    parser.add_argument("resultats", type=Path)
    args = parser.parse_args()
    ref = Image.open(args.references / "DA-03-MAQUETTE-PERFORMANCE-VALIDEE.png").convert("RGB")
    lab = Image.open(args.resultats / "prototype-2x.png").convert("RGB")
    if lab.size != ref.size or lab.size != (2880, 1800):
        parser.error("Les deux images doivent mesurer 2880 × 1800.")
    entries = json.loads((args.references / "releve" / "perf.json").read_text())

    def box(**fields):
        (entry,) = [row for row in entries if all(row.get(k) == v for k, v in fields.items())]
        return entry["b"]

    x, y, w, _ = box(title="FM  //  TONE")
    a, b, _, _ = box(title="WT Level")
    sx, sy, _, _ = box(kind="xy")
    crops = [
        ("Panneau · FM", (x, y, 184, 28)),
        ("NEXUS · LEVEL", box(title="WT Level")),
        ("Valeur seule", (a+7, b+56, 50, 16)),
        ("Sans effet", box(title="FLT WT Resonance")),
        ("Sélecteur", box(title="WT Sync")),
        ("Liste", box(title="FLT WT Type")),
        ("Action", box(title="PRESETS")),
        ("Touche à état", box(title="Drone (hold gate)")),
        ("Sécurité", box(title="PANIC")),
        ("Onglets", box(kind="tabs")),
        ("Verre · bord XY", (sx-3, sy+65, 20, 46)),
    ]
    title = ImageFont.truetype(str(args.references / "fonts" / "Inter-SemiBold.ttf"), 21)
    label = ImageFont.truetype(str(args.references / "fonts" / "Inter-Medium.ttf"), 18)
    width = max(r[2] for _, r in crops)*2
    left, gap, top = 186, 28, 54
    height = top + sum(2*r[3] + 16 for _, r in crops)
    sheet = Image.new("RGB", (left+2*width+gap+24, height), "#EDF1F3")
    draw = ImageDraw.Draw(sheet)
    for i, name in enumerate(("DA-03 · référence", "DA-04 · JUCE")):
        draw.text((left+i*(width+gap), 15), name, fill="#202C36", font=title)

    with (args.resultats / "ecarts.csv").open("w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["composant", "x_points", "y_points", "largeur_points", "hauteur_points", "erreur_absolue_moyenne_RVB_sur_255"])
        for name, (x, y, w, h) in crops:
            coords = (2*x, 2*y, 2*(x+w), 2*(y+h))
            first, second = ref.crop(coords), lab.crop(coords)
            mean = sum(ImageStat.Stat(ImageChops.difference(first, second)).mean)/3
            writer.writerow([name, x, y, w, h, round(mean, 3)])
            draw.text((16, top+h), name, font=label, fill="#202C36", anchor="lm")
            sheet.paste(first, (left, top))
            sheet.paste(second, (left+width+gap, top))
            top += 2*h + 16
    sheet.save(args.resultats / "comparaison.png")


if __name__ == "__main__":
    main()

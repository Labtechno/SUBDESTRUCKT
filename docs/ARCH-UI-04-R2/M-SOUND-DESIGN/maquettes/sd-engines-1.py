# Maquette de SOUND DESIGN > ENGINES n° 1 (R2-M, INC-14) : WAVETABLE et FM / PM sans sous-onglets ; CROSS passe sur sa
# propre page (voir sd-cross-1.py). Dessin hors plugin, échelle 1440 x 900 : zones, tailles et nombre de commandes.
from _base import *

top_bar()
sub_nav(["ENGINES", "CROSS", "PROCESS", "MODULATION"], 0, TEAL)


def grid(x, y, items, accent, cols, px=78, py=78):
    for k, it in enumerate(items):
        xx, yy = x + (k % cols) * px, y + (k // cols) * py
        if it is None:
            continue
        lab, val, kind = it if len(it) == 3 else (it[0], it[1], "k")
        if kind == "c":
            chooser2(xx + 2, yy, lab, val)
        else:
            knob(xx, yy, lab, val, accent)
    return y + ((len(items) + cols - 1) // cols) * py


# ---- WAVETABLE : 29 commandes en 7 sections, une colonne
wx, wy, ww, wh = 10, 120, 334, 772
plate(wx, wy, ww, wh, "WAVETABLE", TEAL)
rect(wx + 10, wy + 28, ww - 20, 24, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
text(wx + 18, wy + 40, "Saw (b5)", font(9.5, True), TXT, "lm")
drop(wx + ww - 20, wy + 40)
y = wy + 60
for title, items in [
    ("Position et niveau", [("X", "0.00"), ("Y", "0.00"), ("Z", "0.00"), ("LVL", "0.50")]),
    ("Hauteur et lecture", [("COARSE", "0 st"), ("FINE", "0 ct"), ("INTERP", "CUBIC", "c"), ("RENDER", "CLEAN", "c")]),
    ("Bords et morphing", [("X BOUND", "CLAMP", "c"), ("Y BOUND", "CLAMP", "c"), ("X MORPH", "LIN", "c"), ("Y MORPH", "LIN", "c")]),
    ("Phase et synchro", [("PH MODE", "FREE", "c"), ("PHASE", "0.00"), ("SYNC", "OFF", "c"), ("SRC", "OP1", "c")]),
    ("Caractère et Z", [("CHAR", "0.00"), ("PROFILE", "WARM", "c"), ("ORDER", "A→B", "c"), ("KEEP F0", "ON", "c"),
                        ("GAIN CMP", "ON", "c")]),
    ("Transformation ZA", [("TYPE", "TILT", "c"), ("DEPTH", "0.00"), ("CURVE", "LIN", "c"), ("SHAPE", "0.00")]),
    ("Transformation ZB", [("TYPE", "SHIFT", "c"), ("DEPTH", "0.00"), ("CURVE", "LIN", "c"), ("SHAPE", "0.00")]),
]:
    section(wx + 12, y, ww, title)
    y = grid(wx + 8, y + 14, items, TEAL, 4, 80, 76)

# ---- FM / PM : quatre opérateurs côte à côte (18 commandes chacun), matrice 4 x 4 et réglages communs
fx, fy, fw, fh = 352, 120, 1078, 772
plate(fx, fy, fw, fh, "FM / PM", ORANGE)
rect(fx + 10, fy + 28, 420, 24, fill=(34, 38, 44), outline=(96, 104, 116), r=3)
text(fx + 18, fy + 40, "TOPOLOGY : 2 → 1, 4 → 3 → 1", font(9.5, True), TXT, "lm")
drop(fx + 418, fy + 40)
op_items = lambda n: [("LVL", "0.50"), ("RATIO", "1.00"), ("TUNING", "RATIO", "c"),
                      ("COARSE", "0 st"), ("FINE", "0 ct"), ("FIXED", "440 Hz"),
                      ("OFFSET", "0.00 Hz"), ("WAVE", "SINE", "c"), ("CHAR", "0.00"),
                      ("WT X", "0.00"), ("WT Y", "0.00"), ("PAN", "0.00"),
                      ("MOD", "PM", "c"), ("COUPL.", "DC", "c"), ("PH MODE", "FREE", "c"),
                      ("SYNC", "OFF", "c"), ("MUTE", "OFF", "c"), ("ENABLE", "ON", "c")]
for n in range(4):
    ox = fx + 10 + n * 204
    rect(ox, fy + 62, 196, 22, fill=(30, 33, 39), r=3)
    rect(ox + 6, fy + 67, 3, 12, fill=ORANGE)
    text(ox + 14, fy + 73, f"OP{n + 1}", font(10, True), TXT, "lm")
    grid(ox - 2, fy + 92, op_items(n), ORANGE, 3, 66, 78)
# matrice : ligne = source, colonne = destination (diagonale = réinjection)
mx = fx + 10 + 4 * 204 + 6
section(mx, fy + 62, 250, "Matrice (source → destination)")
for r in range(4):
    for c in range(4):
        knob(mx + c * 62 - 2, fy + 82 + r * 78, f"{r + 1}→{c + 1}", "0.00", ORANGE)
section(mx, fy + 82 + 4 * 78 + 6, 250, "Commun")
knob(mx - 2, fy + 82 + 4 * 78 + 22, "CHAR M", "0.00", ORANGE)
chooser2(mx + 62, fy + 82 + 4 * 78 + 22, "FB RESET", "NOTE")
# place restante sous les opérateurs
by = fy + 92 + 6 * 78 + 8
rect(fx + 10, by, 4 * 204 - 8, fy + fh - by - 10, outline=(70, 76, 86), r=4)
text(fx + 10 + (4 * 204 - 8) / 2, by + (fy + fh - by - 10) / 2 - 8, "libre : réseau FM modifiable sur place (étape 4, INC-05)",
     font(10), DIM, "mm")
text(fx + 10 + (4 * 204 - 8) / 2, by + (fy + fh - by - 10) / 2 + 10,
     "ou aperçu de l'onde de chaque opérateur", font(9), DIM, "mm")
save(sys.argv[1] if len(sys.argv) > 1 else "sd-engines-1-1440x900.png")

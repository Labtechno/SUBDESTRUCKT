#!/bin/bash
# INV-01. Vérifier les producteurs, le collecteur et la barrière sur des copies.
set -euo pipefail
python3 -B - <<'PY'
import contextlib
from io import StringIO
from pathlib import Path
import re
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, "tests/t5")
import render
import run

inv = Path("tests/expected_results.txt")
listed = [line.split()[1] for line in inv.read_text().splitlines() if line.startswith("t5 ")]
cpp = (run.HERE / "Main.cpp").read_text()
produced = re.findall(r'^\s*\{\s*"(T5-[A-Z0-9-]+)"\s*,', cpp, re.M)
ids = [render.CRITERION, *produced]
if len(set(ids)) != 10 or sorted(ids) != sorted(listed) or len(ids) != 10:
    sys.exit(f"INV-01 t5 : producteurs {ids}, inventaire {listed}")


def journal(name, lines, failures, truncated=False):
    n = len(lines)
    summary = f"{name} : {n} controles, {failures} echecs, {n} criteres rapportes\n"
    return "".join(lines) + ("" if truncated else summary)


def exercise(root, mode):
    rows = [f"RESULT {key} PASS simulation\n" for key in ids]
    code = failed = 0
    if mode == "absence":
        rows.pop()
    elif mode == "ajout":
        rows.append("RESULT T5-EXTRA-01 PASS simulation\n")
    elif mode == "doublon":
        rows.append(rows[-1])
    elif mode == "échec":
        rows[-1] = rows[-1].replace(" PASS ", " FAIL ")
        code = failed = 1
    elif mode == "signal":
        code = -15
    elif mode == "code":
        code = 1
    truncated = mode == "troncature"
    logs = {"t5_render": journal("t5_render", rows[:1], 0),
            "t5_audio": journal("t5_audio", rows[1:4], 0),
            "t5_ui": journal("t5_ui", rows[4:], failed, truncated)}

    def simulate(name, stdout, stderr, timeout):
        stdout.write(logs[name].encode())
        return subprocess.CompletedProcess(name, code if name == "t5_ui" else 0)

    # Les synthèses restent cohérentes même en cas d'ajout, absence ou doublon.
    # Le collecteur doit refuser ces journaux avant la barrière.
    merged = StringIO()
    with patch.object(subprocess, "run", simulate), contextlib.redirect_stdout(merged):
        try:
            rc = run.collect(root, [(name, name) for name in logs])
        except ValueError:
            rc = 2
    expected = {"normal": 0, "échec": 1, "signal": 143}.get(mode, 2)
    syntheses = re.findall(r"^t5_tests : .*", merged.getvalue(), re.M)
    if rc != expected or len(syntheses) != int(rc in (0, 1)):
        sys.exit(f"Collecteur t5 {mode} : code {rc}, journal {merged.getvalue()}")

    # Éprouver séparément le motif de chaque refus sur la barrière intacte.
    path = root / "test.log"
    path.write_text(merged.getvalue() if rc in (0, 1) else journal("t5_tests", rows, failed, truncated))
    gate = subprocess.run(["bash", "tools/check_results.sh", inv, "tests/known_failures.txt",
                           f"t5={path}:{143 if code < 0 else code}"], text=True, stdout=subprocess.PIPE)
    if gate.returncode != int(mode != "normal") or modes[mode] not in gate.stdout:
        sys.exit(f"Barrière t5 {mode} : {gate.stdout}")


modes = {"normal": "BARRIERE : PASS", "absence": "resultats obligatoires absents",
         "ajout": "resultats hors inventaire", "doublon": "resultats dupliques",
         "échec": "ECHEC NON ATTENDU (t5)", "signal": "terminaison par signal",
         "troncature": "ligne de synthese absente", "code": "code 1 sans controle en echec"}
with tempfile.TemporaryDirectory() as work:
    for mode in modes:
        exercise(Path(work), mode)
print(f"INV-01 t5 : {len(ids)} identifiants, journal valide et sept refus vérifiés")
PY

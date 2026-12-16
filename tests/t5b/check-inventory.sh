#!/bin/bash
# INV-01. Vérifier indépendamment identité des producteurs, collecteur et barrière.
set -euo pipefail
python3 -B - <<'PY'
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, "tests/t5b")
import run

inventory = Path("tests/expected_results.txt")
listed = [s.split()[1] for s in inventory.read_text().splitlines() if s.startswith("t5b ")]
expected = run.ids(run.AUDIO + run.EDITOR + run.RENDER + ("CPU",))
if len(expected) != 17 or len(set(expected)) != 17 or sorted(listed) != sorted(expected):
    sys.exit("inventaire T5b incorrect")
for path, group in (("Audio.cpp", run.AUDIO), ("Editor.cpp", run.EDITOR)):
    source = (run.HERE / path).read_text()
    produced = re.findall(r'"(T5B-[A-Z0-9-]+-01)"', source)
    if sorted(produced) != sorted(run.ids(group)):
        sys.exit(f"producteurs {path} : {sorted(produced)}")

checks = {"normal": "BARRIERE : PASS", "absence": "resultats obligatoires absents",
          "doublon": "resultats dupliques", "ajout": "resultats hors inventaire",
          "troncature": "ligne de synthese absente", "signal": "terminaison par signal",
          "sortie": "code 1 sans controle en echec", "échec": "ECHEC NON ATTENDU (t5b)"}
with tempfile.TemporaryDirectory() as work:
    path = Path(work) / "t5b.log"
    for mode, reason in checks.items():
        rows = [f"RESULT {key} PASS exemple" for key in expected]
        if mode == "absence":
            rows.pop()
        if mode == "doublon":
            rows.append(rows[0])
        if mode == "ajout":
            rows.append("RESULT T5B-EXTRA-01 PASS exemple")
        failed = int(mode == "échec")
        code = {"signal": 143, "sortie": 1}.get(mode, failed)
        if failed:
            rows[-1] = rows[-1].replace(" PASS ", " FAIL ")
        if mode != "troncature":
            rows.append(f"t5b_tests : {len(rows)} controles, {failed} echecs, {len(rows)} criteres rapportes")
        log = "\n".join(rows) + "\n"
        try:
            values = run.validate("t5b_tests", log, code, listed)
        except ValueError:
            if mode in ("normal", "échec"):
                raise
        else:
            if mode not in ("normal", "échec") or sum(v[0] == "FAIL" for v in values.values()) != failed:
                sys.exit(f"collecteur T5b incorrect pour {mode}")
        path.write_text(log)
        gate = subprocess.run(["bash", "tools/check_results.sh", inventory, "tests/known_failures.txt",
                               f"t5b={path}:{code}"], text=True, stdout=subprocess.PIPE)
        if gate.returncode != int(mode != "normal") or reason not in gate.stdout:
            sys.exit(f"{mode} : {gate.stdout}")
print("INV-01 t5b : 17 critères, un journal conforme et sept anomalies détectées")
# Rejouer uniquement le bilan Python de l'étape C sur des copies synthétiques.
# La barrière brute reste rouge pour les deux FAIL même quand le Mac doit sortir 2.
launcher = Path("tools/passage-mac/passage-mac.sh").read_text()
start = "python3 - > \"$results\" 2> out/diagnostic.txt <<'PY' || rc=$?\n"
if launcher.count(start) != 1 or "\nPY\n" not in launcher.split(start)[1]:
    sys.exit("bilan Mac introuvable")
verdict = launcher.split(start)[1].split("\nPY\n", 1)[0]
scopes = {}
for line in inventory.read_text().splitlines():
    if line and not line.startswith("#"):
        scope, key = line.split()
        scopes.setdefault(scope, []).append(key)

case = "48000-64-Init-vide"
uncertain = f"mesure non concluante ['{case} six essais imprécis']"
origin, mirror = "T2-CPU-01", "T5B-CPU-01"
echo = origin + " " + uncertain
technical = "erreur technique, durée ajoutée supérieure à 12 minutes"
over = case + " FAIL valide"
bad = "48000-64-CrossMetal-charge témoin mal jugé"
checks = [
    ("normal", {}, 0),
    ("non concluant concordant", {origin: uncertain, mirror: echo}, 2),
    ("historique isolé", {origin: uncertain}, 1),
    ("bilan isolé", {mirror: echo}, 1),
    ("motif divergent", {origin: uncertain, mirror: echo.replace("Init", "CrossMetal")}, 1),
    ("erreur technique", {origin: technical, mirror: origin + " " + technical}, 1),
    ("dépassement valide", {origin: over, mirror: origin + " " + over}, 1),
    ("témoin mal jugé", {"CPU-NEG-01": bad, mirror: "CPU-NEG-01 " + bad}, 1),
    ("autre refus", {origin: uncertain, mirror: echo, "T5B-HOST-01": "échec hôte"}, 1),
    ("synthèse erronée", {}, 1),
]
with tempfile.TemporaryDirectory() as work:
    root = Path(work)
    out = root / "out"
    out.mkdir()
    (root / "tests").mkdir()
    for source in (inventory, Path("tests/known_failures.txt")):
        (root / source).write_bytes(source.read_bytes())
    (root / "reference").write_text("État Mac = {}\n")
    (out / "host.log").write_text("".join(f"RESULT {k} PASS exemple\n" for k in ("G-20a", "G-20", "G-22", "G-21", "G-19h"))
                                  + "host_tests : 5 controles, 0 echecs, 5 criteres rapportes\n")
    (out / "host_exit.txt").write_text("0\n")
    (out / "annexes.log").write_text("RESULT INV-01 PASS exemple\nRESULT FM-INTERACTIONS PASS exemple\n")
    for mode, failed, expected_code in checks:
        args = []
        for scope, keys in scopes.items():
            lines = [f"RESULT {k} FAIL {failed[k]}" if k in failed else f"RESULT {k} PASS exemple" for k in keys]
            failures = sum(k in failed for k in keys)
            count = 16 if mode == "synthèse erronée" and scope == "t5b" else len(keys)
            lines.append(f"{scope}_tests : {count} controles, {failures} echecs, {len(keys)} criteres rapportes")
            log = out / (scope + "_tests.log")
            log.write_text("\n".join(lines) + "\n")
            code = int(failures > 0)
            (out / (scope + "_exit.txt")).write_text(f"{code}\n")
            args.append(f"{scope}={log}:{code}")
        gate = subprocess.run(["bash", "tools/check_results.sh", inventory, "tests/known_failures.txt", *args],
                              stdout=subprocess.PIPE, text=True)
        if gate.returncode != int(bool(failed)):
            sys.exit(f"{mode} : barrière brute incohérente\n{gate.stdout}")
        (out / "gate.log").write_text(gate.stdout)
        (out / "gate_exit.txt").write_text(f"{gate.returncode}\n")
        result = subprocess.run([sys.executable, "-B", "-"], cwd=root, input=verdict, text=True, stdout=subprocess.PIPE,
                                env=dict(os.environ, REFERENCE="0", BASELINE="reference"))
        expected_text = ("État Mac =", "Blocage ", "CPU non concluant ")[expected_code]
        if result.returncode != expected_code or expected_text not in result.stdout:
            sys.exit(f"{mode} : bilan Mac incorrect, code {result.returncode}\n{result.stdout[-1000:]}")
print("INV-01 t5b : bilan Mac sur copies, codes 0 et 2 vérifiés, huit refus supplémentaires")
PY

"""Exécuter les producteurs T5 et agréger leurs seuls résultats vérifiés."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent


def validate(name, log, code):
    results, summaries = [], []
    failures = 0
    for line in log.splitlines():
        if line.startswith("RESULT "):
            match = re.fullmatch(r"RESULT (T5-[A-Z0-9-]+) (PASS|FAIL) (.+)", line)
            if not match or summaries:
                raise ValueError(f"{name} résultat mal formé ou après synthèse : {line}")
            results.append(line)
            failures += match[2] == "FAIL"
        elif line.startswith("t5_") and " : " in line:
            summaries.append(line)
    count = len(results)
    expected = f"{name} : {count} controles, {failures} echecs, {count} criteres rapportes"
    if not count or summaries != [expected]:
        raise ValueError(f"{name} synthèse attendue {expected!r}, lu {summaries!r}")
    if code != int(failures > 0):
        raise ValueError(f"{name} code {code} incohérent pour {failures} échec(s)")
    return results, failures


def collect(out, commands):
    out.mkdir(parents=True, exist_ok=True)
    ids, failures = [], 0
    for name, command in commands:
        path = out / f"{name}.log"
        status = out / f"{name}_exit.txt"
        with path.open("wb") as stream:
            # Surveiller un blocage de T5-RT-01 hors du processus audio.
            timeout = 300 if name in ("t5_audio", "t5_ui") else None
            try:
                code = subprocess.run(command, stdout=stream, stderr=subprocess.STDOUT, timeout=timeout).returncode
            except subprocess.TimeoutExpired:
                status.write_text("124\n")
                print(f"{name} interrompu après {timeout} s, journal {path}", file=sys.stderr)
                return 124
        # Conserver aussi les codes négatifs de subprocess (signal).
        status.write_text(f"{code}\n")
        print(f"{name} code {code}, journal {path}")
        if code < 0:
            return 128 - code
        results, failed = validate(name, path.read_text(), code)
        for result in results:
            print(result, flush=True)
            ids.append(result.split()[1])
        failures += failed

    inventory = (HERE.parent / "expected_results.txt").read_text().splitlines()
    expected = [line.split()[1] for line in inventory if line.startswith("t5 ")]
    if len(set(ids)) != len(ids) or sorted(ids) != sorted(expected):
        raise ValueError(f"inventaire t5 attendu {expected}, lu {ids}")
    print(f"t5_tests : {len(ids)} controles, {failures} echecs, {len(ids)} criteres rapportes")
    return int(failures > 0)


def main():
    if len(sys.argv) != 6:
        sys.exit("usage : run.py <build> <sorties> <référence T2> <référence T3> <référence T5>")
    build, out = map(Path, sys.argv[1:3])
    commands = [("t5_render", [sys.executable, HERE / "render.py", *sys.argv[1:]])]
    commands.append(("t5_audio", [build / "tests" / "t5" / "t5_audio"]))
    try:
        out.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory() as work:
            base = Path(work)
            pixels = base / "reference.argb"
            with (out / "t5_pixels.log").open("wb") as stream:
                status = subprocess.run([Path(sys.argv[5]) / "t5_pixels", base / "ref", pixels],
                                        stdout=stream, stderr=subprocess.STDOUT).returncode
            (out / "t5_pixels_exit.txt").write_text(f"{status}\n")
            if status or not pixels.is_file() or not pixels.stat().st_size:
                raise ValueError(f"témoin des commandes historiques indisponible, code {status}")
            commands.append(("t5_ui", [build / "tests" / "t5" / "t5_ui", base / "ui", pixels]))
            try:
                return collect(out, commands)
            finally:
                # Conserver même les captures et mesures d'un passage refusé.
                evidence = base / "ui" / "preuves"
                if evidence.is_dir():
                    shutil.copytree(evidence, out / "preuves")
    except (OSError, ValueError) as error:
        # Pas de synthèse globale en cas d'interruption ou de journal invalide.
        print(f"Collecte T5 interrompue : {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())

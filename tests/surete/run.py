"""Banc privé. Deux exports Release avec tests/surete/drivers.cmake, T2_CANDIDATE=ON.
SURETE_REFERENCE=ON pour 63bdc55e uniquement. Conserver les sorties hors dépôt.
"""
import argparse
import itertools
import platform
import struct
import subprocess
import sys
from hashlib import sha256
from pathlib import Path
from time import monotonic
from types import SimpleNamespace

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root / "tests/tensor-integration"))
import compare as judge

check = judge.require
base = "63bdc55eb94fc5fdaa8e1db4b3a09ae9a5ad2cca"
authorized = set("""
plugin/PluginProcessor.cpp
plugin/PluginProcessor.h
plugin/OutputSafety.h
tests/t5b/Editor.cpp
tests/surete/drivers.cmake
tests/surete/run.py
tests/surete/Audio.cpp
tests/surete/Etat.cpp
tests/surete/TempsReel.cpp
tests/tensor-integration/drivers.cmake
tests/tensor-integration/render.cpp
tests/t5b/Render.cpp
tests/surete/ObservationSortie.h
tests/tensor-integration/compare.py
tests/t5b/run.py
tests/wrapper/TensorProjectTests.cpp
tests/t5/Main.cpp
""".split())


def scope(s2):
    def git(*args):
        return subprocess.check_output(["git", *args], cwd=root, text=True).splitlines()

    allowed = authorized.copy()
    if s2:
        allowed.update(("source/engine/Engine.h", "source/engine/Engine.cpp", "source/engine/Telemetry.h",
                        "ui/u1/Process.inc", "tests/wrapper/B206Tests.cpp", "tests/surete/Affichage.cpp"))
    # Les deux mises à jour de la consigne précèdent tout changement du produit.
    check(not git("diff", "--name-only", "8300e4d3", "--", "AGENTS.md"), "AGENTS.md")
    changed = set(git("diff", "--name-only", base)) - {"AGENTS.md"}
    changed.update(git("ls-files", "--others", "--exclude-standard"))
    changed = {f for f in changed if not f.startswith("docs/")}
    check(changed == allowed, f"périmètre {changed ^ allowed}")
    print("SUR-PERIM", len(changed), flush=True)


def cpu(out, ref, candidate):
    check(platform.system() == "Darwin" and platform.machine() == "arm64", "Mac arm64")
    budget = judge.CpuBudget()
    args = SimpleNamespace(candidate=candidate, ref=ref, out=out, budget=budget)
    check(not (ref/"surete_CPU").samefile(candidate/"surete_CPU"), "binaires indépendants")
    print(judge.cpu_negative(args, out), flush=True)
    cases = {}
    for mode in ("V0", "A0", "V1", "A1", "AX", "VN"):
        kind = "charge" if mode.startswith("A") else "vide"
        presets = (0,) if mode == "VN" else (0, 1)
        for rate, block, preset in itertools.product((48000, 96000), (64, 512), presets):
            pair = ((ref/"surete_CPU", mode), (candidate/"surete_CPU", mode))
            cases[f"{mode}-{rate}-{block}-{preset}"] = (rate, block, preset, kind, pair)
    check(len(cases) == 44, "inventaire CPU")
    pending = list(cases)
    accepted = set()
    budget.begin()
    try:
        with (out/"cpu.tsv").open("x") as log:
            print("cas\tessai\tverdict\tref_med_us\tref_p95_us\tref_max_us\tcand_med_us\tcand_p95_us"
                  "\tcand_max_us\tdelta_med_points\tdelta_p95_points\tref_med_pct\tref_p95_pct"
                  "\tref_max_pct\tcand_med_pct\tcand_p95_pct\tcand_max_pct", file=log)
            for attempt in range(1, 7):
                again = []
                for tag in pending:
                    now = monotonic()
                    deadline = budget.deadline(now, False) if attempt > 1 else None
                    check(deadline is None or deadline > now, "budget épuisé "+tag)
                    try:
                        verdict, row, _ = judge.cpu_attempt(args, out, cases[tag], out/"cpu", tag,
                                                            attempt, deadline, "SUR-CPU", platform.platform())
                    finally:
                        if attempt > 1:
                            budget.retries += monotonic()-now
                    print(tag, attempt, verdict, row, sep="\t", file=log, flush=True)
                    if verdict == "invalide" and attempt < 6:
                        again.append(tag)
                    else:
                        check(verdict == "PASS", tag+" "+verdict)
                        accepted.add(tag)
                pending = again
                if not pending:
                    break
    finally:
        budget.control = budget.controls(monotonic())
        print(budget.report(), flush=True)
    check(accepted == set(cases) and budget.control <= 30 and budget.retries <= 570 and
          budget.negative <= 120 and budget.control+budget.negative+budget.retries <= 720, "budget ou inventaire")
    print("SUR-CPU 40 + 4 démarrages PASS")


def same(a, b):
    x, y = a.read_bytes(), b.read_bytes()
    check(x and x == y, f"différence {a} {b}")
    print(a.name, sha256(x).hexdigest())


def guarded(a, b, log):
    r, got = a.read_bytes(), b.read_bytes()
    expected, rows = judge.protected_words(r)
    judge.identical(str(b), expected, got)
    print(a.name, struct.unpack_from("<i", r)[0], sha256(r).hexdigest(), sha256(got).hexdigest(),
          rows, file=log, flush=True)
    return rows


def inventory(folder):
    return {f.name: f.read_bytes() for f in folder.iterdir()}


def audio(out, builds, presets):
    judge.safety_negative()
    inputs = inventory(presets)
    check(set(inputs) == {f"{i:02}.sdpreset" for i in range(7)}, "presets")
    for f, data in sorted(inputs.items()):
        print(f, sha256(data).hexdigest())
    modes = ("hot", "playing", "prepared", "prepared-stop")
    dirs = []
    for k, build in enumerate(builds):
        d = out/str(k)
        dirs.append(d)
        d.mkdir()
        bundle = build/"SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3"
        for program in ("Etat", "Audio", "TempsReel"):
            args = [bundle] if program == "Etat" else []
            subprocess.run([build/("surete_"+program), d, *args], check=True)
        for mode in modes:
            subprocess.run([build/"surete_host", d, bundle, mode], check=True)
        for x, y in (("hot", "playing"), ("prepared", "prepared-stop")):
            for bit in (0, 1):
                for ext in ("bin", "state"):
                    same(d/f"{x}-{bit}.{ext}", d/f"{y}-{bit}.{ext}")
        subprocess.run([build/"t2_render", presets, d/"corpus", "candidate"], check=True)
        check(inventory(presets) == inputs, "états de départ altérés")
    ref, candidate = dirs[:2]
    names = {f"{p:02}-{scene}-{k}.bin": (rate, scene != "A")
             for p in range(7) for scene in "ABCD" for k, rate in enumerate((44100, 48000, 96000))}
    for d in dirs:
        check({p.name for p in (d/"corpus").iterdir()} == set(names), "inventaire SUR-SON")
    samples = 0
    with (out/"samples.txt").open("x") as log:
        for name, (rate, played) in sorted(names.items()):
            a, b = [d/"corpus"/name for d in (ref, candidate)]
            judge.verify_audio(a.read_bytes(), name, rate, played)
            samples += (a.stat().st_size-4)//4
            guarded(a, b, log)
            if name == "00-A-0.bin":
                damaged = bytearray(b.read_bytes())
                damaged[4] ^= 1
                try:
                    judge.identical(name, b.read_bytes(), damaged)
                except ValueError as exc:
                    check("octet 4," in str(exc), "localisation")
                else:
                    raise ValueError("bit non détecté")
        check(samples == 21067200, "nombre de mots")
        for i in range(96):
            name = f"case-{i}.bin"
            guarded(ref/name, candidate/name, log)
        for mode in modes:
            for bit in (0, 1):
                tag = f"{mode}-{bit}"
                same(ref/(tag+".state"), candidate/(tag+".state"))
                rows = guarded(ref/(tag+".bin"), candidate/(tag+".bin"), log)
                if not bit and mode.startswith("prepared"):
                    check(all(r[3] > 1 and r[1] > 0 and r[4] <= judge.CAP for r in rows), "surcharge")
                else:
                    check(all(not r[1] for r in rows), "état sous le seuil")
    for name in ("states.txt", "host.txt"):
        same(ref/name, candidate/name)
    if len(dirs) == 3:
        for pattern, count in (("*.bin", 104), ("corpus/*.bin", 84), ("*.state", 8)):
            files = sorted(candidate.glob(pattern))
            check(len(files) == count, pattern)
            for f in files:
                same(f, dirs[2]/f.relative_to(candidate))
    print("SUR-SON SUR-ETAT SUR-INIT SUR-GARDE SUR-CHAINE SUR-RT PASS")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("task", choices=("cpu", "audio"))
    parser.add_argument("out", type=Path)
    parser.add_argument("ref", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--s1", type=Path)
    parser.add_argument("--presets", type=Path)
    opt = parser.parse_args()
    scope(bool(opt.s1))
    opt.out.mkdir()
    if opt.task == "cpu":
        cpu(opt.out, opt.ref, opt.candidate)
    else:
        check(opt.presets is not None, "presets de référence requis")
        audio(opt.out, [opt.ref, opt.candidate] + ([opt.s1] if opt.s1 else []), opt.presets)

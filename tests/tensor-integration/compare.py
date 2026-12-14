"""TENSOR T2. Piloter les deux constructions indépendantes et comparer les sorties brutes."""
import argparse
from hashlib import sha256
import json
import math
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def identical(name, reference, candidate):
    if reference == candidate:
        return
    require(len(reference) == len(candidate), f"{name} tailles {len(reference)} / {len(candidate)}")
    byte = next(i for i, (a, b) in enumerate(zip(reference, candidate)) if a != b)
    start = byte // 4 * 4
    word = slice(start, start + 4)
    where = "latence" if start == 0 else f"échantillon {(start - 4) // 8} canal {'LR'[(start // 4 - 1) % 2]}"
    raise ValueError(f"{name} {where}, octet {byte}, bits LE {reference[word].hex()} / {candidate[word].hex()}")


def verify_audio(data, name, rate, played_init):
    require(len(data) == 4 + 2 * rate * 2 * 4, f"{name} taille ou durée incorrecte")
    signal = False
    for i, (sample,) in enumerate(struct.iter_unpack("<f", memoryview(data)[4:])):
        if not math.isfinite(sample):
            bits = data[4 + i * 4:8 + i * 4].hex()
            raise ValueError(f"{name} échantillon {i // 2} canal {'LR'[i % 2]} non fini, bits LE {bits}")
        signal |= sample != 0
    require(not played_init or signal, f"{name} Init joué muet")


def renders(args, work):
    states = work / "presets"
    states.mkdir()
    builds = {"ref": args.ref, "candidate": args.candidate, "forced": args.candidate}
    names = {f"{p:02}-{scenario}-{k}.bin": (rate, p == 0 and scenario != "A")
             for p in range(7) for scenario in "ABCD" for k, rate in enumerate((44100, 48000, 96000))}
    for mode, build in builds.items():
        dest = work / mode
        dest.mkdir()
        subprocess.run([build / "t2_render", states, dest, mode], check=True)
        require({f.name for f in dest.iterdir()} == set(names), f"{mode} inventaire des rendus")
    first_error = None
    with (args.out / "r1-sha256.txt").open("w") as log:
        for name, (rate, played) in names.items():
            samples = {}
            for mode in builds:
                data = (work / mode / name).read_bytes()
                print(mode, name, sha256(data).hexdigest(), file=log)
                samples[mode] = data
            try:
                for mode in ("candidate", "forced"):
                    identical(f"{mode}/{name}", samples["ref"], samples[mode])
                verify_audio(samples["ref"], name, rate, played)
            except ValueError as exc:
                # Terminer l'inventaire des trois empreintes même en cas d'écart.
                if first_error is None:
                    first_error = str(exc)
    if first_error is not None:
        (args.out / "r1-difference.txt").write_text(first_error + "\n")
        raise ValueError(first_error)
    # Contrôle négatif sur les bits de la première valeur du canal gauche.
    probe = bytearray(samples["ref"])
    probe[4] ^= 1
    try:
        identical(name, samples["ref"], probe)
    except ValueError as exc:
        require("octet 4," in str(exc), "mauvaise localisation du bit altéré")
    else:
        raise ValueError("un bit altéré est passé inaperçu")
    return "84 paires stéréo + 84 à pont vide forcé, latences et bits identiques, altération d'un bit détectée"


def states(args, work):
    a, b = args.ref / "t2_reference", args.candidate / "t2_reference"
    left, right = work / "previous", work / "new"
    for driver, path in ((a, left), (b, right)):
        path.mkdir()
        subprocess.run([driver, "export", path], check=True)
    for driver, path in ((a, right), (b, left)):
        subprocess.run([driver, "verify", path], check=True)
    files = sorted(f.name for f in left.iterdir())
    require(files and files == sorted(f.name for f in right.iterdir()), "inventaire des états")
    with (args.out / "states-sha256.txt").open("w") as log:
        for name in files:
            first, second = (base / name for base in (left, right))
            x, y = first.read_bytes(), second.read_bytes()
            print(name, sha256(x).hexdigest(), sha256(y).hexdigest(), file=log)
            require(x and x == y, f"{name} états ou tirages différents")
    return f"{len(files)} fichiers identiques, v6/v7 dans les deux sens et tirages historiques"


def floating_point(args, work):
    def commands(directory):
        table = json.loads((directory / "compile_commands.json").read_text())
        for row in table:
            argv = shlex.split(row["command"])
            yield argv[argv.index("-o") + 1], argv

    def options(argv):
        return [v for v in argv[:argv.index("-o")] if not v.startswith("-I")]

    # La liste des unités historiques vient de l'arbre de référence, jamais du candidat.
    prefix = "CMakeFiles/subdestruckt_core.dir/"
    prior = {obj: options(cmd) for obj, cmd in commands(args.ref) if obj.startswith(prefix)}
    now = {obj: cmd for obj, cmd in commands(args.candidate) if obj.startswith(prefix)}
    unit = prefix + "source/tensor/Sequencer.cpp.o"
    bridge = prefix + "source/engine/TensorBridge.cpp.o"
    require(prior and set(now) == set(prior) | {unit, bridge}, "inventaire des objets du cœur")
    for obj, flags in prior.items():
        require(flags == options(now[obj]), f"options historiques modifiées pour {obj}")
    base = prior[prefix + "source/engine/Engine.cpp.o"]
    require(options(now[bridge]) == base, "options flottantes propagées au pont")
    require(options(now[unit]) == base + ["-fno-fast-math", "-ffp-contract=off"],
            "ordre ou portée des options de Sequencer.cpp")
    require(all("TENSOR_H1B_OBSERVER" not in v for cmd in now.values() for v in cmd),
            "observateur natif dans le cœur")
    with (args.out / "fp-commands.txt").open("w") as log:
        for cmd in now.values():
            print(shlex.join(cmd), file=log)
    native, production = (subprocess.check_output([args.candidate / prog], text=True)
                          for prog in ("tests/tensor/test_beta05", "t2_beta05"))
    require(native == production and "A1 golden trace:" in production and
            [s for s in production.splitlines() if s.startswith("BETA-05 ")] ==
            ["BETA-05 A1 PASS", "BETA-05 A2 PASS", "BETA-05 A6 PASS"], "trace BETA-05 différente ou incomplète")
    (args.out / "beta05.txt").write_text(production)
    return f"{len(prior)} unités intactes, calcul strict isolé, trace BETA-05 native et production"


CASES = {
    "T2-R1-01": renders,
    "T2-REF-01": states,
    "T2-FP-01": floating_point,
}


def main():
    parser = argparse.ArgumentParser()
    for name in ("ref", "candidate", "out"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    failures = 0
    with tempfile.TemporaryDirectory(prefix="sbd-t2-") as root:
        for key, check in CASES.items():
            try:
                result = check(args, Path(root))
                print(f"RESULT {key} PASS {result}", flush=True)
            except (OSError, ValueError, subprocess.CalledProcessError) as exc:
                print(f"RESULT {key} FAIL {exc}", flush=True)
                failures += 1
    print(f"t2_tests : {len(CASES)} controles, {failures} echecs, {len(CASES)} criteres rapportes")
    return int(failures != 0)


if __name__ == "__main__":
    sys.exit(main())

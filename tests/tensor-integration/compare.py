"""TENSOR T2. Piloter les deux constructions indépendantes et comparer les sorties brutes."""
import argparse
from hashlib import sha256
import math
from pathlib import Path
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
    builds = {"ref": args.ref, "candidate": args.candidate}
    names = {f"{p:02}-{scenario}-{k}.bin": (rate, p == 0 and scenario != "A")
             for p in range(7) for scenario in "ABCD" for k, rate in enumerate((44100, 48000, 96000))}
    for mode, build in builds.items():
        dest = work / mode
        dest.mkdir()
        subprocess.run([build / "t2_render", states, dest, mode], check=True)
        require({f.name for f in dest.iterdir()} == set(names), f"{mode} inventaire des rendus")
    with (args.out / "r1-sha256.txt").open("w") as log:
        for name, (rate, played) in names.items():
            samples = []
            for mode in builds:
                data = (work / mode / name).read_bytes()
                print(mode, name, sha256(data).hexdigest(), file=log)
                samples.append(data)
            identical(name, *samples)
            verify_audio(samples[0], name, rate, played)
    # Contrôle négatif sur les bits de la première valeur du canal gauche.
    probe = bytearray(samples[0])
    probe[4] ^= 1
    try:
        identical(name, samples[0], probe)
    except ValueError as exc:
        require("octet 4," in str(exc), "mauvaise localisation du bit altéré")
    else:
        raise ValueError("un bit altéré est passé inaperçu")
    return "84 paires stéréo, latences et bits identiques, altération d'un bit détectée"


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


CASES = {
    "T2-R1-01": renders,
    "T2-REF-01": states,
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

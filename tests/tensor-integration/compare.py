"""TENSOR T2 et T3. Comparer les sorties brutes du candidat à deux références indépendantes."""
import argparse
from hashlib import sha256
import json
import math
from pathlib import Path
import platform
import shlex
from statistics import median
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


def renders_t3(args, work):
    # Le pilote de 1a049546 doit lui-même écrire les entrées et produire le témoin.
    # Ne réutiliser aucun rendu, même pour les deux passes du candidat.
    reference = args.ref_t3 / "t2_render"
    for build in (args.ref, args.candidate):
        require(not reference.samefile(build / "t2_render"), "binaire de référence T3 non indépendant")
    root, dest = work / "t3", args.out / "t3"
    root.mkdir()
    dest.mkdir(exist_ok=True)
    result = renders(argparse.Namespace(ref=args.ref_t3, candidate=args.candidate, out=dest), root)
    # Les sept presets de b4d73b8 précèdent TENSOR. Une entrée différente invalide le corpus.
    with (dest / "r1-presets-sha256.txt").open("w") as log:
        for i in range(7):
            name = f"{i:02}.sdpreset"
            previous, current = ((base / "presets" / name).read_bytes() for base in (work, root))
            print(name, sha256(previous).hexdigest(), sha256(current).hexdigest(), file=log)
            require(previous and previous == current, f"{name} entrée différente entre les références T2 et T3")
    return f"référence 1a049546, 7 presets T2 identiques, {result}"


def states(args, work, t3=False):
    a = (args.ref_t3 if t3 else args.ref) / "t2_reference"
    b = args.candidate / "t2_reference"
    require(not a.samefile(b), "lecteurs d'états non indépendants")
    if t3:
        require(not a.samefile(args.ref / "t2_reference"), "référence T3 non indépendante")
        work = work / "states-t3"
        work.mkdir()
    left, right = work / "previous", work / "new"
    for driver, path in ((a, left), (b, right)):
        path.mkdir()
        subprocess.run([driver, "export", path], check=True)
    for driver, path in ((a, right), (b, left)):
        subprocess.run([driver, "verify", path], check=True)
    files = sorted(f.name for f in left.iterdir())
    require(len(files) == 388 and files == sorted(f.name for f in right.iterdir()), "inventaire des 388 états")
    v8 = work / "v8"
    v8.mkdir()
    subprocess.run([b, "export-v8", v8], check=True)
    expected = {f"{scope}-{role}-{letter}.state" for scope in ("daw", "preset")
                for role in ("source", "via") for letter in "abcd"}
    require({f.name for f in v8.iterdir()} == expected, "inventaire des états v8")
    if t3:
        old8, v9 = work / "previous-v8", work / "v9"
        old8.mkdir()
        v9.mkdir()
        subprocess.run([a, "export-v8", old8], check=True)
        require({f.name for f in old8.iterdir()} == expected, "inventaire v8 de 1a049546")
        for driver, path in ((a, v8), (b, old8)):
            subprocess.run([driver, "verify-v8", path], check=True)
        subprocess.run([b, "export-v9", v9], check=True)
        expected9 = {f"{family}.state" for family in (
            "timing", "output", "pattern", "policy", "mutation", "seed", "drift", "edit", "versions",
            "counter", "config", "scopes", "alter", "b5", "c1", "complete")}
        require({f.name for f in v9.iterdir()} == expected9, "inventaire des familles v9")
        subprocess.run([a, "reject-v9", v9], check=True)
    else:
        subprocess.run([a, "reject-v8", v8], check=True)
    with (args.out / ("states-t3-sha256.txt" if t3 else "states-sha256.txt")).open("w") as log:
        for name in files:
            first, second = (base / name for base in (left, right))
            x, y = first.read_bytes(), second.read_bytes()
            print(name, sha256(x).hexdigest(), sha256(y).hexdigest(), file=log)
            require(x and x == y, f"{name} états ou tirages différents")
        for name in sorted(expected):
            new = (v8 / name).read_bytes()
            if t3:
                old = (old8 / name).read_bytes()
                print("v8", name, sha256(old).hexdigest(), sha256(new).hexdigest(), file=log)
                require(old and old == new, f"{name} états v8 différents")
            else:
                print("v8", name, sha256(new).hexdigest(), file=log)
        if t3:
            fingerprints = set()
            for name in sorted(expected9):
                digest = sha256((v9 / name).read_bytes()).hexdigest()
                fingerprints.add(digest)
                print("v9", name, digest, file=log)
            require(len(fingerprints) == 16, "témoins v9 non distincts")
            return f"1a049546, {len(files)} témoins et 16 v8 identiques dans les deux sens, 16 refus v9 atomiques"
    return f"{len(files)} fichiers identiques, v6/v7 dans les deux sens, tirages historiques et 16 refus v8 atomiques"


def states_t3(args, work):
    return states(args, work, t3=True)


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
    state = prefix + "source/core/TensorState.cpp.o"
    composition = prefix + "source/core/TensorComposition.cpp.o"
    require(len(prior) == 17 and set(now) == set(prior) | {unit, bridge, state, composition},
            "inventaire des objets du cœur")
    for obj, flags in prior.items():
        require(flags == options(now[obj]), f"options historiques modifiées pour {obj}")
    base = prior[prefix + "source/engine/Engine.cpp.o"]
    require(options(now[bridge]) == base, "options flottantes propagées au pont")
    require(options(now[state]) == base, "options flottantes propagées à TensorState.cpp")
    for strict in (unit, composition):
        require(options(now[strict]) == base + ["-fno-fast-math", "-ffp-contract=off"],
                f"ordre ou portée des options de {strict}")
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


def cpu_series(path, mode):
    lines = path.read_text().splitlines()
    taken = 0
    if mode in ("image", "stable", "replace"):
        # La dernière génération de chauffe vaut 256 en remplacement, 1 sinon.
        rows = [s.split("\t") for s in lines]
        require(all(len(r) == 2 for r in rows), f"{path.name} colonne génération manquante")
        generations = [int(r[1]) for r in rows]
        expected = list(range(257, 257 + 2048)) if mode == "replace" else [1] * 2048
        require(generations == expected, f"{path.name} générations incomplètes ou décalées")
        if mode == "replace":
            taken = len(generations)
        lines = [r[0] for r in rows]
    times = sorted(int(s) / 1000 for s in lines)
    require(len(times) == 2048 and times[0] > 0, f"{path.name} mesure incomplète")
    return (median(times), times[math.ceil(0.95 * len(times)) - 1], times[-1]), taken


def cpu(args, work, *, t3=False):
    dest = args.out / "t3" / "cpu" if t3 else args.out / "cpu"
    dest.mkdir(parents=True, exist_ok=True)
    require(platform.machine() == "arm64", "machine de mesure non arm64")
    if t3:
        require(platform.system() == "Darwin", "mesure T3 hors macOS")
        for build in (args.ref, args.candidate):
            require(not (args.ref_t3 / "t2_cpu").samefile(build / "t2_cpu"), "témoin CPU T3 non indépendant")
    (dest / "machine.txt").write_text(f"{platform.platform()} {platform.machine()} {sys.version}\n")
    excess = []
    replacements = 0
    with (dest / "summary.tsv").open("w") as summary:
        print("cas\tref_med_us\tref_p95_us\tref_max_us\tcand_med_us\tcand_p95_us\tcand_max_us"
              "\tdelta_med_points\tdelta_p95_points"
              "\tref_med_pct\tref_p95_pct\tref_max_pct\tcand_med_pct\tcand_p95_pct\tcand_max_pct"
              + ("\tprises_hors_chauffe" if t3 else ""), file=summary)
        for rate in (48000, 96000):
            for block in (64, 512):
                for preset in (0, 1):
                    candidate = args.candidate / "t2_cpu"
                    project = args.candidate / "t3_cpu"
                    reference = (args.ref_t3 if t3 else args.ref) / "t2_cpu"
                    pairs = {
                        "vide": [(reference, "empty"), (candidate, "empty")],
                        "charge": [(candidate, "replay"), (project, "image") if t3 else (candidate, "active")],
                    }
                    if t3:
                        pairs["prise"] = [(project, "stable"), (project, "replace")]
                    for kind, pair in pairs.items():
                        tag = f"{rate}-{block}-{'CrossMetal' if preset else 'Init'}-{kind}"

                        def run(index, action, output):
                            program, mode = pair[index]
                            subprocess.run([program, mode, str(preset), str(rate), str(block),
                                            action, output], check=True)

                        paths = [work / "witness.raw", work / "measured.raw"]
                        for k in (0, 1):
                            run(k, "preuve", paths[k])
                        a, b = [p.read_bytes() for p in paths]
                        require(len(a) == (256 + 2048) * block * 8 and a == b, f"{tag} signal témoin différent")
                        (dest / f"{tag}.sha256").write_text(sha256(a).hexdigest() + "\n")
                        series = [[], []]
                        taken = 0
                        for i in range(7):
                            for k in ((0, 1) if i % 2 == 0 else (1, 0)):
                                program, mode = pair[k]
                                path = dest / f"{tag}-{i+1}-{k}.{'tsv' if program == project else 'ns'}"
                                run(k, "mesure", path)
                                stats, count = cpu_series(path, mode)
                                taken += count
                                series[k].append(stats)
                        absolute = [fn(values) for side in series for fn, values in
                                    zip((median, median, max), zip(*side))]
                        factor = rate / (block * 10000.0)
                        delta = [median(y[j] - x[j] for x, y in zip(*series)) * factor for j in (0, 1)]
                        pct = [v * factor for v in absolute]
                        row = "\t".join([tag] + [f"{n:.6f}" for n in absolute + delta + pct])
                        if t3:
                            row += f"\t{taken}"
                            replacements += taken
                        print(row, file=summary, flush=True)
                        print("CPU us et points", row, flush=True)
                        if kind == "prise":
                            require(taken == 7 * 2048, f"{tag} nombre de prises incorrect")
                        elif delta[0] > (2 if kind == "charge" else 0.5) or delta[1] > (5 if kind == "charge" else 1):
                            excess.append(tag)
    require(not excess, f"budget dépassé {excess}")
    if t3:
        require(replacements == 8 * 7 * 2048, "nombre de prises T3 incomplet")
        return (f"16 configurations + 8 de remplacement, {replacements} prises vérifiées hors chauffe, "
                "signaux identiques, 7 paires alternées × 2048 blocs après 256 de chauffe")
    return "16 configurations, signaux identiques, 7 paires alternées × 2048 blocs après 256 de chauffe"


def cpu_t3(args, work):
    return cpu(args, work, t3=True)


CASES = {
    "T2-R1-01": renders,
    "T2-REF-01": states,
    "T2-FP-01": floating_point,
    "T2-CPU-01": cpu,
    "T3-R1-01": renders_t3,
    "T3-CPU-01": cpu_t3,
    "T3-REF-01": states_t3,
}


def main():
    parser = argparse.ArgumentParser()
    for name in ("ref", "candidate", "out"):
        parser.add_argument(name, type=Path)
    parser.add_argument("--ref-t3", type=Path, required=True, help="construction indépendante de 1a049546")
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

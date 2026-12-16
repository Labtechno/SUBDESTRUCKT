"""TENSOR T2 et T3. Comparer les sorties brutes du candidat aux références indépendantes."""
import argparse
from hashlib import sha256
import json
import math
import os
from pathlib import Path
import platform
import re
import shlex
from statistics import median
import struct
import subprocess
import sys
import tempfile
from time import monotonic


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
        writer9 = args.ref_t5b / "t2_reference"
        for other in (a, b, args.ref / "t2_reference"):
            require(not writer9.samefile(other), "écrivain v9 de c76bf80 non indépendant")
        v10, draws9, draws10 = (work / f for f in ("v10", "draws-v9", "draws-v10"))
        for directory in (v10, draws9, draws10):
            directory.mkdir()
        expected9 = {f"{family}.state" for family in (
            "timing", "output", "pattern", "policy", "mutation", "seed", "drift", "edit", "versions",
            "counter", "config", "scopes", "alter", "b5", "c1", "complete")}
        draws = {f"{family}-{n}.{ext}" for family in ("g03", "st33", "st37", "project")
                 for n in range(300) for ext in ("state", "sdpreset")}
        subprocess.run([writer9, "export-v9", work], check=True)
        subprocess.run([a, "reject-v9", work], check=True)
        subprocess.run([b, "migrate-v9", work], check=True)
        subprocess.run([writer9, "reject-v10", work], check=True)
        with (args.out / "states-v9-sha256.txt").open("w") as log:
            for src, dst, inventory in ((v9, v10, expected9), (draws9, draws10, draws)):
                for folder in (src, dst):
                    require({f.name for f in folder.iterdir()} == inventory, f"inventaire de {folder.name}")
                for name in sorted(inventory):
                    old, new = ((path / name).read_bytes() for path in (src, dst))
                    print(name, sha256(old).hexdigest(), sha256(new).hexdigest(), file=log)
                    canonical = old
                    if name.endswith(".state"):
                        # Prédire la seule migration admise depuis les octets du témoin indépendant.
                        on = any((line.startswith(b"tensor_memory ") and not line.endswith(b" - -"))
                                 or (line.startswith(b"mod ") and b"tensor." in line) for line in old.splitlines())
                        field = b"tensor_param tensor.enabled " + (b"1" if on else b"0") + b"\n"
                        require(old.startswith(b"SUBDESTRUCKT_STATE 9\n") and old.count(b"tensor_param ") == 46
                                and old.count(b"tensor_begin 1\n") == 1, f"{name} témoin v9 invalide")
                        canonical = (old.replace(b"SUBDESTRUCKT_STATE 9\n", b"SUBDESTRUCKT_STATE 10\n", 1)
                                     .replace(b"tensor_begin 1\n", b"tensor_begin 2\n", 1)
                                     .replace(b"tensor_field ", field + b"tensor_field ", 1))
                    require(old and canonical == new, f"{name} divergence après migration de c76bf80")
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
            return (f"1a049546, {len(files)} témoins et 16 v8 identiques dans les deux sens, "
                    "16 v9 de c76bf80 et 1200 tirages migrés, presets identiques, 16 refus atomiques par version v9/v10")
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
    # Demi-nanosecondes entières : médiane des deux valeurs centrales sans arrondi.
    times = sorted(int(s) for s in lines)
    require(len(times) == 2048 and times[0] > 0, f"{path.name} mesure incomplète")
    return (times[1023] + times[1024], 2 * times[1945], 2 * times[-1]), taken


def cpu_metrics(series, rate, block, kind):
    """Les sept paires décident du verdict. Les cinq centrales ne jugent que la précision."""
    def width(values):
        ordered = sorted(values)
        return ordered[5] - ordered[1]

    require([len(side) for side in series] == [7, 7], "paires CPU incomplètes")
    limits = {"vide": (0.5, 1), "charge": (2, 5), "prise": (None, None)}
    unit = block * 20_000_000  # temps d'un bloc en demi-ns divisé par 100, avant division par la fréquence
    metrics = []
    for j, limit in enumerate(limits[kind]):
        ref = [x[j] * rate for x in series[0]]
        diffs = [(y[j] - x[j]) * rate for x, y in zip(*series)]
        r, d = width(ref), width(diffs)
        valid = limit is None or (r <= unit * limit and d <= 2 * unit * limit)
        metrics.append(dict(ref=[x / unit for x in ref], diffs=[x / unit for x in diffs],
                            R=r / unit, D=d / unit, L=limit, valid=valid, delta=median(diffs) / unit))
    return metrics


class CpuBudget:
    """Un seul compte pour T2, T3 et le témoin. La campagne historique reste entière."""
    def __init__(self):
        self.base = 0.0
        self.retries = 0.0
        self.negative = 0.0
        self.control = 0.0
        self.binaries = {}

    def begin(self):
        self.started = monotonic()
        self.previous = self.base + self.retries + self.negative

    def controls(self, now):
        measured = self.base + self.retries + self.negative - self.previous
        return self.control + (now - self.started - measured)

    def deadline(self, now, negative):
        control = self.controls(now)
        total_left = 720 - control - self.retries - self.negative
        allowance = 120 - self.negative if negative else 570 - self.retries
        if control >= 30:
            return now
        return now + min(allowance, total_left)

    def digest(self, path):
        digest = sha256(path.read_bytes()).hexdigest()
        require(self.binaries.setdefault(path, digest) == digest, f"binaire CPU modifié {path}")
        return digest

    def report(self):
        added = self.retries + self.negative + self.control
        return (f"reprises_s={self.retries:.3f} témoin_s={self.negative:.3f} "
                f"contrôle_s={self.control:.3f} ajout_s={added:.3f}")


class CpuDeadline(Exception):
    """Seule l'expiration du solde d'une mesure additionnelle est récupérable."""


def remaining(deadline):
    if deadline is None:
        return None
    seconds = deadline - monotonic()
    if seconds <= 0:
        raise CpuDeadline("temps alloué épuisé")
    return seconds


def cpu_cases(args, t3, negative):
    candidate, project = args.candidate / "t2_cpu", args.candidate / "t3_cpu"
    if negative:
        for kind, mode in (("vide", "empty"), ("charge", "replay")):
            yield 48000, 64, 1, kind, ((candidate, mode), (candidate, mode + "-slow"))
        return
    reference = (args.ref_t3 if t3 else args.ref) / "t2_cpu"
    require(not reference.samefile(candidate), "témoin CPU non indépendant")
    if t3:
        require(not reference.samefile(args.ref / "t2_cpu"), "témoin CPU T3 non indépendant")
    for rate in (48000, 96000):
        for block in (64, 512):
            for preset in (0, 1):
                yield rate, block, preset, "vide", ((reference, "empty"), (candidate, "empty"))
                active = (project, "image") if t3 else (candidate, "active")
                yield rate, block, preset, "charge", ((candidate, "replay"), active)
                if t3:
                    yield rate, block, preset, "prise", ((project, "stable"), (project, "replace"))


def cpu_sample(args, work, case, directory, deadline, log):
    rate, block, preset, kind, pair = case
    for program, mode in pair:
        print(program, mode, args.budget.digest(program), file=log, flush=True)

    def run(index, action, output):
        program, mode = pair[index]
        cmd = [program, mode, str(preset), str(rate), str(block), action, output]
        print("début", monotonic(), *cmd, file=log, flush=True)
        timeout = remaining(deadline)
        start = monotonic()
        try:
            result = subprocess.run(cmd, check=True, timeout=timeout, stdout=subprocess.PIPE, text=True)
        except subprocess.TimeoutExpired as exc:
            if deadline is None or monotonic() < deadline:
                raise
            raise CpuDeadline(str(exc)) from exc
        finally:
            if deadline is None:
                args.budget.base += monotonic() - start
        print("fin", monotonic(), result.stdout.strip(), file=log, flush=True)
        if mode.endswith("-slow"):
            verified = re.fullmatch(r"CPU-NEG-01 blocks=2304 min_ns=(\d+)\n", result.stdout)
            require(verified and int(verified[1]) >= 100000, "retard du témoin non vérifié")
        remaining(deadline)

    with tempfile.TemporaryDirectory(dir=work) as tmp:
        paths = [Path(tmp) / name for name in ("witness.raw", "measured.raw")]
        for k in (0, 1):
            run(k, "preuve", paths[k])
        a, b = [path.read_bytes() for path in paths]
        print("audio SHA-256", sha256(a).hexdigest(), sha256(b).hexdigest(), file=log, flush=True)
        require(len(a) == (256 + 2048) * block * 8 and a == b, "signal témoin différent ou incomplet")
        (directory / "audio.sha256").write_text(sha256(a).hexdigest() + "\n")

    series = [[], []]
    taken = 0
    for i in range(7):
        for k in ((0, 1) if i % 2 == 0 else (1, 0)):
            program, mode = pair[k]
            ext = "tsv" if program == args.candidate / "t3_cpu" else "ns"
            path = directory / f"{i+1}-{k}.{ext}"
            run(k, "mesure", path)
            stats, count = cpu_series(path, mode)
            print(path.name, "demi-ns", *stats, file=log, flush=True)
            taken += count
            series[k].append(stats)
    require(kind != "prise" or taken == 7 * 2048, "nombre de prises incorrect")
    absolute = [fn(values) / 2000 for side in series for fn, values in
                zip((median, median, max), zip(*side))]
    metrics = cpu_metrics(series, rate, block, kind)
    pct = [v * rate / (block * 10000) for v in absolute]
    row = "\t".join(f"{n:.6f}" for n in absolute + [m["delta"] for m in metrics] + pct)
    return metrics, row, taken


def cpu_decision(metrics, kind, negative):
    if kind == "prise":
        return "prises vérifiées"
    if not all(m["valid"] for m in metrics):
        return "invalide"
    exceeded = [m["delta"] > m["L"] for m in metrics]
    if negative:
        return "FAIL valide (refus attendu)" if all(exceeded) else "témoin mal jugé"
    return "FAIL valide" if any(exceeded) else "PASS"


def cpu_attempt(args, work, case, dest, tag, number, deadline, key, machine):
    directory = dest / tag / f"essai-{number}"
    directory.mkdir(parents=True)
    label = f"{key} {tag} essai={number}"
    start = monotonic()
    with (directory / "journal.txt").open("x") as log:
        def emit(*values):
            print("CPU", label, *values, file=log, flush=True)
            print("CPU", label, *values, flush=True)

        print(machine, file=log, flush=True)
        emit("début", start)
        try:
            metrics, row, taken = cpu_sample(args, work, case, directory, deadline, log)
            for name, m in zip(("médiane", "p95"), metrics):
                refs = ",".join(f"{v:.10f}" for v in m["ref"])
                diffs = ",".join(f"{v:.10f}" for v in m["diffs"])
                emit(name, f"points réf=[{refs}] écarts=[{diffs}] R={m['R']:.10f} D={m['D']:.10f}",
                     f"L={m['L']} delta={m['delta']:.10f} précision={m['valid']}")
            emit("us et points", row, f"prises={taken}")
            remaining(deadline)
            decision = cpu_decision(metrics, case[3], key == "CPU-NEG-01")
            emit(f"décision={decision} durée_s={monotonic()-start:.3f}")
            return decision, row, taken
        except CpuDeadline as exc:
            emit("interrompu", str(exc), f"durée_s={monotonic()-start:.3f}")
            return "interrompu", None, 0
        except (OSError, ValueError, subprocess.SubprocessError) as exc:
            emit("FAIL technique", str(exc), f"durée_s={monotonic()-start:.3f}")
            raise ValueError(f"{tag} essai {number} {exc}") from exc


def cpu(args, work, *, t3=False, negative=False):
    key = "CPU-NEG-01" if negative else ("T3-CPU-01" if t3 else "T2-CPU-01")
    dest = args.out / ("cpu-negative" if negative else ("t3/cpu" if t3 else "cpu"))
    budget = args.budget
    budget.begin()
    results = {}
    retries = 0
    invalid = []
    unmeasured = []
    failures = []
    try:
        dest.mkdir(parents=True, exist_ok=True)
        require(platform.machine() == "arm64", "machine de mesure non arm64")
        if t3:
            require(platform.system() == "Darwin", "mesure T3 hors macOS")
        commit = os.getenv("COMMIT") or subprocess.check_output(
            ["git", "rev-parse", "HEAD"], text=True, timeout=5).strip()
        machine = f"{key} {commit} {platform.platform()} {platform.machine()} {platform.node()} {sys.version}"
        (dest / "machine.txt").write_text(machine + "\n")
        cases = {}
        for case in cpu_cases(args, t3, negative):
            rate, block, preset, kind, _ = case
            cases[f"{rate}-{block}-{'CrossMetal' if preset else 'Init'}-{kind}"] = case
        require(len(cases) == (2 if negative else 24 if t3 else 16), "inventaire CPU incomplet")
        pending = list(cases)
        for number in range(1, 7):
            following = []
            for tag in pending:
                # Aucune échéance ajoutée à la preuve ou aux mesures historiques.
                now = monotonic()
                deadline = budget.deadline(now, negative) if negative or number > 1 else None
                if deadline is not None and deadline <= now:
                    unmeasured.append(f"{tag} temps épuisé avant essai {number}")
                    continue
                retries += int(number > 1)
                try:
                    decision, row, taken = cpu_attempt(args, work, cases[tag], dest, tag, number,
                                                       deadline, key, machine)
                finally:
                    if negative:
                        budget.negative += monotonic() - now
                    elif number > 1:
                        budget.retries += monotonic() - now
                if decision == "invalide":
                    if number == 1:
                        invalid.append(tag)
                    if number < 6:
                        following.append(tag)
                    else:
                        unmeasured.append(f"{tag} six essais imprécis")
                elif decision == "interrompu":
                    unmeasured.append(f"{tag} essai {number} interrompu")
                else:
                    results[tag] = (row, taken)
                    if decision in ("FAIL valide", "témoin mal jugé"):
                        failures.append(f"{tag} {decision}")
            pending = following
            if not pending:
                break

        with (dest / "summary.tsv").open("w") as summary:
            print("cas\tref_med_us\tref_p95_us\tref_max_us\tcand_med_us\tcand_p95_us\tcand_max_us"
                  "\tdelta_med_points\tdelta_p95_points"
                  "\tref_med_pct\tref_p95_pct\tref_max_pct\tcand_med_pct\tcand_p95_pct\tcand_max_pct"
                  + ("\tprises_hors_chauffe" if t3 else ""), file=summary)
            # Seules les séries retenues alimentent la synthèse, dans l'ordre historique.
            for tag in cases:
                if tag not in results:
                    continue
                values, taken = results[tag]
                row = f"{tag}\t{values}" + (f"\t{taken}" if t3 else "")
                print(row, file=summary)
                print("CPU us et points", row, flush=True)
        if t3:
            require(sum(taken for _, taken in results.values()) == 8 * 7 * 2048, "nombre de prises T3 incomplet")
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        failures.append(f"erreur technique {exc}")
    finally:
        closing = monotonic()
        budget.control = budget.controls(closing)
        report = (f"CPU bilan {key} invalides={len(invalid)} reprises={retries} "
                  f"non_concluants={len(unmeasured)} cumul {budget.report()}\n"
                  f"CPU détails {key} invalides={invalid} non_concluants={unmeasured} échecs={failures}")
        print(report, flush=True)
        (dest / "bilan.txt").write_text(report + "\n")
        budget.control += monotonic() - closing
    if unmeasured:
        failures.append(f"mesure non concluante {unmeasured}")
    if budget.control > 30:
        failures.append("erreur technique, contrôle et clôture au-delà de 30 secondes")
    if budget.control + budget.retries + budget.negative > 720:
        failures.append("erreur technique, durée ajoutée supérieure à 12 minutes")
    require(not failures, " / ".join(failures))
    require(len(results) == len(cases), "résultats CPU incomplets")
    if negative:
        return "deux refus valides, médiane et p95 dépassés à vide et en charge, retard ≥ 100 µs par bloc"
    count = "16 configurations" + (" + 8 de remplacement, 114688 prises vérifiées hors chauffe" if t3 else "")
    return f"{count}, signaux identiques, 7 paires alternées × 2048 blocs après 256 de chauffe"


def cpu_t3(args, work):
    return cpu(args, work, t3=True)


def cpu_negative(args, work):
    return cpu(args, work, negative=True)


CASES = {
    "T2-R1-01": renders,
    "T2-REF-01": states,
    "T2-FP-01": floating_point,
    "T2-CPU-01": cpu,
    "T3-R1-01": renders_t3,
    "T3-CPU-01": cpu_t3,
    "T3-REF-01": states_t3,
    "CPU-NEG-01": cpu_negative,
}


def main():
    parser = argparse.ArgumentParser()
    for name in ("ref", "candidate", "out"):
        parser.add_argument(name, type=Path)
    parser.add_argument("--ref-t3", type=Path, required=True, help="construction indépendante de 1a049546")
    parser.add_argument("--ref-t5b", type=Path, required=True, help="construction indépendante de c76bf80")
    args = parser.parse_args()
    args.budget = CpuBudget()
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

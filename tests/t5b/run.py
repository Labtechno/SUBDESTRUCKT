"""T5b. Croiser des binaires indépendants, réunir uniquement les résultats complets."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "tensor-integration"))
from compare import identical, require, verify_audio, observed, safety_negative, safety_pair, check_trace

AUDIO = ("NOTE", "MATRIX", "TIME", "RUN", "RT")
EDITOR = ("REG", "HOST", "STATE", "BAD", "R2", "UNDO", "UI", "HELP")
RENDER = ("DEFAULT", "OFF", "ON")
RATES = (44100, 48000, 96000)
CPU = ("T2-CPU-01", "T3-CPU-01", "CPU-NEG-01")
CORPUS = {f"{p:02}-{s}-{k}.bin": (rate, p == 0 and s != "A")
          for p in range(7) for s in "ABCD" for k, rate in enumerate(RATES)}
LIVE = {f"active-{k}.bin": (rate, True) for k, rate in enumerate(RATES)}


def ids(names):
    return [f"T5B-{name}-01" for name in names]


def command(out, name, args):
    journal = out / (name + ".log")
    status = out / (name + "_exit.txt")
    with journal.open("wb") as stream:
        try:
            code = subprocess.run(args, stdout=stream, stderr=subprocess.STDOUT, timeout=600).returncode
        except subprocess.TimeoutExpired:
            status.write_text("124\n")
            raise
    status.write_text(f"{code}\n")
    require(code in (0, 1), f"{name}, sortie anormale {code}")
    return journal.read_text(), code


def validate(name, log, code, expected):
    rows, summaries = {}, []
    for line in log.splitlines():
        if line.startswith("RESULT "):
            m = re.fullmatch(r"RESULT (\S+) (PASS|FAIL) (.+)", line)
            require(m and not summaries and m[1] not in rows, f"{name}, ligne invalide ou dupliquée {line}")
            rows[m[1]] = (m[2], m[3])
        elif line.startswith(name + " :"):
            summaries.append(line)
    count = len(expected)
    failed = sum(s == "FAIL" for s, _ in rows.values())
    require(len(rows) == count and sorted(rows) == sorted(expected), f"{name}, inventaire {list(rows)}")
    require(summaries == [f"{name} : {count} controles, {failed} echecs, {count} criteres rapportes"],
            f"{name}, synthèse incohérente {summaries}")
    require(code == int(failed > 0), f"{name}, code incohérent {code}")
    return rows


def cpu(out):
    # Le juge historique a le dernier mot, sans nouvel arrondi ni nouvelle mesure.
    log = (out / "t2_tests.log").read_text()
    listed = (HERE.parent / "expected_results.txt").read_text().splitlines()
    def read_suite(scope, raw):
        keys = [line.split()[1] for line in listed if line.startswith(scope + " ")]
        return validate(scope + "_tests", raw, int((out / (scope + "_exit.txt")).read_text()), keys)
    rows = read_suite("t2", log)
    five = read_suite("t5", (out / "t5_tests.log").read_text())
    failures = []
    cost, detail = five["T5-COST-01"]
    if cost != "PASS":
        failures.append("T5-COST-01 " + detail)
    for key in CPU:
        status, message = rows[key]
        inconclusive = None
        if status != "PASS":
            # Un FAIL complet reste un résultat. Seul un motif non concluant
            # confirmé par les journaux pourra être repris dans le bilan Mac.
            failures.append(key + " " + message)
            inconclusive = re.fullmatch(r"mesure non concluante (\[[^\]]+\])", message)
            if not inconclusive:
                continue
        required = {}
        for rate in (48000, 96000):
            for block in (64, 512):
                for preset in ("Init", "CrossMetal"):
                    prefix = f"{rate}-{block}-{preset}-"
                    if key == CPU[2] and prefix != "48000-64-CrossMetal-":
                        continue
                    for mode in ("vide", "charge"):
                        required[prefix + mode] = "FAIL valide (refus attendu)" if key == CPU[2] else "PASS"
                    if key == CPU[1]:
                        required[prefix + "prise"] = "prises vérifiées"
        if key == CPU[1] and not inconclusive:
            require("114688 prises vérifiées hors chauffe" in message, "prises T3")
        decisions = re.findall(r"^CPU " + key + r" (\S+) essai=(\d+) décision=(.+?) durée_s=", log, re.M)
        attempts, accepted = {}, {}
        for case, number, verdict in decisions:
            require(case in required and case not in accepted and int(number) == attempts.get(case, 0) + 1 <= 6,
                    f"{key}, essai hors série {case} {number}")
            attempts[case] = int(number)
            if verdict != "invalide":
                accepted[case] = verdict
        pending = []
        if inconclusive:
            proof = re.findall(r"^CPU détails " + key + r" invalides=.* non_concluants=(.+) échecs=\[\]$", log, re.M)
            require(proof == [inconclusive[1]], f"{key}, motif non concluant sans preuve concordante")
            pending = re.findall(r"'([^']+)'", proof[0])
            require(pending and str(pending) == proof[0], f"{key}, liste des non concluants invalide")
            for item in pending:
                case, _, reason = item.partition(" ")
                require(case in required and case not in accepted and not case.endswith("-prise"),
                        f"{key}, non concluant impossible {item}")
                n = attempts.get(case, 0) + 1
                exhausted = n == 7 and reason == "six essais imprécis"
                deadline = n <= 6 and (n > 1 or key == CPU[2])
                expired = deadline and reason == f"temps épuisé avant essai {n}"
                stopped = deadline and reason == f"essai {n} interrompu" and re.search(
                    rf"^CPU {key} {case} essai={n} interrompu ", log, re.M)
                require(exhausted or expired or stopped, f"{key}, motif sans preuve {item}")
                del required[case]
        require(accepted == required, f"{key}, décisions manquantes, divergentes ou surnuméraires")
        counts = re.findall(r"^CPU bilan " + key + r" invalides=\d+ reprises=\d+ non_concluants=(\d+) ", log, re.M)
        require(counts == [str(len(pending))], f"{key}, bilan incomplet")
    if failures:
        return "FAIL", " / ".join(failures)
    return "PASS", "32 cas, 8 remplacements, 114688 prises, deux ralentissements refusés, coût T5 conforme"


def altered(name, data):
    probe = bytearray(data)
    probe[4] ^= 1
    try:
        identical(name, data, probe)
    except ValueError as exc:
        require("octet 4," in str(exc), "bit altéré mal localisé")
        return
    raise ValueError(f"{name}, bit altéré accepté")


def renders(build, ref5, ref5b, out, work):
    presets = out / "presets"
    presets.mkdir()
    results = {}
    manifest = out / "audio-sha256.txt"
    original = {}
    probes = {}

    def render(binary, label, mode, corpus=CORPUS, traces=False):
        # Conserver aussi les deux scènes actives et leurs traces, même en cas d’écart.
        root = (out if traces else work) / label
        root.mkdir()
        raw, code = command(out, label, [binary, presets, root, mode])
        require(code == 0 and not re.search("^RESULT ", raw, re.M), f"pilote {label}, voir son journal")
        expected = set(corpus)
        if traces:
            expected.update(Path(n).stem + ".trace" for n in corpus)
        require({p.name for p in root.iterdir()} == expected, f"{label}, inventaire incorrect")
        current = {p.name: sha256(p.read_bytes()).hexdigest() for p in presets.iterdir()}
        if not original:
            require(set(current) == {f"{p:02}.sdpreset" for p in range(7)} and
                    all(p.stat().st_size for p in presets.iterdir()), "entrées T5 absentes")
            original.update(current)
            (out / "presets-sha256.txt").write_text("".join(f"{current[p]}  {p}\n" for p in sorted(current)))
        require(current == original, f"{label}, entrées modifiées")
        with manifest.open("a") as log:
            for name in sorted(expected):
                print(label, name, sha256((root / name).read_bytes()).hexdigest(), file=log)
        if label in ("default", "clean", "source", "via", "plain", "active"):
            probes[root] = observed(binary, presets, root, mode, corpus, traces)
        return root

    def pairs(roots, corpus=CORPUS, traces=False):
        safety_negative()
        for name, (rate, played) in corpus.items():
            first = (roots[0] / name).read_bytes()
            verify_audio(first, name, rate, played)
            for other in roots[1:]:
                safety_pair(out / "surete.txt", other.name, name, rate, first, (other / name).read_bytes(), probes[other])
            if traces:
                trace = Path(name).stem + ".trace"
                event = (roots[0] / trace).read_bytes()
                require(event and event == (roots[1] / trace).read_bytes(), f"événements différents {trace}")
                check_trace(trace, event, (probes[roots[1]][1] / trace).read_bytes())
        altered(name, first)

    def audible(muted, sounding, label):
        for name, (rate, _) in LIVE.items():
            quiet, played = (muted / name).read_bytes(), (sounding / name).read_bytes()
            verify_audio(quiet, name, rate, True)
            verify_audio(played, name, rate, True)
            require(quiet[:4] == played[:4] and quiet[4:] != played[4:], f"{label}, témoin inopérant {name}")

    legacy = ref5 / "t2_render"
    witness, candidate = ref5b / "t5b_render", build / "t5b_render"
    require(not witness.samefile(candidate) and not legacy.samefile(build / "t2_render"), "références confondues")
    for test in RENDER:
        try:
            if test == "DEFAULT":
                pairs([render(legacy, "T5", "ref"), render(build / "t2_render", "default", "candidate")])
                detail = "84 rendus au défaut identiques avant protection à 755d9a5, sortie exacte"
            elif test == "OFF":
                pairs([render(witness, "clean-ref", "clean")] +
                      [render(candidate, m, m) for m in ("clean", "source", "via")])
                muted = render(candidate, "muted", "muted", LIVE)
                for mode in ("notes", "curves"):
                    audible(muted, render(candidate, mode, mode, LIVE), mode)
                detail = "84 × 3 identiques avant protection au témoin sans TENSOR, sortie exacte, notes et courbes discriminantes aux trois fréquences"
            else:
                pairs([render(witness, "plain-ref", "plain"), render(candidate, "plain", "plain")])
                previous = render(witness, "active-ref", "active", LIVE, True)
                current = render(candidate, "active", "active", LIVE, True)
                pairs([previous, current], LIVE, True)
                audible(render(candidate, "on-muted", "muted", LIVE), current, "active")
                detail = "84 scènes et 3 lectures actives identiques avant protection à c76bf80, sortie exacte, événements et latences compris, effet audible vérifié"
            results[test] = ("PASS", detail + ", bit inversé détecté")
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            (out / f"{test}-difference.txt").write_text(str(error) + "\n")
            results[test] = ("FAIL", " ".join(str(error).splitlines()))
    return results


def main():
    if len(sys.argv) != 5:
        raise ValueError("usage : run.py <build> <sorties> <référence T5> <référence T5b>")
    build, out, ref5, ref5b = (Path(s).resolve() for s in sys.argv[1:])
    out.mkdir(parents=True, exist_ok=True)
    bundle = "SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3"
    host = build / "t5b_host_artefacts/Release/t5b_host"
    proofs = out / "preuves"
    proofs.mkdir()
    rows = {}
    for name, keys, args in (
            ("t5b_audio", AUDIO, [out / "audio"]),
            ("t5b_editor", EDITOR, [proofs, host, ref5b / bundle, build / bundle, ref5b / "t2_reference"])):
        raw, code = command(out, name, [build / name, *args])
        rows.update(validate(name, raw, code, ids(keys)))
    with tempfile.TemporaryDirectory(prefix="sbd-t5b-") as work:
        for key, result in renders(build, ref5, ref5b, out, Path(work)).items():
            rows[ids([key])[0]] = result
    rows["T5B-CPU-01"] = cpu(out.parent)
    inventory = [l.split()[1] for l in (HERE.parent / "expected_results.txt").read_text().splitlines()
                 if l.startswith("t5b ")]
    require(len(rows) == 17 and sorted(rows) == sorted(inventory), "inventaire t5b incomplet")
    failed = 0
    for key, (status, detail) in rows.items():
        print("RESULT", key, status, detail)
        failed += status == "FAIL"
    print(f"t5b_tests : {len(rows)} controles, {failed} echecs, {len(rows)} criteres rapportes")
    return int(failed != 0)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        sys.exit(f"Collecte T5b interrompue : {exc}")

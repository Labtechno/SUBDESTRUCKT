"""U1 moteur 1. Sur un clone local propre de la branche, à la racine :
python3 -B tests/u1-moteur1/run.py /chemin/neuf --juce /chemin/JUCE-9.0.6
La campagne autonome précède le passage Mac sur le même commit.
"""
import argparse
import hashlib
import itertools
from pathlib import Path
import platform
import re
import subprocess
import sys
from time import monotonic
from types import SimpleNamespace

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "tests/tensor-integration"))
import compare as judge

REF = "d1f7f359bf415ade71debae4099a4f5a0cb0eb84"
BASE = "af33a8a97a1c912fa0b4b259ac7bd844f95f37f4"
TREES = {"source": "6ccf720cbe47854663e5d57e7118642a1a1862bf",
         "plugin": "c2086c9fe2556532861b8a1a475095006c0ab23c"}
PRODUCT = {"source/engine/" + s for s in ("Chain.h", "Chain.cpp", "Engine.h", "Engine.cpp", "Telemetry.h")}
PRODUCT.add("source/dsp/ModSources.h")
TESTS = {"tests/u1-moteur1/" + s for s in
         ("drivers.cmake", "Cpu.cpp", "Render.cpp", "Realtime.cpp", "Observations.cpp", "run.py")}
# Une unité manquante ou différente suffit au refus. Les valeurs sont
# calculées à partir des entrées par witness et replay, jamais par le lecteur.
CRITERIA = {
    "P3": "168 x 20480 dates, 8 doubles, 4 retards, 3 types et ordre, 3 x 30780 dates moteur",
    "X4": "4 modes x 2 sens x 3 doses (0, 1/2, 1) x 2 canaux, retards inégaux et balance",
    "R6": "3 suiveurs x 2 valeurs x 192000 dates, attaque, opposition, silence et relâchement",
    "W6": "1 et 16 cases x 3 bords x 5 abscisses (-.25, 0, .5, 1, 1.25), 128 poids, banque, FM, synchro",
    "Z3": "5 entrées (-.25, 0, .5, 1, 1.25) x 4 lois x 2 ordres x 2 doses (0 et .5), OFF et dernier segment",
    "L4": "4 LFO x 192000 dates x NOTE et FREE, deux fronts, legato, boucle, délai, montée, lissage et maintien",
    "R2": "2 initialisations + 2 x 400 couples à 100 Hz, puis vitesse variable, graine et front final",
    "R4": "192000 pas de Heun x 2 valeurs, vitesses 1 et 17 Hz, nouvelle graine",
    "PERIM": "2 arbres, 6 fichiers produit au plus, 6 bancs, 0 autre modification, revue des fonctions",
    "SON": "12 configurations x chaque scène, latence et stéréo identiques à chaque bit",
    "ETAT": "2 portées x 2 instants x chaque rendu, relecture, refus, Dirty, Undo identiques",
    "REG": "782 paramètres, 6 préfixes, 2 générations, écarts nuls",
    "RT": "5 témoins fautifs, aucun appel interdit sur chacun des profils, banques et concurrence",
    "FILE": "90 cycles, 2 instances, 4 pertes signalées sur 260 paquets, 576000 dates à 30 Hz",
    "FERME": "64 blocs après chaque arrêt, aucun dépôt et mêmes seuils de temps que CPU",
    "CPU": "16 configurations par profil, 7 paires, 256+2048 blocs, limites et budget du juge TENSOR",
}
PREFIXES = (
    ("source/core/ParamTable.inc", 788,
     "11a1da17c324c88e05b9366bc595892bf108ce35ed6bed0663ef91a858b58ea3",
     "b7ae4196656b399f1c6626416e2370763e6bb91b395e01f76aead592f00dd4dc"),
    ("tests/core/expected_param_ids.txt", 785,
     "8af3f56fbb842a72e616a712f5fca3d0a87bb79ca227601963b03e48c3322128",
     "831136eff64d7cbe2ef69d505850c88250f78b4968014c9ae23fe08fbd39042c"),
    ("tests/host/expected_vst3_param_ids.txt", 786,
     "1423199faf1bf6979fcfc78760d3a0ea74cb3beff81787d0e6c751ad4649dba7",
     "4ef865e55d1372964670bfa5d53c72ae318d23217d8e0c399616351b5c73e4bc"),
)
check = judge.require


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def preflight():
    head = git("rev-parse", "HEAD")
    check(git("branch", "--show-current") == "feature/arch-g4-full-development", "branche")
    check(not git("status", "--porcelain"), "copie non propre")
    for path, digest in TREES.items():
        check(git("rev-parse", REF + ":" + path) == digest == git("rev-parse", BASE + ":" + path), path)
    files = set(git("diff", "--name-only", BASE, head).splitlines())
    check(files == TESTS | PRODUCT, "périmètre " + repr(files - PRODUCT - TESTS))
    check(not git("diff", "--name-only", REF, head, "--", "plugin", "ui"), "plugin ou ui")
    print("Arbres 2/2", head, git("rev-parse", "HEAD:source"), sorted(files), flush=True)
    return head


def build(work, name, revision, juce):
    src = work / name
    binary = work / (name+"-build")
    src.mkdir()
    with (work / (name+".log")).open("x") as log:
        with subprocess.Popen(["git", "archive", revision, "CMakeLists.txt", "cmake", "source", "plugin",
                               "tests", "ui", "docs/DA-CYBERNETIC-DAY/fonts", "tools/manual-audio"],
                              stdout=subprocess.PIPE, cwd=ROOT) as data:
            subprocess.run(["tar", "-xf", "-", "-C", src], stdin=data.stdout, check=True)
            check(data.wait() == 0, "archive")
        def run(*cmd):
            subprocess.run(cmd, check=True, stdout=log, stderr=subprocess.STDOUT)
        run("cmake", "-S", src, "-B", binary, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release",
            "-DSUBDESTRUCKT_JUCE_DIR="+str(juce),
            "-DCMAKE_PROJECT_SUBDESTRUCKT_INCLUDE="+str(HERE/"drivers.cmake"),
            "-DU1M_CANDIDATE="+("ON" if name == "candidate" else "OFF"))
        extra = ["u1m_observe", "u1m_rt", "t2_cpu"] if name == "candidate" else []
        run("cmake", "--build", binary, "-j", "6", "--target", "u1m_render", "u1m_cpu", *extra)


def register(work):
    check(len(PREFIXES) == 3, "listes")
    for name, count, a, b in PREFIXES:
        rows = (ROOT/name).read_bytes().splitlines(keepends=True)
        for n, digest in ((count-46, a), (count, b)):
            check(hashlib.sha256(b"".join(rows[:n])).hexdigest() == digest, name)
    for i in range(2):
        dest = work / ("gen"+str(i))
        subprocess.run([sys.executable, ROOT/"tools/gen_params.py", "--output-root", dest], cwd=ROOT, check=True)
        for name in ("source/core/ParamTable.inc", "docs/generated/PARAMETERS.md"):
            check((dest/name).read_bytes() == (ROOT/name).read_bytes(), name)


def render(work):
    register(work)
    for side in ("ref", "candidate"):
        subprocess.run([work/(side+"-build")/"u1m_render", work/side, work/(side+"-audio")], check=True)
    ids = ["-".join(map(str, row)) for row in itertools.product((44100,48000,96000),(64,256),(1,2),range(18))]
    files = ["REG.tsv"] + [s+ext for s in ids for ext in (".raw", ".state")]
    with (work/"empreintes.tsv").open("x") as output:
        for name in files:
            a, b = [(work/(side+"-audio")/name).read_bytes() for side in ("ref","candidate")]
            print(name, len(a), hashlib.sha256(a).hexdigest(), hashlib.sha256(b).hexdigest(), file=output)
            check(a, name)
            if name.endswith(".raw"):
                check(len(a) == 4+8*int(name.split("-")[0]), name)
                judge.identical(name, a, b)
            else:
                check(a == b, name+" différence d'état ou de registre")
    check(len(ids) == 216 and len(files) == 433, "inventaire des rendus")
    return {"SON":"216/216", "ETAT":"864/864", "REG":"782/782"}


def cpu(work, head):
    check(platform.system() == "Darwin" and platform.machine() == "arm64", "Mac requis")
    budget = judge.CpuBudget()
    args = SimpleNamespace(candidate=work/"candidate-build", ref=work/"ref-build", out=work, budget=budget)
    check(not (args.ref/"u1m_cpu").samefile(args.candidate/"u1m_cpu"), "indépendance")
    print(judge.cpu_negative(args,work), flush=True)
    cases = {}
    profiles = {1:"WT",2:"FM",3:"GLOBAL",0:"fermé",-1:"ouvert",101:"après-WT",102:"après-FM",103:"après-GLOBAL"}
    profiles.update({4:"X4",5:"R6",104:"après-X4",105:"après-R6"})
    profiles.update({6:"W6",7:"Z3",106:"après-W6",107:"après-Z3"})
    for k in range(4):
        profiles[8+k] = f"LFO{k+1}"
        profiles[108+k] = f"après-LFO{k+1}"
    for k, name in enumerate(("R2","R4","R2-R4-R6")):
        profiles[12+k] = name
        profiles[112+k] = "après-"+name
    for view, label in profiles.items():
        for rate, block, preset, kind in itertools.product((48000,96000),(64,512),(0,1),("vide","charge")):
            mode = ("A" if kind == "charge" else "V") + str(view)
            pair = ((args.ref/"u1m_cpu",mode),(args.candidate/"u1m_cpu",mode))
            cases[f"{label}-{rate}-{block}-{preset}-{kind}"] = (rate,block,preset,kind,pair)
    check(len(cases) == 480, "inventaire CPU")
    pending = list(cases)
    budget.begin()
    accepted = set()
    try:
        with (work/"cpu.tsv").open("x") as log:
            print("cas\tessai\tverdict\tref_med_us\tref_p95_us\tref_max_us\tcand_med_us\tcand_p95_us"
                  "\tcand_max_us\tdelta_med_points\tdelta_p95_points\tref_med_pct\tref_p95_pct"
                  "\tref_max_pct\tcand_med_pct\tcand_p95_pct\tcand_max_pct", file=log)
            for attempt in range(1,7):
                again = []
                for tag in pending:
                    now = monotonic()
                    deadline = budget.deadline(now, False) if attempt > 1 else None
                    check(deadline is None or deadline > now, "budget épuisé "+tag)
                    try:
                        verdict, row, _ = judge.cpu_attempt(args,work,cases[tag],work/"cpu",tag,attempt,
                                                            deadline,"U1M-CPU",head)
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
    return {"CPU":"480/480", "FERME":"256/256 blocs=960/960"}


def instruments(work):
    # Le résultat FERME n'est acquis qu'après le juge CPU.
    expected = {"P3":168,"X4":24,"R6":192000,"W6":60,"Z3":80,"L4":12,"R2":800,
                "R4":192000,"FILE":90,"RT":1952}
    results = {}
    closed = False
    for test in ("u1m_observe","u1m_rt"):
        result = subprocess.run([work/"candidate-build"/test], text=True, stdout=subprocess.PIPE)
        (work/(test+".txt")).write_text(result.stdout)
        print(result.stdout.replace("U1M-", "banc "), end="", flush=True)
        result.check_returncode()
        for line in result.stdout.splitlines():
            if line == "U1M-FERME blocs=960/960 en attente CPU":
                check(test == "u1m_rt" and not closed, "fermetures en double")
                closed = True
                continue
            match = re.fullmatch(r"U1M-(\w+) PASS ((\d+)/(\d+)(?: .*)?)", line)
            check(match, "résultat inconnu "+line)
            key, detail, got, count = match.groups()
            check(key not in results and int(got) == int(count) == expected.get(key), line)
            results[key] = detail
    check(closed and results.keys() == expected.keys(), "inventaire incomplet")
    return results


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("work", type=Path)
    parser.add_argument("--juce", type=Path, default=ROOT/"local-build/JUCE-9.0.6")
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir()
    check(len(CRITERIA) == 16, "critères")
    head = preflight()
    build(work,"ref",REF,args.juce)
    build(work,"candidate",head,args.juce)
    results = instruments(work)
    results.update(render(work))
    print("Rendus et états identiques", results["SON"], results["ETAT"], flush=True)
    results.update(cpu(work,head))
    check(preflight() == head, "changement de révision")
    results["PERIM"] = "12/12 arbres=2/2"
    check(results.keys() == CRITERIA.keys(), "inventaire global incorrect")
    summary = "".join(f"U1M-{key} PASS {results[key]}\n" for key in CRITERIA)
    (work/"verdicts.txt").write_text(summary)
    print(summary,end="")


if __name__ == "__main__":
    main()

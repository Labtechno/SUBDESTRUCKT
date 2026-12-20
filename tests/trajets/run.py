"""Independent, private Release exports only. Each run creates a fresh directory."""
from pathlib import Path
from hashlib import sha256
import subprocess
import sys
import platform
import itertools
from types import SimpleNamespace
from time import monotonic

root = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/"tests/tensor-integration"))
import compare as judge

check = judge.require


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(f):
    return sha256(f.read_bytes()).hexdigest()


def freeze(build, src, dest, presets):
    dest.mkdir()
    raw = dest/'renders'
    audio = dest/'audio'
    audio.mkdir()
    inputs = {f.name: digest(f) for f in presets.iterdir()}
    require(set(inputs) == {f"{i:02}.sdpreset" for i in range(7)}, "inputs")
    bundle = build/'SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3'

    def run(program, *args):
        print(program, *args, flush=True)
        subprocess.run([build/program, *args], check=True)

    run('trajets_Rendus', src, raw)
    run('surete_Etat', audio, bundle)
    run('surete_Audio', audio)
    for mode in ('hot', 'playing', 'prepared', 'prepared-stop'):
        run('surete_host', audio, bundle, mode)
    run('t2_render', presets, audio/'corpus', 'candidate')
    require(inputs == {f.name: digest(f) for f in presets.iterdir()}, "input mutation")
    for d, pattern, count in [(raw,'*.raw',216),(raw,'*.state',216),(audio,'*.bin',104),
                              (audio,'*.state',8),(audio,'corpus/*.bin',84)]:
        require(len(list(d.glob(pattern))) == count, pattern)
    with (dest/'manifest').open('x') as out:
        for name, value in sorted(inputs.items()):
            print(value, name, file=out)
        for folder in (raw, audio):
            for f in sorted(folder.rglob('*')):
                if f.is_file():
                    print(digest(f), f.relative_to(dest), file=out)


def cpu(out, ref, candidate):
    check(platform.system() == "Darwin" and platform.machine() == "arm64", "Mac arm64")
    budget = judge.CpuBudget()
    args = SimpleNamespace(candidate=candidate, ref=ref, out=out, budget=budget)
    check(not (ref/"trajets_CPU").samefile(candidate/"trajets_CPU"), "binaires indépendants")
    print(judge.cpu_negative(args, out), flush=True)
    cases = {}
    for mode, rate, block, preset in itertools.product("VA", (48000, 96000), (64, 512), (0, 1)):
        kind = "charge" if mode == "A" else "vide"
        for paths in ("N0A", "M1A", "M1B", "M4A", "M4B"):
            for marginal in ((False, True) if paths[1]=="4" else (False,)):
                source = candidate if marginal else ref
                pair = ((source/"trajets_CPU", mode+paths[0]+"0"+paths[2]),
                        (candidate/"trajets_CPU", mode+paths))
                tag = ("marginal-" if marginal else "") + f"{mode}{paths}-{rate}-{block}-{preset}"
                cases[tag] = (rate, block, preset, kind, pair)
    check(len(cases)==112, "inventaire CPU")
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
                                                            attempt, deadline, "TR-CPU", platform.platform())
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
    print("TR-CPU 80 + 32 coûts marginaux PASS")



def compare_dirs(ref, test):
    def files(d):
        return {p.relative_to(d) for p in d.rglob('*') if p.is_file()}
    require(files(ref) == files(test), "inventaire "+str(test))
    for f in sorted(files(ref)):
        judge.identical(str(f), (ref/f).read_bytes(), (test/f).read_bytes())


def compare(ref, test):
    require(digest(ref/'manifest')=="3e7078acfd8b108cd2c687865b3bfa41b6c7d1b40047dea7beb287fb00a991cf",
            "empreinte du § 15")
    for d in (ref,test):
        for line in (d/'manifest').read_text().splitlines()[7:]:
            expected, path = line.split(' ',1)
            require(digest(d/path)==expected,path)
    raw = next((ref/'renders').glob('*.raw')).read_bytes()
    for i,where in [(4,'échantillon 0 canal L'),(0,'latence')]:
        copy=bytearray(raw)
        copy[i]^=1
        try:
            judge.identical("TR-SON",raw,copy)
        except ValueError as exc:
            require(where in str(exc) and f"octet {i}," in str(exc), str(exc))
            print("rejet attendu",exc)
        else:
            raise ValueError("altération acceptée")
    compare_dirs(ref/'renders',test/'renders')
    compare_dirs(ref/'audio',test/'audio')
    require((ref/'manifest').read_bytes()==(test/'manifest').read_bytes(),"manifest")
    print("TR-PERIM TR-SON TR-TENSOR 216 + 188 PASS")


def variations(build,src,ref,dest,*prior):
    dest.mkdir()
    # Reconstituer les mêmes 1024 trames de préparation sur le § 15.
    # Les 216 rendus à froid déjà figés restent contrôlés séparément.
    warm=dest/'warm-reference'
    subprocess.run([ref.parent/'b0/trajets_Rendus',ref.parent/'ref',warm,'4'],check=True)
    compare_dirs(ref.parent/'warm0',warm)
    for variant in (1,2,3,4):
        folder=dest/str(variant)
        subprocess.run([build/'trajets_Rendus',src,folder,str(variant)],check=True)
        if variant==1:
            compare_dirs(ref/'renders',folder)
        elif variant in (2,4):
            compare_dirs(warm,folder)
            if variant==4:
                compare_dirs(dest/'2',folder)
        else:
            files=list(folder.glob('*.raw'))
            require(len(files)==216 and any(f.read_bytes()!=(ref/'renders'/f.name).read_bytes() for f in files),
                    "présence du mouvement audible")
        for d in prior:
            compare_dirs(d/str(variant),folder)
        print("variante",variant,216,"PASS",flush=True)


def scope(src, stage):
    files = ["source/core/ScenePaths.h","source/core/StateCodec.h","source/core/StateCodec.cpp","source/engine/ScenePaths.h","source/engine/Engine.h","source/engine/Engine.cpp","plugin/PluginProcessor.h","plugin/PluginProcessor.cpp","tests/trajets/drivers.cmake","tests/trajets/run.py","tests/trajets/Etat.cpp","tests/trajets/Horloge.cpp","tests/trajets/Rendus.cpp","tests/trajets/TempsReel.cpp","ui/u1/Fm.inc","ui/u1/ScenePaths.inc","ui/FlowReader.h","ui/FlowReader.cpp","ui/HelpBubbles.cpp","ui/u1/ScenePathsHelp.inc","tests/trajets/Interface.cpp"]
    git = lambda *args: subprocess.check_output(['git',*args],cwd=root,text=True).splitlines()
    for folder,oid in [('source','609577dc1010653936b02a39bf0ddfc563efc1e6'),
                       ('plugin','090959b807457a662eb0247ac22d3f239c0822c9')]:
        require(git("rev-parse","29cea2ad:"+folder)==[oid],folder)
    paths = ['source','plugin','ui','tests','tools']
    changed = set(git("diff","--name-only","29cea2ad","--",*paths)+
                  git("ls-files","--others","--exclude-standard","--",*paths))
    require(changed == set(files[:14 if stage.name=="T1" else 21]),str(changed))
    for name in set(git('ls-files','--',*paths)) | changed:
        require((src/name).read_bytes()==(root/name).read_bytes(), name)
    print("TR-PERIM",stage,len(changed),"PASS")


if __name__ == '__main__':
    args=list(map(Path,sys.argv[2:]))
    if sys.argv[1]=="ui":
        build, dest = args
        dest.mkdir()
        subprocess.run([build/"trajets_Interface", dest.resolve()], check=True)
    elif sys.argv[1]=="cpu":
        args[0].mkdir()
        cpu(*args)
    else:
        {"freeze":freeze, "compare":compare, "variations":variations, "scope":scope}[sys.argv[1]](*args)

"""T5-R1 : trois passes neuves et comparaison des entrées des trois références."""
import argparse
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tensor-integration"))
from compare import renders, require

CRITERION = "T5-R1-01"


def verify(args, work):
    # Le lanceur vérifie les commits et les arbres, puis construit chaque témoin
    # sans T2_CANDIDATE. Écarter aussi tout alias entre exécutables au lancement.
    builds = (args.ref_t2, args.ref_t3, args.ref, args.candidate)
    for a, b in combinations(builds, 2):
        require(not (a / "t2_render").samefile(b / "t2_render"), f"pilotes non indépendants : {a}, {b}")

    # Même pilote, vérifications et témoin négatif que T2/T3. Le troisième
    # témoin écrit lui-même les entrées lues par les deux passes du candidat.
    result = renders(args, work)
    roots = [work / "t2", work / "t3", work]
    for build, root in zip(builds[:2], roots[:2]):
        root.mkdir()
        subprocess.run([build / "t2_render", root / "presets", root / "ref", "ref"], check=True)
        require({f.name for f in (root / "ref").iterdir()} == {f.name for f in (work / "ref").iterdir()},
                f"{root.name} inventaire des rendus de référence")

    names = [f"{i:02}.sdpreset" for i in range(7)]
    for root in roots:
        require({f.name for f in (root / "presets").iterdir()} == set(names),
                f"{root.name} inventaire des entrées")
    with (args.out / "r1-presets-sha256.txt").open("w") as log:
        print("preset b4d73b8 1a049546 755d9a5", file=log)
        for name in names:
            data = [(root / "presets" / name).read_bytes() for root in roots]
            print(name, *(sha256(x).hexdigest() for x in data), file=log)
            require(data[0] and data[0] == data[1] == data[2], f"{name} entrée vide ou différente entre T2/T3/T5")
    return f"référence 755d9a5, 7 presets T2/T3 identiques, {result}"


def main():
    parser = argparse.ArgumentParser()
    for name in ("candidate", "out", "ref_t2", "ref_t3", "ref"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    try:
        args.out.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory() as work:
            message = verify(args, Path(work))
        failed = 0
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        failed = 1
        message = " ".join(str(error).splitlines())
    print("RESULT", CRITERION, "FAIL" if failed else "PASS", message)
    print(f"t5_render : 1 controles, {failed} echecs, 1 criteres rapportes")
    return failed


if __name__ == "__main__":
    sys.exit(main())

#!/bin/bash
# TENSOR T5, étape C et T5b. Le commit local est la seule entrée du passage.
set -euo pipefail
export TZ=Europe/Paris
root=$(cd "$(dirname "$0")/../.." && pwd -P)
cd "$root"
stop() { echo "Arrêt du passage Mac — $*" >&2; exit 1; }
[ "$#" -eq 0 ] || stop "lancer sans argument depuis la branche de développement"
[ "$(uname -sm)" = "Darwin arm64" ] || stop "macOS arm64 requis"
[ "$(git branch --show-current)" = feature/arch-g4-full-development ] || stop "branche incorrecte"
for tool in git cmake ninja python3 shasum tar; do command -v "$tool" >/dev/null || stop "$tool absent"; done
[ -z "${SBD_ONLY+x}" ] || stop "suite partielle interdite, retirer SBD_ONLY"
[ -z "${!SBD_*}" ] || stop "retirer les variables de test SBD_ avant le passage"
unset CFLAGS CXXFLAGS CPPFLAGS LDFLAGS CMAKE_GENERATOR CMAKE_BUILD_TYPE
COMMIT=$(git rev-parse HEAD)
short=${COMMIT:0:8}
export COMMIT
juce=${SUBDESTRUCKT_JUCE_DIR:-"$HOME/DEV/SUBDESTRUCKT/local-build/JUCE-9.0.6"}
[ "$(git -C "$juce" rev-parse HEAD)" = 654bdbc7a9db0dae90849b44abe91f339e9f0768 ] &&
  [ -z "$(git -C "$juce" status --porcelain)" ] || stop "JUCE 9.0.6 épinglé, copie propre requise"
ref2=b4d73b8aa3be83ef252968a06aa6ab6418ee5b64
ref3=1a049546e47d560751ff0504f35e9b098643ed10
ref5=755d9a57230781099166fc2dc1ece6fbd22b99f8
ref5b=c76bf801a9046b4a28a27444a31414039852d0a4
[ "$(git rev-parse "$ref2:source")" = e7c11634c87170efa6700df740ea90240b935c5a ] || stop "référence T2"
[ "$(git rev-parse "$ref3:source")" = 1d77242111caf17e8240721bbccddec3f12068cb ] || stop "référence T3"
[ "$(git rev-parse "$ref5:source")" = 967723e8b89662f1e941f36dead02194f87e5777 ] || stop "référence T5"
[ "$(git rev-parse "$ref5b^{commit}")" = "$ref5b" ] &&
  [ "$(git rev-parse "$ref5b:source")" = 8fe567ba1baabdb1468279d3da6f38b6c87b1b22 ] &&
  [ "$(git rev-parse "$ref5b:plugin")" = 882f18530cbf3646c35c079de410a76362ed7556 ] || stop "référence T5b"
[ "$(git hash-object tools/passage-mac/passage-mac.sh)" = "$(git rev-parse "$COMMIT:tools/passage-mac/passage-mac.sh")" ] || stop "lanceur différent du commit"

records="$root/docs/TENSOR/PASSAGES-MAC"
register="$records/REGISTRE.md"
archives="$HOME/DEV/SUBDESTRUCKT-PASSAGES-MAC"
mkdir -p "$records" "$archives"
[ -f "$register" ] && [ ! -L "$register" ] || stop "registre manquant"
mkdir "$archives/.passage-en-cours" || stop "passage en cours ou interruption à examiner"
trap 'rmdir "$archives/.passage-en-cours"' EXIT
# Un seul écrivain, une seule ligne par passage, uniquement en ajout.
[ -z "$(tail -c 1 "$register")" ] || stop "fin du registre incomplète à examiner"
previous=$(awk -F'|' -v sha="$COMMIT" '$3==" "sha" " {n++; last=$5} END{print n+0, last}' "$register")
read -r count last <<< "$previous"
[ "$count" -lt 3 ] || stop "trois passages sur ce commit"
[ "$count" = 0 ] || [ "$last" = "NON CONCLUANT" ] || stop "aucune reprise autorisée sur ce commit"
BUILD=$((count+1))
export BUILD
tag="$short-$BUILD"
report="$records/$tag"
archive="$archives/$tag.tar.gz"
[ ! -e "$archive" ] && [ ! -L "$archive" ] && [ ! -e "$report" ] || stop "relevé ou archive existants"
first=$(awk -F'|' '$5==" CONFORME " {print substr($3,2,8)"-"($4+0);exit}' "$register")
REFERENCE=0
BASELINE="$records/$first/resultats.txt"
paths=(source plugin ui cmake CMakeLists.txt tests)
if [ -z "$first" ]; then
  REFERENCE=1
  git diff --quiet beead3484a959a4bf1265a1080bca44bd71058fd "$COMMIT" -- "${paths[@]}" ||
    stop "la référence doit être le produit et les tests de l’envoi 0"
else
  [ -s "$BASELINE" ] || stop "état de référence manquant"
fi
export REFERENCE BASELINE
RUNNER_TEMP=$(mktemp -d /private/tmp/sbd-passage.XXXXXXXX)
export RUNNER_TEMP
src="$RUNNER_TEMP/src"
out="$src/out"
mkdir -p "$out" "$report"
export GITHUB_STEP_SUMMARY="$RUNNER_TEMP/inventaire.txt"
machine="$report/machine.txt"
hashes="$report/empreintes.txt"
results="$report/resultats.txt"
cpu="$report/cpu.txt"
phase=initialisation
verdict="ERREUR TECHNIQUE"
start=$(date +%s)
stamp() { date '+%Y-%m-%d %H:%M:%S %z'; }
load_mac() { printf '%s  %s  charge sur 1, 5 et 15 min %s\n' "$(stamp)" "$1" "$(sysctl -n vm.loadavg)"; }
stage() { phase=$1; printf '[%s] %s\n' "$(stamp)" "$phase" | tee -a "$out/etapes.txt"; }

close_passage() {
  local code=$1 digest="indisponible" elapsed
  trap - EXIT INT TERM HUP
  set +e
  cd "$root" || exit 1
  load_mac "fin du passage" >> "$machine"
  if [ ! -s "$results" ]; then
    for log in "$out"/*.log; do
      [ -f "$log" ] && grep '^RESULT ' "$log"
    done > "$results"
    [ ! -f "$out/gate.log" ] || cat "$out/gate.log" >> "$results"
  fi
  printf '\nFin de la phase %s, code %s, %s\n' "$phase" "$code" "$verdict" >> "$results"
  if [ -f "$out/t2_tests.log" ]; then
    grep '^CPU ' "$out/t2_tests.log" > "$cpu"
  else
    printf 'Mesure non exécutée\n' > "$cpu"
  fi
  if cp "$results" "$cpu" "$machine" "$hashes" "$out/" &&
     (set -C; COPYFILE_DISABLE=1 tar -czf - -C "$src" out > "$archive") &&
     digest=$(shasum -a 256 "$archive") && [ -n "$digest" ]; then
    digest=${digest%% *}
    printf '%s  %s.tar.gz\n' "$digest" "$tag" >> "$hashes" || { code=1; verdict="ERREUR TECHNIQUE"; }
  else
    echo "Erreur d’archivage, travail conservé dans $RUNNER_TEMP" >&2
    code=1
    verdict="ERREUR ARCHIVE"
  fi
  elapsed=$(( $(date +%s) - start ))
  printf ' %s | %s s | %s.tar.gz | %s |\n' "$verdict" "$elapsed" "$tag" "$digest" >> "$register" || code=1
  printf '%s — %s en %s s\n%s\nSHA-256 %s\n' "$tag" "$verdict" "$elapsed" "$archive" "$digest"
  if [ "$code" = 0 ] || [ "$verdict" = "NON CONCLUANT" ]; then
    # Export et compilations créés uniquement par cette invocation, jamais les archives.
    case "$RUNNER_TEMP" in /private/tmp/sbd-passage.????????) rm -rf -- "$RUNNER_TEMP" ;; esac
  else
    echo "Répertoire de diagnostic conservé dans $RUNNER_TEMP"
  fi
  rmdir "$archives/.passage-en-cours"
  exit "$code"
}

printf '| %s | %s | %s |' "$(stamp)" "$COMMIT" "$BUILD" >> "$register"
trap 'close_passage "$?"' EXIT
trap 'verdict=INTERROMPU; exit 130' INT TERM HUP
{
  echo "Commit $COMMIT"
  echo "Arbre $(git rev-parse "$COMMIT^{tree}")"
  for path in "${paths[@]}"; do echo "$path $(git rev-parse "$COMMIT:$path")"; done
  echo "JUCE $(git -C "$juce" rev-parse HEAD)"
} > "$hashes"
git cat-file commit "$COMMIT" > "$out/commit.txt"
{
  echo "Passage $tag, heure de Paris"
  echo "Modèle $(sysctl -n hw.model), $(sysctl -n machdep.cpu.brand_string), $(sysctl -n hw.logicalcpu) cœurs logiques"
  echo "macOS $(sw_vers -productVersion) ($(sw_vers -buildVersion)), $(uname -m)"
  cmake --version | head -1
  clang++ --version | head -1
  load_mac "début du passage"
} > "$machine"
stage "Export Git du commit $COMMIT"
git archive "$COMMIT" | tar -xf - -C "$src"
cd "$src"
stage "Préfixes T3 et T5, double génération"
check_prefixes() {
  python3 tools/gen_params.py --check-table source/core/ParamTable.inc
  test "$(head -n 742 source/core/ParamTable.inc | git hash-object --stdin)" = 0015d8e0b6504c6b59c3128998e64f93029f5d3b
  test "$(head -n 739 tests/core/expected_param_ids.txt | git hash-object --stdin)" = 1dfd83fc3fb45d20e78256c32e6e0b99d9a9ec08
  test "$(head -n 740 tests/host/expected_vst3_param_ids.txt | git hash-object --stdin)" = f703af1955f3d732fd41e32da26831d992a02ecb
  test "$(head -n 788 source/core/ParamTable.inc | git hash-object --stdin)" = 9cdc13c737a3cfaf7129272e847acefaae07655e
  test "$(head -n 785 tests/core/expected_param_ids.txt | git hash-object --stdin)" = ae6081433c70725031fda312ec82f3d8d2a3904f
  test "$(head -n 786 tests/host/expected_vst3_param_ids.txt | git hash-object --stdin)" = 2ec756ff0a6dc67abd0f520d2267e38f66f23dca
}
check_prefixes
for pass in 1 2; do
  python3 tools/gen_params.py --output-root "$RUNNER_TEMP/register-$pass" >> out/t3-prefix.txt 2>&1
  for generated in source/core/ParamTable.inc docs/generated/PARAMETERS.md; do
    cmp "$generated" "$RUNNER_TEMP/register-$pass/$generated" >> out/t3-prefix.txt 2>&1
  done
  check_prefixes
done
echo "T3 et T5 : six préfixes Git vérifiés, deux générations identiques" >> out/t3-prefix.txt
stage "Compilation Release arm64"
drivers="$src/tests/tensor-integration/drivers.cmake"
configure() {
  cmake -S "$1" -B "$2" -G Ninja -DCMAKE_BUILD_TYPE=Release -DSUBDESTRUCKT_JUCE_DIR="$juce" \
    -DSUBDESTRUCKT_BUILD_NUMBER="$BUILD" -DSUBDESTRUCKT_COMMIT="$3" \
    -DCMAKE_PROJECT_SUBDESTRUCKT_INCLUDE="$drivers" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON "${@:4}"
}
configure . build "$COMMIT" -DT2_CANDIDATE=ON > out/configure.log 2>&1
cmake --build build > out/build.log 2>&1
for lot in t2 t3 t5 t5b; do
  targets=(t2_reference t2_render t2_cpu)
  case "$lot" in
    t2) ref=$ref2 ;;
    t3) ref=$ref3 ;;
    t5) ref=$ref5; targets=(t2_render t5_pixels); drivers="$src/tests/t5/CMakeLists.txt" ;;
    t5b) ref=$ref5b; targets=(t2_reference t2_render t5b_render SUBDESTRUCKT_VST3); drivers="$src/tests/tensor-integration/drivers.cmake" ;;
  esac
  stage "Référence $lot $ref"
  echo "$lot $ref source $(git -C "$root" rev-parse "$ref:source")" >> out/references.txt
  refsrc="$RUNNER_TEMP/$lot-src"
  mkdir "$refsrc"
  git -C "$root" archive "$ref" CMakeLists.txt cmake source plugin tests ui docs/DA-CYBERNETIC-DAY/fonts tools/manual-audio |
    tar -xf - -C "$refsrc"
  if [ "$lot" = t5b ]; then
    echo "$lot $ref plugin $(git -C "$root" rev-parse "$ref:plugin")" >> out/references.txt
    configure "$refsrc" "$RUNNER_TEMP/$lot-ref" "$ref" -DT5B_REFERENCE=ON > "out/$lot-configure.log" 2>&1
  else
    configure "$refsrc" "$RUNNER_TEMP/$lot-ref" "$ref" > "out/$lot-configure.log" 2>&1
  fi
  cmake --build "$RUNNER_TEMP/$lot-ref" --target "${targets[@]}" > "out/$lot-build.log" 2>&1
done

wrapper=./build/subdestruckt_wrapper_tests_artefacts/Release/subdestruckt_wrapper_tests
{
  echo "SHA-256 des binaires"
  (
    cd "$RUNNER_TEMP"
    find src/build t2-ref t3-ref t5-ref t5b-ref -type f -perm -100 ! -path '*/CMakeFiles/*' -print |
      LC_ALL=C sort | while IFS= read -r item; do shasum -a 256 "$item"; done
  )
} >> "$hashes"

suite() {
  local name=$1 rc=0
  shift
  "$@" > "out/${name}_tests.log" 2>&1 || rc=$?
  printf '%s\n' "$rc" > "out/${name}_exit.txt"
}
stage "Mesure isolée T2, T3 et témoin"
load_mac "avant compare.py" >> "$machine"
suite t2 python3 tests/tensor-integration/compare.py "$RUNNER_TEMP/t2-ref" build out/t2 \
  --ref-t3 "$RUNNER_TEMP/t3-ref" --ref-t5b "$RUNNER_TEMP/t5b-ref"
load_mac "après compare.py" >> "$machine"

stage "T5, rendu indépendant et bancs"
suite t5 python3 tests/t5/run.py build out/t5 "$RUNNER_TEMP/t2-ref" "$RUNNER_TEMP/t3-ref" "$RUNNER_TEMP/t5-ref"

stage "T5b, rendus comparés, audio, hôte, éditeur et synthèse CPU"
suite t5b python3 tests/t5b/run.py build out/t5b "$RUNNER_TEMP/t5-ref" "$RUNNER_TEMP/t5b-ref"

stage "DA-05, CYBERNETIC DAY, TOOLS, panneau FM"
SBD_DA05_MATERIAL_TEST=1 "$wrapper" > out/da05-material.log 2>&1
SBD_DA05_OPACITY_TEST=1 "$wrapper" > out/da05-opacity.log 2>&1
SBD_DAY_WORKFLOW_TEST="$PWD/out/day-workflow" "$wrapper" > out/day-workflow.log 2>&1
SBD_RANDOM_TOOLS_TEST="$PWD/out/random-tools" "$wrapper" > out/random-tools.log 2>&1
r=0
SBD_FM_INTERACTION_TEST="$PWD/out/fm-interaction" "$wrapper" > out/fm-interaction-bench.log 2>&1 || r=$?
n=$(grep -c "^FM-INTERACTIONS FAIL " out/fm-interaction-bench.log || true)
if [ "$r" = 0 ] && [ "$n" = 0 ] && grep -q "^FM-INTERACTIONS RESULT 0 failures" out/fm-interaction-bench.log; then
  echo "RESULT FM-INTERACTIONS PASS banc du panneau FM de SOUND DESIGN : $(grep -c '^FM-INTERACTIONS PASS ' out/fm-interaction-bench.log) controles, 0 echec" > out/fm-interaction.log
else
  echo "RESULT FM-INTERACTIONS FAIL banc du panneau FM de SOUND DESIGN : code $r, $n controle(s) en echec" > out/fm-interaction.log
fi
stage "TENSOR natif et cœur"
suite tensor bash tests/tensor/run.sh build/tests/tensor
suite core ./build/subdestruckt_core_tests
stage "Wrapper JUCE"
suite wrapper "$wrapper" tests/host/expected_vst3_param_ids.txt out/ui_snapshot.png out/ui04_map.tsv

stage "Hôte VST3, bundle Release non installé"
host_rc=0
./build/subdestruckt_host_tests_artefacts/Release/subdestruckt_host_tests \
  "$PWD/build/SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3" \
  tests/host/expected_vst3_param_ids.txt > out/host.log 2>&1 || host_rc=$?
printf '%s\n' "$host_rc" > out/host_exit.txt

stage "Inventaire et barrière"
# Reprendre le bloc INV-01 du même commit sans adapter ses commandes à macOS.
awk '/^      - name: Inventaire des résultats \(INV-01\)/ {inv=1; next}
     inv && /^        run: \|/ {body=1; next}
     body && /^      - name:/ {exit}
     body {sub(/^          /,""); print}' .github/workflows/arch-g4.yml > out/inventaire.sh
inv=0
if grep -q '^exit \$miss' out/inventaire.sh; then
  bash out/inventaire.sh > out/inv.log 2>&1 || inv=$?
else
  inv=1
fi
echo "$inv" > out/inv_exit.txt
bash tests/t5/check-inventory.sh > out/t5-inventory.log 2>&1
bash tests/t5b/check-inventory.sh > out/t5b-inventory.log 2>&1
gate=0
bash tools/check_results.sh tests/expected_results.txt tests/known_failures.txt \
  "core=out/core_tests.log:$(cat out/core_exit.txt)" "wrapper=out/wrapper_tests.log:$(cat out/wrapper_exit.txt)" \
  "tensor=out/tensor_tests.log:$(cat out/tensor_exit.txt)" "t2=out/t2_tests.log:$(cat out/t2_exit.txt)" \
  "t5=out/t5_tests.log:$(cat out/t5_exit.txt)" "t5b=out/t5b_tests.log:$(cat out/t5b_exit.txt)" \
  > out/gate.log 2>&1 || gate=$?
echo "$gate" > out/gate_exit.txt

# Le refus brut est conservé. Un échec de structure reste bloquant.
rc=0
python3 - > "$results" 2> out/diagnostic.txt <<'PY' || rc=$?
import json
import os
from pathlib import Path
import re
import sys

# La barrière reste intacte. Le verdict Mac distingue ses refus structurels
# des contrôles individuels déjà en échec sur la machine de référence.
out = Path("out")
errors = []
def read(path):
    if not path.is_file():
        errors.append(f"{path} absent")
        return ""
    return path.read_text(errors="replace")

def listed(filename):
    return [s.split() for s in read(Path("tests") / filename).splitlines()
            if s.strip() and not s.startswith("#")]

known = {row[0] for row in listed("known_failures.txt")}
# Q9c. Le préfixe figé inclut tous les anciens identifiants, dans leur ordre.
from hashlib import sha256
rows = listed("expected_results.txt")
inventory = {scope + ":" + key for scope, key in rows}
prefix = b"".join(Path("tests/expected_results.txt").read_bytes().splitlines(keepends=True)[:692])
if sha256(prefix).hexdigest() != "7f1e2a3a78de7732f17ea759202271c124f812eef8ea261eb2b82e7e09e97bb9":
    errors.append("inventaire historique modifié")
u1 = {"wrapper:U1-" + key for key in ("VIE-01","VIE-02","RT-01","SON-01","ETAT-01","NOM-01",
     "GEO-01","INV-01","LIS-01","EN-01","HIT-01","KEY-01","HELP-01","AUTO-01","UNDO-01","DOT-01","VIE-03","VIE-04","VIE-05","VIE-06","MX-01","DRAG-01","COUT-01")}
historical = {key for key in inventory if key.startswith("wrapper:") and not key.startswith("wrapper:U1-")}
if len(rows) != len(inventory) or {k for k in inventory if k.startswith("wrapper:U1-")} != u1:
    errors.append("doublon ou inventaire U1 inattendu")
scopes = {s.split(":")[0] for s in inventory}
counts = {scope: sum(k.startswith(scope + ":") for k in inventory) for scope in scopes}
if counts != {"core": 246, "wrapper": 340 + len(u1), "tensor": 36, "t2": 8, "t5": 28, "t5b": 17}:
    errors.append(f"effectifs de l’inventaire inattendus {counts}")
ui = {"wrapper:" + key for key in """
    RG-FLOW UI04-CLIP TRK-G HUD-CTX B204-APPLY M1-APPLY MICRO-COLON ENG-TEXT BAR-R1
    RI-HOLD-02 RI-HOLD-05 MX-SYNC-01 MX-LAY-01 MX-COST-01 MO-RING-GAP-01 RP-TXT-01
    RP-GEST-01 BL-COST-01 S-COST-01""".split()}
cpu = {"t2:T2-CPU-01", "t2:T3-CPU-01", "t2:CPU-NEG-01"}
status, detail = {}, {}
host_results, host_summaries = [], []
t5b_summaries = []
for path in sorted(out.glob("*.log")):
    if path.name == "gate.log":
        continue
    scope = path.name[:-10] if path.name.endswith("_tests.log") else "annexe"
    for line in read(path).splitlines():
        if path.name == "host.log" and line.startswith("host_tests :"):
            host_summaries.append(line)
        if scope == "t5b" and line.startswith("t5b_tests :"):
            t5b_summaries.append(line)
        if not line.startswith("RESULT "):
            continue
        print(line)
        match = re.fullmatch(r"RESULT (\S+) (PASS|FAIL)(?: (.*))?", line)
        if not match:
            errors.append(f"{path} ligne invalide {line}")
            continue
        key, value, message = match.groups()
        if path.name == "host.log":
            if host_summaries:
                errors.append("résultat hôte après synthèse")
            host_results.append((key, value))
        if scope == "t5b" and (t5b_summaries or not message):
            errors.append(f"résultat T5b après synthèse ou sans détail {key}")
        name = f"{scope}:{key}"
        if name in status:
            errors.append(f"doublon {name}")
        status[name], detail[name] = value, message or ""

gate = read(out / "gate.log")
print("\nBarrière intégrale")
print(gate, end="\n" if not gate.endswith("\n") else "")
print("\nBilan Mac")
for group, names, expected in (("Interface historique", historical, 340), ("Interface U1", u1, 23)):
    passed = {k for k in names if status.get(k) == "PASS"}
    present = names & status.keys()
    print(group, len(present), "/", expected, "présents,", len(passed), "succès,",
          len(present - passed), "échecs, absents", sorted(names - present))
    if len(names) != expected or present != names:
        errors.append(f"{group} incomplet")
if {k for k in status if k.startswith("wrapper:")} != historical | u1:
    errors.append("ensemble des contrôles d’interface incorrect")
for key in sorted(u1):
    if status.get(key) != "PASS" or not detail.get(key):
        errors.append(f"échec, absence ou résultat vide {key}")
host_ids = {"G-20a", "G-20", "G-22", "G-21", "G-19h"}
if read(out / "host_exit.txt").strip() != "0":
    errors.append("sortie anormale du banc hôte")
if len(host_summaries) != 1 or not re.fullmatch(
        r"host_tests : [1-9]\d* controles, 0 echecs, 5 criteres rapportes", host_summaries[0]):
    errors.append(f"synthèse hôte invalide {host_summaries}")
if len(host_results) != 5 or set(host_results) != {(k, "PASS") for k in host_ids}:
    errors.append(f"cinq succès hôte distincts exigés, obtenu {host_results}")
print("Hôte VST3", sum(value == "PASS" for _, value in host_results), "/ 5")
for scope in sorted(scopes):
    if not re.search(rf"^{scope} : \d+ criteres .*code [01]$", gate, re.M):
        errors.append(f"synthèse de barrière absente ou code anormal pour {scope}")
    if read(out / f"{scope}_exit.txt").strip() not in ("0", "1"):
        errors.append(f"sortie anormale de {scope}")

failed = {k for k, v in status.items() if v == "FAIL" and k != "annexe:INV-01"}
missing = inventory - status.keys()
t5b_failures = sum(k.startswith("t5b:") for k in failed)
if (t5b_summaries != [f"t5b_tests : 17 controles, {t5b_failures} echecs, 17 criteres rapportes"] or
        read(out / "t5b_exit.txt").strip() != str(int(t5b_failures != 0))):
    errors.append(f"synthèse T5b ou code incohérent {t5b_summaries}")
refusals = set()
absent = set()
for line in gate.splitlines():
    if not line.startswith("BARRIERE : "):
        continue
    failure = re.match(r"BARRIERE : ECHEC NON ATTENDU \((\w+)\) : RESULT (\S+) FAIL ", line)
    lack = re.match(r"BARRIERE : (\w+) : resultats obligatoires absents .* : (.+)", line)
    if failure:
        refusals.add(":".join(failure.groups()))
    elif lack:
        absent.update(lack[1] + ":" + key for key in lack[2].split())
    elif line not in ("BARRIERE : PASS", "BARRIERE : REFUS"):
        errors.append(line)
if refusals != (failed & inventory) - known or absent != missing:
    errors.append("désaccord entre barrière et journaux")
red = bool(refusals or missing)
if (read(out / "gate_exit.txt").strip() != str(int(red)) or
        not gate.strip().endswith("BARRIERE : REFUS" if red else "BARRIERE : PASS")):
    errors.append("sortie de la barrière incohérente")

for prefix, count in (("TENSOR-", 36), ("T2-", 21), ("T3-", 20), ("T5-", 28), ("T5B-", 17), ("LOCK-", 3)):
    names = {k for k in inventory if k.split(":")[1].startswith(prefix)}
    print(prefix.rstrip("-"), sum(status.get(k) == "PASS" for k in names), "/", count)
    if len(names) != count:
        errors.append(f"inventaire incomplet pour {prefix}")
if not cpu <= inventory or "annexe:FM-INTERACTIONS" not in status:
    errors.append("contrôle CPU ou panneau FM manquant")
if status.get("annexe:INV-01") != "PASS":
    print("INV-01 à signaler, indisponible ou en échec sur le Mac")

issues = failed | missing
uncertain = {k for k in cpu & failed if re.fullmatch(r"mesure non concluante \[[^\]]+\]", detail[k])}
protected = {k for k in issues if k.startswith(("tensor:", "t2:", "t5:", "t5b:")) or
             k.split(":")[1].startswith(("TENSOR-", "T2-", "T3-", "T5-", "T5B-", "LOCK-"))}
# T5B-CPU-01 rapporte la décision existante. Exiger une correspondance exacte.
mirror = "t5b:T5B-CPU-01"
if uncertain and not (issues & protected - uncertain - {mirror}):
    keys = ("t2:T2-CPU-01", "t2:T3-CPU-01", "t2:CPU-NEG-01")
    message = " / ".join(k[3:] + " " + detail[k] for k in keys if k in uncertain)
    if mirror in failed and detail.get(mirror) == message:
        uncertain.add(mirror)
    else:
        errors.append("désaccord entre bilan T5b et mesures CPU non concluantes")
for key in sorted(protected - uncertain):
    errors.append(f"échec ou absence obligatoire {key}")
print("Échecs documentés", len(failed & known), "refus individuels", len(refusals),
      "absents", len(missing))
print("Succès parmi les 19 du n° 474", sorted(k for k in ui if status.get(k) == "PASS"))
different = issues - known - ui - protected
for key in sorted(different):
    print("Écart Mac", key, detail.get(key, "résultat absent"))
state = {k: status.get(k, "ABSENT") for k in sorted(issues)}
if os.environ["REFERENCE"] == "1":
    if len(different) > 5 or missing & (known | ui):
        errors.append("tolérance du premier passage dépassée ou contrôle déjà en échec au n° 474 absent")
else:
    baseline = read(Path(os.environ["BASELINE"]))
    previous = json.loads(next(line.split(" = ", 1)[1] for line in baseline.splitlines()
                               if line.startswith("État Mac = ")))
    for key in sorted(issues - uncertain):
        if previous.get(key) != state[key]:
            errors.append(f"nouvel échec ou absence {key}")
    print("Réussites depuis la référence", sorted(k for k in previous if status.get(k) == "PASS"))
for error in errors:
    print("Blocage", error)
if errors:
    sys.exit(1)
if uncertain:
    print("CPU non concluant", sorted(uncertain))
    sys.exit(2)
print("État Mac =", json.dumps(state, sort_keys=True))
PY
tail -n 10 "$results"
case "$rc" in
  0) verdict=CONFORME ;;
  2) verdict="NON CONCLUANT" ;;
  *) verdict=REFUS ;;
esac
exit "$rc"

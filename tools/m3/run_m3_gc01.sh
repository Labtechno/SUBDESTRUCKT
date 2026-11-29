#!/usr/bin/env bash
# SUBDESTRUCKT — ARCH-UI-04-R2-B2-07 — kit de mesure GC-01 sur Mac physique (PERF-KIT, PERF-M3 ; DB2-01 : M3 de base).
# Reproduit la méthode de la CI r2b2-evidence.yml sur la machine du propriétaire :
#   - même banc (tests/perf/Gc01Bench.cpp de l'arbre courant) et même référence logicielle figée 0517426 (son propre arbre) ;
#   - contrôle A/A sur la machine (binaire de référence contre lui-même), qui sert de plancher de bruit ;
#   - cinq alternances référence / courant (CE-B2-10), outils de verdict v3 (gc01_compare.py, gc01_campaign.py) ;
#   - parties absolues (GS-01-ABS, GS-02, GS-06) : gc01_absolute.py.
# Aucun fichier du dépôt n'est modifié ; tout est écrit dans le dossier de sortie, puis archivé (.tar.gz) pour être remis.
#
# Usage : tools/m3/run_m3_gc01.sh [--alternances N] [--aa N] [--rapide] [--juce <dossier JUCE 9.0.6>] [--sortie <dossier>]
#   --rapide : essai à blanc (mode rapide du banc, 1 alternance, 1 A/A) ; résultat non valable comme mesure
set -euo pipefail

REF_SHA="0517426a7cded57321aeaadd99a6883a64c3142d"
JUCE_TAG="9.0.6"
JUCE_SHA="654bdbc7a9db0dae90849b44abe91f339e9f0768"
ALT=5
AA=2
QUICK=""
JUCE_DIR=""
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
OUT=""

while [ $# -gt 0 ]; do
  case "$1" in
    --alternances) ALT="$2"; shift 2 ;;
    --aa) AA="$2"; shift 2 ;;
    --rapide) QUICK="rapide"; ALT=1; AA=1; shift ;;
    --juce) JUCE_DIR="$2"; shift 2 ;;
    --sortie) OUT="$2"; shift 2 ;;
    *) echo "option inconnue : $1" >&2; exit 2 ;;
  esac
done

cd "$ROOT"
CUR_SHA="$(git rev-parse HEAD)"
STAMP="$(date -u +%Y%m%dT%H%M%SZ)"
[ -n "$OUT" ] || OUT="$ROOT/../subdestruckt-m3-${CUR_SHA:0:7}-$STAMP"
mkdir -p "$OUT"
OUT="$(cd "$OUT" && pwd)"
WORK="$OUT/work"
mkdir -p "$WORK"
LOG="$OUT/kit.log"
exec > >(tee -a "$LOG") 2>&1

echo "== SUBDESTRUCKT : kit GC-01 sur machine physique (B2-07) =="
echo "sortie         : $OUT"
echo "commit courant : $CUR_SHA"
echo "reference      : $REF_SHA"
echo "alternances    : $ALT ; A/A : $AA ; mode : ${QUICK:-complet}"

# ---- machine (DB2-01 : M3 de base, minimum officiel ; une autre machine est mesurée mais signalée)
{
  echo "date (UTC)   : $STAMP"
  echo "commit       : $CUR_SHA"
  echo "reference    : $REF_SHA"
  if [ "$(uname -s)" = "Darwin" ]; then
    echo "macOS        : $(sw_vers -productName) $(sw_vers -productVersion) ($(sw_vers -buildVersion)), $(uname -m)"
    echo "modele       : $(sysctl -n hw.model 2>/dev/null || echo '?')"
    echo "processeur   : $(sysctl -n machdep.cpu.brand_string 2>/dev/null || echo '?')"
    echo "coeurs       : $(sysctl -n hw.perflevel0.physicalcpu 2>/dev/null || echo '?') performance + $(sysctl -n hw.perflevel1.physicalcpu 2>/dev/null || echo '?') efficacite"
    echo "memoire      : $(( $(sysctl -n hw.memsize) / 1073741824 )) Go"
    echo "alimentation : $(pmset -g batt 2>/dev/null | head -1 || echo '?')"
    echo "ecrans       : $(system_profiler SPDisplaysDataType 2>/dev/null | grep -E 'Resolution|Retina' | tr -s ' ' | paste -sd ';' - || echo '?')"
  else
    echo "systeme      : $(uname -a) (ESSAI : pas une machine de certification)"
  fi
} | tee "$OUT/machine.txt"
CPU="$(grep '^processeur' "$OUT/machine.txt" | cut -d: -f2- | xargs || true)"
case "$CPU" in
  "Apple M3") echo "machine : M3 de base (DB2-01) : mesure certifiante" ;;
  *) echo "ATTENTION : processeur « $CPU » : ce n'est pas un M3 de base ; la mesure est publiee comme complementaire, non certifiante (DB2-01)" ;;
esac

# ---- outils
for t in git cmake python3 c++; do command -v "$t" >/dev/null || { echo "outil manquant : $t" >&2; exit 1; }; done
GEN=""
command -v ninja >/dev/null && GEN="-G Ninja"

# ---- JUCE 9.0.6 épinglé
if [ -z "$JUCE_DIR" ]; then
  JUCE_DIR="$WORK/JUCE"
  [ -d "$JUCE_DIR" ] || git clone --quiet --depth 1 --branch "$JUCE_TAG" https://github.com/juce-framework/JUCE.git "$JUCE_DIR"
fi
[ "$(git -C "$JUCE_DIR" rev-parse HEAD)" = "$JUCE_SHA" ] || { echo "JUCE n'est pas au commit epingle $JUCE_SHA" >&2; exit 1; }

# ---- compilation Release : banc courant (arbre courant) et banc de référence (arbre 0517426)
echo "== compilation (Release) =="
cmake -S "$ROOT" -B "$WORK/build-cur" $GEN -DCMAKE_BUILD_TYPE=Release -DSUBDESTRUCKT_JUCE_DIR="$JUCE_DIR" > "$WORK/cmake-cur.log"
cmake --build "$WORK/build-cur" --target subdestruckt_gc01_bench > "$WORK/build-cur.log"
mkdir -p "$WORK/ref-src"
git -C "$ROOT" archive "$REF_SHA" | tar -x -C "$WORK/ref-src"
cmake -S "$WORK/ref-src" -B "$WORK/build-ref" $GEN -DCMAKE_BUILD_TYPE=Release -DSUBDESTRUCKT_JUCE_DIR="$JUCE_DIR" > "$WORK/cmake-ref.log"
cmake --build "$WORK/build-ref" --target subdestruckt_gc01_bench > "$WORK/build-ref.log"
CUR="$(find "$WORK/build-cur" -type f -name subdestruckt_gc01_bench -perm -u+x | head -1)"
REF="$(find "$WORK/build-ref" -type f -name subdestruckt_gc01_bench -perm -u+x | head -1)"
[ -x "$CUR" ] && [ -x "$REF" ] || { echo "banc introuvable apres compilation" >&2; exit 1; }
{
  echo "banc courant   : tests/perf/Gc01Bench.cpp blob $(git -C "$ROOT" hash-object tests/perf/Gc01Bench.cpp)"
  echo "banc reference : blob $(git -C "$ROOT" rev-parse "$REF_SHA:tests/perf/Gc01Bench.cpp")"
} | tee -a "$OUT/machine.txt"

echo "Fermez les autres applications, branchez le secteur, ne touchez plus la machine pendant la mesure."
[ -n "$QUICK" ] || sleep 10

# ---- A/A : référence contre elle-même (plancher de bruit de cette machine)
AAD="$OUT/aa"
mkdir -p "$AAD"
echo "== A/A ($AA alternance(s)) =="
for i in $(seq 1 "$AA"); do
  (cd "$OUT" && "$REF" "aa" "ref-aa-$i" "$REF_SHA" $QUICK)
  (cd "$OUT" && "$REF" "aa" "cur-aa-$i" "$REF_SHA" $QUICK)
done

# ---- campagne alternée référence / courant (CE-B2-10)
RUND="$OUT/campagne"
mkdir -p "$RUND"
echo "== campagne ($ALT alternance(s)) =="
for i in $(seq 1 "$ALT"); do
  (cd "$OUT" && "$REF" "campagne" "ref-${REF_SHA:0:7}-$i" "$REF_SHA" $QUICK)
  (cd "$OUT" && "$CUR" "campagne" "cur-${CUR_SHA:0:7}-$i" "$CUR_SHA" $QUICK)
done

# ---- verdicts : relatifs (outils v3, plancher A/A de cette machine) et absolus
echo "== verdicts =="
python3 "$ROOT/tools/gc01_compare.py" "$RUND" "$RUND/gc01-compare.csv" --aa="$AAD" > "$RUND/gc01-verdicts.txt" || true
python3 "$ROOT/tools/gc01_campaign.py" "$RUND" "$RUND/gc01-campagne.csv" --aa="$AAD" > "$RUND/gc01-campagne.txt" || true
python3 "$ROOT/tools/m3/gc01_absolute.py" "$RUND" "$OUT/machine.txt" > "$RUND/gc01-absolu.txt" || true
cat "$RUND/gc01-verdicts.txt" "$RUND/gc01-campagne.txt" "$RUND/gc01-absolu.txt" || true
[ -z "$QUICK" ] || echo "ESSAI A BLANC (mode rapide) : resultats non valables comme mesure" | tee "$OUT/ESSAI-A-BLANC.txt"

# ---- archive à remettre (sans les arbres de compilation)
ARCH="$OUT.tar.gz"
tar -czf "$ARCH" -C "$(dirname "$OUT")" --exclude="$(basename "$OUT")/work" "$(basename "$OUT")"
echo "== termine : archive a remettre : $ARCH =="

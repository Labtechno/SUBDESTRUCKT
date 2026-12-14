#!/bin/bash
# INV-01. Vérifier la portée indépendante et exercer les refus sans toucher aux vrais journaux.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
inv=tests/expected_results.txt
known=tests/known_failures.txt
sed -nE 's/^    "(T[23]-[A-Z0-9-]+)": .*/\1/p' tests/tensor-integration/compare.py | sort > "$tmp/cases"
awk '$1 == "t2" {print $2}' "$inv" | sort > "$tmp/ids"
grep -qx 'T2-R1-01' "$tmp/cases"
for id in T3-R1-01 T3-CPU-01 T3-REF-01; do grep -qx "$id" "$tmp/cases"; done
diff -u "$tmp/cases" "$tmp/ids"
diff -u "$tmp/cases" <(uniq "$tmp/cases")

check() {
  bash tools/check_results.sh "$inv" "$known" "t2=$tmp/test.log:$1"
}
n=$(awk 'END {print NR}' "$tmp/ids")
for mode in normal absent doublon echec interruption; do
  code=0
  awk '{print "RESULT " $1 " PASS simulation"}' "$tmp/ids" > "$tmp/results"
  case "$mode" in
    absent) tail -n +2 "$tmp/results" > "$tmp/test.log" ;;
    doublon) cat "$tmp/results" "$tmp/results" > "$tmp/test.log" ;;
    echec) sed '1s/ PASS / FAIL /' "$tmp/results" > "$tmp/test.log"; code=1 ;;
    *) cp "$tmp/results" "$tmp/test.log" ;;
  esac
  count=$(awk 'END {print NR}' "$tmp/test.log")
  if [ "$mode" != interruption ]; then
    echo "t2_tests : $n controles, $code echecs, $count criteres rapportes" >> "$tmp/test.log"
  fi
  if check "$code" > "$tmp/gate"; then
    [ "$mode" = normal ] || { echo "Acceptation indue t2 $mode"; exit 1; }
  else
    [ "$mode" != normal ] || { cat "$tmp/gate"; exit 1; }
    grep -q '^BARRIERE : REFUS' "$tmp/gate"
  fi
done
echo "INV-01 t2 : $n identifiants, témoin positif et quatre refus vérifiés"

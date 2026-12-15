#!/bin/bash
# INV-01. Vérifier la portée indépendante et exercer les refus sans toucher aux vrais journaux.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
inv=tests/expected_results.txt
known=tests/known_failures.txt
sed -nE '/^CASES = [{]$/,/^[}]$/s/^    "([A-Z0-9-]+)": .*/\1/p' tests/tensor-integration/compare.py | sort > "$tmp/cases"
awk '$1 == "t2" {print $2}' "$inv" | sort > "$tmp/ids"
for id in T2-R1-01 T2-REF-01 T2-FP-01 T2-CPU-01 T3-R1-01 T3-CPU-01 T3-REF-01 CPU-NEG-01; do
  grep -qx "$id" "$tmp/cases" || { echo "Critère t2 obligatoire absent : $id"; exit 1; }
done
diff -u "$tmp/cases" "$tmp/ids"
diff -u "$tmp/cases" <(uniq "$tmp/cases")

check() {
  bash tools/check_results.sh "$inv" "$known" "t2=$tmp/test.log:$1"
}
n=$(awk 'END {print NR}' "$tmp/ids")
awk '{print "RESULT " $1 " PASS simulation"}' "$tmp/ids" > "$tmp/results"
for mode in normal absent doublon echec interruption cpu-absent cpu-doublon cpu-accepte cpu-incertain cpu-erreur; do
  code=0
  case "$mode" in
    absent) grep -v '^RESULT T2-R1-01 ' "$tmp/results" > "$tmp/test.log" ;;
    doublon) cat "$tmp/results" "$tmp/results" > "$tmp/test.log" ;;
    echec) sed '/^RESULT T2-R1-01 /s/ PASS / FAIL /' "$tmp/results" > "$tmp/test.log"; code=1 ;;
    cpu-absent) grep -v '^RESULT CPU-NEG-01 ' "$tmp/results" > "$tmp/test.log" ;;
    cpu-doublon) awk '{print} $2 == "CPU-NEG-01" {print}' "$tmp/results" > "$tmp/test.log" ;;
    cpu-accepte|cpu-incertain|cpu-erreur)
      case "$mode" in
        cpu-accepte) detail="ralenti accepté" ;;
        cpu-incertain) detail="mesure non concluante" ;;
        cpu-erreur) detail="erreur technique" ;;
      esac
      sed "s/^RESULT CPU-NEG-01 PASS simulation$/RESULT CPU-NEG-01 FAIL $detail/" "$tmp/results" > "$tmp/test.log"
      code=1 ;;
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
    case "$mode" in
      cpu-absent) grep -q 'resultats obligatoires absents .*CPU-NEG-01' "$tmp/gate" ;;
      cpu-doublon) grep -q 'resultats dupliques .*CPU-NEG-01' "$tmp/gate" ;;
      cpu-*) grep -Fq "ECHEC NON ATTENDU (t2) : RESULT CPU-NEG-01 FAIL $detail" "$tmp/gate" ;;
    esac
  fi
done
echo "INV-01 t2 : $n identifiants, témoin positif et neuf refus vérifiés dont cinq pour CPU-NEG-01"

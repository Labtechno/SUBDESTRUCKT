#!/bin/bash
# T1 : un verdict par exécution, y compris en cas d'arrêt d'un des programmes.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd -P)"
bin="$(cd "${1:?dossier des exécutables TENSOR manquant}" && pwd -P)"
# Les tests H1-B écrivent des CSV. Ne jamais les déposer dans les sources.
work="$(mktemp -d "$bin/run.XXXXXXXX")"
trap 'rm -rf "$work"' EXIT
cd "$work"
total=0
failed=0
result() {
  total=$((total + 1))
  if [ "$2" = FAIL ]; then failed=$((failed + 1)); fi
  printf 'RESULT %s %s %s\n' "$1" "$2" "$3"
}

if awk 'NF != 2 || length($1) != 64 || $1 !~ /^[0-9a-f]+$/ || seen[$2]++ {bad=1}
        END {exit (bad || NR != 17)}' "$here/engine.sha256" &&
    (cd "$here/../../source/tensor" && shasum -a 256 -c "$here/engine.sha256"); then
  result TENSOR-COPY-01 PASS "17 SHA-256 conformes au commit 54d6786"
else
  result TENSOR-COPY-01 FAIL "empreintes du moteur ou inventaire non conformes"
fi

while read -r id exe arg; do
  code=0
  "$bin/$exe" ${arg:+"$arg"} </dev/null > "$id.log" 2>&1 || code=$?
  # Isoler la sortie des programmes du protocole RESULT de la barrière.
  sed 's/^/  /' "$id.log"
  if [ "$code" = 0 ]; then
    result "$id" PASS "$exe${arg:+ $arg}"
  else
    result "$id" FAIL "$exe${arg:+ $arg} (code $code)"
  fi
done < "$here/cases.txt"
echo "tensor_tests : $total controles, $failed echecs, $total criteres rapportes"
[ "$failed" = 0 ] && [ "$total" = 36 ]

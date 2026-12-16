#!/bin/bash
# À exécuter hors dépôt. Les dossiers copie/ et verrou/ restent en lecture seule.
set -euo pipefail
export LC_ALL=C
unset DC_INTACT
test -f build/original.o && test -f build/ref.o
cmp copie/source/dsp/Envelope.h verrou/source/dsp/Envelope.h
test "$(shasum -a 256 verrou/source/dsp/Envelope.h | cut -d' ' -f1)" = 6f29b2d4dba2d27b45e4fe448f3810a906467a9702af4116f25ddf9c3f1bfc42
python3 -B programme/sondes.py
cd build
cc=/usr/bin/c++
"$cc" --version
common=(-O3 -DNDEBUG -std=c++17 -arch arm64 -mmacosx-version-min=14.0)
product=("${common[@]}" -fPIC -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-sign-conversion)
bench=("${common[@]}" -fno-fast-math -ffp-contract=off)
link=(-O3 -DNDEBUG -arch arm64 -mmacosx-version-min=14.0 -Wl,-search_paths_first -Wl,-headerpad_max_install_names)
# Même binaire du compilateur et mêmes arguments de génération que pour Engine.cpp.o.
# Les chemins d'inclusion et des fichiers de dépendances pointent sur la copie.
set -x
"$cc" -I../verrou/source -Igenerated "${product[@]}" -MD -MT native.o -MF native.o.d -o native.o -c ../programme/native.cpp
"$cc" -I../copie/source -Igenerated "${product[@]}" -I../programme -I../copie/source/engine -MD -MT observe.o -MF observe.o.d -o observe.o -c observation-Engine.cpp
"$cc" -I../copie/tests -I../copie/source -Igenerated "${bench[@]}" -I../programme -MD -MT witness.o -MF witness.o.d -o witness.o -c observation-Audio.cpp
"$cc" -I../copie/source "${bench[@]}" -o analyse.o -c ../programme/analyse.cpp
"$cc" "${link[@]}" witness.o analyse.o native.o -o intact libsubdestruckt_core.a
"$cc" "${link[@]}" witness.o analyse.o native.o observe.o -o observe libsubdestruckt_core.a
set +x
for obj in ref original native observe witness analyse; do
  otool -tvV "$obj.o" > "$obj.asm"
done
test "$(grep -c -E 'fmadd[[:space:]]+d' native.asm)" = 1
if grep -E '[[:space:]](fmadd|fmsub|fnmadd|fnmsub)[[:space:]]' witness.asm; then exit 2; fi
if test "$#" -gt 0 && test "$1" = compile; then exit 0; fi
for exe in intact observe; do
  mkdir "$exe-traces"
  (
    cd "$exe-traces"
    if test "$exe" = intact; then export DC_INTACT=1; fi
    code=0
    "../$exe" . --transient > journal.txt 2>&1 || code=$?
    test "$code" = 1  # Le banc d'origine doit toujours rapporter les deux écarts.
    cmp transitoires.tsv ../transitoires.tsv
    cmp echantillons.tsv ../echantillons.tsv
  )
done
cmp intact-traces/interface.bin observe-traces/interface.bin
cmp intact-traces/journal.txt observe-traces/journal.txt
shasum -a 256 *-traces/interface.bin
cat observe-traces/journal.txt
python3 -B ../programme/bilan.py

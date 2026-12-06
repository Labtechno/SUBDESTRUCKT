#!/usr/bin/env bash
# Banc DA-04, Linux ou macOS. Aucun installateur à lancer.
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
work=${DA04_WORK:-"$repo/local-build/da04"}
juce_dir=${SUBDESTRUCKT_JUCE_DIR:-"$repo/local-build/JUCE-9.0.6"}
pin=654bdbc7a9db0dae90849b44abe91f339e9f0768
mkdir -p "$work" "$(dirname "$juce_dir")"
if [[ ! -d "$juce_dir" ]]; then
    git clone --quiet --depth 1 --branch 9.0.6 https://github.com/juce-framework/JUCE.git "$juce_dir"
fi
[[ "$(git -C "$juce_dir" rev-parse HEAD)" == "$pin" ]] || { echo "JUCE 9.0.6 épinglé est requis." >&2; exit 1; }
cmake -S "$repo/tools/da04" -B "$work/build" -DCMAKE_BUILD_TYPE=Release "-DSUBDESTRUCKT_JUCE_DIR=$juce_dir"
cmake --build "$work/build" --config Release --parallel 2
out=$(mktemp -d "$work/mesure-XXXXXXXX")
{
    date -u
    uname -smr
    if [[ "$(uname -s)" == Darwin ]]; then
        sw_vers; sysctl -n machdep.cpu.brand_string; sysctl -n hw.model
    else
        lscpu | sed -n '/Model name/p'; cat /sys/fs/cgroup/cpu.max 2>/dev/null || true
    fi
    echo "JUCE $pin"
    git -C "$repo" rev-parse HEAD 2>/dev/null || true
    cmake --version | head -n 1
} > "$out/machine.txt"
exe="$work/build/da04_lab"
[[ -x "$exe" ]] || exe="$work/build/Release/da04_lab"
"$exe" "$repo/docs/DA-CYBERNETIC-DAY" "$out"
if python3 -c 'from PIL import Image' 2>/dev/null; then
    python3 "$repo/tools/da04/compare.py" "$repo/docs/DA-CYBERNETIC-DAY" "$out"
fi
echo "Mesures et images : $out"

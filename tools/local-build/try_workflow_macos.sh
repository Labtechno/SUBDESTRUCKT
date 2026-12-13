#!/bin/bash
# Essai prive demande par le proprietaire : compiler le commit choisi, verifier
# le VST3 avec pluginval, sauvegarder l'installation et ouvrir Installer. Ce
# chemin n'est PAS une livraison qualifiee ; build_local_macos.sh reste inchange.
# Commit : option --commit=<sha> ; sans elle, le commit de la copie de travail
# (HEAD). Decision du proprietaire du 13 decembre 2026 (« Commit en argument ») :
# plus de commit « pin trial » pour changer la revision essayee.
set -euo pipefail
die() { echo "ARRET : $*" >&2; exit 1; }
trap 'echo "Essai interrompu ligne $LINENO. Aucune installation automatique. Consultez les journaux indiques." >&2' ERR

usage="Usage : bash tools/local-build/try_workflow_macos.sh --juce-licence=<choix deja declare> [--commit=<sha>]"
licence=""
commit_arg=""
for arg in "$@"; do
  case "$arg" in
    --juce-licence=starter|--juce-licence=agplv3|--juce-licence=autre)
      [ -z "$licence" ] || die "Option --juce-licence donnee deux fois."
      licence="${arg#*=}" ;;
    --commit=*)
      [ -z "$commit_arg" ] || die "Option --commit donnee deux fois."
      commit_arg="${arg#*=}"
      [[ "$commit_arg" =~ ^[0-9a-fA-F]{7,40}$ ]] || die "Empreinte de commit invalide : 7 a 40 caracteres hexadecimaux attendus." ;;
    *) die "Argument inattendu : $arg. $usage" ;;
  esac
done
[ -n "$licence" ] || die "$usage"
[ "$(uname -s)" = Darwin ] && [ "$(uname -m)" = arm64 ] || die "Ce script se lance sur votre Mac Apple Silicon."
for tool in git cmake ninja xcrun curl shasum unzip ditto codesign lipo pkgutil pkgbuild productbuild plutil open; do
  command -v "$tool" >/dev/null || die "Outil absent : $tool"
done

root="$(cd "$(dirname "$0")/../.." && pwd -P)"
commit="$(git -C "$root" rev-parse --verify --quiet "${commit_arg:-HEAD}^{commit}")" \
  || die "Commit introuvable ou ambigu : ${commit_arg:-HEAD}. Executez git fetch origin, ou donnez une empreinte plus longue."
paths=(CMakeLists.txt cmake source plugin ui packaging docs/DA-CYBERNETIC-DAY/fonts .github/workflows/arch-g4.yml)
for path in "${paths[@]}"; do
  git -C "$root" cat-file -e "$commit:$path" 2>/dev/null || die "Le commit ${commit:0:7} ne contient pas $path : choisissez un commit plus recent."
done
work="$root/local-build"
[ ! -L "$work" ] || die "local-build est un lien symbolique."
mkdir -p "$work"
trial="$(mktemp -d "$work/essai-${commit:0:7}-XXXXXX")"
echo "ESSAI PRIVE CYBERNETIC DAY — qualification complete encore ouverte"
echo "Commit essaye : $(git -C "$root" log -1 --date=short --format='%h — %s (%cd)' "$commit")"
if [ -z "$commit_arg" ] && [ -n "$(git -C "$root" status --porcelain --untracked-files=no)" ]; then
  echo "Note : vos modifications locales non versees ne sont pas compilees (export exact du commit)."
fi
echo "Dossier et journaux : $trial"
src="$trial/src"
mkdir "$src"
# Export exact, sans toucher aux modifications eventuelles de la copie de travail.
git -C "$root" archive "$commit" "${paths[@]}" | tar -xf - -C "$src"
pin() { sed -n "s/^ *$1: \"\(.*\)\"/\1/p" "$src/.github/workflows/arch-g4.yml" | head -1; }
juce_tag="$(pin JUCE_TAG)"; juce_sha="$(pin JUCE_SHA)"
version="$(pin VERSION)"; min_macos="$(pin MIN_MACOS)"
pv_version="$(pin PLUGINVAL_VERSION)"; pv_sha="$(pin PLUGINVAL_SHA256)"
for value in "$juce_tag" "$juce_sha" "$version" "$min_macos" "$pv_version" "$pv_sha"; do
  [ -n "$value" ] || die "Dependance non epinglee."
done
juce="$work/JUCE-$juce_tag"
if [ ! -e "$juce" ]; then
  git clone --quiet --depth 1 --branch "$juce_tag" https://github.com/juce-framework/JUCE.git "$juce"
fi
[ "$(git -C "$juce" rev-parse HEAD)" = "$juce_sha" ] || die "Version JUCE inattendue."
[ -z "$(git -C "$juce" status --porcelain --untracked-files=all)" ] || die "La copie JUCE a ete modifiee."

build_number="$(date +%y%j%H%M)"
run_logged() {
  local name="$1"; shift
  echo "$name — journal : $trial/$name.log"
  if ! "$@" > "$trial/$name.log" 2>&1; then
    tail -n 25 "$trial/$name.log"
    die "$name a echoue ; installation non ouverte."
  fi
}
run_logged configure cmake -S "$src" -B "$trial/build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DSUBDESTRUCKT_JUCE_DIR="$juce" -DSUBDESTRUCKT_BUILD_TESTS=OFF \
  -DSUBDESTRUCKT_BUILD_NUMBER="$build_number" -DSUBDESTRUCKT_COMMIT="$commit"
run_logged compilation cmake --build "$trial/build" --target SUBDESTRUCKT_VST3 --parallel 8
raw="$trial/build/SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3"
run_logged signature bash "$src/packaging/build_packages.sh" --prepare-only "$raw" "$trial/prepared" \
  "$version" "$build_number" "$commit" "$min_macos"
bundle="$trial/prepared/signed/SUBDESTRUCKT.vst3"

pv_zip="$work/tools/pluginval-$pv_version.zip"
mkdir -p "$work/tools"
if [ ! -f "$pv_zip" ]; then
  curl --fail --location --output "$trial/pluginval.zip" \
    "https://github.com/Tracktion/pluginval/releases/download/$pv_version/pluginval_macOS.zip"
  echo "$pv_sha  $trial/pluginval.zip" | shasum -a 256 -c - || die "Archive pluginval non conforme."
  cp "$trial/pluginval.zip" "$pv_zip"
fi
echo "$pv_sha  $pv_zip" | shasum -a 256 -c - || die "Archive pluginval non conforme."
unzip -q "$pv_zip" -d "$trial/pluginval"
run_logged pluginval "$trial/pluginval/pluginval.app/Contents/MacOS/pluginval" \
  --strictness-level 10 --timeout-ms 900000 --validate "$bundle"
codesign --verify --strict "$bundle"

# Mention d'essai dans le paquet local, sans changement du code du plugin.
for page in installer_welcome installer_conclusion; do
  sed 's|<body>|<body><p><b>ESSAI PRIVE — qualification complete encore ouverte. Validation locale : pluginval uniquement.</b></p>|' \
    "$src/packaging/resources/$page.html" > "$trial/$page.html"
  cp "$trial/$page.html" "$src/packaging/resources/$page.html"
done
run_logged paquet bash "$src/packaging/build_packages.sh" --prepared "$bundle" "$trial/packages" \
  "$version" "$build_number" "$commit" "$min_macos"

user_bundle="$HOME/Library/Audio/Plug-Ins/VST3/SUBDESTRUCKT.vst3"
[ ! -e "$user_bundle" ] && [ ! -L "$user_bundle" ] || die "Une copie utilisateur existe : $user_bundle. Signalez ce message avant l'installation pour eviter un doublon."
installed="/Library/Audio/Plug-Ins/VST3/SUBDESTRUCKT.vst3"
[ ! -L "$installed" ] || die "L'installation actuelle est un lien symbolique."
mkdir "$trial/sauvegarde"
if [ -e "$installed" ]; then
  ditto "$installed" "$trial/sauvegarde/SUBDESTRUCKT.vst3"
fi
manifest="/Library/Application Support/Labtechno/SUBDESTRUCKT/install-manifest.txt"
if [ -f "$manifest" ]; then cp "$manifest" "$trial/sauvegarde/install-manifest.txt"; fi
cat > "$trial/ESSAI-PRIVE.txt" <<EOF
SUBDESTRUCKT $version-b$build_number — essai prive
Commit : $commit
Licence JUCE declaree : $licence
pluginval rigueur 10 : PASS
Suite complete coeur/wrapper et GC-01 : NON EXECUTEE par ce script.
Qualification complete : OUVERTE (voir rapport de la revision sur GitHub).
Sauvegarde persistante avant installation : $trial/sauvegarde
Ne pas diffuser ce binaire. Les presets et projets ne sont pas modifies.
EOF
echo "Compilation terminee. Fermez Reason puis suivez l'installateur."
echo "Sauvegarde conservee : $trial/sauvegarde"
echo "Version a essayer : $version-b$build_number (${commit:0:7})"
open "$trial/packages/SUBDESTRUCKT_Installer.pkg"

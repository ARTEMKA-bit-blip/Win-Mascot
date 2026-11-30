#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
project_root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
build_dir=$(realpath -- "${1:-$project_root/build}")
mode=${2:-switching}
[[ -f "$build_dir/effect-id.txt" ]] || { echo 'Configure and build first.' >&2; exit 1; }
case "$mode" in
    switching) driver="$project_root/tools/test_switching.py" ;;
    animation) driver="$project_root/tools/test_session.py" ;;
    *) echo 'Usage: tools/test-kwin.sh [build-directory] [switching|animation]' >&2; exit 1 ;;
esac
cmake --build "$build_dir" --target winmascot-test-probe
read -r effect_id < "$build_dir/effect-id.txt"
test_root="$build_dir/isolated-test-$mode"
mkdir -p "$test_root/data/kwin/effects" "$test_root/config"
mkdir -p "$test_root/data/kwin/effects/$effect_id" "$test_root/data/kwin/effects/win-mascot-switcher-probe"
cp -a -- "$build_dir/package/." "$test_root/data/kwin/effects/$effect_id/"
cp -a -- "$build_dir/test-probe/." "$test_root/data/kwin/effects/win-mascot-switcher-probe/"
cat > "$test_root/config/kwinrc" <<CFG
[Effect-$effect_id]
Duration=4000
CharacterHeight=320
CenterWindows=true
[Plugins]
scaleEnabled=false
fadeEnabled=false
CFG
# Every D-Bus call and test window belongs to this separate virtual compositor.
# No install, activation or restart is performed on the user's actual desktop.
env -u MANGOHUD DISABLE_MANGOHUD=1 WIN_MASCOT_BUILD_DIR="$build_dir" \
    XDG_CONFIG_HOME="$test_root/config" XDG_DATA_HOME="$test_root/data" \
    XDG_DATA_DIRS=/usr/local/share:/usr/share QT_QPA_PLATFORM=wayland \
    dbus-run-session -- kwin_wayland --virtual --width 1280 --height 720 \
    --socket win-mascot-test --no-lockscreen --no-global-shortcuts --no-kactivities \
    --exit-with-session "$driver" > "$build_dir/isolated-$mode.log" 2>&1

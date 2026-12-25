#!/usr/bin/env bash
# Run the game under wine from a private test copy, outside Steam (no DRM).
# Needs your own copy of the game: orig/LEGOBatman.exe (verified) and the
# installed game data in GAME_DIR. Nothing from the game is in this repo.
# GOG's build works too, there or as orig/LEGOBatmanGOG.exe with VERSION=gog:
# it then has play/gog/ to itself.
#
#   tools/play.sh setup     build play/game (symlinks to GAME_DIR, a copy of
#                           the exe) and the wine prefix
#   tools/play.sh run [...] start the game (extra args go to the game)
#
# Settings (environment):
#   WINDOW=1280x720    window size (default), the game's own -Windowed mode:
#                      title bar with maximize/fullscreen, quick to close
#   FULLSCREEN=1       -Fullscreen inside a wine virtual desktop of RES
#   RES=1920x1080      fullscreen resolution; without the virtual desktop the
#                      game sees no display modes (0x0) and drops to 640x480
#   DXVK=0             don't install DXVK (Direct3D 9 over Vulkan); wine's
#                      OpenGL d3d9 can't reach NVIDIA from a nix wine on NixOS
#   WINE=/path/wine    a specific wine (default: `wine` on PATH, else nix)
#   WINETRICKS=...     a specific winetricks (only used to install DXVK)
#   D3DX9_DLL=...      your own d3dx9_35.dll instead of the one extracted
#                      from the game's DirectX redist cab
#   PLAY_PREFIX=...    wine prefix to use (default play/prefix)
#   GAME_DIR=...       installed game directory (default ./game)
#   GAME_EXE=LEGOBatman.exe
#                      the exe in play/game to start (make hybrid: LB1.exe)
#   HEADLESS=1         no window: run inside gamescope's headless backend
#                      (make playtest)
#
# The exe and anything you drop next to it (e.g. a test dinput8.dll) live
# only in play/game; the Steam install is never written.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
# which build of the game, picked as tools/match.py picks it
if [ -z "${EXE:-}" ]; then
  EXE=$ROOT/orig/LEGOBatman.exe
  [ "${LB1_VERSION:-}" = gog ] && [ -f "$ROOT/orig/LEGOBatmanGOG.exe" ] && EXE=$ROOT/orig/LEGOBatmanGOG.exe
fi
sum=$(sha1sum "$EXE" 2>/dev/null | cut -d' ' -f1 || true)
BUILD=$(awk -v sum="$sum" '$1 == sum { print $2 == "orig/LEGOBatmanGOG.exe" ? "gog" : "steam" }' "$ROOT/orig/checksum.sha1")
# GOG's has a directory of its own, as in tools/hybrid.py
if [ "$BUILD" = gog ]; then PLAY=${PLAY:-$ROOT/play/gog}; else PLAY=${PLAY:-$ROOT/play}; fi
GAME_DIR=$(readlink -f "${GAME_DIR:-$ROOT/game}")
export WINEPREFIX=${PLAY_PREFIX:-$PLAY/prefix}
export WINEDEBUG=${WINEDEBUG:--all}
WINE=${WINE:-wine}
WINETRICKS=${WINETRICKS:-winetricks}
GAME_EXE=${GAME_EXE:-LEGOBatman.exe}

if ! command -v "$WINE" >/dev/null ||
  { [ "${HEADLESS:-0}" = 1 ] && ! command -v gamescope >/dev/null; }; then
  command -v nix >/dev/null || { echo "play: need wine (or set WINE=/path/to/wine), and gamescope for HEADLESS=1" >&2; exit 1; }
  exec nix develop "$ROOT#play" --command "$0" "$@"
fi

reg() {   # the game is a 32-bit exe: write the 32-bit registry view
  "$WINE" reg add 'HKLM\SOFTWARE\Warner Bros Interactive Entertainment\LEGOBatman' /reg:32 /f "$@" >/dev/null
}

install_d3dx9() {
  # Microsoft's d3dx9_35 (what Steam's DXSETUP installs): wine's builtin
  # cannot compile the game's HLSL shaders, so the screen stays mostly black.
  local dst="$WINEPREFIX/drive_c/windows/syswow64/d3dx9_35.dll" cab tmp
  if [ -n "${D3DX9_DLL:-}" ]; then
    cp -f "$D3DX9_DLL" "$dst"
    echo "play: d3dx9_35 from $D3DX9_DLL"
  else
    for cab in "$GAME_DIR"/{,__redist/}DirectX/*d3dx9_35_x86.cab; do # Steam, GOG
      [ -f "$cab" ] && break
      cab=
    done
    if [ -z "$cab" ]; then
      echo "play: no d3dx9_35 cab in $GAME_DIR/DirectX or __redist/DirectX and no D3DX9_DLL; shaders will likely fail" >&2
      return
    fi
    command -v cabextract >/dev/null || { echo "play: need cabextract (or set D3DX9_DLL)" >&2; exit 1; }
    tmp=$(mktemp -d)
    cabextract -q -d "$tmp" "$cab"
    cp -f "$tmp/d3dx9_35.dll" "$dst"
    rm -rf "$tmp"
    echo "play: d3dx9_35 from the game's $(basename "$cab")"
  fi
  "$WINE" reg add 'HKCU\Software\Wine\DllOverrides' /v d3dx9_35 /t REG_SZ /d native /f >/dev/null
}

setup() {
  [ -f "$GAME_DIR/GAME.DAT" ] || { echo "play: GAME_DIR=$GAME_DIR has no GAME.DAT" >&2; exit 1; }
  [ -n "$BUILD" ] || { echo "play: $EXE is missing or not verified (make verify)" >&2; exit 1; }
  mkdir -p "$PLAY/game"
  for f in "$GAME_DIR"/*; do
    n=$(basename "$f")
    case "$n" in *.exe|*.EXE|dinput8.dll) continue ;; esac
    ln -sfn "$f" "$PLAY/game/$n"
  done
  cp -f "$EXE" "$PLAY/game/LEGOBatman.exe"
  echo "play: game copy in $PLAY/game (data symlinked from $GAME_DIR)"
  "$WINE" wineboot -u >/dev/null 2>&1 || true
  # what the install scripts set up: Steam's (21000_install.vdf) and GOG's, same keys
  reg /v PathVal /t REG_SZ /d "$("$WINE" winepath -w "$PLAY/game")"
  reg /v SilentVal /t REG_DWORD /d 0
  reg /v LanguageVal /t REG_DWORD /d 1033
  install_d3dx9
  echo "play: prefix ready in $WINEPREFIX"
}

config() {   # pcconfig.txt: the game writes it on first run; pin our sizes in it
  local cfg
  cfg=$(find "$WINEPREFIX/drive_c/users" -path '*LEGO Batman/pcconfig.txt' 2>/dev/null | head -1)
  [ -n "$cfg" ] || return 0
  sed -i -E "s/^($1 +)[0-9]+/\\1$2/" "$cfg"
}

run() {
  [ -f "$PLAY/game/LEGOBatman.exe" ] || setup
  [ -f "$PLAY/.dxvk" ] && mv -f "$PLAY/.dxvk" "$WINEPREFIX/.lb1-dxvk"   # older marker location
  if [ "${DXVK:-1}" = 1 ] && [ ! -f "$WINEPREFIX/.lb1-dxvk" ]; then
    command -v "$WINETRICKS" >/dev/null || { echo "play: need winetricks for DXVK (or DXVK=0)" >&2; exit 1; }
    WINE="$WINE" "$WINETRICKS" -q dxvk && touch "$WINEPREFIX/.lb1-dxvk"
  fi
  cd "$PLAY/game"
  if [ "${FULLSCREEN:-0}" = 1 ]; then
    res=${RES:-1920x1080}
    config ScreenWidth "${res%x*}"; config ScreenHeight "${res#*x}"
    exec "$WINE" explorer "/desktop=lb1,$res" "$GAME_EXE" -Fullscreen "$@"
  fi
  size=${WINDOW:-1280x720}   # not SIZE: stdenv exports SIZE=size
  config WindowWidth "${size%x*}"; config WindowHeight "${size#*x}"
  if [ "${HEADLESS:-0}" = 1 ]; then
    # start wine's services outside gamescope, which would wait for them to end
    "$WINE" cmd /c exit >/dev/null 2>&1 || true
    # a desktop of its own: the one that command left is on the host's display,
    # and the game dies with BadWindow if it joins it
    exec gamescope --backend headless -W "${size%x*}" -H "${size#*x}" -- \
      "$WINE" explorer "/desktop=headless,$size" "$GAME_EXE" -Windowed "$@"
  fi
  exec "$WINE" "$GAME_EXE" -Windowed "$@"
}

case "${1:-run}" in
  setup) setup ;;
  run) shift || true; run "$@" ;;
  *) sed -n '2,32p' "$0"; exit 1 ;;
esac

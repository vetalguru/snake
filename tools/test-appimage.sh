#!/usr/bin/env bash
# Starts the game on a virtual screen, presses Enter and looks for the snake.
#
# Usage: tools/test-appimage.sh <Snake AppImage or program>
# Needs xvfb, xdotool and ImageMagick.
set -euo pipefail

if [ -z "${SNAKE_SCREEN:-}" ]; then
    SNAKE_SCREEN=1 exec xvfb-run -a -s "-screen 0 1024x900x24" "$0" "$(realpath "$1")"
fi

greenPixels() {
    import -window root -depth 8 txt:- | grep -ciE '#[4-6].FF[4-6].' || true
}

cd /
export QT_QPA_PLATFORM=xcb APPIMAGE_EXTRACT_AND_RUN=1
"$1" &
game=$!
trap 'kill "$game" 2>/dev/null || true' EXIT

window="$(timeout 30 xdotool search --sync --onlyvisible --name '^Snake$' | head -n 1)"
before="$(greenPixels)"
xdotool windowfocus --sync "$window" key Return
sleep 1
after="$(greenPixels)"
echo "Pixels of the snake: $before before Enter, $after after it"
test "$before" -eq 0
test "$after" -gt 100

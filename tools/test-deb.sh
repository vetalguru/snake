#!/usr/bin/env bash
# Installs the deb package, plays the game and removes the package.
#
# Usage: tools/test-deb.sh <deb file>
# It changes the system, so run it as root in a container of a clean system.
set -euo pipefail
package="$(realpath "$1")"
name="$(dpkg-deb --field "$package" Package)"
tools="$(cd "$(dirname "$0")" && pwd)"

export DEBIAN_FRONTEND=noninteractive
apt-get update
# Without the recommended packages: what the game cannot run without must be a dependency.
apt-get install -y --no-install-recommends "$package"
mapfile -t files < <(dpkg-query --listfiles "$name" | while read -r file; do
    if [ ! -d "$file" ]; then echo "$file"; fi
done)
printf '%s\n' "${files[@]}"
libraries="$(ldd /usr/bin/Snake)"
if grep 'not found' <<< "$libraries"; then exit 1; fi

# Only now, so that the game cannot use what comes with the tools.
apt-get install -y --no-install-recommends desktop-file-utils imagemagick procps xauth xdotool xvfb
desktop-file-validate /usr/share/applications/snake.desktop
"$tools/test-game.sh" /usr/bin/Snake

apt-get remove -y "$name"
for file in "${files[@]}"; do
    if [ -e "$file" ]; then
        echo "$file is still there" >&2
        exit 1
    fi
done
echo "The package works"
